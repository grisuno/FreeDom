/*
 * secure_fetch — implementation.
 *
 * Pure validators (sf_validate_url, sf_check_tls_version, sf_check_group_is_pq,
 * sf_check_chain_policy) carry the security policy and are I/O-free.
 * sf_get only orchestrates libcurl + OpenSSL and then enforces the policy by
 * calling those validators on the negotiated connection state.
 *
 * Fails closed: if any guarantee cannot be verified, the request is rejected.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include "secure_fetch.h"
#include "xfer_loop.h"
#include "anti_fp.h"
#include "url.h"
#include "request_policy.h"
#include "header_ops.h"
#include "net_guard.h"
#include "wire_tls.h"

#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <pthread.h>
#include <time.h>
#include <inttypes.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include <curl/curl.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <openssl/objects.h>

/* --- small helpers (no libc locale dependence) --- */

static int ci_equal(const char *a, const char *b) {
    while (*a && *b) {
        int ca = (unsigned char)*a, cb = (unsigned char)*b;
        if (ca >= 'A' && ca <= 'Z') ca += 'a' - 'A';
        if (cb >= 'A' && cb <= 'Z') cb += 'a' - 'A';
        if (ca != cb) return 0;
        ++a; ++b;
    }
    return *a == '\0' && *b == '\0';
}

/* Case-insensitive: does haystack start with prefix? */
static int ci_starts_with(const char *haystack, const char *prefix) {
    while (*prefix) {
        int ch = (unsigned char)*haystack, cp = (unsigned char)*prefix;
        if (ch >= 'A' && ch <= 'Z') ch += 'a' - 'A';
        if (cp >= 'A' && cp <= 'Z') cp += 'a' - 'A';
        if (ch != cp) return 0;
        ++haystack; ++prefix;
    }
    return 1;
}

/* Case-insensitive index of needle in haystack, or -1. */
static long ci_index(const char *haystack, const char *needle) {
    for (long i = 0; haystack[i]; ++i) {
        if (ci_starts_with(haystack + i, needle)) return i;
    }
    return -1;
}

/* --- ephemeral cookie jar (in-memory, zero persistence, Zero Knowledge) --- */

static CURLSH *sf_share = NULL;
/* One mutex PER shared data kind: libcurl may take the resolver lock while a cookie
 * operation is in flight on another handle, and a single non-recursive mutex would deadlock. */
static pthread_mutex_t sf_share_locks[CURL_LOCK_DATA_LAST] = {
    [0 ... CURL_LOCK_DATA_LAST - 1] = PTHREAD_MUTEX_INITIALIZER
};

static void sf_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_access access, void *userptr) {
    (void)handle; (void)access; (void)userptr;
    if ((int)data >= 0 && data < CURL_LOCK_DATA_LAST) pthread_mutex_lock(&sf_share_locks[data]);
}

static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr) {
    (void)handle; (void)userptr;
    if ((int)data >= 0 && data < CURL_LOCK_DATA_LAST) pthread_mutex_unlock(&sf_share_locks[data]);
}

/* --- public: defaults --- */

void sf_global_init(void) {
    /* Refcounted by libcurl; the first call from the main thread does the real (not
     * thread-safe) global setup so later per-thread curl_easy_init calls are safe. */
    curl_global_init(CURL_GLOBAL_DEFAULT);

    /* In-memory cookie jar shared across ALL requests so Set-Cookie from a POST
     * login survives the redirect GET. Zero Knowledge: never persisted to disk.
     * Created once: a second call used to replace the share, leaking the first and
     * silently dropping the session's cookies and pooled connections with it. */
    if (sf_share != NULL) return;
    sf_share = curl_share_init();
    if (sf_share != NULL) {
        curl_share_setopt(sf_share, CURLSHOPT_SHARE, CURL_LOCK_DATA_COOKIE);
        /* One resolver cache for all handles: strace showed ~10 connect() calls per fetch
         * (DNS retries + happy-eyeballs) because every handle resolved from scratch. */
        curl_share_setopt(sf_share, CURLSHOPT_SHARE, CURL_LOCK_DATA_DNS);
        curl_share_setopt(sf_share, CURLSHOPT_LOCKFUNC, sf_share_lock);
        curl_share_setopt(sf_share, CURLSHOPT_UNLOCKFUNC, sf_share_unlock);
    }
}

int sf_cookie_line_matches(const char *line, const char *host, const char *path,
                           long now, char *out, size_t outsz) {
    if (out != NULL && outsz > 0) out[0] = '\0';
    if (line == NULL || host == NULL || out == NULL || outsz == 0) return 0;
    /* A leading '#' is a Netscape comment OR curl's "#HttpOnly_" marker; either way
     * the line is not part of the document.cookie view (HttpOnly is network-only). */
    if (line[0] == '#') return 0;
    const char *reqpath = (path != NULL && path[0] != '\0') ? path : "/";

    const char *f[7]; size_t fl[7]; int nf = 0;
    for (const char *q = line; nf < 7; ++nf) {
        const char *tab = strchr(q, '\t');
        f[nf] = q;
        fl[nf] = (tab != NULL) ? (size_t)(tab - q) : strlen(q);
        if (tab == NULL) { ++nf; break; }
        q = tab + 1;
    }
    if (nf < 7) return 0;

    /* domain (f0, optional leading dot) + include-subdomains flag (f1) */
    const char *dom = f[0]; size_t domlen = fl[0];
    if (domlen > 0 && dom[0] == '.') { ++dom; --domlen; }
    if (domlen == 0) return 0;
    int subdom = (fl[1] == 4 && strncmp(f[1], "TRUE", 4) == 0);
    size_t hostlen = strlen(host);
    int dmatch = (hostlen == domlen && strncmp(host, dom, domlen) == 0);
    if (!dmatch && subdom && hostlen > domlen
        && host[hostlen - domlen - 1] == '.'
        && strncmp(host + hostlen - domlen, dom, domlen) == 0) dmatch = 1;
    if (!dmatch) return 0;

    /* path prefix (f2) */
    if (fl[2] > 0 && strncmp(reqpath, f[2], fl[2]) != 0) return 0;

    /* expiry (f4): 0 => session cookie; otherwise expired when <= now */
    if (fl[4] > 0) {
        char eb[32];
        size_t el = (fl[4] < sizeof eb - 1) ? fl[4] : sizeof eb - 1;
        memcpy(eb, f[4], el); eb[el] = '\0';
        long exp = strtol(eb, NULL, 10);
        if (exp != 0 && exp <= now) return 0;
    }

    /* name=value (f5, f6) */
    size_t need = fl[5] + 1 + fl[6];
    if (fl[5] == 0 || need + 1 > outsz) return 0;
    memcpy(out, f[5], fl[5]);
    out[fl[5]] = '=';
    memcpy(out + fl[5] + 1, f[6], fl[6]);
    out[need] = '\0';
    return 1;
}

/* Extracts host + path from a validated https url into caller buffers (path defaults
 * to "/"). Returns 0 on success, -1 on failure. */
static int sf_url_host_path(const char *url, char *host, size_t hostsz,
                            char *path, size_t pathsz) {
    url_parts p;
    if (url_split(url, &p) != URL_OK || p.hostname_len == 0
        || p.hostname_len >= hostsz) return -1;
    memcpy(host, p.hostname, p.hostname_len); host[p.hostname_len] = '\0';
    if (p.pathname_len == 0 || pathsz < 2) {
        if (pathsz >= 2) { path[0] = '/'; path[1] = '\0'; }
    } else {
        size_t pl = (p.pathname_len < pathsz - 1) ? p.pathname_len : pathsz - 1;
        memcpy(path, p.pathname, pl); path[pl] = '\0';
    }
    return 0;
}

#define SF_COOKIE_MAX        4160u    /* name=value of one, as browsers cap it */
#define SF_COOKIE_HEADER_MAX 32768u

static size_t cookies_for(const char *url, int http_only, char *out, size_t outsz) {
    if (out != NULL && outsz > 0) out[0] = '\0';
    if (url == NULL || out == NULL || outsz == 0 || sf_share == NULL) return 0;
    char host[256], path[512];
    if (sf_url_host_path(url, host, sizeof host, path, sizeof path) != 0) return 0;

    CURL *h = curl_easy_init();
    if (h == NULL) return 0;
    curl_easy_setopt(h, CURLOPT_SHARE, sf_share);
    curl_easy_setopt(h, CURLOPT_COOKIEFILE, "");
    struct curl_slist *list = NULL;
    curl_easy_getinfo(h, CURLINFO_COOKIELIST, &list);

    long now = (long)time(NULL);
    size_t used = 0;
    for (struct curl_slist *c = list; c != NULL; c = c->next) {
        char nv[SF_COOKIE_MAX];
        const char *line = http_only && strncmp(c->data, "#HttpOnly_", 10) == 0 ? c->data + 10 : c->data;
        if (!sf_cookie_line_matches(line, host, path, now, nv, sizeof nv)) continue;
        size_t nvlen = strlen(nv);
        size_t need = (used == 0) ? nvlen : nvlen + 2; /* "; " separator */
        if (used + need + 1 > outsz) break;
        if (used != 0) { out[used++] = ';'; out[used++] = ' '; }
        memcpy(out + used, nv, nvlen); used += nvlen; out[used] = '\0';
    }
    curl_slist_free_all(list);
    curl_easy_cleanup(h);
    return used;
}

size_t sf_cookie_header_for(const char *url, char *out, size_t outsz) { return cookies_for(url, 0, out, outsz); }

size_t sf_cookie_sent_for(const char *url, char *out, size_t outsz) { return cookies_for(url, 1, out, outsz); }

void sf_cookie_put(const char *url, const char *namevalue) {
    if (url == NULL || namevalue == NULL || sf_share == NULL) return;
    const char *semi = strchr(namevalue, ';');
    size_t nvlen = (semi != NULL) ? (size_t)(semi - namevalue) : strlen(namevalue);
    const char *eq = (const char *)memchr(namevalue, '=', nvlen);
    if (eq == NULL || eq == namevalue) return; /* need a non-empty name */
    char host[256], path[512];
    if (sf_url_host_path(url, host, sizeof host, path, sizeof path) != 0) return;

    char line[900];
    int n = snprintf(line, sizeof line, "Set-Cookie: %.*s; domain=%s; path=/",
                     (int)nvlen, namevalue, host);
    if (n <= 0 || (size_t)n >= sizeof line) return;
    CURL *h = curl_easy_init();
    if (h == NULL) return;
    curl_easy_setopt(h, CURLOPT_SHARE, sf_share);
    curl_easy_setopt(h, CURLOPT_COOKIEFILE, "");
    curl_easy_setopt(h, CURLOPT_COOKIELIST, line);
    curl_easy_cleanup(h);
}

sf_config sf_config_default(void) {
    sf_config c;
    memset(&c, 0, sizeof c);
    c.policy = SF_POLICY_PQ_HYBRID_KE;
    c.timeout_ms = SF_DEFAULT_TIMEOUT_MS;
    c.max_body_bytes = SF_DEFAULT_MAX_BODY;
    c.kex_groups = SF_DEFAULT_KEX_GROUPS;
    c.user_agent = NULL; /* resolved to SF_DEFAULT_USER_AGENT at request time */
    c.proxy_type = SF_PROXY_NONE; /* direct by default; Tor/I2P is opt-in */
    c.proxy_address = NULL;
    c.allow_overlay_http = 0;     /* https-only unless an overlay realm opts in */
    c.username = NULL;
    c.password = NULL;
    c.insecure = 0;
    c.impersonate = 0; /* default hardened PQ-hybrid ClientHello; opt-in per trusted host */
    c.referrer_url = NULL;
    c.redirect_from = NULL;
    c.dest = RQM_DOCUMENT;
    c.nav_from = NULL;
    c.nav_scripted = 0;
    c.share_referrer = 0;
    c.progress_ctx = NULL;
    c.progress_cb = NULL;
    c.cancel_ctx = NULL;
    c.cancel_cb = NULL;
    c.range_start = -1; /* -1 means no byte-range */
    c.range_end = -1;
    return c;
}

