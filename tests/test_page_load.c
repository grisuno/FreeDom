/* test_page_load -- page_load, image_loader and the tab's non-waiting calls (spec/page_load.md) */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <setjmp.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <poll.h>
#include <time.h>
#include <unistd.h>
#include <cmocka.h>

#include "image_loader.h"
#include "req_meta.h"
#include "page_load.h"
#include "tab.h"

/* A 1x1 red PNG. */
#define PNG1 "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mP8z8DwHwAFBQIAX8jx0gAAAABJRU5ErkJggg=="

static double now_s(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static int no_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,
                    char **body, size_t *len, char **ct) {
    (void)m; (void)url; (void)b; (void)bl;
    *st = 0; *body = NULL; *len = 0; *ct = NULL;
    if (ctx != NULL) usleep(*(const int *)ctx);
    return -1;
}

static il_result *next(int fd) {
    struct pollfd p = { fd, POLLIN, 0 };
    il_result *r = NULL;
    assert_int_equal(poll(&p, 1, 10000), 1);
    assert_int_equal(read(fd, &r, sizeof r), (ssize_t)sizeof r);
    return r;
}

static void test_images_arrive_decoded(void **state) {
    (void)state;
    int p[2];
    assert_int_equal(pipe(p), 0);
    il_loader *l = il_new(no_fetch, NULL, NULL, p[1]);
    assert_non_null(l);
    assert_int_equal(il_request(l, PNG1, NULL), 0);
    il_result *r = next(p[0]);
    assert_true(r->uid == il_uid(l));
    assert_string_equal(r->href, PNG1);
    assert_non_null(r->pixels.data);
    assert_int_equal(r->pixels.width, 1);
    il_result_free(r);
    assert_int_equal(il_request(l, "freedom-data:k", PNG1), 0);   /* named by a reference */
    r = next(p[0]);
    assert_string_equal(r->href, "freedom-data:k");
    assert_non_null(r->pixels.data);
    il_result_free(r);
    assert_int_equal(il_request(l, "https://x.test/a.png", NULL), 0);   /* refused by the gate */
    r = next(p[0]);
    assert_null(r->pixels.data);
    il_result_free(r);
    il_close(l);
    close(p[0]);
    close(p[1]);
}

static int asked_as(void *ctx, const char *m, const char *url, const char *b, size_t bl,
                    int *st, char **body, size_t *len, char **ct) {
    (void)m; (void)url; (void)b; (void)bl;
    rqm_ask a = rqm_get_ask();
    snprintf((char *)ctx, 64, "%d %s %d", (int)a.dest, a.initiator != NULL ? a.initiator : "-", a.rpolicy);
    *st = 0; *body = NULL; *len = 0; *ct = NULL;
    return -1;
}

/* An iframe's picture is fetched in the frame's name, whoever asks next on that thread. */
static void test_an_image_keeps_who_asked(void **state) {
    (void)state;
    int p[2];
    char seen[64] = "", want[64];
    assert_int_equal(pipe(p), 0);
    il_loader *l = il_new(asked_as, seen, NULL, p[1]);
    char who[] = "https://frame.test/";
    rqm_ask outer = rqm_set_ask((rqm_ask){ .dest = RQM_IMAGE, .initiator = who, .rpolicy = RQM_RP_NO_REFERRER });
    assert_int_equal(il_request(l, "https://x.test/a.png", NULL), 0);
    (void)rqm_set_ask(outer);
    memset(who, 'z', sizeof who - 1);
    il_result_free(next(p[0]));
    snprintf(want, sizeof want, "%d https://frame.test/ %d", (int)RQM_IMAGE, (int)RQM_RP_NO_REFERRER);
    assert_string_equal(seen, want);
    assert_int_equal(il_request(l, "https://x.test/b.png", NULL), 0);
    il_result_free(next(p[0]));
    snprintf(want, sizeof want, "%d - 0", (int)RQM_IMAGE);
    assert_string_equal(seen, want);
    il_close(l);
    close(p[0]);
    close(p[1]);
}

