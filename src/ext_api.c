/*
 * ext_api -- see include/ext_api.h and spec/ext_background.md 4b.
 */
#include "ext_api.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dnr_regex.h"
#include "ext_buf.h"
#include "ext_menu.h"
#include "json_lite.h"
#include "webext.h"

/* --- state --- */

typedef struct xa_kv { char *key; size_t klen; char *val; size_t vlen; } xa_kv;
typedef struct xa_area { xa_kv *v; size_t n, cap, bytes; } xa_area;
typedef struct xa_sl { char **v; size_t n; } xa_sl;

typedef struct xa_cs {
    char *id;
    xa_sl js, css, matches, exclude, inc_globs, exc_globs;
    uint32_t js_code, css_code;   /* bit i: entry i is source text, not a path */
    int   ns;               /* which API registered it: they do not see each other's (XA_NS_*) */
    wx_world world;
    char *metadata;         /* scriptMetadata, JSON */
    int   all_frames;       /* -1 unset */
    char  run_at[24];       /* "" unset */
} xa_cs;

enum { XA_NS_SCRIPTING = 0, XA_NS_LEGACY = 1, XA_NS_USER = 2 };   /* scripting.*, contentScripts.register, userScripts.* */

typedef struct xa_rule { long id; char *json; size_t len; } xa_rule;
typedef struct xa_rules { xa_rule *v; size_t n; } xa_rules;

typedef struct xa_ext {
    int      on;
    xa_area  area[3];       /* local, session, sync */
    xa_sl    perms, origins;
    xa_sl    rulesets;      /* declared ids */
    unsigned char *enabled; /* parallel to rulesets */
    xa_cs   *cs;
    size_t   ncs;
    xa_rules dyn, ses;
    uint32_t grant_id;      /* activeTab: the tab the user invoked the action on (0 none) */
    char    *grant_url;     /* ...and the URL it had then; the grant ends when it changes */
    char     version[XA_VERSION_MAX]; /* of the manifest; "" when it is not one */
    char     ran[XA_VERSION_MAX];     /* the version whose background last started in this profile */
    int      asked;         /* runtime.started was answered in this session */
    xc_action *act;         /* the toolbar button */
    xu_menu *menu;          /* contextMenus: NULL until the first item */
    int      menu_kept;     /* ...and they outlive the session: the background is not persistent */
} xa_ext;

typedef struct xa_framerec { uint32_t id; char *url; } xa_framerec;
typedef struct xa_tabrec {
    uint32_t     id;
    int          index, active, loading;
    int          committed;       /* the load in flight already delivered its document */
    uint64_t     doc;
    char        *url, *title, *pending;
    xa_framerec *fr;
    size_t       nfr;
} xa_tabrec;
typedef struct xa_tablist { xa_tabrec *v; size_t n; } xa_tablist;

struct xa_state {
    uint32_t caller;   /* xa_set_caller */ uint32_t next_tab; xa_ext e[XA_MAX_EXTS]; xa_tabrec *tabs; size_t ntabs; xa_tablist prev; };

static char *dupn(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *c = (char *)malloc(n + 1);
    if (c == NULL) return NULL;
    memcpy(c, s, n);
    c[n] = '\0';
    return c;
}

static const xa_tabrec *tab_of(const xa_tabrec *v, size_t n, uint32_t id) {
    for (size_t i = 0; i < n; ++i) if (v[i].id == id) return &v[i];
    return NULL;
}

static void tabs_free(xa_tablist *l) {
    for (size_t i = 0; i < l->n; ++i) {
        for (size_t k = 0; k < l->v[i].nfr; ++k) free(l->v[i].fr[k].url);
        free(l->v[i].fr);
        free(l->v[i].url);
        free(l->v[i].title);
        free(l->v[i].pending);
    }
    free(l->v);
    *l = (xa_tablist){ NULL, 0 };
}

static void sl_free(xa_sl *l) {
    for (size_t i = 0; i < l->n; ++i) free(l->v[i]);
    free(l->v);
    l->v = NULL;
    l->n = 0;
}

static int sl_add(xa_sl *l, const char *s, size_t n) {
    char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g);
    if (g == NULL) return -1;
    l->v = g;
    if ((l->v[l->n] = dupn(s, n)) == NULL) return -1;
    l->n++;
    return 0;
}

static int sl_has(const xa_sl *l, const char *s) {
    for (size_t i = 0; i < l->n; ++i) if (strcmp(l->v[i], s) == 0) return 1;
    return 0;
}

/* A JSON array of strings into l (replacing it). Non-strings or NUL inside: -1. */
static int sl_from(const jsl_doc *d, int node, xa_sl *l) {
    sl_free(l);
    if (jsl_type_of(d, node) != JSL_ARRAY) return -1;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t n = 0;
        const char *s = jsl_str(d, c, &n);
        if (s == NULL || strlen(s) != n || sl_add(l, s, n) != 0) return -1;
    }
    return 0;
}

static void put_sl(xb *b, const xa_sl *l) {
    xb_put(b, "[", 1);
    for (size_t i = 0; i < l->n; ++i) { if (i) xb_put(b, ",", 1); xb_str(b, l->v[i], strlen(l->v[i])); }
    xb_put(b, "]", 1);
}

static void area_free(xa_area *a) {
    for (size_t i = 0; i < a->n; ++i) { free(a->v[i].key); free(a->v[i].val); }
    free(a->v);
    memset(a, 0, sizeof *a);
}

static void cs_free(xa_cs *c) {
    free(c->id);
    sl_free(&c->js);
    sl_free(&c->css);
    sl_free(&c->matches);
    sl_free(&c->exclude);
    sl_free(&c->inc_globs);
    sl_free(&c->exc_globs);
    free(c->metadata);
    memset(c, 0, sizeof *c);
}

static void rules_free(xa_rules *r) {
    for (size_t i = 0; i < r->n; ++i) free(r->v[i].json);
    free(r->v);
    r->v = NULL;
    r->n = 0;
}

static void ext_clear(xa_ext *x) {
    for (int a = 0; a < 3; ++a) area_free(&x->area[a]);
    sl_free(&x->perms);
    sl_free(&x->origins);
    sl_free(&x->rulesets);
    free(x->enabled);
    for (size_t i = 0; i < x->ncs; ++i) cs_free(&x->cs[i]);
    free(x->cs);
    rules_free(&x->dyn);
    rules_free(&x->ses);
    free(x->grant_url);
    xu_free(x->menu);
    xc_free(x->act);
    memset(x, 0, sizeof *x);
}

xa_state *xa_new(void) { return (xa_state *)calloc(1, sizeof(xa_state)); }

void xa_free(xa_state *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < XA_MAX_EXTS; ++i) ext_clear(&s->e[i]);
    tabs_free(&s->prev);
    xa_tablist cur = { s->tabs, s->ntabs };
    tabs_free(&cur);
    free(s);
}

/* An MV2 permission that names hosts is an origin. */
static int is_origin(const char *p) {
    return strcmp(p, "<all_urls>") == 0 || strstr(p, "://") != NULL;
}

/* A manifest version: short, and safe to write between quotes. */
static int version_ok(const char *v, size_t n) {
    if (v == NULL || n == 0 || n >= XA_VERSION_MAX) return 0;
    for (size_t i = 0; i < n; ++i)
        if (!((v[i] >= '0' && v[i] <= '9') || (v[i] >= 'a' && v[i] <= 'z') || (v[i] >= 'A' && v[i] <= 'Z')
              || v[i] == '.' || v[i] == '-' || v[i] == '+' || v[i] == '_')) return 0;
    return 1;
}

int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len) {
    if (s == NULL || ext >= XA_MAX_EXTS || manifest == NULL) return -1;
    jsl_doc *d = jsl_parse(manifest, len, JSL_COMMENTS);
    if (d == NULL) return -1;
    xa_ext *x = &s->e[ext];
    ext_clear(x);
    int r = jsl_root(d), ok = jsl_type_of(d, r) == JSL_OBJECT;
    int lists[2] = { jsl_get(d, r, "permissions"), jsl_get(d, r, "host_permissions") };
    for (int k = 0; ok && k < 2; ++k) {
        if (jsl_type_of(d, lists[k]) != JSL_ARRAY) continue;
        for (int c = jsl_first(d, lists[k]); ok && c >= 0; c = jsl_next(d, c)) {
            size_t n = 0;
            const char *p = jsl_str(d, c, &n);
            if (p == NULL || strlen(p) != n) continue;
            xa_sl *to = (k == 1 || is_origin(p)) ? &x->origins : &x->perms;
            if (!sl_has(to, p) && sl_add(to, p, n) != 0) ok = 0;
        }
    }
    size_t vn = 0;
    const char *ver = jsl_str(d, jsl_get(d, r, "version"), &vn);
    if (version_ok(ver, vn)) memcpy(x->version, ver, vn);
    x->menu_kept = jsl_num(d, jsl_get(d, r, "manifest_version")) >= 3
                || jsl_type_of(d, jsl_get(d, jsl_get(d, r, "background"), "persistent")) == JSL_FALSE;
    if (ok && (x->act = xc_new(d, r)) == NULL) ok = 0;
    int rr = jsl_get(d, jsl_get(d, r, "declarative_net_request"), "rule_resources");
    if (ok && jsl_type_of(d, rr) == JSL_ARRAY) {
        x->enabled = (unsigned char *)calloc(jsl_len(d, rr) + 1, 1);
        if (x->enabled == NULL) ok = 0;
        for (int c = jsl_first(d, rr); ok && c >= 0; c = jsl_next(d, c)) {
            size_t n = 0;
            const char *id = jsl_str(d, jsl_get(d, c, "id"), &n);
            if (id == NULL || strlen(id) != n || sl_has(&x->rulesets, id)) continue;
            if (sl_add(&x->rulesets, id, n) != 0) { ok = 0; break; }
            x->enabled[x->rulesets.n - 1] = jsl_type_of(d, jsl_get(d, c, "enabled")) == JSL_TRUE;
        }
    }
    jsl_free(d);
    if (!ok) { ext_clear(x); return -1; }
    x->on = 1;
    return 0;
}

/* --- answers --- */

static void ok_json(xa_result *o, xb *b) {
    o->json = b->p;
    o->len = b->n;
    b->p = NULL;
}

static int fail(xa_result *o, const char *msg) {
    xb b = { 0 };
    xb_str(&b, msg, strlen(msg));
    if (b.bad) { free(b.p); return -1; }
    ok_json(o, &b);
    o->error = 1;
    return 0;
}

static int answer(xa_result *o, const char *json) {
    xb b = { 0 };
    xb_puts(&b, json);
    if (b.bad) { free(b.p); return -1; }
    ok_json(o, &b);
    return 0;
}

static int answer_b(xa_result *o, xb *b) {
    if (b->bad) { free(b->p); return -1; }
    ok_json(o, b);
    return 0;
}

/* --- storage --- */

static long area_find(const xa_area *a, const char *k, size_t kl) {
    for (size_t i = 0; i < a->n; ++i)
        if (a->v[i].klen == kl && memcmp(a->v[i].key, k, kl) == 0) return (long)i;
    return -1;
}

static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl) {
    if (!*first) xb_put(b, ",", 1);
    *first = 0;
    xb_str(b, k, kl);
    xb_put(b, ":", 1);
    xb_put(b, v, vl);
}

