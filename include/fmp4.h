#ifndef FREEDOM_FMP4_H
#define FREEDOM_FMP4_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization and media
 * segments and reads their times (spec/mse.md). Pure, bounded, no allocation: it never decodes.
 */

#include <stddef.h>
#include <stdint.h>

#define F4_MAX_TRACKS   8
#define F4_MAX_DEPTH    6
#define F4_MAX_BOXES    4096
#define F4_MAX_DIM      16384u
#define F4_MAX_TIME_US  ((int64_t)1000000 * 86400 * 365 * 10)
/* A box or segment larger than this is an error: nobody streams it, and it would never complete. */
#define F4_MAX_SEGMENT  ((size_t)(32u << 20))

typedef struct f4_track {
    uint32_t id, timescale, default_dur;
    int64_t  edit_shift;        /* media time (track units) presented at 0: the track's edit list */
    int      video, audio;
} f4_track;

typedef struct f4_init {
    f4_track t[F4_MAX_TRACKS];
    int      n;
    uint32_t width, height;     /* first video track; 0 = none */
    int64_t  duration_us;       /* 0 = unknown */
} f4_init;

typedef enum f4_kind {
    F4_MORE = 0,   /* the next segment is not complete in these bytes */
    F4_INIT,       /* [ftyp] moov: *init was replaced */
    F4_MEDIA,      /* moof + mdat: start_us < end_us */
    F4_SKIP,       /* a box that carries no samples */
    F4_ERROR       /* not a stream this parser can follow */
} f4_kind;

typedef struct f4_seg {
    size_t  len;                /* bytes the segment takes from the front */
    int64_t start_us, end_us;   /* F4_MEDIA only */
} f4_seg;

/* Looks at the segment at the front of d[0..n). init holds the last F4_INIT (n == 0: none yet) and
 * is written only when F4_INIT is returned. seg is always written. NULL arguments: F4_ERROR. */
f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg);

#endif /* FREEDOM_FMP4_H */
