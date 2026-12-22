/* dnr_redirect -- see include/dnr_redirect.h and spec/dnr_redirect.md. */
#include "dnr_redirect.h"

#include <string.h>

/* A transform plan is a list of records: a key letter, the value, REC_END. A parameter record holds
 * its key, KV and its value. Values are printable ASCII, so the two marks never occur in them. */
#define REC_END '\x01'
#define KV      '\x02'

typedef struct obuf { char *p; size_t n, cap; int bad; } obuf;

static void put(obuf *o, const char *s, size_t n) {
    if (o->bad || n >= o->cap - o->n) { o->bad = 1; return; }
    memcpy(o->p + o->n, s, n);
    o->n += n;
    o->p[o->n] = '\0';
}

static void putch(obuf *o, char c) { put(o, &c, 1); }

static void put_pct(obuf *o, unsigned char c) {
    static const char hex[] = "0123456789ABCDEF";
    char e[3] = { '%', hex[c >> 4], hex[c & 15] };
    put(o, e, 3);
}

static int alnum(unsigned char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

/* A query component as Chrome writes one: a space is '+', the unreserved bytes stay. */
static void put_param(obuf *o, const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c == ' ') putch(o, '+');
        else if (alnum(c) || (c != '\0' && strchr("!'()*-._~", c) != NULL)) putch(o, (char)c);
        else put_pct(o, c);
    }
}

/* A piece of a URL: what is not printable ASCII, and the marks of `ends`, go percent-encoded. */
static void put_piece(obuf *o, const char *s, size_t n, const char *ends) {
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c <= 0x20 || c >= 0x7f || strchr(ends, c) != NULL) put_pct(o, c);
        else putch(o, (char)c);
    }
}

/* An absolute address a request may be sent to: printable, a known scheme, a host. */
static int usable(const char *u) {
    static const char *const ok[] = { "https://", "http://", "moz-extension://", "chrome-extension://" };
    for (const char *c = u; *c != '\0'; ++c) if ((unsigned char)*c <= 0x20 || (unsigned char)*c >= 0x7f) return 0;
    for (size_t i = 0; i < sizeof ok / sizeof ok[0]; ++i) {
        size_t l = strlen(ok[i]);
        if (strncmp(u, ok[i], l) == 0) return u[l] != '\0' && strchr("/?#:@", u[l]) == NULL;
    }
    return 0;
}

/* The string member `key`: 1 present, 0 absent, -1 not a string (or one with a NUL). */
static int str_member(const jsl_doc *d, int obj, const char *key, const char **s, size_t *n) {
    int v = jsl_get(d, obj, key);
    if (v < 0) return 0;
    *s = jsl_str(d, v, n);
    return (*s == NULL || memchr(*s, '\0', *n) != NULL) ? -1 : 1;
}

static int host_ok(const char *s, size_t n) {
    if (n == 0 || n > 253) return 0;
    for (size_t i = 0; i < n; ++i)
        if (!alnum((unsigned char)s[i]) && (s[i] == '\0' || strchr("-._[]:", s[i]) == NULL)) return 0;
    return s[0] == '[' ? s[n - 1] == ']' : memchr(s, ':', n) == NULL && memchr(s, '[', n) == NULL && memchr(s, ']', n) == NULL;
}

static int port_ok(const char *s, size_t n) {
    unsigned v = 0;
    if (n > 5) return 0;
    for (size_t i = 0; i < n; ++i) {
        if (s[i] < '0' || s[i] > '9') return 0;
        v = v * 10u + (unsigned)(s[i] - '0');
    }
    return v <= 65535u;
}

static int parse_query_transform(const jsl_doc *d, int q, obuf *o) {
    int rm = jsl_get(d, q, "removeParams"), add = jsl_get(d, q, "addOrReplaceParams");
    if (jsl_type_of(d, q) != JSL_OBJECT || (rm >= 0 && jsl_type_of(d, rm) != JSL_ARRAY)
        || (add >= 0 && jsl_type_of(d, add) != JSL_ARRAY)) return -1;
    for (int c = jsl_first(d, rm); c >= 0; c = jsl_next(d, c)) {
        size_t n = 0;
        const char *s = jsl_str(d, c, &n);
        if (s == NULL) return -1;
        putch(o, 'r');
        put_param(o, s, n);
        putch(o, REC_END);
    }
    for (int c = jsl_first(d, add); c >= 0; c = jsl_next(d, c)) {
        const char *k = NULL, *v = NULL;
        size_t kn = 0, vn = 0;
        if (jsl_type_of(d, c) != JSL_OBJECT || str_member(d, c, "key", &k, &kn) != 1
            || str_member(d, c, "value", &v, &vn) != 1) return -1;
        putch(o, jsl_type_of(d, jsl_get(d, c, "replaceOnly")) == JSL_TRUE ? 'e' : 'a');
        put_param(o, k, kn);
        putch(o, KV);
        put_param(o, v, vn);
        putch(o, REC_END);
    }
    return 0;
}

