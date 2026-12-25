/*
 * js_mse -- Media Source Extensions in the confined worker (spec/mse.md). See include/js_mse.h.
 */
#include "js_mse.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "fmp4.h"
#include "js_native_internal.h"
#include "js_sandbox.h"
#include "mp4_remux.h"
#include "quickjs.h"

#define US 1e6

typedef struct parser {
    f4_init  init;
    uint8_t *b;          /* bytes of a segment that is not complete yet */
    size_t   n, cap;
    uint64_t held;       /* what the parent last said this buffer stores */
    size_t   max;
} parser;

struct jme_state {
    jme_request_fn fn;
    void          *ctx;
    parser         p[MW_MAX_PLAYERS][MW_MAX_SB];
};

jme_state *jme_state_new(jme_request_fn fn, void *ctx) {
    jme_state *s = (jme_state *)calloc(1, sizeof *s);
    if (s != NULL) { s->fn = fn; s->ctx = ctx; }
    return s;
}

static void parser_reset(parser *p) { free(p->b); memset(p, 0, sizeof *p); }

void jme_state_free(jme_state *s) {
    if (s == NULL) return;
    for (int i = 0; i < MW_MAX_PLAYERS; ++i)
        for (int j = 0; j < MW_MAX_SB; ++j) parser_reset(&s->p[i][j]);
    free(s);
}

/* The state rides as the native functions' own data, out of the page's reach. */
static jme_state *state_of(JSContext *ctx, JSValueConst *data) {
    size_t n = 0;
    uint8_t *b = JS_GetArrayBuffer(ctx, &n, data[0]);
    jme_state *s = NULL;
    if (b != NULL && n == sizeof s) memcpy(&s, b, sizeof s);
    return s;
}

static int64_t to_us(JSContext *ctx, JSValueConst v) {
    double d = 0;
    if (JS_ToFloat64(ctx, &d, v) != 0) { JS_FreeValue(ctx, JS_GetException(ctx)); return 0; }
    if (!(d * US < (double)MW_MAX_TIME_US)) return MW_MAX_TIME_US;   /* NaN, Infinity */
    return d * US < -(double)MW_MAX_TIME_US ? -MW_MAX_TIME_US : (int64_t)llround(d * US);
}

/* [status, flags, position, [start, end, ...]] in seconds, or null without a parent. */
static JSValue rep_value(JSContext *ctx, const mw_rep *r) {
    JSValue a = JS_NewArray(ctx), g = JS_NewArray(ctx);
    for (uint32_t i = 0; i < r->n; ++i) {
        JS_SetPropertyUint32(ctx, g, 2 * i, JS_NewFloat64(ctx, (double)r->r[i].start_us / US));
        JS_SetPropertyUint32(ctx, g, 2 * i + 1, JS_NewFloat64(ctx, (double)r->r[i].end_us / US));
    }
    JS_SetPropertyUint32(ctx, a, 0, JS_NewInt32(ctx, r->status));
    JS_SetPropertyUint32(ctx, a, 1, JS_NewUint32(ctx, r->flags));
    JS_SetPropertyUint32(ctx, a, 2, JS_NewFloat64(ctx, (double)r->pos_us / US));
    JS_SetPropertyUint32(ctx, a, 3, g);
    return a;
}

/* N.req(op, player, sb, a, b): a and b are seconds for the timed operations, plain integers else. */
static JSValue n_req(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                     int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jme_state *s = state_of(ctx, data);
    uint32_t op = 0, pl = 0, sb = 0;
    if (s == NULL || s->fn == NULL || argc < 3 || JS_ToUint32(ctx, &op, argv[0]) != 0
        || JS_ToUint32(ctx, &pl, argv[1]) != 0 || JS_ToUint32(ctx, &sb, argv[2]) != 0) return JS_NULL;
    mw_req q = { .op = op, .player = pl, .sb = sb };
    int timed = op == MW_SEEK || op == MW_REMOVE;
    if (argc > 3) { if (timed) q.a = to_us(ctx, argv[3]); else (void)JS_ToInt64(ctx, &q.a, argv[3]); }
    if (argc > 4) { if (timed) q.b = to_us(ctx, argv[4]); else (void)JS_ToInt64(ctx, &q.b, argv[4]); }
    mw_rep r;
    if (!mw_req_ok(&q) || s->fn(s->ctx, &q, &r) != 0) return JS_NULL;
    if (op == MW_OPEN || op == MW_CLOSE) for (int i = 0; i < MW_MAX_SB; ++i) parser_reset(&s->p[pl][i]);
    if (op == MW_ADD_SB || op == MW_DROP_SB) {
        parser_reset(&s->p[pl][sb]);
        s->p[pl][sb].max = q.a == 1 ? MST_MAX_BYTES_VIDEO : MST_MAX_BYTES_AUDIO;
    }
    return rep_value(ctx, &r);
}

