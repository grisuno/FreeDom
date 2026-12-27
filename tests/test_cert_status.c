/* cert_status: stapled OCSP responses, judged alone and inside a real handshake (spec/cert_status.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>
#include <openssl/bio.h>
#include <openssl/evp.h>
#include <openssl/ocsp.h>
#include <openssl/sha.h>
#include <openssl/ssl.h>
#include <openssl/x509v3.h>
#include "cert_status.h"
#include "ct_fixture.h"

#define DAY 86400L

typedef struct { EVP_PKEY *key; X509 *crt; } ident;
static ident g_ca, g_leaf, g_must, g_other, g_rogue;
static X509_STORE *g_store;
static const clg_list *g_logs;     /* what the client of shake() knows of the public logs */

static ident make_ident(const char *cn, long serial, const ident *issuer, int is_ca, int must) {
    ident id;
    id.key = EVP_EC_gen("P-256");
    id.crt = X509_new();
    assert_non_null(id.key);
    X509_set_version(id.crt, X509_VERSION_3);
    ASN1_INTEGER_set(X509_get_serialNumber(id.crt), serial);
    X509_gmtime_adj(X509_getm_notBefore(id.crt), -10 * DAY);
    X509_gmtime_adj(X509_getm_notAfter(id.crt), 100 * DAY);
    X509_NAME *nm = X509_NAME_new();
    X509_NAME_add_entry_by_txt(nm, "CN", MBSTRING_ASC, (const unsigned char *)cn, -1, -1, 0);
    X509_set_subject_name(id.crt, nm);
    X509_set_issuer_name(id.crt, issuer != NULL ? X509_get_subject_name(issuer->crt) : nm);
    X509_NAME_free(nm);
    X509_set_pubkey(id.crt, id.key);
    X509_EXTENSION *e = X509V3_EXT_conf_nid(NULL, NULL, NID_basic_constraints,
                                            is_ca ? "critical,CA:TRUE" : "CA:FALSE");
    X509_add_ext(id.crt, e, -1);
    X509_EXTENSION_free(e);
    if (must) {
        e = X509V3_EXT_conf_nid(NULL, NULL, NID_tlsfeature, "status_request");
        assert_non_null(e);
        X509_add_ext(id.crt, e, -1);
        X509_EXTENSION_free(e);
    }
    assert_true(X509_sign(id.crt, issuer != NULL ? issuer->key : id.key, EVP_sha256()) > 0);
    return id;
}

static void free_ident(ident *id) { EVP_PKEY_free(id->key); X509_free(id->crt); }

static int setup(void **st) {
    (void)st;
    g_ca = make_ident("Test CA", 1, NULL, 1, 0);
    g_leaf = make_ident("leaf.test", 2, &g_ca, 0, 0);
    g_must = make_ident("must.test", 3, &g_ca, 0, 1);
    g_other = make_ident("other.test", 4, &g_ca, 0, 0);
    g_rogue = make_ident("Test CA", 1, NULL, 1, 0);   /* same name, another key */
    g_store = X509_STORE_new();
    X509_STORE_add_cert(g_store, g_ca.crt);
    g_logs = clg_known();
    return 0;
}

static int teardown(void **st) {
    (void)st;
    free_ident(&g_ca); free_ident(&g_leaf); free_ident(&g_must);
    free_ident(&g_other); free_ident(&g_rogue);
    X509_STORE_free(g_store);
    return 0;
}

/* A response about `about`, signed by `signer`, valid from now+from to now+to seconds. */
static unsigned char *staple(const ident *about, const ident *signer, int status, long from,
                             long to, size_t *n) {
    OCSP_BASICRESP *bs = OCSP_BASICRESP_new();
    OCSP_CERTID *cid = OCSP_cert_to_id(EVP_sha1(), about->crt, g_ca.crt);
    ASN1_TIME *a = X509_gmtime_adj(NULL, from), *b = X509_gmtime_adj(NULL, to);
    ASN1_TIME *r = (status == V_OCSP_CERTSTATUS_REVOKED) ? X509_gmtime_adj(NULL, -5 * DAY) : NULL;
    assert_non_null(OCSP_basic_add1_status(bs, cid, status, OCSP_REVOKED_STATUS_KEYCOMPROMISE, r, a, b));
    assert_int_equal(OCSP_basic_sign(bs, signer->crt, signer->key, EVP_sha256(), NULL, 0), 1);
    OCSP_RESPONSE *resp = OCSP_response_create(OCSP_RESPONSE_STATUS_SUCCESSFUL, bs);
    unsigned char *der = NULL;
    int len = i2d_OCSP_RESPONSE(resp, &der);
    assert_true(len > 0);
    *n = (size_t)len;
    OCSP_RESPONSE_free(resp); OCSP_BASICRESP_free(bs); OCSP_CERTID_free(cid);
    ASN1_TIME_free(a); ASN1_TIME_free(b); ASN1_TIME_free(r);
    return der;
}

