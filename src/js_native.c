/*
 * js_native (jn_) -- implementation. Contract: spec/js_native.md.
 */
#include "js_idl.h"
#include "js_native.h"

#include <stdio.h>
#include <string.h>

#include "css.h"
#include "js_native_internal.h"

/* Longest `property: value` CSS.supports() answers for; anything longer is unsupported. */
#define JN_SUPPORTS_MAX 512

JSClassID jn_class_id(JSRuntime *rt, JSClassID *id) {
    static JSClassID hi;   /* the highest id handed out in this process */
    if (*id != 0) return *id;
    JSClassID t;
    do { t = 0; JS_NewClassID(rt, &t); } while (t <= hi);
    hi = t;
    *id = t;
    return t;
}

JSValue jn_host_eval(JSContext *c, const char *src, size_t len, const char *name) {
    JSRuntime *rt = JS_GetRuntime(c);
    bool prev = JS_SetHideSource(rt, true);
    JSValue r = JS_Eval(c, src, len, name, JS_EVAL_TYPE_GLOBAL);
    (void)JS_SetHideSource(rt, prev);
    return r;
}

/* __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole. The answer is the
 * parser's own verdict (its drop log), not a second list of property names to keep in sync. */
static JSValue jn_css_ok(JSContext *c, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 1) return JS_FALSE;
    size_t dl = 0;
    const char *decl = JS_ToCStringLen(c, &dl, argv[0]);
    if (decl == NULL) return JS_EXCEPTION;
    int ok = 0;
    /* A brace or semicolon would let the text close the rule and smuggle a second one. */
    if (dl > 0 && dl <= JN_SUPPORTS_MAX && memchr(decl, '{', dl) == NULL
     && memchr(decl, '}', dl) == NULL && memchr(decl, ';', dl) == NULL) {
        char rule[JN_SUPPORTS_MAX + 8];
        int n = snprintf(rule, sizeof rule, "a{%s}", decl);
        if (n > 0 && (size_t)n < sizeof rule) {
            css_sheet *sheet = NULL;
            css_drop_log log = { NULL, 0, 0, 0 };
            if (css_parse_logged(rule, (size_t)n, NULL, NULL, &sheet, &log) == CSS_OK)
                ok = (log.total == 0);
            css_free(sheet);
        }
    }
    JS_FreeCString(c, decl);
    return JS_NewBool(c, ok);
}

/* The seal factory. Called once per context with the global object and the CSS verdict
 * function; returns run(), which does the work and may be called again later. Every step is
 * idempotent (it only fills what is missing). */
#include "js_idl_len.inc"
#include "js_idl_parent.inc"

static const char JN_SEAL[] =
"(function(g,cssOk,idlLen,idlPar){'use strict';"
" var FT=Function.prototype.toString, OP=Object.prototype, TAG=Symbol.toStringTag;"
" var def=Object.defineProperty, gopd=Object.getOwnPropertyDescriptor, names=Object.getOwnPropertyNames;"
" var DM=new WeakMap(), PM=Object.create(null);"
" var NATIVE=/\\{\\n    \\[native code\\]\\n\\}$/;"
" function host(f){ try{ return NATIVE.test(FT.call(f)); }catch(e){ return false; } }"
" function setName(f,n){ try{ def(f,'name',{value:n,configurable:true}); }catch(e){} }"
/* Names: a host function published anonymously takes the key it is published under. */
/* A host function published under a key other than its own name (a generic wrapper `f`, a
 * stub constructor `F`) takes the key too -- once, and never an ECMAScript intrinsic, whose
 * aliases are deliberate (Set.prototype.keys is `values`), nor a real alias of a global. */
