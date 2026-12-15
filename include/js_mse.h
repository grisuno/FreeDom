#ifndef FREEDOM_JS_MSE_H
#define FREEDOM_JS_MSE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_mse -- MediaSource / SourceBuffer for a trusted page (spec/mse.md): the appended bytes are cut
 * into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video>
 * whose source is a MediaSource through __mseAttach.
 */

#include "js_dom.h"
#include "mse_wire.h"

/* One request to the parent: 0 with rep filled, or -1 (no parent, or the pipe broke). */
typedef int (*jme_request_fn)(void *ctx, const mw_req *q, mw_rep *rep);

/* The page's partial segments, one parser per SourceBuffer. Outlives the JS context. */
typedef struct jme_state jme_state;
jme_state *jme_state_new(jme_request_fn fn, void *ctx);
void jme_state_free(jme_state *s);

/* Call before jm_install and jn_seal. */
jd_status jme_install(js_context *ctx, jme_state *s);

#endif /* FREEDOM_JS_MSE_H */
