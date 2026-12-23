#ifndef FREEDOM_WEB_STORE_H
#define FREEDOM_WEB_STORE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * web_store (cws_) -- the Chrome Web Store, where Chrome and Brave get their extensions: which
 * extension a store page is about, where its package is, and whether a CRX3 package is signed by the
 * key its id names. Pure (no I/O). The bytes are hostile. Contract: spec/web_store.md.
 */

#include <stddef.h>
#include <stdint.h>

#define CWS_ID_LEN      32u
#define CWS_URL_MAX     320u
#define CWS_MAX_PROOFS  16u     /* signatures looked at in one package */

typedef enum cws_status {
    CWS_OK = 0,
    CWS_ERR_FORMAT,     /* not a CRX3 package */
    CWS_ERR_SIGNATURE   /* no valid signature by the key its id names */
} cws_status;

/* The extension a store page is about: 1 and its id (NUL-terminated), else 0 and "". */
int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]);

/* Where the package of that extension is served. 0, or -1 (not an id, no room). */
int cws_crx_url(const char *id, char *out, size_t cap);

/* The id a CRX3 package claims, unverified: 1, or 0 and "". */
int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);

/* The id a CRX3 package is proven to have; out is "" unless CWS_OK. */
cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]);

#endif /* FREEDOM_WEB_STORE_H */
