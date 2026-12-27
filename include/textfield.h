/*
 * textfield (tf_) -- pure editable text: a buffer with a caret, a selection and an undo history.
 *
 * No I/O, no global state, no painting. The text is the user's data; an operation that does not fit
 * is refused whole. Full contract: spec/textfield.md.
 */
#ifndef FREEDOM_TEXTFIELD_H
#define FREEDOM_TEXTFIELD_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#define TF_MAX      ((size_t)4u * 1024u * 1024u)   /* bytes a field may hold, its NUL included */
#define TF_UNDO_MAX 64u                            /* steps the history keeps */

#define TF_SECRET_MAX 255u                         /* bytes a secret field holds */

struct tf_history;

/* {0} is an empty field. Owns its text: tf_free releases it, tf_take moves it; never assign one. */
typedef struct tf_field {
    char              *buf;        /* NULL while empty */
    size_t             len;        /* bytes, excluding the NUL */
    size_t             cap;
    size_t             cursor;     /* byte insertion position, 0..len */
    size_t             anchor;     /* the other end of the selection; == cursor when there is none */
    unsigned           gen;        /* changes whenever the text does */
    int                multiline;  /* set by the owner: newlines are text */
    int                secret;     /* set by the owner: no history, and its text is wiped when it goes */
    struct tf_history *hist;
} tf_field;

typedef enum tf_status {
    TF_OK = 0,
    TF_ERR_NULL_ARG, /* a required pointer was NULL */
    TF_ERR_FULL      /* it does not fit, or no memory (fails closed, the field is unchanged) */
} tf_status;

/* Every function is NULL-safe. tf_init is for a field that owns nothing yet. */
void tf_init(tf_field *f);
void tf_free(tf_field *f);
void tf_take(tf_field *dst, tf_field *src);

/* Replaces the whole content: caret at the end, no history. */
tf_status tf_set(tf_field *f, const char *s);
void      tf_clear(tf_field *f);

/* Over the selection, or at the caret: one byte as it is, or pasted text (spec 2). */
tf_status tf_insert(tf_field *f, char c);
tf_status tf_insert_text(tf_field *f, const char *s, size_t n);

/* Deletes the selection, or the character before / after the caret. */
void tf_backspace(tf_field *f);
void tf_delete(tf_field *f);

/* The caret. With extend the anchor stays, which selects. tf_move is tf_step without extend. */
void tf_move(tf_field *f, long delta);
void tf_step(tf_field *f, long delta, int extend);
void tf_word(tf_field *f, int dir, int extend);
void tf_edge(tf_field *f, int dir, int extend);          /* of the line */
void tf_to(tf_field *f, size_t pos, int extend);         /* moved back to a character's start */
void tf_home(tf_field *f);                               /* of the text */
void tf_end(tf_field *f);
void tf_select_all(tf_field *f);
void tf_pick_word(tf_field *f, size_t pos);

/* 1 with a selection, and its ends in [*a, *b) (either may be NULL). */
int tf_selection(const tf_field *f, size_t *a, size_t *b);

/* 1 when there was a step to take. */
int tf_undo(tf_field *f);
int tf_redo(tf_field *f);

const char *tf_text(const tf_field *f);                  /* "" when empty */
size_t      tf_len(const tf_field *f);
size_t      tf_cursor(const tf_field *f);

#endif /* FREEDOM_TEXTFIELD_H */
