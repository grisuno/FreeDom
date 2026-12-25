#ifndef FREEDOM_FB_PANES_H
#define FREEDOM_FB_PANES_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * fb_panes -- the tab model of the Freebug devtools window (spec/fb_panes.md).
 * Pure: no I/O, no Cairo, no allocation, no global state. The window paints the tab
 * bar this module lays out and sends the expression it builds to the page's REPL
 * worker; the headless --dump-pane uses the same expression.
 */

typedef enum fbp_tab {
    FBP_CONSOLE = 0,
    FBP_HTML,
    FBP_CSS,
    FBP_SCRIPT,
    FBP_NET,
    FBP_PROFILE,   /* where the JS time went (sampling profiler, time-weighted) */
    FBP_THROWS,    /* every exception thrown, caught ones included ("break on throw" log) */
    FBP_DOM,       /* properties of one element: attributes, geometry, state */
    FBP_STORAGE,   /* cookies, localStorage and sessionStorage of the page */
    FBP_COUNT
} fbp_tab;

#define FBP_SELECTOR_MAX 256   /* bytes of the user's argument (selector / index / filter) */
#define FBP_EXPR_MAX     6144  /* a buffer this size always holds an expression */

/* Label of a tab; an out-of-range id is the console. Never NULL. */
const char *fbp_tab_label(int tab);

/* Tab named `name` (case-insensitive), or -1 when unknown / NULL. */
int fbp_tab_from_name(const char *name);

/* The tab `dir` steps away (cyclic); an invalid `tab` counts as the console. */
int fbp_tab_wrap(int tab, int dir);

/* x-extent of a tab in the bar: each is (letters + 2 * pad_cells) cells wide, contiguous. */
void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);

/* The tab under pointer x, or -1 outside the bar. Exact inverse of fbp_tab_span. */
int fbp_tab_at(double x, double cell_w, double pad_cells);

/* Whether the tab's editor argument is meaningful (console: JS; others: selector/index/filter). */
int fbp_is_pane(int tab);

/* JS string literal for s[0,n) (double-quoted). Returns its length, or 0 on failure
 * (n too long, embedded NUL, cap too small). */
size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);

/* The expression that fills `tab`'s panel for argument sel[0,n); NUL-terminated in out.
 * Returns its length, or 0 for the console, a hostile/oversized argument or a small cap. */
size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);

/* Live CSS editing: what line `line` of the CSS panel's text stands for. For a declaration, off marks one
 * turned off and pane[*at, *at + *len) is its text; for a rule, that span is empty. */
typedef enum fbp_css_kind { FBP_CSS_NONE = 0, FBP_CSS_RULE, FBP_CSS_DECL } fbp_css_kind;
fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len);

#define FBP_CSS_MARK_COLS 4    /* columns of a declaration's line that toggle it */
#define FBP_EDIT_MAX      2048 /* bytes of an edited declaration */
#define FBP_EDIT_EXPR_MAX (6 * FBP_EDIT_MAX + 64)

/* The expression that replaces what line `line` stands for with text[0,n) (empty removes it), or turns it
 * on or off. It answers "" or why not. Returns its length, 0 on a bad argument or a small cap. */
size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap);

/* Scripts (spec/debugger.md). What line `line` of a panel shows: the number of the source line, with where in
 * the panel its script's name is, or 0 when it is not one. */
int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len);
/* The line at or after `line`, in the same script, where one can stop (its number ends in '|'); -1 = none. */
long fbp_src_code(const char *pane, long line);
/* The script a line of the Script panel's list names, from 1; 0 = none. */
int fbp_src_pick(const char *pane, long line);

/* The picked element ($0 in the REPL, and as the argument of HTML, CSS and DOM). */
#define FBP_PICKED "$0"

typedef enum fbp_pick {
    FBP_PICK_NODE = 0,   /* pick the element at (x, y) of the viewport, or the one of a page handle */
    FBP_PICK_PEEK,       /* the same without picking it: what the pointer is over */
    FBP_PICK_LINE,       /* pick the element of a line of the last HTML panel */
    FBP_PICK_WHERE       /* the line of the last HTML panel that shows it */
} fbp_pick;

/* The expression of a pick for n >= 0. Returns its length, 0 on a bad argument or a small cap. */
size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap);

/* Reads the worker's reply "<handle>\t<x> <y> <w> <h>\t<label>": the handle, where the element is in the
 * document (px, each within +-FBP_COORD_MAX) and its label without brackets or controls, cut to cap at a
 * character. 0, or -1 for anything else (outputs unspecified). */
#define FBP_COORD_MAX (1L << 24)
int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap);

#endif /* FREEDOM_FB_PANES_H */
