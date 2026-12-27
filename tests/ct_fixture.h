#ifndef FREEDOM_CT_FIXTURE_H
#define FREEDOM_CT_FIXTURE_H
/* Receipts of invented public logs for the tests of cert_log and cert_status. Include after cmocka. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/x509v3.h>
#include "cert_log.h"

static void ct_key_id(X509 *c, unsigned char out[32]) {
    unsigned char *der = NULL;
    int n = i2d_X509_PUBKEY(X509_get_X509_PUBKEY(c), &der);
    SHA256(der, (size_t)n, out);
    OPENSSL_free(der);
}

static size_t ct_put(unsigned char *p, uint64_t v, int bytes) {
    for (int i = 0; i < bytes; ++i) p[i] = (unsigned char)(v >> (8 * (bytes - 1 - i)));
    return (size_t)bytes;
}

/* The receipt a log (key, id) gives for `leaf` as RFC 6962 section 3.2 signs it. */
static SCT *ct_receipt(EVP_PKEY *key, const unsigned char id[32], X509 *leaf, X509 *issuer, int embedded,
                       uint64_t when_s, int leaf_index) {
    static const unsigned char idx[8] = { 0, 0, 5, 0, 0, 0, 0, 9 };
    uint64_t when = when_s * 1000u;
    size_t xn = leaf_index ? sizeof idx : 0, n = 0;
    unsigned char *der = NULL;
    int dn = embedded ? i2d_re_X509_tbs(leaf, &der) : i2d_X509(leaf, &der);
    unsigned char *m = (unsigned char *)malloc((size_t)dn + 128);
    n += ct_put(m + n, 0, 1); n += ct_put(m + n, 0, 1); n += ct_put(m + n, when, 8);
    n += ct_put(m + n, embedded ? 1 : 0, 2);
    if (embedded) { ct_key_id(issuer, m + n); n += 32; }
    n += ct_put(m + n, (uint64_t)dn, 3);
    memcpy(m + n, der, (size_t)dn); n += (size_t)dn;
    n += ct_put(m + n, xn, 2);
    memcpy(m + n, idx, xn); n += xn;
    unsigned char sig[128]; size_t sn = sizeof sig;
    EVP_MD_CTX *c = EVP_MD_CTX_new();
    assert_int_equal(EVP_DigestSignInit(c, NULL, EVP_sha256(), NULL, key), 1);
    assert_int_equal(EVP_DigestSign(c, sig, &sn, m, n), 1);
    EVP_MD_CTX_free(c); free(m); OPENSSL_free(der);
    SCT *s = SCT_new();
    assert_int_equal(SCT_set_version(s, SCT_VERSION_V1), 1);
    assert_int_equal(SCT_set1_log_id(s, id, 32), 1);
    SCT_set_timestamp(s, when);
    assert_int_equal(SCT_set1_extensions(s, idx, xn), 1);
    assert_int_equal(SCT_set_signature_nid(s, NID_ecdsa_with_SHA256), 1);
    assert_int_equal(SCT_set1_signature(s, sig, sn), 1);
    assert_int_equal(SCT_set_source(s, embedded ? SCT_SOURCE_X509V3_EXTENSION : SCT_SOURCE_TLS_EXTENSION), 1);
    return s;
}

/* Puts the receipts inside the certificate, as an authority does, and signs it again. */
static void ct_embed(X509 *leaf, EVP_PKEY *issuer, STACK_OF(SCT) *l) {
    assert_int_equal(X509_add1_ext_i2d(leaf, NID_ct_precert_scts, l, 0, 0), 1);
    assert_true(X509_sign(leaf, issuer, EVP_sha256()) > 0);
}

#endif /* FREEDOM_CT_FIXTURE_H */