/* 1 when s holds no control byte (the only thing that can split a header line). */
static int header_value_clean(const char *s) {
    for (; *s != '\0'; ++s)
        if ((unsigned char)*s < 0x20 || *s == 0x7f) return 0;
    return 1;
}

const char *sf_user_agent_or_default(const char *ua) {
    return (ua != NULL && ua[0] != '\0' && header_value_clean(ua)) ? ua : SF_DEFAULT_USER_AGENT;
}

const char *sf_accept_language_or_default(const char *lang) {
    return (lang != NULL && lang[0] != '\0' && header_value_clean(lang)) ? lang : FP_ACCEPT_LANGUAGE_HEADER;
}

const char *sf_impersonate_kex_groups(void)    { return SF_IMPERSONATE_KEX_GROUPS; }
const char *sf_impersonate_tls13_ciphers(void) { return SF_IMPERSONATE_TLS13_CIPHERS; }

/* --- public: pure validators --- */

sf_status sf_validate_url(const char *url) {
    /* The canonical https-URL rule lives in the pure url module (DRY). */
    return (url_validate_https(url) == URL_OK) ? SF_OK : SF_ERR_INVALID_URL;
}

/* Nonzero iff url is "http://host..." (case-insensitive) with a non-empty host.
 * Plain http is only ever permitted for overlay (.onion/.i2p) realms, gated by
 * sf_config.allow_overlay_http; the overlay layer provides encryption + authenticity. */
static int sf_url_is_http(const char *url) {
    static const char pre[] = "http://";
    if (url == NULL) return 0;
    for (size_t i = 0; i < sizeof pre - 1; ++i) {
        char a = url[i];
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (a != pre[i]) return 0;
    }
    const char *h = url + (sizeof pre - 1);
    return (h[0] != '\0' && h[0] != '/' && h[0] != ':' && h[0] != '?' && h[0] != '#');
}

sf_status sf_check_tls_version(const char *negotiated_version) {
    if (negotiated_version == NULL) return SF_ERR_TLS_VERSION;
    return ci_equal(negotiated_version, "TLSv1.3") ? SF_OK : SF_ERR_TLS_VERSION;
}

sf_status sf_check_group_is_pq(const char *negotiated_group) {
    if (negotiated_group == NULL) return SF_ERR_KEM_NOT_PQ;
    /* Hybrid groups carry a classical KEM prefix followed by "MLKEM".
     * Pure-PQ groups ("MLKEM768") have the token at index 0; pure-classical
     * groups have no token at all. Both are rejected. */
    long at = ci_index(negotiated_group, "MLKEM");
    return (at > 0) ? SF_OK : SF_ERR_KEM_NOT_PQ;
}

sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy) {
    if (chain == NULL) return SF_ERR_NULL_ARG;
    if (policy != SF_POLICY_PERMISSIVE) {
        if (chain->uses_sha1) return SF_ERR_WEAK_ALGO;
        if (chain->rsa_bits != 0 && chain->rsa_bits < 3072) return SF_ERR_WEAK_ALGO;
    }
    if (policy == SF_POLICY_STRICT_PQ && !chain->has_pq_sig) return SF_ERR_CERT_NOT_PQ;
    return SF_OK;
}

sf_status sf_enforce_policy(const char *tls_version, const char *group,
                            const sf_chain_info *chain, sf_policy policy) {
    if (policy == SF_POLICY_ALLOWLISTED_INSECURE) {
        /* Explicit per-host user override (the allowlist). Tolerate TLS 1.2 (1.3 is
         * still preferred by the handshake), a classical key exchange, and weak-but-
         * valid leaf primitives. The chain is still authenticated by the transport's
         * VERIFYPEER and re-checked here permissively: crypto strength is relaxed,
         * authenticity is not. Anything below TLS 1.2 stays refused. */
        if (tls_version == NULL ||
            (!ci_equal(tls_version, "TLSv1.3") && !ci_equal(tls_version, "TLSv1.2")))
            return SF_ERR_TLS_VERSION;
        if (chain == NULL) return SF_ERR_INTERNAL; /* fail closed: chain not inspectable */
        return sf_check_chain_policy(chain, SF_POLICY_PERMISSIVE);
    }

    sf_status s = sf_check_tls_version(tls_version);
    if (s != SF_OK) return s;
    /* The navigability fallback accepts a classical KE; every other policy requires
     * a PQ-hybrid group. The certificate chain is always validated below. */
    /* Allow classical KE when --insecure is used */
    if (policy != SF_POLICY_ALLOW_CLASSICAL_KE && 
        policy != SF_POLICY_ALLOWLISTED_INSECURE) {
        s = sf_check_group_is_pq(group);
        if (s != SF_OK) return s;
    }
    if (chain == NULL) return SF_ERR_INTERNAL; /* fail closed: chain not inspectable */
    return sf_check_chain_policy(chain, policy);
}

/* --- bounded string helper (overflow => -1, never truncate) --- */

static int copy_checked(char *dst, size_t dstsz, const char *src) {
    size_t n = strlen(src);
    if (n + 1 > dstsz) return -1;
    memcpy(dst, src, n + 1);
    return 0;
}

/* --- public: pure redirect logic --- */

int sf_is_redirect_code(long http_code) {
    switch (http_code) {
        case 301: case 302: case 303: case 307: case 308: return 1;
        default: return 0;
    }
}

int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap) {
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (requested == NULL || final_url == NULL || final_url[0] == '\0') return -1;
    size_t rl = strcspn(requested, "#"), fl = strcspn(final_url, "#");
    const char *frag = (final_url[fl] != '\0') ? final_url + fl : requested + rl;
    size_t gl = strlen(frag);
    if (fl >= cap || gl >= cap - fl) return -1;
    memcpy(out, final_url, fl);
    memcpy(out + fl, frag, gl + 1);
    return !(rl == fl && memcmp(requested, final_url, fl) == 0);
}

int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz) {
    if (header_line == NULL || name == NULL || out == NULL || outsz == 0) return 0;
    size_t nl = strlen(name);
    if (nl == 0) return 0;
    for (size_t i = 0; i < nl; ++i) {
        char a = header_line[i], b = name[i];
        if (a == '\0') return 0;
        if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
        if (b >= 'A' && b <= 'Z') b = (char)(b + 32);
        if (a != b) return 0;
    }
    if (header_line[nl] != ':') return 0;
    const char *p = header_line + nl + 1;
    while (*p == ' ' || *p == '\t') ++p;
    size_t vl = strlen(p);
    while (vl > 0 && (p[vl - 1] == '\r' || p[vl - 1] == '\n' || p[vl - 1] == ' ' || p[vl - 1] == '\t')) --vl;
    if (vl == 0 || vl >= outsz) return 0;
    memcpy(out, p, vl);
    out[vl] = '\0';
    return 1;
}

sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz) {
    if (header_line == NULL || out == NULL || outsz == 0) return SF_ERR_INVALID_URL;
    if (!ci_starts_with(header_line, "location:")) return SF_ERR_INVALID_URL;

    const char *p = header_line + 9; /* strlen("location:") */
    while (*p == ' ' || *p == '\t') ++p;

    size_t end = 0;
    while (p[end] != '\0' && p[end] != '\r' && p[end] != '\n') ++end;
    while (end > 0 && (p[end - 1] == ' ' || p[end - 1] == '\t')) --end;

    if (end == 0) return SF_ERR_INVALID_URL;       /* empty value */
    if (end + 1 > outsz) return SF_ERR_INVALID_URL; /* would not fit */
    memcpy(out, p, end);
    out[end] = '\0';
    return SF_OK;
}

sf_status sf_resolve_redirect(const char *base_url, const char *location,
                              char *out, size_t outsz) {
    if (base_url == NULL || location == NULL || out == NULL || outsz == 0)
        return SF_ERR_NULL_ARG;
    /* Reference resolution + the https-only / no-downgrade policy live in the
     * pure url module (DRY); a redirect is just a reference resolved against the
     * current URL, fail-closed to an absolute https URL. */
    return (url_resolve_https(base_url, location, out, outsz) == URL_OK)
               ? SF_OK : SF_ERR_INVALID_URL;
}

/* Case-insensitive prefix test. */
static int sf_ci_prefix(const char *s, const char *p) {
    for (; *p; ++s, ++p) {
        char a = *s, b = *p;
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
        if (a != b) return 0;
    }
    return 1;
}

/* Resolves a redirect for an overlay (plain-http) request, reusing the tested https
 * reference resolver by swapping http<->https around it. A redirect that explicitly
 * names https is refused (an eepsite must not bounce navigation onto the clearnet
 * from behind the overlay proxy: fail closed). The base must be an http URL. */
static sf_status sf_resolve_redirect_overlay(const char *base, const char *location,
                                             char *out, size_t outsz) {
    if (base == NULL || location == NULL || out == NULL || outsz == 0)
        return SF_ERR_NULL_ARG;
    if (sf_ci_prefix(location, "https://")) return SF_ERR_INVALID_URL;
    if (!sf_ci_prefix(base, "http://")) return SF_ERR_INVALID_URL;

    char hbase[SF_MAX_URL], hloc[SF_MAX_URL], tmp[SF_MAX_URL];
    if (snprintf(hbase, sizeof hbase, "https://%s", base + 7) >= (int)sizeof hbase)
        return SF_ERR_INVALID_URL;
    /* Absolute http reference -> https for resolution; relative refs pass through. */
    if (sf_ci_prefix(location, "http://")) {
        if (snprintf(hloc, sizeof hloc, "https://%s", location + 7) >= (int)sizeof hloc)
            return SF_ERR_INVALID_URL;
    } else {
        if (snprintf(hloc, sizeof hloc, "%s", location) >= (int)sizeof hloc)
            return SF_ERR_INVALID_URL;
    }
    if (url_resolve_https(hbase, hloc, tmp, sizeof tmp) != URL_OK) return SF_ERR_INVALID_URL;
    if (!sf_ci_prefix(tmp, "https://")) return SF_ERR_INVALID_URL;
    if (snprintf(out, outsz, "http://%s", tmp + 8) >= (int)outsz) return SF_ERR_INVALID_URL;
    return SF_OK;
}

/* --- public: cleanup --- */

void sf_response_free(sf_response *resp) {
    if (resp == NULL) return;
    free(resp->tls_version);
    free(resp->negotiated_group);
    free(resp->body);
    free(resp->location);
    free(resp->final_url);
    free(resp->content_type);
    free(resp->content_disposition);
    free(resp->headers);
    resp->headers = NULL;
    resp->tls_version = NULL;
    resp->negotiated_group = NULL;
    resp->body = NULL;
    resp->body_len = 0;
    resp->location = NULL;
    resp->final_url = NULL;
    resp->content_type = NULL;
    resp->content_disposition = NULL;
    memset(resp->etag, 0, sizeof resp->etag);
    memset(resp->last_modified, 0, sizeof resp->last_modified);
    memset(resp->cache_control, 0, sizeof resp->cache_control);
    memset(resp->expires, 0, sizeof resp->expires);
    memset(resp->date, 0, sizeof resp->date);
    resp->http_code = 0;
    resp->status = SF_OK;
}

/* --- orchestrator internals --- */

typedef struct body_sink {
    uint8_t *data;
    size_t   len;
    size_t   cap;
    size_t   limit;
    int      overflow;
} body_sink;

/* Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a
 * transfer is in progress (via CURLINFO_TLS_SSL_PTR); after curl_easy_perform
 * returns, internals is NULL. So we capture from inside the header/write
 * callbacks and copy everything into owned storage, since SSL_get0_group_name /
 * the chain pointers are only valid while the SSL object lives. */
