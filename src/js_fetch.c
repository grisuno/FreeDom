/*
 * js_fetch.c -- XMLHttpRequest / fetch over the parent-gated host call (allow∩js only).
 * Split out of js_dom.c (anti-monolith clause, CLAUDE.md 3.4); contract in
 * include/js_dom.h and spec/js_dom.md.
 */
#define _GNU_SOURCE

#include "js_dom.h"

#include "dom.h"
#include "freebug.h"
#include "html_parse.h"
#include "js_sandbox.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "quickjs.h"
#include "js_dom_internal.h"
#include "js_native_internal.h"
#include "sri.h"

static JSValue m_sri_ok(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    size_t len = 0;
    const char *meta = argc > 1 ? JS_ToCString(ctx, argv[0]) : NULL, *text = NULL, *data = NULL;
    if (meta == NULL) return JS_EXCEPTION;
    if (JS_IsArrayBuffer(argv[1])) data = (const char *)JS_GetArrayBuffer(ctx, &len, argv[1]);
    else data = text = JS_ToCStringLen(ctx, &len, argv[1]);
    const int ok = sri_ok(meta, data, data != NULL ? len : 0);
    if (text != NULL) JS_FreeCString(ctx, text);
    JS_FreeCString(ctx, meta);
    return JS_NewBool(ctx, ok);
}

int jd_install_intact(JSContext *ctx) {
    static const char SHIM[] = "(function(ok){ return function(meta,data,url){ if(!meta||ok(String(meta),data)) return true;"
                               " if(__G.console) __G.console.error('" SRI_REFUSED "'+url); return false; }; })";
    JSValue make = jn_host_eval(ctx, SHIM, sizeof SHIM - 1, "<sri>");
    JSValue ok = JS_NewCFunction(ctx, m_sri_ok, "", 2), g = JS_GetGlobalObject(ctx);
    JSValue f = JS_IsException(make) ? JS_EXCEPTION : JS_Call(ctx, make, JS_UNDEFINED, 1, &ok);
    int rc = JS_IsException(f) || JS_DefinePropertyValueStr(ctx, g, "__intact", f, JS_PROP_CONFIGURABLE) < 0 ? -1 : 0;
    if (rc != 0) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, g);
    JS_FreeValue(ctx, ok);
    JS_FreeValue(ctx, make);
    return rc;
}

/* --- XMLHttpRequest / fetch (parent-gated network; sovereignty boundary) --- */

/* Carry the host fetch fn + its ctx as a function's closure data, each split into
 * 32-bit halves (no assumption about JS number width). The data lives with the
 * function object and is freed with the context: no global state, no leak. */
static void jd_pack_ptr(JSContext *ctx, JSValue *out2, const void *p) {
    uint64_t u = (uint64_t)(uintptr_t)p;
    out2[0] = JS_NewInt32(ctx, (int32_t)(uint32_t)(u & 0xFFFFFFFFu));
    out2[1] = JS_NewInt32(ctx, (int32_t)(uint32_t)(u >> 32));
}
static void *jd_unpack_ptr(JSContext *ctx, JSValueConst lo, JSValueConst hi) {
    int32_t l = 0, h = 0;
    JS_ToInt32(ctx, &l, lo);
    JS_ToInt32(ctx, &h, hi);
    uint64_t u = ((uint64_t)(uint32_t)h << 32) | (uint32_t)l;
    return (void *)(uintptr_t)u;
}

/* The object the shim sees for one reply (shared by the synchronous host call and the deferred
 * delivery). Fail-closed: rc != 0 is { status:0, body:'' } and never says why. */
static JSValue jd_reply_object(JSContext *ctx, int rc, int status, const char *rbody,
                               size_t rlen, const char *rctype, const char *rhdrs) {
    JSValue o = JS_NewObject(ctx);
    if (rc == 0) {
        JS_SetPropertyStr(ctx, o, "status", JS_NewInt32(ctx, status));
        JS_SetPropertyStr(ctx, o, "body", JS_NewStringLen(ctx, rbody ? rbody : "", rlen));
        /* R7e: raw binary body as Uint8Array for arrayBuffer responseType. */
        JSValue buf = JS_NewArrayBufferCopy(ctx, (const uint8_t *)(rbody ? rbody : ""), rlen);
        if (!JS_IsException(buf)) {
            JS_SetPropertyStr(ctx, o, "bodyRaw", buf);
        } else {
            JS_SetPropertyStr(ctx, o, "bodyRaw", JS_NULL);
            JS_FreeValue(ctx, buf);
        }
        JS_SetPropertyStr(ctx, o, "contentType", JS_NewString(ctx, rctype ? rctype : ""));
        JS_SetPropertyStr(ctx, o, "headers", JS_NewString(ctx, rhdrs ? rhdrs : ""));
    } else { /* fail-closed */
        JS_SetPropertyStr(ctx, o, "status", JS_NewInt32(ctx, 0));
        JS_SetPropertyStr(ctx, o, "body", JS_NewString(ctx, ""));
        JS_SetPropertyStr(ctx, o, "bodyRaw", JS_NULL);
        JS_SetPropertyStr(ctx, o, "contentType", JS_NewString(ctx, ""));
    }
    return o;
}

/* A request body: a Uint8Array crosses as its bytes (borrowed: valid while argv lives and no script
 * runs), anything else as text (*owned, to free with JS_FreeCString). NULL = no body. */
static const char *jd_body_arg(JSContext *ctx, JSValueConst v, size_t *len, const char **owned) {
    if (JS_IsUndefined(v) || JS_IsNull(v)) return NULL;
    if (JS_GetTypedArrayType(v) == JS_TYPED_ARRAY_UINT8) return (const char *)JS_GetUint8Array(ctx, len, v);
    *owned = JS_ToCStringLen(ctx, len, v);
    return *owned;
}