static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o) {
    xb b = { 0 };
    int first = 1;
    xb_put(&b, "{", 1);
    jsl_type t = arg < 0 ? JSL_NULL : jsl_type_of(d, arg);
    if (t == JSL_NULL) {
        for (size_t i = 0; i < a->n; ++i) put_kv(&b, &first, a->v[i].key, a->v[i].klen, a->v[i].val, a->v[i].vlen);
    } else if (t == JSL_STRING || t == JSL_ARRAY) {
        int one = t == JSL_STRING;
        for (int c = one ? arg : jsl_first(d, arg); c >= 0; c = one ? -1 : jsl_next(d, c)) {
            size_t kl = 0;
            const char *k = jsl_str(d, c, &kl);
            long i = k ? area_find(a, k, kl) : -1;
            if (i >= 0) put_kv(&b, &first, k, kl, a->v[i].val, a->v[i].vlen);
        }
    } else if (t == JSL_OBJECT) {
        for (int c = jsl_first(d, arg); c >= 0; c = jsl_next(d, c)) {
            size_t kl = 0;
            const char *k = jsl_key_of(d, c, &kl);
            long i = k ? area_find(a, k, kl) : -1;
            if (i >= 0) put_kv(&b, &first, k, kl, a->v[i].val, a->v[i].vlen);
            else {
                size_t vl = 0;
                char *v = jsl_write(d, c, &vl);
                if (v == NULL) { free(b.p); return -1; }
                put_kv(&b, &first, k, kl, v, vl);
                free(v);
            }
        }
    } else {
        free(b.p);
        return fail(o, "storage.get: keys must be null, a string, an array or an object");
    }
    xb_put(&b, "}", 1);
    return answer_b(o, &b);
}

/* One entry of a change set: "k":{"oldValue":o,"newValue":n} (either side may be absent). */
static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *nv, size_t nl) {
    xb_put(ch, ch->n > 1 ? "," : "", ch->n > 1);
    xb_str(ch, k, kl);
    xb_put(ch, ":{", 2);
    if (ov != NULL) { xb_puts(ch, "\"oldValue\":"); xb_put(ch, ov, ol); }
    if (ov != NULL && nv != NULL) xb_put(ch, ",", 1);
    if (nv != NULL) { xb_puts(ch, "\"newValue\":"); xb_put(ch, nv, nl); }
    xb_put(ch, "}", 1);
}

static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch) {
    if (jsl_type_of(d, arg) != JSL_OBJECT) return fail(o, "storage.set: the argument must be an object");
    /* the whole object fits, or nothing is written */
    size_t bytes = a->bytes, keys = a->n;
    for (int c = jsl_first(d, arg); c >= 0; c = jsl_next(d, c)) {
        size_t kl = 0, vl = 0;
        const char *k = jsl_key_of(d, c, &kl);
        if (k == NULL || memchr(k, '\0', kl) != NULL) return fail(o, "storage.set: bad key");
        char *v = jsl_write(d, c, &vl);
        if (v == NULL) return -1;
        free(v);
        long i = area_find(a, k, kl);
        size_t old = i >= 0 ? a->v[i].klen + a->v[i].vlen : 0;
        if (i < 0) ++keys;
        if (bytes - old > XA_MAX_AREA || kl + vl > XA_MAX_AREA - (bytes - old) || keys > XA_MAX_KEYS)
            return fail(o, "QuotaExceededError: storage quota exceeded");
        bytes = bytes - old + kl + vl;
    }
    for (int c = jsl_first(d, arg); c >= 0; c = jsl_next(d, c)) {
        size_t kl = 0, vl = 0;
        const char *k = jsl_key_of(d, c, &kl);
        char *v = jsl_write(d, c, &vl);
        if (v == NULL) return -1;
        long i = area_find(a, k, kl);
        size_t old = i >= 0 ? a->v[i].klen + a->v[i].vlen : 0;
        if (i >= 0) {
            if (a->v[i].vlen != vl || memcmp(a->v[i].val, v, vl) != 0)
                put_change(ch, k, kl, a->v[i].val, a->v[i].vlen, v, vl);
            free(a->v[i].val);
            a->v[i].val = v;
            a->v[i].vlen = vl;
        } else {
            if (a->n == a->cap) {
                size_t nc = a->cap ? a->cap * 2 : 16;
                xa_kv *g = (xa_kv *)realloc(a->v, nc * sizeof *g);
                if (g == NULL) { free(v); return -1; }
                a->v = g;
                a->cap = nc;
            }
            char *kk = dupn(k, kl);
            if (kk == NULL) { free(v); return -1; }
            a->v[a->n++] = (xa_kv){ kk, kl, v, vl };
            put_change(ch, k, kl, NULL, 0, v, vl);
        }
        a->bytes = a->bytes - old + kl + vl;
    }
    return answer(o, "null");
}

static void area_drop(xa_area *a, long i) {
    a->bytes -= a->v[i].klen + a->v[i].vlen;
    free(a->v[i].key);
    free(a->v[i].val);
    memmove(&a->v[i], &a->v[i + 1], (a->n - (size_t)i - 1) * sizeof a->v[0]);
    a->n--;
}

static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch) {
    jsl_type t = jsl_type_of(d, arg);
    if (t != JSL_STRING && t != JSL_ARRAY) return fail(o, "storage.remove: keys must be a string or an array");
    int one = t == JSL_STRING;
    for (int c = one ? arg : jsl_first(d, arg); c >= 0; c = one ? -1 : jsl_next(d, c)) {
        size_t kl = 0;
        const char *k = jsl_str(d, c, &kl);
        long i = k ? area_find(a, k, kl) : -1;
        if (i < 0) continue;
        put_change(ch, k, kl, a->v[i].val, a->v[i].vlen, NULL, 0);
        area_drop(a, i);
    }
    return answer(o, "null");
}

static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch) {
    if (strcmp(what, "set") == 0) return st_set(a, d, a0, o, ch);
    if (strcmp(what, "remove") == 0) return st_remove(a, d, a0, o, ch);
    for (size_t i = 0; i < a->n; ++i) put_change(ch, a->v[i].key, a->v[i].klen, a->v[i].val, a->v[i].vlen, NULL, 0);
    area_free(a);   /* clear */
    return answer(o, "null");
}

static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    static const char *const names[3] = { "local.", "session.", "sync." };
    int ai = -1;
    for (int i = 0; i < 3; ++i)
        if (strncmp(what, names[i], strlen(names[i])) == 0) { ai = i; what += strlen(names[i]); break; }
    if (ai < 0) return fail(o, "storage: no such area");
    xa_area *a = &x->area[ai];
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "get") == 0) return st_get(a, d, a0, o);
    if (strcmp(what, "set") == 0 || strcmp(what, "remove") == 0 || strcmp(what, "clear") == 0) {
        xb ch = { 0 };
        xb_put(&ch, "{", 1);
        int rc = st_op(a, what, d, a0, o, &ch);
        if (rc == 0 && !o->error && ch.n > 1 && !ch.bad) {
            xb m = { 0 };
            xb_puts(&m, "c\t0\t{\"area\":\"");
            xb_put(&m, names[ai], strlen(names[ai]) - 1);
            xb_puts(&m, "\",\"changes\":");
            xb_put(&m, ch.p, ch.n);
            xb_puts(&m, "}}");
            if (!m.bad) { o->changes = m.p; o->changes_len = m.n; o->changes_bg_only = ai == 1; }
            else free(m.p);
        }
        free(ch.p);
        return rc;
    }
    if (strcmp(what, "getKeys") == 0) {
        xb b = { 0 };
        xb_put(&b, "[", 1);
        for (size_t i = 0; i < a->n; ++i) { if (i) xb_put(&b, ",", 1); xb_str(&b, a->v[i].key, a->v[i].klen); }
        xb_put(&b, "]", 1);
        return answer_b(o, &b);
    }
    if (strcmp(what, "getBytesInUse") == 0) {
        char t[32];
        snprintf(t, sizeof t, "%zu", a->bytes);
        return answer(o, t);
    }
    if (strcmp(what, "setAccessLevel") == 0) return answer(o, "null");
    return fail(o, "storage: no such method");
}

/* --- permissions --- */

static int covers(const xa_sl *origins, const char *want) {
    if (sl_has(origins, want)) return 1;
    return sl_has(origins, "<all_urls>") || sl_has(origins, "*://*/*");
}

static int perm_has(const xa_ext *x, const jsl_doc *d, int arg) {
    int p = jsl_get(d, arg, "permissions"), q = jsl_get(d, arg, "origins");
    for (int c = jsl_first(d, p); c >= 0; c = jsl_next(d, c)) {
        const char *s = jsl_str(d, c, NULL);
        if (s == NULL || !sl_has(&x->perms, s)) return 0;
    }
    for (int c = jsl_first(d, q); c >= 0; c = jsl_next(d, c)) {
        const char *s = jsl_str(d, c, NULL);
        if (s == NULL || !covers(&x->origins, s)) return 0;
    }
    return 1;
}

static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "getAll") == 0) {
        xb b = { 0 };
        xb_puts(&b, "{\"permissions\":");
        put_sl(&b, &x->perms);
        xb_puts(&b, ",\"origins\":");
        put_sl(&b, &x->origins);
        xb_put(&b, "}", 1);
        return answer_b(o, &b);
    }
    if (strcmp(what, "contains") == 0 || strcmp(what, "request") == 0)
        return answer(o, jsl_type_of(d, a0) == JSL_OBJECT && perm_has(x, d, a0) ? "true" : "false");
    if (strcmp(what, "remove") == 0) return answer(o, "false");
    return fail(o, "permissions: no such method");
}

/* --- declarativeNetRequest --- */

static int rules_has(const xa_rules *r, long id) {
    for (size_t i = 0; i < r->n; ++i) if (r->v[i].id == id) return 1;
    return 0;
}

static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o) {
    int ids = jsl_get(d, filter, "ruleIds");
    xb b = { 0 };
    int first = 1;
    xb_put(&b, "[", 1);
    for (size_t i = 0; i < r->n; ++i) {
        int want = ids < 0;
        for (int c = jsl_first(d, ids); !want && c >= 0; c = jsl_next(d, c))
            want = jsl_type_of(d, c) == JSL_NUMBER && (long)jsl_num(d, c) == r->v[i].id;
        if (!want) continue;
        if (!first) xb_put(&b, ",", 1);
        first = 0;
        xb_put(&b, r->v[i].json, r->v[i].len);
    }
    xb_put(&b, "]", 1);
    return answer_b(o, &b);
}

static int is_regex_rule(const char *json) { return strstr(json, "\"regexFilter\":") != NULL; }