static int parse_transform(const jsl_doc *d, int t, obuf *o) {
    static const struct { const char *key; char rec; } F[] = {
        { "scheme", 's' }, { "host", 'h' }, { "port", 'o' }, { "path", 'p' }, { "query", 'q' },
        { "fragment", 'f' }, { "username", 'u' }, { "password", 'w' } };
    if (jsl_type_of(d, t) != JSL_OBJECT) return -1;
    int has_query = 0;
    for (size_t i = 0; i < sizeof F / sizeof F[0]; ++i) {
        const char *s = NULL;
        size_t n = 0;
        int h = str_member(d, t, F[i].key, &s, &n);
        if (h < 0) return -1;
        if (h == 0) continue;
        char r = F[i].rec;
        if (r == 's' && strcmp(s, "https") != 0 && strcmp(s, "http") != 0) return -1;
        if (r == 'h' && !host_ok(s, n)) return -1;
        if (r == 'o' && !port_ok(s, n)) return -1;
        if ((r == 'q' && n > 0 && s[0] != '?') || (r == 'f' && n > 0 && s[0] != '#')) return -1;
        if (r == 'q') has_query = 1;
        putch(o, r);
        if (r == 'p' && (n == 0 || s[0] != '/')) putch(o, '/');
        put_piece(o, s, n, r == 'p' ? "?#" : r == 'q' ? "#" : (r == 'u' || r == 'w') ? ":/?#[]@" : "");
        putch(o, REC_END);
    }
    int q = jsl_get(d, t, "queryTransform");
    if (q >= 0 && (has_query || parse_query_transform(d, q, o) != 0)) return -1;
    return o->n > 0 ? 0 : -1;
}

int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap) {
    if (d == NULL || kind == NULL || plan == NULL || cap == 0 || jsl_type_of(d, node) != JSL_OBJECT) return -1;
    static const char *const K[] = { "extensionPath", "url", "transform", "regexSubstitution" };
    int which = -1, v = -1;
    for (int i = 0; i < 4; ++i) {
        int c = jsl_get(d, node, K[i]);
        if (c < 0) continue;
        if (which >= 0) return -1;
        which = i;
        v = c;
    }
    if (which < 0) return -1;
    *kind = (drd_kind)which;
    obuf o = { plan, 0, cap, 0 };
    plan[0] = '\0';
    if (*kind == DRD_TRANSFORM) return (parse_transform(d, v, &o) == 0 && !o.bad) ? 0 : -1;
    size_t n = 0;
    const char *s = jsl_str(d, v, &n);
    if (s == NULL || n == 0 || n >= cap) return -1;
    for (size_t i = 0; i < n; ++i) if ((unsigned char)s[i] <= 0x20 || (unsigned char)s[i] >= 0x7f) return -1;
    if (*kind == DRD_PATH) {
        if (n < 2 || s[0] != '/' || strstr(s, "..") != NULL || memchr(s, '\\', n) != NULL) return -1;
        put(&o, s + 1, n - 1);
        return o.bad ? -1 : 0;
    }
    if (*kind == DRD_URL && !usable(s)) return -1;
    if (*kind == DRD_REGEX) {
        if (re == NULL) return -1;
        for (size_t i = 0; i < n; ++i) {
            if (s[i] != '\\') continue;
            ++i;                                   /* s[n] is the NUL: a trailing '\' fails below */
            if (s[i] == '\\') continue;
            if (s[i] < '0' || s[i] > '9' || s[i] - '0' > drx_groups(re)) return -1;
        }
    }
    put(&o, s, n);
    return o.bad ? -1 : 0;
}

typedef struct piece { const char *s; size_t n; } piece;

static piece span(const char *a, const char *b) { return (piece){ a, (size_t)(b - a) }; }

/* The next record of a plan: its letter with its value, 0 at the end. */
static char next_rec(const char **p, piece *v) {
    char k = **p;
    if (k == '\0') return 0;
    const char *e = strchr(*p, REC_END);
    if (e == NULL) return 0;
    *v = span(*p + 1, e);
    *p = e + 1;
    return k;
}

static int same(piece a, piece b) { return a.n == b.n && memcmp(a.s, b.s, a.n) == 0; }

static piece param_key(piece v) {
    const char *m = (const char *)memchr(v.s, KV, v.n);
    return m != NULL ? span(v.s, m) : v;
}

#define MAX_ADDS 256u

