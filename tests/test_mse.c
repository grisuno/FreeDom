/* spec/mse.md: the three pure modules of Media Source Extensions -- container cutter (fmp4), segment
 * store (mse_store) and request codec (mse_wire). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "fmp4.h"
#include "mse_store.h"
#include "mse_wire.h"

/* --- a small ISO BMFF writer ---------------------------------------------- */

typedef struct bw { uint8_t d[4096]; size_t n; } bw;

static void u32(bw *b, uint32_t v) {
    for (int k = 3; k >= 0; --k) b->d[b->n++] = (uint8_t)(v >> (8 * k));
}
static void zeros(bw *b, size_t n) { memset(b->d + b->n, 0, n); b->n += n; }
static size_t open_b(bw *b, const char *type) {
    size_t at = b->n;
    u32(b, 0);
    memcpy(b->d + b->n, type, 4); b->n += 4;
    return at;
}
static void close_b(bw *b, size_t at) {
    uint32_t len = (uint32_t)(b->n - at);
    for (int k = 0; k < 4; ++k) b->d[at + (size_t)k] = (uint8_t)(len >> (8 * (3 - k)));
}

static void put_init(bw *b, uint32_t timescale, uint32_t dur) {
    size_t f = open_b(b, "ftyp"); u32(b, 0x69736f6d); u32(b, 0); close_b(b, f);
    size_t moov = open_b(b, "moov");
    size_t trak = open_b(b, "trak");
    size_t tk = open_b(b, "tkhd");
    u32(b, 0); u32(b, 0); u32(b, 0); u32(b, 1);      /* flags, ctime, mtime, track id */
    zeros(b, 60); u32(b, 640u << 16); u32(b, 360u << 16);
    close_b(b, tk);
    size_t mdia = open_b(b, "mdia");
    size_t mdhd = open_b(b, "mdhd"); u32(b, 0); u32(b, 0); u32(b, 0); u32(b, timescale); u32(b, 0); u32(b, 0); close_b(b, mdhd);
    size_t hdlr = open_b(b, "hdlr"); u32(b, 0); u32(b, 0); memcpy(b->d + b->n, "vide", 4); b->n += 4; zeros(b, 13); close_b(b, hdlr);
    close_b(b, mdia);
    close_b(b, trak);
    size_t mvex = open_b(b, "mvex");
    size_t trex = open_b(b, "trex"); u32(b, 0); u32(b, 1); u32(b, 1); u32(b, dur); u32(b, 0); u32(b, 0); close_b(b, trex);
    close_b(b, mvex);
    close_b(b, moov);
}

static void put_media(bw *b, uint32_t base, uint32_t samples) {
    size_t moof = open_b(b, "moof");
    size_t mfhd = open_b(b, "mfhd"); u32(b, 0); u32(b, 1); close_b(b, mfhd);
    size_t traf = open_b(b, "traf");
    size_t tfhd = open_b(b, "tfhd"); u32(b, 0x020000); u32(b, 1); close_b(b, tfhd);
    size_t tfdt = open_b(b, "tfdt"); u32(b, 0); u32(b, base); close_b(b, tfdt);
    size_t trun = open_b(b, "trun"); u32(b, 0); u32(b, samples); close_b(b, trun);
    close_b(b, traf);
    close_b(b, moof);
    size_t mdat = open_b(b, "mdat"); zeros(b, 16); close_b(b, mdat);
}

static void test_cutter_reads_times(void **state) {
    (void)state;
    bw b = { .n = 0 };
    put_init(&b, 1000, 40);
    size_t init_len = b.n;
    put_media(&b, 2000, 25);
    f4_init in = { .n = 0 };
    f4_seg sg;
    size_t at = 0;
    f4_kind k;
    while ((k = f4_next(b.d + at, b.n - at, &in, &sg)) == F4_SKIP) at += sg.len;
    assert_int_equal(k, F4_INIT);
    at += sg.len;
    assert_int_equal(at, init_len);
    assert_int_equal(in.n, 1);
    assert_int_equal(in.t[0].timescale, 1000);
    assert_true(in.t[0].video);
    assert_int_equal(f4_next(b.d + at, b.n - at, &in, &sg), F4_MEDIA);
    assert_int_equal(sg.start_us, 2000000);
    assert_int_equal(sg.end_us, 3000000);
    assert_int_equal(at + sg.len, b.n);
    /* one byte short: more is needed, never a half segment */
    assert_int_equal(f4_next(b.d + at, b.n - at - 1, &in, &sg), F4_MORE);
}

static void test_cutter_refuses_garbage(void **state) {
    (void)state;
    f4_init in = { .n = 0 };
    f4_seg sg;
    uint8_t tiny[8] = { 0, 0, 0, 4, 'm', 'o', 'o', 'v' };      /* a box shorter than its header */
    assert_int_equal(f4_next(tiny, sizeof tiny, &in, &sg), F4_ERROR);
    uint8_t huge[8] = { 0x7f, 0xff, 0xff, 0xff, 'm', 'd', 'a', 't' };
    assert_int_equal(f4_next(huge, sizeof huge, &in, &sg), F4_ERROR);
    assert_int_equal(f4_next(NULL, 0, &in, &sg), F4_ERROR);
}

/* --- store ----------------------------------------------------------------- */

static const uint8_t DATA[64];

