/* cert_status -- see include/cert_status.h and spec/cert_status.md. */
#include "cert_status.h"

#include <stdint.h>
#include <openssl/crypto.h>
#include <openssl/err.h>
#include <openssl/ocsp.h>
#include <openssl/x509v3.h>

#define CST_SKEW_S 300          /* clocks disagree a little */
#define CST_FEATURE_STATUS 5    /* TLS extension number of status_request (RFC 7633) */

/* 1 when the answer is about leaf, whatever digest the responder chose for the identifier. */
static int about_leaf(OCSP_SINGLERESP *one, const X509 *leaf, const X509 *issuer) {
    const OCSP_CERTID *id = OCSP_SINGLERESP_get0_id(one);
    ASN1_OBJECT *alg = NULL;
    if (id == NULL || OCSP_id_get0_info(NULL, &alg, NULL, NULL, (OCSP_CERTID *)id) != 1) return 0;
    const EVP_MD *md = EVP_get_digestbyobj(alg);
    if (md == NULL) return 0;
    OCSP_CERTID *want = OCSP_cert_to_id(md, leaf, issuer);
    int same = (want != NULL && OCSP_id_cmp(want, id) == 0);
    OCSP_CERTID_free(want);
    return same;
}

/* A revocation holds for ever once made; a clean bill only between its two dates. */
static cst_verdict judge_one(OCSP_SINGLERESP *one, time_t now) {
    ASN1_GENERALIZEDTIME *from = NULL, *to = NULL;
    int status = OCSP_single_get0_status(one, NULL, NULL, &from, &to);
    time_t late = now + CST_SKEW_S, early = now - CST_SKEW_S;
    if (from == NULL || X509_cmp_time(from, &late) >= 0) return CST_INVALID;
    if (status == V_OCSP_CERTSTATUS_REVOKED) return CST_REVOKED;
    if (status != V_OCSP_CERTSTATUS_GOOD) return CST_INVALID;
    return (to != NULL && X509_cmp_time(to, &early) > 0) ? CST_GOOD : CST_INVALID;
}

/* The worst signed answer about leaf. */
static cst_verdict judge_basic(OCSP_BASICRESP *bs, const X509 *leaf, const X509 *issuer, time_t now) {
    cst_verdict v = CST_INVALID;
    for (int i = 0, n = OCSP_resp_count(bs); i < n; ++i) {
        OCSP_SINGLERESP *one = OCSP_resp_get0(bs, i);
        if (one == NULL || !about_leaf(one, leaf, issuer)) continue;
        cst_verdict o = judge_one(one, now);
        if (o == CST_REVOKED) return o;
        if (o == CST_GOOD) v = o;
    }
    return v;
}

cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain,
                      X509_STORE *store, time_t now) {
    if (der == NULL || n == 0) return CST_NONE;
    if (n > CST_MAX_BYTES || leaf == NULL || chain == NULL || store == NULL) return CST_INVALID;
    X509 *issuer = (sk_X509_num(chain) > 1) ? sk_X509_value(chain, 1) : NULL;
    if (issuer == NULL) return CST_INVALID;

    cst_verdict v = CST_INVALID;
    const unsigned char *p = der;
    ERR_set_mark();
    OCSP_RESPONSE *resp = d2i_OCSP_RESPONSE(NULL, &p, (long)n);
    if (resp != NULL && p == der + n
        && OCSP_response_status(resp) == OCSP_RESPONSE_STATUS_SUCCESSFUL) {
        OCSP_BASICRESP *bs = OCSP_response_get1_basic(resp);
        if (bs != NULL && OCSP_basic_verify(bs, chain, store, 0) == 1)
            v = judge_basic(bs, leaf, issuer, now);
        OCSP_BASICRESP_free(bs);
    }
    OCSP_RESPONSE_free(resp);
    ERR_pop_to_mark();      /* a bad staple must not read as a TLS failure later */
    return v;
}

