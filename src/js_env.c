/*
 * js_env — implementation of the anti_fp <-> JS environment bridge.
 *
 * Installs frozen, read-only `navigator`, `screen` and `performance` globals and
 * replaces `Date.now` with a coarsened version. Every identity value comes from
 * the pure anti_fp primitives (one audited source of normalized constants); the
 * clocks are floored to a 100 ms grid by fp_coarsen_time_ms. No live engine
 * objects are exposed, properties are non-writable / non-configurable, and the
 * objects are sealed, so untrusted script cannot hijack the surface or restore a
 * high-resolution real clock.
 *
 * The only host I/O is reading the system clock, which is inherent to a clock;
 * anti_fp itself stays pure. The performance.now origin lives in the native
 * function's bound data (per-context, reentrant), not in any global state.
 */

#define _POSIX_C_SOURCE 200809L

#include "js_env.h"

#include "anti_fp.h"
#include "js_sandbox.h"
#include "sha2.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <time.h>

#include "quickjs.h"
#include "js_native_internal.h"

/* --- clocks (the only host I/O in this module) --- */

static uint64_t wall_clock_ms(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) != 0) return 0;
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}

static double monotonic_ms(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0.0;
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
}

/* --- native clock methods --- */

static JSValue m_date_now(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    return JS_NewFloat64(ctx, (double)fp_coarsen_time_ms(wall_clock_ms()));
}

/* performance.now: coarsened elapsed since the origin bound at install time, so
 * it never leaks the host uptime. */
static JSValue m_perf_now(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv,
                          int magic, JSValueConst *func_data) {
    (void)this_val; (void)argc; (void)argv; (void)magic;
    double origin = 0.0;
    JS_ToFloat64(ctx, &origin, func_data[0]);
    double elapsed = monotonic_ms() - origin;
    if (elapsed < 0.0) elapsed = 0.0;
    return JS_NewFloat64(ctx, (double)fp_coarsen_time_ms((uint64_t)elapsed));
}


/* Trusted-host clocks (owner decision 2026-10-26): 1 ms like a stock Firefox, no coarse grid, and
 * performance.timeOrigin consistent with Date.now(). A fixed origin plus a 100 ms grid is a tell. */
static JSValue m_date_now_exact(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    return JS_NewFloat64(ctx, (double)wall_clock_ms());
}

static JSValue m_perf_now_exact(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv,
                                int magic, JSValueConst *func_data) {
    (void)this_val; (void)argc; (void)argv; (void)magic;
    double origin = 0.0;
    JS_ToFloat64(ctx, &origin, func_data[0]);
    double elapsed = monotonic_ms() - origin;
    if (elapsed < 0.0) elapsed = 0.0;
    return JS_NewFloat64(ctx, (double)(uint64_t)elapsed);
}

/* Inert helpers for the performance surface: a no-op and an empty-array getter.
 * getEntriesByType/mark/measure exist on real pages; returning nothing leaks no
 * timing (Zero Knowledge) while keeping analytics scripts from throwing. */
static JSValue m_noop(JSContext *ctx, JSValueConst this_val,
                      int argc, JSValueConst *argv) {
    (void)ctx; (void)this_val; (void)argc; (void)argv;
    return JS_UNDEFINED;
}

static JSValue m_empty_array(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    return JS_NewArray(ctx);
}

/* --- crypto native functions (Hito 30b: blend-in surface) --- */

/* WebCrypto getRandomValues: fills exactly the view's bytes. Only integer typed arrays are
 * accepted (a Float32/64 array is TypeMismatchError), and at most 65536 bytes per call
 * (QuotaExceededError). Never touches the underlying buffer outside [byteOffset, +byteLength). */
static JSValue throw_dom_exception(JSContext *ctx, const char *name, const char *msg) {
    JSValue err = JS_NewError(ctx);
    JS_SetPropertyStr(ctx, err, "name", JS_NewString(ctx, name));
    JS_SetPropertyStr(ctx, err, "message", JS_NewString(ctx, msg));
    return JS_Throw(ctx, err);
}

