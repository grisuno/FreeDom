/*
 * CSS Animations 1 / Transitions 1 as data -- spec/motion.md.
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "css_motion.h"

static void test_longhand_lists(void **state) {
    (void)state;
    cmo_css c = { 0 };
    assert_int_equal(cmo_longhand("animation-play-state"), CMO_PLAY);
    assert_int_equal(cmo_longhand("transition-timing-function"), CMO_TEASE);
    assert_int_equal(cmo_longhand("transition-name"), -1);
    assert_int_equal(cmo_longhand("color"), -1);
    assert_int_equal(cmo_set(&c, CMO_NAME, " a , \"b c\", none"), 1);
    assert_int_equal(c.n[CMO_NAME], 3);
    assert_int_equal(c.name[1], cmo_hash("b c", 3));
    assert_int_equal(c.name[2], 0);
    assert_int_equal(cmo_set(&c, CMO_DUR, "1.5s, 20ms"), 1);
    assert_int_equal(c.dur[0], 1500);
    assert_int_equal(c.dur[1], 20);
    assert_int_equal(cmo_set(&c, CMO_FILL, "both"), 1);
    assert_int_equal(cmo_set(&c, CMO_TPROP, "margin, --x, opacity"), 1);
    assert_int_equal(c.tprop[1], 0);
    assert_int_equal(c.tprop[2], CMO_G_OPACITY);
    /* the seventh and later animations are read and left out */
    assert_int_equal(cmo_set(&c, CMO_ITERS, "1,2,3,4,5,infinite"), 1);
    assert_int_equal(c.n[CMO_ITERS], CMO_ANIMS);
}

static void test_a_bad_list_writes_nothing(void **state) {
    (void)state;
    static const struct { int list; const char *val; } BAD[] = {
        { CMO_DUR, "1s, 2" }, { CMO_DUR, "-1s" }, { CMO_DUR, "" }, { CMO_DUR, "1s,,2s" }, { CMO_DUR, "0x10s" }, { CMO_DUR, "nans" },
        { CMO_DELAY, "5" }, { CMO_ITERS, "-1" }, { CMO_ITERS, "1 2" }, { CMO_DIR, "sideways" }, { CMO_NAME, "3d" }, { CMO_NAME, "a b" }, { CMO_NAME, "'3" },
        { CMO_EASE, "cubic-bezier(1,2,3)" }, { CMO_EASE, "cubic-bezier(0,0,2,0)" }, { CMO_EASE, "steps(0)" }, { CMO_EASE, "steps(1,jump-none)" },
        { CMO_EASE, "steps(1.5)" }, { CMO_TDUR, "1s,2s,3s,4s,5s,6s,7s,8s,x" }, { CMO_LISTS, "1s" }, { -1, "1s" } };
    for (size_t i = 0; i < sizeof BAD / sizeof *BAD; ++i) {
        cmo_css c, was;
        memset(&c, 0x5a, sizeof c);
        was = c;
        assert_int_equal(cmo_set(&c, BAD[i].list, BAD[i].val), 0);
        assert_memory_equal(&c, &was, sizeof c);
    }
}

static void test_shorthand(void **state) {
    (void)state;
    char o[CMO_LISTS][CMO_TEXT];
    assert_int_equal(cmo_shorthand("spin 2s ease-in 1s infinite alternate both paused, fade .5s", 0, o), 1);
    assert_string_equal(o[CMO_NAME], "spin,fade");
    assert_string_equal(o[CMO_DUR], "2s,.5s");
    assert_string_equal(o[CMO_DELAY], "1s,0s");
    assert_string_equal(o[CMO_EASE], "ease-in,ease");
    assert_string_equal(o[CMO_ITERS], "infinite,1");
    assert_string_equal(o[CMO_DIR], "alternate,normal");
    assert_string_equal(o[CMO_FILL], "both,none");
    assert_string_equal(o[CMO_PLAY], "paused,running");
    assert_int_equal(cmo_shorthand("opacity .2s cubic-bezier(.4, 0, 1, 1) 50ms, color 1s", 1, o), 1);
    assert_string_equal(o[CMO_TPROP], "opacity,color");
    assert_string_equal(o[CMO_TEASE], "cubic-bezier(.4, 0, 1, 1),ease");
    assert_string_equal(o[CMO_TDELAY], "50ms,0s");
    assert_int_equal(cmo_shorthand("a b 1s", 0, o), 0);
    assert_int_equal(cmo_shorthand("1s 2s 3s", 1, o), 0);
    assert_int_equal(cmo_shorthand("", 0, o), 0);
    assert_int_equal(cmo_shorthand("a 1s,", 0, o), 0);
}

static double at(const char *ease, double t) {
    cmo_ease e;
    assert_int_equal(cmo_parse_ease(ease, strlen(ease), &e), 1);
    return cmo_ease_at(&e, t);
}

static void test_easing_values(void **state) {
    (void)state;
    assert_float_equal(at("linear", .3), .3, 1e-9);
    assert_float_equal(at("ease", .5), .80240, 1e-4);
    assert_float_equal(at("ease-in-out", .5), .5, 1e-5);
    assert_float_equal(at("ease-in", .25), .09346, 1e-4);
    assert_true(at("cubic-bezier(.3, 1.8, .5, 1)", .5) > 1.0);       /* overshoots */
    assert_float_equal(at("steps(4)", .3), .25, 1e-9);
    assert_float_equal(at("steps(4, start)", .3), .5, 1e-9);
    assert_float_equal(at("steps(3, jump-none)", .4), .5, 1e-9);
    assert_float_equal(at("steps(3, jump-both)", .4), .5, 1e-9);
    assert_float_equal(at("step-start", 0), 1, 1e-9);
    assert_float_equal(at("step-end", .99), 0, 1e-9);
    assert_float_equal(at("ease", 7), 1, 1e-9);
    assert_float_equal(at("ease", -7), 0, 1e-9);
}

