/*
 * js_repl -- the Freebug command-line API and the CSS rules its panel shows and edits
 * (spec/freebug_repl.md, spec/fb_panes.md). Host shims installed on the first evaluation of the
 * REPL, over the sealed `dom` natives of js_dom.
 */
#include "js_dom.h"
#include "js_dom_internal.h"
#include "js_native_internal.h"
#include "js_sandbox.h"

/* Freebug command-line API (spec/freebug_repl.md). Defined non-enumerable on the global
 * only for the REPL worker; never replaces a page global (jQuery's `$`). */
static const char JR_REPL_SHIM[] =
    "(function(){ var g=__G, d=g.document; if(!d) return;"
    "  function def(n,f){ if(typeof g[n]!=='undefined') return;"
    "    Object.defineProperty(g,n,{value:f,writable:true,configurable:true,enumerable:false}); }"
    "  if(typeof g.$==='undefined') Object.defineProperty(g,'$',{value:function(sel,ctx){"
    "    return (ctx||d).querySelector(String(sel)); },writable:true,configurable:true,enumerable:false});"
    "  def('$$',function(sel,ctx){ return Array.prototype.slice.call((ctx||d).querySelectorAll(String(sel))); });"
    "  def('keys',function(o){ return Object.keys(Object(o)); });"
    "  def('values',function(o){ o=Object(o); return Object.keys(o).map(function(k){ return o[k]; }); });"
    "  def('inspect',function(o){ if(!o||o._h===undefined) return o;"
    "    var at={}, names=(typeof o.getAttributeNames==='function')?o.getAttributeNames():[];"
    "    for(var i=0;i<names.length&&i<256;i++) at[names[i]]=o.getAttribute(names[i]);"
    "    var r=null; try{ var q=__dom.rect(o._h); if(q) r={x:q[0],y:q[1],width:q[2],height:q[3]}; }catch(e){}"
    "    var info={tag:String(__dom.tagName(o._h)||o.tagName||'').toLowerCase(),id:o.id||'',classes:String(o.className||'').split(/\\s+/).filter(Boolean),"
    "      attributes:at,style:String(o.getAttribute('style')||''),rect:r,text:String(o.textContent||'').slice(0,120),"
    "      children:o.children?o.children.length:0};"
    "    try{ g.console.info('<'+info.tag+(info.id?'#'+info.id:'')+(info.classes.length?'.'+info.classes.join('.'):'')+'>'"
    "      +(r?' '+r.width+'x'+r.height+' @'+r.x+','+r.y:'')); }catch(e){}"
    "    return info; });"
    "  def('getEventListeners',function(o){ if(!o) return {};"
    "    if(o===d) return g.__evList('d'); if(o===g) return g.__evList('w');"
    "    return o._h===undefined?{}:g.__evList('n'+o._h); });"
    "  function lbl(o){ var t=String(__dom.tagName(o._h)||o.tagName||'').toLowerCase(), c=String(o.className||'').split(/\\s+/).filter(Boolean);"
    "    return '<'+t+(o.id?'#'+o.id:'')+(c.length?'.'+c.join('.'):'')+'>'; }"
    "  def('tree',function(o,depth){ o=o||d.documentElement; if(!o||o._h===undefined) return '';"
    "    var max=(depth===undefined)?3:Math.max(0,Math.min(32,depth|0)), lines=[];"
    "    (function walk(n,lv){ if(lines.length>=400) return; lines.push(new Array(lv+1).join('  ')+lbl(n));"
    "      if(lv>=max||!n.children) return; for(var i=0;i<n.children.length;i++) walk(n.children[i],lv+1); })(o,0);"
    "    var out=lines.join('\\n'); try{ g.console.log(out); }catch(e){} return out; });"
    "  var INIT={'0px':1,'auto':1,'none':1,'normal':1,'visible':1,'static':1,'1':1,'0':1,'400':1,'rgba(0, 0, 0, 0)':1,"
    "    'nowrap':1,'row':1,'stretch':1,'content-box':1,'start':1,'left':1,'both':0};"
    "  def('styles',function(o,filter){ if(!o||o._h===undefined) return {};"
    "    var cs=g.getComputedStyle(o), r={}, n=cs.length;"
    "    for(var i=0;i<n;i++){ var k=cs.item(i), v=cs.getPropertyValue(k);"
    "      if(filter&&String(k).indexOf(String(filter))<0) continue;"
    "      if(!v||(INIT[v]===1&&k!=='display'&&k!=='font-size')) continue; r[k]=v; }"
    "    try{ g.console.info(lbl(o)+' '+Object.keys(r).map(function(k){ return k+': '+r[k]; }).join('; ')); }catch(e){}"
    "    return r; });"
    "  def('box',function(o){ if(!o||o._h===undefined) return null; var cs=g.getComputedStyle(o);"
    "    function side(p,s){ var o2={}; ['top','right','bottom','left'].forEach(function(k){"
    "      o2[k]=parseFloat(cs.getPropertyValue(p+'-'+k+s))||0; }); return o2; }"
    "    var r=null; try{ var q=__dom.rect(o._h); if(q) r={width:q[2],height:q[3]}; }catch(e){}"
    "    return {margin:side('margin',''),border:side('border','-width'),padding:side('padding',''),content:r}; });"
    /* $0, the picked element, and the lines of the HTML panel that stand for one (spec/fb_panes.md). */
    "  var cur=null, LN=[];"
    "  if(typeof g.$0==='undefined') Object.defineProperty(g,'$0',{get:function(){ return cur; },configurable:true,enumerable:false});"
    "  function pick(o,peek){ while(o&&o.nodeType!==1) o=o.parentNode; if(!o||o._h===undefined||!__dom.tagName(o._h)) return ''; if(!peek) cur=o;"
    "    var q=null; try{ q=__dom.rect(o._h); }catch(e){} q=q||[0,0,0,0];"
    "    return o._h+'\t'+[q[0]+(g.scrollX||0),q[1]+(g.scrollY||0),q[2],q[3]].map(function(v){ return Math.round(v)||0; }).join(' ')+'\t'+lbl(o).slice(0,200); }"
    "  def('pickNode',function(h,x,y,peek){ var o=null; try{ o=d.elementFromPoint(x,y)||g.__wrap(h|0); }catch(e){} return pick(o,peek); });"
    "  def('pickLine',function(i){ return LN[i]?pick(LN[i]):''; });"
    "  def('treeLines',function(a){ LN=a; });"
    "  def('pickedLine',function(){ return cur?LN.indexOf(cur):-1; });"
    "  var NL=g.__netLog; try{ delete g.__netLog; }catch(e){}"
    "  var PF=g.__fbProfile, TH=g.__fbThrows; try{ delete g.__fbProfile; delete g.__fbThrows; }catch(e){}"
    "  def('profile',function(n){ return (typeof PF==='function')?PF(n):''; });"
    "  def('throws',function(n){ return (typeof TH==='function')?TH(n):''; });"
    "  def('net',function(filter){ var l=(typeof NL==='function')?NL():[], out=[];"
    "    for(var i=0;i<l.length;i++){ var e=l[i]; if(filter&&e.url.indexOf(String(filter))<0) continue; out.push(e); }"
    "    try{ g.console.info(out.map(function(e){ return e.method+' '+e.status+' '+e.url+(e.size?' ('+e.size+'B)':''); }).join('\\n')||'(no requests)'); }catch(x){}"
    "    return out; });"
    "  var mon=[];"
    "  def('monitorEvents',function(o,types){ if(!o||typeof o.addEventListener!=='function') return;"
    "    var ts=(types===undefined)?['click','dblclick','keydown','keyup','input','change','submit','focus','blur','scroll','resize','mousedown','mouseup']"
    "      :(Array.isArray(types)?types:[types]);"
    "    ts.forEach(function(t){ t=String(t); for(var i=0;i<mon.length;i++) if(mon[i].o===o&&mon[i].t===t) return;"
    "      if(mon.length>=256) return;"
    "      var f=function(e){ try{ g.console.log(t,e); }catch(x){} }; mon.push({o:o,t:t,f:f}); o.addEventListener(t,f); }); });"
    "  def('unmonitorEvents',function(o,types){ var ts=(types===undefined)?null:(Array.isArray(types)?types:[types]).map(String);"
    "    mon=mon.filter(function(m){ if(m.o!==o||(ts&&ts.indexOf(m.t)<0)) return true;"
    "      o.removeEventListener(m.t,m.f); return false; }); });"
    "})()";