static int grow(parser *p, const uint8_t *d, size_t n) {
    if (n > SIZE_MAX / 2 - p->n) return -1;
    if (p->n + n > p->cap) {
        size_t nc = (p->n + n) * 2;
        uint8_t *b = (uint8_t *)realloc(p->b, nc);
        if (b == NULL) return -1;
        p->b = b;
        p->cap = nc;
    }
    memcpy(p->b + p->n, d, n);
    p->n += n;
    return 0;
}

typedef struct window { int64_t offset, from, to; } window;

/* Sends one complete segment; 0, or -1 when the stream must end in error. */
static int forward(jme_state *s, uint32_t pl, uint32_t sb, f4_kind kind, const f4_seg *g,
                   uint8_t *bytes, const window *w, mw_rep *rep) {
    mw_req q = { .op = MW_INIT, .player = pl, .sb = sb, .len = (uint32_t)g->len, .bytes = bytes };
    if (kind == F4_MEDIA) {
        q.op = MW_MEDIA;
        q.a = g->start_us + w->offset;
        q.b = g->end_us + w->offset;
        q.c = w->offset;
        if (q.a < 0) q.a = 0;
        if (q.b <= q.a || q.a >= w->to || q.b <= w->from) return 0;   /* outside the append window */
    }
    return s->fn(s->ctx, &q, rep) == 0 && rep->status == 0 ? 0 : -1;
}

/* N.append(player, sb, u8, timestampOffset, windowStart, windowEnd) ->
 * [status, inits, duration, width, height, video, audio, ranges] with status 0 ok, 1 quota (nothing
 * was taken), 2 decode error. */
static JSValue n_append(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                        int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jme_state *s = state_of(ctx, data);
    uint32_t pl = 0, sb = 0;
    size_t len = 0;
    if (s == NULL || argc < 6 || JS_ToUint32(ctx, &pl, argv[0]) != 0 || JS_ToUint32(ctx, &sb, argv[1]) != 0
        || pl >= MW_MAX_PLAYERS || sb >= MW_MAX_SB) return JS_NULL;
    uint8_t *d = JS_GetUint8Array(ctx, &len, argv[2]);
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    parser *p = &s->p[pl][sb];
    window w = { to_us(ctx, argv[3]), to_us(ctx, argv[4]), to_us(ctx, argv[5]) };
    int st = p->held + p->n + len > p->max ? 1 : 0, inits = 0;
    if (st == 0 && len > 0 && grow(p, d, len) != 0) st = 2;
    size_t at = 0;
    mw_rep rep;
    memset(&rep, 0, sizeof rep);
    while (st == 0) {
        f4_seg g;
        f4_kind k = f4_next(p->b + at, p->n - at, &p->init, &g);
        if (k == F4_MORE) break;
        if (k == F4_ERROR) { st = 2; break; }
        if (k != F4_SKIP && forward(s, pl, sb, k, &g, p->b + at, &w, &rep) != 0) { st = 2; break; }
        if (k == F4_INIT) inits++;
        at += g.len;
    }
    if (st == 2) p->n = 0;
    else if (at > 0) { memmove(p->b, p->b + at, p->n - at); p->n -= at; }
    mw_req q = { .op = MW_STATUS, .player = pl, .sb = sb };
    if (s->fn(s->ctx, &q, &rep) != 0) return JS_NULL;
    p->held = rep.bytes;
    int video = 0, audio = 0;
    for (int i = 0; i < p->init.n; ++i) { video |= p->init.t[i].video; audio |= p->init.t[i].audio; }
    JSValue a = JS_NewArray(ctx), rv = rep_value(ctx, &rep);
    JS_SetPropertyUint32(ctx, a, 0, JS_NewInt32(ctx, st));
    JS_SetPropertyUint32(ctx, a, 1, JS_NewInt32(ctx, inits));
    JS_SetPropertyUint32(ctx, a, 2, JS_NewFloat64(ctx, (double)p->init.duration_us / US));
    JS_SetPropertyUint32(ctx, a, 3, JS_NewUint32(ctx, p->init.width));
    JS_SetPropertyUint32(ctx, a, 4, JS_NewUint32(ctx, p->init.height));
    JS_SetPropertyUint32(ctx, a, 5, JS_NewBool(ctx, video));
    JS_SetPropertyUint32(ctx, a, 6, JS_NewBool(ctx, audio));
    JS_SetPropertyUint32(ctx, a, 7, JS_GetPropertyUint32(ctx, rv, 3));
    JS_FreeValue(ctx, rv);
    return a;
}

