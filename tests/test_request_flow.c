/*
 * Requests of any method end to end (spec/secure_fetch.md "Metodos"): a TLS server on the loopback
 * inside this process records what arrives and answers with redirects.
 */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>

#include <arpa/inet.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h>
#include <unistd.h>

#include <openssl/evp.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>

#include "request_policy.h"
#include "secure_fetch.h"

#define MAX_SEEN 8

static struct server {
    int       fd, port;
    SSL_CTX  *ctx;
    pthread_t th;
    char      seen[MAX_SEEN][4096];
    size_t    n;
    const char *extra;   /* response lines every answer carries */
} S = { .extra = "" };

static void answer(SSL *ssl, const char *req) {
    char path[128] = "", out[512];
    if (sscanf(req, "%*31s %127s", path) != 1) return;
    int code = 0;
    char host[64] = "", rest[64] = "";
    int n;
    if (sscanf(path, "/%d/%63[^/]/%63s", &code, host, rest) == 3 && code >= 300 && code < 400)
        n = snprintf(out, sizeof out, "HTTP/1.1 %d X\r\n%sLocation: https://%s:%d/%s\r\nContent-Length: 0\r\nConnection: close\r\n\r\n",
                     code, S.extra, host, S.port, rest);
    else
        n = snprintf(out, sizeof out, "HTTP/1.1 200 OK\r\n%sContent-Length: %d\r\nConnection: close\r\n\r\n%s", S.extra, 2,
                     strncmp(req, "HEAD ", 5) == 0 ? "" : "ok");
    if (n > 0 && (size_t)n < sizeof out) SSL_write(ssl, out, n);
}

static void *serve(void *arg) {
    (void)arg;
    for (;;) {
        int c = accept(S.fd, NULL, NULL);
        if (c < 0) return NULL;
        SSL *ssl = SSL_new(S.ctx);
        SSL_set_fd(ssl, c);
        if (SSL_accept(ssl) == 1 && S.n < MAX_SEEN) {
            char *b = S.seen[S.n];
            size_t n = 0, want = 0;
            while (n + 1 < sizeof S.seen[0]) {
                int r = SSL_read(ssl, b + n, (int)(sizeof S.seen[0] - 1 - n));
                if (r <= 0) break;
                n += (size_t)r;
                b[n] = '\0';
                char *end = strstr(b, "\r\n\r\n");
                if (end == NULL) continue;
                char *cl = strcasestr(b, "\r\ncontent-length:");
                want = (size_t)(end + 4 - b) + (cl != NULL && cl < end ? (size_t)atoi(cl + 17) : 0);
                if (n >= want) break;
            }
            if (n > 0) { ++S.n; answer(ssl, b); }
            SSL_shutdown(ssl);
        }
        SSL_free(ssl);
        close(c);
    }
}

static int setup(void **state) {
    (void)state;
    sf_global_init();
    EVP_PKEY *k = EVP_RSA_gen(3072);
    X509 *x = X509_new();
    ASN1_INTEGER_set(X509_get_serialNumber(x), 1);
    X509_gmtime_adj(X509_getm_notBefore(x), -60);
    X509_gmtime_adj(X509_getm_notAfter(x), 3600);
    X509_set_pubkey(x, k);
    X509_NAME_add_entry_by_txt(X509_get_subject_name(x), "CN", MBSTRING_ASC, (const unsigned char *)"localhost", -1, -1, 0);
    X509_set_issuer_name(x, X509_get_subject_name(x));
    if (!X509_sign(x, k, EVP_sha256())) return -1;
    S.ctx = SSL_CTX_new(TLS_server_method());
    if (S.ctx == NULL || SSL_CTX_use_certificate(S.ctx, x) != 1 || SSL_CTX_use_PrivateKey(S.ctx, k) != 1) return -1;
    X509_free(x);
    EVP_PKEY_free(k);
    struct sockaddr_in a = { .sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK) };
    socklen_t al = sizeof a;
    S.fd = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    if (S.fd < 0 || bind(S.fd, (struct sockaddr *)&a, sizeof a) != 0 || listen(S.fd, 8) != 0
        || getsockname(S.fd, (struct sockaddr *)&a, &al) != 0) return -1;
    S.port = ntohs(a.sin_port);
    return pthread_create(&S.th, NULL, serve, NULL);
}

