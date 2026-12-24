/* Acceptance tests of file_picker (spec/file_picker.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "file_picker.h"

static void test_accept(void **s) {
    (void)s;
    assert_true(fpk_accepts(NULL, "a.txt"));
    assert_true(fpk_accepts("  ", "a"));
    assert_true(fpk_accepts(".xpi, .CRX", "Demo.crx"));
    assert_false(fpk_accepts(".xpi, .CRX", "a.txt"));
    assert_false(fpk_accepts(".xpi", ".xpi.bak"));
    assert_true(fpk_accepts("image/*", "a.PNG"));
    assert_true(fpk_accepts("image/*", "a.svg"));
    assert_false(fpk_accepts("image/*", "a.pdf"));
    assert_false(fpk_accepts("image/*", "noext"));
    assert_true(fpk_accepts("audio/*,.pdf", "a.pdf"));
    assert_true(fpk_accepts("IMAGE/JPEG", "a.jpg"));
    assert_true(fpk_accepts("*/*", "noext"));
    assert_false(fpk_accepts("garbage", "garbage"));
}

static void test_mime(void **s) {
    (void)s;
    assert_string_equal(fpk_mime("x.JPeG"), "image/jpeg");
    assert_string_equal(fpk_mime("x.tar.gz"), "application/gzip");
    assert_string_equal(fpk_mime("x"), "");
    assert_string_equal(fpk_mime(".png"), "");
    assert_string_equal(fpk_mime(NULL), "");
}

static int cmpv(const void *a, const void *b) { return fpk_cmp((const fpk_entry *)a, (const fpk_entry *)b); }

static void test_order(void **s) {
    (void)s;
    fpk_entry e[] = { { "b.txt", 0, 0, 0 }, { "a10", 0, 0, 0 }, { "a2", 0, 0, 0 }, { "z", 1, 0, 0 }, { "A2", 0, 0, 0 }, { "a02", 0, 0, 0 } };
    qsort(e, 6, sizeof e[0], cmpv);
    assert_string_equal(e[0].name, "z");
    assert_string_equal(e[4].name, "a10");
    assert_string_equal(e[5].name, "b.txt");
    for (int i = 0; i < 6; ++i) for (int j = 0; j < 6; ++j) assert_int_equal(fpk_cmp(&e[i], &e[j]) < 0, i < j);
}

static void test_paths(void **s) {
    (void)s;
    char p[16];
    assert_int_equal(fpk_join("/a", "b", p, sizeof p), 0);
    assert_string_equal(p, "/a/b");
    assert_int_equal(fpk_join("/", "b", p, sizeof p), 0);
    assert_string_equal(p, "/b");
    assert_int_equal(fpk_join("/a", "../x", p, sizeof p), -1);
    assert_string_equal(p, "");
    assert_int_equal(fpk_join("/a", "..", p, sizeof p), -1);
    assert_int_equal(fpk_join("/a", "", p, sizeof p), -1);
    assert_int_equal(fpk_join("/abcdefgh", "abcdefgh", p, sizeof p), -1);
    assert_int_equal(fpk_parent("/a/b", p, sizeof p), 0);
    assert_string_equal(p, "/a");
    assert_int_equal(fpk_parent("/a/b/", p, sizeof p), 0);
    assert_string_equal(p, "/a");
    assert_int_equal(fpk_parent("/a", p, sizeof p), 0);
    assert_string_equal(p, "/");
    assert_int_equal(fpk_parent("/", p, sizeof p), 0);
    assert_string_equal(p, "/");
    assert_int_equal(fpk_parent("a/b", p, sizeof p), -1);
}

static void test_label(void **s) {
    (void)s;
    char o[FPK_LABEL_MAX];
    fpk_label("a\nb\x7f", o, sizeof o);
    assert_null(strpbrk(o, "\n\x7f"));
    fpk_label("x\xE2\x80\xAEgpj.exe", o, sizeof o);
    assert_null(strstr(o, "\xE2\x80\xAE"));
    fpk_label("\xff\xfe" "ok \xc3\xb1", o, sizeof o);
    assert_null(strchr(o, '\xff'));
    assert_non_null(strstr(o, "ok \xc3\xb1"));
    char t[4];
    assert_int_equal(fpk_label("a\xc3\xb1\xc3\xb1", t, sizeof t), 3);     /* never half a character */
}

