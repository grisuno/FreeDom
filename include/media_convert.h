#ifndef FREEDOM_MEDIA_CONVERT_H
#define FREEDOM_MEDIA_CONVERT_H

/*
 * media_convert -- decoded AVFrame to wire bytes, inside the isolated decoder process.
 * The frames come from hostile media; every size is taken from the frame itself.
 * Contract: spec/media_convert.md.
 */

#include <stddef.h>
#include <stdint.h>

#include <libavutil/frame.h>
#include <libswscale/swscale.h>

#define MCV_MAX_DIM      8192
#define MCV_MAX_CHANNELS 64
#define MCV_MAX_SAMPLES  (1 << 20)

/* Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may scribble on.
 * 0 when a dimension is out of 1..MCV_MAX_DIM. */
size_t mcv_video_bytes(int w, int h);

/* Writes `f` scaled to w x h as tightly packed BGRA at the start of `dst` (mcv_video_bytes(w,h)
 * bytes). *sws is the cached converter, owned by the caller (sws_freeContext). 0 or -1. */
int mcv_video(struct SwsContext **sws, const AVFrame *f, uint8_t *dst, int w, int h);

/* Bytes of interleaved S16LE for `samples` x `channels`; 0 when out of range. */
size_t mcv_pcm_bytes(int samples, int channels);

/* Fills mcv_pcm_bytes(f->nb_samples, channels) bytes. Channels the frame lacks, and sample
 * formats this module does not know, are silence. */
void mcv_audio(const AVFrame *f, uint8_t *dst, int channels);

#endif
