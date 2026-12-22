/*
 * js_clipboard -- see include/js_clipboard.h and spec/js_clipboard.md.
 */
#include "js_clipboard.h"

#include "js_native_internal.h"

/* The gesture check here is the page's answer; the one that protects the user is the parent's. */
static const char JCB_SHIM[] =
    "(function(){ var g=__G, d=g.document, n=g.navigator, C=n&&n.clipboard, MS=5000, MAX=1048576, at=-Infinity, mark=g.__evSet;\n"
    "  if(!C||!Array.isArray(g.__wsOps)) return; var CP=Object.getPrototypeOf(C), perf=g.performance;\n"
    "  function now(){ return perf.now(); }\n"
    "  ['mousedown','mouseup','click','keydown'].forEach(function(t){ g.addEventListener(t,function(e){ if(e&&e.isTrusted) at=now(); },true); });\n"
    "  function active(){ return now()-at<=MS; }\n"
    "  function no(){ return new g.DOMException('Clipboard write was blocked due to lack of user activation.','NotAllowedError'); }\n"
    "  function put(t){ if(!t||t.length>MAX) return false; g.__wsOps.push([16,0,t]); return true; }\n"
    "  function fn(o,k,f){ Object.defineProperty(o,k,{value:f,writable:true,enumerable:true,configurable:true}); }\n"
    "  function own(o){ if(o!==C) throw new TypeError(\"'writeText' called on an object that does not implement interface Clipboard.\"); }\n"
    "  var B=new WeakMap();\n"
    "  if(typeof g.ClipboardItem!=='function'){ var CI=function ClipboardItem(o){ if(!new.target) throw new TypeError(\"Constructor ClipboardItem requires 'new'\");\n"
    "      var k=o&&typeof o==='object'?Object.keys(o):[]; if(!k.length) throw new TypeError('ClipboardItem: at least one entry is required'); B.set(this,o); };\n"
    "    Object.defineProperty(CI.prototype,'types',{get:function(){ return Object.freeze(Object.keys(B.get(this))); },enumerable:true,configurable:true});\n"
    "    fn(CI.prototype,'getType',function(t){ var o=B.get(this); if(!(t in o)) return Promise.reject(new g.DOMException('The type was not found','NotFoundError'));\n"
    "      return Promise.resolve(o[t]).then(function(v){ return typeof v==='string'?new g.Blob([v],{type:t}):v; }); });\n"
    "    fn(CI,'supports',function(t){ return t==='text/plain'; });\n"
    "    Object.defineProperty(g,'ClipboardItem',{value:CI,writable:true,configurable:true}); }\n"
    "  fn(CP,'writeText',({ writeText(data){ if(!arguments.length) return Promise.reject(new TypeError('Clipboard.writeText: At least 1 argument required, but only 0 passed'));\n"
    "    try{ own(this); data=String(data); }catch(e){ return Promise.reject(e); }\n"
    "    if(!active()||(data!==''&&!put(data))) return Promise.reject(no()); return Promise.resolve(); } }).writeText);\n"
    "  fn(CP,'write',({ write(items){ try{ own(this); }catch(e){ return Promise.reject(e); } if(!active()) return Promise.reject(no());\n"
    "    var it=items&&items[0], o=it&&B.get(it); if(!o||!('text/plain' in o)) return Promise.reject(no());\n"
    "    return it.getType('text/plain').then(function(b){ return b.text(); }).then(function(t){ if(t!==''&&!put(t)) throw no(); }); } }).write);\n"
    /* The selection a copy takes: the focused text control's own, or the document's. */
    "  function field(){ var e=d.activeElement; while(e&&e.shadowRoot&&e.shadowRoot.activeElement) e=e.shadowRoot.activeElement;\n"
    "    if(!e||typeof e.value!=='string'||!/^(input|textarea)$/i.test(String(e.tagName))) return null;\n"
    "    var a=e.selectionStart, b=e.selectionEnd; return typeof a==='number'&&b>a&&String(e.type)!=='password'?{e:e,a:a,b:b}:null; }\n"
    "  function take(cut){ if(!active()) return false; var f=field(), s=g.getSelection?g.getSelection():null, to=f?f.e:(s&&s.anchorNode)||d.body, t='';\n"
    "    if(to&&to.nodeType===3) to=to.parentNode; if(!to) return false; var dt=new g.DataTransfer();\n"
    "    var ev=mark(new g.ClipboardEvent(cut?'cut':'copy',{clipboardData:dt,bubbles:true,cancelable:true,composed:true}),{trusted:true});\n"
    "    if(!to.dispatchEvent(ev)) return put(String(dt.getData('text/plain')||''));\n"
    "    t=f?f.e.value.slice(f.a,f.b):s?String(s):''; if(!put(t)) return false;\n"
    "    if(cut&&f&&!f.e.readOnly&&!f.e.disabled){ f.e.setRangeText('',f.a,f.b,'end'); f.e.dispatchEvent(new g.InputEvent('input',{bubbles:true,inputType:'deleteByCut'})); }\n"
    "    return true; }\n"
    "  function cmd(c){ c=String(c).toLowerCase(); return c==='copy'||c==='cut'?c:''; }\n"
    "  var EX={ execCommand(command){ var c=cmd(command); return c?take(c==='cut'):false; }, queryCommandSupported(command){ return cmd(command)!==''; },\n"
    "    queryCommandEnabled(command){ return cmd(command)!==''&&active(); } };\n"
    "  Object.keys(EX).forEach(function(k){ fn(d,k,EX[k]); });\n"
    "})()\n";

int jcb_install(js_context *jc) {
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JCB_SHIM, sizeof JCB_SHIM - 1, "<clipboard-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
