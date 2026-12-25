/* clip_shape (spec/clip_shape.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "clip_shape.h"

static int in(const char *t, double w, double h, double x, double y) { return csh_text_holds(t, w, h, x, y); }
static int parses(const char *t) { csh_shape s; return csh_parse(t, &s); }

static void test_polygon(void **st) {
    (void)st;
    const char *tri = "polygon(50% 0, 0 100%, 100% 100%)";
    assert_true(in(tri, 100, 100, 50, 50));
    assert_false(in(tri, 100, 100, 5, 5));
    assert_false(in(tri, 100, 100, 95, 5));
    assert_true(in("polygon(calc(100% - 10px) 0, 100% 0, 100% 100%, calc(100% - 10px) 100%)", 100, 50, 95, 25));
    assert_false(in("polygon(calc(100% - 10px) 0, 100% 0, 100% 100%, calc(100% - 10px) 100%)", 100, 50, 80, 25));
}

static void test_fill_rule(void **st) {
    (void)st;
    /* two turns of the same square: solid by winding, empty by parity */
    const char *sq = "0 0, 10px 0, 10px 10px, 0 10px, 0 0, 10px 0, 10px 10px, 0 10px";
    char t[256] = "polygon(";
    assert_true(in(strcat(strcat(t, sq), ")"), 10, 10, 5, 5));
    char u[256] = "polygon(evenodd, ";
    assert_false(in(strcat(strcat(u, sq), ")"), 10, 10, 5, 5));
}

static void test_circle_and_ellipse(void **st) {
    (void)st;
    assert_true(in("circle()", 200, 100, 100, 50));
    assert_true(in("circle()", 200, 100, 149, 50));
    assert_false(in("circle()", 200, 100, 151, 50));
    assert_true(in("circle(farthest-side)", 200, 100, 199, 50));
    assert_false(in("circle(0)", 100, 100, 50, 50));
    assert_true(in("circle(20px at 0 0)", 100, 100, 10, 10));
    assert_true(in("circle(20px at top right)", 100, 100, 95, 5));
    assert_true(in("circle(5px at right 10px bottom 20px)", 100, 100, 90, 80));
    assert_true(in("circle(50%)", 100, 100, 99, 50));
    assert_true(in("ellipse(50% 25%)", 100, 100, 95, 50));
    assert_false(in("ellipse(50% 25%)", 100, 100, 50, 80));
}

static void test_inset(void **st) {
    (void)st;
    assert_true(in("inset(10px 20px)", 100, 100, 21, 11));
    assert_false(in("inset(10px 20px)", 100, 100, 19, 50));
    assert_false(in("inset(10px 20px)", 100, 100, 50, 91));
    assert_true(in("inset(-5px)", 100, 100, -4, 104));
    assert_false(in("inset(0 50% 0 0)", 100, 100, 51, 50));
    assert_false(in("inset(0 round 20px)", 100, 100, 2, 2));
    assert_true(in("inset(0 round 20px)", 100, 100, 20, 1));
    assert_true(in("inset(64px 8px 0 round 12px 12px 0 0)", 100, 200, 9, 199));
    assert_false(in("inset(64px 8px 0 round 12px 12px 0 0)", 100, 200, 9, 65));
    assert_false(in("inset(0 round 50px/10px)", 100, 100, 5, 1));
    assert_true(in("inset(0 round 50px / 10px)", 100, 100, 5, 9));
    assert_true(in("inset(0 round 900px)", 100, 100, 50, 1));      /* radii shrink together until they fit */
    assert_false(in("inset(60%)", 100, 100, 50, 50));              /* crossed edges hold nothing */
    assert_true(in("rect(10px 90px 90px 10px)", 100, 100, 11, 11));
    assert_false(in("rect(10px 90px 90px 10px)", 100, 100, 95, 50));
    assert_true(in("rect(auto auto auto 50%)", 100, 100, 99, 99));
    assert_true(in("xywh(10px 20px 30px 40px round 2px)", 100, 100, 39, 50));
    assert_false(in("xywh(10px 20px 30px 40px)", 100, 100, 41, 50));
}

static void test_rejects(void **st) {
    (void)st;
    static const char *const BAD[] = {
        "", "none", "polygon()", "polygon(0 0, 1px)", "polygon(0 0", "polygon(0 0,)", "ellipse(10px)",
        "circle(-1px)", "circle(1px 2px)", "circle(5px at left right)", "circle(5px at 1px 2px 3px)",
        "url(#a)", "path('M0 0')", "polygon(evenodd 0 0)", "circle(5px foo)", "xcircle(5px)", "inset()", "inset(auto)",
        "inset(1px 2px 3px 4px 5px)", "inset(1px round)", "inset(1px round -2px)", "inset(1px, 2px)", "rect(1px 2px)",
        "xywh(0 0 -1px 5px)", "inset(1px round 1px / )",
    };
    for (size_t i = 0; i < sizeof BAD / sizeof *BAD; ++i) assert_false(parses(BAD[i]));
    assert_false(csh_text_holds("polygon(0 0,0 0)", 10, 10, 5, 5));
    assert_true(csh_text_holds("url(#a)", 10, 10, 5, 5));   /* not modelled: cuts nothing */
}

static void test_bounds(void **st) {
    (void)st;
    char big[CSH_TEXT_MAX + 64] = "polygon(";
    for (int i = 0; i < CSH_MAX_PTS; ++i) strcat(big, i > 0 ? ",0 0" : "0 0");
    /* 128 vertices need more text than is kept, so the text bound answers first */
    assert_false(parses(strcat(big, ")")));
    assert_true(parses("polygon(1e30px 0, 0 1e30px, 0 0)"));
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_polygon), cmocka_unit_test(test_fill_rule),
        cmocka_unit_test(test_circle_and_ellipse), cmocka_unit_test(test_inset), cmocka_unit_test(test_rejects), cmocka_unit_test(test_bounds),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
