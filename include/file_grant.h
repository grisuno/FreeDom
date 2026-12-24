#ifndef FREEDOM_FILE_GRANT_H
#define FREEDOM_FILE_GRANT_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * file_grant (fg_) -- the files the user handed to ONE page (spec/js_blob.md). Trusted side: the
 * page's worker only ever holds a random token; the path stays here. A grant is of the file as it
 * was when it was picked: if its size or its time changed, it no longer reads.
 */

#include <stddef.h>

#define FG_SCHEME     "freedom-file:"
#define FG_TOKEN_HEX  32u                     /* 128 random bits */
#define FG_MAX_FILES  4096u                   /* grants alive in one page */
#define FG_MAX_PIECE  ((size_t)8 << 20)       /* one read */

typedef struct fg_set fg_set;                 /* its functions lock it: one thread grants, another reads */

fg_set *fg_new(void);
void    fg_free(fg_set *s);
/* Forgets every grant: the page is gone. */
void    fg_clear(fg_set *s);

/* Grants the regular file path and writes its line for the page, "token\tsize\tmilliseconds\ttype\tname\n",
 * at out (NUL-terminated). Returns its length, 0 when it was not granted. */
size_t  fg_add(fg_set *s, const char *path, char *out, size_t cap);

/* "freedom-file:TOKEN/OFFSET/LENGTH" -> exactly LENGTH bytes in *out (owned). 0, or -1: not a request,
 * not granted, changed since, or out of its range. */
int     fg_read(fg_set *s, const char *url, char **out, size_t *len);

#endif
