/*
 * page_menu (pm_) -- the right-click menu: its rows, their geometry and the keyboard's next row
 * (spec/page_menu.md). Pure: no I/O, no Cairo, no window state.
 */
#ifndef FREEDOM_PAGE_MENU_H
#define FREEDOM_PAGE_MENU_H

#include <stddef.h>

#include "ext_menu.h"

#define PM_MAX_ROWS   64u
#define PM_ROW_H      26.0
#define PM_ROW_MIN_H  18.0
#define PM_SEP_H      9.0
#define PM_PAD        5.0   /* above the first row and under the last */

typedef enum pm_action {
    PM_SEPARATOR = 0, PM_HEADING,
    PM_OPEN_LINK, PM_SAVE_LINK, PM_COPY_LINK,
    PM_OPEN_IMAGE, PM_SAVE_IMAGE, PM_COPY_PIXELS, PM_COPY_IMAGE,
    PM_COPY, PM_SEARCH, PM_CUT, PM_PASTE, PM_SELECT_ALL,
    PM_BACK, PM_FORWARD, PM_RELOAD, PM_BOOKMARK, PM_SAVE_PAGE, PM_SAVE_PDF,
    PM_EXTENSION, PM_MANAGE_EXTENSIONS, PM_CONSOLE, PM_INSPECT
} pm_action;

/* What is under the pointer. Strings may be NULL; every flag 0 = no. */
typedef struct pm_ctx {
    int         link, link_fetchable, image, image_fetchable;     /* fetchable: an https address */
    int         image_pixels;                                     /* decoded: a copy can be made of what is shown */
    const char *selection, *engine;     /* the search engine's name; NULL = no search row */
    int         editable, can_cut, can_copy, can_select_all;
    int         can_back, can_forward, bookmarkable, bookmarked;
    int         element;                /* the page has an element there: the tools open on it */
    int         action;                 /* an extension's toolbar button: only its rows */
} pm_ctx;

/* One extension's rows (xu_rows). */
typedef struct pm_ext { int ext; const char *name; const xu_row *rows; size_t n; } pm_ext;

typedef struct pm_row {
    pm_action action;
    char      label[XU_LABEL_MAX];
    const char *keys;                   /* its shortcut, or "" */
    int       enabled, checked, depth;
    int       ext;                      /* PM_EXTENSION: whose, */
    char      id[XU_ID_MAX];            /* ...and which item */
} pm_row;

typedef struct pm_box { double x, y, w, h, row_h; } pm_box;

/* The rows, at most cap and at most what fits in max_h. */
size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap);

/* A menu w wide opened at (px, py) inside the bounds. */
void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double bx, double by, double bw, double bh, pm_box *out);

/* The top of row i (n: the bottom of the last) and the row under a point (-1: none to take). */
double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i);
int    pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y);
int    pm_takes(const pm_row *r);
int    pm_step(const pm_row *rows, size_t n, int from, int dir);

#endif /* FREEDOM_PAGE_MENU_H */