typedef struct tls_capture {
    CURL         *curl;
    int           have;            /* nonzero once the snapshot was taken */
    char          version[32];
    char          group[64];
    int           chain_ok;        /* chain could be inspected */
    sf_chain_info chain;
    char          sigbuf[128];
} tls_capture;

#define SF_GUARD_HOST_MAX 256

typedef struct fetch_ctx {
    body_sink   sink;
    tls_capture cap;
    char        location[SF_MAX_URL]; /* last Location header value seen, if any */
    int         have_location;
    char        disposition[SF_MAX_URL]; /* last Content-Disposition value, if any */
    int         have_disposition;
    char        etag[SF_META_MAX], last_modified[SF_META_MAX], cache_control[SF_META_MAX];
    char        expires[SF_META_MAX], date[SF_META_MAX];
    void       *progress_ctx; /* userdata passed to the progress callback */
    void      (*progress_cb)(const uint8_t *body, size_t body_len, void *ctx);
    void       *cancel_ctx;   /* userdata for cancel_cb */
    int       (*cancel_cb)(void *ctx);
    char        hdr_all[SF_RESPONSE_HEADERS_MAX]; /* final hop's header lines, status line excluded */
    size_t      hdr_len;
    /* Private-network guard (spec/net_guard.md): who asked, and whether a connection
     * was refused for it (turns the transport's generic failure into SF_ERR_PRIVATE_NET). */
    ng_request  guard;
    char        guard_host[SF_GUARD_HOST_MAX];
    int         guard_denied;
    /* The TLS policy, judged before the request leaves when the connection is already up
     * (PREREQ), so a refused POST was never sent and the ladder may retry it. */
    int         pre_enforce;
    sf_policy   pre_policy;
    sf_status   policy_denied;   /* SF_OK, or why PREREQ refused the connection */
    int         request_sent;    /* PREREQ let the request go */
    /* The ClientHello says what the User-Agent says (spec/wire_identity.md). dc_seen: the
     * server served a delegated credential OpenSSL cannot verify; the one retry sets no_dc. */
    wtl_opts    wire;
    int         dc_seen;
    int         ws_capture;      /* WebSocket: snapshot TLS at handshake completion */
} fetch_ctx;

static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len);

static void copy_bounded(char *dst, size_t dstsz, const char *src) {
    if (dstsz == 0) return;
    dst[0] = '\0';
    if (src == NULL) return;
    size_t i = 0;
    for (; src[i] != '\0' && i + 1 < dstsz; ++i) dst[i] = src[i];
    dst[i] = '\0';
}


/* Helper: Extracts the name of the TLS group actually negotiated from OpenSSL */
static const char *get_negotiated_group_name(SSL *ssl) {
#if defined(OPENSSL_VERSION_NUMBER) && OPENSSL_VERSION_NUMBER >= 0x30200000L
    /* OpenSSL 3.2+: canonical name of the negotiated group. This is the ONLY
     * API that can name the provider-based PQ hybrids: X25519MLKEM768 has no
     * NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the
     * NID path below reports every PQ-hybrid handshake as unnamed and the
     * policy check rejects it -- exactly the sites doing TLS right. */
    const char *name = SSL_get0_group_name(ssl);
    if (name != NULL && name[0] != '\0') return name;
#endif
    int nid = 0;

#if OPENSSL_VERSION_NUMBER >= 0x30000000L
    /* OpenSSL 3.0+ has a dedicated API for obtaining the negotiated group*/
    nid = SSL_get_negotiated_group(ssl);
#else
    /* OpenSSL 1.1.1: SSL_get_shared_group(ssl, 0) returns the NID of the
     * first shared group, which corresponds to the negotiated key exchange
     * group (for both TLS 1.2 ECDHE and TLS 1.3). */
    nid = SSL_get_shared_group(ssl, 0);
#endif

    if (nid == 0) {
        return NULL; /* There is no negotiated group (e.g., TLS 1.2 without PFS or failure) */
    }

    /* OBJ_nid2sn returns the short name (e.g., "X25519", "prime256v1", "x25519") */
    return OBJ_nid2sn(nid);
}

static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl);

/* Idempotent: takes the TLS snapshot the first time the SSL* is reachable. */
static void tls_capture_try(tls_capture *cap) {
    if (cap->have) return;
    
    struct curl_tlssessioninfo *ti = NULL;
    if (curl_easy_getinfo(cap->curl, CURLINFO_TLS_SSL_PTR, &ti) != CURLE_OK) return;
    if (ti == NULL || ti->backend != CURLSSLBACKEND_OPENSSL || ti->internals == NULL) return;
    tls_capture_from_ssl(cap, (SSL *)ti->internals);
}

/* The snapshot proper, from a live SSL*. Idempotent. */
static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl) {
    if (cap->have || ssl == NULL) return;
    
    /* 1. Capture TLS version */
    copy_bounded(cap->version, sizeof cap->version, SSL_get_version(ssl));
    
    /* 2. Read the REAL group negotiated from OpenSSL.
     * We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks.
     * PQ for groups that are not X25519 and causes false rejections.
     * If it is NULL (no group / not TLS 1.3 / no PFS), we copy "" which
     * will be correctly rejected by the policy (fail-closed). */
    const char *real_group = get_negotiated_group_name(ssl);
    if (real_group == NULL) {
        real_group = ""; /* Fail-closed: la cadena vacía será rechazada por la política */
    }
    copy_bounded(cap->group, sizeof cap->group, real_group);
    
    /* 3. Inspect the chain of certificates and signatures */
    memset(&cap->chain, 0, sizeof cap->chain);
    cap->chain_ok = (inspect_chain(ssl, &cap->chain, cap->sigbuf, sizeof cap->sigbuf) == 0);
    
    cap->have = 1;
}

/* Fires for every HTTP response (status line + headers) even when there is no
 * body, so it is the reliable point to snapshot the negotiated TLS state. */
static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata) {
    fetch_ctx *ctx = (fetch_ctx *)userdata;
    tls_capture_try(&ctx->cap);

    size_t n = size * nitems;
    if (size != 0 && n / size != nitems) return 0; /* multiplication overflow */

    /* curl delivers one header line here, not NUL-terminated. Make a bounded
     * NUL-terminated copy so the pure parser can inspect it. */
    char line[SF_MAX_URL + 64];
    size_t m = n < sizeof line - 1 ? n : sizeof line - 1;
    memcpy(line, buffer, m);
    line[m] = '\0';

    /* Every response header line, for page script (XHR/fetch). A new status line starts a new
     * hop, so what remains is the FINAL response's. Set-Cookie never reaches script. */
    if (ci_starts_with(line, "http/")) {
        ctx->hdr_len = 0;
    } else if (!ci_starts_with(line, "set-cookie") && memchr(line, ':', m) != NULL) {
        size_t ll = m;
        while (ll > 0 && (line[ll - 1] == '\r' || line[ll - 1] == '\n')) --ll;
        if (ll > 0 && ctx->hdr_len + ll + 1 <= sizeof ctx->hdr_all) {
            memcpy(ctx->hdr_all + ctx->hdr_len, line, ll);
            ctx->hdr_len += ll;
            ctx->hdr_all[ctx->hdr_len++] = '\n';
        }
    }

    char val[SF_MAX_URL];
    if (sf_parse_location_header(line, val, sizeof val) == SF_OK) {
        memcpy(ctx->location, val, strlen(val) + 1);
        ctx->have_location = 1;
    }
    /* Cache validators (a redirect hop's headers are overwritten by the next hop's, so what
     * is left is the final response's). */
    (void)(sf_header_value(line, "etag", ctx->etag, sizeof ctx->etag)
        || sf_header_value(line, "last-modified", ctx->last_modified, sizeof ctx->last_modified)
        || sf_header_value(line, "cache-control", ctx->cache_control, sizeof ctx->cache_control)
        || sf_header_value(line, "expires", ctx->expires, sizeof ctx->expires)
        || sf_header_value(line, "date", ctx->date, sizeof ctx->date));
    /* Capture Content-Disposition: its filename drives the download name (hostile;
     * sanitized fail-closed downstream). The header name is matched case-insensitively;
     * the value is the trimmed remainder after the colon. */
    if (ci_starts_with(line, "content-disposition:")) {
        const char *p = line + 20; /* strlen("content-disposition:") */
        while (*p == ' ' || *p == '\t') ++p;
        size_t vlen = strlen(p);
        while (vlen > 0 && (p[vlen - 1] == '\r' || p[vlen - 1] == '\n' ||
                            p[vlen - 1] == ' '  || p[vlen - 1] == '\t')) --vlen;
        if (vlen >= sizeof ctx->disposition) vlen = sizeof ctx->disposition - 1;
        memcpy(ctx->disposition, p, vlen);
        ctx->disposition[vlen] = '\0';
        ctx->have_disposition = 1;
    }
    return size * nitems;
}

static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata) {
    fetch_ctx *ctx = (fetch_ctx *)userdata;
    body_sink *sink = &ctx->sink;
    tls_capture_try(&ctx->cap);
    size_t incoming = size * nmemb;
    if (size != 0 && incoming / size != nmemb) { /* multiplication overflow */
        sink->overflow = 1;
        return 0;
    }
    if (sink->len + incoming > sink->limit) {
        sink->overflow = 1;
        return 0; /* abort transfer */
    }
    if (sink->len + incoming + 1 > sink->cap) {
        size_t want = sink->len + incoming + 1;
        size_t newcap = sink->cap ? sink->cap : 4096;
        while (newcap < want) newcap *= 2;
        uint8_t *grown = (uint8_t *)realloc(sink->data, newcap);
        if (grown == NULL) {
            sink->overflow = 2; /* OOM marker */
            return 0;
        }
        sink->data = grown;
        sink->cap = newcap;
    }
    memcpy(sink->data + sink->len, ptr, incoming);
    sink->len += incoming;
    sink->data[sink->len] = '\0';
    return incoming;
}

/* Returns nonzero if the short or long name denotes an ML-DSA / SLH-DSA signature. */
static int name_is_pq_sig(int pknid) {
    const char *sn = OBJ_nid2sn(pknid);
    const char *ln = OBJ_nid2ln(pknid);
    if (sn && (ci_starts_with(sn, "ML-DSA") || ci_starts_with(sn, "SLH-DSA"))) return 1;
    if (ln && (ci_index(ln, "ML-DSA") >= 0 || ci_index(ln, "SLH-DSA") >= 0)) return 1;
    return 0;
}

/* Walks the verified chain into *info. sigbuf receives the leaf signature alg name.
 * Returns 0 on success, nonzero if the chain could not be inspected. */
static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len) {
    STACK_OF(X509) *chain = SSL_get0_verified_chain(ssl);
    if (chain == NULL) chain = SSL_get_peer_cert_chain(ssl);
    if (chain == NULL) return 1;

    int n = sk_X509_num(chain);
    if (n <= 0) return 1;

    info->leaf_sig_alg = sigbuf;
    info->rsa_bits = 0;
    info->uses_sha1 = 0;
    info->has_pq_sig = 0;
    sigbuf[0] = '\0';

    for (int i = 0; i < n; ++i) {
        X509 *cert = sk_X509_value(chain, i);
        if (cert == NULL) continue;

        /* SHA-1 and PQ-signature detection scan the whole chain: a SHA-1
         * signature anywhere is a real forgery risk, so it is fatal regardless
         * of position. */
        int mdnid = 0, pknid = 0, secbits = 0;
        uint32_t flags = 0;
        if (X509_get_signature_info(cert, &mdnid, &pknid, &secbits, &flags)) {
            if (mdnid == NID_sha1) info->uses_sha1 = 1;
            if (name_is_pq_sig(pknid)) info->has_pq_sig = 1;
        }

        if (i == 0) {
            /* The weak-RSA gate targets the end-entity (leaf) key only: that is
             * what the site operator controls and what authenticates the
             * session. Public CA intermediates are universally RSA 2048 in 2026
             * and out of the site's control, so they are not held to RSA>=3072. */
            EVP_PKEY *pk = X509_get0_pubkey(cert);
            if (pk != NULL && EVP_PKEY_get_base_id(pk) == EVP_PKEY_RSA) {
                int bits = EVP_PKEY_get_bits(pk);
                if (bits > 0) info->rsa_bits = bits;
            }

            const X509_ALGOR *alg = NULL;
            X509_get0_signature(NULL, &alg, cert);
            if (alg != NULL) {
                const ASN1_OBJECT *aobj = NULL;
                X509_ALGOR_get0(&aobj, NULL, NULL, alg);
                if (aobj != NULL) {
                    OBJ_obj2txt(sigbuf, (int)sigbuf_len, aobj, 0);
                }
            }
        }
    }
    return 0;
}

