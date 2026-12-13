/* js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md). */
#ifndef FREEDOM_JS_IDL_H
#define FREEDOM_JS_IDL_H

#include "js_sandbox.h"

/* Host helper for the shims, defined before them: __idlNew(interface, fields) builds an object whose
 * fields the interface's prototype answers. 0 or -1. */
int jid_install(js_context *ctx);

/* After every other shim: prototype accessors for the members the instances already carry, and the
 * window members that were missing. 0 or -1. */
int jid_finish(js_context *ctx);

#endif
