# Subsystem: gui (page 6 of 6)
Previous: [KB_gui_p5.md](KB_gui_p5.md)

## gui/bui_stack.c
- Doc: ov_box_bounds: Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying...
- Layer: utility
- Language: c
- Symbols:
  - `ov_box_bounds` (function, line 19) `static int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)`
  - `ov_content_rect` (function, line 62) `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...`
  - `fragment` (function, line 78) `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
  - `apply_transforms_from` (function, line 92) `static int apply_transforms_from(cairo_t *cr, const browser_window *w, const rc_layout *L,
      ...`
  - `positioned_matrix` (function, line 118) `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...`
  - `positioned_unproject` (function, line 150) `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...`
  - `ov_reconcile_at` (function, line 169) `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...`
  - `ov_reconcile` (function, line 210) `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id,...`
  - `box_forms_stacking_context` (function, line 220) `int box_forms_stacking_context(const pv_box_def *def)`
  - `bui_skew_tan` (function, line 264) `static double bui_skew_tan(int deg)`
  - `box_transform_matrix` (function, line 271) `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
  - `bui_blend_operator` (function, line 399) `static cairo_operator_t bui_blend_operator(int mix_blend)`
  - `bui_gaussian_blur_surface` (function, line 425) `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)`
  - `bui_paint_backdrop_blur` (function, line 468) `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...`
  - `bui_mask_ref_rect` (function, line 524) `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)`
  - `bui_build_mask` (function, line 540) `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,
              ...`
  - `box_alpha_now` (function, line 653) `static double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)`
  - `ancestor_alpha` (function, line 701) `static double ancestor_alpha(const browser_window *w, int box, int stop)`
  - `flow_row_transparent` (function, line 715) `int flow_row_transparent(const browser_window *w, int box, int stop)`
  - `flow_group_open_self` (function, line 723) `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha)`
  - `flow_group_open` (function, line 731) `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha)`
  - `flow_group_close` (function, line 738) `void flow_group_close(cairo_t *cr, double alpha)`
  - `bui_pop_group_composite` (function, line 748) `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
           ...`
  - `limits` (function, line 967) `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
  - `paint_box_decoration_grouped` (function, line 1036) `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                               ...`
  - `cull_band` (function, line 1065) `static void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)`
  - `paint_box_and_direct_rows` (function, line 1094) `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...`
  - `bui_pop_group_composite` (function, line 1172) `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
  - `pinned_dy_at` (function, line 1229) `double pinned_dy_at(const browser_window *w, int box_index, double pin)`
  - `pinned_dy` (function, line 1234) `static double pinned_dy(const browser_window *w, int box_index)`
  - `sub_defer_root` (function, line 1241) `static int sub_defer_root(const rd_doc *doc, int box, int anchor)`
  - `box_within` (function, line 1253) `int box_within(const rd_doc *doc, int box, int root)`
  - `paint_oof_sub` (function, line 1264) `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...`
  - `box_is_transformed` (function, line 1335) `int box_is_transformed(const pv_box_def *d)`
  - `paint_positioned_one` (function, line 1348) `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
  - `paint_positioned_placed` (function, line 1383) `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...`
  - `box` (function, line 1518) `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
  - `paint_owned_negz` (function, line 1634) `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
                ...`
  - `paint_nested_children` (function, line 1650) `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...`
  - `bui_pop_group_composite` (function, line 1673) `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,
  ...`
  - `rows` (function, line 77) `* RC_IMAGE rows (see its declaration);`
  - `corner` (function, line 781) `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
  - `made` (function, line 817) `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
  - `the` (function, line 921) `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
  - `fill` (function, line 1083) `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
  - `compositing` (function, line 1188) `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `H2R` (macro, line 873) `#define H2R(p,q,t)`
- Depends on: `gui/bui_shared.h`