/* --- private-network guard (spec/net_guard.md) --- */

/* Fills ctx->guard for a request to `url` under *local. The initiator is the redirect
 * hop that led here, else the page that asked; neither means the user navigated. An
 * initiator whose host cannot be read stays "" and so can never be local or same-site:
 * a private peer is then refused (fail closed). */
static void sf_guard_init(fetch_ctx *ctx, const char *url, const sf_config *local) {
    const char *initiator = (local->redirect_from != NULL) ? local->redirect_from
                                                           : local->referrer_url;
    ctx->guard.via_proxy = (local->proxy_type != SF_PROXY_NONE
                            && local->proxy_address != NULL);
    ctx->guard.initiator_host = NULL;
    ctx->guard.same_site = 0;
    ctx->guard_host[0] = '\0';
    ctx->guard_denied = 0;
    if (initiator == NULL) return;
    ctx->guard.initiator_host = ctx->guard_host;
    char target[SF_GUARD_HOST_MAX], scratch[2];
    if (sf_url_host_path(initiator, ctx->guard_host, sizeof ctx->guard_host,
                         scratch, sizeof scratch) != 0) { ctx->guard_host[0] = '\0'; return; }
    if (sf_url_host_path(url, target, sizeof target, scratch, sizeof scratch) != 0) return;
    if (strcasecmp(target, ctx->guard_host) == 0) { ctx->guard.same_site = 1; return; }
    /* A registrable domain is a property of names; two literals are one site only
     * when they are the same literal. */
    if (ng_host_is_ip(target) || ng_host_is_ip(ctx->guard_host)) return;
    ctx->guard.same_site = rp_same_site(initiator, url);
}

/* CURLOPT_OPENSOCKETFUNCTION: judged on the RESOLVED address before a socket exists,
 * so a refused request sends nothing -- and a name that resolves to a private address
 * (rebinding, hosts file, legacy numeric forms) is caught like a literal. The socket is
 * created the way libcurl would, close-on-exec so it never leaks into a tab worker. */
static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,
                                         struct curl_sockaddr *address) {
    fetch_ctx *ctx = (fetch_ctx *)clientp;
    (void)purpose;
    int peer_private = 1;
    if (address->family == AF_INET && address->addrlen >= sizeof(struct sockaddr_in)) {
        struct sockaddr_in sa;
        memcpy(&sa, &address->addr, sizeof sa);
        peer_private = ng_addr_is_private(NG_FAMILY_V4, (const unsigned char *)&sa.sin_addr,
                                          sizeof sa.sin_addr);
    } else if (address->family == AF_INET6
               && address->addrlen >= sizeof(struct sockaddr_in6)) {
        struct sockaddr_in6 sa6;
        memcpy(&sa6, &address->addr, sizeof sa6);
        peer_private = ng_addr_is_private(NG_FAMILY_V6, sa6.sin6_addr.s6_addr,
                                          sizeof sa6.sin6_addr.s6_addr);
    }
    if (ng_decide(&ctx->guard, peer_private) == NG_DENY) {
        ctx->guard_denied = 1;
        return CURL_SOCKET_BAD;
    }
    return socket(address->family, address->socktype | SOCK_CLOEXEC, address->protocol);
}

/* CURLOPT_PREREQFUNCTION: the same decision on the peer of the connection actually
 * used, which covers one REUSED from the shared pool -- opened, legitimately, by the
 * user's own navigation to a private host. */
static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,
                           int conn_primary_port, int conn_local_port) {
    fetch_ctx *ctx = (fetch_ctx *)clientp;
    (void)conn_local_ip; (void)conn_primary_port; (void)conn_local_port;
    if (ng_decide(&ctx->guard, ng_text_is_private(conn_primary_ip)) == NG_DENY) {
        ctx->guard_denied = 1;
        return CURL_PREREQFUNC_ABORT;
    }
    if (ctx->pre_enforce) {
        tls_capture_try(&ctx->cap);
        if (ctx->cap.have) {
            sf_chain_info *chain = ctx->cap.chain_ok ? &ctx->cap.chain : NULL;
            sf_status st = sf_enforce_policy(ctx->cap.version, ctx->cap.group, chain, ctx->pre_policy);
            if (st != SF_OK) { ctx->policy_denied = st; return CURL_PREREQFUNC_ABORT; }
        }
    }
    ctx->request_sent = 1;
    return CURL_PREREQFUNC_OK;
}

/* A timeout is UNREACHABLE only when TCP never came up: a handshake that stalls after the
 * connect (a middlebox choking on the ML-KEM ClientHello) is what the ladder retries. */
static sf_status map_curl_error(CURLcode rc, const body_sink *sink, CURL *curl) {
    if (sink->overflow == 1) return SF_ERR_TOO_LARGE;
    if (sink->overflow == 2) return SF_ERR_OOM;
    switch (rc) {
        case CURLE_COULDNT_CONNECT:
        case CURLE_COULDNT_RESOLVE_HOST:
        case CURLE_COULDNT_RESOLVE_PROXY:
            return SF_ERR_UNREACHABLE;
        case CURLE_OPERATION_TIMEDOUT: {
            curl_off_t connected_us = 0;
            if (curl_easy_getinfo(curl, CURLINFO_CONNECT_TIME_T, &connected_us) == CURLE_OK
                && connected_us == 0)
                return SF_ERR_UNREACHABLE;
            return SF_ERR_NETWORK;
        }
        case CURLE_RECV_ERROR:
        case CURLE_SEND_ERROR:
            return SF_ERR_NETWORK;
        case CURLE_PEER_FAILED_VERIFICATION:
        case CURLE_SSL_CERTPROBLEM:
        case CURLE_SSL_CONNECT_ERROR:
            return SF_ERR_CERT_INVALID;
        case CURLE_ABORTED_BY_CALLBACK:
            return SF_ERR_CANCELLED;
        case CURLE_UNSUPPORTED_PROTOCOL:
        case CURLE_URL_MALFORMAT:
            return SF_ERR_INVALID_URL;
        default:
            return SF_ERR_INTERNAL;
    }
}

/* Fires from libcurl's transfer timer (~1/sec) while data is downloading. Calls
 * the user's progress callback with the accumulated body so far. Runs in the same
 * thread as write_cb (the curl transfer thread). */
static int xferinfo_cb(void *userdata, curl_off_t dltotal, curl_off_t dlnow,
                       curl_off_t ultotal, curl_off_t ulnow) {
    (void)dltotal; (void)ultotal; (void)ulnow;
    fetch_ctx *ctx = (fetch_ctx *)userdata;
    if (ctx->cancel_cb != NULL && ctx->cancel_cb(ctx->cancel_ctx) != 0) return 1;
    if (ctx->progress_cb != NULL && ctx->sink.len > 0 && dlnow > 0) {
        ctx->progress_cb(ctx->sink.data, ctx->sink.len, ctx->progress_ctx);
    }
    return 0;
}

/* --- public: orchestrator --- */

/* Appends one header line without losing the list on OOM (the plain
 * "h = curl_slist_append(h, ...)" idiom dropped the whole list when it failed).
 * Returns 0, or -1 on OOM (the list is left intact for the caller to free). */
static int add_header(struct curl_slist **h, const char *line) {
    struct curl_slist *n = curl_slist_append(*h, line);
    if (n == NULL) return -1;
    *h = n;
    return 0;
}

/* Firefox's list when this libcurl can decode all of it, else whatever it can ("" = its own). */
static const char *sf_accept_encoding(void) {
    const curl_version_info_data *v = curl_version_info(CURLVERSION_NOW);
    const int need = CURL_VERSION_LIBZ | CURL_VERSION_BROTLI | CURL_VERSION_ZSTD;
    return (v != NULL && (v->features & need) == need) ? "gzip, deflate, br, zstd" : "";
}

static int add_header_kv(struct curl_slist **h, const char *name, const char *value) {
    char line[RQM_REFERER_MAX + 64];
    int n = snprintf(line, sizeof line, "%s: %s", name, value);
    if (n < 0 || (size_t)n >= sizeof line) return -1;
    return add_header(h, line);
}

/* What the request is for and who asks (spec/req_meta.md): Referer, Origin, Sec-Fetch-*, Priority.
 * A redirect hop counts: the site is the farthest of the hop and the target. */
static int sf_add_request_meta(struct curl_slist **hdrs, const char *url, const sf_config *local,
                               const char *method) {
    char val[RQM_REFERER_MAX];
    const char *from = (local->referrer_url != NULL) ? local->referrer_url : local->nav_from;
    rqm_site site = rqm_site_of(from, url);
    if (site != RQM_SITE_NONE && local->redirect_from != NULL) {
        rqm_site hop = rqm_site_of(from, local->redirect_from);
        if (hop > site) site = hop;
    }
    if (rqm_referer_policy(from, url, local->share_referrer, (rqm_rpolicy)local->referrer_policy, val, sizeof val)
        && add_header_kv(hdrs, "Referer", val) != 0) return -1;
    if (rqm_origin(from, url, local->dest, method, local->share_referrer, val, sizeof val)
        && add_header_kv(hdrs, "Origin", val) != 0) return -1;
    if (rqm_is_navigation(local->dest)
        && add_header(hdrs, "Upgrade-Insecure-Requests: 1") != 0) return -1;
    if (add_header_kv(hdrs, "Sec-Fetch-Dest", rqm_dest_token(local->dest)) != 0
     || add_header_kv(hdrs, "Sec-Fetch-Mode", rqm_mode(local->dest)) != 0
     || add_header_kv(hdrs, "Sec-Fetch-Site", rqm_site_token(site)) != 0) return -1;
    if (local->dest == RQM_DOCUMENT && !local->nav_scripted
        && add_header(hdrs, "Sec-Fetch-User: ?1") != 0) return -1;
    const char *pr = rqm_priority(local->dest);
    return (pr != NULL) ? add_header_kv(hdrs, "Priority", pr) : 0;
}

/* FREEDOM_TRACE_HEADERS: the request headers libcurl sent, one block per request. */
static int sf_trace_headers(CURL *h, curl_infotype type, char *data, size_t size, void *u) {
    (void)h; (void)u;
    if (type == CURLINFO_HEADER_OUT) fprintf(stderr, "=== request\n%.*s", (int)size, data);
    else if (type == CURLINFO_DATA_OUT && getenv("FREEDOM_TRACE_BODIES") != NULL)
        fprintf(stderr, "=== body %zu\n%.*s\n", size, (int)size, data);
    return 0;
}

static void ws_ssl_info_cb(const SSL *ssl, int where, int ret);

/* Every connection's SSL_CTX: Firefox's ClientHello, and for a WebSocket the TLS snapshot hook.
 * A profile OpenSSL refuses fails the connection closed rather than sending half of it. */
static CURLcode sf_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata) {
    (void)curl;
    fetch_ctx *ctx = (fetch_ctx *)userdata;
    if (!wtl_apply(sslctx, &ctx->wire)) return CURLE_SSL_CIPHER;
    if (ctx->ws_capture) {
        SSL_CTX_set_app_data((SSL_CTX *)sslctx, &ctx->cap);
        SSL_CTX_set_info_callback((SSL_CTX *)sslctx, ws_ssl_info_cb);
    }
    return CURLE_OK;
}

