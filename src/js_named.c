/*
 * js_named -- see include/js_named.h and spec/js_named.md.
 */
#include "js_named.h"

#include <string.h>

#include "dom.h"
#include "js_dom.h"
#include "js_native_internal.h"

static JSClassID g_named_class, g_doc_class, g_form_class;

/* desc becomes a writable own property holding v (consumed). */
static int answer(JSContext *ctx, JSPropertyDescriptor *desc, JSValue v) {
    if (JS_IsException(v)) return -1;
    if (JS_IsUndefined(v) || JS_IsNull(v)) { JS_FreeValue(ctx, v); return 0; }
    if (desc == NULL) { JS_FreeValue(ctx, v); return 1; }
    desc->flags = JS_PROP_CONFIGURABLE | JS_PROP_WRITABLE;
    desc->value = v;
    desc->getter = desc->setter = JS_UNDEFINED;
    return 1;
}

/* A host function of the window by its own name, or undefined. Never a lookup through the prototypes: those
 * ask here again, without end once the page removed it. */
static JSValue host_fn(JSContext *ctx, const char *name) {
    JSValue g = JS_GetGlobalObject(ctx), f = JS_UNDEFINED;
    JSAtom a = JS_NewAtom(ctx, name);
    JSPropertyDescriptor d;
    if (a != JS_ATOM_NULL && JS_GetOwnProperty(ctx, &d, g, a) > 0) {
        if (JS_IsFunction(ctx, d.value)) f = JS_DupValue(ctx, d.value);
        JS_FreeValue(ctx, d.value);
        JS_FreeValue(ctx, d.getter);
        JS_FreeValue(ctx, d.setter);
    }
    JS_FreeAtom(ctx, a);
    JS_FreeValue(ctx, g);
    return f;
}

/* __namedOf(what, object, name): what the live tree calls by that name; undefined before the page is ready. */
static JSValue ask(JSContext *ctx, int what, JSValueConst obj, JSAtom prop) {
    JSValue f = host_fn(ctx, "__namedOf"), r = JS_UNDEFINED;
    if (JS_IsFunction(ctx, f)) {
        JSValue a[3] = { JS_NewInt32(ctx, what), JS_DupValue(ctx, obj), JS_AtomToString(ctx, prop) };
        r = JS_Call(ctx, f, JS_UNDEFINED, 3, a);
        for (int i = 0; i < 3; ++i) JS_FreeValue(ctx, a[i]);
    }
    JS_FreeValue(ctx, f);
    return r;
}

/* An own name of a form or of the document. A platform member always wins: markup never replaces one. */
static int member_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop) {
    JSValue key = JS_AtomToValue(ctx, prop);
    int is_name = JS_IsString(key);
    JS_FreeValue(ctx, key);
    if (!is_name) return 0;
    JSValue up = JS_GetPrototype(ctx, obj);
    int known = JS_IsObject(up) ? JS_HasProperty(ctx, up, prop) : 1;
    JS_FreeValue(ctx, up);
    if (known != 0) return known < 0 ? -1 : 0;
    return answer(ctx, desc, ask(ctx, JS_GetClassID(obj) == g_form_class, obj, prop));
}

static JSClassExoticMethods MEMBER_EXOTIC = { .get_own_property = member_own };
static const JSClassDef DOC_CLASS = { .class_name = "HTMLDocument", .exotic = &MEMBER_EXOTIC };
static const JSClassDef FORM_CLASS = { .class_name = "HTMLFormElement", .exotic = &MEMBER_EXOTIC };

/* (form, proto) -> a fresh object of that kind. */
static JSValue m_named_obj(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc < 2) return JS_ThrowTypeError(ctx, "2 arguments required");
    return JS_NewObjectProtoClass(ctx, argv[1], JS_ToBool(ctx, argv[0]) ? g_form_class : g_doc_class);
}

int jnm_prepare(js_context *jc) {
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSRuntime *rt = JS_GetRuntime(ctx);
    jn_class_id(rt, &g_doc_class);
    jn_class_id(rt, &g_form_class);
    if ((!JS_IsRegisteredClass(rt, g_doc_class) && JS_NewClass(rt, g_doc_class, &DOC_CLASS) != 0)
        || (!JS_IsRegisteredClass(rt, g_form_class) && JS_NewClass(rt, g_form_class, &FORM_CLASS) != 0)) return -1;
    JSValue g = JS_GetGlobalObject(ctx);
    int rc = JS_DefinePropertyValueStr(ctx, g, "__namedObj", JS_NewCFunction(ctx, m_named_obj, "", 2), JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, g);
    return rc < 0 ? -1 : 0;
}

static int named_own(JSContext *ctx, JSPropertyDescriptor *desc, JSValueConst obj, JSAtom prop) {
    const jd_opaque *op = (const jd_opaque *)JS_GetContextOpaque(ctx);
    if (op == NULL || op->idx == NULL) return 0;
    JSValue key = JS_AtomToValue(ctx, prop);
    int is_name = JS_IsString(key);
    JS_FreeValue(ctx, key);
    if (!is_name) return 0;
    const char *id = JS_AtomToCString(ctx, prop);
    if (id == NULL) return -1;
    dom_node_id n = (id[0] != '\0') ? dom_get_tree_by_id(op->idx, id) : DOM_NODE_NONE;
    JS_FreeCString(ctx, id);
    if (n == DOM_NODE_NONE) return answer(ctx, desc, ask(ctx, 2, obj, prop));
    if (desc == NULL) return 1;
    JSValue wrap = host_fn(ctx, "__wrap");
    JSValue arg = JS_NewUint32(ctx, n);
    JSValue el = JS_IsFunction(ctx, wrap) ? JS_Call(ctx, wrap, JS_UNDEFINED, 1, &arg) : JS_UNDEFINED;
    JS_FreeValue(ctx, wrap);
    return answer(ctx, desc, el);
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
    /* From here on the tree is the page's: names resolve. */
    JSValue mk = JS_GetPropertyStr(ctx, g, "__namedMake");
    if (JS_IsFunction(ctx, mk)
        && JS_DefinePropertyValueStr(ctx, g, "__namedOf", JS_Call(ctx, mk, JS_UNDEFINED, 0, NULL), JS_PROP_CONFIGURABLE) < 0) rc = -1;
    JS_FreeValue(ctx, mk);
    JS_FreeValue(ctx, g);
    if (rc != 0 && JS_HasException(ctx)) JS_FreeValue(ctx, JS_GetException(ctx));
    return rc;
}
