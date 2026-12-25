#ifndef FREEDOM_MP4_REMUX_H
#define FREEDOM_MP4_REMUX_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * mp4_remux -- turns one track of a progressive MP4 file into the fragmented stream the media
 * engine plays (spec/mp4_remux.md). Pure: hostile bytes in, ISO BMFF bytes out; it never decodes.
 */

#include <stddef.h>
#include <stdint.h>

#define MRX_MAX_SAMPLES (1u << 19)
#define MRX_MAX_DEPTH   8
#define MRX_MAX_BOXES   4096
#define MRX_FRAG_MS     1000u      /* a fragment closes at the first key sample past this */

typedef enum mrx_kind { MRX_VIDEO = 0, MRX_AUDIO = 1 } mrx_kind;

typedef enum mrx_status {
    MRX_OK = 0,
    MRX_NONE,          /* no such track, or the file is already fragmented */
    MRX_ERR_FORMAT,    /* not an MP4 this module can follow: nothing is played */
    MRX_ERR_OOM
} mrx_status;

/* Writes [ftyp][moov]{[moof][mdat]} of the file's first `kind` track to *out (caller frees).
 * Every sample lies inside d[0..n) and their sizes add up to at most n. On anything but MRX_OK
 * *out is NULL and *out_len 0. */
mrx_status mrx_track(const uint8_t *d, size_t n, mrx_kind kind, uint8_t **out, size_t *out_len);

#endif /* FREEDOM_MP4_REMUX_H */
