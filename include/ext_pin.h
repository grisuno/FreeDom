#ifndef FREEDOM_EXT_PIN_H
#define FREEDOM_EXT_PIN_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * ext_pin (xpn_) -- trust on first use for extension packages: what was installed under an id (its
 * version, SHA-256 and where it came from) and what has to be said when another package claims the
 * same id. Pure: no I/O; the caller seals the list. Contract: spec/ext_install.md section "Pin".
 */

#include <stddef.h>

#define XPN_MAX       128u    /* remembered extensions; the oldest leaves first */
#define XPN_ID_MAX    128u
#define XPN_VER_MAX   64u
#define XPN_FROM_MAX  256u
#define XPN_HEX       64u
#define XPN_TEXT_MAX  (XPN_MAX * (XPN_ID_MAX + XPN_VER_MAX + XPN_FROM_MAX + XPN_HEX + 4u) + 8u)
#define XPN_SAY_MAX   640u

typedef struct xpn_rec {
    char id[XPN_ID_MAX];
    char version[XPN_VER_MAX];
    char sha256[XPN_HEX + 1u];
    char from[XPN_FROM_MAX];      /* host or a fixed phrase of ours; "" unknown */
} xpn_rec;

typedef struct xpn_list {
    xpn_rec v[XPN_MAX];
    size_t  n;
} xpn_list;

/* What is different about the package that claims an id already known. */
enum {
    XPN_SAME         = 1u << 0,   /* byte for byte the installed one: the only flag then */
    XPN_OTHER_SOURCE = 1u << 1,   /* it comes from somewhere else */
    XPN_REWRITTEN    = 1u << 2,   /* same version number, different contents */
    XPN_OLDER        = 1u << 3,   /* a version before the installed one */
    XPN_ASKS_MORE    = 1u << 4    /* permissions the installed one did not have */
};

/* <0, 0, >0 as version a is before, equal to or after b: dot-separated numbers, as Chrome and Firefox. */
int xpn_version_cmp(const char *a, const char *b);

/* The flags of next against had. proven: the id of next is backed by a verified signature, so the
 * place it came from says nothing about who made it. NULL perms are empty lists. */
unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms);

/* What to tell the user about flags, or "" for an ordinary update. Returns its length. */
size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX]);

const xpn_rec *xpn_find(const xpn_list *l, const char *id);
int  xpn_put(xpn_list *l, const xpn_rec *r);      /* replaces the one of the same id. 0, or -1 not storable */
void xpn_drop(xpn_list *l, const char *id);

/* The list as text (NUL-terminated) into out. Its length, or (size_t)-1 when cap is short. */
size_t xpn_write(const xpn_list *l, char *out, size_t cap);
/* Reads it back whole: 0, or -1 and an empty list. */
int xpn_read(const char *s, size_t n, xpn_list *l);

#endif /* FREEDOM_EXT_PIN_H */
