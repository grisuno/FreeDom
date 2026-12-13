/*
 * js_url -- the page's URL and URLSearchParams (spec/url_whatwg.md) over the pure url_whatwg.
 * The two natives are closure arguments of the shim: no page can reach them.
 */

#include "js_url.h"

#include <string.h>

#include "js_native_internal.h"
#include "url_whatwg.h"

/* URL Standard 5 and 6. State lives in WeakMaps: an instance has no own property. */
static const char JU_SHIM[] =
    "(function(parse,set){ var g=__G, HREF=0,SEARCH=8,ORIGIN=10;\n"
    "  function str(v){ v=typeof v==='string'?v:String(v); return v.isWellFormed()?v:v.toWellFormed(); }\n"
    /* application/x-www-form-urlencoded (URL Standard 5). */
    "  function dec(s){ s=s.replace(/\\+/g,' '); if(s.indexOf('%')<0) return s; try{ return decodeURIComponent(s); }catch(e){}\n"
    "    return s.replace(/(?:%[0-9a-fA-F]{2})+/g,function(r){ try{ return decodeURIComponent(r); }catch(x){\n"
    "      var b=r.split('%').slice(1).map(function(h){ return parseInt(h,16); }); return new g.TextDecoder().decode(new Uint8Array(b)); } }); }\n"
    "  function enc(s){ return encodeURIComponent(s).replace(/[!'()~]/g,function(c){ return '%'+c.charCodeAt(0).toString(16).toUpperCase(); }).replace(/%20/g,'+'); }\n"
    "  function pairs(q){ var o=[]; if(q) q.split('&').forEach(function(p){ if(p==='') return; var i=p.indexOf('='); o.push(i<0?[dec(p),'']:[dec(p.slice(0,i)),dec(p.slice(i+1))]); }); return o; }\n"
    "  var LS=new WeakMap(), OWN=new WeakMap(), UV=new WeakMap(), SP=new WeakMap();\n"
    "  function L(o){ var l=LS.get(o); if(!l) throw new TypeError(\"URLSearchParams method called on an object that does not implement interface URLSearchParams.\"); return l; }\n"
    "  function write(p,l){ LS.set(p,l); var u=OWN.get(p); if(u){ var n=set(UV.get(u)[HREF],SEARCH,ser(l)); if(n) UV.set(u,n); } }\n"
    "  function ser(l){ return l.map(function(p){ return enc(p[0])+'='+enc(p[1]); }).join('&'); }\n"
    "  function need(a,n,m){ if(a.length<n) throw new TypeError('URLSearchParams.'+m+': At least '+n+' argument'+(n>1?'s':'')+' required, but only '+a.length+' passed'); }\n"
    "  class URLSearchParams{\n"
    "    constructor(init=undefined){ var o=[];\n"
    "      if(init!==undefined&&init!==null&&(typeof init==='object'||typeof init==='function')){\n"
    "        if(typeof init[Symbol.iterator]==='function') for(var p of init){ var q=Array.from(p); if(q.length!==2) throw new TypeError('URLSearchParams constructor: Expected 2 items in pair but got '+q.length); o.push([str(q[0]),str(q[1])]); }\n"
    "        else Object.keys(init).forEach(function(k){ o.push([str(k),str(init[k])]); }); }\n"
    "      else if(init!==undefined){ var s=str(init); o=pairs(s.charAt(0)==='?'?s.slice(1):s); }\n"
    "      LS.set(this,o); }\n"
    "    get size(){ return L(this).length; }\n"
    "    append(k,v){ need(arguments,2,'append'); write(this,L(this).concat([[str(k),str(v)]])); }\n"
    "    delete(k,v){ need(arguments,1,'delete'); k=str(k); write(this,L(this).filter(function(p){ return !(p[0]===k&&(v===undefined||p[1]===str(v))); })); }\n"
    "    get(k){ need(arguments,1,'get'); k=str(k); for(var p of L(this)) if(p[0]===k) return p[1]; return null; }\n"
    "    getAll(k){ need(arguments,1,'getAll'); k=str(k); return L(this).filter(function(p){ return p[0]===k; }).map(function(p){ return p[1]; }); }\n"
    "    has(k,v){ need(arguments,1,'has'); k=str(k); return L(this).some(function(p){ return p[0]===k&&(v===undefined||p[1]===str(v)); }); }\n"
    "    set(k,v){ need(arguments,2,'set'); k=str(k); v=str(v); var done=false, o=[]; L(this).forEach(function(p){ if(p[0]!==k) o.push(p); else if(!done){ o.push([k,v]); done=true; } }); if(!done) o.push([k,v]); write(this,o); }\n"
    "    sort(){ write(this,L(this).slice().sort(function(a,b){ return a[0]<b[0]?-1:(a[0]>b[0]?1:0); })); }\n"
    "    forEach(cb,t){ for(var i=0;i<L(this).length;i++){ var p=L(this)[i]; cb.call(t,p[1],p[0],this); } }\n"
    "    keys(){ return iter(this,function(p){ return p[0]; }); }\n"
    "    values(){ return iter(this,function(p){ return p[1]; }); }\n"
    "    entries(){ return iter(this,function(p){ return [p[0],p[1]]; }); }\n"
    "    toString(){ return ser(L(this)); } }\n"
    /* Live iteration: the list is read again at every step, as the standard says. */
    "  var IP=Object.create(Object.getPrototypeOf(Object.getPrototypeOf([][Symbol.iterator]()))), IS=new WeakMap();\n"
    "  Object.defineProperty(IP,'next',{value:function next(){ var s=IS.get(this), l=L(s.o); return s.i<l.length?{value:s.f(l[s.i++]),done:false}:{value:undefined,done:true}; },writable:true,enumerable:true,configurable:true});\n"
    "  Object.defineProperty(IP,Symbol.toStringTag,{value:'URLSearchParams Iterator',configurable:true});\n"
    "  function iter(o,f){ L(o); var it=Object.create(IP); IS.set(it,{o:o,f:f,i:0}); return it; }\n"
    "  Object.defineProperty(URLSearchParams.prototype,Symbol.iterator,{value:URLSearchParams.prototype.entries,writable:true,configurable:true});\n"
    "  function V(o){ var v=UV.get(o); if(!v) throw new TypeError(\"'href' getter called on an object that does not implement interface URL.\"); return v; }\n"
    "  function bad(u){ return new TypeError('URL constructor: '+u+' is not a valid URL.'); }\n"
    "  class URL{\n"
    "    constructor(url,base=undefined){ if(!arguments.length) throw new TypeError('URL constructor: At least 1 argument required, but only 0 passed'); var v=parse(str(url),base===undefined?undefined:str(base)); if(!v) throw bad(str(url)); UV.set(this,v); }\n"
    "    get href(){ return V(this)[HREF]; }\n"
    "    set href(x){ x=str(x); var v=set(V(this)[HREF],HREF,x); if(!v) throw new TypeError('URL.href setter: '+x+' is not a valid URL.'); UV.set(this,v); resync(this); }\n"
    "    get origin(){ return V(this)[ORIGIN]; }\n"
    "    get searchParams(){ var p=SP.get(this); if(!p){ p=new URLSearchParams(V(this)[SEARCH]); SP.set(this,p); OWN.set(p,this); } return p; }\n"
    "    toString(){ return V(this)[HREF]; }\n"
    "    toJSON(){ return V(this)[HREF]; }\n"
    "    static canParse(url,base=undefined){ return !!parse(str(url),base===undefined?undefined:str(base)); }\n"
    "    static parse(url,base=undefined){ try{ return new URL(url,base); }catch(e){ return null; } } }\n"
    "  function resync(u){ var p=SP.get(u); if(p) LS.set(p,pairs(V(u)[SEARCH].slice(1))); }\n"
    "  ['protocol','username','password','host','hostname','port','pathname','search','hash'].forEach(function(k,i){ i++;\n"
    "    var d=Object.getOwnPropertyDescriptor({ get [k](){ return V(this)[i]; }, set [k](x){ var v=set(V(this)[HREF],i,str(x)); if(v) UV.set(this,v); if(i===SEARCH) resync(this); } },k);\n"
    "    d.enumerable=true; Object.defineProperty(URL.prototype,k,d); });\n"
    "  [[URL,'URL'],[URLSearchParams,'URLSearchParams']].forEach(function(c){ var P=c[0].prototype;\n"
    "    Object.getOwnPropertyNames(P).forEach(function(n){ if(n!=='constructor') Object.defineProperty(P,n,{enumerable:true}); });\n"
    "    Object.defineProperty(P,Symbol.toStringTag,{value:c[1],configurable:true});\n"
    "    Object.defineProperty(g,c[1],{value:c[0],writable:true,configurable:true,enumerable:false}); });\n"
    "})\n";

