#ifndef FREEDOM_SECURE_FETCH_H
#define FREEDOM_SECURE_FETCH_H

#include <stddef.h>
#include <time.h>
#include <stdint.h>
#include "req_meta.h"

#include "anti_fp.h" /* normalized network identity (User-Agent / Accept-Language) */

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * secure_fetch — the only network egress of the browser.
 *
 * Secure by default: an insecure request is not representable through this API.
 * The security logic lives in pure validators (no I/O); sf_get only orchestrates.
 *
 * See spec/secure_fetch.md for the full contract.
 */

/* Result codes. SF_OK == 0; every other value is a hard failure. */
typedef enum sf_status {
    SF_OK = 0,
    SF_ERR_NULL_ARG,     /* a required pointer argument was NULL */
    SF_ERR_INVALID_URL,  /* URL missing, malformed, or scheme != https */
    SF_ERR_TLS_VERSION,  /* negotiated protocol below TLS 1.3 */
    SF_ERR_KEM_NOT_PQ,   /* negotiated key-exchange group is not PQ-hybrid */
    SF_ERR_WEAK_ALGO,    /* chain uses a forbidden primitive (RSA < 3072, SHA-1) */
    SF_ERR_CERT_INVALID, /* certificate chain failed verification */
    SF_ERR_CERT_NOT_PQ,  /* strict policy: chain carries no PQ signature */
    SF_ERR_TOO_LARGE,    /* response body exceeded max_body_bytes */
    SF_ERR_NETWORK,      /* connect / read / timeout at the transport layer */
    SF_ERR_OOM,          /* allocation failed */
    SF_ERR_TOO_MANY_REDIRECTS, /* sf_get_follow exceeded max_redirects hops */
    SF_ERR_INTERNAL,     /* transport library returned an unexpected state */
    SF_ERR_PRIVATE_NET,  /* remote content asked for a private/loopback address
                          * (spec/net_guard.md); appended so earlier codes keep their values */
    SF_ERR_CANCELLED,    /* the caller's cancel_cb asked to stop the transfer (Stop) */
    SF_ERR_UNREACHABLE,  /* no transport: name did not resolve, connection refused, or TCP
                          * never established before the timeout. Never retried by the
                          * navigability ladder: there is no crypto to relax. */
    SF_ERR_CERT_REVOKED, /* the server's own staple says its certificate is revoked
                          * (spec/cert_status.md). This and the next two are never relaxed. */
    SF_ERR_CERT_UNPROVEN,/* the certificate demands a staple and a good one did not come */
    SF_ERR_CERT_HIDDEN,  /* a public authority's certificate no public log vouches for
                          * (spec/cert_log.md) */
    SF_ERR_HANDSHAKE     /* no protocol version or cipher in common, or cut half way: says
                          * nothing about the certificate */
} sf_status;

/* Post-quantum enforcement policy. */
typedef enum sf_policy {
    SF_POLICY_PQ_HYBRID_KE = 0, /* default: require PQ-hybrid KE; allow classical certs */
    SF_POLICY_STRICT_PQ,        /* additionally require a PQ signature in the chain */
    SF_POLICY_PERMISSIVE,       /* keep TLS 1.3 + PQ-hybrid KE; allow weak certs on explicit user override */
    SF_POLICY_ALLOW_CLASSICAL_KE, /* navigability fallback: keep TLS 1.3 + full cert validation, but allow a
                                  * classical (non-PQ) key exchange so a non-PQ host does not block
                                  * navigation. The caller MUST surface the downgrade to the user (e.g. a
                                  * toast). Only the PQ-ness of the KE is relaxed; nothing else. */
    SF_POLICY_ALLOWLISTED_INSECURE /* explicit per-host user override (the allowlist): navigate a site below
                                  * Freedom's elevated standard. Accepts TLS 1.2 (min; 1.3 still preferred),
                                  * a classical KE, and weak-but-valid leaf primitives (RSA < 3072, SHA-1).
                                  * The certificate chain is STILL authenticated (transport VERIFYPEER stays
                                  * on): this relaxes crypto strength, never authenticity -- you reach the
                                  * real site over older crypto, not an impostor. Below TLS 1.2 is refused.
                                  * The caller MUST warn the user. This is the "not a dictatorship" escape
                                  * hatch: secure by default, but the user is sovereign over their own hosts. */
} sf_policy;

