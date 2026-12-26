/*
 * libFuzzer harness for js_dom event dispatch (spec/js_dom.md 7d).
 *
 * Goal: arbitrary bytes run as page script against a real DOM (listeners on
 * elements/document/window, handler properties, dispatchEvent, DOM mutation from
 * inside a listener), followed by every engine-generated event kind on every
 * node, must never crash, leak, or trigger UB on the host.
 *
 * Starting the engine costs far more than a script, so one page serves many inputs and is replaced every
 * PAGE_INPUTS, or as soon as it stops answering. An input is either a script (first byte even) or a tape for
 * DRIVER, which calls whatever functions the page can reach with hostile arguments.
 *
 * A failure may need the inputs before it: the ones the page saw are written to build/jsdom_trail.bin;
 * FUZZ_TRAIL=build/jsdom_trail.bin build/fuzz_js_dom -runs=1 (from the root) plays them again.
 *
 * Build & run: make fuzz-jsdom   (clang + -fsanitize=fuzzer,address,undefined)
 */

#include "dom.h"
#include "html_parse.h"
#include "js_dom.h"
#include "lexbor_quarantine.h"
#include "js_native.h"
#include "js_trusted.h"
#include "js_geom.h"
#include "web_storage.h"
#include "js_sandbox.h"
#include "url.h"

#include <sanitizer/asan_interface.h>
#include <sanitizer/lsan_interface.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>T</title></head><body>"
    "<div id=\"main\"><p class=\"a\">x<span id=\"s\">y</span></p>"
    "<button id=\"go\">Go</button>"
    "<form id=\"frm\"><input id=\"q\" name=\"q\"></form></div>"
    "</body></html>";

#define PAGE_INPUTS     200u
#define PAGE_MAX_NODES  5000u
#define TRAIL_MAX       (4u * 1024u * 1024u)
#define TRAIL_FILE      "build/jsdom_trail.bin"

/* Three bytes a step: what to do, on which value of the pool, with which of its members. What a call answers joins
 * the pool. Its own built-ins are taken before the page can replace them. Never lets an exception out. */
static const char DRIVER[] =
    "(function(){ var G=globalThis, R=Reflect, own=R.ownKeys, proto=R.getPrototypeOf, app=R.apply, cons=R.construct, get=R.get, set=R.set, S=String,"
    " d=document, SKIP={__drive:1,constructor:0};"
    " function nop(){} function kill(){ try{ d.body.textContent=''; }catch(e){} return 'x'; }"
    " function base(){ var f=d.getElementById('q'); return [undefined,null,0,-1,1.5,NaN,2147483648,-0,'','a','div','<b id=n>x</b><svg><g/></svg>','https://a.test/x?y#z',"
    "  '\\ud800','xml:lang',true,{},[],nop,{toString:kill},{valueOf:kill,length:4294967295},{get x(){ kill(); return 1; },handleEvent:kill},Symbol.iterator,"
    "  new ArrayBuffer(8),new Uint8Array(4),d,d.body,d.documentElement,f,d.createElement('div'),d.createTextNode('t'),d.createDocumentFragment(),G,G.navigator,G.location,"
    "  G.history,G.localStorage,G.customElements,new Proxy({},{get:function(t,k){ kill(); return k; }}),d.createRange(),G.getSelection&&G.getSelection(),"
    "  G.CSS,G.crypto,G.Intl,G.performance,new Event('click',{bubbles:true}),d.createElement('form'),d.createElement('select'),d.createElement('canvas'),d.createElement('template'),1n,'a,b','*','#go'];"
    " }"
    " function names(o){ var out=[], n=0; for(var p=o; p!==null&&p!==undefined&&n<6; p=proto(p),n++){ var k=own(p); for(var i=0;i<k.length&&out.length<4096;i++) if(k[i]!=='__drive') out[out.length]=k[i]; } return out; }"
    " G.__drive=function(t){ var pool=base(), room=pool.length+24, at=room-24;"
    "  function keep(v){ pool[at]=v; if(++at>=room) at=room-24; }"
    "  for(var i=0;i+3<t.length;i+=4){ try{"
    "   var o=pool[t.charCodeAt(i+1)%pool.length], op=t.charCodeAt(i)&15; if(o===null||(typeof o!=='object'&&typeof o!=='function')) continue;"
    "   var ks=names(o), k=ks[(t.charCodeAt(i+2)|t.charCodeAt(i+3)<<8)%ks.length], a=[], argc=op&3;"
    "   for(var j=0;j<argc&&i+4<t.length;j++) a[j]=pool[t.charCodeAt(4+i++)%pool.length];"
    "   if(op>=14){ set(o,k,pool[t.charCodeAt(i+3)%pool.length]); continue; }"
    "   var v=get(o,k); if(typeof v!=='function'){ keep(v); continue; }"
    "   keep(op>=12?cons(v,a):app(v,o,a));"
    "  }catch(e){} } return 'ok'; }; })();";

