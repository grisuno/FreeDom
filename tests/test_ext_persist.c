/*
 * test_ext_persist -- sealed per-extension storage files (spec/ext_background.md 4b, tanda 134).
 */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#include <cmocka.h>

#include "ext_persist.h"

static char g_dir[64];

static int setup(void **state) {
    (void)state;
    strcpy(g_dir, "/tmp/freedom-xp-XXXXXX");
    return mkdtemp(g_dir) ? 0 : -1;
}

static int teardown(void **state) {
    (void)state;
    char cmd[128];
    snprintf(cmd, sizeof cmd, "rm -rf '%s'", g_dir);
    return system(cmd) == 0 ? 0 : -1;
}

/* The one file in <dir>/extdata, or "" */
static void only_file(char *out, size_t cap) {
    char p[128];
    snprintf(p, sizeof p, "%s/" XP_DIR, g_dir);
    out[0] = '\0';
    DIR *d = opendir(p);
    if (d == NULL) return;
    struct dirent *e;
    while ((e = readdir(d)) != NULL)
        if (e->d_name[0] != '.' && strlen(p) + strlen(e->d_name) + 2 <= cap) {
            strcpy(out, p);
            strcat(out, "/");
            strcat(out, e->d_name);
        }
    closedir(d);
}

static void test_round_trip_and_names(void **state) {
    (void)state;
    uint8_t key[LS_KEY_LEN], other[LS_KEY_LEN];
    memset(key, 7, sizeof key);
    memset(other, 8, sizeof other);
    uint8_t *got = NULL;
    size_t n = 0;
    assert_int_equal(xp_load(g_dir, key, "uBOLite@raymondhill.net", &got, &n), XP_ABSENT);
    static const uint8_t data[] = "FXS1\0\0\0\0\0\0\0\0secret-value";
    assert_int_equal(xp_save(g_dir, key, "uBOLite@raymondhill.net", data, sizeof data), XP_OK);
    char path[512];
    only_file(path, sizeof path);
    assert_true(path[0] != '\0');
    assert_null(strstr(path, "uBOLite"));               /* the name does not say which extension */
    assert_int_equal(strlen(strrchr(path, '/') + 1), 64 + 4);
    struct stat st;
    assert_int_equal(stat(path, &st), 0);
    assert_int_equal(st.st_mode & 0777, 0600);
    FILE *f = fopen(path, "rb");                        /* nothing readable on disk */
    assert_non_null(f);
    char raw[512];
    size_t rn = fread(raw, 1, sizeof raw, f);
    fclose(f);
    for (size_t i = 0; i + 12 <= rn; ++i) assert_false(memcmp(raw + i, "secret-value", 12) == 0);
    assert_int_equal(xp_load(g_dir, key, "uBOLite@raymondhill.net", &got, &n), XP_OK);
    assert_int_equal(n, sizeof data);
    assert_memory_equal(got, data, sizeof data);
    xp_free(got, n);
    /* another key names another file: nothing of the first one is found, and it stays */
    assert_int_equal(xp_load(g_dir, other, "uBOLite@raymondhill.net", &got, &n), XP_ABSENT);
    assert_null(got);
    assert_int_equal(stat(path, &st), 0);
    /* another key also names another file */
    char a[XP_NAME_LEN + 1], b[XP_NAME_LEN + 1];
    assert_int_equal(xp_file_name(key, "x@y", a), 0);
    assert_int_equal(xp_file_name(other, "x@y", b), 0);
    assert_string_not_equal(a, b);
    assert_int_equal(xp_file_name(key, "x@z", b), 0);
    assert_string_not_equal(a, b);
    assert_int_equal(xp_save(g_dir, key, NULL, data, sizeof data), XP_ERR_ARG);
    assert_int_equal(xp_save(NULL, key, "x", data, sizeof data), XP_ERR_ARG);
}

static void test_tampered(void **state) {
    (void)state;
    uint8_t key[LS_KEY_LEN];
    memset(key, 3, sizeof key);
    static const uint8_t data[] = "FXS1";
    assert_int_equal(xp_save(g_dir, key, "t@t", data, 4), XP_OK);
    char name[XP_NAME_LEN + 1], path[256];
    assert_int_equal(xp_file_name(key, "t@t", name), 0);
    snprintf(path, sizeof path, "%s/" XP_DIR "/%s.bin", g_dir, name);
    FILE *f = fopen(path, "r+b");
    assert_non_null(f);
    fseek(f, -1, SEEK_END);
    int c = fgetc(f);
    fseek(f, -1, SEEK_END);
    fputc(c ^ 1, f);
    fclose(f);
    uint8_t *got = NULL;
    size_t n = 0;
    assert_int_equal(xp_load(g_dir, key, "t@t", &got, &n), XP_ERR_AUTH);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_round_trip_and_names),
        cmocka_unit_test(test_tampered),
    };
    return cmocka_run_group_tests_name("ext_persist", tests, setup, teardown);
}
