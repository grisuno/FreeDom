#ifndef FREEDOM_WIRE_TLS_H
#define FREEDOM_WIRE_TLS_H
#ifdef __cplusplus
#error "Freedom is pure C11"
#endif

/* OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's
 * ClientHello. Trusted side only (the parent's fetcher). */

typedef struct {
    const char *groups; /* NULL => Firefox's (WID_GROUPS); else a caller's own list (tests) */
    int  strict_pq;  /* SF_POLICY_STRICT_PQ: also announce the ML-DSA signature algorithms */
    int  no_dc;      /* retry after a served delegated credential: do not announce ext 34 */
    int *dc_seen;    /* set to 1 when the server served one (the handshake is then aborted).
                      * Must outlive the handshake; never read after it. NULL => not reported. */
} wtl_opts;

/* Applies the profile to an SSL_CTX (void * so callers need no OpenSSL header). 1 on success;
 * 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */
int wtl_apply(void *ssl_ctx, const wtl_opts *opts);

#endif