static int teardown(void **state) {
    (void)state;
    shutdown(S.fd, SHUT_RDWR);
    close(S.fd);
    pthread_join(S.th, NULL);
    SSL_CTX_free(S.ctx);
    return 0;
}

static size_t (*g_hdr_cb)(void *, const char *, const char *, const char *, char *, size_t);

static int (*g_hop_cb)(void *, const char *, const char *, const char *, long, const char *);

static rqm_dest g_dest = RQM_FETCH;
static const char *g_from, *g_top, *g_nav;   /* who asks, the page in the address bar, the page left */
static int g_opaque, g_apart;

static sf_status ask(const char *method, const char *path, const char *body, const char *headers, long *code) {
    char url[256];
    snprintf(url, sizeof url, "https://127.0.0.1:%d%s", S.port, path);
    sf_config cfg = sf_config_default();
    cfg.insecure = 1;
    cfg.policy = SF_POLICY_PERMISSIVE;
    cfg.dest = g_dest;
    cfg.referrer_url = g_from;
    cfg.top_url = g_top;
    cfg.opaque = g_opaque;
    cfg.apart = g_apart;
    cfg.nav_from = g_nav;
    cfg.extra_headers = headers;
    cfg.hdr_cb = g_hdr_cb;
    cfg.hop_cb = g_hop_cb;
    cfg.username = "user";
    cfg.password = "secret";
    S.n = 0;
    memset(S.seen, 0, sizeof S.seen);
    sf_response r;
    memset(&r, 0, sizeof r);
    int dg = 0;
    sf_status s = sf_request_navigable(url, &cfg, method, body, body != NULL ? strlen(body) : 0, &r, &dg, 0);
    if (code != NULL) *code = r.http_code;
    sf_response_free(&r);
    return s;
}

static int starts(size_t i, const char *line) { return strncmp(S.seen[i], line, strlen(line)) == 0; }
static int has(size_t i, const char *what) { return strcasestr(S.seen[i], what) != NULL; }

#define HDRS "Content-Type: application/json\nX-Page: 1\n"

static void test_every_method_reaches_the_server(void **state) {
    (void)state;
    static const char *const m[] = { "PUT", "PATCH", "DELETE", "POST", "OPTIONS" };
    for (size_t i = 0; i < sizeof m / sizeof m[0]; ++i) {
        long code = 0;
        char line[64];
        assert_int_equal(ask(m[i], "/x", "{\"a\":1}", HDRS, &code), SF_OK);
        assert_int_equal(code, 200);
        assert_int_equal(S.n, 1);
        snprintf(line, sizeof line, "%s /x HTTP/1.1\r\n", m[i]);
        assert_true(starts(0, line));
        assert_true(has(0, "content-type: application/json"));
        assert_true(has(0, "\r\n\r\n{\"a\":1}"));
    }
    assert_int_equal(ask("DELETE", "/x", NULL, NULL, NULL), SF_OK);
    assert_true(starts(0, "DELETE /x "));
    assert_false(has(0, "content-length"));
    assert_int_equal(ask("HEAD", "/x", NULL, NULL, NULL), SF_OK);
    assert_true(starts(0, "HEAD /x "));
    assert_int_equal(ask("GET", "/x", NULL, NULL, NULL), SF_OK);
    assert_true(starts(0, "GET /x "));
}

static void test_a_method_no_page_may_use_never_leaves(void **state) {
    (void)state;
    static const char *const m[] = { "CONNECT", "TRACE", "track", "GET /y HTTP/1.1\r\nX:", "", "A B" };
    for (size_t i = 0; i < sizeof m / sizeof m[0]; ++i) {
        assert_int_not_equal(ask(m[i], "/x", "b", NULL, NULL), SF_OK);
        assert_int_equal(S.n, 0);
    }
}