static void test_store_orders_and_merges(void **state) {
    (void)state;
    mst_store s;
    mst_open(&s, 1024);
    assert_int_equal(mst_add(&s, 0, 10, 0, DATA, 8), MST_ERR_NO_INIT);
    assert_int_equal(mst_set_init(&s, DATA, 16), MST_OK);
    assert_int_equal(mst_add(&s, 2000000, 3000000, 0, DATA, 8), MST_OK);
    assert_int_equal(mst_add(&s, 0, 1000000, 0, DATA, 8), MST_OK);
    assert_int_equal(mst_add(&s, 1000000, 2000000, 0, DATA, 8), MST_OK);
    mst_range r[4];
    assert_int_equal(mst_ranges(&s, r, 4), 1);
    assert_int_equal(r[0].start_us, 0);
    assert_int_equal(r[0].end_us, 3000000);
    assert_int_equal(mst_find(&s, 1500000), 1);
    assert_int_equal(mst_find(&s, 9000000), -1);
    mst_remove(&s, 1000000, 2000000);
    assert_int_equal(mst_ranges(&s, r, 4), 2);
    mst_close(&s);
}

static void test_store_replaces_and_obeys_quota(void **state) {
    (void)state;
    mst_store s;
    mst_open(&s, 40);
    assert_int_equal(mst_set_init(&s, DATA, 4), MST_OK);
    assert_int_equal(mst_add(&s, 0, 1000000, 0, DATA, 16), MST_OK);
    assert_int_equal(mst_add(&s, 0, 1000000, 0, DATA, 16), MST_OK);   /* the same time: replaced */
    assert_int_equal(s.n, 1);
    assert_int_equal(mst_add(&s, 1000000, 2000000, 0, DATA, 64), MST_ERR_QUOTA);
    assert_int_equal(s.n, 1);
    mst_close(&s);
}

/* --- codec ----------------------------------------------------------------- */

typedef struct pipe_buf { uint8_t d[8192]; size_t n, at; } pipe_buf;
static int pw(void *c, void *b, size_t n) {
    pipe_buf *p = c;
    if (n > sizeof p->d - p->n) return -1;
    memcpy(p->d + p->n, b, n); p->n += n;
    return 0;
}
static int pr(void *c, void *b, size_t n) {
    pipe_buf *p = c;
    if (n > p->n - p->at) return -1;
    memcpy(b, p->d + p->at, n); p->at += n;
    return 0;
}

static void test_wire_round_trip(void **state) {
    (void)state;
    pipe_buf p = { .n = 0 };
    uint8_t body[5] = { 1, 2, 3, 4, 5 };
    mw_req q = { .op = MW_MEDIA, .player = 1, .sb = 2, .a = 10, .b = 20, .c = -5, .len = 5, .bytes = body };
    assert_int_equal(mw_write_req(pw, &p, &q), 0);
    mw_req g;
    assert_int_equal(mw_read_req(pr, &p, &g), 0);
    assert_int_equal(g.op, MW_MEDIA);
    assert_int_equal(g.sb, 2);
    assert_int_equal(g.c, -5);
    assert_int_equal(g.len, 5);
    assert_memory_equal(g.bytes, body, 5);
    free(g.bytes);

    mw_rep rp = { .status = 0, .flags = MW_F_PLAYING, .pos_us = 7, .bytes = 9, .n = 1 };
    rp.r[0].start_us = 1; rp.r[0].end_us = 2;
    mw_rep rg;
    assert_int_equal(mw_write_rep(pw, &p, &rp), 0);
    assert_int_equal(mw_read_rep(pr, &p, &rg), 0);
    assert_int_equal(rg.r[0].end_us, 2);
    assert_int_equal(rg.pos_us, 7);
}

/* A whole file of any container: one segment without an initialization of its own, alone in its track. */
static void test_file_is_one_segment(void **state) {
    (void)state;
    mst_store s;
    mst_open(&s, 32);
    assert_int_equal(mst_set_file(&s, 5000000, DATA, 33), MST_ERR_QUOTA);
    assert_int_equal(mst_set_file(&s, 0, DATA, 8), MST_ERR_ARG);
    assert_int_equal(mst_set_init(&s, DATA, 4), MST_OK);
    assert_int_equal(mst_add(&s, 9000000, 9500000, 0, DATA, 8), MST_OK);
    assert_int_equal(mst_set_file(&s, 5000000, DATA, 32), MST_OK);
    assert_int_equal(s.n, 1);
    assert_int_equal(s.bytes, 32);
    assert_true(s.seg[0].init == MST_NO_INIT);
    assert_int_equal(mst_find(&s, 0), 0);
    assert_int_equal(mst_find(&s, 4999999), 0);
    assert_int_equal(mst_find(&s, 5000000), -1);
    mst_close(&s);
    uint8_t body[3] = { 1, 2, 3 };
    mw_req q = { .op = MW_FILE, .a = 5000000, .len = 3, .bytes = body };
    assert_true(mw_req_ok(&q));
    q.a = 0;
    assert_false(mw_req_ok(&q));
    q.a = 1; q.len = 0;
    assert_false(mw_req_ok(&q));
}

static void test_wire_refuses_out_of_bounds(void **state) {
    (void)state;
    mw_req q = { .op = MW_OP_END };
    assert_false(mw_req_ok(&q));
    q = (mw_req){ .op = MW_PLAY, .player = MW_MAX_PLAYERS + 1 };
    assert_false(mw_req_ok(&q));
    q = (mw_req){ .op = MW_STATUS, .player = 1, .sb = MW_MAX_SB + 1 };
    assert_false(mw_req_ok(&q));
    q = (mw_req){ .op = MW_MEDIA, .player = 1, .sb = 1, .a = 20, .b = 10, .len = 1 };
    assert_false(mw_req_ok(&q));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_cutter_reads_times),
        cmocka_unit_test(test_cutter_refuses_garbage),
        cmocka_unit_test(test_store_orders_and_merges),
        cmocka_unit_test(test_store_replaces_and_obeys_quota),
        cmocka_unit_test(test_wire_round_trip),
        cmocka_unit_test(test_file_is_one_segment),
        cmocka_unit_test(test_wire_refuses_out_of_bounds),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