static JSValue m_get_random_values(JSContext *ctx, JSValueConst this_val,
                                    int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 1) return JS_ThrowTypeError(ctx, "getRandomValues requires 1 argument");
    int type = JS_GetTypedArrayType(argv[0]);
    if (type < 0) return JS_ThrowTypeError(ctx, "getRandomValues requires an integer TypedArray");
    if (type == JS_TYPED_ARRAY_FLOAT16 || type == JS_TYPED_ARRAY_FLOAT32
        || type == JS_TYPED_ARRAY_FLOAT64)
        return throw_dom_exception(ctx, "TypeMismatchError", "getRandomValues requires an integer TypedArray");
    size_t off = 0, len = 0, per = 0;
    JSValue ab = JS_GetTypedArrayBuffer(ctx, argv[0], &off, &len, &per);
    if (JS_IsException(ab)) return ab;
    if (len > 65536u) {
        JS_FreeValue(ctx, ab);
        return throw_dom_exception(ctx, "QuotaExceededError", "getRandomValues: more than 65536 bytes requested");
    }
    size_t ab_len = 0;
    uint8_t *buf = JS_GetArrayBuffer(ctx, &ab_len, ab);
    JS_FreeValue(ctx, ab);
    if (buf == NULL) return JS_EXCEPTION;
    if (off > ab_len || len > ab_len - off) return JS_ThrowRangeError(ctx, "typed array view out of range");
    size_t got = 0;
    while (got < len) {
        ssize_t n = getrandom(buf + off + got, len - got, 0);
        if (n < 0) return JS_ThrowInternalError(ctx, "getrandom failed");
        got += (size_t)n;
    }
    return JS_DupValue(ctx, argv[0]);
}

static JSValue m_random_uuid(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    uint8_t r[16];
    ssize_t n = getrandom(r, sizeof r, 0);
    if (n < 0) return JS_ThrowInternalError(ctx, "getrandom failed");
    r[6] = (r[6] & 0x0fu) | 0x40u;
    r[8] = (r[8] & 0x3fu) | 0x80u;
    char buf[37];
    int sn = snprintf(buf, sizeof buf,
                      "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
                      r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7],
                      r[8], r[9], r[10], r[11], r[12], r[13], r[14], r[15]);
    if (sn < 0 || (size_t)sn >= sizeof buf) return JS_ThrowInternalError(ctx, "UUID too long");
    return JS_NewString(ctx, buf);
}

static JSValue m_subtle_null(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)ctx; (void)this_val; (void)argc; (void)argv;
    return JS_NULL;
}


/* Rejected promise carrying an Error of the given name (WebCrypto reports through DOMException
 * names; the engine has no DOMException, a named Error is what pages test for). */
static JSValue reject_named(JSContext *ctx, const char *name, const char *msg) {
    JSValue fns[2];
    JSValue p = JS_NewPromiseCapability(ctx, fns);
    if (JS_IsException(p)) return p;
    JSValue err = JS_NewError(ctx);
    JS_DefinePropertyValueStr(ctx, err, "name", JS_NewString(ctx, name),
                              JS_PROP_WRITABLE | JS_PROP_CONFIGURABLE);
    JS_DefinePropertyValueStr(ctx, err, "message", JS_NewString(ctx, msg),
                              JS_PROP_WRITABLE | JS_PROP_CONFIGURABLE);
    JSValue r = JS_Call(ctx, fns[1], JS_UNDEFINED, 1, (JSValueConst *)&err);
    JS_FreeValue(ctx, r); JS_FreeValue(ctx, err);
    JS_FreeValue(ctx, fns[0]); JS_FreeValue(ctx, fns[1]);
    return p;
}

/* crypto.subtle.digest(algorithm, data): a Promise of the ArrayBuffer digest. SHA-1/256/384/512;
 * data is an ArrayBuffer or any typed array/DataView. No key material, no I/O. */