static void test_redirects_follow_the_method(void **state) {
    (void)state;
    static const struct { const char *method, *path, *then; int body; } c[] = {
        { "POST", "/302/127.0.0.1/y", "GET /y ", 0 }, { "POST", "/301/127.0.0.1/y", "GET /y ", 0 },
        { "PUT", "/303/127.0.0.1/y", "GET /y ", 0 },  { "PUT", "/302/127.0.0.1/y", "PUT /y ", 1 },
        { "POST", "/307/127.0.0.1/y", "POST /y ", 1 }, { "DELETE", "/308/127.0.0.1/y", "DELETE /y ", 1 },
    };
    for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i) {
        long code = 0;
        assert_int_equal(ask(c[i].method, c[i].path, "{}", HDRS, &code), SF_OK);
        assert_int_equal(code, 200);
        assert_int_equal(S.n, 2);
        assert_true(starts(1, c[i].then));
        assert_int_equal(has(1, "\r\n\r\n{}"), c[i].body);
        assert_int_equal(has(1, "content-type"), c[i].body);
        assert_true(has(1, "x-page: 1"));
    }
}

/* What proves who the user is to one origin never reaches the one it redirects to. */
static void test_credentials_stay_with_their_origin(void **state) {
    (void)state;
    static const char *const m[] = { "GET", "POST", "PUT" };
    for (size_t i = 0; i < sizeof m / sizeof m[0]; ++i) {
        assert_int_equal(ask(m[i], "/307/127.0.0.1/y", "b", NULL, NULL), SF_OK);
        assert_true(has(1, "authorization: basic"));
        assert_int_equal(ask(m[i], "/307/localhost/y", "b", NULL, NULL), SF_OK);
        assert_int_equal(S.n, 2);
        assert_true(has(0, "authorization: basic"));
        assert_false(has(1, "authorization"));
        assert_int_equal(ask(m[i], "/307/localhost/y", "b", "Authorization: Bearer t\nX-Page: 1\n", NULL), SF_OK);
        assert_true(has(0, "bearer t"));
        assert_false(has(1, "authorization"));
        assert_true(has(1, "x-page: 1"));
    }
}

/* An extension's modifyHeaders: judged on every hop, also over the headers libcurl writes itself. */
static size_t refuse(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap) {
    (void)ctx; (void)url; (void)method; (void)lines; (void)out; (void)cap;
    return SF_HDR_CANCEL;
}

static size_t first_host_only(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap) {
    (void)ctx;
    assert_non_null(strstr(lines, "User-Agent: "));
    assert_non_null(strstr(lines, "Accept-Encoding: "));
    assert_non_null(strstr(lines, "X-Page: 1\n"));
    (void)method;
    static const char ops[] = "-user-agent\n-accept-encoding\n-authorization\n=accept: x/y\n=x-page: 2\n=x-secret: k\n+via: v\n";
    if (strstr(url, "127.0.0.1") == NULL || sizeof ops > cap) return 0;
    memcpy(out, ops, sizeof ops);
    return sizeof ops - 1;
}

static void test_extension_headers_apply_per_hop(void **state) {
    (void)state;
    g_hdr_cb = refuse;                           /* stopped before a byte of it leaves */
    assert_int_equal(ask("GET", "/307/localhost/y", NULL, HDRS, NULL), SF_ERR_CANCELLED);
    assert_int_equal(S.n, 0);
    g_hdr_cb = first_host_only;
    sf_status s = ask("GET", "/307/localhost/y", NULL, HDRS, NULL);
    g_hdr_cb = NULL;
    assert_int_equal(s, SF_OK);
    assert_int_equal(S.n, 2);
    static const char *const gone[] = { "user-agent", "accept-encoding", "authorization", "x-page: 1" };
    for (size_t i = 0; i < 4; ++i) assert_false(has(0, gone[i]));
    assert_true(has(0, "\r\naccept: x/y\r\n"));
    assert_true(has(0, "\r\nx-page: 2\r\n"));
    assert_true(has(0, "\r\nx-secret: k\r\n"));
    assert_true(has(0, "\r\nvia: v\r\n"));
    assert_false(has(1, "x-secret"));
    assert_true(has(1, "user-agent"));
    assert_true(has(1, "x-page: 1"));
}

/* Where a redirect leads is judged before a connection is opened to it. */
static char g_hop[4][256];
static size_t g_hops;

static int note_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers) {
    (void)ctx;
    assert_true(g_hops < 4);
    snprintf(g_hop[g_hops++], sizeof g_hop[0], "%s %s>%s %ld %d", method, strrchr(from, '/'), strstr(to, "://") + 3, code,
             headers != NULL && strcasestr(headers, "location: ") != NULL);
    return strstr(to, "/stop") != NULL;
}

