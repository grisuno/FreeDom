# Subsystem: gui (page 5 of 9)
Previous: [KB_gui_p4.md](KB_gui_p4.md)

## gui/bui_nav.c
- Doc: do_load_as: Resolves a clicked link's raw href against the current page location through the...
- Layer: utility
- Language: c
- Symbols:
  - `reference` (function, line 23) `* reference (downgrade, foreign scheme, no resolvable base) navigates nowhere:
 * hostile content...`
  - `do_load_as` (function, line 31) `void do_load_as(browser_window *w, const char *url, nav_cause why)`
  - `url_trusted` (function, line 37) `static int url_trusted(const browser_window *w, const char *url)`
  - `nav_by` (function, line 42) `void nav_by(browser_window *w, const char *from, int trusted)`
  - `tab_new_from_page` (function, line 49) `static void tab_new_from_page(browser_window *w, const char *url, nav_cause why, const char *by)`
  - `follow_link` (function, line 62) `static void follow_link(browser_window *w, const char *href)`
  - `open_link_background` (function, line 99) `void open_link_background(browser_window *w, const char *href)`
  - `set_page_url` (function, line 122) `void set_page_url(browser_window *w, const char *url)`
  - `gui_ws_emit` (function, line 129) `void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len)`
  - `gui_frame_top_msg` (function, line 160) `static void gui_frame_top_msg(void *ctx, const char *data, size_t len)`
  - `frames_drain` (function, line 173) `void frames_drain(browser_window *w)`
  - `frames_apply` (function, line 187) `static void frames_apply(browser_window *w, const tab_page *page)`
  - `ws_apply_ops` (function, line 213) `void ws_apply_ops(browser_window *w, const tab_page *page)`
  - `apply_history_ops` (function, line 254) `void apply_history_ops(browser_window *w, const tab_page *page)`
  - `history_step` (function, line 266) `void history_step(browser_window *w, int steps)`
  - `refresh_fragment_target` (function, line 308) `static void refresh_fragment_target(browser_window *w)`
  - `gui_navigate` (function, line 325) `browser_status gui_navigate(browser_window *w, const char *url)`
  - `page_render_caps` (function, line 333) `static rdp_caps page_render_caps(const browser_window *w)`
  - `tab_index_of_uid` (function, line 339) `int tab_index_of_uid(const browser_window *w, uint32_t uid)`
  - `tab_top_url` (function, line 349) `static const char *tab_top_url(const browser_window *w, int idx)`
  - `win_enqueue_from` (function, line 355) `static void win_enqueue_from(browser_window *w, int act, uint32_t dest, int kind, int id,
       ...`
  - `win_enqueue` (function, line 373) `void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, s...`
  - `frame_owner_tab` (function, line 378) `static int frame_owner_tab(const browser_window *w, uint32_t uid)`
  - `coop_keeps` (function, line 386) `int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const cha...`
  - `coop_adopt` (function, line 392) `void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url)`
  - `popup_open` (function, line 406) `static void popup_open(browser_window *w, uint32_t opener, const char *url, int token, const char...`
  - `window_url` (function, line 430) `static const char *window_url(const browser_window *w, uint32_t uid)`
  - `win_apply_ops` (function, line 441) `static void win_apply_ops(browser_window *w, const tab_page *page)`
  - `gui_frame_uid` (function, line 471) `static uint32_t gui_frame_uid(void *ctx)`
  - `gui_frame_win` (function, line 479) `static void gui_frame_win(void *ctx, uint32_t uid, const char *url, const tab_page *page)`
  - `gui_port_hook` (function, line 506) `static size_t gui_port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,...`
  - `split3` (function, line 525) `static int split3(const char *d, size_t n, size_t *hl, const char **pp, size_t *pl,
             ...`
  - `win_enqueue_msg` (function, line 540) `static void win_enqueue_msg(browser_window *w, uint32_t dest, int kind, const char *a, const char...`
  - `win_apply_ops_as` (function, line 556) `static void win_apply_ops_as(browser_window *w, uint32_t self, const char *self_url, int closable...`
  - `has_live_popup` (function, line 717) `static int has_live_popup(const browser_window *w, uint32_t uid)`
  - `win_background_ticks` (function, line 726) `int win_background_ticks(browser_window *w, uint64_t now)`
  - `win_act_waits` (function, line 748) `static int win_act_waits(browser_window *w, size_t i, int filling)`
  - `win_drain` (function, line 757) `int win_drain(browser_window *w)`
  - `focus_follow_page` (function, line 805) `void focus_follow_page(browser_window *w, dom_node_id node)`
  - `apply_click_result` (function, line 821) `int apply_click_result(browser_window *w, tab_page *page)`
  - `control_of_node` (function, line 902) `static const rd_block *control_of_node(const browser_window *w, int node, int type)`
  - `form_has_password` (function, line 910) `static int form_has_password(const browser_window *w, int node)`
  - `input_pump` (function, line 920) `void input_pump(browser_window *w)`
  - `input_post` (function, line 930) `void input_post(browser_window *w, iq_item *it)`
  - `input_default` (function, line 940) `static int input_default(browser_window *w, const iq_item *it, int prevented, int navigated)`
  - `key_wait_step` (function, line 983) `int key_wait_step(browser_window *w, uint64_t now)`
  - `on_tab_async` (function, line 999) `void on_tab_async(browser_window *w)`
  - `settle_page` (function, line 1039) `void settle_page(browser_window *w)`
  - `input_at_point` (function, line 1139) `const rd_block *input_at_point(browser_window *w, double px, double py)`
  - `GET` (function, line 1168) `* the network under weaker rules than a GET (Zero Trust). */
void do_submit_post(browser_window *...`
  - `load` (function, line 71) `* without a load (spec/anchor.md);`
  - `sf_ws_url_check` (function, line 224) `&& sf_ws_url_check(op->data) == SF_OK && rp_host_of(op->data, host, sizeof host) == 0 &&...`
  - `gesture` (function, line 591) `* gesture (HTML 7.4.2.1), as in Firefox */ int owner = frame_owner_tab(w, self);`
  - `more` (function, line 756) `* more (a reply, a close);`
  - `vcl_layout` (function, line 1057) `&& vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `WIN_WAIT_MS` (macro, line 743) `#define WIN_WAIT_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_oof.c
