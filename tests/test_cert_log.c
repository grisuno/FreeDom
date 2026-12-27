/* cert_log: receipts of public logs, their signatures and Firefox's policy (spec/cert_log.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/x509v3.h>
#include "ct_fixture.h"

#define DAY 86400L
#define NLOGS 4

typedef struct { EVP_PKEY *key; X509 *crt; } ident;
static ident g_ca, g_other_ca;
static EVP_PKEY *g_logkey[NLOGS];
static unsigned char g_id[NLOGS][32], *g_der[NLOGS], g_root[32];
static clg_log g_logs[NLOGS];
static const char *g_roots[1];
static clg_list g_list;
static time_t g_now;

/* A certificate; when issuer is NULL, its own authority. Unsigned extensions may follow. */
static ident make_ident(const char *cn, const ident *issuer, long days) {
    ident id = { EVP_EC_gen("P-256"), X509_new() };
    X509_set_version(id.crt, X509_VERSION_3);
    ASN1_INTEGER_set(X509_get_serialNumber(id.crt), 7);
    X509_gmtime_adj(X509_getm_notBefore(id.crt), -DAY);
    X509_gmtime_adj(X509_getm_notAfter(id.crt), (days - 1) * DAY);
    X509_NAME *nm = X509_NAME_new();
    X509_NAME_add_entry_by_txt(nm, "CN", MBSTRING_ASC, (const unsigned char *)cn, -1, -1, 0);
    X509_set_subject_name(id.crt, nm);
    X509_set_issuer_name(id.crt, issuer != NULL ? X509_get_subject_name(issuer->crt) : nm);
    X509_NAME_free(nm);
    X509_set_pubkey(id.crt, id.key);
    assert_true(X509_sign(id.crt, issuer != NULL ? issuer->key : id.key, EVP_sha256()) > 0);
    return id;
}

static int setup(void **st) {
    (void)st;
    g_now = time(NULL);
    g_ca = make_ident("Public CA", NULL, 900);
    g_other_ca = make_ident("Office CA", NULL, 900);
    ct_key_id(g_ca.crt, g_root);
    g_roots[0] = (const char *)g_root;
    for (int i = 0; i < NLOGS; ++i) {
        g_logkey[i] = EVP_EC_gen("P-256");
        int n = i2d_PUBKEY(g_logkey[i], &g_der[i]);
        SHA256(g_der[i], (size_t)n, g_id[i]);
        g_logs[i] = (clg_log){ (const char *)g_id[i], (const char *)g_der[i], (size_t)n, 0, i, 0, 0 };
    }
    g_logs[3].tiled = 1;
    g_list = (clg_list){ g_logs, NLOGS, g_roots, 1, (int64_t)g_now + 30 * DAY };
    return 0;
}

static int teardown(void **st) {
    (void)st;
    EVP_PKEY_free(g_ca.key); X509_free(g_ca.crt);
    EVP_PKEY_free(g_other_ca.key); X509_free(g_other_ca.crt);
    for (int i = 0; i < NLOGS; ++i) { EVP_PKEY_free(g_logkey[i]); OPENSSL_free(g_der[i]); }
    return 0;
}

static SCT *receipt(int log, X509 *leaf, const ident *issuer, int embedded, long age_s, int leaf_index) {
    return ct_receipt(g_logkey[log], g_id[log], leaf, issuer->crt, embedded, (uint64_t)(g_now - age_s), leaf_index);
}

static void embed(X509 *leaf, const ident *issuer, STACK_OF(SCT) *l) { ct_embed(leaf, issuer->key, l); }

