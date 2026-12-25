/*
 * media_frames_run -- mf_decode_media: the media bytes go to a fresh isolated decoder process
 * (media_decoder_spawn: no network, no filesystem writes) and come back as bounded frames
 * (spec/media_frames.md). Trusted side only; never in the confined worker.
 */
#define _GNU_SOURCE
#include "media_frames.h"

#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "media_decoder.h"
#include "media_pcm.h"

static int64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

/* Reads exactly n bytes before the deadline (dst NULL = discard). */
static int rd_until(int fd, void *dst, size_t n, int64_t deadline) {
    uint8_t scratch[4096];
    size_t got = 0;
    while (got < n) {
        int64_t left = deadline - now_ms();
        if (left <= 0) return -1;
        struct pollfd p = { fd, POLLIN, 0 };
        int pr = poll(&p, 1, (int)left);
        if (pr < 0 && errno == EINTR) continue;
        if (pr <= 0) return -1;
        size_t want = n - got;
        void *at = dst != NULL ? (uint8_t *)dst + got : scratch;
        if (dst == NULL && want > sizeof scratch) want = sizeof scratch;
        ssize_t r = read(fd, at, want);
        if (r < 0 && (errno == EINTR || errno == EAGAIN)) continue;
        if (r <= 0) return -1;
        got += (size_t)r;
    }
    return 0;
}

static int wr_all(int fd, const void *src, size_t n) {
    const uint8_t *p = (const uint8_t *)src;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) return -1;
        p += w; n -= (size_t)w;
    }
    return 0;
}

/* Reads decoder responses until MD_EOS, keeping admitted frames and, with pcm, the sound. */
static void collect(int fd, mf_set *out, mpc_set *pcm, int64_t deadline) {
    for (;;) {
        uint8_t tag = 0;
        if (rd_until(fd, &tag, 1, deadline) != 0) return;
        if (tag == MD_EOS) return;
        if (tag == MD_STREAM_INFO) {
            if (rd_until(fd, NULL, 4 * sizeof(int32_t), deadline) != 0) return;
        } else if (tag == MD_FRAME) {
            int64_t pts = 0; int32_t w = 0, h = 0; size_t dlen = 0;
            if (rd_until(fd, &pts, sizeof pts, deadline) != 0 || rd_until(fd, &w, sizeof w, deadline) != 0
                || rd_until(fd, &h, sizeof h, deadline) != 0 || rd_until(fd, &dlen, sizeof dlen, deadline) != 0)
                return;
            if (dlen > (size_t)8192 * 8192 * 4) return;               /* the decoder's own bound */
            int ok = out != NULL && w > 0 && h > 0 && dlen == (size_t)w * (size_t)h * 4u
                     && mf_admit(out, pts, (uint32_t)w, (uint32_t)h) == 1;
            uint8_t *px = ok ? (uint8_t *)malloc(dlen) : NULL;
            if (rd_until(fd, px, dlen, deadline) != 0) { free(px); return; }
            if (px != NULL && mf_push(out, pts, (uint32_t)w, (uint32_t)h, px) != 0) free(px);
        } else if (tag == MD_ERROR) {
            size_t l = 0;
            if (rd_until(fd, &l, sizeof l, deadline) != 0 || l > 4096 || rd_until(fd, NULL, l, deadline) != 0) return;
        } else if (tag == MD_AUDIO_FRAME) {
            int64_t pts; int32_t rate, ch; size_t l = 0;
            if (rd_until(fd, &pts, sizeof pts, deadline) != 0 || rd_until(fd, &rate, sizeof rate, deadline) != 0
                || rd_until(fd, &ch, sizeof ch, deadline) != 0 || rd_until(fd, &l, sizeof l, deadline) != 0
                || l > ((size_t)64 << 20))
                return;
            uint8_t *b = pcm != NULL && l > 0 ? (uint8_t *)malloc(l) : NULL;
            if (rd_until(fd, b, l, deadline) != 0) { free(b); return; }
            if (b != NULL) (void)mpc_push(pcm, (uint32_t)rate, (uint32_t)ch, b, l);
            free(b);
        } else {
            return;
        }
    }
}

/* One run of a fresh decoder over the whole input. */
static int run_decoder(const uint8_t *bytes, size_t len, mf_set *out, mpc_set *pcm, int64_t ms) {
    if (bytes == NULL || len == 0 || len > MF_MAX_INPUT || len > MD_MAX_SEGMENT_BYTES) return -1;
    pid_t pid = -1;
    int ofd = -1, cfd = -1;
    if (media_decoder_spawn(&pid, &ofd, &cfd) != 0) return -1;
    int64_t deadline = now_ms() + ms;
    uint8_t dec = MD_DECODE, fl = MD_FLUSH, q = MD_QUIT;
    /* The decoder reads the whole segment before it writes anything, so writing first and
     * reading after cannot deadlock; a dead decoder is EPIPE (SIGPIPE is ignored by the caller). */
    int ok = wr_all(cfd, &dec, 1) == 0 && wr_all(cfd, &len, sizeof len) == 0 && wr_all(cfd, bytes, len) == 0
             && wr_all(cfd, &fl, 1) == 0 && wr_all(cfd, &q, 1) == 0;
    if (ok) collect(ofd, out, pcm, deadline);
    close(cfd);
    close(ofd);
    kill(pid, SIGKILL);
    while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {}
    return 0;
}

int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out) {
    if (out == NULL) return -1;
    mf_init(out);
    return run_decoder(bytes, len, out, NULL, MF_DEADLINE_MS);
}

int mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out) {
    if (out == NULL) return -1;
    mpc_init(out);
    return run_decoder(bytes, len, NULL, out, MPC_DEADLINE_MS);
}