" var seen=new WeakSet(), named=new WeakSet(), tagged=new WeakSet(), budget=0;"
" var INTR=new WeakSet(); ['Object','Function','Array','Number','Boolean','String','Symbol','Date','RegExp',"
"  'Error','Promise','Map','Set','WeakMap','WeakSet','WeakRef','ArrayBuffer','SharedArrayBuffer','DataView',"
"  'BigInt','Proxy','Reflect','Math','JSON','Atomics','Iterator','FinalizationRegistry','Intl'].forEach(function(n){"
"   var v=g[n]; if(v&&(typeof v==='object'||typeof v==='function')){ INTR.add(v);"
"    if(v.prototype&&typeof v.prototype==='object') INTR.add(v.prototype); } });"
" function alias(f){ try{ var d=gopd(g,f.name); return !!d&&d.value===f; }catch(e){ return false; } }"
" function nameProps(o){"
"  var ks; try{ ks=names(o); }catch(e){ return; } var strict=INTR.has(o);"
"  for(var i=0;i<ks.length;i++){ var k=ks[i], d;"
"   try{ d=gopd(o,k); }catch(e){ continue; } if(!d) continue;"
"   if(typeof d.value==='function'){ var f=d.value;"
"    if(f.name!==k&&!named.has(f)&&(f.name===''||(!strict&&/^[A-Za-z_$][\\w$]*$/.test(k)&&!alias(f)))&&host(f)){"
"     setName(f,k); named.add(f); } }"
"   else { if(typeof d.get==='function'&&(d.get.name===''||d.get.name==='get')&&host(d.get)) setName(d.get,'get '+k);"
"          if(typeof d.set==='function'&&(d.set.name===''||d.set.name==='set')&&host(d.set)) setName(d.set,'set '+k); } } }"
/* The sets persist across runs: a second run (after the per-page installs) only pays for
 * re-reading the global's own keys and for whatever appeared since the first. */
" function visit(o){"
"  if(o===null||(typeof o!=='object'&&typeof o!=='function')||seen.has(o)||--budget<0) return;"
"  seen.add(o); nameProps(o);"
"  if(typeof o==='function'){ var p; try{ p=o.prototype; }catch(e){}"
"   if(p&&typeof p==='object'&&!seen.has(p)){ seen.add(p); nameProps(p); } }"
"  var pr=Object.getPrototypeOf(o); if(pr&&pr!==OP&&pr!==Function.prototype&&!seen.has(pr)){ seen.add(pr); nameProps(pr); } }"
" function root(o){ if(!o) return; nameProps(o);"
"  var ks; try{ ks=names(o); }catch(e){ return; }"
"  for(var i=0;i<ks.length;i++){ var d; try{ d=gopd(o,ks[i]); }catch(e){ continue; }"
"   if(d&&'value' in d) visit(d.value); }"
"  var pr=Object.getPrototypeOf(o); if(pr&&pr!==OP) visit(pr); }"
/* WebIDL homes. The shims build every element member on HTMLElement.prototype (one wrapper class);
 * a browser has them on EventTarget, Node and Element, and pages patch them THERE: with a member
 * shadowed lower in the chain YouTube's patched Node.prototype.insertBefore never ran and none of
 * its components started. Element members just move. Node and EventTarget members are shared with
 * text nodes, fragments and documents, whose implementations are their own properties, so those
 * dispatch on the receiver. Each pass closes over the member it moved: a later install may wrap the
 * moved one without ever re-entering itself. */