static void test_embedded_receipts_of_a_real_shape(void **st) {
    (void)st;
    ident leaf = make_ident("site.test", &g_ca, 90);
    STACK_OF(SCT) *l = sk_SCT_new_null();
    sk_SCT_push(l, receipt(0, leaf.crt, &g_ca, 1, 60, 0));
    sk_SCT_push(l, receipt(3, leaf.crt, &g_ca, 1, 60, 1));
    embed(leaf.crt, &g_ca, l);
    STACK_OF(SCT) *in = (STACK_OF(SCT) *)X509_get_ext_d2i(leaf.crt, NID_ct_precert_scts, NULL, NULL);
    for (int i = 0; i < sk_SCT_num(in); ++i)
        assert_int_equal(SCT_set_source(sk_SCT_value(in, i), SCT_SOURCE_X509V3_EXTENSION), 1);
    clg_receipt r;
    assert_int_equal(clg_check(sk_SCT_value(in, 0), leaf.crt, g_ca.crt, &g_list, g_now, &r), 1);
    assert_ptr_equal(r.log, &g_logs[0]);
    assert_int_equal(r.embedded, 1);
    assert_int_equal(r.when_ms, ((int64_t)g_now - 60) * 1000);
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, in, &g_list, g_now), CLG_PUBLIC);
    /* the receipt speaks of this issuer, not of another with the same words */
    assert_int_equal(clg_check(sk_SCT_value(in, 0), leaf.crt, g_other_ca.crt, &g_list, g_now, &r), 0);
    SCT_LIST_free(in); SCT_LIST_free(l);
    EVP_PKEY_free(leaf.key); X509_free(leaf.crt);
}

static void test_receipts_of_the_connection(void **st) {
    (void)st;
    ident leaf = make_ident("site.test", &g_ca, 90), twin = make_ident("site.test", &g_ca, 90);
    STACK_OF(SCT) *l = sk_SCT_new_null();
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, NULL, &g_list, g_now), CLG_HIDDEN);
    sk_SCT_push(l, receipt(0, leaf.crt, &g_ca, 0, 60, 0));
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, l, &g_list, g_now), CLG_HIDDEN);
    sk_SCT_push(l, receipt(1, twin.crt, &g_ca, 0, 60, 0));    /* a receipt of another certificate */
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, l, &g_list, g_now), CLG_HIDDEN);
    sk_SCT_push(l, receipt(1, leaf.crt, &g_ca, 0, 60, 0));
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, l, &g_list, g_now), CLG_PUBLIC);
    /* An authority the user installed, or a list too old to know today's logs, is not judged. */
    SCT_LIST_free(l);
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_other_ca.crt, NULL, &g_list, g_now), CLG_EXEMPT);
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, NULL, &g_list, (time_t)g_list.expires - 1), CLG_HIDDEN);
    assert_int_equal(clg_judge(leaf.crt, g_ca.crt, g_ca.crt, NULL, &g_list, (time_t)g_list.expires), CLG_EXEMPT);
    assert_int_equal(clg_judge(NULL, g_ca.crt, g_ca.crt, NULL, &g_list, g_now), CLG_HIDDEN);
    assert_int_equal(clg_judge(leaf.crt, NULL, NULL, NULL, &g_list, g_now), CLG_HIDDEN);
    EVP_PKEY_free(leaf.key); X509_free(leaf.crt); EVP_PKEY_free(twin.key); X509_free(twin.crt);
}

static void test_receipts_that_do_not_count(void **st) {
    (void)st;
    ident leaf = make_ident("site.test", &g_ca, 90);
    clg_receipt r;
    struct { int log; long age; int idx; int ok; } c[] = {
        { 0, 60, 0, 1 }, { 0, 60, 1, 1 },
        { 0, -3600, 0, 0 },                     /* from the future */
        { 3, 60, 0, 0 }, { 3, 60, 1, 1 },       /* a tiled log names its leaf */
    };
    for (size_t i = 0; i < sizeof c / sizeof c[0]; ++i) {
        SCT *s = receipt(c[i].log, leaf.crt, &g_ca, 0, c[i].age, c[i].idx);
        assert_int_equal(clg_check(s, leaf.crt, g_ca.crt, &g_list, g_now, &r), c[i].ok);
        SCT_free(s);
    }
    SCT *s = receipt(0, leaf.crt, &g_ca, 0, 60, 0);
    SCT_set_timestamp(s, SCT_get_timestamp(s) + 1);
    assert_int_equal(clg_check(s, leaf.crt, g_ca.crt, &g_list, g_now, &r), 0);
    SCT_free(s);
    s = receipt(0, leaf.crt, &g_ca, 0, 60, 0);
    assert_int_equal(SCT_set1_log_id(s, g_id[1], 32), 1);     /* claims another log */
    assert_int_equal(clg_check(s, leaf.crt, g_ca.crt, &g_list, g_now, &r), 0);
    SCT_free(s);
    s = SCT_new();
    assert_int_equal(clg_check(s, leaf.crt, g_ca.crt, &g_list, g_now, &r), 0);
    SCT_free(s);
    assert_int_equal(clg_check(NULL, leaf.crt, g_ca.crt, &g_list, g_now, &r), 0);
    EVP_PKEY_free(leaf.key); X509_free(leaf.crt);
}

