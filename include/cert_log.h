#ifndef FREEDOM_CERT_LOG_H
#define FREEDOM_CERT_LOG_H
#ifdef __cplusplus
#error "Freedom is pure C11"
#endif
/*
 * cert_log (clg_) -- Certificate Transparency: a certificate of a public authority must carry
 * receipts from public logs (spec/cert_log.md). Trusted side only. Never contacts a log.
 */
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <openssl/ct.h>
#include <openssl/x509.h>

#define CLG_ID_LEN       32
#define CLG_MAX_RECEIPTS 32

typedef struct clg_log {
    const char *id;        /* CLG_ID_LEN bytes: SHA-256 of key */
    const char *key;       /* DER SubjectPublicKeyInfo */
    size_t      key_len;
    int64_t     since_ms;  /* of the current state: for a retired log, its retirement */
    int         op;        /* who runs it */
    int         retired;
    int         tiled;     /* its receipts must name a leaf index */
} clg_log;

typedef struct clg_list {
    const clg_log     *logs;  size_t n_logs;
    const char *const *roots; size_t n_roots;   /* SHA-256 of each public authority's key */
    int64_t            expires;                 /* seconds; the list says nothing after it */
} clg_list;

/* One receipt whose signature holds. */
typedef struct clg_receipt {
    const clg_log *log;
    int64_t        when_ms;
    int            embedded;   /* inside the certificate, as opposed to the connection or staple */
} clg_receipt;

typedef enum { CLG_EXEMPT = 0, CLG_PUBLIC, CLG_HIDDEN } clg_verdict;

#define CLG_WARN_DAYS 21

/* Days the list still speaks for, rounded up; 0 once it expired. Pure. */
int clg_days_left(const clg_list *list, time_t now);

/* The compiled list (generated: src/cert_log_known.c). Never NULL. */
const clg_list *clg_known(void);

/* 1 and *out when `sct` is a valid receipt for leaf from a log of the list. Hostile input. */
int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now,
              clg_receipt *out);

/* Pure policy: 1 when these receipts make a certificate valid for lifetime_s seconds public. */
int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s);

/* root: the end of the verified chain. scts may be NULL. Any NULL certificate => CLG_HIDDEN. */
clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts,
                      const clg_list *list, time_t now);

#endif /* FREEDOM_CERT_LOG_H */
