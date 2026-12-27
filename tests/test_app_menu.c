/* Suite for app_menu (spec/app_menu.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <math.h>
#include <string.h>

#include "app_menu.h"

static double cx(am_rect r) { return r.x + r.w / 2.0; }
static double cy(am_rect r) { return r.y + r.h / 2.0; }

static void test_model_is_firefox_like(void **state) {
    (void)state;
    int n = am_count();
    assert_true(n > 10 && n <= AM_MAX_ROWS);
    assert_null(am_item_at(-1));
    assert_null(am_item_at(n));
    /* Every action the spec lists is reachable, Settings and Quit at the end. */
    static const am_action need[] = { AM_NEW_TAB, AM_REOPEN_TAB, AM_OPEN_FILE, AM_BOOKMARK_PAGE, AM_BOOKMARKS,
        AM_ZOOM, AM_FIND, AM_READER, AM_SAVE_PDF, AM_SAVE_PNG, AM_SITE_INFO, AM_FREEBUG,
        AM_EXTENSIONS, AM_SETTINGS, AM_LOCK, AM_QUIT };
    for (size_t i = 0; i < sizeof need / sizeof need[0]; ++i) assert_true(am_row_of(need[i]) >= 0);
    assert_int_equal(am_item_at(n - 1)->action, AM_QUIT);
    assert_true(am_row_of(AM_SETTINGS) > am_row_of(AM_FREEBUG));
    assert_int_equal(am_row_of(AM_SEPARATOR) > 0, 1);
    assert_string_equal(am_item_at(am_row_of(AM_NEW_TAB))->shortcut, "Ctrl+T");
    assert_true(am_item_at(am_row_of(AM_READER))->checkable);
    assert_false(am_item_at(am_row_of(AM_SETTINGS))->checkable);
    /* No two separators in a row, none first or last. */
    assert_int_not_equal(am_item_at(0)->action, AM_SEPARATOR);
    for (int i = 1; i < n; ++i)
        assert_false(am_item_at(i)->action == AM_SEPARATOR && am_item_at(i - 1)->action == AM_SEPARATOR);
}

static void test_layout_right_aligned_and_stacked(void **state) {
    (void)state;
    am_layout l;
    am_compute(1000.0, 80.0, 2000.0, &l);
    assert_int_equal(l.n, am_count());
    assert_true(fabs((l.panel.x + l.panel.w) - 1000.0) < 1e-9);
    assert_true(fabs(l.panel.w - AM_PANEL_W) < 1e-9);
    assert_true(fabs(l.panel.y - (80.0 + AM_GAP_Y)) < 1e-9);
    double y = l.panel.y + AM_PAD;
    for (int i = 0; i < l.n; ++i) {
        assert_true(fabs(l.row[i].y - y) < 1e-9);
        double want = am_item_at(i)->action == AM_SEPARATOR ? AM_SEP_H
                    : am_item_at(i)->action == AM_ZOOM ? AM_ZOOM_H : AM_ROW_H;
        assert_true(fabs(l.row[i].h - want) < 1e-9);
        y += l.row[i].h;
    }
    assert_true(fabs(l.panel.y + l.panel.h - (y + AM_PAD)) < 1e-9);
    /* zoom buttons lie inside the zoom row, left to right, not overlapping. */
    am_rect z = l.row[am_row_of(AM_ZOOM)];
    assert_true(l.zoom_out.x + l.zoom_out.w <= l.zoom_reset.x);
    assert_true(l.zoom_reset.x + l.zoom_reset.w <= l.zoom_in.x);
    assert_true(l.zoom_in.x + l.zoom_in.w <= z.x + z.w + 1e-9);
    assert_true(l.zoom_out.y >= z.y && l.zoom_out.y + l.zoom_out.h <= z.y + z.h);
}

static void test_hit_matches_geometry(void **state) {
    (void)state;
    am_layout l;
    am_compute(900.0, 50.0, 2000.0, &l);
    am_part p = AM_PART_ZOOM_IN;
    for (int i = 0; i < l.n; ++i) {
        am_action a = am_item_at(i)->action;
        if (a == AM_ZOOM) continue;
        assert_int_equal(am_hit(&l, cx(l.row[i]), cy(l.row[i]), &p), i);
        assert_int_equal(p, a == AM_SEPARATOR ? AM_PART_NONE : AM_PART_ROW);
    }
    int zr = am_row_of(AM_ZOOM);
    assert_int_equal(am_hit(&l, cx(l.zoom_in), cy(l.zoom_in), &p), zr);
    assert_int_equal(p, AM_PART_ZOOM_IN);
    assert_int_equal(am_hit(&l, cx(l.zoom_out), cy(l.zoom_out), &p), zr);
    assert_int_equal(p, AM_PART_ZOOM_OUT);
    assert_int_equal(am_hit(&l, cx(l.zoom_reset), cy(l.zoom_reset), &p), zr);
    assert_int_equal(p, AM_PART_ZOOM_RESET);
    /* The zoom label's own text area (left part of the row) is not a button. */
    assert_int_equal(am_hit(&l, l.row[zr].x + 4.0, cy(l.row[zr]), &p), zr);
    assert_int_equal(p, AM_PART_NONE);
    /* outside */
    assert_int_equal(am_hit(&l, l.panel.x - 1.0, cy(l.row[0]), &p), -1);
    assert_int_equal(am_hit(&l, cx(l.panel), l.panel.y + l.panel.h + 1.0, &p), -1);
    assert_int_equal(am_hit(NULL, 0, 0, &p), -1);
    assert_int_equal(am_hit(&l, NAN, NAN, NULL), -1);
}

static void test_short_window_compresses_inside_panel(void **state) {
    (void)state;
    am_layout l;
    am_compute(500.0, 10.0, 200.0, &l);
    for (int i = 0; i < l.n; ++i) {
        assert_true(isfinite(l.row[i].y) && isfinite(l.row[i].h));
        assert_true(l.row[i].y >= l.panel.y - 1e-9);
        assert_true(l.row[i].y + l.row[i].h <= l.panel.y + l.panel.h + 1e-9);
        if (am_item_at(i)->action != AM_SEPARATOR) assert_true(l.row[i].h >= AM_ROW_MIN_H - 1e-9);
    }
    am_compute(NAN, INFINITY, -5.0, &l);
    assert_true(isfinite(l.panel.x) && isfinite(l.panel.y) && isfinite(l.panel.h));
    am_compute(0, 0, 0, NULL);   /* no-op */
}

static void test_keyboard_step_skips_separators(void **state) {
    (void)state;
    int n = am_count();
    assert_int_equal(am_step(-1, 1), 0);
    assert_int_equal(am_step(-1, -1), n - 1);
    int r = 0, seen = 0;
    for (int k = 0; k < 2 * n; ++k) {
        r = am_step(r, 1);
        assert_true(r >= 0 && r < n);
        assert_int_not_equal(am_item_at(r)->action, AM_SEPARATOR);
        if (r == 0) seen++;
    }
    assert_true(seen >= 1);
    assert_int_equal(am_step(0, -1), n - 1);
    assert_int_equal(am_step(n - 1, 1), 0);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_model_is_firefox_like),
        cmocka_unit_test(test_layout_right_aligned_and_stacked),
        cmocka_unit_test(test_hit_matches_geometry),
        cmocka_unit_test(test_short_window_compresses_inside_panel),
        cmocka_unit_test(test_keyboard_step_skips_separators),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
