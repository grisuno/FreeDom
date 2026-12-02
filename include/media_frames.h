#ifndef FREEDOM_MEDIA_FRAMES_H
#define FREEDOM_MEDIA_FRAMES_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * media_frames -- bounded decoded video frames for drawImage(video) on trusted pages
 * (spec/media_frames.md). The pure part (admit/push/at/wire) has no I/O; mf_decode_media runs the
 * bytes through the isolated media decoder process.
 */

#define MF_MAX_INPUT       ((size_t)16u << 20)
#define MF_MAX_FRAMES      64u
#define MF_STEP_US         100000
#define MF_MAX_SIDE        1920u
#define MF_MAX_TOTAL_BYTES ((size_t)32u << 20)
#define MF_DEADLINE_MS     4000
#define MF_MAX_PTS_US      ((int64_t)86400 * 1000000)

/* One frame: Cairo ARGB32 (native endian, stride w*4), opaque. */
typedef struct mf_frame {
    int64_t  pts_us;
    uint32_t w, h;
    uint8_t *argb;
} mf_frame;

typedef struct mf_set {
    mf_frame f[MF_MAX_FRAMES];
    uint32_t n;
    size_t   bytes;
} mf_set;

void mf_init(mf_set *s);
/* Frees every frame; idempotent, NULL-safe. */
void mf_free(mf_set *s);

/* 1 = keep a w x h frame at pts_us, 0 = skip it (too soon after the last kept frame, or the set
 * is full), -1 = invalid (size 0 or over MF_MAX_SIDE, pts outside [0, MF_MAX_PTS_US], over the
 * byte budget). Pure. */
int mf_admit(const mf_set *s, int64_t pts_us, uint32_t w, uint32_t h);

/* Appends a frame mf_admit returned 1 for, taking ownership of argb (w*h*4 bytes). 0, or -1
 * (not admitted: argb stays the caller's). */
int mf_push(mf_set *s, int64_t pts_us, uint32_t w, uint32_t h, uint8_t *argb);

/* The frame to show at t_us: the last one with pts <= t_us, the first when t_us precedes all;
 * -1 when empty. */
int mf_at(const mf_set *s, int64_t t_us);

/* Wire: [u32 n] then n x [i64 pts_us][u32 w][u32 h][w*h*4 bytes]. io returns 0 on success. */
typedef int (*mf_io_fn)(void *ctx, void *buf, size_t n);
int mf_write(mf_io_fn wr, void *ctx, const mf_set *s);
/* Reads and validates (every frame must pass mf_admit against the frames before it). On -1
 * nothing stays allocated in out. */
int mf_read(mf_io_fn rd, void *ctx, mf_set *out);

/* Decodes the media bytes in a fresh isolated decoder process (media_decoder_spawn), keeping
 * frames by mf_admit, within MF_DEADLINE_MS. 0 (out may still be empty) or -1. */
int mf_decode_media(const uint8_t *bytes, size_t len, mf_set *out);

#endif /* FREEDOM_MEDIA_FRAMES_H */
