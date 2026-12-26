/* Subresource Integrity (spec/sri.md). Digests from openssl dgst. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "sri.h"

#define H256 "sha256-bhHHL3z2vDgxUt0W3dWQOrprscmda2Y5pLsLg4GF+pI="
#define H384 "sha384-HT2E9NfWiuQ/w1PRai+hTyqW16NIoCGA/m8VQDUopfAtcz6YQjtsMmQd5uRbVDpW"
#define H512 "sha512-+uuYUxxe7oWIShQrWEmMn/fixz/rxDP4qcAZddXLDM3nN8/tpk1ZC2jXQk6N+mXE65jwfzNVUJL/qjA3y9KbuQ=="
#define ZERO256 "sha256-AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA="
#define ZERO384 "sha384-AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA"

static const char JS[] = "alert(1)";
static int ok(const char *i) { return sri_ok(i, JS, sizeof JS - 1); }

static void test_no_metadata_admits(void **s) {
    (void)s;
    assert_true(ok(NULL));
    assert_true(ok(""));
    assert_true(ok(" \t\n"));
    assert_true(ok("md5-abc sha1-xyz nonsense"));
}

static void test_each_algorithm(void **s) {
    (void)s;
    assert_true(ok(H256));
    assert_true(ok(H384));
    assert_true(ok(H512));
    assert_false(ok(ZERO256));
    assert_false(ok(ZERO384));
    assert_false(sri_ok(H256, "alert(2)", 8));
    assert_false(sri_ok(H256, NULL, 0));
}

static void test_the_strongest_rules(void **s) {
    (void)s;
    assert_false(ok(H256 " " ZERO384));                  /* a weaker match does not save it */
    assert_true(ok(ZERO256 " " H384));
    assert_true(ok(ZERO384 "\n" H384));                  /* any of the strongest */
    assert_false(ok(H384 " sha512-"));
}

static void test_spelling(void **s) {
    (void)s;
    char b[128];
    (void)strcpy(b, H256);
    memcpy(b, "SHA256", 6);
    assert_true(ok(b));
    assert_true(ok("  " H256 "?ct=application/javascript "));
    (void)strcpy(b, H256);
    b[strlen(b) - 1] = '\0';                             /* padding is optional */
    assert_true(ok(b));
    b[strlen(b) - 1] = '\0';
    assert_false(ok(b));
}

static void test_malformed_is_refused(void **s) {
    (void)s;
    assert_false(ok("sha256-"));
    assert_false(ok("sha256-!!!!"));
    assert_false(ok(H256 "AAAA"));
    assert_true(ok("sha256"));                           /* names no algorithm-value pair */
    assert_false(sri_hash_ok(NULL, 0, JS, 8));
    assert_false(sri_hash_ok("sha1-abcd", 9, JS, 8));
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_no_metadata_admits), cmocka_unit_test(test_each_algorithm), cmocka_unit_test(test_the_strongest_rules),
        cmocka_unit_test(test_spelling), cmocka_unit_test(test_malformed_is_refused),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