static void test_size(void **s) {
    (void)s;
    char o[32];
    fpk_size_text(812, o, sizeof o); assert_string_equal(o, "812 bytes");
    fpk_size_text(1, o, sizeof o);   assert_string_equal(o, "1 byte");
    fpk_size_text(4404019, o, sizeof o); assert_string_equal(o, "4.2 MB");
    fpk_size_text(UINT64_MAX, o, sizeof o); assert_non_null(strstr(o, "TB"));
}

static int inside(chl_rect in, chl_rect out) {
    return in.x >= out.x && in.y >= out.y && in.x + in.w <= out.x + out.w && in.y + in.h <= out.y + out.h;
}

static void test_layout(void **s) {
    (void)s;
    fpk_layout l;
    assert_int_equal(fpk_build(1280, 800, 80, 6, 100, &l), 0);
    assert_true(l.panel.y >= 80 && l.panel.y + l.panel.h <= 800);
    assert_true(inside(l.list, l.panel) && inside(l.open, l.panel) && inside(l.cancel, l.panel) && inside(l.path, l.panel));
    assert_true(inside(l.places, l.panel) && l.places.x + l.places.w <= l.list.x);
    assert_true(l.list.y + l.list.h <= l.open.y && l.path.y + l.path.h <= l.list.y);
    size_t i = 99;
    assert_int_equal(fpk_hit(&l, 7, l.list.x + 5, l.list.y + 2.5 * FPK_ROW_H, &i), FPK_ROW);
    assert_int_equal(i, 9);
    assert_int_equal(fpk_hit(&l, 0, l.places.x + 5, l.places.y + 1.5 * FPK_ROW_H, &i), FPK_PLACE);
    assert_int_equal(i, 1);
    assert_int_equal(fpk_hit(&l, 0, l.open.x + 1, l.open.y + 1, &i), FPK_OPEN);
    assert_int_equal(fpk_hit(&l, 0, 1, 1, &i), FPK_OUTSIDE);
    assert_int_equal(fpk_scroll(&l, 0, 50), 50 - l.rows + 1);
    assert_int_equal(fpk_scroll(&l, 60, 50), 50);
    assert_int_equal(fpk_scroll(&l, 1000, -1), 100 - l.rows);
    assert_int_equal(fpk_build(1280, 800, 80, 6, 1, &l), 0);     /* the space under the last row is no row */
    assert_int_equal(fpk_hit(&l, 0, l.list.x + 5, l.list.y + 2.5 * FPK_ROW_H, &i), FPK_PANEL);
    assert_int_equal(fpk_build(1280, 200, 80, 6, 1, &l), -1);
    assert_int_equal(fpk_build(100, 800, 80, 6, 1, &l), -1);
}

static void test_type(void **s) {
    (void)s;
    fpk_entry e[] = { { "Docs", 1, 0, 0 }, { "Down", 1, 0, 0 }, { "x", 0, 0, 0 } };
    assert_int_equal(fpk_type(e, 3, 0, "do", 2), 0);
    assert_int_equal(fpk_type(e, 3, 1, "do", 2), 1);
    assert_int_equal(fpk_type(e, 3, 2, "do", 2), 0);
    assert_int_equal(fpk_type(e, 3, 0, "q", 1), -1);
    assert_int_equal(fpk_type(NULL, 0, 0, "q", 1), -1);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_accept), cmocka_unit_test(test_mime), cmocka_unit_test(test_order),
        cmocka_unit_test(test_paths), cmocka_unit_test(test_label), cmocka_unit_test(test_size),
        cmocka_unit_test(test_layout), cmocka_unit_test(test_type),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
