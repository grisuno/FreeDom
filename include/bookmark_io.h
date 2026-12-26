#ifndef FREEDOM_BOOKMARK_IO_H
#define FREEDOM_BOOKMARK_IO_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * bookmark_io (bio_) -- reads the bookmark files of other browsers and writes the one they all
 * import. Pure: bytes in, tree out. The file is hostile input: linear time, bounded before it
 * allocates. Contract: spec/bookmarks.md 3.
 */

#include <stddef.h>

#include "bookmarks.h"

#define BIO_MAX_FILE ((size_t)64u * 1024u * 1024u)   /* an HTML export carries every icon */

typedef enum bio_format {
    BIO_UNKNOWN = 0,
    BIO_NETSCAPE,       /* the HTML every browser exports */
    BIO_FIREFOX,        /* Firefox's JSON backup, plain or mozLz4 */
    BIO_CHROMIUM        /* the Bookmarks file of a Chromium profile */
} bio_format;

typedef enum bio_status {
    BIO_OK = 0,
    BIO_ERR_ARG,
    BIO_ERR_FORMAT,     /* none of the known formats, or a damaged one */
    BIO_ERR_LARGE,      /* over BIO_MAX_FILE or BM_MAX_NODES */
    BIO_ERR_EMPTY,      /* a known format with no bookmark in it */
    BIO_ERR_OOM
} bio_status;

typedef struct bio_stats {
    bio_format format;
    size_t     skipped;   /* entries whose address is not representable */
} bio_stats;

/* Reads data into a new tree (*out, owned; NULL on failure). st may be NULL. */
bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st);

/* The tree as a Netscape bookmark file: owned, NUL-terminated; NULL on failure. */
char *bio_export_html(const bm_tree *t, size_t *len);

/* "Firefox", "Chromium"..., for a message; never NULL. */
const char *bio_format_name(bio_format f);

#endif /* FREEDOM_BOOKMARK_IO_H */
