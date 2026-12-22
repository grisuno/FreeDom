/* js_collection -- live HTMLCollection objects (spec/js_collection.md). */
#ifndef FREEDOM_JS_COLLECTION_H
#define FREEDOM_JS_COLLECTION_H

#include "js_sandbox.h"

/* Defines __liveColl(read), a collection over what read() returns now, and the members of
 * HTMLCollection.prototype. Requires `document` and the interface prototypes. 0 or -1. */
int jcl_install(js_context *ctx);

#endif