int cst_must_staple(const X509 *leaf) {
    if (leaf == NULL) return 0;
    TLS_FEATURE *f = (TLS_FEATURE *)X509_get_ext_d2i(leaf, NID_tlsfeature, NULL, NULL);
    int must = 0;
    for (int i = 0; i < sk_ASN1_INTEGER_num(f); ++i)
        if (ASN1_INTEGER_get(sk_ASN1_INTEGER_value(f, i)) == CST_FEATURE_STATUS) must = 1;
    TLS_FEATURE_free(f);
    return must;
}

int cst_refuses(cst_verdict v, int must_staple) {
    return v == CST_REVOKED || (must_staple && v != CST_GOOD);
}

/* Where a context keeps its list. Written once per process. */
static int g_slot = -1;
static void make_slot(void) { g_slot = SSL_CTX_get_ex_new_index(0, NULL, NULL, NULL, NULL); }
static int list_slot(void) {
    static CRYPTO_ONCE once = CRYPTO_ONCE_STATIC_INIT;
    return CRYPTO_THREAD_run_once(&once, make_slot) == 1 ? g_slot : -1;
}

/* Every receipt the server gave: certificate, connection and staple. OpenSSL 3.6 answers NULL when
 * the staple holds none, which is the usual case; the staple was judged already, so drop it. */
static const STACK_OF(SCT) *receipts(SSL *ssl) {
    const STACK_OF(SCT) *l = SSL_get0_peer_scts(ssl);
    if (l != NULL) return l;
    SSL_set_tlsext_status_ocsp_resp(ssl, NULL, 0);
    return SSL_get0_peer_scts(ssl);
}

/* 1 when a public authority's certificate lacks its receipts. A chain of one is a certificate the
 * user trusts by itself: no authority vouched for it. */
static int hidden(SSL *ssl, X509 *leaf, STACK_OF(X509) *chain) {
    int n = chain != NULL ? sk_X509_num(chain) : 0, slot = list_slot();
    if (n == 1) return 0;
    const clg_list *logs = slot >= 0 ? (const clg_list *)SSL_CTX_get_ex_data(SSL_get_SSL_CTX(ssl), slot) : NULL;
    if (n < 2 || logs == NULL) return 1;
    return clg_judge(leaf, sk_X509_value(chain, 1), sk_X509_value(chain, n - 1), receipts(ssl), logs,
                     time(NULL)) == CLG_HIDDEN;
}

/* OpenSSL calls it after the chain verified, before the request can leave. 1 = go on. */
static int on_status(SSL *ssl, void *arg) {
    cst_refusal *refused = (cst_refusal *)arg, why = CST_ADMITTED;
    if (SSL_session_reused(ssl)) return 1;
    X509 *leaf = SSL_get0_peer_certificate(ssl);
    const unsigned char *der = NULL;
    long n = SSL_get_tlsext_status_ocsp_resp(ssl, &der);
    STACK_OF(X509) *chain = SSL_get0_verified_chain(ssl);
    cst_verdict v = cst_judge(der, n > 0 ? (size_t)n : 0, leaf, chain,
                              SSL_CTX_get_cert_store(SSL_get_SSL_CTX(ssl)), time(NULL));
    if (cst_refuses(v, cst_must_staple(leaf))) why = (v == CST_REVOKED) ? CST_BY_AUTHORITY : CST_NO_STAPLE;
    else if (hidden(ssl, leaf, chain)) why = CST_NOT_PUBLIC;
    if (why != CST_ADMITTED && refused != NULL) *refused = why;
    return why == CST_ADMITTED;
}

void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused) {
    if (ctx == NULL) return;
    int slot = list_slot();
    if (slot >= 0) SSL_CTX_set_ex_data(ctx, slot, (void *)(uintptr_t)logs);
    SSL_CTX_set_tlsext_status_cb(ctx, on_status);
    SSL_CTX_set_tlsext_status_arg(ctx, refused);
}
