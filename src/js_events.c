/*
 * js_events.c -- click / submit / input / mouse event entry points from the host.
 * Split out of js_dom.c (anti-monolith clause, CLAUDE.md 3.4); contract in
 * include/js_dom.h and spec/js_dom.md.
 */
#define _GNU_SOURCE

#include "js_dom.h"

#include "dom.h"
#include "freebug.h"
#include "html_parse.h"
#include "js_sandbox.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quickjs.h"
#include "js_dom_internal.h"
#include "js_native_internal.h"

/* --- click events (Stage 4 dispatcher keystone) --- */

struct jd_click_state {
    int installed; /* nonzero after jd_install_events succeeds */
};

jd_click_state *jd_click_state_new(void) {
    jd_click_state *s = (jd_click_state *)calloc(1, sizeof *s);
    return s;
}

void jd_click_state_free(jd_click_state *s) {
    free(s);
}

jd_status jd_install_events(js_context *ctx, jd_click_state *state) {
    if (ctx == NULL || state == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    jd_opaque *o = jd_opaque_get(jsctx);
    if (o == NULL) return JD_ERR_INTERNAL;
    o->click = state;
    state->installed = 1;
    return JD_OK;
}

/* Runs one engine event-dispatch expression and maps its result to the C
 * contract: 1 = default action proceeds, 0 = a listener called preventDefault().
 * Fail-open: an exception or a non-number result lets the action proceed. */
static int jd_eval_default_action(JSContext *jsctx, const char *src, size_t n,
                                  const char *tag) {
    JSValue r = jn_host_eval(jsctx, src, n, tag);
    int default_action = 1;
    if (!JS_IsException(r)) {
        int32_t v = 1;
        if (JS_ToInt32(jsctx, &v, r) == 0) default_action = (v != 0) ? 1 : 0;
    } else {
        JS_FreeValue(jsctx, JS_GetException(jsctx));
    }
    JS_FreeValue(jsctx, r);
    return default_action;
}

int jd_fire_click(js_context *ctx, dom_node_id node_id) {
    return jd_fire_click_at(ctx, node_id, 0, 0);
}

int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y) {
    if (ctx == NULL || node_id == DOM_NODE_NONE) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    char src[160];
    int n = snprintf(src, sizeof src,
                     "__topEvent(%u,\"click\",{clientX:%d,clientY:%d,screenX:%d,screenY:%d,button:0,buttons:0})",
                     (unsigned)node_id, client_x, client_y, client_x, client_y);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    return jd_eval_default_action(jsctx, src, (size_t)n, "<click-fire>");
}

/* Fires the submit event for form_node_id. Returns 0 if preventDefault() was
 * called, 1 if the default action should proceed. */
