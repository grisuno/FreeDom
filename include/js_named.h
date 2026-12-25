/*
 * js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md).
 *
 * `menu.hidden = true` with <div id=menu> and no variable of that name: the element answers from an
 * object on Window's prototype chain, so a variable, a function or any property of the page or of
 * the platform always wins, and an unknown name is still a ReferenceError.
 */
#ifndef FREEDOM_JS_NAMED_H
#define FREEDOM_JS_NAMED_H

#include "js_sandbox.h"

/* Call after jn_seal, once the interface chains are final; again is a no-op. 0 or -1. */
int jnm_install(js_context *ctx);

/* Before the document shim: what it builds forms and the document from, so document.login.user answers the
 * field (HTML 3.1.7, 4.10.3). Names resolve once jnm_install ran. 0, or -1. */
int jnm_prepare(js_context *ctx);

#endif
