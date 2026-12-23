/*
 * web_request -- see include/web_request.h and spec/web_request.md.
 */
#define _GNU_SOURCE
#include "web_request.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"
#include "req_meta.h"
#include "request_policy.h"
#include "webext.h"

static const char *const EV[WR_EVENTS] = { "onBeforeRequest", "onBeforeSendHeaders", "onSendHeaders", "onHeadersReceived",
                                             "onBeforeRedirect", "onResponseStarted", "onCompleted", "onErrorOccurred" };

/* Whether a listener may hold the request back at ev. */
static int can_block(wr_event ev) { return ev == WR_BEFORE_REQUEST || ev == WR_BEFORE_HEADERS || ev == WR_HEADERS_RECEIVED; }

typedef struct wr_list { char **v; size_t n; } wr_list;

typedef struct wr_listener {
    uint64_t id;
    wr_event ev;
    int      block;
    int      headers;   /* wants the header list */
    wr_list  urls;      /* empty: every URL */
    wr_list  types;     /* empty: every type */
} wr_listener;

typedef struct wr_ext {
    int          perm, perm_block;
    wr_list      hosts;
    wr_listener *l;
    size_t       n;
} wr_ext;

typedef struct wr_filter { uint64_t id; uint16_t ext; } wr_filter;

struct wr_state {
    wr_ext    e[WR_MAX_EXTS];
    wr_filter f[WR_MAX_FILTERS];   /* oldest first */
    size_t    nf;
};

const char *wr_type_name(int dest) {
    switch (dest) {
    case RQM_DOCUMENT:  return "main_frame";
    case RQM_IFRAME:    return "sub_frame";
    case RQM_STYLE:     return "stylesheet";
    case RQM_SCRIPT: case RQM_MODULE: case RQM_WORKER: return "script";
    case RQM_IMAGE:     return "image";
    case RQM_FONT:      return "font";
    case RQM_MEDIA:     return "media";
    case RQM_FETCH: case RQM_XHR: return "xmlhttprequest";
    case RQM_BEACON:    return "beacon";
    case RQM_WEBSOCKET: return "websocket";
    default:            return "other";
    }
}

static void list_free(wr_list *l) {
    for (size_t i = 0; i < l->n; ++i) free(l->v[i]);
    free(l->v);
    l->v = NULL;
    l->n = 0;
}

static int list_add(wr_list *l, const char *s) {
    char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g);
    if (g == NULL) return -1;
    l->v = g;
    if ((l->v[l->n] = strdup(s)) == NULL) return -1;
    l->n++;
    return 0;
}

/* The strings of an array node into l. A non-string, an embedded NUL or more than cap: -1. */
static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap) {
    if (jsl_type_of(d, node) != JSL_ARRAY || jsl_len(d, node) > cap) return -1;
    for (int c = jsl_first(d, node); c >= 0; c = jsl_next(d, c)) {
        size_t n = 0;
        const char *s = jsl_str(d, c, &n);
        if (s == NULL || strlen(s) != n || list_add(l, s) != 0) return -1;
    }
    return 0;
}

static void listener_free(wr_listener *l) {
    list_free(&l->urls);
    list_free(&l->types);
}

static void listeners_clear(wr_ext *x) {
    for (size_t i = 0; i < x->n; ++i) listener_free(&x->l[i]);
    free(x->l);
    x->l = NULL;
    x->n = 0;
}

wr_state *wr_new(void) { return (wr_state *)calloc(1, sizeof(wr_state)); }

void wr_ext_gone(wr_state *s, uint16_t ext) {
    if (s == NULL || ext >= WR_MAX_EXTS) return;
    listeners_clear(&s->e[ext]);
    size_t k = 0;
    for (size_t i = 0; i < s->nf; ++i) if (s->f[i].ext != ext) s->f[k++] = s->f[i];
    s->nf = k;
}

static void ext_clear(wr_ext *x) {
    listeners_clear(x);
    list_free(&x->hosts);
    x->perm = x->perm_block = 0;
}

void wr_free(wr_state *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < WR_MAX_EXTS; ++i) ext_clear(&s->e[i]);
    free(s);
}

