/*
 * msg_port -- pure cross-window MessagePort registry (spec/msg_port.md).
 * No I/O, no allocation, no global state.
 */
#include "msg_port.h"

#include <string.h>

void mp_init(mp_table *t) {
    if (t != NULL) memset(t, 0, sizeof *t);
}

static mp_chan *find(mp_table *t, uint64_t gid) {
    for (size_t i = 0; i < MP_MAX_CHANNELS; ++i)
        if (t->c[i].gid == gid) return &t->c[i];
    return NULL;
}

static int ok_ref(uint64_t gid, int side) {
    return gid != 0 && gid <= MP_GID_MAX && (side == 0 || side == 1);
}

int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side) {
    if (t == NULL || from == 0 || to == 0 || from == to || !ok_ref(gid, side)) return -1;
    mp_chan *c = find(t, gid);
    if (c != NULL) {
        if (c->holder[side] != from) return -1;
        c->holder[side] = to;
        return 0;
    }
    c = find(t, 0);
    if (c == NULL) return -1;
    c->gid = gid;
    c->holder[side] = to;
    c->holder[1 - side] = from;
    return 0;
}

int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest) {
    if (t == NULL || dest == NULL || from == 0 || !ok_ref(gid, side)) return -1;
    mp_chan *c = find((mp_table *)t, gid);
    if (c == NULL || c->holder[side] != from) return -1;
    *dest = c->holder[1 - side];
    return 0;
}

void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side) {
    if (t == NULL || from == 0 || !ok_ref(gid, side)) return;
    mp_chan *c = find(t, gid);
    if (c != NULL && c->holder[side] == from) memset(c, 0, sizeof *c);
}

void mp_gone(mp_table *t, uint32_t uid) {
    if (t == NULL || uid == 0) return;
    for (size_t i = 0; i < MP_MAX_CHANNELS; ++i)
        if (t->c[i].gid != 0 && (t->c[i].holder[0] == uid || t->c[i].holder[1] == uid))
            memset(&t->c[i], 0, sizeof t->c[i]);
}

int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap) {
    if (n == 0) return 0;
    if (s == NULL || out == NULL) return -1;
    size_t k = 0, i = 0;
    while (i < n) {
        if (k >= cap) return -1;
        uint64_t g = 0;
        size_t d = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            if (d++ >= 16) return -1;                  /* 2^53 has 16 digits */
            g = g * 10u + (uint64_t)(s[i++] - '0');
        }
        if (d == 0 || i + 1 >= n || s[i] != ':') return -1;
        ++i;
        if (i >= n || (s[i] != '0' && s[i] != '1')) return -1;
        int side = s[i++] - '0';
        if (!ok_ref(g, side)) return -1;
        out[k].gid = g;
        out[k].side = side;
        ++k;
        if (i == n) break;
        if (s[i] != ',' || i + 1 == n) return -1;
        ++i;
    }
    return (int)k;
}