" var HOME={EventTarget:'addEventListener removeEventListener dispatchEvent',"
"  Node:'appendChild insertBefore removeChild replaceChild cloneNode contains hasChildNodes normalize compareDocumentPosition'"
"   +' isEqualNode isSameNode getRootNode lookupNamespaceURI lookupPrefix isDefaultNamespace textContent parentNode parentElement'"
"   +' childNodes firstChild lastChild nextSibling previousSibling ownerDocument nodeName nodeValue isConnected baseURI',"
"  Element:'setAttribute getAttribute removeAttribute hasAttribute toggleAttribute getAttributeNames hasAttributes querySelector'"
"   +' querySelectorAll getElementsByTagName getElementsByClassName matches webkitMatchesSelector closest append prepend before'"
"   +' after replaceWith replaceChildren remove getBoundingClientRect getClientRects scrollIntoView scroll scrollTo scrollBy'"
"   +' animate getAnimations insertAdjacentElement insertAdjacentHTML insertAdjacentText attachShadow shadowRoot innerHTML'"
"   +' outerHTML className id children firstElementChild lastElementChild nextElementSibling previousElementSibling classList part'"
"   +' tagName attributes childElementCount localName namespaceURI prefix scrollTop scrollLeft scrollWidth scrollHeight'"
"   +' clientWidth clientHeight moveBefore checkVisibility'};"
" function isEl(o){ return o!==null&&typeof o==='object'&&o._h!==undefined&&o.nodeType===1; }"
" function own(o,k){ return (o!==null&&(typeof o==='object'||typeof o==='function'))?gopd(o,k):undefined; }"
" function shared(k,ds){ var r={enumerable:true,configurable:true};"
"  if(typeof ds.value==='function'){ var f=ds.value, m=function(){ var self=(this===undefined||this===null)?g:this;"
"    if(!isEl(self)){ var x=own(self,k);"
"     if(x&&typeof x.value==='function'&&x.value!==m) return (x.value._orig||x.value).apply(self,arguments);"
"     var im=implOf(self,k); if(im) return im.apply(self,arguments); }"
"    return f.apply(self,arguments); };"
"   setName(m,k); try{ def(m,'length',{value:f.length,configurable:true}); }catch(e){} r.value=m; r.writable=true; return r; }"
"  var gt=ds.get||function(){ return ds.value; }, st=ds.set;"
"  r.get=function(){ if(!isEl(this)){ var x=own(this,k); if(x) return x.get?(x.get._orig||x.get).call(this):x.value; } return gt.call(this); };"
"  r.set=st?function(v){ if(!isEl(this)){ var x=own(this,k); if(x){ if(x.set) x.set.call(this,v); return; } } st.call(this,v); }:undefined;"
"  setName(r.get,'get '+k); if(r.set) setName(r.set,'set '+k); return r; }"
" function home(){ var H=g.HTMLElement&&g.HTMLElement.prototype, E=g.Element&&g.Element.prototype; if(!H||!E||H===E) return;"
"  Object.keys(HOME).forEach(function(n){ var P=g[n]&&g[n].prototype; if(!P||P===H) return; HOME[n].split(' ').forEach(function(k){"
"   var ds=gopd(H,k)||(P!==E?gopd(E,k):undefined); if(!ds||!ds.configurable) return;"
"   if(P!==E) ds=shared(k,ds); else ds.enumerable=true;"
"   def(P,k,ds); delete H[k]; if(P!==E) delete E[k]; }); }); }"
/* EventTarget members of the window, the document and XHR live on EventTarget.prototype too: their
 * implementations move to IMPL (reached by the receiver's prototype chain), never seen by the page.
 * A page patching EventTarget.prototype.addEventListener then sees window/document listeners, as in
 * Firefox (BotGuard and analytics do exactly that). */
" var IMPL=new WeakMap();"
" function implOf(o,k){ for(var p=o,i=0;p&&i<16;p=Object.getPrototypeOf(p),i++){ var t=IMPL.get(p); if(t&&t[k]) return t[k]; } return undefined; }"
" function hoist(){ var ETP=g.EventTarget&&g.EventTarget.prototype; if(!ETP) return;"
"  var X=g.XMLHttpRequestEventTarget&&g.XMLHttpRequestEventTarget.prototype;"
"  if(X&&!(ETP.isPrototypeOf(X))&&Object.getPrototypeOf(X)===OP) try{ Object.setPrototypeOf(X,ETP); }catch(e){}"
"  var C=[g]; try{ for(var p=g.document;p&&p!==ETP&&p!==OP;p=Object.getPrototypeOf(p)) C.push(p); }catch(e){}"
"  if(X) C.push(X);"
"  C.forEach(function(o){ ['addEventListener','removeEventListener','dispatchEvent'].forEach(function(k){"
"   var d=gopd(o,k); if(!d||typeof d.value!=='function'||d.value===ETP[k]||!d.configurable) return;"
"   var t=IMPL.get(o); if(!t){ t={}; IMPL.set(o,t); } t[k]=d.value._orig||d.value; delete o[k]; }); }); }"
/* WebIDL inheritance as Firefox's (src/js_idl_parent.inc): both the prototype chain and the
 * interface objects' own chain (`Object.getPrototypeOf(HTMLDivElement) === HTMLElement`). */
" var ELEM=/^(HTML|SVG|MathML)[A-Za-z0-9]*Element$/;"
" function relink(){ var rows=String(idlPar).split('\\n');"
/* Every element interface Firefox has: a missing one is a ReferenceError in an `instanceof` check
 * (SvelteKit tests `SVGAElement`). Elements only: inventing another interface would lie to feature
 * detection about what the engine does. Not constructible, as in Firefox. */
