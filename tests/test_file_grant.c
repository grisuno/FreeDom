/* test_file_grant -- the files a page may read are the ones the user picked, as they were. */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cmocka.h>

#include "file_grant.h"

static char dir[64], path[128];

static void put(const char *p, const char *s) {
    FILE *f = fopen(p, "w");
    assert_non_null(f);
    fputs(s, f);
    fclose(f);
}

static int setup(void **state) {
    (void)state;
    snprintf(dir, sizeof dir, "/tmp/fg_XXXXXX");
    if (mkdtemp(dir) == NULL) return -1;
    snprintf(path, sizeof path, "%s/photo one.PNG", dir);
    put(path, "0123456789");
    return 0;
}

static int teardown(void **state) {
    (void)state;
    unlink(path);
    rmdir(dir);
    return 0;
}

static int rd(fg_set *s, const char *tok, const char *range, char **b, size_t *n) {
    char u[128];
    snprintf(u, sizeof u, FG_SCHEME "%.32s%s", tok, range);
    return fg_read(s, u, b, n);
}

static void test_line_has_no_path(void **state) {
    (void)state;
    char l[256], *b;
    size_t n;
    fg_set *s = fg_new();
    assert_true(fg_add(s, path, l, sizeof l) > 0);
    assert_null(strstr(l, "/tmp"));
    assert_null(strstr(l, dir + 5));
    assert_non_null(strstr(l, "\t10\t"));
    assert_non_null(strstr(l, "\timage/png\tphoto one.PNG\n"));
    assert_int_equal(rd(s, l, "/0/10", &b, &n), 0);
    assert_int_equal(n, 10);
    assert_string_equal(b, "0123456789");
    free(b);
    assert_int_equal(rd(s, l, "/3/4", &b, &n), 0);
    assert_string_equal(b, "3456");
    free(b);
    assert_int_equal(rd(s, l, "/10/0", &b, &n), 0);
    assert_int_equal(n, 0);
    free(b);
    fg_free(s);
}

static void test_refusals(void **state) {
    (void)state;
    static const char *const bad[] = { "", "/", "/0", "/0/", "/0/11", "/11/0", "/-1/2", "/1/99999999999999999999",
                                       "/18446744073709551615/2", "/0/2x", "/0/2/3", "/ 0/2" };
    char l[256], *b, u[512];
    size_t n;
    fg_set *s = fg_new(), *other = fg_new();
    assert_true(fg_add(s, path, l, sizeof l) > 0);
    for (size_t i = 0; i < sizeof bad / sizeof *bad; ++i) assert_int_equal(rd(s, l, bad[i], &b, &n), -1);
    assert_int_equal(rd(other, l, "/0/2", &b, &n), -1);                  /* another page's token */
    snprintf(u, sizeof u, FG_SCHEME "%s/0/2", path);
    assert_int_equal(fg_read(s, u, &b, &n), -1);                          /* a path is not a token */
    assert_int_equal(fg_read(s, "https://example.com/", &b, &n), -1);
    l[0] = l[0] == 'a' ? 'b' : 'a';
    assert_int_equal(rd(s, l, "/0/2", &b, &n), -1);
    assert_int_equal(fg_add(s, dir, l, sizeof l), 0);                     /* a directory */
    assert_int_equal(fg_add(s, "/nonexistent/x", l, sizeof l), 0);
    assert_int_equal(fg_add(s, path, l, 40), 0);                          /* its line does not fit: not granted */
    fg_free(s);
    fg_free(other);
}

static void test_changed_or_cleared(void **state) {
    (void)state;
    char l[256], *b, moved[160];
    size_t n;
    fg_set *s = fg_new();
    assert_true(fg_add(s, path, l, sizeof l) > 0);
    put(path, "another content");
    assert_int_equal(rd(s, l, "/0/2", &b, &n), -1);
    assert_true(fg_add(s, path, l, sizeof l) > 0);
    snprintf(moved, sizeof moved, "%s/was", dir);
    assert_int_equal(rename(path, moved), 0);
    assert_int_equal(symlink("/etc/passwd", path), 0);                    /* swapped for another file */
    assert_int_equal(rd(s, l, "/0/2", &b, &n), -1);
    unlink(path);
    assert_int_equal(rename(moved, path), 0);
    assert_int_equal(rd(s, l, "/0/2", &b, &n), 0);
    free(b);
    fg_clear(s);
    assert_int_equal(rd(s, l, "/0/2", &b, &n), -1);
    fg_free(s);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test_setup_teardown(test_line_has_no_path, setup, teardown),
        cmocka_unit_test_setup_teardown(test_refusals, setup, teardown),
        cmocka_unit_test_setup_teardown(test_changed_or_cleared, setup, teardown),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
