#ifndef FREEDOM_JS_EVENT_TARGET_H
#define FREEDOM_JS_EVENT_TARGET_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_event_target -- EventTarget objects outside the document tree, AbortSignal and
 * AbortController (spec/js_event_target.md).
 */

#include "js_sandbox.h"

/* After jev_install, before the DOM shims (they route a receiver without a node here). 0, or -1. */
int jet_install(js_context *jc);

#endif /* FREEDOM_JS_EVENT_TARGET_H */
