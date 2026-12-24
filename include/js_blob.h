/*
 * js_blob -- Blob, File, FileList, FileReader, FormData and the files of <input type=file>
 * (spec/js_blob.md).
 *
 * A file the user picked stays with the trusted parent: the page's File holds an opaque name, and
 * its bytes cross only when something reads them, in bounded pieces, over the gated fetch.
 */
#ifndef FREEDOM_JS_BLOB_H
#define FREEDOM_JS_BLOB_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

#include "js_sandbox.h"

/* The address the worker asks the parent for a picked file's bytes: "freedom-file:TOKEN/OFFSET/LENGTH". */
#define JBL_SCHEME "freedom-file:"
/* Bytes of one piece. */
#define JBL_PIECE_JS 8388608            /* the same number, as script text */
#define JBL_PIECE    ((size_t)JBL_PIECE_JS)

/* Before the shims that build on Blob (js_dom_ext). 0 or -1. */
int jbl_install(js_context *ctx);
/* After js_reflect: the members of <input type=file> and the form's files. 0 or -1. */
int jbl_install_input(js_context *ctx);

#endif