static int g_freed;
static void note_free(void *ctx) { (void)ctx; __atomic_add_fetch(&g_freed, 1, __ATOMIC_SEQ_CST); }

static void test_closing_a_loader_never_waits(void **state) {
    (void)state;
    int p[2], slow = 400000;
    assert_int_equal(pipe(p), 0);
    il_loader *l = il_new(no_fetch, &slow, note_free, p[1]);
    for (int i = 0; i < 40; ++i) assert_int_equal(il_request(l, "https://x.test/a.png", NULL), 0);
    double t0 = now_s();
    il_close(l);
    assert_true(now_s() - t0 < 0.2);
    for (int i = 0; i < 100 && __atomic_load_n(&g_freed, __ATOMIC_SEQ_CST) == 0; ++i) usleep(20000);
    assert_int_equal(__atomic_load_n(&g_freed, __ATOMIC_SEQ_CST), 1);   /* the last thread released it */
    struct pollfd f = { p[0], POLLIN, 0 };
    while (poll(&f, 1, 50) > 0) {
        il_result *r = NULL;
        assert_int_equal(read(p[0], &r, sizeof r), (ssize_t)sizeof r);
        il_result_free(r);
    }
    close(p[0]);
    close(p[1]);
}

static int after(void *ctx) { return now_s() > *(const double *)ctx; }

static void test_a_load_is_cancelled_while_its_script_runs(void **state) {
    (void)state;
    static const char H[] = "<p>x</p><script>for(;;){}</script>";
    double until = now_s() + 0.3;
    pgl_load l;
    memset(&l, 0, sizeof l);
    assert_int_equal(tab_open(&l.t), TAB_OK);
    l.html = H;
    l.html_len = sizeof H - 1;
    l.run_js = 1;
    l.fetch = no_fetch;
    l.cancelled = after;
    l.cancel_ctx = &until;
    double t0 = now_s();
    pgl_run(&l);
    assert_true(now_s() - t0 < 0.9);       /* the script alone would take its whole budget */
    assert_int_not_equal(l.status, TAB_OK);
    tab_page_free(&l.page);
    pgl_css_free(&l.css);
    tab_dispose(l.t);
}

static void test_a_load_returns_the_page(void **state) {
    (void)state;
    static const char H[] = "<title>T</title><p>hi</p>";
    pgl_load l;
    memset(&l, 0, sizeof l);
    assert_int_equal(tab_open(&l.t), TAB_OK);
    l.html = H;
    l.html_len = sizeof H - 1;
    l.fetch = no_fetch;
    pgl_run(&l);
    assert_int_equal(l.status, TAB_OK);
    assert_string_equal(l.page.title, "T");
    tab_page_free(&l.page);
    pgl_css_free(&l.css);
    tab_close(l.t);
}

typedef struct seen { int n; char text[64]; char title[16]; } seen;

static int css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,
                     char **body, size_t *len, char **ct) {
    (void)ctx; (void)m; (void)b; (void)bl;
    if (strstr(url, ".css") == NULL) return -1;
    *st = 200;
    *body = strdup("@font-face{font-family:i;src:url(fonts/i.woff2)}");
    *len = strlen(*body);
    *ct = strdup("text/css");
    return 0;
}

/* The sheets kept for the @font-face pass carry the URL their fonts resolve against: https, or the
 * package of an extension's page (Bitwarden's popup had no icon). */
static void test_kept_sheets_carry_their_url(void **state) {
    (void)state;
    static const char H[] = "<link rel=stylesheet href='../popup/main.css'><p>x</p>";
    static const char *const at[][2] = {
        { "https://h.example/popup/index.html", "https://h.example/popup/main.css" },
        { "moz-extension://e@x/popup/index.html", "moz-extension://e@x/popup/main.css" },
    };
    for (int i = 0; i < 2; ++i) {
        pgl_load l;
        memset(&l, 0, sizeof l);
        assert_int_equal(tab_open(&l.t), TAB_OK);
        tab_set_net_allowed(l.t, 1);
        tab_set_css_allowed(l.t, 1);
        l.html = H;
        l.html_len = sizeof H - 1;
        l.url = at[i][0];
        l.keep_css = 1;
        l.css_grant = 1;
        l.fetch = css_fetch;
        pgl_run(&l);
        assert_int_equal(l.status, TAB_OK);
        assert_int_equal(l.css.n, 1);
        assert_string_equal(l.css.url[0], at[i][1]);
        pgl_css_free(&l.css);
        tab_page_free(&l.page);
        tab_close(l.t);
    }
}

