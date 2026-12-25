/*
 * js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md).
 *
 * Pages detect features on prototypes ('intersectionRatio' in IntersectionObserverEntry.prototype),
 * while the host keeps many members on the instances. The members below are declared where the
 * platform declares them and answer through the instance; only members Freedom implements are listed.
 */
#include "js_idl.h"
#include "js_native_internal.h"
#include "quickjs.h"

/* Interface:member member()length CONSTANT=value ... ; '~X' is HTMLX. */
static const char JID_MEMBERS[] =
    "~AnchorElement:toString()0 rel relList name origin protocol host hostname port pathname search hash type"
    "|~AreaElement:toString()0 rel relList origin protocol host hostname port pathname search hash type"
    "|~ButtonElement:disabled name type"
    "|~CanvasElement:getContext()1 toDataURL()0 toBlob()1 transferControlToOffscreen()0 width height"
    "|~DetailsElement:name"
    "|~EmbedElement:type name"
    "|~FieldSetElement:disabled name type"
    "|~FormElement:name rel relList"
    "|~IFrameElement:name sandbox"
    "|~ImageElement:decode()0 width height naturalWidth naturalHeight complete name currentSrc"
    "|~InputElement:disabled name type"
    "|~LIElement:type"
    "|~MapElement:name"
    "|~MediaElement:load()0 canPlayType()1 play()0 pause()0 addTextTrack()1 error src currentSrc crossOrigin networkState preload buffered readyState seeking currentTime duration paused defaultPlaybackRate playbackRate played seekable ended autoplay loop controls volume muted textTracks NETWORK_EMPTY=0 NETWORK_IDLE=1 NETWORK_LOADING=2 NETWORK_NO_SOURCE=3 HAVE_NOTHING=0 HAVE_METADATA=1 HAVE_CURRENT_DATA=2 HAVE_FUTURE_DATA=3 HAVE_ENOUGH_DATA=4"
    "|~VideoElement:videoWidth videoHeight"
    "|~OListElement:type"
    "|~ObjectElement:type name"
    "|~OptionElement:disabled"
    "|~OutputElement:name type"
    "|~SelectElement:disabled name"
    "|~SlotElement:assignedNodes()0 assignedElements()0 name"
    "|~TemplateElement:content"
    "|~TextAreaElement:disabled name type"
    "|~UListElement:type"
    "|~ScriptElement:type innerText textContent"
    "|~StyleElement:disabled type"
    "|~LinkElement:disabled rel relList type"
    "|~MetaElement:name"
    "|Text:splitText()1 wholeText"
    "|CharacterData:substringData()2 appendData()1 insertData()2 deleteData()2 replaceData()3 before()0 after()0 replaceWith()0 remove()0 data length previousElementSibling nextElementSibling"
    "|DocumentType:name publicId systemId"
    "|NodeList:keys()0 values()0 entries()0 forEach()1 length"
    "|HTMLCollection:length"
    "|HTMLFormControlsCollection:namedItem()1"
    "|HTMLOptionsCollection:length selectedIndex"
    "|DOMTokenList:item()1 contains()1 add()0 remove()0 replace()2 toggle()1 supports()1 keys()0 values()0 entries()0 forEach()1 toString()0 length value"
    "|NamedNodeMap:getNamedItem()1 item()1 length"
    "|DOMRectList:length"
    "|CSSStyleDeclaration:getPropertyValue()1 setProperty()2 removeProperty()1 cssText"
    "|MediaQueryList:addListener()1 removeListener()1 media matches onchange"
    "|Range:setStart()2 setEnd()2 setStartBefore()1 setStartAfter()1 setEndBefore()1 setEndAfter()1 collapse()0 selectNode()1 selectNodeContents()1 deleteContents()0 insertNode()1 cloneRange()0 detach()0 createContextualFragment()1 getClientRects()0 getBoundingClientRect()0 toString()0"
    "|AbstractRange:startContainer startOffset endContainer endOffset collapsed"
    "|Selection:addRange()1 removeAllRanges()0 toString()0 rangeCount"
    "|NodeIterator:nextNode()0 previousNode()0 detach()0 root referenceNode whatToShow filter"
    "|TreeWalker:parentNode()0 firstChild()0 lastChild()0 previousSibling()0 nextSibling()0 previousNode()0 nextNode()0 root whatToShow filter currentNode"
    "|Blob:size type"
    "|File:name lastModified webkitRelativePath"
    "|FileReader:readyState result error"
    "|FileList:item()1 length"
    "|MessageChannel:port1 port2"
    "|BroadcastChannel:name onmessage"
    "|AbortController:abort()0 signal"
    "|AbortSignal:aborted reason"
    "|TextDecoder:encoding fatal ignoreBOM"
    "|TextEncoder:encoding"
    "|ImageData:width height data"
    "|DOMPoint:x y z w"
    "|DOMPointReadOnly:x y z w"
    "|DOMException:stack"
    "|FontFace:family style weight stretch unicodeRange display status loaded"
    "|FontFaceSet:add()1 delete()1 clear()0 forEach()1 load()1 check()1 size ready status"
    "|ElementInternals:setFormValue()1 setValidity()0 checkValidity()0 reportValidity()0 shadowRoot form willValidate validity validationMessage labels states"
    "|ValidityState:valueMissing typeMismatch patternMismatch tooLong tooShort rangeUnderflow rangeOverflow stepMismatch badInput customError valid"
    "|History:go()0 back()0 forward()0 pushState()2 replaceState()2 length scrollRestoration state"
    "|Screen:availWidth availHeight width height colorDepth pixelDepth orientation"
    "|ScreenOrientation:type angle"
    "|VisualViewport:offsetLeft offsetTop pageLeft pageTop width height scale"
    "|Performance:now()0 getEntries()0 getEntriesByType()1 getEntriesByName()1 clearResourceTimings()0 setResourceTimingBufferSize()1 mark()1 clearMarks()0 measure()1 clearMeasures()0 timeOrigin timing navigation"
    "|PerformanceTiming:navigationStart unloadEventStart unloadEventEnd redirectStart redirectEnd fetchStart domainLookupStart domainLookupEnd connectStart connectEnd secureConnectionStart requestStart responseStart responseEnd domLoading domInteractive domContentLoadedEventStart domContentLoadedEventEnd domComplete loadEventStart loadEventEnd"
    "|Crypto:getRandomValues()1 randomUUID()0 subtle"
    "|SubtleCrypto:encrypt()3 decrypt()3 sign()3 verify()4 digest()2 generateKey()3 deriveKey()5 deriveBits()2 importKey()5 exportKey()2 wrapKey()4 unwrapKey()7"
    "|Storage:key()1 getItem()1 setItem()2 removeItem()1 clear()0 length"
    "|IntersectionObserver:root rootMargin thresholds"
    "|CustomElementRegistry:define()2 get()1 getName()1 whenDefined()1 upgrade()1"
    "|DOMImplementation:hasFeature()0 createDocumentType()3 createHTMLDocument()0"
    "|MutationRecord:type target addedNodes removedNodes previousSibling nextSibling attributeName attributeNamespace oldValue"
    "|TimeRanges:start()1 end()1 length"
    "|ReadableStreamDefaultReader:closed"
    "|WritableStreamDefaultWriter:closed ready"
    "|TransformStream:readable writable"
    "|TextDecoderStream:readable writable encoding"
    "|TextEncoderStream:readable writable encoding"
    /* Kept on the instances by their shims. */
    "|DocumentFragment:append()0 prepend()0 replaceChildren()0 querySelector()1 querySelectorAll()1 getElementById()1 children childElementCount firstElementChild lastElementChild"
    "|ShadowRoot:activeElement host innerHTML mode"
    "|DOMStringList:contains()1 item()1 length"
    "|CustomStateSet:add()1 clear()0 delete()1 entries()0 forEach()1 has()1 keys()0 values()0 size"
    "|IDBDatabase:name onabort onclose onerror onversionchange"
    "|IDBIndex:keyPath multiEntry name objectStore unique"
    "|IDBKeyRange:lower lowerOpen upper upperOpen"
    "|IDBObjectStore:name transaction"
    "|IDBRequest:error onerror onsuccess readyState result source transaction"
    "|IDBOpenDBRequest:onblocked onupgradeneeded"
    "|IDBTransaction:db error mode objectStoreNames onabort oncomplete onerror"
    "|IdleDeadline:timeRemaining()0 didTimeout"
    "|MediaSession:metadata playbackState"
    "|Plugin:item()1 namedItem()1 description filename length name"
    "|PluginArray:item()1 namedItem()1 refresh()0 length"
    "|Request:cache credentials headers integrity keepalive method mode redirect referrer referrerPolicy signal url"
    "|Response:headers ok redirected status statusText type url"
    "|SpeechSynthesisUtterance:lang pitch rate text voice volume"
    "|StyleSheet:disabled href media ownerNode parentStyleSheet title type"
    "|WebSocket:binaryType bufferedAmount extensions onclose onerror onmessage onopen protocol readyState url"
    "|XMLHttpRequestEventTarget:onabort onerror onload onloadend onloadstart onprogress ontimeout"
    "|XMLHttpRequest:onreadystatechange readyState response responseText responseType responseURL responseXML status statusText timeout upload withCredentials"
    "|WebGLActiveInfo:name size type"
    "|WebGLShaderPrecisionFormat:precision rangeMax rangeMin"
    "|HTMLOptionsCollection:add()1 remove()1";

