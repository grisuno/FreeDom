/*
 * js_webgl -- WebGL 1/2 for a trusted page over a recorded command stream (spec/webgl.md).
 * The natives only append validated gl_wire records and carry a flush; everything the page can
 * name lives in the JS surface below, which hands out small integer ids, never GL names.
 */
#include "js_webgl.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gl_wire.h"
#include "js_native_internal.h"
#include "js_webgl_consts.h"

typedef struct jgl_stream { uint8_t *b; size_t n, cap; uint32_t flags; int used; } jgl_stream;

typedef struct jgl_state {
    jgl_exec_fn exec;
    void *user;
    jgl_stream s[GLW_MAX_CONTEXTS];
} jgl_state;

static JSClassID g_jgl_class;

static void jgl_finalizer(JSRuntime *rt, JSValue val) {
    (void)rt;
    jgl_state *st = (jgl_state *)JS_GetOpaque(val, g_jgl_class);
    if (st == NULL) return;
    for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b);
    free(st);
}
static JSClassDef JGL_CLASS = { "WebGLHost", .finalizer = jgl_finalizer };

static jgl_state *st_of(JSValueConst v) { return (jgl_state *)JS_GetOpaque(v, g_jgl_class); }

static jgl_stream *stream_of(JSContext *ctx, jgl_state *st, JSValueConst id) {
    int32_t i = -1;
    if (st == NULL || JS_ToInt32(ctx, &i, id) != 0 || i < 0 || (uint32_t)i >= GLW_MAX_CONTEXTS) return NULL;
    return st->s[i].used ? &st->s[i] : NULL;
}

/* N.create(flags) -> context id, or -1 past GLW_MAX_CONTEXTS. */
static JSValue n_create(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jgl_state *st = st_of(this_val);
    uint32_t flags = 0;
    if (st == NULL || argc < 1 || JS_ToUint32(ctx, &flags, argv[0]) != 0) return JS_NewInt32(ctx, -1);
    for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) {
        if (st->s[i].used) continue;
        st->s[i].used = 1;
        st->s[i].flags = flags & (GLW_FLAG_WEBGL2 | GLW_FLAG_ALPHA | GLW_FLAG_DEPTH | GLW_FLAG_STENCIL);
        st->s[i].n = 0;
        return JS_NewInt32(ctx, (int32_t)i);
    }
    return JS_NewInt32(ctx, -1);
}

/* The bytes of a blob argument: undefined/null = none, a string = its UTF-8, an ArrayBuffer or
 * a typed array view = its bytes. Returns 0, or -1 (not a blob type). *tmp must be freed with
 * JS_FreeCString when set. */
static int blob_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n, const char **tmp) {
    *p = NULL; *n = 0; *tmp = NULL;
    if (JS_IsUndefined(v) || JS_IsNull(v)) return 0;
    if (JS_IsString(v)) {
        size_t l = 0;
        const char *s = JS_ToCStringLen(ctx, &l, v);
        if (s == NULL) return -1;
        *tmp = s; *p = (const uint8_t *)s; *n = l;
        return 0;
    }
    size_t sz = 0;
    uint8_t *ab = JS_GetArrayBuffer(ctx, &sz, v);
    if (ab != NULL) { *p = ab; *n = sz; return 0; }
    JS_FreeValue(ctx, JS_GetException(ctx));
    size_t off = 0, len = 0, bpe = 0;
    JSValue buf = JS_GetTypedArrayBuffer(ctx, v, &off, &len, &bpe);
    if (JS_IsException(buf)) { JS_FreeValue(ctx, JS_GetException(ctx)); return -1; }
    ab = JS_GetArrayBuffer(ctx, &sz, buf);
    JS_FreeValue(ctx, buf);
    if (ab == NULL || off > sz || len > sz - off) { JS_FreeValue(ctx, JS_GetException(ctx)); return -1; }
    *p = ab + off; *n = len;
    return 0;
}

/* N.op(id, op, [args], blob) -> 0, or the glw_status that refused the record (nothing kept).
 * The record is decoded back on the spot, so a stream never carries what the parent would
 * reject as a whole. */
static JSValue n_op(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jgl_stream *s = argc >= 3 ? stream_of(ctx, st_of(this_val), argv[0]) : NULL;
    uint32_t op = 0, nargs = 0, a[GLW_MAX_ARGS];
    if (s == NULL || JS_ToUint32(ctx, &op, argv[1]) != 0 || op >= GLW_OP_COUNT) return JS_NewInt32(ctx, GLW_ERR_OP);
    JSValue lv = JS_GetPropertyStr(ctx, argv[2], "length");
    if (JS_ToUint32(ctx, &nargs, lv) != 0 || nargs > GLW_MAX_ARGS) { JS_FreeValue(ctx, lv); return JS_NewInt32(ctx, GLW_ERR_ARITY); }
    JS_FreeValue(ctx, lv);
    for (uint32_t i = 0; i < nargs; ++i) {
        JSValue e = JS_GetPropertyUint32(ctx, argv[2], i);
        double d = 0;
        int bad = JS_ToFloat64(ctx, &d, e) != 0;
        JS_FreeValue(ctx, e);
        if (bad) return JS_EXCEPTION;
        /* ints may be negative (offsets, references): two's complement into 32 bits */
        a[i] = (d >= 0) ? (uint32_t)(d > 4294967295.0 ? 4294967295.0 : d) : (uint32_t)(int32_t)(d < -2147483648.0 ? -2147483648.0 : d);
    }
    const uint8_t *bp = NULL;
    size_t bn = 0;
    const char *tmp = NULL;
    if (argc >= 4 && blob_of(ctx, argv[3], &bp, &bn, &tmp) != 0) return JS_NewInt32(ctx, GLW_ERR_BLOB);
    if (bn > GLW_MAX_STREAM) { if (tmp) JS_FreeCString(ctx, tmp); return JS_NewInt32(ctx, GLW_ERR_SIZE); }
    if (s->n == 0) {   /* room for the header, written at flush */
        if (s->cap < 4096u) {
            uint8_t *nb = (uint8_t *)realloc(s->b, 4096u);
            if (nb == NULL) { if (tmp) JS_FreeCString(ctx, tmp); return JS_NewInt32(ctx, GLW_ERR_SIZE); }
            s->b = nb;
            s->cap = 4096u;
        }
        memset(s->b, 0, GLW_HDR_BYTES);
        s->n = GLW_HDR_BYTES;
    }
    size_t at = s->n;
    glw_status r = glw_append(&s->b, &s->n, &s->cap, (uint16_t)op, a, (uint16_t)nargs, bp, (uint32_t)bn);
    if (tmp) JS_FreeCString(ctx, tmp);
    if (r != GLW_OK) return JS_NewInt32(ctx, r);
    size_t pos = at;
    glw_cmd c;
    int k = glw_next(s->b, s->n, &pos, &c);
    if (k != 1) { s->n = at; return JS_NewInt32(ctx, k < 0 ? -k : GLW_ERR_TRUNC); }
    return JS_NewInt32(ctx, 0);
}

static JSValue n_size(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jgl_stream *s = argc >= 1 ? stream_of(ctx, st_of(this_val), argv[0]) : NULL;
    return JS_NewFloat64(ctx, s ? (double)s->n : 0.0);
}

/* N.flush(id, w, h) -> [[value, Uint8Array|null], ...] for the stream's queries, or null when
 * there is no GPU (the context is lost). An empty stream answers []. */
