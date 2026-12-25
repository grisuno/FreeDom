/*
 * test_js_web -- the web interfaces of src/shims (spec/js_web.md), through a real confined worker.
 */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <cmocka.h>

#include "tab.h"

static const char PAGE[] =
    "<!doctype html><body><p id=p>hola <b class=x>uno</b><b>dos</b></p>"
    "<div id=pop popover>menu</div><button id=btn popovertarget=pop>b</button>"
    "<dialog id=dlg><form method=dialog><button id=ok value=yes>ok</button></form></dialog>"
    "<svg id=s width=200 height=100 viewBox='0 0 100 50'><g id=g transform='translate(10,5)'>"
    "<path id=pa d='M0 0H30V40'/><circle id=c cx=50 cy=50 r=10 /></g><linearGradient id=lg /></svg></body>";

static int no_net(void *ctx, const char *method, const char *url, const char *body, size_t blen,
                  int *status, char **rbody, size_t *rlen, char **rctype) {
    (void)ctx; (void)method; (void)url; (void)body; (void)blen;
    *status = 200;
    *rbody = strdup("retry: 9000\nid: 7\ndata: a\ndata: b\n\nevent: go\ndata: c\n\ndata: cut");
    *rlen = strlen(*rbody);
    *rctype = strdup("text/event-stream");
    return 0;
}

static int setup(void **state) {
    tab *t = NULL;
    tab_page p;
    memset(&p, 0, sizeof p);
    if (tab_open(&t) != TAB_OK) return -1;
    tab_set_net_allowed(t, 1);
    tab_set_fetcher(t, no_net, NULL);
    if (tab_load_full(t, PAGE, sizeof PAGE - 1, "https://web.example/a/b", 1, 0, 0, &p) != TAB_OK) return -1;
    tab_page_free(&p);
    *state = t;
    return 0;
}

static int teardown(void **state) { tab_close((tab *)*state); return 0; }

static void expect(tab *t, const char *js, const char *want) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    if (r.is_exception || r.value == NULL || strcmp(r.value, want) != 0)
        print_message("%s\n  = %s\n  want %s\n", js, r.value != NULL ? r.value : "(null)", want);
    assert_int_equal(r.is_exception, 0);
    assert_string_equal(r.value, want);
    tab_eval_result_free(&r);
}

static void ticks(tab *t, int n) {
    for (int i = 0; i < n; ++i) {
        usleep(10000);          /* document.timeline follows the real clock */
        tab_page p;
        memset(&p, 0, sizeof p);
        (void)tab_tick(t, 20, &p);
        tab_page_free(&p);
    }
}

static void test_no_leftovers(void **state) {
    expect(*state, "Object.getOwnPropertyNames(window).filter(k=>/^__(kit|zlib|svg|perf|nav)/.test(k)&&"
                   "Object.getOwnPropertyDescriptor(window,k).enumerable).join()", "");
    expect(*state, "String(Animation).includes('[native code]')&&String(document.evaluate).includes('[native code]')", "true");
    expect(*state, "['Animation','XPathResult','SVGPathElement','DOMQuad','URLPattern','CompressionStream','EventSource']"
                   ".map(n=>typeof window[n]).join()", "function,function,function,function,function,function,function");
}

static void test_popover(void **state) {
    tab *t = *state;
    expect(t, "var log=[]; pop.addEventListener('beforetoggle',e=>log.push('b:'+e.newState));"
              "pop.addEventListener('toggle',e=>log.push('t:'+e.newState)); pop.matches(':popover-open')", "false");
    expect(t, "btn.click(); [pop.matches(':popover-open'),pop.popover,getComputedStyle(pop).position].join()", "true,auto,fixed");
    expect(t, "pop.hidePopover(); pop.matches(':popover-open')", "false");
    ticks(t, 3);
    expect(t, "log.join()", "b:open,b:closed,t:closed");
    expect(t, "try{p.showPopover()}catch(e){e.name}", "NotSupportedError");
}

static void test_dialog(void **state) {
    tab *t = *state;
    expect(t, "dlg.showModal(); [dlg.open,dlg.matches(':modal'),dlg.matches(':open')].join()", "true,true,true");
    expect(t, "try{dlg.show();'ok'}catch(e){e.name}", "InvalidStateError");
    expect(t, "ok.click(); [dlg.open,dlg.returnValue,dlg.matches(':modal')].join()", "false,yes,false");
}

static void test_animation(void **state) {
    tab *t = *state;
    expect(t, "var a=p.animate([{opacity:0},{opacity:1}],{duration:1000,fill:'both'}); a.pause(); a.currentTime=250;"
              "[getComputedStyle(p).opacity,a.playState,document.getAnimations().length].join()", "0.25,paused,1");
    expect(t, "a.currentTime=500; var m=a.effect.getComputedTiming(); [m.progress,m.currentIteration].join()", "0.5,0");
    expect(t, "a.cancel(); [p.style.opacity,a.playState,p.getAnimations().length].join('|')", "|idle|0");
    expect(t, "var fin=0; p.animate({color:['red','blue']},20).finished.then(()=>{fin=1}); 1", "1");
    ticks(t, 6);
    expect(t, "fin", "1");
}

