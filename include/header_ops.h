#ifndef FREEDOM_HEADER_OPS_H
#define FREEDOM_HEADER_OPS_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * header_ops -- what an extension's modifyHeaders rules do to one message (spec/dnr.md 2b). Pure.
 * An operation block is text, one operation per line: "-name\n" (remove), "=name: value\n" (set),
 * "+name: value\n" (append); names are lowercase. A block is only ever built by ho_add, so every
 * line in it is well formed and no value can open a second header.
 */

#define HO_BLOCK_MAX 16384u   /* bytes of a block, NUL included */
#define HO_NAME_MAX  64u
#define HO_VALUE_MAX 4096u

typedef enum { HO_REQUEST = 0, HO_RESPONSE = 1 } ho_side;

/* 1 when an extension may apply op ('-', '=', '+') to header name on that side. Never the headers
 * that frame the message or route it; a request's Cookie can only be removed, a response's
 * Set-Cookie not touched; append on a request only where Chrome allows it. */
int ho_allowed(ho_side side, char op, const char *name, size_t name_len);

/* Appends one operation to block (NUL-terminated, cap bytes). value is ignored for '-'. 0, or -1
 * when it is not allowed, malformed, or does not fit (the block is then unchanged). */
int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t name_len,
           const char *value, size_t value_len);

/* Merges the operations of src into dst, the lower-priority ones: a header dst already removes is
 * left alone, and one it sets or appends to only takes more appends, and only when same_ext. */
void ho_merge(char *dst, size_t cap, const char *src, int same_ext);

/* 1 when block removes header name (lowercase). */
int ho_removes(const char *block, const char *name);

/* The header lines ("Name: value\n") after block, in a new string; NULL when out of memory. */
char *ho_apply(const char *lines, const char *block);

/* The value of header name (any case) in lines, copied to out. Its length, or -1 when absent or
 * longer than cap allows. */
long ho_value(const char *lines, const char *name, char *out, size_t cap);

/* 1 when the answer whose header lines these are lets origin read it without credentials (Fetch 4.10):
 * exactly one Access-Control-Allow-Origin, "*" or that origin. */
int ho_cors_admits(const char *lines, const char *origin);

/* Next operation of a block. *p starts at the block; returns 0 at its end. */
typedef struct ho_op { char op; const char *name; size_t name_len; const char *value; size_t value_len; } ho_op;
int ho_next(const char **p, ho_op *out);

#endif /* FREEDOM_HEADER_OPS_H */
