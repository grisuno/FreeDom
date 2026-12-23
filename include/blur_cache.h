#ifndef FREEDOM_BLUR_CACHE_H
#define FREEDOM_BLUR_CACHE_H

#ifdef __cplusplus
#error "Freedom is pure C11"
#endif

#include <stddef.h>

/* blur_cache (bbc_) -- blurred ARGB rectangles retained across frames (spec/blur_cache.md).
 * Pure: no I/O, no Cairo, no global state. One owner, one idempotent destructor. */

typedef struct bbc_cache bbc_cache;

/* Holds at most byte_budget bytes (each entry keeps its input and its output) in max_entries.
 * NULL when either bound is 0 or on allocation failure. */
bbc_cache *bbc_new(size_t byte_budget, size_t max_entries);
void bbc_free(bbc_cache *c);   /* NULL-safe */

/* Blurs the w x h premultiplied ARGB32 rectangle px in place, or writes what the same pixels gave
 * before: a hit compares every input pixel. c NULL blurs without retaining. Returns 1 when blurred,
 * 0 when sigma <= 0, -1 (px untouched) on invalid arguments, out of memory or over BB_MAX_PIXELS. */
int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma);

size_t bbc_bytes(const bbc_cache *c);
size_t bbc_hits(const bbc_cache *c);

#endif
