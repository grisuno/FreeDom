/*
 * js_media -- <video>/<audio> that really load on a trusted page (spec/media_probe.md): the bytes
 * come through the page's own parent-gated fetch, the container's metadata is read by media_probe,
 * and the HTML media events fire. Playback time advances on the page's timers; pixels are the
 * window's media pipeline's business (the worker never decodes). See include/js_media.h.
 */
#include "js_media.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "js_native_internal.h"
#include "js_sandbox.h"
#include "media_probe.h"
#include "quickjs.h"

/* N.probe(u8) -> [duration, width, height, hasVideo, hasAudio], or null for no known container. */
static JSValue n_probe(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 1) return JS_NULL;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[0]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    mpr_info in;
    if (mpr_probe(d, len, &in) != MPR_OK) return JS_NULL;
    JSValue r = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, r, 0, JS_NewFloat64(ctx, in.duration_s));
    JS_SetPropertyUint32(ctx, r, 1, JS_NewUint32(ctx, in.width));
    JS_SetPropertyUint32(ctx, r, 2, JS_NewUint32(ctx, in.height));
    JS_SetPropertyUint32(ctx, r, 3, JS_NewBool(ctx, in.has_video));
    JS_SetPropertyUint32(ctx, r, 4, JS_NewBool(ctx, in.has_audio));
    return r;
}

/* The hook rides as the native function's own data (never reachable from page script): a custom
 * class would need a class id per runtime, and a stale static id names another class in the next. */
typedef struct jm_hook { jm_frames_fn fn; void *ctx; } jm_hook;

/* N.frames(u8) -> [[seconds, w, h, ArrayBuffer ARGB32], ...] decoded by the trusted parent, or []. */
static JSValue n_frames(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                        int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    JSValue r = JS_NewArray(ctx);
    size_t hl = 0;
    uint8_t *hb = JS_GetArrayBuffer(ctx, &hl, data[0]);
    jm_hook h;
    if (JS_IsException(r) || hb == NULL || hl != sizeof h || argc < 1) return r;
    memcpy(&h, hb, sizeof h);
    if (h.fn == NULL) return r;
    size_t len = 0;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[0]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return r; }
    mf_set fr;
    if (h.fn(h.ctx, d, len, &fr) != 0) { mf_free(&fr); return r; }
    for (uint32_t i = 0; i < fr.n; ++i) {
        const mf_frame *f = &fr.f[i];
        JSValue e = JS_NewArray(ctx);
        JS_SetPropertyUint32(ctx, e, 0, JS_NewFloat64(ctx, (double)f->pts_us / 1e6));
        JS_SetPropertyUint32(ctx, e, 1, JS_NewUint32(ctx, f->w));
        JS_SetPropertyUint32(ctx, e, 2, JS_NewUint32(ctx, f->h));
        JS_SetPropertyUint32(ctx, e, 3, JS_NewArrayBufferCopy(ctx, f->argb, (size_t)f->w * f->h * 4u));
        JS_SetPropertyUint32(ctx, r, i, e);
    }
    mf_free(&fr);
    return r;
}

static const JSCFunctionListEntry NATIVES[] = {
    JS_CFUNC_DEF("probe", 1, n_probe),
};

/* HTML 4.8.11: the resource selection + fetch, readyState/networkState, the event sequence, and a
 * playback clock on timers (250 ms timeupdate). An unknown or failed resource is MEDIA_ERR_SRC_NOT_
 * SUPPORTED (4) with `error`. */