static JSValue m_subtle_digest(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 2) return reject_named(ctx, "TypeError", "digest requires an algorithm and data");
    JSValue nm = JS_IsObject(argv[0]) ? JS_GetPropertyStr(ctx, argv[0], "name") : JS_DupValue(ctx, argv[0]);
    const char *name = JS_IsString(nm) ? JS_ToCString(ctx, nm) : NULL;
    sha_alg alg;
    int known = (name != NULL && sha_alg_from_name(name, &alg) == 0);
    if (name != NULL) JS_FreeCString(ctx, name);
    JS_FreeValue(ctx, nm);
    if (!known) return reject_named(ctx, "NotSupportedError", "Unrecognized name");

    size_t len = 0;
    const uint8_t *data = JS_GetArrayBuffer(ctx, &len, argv[1]);
    JSValue view = JS_UNDEFINED;
    if (data == NULL) {                                  /* a view over a buffer */
        JS_FreeValue(ctx, JS_GetException(ctx));
        view = JS_IsObject(argv[1]) ? JS_GetPropertyStr(ctx, argv[1], "buffer") : JS_UNDEFINED;
        JSValue jo = JS_IsObject(argv[1]) ? JS_GetPropertyStr(ctx, argv[1], "byteOffset") : JS_UNDEFINED;
        JSValue jl = JS_IsObject(argv[1]) ? JS_GetPropertyStr(ctx, argv[1], "byteLength") : JS_UNDEFINED;
        int64_t off = -1, vlen = -1;
        if (JS_ToInt64(ctx, &off, jo) != 0 || JS_ToInt64(ctx, &vlen, jl) != 0) { off = -1; }
        JS_FreeValue(ctx, jo); JS_FreeValue(ctx, jl);
        size_t blen = 0;
        const uint8_t *base = JS_IsObject(view) ? JS_GetArrayBuffer(ctx, &blen, view) : NULL;
        if (base == NULL || off < 0 || vlen < 0 || (size_t)off > blen || (size_t)vlen > blen - (size_t)off) {
            JS_FreeValue(ctx, JS_GetException(ctx));
            JS_FreeValue(ctx, view);
            return reject_named(ctx, "TypeError", "data must be a BufferSource");
        }
        data = base + off;
        len = (size_t)vlen;
    }
    uint8_t out[SHA_MAX_DIGEST];
    int rc = sha_digest(alg, data, len, out);
    JS_FreeValue(ctx, view);
    if (rc != 0) return reject_named(ctx, "OperationError", "digest failed");

    JSValue fns[2];
    JSValue p = JS_NewPromiseCapability(ctx, fns);
    if (JS_IsException(p)) return p;
    JSValue ab = JS_NewArrayBufferCopy(ctx, out, sha_digest_len(alg));
    JSValue r = JS_Call(ctx, fns[0], JS_UNDEFINED, 1, (JSValueConst *)&ab);
    JS_FreeValue(ctx, r); JS_FreeValue(ctx, ab);
    JS_FreeValue(ctx, fns[0]); JS_FreeValue(ctx, fns[1]);
    return p;
}

/* --- read-only property helpers --- */

/* Always takes ownership of v: JS_DefinePropertyValueStr consumes it (freeing it
 * even when the define fails). An exception value is an immediate with nothing
 * to free. Callers must never free a value after handing it here. */
static int def_val(JSContext *ctx, JSValueConst obj, const char *name, JSValue v) {
    if (JS_IsException(v)) return -1;
    int rc = JS_DefinePropertyValueStr(ctx, obj, name, v, JS_PROP_ENUMERABLE);
    return (rc < 0) ? -1 : 0;
}

static int def_str(JSContext *ctx, JSValueConst obj, const char *name, const char *s) {
    return def_val(ctx, obj, name, JS_NewString(ctx, s));
}

static int def_int(JSContext *ctx, JSValueConst obj, const char *name, int32_t n) {
    return def_val(ctx, obj, name, JS_NewInt32(ctx, n));
}

static int def_fn(JSContext *ctx, JSValueConst obj, const char *name,
                  JSCFunction *fn) {
    return def_val(ctx, obj, name, JS_NewCFunction(ctx, fn, name, 0));
}

/* navigator.languages: a sealed array built by splitting fp_accept_language()
 * (e.g. "en-US,en") on commas. Returns an exception value on OOM. */
static JSValue build_languages(JSContext *ctx, const char *langs) {
    JSValue arr = JS_NewArray(ctx);
    if (JS_IsException(arr)) return arr;

    uint32_t idx = 0;
    const char *start = langs;
    for (const char *p = langs;; ++p) {
        if (*p == ',' || *p == '\0') {
            JSValue tok = JS_NewStringLen(ctx, start, (size_t)(p - start));
            if (JS_IsException(tok)) { JS_FreeValue(ctx, arr); return JS_EXCEPTION; }
            if (JS_DefinePropertyValueUint32(ctx, arr, idx++, tok,
                                             JS_PROP_ENUMERABLE) < 0) {
                JS_FreeValue(ctx, arr);
                return JS_EXCEPTION;
            }
            if (*p == '\0') break;
            start = p + 1;
        }
    }
    JS_PreventExtensions(ctx, arr);
    return arr;
}

/* An object with a prototype of its own. jn_seal turns that private prototype into the
 * interface prototype (Screen.prototype, Performance.prototype...), which is how a frozen
 * singleton still becomes an instance of its interface (spec/js_native.md). */
