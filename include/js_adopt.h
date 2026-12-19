/*
 * js_adopt -- constructable stylesheets and adoptedStyleSheets (spec/js_adopt.md).
 *
 * A page (or an extension's content script) builds CSSStyleSheet objects and adopts them on the
 * document or on a shadow root. The text is the page's own CSS: it reaches the cascade the same
 * way an inline <style> does, after the document's sheets, never with any new capability.
 */
#ifndef FREEDOM_JS_ADOPT_H
#define FREEDOM_JS_ADOPT_H

#include <stddef.h>

#include "js_sandbox.h"

/* Upper bound of adopted CSS per page; past it the adopted text is dropped whole (fail closed). */
#define JAD_MAX_BYTES ((size_t)8 << 20)

/* Installs CSSStyleSheet's constructor and the adoptedStyleSheets accessors. 0 or -1. */
int jad_install(js_context *ctx);

/* Asks whether any adopted list or sheet changed since the last call. 1 = changed: *out holds the
 * composed text (owned, NUL-terminated, possibly empty: *out may be NULL with *len 0); 0 = no
 * change (nothing allocated). Shadow-root sheets come out rewritten to their scope. */
int jad_take(js_context *ctx, char **out, size_t *len);

#endif
