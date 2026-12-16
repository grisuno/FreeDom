/* js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md). */
#ifndef FREEDOM_JS_WEBAUTHN_H
#define FREEDOM_JS_WEBAUTHN_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/* Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the
 * CredentialsContainer members. Requires navigator.credentials (jrf_install). 0, or -1. */
int jwa_install(js_context *ctx);

#endif
