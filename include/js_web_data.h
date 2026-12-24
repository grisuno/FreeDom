/* The host scripts of src/shims, embedded by tools/gen_shims.c in the order the Makefile lists them. */
#ifndef FREEDOM_JS_WEB_DATA_H
#define FREEDOM_JS_WEB_DATA_H

#include <stddef.h>

typedef struct jwb_source {
    const char *name;
    const char *text;   /* NUL-terminated */
    size_t      len;
} jwb_source;

extern const jwb_source JWB_SOURCES[];
extern const size_t JWB_NSOURCES;

#endif
