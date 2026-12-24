/*
 * js_console -- see include/js_console.h and spec/js_console.md.
 */
#include "js_console.h"

#include <string.h>

#include "freebug.h"
#include "js_native_internal.h"
#include "js_sandbox.h"

static const char JCN_SHIM[] =
    "(function(){ var g=__G, emit=g.__conEmit; delete g.__conEmit;\n"
    "  var O=Object, gopd=O.getOwnPropertyDescriptor, gpo=O.getPrototypeOf, keys=Reflect.ownKeys, isArr=Array.isArray, Str=String, Err=Error;\n"
    "  var call=Function.prototype.call.bind(Function.prototype.call), FTS=Function.prototype.toString, OTS=O.prototype.toString, STR=String.prototype;\n"
    "  var dISO=Date.prototype.toISOString, reS=RegExp.prototype.toString, SG=gopd(Err.prototype,'stack');\n"
    "  var mapE=Map.prototype.forEach, setE=Set.prototype.forEach, mapN=gopd(Map.prototype,'size').get, setN=gopd(Set.prototype,'size').get;\n"
    "  var isProxy=emit.isProxy, now=null, DEPTH=3, ITEMS=10, WIDE=100, MAXT=16384;\n"
    "  function native(f){ try{ return typeof f==='function'&&call(STR.indexOf,call(FTS,f),'[native code]')>=0; }catch(e){ return false; } }\n"
    "  /* The value a property has without running the page's code: a getter of its own is never called, because a\n"
    "   * getter that fires tells the page its console is being read. */\n"
    "  function val(o,k){ for(var p=o,n=0;p!==null&&n<32;n++){ if(isProxy(p)) return undefined; var d=gopd(p,k);\n"
    "      if(d){ if('value' in d) return d.value; if(p===o||!native(d.get)) return undefined; try{ return call(d.get,o); }catch(e){ return undefined; } }\n"
    "      p=gpo(p); } return undefined; }\n"
    "  /* Object.prototype.toString, unless the tag is a getter of the page. */\n"
    "  function tagOf(o){ for(var p=o,n=0;p!==null&&n<32;n++){ if(isProxy(p)) return ''; var d=gopd(p,Symbol.toStringTag); if(d){ if(!('value' in d)&&!native(d.get)) return ''; break; } p=gpo(p); }\n"
    "    try{ return call(OTS,o); }catch(e){ return ''; } }\n"
    "  function name(o){ var c=val(o,'constructor'), n=typeof c==='function'&&!isProxy(c)?gopd(c,'name'):null; return n&&typeof n.value==='string'?n.value:''; }\n"
    "  function quote(s){ return JSON.stringify(s.length>WIDE*10?s.slice(0,WIDE*10)+'\\u2026':s); }\n"
    "  function stackOf(e){ var d=gopd(e,'stack'); if(d) return typeof d.value==='string'?d.value:''; try{ return SG&&SG.get?Str(call(SG.get,e)||''):Str(val(e,'stack')||''); }catch(x){ return ''; } }\n"
    "  function isErr(o){ if(isProxy(o)) return false; var t=tagOf(o); if(t==='[object Error]'||t==='[object DOMException]') return true;\n"
    "    for(var p=gpo(o),n=0;p!==null&&n<16;n++){ if(isProxy(p)) return false; if(p===Err.prototype) return true; p=gpo(p); } return false; }\n"
    "  function errHead(e){ var n=val(e,'name'), m=val(e,'message'); n=n===undefined?'Error':Str(n); m=m===undefined?'':Str(m); return n&&m?n+': '+m:n||m; }\n"
    "  /* An error with its stack, where the stack does not already start with its message. */\n"
    "  function errText(e){ var h=errHead(e), s=hostless(stackOf(e)), c=val(e,'cause'); if(s&&s.indexOf(h)!==0) s=h+'\\n'+s;\n"
    "    s=s||h; if(c!==undefined&&c!==null) s+='\\nCaused by: '+(typeof c==='object'&&isErr(c)&&c!==e?errHead(c):show(c,1)); return s; }\n"
    "  /* The frames of the page: the ones of the host (<shim>:1:38) say nothing to it. */\n"
    "  function hostless(s){ return s.split('\\n').filter(function(l){ return l!==''&&!/(^|@|\\()<[a-z -]+>[: ]/.test(l); }).join('\\n'); }\n"
    "  function el(o){ var i=o.getAttribute('id'), c=o.getAttribute('class'), s='<'+Str(o.localName); if(i) s+='#'+i;\n"
    "    if(c) s+='.'+c.trim().split(/\\s+/).slice(0,4).join('.'); return s+'>'; }\n"
    "  function prop(k){ return typeof k==='symbol'?Str(k):/^[A-Za-z_$][\\w$]*$/.test(k)?k:quote(k); }\n"
    "  function show(v,depth,seen){\n"
    "    var t=typeof v;\n"
    "    if(t==='string') return quote(v); if(t==='bigint') return Str(v)+'n'; if(t==='number') return O.is(v,-0)?'-0':Str(v);\n"
    "    if(t==='function'){ if(isProxy(v)) return 'Proxy {  }'; var src=''; try{ src=call(FTS,v); }catch(e){} var n=gopd(v,'name'); n=n&&typeof n.value==='string'?n.value:'';\n"
    "      return /^class\\b/.test(src)?'class '+(n||'{\\u2026}'):(/^async\\b/.test(src)?'async ':'')+'function '+n+'()'; }\n"
    "    if(t!=='object'||v===null) return Str(v);\n"
    "    if(isProxy(v)) return 'Proxy { \\u2026 }';\n"
    "    if(v===g) return 'Window'; if(v===g.document) return 'HTMLDocument';\n"
    "    var h=gopd(v,'_h'); if(h&&typeof h.value==='number'&&h.value>=0&&val(v,'getAttribute')&&val(v,'nodeType')===1) return el(v);\n"
    "    if(isErr(v)) return errHead(v);\n"
    "    var tag=tagOf(v), cls=name(v)||'Object';\n"
    "    if(tag==='[object Date]') try{ return 'Date '+call(dISO,v); }catch(e){ return 'Invalid Date'; }\n"
    "    if(tag==='[object RegExp]') try{ return call(reS,v); }catch(e){}\n"
    "    if(tag==='[object Text]') return '#text '+quote(Str(v.data));\n"
    "    seen=seen||[]; if(seen.indexOf(v)>=0) return '\\u21ba '+cls; \n"
    "    var out=[], left=0, list=isArr(v)||(/Array\\]$/.test(tag)&&ArrayBuffer.isView(v)), size='', i;\n"
    "    seen=seen.concat([v]);\n"
    "    if(tag==='[object Map]'||tag==='[object Set]') try{ var m=tag==='[object Map]', cnt=call(m?mapN:setN,v); size='('+cnt+')'; if(depth<=0) return cls+size;\n"
    "      call(m?mapE:setE,v,function(x,k){ if(out.length<ITEMS) out.push(m?show(k,depth-1,seen)+' \\u2192 '+show(x,depth-1,seen):show(x,depth-1,seen)); });\n"
    "      if(cnt>ITEMS) out.push((cnt-ITEMS)+' more\\u2026'); return cls+size+(m?' { ':' [ ')+out.join(', ')+(m?' }':' ]'); }catch(e){}\n"
    "    if(list){ var len=v.length; if(len===0) return cls+' []'; if(depth<=0) return '('+len+') [\\u2026]';\n"
    "      for(i=0;i<len&&i<ITEMS*(depth>=DEPTH?10:1);i++){ var d=gopd(v,i); out.push(!d?'<empty>':'value' in d?show(d.value,depth-1,seen):'Getter'); }\n"
    "      if(i<len) out.push((len-i)+' more\\u2026'); return cls+(len>1||cls!=='Array'?'('+len+')':'')+' [ '+out.join(', ')+' ]'; }\n"
    "    var ks; try{ ks=keys(v); }catch(e){ return cls; }\n"
    "    ks=ks.filter(function(k){ var d=gopd(v,k); return d&&d.enumerable; });\n"
    "    if(!ks.length) return cls+' {  }'; if(depth<=0) return cls==='Object'?'{\\u2026}':cls+' {\\u2026}';\n"
    "    for(i=0;i<ks.length&&i<ITEMS*(depth>=DEPTH?5:1);i++){ var p=gopd(v,ks[i]); out.push(prop(ks[i])+': '+('value' in p?show(p.value,depth-1,seen):p.get?'Getter':'Setter')); }\n"
    "    if(i<ks.length) out.push((ks.length-i)+' more\\u2026');\n"
    "    return cls+' { '+out.join(', ')+' }';\n"
    "  }\n"
    "  function text(v){ if(typeof v==='string') return v; try{ return typeof v==='object'&&v!==null&&!isProxy(v)&&isErr(v)?errText(v):show(v,DEPTH); }catch(e){ return '<unprintable>'; } }\n"
    "  /* Console 2.2: the substitutions of a first argument that is a string. */\n"
    "  function format(a){ if(typeof a[0]!=='string'||a.length<2) return a.map(text).join(' ');\n"
    "    var i=1, s=a[0].replace(/%(?:\\.(\\d+))?([sdifoOc%])/g,function(m,p,c){ if(c==='%') return '%'; if(i>=a.length) return m; var v=a[i++];\n"
    "      if(c==='c') return ''; if(c==='s') return typeof v==='object'?text(v):typeof v==='symbol'?Str(v):Str(v);\n"
    "      if(c==='d'||c==='i'){ var n=typeof v==='object'||typeof v==='symbol'?NaN:parseInt(v,10); return Str(n); }\n"
    "      if(c==='f'){ var f=typeof v==='object'||typeof v==='symbol'?NaN:parseFloat(v); return p!==undefined&&isFinite(f)?f.toFixed(Math.min(20,+p)):Str(f); }\n"
    "      return text(v); });\n"
    "    return [s].concat(a.slice(i).map(text)).join(' '); }\n"
    "  var depth=0;\n"
    "  function out(level,s,at){ s=Str(s); if(s.length>MAXT) s=s.slice(0,MAXT); if(depth>0){ var pad='  '.repeat(depth); s=pad+s.split('\\n').join('\\n'+pad); } emit(level,s,at===undefined?new Err().stack:at); }\n"
    "  var LOG=0, INFO=1, WARN=2, ERROR=3, DEBUG=4, counts=new Map(), timers=new Map();\n"
    "  function clock(){ return g.performance&&typeof g.performance.now==='function'?g.performance.now():Date.now(); }\n"
    "  function label(l){ return l===undefined?'default':Str(l); }\n"
    "  function cells(rows,cols){ var w=cols.map(function(c,i){ return Math.min(60,Math.max.apply(null,[c.length].concat(rows.map(function(r){ return r[i].length; })))); });\n"
    "    function line(r){ return '| '+r.map(function(x,i){ return x.length>w[i]?x.slice(0,w[i]-1)+'\\u2026':x+' '.repeat(w[i]-x.length); }).join(' | ')+' |'; }\n"
    "    return [line(cols),'|'+w.map(function(n){ return '-'.repeat(n+2); }).join('|')+'|'].concat(rows.map(line)).join('\\n'); }\n"
    "  var api={\n"
    "    log(){ out(LOG,format([].slice.call(arguments))); }, info(){ out(INFO,format([].slice.call(arguments))); }, warn(){ out(WARN,format([].slice.call(arguments))); },\n"
    "    error(){ out(ERROR,format([].slice.call(arguments))); }, exception(){ out(ERROR,format([].slice.call(arguments))); }, debug(){ out(DEBUG,format([].slice.call(arguments))); },\n"
    "    dir(o){ out(LOG,show(o,DEPTH)); }, dirxml(){ out(LOG,[].map.call(arguments,function(o){ return o&&typeof o==='object'&&!isProxy(o)&&val(o,'nodeType')===1?Str(o.outerHTML):text(o); }).join(' ')); },\n"
    "    assert(ok){ if(ok) return; var a=[].slice.call(arguments,1); out(ERROR,'Assertion failed'+(a.length?': '+format(a):'')); },\n"
    "    trace(){ var s=hostless(Str(new Err().stack)); out(LOG,'console.trace()'+(arguments.length?' '+format([].slice.call(arguments)):'')+(s?'\\n'+s:'')); },\n"
    "    group(){ out(LOG,'\\u25be '+(arguments.length?format([].slice.call(arguments)):'<no group label>')); if(depth<32) depth++; },\n"
    "    groupCollapsed(){ out(LOG,'\\u25be '+(arguments.length?format([].slice.call(arguments)):'<no group label>')); if(depth<32) depth++; }, groupEnd(){ if(depth>0) depth--; },\n"
    "    count(l){ l=label(l); if(counts.size>999&&!counts.has(l)) return; var n=(counts.get(l)||0)+1; counts.set(l,n); out(LOG,l+': '+n); },\n"
    "    countReset(l){ l=label(l); if(!counts.has(l)) out(WARN,'Counter \\u201c'+l+'\\u201d doesn\\u2019t exist.'); else counts.set(l,0); },\n"
    "    time(l){ l=label(l); if(timers.has(l)) out(WARN,'Timer \\u201c'+l+'\\u201d already exists.'); else if(timers.size<1000) timers.set(l,clock()); },\n"
    "    timeLog(l){ l=label(l); if(!timers.has(l)){ out(WARN,'Timer \\u201c'+l+'\\u201d doesn\\u2019t exist.'); return; } out(LOG,l+': '+Math.round(clock()-timers.get(l))+'ms'+[].slice.call(arguments,1).map(function(x){ return ' '+text(x); }).join('')); },\n"
    "    timeEnd(l){ l=label(l); if(!timers.has(l)){ out(WARN,'Timer \\u201c'+l+'\\u201d doesn\\u2019t exist.'); return; } out(LOG,l+': '+Math.round(clock()-timers.get(l))+'ms - timer ended'); timers.delete(l); },\n"
    "    table(data,only){ if(typeof data!=='object'||data===null||isProxy(data)){ out(LOG,text(data)); return; }\n"
    "      var cols=[], rows=[], ks=keys(data).filter(function(k){ return typeof k==='string'&&(gopd(data,k)||{}).enumerable; }).slice(0,1000), plain=false;\n"
    "      ks.forEach(function(k){ var r=gopd(data,k).value; if(typeof r==='object'&&r!==null&&!isProxy(r)) keys(r).forEach(function(c){ if(typeof c==='string'&&(gopd(r,c)||{}).enumerable&&cols.indexOf(c)<0&&cols.length<20) cols.push(c); }); else plain=true; });\n"
    "      if(isArr(only)) cols=only.map(Str).slice(0,20);\n"
    "      ks.forEach(function(k){ var r=gopd(data,k).value, o=typeof r==='object'&&r!==null&&!isProxy(r); rows.push([k].concat(cols.map(function(c){ var d=o?gopd(r,c):null; return d?'value' in d?text(d.value).split('\\n')[0]:'Getter':''; }),plain?[o?'':text(r).split('\\n')[0]]:[])); });\n"
    "      out(LOG,'console.table()\\n'+cells(rows,['(index)'].concat(cols,plain?['Values']:[]))); },\n"
    "    clear(){ depth=0; out(LOG,'Console was cleared.'); }, profile(){}, profileEnd(){}, timeStamp(){}\n"
    "  };\n"
    "  var con=O.create(O.create(O.prototype)); O.keys(api).forEach(function(k){ con[k]=api[k]; });\n"
    "  O.defineProperty(con,Symbol.toStringTag,{value:'console',configurable:true});\n"
    "  O.defineProperty(g,'console',{value:con,writable:true,configurable:true,enumerable:false});\n"
    "  /* What the host reports of an error nobody caught: its text and where it was thrown. */\n"
    "  g.__conError=function(prefix,ex){ var e=typeof ex==='object'&&ex!==null&&!isProxy(ex)&&isErr(ex), d=depth; depth=0;\n"
    "    try{ emit(ERROR,prefix+(e?errText(ex):text(ex)),e?stackOf(ex):''); }catch(x){} depth=d; };\n"
    "  /* [message, file, line, column] as window.onerror takes them. */\n"
    "  g.__conWhere=function(ex){ var e=typeof ex==='object'&&ex!==null&&!isProxy(ex)&&isErr(ex), l=e?hostless(stackOf(ex)).split('\\n'):[], m=null;\n"
    "    for(var i=0;i<l.length&&!m;i++) m=/^(?:\\s*at (?:.*\\()?|[^@]*@)?(.*?)(?: line \\d+ > \\w+)?:(\\d+):(\\d+)\\)?$/.exec(l[i]);\n"
    "    return [e?errHead(ex):'uncaught exception: '+text(ex),m?m[1]:'',m?+m[2]:0,m?+m[3]:0]; };\n"
    "})()\n";

