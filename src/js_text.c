/*
 * js_text -- TextDecoder and TextEncoder (spec/text_codec.md) over the pure text_codec.
 * The natives are closure arguments of the shim: no page can reach them.
 */
#include "js_text.h"

#include <stdlib.h>
#include <string.h>

#include "js_native_internal.h"
#include "text_codec.h"

static const char JTX_SHIM[] =
    "(function(label,start,decode,encode,into){ var g=__G, D=new WeakMap(), E=new WeakMap();\n"
    "  function me(m,o,k,n){ var v=m.get(o); if(!v) throw new TypeError(\"'\"+k+\"' called on an object that does not implement interface \"+n+'.'); return v; }\n"
    "  class TextDecoder{\n"
    "    constructor(l='utf-8',o={}){ l=String(l); var n=label(l); if(!n) throw new RangeError(\"TextDecoder constructor: The given encoding '\"+l.trim()+\"' is not supported.\");\n"
    "      if(o!==undefined&&o!==null&&typeof o!=='object'&&typeof o!=='function') throw new TypeError(\"TextDecoder constructor: Argument 2 can't be converted to a dictionary.\");\n"
    "      var f=!!(o&&o.fatal), b=!!(o&&o.ignoreBOM); D.set(this,{n:n,f:f,b:b,s:start(l,f,b)}); }\n"
    "    get encoding(){ return me(D,this,'encoding','TextDecoder').n; }\n"
    "    get fatal(){ return me(D,this,'fatal','TextDecoder').f; }\n"
    "    get ignoreBOM(){ return me(D,this,'ignoreBOM','TextDecoder').b; }\n"
    "    decode(x=undefined,o={}){ var s=me(D,this,'decode','TextDecoder').s, more=!!(o&&o.stream);\n"
    "      if(x===undefined) return decode(s,more,undefined,0,0);\n"
    "      if(ArrayBuffer.isView(x)) return decode(s,more,x.buffer,x.byteOffset,x.byteLength);\n"
    "      return decode(s,more,x,0,-1); } }\n"
    "  class TextEncoder{ constructor(){ E.set(this,1); }\n"
    "    get encoding(){ me(E,this,'encoding','TextEncoder'); return 'utf-8'; }\n"
    "    encode(s=''){ me(E,this,'encode','TextEncoder'); return encode(String(s)); }\n"
    "    encodeInto(s,d){ me(E,this,'encodeInto','TextEncoder'); if(arguments.length<2) throw new TypeError('TextEncoder.encodeInto: At least 2 arguments required, but only '+arguments.length+' passed');\n"
    "      if(!(d instanceof Uint8Array)) throw new TypeError('TextEncoder.encodeInto: Argument 2 does not implement interface Uint8Array.'); var r=into(String(s),d); return {read:r[0],written:r[1]}; } }\n"
    "  [[TextDecoder,'TextDecoder'],[TextEncoder,'TextEncoder']].forEach(function(c){ var P=c[0].prototype;\n"
    "    Object.getOwnPropertyNames(P).forEach(function(n){ if(n!=='constructor') Object.defineProperty(P,n,{enumerable:true}); });\n"
    "    Object.defineProperty(P,Symbol.toStringTag,{value:c[1],configurable:true});\n"
    "    Object.defineProperty(g,c[1],{value:c[0],writable:true,configurable:true,enumerable:false}); });\n"
    "})\n";

static tcd_encoding label_of(JSContext *ctx, JSValueConst v) {
    size_t n = 0;
    const char *s = JS_ToCStringLen(ctx, &n, v);
    tcd_encoding e = s != NULL ? tcd_label(s, n) : TCD_NONE;
    if (s != NULL) JS_FreeCString(ctx, s);
    return e;
}

static JSValue n_label(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    return JS_NewString(ctx, argc > 0 ? tcd_name(label_of(ctx, argv[0])) : "");
}

/* A decoder's state is a buffer the page never sees. */
static JSValue n_start(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc < 3) return JS_UNDEFINED;
    tcd_state st;
    memset(&st, 0, sizeof st);
    st.enc = (uint8_t)label_of(ctx, argv[0]);
    st.fatal = JS_ToBool(ctx, argv[1]) > 0;
    st.ignore_bom = JS_ToBool(ctx, argv[2]) > 0;
    return JS_NewArrayBufferCopy(ctx, (const uint8_t *)&st, sizeof st);
}