static cst_verdict judge(const ident *of, const unsigned char *der, size_t n) {
    STACK_OF(X509) *chain = sk_X509_new_null();
    sk_X509_push(chain, of->crt);
    sk_X509_push(chain, g_ca.crt);
    cst_verdict v = cst_judge(der, n, of->crt, chain, g_store, time(NULL));
    sk_X509_free(chain);
    return v;
}

static cst_verdict judge_new(const ident *about, const ident *signer, int status, long from, long to) {
    size_t n = 0;
    unsigned char *der = staple(about, signer, status, from, to, &n);
    cst_verdict v = judge(&g_leaf, der, n);
    OPENSSL_free(der);
    return v;
}

static void test_judges_signed_answers(void **st) {
    (void)st;
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY), CST_GOOD);
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_REVOKED, -DAY, DAY), CST_REVOKED);
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_UNKNOWN, -DAY, DAY), CST_INVALID);
}

static void test_revocation_does_not_expire_but_good_does(void **st) {
    (void)st;
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_REVOKED, -9 * DAY, -2 * DAY), CST_REVOKED);
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, -9 * DAY, -2 * DAY), CST_INVALID);
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, 2 * DAY, 9 * DAY), CST_INVALID);
    assert_int_equal(judge_new(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_REVOKED, 2 * DAY, 9 * DAY), CST_INVALID);
}

static void test_foreign_or_unsigned_answers_say_nothing(void **st) {
    (void)st;
    assert_int_equal(judge_new(&g_other, &g_ca, V_OCSP_CERTSTATUS_REVOKED, -DAY, DAY), CST_INVALID);
    assert_int_equal(judge_new(&g_leaf, &g_rogue, V_OCSP_CERTSTATUS_REVOKED, -DAY, DAY), CST_INVALID);
    assert_int_equal(judge_new(&g_leaf, &g_rogue, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY), CST_INVALID);
    /* A sibling certificate is not a responder: it lacks the OCSPSigning usage. */
    assert_int_equal(judge_new(&g_leaf, &g_other, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY), CST_INVALID);
}

static void test_garbage(void **st) {
    (void)st;
    assert_int_equal(judge(&g_leaf, NULL, 0), CST_NONE);
    assert_int_equal(judge(&g_leaf, (const unsigned char *)"\x30\x03\x0a\x01\x06", 5), CST_INVALID);
    size_t n = 0;
    unsigned char *der = staple(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY, &n);
    for (size_t cut = 1; cut < n; ++cut) assert_int_equal(judge(&g_leaf, der, cut), CST_INVALID);
    unsigned char *big = (unsigned char *)calloc(1, CST_MAX_BYTES + 1);
    memcpy(big, der, n);
    assert_int_equal(judge(&g_leaf, big, CST_MAX_BYTES + 1), CST_INVALID);
    assert_int_equal(judge(&g_leaf, big, n + 1), CST_INVALID);   /* trailing bytes */
    free(big);
    OPENSSL_free(der);
    assert_int_equal(cst_judge((const unsigned char *)"x", 1, NULL, NULL, NULL, 0), CST_INVALID);
}

static void test_policy(void **st) {
    (void)st;
    assert_int_equal(cst_must_staple(g_must.crt), 1);
    assert_int_equal(cst_must_staple(g_leaf.crt), 0);
    assert_int_equal(cst_must_staple(NULL), 0);
    const cst_verdict all[] = { CST_NONE, CST_GOOD, CST_REVOKED, CST_INVALID };
    for (size_t i = 0; i < 4; ++i) {
        assert_int_equal(cst_refuses(all[i], 0), all[i] == CST_REVOKED);
        assert_int_equal(cst_refuses(all[i], 1), all[i] != CST_GOOD);
    }
    assert_int_equal(cst_refuses((cst_verdict)99, 1), 1);
}

/* --- a real handshake over memory --- */

typedef struct { unsigned char *der; size_t n; } served;

static int serve_staple(SSL *ssl, void *arg) {
    served *s = (served *)arg;
    if (s->der == NULL) return SSL_TLSEXT_ERR_NOACK;
    unsigned char *copy = (unsigned char *)OPENSSL_memdup(s->der, s->n);
    SSL_set_tlsext_status_ocsp_resp(ssl, copy, (long)s->n);
    return SSL_TLSEXT_ERR_OK;
}