int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from) {
    if (ctx == NULL || form_node_id == DOM_NODE_NONE || from == DOM_NODE_NONE) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    char src[160];
    int n = snprintf(src, sizeof src, "typeof __fireSubmit==='function'?__fireSubmit(%u,%u)"
                     ":__topEvent(%u,\"submit\",null)",
                     (unsigned)form_node_id, (unsigned)from, (unsigned)form_node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    return jd_eval_default_action(jsctx, src, (size_t)n, "<submit-fire>");
}

int jd_fire_submit(js_context *ctx, dom_node_id form_node_id) {
    if (ctx == NULL || form_node_id == DOM_NODE_NONE) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    char src[64];
    int n = snprintf(src, sizeof src, "__topEvent(%u,\"submit\",null)", (unsigned)form_node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    return jd_eval_default_action(jsctx, src, (size_t)n, "<submit-fire>");
}

/* Fires a generic DOM event on node_id by calling
 * __dispatchEvent(node_id, event_type, {key, keyCode, value}).
 * Returns 1 if the default action should proceed, 0 if a handler called
 * preventDefault(). Fail-open: if anything goes wrong, action proceeds.
 * The key and value strings travel as JS values, never as source. */
/* Calls the host function `name` (a private member of __G) with args it takes over; *out gets its
 * integer result, or `fallback`. Text travels as a value, never spliced into source: any length, no
 * escaping. */
static int32_t jd_call_host(JSContext *jsctx, const char *name, int argc, JSValue *argv, int32_t fallback) {
    char src[64];
    int n = snprintf(src, sizeof src, "__G.%s", name);
    int32_t v = fallback;
    if (n > 0 && (size_t)n < sizeof src) {
        JSValue fn = jn_host_eval(jsctx, src, (size_t)n, "<host-fn>");
        JSValue r = JS_IsFunction(jsctx, fn)
                  ? JS_Call(jsctx, fn, JS_UNDEFINED, argc, (JSValueConst *)argv) : JS_UNDEFINED;
        if (JS_IsException(r)) JS_FreeValue(jsctx, JS_GetException(jsctx));
        else if (!JS_IsUndefined(r) && JS_ToInt32(jsctx, &v, r) != 0) v = fallback;
        JS_FreeValue(jsctx, r);
        JS_FreeValue(jsctx, fn);
    }
    for (int i = 0; i < argc; ++i) JS_FreeValue(jsctx, argv[i]);
    return v;
}

void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms, double elapsed_ms) {
    JSContext *jsctx = ctx != NULL ? (JSContext *)js_context_raw(ctx) : NULL;
    if (jsctx == NULL) return;
    JSValue a[7] = { JS_NewUint32(jsctx, node), JS_NewInt32(jsctx, after), JS_NewInt32(jsctx, ev), JS_NewInt32(jsctx, anim),
                     JS_NewUint32(jsctx, what), JS_NewFloat64(jsctx, after_ms), JS_NewFloat64(jsctx, elapsed_ms) };
    (void)jd_call_host(jsctx, "__hostMotion", 7, a, 0);
}

int jd_wants_motion(js_context *ctx) {
    JSContext *jsctx = ctx != NULL ? (JSContext *)js_context_raw(ctx) : NULL;
    return jsctx != NULL && jd_call_host(jsctx, "__hostMotionWanted", 0, NULL, 0) != 0;
}

/* One key of the window (spec/js_dom.md 7d). "hostkey": sent to document.activeElement, where
 * `value` is the character it types ("" for a named key) and a text control edits itself.
 * "hostedit": the window edits the control `node` and `value` is its text after the key (for
 * key "Paste", "Cut", "Undo" and "Redo" no key event is sent). After "hostedit" and "hostcaret"
 * the key may carry the window's selection, "key\tstart\tend" in UTF-16 units; an empty key is the
 * selection alone;
 * "hostselect": the option number key_code of the select `node` was picked.
 * "hostmedia": the browser's controls of the media element `node`: key_code -1 = the button, 0-10000 =
 * a place on its track, -2 = mute, 20000-30000 = the volume, -3 = fullscreen.
 * "hostselection": the user selected the text `value` from `node` on (spec/text_select.md).
 * "hostcaret": a key there that changes no text (arrows, Tab). "hostkeyup": the key was released.
 * 0 cancelled, 1 not cancelled, 2 taken by a text control (the window then neither scrolls nor runs
 * a shortcut for it). */
static int jd_fire_host_key(JSContext *jsctx, dom_node_id node, const char *type, const char *key,
                            int key_code, const char *value) {
    JSValue a[5];
    a[0] = JS_NewString(jsctx, type + 4);                     /* key | edit | caret | keyup */
    a[1] = (node == DOM_NODE_NONE) ? JS_NULL : JS_NewUint32(jsctx, node);
    a[2] = JS_NewString(jsctx, key != NULL ? key : "");
    a[3] = JS_NewInt32(jsctx, key_code);
    a[4] = (value != NULL) ? JS_NewString(jsctx, value) : JS_NULL;
    int32_t v = jd_call_host(jsctx, "__hostKey", 5, a, 1);
    return (v < 0 || v > 2) ? 1 : (int)v;
}

int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,
                  const char *key, int key_code,
                  const char *value) {
    if (ctx == NULL || event_type == NULL) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    if (strncmp(event_type, "host", 4) == 0)
        return jd_fire_host_key(jsctx, node_id, event_type, key, key_code, value);
    if (node_id == DOM_NODE_NONE) return 1;

    /* The window's focus moves the document's, with the events that go with it. */
    if (strcmp(event_type, "focus") == 0 || strcmp(event_type, "blur") == 0) {
        const char *fn = (event_type[0] == 'f') ? "__elFocus" : "__elBlur";
        char fsrc[160];
        int fl = snprintf(fsrc, sizeof fsrc, "(function(){ var e=__G.__wrap(%u); if(e&&__G.%s) __G.%s(e); return 1; })()",
                          (unsigned)node_id, fn, fn);
        if (fl < 0 || (size_t)fl >= sizeof fsrc) return 1;
        return jd_eval_default_action(jsctx, fsrc, (size_t)fl, "<host-focus>");
    }

    /* Sanitise the event_type string: must be a simple identifier (no injection). */
    for (const char *p = event_type; *p != '\0'; ++p) {
        if (!((*p >= 'a' && *p <= 'z') || *p == '_')) return 1;
    }

    JSValue props = JS_NewObject(jsctx);
    if (JS_IsException(props)) { JS_FreeValue(jsctx, JS_GetException(jsctx)); return 1; }
    /* An empty value is a value (the field was emptied); only NULL means "none". */
    if (key != NULL && key[0] != '\0') JS_SetPropertyStr(jsctx, props, "key", JS_NewString(jsctx, key));
    if (value != NULL) JS_SetPropertyStr(jsctx, props, "value", JS_NewString(jsctx, value));
    if (value == NULL || (key != NULL && key[0] != '\0'))
        JS_SetPropertyStr(jsctx, props, "keyCode", JS_NewInt32(jsctx, key_code));
    JSValue a[3] = { JS_NewUint32(jsctx, node_id), JS_NewString(jsctx, event_type), props };
    return jd_call_host(jsctx, "__topEvent", 3, a, 1) != 0;
}

