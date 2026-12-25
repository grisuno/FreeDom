/*
 * js_web (jwb_) -- implementation. Contract: spec/js_web.md.
 */
#include "js_web.h"

#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "js_native.h"
#include "js_native_internal.h"
#include "js_web_data.h"

/* ---- zlib for CompressionStream / DecompressionStream ---- */

enum { JWB_CHUNK = 64 * 1024, JWB_GZIP = 0, JWB_ZLIB = 1, JWB_RAW = 2 };

typedef struct jwb_z {
    z_stream z;
    int inflating, ended;
} jwb_z;

static JSClassID g_z_class;

static void z_free(JSRuntime *rt, JSValueConst v) {
    (void)rt;
    jwb_z *s = (jwb_z *)JS_GetOpaque(v, g_z_class);
    if (s == NULL) return;
    if (s->inflating) (void)inflateEnd(&s->z); else (void)deflateEnd(&s->z);
    free(s);
}

static const JSClassDef Z_CLASS = { "FreedomZlib", .finalizer = z_free };

static int z_emit(JSContext *ctx, JSValueConst out, uint32_t *n, const uint8_t *buf, size_t len) {
    if (len == 0) return 0;
    JSValue a = JS_NewUint8ArrayCopy(ctx, buf, len);
    return JS_IsException(a) || JS_DefinePropertyValueUint32(ctx, out, (*n)++, a, JS_PROP_C_W_E) < 0 ? -1 : 0;
}

/* (chunk, end) -> [Uint8Array]. */
static JSValue z_step(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jwb_z *s = (jwb_z *)JS_GetOpaque2(ctx, data[0], g_z_class);
    size_t len = 0;
    uint8_t *in = s != NULL ? JS_GetUint8Array(ctx, &len, argc > 0 ? argv[0] : JS_UNDEFINED) : NULL;
    if (in == NULL) return JS_EXCEPTION;
    int end = argc > 1 && JS_ToBool(ctx, argv[1]);
    if (len > UINT32_MAX) return JS_ThrowTypeError(ctx, "The chunk is too large");
    if (s->ended && len > 0) return JS_ThrowTypeError(ctx, "Unexpected input after the end of stream");
    JSValue out = JS_NewArray(ctx);
    uint8_t *buf = (uint8_t *)malloc(JWB_CHUNK);
    if (JS_IsException(out) || buf == NULL) { free(buf); JS_FreeValue(ctx, out); return JS_ThrowOutOfMemory(ctx); }
    uint32_t n = 0;
    size_t total = 0;
    int bad = 0, rc = Z_OK;
    s->z.next_in = in;
    s->z.avail_in = (uInt)len;
    while (!s->ended && !bad) {
        s->z.next_out = buf;
        s->z.avail_out = JWB_CHUNK;
        rc = s->inflating ? inflate(&s->z, Z_NO_FLUSH) : deflate(&s->z, end ? Z_FINISH : Z_NO_FLUSH);
        size_t got = JWB_CHUNK - s->z.avail_out;
        total += got;
        if (rc != Z_OK && rc != Z_STREAM_END && rc != Z_BUF_ERROR) bad = 1;
        else if ((s->inflating && total > JWB_MAX_INFLATE) || z_emit(ctx, out, &n, buf, got) != 0) bad = 1;
        if (rc == Z_STREAM_END) s->ended = 1;
        if (rc == Z_BUF_ERROR || (s->z.avail_in == 0 && s->z.avail_out != 0)) break;
    }
    if (s->ended && s->z.avail_in > 0) bad = 1;                   /* trailing bytes */
    if (s->inflating && end && !s->ended) bad = 1;                /* cut short */
    s->z.next_in = NULL;
    s->z.avail_in = 0;
    free(buf);
    if (bad) { JS_FreeValue(ctx, out); return JS_ThrowTypeError(ctx, "The input data is corrupted"); }
    return out;
}

