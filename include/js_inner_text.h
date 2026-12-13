/* js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). */
#ifndef FREEDOM_JS_INNER_TEXT_H
#define FREEDOM_JS_INNER_TEXT_H

#include "js_sandbox.h"

/* Defines the host-private __innerText(el) and __setInnerText(el, text). 0 or -1. */
int jit_install(js_context *ctx);

#endif