- Doc: box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into...
- Layer: utility
- Language: c
- Symbols:
  - `box_path_of` (function, line 20) `int box_path_of(const rd_doc *doc, int block_id, int *out)`
  - `oof_static_xy` (function, line 44) `void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
  ...`
  - `rc_box_is_open` (function, line 77) `int rc_box_is_open(const rc_state *s, int bid)`
  - `inline_box_is_open` (function, line 84) `int inline_box_is_open(const rc_state *s, int bid)`
  - `flex_container_of` (function, line 90) `const pv_cont_def *flex_container_of(const rd_doc *doc, int box)`
  - `oof_static_note` (function, line 98) `void oof_static_note(rc_layout *L, size_t bid, double x, double y)`
  - `oof_static_shift` (function, line 106) `void oof_static_shift(rc_layout *L, size_t from, double dx, double dy)`
  - `trim_trailing_oof` (function, line 132) `static size_t trim_trailing_oof(const rd_doc *doc, size_t i, size_t j, int cont)`
  - `opens_inline_block` (function, line 145) `static int opens_inline_block(const rc_state *s, const rd_doc *doc, int bid)`
  - `band_parent_box` (function, line 157) `static int band_parent_box(const rd_doc *doc, const rd_block *bk)`
  - `band_common_box_ex` (function, line 164) `static int band_common_box_ex(const rd_doc *doc, size_t start, size_t end, int skip_boxless)`
  - `band_common_box` (function, line 189) `int band_common_box(const rd_doc *doc, size_t start, size_t end)`
  - `table_outer_box` (function, line 195) `int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end)`
  - `float_leads_with_child` (function, line 276) `static int float_leads_with_child(const rd_doc *doc, const rd_block *b)`
  - `layout_float_band` (function, line 282) `void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                      ...`
  - `several` (function, line 783) `* several (float_many 0), a band of more than one keeps advancing. spec/float.md 6b.3. */
    if ...`
  - `yet` (function, line 815) `* does not carry yet (WPT flex-abspos-staticpos-*). */
int runs_share_float(const rd_doc *doc, si...`
  - `cont_in_outer_float` (function, line 832) `static int cont_in_outer_float(const rd_doc *doc, size_t i, size_t j, int cid)`
  - `band_is_one_float` (function, line 846) `static int band_is_one_float(const rd_doc *doc, size_t i, size_t j)`
  - `float_goes_under` (function, line 856) `static int float_goes_under(const rc_state *s, const rd_block *b)`
  - `float_band_begin` (function, line 866) `int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j)`
  - `float_band_place` (function, line 873) `void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_t...`
  - `opens_bfc` (function, line 906) `static int opens_bfc(const rd_doc *doc, const rc_state *s, int id)`
  - `block_box_around` (function, line 942) `static int block_box_around(const rd_doc *doc, int id)`
  - `layout_doc` (function, line 952) `void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc...`
  - `context` (function, line 266) `* side by side inside the current box context (spec/float.md). Blocks are grouped by * float_id into items (document...`
  - `row` (function, line 270) `* NEW band row (spec/float.md §7b), so consecutive full-width floats stack. Each * item's blocks flow into its...`
  - `whole` (function, line 499) `* that no longer fits beside them moves down whole (CSS 2.1 9.5.1). */ double room = ctx_w - fmax(0.0...`
  - `flow` (function, line 701) `* collapse their vertical margins as in the main flow (CSS 2.1 8.3.1);`
  - `it` (function, line 720) `* already sized it (see col_founder_set), so it is not a cap again. */ int fills_column = (si.col_founder_set &&...`
  - `OUTER` (function, line 796) `* are OUTER (margin) edges (fx_float_rect contract): outx is the border x, * so the right outer edge adds the right...`
  - `chain` (function, line 1024) `* chain (the box that left the normal flow at this pen position);`
  - `anchor` (function, line 1158) `* anchor (spec/float.md §7d.3) exactly like a text block. An * empty/hidden one leaves cur_top untouched, so this is...`
  - `key` (function, line 1264) `* founders splits by key (stories, rail, footer nav each take * their column);`
  - `inline` (function, line 1266) `* lays out whole inline (fail-open: today's path). */ if (getenv("FREEDOM_DEFER_DEBUG") != NULL) fprintf(stderr...`
  - `have` (function, line 1316) `* as they always have (spec/float.md §6b.3). The line still open beside * the previous float is committed first, at...`
  - `first` (function, line 1328) `* flush first (no-op when nothing is deferred). */ defer_flush(cr, w, L, &s, th, content_w, doc, &df);`
  - `standalone` (function, line 1332) `* must not be treated as standalone (which would flush that line and give * the element a row of its own -- R7). */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_pagemenu.c
- Doc: fill: if (m == NULL) return; free(m->link); free(m->image); free(m->selection); free(m->page)...
- Layer: presentation
- Language: c
- Symbols:
  - `page_menu` (struct, line 22)
  - `pagemenu_close` (function, line 36) `void pagemenu_close(browser_window *w)`
  - `click_of` (function, line 48) `static xu_ctx click_of(const struct page_menu *m)`
  - `fill` (function, line 53) `static void fill(browser_window *w, struct page_menu *m, pm_ctx *c, size_t only)`
  - `place` (function, line 83) `static void place(const browser_window *w, const struct page_menu *m, pm_box *b)`
  - `link_address` (function, line 89) `static char *link_address(const browser_window *w, const char *href)`
  - `image_address` (function, line 98) `static char *image_address(const browser_window *w, const char *src)`
  - `fetchable` (function, line 105) `static int fetchable(const char *url)`
  - `field_focus` (function, line 107) `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was)`
  - `tell_page` (function, line 118) `static void tell_page(browser_window *w, dom_node_id node, const char *type, double x, double y)`
  - `page_hears` (function, line 130) `static int page_hears(const browser_window *w)`
  - `open_chrome` (function, line 133) `static void open_chrome(browser_window *w, struct page_menu *m)`
  - `pagemenu_open` (function, line 159) `void pagemenu_open(browser_window *w, double x, double y, int force)`
  - `pagemenu_release` (function, line 224) `void pagemenu_release(browser_window *w, double x, double y)`
  - `pagemenu_allowed` (function, line 231) `void pagemenu_allowed(browser_window *w, int prevented)`
  - `pagemenu_step` (function, line 238) `int pagemenu_step(browser_window *w, uint64_t now)`
  - `search_for` (function, line 245) `static void search_for(browser_window *w, const char *text)`
  - `take` (function, line 254) `static void take(browser_window *w, int row)`
  - `pagemenu_shown` (function, line 298) `int pagemenu_shown(const browser_window *w)`
  - `pagemenu_press` (function, line 300) `int pagemenu_press(browser_window *w, double x, double y)`
  - `pagemenu_motion` (function, line 313) `int pagemenu_motion(browser_window *w, double x, double y)`
  - `pagemenu_key` (function, line 323) `int pagemenu_key(browser_window *w, xkb_keysym_t sym)`
  - `pagemenu_paint` (function, line 341) `void pagemenu_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `PMU_FONT` (macro, line 14) `#define PMU_FONT`
  - `PMU_PAD` (macro, line 15) `#define PMU_PAD`
  - `PMU_CHECK_W` (macro, line 16) `#define PMU_CHECK_W`
  - `PMU_INDENT` (macro, line 17) `#define PMU_INDENT`
  - `PMU_MIN_W` (macro, line 18) `#define PMU_MIN_W`
  - `PMU_MAX_W` (macro, line 19) `#define PMU_MAX_W`
  - `PMU_EXT_ROWS` (macro, line 20) `#define PMU_EXT_ROWS`
