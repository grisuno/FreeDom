#ifndef FREEDOM_SELECT_MENU_H
#define FREEDOM_SELECT_MENU_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * select_menu -- the options of a <select>: their wire form, the geometry of the list and its
 * keyboard (spec/select_menu.md). Pure: no I/O, no state of its own.
 */

#define SM_SELECTED 1u
#define SM_DISABLED 2u
#define SM_GROUP    4u    /* an <optgroup>'s label: not an option */
#define SM_IN_GROUP 8u
#define SM_HIDDEN   16u
#define SM_FLAGS    31u

#define SM_MAX_ROWS 10000u

typedef struct sm_opt {
    const char *value, *label;     /* into the options string, not terminated */
    size_t      vlen, llen;
    unsigned    flags;
    int         index;             /* position among the options; -1 for a group's label */
} sm_opt;

/* A growing options string. Zero it to start; free(s) when done. */
typedef struct sm_buf { char *s; size_t n, cap; } sm_buf;

/* Appends one record; control bytes become spaces. 0, or -1 when out of memory or past SM_MAX_ROWS
 * records' worth of space (the string is then as before). */
int sm_append(sm_buf *b, unsigned flags, const char *value, size_t vlen, const char *label, size_t llen);

/* The records of opts in order, up to cap in out (NULL to count). Returns how many there are, at
 * most SM_MAX_ROWS. NULL opts has none. visible: hidden ones are left out. */
size_t sm_parse(const char *opts, int visible, sm_opt *out, size_t cap);

/* The option a select shows and submits: number `choice` when it is one (what the user picked), else
 * the last selected, else the first enabled. 1 and *out, or 0 when it has none. */
int sm_current(const char *opts, int choice, sm_opt *out);

/* 1 when row i can be picked. */
int sm_pickable(const sm_opt *o);

/* The next pickable row from `from` in direction dir (+-1), n steps; stays at the last one it can
 * reach. from -1 starts before the first. Returns from when there is none. */
int sm_step(const sm_opt *o, size_t n, int from, int dir, size_t steps);

/* The row typing `prefix` goes to, looking from `from` on and around (ASCII case ignored), or -1. */
int sm_type(const sm_opt *o, size_t n, int from, const char *prefix, size_t len);

typedef struct sm_box {
    double x, y, w, h;             /* the list */
    double row_h;
    size_t rows;                   /* how many show at once, >= 1 */
} sm_box;

/* Places a list of n rows for the control at (ax, ay, aw, ah), want_w wide, inside the area
 * (vx, vy, vw, vh). 0, or -1 when nothing fits or a number is not finite. */
int sm_place(double ax, double ay, double aw, double ah, double want_w, size_t n, double row_h,
             double vx, double vy, double vw, double vh, sm_box *out);

/* The first row shown so that `row` is in view, from the current first. */
size_t sm_scroll(const sm_box *b, size_t n, size_t first, int row);

/* The row under (px, py), or -1. */
int sm_row_at(const sm_box *b, size_t n, size_t first, double px, double py);

#endif /* FREEDOM_SELECT_MENU_H */