dom_node_id jd_focus_node(js_context *ctx) {
    JSContext *jsctx = (ctx != NULL) ? (JSContext *)js_context_raw(ctx) : NULL;
    if (jsctx == NULL) return DOM_NODE_NONE;
    static const char src[] = "__G.__focusNode?__G.__focusNode():-1";
    JSValue r = jn_host_eval(jsctx, src, sizeof src - 1, "<focus-node>");
    double v = -1.0;
    if (JS_IsException(r)) JS_FreeValue(jsctx, JS_GetException(jsctx));
    else if (JS_ToFloat64(jsctx, &v, r) != 0) v = -1.0;
    JS_FreeValue(jsctx, r);
    return (v >= 0.0 && v <= (double)INT32_MAX) ? (dom_node_id)v : DOM_NODE_NONE;
}

int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id,
                        const char *event_type,
                        int client_x, int client_y, int button) {
    if (ctx == NULL || node_id == DOM_NODE_NONE || event_type == NULL) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;

    /* Sanitise the event_type string: a comma-separated list of lowercase names. */
    if (strlen(event_type) > 64) return 1;
    for (const char *p = event_type; *p != '\0'; ++p) {
        if (!((*p >= 'a' && *p <= 'z') || *p == '_' || *p == ',')) return 1;
    }

    /* One user action can be several events (a press is pointerdown then mousedown, as in
     * Firefox). `buttons` is the worker's pressed state: set by a down, cleared after an up.
     * The default action survives only if no event in the list cancelled it. */
    char src[1536];
    int n = snprintf(src, sizeof src,
        "(function(){ var b=__G.__ptrButtons|0, ok=true, bit=%d;"
        " \"%s\".split(',').forEach(function(t){ if(!t) return;"
        "  var up=(t==='mouseup'||t==='pointerup');"
        "  if(t==='mousedown'||t==='pointerdown') b=bit;"
        "  var o={clientX:%d,clientY:%d,screenX:%d,screenY:%d,button:%d,buttons:up?0:b};"
        "  var ptr=t.indexOf('pointer')===0;"
        "  if(ptr){ o.pointerId=0; o.pointerType='mouse'; o.isPrimary=true;"
        "   o.width=1; o.height=1; o.pressure=o.buttons?0.5:0; }"
        /* Only a press, a release and what they add up to name a button (UI Events 3.5): -1 for any
         * other pointer event, 0 for a mouse one. */
        "  if(!/(down|up|click|menu)$/.test(t)) o.button=ptr?-1:0;"
        "  var d0=__topEvent(%u,t,o); if(!d0) ok=false; if(up) b=0;"
        "  if(t==='mousedown'&&d0&&typeof __G.__focusFromPointer==='function') __G.__focusFromPointer(__G.__wrap(%u)); });"
        " __G.__ptrButtons=b; return ok; })()",
        button == 2 ? 2 : 1, event_type, client_x, client_y, client_x, client_y, button, (unsigned)node_id, (unsigned)node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;

    return jd_eval_default_action(jsctx, src, (size_t)n, "<mouse-event>");
}
