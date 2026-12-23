/* blur_cache (spec/blur_cache.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "blur_cache.h"

enum { W = 24, H = 16, STRIDE = W * 4 + 8, N = STRIDE * H };

static void fill(unsigned char *p, int seed) {
    memset(p, 0xEE, N);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W * 4; ++x) p[y * STRIDE + x] = (unsigned char)((x * 7 + y * 13 + seed * 31) & 0xff);
}

static void test_hit_equals_fresh(void **state) {
    (void)state;
    bbc_cache *c = bbc_new(1u << 20, 4);
    unsigned char a[N], b[N], want[N];
    fill(want, 1);
    assert_int_equal(bbc_blur(NULL, want, W, H, STRIDE, 3.0), 1);
    fill(a, 1); fill(b, 1);
    assert_int_equal(bbc_blur(c, a, W, H, STRIDE, 3.0), 1);
    assert_int_equal(bbc_hits(c), 0);
    assert_int_equal(bbc_blur(c, b, W, H, STRIDE, 3.0), 1);
    assert_int_equal(bbc_hits(c), 1);
    assert_memory_equal(a, want, N);
    assert_memory_equal(b, want, N);              /* the padding too: never written */
    assert_int_equal(b[W * 4], 0xEE);
    /* one byte, or the deviation, makes it another blur */
    fill(b, 1); b[N - 9] ^= 1;
    assert_int_equal(bbc_blur(c, b, W, H, STRIDE, 3.0), 1);
    fill(b, 1);
    assert_int_equal(bbc_blur(c, b, W, H, STRIDE, 4.0), 1);
    assert_int_equal(bbc_hits(c), 1);
    bbc_free(c);
}

static void test_budget(void **state) {
    (void)state;
    size_t one = 2u * W * 4u * H;
    bbc_cache *c = bbc_new(2u * one, 8);
    unsigned char p[N];
    for (int i = 0; i < 3; ++i) { fill(p, i); assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 2.0), 1); }
    assert_int_equal(bbc_bytes(c), 2u * one);
    fill(p, 0); assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 2.0), 1);   /* the oldest went */
    assert_int_equal(bbc_hits(c), 0);
    fill(p, 2); assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 2.0), 1);
    assert_int_equal(bbc_hits(c), 1);
    bbc_free(c);
    c = bbc_new(one - 1, 8);                       /* does not fit: blurred all the same */
    fill(p, 0); assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 2.0), 1);
    assert_int_equal(bbc_bytes(c), 0);
    bbc_free(c);
    c = bbc_new(1u << 20, 1);
    for (int i = 0; i < 2; ++i) { fill(p, i); assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 2.0), 1); }
    assert_int_equal(bbc_bytes(c), one);
    bbc_free(c);
}

static void test_refusals(void **state) {
    (void)state;
    unsigned char p[N], keep[N];
    fill(p, 5); memcpy(keep, p, N);
    assert_null(bbc_new(0, 1));
    assert_null(bbc_new(1, 0));
    bbc_free(NULL);
    bbc_cache *c = bbc_new(1u << 20, 2);
    assert_int_equal(bbc_blur(c, NULL, W, H, STRIDE, 2.0), -1);
    assert_int_equal(bbc_blur(c, p, 0, H, STRIDE, 2.0), -1);
    assert_int_equal(bbc_blur(c, p, W, H, W * 4 - 1, 2.0), -1);
    assert_int_equal(bbc_blur(c, p, 1 << 20, 1 << 20, 1 << 22, 2.0), -1);
    assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 0.0), 0);
    assert_int_equal(bbc_blur(c, p, W, H, STRIDE, 1e9), -1);
    assert_memory_equal(p, keep, N);
    assert_int_equal(bbc_bytes(c), 0);
    bbc_free(c);
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_hit_equals_fresh), cmocka_unit_test(test_budget),
                                    cmocka_unit_test(test_refusals) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