static const char JM_SHIM[] =
    "(function(){ var g=__G, N=g.__mediaN; if(typeof g.fetch!=='function') return;"
    "  function fire(el,t){ try{ el.dispatchEvent(new g.Event(t)); }catch(e){} }"
    "  function MediaError(c){ this.code=c; this.message=c===4?'MEDIA_ERR_SRC_NOT_SUPPORTED':''; }"
    "  MediaError.MEDIA_ERR_ABORTED=1; MediaError.MEDIA_ERR_NETWORK=2; MediaError.MEDIA_ERR_DECODE=3; MediaError.MEDIA_ERR_SRC_NOT_SUPPORTED=4;"
    "  Object.defineProperty(g,'MediaError',{value:MediaError,writable:true,configurable:true});"
    "  var KEY={}; class TimeRanges{ #r; constructor(k,r){ if(k!==KEY) throw new TypeError('Illegal constructor.'); this.#r=r; }"
    "    get length(){ return this.#r.length/2; }"
    "    #at(i,k){ i=i>>>0; if(i*2>=this.#r.length) throw new g.DOMException('Index out of range.','IndexSizeError'); return this.#r[i*2+k]; }"
    "    start(i){ return this.#at(i,0); } end(i){ return this.#at(i,1); } }"
    "  Object.defineProperty(TimeRanges.prototype,Symbol.toStringTag,{value:'TimeRanges',configurable:true});"
    "  Object.defineProperty(g,'TimeRanges',{value:TimeRanges,writable:true,configurable:true});"
    "  g.__timeRanges=function(a){ return new TimeRanges(KEY,a); };"
    "  function ranges(end){ return g.__timeRanges(end>0?[0,end]:[]); }"
    "  var FR=new WeakMap(); g.__mediaFrameOf=function(x){ var f=FR.get(x); return f?f():null; };"
    "  g.__mediaWire=function(el,h){ var st={gen:0,dur:NaN,w:0,h:0,rs:0,ns:0,err:null,t:0,paused:true,ended:false,clock:null,pend:[],fr:null,raw:null,fi:-1,fimg:null};"
    /* drawImage(video): the frame at currentTime (spec/media_frames.md), decoded when first asked for and
     * made an image once per change. */
    "    FR.set(el,function(){ if(st.rs<2||typeof g.__c2dFromARGB!=='function') return null;"
    "      if(st.raw){ var raw=st.raw; st.raw=null; try{ st.fr=N.frames(raw); }catch(e){} } var f=st.fr; if(!f||!f.length) return null;"
    "      var i=0, at=st.mse?st.mse.time():st.t; for(var k=1;k<f.length;k++) if(f[k][0]<=at+1e-6) i=k;"
    "      if(st.fi!==i){ st.fi=i; st.fimg=g.__c2dFromARGB(new Uint8Array(f[i][3]),f[i][1],f[i][2]); } return st.fimg; });"
    /* Runs while the wrapper is being built (no prototype yet): methods are looked up at call time. */
    "    function sa(n,v){ return Object.getPrototypeOf(el).setAttribute.call(el,n,v); }"
    "    function ro(n,get){ Object.defineProperty(el,n,{configurable:true,get:get}); }"
    "    ro('readyState',function(){ return st.rs; }); ro('networkState',function(){ return st.ns; });"
    "    ro('duration',function(){ return st.dur; }); ro('videoWidth',function(){ return st.w; }); ro('videoHeight',function(){ return st.h; });"
    "    ro('error',function(){ return st.err; }); ro('paused',function(){ return st.paused; }); ro('ended',function(){ return st.ended; });"
    "    ro('buffered',function(){ return st.mse?st.mse.buffered():ranges(st.rs>=1?st.dur:0); }); ro('seekable',function(){ return st.mse?st.mse.seekable():ranges(st.rs>=1?st.dur:0); });"
    "    ro('seeking',function(){ return !!st.seeking; });"
    "    ro('currentSrc',function(){ return st.url||''; });"
    "    Object.defineProperty(el,'currentTime',{configurable:true,get:function(){ return st.mse?st.mse.time():st.t; },set:function(v){ v=+v;"
    "      if(!isFinite(v)) return; if(st.mse){ st.mse.seek(v); return; } if(st.rs<1){ st.t=0; return; } st.t=Math.max(0,Math.min(v,isFinite(st.dur)?st.dur:v));"
    "      st.ended=false; fire(el,'seeking'); fire(el,'timeupdate'); fire(el,'seeked'); }});"
    "    function src(){ var s=el.getAttribute('src'); if(s!==null&&s!=='') return s;"
    "      var k=el.querySelectorAll?el.querySelectorAll('source'):[]; for(var i=0;i<k.length;i++){ var u=k[i].getAttribute('src');"
    "        var ty=k[i].getAttribute('type'); if(u&&(!ty||el.canPlayType(ty)!=='')) return u; } return null; }"
    "    function stop(){ if(st.clock!==null){ clearInterval(st.clock); st.clock=null; } }"
    "    function tick(){ if(st.paused) return; st.t=Math.round((st.t+0.25*(el.playbackRate||1))*1000)/1000;"
    "      if(isFinite(st.dur)&&st.t>=st.dur){ if(el.loop){ st.t=0; fire(el,'timeupdate'); return; }"
    "        st.t=st.dur; stop(); st.paused=true; st.ended=true; fire(el,'timeupdate'); fire(el,'pause'); fire(el,'ended'); return; }"
    "      fire(el,'timeupdate'); }"
    "    function playing(){ fire(el,'playing'); if(st.clock===null) st.clock=setInterval(tick,250);"
    "      var p=st.pend; st.pend=[]; p.forEach(function(f){ f[0](); }); }"
    "    function load(now){ var gen=++st.gen; stop(); if(st.mse) st.mse.detach(); st.seeking=false; var wasPlaying=!st.paused;"
    "      st.err=null; st.t=0; st.ended=false; st.dur=NaN; st.w=st.h=0; st.fr=st.raw=null; st.fi=-1; st.fimg=null;"
    "      if(st.rs>0){ st.rs=0; fire(el,'emptied'); }"
    "      var u=src(); if(u===null){ st.ns=3; return; }"
    "      var abs=u; try{ abs=new g.URL(u,g.location.href).href; }catch(e){} st.url=abs; st.idle=false;"
    "      st.ns=2; Promise.resolve().then(function(){ if(gen===st.gen) fire(el,'loadstart'); });"
    "      function fail(c){ if(gen!==st.gen) return; st.err=new MediaError(c>0?c:4); st.ns=3; fire(el,'error');"
    "        var p=st.pend; st.pend=[]; p.forEach(function(f){ f[1](new g.DOMException('The media resource is not supported.','NotSupportedError')); }); }"
    "      if(/^blob:/i.test(abs)&&g.__mseAttach){ st.paused=true; st.mse=g.__mseAttach(g.__objectUrl(u)||g.__objectUrl(abs),el,h,st,fail);"
    "        if(st.mse){ if(wasPlaying||el.autoplay) el.play().catch(function(){}); return; } }"
    "      if(!/^(https?|blob|data):/i.test(abs)){ Promise.resolve().then(fail); return; }"
    /* preload="none": nothing is fetched until the page plays it (HTML 4.8.11.5). */
    "      if(!now&&!wasPlaying&&!el.autoplay&&/^none$/i.test(el.getAttribute('preload')||'')){ st.ns=1; st.idle=true;"
    "        Promise.resolve().then(function(){ if(gen===st.gen) fire(el,'suspend'); }); return; }"
    "      new Promise(function(ok,no){ g.__netGet('media',abs,function(r){ if(r&&r.status>=200&&r.status<300&&r.bodyRaw) ok(r.bodyRaw); else no(0); }); }).then(function(b){ if(gen!==st.gen) return;"
    "        var m=N.probe(new Uint8Array(b)); if(!m){ fail(); return; }"
    "        st.dur=m[0]>0?m[0]:Infinity; st.w=m[1]; st.h=m[2]; st.rs=1;"
    "        if(m[3]) st.raw=new Uint8Array(b);"
    /* No engine for it (no MP4, too many players): the events and the clock still run, without a picture. */
    "        function silent(){ if(gen!==st.gen) return; st.mse=null; st.dur=m[0]>0?m[0]:Infinity; st.w=m[1]; st.h=m[2]; st.rs=1;"
    "          fire(el,'durationchange'); fire(el,'loadedmetadata');"
    "          st.rs=4; st.ns=1; fire(el,'loadeddata'); fire(el,'canplay'); fire(el,'canplaythrough');"
    "          if(!st.paused) playing(); else if(el.autoplay||wasPlaying) el.play(); }"
    "        st.rs=0; st.mse=g.__mseFile?g.__mseFile(new Uint8Array(b),m,el,h,st,fail,silent):null; if(!st.mse){ silent(); return; }"
    "        st.ns=1; if(st.paused&&!el.autoplay&&!wasPlaying) return; var p=st.pend; st.pend=[];"
    "        st.mse.play().then(function(){ p.forEach(function(f){ f[0](); }); },function(e){"
    "          if(!st.paused){ st.paused=true; fire(el,'pause'); } p.forEach(function(f){ f[1](e); }); }); },fail); }"
    "    el.load=function(){ load(); };"
    "    el.play=function(){ if(st.mse&&!st.err) return st.mse.play(); return new Promise(function(ok,no){"
    "      if(st.err){ no(new g.DOMException('The media resource is not supported.','NotSupportedError')); return; }"
    "      if(st.ended&&!el.loop){ st.t=0; st.ended=false; }"
    "      var was=st.paused; st.paused=false; if(was) fire(el,'play');"
    "      if(st.rs>=3){ ok(); playing(); } else { st.pend.push([ok,no]); if(st.idle) load(true); } }); };"
    "    el.pause=function(){ if(st.mse){ st.mse.pause(); return; } if(st.paused) return; st.paused=true; stop(); fire(el,'timeupdate'); fire(el,'pause'); };"
    "    Object.defineProperty(el,'src',{configurable:true,get:function(){ var v=el.getAttribute('src'); return v===null?'':v; },"
    "      set:function(v){ sa('src',String(v)); load(); }});"
    "    el.setAttribute=function(n,v){ sa(n,v); if(String(n).toLowerCase()==='src') load(); };"
    "    __G.__later(function(){ if(st.gen===0&&src()!==null) load(); },0);"
    "  };"
    /* A <video> the page never touches from script still loads: wrapping it is what wires it. */
    "  var seen={}; Object.defineProperty(g,'__mediaTouch',{value:function(h){ if(!seen[h]){ seen[h]=true; g.__wrap(h); } }});"
    /* An <audio> is not in the view: the first one derived wakes those of the markup. */
    "  var audio=false; Object.defineProperty(g,'__mediaTouchAudio',{value:function(){ if(audio) return; audio=true;"
    "    __dom.querySelectorAll(-1,'audio').forEach(function(h){ g.__wrap(h); }); }});"
    "})()";

