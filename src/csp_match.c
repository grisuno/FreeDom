/*
 * csp_match -- see include/csp_match.h and spec/csp.md.
 */
#include "csp_match.h"

#include <stdlib.h>

#include "csp_internal.h"
#include "sri.h"

typedef struct url_parts { span scheme, host, port, path; } url_parts;

static const char *const CHAIN[CSPM_KIND_COUNT][5] = {
    { "script-src-elem", "script-src", "default-src", NULL },
    { "style-src-elem", "style-src", "default-src", NULL },
    { "img-src", "default-src", NULL }, { "font-src", "default-src", NULL }, { "connect-src", "default-src", NULL },
    { "media-src", "default-src", NULL }, { "frame-src", "child-src", "default-src", NULL },
    { "worker-src", "child-src", "script-src", "default-src", NULL }, { "object-src", "default-src", NULL },
    { "manifest-src", "default-src", NULL }, { "form-action", NULL }, { "base-uri", NULL },
};
static const char *const EVAL_CHAIN[] = { "script-src", "default-src", NULL };

static int same_ci(span a, span b) {
    if (a.n != b.n) return 0;
    for (size_t i = 0; i < a.n; ++i)
        if (lower(a.p[i]) != lower(b.p[i])) return 0;
    return 1;
}

static size_t find_char(span s, char c) {
    size_t i = 0;
    while (i < s.n && s.p[i] != c) ++i;
    return i;
}

static span cut(span s, size_t from, size_t to) { return (span){ s.p + from, to - from }; }

/* host[:port] of an authority or of a source; an IPv6 address keeps its brackets. */
static void split_host(span a, span *host, span *port) {
    size_t close = a.n > 0 && a.p[0] == '[' ? find_char(a, ']') : 0;
    size_t colon = close + find_char(cut(a, close, a.n), ':');
    *host = cut(a, 0, colon);
    *port = colon < a.n ? cut(a, colon + 1, a.n) : (span){ a.p + a.n, 0 };
}

static int split_url(const char *u, url_parts *o) {
    memset(o, 0, sizeof *o);
    if (u == NULL) return 0;
    span s = { u, strlen(u) };
    size_t colon = find_char(s, ':');
    if (colon == 0 || colon == s.n) return 0;
    o->scheme = cut(s, 0, colon);
    s = cut(s, colon + 1, s.n);
    if (s.n < 2 || s.p[0] != '/' || s.p[1] != '/') return 1;        /* data:, blob:, about: have no host */
    s = cut(s, 2, s.n);
    size_t end = 0;
    while (end < s.n && s.p[end] != '/' && s.p[end] != '?' && s.p[end] != '#') ++end;
    span auth = cut(s, 0, end);
    for (size_t at = find_char(auth, '@'); at < auth.n; at = find_char(auth, '@')) auth = cut(auth, at + 1, auth.n);
    split_host(auth, &o->host, &o->port);
    s = cut(s, end, s.n);
    size_t stop = 0;
    while (stop < s.n && s.p[stop] != '?' && s.p[stop] != '#') ++stop;
    o->path = cut(s, 0, stop);
    return 1;
}

/* A source's scheme admits its secure and its WebSocket forms, never a weaker one (as Firefox). */
static int scheme_ok(span want, span have) {
    if (same_ci(want, have)) return 1;
    if (is(want, "http")) return is(have, "https") || is(have, "ws") || is(have, "wss");
    if (is(want, "https")) return is(have, "wss");
    return is(want, "ws") && is(have, "wss");
}

static const char *default_port(span scheme) {
    return is(scheme, "https") || is(scheme, "wss") ? "443" : is(scheme, "http") || is(scheme, "ws") ? "80" : "";
}

static int port_ok(span want, const url_parts *u) {
    const char *def = default_port(u->scheme);
    span have = u->port.n > 0 ? u->port : (span){ def, strlen(def) };
    if (want.n == 0) return is(have, def);
    return is(want, "*") || same_ci(want, have) || (is(want, "80") && is(have, "443"));
}

static int host_ok(span want, span have) {
    if (have.n == 0) return 0;
    if (want.n > 1 && want.p[0] == '*' && want.p[1] == '.') {
        span tail = cut(want, 1, want.n);                           /* ".example.com": never example.com itself */
        return have.n > tail.n && same_ci(tail, cut(have, have.n - tail.n, have.n));
    }
    return is(want, "*") || same_ci(want, have);
}

static int hex(char c) { return c >= '0' && c <= '9' ? c - '0' : lower(c) >= 'a' && lower(c) <= 'f' ? lower(c) - 'a' + 10 : -1; }

