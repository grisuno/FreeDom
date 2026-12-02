/*
 * pv_canvas -- the canvas bitmaps a view carries (spec/js_canvas.md 4). Split out of
 * page_view.c (anti-monolith clause); contract in include/page_view.h.
 */
#include "page_view.h"

#include <stdlib.h>
#include <string.h>

#include "freedom_config.h"

pv_status pv_canvas_add(pv_view *v, int32_t node, uint32_t w, uint32_t h, const uint8_t *argb) {
    if (v == NULL || argb == NULL) return PV_ERR_NULL_ARG;
    if (node < 0 || w == 0 || h == 0 || (uint64_t)w * h > (uint64_t)FC_CANVAS_MAX_PIXELS)
        return PV_ERR_INTERNAL;
    if (pv_canvas_find(v, node) != NULL) return PV_ERR_INTERNAL;
    size_t bytes = (size_t)w * (size_t)h * 4u;
    if (bytes > FC_CANVAS_VIEW_BYTES || v->canv_bytes > FC_CANVAS_VIEW_BYTES - bytes)
        return PV_ERR_INTERNAL;
    if (v->ncanv >= FC_CANVAS_MAX_LIVE) return PV_ERR_INTERNAL;
    pv_canvas *grown = (pv_canvas *)realloc(v->canv, (v->ncanv + 1) * sizeof *grown);
    if (grown == NULL) return PV_ERR_OOM;
    v->canv = grown;
    uint8_t *d = (uint8_t *)malloc(bytes);
    if (d == NULL) return PV_ERR_OOM;
    memcpy(d, argb, bytes);
    pv_canvas *c = &v->canv[v->ncanv++];
    c->node = node;
    c->w = w;
    c->h = h;
    c->stride = w * 4u;
    c->data = d;
    v->canv_bytes += bytes;
    return PV_OK;
}

const pv_canvas *pv_canvas_find(const pv_view *v, int32_t node) {
    for (size_t i = 0; v != NULL && i < v->ncanv; ++i)
        if (v->canv[i].node == node) return &v->canv[i];
    return NULL;
}

size_t pv_canvas_count(const pv_view *v) { return v != NULL ? v->ncanv : 0; }

const pv_canvas *pv_canvas_at(const pv_view *v, size_t i) {
    return (v != NULL && i < v->ncanv) ? &v->canv[i] : NULL;
}

void pv_canvas_clear(pv_view *v) {
    if (v == NULL) return;
    for (size_t i = 0; i < v->ncanv; ++i) free(v->canv[i].data);
    free(v->canv);
    v->canv = NULL;
    v->ncanv = 0;
    v->canv_bytes = 0;
}

int32_t pv_canvas_src_node(const char *src) {
    if (src == NULL || strncmp(src, PV_CANVAS_SCHEME, sizeof PV_CANVAS_SCHEME - 1) != 0) return -1;
    const char *p = src + sizeof PV_CANVAS_SCHEME - 1;
    if (*p == '\0') return -1;
    int64_t n = 0;
    for (; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') return -1;
        n = n * 10 + (*p - '0');
        if (n > INT32_MAX) return -1;
    }
    return (int32_t)n;
}
