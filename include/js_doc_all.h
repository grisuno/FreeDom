/* js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md). */
#ifndef FREEDOM_JS_DOC_ALL_H
#define FREEDOM_JS_DOC_ALL_H

#include "js_sandbox.h"

/* Defines document.all over the page-visible wrappers. Requires `document` and the interface
 * prototypes (jrf_install). 0 or -1. */
int jda_install(js_context *ctx);

#endif
