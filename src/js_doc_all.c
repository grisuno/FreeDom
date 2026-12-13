/*
 * js_doc_all -- document.all (spec/js_doc_all.md).
 *
 * Pages tell "no value" from "it is document.all" with `v || v === document.all`; with the property
 * missing, every undefined value matched. The object is a Proxy over an arrow function, so it can be
 * called like the platform's, and carries the engine's [[IsHTMLDDA]] slot.
 */
#include "js_doc_all.h"
#include "js_native_internal.h"
#include "quickjs.h"

static const char JDA_SHIM[] =
    "(function(flag){\n"
    "  var g=globalThis, d=g.document, HA=g.HTMLAllCollection, HP=HA&&HA.prototype; if(!d||!HP) return;\n"
    /* HTML 2.4.2.1: the elements whose `name` also answers. */
    "  var NAMED=/^(A|BUTTON|EMBED|FORM|FRAME|FRAMESET|IFRAME|IMG|INPUT|MAP|META|OBJECT|SELECT|TEXTAREA)$/;\n"
    "  function all(){ return d.getElementsByTagName('*'); }\n"
    "  function index(k){ return typeof k==='string'&&/^(0|[1-9][0-9]{0,9})$/.test(k)&&Number(k)<4294967295; }\n"
    "  function named(n){ n=String(n); if(n==='') return null; var q=g.CSS.escape(n), m=[];\n"
    "    var l=d.querySelectorAll('[id=\"'+q+'\"],[name=\"'+q+'\"]');\n"
    "    for(var i=0;i<l.length;i++) if(l[i].id===n||NAMED.test(l[i].tagName)) m.push(l[i]);\n"
    "    if(m.length<2) return m[0]||null;\n"
    "    var o=Object.create(g.HTMLCollection.prototype); m.forEach(function(e,k){ o[k]=e; });\n"
    "    Object.defineProperty(o,'length',{value:m.length}); return o; }\n"
    "  function pick(k){ return index(k)?all()[k]||null:named(k); }\n"
    "  function def(k,v){ Object.defineProperty(HP,k,{value:v,writable:true,enumerable:typeof k==='string',configurable:true}); }\n"
    "  def('item',function(k){ return k===undefined?null:pick(String(k)); });\n"
    "  def('namedItem',function(n){ return named(n); });\n"
    "  def(Symbol.iterator,Array.prototype[Symbol.iterator]);\n"
    "  Object.defineProperty(HP,'length',{get:function(){ return all().length; },enumerable:true,configurable:true});\n"
    "  var t=(()=>{}); delete t.length; delete t.name;\n"
    "  function own(k){ if(typeof k!=='string'||k in HP) return null; return pick(k); }\n"
    "  var px=new Proxy(t,{\n"
    "    get:function(_,k){ var v=own(k); return v!==null?v:index(k)?undefined:HP[k]; },\n"
    "    has:function(_,k){ return k in HP||own(k)!==null; },\n"
    "    set:function(){ return true; }, defineProperty:function(){ return false; }, deleteProperty:function(){ return true; },\n"
    "    preventExtensions:function(){ return false; }, setPrototypeOf:function(_,p){ return p===HP; },\n"
    "    getPrototypeOf:function(){ return HP; },\n"
    "    getOwnPropertyDescriptor:function(_,k){ var v=own(k); return v===null?undefined:{value:v,writable:false,enumerable:index(k),configurable:true}; },\n"
    "    ownKeys:function(){ var r=[], n=all().length; for(var i=0;i<n;i++) r.push(String(i)); return r; },\n"
    "    apply:function(_,self,a){ return a.length===0||a[0]===undefined?null:pick(String(a[0])); }\n"
    "  });\n"
    "  flag(px);\n"
    "  Object.defineProperty(d,'all',{get:function(){ return px; },enumerable:true,configurable:true});\n"
    "})";

static JSValue jda_flag(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc > 0) JS_SetIsHTMLDDA(ctx, argv[0]);
    return JS_UNDEFINED;
}

int jda_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue f = jn_host_eval(ctx, JDA_SHIM, sizeof JDA_SHIM - 1, "<all-shim>");
    JSValue flag = JS_NewCFunction(ctx, jda_flag, "", 1);
    JSValue r = JS_IsException(f) ? JS_EXCEPTION
                                  : JS_Call(ctx, f, JS_UNDEFINED, 1, (JSValueConst *)&flag);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    JS_FreeValue(ctx, flag);
    JS_FreeValue(ctx, f);
    return ok ? 0 : -1;
}
