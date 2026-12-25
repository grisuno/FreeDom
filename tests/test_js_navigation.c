#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "tab.h"

/* window.navigation (spec/js_navigation.md) through a real worker. */

static void expect_eval(tab *t, const char *js, const char *expected) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    assert_non_null(r.value);
    if (r.is_exception || strcmp(r.value, expected) != 0) print_error("%s\n", js);
    assert_string_equal(r.value, expected);
    tab_eval_result_free(&r);
}

static const char H[] =
    "<body><a id=in href='/two?x=1'>in</a> <a id=out href='https://other.test/'>out</a> <a id=blank target=_blank href='/b'>b</a>"
    "<a id=frag href='#f'>f</a><script>var log=[]; function note(e){ log.push(e.type+':'+(e.navigationType||'')); }\n"
    "['navigate','navigatesuccess','navigateerror','currententrychange'].forEach(function(n){ navigation.addEventListener(n,note); });\n"
    "function took(){ var l=log.join(' '); log=[]; return l; }</script>";

static tab *page(void) {
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/one", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    return t;
}

static dom_node_id node(tab *t, const char *js) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    dom_node_id n = (dom_node_id)strtol(r.value, NULL, 10);
    tab_eval_result_free(&r);
    return n;
}

static void test_surface(void **state) {
    (void)state;
    tab *t = page();
    expect_eval(t, "String(navigation)+Object.prototype.toString.call(navigation.currentEntry)", "[object Navigation][object NavigationHistoryEntry]");
    expect_eval(t, "navigation instanceof EventTarget && navigation===window.navigation", "true");
    expect_eval(t, "try{ new Navigation() }catch(e){ e.message }", "Illegal constructor.");
    expect_eval(t, "Navigation.prototype.navigate.toString()", "function navigate() {\n    [native code]\n}");
    expect_eval(t, "var e=navigation.currentEntry; [e.url,e.index,e.sameDocument,e.key.length,e.id!==e.key,navigation.entries().length,navigation.canGoBack,navigation.canGoForward,navigation.transition,e.getState()].join()",
                "https://site.test/one,0,true,36,true,1,false,false,,");
    expect_eval(t, "typeof __histLink", "undefined");
    tab_close(t);
}

static void test_push_state_is_seen_and_can_be_refused(void **state) {
    (void)state;
    tab *t = page();
    expect_eval(t, "var k=navigation.currentEntry.key; history.pushState({a:1},'','/p'); took()", "navigate:push currententrychange:push");
    expect_eval(t, "[location.pathname,navigation.currentEntry.url,navigation.currentEntry.index,navigation.canGoBack,k!==navigation.currentEntry.key].join()",
                "/p,https://site.test/p,1,true,true");
    expect_eval(t, "k=navigation.currentEntry.key; var i=navigation.currentEntry.id; history.replaceState(null,'','/q'); [took(),k===navigation.currentEntry.key,i===navigation.currentEntry.id].join()",
                "navigatesuccess: navigate:replace currententrychange:replace,true,false");
    expect_eval(t, "navigation.onnavigate=function(e){ e.preventDefault(); }; history.pushState(null,'','/no'); [location.pathname,history.length].join()", "/q,2");
    expect_eval(t, "took()", "navigatesuccess: navigate:push navigateerror:");
    tab_close(t);
}

static void test_navigate_intercepted(void **state) {
    (void)state;
    tab *t = page();
    expect_eval(t, "var seen=''; navigation.onnavigate=function(e){ if(!e.canIntercept) return; seen=[e.navigationType,e.destination.url,e.destination.sameDocument,e.info,e.userInitiated,(e.destination.getState()||{}).n].join();\n"
                   " e.intercept({handler:async function(){ seen+='|'+location.pathname+'|'+(navigation.transition&&navigation.transition.from.url); }}); };\n"
                   "var R=navigation.navigate('/two',{state:{n:7},info:'hi'}), out=''; R.committed.then(function(e){ out+='c'+e.index; }); R.finished.then(function(e){ out+='f'+e.getState().n; }); seen",
                "push,https://site.test/two,false,hi,false,7|/two|https://site.test/one");
    expect_eval(t, "out+' '+took()+' '+navigation.transition", "c1f7 navigate:push currententrychange:push navigatesuccess: null");
    expect_eval(t, "location.href='/three'; [location.pathname,history.length,took()].join()", "/three,3,navigate:push currententrychange:push");
    /* A handler that fails. */
    expect_eval(t, "navigation.onnavigate=function(e){ e.intercept({handler:function(){ return Promise.reject(new Error('bad')); }}); }; out=''; took(); navigation.navigate('/four').finished.catch(function(e){ out=e.message; }); 1", "1");
    expect_eval(t, "out+' '+took()", "bad navigate:push currententrychange:push navigateerror:");
    /* A new one ends the one before. */
    expect_eval(t, "var sig; navigation.onnavigate=function(e){ sig=sig||e.signal; e.intercept({handler:function(){ return new Promise(function(){}); }}); }; out=''; navigation.navigate('/a').finished.catch(function(e){ out=e.name; }); navigation.navigate('/b'); [sig.aborted,location.pathname].join()",
                "true,/b");
    expect_eval(t, "out", "AbortError");
    tab_close(t);
}

