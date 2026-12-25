/* test_media_frames -- spec/media_frames.md. */
#define _DEFAULT_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <unistd.h>
#include <cmocka.h>

#include "media_decoder.h"
#include "media_frames.h"
#include "media_pcm.h"
#include "tiny_mp4.h"
#include "tiny_ts.h"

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

/* The sound of a whole file: its wire refuses what the decoder could not have said. */
static void test_pcm_wire(void **state) {
    (void)state;
    static const uint8_t b[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    mpc_set s, r;
    mpc_init(&s);
    assert_int_equal(mpc_push(&s, 48000, 2, b, 7), -1);            /* half a frame */
    assert_int_equal(mpc_push(&s, 48000, 2, b, 8), 0);
    assert_int_equal(mpc_push(&s, 44100, 2, b, 8), -1);            /* another format */
    assert_int_equal(mpc_push(&s, 48000, 2, b, 8), 0);
    mem m = { 0 };
    assert_int_equal(mpc_write(mem_wr, &m, &s), 0);
    assert_int_equal(mpc_read(mem_rd, &m, &r), 0);
    assert_int_equal(r.bytes, 16);
    assert_memory_equal(r.pcm, s.pcm, 16);
    mpc_free(&r);
    uint64_t big = MPC_MAX_BYTES + 4;
    memcpy(m.b + 8, &big, 8); m.pos = 0;
    assert_int_equal(mpc_read(mem_rd, &m, &r), -1);
    assert_null(r.pcm);
    mpc_free(&s);
    m.len = m.pos = 0;
    assert_int_equal(mpc_write(mem_wr, &m, &s), 0);                /* nothing decoded */
    assert_int_equal(mpc_read(mem_rd, &m, &r), 0);
    assert_int_equal(r.bytes, 0);
    free(m.b);
}

/* A WAV through the confined decoder: its samples, not silence. */
static void test_decode_real_wav(void **state) {
    (void)state;
    enum { N = 4000 };
    static uint8_t w[44 + 2 * N] = "RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x22\x56\0\0\x44\xac\0\0\x02\0\x10\0data";
    uint32_t n = 2 * N, all = 36 + n;
    memcpy(w + 4, &all, 4);
    memcpy(w + 40, &n, 4);
    for (int i = 0; i < N; ++i) { int16_t v = (int16_t)(i * 7 - 14000); memcpy(w + 44 + 2 * i, &v, 2); }
    mpc_set s;
    assert_int_equal(mpc_decode_media(w, sizeof w, &s), 0);
    assert_int_equal(s.rate, 22050);
    assert_int_equal(s.ch, 1);
    assert_int_equal(s.bytes, 2 * N);
    assert_int_equal(s.pcm[3000], 7000);
    mpc_free(&s);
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

/* The decoder parses hostile containers with FFmpeg: it must run confined (seccomp filter,
 * no_new_privs) before it reads its first command, and never fall back to decoding unconfined. */
static int status_field(pid_t pid, const char *key) {
    char path[64], line[256];
    snprintf(path, sizeof path, "/proc/%d/status", (int)pid);
    FILE *f = fopen(path, "r");
    if (f == NULL) return -1;
    int v = -1;
    size_t kl = strlen(key);
    while (fgets(line, sizeof line, f) != NULL)
        if (strncmp(line, key, kl) == 0) { v = atoi(line + kl); break; }
    fclose(f);
    return v;
}

static void test_decoder_process_is_confined(void **state) {
    (void)state;
    pid_t pid = 0;
    int ofd = -1, cfd = -1;
    assert_int_equal(media_decoder_spawn(&pid, &ofd, &cfd), 0);
    int seccomp = -1, nnp = -1;
    for (int i = 0; i < 200 && seccomp != 2; ++i) {   /* it confines right after exec */
        seccomp = status_field(pid, "Seccomp:");
        nnp = status_field(pid, "NoNewPrivs:");
        if (seccomp != 2) usleep(10000);
    }
    assert_int_equal(seccomp, 2);
    assert_int_equal(nnp, 1);
    uint8_t q = MD_QUIT;
    assert_int_equal(write(cfd, &q, 1), 1);
    close(cfd); close(ofd);
    int st = 0;
    (void)waitpid(pid, &st, 0);
}

static int rd_n(int fd, void *b, size_t n) {
    uint8_t *p = (uint8_t *)b;
    while (n > 0) { ssize_t r = read(fd, p, n); if (r <= 0) return -1; p += r; n -= (size_t)r; }
    return 0;
}

/* An MPEG-TS segment with an SDT (the HLS path): the confined decoder survives FFmpeg's lazy
 * gconv open and its log, and hands back every frame. Before, the process died of SIGSYS. */
static void test_confined_decoder_decodes_ts(void **state) {
    (void)state;
    pid_t pid = 0;
    int ofd = -1, cfd = -1;
    assert_int_equal(media_decoder_spawn(&pid, &ofd, &cfd), 0);
    uint8_t c = MD_DECODE;
    size_t len = TINY_TS_len;
    assert_int_equal(write(cfd, &c, 1), 1);
    assert_int_equal(write(cfd, &len, sizeof len), (ssize_t)sizeof len);
    assert_int_equal(write(cfd, TINY_TS, len), (ssize_t)len);
    c = MD_FLUSH;
    assert_int_equal(write(cfd, &c, 1), 1);
    int frames = 0, eos = 0;
    for (;;) {
        uint8_t tag;
        if (rd_n(ofd, &tag, 1) != 0) break;
        if (tag == MD_EOS) { eos = 1; break; }
        if (tag == MD_STREAM_INFO) { int32_t v[4]; assert_int_equal(rd_n(ofd, v, sizeof v), 0); continue; }
        if (tag == MD_FRAME || tag == MD_AUDIO_FRAME) {
            int64_t pts; int32_t a, b; size_t dl;
            assert_int_equal(rd_n(ofd, &pts, 8), 0);
            assert_int_equal(rd_n(ofd, &a, 4), 0);
            assert_int_equal(rd_n(ofd, &b, 4), 0);
            assert_int_equal(rd_n(ofd, &dl, sizeof dl), 0);
            assert_true(dl <= (size_t)64 << 20);
            uint8_t *d = (uint8_t *)malloc(dl ? dl : 1);
            assert_non_null(d);
            assert_int_equal(rd_n(ofd, d, dl), 0);
            free(d);
            if (tag == MD_FRAME) { assert_int_equal(a, 32); assert_int_equal(b, 32); ++frames; }
            continue;
        }
        if (tag == MD_ERROR) {
            size_t el; assert_int_equal(rd_n(ofd, &el, sizeof el), 0);
            assert_true(el < 4096);
            char m[4096]; assert_int_equal(rd_n(ofd, m, el), 0);
            continue;
        }
        fail_msg("unknown tag %u", tag);
    }
    assert_true(eos);
    assert_int_equal(frames, 10);
    c = MD_QUIT;
    assert_int_equal(write(cfd, &c, 1), 1);
    close(cfd); close(ofd);
    int st = 0;
    assert_int_equal(waitpid(pid, &st, 0), pid);
    assert_false(WIFSIGNALED(st));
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
        cmocka_unit_test(test_pcm_wire), cmocka_unit_test(test_decode_real_wav),
        cmocka_unit_test(test_decoder_process_is_confined),
        cmocka_unit_test(test_confined_decoder_decodes_ts),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