"  for(var e=0;e<rows.length;e++){ var en=rows[e].slice(0,rows[e].indexOf(' '));"
"   if(!ELEM.test(en)||Object.prototype.hasOwnProperty.call(g,en)) continue;"
"   var IC=(function(){ return function(){ throw new TypeError('Illegal constructor.'); }; })();"
"   setName(IC,en); try{ def(g,en,{value:IC,writable:true,configurable:true}); }catch(x){} }"
"  for(var i=0;i<rows.length;i++){ var sp=rows[i].indexOf(' '); if(sp<1) continue;"
"   var C, D, PP, PC, n=rows[i].slice(0,sp), pn=rows[i].slice(sp+1);"
"   try{ C=g[n]; }catch(e){ continue; } if(typeof C!=='function'||!C.prototype||typeof C.prototype!=='object') continue;"
"   if(pn==='Object'){ PP=Object.prototype; PC=Function.prototype; }"
"   else { try{ D=g[pn]; }catch(e){ continue; } if(typeof D!=='function'||!D.prototype||typeof D.prototype!=='object') continue; PP=D.prototype; PC=D; }"
"   for(var q=PP;q;q=Object.getPrototypeOf(q)) if(q===C.prototype) break; if(q) continue;"   /* an alias (DOMMatrix = DOMMatrixReadOnly) */
"   try{ if(Object.getPrototypeOf(C.prototype)!==PP) Object.setPrototypeOf(C.prototype,PP); }catch(e){}"
/* a named constructor (Audio, Image, Option) and an interface over a JS builtin (DOMException) are
 * plain functions: only their prototype chain is the interface's */
"   if(C.prototype.constructor!==C||pn==='Error') PC=Function.prototype;"
"   try{ if(Object.getPrototypeOf(C)!==PC) Object.setPrototypeOf(C,PC); }catch(e){} } }"
" function run(){ budget=60000; home(); relink(); hoist();"
" root(g);"
" try{ root(g.document); }catch(e){}"
/* Interfaces: prototype[Symbol.toStringTag]. ECMAScript intrinsics keep their own answer. */
" var ES={Object:1,Function:1,Array:1,Number:1,Boolean:1,String:1,Symbol:1,Date:1,RegExp:1,Error:1,"
"  EvalError:1,RangeError:1,ReferenceError:1,SyntaxError:1,TypeError:1,URIError:1,AggregateError:1,"
"  InternalError:1,Proxy:1,WeakRef:1,FinalizationRegistry:1,Iterator:1,BigInt:1,Promise:1,Map:1,Set:1,"
"  WeakMap:1,WeakSet:1,ArrayBuffer:1,SharedArrayBuffer:1,DataView:1,DOMException:0};"
" function tag(o,t){ try{ if(!Object.prototype.hasOwnProperty.call(o,TAG)) def(o,TAG,{value:t,configurable:true}); }catch(e){} }"
" function illegal(n){ var F=function(){ throw new TypeError('Illegal constructor'); }; setName(F,n); return F; }"
" function iface(n){ if(typeof g[n]!=='function'){ try{ def(g,n,{value:illegal(n),writable:true,configurable:true}); }catch(e){ return null; } } return g[n]; }"
" var gk=names(g);"
" for(var i=0;i<gk.length;i++){ var k=gk[i]; if(ES[k]===1||!/^[A-Z]/.test(k)||/^[A-Z0-9_]+$/.test(k)) continue;"
"  var d=gopd(g,k); if(!d||typeof d.value!=='function') continue; var c=d.value, p;"
"  try{ p=c.prototype; }catch(e){ continue; }"
"  if(!p||typeof p!=='object'||tagged.has(c)) continue; tagged.add(c); if(!host(c)) continue;"
"  if(/Array$/.test(k)&&Object.getPrototypeOf(c)!==Function.prototype) continue;"   /* typed arrays */
"  if(c.name===k||c.name==='') tag(p,k); }"
/* Singletons: an instance of its interface, tagged through the interface prototype. */
" function bind(o,n){ if(o===null||o===undefined||(typeof o!=='object'&&typeof o!=='function')) return;"
"  var C=iface(n); if(!C) return; var is=false; try{ is=o instanceof C; }catch(e){}"
"  if(!is){ var pr=Object.getPrototypeOf(o);"
"   if(pr&&pr!==OP&&Object.getPrototypeOf(pr)===OP&&!Object.prototype.hasOwnProperty.call(pr,'constructor')){"
      /* A private prototype (navigator's): it BECOMES the interface prototype. */
