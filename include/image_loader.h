/*
 * image_loader (il_) -- fetches and decodes a page's images without the window waiting.
 * Contract: spec/page_load.md. One loader per page; decoding happens in its own confined worker.
 */
#ifndef FREEDOM_IMAGE_LOADER_H
#define FREEDOM_IMAGE_LOADER_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>
#include <stdint.h>

#include "tab.h"

#define IL_MAX_PENDING 1024u

typedef struct il_loader il_loader;

/* Delivered as one pointer written to the loader's fd; the reader frees it (il_result_free). */
typedef struct il_result {
    uint64_t  uid;        /* il_uid of the loader that asked */
    char     *href;       /* exactly as requested */
    tab_image pixels;     /* data == NULL: not fetched or not decodable */
} il_result;

/* fetch (policy-gated) answers every non-data: href; free_ctx releases its ctx when the last thread
 * ends. write_fd is borrowed. NULL on OOM (fetch_ctx is then released). */
il_loader *il_new(tab_fetch_fn fetch, void *fetch_ctx, void (*free_ctx)(void *), int write_fd);

/* Queues href; its bytes come from data, a data: URL, when given (spec/data_refs.md). 0 on success, -1 refused (cap, OOM, no thread). It is
 * fetched in the name of the calling thread's rqm_ask (an iframe's image is not the page's). Never blocks on network or decode. */
int      il_request(il_loader *l, const char *href, const char *data);
uint64_t il_uid(const il_loader *l);

/* Drops what is queued and lets go: never waits for a transfer or a decode. */
void il_close(il_loader *l);
void il_result_free(il_result *r);

#endif /* FREEDOM_IMAGE_LOADER_H */