/* Minimal view of the verified certificate chain, used by sf_check_chain_policy.
 * Kept as plain data so the policy check is a pure, directly testable function. */
typedef struct sf_chain_info {
    const char *leaf_sig_alg; /* e.g. "ML-DSA-65", "rsaEncryption", "ecdsa-with-SHA256" */
    int         rsa_bits;     /* end-entity (leaf) RSA modulus size in bits, or 0 if leaf is not RSA */
    int         uses_sha1;    /* nonzero if any cert in the chain was signed with SHA-1 */
    int         has_pq_sig;   /* nonzero if any cert in the chain uses an ML-DSA/SLH-DSA sig */
} sf_chain_info;

/* Socket-level anonymity proxy (Privacy by Default, Principle 3). The realm router
 * (net_realm) decides which one to use per request; secure_fetch just applies it. */
typedef enum sf_proxy_type {
    SF_PROXY_NONE = 0,  /* connect directly */
    SF_PROXY_SOCKS5H,   /* SOCKS5 with REMOTE DNS (Tor): no DNS leak, resolves .onion */
    SF_PROXY_HTTP       /* HTTP proxy (I2P) */
} sf_proxy_type;

/* Longest validator/cache-control value kept (longer ones are dropped, never truncated). */
#define SF_META_MAX 256u
#define SF_RESPONSE_HEADERS_MAX 8192u

#define SF_HDR_CANCEL ((size_t)-1)   /* sf_config.hdr_cb: do not send it */

typedef enum sf_xfer_phase { SF_XFER_CONNECT = 0, SF_XFER_WAIT, SF_XFER_BODY } sf_xfer_phase;

