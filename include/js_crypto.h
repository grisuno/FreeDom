/* js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md). */
#ifndef FREEDOM_JS_CRYPTO_H
#define FREEDOM_JS_CRYPTO_H
#ifdef __cplusplus
#error "Freedom is C-only"
#endif
#include "quickjs.h"

/* Defines crypto.subtle (a SubtleCrypto), and the SubtleCrypto/CryptoKey interfaces on the global.
 * digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */
int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn);

#endif
