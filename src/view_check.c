/* view_check -- see include/view_check.h and spec/ipc_codec.md. */
#include "view_check.h"

#include <stdlib.h>

static int bound(int id, size_t n) { return (id >= 0 && (size_t)id < n) ? id : -1; }

/* 1 when following the parent of every record ends. up(v, i) is in [-1, n). */
static int forest(const pv_view *v, size_t n, int (*up)(const pv_view *, size_t)) {
    if (n == 0) return 1;
    size_t *seen = (size_t *)calloc(n, sizeof *seen);   /* 1 + the walk that first reached it */
    int ok = seen != NULL;
    for (size_t i = 0; ok && i < n; ++i) {
        for (size_t at = i; seen[at] == 0;) {
            seen[at] = i + 1;
            int p = up(v, at);
            if (p < 0) break;
            at = (size_t)p;
            if (seen[at] == i + 1) ok = 0;              /* back on this same walk */
            if (!ok) break;
        }
    }
    free(seen);
    return ok;
}

static int box_up(const pv_view *v, size_t i) { return v->boxes[i].parent_id; }
static int cont_up(const pv_view *v, size_t i) { return v->conts[i].parent_id; }

int vck_links(pv_view *v) {
    if (v == NULL) return -1;
    size_t nb = v->nbox, nc = v->ncont;
    for (size_t i = 0; i < nb; ++i) v->boxes[i].parent_id = bound(v->boxes[i].parent_id, nb);
    for (size_t i = 0; i < nc; ++i) {
        pv_cont_def *c = &v->conts[i];
        c->parent_id = bound(c->parent_id, nc);
        if (c->parent_id < 0) c->parent_item = -1;
        c->box_id = bound(c->box_id, nb);
        if (c->outer_box >= 2 && (size_t)(c->outer_box - 2) >= nb) c->outer_box = 0;
    }
    for (size_t i = 0; i < v->count; ++i) {
        pv_run *r = &v->runs[i];
        r->block_id = bound(r->block_id, nb);
        r->own_box_id = bound(r->own_box_id, nb);
        r->cont_box_id = bound(r->cont_box_id, nb);
        r->float_box = bound(r->float_box, nb);
        r->float_obox = bound(r->float_obox, nb);
        r->cont_id = bound(r->cont_id, nc);
    }
    return forest(v, nb, box_up) && forest(v, nc, cont_up) ? 0 : -1;
}
