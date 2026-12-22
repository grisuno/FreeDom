#ifndef FREEDOM_EXT_INJECT_H
#define FREEDOM_EXT_INJECT_H
/*
 * ext_inject (xj_) -- gathers the answers of one scripting.executeScript from every window it
 * was sent to (spec/ext_inject.md). Pure: no I/O.
 */
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <stddef.h>
#include <stdint.h>

#define XJ_MAX_OPEN    64u    /* injections waiting, whole window */
#define XJ_MAX_TARGETS 65u    /* a tab and its frames */
#define XJ_MAX_BYTES   ((size_t)32u << 20)   /* results held for one injection */
#define XJ_MAX_ID      9007199254740991ull
#define XJ_BG          0u     /* the caller is the extension's background */

typedef struct xj_table xj_table;

/* A finished injection: data (malloc'd) is "b\t<call>\t[...]" or "B\t<call>\t\"message\"", for
 * window `caller` (XJ_BG: the background of ext). */
typedef struct xj_done {
    uint32_t caller;
    uint16_t ext;
    char    *data;
    size_t   len;
} xj_done;

xj_table *xj_new(void);
void xj_free(xj_table *t);

/* Opens an injection into n windows (uids nonzero; frames[i] is the frameId reported for each).
 * Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */
uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids,
                 const uint32_t *frames, size_t n);

/* 1 when d is a well-formed answer "I\t<id>\t<0|1><json>": *id and *body (the flag included). */
int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);

/* Window uid answers for ext. 1: that was the last one, *out is filled. 0: others are awaited.
 * -1: dropped (unknown id, not a target, another extension, already answered). */
int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);

/* Window uid cannot answer injection id (id 0: any, the window is gone; what it asked is
 * forgotten too). Fills up to cap finished injections; returns how many. cap >= XJ_MAX_OPEN. */
size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);

/* The background of ext is gone: what it asked is forgotten. */
void xj_bg_gone(xj_table *t, uint16_t ext);

size_t xj_live(const xj_table *t);
void xj_done_free(xj_done *d);

#endif