typedef struct sf_config {
    sf_policy   policy;
    long        timeout_ms;     /* total request timeout; 0 => SF_DEFAULT_TIMEOUT_MS */
    size_t      max_body_bytes; /* hard cap on buffered response; 0 => SF_DEFAULT_MAX_BODY */
    const char *kex_groups;     /* OpenSSL group list; NULL => SF_DEFAULT_KEX_GROUPS */
    const char *user_agent;     /* User-Agent header; NULL/"" => SF_DEFAULT_USER_AGENT */
    const char *accept_language;/* Accept-Language value; NULL/"" => FP_ACCEPT_LANGUAGE_HEADER */
    sf_proxy_type proxy_type;   /* SF_PROXY_NONE => direct connection */
    const char *proxy_address;  /* "host:port" for the proxy; used iff proxy_type != NONE */
    int allow_overlay_http;     /* allow plain http:// (no TLS) -- ONLY for overlay realms
                                 * (.onion/.i2p) routed through their proxy, where the overlay
                                 * itself encrypts and authenticates. Never set for clearnet. */
    const char *username;       /* HTTP Basic Auth username (NULL/"" => no auth) */
    const char *password;       /* HTTP Basic Auth password (ignored when username is NULL/empty) */
    int         insecure;       /* skip TLS cert verification (self-signed/dev); default 0 */
    int         impersonate;    /* interim TLS-ClientHello blend for a triple-opt-in trusted host
                                 * (allow.conf AND js.conf AND impersonate.conf): drop the
                                 * X25519MLKEM768 group (the loudest JA3 tell under our Firefox UA)
                                 * and order the TLS 1.3 ciphersuites like the browser we already
                                 * present. Reduces the JA3-vs-UA mismatch; NOT byte-exact JA3 (that
                                 * is the BoringSSL helper, spec/tls_impersonate.md Fase 1). Only the
                                 * KE strength relaxes to classical, so the caller MUST use a
                                 * classical-KE-tolerant policy (impersonate hosts are on allow.conf
                                 * => SF_POLICY_ALLOWLISTED_INSECURE, which already tolerates it). */
    /* What the request is for and who asks: Accept, Sec-Fetch-*, Referer, Origin and Priority
     * follow from these (spec/req_meta.md). dest 0 = a top-level document. */
    rqm_dest    dest;
    const char *nav_from;        /* document a top-level navigation leaves (link, form, script);
                                  * NULL => the user typed it. Headers only: it is not an
                                  * initiator for the private-network guard. */
    int         nav_scripted;    /* the navigation came from script, not from a user gesture */
    int         referrer_policy; /* the initiator's Referrer Policy (rqm_rpolicy); 0 = default */
    int         share_referrer;  /* the initiator may tell ANOTHER origin where it is (a page on
                                  * allow.conf AND js.conf); 0 = it stays private */
    const char *method;          /* sent by sf_post in place of POST (PUT, PATCH, DELETE, HEAD...);
                                  * validated with rp_method_ok. NULL => POST */
    int         no_cookies;      /* send no cookie of the session and keep none (extensions) */
    const char *extra_headers;   /* page-set XHR/fetch headers, ALREADY filtered by
                                  * rp_sanitize_request_headers ("Name: value\n" lines); they replace the
                                  * default Accept / Content-Type of the same name. NULL => none. */
    /* Changes the installed extensions make to the headers (spec/dnr.md 2b): called for EACH hop, on
     * the transfer's thread, with its URL, method and the header lines about to leave ("Name: value\n",
     * the session's Cookie included); writes a header_ops block and returns its length (0 = none), or
     * SF_HDR_CANCEL to stop the request (SF_ERR_CANCELLED). NULL => none. */
    void *hdr_ctx;
    size_t (*hdr_cb)(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);
    /* Whether a redirect may be followed (spec/web_request.md): called on the transfer's thread before
     * anything is asked of `to`, with the method it would be asked with and the 3xx that sent it (code and
     * raw header lines; 0 and NULL for a permanent redirect remembered from before). Nonzero stops the
     * request with SF_ERR_CANCELLED. NULL => every redirect is followed. */
    void *hop_ctx;
    int (*hop_cb)(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);
    int doh;                     /* names are looked up over https (SF_DOH_URL) unless a proxy resolves them; a
                                  * failure there fails the request, never the system's resolver */
    const char *referrer_url;    /* document that asks for a subresource; also the initiator of the
                                  * private-network guard. NULL => top-level navigation */
    int opaque;                  /* referrer_url has no origin of its own (a sandboxed frame): spec/cookie.md 5 */
    int apart;                   /* a page of another site stands between referrer_url and top_url */
    const char *top_url;         /* the page in the address bar: cookies and remembered redirects are of its site
                                  * (spec/cookie.md 4). NULL => referrer_url, and without one the URL itself */
    const char *origin;          /* an extension asks: this Origin, as it is, on every request;
                                  * NULL => what the initiator implies (rqm_origin) */
    const char *redirect_from;   /* URL of the hop whose redirect led here; set by the
                                  * redirect followers, NULL on a first request. It is
                                  * the initiator for the private-network guard: a
                                  * redirect is remote content, not the user. */
    /* Streaming progress: called ~1/sec during download with the accumulated body so
     * far, allowing the caller to progressively render before the full response arrives.
     * The callback runs on the curl transfer thread (same thread as sf_get), so data
     * must be copied to thread-safe storage. NULL/0 => no callback. */
    void *progress_ctx;       /* userdata for progress_cb */
    void (*progress_cb)(const uint8_t *body, size_t body_len, void *ctx);
    /* Cancellation (the user pressed Stop): polled from the transfer thread while the
     * request runs, including during connect/TLS; nonzero aborts it with
     * SF_ERR_CANCELLED and no further redirect hop is made. NULL => never cancelled. */
    void *cancel_ctx;
    int (*cancel_cb)(void *ctx);
    /* What the transfer is doing (spec/load_status.md), on its thread: for every hop, connecting, then
     * waiting for an answer, then body bytes received so far of total (<= 0: not announced). */
    void *phase_ctx;
    void (*phase_cb)(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total);
    /* Byte-range request (HTTP Range: header). range_start >= 0 enables it;
     * range_end >= range_start specifies an inclusive end, or -1 for open-ended. */
    int64_t range_start;
    int64_t range_end;
    /* Conditional GET for the HTTP cache (spec/http_cache.md). Plain GET only; a value with a
     * CR or LF is ignored (header injection). NULL => unconditional. */
    const char *if_none_match;
    const char *if_modified_since;
} sf_config;

