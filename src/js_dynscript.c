/*
 * js_dynscript -- see include/js_dynscript.h and spec/js_dynscript.md.
 */
#include "js_dynscript.h"

#include <string.h>

#include "js_dom_internal.h"
#include "js_native_internal.h"

/* Promise jobs one checkpoint may run; the rest wait for the host's own pump (js_pump_jobs). */
#define JDS_MAX_JOBS 20000

/* Dynamic <script> (HTML 4.12.1 "prepare the script element"): a script inserted by script runs
 * once, when it becomes connected -- an inline one synchronously, one with `src` on a later task.
 * This is the base of every lazy JS loader (webpack chunks, analytics, polyfill injectors).
 * A src loads through the SAME gated path as XHR (the parent re-applies the network policy; no
 * XHR means no network, and the script fires `error`), only as a JS MIME type, and a data: URL
 * needs no network at all. The fetch is ASYNC (a dead third-party host must not freeze the page):
 * an inserted script is async by default and runs when it arrives; `el.async = false` scripts
 * run in insertion order (HTML's "list of scripts that will execute in order as soon as
 * possible"). Modules go through import(). A throw is reported like any uncaught
 * error and never propagates into the inserting script. Bounds: 4096 started scripts. */
static const char JDS_SHIM[] =
    "(function(){ var g=__G, R=g.__scriptRun; delete g.__scriptRun; if(typeof __dom==='undefined'||typeof g.__wrap!=='function') return;"
    "  var Str=String, started={}, nstarted=0, MAXS=4096;"
    "  function lc(s){ return Str(s).toLowerCase(); }"
    "  function jsType(t){ t=lc(t==null?'':t).replace(/;.*$/,'').replace(/^\\s+|\\s+$/g,'');"
    "    return t===''||t==='text/javascript'||t==='application/javascript'||t==='text/ecmascript'"
    "      ||t==='application/ecmascript'||t==='application/x-javascript'||t==='text/jscript'; }"
    "  function connected(h){ var p=h, n=0; while(p!==null&&p!==undefined&&n++<100000){"
    "    var q=__dom.parent(p); if(q===null||q===undefined) return __dom.tagName(p)==='html'; p=q; } return false; }"
    "  function dataSrc(u){ var i=u.indexOf(','); if(i<0||lc(u.slice(0,5))!=='data:') return null;"
    "    var meta=u.slice(5,i), pl=u.slice(i+1), b64=/;base64$/i.test(meta);"
    "    try{ return { mime:lc(meta.replace(/;base64$/i,'').split(';')[0]), text:b64?Str(g.atob(pl)):decodeURIComponent(pl) }; }"
    "    catch(e){ return null; } }"
    /* The on<type> slot is one of the listeners dispatchEvent calls: calling it here too ran every onload twice. */
    "  function fire(el,type){ if(!el) return; try{ el.dispatchEvent(g.__evSet(g.__mkEvent(type,{}),{trusted:true})); }catch(e){} }"
    /* `top`: nothing of the page is on the stack, so the script ends in a microtask checkpoint, still inside
     * "execute the script element" (HTML 4.12.1.1): its promises see it as currentScript. */
    "  function exec(code,el,url,top){ var d=g.document, prev=d.currentScript;"
    "    try{ d.currentScript=el; R.run(code,url); }"
    "    catch(e){ g.__reportError(e); }"
    "    finally{ if(top) R.checkpoint(); d.currentScript=prev; if(g.__docWriteEnd) g.__docWriteEnd(el); } }"
    "  function inlineName(){ var u=Str(g.location.href), w=g.__conWhere?g.__conWhere(new Error('')):['','',1,0];"
    "    return u+' line '+(w[2]||1)+' > scriptElement'; }"
    "  var ordq=[];"
    "  function drainOrdered(){ while(ordq.length>0&&ordq[0].ready){ var it=ordq.shift();"
    "    if(it.body===null) fire(it.el,'error'); else { exec(it.body,it.el,it.url,true); fire(it.el,'load'); } } }"
    /* document.write (js_doc_write): a written <script src> blocks what follows it. */
    "  var blocking=false;"
    "  g.__scriptsBlocking=function(f){ var was=blocking; blocking=true; try{ f(); } finally{ blocking=was; } };"
    "  function text(r){ return r&&r.status>=200&&r.status<300&&/javascript|ecmascript/i.test(Str(r.contentType||''))?Str(r.body||''):null; }"
    "  function load(u,meta,cb,who,now){ var d=dataSrc(u);"
    "    if(d){ cb((jsType(d.mime)||d.mime==='text/plain')&&g.__intact(meta,d.text,u)?d.text:null); return; }"
    "    function got(r){ var t=text(r); return t!==null&&g.__intact(meta,r.bodyRaw||'',u)?t:null; }"
    "    if(typeof g.__netGet!=='function'){ cb(null); return; }"
    "    if(now){ cb(got(g.__netGet('script'+who,u))); return; } g.__netGet('script'+who,u,function(r){ cb(got(r)); }); }"
    /* An inline module that throws still fires load; one whose graph cannot be loaded fires error. */
    "  function settle(el,go,inline){ var p; try{ p=go(); }catch(e){ if(inline) g.__reportError(e); fire(el,'error'); return; }"
    "    Promise.resolve(p).then(function(){ fire(el,'load'); },function(e){ if(inline||(e&&e.name!=='TypeError')) g.__reportError(e); fire(el,inline?'load':'error'); }); }"
    "  function nonceOf(el){ var n=el.nonce; return typeof n==='string'&&n!==''?n:Str(__dom.getAttribute(el._h,'nonce')||''); }"
    /* Who asks, for the line that names the destination (rqm_take_ask): "+" = put there by a script, "=nonce". */
    "  function whoOf(el,put){ var n=el?nonceOf(el):''; return (put?'+':'')+(el&&g.__rpCode?g.__rpCode(__dom.getAttribute(el._h,'referrerpolicy')):'')+(/^[!-~]+$/.test(n)?'='+n:''); }"
    "  function metaOf(el){ var m=__dom.getAttribute(el._h,'integrity'); return m!==null&&m!==undefined?Str(m):typeof el.integrity==='string'?el.integrity:''; }"
    /* A module with integrity runs from the very bytes that were checked, once per address. */
    "  var checked=Object.create(null);"
    "  function moduleOf(el,url,meta){ var key=meta+' '+url; if(checked[key]) return checked[key];"
    "    return checked[key]=new Promise(function(ok,no){ load(url,meta,function(body){"
    "      if(body===null) no(new TypeError('Error resolving module')); else try{ ok(R.module(body,url)); }catch(e){ no(e); } },whoOf(el,true)); }); }"
    "  function refused(what,where){ if(g.console) g.console.error('Content-Security-Policy: The page\u2019s settings blocked '+what+' (script-src-elem) from being executed: '+where); }"
    "  function start(el){ var h=el._h; if(started[h]||nstarted>=MAXS||!connected(h)) return;"
    "    var type=__dom.getAttribute(h,'type'), mod=(type!==null&&lc(type)==='module');"
    "    if(!mod&&type!==null&&!jsType(type)) return;"
    "    if(__dom.getAttribute(h,'nomodule')!==null) return;"
    "    var src=__dom.getAttribute(h,'src');"
    "    if(src===null&&typeof el.src==='string'&&el.src!=='') src=el.src;"
    "    if(src===null||src===''){ if(src===''&&__dom.getAttribute(h,'src')!==null) return;"
    "      var code=(typeof el.text==='string'&&el.text!=='')?el.text:Str(__dom.textContent(h)||'');"
    "      if(code==='') return; started[h]=1; nstarted++;"
      "      if(g.__cspInline&&!g.__cspInline(code,nonceOf(el),!blocking)){ refused('an inline script','unsafe-inline'); return; }"
    "      if(mod){ g.__later(function(){ settle(el,function(){ return R.module(code,inlineName()); },true); },0); return; }"
    "      exec(code,el,inlineName(),false); return; }"
    "    started[h]=1; nstarted++;"
    "    var url; try{ url=new g.URL(src,g.location.href).href; }catch(e){ url=Str(src); }"
    "    if(g.__cspScript&&!g.__cspScript(url,nonceOf(el),!blocking)){ refused('a script',url); g.__later(function(){ fire(el,'error'); },0); return; }"
    /* HTML's "force async": a script created by script is async unless the page wrote async=false.
     * The written value lives in __async (js_reflect); the getter then keeps answering true. */
    "    if(el.__async===undefined) Object.defineProperty(el,'__async',{value:true,writable:true,configurable:true});"
    "    if(blocking&&!mod&&__dom.getAttribute(h,'async')===null&&__dom.getAttribute(h,'defer')===null){"
    "      load(url,metaOf(el),function(body){ if(body===null) fire(el,'error'); else { exec(body,el,url,false); fire(el,'load'); } },whoOf(el,false),true); return; }"
    "    var it=(!mod&&el.__async===false)?{el:el,url:url,ready:0,body:null}:null; if(it) ordq.push(it);"
    "    g.__later(function(){"
    "      var meta=metaOf(el);"
    "      if(mod){ settle(el,function(){ return meta===''?R.load(url):moduleOf(el,url,meta); },false); return; }"
    "      runSrc(el,url,meta,it,!blocking); },0); }"
    "  function runSrc(el,url,meta,it,put){ load(url,meta,function(body){ if(it){ it.ready=1; it.body=body; drainOrdered(); return; }"
    "    if(body===null){ fire(el,'error'); return; } exec(body,el,url,true); fire(el,'load'); },whoOf(el,put)); }"
    /* A parser-inserted <script async src> (tab.c): fetched without blocking the scripts after it,
     * run when it lands, its load/error fired on its own element. */
    "  function claim(src){ var L=g.document.getElementsByTagName('script');"
    "    for(var i=0;i<L.length&&i<4096;i++){ var h=L[i]._h; if(!started[h]&&__dom.getAttribute(h,'src')===src){ started[h]=1; nstarted++; return L[i]; } } return null; }"
    /* A parser-inserted blocking or deferred <script src> ran, or could not be had. */
    "  g.__parserScript=function(src,ok){ fire(claim(Str(src)),ok?'load':'error'); };"
    "  g.__startParserAsync=function(src,meta){ src=Str(src); var el=claim(src);"
    "    var url; try{ url=new g.URL(src,g.location.href).href; }catch(e){ url=src; }"
    "    runSrc(el,url,Str(meta||''),null,false); };"
    "  function scan(n,depth){ if(!n||depth>64) return;"
    "    if(n.nodeType===1&&n._h!==undefined){ if(lc(n.localName||n.tagName||'')==='script') start(n);"
    "      else if(__dom.firstChild(n._h)!==null&&typeof n.querySelectorAll==='function'){ var l=n.querySelectorAll('script');"
    "        for(var i=0;i<l.length&&i<1024;i++) start(l[i]); } } }"
    "  g.__scriptsInserted=function(nodes){ if(!nodes) return; for(var i=0;i<nodes.length;i++) scan(nodes[i],0); };"
    "})()";

