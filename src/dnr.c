#include "dnr.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "dnr_regex.h"
#include "header_ops.h"
#include "json_lite.h"
#include "request_policy.h"

#define DNR_MAX_EXTS   64
#define DNR_MAX_REGEX_RULES 4000u   /* across extensions; Chrome allows 1000 per extension */
#define DNR_HOST_MAX   256
#define DNR_RULES_FILE ((size_t)(16u * 1024u * 1024u))

/* Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect. */
typedef enum { ACT_MODIFY = 0, ACT_REDIRECT = 1, ACT_UPGRADE = 2, ACT_BLOCK = 3, ACT_ALLOW = 4, ACT_ALLOW_ALL = 5 } act;

static int act_rank(int a) { return a == ACT_ALLOW_ALL ? ACT_ALLOW : a; }

typedef enum { DT_ANY = 0, DT_FIRST, DT_THIRD } dtype;

enum { M_CONNECT = 1, M_DELETE = 2, M_GET = 4, M_HEAD = 8, M_OPTIONS = 16, M_PATCH = 32, M_POST = 64, M_PUT = 128, M_OTHER = 256 };

typedef struct dlist { size_t off, n; } dlist;   /* range in e->dom, sorted by string */

typedef struct rule {
    int      id, ext, priority;
    uint8_t  action, case_sens, anchor_left, anchor_domain, anchor_right, dtype;
    uint32_t types;                /* bit per dnr_type the rule applies to */
    uint32_t methods, xmethods;    /* 0 = no condition */
    size_t   filter;               /* arena offset of the filter body, SIZE_MAX = none */
    size_t   path;                 /* arena offset of the redirect plan (dnr_redirect), SIZE_MAX = none */
    drd_kind rkind;
    size_t   hdr[2];               /* arena offsets of its ho_ blocks by ho_side, SIZE_MAX = none */
    uint32_t re;                   /* index in e->rx of its regexFilter, UINT32_MAX = none */
    dlist    req, xreq, init, xinit;
} rule;

typedef struct hkey { uint64_t h; uint32_t rule; } hkey;

typedef struct hindex { hkey *k; size_t n, cap; } hindex;

struct dnr_engine {
    rule   *r;
    size_t  n, cap;
    char   *arena;
    size_t  an, acap;
    size_t *dom;                   /* arena offsets of domain strings */
    size_t  dn, dcap;
    hindex  by_req, by_tok, by_init;
    uint32_t *generic;
    size_t  ngeneric, gcap;
    drx   **rx;                    /* compiled regexFilters (spec/dnr_regex.md) */
    size_t  nrx, rxcap;
    int     built;
    size_t  n_modify;              /* modifyHeaders rules kept */
    int     n_ext;
};

static const char *const TYPE_NAMES[DNR_T_COUNT] = {
    "main_frame", "sub_frame", "stylesheet", "script", "image", "font", "object",
    "xmlhttprequest", "ping", "csp_report", "media", "websocket", "webtransport", "webbundle", "other"
};

int dnr_type_from_name(const char *name) {
    if (name == NULL) return -1;
    for (int i = 0; i < DNR_T_COUNT; ++i) if (strcmp(name, TYPE_NAMES[i]) == 0) return i;
    return -1;
}

static unsigned method_bit(const char *m) {
    static const char *const names[] = { "connect", "delete", "get", "head", "options", "patch", "post", "put" };
    if (m == NULL) return M_GET;
    char lo[16];
    size_t n = strlen(m);
    if (n == 0 || n >= sizeof lo) return M_OTHER;
    for (size_t i = 0; i <= n; ++i) lo[i] = (char)((m[i] >= 'A' && m[i] <= 'Z') ? m[i] + 32 : m[i]);
    for (unsigned i = 0; i < sizeof names / sizeof names[0]; ++i) if (strcmp(lo, names[i]) == 0) return 1u << i;
    return M_OTHER;
}

static int grow(void **p, size_t *cap, size_t need, size_t elem, size_t max) {
    if (need <= *cap) return 0;
    if (need > max) return -1;
    size_t nc = *cap ? *cap : 64;
    while (nc < need) nc = (nc > max / 2) ? max : nc * 2;
    if (nc > SIZE_MAX / elem) return -1;
    void *q = realloc(*p, nc * elem);
    if (q == NULL) return -1;
    *p = q;
    *cap = nc;
    return 0;
}

static size_t arena_put(dnr_engine *e, const char *s, size_t len, int lower) {
    if (len == (size_t)-1 || e->an > SIZE_MAX - len - 1) return SIZE_MAX;
    if (grow((void **)&e->arena, &e->acap, e->an + len + 1, 1, (size_t)1 << 31) != 0) return SIZE_MAX;
    size_t off = e->an;
    for (size_t i = 0; i < len; ++i) {
        char c = s[i];
        e->arena[off + i] = (char)((lower && c >= 'A' && c <= 'Z') ? c + 32 : c);
    }
    e->arena[off + len] = '\0';
    e->an += len + 1;
    return off;
}