int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col) {
    for (const char *p = stack; p != NULL && *p != '\0';) {
        if (js_loc_from_stack(p, file, cap, line, col) && file[0] != '\0' && file[0] != '<') {
            char *ev = strstr(file, " line ");          /* "page.js line 5 > eval": the place inside the page */
            if (ev != NULL) *ev = '\0';
            return 1;
        }
        p = strchr(p, '\n');
        if (p != NULL) ++p;
    }
    if (cap > 0) file[0] = '\0';
    *line = *col = 0;
    return 0;
}

/* emit(level, text, stack) */
static JSValue m_emit(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    fb_buffer *log = (fb_buffer *)JS_GetRuntimeOpaque(JS_GetRuntime(ctx));
    int32_t level = FB_LOG;
    size_t len = 0;
    if (log == NULL || argc < 3) return JS_UNDEFINED;   /* capture disabled: silent */
    if (JS_ToInt32(ctx, &level, argv[0]) < 0) return JS_EXCEPTION;
    const char *text = JS_ToCStringLen(ctx, &len, argv[1]);
    if (text == NULL) return JS_EXCEPTION;
    const char *stack = JS_IsString(argv[2]) ? JS_ToCString(ctx, argv[2]) : NULL;
    char file[FB_MAX_FILE_BYTES + 1];
    int line = 0, col = 0;
    int at = stack != NULL && jcn_page_frame(stack, file, sizeof file, &line, &col);
    (void)fb_buffer_push_loc(log, level, text, len, at ? file : NULL, line, col);
    if (stack != NULL) JS_FreeCString(ctx, stack);
    JS_FreeCString(ctx, text);
    return JS_UNDEFINED;
}

static JSValue m_is_proxy(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)ctx; (void)this_val;
    return JS_NewBool(ctx, argc > 0 && JS_IsProxy(argv[0]));
}

int jcn_install(JSContext *ctx) {
    JSValue g = JS_GetGlobalObject(ctx), f = JS_NewCFunction(ctx, m_emit, "", 3);
    int ok = !JS_IsException(f)
          && JS_SetPropertyStr(ctx, f, "isProxy", JS_NewCFunction(ctx, m_is_proxy, "", 1)) >= 0;
    if (JS_SetPropertyStr(ctx, g, "__conEmit", f) < 0) ok = 0;
    JS_FreeValue(ctx, g);
    JSValue r = ok ? jn_host_eval(ctx, JCN_SHIM, sizeof JCN_SHIM - 1, "<console>") : JS_EXCEPTION;
    if (JS_IsException(r)) { JS_FreeValue(ctx, JS_GetException(ctx)); return -1; }
    JS_FreeValue(ctx, r);
    return 0;
}