/* __hostFetch(method, url, body) -> { status, body, contentType }. The ONLY network
 * primitive exposed to script; it does NOT touch a socket -- it calls the host fetch
 * callback, which proxies to the trusted parent (full network policy re-applied there).
 * Fail-closed: a refused/failed request yields { status:0, body:'', contentType:'' },
 * never an exception that tells the page why. */
static JSValue m_host_fetch(JSContext *ctx, JSValueConst this_val,
                            int argc, JSValueConst *argv, int magic, JSValue *fd) {
    (void)this_val; (void)magic;
    jd_fetch_fn fn = (jd_fetch_fn)jd_unpack_ptr(ctx, fd[0], fd[1]);
    void *fctx     = jd_unpack_ptr(ctx, fd[2], fd[3]);

    const char *method = (argc > 0) ? JS_ToCString(ctx, argv[0]) : NULL;
    const char *url    = (argc > 1) ? JS_ToCString(ctx, argv[1]) : NULL;
    size_t blen = 0;
    const char *bstr   = NULL;
    const char *body   = (argc > 2) ? jd_body_arg(ctx, argv[2], &blen, &bstr) : NULL;

    const char *rh = (argc > 3 && JS_IsString(argv[3])) ? JS_ToCString(ctx, argv[3]) : NULL;

    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int rc = -1;
    if (fn != NULL && url != NULL)
        rc = fn(fctx, method ? method : "GET", url, body ? body : "", blen, rh,
                &status, &rbody, &rlen, &rctype, &rhdrs);

    JSValue o = jd_reply_object(ctx, rc, status, rbody, rlen, rctype, rhdrs);
    free(rbody); free(rctype); free(rhdrs);
    if (method != NULL) JS_FreeCString(ctx, method);
    if (url != NULL)    JS_FreeCString(ctx, url);
    if (bstr != NULL)   JS_FreeCString(ctx, bstr);
    if (rh != NULL)     JS_FreeCString(ctx, rh);
    return o;
}

/* __hostFetchAsync(method, url, body, headers) -> bool: queues the request with the host and
 * returns at once; the reply comes back later through jd_net_deliver. false = not queued. */
static JSValue m_host_fetch_async(JSContext *ctx, JSValueConst this_val,
                                  int argc, JSValueConst *argv, int magic, JSValue *fd) {
    (void)this_val; (void)magic;
    jd_fetch_async_fn fn = (jd_fetch_async_fn)jd_unpack_ptr(ctx, fd[0], fd[1]);
    void *fctx           = jd_unpack_ptr(ctx, fd[2], fd[3]);
    const char *method = (argc > 0) ? JS_ToCString(ctx, argv[0]) : NULL;
    const char *url    = (argc > 1) ? JS_ToCString(ctx, argv[1]) : NULL;
    size_t blen = 0;
    const char *bstr   = NULL;
    const char *body   = (argc > 2) ? jd_body_arg(ctx, argv[2], &blen, &bstr) : NULL;
    const char *rh = (argc > 3 && JS_IsString(argv[3])) ? JS_ToCString(ctx, argv[3]) : NULL;
    int rc = -1;
    if (fn != NULL && url != NULL)
        rc = fn(fctx, method ? method : "GET", url, body ? body : "", blen, rh);
    if (method != NULL) JS_FreeCString(ctx, method);
    if (url != NULL)    JS_FreeCString(ctx, url);
    if (bstr != NULL)   JS_FreeCString(ctx, bstr);
    if (rh != NULL)     JS_FreeCString(ctx, rh);
    return JS_NewBool(ctx, rc == 0);
}

/* XMLHttpRequest + fetch over the single synchronous __hostFetch primitive. The
 * round-trip is synchronous under the hood (the worker blocks on the parent), so XHR
 * callbacks fire right after send(); fetch returns a resolved promise (its .then/await
 * run when the worker pumps the job queue). __hostFetch is captured into a closure and
 * then deleted from the global, so page script cannot call it directly. */