/* rules(el): the rules that match an element, winning first. Every sheet of the page is read as text
 * (links through __fbSheet, <style>, adopted sheets, and the read-only __replCss) and the real selector
 * engine (el.matches) says which rules apply. A comment is blanked, not removed, so an offset into the
 * blanked text is one into the author's: that is what lets cssEdit() change a declaration in place. */
static const char JR_RULES_SHIM[] = 
    "(function(){ var g=__G, d=g.document; if(!d) return;\n"
    "  var EXT=(typeof g.__replCss==='string')?g.__replCss:'', FS=g.__fbSheet; try{ delete g.__replCss; delete g.__fbSheet; }catch(e){}\n"
    "  var MAXR=40000, PARSED=new WeakMap();\n"
    "  function def(n,f){ if(typeof g[n]!=='undefined') return;\n"
    "    Object.defineProperty(g,n,{value:f,writable:true,configurable:true,enumerable:false}); }\n"
    /* The scripts a page loaded with the debugger on ran (spec/debugger.md). */
    "  var SRC=g.__fbSources; try{ delete g.__fbSources; }catch(e){}\n"
    "  if(SRC) def('sources',function(i){ return SRC.apply(null,arguments); });\n"
    "  function hide(o,n,v){ Object.defineProperty(o,n,{value:v,enumerable:false}); return o; }\n"
    /* Pieces of text between `sep` at depth 0, each with where it starts. */
    "  function pieces(text,sep){ var out=[],q=null,p=0,s=0,i=0;\n"
    "    for(;i<text.length;i++){ var c=text.charAt(i);\n"
    "      if(q){ if(c==='\\\\') i++; else if(c===q) q=null; continue; }\n"
    "      if(c==='\"'||c===\"'\"){ q=c; continue; }\n"
    "      if(c==='\\\\') i++;\n"
    "      else if(c==='('||c==='['||c==='{') p++; else if(c===')'||c===']'||c==='}') p--;\n"
    "      else if(c===sep&&p<=0){ out.push({t:text.slice(s,i),at:s}); s=i+1; } }\n"
    "    out.push({t:text.slice(s),at:s}); return out; }\n"
    "  function split(text,sep){ return pieces(text,sep).map(function(x){ return x.t; }); }\n"
    "  function blank(t){ return t.replace(/\\/\\*[\\s\\S]*?\\*\\//g,function(m){ return ' '.repeat(m.length); }); }\n"
    /* The next byte of text at or after i that the scan has to look at, with strings and escapes behind it. */
    "  function next(text,i,re){ for(;;){ re.lastIndex=i; var m=re.exec(text); if(!m) return text.length; i=m.index; var c=m[0];\n"
    "    if(c==='\\\\'){ i+=2; continue; } if(c!=='\"'&&c!==\"'\") return i;\n"
    "    for(i++;i<text.length&&text.charAt(i)!==c;i++) if(text.charAt(i)==='\\\\') i++;\n"
    "    i++; } }\n"
    /* A selector list, each with the class its subject needs: cheaper to ask than the engine. */
    "  function selectors(l){ return split(l,',').map(function(s){ s=s.trim(); var m=/(?:^|[^\\\\])\\.([\\w-]+)$/.exec(s); return {t:s,c:m?m[1]:''}; })\n"
    "    .filter(function(x){ return x.t&&!/::|:(before|after|first-line|first-letter)\\b/.test(x.t); }); }\n"
    "  function parseBlock(text,out,ctx,base){ var i=0,n=text.length,PRE=/[\\\\\"'(){;]/g,BODY=/[\\\\\"'{}]/g;\n"
    "    while(i<n&&out.length<MAXR){ var j=i,p=0;\n"
    "      for(;(j=next(text,j,PRE))<n;j++){ var c=text.charAt(j);\n"
    "        if(c==='(') p++; else if(c===')') p--; else if(p<=0) break; }\n"
    "      if(j>=n) break;\n"
    "      var pre=text.slice(i,j).trim();\n"
    "      if(text.charAt(j)===';'){ i=j+1; continue; }\n"
    "      var depth=1,k=j+1;\n"
    "      for(;depth>0&&(k=next(text,k,BODY))<n;k++) depth+=text.charAt(k)==='{'?1:-1;\n"
    "      if(depth) k=n;\n"
    "      var end=depth?n:k-1, body=text.slice(j+1,end), at=base+j+1; i=k;\n"
    "      if(pre.charAt(0)==='@'){\n"
    "        var m=/^@([\\w-]+)\\s*([\\s\\S]*)$/.exec(pre), nm=m?m[1].toLowerCase():'', rest=m?m[2].trim():'';\n"
    "        if(nm==='media'){ var ok=true; try{ ok=g.matchMedia(rest).matches; }catch(e){}\n"
    "          if(ok) parseBlock(body,out,ctx.concat('@media '+rest),at); }\n"
    "        else if(nm==='supports'||nm==='layer') parseBlock(body,out,ctx.concat('@'+nm+(rest?' '+rest:'')),at);\n"
    "      } else if(pre) out.push({s:selectors(pre),at:at,end:base+end,ctx:ctx}); } }\n"
    "  function cmp(a,b){ for(var i=0;i<3;i++){ if(a[i]!==b[i]) return a[i]>b[i]?1:-1; } return 0; }\n"
    "  function spec(s){ var a=0,b=0,c=0;\n"
    "    s=s.replace(/\"[^\"]*\"|'[^']*'/g,'\"\"');\n"
    "    s=s.replace(/\\[[^\\]]*\\]/g,function(){ b++; return ' '; });\n"
    "    s=s.replace(/::[\\w-]+(\\([^)]*\\))?/g,function(){ c++; return ' '; });\n"
    "    s=s.replace(/:(before|after|first-line|first-letter)\\b/g,function(){ c++; return ' '; });\n"
    "    s=s.replace(/:where\\([^)]*\\)/g,' ');\n"
    "    s=s.replace(/:(not|is|has)\\(([^)]*)\\)/g,function(m,nm,inner){ var best=[0,0,0];\n"
    "      split(inner,',').forEach(function(x){ var t=spec(x); if(cmp(t,best)>0) best=t; });\n"
    "      a+=best[0]; b+=best[1]; c+=best[2]; return ' '; });\n"
    "    s=s.replace(/#[\\w-]+/g,function(){ a++; return ' '; });\n"
    "    s=s.replace(/\\.[\\w-]+/g,function(){ b++; return ' '; });\n"
    "    s=s.replace(/:[\\w-]+(\\([^)]*\\))?/g,function(){ b++; return ' '; });\n"
    "    s.replace(/(^|[\\s>+~(])([a-zA-Z][\\w-]*)/g,function(){ c++; return ' '; });\n"
    "    return [a,b,c]; }\n"
    "  var NAME=/^(--[^\\s:;{}]+|-?[a-zA-Z][\\w-]*)$/;\n"
    "  function known(p){ return p.slice(0,2)==='--'||(d.documentElement&&p in d.documentElement.style); }\n"
    "  function decl(t,at,off){ var i=t.indexOf(':'); if(i<1) return null;\n"
    "    var pr=t.slice(0,i).trim(), v=t.slice(i+1).trim(), imp=false; if(!NAME.test(pr)) return null;\n"
    "    if(pr.slice(0,2)!=='--') pr=pr.toLowerCase();\n"
    "    var m=/\\s*!\\s*important\\s*$/i.exec(v); if(m){ imp=true; v=v.slice(0,m.index).trim(); }\n"
    "    if(!v||(off&&!known(pr))) return null;\n"
    "    var o={property:pr,value:v,important:imp,overridden:false}; if(off) o.disabled=true; return hide(o,'_at',at); }\n"
    /* The declarations of T[a,b), and the ones a comment holds: turned off, like Firefox's tools do it. */
    "  function decls(S,a,b){ var out=[], raw=S.T.slice(a,b), m, re=/\\/\\*\\s*([^{}]*?)\\s*;?\\s*\\*\\//g;\n"
    "    pieces(blank(raw),';').forEach(function(x){ var cut=x.t.indexOf('{')>=0&&!/^\\s*--/.test(x.t)?x.t.lastIndexOf('}')+1:0, t=x.t.slice(cut), l=t.length-t.trimStart().length;\n"
    "      t=t.trim(); var s=a+x.at+cut+l, o=t&&decl(t,{S:S,a:s,b:s+t.length},false); if(o) out.push(o); });\n"
    "    if(raw.indexOf('{')<0) while((m=re.exec(raw))&&out.length<2000){ var o=decl(m[1],{S:S,a:a+m.index,b:a+m.index+m[0].length,off:m[1],from:a},true); if(o) out.push(o); }\n"
    "    return out.sort(function(x,y){ return x._at.a-y._at.a; }); }\n"
    "  function sources(){ var o=[], i, l=d.querySelectorAll('link'), s=d.querySelectorAll('style'), ad=[];\n"
    "    function link(n){ var t=FS(n._h); if(typeof t!=='string') return;\n"
    "      o.push({key:n,name:(String(n.href||'').replace(/[?#].*$/,'').split('/').pop()||'external').slice(0,60),media:n.getAttribute('media'),T:t,\n"
    "        get:function(){ return FS(n._h); },set:function(x){ FS(n._h,x); }}); }\n"
    "    function style(n,i){ if(__dom.sheetOff(n._h)) return;\n"
    "      o.push({key:n,name:'style#'+(i+1),media:n.getAttribute('media'),T:String(n.textContent||''),get:function(){ return String(n.textContent||''); },set:function(x){ n.textContent=x; }}); }\n"
    "    function adopted(a,i){ if(a.disabled) return; function text(){ return Array.prototype.map.call(a.cssRules,function(r){ return r.cssText; }).join('\\n'); }\n"
    "      o.push({key:a,name:'adopted#'+(i+1),media:null,T:text(),get:text,set:function(x){ a.replaceSync(x); },canon:true}); }\n"
    "    if(typeof FS==='function') for(i=0;i<l.length&&i<2048;i++) if(typeof l[i]._h==='number') link(l[i]);\n"
    "    if(EXT) o.push({key:d,name:'external',media:null,T:EXT,get:function(){ return EXT; },set:null});\n"
    "    for(i=0;i<s.length&&i<1024;i++) style(s[i],i);\n"
    "    try{ ad=d.adoptedStyleSheets||[]; }catch(e){}\n"
    "    for(i=0;i<ad.length&&i<256;i++) try{ adopted(ad[i],i); }catch(e){}\n"
    "    return o.filter(function(x){ if(!x.media) return true; try{ return g.matchMedia(x.media).matches; }catch(e){ return true; } }); }\n"
    "  function parsed(S){ var c=PARSED.get(S.key), key=S.T.length+':'+g.innerWidth; if(c&&c.key===key&&c.T===S.T) return c.r;\n"
    "    var r=[]; parseBlock(blank(S.T),r,[],0); PARSED.set(S.key,{T:S.T,key:key,r:r}); return r; }\n"
    "  function inline(o){ return {T:String(o.getAttribute('style')||''),get:function(){ return String(o.getAttribute('style')||''); },set:function(x){ x.trim()?o.setAttribute('style',x.trim()):o.removeAttribute('style'); }}; }\n"
    /* A shorthand whose name begins the longhand's resets it, but for these. */
    "  var SHORT=/^(margin|padding|inset|background|animation|transition|outline|list-style|text-decoration|mask|font|flex|border(-(top|right|bottom|left|image|radius|width|style|color))?)$/,\n"
    "    ALONE=/^(background-blend-mode|outline-offset|flex-(direction|wrap|flow)|border-(collapse|spacing|radius|.*-radius)|mask-type|font-(palette|synthesis.*)|text-decoration-skip.*)$/;\n"
    "  function covers(s,p){ return SHORT.test(s)&&(s==='border-radius'||!ALONE.test(p)); }\n"
    "  def('rules',function(o){ if(!o||o._h===undefined||typeof o.matches!=='function') return [];\n"
    "    var hits=[], order=0, cls=Object.create(null); String(o.getAttribute('class')||'').split(/\\s+/).forEach(function(c){ cls[c]=1; });\n"
    "    sources().forEach(function(S){ parsed(S).forEach(function(r){ order++; r.s.forEach(function(x){ if(x.c&&!cls[x.c]) return; var ok=false, sel=x.t;\n"
    "      try{ ok=o.matches(sel); }catch(e){}\n"
    "      if(ok) hits.push({selector:sel,spec:spec(sel),source:S.name,media:r.ctx.join(' '),order:order,decl:decls(S,r.at,r.end),inline:false,at:{S:S,a:r.at,b:r.end,rule:true}}); }); }); });\n"
    "    var I=inline(o); if(I.T||arguments[1]===true) hits.push({selector:'element.style',spec:[0,0,0],source:'inline',media:'',order:1e9,decl:decls(I,0,I.T.length),inline:true,at:{S:I,a:0,b:I.T.length,rule:true}});\n"
    "    var seq=0; hits.forEach(function(h){ h.seq=seq++; });\n"
    "    function rank(h,dc){ return [dc.important?1:0,h.inline?1:0,h.spec[0],h.spec[1],h.spec[2],h.order,h.seq]; }\n"
    "    function rcmp(a,b){ for(var i=0;i<a.length;i++){ if(a[i]!==b[i]) return a[i]>b[i]?1:-1; } return 0; }\n"
    "    var won=Object.create(null);\n"
    "    hits.forEach(function(h){ h.decl.forEach(function(dc){ if(dc.disabled) return; var r=rank(h,dc), cur=won[dc.property];\n"
    "      dc._rank=r; if(!cur||rcmp(r,cur)>0) won[dc.property]=r; }); });\n"
    "    hits.forEach(function(h){ h.decl.forEach(function(dc){ if(dc.disabled) return; var p=dc.property, k, w;\n"
    "      for(k=p;k;k=k.slice(0,Math.max(0,k.lastIndexOf('-')))) if((k===p||covers(k,p))&&(w=won[k])&&rcmp(dc._rank,w)<0) dc.overridden=true; }); });\n"
    "    hits.forEach(function(h){ h.decl.forEach(function(dc){ delete dc._rank; }); });\n"
    "    hits.sort(function(a,b){ var A=a.inline?1:0,B=b.inline?1:0; if(A!==B) return B-A;\n"
    "      var c=cmp(b.spec,a.spec); if(c) return c; return b.order-a.order||b.seq-a.seq; });\n"
    "    var res=hits.map(function(h){ return hide({selector:h.selector,specificity:h.spec.join(','),source:h.source,media:h.media,declarations:h.decl},'_at',h.at); });\n"
    "    try{ g.console.info(lbl(o)+'\\n'+res.map(function(r){ return r.selector+' ['+r.source+(r.media?' '+r.media:'')+'] {'+\n"
    "      r.declarations.map(function(x){ return (x.disabled?'-':x.overridden?'~':'')+x.property+': '+x.value+(x.important?' !important':''); }).join('; ')+'}'; }).join('\\n')||'(no rules)'); }catch(e){}\n"
    "    return res; });\n"
    /* The CSS panel: line i of its text stands for L[i], a rule or a declaration of rules(). */
    "  var L=[];\n"
    "  def('cssLines',function(a){ L=a; });\n"
    "  function declText(t){ var q=null,p=[],i,c; if(!t||/[{}\\n\\r]|\\/\\*|\\*\\/|\\\\$/.test(t)) return false;\n"
    "    for(i=0;i<t.length;i++){ c=t.charAt(i); if(c==='\\\\'){ i++; continue; } if(q){ if(c===q) q=null; continue; }\n"
    "      if(c==='\"'||c===\"'\") q=c; else if(c==='('||c==='[') p.push(c==='('?')':']'); else if(c===')'||c===']'){ if(p.pop()!==c) return false; } }\n"
    "    return !q&&!p.length&&split(t,';').every(function(x){ var k=x.indexOf(':'); return k>0&&NAME.test(x.slice(0,k).trim())&&!!x.slice(k+1).trim(); }); }\n"
    "  function open(T,a,b){ var t=blank(T.slice(a,b)).trimEnd(); return t&&!/[;{}]$/.test(t)?'; ':''; }\n"
    "  def('cssEdit',function(i,text,toggle){ var o=L[i], x=o&&o._at, S, T, a, b, n, e;\n"
    "    if(!x) return 'there is no rule or declaration on that line';\n"
    "    S=x.S; if(!S.set) return 'an @import of a <style> cannot be edited';\n"
    "    T=S.get(); if(T!==S.T) return 'the page changed this sheet: press Enter to read it again';\n"
    "    a=x.a; b=x.b; text=String(text).trim().replace(/[;\\s]+$/,'');\n"
    "    if(toggle){ if(x.rule) return 'only a declaration can be turned off';\n"
    "      if(x.off!==undefined) n=open(T,x.from,a)+x.off+';';\n"
    "      else{ n=T.slice(a,b); if(/\\/\\*|\\*\\//.test(n)) return 'a declaration with a comment inside cannot be turned off'; n='/* '+n+'; */'; }\n"
    "    } else if(!text){ if(x.rule) return 'type a declaration (property: value)'; n=''; }\n"
    "    else { if(!declText(text)) return 'not a declaration (property: value)';\n"
    "      if(x.rule){ e=b; while(e>a&&/\\s/.test(T.charAt(e-1))) e--; n=(e>a?open(T,a,b)||' ':'')+text+';'; a=b=e; }\n"
    "      else n=x.off!==undefined?open(T,x.from,a)+text+';':text; }\n"
    "    if(!x.rule&&x.off===undefined&&(toggle||!text)){ e=b; while(e<T.length&&/\\s/.test(T.charAt(e))) e++; if(T.charAt(e)===';') b=e+1; }\n"
    "    n=T.slice(0,a)+n+T.slice(b);\n"
    "    try{ S.set(n); if(!S.canon&&S!==null&&S.get().trim()!==n.trim()) return 'the page refused the change'; }catch(z){ return 'the page refused the change'; }\n"
    "    L=[]; return ''; });\n"
    "  function lbl(o){ var t=String(__dom.tagName(o._h)||o.tagName||'').toLowerCase(), c=String(o.className||'').split(/\\s+/).filter(Boolean);\n"
    "    return '<'+t+(o.id?'#'+o.id:'')+(c.length?'.'+c.join('.'):'')+'>'; }\n"
    "})()\n";

