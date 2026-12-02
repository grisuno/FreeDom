/*
 * popup_link -- pure opener/popup registry and cross-window routing (spec/popup_link.md).
 * No I/O, no allocation, no global state.
 */
#include "popup_link.h"

#include <stdio.h>
#include <string.h>

void pl_init(pl_table *t) {
    if (t != NULL) memset(t, 0, sizeof *t);
}

static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup) {
    if (t == NULL || popup == 0) return NULL;
    for (size_t i = 0; i < PL_MAX_LINKS; ++i)
        if (t->e[i].opener != 0 && t->e[i].popup == popup) return &t->e[i];
    return NULL;
}

static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token) {
    if (t == NULL || opener == 0 || token <= 0) return NULL;
    for (size_t i = 0; i < PL_MAX_LINKS; ++i)
        if (t->e[i].opener == opener && t->e[i].token == token) return &t->e[i];
    return NULL;
}

int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token) {
    if (t == NULL || opener_uid == 0 || popup_uid == 0 || opener_uid == popup_uid) return -1;
    if (token <= 0 || token > PL_MAX_TOKEN) return -1;
    if (find_popup(t, popup_uid) != NULL || find_token(t, opener_uid, token) != NULL) return -1;
    for (size_t i = 0; i < PL_MAX_LINKS; ++i) {
        if (t->e[i].opener != 0) continue;
        t->e[i].opener = opener_uid;
        t->e[i].popup = popup_uid;
        t->e[i].token = token;
        return 0;
    }
    return -1;
}

int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token) {
    const pl_link_entry *e = find_popup(t, popup_uid);
    if (e == NULL) return 0;
    if (opener_uid != NULL) *opener_uid = e->opener;
    if (token != NULL) *token = e->token;
    return 1;
}

uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token) {
    const pl_link_entry *e = find_token(t, opener_uid, token);
    return (e != NULL) ? e->popup : 0;
}

int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap) {
    if (dest_uid == NULL || rel == NULL || cap == 0 || id < 0) return -1;
    const pl_link_entry *e = (id == 0) ? find_popup(t, from_uid) : find_token(t, from_uid, id);
    if (e == NULL) return -1;
    int r = (id == 0) ? snprintf(rel, cap, "w%d", e->token) : snprintf(rel, cap, "o");
    if (r < 0 || (size_t)r >= cap) { rel[0] = '\0'; return -1; }
    *dest_uid = (id == 0) ? e->opener : e->popup;
    return 0;
}

size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap) {
    if (t == NULL || uid == 0) return 0;
    size_t k = 0;
    for (size_t i = 0; i < PL_MAX_LINKS; ++i) {
        pl_link_entry *e = &t->e[i];
        if (e->opener == 0 || (e->opener != uid && e->popup != uid)) continue;
        pl_note n;
        if (e->popup == uid) { n.dest = e->opener; n.id = e->token; }
        else                 { n.dest = e->popup;  n.id = 0; }
        if (out != NULL && k < cap) out[k++] = n;
        memset(e, 0, sizeof *e);
    }
    return k;
}
