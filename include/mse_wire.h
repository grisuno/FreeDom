#ifndef FREEDOM_MSE_WIRE_H
#define FREEDOM_MSE_WIRE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * mse_wire -- the TAG_MSE request (confined worker -> parent) and its reply (spec/mse.md). Every
 * field is checked on read; a record a writer could not have produced is refused whole.
 */

#include <stddef.h>
#include <stdint.h>

#include "mse_store.h"

#define MW_MAX_PLAYERS  8          /* media elements with a MediaSource per page */
#define MW_MAX_SB       4          /* SourceBuffers of one MediaSource */
#define MW_MAX_RANGES   64
#define MW_MAX_PAYLOAD  ((size_t)(33u << 20))
#define MW_MAX_FILE     ((size_t)(32u << 20))   /* MD_MAX_SEGMENT_BYTES */
#define MW_MAX_PCM      ((size_t)1u << 18)
#define MW_MAX_TIME_US  ((int64_t)1000000 * 86400 * 365 * 11)
#define MW_RATE_ONE     1000       /* volume and rate travel per mille */
#define MW_MAX_RATE     16000

typedef enum mw_op {
    MW_OPEN = 1,   /* a = node handle of the element */
    MW_CLOSE,
    MW_ADD_SB,     /* sb, a = 1 video / 0 audio */
    MW_DROP_SB,    /* sb */
    MW_INIT,       /* sb, bytes */
    MW_MEDIA,      /* sb, a = start, b = end, c = offset, bytes */
    MW_REMOVE,     /* sb, a = from, b = to */
    MW_PLAY, MW_PAUSE,
    MW_SEEK,       /* a = time */
    MW_EOS,        /* a = 1 ended, 0 reopened */
    MW_LEVEL,      /* a = volume per mille (0 = muted), b = rate per mille */
    MW_STATUS,     /* sb (its ranges come back) */
    MW_PCM,        /* player = Web Audio stream, a = rate, b = channels, bytes = S16 (spec/web_audio.md) */
    MW_HUSH,       /* the stream stops now */
    MW_FILE,       /* sb, a = duration, bytes: a whole file of any container, the track's only data */
    MW_OP_END
} mw_op;

typedef struct mw_req {
    uint32_t op, player, sb;
    int64_t  a, b, c;
    uint32_t len;
    uint8_t *bytes;               /* owned by the reader's caller */
} mw_req;

/* Reply flags. */
#define MW_F_PLAYING 1u            /* the clock is running */
#define MW_F_WAITING 2u            /* play was asked and there is no data at the position */
#define MW_F_ENDED   4u
#define MW_F_SEEKING 8u

typedef struct mw_rep {
    int32_t   status;             /* 0, or a positive mst_status, or -1: no player here */
    uint32_t  flags;
    int64_t   pos_us;
    uint64_t  bytes;              /* held by the named SourceBuffer */
    uint32_t  n;
    mst_range r[MW_MAX_RANGES];
} mw_rep;

typedef int (*mw_io)(void *ctx, void *buf, size_t n);   /* 0 = all n bytes moved */

/* Pure: whether a request obeys every bound. */
int mw_req_ok(const mw_req *q);
/* 0 or -1. mw_read_req allocates q->bytes when len > 0 and leaves nothing allocated on failure. */
int mw_write_req(mw_io w, void *ctx, const mw_req *q);
int mw_read_req(mw_io r, void *ctx, mw_req *q);
int mw_write_rep(mw_io w, void *ctx, const mw_rep *p);
int mw_read_rep(mw_io r, void *ctx, mw_rep *p);

#endif /* FREEDOM_MSE_WIRE_H */