static void test_every_redirect_is_judged(void **state) {
    (void)state;
    static const char *const m[] = { "GET", "POST", "PUT" };
    static const char *const then[] = { "GET", "GET", "PUT" };   /* a 302 turns a POST into a GET */
    g_hop_cb = note_hop;
    for (size_t i = 0; i < 3; ++i) {
        char want[128];
        g_hops = 0;
        assert_int_equal(ask(m[i], "/302/localhost/y", "b", NULL, NULL), SF_OK);
        assert_int_equal(S.n, 2);
        assert_int_equal(g_hops, 1);
        snprintf(want, sizeof want, "%s /y>localhost:%d/y 302 1", then[i], S.port);
        assert_string_equal(g_hop[0], want);
        assert_int_equal(ask(m[i], "/302/localhost/stop", "b", NULL, NULL), SF_ERR_CANCELLED);
        assert_int_equal(S.n, 1);
    }
    /* A remembered permanent redirect is judged too, with no answer to show. */
    sf_rcache_clear();
    assert_int_equal(ask("GET", "/301/localhost/y", NULL, NULL, NULL), SF_OK);
    g_hops = 0;
    assert_int_equal(ask("GET", "/301/localhost/y", NULL, NULL, NULL), SF_OK);
    assert_int_equal(S.n, 1);
    assert_int_equal(g_hops, 1);
    assert_non_null(strstr(g_hop[0], " 0 0"));
    sf_rcache_clear();
    g_hop_cb = NULL;
}

/* A page's address loses its click identifiers when asked for and when a redirect crosses sites (spec/url_clean.md). */
static void test_click_identifiers_do_not_travel(void **state) {
    (void)state;
    g_dest = RQM_DOCUMENT;
    assert_int_equal(ask("GET", "/x?id=7&fbclid=me", NULL, NULL, NULL), SF_OK);
    assert_true(starts(0, "GET /x?id=7 "));
    assert_int_equal(ask("GET", "/302/localhost/y?gclid=me&id=7", NULL, NULL, NULL), SF_OK);
    assert_int_equal(S.n, 2);
    assert_true(starts(1, "GET /y?id=7 "));
    assert_int_equal(ask("GET", "/302/localhost/y?_x&wickedid", NULL, NULL, NULL), SF_OK);
    assert_true(starts(1, "GET /y?_x "));
    g_dest = RQM_FETCH;
    assert_int_equal(ask("GET", "/x?fbclid=me", NULL, NULL, NULL), SF_OK);
    assert_true(starts(0, "GET /x?fbclid=me "));
}

/* A server that says the session is over is obeyed, on a redirect too, and only about its own site. */
static void test_clear_site_data(void **state) {
    (void)state;
    static const char *const OTHER = "other.test\tFALSE\t/\tTRUE\t0\tk\tv";
    char got[128];
    assert_int_equal(sf_cookie_store(OTHER), 0);
    assert_int_equal(sf_cookie_store("#HttpOnly_127.0.0.1\tFALSE\t/\tTRUE\t0\tsid\ts"), 0);
    assert_int_equal(sf_cookie_store("127.0.0.1\tFALSE\t/in\tTRUE\t4102444800\tlong\tl"), 0);
    assert_int_equal(ask("GET", "/x", NULL, NULL, NULL), SF_OK);
    assert_true(has(0, "cookie: sid=s"));
    S.extra = "Set-Cookie: late=1\r\nClear-Site-Data: \"cookies\"\r\n";
    assert_int_equal(ask("GET", "/302/localhost/y", NULL, NULL, NULL), SF_OK);
    S.extra = "";
    assert_int_equal(sf_cookie_sent_for("https://127.0.0.1/in/", NULL, got, sizeof got), 0);
    assert_int_equal(ask("GET", "/in/x", NULL, NULL, NULL), SF_OK);
    assert_false(has(0, "\r\ncookie:"));
    assert_int_equal(sf_cookie_sent_for("https://other.test/", NULL, got, sizeof got), 3);
}

/* A third party has one cookie jar per site in the address bar: it cannot tell that the person who reads
 * one is the person who reads another. A frame's requests are of the page above it. */
