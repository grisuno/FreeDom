/*
 * tab_wire -- the buffered pipe I/O and the length-prefixed text field of the tab protocol
 * (spec/ipc_codec.md). Both ends of the pipe use exactly this unit.
 */
#define _GNU_SOURCE

#include "tab_internal.h"

_Thread_local tab_iobuf tl_rbuf = { .fd = -1 };
_Thread_local tab_iobuf tl_wbuf = { .fd = -1 };

int tab_wflush(void) {
    int rc = 0;
    if (tl_wbuf.fd >= 0 && tl_wbuf.len > 0) rc = write_full(tl_wbuf.fd, tl_wbuf.buf, tl_wbuf.len);
    tl_wbuf.len = 0;
    return rc;
}

/* The buffered pipe I/O of the tab protocol. Every tab unit calls tab_read_full /
 * tab_write_full by name; only these wrappers reach util.h's raw read_full/write_full.
 * (A macro that renamed the raw calls further down the file used to do this, and
 * turned these wrappers into self-recursion as soon as it was visible above them.) */
int tab_write_full(int fd, const void *buf, size_t n) {
    if (!tl_wbuf.armed || tl_wbuf.fd != fd) return write_full(fd, buf, n);
    if (n > TAB_IOBUF_BYTES) {                       /* big payload: order first, then direct */
        if (tab_wflush() != 0) return -1;
        return write_full(fd, buf, n);
    }
    if (tl_wbuf.len + n > TAB_IOBUF_BYTES && tab_wflush() != 0) return -1;
    memcpy(tl_wbuf.buf + tl_wbuf.len, buf, n);
    tl_wbuf.len += n;
    return 0;
}

int tab_read_full(int fd, void *buf, size_t n) {
    uint8_t *out = (uint8_t *)buf;
    if (tl_rbuf.fd == fd && tl_rbuf.pos < tl_rbuf.len) {
        size_t take = tl_rbuf.len - tl_rbuf.pos;
        if (take > n) take = n;
        memcpy(out, tl_rbuf.buf + tl_rbuf.pos, take);
        tl_rbuf.pos += take;
        out += take;
        n -= take;
        if (n == 0) return 0;
    }
    if (!tl_rbuf.armed || tl_rbuf.fd != fd || n >= TAB_IOBUF_BYTES) return read_full(fd, out, n);
    while (n > 0) {
        ssize_t r = read(fd, tl_rbuf.buf, TAB_IOBUF_BYTES);
        if (r < 0) { if (errno == EINTR) continue; tl_rbuf.pos = tl_rbuf.len = 0; return -1; }
        if (r == 0) { tl_rbuf.pos = tl_rbuf.len = 0; return -1; }
        size_t take = (size_t)r < n ? (size_t)r : n;
        memcpy(out, tl_rbuf.buf, take);
        tl_rbuf.pos = take;
        tl_rbuf.len = (size_t)r;
        out += take;
        n -= take;
    }
    return 0;
}

/* Read one length-prefixed owned field from the child, capped against
 * amplification. *out is NUL-terminated. */
int read_field(int fd, char **out, size_t *out_len) { return read_field_max(fd, out, out_len, TAB_MAX_INPUT); }

int read_field_max(int fd, char **out, size_t *out_len, size_t max) {
    size_t n = 0;
    if (tab_read_full(fd, &n, sizeof n) != 0) return -1;
    if (n > max || n == (size_t)-1) return -1;
    char *buf = (char *)malloc(n + 1);
    if (buf == NULL) return -1;
    if (n != 0 && tab_read_full(fd, buf, n) != 0) { free(buf); return -1; }
    buf[n] = '\0';
    *out = buf;
    *out_len = n;
    return 0;
}

/* Writes one length-prefixed string field (the write mirror of read_field): a size_t
 * length then the bytes, with NULL/empty encoded as length 0. */
int write_field(int fd, const char *s) {
    size_t len = (s != NULL) ? strlen(s) : 0;
    if (tab_write_full(fd, &len, sizeof len) != 0) return -1;
    if (len != 0 && tab_write_full(fd, s, len) != 0) return -1;
    return 0;
}
