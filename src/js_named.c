/*
 * js_named -- see include/js_named.h and spec/js_named.md.
 */
#include "js_named.h"

#include <string.h>

#include "dom.h"
#include "js_dom.h"
#include "js_native_internal.h"

static JSClassID g_named_class;

static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop) {
    (void)obj;
    const jd_opaque *op = (const jd_opaque *)JS_GetContextOpaque(ctx);
    if (op == NULL || op->idx == NULL) return 0;
    JSValue key = JS_AtomToValue(ctx, prop);
    int is_name = JS_IsString(key);
    JS_FreeValue(ctx, key);
    if (!is_name) return 0;
    const char *id = JS_AtomToCString(ctx, prop);
    if (id == NULL) return -1;
    dom_node_id n = (id[0] != '\0') ? dom_get_connected_by_id(op->idx, id) : DOM_NODE_NONE;
    JS_FreeCString(ctx, id);
    if (n == DOM_NODE_NONE) return 0;
    if (desc == NULL) return 1;
    JSValue g = JS_GetGlobalObject(ctx);
    JSValue wrap = JS_GetPropertyStr(ctx, g, "__wrap");
    JSValue arg = JS_NewUint32(ctx, n);
    JSValue el = JS_Call(ctx, wrap, JS_UNDEFINED, 1, &arg);
    JS_FreeValue(ctx, wrap);
    JS_FreeValue(ctx, g);
    if (JS_IsException(el)) return -1;
    desc->flags = JS_PROP_CONFIGURABLE | JS_PROP_WRITABLE;
    desc->value = el;
    desc->getter = JS_UNDEFINED;
    desc->setter = JS_UNDEFINED;
    return 1;
}

static JSClassExoticMethods NAMED_EXOTIC = { .get_own_property = named_own };
static const JSClassDef NAMED_CLASS = { .class_name = "WindowProperties", .exotic = &NAMED_EXOTIC };

int jnm_install(js_context *jc) {
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSRuntime *rt = JS_GetRuntime(ctx);
    jn_class_id(rt, &g_named_class);
    if (!JS_IsRegisteredClass(rt, g_named_class) && JS_NewClass(rt, g_named_class, &NAMED_CLASS) != 0) return -1;
    JSValue g = JS_GetGlobalObject(ctx);
    JSValue win = JS_GetPrototype(ctx, g);             /* Window.prototype */
    int rc = -1;
    if (JS_IsObject(win)) {
        JSValue up = JS_GetPrototype(ctx, win);
        if (JS_GetClassID(up) == g_named_class) {
            rc = 0;
        } else {
            JSValue named = JS_NewObjectProtoClass(ctx, up, g_named_class);
            if (!JS_IsException(named) && JS_SetPrototype(ctx, win, named) >= 0) rc = 0;
            JS_FreeValue(ctx, named);
        }
        JS_FreeValue(ctx, up);
    }
    JS_FreeValue(ctx, win);
    JS_FreeValue(ctx, g);
    if (rc != 0 && JS_HasException(ctx)) JS_FreeValue(ctx, JS_GetException(ctx));
    return rc;
}