int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len) {
    if (s == NULL || ext >= WR_MAX_EXTS) return -1;
    wr_ext *x = &s->e[ext];
    ext_clear(x);
    jsl_doc *d = manifest != NULL ? jsl_parse(manifest, len, JSL_COMMENTS) : NULL;
    if (d == NULL) return -1;
    int r = jsl_root(d), rc = jsl_type_of(d, r) == JSL_OBJECT ? 0 : -1;
    static const char *const keys[] = { "permissions", "host_permissions" };
    for (size_t k = 0; rc == 0 && k < 2; ++k) {
        int p = jsl_get(d, r, keys[k]);
        if (jsl_type_of(d, p) != JSL_ARRAY) continue;
        for (int c = jsl_first(d, p); rc == 0 && c >= 0; c = jsl_next(d, c)) {
            size_t n = 0;
            const char *v = jsl_str(d, c, &n);
            if (v == NULL || strlen(v) != n) continue;
            if (strcmp(v, "<all_urls>") == 0 || strstr(v, "://") != NULL) rc = list_add(&x->hosts, v);
            else if (k == 0 && strcmp(v, "webRequest") == 0) x->perm = 1;
            else if (k == 0 && strcmp(v, "webRequestBlocking") == 0) x->perm_block = 1;
        }
    }
    jsl_free(d);
    if (rc != 0) ext_clear(x);
    return rc;
}

int wr_may_block(const wr_state *s, uint16_t ext) {
    return s != NULL && ext < WR_MAX_EXTS && s->e[ext].perm && s->e[ext].perm_block;
}

/* "<k>\t<n>\t<rest>": the decimal n and where rest starts. 0, or -1. */
static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest) {
    if (d == NULL || len < 5 || d[0] != k || d[1] != '\t') return -1;
    uint64_t v = 0;
    size_t i = 2;
    for (; i < len && d[i] >= '0' && d[i] <= '9'; ++i) {
        if (v > (UINT64_MAX - 9u) / 10u) return -1;
        v = v * 10u + (uint64_t)(d[i] - '0');
    }
    if (i == 2 || i + 1 >= len || d[i] != '\t') return -1;
    *id = v;
    *rest = i + 1;
    return 0;
}

static void unlisten(wr_ext *x, uint64_t id) {
    for (size_t i = 0; i < x->n; ++i)
        if (x->l[i].id == id) {
            listener_free(&x->l[i]);
            memmove(&x->l[i], &x->l[i + 1], (x->n - i - 1) * sizeof x->l[0]);
            x->n--;
            return;
        }
}

static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len) {
    jsl_doc *d = jsl_parse(json, len, 0);
    if (d == NULL) return;
    int r = jsl_root(d), ok = 0;
    wr_listener l;
    memset(&l, 0, sizeof l);
    l.id = id;
    const char *ev = jsl_get_str(d, r, "ev");
    for (int i = 0; ev != NULL && i < WR_EVENTS; ++i)
        if (strcmp(ev, EV[i]) == 0) { l.ev = (wr_event)i; ok = 1; }
    l.block = jsl_type_of(d, jsl_get(d, r, "block")) == JSL_TRUE;
    l.headers = jsl_type_of(d, jsl_get(d, r, "headers")) == JSL_TRUE;
    int u = jsl_get(d, r, "urls"), t = jsl_get(d, r, "types");
    if (ok && u >= 0) ok = list_read(d, u, &l.urls, WR_MAX_URLS) == 0;
    if (ok && t >= 0) ok = list_read(d, t, &l.types, 64) == 0;
    jsl_free(d);
    if (!x->perm || (l.block && (!x->perm_block || !can_block(l.ev)))) ok = 0;
    if (ok) unlisten(x, id);
    if (ok && x->n < WR_MAX_LISTENERS) {
        wr_listener *g = (wr_listener *)realloc(x->l, (x->n + 1) * sizeof *g);
        if (g != NULL) {
            x->l = g;
            x->l[x->n++] = l;
            return;
        }
    }
    listener_free(&l);
}

static int filter_drop(wr_state *s, uint16_t ext, uint64_t id) {
    for (size_t i = 0; i < s->nf; ++i)
        if (s->f[i].ext == ext && s->f[i].id == id) {
            memmove(&s->f[i], &s->f[i + 1], (s->nf - i - 1) * sizeof s->f[0]);
            s->nf--;
            return 1;
        }
    return 0;
}

static void filter_add(wr_state *s, uint16_t ext, uint64_t id) {
    if (!wr_may_block(s, ext)) return;
    (void)filter_drop(s, ext, id);
    if (s->nf == WR_MAX_FILTERS) (void)filter_drop(s, s->f[0].ext, s->f[0].id);
    s->f[s->nf++] = (wr_filter){ id, ext };
}

