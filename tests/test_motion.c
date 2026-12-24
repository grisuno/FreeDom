/*
 * What an animated or transitioning element shows at a time, and when its events fire -- spec/motion.md.
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "motion.h"

static cmo_vals opacity(double v) {
    cmo_vals o = { .mask = CMO_G_OPACITY };
    o.v[CMO_V_OPACITY] = (float)v;
    return o;
}

static cmo_css css(const char *animation, const char *transition) {
    cmo_css c = { 0 };
    char o[CMO_LISTS][CMO_TEXT];
    if (animation != NULL) {
        assert_int_equal(cmo_shorthand(animation, 0, o), 1);
        for (int l = 0; l < CMO_TPROP; ++l) assert_int_equal(cmo_set(&c, l, o[l]), 1);
    }
    if (transition != NULL) {
        assert_int_equal(cmo_shorthand(transition, 1, o), 1);
        for (int l = CMO_TPROP; l < CMO_LISTS; ++l) assert_int_equal(cmo_set(&c, l, o[l]), 1);
    }
    return c;
}

/* One element, opacity `base`; @keyframes a goes 0 -> 1. */
static void show(mo_state *s, double now, const char *animation, const char *transition, double base, int32_t width, mo_event_fn fn, void *user) {
    static cmo_kf kf;
    memset(&kf, 0, sizeof kf);
    kf.name = cmo_hash("a", 1);
    cmo_vals z = opacity(0), one = opacity(1), b = opacity(base);
    cmo_kf_add(&kf, 0, &z, NULL);
    cmo_kf_add(&kf, 1, &one, NULL);
    cmo_table t = { 0 };
    cmo_css c = css(animation, transition);
    int32_t x[CMO_NX] = { 0 };
    x[CMO_X_WIDTH] = width;
    assert_int_equal(cmo_table_add(&t, 7, &c, &b, x, &kf, 1), 0);
    assert_int_equal(mo_update(s, &t, now, fn, user), 0);
    cmo_table_free(&t);
}

static double at(mo_state *s, double now, int *moving) {
    int m = mo_frame(s, now);
    if (moving != NULL) *moving = m;
    const cmo_vals *v = mo_get(s, 7);
    return v != NULL ? v->v[CMO_V_OPACITY] : -1;
}

static void log_ev(void *user, int32_t node, int ev, int anim, uint32_t what, double after, double elapsed) {
    static const char *const N[] = { "run", "start", "end", "astart", "aiter", "aend", "cancel" };
    char *b = (char *)user;
    size_t n = strlen(b);
    (void)anim;
    assert_int_equal(node, 7);
    (void)snprintf(b + n, 512 - n, "%s%s:%x@%g/%g", n ? " " : "", N[ev], anim ? 0u : (unsigned)what, after, elapsed);
}

static void test_animation_over_time(void **state) {
    (void)state;
    mo_state *s = mo_new();
    int m;
    show(s, 1000, "a 1s linear 500ms", NULL, .7, 0, NULL, NULL);
    assert_float_equal(at(s, 1200, &m), -1, 0);                      /* waiting: its own value */
    assert_true(m);
    assert_float_equal(at(s, 1750, NULL), .25, 1e-6);
    assert_float_equal(at(s, 2500, &m), -1, 0);
    assert_false(m);
    show(s, 1000, "a 1s linear 500ms both", NULL, .7, 0, NULL, NULL); /* goes on, with the new longhands */
    assert_float_equal(at(s, 1200, NULL), 0, 0);
    assert_float_equal(at(s, 9000, &m), 1, 0);
    assert_false(m);
    mo_reset(s);
    show(s, 0, "a 1s linear 3 alternate forwards", NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 1250, NULL), .75, 1e-6);
    assert_float_equal(at(s, 2250, NULL), .25, 1e-6);
    assert_float_equal(at(s, 5000, NULL), 1, 1e-6);
    mo_reset(s);
    show(s, 0, "a 1s linear 1.25 reverse forwards", NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 5000, NULL), .75, 1e-6);
    mo_reset(s);
    show(s, 0, "a 1s linear infinite", NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 1e6 + 300, &m), .3, 1e-4);
    assert_true(m);
    mo_free(s);
}