typedef struct sf_response {
    sf_status status;
    long      http_code;
    char     *tls_version;      /* owned; e.g. "TLSv1.3"; may be NULL */
    char     *negotiated_group; /* owned; e.g. "X25519MLKEM768"; may be NULL */
    uint8_t  *body;             /* owned; NUL-terminated for convenience; may be NULL */
    size_t    body_len;         /* bytes in body excluding the trailing NUL */
    char     *location;         /* owned; raw Location header value, or NULL if absent */
    char     *final_url;        /* owned; the absolute https URL that produced this body
                                 * (the last hop after sf_get_follow's redirects, or the
                                 * requested URL for sf_get); NULL if unset. The correct
                                 * base for resolving the document's relative references. */
    char     *content_type;     /* owned; the response Content-Type (e.g. "text/html;
                                 * charset=utf-8"), or NULL if the server omitted it. Used
                                 * to decide render-vs-download; never trusted to execute. */
    /* Cache validators/freshness of the response (value copies, "" = absent). */
    char      etag[SF_META_MAX];
    char      last_modified[SF_META_MAX];
    char      cache_control[SF_META_MAX];
    char      expires[SF_META_MAX];
    char      date[SF_META_MAX];
    char     *headers;          /* owned; the final response's header lines ("name: value\n"), minus
                                 * the status line and any Set-Cookie (HttpOnly/session state never
                                 * reaches page script), capped at SF_RESPONSE_HEADERS_MAX; NULL if
                                 * none. What XHR.getAllResponseHeaders / Response.headers expose. */
    char     *content_disposition; /* owned; the raw Content-Disposition header value, or
                                 * NULL if absent. Hostile input (its filename is sanitized
                                 * fail-closed before any disk use; see download.h). */
    int       request_sent;     /* nonzero once the request was handed to the connection (set on
                                 * failures too): what decides whether a POST may be resent */
} sf_response;

/* PQ-hybrid is preferred (listed first); classical groups are also offered so a
 * non-PQ host completes the TLS 1.3 handshake and yields a clean SF_ERR_KEM_NOT_PQ
 * under the strict policy (instead of an opaque handshake failure) — which lets the
 * orchestrator offer the classical-KE navigability fallback. Offering a classical
 * group never weakens the strict policy: a classical *negotiated* group is still
 * rejected by sf_check_group_is_pq. */
#define SF_DEFAULT_KEX_GROUPS  "X25519MLKEM768:X25519:secp256r1:secp384r1"
/* Interim impersonation ClientHello shaping (OpenSSL, Hito TLS Fase 3). A classical
 * profile consistent with FP_USER_AGENT (Firefox): it DROPS X25519MLKEM768 (almost no
 * shipping Firefox of our advertised version offers MLKEM, so offering it under that UA
 * is the single loudest TLS tell) and orders the TLS 1.3 ciphersuites Firefox-style
 * (AES-128-GCM, CHACHA20, AES-256-GCM). A Chrome ClientHello under a Firefox UA would be
 * a NEW mismatch, so the interim matches the identity we already send; byte-exact Chrome
 * JA3 is the BoringSSL helper (spec/tls_impersonate.md). Groups mirror Firefox 128's
 * supported_groups order. */
