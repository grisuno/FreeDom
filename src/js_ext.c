/*
 * js_ext -- capability channel between WebExtension code and the worker (include/js_ext.h).
 */
#define _GNU_SOURCE
#include "js_ext.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>

#include "quickjs.h"

struct jx_port {
    js_context *ctx;
    JSContext  *js;
    JSValue     queue;      /* [[ext, string], ...] */
    JSValue     listeners;  /* [[ext, function], ...] */
    JSValue     counter;    /* {n} */
};

jx_port *jx_port_new(js_context *ctx) {
    JSContext *js = ctx ? (JSContext *)js_context_raw(ctx) : NULL;
    if (js == NULL) return NULL;
    jx_port *p = (jx_port *)calloc(1, sizeof *p);
    if (p == NULL) return NULL;
    p->ctx = ctx;
    p->js = js;
    p->queue = JS_NewArray(js);
    p->listeners = JS_NewArray(js);
    p->counter = JS_NewObject(js);
    if (JS_IsException(p->queue) || JS_IsException(p->listeners) || JS_IsException(p->counter)) {
        jx_port_free(p);
        return NULL;
    }
    JS_SetPropertyStr(js, p->counter, "n", JS_NewInt32(js, 0));
    return p;
}

void jx_port_free(jx_port *p) {
    if (p == NULL) return;
    JS_FreeValue(p->js, p->queue);
    JS_FreeValue(p->js, p->listeners);
    JS_FreeValue(p->js, p->counter);
    free(p);
}

int32_t jx_port_seq(const jx_port *p) {
    if (p == NULL) return 0;
    int32_t n = 0;
    JSValue v = JS_GetPropertyStr(p->js, p->counter, "n");
    if (JS_ToInt32(p->js, &n, v) != 0) n = 0;
    JS_FreeValue(p->js, v);
    return n;
}

void jx_port_set_seq(jx_port *p, int32_t seq) {
    if (p != NULL && seq >= 0 && seq < 0x7ffffff0) JS_SetPropertyStr(p->js, p->counter, "n", JS_NewInt32(p->js, seq));
}

static uint32_t arr_len(JSContext *js, JSValueConst a) {
    uint32_t n = 0;
    JSValue l = JS_GetPropertyStr(js, a, "length");
    if (JS_ToUint32(js, &n, l) != 0) n = 0;
    JS_FreeValue(js, l);
    return n;
}

/* data: [queue, listeners, counter, ext] */
static JSValue jx_channel(JSContext *js, JSValueConst this_val, int argc, JSValueConst *argv,
                          int magic, JSValue *data) {
    (void)this_val;
    (void)magic;
    if (argc == 0 || JS_IsUndefined(argv[0])) {
        int32_t n = 0;
        JSValue v = JS_GetPropertyStr(js, data[2], "n");
        if (JS_ToInt32(js, &n, v) != 0 || n >= 0x7ffffff0) n = 0x7ffffff0;
        JS_FreeValue(js, v);
        JS_SetPropertyStr(js, data[2], "n", JS_NewInt32(js, n + 1));
        return JS_NewInt32(js, n + 1);
    }
    int fn = JS_IsFunction(js, argv[0]);
    JSValueConst target = fn ? data[1] : data[0];
    uint32_t n = arr_len(js, target);
    if (n >= (fn ? JX_MAX_LISTEN : JX_MAX_PENDING)) return JS_FALSE;
    if (!fn) {
        if (!JS_IsString(argv[0])) return JS_FALSE;
        size_t l = 0;
        const char *s = JS_ToCStringLen(js, &l, argv[0]);
        if (s == NULL) return JS_EXCEPTION;
        JS_FreeCString(js, s);
        if (l > JX_MAX_MSG) return JS_FALSE;
        int64_t used = 0;   /* bytes waiting in the queue */
        JSValue bv = JS_GetPropertyStr(js, target, "b");
        if (JS_ToInt64(js, &used, bv) != 0 || used < 0) used = 0;
        JS_FreeValue(js, bv);
        if ((size_t)used + l > JX_MAX_PENDING_BYTES) return JS_FALSE;
        JS_SetPropertyStr(js, target, "b", JS_NewInt64(js, used + (int64_t)l));
    }
    JSValue e = JS_NewArray(js);
    if (JS_IsException(e)) return e;
    JS_SetPropertyUint32(js, e, 0, JS_DupValue(js, data[3]));
    JS_SetPropertyUint32(js, e, 1, JS_DupValue(js, argv[0]));
    JS_SetPropertyUint32(js, target, n, e);
    return JS_TRUE;
}

int jx_port_offer(jx_port *p, uint16_t ext, char *name) {
    if (p == NULL || name == NULL) return -1;
    unsigned char r[16];
    if (getrandom(r, sizeof r, 0) != (ssize_t)sizeof r) return -1;
    static const char hex[] = "0123456789abcdef";
    memcpy(name, "__fx", 4);
    for (size_t i = 0; i < sizeof r; ++i) {
        name[4 + 2 * i] = hex[r[i] >> 4];
        name[5 + 2 * i] = hex[r[i] & 15];
    }
    name[JX_NAME_LEN] = '\0';
    JSValue d[4] = { p->queue, p->listeners, p->counter, JS_NewInt32(p->js, ext) };
    JSValue f = JS_NewCFunctionData(p->js, jx_channel, 1, 0, 4, d);
    if (JS_IsException(f)) return -1;
    JSValue g = JS_GetGlobalObject(p->js);
    JSAtom a = JS_NewAtom(p->js, name);
    int rc = JS_DefinePropertyValue(p->js, g, a, f, JS_PROP_CONFIGURABLE | JS_PROP_WRITABLE);
    JS_FreeAtom(p->js, a);
    JS_FreeValue(p->js, g);
    if (rc != 1) {
        JSValue ex = JS_GetException(p->js);
        JS_FreeValue(p->js, ex);
        return -1;
    }
    return 0;
}