"    var old=C.prototype; try{ var up=old?Object.getPrototypeOf(old):null; if(up&&up!==OP) Object.setPrototypeOf(pr,up); }catch(e){}"
"    if(old) names(old).forEach(function(k){ try{ if(!gopd(pr,k)) def(pr,k,gopd(old,k)); }catch(e){} });"
"    try{ C.prototype=pr; def(pr,'constructor',{value:C,writable:true,configurable:true}); }catch(e){} }"
"   else if(pr===OP&&Object.isExtensible(o)){ try{ Object.setPrototypeOf(o,C.prototype); }catch(e){} } }"
"  tag(C.prototype,n); nameProps(C.prototype);"
"  try{ if(o[TAG]!==n) tag(o,n); }catch(e){} }"
" var S=[['navigator','Navigator'],['screen','Screen'],['performance','Performance'],['history','History'],"
"  ['location','Location'],['crypto','Crypto'],['localStorage','Storage'],['sessionStorage','Storage'],"
"  ['customElements','CustomElementRegistry'],['visualViewport','VisualViewport'],['indexedDB','IDBFactory'],"
"  ['document','HTMLDocument']];"
" for(var j=0;j<S.length;j++){ var v; try{ v=g[S[j][0]]; }catch(e){ continue; } bind(v,S[j][1]); }"
/* document carries only location, as in Firefox: every other member moves to Document.prototype and
 * dispatches to the receiver's own implementation (spec/js_native.md). */
/* A document created by the page (createHTMLDocument, a blank frame's) inherits Document.prototype:
 * what it does not own runs the page document's implementation (BotGuard probes createEvent there). */
" function docImpl(self,k){ var r=(self!==null&&typeof self==='object')?DM.get(self):undefined;"
/* A document that carries its own implementation (DOMParser's, createHTMLDocument's) runs it: the page
 * document's would answer about the PAGE (DOMPurify got the live <body> and removed it). */