/* other: the extension's other run-time set; Chrome caps regex rules over dynamic + session. */
static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o) {
    if (jsl_type_of(d, opt) != JSL_OBJECT) return fail(o, "updateRules: the argument must be an object");
    int rm = jsl_get(d, opt, "removeRuleIds"), add = jsl_get(d, opt, "addRules");
    /* validate first: an invalid update changes nothing */
    size_t kept = r->n, adds = 0;
    for (int c = jsl_first(d, rm); c >= 0; c = jsl_next(d, c))
        if (jsl_type_of(d, c) == JSL_NUMBER && rules_has(r, (long)jsl_num(d, c))) kept--;
    for (int c = jsl_first(d, add); c >= 0; c = jsl_next(d, c), ++adds) {
        int idn = jsl_get(d, c, "id");
        if (jsl_type_of(d, c) != JSL_OBJECT || jsl_type_of(d, idn) != JSL_NUMBER || jsl_num(d, idn) < 1)
            return fail(o, "Rule with id must be an object with a positive integer id");
        long id = (long)jsl_num(d, idn);
        int removed = 0;
        for (int q = jsl_first(d, rm); q >= 0; q = jsl_next(d, q))
            if (jsl_type_of(d, q) == JSL_NUMBER && (long)jsl_num(d, q) == id) removed = 1;
        int dup = rules_has(r, id) && !removed;
        for (int c2 = jsl_first(d, add); !dup && c2 >= 0 && c2 != c; c2 = jsl_next(d, c2))
            dup = (long)jsl_num(d, jsl_get(d, c2, "id")) == id;
        if (dup) {
            char m[96];
            snprintf(m, sizeof m, "Rule with id %ld does not have a unique ID.", id);
            return fail(o, m);
        }
    }
    if (kept + adds > XA_MAX_RULES) return fail(o, "The number of rules exceeds the maximum");
    size_t nre = 0;
    for (size_t i = 0; i < other->n; ++i) nre += (size_t)is_regex_rule(other->v[i].json);
    for (size_t i = 0; i < r->n; ++i) {
        int gone = 0;
        for (int q = jsl_first(d, rm); q >= 0; q = jsl_next(d, q))
            if (jsl_type_of(d, q) == JSL_NUMBER && (long)jsl_num(d, q) == r->v[i].id) gone = 1;
        if (!gone) nre += (size_t)is_regex_rule(r->v[i].json);
    }
    for (int c = jsl_first(d, add); c >= 0; c = jsl_next(d, c))
        nre += (size_t)(jsl_get(d, jsl_get(d, c, "condition"), "regexFilter") >= 0);
    if (nre > XA_MAX_REGEX_RULES) return fail(o, "The number of regex rules exceeds the maximum");
    for (int c = jsl_first(d, rm); c >= 0; c = jsl_next(d, c)) {
        if (jsl_type_of(d, c) != JSL_NUMBER) continue;
        long id = (long)jsl_num(d, c);
        for (size_t i = 0; i < r->n; ++i)
            if (r->v[i].id == id) {
                free(r->v[i].json);
                memmove(&r->v[i], &r->v[i + 1], (r->n - i - 1) * sizeof r->v[0]);
                r->n--;
                break;
            }
    }
    if (adds > 0) {
        xa_rule *g = (xa_rule *)realloc(r->v, (r->n + adds) * sizeof *g);
        if (g == NULL) return -1;
        r->v = g;
        for (int c = jsl_first(d, add); c >= 0; c = jsl_next(d, c)) {
            size_t l = 0;
            char *j = jsl_write(d, c, &l);
            if (j == NULL) return -1;
            r->v[r->n++] = (xa_rule){ (long)jsl_num(d, jsl_get(d, c, "id")), j, l };
        }
    }
    o->rulesets_changed = 1;
    return answer(o, "null");
}

static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "getEnabledRulesets") == 0) {
        xb b = { 0 };
        int first = 1;
        xb_put(&b, "[", 1);
        for (size_t i = 0; i < x->rulesets.n; ++i) {
            if (!x->enabled[i]) continue;
            if (!first) xb_put(&b, ",", 1);
            first = 0;
            xb_str(&b, x->rulesets.v[i], strlen(x->rulesets.v[i]));
        }
        xb_put(&b, "]", 1);
        return answer_b(o, &b);
    }
    if (strcmp(what, "updateEnabledRulesets") == 0) {
        if (jsl_type_of(d, a0) != JSL_OBJECT) return fail(o, "updateEnabledRulesets: the argument must be an object");
        const char *keys[2] = { "disableRulesetIds", "enableRulesetIds" };
        for (int pass = 0; pass < 2; ++pass)      /* validate, then apply */
            for (int k = 0; k < 2; ++k)
                for (int c = jsl_first(d, jsl_get(d, a0, keys[k])); c >= 0; c = jsl_next(d, c)) {
                    const char *id = jsl_str(d, c, NULL);
                    size_t i = 0;
                    while (id != NULL && i < x->rulesets.n && strcmp(x->rulesets.v[i], id) != 0) ++i;
                    if (id == NULL || i == x->rulesets.n) {
                        char m[160];
                        snprintf(m, sizeof m, "Invalid ruleset id: %.100s.", id ? id : "?");
                        return fail(o, m);
                    }
                    if (pass == 1) x->enabled[i] = (unsigned char)k;
                }
        o->rulesets_changed = 1;
        return answer(o, "null");
    }
    if (strcmp(what, "getDynamicRules") == 0) return rules_get(&x->dyn, d, a0, o);
    if (strcmp(what, "getSessionRules") == 0) return rules_get(&x->ses, d, a0, o);
    if (strcmp(what, "updateDynamicRules") == 0) return rules_update(&x->dyn, &x->ses, d, a0, o);
    if (strcmp(what, "updateSessionRules") == 0) return rules_update(&x->ses, &x->dyn, d, a0, o);
    if (strcmp(what, "isRegexSupported") == 0) {   /* the same compiler the rules use (spec/dnr_regex.md) */
        size_t rl = 0;
        const char *re = jsl_str(d, jsl_get(d, a0, "regex"), &rl);
        if (re == NULL) return fail(o, "isRegexSupported: regex must be a string");
        drx *c = NULL;
        drx_status st = drx_compile(re, rl, jsl_type_of(d, jsl_get(d, a0, "isCaseSensitive")) != JSL_FALSE, &c);
        drx_free(c);
        if (st == DRX_OK) return answer(o, "{\"isSupported\":true}");
        return answer(o, st == DRX_ERR_MEMORY ? "{\"isSupported\":false,\"reason\":\"memoryLimitExceeded\"}"
                                              : "{\"isSupported\":false,\"reason\":\"syntaxError\"}");
    }
    if (strcmp(what, "getAvailableStaticRuleCount") == 0) return answer(o, "30000");
    if (strcmp(what, "getMatchedRules") == 0) return answer(o, "{\"rulesMatchedInfo\":[]}");
    if (strcmp(what, "setExtensionActionOptions") == 0) return answer(o, "null");
    return fail(o, "declarativeNetRequest: no such method");
}

/* --- scripting --- */

static long cs_find(const xa_ext *x, int ns, const char *id) {
    for (size_t i = 0; i < x->ncs; ++i) if (x->cs[i].ns == ns && strcmp(x->cs[i].id, id) == 0) return (long)i;
    return -1;
}

/* Fields present in the RegisteredContentScript object c, onto cs. */
/* A list of {file:path} / {code:text} into l; bit i of *code marks a text. 0 or -1. */
static int sources_from(const jsl_doc *d, int a, xa_sl *l, uint32_t *code) {
    if (jsl_type_of(d, a) != JSL_ARRAY || jsl_len(d, a) > WX_MAX_FILES) return -1;
    sl_free(l);
    *code = 0;
    for (int c = jsl_first(d, a); c >= 0; c = jsl_next(d, c)) {
        size_t n = 0;
        const char *p = jsl_str(d, jsl_get(d, c, "code"), &n);
        if (p != NULL) *code |= 1u << l->n;
        else if ((p = jsl_get_str(d, c, "file")) != NULL) {
            while (*p == '/') ++p;
            if (!wx_path_ok(p)) return -1;
            n = strlen(p);
        }
        if (p == NULL || strlen(p) != n || sl_add(l, p, n) != 0) return -1;
    }
    return 0;
}

static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why) {
    struct { const char *k; xa_sl *l; uint32_t *code; } f[6] = {
        { "js", &cs->js, &cs->js_code }, { "css", &cs->css, &cs->css_code }, { "matches", &cs->matches, NULL },
        { "excludeMatches", &cs->exclude, NULL }, { "includeGlobs", &cs->inc_globs, NULL }, { "excludeGlobs", &cs->exc_globs, NULL } };
    for (int i = 0; i < 6; ++i) {
        int n = jsl_get(d, c, f[i].k);
        if (n < 0 || jsl_type_of(d, n) == JSL_NULL) continue;
        if (f[i].code != NULL && cs->ns != XA_NS_SCRIPTING) {
            if (sources_from(d, n, f[i].l, f[i].code) != 0) { *why = "js and css are lists of {file} or {code}"; return -1; }
            continue;
        }
        if (sl_from(d, n, f[i].l) != 0) { *why = "a list field is not a list of strings"; return -1; }
        for (size_t k = 0; f[i].code != NULL && k < f[i].l->n; ++k) {
            char *p = f[i].l->v[k], *q = p;
            while (*q == '/') ++q;
            if (!wx_path_ok(q)) { *why = "a file path leaves the extension"; return -1; }
            memmove(p, q, strlen(q) + 1);
        }
    }
    int af = jsl_get(d, c, "allFrames");
    if (af >= 0) cs->all_frames = jsl_type_of(d, af) == JSL_TRUE;
    const char *ra = jsl_get_str(d, c, "runAt");
    if (ra != NULL) {
        if (strcmp(ra, "document_start") != 0 && strcmp(ra, "document_end") != 0 && strcmp(ra, "document_idle") != 0) {
            *why = "runAt is not a run_at value";
            return -1;
        }
        snprintf(cs->run_at, sizeof cs->run_at, "%s", ra);
    }
    const char *w = jsl_get_str(d, c, "world");
    if (w != NULL) {
        int main = strcmp(w, "MAIN") == 0, user = strcmp(w, "USER_SCRIPT") == 0;
        if (!main && (cs->ns == XA_NS_SCRIPTING ? strcmp(w, "ISOLATED") != 0 : !user)) { *why = "world is not an ExecutionWorld"; return -1; }
        cs->world = main ? WX_WORLD_MAIN : user ? WX_WORLD_USER : WX_WORLD_ISOLATED;
    }
    int md = jsl_get(d, c, "scriptMetadata");
    if (md >= 0) {
        free(cs->metadata);
        if ((cs->metadata = jsl_write(d, md, NULL)) == NULL) { *why = "out of memory"; return -1; }
    }
    return 0;
}

/* ["path",{"code":"..."}]; objs: a path is {"file":"path"}, as userScripts gives it back. */
static void put_sources(xb *b, const xa_sl *l, uint32_t code, int objs) {
    xb_put(b, "[", 1);
    for (size_t i = 0; i < l->n; ++i) {
        int text = i < 32 && (code >> i & 1u);
        if (i) xb_put(b, ",", 1);
        if (text || objs) xb_puts(b, text ? "{\"code\":" : "{\"file\":");
        xb_str(b, l->v[i], strlen(l->v[i]));
        if (text || objs) xb_put(b, "}", 1);
    }
    xb_put(b, "]", 1);
}