static int big_css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *status,
                         char **body, size_t *len, char **ct) {
    static const char FACE[] = "@font-face{font-family:x;src:url(x.woff2)}";
    (void)ctx;
    (void)m;
    (void)url;
    (void)b;
    (void)bl;
    const size_t pad = (size_t)200 * 1024;
    *status = 200;
    *body = (char *)malloc(pad + sizeof FACE);
    if (*body == NULL) return -1;
    memset(*body, ' ', pad);
    memcpy(*body + pad, FACE, sizeof FACE);
    *len = pad + sizeof FACE - 1;
    *ct = strdup("text/css");
    return 0;
}

/* Discord serves its faces in a 2.6 MB sheet and MDN links eighteen: neither size nor number loses one. */
static void test_faces_of_many_big_sheets_are_kept(void **state) {
    (void)state;
    enum { N = 20 };
    char h[N * 64];
    size_t n = 0;
    for (int i = 0; i < N; ++i) n += (size_t)snprintf(h + n, sizeof h - n, "<link rel=stylesheet href='/%d.css'>", i);
    pgl_load l;
    memset(&l, 0, sizeof l);
    assert_int_equal(tab_open(&l.t), TAB_OK);
    tab_set_net_allowed(l.t, 1);
    tab_set_css_allowed(l.t, 1);
    l.html = h;
    l.html_len = n;
    l.url = "https://h.example/";
    l.keep_css = 1;
    l.css_grant = 1;
    l.fetch = big_css_fetch;
    pgl_run(&l);
    assert_int_equal(l.css.n, N);
    assert_true(l.css.bytes < N * 64);
    pgl_css_free(&l.css);
    tab_page_free(&l.page);
    tab_close(l.t);
}

static void on_preview(void *ctx, char *title, pv_view *v) {
    seen *s = (seen *)ctx;
    s->n++;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->text != NULL && strlen(s->text) + strlen(pv_at(v, i)->text) < sizeof s->text)
            strcat(s->text, pv_at(v, i)->text);
    snprintf(s->title, sizeof s->title, "%s", title != NULL ? title : "");
    free(title);
    pv_free(v);
}

static seen load_with_preview(const char *script_src) {
    char h[512];
    snprintf(h, sizeof h, "<title>T</title><noscript>no</noscript><p id=a>before</p><script%s>"
             "</script><script>document.getElementById('a').textContent='after'</script>", script_src);
    seen s = { 0, "", "" };
    pgl_load l;
    memset(&l, 0, sizeof l);
    assert_int_equal(tab_open(&l.t), TAB_OK);
    l.html = h;
    l.html_len = strlen(h);
    l.url = "https://x.test/";
    l.run_js = 1;
    l.fetch = no_fetch;
    l.preview = on_preview;
    l.preview_ctx = &s;
    pgl_run(&l);
    assert_int_equal(l.status, TAB_OK);
    assert_non_null(strstr(l.page.text, "after"));
    tab_page_free(&l.page);
    pgl_css_free(&l.css);
    tab_close(l.t);
    return s;
}

/* A page with scripts to wait for is shown as its HTML makes it first; a light one is not. */
static void test_preview_comes_before_the_scripts(void **state) {
    (void)state;
    seen s = load_with_preview(" src='/big.js'");
    assert_int_equal(s.n, 1);
    assert_string_equal(s.title, "T");
    assert_non_null(strstr(s.text, "before"));
    assert_null(strstr(s.text, "no"));          /* scripts will run: <noscript> stays out */
    s = load_with_preview("");
    assert_int_equal(s.n, 0);
}