/* decode(state, stream, buffer|undefined, offset, length|-1). */
static JSValue n_decode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc < 5) return JS_UNDEFINED;
    size_t sn = 0, bn = 0;
    int64_t off = 0, len = 0;
    if (JS_ToInt64(ctx, &off, argv[3]) != 0 || JS_ToInt64(ctx, &len, argv[4]) != 0) return JS_EXCEPTION;
    const uint8_t *b = NULL;
    if (!JS_IsUndefined(argv[2])) {
        b = JS_GetArrayBuffer(ctx, &bn, argv[2]);
        if (b == NULL) {        /* not a buffer, or a detached (empty) one */
            JS_FreeValue(ctx, JS_GetException(ctx));
            if (!JS_IsArrayBuffer(argv[2]))
                return JS_ThrowTypeError(ctx, "TextDecoder.decode: Argument 1 could not be converted to any of: ArrayBufferView, ArrayBuffer.");
            bn = 0;
        }
    }
    if (off < 0 || (uint64_t)off > bn) off = (int64_t)bn;
    size_t room = bn - (size_t)off, n = len < 0 || (uint64_t)len > room ? room : (size_t)len;
    tcd_state *st = (tcd_state *)(void *)JS_GetArrayBuffer(ctx, &sn, argv[0]);
    if (st == NULL || sn != sizeof *st) return JS_ThrowTypeError(ctx, "TextDecoder: no state");
    char *o = NULL;
    size_t on = 0;
    switch (tcd_decode(st, b != NULL ? b + off : NULL, b != NULL ? n : 0, JS_ToBool(ctx, argv[1]) > 0, &o, &on)) {
    case TCD_OK: break;
    case TCD_ERR_INVALID: return JS_ThrowTypeError(ctx, "TextDecoder.decode: Decoding failed.");
    case TCD_ERR_NOMEM: return JS_ThrowOutOfMemory(ctx);
    default: return JS_ThrowTypeError(ctx, "TextDecoder: no state");
    }
    JSValue r = JS_NewStringLen(ctx, o, on);
    free(o);
    return r;
}

static JSValue n_encode(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    size_t n = 0;
    const char *s = argc > 0 ? JS_ToCStringLen(ctx, &n, argv[0]) : NULL;
    if (s == NULL) return JS_EXCEPTION;
    JSValue r = JS_NewUint8ArrayCopy(ctx, (const uint8_t *)s, n);
    JS_FreeCString(ctx, s);
    size_t rn = 0;
    uint8_t *p = JS_IsException(r) ? NULL : JS_GetUint8Array(ctx, &rn, r);
    if (p != NULL) tcd_scrub((char *)p, rn);
    return r;
}

/* into(string, Uint8Array): [UTF-16 units read, bytes written], whole characters only. */
static JSValue n_into(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc < 2) return JS_UNDEFINED;
    size_t n = 0, cap = 0, w = 0;
    uint32_t read = 0;
    const char *s = JS_ToCStringLen(ctx, &n, argv[0]);
    if (s == NULL) return JS_EXCEPTION;
    uint8_t *d = JS_GetUint8Array(ctx, &cap, argv[1]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); cap = 0; }
    while (w < n) {
        unsigned char c = (unsigned char)s[w];
        size_t k = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        if (k > n - w || k > cap - w) break;
        memcpy(d + w, s + w, k);
        w += k;
        read += k == 4 ? 2 : 1;
    }
    if (d != NULL) tcd_scrub((char *)d, w);
    JS_FreeCString(ctx, s);
    JSValue a = JS_NewArray(ctx);
    if (JS_IsException(a)) return a;
    (void)JS_SetPropertyUint32(ctx, a, 0, JS_NewUint32(ctx, read));
    (void)JS_SetPropertyUint32(ctx, a, 1, JS_NewInt64(ctx, (int64_t)w));
    return a;
}

int jtx_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue f = jn_host_eval(ctx, JTX_SHIM, sizeof JTX_SHIM - 1, "<text-shim>");
    JSValue args[5] = { JS_NewCFunction(ctx, n_label, "label", 1), JS_NewCFunction(ctx, n_start, "start", 3),
                        JS_NewCFunction(ctx, n_decode, "decode", 5), JS_NewCFunction(ctx, n_encode, "encode", 1),
                        JS_NewCFunction(ctx, n_into, "into", 2) };
    JSValue r = JS_IsException(f) ? JS_EXCEPTION : JS_Call(ctx, f, JS_UNDEFINED, 5, (JSValueConst *)args);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    for (size_t i = 0; i < 5; ++i) JS_FreeValue(ctx, args[i]);
    JS_FreeValue(ctx, f);
    return ok ? 0 : -1;
}