static struct {
    hp_document *doc;
    dom_index   *idx;
    js_context  *ctx;
    jd_opaque    op;
    jg_table     geom;
    unsigned     inputs;
    uint8_t     *trail;
    size_t       trail_len;
} P;

static dom_node_id fz_dom_parent(void *ctx, dom_node_id n) {
    return dom_parent((const dom_index *)ctx, n);
}

static void page_drop(void) {
    js_context_free(P.ctx);
    if (P.ctx != NULL) jg_free(&P.geom);
    dom_free(P.idx);
    hp_document_free(P.doc);
    P.ctx = NULL; P.idx = NULL; P.doc = NULL;
    __lsan_do_leak_check();        /* a page at a time: what lives with the page is no leak before this */
    P.inputs = 0;
    P.trail_len = 0;
}

static int page_open(void) {
    js_limits lim = js_limits_default();
    lim.memory_limit_bytes = 128u * 1024u * 1024u;
    lim.time_budget_ms = 100;
    lim.max_source_bytes = 1u * 1024u * 1024u;
    memset(&P.op, 0, sizeof P.op);
    jg_init(&P.geom);
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &P.doc) != HP_OK || dom_build(P.doc, &P.idx) != DOM_OK
        || js_context_new(&lim, &P.ctx) != JS_OK) return -1;
    js_set_time_budget(P.ctx, 60000);           /* the shims under the sanitizers, not the page */
    js_task_begin(P.ctx);
    if (jd_install(P.ctx, P.idx, &P.op) != JD_OK) return -1;
    /* Sealed like the worker seals it (spec/js_native.md): the fuzzed script then also drives
     * CSS.supports (the cascade parser) and the Intl formatters behind toLocale*. */
    (void)jn_seal(P.ctx);
    static const char loc[] = "https://a.test/dir/page?q=1#h";
    url_parts parts;
    if (url_split(loc, &parts) == URL_OK) (void)jd_set_location(P.ctx, loc, &parts);
    (void)jt_enable_open(P.ctx);   /* the trusted-host surface */
    (void)jt_enable_ws(P.ctx);
    (void)jt_enable_worker(P.ctx);
    const char *k[] = { "a", "\xed\xa0\x80", "" };
    const char *v[] = { "1", "x", "\xf0\x9f\x98\x80" };
    size_t kl[] = { 1, 3, 0 }, vl[] = { 1, 1, 4 };
    char *seed = NULL;
    size_t sl = 0;
    if (wst_pack(k, kl, v, vl, 3, &seed, &sl) == 0) {
        (void)jt_enable_storage(P.ctx);
        for (int a = 0; a < WST_AREAS; ++a) (void)jt_seed_storage(P.ctx, (wst_area)a, seed, sl);
    }
    free(seed);
    /* Real geometry on every node, so every measuring getter runs (spec/js_geom.md). */
    const size_t nn = dom_node_count(P.idx);
    for (size_t i = 0; i < nn; i++)
        (void)jg_add(&P.geom, (dom_node_id)i, (double)i * 3.0, (double)i * 7.0, 10.0, 5.0);
    P.geom.view_w = 1000; P.geom.view_h = 700; P.geom.doc_w = 1000; P.geom.doc_h = 2000;
    P.geom.scroll_y = 12;
    (void)jg_aggregate(&P.geom, fz_dom_parent, P.idx);
    (void)jd_set_geometry(P.ctx, &P.geom);
    js_result r;
    memset(&r, 0, sizeof r);
    const js_status s = js_eval(P.ctx, DRIVER, sizeof DRIVER - 1, &r);
    if (s != JS_OK) { fprintf(stderr, "driver: %s\n", r.value != NULL ? r.value : "?"); abort(); }
    js_result_free(&r);
    js_set_time_budget(P.ctx, 100);
    return 0;
}

static void trail_save(const char *report) {
    (void)report;
    FILE *f = P.trail_len > 0 ? fopen(TRAIL_FILE, "wb") : NULL;
    if (f == NULL) return;
    (void)fwrite(P.trail, 1, P.trail_len, f);
    (void)fclose(f);
}

static void trail_add(const uint8_t *data, size_t size) {
    const uint32_t n = (uint32_t)size;
    if (P.trail == NULL || size > TRAIL_MAX - sizeof n || P.trail_len > TRAIL_MAX - sizeof n - size) return;
    memcpy(P.trail + P.trail_len, &n, sizeof n);
    memcpy(P.trail + P.trail_len + sizeof n, data, size);
    P.trail_len += sizeof n + size;
}