static JSValue eval_as(JSContext *ctx, int argc, JSValueConst *argv, int flags) {
    size_t len = 0;
    if (argc < 2) return JS_ThrowTypeError(ctx, "2 arguments required");
    const char *code = JS_ToCStringLen(ctx, &len, argv[0]);
    if (code == NULL) return JS_EXCEPTION;
    const char *name = JS_ToCString(ctx, argv[1]);
    if (name == NULL) { JS_FreeCString(ctx, code); return JS_EXCEPTION; }
    JSEvalOptions eo = { JS_EVAL_OPTIONS_VERSION, flags, name, 1 };
    JSValue r = JS_Eval2(ctx, code, len, &eo);
    if ((flags & JS_EVAL_TYPE_MODULE) != 0 && !JS_IsException(r)) {
        char base[2048];                                 /* import.meta.url is the page's address */
        size_t n = strlen(name);
        const char *cut = strstr(name, " line ");
        if (cut != NULL) n = (size_t)(cut - name);
        if (n >= sizeof base) n = sizeof base - 1;
        memcpy(base, name, n);
        base[n] = '\0';
        JSValue meta = JS_GetImportMeta(ctx, (JSModuleDef *)JS_VALUE_GET_PTR(r));
        if (JS_IsException(meta) || JS_DefinePropertyValueStr(ctx, meta, "url", JS_NewString(ctx, base), JS_PROP_C_W_E) < 0)
            JS_FreeValue(ctx, JS_GetException(ctx));
        JS_FreeValue(ctx, meta);
        r = JS_EvalFunction(ctx, r);
    }
    JS_FreeCString(ctx, name);
    JS_FreeCString(ctx, code);
    return r;
}