static void test_a_third_party_is_a_stranger_on_each_site(void **state) {
    (void)state;
    char *c;
    S.extra = "Set-Cookie: id=42; Path=/\r\n";
    g_from = "https://localhost/";
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    S.extra = "";
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    assert_true(has(0, "cookie: id=42"));                     /* it works on that site */
    g_top = "https://localhost:9/other";
    g_from = "https://127.0.0.1/frame";
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    assert_true(has(0, "cookie: id=42"));
    c = sf_document_cookie("https://127.0.0.1/frame", g_top, NULL);
    assert_string_equal(c, "id=42");
    free(c);
    g_top = "https://127.0.0.2/";                             /* another site: not the same visitor */
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    assert_false(has(0, "\r\ncookie:"));
    g_top = g_from = NULL;                                    /* nor when it is visited itself */
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    assert_false(has(0, "\r\ncookie:"));
    c = sf_document_cookie("https://127.0.0.1/", NULL, "own=1; path=/");
    assert_string_equal(c, "own=1");
    free(c);
    S.extra = "Clear-Site-Data: \"cookies\"\r\n";              /* it forgets only what it kept there */
    g_from = "https://localhost/";
    assert_int_equal(ask("GET", "/pixel", NULL, NULL, NULL), SF_OK);
    S.extra = "";
    char got[64];
    assert_int_equal(sf_cookie_sent_for("https://127.0.0.1/", "https://localhost/", got, sizeof got), 0);
    assert_int_equal(sf_cookie_sent_for("https://127.0.0.1/", NULL, got, sizeof got), 5);
    g_from = NULL;
}

/* One SOCKS5 login read by a proxy that then hangs up: Tor gives each login its own circuit. */
static char g_login[2][600];
static void *socks_main(void *arg) {
    int ls = (int)(intptr_t)arg, c = accept(ls, NULL, NULL);
    unsigned char b[600];
    ssize_t n = read(c, b, sizeof b);
    if (n > 2 && write(c, "\x05\x02", 2) == 2 && (n = read(c, b, sizeof b)) > 2) {
        size_t un = b[1], pn = b[2 + un];
        (void)snprintf(g_login[0], sizeof g_login[0], "%.*s", (int)un, (char *)b + 2);
        (void)snprintf(g_login[1], sizeof g_login[1], "%.*s", (int)pn, (char *)b + 3 + un);
    }
    close(c);
    return NULL;
}

static void test_tor_circuit_of_each_site(void **state) {
    (void)state;
    static const char *const TOP[] = { "https://www.a.com/", "https://b.com/", NULL };
    static const char *const WANT[] = { "a.com", "b.com", "tracker.org" };
    char secret[600] = "", proxy[64];
    struct sockaddr_in a = { .sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK) };
    socklen_t al = sizeof a;
    int ls = socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0);
    assert_int_equal(bind(ls, (struct sockaddr *)&a, sizeof a), 0);
    assert_int_equal(listen(ls, 4), 0);
    assert_int_equal(getsockname(ls, (struct sockaddr *)&a, &al), 0);
    snprintf(proxy, sizeof proxy, "127.0.0.1:%d", ntohs(a.sin_port));
    for (size_t i = 0; i < 3; ++i) {
        pthread_t th;
        sf_response r;
        memset(&r, 0, sizeof r);
        memset(g_login, 0, sizeof g_login);
        assert_int_equal(pthread_create(&th, NULL, socks_main, (void *)(intptr_t)ls), 0);
        sf_config cfg = sf_config_default();
        cfg.proxy_type = SF_PROXY_SOCKS5H;
        cfg.proxy_address = proxy;
        cfg.top_url = TOP[i];
        assert_int_not_equal(sf_get("https://cdn.tracker.org/x", &cfg, &r), SF_OK);
        sf_response_free(&r);
        pthread_join(th, NULL);
        assert_string_equal(g_login[0], WANT[i]);
        assert_int_equal(strlen(g_login[1]), 32);
        if (i > 0) assert_string_equal(g_login[1], secret);
        memcpy(secret, g_login[1], sizeof secret);
    }
    close(ls);
}

