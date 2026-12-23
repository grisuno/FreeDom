/*
 * js_cookie -- see include/js_cookie.h and spec/cookie.md.
 */
#include "js_cookie.h"

#include <stdlib.h>
#include <string.h>

#include "cookie.h"
#include "js_native_internal.h"

typedef struct jck_state { jck_fn fn; void *user; } jck_state;

static JSClassID g_jck_class;
static void jck_finalize(JSRuntime *rt, JSValueConst v) { (void)rt; free(JS_GetOpaque(v, g_jck_class)); }
static const JSClassDef JCK_CLASS = { "CookieHost", .finalizer = jck_finalize };

/* host.io([set]): the page's cookie string, after the assignment when there is one. */
static JSValue jck_io(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    jck_state *st = (jck_state *)JS_GetOpaque(self, g_jck_class);
    if (st == NULL) return JS_NewString(ctx, "");
    const char *set = NULL;
    size_t n = 0;
    if (argc > 0 && !JS_IsUndefined(argv[0]) && (set = JS_ToCStringLen(ctx, &n, argv[0])) == NULL) return JS_EXCEPTION;
    int bad = set != NULL && (n > CK_MAX_LINE || strlen(set) != n);     /* too long, or a NUL: ignored */
    const char *s = st->fn(st->user, bad ? NULL : set);
    if (set != NULL) JS_FreeCString(ctx, set);
    return JS_NewString(ctx, s != NULL ? s : "");
}

static const char JCK_SHIM[] =
    "(function(H){ var g=__G, d=g.document, io=H.io.bind(H);\n"
    "  Object.defineProperty(d,'cookie',{get:function(){ return io(); },set:function(v){ io(String(v)); },enumerable:true,configurable:true});\n"
    /* cookieStore (Cookie Store API): the same jar, name and value only, as Firefox answers. */
    "  var CS=function CookieStore(){ throw new TypeError('Illegal constructor.'); }, P=CS.prototype;\n"
    "  if(typeof g.EventTarget==='function') Object.setPrototypeOf(P,g.EventTarget.prototype);\n"
    "  function list(q){ var n=q===undefined?undefined:typeof q==='object'&&q!==null?q.name:String(q), s=io();\n"
    "    var l=s===''?[]:s.split('; ').map(function(p){ var i=p.indexOf('='); return {name:p.slice(0,i),value:p.slice(i+1)}; });\n"
    "    return n===undefined?l:l.filter(function(c){ return c.name===String(n); }); }\n"
    "  function put(o){ var n=String(o.name), v=String(o.value===undefined?'':o.value), p=o.path===undefined?'/':String(o.path);\n"
    "    if(n===''||/[=;\\x00-\\x1f\\x7f]/.test(n)||/[;\\x00-\\x1f\\x7f]/.test(v)||/[;\\x00-\\x1f]/.test(p)) throw new TypeError('Cookie name or value contains an invalid character');\n"
    "    var s=n+'='+v+'; path='+p+'; secure; samesite='+String(o.sameSite||'strict');\n"
    "    if(o.domain!==undefined&&o.domain!==null) s+='; domain='+String(o.domain);\n"
    "    if(o.expires!==undefined&&o.expires!==null) s+='; expires='+new Date(Number(o.expires)).toUTCString(); io(s); }\n"
    "  var M={ get(name){ try{ if(!arguments.length) throw new TypeError('CookieStore.get: a name is required'); return Promise.resolve(list(name)[0]||null); }catch(e){ return Promise.reject(e); } },\n"
    "    getAll(){ try{ return Promise.resolve(list(arguments[0])); }catch(e){ return Promise.reject(e); } },\n"
    "    set(options){ try{ put(typeof options==='object'&&options!==null?options:{name:options,value:arguments[1]}); return Promise.resolve(); }catch(e){ return Promise.reject(e); } },\n"
    "    delete(name){ try{ var o=typeof name==='object'&&name!==null?name:{name:name}; put({name:o.name,value:'',path:o.path,domain:o.domain,expires:0}); return Promise.resolve(); }catch(e){ return Promise.reject(e); } } };\n"
    "  Object.keys(M).forEach(function(k){ Object.defineProperty(P,k,{value:M[k],writable:true,enumerable:true,configurable:true}); });\n"
    "  P.onchange=null; Object.defineProperty(P,Symbol.toStringTag,{value:'CookieStore',configurable:true});\n"
    "  Object.defineProperty(g,'CookieStore',{value:CS,writable:true,configurable:true});\n"
    "  Object.defineProperty(g,'cookieStore',{value:Object.create(P),enumerable:true,configurable:true});\n"
    "})\n";

jd_status jck_install(js_context *jc, jck_fn fn, void *user) {
    if (jc == NULL || fn == NULL) return JD_ERR_NULL_ARG;
    JSContext *ctx = (JSContext *)js_context_raw(jc);
    if (ctx == NULL) return JD_ERR_INTERNAL;
    JSRuntime *rt = JS_GetRuntime(ctx);
    jn_class_id(rt, &g_jck_class);
    if (!JS_IsRegisteredClass(rt, g_jck_class) && JS_NewClass(rt, g_jck_class, &JCK_CLASS) != 0) return JD_ERR_INTERNAL;
    jck_state *st = (jck_state *)calloc(1, sizeof *st);
    if (st == NULL) return JD_ERR_OOM;
    *st = (jck_state){ fn, user };
    JSValue h = JS_NewObjectClass(ctx, (int)g_jck_class);
    if (JS_IsException(h)) { free(st); return JD_ERR_INTERNAL; }
    JS_SetOpaque(h, st);
    JS_SetPropertyStr(ctx, h, "io", JS_NewCFunction(ctx, jck_io, "io", 1));
    JSValue f = jn_host_eval(ctx, JCK_SHIM, sizeof JCK_SHIM - 1, "<cookie-shim>");
    JSValue r = JS_IsException(f) ? JS_EXCEPTION : JS_Call(ctx, f, JS_UNDEFINED, 1, (JSValueConst *)&h);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    JS_FreeValue(ctx, f);
    JS_FreeValue(ctx, h);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