/* run(code, name): a classic script, a program of its own. */
static JSValue m_run(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    JSValue r = eval_as(ctx, argc, argv, JS_EVAL_TYPE_GLOBAL);
    if (JS_IsException(r)) return r;
    JS_FreeValue(ctx, r);
    return JS_UNDEFINED;
}

/* module(code, name) -> the promise of its evaluation. */
static JSValue m_module(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self;
    return eval_as(ctx, argc, argv, JS_EVAL_TYPE_MODULE | JS_EVAL_FLAG_COMPILE_ONLY);
}

static JSValue m_checkpoint(JSContext *ctx, JSValueConst self, int argc, JSValueConst *argv) {
    (void)self; (void)argc; (void)argv;
    JSRuntime *rt = JS_GetRuntime(ctx);
    for (int n = 0; n < JDS_MAX_JOBS && JS_IsJobPending(rt); ++n) {
        JSContext *jc = NULL;
        int r = JS_ExecutePendingJob(rt, &jc);
        if (r == 0) break;
        if (r < 0 && jc != NULL) {
            JSValue ex = JS_GetException(jc);
            int stop = JS_IsUncatchableError(ex);        /* the task's time is over: let the host end it */
            if (stop) return JS_Throw(ctx, ex);
            JS_FreeValue(jc, ex);
        }
    }
    return JS_UNDEFINED;
}