/* SameSite: a page of another site cannot act with the user's session (spec/cookie.md 5). */
/* A stranger inside the page can read what it fetches: it never gets the session of the page's site. */
static void test_a_stranger_in_the_page_gets_no_session(void **state) {
    (void)state;
    static const char OWN[] = "https://127.0.0.1/page", EVIL[] = "https://localhost/ad";
    static const struct { const char *from, *top; int opaque; rqm_dest dest; int open, strict, kept, apart; } T[] = {
        { OWN,  OWN,   0, RQM_FETCH,  1, 1, 1, 0 },
        { EVIL, OWN,   0, RQM_FETCH,  0, 0, 0, 0 },
        { EVIL, OWN,   0, RQM_IMAGE,  0, 0, 0, 0 },
        { OWN,  OWN,   1, RQM_FETCH,  0, 0, 0, 0 },       /* a sandboxed frame of the site itself */
        { EVIL, OWN,   0, RQM_IFRAME, 1, 0, 1, 0 },       /* a document nobody there can read */
        { OWN,  OWN,   1, RQM_IFRAME, 1, 0, 1, 0 },
        { OWN,  OWN,   0, RQM_FETCH,  0, 0, 0, 1 },    /* the site framed by a stranger the site frames */
        { EVIL, OWN,   0, RQM_IFRAME, 0, 0, 0, 1 },
        { EVIL, EVIL, 0, RQM_FETCH, 1, 0, 1, 0 },       /* a third party in its own jar */
        { EVIL, EVIL, 1, RQM_FETCH, 1, 0, 1, 0 },
    };
    for (size_t i = 0; i < sizeof T / sizeof T[0]; ++i) {
        g_top = T[i].top;
        g_from = T[i].top;
        g_dest = RQM_IFRAME;
        S.extra = "Set-Cookie: sid=1; Path=/\r\nSet-Cookie: sidst=1; Path=/; SameSite=Strict\r\nSet-Cookie: put=; Path=/; Max-Age=0\r\n";
        assert_int_equal(ask("GET", "/login", NULL, NULL, NULL), SF_OK);
        g_from = T[i].from;
        g_opaque = T[i].opaque;
        g_apart = T[i].apart;
        g_dest = T[i].dest;
        S.extra = "Set-Cookie: put=1; Path=/\r\n";
        assert_int_equal(ask("GET", "/secret", NULL, NULL, NULL), SF_OK);
        assert_int_equal(has(0, "sid=1"), T[i].open);
        assert_int_equal(has(0, "sidst=1"), T[i].strict);
        if (T[i].opaque) assert_true(has(0, "Sec-Fetch-Site: cross-site") && !has(0, "Referer:"));
        S.extra = "";
        g_opaque = g_apart = 0;
        g_from = T[i].top;
        assert_int_equal(ask("GET", "/z", NULL, NULL, NULL), SF_OK);
        assert_int_equal(has(0, "put=1"), T[i].kept);
    }
    g_top = g_from = NULL;
    g_dest = RQM_FETCH;
}