static JSValue n_flush(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    jgl_state *st = st_of(this_val);
    jgl_stream *s = argc >= 3 ? stream_of(ctx, st, argv[0]) : NULL;
    uint32_t w = 0, h = 0;
    int32_t id = 0;
    if (s == NULL || JS_ToInt32(ctx, &id, argv[0]) != 0 || JS_ToUint32(ctx, &w, argv[1]) != 0
        || JS_ToUint32(ctx, &h, argv[2]) != 0) return JS_NULL;
    if (s->n == 0) return JS_NewArray(ctx);
    if (w > GLW_MAX_DIM) w = GLW_MAX_DIM;
    if (h > GLW_MAX_DIM) h = GLW_MAX_DIM;
    glw_hdr hd = { (uint32_t)id, w, h, s->flags };
    glw_write_hdr(s->b, &hd);
    uint8_t *rep = NULL;
    size_t rl = 0;
    int rc = st->exec != NULL ? st->exec(st->user, s->b, s->n, &rep, &rl) : 1;
    s->n = 0;
    if (s->cap > 4u * 1024u * 1024u) { free(s->b); s->b = NULL; s->cap = 0; }   /* do not hold a big upload */
    if (rc != 0) { free(rep); return JS_NULL; }
    JSValue arr = JS_NewArray(ctx);
    size_t pos = 0;
    glw_reply r;
    uint32_t i = 0;
    while (glw_reply_next(rep, rl, &pos, &r) == 1) {
        JSValue e = JS_NewArray(ctx);
        JS_SetPropertyUint32(ctx, e, 0, JS_NewInt32(ctx, r.value));
        JS_SetPropertyUint32(ctx, e, 1, r.blob_len ? JS_NewUint8ArrayCopy(ctx, r.blob, r.blob_len) : JS_NULL);
        JS_SetPropertyUint32(ctx, arr, i++, e);
    }
    free(rep);
    return arr;
}

static const JSCFunctionListEntry NATIVES[] = {
    JS_CFUNC_DEF("create", 1, n_create),
    JS_CFUNC_DEF("op", 4, n_op),
    JS_CFUNC_DEF("size", 1, n_size),
    JS_CFUNC_DEF("flush", 3, n_flush),
};

static const char *const OPN[GLW_OP_COUNT] = {
    [GLW_NOP] = "NOP", [GLW_CREATE_BUFFER] = "CREATE_BUFFER", [GLW_DELETE_BUFFER] = "DELETE_BUFFER",
    [GLW_CREATE_SHADER] = "CREATE_SHADER", [GLW_DELETE_SHADER] = "DELETE_SHADER", [GLW_SHADER_SOURCE] = "SHADER_SOURCE",
    [GLW_COMPILE_SHADER] = "COMPILE_SHADER", [GLW_CREATE_PROGRAM] = "CREATE_PROGRAM", [GLW_DELETE_PROGRAM] = "DELETE_PROGRAM",
    [GLW_ATTACH_SHADER] = "ATTACH_SHADER", [GLW_DETACH_SHADER] = "DETACH_SHADER", [GLW_LINK_PROGRAM] = "LINK_PROGRAM",
    [GLW_USE_PROGRAM] = "USE_PROGRAM", [GLW_BIND_ATTRIB_LOCATION] = "BIND_ATTRIB_LOCATION",
    [GLW_CREATE_TEXTURE] = "CREATE_TEXTURE", [GLW_DELETE_TEXTURE] = "DELETE_TEXTURE", [GLW_BIND_TEXTURE] = "BIND_TEXTURE",
    [GLW_ACTIVE_TEXTURE] = "ACTIVE_TEXTURE", [GLW_TEX_PARAMETERI] = "TEX_PARAMETERI", [GLW_TEX_IMAGE_2D] = "TEX_IMAGE_2D",
    [GLW_TEX_SUB_IMAGE_2D] = "TEX_SUB_IMAGE_2D", [GLW_GENERATE_MIPMAP] = "GENERATE_MIPMAP",
    [GLW_CREATE_FRAMEBUFFER] = "CREATE_FRAMEBUFFER", [GLW_DELETE_FRAMEBUFFER] = "DELETE_FRAMEBUFFER",
    [GLW_BIND_FRAMEBUFFER] = "BIND_FRAMEBUFFER", [GLW_FRAMEBUFFER_TEXTURE_2D] = "FRAMEBUFFER_TEXTURE_2D",
    [GLW_CREATE_RENDERBUFFER] = "CREATE_RENDERBUFFER", [GLW_DELETE_RENDERBUFFER] = "DELETE_RENDERBUFFER",
    [GLW_BIND_RENDERBUFFER] = "BIND_RENDERBUFFER", [GLW_RENDERBUFFER_STORAGE] = "RENDERBUFFER_STORAGE",
    [GLW_FRAMEBUFFER_RENDERBUFFER] = "FRAMEBUFFER_RENDERBUFFER", [GLW_CREATE_VAO] = "CREATE_VAO",
    [GLW_DELETE_VAO] = "DELETE_VAO", [GLW_BIND_VAO] = "BIND_VAO", [GLW_BIND_BUFFER] = "BIND_BUFFER",
    [GLW_BUFFER_DATA] = "BUFFER_DATA", [GLW_BUFFER_SUB_DATA] = "BUFFER_SUB_DATA",
    [GLW_VERTEX_ATTRIB_POINTER] = "VERTEX_ATTRIB_POINTER", [GLW_VERTEX_ATTRIB_IPOINTER] = "VERTEX_ATTRIB_IPOINTER",
    [GLW_ENABLE_VAA] = "ENABLE_VAA", [GLW_DISABLE_VAA] = "DISABLE_VAA", [GLW_VERTEX_ATTRIB_DIVISOR] = "VERTEX_ATTRIB_DIVISOR",
    [GLW_VERTEX_ATTRIB4F] = "VERTEX_ATTRIB4F", [GLW_UNIFORM] = "UNIFORM", [GLW_VIEWPORT] = "VIEWPORT",
    [GLW_SCISSOR] = "SCISSOR", [GLW_CLEAR_COLOR] = "CLEAR_COLOR", [GLW_CLEAR_DEPTH] = "CLEAR_DEPTH",
    [GLW_CLEAR_STENCIL] = "CLEAR_STENCIL", [GLW_CLEAR] = "CLEAR", [GLW_ENABLE] = "ENABLE", [GLW_DISABLE] = "DISABLE",
    [GLW_BLEND_FUNC] = "BLEND_FUNC", [GLW_BLEND_FUNC_SEPARATE] = "BLEND_FUNC_SEPARATE",
    [GLW_BLEND_EQUATION] = "BLEND_EQUATION", [GLW_BLEND_EQUATION_SEPARATE] = "BLEND_EQUATION_SEPARATE",
    [GLW_BLEND_COLOR] = "BLEND_COLOR", [GLW_DEPTH_FUNC] = "DEPTH_FUNC", [GLW_DEPTH_MASK] = "DEPTH_MASK",
    [GLW_COLOR_MASK] = "COLOR_MASK", [GLW_CULL_FACE] = "CULL_FACE", [GLW_FRONT_FACE] = "FRONT_FACE",
    [GLW_LINE_WIDTH] = "LINE_WIDTH", [GLW_POLYGON_OFFSET] = "POLYGON_OFFSET", [GLW_STENCIL_FUNC] = "STENCIL_FUNC",
    [GLW_STENCIL_OP] = "STENCIL_OP", [GLW_STENCIL_MASK] = "STENCIL_MASK", [GLW_DRAW_ARRAYS] = "DRAW_ARRAYS",
    [GLW_DRAW_ELEMENTS] = "DRAW_ELEMENTS", [GLW_DRAW_ARRAYS_INSTANCED] = "DRAW_ARRAYS_INSTANCED",
    [GLW_DRAW_ELEMENTS_INSTANCED] = "DRAW_ELEMENTS_INSTANCED", [GLW_DRAW_BUFFERS] = "DRAW_BUFFERS",
    [GLW_GET_ERROR] = "GET_ERROR", [GLW_GET_SHADER_PARAM] = "GET_SHADER_PARAM",
    [GLW_GET_SHADER_INFO_LOG] = "GET_SHADER_INFO_LOG", [GLW_GET_PROGRAM_PARAM] = "GET_PROGRAM_PARAM",
    [GLW_GET_PROGRAM_INFO_LOG] = "GET_PROGRAM_INFO_LOG", [GLW_GET_ATTRIB_LOCATION] = "GET_ATTRIB_LOCATION",
    [GLW_GET_UNIFORM_LOCATION] = "GET_UNIFORM_LOCATION", [GLW_GET_ACTIVE] = "GET_ACTIVE",
    [GLW_CHECK_FRAMEBUFFER] = "CHECK_FRAMEBUFFER", [GLW_READ_PIXELS] = "READ_PIXELS", [GLW_PRESENT] = "PRESENT",
    [GLW_FINISH] = "FINISH",
};

