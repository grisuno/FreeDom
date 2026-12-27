/*
 * js_csp -- see include/js_csp.h and spec/csp.md.
 */
#include "js_csp.h"

#include <string.h>

#include "csp_match.h"
#include "quickjs.h"

enum { ASK_SCRIPT = 0, ASK_INLINE, ASK_CONNECT, ASK_WORKER, ASK_FRAME, ASK_FORM };

/* (url or code, nonce, inserted) -> whether the policy in data[0] of the page data[1] admits it. */
static JSValue m_ask(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv, int magic, JSValueConst *data) {
    (void)self;
    size_t n = 0;
    const char *what = argc > 0 ? JS_ToCStringLen(ctx, &n, argv[0]) : NULL;
    const char *nonce = argc > 1 && JS_IsString(argv[1]) ? JS_ToCString(ctx, argv[1]) : NULL;
    const char *list = JS_ToCString(ctx, data[0]), *page = JS_ToCString(ctx, data[1]);
    const cspm_asker who = { nonce, argc > 2 && JS_ToBool(ctx, argv[2]) > 0 };
    int ok = 0;
    if (what != NULL && list != NULL && page != NULL)
        ok = magic == ASK_INLINE ? cspm_inline_ok(list, CSPM_SCRIPT, what, n, &who)
           : cspm_url_ok(list, magic == ASK_CONNECT ? CSPM_CONNECT : magic == ASK_WORKER ? CSPM_WORKER
                               : magic == ASK_FRAME ? CSPM_FRAME : magic == ASK_FORM ? CSPM_FORM : CSPM_SCRIPT, what, page, &who, 0);
    JS_FreeCString(ctx, page);
    JS_FreeCString(ctx, list);
    JS_FreeCString(ctx, nonce);
    JS_FreeCString(ctx, what);
    return JS_NewBool(ctx, ok);
}

int jcsp_install(js_context *jc, const char *list, const char *self) {
    static const char *const NAME[] = { "__cspScript", "__cspInline", "__cspConnect", "__cspWorker", "__cspFrame", "__cspForm" };
    if (list == NULL) return 0;
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JS_SetCodeGeneration(ctx, (cspm_eval_ok(list) ? JS_CODEGEN_EVAL : 0) | (cspm_wasm_ok(list) ? JS_CODEGEN_WASM : 0));
    JSValue g = JS_GetGlobalObject(ctx);
    JSValue d[2] = { JS_NewString(ctx, list), JS_NewString(ctx, self != NULL ? self : "") };
    int rc = JS_IsException(d[0]) || JS_IsException(d[1]) ? -1 : 0;
    for (int i = 0; rc == 0 && i < (int)(sizeof NAME / sizeof NAME[0]); ++i)
        if (JS_DefinePropertyValueStr(ctx, g, NAME[i], JS_NewCFunctionData(ctx, m_ask, 1, i, 2, d), JS_PROP_CONFIGURABLE) < 0) rc = -1;
    JS_FreeValue(ctx, d[0]);
    JS_FreeValue(ctx, d[1]);
    JS_FreeValue(ctx, g);
    return rc;
}