#define SF_IMPERSONATE_KEX_GROUPS    "X25519:secp256r1:secp384r1:secp521r1:ffdhe2048:ffdhe3072"
#define SF_IMPERSONATE_TLS13_CIPHERS "TLS_AES_128_GCM_SHA256:TLS_CHACHA20_POLY1305_SHA256:TLS_AES_256_GCM_SHA384"
/* Firefox 128 TLS 1.2 ciphersuite list (OpenSSL names, in wire order). OpenSSL's
 * default advertises ~80 TLS 1.2 suites; Firefox advertises ~14, so restricting the
 * list is the single biggest shrink of the JA3/JA4 cipher field toward the browser. */
#define SF_IMPERSONATE_TLS12_CIPHERS \
    "ECDHE-ECDSA-AES128-GCM-SHA256:ECDHE-RSA-AES128-GCM-SHA256:" \
    "ECDHE-ECDSA-CHACHA20-POLY1305:ECDHE-RSA-CHACHA20-POLY1305:" \
    "ECDHE-ECDSA-AES256-GCM-SHA384:ECDHE-RSA-AES256-GCM-SHA384:" \
    "ECDHE-ECDSA-AES256-SHA:ECDHE-ECDSA-AES128-SHA:ECDHE-RSA-AES128-SHA:" \
    "ECDHE-RSA-AES256-SHA:AES128-GCM-SHA256:AES256-GCM-SHA384:AES128-SHA:AES256-SHA"
/* The default User-Agent IS the anti-fingerprinting identity (FP_USER_AGENT): it
 * must match navigator.userAgent exactly and must not advertise "Freedom" (that is
 * a unique fingerprint and a bot signal that breaks sites like Google). Demoting
 * the old "Freedom/0.1" to merely a brand string was deliberate; never reintroduce
 * a product name here. The user can still override per session in the menu. */
#define SF_DEFAULT_USER_AGENT  FP_USER_AGENT
#define SF_DEFAULT_MAX_BODY    ((size_t)(16u * 1024u * 1024u))
#define SF_DEFAULT_TIMEOUT_MS  30000L

/*
 * Connect deadline, and the shorter total budget a SUBRESOURCE gets.
 *
 * These exist because a page is not one fetch. A document that names twenty
 * stylesheets, scripts and images pays the timeout of every one of them, and
 * with only a 30 s total timeout and NO connect deadline at all, a single
 * blackholed host burned the whole 30 s inside the TCP/TLS handshake -- twenty
 * of those is a page that takes minutes to appear. Measured on a real site:
 * 1.5 s with no subresources, 32 s with author CSS, past 400 s with images.
 *
 * SF_CONNECT_TIMEOUT_MS bounds only the handshake: a peer that has not
 * completed one in this long is not about to. It is deliberately generous
 * enough for a slow mobile link plus a Tor/I2P hop, which is why it is not
 * one or two seconds.
 *
 * SF_SUBRESOURCE_TIMEOUT_MS is the total budget for a stylesheet, script or
 * image. A subresource is optional by construction -- the page renders without
 * it -- so waiting the document's full budget for one trades a guaranteed
 * delay for a possible improvement. The document itself keeps
 * SF_DEFAULT_TIMEOUT_MS: there is nothing to show without it.
 */
#define SF_CONNECT_TIMEOUT_MS      8000L
#define SF_SUBRESOURCE_TIMEOUT_MS  8000L
#define SF_DEFAULT_MAX_REDIRECTS 10
/* The resolver of sf_config.doh, by address: finding it asks nobody. Used only when the user turns it on. */
#define SF_DOH_URL "https://9.9.9.9/dns-query"

