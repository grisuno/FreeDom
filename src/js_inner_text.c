/*
 * js_inner_text -- see include/js_inner_text.h and spec/js_inner_text.md.
 */
#include "js_inner_text.h"

#include <string.h>
#include "js_native_internal.h"

/* Text of the rendered subtree: what is not displayed is absent, white space collapses unless the
 * style preserves it, and blocks, <br>, rows and cells become line breaks and tabs. The computed
 * style answers where there is one; without it (no author CSS) the tag's UA display does. Past
 * STYLED elements only the tag is asked: the getter stays linear on a huge page. */
static const char JIT_SHIM[] =
    "(function(){ var G=__G, STYLED=4000;\n"
    "  var NONE=/^(script|style|template|noscript|head|title|meta|link|base|datalist|noembed|noframes|param|rp|source|track|area)$/;\n"
    "  var BLOCK=/^(address|article|aside|blockquote|body|center|dd|details|dialog|dir|div|dl|dt|fieldset|figcaption|figure|footer|form|h[1-6]|header|hgroup|hr|html|legend|li|listing|main|menu|nav|ol|optgroup|option|p|plaintext|pre|search|section|summary|table|ul|xmp|caption|tr)$/;\n"
    "  var ATOM=/^(textarea|input|audio|video|canvas|iframe|object|embed|img|svg)$/;\n"
    "  function css(h,p){ try{ var v=__dom.computed(h,p); return typeof v==='string'?v:''; }catch(e){ return ''; } }\n"
    "  function display(el,tag,st){ if(NONE.test(tag)) return 'none';\n"
    "    var d=(st.n++<STYLED)?css(el._h,'display'):''; if(d) return d;\n"
    "    if(el.hasAttribute('hidden')) return 'none';\n"
    "    return tag==='td'||tag==='th'?'table-cell':tag==='tr'?'table-row':tag==='table'?'table':BLOCK.test(tag)?'block':'inline'; }\n"
    "  function blockish(d){ return /^(block|flex|grid|list-item|table|table-caption|flow-root)$/.test(d); }\n"
    /* out: strings and numbers (required line break counts). ws/vis: inherited style. */
    "  function walk(node,out,st,ws,vis,items){\n"
    "    for(var c=node.firstChild;c;c=c.nextSibling){\n"
    "      if(c.nodeType===3){ if(!vis) continue; var t=String(c.data);\n"
    "        if(/^pre|^break-spaces/.test(ws)&&ws!=='pre-line') out.push({pre:t});\n"
    "        else out.push(ws==='pre-line'?{pre:t.replace(/[ \\t]+/g,' ')}:t.replace(/[ \\t\\n\\r\\f]+/g,' '));\n"
    "        continue; }\n"
    "      if(c.nodeType!==1||c._h===undefined) continue;\n"
    "      var tag=String(c.tagName).toLowerCase(), d=display(c,tag,st); if(d==='none') continue;\n"
    "      if(items&&/^inline/.test(d)) d='block';\n"          /* flex and grid items are blockified */
    "      if(tag==='br'){ out.push({pre:'\\n'}); continue; }\n"
    "      if(ATOM.test(tag)) continue;\n"
    "      var styled=st.n<=STYLED, w=styled?(css(c._h,'white-space')||(tag==='pre'?'pre':ws)):ws,\n"
    "          v=styled?css(c._h,'visibility'):'', visible=v?v==='visible':vis;\n"
    "      var br=tag==='p'?2:blockish(d)?1:0; if(br) out.push(br);\n"
    "      walk(c,out,st,w,visible,/flex$|grid$/.test(d));\n"
    "      if(br) out.push(br);\n"
    "      if(d==='table-cell'&&next(c,/^(td|th)$/)) out.push({pre:'\\t'});\n"
    "      if(d==='table-row'&&next(c.parentNode&&/^(thead|tbody|tfoot)$/i.test(c.parentNode.tagName)&&!next(c,/^tr$/)?c.parentNode:c,/^(tr|thead|tbody|tfoot)$/)) out.push({pre:'\\n'});\n"
    "    } }\n"
    "  function next(el,re){ for(var s=el.nextElementSibling;s;s=s.nextElementSibling) if(re.test(String(s.tagName).toLowerCase())) return true; return false; }\n"
    "  G.__innerText=function(el){ var h=el._h, st={n:0}, tag=String(el.tagName).toLowerCase(), d0=display(el,tag,st);\n"
    "    if(!el.isConnected||d0==='none') return __dom.textContent(h);\n"
    "    var out=[], ws=css(h,'white-space')||(tag==='pre'?'pre':'normal'), v=css(h,'visibility');\n"
    "    walk(el,out,st,ws,v?v==='visible':true,/flex$|grid$/.test(d0));\n"
    /* Assemble: collapsed text never starts a line with a space nor doubles one; runs of break counts
     * become their maximum and vanish at both ends. */
    "    var parts=[], brk=0, any=false, sp=false;\n"
    "    function flush(){ if(brk&&any) parts.push('\\n'.repeat(brk)); brk=0; }\n"
    "    function last(){ return parts.length?parts[parts.length-1]:''; }\n"
    "    for(var i=0;i<out.length;i++){ var p=out[i];\n"
    "      if(typeof p==='number'){ sp=false; if(p>brk) brk=p; continue; }\n"
    "      if(typeof p==='object'){ if(p.pre==='') continue; flush(); if(sp&&p.pre!=='\\n') parts.push(' '); sp=false; parts.push(p.pre); any=true; continue; }\n"
    "      var lead=p.charAt(0)===' ', body=p.replace(/^ | $/g,'');\n"
    "      if(body===''){ if(lead&&any&&!brk&&!/[\\n\\t ]$/.test(last())) sp=true; continue; }\n"
    "      var atStart=brk>0||!any||/[\\n\\t ]$/.test(last()); flush();\n"
    "      if((sp||lead)&&!atStart) parts.push(' ');\n"
    "      parts.push(body); any=true; sp=p.length>1&&p.charAt(p.length-1)===' '; }\n"
    "    return parts.join(''); };\n"
    /* HTML 3.2.7 "rendered text fragment": line breaks become <br>. */
    "  G.__setInnerText=function(el,v){ v=String(v); if(!/[\\r\\n]/.test(v)){ __dom.setText(el._h,v); return; }\n"
    "    el.textContent=''; v.split(/\\r\\n|\\r|\\n/).forEach(function(s,i){ if(i) el.appendChild(document.createElement('br'));\n"
    "      if(s) el.appendChild(document.createTextNode(s)); }); };\n"
    "})()\n";

int jit_install(js_context *jc) {
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JIT_SHIM, sizeof JIT_SHIM - 1, "<inner-text-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