/* The ONE place a curl handle is configured for a request (spec/secure_fetch.md): URL,
 * realm proxy, TLS floor + KE groups (or the impersonation blend), peer verification,
 * protocol whitelist, timeouts, range, identity + anti-fp headers, callbacks into ctx.
 * sf_perform and sf_ws_open share it, so an https fetch and a WebSocket can never be
 * held to different policies. ws_protos overrides the protocol whitelist ("wss" for a
 * WebSocket; NULL => https, or http,https for an overlay). *hdrs owns the header list
 * even on failure. */
static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,
                                 fetch_ctx *ctx, const char *ws_protos,
                                 struct curl_slist **hdrs, const char *method) {
    curl_easy_setopt(curl, CURLOPT_URL, url);
    /* Remote content never reaches the private network (spec/net_guard.md). Installed
     * here, on every handle, so GET, POST and WebSocket cannot differ. */
    sf_guard_init(ctx, url, local);
    curl_easy_setopt(curl, CURLOPT_OPENSOCKETFUNCTION, sf_guard_opensocket);
    curl_easy_setopt(curl, CURLOPT_OPENSOCKETDATA, ctx);
    curl_easy_setopt(curl, CURLOPT_PREREQFUNCTION, sf_guard_prereq);
    curl_easy_setopt(curl, CURLOPT_PREREQDATA, ctx);
    /* Socket-level anonymity proxy (Tor SOCKS5h / I2P HTTP). SOCKS5_HOSTNAME keeps DNS
     * resolution at the proxy (no local lookup => no DNS leak; resolves .onion). When
     * a proxy is set, libcurl never bypasses it, so there is no de-anonymizing direct
     * fallback. The realm router (net_realm) chose this in the orchestrator. */
    if (local->proxy_type != SF_PROXY_NONE && local->proxy_address != NULL) {
        curl_easy_setopt(curl, CURLOPT_PROXY, local->proxy_address);
        curl_easy_setopt(curl, CURLOPT_PROXYTYPE,
                         (local->proxy_type == SF_PROXY_HTTP)
                             ? (long)CURLPROXY_HTTP
                             : (long)CURLPROXY_SOCKS5_HOSTNAME);
    }
    /* TLS 1.3 is the floor everywhere except the explicit allowlist override, which
     * lowers the floor to TLS 1.2 (1.3 still the ceiling, so it is preferred). The
     * negotiated version is re-checked against the policy in sf_enforce_policy. */
    /* Like Firefox, the hello offers 1.3 AND 1.2 (spec/wire_identity.md): the version actually
     * negotiated is judged in PREREQ before the request leaves, and TLS 1.3's downgrade
     * sentinel stops a forced 1.2. Only --insecure, which skips that judgement, keeps the
     * floor in the handshake itself. */
    long sslmin = (local->policy == SF_POLICY_ALLOWLISTED_INSECURE || !local->insecure)
                  ? CURL_SSLVERSION_TLSv1_2 : CURL_SSLVERSION_TLSv1_3;
    curl_easy_setopt(curl, CURLOPT_SSLVERSION,
                     (long)(sslmin | CURL_SSLVERSION_MAX_TLSv1_3));
    /* Groups, suites, signature algorithms and extensions are Firefox 153's, set on the SSL_CTX
     * (sf_ssl_ctx_cb). Firefox offers X25519MLKEM768 too, so the PQ hybrid stays first; the
     * `impersonate` blend that dropped it (tls_impersonate Fase 3) is superseded. A caller's own
     * group list (a test forcing a classical KE) is honoured. */
    curl_easy_setopt(curl, CURLOPT_SSL_EC_CURVES, local->kex_groups);
    ctx->wire.groups = (strcmp(local->kex_groups, SF_DEFAULT_KEX_GROUPS) == 0) ? NULL
                     : local->kex_groups;
    ctx->wire.strict_pq = (local->policy == SF_POLICY_STRICT_PQ);
    ctx->wire.dc_seen = &ctx->dc_seen;
    curl_easy_setopt(curl, CURLOPT_SSL_CTX_FUNCTION, sf_ssl_ctx_cb);
    curl_easy_setopt(curl, CURLOPT_SSL_CTX_DATA, ctx);
    if (local->insecure) {
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    } else {
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);
    }
    /* https only, except an overlay request that also allows plain http. */
    const char *protos = (ws_protos != NULL) ? ws_protos
                       : (local->allow_overlay_http ? "http,https" : "https");
    curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, protos);
    curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, protos);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, local->timeout_ms);
    /* Bound the handshake separately from the transfer. Without this a host that
     * accepts nothing (a blackholed CDN, a dead tracker domain) consumed the
     * entire request timeout before the connection was even established, and a
     * page pays that once per subresource. Never longer than the request budget
     * itself, or it would be unreachable. */
    long connect_ms = SF_CONNECT_TIMEOUT_MS;
    if (local->timeout_ms > 0 && connect_ms > local->timeout_ms)
        connect_ms = local->timeout_ms;
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, connect_ms);
    /* Byte-range HTTP request (Range: bytes=N-M). When range_start >= 0, set the
     * range header. libcurl handles the splitting of multipart responses (206 Partial).
     * An open-ended range uses range_end < 0 (i.e., "bytes=N-"). */
    if (local->range_start >= 0) {
        char rbuf[64];
        int rn;
        if (local->range_end >= local->range_start)
            rn = snprintf(rbuf, sizeof rbuf, "%" PRId64 "-%" PRId64,
                          local->range_start, local->range_end);
        else
            rn = snprintf(rbuf, sizeof rbuf, "%" PRId64 "-", local->range_start);
        if (rn > 0 && (size_t)rn < sizeof rbuf)
            curl_easy_setopt(curl, CURLOPT_RANGE, rbuf);
    }
    curl_easy_setopt(curl, CURLOPT_USERAGENT, sf_user_agent_or_default(local->user_agent));
    /* HTTP Basic Authentication. When username is set, build a "user:pass" string
     * and hand it to curl, which sends an Authorization: Basic header preemptively
     * and on any 401 challenge. Curl automatically strips the header on cross-host
     * redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a
     * different origin. */
    if (local->username != NULL && local->username[0] != '\0') {
        char userpwd[512];
        const char *pw = (local->password != NULL) ? local->password : "";
        int upn = snprintf(userpwd, sizeof userpwd, "%s:%s", local->username, pw);
        if (upn > 0 && (size_t)upn < sizeof userpwd) {
            curl_easy_setopt(curl, CURLOPT_USERPWD, userpwd);
            curl_easy_setopt(curl, CURLOPT_HTTPAUTH, (long)CURLAUTH_BASIC);
        }
    }
    curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, sf_accept_encoding());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, ctx);
    curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_cb);
    curl_easy_setopt(curl, CURLOPT_HEADERDATA, ctx);

    /* Streaming progress: fires xferinfo_cb ~1/sec during download, passing the
     * accumulated body to the caller's progress callback so it can progressively
     * render before the response is complete. Only enabled when requested. */
    if (ctx->progress_cb != NULL || ctx->cancel_cb != NULL) {
        curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, xferinfo_cb);
        curl_easy_setopt(curl, CURLOPT_XFERINFODATA, ctx);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
    }

    if (!rp_headers_have(local->extra_headers, "accept")
        && add_header_kv(hdrs, "Accept", rqm_accept(local->dest)) != 0) return SF_ERR_OOM;
    /* Accept-Language on every request (anti-fingerprinting): it matches the JS-visible identity;
     * omitting it is itself a signal, and the real system locale must never leak. */
    if (add_header_kv(hdrs, "Accept-Language",
                      sf_accept_language_or_default(local->accept_language)) != 0) return SF_ERR_OOM;

    /* Headers the page attached to its XHR/fetch (already filtered by the trusted parent): an
     * Accept or Content-Type of its own replaces the browser default above. */
    if (local->extra_headers != NULL) {
        const char *p = local->extra_headers;
        while (*p != '\0') {
            const char *eol = strchr(p, '\n');
            size_t n = (eol != NULL) ? (size_t)(eol - p) : strlen(p);
            char line[RP_HDR_NAME_MAX + RP_HDR_VALUE_MAX + 8];
            if (n > 0 && n < sizeof line) {
                memcpy(line, p, n);
                line[n] = '\0';
                if (add_header(hdrs, line) != 0) return SF_ERR_OOM;
            }
            p = (eol != NULL) ? eol + 1 : p + n;
        }
    }

    return sf_add_request_meta(hdrs, url, local, method) == 0 ? SF_OK : SF_ERR_OOM;
}

static void lines_put(char *out, size_t cap, size_t *n, const char *name, const char *value) {
    int w = snprintf(out + *n, cap - *n, "%s: %s\n", name, value);
    if (w > 0 && (size_t)w < cap - *n) *n += (size_t)w;
    else out[*n] = '\0';                          /* one that does not fit is not shown */
}

/* The request's header lines as the extensions see them, those libcurl writes itself included. */
static char *sf_header_lines(const struct curl_slist *h, const char *url, const sf_config *local) {
    size_t cap = SF_COOKIE_HEADER_MAX + SF_MAX_URL + 4096, n = 0;
    for (const struct curl_slist *i = h; i != NULL; i = i->next) cap += strlen(i->data) + 1;
    char *out = (char *)malloc(cap), *ck = (char *)malloc(SF_COOKIE_HEADER_MAX);
    char host[256], path[512];
    if (out == NULL || ck == NULL) { free(out); free(ck); return NULL; }
    out[0] = '\0';
    if (sf_url_host_path(url, host, sizeof host, path, sizeof path) == 0) lines_put(out, cap, &n, "Host", host);
    lines_put(out, cap, &n, "User-Agent", sf_user_agent_or_default(local->user_agent));
    lines_put(out, cap, &n, "Accept-Encoding", sf_accept_encoding());
    for (const struct curl_slist *i = h; i != NULL; i = i->next) {
        size_t l = strlen(i->data);
        const char *c = strchr(i->data, ':');
        if (c == NULL || c[1] == '\0' || memchr(i->data, '\n', l) != NULL) continue;
        memcpy(out + n, i->data, l);
        n += l;
        out[n++] = '\n';
        out[n] = '\0';
    }
    if (!local->no_cookies && sf_cookie_sent_for(url, ck, SF_COOKIE_HEADER_MAX) > 0) lines_put(out, cap, &n, "Cookie", ck);
    free(ck);
    return out;
}

/* Rewrites the header list as the extensions ask. A removed header stays as "Name:", which also
 * keeps libcurl from adding its own (User-Agent, Accept-Encoding, Authorization). */
static int sf_apply_header_ops(struct curl_slist **h, const char *block) {
    struct curl_slist *out = NULL;
    for (const struct curl_slist *i = *h; i != NULL; i = i->next) {
        size_t nl = strcspn(i->data, ":;");
        const char *p = block;
        ho_op o;
        int drop = 0;
        while (!drop && ho_next(&p, &o)) drop = o.op != '+' && o.name_len == nl && strncasecmp(o.name, i->data, nl) == 0;
        if (!drop && add_header(&out, i->data) != 0) { curl_slist_free_all(out); return -1; }
    }
    ho_op o;
    while (ho_next(&block, &o)) {
        char line[HO_NAME_MAX + HO_VALUE_MAX + 8];
        int n = snprintf(line, sizeof line, "%.*s:%s%.*s", (int)o.name_len, o.name, o.op == '-' ? "" : " ",
                         (int)o.value_len, o.value);
        if (n < 0 || (size_t)n >= sizeof line) continue;
        if (add_header(&out, line) != 0) { curl_slist_free_all(out); return -1; }
    }
    curl_slist_free_all(*h);
    *h = out;
    return 0;
}