#define SF_MAX_URL             8192u  /* hard cap for any single URL we will act on (matches URL_MAX_LEN; modern bundler URLs exceed 2 KiB) */

/* Initialises process-global transport state (libcurl/OpenSSL) once, from the main
 * thread, before any concurrent sf_get/sf_post. libcurl's implicit init on first use
 * is NOT thread-safe, so an orchestrator that fetches from worker threads MUST call
 * this first. Idempotent; safe to call more than once. A single-threaded caller need
 * not call it. There is intentionally no cleanup: it would race in-flight fetches at
 * shutdown, and the OS reclaims everything on exit. */
void sf_global_init(void);

/* --- ephemeral session cookie jar (in-memory, never persisted) --- */

/* One jar per site in the address bar (spec/cookie.md 4). top: the URL of that page; NULL = url is it. */

/* The Cookie header url's request carries, HttpOnly ones included: for the extensions, never a page. */
size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz);

/* document.cookie on the document at url (spec/cookie.md): set != NULL applies that assignment
 * first. What a script may read afterwards, malloc'd; NULL when url has no cookies at all. Only for
 * a trusted page (the caller gates). Safe from any thread. */
char *sf_document_cookie(const char *url, const char *top, const char *set);

/* Puts one jar line (cookie.h ck_parse_line) into the jar its own site has when visited. */
int sf_cookie_store(const char *line);

/* Returns a configuration with the secure defaults applied. */
sf_config sf_config_default(void);

/* Returns ua when it is a non-empty string, else SF_DEFAULT_USER_AGENT. Pure: the
 * single place that resolves the effective User-Agent, so the orchestrator never
 * sends an empty header and the default lives in one tested spot. */
const char *sf_user_agent_or_default(const char *ua);

/* As sf_user_agent_or_default for Accept-Language. Both refuse a value holding a control byte
 * (a CR/LF would split the request): the default is sent instead, never the tainted string. */
const char *sf_accept_language_or_default(const char *lang);

/* The interim impersonation ClientHello strings (pure; single source of truth so the
 * shaping is unit-testable without a live handshake). Both are classical (no MLKEM). */
const char *sf_impersonate_kex_groups(void);
const char *sf_impersonate_tls13_ciphers(void);

/* --- Pure validators (no I/O): the primary unit-test surface. --- */

/* SF_OK only for an absolute "https://host..." URL. */
sf_status sf_validate_url(const char *url);

/* SF_OK only for exactly "TLSv1.3". */
sf_status sf_check_tls_version(const char *negotiated_version);

/* SF_OK only for a PQ-hybrid group (classical KEM + ML-KEM).
 * Pure-classical and pure-PQ groups are rejected with SF_ERR_KEM_NOT_PQ. */
sf_status sf_check_group_is_pq(const char *negotiated_group);

/* Applies weak-primitive rejection in every policy; under SF_POLICY_STRICT_PQ
 * additionally requires has_pq_sig. */
sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy);

/* Enforces the full connection policy in order: TLS version, then KE group, then
 * certificate chain. Under SF_POLICY_ALLOW_CLASSICAL_KE the KE-group PQ check is
 * skipped (a classical key exchange is accepted); every other check, including the
 * full certificate-chain validation, still applies. Fails closed: a NULL chain
 * (could not be inspected) yields SF_ERR_INTERNAL rather than trusting the
 * connection. This is the exact glue sf_get applies to the negotiated state,
 * exposed as a pure function for testing. */
sf_status sf_enforce_policy(const char *tls_version, const char *group,
                            const sf_chain_info *chain, sf_policy policy);

/* --- Pure redirect logic (no I/O). --- */

/* Nonzero only for HTTP redirect status codes (301, 302, 303, 307, 308). */
int sf_is_redirect_code(long http_code);