dnr_engine *dnr_new(void) { return (dnr_engine *)calloc(1, sizeof(dnr_engine)); }

size_t dnr_rule_count(const dnr_engine *e) { return e ? e->n : 0; }

static void hindex_free(hindex *x) { free(x->k); memset(x, 0, sizeof *x); }

void dnr_free(dnr_engine *e) {
    if (e == NULL) return;
    free(e->r);
    free(e->arena);
    free(e->dom);
    hindex_free(&e->by_req);
    hindex_free(&e->by_tok);
    hindex_free(&e->by_init);
    free(e->generic);
    for (size_t i = 0; i < e->nrx; ++i) drx_free(e->rx[i]);
    free(e->rx);
    free(e);
}

/* --- parsing --- */

static int ascii_printable(const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) if ((unsigned char)s[i] < 0x21 || (unsigned char)s[i] > 0x7e) return 0;
    return 1;
}

static int str_cmp(const void *a, const void *b) { return strcmp(*(const char *const *)a, *(const char *const *)b); }

/* A list of domain strings: lowercased, sorted, stored. 0 ok (absent = empty list), -1 drops the rule. */
static int parse_domains(dnr_engine *e, const jsl_doc *d, int obj, const char *key, dlist *out, int *present) {
    out->off = e->dn;
    out->n = 0;
    int node = jsl_get(d, obj, key);
    if (present) *present = (node >= 0);
    if (node < 0) return 0;
    if (jsl_type_of(d, node) != JSL_ARRAY) return -1;
    size_t n = jsl_len(d, node);
    if (n == 0) return -1;                                         /* Chrome: an empty list is invalid */
    if (n > DNR_MAX_DOMAIN_ENTRIES - e->dn) return -1;
    char **tmp = (char **)calloc(n, sizeof *tmp);
    if (tmp == NULL) return -1;
    size_t k = 0;
    int bad = 0;
    for (int c = jsl_first(d, node); c >= 0 && !bad; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_str(d, c, &l);
        if (s == NULL || l == 0 || l >= DNR_HOST_MAX || !ascii_printable(s, l)) { bad = 1; break; }
        char *cp = (char *)malloc(l + 1);
        if (cp == NULL) { bad = 1; break; }
        for (size_t i = 0; i < l; ++i) cp[i] = (char)((s[i] >= 'A' && s[i] <= 'Z') ? s[i] + 32 : s[i]);
        cp[l] = '\0';
        tmp[k++] = cp;
    }
    if (!bad) {
        if (k > 1) qsort(tmp, k, sizeof *tmp, str_cmp);
        if (grow((void **)&e->dom, &e->dcap, e->dn + k, sizeof *e->dom, DNR_MAX_DOMAIN_ENTRIES) != 0) bad = 1;
        for (size_t i = 0; i < k && !bad; ++i) {
            size_t off = arena_put(e, tmp[i], strlen(tmp[i]), 0);
            if (off == SIZE_MAX) bad = 1;
            else e->dom[e->dn + i] = off;
        }
        if (!bad) { out->n = k; e->dn += k; }
    }
    for (size_t i = 0; i < k; ++i) free(tmp[i]);
    free(tmp);
    return bad ? -1 : 0;
}

static int parse_types(const jsl_doc *d, int obj, const char *key, uint32_t *mask, int *present) {
    *mask = 0;
    int node = jsl_get(d, obj, key);
    *present = (node >= 0);
    if (node < 0) return 0;
    if (jsl_type_of(d, node) != JSL_ARRAY || jsl_len(d, node) == 0) return -1;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_str(d, c, &l);
        char name[32];
        if (s == NULL || l == 0 || l >= sizeof name) return -1;
        memcpy(name, s, l);
        name[l] = '\0';
        int t = dnr_type_from_name(name);
        if (t < 0) return -1;
        *mask |= 1u << t;
    }
    return 0;
}

static int parse_methods(const jsl_doc *d, int obj, const char *key, uint32_t *mask) {
    *mask = 0;
    int node = jsl_get(d, obj, key);
    if (node < 0) return 0;
    if (jsl_type_of(d, node) != JSL_ARRAY || jsl_len(d, node) == 0) return -1;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_str(d, c, &l);
        char name[16];
        if (s == NULL || l == 0 || l >= sizeof name) return -1;
        memcpy(name, s, l);
        name[l] = '\0';
        unsigned b = method_bit(name);
        if (b == M_OTHER) return -1;
        *mask |= b;
    }
    return 0;
}

static int int_field(const jsl_doc *d, int obj, const char *key, int dflt, int *out) {
    int node = jsl_get(d, obj, key);
    if (node < 0) { *out = dflt; return 0; }
    if (jsl_type_of(d, node) != JSL_NUMBER) return -1;
    double v = jsl_num(d, node);
    if (!(v >= 1.0 && v <= 2147483647.0) || v != (double)(long)v) return -1;
    *out = (int)v;
    return 0;
}

/* The operations of one side of a modifyHeaders action. One Freedom refuses (ho_allowed) is left
 * out and the rest stay. 0, or -1 when the list is malformed (Chrome refuses the rule). */
