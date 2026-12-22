#ifndef FREEDOM_JSON_LITE_H
#define FREEDOM_JSON_LITE_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * json_lite -- a bounded, I/O-free JSON (RFC 8259) reader into an immutable node table, and
 * a canonical writer. Hostile input: every bound below fails closed (NULL document), never
 * truncates. Strings are decoded to UTF-8 (\uXXXX surrogate pairs joined; a lone surrogate
 * becomes U+FFFD) and NUL-terminated; a decoded string may contain an embedded NUL only via
 * \u0000, so callers that need C strings check the returned length. See spec/webext.md.
 */

#define JSL_MAX_TEXT  ((size_t)(16u * 1024u * 1024u))
#define JSL_MAX_NODES 65536u
#define JSL_MAX_NODES_LARGE 1048576u   /* with JSL_LARGE: rule files (spec/dnr.md) */
#define JSL_MAX_DEPTH 64u

typedef enum {
    JSL_NULL = 0, JSL_FALSE, JSL_TRUE, JSL_NUMBER, JSL_STRING, JSL_ARRAY, JSL_OBJECT
} jsl_type;

/* Parser flags. */
#define JSL_COMMENTS 1u   /* accept // and block comments as whitespace (Chrome manifests) */
#define JSL_LARGE    2u   /* node cap JSL_MAX_NODES_LARGE instead of JSL_MAX_NODES */

typedef struct jsl_doc jsl_doc;

/* Parses one JSON value (surrounding whitespace allowed, nothing else). NULL on any syntax
 * error, bound overrun or OOM. */
jsl_doc *jsl_parse(const char *text, size_t len, unsigned flags);

/* The root node (always 0 for a parsed document); -1 for NULL. */
int jsl_root(const jsl_doc *d);

/* Type of node; JSL_NULL for an invalid node. */
jsl_type jsl_type_of(const jsl_doc *d, int node);

/* String value (decoded, NUL-terminated) and its byte length; NULL when not a string. */
const char *jsl_str(const jsl_doc *d, int node, size_t *len);

/* Number value; 0 when not a number. */
double jsl_num(const jsl_doc *d, int node);

/* Elements of an array / members of an object; 0 otherwise. */
size_t jsl_len(const jsl_doc *d, int node);

/* i-th element of an array, or i-th member VALUE of an object (document order); -1 if none. */
int jsl_at(const jsl_doc *d, int node, size_t i);

/* O(1) iteration over an array's elements / an object's member values: the first child of
 * node and the sibling after child, or -1. jsl_at is O(i). */
int jsl_first(const jsl_doc *d, int node);
int jsl_next(const jsl_doc *d, int child);

/* i-th member KEY of an object (decoded, NUL-terminated); NULL if none. */
const char *jsl_key_at(const jsl_doc *d, int node, size_t i, size_t *len);

/* The member KEY of child (an object member value from jsl_first/jsl_next), O(1); NULL if child
 * is not an object member. */
const char *jsl_key_of(const jsl_doc *d, int child, size_t *len);

/* Value of member key in an object (the LAST one wins, as JSON.parse); -1 if absent. */
int jsl_get(const jsl_doc *d, int node, const char *key);

/* Convenience: member key as a C string (no embedded NUL), or NULL. */
const char *jsl_get_str(const jsl_doc *d, int node, const char *key);

/* Canonical JSON text of node (malloc'd, NUL-terminated; *len its length). Strings are
 * escaped so the text is also a valid JavaScript expression (U+2028/2029 escaped, '<'
 * escaped as <). NULL on OOM or over JSL_MAX_TEXT. */
char *jsl_write(const jsl_doc *d, int node, size_t *len);

/* s[0..n) as one JSON string literal, quotes included, with jsl_write's escaping (malloc'd,
 * NUL-terminated). NULL on OOM or over JSL_MAX_TEXT. */
char *jsl_quote(const char *s, size_t n, size_t *len);

/* Idempotent on NULL. */
void jsl_free(jsl_doc *d);

#endif /* FREEDOM_JSON_LITE_H */