/* An input event runs behind the caller, reports the page's verdict, and a busy tab is let go of
 * without waiting for it. */
static void test_input_job_and_dispose(void **state) {
    (void)state;
    static const char H[] = "<p id=a>x</p><script>var a=document.getElementById('a');"
        "a.addEventListener('click',function(e){ e.preventDefault(); this.textContent='hit'; });"
        "a.addEventListener('mousedown',function(){ for(;;){} });</script>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int node = -1;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->node_id != DOM_NODE_NONE) node = (int)pv_at(p.view, i)->node_id;
    tab_page_free(&p);
    iq_item it;
    iq_item_init(&it, IQ_CLICK, node);
    assert_int_equal(tab_input_async(t, &it), TAB_OK);
    struct pollfd f = { tab_async_fd(t), POLLIN, 0 };
    assert_int_equal(poll(&f, 1, 5000), 1);
    tab_status st;
    int kind = 0;
    assert_int_equal(tab_async_finish(t, &p, &st, &kind), TAB_OK);
    assert_int_equal(st, TAB_OK);
    assert_int_equal(kind, TAB_JOB_INPUT);
    assert_int_equal(p.default_prevented, 1);
    assert_non_null(strstr(p.text, "hit"));
    tab_page_free(&p);

    iq_item_init(&it, IQ_MOUSE, node);
    strcpy(it.type, "mousedown");
    assert_int_equal(tab_input_async(t, &it), TAB_OK);
    iq_item_init(&it, IQ_CLICK, node);
    assert_int_equal(tab_input_async(t, &it), TAB_ERR_BUSY);
    usleep(50000);
    double t0 = now_s();
    tab_dispose(t);
    assert_true(now_s() - t0 < 0.2);
    usleep(200000);                          /* its thread reaps the worker */
}

static int font_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,
                      char **body, size_t *len, char **ct) {
    (void)m; (void)b; (void)bl;
    char *log = (char *)ctx;
    strcat(log, url);
    strcat(log, " ");
    *st = 200;
    *body = strdup("wOF2");
    *len = 4;
    *ct = strdup("font/woff2");
    return 0;
}

/* A face a script brings in joins the ones the document had; what is at hand is not asked for again. */
static void test_fonts_grow_without_asking_twice(void **state) {
    (void)state;
    char log[256] = "";
    static const char U[] = "https://h.example/d/";
    static const char A[] = "@font-face{font-family:a;src:url(a.woff2)}", B[] = "@font-face{font-family:b;src:url(/b.woff2)}";
    pgl_fonts *f = pgl_fonts_more(NULL, A, sizeof A - 1, U, font_fetch, log, NULL);
    assert_non_null(f);
    pgl_fonts_run(f);
    assert_string_equal(log, "https://h.example/d/a.woff2 ");
    assert_null(pgl_fonts_more(f, A, sizeof A - 1, U, font_fetch, log, NULL));   /* nothing new */
    pgl_fonts *g = pgl_fonts_more(f, B, sizeof B - 1, U, font_fetch, log, NULL);
    assert_non_null(g);
    log[0] = '\0';
    pgl_fonts_run(g);
    assert_string_equal(log, "https://h.example/b.woff2 ");
    pgl_fonts_free(f);
    pgl_fonts_free(g);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);   /* the worker re-execs this binary */
    signal(SIGPIPE, SIG_IGN);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_images_arrive_decoded),
        cmocka_unit_test(test_an_image_keeps_who_asked),
        cmocka_unit_test(test_closing_a_loader_never_waits),
        cmocka_unit_test(test_a_load_is_cancelled_while_its_script_runs),
        cmocka_unit_test(test_a_load_returns_the_page),
        cmocka_unit_test(test_kept_sheets_carry_their_url),
        cmocka_unit_test(test_faces_of_many_big_sheets_are_kept),
        cmocka_unit_test(test_preview_comes_before_the_scripts),
        cmocka_unit_test(test_input_job_and_dispose),
        cmocka_unit_test(test_fonts_grow_without_asking_twice),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
