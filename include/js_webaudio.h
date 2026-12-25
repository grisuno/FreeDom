#ifndef FREEDOM_JS_WEBAUDIO_H
#define FREEDOM_JS_WEBAUDIO_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_webaudio -- the Web Audio surface of a trusted page (spec/web_audio.md): src/shims/web_audio.js
 * over the engine (web_audio.h), whose contexts live here, in the confined worker. What is heard goes
 * to the parent as bounded PCM requests; what is decoded comes back from its isolated decoder.
 */

#include "js_dom.h"
#include "js_mse.h"
#include "media_pcm.h"

#define JAU_MAX_CONTEXTS 32

/* The media bytes to samples: 0 with out filled, or -1. */
typedef int (*jau_decode_fn)(void *ctx, const uint8_t *bytes, size_t len, mpc_set *out);

/* The page's contexts. Outlives the JS context. */
typedef struct jau_state jau_state;
jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx);
void jau_state_free(jau_state *s);

/* Call before jn_seal. */
jd_status jau_install(js_context *ctx, jau_state *s);

#endif /* FREEDOM_JS_WEBAUDIO_H */
