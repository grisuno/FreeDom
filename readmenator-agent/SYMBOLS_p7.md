# Symbols (page 7 of 42)
Previous: [SYMBOLS_p6.md](SYMBOLS_p6.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `store_edit` | function | `gui/bui_sites.c:63` | `static int store_edit(browser_window *w, int sel, const char *host, he_edit op)` |
| `CLIP_BY_PATH` | macro | `gui/bui_stack.c:149` | `#define CLIP_BY_PATH` |
| `H2R` | macro | `gui/bui_stack.c:664` | `#define H2R(p,q,t)` |
| `_GNU_SOURCE` | macro | `gui/bui_stack.c:6` | `#define _GNU_SOURCE` |
| `behind_count` | function | `gui/bui_stack.c:964` | `size_t behind_count(const browser_window *w, const rc_layout *L)` |
| `box` | function | `gui/bui_stack.c:1300` | `* content belongs to that box (painted by its own positioned entry). */     if (sub == NULL)` |
| `box_forms_stacking_context` | function | `gui/bui_stack.c:245` | `int box_forms_stacking_context(const pv_box_def *def)` |
| `box_transform_matrix` | function | `gui/bui_stack.c:850` | `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m);` |
| `box_within` | function | `gui/bui_stack.c:1000` | `int box_within(const rd_doc *doc, int box, int root)` |
| `bui_blend_operator` | function | `gui/bui_stack.c:281` | `static cairo_operator_t bui_blend_operator(int mix_blend)` |
| `bui_build_mask` | function | `gui/bui_stack.c:411` | `static cairo_surface_t *bui_build_mask(cairo_t *cr, const pv_box_def *def, const rc_box *bx_in,  ...` |
| `bui_gaussian_blur_surface` | function | `gui/bui_stack.c:309` | `static void bui_gaussian_blur_surface(cairo_t *cr, cairo_surface_t *surf, double sigma)` |
| `bui_group_end` | function | `gui/bui_stack.c:912` | `bui_group_end(cr, w, group, bx, left, origin,                              &(bui_mask_ctx)` |
| `bui_group_end` | function | `gui/bui_stack.c:1459` | `bui_group_end(cr, w, group, &L->boxes[j], left, origin,                                     &(bui...` |
| `bui_mask_ref_rect` | function | `gui/bui_stack.c:395` | `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` |
| `bui_paint_backdrop_blur` | function | `gui/bui_stack.c:339` | `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,                                 ...` |
| `bui_pop_group_composite` | function | `gui/bui_stack.c:540` | `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, d...` |
| `clip_chain` | function | `gui/bui_stack.c:158` | `static int clip_chain(const rd_doc *doc, int bid, int own, int out[OV_MAX_DEPTH])` |
| `clip_to_shape` | function | `gui/bui_stack.c:140` | `static int clip_to_shape(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, doubl...` |
| `compositing` | function | `gui/bui_stack.c:928` | `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...` |
| `corner` | function | `gui/bui_stack.c:572` | `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);` |
| `fill` | function | `gui/bui_stack.c:814` | `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...` |
| `frag_in_pass` | function | `gui/bui_stack.c:1017` | `int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f)` |
| `fragment` | function | `gui/bui_stack.c:94` | `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using  * blk->block_id alo...` |
| `limits` | function | `gui/bui_stack.c:772` | `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box  * grouped this w...` |
| `made` | function | `gui/bui_stack.c:608` | `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...` |
| `ov_box_bounds` | function | `gui/bui_stack.c:19` | `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` |
| `ov_clip_to` | function | `gui/bui_stack.c:78` | `static void ov_clip_to(cairo_t *cr, const pv_box_def *d, double bw, double bh,                   ...` |
| `ov_content_rect` | function | `gui/bui_stack.c:62` | `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,                             do...` |
| `ov_reconcile` | function | `gui/bui_stack.c:230` | `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...` |
| `ov_reconcile_at` | function | `gui/bui_stack.c:184` | `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,                       ...` |
| `ov_reconcile_box` | function | `gui/bui_stack.c:235` | `void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int...` |
| `paint_box_and_direct_rows` | function | `gui/bui_stack.c:825` | `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,               ...` |
| `paint_nested_children` | function | `gui/bui_stack.c:1434` | `void paint_nested_children(cairo_t *cr, browser_window *w,                                    con...` |
| `paint_oof_sub` | function | `gui/bui_stack.c:1047` | `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,                        ...` |
| `paint_owned_negz` | function | `gui/bui_stack.c:1417` | `void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,           ...` |
| `paint_positioned_one` | function | `gui/bui_stack.c:1122` | `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,                    ...` |
| `paint_positioned_placed` | function | `gui/bui_stack.c:1160` | `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,          ...` |
| `pinned_dy` | function | `gui/bui_stack.c:980` | `static double pinned_dy(const browser_window *w, int box_index)` |
| `pinned_dy_at` | function | `gui/bui_stack.c:975` | `double pinned_dy_at(const browser_window *w, int box_index, double pin)` |
| `row_holds_boxes` | function | `gui/bui_stack.c:804` | `static int row_holds_boxes(const rc_layout *L, const rc_row *r, int owner)` |
| `row_in_pass` | function | `gui/bui_stack.c:1024` | `int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r)` |
| `rows` | function | `gui/bui_stack.c:93` | `* RC_IMAGE rows (see its declaration);` |
| `shape_path` | function | `gui/bui_stack.c:106` | `static int shape_path(cairo_t *cr, const pv_box_def *def, double x, double y, double bw, double bh)` |
| `sub_defer_root` | function | `gui/bui_stack.c:987` | `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` |
| `sub_is_queued` | function | `gui/bui_stack.c:1010` | `static int sub_is_queued(const browser_window *w, const rc_oof_sub *sub, int box, int anchor)` |
| `the` | function | `gui/bui_stack.c:712` | `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...` |
| `box_of` | function | `gui/bui_sticky.c:30` | `static const rc_box *box_of(const rc_layout *S, int bid)` |
| `carried` | function | `gui/bui_sticky.c:19` | `static double carried(const stick_ctx *c, int bid)` |
| `inset_px` | function | `gui/bui_sticky.c:61` | `static double inset_px(int px, int pct, double h)` |
| `scrollport` | function | `gui/bui_sticky.c:38` | `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` |
| `settle` | function | `gui/bui_sticky.c:66` | `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy, ...` |
| `stick_ctx` | struct | `gui/bui_sticky.c:12` | `` |
| `sticky_apply` | function | `gui/bui_sticky.c:90` | `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)` |
| `_GNU_SOURCE` | macro | `gui/bui_tabs.c:6` | `#define _GNU_SOURCE` |
| `arrives` | function | `gui/bui_tabs.c:44` | `* on screen until the result arrives (deliver_fetch_result renders it). about:blank  * and local ...` |
| `chrome_hot_at` | function | `gui/bui_tabs.c:794` | `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` |
| `chrome_of` | function | `gui/bui_tabs.c:543` | `chl_layout chrome_of(const browser_window *w)` |
| `content_geometry` | function | `gui/bui_tabs.c:616` | `void content_geometry(const browser_window *w, double *top, double *height)` |
| `content_left` | function | `gui/bui_tabs.c:691` | `double content_left(const browser_window *w)` |
| `content_margin_x` | function | `gui/bui_tabs.c:650` | `double content_margin_x(const browser_window *w)` |
| `content_margins_x` | function | `gui/bui_tabs.c:661` | `static double content_margins_x(const browser_window *w)` |
| `content_width` | function | `gui/bui_tabs.c:671` | `double content_width(const browser_window *w)` |
| `draw_scrollbar` | function | `gui/bui_tabs.c:751` | `void draw_scrollbar(cairo_t *cr, browser_window *w)` |
| `free_live_page` | function | `gui/bui_tabs.c:357` | `static void free_live_page(browser_window *w)` |
| `hot_actionable` | function | `gui/bui_tabs.c:806` | `int hot_actionable(const browser_window *w, ui_hot hot)` |
| `html_center_offset` | function | `gui/bui_tabs.c:681` | `double html_center_offset(const browser_window *w)` |
| `load_bookmarks_page` | function | `gui/bui_tabs.c:27` | `static void load_bookmarks_page(browser_window *w, const char *url)` |
| `load_settings_page` | function | `gui/bui_tabs.c:12` | `static void load_settings_page(browser_window *w, const char *query)` |
| `menu_layout_of` | function | `gui/bui_tabs.c:818` | `am_layout menu_layout_of(const browser_window *w)` |
| `page_side` | function | `gui/bui_tabs.c:646` | `static double page_side(const browser_window *w, int side)` |
| `page_sleep` | function | `gui/bui_tabs.c:310` | `static void page_sleep(browser_window *w)` |
| `resolve` | function | `gui/bui_tabs.c:193` | `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...` |
| `root_cap` | function | `gui/bui_tabs.c:666` | `double root_cap(const rd_doc *doc)` |
| `scrollbar_drag_to` | function | `gui/bui_tabs.c:727` | `void scrollbar_drag_to(browser_window *w)` |
| `scrollbar_hot` | function | `gui/bui_tabs.c:743` | `int scrollbar_hot(const browser_window *w)` |
| `scrollbar_metrics` | function | `gui/bui_tabs.c:699` | `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,                 ...` |
| `strcmp` | function | `gui/bui_tabs.c:112` | `&& strcmp(auth_host_buf, w->auth_host) != 0)` |
| `tab_ctx_release` | function | `gui/bui_tabs.c:369` | `void tab_ctx_release(tab_ctx *c)` |
| `tab_move` | function | `gui/bui_tabs.c:557` | `void tab_move(browser_window *w, int from, int to)` |
| `tab_new_as` | function | `gui/bui_tabs.c:437` | `void tab_new_as(browser_window *w, const char *url, uint32_t uid)` |
| `tab_restore` | function | `gui/bui_tabs.c:276` | `void tab_restore(browser_window *w)` |
| `tab_save` | function | `gui/bui_tabs.c:242` | `void tab_save(browser_window *w)` |
| `tab_show_ready` | function | `gui/bui_tabs.c:399` | `static void tab_show_ready(browser_window *w)` |
| `tab_switch` | function | `gui/bui_tabs.c:408` | `void tab_switch(browser_window *w, int idx)` |
| `tab_title` | function | `gui/bui_tabs.c:584` | `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` |
| `tab_wake` | function | `gui/bui_tabs.c:348` | `void tab_wake(browser_window *w)` |
| `tabbar_top` | function | `gui/bui_tabs.c:604` | `static double tabbar_top(const browser_window *w)` |
| `tabs_sleep` | function | `gui/bui_tabs.c:330` | `void tabs_sleep(browser_window *w)` |
| `toolbar_top` | function | `gui/bui_tabs.c:611` | `double toolbar_top(const browser_window *w)` |
| `uitab_close` | function | `gui/bui_tabs.c:484` | `void uitab_close(browser_window *w, int idx)` |
| `wipe_text` | function | `gui/bui_tabs.c:307` | `static void wipe_text(char *s, size_t n)` |
| `HarfBuzz` | function | `gui/bui_text.c:231` | `* descriptor via HarfBuzz (text_shape);` |
| `LINE_FIT_SLACK` | macro | `gui/bui_text.c:137` | `#define LINE_FIT_SLACK` |
| `_GNU_SOURCE` | macro | `gui/bui_text.c:6` | `#define _GNU_SOURCE` |
| `area` | function | `gui/bui_text.c:477` | `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding  * and border...` |
| `atoms_extend_line` | function | `gui/bui_text.c:566` | `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,                        ...` |
| `block_margins` | function | `gui/bui_text.c:429` | `void block_margins(const ui_theme *th, const rd_block *b,                           double cb_w, ...` |
| `block_style` | function | `gui/bui_text.c:401` | `void block_style(const ui_theme *th, const rd_block *b,                         double *size, int...` |
| `break_line` | function | `gui/bui_text.c:776` | `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `content_font` | function | `gui/bui_text.c:264` | `void content_font(cairo_t *cr, double size, int bold, int italic, int family,                    ...` |
| `content_font_ex` | function | `gui/bui_text.c:242` | `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,                 ...` |
| `draw_bullet` | function | `gui/bui_text.c:361` | `static void draw_bullet(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `draw_slice` | function | `gui/bui_text.c:313` | `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` |
| `end_line_before` | function | `gui/bui_text.c:818` | `void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...` |
| `family_face` | function | `gui/bui_text.c:220` | `static const char *family_face(int family)` |
| `flow_emit_frag` | function | `gui/bui_text.c:844` | `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,                         ...` |
| `flow_smallcaps_word` | function | `gui/bui_text.c:912` | `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,                               ...` |
| `flush_line` | function | `gui/bui_text.c:705` | `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `frag_styled` | function | `gui/bui_text.c:331` | `int frag_styled(const rc_frag *f)` |
| `it` | function | `gui/bui_text.c:834` | `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...` |
| `leave_inline_box` | function | `gui/bui_text.c:537` | `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)` |
| `line_limit` | function | `gui/bui_text.c:138` | `double line_limit(const rc_state *s, double content_w)` |
| `line_note_box` | function | `gui/bui_text.c:657` | `void line_note_box(rc_state *s, double asc, double desc, double lead)` |
| `line_note_strut` | function | `gui/bui_text.c:670` | `void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b)` |
| `line_owner` | function | `gui/bui_text.c:645` | `static int line_owner(const rc_layout *L, const rc_state *s)` |
| `nothing` | function | `gui/bui_text.c:683` | `* nothing (an empty block opening one) takes the block's own leading when `fallback`. */ static d...` |
| `open_line` | function | `gui/bui_text.c:824` | `void open_line(rc_layout *L, rc_state *s)` |
| `open_line_height` | function | `gui/bui_text.c:769` | `double open_line_height(const rc_state *s, const ui_theme *th)` |
| `rc_add_box` | function | `gui/bui_text.c:175` | `rc_box *rc_add_box(rc_layout *L)` |
| `rc_add_frag` | function | `gui/bui_text.c:189` | `rc_frag *rc_add_frag(rc_layout *L)` |
| `rc_add_row` | function | `gui/bui_text.c:204` | `rc_row *rc_add_row(rc_layout *L)` |
| `rc_clear_before` | function | `gui/bui_text.c:57` | `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...` |
| `rc_float_band` | function | `gui/bui_text.c:68` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,         ...` |
| `rc_float_bottom` | function | `gui/bui_text.c:12` | `double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/bui_text.c:21` | `void rc_float_clear(rc_state *s)` |
| `rc_float_clear_side` | function | `gui/bui_text.c:31` | `int rc_float_clear_side(rc_state *s, int clear, double margin)` |
| `rc_float_fit_line` | function | `gui/bui_text.c:122` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_next` | function | `gui/bui_text.c:81` | `double rc_float_next(const rc_state *s, double y)` |
| `rc_float_refresh` | function | `gui/bui_text.c:93` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_free` | function | `gui/bui_text.c:148` | `void rc_free(rc_layout *L)` |
| `set_rgb_alpha` | function | `gui/bui_text.c:271` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `sites` | function | `gui/bui_text.c:255` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `slice_box_side` | function | `gui/bui_text.c:462` | `static void slice_box_side(rc_box *bx, int right)` |
| `styled_advance` | function | `gui/bui_text.c:338` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:377` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:280` | `size_t utf8_clen(const char *s, size_t n)` |
| `TSEL_CONTEXT` | macro | `gui/bui_textsel.c:16` | `#define TSEL_CONTEXT` |
| `TSEL_PAGE_MAX` | macro | `gui/bui_textsel.c:17` | `#define TSEL_PAGE_MAX` |
| `TSEL_SCROLL_MS` | macro | `gui/bui_textsel.c:15` | `#define TSEL_SCROLL_MS` |
| `TSEL_SLOP` | macro | `gui/bui_textsel.c:14` | `#define TSEL_SLOP` |
| `_GNU_SOURCE` | macro | `gui/bui_textsel.c:6` | `#define _GNU_SOURCE` |
| `block_of` | function | `gui/bui_textsel.c:143` | `static size_t block_of(const struct text_sel *t, const char *addr)` |
| `by_text` | function | `gui/bui_textsel.c:40` | `static int by_text(const void *a, const void *c)` |
| `bytes_before` | function | `gui/bui_textsel.c:204` | `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)` |
| `collect` | function | `gui/bui_textsel.c:177` | `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,    ...` |
| `drop_blocks` | function | `gui/bui_textsel.c:49` | `static void drop_blocks(struct text_sel *t)` |
| `drop_text` | function | `gui/bui_textsel.c:57` | `static void drop_text(struct text_sel *t)` |
| `extend_to` | function | `gui/bui_textsel.c:318` | `static void extend_to(struct text_sel *t, txs_pos p)` |
| `is_text` | function | `gui/bui_textsel.c:45` | `static int is_text(const rd_block *b)` |
| `keep_text` | function | `gui/bui_textsel.c:72` | `static void keep_text(struct text_sel *t)` |
| `piece_room` | function | `gui/bui_textsel.c:164` | `static int piece_room(pieces *q)` |
| `pieces` | struct | `gui/bui_textsel.c:162` | `` |
| `pos_at` | function | `gui/bui_textsel.c:222` | `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)` |
| `source_of` | function | `gui/bui_textsel.c:157` | `static const char *source_of(const rc_frag *f, size_t *len)` |
| `synced` | function | `gui/bui_textsel.c:89` | `static struct text_sel *synced(browser_window *w)` |
| `tell_page` | function | `gui/bui_textsel.c:269` | `static void tell_page(browser_window *w)` |
| `text_sel` | struct | `gui/bui_textsel.c:19` | `` |
| `textsel_all` | function | `gui/bui_textsel.c:307` | `void textsel_all(browser_window *w)` |
| `textsel_cancel_press` | function | `gui/bui_textsel.c:303` | `void textsel_cancel_press(browser_window *w)` |
| `textsel_clear` | function | `gui/bui_textsel.c:293` | `void textsel_clear(browser_window *w)` |
| `textsel_free` | function | `gui/bui_textsel.c:63` | `void textsel_free(browser_window *w)` |
| `textsel_motion` | function | `gui/bui_textsel.c:357` | `int textsel_motion(browser_window *w, double x, double y)` |
| `textsel_over_text` | function | `gui/bui_textsel.c:255` | `int textsel_over_text(browser_window *w, double x, double y)` |
| `textsel_paint_frag` | function | `gui/bui_textsel.c:400` | `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,                  ...` |
| `textsel_press` | function | `gui/bui_textsel.c:327` | `void textsel_press(browser_window *w, double x, double y, int shift)` |
| `textsel_release` | function | `gui/bui_textsel.c:372` | `int textsel_release(browser_window *w)` |
| `textsel_step` | function | `gui/bui_textsel.c:381` | `int textsel_step(browser_window *w)` |
| `textsel_sync` | function | `gui/bui_textsel.c:395` | `void textsel_sync(browser_window *w)` |
| `textsel_text` | function | `gui/bui_textsel.c:260` | `const char *textsel_text(browser_window *w, size_t *len)` |
| `rgb_from_packed` | function | `gui/bui_theme.c:199` | `ui_rgb rgb_from_packed(int packed)` |
| `set_rgb` | function | `gui/bui_theme.c:204` | `void set_rgb(cairo_t *cr, ui_rgb c)` |
| `ui_theme_dark` | function | `gui/bui_theme.c:92` | `ui_theme ui_theme_dark(void)` |
| `ui_theme_default` | function | `gui/bui_theme.c:15` | `ui_theme ui_theme_default(void)` |
| `ui_theme_for` | function | `gui/bui_theme.c:190` | `ui_theme ui_theme_for(int mode)` |
| `ui_theme_sepia` | function | `gui/bui_theme.c:138` | `ui_theme ui_theme_sepia(void)` |
| `_GNU_SOURCE` | macro | `gui/bui_unlock.c:7` | `#define _GNU_SOURCE` |
| `act_on` | function | `gui/bui_unlock.c:131` | `static void act_on(browser_window *w, int act)` |
| `can_lock` | function | `gui/bui_unlock.c:232` | `static int can_lock(const browser_window *w)` |
| `cover` | function | `gui/bui_unlock.c:234` | `static void cover(browser_window *w)` |
| `history_back` | function | `gui/bui_unlock.c:94` | `static void history_back(browser_window *w)` |
| `lay` | function | `gui/bui_unlock.c:28` | `static const stp_layout *lay(browser_window *w, cairo_t *cr)` |
| `lock_clock` | function | `gui/bui_unlock.c:226` | `static uint64_t lock_clock(void)` |
| `lock_now` | function | `gui/bui_unlock.c:260` | `void lock_now(browser_window *w)` |
| `lock_step` | function | `gui/bui_unlock.c:279` | `int lock_step(browser_window *w)` |
| `lock_used` | function | `gui/bui_unlock.c:269` | `int lock_used(browser_window *w)` |
| `screen_free` | function | `gui/bui_unlock.c:191` | `static void screen_free(browser_window *w)` |
| `screen_new` | function | `gui/bui_unlock.c:180` | `static struct unlock_ui *screen_new(browser_window *w, const char *dir)` |
| `seal_trails` | function | `gui/bui_unlock.c:85` | `static void seal_trails(browser_window *w, int seal)` |
| `try_password` | function | `gui/bui_unlock.c:113` | `static void try_password(browser_window *w)` |
| `under_key` | function | `gui/bui_unlock.c:39` | `static char *under_key(const char *text, int seal, void *ctx)` |
| `unlock_field` | function | `gui/bui_unlock.c:34` | `tf_field *unlock_field(browser_window *w)` |
| `unlock_hover` | function | `gui/bui_unlock.c:168` | `void unlock_hover(browser_window *w)` |
| `unlock_key` | function | `gui/bui_unlock.c:137` | `void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)` |
| `unlock_paint` | function | `gui/bui_unlock.c:173` | `void unlock_paint(cairo_t *cr, browser_window *w)` |
| `unlock_press` | function | `gui/bui_unlock.c:156` | `void unlock_press(browser_window *w, uint32_t serial)` |
| `unlock_run` | function | `gui/bui_unlock.c:198` | `int unlock_run(browser_window *w, const char *dir)` |
| `unlock_ui` | struct | `gui/bui_unlock.c:16` | `` |
| `wipe_leftovers` | function | `gui/bui_unlock.c:69` | `static void wipe_leftovers(browser_window *w)` |
| `valign_extend_line` | function | `gui/bui_valign.c:28` | `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` |
| `valign_half_ex` | function | `gui/bui_valign.c:61` | `double valign_half_ex(const rc_state *s)` |
| `valign_ibox_offset` | function | `gui/bui_valign.c:92` | `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` |
| `valign_ibox_raise` | function | `gui/bui_valign.c:80` | `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` |
| `valign_in_atom` | function | `gui/bui_valign.c:125` | `int valign_in_atom(const rc_state *s)` |
| `valign_note_frag` | function | `gui/bui_valign.c:11` | `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,  ...` |
| `valign_offset_line` | function | `gui/bui_valign.c:104` | `void valign_offset_line(rc_layout *L, const rc_state *s)` |
| `valign_place_line` | function | `gui/bui_valign.c:44` | `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` |
| `valign_raise_atom` | function | `gui/bui_valign.c:67` | `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` |
| `_GNU_SOURCE` | macro | `gui/bui_webreq.c:6` | `#define _GNU_SOURCE` |
| `ask_wait` | function | `gui/bui_webreq.c:58` | `static unsigned ask_wait(void)` |
| `describe` | function | `gui/bui_webreq.c:39` | `static wr_request describe(ext_req *q, int status)` |
| `ext_gate_set` | function | `gui/bui_webreq.c:20` | `void ext_gate_set(xh_group *g)` |
| `ext_hop` | function | `gui/bui_webreq.c:125` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...` |
| `ext_request_ask` | function | `gui/bui_webreq.c:64` | `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)` |
| `ext_request_done` | function | `gui/bui_webreq.c:71` | `void ext_request_done(ext_req *q, int status)` |
| `ext_request_file` | function | `gui/bui_webreq.c:211` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...` |
| `ext_request_headers` | function | `gui/bui_webreq.c:77` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...` |
| `ext_response_judge` | function | `gui/bui_webreq.c:180` | `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)` |
| `frame_of` | function | `gui/bui_webreq.c:27` | `static int frame_of(const char *url)` |
| `hop_ends` | function | `gui/bui_webreq.c:107` | `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` |
| `refresh` | function | `gui/bui_webreq.c:173` | `static void refresh(char **field, const char *lines, const char *name)` |
| `same_document` | function | `gui/bui_webreq.c:34` | `static int same_document(const char *a, const char *b)` |
| `storage_forget_note` | function | `gui/bui_webreq.c:114` | `void storage_forget_note(char **list, const char *url, const char *headers)` |
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:219` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:1077` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:1075` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:169` | `#define OMNI_MAX_SUGG` |
| `UI_ACTIVATION_MS` | macro | `gui/bui_window.h:141` | `#define UI_ACTIVATION_MS` |
| `UI_AREA_ROWS` | macro | `gui/bui_window.h:181` | `#define UI_AREA_ROWS` |
| `UI_AREA_SCROLL_W` | macro | `gui/bui_window.h:182` | `#define UI_AREA_SCROLL_W` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:139` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:140` | `#define UI_BTN_MIDDLE` |
| `UI_BTN_RIGHT` | macro | `gui/bui_window.h:143` | `#define UI_BTN_RIGHT` |
| `UI_BULLET_CENTRE` | macro | `gui/bui_window.h:151` | `#define UI_BULLET_CENTRE` |
| `UI_BULLET_RISE` | macro | `gui/bui_window.h:152` | `#define UI_BULLET_RISE` |
| `UI_BULLET_SIZE` | macro | `gui/bui_window.h:150` | `#define UI_BULLET_SIZE` |
| `UI_BULLET_STROKE` | macro | `gui/bui_window.h:153` | `#define UI_BULLET_STROKE` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:201` | `#define UI_BUTTON_HPAD` |
| `UI_COLOR_H` | macro | `gui/bui_window.h:183` | `#define UI_COLOR_H` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:193` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:167` | `#define UI_CURSOR_SIZE` |
| `UI_DBLCLICK_MS` | macro | `gui/bui_window.h:142` | `#define UI_DBLCLICK_MS` |
| `UI_FACES_MAX` | macro | `gui/bui_window.h:326` | `#define UI_FACES_MAX` |
| `UI_FADE_MAX` | macro | `gui/bui_window.h:445` | `#define UI_FADE_MAX` |
| `UI_FIELD_AVG_ADVANCE` | macro | `gui/bui_window.h:179` | `#define UI_FIELD_AVG_ADVANCE` |
| `UI_FIELD_AVG_SERIF` | macro | `gui/bui_window.h:180` | `#define UI_FIELD_AVG_SERIF` |
| `UI_FIELD_COLS` | macro | `gui/bui_window.h:178` | `#define UI_FIELD_COLS` |
| `UI_FIELD_RADIUS` | macro | `gui/bui_window.h:185` | `#define UI_FIELD_RADIUS` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:202` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:226` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:227` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:228` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:258` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:199` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:190` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:200` | `#define UI_INPUT_WIDTH` |
| `UI_ISCROLL_W` | macro | `gui/bui_window.h:159` | `#define UI_ISCROLL_W` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:147` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:138` | `#define UI_MARGIN` |
| `UI_MAX_MEDIA_BARS` | macro | `gui/bui_window.h:261` | `#define UI_MAX_MEDIA_BARS` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:314` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:170` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:210` | `#define UI_OVERLINE_OFFSET` |
| `UI_PLACEHOLDER_OPACITY` | macro | `gui/bui_window.h:175` | `#define UI_PLACEHOLDER_OPACITY` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:924` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:164` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:158` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:160` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_THIN` | macro | `gui/bui_window.h:157` | `#define UI_SCROLLBAR_THIN` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:156` | `#define UI_SCROLLBAR_W` |
| `UI_SELECT_ARROW_W` | macro | `gui/bui_window.h:187` | `#define UI_SELECT_ARROW_W` |
| `UI_SELECT_BOX_ARROW_W` | macro | `gui/bui_window.h:188` | `#define UI_SELECT_BOX_ARROW_W` |
| `UI_SELECT_CHEVRON_W` | macro | `gui/bui_window.h:189` | `#define UI_SELECT_CHEVRON_W` |
| `UI_SELECT_PAD_L` | macro | `gui/bui_window.h:186` | `#define UI_SELECT_PAD_L` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:214` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:209` | `#define UI_STRIKE_OFFSET` |
| `UI_TICK_SIZE` | macro | `gui/bui_window.h:184` | `#define UI_TICK_SIZE` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:168` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:137` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:171` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:207` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:208` | `#define UI_UNDERLINE_THICK` |
| `WIN_NAV_BROWSER` | macro | `gui/bui_window.h:912` | `#define WIN_NAV_BROWSER` |
| `addr` | type_alias | `gui/bui_window.h:899` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:1000` | `typedef struct fetch_prep { int allowlisted;` |
| `asc` | type_alias | `gui/bui_window.h:234` | `typedef struct field_box { double x, y, w, h, lh, asc;` |
| `browser_window` | struct | `gui/bui_window.h:414` | `` |
| `bs` | type_alias | `gui/bui_window.h:383` | `typedef struct tab_ctx { browser_state bs;` |
| `debug_hub` | type_alias | `gui/bui_window.h:910` | `typedef struct debug_hub debug_hub;` |
| `delay` | function | `gui/bui_window.h:589` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:1011` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:1000` | `` |
| `field_box` | struct | `gui/bui_window.h:234` | `` |
| `fields` | function | `gui/bui_window.h:318` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:900` | `` |
| `frag_pass` | struct | `gui/bui_window.h:634` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:909` | `typedef struct freebug_window freebug_window;` |
| `gui_load` | struct | `gui/bui_window.h:1009` | `` |
| `gui_load` | struct | `gui/bui_window.h:1080` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:984` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:956` | `` |
| `l` | type_alias | `gui/bui_window.h:1080` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:572` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:955` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:807` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `node` | type_alias | `gui/bui_window.h:262` | `typedef struct ui_media_bar { dom_node_id node;` |
| `page_live` | struct | `gui/bui_window.h:328` | `` |
| `pl` | type_alias | `gui/bui_window.h:946` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `repl_edges` | struct | `gui/bui_window.h:946` | `` |
| `sub_defer_item` | struct | `gui/bui_window.h:624` | `` |
| `tab_ctx` | struct | `gui/bui_window.h:384` | `` |
| `tab_page` | struct | `gui/bui_window.h:915` | `` |
| `ui_bg_image` | struct | `gui/bui_window.h:303` | `` |
| `ui_hot` | type_alias | `gui/bui_window.h:225` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/bui_window.h:288` | `` |
| `ui_input_state` | struct | `gui/bui_window.h:236` | `` |
| `ui_media_bar` | struct | `gui/bui_window.h:262` | `` |
| `win_act` | struct | `gui/bui_window.h:772` | `` |
| `write_fd` | type_alias | `gui/bui_window.h:1010` | `typedef struct fetch_job { int write_fd;` |
| `_GNU_SOURCE` | macro | `gui/bui_xform.c:7` | `#define _GNU_SOURCE` |
| `box_is_transformed` | function | `gui/bui_xform.c:13` | `int box_is_transformed(const pv_box_def *d)` |
| `box_transform_matrix` | function | `gui/bui_xform.c:42` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,                      ...` |
| `bui_skew_tan` | function | `gui/bui_xform.c:35` | `static double bui_skew_tan(double deg)` |
| `cull_band` | function | `gui/bui_xform.c:128` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` |
| `flow_matrix` | function | `gui/bui_xform.c:102` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,      ...` |
| `flow_span_shown` | function | `gui/bui_xform.c:144` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,  ...` |
| `flow_unproject` | function | `gui/bui_xform.c:201` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,   ...` |
| `frag_matrix` | function | `gui/bui_xform.c:188` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,  ...` |
| `positioned_matrix` | function | `gui/bui_xform.c:156` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,      ...` |
| `positioned_unproject` | function | `gui/bui_xform.c:175` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,   ...` |
| `_POSIX_C_SOURCE` | macro | `gui/freedom_view.c:10` | `#define _POSIX_C_SOURCE` |
| `main` | function | `gui/freedom_view.c:37` | `int main(int argc, char **argv)` |
| `UI_BTN_LEFT` | macro | `gui/ui_render.c:32` | `#define UI_BTN_LEFT` |
| `UI_BTN_W` | macro | `gui/ui_render.c:31` | `#define UI_BTN_W` |
| `UI_FONT_SIZE` | macro | `gui/ui_render.c:28` | `#define UI_FONT_SIZE` |
| `UI_MARGIN` | macro | `gui/ui_render.c:29` | `#define UI_MARGIN` |
| `UI_TITLEBAR_H` | macro | `gui/ui_render.c:30` | `#define UI_TITLEBAR_H` |
| `_GNU_SOURCE` | macro | `gui/ui_render.c:10` | `#define _GNU_SOURCE` |
| `buffer_release` | function | `gui/ui_render.c:115` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `button_rects` | function | `gui/ui_render.c:107` | `static void button_rects(const ui_window *w, double *min_x, double *max_x, double *close_x)` |
| `deco_configure` | function | `gui/ui_render.c:294` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `destroy_buffer` | function | `gui/ui_render.c:122` | `static void destroy_buffer(ui_window *w)` |
| `ensure_buffer` | function | `gui/ui_render.c:128` | `static int ensure_buffer(ui_window *w)` |
| `paint` | function | `gui/ui_render.c:159` | `static void paint(ui_window *w)` |
| `ptr_axis` | function | `gui/ui_render.c:344` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_button` | function | `gui/ui_render.c:322` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/ui_render.c:305` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_leave` | function | `gui/ui_render.c:312` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/ui_render.c:315` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraw` | function | `gui/ui_render.c:245` | `static void redraw(ui_window *w)` |
| `registry_global` | function | `gui/ui_render.c:383` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/ui_render.c:401` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `sanitize_utf8_inplace` | function | `gui/ui_render.c:39` | `static void sanitize_utf8_inplace(char *s)` |
| `seat_caps` | function | `gui/ui_render.c:367` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/ui_render.c:376` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `toplevel_close` | function | `gui/ui_render.c:283` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/ui_render.c:274` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `ui_run_text_view` | function | `gui/ui_render.c:410` | `ui_status ui_run_text_view(const char *title, const char *text, size_t text_len)` |
| `ui_window` | struct | `gui/ui_render.c:67` | `` |
| `wm_base_ping` | function | `gui/ui_render.c:260` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `xdg_surface_configure` | function | `gui/ui_render.c:266` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `FREEDOM_ABOUT_PAGE_H` | macro | `include/about_page.h:2` | `#define FREEDOM_ABOUT_PAGE_H` |
| `ab_canonical` | function | `include/about_page.h:32` | `const char *ab_canonical(ab_page p);` |
| `ab_page` | enum | `include/about_page.h:14` | `` |
| `ab_query_len` | function | `include/about_page.h:29` | `unsigned long ab_query_len(const char *query);` |
| `AAP_HASH_HEX` | macro | `include/addon_api.h:19` | `#define AAP_HASH_HEX` |
| `AAP_ID_MAX` | macro | `include/addon_api.h:17` | `#define AAP_ID_MAX` |
| `AAP_ORIGIN` | macro | `include/addon_api.h:16` | `#define AAP_ORIGIN` |
| `AAP_URL_MAX` | macro | `include/addon_api.h:18` | `#define AAP_URL_MAX` |
| `FREEDOM_ADDON_API_H` | macro | `include/addon_api.h:2` | `#define FREEDOM_ADDON_API_H` |
| `aap_origin_ok` | function | `include/addon_api.h:32` | `int aap_origin_ok(const char *url);` |
| `aap_parse` | function | `include/addon_api.h:35` | `int aap_parse(const char *data, size_t len, aap_req *out);` |
| `aap_req` | struct | `include/addon_api.h:23` | `` |
| `aap_verb` | enum | `include/addon_api.h:21` | `` |
| `verb` | type_alias | `include/addon_api.h:22` | `typedef struct aap_req { aap_verb verb;` |
| `ANC_MAX_FRAGMENT` | macro | `include/anchor.h:23` | `#define ANC_MAX_FRAGMENT` |
| `ANC_MAX_HANDLES` | macro | `include/anchor.h:24` | `#define ANC_MAX_HANDLES` |
| `FREEDOM_ANCHOR_H` | macro | `include/anchor.h:2` | `#define FREEDOM_ANCHOR_H` |
| `anc_collect` | function | `include/anchor.h:50` | `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, size_t cap, size_t *nsub);` |
| `anc_kind` | enum | `include/anchor.h:26` | `` |
| `anc_scroll_for` | function | `include/anchor.h:68` | `double anc_scroll_for(double top, double max_scroll);` |
| `anc_target_box` | function | `include/anchor.h:63` | `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top, double *bottom);` |
| `anc_target_top` | function | `include/anchor.h:57` | `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsub, double *top);` |
| `fit` | function | `include/anchor.h:35` | `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decode(const char *in, char *out, size_t...` |
| `FP_ACCEPT_LANGUAGE` | macro | `include/anti_fp.h:33` | `#define FP_ACCEPT_LANGUAGE` |
| `FP_ACCEPT_LANGUAGE_HEADER` | macro | `include/anti_fp.h:34` | `#define FP_ACCEPT_LANGUAGE_HEADER` |
| `FP_TIMER_RESOLUTION_MS` | macro | `include/anti_fp.h:22` | `#define FP_TIMER_RESOLUTION_MS` |
| `FP_USER_AGENT` | macro | `include/anti_fp.h:31` | `#define FP_USER_AGENT` |
| `FREEDOM_ANTI_FP_H` | macro | `include/anti_fp.h:2` | `#define FREEDOM_ANTI_FP_H` |
| `domain` | function | `include/anti_fp.h:77` | `* registrable domain (eTLD+1). Same (session_key, domain) => same key (poisoning * is stable within a site);` |
| `fp_accept_language` | function | `include/anti_fp.h:44` | `const char *fp_accept_language(void);` |
| `fp_accept_language_header` | function | `include/anti_fp.h:45` | `const char *fp_accept_language_header(void);` |
| `fp_app_code_name` | function | `include/anti_fp.h:57` | `const char *fp_app_code_name(void);` |
| `fp_app_name` | function | `include/anti_fp.h:59` | `const char *fp_app_name(void);` |
| `fp_bucket_screen` | function | `include/anti_fp.h:69` | `void fp_bucket_screen(int w, int h, int *out_w, int *out_h);` |
| `fp_build_id` | function | `include/anti_fp.h:62` | `const char *fp_build_id(void);` |
| `fp_coarsen_time_ms` | function | `include/anti_fp.h:39` | `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);` |
| `fp_cookie_enabled` | function | `include/anti_fp.h:65` | `int fp_cookie_enabled(void);` |
| `fp_device_memory_gb` | function | `include/anti_fp.h:50` | `int fp_device_memory_gb(void);` |
| `fp_hardware_concurrency` | function | `include/anti_fp.h:49` | `int fp_hardware_concurrency(void);` |
| `fp_max_touch_points` | function | `include/anti_fp.h:63` | `int fp_max_touch_points(void);` |
| `fp_on_line` | function | `include/anti_fp.h:64` | `int fp_on_line(void);` |
| `fp_origin_key` | function | `include/anti_fp.h:84` | `uint64_t fp_origin_key(uint64_t session_key, const char *registrable_domain);` |
| `fp_oscpu` | function | `include/anti_fp.h:61` | `const char *fp_oscpu(void);` |
| `fp_perturb` | function | `include/anti_fp.h:74` | `void fp_perturb(uint8_t *buf, size_t len, uint64_t session_key);` |
| `fp_platform` | function | `include/anti_fp.h:47` | `const char *fp_platform(void);` |
| `fp_product` | function | `include/anti_fp.h:58` | `const char *fp_product(void);` |
| `fp_product_sub` | function | `include/anti_fp.h:60` | `const char *fp_product_sub(void);` |
| `fp_timer_resolution_ms` | function | `include/anti_fp.h:38` | `uint64_t fp_timer_resolution_ms(void);` |
| `fp_timezone` | function | `include/anti_fp.h:46` | `const char *fp_timezone(void);` |
| `fp_user_agent` | function | `include/anti_fp.h:43` | `const char *fp_user_agent(void);` |
| `fp_vendor` | function | `include/anti_fp.h:48` | `const char *fp_vendor(void);` |
| `probability` | function | `include/anti_fp.h:79` | `* keys with overwhelming probability (canvas/audio noise is not linkable across * sites, defeating cross-origin...` |
| `properties` | function | `include/anti_fp.h:53` | `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by * js_env and the network layer so JS...` |
| `AM_GAP_Y` | macro | `include/app_menu.h:21` | `#define AM_GAP_Y` |
| `AM_MAX_ROWS` | macro | `include/app_menu.h:24` | `#define AM_MAX_ROWS` |
| `AM_PAD` | macro | `include/app_menu.h:20` | `#define AM_PAD` |
| `AM_PANEL_W` | macro | `include/app_menu.h:15` | `#define AM_PANEL_W` |
| `AM_ROW_H` | macro | `include/app_menu.h:16` | `#define AM_ROW_H` |
| `AM_ROW_MIN_H` | macro | `include/app_menu.h:17` | `#define AM_ROW_MIN_H` |
| `AM_SEP_H` | macro | `include/app_menu.h:19` | `#define AM_SEP_H` |
| `AM_ZOOM_BTN_W` | macro | `include/app_menu.h:22` | `#define AM_ZOOM_BTN_W` |
| `AM_ZOOM_H` | macro | `include/app_menu.h:18` | `#define AM_ZOOM_H` |
| `AM_ZOOM_LABEL_W` | macro | `include/app_menu.h:23` | `#define AM_ZOOM_LABEL_W` |
| `FREEDOM_APP_MENU_H` | macro | `include/app_menu.h:2` | `#define FREEDOM_APP_MENU_H` |
| `action` | type_alias | `include/app_menu.h:53` | `typedef struct am_item { am_action action;` |
| `am_action` | enum | `include/app_menu.h:26` | `` |
| `am_count` | function | `include/app_menu.h:71` | `int am_count(void);` |
| `am_hit` | function | `include/app_menu.h:87` | `int am_hit(const am_layout *l, double x, double y, am_part *part);` |
| `am_item` | struct | `include/app_menu.h:54` | `` |
| `am_item_at` | function | `include/app_menu.h:74` | `const am_item *am_item_at(int row);` |
| `am_layout` | struct | `include/app_menu.h:63` | `` |
| `am_part` | enum | `include/app_menu.h:46` | `` |
| `am_rect` | struct | `include/app_menu.h:61` | `` |
| `am_row_of` | function | `include/app_menu.h:77` | `int am_row_of(am_action a);` |
| `am_step` | function | `include/app_menu.h:91` | `int am_step(int row, int dir);` |
| `h` | type_alias | `include/app_menu.h:60` | `typedef struct am_rect { double x, y, w, h;` |
| `height` | function | `include/app_menu.h:80` | `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...` |
| `panel` | type_alias | `include/app_menu.h:62` | `typedef struct am_layout { am_rect panel;` |
| `AUS_PIPE_HLS` | macro | `include/audio_sink.h:19` | `#define AUS_PIPE_HLS` |
| `AUS_PIPE_LIVE` | macro | `include/audio_sink.h:20` | `#define AUS_PIPE_LIVE` |
| `FREEDOM_AUDIO_SINK_H` | macro | `include/audio_sink.h:2` | `#define FREEDOM_AUDIO_SINK_H` |
| `aus_init` | function | `include/audio_sink.h:31` | `void aus_init(aus_sink *s, int pipe_bytes);` |
| `aus_play` | function | `include/audio_sink.h:33` | `void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);` |
| `aus_sink` | struct | `include/audio_sink.h:22` | `` |
| `aus_stop` | function | `include/audio_sink.h:35` | `void aus_stop(aus_sink *s);` |
| `pid` | type_alias | `include/audio_sink.h:21` | `typedef struct aus_sink { pid_t pid;` |
| `ABSENT` | function | `include/block_flow.h:26` | `* as ABSENT (0) rather than propagated: a poisoned length must not spread into * the geometry of the rest of the...` |
| `FREEDOM_BLOCK_FLOW_H` | macro | `include/block_flow.h:11` | `#define FREEDOM_BLOCK_FLOW_H` |
| `bf_collapse_n` | function | `include/block_flow.h:33` | `* bf_collapse_n((double[])` |
| `bf_margins_adjoin` | function | `include/block_flow.h:43` | `int bf_margins_adjoin(double border_px, double padding_px);` |
| `FREEDOM_BLUR_CACHE_H` | macro | `include/blur_cache.h:2` | `#define FREEDOM_BLUR_CACHE_H` |
| `bbc_blur` | function | `include/blur_cache.h:23` | `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma);` |
| `bbc_bytes` | function | `include/blur_cache.h:25` | `size_t bbc_bytes(const bbc_cache *c);` |
| `bbc_cache` | type_alias | `include/blur_cache.h:12` | `typedef struct bbc_cache bbc_cache;` |
| `bbc_free` | function | `include/blur_cache.h:18` | `void bbc_free(bbc_cache *c);` |
| `bbc_hits` | function | `include/blur_cache.h:26` | `size_t bbc_hits(const bbc_cache *c);` |
| `bbc_new` | function | `include/blur_cache.h:17` | `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries);` |
| `BIO_MAX_FILE` | macro | `include/bookmark_io.h:18` | `#define BIO_MAX_FILE` |
| `FREEDOM_BOOKMARK_IO_H` | macro | `include/bookmark_io.h:2` | `#define FREEDOM_BOOKMARK_IO_H` |
| `bio_export_html` | function | `include/bookmark_io.h:45` | `char *bio_export_html(const bm_tree *t, size_t *len);` |
| `bio_format` | enum | `include/bookmark_io.h:20` | `` |
| `bio_format_name` | function | `include/bookmark_io.h:48` | `const char *bio_format_name(bio_format f);` |
| `bio_stats` | struct | `include/bookmark_io.h:36` | `` |
| `bio_status` | enum | `include/bookmark_io.h:27` | `` |
| `format` | type_alias | `include/bookmark_io.h:35` | `typedef struct bio_stats { bio_format format;` |
| `BKP_ROW_H` | macro | `include/bookmark_page.h:19` | `#define BKP_ROW_H` |
| `BKP_SIDE_FOLDERS` | macro | `include/bookmark_page.h:22` | `#define BKP_SIDE_FOLDERS` |
| `BKP_STAR_FOLDERS` | macro | `include/bookmark_page.h:21` | `#define BKP_STAR_FOLDERS` |
| `BKP_STAR_W` | macro | `include/bookmark_page.h:20` | `#define BKP_STAR_W` |
| `FREEDOM_BOOKMARK_PAGE_H` | macro | `include/bookmark_page.h:2` | `#define FREEDOM_BOOKMARK_PAGE_H` |
| `bkp_act` | enum | `include/bookmark_page.h:30` | `` |
| `bkp_build` | function | `include/bookmark_page.h:75` | `void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out);` |
| `bkp_field` | enum | `include/bookmark_page.h:27` | `` |
| `bkp_star` | struct | `include/bookmark_page.h:77` | `` |
| `bkp_star_build` | function | `include/bookmark_page.h:87` | `void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h, stp_measure m, void *ctx...` |
| `bkp_state` | struct | `include/bookmark_page.h:55` | `` |
| `bkp_view` | enum | `include/bookmark_page.h:24` | `` |
| `BM_MAX_DEPTH` | macro | `include/bookmarks.h:18` | `#define BM_MAX_DEPTH` |
| `BM_MAX_NODES` | macro | `include/bookmarks.h:17` | `#define BM_MAX_NODES` |
| `BM_MAX_TEXT` | macro | `include/bookmarks.h:21` | `#define BM_MAX_TEXT` |
| `BM_MAX_TITLE` | macro | `include/bookmarks.h:20` | `#define BM_MAX_TITLE` |
| `BM_MAX_URL` | macro | `include/bookmarks.h:19` | `#define BM_MAX_URL` |
| `BM_NONE` | macro | `include/bookmarks.h:24` | `#define BM_NONE` |
| `BM_ROOT` | macro | `include/bookmarks.h:25` | `#define BM_ROOT` |
| `FREEDOM_BOOKMARKS_H` | macro | `include/bookmarks.h:2` | `#define FREEDOM_BOOKMARKS_H` |
| `bm_clone` | function | `include/bookmarks.h:50` | `bm_tree *bm_clone(const bm_tree *t);` |
| `bm_count` | function | `include/bookmarks.h:55` | `void bm_count(const bm_tree *t, size_t *links, size_t *folders);` |
| `bm_format` | function | `include/bookmarks.h:95` | `char *bm_format(const bm_tree *t, size_t *len);` |
| `bm_free` | function | `include/bookmarks.h:49` | `void bm_free(bm_tree *t);` |
| `bm_get` | function | `include/bookmarks.h:58` | `int bm_get(const bm_tree *t, bm_id id, bm_info *out);` |
| `bm_id` | type_alias | `include/bookmarks.h:22` | `typedef uint32_t bm_id;` |

Next: [SYMBOLS_p8.md](SYMBOLS_p8.md)