/* The query q (no '?') without its removed parameters and with the added ones. */
static void transform_query(const char *plan, piece q, obuf *o) {
    unsigned char used[MAX_ADDS] = { 0 };
    int first = 1;
    for (const char *c = q.s, *end = q.s + q.n; q.n > 0 && c <= end;) {
        const char *amp = (const char *)memchr(c, '&', (size_t)(end - c));
        const char *pe = amp != NULL ? amp : end;
        const char *eq = (const char *)memchr(c, '=', (size_t)(pe - c));
        piece whole = span(c, pe), key = span(c, eq != NULL ? eq : pe), v, by = { NULL, 0 };
        int drop = 0;
        unsigned i = 0;
        const char *p = plan;
        for (char k; (k = next_rec(&p, &v)) != 0;) {
            if (k == 'r' && same(v, key)) drop = 1;
            if (k != 'a' && k != 'e') continue;
            unsigned at = i++;
            if (drop || by.s != NULL || at >= MAX_ADDS || used[at] || !same(param_key(v), key)) continue;
            by = v;                                /* each one replaces one occurrence */
            used[at] = 1;
        }
        if (!drop) {
            putch(o, first ? '?' : '&');
            first = 0;
            if (by.s != NULL) {
                put(o, key.s, key.n);
                putch(o, '=');
                put(o, by.s + key.n + 1, by.n - key.n - 1);
            } else {
                put(o, whole.s, whole.n);
            }
        }
        if (amp == NULL) break;
        c = amp + 1;
    }
    unsigned i = 0;
    piece v;
    const char *p = plan;
    for (char k; (k = next_rec(&p, &v)) != 0;) {
        if (k != 'a' && k != 'e') continue;
        unsigned at = i++;
        if (k == 'e' || at >= MAX_ADDS || used[at]) continue;
        piece key = param_key(v);
        putch(o, first ? '?' : '&');
        first = 0;
        put(o, key.s, key.n);
        putch(o, '=');
        put(o, v.s + key.n + 1, v.n - key.n - 1);
    }
}

static int apply_transform(const char *plan, const char *url, obuf *o) {
    const char *sep = strstr(url, "://"), *end = url + strlen(url);
    if (sep == NULL) return 0;
    const char *auth = sep + 3, *ae = auth + strcspn(auth, "/?#");
    const char *pe = ae + strcspn(ae, "?#"), *qe = pe + strcspn(pe, "#");
    piece scheme = span(url, sep), user = { NULL, 0 }, pass = { NULL, 0 }, port = { NULL, 0 };
    piece path = span(ae, pe), query = span(pe, qe), frag = span(qe, end);
    const char *h = auth;
    for (const char *c = auth; c < ae; ++c) if (*c == '@') h = c + 1;
    if (h > auth) {
        const char *c = (const char *)memchr(auth, ':', (size_t)(h - 1 - auth));
        user = span(auth, c != NULL ? c : h - 1);
        if (c != NULL) pass = span(c + 1, h - 1);
    }
    const char *he = h;
    if (*h == '[') { while (he < ae && *he != ']') ++he; }
    while (he < ae && *he != ':') ++he;
    piece host = span(h, he), v;
    if (he < ae) port = span(he + 1, ae);
    int params = 0;
    const char *p = plan;
    for (char k; (k = next_rec(&p, &v)) != 0;) {
        switch (k) {
        case 's': scheme = v; break;
        case 'h': host = v; break;
        case 'o': port = v; break;
        case 'p': path = v; break;
        case 'q': query = v; break;
        case 'f': frag = v; break;
        case 'u': user = v; break;
        case 'w': pass = v; break;
        default: params = 1; break;
        }
    }
    put(o, scheme.s, scheme.n);
    put(o, "://", 3);
    if (user.n > 0 || pass.n > 0) {
        if (user.n > 0) put(o, user.s, user.n);
        if (pass.n > 0) { putch(o, ':'); put(o, pass.s, pass.n); }
        putch(o, '@');
    }
    put(o, host.s, host.n);
    if (port.n > 0) { putch(o, ':'); put(o, port.s, port.n); }
    if (path.n > 0) put(o, path.s, path.n);
    else putch(o, '/');
    if (params) {
        size_t n0 = o->n;
        transform_query(plan, query.n > 0 ? span(query.s + 1, query.s + query.n) : query, o);
        if (o->n == n0 && query.n == 1) putch(o, '?');   /* a bare '?' held nothing to remove */
    }
    else if (query.n > 1) put(o, query.s, query.n);
    if (frag.n > 1) put(o, frag.s, frag.n);
    return 1;
}

static int apply_regex(const char *plan, const drx *re, const char *url, obuf *o) {
    size_t cap[DRX_CAPS], n = strlen(url);
    if (re == NULL || drx_match(re, url, n, cap) != 1) return 0;
    put(o, url, cap[0]);
    for (const char *c = plan; *c != '\0'; ++c) {
        if (*c != '\\') { putch(o, *c); continue; }
        ++c;
        if (*c == '\0') return 0;
        if (*c == '\\') { putch(o, '\\'); continue; }
        size_t g = (size_t)(*c - '0') * 2;
        if (g + 1 >= DRX_CAPS) return 0;
        if (cap[g] != DRX_NONE && cap[g + 1] != DRX_NONE) put(o, url + cap[g], cap[g + 1] - cap[g]);
    }
    put(o, url + cap[1], n - cap[1]);
    return 1;
}

int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap) {
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (plan == NULL || url == NULL || kind == DRD_PATH) return 0;
    obuf o = { out, 0, cap, 0 };
    int r = 1;
    if (kind == DRD_URL) put(&o, plan, strlen(plan));
    else if (kind == DRD_TRANSFORM) r = apply_transform(plan, url, &o);
    else r = apply_regex(plan, re, url, &o);
    if (!r || o.bad || !usable(out) || strcmp(out, url) == 0) { out[0] = '\0'; return 0; }
    return 1;
}