/* The shared request engine for sf_get and sf_post. When post_body == NULL it is a
 * GET; otherwise it is a POST carrying body (post_len bytes) with content_type. The
 * full TLS/PQ/chain policy is enforced identically for both methods (Zero Trust:
 * the method changes nothing about how the connection is judged). */
static sf_status sf_perform_once(const char *url, const sf_config *cfg, sf_response *out,
                                 const void *post_body, size_t post_len,
                                 const char *content_type, int no_dc, int *dc_seen) {
    if (url == NULL || out == NULL) return SF_ERR_NULL_ARG;

    memset(out, 0, sizeof *out);

    sf_config local = (cfg != NULL) ? *cfg : sf_config_default();
    if (local.timeout_ms == 0) local.timeout_ms = SF_DEFAULT_TIMEOUT_MS;
    if (local.max_body_bytes == 0) local.max_body_bytes = SF_DEFAULT_MAX_BODY;
    if (local.kex_groups == NULL) local.kex_groups = SF_DEFAULT_KEX_GROUPS;

    /* https is required everywhere except an overlay (.onion/.i2p) request that opted
     * into plain http: there the overlay layer authenticates and encrypts, so http is
     * not a downgrade. A malformed http URL (no host) still falls through to the
     * strict https validation and is rejected. */
    int http_overlay = local.allow_overlay_http && sf_url_is_http(url);
    if (!http_overlay) {
        sf_status vs = sf_validate_url(url);
        if (vs != SF_OK) { out->status = vs; return vs; }
    }

    int has_body = post_body != NULL || post_len != 0;
    const char *method = !has_body ? "GET" : local.method != NULL ? local.method : "POST";
    char *hdr_ops = NULL;

    CURL *curl = curl_easy_init();
    if (curl == NULL) { out->status = SF_ERR_OOM; return SF_ERR_OOM; }

    /* Share the ephemeral cookie jar so cookies survive across requests (login ->
     * redirect -> profile). The share is created once in sf_global_init; if it is
     * NULL (init not called / OOM) we still proceed without cookies. */
    if (sf_share != NULL && !local.no_cookies) {
        curl_easy_setopt(curl, CURLOPT_SHARE, sf_share);
    }
    /* Enable libcurl's in-memory cookie engine on every handle. Even without the
     * share, this handles Set-Cookie within a single redirect chain (sf_get_follow). */
    curl_easy_setopt(curl, CURLOPT_COOKIEFILE, "");

    fetch_ctx ctx;
    memset(&ctx, 0, sizeof ctx);
    ctx.sink.limit = local.max_body_bytes;
    ctx.cap.curl = curl;
    ctx.progress_cb = local.progress_cb;
    ctx.progress_ctx = local.progress_ctx;
    ctx.cancel_cb = local.cancel_cb;
    ctx.cancel_ctx = local.cancel_ctx;
    ctx.pre_enforce = !local.insecure;
    ctx.pre_policy = local.policy;
    ctx.wire.no_dc = no_dc;

    struct curl_slist *hdrs = NULL;
    sf_status result = SF_ERR_INTERNAL;

    result = rp_method_ok(method) ? sf_setup_handle(curl, url, &local, &ctx, NULL, &hdrs, method)
                                  : SF_ERR_INVALID_URL;
    if (result != SF_OK) goto done;
    result = SF_ERR_INTERNAL;

    if (strcmp(method, "HEAD") == 0) {
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
    } else if (has_body && post_len == 0 && strcmp(method, "POST") != 0 && strcmp(method, "PUT") != 0
               && strcmp(method, "PATCH") != 0) {   /* no body, so no Content-Length: 0 either */
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
    } else if (has_body) {
        const char *ct = (content_type != NULL) ? content_type
                                                 : "application/x-www-form-urlencoded";
        char hbuf[256];
        int hn = snprintf(hbuf, sizeof hbuf, "Content-Type: %s", ct);
        if (hn < 0 || (size_t)hn >= sizeof hbuf) { result = SF_ERR_INVALID_URL; goto done; }
        if (!rp_headers_have(local.extra_headers, "content-type")
            && add_header(&hdrs, hbuf) != 0) { result = SF_ERR_OOM; goto done; }
        /* Suppress libcurl's "Expect: 100-continue" so a small POST is one round trip. */
        if (add_header(&hdrs, "Expect:") != 0) { result = SF_ERR_OOM; goto done; }
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        if (strcmp(method, "POST") != 0) curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE_LARGE, (curl_off_t)post_len);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, (post_body != NULL) ? post_body : "");
    }
    /* Conditional GET (HTTP cache revalidation): plain GET only, values free of CR/LF. */
    if (post_body == NULL && post_len == 0) {
        char hbuf[SF_META_MAX + 32];
        if (local.if_none_match != NULL && local.if_none_match[0] != '\0'
            && strpbrk(local.if_none_match, "\r\n") == NULL
            && snprintf(hbuf, sizeof hbuf, "If-None-Match: %.*s", (int)SF_META_MAX, local.if_none_match) > 0
            && add_header(&hdrs, hbuf) != 0) { result = SF_ERR_OOM; goto done; }
        if (local.if_modified_since != NULL && local.if_modified_since[0] != '\0'
            && strpbrk(local.if_modified_since, "\r\n") == NULL
            && snprintf(hbuf, sizeof hbuf, "If-Modified-Since: %.*s", (int)SF_META_MAX, local.if_modified_since) > 0
            && add_header(&hdrs, hbuf) != 0) { result = SF_ERR_OOM; goto done; }
    }
    if (local.hdr_cb != NULL) {
        char *lines = sf_header_lines(hdrs, url, &local);
        size_t n = SF_HDR_CANCEL;
        hdr_ops = (char *)malloc(HO_BLOCK_MAX);
        if (lines != NULL && hdr_ops != NULL) {
            hdr_ops[0] = '\0';
            n = local.hdr_cb(local.hdr_ctx, url, method, lines, hdr_ops, HO_BLOCK_MAX);
        }
        free(lines);
        if (n == SF_HDR_CANCEL) { result = SF_ERR_CANCELLED; goto done; }
        if (n > 0 && ho_removes(hdr_ops, "cookie")) curl_easy_setopt(curl, CURLOPT_SHARE, NULL);   /* and keeps none */
        if (n > 0 && sf_apply_header_ops(&hdrs, hdr_ops) != 0) { result = SF_ERR_OOM; goto done; }
    }
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, hdrs);
    if (getenv("FREEDOM_TRACE_HEADERS") != NULL) {   /* operator diagnosis: what left, on stderr */
        curl_easy_setopt(curl, CURLOPT_DEBUGFUNCTION, sf_trace_headers);
        curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);
    }

    /* Keep-alive across requests: a page makes dozens of fetches to a few hosts and every one used
     * to pay a full TLS 1.3 + ML-KEM handshake. libcurl only reuses a connection whose TLS
     * configuration (version, curves, ciphers, verification) matches, and sf_enforce_policy still
     * runs on the live SSL* of EVERY response. The pool belongs to one thread (spec/xfer_loop.md). */
    CURLcode rc = xl_run(curl);
    if (rc != CURLE_OK) {
        result = ctx.guard_denied ? SF_ERR_PRIVATE_NET
               : (ctx.policy_denied != SF_OK) ? ctx.policy_denied
               : map_curl_error(rc, &ctx.sink, curl);
        goto done;
    }

    /* The negotiated TLS state was snapshotted during the transfer. */
    if (ctx.cap.have) {
        /* A TLS connection: enforce the full TLS/PQ/chain policy. When the user
         * explicitly opted into insecure mode (--insecure / allowlist / per-session
         * exception), skip the policy check -- VERIFYPEER is off so there is no
         * meaningful chain to inspect, and the user is taking the risk. */
        if (!local.insecure) {
            sf_chain_info *chain_ptr = ctx.cap.chain_ok ? &ctx.cap.chain : NULL;
            result = sf_enforce_policy(ctx.cap.version, ctx.cap.group, chain_ptr, local.policy);
            if (result != SF_OK) goto done;
        }
    } else if (!local.allow_overlay_http) {
        /* No TLS captured and this was not an accepted plain-http overlay request:
         * fail closed (an https response we could not inspect is never trusted). */
        result = SF_ERR_INTERNAL;
        goto done;
    }
    /* else: plain http over the overlay (Tor/I2P). The overlay layer encrypts and
     * authenticates by the destination address, so there is no TLS to enforce. */

    /* All guarantees met: publish the response. */
    long code = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &code);

    char *ver = strdup(ctx.cap.version);
    char *grp = strdup(ctx.cap.group);
    char *loc = ctx.have_location ? strdup(ctx.location) : NULL;
    /* Content-Type comes straight from curl (already de-folded); Content-Disposition
     * we captured by hand. Both feed the pure render-vs-download decision. */
    const char *ct_raw = NULL;
    curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &ct_raw);
    char *ctype = (ct_raw != NULL) ? strdup(ct_raw) : NULL;
    char *disp  = ctx.have_disposition ? strdup(ctx.disposition) : NULL;
    char *fin   = strdup(url);
    if (fin == NULL || ver == NULL || grp == NULL || (ctx.have_location && loc == NULL) ||
        (ct_raw != NULL && ctype == NULL) || (ctx.have_disposition && disp == NULL)) {
        free(ver);
        free(grp);
        free(loc);
        free(ctype);
        free(disp);
        free(fin);
        result = SF_ERR_OOM;
        goto done;
    }
    out->status = SF_OK;
    out->http_code = code;
    out->tls_version = ver;
    out->negotiated_group = grp;
    out->location = loc;
    out->content_type = ctype;
    out->content_disposition = disp;
    out->final_url = fin;
    if (ctx.hdr_len > 0) {
        out->headers = (char *)malloc(ctx.hdr_len + 1);
        if (out->headers != NULL) {
            memcpy(out->headers, ctx.hdr_all, ctx.hdr_len);
            out->headers[ctx.hdr_len] = '\0';
        }
    }
    memcpy(out->etag, ctx.etag, sizeof out->etag);
    memcpy(out->last_modified, ctx.last_modified, sizeof out->last_modified);
    memcpy(out->cache_control, ctx.cache_control, sizeof out->cache_control);
    memcpy(out->expires, ctx.expires, sizeof out->expires);
    memcpy(out->date, ctx.date, sizeof out->date);
    out->body = ctx.sink.data;
    out->body_len = ctx.sink.len;
    ctx.sink.data = NULL; /* ownership transferred */
    out->request_sent = ctx.request_sent;
    curl_slist_free_all(hdrs);
    curl_easy_cleanup(curl);
    free(hdr_ops);
    return SF_OK;

done:
    free(hdr_ops);
    free(ctx.sink.data);
    out->status = result;
    out->request_sent = ctx.request_sent;
    if (dc_seen != NULL) *dc_seen = ctx.dc_seen;
    curl_slist_free_all(hdrs);
    curl_easy_cleanup(curl);
    return result;
}

/* A served delegated credential aborts the handshake (OpenSSL cannot verify one): try once more
 * without announcing it. An aborted handshake sent no request, so even a POST may go again. */
static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,
                            const void *post_body, size_t post_len, const char *content_type) {
    int dc_seen = 0;
    sf_status st = sf_perform_once(url, cfg, out, post_body, post_len, content_type, 0, &dc_seen);
    if (st == SF_OK || !dc_seen || out->request_sent) return st;
    sf_response_free(out);
    return sf_perform_once(url, cfg, out, post_body, post_len, content_type, 1, NULL);
}

sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out) {
    return sf_perform(url, cfg, out, NULL, 0, NULL);
}

sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size_t body_len, const char *content_type,
                  sf_response *out) {
    if (url == NULL || out == NULL) return SF_ERR_NULL_ARG;
    if (body == NULL && body_len != 0) {
        memset(out, 0, sizeof *out);
        out->status = SF_ERR_NULL_ARG;
        return SF_ERR_NULL_ARG;
    }
    /* A non-empty body forces the POST path; an empty POST still sets POST via a
     * zero-length body pointer. */
    return sf_perform(url, cfg, out, (body != NULL) ? body : "", body_len, content_type);
}

