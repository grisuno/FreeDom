/* test_media_frames -- spec/media_frames.md. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <cmocka.h>

#include "media_decoder.h"
#include "media_frames.h"
#include "tiny_mp4.h"

static uint8_t *px(uint32_t w, uint32_t h, uint8_t v) {
    uint8_t *p = (uint8_t *)malloc((size_t)w * h * 4);
    if (p != NULL) memset(p, v, (size_t)w * h * 4);
    return p;
}

static void test_admit_push_at(void **state) {
    (void)state;
    mf_set s; mf_init(&s);
    assert_int_equal(mf_at(&s, 0), -1);
    assert_int_equal(mf_admit(&s, 0, 0, 4), -1);
    assert_int_equal(mf_admit(&s, 0, MF_MAX_SIDE + 1, 4), -1);
    assert_int_equal(mf_admit(&s, -1, 4, 4), -1);
    assert_int_equal(mf_admit(&s, MF_MAX_PTS_US + 1, 4, 4), -1);
    uint8_t *a = px(4, 4, 1);
    assert_int_equal(mf_push(&s, 0, 4, 4, a), 0);
    assert_int_equal(mf_admit(&s, 40000, 4, 4), 0);             /* too soon */
    uint8_t *b = px(4, 4, 2);
    assert_int_equal(mf_push(&s, 40000, 4, 4, b), -1);           /* not admitted: still ours */
    free(b);
    assert_int_equal(mf_push(&s, 100000, 4, 4, px(4, 4, 3)), 0);
    assert_int_equal(mf_push(&s, 250000, 4, 4, px(4, 4, 4)), 0);
    assert_int_equal(s.n, 3);
    assert_int_equal(mf_at(&s, -5), 0);
    assert_int_equal(mf_at(&s, 99999), 0);
    assert_int_equal(mf_at(&s, 100000), 1);
    assert_int_equal(mf_at(&s, 9000000), 2);
    mf_free(&s);
    mf_free(&s);
    assert_int_equal(s.n, 0);
    mf_free(NULL);
}

static void test_byte_budget_and_count(void **state) {
    (void)state;
    mf_set s; mf_init(&s);
    for (uint32_t i = 0; i < MF_MAX_FRAMES; ++i)
        assert_int_equal(mf_push(&s, (int64_t)i * MF_STEP_US, 2, 2, px(2, 2, 0)), 0);
    assert_int_equal(mf_admit(&s, (int64_t)MF_MAX_FRAMES * MF_STEP_US, 2, 2), 0);   /* full */
    mf_free(&s);
    /* 1920x1080x4 = 8 MiB: the fifth does not fit in 32 MiB */
    mf_init(&s);
    for (int i = 0; i < 4; ++i) {
        s.f[i].pts_us = (int64_t)i * MF_STEP_US; s.f[i].w = 1920; s.f[i].h = 1080; s.f[i].argb = NULL;
    }
    s.n = 4; s.bytes = (size_t)4 * 1920 * 1080 * 4;
    assert_int_equal(mf_admit(&s, 4 * MF_STEP_US, 1920, 1080), -1);
    s.n = 0; s.bytes = 0;
}

typedef struct mem { uint8_t *b; size_t len, pos, cap; } mem;
static int mem_wr(void *c, void *buf, size_t n) {
    mem *m = (mem *)c;
    if (m->len + n > m->cap) {
        size_t nc = (m->len + n) * 2;
        uint8_t *nb = (uint8_t *)realloc(m->b, nc);
        if (nb == NULL) return -1;
        m->b = nb; m->cap = nc;
    }
    memcpy(m->b + m->len, buf, n); m->len += n; return 0;
}
static int mem_rd(void *c, void *buf, size_t n) {
    mem *m = (mem *)c;
    if (m->len - m->pos < n) return -1;
    memcpy(buf, m->b + m->pos, n); m->pos += n; return 0;
}

static void test_wire_roundtrip_and_hostile(void **state) {
    (void)state;
    mf_set s; mf_init(&s);
    assert_int_equal(mf_push(&s, 0, 3, 2, px(3, 2, 7)), 0);
    assert_int_equal(mf_push(&s, 200000, 3, 2, px(3, 2, 9)), 0);
    mem m = { 0 };
    assert_int_equal(mf_write(mem_wr, &m, &s), 0);
    mf_set r;
    assert_int_equal(mf_read(mem_rd, &m, &r), 0);
    assert_int_equal(r.n, 2);
    assert_int_equal(r.f[1].pts_us, 200000);
    assert_int_equal(r.f[1].argb[5], 9);
    mf_free(&r);
    /* pts going back */
    size_t off1 = 4 + 16 + 24 + 0;        /* second frame's pts */
    int64_t back = 50000;
    memcpy(m.b + off1, &back, 8);
    m.pos = 0;
    assert_int_equal(mf_read(mem_rd, &m, &r), -1);
    assert_int_equal(r.n, 0);
    /* count over the cap */
    uint32_t big = MF_MAX_FRAMES + 1;
    memcpy(m.b, &big, 4); m.pos = 0;
    assert_int_equal(mf_read(mem_rd, &m, &r), -1);
    /* truncated */
    uint32_t two = 2; memcpy(m.b, &two, 4); m.len -= 3; m.pos = 0;
    assert_int_equal(mf_read(mem_rd, &m, &r), -1);
    assert_int_equal(r.n, 0);
    free(m.b);
    mf_free(&s);
}

static void test_decode_real_mp4(void **state) {
    (void)state;
    mf_set s;
    assert_int_equal(mf_decode_media(TINY_MP4, TINY_MP4_len, &s), 0);
    assert_true(s.n >= 6);              /* the clip is 5 fps over 2 s */
    assert_int_equal(s.f[0].w, 64);
    assert_int_equal(s.f[0].h, 48);
    for (uint32_t i = 1; i < s.n; ++i) assert_true(s.f[i].pts_us - s.f[i - 1].pts_us >= MF_STEP_US);
    int a = mf_at(&s, 0), b = mf_at(&s, 1500000);
    assert_true(b > a);
    assert_memory_not_equal(s.f[a].argb, s.f[b].argb, 64 * 48 * 4);   /* testsrc moves */
    mf_free(&s);
    /* garbage: no crash, no frames */
    static const uint8_t junk[] = "not a video at all, just bytes";
    assert_int_equal(mf_decode_media(junk, sizeof junk, &s), 0);
    assert_int_equal(s.n, 0);
    assert_int_equal(mf_decode_media(NULL, 0, &s), -1);
}

int main(int argc, char **argv) {
    /* media_decoder_spawn re-execs this binary as the decoder (like freedom's main). */
    if (argc >= 4 && strcmp(argv[1], "--media-decoder") == 0) {
        int o = (int)strtol(argv[2], NULL, 10), c = (int)strtol(argv[3], NULL, 10);
        if (o > 0 && c > 0) media_decoder_run(o, c);
        _exit(1);
    }
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_admit_push_at),
        cmocka_unit_test(test_byte_budget_and_count),
        cmocka_unit_test(test_wire_roundtrip_and_hostile),
        cmocka_unit_test(test_decode_real_mp4),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
