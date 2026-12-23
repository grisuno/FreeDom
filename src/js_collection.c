/*
 * js_collection -- HTMLCollection (DOM 4.2.10.2, spec/js_collection.md).
 *
 * A Proxy over an object holding the elements as its own indices, read again when the tree's mutation
 * count moved, so a collection a page keeps is live and an unchanged one costs a comparison.
 */
#include "js_collection.h"
#include "js_native_internal.h"
#include "quickjs.h"

static const char JCL_SHIM[] =
    "(function(){\n"
    "  var g=globalThis, H=g.HTMLCollection, P=H&&H.prototype; if(!P||typeof P!=='object') return;\n"
    "  var LEN=new WeakMap(), count=g.__dom.mutations;\n"
    "  function def(k,v){ Object.defineProperty(P,k,{value:v,writable:true,enumerable:typeof k==='string',configurable:true}); }\n"
    "  function size(o){ var f=LEN.get(o); if(f===undefined)\n"
    "    throw new TypeError(\"'length' getter called on an object that does not implement interface HTMLCollection.\"); return f(); }\n"
    "  function named(o,n,k){ n=String(n); if(n==='') return null;\n"
    "    for(var i=0;i<k;i++) if(o[i].id===n||o[i].getAttribute('name')===n) return o[i]; return null; }\n"
    "  def('item',function item(i){ return this[i>>>0]||null; });\n"
    "  def('namedItem',function namedItem(n){ return named(this,n,this.length); });\n"
    "  def(Symbol.iterator,Array.prototype[Symbol.iterator]);\n"
    "  Object.defineProperty(P,'length',{get:Object.getOwnPropertyDescriptor({ get length(){ return size(this); } },'length').get,\n"
    "    enumerable:true,configurable:true});\n"
    "  function index(k){ return typeof k==='string'&&/^(0|[1-9][0-9]{0,9})$/.test(k)&&Number(k)<4294967295; }\n"
    "  g.__liveColl=function(read){ var t=Object.create(P), n=0, at=-1, px;\n"
    "    function sync(){ var m=count(); if(m===at) return; at=m; var a=read(), i=0;\n"
    "      for(;i<a.length;i++) if(t[i]!==a[i]) Object.defineProperty(t,i,{value:a[i],writable:false,enumerable:true,configurable:true});\n"
    "      for(;i<n;i++) delete t[i]; n=a.length; }\n"
    "    px=new Proxy(t,{\n"
    "      get:function(o,k,r){ sync(); if(k==='length'&&r===px) return n; if(typeof k!=='string'||k in o) return Reflect.get(o,k,r);\n"
    "        var v=index(k)?null:named(o,k,n); return v===null?undefined:v; },\n"
    "      has:function(o,k){ sync(); return k in o||(typeof k==='string'&&!index(k)&&named(o,k,n)!==null); },\n"
    "      set:function(o,k,v,r){ return index(k)?true:Reflect.set(o,k,v,r); },\n"
    "      deleteProperty:function(o,k){ sync(); return index(k)?!(k in o):delete o[k]; },\n"
    "      ownKeys:function(o){ sync(); return Reflect.ownKeys(o); },\n"
    "      getOwnPropertyDescriptor:function(o,k){ sync(); return Object.getOwnPropertyDescriptor(o,k); }\n"
    "    });\n"
    "    LEN.set(px,function(){ sync(); return n; }); return px; };\n"
    /* Node.childNodes: a live NodeList. len() and first() answer a stale one without reading it all, so
     * `while (n.childNodes.length) n.removeChild(n.childNodes[0])` stays linear. */
    "  g.__liveNodes=function(read,len,first){ var NP=g.NodeList.prototype, t=Object.create(NP), n=0, at=-1, px;\n"
    "    function sync(){ var m=count(); if(m===at) return; at=m; var a=read(), i=0;\n"
    "      for(;i<a.length;i++) if(t[i]!==a[i]) Object.defineProperty(t,i,{value:a[i],writable:false,enumerable:true,configurable:true});\n"
    "      for(;i<n;i++) delete t[i]; n=a.length; }\n"
    "    function size(){ return count()===at?n:len(); }\n"
    "    px=new Proxy(t,{\n"
    "      get:function(o,k,r){ if(k==='length'&&r===px) return size(); if(k==='0'&&count()!==at) return first(); if(typeof k==='string'&&index(k)) sync(); return Reflect.get(o,k,r); },\n"
    "      has:function(o,k){ sync(); return k in o; },\n"
    "      set:function(o,k,v,r){ return index(k)?true:Reflect.set(o,k,v,r); },\n"
    "      deleteProperty:function(o,k){ sync(); return index(k)?!(k in o):delete o[k]; },\n"
    "      ownKeys:function(o){ sync(); return Reflect.ownKeys(o); },\n"
    "      getOwnPropertyDescriptor:function(o,k){ sync(); return Object.getOwnPropertyDescriptor(o,k); }\n"
    "    });\n"
    "    g.__nodeListIs(px,size); return px; };\n"
    "})()";

int jcl_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JCL_SHIM, sizeof JCL_SHIM - 1, "<collection-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