static JSValue new_iface_obj(JSContext *ctx) {
    JSValue proto = JS_NewObject(ctx);
    if (JS_IsException(proto)) return proto;
    JSValue obj = JS_NewObjectProto(ctx, proto);
    JS_FreeValue(ctx, proto);
    return obj;
}

/* A getter that returns the value captured at install time. */
static JSValue m_captured(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                          int magic, JSValueConst *data) {
    (void)this_val; (void)argc; (void)argv; (void)magic;
    return JS_DupValue(ctx, data[0]);
}

/* Moves every own property of `vals` onto `proto` as an enumerable, configurable getter
 * named "get <key>" with no setter -- the WebIDL attribute shape. */
static int promote_to_getters(JSContext *ctx, JSValueConst vals, JSValueConst proto) {
    JSPropertyEnum *tab = NULL;
    uint32_t n = 0;
    if (JS_GetOwnPropertyNames(ctx, &tab, &n, vals, JS_GPN_STRING_MASK) < 0) return -1;
    int rc = 0;
    for (uint32_t i = 0; i < n && rc == 0; ++i) {
        JSValue v = JS_GetProperty(ctx, vals, tab[i].atom);
        JSValue getter = JS_NewCFunctionData(ctx, m_captured, 0, 0, 1, &v);
        JS_FreeValue(ctx, v);
        const char *key = JS_AtomToCString(ctx, tab[i].atom);
        if (JS_IsException(getter) || key == NULL) {
            JS_FreeValue(ctx, getter); JS_FreeCString(ctx, key); rc = -1; break;
        }
        char name[96];
        int w = snprintf(name, sizeof name, "get %s", key);
        JS_FreeCString(ctx, key);
        if (w < 0 || (size_t)w >= sizeof name) { JS_FreeValue(ctx, getter); rc = -1; break; }
        JS_DefinePropertyValueStr(ctx, getter, "name", JS_NewString(ctx, name), JS_PROP_CONFIGURABLE);
        if (JS_DefinePropertyGetSet(ctx, proto, tab[i].atom, getter, JS_UNDEFINED,
                                    JS_PROP_CONFIGURABLE | JS_PROP_ENUMERABLE) < 0) rc = -1;
    }
    JS_FreePropertyEnum(ctx, tab, n);
    return rc;
}