static void test_same_site(void **state) {
    (void)state;
    static const char OWN[] = "https://127.0.0.1/page", EVIL[] = "https://localhost/";
    static const struct { const char *nav, *from, *top, *method; int strict, lax; } T[] = {
        { NULL, NULL, NULL, "GET",  1, 1 },       /* the user typed it */
        { OWN,  NULL, NULL, "POST", 1, 1 },
        { EVIL, NULL, NULL, "GET",  0, 1 },       /* a link */
        { EVIL, NULL, NULL, "POST", 0, 0 },       /* a form: CSRF */
        { NULL, OWN,  OWN,  "POST", 1, 1 },
        { NULL, EVIL, OWN,  "GET",  0, 0 },       /* a frame of a third party inside the site */
        { NULL, OWN,  EVIL, "GET",  0, 0 },       /* the site framed by another */
    };
    for (size_t i = 0; i < sizeof T / sizeof T[0]; ++i) {
        g_nav = g_from = NULL;
        g_top = T[i].top;
        g_dest = g_top != NULL ? RQM_IFRAME : RQM_DOCUMENT;
        S.extra = "Set-Cookie: st=1; Path=/; HttpOnly; SameSite=Strict\r\nSet-Cookie: lx=1; Path=/; samesite=lax\r\n"
                  "Set-Cookie: open=1; Path=/\r\nSet-Cookie: dir=1; Path=/x/; SameSite=Strict\r\n";
        if (g_top != NULL) g_from = OWN;
        assert_int_equal(ask("GET", "/login", NULL, NULL, NULL), SF_OK);
        S.extra = "Set-Cookie: late=1; Path=/\r\nSet-Cookie: open=2; Path=/\r\n";
        g_nav = T[i].nav;
        g_from = T[i].from;
        assert_int_equal(ask(T[i].method, "/x/y", "b", NULL, NULL), SF_OK);
        assert_int_equal(has(0, "st=1"), T[i].strict);
        assert_int_equal(has(0, "dir=1"), T[i].strict);
        assert_int_equal(has(0, "lx=1"), T[i].lax);
        assert_true(has(0, "open=1"));
        S.extra = "Set-Cookie: late=; Path=/; Max-Age=0\r\n";
        g_nav = NULL;                              /* what that answer set is kept, and the rest is still there */
        g_from = T[i].top != NULL ? OWN : NULL;
        assert_int_equal(ask("GET", "/z", NULL, NULL, NULL), SF_OK);
        assert_true(has(0, "late=1") && has(0, "open=2") && !has(0, "open=1"));
        assert_int_equal(has(0, "st=1"), T[i].top != EVIL);
    }
    char *c = sf_document_cookie("https://127.0.0.1/x/", NULL, "st2=1; path=/; SameSite=Strict");
    assert_non_null(strstr(c, "st2=1"));
    assert_null(strstr(c, "st=1"));                /* HttpOnly */
    free(c);
    g_top = g_from = NULL;
    g_nav = EVIL;
    assert_int_equal(ask("GET", "/", NULL, NULL, NULL), SF_OK);
    assert_false(has(0, "st2=1"));
    S.extra = "";
    g_nav = NULL;
    g_dest = RQM_FETCH;
}

/* A permanent redirect to /visitor-42 is a cookie by another name. */
static void test_redirect_memory_is_of_each_site(void **state) {
    (void)state;
    sf_rcache_clear();
    g_from = "https://localhost/";
    assert_int_equal(ask("GET", "/301/localhost/v42", NULL, NULL, NULL), SF_OK);
    assert_int_equal(S.n, 2);
    assert_int_equal(ask("GET", "/301/localhost/v42", NULL, NULL, NULL), SF_OK);
    assert_int_equal(S.n, 1);                                 /* remembered there */
    g_from = "https://127.0.0.2/";
    assert_int_equal(ask("GET", "/301/localhost/v42", NULL, NULL, NULL), SF_OK);
    assert_int_equal(S.n, 2);                                 /* asked again here */
    g_from = NULL;
    sf_rcache_clear();
}

static void test_pure_rules(void **state) {
    (void)state;
    char h[] = "A: 1\nAuthorization: x\nB: 2\nauthorization: y";
    rp_headers_drop(h, "authorization");
    assert_string_equal(h, "A: 1\nB: 2\n");
    rp_headers_drop(h, "a");
    assert_string_equal(h, "B: 2\n");
    assert_true(rp_method_ok("PROPFIND"));
    assert_false(rp_method_ok(NULL));
    assert_false(rp_method_ok("ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFG"));
    assert_false(rp_redirect_to_get(303, "HEAD"));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_extension_headers_apply_per_hop),
        cmocka_unit_test(test_every_redirect_is_judged),
        cmocka_unit_test(test_click_identifiers_do_not_travel),
        cmocka_unit_test(test_clear_site_data),
        cmocka_unit_test(test_a_third_party_is_a_stranger_on_each_site),
        cmocka_unit_test(test_same_site),
        cmocka_unit_test(test_a_stranger_in_the_page_gets_no_session),
        cmocka_unit_test(test_tor_circuit_of_each_site),
        cmocka_unit_test(test_redirect_memory_is_of_each_site),
        cmocka_unit_test(test_pure_rules),
        cmocka_unit_test(test_every_method_reaches_the_server),
        cmocka_unit_test(test_a_method_no_page_may_use_never_leaves),
        cmocka_unit_test(test_redirects_follow_the_method),
        cmocka_unit_test(test_credentials_stay_with_their_origin),
    };
    sf_global_init();
    return cmocka_run_group_tests(tests, setup, teardown);
}