"  if(!r&&self!==null&&typeof self==='object'){ var od=gopd(self,k); if(od) return od; }"
"  if(!r&&self!==null&&typeof self==='object'&&self.nodeType===9){ try{ r=DM.get(g.document); }catch(e){} } var x=r&&r[k];"
"  if(!x) throw new TypeError(\"'\"+k+\"' called on an object that does not implement interface Document.\"); return x; }"
" function docMember(P,k,ds){"
"  if(typeof ds.value==='function'){ var f=ds.value, m=function(){ return docImpl(this,k).value.apply(this,arguments); };"
"   setName(m,k); try{ def(m,'length',{value:f.length,configurable:true}); }catch(e){}"
"   def(P,k,{value:m,writable:true,enumerable:true,configurable:true}); return; }"
"  var gt, st;"
"  if(ds.get||ds.set){ gt=function(){ var x=docImpl(this,k); return x.get?x.get.call(this):undefined; };"
"   st=ds.set?function(v){ var x=docImpl(this,k); if(x.set) x.set.call(this,v); }:undefined; }"
"  else { gt=function(){ return docImpl(this,k).value; }; st=function(v){ var x=docImpl(this,k); if(x.writable) x.value=v; }; }"
"  setName(gt,'get '+k); if(st) setName(st,'set '+k);"
"  def(P,k,{get:gt,set:st,enumerable:true,configurable:true}); }"
" function hoistDoc(d,P){ if(!d||typeof d!=='object'||!P||DM.has(d)) return; var rec={}; DM.set(d,rec); var ks=names(d);"
"  for(var i=0;i<ks.length;i++){ var k=ks[i]; if(k==='location'||k.slice(0,2)==='__') continue;"
"   var ds=gopd(d,k); if(!ds||!ds.configurable) continue;"
"   if(Object.prototype.hasOwnProperty.call(P,k)&&!PM[k]) continue;"
"   rec[k]=ds; if(!PM[k]){ docMember(P,k,ds); PM[k]=1; } try{ delete d[k]; }catch(e){ delete rec[k]; } } }"
" try{ hoistDoc(g.document, typeof g.Document==='function'?g.Document.prototype:null); }catch(e){}"
" try{ bind(g.crypto&&g.crypto.subtle,'SubtleCrypto'); }catch(e){}"
" try{ bind(g.screen&&g.screen.orientation,'ScreenOrientation'); }catch(e){}"
" try{ bind(g.performance&&g.performance.timing,'PerformanceTiming'); }catch(e){}"
" try{ bind(g.document&&g.document.implementation,'DOMImplementation'); }catch(e){}"
" try{ bind(g.document&&g.document.fonts,'FontFaceSet'); }catch(e){}"
" try{ if(g.console) tag(g.console,'console'); if(g.CSS) tag(g.CSS,'CSS'); }catch(e){}"
/* The engine tags its global object "global"; a browser's window carries no own tag. */
" var W=iface('Window'); if(W){ tag(W.prototype,'Window'); try{ delete g[TAG]; }catch(e){}"
"  try{ if(g[TAG]!=='Window') def(g,TAG,{value:'Window',configurable:true}); }catch(e){} }"
/* CSS.supports: the cascade's own verdict. */
" if(g.CSS&&!tagged.has(g.CSS)){ tagged.add(g.CSS); var sup=function(a,b){"
"   if(arguments.length>=2){ a=String(a).trim(); b=String(b).trim(); if(!a||!b) return false;"
"    if(a.slice(0,2)==='--') return true; return cssOk(a+':'+b); }"
"   var s=String(a).trim(), q=/^selector\\(([\\s\\S]*)\\)$/i.exec(s); if(q){ try{ g.document.createDocumentFragment().querySelector(q[1]); return q[1].trim()!==''; }catch(e){ return false; } }"
"   if(s.charAt(0)==='('&&s.charAt(s.length-1)===')') s=s.slice(1,-1);"
"   var i=s.indexOf(':'); if(i<=0) return false; return sup(s.slice(0,i),s.slice(i+1)); };"
"  setName(sup,'supports'); try{ def(g.CSS,'supports',{value:sup,writable:true,configurable:true,enumerable:true}); }catch(e){} }"
/* Desktop Firefox without a touchscreen has no TouchEvent; without COOP+COEP no
 * SharedArrayBuffer. */
" try{ delete g.TouchEvent; }catch(e){} try{ if(!g.crossOriginIsolated) delete g.SharedArrayBuffer; }catch(e){}"
" try{ var ETP=g.EventTarget&&g.EventTarget.prototype; if(ETP){ [['addEventListener',2],['removeEventListener',2],"
"  ['dispatchEvent',1]].forEach(function(m){ [ETP[m[0]],(own(g,m[0])||{}).value].forEach(function(fn){"
"   if(typeof fn==='function'&&fn.length!==m[1]) def(fn,'length',{value:m[1],configurable:true}); }); }); } }catch(e){}"
/* WebIDL lengths (spec/js_native.md "Longitudes WebIDL"): a shim's `length` is its parameter count,
 * Firefox's is the IDL's required-argument count. The table is Firefox's, where they differ. */
" try{ idlLen.split('\\n').forEach(function(l){ var sp=l.lastIndexOf(' '); if(sp<0) return; var key=l.slice(0,sp), n=+l.slice(sp+1), f;"
"   if(key.slice(0,7)==='window.') f=own(g,key.slice(7));"
"   else if(key.slice(-5)===' ctor'){ var C=g[key.slice(0,-5)]; f=typeof C==='function'?{value:C}:undefined; }"
"   else { var h=key.indexOf('#.'), C2=g[key.slice(0,h)], P=C2&&C2.prototype; f=P?own(P,key.slice(h+2)):undefined; }"
"   var v=f&&f.value; if(typeof v==='function'&&v.length!==n) try{ def(v,'length',{value:n,configurable:true}); }catch(e){} }); }catch(e){}"
/* SpiderMonkey's Error.prototype key order (toString, message, name, stack, constructor). */
" try{ var EP=g.Error.prototype, EO=['toString','message','name','stack','constructor'];"
"  if(names(EP).join()!==EO.join()){ var ds=EO.map(function(k){ return gopd(EP,k); });"
"   if(ds.every(function(x){ return x&&x.configurable; })) EO.forEach(function(k,i){ delete EP[k]; def(EP,k,ds[i]); }); } }catch(e){}"
/* Firefox 153 still exposes InstallTrigger (the classic "is this Firefox" test); add-on installs
 * are never offered. */