/* The page surface. O = op codes, K1/K2 = WebGL 1 / WebGL 2 constants. */
static const char JGL_SHIM[] =
    "(function(O,K1,K2){ var g=__G, N=g.__glN; delete g.__glN; if(!N) return;"
    "  var F32=new Float32Array(1), U32=new Uint32Array(F32.buffer);"
    "  function fb(x){ F32[0]=+x; return U32[0]; }"
    "  var ERR={1:0x0500,4:0x0500,5:0x0501,6:0x0501,7:0x0501,3:0x0501,2:0x0501,8:0x0501};"
    "  function ill(){ throw new TypeError('Illegal constructor'); }"
    "  function cls(n){ var C=function(){ ill(); }; Object.defineProperty(C,'name',{value:n}); try{ Object.defineProperty(C.prototype,Symbol.toStringTag,{value:n,configurable:true}); }catch(e){}"
    "    Object.defineProperty(g,n,{value:C,writable:true,configurable:true,enumerable:false}); return C; }"
    "  var Buf=cls('WebGLBuffer'), Shd=cls('WebGLShader'), Prg=cls('WebGLProgram'), Tex=cls('WebGLTexture'),"
    "    Fbo=cls('WebGLFramebuffer'), Rbo=cls('WebGLRenderbuffer'), Loc=cls('WebGLUniformLocation'), Vao=cls('WebGLVertexArrayObject'),"
    "    AI=cls('WebGLActiveInfo'), SPF=cls('WebGLShaderPrecisionFormat'), GL1=cls('WebGLRenderingContext'), GL2=cls('WebGL2RenderingContext'),"
    "    CE=cls('WebGLContextEvent');"
    "  var OB=new WeakMap(), ST=new WeakMap();"
    "  var KIND={b:Buf,s:Shd,p:Prg,t:Tex,f:Fbo,r:Rbo,v:Vao};"
    "  function st(o){ var s=ST.get(o); if(!s) throw new TypeError(\"'WebGLRenderingContext' method called on an incompatible receiver\"); return s; }"
    "  function err(s,e){ if(!s.err) s.err=e; }"
    "  function op(s,code,args,blob){ if(s.lost) return false;"
    "    if(N.size(s.id)>64*1024*1024) flush(s);"
    "    var r=N.op(s.id,O[code],args||[],blob); if(r!==0){ err(s,ERR[r]||0x0501); return false; } return true; }"
    "  function flush(s){ if(s.lost) return null; var r=N.flush(s.id,s.el.width,s.el.height);"
    "    if(r===null){ s.lost=true; s.err=0; try{ s.el.dispatchEvent(new g.Event('webglcontextlost')); }catch(e){} } return r; }"
    "  function q(s,code,args,blob){ if(!op(s,code,args,blob)) return null; var r=flush(s); return (r&&r.length)?r[r.length-1]:null; }"
    "  function mkobj(s,k){ var C=KIND[k], id=s.free[k].length?s.free[k].pop():++s.next[k]; if(id>4096){ err(s,0x0505); return null; }"
    "    var o=Object.create(C.prototype); OB.set(o,{s:s,id:id,k:k,dead:false}); return o; }"
    "  function idOf(s,o,k,nullok){ if(o===null||o===undefined){ if(nullok) return 0; err(s,0x0501); return -1; }"
    "    var r=OB.get(o); if(!r||r.k!==k){ throw new TypeError('Argument is not a '+KIND[k].name); }"
    "    if(r.s!==s||r.dead){ err(s,0x0502); return -1; } return r.id; }"
    "  function del(s,o,k,code){ if(o===null||o===undefined) return; var r=OB.get(o); if(!r||r.k!==k||r.s!==s||r.dead) return;"
    "    r.dead=true; op(s,code,[r.id]); s.free[k].push(r.id); }"
    "  function dirty(s){ if(s.dirty) return; s.dirty=true; var f=function(){ present(s); };"
    "    if(typeof g.queueMicrotask==='function') g.queueMicrotask(f); else Promise.resolve().then(f); }"
    "  function present(s){ if(!s.dirty||s.lost) return; s.dirty=false; if(!op(s,'PRESENT',[])) return; var r=flush(s);"
    "    if(!r||!r.length) return; var px=r[r.length-1][1], w=Math.min(4096,s.el.width||1), h=Math.min(4096,s.el.height||1);"
    "    if(px&&typeof g.__c2dGLPut==='function') g.__c2dGLPut(s.el,px,w,h); }"
    /* pixel formats: bytes per pixel of (format, type) for uploads (same rules as gl_wire) */
    "  function comps(f){ return f===0x1908?4:f===0x1907?3:(f===0x190A||f===0x8227||f===0x84F9)?2:1; }"
    "  function bpp(f,t){ if(t===0x8363||t===0x8033||t===0x8034) return 2; if(t===0x84FA) return 4;"
    "    var c=comps(f); return (t===0x1401)?c:(t===0x1403||t===0x140B||t===0x8D61)?c*2:c*4; }"
    "  function viewBytes(v){ return new Uint8Array(v.buffer,v.byteOffset,v.byteLength); }"
    /* tight rows of w x h from an ArrayBufferView honoring UNPACK_ALIGNMENT, then flip/premultiply */
    "  function packView(s,v,w,h,f,t){ var row=w*bpp(f,t), al=s.unpack.align, stride=Math.ceil(row/al)*al;"
    "    var src=viewBytes(v); if(h>0&&src.length<stride*(h-1)+row){ err(s,0x0502); return null; }"
    "    var out=new Uint8Array(row*h); for(var y=0;y<h;y++){ var sy=s.unpack.flip?(h-1-y):y; out.set(src.subarray(sy*stride,sy*stride+row),y*row); }"
    "    if(s.unpack.premul&&f===0x1908&&t===0x1401) premul(out); return out; }"
    "  function premul(u){ for(var i=0;i<u.length;i+=4){ var a=u[i+3]; if(a<255){ u[i]=(u[i]*a+127)/255|0; u[i+1]=(u[i+1]*a+127)/255|0; u[i+2]=(u[i+2]*a+127)/255|0; } } }"
    /* a DOM source (img, canvas, ImageBitmap, video, ImageData) as RGBA, converted to f/t */
    "  function domPixels(s,src,f,t){ var px=null, w=0, h=0;"
    "    if(src&&src.data&&typeof src.width==='number'&&!(src instanceof g.HTMLElement)&&src.data.length!==undefined){ w=src.width; h=src.height; px=new Uint8Array(src.data.buffer,src.data.byteOffset,src.data.length); }"
    "    else if(typeof g.__c2dRGBA==='function'){ var r=g.__c2dRGBA(src); if(r){ w=r.w; h=r.h; px=r.data; } }"
    "    if(!px){ err(s,0x0501); return null; }"
    "    if(t!==0x1401){ err(s,0x0502); return null; }"
    "    var c=comps(f), out=new Uint8Array(w*h*c);"
    "    for(var y=0;y<h;y++){ var sy=s.unpack.flip?(h-1-y):y; for(var x=0;x<w;x++){ var i=(sy*w+x)*4, o=(y*w+x)*c, a=px[i+3];"
    "      var R=px[i],G=px[i+1],B=px[i+2]; if(s.unpack.premul&&a<255){ R=(R*a+127)/255|0; G=(G*a+127)/255|0; B=(B*a+127)/255|0; }"
    "      if(f===0x1908){ out[o]=R; out[o+1]=G; out[o+2]=B; out[o+3]=a; } else if(f===0x1907){ out[o]=R; out[o+1]=G; out[o+2]=B; }"
    "      else if(f===0x1909||f===0x1903){ out[o]=R; } else if(f===0x1906){ out[o]=a; } else if(f===0x190A||f===0x8227){ out[o]=R; out[o+1]=a; } } }"
    "    return {w:w,h:h,data:out}; }"
    "  var LIM={0x0D33:4096,0x84E8:4096,0x851C:4096,0x8869:16,0x8872:16,0x8B4D:32,0x8B4C:16,0x8DFB:1024,0x8DFD:1024,0x8DFC:30,"
    "    0x0D3A:[4096,4096],0x846E:[1,1],0x846D:[1,1024],0x0D50:4,0x0D52:8,0x0D53:8,0x0D54:8,0x0D55:8,0x0D56:24,0x0D57:8,0x80A9:0,0x80A8:0,"
    "    0x8073:256,0x88FF:256,0x8CDF:8,0x8824:8,0x8D57:4,0x8A30:16384,0x8A2F:24,0x8A2B:12,0x8A2D:12,0x8A2E:24,0x8B4A:4096,0x8B49:4096,"
    "    0x9122:64,0x9125:60,0x8905:7,0x8904:-8,0x8D6B:4294967295,0x84FD:2,0x8B4B:16};"
    "  function proto(C,K,two){ var P=C.prototype;"
    "    for(var k in K) { Object.defineProperty(P,k,{value:K[k],enumerable:true}); Object.defineProperty(C,k,{value:K[k],enumerable:true}); }"
    "    function m(n,f){ Object.defineProperty(P,n,{value:f,writable:true,configurable:true,enumerable:true}); }"
    "    function a(n,f){ Object.defineProperty(P,n,{get:f,configurable:true,enumerable:true}); }"
    "    a('canvas',function(){ return st(this).el; });"
    "    a('drawingBufferWidth',function(){ return Math.min(4096,st(this).el.width); });"
    "    a('drawingBufferHeight',function(){ return Math.min(4096,st(this).el.height); });"
    "    a('drawingBufferColorSpace',function(){ return 'srgb'; });"
    "    m('getContextAttributes',function(){ var s=st(this); if(s.lost) return null; var x={}; for(var k in s.attrs) x[k]=s.attrs[k]; return x; });"
    "    m('isContextLost',function(){ return st(this).lost; });"
    "    var EXT=two?['EXT_color_buffer_float','EXT_color_buffer_half_float','OES_texture_float_linear','WEBGL_lose_context']"
    "      :['ANGLE_instanced_arrays','EXT_blend_minmax','OES_element_index_uint','OES_standard_derivatives','OES_texture_float','OES_texture_float_linear','OES_texture_half_float','OES_vertex_array_object','WEBGL_depth_texture','WEBGL_lose_context'];"
    "    m('getSupportedExtensions',function(){ return st(this).lost?null:EXT.slice(); });"
    "    m('getExtension',function(n){ var s=st(this), gl=this; n=String(n); if(EXT.indexOf(n)<0) return null; if(s.ext[n]) return s.ext[n]; var e={};"
    "      if(n==='OES_vertex_array_object'){ e.VERTEX_ARRAY_BINDING_OES=0x85B5; e.createVertexArrayOES=function(){ return gl.createVertexArray(); };"
    "        e.deleteVertexArrayOES=function(v){ gl.deleteVertexArray(v); }; e.bindVertexArrayOES=function(v){ gl.bindVertexArray(v); }; e.isVertexArrayOES=function(v){ return gl.isVertexArray(v); }; }"
    "      if(n==='ANGLE_instanced_arrays'){ e.VERTEX_ATTRIB_ARRAY_DIVISOR_ANGLE=0x88FE; e.drawArraysInstancedANGLE=function(a,b,c,d){ gl.drawArraysInstanced(a,b,c,d); };"
    "        e.drawElementsInstancedANGLE=function(a,b,c,d,f){ gl.drawElementsInstanced(a,b,c,d,f); }; e.vertexAttribDivisorANGLE=function(i,d){ gl.vertexAttribDivisor(i,d); }; }"
    "      if(n==='EXT_blend_minmax'){ e.MIN_EXT=0x8007; e.MAX_EXT=0x8008; }"
    "      if(n==='OES_texture_half_float'){ e.HALF_FLOAT_OES=0x8D61; }"
    "      if(n==='WEBGL_depth_texture'){ e.UNSIGNED_INT_24_8_WEBGL=0x84FA; }"
    "      if(n==='WEBGL_lose_context'){ e.loseContext=function(){}; e.restoreContext=function(){}; }"
    "      s.ext[n]=e; return e; });"
    /* objects */
    "    [['Buffer','b','BUFFER'],['Shader','s','SHADER'],['Program','p','PROGRAM'],['Texture','t','TEXTURE'],['Framebuffer','f','FRAMEBUFFER'],['Renderbuffer','r','RENDERBUFFER']].forEach(function(d){"
    "      if(d[1]!=='s') m('create'+d[0],function(){ var s=st(this), o=mkobj(s,d[1]); if(!o) return null; op(s,'CREATE_'+d[2],[OB.get(o).id]); return o; });"
    "      m('delete'+d[0],function(o){ del(st(this),o,d[1],'DELETE_'+d[2]); });"
    "      m('is'+d[0],function(o){ var r=o&&OB.get(o); return !!(r&&r.k===d[1]&&r.s===st(this)&&!r.dead); }); });"
    "    m('createShader',function(t){ var s=st(this); if(t!==0x8B30&&t!==0x8B31){ err(s,0x0500); return null; } var o=mkobj(s,'s'); if(!o) return null;"
    "      OB.get(o).type=t; OB.get(o).src=''; op(s,'CREATE_SHADER',[OB.get(o).id,t]); return o; });"
    "    if(two){ m('createVertexArray',function(){ var s=st(this), o=mkobj(s,'v'); if(!o) return null; op(s,'CREATE_VAO',[OB.get(o).id]); return o; });"
    "      m('deleteVertexArray',function(o){ var s=st(this); if(s.vao===o) s.vao=null; del(s,o,'v','DELETE_VAO'); });"
    "      m('isVertexArray',function(o){ var r=o&&OB.get(o); return !!(r&&r.k==='v'&&r.s===st(this)&&!r.dead); });"
    "      m('bindVertexArray',function(o){ var s=st(this), id=idOf(s,o,'v',true); if(id<0) return; s.vao=o||null; op(s,'BIND_VAO',[id]); }); }"
    "    else { m('createVertexArray',function(){ var s=st(this), o=mkobj(s,'v'); if(!o) return null; op(s,'CREATE_VAO',[OB.get(o).id]); return o; });"
    "      m('deleteVertexArray',function(o){ var s=st(this); if(s.vao===o) s.vao=null; del(s,o,'v','DELETE_VAO'); });"
    "      m('isVertexArray',function(o){ var r=o&&OB.get(o); return !!(r&&r.k==='v'&&r.s===st(this)&&!r.dead); });"
    "      m('bindVertexArray',function(o){ var s=st(this), id=idOf(s,o,'v',true); if(id<0) return; s.vao=o||null; op(s,'BIND_VAO',[id]); }); }"
    /* shaders and programs */
    "    m('shaderSource',function(sh,src){ var s=st(this), id=idOf(s,sh,'s'); if(id<0) return; src=String(src); OB.get(sh).src=src; op(s,'SHADER_SOURCE',[id],src); });"
    "    m('getShaderSource',function(sh){ var r=sh&&OB.get(sh); return r&&r.k==='s'?r.src:null; });"
    "    m('compileShader',function(sh){ var s=st(this), id=idOf(s,sh,'s'); if(id>=0) op(s,'COMPILE_SHADER',[id]); });"
    "    m('attachShader',function(p,sh){ var s=st(this), a=idOf(s,p,'p'), b=idOf(s,sh,'s'); if(a>=0&&b>=0) op(s,'ATTACH_SHADER',[a,b]); });"
    "    m('detachShader',function(p,sh){ var s=st(this), a=idOf(s,p,'p'), b=idOf(s,sh,'s'); if(a>=0&&b>=0) op(s,'DETACH_SHADER',[a,b]); });"
    "    m('getAttachedShaders',function(p){ return []; });"
    "    m('linkProgram',function(p){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return; OB.get(p).locs={}; op(s,'LINK_PROGRAM',[id]); });"
    "    m('validateProgram',function(p){});"
    "    m('useProgram',function(p){ var s=st(this), id=idOf(s,p,'p',true); if(id<0) return; s.prog=p||null; op(s,'USE_PROGRAM',[id]); });"
    "    m('getShaderParameter',function(sh,pn){ var s=st(this), id=idOf(s,sh,'s'); if(id<0) return null; if(pn===0x8B4F) return OB.get(sh).type;"
    "      var r=q(s,'GET_SHADER_PARAM',[id,pn]); if(!r) return null; return (pn===0x8B81||pn===0x8B80)?!!r[0]:r[0]; });"
    "    m('getProgramParameter',function(p,pn){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return null;"
    "      var r=q(s,'GET_PROGRAM_PARAM',[id,pn]); if(!r) return null; return (pn===0x8B82||pn===0x8B80||pn===0x8B83)?!!r[0]:r[0]; });"
    "    function logOf(r){ if(!r) return null; return r[1]?new g.TextDecoder().decode(r[1]):''; }"
    "    m('getShaderInfoLog',function(sh){ var s=st(this), id=idOf(s,sh,'s'); if(id<0) return null; return logOf(q(s,'GET_SHADER_INFO_LOG',[id])); });"
    "    m('getProgramInfoLog',function(p){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return null; return logOf(q(s,'GET_PROGRAM_INFO_LOG',[id])); });"
    "    m('bindAttribLocation',function(p,i,n){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return; n=String(n); if(i>=16||!n.length||n.length>256){ err(s,0x0501); return; } op(s,'BIND_ATTRIB_LOCATION',[id,i],n); });"
    "    m('getAttribLocation',function(p,n){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return -1; n=String(n); if(!n.length||n.length>256) return -1; var r=q(s,'GET_ATTRIB_LOCATION',[id],n); return r?r[0]:-1; });"
    "    m('getUniformLocation',function(p,n){ var s=st(this), id=idOf(s,p,'p'); if(id<0) return null; n=String(n); if(!n.length||n.length>256) return null;"
    "      var R=OB.get(p); R.locs=R.locs||{}; if(Object.prototype.hasOwnProperty.call(R.locs,n)) return R.locs[n];"
    "      var lid=s.lfree.length?s.lfree.pop():++s.lnext; if(lid>4096){ err(s,0x0505); return null; }"
    "      var r=q(s,'GET_UNIFORM_LOCATION',[id,lid],n); if(!r||!r[0]){ s.lfree.push(lid); R.locs[n]=null; return null; }"
    "      var o=Object.create(Loc.prototype); OB.set(o,{s:s,id:lid,k:'l',prog:p}); R.locs[n]=o; return o; });"
    "    m('getActiveUniform',function(p,i){ return active(this,p,i,1); });"
    "    m('getActiveAttrib',function(p,i){ return active(this,p,i,0); });"
    "    function active(gl,p,i,u){ var s=st(gl), id=idOf(s,p,'p'); if(id<0) return null; var r=q(s,'GET_ACTIVE',[id,u,i>>>0]); if(!r||r[0]<0||!r[1]) return null;"
    "      var b=r[1], t=b[0]|(b[1]<<8)|(b[2]<<16)|(b[3]<<24), nm=new g.TextDecoder().decode(b.subarray(4));"
    "      var o=Object.create(AI.prototype); Object.defineProperty(o,'size',{value:r[0],enumerable:true}); Object.defineProperty(o,'type',{value:t>>>0,enumerable:true});"
    "      Object.defineProperty(o,'name',{value:nm,enumerable:true}); return o; }"
    "    m('getShaderPrecisionFormat',function(sh,pr){ var o=Object.create(SPF.prototype), i=(pr>=0x8DF3);"
    "      Object.defineProperty(o,'rangeMin',{value:i?31:127}); Object.defineProperty(o,'rangeMax',{value:i?30:127}); Object.defineProperty(o,'precision',{value:i?0:23}); return o; });"
    /* uniforms */
    "    function uni(gl,loc,kind,n,data,tr){ var s=st(gl); if(loc===null||loc===undefined) return; var r=OB.get(loc); if(!r||r.k!=='l'){ throw new TypeError('Argument 1 is not a WebGLUniformLocation'); }"
    "      if(r.s!==s){ err(s,0x0502); return; } if(r.prog!==s.prog){ err(s,0x0502); return; }"
    "      var c=[1,2,3,4,1,2,3,4,4,9,16,1,2,3,4][kind], isI=(kind>=4&&kind<=7), isU=kind>=11;"
    "      var arr=isU?new Uint32Array(data):isI?new Int32Array(data):new Float32Array(data); if(!arr.length||arr.length%c){ err(s,0x0501); return; }"
    "      op(s,'UNIFORM',[r.id,kind,arr.length/c,tr?1:0],arr); }"
    "    var UK={f:0,i:4,ui:11};"
    "    [1,2,3,4].forEach(function(n){ ['f','i'].concat(two?['ui']:[]).forEach(function(t){"
    "      m('uniform'+n+t,function(loc){ uni(this,loc,UK[t]+n-1,n,Array.prototype.slice.call(arguments,1,1+n)); });"
    "      m('uniform'+n+t+'v',function(loc,v,so,sl){ var a=(v&&v.length!==undefined)?Array.prototype.slice.call(v,so||0,sl?(so||0)+sl:undefined):[]; uni(this,loc,UK[t]+n-1,n,a); }); }); });"
    "    [2,3,4].forEach(function(n){ m('uniformMatrix'+n+'fv',function(loc,tr,v,so,sl){ var a=(v&&v.length!==undefined)?Array.prototype.slice.call(v,so||0,sl?(so||0)+sl:undefined):[];"
    "      if(tr&&!two){ err(st(this),0x0501); return; } uni(this,loc,6+n,n,a,tr); }); });"
    /* buffers and attributes */
    "    m('bindBuffer',function(t,b){ var s=st(this), id=idOf(s,b,'b',true); if(id<0) return; if(t!==0x8892&&t!==0x8893&&!(two&&(t===0x8F36||t===0x8F37||t===0x8A11))){ err(s,0x0500); return; }"
    "      if(op(s,'BIND_BUFFER',[t,id])) s.bind[t]=b||null; });"
    "    m('bufferData',function(t,d,u,so,ln){ var s=st(this); if(typeof d==='number'){ var n=Math.max(0,d|0); op(s,'BUFFER_DATA',[t,u,n]); return; }"
    "      if(d===null||d===undefined){ err(s,0x0501); return; } var b=(d instanceof ArrayBuffer)?new Uint8Array(d):viewBytes(d);"
    "      if(so!==undefined&&ArrayBuffer.isView(d)){ var e=d.BYTES_PER_ELEMENT||1; b=b.subarray(so*e, ln?(so+ln)*e:undefined); }"
    "      op(s,'BUFFER_DATA',[t,u,b.length],b); });"
    "    m('bufferSubData',function(t,off,d,so,ln){ var s=st(this); if(d===null||d===undefined){ err(s,0x0501); return; } var b=(d instanceof ArrayBuffer)?new Uint8Array(d):viewBytes(d);"
    "      if(so!==undefined&&ArrayBuffer.isView(d)){ var e=d.BYTES_PER_ELEMENT||1; b=b.subarray(so*e, ln?(so+ln)*e:undefined); } if(b.length) op(s,'BUFFER_SUB_DATA',[t,off],b); });"
    "    m('vertexAttribPointer',function(i,n,t,nm,str,off){ var s=st(this); if(!s.bind[0x8892]){ err(s,0x0502); return; } op(s,'VERTEX_ATTRIB_POINTER',[i,n,t,nm?1:0,str,off]); });"
    "    if(two) m('vertexAttribIPointer',function(i,n,t,str,off){ var s=st(this); if(!s.bind[0x8892]){ err(s,0x0502); return; } op(s,'VERTEX_ATTRIB_IPOINTER',[i,n,t,str,off]); });"
    "    m('enableVertexAttribArray',function(i){ op(st(this),'ENABLE_VAA',[i]); });"
    "    m('disableVertexAttribArray',function(i){ op(st(this),'DISABLE_VAA',[i]); });"
    "    m('vertexAttribDivisor',function(i,d){ op(st(this),'VERTEX_ATTRIB_DIVISOR',[i,d]); });"
    "    [1,2,3,4].forEach(function(n){ function va(gl,i,v){ var x=[0,0,0,1]; for(var k=0;k<n;k++) x[k]=+v[k]; op(st(gl),'VERTEX_ATTRIB4F',[i,fb(x[0]),fb(x[1]),fb(x[2]),fb(x[3])]); }"
    "      m('vertexAttrib'+n+'f',function(i){ va(this,i,Array.prototype.slice.call(arguments,1)); });"
    "      m('vertexAttrib'+n+'fv',function(i,v){ va(this,i,v); }); });"
    "    m('getVertexAttrib',function(){ return null; });"
    "    m('getBufferParameter',function(){ return null; });"
    /* textures */
    "    m('bindTexture',function(t,x){ var s=st(this), id=idOf(s,x,'t',true); if(id<0) return; if(op(s,'BIND_TEXTURE',[t,id])) s.tex[s.unit+':'+t]=x||null; });"
    "    m('activeTexture',function(u){ var s=st(this); if(op(s,'ACTIVE_TEXTURE',[u])) s.unit=u; });"
    "    m('texParameteri',function(t,p,v){ op(st(this),'TEX_PARAMETERI',[t,p,v|0]); });"
    "    m('texParameterf',function(t,p,v){ op(st(this),'TEX_PARAMETERI',[t,p,Math.round(v)|0]); });"
    "    m('getTexParameter',function(){ return null; });"
    "    m('generateMipmap',function(t){ op(st(this),'GENERATE_MIPMAP',[t]); });"
    "    m('pixelStorei',function(p,v){ var s=st(this); if(p===0x0CF5) s.unpack.align=(v===1||v===2||v===4||v===8)?v:s.unpack.align;"
    "      else if(p===0x9240) s.unpack.flip=!!v; else if(p===0x9241) s.unpack.premul=!!v; else if(p===0x0D05) s.pack=v; });"
    "    function fixFmt(f,t){ if(!two) return f; return f; }"
    "    m('texImage2D',function(t,l,ifm,a,b,c,d,e,f){ var s=st(this);"
    "      if(arguments.length>=8){ var w=a,h=b,fm=d,ty=e,px=f; if(c!==0){ err(s,0x0501); return; }"
    "        if(px===null||px===undefined){ op(s,'TEX_IMAGE_2D',[t,l,ifm,w,h,fm,ty]); return; }"
    "        var u=packView(s,px,w,h,fm,ty); if(u) op(s,'TEX_IMAGE_2D',[t,l,ifm,w,h,fm,ty],u); return; }"
    "      var r=domPixels(s,c,a,b); if(r) op(s,'TEX_IMAGE_2D',[t,l,ifm,r.w,r.h,a,b],r.data); });"
    "    m('texSubImage2D',function(t,l,x,y,a,b,c,d,e){ var s=st(this);"
    "      if(arguments.length>=9){ var w=a,h=b,fm=c,ty=d,px=e; if(px===null||px===undefined){ err(s,0x0501); return; }"
    "        var u=packView(s,px,w,h,fm,ty); if(u) op(s,'TEX_SUB_IMAGE_2D',[t,l,x,y,w,h,fm,ty],u); return; }"
    "      var r=domPixels(s,c,a,b); if(r) op(s,'TEX_SUB_IMAGE_2D',[t,l,x,y,r.w,r.h,a,b],r.data); });"
    "    if(two){ m('texStorage2D',function(t,lv,ifm,w,h){ var s=st(this); for(var i=0;i<lv;i++){ op(s,'TEX_IMAGE_2D',[t,i,ifm,Math.max(1,w>>i),Math.max(1,h>>i),base(ifm),btype(ifm)]); } }); }"
    "    function base(f){ var m2={0x8058:0x1908,0x8051:0x1907,0x8229:0x1903,0x822B:0x8227,0x881A:0x1908,0x8814:0x1908,0x822E:0x1903,0x8230:0x8227,0x822D:0x1903,0x822F:0x8227,0x8815:0x1907,0x881B:0x1907,0x81A5:0x1902,0x81A6:0x1902,0x88F0:0x84F9,0x8CAC:0x1902,0x8C43:0x1908,0x8C41:0x1907}; return m2[f]||f; }"
    "    function btype(f){ var m2={0x881A:0x140B,0x8814:0x1406,0x822E:0x1406,0x8230:0x1406,0x822D:0x140B,0x822F:0x140B,0x8815:0x1406,0x881B:0x140B,0x81A5:0x1403,0x81A6:0x1405,0x88F0:0x84FA,0x8CAC:0x1406}; return m2[f]||0x1401; }"
    /* framebuffers */
    "    m('bindFramebuffer',function(t,f){ var s=st(this), id=idOf(s,f,'f',true); if(id<0) return; if(op(s,'BIND_FRAMEBUFFER',[t,id])) s.fbo=f||null; });"
    "    m('framebufferTexture2D',function(t,at,tt,x,l){ var s=st(this), id=idOf(s,x,'t',true); if(id>=0) op(s,'FRAMEBUFFER_TEXTURE_2D',[t,at,tt,id,l|0]); });"
    "    m('bindRenderbuffer',function(t,r){ var s=st(this), id=idOf(s,r,'r',true); if(id<0) return; if(op(s,'BIND_RENDERBUFFER',[t,id])) s.rbo=r||null; });"
    "    m('renderbufferStorage',function(t,f,w,h){ op(st(this),'RENDERBUFFER_STORAGE',[t,f,w,h]); });"
    "    if(two) m('renderbufferStorageMultisample',function(t,n,f,w,h){ op(st(this),'RENDERBUFFER_STORAGE',[t,f,w,h]); });"
    "    m('framebufferRenderbuffer',function(t,at,rt,r){ var s=st(this), id=idOf(s,r,'r',true); if(id>=0) op(s,'FRAMEBUFFER_RENDERBUFFER',[t,at,rt,id]); });"
    "    m('checkFramebufferStatus',function(t){ var r=q(st(this),'CHECK_FRAMEBUFFER',[t]); return r?r[0]>>>0:0; });"
    "    if(two) m('drawBuffers',function(b){ var a=[0,0,0,0,0,0,0,0], n=Math.min(8,b.length); for(var i=0;i<n;i++) a[i]=b[i]; op(st(this),'DRAW_BUFFERS',[n].concat(a)); });"
    /* state */
    "    m('viewport',function(x,y,w,h){ var s=st(this); if(op(s,'VIEWPORT',[x|0,y|0,w|0,h|0])) s.vp=[x|0,y|0,w|0,h|0]; });"
    "    m('scissor',function(x,y,w,h){ var s=st(this); if(op(s,'SCISSOR',[x|0,y|0,w|0,h|0])) s.sc=[x|0,y|0,w|0,h|0]; });"
    "    m('clearColor',function(r,g2,b,a){ var s=st(this); s.cc=[+r,+g2,+b,+a]; op(s,'CLEAR_COLOR',[fb(r),fb(g2),fb(b),fb(a)]); });"
    "    m('clearDepth',function(d){ op(st(this),'CLEAR_DEPTH',[fb(d)]); });"
    "    m('clearStencil',function(v){ op(st(this),'CLEAR_STENCIL',[v|0]); });"
    "    m('clear',function(mk){ var s=st(this); if(op(s,'CLEAR',[mk])) dirty(s); });"
    "    m('enable',function(c){ var s=st(this); if(op(s,'ENABLE',[c])) s.caps[c]=true; });"
    "    m('disable',function(c){ var s=st(this); if(op(s,'DISABLE',[c])) s.caps[c]=false; });"
    "    m('isEnabled',function(c){ return !!st(this).caps[c]; });"
    "    m('blendFunc',function(a,b){ op(st(this),'BLEND_FUNC',[a,b]); });"
    "    m('blendFuncSeparate',function(a,b,c,d){ op(st(this),'BLEND_FUNC_SEPARATE',[a,b,c,d]); });"
    "    m('blendEquation',function(a){ op(st(this),'BLEND_EQUATION',[a]); });"
    "    m('blendEquationSeparate',function(a,b){ op(st(this),'BLEND_EQUATION_SEPARATE',[a,b]); });"
    "    m('blendColor',function(r,g2,b,a){ op(st(this),'BLEND_COLOR',[fb(r),fb(g2),fb(b),fb(a)]); });"
    "    m('depthFunc',function(f){ op(st(this),'DEPTH_FUNC',[f]); });"
    "    m('depthMask',function(f){ op(st(this),'DEPTH_MASK',[f?1:0]); });"
    "    m('depthRange',function(){});"
    "    m('colorMask',function(r,g2,b,a){ op(st(this),'COLOR_MASK',[r?1:0,g2?1:0,b?1:0,a?1:0]); });"
    "    m('cullFace',function(f){ op(st(this),'CULL_FACE',[f]); });"
    "    m('frontFace',function(f){ op(st(this),'FRONT_FACE',[f]); });"
    "    m('lineWidth',function(w){ op(st(this),'LINE_WIDTH',[fb(w)]); });"
    "    m('polygonOffset',function(a,b){ op(st(this),'POLYGON_OFFSET',[fb(a),fb(b)]); });"
    "    m('stencilFunc',function(f,r,mk){ op(st(this),'STENCIL_FUNC',[f,r|0,mk>>>0]); });"
    "    m('stencilFuncSeparate',function(fc,f,r,mk){ op(st(this),'STENCIL_FUNC',[f,r|0,mk>>>0]); });"
    "    m('stencilOp',function(a,b,c){ op(st(this),'STENCIL_OP',[a,b,c]); });"
    "    m('stencilOpSeparate',function(fc,a,b,c){ op(st(this),'STENCIL_OP',[a,b,c]); });"
    "    m('stencilMask',function(v){ op(st(this),'STENCIL_MASK',[v>>>0]); });"
    "    m('stencilMaskSeparate',function(fc,v){ op(st(this),'STENCIL_MASK',[v>>>0]); });"
    "    m('hint',function(){}); m('sampleCoverage',function(){});"
    /* drawing */
    "    m('drawArrays',function(md,f,c){ var s=st(this); if(op(s,'DRAW_ARRAYS',[md,f|0,c|0])) dirty(s); });"
    "    m('drawElements',function(md,c,t,off){ var s=st(this); if(op(s,'DRAW_ELEMENTS',[md,c|0,t,off|0])) dirty(s); });"
    "    m('drawArraysInstanced',function(md,f,c,n){ var s=st(this); if(op(s,'DRAW_ARRAYS_INSTANCED',[md,f|0,c|0,n|0])) dirty(s); });"
    "    m('drawElementsInstanced',function(md,c,t,off,n){ var s=st(this); if(op(s,'DRAW_ELEMENTS_INSTANCED',[md,c|0,t,off|0,n|0])) dirty(s); });"
    "    if(two) m('drawRangeElements',function(md,a,b,c,t,off){ var s=st(this); if(op(s,'DRAW_ELEMENTS',[md,c|0,t,off|0])) dirty(s); });"
    "    m('flush',function(){ var s=st(this); flush(s); });"
    "    m('finish',function(){ var s=st(this); flush(s); });"
    "    m('getError',function(){ var s=st(this); if(s.lost) return 0x9242; if(s.err){ var e=s.err; s.err=0; return e; } var r=q(s,'GET_ERROR',[]); return r?r[0]>>>0:0; });"
    "    m('readPixels',function(x,y,w,h,f,t,dst){ var s=st(this); if(f!==0x1908||t!==0x1401){ err(s,0x0502); return; } if(!dst||dst.length===undefined){ throw new TypeError('readPixels: argument 7 is not an ArrayBufferView'); }"
    "      if(w<0||h<0){ err(s,0x0501); return; } var r=q(s,'READ_PIXELS',[x|0,y|0,w|0,h|0]); if(!r||!r[1]) return;"
    "      var u=(typeof g.__c2dReadback==='function')?g.__c2dReadback(r[1]):r[1]; var out=viewBytes(dst); out.set(u.subarray(0,Math.min(u.length,out.length))); });"
    "    m('getParameter',function(pn){ var s=st(this);"
    "      switch(pn){ case 0x1F00: case 0x1F01: return 'Mozilla'; case 0x1F02: return two?'WebGL 2.0':'WebGL 1.0';"
    "        case 0x8B8C: return two?'WebGL GLSL ES 3.00':'WebGL GLSL ES 1.0';"
    "        case 0x0BA2: return new Int32Array(s.vp); case 0x0C10: return new Int32Array(s.sc); case 0x0C22: return new Float32Array(s.cc);"
    "        case 0x8B8D: return s.prog; case 0x8894: return s.bind[0x8892]||null; case 0x8895: return s.bind[0x8893]||null;"
    "        case 0x8069: return s.tex[s.unit+':'+0x0DE1]||null; case 0x8514: return s.tex[s.unit+':'+0x8513]||null; case 0x84E0: return s.unit;"
    "        case 0x8CA6: return s.fbo; case 0x8CA7: return s.rbo; case 0x85B5: return s.vao;"
    "        case 0x9240: return s.unpack.flip; case 0x9241: return s.unpack.premul; case 0x0CF5: return s.unpack.align; case 0x0D05: return s.pack;"
    "        case 0x0BE2: case 0x0B44: case 0x0B71: case 0x0BD0: case 0x8037: case 0x0C11: case 0x0B90: return !!s.caps[pn];"
    "        case 0x9243: return 0x9244; case 0x8B9B: return 0x8B9B; }"
    "      if(Object.prototype.hasOwnProperty.call(LIM,pn)){ var v=LIM[pn]; return Array.isArray(v)?(pn===0x0D3A?new Int32Array(v):new Float32Array(v)):v; }"
    "      err(s,0x0500); return null; });"
    "    m('getFramebufferAttachmentParameter',function(){ return null; });"
    "    m('getRenderbufferParameter',function(){ return null; });"
    "    m('getUniform',function(){ return null; });"
    "    m('makeXRCompatible',function(){ return Promise.reject(new g.DOMException('Not supported','InvalidStateError')); });"
    "  }"
    "  proto(GL1,K1,false); proto(GL2,K2,true);"
    "  var cid=0;"
    "  g.__glCtx=function(el,type,at){ var two=(type==='webgl2'); at=(at&&typeof at==='object')?at:{};"
    "    var attrs={alpha:at.alpha!==false,depth:at.depth!==false,stencil:!!at.stencil,antialias:false,premultipliedAlpha:at.premultipliedAlpha!==false,"
    "      preserveDrawingBuffer:!!at.preserveDrawingBuffer,powerPreference:'default',failIfMajorPerformanceCaveat:false,desynchronized:false,xrCompatible:false};"
    "    var fl=(two?1:0)|(attrs.alpha?2:0)|(attrs.depth?4:0)|(attrs.stencil?8:0), id=N.create(fl); if(id<0) return null;"
    "    var gl=Object.create((two?GL2:GL1).prototype);"
    "    ST.set(gl,{id:id,el:el,two:two,attrs:attrs,lost:false,err:0,dirty:false,next:{b:0,s:0,p:0,t:0,f:0,r:0,v:0},free:{b:[],s:[],p:[],t:[],f:[],r:[],v:[]},"
    "      lnext:0,lfree:[],prog:null,bind:{},tex:{},unit:0x84C0,fbo:null,rbo:null,vao:null,caps:{0x0BD0:true},vp:[0,0,el.width,el.height],sc:[0,0,el.width,el.height],cc:[0,0,0,0],"
    "      unpack:{align:4,flip:false,premul:false},pack:4,ext:{}});"
    "    return gl; };"
    " })";

