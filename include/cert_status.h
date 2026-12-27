#ifndef FREEDOM_CERT_STATUS_H
#define FREEDOM_CERT_STATUS_H
#ifdef __cplusplus
#error "Freedom is pure C11"
#endif
/*
 * cert_status -- what a stapled OCSP response says about the server's certificate
 * (spec/cert_status.md). Trusted side only. Never contacts the authority: that would tell it
 * which site is being visited.
 */
#include <stddef.h>
#include <time.h>
#include <openssl/ssl.h>
#include "cert_log.h"

#define CST_MAX_BYTES (64u * 1024u)

typedef enum { CST_NONE = 0, CST_GOOD, CST_REVOKED, CST_INVALID } cst_verdict;

/* Judges the DER response `der` (NULL or n == 0 => CST_NONE) for `leaf`. chain: the verified
 * chain, leaf first; store: the trusted roots the responder must lead to. Hostile input. */
cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain,
                      X509_STORE *store, time_t now);

/* 1 when the certificate demands a staple (RFC 7633). NULL => 0. */
int cst_must_staple(const X509 *leaf);

/* Pure policy: 1 when a connection with this verdict is refused. */
int cst_refuses(cst_verdict v, int must_staple);

/* Why a certificate that verified was still refused. */
typedef enum { CST_ADMITTED = 0, CST_BY_AUTHORITY, CST_NO_STAPLE, CST_NOT_PUBLIC } cst_refusal;

/* Judges every full handshake of ctx: the staple, then the public logs of `logs`
 * (spec/cert_log.md). A refusal aborts it before any request is sent and writes *refused, which
 * must outlive the handshake and is never touched after it. */
void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused);

#endif /* FREEDOM_CERT_STATUS_H */
