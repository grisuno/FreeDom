/*
 * test_media_probe -- CMocka suite for container metadata (spec/media_probe.md).
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include <cmocka.h>

#include "media_probe.h"

static size_t put32(uint8_t *p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; return 4; }
static size_t box(uint8_t *p, const char *type, const uint8_t *payload, size_t n) {
    put32(p, (uint32_t)(n + 8));
    memcpy(p + 4, type, 4);
    if (n) memcpy(p + 8, payload, n);
    return n + 8;
}

/* ftyp + moov{ mvhd, trak{ tkhd, mdia{ hdlr } } } */
static size_t make_mp4(uint8_t *out, int v1, uint32_t w, uint32_t h, const char *handler) {
    uint8_t mvhd[120] = {0}, tkhd[96] = {0}, hdlr[32] = {0}, mdia[64], trak[256], moov[512], tmp[512];
    size_t mvn;
    if (v1) {
        mvhd[0] = 1;
        put32(mvhd + 20, 1000);           /* timescale */
        put32(mvhd + 24, 0); put32(mvhd + 28, 2500);   /* 64-bit duration */
        mvn = 112;
    } else {
        put32(mvhd + 12, 1000);
        put32(mvhd + 16, 2500);
        mvn = 100;
    }
    put32(tkhd + 76, w << 16);
    put32(tkhd + 80, h << 16);
    memcpy(hdlr + 8, handler, 4);
    size_t hn = box(tmp, "hdlr", hdlr, 24);
    size_t mdn = box(mdia, "mdia", tmp, hn);
    size_t tn = box(tmp, "tkhd", tkhd, 84);
    memcpy(tmp + tn, mdia, mdn);
    size_t trn = box(trak, "trak", tmp, tn + mdn);
    size_t n = box(tmp, "mvhd", mvhd, mvn);
    memcpy(tmp + n, trak, trn);
    size_t mn = box(moov, "moov", tmp, n + trn);
    const uint8_t ftyp[8] = { 'i', 's', 'o', 'm', 0, 0, 2, 0 };
    size_t fn = box(out, "ftyp", ftyp, 8);
    memcpy(out + fn, moov, mn);
    return fn + mn;
}

static void test_mp4_v0_and_v1(void **state) {
    (void)state;
    uint8_t buf[1024];
    mpr_info in;
    for (int v = 0; v < 2; ++v) {
        size_t n = make_mp4(buf, v, 320, 240, "vide");
        assert_int_equal(mpr_probe(buf, n, &in), MPR_OK);
        assert_int_equal(in.container, MPR_MP4);
        assert_true(in.duration_s > 2.49 && in.duration_s < 2.51);
        assert_int_equal(in.width, 320);
        assert_int_equal(in.height, 240);
        assert_int_equal(in.has_video, 1);
        assert_int_equal(in.has_audio, 0);
    }
    size_t n = make_mp4(buf, 0, 0, 0, "soun");
    assert_int_equal(mpr_probe(buf, n, &in), MPR_OK);
    assert_int_equal(in.has_audio, 1);
    assert_int_equal(in.has_video, 0);
    assert_int_equal(in.width, 0);
    /* cut before moov */
    assert_int_equal(mpr_probe(buf, 20, &in), MPR_ERR_TRUNCATED);
}

static void test_mp4_hostile_sizes(void **state) {
    (void)state;
    uint8_t buf[1024];
    size_t n = make_mp4(buf, 0, 320, 240, "vide");
    /* moov claims more than the file: its children are read only within the bytes there */
    put32(buf + 16, 0x7FFFFFFF);
    mpr_info in;
    mpr_status st = mpr_probe(buf, n, &in);
    assert_true(st == MPR_OK || st == MPR_ERR_TRUNCATED);
    /* a box of size 4 (< header) ends the walk */
    put32(buf + 16, 4);
    st = mpr_probe(buf, n, &in);
    assert_true(st == MPR_ERR_TRUNCATED);
}

static size_t ebml(uint8_t *p, uint32_t id, const uint8_t *payload, size_t n) {
    size_t k = 0;
    if (id > 0xFFFFFF) p[k++] = id >> 24;
    if (id > 0xFFFF) p[k++] = id >> 16;
    if (id > 0xFF) p[k++] = id >> 8;
    p[k++] = (uint8_t)id;
    p[k++] = 0x40 | (uint8_t)(n >> 8);   /* 2-byte vint size */
    p[k++] = (uint8_t)n;
    memcpy(p + k, payload, n);
    return k + n;
}

static void test_webm(void **state) {
    (void)state;
    uint8_t info[64], tracks[128], seg[256], file[512], tmp[128];
    /* Info: TimecodeScale 1e6 (3 bytes), Duration 1500.0 (8-byte float) */
    size_t k = 0;
    const uint8_t ts[3] = { 0x0F, 0x42, 0x40 };
    k += ebml(info + k, 0x2AD7B1, ts, 3);
    double d = 1500.0;
    uint8_t db[8];
    uint64_t bits;
    memcpy(&bits, &d, 8);
    for (int i = 0; i < 8; ++i) db[i] = (uint8_t)(bits >> (56 - 8 * i));
    k += ebml(info + k, 0x4489, db, 8);
    size_t infon = ebml(tmp, 0x1549A966, info, k);
    /* Tracks{ TrackEntry{ TrackType 1, Video{ PixelWidth 640, PixelHeight 360 } } } */
    uint8_t vid[16], te[64];
    const uint8_t pw[2] = { 0x02, 0x80 }, ph[2] = { 0x01, 0x68 }, tt[1] = { 1 };
    size_t vn = ebml(vid, 0xB0, pw, 2);
    vn += ebml(vid + vn, 0xBA, ph, 2);
    size_t ten = ebml(te, 0x83, tt, 1);
    ten += ebml(te + ten, 0xE0, vid, vn);
    uint8_t ten2[80];
    size_t entry = ebml(ten2, 0xAE, te, ten);
    size_t trn = ebml(tracks, 0x1654AE6B, ten2, entry);
    memcpy(tmp + infon, tracks, trn);
    size_t segn = ebml(seg, 0x18538067, tmp, infon + trn);
    const uint8_t doctype[4] = { 'w', 'e', 'b', 'm' };
    uint8_t hdr[16];
    size_t hn = ebml(hdr, 0x4282, doctype, 4);
    size_t fn = ebml(file, 0x1A45DFA3, hdr, hn);
    memcpy(file + fn, seg, segn);
    mpr_info in;
    assert_int_equal(mpr_probe(file, fn + segn, &in), MPR_OK);
    assert_int_equal(in.container, MPR_WEBM);
    assert_true(in.duration_s > 1.49 && in.duration_s < 1.51);
    assert_int_equal(in.width, 640);
    assert_int_equal(in.height, 360);
    assert_int_equal(in.has_video, 1);
}

static void test_not_media(void **state) {
    (void)state;
    mpr_info in;
    static const uint8_t html[] = "<html><body>no</body></html>";
    assert_int_equal(mpr_probe(html, sizeof html - 1, &in), MPR_ERR_FORMAT);
    assert_int_equal(mpr_probe(NULL, 0, &in), MPR_ERR_NULL_ARG);
    assert_int_equal(mpr_probe(html, 3, &in), MPR_ERR_FORMAT);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_mp4_v0_and_v1),
        cmocka_unit_test(test_mp4_hostile_sizes),
        cmocka_unit_test(test_webm),
        cmocka_unit_test(test_not_media),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