/* 1 while the page still answers. */
static int run(const uint8_t *data, size_t size) {
    js_result r;
    memset(&r, 0, sizeof r);
    int alive = 1;
    if ((data[0] & 1) == 0) {
        (void)js_eval(P.ctx, (const char *)data + 1, size - 1, &r);
    } else {
        static const char HEX[] = "0123456789abcdef";
        char *src = (char *)malloc(size * 4 + 32);
        if (src == NULL) return 0;
        size_t n = 9;
        memcpy(src, "__drive('", n);
        for (size_t i = 1; i < size; ++i) {
            src[n++] = '\\'; src[n++] = 'x'; src[n++] = HEX[data[i] >> 4]; src[n++] = HEX[data[i] & 15];
        }
        src[n++] = '\''; src[n++] = ')';
        alive = js_eval(P.ctx, src, n, &r) == JS_OK;
        free(src);
    }
    js_result_free(&r);   /* filled on exception too */
    js_task_begin(P.ctx);
    (void)js_pump_jobs(P.ctx, 64);

    const size_t nodes = dom_node_count(P.idx);
    if (nodes > 0) {
        const dom_node_id id = (dom_node_id)((size > 1 ? data[1] : 0) % nodes);
        (void)jd_fire_click(P.ctx, id);
        (void)jd_fire_submit(P.ctx, id);
        (void)jd_fire_event(P.ctx, id, "keydown", "Enter", 13, "v\"\\");
        (void)jd_fire_event(P.ctx, id, "focus", NULL, 0, NULL);
        (void)jd_fire_mouse_event(P.ctx, id, "mouseover", 1, 2, 0);
    }
    (void)js_pump_jobs(P.ctx, 64);
    int go = 0;
    free(jd_take_history(P.ctx, &go));
    (void)jd_pop_state(P.ctx, (int)(size % 5) - 1);
    free(jt_take_opens(P.ctx));
    for (int a = 0; a < WST_AREAS; ++a) {
        char *snap = NULL;
        size_t snl = 0;
        if (jt_take_storage(P.ctx, (wst_area)a, &snap, &snl) && wst_decode_check(snap, snl) != 0) {
            trail_save(NULL);
            __builtin_trap();                 /* the worker must emit what the parent accepts */
        }
        free(snap);
    }
    /* Drain socket ops and push hostile events (every kind, odd payloads) back. */
    jt_ws_op wops[JT_WS_MAX_OPS];
    size_t nw = jt_take_ws(P.ctx, wops, JT_WS_MAX_OPS);
    for (size_t i = 0; i < nw; i++) {
        (void)jt_ws_event(P.ctx, wops[i].id, 1, 0, NULL, 0);
        (void)jt_ws_event(P.ctx, wops[i].id, 2, 0, wops[i].data, wops[i].len);
        (void)jt_ws_event(P.ctx, wops[i].id, 3, 0, "\x00\xff\x80", 3);
        (void)jt_ws_event(P.ctx, wops[i].id, 4, 1000, "\xc3\x28", 2);
    }
    jt_ws_ops_free(wops, nw);
    (void)jt_ws_event(P.ctx, (int)(size % 9) - 1, (int)(size % 9) - 1, 0, "x", 1);
    nw = jt_take_ws(P.ctx, wops, JT_WS_MAX_OPS);
    jt_ws_ops_free(wops, nw);
    free(jd_take_history(P.ctx, &go));
    return alive;
}

static void one(const uint8_t *data, size_t size) {
    if (size == 0) return;
    if (P.ctx == NULL && page_open() != 0) { page_drop(); return; }
    trail_add(data, size);
    if (!run(data, size) || ++P.inputs >= PAGE_INPUTS || dom_node_count(P.idx) > PAGE_MAX_NODES) page_drop();
}

static void replay(const char *path) {
    FILE *f = fopen(path, "rb");
    uint8_t *b = f != NULL ? (uint8_t *)malloc(TRAIL_MAX) : NULL;
    const size_t n = b != NULL ? fread(b, 1, TRAIL_MAX, f) : 0;
    for (size_t at = 0; at + 4 <= n; ) {
        uint32_t len;
        memcpy(&len, b + at, 4);
        at += 4;
        if (len > n - at) break;
        one(b + at, len);
        at += len;
    }
    free(b);
    if (f != NULL) (void)fclose(f);
    page_drop();
}

int LLVMFuzzerInitialize(int *argc, char ***argv);
int LLVMFuzzerInitialize(int *argc, char ***argv) {
    (void)argc; (void)argv;
    const char *trail = getenv("FUZZ_TRAIL");
    if (trail != NULL) { replay(trail); return 0; }
    P.trail = (uint8_t *)malloc(TRAIL_MAX);
    __asan_set_error_report_callback(trail_save);   /* libFuzzer keeps the death callback */
    (void)atexit(page_drop);
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    one(data, size);
    return 0;
}
