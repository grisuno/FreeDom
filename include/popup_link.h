#ifndef FREEDOM_POPUP_LINK_H
#define FREEDOM_POPUP_LINK_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * popup_link -- pure registry of script-opened windows (opener <-> popup) and the routing
 * decision for cross-window postMessage. Each window is its own confined worker; the parent
 * mediates. See spec/popup_link.md.
 */

#define PL_MAX_LINKS 32
#define PL_MAX_TOKEN 65535
#define PL_REL_MAX   8      /* "w65535" + NUL */

typedef struct pl_link_entry {
    uint32_t opener;   /* 0 = unused slot */
    uint32_t popup;
    int      token;
} pl_link_entry;

typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS]; } pl_table;

/* One notification produced when a tab goes away: deliver WIN_CLOSED(id) to dest. */
typedef struct pl_note { uint32_t dest; int id; } pl_note;

void pl_init(pl_table *t);

/* Records that opener_uid opened popup_uid as `token`. 0 / -1 (zero uid, opener == popup, token out
 * of 1..PL_MAX_TOKEN, popup already has an opener, (opener, token) already used, full table). */
int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);

/* 1 and the opener/token when popup_uid has a live opener; 0 otherwise. Outputs may be NULL. */
int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);

/* The popup opener_uid opened as token, or 0. */
uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);

/* Routes a message from from_uid. id == 0: to its opener, rel "w<token>". id > 0: to its popup
 * `id`, rel "o". 0 and dest/rel written; -1 when there is no such link or the buffer is short. */
int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);

/* Tab uid is gone: removes every link it is part of and writes up to cap notifications (openers
 * learn their popup `token` closed; popups learn id 0, their opener is gone). Returns how many
 * were written; links beyond cap are removed all the same. */
size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);

#endif /* FREEDOM_POPUP_LINK_H */
