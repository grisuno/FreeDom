/* spec/mp4_remux.md: a progressive MP4 comes out as the fragmented stream the media engine plays. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "clip_mp4.h"
#include "fmp4.h"
#include "mp4_remux.h"

static size_t box_offset(const uint8_t *d, size_t n, const char *name) {
    for (size_t i = 4; i + 4 <= n; ++i) if (memcmp(d + i, name, 4) == 0) return i;
    fail_msg("no %s", name);
    return 0;
}

static void walk(mrx_kind kind, int want_media) {
    uint8_t *o = NULL;
    size_t n = 0;
    assert_int_equal(mrx_track(CLIP_MP4, sizeof CLIP_MP4, kind, &o, &n), MRX_OK);
    f4_init in = { .n = 0 };
    int inits = 0, media = 0;
    int64_t end = 0;
    for (size_t at = 0; at < n;) {
        f4_seg g;
        f4_kind k = f4_next(o + at, n - at, &in, &g);
        assert_true(k == F4_INIT || k == F4_MEDIA);
        if (k == F4_INIT) inits++;
        else {
            assert_uint_in_range(g.start_us + 1, end > 100000 ? end - 100000 : 0, end + 100000);
            end = g.end_us;
            media++;
        }
        at += g.len;
    }
    assert_int_equal(inits, 1);
    assert_int_equal(media, want_media);
    assert_int_equal(in.n, 1);
    assert_int_equal(in.t[0].video, kind == MRX_VIDEO);
    assert_uint_in_range(end, 2900000, 3100000);
    if (kind == MRX_VIDEO) { assert_int_equal(in.width, 64); assert_int_equal(in.height, 48); }
    free(o);
}

static void test_tracks(void **state) { (void)state; walk(MRX_VIDEO, 3); walk(MRX_AUDIO, 3); }

/* Presentation starts at 0: the edit list that hides the B-frame delay is applied, once. */
static void test_starts_at_zero(void **state) {
    (void)state;
    uint8_t *o = NULL;
    size_t n = 0;
    assert_int_equal(mrx_track(CLIP_MP4, sizeof CLIP_MP4, MRX_VIDEO, &o, &n), MRX_OK);
    f4_init in = { .n = 0 };
    f4_seg g;
    assert_int_equal(f4_next(o, n, &in, &g), F4_INIT);
    assert_int_equal(in.t[0].edit_shift, 0);
    size_t at = g.len;
    assert_int_equal(f4_next(o + at, n - at, &in, &g), F4_MEDIA);
    assert_int_equal(g.start_us, 0);
    assert_int_equal(g.end_us, 1000000);
    free(o);
}

static void test_no_track(void **state) {
    (void)state;
    uint8_t *o = (uint8_t *)1, *again = NULL;
    size_t n = 1;
    uint8_t *silent = (uint8_t *)malloc(sizeof CLIP_MP4);
    memcpy(silent, CLIP_MP4, sizeof CLIP_MP4);
    memcpy(silent + box_offset(silent, sizeof CLIP_MP4, "soun"), "text", 4);
    assert_int_equal(mrx_track(silent, sizeof CLIP_MP4, MRX_AUDIO, &o, &n), MRX_NONE);
    assert_null(o);
    assert_int_equal(n, 0);
    free(silent);
    assert_int_equal(mrx_track(CLIP_MP4, sizeof CLIP_MP4, MRX_VIDEO, &o, &n), MRX_OK);
    assert_int_equal(mrx_track(o, n, MRX_VIDEO, &again, &n), MRX_NONE);   /* already fragmented */
    free(o);
}

/* A table that names bytes outside the file, or more bytes than the file has, plays nothing. */
static void test_hostile_tables(void **state) {
    (void)state;
    static const struct { const char *box; size_t at; uint8_t v; } cut[] = {
        { "stco", 8, 0x7f }, { "stsz", 12, 0x7f }, { "stsz", 8, 0x7f }, { "stts", 4, 0xff }, { "stsc", 4, 0xff },
    };
    uint8_t *d = (uint8_t *)malloc(sizeof CLIP_MP4), *o;
    size_t n;
    for (size_t i = 0; i < sizeof cut / sizeof cut[0]; ++i) {
        memcpy(d, CLIP_MP4, sizeof CLIP_MP4);
        d[box_offset(d, sizeof CLIP_MP4, cut[i].box) + 4 + cut[i].at] = cut[i].v;
        assert_int_equal(mrx_track(d, sizeof CLIP_MP4, MRX_VIDEO, &o, &n), MRX_ERR_FORMAT);
        assert_null(o);
    }
    for (size_t k = 0; k < sizeof CLIP_MP4; k += 7) {
        mrx_status st = mrx_track(CLIP_MP4, k, MRX_VIDEO, &o, &n);
        assert_int_not_equal(st, MRX_OK);
    }
    assert_int_equal(mrx_track(NULL, 9, MRX_VIDEO, &o, &n), MRX_ERR_FORMAT);
    free(d);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_tracks),
        cmocka_unit_test(test_starts_at_zero),
        cmocka_unit_test(test_no_track),
        cmocka_unit_test(test_hostile_tables),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
