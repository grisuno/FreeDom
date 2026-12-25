/* Suite for page_menu (spec/page_menu.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <cmocka.h>
#include <string.h>

#include "page_menu.h"

static pm_row R[PM_MAX_ROWS];
static size_t N;

static const char *show(const pm_ctx *c, const pm_ext *x, size_t nx, double h) {
    static char out[4096];
    N = pm_build(c, x, nx, h, R, PM_MAX_ROWS);
    out[0] = '\0';
    for (size_t i = 0; i < N; ++i) {
        if (i) strcat(out, "|");
        for (int d = 0; d < R[i].depth; ++d) strcat(out, ">");
        strcat(out, R[i].action == PM_SEPARATOR ? "-" : R[i].label);
    }
    return out;
}

static void test_groups(void **state) {
    (void)state;
    pm_ctx c = { .bookmarkable = 1 };
    assert_string_equal(show(&c, NULL, 0, 800),
        "Back|Forward|Reload|Bookmark Page|-|Save Page As\xE2\x80\xA6|Save Page as PDF|Select All|-|Developer Console");
    assert_int_equal(pm_step(R, N, -1, 1), 2);          /* nothing to go back to: Reload */
    assert_int_equal(pm_step(R, N, 2, -1), (int)N - 1); /* wraps */
    assert_int_equal(pm_step(R, N, 3, 1), 5);           /* over the line */
    c = (pm_ctx){ .link = 1, .link_fetchable = 1, .image = 1, .image_fetchable = 1 };
    assert_string_equal(show(&c, NULL, 0, 800),
        "Open Link in New Tab|Save Link As\xE2\x80\xA6|Copy Link|-|Open Image in New Tab|Save Image As\xE2\x80\xA6|Copy Image Link|-|Developer Console");
    c = (pm_ctx){ .link = 1 };                           /* mailto: and the like */
    assert_string_equal(show(&c, NULL, 0, 800), "Open Link in New Tab|Copy Link|-|Developer Console");
    c = (pm_ctx){ .image = 1 };
    assert_string_equal(show(&c, NULL, 0, 800), "Copy Image Link|-|Developer Console");
    c.image_pixels = 1;                                  /* decoded: a data: or local picture */
    assert_string_equal(show(&c, NULL, 0, 800), "Save Image As\xE2\x80\xA6|Copy Image|Copy Image Link|-|Developer Console");
    c = (pm_ctx){ .link = 1, .element = 1 };             /* something to look at: the tools open on it */
    assert_string_equal(show(&c, NULL, 0, 800), "Open Link in New Tab|Copy Link|-|Inspect Element");
    c = (pm_ctx){ .image_pixels = 1 };                   /* a canvas has no address */
    assert_string_equal(show(&c, NULL, 0, 800), "Save Image As\xE2\x80\xA6|Copy Image|-|Developer Console");
    c = (pm_ctx){ .image = 1, .image_fetchable = 1, .image_pixels = 1 };
    assert_string_equal(show(&c, NULL, 0, 800),
        "Open Image in New Tab|Save Image As\xE2\x80\xA6|Copy Image|Copy Image Link|-|Developer Console");
    c = (pm_ctx){ .editable = 1, .selection = "x" };
    assert_string_equal(show(&c, NULL, 0, 800), "Copy|Paste");
    assert_int_equal(R[0].enabled, 0);
    c = (pm_ctx){ .selection = " two\nwords and a very long tail \xC3\xB1\xC3\xB1 more", .engine = "Brave" };
    assert_string_equal(show(&c, NULL, 0, 800),
        "Copy|Search Brave for \xE2\x80\x9Ctwo words and a very long tail \xE2\x80\xA6\xE2\x80\x9D|-|Developer Console");
}

static void test_extensions(void **state) {
    (void)state;
    xu_row one[1] = { { .label = "Only", .id = "\"o\"", .enabled = 1 } };
    xu_row two[4] = { { .label = "A", .id = "1", .enabled = 1, .group = 1 }, { .label = "A1", .id = "2", .enabled = 1, .depth = 1 },
                      { .type = XU_SEPARATOR }, { .label = "B", .id = "3", .enabled = 1 } };
    pm_ext x[2] = { { 4, "First", one, 1 }, { 5, "Second", two, 4 } };
    pm_ctx c = { .link = 1, .link_fetchable = 1 };
    assert_string_equal(show(&c, x, 2, 800),
        "Open Link in New Tab|Save Link As\xE2\x80\xA6|Copy Link|-|Only|-|Second|>A|>>A1|-|>B|-|Developer Console");
    assert_int_equal(R[4].ext, 4);
    assert_string_equal(R[8].id, "2");
    assert_false(pm_takes(&R[7]));                       /* a parent is only a title */
    c = (pm_ctx){ .action = 1 };
    assert_string_equal(show(&c, x, 1, 800), "Only|-|Manage Extensions");
    c = (pm_ctx){ .link = 1, .link_fetchable = 1 };                           /* little room: extensions give way */
    assert_string_equal(show(&c, x, 2, 125), "Open Link in New Tab|Save Link As\xE2\x80\xA6|Copy Link|-|Only|-|Developer Console");
}

static void test_geometry(void **state) {
    (void)state;
    pm_ctx c = { .bookmarkable = 1 };
    pm_box b;
    (void)show(&c, NULL, 0, 700);
    pm_place(100, 100, 260, R, N, 0, 80, 1000, 700, &b);
    assert_true(b.x == 100 && b.y == 100 && b.h == 8 * PM_ROW_H + 2 * PM_SEP_H + 2 * PM_PAD);
    for (size_t i = 0; i < N; ++i)
        assert_int_equal(pm_row_at(&b, R, N, 150, pm_row_y(&b, R, N, i) + 1), pm_takes(&R[i]) ? (int)i : -1);
    assert_int_equal(pm_row_at(&b, R, N, 99, 160), -1);
    assert_int_equal(pm_row_at(&b, R, N, 150, 101), -1);
    pm_place(990, 770, 260, R, N, 0, 80, 1000, 700, &b);
    assert_true(b.x == 730 && b.y + b.h == 770);
    pm_place(10, 200, 260, R, N, 0, 80, 200, 190, &b);   /* tight: rows shrink, still inside */
    assert_true(b.w == 200 && b.y >= 80 && b.y + b.h <= 270);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_groups), cmocka_unit_test(test_extensions), cmocka_unit_test(test_geometry),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