jd_status jgl_install(js_context *ctx, jgl_exec_fn exec, void *user) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *c = (JSContext *)js_context_raw(ctx);
    if (c == NULL) return JD_ERR_INTERNAL;
    JSRuntime *rt = JS_GetRuntime(c);
    jn_class_id(rt, &g_jgl_class);
    if (!JS_IsRegisteredClass(rt, g_jgl_class) && JS_NewClass(rt, g_jgl_class, &JGL_CLASS) != 0) return JD_ERR_INTERNAL;
    jgl_state *st = (jgl_state *)calloc(1, sizeof *st);
    if (st == NULL) return JD_ERR_OOM;
    st->exec = exec;
    st->user = user;
    JSValue n = JS_NewObjectClass(c, (int)g_jgl_class);
    if (JS_IsException(n)) { free(st); return JD_ERR_INTERNAL; }
    JS_SetOpaque(n, st);
    JS_SetPropertyFunctionList(c, n, NATIVES, (int)(sizeof NATIVES / sizeof NATIVES[0]));
    JSValue global = JS_GetGlobalObject(c);
    JS_DefinePropertyValueStr(c, global, "__glN", n, JS_PROP_CONFIGURABLE);
    JS_FreeValue(c, global);

    /* O: {NAME: code} for every op */
    size_t len = 0;
    size_t need = sizeof JGL_SHIM + 2u * sizeof JGL_CONSTS1 + sizeof JGL_CONSTS2 + 64u * GLW_OP_COUNT + 64u;
    char *src = (char *)malloc(need);
    if (src == NULL) return JD_ERR_OOM;
    memcpy(src, JGL_SHIM, sizeof JGL_SHIM - 1);
    len = sizeof JGL_SHIM - 1;
    src[len++] = '(';
    src[len++] = '{';
    for (int i = 0; i < GLW_OP_COUNT; ++i) {
        if (OPN[i] == NULL) continue;
        size_t space = need - len;
        int r = snprintf(src + len, space, "%s%s:%d", len > sizeof JGL_SHIM + 1 ? "," : "", OPN[i], i);
        if (r < 0 || (size_t)r >= space) { free(src); return JD_ERR_INTERNAL; }
        len += (size_t)r;
    }
    src[len++] = '}';
    src[len++] = ',';
    memcpy(src + len, JGL_CONSTS1, sizeof JGL_CONSTS1 - 1);
    len += sizeof JGL_CONSTS1 - 1;
    src[len++] = ',';
    /* WebGL 2 carries every WebGL 1 constant too: Object.assign at evaluation */
    static const char MERGE_A[] = "Object.assign({},";
    memcpy(src + len, MERGE_A, sizeof MERGE_A - 1);
    len += sizeof MERGE_A - 1;
    memcpy(src + len, JGL_CONSTS1, sizeof JGL_CONSTS1 - 1);
    len += sizeof JGL_CONSTS1 - 1;
    src[len++] = ',';
    memcpy(src + len, JGL_CONSTS2, sizeof JGL_CONSTS2 - 1);
    len += sizeof JGL_CONSTS2 - 1;
    memcpy(src + len, "))", 3);
    len += 2;
    JSValue r = jn_host_eval(c, src, len, "<webgl-shim>");
    free(src);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(c, JS_GetException(c));
    JS_FreeValue(c, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