static const char JD_XHR_SHIM[] =
    "(function(){"
    "var HF0=__G.__hostFetch; if(typeof HF0!=='function')return;"
    /* Request log for the Freebug Network panel: bounded, closure-held; the REPL shim takes
     * the reader once and deletes the global (a page that asks first only sees its own
     * requests -- no timing, Date is normalized). */
    "var NLOG=[];"
    /* A blob: or data: URL (Fetch 4.3) holds its own answer: undefined = any other URL, null = an error. */
    "function local(m,u){ var k=/^(blob|data):/i.exec(u); if(!k) return undefined; var t='', y, i;"
    "  try{ if(k[1].toLowerCase()==='blob'){ var o=__G.__objectUrl&&__G.__objectUrl(u.split('#')[0]); if(!(o instanceof Blob)||m!=='GET') return null; t=o.type; y=new Uint8Array(o.__b); }"
    "    else{ u=u.split('#')[0]; i=u.indexOf(','); if(i<0) return null; t=u.slice(5,i).trim(); var b64=/;\\s*base64$/i.test(t); if(b64) t=t.replace(/;\\s*base64$/i,'');"
    "      var s=unescape(unescape(encodeURIComponent(u.slice(i+1))).replace(/%(?![0-9a-f]{2})/gi,'%25')); if(b64) s=__G.atob(s);"
    "      y=Uint8Array.from(s,function(c){ return c.charCodeAt(0); }); if(t===''||t[0]===';') t='text/plain'+(t||';charset=US-ASCII'); }"
    "  }catch(e){ return null; }"
    "  return {status:200,contentType:t,headers:'',ms:0,bodyRaw:y.buffer,get body(){ return new TextDecoder().decode(y); }}; }"
    /* A referrerpolicy keyword as the destination line carries it (rqm_take_ask), '' = none. */
    "var RPS='no-referrer no-referrer-when-downgrade same-origin origin strict-origin origin-when-cross-origin strict-origin-when-cross-origin unsafe-url'.split(' ');"
    "function rpCode(s){ var i=s===null||s===undefined?-1:RPS.indexOf(String(s).toLowerCase()); return i<0?'':'~'+(i+1); }"
    "Object.defineProperty(__G,'__rpCode',{configurable:true,enumerable:false,value:rpCode});"
    "function HF(m,u,b,h,d){ var r=local(m,String(u)); if(r===null) throw new Error('fetch'); if(r) return r; try{ r=HF0(m,u,b,':'+(d||'fetch')+'\\n'+(h||'')); }catch(e){ r=null; }"
    "  if(NLOG.length<512) NLOG.push({method:String(m),url:String(u),status:r?(r.status|0):0,"
    "    size:r&&r.body?r.body.length:0,type:r&&r.contentType?String(r.contentType):'',ms:-1,"
    "    reqHeaders:String(h||''),respHeaders:r&&r.headers?String(r.headers):''});"
    "  if(r===null) throw new Error('fetch'); return r; }"
    "Object.defineProperty(__G,'__netLog',{value:function(){return NLOG;},configurable:true,writable:true,enumerable:false});"
    /* Deferred requests: HFA queues one with the host and `cb(reply|null)` fires when the host
     * hands the batch back (jd_net_deliver, completion order). Without a host hook it is absent and
     * XHR/fetch keep the synchronous round trip. */
    "var HFA0=__G.__hostFetchAsync, NQ=[]; try{ delete __G.__hostFetchAsync; }catch(e){}"
    "var HAS_ASYNC=(typeof HFA0==='function');"
    "function HFA(m,u,b,h,cb,d){ var l=local(m,String(u)); if(l!==undefined){ __G.__later(function(){ cb(l); },0); return; } var q=false; try{ q=HFA0(m,u,b,':'+(d||'fetch')+'\\n'+(h||'')); }catch(e){}"
    "  if(q){ NQ.push({cb:cb,m:m,u:u,h:String(h||'')}); return; }"
    "  __G.__later(function(){ cb(null); },0); }"
    "if(HAS_ASYNC) Object.defineProperty(__G,'__netDeliver',{configurable:true,writable:true,enumerable:false,value:function(r){"
    "  var i=(r&&typeof r.pos==='number')?r.pos:0; if(i<0||i>=NQ.length) return; var e=NQ.splice(i,1)[0];"
    "  if(NLOG.length<512) NLOG.push({method:String(e.m),url:String(e.u),status:r?(r.status|0):0,"
    "    size:r&&r.body?r.body.length:0,type:r&&r.contentType?String(r.contentType):'',ms:r?(r.ms|0):0,"
    "    reqHeaders:e.h,respHeaders:r&&r.headers?String(r.headers):''});"
    "  try{ e.cb(r); }catch(x){} }});"
    /* A piece of a file the user picked, from the parent that keeps it (spec/js_blob.md); not a request. */
    "Object.defineProperty(__G,'__fileBytes',{configurable:true,writable:true,enumerable:false,value:function(t,o,n){ var r=HF0('GET','freedom-file:'+t+'/'+o+'/'+n,null,''); return r&&r.status===200?r.bodyRaw:null; }});"
    "function hdrPairs(t){ var m=[]; String(t||'').split('\\n').forEach(function(l){ var p=l.indexOf(':');\n"
    "  if(p>0) m.push([l.slice(0,p).trim(), l.slice(p+1).trim()]); }); return m; }\n"
    "var STATUS_TEXT={200:'OK',201:'Created',202:'Accepted',204:'No Content',206:'Partial Content',301:'Moved Permanently',\n"
    "  302:'Found',303:'See Other',304:'Not Modified',307:'Temporary Redirect',308:'Permanent Redirect',400:'Bad Request',\n"
    "  401:'Unauthorized',403:'Forbidden',404:'Not Found',405:'Method Not Allowed',406:'Not Acceptable',409:'Conflict',\n"
    "  410:'Gone',413:'Payload Too Large',415:'Unsupported Media Type',418:\"I'm a teapot\",422:'Unprocessable Entity',\n"
    "  429:'Too Many Requests',500:'Internal Server Error',501:'Not Implemented',502:'Bad Gateway',503:'Service Unavailable',\n"
    "  504:'Gateway Timeout'};\n"
    "function XETarget(){ this._L={}; }\n"
    "XETarget.prototype.addEventListener=function(t,f){ if(typeof f!=='function'&&!(f&&typeof f.handleEvent==='function')) return;\n"
    "  var a=(this._L[t]=this._L[t]||[]); if(a.indexOf(f)<0) a.push(f); };\n"
    "XETarget.prototype.removeEventListener=function(t,f){ var a=this._L[t]; if(!a) return; var i=a.indexOf(f); if(i>=0) a.splice(i,1); };\n"
    "XETarget.prototype.dispatchEvent=function(e){ var t=e.type, h=this['on'+t];\n"
    "  __G.__evSet(e,{target:this,currentTarget:this,trusted:true});\n"
    "  if(typeof h==='function'){ try{ h.call(this,e); }catch(x){} }\n"
    "  var a=(this._L[t]||[]).slice();\n"
    "  for(var i=0;i<a.length;i++){ try{ typeof a[i]==='function'?a[i].call(this,e):a[i].handleEvent(e); }catch(x){} }\n"
    "  return true; };\n"
    "function pev(type,loaded,total){ var e; try{ e=new ProgressEvent(type,{lengthComputable:total>0,loaded:loaded,total:total}); }\n"
    "  catch(x){ try{ e=new Event(type); }catch(y){ e={type:type}; } e.lengthComputable=total>0; e.loaded=loaded; e.total=total; } return e; }\n"
    "function XUpload(){ XETarget.call(this); }\n"
    "XUpload.prototype=Object.create(XETarget.prototype); XUpload.prototype.constructor=XUpload;\n"
    "function XHR(){ XETarget.call(this); this.readyState=0;this.status=0;this.statusText='';this.responseText='';\n"
    "  this.response='';this.responseType='';this.responseURL='';this.responseXML=null;this.withCredentials=false;this.timeout=0;\n"
    "  this.upload=new XUpload();\n"
    "  this.onreadystatechange=null;this.onload=null;this.onerror=null;this.onloadend=null;this.onloadstart=null;\n"
    "  this.onprogress=null;this.onabort=null;this.ontimeout=null;\n"
    "  this._m='GET';this._u='';this._h='';this._rh={};this._async=true;this._sent=false;this._done=false;this._gen=0; }\n"
    "XHR.prototype=Object.create(XETarget.prototype); XHR.prototype.constructor=XHR;\n"
    "XHR.UNSENT=0;XHR.OPENED=1;XHR.HEADERS_RECEIVED=2;XHR.LOADING=3;XHR.DONE=4;\n"
    "XHR.prototype.UNSENT=0;XHR.prototype.OPENED=1;XHR.prototype.HEADERS_RECEIVED=2;XHR.prototype.LOADING=3;XHR.prototype.DONE=4;\n"
    "function xstate(x,n){ x.readyState=n; x.dispatchEvent(pev('readystatechange',0,0)); }\n"
    "/* A request URL is parsed against the document's base URL (XHR 3.5, Fetch 5.4): the parent resolves\n"
    " * against the TOP page, which is the wrong site for a cross-origin frame. Unparsable: kept as is, and\n"
    " * the parent refuses it. */\n"
    "function absUrl(u){ u=String(u==null?'':u); try{ var d=__G.document, b=(d&&d.baseURI)||(__G.location&&__G.location.href);\n"
    "  return b?new URL(u,String(b)).href:u; }catch(e){ return u; } }\n"
    "XHR.prototype.open=function(m,u,a){ this._m=String(m||'GET').toUpperCase(); this._u=absUrl(u);\n"
    "  this._async=(a===undefined)?true:!!a; this._rh={}; this._sent=false; this._done=false; this._gen++;\n"
    "  this.status=0; this.statusText=''; this.responseText=''; this.response=''; this._h='';\n"
    "  this.responseURL=this._u; xstate(this,1); };\n"
    "/* Request headers the page sets: repeated names combine with \", \" (XHR spec); the trusted parent\n"
    " * filters the block (identity/framing headers are never forwarded). */\n"
    "XHR.prototype.setRequestHeader=function(k,v){ if(this.readyState!==1||this._sent){ var e=new Error(\"Failed to execute 'setRequestHeader' on 'XMLHttpRequest': The object's state must be OPENED.\");\n"
    "    e.name='InvalidStateError'; throw e; }\n"
    "  k=String(k); v=String(v); var l=k.toLowerCase(); var o=this._rh;\n"
    "  if(Object.prototype.hasOwnProperty.call(o,l)) o[l][1]+=', '+v; else o[l]=[k,v]; };\n"
    "XHR.prototype.getAllResponseHeaders=function(){ if(this.readyState<2) return ''; var out='';\n"
    "  hdrPairs(this._h).forEach(function(p){ out+=p[0].toLowerCase()+': '+p[1]+'\\r\\n'; }); return out; };\n"
    "XHR.prototype.getResponseHeader=function(k){ if(this.readyState<2) return null; k=String(k).toLowerCase(); var v=null;\n"
    "  hdrPairs(this._h).forEach(function(p){ if(p[0].toLowerCase()===k) v=(v===null?'':v+', ')+p[1]; }); return v; };\n"
    "XHR.prototype.overrideMimeType=function(){};\n"
    "XHR.prototype.abort=function(){ if(this._sent&&this._ev){ this._gen++; this._ev=false; this.status=0;\n"
    "    this.responseText=''; this.response=''; this.readyState=4; this.dispatchEvent(pev('readystatechange',0,0));\n"
    "    this.dispatchEvent(pev('abort',0,0)); this.upload.dispatchEvent(pev('abort',0,0));\n"
    "    this.dispatchEvent(pev('loadend',0,0)); }\n"
    "  this._sent=false; this.readyState=0; };\n"
    "/* A SYNC request (or a host without the deferred hook) settles inside send(); only its EVENTS are\n"
    " * deferred. A deferred one stays OPENED until the host hands the batch back, then settles and fires\n"
    " * its events at once. */\n"
    "XHR.prototype.send=function(b){ if(this.readyState!==1||this._sent){ var ie=new Error(\"Failed to execute 'send' on 'XMLHttpRequest': The object's state must be OPENED.\");\n"
    "    ie.name='InvalidStateError'; throw ie; }\n"
    "  var self=this, gen=++this._gen, hs='', o=this._rh; this._sent=true; this._done=false;\n"
    "  for(var k in o) hs+=o[k][0]+': '+o[k][1]+'\\n';\n"
    "  var bi=(b==null||this._m==='GET'||this._m==='HEAD')?['','']:bodyInit(b), body=bi[0];\n"
    "  if(bi[1]&&!o['content-type']) hs+='Content-Type: '+bi[1]+'\\n';\n"
    "  var finish=function(r,inline){\n"
    "  var ok=!!r&&(r.status|0)!==0, n=0;\n"
    "  if(ok){ self.status=r.status|0; self.statusText=STATUS_TEXT[self.status]||'';\n"
    "    var hdrs=r.headers||''; if(r.contentType&&!/^content-type:/im.test(hdrs)) hdrs='content-type: '+r.contentType+'\\n'+hdrs;\n"
    "    self._h=hdrs; self.responseText=r.body||''; n=self.responseText.length;\n"
    "    var rt=self.responseType;\n"
    "    if(rt==='arraybuffer'){\n"
    "      if(r.bodyRaw&&r.bodyRaw.buffer&&r.bodyRaw.buffer!==r.bodyRaw){ try{self.response=r.bodyRaw.buffer;}catch(e){self.response=r.bodyRaw;} }\n"
    "      else{ self.response=r.bodyRaw; }\n"
    "    }else if(rt==='json'){ try{ self.response=JSON.parse(self.responseText); }catch(e){ self.response=null; } }\n"
    "    else if(rt==='blob'){ try{ self.response=new Blob([r.bodyRaw||self.responseText],{type:r.contentType||''}); }catch(e){ self.response=null; } }\n"
    "    else if(rt==='document'){ try{ self.response=new DOMParser().parseFromString(self.responseText,'text/html'); self.responseXML=self.response; }catch(e){ self.response=null; } }\n"
    "    else{ self.response=self.responseText; } }\n"
    "  else{ self.status=0; self.statusText=''; }\n"
    "  self.readyState=4; self._done=true; self._ev=true;\n"
    "  var fire=function(){ if(gen!==self._gen) return; self._ev=false;\n"
    "    self.dispatchEvent(pev('loadstart',0,0));\n"
    "    if(body!==''){ self.upload.dispatchEvent(pev('loadstart',0,body.length)); self.upload.dispatchEvent(pev('progress',body.length,body.length));\n"
    "      self.upload.dispatchEvent(pev('load',body.length,body.length)); self.upload.dispatchEvent(pev('loadend',body.length,body.length)); }\n"
    "    if(!ok){ self.readyState=4; self.dispatchEvent(pev('readystatechange',0,0));\n"
    "      self.dispatchEvent(pev('error',0,0)); self.dispatchEvent(pev('loadend',0,0)); return; }\n"
    "    self.readyState=2; self.dispatchEvent(pev('readystatechange',0,0));\n"
    "    self.readyState=3; self.dispatchEvent(pev('readystatechange',0,0)); self.dispatchEvent(pev('progress',n,n));\n"
    "    self.readyState=4; self.dispatchEvent(pev('readystatechange',0,0));\n"
    "    self.dispatchEvent(pev('load',n,n)); self.dispatchEvent(pev('loadend',n,n)); };\n"
    "  if(!inline&&self._async&&typeof __G.setTimeout==='function') __G.__later(fire,0); else fire(); };\n"
    "  if(this._async&&HAS_ASYNC){ this._ev=true;\n"
    "    HFA(this._m,this._u,body,hs,function(r){ if(gen!==self._gen) return; finish(r,true); },'xhr'); return; }\n"
    "  var r; try{ r=HF(this._m,this._u,body,hs,'xhr'); }catch(e){ r=null; }\n"
    "  finish(r,false); };\n"
    "Object.defineProperty(__G,'XMLHttpRequest',{configurable:true,writable:true,value:XHR});\n"
    "Object.defineProperty(__G,'XMLHttpRequestEventTarget',{configurable:true,writable:true,value:XETarget});\n"
    "Object.defineProperty(__G,'XMLHttpRequestUpload',{configurable:true,writable:true,value:XUpload});\n"
    /* Fetch Standard classes over the same gated host call. Request/Response are
     * data containers; only fetch() reaches HF (and so the parent's full policy). */
    "function bodyText(b){ if(b==null) return '';"
    "  if(typeof b==='string') return b;"
    "  if(typeof URLSearchParams!=='undefined'&&b instanceof URLSearchParams) return b.toString();"
    "  if(typeof Blob!=='undefined'&&b instanceof Blob) return new TextDecoder().decode(b.__b);"
    "  if(b instanceof ArrayBuffer) return new TextDecoder().decode(new Uint8Array(b));"
    "  if(ArrayBuffer.isView(b)) return new TextDecoder().decode(new Uint8Array(b.buffer,b.byteOffset,b.byteLength));"
    "  if(typeof FormData!=='undefined'&&b instanceof FormData){ var q=new URLSearchParams();"
    "    b.forEach(function(v,k){ q.append(k,String(v)); }); return q.toString(); }"
    "  return String(b); }"
    /* Fetch 2.2.5: the wire form of a body ([bytes or text, its default content type]). */
    "function bodyInit(b){ var T='application/x-www-form-urlencoded;charset=UTF-8';"
    "  if(b==null) return ['','']; if(typeof b==='string') return [b,'text/plain;charset=UTF-8'];"
    "  if(typeof URLSearchParams!=='undefined'&&b instanceof URLSearchParams) return [b.toString(),T];"
    "  if(typeof Blob!=='undefined'&&b instanceof Blob) return [new Uint8Array(b.__b),b.type||''];"
    "  if(b instanceof ArrayBuffer) return [new Uint8Array(b),''];"
    "  if(ArrayBuffer.isView(b)) return [new Uint8Array(b.buffer,b.byteOffset,b.byteLength),''];"
    "  if(typeof FormData!=='undefined'&&b instanceof FormData) return multipart(b);"
    "  return [String(b),'text/plain;charset=UTF-8']; }"
    "function multipart(fd){ var bd='----geckoformboundary', i, parts=[];"
    "  var r=__G.crypto&&__G.crypto.getRandomValues?__G.crypto.getRandomValues(new Uint8Array(16)):[];"
    "  for(i=0;i<r.length;i++) bd+=('0'+r[i].toString(16)).slice(-2);"
    "  function q(s){ return String(s).replace(/\\r\\n|\\r|\\n/g,'%0D%0A').replace(/\"/g,'%22'); }"
    "  fd._e.forEach(function(e){ var v=e[1], f=typeof Blob!=='undefined'&&v instanceof Blob;"
    "    parts.push('--'+bd+'\\r\\nContent-Disposition: form-data; name=\"'+q(e[0])+'\"'"
    "      +(f?'; filename=\"'+q(v.name)+'\"\\r\\nContent-Type: '+(v.type||'application/octet-stream'):'')+'\\r\\n\\r\\n');"
    "    parts.push(f?v:String(v).replace(/\\r\\n|\\r|\\n/g,'\\r\\n'),'\\r\\n'); });"
    "  parts.push('--'+bd+'--\\r\\n'); return [new Blob(parts).__b,'multipart/form-data; boundary='+bd]; }"
    "Object.defineProperty(__G,'__multipart',{configurable:true,writable:true,enumerable:false,value:multipart});"
    "function Request(input,init){ init=init||{}; var src=(input instanceof Request)?input:null;"
    "  this.url=src?src.url:absUrl(input&&input.href!==undefined?input.href:input);"
    "  this.method=String(init.method||(src?src.method:'GET')).toUpperCase();"
    "  this.headers=new Headers(init.headers||(src?src.headers:undefined));"
    "  this._body=init.body!==undefined?init.body:(src?src._body:null);"
    "  this.signal=init.signal||(src?src.signal:null)||null; this.credentials=init.credentials||'same-origin';"
    "  this.mode=init.mode||'cors'; this.cache=init.cache||'default'; this.redirect=init.redirect||'follow';"
    "  var rp=init.referrerPolicy!==undefined?String(init.referrerPolicy):(src?src.referrerPolicy:'');"
    "  if(rp!==''&&RPS.indexOf(rp)<0) throw new TypeError(\"Request constructor: '\"+rp+\"' (value of 'referrerPolicy' member of RequestInit) is not a valid value for enumeration ReferrerPolicy.\");"
    "  this.referrerPolicy=rp; this.referrer=init.referrer!==undefined?(String(init.referrer)===''?'':'about:client'):(src?src.referrer:'about:client');"
    "  this.integrity=init.integrity!==undefined?String(init.integrity):(src?src.integrity:''); this.keepalive=!!init.keepalive;"
    "  if(init.body!==undefined&&init.body!==null){ if(this.method==='GET'||this.method==='HEAD') throw new TypeError('Request constructor: Request with GET/HEAD method cannot have body.'); defType(this); } }"
    "function Response(body,init){ init=init||{}; this.status=init.status===undefined?200:(init.status|0);"
    "  this.statusText=String(init.statusText||''); this.ok=this.status>=200&&this.status<300;"
    "  this.headers=(init.headers instanceof Headers)?init.headers:new Headers(init.headers);"
    "  this.url=init.url||''; this.redirected=false; this.type=init.type||'default';"
    "  this._raw=init.raw||null; this._body=body===undefined?null:body; if(!init.raw&&init.type===undefined) defType(this); }"
    /* The Body mixin (Fetch 5.3): one read, bytes kept as bytes, a stream drained on demand. */
    "var USED=new WeakSet(), RS=function(b){ return typeof ReadableStream==='function'&&b instanceof ReadableStream; };"
    "function drain(st){ var rd=st.getReader(), l=[], n=0; return (function next(){ return rd.read().then(function(r){"
    "  if(r.done){ var u=new Uint8Array(n), at=0; l.forEach(function(c){ u.set(c,at); at+=c.length; }); return u; }"
    "  if(!(r.value instanceof Uint8Array)) throw new TypeError('Response body stream chunk is not a Uint8Array');"
    "  l.push(r.value); n+=r.value.length; return next(); }); })(); }"
    "function bodyBytes(o){ if(RS(o._body)) return drain(o._body); if(o._raw) return Promise.resolve(new Uint8Array(o._raw));"
    "  var b=bodyInit(o._body)[0]; return Promise.resolve(typeof b==='string'?new TextEncoder().encode(b):b); }"
    "function used(o){ return USED.has(o)||(RS(o.__bs)&&o.__bs.locked)||(RS(o._body)&&o._body.locked); }"
    "function take(o){ if(used(o)) return Promise.reject(new TypeError('Body has already been consumed.'));"
    "  if(o._body!==null||o._raw) USED.add(o); return bodyBytes(o); }"
    "function formOf(u,t){ var s, fd=new FormData(), m=/^multipart\\/form-data\\b.*?boundary=(?:\"([^\"]+)\"|([^;\\s]+))/i.exec(t);"
    "  if(/^application\\/x-www-form-urlencoded\\b/i.test(t)){ new URLSearchParams(new TextDecoder().decode(u)).forEach(function(v,k){ fd.append(k,v); }); return fd; }"
    "  if(!m) throw new TypeError('Response.formData: Can\\'t decode body');"
    "  s=''; for(var i=0;i<u.length;i+=8192) s+=String.fromCharCode.apply(null,u.subarray(i,i+8192));"
    "  var utf=function(x){ return new TextDecoder().decode(Uint8Array.from(x,function(c){ return c.charCodeAt(0); })); };"
    "  s.split('--'+(m[1]||m[2])).slice(1,-1).forEach(function(part){ var e=part.indexOf('\\r\\n\\r\\n'); if(e<0) return;"
    "    var h=part.slice(0,e), v=part.slice(e+4,-2), n=/;\\s*name=\"([^\"]*)\"/i.exec(h), f=/;\\s*filename=\"([^\"]*)\"/i.exec(h), c=/^content-type:\\s*(.*)$/im.exec(h);"
    "    if(!n) return; if(f) fd.append(utf(n[1]),new File([Uint8Array.from(v,function(x){ return x.charCodeAt(0); })],utf(f[1]),{type:c?c[1].trim():'text/plain'}));"
    "    else fd.append(utf(n[1]),utf(v)); }); return fd; }"
    "function mixBody(P){ var M={"
    "  text:function(){ return take(this).then(function(u){ return new TextDecoder().decode(u); }); },"
    "  json:function(){ return this.text().then(JSON.parse); },"
    "  arrayBuffer:function(){ return take(this).then(function(u){ return u.byteOffset===0&&u.byteLength===u.buffer.byteLength?u.buffer:u.slice().buffer; }); },"
    "  bytes:function(){ return take(this); },"
    "  blob:function(){ var t=this.headers.get('content-type')||''; return take(this).then(function(u){ return new Blob([u],{type:t}); }); },"
    "  formData:function(){ var t=this.headers.get('content-type')||''; return take(this).then(function(u){ return formOf(u,t); }); } };"
    "  Object.keys(M).forEach(function(k){ P[k]=M[k]; });"
    "  Object.defineProperty(P,'bodyUsed',{configurable:true,enumerable:true,get:function(){ return USED.has(this); }}); }"
    "function defType(o){ if(o._body===null||o._body===undefined||RS(o._body)||o.headers.has('content-type')) return; var t=bodyInit(o._body);"
    "  if(typeof FormData==='function'&&o._body instanceof FormData) o._body=new Blob([t[0]]);"   /* one boundary */
    "  if(t[1]) o.headers.set('content-type',t[1]); }"
    /* Both copies of a streamed body stay readable. */
    "function copyBody(o){ if(used(o)) throw new TypeError('Body has already been consumed.'); if(!RS(o._body)) return o._body;"
    "  var two=o._body.tee(); o._body=two[0]; if(o.__bs) Object.defineProperty(o,'__bs',{value:undefined,writable:true,configurable:true}); return two[1]; }"
    "mixBody(Request.prototype); mixBody(Response.prototype);"
    "Request.prototype.clone=function(){ var b=copyBody(this), r=new Request(this); r._body=b; return r; };"
    "Response.prototype.clone=function(){ return new Response(copyBody(this),{status:this.status,statusText:this.statusText,"
    "  headers:new Headers(this.headers),url:this.url,type:this.type,raw:this._raw}); };"
    "Response.error=function(){ return new Response(null,{status:0,type:'error'}); };"
    "Response.json=function(d,init){ init=init||{}; var h=new Headers(init.headers); h.set('content-type','application/json');"
    "  return new Response(JSON.stringify(d),{status:init.status,statusText:init.statusText,headers:h}); };"
    "Response.redirect=function(u,st){ var h=new Headers(); h.set('location',String(u));"
    "  return new Response(null,{status:st||302,headers:h}); };"
    "__G.Request=Request; __G.Response=Response;"
    "if(typeof __G.__streamBody==='function') { __G.__streamBody(Response); __G.__streamBody(Request); }"
    "function mkResponse(r,rq){ var st=r.status|0; var h=new Headers(); if(r.contentType) h.set('content-type',r.contentType);"
    "  String(r.headers||'').split('\\n').forEach(function(l){ var p=l.indexOf(':'); if(p>0){ var k=l.slice(0,p).trim(), v=l.slice(p+1).trim();"
    "    if(k.toLowerCase()==='content-type') return; try{ h.append(k,v); }catch(e){} } });"
    "  return new Response(r.body||'',{status:st,headers:h,url:rq.url,type:'basic',raw:r.bodyRaw||null}); }"
    "__G.fetch=function(input,opt){ var rq; try{ rq=new Request(input,opt); }catch(e){ return Promise.reject(e); }"
    "  if(rq.signal&&rq.signal.aborted) return Promise.reject(rq.signal.reason);"
    "  if(RS(rq._body)) return drain(rq._body).then(function(u){ rq._body=u; return send(rq); }); return send(rq); };"
    "function send(rq){ var as=(rq.mode==='no-cors'?'beacon':'fetch')+(rq.referrer===''?'~1':rpCode(rq.referrerPolicy));"
    "  var hs=''; try{ rq.headers.forEach(function(v,k){ hs+=k+': '+v+'\\n'; }); }catch(e){}"
    "  var bi=(rq.method==='GET'||rq.method==='HEAD')?['','']:bodyInit(rq._body);"
    "  if(bi[1]&&!rq.headers.has('content-type')) hs+='content-type: '+bi[1]+'\\n';"
    "  if(HAS_ASYNC) return new Promise(function(res,rej){"
    "    if(rq.signal) __G.__evOnAbort({signal:rq.signal},function(){ rej(rq.signal.reason); });"
    "    HFA(rq.method,rq.url,bi[0],hs,function(r){ if(!r||(r.status|0)===0) return rej(new TypeError('Failed to fetch'));"
    "      if(!__G.__intact(rq.integrity,r.bodyRaw||'',rq.url)) return rej(new TypeError('Failed to fetch'));"
    "      res(mkResponse(r,rq)); },as); });"
    "  var r; try{ r=HF(rq.method,rq.url,bi[0],hs,as); }catch(e){ r=null; }"
    "  if(!r||(r.status|0)===0||!__G.__intact(rq.integrity,r.bodyRaw||'',rq.url)) return Promise.reject(new TypeError('Failed to fetch'));"
    "  if(rq.signal&&rq.signal.aborted) return Promise.reject(rq.signal.reason);"
    "  return Promise.resolve(mkResponse(r,rq)); };"
    /* The host's own loads (<img>, <video>, <script>, Worker): not the page's fetch(), which the page
     * may have replaced, and each with its own destination. __netGet(dest, url, cb) -> cb(reply|null);
     * without cb it answers at once. */
    "Object.defineProperty(__G,'__netGet',{configurable:true,writable:true,enumerable:false,value:function(d,u,cb){"
    "  if(cb&&HAS_ASYNC){ HFA('GET',u,'','',cb,d); return null; }"
    "  var r=null; try{ r=HF('GET',u,'','',d); }catch(e){}"
    "  if(r&&(r.status|0)===0) r=null; if(cb){ __G.__later(function(){ cb(r); },0); return null; } return r; }});"
    /* navigator.sendBeacon: a queued POST over the same gated call, sent after the
     * current task (the page never waits on it); the parent applies the full policy
     * (hostblock included), so a tracker beacon is refused there, not here. */
    "if(typeof __G.navigator==='object'&&__G.navigator!==null){"
    "  var beacons=[];"
    "  var sendB=function(u,data){ var url=String(u==null?'':u); if(!/^https:[/][/]/i.test(url)&&!/^[/.]/.test(url)) return false;"
    "    if(beacons.length>=64) return false;"
    "    var bi=bodyInit(data); beacons.push([url,bi[0],bi[1]?'Content-Type: '+bi[1]+'\\n':'']);"
    "    if(beacons.length===1) __G.__later(function(){ var q=beacons.splice(0);"
    "      q.forEach(function(b){ try{ if(HAS_ASYNC) HFA('POST',b[0],b[1],b[2],function(){},'beacon'); else HF('POST',b[0],b[1],b[2],'beacon'); }catch(e){} }); },0);"
    "    return true; };"
    /* navigator has no own properties (spec/js_native.md): the method goes on its own
     * prototype -- the future Navigator.prototype -- never on Object.prototype */
    "  var nav=__G.navigator, tgt=Object.getPrototypeOf(nav); if(tgt===Object.prototype) tgt=nav;"
    /* An ACCESSOR with a setter, not a data property: analytics code patches the method with
     * `navigator.sendBeacon = fn`, and a write to an inherited data property would create an
     * own property on navigator. The setter keeps the override in a closure -- no own key
     * appears. */
    "  if(tgt&&tgt!==Object.prototype&&Object.isExtensible(tgt)){"
    "    var cur=sendB;"
    "    Object.defineProperty(tgt,'sendBeacon',{configurable:true,enumerable:true,"
    "      get:function(){return cur;},set:function(v){cur=v;}}); } }"
    "try{delete __G.__hostFetch;}catch(e){}"
    "})();";