static void put_cs(xb *b, const xa_cs *c, int manifest) {
    static const char *const WORLD[3] = { "ISOLATED", "MAIN", "USER_SCRIPT" };
    xb_put(b, "{", 1);
    if (!manifest) { xb_puts(b, "\"id\":"); xb_str(b, c->id, strlen(c->id)); xb_put(b, ",", 1); }
    if (manifest) {
        xb_puts(b, "\"matches\":"); put_sl(b, &c->matches);
        if (c->exclude.n) { xb_puts(b, ",\"exclude_matches\":"); put_sl(b, &c->exclude); }
        if (c->inc_globs.n) { xb_puts(b, ",\"include_globs\":"); put_sl(b, &c->inc_globs); }
        if (c->exc_globs.n) { xb_puts(b, ",\"exclude_globs\":"); put_sl(b, &c->exc_globs); }
        if (c->css.n) { xb_puts(b, ",\"css\":"); put_sources(b, &c->css, c->css_code, 0); }
        if (c->js.n) { xb_puts(b, ",\"js\":"); put_sources(b, &c->js, c->js_code, 0); }
        if (c->world != WX_WORLD_ISOLATED) { xb_puts(b, ",\"world\":\""); xb_puts(b, WORLD[c->world]); xb_put(b, "\"", 1); }
        if (c->metadata != NULL) { xb_puts(b, ",\"metadata\":"); xb_puts(b, c->metadata); }
        if (c->all_frames >= 0) xb_puts(b, c->all_frames ? ",\"all_frames\":true" : ",\"all_frames\":false");
        if (c->run_at[0]) { xb_puts(b, ",\"run_at\":"); xb_str(b, c->run_at, strlen(c->run_at)); }
    } else {
        int any = 0;
        if (c->js.n) { xb_puts(b, "\"js\":"); put_sources(b, &c->js, c->js_code, c->ns == XA_NS_USER); any = 1; }
        if (c->css.n) { xb_puts(b, any ? ",\"css\":" : "\"css\":"); put_sl(b, &c->css); any = 1; }
        xb_puts(b, any ? ",\"matches\":" : "\"matches\":"); put_sl(b, &c->matches);
        if (c->exclude.n) { xb_puts(b, ",\"excludeMatches\":"); put_sl(b, &c->exclude); }
        if (c->inc_globs.n) { xb_puts(b, ",\"includeGlobs\":"); put_sl(b, &c->inc_globs); }
        if (c->exc_globs.n) { xb_puts(b, ",\"excludeGlobs\":"); put_sl(b, &c->exc_globs); }
        if (c->world != WX_WORLD_ISOLATED) { xb_puts(b, ",\"world\":\""); xb_puts(b, WORLD[c->world]); xb_put(b, "\"", 1); }
        if (c->all_frames >= 0) xb_puts(b, c->all_frames ? ",\"allFrames\":true" : ",\"allFrames\":false");
        if (c->run_at[0]) { xb_puts(b, ",\"runAt\":"); xb_str(b, c->run_at, strlen(c->run_at)); }
    }
    xb_put(b, "}", 1);
}

/* The registration paths stored as given (a leading '/' kept) for getRegisteredContentScripts. */
static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, int ns, xa_result *o) {
    if (jsl_type_of(d, list) != JSL_ARRAY) return fail(o, "scripting: the argument must be an array");
    size_t n = jsl_len(d, list);
    if (!update && x->ncs + n > XA_MAX_SCRIPTS) return fail(o, "scripting: too many registered scripts");
    xa_cs *tmp = (xa_cs *)calloc(n ? n : 1, sizeof *tmp);
    if (tmp == NULL) return -1;
    const char *why = NULL;
    size_t k = 0;
    for (int c = jsl_first(d, list); c >= 0 && why == NULL; c = jsl_next(d, c), ++k) {
        const char *id = jsl_get_str(d, c, "id");
        if (id == NULL || id[0] == '\0' || id[0] == '_') { why = "a script needs a non-empty id not starting with '_'"; break; }
        long at = cs_find(x, ns, id);
        for (size_t j = 0; j < k && at < 0 && !update; ++j) if (strcmp(tmp[j].id, id) == 0) at = 0;
        if (!update && at >= 0) { why = "Duplicate script ID"; break; }
        if (update && at < 0) { why = "No script with the given ID"; break; }
        tmp[k].all_frames = -1;
        tmp[k].ns = ns;
        if (ns == XA_NS_USER) tmp[k].world = WX_WORLD_USER;
        if ((tmp[k].id = dupn(id, strlen(id))) == NULL) { why = "out of memory"; break; }
        if (update) {   /* start from the registered one */
            const xa_cs *old = &x->cs[at];
            const xa_sl *src[6] = { &old->js, &old->css, &old->matches, &old->exclude, &old->inc_globs, &old->exc_globs };
            xa_sl *dst[6] = { &tmp[k].js, &tmp[k].css, &tmp[k].matches, &tmp[k].exclude, &tmp[k].inc_globs, &tmp[k].exc_globs };
            for (int i = 0; i < 6; ++i)
                for (size_t q = 0; q < src[i]->n; ++q) if (sl_add(dst[i], src[i]->v[q], strlen(src[i]->v[q])) != 0) why = "out of memory";
            tmp[k].all_frames = old->all_frames;
            tmp[k].world = old->world;
            tmp[k].js_code = old->js_code;
            tmp[k].css_code = old->css_code;
            if (old->metadata != NULL && (tmp[k].metadata = dupn(old->metadata, strlen(old->metadata))) == NULL) why = "out of memory";
            memcpy(tmp[k].run_at, old->run_at, sizeof tmp[k].run_at);
        }
        if (why == NULL && cs_take(d, c, &tmp[k], &why) == 0 && tmp[k].matches.n == 0) why = "a script needs matches";
        if (why == NULL && tmp[k].js.n == 0 && tmp[k].css.n == 0) why = "a script needs js or css";
    }
    if (why != NULL) {
        for (size_t j = 0; j < n; ++j) cs_free(&tmp[j]);
        free(tmp);
        return fail(o, why);
    }
    if (update) {
        for (size_t j = 0; j < n; ++j) {
            long at = cs_find(x, ns, tmp[j].id);
            cs_free(&x->cs[at]);
            x->cs[at] = tmp[j];
        }
    } else {
        xa_cs *g = (xa_cs *)realloc(x->cs, (x->ncs + n) * sizeof *g);
        if (g == NULL) { for (size_t j = 0; j < n; ++j) cs_free(&tmp[j]); free(tmp); return -1; }
        x->cs = g;
        memcpy(&x->cs[x->ncs], tmp, n * sizeof *tmp);
        x->ncs += n;
    }
    free(tmp);
    o->scripts_changed = 1;
    return answer(o, "null");
}

static int wanted(const jsl_doc *d, int filter, const char *id) {
    int ids = jsl_get(d, filter, "ids");
    if (ids < 0) return 1;
    for (int c = jsl_first(d, ids); c >= 0; c = jsl_next(d, c)) {
        const char *s = jsl_str(d, c, NULL);
        if (s != NULL && strcmp(s, id) == 0) return 1;
    }
    return 0;
}

/* May x run code in the document at url of tab t: a host permission covers it, or activeTab was
 * granted and it is the tab's own document or a frame of the same origin. "tabs" is no access. */
static int may_run(const xa_ext *x, const xa_tabrec *t, const char *url) {
    if (url == NULL) return 0;
    for (size_t i = 0; i < x->origins.n; ++i)
        if (wx_match_pattern(x->origins.v[i], url)) return 1;
    if (x->grant_id == 0 || t->id != x->grant_id || x->grant_url == NULL || strcmp(t->url, x->grant_url) != 0) return 0;
    if (strcmp(url, t->url) == 0) return 1;
    const char *h = strstr(t->url, "://");
    size_t n = h != NULL ? (size_t)(h - t->url) + 3 + strcspn(h + 3, "/?#") : 0;
    return n > 0 && strncmp(url, t->url, n) == 0 && strchr("/?#", url[n]) != NULL;   /* '\0' included */
}

/* A frame without a document of its own address has its parent's rights (about:blank, srcdoc). */
static const char *frame_url(const xa_tabrec *t, const xa_framerec *f) {
    return f->url[0] == '\0' || strncmp(f->url, "about:", 6) == 0 ? t->url : f->url;
}

int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid) {
    if (s == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on || uid == 0) return 0;
    for (size_t i = 0; i < s->ntabs; ++i) {
        const xa_tabrec *t = &s->tabs[i];
        if (t->id == uid) return may_run(&s->e[ext], t, t->url);
        for (size_t k = 0; k < t->nfr; ++k)
            if (t->fr[k].id == uid) return may_run(&s->e[ext], t, frame_url(t, &t->fr[k]));
    }
    return 0;
}

static void add_target(xa_result *o, uint32_t uid, uint32_t frame) {
    for (size_t i = 0; i < o->n_targets; ++i) if (o->targets[i] == uid) return;
    o->targets[o->n_targets] = uid;
    o->frames[o->n_targets++] = frame;
}

#define XA_NO_ACCESS "Cannot access contents of the page. Extension manifest must request permission to access the respective host."

/* executeScript / insertCSS / removeCSS: Chrome's InjectionDetails / CSSInjection. "code" is what
 * the worker built from func+args (the parent never sees a function). Tabs and frames are window uids. */
static int inject(const xa_state *s, const xa_ext *x, const jsl_doc *d, int det, int css, xa_result *o) {
    if (jsl_type_of(d, det) != JSL_OBJECT) return fail(o, "scripting: the argument must be an object");
    int tg = jsl_get(d, det, "target"), tab = jsl_get(d, tg, "tabId"), fr = jsl_get(d, tg, "frameIds");
    if (jsl_type_of(d, tab) != JSL_NUMBER || jsl_num(d, tab) < 1 || jsl_num(d, tab) > 4294967295.0)
        return fail(o, "scripting: target.tabId must be a tab id");
    uint32_t tid = (uint32_t)jsl_num(d, tab);
    const xa_tabrec *t = tab_of(s->tabs, s->ntabs, tid);
    if (t == NULL) return fail(o, "No tab with that id");
    int all = jsl_type_of(d, jsl_get(d, tg, "allFrames")) == JSL_TRUE;
    if (all && fr >= 0) return fail(o, "scripting: allFrames and frameIds cannot both be given");
    if (fr < 0) {
        if (may_run(x, t, t->url)) add_target(o, tid, 0);
        for (size_t k = 0; all && k < t->nfr && o->n_targets < XA_MAX_TARGETS; ++k)
            if (may_run(x, t, frame_url(t, &t->fr[k]))) add_target(o, t->fr[k].id, t->fr[k].id);
        if (o->n_targets == 0) return fail(o, XA_NO_ACCESS);
    }
    for (int c = jsl_first(d, fr); c >= 0; c = jsl_next(d, c)) {
        if (jsl_type_of(d, c) != JSL_NUMBER || jsl_num(d, c) < 0 || jsl_num(d, c) > 4294967295.0) return fail(o, "scripting: bad frame id");
        if (o->n_targets >= XA_MAX_TARGETS) return fail(o, "scripting: too many frames");
        uint32_t f = (uint32_t)jsl_num(d, c);
        const char *u = f == 0 || f == tid ? t->url : NULL;
        for (size_t k = 0; u == NULL && k < t->nfr; ++k) if (t->fr[k].id == f) u = frame_url(t, &t->fr[k]);
        if (u == NULL) return fail(o, "No frame with that id in the tab");
        if (!may_run(x, t, u)) return fail(o, XA_NO_ACCESS);
        add_target(o, f == 0 ? tid : f, f == tid ? 0 : f);
    }
    if (o->n_targets == 0) return fail(o, "scripting: frameIds is empty");
    int files = jsl_get(d, det, "files");
    for (int c = jsl_first(d, files); c >= 0; c = jsl_next(d, c)) {
        size_t n = 0;
        const char *p = jsl_str(d, c, &n);
        if (p == NULL || strlen(p) != n) return fail(o, "scripting: files must be strings");
        while (*p == '/') { ++p; --n; }
        if (!wx_path_ok(p)) return fail(o, "scripting: a file path leaves the extension");
        if (o->n_files >= XA_MAX_FILES) return fail(o, "scripting: too many files");
        if ((o->files[o->n_files] = dupn(p, n)) == NULL) return -1;
        o->n_files++;
    }
    size_t cl = 0;
    const char *code = jsl_str(d, jsl_get(d, det, css ? "css" : "code"), &cl);
    if (code != NULL) {
        if (cl > XA_MAX_INJECT) return fail(o, "scripting: the code is too large");
        if ((o->code = dupn(code, cl)) == NULL) return -1;
        o->code_len = cl;
    }
    if (o->n_files == 0 && o->code == NULL) return fail(o, css ? "scripting: insertCSS needs css or files" : "scripting: executeScript needs func or files");
    const char *org = jsl_get_str(d, det, "origin");
    o->inject_css = css && org != NULL && strcmp(org, "USER") == 0 ? 2 : css;
    if (css) return answer(o, "null");
    const char *wd = jsl_get_str(d, det, "world");
    o->inject_main = wd != NULL && strcmp(wd, "MAIN") == 0;
    return answer(o, "null");   /* the caller answers when the windows have (ext_inject) */
}

