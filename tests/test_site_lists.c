/* site_lists: where the user's site lists live and how they move (spec/site_lists.md). */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cmocka.h>
#include "site_lists.h"

static char g_dir[64];
static profile_ctx g_pc;

static char *at(const char *name) {
    static char p[4][256];
    static int i;
    i = (i + 1) % 4;
    snprintf(p[i], sizeof p[i], "%s/%s", g_dir, name);
    return p[i];
}

static void put(const char *name, const char *text) {
    FILE *f = fopen(at(name), "wb");
    assert_non_null(f);
    fputs(text, f);
    fclose(f);
}

static const char *get(const char *name) {
    static char b[4096];
    FILE *f = fopen(at(name), "rb");
    if (f == NULL) return NULL;
    b[fread(b, 1, sizeof b - 1, f)] = '\0';
    fclose(f);
    return b;
}

static int there(const char *name) { struct stat st; return lstat(at(name), &st) == 0; }

static int setup(void **st) {
    (void)st;
    snprintf(g_dir, sizeof g_dir, "/tmp/fslt.XXXXXX");
    assert_non_null(mkdtemp(g_dir));
    assert_int_equal(profile_open(&g_pc, g_dir), PROFILE_OK);
    return 0;
}

static int teardown(void **st) {
    (void)st;
    static const char *const N[] = { "allow.conf", "js.conf", "block.conf", "sites.bin", "profile.key", "real" };
    for (size_t i = 0; i < sizeof N / sizeof N[0]; ++i) { chmod(at(N[i]), 0600); unlink(at(N[i])); }
    profile_close(&g_pc);
    return rmdir(g_dir);
}

static int listed(const slt_store *s, slt_which l, const char *host) {
    hb_set *h = hb_new();
    slt_load(s, l, h, HB_LIST_ALLOW);
    int r = hb_lists(h, HB_LIST_ALLOW, host);
    hb_free(h);
    return r;
}

/* The bytes of the directory never spell a host. */
static int disk_says(const char *word) {
    char cmd[256];
    snprintf(cmd, sizeof cmd, "grep -rqa '%s' '%s'", word, g_dir);
    return system(cmd) == 0;
}

static void test_new_profile_is_sealed(void **st) {
    (void)st;
    slt_store s;
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_int_equal(s.home, SLT_SEALED);
    assert_false(there("sites.bin"));
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "Clinic.example", HE_EDIT_ADD), SLT_OK);
    assert_int_equal(slt_edit(&s, &g_pc, SLT_JS, "bank.example", HE_EDIT_ADD), SLT_OK);
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "not a host", HE_EDIT_ADD), SLT_ERR_HOST);
    slt_close(&s);
    assert_false(there("allow.conf"));
    assert_false(disk_says("clinic") || disk_says("bank"));
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_true(listed(&s, SLT_ALLOW, "clinic.example") && listed(&s, SLT_JS, "bank.example"));
    assert_false(listed(&s, SLT_JS, "clinic.example"));
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "clinic.example", HE_EDIT_DROP), SLT_OK);
    slt_close(&s);
    slt_close(&s);
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_false(listed(&s, SLT_ALLOW, "clinic.example"));
    assert_true(listed(&s, SLT_JS, "bank.example"));
    slt_close(&s);
}

static void test_own_files_are_respected(void **st) {
    (void)st;
    slt_store s;
    put("allow.conf", "# mine\na.example\n");
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_int_equal(s.home, SLT_FILES);
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "b.example", HE_EDIT_ADD), SLT_OK);
    assert_int_equal(slt_edit(&s, &g_pc, SLT_BLOCK, "ads.example", HE_EDIT_ADD), SLT_OK);
    assert_string_equal(get("allow.conf"), "# mine\na.example\nb.example\n");
    assert_string_equal(get("block.conf"), "ads.example\n");
    assert_false(there("sites.bin"));
    slt_close(&s);
}

static void test_seal_and_back(void **st) {
    (void)st;
    slt_store s;
    put("allow.conf", "# mine\na.example\nlast.example");
    put("js.conf", "a.example\n");
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_true(slt_has_files(&s));
    assert_int_equal(slt_seal(&s, &g_pc), SLT_OK);
    assert_int_equal(s.home, SLT_SEALED);
    assert_false(slt_has_files(&s));
    assert_false(disk_says("example"));
    assert_true(listed(&s, SLT_ALLOW, "last.example") && listed(&s, SLT_JS, "a.example"));
    /* a file written by hand later joins what is sealed */
    put("allow.conf", "late.example\n");
    assert_int_equal(slt_seal(&s, &g_pc), SLT_OK);
    slt_close(&s);
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_string_equal(s.text[SLT_ALLOW], "# mine\na.example\nlast.example\nlate.example\n");
    assert_int_equal(slt_unseal(&s, &g_pc), SLT_OK);
    assert_int_equal(s.home, SLT_FILES);
    assert_string_equal(get("allow.conf"), "# mine\na.example\nlast.example\nlate.example\n");
    assert_string_equal(get("js.conf"), "a.example\n");
    assert_false(there("sites.bin"));
    assert_false(listed(&s, SLT_ALLOW, "a.example"));      /* host_conf reads it now, not twice */
    slt_close(&s);
}

