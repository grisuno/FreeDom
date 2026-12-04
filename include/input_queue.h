/*
 * input_queue (iq_) -- the page's pending input events, oldest first, coalesced.
 * Contract: spec/input_queue.md. Pure: no threads, no I/O.
 */
#ifndef FREEDOM_INPUT_QUEUE_H
#define FREEDOM_INPUT_QUEUE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>

#define IQ_MAX       256u
#define IQ_MAX_BYTES ((size_t)16u * 1024u * 1024u)

typedef enum iq_kind { IQ_MOUSE = 0, IQ_EVENT, IQ_CLICK, IQ_SUBMIT, IQ_MESSAGE } iq_kind;

typedef struct iq_item {
    iq_kind  kind;
    int      node;
    char     type[32];      /* DOM event type (IQ_MOUSE / IQ_EVENT) */
    int      x, y, button;
    char     key[32];
    int      key_code;
    char    *value;         /* owned: a control's text, or a message's bytes; NULL = none */
    size_t   value_len;
    int      msg_id, msg_kind, msg_code;
    /* What the window does once the page has not cancelled it. */
    char    *href;          /* owned: the link under a click */
    int      submit_node;   /* the submit control a click stands for, -1 = none */
    unsigned sym;           /* the key to act on */
} iq_item;

typedef struct iq_queue {
    iq_item *v;             /* IQ_MAX slots, allocated by the first push */
    size_t   head, n, bytes;
} iq_queue;

void iq_item_init(iq_item *it, iq_kind kind, int node);
void iq_item_free(iq_item *it);

/* Takes it (strings included, whatever the result). 0 queued or coalesced, -1 refused. */
int  iq_push(iq_queue *q, iq_item *it);
/* Moves the oldest item to *out. 1, or 0 when empty. */
int  iq_pop(iq_queue *q, iq_item *out);
/* 1 while an event carrying text of `node` is still to be delivered. */
int  iq_has_text(const iq_queue *q, int node);
/* Takes the window's action off the oldest queued key that still has one: its sym, or 0. */
unsigned iq_take_key(iq_queue *q);
void iq_clear(iq_queue *q);   /* frees everything */

#endif /* FREEDOM_INPUT_QUEUE_H */
