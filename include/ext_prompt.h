#ifndef FREEDOM_EXT_PROMPT_H
#define FREEDOM_EXT_PROMPT_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * ext_prompt (xpr_) -- the panel that asks before an extension is installed: what it says, where
 * each part is and what a point hits. Pure: the caller measures text and paints. Every string of the
 * package is hostile and leaves here cleaned. Contract: spec/ext_prompt.md.
 */

#include <stddef.h>
#include <stdint.h>

#include "chrome_layout.h"

#define XPR_MAX_ROWS   18
#define XPR_ROW_MAX    200u   /* bytes of a row, NUL included */
#define XPR_NAME_MAX   80u    /* bytes of the name shown */
#define XPR_WIDTH      420.0
#define XPR_ARM_MS     500u   /* Add is inert for this long after the panel appears */

typedef enum xpr_stage { XPR_NONE = 0, XPR_DOWNLOADING, XPR_ASK, XPR_DONE, XPR_FAILED } xpr_stage;

typedef enum xpr_act { XPR_ACT_NONE = 0, XPR_ACT_ADD, XPR_ACT_CANCEL, XPR_ACT_OK } xpr_act;

typedef enum xpr_font { XPR_FONT_TITLE = 0, XPR_FONT_BODY, XPR_FONT_DIM, XPR_FONT_WARN, XPR_FONT_COUNT } xpr_font;

typedef struct xpr_in {
    xpr_stage   stage;
    int         update;           /* the same extension is installed already */
    const char *name, *version;   /* hostile; may be NULL */
    const char *perms;            /* xi_info.perms: "storage, tabs, <all_urls>" */
    size_t      perms_more;       /* how many perms had no room for */
    const char *sha256;           /* hex of the package, or NULL */
    const char *warn;             /* a sentence of ours the user must read before Add, or NULL */
    const char *from;             /* host the package came from, or NULL */
    const char *why;              /* XPR_FAILED: a sentence of ours */
    int64_t     now, total;       /* XPR_DOWNLOADING: bytes; total <= 0 unknown */
} xpr_in;

typedef struct xpr_row {
    char     text[XPR_ROW_MAX];
    xpr_font font;
    int      bullet;              /* first line of a permission */
    double   x, y, h;             /* line box; the text is centred in it */
} xpr_row;

typedef struct xpr_button { xpr_act act; const char *label; int primary; chl_rect r; } xpr_button;

typedef struct xpr_panel {
    chl_rect   panel;
    xpr_row    rows[XPR_MAX_ROWS];
    int        n_rows;
    xpr_button buttons[2];
    int        n_buttons;
    chl_rect   bar;               /* download progress; w 0 = none */
    double     frac;              /* 0..1, or -1 when the total is unknown */
} xpr_panel;

/* Advance width of s[0..n) in font f. */
typedef double (*xpr_measure)(void *ctx, const char *s, size_t n, xpr_font f);

enum { XPR_HIT_OUTSIDE = -2, XPR_HIT_PANEL = -1 };   /* >= 0: index of a button */

/* Lays the panel out under y = top, at anchor_x when it fits. 0, or -1 (*out zeroed) when there is
 * nothing to show or an argument is NULL. */
int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,
              xpr_measure measure, void *ctx, xpr_panel *out);

int xpr_hit(const xpr_panel *p, double x, double y);

/* 1 once the panel shown at shown_ms has been on screen long enough for Add to answer. */
int xpr_armed(uint64_t shown_ms, uint64_t now_ms);

/* What permission p lets an extension do, in Firefox's words, into out. 0 when Firefox does not
 * announce it. */
size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);

#endif /* FREEDOM_EXT_PROMPT_H */