/* The URL a fetched document belongs to: where it finally came from, with the requested fragment when
 * that URL has none. Its origin, its permissions and its location are this URL's, never the requested
 * one's (a redirect on a trusted host would lend its identity to any site). 1 = redirected, 0 = the
 * requested document, -1 = unknown or does not fit (*out is ""): the caller must refuse it. Pure. */
int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap);

/* Extracts the value of a "Location:" header line into out (NUL-terminated).
 * The header name is matched case-insensitively; leading whitespace and a
 * trailing CR/LF are stripped. SF_OK only when the line is a Location header
 * with a non-empty value that fits in out; otherwise SF_ERR_INVALID_URL. */
sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz);

/* Generic header-line reader for the cache validators: when header_line is `name:` (matched
 * case-insensitively, name without the colon) copies the trimmed value to out and returns 1;
 * 0 for another header, an empty value, or one that does not fit. No I/O. */
int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz);

/* Resolves a redirect target against base_url, always yielding an absolute
 * https URL in out or failing closed. Rejects downgrade to http:// and any
 * non-https scheme. The result is validated with sf_validate_url before return. */
sf_status sf_resolve_redirect(const char *base_url, const char *location,
                              char *out, size_t outsz);

/* --- Orchestrator (I/O). --- */

/* Performs an HTTPS GET under the given policy.
 * cfg == NULL is treated as sf_config_default().
 * url == NULL or out == NULL => SF_ERR_NULL_ARG (no allocation).
 * On SF_OK, *out is populated and must be released with sf_response_free.
 * On failure, out->status carries the reason and no body is allocated. */
sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out);

/* --- WebSocket (spec/secure_fetch.md 6quater): trusted-side only --- */

#define SF_WS_MAX_MESSAGE ((size_t)(1u * 1024u * 1024u)) /* per-message cap (anti-DoS) */

typedef struct sf_ws sf_ws;

/* Pure: SF_OK only for a wss:// URL whose https:// twin passes sf_validate_url.
 * ws:// (plaintext) and every other scheme => SF_ERR_INVALID_URL. NULL => SF_ERR_NULL_ARG. */
sf_status sf_ws_url_check(const char *url);

/* Opens a WebSocket through the SAME handle setup as sf_get (TLS floor, PQ groups,
 * peer verification, realm proxy, identity headers), then enforces the full
 * TLS/PQ/chain policy on the upgraded connection before returning it. On failure
 * nothing is returned and the connection is closed. */
sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out);

/* Sends one whole message (text unless binary). SF_ERR_NETWORK on a broken link. */
sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary);

/* Non-blocking: reads one frame chunk into buf. *got == 0 when nothing is pending.
 * *flags receives CURLWS_* bits (text/binary/close/cont); *left (optional) the bytes
 * of the current frame still to come, so a caller knows when a message is complete
 * (left == 0 and no CURLWS_CONT). A message growing past SF_WS_MAX_MESSAGE fails with
 * SF_ERR_TOO_LARGE. */
sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left);

/* The connection's socket for poll(), or -1. */
int sf_ws_fd(const sf_ws *ws);

/* Sends a close frame when possible and frees the connection. NULL is a no-op. */
void sf_ws_close(sf_ws *ws);

/* Like sf_get, but transparently follows HTTP redirects up to max_redirects
 * hops. Every hop is a fresh sf_get, so the full TLS/PQ/chain policy is enforced
 * on each connection (Zero Trust). Each target is re-validated and a downgrade
 * to http:// is refused. Exceeding max_redirects => SF_ERR_TOO_MANY_REDIRECTS.
 * On SF_OK, *out is the final response and must be released with
 * sf_response_free. max_redirects < 0 is treated as 0 (do not follow). */
sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,
                        int max_redirects);