static int parse_header_ops(dnr_engine *e, const jsl_doc *d, int action, const char *key, ho_side side, rule *r) {
    int node = jsl_get(d, action, key);
    if (node < 0) return 0;
    if (jsl_type_of(d, node) != JSL_ARRAY || jsl_len(d, node) == 0) return -1;
    char *b = (char *)calloc(HO_BLOCK_MAX, 1);
    if (b == NULL) return -1;
    int rc = 0;
    for (int c = jsl_first(d, node); c >= 0 && rc == 0; c = jsl_next(d, c)) {
        size_t nl = 0, vl = 0;
        const char *op = jsl_get_str(d, c, "operation"), *name = jsl_str(d, jsl_get(d, c, "header"), &nl);
        const char *v = jsl_str(d, jsl_get(d, c, "value"), &vl);
        char o = op == NULL ? 0 : strcmp(op, "remove") == 0 ? '-' : strcmp(op, "set") == 0 ? '='
               : strcmp(op, "append") == 0 ? '+' : 0;
        if (o == 0 || name == NULL || nl == 0 || (o == '-') != (jsl_get(d, c, "value") < 0)) rc = -1;
        else if (jsl_get(d, c, "regexFilter") < 0) (void)ho_add(b, HO_BLOCK_MAX, side, o, name, nl, v, vl);
    }
    if (rc == 0 && b[0] != '\0' && (r->hdr[side] = arena_put(e, b, strlen(b), 0)) == SIZE_MAX) rc = -1;
    free(b);
    return rc;
}