int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len) {
    if (data == NULL || len < 2 || (data[0] != 'l' && data[0] != 'u' && data[0] != 'F') || data[1] != '\t') return 0;
    uint64_t id = 0;
    size_t at = 0;
    if (s == NULL || ext >= WR_MAX_EXTS || split(data, len, data[0], &id, &at) != 0) return 1;
    if (data[0] == 'F') filter_add(s, ext, id);
    else if (data[0] == 'u') unlisten(&s->e[ext], id);
    else listen_to(&s->e[ext], id, data + at, len - at);
    return 1;
}

/* The part of url the patterns are held against: they match its start, so the tail of an
 * over-long one (a tracker's data) is cut instead of hiding the request from the extension. */
static const char *matchable(const char *url, char buf[WX_URL_MAX + 1]) {
    size_t n = strlen(url);
    if (n <= WX_URL_MAX) return url;
    memcpy(buf, url, WX_URL_MAX);
    buf[WX_URL_MAX] = '\0';
    return buf;
}

static int any_match(const wr_list *l, const char *url) {
    for (size_t i = 0; i < l->n; ++i) if (wx_match_pattern(l->v[i], url)) return 1;
    return 0;
}

static int has(const wr_list *l, const char *s) {
    for (size_t i = 0; i < l->n; ++i) if (strcmp(l->v[i], s) == 0) return 1;
    return 0;
}

/* The host permissions of x cover both the address and the document asking for it. */
static int covered(const wr_ext *x, const wr_request *r) {
    char b[WX_URL_MAX + 1];
    return any_match(&x->hosts, matchable(r->url, b))
        && (r->initiator == NULL || r->initiator[0] == '\0' || any_match(&x->hosts, matchable(r->initiator, b)));
}

int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r) {
    if (s == NULL || ext >= WR_MAX_EXTS || r == NULL || !filter_drop(s, ext, r->id)) return 0;
    return r->url != NULL && covered(&s->e[ext], r);
}

int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen) {
    size_t at = 0;
    if (split(data, len, 'G', ask, &at) != 0 || at >= len || (data[at] != '0' && data[at] != '1')) return 0;
    *last = data[at] == '1';
    *b64 = data + at + 1;
    *blen = len - at - 1;
    return 1;
}

typedef struct out { char *p; size_t n, cap; int bad; } out;

static void put(out *o, const char *s, size_t l) {
    if (o->bad) return;
    if (l > SIZE_MAX / 4 || o->n > SIZE_MAX / 4) { o->bad = 1; return; }
    if (o->n + l + 1 > o->cap) {
        size_t nc = (o->n + l + 1) * 2;
        char *g = (char *)realloc(o->p, nc);
        if (g == NULL) { o->bad = 1; return; }
        o->p = g;
        o->cap = nc;
    }
    memcpy(o->p + o->n, s, l);
    o->n += l;
    o->p[o->n] = '\0';
}

static void puts_(out *o, const char *s) { put(o, s, strlen(s)); }

/* ,"key":"value" */
static void put_field(out *o, const char *key, const char *v, size_t max) {
    size_t n = strlen(v), ql = 0;
    char *q = jsl_quote(v, n < max ? n : max, &ql);
    if (q == NULL) { o->bad = 1; return; }
    puts_(o, ",\"");
    puts_(o, key);
    puts_(o, "\":");
    put(o, q, ql);
    free(q);
}

/* The next "Name: value" line; 0 at the end. A line without a name is skipped. */
static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl) {
    while (*p != NULL && **p != '\0') {
        const char *s = *p, *e = s + strcspn(s, "\n");
        const char *c = (const char *)memchr(s, ':', (size_t)(e - s));
        *p = *e == '\n' ? e + 1 : e;
        if (c == NULL || c == s) continue;
        *name = s;
        *nl = (size_t)(c - s);
        for (++c; c < e && (*c == ' ' || *c == '\t'); ++c) { }
        *value = c;
        *vl = (size_t)(e - c);
        return 1;
    }
    return 0;
}

/* ,"requestHeaders":[{"name":..,"value":..},..] */
static void put_headers(out *o, const char *key, const char *lines) {
    const char *n, *v, *sep = "";
    size_t nl, vl;
    puts_(o, ",\"");
    puts_(o, key);
    puts_(o, "\":[");
    while (next_line(&lines, &n, &nl, &v, &vl)) {
        size_t a = 0, b = 0;
        char *qn = jsl_quote(n, nl, &a), *qv = jsl_quote(v, vl, &b);
        if (qn == NULL || qv == NULL) o->bad = 1;
        else {
            puts_(o, sep);
            puts_(o, "{\"name\":");
            put(o, qn, a);
            puts_(o, ",\"value\":");
            put(o, qv, b);
            puts_(o, "}");
        }
        sep = ",";
        free(qn);
        free(qv);
    }
    puts_(o, "]");
}