/* The components as an array in uw_part order, or null for an invalid URL. Frees `u`. */
static JSValue parts(JSContext *ctx, uw_status st, uw_url *u) {
    if (st == UW_ERR_NOMEM) return JS_ThrowOutOfMemory(ctx);
    if (st != UW_OK) return JS_NULL;
    JSValue a = JS_NewArray(ctx);
    for (uint32_t i = 0; i < UW_N && !JS_IsException(a); ++i)
        if (JS_SetPropertyUint32(ctx, a, i, JS_NewStringLen(ctx, u->part[i].s, u->part[i].n)) < 0) {
            JS_FreeValue(ctx, a);
            a = JS_EXCEPTION;
        }
    uw_free(u);
    return a;
}

static JSValue ju_parse(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    if (argc < 1) return JS_NULL;
    size_t n = 0, bn = 0;
    const char *s = JS_ToCStringLen(ctx, &n, argv[0]), *b = NULL;
    if (s == NULL) return JS_EXCEPTION;
    if (argc > 1 && !JS_IsUndefined(argv[1])) {
        b = JS_ToCStringLen(ctx, &bn, argv[1]);
        if (b == NULL) { JS_FreeCString(ctx, s); return JS_EXCEPTION; }
    }
    uw_url u;
    uw_status st = uw_parse(s, n, b, bn, &u);
    JS_FreeCString(ctx, s);
    if (b != NULL) JS_FreeCString(ctx, b);
    return parts(ctx, st, &u);
}