static int cs_list(const xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o) {
    xb b = { 0 };
    int first = 1;
    xb_put(&b, "[", 1);
    for (size_t i = 0; i < x->ncs; ++i) {
        if (x->cs[i].ns != ns || !wanted(d, a0, x->cs[i].id)) continue;
        if (!first) xb_put(&b, ",", 1);
        first = 0;
        put_cs(&b, &x->cs[i], 0);
    }
    xb_put(&b, "]", 1);
    return answer_b(o, &b);
}

static int cs_unregister(xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o) {
    size_t w = 0;
    for (size_t i = 0; i < x->ncs; ++i) {
        if (x->cs[i].ns == ns && wanted(d, a0, x->cs[i].id)) cs_free(&x->cs[i]);
        else x->cs[w++] = x->cs[i];
    }
    x->ncs = w;
    o->scripts_changed = 1;
    return answer(o, "null");
}

static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "executeScript") == 0) return inject(s, x, d, a0, 0, o);
    if (strcmp(what, "insertCSS") == 0) return inject(s, x, d, a0, 1, o);
    if (strcmp(what, "removeCSS") == 0) { o->inject_remove = 1; return inject(s, x, d, a0, 1, o); }
    if (strcmp(what, "registerContentScripts") == 0) return cs_register(x, d, a0, 0, XA_NS_SCRIPTING, o);
    if (strcmp(what, "updateContentScripts") == 0) return cs_register(x, d, a0, 1, XA_NS_SCRIPTING, o);
    if (strcmp(what, "getRegisteredContentScripts") == 0) return cs_list(x, d, a0, XA_NS_SCRIPTING, o);
    if (strcmp(what, "unregisterContentScripts") == 0) return cs_unregister(x, d, a0, XA_NS_SCRIPTING, o);
    return fail(o, "scripting: no such method");
}

/* contentScripts.* (Firefox MV2, with its userScripts.register) and userScripts.* (MV3). */
static int registered(xa_ext *x, const char *what, int ns, const jsl_doc *d, int args, xa_result *o) {
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "register") == 0) return cs_register(x, d, a0, 0, ns, o);
    if (strcmp(what, "update") == 0) return cs_register(x, d, a0, 1, ns, o);
    if (strcmp(what, "getScripts") == 0) return cs_list(x, d, a0, ns, o);
    if (strcmp(what, "unregister") == 0) return cs_unregister(x, d, a0, ns, o);
    return fail(o, "scripts: no such method");
}

/* get/getKeys display paths: getRegisteredContentScripts answers the paths as registered. The
 * manifest form drops the leading '/' (done at registration, so both agree on the file). */

/* --- tabs --- */

/* Chrome: a tab's url and title are the extension's to see with "tabs" or a host permission
 * covering that URL. */
static int tab_visible(const xa_ext *x, const xa_tabrec *t) {
    const char *url = t->url;
    if (sl_has(&x->perms, "tabs")) return 1;
    if (x->grant_id != 0 && t->id == x->grant_id && x->grant_url != NULL && url != NULL
        && strcmp(url, x->grant_url) == 0) return 1;   /* activeTab, while the tab stays put */
    for (size_t i = 0; url != NULL && i < x->origins.n; ++i)
        if (wx_match_pattern(x->origins.v[i], url)) return 1;
    return 0;
}

static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t) {
    char head[96];
    snprintf(head, sizeof head, "{\"id\":%u,\"index\":%d,\"windowId\":1,", (unsigned)t->id, t->index);
    xb_puts(b, head);
    xb_puts(b, t->active ? "\"active\":true,\"highlighted\":true," : "\"active\":false,\"highlighted\":false,");
    xb_puts(b, "\"pinned\":false,\"incognito\":false,\"discarded\":false,\"audible\":false,\"status\":");
    xb_puts(b, t->loading ? "\"loading\"" : "\"complete\"");
    if (tab_visible(x, t)) {
        xb_puts(b, ",\"url\":");
        xb_str(b, t->url, strlen(t->url));
        xb_puts(b, ",\"title\":");
        xb_str(b, t->title, strlen(t->title));
    }
    xb_put(b, "}", 1);
}

/* 1 when tab t passes every filter of tabs.query's queryInfo q we know; an unknown one is ignored. */
static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q) {
    int n;
    if ((n = jsl_get(d, q, "active")) >= 0 && (jsl_type_of(d, n) == JSL_TRUE) != (t->active != 0)) return 0;
    if ((n = jsl_get(d, q, "highlighted")) >= 0 && (jsl_type_of(d, n) == JSL_TRUE) != (t->active != 0)) return 0;
    if ((n = jsl_get(d, q, "index")) >= 0 && jsl_num(d, n) != (double)t->index) return 0;
    if ((n = jsl_get(d, q, "windowId")) >= 0 && jsl_num(d, n) != 1 && jsl_num(d, n) != -2) return 0;
    static const char *const never[] = { "pinned", "audible", "muted", "discarded", "incognito" };
    for (size_t i = 0; i < sizeof never / sizeof never[0]; ++i)
        if ((n = jsl_get(d, q, never[i])) >= 0 && jsl_type_of(d, n) == JSL_TRUE) return 0;
    const char *st = jsl_get_str(d, q, "status");
    if (st != NULL && strcmp(st, t->loading ? "loading" : "complete") != 0) return 0;
    int u = jsl_get(d, q, "url"), ti = jsl_get(d, q, "title");
    if ((u >= 0 || ti >= 0) && !tab_visible(x, t)) return 0;
    if (u >= 0) {
        int one = jsl_type_of(d, u) == JSL_STRING, hit = 0;
        for (int c = one ? u : jsl_first(d, u); c >= 0 && !hit; c = one ? -1 : jsl_next(d, c)) {
            const char *p = jsl_str(d, c, NULL);
            hit = p != NULL && wx_match_pattern(p, t->url);
        }
        if (!hit) return 0;
    }
    const char *tp = ti >= 0 ? jsl_str(d, ti, NULL) : NULL;
    if (ti >= 0 && (tp == NULL || !wx_glob(tp, t->title))) return 0;
    return 1;
}

/* The tab a tabs.* call names: its number, or (absent/null) the active tab. NULL: none. */
static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a) {
    int t = a >= 0 ? jsl_type_of(d, a) : JSL_NULL;
    if (t != JSL_NULL && t != JSL_NUMBER) return NULL;
    for (size_t i = 0; i < s->ntabs; ++i) {
        if (t == JSL_NULL ? s->tabs[i].active : (double)s->tabs[i].id == jsl_num(d, a)) return &s->tabs[i];
    }
    return NULL;
}

/* A URL an extension may open in a tab (Chrome's tabs.create/update): an absolute http(s) or
 * extension URL as given, or a path inside its own package (leading '/' dropped). Every other
 * scheme -- javascript:, file:, data:, about: -- is refused. 0 and *out owned, or -1. */
static int tab_url(const char *u, size_t n, char **out) {
    *out = NULL;
    static const char *const abs[] = { "https://", "http://", "moz-extension://", "chrome-extension://" };
    for (size_t i = 0; i < sizeof abs / sizeof abs[0]; ++i) {
        size_t k = strlen(abs[i]);
        if (n > k && strncasecmp(u, abs[i], k) == 0) return (*out = dupn(u, n)) != NULL ? 0 : -1;
    }
    size_t p = 0;
    while (p < n && u[p] != '?' && u[p] != '#') {
        if (u[p] == ':') return -1;   /* a scheme of its own */
        ++p;
    }
    size_t lead = (n > 0 && u[0] == '/') ? 1 : 0;
    char *path = dupn(u + lead, p - lead);
    int ok = path != NULL && p > lead && wx_path_ok(path);
    free(path);
    if (!ok) return -1;
    return (*out = dupn(u + lead, n - lead)) != NULL ? 0 : -1;
}

/* The "url" of a tabs.create/update properties object: 0 (absent: *out NULL), or -1 (bad). */
static int props_url(const jsl_doc *d, int props, char **out) {
    *out = NULL;
    int u = props >= 0 ? jsl_get(d, props, "url") : -1;
    if (u < 0) return 0;
    size_t n = 0;
    const char *v = jsl_type_of(d, u) == JSL_STRING ? jsl_str(d, u, &n) : NULL;
    return v != NULL ? tab_url(v, n, out) : -1;
}

/* The Tab tabs.create resolves with, before the window opened it: right of the active one. The caller
 * chose the address, so it may read it back. */
static void put_new_tab(xb *b, const xa_state *s, const xa_ext *x, const char *url, int front) {
    char title[] = "";
    xa_tabrec t = { 0 };
    t.id = s->next_tab;
    for (size_t i = 0; i < s->ntabs; ++i) if (s->tabs[i].active) t.index = s->tabs[i].index + 1;
    t.active = front;
    t.loading = 1;
    t.title = title;
    char none[] = "about:blank";
    char *own = url != NULL ? dupn(url, strlen(url)) : NULL;
    t.url = own != NULL ? own : none;
    put_tab(b, x, &t);
    if (!tab_visible(x, &t) && url != NULL && !b->bad && b->n > 0) {
        --b->n;                                   /* reopen the object: "}" */
        xb_puts(b, ",\"url\":");
        xb_str(b, url, strlen(url));
        xb_puts(b, "}");
    }
    free(own);
}

