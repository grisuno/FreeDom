/*
 * libFuzzer: the parent reads a view from a worker that was taken over (spec/ipc_codec.md).
 * Oracles: a refused stream leaves nothing; an accepted one has only links that exist and end, is
 * a fixed point of write + read, and becomes a document whose walks finish (libFuzzer's -timeout).
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "../src/tab_internal.h"
#include "box_tree.h"
#include "render_doc.h"
#include "view_check.h"

static int file_of(void) {
    int fd = memfd_create("view", MFD_CLOEXEC);
    if (fd < 0) abort();
    return fd;
}

static uint8_t *bytes_of(int fd, size_t *n) {
    off_t l = lseek(fd, 0, SEEK_END);
    if (l < 0) abort();
    uint8_t *b = malloc((size_t)l + 1);
    if (b == NULL || pread(fd, b, (size_t)l, 0) != l) abort();
    *n = (size_t)l;
    return b;
}

static void links_end(const pv_view *v) {
    for (size_t i = 0; i < v->nbox; ++i) {
        size_t hops = 0;
        for (int at = (int)i; at >= 0; at = v->boxes[at].parent_id)
            if ((size_t)at >= v->nbox || ++hops > v->nbox) abort();
    }
    for (size_t i = 0; i < v->ncont; ++i) {
        size_t hops = 0;
        for (int at = (int)i; at >= 0; at = v->conts[at].parent_id)
            if ((size_t)at >= v->ncont || ++hops > v->ncont) abort();
    }
    for (size_t i = 0; i < v->count; ++i)
        if (v->runs[i].block_id < -1 || v->runs[i].block_id >= (int)v->nbox || v->runs[i].cont_id >= (int)v->ncont) abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    int in = file_of(), one = file_of(), two = file_of();
    pv_view *v = NULL, *again = NULL;
    if (size > 0 && write(in, data, size) != (ssize_t)size) abort();
    (void)lseek(in, 0, SEEK_SET);
    if (read_view(in, &v) != 0) {
        if (v != NULL) abort();
    } else {
        links_end(v);
        if (write_view(one, v) != 0) abort();
        (void)lseek(one, 0, SEEK_SET);
        if (read_view(one, &again) != 0 || write_view(two, again) != 0) abort();
        size_t n = 0, m = 0;
        uint8_t *a = bytes_of(one, &n), *b = bytes_of(two, &m);
        if (n != m || memcmp(a, b, n) != 0) abort();
        free(a);
        free(b);
        rd_doc *doc = NULL;
        rdp_caps caps;
        memset(&caps, 1, sizeof caps);
        if (rd_build(v, caps, "https://a.example/", &doc) == RD_OK) rd_free(doc);
    }
    pv_free(v);
    pv_free(again);
    close(in);
    close(one);
    close(two);
    return 0;
}
