/* Firefox 153's ClientHello on an OpenSSL SSL_CTX (spec/wire_identity.md section 2.1). */
#include "wire_tls.h"
#include "wire_identity.h"

#include <openssl/crypto.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <string.h>

static int add_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char **out,
                   size_t *outlen, X509 *x, size_t chainidx, int *al, void *arg) {
    (void)s; (void)x; (void)chainidx; (void)al; (void)arg;
    if (context != SSL_EXT_CLIENT_HELLO) return 0;     /* only ever in our ClientHello */
    if (type == WID_EXT_RECORD_SIZE_LIMIT) {
        static const unsigned char rsl[2] = { WID_RSL_VALUE >> 8, WID_RSL_VALUE & 0xffu };
        *out = rsl;
        *outlen = sizeof rsl;
        return 1;
    }
    if (type == WID_EXT_DELEGATED_CRED) {
        *out = wid_dc_body;
        *outlen = WID_DC_LEN;
        return 1;
    }
    if (type == WID_EXT_ECH) {
        unsigned char rnd[WID_ECH_RANDOM];
        unsigned char *buf = OPENSSL_malloc(WID_ECH_LEN);
        if (buf == NULL || RAND_bytes(rnd, (int)sizeof rnd) != 1
            || wid_ech_grease(rnd, sizeof rnd, buf, WID_ECH_LEN) != WID_ECH_LEN) {
            OPENSSL_free(buf);
            return 0;                                    /* GREASE is optional: just omit it */
        }
        *out = buf;
        *outlen = WID_ECH_LEN;
        return 1;
    }
    return 0;
}

static void free_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *out,
                     void *arg) {
    (void)s; (void)context; (void)arg;
    if (type == WID_EXT_ECH) OPENSSL_free((void *)out);
}

static int parse_ext(SSL *s, unsigned int type, unsigned int context, const unsigned char *in,
                     size_t inlen, X509 *x, size_t chainidx, int *al, void *arg) {
    (void)x; (void)chainidx; (void)context;
    if (type == WID_EXT_RECORD_SIZE_LIMIT) {
        unsigned frag = 0;
        if (!wid_rsl_parse(in, inlen, &frag) || !SSL_set_max_send_fragment(s, frag)) {
            *al = SSL_AD_ILLEGAL_PARAMETER;
            return 0;
        }
        return 1;
    }
    if (type == WID_EXT_DELEGATED_CRED) {
        /* OpenSSL cannot verify a delegated credential, so the CertificateVerify that follows
         * would be checked against the wrong key: abort and let the caller retry without it. */
        int *seen = (int *)arg;
        if (seen != NULL) *seen = 1;
        *al = SSL_AD_UNSUPPORTED_CERTIFICATE;
        return 0;
    }
    return 1;   /* ECH retry_configs: a GREASE client ignores them (RFC 9849 section 6.2) */
}

int wtl_apply(void *ssl_ctx, const wtl_opts *opts) {
    SSL_CTX *ctx = (SSL_CTX *)ssl_ctx;
    if (ctx == NULL || opts == NULL) return 0;
    SSL_CTX_clear_options(ctx, SSL_OP_TLSEXT_PADDING | SSL_OP_NO_TICKET);
    SSL_CTX_set_options(ctx, SSL_OP_NO_ENCRYPT_THEN_MAC);
    SSL_CTX_set_post_handshake_auth(ctx, 0);
    const char *sig = opts->strict_pq ? WID_SIGALGS_PQ WID_SIGALGS : WID_SIGALGS;
    if (SSL_CTX_set1_groups_list(ctx, opts->groups != NULL ? opts->groups : WID_GROUPS) != 1
        || SSL_CTX_set_ciphersuites(ctx, WID_TLS13_CIPHERS) != 1
        || SSL_CTX_set_cipher_list(ctx, WID_TLS12_CIPHERS) != 1
        || SSL_CTX_set1_sigalgs_list(ctx, sig) != 1
        || SSL_CTX_set_tlsext_status_type(ctx, TLSEXT_STATUSTYPE_ocsp) != 1
        || SSL_CTX_enable_ct(ctx, SSL_CT_VALIDATION_PERMISSIVE) != 1)
        return 0;
    const unsigned int ee = SSL_EXT_CLIENT_HELLO | SSL_EXT_TLS1_2_SERVER_HELLO
                          | SSL_EXT_TLS1_3_ENCRYPTED_EXTENSIONS;
    if (SSL_CTX_add_custom_ext(ctx, WID_EXT_RECORD_SIZE_LIMIT, ee, add_ext, free_ext, NULL,
                               parse_ext, NULL) != 1)
        return 0;
    if (!opts->no_dc
        && SSL_CTX_add_custom_ext(ctx, WID_EXT_DELEGATED_CRED,
                                  SSL_EXT_CLIENT_HELLO | SSL_EXT_TLS1_3_CERTIFICATE, add_ext,
                                  free_ext, NULL, parse_ext, opts->dc_seen) != 1)
        return 0;
    if (SSL_CTX_add_custom_ext(ctx, WID_EXT_ECH,
                               SSL_EXT_CLIENT_HELLO | SSL_EXT_TLS1_3_ENCRYPTED_EXTENSIONS
                               | SSL_EXT_TLS1_3_HELLO_RETRY_REQUEST,
                               add_ext, free_ext, NULL, parse_ext, NULL) != 1)
        return 0;
    return 1;
}