static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    int a0 = jsl_at(d, args, 0);
    if (strcmp(what, "reload") == 0 || strcmp(what, "remove") == 0) {
        const xa_tabrec *t = tab_arg(s, d, a0);
        if (t == NULL) return fail(o, "No tab with this id.");
        o->tab_op = what[2] == 'l' ? XA_TAB_RELOAD : XA_TAB_REMOVE;
        o->tab_id = t->id;
        return answer(o, "null");
    }
    if (strcmp(what, "goBack") == 0 || strcmp(what, "goForward") == 0) {
        const xa_tabrec *t = tab_arg(s, d, a0);
        if (t == NULL) return fail(o, "No tab with this id.");
        o->tab_op = what[2] == 'B' ? XA_TAB_BACK : XA_TAB_FORWARD;
        o->tab_id = t->id;
        return answer(o, "null");
    }
    if (strcmp(what, "update") == 0 || strcmp(what, "create") == 0) {
        int create = what[0] == 'c';
        int props = create ? a0 : (a0 >= 0 && jsl_type_of(d, a0) == JSL_OBJECT ? a0 : jsl_at(d, args, 1));
        const xa_tabrec *t = create ? NULL : tab_arg(s, d, (a0 >= 0 && jsl_type_of(d, a0) == JSL_OBJECT) ? -1 : a0);
        if (props >= 0 && jsl_type_of(d, props) != JSL_OBJECT) return fail(o, "tabs: the properties must be an object");
        if (!create && t == NULL) return fail(o, "No tab with this id.");
        char *url = NULL;
        if (props_url(d, props, &url) != 0) return fail(o, "Illegal URL");
        int act = props >= 0 ? jsl_get(d, props, "active") : -1;
        if (act < 0 && props >= 0) act = jsl_get(d, props, create ? "selected" : "highlighted");
        int front = act >= 0 ? jsl_type_of(d, act) == JSL_TRUE : create;
        if (create || url != NULL || (front && !t->active)) {
            o->tab_op = create ? XA_TAB_CREATE : url != NULL ? XA_TAB_NAVIGATE : XA_TAB_FOCUS;
            o->tab_id = create ? s->next_tab : t->id;
            o->tab_front = front;
            o->tab_url = url;
        }
        xb b = { 0 };
        if (create) {
            if (s->next_tab == 0) return answer(o, "null");
            put_new_tab(&b, s, x, url, front);
            return answer_b(o, &b);
        }
        put_tab(&b, x, t);
        return answer_b(o, &b);
    }
    if (strcmp(what, "query") == 0) {
        if (a0 >= 0 && jsl_type_of(d, a0) != JSL_OBJECT) return fail(o, "tabs.query: the argument must be an object");
        xb b = { 0 };
        int first = 1;
        xb_put(&b, "[", 1);
        for (size_t i = 0; i < s->ntabs; ++i) {
            if (a0 >= 0 && !tab_passes(x, &s->tabs[i], d, a0)) continue;
            if (!first) xb_put(&b, ",", 1);
            first = 0;
            put_tab(&b, x, &s->tabs[i]);
        }
        xb_put(&b, "]", 1);
        return answer_b(o, &b);
    }
    if (strcmp(what, "get") == 0) {
        double id = jsl_type_of(d, a0) == JSL_NUMBER ? jsl_num(d, a0) : -1;
        for (size_t i = 0; i < s->ntabs; ++i)
            if ((double)s->tabs[i].id == id) {
                xb b = { 0 };
                put_tab(&b, x, &s->tabs[i]);
                return answer_b(o, &b);
            }
        char m[64];
        snprintf(m, sizeof m, "No tab with id: %.0f.", id);
        return fail(o, m);
    }
    if (strcmp(what, "getCurrent") == 0) {
        for (size_t i = 0; s->caller != 0 && i < s->ntabs; ++i)
            if (s->tabs[i].id == s->caller) {
                xb b = { 0 };
                put_tab(&b, x, &s->tabs[i]);
                return answer_b(o, &b);
            }
        return answer(o, "null");   /* not in a tab: undefined to the caller */
    }
    return fail(o, "tabs: no such method");
}

static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t);

static int tab_same(const xa_tabrec *a, const xa_tab *b) {
    if (a->id != b->id || a->index != b->index || a->active != b->active || a->loading != (b->loading != 0) || a->doc != b->doc
        || a->nfr != b->nframes || strcmp(a->url, b->url ? b->url : "") != 0 || strcmp(a->title, b->title ? b->title : "") != 0
        || strcmp(a->pending, b->pending ? b->pending : "") != 0) return 0;
    for (size_t i = 0; i < a->nfr; ++i)
        if (a->fr[i].id != b->frames[i].id || strcmp(a->fr[i].url, b->frames[i].url ? b->frames[i].url : "") != 0) return 0;
    return 1;
}

static char *dups(const char *t) { return dupn(t ? t : "", t ? strlen(t) : 0); }

int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n) {
    if (s == NULL || n > XA_MAX_TABS || (n > 0 && t == NULL)) return -1;
    int same = n == s->ntabs;
    for (size_t i = 0; i < n; ++i) {
        if (t[i].nframes > XA_MAX_FRAMES || (t[i].nframes > 0 && t[i].frames == NULL)) return -1;
        same = same && tab_same(&s->tabs[i], &t[i]);
    }
    if (same) return 0;
    xa_tablist l = { n ? (xa_tabrec *)calloc(n, sizeof *l.v) : NULL, n };
    int bad = n > 0 && l.v == NULL;
    if (bad) l.n = 0;
    for (size_t i = 0; i < l.n && !bad; ++i) {
        xa_tabrec *r = &l.v[i];
        const xa_tabrec *o = tab_of(s->tabs, s->ntabs, t[i].id);
        r->id = t[i].id;
        r->index = t[i].index;
        r->active = t[i].active;
        r->loading = t[i].loading != 0;
        r->doc = t[i].doc;
        r->committed = (o != NULL && o->loading && o->committed) || (o != NULL && o->doc != t[i].doc);
        r->url = dups(t[i].url);
        r->title = dups(t[i].title);
        r->pending = dups(t[i].pending);
        r->fr = t[i].nframes ? (xa_framerec *)calloc(t[i].nframes, sizeof *r->fr) : NULL;
        bad = r->url == NULL || r->title == NULL || r->pending == NULL || (t[i].nframes && r->fr == NULL);
        for (size_t k = 0; !bad && k < t[i].nframes; ++k) {
            r->fr[k].id = t[i].frames[k].id;
            r->fr[k].url = dups(t[i].frames[k].url);
            r->nfr = k + 1;
            bad = r->fr[k].url == NULL;
        }
    }
    if (bad) { tabs_free(&l); return -1; }
    tabs_free(&s->prev);
    s->prev = (xa_tablist){ s->tabs, s->ntabs };
    s->tabs = l.v;
    s->ntabs = l.n;
    for (size_t i = 0; i < s->prev.n; ++i) actions_follow(s, &s->prev.v[i], tab_of(s->tabs, s->ntabs, s->prev.v[i].id));
    return 1;
}

/* --- events: the difference between two tab lists --- */

typedef struct evs { xb b; const xa_ext *x; int n, nav; } evs;

static void ev_open(evs *e, const char *name) {
    xb_puts(&e->b, e->n++ ? ",[\"" : "[\"");
    xb_puts(&e->b, name);
    xb_puts(&e->b, "\",[");
}
static void ev_close(evs *e) { xb_puts(&e->b, "]]"); }

static void put_nav(xb *b, uint32_t tab, uint32_t frame, const char *url) {
    char h[96];
    snprintf(h, sizeof h, "{\"tabId\":%u,\"frameId\":%u,\"parentFrameId\":%d,\"url\":", (unsigned)tab, (unsigned)frame, frame ? 0 : -1);
    xb_puts(b, h);
    xb_str(b, url, strlen(url));
}

static void ev_nav(evs *e, const char *name, uint32_t tab, uint32_t frame, const char *url) {
    if (!e->nav) return;
    ev_open(e, name);
    put_nav(&e->b, tab, frame, url);
    xb_puts(&e->b, "}");
    ev_close(e);
}

/* tabs.onUpdated(id, {status, url, title}, tab): an address or title ext may not see is left out,
 * and with it an event that would say nothing. */
static void ev_updated(evs *e, const xa_tabrec *t, const char *status, int url, int title) {
    int see = tab_visible(e->x, t), k = 0;
    if (status == NULL && !(see && (url || title))) return;
    char h[32];
    ev_open(e, "tabs.onUpdated");
    snprintf(h, sizeof h, "%u,{", (unsigned)t->id);
    xb_puts(&e->b, h);
    if (status != NULL) { xb_puts(&e->b, "\"status\":\""); xb_puts(&e->b, status); xb_puts(&e->b, "\""); k = 1; }
    if (see && url) { xb_puts(&e->b, k ? ",\"url\":" : "\"url\":"); xb_str(&e->b, t->url, strlen(t->url)); k = 1; }
    if (see && title) { xb_puts(&e->b, k ? ",\"title\":" : "\"title\":"); xb_str(&e->b, t->title, strlen(t->title)); }
    xb_puts(&e->b, "},");
    put_tab(&e->b, e->x, t);
    ev_close(e);
}

static void ev_tab(evs *e, const xa_tabrec *o, const xa_tabrec *t) {
    static const xa_tabrec blank = { .url = (char *)"", .title = (char *)"", .pending = (char *)"" };
    int fresh = o == NULL;
    if (fresh) {
        ev_open(e, "tabs.onCreated");
        put_tab(&e->b, e->x, t);
        ev_close(e);
        o = &blank;
    }
    const char *going = t->pending[0] ? t->pending : t->url;
    int came = fresh ? t->doc != 0 && !t->loading : t->doc != o->doc;
    int url = !fresh && strcmp(o->url, t->url) != 0;
    if ((came && !o->loading) || (!came && t->loading && !o->loading)) ev_nav(e, "webNavigation.onBeforeNavigate", t->id, 0, came ? t->url : going);
    if (came) {
        ev_nav(e, "webNavigation.onCommitted", t->id, 0, t->url);
        ev_updated(e, t, "loading", 1, 0);
    } else if (t->loading && !o->loading) {
        ev_updated(e, t, "loading", 0, 0);
    } else if (url) {
        size_t h = strcspn(o->url, "#");
        int frag = h == strcspn(t->url, "#") && memcmp(o->url, t->url, h) == 0;
        ev_nav(e, frag ? "webNavigation.onReferenceFragmentUpdated" : "webNavigation.onHistoryStateUpdated", t->id, 0, t->url);
        ev_updated(e, t, NULL, 1, 0);
    }
    if (!fresh && strcmp(o->title, t->title) != 0) ev_updated(e, t, NULL, 0, 1);
    for (size_t i = 0; i < t->nfr; ++i) {
        size_t k = 0;
        while (k < o->nfr && !(o->fr[k].id == t->fr[i].id && strcmp(o->fr[k].url, t->fr[i].url) == 0)) ++k;
        if (k < o->nfr) continue;
        static const char *const all[] = { "webNavigation.onBeforeNavigate", "webNavigation.onCommitted",
                                           "webNavigation.onDOMContentLoaded", "webNavigation.onCompleted" };
        for (size_t j = 0; j < sizeof all / sizeof all[0]; ++j) ev_nav(e, all[j], t->id, t->fr[i].id, t->fr[i].url);
    }
    if (!t->loading && (came || o->loading)) {
        int ok = came || o->committed;
        ev_nav(e, ok ? "webNavigation.onDOMContentLoaded" : "webNavigation.onErrorOccurred", t->id, 0,
               ok ? t->url : (o->pending[0] ? o->pending : o->url));
        ev_updated(e, t, "complete", 0, 0);
        if (ok) ev_nav(e, "webNavigation.onCompleted", t->id, 0, t->url);
    }
}