char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask,
                  int *blocking, size_t *len) {
    if (len) *len = 0;
    if (blocking) *blocking = 0;
    if (s == NULL || r == NULL || r->url == NULL || ext >= WR_MAX_EXTS || ev >= WR_EVENTS) return NULL;
    const wr_ext *x = &s->e[ext];
    if (x->n == 0) return NULL;
    char ub[WX_URL_MAX + 1], num[256];
    const char *url = matchable(r->url, ub);
    const char *from = (r->initiator != NULL && r->initiator[0] != '\0') ? r->initiator : NULL;
    if (!covered(x, r)) return NULL;
    const char *type = wr_type_name(r->dest);
    out ids = { 0 }, o = { 0 };
    int block = 0, headers = 0;
    for (size_t i = 0; i < x->n; ++i) {
        const wr_listener *l = &x->l[i];
        if (l->ev != ev || (l->types.n > 0 && !has(&l->types, type))) continue;
        if (l->urls.n > 0 && !any_match(&l->urls, url)) continue;
        snprintf(num, sizeof num, "%s%llu", ids.n > 0 ? "," : "", (unsigned long long)l->id);
        puts_(&ids, num);
        block |= l->block;
        headers |= l->headers;
    }
    if (ids.p == NULL) return NULL;
    char method[24];
    size_t m = 0;
    for (const char *p = r->method != NULL ? r->method : "GET"; *p != '\0' && m + 1 < sizeof method; ++p)
        method[m++] = (char)(*p >= 'a' && *p <= 'z' ? *p - 32 : *p);
    method[m] = '\0';
    snprintf(num, sizeof num, "w\t%llu\t{\"ev\":\"%s\",\"ids\":[", (unsigned long long)(block ? ask : 0), EV[ev]);
    puts_(&o, num);
    put(&o, ids.p, ids.n);
    if (ids.bad) o.bad = 1;
    free(ids.p);
    snprintf(num, sizeof num, "],\"d\":{\"requestId\":\"%llu\",\"tabId\":%ld,\"frameId\":%d,\"parentFrameId\":%d,"
             "\"timeStamp\":%.0f,\"thirdParty\":%s", (unsigned long long)r->id, r->tab, r->frame,
             r->frame > 0 ? 0 : -1, r->now_ms, from != NULL && !rp_same_site(from, r->url) ? "true" : "false");
    puts_(&o, num);
    if (ev >= WR_HEADERS_RECEIVED && ev <= WR_COMPLETED) {
        snprintf(num, sizeof num, ",\"statusCode\":%d,\"statusLine\":\"HTTP/2.0 %d \"", r->status, r->status);
        puts_(&o, num);
    }
    if (headers && ev != WR_BEFORE_REQUEST && ev != WR_ERROR)
        put_headers(&o, ev >= WR_HEADERS_RECEIVED ? "responseHeaders" : "requestHeaders", r->headers);
    if (ev == WR_BEFORE_REDIRECT && r->redirect != NULL) put_field(&o, "redirectUrl", r->redirect, WR_MAX_URL);
    if (ev == WR_ERROR) puts_(&o, ",\"error\":\"NS_ERROR_ABORT\"");
    put_field(&o, "url", r->url, WR_MAX_URL);
    put_field(&o, "method", method, sizeof method);
    put_field(&o, "type", type, 32);
    if (from != NULL) {
        char org[512];
        put_field(&o, "originUrl", from, WR_MAX_URL);
        put_field(&o, "documentUrl", from, WR_MAX_URL);
        if (rqm_origin_of(from, org, sizeof org) == 0) put_field(&o, "initiator", org, sizeof org);
    }
    puts_(&o, "}}");
    if (o.bad) { free(o.p); return NULL; }
    if (blocking) *blocking = block;
    if (len) *len = o.n;
    return o.p;
}

int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen) {
    uint64_t id = 0;
    size_t at = 0;
    if (split(data, len, 'W', &id, &at) != 0) return 0;
    if (ask) *ask = id;
    if (json) *json = data + at;
    if (jlen) *jlen = len - at;
    return 1;
}

wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap) {
    if (url != NULL && cap > 0) url[0] = '\0';
    jsl_doc *d = json != NULL ? jsl_parse(json, len, 0) : NULL;
    if (d == NULL) return WR_PASS;
    wr_verdict v = WR_PASS;
    int r = jsl_root(d);
    if (jsl_type_of(d, jsl_get(d, r, "cancel")) == JSL_TRUE) v = WR_CANCEL;
    else {
        size_t n = 0;
        const char *u = jsl_str(d, jsl_get(d, r, "redirectUrl"), &n);
        if (u != NULL) {
            v = WR_CANCEL;   /* the extension refused this URL: one it cannot name is no licence to go on */
            if (n > 0 && strlen(u) == n && url != NULL && n < cap) { memcpy(url, u, n + 1); v = WR_REDIRECT; }
        }
    }
    jsl_free(d);
    return v;
}

static int ieq(const char *a, size_t n, const char *b, size_t m) {
    if (n != m) return 0;
    for (size_t i = 0; i < n; ++i) {
        int x = (unsigned char)a[i], y = (unsigned char)b[i];
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return 0;
    }
    return 1;
}

typedef struct hdr { const char *n, *v; size_t nl, vl; } hdr;   /* v NULL: leave this name alone */

/* The k-th header of name in the answer's list; 0 when there are fewer. */
static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h) {
    for (int c = jsl_first(d, list); c >= 0; c = jsl_next(d, c)) {
        h->n = jsl_str(d, jsl_get(d, c, "name"), &h->nl);
        if (h->n == NULL || !ieq(h->n, h->nl, name, nl) || k-- > 0) continue;
        h->v = jsl_str(d, jsl_get(d, c, "value"), &h->vl);
        return 1;
    }
    return 0;
}

static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h) {
    while (next_line(&lines, &h->n, &h->nl, &h->v, &h->vl))
        if (ieq(h->n, h->nl, name, nl) && k-- == 0) return 1;
    return 0;
}

/* ho_add, where an operation that is refused in itself changes nothing. -1: it did not fit. */
static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h) {
    if (ho_add(block, cap, side, op, h->n, h->nl, h->v, h->vl) == 0) return 0;
    char alone[HO_NAME_MAX + HO_VALUE_MAX + 8] = "";
    return ho_add(alone, sizeof alone, side, op, h->n, h->nl, h->v, h->vl) == 0 ? -1 : 0;
}

/* What the answer does to every header called like h. */
static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, char *block, size_t cap) {
    hdr a = { 0 }, b = { 0 };
    int differs = 0, given = 0;
    for (size_t k = 0;; ++k) {
        int ha = nth_answer(d, list, h->n, h->nl, k, &a), hb = nth_line(lines, h->n, h->nl, k, &b);
        if (!ha && !hb) break;
        if (ha && a.v == NULL) return 0;
        given += ha && a.vl > 0;
        differs |= ha != hb || a.vl != b.vl || memcmp(a.v, b.v, a.vl) != 0;
    }
    if (!differs) return 0;
    if (given == 0) return add_op(block, cap, side, '-', h);
    char op = '=';
    for (size_t k = 0; nth_answer(d, list, h->n, h->nl, k, &a); ++k) {
        if (a.vl == 0) continue;
        if (add_op(block, cap, side, op, &a) != 0) return -1;
        op = '+';
    }
    return 0;
}

int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap) {
    if (block == NULL || cap == 0) return -1;
    block[0] = '\0';
    if (lines == NULL) lines = "";
    jsl_doc *d = json != NULL ? jsl_parse(json, len, 0) : NULL;
    int list = d != NULL ? jsl_get(d, jsl_root(d), "headers") : -1, rc = 0;
    if (jsl_type_of(d, list) != JSL_ARRAY || jsl_len(d, list) > WR_MAX_HEADERS) {
        rc = jsl_type_of(d, list) == JSL_ARRAY ? -1 : 0;
        jsl_free(d);
        return rc;
    }
    hdr h, first;
    const char *p = lines;
    while (rc == 0 && next_line(&p, &h.n, &h.nl, &h.v, &h.vl))
        if (nth_line(lines, h.n, h.nl, 0, &first) && first.n == h.n) rc = diff_name(d, list, side, lines, &h, block, cap);
    for (int c = jsl_first(d, list); rc == 0 && c >= 0; c = jsl_next(d, c)) {
        h.n = jsl_str(d, jsl_get(d, c, "name"), &h.nl);
        h.v = NULL;
        h.vl = 0;
        if (h.n == NULL || nth_line(lines, h.n, h.nl, 0, &first)) continue;
        if (nth_answer(d, list, h.n, h.nl, 0, &first) && first.n == h.n) rc = diff_name(d, list, side, lines, &h, block, cap);
    }
    jsl_free(d);
    return rc;
}