/* Parses one rule into r (its strings/domains appended to e). 0 kept, -1 dropped. */
static int parse_rule(dnr_engine *e, int ext, const jsl_doc *d, int obj, rule *r) {
    memset(r, 0, sizeof *r);
    r->ext = ext;
    r->filter = r->path = SIZE_MAX;
    r->hdr[0] = r->hdr[1] = SIZE_MAX;
    r->re = UINT32_MAX;
    if (jsl_type_of(d, obj) != JSL_OBJECT) return -1;
    if (int_field(d, obj, "id", 0, &r->id) != 0 || r->id == 0) return -1;
    if (int_field(d, obj, "priority", 1, &r->priority) != 0) return -1;
    int a = jsl_get(d, obj, "action"), c = jsl_get(d, obj, "condition");
    if (jsl_type_of(d, a) != JSL_OBJECT || jsl_type_of(d, c) != JSL_OBJECT) return -1;
    const char *at = jsl_get_str(d, a, "type");
    if (at == NULL) return -1;
    if (strcmp(at, "block") == 0) r->action = ACT_BLOCK;
    else if (strcmp(at, "allow") == 0) r->action = ACT_ALLOW;
    else if (strcmp(at, "allowAllRequests") == 0) r->action = ACT_ALLOW_ALL;
    else if (strcmp(at, "upgradeScheme") == 0) r->action = ACT_UPGRADE;
    else if (strcmp(at, "redirect") == 0) {
        r->action = ACT_REDIRECT;                        /* its plan needs the regexFilter: parsed last */
    } else if (strcmp(at, "modifyHeaders") == 0) {
        r->action = ACT_MODIFY;
        if (parse_header_ops(e, d, a, "requestHeaders", HO_REQUEST, r) != 0
            || parse_header_ops(e, d, a, "responseHeaders", HO_RESPONSE, r) != 0
            || (r->hdr[0] == SIZE_MAX && r->hdr[1] == SIZE_MAX)) return -1;
    } else {
        return -1;
    }
    /* A condition Freedom cannot judge would make the rule apply to more than it says. */
    if (jsl_get(d, c, "responseHeaders") >= 0 || jsl_get(d, c, "excludedResponseHeaders") >= 0
        || jsl_get(d, c, "topDomains") >= 0 || jsl_get(d, c, "excludedTopDomains") >= 0) return -1;
    if (jsl_get(d, c, "tabIds") >= 0 || jsl_get(d, c, "excludedTabIds") >= 0) return -1;
    int rxnode = jsl_get(d, c, "regexFilter");
    if (rxnode >= 0 && jsl_get(d, c, "urlFilter") >= 0) return -1;   /* one or the other, as Chrome */
    int cs = jsl_get(d, c, "isUrlFilterCaseSensitive");
    r->case_sens = (jsl_type_of(d, cs) == JSL_TRUE);
    int fnode = jsl_get(d, c, "urlFilter");
    if (fnode >= 0) {
        size_t fl = 0;
        const char *f = jsl_str(d, fnode, &fl);
        if (f == NULL || fl == 0 || fl > DNR_MAX_FILTER || !ascii_printable(f, fl)) return -1;
        size_t b = 0, end = fl;
        if (fl >= 2 && f[0] == '|' && f[1] == '|') { r->anchor_domain = 1; b = 2; }
        else if (f[0] == '|') { r->anchor_left = 1; b = 1; }
        if (end > b && f[end - 1] == '|') { r->anchor_right = 1; --end; }
        if ((r->filter = arena_put(e, f + b, end - b, !r->case_sens)) == SIZE_MAX) return -1;
    }
    uint32_t types = 0, xtypes = 0;
    int has_t = 0, has_x = 0;
    if (parse_types(d, c, "resourceTypes", &types, &has_t) != 0) return -1;
    if (parse_types(d, c, "excludedResourceTypes", &xtypes, &has_x) != 0) return -1;
    if (has_t && has_x) return -1;
    uint32_t all = (1u << DNR_T_COUNT) - 1u;
    if (has_t) r->types = types;
    else if (has_x) r->types = all & ~xtypes;
    else r->types = all & ~(1u << DNR_T_MAIN_FRAME);
    if (r->action == ACT_ALLOW_ALL && (r->types & ~((1u << DNR_T_MAIN_FRAME) | (1u << DNR_T_SUB_FRAME))) != 0)
        return -1;
    if (parse_methods(d, c, "requestMethods", &r->methods) != 0) return -1;
    if (parse_methods(d, c, "excludedRequestMethods", &r->xmethods) != 0) return -1;
    const char *dt = jsl_get_str(d, c, "domainType");
    if (jsl_get(d, c, "domainType") >= 0) {
        if (dt != NULL && strcmp(dt, "firstParty") == 0) r->dtype = DT_FIRST;
        else if (dt != NULL && strcmp(dt, "thirdParty") == 0) r->dtype = DT_THIRD;
        else return -1;
    }
    int p1 = 0, p2 = 0;
    if (parse_domains(e, d, c, "requestDomains", &r->req, NULL) != 0) return -1;
    if (parse_domains(e, d, c, "excludedRequestDomains", &r->xreq, NULL) != 0) return -1;
    if (parse_domains(e, d, c, "initiatorDomains", &r->init, &p1) != 0) return -1;
    if (!p1 && parse_domains(e, d, c, "domains", &r->init, NULL) != 0) return -1;
    if (parse_domains(e, d, c, "excludedInitiatorDomains", &r->xinit, &p2) != 0) return -1;
    if (!p2 && parse_domains(e, d, c, "excludedDomains", &r->xinit, NULL) != 0) return -1;
    drx *re = NULL;
    if (rxnode >= 0) {
        size_t xl = 0;
        const char *x = jsl_str(d, rxnode, &xl);
        int groups = r->action == ACT_REDIRECT;
        if (x == NULL || xl == 0 || xl > DNR_MAX_FILTER || !ascii_printable(x, xl) || e->nrx >= DNR_MAX_REGEX_RULES
            || grow((void **)&e->rx, &e->rxcap, e->nrx + 1, sizeof *e->rx, DNR_MAX_REGEX_RULES) != 0
            || (groups ? drx_compile_groups : drx_compile)(x, xl, r->case_sens, &re) != DRX_OK)
            return -1;
    }
    if (r->action == ACT_REDIRECT) {
        char plan[DRD_MAX_PLAN];
        int bad = drd_parse(d, jsl_get(d, a, "redirect"), re, &r->rkind, plan, sizeof plan) != 0
               || (r->rkind == DRD_PATH && strlen(plan) > DNR_MAX_EXT_PATH);
        if (bad || (r->path = arena_put(e, plan, strlen(plan), 0)) == SIZE_MAX) { drx_free(re); return -1; }
    }
    if (re != NULL) {   /* last: nothing after it can drop the rule and leak the program */
        r->re = (uint32_t)e->nrx;
        e->rx[e->nrx++] = re;
    }
    return 0;
}

long dnr_add_rules(dnr_engine *e, int ext, const char *json, size_t len) {
    if (e == NULL || json == NULL || ext < 0 || ext >= DNR_MAX_EXTS || len > DNR_RULES_FILE) return -1;
    jsl_doc *d = jsl_parse(json, len, JSL_LARGE);
    if (d == NULL || jsl_type_of(d, jsl_root(d)) != JSL_ARRAY) { jsl_free(d); return -1; }
    size_t n0 = e->n, an0 = e->an, dn0 = e->dn, rx0 = e->nrx;
    long kept = 0;
    for (int c = jsl_first(d, jsl_root(d)); c >= 0; c = jsl_next(d, c)) {
        if (e->n >= DNR_MAX_RULES
            || grow((void **)&e->r, &e->cap, e->n + 1, sizeof *e->r, DNR_MAX_RULES) != 0) {
            e->n = n0; e->an = an0; e->dn = dn0;
            while (e->nrx > rx0) drx_free(e->rx[--e->nrx]);
            jsl_free(d);
            return -1;
        }
        size_t an1 = e->an, dn1 = e->dn;
        if (parse_rule(e, ext, d, c, &e->r[e->n]) == 0) { e->n++; kept++; }
        else { e->an = an1; e->dn = dn1; }
    }
    jsl_free(d);
    if (ext + 1 > e->n_ext) e->n_ext = ext + 1;
    e->built = 0;
    return kept;
}

/* --- indices --- */

