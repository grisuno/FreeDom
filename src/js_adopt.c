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
    "  var P=Old.prototype, S=new WeakMap(), nid=0, LISTS=new WeakMap(), gen=0;\n"
    "  function dex(m,n){ return (typeof g.DOMException==='function')?new g.DOMException(m,n):Object.assign(new Error(m),{name:n}); }\n"
    "  function me(o,m){ var s=S.get(o); if(!s) throw new TypeError(\"'\"+m+\"' called on an object that does not implement interface CSSStyleSheet.\"); return s; }\n"
    "  var split=g.__cssSplit;\n"
    "  function noImport(l){ return l.filter(function(r){ return !/^@import\\b/i.test(r); }); }\n"
    "  function CSSStyleSheet(options){\n"
    "    if(new.target===undefined) throw new TypeError(\"CSSStyleSheet constructor: 'new' is required\");\n"
    "    var proto=new.target.prototype; var o=Object.create((proto&&typeof proto==='object')?proto:P);\n"
    "    var m=options&&options.media; m=(m===undefined||m===null)?'':String(typeof m==='string'?m:(m.mediaText||m));\n"
    "    var s={v:0,id:++nid,mt:m,disabled:!!(options&&options.disabled),owner:null,href:null,store:null}; s.store=g.__cssStore(o,function(){ s.v++; });\n"
    "    s.media=g.__cssMedia(function(){ return s.mt; },function(v){ s.mt=v; s.v++; }); S.set(o,s); return o; }\n"
    /* The sheet of a <style> or <link> (js_cssrule): the same interface over its owner's store. */
    "  Object.defineProperty(g,'__cssSheet',{value:function(st){ var o=Object.create(P); st.v=0; st.id=0; st.disabled=false; S.set(o,st); return o; },writable:true,configurable:true,enumerable:false});\n"
    "  CSSStyleSheet.prototype=P;\n"
    "  Object.defineProperty(CSSStyleSheet,'length',{value:0,configurable:true});\n"
    "  try{ Object.setPrototypeOf(CSSStyleSheet,Object.getPrototypeOf(Old)); }catch(e){}\n"
    "  Object.defineProperty(P,'constructor',{value:CSSStyleSheet,writable:true,configurable:true,enumerable:false});\n"
    "  Object.defineProperty(g,'CSSStyleSheet',{value:CSSStyleSheet,writable:true,configurable:true,enumerable:false});\n"
    "  function meth(n,f){ Object.defineProperty(P,n,{value:f,writable:true,configurable:true,enumerable:true}); }\n"
    "  function acc(n,get,set){ Object.defineProperty(P,n,{get:get,set:set,configurable:true,enumerable:true}); }\n"
    "  function built(o,m){ var s=me(o,m); if(s.owner) throw dex('CSSStyleSheet.'+m+': This method can only be called on constructed style sheets','NotAllowedError'); return s; }\n"
    "  function fill(o,m,t){ var s=built(o,m); s.store.reset(noImport(split(String(t)))); s.v++; }\n"
    "  meth('replaceSync',function replaceSync(t){ fill(this,'replaceSync',t); });\n"
    "  meth('replace',function replace(t){ try{ fill(this,'replace',t); return Promise.resolve(this); }catch(e){ return Promise.reject(e); } });\n"
    "  meth('insertRule',function insertRule(r){ var s=me(this,'insertRule'); if(!s.owner&&/^\\s*@import\\b/i.test(r)) throw dex('CSSStyleSheet.insertRule: Can\\'t insert @import into constructed style sheets','SyntaxError');\n"
    "    return s.store.insert(r,arguments[1],'CSSStyleSheet'); });\n"
    "  meth('deleteRule',function deleteRule(i){ me(this,'deleteRule').store.remove(i,'CSSStyleSheet'); });\n"
    "  meth('addRule',function addRule(){ var a=arguments; this.insertRule(String(a[0])+'{'+String(a[1]===undefined?'':a[1])+'}',a[2]===undefined?me(this,'addRule').store.e.length:a[2]); return -1; });\n"
    "  meth('removeRule',function removeRule(){ this.deleteRule(arguments[0]===undefined?0:arguments[0]); });\n"
    "  function rules(){ return me(this,'cssRules').store.rules(); }\n"
    "  acc('cssRules',rules); acc('rules',rules); acc('media',function(){ return me(this,'media').media; },function(v){ me(this,'media').media.mediaText=v; });\n"
    "  acc('disabled',function(){ return me(this,'disabled').disabled; },function(v){ var s=me(this,'disabled'); s.disabled=!!v; s.v++; if(s.off) s.off(!!v); });\n"
    "  acc('ownerNode',function(){ return me(this,'ownerNode').owner; }); acc('href',function(){ return me(this,'href').href; });\n"
    "  acc('title',function(){ var s=me(this,'title'); return (s.owner&&s.owner.getAttribute('title'))||null; });\n"
    "  ['parentStyleSheet','ownerRule'].forEach(function(n){ acc(n,function(){ me(this,n); return null; }); });\n"
    "  acc('type',function(){ me(this,'type'); return 'text/css'; });\n"
    "  g.__sheetKey=function(o){ var s=S.get(o); return s?s.id:0; };\n"
    /* DocumentOrShadowRoot.adoptedStyleSheets: an observable array of constructed sheets. */
    "  function check(v){ var s=S.get(v); if(!s) throw new TypeError('adoptedStyleSheets: Element of sequence is not an object implementing interface CSSStyleSheet.');\n"
    "    if(s.owner) throw dex('Each adopted style sheet must be created through the Constructable StyleSheets API','NotAllowedError'); }\n"
    "  function mkList(){ return new Proxy([],{ set:function(t,k,v){ if(k!=='length'&&typeof k==='string'&&/^(0|[1-9][0-9]*)$/.test(k)) check(v); gen++; t[k]=v; return true; },\n"
    "    defineProperty:function(t,k,desc){ if(typeof k==='string'&&/^(0|[1-9][0-9]*)$/.test(k)&&'value' in desc) check(desc.value); return Reflect.defineProperty(t,k,desc); } }); }\n"
    "  g.__adoptGen=function(){ return gen; };\n"
    "  function listOf(o){ var l=LISTS.get(o); if(!l){ l=mkList(); LISTS.set(o,l); } return l; }\n"
    "  function assign(o,v){ if(v===null||v===undefined||typeof v[Symbol.iterator]!=='function') throw new TypeError('adoptedStyleSheets: Value can not be converted to a sequence.');\n"
    "    var a=Array.from(v); a.forEach(check); var l=listOf(o); l.length=0; for(var i=0;i<a.length;i++) l[i]=a[i]; }\n"
    "  var DP=g.Document&&g.Document.prototype;\n"
    "  if(DP) Object.defineProperty(DP,'adoptedStyleSheets',{get:function(){ return listOf(this); },set:function(v){ assign(this,v); },configurable:true,enumerable:true});\n"
    "  var SRP=g.ShadowRoot&&g.ShadowRoot.prototype;\n"
    "  if(SRP&&!('adoptedStyleSheets' in SRP)) Object.defineProperty(SRP,'adoptedStyleSheets',{get:function(){ return listOf(this); },set:function(v){ assign(this,v); },configurable:true,enumerable:true});\n"
    "  function text(s){ if(s.disabled||!s.store.e.length) return ''; var t=s.store.texts().join('\\n'); return s.mt?('@media '+s.mt+'{'+t+'}'):t; }\n"
    /* A sheet scoped to the roots that adopt it: rewritten once per version, whoever shares it. */
    "  function scoped(s){ if(s.sv!==s.v){ var t=text(s); s.st=t?g.__shScope(t,'a'+s.id,0):''; s.sv=s.v; } return s.st; }\n"
    "  var last=null;\n"
    "  function entries(list){ var ss=[]; for(var i=0;i<list.length&&i<1024;i++){ var s=S.get(list[i]); if(s&&ss.indexOf(s)<0) ss.push(s); } return ss; }\n"
    /* One emission order that respects every list's own (a later sheet of a list wins a tie): a
     * topological order, first seen first; lists that contradict each other keep first seen. */
    "  function order(lists){ var all=[], nx=new Map(), deg=new Map(), out=[], q;\n"
    "    lists.forEach(function(l){ l.forEach(function(s,i){ if(!nx.has(s)){ nx.set(s,new Set()); deg.set(s,0); all.push(s); }\n"
    "      if(i>0&&!nx.get(l[i-1]).has(s)){ nx.get(l[i-1]).add(s); deg.set(s,deg.get(s)+1); } }); });\n"
    "    q=all.filter(function(s){ return deg.get(s)===0; });\n"
    "    for(var i=0;i<q.length;i++){ out.push(q[i]); nx.get(q[i]).forEach(function(t){ var n=deg.get(t)-1; deg.set(t,n); if(n===0) q.push(t); }); }\n"
    "    if(out.length<all.length){ var done=new Set(out); all.forEach(function(s){ if(!done.has(s)) out.push(s); }); }\n"
    "    return out; }\n"
    "  g.__adoptedCss=function(){ var sig=[], seen=Object.create(null), lists=[], key=function(s){ return s.id+'.'+s.v; };\n"
    "    var dl=LISTS.get(d), de=dl?entries(dl):[]; sig.push(de.map(key).join(',')); var ff=typeof g.__faceCss==='function'?g.__faceCss():''; sig.push(ff);\n"
    "    var roots=(typeof g.__shRoots==='function')?g.__shRoots():[];\n"
    "    for(var r=0;r<roots.length;r++){ var l=null; try{ l=roots[r].adoptedStyleSheets; }catch(e){}\n"
    "      if(!l||typeof l.length!=='number'||!l.length) continue;\n"
    "      var ss=entries(l), k=ss.map(key).join(','); if(!ss.length||seen[k]) continue; seen[k]=1; sig.push(k); lists.push(ss); }\n"
    "    var sg=sig.join(';'); if(sg===last) return '0'; last=sg;\n"
    "    return '1'+[ff].concat(de.map(text)).concat(order(lists).map(scoped)).filter(Boolean).join('\\n'); };\n"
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