/* (format, inflating) -> the step function of a new stream. */
static JSValue z_new(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    int32_t fmt = 0;
    if (argc < 2 || JS_ToInt32(ctx, &fmt, argv[0]) != 0 || fmt < JWB_GZIP || fmt > JWB_RAW)
        return JS_ThrowTypeError(ctx, "bad format");
    jwb_z *s = (jwb_z *)calloc(1, sizeof *s);
    if (s == NULL) return JS_ThrowOutOfMemory(ctx);
    s->inflating = JS_ToBool(ctx, argv[1]) > 0;
    int bits = fmt == JWB_GZIP ? MAX_WBITS + 16 : fmt == JWB_ZLIB ? MAX_WBITS : -MAX_WBITS;
    int rc = s->inflating ? inflateInit2(&s->z, bits)
                          : deflateInit2(&s->z, Z_DEFAULT_COMPRESSION, Z_DEFLATED, bits, MAX_MEM_LEVEL - 1, Z_DEFAULT_STRATEGY);
    if (rc != Z_OK) { free(s); return JS_ThrowOutOfMemory(ctx); }
    JSValue o = JS_NewObjectClass(ctx, (int)g_z_class);
    if (JS_IsException(o)) {
        if (s->inflating) (void)inflateEnd(&s->z); else (void)deflateEnd(&s->z);
        free(s);
        return o;
    }
    JS_SetOpaque(o, s);
    JSValueConst data[1] = { o };
    JSValue f = JS_NewCFunctionData(ctx, z_step, 2, 0, 1, data);
    JS_FreeValue(ctx, o);
    return f;
}

static int z_install(JSContext *ctx) {
    JSRuntime *rt = JS_GetRuntime(ctx);
    (void)jn_class_id(rt, &g_z_class);
    if (!JS_IsRegisteredClass(rt, g_z_class) && JS_NewClass(rt, g_z_class, &Z_CLASS) < 0) return -1;
    JSValue g = JS_GetGlobalObject(ctx);
    int rc = JS_DefinePropertyValueStr(ctx, g, "__zlib", JS_NewCFunction(ctx, z_new, "", 2), JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, g);
    return rc < 0 ? -1 : 0;
}

/* ---- the scripts ---- */

static int run(JSContext *ctx, const char *src, size_t len, const char *name) {
    JSValue r = jn_host_eval(ctx, src, len, name);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}

static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    return JS_NewBool(ctx, argc > 0 && JS_IsProxy(argv[0]));
}

/* Scripts that wait for what only a trusted page is given (jwb_install_workers). */
static const char JWB_WORKERS[] = "worker.js", JWB_INLINE[] = "inline_handler.js", JWB_AUDIO[] = "web_audio.js";

static int run_named(js_context *jc, const char *file, const char *name) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    for (size_t i = 0; ctx != NULL && i < JWB_NSOURCES; ++i)
        if (strcmp(JWB_SOURCES[i].name, file) == 0) return run(ctx, JWB_SOURCES[i].text, JWB_SOURCES[i].len, name);
    return -1;
}

int jwb_install_workers(js_context *jc) { return run_named(jc, JWB_WORKERS, "<worker>"); }

int jwb_install_inline(js_context *jc) { return run_named(jc, JWB_INLINE, "<inline-handlers>"); }

int jwb_install_audio(js_context *jc) { return run_named(jc, JWB_AUDIO, "<web-audio>"); }

int jwb_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL || z_install(ctx) != 0) return -1;
    int rc = 0;
    JSValue g = JS_GetGlobalObject(ctx);
    if (JS_DefinePropertyValueStr(ctx, g, "__isProxy", JS_NewCFunction(ctx, m_is_proxy, "", 1), JS_PROP_CONFIGURABLE) < 0) rc = -1;
    JS_FreeValue(ctx, g);
    for (size_t i = 0; i < JWB_NSOURCES; ++i)
        if (strcmp(JWB_SOURCES[i].name, JWB_WORKERS) != 0 && strcmp(JWB_SOURCES[i].name, JWB_INLINE) != 0 && strcmp(JWB_SOURCES[i].name, JWB_AUDIO) != 0
            && run(ctx, JWB_SOURCES[i].text, JWB_SOURCES[i].len, JWB_SOURCES[i].name) != 0) rc = -1;
    return rc;
}

int jwb_install_page(js_context *jc) {
    static const char src[] =
        "(function(g){ ['__perfInstall','__navInstall'].forEach(function(k){ var f=g[k]; delete g[k]; if(typeof f==='function') f(); }); })(globalThis);";
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    return ctx != NULL ? run(ctx, src, sizeof src - 1, "<web-page-shim>") : -1;
}

int jwb_no_network(js_context *jc) {
    static const char src[] = "delete globalThis.EventSource;";
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    return ctx != NULL ? run(ctx, src, sizeof src - 1, "<web-net-shim>") : -1;
}