static int build_navigator(JSContext *ctx, JSValueConst global, const char *ua_override,
                           const char *lang_csv) {
    /* navigator has NO own properties, like a browser's: every identity field is a getter
     * (no setter, so assignment cannot change it) on its prototype, which jn_seal turns into
     * Navigator.prototype (spec/js_native.md). The values are collected on `vals` first and
     * promoted in one place. A trusted page's runtime adds capability methods (sendBeacon,
     * spec/js_dom.md 7h) to the same prototype. */
    JSValue proto = JS_NewObject(ctx);
    if (JS_IsException(proto)) return -1;
    JSValue nav = JS_NewObjectProto(ctx, proto);
    JSValue vals = JS_NewObject(ctx);
    if (JS_IsException(nav) || JS_IsException(vals)) {
        JS_FreeValue(ctx, nav); JS_FreeValue(ctx, vals); JS_FreeValue(ctx, proto);
        return -1;
    }

    const char *ua = (ua_override != NULL && ua_override[0] != '\0') ? ua_override : fp_user_agent();
    const char *csv = (lang_csv != NULL && lang_csv[0] != '\0') ? lang_csv : fp_accept_language();
    char primary[64];
    size_t pl = strcspn(csv, ",");
    if (pl >= sizeof primary) pl = sizeof primary - 1;
    memcpy(primary, csv, pl);
    primary[pl] = '\0';
    JSValue languages = build_languages(ctx, csv);
    if (JS_IsException(languages)) { JS_FreeValue(ctx, nav); JS_FreeValue(ctx, vals); JS_FreeValue(ctx, proto); return -1; }

    /* The plugin and MIME lists the claimed browser reports (Firefox 99+: five PDF viewer
     * names, two MIME types). Built by host script: array-likes with item/namedItem and an
     * iterator, not Arrays, exactly the shape a page can probe. */
    static const char JE_PLUGINS[] =
        "(function(){"
        " function tag(o,t){ Object.defineProperty(o,Symbol.toStringTag,{value:t,configurable:true}); }"
        " function list(t,items,key){ var P={}; var n=items.length;"
        "  Object.defineProperty(P,'length',{get:function(){ return n; },enumerable:true,configurable:true});"
        "  P.item=function item(i){ return this[i>>>0]||null; };"
        "  P.namedItem=function namedItem(k){ k=String(k); for(var i=0;i<n;i++) if(this[i][key]===k) return this[i]; return null; };"
        "  P[Symbol.iterator]=Array.prototype[Symbol.iterator]; tag(P,t);"
        "  var o=Object.create(P);"
        "  for(var i=0;i<n;i++){ Object.defineProperty(o,i,{value:items[i],enumerable:true});"
        "   Object.defineProperty(o,items[i][key],{value:items[i]}); }"
        "  return o; }"
        " function mime(type,plugin){ var m={type:type,suffixes:'pdf',description:'Portable Document Format',enabledPlugin:plugin};"
        "  tag(m,'MimeType'); return m; }"
        " var TYPES=['application/pdf','text/pdf'];"
        " var plugins=['PDF Viewer','Chrome PDF Viewer','Chromium PDF Viewer','Microsoft Edge PDF Viewer',"
        "  'WebKit built-in PDF'].map(function(name){"
        "  var p={name:name,filename:'internal-pdf-viewer',description:'Portable Document Format',length:TYPES.length};"
        "  p.item=function item(i){ return this[i>>>0]||null; };"
        "  p.namedItem=function namedItem(k){ return this[String(k)]||null; };"
        "  TYPES.forEach(function(t,i){ var m=Object.freeze(mime(t,p)); Object.defineProperty(p,i,{value:m});"
        "   Object.defineProperty(p,t,{value:m}); });"
        "  tag(p,'Plugin'); return Object.freeze(p); });"
        " var pl=list('PluginArray',plugins,'name');"
        " Object.getPrototypeOf(pl).refresh=function refresh(){};"
        " var mt=list('MimeTypeArray',TYPES.map(function(t){ return Object.freeze(mime(t,plugins[0])); }),'type');"
        " Object.freeze(Object.getPrototypeOf(pl)); Object.freeze(Object.getPrototypeOf(mt));"
        " return [Object.freeze(pl),Object.freeze(mt)]; })()";
    JSValue lists = jn_host_eval(ctx, JE_PLUGINS, sizeof JE_PLUGINS - 1, "<plugins>");
    if (JS_IsException(lists)) { JS_FreeValue(ctx, languages); JS_FreeValue(ctx, nav); JS_FreeValue(ctx, vals); JS_FreeValue(ctx, proto); return -1; }
    JSValue plugins = JS_GetPropertyUint32(ctx, lists, 0);
    JSValue mime_types = JS_GetPropertyUint32(ctx, lists, 1);
    JS_FreeValue(ctx, lists);

    int ok = def_str(ctx, vals, "appCodeName", fp_app_code_name()) == 0
          && def_str(ctx, vals, "appName", fp_app_name()) == 0
          && def_str(ctx, vals, "appVersion", fp_app_version()) == 0
          && def_str(ctx, vals, "product", fp_product()) == 0
          && def_str(ctx, vals, "productSub", fp_product_sub()) == 0
          && def_str(ctx, vals, "oscpu", fp_oscpu()) == 0
          && def_str(ctx, vals, "buildID", fp_build_id()) == 0
          && def_val(ctx, vals, "languages", languages) == 0
          && def_str(ctx, vals, "userAgent", ua) == 0
          && def_str(ctx, vals, "language", primary) == 0
          && def_str(ctx, vals, "platform", fp_platform()) == 0
          && def_str(ctx, vals, "vendor", fp_vendor()) == 0
          && def_int(ctx, vals, "hardwareConcurrency", fp_hardware_concurrency()) == 0
          && def_int(ctx, vals, "maxTouchPoints", fp_max_touch_points()) == 0
          && def_val(ctx, vals, "onLine", JS_NewBool(ctx, fp_on_line())) == 0
          && def_val(ctx, vals, "cookieEnabled", JS_NewBool(ctx, fp_cookie_enabled())) == 0
          && def_val(ctx, vals, "webdriver", JS_NewBool(ctx, 0)) == 0
          && def_str(ctx, vals, "doNotTrack", "unspecified") == 0
          && def_val(ctx, vals, "globalPrivacyControl", JS_FALSE) == 0
          && def_val(ctx, vals, "plugins", plugins) == 0
          && def_val(ctx, vals, "mimeTypes", mime_types) == 0
          && def_val(ctx, vals, "pdfViewerEnabled", JS_TRUE) == 0;
    ok = ok && promote_to_getters(ctx, vals, proto) == 0;
    JS_FreeValue(ctx, vals);
    JS_FreeValue(ctx, proto);
    if (!ok) { JS_FreeValue(ctx, nav); return -1; }
    return (JS_DefinePropertyValueStr(ctx, global, "navigator", nav,
                                      JS_PROP_ENUMERABLE) < 0) ? -1 : 0;
}