static void test_a_link_is_not_deleted(void **st) {
    (void)st;
    slt_store s;
    put("real", "a.example\n");
    put("js.conf", "j.example\n");
    assert_int_equal(symlink(at("real"), at("allow.conf")), 0);
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_int_equal(s.home, SLT_FILES);
    assert_int_equal(slt_seal(&s, &g_pc), SLT_ERR_LINK);
    assert_int_equal(s.home, SLT_FILES);
    assert_false(there("sites.bin"));
    assert_string_equal(get("js.conf"), "j.example\n");
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "b.example", HE_EDIT_ADD), SLT_OK);
    assert_string_equal(get("real"), "a.example\nb.example\n");
    slt_close(&s);
}

static void test_nothing_to_save_with(void **st) {
    (void)st;
    slt_store s;
    assert_int_equal(slt_open(&s, g_dir, NULL), 0);
    assert_int_equal(s.home, SLT_SESSION);
    assert_int_equal(slt_edit(&s, NULL, SLT_ALLOW, "a.example", HE_EDIT_ADD), SLT_OK);
    assert_true(listed(&s, SLT_ALLOW, "a.example"));
    assert_int_equal(slt_seal(&s, &g_pc), SLT_ERR_ARG);
    slt_close(&s);
    assert_false(there("sites.bin") || there("allow.conf"));
    /* the user's files stay in use without a profile */
    put("js.conf", "j.example\n");
    assert_int_equal(slt_open(&s, g_dir, NULL), 0);
    assert_int_equal(s.home, SLT_FILES);
    slt_close(&s);
    assert_int_equal(slt_open(&s, "", NULL), 0);
    assert_int_equal(s.home, SLT_SESSION);
    slt_close(&s);
}

static void test_foreign_lists_are_never_overwritten(void **st) {
    (void)st;
    slt_store s;
    put("sites.bin", "someone else's bytes, long enough to look like a sealed container of the profile");
    put("js.conf", "j.example\n");
    char before[4096];
    snprintf(before, sizeof before, "%s", get("sites.bin"));
    const profile_ctx *pcs[] = { &g_pc, NULL };
    for (int i = 0; i < 2; ++i) {
        assert_int_equal(slt_open(&s, g_dir, pcs[i]), 0);
        assert_int_equal(s.home, SLT_SESSION);
        assert_int_equal(slt_edit(&s, pcs[i], SLT_ALLOW, "a.example", HE_EDIT_ADD), SLT_OK);
        assert_int_not_equal(slt_seal(&s, &g_pc), SLT_OK);
        assert_int_not_equal(slt_unseal(&s, &g_pc), SLT_OK);
        slt_close(&s);
    }
    assert_string_equal(get("sites.bin"), before);
    assert_string_equal(get("js.conf"), "j.example\n");
}

static void test_failed_write_changes_nothing(void **st) {
    (void)st;
    if (geteuid() == 0) skip();
    slt_store s;
    assert_int_equal(slt_open(&s, g_dir, &g_pc), 0);
    assert_int_equal(slt_edit(&s, &g_pc, SLT_ALLOW, "a.example", HE_EDIT_ADD), SLT_OK);
    chmod(g_dir, 0500);
    slt_status r = slt_edit(&s, &g_pc, SLT_ALLOW, "b.example", HE_EDIT_ADD), u = slt_unseal(&s, &g_pc);
    chmod(g_dir, 0700);
    assert_int_equal(r, SLT_ERR_IO);
    assert_int_equal(u, SLT_ERR_IO);
    assert_int_equal(s.home, SLT_SEALED);
    assert_true(listed(&s, SLT_ALLOW, "a.example"));
    assert_false(listed(&s, SLT_ALLOW, "b.example"));
    slt_close(&s);
}

static void test_format(void **st) {
    (void)st;
    char *t[SLT_COUNT] = { (char *)"b\n", (char *)"", (char *)"j # x" }, *o[SLT_COUNT] = { NULL, NULL, NULL };
    uint8_t *b = NULL;
    size_t n = 0;
    assert_int_equal(slt_format(t, &b, &n), 0);
    assert_int_equal(slt_parse(b, n, o), 0);
    for (int l = 0; l < SLT_COUNT; ++l) { assert_string_equal(o[l], t[l]); free(o[l]); o[l] = NULL; }
    for (size_t cut = 0; cut < n; ++cut) assert_int_equal(slt_parse(b, cut, o), -1);
    uint8_t *more = (uint8_t *)calloc(1, n + 1);
    memcpy(more, b, n);
    assert_int_equal(slt_parse(more, n + 1, o), -1);
    more[n - 1] = 0;
    assert_int_equal(slt_parse(more, n, o), -1);           /* a NUL would hide what follows */
    more[7] = 0xff;
    assert_int_equal(slt_parse(more, n, o), -1);
    assert_int_equal(slt_parse(NULL, 0, o), -1);
    assert_null(o[0]);
    free(more);
    free(b);
    assert_null(slt_file_name(SLT_COUNT));
}

int main(void) {
#define T(f) cmocka_unit_test_setup_teardown(f, setup, teardown)
    const struct CMUnitTest t[] = {
        T(test_new_profile_is_sealed), T(test_own_files_are_respected), T(test_seal_and_back),
        T(test_a_link_is_not_deleted), T(test_nothing_to_save_with), T(test_foreign_lists_are_never_overwritten),
        T(test_failed_write_changes_nothing), cmocka_unit_test(test_format),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
