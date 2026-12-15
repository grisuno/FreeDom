/* test_js_event_target -- spec/js_event_target.md, after the native seal as a page sees it. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "dom.h"
#include "html_parse.h"
#include "js_dom.h"
#include "js_native.h"
#include "js_reflect.h"
#include "js_sandbox.h"
#include "url.h"

static const char HTML[] = "<!DOCTYPE html><html><body><p id=p>x</p></body></html>";

typedef struct fixture { hp_document *doc; dom_index *idx; js_context *ctx; jd_opaque op; } fixture;

static int setup(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (hp_parse(HTML, sizeof HTML - 1, NULL, &f->doc) != HP_OK) return -1;
    if (dom_build(f->doc, &f->idx) != DOM_OK) return -1;
    if (js_context_new(NULL, &f->ctx) != JS_OK) return -1;
    if (jd_install(f->ctx, f->idx, &f->op) != JD_OK) return -1;
    static const char nav[] = "globalThis.navigator=Object.create({});";
    js_result r;
    memset(&r, 0, sizeof r);
    if (js_eval(f->ctx, nav, sizeof nav - 1, &r) != JS_OK) return -1;
    js_result_free(&r);
    static const char href[] = "https://h.example/d/p";
    url_parts parts;
    if (url_split(href, &parts) != URL_OK || jd_set_location(f->ctx, href, &parts) != JD_OK) return -1;
    if (jrf_install_navigator(f->ctx) != 0) return -1;
    if (jn_seal(f->ctx) != 0) return -1;
    *state = f;
    return 0;
}

static int teardown(void **state) {
    fixture *f = (fixture *)*state;
    js_context_free(f->ctx);
    dom_free(f->idx);
    hp_document_free(f->doc);
    free(f);
    return 0;
}

typedef struct row { const char *src, *want; } row;

static void check(void **state, const row *rows, size_t n) {
    fixture *f = (fixture *)*state;
    int bad = 0;
    for (size_t i = 0; i < n; ++i) {
        char src[1600];
        int w = snprintf(src, sizeof src,
                         "(function(){var $=function(i){return document.getElementById(i)};"
                         "function T(g){try{g();return 'ok'}catch(e){return e.name}} try{return String(%s)}catch(e){return 'THREW '+e+e.stack}})()", rows[i].src);
        assert_true(w > 0 && (size_t)w < sizeof src);
        js_result r;
        memset(&r, 0, sizeof r);
        assert_int_equal(js_eval(f->ctx, src, (size_t)w, &r), JS_OK);
        const char *got = r.value != NULL ? r.value : "(null)";
        if (strcmp(got, rows[i].want) != 0) {
            print_error("%s\n    got  %s\n    want %s\n", rows[i].src, got, rows[i].want);
            ++bad;
        }
        js_result_free(&r);
    }
    assert_int_equal(bad, 0);
}

static void test_listeners_belong_to_their_object(void **state) {
    static const row rows[] = {
        { "(function(){ class A extends EventTarget{} var n='',a=new A,b=new A,c=new EventTarget;"
          "[[a,'a'],[b,'b'],[c,'c']].forEach(function(p){ p[0].addEventListener('x',function(e){ n+=p[1]+(e.target===p[0]&&e.currentTarget===p[0]&&this===p[0]); }); });"
          "a.dispatchEvent(new Event('x')); c.dispatchEvent(new Event('x')); new EventTarget().dispatchEvent(new Event('x')); return n; })()",
          "atruectrue" },
        { "(function(){ var k=0,t=new EventTarget,h={handleEvent:function(){ k+=10; }};"
          "t.addEventListener('y',function(){ k++; },{once:true}); t.addEventListener('y',h); t.addEventListener('y',h);"
          "t.dispatchEvent(new Event('y')); t.dispatchEvent(new Event('y')); t.removeEventListener('y',h); t.dispatchEvent(new Event('y')); return k; })()", "21" },
        { "(function(){ var o='',t=new EventTarget; t.addEventListener('a',function(){ o+=1; }); t.addEventListener('a',function(e){ o+=2; },true);"
          "t.addEventListener('a',function(e){ o+=3; e.stopImmediatePropagation(); }); t.addEventListener('a',function(){ o+=4; }); t.dispatchEvent(new Event('a')); return o; })()", "213" },
        { "(function(){ var t=new EventTarget; t.addEventListener('z',function(e){ e.preventDefault(); });"
          "return [t.dispatchEvent(new Event('z',{cancelable:true})),t.dispatchEvent(new Event('z')),t.dispatchEvent(new Event('w'))]; })()", "false,true,true" },
        { "T(function(){ EventTarget(); })+T(function(){ new EventTarget().dispatchEvent({type:'x'}); })", "TypeErrorTypeError" },
        { "$('p') instanceof EventTarget&&Object.prototype.toString.call(new EventTarget)", "[object EventTarget]" },
        { "(function(){ var n=0,p=$('p'),t=new EventTarget; p.addEventListener('v',function(){ n++; }); t.dispatchEvent(new Event('v')); p.dispatchEvent(new Event('v')); return n; })()", "1" },
    };
    check(state, rows, sizeof rows / sizeof rows[0]);
}

static void test_abort_signal(void **state) {
    static const row rows[] = {
        { "(function(){ var ac=new AbortController(),m=0,seen=[]; [$('p'),document,window,new EventTarget].forEach(function(t){"
          "t.addEventListener('q',function(){ m++; },{signal:ac.signal}); t.dispatchEvent(new Event('q')); ac.signal.addEventListener('other',function(){ seen.push('bad'); }); if(m===4){ ac.abort(); m*=10; } });"
          "[$('p'),document,window].forEach(function(t){ t.dispatchEvent(new Event('q')); t.addEventListener('q',function(){ m+=100; },{signal:ac.signal}); t.dispatchEvent(new Event('q')); });"
          "return m+seen.join(); })()", "40" },
        { "(function(){ var ac=new AbortController(),s=ac.signal,n=[]; s.onabort=function(e){ n.push(e.type,e.target===s,e.isTrusted); }; ac.abort(); ac.abort(3);"
          "return [n,s.aborted,s.reason.name,s.reason instanceof DOMException,s instanceof EventTarget]; })()", "abort,true,true,true,AbortError,true,true" },
        { "[AbortSignal.abort(5).reason,T(function(){ new AbortSignal; }),T(function(){ AbortSignal.abort().throwIfAborted(); }),"
          "T(function(){ $('p').addEventListener('x',function(){},{signal:{}}); })]", "5,TypeError,AbortError,TypeError" },
    };
    check(state, rows, sizeof rows / sizeof rows[0]);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(test_listeners_belong_to_their_object, setup, teardown),
        cmocka_unit_test_setup_teardown(test_abort_signal, setup, teardown),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
