/* pres_hints (ph_) -- HTML presentational attributes as zero-specificity style.
 *
 * HTML "Rendering" section 15: <table width>, <td align>, nowrap, <center>. Pure, total,
 * allocation-free, reentrant. Writes only the fields the cascade left undeclared, so any CSS
 * declaration wins. Contract and table of mappings: spec/pres_hints.md.
 */
#ifndef FREEDOM_PRES_HINTS_H
#define FREEDOM_PRES_HINTS_H

#ifdef __cplusplus
#error "Freedom is pure C11 by policy; C++ is not supported."
#endif

#include <stddef.h>
#include "css.h"

#define PH_ATTR_MAX   32u      /* longest attribute value read; longer is ignored */
#define PH_DIM_MAX_PX 100000   /* largest pixel dimension accepted */

/* The value of attribute `name` (not NUL-terminated, *len bytes) or NULL when absent. */
typedef const char *(*ph_attr_fn)(void *ctx, const char *name, size_t *len);

/* Parses an HTML dimension: 1 with *px set (percent 0), 2 with *per_mille set, 0 = invalid. */
int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille);

#define PH_CENTERED 1u   /* an ancestor centres its block children (<center>, align=center) */
#define PH_QUIRKS   2u   /* the document is in quirks mode */

/* Applies the hints of element `tag` (lower-case, NUL-terminated) to *cs; flags is a set of
 * PH_*. No-op on a NULL tag, getter or style. */
/* The UA sheet's box of a dialog or a popover (HTML 15.3.10, 15.3.3), on what the author left unset. */
typedef enum ph_top { PH_TOP_NONE = 0, PH_TOP_DIALOG, PH_TOP_MODAL, PH_TOP_POPOVER, PH_TOP_FULLSCREEN } ph_top;
/* em: the element's font-size in px. backdrop: its resolved ::backdrop, or NULL; the backdrop is
 * painted as one more outer shadow layer, wide enough to cover any window. */
void ph_top_layer(css_style *cs, ph_top kind, int em, const css_style *backdrop);

void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs);

/* HTML "rules for parsing non-negative integers": 1 with *out set (0 is valid), 0 = invalid. */
int ph_parse_nonneg(const char *s, size_t len, int *out);

/* The `valign` of a table element as a css_align_kw (start, center, end), CSS_AK_UNSET when absent
 * or unknown. `baseline` is laid out as the top. */
int ph_parse_valign(const char *s, size_t len);

/* The cellpadding of a <table> whose attributes `get` reads: px, or -1 when absent/invalid. */
int ph_table_cellpadding(ph_attr_fn get, void *ctx);

/* A table cell's padding: every side the cascade left unset takes cellpad px, or the UA
 * sheet's 1px when cellpad < 0. No-op on a NULL style. */
void ph_cell_padding(int cellpad, css_style *cs);

/* The colour of a table frame without bordercolor: the element's own. */
#define PH_FRAME_COLOR (-1)

/* <table border>: the frame width it asks for (absent 0, no number 1), and *color, its
 * bordercolor or PH_FRAME_COLOR. */
int ph_table_border(ph_attr_fn get, void *ctx, int *color);

/* Fills the border sides the author left alone (HTML Rendering 15.3.8): width px, style
 * CSS_BST_OUTSET for the table and CSS_BST_INSET for its cells. width <= 0 does nothing. */
void ph_frame(int width, int style, int color, css_style *cs);

/* A table row or row group has neither margin nor padding, whatever it declares (CSS 2.1 8.3, 8.4). */
void ph_row_box(css_style *cs);

#endif /* FREEDOM_PRES_HINTS_H */
