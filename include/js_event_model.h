/* js_event_model -- the DOM event interfaces (spec/js_event_model.md). */
#ifndef FREEDOM_JS_EVENT_MODEL_H
#define FREEDOM_JS_EVENT_MODEL_H

#include "js_sandbox.h"

/* Defines Event and its subclasses, document-independent, and the host's side of them:
 * __mkEvent, __hostEvent, __evState, __evSet, __mkLegacyEvent. Runs before every other DOM
 * shim. 0 or -1. */
int jev_install(js_context *ctx);

#endif