static int build_screen(JSContext *ctx, JSValueConst global, int w, int h) {
    int bw = 0, bh = 0;
    fp_bucket_screen(w, h, &bw, &bh);

    JSValue scr = new_iface_obj(ctx);
    if (JS_IsException(scr)) return -1;

    JSValue ori = new_iface_obj(ctx);
    if (JS_IsException(ori)) { JS_FreeValue(ctx, scr); return -1; }

    int ok_ori = def_str(ctx, ori, "type", "landscape-primary") == 0
              && def_int(ctx, ori, "angle", 0) == 0
              && def_fn(ctx, ori, "addEventListener", m_noop) == 0
              && def_fn(ctx, ori, "removeEventListener", m_noop) == 0
              && def_fn(ctx, ori, "dispatchEvent", m_noop) == 0;
    if (!ok_ori) { JS_FreeValue(ctx, ori); JS_FreeValue(ctx, scr); return -1; }
    JS_PreventExtensions(ctx, ori);

    int ok = def_int(ctx, scr, "width", bw) == 0
          && def_int(ctx, scr, "height", bh) == 0
          && def_int(ctx, scr, "availWidth", bw) == 0
          && def_int(ctx, scr, "availHeight", bh) == 0
          && def_int(ctx, scr, "colorDepth", 24) == 0
          && def_int(ctx, scr, "pixelDepth", 24) == 0
          && def_val(ctx, scr, "orientation", ori) == 0;
    if (!ok) { JS_FreeValue(ctx, scr); return -1; }
    JS_PreventExtensions(ctx, scr);
    return (JS_DefinePropertyValueStr(ctx, global, "screen", scr,
                                      JS_PROP_ENUMERABLE) < 0) ? -1 : 0;
}

/* PerformanceTiming (deprecated but still read by real analytics, e.g. google's
 * timing.responseStart). Identity-safe: every field is the SAME fixed epoch, so
 * all deltas are 0 ("loaded instantly") and no real navigation timing leaks. */
static const char *const PERF_TIMING_FIELDS[] = {
    "navigationStart", "unloadEventStart", "unloadEventEnd", "redirectStart",
    "redirectEnd", "fetchStart", "domainLookupStart", "domainLookupEnd",
    "connectStart", "connectEnd", "secureConnectionStart", "requestStart",
    "responseStart", "responseEnd", "domLoading", "domInteractive",
    "domContentLoadedEventStart", "domContentLoadedEventEnd", "domComplete",
    "loadEventStart", "loadEventEnd"
};
#define PERF_ORIGIN_EPOCH 1700000000000.0

static int build_crypto(JSContext *ctx, JSValueConst global) {
    JSValue crypto = new_iface_obj(ctx);
    if (JS_IsException(crypto)) return -1;
    JSValue subtle = new_iface_obj(ctx);
    if (JS_IsException(subtle)) { JS_FreeValue(ctx, crypto); return -1; }
    int ok = def_fn(ctx, subtle, "digest", m_subtle_digest) == 0
          && def_fn(ctx, subtle, "encrypt", m_subtle_null) == 0
          && def_fn(ctx, subtle, "decrypt", m_subtle_null) == 0
          && def_fn(ctx, subtle, "generateKey", m_subtle_null) == 0
          && def_fn(ctx, subtle, "importKey", m_subtle_null) == 0
          && def_fn(ctx, subtle, "exportKey", m_subtle_null) == 0
          && def_fn(ctx, subtle, "sign", m_subtle_null) == 0
          && def_fn(ctx, subtle, "verify", m_subtle_null) == 0
          && def_fn(ctx, subtle, "deriveBits", m_subtle_null) == 0
          && def_fn(ctx, subtle, "deriveKey", m_subtle_null) == 0
          && def_fn(ctx, subtle, "wrapKey", m_subtle_null) == 0
          && def_fn(ctx, subtle, "unwrapKey", m_subtle_null) == 0;
    if (!ok) { JS_FreeValue(ctx, subtle); JS_FreeValue(ctx, crypto); return -1; }
    JS_PreventExtensions(ctx, subtle);
    ok = def_fn(ctx, crypto, "getRandomValues", m_get_random_values) == 0
      && def_fn(ctx, crypto, "randomUUID", m_random_uuid) == 0
      && def_val(ctx, crypto, "subtle", subtle) == 0;
    if (!ok) { JS_FreeValue(ctx, crypto); return -1; }
    JS_PreventExtensions(ctx, crypto);
    return (JS_DefinePropertyValueStr(ctx, global, "crypto", crypto,
                                      JS_PROP_ENUMERABLE) < 0) ? -1 : 0;
}

