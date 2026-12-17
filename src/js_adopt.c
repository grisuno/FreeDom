/*
 * js_adopt -- see include/js_adopt.h and spec/js_adopt.md.
 */
#include "js_adopt.h"

#include <stdlib.h>
#include <string.h>

#include "js_native_internal.h"

/* State lives in a WeakMap keyed by the sheet, never on it. A sheet's text is its rule list
 * joined; every mutation bumps its version, and the composed text is rebuilt only when the
 * signature (list membership, sheet identities and versions) moved. */
static const char JAD_SHIM[] =
    "(function(){ var g=__G, d=g.document, Old=g.CSSStyleSheet; if(!d||typeof Old!=='function') return;\n"
    "  var P=Old.prototype, S=new WeakMap(), nid=0, LISTS=new WeakMap();\n"
    "  function dex(m,n){ return (typeof g.DOMException==='function')?new g.DOMException(m,n):Object.assign(new Error(m),{name:n}); }\n"
    "  function me(o,m){ var s=S.get(o); if(!s) throw new TypeError(\"'\"+m+\"' called on an object that does not implement interface CSSStyleSheet.\"); return s; }\n"
    "  function split(t){ var out=[], dep=0, st=0, q=null, i, c, n=t.length;\n"
    "    for(i=0;i<n;i++){ c=t.charAt(i);\n"
    "      if(q){ if(c==='\\\\') i++; else if(c===q) q=null; continue; }\n"
    "      if(c==='/'&&t.charAt(i+1)==='*'){ var e=t.indexOf('*/',i+2); i=(e<0)?n:e+1; continue; }\n"
    "      if(c==='\"'||c===\"'\"){ q=c; continue; }\n"
    "      if(c==='{') dep++;\n"
    "      else if(c==='}'){ if(dep>0) dep--; if(dep===0){ out.push(t.slice(st,i+1).trim()); st=i+1; } }\n"
    "      else if(c===';'&&dep===0){ out.push(t.slice(st,i+1).trim()); st=i+1; } }\n"
    "    var tail=t.slice(st).trim(); if(tail) out.push(tail);\n"
    "    return out.filter(function(r){ return r&&r!==';'; }); }\n"
    "  function noImport(l){ return l.filter(function(r){ return !/^@import\\b/i.test(r); }); }\n"
    "  function ruleObj(sh,t){ var b=t.indexOf('{'), pre=(b<0?t:t.slice(0,b)).trim(), body=b<0?'':t.slice(b+1,t.lastIndexOf('}'));\n"
    "    var at=pre.charAt(0)==='@', o={cssText:t,parentStyleSheet:sh,parentRule:null,type:at?(/^@media/i.test(pre)?4:(/^@font-face/i.test(pre)?5:(/^@keyframes/i.test(pre)?7:0))):1};\n"
    "    if(!at){ o.selectorText=pre; o.style={cssText:body.trim(),\n"
    "      getPropertyValue:function(p){ var m=new RegExp('(?:^|;)\\\\s*'+String(p).replace(/[-\\/\\\\^$*+?.()|[\\]{}]/g,'\\\\$&')+'\\\\s*:\\\\s*([^;]*)','i').exec(body); return m?m[1].trim():''; }}; }\n"
    "    else { o.conditionText=pre.replace(/^@[\\w-]+\\s*/,''); }\n"
    "    return o; }\n"
    "  function CSSStyleSheet(options){\n"
    "    if(new.target===undefined) throw new TypeError(\"CSSStyleSheet constructor: 'new' is required\");\n"
    "    var proto=new.target.prototype; var o=Object.create((proto&&typeof proto==='object')?proto:P);\n"
    "    var m=options&&options.media; m=(m===undefined||m===null)?'':(typeof m==='string'?m:String(m.mediaText||m));\n"
    "    S.set(o,{rules:[],v:0,id:++nid,media:m,disabled:!!(options&&options.disabled)}); return o; }\n"
    "  CSSStyleSheet.prototype=P;\n"
    "  Object.defineProperty(CSSStyleSheet,'length',{value:0,configurable:true});\n"
    "  try{ Object.setPrototypeOf(CSSStyleSheet,Object.getPrototypeOf(Old)); }catch(e){}\n"
    "  Object.defineProperty(P,'constructor',{value:CSSStyleSheet,writable:true,configurable:true,enumerable:false});\n"
    "  Object.defineProperty(g,'CSSStyleSheet',{value:CSSStyleSheet,writable:true,configurable:true,enumerable:false});\n"
    "  function meth(n,f){ Object.defineProperty(P,n,{value:f,writable:true,configurable:true,enumerable:true}); }\n"
    "  function acc(n,get,set){ Object.defineProperty(P,n,{get:get,set:set,configurable:true,enumerable:true}); }\n"
    "  meth('replaceSync',function replaceSync(t){ var s=me(this,'replaceSync'); s.rules=noImport(split(String(t))); s.v++; });\n"
    "  meth('replace',function replace(t){ try{ var s=me(this,'replace'); s.rules=noImport(split(String(t))); s.v++; return Promise.resolve(this); }catch(e){ return Promise.reject(e); } });\n"
    "  meth('insertRule',function insertRule(r,i){ var s=me(this,'insertRule'); i=(i===undefined)?0:(i>>>0);\n"
    "    if(i>s.rules.length) throw dex('CSSStyleSheet.insertRule: Index is out of range','IndexSizeError');\n"
    "    var l=split(String(r)); if(l.length!==1||/^@import\\b/i.test(l[0])) throw dex('CSSStyleSheet.insertRule: An invalid or illegal string was specified','SyntaxError');\n"
    "    s.rules.splice(i,0,l[0]); s.v++; return i; });\n"
    "  meth('deleteRule',function deleteRule(i){ var s=me(this,'deleteRule'); i=i>>>0;\n"
    "    if(i>=s.rules.length) throw dex('CSSStyleSheet.deleteRule: Index is out of range','IndexSizeError'); s.rules.splice(i,1); s.v++; });\n"
    "  meth('addRule',function addRule(sel,body,i){ this.insertRule(String(sel)+'{'+String(body===undefined?'':body)+'}',i===undefined?me(this,'addRule').rules.length:i); return -1; });\n"
    "  meth('removeRule',function removeRule(i){ this.deleteRule(i===undefined?0:i); });\n"
    "  function rules(){ var s=me(this,'cssRules'), sh=this, out=s.rules.map(function(t){ return ruleObj(sh,t); });\n"
    "    out.item=function(i){ return out[i>>>0]||null; }; return out; }\n"
    "  acc('cssRules',rules); acc('rules',rules);\n"
    "  acc('media',function(){ var s=me(this,'media'); return {mediaText:s.media,length:s.media?1:0,toString:function(){ return s.media; }}; });\n"
    "  acc('disabled',function(){ return me(this,'disabled').disabled; },function(v){ var s=me(this,'disabled'); s.disabled=!!v; s.v++; });\n"
    "  ['ownerNode','href','title','parentStyleSheet','ownerRule'].forEach(function(n){ acc(n,function(){ me(this,n); return null; }); });\n"
    "  acc('type',function(){ me(this,'type'); return 'text/css'; });\n"
    "  g.__sheetKey=function(o){ var s=S.get(o); return s?s.id:0; };\n"
    /* DocumentOrShadowRoot.adoptedStyleSheets: an observable array of constructed sheets. */
    "  function check(v){ if(!S.has(v)) throw new TypeError('adoptedStyleSheets: Element of sequence is not an object implementing interface CSSStyleSheet.'); }\n"
    "  function mkList(){ return new Proxy([],{ set:function(t,k,v){ if(k!=='length'&&typeof k==='string'&&/^(0|[1-9][0-9]*)$/.test(k)) check(v); t[k]=v; return true; },\n"
    "    defineProperty:function(t,k,desc){ if(typeof k==='string'&&/^(0|[1-9][0-9]*)$/.test(k)&&'value' in desc) check(desc.value); return Reflect.defineProperty(t,k,desc); } }); }\n"
    "  function listOf(o){ var l=LISTS.get(o); if(!l){ l=mkList(); LISTS.set(o,l); } return l; }\n"
    "  function assign(o,v){ if(v===null||v===undefined||typeof v[Symbol.iterator]!=='function') throw new TypeError('adoptedStyleSheets: Value can not be converted to a sequence.');\n"
    "    var a=Array.from(v); a.forEach(check); var l=listOf(o); l.length=0; for(var i=0;i<a.length;i++) l[i]=a[i]; }\n"
    "  var DP=g.Document&&g.Document.prototype;\n"
    "  if(DP) Object.defineProperty(DP,'adoptedStyleSheets',{get:function(){ return listOf(this); },set:function(v){ assign(this,v); },configurable:true,enumerable:true});\n"
    "  var SRP=g.ShadowRoot&&g.ShadowRoot.prototype;\n"
    "  if(SRP&&!('adoptedStyleSheets' in SRP)) Object.defineProperty(SRP,'adoptedStyleSheets',{get:function(){ return listOf(this); },set:function(v){ assign(this,v); },configurable:true,enumerable:true});\n"
    "  function text(s){ if(s.disabled||!s.rules.length) return ''; var t=s.rules.join('\\n'); return s.media?('@media '+s.media+'{'+t+'}'):t; }\n"
    "  var last=null;\n"
    "  g.__adoptedCss=function(){ var parts=[], sig=[], seen=Object.create(null);\n"
    "    function add(list,scope){ var ids=[], ss=[];\n"
    "      for(var i=0;i<list.length&&i<1024;i++){ var s=S.get(list[i]); if(!s) continue; ids.push(s.id+'.'+s.v); ss.push(s); }\n"
    "      if(!ss.length) return; var k=(scope||'')+'|'+ids.join(','); if(seen[k]) return; seen[k]=1; sig.push(k);\n"
    "      for(var j=0;j<ss.length;j++){ var t=text(ss[j]); if(t) parts.push(scope?g.__shScope(t,scope,0):t); } }\n"
    "    var dl=LISTS.get(d); if(dl) add(dl,null);\n"
    "    var roots=(typeof g.__shRoots==='function')?g.__shRoots():[];\n"
    "    for(var r=0;r<roots.length;r++){ var sr=roots[r], l=null; try{ l=sr.adoptedStyleSheets; }catch(e){}\n"
    "      if(!l||typeof l.length!=='number'||!l.length) continue;\n"
    "      var id=null; try{ id=g.__shCanon(sr); }catch(e){} if(id===null) continue; add(l,String(id)); }\n"
    "    var sg=sig.join(';'); if(sg===last) return '0'; last=sg; return '1'+parts.join('\\n'); };\n"
    "})()\n";

int jad_install(js_context *jc) {
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JAD_SHIM, sizeof JAD_SHIM - 1, "<adopt-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}

int jad_take(js_context *jc, char **out, size_t *len) {
    *out = NULL;
    *len = 0;
    static const char q[] = "typeof __adoptedCss==='function'?__adoptedCss():'0'";
    js_result r;
    memset(&r, 0, sizeof r);
    int changed = 0;
    if (js_eval(jc, q, sizeof q - 1, &r) == JS_OK && !r.is_exception && r.value != NULL
        && r.value_len >= 1 && r.value[0] == '1') {
        changed = 1;
        size_t n = r.value_len - 1;
        if (n > 0 && n <= JAD_MAX_BYTES) {
            char *c = (char *)malloc(n + 1);
            if (c != NULL) {
                memcpy(c, r.value + 1, n);
                c[n] = '\0';
                *out = c;
                *len = n;
            }
        }
    }
    js_result_free(&r);
    return changed;
}
