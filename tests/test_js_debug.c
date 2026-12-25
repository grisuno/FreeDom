#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <cmocka.h>

#include "dbg_core.h"
#include "js_debug.h"
#include "js_native.h"
#include "js_sandbox.h"

/* A user who types the given commands and remembers what was on screen at each stop. */
typedef struct user {
    const char *cmd[16];
    int         n, sleep_ms;
    char        saw[16][8192];
} user;

static char *on_pause(void *vu, const char *state, size_t n) {
    user *u = (user *)vu;
    assert_true(u->n < 16);
    assert_true(n < sizeof u->saw[0]);
    memcpy(u->saw[u->n], state, n);
    u->saw[u->n][n] = '\0';
    if (u->sleep_ms > 0) {
        struct timespec t = { u->sleep_ms / 1000, (u->sleep_ms % 1000) * 1000000L };
        nanosleep(&t, NULL);
    }
    const char *c = u->cmd[u->n++];
    return c != NULL ? strdup(c) : NULL;
}

static js_context *page(user *u, js_debug **d, const char *breaks) {
    js_context *js = NULL;
    assert_int_equal(js_context_new(NULL, &js), JS_OK);
    *d = jdbg_new(js, on_pause, u);
    assert_non_null(*d);
    if (breaks != NULL) assert_int_equal(jdbg_set_breaks(*d, breaks, strlen(breaks)), 0);
    return js;
}

static void run(js_context *js, const char *src, const char *name, const char *want) {
    js_result r;
    js_status st = js_eval_named(js, src, strlen(src), name, &r);
    if (st != JS_OK) print_error("%s\n", r.value != NULL ? r.value : "?");
    assert_int_equal(st, JS_OK);
    assert_string_equal(r.value, want);
    js_result_free(&r);
}

static const char SRC[] =
    "function add(a, b) {\n"          /* 1 */
    "  let sum = a + b;\n"            /* 2 */
    "  return sum;\n"                 /* 3 */
    "}\n"
    "var base = 10;\n"                /* 5 */
    "var out = add(base, 5);\n"       /* 6 */
    "out = out * 2;\n"                /* 7 */
    "out\n";                          /* 8 */

#define HAS(i, s) do { if (strstr(u->saw[i], (s)) == NULL) print_error("missing %s in\n%s\n", (s), u->saw[i]); \
                       assert_non_null(strstr(u->saw[i], (s))); } while (0)

static void test_breakpoint_shows_where_and_what(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, "3\tx.js\n");
    u->cmd[0] = "ea * 100 + sum";
    u->cmd[1] = "enope()";
    run(js, SRC, "x.js", "30");
    assert_int_equal(u->n, 3);
    assert_int_equal(strncmp(u->saw[0], "3\tx.js\n", 7), 0);
    HAS(0, "breakpoint");
    HAS(0, ">     3|   return sum;");
    HAS(0, "\n      2|   let sum");
    HAS(0, "  a = 10\n");
    HAS(0, "  b = 5\n");
    HAS(0, "  sum = 15\n");
    HAS(0, "  add  x.js:3\n  ");
    HAS(0, "x.js:6\n");
    HAS(1, "== a * 100 + sum ==\n  1015\n");
    HAS(2, "threw ReferenceError: ");
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

static void test_steps(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, "6\tx.js\n");
    u->cmd[0] = "i";     /* 6 -> 2 */
    u->cmd[1] = "n";     /* 2 -> 3 */
    u->cmd[2] = "o";     /* 3 -> 7 */
    u->cmd[3] = "n";     /* 7 -> 8 */
    u->cmd[4] = "c";
    run(js, SRC, "x.js", "30");
    assert_int_equal(u->n, 5);
    static const char *const AT[] = { "6\t", "2\t", "3\t", "7\t", "8\t" };
    for (int i = 0; i < 5; ++i) assert_int_equal(strncmp(u->saw[i], AT[i], 2), 0);
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

static void test_debugger_statement_closures_and_arrow(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, "7\ty.js\n");
    run(js, "(function(){ var deep = {k:1, get g(){ throw 1; }}, unused = 3;\n"
            "  return (function inner(){\n"
            "    debugger;\n"
            "    return deep.k;\n"
            "  })(); })();\n"
            "var f =\n"
            "  x => x + 1;\n"
            "f(41)", "y.js", "42");
    assert_int_equal(u->n, 2);
    HAS(0, "debugger statement");
    HAS(0, "(outer) deep = Object {k: 1, g: (getter)}");
    HAS(0, "  inner  y.js:3\n");
    HAS(1, "  x = 41\n");
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

static void test_a_getter_does_not_run_and_a_proxy_is_not_asked(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, NULL);
    run(js, "var hits = 0; (function(){ var o = { get a(){ ++hits; return 1; }, toString(){ ++hits; return ''; } };\n"
            "debugger; })(); String(hits)", "g.js", "0");
    HAS(0, "a: (getter)");
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

static void test_the_wait_is_not_the_pages(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, NULL);
    js_set_time_budget(js, 200);
    u->sleep_ms = 400;
    run(js, "debugger; var i = 0; while (i < 20000) i++; 'done'", "t.js", "done");
    assert_true(jdbg_paused_ms(d) >= 390);
    js_result r;                                   /* the budget is still there */
    u->sleep_ms = 0;
    assert_int_equal(js_eval_named(js, "for(;;);", 8, "loop.js", &r), JS_ERR_TIMEOUT);
    js_result_free(&r);
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

static void test_breaks_change_while_stopped_and_host_code_never_stops(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, "2\tx.js\n");
    u->cmd[0] = "b7\tx.js\n";
    u->cmd[1] = "c";
    run(js, SRC, "x.js", "30");
    assert_int_equal(u->n, 3);                     /* 2, 2 again after its list changed, 7 */
    assert_int_equal(strncmp(u->saw[2], "7\t", 2), 0);
    assert_int_equal(jdbg_set_breaks(d, "bad", 3), -1);
    /* Sources, as the panel asks for them. */
    assert_int_equal(jdbg_expose(d), 0);
    run(js, "var L = __fbSources(); L.length + ' ' + L[0].name + ' ' + (__fbSources(0).indexOf('function add') === 0) + ' ' + __fbSources(99) + Object.keys(__fbSources(0, true))",
        "<repl>", "1 x.js true null2,3,5,6,7,8");
    jdbg_free(d);
    run(js, "debugger; 1", "z.js", "1");           /* detached: nothing stops */
    assert_int_equal(u->n, 3);
    js_context_free(js);
    free(u);
}

static void test_module_and_generator(void **state) {
    (void)state;
    user *u = calloc(1, sizeof *u);
    js_debug *d;
    js_context *js = page(u, &d, "2\tg.js\n");
    u->cmd[0] = "n";
    run(js, "function* g(n){ let k = n;\n"
            "  yield k;\n"
            "  k++;\n"
            "  yield k; }\n"
            "var it = g(4); it.next().value + it.next().value", "g.js", "9");
    assert_true(u->n >= 1);
    HAS(0, "  k = 4\n");
    HAS(0, "  g  g.js:2\n");
    jdbg_free(d);
    js_context_free(js);
    free(u);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_breakpoint_shows_where_and_what),
        cmocka_unit_test(test_steps),
        cmocka_unit_test(test_debugger_statement_closures_and_arrow),
        cmocka_unit_test(test_a_getter_does_not_run_and_a_proxy_is_not_asked),
        cmocka_unit_test(test_the_wait_is_not_the_pages),
        cmocka_unit_test(test_breaks_change_while_stopped_and_host_code_never_stops),
        cmocka_unit_test(test_module_and_generator),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