/* 1 = both sides finished. sess: in, a session to resume; out, the one obtained. */
static int shake(const ident *srv, served *s, int version, cst_refusal *refused, SSL_CTX *sctx,
                 SSL_SESSION **sess, int *resumed) {
    SSL_CTX *cctx = SSL_CTX_new(TLS_client_method());
    if (sctx != NULL) SSL_CTX_up_ref(sctx);
    else sctx = SSL_CTX_new(TLS_server_method());
    SSL_CTX_use_certificate(sctx, srv->crt);
    SSL_CTX_use_PrivateKey(sctx, srv->key);
    SSL_CTX_set_tlsext_status_cb(sctx, serve_staple);
    SSL_CTX_set_tlsext_status_arg(sctx, s);
    X509_STORE_add_cert(SSL_CTX_get_cert_store(cctx), g_ca.crt);
    SSL_CTX_set_verify(cctx, SSL_VERIFY_PEER, NULL);
    SSL_CTX_set_tlsext_status_type(cctx, TLSEXT_STATUSTYPE_ocsp);
    SSL_CTX_set_min_proto_version(cctx, version);
    SSL_CTX_set_max_proto_version(cctx, version);
    cst_install(cctx, g_logs, refused);
    SSL *c = SSL_new(cctx), *v = SSL_new(sctx);
    if (sess != NULL && *sess != NULL) SSL_set_session(c, *sess);
    BIO *a = NULL, *b = NULL;
    BIO_new_bio_pair(&a, 0, &b, 0);
    SSL_set_bio(c, a, a);
    SSL_set_bio(v, b, b);
    SSL_set_connect_state(c);
    SSL_set_accept_state(v);
    int rc = 0, rv = 0;
    for (int i = 0; i < 20 && !(rc == 1 && rv == 1); ++i) {
        if (rc != 1) rc = SSL_do_handshake(c);
        if (rv != 1) rv = SSL_do_handshake(v);
    }
    if (rc == 1 && rv == 1) {
        char x = 'x';
        SSL_write(v, &x, 1);
        SSL_read(c, &x, 1);          /* collects the TLS 1.3 tickets */
    }
    if (resumed != NULL) *resumed = SSL_session_reused(c);
    if (sess != NULL) { SSL_SESSION_free(*sess); *sess = SSL_get1_session(c); }
    SSL_shutdown(c);
    SSL_free(c); SSL_free(v); SSL_CTX_free(cctx); SSL_CTX_free(sctx);
    return rc == 1 && rv == 1;
}

static void handshakes(int version) {
    served none = { NULL, 0 }, good, bad, must_good;
    good.der = staple(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY, &good.n);
    bad.der = staple(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_REVOKED, -DAY, DAY, &bad.n);
    must_good.der = staple(&g_must, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY, &must_good.n);
    cst_refusal refused = CST_ADMITTED;
    assert_int_equal(shake(&g_leaf, &none, version, &refused, NULL, NULL, NULL), 1);
    assert_int_equal(shake(&g_leaf, &good, version, &refused, NULL, NULL, NULL), 1);
    assert_int_equal(shake(&g_must, &must_good, version, &refused, NULL, NULL, NULL), 1);
    assert_int_equal(refused, 0);
    assert_int_equal(shake(&g_leaf, &bad, version, &refused, NULL, NULL, NULL), 0);
    assert_int_equal(refused, CST_BY_AUTHORITY);
    refused = CST_ADMITTED;
    assert_int_equal(shake(&g_must, &none, version, &refused, NULL, NULL, NULL), 0);
    assert_int_equal(refused, CST_NO_STAPLE);
    OPENSSL_free(good.der); OPENSSL_free(bad.der); OPENSSL_free(must_good.der);
}

static void test_handshake_tls13(void **st) { (void)st; handshakes(TLS1_3_VERSION); }
static void test_handshake_tls12(void **st) { (void)st; handshakes(TLS1_2_VERSION); }

/* A resumed session carries no certificate and no staple: a must-staple site still resumes. */
static void test_resumption_is_not_judged_again(void **st) {
    (void)st;
    served s;
    s.der = staple(&g_must, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY, &s.n);
    const int vers[] = { TLS1_3_VERSION, TLS1_2_VERSION };
    for (size_t i = 0; i < 2; ++i) {
        SSL_CTX *sctx = SSL_CTX_new(TLS_server_method());
        SSL_SESSION *sess = NULL;
        cst_refusal refused = CST_ADMITTED;
        int resumed = 0;
        assert_int_equal(shake(&g_must, &s, vers[i], &refused, sctx, &sess, &resumed), 1);
        assert_int_equal(resumed, 0);
        assert_int_equal(shake(&g_must, &s, vers[i], &refused, sctx, &sess, &resumed), 1);
        assert_int_equal(resumed, 1);
        assert_int_equal(refused, 0);
        SSL_SESSION_free(sess);
        SSL_CTX_free(sctx);
    }
    OPENSSL_free(s.der);
}

