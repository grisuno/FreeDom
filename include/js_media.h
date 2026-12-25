#ifndef FREEDOM_JS_MEDIA_H
#define FREEDOM_JS_MEDIA_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_media -- <video>/<audio> loading for a trusted page (spec/media_probe.md): the page's own
 * parent-gated fetch, container metadata, the HTML media events and a playback clock on timers.
 * The worker never decodes.
 */

#include <stddef.h>
#include <stdint.h>

#include "js_dom.h"
#include "media_frames.h"

/* Decoded frames of the media bytes (spec/media_frames.md), fetched from the trusted parent.
 * 0 with out filled (possibly empty) or -1; out is the callee's to init. */
typedef int (*jm_frames_fn)(void *ctx, const uint8_t *bytes, size_t len, mf_set *out);

/* Installs the media wiring; a page without fetch (untrusted) keeps the inert facade. frames may
 * be NULL (drawImage(video) then draws nothing). Call before jn_seal. */
jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx);

/* The page shows this <video>: it loads as its attributes say, even when no script ever touched it.
 * DOM_NODE_NONE: the page's <audio> elements, which no view shows. Idempotent per element; nothing on a page without jm_install. */
void jm_touch(js_context *ctx, dom_node_id node);

#endif /* FREEDOM_JS_MEDIA_H */
