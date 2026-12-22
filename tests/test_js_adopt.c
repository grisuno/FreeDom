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

/* Components that share one large sheet (every Lit + Tailwind site): the sheet is composed once, so
 * the page's adopted CSS stays the sum of its sheets, and each list keeps its own order. */
static void test_shared_sheet_is_composed_once(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<div id=w></div><script>"
            "var big='.late{display:none}'; for(var i=0;i<3000;i++) big+='.u'+i+'{color:red;padding:'+(i%9)+'px;margin:0;border:0 solid blue}';"
            "var sh=new CSSStyleSheet(); sh.replaceSync(big); var w=document.getElementById('w');"
            "for(var k=0;k<60;k++){ var h=document.createElement('div'), sr=h.attachShadow({mode:'open'}), own=new CSSStyleSheet();"
            " own.replaceSync('.p'+k+'{display:none} .late{display:block} :host{position:relative}');"
            " sr.adoptedStyleSheets=[own,sh]; sr.innerHTML='<p class=p'+k+'>HID'+k+'</p><p class=p'+(k+1)+'>SEEN'+k+'</p><b class=late>LATE</b>';"
            " w.appendChild(h); }</script>", &p);
    assert_true(view_has_text(p.view, "SEEN0"));
    assert_true(view_has_text(p.view, "SEEN59"));
    assert_false(view_has_text(p.view, "HID0"));
    assert_false(view_has_text(p.view, "HID59"));
    assert_false(view_has_text(p.view, "LATE"));   /* the shared sheet comes last in every list */
    tab_page_free(&p);
    /* Adopting is not a DOM mutation, yet it restyles. */
    run(t, "var s9=new CSSStyleSheet(); s9.replaceSync('p{display:none}');"
           "w.firstChild.shadowRoot.adoptedStyleSheets=[s9]; 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_false(view_has_text(p.view, "SEEN0"));
    assert_true(view_has_text(p.view, "SEEN59"));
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

static void check_title(const char *html, const char *want) {
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, html, &p);
    assert_string_equal(p.title, want);
    tab_page_free(&p);
    tab_close(t);
}

/* spec/js_cssrule.md */
static void test_rules_are_objects(void **state) {
    (void)state;
    check_title("<title>T</title><style>a{color:red}@media print{b{color:blue}}@supports (x:y){}</style><script>"
                "var s=document.querySelector('style').sheet,r=s.cssRules;"
                "document.title=[r.length,r[0] instanceof CSSStyleRule,r[0] instanceof CSSRule,r[0]===s.cssRules[0],"
                " r[0].selectorText,r[0].style.color,r[0].type,r[0].cssText,r[1] instanceof CSSMediaRule,r[1].conditionText,"
                " r[1].cssRules[0].style.color,r[1].cssRules[0].parentRule===r[1],r[1].cssRules[0].parentStyleSheet===s,"
                " r[2] instanceof CSSSupportsRule,String(r),s instanceof CSSStyleSheet,s.ownerNode.tagName,"
                " Array.from(r).length].join('|')</script>",
                "3|true|true|true|a|red|1|a { color: red; }|true|print|blue|true|true|true|[object CSSRuleList]|true|STYLE|3");
    check_title("<title>T</title><style>@media screen, (min-width:1px){b{color:blue}}</style><script>"
                "var m=document.querySelector('style').sheet.cssRules[0].media; m.appendMedium('print');"
                "document.title=[m[0],m[2],m[3],m.length,Array.from(m).length,[...m][1],1 in m,m instanceof MediaList].join('|')</script>",
                "screen|print||3|3|(min-width:1px)|true|true");
}

