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
                     "__dispatchEvent(%u,\"click\",{clientX:%d,clientY:%d,screenX:%d,screenY:%d,button:0,buttons:0})",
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
                     ":__dispatchEvent(%u,\"submit\",null)",
                     (unsigned)form_node_id, (unsigned)from, (unsigned)form_node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    return jd_eval_default_action(jsctx, src, (size_t)n, "<submit-fire>");
}

int jd_fire_submit(js_context *ctx, dom_node_id form_node_id) {
    if (ctx == NULL || form_node_id == DOM_NODE_NONE) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    char src[64];
    int n = snprintf(src, sizeof src, "__dispatchEvent(%u,\"submit\",null)", (unsigned)form_node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    return jd_eval_default_action(jsctx, src, (size_t)n, "<submit-fire>");
}

/* Escapes a string for safe interpolation into JS double-quoted string literal:
 * replaces backslash with \\ and double-quote with \". Returns number of bytes
 * written. Truncates if dst is too small (intended for bounded stack buffers). */
static size_t jd_escape_js_str(const char *src, char *dst, size_t dstsz) {
    size_t pos = 0;
    if (dstsz == 0) return 0;
    for (const char *p = src; *p != '\0' && pos + 6 < dstsz; ++p) {
        unsigned char c = (unsigned char)*p;
        if (c < 0x20) {  /* control chars: skip */
            continue;
        } else if (c == '\\' || c == '"') {
            if (pos + 2 >= dstsz) break;
            dst[pos++] = '\\';
            dst[pos++] = c;
        } else {
            dst[pos++] = c;
        }
    }
    dst[pos] = '\0';
    return pos;
}

/* Fires a generic DOM event on node_id by calling
 * __dispatchEvent(node_id, event_type, {key, keyCode, value}).
 * Returns 1 if the default action should proceed, 0 if a handler called
 * preventDefault(). Fail-open: if anything goes wrong, action proceeds.
 * The key and value strings are escaped before interpolation into JS source
 * (defence in depth: the data comes from the trusted GUI, but a hostile
 * keyboard/input value must not be able to inject code). */
/* One key from the host, sent to document.activeElement (the frame keyboard, spec/js_dom.md 7d):
 * keydown, keypress for a character, the default action -- a text control edits its value and
 * fires `input` -- unless a handler cancelled, then keyup. `text` is the character it types ("" for
 * a named key). */
static int jd_fire_host_key(JSContext *jsctx, const char *key, int key_code, const char *text) {
    char ek[128], et[64];
    jd_escape_js_str(key != NULL ? key : "", ek, sizeof ek);
    jd_escape_js_str(text != NULL ? text : "", et, sizeof et);
    char src[1536];
    int n = snprintf(src, sizeof src,
        "(function(k,c,t){ var d=__G.document, el=d.activeElement||d.body; if(!el||el._h===undefined) return 1;"
        "  var h=el._h, ok=__dispatchEvent(h,'keydown',{key:k,keyCode:c,which:c,charCode:0});"
        "  if(ok&&t) ok=__dispatchEvent(h,'keypress',{key:k,keyCode:c,which:c,charCode:t.charCodeAt(0)});"
        "  if(ok&&__G.__isTextControl&&__G.__isTextControl(el)){ var v=String(el.value==null?'':el.value), nv=null, it='';"
        "    if(k==='Backspace'){ if(v.length){ nv=v.slice(0,-1); it='deleteContentBackward'; } }"
        "    else if(t){ nv=v+t; it='insertText'; }"
        "    if(nv!==null){ __G.__hostSetValue(el,nv); __dispatchEvent(h,'input',{data:t||null,inputType:it,value:nv}); } }"
        "  __dispatchEvent(h,'keyup',{key:k,keyCode:c,which:c,charCode:0});"
        "  return !ok?0:((__G.__isTextControl&&__G.__isTextControl(el))?2:1); })(\"%s\",%d,\"%s\")",
        ek, key_code, et);
    if (n < 0 || (size_t)n >= sizeof src) return 1;
    /* 0 cancelled, 1 not cancelled, 2 taken by a focused text control (the window then neither
     * scrolls nor runs a shortcut for it). */
    JSValue r = jn_host_eval(jsctx, src, (size_t)n, "<host-key>");
    int32_t v = 1;
    if (JS_IsException(r)) JS_FreeValue(jsctx, JS_GetException(jsctx));
    else if (JS_ToInt32(jsctx, &v, r) != 0 || v < 0 || v > 2) v = 1;
    JS_FreeValue(jsctx, r);
    return (int)v;
}

int jd_fire_event(js_context *ctx, dom_node_id node_id,
                  const char *event_type,
                  const char *key, int key_code,
                  const char *value) {
    if (ctx == NULL || event_type == NULL) return 1;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 1;
    if (strcmp(event_type, "hostkey") == 0) return jd_fire_host_key(jsctx, key, key_code, value);
    if (node_id == DOM_NODE_NONE) return 1;

    /* Sanitise the event_type string: must be a simple identifier (no injection). */
    for (const char *p = event_type; *p != '\0'; ++p) {
        if (!((*p >= 'a' && *p <= 'z') || *p == '_')) return 1;
    }

    /* Escape key and value strings to prevent JS injection. */
    char escaped_key[128];
    char escaped_val[512];
    if (key != NULL) jd_escape_js_str(key, escaped_key, sizeof escaped_key);
    else escaped_key[0] = '\0';
    if (value != NULL) jd_escape_js_str(value, escaped_val, sizeof escaped_val);
    else escaped_val[0] = '\0';

    /* Build: __dispatchEvent(NODE_ID, "event_type", {key: "...", keyCode: N, value: "..."}) */
    char src[1536];
    int n;
    /* An empty value is a value (the field was emptied); only NULL means "none". */
    if (key != NULL && key[0] != '\0' && value != NULL) {
        n = snprintf(src, sizeof src,
            "__dispatchEvent(%u,\"%s\",{key:\"%s\",keyCode:%d,value:\"%s\"})",
            (unsigned)node_id, event_type, escaped_key, key_code, escaped_val);
    } else if (key != NULL && key[0] != '\0') {
        n = snprintf(src, sizeof src,
            "__dispatchEvent(%u,\"%s\",{key:\"%s\",keyCode:%d})",
            (unsigned)node_id, event_type, escaped_key, key_code);
    } else if (value != NULL) {
        n = snprintf(src, sizeof src,
            "__dispatchEvent(%u,\"%s\",{value:\"%s\"})",
            (unsigned)node_id, event_type, escaped_val);
    } else {
        n = snprintf(src, sizeof src,
            "__dispatchEvent(%u,\"%s\",{keyCode:%d})",
            (unsigned)node_id, event_type, key_code);
    }
    if (n < 0 || (size_t)n >= sizeof src) return 1;

    return jd_eval_default_action(jsctx, src, (size_t)n, "<event-fire>");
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
        "(function(){ var b=__G.__ptrButtons|0, ok=true;"
        " \"%s\".split(',').forEach(function(t){ if(!t) return;"
        "  var up=(t==='mouseup'||t==='pointerup');"
        "  if(t==='mousedown'||t==='pointerdown') b=1;"
        "  var o={clientX:%d,clientY:%d,screenX:%d,screenY:%d,button:%d,buttons:up?0:b};"
        "  if(t.indexOf('pointer')===0){ o.pointerId=1; o.pointerType='mouse'; o.isPrimary=true;"
        "   o.width=1; o.height=1; o.pressure=o.buttons?0.5:0; }"
        "  if(t==='pointermove') o.button=-1; else if(t==='mousemove') o.button=0;"
        "  var d0=__dispatchEvent(%u,t,o); if(!d0) ok=false; if(up) b=0;"
        "  if(t==='mousedown'&&d0&&typeof __G.__focusFromPointer==='function') __G.__focusFromPointer(__G.__wrap(%u)); });"
        " __G.__ptrButtons=b; return ok; })()",
        event_type, client_x, client_y, client_x, client_y, button, (unsigned)node_id, (unsigned)node_id);
    if (n < 0 || (size_t)n >= sizeof src) return 1;

    return jd_eval_default_action(jsctx, src, (size_t)n, "<mouse-event>");
}