" try{ if(typeof g.InstallTrigger==='undefined'){ var IT=function InstallTriggerImpl(){ throw new TypeError('Illegal constructor.'); };"
"   var ITP=IT.prototype; ['enabled','updateEnabled'].forEach(function(k){ var o={ [k](){ return false; } }; def(ITP,k,{value:o[k],writable:true,enumerable:true,configurable:true}); });"
"   ['install','installChrome','startSoftwareUpdate'].forEach(function(k){ var o={ [k](){ return false; } }; def(o[k],'length',{value:1,configurable:true});"
"    def(ITP,k,{value:o[k],writable:true,enumerable:true,configurable:true}); });"
"   [['SKIN',1],['LOCALE',2],['CONTENT',4],['PACKAGE',7]].forEach(function(c){ def(ITP,c[0],{value:c[1],enumerable:true}); def(IT,c[0],{value:c[1],enumerable:true}); });"
"   tag(ITP,'InstallTriggerImpl'); def(g,'InstallTrigger',{value:Object.create(ITP),writable:true,configurable:true}); } }catch(e){}"
/* Screen.availLeft/availTop: Firefox declares both (0 on a single screen). */
" try{ var SC=g.Screen&&g.Screen.prototype; if(SC&&g.screen){ ['availLeft','availTop'].forEach(function(k){ if(!(k in g.screen)){"
"   var o={ get [k](){ return 0; } }; def(SC,k,{get:gopd(o,k).get,enumerable:true,configurable:true}); } }); } }catch(e){}"
/* Host globals (`__name`) are internal: not listed to the page (spec/js_native.md). */
" try{ if(typeof g.__hostHide==='function'){ g.__hostHide(g,'__'); if(g.document) g.__hostHide(g.document,'__'); } }catch(e){}"
" } return run; })";

int jn_seal(js_context *ctx) {
    if (ctx == NULL) return -1;
    JSContext *c = (JSContext *)js_context_raw(ctx);
    JSValue *slot = js_host_slot(ctx);
    if (c == NULL || slot == NULL) return -1;
    /* The last host code: the members the interfaces declare, over everything installed. */
    if (jid_finish(ctx) != 0) return -1;
    if (JS_SetGeckoErrors(c) != 0) { JS_FreeValue(c, JS_GetException(c)); return -1; }

    if (JS_IsUndefined(*slot)) {
        JSValue factory = jn_host_eval(c, JN_SEAL, sizeof JN_SEAL - 1, "<native-seal>");
        if (JS_IsException(factory)) { JS_FreeValue(c, JS_GetException(c)); return -1; }
        JSValue global = JS_GetGlobalObject(c);
        JSValue args[4] = { global, JS_NewCFunction(c, jn_css_ok, "supports", 1),
                            JS_NewStringLen(c, JN_IDL_LENGTHS, sizeof JN_IDL_LENGTHS - 1),
                            JS_NewStringLen(c, JN_IDL_PARENTS, sizeof JN_IDL_PARENTS - 1) };
        JSValue run = JS_Call(c, factory, JS_UNDEFINED, 4, args);
        JS_FreeValue(c, args[1]);
        JS_FreeValue(c, args[2]);
        JS_FreeValue(c, args[3]);
        JS_FreeValue(c, global);
        JS_FreeValue(c, factory);
        if (JS_IsException(run)) { JS_FreeValue(c, JS_GetException(c)); return -1; }
        *slot = run;                       /* owned by the context, freed with it */
    }
    JSValue r = JS_Call(c, *slot, JS_UNDEFINED, 0, NULL);
    if (JS_IsException(r)) { JS_FreeValue(c, JS_GetException(c)); return -1; }
    JS_FreeValue(c, r);
    return 0;
}