static int run(JSContext *ctx, const char *src, size_t len, const char *name) {
    JSValue r = jn_host_eval(ctx, src, len, name);
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}

/* __fbSheet(h[, text]): the CSS <link> h contributes, of any origin -- the tools read what the user
 * already sees -- or null; with text, that replaces it. */
static JSValue m_fb_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h;
    if (argc < 1 || jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    jd_opaque *o = jd_opaque_get(ctx);
    if (o == NULL || o->link_sheet == NULL) return JS_NULL;
    const char *set = NULL, *text = NULL;
    size_t sl = 0, len = 0;
    if (argc > 1 && (set = JS_ToCStringLen(ctx, &sl, argv[1])) == NULL) return JS_EXCEPTION;
    int st = o->link_sheet(o->link_sheet_ctx, h, JD_LS_TOOLS, set, sl, &text, &len);
    if (set != NULL) JS_FreeCString(ctx, set);
    return st == JD_LS_TEXT && text != NULL ? JS_NewStringLen(ctx, text, len) : JS_NULL;
}

jd_status jd_install_repl_api(js_context *ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    if (run(jsctx, JR_REPL_SHIM, sizeof JR_REPL_SHIM - 1, "<repl-api>") != 0) return JD_ERR_INTERNAL;
    JSValue g = JS_GetGlobalObject(jsctx);
    int rc = JS_SetPropertyStr(jsctx, g, "__fbSheet", JS_NewCFunction(jsctx, m_fb_sheet, "", 2));
    JS_FreeValue(jsctx, g);
    if (rc < 0) return JD_ERR_INTERNAL;
    return (run(jsctx, JR_RULES_SHIM, sizeof JR_RULES_SHIM - 1, "<repl-rules>") == 0) ? JD_OK : JD_ERR_INTERNAL;
}

jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    if (css == NULL) len = 0;
    if (len > JD_REPL_CSS_MAX) len = JD_REPL_CSS_MAX;
    JSValue global = JS_GetGlobalObject(jsctx);
    JSValue str = JS_NewStringLen(jsctx, (css != NULL) ? css : "", len);
    int rc = JS_SetPropertyStr(jsctx, global, "__replCss", str);
    JS_FreeValue(jsctx, global);
    return (rc >= 0) ? JD_OK : JD_ERR_INTERNAL;
}
