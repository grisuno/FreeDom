/*
 * img_memo -- bounded LRU of decoded images by URL (spec/img_memo.md). See include/img_memo.h.
 */
#define _POSIX_C_SOURCE 200809L
#include "img_memo.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct imc_entry {
    char    *key;
    void    *value;
    int      w, h;
    size_t   bytes;
    uint64_t used;
} imc_entry;

struct imc_cache {
    imc_entry  *e;
    size_t      n, max_n, bytes, max_bytes;
    uint64_t    clock;
    imc_free_fn free_fn;
};

imc_cache *imc_new(size_t max_entries, size_t max_bytes, imc_free_fn free_fn) {
    if (max_entries == 0 || max_bytes == 0 || free_fn == NULL) return NULL;
    imc_cache *c = (imc_cache *)calloc(1, sizeof *c);
    if (c == NULL) return NULL;
    c->e = (imc_entry *)calloc(max_entries, sizeof *c->e);
    if (c->e == NULL) { free(c); return NULL; }
    c->max_n = max_entries;
    c->max_bytes = max_bytes;
    c->free_fn = free_fn;
    return c;
}

static void drop(imc_cache *c, size_t i) {
    c->free_fn(c->e[i].value);
    free(c->e[i].key);
    c->bytes -= c->e[i].bytes;
    c->e[i] = c->e[--c->n];
    memset(&c->e[c->n], 0, sizeof c->e[c->n]);
}

void imc_clear(imc_cache *c) {
    if (c == NULL) return;
    while (c->n > 0) drop(c, c->n - 1);
}

void imc_free(imc_cache *c) {
    if (c == NULL) return;
    imc_clear(c);
    free(c->e);
    free(c);
}

static long find(const imc_cache *c, const char *key) {
    for (size_t i = 0; i < c->n; ++i)
        if (strcmp(c->e[i].key, key) == 0) return (long)i;
    return -1;
}

void *imc_get(imc_cache *c, const char *key, int *w, int *h) {
    if (c == NULL || key == NULL) return NULL;
    long i = find(c, key);
    if (i < 0) return NULL;
    c->e[i].used = ++c->clock;
    if (w != NULL) *w = c->e[i].w;
    if (h != NULL) *h = c->e[i].h;
    return c->e[i].value;
}

static void evict_lru(imc_cache *c) {
    size_t lo = 0;
    for (size_t i = 1; i < c->n; ++i)
        if (c->e[i].used < c->e[lo].used) lo = i;
    drop(c, lo);
}

int imc_put(imc_cache *c, const char *key, void *value, int w, int h, size_t bytes) {
    if (c == NULL || value == NULL) return -1;
    size_t kl = (key != NULL) ? strnlen(key, IMC_KEY_MAX + 1) : 0;
    if (kl == 0 || kl > IMC_KEY_MAX || bytes > c->max_bytes) { c->free_fn(value); return -1; }
    long old = find(c, key);
    if (old >= 0) drop(c, (size_t)old);
    while (c->n > 0 && (c->n >= c->max_n || c->bytes > c->max_bytes - bytes)) evict_lru(c);
    char *k = (char *)malloc(kl + 1);
    if (k == NULL) { c->free_fn(value); return -1; }
    memcpy(k, key, kl + 1);
    imc_entry *e = &c->e[c->n++];
    e->key = k;
    e->value = value;
    e->w = w;
    e->h = h;
    e->bytes = bytes;
    e->used = ++c->clock;
    c->bytes += bytes;
    return 0;
}

size_t imc_count(const imc_cache *c) { return c != NULL ? c->n : 0; }
size_t imc_bytes(const imc_cache *c) { return c != NULL ? c->bytes : 0; }