## gui/bui_tabs.c
- Doc: load_settings_page: bui_tabs — navigation entry (do_load), the tab strip state and the frame...
- Layer: utility
- Language: c
- Symbols:
  - `load_settings_page` (function, line 12) `static void load_settings_page(browser_window *w, const char *query)`
  - `arrives` (function, line 29) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 111) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 215) `void tab_save(browser_window *w)`
  - `tab_restore` (function, line 244) `void tab_restore(browser_window *w)`
  - `free_live_page` (function, line 270) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 281) `void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 310) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 319) `void tab_switch(browser_window *w, int idx)`
  - `uitab_close` (function, line 387) `void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 444) `chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 456) `void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 483) `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 503) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 510) `double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 514) `void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 544) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 548) `double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 559) `static double content_margins_x(const browser_window *w)`
  - `content_width` (function, line 564) `double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 574) `double html_center_offset(const browser_window *w)`
  - `scrollbar_metrics` (function, line 588) `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...`
  - `scrollbar_drag_to` (function, line 616) `void scrollbar_drag_to(browser_window *w)`
  - `draw_scrollbar` (function, line 633) `void draw_scrollbar(cairo_t *cr, const browser_window *w)`
  - `chrome_hot_at` (function, line 672) `ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 684) `int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 696) `am_layout menu_layout_of(const browser_window *w)`
  - `resolve` (function, line 178) `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_text.c
- Doc: rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices...
- Layer: utility
- Language: c
- Symbols:
  - `rc_float_bottom` (function, line 12) `static double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 21) `void rc_float_clear(rc_state *s)`
  - `rc_float_clear_side` (function, line 31) `int rc_float_clear_side(rc_state *s, int clear, double margin)`
  - `rc_float_refresh` (function, line 51) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 87) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 106) `double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 114) `void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 138) `rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 151) `rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 166) `rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 178) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 200) `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...`
  - `sites` (function, line 213) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 222) `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
  - `set_rgb_alpha` (function, line 229) `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 238) `size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 271) `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 289) `int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 296) `double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 318) `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 341) `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
  - `block_margins` (function, line 369) `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...`
  - `area` (function, line 404) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 464) `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 493) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `line_owner` (function, line 571) `static int line_owner(const rc_layout *L, const rc_state *s)`
  - `flush_line` (function, line 582) `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 663) `double open_line_height(const rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 678) `void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 697) `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
  - `flow_smallcaps_word` (function, line 770) `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...`
  - `HarfBuzz` (function, line 189) `* descriptor via HarfBuzz (text_shape);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_theme.c
- Doc: ui_theme_default: bui_theme — presentation palettes for the Wayland/Cairo GUI.
- Layer: utility
- Language: c
- Symbols:
  - `ui_theme_default` (function, line 15) `ui_theme ui_theme_default(void)`
  - `ui_theme_dark` (function, line 91) `ui_theme ui_theme_dark(void)`
  - `ui_theme_sepia` (function, line 137) `ui_theme ui_theme_sepia(void)`
  - `ui_theme_for` (function, line 189) `ui_theme ui_theme_for(int mode)`
  - `rgb_from_packed` (function, line 198) `ui_rgb rgb_from_packed(int packed)`
  - `set_rgb` (function, line 203) `void set_rgb(cairo_t *cr, ui_rgb c)`
- Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`

## gui/bui_valign.c
- Doc: Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).
- Layer: utility
- Language: c
- Symbols:
  - `valign_note_frag` (function, line 10) `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...`
  - `valign_extend_line` (function, line 27) `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)`
  - `valign_place_line` (function, line 43) `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)`
  - `valign_raise_atom` (function, line 60) `void valign_raise_atom(const rc_state *s, rc_ibox *ib)`
  - `valign_ibox_raise` (function, line 73) `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)`
  - `valign_ibox_offset` (function, line 85) `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)`
  - `valign_offset_line` (function, line 97) `void valign_offset_line(rc_layout *L, const rc_state *s)`
  - `valign_in_atom` (function, line 118) `int valign_in_atom(const rc_state *s)`
- Depends on: `gui/bui_shared.h`

## gui/bui_window.h
- Doc: ui_input_state: Live editable state for one form text control, aliasing a block of the current...
- Layer: utility
- Language: h
- Symbols:
  - `ui_input_state` (struct, line 209)
  - `ui_image` (struct, line 236)
  - `ui_bg_image` (struct, line 251)
  - `page_live` (struct, line 274)
  - `tab_ctx` (struct, line 321)
  - `browser_window` (struct, line 349)
  - `sub_defer_item` (struct, line 512)
  - `win_act` (struct, line 640)
  - `fip_hit` (struct, line 755)
  - `tab_page` (struct, line 767)
  - `repl_edges` (struct, line 799)
  - `gui_sub_prep` (struct, line 808)
  - `gui_net_ctx` (struct, line 823)
  - `fetch_prep` (struct, line 834)
  - `gui_load` (struct, line 843)
  - `fetch_job` (struct, line 845)
  - `gui_load` (struct, line 897)
  - `ui_hot` (type_alias, line 201) `typedef int ui_hot;`
  - `bs` (type_alias, line 320) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 754) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 764) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 799) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 807) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 834) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 844) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 897) `typedef struct gui_load { pgl_load l;`
  - `painter` (function, line 123) `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...`
  - `fields` (function, line 266) `* fields (so the 200+ render/event call sites stay unchanged);`
  - `landed` (function, line 472) `* yet when the document landed (spec/anchor.md);`
  - `delay` (function, line 489) `* timer delay (tab_page.next_timer_ms);`
  - `main` (function, line 668) `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
  - `FREEDOM_BUI_WINDOW_H` (macro, line 7) `#define FREEDOM_BUI_WINDOW_H`
  - `UI_TOOLBAR_H` (macro, line 124) `#define UI_TOOLBAR_H`
  - `UI_MARGIN` (macro, line 125) `#define UI_MARGIN`
  - `UI_BTN_LEFT` (macro, line 126) `#define UI_BTN_LEFT`
  - `UI_BTN_MIDDLE` (macro, line 127) `#define UI_BTN_MIDDLE`
  - `UI_LIST_INDENT` (macro, line 131) `#define UI_LIST_INDENT`
  - `UI_SCROLLBAR_W` (macro, line 136) `#define UI_SCROLLBAR_W`
  - `UI_SCROLLBAR_MIN` (macro, line 137) `#define UI_SCROLLBAR_MIN`
  - `UI_SCROLLBAR_PAD` (macro, line 138) `#define UI_SCROLLBAR_PAD`
  - `UI_RESIZE_MARGIN` (macro, line 142) `#define UI_RESIZE_MARGIN`
  - `UI_CURSOR_SIZE` (macro, line 145) `#define UI_CURSOR_SIZE`
  - `UI_TOAST_PAD` (macro, line 146) `#define UI_TOAST_PAD`
  - `OMNI_MAX_SUGG` (macro, line 147) `#define OMNI_MAX_SUGG`
  - `UI_OMNI_ROW_H` (macro, line 148) `#define UI_OMNI_ROW_H`
  - `UI_TWO_PI` (macro, line 149) `#define UI_TWO_PI`
  - `UI_PLACEHOLDER_OPACITY` (macro, line 153) `#define UI_PLACEHOLDER_OPACITY`
  - `UI_FIELD_COLS` (macro, line 156) `#define UI_FIELD_COLS`
  - `UI_FIELD_AVG_ADVANCE` (macro, line 157) `#define UI_FIELD_AVG_ADVANCE`
  - `UI_FIELD_AVG_SERIF` (macro, line 158) `#define UI_FIELD_AVG_SERIF`
  - `UI_AREA_ROWS` (macro, line 159) `#define UI_AREA_ROWS`
  - `UI_AREA_SCROLL_W` (macro, line 160) `#define UI_AREA_SCROLL_W`
  - `UI_TICK_SIZE` (macro, line 161) `#define UI_TICK_SIZE`
  - `UI_FIELD_RADIUS` (macro, line 162) `#define UI_FIELD_RADIUS`
  - `UI_SELECT_PAD_L` (macro, line 163) `#define UI_SELECT_PAD_L`
  - `UI_SELECT_ARROW_W` (macro, line 164) `#define UI_SELECT_ARROW_W`
  - `UI_SELECT_BOX_ARROW_W` (macro, line 165) `#define UI_SELECT_BOX_ARROW_W`
  - `UI_SELECT_CHEVRON_W` (macro, line 166) `#define UI_SELECT_CHEVRON_W`
  - `UI_INPUT_PAD` (macro, line 167) `#define UI_INPUT_PAD`
  - `UI_CONTROL_FONT` (macro, line 170) `#define UI_CONTROL_FONT`
  - `UI_INPUT_MEASURE_W` (macro, line 176) `#define UI_INPUT_MEASURE_W`
  - `UI_INPUT_WIDTH` (macro, line 177) `#define UI_INPUT_WIDTH`
  - `UI_BUTTON_HPAD` (macro, line 178) `#define UI_BUTTON_HPAD`
  - `UI_FORM_FIELDS_MAX` (macro, line 179) `#define UI_FORM_FIELDS_MAX`
  - `UI_UNDERLINE_OFFSET` (macro, line 184) `#define UI_UNDERLINE_OFFSET`
  - `UI_UNDERLINE_THICK` (macro, line 185) `#define UI_UNDERLINE_THICK`
  - `UI_STRIKE_OFFSET` (macro, line 186) `#define UI_STRIKE_OFFSET`
  - `UI_OVERLINE_OFFSET` (macro, line 187) `#define UI_OVERLINE_OFFSET`
  - `UI_SLICE_MAX` (macro, line 191) `#define UI_SLICE_MAX`
  - `AA_QUEUE_MAX` (macro, line 195) `#define AA_QUEUE_MAX`
  - `UI_HOT_NONE` (macro, line 202) `#define UI_HOT_NONE`
  - `UI_HOT_PART` (macro, line 203) `#define UI_HOT_PART(h)`
  - `UI_HOT_TAB` (macro, line 204) `#define UI_HOT_TAB(h)`
  - `UI_IMAGE_MAX_BODY` (macro, line 217) `#define UI_IMAGE_MAX_BODY`
  - `UI_MAX_TABS` (macro, line 262) `#define UI_MAX_TABS`
  - `UI_READER_COLUMN_W` (macro, line 776) `#define UI_READER_COLUMN_W`
  - `JS_NAV_MAX` (macro, line 892) `#define JS_NAV_MAX`
  - `HIST_STEP_DEPTH_MAX` (macro, line 894) `#define HIST_STEP_DEPTH_MAX`
- Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
- Imported by: `gui/bui_layout.h`

## gui/freedom_view.c
- Layer: presentation
- Language: c
- Symbols:
  - `main` (function, line 37) `int main(int argc, char **argv)`
  - `_POSIX_C_SOURCE` (macro, line 10) `#define _POSIX_C_SOURCE`
- Depends on: `include/html_parse.h`, `include/ui.h`

## gui/ui_render.c
- Doc: sanitize_utf8_inplace: Rewrites s in place to well-formed UTF-8, replacing any byte that is not...
- Layer: presentation
- Language: c
- Symbols:
  - `ui_window` (struct, line 67)
  - `sanitize_utf8_inplace` (function, line 39) `static void sanitize_utf8_inplace(char *s)`
  - `button_rects` (function, line 107) `static void button_rects(const ui_window *w, double *min_x, double *max_x, double *close_x)`
  - `buffer_release` (function, line 115) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
  - `destroy_buffer` (function, line 122) `static void destroy_buffer(ui_window *w)`
  - `ensure_buffer` (function, line 128) `static int ensure_buffer(ui_window *w)`
  - `paint` (function, line 159) `static void paint(ui_window *w)`
  - `redraw` (function, line 245) `static void redraw(ui_window *w)`
  - `wm_base_ping` (function, line 260) `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)`
  - `xdg_surface_configure` (function, line 266) `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)`
  - `toplevel_configure` (function, line 274) `static void toplevel_configure(void *data, struct xdg_toplevel *t,
                              ...`
  - `toplevel_close` (function, line 283) `static void toplevel_close(void *data, struct xdg_toplevel *t)`
  - `deco_configure` (function, line 294) `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)`
  - `ptr_enter` (function, line 305) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,
                      struct wl_...`
  - `ptr_leave` (function, line 312) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)`
  - `ptr_motion` (function, line 315) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)`
  - `ptr_button` (function, line 322) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,
              ...`
  - `ptr_axis` (function, line 344) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,
                     uint32...`
  - `seat_caps` (function, line 367) `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)`
  - `seat_name` (function, line 376) `static void seat_name(void *d, struct wl_seat *s, const char *name)`
  - `registry_global` (function, line 383) `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,
                 ...`
  - `registry_remove` (function, line 401) `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)`
  - `ui_run_text_view` (function, line 410) `ui_status ui_run_text_view(const char *title, const char *text, size_t text_len)`
  - `_GNU_SOURCE` (macro, line 10) `#define _GNU_SOURCE`
  - `UI_FONT_SIZE` (macro, line 28) `#define UI_FONT_SIZE`
  - `UI_MARGIN` (macro, line 29) `#define UI_MARGIN`
  - `UI_TITLEBAR_H` (macro, line 30) `#define UI_TITLEBAR_H`
  - `UI_BTN_W` (macro, line 31) `#define UI_BTN_W`
  - `UI_BTN_LEFT` (macro, line 32) `#define UI_BTN_LEFT`
- Depends on: `include/freedom_config.h`, `include/ui.h`