static int build_perf_timing(JSContext *ctx, JSValueConst perf) {
    JSValue timing = new_iface_obj(ctx);
    if (JS_IsException(timing)) return -1;
    for (size_t i = 0; i < sizeof PERF_TIMING_FIELDS / sizeof PERF_TIMING_FIELDS[0]; ++i) {
        if (def_val(ctx, timing, PERF_TIMING_FIELDS[i],
                    JS_NewFloat64(ctx, PERF_ORIGIN_EPOCH)) != 0) {
            JS_FreeValue(ctx, timing);
            return -1;
        }
    }
    JS_PreventExtensions(ctx, timing);
    return def_val(ctx, perf, "timing", timing);
}

static int build_perf_navigation(JSContext *ctx, JSValueConst perf) {
    JSValue nav = JS_NewObject(ctx);
    if (JS_IsException(nav)) return -1;
    if (def_int(ctx, nav, "type", 0) != 0 ||
        def_int(ctx, nav, "redirectCount", 0) != 0) {
        JS_FreeValue(ctx, nav);
        return -1;
    }
    JS_PreventExtensions(ctx, nav);
    return def_val(ctx, perf, "navigation", nav);
}

static int build_performance(JSContext *ctx, JSValueConst global, int exact) {
    JSValue perf = new_iface_obj(ctx);
    if (JS_IsException(perf)) return -1;

    JSValue origin = JS_NewFloat64(ctx, monotonic_ms());
    JSValueConst data[1] = { origin };
    JSValue now = JS_NewCFunctionData(ctx, exact ? m_perf_now_exact : m_perf_now, 0, 0, 1, data);
    JS_FreeValue(ctx, origin); /* JS_NewCFunctionData retains its own copy */

    /* def_val takes ownership of now (consumed even on failure). */
    int ok = def_val(ctx, perf, "now", now) == 0
          && def_val(ctx, perf, "timeOrigin",
                     JS_NewFloat64(ctx, exact ? (double)wall_clock_ms() : PERF_ORIGIN_EPOCH)) == 0
          && build_perf_timing(ctx, perf) == 0
          && build_perf_navigation(ctx, perf) == 0
          && def_fn(ctx, perf, "getEntries", m_empty_array) == 0
          && def_fn(ctx, perf, "getEntriesByType", m_empty_array) == 0
          && def_fn(ctx, perf, "getEntriesByName", m_empty_array) == 0
          && def_fn(ctx, perf, "mark", m_noop) == 0
          && def_fn(ctx, perf, "measure", m_noop) == 0
          && def_fn(ctx, perf, "clearMarks", m_noop) == 0
          && def_fn(ctx, perf, "clearMeasures", m_noop) == 0
          && def_fn(ctx, perf, "clearResourceTimings", m_noop) == 0
          && def_fn(ctx, perf, "setResourceTimingBufferSize", m_noop) == 0;
    if (!ok) { JS_FreeValue(ctx, perf); return -1; }
    JS_PreventExtensions(ctx, perf);
    return (JS_DefinePropertyValueStr(ctx, global, "performance", perf,
                                      JS_PROP_ENUMERABLE) < 0) ? -1 : 0;
}

/* Replaces the built-in Date.now with the coarsened version, non-writable and
 * non-configurable so a script cannot restore a high-resolution clock. */
static int override_date_now(JSContext *ctx, JSValueConst global, int exact) {
    JSValue date = JS_GetPropertyStr(ctx, global, "Date");
    if (JS_IsException(date) || JS_IsUndefined(date)) {
        JS_FreeValue(ctx, date);
        return -1;
    }
    JSValue fn = JS_NewCFunction(ctx, exact ? m_date_now_exact : m_date_now, "now", 0);
    int rc = JS_IsException(fn)
           ? -1
           : JS_DefinePropertyValueStr(ctx, date, "now", fn, 0);
    JS_FreeValue(ctx, date);
    return (rc < 0) ? -1 : 0;
}

