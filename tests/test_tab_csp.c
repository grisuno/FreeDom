/* A page's Content-Security-Policy inside the worker (spec/csp.md). */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "req_meta.h"
#include "tab.h"

static char g_rp[4096];      /* "address policy " of each */
static char g_who[4096];     /* "address nonce inserted " of each */
static char g_asked[4096];   /* every address the worker asked for */

static int fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len, int *st, char **ob, size_t *ol,
                 char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (url == NULL) return -1;
    size_t n = strlen(g_asked);
    (void)snprintf(g_asked + n, sizeof g_asked - n, "%s ", url);
    const rqm_ask who = rqm_get_ask();
    n = strlen(g_who);
    (void)snprintf(g_who + n, sizeof g_who - n, "%s %s %d ", url, who.nonce[0] != '\0' ? who.nonce : "-", who.inserted);
    n = strlen(g_rp);
    (void)snprintf(g_rp + n, sizeof g_rp - n, "%s %d ", url, rqm_ask_rpolicy(&who, who.rpolicy));
    const int js = strstr(url, ".js") != NULL, css = strstr(url, ".css") != NULL;
    *ob = strdup(css ? "p{color:#00ff00}" : strstr(url, "dep.js") != NULL ? "log('dep');export const v=1;"
                 : strstr(url, "graph.js") != NULL ? "import {v} from './dep.js'; log('graph'+v);" : js ? "log(document.currentScript?'x':'?')" : "{}");
    if (*ob == NULL) return -1;
    *ol = strlen(*ob);
    *oct = strdup(js ? "text/javascript" : css ? "text/css" : "application/json");
    *st = 200;
    return 0;
}

static void check(const char *js, tab *t, const char *want) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    assert_non_null(r.value);
    if (strcmp(r.value, want) != 0) print_message("%s\n", js);
    assert_string_equal(r.value, want);
    tab_eval_result_free(&r);
}

