/*
 * js_event_target -- EventTarget, AbortSignal, AbortController (spec/js_event_target.md).
 *
 * Listeners live in a WeakMap keyed by the object: they are out of the page's reach and die with it.
 * Nodes, document and window keep the DOM shim's own registry (js_dom), which dispatches along the
 * tree; it hands every other receiver to __evSolo and every {signal} to __evOnAbort.
 */
#include "js_event_target.h"
#include "js_native_internal.h"
#include "quickjs.h"

static const char JET_SHIM[] =
    "(function(g){\n"
    "  var L=new WeakMap(), SIG=new WeakMap(), KEY={};\n"
    "  function host(k,v){ Object.defineProperty(g,k,{value:v,writable:true,configurable:true,enumerable:false}); }\n"
    "  function cap(o){ return typeof o==='boolean'?o:!!(o&&typeof o==='object'&&o.capture); }\n"
    "  function usable(f){ return typeof f==='function'||(f!==null&&typeof f==='object'); }\n"
    /* {signal}: false = already aborted, do not register; else remove() runs on abort. */
    "  function onAbort(o,remove){ var s=(o&&typeof o==='object')?o.signal:undefined; if(s===undefined) return true;\n"
    "    var p=SIG.get(s); if(!p) throw new TypeError(\"EventTarget.addEventListener: 'signal' member of AddEventListenerOptions does not implement interface AbortSignal.\");\n"
    "    if(p.aborted) return false; p.steps.push(remove); return true; }\n"
    "  function add(t,type,f,o){ if(!usable(f)) return; type=String(type); var c=cap(o), m=L.get(t); if(!m) L.set(t,m=Object.create(null));\n"
    "    var a=m[type]||(m[type]=[]); for(var i=0;i<a.length;i++) if(a[i].f===f&&a[i].c===c) return;\n"
    "    if(!onAbort(o,function(){ remove(t,type,f,c); })) return;\n"
    "    a.push({f:f,c:c,once:!!(o&&typeof o==='object'&&o.once),gone:false}); }\n"
    "  function remove(t,type,f,o){ var m=L.get(t), a=m&&m[String(type)], c=cap(o); if(!a) return;\n"
    "    for(var i=0;i<a.length;i++) if(a[i].f===f&&a[i].c===c){ a[i].gone=true; a.splice(i,1); return; } }\n"
    "  function report(e){ if(g.__reportError) g.__reportError(e); else try{ g.console.error(e); }catch(x){} }\n"
    "  function dispatch(t,ev){ var s=g.__evState(ev);\n"
    "    if(!s) throw new TypeError('EventTarget.dispatchEvent: Argument 1 does not implement interface Event.');\n"
    "    if(s.on||!s.ready) throw new g.DOMException('An attempt was made to use an object that is not, or is no longer, usable','InvalidStateError');\n"
    "    s.on=true; s.target=s.currentTarget=t; s.path=[t]; s.eventPhase=2; var was=g.__evCur(ev), m=L.get(t), a=m&&m[s.type];\n"
    "    if(a){ a=a.slice(); [true,false].forEach(function(c){ for(var i=0;i<a.length&&!s.si;i++){ var l=a[i]; if(l.gone||l.c!==c) continue;\n"
    "      if(l.once) remove(t,s.type,l.f,l.c);\n"
    "      try{ if(typeof l.f==='function') l.f.call(t,ev); else l.f.handleEvent(ev); }catch(e){ report(e); } } }); }\n"
    "    g.__evCur(was); s.eventPhase=0; s.currentTarget=null; s.on=s.sp=s.si=false; s.path=[]; return !s.defaultPrevented; }\n"
    "  host('__evSolo',{add:add,remove:remove,dispatch:dispatch}); host('__evOnAbort',onAbort);\n"
    /* Its three methods are the DOM shims': one function for every kind of receiver. */
    "  class EventTarget{}\n"
    "  host('EventTarget',EventTarget);\n"
    "  function sig(o){ var p=SIG.get(o); if(!p) throw new TypeError(\"AbortSignal member called on an object that does not implement interface AbortSignal.\"); return p; }\n"
    "  class AbortSignal extends EventTarget{ constructor(k){ if(k!==KEY) throw new TypeError('Illegal constructor.'); super();\n"
    "      SIG.set(this,{aborted:false,reason:undefined,steps:[],on:null}); }\n"
    "    get aborted(){ return sig(this).aborted; } get reason(){ return sig(this).reason; }\n"
    "    get onabort(){ return sig(this).on; }\n"
    "    set onabort(f){ var p=sig(this), had=p.slot; p.on=typeof f==='function'?f:null; if(had) return; p.slot=true;\n"
    "      add(this,'abort',function(e){ if(p.on) p.on.call(this,e); }); }\n"
    "    throwIfAborted(){ var p=sig(this); if(p.aborted) throw p.reason; }\n"
    "    static abort(r){ var s=new AbortSignal(KEY); abort(s,r); return s; } }\n"
    "  function abort(s,r){ var p=sig(s); if(p.aborted) return; p.aborted=true;\n"
    "    p.reason=r===undefined?new g.DOMException('The operation was aborted. ','AbortError'):r;\n"
    "    var a=p.steps; p.steps=[]; a.forEach(function(f){ f(); });\n"
    "    dispatch(s,g.__evSet(new g.Event('abort'),{trusted:true})); }\n"
    "  var CTL=new WeakMap();\n"
    "  class AbortController{ constructor(){ CTL.set(this,new AbortSignal(KEY)); }\n"
    "    get signal(){ return CTL.get(this); } abort(r){ abort(CTL.get(this),r); } }\n"
    "  host('AbortSignal',AbortSignal); host('AbortController',AbortController);\n"
    "  [EventTarget,AbortSignal,AbortController].forEach(function(C){ var P=C.prototype; Object.getOwnPropertyNames(P).forEach(function(k){\n"
    "      if(k!=='constructor') Object.defineProperty(P,k,{enumerable:true}); });\n"
    "    Object.defineProperty(P,Symbol.toStringTag,{value:C.name,configurable:true}); });\n"
    "})(globalThis);";

int jet_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JET_SHIM, sizeof JET_SHIM - 1, "<event-target-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