static const char JID_NEW[] =
    "(function(g){\n"
    "  var S=new WeakMap(), K={};\n"
    "  function bad(k,n){ return new TypeError(\"'get \"+k+\"' called on an object that does not implement interface \"+n+'.'); }\n"
    "  function iface(n,keys){ var F={ [n]:function(){ throw new TypeError('Illegal constructor.'); } }[n];\n"
    "    keys.forEach(function(k){ var o={ get [k](){ var s=(this!==null&&typeof this==='object')?S.get(this):undefined; if(!s) throw bad(k,n); return s[k]; } };\n"
    "      Object.defineProperty(F.prototype,k,{get:Object.getOwnPropertyDescriptor(o,k).get,enumerable:true,configurable:true}); });\n"
    "    F.prototype.constructor=F; Object.defineProperty(F.prototype,'constructor',{enumerable:false});\n"
    "    Object.defineProperty(g,n,{value:F,writable:true,configurable:true,enumerable:false}); return F; }\n"
    "  var D={IntersectionObserverEntry:'time rootBounds boundingClientRect intersectionRect isIntersecting intersectionRatio target',\n"
    "    ResizeObserverEntry:'target contentRect borderBoxSize contentBoxSize devicePixelContentBoxSize', ResizeObserverSize:'inlineSize blockSize'};\n"
    "  for(var n in D) K[n]=iface(n,D[n].split(' '));\n"
    "  Object.defineProperty(g,'__idlNew',{value:function(n,fields){ var o=Object.create(K[n].prototype); S.set(o,fields); return o; },writable:true,configurable:true});\n"
    "})(globalThis);";

