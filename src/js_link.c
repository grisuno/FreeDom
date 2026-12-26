/*
 * js_link -- see include/js_link.h and spec/link_sheets.md.
 */
#include "js_link.h"

#include <string.h>

#include "js_native_internal.h"
#include "js_sandbox.h"
#include "quickjs.h"

/* The hook rides as the native function's own data, never reachable from page script. */
typedef struct jl_hook { jl_reply_fn fn; void *ctx; } jl_hook;

/* R(id, status, contentType, body) -> 1 load, 0 error, -1 nothing. */
static JSValue n_reply(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                       int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    size_t hl = 0, len = 0;
    uint8_t *hb = JS_GetArrayBuffer(ctx, &hl, data[0]);
    jl_hook h;
    uint32_t id = 0;
    int32_t status = 0;
    if (hb == NULL || hl != sizeof h || argc < 4 || JS_ToUint32(ctx, &id, argv[0]) != 0
        || JS_ToInt32(ctx, &status, argv[1]) != 0) return JS_NewInt32(ctx, -1);
    memcpy(&h, hb, sizeof h);
    const char *ctype = JS_ToCString(ctx, argv[2]);
    const char *text = NULL, *body;                      /* the bytes as they came, else their text */
    if (JS_IsArrayBuffer(argv[3])) body = (const char *)JS_GetArrayBuffer(ctx, &len, argv[3]);
    else body = text = JS_ToCStringLen(ctx, &len, argv[3]);
    int r = (h.fn != NULL && ctype != NULL && body != NULL)
                ? h.fn(h.ctx, id, (int)status, ctype, body, len) : 0;
    JS_FreeCString(ctx, ctype);
    if (text != NULL) JS_FreeCString(ctx, text);
    return JS_NewInt32(ctx, r);
}

/* -> [start(id, handle, url, dest), fire(handle, ok)], the host's two entry points. */
static const char JL_SHIM[] =
    "(function(){ var g=globalThis, R=g.__linkReply; delete g.__linkReply;\n"
    "  function fire(h,type){ var el=typeof g.__wrap==='function'?g.__wrap(h):null; if(!el) return;\n"
    "    el.dispatchEvent(new g.Event(type)); }\n"
    "  var get=g.__netGet;\n"
    "  return [function(id,h,u,d){ if(typeof get!=='function') return false;\n"
    "    get(d,u,function(r){ var k=R(id,r?r.status|0:0,r?String(r.contentType||''):'',r?r.bodyRaw||String(r.body||''):'');\n"
    "      if(k>=0) fire(h,k?'load':'error'); }); return true; },\n"
    "  function(h,ok){ g.__later(function(){ fire(h,ok?'load':'error'); },0); return true; }]; })()";

/* Holds the [start, fire] pair; a "__" key, so the seal hides it like every other host key. */
#define JL_SLOT "__linkHost"

jd_status jl_install(js_context *ctx, jl_reply_fn fn, void *fn_ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *c = (JSContext *)js_context_raw(ctx);
    if (c == NULL) return JD_ERR_INTERNAL;
    jl_hook hk = { fn, fn_ctx };
    JSValue hd = JS_NewArrayBufferCopy(c, (const uint8_t *)&hk, sizeof hk);
    JSValue f = JS_NewCFunctionData(c, n_reply, 4, 0, 1, &hd);
    JS_FreeValue(c, hd);
    JSValue global = JS_GetGlobalObject(c);
    JS_DefinePropertyValueStr(c, global, "__linkReply", f, JS_PROP_CONFIGURABLE);
    JSValue pair = jn_host_eval(c, JL_SHIM, sizeof JL_SHIM - 1, "<link-shim>");
    int ok = !JS_IsException(pair);
    if (ok) ok = JS_DefinePropertyValueStr(c, global, JL_SLOT, pair, JS_PROP_CONFIGURABLE) >= 0;
    else JS_FreeValue(c, JS_GetException(c));
    JS_FreeValue(c, global);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}

/* Calls pair[which](argv) and answers whether it returned true; args are consumed. */
static int call_host(JSContext *c, uint32_t which, int argc, JSValue *argv) {
    JSValue global = JS_GetGlobalObject(c);
    JSValue pair = JS_GetPropertyStr(c, global, JL_SLOT);
    JSValue f = JS_IsObject(pair) ? JS_GetPropertyUint32(c, pair, which) : JS_UNDEFINED;
    int ok = 0;
    if (JS_IsFunction(c, f)) {
        JSValue r = JS_Call(c, f, JS_UNDEFINED, argc, argv);
        if (JS_IsException(r)) JS_FreeValue(c, JS_GetException(c));
        else ok = JS_ToBool(c, r) == 1;
        JS_FreeValue(c, r);
    }
    JS_FreeValue(c, f);
    JS_FreeValue(c, pair);
    JS_FreeValue(c, global);
    for (int i = 0; i < argc; ++i) JS_FreeValue(c, argv[i]);
    return ok ? 0 : -1;
}

int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest) {
    JSContext *c = ctx != NULL ? (JSContext *)js_context_raw(ctx) : NULL;
    if (c == NULL || url == NULL || dest == NULL) return -1;
    JSValue a[4] = { JS_NewUint32(c, id), JS_NewUint32(c, h), JS_NewString(c, url), JS_NewString(c, dest) };
    return call_host(c, 0, 4, a);
}

int jl_fire(js_context *ctx, dom_node_id h, int ok) {
    JSContext *c = ctx != NULL ? (JSContext *)js_context_raw(ctx) : NULL;
    if (c == NULL) return -1;
    JSValue a[2] = { JS_NewUint32(c, h), JS_NewBool(c, ok) };
    return call_host(c, 1, 2, a);
}