jd_status jd_install_xhr(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx) {
    return jd_install_xhr_ex(ctx, fn, fetch_ctx, NULL, NULL);
}

jd_status jd_net_deliver(js_context *ctx, int pos, int rc, int status, const char *body, size_t len,
                         const char *ctype, const char *hdrs, int ms) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    if (pos < 0) return JD_ERR_INTERNAL;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    JSValue global = JS_GetGlobalObject(jsctx);
    JSValue f = JS_GetPropertyStr(jsctx, global, "__netDeliver");
    jd_status st = JD_ERR_INTERNAL;
    if (JS_IsFunction(jsctx, f)) {
        JSValue arg = jd_reply_object(jsctx, rc, status, body, len, ctype, hdrs);
        if (!JS_IsException(arg)) JS_SetPropertyStr(jsctx, arg, "ms", JS_NewInt32(jsctx, ms < 0 ? 0 : ms));
        if (!JS_IsException(arg)) JS_SetPropertyStr(jsctx, arg, "pos", JS_NewInt32(jsctx, pos));
        JSValue r = JS_Call(jsctx, f, JS_UNDEFINED, 1, &arg);
        JS_FreeValue(jsctx, arg);
        if (!JS_IsException(r)) st = JD_OK; else JS_FreeValue(jsctx, JS_GetException(jsctx));
        JS_FreeValue(jsctx, r);
    }
    JS_FreeValue(jsctx, f);
    JS_FreeValue(jsctx, global);
    return st;
}