static void test_performance(void **state) {
    tab *t = *state;
    expect(t, "performance.mark('a'); performance.mark('b'); var m=performance.measure('m','a','b');"
              "[m.entryType,m.duration>=0,performance.getEntriesByType('mark').length,"
              "performance.getEntriesByType('navigation').length].join()", "measure,true,2,1");
    expect(t, "Number.isInteger(performance.getEntriesByName('a')[0].startTime)", "true");
    expect(t, "try{performance.measure('z','nope')}catch(e){e.name}", "SyntaxError");
    expect(t, "performance.clearMarks(); performance.getEntriesByType('mark').length", "0");
}

static void test_svg(void **state) {
    tab *t = *state;
    expect(t, "[s instanceof SVGSVGElement,pa instanceof SVGPathElement,pa instanceof SVGGeometryElement,"
              "lg.tagName,lg instanceof SVGLinearGradientElement].join()", "true,true,true,linearGradient,true");
    expect(t, "[pa.getTotalLength(),pa.getPointAtLength(40).y,Math.round(c.getTotalLength())].join()", "70,10,63");
    expect(t, "var b=g.getBBox(); [b.x,b.y,Math.round(b.width),Math.round(b.height)].join()", "0,0,60,60");
    expect(t, "var m=pa.getCTM(); [m.a,m.d,m.e,m.f].join()", "2,2,20,10");
    expect(t, "[s.viewBox.baseVal.width,c.r.baseVal.value,g.transform.baseVal.getItem(0).matrix.e].join()", "100,10,10");
    expect(t, "c.classList.add('k'); [c.className.baseVal,c.getAttribute('class')].join()", "k,k");
}

static void test_xpath(void **state) {
    tab *t = *state;
    expect(t, "document.evaluate('count(//b)',document,null,1,null).numberValue", "2");
    expect(t, "document.evaluate('//b[@class=\"x\"]/following-sibling::b[1]',document,null,9,null).singleNodeValue.textContent", "dos");
    expect(t, "document.evaluate('string(//p/text())',document).stringValue", "hola ");
    expect(t, "document.evaluate('concat(substring(\"12345\",2,3),6 div 4, 5 mod 2)',document).stringValue", "2341.51");
    expect(t, "var r=document.evaluate('//b|//p',document,null,7); [r.snapshotLength,r.snapshotItem(0).localName].join()", "3,p");
    expect(t, "try{document.evaluate('//[',document)}catch(e){e.name}", "SyntaxError");
}

static void test_compression(void **state) {
    tab *t = *state;
    expect(t, "var out=''; async function rt(f){ var src=new Blob(['hola '.repeat(9000)]).stream().pipeThrough(new CompressionStream(f));"
              "var z=new Uint8Array(await new Response(src).arrayBuffer()); var back=new Blob([z]).stream().pipeThrough(new DecompressionStream(f));"
              "var s=await new Response(back).text(); return f+(z.length<1000)+s.length; }"
              "Promise.all(['gzip','deflate','deflate-raw'].map(rt)).then(r=>{out=r.join()},e=>{out='E'+e}); 1", "1");
    ticks(t, 6);
    expect(t, "out", "gziptrue45000,deflatetrue45000,deflate-rawtrue45000");
    expect(t, "var bad=''; new Response(new Blob(['nope']).stream().pipeThrough(new DecompressionStream('gzip'))).text()"
              ".then(()=>{bad='ok'},e=>{bad=e.name}); 1", "1");
    ticks(t, 6);
    expect(t, "bad", "TypeError");
}

/* Fetch 5.3: a body is read once, keeps its bytes, and may be a stream or a form. */
static void test_body(void **state) {
    tab *t = *state;
    expect(t, "var o=[]; (async()=>{ var r=new Response(new Uint8Array([255,0,10])); o.push((await r.clone().bytes()).join('.'));"
              "o.push(r.bodyUsed); await r.arrayBuffer(); o.push(r.bodyUsed); try{ await r.text(); }catch(e){ o.push(e.name); }"
              "var f=new FormData(); f.append('a','\u00f1'); f.append('f',new File(['x\\r\\ny'],'n.txt',{type:'text/css'}));"
              "var q=await new Response(f).formData(); o.push(q.get('a'),q.get('f').name,q.get('f').type,await q.get('f').text()==='x\\r\\ny');"
              "o.push(new Response('x').headers.get('content-type')); try{ new Request('/',{body:'x'}); }catch(e){ o.push(e.name); }"
              "})().catch(e=>o.push('E'+e)); 1", "1");
    ticks(t, 4);
    expect(t, "o.join('|')", "255.0.10|false|true|TypeError|\xc3\xb1|n.txt|text/css|true|text/plain;charset=UTF-8|TypeError");
}