/* The byte at *i, percent-decoded; moves past it. */
static int path_byte(span s, size_t *i) {
    if (s.p[*i] == '%' && s.n - *i > 2 && hex(s.p[*i + 1]) >= 0 && hex(s.p[*i + 2]) >= 0) {
        int v = hex(s.p[*i + 1]) * 16 + hex(s.p[*i + 2]);
        *i += 3;
        return v;
    }
    return (unsigned char)s.p[(*i)++];
}

static int path_ok(span want, span have) {
    if (want.n == 0 || (want.n == 1 && want.p[0] == '/')) return 1;
    size_t i = 0, j = 0;
    while (i < want.n && j < have.n)
        if (path_byte(want, &i) != path_byte(have, &j)) return 0;
    return i == want.n && (j == have.n || want.p[want.n - 1] == '/');
}

static int self_ok(const url_parts *self, const url_parts *u) {
    if (self->host.n == 0 || !same_ci(self->host, u->host) || !scheme_ok(self->scheme, u->scheme)) return 0;
    const char *sd = default_port(self->scheme), *ud = default_port(u->scheme);
    span sp = self->port.n > 0 ? self->port : (span){ sd, strlen(sd) }, up = u->port.n > 0 ? u->port : (span){ ud, strlen(ud) };
    return same_ci(sp, up) || (is(sp, sd) && is(up, ud));
}

static int source_ok(span t, const url_parts *u, const url_parts *self, int redirected) {
    if (t.p[0] == '\'') return is(t, "'self'") && self_ok(self, u);
    if (is(t, "*")) return u->host.n > 0 ? is(u->scheme, "http") || is(u->scheme, "https") || is(u->scheme, "ws") || is(u->scheme, "wss")
                                              || same_ci(u->scheme, self->scheme)
                                         : same_ci(u->scheme, self->scheme);
    size_t colon = find_char(t, ':');
    if (colon + 1 == t.n) return scheme_ok(cut(t, 0, colon), u->scheme);
    span scheme = self->scheme, rest = t;
    if (colon + 2 < t.n && t.p[colon + 1] == '/' && t.p[colon + 2] == '/') { scheme = cut(t, 0, colon); rest = cut(t, colon + 3, t.n); }
    size_t slash = find_char(rest, '/');
    span host, port, path = cut(rest, slash, rest.n);
    split_host(cut(rest, 0, slash), &host, &port);
    return host.n > 0 && scheme_ok(scheme, u->scheme) && host_ok(host, u->host) && port_ok(port, u) && (redirected || path_ok(path, u->path));
}

/* "'nonce-X'" against the element's nonce: case matters. */
static int nonce_ok(span t, const cspm_asker *who) {
    static const size_t H = sizeof "'nonce-" - 1;
    size_t n = who != NULL && who->nonce != NULL ? strlen(who->nonce) : 0;
    return n > 0 && starts(t, "'nonce-") && t.n == H + n + 1 && t.p[t.n - 1] == '\'' && memcmp(t.p + H, who->nonce, n) == 0;
}

static int is_hash(span t) { return starts(t, "'sha256-") || starts(t, "'sha384-") || starts(t, "'sha512-"); }

static int hash_ok(span t, const char *s, size_t n) {
    return is_hash(t) && t.p[t.n - 1] == '\'' && sri_hash_ok(t.p + 1, t.n - 2, s != NULL ? s : "", n);
}

typedef int (*judge_fn)(span sources, const void *ctx);

/* Every policy of list that declares one of chain must be admitted by judge. */
static int every_policy(const char *list, const char *const *chain, judge_fn judge, const void *ctx) {
    if (list == NULL) return 1;
    span rest = { list, strlen(list) }, one, src;
    if (rest.n > CSPM_LIST_MAX) return 0;
    while (next_part(&rest, ',', &one))
        if (find_directive(one, chain, &src) && !judge(src, ctx)) return 0;
    return 1;
}

static int has_token(span sources, const char *want) {
    span t;
    while (next_token(&sources, &t))
        if (is(t, want)) return 1;
    return 0;
}

typedef struct url_ask { cspm_kind k; url_parts u, self; const cspm_asker *who; int redirected; } url_ask;

static int judge_url(span sources, const void *vask) {
    const url_ask *a = (const url_ask *)vask;
    const int elem = a->k == CSPM_SCRIPT || a->k == CSPM_STYLE;
    const int strict = has_token(sources, "'strict-dynamic'");
    const int dynamic = a->k == CSPM_SCRIPT && strict;
    if (a->k == CSPM_WORKER && strict) return 1;        /* a worker has no nonce: strict-dynamic itself trusts it */
    if (dynamic && a->who != NULL && a->who->inserted) return 1;
    span t;
    while (next_token(&sources, &t)) {
        if (elem && nonce_ok(t, a->who)) return 1;
        if (!dynamic && source_ok(t, &a->u, &a->self, a->redirected)) return 1;
    }
    return 0;
}

