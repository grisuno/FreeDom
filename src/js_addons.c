/*
 * js_addons -- see include/js_addons.h and spec/ext_prompt.md. Firefox's shape (AddonManagerWebAPI):
 * AddonManager, Addon and AddonInstall, all event targets or promises over one request table.
 */
#include "js_addons.h"

#include "addon_api.h"
#include "js_native_internal.h"

static const char JAM_SHIM[] =
    "(function(){ var g=__G, n=g.navigator, seq=0, wait={}, installs={}, MAX=64;\n"
    "  if(!n||!Array.isArray(g.__wsOps)) return;\n"
    "  function send(id,f){ if(g.__wsOps.length>=MAX) return false; for(var i=0;i<f.length;i++) if(/[\\x00-\\x1f\\x7f]/.test(f[i])) return false;\n"
    "    g.__wsOps.push([17,id,f.join('\\n')]); return true; }\n"
    "  function ask(f,map){ return new Promise(function(res,rej){ var id=++seq; wait[id]=function(a){ res(map(a)); };\n"
    "    if(!send(id,f)){ delete wait[id]; rej(new g.DOMException('The request is not valid','NotSupportedError')); } }); }\n"
    "  function ro(P,k,f){ Object.defineProperty(P,k,{get:f,enumerable:true,configurable:true}); }\n"
    "  function fn(P,k,f){ Object.defineProperty(P,k,{value:f,writable:true,enumerable:true,configurable:true}); }\n"
    "  function iface(name,Base){ var make=0, C={[name]:class extends Base { constructor(){ if(!make) throw new TypeError('Illegal constructor.'); super(); } }}[name];\n"
    "    Object.defineProperty(g,name,{value:C,writable:true,configurable:true,enumerable:false});\n"
    "    return { P:C.prototype, make:function(){ make=1; try{ return new C(); } finally{ make=0; } } }; }\n"
    "  var S=new WeakMap(), A=iface('Addon',Object), I=iface('AddonInstall',g.EventTarget), M=iface('AddonManager',g.EventTarget);\n"
    "  ['id','version','type','name','description','isEnabled','isActive','canUninstall'].forEach(function(k){ ro(A.P,k,function(){ return S.get(this)[k]; }); });\n"
    "  fn(A.P,'uninstall',({ uninstall(){ return ask(['uninstall',S.get(this).id],function(a){ return a[0]==='ok'; }); } }).uninstall);\n"
    "  fn(A.P,'setEnabled',({ setEnabled(value){ var s=S.get(this), on=!!value; return ask(['enable',s.id,on?'1':'0'],function(a){\n"
    "    if(a[0]!=='ok') throw new g.DOMException('The extension could not be changed','OperationError'); s.isEnabled=s.isActive=on; }); } }).setEnabled);\n"
    "  function fire(o,type,extra){ var e=new g.Event(type); if(extra) Object.keys(extra).forEach(function(k){ Object.defineProperty(e,k,{value:extra[k],enumerable:true}); }); o.dispatchEvent(e); }\n"
    "  ['state','error','progress','maxProgress'].forEach(function(k){ ro(I.P,k,function(){ return S.get(this)[k]; }); });\n"
    "  fn(I.P,'install',({ install(){ var o=this, s=S.get(o); if(s.id) return Promise.resolve();\n"
    "    s.id=++seq; return new Promise(function(res,rej){ s.res=res; s.rej=rej; installs[s.id]=o;\n"
    "      if(!send(s.id,['install',s.url,s.hash])){ delete installs[s.id]; s.state='STATE_DOWNLOAD_FAILED'; rej(new Error('Install failed')); return; }\n"
    "      s.state='STATE_DOWNLOADING'; fire(o,'onDownloadStarted'); }); } }).install);\n"
    "  fn(I.P,'cancel',({ cancel(){ return Promise.resolve(); } }).cancel);\n"
    "  var ID=/^[^\\n]{1,255}$/;\n"
    "  fn(M.P,'getAddonByID',({ getAddonByID(id){ id=String(id); if(!ID.test(id)) return Promise.resolve(null); return ask(['get',id],function(a){ if(a[0]!=='addon') return null;\n"
    "    var o=A.make(), on=a[3]==='1'; S.set(o,{id:a[1],version:a[2],type:'extension',name:a.slice(4).join(' '),description:'',isEnabled:on,isActive:on,canUninstall:true}); return o; }); } }).getAddonByID);\n"
    "  fn(M.P,'createInstall',({ createInstall(options){ options=options||{}; var o=I.make();\n"
    "    S.set(o,{id:0,url:String(options.url||''),hash:options.hash?String(options.hash):'',state:'STATE_AVAILABLE',error:null,progress:0,maxProgress:-1});\n"
    "    return Promise.resolve(o); } }).createInstall);\n"
    "  fn(M.P,'reportAbuse',({ reportAbuse(id){ return Promise.resolve(false); } }).reportAbuse);\n"
    "  fn(M.P,'sendAbuseReport',({ sendAbuseReport(id,data){ return Promise.reject(new Error('Not supported')); } }).sendAbuseReport);\n"
    "  ro(M.P,'abuseReportPanelEnabled',function(){ return false; });\n"
    "  var mgr=M.make();\n"
    "  function step(id,a){ var o=installs[id]; if(!o) return 0; var s=S.get(o);\n"
    "    function end(st,ev,err){ delete installs[id]; s.state=st; s.error=err||null; fire(o,ev); if(err===undefined) s.res(); else s.rej(new Error('Install failed')); }\n"
    "    switch(a[0]){\n"
    "      case 'progress': s.progress=Number(a[1])||0; s.maxProgress=Number(a[2])>0?Number(a[2]):-1; fire(o,'onDownloadProgress'); break;\n"
    "      case 'downloaded': s.state='STATE_DOWNLOADED'; fire(o,'onDownloadEnded'); s.state='STATE_INSTALLING'; fire(o,'onInstallStarted'); break;\n"
    "      case 'installed': end('STATE_INSTALLED','onInstallEnded'); break;\n"
    "      case 'cancelled': end('STATE_CANCELLED',s.state==='STATE_DOWNLOADING'?'onDownloadCancelled':'onInstallCancelled',null); break;\n"
    "      case 'failed': end('STATE_INSTALL_FAILED',s.state==='STATE_DOWNLOADING'?'onDownloadFailed':'onInstallFailed',a[1]||'ERROR_CORRUPT_FILE'); break;\n"
    "    } return 1; }\n"
    "  var prev=typeof g.__wsEvent==='function'?g.__wsEvent:null;\n"
    "  g.__wsEvent=function(id,kind,code,data){ if(kind!==11) return prev?prev.apply(this,arguments):0;\n"
    "    var a=String(data).split('\\n');\n"
    "    if(id===0){ if(a[0]!=='changed') return 0; fire(mgr,a[1],{id:a[2],needsRestart:false}); return 1; }\n"
    "    var w=wait[id]; if(w){ delete wait[id]; w(a); return 1; } return step(id,a); };\n"
    "  Object.defineProperty(Object.getPrototypeOf(n),'mozAddonManager',{get:function(){ return mgr; },enumerable:true,configurable:true});\n"
    "})()\n";

int jam_install(js_context *jc, const char *page_url) {
    if (!aap_origin_ok(page_url)) return 0;
    JSContext *ctx = (jc != NULL) ? (JSContext *)js_context_raw(jc) : NULL;
    if (ctx == NULL) return -1;
    JSValue r = jn_host_eval(ctx, JAM_SHIM, sizeof JAM_SHIM - 1, "<addons-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? 0 : -1;
}
