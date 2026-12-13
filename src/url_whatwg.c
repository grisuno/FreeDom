/* url_whatwg -- see include/url_whatwg.h and spec/url_whatwg.md. */

#include "url_whatwg.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <lexbor/url/url.h>

#define LX(s) ((const lxb_char_t *)(s))

/* Growable output of one serializer call; a failed append sticks. */
typedef struct sink { char *s; size_t n, cap; int bad; } sink;

static void put(sink *k, const char *d, size_t n) {
    if (k->bad) return;
    if (n > UW_MAX_LEN * 4 || k->n > UW_MAX_LEN * 4) { k->bad = 1; return; }
    if (k->cap - k->n <= n) {
        size_t cap = k->cap != 0 ? k->cap : 64;
        while (cap - k->n <= n) cap *= 2;
        char *t = (char *)realloc(k->s, cap);
        if (t == NULL) { k->bad = 1; return; }
        k->s = t; k->cap = cap;
    }
    if (n != 0) memcpy(k->s + k->n, d, n);
    k->n += n;
    k->s[k->n] = '\0';
}

static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx) {
    sink *k = (sink *)ctx;
    put(k, (const char *)data, len);
    return k->bad ? LXB_STATUS_ERROR_MEMORY_ALLOCATION : LXB_STATUS_OK;
}

/*
 * Lexbor 3.0 copies the two bytes after a lone '%' in a path RAW, whatever they are ('?', '#', a
 * space, half a UTF-8 sequence), so the result did not even parse back to itself. A lone '%' never
 * reaches it: it travels as a private-use character absent from the input, whose encoded form is
 * turned back into '%' in every serialized component.
 */
#define MARK_N 64u
typedef struct mark { char raw[4], enc[10]; } mark;   /* raw[0] == 0: no lone '%' in the input */

static int is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

static int lone_percent(const char *s, size_t n, size_t i) {
    return s[i] == '%' && !(n - i > 2 && is_hex(s[i + 1]) && is_hex(s[i + 2]));
}

static int has_lone(const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i)
        if (lone_percent(s, n, i)) return 1;
    return 0;
}

static int contains(const char *s, size_t n, const char *pat, size_t pn) {
    for (size_t i = 0; pn <= n && i <= n - pn; ++i)
        if (memcmp(s + i, pat, pn) == 0) return 1;
    return 0;
}

/* Picks a mark for the pair of inputs (either may be NULL/0). 0 when every candidate is taken. */
static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn) {
    memset(m, 0, sizeof *m);
    if (!has_lone(a, an) && !has_lone(b, bn)) return 1;
    static const char HX[] = "0123456789ABCDEF";
    for (unsigned k = 0; k < MARK_N; ++k) {            /* U+E000 + k = EE 80 (80 + k) */
        const unsigned char u[3] = { 0xEE, 0x80, (unsigned char)(0x80u + k) };
        for (int i = 0; i < 3; ++i) {
            m->raw[i] = (char)u[i];
            m->enc[i * 3] = '%';
            m->enc[i * 3 + 1] = HX[u[i] >> 4];
            m->enc[i * 3 + 2] = HX[u[i] & 15];
        }
        if (!contains(a, an, m->raw, 3) && !contains(b, bn, m->raw, 3)
            && !contains(a, an, m->enc, 9) && !contains(b, bn, m->enc, 9)) return 1;
    }
    return 0;
}

/* Copy of `s` with every lone '%' marked. NULL on allocation failure. */
static char *marked(const mark *m, const char *s, size_t n, size_t *out_n) {
    if (n > UW_MAX_LEN) return NULL;
    char *o = (char *)malloc(n * 3 + 1);
    if (o == NULL) return NULL;
    size_t k = 0;
    for (size_t i = 0; i < n; ++i) {
        if (m->raw[0] != 0 && lone_percent(s, n, i)) { memcpy(o + k, m->raw, 3); k += 3; }
        else o[k++] = s[i];
    }
    o[k] = '\0';
    *out_n = k;
    return o;
}

static void unmark(const mark *m, sink *k) {
    if (m == NULL || m->raw[0] == 0 || k->s == NULL) return;
    size_t w = 0;
    for (size_t i = 0; i < k->n; ) {
        if (k->n - i >= 9 && memcmp(k->s + i, m->enc, 9) == 0) { k->s[w++] = '%'; i += 9; }
        else if (k->n - i >= 3 && memcmp(k->s + i, m->raw, 3) == 0) { k->s[w++] = '%'; i += 3; }
        else k->s[w++] = k->s[i++];
    }
    k->n = w;
    k->s[w] = '\0';
}

