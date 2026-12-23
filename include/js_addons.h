/* js_addons (jam_) -- navigator.mozAddonManager for addons.mozilla.org (spec/ext_prompt.md). */
#ifndef FREEDOM_JS_ADDONS_H
#define FREEDOM_JS_ADDONS_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "js_sandbox.h"

/* Installs it in a top-level document of page_url when that is the add-ons site (addon_api);
 * nothing for any other page. After jt_enable_ws. Each call records one TAB_WS_ADDONS operation, which
 * the parent judges again; answers arrive as TAB_WSE_ADDONS. 0, or -1 on error. */
int jam_install(js_context *ctx, const char *page_url);

#endif
