#ifndef FREEDOM_BOOKMARK_PAGE_H
#define FREEDOM_BOOKMARK_PAGE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * bookmark_page (bkp_) -- the bookmarks manager (about:bookmarks) and the panel under the star:
 * what they show and where. Pure: no drawing, no I/O. It emits the same items as the settings
 * panel, so painter, pointer and keyboard share them. Contract: spec/bookmarks.md 4 and 5.
 */

#include <stddef.h>

#include "bookmarks.h"
#include "settings_page.h"

#define BKP_ROW_H        34.0
#define BKP_STAR_W       340.0
#define BKP_STAR_FOLDERS 6         /* folders the star panel offers at a time */
#define BKP_SIDE_FOLDERS 24        /* folders of the root in the sidebar */

typedef enum bkp_view { BKP_VIEW_MARKS = 0, BKP_VIEW_HISTORY } bkp_view;

/* Editable lines; their text lives in the window. */
typedef enum bkp_field { BKP_F_SEARCH = 0, BKP_F_TITLE, BKP_F_URL, BKP_F_STAR, BKP_F_COUNT } bkp_field;

/* What activating an item does; stp_item.arg is the operand (a bm_id unless it says otherwise). */
typedef enum bkp_act {
    BKP_ACT_NONE = 0,
    BKP_ACT_FIELD,          /* bkp_field */
    BKP_ACT_VIEW,           /* bkp_view */
    BKP_ACT_FOLDER,         /* show it */
    BKP_ACT_OPEN,
    BKP_ACT_EDIT,
    BKP_ACT_REMOVE,
    BKP_ACT_SAVE, BKP_ACT_CANCEL, BKP_ACT_UP, BKP_ACT_DOWN, BKP_ACT_MOVE,   /* of what is being edited */
    BKP_ACT_MOVE_HERE,
    BKP_ACT_NEW_FOLDER,
    BKP_ACT_IMPORT,         /* offers where from */
    BKP_ACT_SOURCE,         /* index in bkp_state.sources */
    BKP_ACT_FILE,           /* import a file */
    BKP_ACT_EXPORT, BKP_ACT_SORT, BKP_ACT_UNDO,
    BKP_ACT_VISIT,          /* index in bkp_state.hist: open it */
    BKP_ACT_FORGET,         /* index in bkp_state.hist: drop it */
    BKP_ACT_FORGET_ALL,
    /* the star panel */
    BKP_ACT_PICK,           /* shows or hides its folders */
    BKP_ACT_PUT,            /* moves the bookmark into this folder */
    BKP_ACT_TRUST, BKP_ACT_DROP, BKP_ACT_DONE, BKP_ACT_MANAGE
} bkp_act;

/* Strings are borrowed for as long as the layout is used. */
typedef struct bkp_state {
    const bm_tree     *t;
    bkp_view           view;
    bm_id              folder;        /* shown; one that is gone reads as the root */
    const char        *search;        /* "" or NULL: the folder; else hits / the filtered history */
    const bm_id       *hits;
    size_t             n_hits;
    bm_id              editing;       /* BM_NONE: none */
    bm_id              moving;        /* waiting for its folder; BM_NONE: none */
    const char *const *hist;          /* visited addresses, newest first */
    size_t             n_hist;
    int                importing;     /* the sources are offered */
    const char *const *sources;       /* browsers of this computer, by name */
    size_t             n_sources;
    int                can_undo;
    const char        *note;          /* result of the last action, or NULL */
} bkp_state;

/* Lays the manager out for an area w x h scrolled by scroll. Rows off screen are counted, not
 * emitted. NULL s, s->t, m or out: out is empty. */
void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out);

typedef struct bkp_star {
    const bm_tree *t;
    bm_id          id;                /* the bookmark of the page */
    int            picking;           /* its folders are shown */
    const char    *host;              /* NULL: no trust switch (nothing the lists accept) */
    int            trusted;
} bkp_star;

/* Lays the star panel out under anchor (x, y, w, h), inside a win_w x win_h window. Items are in
 * window coordinates; *box is the panel. id not a link of t: both empty. */
void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h,
                    stp_measure m, void *ctx, stp_rect *box, stp_layout *out);

#endif /* FREEDOM_BOOKMARK_PAGE_H */
