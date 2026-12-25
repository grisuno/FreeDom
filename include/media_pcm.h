#ifndef FREEDOM_MEDIA_PCM_H
#define FREEDOM_MEDIA_PCM_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * media_pcm -- a whole decoded sound, bounded (spec/web_audio.md, decodeAudioData): S16 interleaved,
 * with the wire that carries it from the trusted parent to the worker. The pure part has no I/O;
 * mpc_decode_media (media_frames_run.c) runs the isolated decoder process.
 */

#include <stddef.h>
#include <stdint.h>

#include "media_frames.h"

#define MPC_MAX_BYTES   ((size_t)64u << 20)
#define MPC_MAX_CH      8u
#define MPC_MIN_RATE    3000u
#define MPC_MAX_RATE    768000u
#define MPC_DEADLINE_MS 8000

typedef struct mpc_set {
    uint32_t rate, ch;
    size_t   bytes, cap;      /* bytes is a multiple of 2 * ch */
    int16_t *pcm;
} mpc_set;

void mpc_init(mpc_set *s);
void mpc_free(mpc_set *s);
/* Appends n bytes at rate/ch; the first call fixes the format. 0, or -1 (another format, out of
 * bounds, a partial frame, OOM): the set stays as it was. */
int  mpc_push(mpc_set *s, uint32_t rate, uint32_t ch, const uint8_t *b, size_t n);

/* Wire: [u32 rate][u32 ch][u64 bytes][bytes]; an empty set is all zero. 0 or -1; on -1 nothing stays
 * allocated in out. */
int  mpc_write(mf_io_fn wr, void *ctx, const mpc_set *s);
int  mpc_read(mf_io_fn rd, void *ctx, mpc_set *out);

/* 0 (out may be empty) or -1. */
int  mpc_decode_media(const uint8_t *bytes, size_t len, mpc_set *out);

#endif /* FREEDOM_MEDIA_PCM_H */