- Depends on: `gui/bui_shared.h`, `include/data_url.h`, `include/page_menu.h`

## gui/bui_paint.c
- Doc: row_align_offset: Horizontal shift a row's text gets from author text-align (center/right): the...
- Layer: utility
- Language: c
- Symbols:
  - `row_align_offset` (function, line 17) `double row_align_offset(const rc_layout *L, const rc_row *r, double content_w)`
  - `atom_hosts_offset` (function, line 24) `static double atom_hosts_offset(const rc_layout *L, int row, double content_w)`
  - `align_inline_boxes` (function, line 36) `void align_inline_boxes(rc_layout *L, double content_w)`
  - `upstream` (function, line 78) `* upstream (see spec/css.md). */
void box_path4(cairo_t *cr, double x, double y, double w, double...`
  - `box_path` (function, line 108) `void box_path(cairo_t *cr, double x, double y, double w, double h, double r)`
  - `box_shadow_layers` (function, line 121) `static int box_shadow_layers(const rc_box *bx, int layers[PV_BSHADOW_LAYERS][6])`
  - `cr_mask_cache` (function, line 145) `static mkc_cache *cr_mask_cache(cairo_t *cr)`
  - `shadow_mask_surface` (function, line 183) `static cairo_surface_t *shadow_mask_surface(mkc_cache *mc, const mkc_key *k)`
  - `paint_box_shadow_layer` (function, line 223) `static void paint_box_shadow_layer(cairo_t *cr, double x, double y, double w, double h,
         ...`
  - `text` (function, line 291) `* fill and gradient text (2026-07-19). */
cairo_pattern_t *bui_linear_grad(double x, double y, do...`
  - `grad_stop` (function, line 318) `static ui_rgb grad_stop(const int *cols, int nst, int k, double *alpha)`
  - `bui_grad_color_at` (function, line 333) `static ui_rgb bui_grad_color_at(const int *cols, const int *pos1000, int nst,
                   ...`
  - `conic_turn` (function, line 362) `static double conic_turn(double dx, double dy)`
  - `bui_paint_conic` (function, line 376) `static void bui_paint_conic(cairo_t *cr, double x, double y, double w, double h,
                ...`
  - `first_layer_geo` (function, line 418) `static void first_layer_geo(const rc_box *bx, int geo[CSS_MASK_GEO_N])`
  - `paint_bg_layer` (function, line 429) `static void paint_bg_layer(cairo_t *cr, const int geo[CSS_MASK_GEO_N], const ui_bg_image *img,
  ...`
  - `paint_gradient_fill` (function, line 475) `static void paint_gradient_fill(cairo_t *cr, const rc_box *bx, double x, double y,
              ...`
  - `paint_gradient_tiled` (function, line 520) `static void paint_gradient_tiled(cairo_t *cr, const rc_box *bx, const int geo[CSS_MASK_GEO_N], do...`
  - `snap_to_device` (function, line 549) `void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h)`
  - `paint_box_decoration` (function, line 561) `void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                  ...`
  - `cairo_set_dash` (function, line 651) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 654) `cairo_set_dash(cr, (double[])`
  - `paint_deco_line` (function, line 690) `static void paint_deco_line(cairo_t *cr, double x0, double x1, double ly,
                       ...`
  - `cairo_set_dash` (function, line 724) `cairo_set_dash(cr, (double[])`
  - `cairo_set_dash` (function, line 726) `cairo_set_dash(cr, (double[])`
  - `paint_inline_replaced` (function, line 736) `static void paint_inline_replaced(cairo_t *cr, browser_window *w,
                               ...`
  - `fip_lower` (function, line 780) `static size_t fip_lower(const browser_window *w, uintptr_t addr)`
  - `fip_paint_frag` (function, line 791) `static void fip_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
              ...`
  - `fip_clear_hits` (function, line 812) `void fip_clear_hits(browser_window *w)`
  - `fip_hit_cmp` (function, line 823) `static int fip_hit_cmp(const void *a, const void *b)`
  - `fip_collect` (function, line 829) `static void fip_collect(const rc_layout *L, double dy, ft_piece *p, double *ys, size_t cap,
     ...`
  - `fip_sync` (function, line 851) `void fip_sync(browser_window *w, const rc_layout *L)`
  - `fip_reveal` (function, line 901) `void fip_reveal(browser_window *w, double content_h)`
  - `paint_content_row` (function, line 911) `void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                      ...`
  - `paint_content_row_ex` (function, line 917) `void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                   ...`
  - `ov_box_clips` (function, line 1145) `int ov_box_clips(const pv_box_def *d)`
  - `rect` (function, line 287) `* across rect (x,y,w,h): the gradient line runs through the rect center, long * enough that the first/last stops...`
  - `exactly` (function, line 747) `* the resolved size exactly (like the SVG path above): routing through * paint_image_row would re-resolve a % width...`
  - `bg` (function, line 974) `* its own DISTINCT bg (an inline span highlight) still paints. */ int own_bid = row_owner_block_id(L, r);`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_pane.c
