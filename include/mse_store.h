#ifndef FREEDOM_MSE_STORE_H
#define FREEDOM_MSE_STORE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * mse_store -- the coded segments of ONE SourceBuffer on the trusted side (spec/mse.md): sorted by
 * start, never overlapping, quota-bounded. Opaque bytes: nothing here reads the container. Pure
 * (no I/O, no lock: the owner serializes).
 */

#include <stddef.h>
#include <stdint.h>

#define MST_MAX_SEGS        8192
#define MST_MAX_INITS       64
#define MST_MAX_INIT_BYTES  ((size_t)(1u << 20))
#define MST_MAX_BYTES_VIDEO ((size_t)(100u << 20))
#define MST_MAX_BYTES_AUDIO ((size_t)(16u << 20))
/* Two segments this close play without a stall: one buffered range. */
#define MST_GAP_US          100000

typedef struct mst_init { uint8_t *d; size_t len; } mst_init;

#define MST_NO_INIT UINT32_MAX          /* the segment opens by itself */

typedef struct mst_seg {
    int64_t  start_us, end_us;   /* on the presentation timeline (offset applied) */
    int64_t  offset_us;          /* what the decoder adds to the container's own times */
    uint32_t init;               /* index into mst_store.init, or MST_NO_INIT */
    uint8_t *d;
    size_t   len;
} mst_seg;

typedef struct mst_store {
    mst_init init[MST_MAX_INITS];
    uint32_t ninit, cur_init;
    mst_seg *seg;
    size_t   n, cap;
    size_t   bytes, max_bytes;
} mst_store;

typedef enum mst_status {
    MST_OK = 0, MST_ERR_ARG, MST_ERR_QUOTA, MST_ERR_OOM, MST_ERR_NO_INIT
} mst_status;

typedef struct mst_range { int64_t start_us, end_us; } mst_range;

void mst_open(mst_store *s, size_t max_bytes);
void mst_close(mst_store *s);

/* Makes these bytes the current initialization segment (an identical earlier one is reused). */
mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len);
/* Copies a media segment in. Stored segments that start inside it are replaced; one that only
 * ends inside it stays, cut to the new start. */
mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
                   const uint8_t *d, size_t len);
/* A whole file of any container as the one segment, [0, end_us): what was stored goes. */
mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len);
/* Drops every segment wholly inside [a, b). */
void mst_remove(mst_store *s, int64_t a_us, int64_t b_us);

/* Index of the segment presenting t, or of the first one starting within MST_GAP_US after it;
 * -1 when nothing does. */
long mst_find(const mst_store *s, int64_t t_us);
/* Buffered ranges, merged over MST_GAP_US; returns how many were written (<= max). */
size_t mst_ranges(const mst_store *s, mst_range *out, size_t max);

#endif /* FREEDOM_MSE_STORE_H */
