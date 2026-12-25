#ifndef FREEDOM_MSE_PLAYER_H
#define FREEDOM_MSE_PLAYER_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * mse_player -- plays what a trusted page appended to its SourceBuffers (spec/mse.md). One hub per
 * page. Trusted side: it stores opaque segments, hands them to isolated decoder processes
 * (media_decoder_spawn), keeps the media clock, owes the window the picture due now and paces the
 * sound. Every function is thread-safe; requests come one at a time (a page has one operation in
 * flight) while the window paints.
 */

#include <stddef.h>
#include <stdint.h>

#include "mse_wire.h"

typedef struct msp_hub msp_hub;

/* audio = 0: no sound is ever produced (headless). One reference. NULL on OOM. */
msp_hub *msp_new(int audio);
msp_hub *msp_ref(msp_hub *h);
/* Ends playback for good: no decoder, sound or thread outlives the call and every later request is
 * refused. The window calls it when the page goes away, while the page's worker may still be
 * finishing an operation. NULL-safe. */
void msp_stop(msp_hub *h);
/* Drops a reference; the last one stops and frees. NULL-safe. */
void msp_unref(msp_hub *h);

/* Answers one worker request. Always fills rep. */
void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep);

/* Moves every player to now: 1 when some element has a new picture to paint. */
int msp_advance(msp_hub *h);
/* Milliseconds until msp_advance is worth calling again; -1 = nothing is playing. */
int msp_next_ms(msp_hub *h);

/* The picture of the element with this node handle, locked until msp_unlock_frame; NULL (nothing
 * locked) when it has none. ARGB32, w * 4 bytes per row. */
const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px);
void msp_unlock_frame(msp_hub *h);
/* The size of that picture: 1 and *w, *h_px, or 0. */
int msp_video_size(msp_hub *h, int node, int *w, int *h_px);
/* What the browser's own controls show of an element; known = the page plays it here, playing = it
 * does so now or waits for data to go on. Seconds; total 0 = unknown. */
typedef struct msp_state { int known, playing, volume; /* per mille, 0 when muted */ double pos_s, total_s; } msp_state;
msp_state msp_get_state(msp_hub *h, int node);
/* Advances whenever an answer of msp_video_size may have changed. */
unsigned msp_size_serial(msp_hub *h);

#endif /* FREEDOM_MSE_PLAYER_H */
