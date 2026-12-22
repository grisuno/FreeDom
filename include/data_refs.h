#ifndef FREEDOM_DATA_REFS_H
#define FREEDOM_DATA_REFS_H
#ifdef __cplusplus
#error "Freedom is pure C; do not include from C++."
#endif

#include <stddef.h>

/*
 * data_refs (dr_) -- long url(data:image/...) values of a style sheet, held beside its text and
 * named by a short reference that is a function of their content. Pure. spec/data_refs.md.
 */

#define DR_SCHEME      "freedom-data:"
#define DR_KEY_MAX     64u                    /* bytes of a reference, NUL included */
#define DR_MIN_LEN     900u                   /* shorter values fit the parser's own buffers */
#define DR_MAX_ENTRIES 512u
#define DR_MAX_BYTES   (4u * 1024u * 1024u)   /* all the content of one table */

typedef struct dr_entry {
    char   key[DR_KEY_MAX];
    char  *url;                               /* owned, NUL-terminated */
    size_t len;
} dr_entry;

typedef struct dr_table {
    dr_entry *v;
    size_t    n, cap, bytes;
} dr_table;

/* Stores url[0, len) once. Its reference (borrowed from t), or NULL when refused: not a
 * data:image/ URL, an embedded NUL, the table full, OOM. */
const char *dr_add(dr_table *t, const char *url, size_t len);

/* The content behind a reference; NULL when ref is none, or not of this table. */
const char *dr_find(const dr_table *t, const char *ref);
int         dr_is_ref(const char *s);
void        dr_clear(dr_table *t);

/* css with every long url(data:image/...) replaced by its reference: a new NUL-terminated text
 * (*outlen bytes), or NULL when there is nothing to replace (or OOM) and css stands as it is. */
char *dr_lift(dr_table *t, const char *css, size_t len, size_t *outlen);

/* text with every reference of t written out again. Length, or -1 (out empty) when it does not fit. */
int dr_expand(const dr_table *t, const char *text, char *out, size_t cap);

#endif /* FREEDOM_DATA_REFS_H */
