/*
 * js_doc_write -- see include/js_doc_write.h and spec/js_doc_write.md.
 */
#include "js_doc_write.h"

#include "js_native_internal.h"
#include "quickjs.h"

static const char JDW_SHIM[] =
    "(function(g){ var d=g.document, MAX=4194304, DEEP=32, total=0, cur=null, depth=0, late=null;\n"
    "  if(!d) return;\n"
    "  var VOID=/^(area|base|br|col|embed|hr|img|input|link|meta|param|source|track|wbr)$/;\n"
    "  var LOOSE=/^(html|head|body|p|li|dt|dd|tr|td|th|thead|tbody|tfoot|colgroup|option|optgroup|rp|rt)$/;\n"
    "  var RAW=/^(script|style|textarea|title|iframe|noembed|noframes|xmp)$/;\n"
    "  var META=/^(script|style|link|meta|title|base|template|noscript)$/;\n"
    /* 1 when the text is a sequence of whole elements: nothing a later write could still extend. */
    "  function whole(s){ var i=0, open=0;\n"
    "    for(;;){ i=s.indexOf('<',i); if(i<0) return open===0;\n"
    "      if(s.substr(i,4)==='<!--'){ var c=s.indexOf('-->',i+4); if(c<0) return false; i=c+3; continue; }\n"
    "      var m=/^<(\\/?)([a-zA-Z][^\\s\\/>]*)/.exec(s.substr(i,64));\n"
    "      if(!m){ if(i+1>=s.length||(s[i+1]==='/'&&i+2>=s.length)) return false; i++; continue; }\n"
    "      var j=i+m[0].length, q='';\n"
    "      for(;j<s.length;j++){ var ch=s[j]; if(q){ if(ch===q) q=''; } else if(ch==='\"'||ch===\"'\") q=ch; else if(ch==='>') break; }\n"
    "      if(j>=s.length) return false;\n"
    "      var t=m[2].toLowerCase(); i=j+1;\n"
    "      if(VOID.test(t)||LOOSE.test(t)) continue;\n"
    "      if(m[1]){ if(open>0) open--; continue; }\n"
    "      if(RAW.test(t)){ var e=s.toLowerCase().indexOf('</'+t,i); if(e<0) return false; e=s.indexOf('>',e); if(e<0) return false; i=e+1; continue; }\n"
    "      open++; } }\n"
    "  function claimed(){ var c=d.__fzcl; if(!c){ c=new Set(); Object.defineProperty(d,'__fzcl',{value:c,enumerable:false}); } return c; }\n"
    "  function nodesOf(html){ var b=d.createElement('div'); b.innerHTML=html; var a=[]; while(b.firstChild) a.push(b.removeChild(b.firstChild)); return a; }\n"
    "  function mark(n){ if(n.nodeType!==1) return; var c=claimed(); if(String(n.localName).toLowerCase()==='script') c.add(n._h);\n"
    "    var l=n.querySelectorAll('script'); for(var i=0;i<l.length;i++) c.add(l[i]._h); }\n"
    "  function flush(c){ var html=c.buf; c.buf=''; if(!html||depth>=DEEP) return;\n"
    "    depth++; try{ nodesOf(html).forEach(function(n){ mark(n);\n"
    "      var parent=c.parent, ref=c.ref, body=d.body;\n"
    "      if(c.head&&body&&(c.body||(n.nodeType===1?!META.test(String(n.localName).toLowerCase()):n.nodeType===3&&/\\S/.test(n.data)))){\n"
    "        if(!c.body){ c.body=true; c.at=body.firstChild; } parent=body; ref=c.at; }\n"
    "      if(ref&&ref.parentNode!==parent) ref=null;\n"
    "      g.__scriptsBlocking(function(){ parent.insertBefore(n,ref); }); }); }\n"
    "    finally{ depth--; } }\n"
    /* The insertion point of the script that is running, or null when it has none. */
    "  function point(){ var s=d.currentScript; if(!s||s._h===undefined||!s.parentNode) return null;\n"
    "    if(cur&&cur.script===s) return cur;\n"
    "    var ext=s.getAttribute('src')!==null;\n"
    "    if(ext&&(!claimed().has(s._h)||s.getAttribute('async')!==null||s.getAttribute('defer')!==null)) return null;\n"
    "    var p=s.parentNode;\n"
    "    return cur={script:s,parent:p,ref:s.nextSibling,head:p===d.head,body:false,at:null,buf:'',up:cur}; }\n"
    "  function replace(){ var l=late; late=null; if(!l) return; var t=new g.DOMParser().parseFromString(l.buf,'text/html');\n"
    "    var h=d.head, b=d.body; if(!h||!b) return;\n"
    "    h.innerHTML=t.head?t.head.innerHTML:''; b.innerHTML='';\n"
    "    [].slice.call(b.attributes).forEach(function(a){ b.removeAttribute(a.name); });\n"
    "    if(t.body) [].forEach.call(t.body.attributes,function(a){ b.setAttribute(a.name,a.value); });\n"
    "    nodesOf(t.body?t.body.innerHTML:'').forEach(function(n){ mark(n); b.appendChild(n); }); }\n"
    "  function put(s){ if(total+s.length>MAX) return; total+=s.length;\n"
    "    var c=point(); if(c){ c.buf+=s; if(whole(c.buf)) flush(c); return; }\n"
    "    if(d.currentScript) return;\n"
    "    if(late){ late.buf+=s; return; }\n"
    "    if(d.readyState==='loading'){ if(d.body) nodesOf(s).forEach(function(n){ mark(n); d.body.appendChild(n); }); return; }\n"
    "    late={buf:s}; g.__later(function(){ replace(); },0); }\n"
    "  function text(a){ var s=''; for(var i=0;i<a.length;i++) s+=String(a[i]); return s; }\n"
    "  var api={ write(){ put(text(arguments)); }, writeln(){ put(text(arguments)+'\\n'); },\n"
    "    open(u,n,f){ if(arguments.length>2) return g.open(u,n,f);\n"
    "      if(!d.currentScript&&d.readyState!=='loading'&&!late){ late={buf:''}; g.__later(function(){ replace(); },0); } return d; },\n"
    "    close(){ if(late) replace(); } };\n"
    "  Object.keys(api).forEach(function(k){ d[k]=api[k]; });\n"
    /* The end of a script: what it left unfinished goes in as it is. */
    "  Object.defineProperty(g,'__docWriteEnd',{value:function(s){ while(cur&&(!s||cur.script===s)){ var c=cur; if(c.buf) flush(c); cur=c.up; if(s) break; } },configurable:true});\n"
    "})(__G);";

int jdw_install(js_context *jc) {
    JSContext *ctx = jc != NULL ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JDW_SHIM, sizeof JDW_SHIM - 1, "<doc-write>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
