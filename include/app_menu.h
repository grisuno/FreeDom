#ifndef FREEDOM_APP_MENU_H
#define FREEDOM_APP_MENU_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * app_menu (am_) -- the application (hamburger) menu: its rows, their geometry and
 * the hit-test. Pure: no I/O, no Cairo, no window state. The painter and the pointer
 * read the same am_layout, so what is drawn and what is clicked cannot drift.
 * Contract: spec/app_menu.md.
 */

#define AM_PANEL_W        320.0  /* panel width */
#define AM_ROW_H          32.0   /* an action row */
#define AM_ROW_MIN_H      22.0   /* rows never compress below this on a short window */
#define AM_ZOOM_H         40.0   /* the zoom row */
#define AM_SEP_H          9.0    /* a separator: 1 px line with its margins */
#define AM_PAD            6.0    /* panel inner padding (top/bottom/sides) */
#define AM_GAP_Y          4.0    /* gap between the menu button and the panel */
#define AM_ZOOM_BTN_W     36.0   /* each zoom button */
#define AM_ZOOM_LABEL_W   64.0   /* the percentage (reset) button */
#define AM_MAX_ROWS       24     /* bound on the row table */

typedef enum am_action {
    AM_SEPARATOR = 0,
    AM_NEW_TAB,
    AM_REOPEN_TAB,
    AM_OPEN_FILE,
    AM_BOOKMARK_PAGE,
    AM_BOOKMARKS,
    AM_ZOOM,
    AM_FIND,
    AM_READER,
    AM_SAVE_PDF,
    AM_SAVE_PNG,
    AM_SITE_INFO,
    AM_FREEBUG,
    AM_EXTENSIONS,
    AM_SETTINGS,
    AM_LOCK,
    AM_QUIT
} am_action;

typedef enum am_part {
    AM_PART_NONE = 0,   /* a separator, or padding inside the panel */
    AM_PART_ROW,        /* an action row */
    AM_PART_ZOOM_OUT,
    AM_PART_ZOOM_RESET,
    AM_PART_ZOOM_IN
} am_part;

typedef struct am_item {
    am_action   action;
    const char *label;      /* "" for a separator */
    const char *shortcut;   /* "" when none */
    int         checkable;  /* draws a check mark when the caller says it is on */
} am_item;

typedef struct am_rect { double x, y, w, h; } am_rect;

typedef struct am_layout {
    am_rect panel;
    int     n;                        /* rows, separators included */
    am_rect row[AM_MAX_ROWS];
    am_rect zoom_out, zoom_reset, zoom_in;   /* inside the zoom row */
} am_layout;

/* Number of rows (separators included). */
int am_count(void);

/* Row i, or NULL when out of range. */
const am_item *am_item_at(int row);

/* The row of an action (its first occurrence), or -1. */
int am_row_of(am_action a);

/* Lays the panel out right-aligned to `right`, starting AM_GAP_Y below `top`. max_h
 * bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the
 * panel). Non-finite inputs are treated as 0. out == NULL is a no-op. */
void am_compute(double right, double top, double max_h, am_layout *out);

/* The row under (x, y), or -1 outside the panel. *part (may be NULL) receives which
 * part: AM_PART_ROW for an action row, a zoom part on the zoom row, AM_PART_NONE on
 * a separator, the zoom row's gaps or the panel padding. */
int am_hit(const am_layout *l, double x, double y, am_part *part);

/* Keyboard focus: the next row in direction dir (+1 / -1) after `row` that is not a
 * separator, wrapping around. row = -1 starts from the edge (dir +1 => first). */
int am_step(int row, int dir);

#endif