static const char JID_FINISH[] =
    "(function(table){\n"
    "  var g=globalThis, d=g.document, gopd=Object.getOwnPropertyDescriptor, def=Object.defineProperty;\n"
    "  function own(o,k){ return o!==null&&(typeof o==='object'||typeof o==='function')&&gopd(o,k)!==undefined; }\n"
    /* Declared on the shared member object further up: the interface gets the same accessor. */
    "  function up(P,k){ for(var p=Object.getPrototypeOf(P);p&&p!==Object.prototype;p=Object.getPrototypeOf(p)){ var x=gopd(p,k); if(x) return x; } return null; }\n"
    "  table.split('|').forEach(function(row){ var i=row.indexOf(':'), n=row.slice(0,i), C, P; if(n.charAt(0)==='~') n='HTML'+n.slice(1);\n"
    "    C=g[n]; P=typeof C==='function'&&C.prototype; if(!P) return;\n"
    "    row.slice(i+1).split(' ').forEach(function(m){ var p, k, o;\n"
    "      if((p=m.indexOf('='))>0){ k=m.slice(0,p); [C,P].forEach(function(t){ if(!gopd(t,k)) def(t,k,{value:Number(m.slice(p+1)),enumerable:true}); }); return; }\n"
    "      if((p=m.indexOf('()'))>0){ k=m.slice(0,p); if(gopd(P,k)) return; if((o=up(P,k))&&k!=='toString'){ def(P,k,o); return; }\n"
    /* An object from another realm (a frame's window, its builtins) carries the member through its
     * own interface: a Firefox cross-realm call succeeds there too. */
    "        o={ [k](){ if(own(this,k)) return this[k].apply(this,arguments); var f=(this!==null&&(typeof this==='object'||typeof this==='function'))?this[k]:undefined;\n"
    "          if(typeof f==='function'&&f!==o[k]&&!(this instanceof C)) return f.apply(this,arguments);\n"
    "          throw new TypeError(\"'\"+k+\"' called on an object that does not implement interface \"+n+'.'); } };\n"
    "        def(o[k],'length',{value:Number(m.slice(p+2)),configurable:true}); def(P,k,{value:o[k],writable:true,enumerable:true,configurable:true}); return; }\n"
    "      k=m; if(gopd(P,k)) return; if((o=up(P,k))){ def(P,k,o); return; }\n"
    "      o={ get [k](){ if(own(this,k)) return this[k]; if(!(this instanceof C)) throw new TypeError(\"'get \"+k+\"' called on an object that does not implement interface \"+n+'.'); return undefined; },\n"
    "          set [k](v){ if(own(this,k)) this[k]=v; else if(this instanceof C) def(this,k,{value:v,writable:true,enumerable:true,configurable:true}); } };\n"
    "      o=gopd(o,k); def(P,k,{get:o.get,set:o.set,enumerable:true,configurable:true}); }); });\n"
    /* The interfaces a page may construct (DOM 4.5, 4.7, 4.11, 4.14): the object is the one the
     * document's factory makes, wearing the prototype of the class asked for. */
    "  (function(){ var I=d&&d.implementation;\n"
    "  function made(n,make){ var P=typeof g[n]==='function'&&g[n].prototype; if(!P) return;\n"
    "    var F={ [n]:function(){ if(!new.target) throw new TypeError(n+\" constructor: 'new' is required\"); var o=make(arguments);\n"
    "      if(new.target!==F) Object.setPrototypeOf(o,new.target.prototype); return o; } }[n];\n"
    "    Object.getOwnPropertyNames(g[n]).forEach(function(k){ if(!(k in F)) def(F,k,gopd(g[n],k)); });\n"
    "    F.prototype=P; Object.defineProperty(F,'prototype',{writable:false}); Object.defineProperty(P,'constructor',{value:F,writable:true,configurable:true,enumerable:false});\n"
    "    Object.defineProperty(g,n,{value:F,writable:true,configurable:true,enumerable:false}); }\n"
    "  function str(a){ return a[0]===undefined?'':String(a[0]); }\n"
    "  if(d){ made('Text',function(a){ return d.createTextNode(str(a)); }); made('Comment',function(a){ return d.createComment(str(a)); });\n"
    "    made('DocumentFragment',function(){ return d.createDocumentFragment(); });\n"
    "    if(I&&I.createHTMLDocument) made('Document',function(){ return I.createHTMLDocument(''); }); }\n"
    "  if(I&&!I.createDocument) Object.defineProperty(I,'createDocument',{value:({ createDocument(ns,q){ q=q===null||q===undefined?'':String(q);\n"
    "      if(q!==''&&!/^[A-Za-z_][\\w.:-]*$/.test(q)) throw new g.DOMException('String contains an invalid character','InvalidCharacterError');\n"
    "      return new g.DOMParser().parseFromString(q===''?'<x/>':'<'+q+(ns?' xmlns=\"'+String(ns).replace(/[&<\"]/g,'')+'\"':'')+'/>','application/xml'); } }).createDocument,\n"
    "    writable:true,enumerable:true,configurable:true});\n"
    "  })();\n"
    /* canPlayType is stateless: ONE function on the prototype, as in Firefox (an own copy per element
     * made `el.canPlayType !== HTMLMediaElement.prototype.canPlayType`, a probed tell). */
    "  (function(){ var C=g.HTMLMediaElement, f=g.__canPlayType; if(typeof C!=='function'||typeof f!=='function') return;\n"
    "    var o={ canPlayType(t){ if(!(this instanceof C)&&!(this!==null&&typeof this==='object'&&typeof this.canPlayType==='function'&&this.canPlayType!==o.canPlayType&&/^(VIDEO|AUDIO)$/.test(String(this.nodeName)))) throw new TypeError(\"'canPlayType' called on an object that does not implement interface HTMLMediaElement.\");\n"
    "      if(arguments.length<1) throw new TypeError('HTMLMediaElement.canPlayType: At least 1 argument required, but only 0 passed'); return f(t); } };\n"
    "    def(C.prototype,'canPlayType',{value:o.canPlayType,writable:true,enumerable:true,configurable:true}); })();\n"
    /* window members (HTML 7.2). */
    "  function val(k,v){ if(!(k in g)) def(g,k,{value:v,writable:true,configurable:true,enumerable:true}); }\n"
    "  function acc(k,f){ if(!(k in g)){ var o={ get [k](){ return f(); } }; def(g,k,{get:gopd(o,k).get,set:gopd({ set x(v){ def(g,k,{value:v,writable:true,configurable:true,enumerable:true}); } },'x').set,enumerable:true,configurable:true}); } }\n"
    "  function noop(k,n){ if(!(k in g)){ var o={ [k](){} }; if(n) def(o[k],'length',{value:n,configurable:true}); def(g,k,{value:o[k],writable:true,enumerable:true,configurable:true}); } }\n"
    "  function loc(){ return g.location||{}; }\n"
    "  acc('origin',function(){ var o=loc().origin; return o===undefined?'null':String(o); });\n"
    "  acc('isSecureContext',function(){ var l=loc(), p=l.protocol; return p==='https:'||p==='file:'||p==='wss:'||/^(localhost|127\\.0\\.0\\.1|\\[::1\\])$/.test(String(l.hostname)); });\n"
    "  acc('clientInformation',function(){ return g.navigator; }); val('status',''); val('originAgentCluster',false);\n"
    "  if(typeof g.BarProp!=='function'){ var B={ BarProp:function(){ throw new TypeError('Illegal constructor.'); } }.BarProp, bars=new WeakSet();\n"
    "    def(B.prototype,'visible',{get:gopd({ get visible(){ if(!bars.has(this)) throw new TypeError(\"'get visible' called on an object that does not implement interface BarProp.\"); return true; } },'visible').get,enumerable:true,configurable:true});\n"
    "    def(g,'BarProp',{value:B,writable:true,configurable:true});\n"
    "    ['locationbar','menubar','personalbar','scrollbars','statusbar','toolbar'].forEach(function(k){ var b=Object.create(B.prototype); bars.add(b); val(k,b); }); }\n"
    "  ['print','stop','focus','blur'].forEach(function(k){ noop(k,0); }); ['moveBy','moveTo','resizeBy','resizeTo'].forEach(function(k){ noop(k,2); });\n"
    "  if(typeof g.URL==='function'&&!('webkitURL' in g)) def(g,'webkitURL',{value:g.URL,writable:true,configurable:true});\n"
    "  if(typeof g.DOMMatrix==='function'&&!('WebKitCSSMatrix' in g)) def(g,'WebKitCSSMatrix',{value:g.DOMMatrix,writable:true,configurable:true});\n"
    /* new Option(text, value, defaultSelected, selected) (HTML 4.10.10). */
    "  if(d&&typeof g.HTMLOptionElement==='function'){ var OP=g.HTMLOptionElement.prototype;\n"
    "    var O=function Option(text,value,ds,sel){ if(!new.target) throw new TypeError(\"Option constructor: 'new' is required\");\n"
    "      var e=d.createElement('option'); if(text!==undefined&&String(text)!=='') e.appendChild(d.createTextNode(String(text)));\n"
    "      if(value!==undefined) e.setAttribute('value',String(value)); if(ds) e.setAttribute('selected',''); if(sel!==undefined) e.selected=!!sel; return e; };\n"
    "    def(O,'length',{value:0,configurable:true}); O.prototype=OP; def(O,'prototype',{writable:false}); def(g,'Option',{value:O,writable:true,configurable:true}); }\n"
    "  ['Image:HTMLImageElement','Audio:HTMLAudioElement'].forEach(function(p){ p=p.split(':'); var C=g[p[0]], I=g[p[1]];\n"
    "    if(typeof C==='function'&&typeof I==='function'&&C.prototype!==I.prototype) try{ C.prototype=I.prototype; }catch(e){} });\n"
    "  if(typeof g.__evHandlerProps==='function') g.__evHandlerProps(g,'w',('afterprint beforeprint beforeinput beforetoggle canplay canplaythrough command contextlost contextrestored cuechange devicemotion '+\n"
    "    'deviceorientation durationchange emptied ended formdata gotpointercapture lostpointercapture loadeddata loadedmetadata loadstart messageerror pause play playing progress ratechange '+\n"
    "    'rejectionhandled securitypolicyviolation seeked seeking slotchange stalled suspend timeupdate volumechange waiting animationcancel').split(' ').filter(function(t){ return !('on'+t in g); }));\n"
    "  val('onload',null);\n"
    "})";

int jid_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JID_NEW, sizeof JID_NEW - 1, "<idl-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}

int jid_finish(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue f = jn_host_eval(ctx, JID_FINISH, sizeof JID_FINISH - 1, "<idl-shim>");
    JSValue t = JS_NewStringLen(ctx, JID_MEMBERS, sizeof JID_MEMBERS - 1);
    JSValue r = (JS_IsException(f) || JS_IsException(t))
                    ? JS_EXCEPTION
                    : JS_Call(ctx, f, JS_UNDEFINED, 1, (JSValueConst *)&t);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    JS_FreeValue(ctx, t);
    JS_FreeValue(ctx, f);
    return ok ? 0 : -1;
}