static size_t queued_bytes(jx_port *p) {
    int64_t b = 0;
    JSValue v = JS_GetPropertyStr(p->js, p->queue, "b");
    if (JS_ToInt64(p->js, &b, v) != 0 || b < 0) b = 0;
    JS_FreeValue(p->js, v);
    return (size_t)b;
}

int jx_port_push(jx_port *p, uint16_t ext, const char *data, size_t len) {
    if (p == NULL || data == NULL || len > JX_MAX_MSG) return -1;
    uint32_t n = arr_len(p->js, p->queue);
    if (n >= JX_MAX_PENDING || queued_bytes(p) + len > JX_MAX_PENDING_BYTES) return -1;
    JSValue e = JS_NewArray(p->js);
    if (JS_IsException(e)) { JSValue ex = JS_GetException(p->js); JS_FreeValue(p->js, ex); return -1; }
    JS_SetPropertyUint32(p->js, e, 0, JS_NewInt32(p->js, ext));
    JS_SetPropertyUint32(p->js, e, 1, JS_NewStringLen(p->js, data, len));
    JS_SetPropertyUint32(p->js, p->queue, n, e);
    JS_SetPropertyStr(p->js, p->queue, "b", JS_NewInt64(p->js, (int64_t)(queued_bytes(p) + len)));
    return 0;
}

size_t jx_port_take(jx_port *p, jx_msg *out, size_t cap) {
    if (p == NULL || out == NULL) return 0;
    uint32_t n = arr_len(p->js, p->queue);
    size_t k = 0, taken = 0;
    uint32_t i = 0;
    for (; i < n && k < cap; ++i) {
        JSValue e = JS_GetPropertyUint32(p->js, p->queue, i);
        JSValue ev = JS_GetPropertyUint32(p->js, e, 0), sv = JS_GetPropertyUint32(p->js, e, 1);
        int32_t ext = -1;
        size_t l = 0;
        const char *s = (JS_ToInt32(p->js, &ext, ev) == 0) ? JS_ToCStringLen(p->js, &l, sv) : NULL;
        if (s != NULL && k > 0 && taken + l > JX_MAX_QUEUE_BYTES) {   /* one response is full: it waits */
            JS_FreeCString(p->js, s);
            JS_FreeValue(p->js, ev);
            JS_FreeValue(p->js, sv);
            JS_FreeValue(p->js, e);
            break;
        }
        if (s != NULL) taken += l;
        if (s != NULL && ext >= 0 && ext <= 0xffff && l <= JX_MAX_MSG) {
            char *c = (char *)malloc(l + 1);
            if (c != NULL) {
                memcpy(c, s, l);
                c[l] = '\0';
                out[k].ext = (uint16_t)ext;
                out[k].data = c;
                out[k].len = l;
                ++k;
            }
        }
        if (s != NULL) JS_FreeCString(p->js, s);
        JS_FreeValue(p->js, ev);
        JS_FreeValue(p->js, sv);
        JS_FreeValue(p->js, e);
    }
    for (uint32_t j = i; j < n; ++j)   /* what did not fit moves to the front */
        JS_SetPropertyUint32(p->js, p->queue, j - i, JS_GetPropertyUint32(p->js, p->queue, j));
    size_t left = queued_bytes(p);
    JS_SetPropertyStr(p->js, p->queue, "length", JS_NewInt32(p->js, (int32_t)(n - i)));
    JS_SetPropertyStr(p->js, p->queue, "b", JS_NewInt64(p->js, (int64_t)(left > taken ? left - taken : 0)));
    return k;
}

void jx_msgs_free(jx_msg *m, size_t n) {
    if (m == NULL) return;
    for (size_t i = 0; i < n; ++i) { free(m[i].data); m[i].data = NULL; }
}

int jx_port_deliver(jx_port *p, uint16_t ext, const char *data, size_t len) {
    if (p == NULL || data == NULL || len > JX_MAX_DELIVER) return 0;
    uint32_t n = arr_len(p->js, p->listeners);
    int took = 0;
    js_task_begin(p->ctx);
    for (uint32_t i = 0; i < n; ++i) {
        JSValue e = JS_GetPropertyUint32(p->js, p->listeners, i);
        JSValue ev = JS_GetPropertyUint32(p->js, e, 0), fv = JS_GetPropertyUint32(p->js, e, 1);
        int32_t x = -1;
        if (JS_ToInt32(p->js, &x, ev) == 0 && x == (int32_t)ext && JS_IsFunction(p->js, fv)) {
            JSValue s = JS_NewStringLen(p->js, data, len);
            JSValue r = JS_Call(p->js, fv, JS_UNDEFINED, 1, (JSValueConst *)&s);
            if (JS_IsException(r)) { JSValue ex = JS_GetException(p->js); JS_FreeValue(p->js, ex); }
            else if (JS_ToBool(p->js, r) > 0) ++took;
            JS_FreeValue(p->js, r);
            JS_FreeValue(p->js, s);
        }
        JS_FreeValue(p->js, ev);
        JS_FreeValue(p->js, fv);
        JS_FreeValue(p->js, e);
    }
    (void)js_pump_jobs(p->ctx, 256);
    return took;
}