int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int redirected) {
    if ((unsigned)k >= CSPM_KIND_COUNT) return 0;
    if (list == NULL) return 1;
    url_ask a = { .k = k, .who = who, .redirected = redirected };
    (void)split_url(self, &a.self);
    if (!split_url(url, &a.u)) return 0;
    return every_policy(list, CHAIN[k], judge_url, &a);
}

typedef struct inline_ask { cspm_kind k; const char *s; size_t n; const cspm_asker *who; } inline_ask;

static int judge_inline(span sources, const void *vask) {
    const inline_ask *a = (const inline_ask *)vask;
    int all = 0, strict = 0;
    span t;
    while (next_token(&sources, &t)) {
        if (nonce_ok(t, a->who) || hash_ok(t, a->s, a->n)) return 1;
        if (is(t, "'unsafe-inline'")) all = 1;
        else if (is_hash(t) || starts(t, "'nonce-")) strict = 1;
        else if (is(t, "'strict-dynamic'")) {
            if (a->k == CSPM_SCRIPT && a->who != NULL && a->who->inserted) return 1;
            if (a->k == CSPM_SCRIPT) strict = 1;
        }
    }
    return all && !strict;
}

int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who) {
    if (k != CSPM_SCRIPT && k != CSPM_STYLE) return 0;
    const inline_ask a = { k, s, n, who };
    return every_policy(list, CHAIN[k], judge_inline, &a);
}

static const char *const STYLE_ATTR[] = { "style-src-attr", "style-src", "default-src", NULL };

static int judge_style_attr(span sources, const void *vask) {
    const inline_ask *a = (const inline_ask *)vask;
    const int hashes = has_token(sources, "'unsafe-hashes'");
    int all = 0, strict = 0;
    span t;
    while (next_token(&sources, &t)) {
        if (hashes && hash_ok(t, a->s, a->n)) return 1;
        if (is(t, "'unsafe-inline'")) all = 1;
        else if (is_hash(t) || starts(t, "'nonce-")) strict = 1;
    }
    return all && !strict;
}

int cspm_style_attr_ok(const char *list, const char *s, size_t n) {
    const inline_ask a = { CSPM_STYLE, s, n, NULL };
    return every_policy(list, STYLE_ATTR, judge_style_attr, &a);
}

static int judge_eval(span sources, const void *wasm) {
    return has_token(sources, "'unsafe-eval'") || (wasm != NULL && has_token(sources, "'wasm-unsafe-eval'"));
}

int cspm_eval_ok(const char *list) { return every_policy(list, EVAL_CHAIN, judge_eval, NULL); }
int cspm_wasm_ok(const char *list) { return every_policy(list, EVAL_CHAIN, judge_eval, ""); }

static const char *const ANCESTORS[] = { "frame-ancestors", NULL };

static int judge_never(span sources, const void *ctx) { (void)sources; (void)ctx; return 0; }

int cspm_has_ancestors(const char *list) { return !every_policy(list, ANCESTORS, judge_never, NULL); }

int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self) {
    url_ask a = { .k = CSPM_FRAME, .redirected = 1 };              /* an origin: the path of a source does not count */
    (void)split_url(self, &a.self);
    (void)split_url(ancestor, &a.u);                               /* an opaque one stays empty: no source has it */
    return every_policy(list, ANCESTORS, judge_url, &a);
}

const char *cspm_directive(cspm_kind k) { return (unsigned)k < CSPM_KIND_COUNT ? CHAIN[k][0] : ""; }

char *cspm_from_headers(const char *lines, int *bad) {
    static const char H[] = "content-security-policy:", SHUT[] = "default-src 'none'; frame-ancestors 'none'; sandbox";
    if (bad != NULL) *bad = 0;
    if (lines == NULL) return NULL;
    span rest = { lines, strlen(lines) }, line;
    size_t need = 0;
    while (next_part(&rest, '\n', &line))
        if (starts(line, H)) need += line.n - (sizeof H - 1) + 1;
    if (need == 0) return NULL;
    const int shut = need > CSPM_LIST_MAX;
    char *o = (char *)calloc(shut ? sizeof SHUT : need, 1);
    if (o == NULL) { if (bad != NULL) *bad = 1; return NULL; }
    if (shut) { memcpy(o, SHUT, sizeof SHUT); return o; }
    size_t at = 0;
    rest = (span){ lines, strlen(lines) };
    while (next_part(&rest, '\n', &line)) {
        if (!starts(line, H)) continue;
        if (at > 0) o[at++] = ',';
        span v = cut(line, sizeof H - 1, line.n);
        while (v.n > 0 && is_ws(v.p[v.n - 1])) --v.n;
        memcpy(o + at, v.p, v.n);
        at += v.n;
    }
    return o;
}