static uint64_t fnv(const char *s, size_t n) {
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) { h ^= (unsigned char)s[i]; h *= 1099511628211ull; }
    return h;
}

static int is_tok(char c) { return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '%'; }

static int hput(hindex *x, uint64_t h, uint32_t rule_i) {
    if (grow((void **)&x->k, &x->cap, x->n + 1, sizeof *x->k, (size_t)DNR_MAX_DOMAIN_ENTRIES + DNR_MAX_RULES) != 0) return -1;
    x->k[x->n].h = h;
    x->k[x->n].rule = rule_i;
    x->n++;
    return 0;
}

static int hkey_cmp(const void *a, const void *b) {
    const hkey *x = (const hkey *)a, *y = (const hkey *)b;
    if (x->h != y->h) return x->h < y->h ? -1 : 1;
    return (x->rule > y->rule) - (x->rule < y->rule);
}

static size_t hlower(const hindex *x, uint64_t h) {
    size_t lo = 0, hi = x->n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (x->k[mid].h < h) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* The longest token of the filter body that is a complete token of any URL it matches. */
static int best_token(const rule *r, const char *body, size_t *ts, size_t *tl) {
    size_t n = strlen(body), best = 0;
    int found = 0;
    for (size_t i = 0; i < n;) {
        if (!is_tok(body[i])) { ++i; continue; }
        size_t j = i;
        while (j < n && is_tok(body[j])) ++j;
        int left = (i == 0) ? (r->anchor_left || r->anchor_domain) : (body[i - 1] != '*');
        int right = (j == n) ? r->anchor_right : (body[j] != '*');
        if (left && right && j - i > best) { best = j - i; *ts = i; found = 1; }
        i = j;
    }
    *tl = best;
    return found;
}

int dnr_finish(dnr_engine *e) {
    if (e == NULL) return -1;
    if (e->built) return 0;
    hindex_free(&e->by_req);
    hindex_free(&e->by_tok);
    hindex_free(&e->by_init);
    e->ngeneric = e->n_modify = 0;
    for (size_t i = 0; i < e->n; ++i) {
        const rule *r = &e->r[i];
        e->n_modify += r->action == ACT_MODIFY;
        int rc = 0;
        size_t ts = 0, tl = 0;
        if (r->req.n > 0) {
            for (size_t k = 0; k < r->req.n && rc == 0; ++k) {
                const char *s = e->arena + e->dom[r->req.off + k];
                rc = hput(&e->by_req, fnv(s, strlen(s)), (uint32_t)i);
            }
        } else if (r->filter != SIZE_MAX && best_token(r, e->arena + r->filter, &ts, &tl)) {
            rc = hput(&e->by_tok, fnv(e->arena + r->filter + ts, tl), (uint32_t)i);
        } else if (r->init.n > 0) {
            for (size_t k = 0; k < r->init.n && rc == 0; ++k) {
                const char *s = e->arena + e->dom[r->init.off + k];
                rc = hput(&e->by_init, fnv(s, strlen(s)), (uint32_t)i);
            }
        } else {
            rc = grow((void **)&e->generic, &e->gcap, e->ngeneric + 1, sizeof *e->generic, DNR_MAX_RULES);
            if (rc == 0) e->generic[e->ngeneric++] = (uint32_t)i;
        }
        if (rc != 0) return -1;
    }
    hindex *ix[3] = { &e->by_req, &e->by_tok, &e->by_init };
    for (int k = 0; k < 3; ++k) if (ix[k]->n > 1) qsort(ix[k]->k, ix[k]->n, sizeof(hkey), hkey_cmp);
    e->built = 1;
    return 0;
}

/* --- matching --- */

static int is_sep(unsigned char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) return 0;
    return !(c == '_' || c == '-' || c == '.' || c == '%');
}

static unsigned char fold(unsigned char c, int cs) { return (!cs && c >= 'A' && c <= 'Z') ? (unsigned char)(c + 32) : c; }

/* Wildcard match of body (`*`, `^`, literals) against u[s0..n): single-star backtracking,
 * O(n*m) at worst. lead: an implicit `*` before; trail: an implicit `*` after. */
static int glob_at(const char *body, size_t m, const char *u, size_t s0, size_t n, int lead, int trail, int cs) {
    size_t p = 0, s = s0, sp = (size_t)-1, ss = 0;
    if (lead) { sp = 0; ss = s0; }
    for (;;) {
        if (p == m) {
            if (trail || s == n) return 1;
        } else {
            unsigned char c = (unsigned char)body[p];
            if (c == '*') { sp = ++p; ss = s; continue; }
            if (s < n && (c == '^' ? is_sep((unsigned char)u[s]) : fold((unsigned char)u[s], cs) == c)) { ++p; ++s; continue; }
            if (c == '^' && s == n) { ++p; continue; }
        }
        if (sp == (size_t)-1 || ss >= n) return 0;
        s = ++ss;
        p = sp;
    }
}

