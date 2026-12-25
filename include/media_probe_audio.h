#ifndef FREEDOM_MEDIA_PROBE_AUDIO_H
#define FREEDOM_MEDIA_PROBE_AUDIO_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>
#include <stdint.h>

/*
 * media_probe_audio -- recognises a sound file (WAV, FLAC, Ogg, MP3, AAC in ADTS) and reads its length
 * from the headers, decoding nothing (spec/media_probe.md). Pure: no I/O, no allocation; every read is
 * bounded by n. Called by mpr_probe for what is neither MP4 nor WebM.
 */

/* 1 when it is one of them, with *seconds its length (0 = unknown, may be not finite: the caller
 * bounds it); 0 otherwise. */
int mpra_probe(const uint8_t *d, size_t n, double *seconds);

#endif /* FREEDOM_MEDIA_PROBE_AUDIO_H */
