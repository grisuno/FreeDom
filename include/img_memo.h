#ifndef FREEDOM_IMG_MEMO_H
#define FREEDOM_IMG_MEMO_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page
 * (spec/img_memo.md). Pure: values are opaque, freed through the cache's callback.
 */

#include <stddef.h>

#define IMC_KEY_MAX 8192u

typedef void (*imc_free_fn)(void *value);
typedef struct imc_cache imc_cache;

/* NULL on allocation failure or a zero bound. */
imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn);
void       imc_free(imc_cache *c);
void       imc_clear(imc_cache *c);

/* The value stored under key (borrowed; refreshed as most recent) with its size, or NULL. */
void *imc_get(imc_cache *c, const char *key, int *w, int *h);

/* Takes ownership of value. 0 stored; -1 refused (value freed). */
int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes);

size_t imc_count(const imc_cache *c);
size_t imc_bytes(const imc_cache *c);

#endif /* FREEDOM_IMG_MEMO_H */