char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len) {
    if (len != NULL) *len = 0;
    if (s == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return NULL;
    evs e = { { 0 }, &s->e[ext], 0, sl_has(&s->e[ext].perms, "webNavigation") };
    char h[96];
    xb_puts(&e.b, "n\t0\t[");
    uint32_t was = 0, is = 0;
    for (size_t i = 0; i < s->prev.n; ++i) {
        if (s->prev.v[i].active) was = s->prev.v[i].id;
        if (tab_of(s->tabs, s->ntabs, s->prev.v[i].id) != NULL) continue;
        ev_open(&e, "tabs.onRemoved");
        snprintf(h, sizeof h, "%u,{\"windowId\":1,\"isWindowClosing\":false}", (unsigned)s->prev.v[i].id);
        xb_puts(&e.b, h);
        ev_close(&e);
    }
    for (size_t i = 0; i < s->ntabs; ++i) {
        if (s->tabs[i].active) is = s->tabs[i].id;
        ev_tab(&e, tab_of(s->prev.v, s->prev.n, s->tabs[i].id), &s->tabs[i]);
    }
    if (is != 0 && is != was) {
        ev_open(&e, "tabs.onActivated");
        snprintf(h, sizeof h, "{\"tabId\":%u,\"windowId\":1", (unsigned)is);
        xb_puts(&e.b, h);
        if (tab_of(s->tabs, s->ntabs, was) != NULL) { snprintf(h, sizeof h, ",\"previousTabId\":%u", (unsigned)was); xb_puts(&e.b, h); }
        xb_puts(&e.b, "}");
        ev_close(&e);
    }
    xb_puts(&e.b, "]");
    if (e.b.bad || e.n == 0) { free(e.b.p); return NULL; }
    if (len != NULL) *len = e.b.n;
    return e.b.p;
}

char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len) {
    if (len != NULL) *len = 0;
    const xa_tabrec *t = s != NULL ? tab_of(s->tabs, s->ntabs, id) : NULL;
    if (t == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return NULL;
    xb b = { 0 };
    xb_puts(&b, "n\t0\t[[\"action.onClicked\",[");
    put_tab(&b, &s->e[ext], t);
    xb_puts(&b, "]]]");
    if (b.bad) { free(b.p); return NULL; }
    if (len != NULL) *len = b.n;
    return b.p;
}

/* notifications.create(title, message): one line of text for the window, control bytes blanked. */
static int notify(const xa_ext *x, const jsl_doc *d, int args, xa_result *o) {
    if (!sl_has(&x->perms, "notifications")) return fail(o, "notifications: the permission is missing");
    const char *t = jsl_str(d, jsl_at(d, args, 0), NULL), *m = jsl_str(d, jsl_at(d, args, 1), NULL);
    if (t == NULL || m == NULL) return fail(o, "notifications: title and message must be strings");
    xb b = { 0 };
    xb_puts(&b, t);
    xb_puts(&b, *t && *m ? ": " : "");
    xb_puts(&b, m);
    if (b.bad) { free(b.p); return fail(o, "notifications: too long"); }
    for (size_t i = 0; i < b.n; ++i) if ((unsigned char)b.p[i] < 0x20 || b.p[i] == 0x7f) b.p[i] = ' ';
    o->notice = b.p;
    return answer(o, "null");
}

/* webNavigation.getFrame / getAllFrames over the same list. */
static int web_navigation(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    if (!sl_has(&x->perms, "webNavigation")) return fail(o, "webNavigation: the permission is missing");
    int q = jsl_at(d, args, 0), all = strcmp(what, "getAllFrames") == 0;
    if (!all && strcmp(what, "getFrame") != 0) return fail(o, "webNavigation: no such method");
    if (q < 0 || jsl_type_of(d, q) != JSL_OBJECT) return fail(o, "webNavigation: the argument must be an object");
    int ta = jsl_get(d, q, "tabId"), fa = jsl_get(d, q, "frameId");
    const xa_tabrec *t = ta >= 0 ? tab_arg(s, d, ta) : NULL;
    double want = fa >= 0 && jsl_type_of(d, fa) == JSL_NUMBER ? jsl_num(d, fa) : -1;
    if (t == NULL) return all ? fail(o, "No tab with this id.") : answer(o, "null");
    xb b = { 0 };
    if (all) xb_puts(&b, "[");
    for (size_t i = 0; i <= t->nfr; ++i) {
        uint32_t id = i ? t->fr[i - 1].id : 0;
        if (!all && (double)id != want) continue;
        if (all && i) xb_puts(&b, ",");
        put_nav(&b, t->id, id, i ? t->fr[i - 1].url : t->url);
        xb_puts(&b, ",\"errorOccurred\":false}");
        if (!all) return answer_b(o, &b);
    }
    if (!all) return answer(o, "null");
    xb_puts(&b, "]");
    return answer_b(o, &b);
}

int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id) {
    if (s == NULL || ext >= XA_MAX_EXTS || id == 0) return -1;
    const xa_tabrec *t = NULL;
    for (size_t i = 0; i < s->ntabs && t == NULL; ++i)
        if (s->tabs[i].id == id) t = &s->tabs[i];
    if (t == NULL) return -1;
    xa_ext *x = &s->e[ext];
    if (!x->on || !sl_has(&x->perms, "activeTab")) return 0;
    char *u = dupn(t->url, strlen(t->url));
    if (u == NULL) return -1;
    free(x->grant_url);
    x->grant_url = u;
    x->grant_id = id;
    return 0;
}

void xa_set_next_tab(xa_state *s, uint32_t id) {
    if (s != NULL) s->next_tab = id;
}

void xa_set_caller(xa_state *s, uint32_t tab) {
    if (s != NULL) s->caller = tab;
}

/* runtime.started: the background asks once whether this version is new to the profile. */
static int started(const xa_state *s, xa_ext *x, xa_result *o) {
    if (s->caller != XA_CALLER_BG) return fail(o, "only a background starts");
    if (x->asked || strcmp(x->ran, x->version) == 0) { x->asked = 1; return answer(o, "null"); }
    x->asked = 1;
    char m[96];
    if (x->ran[0] == '\0') snprintf(m, sizeof m, "{\"reason\":\"install\",\"temporary\":false}");
    else snprintf(m, sizeof m, "{\"reason\":\"update\",\"previousVersion\":\"%s\",\"temporary\":false}", x->ran);
    memcpy(x->ran, x->version, sizeof x->ran);
    xu_clear(x->menu);      /* a new version puts its own */
    o->persist = 1;
    return answer(o, m);
}

/* contextMenus / menus (spec/ext_menu.md). */
static int menus(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    if (!sl_has(&x->perms, "contextMenus") && !sl_has(&x->perms, "menus"))
        return fail(o, "contextMenus: the permission is missing");
    if (x->menu == NULL && (x->menu = xu_new()) == NULL) return -1;
    const char *why = "contextMenus: no such method";
    int a0 = jsl_at(d, args, 0), rc = -1;
    if (strcmp(what, "create") == 0) rc = xu_create(x->menu, d, a0, &why);
    else if (strcmp(what, "update") == 0) rc = xu_update(x->menu, d, a0, jsl_at(d, args, 1), &why);
    else if (strcmp(what, "remove") == 0) rc = xu_remove(x->menu, d, a0, &why);
    else if (strcmp(what, "removeAll") == 0) { xu_clear(x->menu); rc = 0; }
    if (rc != 0) return fail(o, why);
    o->persist = x->menu_kept;
    return answer(o, "null");
}

/* action / browserAction / pageAction (spec/ext_action.md). */
static int action(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) {
    uint32_t tab = xc_call_tab(what, d, args);
    if (tab != 0 && tab != UINT32_MAX && tab_of(s->tabs, s->ntabs, tab) == NULL) return fail(o, "action: no tab with that id");
    char *json = NULL;
    const char *why = NULL;
    if (xc_call(x->act, what, d, args, &json, &o->action_changed, &why) != 0) return why != NULL ? fail(o, why) : -1;
    o->json = json;
    o->len = strlen(json);
    return 0;
}

void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out) {
    xc_view_of(s != NULL && ext < XA_MAX_EXTS ? s->e[ext].act : NULL, tab, out);
}

/* What the extensions said of each tab's button follows its documents. */
static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t) {
    for (size_t e = 0; e < XA_MAX_EXTS; ++e) {
        if (s->e[e].act == NULL) continue;
        if (t == NULL) { (void)xc_tab_reset(s->e[e].act, o->id, 1); continue; }
        if (t->loading && !o->loading) xc_tab_load(s->e[e].act, t->id);
        if (t->doc != o->doc) (void)xc_tab_reset(s->e[e].act, t->id, 0);
    }
}

size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap) {
    return s != NULL && ext < XA_MAX_EXTS && s->e[ext].on ? xu_rows(s->e[ext].menu, c, rows, cap) : 0;
}