/* Host range of an absolute URL: [*hs, *he). 0 or -1. */
static int host_range(const char *u, size_t n, size_t *hs, size_t *he) {
    const char *sch = strstr(u, "://");
    if (sch == NULL) return -1;
    size_t a = (size_t)(sch - u) + 3, e = a;
    while (e < n && u[e] != '/' && u[e] != '?' && u[e] != '#') ++e;
    size_t at = a;
    for (size_t i = a; i < e; ++i) if (u[i] == '@') at = i + 1;
    size_t h = at, he2 = e;
    if (h < e && u[h] == '[') {
        size_t k = h;
        while (k < e && u[k] != ']') ++k;
        he2 = (k < e) ? k + 1 : e;
    } else {
        for (size_t k = h; k < e; ++k) if (u[k] == ':') { he2 = k; break; }
    }
    *hs = h;
    *he = he2;
    return 0;
}

static int filter_match(const char *body, int left, int domain, int right, int cs, const char *u) {
    size_t n = strlen(u), m = strlen(body);
    if (domain) {
        size_t hs, he;
        if (host_range(u, n, &hs, &he) != 0) return 0;
        for (size_t s = hs; s < he; ++s) {
            if (s != hs && u[s - 1] != '.') continue;
            if (glob_at(body, m, u, s, n, 0, !right, cs)) return 1;
        }
        return 0;
    }
    return glob_at(body, m, u, 0, n, !left, !right, cs);
}

int dnr_url_filter_match(const char *filter, int case_sensitive, const char *url) {
    if (filter == NULL || url == NULL || filter[0] == '\0') return 0;
    size_t fl = strlen(filter), b = 0, end = fl;
    int left = 0, domain = 0, right = 0;
    if (fl >= 2 && filter[0] == '|' && filter[1] == '|') { domain = 1; b = 2; }
    else if (filter[0] == '|') { left = 1; b = 1; }
    if (end > b && filter[end - 1] == '|') { right = 1; --end; }
    char *body = (char *)malloc(end - b + 1);
    if (body == NULL) return 0;
    for (size_t i = b; i < end; ++i) body[i - b] = (char)fold((unsigned char)filter[i], case_sensitive);
    body[end - b] = '\0';
    int r = filter_match(body, left, domain, right, case_sensitive, url);
    free(body);
    return r;
}

#define DNR_MAX_HEADER_RULES 256u   /* modifyHeaders rules that can touch one request */

typedef struct modhits { size_t n; const rule *r[DNR_MAX_HEADER_RULES]; } modhits;

typedef struct ctx {
    const char *url;
    char        host[DNR_HOST_MAX], ihost[DNR_HOST_MAX];
    int         has_init;
    int         first_party;
    dnr_type    type;
    unsigned    method;
    modhits    *mod;       /* set: collect the modifyHeaders rules, and judge only allow rules */
} ctx;

static int list_has(const dnr_engine *e, const dlist *l, const char *host) {
    if (l->n == 0) return 0;
    for (const char *s = host; *s != '\0';) {
        size_t lo = 0, hi = l->n;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            int c = strcmp(e->arena + e->dom[l->off + mid], s);
            if (c == 0) return 1;
            if (c < 0) lo = mid + 1; else hi = mid;
        }
        const char *dot = strchr(s, '.');
        if (dot == NULL) break;
        s = dot + 1;
    }
    return 0;
}

static int rule_matches(const dnr_engine *e, const rule *r, const ctx *c) {
    if (!(r->types & (1u << c->type))) return 0;
    if (r->methods && !(r->methods & c->method)) return 0;
    if (r->xmethods && (r->xmethods & c->method)) return 0;
    if (r->dtype == DT_FIRST && !c->first_party) return 0;
    if (r->dtype == DT_THIRD && c->first_party) return 0;
    if (r->req.n && !list_has(e, &r->req, c->host)) return 0;
    if (r->xreq.n && list_has(e, &r->xreq, c->host)) return 0;
    if (r->init.n && (!c->has_init || !list_has(e, &r->init, c->ihost))) return 0;
    if (r->xinit.n && c->has_init && list_has(e, &r->xinit, c->ihost)) return 0;
    if (r->filter != SIZE_MAX &&
        !filter_match(e->arena + r->filter, r->anchor_left, r->anchor_domain, r->anchor_right, r->case_sens, c->url))
        return 0;
    if (r->re != UINT32_MAX && !drx_search(e->rx[r->re], c->url, strlen(c->url))) return 0;
    return 1;
}

typedef struct best { int set, prio, rank; const rule *r; } best;

static void consider(best *b, const rule *r) {
    int rank = act_rank(r->action);
    /* Ties go to the earliest rule: the indexed and the brute-force passes visit rules in
     * different orders and must give the same answer. */
    if (!b->set || r->priority > b->prio || (r->priority == b->prio && rank > b->rank)
        || (r->priority == b->prio && rank == b->rank && r < b->r)) {
        b->set = 1; b->prio = r->priority; b->rank = rank; b->r = r;
    }
}

