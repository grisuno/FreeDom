/* grid_tracks: columns sized by what they hold (spec/grid_tracks.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "css.h"
#include "grid_tracks.h"

#define NEAR(a, b) assert_float_equal((a), (b), 0.01)

static double x[8], w[8];

static void test_min_content_max_beside_fr(void **state) {
    (void)state;
    const int track[] = { CSS_TRACK_MIN_CONTENT, -100 }, minv[] = { 161, 0 };
    const gtk_item it[] = { { 0, 1, 78, 152, 0 }, { 1, 1, 0, 177, 0 } };
    NEAR(gtk_columns(GTK_FIT, 914, 2, 16, track, minv, 2, it, 2, 1, FX_JUSTIFY_NORMAL, x, w), 914);
    NEAR(w[0], 160);
    NEAR(w[1], 738);
    NEAR(x[1], 176);
    assert_int_equal(gtk_needs(GTK_FIT, track, minv, 2, 2, 0, 1), 1);
}

static void test_auto_tracks_share_what_is_left(void **state) {
    (void)state;
    const gtk_item it[] = { { 0, 1, 50, 100, 0 }, { 1, 1, 50, 200, 0 } };
    gtk_columns(GTK_FIT, 1000, 2, 0, NULL, NULL, 0, it, 2, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[0], 450);
    NEAR(w[1], 550);
    gtk_columns(GTK_FIT, 1000, 2, 0, NULL, NULL, 0, it, 2, 0, FX_JUSTIFY_CENTER, x, w);
    NEAR(w[0], 100);
    NEAR(x[0], 350);
    NEAR(gtk_columns(GTK_MIN_CONTENT, 0, 2, 10, NULL, NULL, 0, it, 2, 1, FX_JUSTIFY_NORMAL, x, w), 110);
    NEAR(gtk_columns(GTK_MAX_CONTENT, 0, 2, 10, NULL, NULL, 0, it, 2, 1, FX_JUSTIFY_NORMAL, x, w), 310);
}

static void test_calc_track(void **state) {
    (void)state;
    const int track[] = { CSS_TRACK_PCT + 1000, 300 }, minv[] = { CSS_TMIN_CALC - 316, 0 };
    gtk_columns(GTK_FIT, 1000, 2, 0, track, minv, 2, NULL, 0, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[0], 684);
    NEAR(w[1], 300);
    gtk_columns(GTK_FIT, 200, 2, 0, track, minv, 2, NULL, 0, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[0], 0);
}

static void test_fr_never_below_its_content(void **state) {
    (void)state;
    const int track[] = { -100, -100 };
    const int zero_min[] = { 1, 1 };
    const gtk_item it[] = { { 0, 1, 700, 900, 0 }, { 1, 1, 10, 20, 0 } };
    gtk_columns(GTK_FIT, 1000, 2, 0, track, NULL, 2, it, 2, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[0], 700);
    NEAR(w[1], 300);
    gtk_columns(GTK_FIT, 1000, 2, 0, track, zero_min, 2, it, 2, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[0], 500);
}

/* An item across several tracks, one of them flexible, asks nothing by default (CSS Grid 1 6.6). */
static void test_spanning_a_fr_asks_nothing(void **state) {
    (void)state;
    const int track[] = { 16, -100, 768, -100, 16 };
    const int minv[] = { 0, 0, 1, 0, 0 };
    const gtk_item it[] = { { 2, 3, 600, 900, 0 } };
    gtk_columns(GTK_FIT, 1000, 5, 0, track, minv, 5, it, 1, 1, FX_JUSTIFY_NORMAL, x, w);
    NEAR(w[1], 100);
    NEAR(w[2], 768);
    NEAR(w[3], 100);
    const int keyword[] = { 0, 0, 1, CSS_TMIN_MIN_CONTENT, 0 };
    gtk_columns(GTK_FIT, 1000, 5, 0, track, keyword, 5, it, 1, 1, FX_JUSTIFY_NORMAL, x, w);
    assert_true(w[3] > 500);
}

static void test_bad_arguments(void **state) {
    (void)state;
    assert_true(gtk_columns(GTK_FIT, 10, 0, 0, NULL, NULL, 0, NULL, 0, 1, FX_JUSTIFY_NORMAL, x, w) < 0);
    assert_true(gtk_columns(GTK_FIT, 10, 1, -1, NULL, NULL, 0, NULL, 0, 1, FX_JUSTIFY_NORMAL, x, w) < 0);
    assert_true(gtk_columns(GTK_FIT, 10, 1, 0, NULL, NULL, 0, NULL, 1, 1, FX_JUSTIFY_NORMAL, x, w) < 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_min_content_max_beside_fr),
        cmocka_unit_test(test_auto_tracks_share_what_is_left),
        cmocka_unit_test(test_calc_track),
        cmocka_unit_test(test_fr_never_below_its_content),
        cmocka_unit_test(test_spanning_a_fr_asks_nothing),
        cmocka_unit_test(test_bad_arguments),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
