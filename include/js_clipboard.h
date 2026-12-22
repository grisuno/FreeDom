/* js_clipboard (jcb_) -- a page puts text on the clipboard (spec/js_clipboard.md). */
#ifndef FREEDOM_JS_CLIPBOARD_H
#define FREEDOM_JS_CLIPBOARD_H

#include "js_sandbox.h"

/* navigator.clipboard.write/writeText, ClipboardItem and execCommand('copy'|'cut') for a page with the
 * network granted: each records one TAB_WS_CLIPBOARD operation, which the parent judges again.
 * Reading stays refused. After the window shims, before the seal. 0 or -1. */
int jcb_install(js_context *ctx);

#endif