/* Performs an HTTPS POST under the given policy, sending body (body_len bytes)
 * with the given Content-Type. Enforces the exact same TLS/PQ/chain policy as
 * sf_get (Zero Trust): an insecure POST is not representable. Does not follow
 * redirects (the caller inspects out->http_code / out->location and decides).
 * cfg == NULL => sf_config_default(). url == NULL / out == NULL => SF_ERR_NULL_ARG.
 * body may be NULL only when body_len == 0. content_type == NULL =>
 * application/x-www-form-urlencoded. On SF_OK, *out must be released with
 * sf_response_free. */
sf_status sf_post(const char *url, const sf_config *cfg,
                  const void *body, size_t body_len, const char *content_type,
                  sf_response *out);

/* Idempotent; safe on a zero-initialised struct and safe to call twice. */
void sf_response_free(sf_response *resp);

/* Navigability ladder shared by every trusted-side fetcher (GUI and headless), so one
 * page never loads differently depending on the front end. Order of decreasing security:
 *   1) SF_ERR_KEM_NOT_PQ -> retry with SF_POLICY_ALLOW_CLASSICAL_KE (every host);
 *   2) still failing and `allowlisted` -> SF_POLICY_ALLOWLISTED_INSECURE (strength is
 *      relaxed, the certificate is still verified).
 * A failure outside the ladder stays fatal (fail closed). */
enum { SF_DOWNGRADE_NONE = 0, SF_DOWNGRADE_CLASSICAL_KE = 1, SF_DOWNGRADE_ALLOWLISTED = 2 };

/* Pure: the policy to retry with after `failed` under `tried`, or 0 when the ladder
 * is exhausted (*next untouched). `allowlisted` enables the sovereignty rung. */
int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next);

/* Pure: 1 when a failed attempt may be sent again. An idempotent request (GET) always may; a
 * POST only if it never left (request_sent 0): resending one that the server may already have
 * acted on spends a single-use token twice (a reCAPTCHA answer, a payment). */
int sf_may_resend(int idempotent, int request_sent);

/* cfg->policy is restored before returning; *downgraded (may be NULL) names the rung. */
sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,
                                  int *downgraded, int allowlisted);
sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,
                            size_t body_len, const char *content_type, sf_response *out,
                            int *downgraded, int allowlisted);

/* An XHR/fetch request of any method (spec/secure_fetch.md "Metodos"). GET is
 * sf_get_follow_navigable; any other follows redirects as Fetch 4.4 says (303, and 301/302 for
 * POST, go on as GET without the body; the rest repeat method and body, as the server asked).
 * A hop to another origin loses Authorization and the Basic credentials. A method that is not
 * allowed is refused before any I/O. */
sf_status sf_request_navigable(const char *url, sf_config *cfg, const char *method,
                               const void *body, size_t body_len, sf_response *out,
                               int *downgraded, int allowlisted);

/* Permanent-redirect memory: a 301/308 seen by sf_get_follow is remembered in RAM
 * for a day, so the same URL is not asked twice. Remembering changes
 * WHEN a redirect is learned, never what policy the target is fetched under. sf_get_follow's `from` is
 * "<site in the address bar>|<url>": a redirect one site taught is not told to another (spec/cookie.md 4). */
int  sf_rcache_put(const char *from, const char *to, time_t now);
int  sf_rcache_get(const char *from, time_t now, char *out, size_t cap); /* 1 on hit */
void sf_rcache_clear(void);

/* Optional persistent backing (spec/http_cache.md "Memoria de redirecciones"): `save` is told of
 * every permanent redirect remembered, `load` is asked on a RAM miss. The backing decides its
 * own TTL; what it returns is a destination to REQUEST AGAIN under the full policy, nothing
 * more. NULL/NULL detaches. Callbacks run outside the cache lock and may be called from any
 * fetching thread. */
typedef int (*sf_rcache_load_fn)(void *ctx, const char *from, time_t now, char *out, size_t cap);
typedef void (*sf_rcache_save_fn)(void *ctx, const char *from, const char *to, time_t now);
void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx);

#endif /* FREEDOM_SECURE_FETCH_H */