static void test_sheet_disabled(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<title>T</title><style id=s>.a{display:none}</style><p class=a>ALPHA</p><p>KEEP</p><script>"
            "var s=document.getElementById('s').sheet,n=document.createElement('style');"
            "document.head.insertBefore(n,document.head.firstChild);n.textContent='i{}';"
            "document.title=[s.disabled,document.styleSheets.length,document.styleSheets[0].ownerNode===n].join()</script>", &p);
    assert_string_equal(p.title, "false,2,true");
    assert_false(view_has_text(p.view, "ALPHA"));
    tab_page_free(&p);
    run(t, "s.disabled=true; 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_true(view_has_text(p.view, "ALPHA"));
    tab_page_free(&p);
    run(t, "s.disabled=false; 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_false(view_has_text(p.view, "ALPHA"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_rule_edits_reach_the_render(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    load(t, "<style>.a{color:red}@media all{.b{color:red}}</style><style id=e></style>"
            "<p class=a>ALPHA</p><p class=b>BRAVO</p><p class=c>CHARLIE</p><p>KEEP</p>", &p);
    assert_true(view_has_text(p.view, "ALPHA") && view_has_text(p.view, "BRAVO"));
    tab_page_free(&p);
    run(t, "var r=document.querySelector('style').sheet.cssRules; r[0].style.display='none';"
           "r[1].cssRules[0].style.setProperty('display','none');"
           "var i=document.getElementById('e').sheet.insertRule('.c{display:none}'); if(i!==0) throw 1; 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_false(view_has_text(p.view, "ALPHA"));
    assert_false(view_has_text(p.view, "BRAVO"));
    assert_false(view_has_text(p.view, "CHARLIE"));
    assert_true(view_has_text(p.view, "KEEP"));
    tab_page_free(&p);
    run(t, "document.querySelector('style').sheet.cssRules[0].selectorText='.none';"
           "document.getElementById('e').sheet.deleteRule(0); 1");
    assert_int_equal(tab_tick(t, 1, &p), TAB_OK);
    assert_non_null(p.view);
    assert_true(view_has_text(p.view, "ALPHA"));
    assert_true(view_has_text(p.view, "CHARLIE"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_sheet_errors_and_owner(void **state) {
    (void)state;
    check_title("<title>T</title><style id=x></style><script>function e(f){try{f();return 'none'}catch(x){return x.name}}"
                "var D=document.implementation.createHTMLDocument(''),b=D.createElement('style');"
                "var loose=document.createElement('style').sheet; D.head.appendChild(b); b.sheet.insertRule('a{color:red}',0);"
                "var s=document.getElementById('x').sheet, n=s.cssRules, c=new CSSStyleSheet();"
                "document.title=[loose,b.sheet.cssRules[0] instanceof CSSStyleRule,b.sheet.cssRules.length,"
                " e(function(){s.insertRule('a{}',9)}),e(function(){s.insertRule('')}),e(function(){s.insertRule('a{}b{}')}),"
                " e(function(){s.insertRule('a')}),e(function(){s.deleteRule(0)}),n.length,s.insertRule('i{}'),n.length,"
                " e(function(){new CSSStyleRule()}),e(function(){document.adoptedStyleSheets=[s]}),"
                " document.styleSheets.length,document.styleSheets[0]===s].join('|')</script>",
                "|true|1|IndexSizeError|SyntaxError|SyntaxError|SyntaxError|IndexSizeError|0|0|1|TypeError|NotAllowedError|1|true");
}

static void test_group_and_keyframes(void **state) {
    (void)state;
    check_title("<title>T</title><style>@keyframes k{from{top:0}to{top:9px}}@layer a,b;@media (min-width:1px){}"
                ".p{color:red;& .q{color:blue}}@font-face{font-family:F;src:url(x)}</style><script>"
                "var s=document.querySelector('style').sheet,r=s.cssRules;"
                "r[2].insertRule('i{color:red}'); r[0].appendRule('50%{top:3px}'); r[0].deleteRule('from');"
                "document.title=[r[0].name,r[0].cssRules.length,r[0].findRule('50%').style.top,r[1].nameList.join('+'),"
                " r[2].cssRules.length,r[2].media.mediaText,r[3].style.length,r[3].cssRules.length,r[4].constructor.name,"
                " r[4].style.getPropertyValue('font-family'),s.ownerNode.textContent.indexOf('i{color:red}')>0].join('|')</script>",
                "k|2|3px|a+b|1|(min-width:1px)|1|1|CSSFontFaceRule|F|true");
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_document_adopts_and_reacts),
        cmocka_unit_test(test_rules_are_objects),
        cmocka_unit_test(test_sheet_disabled),
        cmocka_unit_test(test_rule_edits_reach_the_render),
        cmocka_unit_test(test_sheet_errors_and_owner),
        cmocka_unit_test(test_group_and_keyframes),
        cmocka_unit_test(test_adopted_sheets_come_after_document_sheets),
        cmocka_unit_test(test_shadow_root_adopts_scoped),
        cmocka_unit_test(test_shared_sheet_is_composed_once),
        cmocka_unit_test(test_contract_errors),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