/* only_allow_all: collect allowAllRequests rules only (the document pass). */
static void eval_rule(const dnr_engine *e, uint32_t i, const ctx *c, best *per_ext, int only_allow_all) {
    const rule *r = &e->r[i];
    if (only_allow_all && r->action != ACT_ALLOW_ALL) return;
    if (r->action == ACT_MODIFY) {
        if (c->mod == NULL || c->mod->n >= DNR_MAX_HEADER_RULES || !rule_matches(e, r, c)) return;
        for (size_t k = 0; k < c->mod->n; ++k) if (c->mod->r[k] == r) return;   /* a token seen twice */
        c->mod->r[c->mod->n++] = r;
        return;
    }
    if (c->mod != NULL && act_rank(r->action) != ACT_ALLOW) return;
    if (rule_matches(e, r, c)) consider(&per_ext[r->ext], r);
}

static void lookup(const dnr_engine *e, const hindex *x, uint64_t h, const ctx *c, best *pe, int oaa) {
    for (size_t k = hlower(x, h); k < x->n && x->k[k].h == h; ++k) eval_rule(e, x->k[k].rule, c, pe, oaa);
}

static void host_suffixes(const dnr_engine *e, const hindex *x, const char *host, const ctx *c, best *pe, int oaa) {
    for (const char *s = host; *s != '\0';) {
        lookup(e, x, fnv(s, strlen(s)), c, pe, oaa);
        const char *dot = strchr(s, '.');
        if (dot == NULL) break;
        s = dot + 1;
    }
}

static void collect(const dnr_engine *e, const ctx *c, best *pe, int oaa, int slow) {
    if (slow) {
        for (size_t i = 0; i < e->n; ++i) eval_rule(e, (uint32_t)i, c, pe, oaa);
        return;
    }
    host_suffixes(e, &e->by_req, c->host, c, pe, oaa);
    if (c->has_init) host_suffixes(e, &e->by_init, c->ihost, c, pe, oaa);
    for (size_t g = 0; g < e->ngeneric; ++g) eval_rule(e, e->generic[g], c, pe, oaa);
    const char *u = c->url;
    size_t n = strlen(u);
    for (size_t i = 0; i < n;) {
        if (!is_tok((char)fold((unsigned char)u[i], 0))) { ++i; continue; }
        size_t j = i;
        uint64_t h = 1469598103934665603ull;
        while (j < n && is_tok((char)fold((unsigned char)u[j], 0))) {
            h ^= fold((unsigned char)u[j], 0);
            h *= 1099511628211ull;
            ++j;
        }
        lookup(e, &e->by_tok, h, c, pe, oaa);
        i = j;
    }
}

static int host_of(const char *url, char *out) {
    size_t hs, he, n = strlen(url);
    if (host_range(url, n, &hs, &he) != 0 || he - hs == 0 || he - hs >= DNR_HOST_MAX) return -1;
    for (size_t i = hs; i < he; ++i) out[i - hs] = (char)fold((unsigned char)url[i], 0);
    out[he - hs] = '\0';
    return 0;
}

static int ctx_init(ctx *c, const char *url, const char *init, dnr_type type, const char *method) {
    memset(c, 0, sizeof *c);
    c->url = url;
    c->type = type;
    c->method = method_bit(method);
    if (host_of(url, c->host) != 0) return -1;
    c->has_init = (init != NULL && host_of(init, c->ihost) == 0);
    c->first_party = 1;
    if (c->has_init) {
        char a[DNR_HOST_MAX], b[DNR_HOST_MAX];
        if (rp_site_of(c->host, a, sizeof a) == 0 && rp_site_of(c->ihost, b, sizeof b) == 0) c->first_party = (strcmp(a, b) == 0);
        else c->first_party = (strcmp(c->host, c->ihost) == 0);
    }
    return 0;
}

static dnr_result decide(const dnr_engine *e, const dnr_request *req, int slow) {
    dnr_result res;
    memset(&res, 0, sizeof res);
    res.verdict = DNR_PASS;
    res.ext = -1;
    if (req != NULL && req->to != NULL && req->to_cap > 0) req->to[0] = '\0';
    if (e == NULL || req == NULL || req->url == NULL || e->n == 0 || (!slow && !e->built)) return res;
    if ((unsigned)req->type >= DNR_T_COUNT) return res;
    ctx c;
    if (ctx_init(&c, req->url, req->initiator, req->type, req->method) != 0) return res;
    best pe[DNR_MAX_EXTS], doc[DNR_MAX_EXTS];
    memset(pe, 0, sizeof pe);
    memset(doc, 0, sizeof doc);
    collect(e, &c, pe, 0, slow);
    if (req->initiator != NULL && req->type != DNR_T_MAIN_FRAME) {
        ctx dc;
        if (ctx_init(&dc, req->initiator, NULL, DNR_T_MAIN_FRAME, "GET") == 0) collect(e, &dc, doc, 1, slow);
    }
    int block_ext = -1, redir_ext = -1;
    for (int x = 0; x < e->n_ext && x < DNR_MAX_EXTS; ++x) {
        if (!pe[x].set) continue;
        if (doc[x].set && doc[x].prio >= pe[x].prio) continue;          /* allowAllRequests on the document */
        int a = pe[x].r->action;
        if (a == ACT_BLOCK && block_ext < 0) block_ext = x;
        if (a != ACT_REDIRECT || redir_ext >= 0) continue;
        const rule *r = pe[x].r;
        if (r->rkind != DRD_PATH) {
            if (req->may_send != NULL && !req->may_send(req->may_ctx, x)) continue;
            if (!drd_apply(r->rkind, e->arena + r->path, r->re != UINT32_MAX ? e->rx[r->re] : NULL, req->url,
                           req->to, req->to_cap)) continue;
        }
        redir_ext = x;
    }
    if (block_ext >= 0 && req->to != NULL && req->to_cap > 0) req->to[0] = '\0';
    if (block_ext >= 0) {
        res.verdict = DNR_BLOCK;
        res.ext = block_ext;
        res.rule_id = pe[block_ext].r->id;
    } else if (redir_ext >= 0) {
        const rule *r = pe[redir_ext].r;
        res.verdict = r->rkind == DRD_PATH ? DNR_REDIRECT : DNR_REDIRECT_URL;
        res.ext = redir_ext;
        res.rule_id = r->id;
        if (r->rkind != DRD_PATH) return res;
        size_t l = strlen(e->arena + r->path);
        if (l > DNR_MAX_EXT_PATH) l = DNR_MAX_EXT_PATH;
        memcpy(res.path, e->arena + r->path, l);
        res.path[l] = '\0';
    }
    return res;
}