static void test_url_pattern(void **state) {
    tab *t = *state;
    expect(t, "var u=new URLPattern({pathname:'/books/:id'}); [u.test('https://x.com/books/9'),u.test('https://x.com/books/9/z'),"
              "u.exec('https://x.com/books/9').pathname.groups.id].join()", "true,false,9");
    expect(t, "new URLPattern('/a/*','https://x.com').exec('https://x.com/a/b/c').pathname.groups[0]", "b/c");
    expect(t, "new URLPattern({hostname:'{*.}?x.com'}).test('https://cdn.x.com/')", "true");
}

static void test_event_source(void **state) {
    tab *t = *state;
    expect(t, "var got=[]; var es=new EventSource('/ev'); es.onmessage=e=>got.push(e.data.replace('\\n','+')+e.lastEventId);"
              "es.addEventListener('go',e=>got.push('go'+e.data)); es.onerror=()=>got.push('err'+es.readyState); es.readyState", "0");
    ticks(t, 6);
    expect(t, "es.close(); got.join()", "a+b7,goc,err0");
}

/* What would need a permission answers as a refusal, and says nothing of the machine. */
static void test_refusals(void **state) {
    tab *t = *state;
    expect(t, "var no=[]; Promise.allSettled([Notification.requestPermission(),navigator.wakeLock.request('screen'),"
              "navigator.serviceWorker.register('/sw.js')]).then(r=>{no=r.map(x=>x.value||x.reason.name)}); 1", "1");
    ticks(t, 3);
    expect(t, "no.join()", "denied,NotAllowedError,SecurityError");
    expect(t, "[speechSynthesis.getVoices().length,MediaRecorder.isTypeSupported('video/webm'),typeof RTCPeerConnection].join()",
           "0,false,undefined");
}

static void test_scheduler(void **state) {
    tab *t = *state;
    expect(t, "var o=[]; scheduler.postTask(()=>o.push('bg'),{priority:'background'}); scheduler.postTask(()=>o.push('uv'));"
              "scheduler.postTask(()=>o.push('ub'),{priority:'user-blocking'}); var c=new TaskController({priority:'background'});"
              "scheduler.postTask(()=>o.push('up'),{signal:c.signal}); c.signal.onprioritychange=e=>o.push(e.previousPriority);"
              "c.setPriority('user-blocking'); var x=new AbortController(); scheduler.postTask(()=>o.push('no'),{signal:x.signal}).catch(e=>o.push(e.name));"
              "x.abort(); [c.signal.priority,c.signal instanceof AbortSignal].join()", "user-blocking,true");
    ticks(t, 8);
    expect(t, "o.join()", "background,AbortError,ub,up,uv,bg");
    expect(t, "try{ new TaskController({priority:'x'}); }catch(e){ e.name }", "TypeError");
}

static void test_dom_members(void **state) {
    tab *t = *state;
    expect(t, "var m=document.createElement('meter'); m.innerHTML=''; m.setAttribute('max','10'); m.setAttribute('value','70');"
              "[m.min,m.max,m.value,m.low,m.high,m.optimum].join()", "0,10,10,0,10,5");
    expect(t, "var p=document.createElement('progress'); var a=[p.position]; p.max=4; p.value=1; a.push(p.position); a.join()", "-1,0.25");
    expect(t, "['module','importmap','x'].map(k=>HTMLScriptElement.supports(k)).join()", "true,true,false");
    expect(t, "var l=document.body.getClientRects(); [l instanceof DOMRectList,l.length===[...l].length,l.item(99)].join()", "true,true,");
    expect(t, "var b=document.createElement('button'),i=document.createElement('i'); b.ariaControlsElements=[i];"
              "[b.ariaControlsElements[0]===i,b.getAttribute('aria-controls')===''].join()", "true,true");
    expect(t, "var v=document.createElement('video'); [v.getVideoPlaybackQuality().droppedVideoFrames,v.preservesPitch,v.defaultMuted].join()", "0,true,false");
    expect(t, "var w=document.createElement('a'); w.href='https://u:p@h.example/'; [w.username,w.password,'__b' in Object.keys(new Blob([]))].join()", "u,p,false");
}

static void test_set_html(void **state) {
    expect(*state, "var d=document.createElement('div'); d.setHTML('<b onclick=x>a</b><script>1</script><a href=\"javascript:1\">l</a><!--c-->');"
                   "d.innerHTML", "<b>a</b><a>l</a>");
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
#define T(f) cmocka_unit_test_setup_teardown(f, setup, teardown)
    const struct CMUnitTest tests[] = {
        T(test_no_leftovers), T(test_popover), T(test_dialog), T(test_animation), T(test_performance), T(test_svg),
        T(test_xpath), T(test_compression), T(test_body), T(test_url_pattern), T(test_event_source), T(test_refusals), T(test_set_html), T(test_scheduler),
        T(test_dom_members),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
