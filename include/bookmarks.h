#ifndef FREEDOM_BOOKMARKS_H
#define FREEDOM_BOOKMARKS_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * bookmarks (bm_) -- the user's bookmarks: an ordered tree of folders and links. Pure: no I/O, no
 * clock. Titles come from remote content and imported files: they are cleaned on entry, and only
 * https:, http: and file: addresses are representable. Contract: spec/bookmarks.md.
 */

#include <stddef.h>
#include <stdint.h>

#define BM_MAX_NODES 50000u    /* folders and links, the root apart */
#define BM_MAX_DEPTH 32        /* folders inside folders */
#define BM_MAX_URL   8192u     /* bytes, NUL included */
#define BM_MAX_TITLE 512u      /* bytes, NUL included */
#define BM_MAX_TEXT  ((size_t)48u * 1024u * 1024u)   /* of the codec */

typedef uint32_t bm_id;        /* stable until the node is removed */
#define BM_NONE 0u
#define BM_ROOT 1u

typedef enum bm_status {
    BM_OK = 0,
    BM_ERR_ARG,                /* NULL, or an id that is not there or not of the right kind */
    BM_ERR_URL,                /* not representable */
    BM_ERR_FULL,               /* BM_MAX_NODES */
    BM_ERR_DEPTH,              /* BM_MAX_DEPTH, or a folder into itself */
    BM_ERR_FORMAT,
    BM_ERR_OOM
} bm_status;

/* What a node holds; strings are borrowed until the node changes. */
typedef struct bm_info {
    bm_id       parent;
    int         folder;
    const char *title;         /* never NULL */
    const char *url;           /* NULL for a folder */
    int64_t     added;         /* seconds since the epoch, 0 unknown */
} bm_info;

typedef struct bm_tree bm_tree;

bm_tree *bm_new(void);
void     bm_free(bm_tree *t);
bm_tree *bm_clone(const bm_tree *t);   /* the same ids; NULL on failure */

int bm_url_ok(const char *url);

/* Links and folders, the root apart. Either may be NULL. */
void bm_count(const bm_tree *t, size_t *links, size_t *folders);

/* 0 and *out, or -1 when id is not there. */
int bm_get(const bm_tree *t, bm_id id, bm_info *out);

/* The children of a folder, in order; BM_NONE at the end. */
bm_id bm_first(const bm_tree *t, bm_id folder);
bm_id bm_next(const bm_tree *t, bm_id id);
bm_id bm_prev(const bm_tree *t, bm_id id);

/* Appends to a folder. url NULL makes a folder. *out may be NULL. */
bm_status bm_add(bm_tree *t, bm_id folder, const char *title, const char *url, int64_t added, bm_id *out);

/* New title and, for a link, address (NULL keeps it). On failure nothing changed. */
bm_status bm_set(bm_tree *t, bm_id id, const char *title, const char *url);

/* Removes a node and what is under it. */
bm_status bm_remove(bm_tree *t, bm_id id);

/* Puts id in folder, before a child of it (BM_NONE: at the end). */
bm_status bm_move(bm_tree *t, bm_id id, bm_id folder, bm_id before);

/* Folders first, then by title, ASCII case-insensitive; equal titles keep their order. */
bm_status bm_sort(bm_tree *t, bm_id folder);

/* A link with exactly this address, or BM_NONE. */
bm_id bm_find_url(const bm_tree *t, const char *url);

/* Links whose title or address holds every word of query (ASCII case-insensitive), in tree order,
 * at most cap. Returns how many. An empty query finds nothing. */
size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap);

typedef struct bm_merged { size_t links, folders, dups; } bm_merged;

/* Adds what src holds to a folder of dst: folders of one name become one, a link already in its
 * folder is not repeated. All or nothing. */
bm_status bm_merge(bm_tree *dst, bm_id folder, const bm_tree *src, bm_merged *what);

/* The codec of the sealed file. bm_format: owned, NUL-terminated, NULL on failure. bm_parse: a
 * line it does not know is skipped; NULL and *st on a foreign header, a text over the cap or OOM. */
char    *bm_format(const bm_tree *t, size_t *len);
bm_tree *bm_parse(const char *text, size_t len, bm_status *st);

#endif /* FREEDOM_BOOKMARKS_H */
