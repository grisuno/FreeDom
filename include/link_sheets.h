#ifndef FREEDOM_LINK_SHEETS_H
#define FREEDOM_LINK_SHEETS_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * link_sheets -- the <link> elements of a live page and the sheets they contribute
 * (spec/link_sheets.md). Pure: no network, no DOM, no JS.
 */

#include <stddef.h>
#include <stdint.h>

#define LKS_MAX 2048u           /* links tracked per page (discord.com: 311 preloads, then 275 sheets) */

typedef enum { LKS_NONE = 0, LKS_SHEET, LKS_PRELOAD_STYLE, LKS_PRELOAD_SCRIPT } lks_kind;
typedef enum { LKS_NEW = 0, LKS_PENDING, LKS_READY, LKS_FAILED } lks_state;

/* What a <link> with these attributes (NULL = absent) asks for. */
lks_kind lks_classify(const char *rel, const char *href, const char *as);

/* One connected link, in tree order. Strings are borrowed. */
typedef struct lks_item {
    uint32_t    node;
    lks_kind    kind;
    const char *url;            /* absolute */
    const char *media;          /* NULL = absent */
    int         disabled;
} lks_item;

typedef struct lks_entry {
    uint32_t  id;               /* never reused within a set */
    uint32_t  node;
    lks_kind  kind;
    lks_state state;
    char     *url;
    char     *media;            /* NULL = absent */
    int       disabled;
    char     *text;             /* READY sheets: the expanded CSS (may be "") */
    size_t    len;
    char     *src;              /* the author's own text, kept for script of the same origin; or NULL */
    size_t    src_len;
} lks_entry;

typedef struct lks_set lks_set;

lks_set *lks_new(void);
void     lks_free(lks_set *s);  /* NULL-safe */

/* Makes the set describe exactly items[0,n), in that order: an entry with the same node, url and
 * kind keeps its id, state and text; the others are dropped; the rest start LKS_NEW. Returns 1 when
 * the composed text may have changed, 0 when it cannot have, -1 on OOM / NULL (set untouched). */
int lks_sync(lks_set *s, const lks_item *items, size_t n);

/* The entries in tree order. The pointer is valid until the next lks_sync. */
size_t           lks_count(const lks_set *s);
const lks_entry *lks_at(const lks_set *s, size_t i);

/* Moves the first LKS_NEW entry to LKS_PENDING and returns it, or NULL. */
const lks_entry *lks_take_new(lks_set *s);

/* The reply of entry id: text[0,len) copied and READY, or FAILED when text is NULL. Returns 0, or
 * -1 when no such entry waits for one (a stale reply) or on OOM. */
int lks_deliver(lks_set *s, uint32_t id, const char *text, size_t len);

/* Keeps src[0,len) as the author's text of READY sheet id (NULL = forget it). 0, or -1. */
int lks_keep_source(lks_set *s, uint32_t id, const char *src, size_t len);

/* Script edited READY sheet id: text[0,len) is what it contributes from now on. 0, or -1. */
int lks_replace(lks_set *s, uint32_t id, const char *text, size_t len);

/* Nonzero iff e contributes text to the cascade. */
int lks_applies(const lks_entry *e);

#endif /* FREEDOM_LINK_SHEETS_H */