/* The same server: its authority is the user's own, then a public one. No receipts either way. */
static void test_unpublished_certificate(void **st) {
    (void)st;
    unsigned char id[32];
    ct_key_id(g_ca.crt, id);
    const char *roots[] = { (const char *)id };
    clg_list pub = { NULL, 0, roots, 1, (int64_t)time(NULL) + DAY };
    served none = { NULL, 0 }, bad;
    bad.der = staple(&g_leaf, &g_ca, V_OCSP_CERTSTATUS_REVOKED, -DAY, DAY, &bad.n);
    const int vers[] = { TLS1_3_VERSION, TLS1_2_VERSION };
    for (size_t i = 0; i < 2; ++i) {
        cst_refusal why = CST_ADMITTED;
        g_logs = clg_known();
        assert_int_equal(shake(&g_leaf, &none, vers[i], &why, NULL, NULL, NULL), 1);
        g_logs = &pub;
        assert_int_equal(shake(&g_leaf, &none, vers[i], &why, NULL, NULL, NULL), 0);
        assert_int_equal(why, CST_NOT_PUBLIC);
        assert_int_equal(shake(&g_leaf, &bad, vers[i], &why, NULL, NULL, NULL), 0);
        assert_int_equal(why, CST_BY_AUTHORITY);
        g_logs = NULL;                           /* nothing to judge with: closed */
        assert_int_equal(shake(&g_leaf, &none, vers[i], &why, NULL, NULL, NULL), 0);
    }
    g_logs = clg_known();
    OPENSSL_free(bad.der);
}

/* Receipts inside the certificate count whether or not the server staples: OpenSSL 3.6 forgets
 * every receipt when the staple carries none of its own. */
static void test_receipts_survive_a_staple(void **st) {
    (void)st;
    EVP_PKEY *key[2];
    unsigned char lid[2][32], *der[2] = { NULL, NULL }, id[32];
    clg_log logs[2];
    ident leaf = make_ident("logged.test", 9, &g_ca, 0, 0);
    STACK_OF(SCT) *l = sk_SCT_new_null();
    for (int i = 0; i < 2; ++i) {
        key[i] = EVP_EC_gen("P-256");
        int n = i2d_PUBKEY(key[i], &der[i]);
        SHA256(der[i], (size_t)n, lid[i]);
        logs[i] = (clg_log){ (const char *)lid[i], (const char *)der[i], (size_t)n, 0, i, 0, 0 };
        sk_SCT_push(l, ct_receipt(key[i], lid[i], leaf.crt, g_ca.crt, 1, (uint64_t)time(NULL) - 60, 0));
    }
    ct_embed(leaf.crt, g_ca.key, l);
    ct_key_id(g_ca.crt, id);
    const char *roots[] = { (const char *)id };
    clg_list pub = { logs, 2, roots, 1, (int64_t)time(NULL) + DAY };
    served none = { NULL, 0 }, good;
    good.der = staple(&leaf, &g_ca, V_OCSP_CERTSTATUS_GOOD, -DAY, DAY, &good.n);
    const int vers[] = { TLS1_3_VERSION, TLS1_2_VERSION };
    g_logs = &pub;
    for (size_t i = 0; i < 2; ++i) {
        cst_refusal why = CST_ADMITTED;
        assert_int_equal(shake(&leaf, &none, vers[i], &why, NULL, NULL, NULL), 1);
        assert_int_equal(shake(&leaf, &good, vers[i], &why, NULL, NULL, NULL), 1);
        assert_int_equal(why, CST_ADMITTED);
    }
    g_logs = clg_known();
    SCT_LIST_free(l);
    OPENSSL_free(good.der);
    for (int i = 0; i < 2; ++i) { EVP_PKEY_free(key[i]); OPENSSL_free(der[i]); }
    free_ident(&leaf);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_judges_signed_answers),
        cmocka_unit_test(test_revocation_does_not_expire_but_good_does),
        cmocka_unit_test(test_foreign_or_unsigned_answers_say_nothing),
        cmocka_unit_test(test_garbage),
        cmocka_unit_test(test_policy),
        cmocka_unit_test(test_handshake_tls13),
        cmocka_unit_test(test_handshake_tls12),
        cmocka_unit_test(test_unpublished_certificate),
        cmocka_unit_test(test_receipts_survive_a_staple),
        cmocka_unit_test(test_resumption_is_not_judged_again),
    };
    return cmocka_run_group_tests(t, setup, teardown);
}
