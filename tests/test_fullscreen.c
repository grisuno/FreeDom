#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>
#include <cmocka.h>

#include "chrome_layout.h"
#include "css_select.h"
#include "tab.h"

/* spec/fullscreen.md: the page's half, through a real worker. */

static const char H[] =
    "<style>#p{width:50px;height:20px;margin:9px;transform:translateX(5px);max-width:60px}#p:fullscreen{color:#010203}</style>"
    "<div id=p>x</div><dialog id=g>d</dialog><script>var p=document.getElementById('p'), L=[];"
    "['fullscreenchange','fullscreenerror'].forEach(function(t){ document.addEventListener(t,function(e){ L.push(t+':'+(e.target.id||e.target.nodeName)); }); });"
    "function go(e){ e.requestFullscreen().then(function(){ L.push('in'); },function(x){ L.push(x.name+': '+x.message); }); }</script>";

static tab *g_tab;

static void run(const char *js, tab_page *p) {
    memset(p, 0, sizeof *p);
    tab_eval_result r;
    assert_int_equal(tab_eval(g_tab, js, strlen(js), &r), TAB_OK);
    tab_eval_result_free(&r);
    assert_int_equal(tab_tick(g_tab, 50, p), TAB_OK);
}

static void eval(const char *js, const char *expected) {
    tab_eval_result r;
    assert_int_equal(tab_eval(g_tab, js, strlen(js), &r), TAB_OK);
    assert_non_null(r.value);
    if (strcmp(r.value, expected) != 0) print_error("%s\n", js);
    assert_string_equal(r.value, expected);
    tab_eval_result_free(&r);
}

/* The one fullscreen request of a page answer: its id, and what it asks. */
static int asked(const tab_page *p, char *what) {
    int id = -1;
    for (size_t i = 0; i < p->nws; ++i)
        if (p->ws[i].kind == TAB_WS_FULLSCREEN) { assert_int_equal(id, -1); id = p->ws[i].id; *what = p->ws[i].data[0]; }
    return id;
}

static void answer(int id, const char *v, tab_page *p) {
    memset(p, 0, sizeof *p);
    assert_int_equal(tab_ws_event(g_tab, id, TAB_WSE_FULLSCREEN, 0, v, 1, p), TAB_OK);
}

static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t blen, int *st, char **ob,
                    size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)blen; (void)st; (void)ob; (void)ol; (void)oct;
    return -1;
}

static int setup(void **state) {
    (void)state;
    tab_page p;
    if (tab_open(&g_tab) != TAB_OK) return -1;
    tab_set_fetcher(g_tab, no_fetch, NULL);
    tab_set_net_allowed(g_tab, 1);
    if (tab_load_full(g_tab, H, sizeof H - 1, "https://site.test/", 1, 1, 1, &p) != TAB_OK) return -1;
    tab_page_free(&p);
    return 0;
}
static int teardown(void **state) { (void)state; tab_close(g_tab); return 0; }

static void test_enter_and_leave(void **state) {
    (void)state;
    tab_page p;
    char what = 0;
    eval("[document.fullscreenEnabled,document.fullscreenElement].join()", "true,");
    run("L.length=0; go(p)", &p);
    int id = asked(&p, &what);
    assert_true(id > 0);
    assert_int_equal(what, '1');
    tab_page_free(&p);
    eval("L.length+String(document.fullscreenElement)", "0null");           /* nothing before the window agrees */
    answer(id, "1", &p);
    tab_page_free(&p);
    eval("L.join('|')+document.fullscreenElement.id+p.matches(':fullscreen')", "fullscreenchange:p|inptrue");
    eval("var c=getComputedStyle(p); [c.position,c.marginTop,c.color,c.maxWidth].join('|')", "fixed|0px|rgb(1, 2, 3)|none");
    run("L.length=0; document.exitFullscreen().then(function(){ L.push('out'); })", &p);
    id = asked(&p, &what);
    assert_true(id > 0);
    assert_int_equal(what, '0');
    tab_page_free(&p);
    answer(0, "0", &p);
    tab_page_free(&p);
    eval("L.join('|')+document.fullscreenElement+p.matches(':fullscreen')+p.hasAttribute('style')", "fullscreenchange:p|outnullfalsefalse");
}