dnr_result dnr_decide(const dnr_engine *e, const dnr_request *req) { return decide(e, req, 0); }

dnr_result dnr_decide_slow(const dnr_engine *e, const dnr_request *req) { return decide(e, req, 1); }

size_t dnr_redirect_paths(const dnr_engine *e, int ext, const char **out, size_t cap) {
    size_t k = 0;
    if (e == NULL || out == NULL) return 0;
    for (size_t i = 0; i < e->n && k < cap; ++i) {
        const rule *r = &e->r[i];
        if (r->ext != ext || r->action != ACT_REDIRECT || r->rkind != DRD_PATH) continue;
        const char *p = e->arena + r->path;
        int seen = 0;
        for (size_t j = 0; j < k && !seen; ++j) seen = (strcmp(out[j], p) == 0);
        if (!seen) out[k++] = p;
    }
    return k;
}

static int mod_cmp(const void *a, const void *b) {
    const rule *x = *(const rule *const *)a, *y = *(const rule *const *)b;
    if (x->ext != y->ext) return x->ext < y->ext ? -1 : 1;
    if (x->priority != y->priority) return x->priority > y->priority ? -1 : 1;
    return (x > y) - (x < y);
}

static size_t header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx,
                         char *out, size_t cap, int slow) {
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (e == NULL || req == NULL || req->url == NULL || e->n == 0 || (!slow && (!e->built || e->n_modify == 0))
        || (unsigned)req->type >= DNR_T_COUNT) return 0;
    ctx c;
    if (ctx_init(&c, req->url, req->initiator, req->type, req->method) != 0) return 0;
    modhits m;
    m.n = 0;
    c.mod = &m;
    best pe[DNR_MAX_EXTS], doc[DNR_MAX_EXTS];
    memset(pe, 0, sizeof pe);
    memset(doc, 0, sizeof doc);
    collect(e, &c, pe, 0, slow);
    if (m.n == 0) return 0;
    if (req->initiator != NULL && req->type != DNR_T_MAIN_FRAME) {
        ctx dc;
        if (ctx_init(&dc, req->initiator, NULL, DNR_T_MAIN_FRAME, "GET") == 0) collect(e, &dc, doc, 1, slow);
    }
    if (m.n > 1) qsort(m.r, m.n, sizeof *m.r, mod_cmp);
    char *one = (char *)malloc(HO_BLOCK_MAX);      /* what the current extension does, by itself */
    if (one == NULL) return 0;
    for (size_t i = 0; i < m.n;) {
        int x = m.r[i]->ext, may = ok == NULL || ok(ok_ctx, x);
        one[0] = '\0';
        for (; i < m.n && m.r[i]->ext == x; ++i) {
            const rule *r = m.r[i];
            if (!may || r->hdr[response] == SIZE_MAX || (pe[x].set && pe[x].prio >= r->priority)
                || (doc[x].set && doc[x].prio >= r->priority)) continue;
            ho_merge(one, HO_BLOCK_MAX, e->arena + r->hdr[response], 1);
        }
        /* Another extension's headers are its own: nothing is appended to them. */
        ho_merge(out, cap, one, 0);
    }
    free(one);
    return strlen(out);
}

size_t dnr_header_ops(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx,
                      char *out, size_t cap) {
    return header_ops(e, req, response != 0, ok, ok_ctx, out, cap, 0);
}

size_t dnr_header_ops_slow(const dnr_engine *e, const dnr_request *req, int response, dnr_ext_ok ok, void *ok_ctx,
                           char *out, size_t cap) {
    return header_ops(e, req, response != 0, ok, ok_ctx, out, cap, 1);
}