/* The page hands USVStrings, so anything else is a caller's mistake: Lexbor drops such bytes. */
static int valid_utf8(const char *s, size_t n) {
    const unsigned char *p = (const unsigned char *)s;
    for (size_t i = 0; i < n; ) {
        unsigned char c = p[i];
        size_t l = c < 0x80 ? 1 : (c >= 0xC2 && c < 0xE0) ? 2 : (c >= 0xE0 && c < 0xF0) ? 3
                 : (c >= 0xF0 && c < 0xF5) ? 4 : 0;
        if (l == 0 || l > n - i) return 0;
        for (size_t j = 1; j < l; ++j) if ((p[i + j] & 0xC0) != 0x80) return 0;
        if ((c == 0xE0 && p[i + 1] < 0xA0) || (c == 0xED && p[i + 1] > 0x9F)
            || (c == 0xF0 && p[i + 1] < 0x90) || (c == 0xF4 && p[i + 1] > 0x8F)) return 0;
        i += l;
    }
    return 1;
}

static int emit(sink *k, const mark *m, uw_span *out) {
    put(k, "", 0);
    if (k->bad) { free(k->s); return 0; }
    unmark(m, k);
    out->s = k->s; out->n = k->n;
    return 1;
}

static int has_tuple_origin(const uw_span *proto) {
    static const char *const T[] = { "http:", "https:", "ws:", "wss:", "ftp:" };
    for (size_t i = 0; i < sizeof T / sizeof T[0]; ++i)
        if (strcmp(proto->s, T[i]) == 0) return 1;
    return 0;
}

static int origin_of(uw_url *u, int nested) {
    const uw_span *p = &u->part[UW_PROTOCOL];
    sink k = { 0 };
    if (has_tuple_origin(p)) {
        put(&k, p->s, p->n);
        put(&k, "//", 2);
        put(&k, u->part[UW_HOST].s, u->part[UW_HOST].n);
    } else {
        uw_url in;
        const uw_span *path = &u->part[UW_PATHNAME];
        if (!nested && strcmp(p->s, "blob:") == 0
            && uw_parse(path->s, path->n, NULL, 0, &in) == UW_OK) {
            int web = strncmp(in.part[UW_PROTOCOL].s, "http", 4) == 0;
            put(&k, web ? in.part[UW_ORIGIN].s : "null", web ? in.part[UW_ORIGIN].n : 4);
            uw_free(&in);
        } else put(&k, "null", 4);
    }
    return emit(&k, NULL, &u->part[UW_ORIGIN]);
}

/* Every component of `url` in its API form (the getters of URL Standard 6.1). */
static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out) {
    uw_url u;
    memset(&u, 0, sizeof u);
    int ok = 1;
    for (int i = 0; ok && i < UW_ORIGIN; ++i) {
        sink k = { 0 };
        lxb_status_t st = LXB_STATUS_OK;
        switch ((uw_part)i) {
        case UW_HREF: st = lxb_url_serialize(url, sink_cb, &k, false); break;
        case UW_PROTOCOL: st = lxb_url_serialize_scheme(url, sink_cb, &k); put(&k, ":", 1); break;
        case UW_USERNAME: st = lxb_url_serialize_username(url, sink_cb, &k); break;
        case UW_PASSWORD: st = lxb_url_serialize_password(url, sink_cb, &k); break;
        case UW_HOST:
        case UW_HOSTNAME:
            if (url->host.type != LXB_URL_HOST_TYPE__UNDEF) st = lxb_url_serialize_host(&url->host, sink_cb, &k);
            if (i == UW_HOST && url->has_port) { put(&k, ":", 1); st = lxb_url_serialize_port(url, sink_cb, &k); }
            break;
        case UW_PORT: if (url->has_port) st = lxb_url_serialize_port(url, sink_cb, &k); break;
        case UW_PATHNAME: st = lxb_url_serialize_path(&url->path, sink_cb, &k); break;
        case UW_SEARCH:
            if (url->query.length != 0) { put(&k, "?", 1); st = lxb_url_serialize_query(url, sink_cb, &k); }
            break;
        case UW_HASH:
            if (url->fragment.length != 0) { put(&k, "#", 1); st = lxb_url_serialize_fragment(url, sink_cb, &k); }
            break;
        default: break;
        }
        if (st != LXB_STATUS_OK) k.bad = 1;
        ok = emit(&k, m, &u.part[i]);
    }
    if (ok) ok = origin_of(&u, 0);
    if (!ok) { uw_free(&u); return UW_ERR_NOMEM; }
    *out = u;
    return UW_OK;
}

static lxb_url_parser_t *parser_open(void) {
    lxb_url_parser_t *p = lxb_url_parser_create();
    if (p != NULL && lxb_url_parser_init(p, NULL) == LXB_STATUS_OK) return p;
    return lxb_url_parser_destroy(p, true);
}

static void parser_close(lxb_url_parser_t *p) {
    if (p == NULL) return;
    lxb_url_parser_memory_destroy(p);
    (void)lxb_url_parser_destroy(p, true);
}

uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out) {
    if (out == NULL) return UW_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (in == NULL) return UW_ERR_NULL_ARG;
    if (base == NULL) base_len = 0;
    if (in_len > UW_MAX_LEN || base_len > UW_MAX_LEN) return UW_ERR_INVALID;
    mark m;
    if (!valid_utf8(in, in_len) || !valid_utf8(base, base_len)
        || !mark_pick(&m, in, in_len, base, base_len)) return UW_ERR_INVALID;
    size_t in_m = 0, base_m = 0;
    char *in2 = marked(&m, in, in_len, &in_m);
    char *base2 = base != NULL ? marked(&m, base, base_len, &base_m) : NULL;
    lxb_url_parser_t *p = parser_open();
    if (p == NULL || in2 == NULL || (base != NULL && base2 == NULL)) {
        parser_close(p); free(in2); free(base2);
        return UW_ERR_NOMEM;
    }
    uw_status st = UW_ERR_INVALID;
    const lxb_url_t *b = NULL;
    if (base != NULL) b = lxb_url_parse(p, NULL, LX(base2), base_m);
    if (base == NULL || b != NULL) {
        lxb_url_t *u = lxb_url_parse(p, b, LX(in2), in_m);
        if (u != NULL) st = fill(u, &m, out);
    }
    parser_close(p);
    free(in2); free(base2);
    return st;
}

uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n) {
    if (u == NULL || v == NULL || u->part[UW_HREF].s == NULL) return UW_ERR_NULL_ARG;
    if (n > UW_MAX_LEN || part >= UW_ORIGIN) return UW_ERR_INVALID;
    uw_url next;
    if (part == UW_HREF) {
        uw_status s = uw_parse(v, n, NULL, 0, &next);
        if (s != UW_OK) return s;
        uw_free(u);
        *u = next;
        return UW_OK;
    }
    /* URL Standard "cannot have a username/password/port"; Lexbor writes them anyway. */
    if ((part == UW_USERNAME || part == UW_PASSWORD || part == UW_PORT)
        && (u->part[UW_HOSTNAME].n == 0 || strcmp(u->part[UW_PROTOCOL].s, "file:") == 0)) return UW_OK;
    const uw_span *h = &u->part[UW_HREF];
    mark m;
    if (!valid_utf8(v, n) || !mark_pick(&m, h->s, h->n, v, n)) return UW_ERR_INVALID;
    size_t hm = 0, vm = 0;
    char *h2 = marked(&m, h->s, h->n, &hm), *v2 = marked(&m, v, n, &vm);
    lxb_url_parser_t *p = parser_open();
    if (p == NULL || h2 == NULL || v2 == NULL) { parser_close(p); free(h2); free(v2); return UW_ERR_NOMEM; }
    uw_status st = UW_ERR_INVALID;
    lxb_url_t *l = lxb_url_parse(p, NULL, LX(h2), hm);
    if (l != NULL) {
        /* A value the standard rejects leaves the URL as it was: the status is not an error here. */
        switch (part) {
        case UW_PROTOCOL: (void)lxb_url_api_protocol_set(l, p, LX(v2), vm); break;
        case UW_USERNAME: (void)lxb_url_api_username_set(l, LX(v2), vm); break;
        case UW_PASSWORD: (void)lxb_url_api_password_set(l, LX(v2), vm); break;
        case UW_HOST: (void)lxb_url_api_host_set(l, p, LX(v2), vm); break;
        case UW_HOSTNAME: (void)lxb_url_api_hostname_set(l, p, LX(v2), vm); break;
        case UW_PORT: (void)lxb_url_api_port_set(l, p, LX(v2), vm); break;
        case UW_PATHNAME: (void)lxb_url_api_pathname_set(l, p, LX(v2), vm); break;
        case UW_SEARCH: (void)lxb_url_api_search_set(l, p, LX(v2), vm); break;
        case UW_HASH: (void)lxb_url_api_hash_set(l, p, LX(v2), vm); break;
        default: break;
        }
        st = fill(l, &m, &next);
        /* A setter never leaves a URL that does not parse back to itself: such a value is ignored. */
        uw_url again;
        if (st == UW_OK && uw_parse(next.part[UW_HREF].s, next.part[UW_HREF].n, NULL, 0, &again) == UW_OK) {
            int same = strcmp(again.part[UW_HREF].s, next.part[UW_HREF].s) == 0;
            uw_free(&next);
            if (same) { uw_free(u); *u = again; } else uw_free(&again);
        } else if (st == UW_OK) uw_free(&next);
    }
    parser_close(p);
    free(h2); free(v2);
    return st;
}

void uw_free(uw_url *u) {
    if (u == NULL) return;
    for (int i = 0; i < UW_N; ++i) free(u->part[i].s);
    memset(u, 0, sizeof *u);
}