/* --- permanent-redirect memory (RAM only, Zero Knowledge) --- */

#define SF_RCACHE_SLOTS 128
#define SF_RCACHE_TTL_S (24 * 60 * 60)

typedef struct {
    char   from[SF_MAX_URL];
    char   to[SF_MAX_URL];
    time_t stored;
    int    used;
} sf_rcache_entry;

static sf_rcache_entry sf_rcache[SF_RCACHE_SLOTS];
static size_t sf_rcache_next;
static pthread_mutex_t sf_rcache_lock = PTHREAD_MUTEX_INITIALIZER;

void sf_rcache_clear(void) {
    pthread_mutex_lock(&sf_rcache_lock);
    memset(sf_rcache, 0, sizeof sf_rcache);
    sf_rcache_next = 0;
    pthread_mutex_unlock(&sf_rcache_lock);
}

static sf_rcache_load_fn sf_rcache_load_cb;
static sf_rcache_save_fn sf_rcache_save_cb;
static void *sf_rcache_backing_ctx;

void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx) {
    pthread_mutex_lock(&sf_rcache_lock);
    sf_rcache_load_cb = load;
    sf_rcache_save_cb = save;
    sf_rcache_backing_ctx = ctx;
    pthread_mutex_unlock(&sf_rcache_lock);
}

static int rcache_put_ram(const char *from, const char *to, time_t now) {
    if (from == NULL || to == NULL || strcmp(from, to) == 0) return -1;
    if (strlen(from) >= SF_MAX_URL || strlen(to) >= SF_MAX_URL) return -1;
    pthread_mutex_lock(&sf_rcache_lock);
    size_t slot = SF_RCACHE_SLOTS;
    for (size_t i = 0; i < SF_RCACHE_SLOTS; ++i)
        if (sf_rcache[i].used && strcmp(sf_rcache[i].from, from) == 0) { slot = i; break; }
    if (slot == SF_RCACHE_SLOTS) {
        slot = sf_rcache_next;
        sf_rcache_next = (sf_rcache_next + 1) % SF_RCACHE_SLOTS;
    }
    memcpy(sf_rcache[slot].from, from, strlen(from) + 1);
    memcpy(sf_rcache[slot].to, to, strlen(to) + 1);
    sf_rcache[slot].stored = now;
    sf_rcache[slot].used = 1;
    pthread_mutex_unlock(&sf_rcache_lock);
    return 0;
}

int sf_rcache_put(const char *from, const char *to, time_t now) {
    if (rcache_put_ram(from, to, now) != 0) return -1;
    pthread_mutex_lock(&sf_rcache_lock);
    sf_rcache_save_fn save = sf_rcache_save_cb;
    void *bctx = sf_rcache_backing_ctx;
    pthread_mutex_unlock(&sf_rcache_lock);
    if (save != NULL) save(bctx, from, to, now);
    return 0;
}

int sf_rcache_get(const char *from, time_t now, char *out, size_t cap) {
    if (from == NULL || out == NULL || cap == 0) return 0;
    int hit = 0;
    pthread_mutex_lock(&sf_rcache_lock);
    for (size_t i = 0; i < SF_RCACHE_SLOTS; ++i) {
        if (!sf_rcache[i].used || strcmp(sf_rcache[i].from, from) != 0) continue;
        if (now - sf_rcache[i].stored > SF_RCACHE_TTL_S || now < sf_rcache[i].stored) {
            sf_rcache[i].used = 0;
            break;
        }
        size_t n = strlen(sf_rcache[i].to);
        if (n < cap) { memcpy(out, sf_rcache[i].to, n + 1); hit = 1; }
        break;
    }
    sf_rcache_load_fn load = sf_rcache_load_cb;
    void *bctx = sf_rcache_backing_ctx;
    pthread_mutex_unlock(&sf_rcache_lock);
    if (!hit && load != NULL) {
        /* RAM miss: the persistent memory may still know it (a previous session). */
        char to[SF_MAX_URL];
        if (load(bctx, from, now, to, sizeof to) && strlen(to) < cap) {
            memcpy(out, to, strlen(to) + 1);
            (void)rcache_put_ram(from, to, now);
            hit = 1;
        }
    }
    return hit;
}

/* What a request carries from one redirect hop to the next. */
typedef struct sf_hop {
    sf_config cfg;
    char      previous[SF_MAX_URL];
    char     *headers;   /* owned copy of the page's headers once one had to go */
} sf_hop;

static int hop_drop_header(sf_hop *h, const char *name) {
    if (!rp_headers_have(h->cfg.extra_headers, name)) return 0;
    if (h->headers == NULL) {
        h->headers = strdup(h->cfg.extra_headers);
        if (h->headers == NULL) return -1;
        h->cfg.extra_headers = h->headers;
    }
    rp_headers_drop(h->headers, name);
    return 0;
}

/* The request goes on from `from` to `to`, asked with `method`: remote content caused it, not the
 * user, and what authenticates it to one origin never reaches another (Fetch 4.4 step 13). r is the
 * answer that sent it; NULL for a remembered redirect. */
static sf_status hop_to(sf_hop *h, const char *from, const char *to, const char *method, const sf_response *r) {
    if (h->cfg.hop_cb != NULL
        && h->cfg.hop_cb(h->cfg.hop_ctx, from, to, method, r != NULL ? r->http_code : 0,
                         r != NULL ? r->headers : NULL) != 0) return SF_ERR_CANCELLED;
    char a[SF_MAX_URL], b[SF_MAX_URL];
    memcpy(h->previous, from, strlen(from) + 1);
    h->cfg.redirect_from = h->previous;
    if (rqm_origin_of(from, a, sizeof a) == 0 && rqm_origin_of(to, b, sizeof b) == 0
        && strcmp(a, b) == 0) return SF_OK;
    h->cfg.username = h->cfg.password = NULL;
    return hop_drop_header(h, "authorization") != 0 ? SF_ERR_OOM : SF_OK;
}

static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects);

sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                        int max_redirects) {
    sf_hop hop;
    memset(&hop, 0, sizeof hop);
    hop.cfg = (cfg != NULL) ? *cfg : sf_config_default();
    sf_status s = get_follow(&hop, url, out, max_redirects);
    free(hop.headers);
    return s;
}

static sf_status get_follow(sf_hop *hop, const char *url, sf_response *out, int max_redirects) {
    if (url == NULL || out == NULL) return SF_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (max_redirects < 0) max_redirects = 0;

    char current[SF_MAX_URL];
    if (copy_checked(current, sizeof current, url) != 0) {
        out->status = SF_ERR_INVALID_URL;
        return SF_ERR_INVALID_URL;
    }

    for (int hops = 0; ; ++hops) {
        /* A permanent redirect already seen this session is not asked again: the next
         * hop is requested directly, under the full policy like any other hop. */
        char known[SF_MAX_URL];
        if (hops < max_redirects && sf_rcache_get(current, time(NULL), known, sizeof known)) {
            if (getenv("FREEDOM_TRACE_FETCH") != NULL)
                fprintf(stderr, "redirect-memory %s -> %s\n", current, known);
            sf_status hs = hop_to(hop, current, known, "GET", NULL);
            if (hs != SF_OK) { out->status = hs; return hs; }
            memcpy(current, known, strlen(known) + 1);
            continue;
        }
        /* Each hop is a fresh request: the full TLS/PQ/chain policy is enforced
         * again. Nothing from the previous hop is trusted but the resolved URL. */
        sf_status s = sf_get(current, &hop->cfg, out);
        if (s != SF_OK) return s; /* out carries the failure reason */

        if (!sf_is_redirect_code(out->http_code) || out->location == NULL) {
            return SF_OK; /* final response */
        }
        if (hops >= max_redirects) {
            sf_response_free(out);
            out->status = SF_ERR_TOO_MANY_REDIRECTS;
            return SF_ERR_TOO_MANY_REDIRECTS;
        }

        char next[SF_MAX_URL];
        /* An overlay (plain-http) hop resolves redirects in the http scheme; every
         * other request stays strictly https. */
        int overlay = (hop->cfg.allow_overlay_http && sf_url_is_http(current));
        sf_status rs = overlay
            ? sf_resolve_redirect_overlay(current, out->location, next, sizeof next)
            : sf_resolve_redirect(current, out->location, next, sizeof next);
        if (rs != SF_OK) {
            sf_response_free(out);
            out->status = rs;
            return rs;
        }

        if ((out->http_code == 301 || out->http_code == 308) && !overlay)
            (void)sf_rcache_put(current, next, time(NULL));
        s = hop_to(hop, current, next, "GET", out);
        sf_response_free(out);
        if (s != SF_OK) { out->status = s; return s; }
        memcpy(current, next, strlen(next) + 1);
    }
}

/* --- WebSocket (spec/secure_fetch.md 6quater) --- */

/* An upgraded (CONNECT_ONLY) connection never runs the header callback that snapshots
 * TLS for a fetch, and curl no longer exposes its SSL* afterwards. So the WebSocket
 * path snapshots from OpenSSL itself at handshake completion: the per-connection
 * SSL_CTX carries the capture target as app data. The ws's fetch_ctx lives exactly as
 * long as the curl handle that owns the connection. */
static void ws_ssl_info_cb(const SSL *ssl, int where, int ret) {
    (void)ret;
    if ((where & SSL_CB_HANDSHAKE_DONE) == 0) return;
    tls_capture *cap = (tls_capture *)SSL_CTX_get_app_data(SSL_get_SSL_CTX(ssl));
    if (cap != NULL) tls_capture_from_ssl(cap, (SSL *)ssl);
}


struct sf_ws {
    CURL              *curl;
    fetch_ctx         *ctx;      /* heap: the handle's callbacks point into it */
    struct curl_slist *hdrs;
    size_t             msg_len;  /* bytes of the message being received so far */
};

sf_status sf_ws_url_check(const char *url) {
    if (url == NULL) return SF_ERR_NULL_ARG;
    if (strncasecmp(url, "wss://", 6) != 0) return SF_ERR_INVALID_URL;
    /* The https twin must pass the same validator a fetch does. */
    char twin[SF_MAX_URL];
    size_t n = strlen(url);
    if (n + 2 >= sizeof twin) return SF_ERR_INVALID_URL;
    memcpy(twin, "https://", 8);
    memcpy(twin + 8, url + 6, n - 6 + 1);
    return (sf_validate_url(twin) == SF_OK) ? SF_OK : SF_ERR_INVALID_URL;
}

static void ws_free(sf_ws *ws) {
    if (ws == NULL) return;
    if (ws->curl != NULL) curl_easy_cleanup(ws->curl);
    curl_slist_free_all(ws->hdrs);
    if (ws->ctx != NULL) free(ws->ctx->sink.data);
    free(ws->ctx);
    free(ws);
}

sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out) {
    if (out != NULL) *out = NULL;
    if (url == NULL || out == NULL) return SF_ERR_NULL_ARG;
    sf_status st = sf_ws_url_check(url);
    if (st != SF_OK) return st;

    sf_config local = (cfg != NULL) ? *cfg : sf_config_default();
    if (local.timeout_ms == 0) local.timeout_ms = SF_DEFAULT_TIMEOUT_MS;
    if (local.kex_groups == NULL) local.kex_groups = SF_DEFAULT_KEX_GROUPS;
    local.dest = RQM_WEBSOCKET;
    local.allow_overlay_http = 0;          /* never a plaintext WebSocket */
    local.progress_cb = NULL;
    local.cancel_cb = NULL;

    sf_ws *ws = (sf_ws *)calloc(1, sizeof *ws);
    if (ws == NULL) return SF_ERR_OOM;
    ws->ctx = (fetch_ctx *)calloc(1, sizeof *ws->ctx);
    ws->curl = curl_easy_init();
    if (ws->ctx == NULL || ws->curl == NULL) { ws_free(ws); return SF_ERR_OOM; }
    ws->ctx->sink.limit = SF_WS_MAX_MESSAGE;
    ws->ctx->cap.curl = ws->curl;
    ws->ctx->ws_capture = 1;
    /* The upgrade request carries cookies: judged before it leaves, like any fetch. */
    ws->ctx->pre_enforce = !local.insecure;
    ws->ctx->pre_policy = local.policy;
    if (sf_share != NULL) curl_easy_setopt(ws->curl, CURLOPT_SHARE, sf_share);
    curl_easy_setopt(ws->curl, CURLOPT_COOKIEFILE, "");

    st = sf_setup_handle(ws->curl, url, &local, ws->ctx, "wss", &ws->hdrs, "GET");
    if (st != SF_OK) { ws_free(ws); return st; }
    curl_easy_setopt(ws->curl, CURLOPT_HTTPHEADER, ws->hdrs);
    /* Upgrade, then hand the live connection to curl_ws_send/recv. */
    curl_easy_setopt(ws->curl, CURLOPT_CONNECT_ONLY, 2L);

    CURLcode rc = curl_easy_perform(ws->curl);
    if (rc != CURLE_OK) {
        st = ws->ctx->guard_denied ? SF_ERR_PRIVATE_NET
           : (ws->ctx->policy_denied != SF_OK) ? ws->ctx->policy_denied
           : map_curl_error(rc, &ws->ctx->sink, ws->curl);
        ws_free(ws);
        return st;
    }
    /* The upgraded connection is still live: take the TLS snapshot (the 101
     * response's header callback normally already did) and hold it to the same
     * policy as any fetch. No snapshot => fail closed. */
    tls_capture_try(&ws->ctx->cap);
    if (!ws->ctx->cap.have) { ws_free(ws); return SF_ERR_INTERNAL; }
    if (!local.insecure) {
        sf_chain_info *chain = ws->ctx->cap.chain_ok ? &ws->ctx->cap.chain : NULL;
        st = sf_enforce_policy(ws->ctx->cap.version, ws->ctx->cap.group, chain, local.policy);
        if (st != SF_OK) { ws_free(ws); return st; }
    }
    long code = 0;
    curl_easy_getinfo(ws->curl, CURLINFO_RESPONSE_CODE, &code);
    if (code != 101) { ws_free(ws); return SF_ERR_NETWORK; }
    *out = ws;
    return SF_OK;
}

sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary) {
    if (ws == NULL || (data == NULL && len != 0)) return SF_ERR_NULL_ARG;
    if (len > SF_WS_MAX_MESSAGE) return SF_ERR_TOO_LARGE;
    const unsigned char *p = (const unsigned char *)data;
    size_t off = 0;
    unsigned int flags = binary ? CURLWS_BINARY : CURLWS_TEXT;
    /* A few non-blocking retries: a message is small and the socket buffer usually
     * takes it at once; a peer that never drains is a broken link, not a wait. */
    for (int tries = 0; tries < 64; ++tries) {
        size_t sent = 0;
        CURLcode rc = curl_ws_send(ws->curl, p + off, len - off, &sent, 0, flags);
        if (rc == CURLE_OK) {
            off += sent;
            if (off >= len) return SF_OK;
            continue;
        }
        if (rc != CURLE_AGAIN) return SF_ERR_NETWORK;
        struct timespec ts = { 0, 2000000L };
        nanosleep(&ts, NULL);
    }
    return SF_ERR_NETWORK;
}

sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left) {
    if (got != NULL) *got = 0;
    if (flags != NULL) *flags = 0;
    if (left != NULL) *left = 0;
    if (ws == NULL || buf == NULL || got == NULL || flags == NULL) return SF_ERR_NULL_ARG;
    size_t n = 0;
    const struct curl_ws_frame *meta = NULL;
    CURLcode rc = curl_ws_recv(ws->curl, buf, cap, &n, &meta);
    if (rc == CURLE_AGAIN) return SF_OK;
    if (rc != CURLE_OK || meta == NULL) return SF_ERR_NETWORK;
    /* A fresh message starts at offset 0; bound its total size. */
    if (meta->offset == 0) ws->msg_len = 0;
    if (n > SF_WS_MAX_MESSAGE - ws->msg_len
        || (curl_off_t)ws->msg_len + meta->bytesleft > (curl_off_t)SF_WS_MAX_MESSAGE)
        return SF_ERR_TOO_LARGE;
    ws->msg_len += n;
    *got = n;
    *flags = meta->flags;
    if (left != NULL) *left = (meta->bytesleft > 0) ? (size_t)meta->bytesleft : 0;
    return SF_OK;
}

int sf_ws_fd(const sf_ws *ws) {
    if (ws == NULL || ws->curl == NULL) return -1;
    curl_socket_t fd = CURL_SOCKET_BAD;
    if (curl_easy_getinfo(ws->curl, CURLINFO_ACTIVESOCKET, &fd) != CURLE_OK) return -1;
    return (fd == CURL_SOCKET_BAD) ? -1 : (int)fd;
}

void sf_ws_close(sf_ws *ws) {
    if (ws == NULL) return;
    if (ws->curl != NULL) {
        size_t sent = 0;
        (void)curl_ws_send(ws->curl, "", 0, &sent, 0, CURLWS_CLOSE);
    }
    ws_free(ws);
}

/* --- navigability ladder (shared by GUI and headless fetchers) --- */

int sf_may_resend(int idempotent, int request_sent) {
    return idempotent || !request_sent;
}

int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next) {
    if (next == NULL) return 0;
    if (failed == SF_ERR_KEM_NOT_PQ && tried == SF_POLICY_PQ_HYBRID_KE) {
        *next = SF_POLICY_ALLOW_CLASSICAL_KE;
        return 1;
    }
    /* The private-network refusal is about WHERE the request goes, not how strong its
     * crypto is: no policy level changes it, so there is nothing to retry. */
    if (failed == SF_ERR_PRIVATE_NET) return 0;
    /* Stop is the user's decision, not a crypto failure: nothing to retry. */
    if (failed == SF_ERR_CANCELLED) return 0;
    /* A host never reached over TCP has no crypto to relax (spec 6septies). */
    if (failed == SF_ERR_UNREACHABLE) return 0;
    if (allowlisted && tried != SF_POLICY_ALLOWLISTED_INSECURE
        && failed != SF_OK) {
        *next = SF_POLICY_ALLOWLISTED_INSECURE;
        return 1;
    }
    return 0;
}

static int sf_downgrade_of(sf_policy p) {
    if (p == SF_POLICY_ALLOW_CLASSICAL_KE) return SF_DOWNGRADE_CLASSICAL_KE;
    if (p == SF_POLICY_ALLOWLISTED_INSECURE) return SF_DOWNGRADE_ALLOWLISTED;
    return SF_DOWNGRADE_NONE;
}

typedef sf_status (*sf_attempt_fn)(const char *url, const sf_config *cfg, sf_response *out,
                                   const void *body, size_t body_len, const char *ctype);

static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,
                                const void *body, size_t body_len, const char *ctype) {
    (void)body; (void)body_len; (void)ctype;
    return sf_get_follow(url, cfg, out, SF_DEFAULT_MAX_REDIRECTS);
}

static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,
                                 const void *body, size_t body_len, const char *ctype) {
    return sf_post(url, cfg, body, body_len, ctype, out);
}

static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,
                              sf_config *cfg, sf_response *out, const void *body,
                              size_t body_len, const char *ctype, int *downgraded,
                              int allowlisted) {
    sf_policy saved = cfg->policy;
    sf_policy tried = saved;
    int dg = SF_DOWNGRADE_NONE;
    sf_status s = attempt(url, cfg, out, body, body_len, ctype);
    sf_policy next;
    while (s != SF_OK && sf_may_resend(idempotent, out->request_sent)
           && sf_fallback_policy(s, tried, allowlisted, &next)) {
        sf_response_free(out);
        cfg->policy = next;
        tried = next;
        s = attempt(url, cfg, out, body, body_len, ctype);
        if (s == SF_OK) dg = sf_downgrade_of(next);
    }
    cfg->policy = saved;
    if (downgraded != NULL) *downgraded = (s == SF_OK) ? dg : SF_DOWNGRADE_NONE;
    return s;
}

sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
                                  int *downgraded, int allowlisted) {
    return sf_navigable(sf_attempt_get, 1, url, cfg, out, NULL, 0, NULL, downgraded, allowlisted);
}

sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                            size_t body_len, const char *content_type, sf_response *out,
                            int *downgraded, int allowlisted) {
    return sf_navigable(sf_attempt_post, 0, url, cfg, out, body, body_len, content_type,
                        downgraded, allowlisted);
}

/* The body is gone with the method: so is what described it (Fetch 4.4 step 12). */
static int hop_becomes_get(sf_hop *h) {
    static const char *const names[] = { "content-type", "content-encoding", "content-language",
                                         "content-location" };
    int rc = 0;
    for (size_t i = 0; i < sizeof names / sizeof names[0]; ++i) rc |= hop_drop_header(h, names[i]);
    h->cfg.method = NULL;
    return rc;
}

/* Each hop runs its own fallback ladder: starting over from the first URL would send again a
 * request that the first server already acted on. */
static sf_status request_follow(sf_hop *h, const char *url, const char *method, const void *body,
                                size_t body_len, sf_response *out, int *dg, int allowlisted) {
    char current[SF_MAX_URL];
    if (copy_checked(current, sizeof current, url) != 0) return SF_ERR_INVALID_URL;
    h->cfg.method = method;
    for (int hops = 0; ; ++hops) {
        int one = SF_DOWNGRADE_NONE;
        sf_status s = sf_navigable(sf_attempt_post, 0, current, &h->cfg, out, body, body_len, "",
                                   &one, allowlisted);
        if (one > *dg) *dg = one;
        if (s != SF_OK || !sf_is_redirect_code(out->http_code) || out->location == NULL) return s;
        char next[SF_MAX_URL];
        int overlay = h->cfg.allow_overlay_http && sf_url_is_http(current);
        s = hops >= SF_DEFAULT_MAX_REDIRECTS ? SF_ERR_TOO_MANY_REDIRECTS
          : overlay ? sf_resolve_redirect_overlay(current, out->location, next, sizeof next)
                    : sf_resolve_redirect(current, out->location, next, sizeof next);
        int to_get = rp_redirect_to_get(out->http_code, method);
        if (s == SF_OK) s = hop_to(h, current, next, to_get ? "GET" : method, out);
        sf_response_free(out);
        if (s != SF_OK) return s;
        if (to_get) {
            if (hop_becomes_get(h) != 0) return SF_ERR_OOM;
            s = sf_get_follow_navigable(next, &h->cfg, out, &one, allowlisted);
            if (one > *dg) *dg = one;
            return s;
        }
        memcpy(current, next, strlen(next) + 1);
    }
}

sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
                               const void *body, size_t body_len, sf_response *out,
                               int *downgraded, int allowlisted) {
    if (url == NULL || cfg == NULL || out == NULL) return SF_ERR_NULL_ARG;
    if (method == NULL || strcmp(method, "GET") == 0)
        return sf_get_follow_navigable(url, cfg, out, downgraded, allowlisted);
    memset(out, 0, sizeof *out);
    int dg = SF_DOWNGRADE_NONE;
    sf_hop h;
    memset(&h, 0, sizeof h);
    h.cfg = *cfg;
    sf_status s = rp_method_ok(method)
        ? request_follow(&h, url, method, body, body_len, out, &dg, allowlisted) : SF_ERR_INVALID_URL;
    if (s != SF_OK) out->status = s;
    free(h.headers);
    if (downgraded != NULL) *downgraded = (s == SF_OK) ? dg : SF_DOWNGRADE_NONE;
    return s;
}
