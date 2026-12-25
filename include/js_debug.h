#ifndef FREEDOM_JS_DEBUG_H
#define FREEDOM_JS_DEBUG_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_debug -- stops the page's scripts for the user's tools (spec/debugger.md): dbg_core decides where, this
 * module asks the engine and writes what a stopped script shows. Only for a page the user loaded with the
 * debugger on; without it no statement is instrumented and no source is kept.
 */

#include <stddef.h>
#include "js_sandbox.h"

#define JDBG_MAX_SOURCES 2048
#define JDBG_MAX_BYTES   ((size_t)64u << 20)   /* of kept source, per page; past it a script is listed without text */

typedef struct js_debug js_debug;

/* A script stopped: state[0,n) says where ("<line>\t<file>\n", then the text the panel shows). Blocks until the
 * user decides and returns the command (dbg_core.h; malloc'd), or NULL to go on. */
typedef char *(*jdbg_pause_fn)(void *ctx, const char *state, size_t n);

/* Before any script of the page is compiled. NULL on failure. The context must outlive it. */
js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);
void      jdbg_free(js_debug *d);                 /* NULL-safe */

/* The breakpoints, as dbg_breaks_write writes them. 0, or -1 (unchanged). */
int       jdbg_set_breaks(js_debug *d, const char *text, size_t n);

/* Milliseconds the page has spent stopped: they are not the page's. */
unsigned long jdbg_paused_ms(const js_debug *d);

/* Puts __fbSources on the global for the REPL's shim to take: () = [{name,line,chars}], (i) = the text or null,
 * (i, true) = an object with the lines a statement begins on. */
int       jdbg_expose(js_debug *d);

#endif /* FREEDOM_JS_DEBUG_H */