jd_status jd_install_xhr_ex(js_context *ctx, jd_fetch_fn fn, void *fetch_ctx,
                            jd_fetch_async_fn afn, void *afetch_ctx) {
    if (ctx == NULL || fn == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;

    if (jd_install_intact(jsctx) != 0) return JD_ERR_INTERNAL;
    JSValue data[4];
    jd_pack_ptr(jsctx, &data[0], (const void *)fn);
    jd_pack_ptr(jsctx, &data[2], (const void *)fetch_ctx);
    JSValue hf = JS_NewCFunctionData(jsctx, m_host_fetch, 3, 0, 4, data);
    for (int i = 0; i < 4; ++i) JS_FreeValue(jsctx, data[i]);
    if (JS_IsException(hf)) return JD_ERR_OOM;

    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) { JS_FreeValue(jsctx, hf); return JD_ERR_OOM; }
    JS_SetPropertyStr(jsctx, global, "__hostFetch", hf); /* consumes hf */
    if (afn != NULL) {
        JSValue ad[4];
        jd_pack_ptr(jsctx, &ad[0], (const void *)afn);
        jd_pack_ptr(jsctx, &ad[2], (const void *)afetch_ctx);
        JSValue hfa = JS_NewCFunctionData(jsctx, m_host_fetch_async, 4, 0, 4, ad);
        for (int i = 0; i < 4; ++i) JS_FreeValue(jsctx, ad[i]);
        if (!JS_IsException(hfa)) JS_SetPropertyStr(jsctx, global, "__hostFetchAsync", hfa);
        else JS_FreeValue(jsctx, hfa);
    }
    JS_FreeValue(jsctx, global);

    JSValue r = jn_host_eval(jsctx, JD_XHR_SHIM, sizeof JD_XHR_SHIM - 1,
                        "<xhr-shim>");
    int ok = !JS_IsException(r);
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
