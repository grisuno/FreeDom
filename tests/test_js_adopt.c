/*
 * test_js_adopt -- constructable stylesheets and adoptedStyleSheets reach the render
 * (spec/js_adopt.md), through a real confined worker.
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "page_view.h"
#include "tab.h"

static int view_has_text(const pv_view *v, const char *want) {
    for (size_t i = 0; v != NULL && i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strstr(r->text, want) != NULL) return 1;
    }
    return 0;
}

static void run(tab *t, const char *js) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    assert_int_equal(r.is_exception, 0);
    tab_eval_result_free(&r);
}

static void load(tab *t, const char *html, tab_page *p) {
    assert_int_equal(tab_load_ex(t, html, strlen(html), 1, p), TAB_OK);
}

static void test_document_adopts_and_reacts(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<title>T</title><p class=ad>ADVERT</p><p class=keep>KEEP</p><p class=two>SECOND</p>"
            "<script>var s=new CSSStyleSheet(); s.replaceSync('.ad{display:none}');"
            "document.adoptedStyleSheets=[s];"
            "document.title=[s instanceof StyleSheet, 'adoptedStyleSheets' in Document.prototype,"
            " 'replace' in CSSStyleSheet.prototype, s.cssRules.length, document.adoptedStyleSheets.length].join();"
            "</script>", &p);
    assert_string_equal(p.title, "true,true,true,1,1");
    assert_false(view_has_text(p.view, "ADVERT"));
    assert_true(view_has_text(p.view, "KEEP"));
    assert_true(view_has_text(p.view, "SECOND"));
    tab_page_free(&p);

    /* push is observed (an observable array, not a copy) */
    run(t, "var s2=new CSSStyleSheet(); s2.replaceSync('.two{display:none}');"
           "document.adoptedStyleSheets.push(s2); 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_false(view_has_text(p.view, "SECOND"));
    assert_false(view_has_text(p.view, "ADVERT"));
    tab_page_free(&p);

    /* the sheet is live: emptying it shows the advert again */
    run(t, "document.adoptedStyleSheets[0].replaceSync(''); 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_true(view_has_text(p.view, "ADVERT"));
    assert_false(view_has_text(p.view, "SECOND"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_adopted_sheets_come_after_document_sheets(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<style>.o{display:none}</style><p class=o>ORDERED</p>"
            "<script>var s=new CSSStyleSheet(); s.replaceSync('.o{display:block}');"
            "document.adoptedStyleSheets=[s];</script>", &p);
    assert_true(view_has_text(p.view, "ORDERED"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_shadow_root_adopts_scoped(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<p>OUTSIDE</p><div id=h></div>"
            "<script>var sr=document.getElementById('h').attachShadow({mode:'open'});"
            "var s=new CSSStyleSheet(); s.replaceSync('p{display:none} span{color:red}');"
            "sr.adoptedStyleSheets=[s]; sr.innerHTML='<p>INSIDE</p><span>SHOWN</span>';</script>", &p);
    assert_true(view_has_text(p.view, "OUTSIDE"));
    assert_true(view_has_text(p.view, "SHOWN"));
    assert_false(view_has_text(p.view, "INSIDE"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_contract_errors(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<title>T</title><script>var out=[];"
            "try{ document.adoptedStyleSheets=[{}]; out.push('no'); }catch(e){ out.push(e.name); }"
            "out.push(document.adoptedStyleSheets.length);"
            "try{ document.adoptedStyleSheets.push(1); out.push('no'); }catch(e){ out.push(e.name); }"
            "var s=new CSSStyleSheet(); s.replace('@import url(x.css); .a{color:red} .b{color:blue}').then(function(r){"
            " out.push(r===s, s.cssRules.length, s.cssRules[0].selectorText);"
            " s.insertRule('.c{color:green}', 0); out.push(s.cssRules[0].selectorText); s.deleteRule(0);"
            " out.push(s.cssRules.length); document.title=out.join(); });"
            "</script>", &p);
    assert_string_equal(p.title, "TypeError,0,TypeError,true,2,.a,.c,2");
    tab_page_free(&p);
    tab_close(t);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_document_adopts_and_reacts),
        cmocka_unit_test(test_adopted_sheets_come_after_document_sheets),
        cmocka_unit_test(test_shadow_root_adopts_scoped),
        cmocka_unit_test(test_contract_errors),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