char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, int *kept, size_t *len) {
    if (len != NULL) *len = 0;
    if (kept != NULL) *kept = 0;
    if (s == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return NULL;
    xa_ext *x = &s->e[ext];
    const xa_tabrec *t = tab_of(s->tabs, s->ntabs, tab);
    char *info = t != NULL ? xu_click(x->menu, id, c) : NULL;
    if (info == NULL) return NULL;
    xb b = { 0 };
    xb_puts(&b, "n\t0\t[[\"contextMenus.onClicked\",[");
    xb_puts(&b, info);
    xb_puts(&b, ",");
    put_tab(&b, x, t);
    xb_puts(&b, "]]]");
    free(info);
    if (b.bad) { free(b.p); return NULL; }
    if (kept != NULL) *kept = x->menu_kept;
    if (len != NULL) *len = b.n;
    return b.p;
}

int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out) {
    if (out != NULL) memset(out, 0, sizeof *out);
    if (s == NULL || out == NULL || call == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return -1;
    if (len > XA_MAX_CALL) return fail(out, "the call is too large");
    jsl_doc *d = jsl_parse(call, len, JSL_LARGE);
    if (d == NULL) return fail(out, "the call is not JSON");
    int r = jsl_root(d), args = jsl_at(d, r, 1);
    const char *name = jsl_str(d, jsl_at(d, r, 0), NULL);
    int rc;
    if (jsl_type_of(d, r) != JSL_ARRAY || name == NULL || (args >= 0 && jsl_type_of(d, args) != JSL_ARRAY))
        rc = fail(out, "a call is [\"method\",[args]]");
    else {
        xa_ext *x = &s->e[ext];
        const char *dot = strchr(name, '.');
        size_t ns = dot ? (size_t)(dot - name) : 0;
        const char *what = dot ? dot + 1 : "";
        if (ns == 7 && strncmp(name, "storage", 7) == 0) rc = storage(x, what, d, args, out);
        else if (ns == 11 && strncmp(name, "permissions", 11) == 0) rc = permissions(x, what, d, args, out);
        else if (ns == 21 && strncmp(name, "declarativeNetRequest", 21) == 0) rc = dnr(x, what, d, args, out);
        else if (ns == 9 && strncmp(name, "scripting", 9) == 0) rc = scripting(s, x, what, d, args, out);
        else if (ns == 14 && strncmp(name, "contentScripts", 14) == 0) rc = registered(x, what, XA_NS_LEGACY, d, args, out);
        else if (ns == 11 && strncmp(name, "userScripts", 11) == 0) rc = registered(x, what, XA_NS_USER, d, args, out);
        else if (ns == 4 && strncmp(name, "tabs", 4) == 0) rc = tabs(s, x, what, d, args, out);
        else if (ns == 5 && strncmp(name, "menus", 5) == 0) rc = menus(x, what, d, args, out);
        else if (ns == 6 && strncmp(name, "action", 6) == 0) rc = action(s, x, what, d, args, out);
        else if (strcmp(name, "notifications.create") == 0) rc = notify(x, d, args, out);
        else if (ns == 13 && strncmp(name, "webNavigation", 13) == 0) rc = web_navigation(s, x, what, d, args, out);
        else if (strcmp(name, "runtime.started") == 0) rc = started(s, x, out);
        else if (strcmp(name, "runtime.openOptionsPage") == 0) {
            out->tab_op = XA_TAB_OPTIONS;   /* the window opens the extension's options page */
            rc = answer(out, "null");
        }
        else {
            char m[160];
            snprintf(m, sizeof m, "%.100s is not supported", name);
            rc = fail(out, m);
        }
    }
    jsl_free(d);
    if (rc != 0) { xa_result_free(out); return -1; }
    return 0;
}

int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
            xa_result *res) {
    if (reply) *reply = NULL;
    if (rlen) *rlen = 0;
    if (res) memset(res, 0, sizeof *res);
    if (d == NULL || len < 4 || d[0] != 'a' || d[1] != '\t') return 0;
    if (reply == NULL || rlen == NULL || res == NULL) return 1;
    size_t i = 2;
    unsigned long long n = 0;
    while (i < len && i < 20 && d[i] >= '0' && d[i] <= '9') n = n * 10u + (unsigned)(d[i++] - '0');
    if (i == 2 || i >= len || d[i] != '\t' || n > 9007199254740991ull) return 1;
    ++i;
    xa_result r;
    if (xa_call(s, ext, d + i, len - i, &r) != 0) {   /* unknown extension / OOM: answer an error */
        memset(&r, 0, sizeof r);
        r.error = 1;
        r.json = dupn("\"the extension API is unavailable\"", 34);
        if (r.json == NULL) return 1;
        r.len = 34;
    }
    char head[32];
    int h = snprintf(head, sizeof head, "%c\t%llu\t", r.error ? 'B' : 'b', n);
    char *out = (h > 0 && (size_t)h < sizeof head && r.len <= XA_MAX_CALL * 4) ? (char *)malloc((size_t)h + r.len + 1) : NULL;
    if (out != NULL) {
        memcpy(out, head, (size_t)h);
        memcpy(out + h, r.json, r.len);
        out[(size_t)h + r.len] = '\0';
        *reply = out;
        *rlen = (size_t)h + r.len;
    }
    free(r.json);
    r.json = NULL;
    r.len = 0;
    if (r.error) {   /* a failed call injects nothing */
        for (size_t k = 0; k < r.n_files; ++k) free(r.files[k]);
        free(r.code);
        r.n_files = 0;
        r.code = NULL;
        r.n_targets = 0;
    }
    r.call = n;
    *res = r;
    return 1;
}

char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta,
                        size_t mlen, size_t *out_len) {
    if (out_len) *out_len = 0;
    if (r == NULL || text == NULL || len > XA_MAX_INJECT || (meta == NULL && mlen != 0) || mlen > XA_MAX_INJECT) return NULL;
    char h[96];
    int n = snprintf(h, sizeof h, "i\t%llu\t{\"css\":%d,\"remove\":%s,\"main\":%s,\"code\":", (unsigned long long)id,
                     r->inject_css, r->inject_remove ? "true" : "false", r->inject_main ? "true" : "false");
    if (n < 0 || (size_t)n >= sizeof h) return NULL;
    xb b = { 0 };
    xb_put(&b, h, (size_t)n);
    xb_str(&b, text, len);
    xb_puts(&b, ",\"meta\":");
    xb_str(&b, meta ? meta : "", mlen);
    xb_put(&b, "}", 1);
    if (b.bad) { free(b.p); return NULL; }
    if (out_len) *out_len = b.n;
    return b.p;
}

void xa_result_free(xa_result *r) {
    if (r == NULL) return;
    for (size_t i = 0; i < r->n_files; ++i) free(r->files[i]);
    free(r->code);
    free(r->json);
    free(r->changes);
    free(r->tab_url);
    free(r->notice);
    memset(r, 0, sizeof *r);
}

char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len) {
    if (len) *len = 0;
    if (s == NULL || ext >= XA_MAX_EXTS) return NULL;
    const xa_ext *x = &s->e[ext];
    xb b = { 0 };
    xb_put(&b, "[", 1);
    for (size_t i = 0; i < x->ncs; ++i) { if (i) xb_put(&b, ",", 1); put_cs(&b, &x->cs[i], 1); }
    xb_put(&b, "]", 1);
    if (b.bad) { free(b.p); return NULL; }
    if (len) *len = b.n;
    return b.p;
}

int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len) {
    if (ids == NULL || rules == NULL || ids_len == NULL || rules_len == NULL) return -1;
    *ids = *rules = NULL;
    *ids_len = *rules_len = 0;
    if (s == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return -1;
    const xa_ext *x = &s->e[ext];
    xb a = { 0 }, b = { 0 };
    xb_put(&a, "[", 1);
    int first = 1;
    for (size_t i = 0; i < x->rulesets.n; ++i) {
        if (!x->enabled[i]) continue;
        if (!first) xb_put(&a, ",", 1);
        first = 0;
        xb_str(&a, x->rulesets.v[i], strlen(x->rulesets.v[i]));
    }
    xb_put(&a, "]", 1);
    xb_put(&b, "[", 1);
    first = 1;
    const xa_rules *sets[2] = { &x->dyn, &x->ses };
    for (int k = 0; k < 2; ++k)
        for (size_t i = 0; i < sets[k]->n; ++i) {
            if (!first) xb_put(&b, ",", 1);
            first = 0;
            xb_put(&b, sets[k]->v[i].json, sets[k]->v[i].len);
        }
    xb_put(&b, "]", 1);
    if (a.bad || b.bad) { free(a.p); free(b.p); return -1; }
    *ids = a.p; *ids_len = a.n;
    *rules = b.p; *rules_len = b.n;
    return 0;
}

/* --- persistence image (tanda 134) --- */

#define XA_IMG_MAGIC "FXS1"
#define XA_IMG_VERSION 4   /* the record of the version that last ran: no key, the bare version */
#define XA_IMG_MENUS 5

static void put_u32(xb *b, size_t v) {
    char c[4] = { (char)(v & 0xffu), (char)((v >> 8) & 0xffu), (char)((v >> 16) & 0xffu), (char)((v >> 24) & 0xffu) };
    xb_put(b, c, 4);
}

static uint32_t get_u32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len) {
    if (len != NULL) *len = 0;
    if (s == NULL || len == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return NULL;
    const xa_ext *x = &s->e[ext];
    xb b = { 0 };
    xb_put(&b, XA_IMG_MAGIC, 4);
    static const int areas[2] = { 0, 2 };
    for (int k = 0; k < 2; ++k) {
        const xa_area *a = &x->area[areas[k]];
        for (size_t i = 0; i < a->n; ++i) {
            char tag = (char)areas[k];
            xb_put(&b, &tag, 1);
            put_u32(&b, a->v[i].klen);
            put_u32(&b, a->v[i].vlen);
            xb_put(&b, a->v[i].key, a->v[i].klen);
            xb_put(&b, a->v[i].val, a->v[i].vlen);
        }
    }
    if (x->ran[0] != '\0') {
        const char tag = XA_IMG_VERSION;
        const size_t n = strlen(x->ran);
        xb_put(&b, &tag, 1);
        put_u32(&b, 0);
        put_u32(&b, n);
        xb_put(&b, x->ran, n);
    }
    char *mj = x->menu_kept ? xu_dump(x->menu) : NULL;
    if (mj != NULL) {
        const char tag = XA_IMG_MENUS;
        xb_put(&b, &tag, 1);
        put_u32(&b, 0);
        put_u32(&b, strlen(mj));
        xb_puts(&b, mj);
        free(mj);
    }
    if (b.bad) { free(b.p); return NULL; }
    *len = b.n;
    return (uint8_t *)b.p;
}

int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len) {
    if (s == NULL || img == NULL || ext >= XA_MAX_EXTS || !s->e[ext].on) return -1;
    if (len < 4 || memcmp(img, XA_IMG_MAGIC, 4) != 0) return -1;
    xa_area fresh[3];
    memset(fresh, 0, sizeof fresh);
    char ran[XA_VERSION_MAX] = "";
    xu_menu *menu = NULL;
    size_t i = 4;
    int ok = 1;
    while (ok && i < len) {
        if (len - i < 9) { ok = 0; break; }
        int ai = img[i];
        size_t kl = get_u32(img + i + 1), vl = get_u32(img + i + 5);
        i += 9;
        if (ai == XA_IMG_VERSION) {
            ok = ran[0] == '\0' && kl == 0 && vl <= len - i && version_ok((const char *)img + i, vl);
            if (ok) memcpy(ran, img + i, vl);
            i += ok ? vl : 0;
            continue;
        }
        if (ai == XA_IMG_MENUS) {
            ok = menu == NULL && kl == 0 && vl <= len - i && (menu = xu_restore((const char *)img + i, vl)) != NULL;
            i += ok ? vl : 0;
            continue;
        }
        if ((ai != 0 && ai != 2) || kl > len - i || vl > len - i - kl || vl == 0) { ok = 0; break; }
        const char *k = (const char *)img + i, *v = k + kl;
        xa_area *a = &fresh[ai];
        if (memchr(k, '\0', kl) != NULL || area_find(a, k, kl) >= 0 || a->n >= XA_MAX_KEYS
            || kl + vl > XA_MAX_AREA - a->bytes) { ok = 0; break; }
        jsl_doc *d = jsl_parse(v, vl, JSL_LARGE);
        ok = d != NULL;
        jsl_free(d);
        if (!ok) break;
        if (a->n == a->cap) {
            size_t nc = a->cap ? a->cap * 2 : 16;
            xa_kv *g = (xa_kv *)realloc(a->v, nc * sizeof *g);
            if (g == NULL) { ok = 0; break; }
            a->v = g;
            a->cap = nc;
        }
        char *kk = dupn(k, kl), *vv = dupn(v, vl);
        if (kk == NULL || vv == NULL) { free(kk); free(vv); ok = 0; break; }
        a->v[a->n++] = (xa_kv){ kk, kl, vv, vl };
        a->bytes += kl + vl;
        i += kl + vl;
    }
    if (!ok) { area_free(&fresh[0]); area_free(&fresh[2]); xu_free(menu); return -1; }
    xa_ext *x = &s->e[ext];
    if (x->menu_kept) { xu_free(x->menu); x->menu = menu; }
    else xu_free(menu);
    area_free(&x->area[0]);
    area_free(&x->area[2]);
    x->area[0] = fresh[0];
    x->area[2] = fresh[2];
    memcpy(x->ran, ran, sizeof ran);
    return 0;
}
