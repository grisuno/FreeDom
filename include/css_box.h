#ifndef FREEDOM_CSS_BOX_H
#define FREEDOM_CSS_BOX_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "css_decl.h"

#define CB_AUTO_REJECT 0
#define CB_AUTO_VALUE 1
#define CB_AUTO_RESET 2
#define CB_AUTO_RESET_NONE 3

int cb_length_px(const char *v, double *px);
/* A <length>, math functions included, unrounded; 0 when v is not one. */
int cb_interp_len_px(const char *v, double *px);
/* A whole value that is ONE math function (calc/min/max/clamp) evaluating to a pure
 * <length> at the initial font size: 1 and *px. A percentage term, a dimensionless
 * result, a syntax error or a value that is not a math function: 0, *px untouched.
 * For contexts with no element and no containing block (media query values). */
int cb_math_length_px(const char *v, double *px);
int cb_interp_len(const char *v, int allow_auto, int *out);
int cb_emit_len(css_decl *dst, int cap, int slot, const char *val,
                int allow_auto, int allow_neg);
int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg,
                   css_decl *dst, int cap);
int cb_expand_box2(const char *val, int slot_start, int slot_end,
                   int allow_auto, int allow_neg, css_decl *dst, int cap);
int cb_interp_lp(const char *v, int allow_auto, int allow_pct,
                 int *out_px, int *out_pm);
int cb_value_em_milli(const char *v);
/* The value's `lh` count in thousandths (bare token only), 0 if none. */
int cb_value_lh_milli(const char *v);
/* clip-path: inset(<length-percentage>{1,4} [round ...]) as the four edges of the clip
 * rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for
 * top/bottom, width for left/right). A right/bottom inset r is the edge at 100% - r. The
 * `round` radii are ignored. 1 on success, 0 (fail closed) on anything else. */
int cb_clip_inset(const char *val, int px[4], int pm[4]);
int cb_lp_can_be_nonneg(int px_val, int pct_pm);
int cb_next_ws_token(const char **p, char *tok, size_t cap);
int cb_interp_align(const char *v);
int cb_interp_fontsize_ex(const char *v, int *abs_out);
int cb_interp_lineheight(const char *v);
/* 1 when `line` (cb_interp_lineheight of v) came from an em or %: its computed value is a length
 * of the declaring element, inherited as such, unlike a number (CSS 2.1 10.8.1). */
int cb_lineheight_is_length(const char *v, int line);
int cb_interp_weight(const char *v);
int cb_interp_style(const char *v);
int cb_interp_textdeco(const char *v);
int cb_interp_display(const char *v);
int cb_interp_gap(const char *v);
int cb_interp_justify(const char *v);
int cb_interp_gridcols(const char *v);
int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);
int cb_expand_grid_auto_cols(const char *v, css_decl *dst, int cap);
/* grid-template-rows: P_GRID_ROWS (count) + P_GRID_RTRACK0..7 (sizes) in lock-step.
 * Quoted area strings (the grid-template shorthand's row half) are skipped. */
int cb_expand_grid_template_rows(const char *val, css_decl *dst, int cap);

#endif