void jds_parser_done(JSContext *ctx, const char *src, int ok) {
    if (ctx == NULL || src == NULL) return;
    JSValue g = JS_GetGlobalObject(ctx), f = JS_GetPropertyStr(ctx, g, "__parserScript");
    if (JS_IsFunction(ctx, f)) {
        JSValue a[2] = { JS_NewString(ctx, src), JS_NewBool(ctx, ok) }, r = JS_Call(ctx, f, JS_UNDEFINED, 2, a);
        if (JS_IsException(r)) JS_FreeValue(ctx, JS_GetException(ctx));
        JS_FreeValue(ctx, r);
        JS_FreeValue(ctx, a[0]);
    }
    JS_FreeValue(ctx, f);
    JS_FreeValue(ctx, g);
}

int jds_install(JSContext *ctx) {
    static const JSCFunctionListEntry FN[] = {
        JS_CFUNC_DEF("run", 2, m_run), JS_CFUNC_DEF("module", 2, m_module), JS_CFUNC_DEF("checkpoint", 0, m_checkpoint),
    };
    if (jd_install_intact(ctx) != 0) return -1;
    JSValue g = JS_GetGlobalObject(ctx), o = JS_NewObject(ctx);
    static const char load[] = "(function(u){ return import(u); })";
    int ok = !JS_IsException(o) && JS_SetPropertyFunctionList(ctx, o, FN, (int)(sizeof FN / sizeof FN[0])) >= 0
          && JS_SetPropertyStr(ctx, o, "load", jn_host_eval(ctx, load, sizeof load - 1, "<dyn-script>")) >= 0;
    if (JS_SetPropertyStr(ctx, g, "__scriptRun", o) < 0
        || JS_DefinePropertyValueStr(ctx, g, "__checkpoint", JS_NewCFunction(ctx, m_checkpoint, "", 0), JS_PROP_CONFIGURABLE) < 0) ok = 0;
    JS_FreeValue(ctx, g);
    JSValue r = ok ? jn_host_eval(ctx, JDS_SHIM, sizeof JDS_SHIM - 1, "<dyn-script>") : JS_EXCEPTION;
    if (JS_IsException(r)) { JS_FreeValue(ctx, JS_GetException(ctx)); return -1; }
    JS_FreeValue(ctx, r);
    return 0;
}