static tab *load(const char *csp, const char *html) {
    tab *t = NULL;
    tab_page p;
    g_asked[0] = g_rp[0] = g_who[0] = '\0';
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    assert_int_equal(tab_set_csp(t, csp), 0);
    assert_int_equal(tab_load_full(t, html, strlen(html), "https://a.test/d/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 12; ++i) {
        assert_int_equal(tab_tick(t, 20, &p), TAB_OK);
        tab_page_free(&p);
    }
    return t;
}

#define LOG "<html><head><script nonce=n1>window.L=[];function log(s){L.push(s)}</script>"

static void test_no_policy_changes_nothing(void **state) {
    (void)state;
    tab *t = load(NULL, LOG "<script>log('i')</script><script src=https://b.test/x.js></script></head><body></body></html>");
    check("L.join()", t, "i,x");
    check("eval('1+1')+Function('return 3')()", t, "5");
    check("typeof __cspScript", t, "undefined");
    tab_close(t);
}

static void test_scripts_of_the_source(void **state) {
    (void)state;
    tab *t = load("script-src 'nonce-n1' https://ok.test",
                  LOG "<script>log('bad')</script><script nonce=n2>log('bad2')</script><script nonce=n1>log('good')</script>"
                  "<script src=https://ok.test/x.js></script><script src=https://no.test/y.js onerror=\"\" id=n></script>"
                  "<script nonce=n1 src=https://no.test/z.js></script><script src=\"data:text/javascript,log('data')\"></script>"
                  "<script async src=https://no.test/a.js></script></head><body></body></html>");
    check("L.join()", t, "good,x,x");
    assert_non_null(strstr(g_asked, "z.js"));
    assert_null(strstr(g_asked, "y.js"));
    assert_null(strstr(g_asked, "a.js"));
    tab_close(t);
}

static void test_meta_policy_adds_up(void **state) {
    (void)state;
    tab *t = load("script-src 'unsafe-inline' https:", "<html><head><meta http-equiv=Content-Security-Policy content=\"script-src 'unsafe-inline'\">"
                  "<script>window.L=[];function log(s){L.push(s)}</script><script src=https://b.test/x.js></script></head><body></body></html>");
    check("L.join()", t, "");
    assert_null(strstr(g_asked, "x.js"));
    tab_close(t);
}

static void test_inserted_scripts(void **state) {
    (void)state;
    static const char ADD[] = "<script nonce=n1>function add(o){var s=document.createElement('script');for(var k in o)s[k]=o[k];"
        "s.onload=function(){log('load')};s.onerror=function(){log('error')};document.head.appendChild(s)}"
        "add({text:\"log('inl')\"});add({src:'https://b.test/x.js'});add({nonce:'n1',text:\"log('non')\"})</script></head><body></body></html>";
    char h[1024];
    (void)snprintf(h, sizeof h, "%s%s", LOG, ADD);
    tab *t = load("script-src 'nonce-n1'", h);
    check("L.join()", t, "non,error");
    assert_null(strstr(g_asked, "x.js"));
    tab_close(t);
    t = load("script-src 'nonce-n1' 'strict-dynamic'", h);          /* what an admitted script inserts is admitted */
    check("L.join()", t, "inl,non,x,load");
    tab_close(t);
}

static void test_module_graph(void **state) {
    (void)state;
    tab *t = load("script-src 'nonce-n1' 'strict-dynamic'", LOG "<script type=module nonce=n1 src=/graph.js></script>"
                  "<script type=module src=/other.js></script></head><body></body></html>");
    check("L.join()", t, "dep,graph1");
    assert_null(strstr(g_asked, "other.js"));
    tab_close(t);
}

static void test_compiling_strings(void **state) {
    (void)state;
    tab *t = load("script-src 'unsafe-inline'", LOG "</head><body><p id=p onclick=\"log('click')\">a</p></body></html>");
#define TRY(e) "(function(){try{return String(" e ")}catch(x){return x.name+': '+x.message}})()"
    check(TRY("eval('1')"), t, "EvalError: call to eval() blocked by CSP");
    check(TRY("(0,eval)('1')"), t, "EvalError: call to eval() blocked by CSP");
    check(TRY("new Function('return 1')()"), t, "EvalError: call to Function() blocked by CSP");
    check(TRY("(async function(){}).constructor('return 1')"), t, "EvalError: call to Function() blocked by CSP");
    check(TRY("eval(7)"), t, "7");                              /* nothing to compile */
    check(TRY("new WebAssembly.Module(new Uint8Array([0,97,115,109,1,0,0,0]))"), t,
          "CompileError: call to WebAssembly.Module() blocked by CSP");
    check("L.length=0;try{setTimeout(\"log('str')\",0)}catch(e){}0", t, "0");
    tab_page p;
    assert_int_equal(tab_tick(t, 20, &p), TAB_OK);
    tab_page_free(&p);
    check("L.join()", t, "");
    tab_close(t);
    t = load("script-src 'unsafe-inline' 'wasm-unsafe-eval'", LOG "</head><body></body></html>");
    check(TRY("new WebAssembly.Module(new Uint8Array([0,97,115,109,1,0,0,0]))"), t, "[object WebAssembly.Module]");
    check(TRY("eval('1')"), t, "EvalError: call to eval() blocked by CSP");
    tab_close(t);
}

static void test_connections_sheets_and_base(void **state) {
    (void)state;
    tab *t = load("connect-src https://api.test; style-src 'self'; base-uri 'self'",
                  "<html><head><base href=https://evil.test/><link rel=stylesheet href=/s.css><link rel=stylesheet href=https://b.test/t.css>"
                  "<script>window.L=[];function log(s){L.push(s)}"
                  "fetch('https://api.test/1').then(function(){log('ok')});fetch('https://no.test/2').catch(function(e){log(e.name)});"
                  "var x=new XMLHttpRequest();x.open('GET','https://no.test/3');x.onerror=function(){log('xhr')};x.send();"
                  "try{new WebSocket('wss://no.test/4')}catch(e){log(e.name)}"
                  "</script></head><body><p>a</p></body></html>");
    check("L.sort().join()", t, "SecurityError,TypeError,ok,xhr");
    assert_non_null(strstr(g_asked, "https://a.test/s.css"));
    assert_non_null(strstr(g_asked, "https://api.test/1"));
    assert_null(strstr(g_asked, "no.test"));
    assert_null(strstr(g_asked, "b.test"));
    assert_null(strstr(g_asked, "evil.test"));
    tab_close(t);
}

/* frame-src: a frame the page's own policy forbids is never asked for. */
static void test_frame_src(void **state) {
    (void)state;
    static const char ASK[] = "[].map.call(document.querySelectorAll('iframe'),function(f){return f.hasAttribute('data-fzf')?1:0}).join()";
    static const char HTML[] = "<html><body><iframe src='https://a.test/x'></iframe><iframe src='https://b.test/x'></iframe></body></html>";
    tab *t = load(NULL, HTML);
    check(ASK, t, "1,1");
    tab_close(t);
    t = load("frame-src https://b.test", HTML);
    check(ASK, t, "0,1");
    assert_null(strstr(g_asked, "https://a.test/x"));
    tab_close(t);
    t = load("default-src 'self'", HTML);
    check(ASK, t, "1,0");
    tab_close(t);
}

/* Who asks travels with each request: a redirect is judged with it (spec/csp.md). */
static void test_the_parent_learns_who_asks(void **state) {
    (void)state;
    static const char HTML[] = LOG "<meta http-equiv=Content-Security-Policy content=\"img-src 'self'\">"
        "<link rel=stylesheet nonce=n1 href=/s.css><script nonce=n1 src=/a.js></script><script nonce=n1 type=module src=/m.js></script>"
        "<script nonce=n1 async src=/as.js></script></head><body><script nonce=n1>var s=document.createElement('script');"
        "s.nonce='n1';s.src='/dyn.js';document.head.appendChild(s);var x=new XMLHttpRequest();x.open('GET','/x');x.send();</script></body></html>";
    tab *t = load("script-src 'nonce-n1'", HTML);
    assert_string_equal(tab_csp(t), "script-src 'nonce-n1',img-src 'self'");
    assert_non_null(strstr(g_who, "/s.css n1 0 "));
    assert_non_null(strstr(g_who, "/a.js n1 0 "));
    assert_non_null(strstr(g_who, "/m.js n1 "));
    assert_non_null(strstr(g_who, "/as.js n1 0 "));
    assert_non_null(strstr(g_who, "/dyn.js n1 1 "));
    assert_non_null(strstr(g_who, "/x - 0 "));
    tab_close(t);
    t = load(NULL, "<html><body></body></html>");
    assert_null(tab_csp(t));
    tab_close(t);
}

#define COLOR(id) "getComputedStyle(document.getElementById('" id "')).color"
static void test_inline_style(void **state) {
    (void)state;
    static const char HTML[] = "<html><head><style nonce=n1>#a{color:rgb(1,2,3)}</style><style>#b{color:rgb(1,2,3)}</style></head>"
        "<body><p id=a>a</p><p id=b>b</p><p id=c style='color:rgb(1,2,3)'>c</p><p id=d>d</p></body></html>";
    static const char LATER[] = "var e=document.createElement('style');e.textContent='#d{color:rgb(1,2,3)}';document.head.appendChild(e);1";
    tab_page p;
    for (int on = 0; on < 2; ++on) {
        tab *t = load(on ? "style-src 'nonce-n1'" : NULL, HTML);
        const char *off = on ? "rgb(0, 0, 0)" : "rgb(1, 2, 3)";
        check(COLOR("a"), t, "rgb(1, 2, 3)");
        check(COLOR("b"), t, off);
        check(COLOR("c"), t, off);
        check(LATER, t, "1");
        assert_int_equal(tab_tick(t, 20, &p), TAB_OK);
        tab_page_free(&p);
        check(COLOR("d"), t, off);
        check("document.getElementById('c').style.color='rgb(4,5,6)';" COLOR("c"), t, "rgb(4, 5, 6)");
        tab_close(t);
    }
}

/* A page with author CSS but no JS obeys them too. */
static void test_without_js(void **state) {
    (void)state;
    static const char HTML[] = "<html><head><meta http-equiv=Content-Security-Policy content=\"style-src https://ok.test\">"
        "<link rel=stylesheet href=https://no.test/n.css><link rel=stylesheet href=https://a.test/a.css><link rel=stylesheet href=https://ok.test/o.css></head>"
        "<body><p style='color:red'>x</p></body></html>";
    for (int on = 0; on < 2; ++on) {
        tab *t = NULL;
        tab_page p;
        g_asked[0] = '\0';
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_fetcher(t, fetch, NULL);
        tab_set_css_allowed(t, 1);
        assert_int_equal(tab_set_csp(t, on ? "style-src https://no.test" : NULL), 0);
        assert_int_equal(tab_load_full(t, HTML, sizeof HTML - 1, "https://a.test/d/", 0, 0, 0, &p), TAB_OK);
        tab_page_free(&p);
        assert_int_equal(strstr(g_asked, "ok.test") != NULL, !on);
        assert_null(strstr(g_asked, "no.test"));
        assert_null(strstr(g_asked, "a.css"));
        tab_close(t);
    }
}

/* An element's own Referrer Policy rules its request (spec/req_meta.md). */
static void test_referrer_policy_of_an_element(void **state) {
    (void)state;
    static const char HTML[] = "<html><head><meta name=referrer content=same-origin><link rel=stylesheet referrerpolicy=origin href=/s.css>"
        "<link rel=stylesheet href=/t.css><script src=/a.js referrerpolicy=no-referrer></script><script src=/b.js></script>"
        "<script type=module src=/graph.js referrerpolicy=origin></script></head><body><script>var s=document.createElement('script');"
        "s.referrerPolicy='origin';s.src='/dyn.js';document.head.appendChild(s);var l=document.createElement('link');l.rel='stylesheet';"
        "l.referrerPolicy='no-referrer';l.href='/dyn.css';document.head.appendChild(l);"
        "fetch('/f1',{referrerPolicy:'origin'});fetch('/f2',{referrer:''});fetch('/f3');fetch(new Request('/f4',{referrerPolicy:'no-referrer'}));"
        "window.R=[new Request('/x').referrerPolicy,new Request('/x').referrer];try{new Request('/x',{referrerPolicy:'zz'})}catch(e){R.push(e.name)}"
        "</script></body></html>";
    static const char *const want[] = { "/s.css 4 ", "/t.css 3 ", "/a.js 1 ", "/b.js 3 ", "/graph.js 4 ", "/dep.js 4 ", "/dyn.js 4 ", "/dyn.css 1 ",
                                        "/f1 4 ", "/f2 1 ", "/f3 3 ", "/f4 1 " };
    tab *t = load(NULL, HTML);
    for (size_t i = 0; i < sizeof want / sizeof *want; ++i) if (strstr(g_rp, want[i]) == NULL) fail_msg("%s not in %s", want[i], g_rp);
    check("R.join()", t, ",about:client,TypeError");
    tab_close(t);
}

/* A style attribute written as text is the document's own style; el.style is not (spec/csp.md). */
static void test_a_script_writes_a_style_attribute(void **state) {
    (void)state;
    static const char HTML[] = "<html><body><p id=a>a</p><p id=b>b</p><div id=d></div><script nonce=n1>var a=document.getElementById('a'),b=document.getElementById('b');"
        "function c(e){return getComputedStyle(e).color}function rgb(e){return c(e)==='rgb(255, 0, 0)'?'red':'no'}var R=[];"
        "a.setAttribute('style','color:red');R.push(rgb(a));a.setAttribute('STYLE','color:red');R.push(rgb(a));"
        "a.style.color='red';R.push(rgb(a));a.style.cssText='color:red';R.push(rgb(a));var k=a.cloneNode(true);document.body.appendChild(k);R.push(rgb(k));"
        "a.setAttribute('style','top:0');R.push(rgb(a));"
        "var t=document.createAttribute('style');t.value='color:red';b.setAttributeNode(t);R.push(rgb(b));b.setAttributeNS(null,'style','color:red');R.push(rgb(b));"
        "var d=document.getElementById('d');d.innerHTML='<i><u style=\"color:red\" title=x>u</u></i>';R.push(rgb(d.querySelector('u')),d.querySelector('u').title);"
        "d.insertAdjacentHTML('beforeend','<s style=\"color:red\">s</s>');R.push(rgb(d.querySelector('s')));"
        "d.setAttribute('title','color:red');R.push(d.title);window.R=R.join()</script></body></html>";
    tab *t = load("script-src 'nonce-n1'; style-src 'self'", HTML);
    check("R", t, "no,no,red,red,red,no,no,no,no,x,no,color:red");
    tab_close(t);
    t = load("script-src 'nonce-n1'; style-src 'unsafe-inline'", HTML);
    check("R", t, "red,red,red,red,red,no,red,red,red,x,red,color:red");
    tab_close(t);
}

static void test_a_script_sends_a_form(void **state) {
    (void)state;
    static const char SEND[] = "document.forms[0].submit();1";
    static const char HTML[] = "<html><body><form action='https://b.test/in'><input name=q value=1></form></body></html>";
    for (int on = 0; on < 2; ++on) {
        tab *t = load(on ? "form-action 'self'" : "default-src 'self'", HTML);
        tab_page p;
        int went = 0;
        check(SEND, t, "1");
        for (int i = 0; i < 3; ++i) {
            assert_int_equal(tab_tick(t, 20, &p), TAB_OK);
            went |= p.nav_url != NULL && strstr(p.nav_url, "https://b.test/in") != NULL;
            tab_page_free(&p);
        }
        assert_int_equal(went, !on);
        tab_close(t);
    }
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_no_policy_changes_nothing), cmocka_unit_test(test_frame_src), cmocka_unit_test(test_scripts_of_the_source),
        cmocka_unit_test(test_meta_policy_adds_up), cmocka_unit_test(test_inserted_scripts), cmocka_unit_test(test_module_graph),
        cmocka_unit_test(test_compiling_strings), cmocka_unit_test(test_connections_sheets_and_base),
        cmocka_unit_test(test_the_parent_learns_who_asks), cmocka_unit_test(test_inline_style), cmocka_unit_test(test_without_js), cmocka_unit_test(test_a_script_writes_a_style_attribute), cmocka_unit_test(test_referrer_policy_of_an_element), cmocka_unit_test(test_a_script_sends_a_form),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
