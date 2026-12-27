/* Stapled OCSP bytes come from the server: no crash, no leak, and without the authority's key no
 * input may read as good or revoked (spec/cert_status.md). Seeds itself with a signed answer. */
#include "cert_status.h"
#include <openssl/ocsp.h>
#include <openssl/x509v3.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static X509 *g_leaf;
static STACK_OF(X509) *g_chain;
static X509_STORE *g_store;
static unsigned char *g_seed;
static size_t g_seed_n;
size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);

static X509 *cert(const char *cn, long serial, X509 *issuer, EVP_PKEY *key, EVP_PKEY *signer) {
    X509 *c = X509_new();
    X509_set_version(c, 2);
    ASN1_INTEGER_set(X509_get_serialNumber(c), serial);
    X509_gmtime_adj(X509_getm_notBefore(c), -86400);
    X509_gmtime_adj(X509_getm_notAfter(c), 86400);
    X509_NAME *nm = X509_NAME_new();
    X509_NAME_add_entry_by_txt(nm, "CN", MBSTRING_ASC, (const unsigned char *)cn, -1, -1, 0);
    X509_set_subject_name(c, nm);
    X509_set_issuer_name(c, issuer != NULL ? X509_get_subject_name(issuer) : nm);
    X509_NAME_free(nm);
    X509_set_pubkey(c, key);
    if (issuer == NULL) {
        X509_EXTENSION *e = X509V3_EXT_conf_nid(NULL, NULL, NID_basic_constraints, "critical,CA:TRUE");
        X509_add_ext(c, e, -1);
        X509_EXTENSION_free(e);
    }
    X509_sign(c, signer, EVP_sha256());
    return c;
}

int LLVMFuzzerInitialize(int *argc, char ***argv) {
    (void)argc; (void)argv;
    EVP_PKEY *ck = EVP_EC_gen("P-256"), *lk = EVP_EC_gen("P-256");
    X509 *ca = cert("ca", 1, NULL, ck, ck);
    g_leaf = cert("leaf", 2, ca, lk, ck);
    g_chain = sk_X509_new_null();
    sk_X509_push(g_chain, g_leaf);
    sk_X509_push(g_chain, ca);
    g_store = X509_STORE_new();
    X509_STORE_add_cert(g_store, ca);
    OCSP_BASICRESP *bs = OCSP_BASICRESP_new();
    OCSP_CERTID *id = OCSP_cert_to_id(EVP_sha1(), g_leaf, ca);
    ASN1_TIME *a = X509_gmtime_adj(NULL, -3600), *b = X509_gmtime_adj(NULL, 86400);
    OCSP_basic_add1_status(bs, id, V_OCSP_CERTSTATUS_UNKNOWN, 0, NULL, a, b);
    OCSP_basic_sign(bs, ca, ck, EVP_sha256(), NULL, 0);
    OCSP_RESPONSE *r = OCSP_response_create(0, bs);
    int n = i2d_OCSP_RESPONSE(r, &g_seed);
    g_seed_n = n > 0 ? (size_t)n : 0;
    OCSP_RESPONSE_free(r); OCSP_BASICRESP_free(bs); OCSP_CERTID_free(id);
    ASN1_TIME_free(a); ASN1_TIME_free(b); EVP_PKEY_free(ck); EVP_PKEY_free(lk);
    if (g_seed_n == 0) abort();
    return 0;
}

size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed) {
    if (seed % 8 == 0 && g_seed_n <= max) { memcpy(data, g_seed, g_seed_n); size = g_seed_n; }
    return LLVMFuzzerMutate(data, size, max);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    cst_verdict v = cst_judge(data, size, g_leaf, g_chain, g_store, time(NULL));
    if (size == 0 ? v != CST_NONE : v != CST_INVALID) abort();
    return 0;
}