static void test_animation_keeps_its_place(void **state) {
    (void)state;
    mo_state *s = mo_new();
    int m;
    show(s, 0, "a 1s linear", NULL, 0, 0, NULL, NULL);
    show(s, 400, "a 1s linear", NULL, 0, 0, NULL, NULL);             /* the page was derived again */
    assert_float_equal(at(s, 500, NULL), .5, 1e-6);
    show(s, 500, "a 1s linear paused", NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 9000, &m), .5, 1e-6);
    assert_false(m);
    show(s, 9000, "a 1s linear", NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 9100, NULL), .6, 1e-6);
    show(s, 9100, NULL, NULL, 0, 0, NULL, NULL);
    assert_float_equal(at(s, 9200, NULL), -1, 0);
    show(s, 9200, "a 1s linear", NULL, 0, 0, NULL, NULL);            /* named again: from the start */
    assert_float_equal(at(s, 9300, NULL), .1, 1e-6);
    mo_free(s);
}

static void test_transition_and_reversal(void **state) {
    (void)state;
    mo_state *s = mo_new();
    int m;
    show(s, 0, NULL, "opacity 1s linear", 0, 0, NULL, NULL);
    assert_float_equal(at(s, 0, &m), -1, 0);                         /* shown for the first time: nothing to come from */
    assert_false(m);
    show(s, 100, NULL, "opacity 1s linear", 1, 0, NULL, NULL);
    assert_float_equal(at(s, 350, &m), .25, 1e-6);
    assert_true(m);
    show(s, 350, NULL, "opacity 1s linear", 0, 0, NULL, NULL);       /* back: a quarter of the way, a quarter of the time */
    assert_float_equal(at(s, 350, NULL), .25, 1e-6);
    assert_float_equal(at(s, 475, NULL), .125, 1e-6);
    assert_float_equal(at(s, 600, &m), -1, 0);
    assert_false(m);
    show(s, 700, NULL, "color 1s", 1, 0, NULL, NULL);                /* opacity is not in the list */
    assert_float_equal(at(s, 710, NULL), -1, 0);
    mo_free(s);
}

static void test_events(void **state) {
    (void)state;
    mo_state *s = mo_new();
    char b[512] = "";
    show(s, 0, NULL, "all 1s linear .5s", 0, 10, log_ev, b);
    assert_string_equal(b, "");
    show(s, 0, NULL, "all 1s linear .5s", 1, 10, log_ev, b);
    assert_string_equal(b, "run:1@0/0 start:1@500/0 end:1@1500/1000");
    b[0] = '\0';
    show(s, 1000, NULL, "all 1s linear .5s", 1, 20, log_ev, b);
    assert_int_equal((unsigned)CMO_G_X << CMO_X_WIDTH, 0x20);
    assert_string_equal(b, "run:20@0/0 start:20@500/0 end:20@1500/1000");
    b[0] = '\0';
    assert_int_equal(mo_update(s, NULL, 1200, log_ev, b), 0);        /* the element went away */
    assert_string_equal(b, "cancel:1@0/0 cancel:20@0/0");
    b[0] = '\0';
    show(s, 2000, "a 1s 2", NULL, 0, 0, log_ev, b);
    assert_string_equal(b, "astart:0@0/0 aiter:0@1000/1000 aend:0@2000/2000");
    b[0] = '\0';
    show(s, 2500, "a 1s 2", NULL, 0, 0, log_ev, b);
    assert_string_equal(b, "");
    show(s, 2500, "a 1s 2 paused", NULL, 0, 0, log_ev, b);
    show(s, 5500, "a 1s 2", NULL, 0, 0, log_ev, b);
    assert_string_equal(b, "cancel:0@0/0 cancel:0@0/0 aiter:0@500/1000 aend:0@1500/2000");
    mo_free(s);
}

static void test_null_and_unknown(void **state) {
    (void)state;
    mo_free(NULL);
    assert_int_equal(mo_frame(NULL, 0), 0);
    assert_null(mo_get(NULL, 7));
    mo_state *s = mo_new();
    assert_null(mo_get(s, 7));
    show(s, 0, "missing 1s", NULL, 0, 0, NULL, NULL);                /* no such @keyframes */
    assert_int_equal(mo_frame(s, 10), 0);
    assert_null(mo_get(s, 7));
    mo_free(s);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_animation_over_time),
        cmocka_unit_test(test_animation_keeps_its_place),
        cmocka_unit_test(test_transition_and_reversal),
        cmocka_unit_test(test_events),
        cmocka_unit_test(test_null_and_unknown),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