- Doc: follow_focus: The control of the focused element; its caret keeps its distance to the end of the...
- Layer: utility
- Language: c
- Symbols:
  - `doc_pane` (struct, line 12)
  - `pane_new` (function, line 22) `doc_pane *pane_new(int view_w, int view_h)`
  - `drop_layout` (function, line 37) `static void drop_layout(doc_pane *p)`
  - `pane_free` (function, line 44) `void pane_free(doc_pane *p)`
  - `pane_set_fonts` (function, line 55) `void pane_set_fonts(doc_pane *p, pgl_fonts *f)`
  - `pane_ready` (function, line 64) `int pane_ready(const doc_pane *p)`
  - `lay_out` (function, line 66) `static void lay_out(doc_pane *p)`
  - `follow_focus` (function, line 87) `static void follow_focus(doc_pane *p, dom_node_id focus, size_t tail)`
  - `focused_field` (function, line 100) `static tf_field *focused_field(doc_pane *p)`
  - `pane_set` (function, line 105) `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void ...`
  - `pane_focus` (function, line 126) `void pane_focus(doc_pane *p, dom_node_id focus)`
  - `pane_focused` (function, line 127) `dom_node_id pane_focused(const doc_pane *p)`
  - `pane_caret` (function, line 129) `void pane_caret(doc_pane *p, int delta, int edge)`
  - `pane_height` (function, line 137) `int pane_height(const doc_pane *p)`
  - `paint_thumb` (function, line 143) `static void paint_thumb(cairo_t *cr, const doc_pane *p)`
  - `pane_paint` (function, line 151) `cairo_surface_t *pane_paint(doc_pane *p)`
  - `pane_hit` (function, line 168) `void pane_hit(doc_pane *p, double x, double y, doc_hit *out)`
  - `pane_select` (function, line 180) `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw...`
  - `pane_wheel` (function, line 195) `int pane_wheel(doc_pane *p, double x, double y, double delta)`
  - `pane_geometry` (function, line 212) `void pane_geometry(const doc_pane *p, jg_table *g)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_panel.c
- Doc: field_shift: cairo_text_extents_t te; cairo_text_extents(cr, buf, &te); return te.x_advance; }...
- Layer: utility
- Language: c
- Symbols:
  - `use_font` (function, line 26) `static void use_font(cairo_t *cr, stp_font f)`
  - `advance` (function, line 32) `static double advance(cairo_t *cr, const char *s, size_t n)`
  - `panel_measure` (function, line 43) `double panel_measure(void *ctx, const char *s, size_t n, stp_font f)`
  - `field_shift` (function, line 52) `static double field_shift(cairo_t *cr, const tf_field *f, double room)`
  - `panel_focus` (function, line 57) `void panel_focus(panel_ui *p, int act, int arg, int ring)`
  - `panel_caret` (function, line 63) `void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x)`
  - `panel_point` (function, line 81) `int panel_point(browser_window *w, panel_ui *p, const stp_item *it)`
  - `panel_edit` (function, line 87) `int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n)`
  - `panel_reveal` (function, line 102) `void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l)`
  - `ink` (function, line 115) `static void ink(cairo_t *cr, ui_rgb c, double a)`
  - `draw_text` (function, line 118) `static double draw_text(cairo_t *cr, const char *s, double x, double y, double w, stp_font f)`
  - `draw_label` (function, line 138) `static void draw_label(cairo_t *cr, const char *s, stp_rect r, stp_font f, int align)`
  - `check_mark` (function, line 153) `static void check_mark(cairo_t *cr, double x, double cy)`
  - `line_icon` (function, line 165) `static void line_icon(cairo_t *cr, int c, double x, double y)`
  - `paint_field` (function, line 248) `static void paint_field(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)`
  - `paint_item` (function, line 283) `static void paint_item(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_item *it)`
  - `draw_label` (function, line 308) `draw_label(cr, it->label, (stp_rect)`
  - `set_rgb` (function, line 349) `set_rgb(cr, strong ? (ui_rgb)`
  - `draw_label` (function, line 359) `draw_label(cr, it->label, (stp_rect)`
  - `draw_label` (function, line 375) `draw_label(cr, it->sub, (stp_rect)`
  - `draw_label` (function, line 378) `draw_label(cr, it->label, (stp_rect)`
  - `draw_label` (function, line 414) `draw_label(cr, it->label, (stp_rect)`
  - `draw_label` (function, line 416) `draw_label(cr, it->sub, (stp_rect)`
  - `panel_items` (function, line 428) `void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l)`
  - `panel_page` (function, line 432) `void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, dou...`
  - `panel_shown` (function, line 454) `int panel_shown(const browser_window *w)`
  - `panel_paint` (function, line 458) `void panel_paint(cairo_t *cr, browser_window *w, double top, double h)`
  - `panel_press` (function, line 462) `void panel_press(browser_window *w, double x, double y)`
  - `panel_hover` (function, line 466) `int panel_hover(browser_window *w, double x, double y)`
  - `panel_key` (function, line 470) `int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
  - `panel_focus_search` (function, line 474) `void panel_focus_search(browser_window *w)`
  - `panel_field` (function, line 478) `tf_field *panel_field(browser_window *w)`
  - `panel_field_changed` (function, line 485) `void panel_field_changed(browser_window *w)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
  - `SET_RADIUS` (macro, line 15) `#define SET_RADIUS`
  - `SET_CTL_R` (macro, line 16) `#define SET_CTL_R`
  - `SET_DIM` (macro, line 17) `#define SET_DIM`
  - `SET_CARET_W` (macro, line 18) `#define SET_CARET_W`
  - `SET_FIELD_PAD` (macro, line 19) `#define SET_FIELD_PAD`
  - `SET_PI` (macro, line 20) `#define SET_PI`
- Depends on: `gui/bui_shared.h`, `include/utf8_step.h`

## gui/bui_picker.c
- Doc: go: static void drop_entries(struct picker_ui *p) { for (size_t i = 0; i < p->n; ++i) free((void...
- Layer: utility
- Language: c
- Symbols:
  - `pk_place` (struct, line 19)
  - `picker_ui` (struct, line 21)
  - `label` (type_alias, line 18) `typedef struct pk_place { char label[64];`
  - `layout_of` (function, line 42) `static int layout_of(const browser_window *w, fpk_layout *l)`
  - `drop_entries` (function, line 47) `static void drop_entries(struct picker_ui *p)`
  - `by_order` (function, line 58) `static int by_order(const void *a, const void *b)`
  - `go` (function, line 61) `static int go(browser_window *w, const char *dir)`
  - `add_place` (function, line 100) `static void add_place(struct picker_ui *p, const char *label, const char *path)`
  - `find_places` (function, line 111) `static void find_places(struct picker_ui *p)`
  - `free_picker` (function, line 140) `static void free_picker(browser_window *w)`
  - `picker_free` (function, line 148) `void picker_free(browser_window *w)`
  - `picker_shown` (function, line 150) `int picker_shown(const browser_window *w)`
  - `finish` (function, line 153) `static void finish(browser_window *w, char **paths, size_t n)`
  - `picker_cancel` (function, line 166) `void picker_cancel(browser_window *w)`
  - `picker_open` (function, line 168) `void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int mu...`
  - `accept_selection` (function, line 192) `static void accept_selection(browser_window *w)`
  - `go_up` (function, line 212) `static void go_up(browser_window *w)`
  - `take` (function, line 225) `static void take(browser_window *w, long row, int ctrl, int shift)`
  - `picker_press` (function, line 243) `int picker_press(browser_window *w, double x, double y, int ctrl, int shift)`
  - `picker_hover` (function, line 277) `int picker_hover(browser_window *w, double x, double y)`
  - `picker_wheel` (function, line 295) `int picker_wheel(browser_window *w, double delta)`
  - `picker_key` (function, line 307) `int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift)`
  - `ink` (function, line 346) `static void ink(cairo_t *cr, const ui_theme *th, double a)`
  - `put` (function, line 351) `static void put(cairo_t *cr, chl_rect r, const char *s, int at_start)`
  - `icon` (function, line 376) `static void icon(cairo_t *cr, const ui_theme *th, double x, double cy, int dir)`
  - `push_button` (function, line 398) `static void push_button(cairo_t *cr, const ui_theme *th, chl_rect r, const char *s, int primary, ...`
  - `put` (function, line 408) `put(cr, (chl_rect)`
  - `paint_rows` (function, line 411) `static void paint_rows(cairo_t *cr, const ui_theme *th, const struct picker_ui *p, const fpk_layo...`
  - `put` (function, line 427) `put(cr, (chl_rect)`
  - `put` (function, line 432) `put(cr, (chl_rect)`
  - `picker_paint` (function, line 449) `void picker_paint(cairo_t *cr, browser_window *w)`
  - `put` (function, line 485) `put(cr, (chl_rect)`
  - `put` (function, line 494) `put(cr, (chl_rect)`
  - `put` (function, line 518) `put(cr, (chl_rect)`
  - `open_picked` (function, line 530) `static void open_picked(browser_window *w, const picker_for *who, char **paths, size_t n)`
  - `open_file_dialog` (function, line 541) `void open_file_dialog(browser_window *w)`
  - `_GNU_SOURCE` (macro, line 5) `#define _GNU_SOURCE`
  - `PK_MAX_ENTRIES` (macro, line 12) `#define PK_MAX_ENTRIES`
  - `PK_MAX_PICKED` (macro, line 13) `#define PK_MAX_PICKED`
  - `PK_MAX_PLACES` (macro, line 14) `#define PK_MAX_PLACES`
  - `PK_FONT` (macro, line 15) `#define PK_FONT`
  - `PK_TYPE_MS` (macro, line 16) `#define PK_TYPE_MS`
  - `PK_TWICE_MS` (macro, line 17) `#define PK_TWICE_MS`
- Depends on: `gui/bui_shared.h`

## gui/bui_popup.c
- Doc: action_ext: int              pw;       /* panel width: the painted content's, clamped int...
- Layer: utility
- Language: c
- Symbols:
  - `ext_panel` (struct, line 15)
  - `action_ext` (function, line 39) `size_t action_ext(const browser_window *w, int k)`
  - `ext_action_count` (function, line 49) `int ext_action_count(const browser_window *w)`
  - `ext_action_name` (function, line 55) `const char *ext_action_name(const browser_window *w, int k)`
  - `ext_panel_action` (function, line 60) `int ext_panel_action(const browser_window *w)`
  - `panel_rect` (function, line 65) `static void panel_rect(const browser_window *w, const struct ext_panel *p,
                      ...`
  - `panel_tab` (function, line 110) `static tab *panel_tab(const struct ext_panel *p)`
  - `panel_repaint` (function, line 112) `static void panel_repaint(browser_window *w, struct ext_panel *p)`
  - `panel_navigate` (function, line 125) `static void panel_navigate(browser_window *w, struct ext_panel *p, const char *to)`
  - `panel_apply` (function, line 139) `static void panel_apply(browser_window *w, struct ext_panel *p, tab_page *pg)`
  - `panel_unload` (function, line 177) `static void panel_unload(struct ext_panel *p)`
  - `ext_panel_close` (function, line 195) `void ext_panel_close(browser_window *w)`
  - `panel_load` (function, line 207) `static int panel_load(browser_window *w, struct ext_panel *p)`
  - `ext_panel_open` (function, line 217) `void ext_panel_open(browser_window *w, int action)`
  - `ext_panel_deliver` (function, line 250) `int ext_panel_deliver(browser_window *w, fetch_job *j)`
  - `ext_panel_uid` (function, line 272) `uint32_t ext_panel_uid(const browser_window *w, size_t ext)`
  - `ext_panel_owns` (function, line 276) `int ext_panel_owns(const browser_window *w, uint32_t uid)`
  - `panel_pump` (function, line 281) `static void panel_pump(struct ext_panel *p)`
  - `panel_post` (function, line 308) `static void panel_post(struct ext_panel *p, iq_item *it)`
  - `ext_panel_select` (function, line 313) `void ext_panel_select(browser_window *w, dom_node_id node, int option)`
  - `ext_panel_event` (function, line 322) `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len)`
  - `ext_panel_fd` (function, line 336) `int ext_panel_fd(const browser_window *w)`
  - `panel_follow` (function, line 342) `static void panel_follow(browser_window *w, struct ext_panel *p, const char *href)`
  - `ext_panel_async` (function, line 348) `void ext_panel_async(browser_window *w)`
  - `ext_panel_timeout` (function, line 377) `int ext_panel_timeout(const browser_window *w, uint64_t now)`
  - `ext_panel_step` (function, line 383) `void ext_panel_step(browser_window *w)`
  - `panel_at` (function, line 388) `static int panel_at(const browser_window *w, const struct ext_panel *p, double px, double py, dou...`
  - `post_mouse` (function, line 396) `static void post_mouse(struct ext_panel *p, dom_node_id node, const char *types, double lx, doubl...`
  - `ext_panel_press` (function, line 407) `int ext_panel_press(browser_window *w, double px, double py)`
  - `ext_panel_release` (function, line 434) `int ext_panel_release(browser_window *w, double px, double py)`
  - `ext_panel_motion` (function, line 455) `int ext_panel_motion(browser_window *w, double px, double py)`
  - `ext_panel_cursor` (function, line 476) `int ext_panel_cursor(const browser_window *w)`
  - `ext_panel_wheel` (function, line 480) `int ext_panel_wheel(browser_window *w, double px, double py, double delta)`
  - `ext_panel_key` (function, line 494) `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text)`
  - `ext_panel_editing` (function, line 519) `int ext_panel_editing(const browser_window *w)`
  - `ext_panel_paint` (function, line 523) `void ext_panel_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_replaced.c
- Doc: repl_is_oof_root: Whether b is the root of the out-of-flow subtree doc lays out: the column it...
- Layer: utility
- Language: c
- Symbols:
  - `svg_pics` (struct, line 178)
  - `replaced_edges` (function, line 20) `repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w)`
  - `repl_is_oof_root` (function, line 47) `int repl_is_oof_root(const rd_doc *doc, const rd_block *b)`
  - `repl_avail` (function, line 53) `double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, in...`
  - `repl_edges_x` (function, line 65) `double repl_edges_x(const repl_edges *e)`
  - `repl_edges_y` (function, line 69) `double repl_edges_y(const repl_edges *e)`
  - `repl_ascent` (function, line 128) `double repl_ascent(const rd_block *b, double h, double font_px)`
  - `repl_fx_begin` (function, line 139) `int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
       ...`
  - `repl_fx_end` (function, line 161) `void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx)`
  - `svg_embedded` (function, line 167) `int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX])`
  - `svg_picture` (function, line 181) `static cairo_surface_t *svg_picture(void *ctx, const sv_shape *sh)`
  - `paint_svg_at` (function, line 193) `static void paint_svg_at(cairo_t *cr, const browser_window *w, const rd_block *blk, int cur,
    ...`
  - `replaced_current_color` (function, line 211) `static int replaced_current_color(const browser_window *w, const rd_block *blk)`
  - `paint_svg_box` (function, line 220) `void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                         ...`
  - `_GNU_SOURCE` (macro, line 8) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_scaled.c
- Doc: bui_scaled -- a picture resampled to its place on screen, retained across frames
- Layer: utility
- Language: c
- Symbols:
  - `scaled_key` (struct, line 9)
  - `scaled_copy` (struct, line 15)
  - `h` (type_alias, line 9) `typedef struct scaled_key { double x, y, w, h;`
  - `built` (type_alias, line 14) `typedef struct scaled_copy { scaled_key seen, built;`
  - `same` (function, line 22) `static int same(const scaled_key *a, const scaled_key *b)`
  - `copy_free` (function, line 27) `static void copy_free(void *p)`
  - `draw` (function, line 34) `static void draw(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, int nearest)`
  - `resample` (function, line 44) `static cairo_surface_t *resample(cairo_surface_t *img, double nat_w, double nat_h, const scaled_k...`
  - `check_hit` (function, line 61) `static void check_hit(cairo_surface_t *img, double nat_w, double nat_h, const scaled_copy *c, int...`
  - `bui_draw_picture` (function, line 75) `void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_...`
- Depends on: `gui/bui_shared.h`

## gui/bui_select.c
- Doc: anchor_of: double top = toolbar_top(w) + UI_TOOLBAR_H; return sm_place(m->ax, m->ay, m->aw...
- Layer: utility
- Language: c
- Symbols:
  - `sel_menu` (struct, line 20)
  - `select_rows` (function, line 35) `size_t select_rows(const char *opts, sm_opt **out)`
  - `select_close` (function, line 41) `void select_close(browser_window *w)`
  - `box_of` (function, line 50) `static int box_of(const browser_window *w, const struct sel_menu *m, sm_box *b)`
  - `show_row` (function, line 56) `static void show_row(browser_window *w, int row)`
  - `anchor_of` (function, line 65) `static void anchor_of(browser_window *w, dom_node_id node, double *x, double *y, double *bw, doub...`
  - `open_list` (function, line 79) `static void open_list(browser_window *w, const rd_block *b, int choice, int panel, double ax, dou...`
  - `select_open` (function, line 107) `void select_open(browser_window *w, const rd_block *b)`
  - `select_open_panel` (function, line 116) `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, doubl...`
  - `select_open_focused` (function, line 120) `int select_open_focused(browser_window *w, xkb_keysym_t sym)`
  - `pick` (function, line 134) `static void pick(browser_window *w, int row)`
  - `select_press` (function, line 153) `int select_press(browser_window *w, double x, double y)`
  - `select_release` (function, line 166) `int select_release(browser_window *w)`
  - `select_motion` (function, line 172) `int select_motion(browser_window *w, double x, double y)`
  - `select_wheel` (function, line 184) `int select_wheel(browser_window *w, double delta)`
  - `type_ahead` (function, line 196) `static void type_ahead(browser_window *w, const char *utf8, size_t n)`
  - `select_key` (function, line 209) `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n)`
  - `select_paint` (function, line 234) `void select_paint(cairo_t *cr, browser_window *w)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `SEL_ROW_H` (macro, line 13) `#define SEL_ROW_H`
  - `SEL_FONT` (macro, line 14) `#define SEL_FONT`
  - `SEL_PAD` (macro, line 15) `#define SEL_PAD`
  - `SEL_INDENT` (macro, line 16) `#define SEL_INDENT`
  - `SEL_MARGIN` (macro, line 17) `#define SEL_MARGIN`
  - `SEL_TYPE_MS` (macro, line 18) `#define SEL_TYPE_MS`
- Depends on: `gui/bui_shared.h`


Next: [KB_gui_p6.md](KB_gui_p6.md)