/* N.reset(player, sb): forgets a partial segment (SourceBuffer.abort). */
static JSValue n_reset(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                       int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jme_state *s = state_of(ctx, data);
    uint32_t pl = 0, sb = 0;
    if (s != NULL && argc >= 2 && JS_ToUint32(ctx, &pl, argv[0]) == 0 && JS_ToUint32(ctx, &sb, argv[1]) == 0
        && pl < MW_MAX_PLAYERS && sb < MW_MAX_SB) s->p[pl][sb].n = 0;
    return JS_UNDEFINED;
}

/* N.remux(u8, audio): one track of a progressive MP4 as a fragmented stream (spec/mp4_remux.md), or
 * null when there is none. */
static JSValue n_remux(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    size_t len = 0, n = 0;
    uint8_t *d = argc > 0 ? JS_GetUint8Array(ctx, &len, argv[0]) : NULL, *o = NULL;
    if (d == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    if (mrx_track(d, len, argc > 1 && JS_ToBool(ctx, argv[1]) > 0 ? MRX_AUDIO : MRX_VIDEO, &o, &n) != MRX_OK) return JS_NULL;
    JSValue r = JS_NewUint8ArrayCopy(ctx, o, n);
    free(o);
    return r;
}

/* N.file(player, sb, u8, seconds) -> its ranges, or null when the engine refused it. */
static JSValue n_file(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                      int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jme_state *s = state_of(ctx, data);
    mw_req q = { .op = MW_FILE };
    size_t len = 0;
    if (s == NULL || s->fn == NULL || argc < 4 || JS_ToUint32(ctx, &q.player, argv[0]) != 0
        || JS_ToUint32(ctx, &q.sb, argv[1]) != 0) return JS_NULL;
    q.a = to_us(ctx, argv[3]);
    q.bytes = JS_GetUint8Array(ctx, &len, argv[2]);
    if (q.bytes == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return JS_NULL; }
    q.len = len <= MW_MAX_FILE ? (uint32_t)len : 0;
    mw_rep r;
    if (!mw_req_ok(&q) || s->fn(s->ctx, &q, &r) != 0 || r.status != 0) return JS_NULL;
    JSValue v = rep_value(ctx, &r), g = JS_GetPropertyUint32(ctx, v, 3);
    JS_FreeValue(ctx, v);
    return g;
}

/* Operation codes are mw_op's. attach() returns what js_media drives an element through. */
static const char JME_SHIM[] =
    "(function(){ var g=__G, N=g.__mseN, ET=g.EventTarget; delete g.__mseN;\n"
    "  if(typeof ET!=='function'||typeof g.fetch!=='function') return;\n"
    "  var OPEN=1,CLOSE=2,ADD=3,DROP=4,REMOVE=7,PLAY=8,PAUSE=9,SEEK=10,EOS=11,LEVEL=12,STATUS=13;\n"
    "  var PLAYING=1, ENDED=4, SEEKING=8, MAX=8, MAXSB=4;\n"
    "  var every=g.setInterval.bind(g), stopEvery=g.clearInterval.bind(g), perf=g.performance;\n"
    "  function now(){ return perf.now()/1000; }\n"
    "  var P=new WeakMap(), KEY={}, used=[], active=false;\n"
    /* Sticky user activation: what lets a page start sound (HTML 4.8.11.8, Firefox's policy). */
    "  ['mousedown','keydown','click'].forEach(function(t){ g.addEventListener(t,function(e){ if(e&&e.isTrusted) active=true; },true); });\n"
    "  function dex(m,n){ return new g.DOMException(m,n); }\n"
    "  function fire(t,n){ try{ t.dispatchEvent(new g.Event(n)); }catch(e){} }\n"
    "  function soon(f){ g.__later(f,0); }\n"
    "  function of(o,n){ var p=P.get(o); if(!p||p.iface!==n) throw new TypeError(\"'\"+n+\"' member used on an object that does not implement it.\"); return p; }\n"
    "  function ranges(a){ return g.__timeRanges(a); }\n"
    "  function meet(a,b){ var r=[]; for(var i=0;i<a.length;i+=2) for(var j=0;j<b.length;j+=2){\n"
    "      var s=Math.max(a[i],b[j]), e=Math.min(a[i+1],b[j+1]); if(s<e) r.push(s,e); } return r; }\n"
    "  function handlers(C,n,names){ names.forEach(function(t){ Object.defineProperty(C.prototype,'on'+t,{configurable:true,enumerable:true,\n"
    "    get:function(){ return of(this,n)['on'+t]||null; },\n"
    "    set:function(f){ var p=of(this,n), had=('on'+t) in p; p['on'+t]=typeof f==='function'?f:null;\n"
    "      if(!had) this.addEventListener(t,function(e){ var h=p['on'+t]; if(h) h.call(this,e); }); }}); }); }\n"
    "  function getters(C,n,o){ for(var k in o) (function(k,f){ Object.defineProperty(C.prototype,k,{configurable:true,enumerable:true,get:function(){ return f(of(this,n),this); }}); })(k,o[k]); }\n"
    /* What is decoded: H.264 and AAC in MP4. Everything else is an honest no. */
    "  function kinds(t){ var m=/^\\s*(video|audio)\\/mp4\\s*(;.*)?$/i.exec(String(t)); if(!m) return null;\n"
    "    var w=/;\\s*width\\s*=\\s*(\\d+)/i.exec(m[2]||''), c=/;\\s*codecs\\s*=\\s*(?:\"([^\"]*)\"|([^;\\s]*))/i.exec(m[2]||''); if(w&&+w[1]>4096) return null;\n"
    "    var r={video:m[1].toLowerCase()==='video',audio:m[1].toLowerCase()==='audio'}; if(!c) return r;\n"
    "    r.video=r.audio=false; var ok=(c[1]||c[2]||'').split(',').every(function(x){ x=x.trim();\n"
    "      if(/^avc[13]\\.[0-9a-f]{6}$/i.test(x)) return r.video=true; if(/^mp4a\\.(40\\.(2|02|5|05|29)|67)$/i.test(x)) return r.audio=true; return false; });\n"
    "    return ok&&(r.video||r.audio)&&!(m[1].toLowerCase()==='audio'&&r.video)?r:null; }\n"
    "  g.__mseTypeOk=function(t){ return kinds(t)!==null; };\n"
    "  class SourceBufferList extends ET{ constructor(k,a){ if(k!==KEY) throw new TypeError('Illegal constructor.'); super(); P.set(this,{iface:'SourceBufferList',a:a}); }\n"
    "    [Symbol.iterator](){ return of(this,'SourceBufferList').a.slice()[Symbol.iterator](); } }\n"
    "  getters(SourceBufferList,'SourceBufferList',{length:function(p){ return p.a.length; }}); handlers(SourceBufferList,'SourceBufferList',['addsourcebuffer','removesourcebuffer']);\n"
    "  for(var ix=0;ix<MAXSB;ix++) (function(i){ Object.defineProperty(SourceBufferList.prototype,String(i),{configurable:true,enumerable:true,get:function(){ return of(this,'SourceBufferList').a[i]; }}); })(ix);\n"
    "  function bytes(d){ if(d instanceof ArrayBuffer) return new Uint8Array(d);\n"
    "    if(ArrayBuffer.isView(d)) return new Uint8Array(d.buffer,d.byteOffset,d.byteLength);\n"
    "    throw new TypeError('SourceBuffer.appendBuffer: Argument 1 is not an ArrayBuffer or a view.'); }\n"
    "  function live(b){ var p=of(b,'SourceBuffer'); if(!p.ms) throw dex('This SourceBuffer has been removed.','InvalidStateError');\n"
    "    if(p.updating) throw dex('The SourceBuffer is updating.','InvalidStateError'); return p; }\n"
    "  function begin(b,p){ p.updating=true; var gen=++p.gen; soon(function(){ if(p.gen===gen) fire(b,'updatestart'); }); return gen; }\n"
    "  function finish(b,p,gen,err){ soon(function(){ if(p.gen!==gen) return; p.updating=false; if(err) fire(b,'error'); else fire(b,'update'); fire(b,'updateend');\n"
    "    if(p.ms){ var m=P.get(p.ms); if(err) end(p.ms,m,'decode'); if(m.att) m.att.poll(true); } }); }\n"
    "  class SourceBuffer extends ET{ constructor(k,ms,id,kd){ if(k!==KEY) throw new TypeError('Illegal constructor.'); super();\n"
    "      P.set(this,{iface:'SourceBuffer',ms:ms,id:id,kd:kd,updating:false,r:[],offset:0,from:0,to:Infinity,mode:'segments',ready:false,gen:0}); }\n"
    "    appendBuffer(d){ var b=bytes(d), p=live(this), m=P.get(p.ms); reopen(p.ms,m);\n"
    "      var r=N.append(m.id,p.id,b,p.offset,p.from,p.to);\n"
    "      if(r&&r[0]===1) throw dex('The quota has been exceeded.','QuotaExceededError');\n"
    "      var gen=begin(this,p), bad=!r||r[0]===2;\n"
    "      if(r){ p.r=r[7]; if(r[1]>0){ p.ready=true; m.seen(r[2],r[3],r[4]); } }\n"
    "      finish(this,p,gen,bad); }\n"
    "    abort(){ var p=of(this,'SourceBuffer'); if(!p.ms||P.get(p.ms).state!=='open') throw dex('The MediaSource is not open.','InvalidStateError');\n"
    "      N.reset(P.get(p.ms).id,p.id); p.from=0; p.to=Infinity;\n"
    "      if(p.updating){ p.gen++; p.updating=false; fire(this,'abort'); fire(this,'updateend'); } }\n"
    "    remove(s,e){ s=+s; e=+e; var p=live(this), m=P.get(p.ms); if(!(s>=0)||!(e>s)) throw new TypeError('SourceBuffer.remove: invalid range.');\n"
    "      reopen(p.ms,m); var gen=begin(this,p), r=N.req(REMOVE,m.id,p.id,s,e); if(r) p.r=r[3]; finish(this,p,gen,false); }\n"
    "    changeType(t){ live(this); if(!kinds(t)) throw dex('Type not supported: '+t,'NotSupportedError'); } }\n"
    "  getters(SourceBuffer,'SourceBuffer',{updating:function(p){ return p.updating; },\n"
    "    buffered:function(p){ if(!p.ms) throw dex('This SourceBuffer has been removed.','InvalidStateError'); return ranges(p.r); }});\n"
    "  [['timestampOffset','offset',function(v){ return isFinite(v); }],['appendWindowStart','from',function(v,p){ return v>=0&&v<p.to; }],['appendWindowEnd','to',function(v,p){ return v>p.from; }]].forEach(function(d){\n"
    "    Object.defineProperty(SourceBuffer.prototype,d[0],{configurable:true,enumerable:true,get:function(){ return of(this,'SourceBuffer')[d[1]]; },\n"
    "      set:function(v){ v=+v; var p=live(this); if(!d[2](v,p)) throw new TypeError('SourceBuffer.'+d[0]+': invalid value.'); p[d[1]]=v; }}); });\n"
    "  Object.defineProperty(SourceBuffer.prototype,'mode',{configurable:true,enumerable:true,get:function(){ return of(this,'SourceBuffer').mode; },\n"
    "    set:function(v){ var p=live(this); if(v==='segments'||v==='sequence') p.mode=v; }});\n"
    "  handlers(SourceBuffer,'SourceBuffer',['updatestart','update','updateend','error','abort']);\n"
    "  function reopen(ms,m){ if(m.state==='ended'){ m.state='open'; N.req(EOS,m.id,0,0); fire(ms,'sourceopen'); } }\n"
    "  function end(ms,m,err){ if(m.state!=='open') return; m.state='ended'; fire(ms,'sourceended');\n"
    "    if(err){ if(m.att) m.att.fail(err==='network'?2:3); return; }\n"
    "    var top=0; m.bufs.forEach(function(b){ var r=P.get(b).r; if(r.length) top=Math.max(top,r[r.length-1]); });\n"
    "    N.req(EOS,m.id,0,1); if(top>0&&top!==m.dur) setDur(m,top); if(m.att) m.att.poll(true); }\n"
    "  function setDur(m,v){ if(m.dur===v) return; m.dur=v; if(m.att) m.att.duration(v); }\n"
    "  class MediaSource extends ET{ constructor(){ super(); var m={iface:'MediaSource',state:'closed',dur:NaN,bufs:[],id:-1,att:null}, self=this;\n"
    "      P.set(this,m); m.list=new SourceBufferList(KEY,m.bufs); m.w=m.h=0;\n"
    "      m.seen=function(d,w,h){ if(m.dur!==m.dur) setDur(m,d>0?d:Infinity); if(w>0){ m.w=w; m.h=h; if(m.att) m.att.size(w,h); } }; }\n"
    "    static isTypeSupported(t){ return kinds(t)!==null; }\n"
    "    addSourceBuffer(t){ var m=of(this,'MediaSource'); t=String(t); if(t==='') throw new TypeError('MediaSource.addSourceBuffer: empty type.');\n"
    "      var kd=kinds(t); if(!kd) throw dex('Type not supported: '+t,'NotSupportedError');\n"
    "      if(m.state!=='open') throw dex('The MediaSource is not open.','InvalidStateError');\n"
    "      var id=0; while(m.bufs.some(function(b){ return P.get(b).id===id; })) id++;\n"
    "      if(id>=MAXSB) throw dex('Too many SourceBuffers.','QuotaExceededError');\n"
    "      var r=N.req(ADD,m.id,id,kd.video?1:0); if(!r||r[0]!==0) throw dex('No media engine.','NotSupportedError');\n"
    "      var b=new SourceBuffer(KEY,this,id,kd); m.bufs.push(b); fire(m.list,'addsourcebuffer'); return b; }\n"
    "    removeSourceBuffer(b){ var m=of(this,'MediaSource'), i=m.bufs.indexOf(b); if(i<0) throw dex('Not a SourceBuffer of this MediaSource.','NotFoundError');\n"
    "      var p=P.get(b); if(p.updating){ p.gen++; p.updating=false; fire(b,'abort'); fire(b,'updateend'); }\n"
    "      N.req(DROP,m.id,p.id); p.ms=null; m.bufs.splice(i,1); fire(m.list,'removesourcebuffer'); }\n"
    "    endOfStream(e){ var m=of(this,'MediaSource'); if(m.state!=='open'||m.bufs.some(function(b){ return P.get(b).updating; })) throw dex('The MediaSource is not open or is updating.','InvalidStateError');\n"
    "      end(this,m,e); }\n"
    "    setLiveSeekableRange(s,e){ of(this,'MediaSource').live=[+s,+e]; }\n"
    "    clearLiveSeekableRange(){ of(this,'MediaSource').live=null; } }\n"
    "  getters(MediaSource,'MediaSource',{readyState:function(m){ return m.state; },sourceBuffers:function(m){ return m.list; },activeSourceBuffers:function(m){ return m.list; }});\n"
    "  Object.defineProperty(MediaSource.prototype,'duration',{configurable:true,enumerable:true,get:function(){ var m=of(this,'MediaSource'); return m.state==='closed'?NaN:m.dur; },\n"
    "    set:function(v){ v=+v; var m=of(this,'MediaSource'); if(!(v>=0)) throw new TypeError('MediaSource.duration: invalid value.');\n"
    "      if(m.state!=='open'||m.bufs.some(function(b){ return P.get(b).updating; })) throw dex('The MediaSource is not open or is updating.','InvalidStateError'); setDur(m,v); }});\n"
    "  handlers(MediaSource,'MediaSource',['sourceopen','sourceended','sourceclose']);\n"
    "  [MediaSource,SourceBuffer,SourceBufferList].forEach(function(C){ Object.defineProperty(C.prototype,Symbol.toStringTag,{value:C.name,configurable:true}); Object.defineProperty(g,C.name,{value:C,writable:true,configurable:true}); });\n"
    /* attach(url, el, handle, st, fail): st is js_media's state of the element. null = not a MediaSource. */
    "  g.__mseAttach=function(ms,el,h,st,fail){ var m=P.get(ms); if(!m||m.iface!=='MediaSource'||m.state!=='closed') return null;\n"
    "    var id=0; while(used[id]) id++; if(id>=MAX) return null; var r=N.req(OPEN,id,0,h); if(!r||r[0]!==0) return null;\n"
    "    used[id]=true; m.id=id; var pos=0, at=now(), flags=0, dirty=true, last=-1, loaded=false, level='', timer, pend=[];\n"
    "    function rate(){ var v=+el.playbackRate; return v>0&&v<=16?v:1; }\n"
    "    function take(r){ if(!r) return; flags=r[1]; pos=r[2]; at=now(); }\n"
    "    function buffered(){ var r=null; m.bufs.forEach(function(b){ var x=P.get(b).r; if(m.state==='ended'&&x.length&&m.dur>x[x.length-1]){ x=x.slice(); x[x.length-1]=m.dur; } r=r===null?x:meet(r,x); }); return r||[]; }\n"
    "    function time(){ if(!(flags&PLAYING)) return pos; var t=pos+Math.max(0,now()-at)*rate(), b=buffered();\n"
    "      for(var i=0;i<b.length;i+=2) if(pos>=b[i]-0.15&&pos<=b[i+1]) t=Math.min(t,b[i+1]); return m.dur<t?m.dur:t; }\n"
    "    function setLevel(){ var v=el.muted?0:Math.round(1000*Math.max(0,Math.min(1,+el.volume||0))), q=Math.round(1000*rate()), k=v+'/'+q; if(k!==level){ level=k; take(N.req(LEVEL,id,0,v,q)); } }\n"
    "    function state(){ if(!m.bufs.length||m.bufs.some(function(b){ return !P.get(b).ready; })) return 0;\n"
    "      var b=buffered(), t=time(); if(st.ended) return 2; for(var i=0;i<b.length;i+=2) if(t>=b[i]-0.15&&t<b[i+1]){ var a=b[i+1]-t; if(m.state==='ended'&&b[i+1]>=m.dur-0.2) return 4; return a>3?4:a>0.2?3:2; } return 1; }\n"
    "    function settle(){ var p=pend; pend=[]; p.forEach(function(x){ x[0](); }); }\n"
    "    function poll(force){ if(st.mse!==A) return; if(force) dirty=true; if(st.paused&&!st.seeking&&!dirty) return; dirty=false; setLevel();\n"
    "      take(N.req(STATUS,id,0)); var s=state(), old=st.rs; if(s===0&&old===0) return;\n"
    "      if(old===0){ st.rs=1; fire(el,'durationchange'); if(m.w>0) fire(el,'resize'); fire(el,'loadedmetadata'); old=1; if(s>1) dirty=true; }\n"
    "      if(st.seeking&&!(flags&SEEKING)&&s>=2){ st.seeking=false; fire(el,'timeupdate'); fire(el,'seeked'); }\n"
    "      st.rs=s; if(s>=2&&!loaded){ loaded=true; fire(el,'loadeddata'); }\n"
    "      if(old<3&&s>=3){ fire(el,'canplay'); if(!st.paused){ settle(); fire(el,'playing'); } }\n"
    "      if(old<4&&s>=4) fire(el,'canplaythrough');\n"
    "      if(old>=3&&s<3&&!st.paused&&!(flags&ENDED)) fire(el,'waiting');\n"
    "      var t=time(); if(Math.abs(t-last)>=0.2){ last=t; fire(el,'timeupdate'); }\n"
    "      if((flags&ENDED)&&!st.ended){ st.ended=true; fire(el,'timeupdate'); if(el.loop){ st.ended=false; A.seek(0); N.req(PLAY,id,0); return; }\n"
    "        if(!st.paused){ st.paused=true; fire(el,'pause'); } fire(el,'ended'); } }\n"
    "    if(!st.leveled){ st.leveled=true; ['volumechange','ratechange'].forEach(function(t){ el.addEventListener(t,function(){ if(st.mse) st.mse.poll(true); }); }); }\n"
    "    var A={poll:poll,time:time,buffered:function(){ return ranges(buffered()); },\n"
    "      seekable:function(){ return ranges(m.live?m.live:m.dur>0&&isFinite(m.dur)?[0,m.dur]:m.dur===Infinity&&buffered().length?[0,buffered().slice(-1)[0]]:[]); },\n"
    "      duration:function(v){ st.dur=v; if(st.rs>0) fire(el,'durationchange'); },\n"
    "      size:function(w,hh){ var ch=st.w!==w||st.h!==hh; st.w=w; st.h=hh; if(ch&&st.rs>0) fire(el,'resize'); },\n"
    "      seek:function(v){ v=Math.max(0,Math.min(v,isFinite(m.dur)?m.dur:v)); st.ended=false; st.seeking=true; take(N.req(SEEK,id,0,v)); pos=v; last=-1; if(!st.paused) take(N.req(PLAY,id,0)); pos=v; if(st.rs>1) st.rs=1; dirty=true; fire(el,'seeking'); soon(poll); },\n"
    "      play:function(){ return new Promise(function(ok,no){ if(!active&&!el.muted&&+el.volume>0){ no(dex('The play method is not allowed by the user agent or the platform in the current context, possibly because the user denied permission.','NotAllowedError')); return; }\n"
    "        if(st.ended){ A.seek(0); } var was=st.paused; st.paused=false; setLevel(); take(N.req(PLAY,id,0)); if(was){ fire(el,'play'); if(st.rs<3) fire(el,'waiting'); }\n"
    "        if(st.rs>=3){ ok(); if(was) fire(el,'playing'); } else pend.push([ok,no]); }); },\n"
    "      pause:function(){ if(st.paused) return; st.paused=true; take(N.req(PAUSE,id,0)); fire(el,'timeupdate'); fire(el,'pause');\n"
    "        var p=pend; pend=[]; p.forEach(function(x){ x[1](dex('The operation was aborted.','AbortError')); }); },\n"
    "      fail:function(c){ fail(c); },\n"
    "      detach:function(){ if(st.mse===A) st.mse=null; stopEvery(timer); N.req(CLOSE,id,0); used[id]=false; m.state='closed'; m.att=null; m.dur=NaN;\n"
    "        m.bufs.forEach(function(b){ P.get(b).ms=null; }); m.bufs.length=0; fire(ms,'sourceclose'); } };\n"
    "    m.att=A; timer=every(poll,100); soon(function(){ if(st.mse!==A) return; m.state='open'; if(m.fill) m.fill(); else fire(ms,'sourceopen'); }); return A; };\n"
    /* A whole file the element's own src named, played by the same engine: an MP4 cut into segments, any
     * other container as it is. miss() runs when the engine refuses it, with the element detached again.
     * info = N.probe's. Null = nothing here it can play. */
    "  g.__mseFile=function(u8,info,el,h,st,fail,miss){ var parts=[[N.remux(u8,false),1],[N.remux(u8,true),0]].filter(function(p){ return p[0]; });\n"
    "    var whole=!parts.length&&info[0]>0; if(whole){ if(info[3]) parts.push([u8,1]); if(info[4]||!info[3]) parts.push([u8,0]); }\n"
    "    if(!parts.length) return null; var ms=new MediaSource(), m=P.get(ms), A=g.__mseAttach(ms,el,h,st,fail); if(!A) return null;\n"
    "    m.fill=function(){ for(var i=0;i<parts.length;i++){ var v=parts[i][1], q=N.req(ADD,m.id,i,v), ok=q&&q[0]===0, f=ok&&whole?N.file(m.id,i,u8,info[0]):null;\n"
    "        var r=whole?(f&&[0,1,info[0],info[1],info[2],0,0,f]):ok?N.append(m.id,i,parts[i][0],0,0,Infinity):null;\n"
    "        if(!r||r[0]!==0){ A.detach(); miss(); return; }\n"
    "        var b=new SourceBuffer(KEY,ms,i,{video:!!v,audio:!v}), p=P.get(b); p.r=r[7]; p.ready=true; m.bufs.push(b); m.seen(r[2],r[3],r[4]); }\n"
    "      parts=null; end(ms,m); };\n"
    "    return A; };\n"
    "})()";

static void def(JSContext *ctx, JSValueConst o, const char *name, JSCFunctionData *fn, int argc, JSValueConst *hd) {
    JS_DefinePropertyValueStr(ctx, o, name, JS_NewCFunctionData(ctx, fn, argc, 0, 1, hd), JS_PROP_CONFIGURABLE);
}

jd_status jme_install(js_context *jc, jme_state *s) {
    if (jc == NULL || s == NULL) return JD_ERR_NULL_ARG;
    JSContext *ctx = (JSContext *)js_context_raw(jc);
    if (ctx == NULL) return JD_ERR_INTERNAL;
    JSValue hd = JS_NewArrayBufferCopy(ctx, (const uint8_t *)&s, sizeof s);
    JSValue n = JS_NewObject(ctx), global = JS_GetGlobalObject(ctx);
    def(ctx, n, "req", n_req, 5, &hd);
    def(ctx, n, "append", n_append, 6, &hd);
    def(ctx, n, "reset", n_reset, 2, &hd);
    def(ctx, n, "file", n_file, 4, &hd);
    JS_DefinePropertyValueStr(ctx, n, "remux", JS_NewCFunction(ctx, n_remux, "remux", 2), JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, hd);
    JS_DefinePropertyValueStr(ctx, global, "__mseN", n, JS_PROP_CONFIGURABLE);
    JS_FreeValue(ctx, global);
    JSValue r = jn_host_eval(ctx, JME_SHIM, sizeof JME_SHIM - 1, "<mse-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(ctx, JS_GetException(ctx));
    JS_FreeValue(ctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
