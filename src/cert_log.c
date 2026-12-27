/* cert_log -- see include/cert_log.h and spec/cert_log.md. */
#include "cert_log.h"

#include <string.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/sha.h>
#include <openssl/x509v3.h>

#define CLG_SKEW_MS     300000       /* clocks disagree a little */
#define CLG_SHORT_S     (180 * 86400LL)
#define CLG_ENTRY_X509  0u
#define CLG_ENTRY_PRE   1u
#define CLG_EXT_LEAF    0u           /* leaf_index: type 0, five bytes */
#define CLG_EXT_LEAF_LEN 5u

static const clg_log *log_of(const clg_list *list, const unsigned char *id) {
    for (size_t i = 0; i < list->n_logs; ++i)
        if (memcmp(list->logs[i].id, id, CLG_ID_LEN) == 0) return &list->logs[i];
    return NULL;
}

/* SHA-256 of a certificate's public key. 0 on failure. */
static int key_hash(const X509 *c, unsigned char out[SHA256_DIGEST_LENGTH]) {
    unsigned char *der = NULL;
    int n = i2d_X509_PUBKEY(X509_get_X509_PUBKEY(c), &der);
    int ok = n > 0 && SHA256(der, (size_t)n, out) != NULL;
    OPENSSL_free(der);
    return ok;
}

static int is_public_root(const X509 *root, const clg_list *list) {
    unsigned char h[SHA256_DIGEST_LENGTH];
    if (!key_hash(root, h)) return 1;       /* unreadable: judged like everyone else */
    for (size_t i = 0; i < list->n_roots; ++i)
        if (memcmp(list->roots[i], h, sizeof h) == 0) return 1;
    return 0;
}

/* The certificate the log saw: before the authority put the receipts inside it. */
static int precert_tbs(const X509 *leaf, unsigned char **der) {
    X509 *c = X509_dup(leaf);
    int n = -1;
    if (c != NULL) {
        int at = X509_get_ext_by_NID(c, NID_ct_precert_scts, -1);
        if (at >= 0) {
            X509_EXTENSION_free(X509_delete_ext(c, at));
            n = i2d_re_X509_tbs(c, der);
        }
    }
    X509_free(c);
    return n;
}

static int feed(EVP_MD_CTX *c, uint64_t v, unsigned bytes) {
    unsigned char b[8];
    for (unsigned i = 0; i < bytes; ++i) b[i] = (unsigned char)(v >> (8u * (bytes - 1u - i)));
    return EVP_DigestVerifyUpdate(c, b, bytes) == 1;
}

/* RFC 6962 section 3.2: version, signature type, time, entry, extensions. */
static int signature_holds(const SCT *sct, const clg_log *log, const X509 *leaf, const X509 *issuer,
                           int embedded) {
    unsigned char *der = NULL, *ext = NULL, *sig = NULL, who[SHA256_DIGEST_LENGTH];
    size_t en = SCT_get0_extensions(sct, &ext), sn = SCT_get0_signature(sct, &sig);
    int dn = embedded ? precert_tbs(leaf, &der) : i2d_X509(leaf, &der);
    const unsigned char *kp = (const unsigned char *)log->key;
    EVP_PKEY *key = d2i_PUBKEY(NULL, &kp, (long)log->key_len);
    EVP_MD_CTX *c = EVP_MD_CTX_new();
    int ok = dn > 0 && dn < (1 << 24) && en <= UINT16_MAX && sn > 0 && key != NULL && c != NULL
          && EVP_DigestVerifyInit(c, NULL, EVP_sha256(), NULL, key) == 1
          && feed(c, 0, 1) && feed(c, 0, 1) && feed(c, SCT_get_timestamp(sct), 8)
          && feed(c, embedded ? CLG_ENTRY_PRE : CLG_ENTRY_X509, 2)
          && (!embedded || (key_hash(issuer, who) && EVP_DigestVerifyUpdate(c, who, sizeof who) == 1))
          && feed(c, (uint64_t)dn, 3) && EVP_DigestVerifyUpdate(c, der, (size_t)dn) == 1
          && feed(c, en, 2) && (en == 0 || EVP_DigestVerifyUpdate(c, ext, en) == 1)
          && EVP_DigestVerifyFinal(c, sig, sn) == 1;
    EVP_MD_CTX_free(c);
    EVP_PKEY_free(key);
    OPENSSL_free(der);
    return ok;
}