static void test_limits(void **state) {
    (void)state;
    tab *t = page();
    expect_eval(t, "var why=''; navigation.onnavigate=function(e){ why=e.canIntercept+' '; try{ e.intercept(); }catch(x){ why+=x.name; } e.preventDefault(); }; navigation.navigate('https://other.test/x'); why", "false SecurityError");
    expect_eval(t, "var n=''; navigation.traverseTo('nope').committed.catch(function(e){ n+=e.name; }); navigation.back().finished.catch(function(e){ n+=' '+e.name; }); navigation.navigate('javascript:1').committed.catch(function(e){ n+=' '+e.name; }); 1", "1");
    expect_eval(t, "n", "InvalidStateError InvalidStateError NotSupportedError");
    expect_eval(t, "try{ navigation.navigate('/x',{history:'no'}) }catch(e){ e.name }", "TypeError");
    expect_eval(t, "navigation.onnavigate=null; navigation.updateCurrentEntry({state:{z:1}}); [navigation.currentEntry.getState().z,navigation.currentEntry.getState()===navigation.currentEntry.getState()].join()", "1,false");
    /* precommit: the address waits, and may change. */
    expect_eval(t, "navigation.onnavigate=function(e){ e.intercept({precommitHandler:function(c){ c.redirect('/there'); return Promise.resolve(); }}); }; navigation.navigate('/here'); location.pathname", "/one");
    expect_eval(t, "location.pathname", "/there");
    tab_close(t);
}

static void test_links_and_back(void **state) {
    (void)state;
    tab *t = page();
    tab_page p;
    expect_eval(t, "navigation.onnavigate=function(e){ log.push(e.userInitiated+','+e.hashChange+','+(e.sourceElement&&e.sourceElement.id)); if(e.canIntercept&&!e.hashChange) e.intercept(); }; 1", "1");
    assert_int_equal(tab_click(t, node(t, "document.getElementById('in')._h"), &p), TAB_OK);
    assert_int_equal(p.default_prevented, 1);                /* the page took it: no load */
    assert_null(p.nav_url);
    tab_page_free(&p);
    expect_eval(t, "location.href+' '+took()", "https://site.test/two?x=1 navigate:push true,false,in currententrychange:push navigatesuccess:");
    assert_int_equal(tab_click(t, node(t, "document.getElementById('out')._h"), &p), TAB_OK);
    assert_int_equal(p.default_prevented, 0);
    tab_page_free(&p);
    assert_int_equal(tab_click(t, node(t, "document.getElementById('blank')._h"), &p), TAB_OK);
    assert_int_equal(p.default_prevented, 0);
    tab_page_free(&p);
    expect_eval(t, "took()", "navigate:push true,false,out");
    /* Back, as the window does it. */
    expect_eval(t, "navigation.onnavigate=null; var pops=0; addEventListener('popstate',function(){ pops++; log.push('popstate'); }); var bk=''; navigation.back().finished.then(function(e){ bk=e.url; }); 1", "1");
    assert_int_equal(tab_popstate(t, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "[took(),bk,navigation.currentEntry.index,navigation.canGoForward,pops].join()", "navigate:traverse currententrychange:traverse popstate navigatesuccess:,https://site.test/one,0,true,1");
    /* Forward, asked by a script that then says no: the window is not asked to move. */
    expect_eval(t, "var no=''; navigation.onnavigate=function(e){ no=e.cancelable+','+e.destination.index; e.preventDefault(); }; navigation.forward().committed.catch(function(e){ no+=','+e.name; }); history.forward(); __histGo", "0");
    expect_eval(t, "navigation.onnavigate=null; took(); no", "true,1,AbortError");
    /* A push from here drops what was ahead. */
    expect_eval(t, "var gone=0; navigation.entries()[1].ondispose=function(){ gone++; }; history.pushState(null,'','/z'); [gone,navigation.entries().length].join()", "1,2");
    tab_close(t);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_surface),
        cmocka_unit_test(test_push_state_is_seen_and_can_be_refused),
        cmocka_unit_test(test_navigate_intercepted),
        cmocka_unit_test(test_limits),
        cmocka_unit_test(test_links_and_back),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