static void test_computed_text(void **state) {
    (void)state;
    cmo_css c = { 0 };
    char b[256];
    assert_int_equal(cmo_text(&c, CMO_NAME, b, sizeof b), 4);
    assert_string_equal(b, "none");
    assert_int_equal(cmo_set(&c, CMO_NAME, "a, b"), 1);
    assert_int_equal(cmo_set(&c, CMO_TDUR, "150ms, 2s"), 1);
    assert_int_equal(cmo_set(&c, CMO_EASE, "ease-in, cubic-bezier(.1,.2,.3,.4), steps(3, jump-start)"), 1);
    (void)cmo_text(&c, CMO_NAME, b, sizeof b);
    assert_string_equal(b, "a, b");
    (void)cmo_text(&c, CMO_TDUR, b, sizeof b);
    assert_string_equal(b, "0.15s, 2s");
    (void)cmo_text(&c, CMO_EASE, b, sizeof b);
    assert_string_equal(b, "ease-in, cubic-bezier(0.1, 0.2, 0.3, 0.4), steps(3, start)");
    assert_int_equal(cmo_text(&c, CMO_EASE, b, 12), 0);              /* the whole value or none */
    assert_string_equal(b, "");
}

static cmo_vals opacity(float v) {
    cmo_vals o = { .mask = CMO_G_OPACITY };
    o.v[CMO_V_OPACITY] = v;
    return o;
}

static void test_stops_are_ordered_and_merged(void **state) {
    (void)state;
    static cmo_kf k;
    memset(&k, 0, sizeof k);
    cmo_vals a = opacity(1), b = opacity(.5f), t = { .mask = CMO_G_TRANSFORM };
    cmo_kf_add(&k, 1, &a, NULL);
    cmo_kf_add(&k, 0, &b, NULL);
    cmo_kf_add(&k, 1, &t, NULL);
    cmo_kf_add(&k, 1.5, &a, NULL);
    assert_int_equal(k.n, 2);
    assert_float_equal(k.stop[0].at, 0, 0);
    assert_int_equal(k.stop[1].vals.mask, CMO_G_OPACITY | CMO_G_TRANSFORM);
    for (int i = 1; i < 100; ++i) cmo_kf_add(&k, i / 100.0, &a, NULL);
    assert_int_equal(k.n, CMO_STOPS);
}

static void test_table_shares_specs_and_checks_wire(void **state) {
    (void)state;
    cmo_table t = { 0 }, d = { 0 };
    static cmo_kf kf[2];
    memset(kf, 0, sizeof kf);
    kf[0].name = kf[1].name = cmo_hash("a", 1);
    cmo_vals v = opacity(1);
    int32_t x[CMO_NX] = { 0 };
    cmo_kf_add(&kf[1], .5, &v, NULL);                                /* the last of a name wins */
    cmo_css c = { 0 };
    assert_int_equal(cmo_set(&c, CMO_NAME, "a"), 1);
    assert_int_equal(cmo_table_add(&t, 4, &c, &v, x, kf, 2), 0);
    assert_int_equal(cmo_table_add(&t, 9, &c, &v, x, kf, 2), 0);
    assert_int_equal(t.nspec, 1);
    assert_int_equal(t.nkf, 1);
    assert_int_equal(cmo_table_kf(&t, c.name[0])->n, 1);
    assert_true(cmo_table_ok(&t));
    assert_int_equal(cmo_table_copy(&d, &t), 0);
    cmo_table_free(&t);
    assert_true(cmo_table_ok(&d));
#define BREAK(field, value) do { __typeof__(field) was = field; field = value; assert_false(cmo_table_ok(&d)); field = was; assert_true(cmo_table_ok(&d)); } while (0)
    BREAK(d.node[0].spec, 1);
    BREAK(d.node[0].spec, -1);
    BREAK(d.node[1].node, -1);
    BREAK(d.node[0].base.v[CMO_V_OPACITY], (float)(0.0 / 0.0));
    BREAK(d.node[0].base.mask, 16);
    BREAK(d.spec[0].n[CMO_NAME], CMO_ANIMS + 1);
    BREAK(d.spec[0].dir[2], 4);
    BREAK(d.spec[0].dur[0], -1);
    BREAK(d.spec[0].iters[1], (float)(1.0 / 0.0));
    BREAK(d.spec[0].ease[0].x1, 2.f);
    BREAK(d.kf[0].n, CMO_STOPS + 1);
    BREAK(d.kf[0].stop[0].at, 1.5f);
    memset(d.spec[0].name_txt[3], 'a', CMO_IDENT);                   /* a name with no end */
    assert_false(cmo_table_ok(&d));
    cmo_table_free(&d);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_longhand_lists),
        cmocka_unit_test(test_a_bad_list_writes_nothing),
        cmocka_unit_test(test_shorthand),
        cmocka_unit_test(test_easing_values),
        cmocka_unit_test(test_computed_text),
        cmocka_unit_test(test_stops_are_ordered_and_merged),
        cmocka_unit_test(test_table_shares_specs_and_checks_wire),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