static int names_leaf(const SCT *sct) {
    unsigned char *p = NULL;
    size_t n = SCT_get0_extensions(sct, &p);
    while (n >= 3) {
        size_t len = ((size_t)p[1] << 8) | p[2];
        if (len > n - 3) return 0;
        if (p[0] == CLG_EXT_LEAF) return len == CLG_EXT_LEAF_LEN;
        p += 3 + len;
        n -= 3 + len;
    }
    return 0;
}

int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now,
              clg_receipt *out) {
    if (sct == NULL || leaf == NULL || issuer == NULL || list == NULL || out == NULL
        || SCT_get_version(sct) != SCT_VERSION_V1) return 0;
    unsigned char *id = NULL;
    if (SCT_get0_log_id(sct, &id) != CLG_ID_LEN) return 0;
    const clg_log *log = log_of(list, id);
    uint64_t when = SCT_get_timestamp(sct), latest = (uint64_t)now * 1000u + CLG_SKEW_MS;
    if (log == NULL || when > latest || (log->tiled && !names_leaf(sct))) return 0;
    int embedded = SCT_get_source(sct) == SCT_SOURCE_X509V3_EXTENSION;
    ERR_set_mark();
    int ok = signature_holds(sct, log, leaf, issuer, embedded);
    ERR_pop_to_mark();                      /* a bad receipt must not read as a TLS failure later */
    if (ok) *out = (clg_receipt){ log, (int64_t)when, embedded };
    return ok;
}

/* The oldest receipt of a log admitted today: when the certificate was really made. */
static int64_t made_at(const clg_receipt *r, size_t n) {
    int64_t t = INT64_MAX;
    for (size_t i = 0; i < n; ++i)
        if (!r[i].log->retired && r[i].when_ms < t) t = r[i].when_ms;
    return t;
}

static int counts(const clg_receipt *r, int embedded, int64_t made) {
    if (r->embedded != embedded) return 0;
    if (!r->log->retired) return 1;
    return embedded && made < r->log->since_ms && r->when_ms < r->log->since_ms;
}

/* Receipts of one kind: `want` different logs, two operators, one of them admitted today. */
static int enough(const clg_receipt *r, size_t n, int embedded, size_t want) {
    int64_t made = made_at(r, n);
    size_t logs = 0;
    int first_op = 0, ops = 0, admitted = 0;
    for (size_t i = 0; i < n; ++i) {
        if (!counts(&r[i], embedded, made)) continue;
        int seen = 0;
        for (size_t k = 0; k < i; ++k)
            if (r[k].log == r[i].log && counts(&r[k], embedded, made)) seen = 1;
        if (seen) continue;
        if (logs++ == 0) { first_op = r[i].log->op; ops = 1; }
        else if (r[i].log->op != first_op) ops = 2;
        if (!r[i].log->retired) admitted = 1;
    }
    return logs >= want && ops == 2 && admitted;
}

int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s) {
    if (r == NULL) return 0;
    return enough(r, n, 0, 2) || enough(r, n, 1, lifetime_s > CLG_SHORT_S ? 3 : 2);
}

/* How long the certificate is valid for; unreadable dates count as very long. */
static int64_t lifetime(const X509 *c) {
    int days = 0, secs = 0;
    if (ASN1_TIME_diff(&days, &secs, X509_get0_notBefore(c), X509_get0_notAfter(c)) != 1)
        return INT64_MAX;
    return (int64_t)days * 86400 + secs;
}

clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts,
                      const clg_list *list, time_t now) {
    if (leaf == NULL || issuer == NULL || root == NULL || list == NULL) return CLG_HIDDEN;
    if ((int64_t)now >= list->expires || !is_public_root(root, list)) return CLG_EXEMPT;
    clg_receipt ok[CLG_MAX_RECEIPTS];
    size_t n = 0;
    int total = scts != NULL ? sk_SCT_num(scts) : 0;
    for (int i = 0; i < total && i < CLG_MAX_RECEIPTS; ++i)
        if (clg_check(sk_SCT_value(scts, i), leaf, issuer, list, now, &ok[n])) ++n;
    return clg_policy(ok, n, lifetime(leaf)) ? CLG_PUBLIC : CLG_HIDDEN;
}

int clg_days_left(const clg_list *list, time_t now) {
    const int64_t left = list->expires - (int64_t)now;
    if (left <= 0) return 0;
    const int64_t days = (left - 1) / 86400 + 1;
    return days > INT32_MAX ? INT32_MAX : (int)days;
}
