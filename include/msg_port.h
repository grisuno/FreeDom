#ifndef FREEDOM_MSG_PORT_H
#define FREEDOM_MSG_PORT_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * msg_port -- pure registry of MessagePort ends transferred between windows (tabs or frames):
 * which window holds each end of a channel. A port is a capability: only its holder may use or
 * transfer it. See spec/msg_port.md.
 */

#define MP_MAX_CHANNELS 256
#define MP_MAX_PER_MSG  8
#define MP_GID_MAX      9007199254740991ULL   /* 2^53 - 1: an exact JS number */

typedef struct mp_chan {
    uint64_t gid;          /* 0 = free slot */
    uint32_t holder[2];
} mp_chan;

typedef struct mp_table { mp_chan c[MP_MAX_CHANNELS]; } mp_table;

typedef struct mp_ref { uint64_t gid; int side; } mp_ref;

void mp_init(mp_table *t);

/* End `side` of channel gid moves from window `from` to window `to` (registers a new channel whose
 * other end stays with `from`). 0 / -1 (fail-closed). */
int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side);

/* Window `from` sends through its end `side`: *dest is the holder of the other end. 0 / -1. */
int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest);

/* The holder of end `side` closes it: the channel is forgotten. No-op for a non-holder. */
void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side);

/* Window uid is gone: every channel with an end held by it is forgotten. */
void mp_gone(mp_table *t, uint32_t uid);

/* Parses "gid:side,gid:side" (n bytes, may be empty) into out. Returns the count, or -1 on any
 * byte outside the grammar, more than cap entries, a gid of 0 or above MP_GID_MAX, or a side
 * other than 0/1. */
int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap);

#endif /* FREEDOM_MSG_PORT_H */
