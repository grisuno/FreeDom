#ifndef FREEDOM_MEDIA_PROBE_H
#define FREEDOM_MEDIA_PROBE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * media_probe -- duration, picture size and track kinds of an MP4/MOV or WebM/Matroska file from
 * its headers, without decoding (spec/media_probe.md). Pure, bounded, no allocation.
 */

#include <stddef.h>
#include <stdint.h>

#define MPR_MAX_DEPTH      8
#define MPR_MAX_BOXES      4096
#define MPR_MAX_DIM        16384u
#define MPR_MAX_DURATION_S (86400.0 * 30.0)

typedef enum mpr_container { MPR_NONE = 0, MPR_MP4, MPR_WEBM, MPR_AUDIO } mpr_container;

typedef struct mpr_info {
    mpr_container container;
    double        duration_s;   /* 0 = unknown */
    uint32_t      width, height; /* first video track; 0 = none */
    int           has_video, has_audio;
} mpr_info;

typedef enum mpr_status {
    MPR_OK = 0,
    MPR_ERR_NULL_ARG,
    MPR_ERR_FORMAT,     /* not an MP4/MOV, WebM/Matroska or sound file */
    MPR_ERR_TRUNCATED   /* the container's metadata is not in these bytes */
} mpr_status;

mpr_status mpr_probe(const uint8_t *data, size_t len, mpr_info *out);

#endif /* FREEDOM_MEDIA_PROBE_H */
