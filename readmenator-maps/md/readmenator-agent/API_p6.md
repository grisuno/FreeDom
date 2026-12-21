# API (page 6 of 22)
Previous: [API_p5.md](API_p5.md)

## gui/bui_stack.c
Depends on: `gui/bui_shared.h`
- `ov_box_bounds` (function) `gui/bui_stack.c:19` `static int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` -- Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying block_id bid, returning 1 if any exists.
- `ov_content_rect` (function) `gui/bui_stack.c:62` `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...` -- Computes the PADDING-box rect (in page coords: y, x, w, h) of a box: the region overflow clips to (CSS Overflow 3...
- `rows` (function) `gui/bui_stack.c:77` `* RC_IMAGE rows (see its declaration);`
- `fragment` (function) `gui/bui_stack.c:78` `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
- `apply_transforms_from` (function) `gui/bui_stack.c:92` `static int apply_transforms_from(cairo_t *cr, const browser_window *w, const rc_layout *L,
      ...` -- Applies to cr the transforms of box `id` and of those around it (CSS Transforms 1 section 3: a transform moves the...
- `positioned_matrix` (function) `gui/bui_stack.c:118` `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...` -- The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it forms a group)...
- `positioned_unproject` (function) `gui/bui_stack.c:150` `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...` -- Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on * what is...
- `ov_reconcile_at` (function) `gui/bui_stack.c:169` `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...` -- Reconciles the cairo overflow clip stack: pops clips that are no longer ancestors of block_id (common-prefix rule)...
- `ov_reconcile` (function) `gui/bui_stack.c:210` `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id,...`
- `box_forms_stacking_context` (function) `gui/bui_stack.c:220` `int box_forms_stacking_context(const pv_box_def *def)` -- Does this box need its own offscreen compositing group?
- `bui_skew_tan` (function) `gui/bui_stack.c:264` `static double bui_skew_tan(int deg)` -- transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the box's full 2D affine transform...
- `box_transform_matrix` (function) `gui/bui_stack.c:271` `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
- `bui_blend_operator` (function) `gui/bui_stack.c:399` `static cairo_operator_t bui_blend_operator(int mix_blend)` -- Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's offscreen group is blended back over its...
- `bui_gaussian_blur_surface` (function) `gui/bui_stack.c:425` `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` -- Gaussian blur of a premultiplied ARGB32 surface, standard deviation `sigma` px, in place (CSS Filter Effects 1...
- `bui_paint_backdrop_blur` (function) `gui/bui_stack.c:468` `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...` -- backdrop-filter: blur (2026-07-19, glassmorphism v1).
- `bui_mask_ref_rect` (function) `gui/bui_stack.c:524` `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` -- The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the * positioned ones; 0 when...
- `bui_build_mask` (function) `gui/bui_stack.c:540` `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,
              ...`
- `box_alpha_now` (function) `gui/bui_stack.c:653` `static double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)` -- cairo_set_source_rgba(c2, 0.0, 0.0, 0.0, alpha); cairo_mask_surface(c2, res, 0.0, 0.0); cairo_destroy(c2)...
- `ancestor_alpha` (function) `gui/bui_stack.c:701` `static double ancestor_alpha(const browser_window *w, int box, int stop)` -- The product of the opacities around `box` up to `stop` (excluded; -1 = the root): CSS Color 4 section 3.2, opacity...
- `flow_row_transparent` (function) `gui/bui_stack.c:715` `int flow_row_transparent(const browser_window *w, int box, int stop)` -- 1 when a row of `box` shows nothing: the box or one around it, inside `stop`, has opacity 0. * (A partial opacity...
- `flow_group_open_self` (function) `gui/bui_stack.c:723` `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha)` -- 1 when a row of `box` shows nothing: the box or one around it, inside `stop`, has opacity 0. * (A partial opacity...
- `flow_group_open` (function) `gui/bui_stack.c:731` `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha)` -- if (d == NULL) return 0; return (box != stop && box_alpha_now(d, now_ms() - w->page_load_mono_ms) <= 0.0) ||...
- `flow_group_close` (function) `gui/bui_stack.c:738` `void flow_group_close(cairo_t *cr, double alpha)`
- `bui_pop_group_composite` (function) `gui/bui_stack.c:748` `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
           ...` -- Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via...
- `corner` (function) `gui/bui_stack.c:781` `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
- `made` (function) `gui/bui_stack.c:817` `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
- `the` (function) `gui/bui_stack.c:921` `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
- `limits` (function) `gui/bui_stack.c:967` `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
- `paint_box_decoration_grouped` (function) `gui/bui_stack.c:1036` `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                               ...`
- `cull_band` (function) `gui/bui_stack.c:1065` `static void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` -- The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the viewport taken back...
- `fill` (function) `gui/bui_stack.c:1083` `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
- `paint_box_and_direct_rows` (function) `gui/bui_stack.c:1094` `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...` -- (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background...
- `bui_pop_group_composite` (function) `gui/bui_stack.c:1172` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `compositing` (function) `gui/bui_stack.c:1188` `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
- `pinned_dy_at` (function) `gui/bui_stack.c:1229` `double pinned_dy_at(const browser_window *w, int box_index, double pin)` -- The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box...
- `pinned_dy` (function) `gui/bui_stack.c:1234` `static double pinned_dy(const browser_window *w, int box_index)`
- `sub_defer_root` (function) `gui/bui_stack.c:1241` `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` -- The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow positioned box with a...
- `box_within` (function) `gui/bui_stack.c:1253` `int box_within(const rd_doc *doc, int box, int root)`
- `paint_oof_sub` (function) `gui/bui_stack.c:1264` `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...` -- only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the * positive-z subtrees...
- `box_is_transformed` (function) `gui/bui_stack.c:1335` `int box_is_transformed(const pv_box_def *d)`
- `paint_positioned_one` (function) `gui/bui_stack.c:1348` `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
- `paint_positioned_placed` (function) `gui/bui_stack.c:1383` `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...` -- /* The ancestors' transforms move this box too: what is on screen is judged after them. cairo_matrix_t above, undo =...
- `box` (function) `gui/bui_stack.c:1518` `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
- `paint_owned_negz` (function) `gui/bui_stack.c:1634` `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
                ...` -- Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after * that box's own...
- `paint_nested_children` (function) `gui/bui_stack.c:1650` `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...` -- R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open...
- `bui_pop_group_composite` (function) `gui/bui_stack.c:1673` `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,
  ...`

## gui/bui_tabs.c
Depends on: `gui/bui_shared.h`
- `load_settings_page` (function) `gui/bui_tabs.c:12` `static void load_settings_page(browser_window *w, const char *query)` -- bui_tabs — navigation entry (do_load), the tab strip state and the frame painting entry that composes chrome and...
- `arrives` (function) `gui/bui_tabs.c:29` `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
- `strcmp` (function) `gui/bui_tabs.c:111` `&& strcmp(auth_host_buf, w->auth_host) != 0)`
- `resolve` (function) `gui/bui_tabs.c:178` `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
- `tab_save` (function) `gui/bui_tabs.c:215` `void tab_save(browser_window *w)` -- Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same...
- `tab_restore` (function) `gui/bui_tabs.c:244` `void tab_restore(browser_window *w)` -- The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window * keeps none of it.
- `free_live_page` (function) `gui/bui_tabs.c:270` `static void free_live_page(browser_window *w)` -- w->cur_rpolicy = c->cur_rpolicy; w->conn_known = c->conn_known; w->conn_downgrade = c->conn_downgrade...
- `tab_ctx_release` (function) `gui/bui_tabs.c:281` `void tab_ctx_release(tab_ctx *c)` -- } /* Frees the LIVE page's owned state (used when closing the foreground tab). static void...
- `tab_show_ready` (function) `gui/bui_tabs.c:310` `static void tab_show_ready(browser_window *w)` -- if (c->bg_images[i].surface != NULL) cairo_surface_destroy(c->bg_images[i].surface); free(c->bg_images[i].url); }...
- `tab_switch` (function) `gui/bui_tabs.c:319` `void tab_switch(browser_window *w, int idx)` -- browser_free(&c->bs); memset(c, 0, sizeof *c); } /* The tab just brought to the foreground finished loading while...
- `uitab_close` (function) `gui/bui_tabs.c:387` `void uitab_close(browser_window *w, int idx)`
- `chrome_of` (function) `gui/bui_tabs.c:444` `chl_layout chrome_of(const browser_window *w)` -- browser_set_url_bar(&w->bs, (u != NULL) ? u : ""); w->menu_open = 0; w->url_bar_focused = 0; tab_show_ready(w); }...
- `tab_move` (function) `gui/bui_tabs.c:456` `void tab_move(browser_window *w, int from, int to)` -- Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping).
- `tab_title` (function) `gui/bui_tabs.c:483` `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` -- void tab_drag_motion(browser_window *w) { if (!w->tab_dragging) { if (fabs(w->ptr_x - w->tab_press_x) <...
- `tabbar_top` (function) `gui/bui_tabs.c:503` `static double tabbar_top(const browser_window *w)` -- Top of the tab strip: directly under the client-side titlebar (or at the surface * top under server-side decorations).
- `toolbar_top` (function) `gui/bui_tabs.c:510` `double toolbar_top(const browser_window *w)` -- Top of the toolbar: under the tab strip, which is always reserved.
- `content_geometry` (function) `gui/bui_tabs.c:514` `void content_geometry(const browser_window *w, double *top, double *height)`
- `page_side` (function) `gui/bui_tabs.c:544` `static double page_side(const browser_window *w, int side)`
- `content_margin_x` (function) `gui/bui_tabs.c:548` `double content_margin_x(const browser_window *w)`
- `content_margins_x` (function) `gui/bui_tabs.c:559` `static double content_margins_x(const browser_window *w)` -- return (w->doc != NULL) ?
- `content_width` (function) `gui/bui_tabs.c:564` `double content_width(const browser_window *w)`
- `html_center_offset` (function) `gui/bui_tabs.c:574` `double html_center_offset(const browser_window *w)`
- `scrollbar_metrics` (function) `gui/bui_tabs.c:588` `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...` -- Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.
- `scrollbar_drag_to` (function) `gui/bui_tabs.c:616` `void scrollbar_drag_to(browser_window *w)` -- Maps the current pointer Y (less the grab offset) to a scroll offset while the * thumb is being dragged, then repaints.
- `draw_scrollbar` (function) `gui/bui_tabs.c:633` `void draw_scrollbar(cairo_t *cr, const browser_window *w)` -- Paints the scrollbar track and thumb.
- `chrome_hot_at` (function) `gui/bui_tabs.c:672` `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` -- The chrome part under (px, py), packed with its tab (ui_hot).
- `hot_actionable` (function) `gui/bui_tabs.c:684` `int hot_actionable(const browser_window *w, ui_hot hot)` -- A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would * do something: Back/Forward...
- `menu_layout_of` (function) `gui/bui_tabs.c:696` `am_layout menu_layout_of(const browser_window *w)` -- The application menu's geometry (spec/app_menu.md): one am_layout for the painter, * the pointer and the keyboard...

## gui/bui_text.c
Depends on: `gui/bui_shared.h`
- `rc_float_bottom` (function) `gui/bui_text.c:12` `static double rc_float_bottom(const rc_state *s)` -- bui_text — text primitives of the content layout: fonts, shaped slices, fragments, the open line, float exclusions...
- `rc_float_clear` (function) `gui/bui_text.c:21` `void rc_float_clear(rc_state *s)` -- Ends the float context: drops every exclusion and moves cur_top below the tallest one.
- `rc_float_clear_side` (function) `gui/bui_text.c:31` `int rc_float_clear_side(rc_state *s, int clear, double margin)`
- `rc_float_refresh` (function) `gui/bui_text.c:51` `static void rc_float_refresh(rc_state *s, double line_h)` -- Recomputes the open line's float insets for its own cur_top, discarding exclusions the flow has already passed.
- `rc_float_fit_line` (function) `gui/bui_text.c:87` `static void rc_float_fit_line(rc_state *s, double line_h)` -- CSS 2.1 9.5: "if there is not enough horizontal room for the line box beside the float, it is shifted downward until...
- `line_limit` (function) `gui/bui_text.c:106` `double line_limit(const rc_state *s, double content_w)` -- The right edge available to the open line: the block's content width minus what a float steals from the right at...
- `rc_free` (function) `gui/bui_text.c:114` `void rc_free(rc_layout *L)`
- `rc_add_box` (function) `gui/bui_text.c:138` `rc_box *rc_add_box(rc_layout *L)`
- `rc_add_frag` (function) `gui/bui_text.c:151` `rc_frag *rc_add_frag(rc_layout *L)`
- `rc_add_row` (function) `gui/bui_text.c:166` `rc_row *rc_add_row(rc_layout *L)`
- `family_face` (function) `gui/bui_text.c:178` `static const char *family_face(int family)` -- Maps an author font-family bucket (css_font_family) to a Cairo toy-font family. * The engine matches no exact...
- `HarfBuzz` (function) `gui/bui_text.c:189` `* descriptor via HarfBuzz (text_shape);`
- `content_font_ex` (function) `gui/bui_text.c:200` `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...` -- Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers...
- `sites` (function) `gui/bui_text.c:213` `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
- `content_font` (function) `gui/bui_text.c:222` `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
- `set_rgb_alpha` (function) `gui/bui_text.c:229` `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` -- Sets the source color, applying an author opacity (0..100) as an alpha when set * (-1 = fully opaque).
- `utf8_clen` (function) `gui/bui_text.c:238` `size_t utf8_clen(const char *s, size_t n)` -- Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), * clamped to n.
- `draw_slice` (function) `gui/bui_text.c:271` `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` -- Draws a text slice at (x, baseline) in the current content font/source.
- `frag_styled` (function) `gui/bui_text.c:289` `int frag_styled(const rc_frag *f)` -- True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).
- `styled_advance` (function) `gui/bui_text.c:296` `double styled_advance(cairo_t *cr, const rc_frag *f)` -- Advance (px) of a fragment's text under its text-transform + letter-spacing.
- `styled_draw` (function) `gui/bui_text.c:318` `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` -- Draws a fragment's text starting at (x, baseline) under its text-transform + * letter-spacing.
- `block_style` (function) `gui/bui_text.c:341` `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
- `block_margins` (function) `gui/bui_text.c:369` `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...` -- cb_w is the containing block's content width: a PERCENTAGE vertical margin * resolves against it, not against any...
- `area` (function) `gui/bui_text.c:404` `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
- `leave_inline_box` (function) `gui/bui_text.c:464` `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
- `atoms_extend_line` (function) `gui/bui_text.c:493` `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...` -- A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold it, above the baseline for an...
- `line_owner` (function) `gui/bui_text.c:571` `static int line_owner(const rc_layout *L, const rc_state *s)` -- The box around every fragment of the line: the first fragment's, or the parent of the outermost * inline-level box...
- `flush_line` (function) `gui/bui_text.c:582` `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line_height` (function) `gui/bui_text.c:663` `double open_line_height(const rc_state *s, const ui_theme *th)` -- Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static...
- `open_line` (function) `gui/bui_text.c:678` `void open_line(rc_layout *L, rc_state *s)`
- `flow_emit_frag` (function) `gui/bui_text.c:697` `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
- `flow_smallcaps_word` (function) `gui/bui_text.c:770` `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...` -- One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of...

## gui/bui_theme.c
Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`
- `ui_theme_default` (function) `gui/bui_theme.c:15` `ui_theme ui_theme_default(void)` -- bui_theme — presentation palettes for the Wayland/Cairo GUI.
- `ui_theme_dark` (function) `gui/bui_theme.c:91` `ui_theme ui_theme_dark(void)` -- Dark reading palette.
- `ui_theme_sepia` (function) `gui/bui_theme.c:137` `ui_theme ui_theme_sepia(void)` -- Sepia reading palette: warm paper background and dark-brown ink, easier on the eyes for long-form text.
- `ui_theme_for` (function) `gui/bui_theme.c:189` `ui_theme ui_theme_for(int mode)` -- t.menu_bg        = (ui_rgb){ 0.95, 0.90, 0.80 }; t.menu_border    = (ui_rgb){ 0.55, 0.46, 0.32 }; t.menu_text      =...
- `rgb_from_packed` (function) `gui/bui_theme.c:198` `ui_rgb rgb_from_packed(int packed)` -- t.scrollbar_thumb_hot = (ui_rgb){ 0.44, 0.35, 0.22 }; return t; } /* The single place that maps the theme mode to a...
- `set_rgb` (function) `gui/bui_theme.c:203` `void set_rgb(cairo_t *cr, ui_rgb c)`

## gui/bui_valign.c
Depends on: `gui/bui_shared.h`
- `valign_note_frag` (function) `gui/bui_valign.c:10` `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...` -- A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts * where it ends up...
- `valign_extend_line` (function) `gui/bui_valign.c:27` `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` -- : fe->ascent + fe->descent + 2.0 * half_gap; double half = (lead - fe->ascent - fe->descent) / 2.0; double up =...
- `valign_place_line` (function) `gui/bui_valign.c:43` `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` -- The line box is final: the fragments that hang from its edges get their shift, and the ones * inside a raised atom...
- `valign_raise_atom` (function) `gui/bui_valign.c:60` `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` -- An atom with text stands with its first baseline on the line's unless vertical-align says * otherwise. up/down are...
- `valign_ibox_raise` (function) `gui/bui_valign.c:73` `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` -- otherwise. up/down are its border box around that baseline, and come back moved. void valign_raise_atom(const...
- `valign_ibox_offset` (function) `gui/bui_valign.c:85` `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_offset_line` (function) `gui/bui_valign.c:97` `void valign_offset_line(rc_layout *L, const rc_state *s)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_in_atom` (function) `gui/bui_valign.c:118` `int valign_in_atom(const rc_state *s)` -- An atom directly inside another one (an icon in a button) is a line of THAT box: it sets the * outer baseline (CSS...

## gui/bui_window.h
Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
Imported by: `gui/bui_layout.h`
- `painter` (function) `gui/bui_window.h:123` `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...`
- `fields` (function) `gui/bui_window.h:266` `* fields (so the 200+ render/event call sites stay unchanged);`
- `landed` (function) `gui/bui_window.h:472` `* yet when the document landed (spec/anchor.md);`
- `delay` (function) `gui/bui_window.h:489` `* timer delay (tab_page.next_timer_ms);`
- `main` (function) `gui/bui_window.h:668` `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`

## gui/freedom_view.c
Depends on: `include/html_parse.h`, `include/ui.h`
- `main` (function) `gui/freedom_view.c:37` `int main(int argc, char **argv)`

## gui/ui_render.c
Depends on: `include/freedom_config.h`, `include/ui.h`
- `sanitize_utf8_inplace` (function) `gui/ui_render.c:39` `static void sanitize_utf8_inplace(char *s)` -- Rewrites s in place to well-formed UTF-8, replacing any byte that is not part of a valid sequence with '?'....
- `button_rects` (function) `gui/ui_render.c:107` `static void button_rects(const ui_window *w, double *min_x, double *max_x, double *close_x)` -- int    use_csd;    /* draw our own titlebar/controls (compositor has no SSD) int    maximized; double ptr_x, ptr_y...
- `buffer_release` (function) `gui/ui_render.c:115` `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `destroy_buffer` (function) `gui/ui_render.c:122` `static void destroy_buffer(ui_window *w)`
- `ensure_buffer` (function) `gui/ui_render.c:128` `static int ensure_buffer(ui_window *w)`
- `paint` (function) `gui/ui_render.c:159` `static void paint(ui_window *w)`
- `redraw` (function) `gui/ui_render.c:245` `static void redraw(ui_window *w)`
- `wm_base_ping` (function) `gui/ui_render.c:260` `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
- `xdg_surface_configure` (function) `gui/ui_render.c:266` `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
- `toplevel_configure` (function) `gui/ui_render.c:274` `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
- `toplevel_close` (function) `gui/ui_render.c:283` `static void toplevel_close(void *data, struct xdg_toplevel *t)`
- `deco_configure` (function) `gui/ui_render.c:294` `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` -- The compositor tells us the actual decoration mode it granted.
- `ptr_enter` (function) `gui/ui_render.c:305` `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
- `ptr_leave` (function) `gui/ui_render.c:312` `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
- `ptr_motion` (function) `gui/ui_render.c:315` `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
- `ptr_button` (function) `gui/ui_render.c:322` `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...` -- ui_window *w = (ui_window *)d; w->ptr_x = wl_fixed_to_double(x); w->ptr_y = wl_fixed_to_double(y); } static void...
- `ptr_axis` (function) `gui/ui_render.c:344` `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
- `seat_caps` (function) `gui/ui_render.c:367` `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
- `seat_name` (function) `gui/ui_render.c:376` `static void seat_name(void *d, struct wl_seat *s, const char *name)`
- `registry_global` (function) `gui/ui_render.c:383` `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
- `registry_remove` (function) `gui/ui_render.c:401` `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
- `ui_run_text_view` (function) `gui/ui_render.c:410` `ui_status ui_run_text_view(const char *title, const char *text, size_t text_len)`

## include/about_page.h
Imported by: `fuzz/fuzz_settings_page.c`, `gui/bui_window.h`, `src/about_page.c`, `src/browser.c`, `tests/test_about_page.c`
- `ab_query_len` (function) `include/about_page.h:28` `unsigned long ab_query_len(const char *query);` -- Classifies url (case-insensitive name).
- `ab_canonical` (function) `include/about_page.h:31` `const char *ab_canonical(ab_page p);` -- Classifies url (case-insensitive name).

## include/anchor.h
Depends on: `include/dom.h`, `include/js_geom.h`
Imported by: `fuzz/fuzz_anchor.c`, `gui/bui_window.h`, `src/anchor.c`, `src/tab_internal.h`, `tests/test_anchor.c`, `tests/test_tab.c`
- `fit` (function) `include/anchor.h:35` `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decode(const char *in, char *out, size_t...`
- `anc_collect` (function) `include/anchor.h:50` `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap, size_t *nsub);` -- Writes target and its element subtree in preorder (*nsub handles), then the elements that follow the subtree in tree...
- `anc_target_top` (function) `include/anchor.h:57` `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top);` -- The document offset of the target from a FINISHED geometry table (jg_finish): the smallest y among the rects of h[0...
- `anc_target_box` (function) `include/anchor.h:63` `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top, double *bottom);` -- As anc_target_top, plus the target's bottom: the largest y + h among the subtree's rects (= *top when the position...
- `anc_scroll_for` (function) `include/anchor.h:68` `double anc_scroll_for(double top, double max_scroll);` -- The scroll offset that puts top at the top of the viewport, clamped to * [0, max_scroll].

## include/anti_fp.h
Imported by: `include/secure_fetch.h`, `src/anti_fp.c`, `src/identity.c`, `src/js_env.c`, `src/secure_fetch.c`, `src/tab_internal.h`, `tests/test_anti_fp.c`, `tests/test_identity.c`
- `fp_timer_resolution_ms` (function) `include/anti_fp.h:38` `uint64_t fp_timer_resolution_ms(void);`
- `fp_coarsen_time_ms` (function) `include/anti_fp.h:39` `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);`
- `fp_user_agent` (function) `include/anti_fp.h:43` `const char *fp_user_agent(void);`
- `fp_accept_language` (function) `include/anti_fp.h:44` `const char *fp_accept_language(void);`
- `fp_accept_language_header` (function) `include/anti_fp.h:45` `const char *fp_accept_language_header(void);` -- #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define...
- `fp_timezone` (function) `include/anti_fp.h:46` `const char *fp_timezone(void);` -- "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE...
- `fp_platform` (function) `include/anti_fp.h:47` `const char *fp_platform(void);` -- #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define...
- `fp_vendor` (function) `include/anti_fp.h:48` `const char *fp_vendor(void);` -- #define FP_ACCEPT_LANGUAGE_HEADER "en-US,en;q=0.9" /* HTTP Accept-Language header value /* --- clocks: coarse...
- `fp_hardware_concurrency` (function) `include/anti_fp.h:49` `int fp_hardware_concurrency(void);` -- /* --- clocks: coarse granularity against high-resolution timing --- uint64_t fp_timer_resolution_ms(void); uint64_t...
- `fp_device_memory_gb` (function) `include/anti_fp.h:50` `int fp_device_memory_gb(void);`
- `properties` (function) `include/anti_fp.h:53` `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by * js_env and the network layer so JS...`
- `fp_app_code_name` (function) `include/anti_fp.h:57` `const char *fp_app_code_name(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_product` (function) `include/anti_fp.h:58` `const char *fp_product(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_app_name` (function) `include/anti_fp.h:59` `const char *fp_app_name(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_product_sub` (function) `include/anti_fp.h:60` `const char *fp_product_sub(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_oscpu` (function) `include/anti_fp.h:61` `const char *fp_oscpu(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_build_id` (function) `include/anti_fp.h:62` `const char *fp_build_id(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_max_touch_points` (function) `include/anti_fp.h:63` `int fp_max_touch_points(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_on_line` (function) `include/anti_fp.h:64` `int fp_on_line(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_cookie_enabled` (function) `include/anti_fp.h:65` `int fp_cookie_enabled(void);` -- Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network layer so JS and...
- `fp_bucket_screen` (function) `include/anti_fp.h:69` `void fp_bucket_screen(int w, int h, int *out_w, int *out_h);` -- Snaps a screen size to a standard bucket (cuts entropy). out_w/out_h non-NULL. * Picks the largest-area bucket that...
- `fp_perturb` (function) `include/anti_fp.h:74` `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key);` -- Deterministic per-session readback poisoning (canvas/audio): flips only the least-significant bit of a sparse...
- `domain` (function) `include/anti_fp.h:77` `* registrable domain (eTLD+1). Same (session_key, domain) => same key (poisoning * is stable within a site);`
- `probability` (function) `include/anti_fp.h:79` `* keys with overwhelming probability (canvas/audio noise is not linkable across * sites, defeating cross-origin...`
- `fp_origin_key` (function) `include/anti_fp.h:84` `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain);` -- Derives the per-origin readback key from the per-session secret and a site's registrable domain (eTLD+1).

## include/app_menu.h
Imported by: `fuzz/fuzz_app_menu.c`, `gui/browser_ui_internal.h`, `gui/bui_window.h`, `src/app_menu.c`, `tests/test_app_menu.c`
- `am_count` (function) `include/app_menu.h:68` `int am_count(void);` -- const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on...
- `am_item_at` (function) `include/app_menu.h:71` `const am_item *am_item_at(int row);` -- typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel; int     n...
- `am_row_of` (function) `include/app_menu.h:74` `int am_row_of(am_action a);` -- typedef struct am_layout { am_rect panel; int     n;                        /* rows, separators included am_rect...
- `height` (function) `include/app_menu.h:77` `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...`
- `am_hit` (function) `include/app_menu.h:84` `int am_hit(const am_layout *l, double x, double y, am_part *part);` -- The row under (x, y), or -1 outside the panel. *part (may be NULL) receives which part: AM_PART_ROW for an action...
- `am_step` (function) `include/app_menu.h:88` `int am_step(int row, int dir);` -- Keyboard focus: the next row in direction dir (+1 / -1) after `row` that is not a * separator, wrapping around. row...

## include/audio_sink.h
Imported by: `gui/bui_window.h`, `src/audio_sink.c`, `src/mse_player.c`
- `aus_init` (function) `include/audio_sink.h:31` `void aus_init(aus_sink *s, int pipe_bytes);`
- `aus_play` (function) `include/audio_sink.h:33` `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);` -- #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs catch-up bursts #define AUS_PIPE_LIVE (1 <<...
- `aus_stop` (function) `include/audio_sink.h:35` `void aus_stop(aus_sink *s);` -- typedef struct aus_sink { pid_t    pid;          /* player child, 0 = none int      fd;           /* its stdin, -1 =...

## include/block_flow.h
Imported by: `gui/bui_window.h`, `src/block_flow.c`, `tests/test_block_flow.c`
- `ABSENT` (function) `include/block_flow.h:26` `* as ABSENT (0) rather than propagated: a poisoned length must not spread into * the geometry of the rest of the...`
- `bf_collapse_n` (function) `include/block_flow.h:33` `* bf_collapse_n((double[])`
- `bf_margins_adjoin` (function) `include/block_flow.h:43` `int bf_margins_adjoin(double border_px, double padding_px);` -- Whether two vertical margins separated by this much border and padding ADJOIN, i.e. whether they collapse at all...

## include/box_blur.h
Imported by: `fuzz/fuzz_box_blur.c`, `gui/bui_window.h`, `src/box_blur.c`, `tests/test_box_blur.c`
- `bb_box_sizes` (function) `include/box_blur.h:16` `int bb_box_sizes(double sigma, int sizes[3]);` -- The three odd box widths approximating a Gaussian of standard deviation sigma. * Returns 0 (sizes untouched) when...
- `wider` (function) `include/box_blur.h:21` `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...`
- `alpha` (function) `include/box_blur.h:27` `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...`

## include/box_style.h
Depends on: `include/css.h`
Imported by: `gui/bui_mask_img.c`, `gui/bui_window.h`, `include/box_tree.h`, `src/box_style.c`, `src/box_tree.c`, `src/dom_debug.c`, `src/page_view_internal.h`, `src/render_doc.c`, `tests/test_box_style.c`, `tests/test_dom_debug.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`
- `box` (function) `include/box_style.h:115` `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...`
- `BX_TROLE_NONE` (function) `include/box_style.h:144` `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...`
- `bx_display_name` (function) `include/box_style.h:156` `const char *bx_display_name(bx_display d);` -- Stable, short English name of a display type for structured/agent output.
- `bx_width_cap` (function) `include/box_style.h:183` `double bx_width_cap(int w_px, int w_pct, double avail_w);` -- Effective width cap combining the px cap (w_px, 0 = none) with a symbolic per-mille cap (w_pct, 0 = none; Hito 32)...
- `bx_width_cap2` (function) `include/box_style.h:188` `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` -- The used width cap of an element: the tighter of its `width` (w_px, w_pct) and its `max-width` (mw_px, mw_pct), each...
- `bx_replaced_box` (function) `include/box_style.h:207` `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` -- CSS Sizing 4 section 4: when one axis is definite and an aspect-ratio is present, the ratio supplies the other.
- `bx_border_box_h` (function) `include/box_style.h:221` `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` -- Border-box height for a DECLARED height under box-sizing (CSS 2.1 10.6.3, CSS Box Sizing 3 section 4).
- `block` (function) `include/box_style.h:227` `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...`
- `bx_line_height_px` (function) `include/box_style.h:240` `double bx_line_height_px(int line_scale, double font_px);` -- The used line-height in px of text at font_px for a css line_scale value (spec/box_style.md 4c): 0 = normal (returns...
- `bx_definite_content_h` (function) `include/box_style.h:242` `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);`
- `page` (function) `include/box_style.h:246` `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...`
- `bx_lp_px` (function) `include/box_style.h:268` `double bx_lp_px(int px_val, int pct_pm, double basis);` -- half plus pct_pm per-mille of `basis`.
- `bx_rel_shift` (function) `include/box_style.h:274` `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` -- position:relative (CSS 2.1 9.4.3): the shift of one axis from its two insets (px + per-mille, the pair of a...
- `bx_content_cap` (function) `include/box_style.h:282` `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` -- Content-width cap adjusted for box-sizing (2026-07-11).
- `bx_border_span` (function) `include/box_style.h:293` `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` -- The border-inclusive span the painter lays a box out with (its content plus left/right border; padding sits outside it).
- `bx_flex_max_clamp` (function) `include/box_style.h:299` `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` -- Flexbox 1 9.2.3: an item's OUTER flex base size clamped by its max-width (the hypothetical main size). mw_cap <= 0 =...
- `bx_flex_min_clamp` (function) `include/box_style.h:305` `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` -- The min-width half of the same clamp (Flexbox 9.2.3): an outer base below the item's min-width (converted to the...
- `bx_background_layer` (function) `include/box_style.h:338` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);`

## include/box_tree.h
Depends on: `include/box_style.h`, `include/flex_layout.h`, `include/page_view.h`
Imported by: `fuzz/fuzz_box_tree.c`, `gui/bui_window.h`, `src/box_tree.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_box_tree.c`
- `closed` (function) `include/box_tree.h:34` `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...`
- `one` (function) `include/box_tree.h:101` `* of forcing them all onto one (flex-wrap);`
- `line` (function) `include/box_tree.h:122` `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...`
- `node` (function) `include/box_tree.h:169` `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...`
- `bt_abs_auto_shift` (function) `include/box_tree.h:209` `double bt_abs_auto_shift(double avail, double size, int horizontal);` -- Offset of an absolutely positioned box between two declared insets when BOTH its margins on that axis are auto (CSS...
- `bt_position_of` (function) `include/box_tree.h:214` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` -- Border-box origin of the single positioned box i, by the rules of bt_resolve_positioning_ex and without its paint...
- `flow` (function) `include/box_tree.h:222` `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);`
- `bottom` (function) `include/box_tree.h:229` `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...`
- `placed` (function) `include/box_tree.h:236` `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....`
- `bt_box_hidden` (function) `include/box_tree.h:254` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` -- Stage 2b visibility gate: 1 when the box at `bid` or any ancestor on the parent_id chain has visibility...
- `bt_in_subtree` (function) `include/box_tree.h:260` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` -- 1 when box `bid` is `root` or a descendant of it on the parent_id chain, else 0 (ancestors, siblings, out-of-range...
- `bt_oof_anchor` (function) `include/box_tree.h:274` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` -- Stage 2d out-of-flow subtree classification (spec/box_engine.md).
- `bt_oof_root` (function) `include/box_tree.h:275` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);`
- `bt_fixed_pinned` (function) `include/box_tree.h:287` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` -- Viewport pinning (spec/box_engine.md "Fixed pinned to the viewport"): 1 when box `bid` is position:fixed or lies...
- `insets` (function) `include/box_tree.h:291` `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...`
- `bt_containing_block` (function) `include/box_tree.h:301` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` -- The containing block of box i as the positioning solver resolves it: the viewport for FIXED (and for ABSOLUTE with...
- `bt_defer_roots` (function) `include/box_tree.h:324` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` -- (an absolute backdrop, say) comes EARLIER in the tree than S, S must paint above it -- but the painter draws all...

## include/browser.h
Imported by: `fuzz/fuzz_browser.c`, `gui/bui_window.h`, `src/browser.c`, `tests/test_browser.c`
- `state` (function) `include/browser.h:76` `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);`
- `browser_free` (function) `include/browser.h:80` `void browser_free(browser_state *bs);` -- Zero-initialise or reset a state.
- `browser_set_page` (function) `include/browser.h:85` `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);`
- `one` (function) `include/browser.h:104` `* A navigate while pending first aborts the pending one (the new one replaces it);`
- `browser_commit_pending` (function) `include/browser.h:107` `void browser_commit_pending(browser_state *bs);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_abort_pending` (function) `include/browser.h:108` `int browser_abort_pending(browser_state *bs);`
- `browser_has_pending` (function) `include/browser.h:109` `int browser_has_pending(const browser_state *bs);`
- `browser_entry_doc` (function) `include/browser.h:112` `int browser_entry_doc(const browser_state *bs, size_t pos);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_doc_index` (function) `include/browser.h:116` `int browser_doc_index(const browser_state *bs);` -- Index of the current entry within its document's contiguous run of entries (0 for * the entry the document was...
- `browser_set_entry_scroll` (function) `include/browser.h:122` `void browser_set_entry_scroll(browser_state *bs, double scroll);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_entry_scroll` (function) `include/browser.h:123` `double browser_entry_scroll(const browser_state *bs);`
- `browser_can_back` (function) `include/browser.h:126` `int browser_can_back(const browser_state *bs);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_can_forward` (function) `include/browser.h:127` `int browser_can_forward(const browser_state *bs);`
- `browser_current_url` (function) `include/browser.h:128` `const char *browser_current_url(const browser_state *bs);`
- `browser_is_exception` (function) `include/browser.h:131` `int browser_is_exception(const browser_state *bs, const char *host);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_url_bar_selection` (function) `include/browser.h:163` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` -- If a selection exists, writes its start offset and length and returns 1; else 0. * Lets the GUI copy/cut the...
- `browser_url_bar_delete_selection` (function) `include/browser.h:167` `int browser_url_bar_delete_selection(browser_state *bs);` -- Removes the selected range (if any), placing the cursor at its start; returns 1 if * something was removed, else 0.
- `copied` (function) `include/browser.h:175` `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...`
- `browser_status_text` (function) `include/browser.h:182` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` -- Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown...
- `browser_closed_pop` (function) `include/browser.h:197` `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` -- Takes the most recently closed URL into out[cap].

## include/cached_fetch.h
Depends on: `include/http_cache.h`, `include/secure_fetch.h`
Imported by: `gui/bui_window.h`, `src/cached_fetch.c`, `tests/test_cached_fetch.c`
- `cf_set_store` (function) `include/cached_fetch.h:30` `void cf_set_store(hc_store *store);` -- Cache-aware GET.
- `cf_store` (function) `include/cached_fetch.h:31` `hc_store *cf_store(void);`
- `cf_attach_redirect_memory` (function) `include/cached_fetch.h:38` `void cf_attach_redirect_memory(hc_store *store);` -- conditional GET is sent to the stored FINAL url and a 304 serves the stored body. sf_status cf_get_with(hc_store...

## include/canvas2d.h
Depends on: `include/freedom_config.h`
Imported by: `fuzz/fuzz_canvas2d.c`, `src/canvas2d.c`, `src/js_canvas.c`, `tests/test_canvas2d.c`
- `c2d_free` (function) `include/canvas2d.h:51` `void c2d_free(c2d_canvas *c);`
- `c2d_width` (function) `include/canvas2d.h:55` `uint32_t c2d_width(const c2d_canvas *c);`
- `c2d_height` (function) `include/canvas2d.h:56` `uint32_t c2d_height(const c2d_canvas *c);`
- `c2d_save` (function) `include/canvas2d.h:59` `void c2d_save(c2d_canvas *c);` -- Setting width/height: cleared to transparent and the context state reset (also for the * same size).
- `c2d_restore` (function) `include/canvas2d.h:60` `void c2d_restore(c2d_canvas *c);`
- `c2d_set_transform` (function) `include/canvas2d.h:61` `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);`
- `c2d_transform` (function) `include/canvas2d.h:62` `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);`
- `c2d_get_transform` (function) `include/canvas2d.h:63` `void c2d_get_transform(const c2d_canvas *c, double m[6]);`
- `c2d_set_global_alpha` (function) `include/canvas2d.h:64` `void c2d_set_global_alpha(c2d_canvas *c, double a);`
- `c2d_global_alpha` (function) `include/canvas2d.h:65` `double c2d_global_alpha(const c2d_canvas *c);`
- `c2d_composite` (function) `include/canvas2d.h:69` `const char *c2d_composite(const c2d_canvas *c);`
- `c2d_set_line_width` (function) `include/canvas2d.h:70` `void c2d_set_line_width(c2d_canvas *c, double w);`
- `c2d_set_line_cap` (function) `include/canvas2d.h:71` `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);`
- `c2d_set_line_join` (function) `include/canvas2d.h:72` `void c2d_set_line_join(c2d_canvas *c, c2d_join join);`
- `c2d_set_miter_limit` (function) `include/canvas2d.h:73` `void c2d_set_miter_limit(c2d_canvas *c, double m);`
- `c2d_set_smoothing` (function) `include/canvas2d.h:76` `void c2d_set_smoothing(c2d_canvas *c, int on);`
- `c2d_set_color` (function) `include/canvas2d.h:79` `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);` -- A Compositing 1 operation name ("source-over", "multiply", ...).
- `c2d_set_none` (function) `include/canvas2d.h:85` `void c2d_set_none(c2d_canvas *c, int which);` -- Gradients: stops are (offset, r, g, b, a) quintuples, offsets in [0,1], n <= C2D_MAX_STOPS. * kind 0 = linear...
- `c2d_begin_path` (function) `include/canvas2d.h:88` `void c2d_begin_path(c2d_canvas *c);` -- Gradients: stops are (offset, r, g, b, a) quintuples, offsets in [0,1], n <= C2D_MAX_STOPS. * kind 0 = linear...
- `c2d_move_to` (function) `include/canvas2d.h:89` `void c2d_move_to(c2d_canvas *c, double x, double y);`
- `c2d_line_to` (function) `include/canvas2d.h:90` `void c2d_line_to(c2d_canvas *c, double x, double y);`
- `c2d_close_path` (function) `include/canvas2d.h:91` `void c2d_close_path(c2d_canvas *c);`
- `c2d_quad_to` (function) `include/canvas2d.h:92` `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);`
- `c2d_bezier_to` (function) `include/canvas2d.h:93` `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);`
- `c2d_rect` (function) `include/canvas2d.h:99` `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_fill` (function) `include/canvas2d.h:100` `void c2d_fill(c2d_canvas *c, int evenodd);`
- `c2d_stroke` (function) `include/canvas2d.h:101` `void c2d_stroke(c2d_canvas *c);`
- `c2d_clip` (function) `include/canvas2d.h:102` `void c2d_clip(c2d_canvas *c, int evenodd);`
- `c2d_is_point_in_path` (function) `include/canvas2d.h:103` `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);`
- `c2d_path_stash` (function) `include/canvas2d.h:107` `void c2d_path_stash(c2d_canvas *c);` -- Path2D support: set the current path aside (one level), replay another, then bring it back.
- `c2d_path_unstash` (function) `include/canvas2d.h:108` `void c2d_path_unstash(c2d_canvas *c);`
- `c2d_fill_rect` (function) `include/canvas2d.h:111` `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);` -- Path2D support: set the current path aside (one level), replay another, then bring it back.
- `c2d_stroke_rect` (function) `include/canvas2d.h:112` `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_clear_rect` (function) `include/canvas2d.h:113` `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);`
- `c2d_pixels` (function) `include/canvas2d.h:135` `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `c2d_take_dirty` (function) `include/canvas2d.h:137` `int c2d_take_dirty(c2d_canvas *c);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `c2d_parse_color` (function) `include/canvas2d.h:141` `int c2d_parse_color(const char *s, double rgba[4]);` -- The surface as premultiplied ARGB32 (flushed), valid until the next operation.
- `written` (function) `include/canvas2d.h:143` `* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4]...`

## include/chrome_layout.h
Imported by: `fuzz/fuzz_chrome_layout.c`, `gui/browser_ui_internal.h`, `src/chrome_layout.c`, `tests/test_chrome_layout.c`
- `chl_set_actions` (function) `include/chrome_layout.h:94` `void chl_set_actions(chl_layout *l, int n);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_rect` (function) `include/chrome_layout.h:97` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_close_rect` (function) `include/chrome_layout.h:98` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);`
- `chl_rect_has` (function) `include/chrome_layout.h:101` `int chl_rect_has(chl_rect r, double x, double y);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_drop_index` (function) `include/chrome_layout.h:109` `int chl_tab_drop_index(const chl_layout *l, double x);` -- Absolute index of the visible tab slot under x (clamped to the visible tabs): where a * dragged tab dropped at x...
- `chl_move_index` (function) `include/chrome_layout.h:113` `int chl_move_index(int i, int from, int to);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_for_digit` (function) `include/chrome_layout.h:116` `int chl_tab_for_digit(int digit, int tab_count);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_fallback_title` (function) `include/chrome_layout.h:121` `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` -- A tab label for a page without <title> (Firefox): a file's name for file: URLs and local paths, otherwise the URL...
- `chl_identity_label` (function) `include/chrome_layout.h:172` `const char *chl_identity_label(chl_identity id);` -- CHL_ID_CLASSICAL,   /* https, TLS 1.3 classical key exchange CHL_ID_WEAK,        /* https under the per-host...

## include/compositor.h
Imported by: `gui/bui_window.h`, `src/box_tree.c`, `src/compositor.c`, `tests/test_compositor.c`
- `cx_forms_stacking_context` (function) `include/compositor.h:60` `int cx_forms_stacking_context(const cx_style *s);` -- Does this box establish a stacking context?
- `cx_item_compare` (function) `include/compositor.h:80` `int cx_item_compare(const cx_item *a, const cx_item *b);` -- Total paint order: layer ascending, then z-index ascending (auto == 0), then document order ascending.
- `cx_sort` (function) `include/compositor.h:84` `void cx_sort(cx_item *items, size_t n);` -- Stable in-place sort of `items` into paint order (uses cx_item_compare).
- `cx_ink_reach` (function) `include/compositor.h:91` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` -- How far (px, >= 0) a box's paint may reach beyond its border box (spec/compositor.md, tanda 95): each outset...
- `cx_span_visible` (function) `include/compositor.h:95` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` -- 1 when [top - reach, top + h + reach] touches [view_top, view_top + view_h] (edges * included), else 0.

## include/css.h
Depends on: `include/css_color.h`, `include/css_counter.h`, `include/css_mq.h`
Imported by: `fuzz/fuzz_css.c`, `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_text_case.c`, `gui/bui_mask_img.c`, `gui/bui_theme.c`, `gui/bui_window.h`, `include/box_style.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_decl.h`, `include/css_select.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `src/box_tree.c`, `src/compositor.c`, `src/css_atrule.c`, `src/css_box.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_text.c`, `src/css_values.c`, `src/dom_debug.c`, `src/grid_tracks.c`, `src/js_native.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/tab_internal.h`, `src/text_case.c`, `src/text_shape.c`, `tests/test_box_tree.c`, `tests/test_compositor.c`, `tests/test_css.c`, `tests/test_css_drops.c`, `tests/test_css_gradient.c`, `tests/test_css_length.c`, `tests/test_css_text.c`, `tests/test_css_values.c`, `tests/test_dom_debug.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`, `tests/test_tab.c`, `tests/test_text_case.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`
- `verbatim` (function) `include/css.h:100` `* the quoted row strings verbatim (flex_layout parses them);`
- `POINTER` (function) `include/css.h:244` `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);`
- `container` (function) `include/css.h:720` `* container (Display 3 section 2);`
- `family` (function) `include/css.h:776` `* LOCAL family (spec/text_shape.md section 7);`
- `translate` (function) `include/css.h:950` `* translate()/translateX()/translateY();`
- `scaleY` (function) `include/css.h:951` `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);`
- `declared` (function) `include/css.h:955` `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...`
- `element` (function) `include/css.h:960` `* so two different rules matching the same element (e.g. one setting * translate, a more specific one setting...`
- `slots` (function) `include/css.h:967` `* parse time into ALL seven slots (singular matrices fail closed);`
- `parent` (function) `include/css.h:1078` `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);`
- `css_sheet_uses_counters` (function) `include/css.h:1123` `int css_sheet_uses_counters(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_viewport_h` (function) `include/css.h:1126` `double css_sheet_viewport_h(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_uses_containers` (function) `include/css.h:1130` `int css_sheet_uses_containers(const css_sheet *sheet);` -- 1 when the sheet holds any rule gated by an @container condition: only then does * the engine need to track query...
- `palette` (function) `include/css.h:1147` `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...`
- `them` (function) `include/css.h:1202` `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...`
- `css_free` (function) `include/css.h:1210` `void css_free(css_sheet *s);` -- Replaces every U+FFFF in s[0,n) (UTF-8 EF BF BF) by U+FFFD in place, so hostile text can never * spell...
- `order` (function) `include/css.h:1213` `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....`
- `inherited_px` (function) `include/css.h:1330` `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...`
- `css_ua_heading_em` (function) `include/css.h:1342` `double css_ua_heading_em(int level);` -- The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em...
- `name` (function) `include/css.h:1347` `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...`
- `css_font_face_count` (function) `include/css.h:1357` `size_t css_font_face_count(const css_sheet *sheet);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_font_face_at` (function) `include/css.h:1358` `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);`
- `css_resolve_anim_keyframes` (function) `include/css.h:1366` `void css_resolve_anim_keyframes(css_style *s, const css_sheet *sheet);` -- Resolve @keyframes: scans sheet->keyframes[] for a name matching s->anim_name (first-char match).
- `css_sheet_state_hit` (function) `include/css.h:1371` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` -- True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and...

## include/css_atrule.h
Imported by: `src/css_atrule.c`, `src/css_internal.h`, `tests/test_css_atrule.c`
- `car_supports` (function) `include/css_atrule.h:30` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` -- The questions @supports asks the caller's own engine. prop is lowercased and * both strings are trimmed and...
- `car_layer_rank` (function) `include/css_atrule.h:41` `int car_layer_rank(car_layers *L, const char *name, size_t len);` -- Rank (1..CAR_MAX_LAYERS) of the layer whose full dotted name is name[0,len), registering it on first sight. len == 0...
- `car_effective_spec` (function) `include/css_atrule.h:45` `int car_effective_spec(int spec, int layer, int important);` -- Folds layer rank and specificity into one comparable value (layer first). layer * 0 = unlayered.

## include/css_box.h
Depends on: `include/css_decl.h`
Imported by: `src/css_box.c`, `src/css_internal.h`, `src/css_mq.c`, `src/css_text.c`, `tests/test_css_box.c`
- `cb_length_px` (function) `include/css_box.h:15` `int cb_length_px(const char *v, double *px);`
- `cb_interp_len_px` (function) `include/css_box.h:17` `int cb_interp_len_px(const char *v, double *px);` -- #ifdef __cplusplus #error "Freedom is pure C (C11).
- `block` (function) `include/css_box.h:21` `* For contexts with no element and no containing block (media query values). */ int cb_math_length_px(const char *v...`
- `cb_interp_len` (function) `include/css_box.h:23` `int cb_interp_len(const char *v, int allow_auto, int *out);`
- `cb_emit_len` (function) `include/css_box.h:24` `int cb_emit_len(css_decl *dst, int cap, int slot, const char *val, int allow_auto, int allow_neg);`
- `cb_expand_box4` (function) `include/css_box.h:26` `int cb_expand_box4(const char *val, int slot_top, int allow_auto, int allow_neg, css_decl *dst, int cap);`
- `cb_expand_box2` (function) `include/css_box.h:28` `int cb_expand_box2(const char *val, int slot_start, int slot_end, int allow_auto, int allow_neg, css_decl *dst, int...`
- `cb_interp_lp` (function) `include/css_box.h:30` `int cb_interp_lp(const char *v, int allow_auto, int allow_pct, int *out_px, int *out_pm);`
- `cb_value_em_milli` (function) `include/css_box.h:32` `int cb_value_em_milli(const char *v);`
- `rectangle` (function) `include/css_box.h:34` `* rectangle (top, right, bottom, left): px[i] + pm[i]/1000 of the border box (height for * top/bottom, width for...`
- `cb_lp_can_be_nonneg` (function) `include/css_box.h:38` `int cb_lp_can_be_nonneg(int px_val, int pct_pm);`
- `cb_next_ws_token` (function) `include/css_box.h:39` `int cb_next_ws_token(const char **p, char *tok, size_t cap);`
- `cb_interp_align` (function) `include/css_box.h:40` `int cb_interp_align(const char *v);`
- `cb_interp_fontsize_ex` (function) `include/css_box.h:41` `int cb_interp_fontsize_ex(const char *v, int *abs_out);`
- `cb_interp_lineheight` (function) `include/css_box.h:42` `int cb_interp_lineheight(const char *v);`
- `cb_interp_weight` (function) `include/css_box.h:43` `int cb_interp_weight(const char *v);`
- `cb_interp_style` (function) `include/css_box.h:44` `int cb_interp_style(const char *v);`
- `cb_interp_textdeco` (function) `include/css_box.h:45` `int cb_interp_textdeco(const char *v);`
- `cb_interp_display` (function) `include/css_box.h:46` `int cb_interp_display(const char *v);`
- `cb_interp_gap` (function) `include/css_box.h:47` `int cb_interp_gap(const char *v);`
- `cb_interp_justify` (function) `include/css_box.h:48` `int cb_interp_justify(const char *v);`
- `cb_interp_gridcols` (function) `include/css_box.h:49` `int cb_interp_gridcols(const char *v);`
- `cb_expand_grid_template_cols` (function) `include/css_box.h:50` `int cb_expand_grid_template_cols(const char *val, css_decl *dst, int cap);`
- `strings` (function) `include/css_box.h:52` `* Quoted area strings (the grid-template shorthand's row half) are skipped. */ int...`

## include/css_chain.h
Depends on: `include/css.h`, `include/css_select.h`
Imported by: `src/css_chain.c`, `src/dom.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_page_view.c`
- `cch_path_new` (function) `include/css_chain.h:70` `cch_path *cch_path_new(void);`
- `cch_path_free` (function) `include/css_chain.h:71` `void cch_path_free(cch_path *pa);`
- `cch_element_matches` (function) `include/css_chain.h:82` `int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);` -- Nonzero iff the parsed selector *sel matches element `el`, built against the same bounded ancestor/sibling/attribute...
- `lacks` (function) `include/css_chain.h:86` `* the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a * query that scans a...`
- `cch_element_matches_any_in` (function) `include/css_chain.h:93` `int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n, lxb_dom_element_t *scope);` -- As cch_element_matches_any, with :scope bound to `scope` (Element.querySelector/matches/closest); * NULL keeps the...
- `COMPARED` (function) `include/css_chain.h:99` `* pointer is only ever COMPARED (a detached element is never freed while the document * lives). Returns 1 when the...`
- `cch_state_of` (function) `include/css_chain.h:113` `cch_state *cch_state_of(lxb_dom_node_t *doc_node);` -- doc_node's state, created zeroed on the first call (it lives as long as the document).
- `cch_state_matters` (function) `include/css_chain.h:118` `int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);` -- True when some rule of sheet could style the document differently in *now than in *was: an element that gained or...
- `box` (function) `include/css_chain.h:121` `* generated box (css_resolve_pseudo) against the same element context. * font_size is el's own COMPUTED font-size...`

## include/css_color.h
Imported by: `gui/bui_theme.c`, `gui/bui_window.h`, `include/css.h`, `src/canvas2d.c`, `src/css_box.c`, `src/css_color.c`, `src/css_gradient.c`, `src/css_internal.h`, `src/css_text.c`, `src/css_values.c`, `src/page_view_internal.h`, `src/pres_hints.c`, `src/svg_paint.c`, `src/svg_render.c`, `tests/test_css_color.c`
- `cc_pack` (function) `include/css_color.h:49` `int cc_pack(cc_rgb c);` -- Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for the pipeline's "no color"...


Next: [API_p7.md](API_p7.md)