/* set(href, part, value): the components after the setter, or null when it fails. */
static JSValue ju_set(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    int32_t part = -1;
    if (argc < 3 || JS_ToInt32(ctx, &part, argv[1]) != 0) return JS_NULL;
    if (part < 0 || part >= UW_ORIGIN) return JS_NULL;
    size_t n = 0, vn = 0;
    const char *h = JS_ToCStringLen(ctx, &n, argv[0]);
    if (h == NULL) return JS_EXCEPTION;
    const char *v = JS_ToCStringLen(ctx, &vn, argv[2]);
    if (v == NULL) { JS_FreeCString(ctx, h); return JS_EXCEPTION; }
    uw_url u;
    uw_status st = uw_parse(h, n, NULL, 0, &u);
    if (st == UW_OK) {
        st = uw_set(&u, (uw_part)part, v, vn);
        if (st != UW_OK) uw_free(&u);
    }
    JS_FreeCString(ctx, h);
    JS_FreeCString(ctx, v);
    return parts(ctx, st, &u);
}

int ju_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue f = jn_host_eval(ctx, JU_SHIM, sizeof JU_SHIM - 1, "<url-shim>");
    JSValue args[2] = { JS_NewCFunction(ctx, ju_parse, "parse", 2), JS_NewCFunction(ctx, ju_set, "set", 3) };
    JSValue r = JS_IsException(f) ? JS_EXCEPTION : JS_Call(ctx, f, JS_UNDEFINED, 2, (JSValueConst *)args);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    JS_FreeValue(ctx, args[0]);
    JS_FreeValue(ctx, args[1]);
    JS_FreeValue(ctx, f);
    return ok ? 0 : -1;
}
