/* Receipts are the server's bytes: no crash, no leak, and without a log's key none may count
 * (spec/cert_log.md). The input is an SCT list, judged both inside and outside the certificate. */
#include "cert_log.h"
#include <openssl/evp.h>
#include <openssl/x509v3.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static X509 *g_ca;
static EVP_PKEY *g_key;
size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);

static X509 *cert(void) {
    X509 *c = X509_new();
    X509_set_version(c, 2);
    ASN1_INTEGER_set(X509_get_serialNumber(c), 1);
    X509_gmtime_adj(X509_getm_notBefore(c), -86400);
    X509_gmtime_adj(X509_getm_notAfter(c), 86400);
    X509_set_pubkey(c, g_key);
    X509_sign(c, g_key, EVP_sha256());
    return c;
}

int LLVMFuzzerInitialize(int *argc, char ***argv) {
    (void)argc; (void)argv;
    g_key = EVP_EC_gen("P-256");
    g_ca = cert();
    return 0;
}

/* A well-formed list naming a real log, so mutation starts past the parser. */
size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed) {
    enum { SIG = 72, EXT = 8, ONE = 1 + 32 + 8 + 2 + EXT + 4 + SIG };
    if (seed % 4 == 0 && max >= ONE + 4) {
        const clg_list *l = clg_known();
        uint8_t *p = data;
        memset(p, 0, ONE + 4);
        p[1] = ONE + 2; p[3] = ONE;
        memcpy(p + 5, l->logs[(seed >> 2) % l->n_logs].id, 32);
        p[38] = 1;                               /* a time in the past */
        p[46] = EXT; p[49] = 5;                  /* leaf_index */
        p[55] = 4; p[56] = 3; p[58] = SIG;
        p[59] = 0x30; p[60] = SIG - 2; p[61] = 2; p[62] = 33; p[96] = 2; p[97] = 33;
        size = ONE + 4;
        if (seed % 8 == 0) return size;
    }
    return LLVMFuzzerMutate(data, size, max);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    const unsigned char *p = data;
    STACK_OF(SCT) *l = o2i_SCT_LIST(NULL, &p, size);
    clg_list list = *clg_known();
    list.n_roots = 0;
    if (clg_judge(g_ca, g_ca, g_ca, l, &list, time(NULL)) != CLG_EXEMPT) abort();
    X509 *leaf = cert();
    if (l != NULL) X509_add1_ext_i2d(leaf, NID_ct_precert_scts, l, 0, 0);
    for (int i = 0; l != NULL && i < sk_SCT_num(l) && i < CLG_MAX_RECEIPTS; ++i) {
        clg_receipt r;
        SCT *s = sk_SCT_value(l, i);
        for (int k = 0; k < 2; ++k) {
            if (SCT_set_source(s, k ? SCT_SOURCE_X509V3_EXTENSION : SCT_SOURCE_TLS_EXTENSION) != 1) continue;
            if (clg_check(s, leaf, g_ca, clg_known(), time(NULL), &r)) abort();
        }
    }
    X509_free(leaf);
    SCT_LIST_free(l);
    return 0;
}