void jm_touch(js_context *ctx, dom_node_id node) {
    JSContext *c = ctx != NULL ? (JSContext *)js_context_raw(ctx) : NULL;
    if (c == NULL) return;
    JSValue g = JS_GetGlobalObject(c), f = JS_GetPropertyStr(c, g, node == DOM_NODE_NONE ? "__mediaTouchAudio" : "__mediaTouch");
    if (JS_IsFunction(c, f)) {
        JSValue h = JS_NewInt32(c, (int32_t)node), r = JS_Call(c, f, JS_UNDEFINED, 1, &h);
        if (JS_IsException(r)) JS_FreeValue(c, JS_GetException(c));
        JS_FreeValue(c, r);
    }
    JS_FreeValue(c, f);
    JS_FreeValue(c, g);
}

jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    JSValue n = JS_NewObject(jsctx);
    if (JS_IsException(n)) return JD_ERR_INTERNAL;
    jm_hook hk = { frames, frames_ctx };
    JSValue hd = JS_NewArrayBufferCopy(jsctx, (const uint8_t *)&hk, sizeof hk);
    JSValue fn = JS_NewCFunctionData(jsctx, n_frames, 1, 0, 1, &hd);
    JS_FreeValue(jsctx, hd);
    JS_DefinePropertyValueStr(jsctx, n, "frames", fn, JS_PROP_CONFIGURABLE);
    JS_SetPropertyFunctionList(jsctx, n, NATIVES, (int)(sizeof NATIVES / sizeof NATIVES[0]));
    JSValue global = JS_GetGlobalObject(jsctx);
    JS_DefinePropertyValueStr(jsctx, global, "__mediaN", n, JS_PROP_CONFIGURABLE);
    JS_FreeValue(jsctx, global);
    JSValue r = jn_host_eval(jsctx, JM_SHIM, sizeof JM_SHIM - 1, "<media-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(jsctx, JS_GetException(jsctx));
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