static void test_policy(void **st) {
    (void)st;
    const clg_log a = { .op = 1 }, a2 = { .op = 1 }, b = { .op = 2 }, c = { .op = 3 };
    const clg_log old = { .op = 4, .retired = 1, .since_ms = 1000 }, old2 = { .op = 5, .retired = 1, .since_ms = 1000 };
    const int64_t s180 = 180 * DAY;
#define P(life, ...) clg_policy((const clg_receipt[]){ __VA_ARGS__ }, \
    sizeof((const clg_receipt[]){ __VA_ARGS__ }) / sizeof(clg_receipt), life)
    assert_int_equal(clg_policy(NULL, 0, DAY), 0);
    /* inside the certificate */
    assert_int_equal(P(s180, { &a, 5, 1 }, { &b, 5, 1 }), 1);
    assert_int_equal(P(s180 + 1, { &a, 5, 1 }, { &b, 5, 1 }), 0);
    assert_int_equal(P(s180 + 1, { &a, 5, 1 }, { &b, 5, 1 }, { &c, 5, 1 }), 1);
    assert_int_equal(P(s180 + 1, { &a, 5, 1 }, { &b, 5, 1 }, { &b, 6, 1 }), 0);   /* same log twice */
    assert_int_equal(P(s180, { &a, 5, 1 }, { &a2, 5, 1 }), 0);                    /* one operator */
    assert_int_equal(P(s180, { &a, 5, 1 }), 0);
    /* retired logs */
    assert_int_equal(P(s180, { &a, 999, 1 }, { &old, 999, 1 }), 1);
    assert_int_equal(P(s180, { &a, 1000, 1 }, { &old, 999, 1 }), 0);
    assert_int_equal(P(s180, { &a, 999, 1 }, { &old, 1000, 1 }), 0);
    assert_int_equal(P(s180, { &old, 5, 1 }, { &old2, 5, 1 }), 0);
    /* by the connection */
    assert_int_equal(P(900 * DAY, { &a, 5, 0 }, { &b, 5, 0 }), 1);
    assert_int_equal(P(s180, { &a, 5, 0 }, { &a2, 5, 0 }), 0);
    assert_int_equal(P(s180, { &a, 5, 0 }, { &old, 5, 0 }), 0);
    assert_int_equal(P(s180, { &a, 5, 0 }, { &b, 5, 1 }), 0);                     /* one of each kind */
#undef P
}

static void test_compiled_list(void **st) {
    (void)st;
    const clg_list *l = clg_known();
    assert_true(l->n_logs > 40 && l->n_roots > 80 && l->expires > 1790000000);
    int admitted = 0;
    for (size_t i = 0; i < l->n_logs; ++i) {
        unsigned char id[32];
        SHA256((const unsigned char *)l->logs[i].key, l->logs[i].key_len, id);
        assert_memory_equal(id, l->logs[i].id, 32);
        if (i > 0) assert_true(memcmp(l->logs[i - 1].id, l->logs[i].id, 32) < 0);
        const unsigned char *p = (const unsigned char *)l->logs[i].key;
        EVP_PKEY *k = d2i_PUBKEY(NULL, &p, (long)l->logs[i].key_len);
        assert_non_null(k);
        EVP_PKEY_free(k);
        admitted += !l->logs[i].retired;
    }
    assert_true(admitted > 20);
}

static void test_days_left(void **state) {
    (void)state;
    const clg_list l = { .expires = 100 * 86400LL };
    assert_int_equal(clg_days_left(&l, 0), 100);
    assert_int_equal(clg_days_left(&l, 99 * 86400 - 1), 2);
    assert_int_equal(clg_days_left(&l, 99 * 86400), 1);
    assert_int_equal(clg_days_left(&l, 100 * 86400 - 1), 1);
    assert_int_equal(clg_days_left(&l, 100 * 86400), 0);
    assert_int_equal(clg_days_left(&l, 200 * 86400), 0);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_embedded_receipts_of_a_real_shape),
        cmocka_unit_test(test_receipts_of_the_connection),
        cmocka_unit_test(test_receipts_that_do_not_count),
        cmocka_unit_test(test_policy),
        cmocka_unit_test(test_compiled_list),
        cmocka_unit_test(test_days_left),
    };
    return cmocka_run_group_tests(t, setup, teardown);
}
