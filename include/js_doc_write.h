#ifndef FREEDOM_JS_DOC_WRITE_H
#define FREEDOM_JS_DOC_WRITE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_doc_write -- document.write, writeln, open and close (spec/js_doc_write.md).
 */

#include "js_sandbox.h"

/* After jdx_install (it uses the dynamic-script loader), before jn_seal. 0, or -1. */
int jdw_install(js_context *jc);

#endif /* FREEDOM_JS_DOC_WRITE_H */
