/*
 * input_queue -- see include/input_queue.h and spec/input_queue.md.
 */
#include "input_queue.h"

#include <stdlib.h>
#include <string.h>

void iq_item_init(iq_item *it, iq_kind kind, int node) {
    memset(it, 0, sizeof *it);
    it->kind = kind;
    it->node = node;
    it->submit_node = -1;
}

void iq_item_free(iq_item *it) {
    if (it == NULL) return;
    free(it->value);
    free(it->href);
    it->value = it->href = NULL;
    it->value_len = 0;
}

static iq_item *at(const iq_queue *q, size_t i) { return &q->v[(q->head + i) % IQ_MAX]; }

/* Events a browser also merges: only the latest position matters. */
static int is_motion(const iq_item *it) {
    return (it->kind == IQ_MOUSE && (strcmp(it->type, "wheel") == 0 || strcmp(it->type, "mousemove") == 0
                                     || strcmp(it->type, IQ_T_MOVE) == 0))
        || (it->kind == IQ_EVENT && strcmp(it->type, "scroll") == 0);
}

static int is_type(const iq_item *it, const char *type) {
    return it->kind == IQ_MOUSE && strcmp(it->type, type) == 0;
}

static void drop_tail(iq_queue *q) {
    iq_item *t = at(q, q->n - 1);
    q->bytes -= t->value_len;
    iq_item_free(t);
    q->n--;
}

/* 1 when `it` was absorbed by what is already queued. */
static int coalesce(iq_queue *q, const iq_item *it) {
    if (q->n == 0) return 0;
    const iq_item *t = at(q, q->n - 1);
    if (((is_type(it, "mouseout") && is_type(t, "mouseover")) || (is_type(it, IQ_T_OUT) && is_type(t, IQ_T_OVER)))
        && t->node == it->node) {
        drop_tail(q);                 /* the page never saw the pointer enter: nor does it leave */
        return 1;
    }
    if (!is_motion(it)) return 0;
    for (size_t i = q->n; i-- > 0 && is_motion(at(q, i));) {   /* only past other motion: order holds */
        iq_item *m = at(q, i);
        if (m->kind != it->kind || m->node != it->node || strcmp(m->type, it->type) != 0) continue;
        m->x = it->x;
        m->y = it->y;
        return 1;
    }
    return 0;
}

int iq_push(iq_queue *q, iq_item *it) {
    if (q == NULL || it == NULL) { iq_item_free(it); return -1; }
    if (q->held && it->kind == IQ_CLICK) {
        if (q->nkept == IQ_KEPT_MAX) {           /* full: the oldest go first, order holds */
            q->held = 0;
            for (size_t i = 0; i < q->nkept; ++i) (void)iq_push(q, &q->kept[i]);
            q->nkept = 0;
            q->held = 1;
        }
        q->kept[q->nkept++] = *it;
        it->value = it->href = NULL;
        it->value_len = 0;
        return 0;
    }
    if (coalesce(q, it)) { iq_item_free(it); return 0; }
    if (q->v == NULL) q->v = (iq_item *)calloc(IQ_MAX, sizeof *q->v);
    if (q->v == NULL || q->n >= IQ_MAX || it->value_len > IQ_MAX_BYTES - q->bytes) {
        iq_item_free(it);
        return -1;
    }
    *at(q, q->n) = *it;
    q->n++;
    q->bytes += it->value_len;
    it->value = it->href = NULL;
    it->value_len = 0;
    return 0;
}

int iq_pop(iq_queue *q, iq_item *out) {
    if (q == NULL || out == NULL || q->n == 0) return 0;
    *out = *at(q, 0);
    memset(at(q, 0), 0, sizeof *out);
    q->head = (q->head + 1) % IQ_MAX;
    q->n--;
    q->bytes -= out->value_len;
    return 1;
}

int iq_has_text(const iq_queue *q, int node) {
    for (size_t i = 0; q != NULL && i < q->n; ++i)
        if (at(q, i)->kind == IQ_EVENT && at(q, i)->node == node && at(q, i)->value != NULL) return 1;
    return 0;
}

unsigned iq_take_key(iq_queue *q) {
    for (size_t i = 0; q != NULL && i < q->n; ++i) {
        unsigned sym = at(q, i)->sym;
        if (sym == 0) continue;
        at(q, i)->sym = 0;
        return sym;
    }
    return 0;
}

void iq_hold(iq_queue *q) {
    if (q != NULL) q->held = 1;
}

int iq_release(iq_queue *q, iq_item *up) {
    if (q == NULL) { iq_item_free(up); return -1; }
    q->held = 0;
    int rc = (up != NULL) ? iq_push(q, up) : 0;
    for (size_t i = 0; i < q->nkept; ++i)
        if (iq_push(q, &q->kept[i]) != 0) rc = -1;
    q->nkept = 0;
    return rc;
}

void iq_clear(iq_queue *q) {
    if (q == NULL) return;
    for (size_t i = 0; i < q->nkept; ++i) iq_item_free(&q->kept[i]);
    for (size_t i = 0; i < q->n; ++i) iq_item_free(at(q, i));
    free(q->v);
    memset(q, 0, sizeof *q);
}