/* --- canvas/audio readback poisoning (fp_perturb) --- */

/* Returns a new Uint8Array equal to the input with fp_perturb applied under the
 * session key bound in func_data (split across two doubles). The input array is
 * never mutated: we copy, perturb the copy, and hand back a fresh array. */
static JSValue m_readback(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv,
                          int magic, JSValueConst *func_data) {
    (void)this_val; (void)magic;
    if (argc < 1) return JS_ThrowTypeError(ctx, "readback expects a Uint8Array");

    size_t size = 0;
    uint8_t *data = JS_GetUint8Array(ctx, &size, argv[0]);
    if (data == NULL) return JS_ThrowTypeError(ctx, "readback expects a Uint8Array");

    double hi = 0.0, lo = 0.0;
    JS_ToFloat64(ctx, &hi, func_data[0]);
    JS_ToFloat64(ctx, &lo, func_data[1]);
    uint64_t key = ((uint64_t)(uint32_t)hi << 32) | (uint32_t)lo;

    uint8_t *copy = (uint8_t *)malloc(size ? size : 1);
    if (copy == NULL) return JS_ThrowOutOfMemory(ctx);
    if (size != 0) memcpy(copy, data, size);
    if (key != JE_READBACK_EXACT) fp_perturb(copy, size, key);

    JSValue out = JS_NewUint8ArrayCopy(ctx, copy, size);
    free(copy);
    return out;
}

static JSValue make_readback(JSContext *ctx, uint64_t key) {
    JSValueConst data[2];
    data[0] = JS_NewFloat64(ctx, (double)(uint32_t)(key >> 32));
    data[1] = JS_NewFloat64(ctx, (double)(uint32_t)(key & 0xFFFFFFFFu));
    /* data are float immediates: JS_NewCFunctionData copies them, nothing to free. */
    return JS_NewCFunctionData(ctx, m_readback, 1, 0, 2, data);
}

static int build_readback_obj(JSContext *ctx, JSValueConst global,
                              const char *name, uint64_t key) {
    JSValue obj = JS_NewObject(ctx);
    if (JS_IsException(obj)) return -1;
    if (def_val(ctx, obj, "readback", make_readback(ctx, key)) != 0) {
        JS_FreeValue(ctx, obj);
        return -1;
    }
    JS_PreventExtensions(ctx, obj);
    /* a host seam, never a page name: not enumerable, and `canvas`/`audio` stay free globals */
    return (JS_DefinePropertyValueStr(ctx, global, name, obj, 0) < 0) ? -1 : 0;
}

je_status je_install(js_context *ctx, int screen_w, int screen_h) {
    return je_install_identity(ctx, screen_w, screen_h, NULL, NULL);
}

je_status je_install_identity(js_context *ctx, int screen_w, int screen_h,
                              const char *user_agent, const char *languages) {
    return je_install_identity_trusted(ctx, screen_w, screen_h, user_agent, languages, 0);
}

je_status je_install_identity_trusted(js_context *ctx, int screen_w, int screen_h,
                                      const char *user_agent, const char *languages,
                                      int trusted) {
    if (ctx == NULL) return JE_ERR_NULL_ARG;

    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JE_ERR_INTERNAL;

    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) return JE_ERR_OOM;

    int ok = build_navigator(jsctx, global, user_agent, languages) == 0
          && build_screen(jsctx, global, screen_w, screen_h) == 0
          && build_performance(jsctx, global, trusted != 0) == 0
          && build_crypto(jsctx, global) == 0
          && override_date_now(jsctx, global, trusted != 0) == 0;

    JS_FreeValue(jsctx, global);
    return ok ? JE_OK : JE_ERR_OOM;
}

je_status je_install_canvas(js_context *ctx, uint64_t readback_key) {
    if (ctx == NULL) return JE_ERR_NULL_ARG;

    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JE_ERR_INTERNAL;

    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) return JE_ERR_OOM;

    int ok = build_readback_obj(jsctx, global, "__fpCanvas", readback_key) == 0
          && build_readback_obj(jsctx, global, "__fpAudio", readback_key) == 0;

    JS_FreeValue(jsctx, global);
    return ok ? JE_OK : JE_ERR_OOM;
}