static void test_refused(void **state) {
    (void)state;
    tab_page p;
    char what = 0;
    run("L.length=0; go(p)", &p);
    int id = asked(&p, &what);
    tab_page_free(&p);
    answer(id, "0", &p);
    tab_page_free(&p);
    eval("L.join('|')+document.fullscreenElement", "fullscreenerror:p|TypeError: Fullscreen request deniednull");
    run("L.length=0; go(document.getElementById('g')); go(document.createElement('div'))", &p);
    assert_int_equal(asked(&p, &what), -1);
    tab_page_free(&p);
    eval("L.filter(function(x){ return /denied/.test(x); }).length", "2");
    run("L.length=0; document.exitFullscreen().catch(function(e){ L.push(e.name); })", &p);
    assert_int_equal(asked(&p, &what), -1);
    tab_page_free(&p);
    eval("L.join()", "TypeError");
    answer(id, "1", &p);                                                    /* an answer nobody waits for */
    tab_page_free(&p);
    eval("String(document.fullscreenElement)", "null");
}

static void test_the_window_takes_it_back(void **state) {
    (void)state;
    tab_page p;
    char what = 0;
    run("L.length=0; go(p)", &p);
    int id = asked(&p, &what);
    tab_page_free(&p);
    answer(id, "1", &p);
    tab_page_free(&p);
    answer(0, "0", &p);                                                     /* Esc */
    tab_page_free(&p);
    eval("L.join('|')+document.fullscreenElement", "fullscreenchange:p|in|fullscreenchange:pnull");
    run("L.length=0; go(p)", &p);
    id = asked(&p, &what);
    tab_page_free(&p);
    answer(id, "1", &p);
    tab_page_free(&p);
    run("p.remove()", &p);                                                  /* its element left the tree */
    assert_true(asked(&p, &what) > 0);
    assert_int_equal(what, '0');
    tab_page_free(&p);
    answer(0, "0", &p);
    tab_page_free(&p);
    eval("L[L.length-1]", "fullscreenchange:#document");
}

/* A window that changes size: @media and vw follow it without a load, whoever the page is. */
static void resized(int trusted) {
    static const char R[] = "<style>#a{width:50vw}#b{display:none}@media (max-width:600px){#b{display:block}}</style><div id=a>a</div><div id=b>narrow</div>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_viewport(t, 1000, 700);
    if (trusted) { tab_set_fetcher(t, no_fetch, NULL); tab_set_net_allowed(t, 1); }
    assert_int_equal(tab_load_full(t, R, sizeof R - 1, "https://site.test/", trusted, 0, 0, &p), TAB_OK);
    const size_t wide = p.view->count;
    tab_page_free(&p);
    tab_set_lazy_ticks(t, 1);
    for (int round = 0; round < 2; ++round) {
        assert_int_equal(tab_resize(t, 500, 700), TAB_OK);
        assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
        assert_non_null(p.view);
        assert_true(p.view->count > wide);
        tab_page_free(&p);
        assert_int_equal(tab_resize(t, 1000, 700), TAB_OK);
        assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
        assert_non_null(p.view);
        assert_int_equal(p.view->count, wide);
        tab_page_free(&p);
    }
    assert_int_equal(tab_resize(NULL, 1, 1), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_resize(t, -5, 0), TAB_OK);
    tab_close(t);
}
static void test_resize(void **state) { (void)state; resized(1); resized(0); }

static void test_hidden_chrome(void **state) {
    (void)state;
    chl_layout l;
    int at = 0;
    assert_int_equal(chl_compute(900, 1, 2, 0, &l), CHL_OK);
    chl_hide(&l);
    assert_true(l.content_top <= 0.0 && l.toolbar_top <= 0.0);
    for (double y = 0; y < 120; y += 3)
        for (double x = 0; x < 900; x += 7) assert_int_equal(chl_hit(&l, x, y, &at), CHL_PART_CONTENT);
    chl_hide(NULL);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_enter_and_leave),
        cmocka_unit_test(test_refused),
        cmocka_unit_test(test_the_window_takes_it_back),
        cmocka_unit_test(test_resize),
        cmocka_unit_test(test_hidden_chrome),
    };
    return cmocka_run_group_tests(tests, setup, teardown);
}
