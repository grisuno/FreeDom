/*
 * bui_shared — functions and data one GUI unit provides to another. Every gui/bui_*.c
 * unit split from browser_ui.c includes this header. Internal to gui/.
 */

#ifndef FREEDOM_BUI_SHARED_H
#define FREEDOM_BUI_SHARED_H

#include "bui_layout.h"

uint64_t now_ms(void);
void apply_theme(browser_window *w);
void apply_zoom(browser_window *w);
extern const struct wl_buffer_listener fb_buffer_listener;
int ensure_buffer(browser_window *w);
char *read_file(const char *path, size_t *out_len);
uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);
int build_file_origin(const char *path_or_url, char *out, size_t outsz);
hb_set *build_host_filter(void);
hb_set *build_js_filter(void);
int build_impersonate_optin(void);
int freedom_write_dir(char *out, size_t cap);
void aa_commit(browser_window *w);
int add_current_host_to_list(browser_window *w, int sel);
int host_list_edit(browser_window *w, int sel, const char *host, int add);
void http_cache_enable(browser_window *w, int on);

/* bui_settings.c: the native settings panel (spec/settings_page.md). */
int settings_open(browser_window *w, const char *query);   /* query names the category; 0 ok */
void settings_free(browser_window *w);
/* Takes bytes (malloc'd) as the package offered for install when it validates
 * (spec/ext_install.md) and returns 1; otherwise returns 0, leaves bytes to the caller and
 * writes why into why. */
int settings_offer_extension(browser_window *w, const char *url, char *bytes, size_t len, char *why, size_t why_cap);
int settings_shown(const browser_window *w);                /* this tab shows it */
void settings_paint(cairo_t *cr, browser_window *w, double top, double h);
void settings_press(browser_window *w, double x, double y);
int settings_hover(browser_window *w, double x, double y);  /* returns the css_cursor */
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl); /* 1 = used */
void settings_focus_search(browser_window *w);
tf_field *settings_field(browser_window *w);                /* the field that has the keyboard, or NULL */
void settings_field_changed(browser_window *w);

void load_favorites(browser_window *w);
void omni_refresh(browser_window *w);
void profile_sync(browser_window *w);
void remember_visit(browser_window *w, const char *url);
int bookmark_star_state(const browser_window *w);
void bookmark_toggle_current(browser_window *w);
void init_net_config(browser_window *w);
int is_https_url(const char *s);
int is_overlay_http_url(const char *s);
int host_from_url(const char *url, char *out, size_t outsz);
void toggle_fullscreen(browser_window *w);
int input_is_editable(int input_type);
void free_images(browser_window *w);
const ui_image *find_image(const browser_window *w, const char *href);
void free_bg_images(browser_window *w);
const ui_bg_image *find_bg_image(const browser_window *w, const char *url);
repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w);
double repl_edges_x(const repl_edges *e);
double repl_edges_y(const repl_edges *e);
void set_packed_rgba(cairo_t *cr, int col);
void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b,
                                 const repl_edges *e, double x, double y,
                                 double cw, double ch);
int image_display_size(const browser_window *w, const rd_block *blk,
                              double box_w, double *dw, double *dh);
int image_is_alt_text(const rd_block *blk);
int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);
int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
                                    double *dw, double *dh);
void rebuild_inputs(browser_window *w);
void refresh_inputs(browser_window *w, const rd_doc *old_doc);
ui_input_state *find_input_state(browser_window *w, const rd_block *blk);
void set_doc(browser_window *w, rd_doc *d);
void clear_doc(browser_window *w);
void load_requests_reset(browser_window *w);
void set_cache(browser_window *w, char *html, size_t len, const char *top);
uint32_t img_css_w(const tab_image *img);
uint32_t img_css_h(const tab_image *img);
cairo_surface_t *surface_from_pixels(const tab_image *img);
nr_route apply_route(const browser_window *w, const char *url, sf_config *cfg);
void apply_auth(const browser_window *w, const char *url, sf_config *cfg);
sf_status fetch_follow_navigable(const char *url, sf_config *cfg,
                                        sf_response *out, int *downgraded,
                                        int allowlisted);
sf_status fetch_post_navigable(const char *url, sf_config *cfg,
                                       const void *body, size_t body_len,
                                       const char *content_type, sf_response *out,
                                       int *downgraded, int allowlisted);
int page_policy_host(const browser_window *w, char *out, size_t cap);
int page_host_allowlisted(const browser_window *w);
extern int g_operator_insecure;
void apply_operator_override(sf_config *cfg);
extern int g_net_closed;
void net_ctx_lock(browser_window *w);
void net_ctx_unlock(browser_window *w);
int gui_subresource_fetch(void *vctx, const char *method, const char *url,
                                 const char *body, size_t body_len,
                                 int *out_status, char **out_body, size_t *out_body_len,
                                 char **out_ctype);
void gui_net_ctx_free(void *p);
gui_net_ctx *gui_net_ctx_new(browser_window *w);
void gui_net_ctx_retire(gui_net_ctx *c);
int gui_async_fetch(void *vctx, const char *method, const char *url,
                           const char *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_body_len,
                           char **out_ctype);
int gui_image_fetch(void *vctx, const char *method, const char *url,
                           const char *body, size_t body_len,
                           int *out_status, char **out_body, size_t *out_len,
                           char **out_ctype);
int gui_image_fetch_bg(void *vctx, const char *method, const char *url,
                              const char *body, size_t body_len,
                              int *out_status, char **out_body, size_t *out_len,
                              char **out_ctype);
int prepare_fetch(browser_window *w, const char *url, sf_config *cfg,
                         fetch_prep *pr);
void fetch_job_free(fetch_job *j);
void nav_supersede(browser_window *w);
int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                        int allowlisted, int is_post, const void *body, size_t body_len,
                        const char *content_type);
void memo_surface_free(void *v);
int is_frame_href(const char *href);
int is_canvas_href(const char *href);
void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);
void image_ask(browser_window *w, const char *href, int *state);
void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
                        int defer);
void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
                           int lazy);
int page_js_host_allowlisted(const browser_window *w);
int compute_page_js(const browser_window *w);
int page_trusted(const browser_window *w);
wc_caps page_wc(const browser_window *w);
void seed_session_cookies(tab *t, int trusted, const char *url);
/* The user's WebExtension content scripts for a top document at url (spec/webext.md). */
void gui_seed_extensions(browser_window *w, tab *t, const char *url);
void seed_local_storage(browser_window *w, tab *t, int trusted);
void collect_local_storage(browser_window *w, const tab_page *page);
void live_release(page_live *l);
void close_page_worker(browser_window *w);
void drop_repl_worker(browser_window *w);
int gui_viewport_w(const browser_window *w);
int gui_viewport_h(const browser_window *w);
void schedule_js_tick(browser_window *w, int next_ms);
void fonts_drop(pgl_fonts *f);
void fonts_sync(browser_window *w);
void page_leave(browser_window *w);
void show_images(browser_window *w);
void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);
void render_current_ex(browser_window *w, int allow_js_nav);
int load_launch(browser_window *w, fetch_job *j);
void render_current(browser_window *w);
void show_busy(browser_window *w);
void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                             int allowlisted);
void identity_commit(browser_window *w);
void identity_load(browser_window *w);
void do_load(browser_window *w, const char *url);
void tab_save(browser_window *w);
void tab_restore(browser_window *w);
void tab_ctx_release(tab_ctx *c);
void tab_switch(browser_window *w, int idx);
void tab_new(browser_window *w, const char *url);
void uitab_close(browser_window *w, int idx);
chl_layout chrome_of(const browser_window *w);
void tab_move(browser_window *w, int from, int to);
void tab_drag_motion(browser_window *w);
const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);
double toolbar_top(const browser_window *w);
void content_geometry(const browser_window *w, double *top, double *height);
double page_gutter(const browser_window *w);
double content_margin_x(const browser_window *w);
double content_width(const browser_window *w);
double html_center_offset(const browser_window *w);
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                             double *track_h, double *thumb_y, double *thumb_h);
void scrollbar_drag_to(browser_window *w);
void draw_scrollbar(cairo_t *cr, const browser_window *w);
uint32_t resize_edge_at(const browser_window *w, double x, double y);
ui_hot chrome_hot_at(const browser_window *w, double px, double py);
int hot_actionable(const browser_window *w, ui_hot hot);
am_layout menu_layout_of(const browser_window *w);
void rc_float_clear(rc_state *s);
int rc_box_is_open(const rc_state *s, int block_id);
/* `clear` (css_clear) of an element whose collapsed top margin is `margin`: forgets the floats it
 * clears and puts cur_top where the margin ends at their bottom, if that is lower (CSS 2.1 9.5.2).
 * 1 when the clearance moved it. */
int rc_float_clear_side(rc_state *s, int clear, double margin);
double line_limit(const rc_state *s, double content_w);
void rc_free(rc_layout *L);
void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);
void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);
rc_box *rc_add_box(rc_layout *L);
rc_frag *rc_add_frag(rc_layout *L);
/* Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes
 * [box0, nbox), ending the last one with an ellipsis before x = right. */
void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);
void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);
rc_row *rc_add_row(rc_layout *L);
void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                            unsigned wfh, int local);
void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                         unsigned wfh);
void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);
size_t utf8_clen(const char *s, size_t n);
double measure_slice(cairo_t *cr, const char *s, size_t n);
void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);
int frag_styled(const rc_frag *f);
double styled_advance(cairo_t *cr, const rc_frag *f);
void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);
void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int *bold, int *italic, int *underline, ui_rgb *color);
void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, double *top_px, double *bottom_px);
void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);
void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);
double open_line_height(const rc_state *s, const ui_theme *th);
void open_line(rc_layout *L, rc_state *s);
void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                           const char *text, size_t len, double width, double size,
                           int bold, int italic, int underline, int strike, int overline,
                           ui_rgb color, const char *href, dom_node_id node_id,
                           int block_id, const rc_ext *x);
double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                                  cairo_font_extents_t *fe, const char *w, size_t wl,
                                  double size, int bold, int italic, int underline,
                                  int strike, int overline, ui_rgb color,
                                  const char *href, dom_node_id node_id, int block_id,
                                  const rc_ext *x);
extern const char FLOW_ELLIPSIS[4];
void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);
int svg_pct_height(const rd_doc *doc, const rd_block *b);
int replaced_is_inline_level(const rc_state *s, const rd_block *b);
int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);
size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);
int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
                                 const browser_window *w, const rd_block *b,
                                 double content_w);
void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);
int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                             rc_state *s, const ui_theme *th, const rd_block *b,
                             double content_w, const rd_doc *doc);
void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
                             double *size, int *bold, int *italic, int *underline,
                             ui_rgb *color);
void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                            rc_state *s, const ui_theme *th, const rd_block *b,
                            double content_w);
void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                              rc_state *s, const ui_theme *th, const rd_doc *doc,
                              size_t i, size_t end, double width);
int css_align_to_bt(int align_kw);
double box_edge_px(int wpx);
double box_pad_px(int px_val, int pct_pm, double cb_w);
void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);
double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box,
                                int outer_box, double inner);
item_sides item_sides_at_level(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                      const rd_doc *doc, size_t b0, size_t b1,
                                      int cid, int cont_box, double cb_w);
int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);
double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);
double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                      size_t b0, size_t b1, double measure_w, int cell);
double measure_item_w_ex(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, double measure_w, int inline_root);
double measure_item_w_at(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, double measure_w);
double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                  const rd_block *b, double W);
double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root);
double item_inner_inset_max(const rd_doc *doc, size_t b0, size_t b1, int root);
double measure_item_content_w(cairo_t *cr, const browser_window *w,
                                     const ui_theme *th, const rd_doc *doc,
                                     size_t b0, size_t b1);
/* run_width_cap for a run flowing in the innermost open box: 0 (no cap) when that box is the run's own
 * element, which already took the percentage. */
double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);
double run_width_cap(const rd_block *b, double avail_w);
double def_width_cap(const pv_box_def *d, double avail_w);
double def_declared_width(const pv_box_def *d, double avail_w);
double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, const pv_cont_def *cd, size_t first_run);
double item_least_w(const item_sides *sd);
double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                                  double content_w);
double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, int cid, double content_w,
                                int depth, int cyclic);
double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ui_theme *th, const rd_doc *doc,
                              size_t b0, size_t b1, const item_sides *sd,
                              double content_w, int row_axis);
double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 const ui_theme *th, const rd_doc *doc,
                                 size_t b0, size_t b1, const item_sides *sd,
                                 double content_w, int cid, int cont_box);
double box_declared_content_w(const pv_box_def *d);
size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);
int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);
int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);
void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);
/* Spends `extra` px of new cross space inside the recorded flex container `cont_id` (its own box
 * already grew). 0 = no such container. */
int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);
int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);
int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);
int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);
/* The nested container an item [b0,b1) of cid holds: the first of its runs that sits in one
 * (white space before a nested `<ul>` is a run of the item too), or -1. */
int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);
int cont_in_view(const rd_doc *doc, int cid);
int root_cont_of(const rd_doc *doc, int cid);
int collapse_into_parent(rc_layout *L, rc_state *s, double mt);
int box_under(const rd_doc *doc, int child, int anc);
/* Box `bid` lies strictly below the box `cbox` a container lays its items out in. */
int box_inside_item(const rd_doc *doc, int bid, int cbox);
int root_cont_in(const rd_doc *doc, int cid, int float_box);
int item_order_at(const rd_doc *doc, size_t b0, int cid);
int block_leaves_flow(const rd_doc *doc, const rd_block *bk);
double item_segments_basis(cairo_t *cr, const browser_window *w,
                                  const ui_theme *th, const rd_doc *doc,
                                  size_t b0, size_t b1, int cid, int item_box,
                                  int outer_box, double content_w, int depth, int cyclic);
double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox,
                          double avail, double table_w, double *out,
                          double *min_out, double *max_out, int depth);
void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                             rc_state *s, const ui_theme *th,
                             double origin_x, double content_w,
                             const rd_doc *doc, size_t start, size_t end, int cid);
int box_line_visible(int style);
void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);
void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_left, double *ctx_w);
int box_path_has(const rd_doc *doc, int block_id, int want);
int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);
int float_in_pulled_column(const rd_block *bk, int founder_key);
int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);
/* The box of float `key` when [start, end) is its subtree, else -1. */
int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);
/* Deferred float columns (bui_defer.c), shared with the band layout of bui_oof.c. */
int defer_key_block(const rd_block *bk);
int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);
double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0, size_t g1, double ctx_w);
double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);
int run_width_in_float(const rd_doc *doc, const rd_block *b);
void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, rc_defer *d);
/* A run of collapsible white space outside any float: between two floats, or where a line would
 * start, it makes no box (CSS 2.1 9.2.2.1, 16.6.1). */
int blank_gap_run(const rd_block *b);
/* One past the gap runs that start at k when another float of the same block follows them, else k. */
size_t float_gap_end(const rd_doc *doc, size_t k);
/* Lays runs [start, end), the subtree of box fbx (a float of group `key`, or an inline-block whose
 * runs all have it), out as a block formatting context col_w wide at column-local `top` and merges
 * it into L. valign: the css_valign of an inline-block, -1 for a float. Its height, margins included, or
 * -1 (nothing emitted) on allocation failure. */
double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,
                  size_t start, size_t end, int key, int fbx, double col_w, double top, int valign);
/* An inline-block that run i starts and whose content takes several lines: laid out on its own and
 * put on the open line as one atom. One past its last run, or i with nothing emitted when run i is
 * not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */
size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                      const ui_theme *th, double content_w, const rd_doc *doc, size_t i);
/* Moves such an atom from 0,0 to its place on the line that closes as row host_row (1-based). */
void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);
/* Horizontal padding + border of a box in a line cb_w wide, and its whole border-box width. */
double atom_edges(const pv_box_def *d, double cb_w);
double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                        const rd_doc *doc, size_t run_i, int box_id, double cb_w);
/* Places the float [start, end), met in the middle of a line, at the top of that line when it fits
 * beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */
int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                      const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end);
int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);
double box_shrink_width(cairo_t *cr, const browser_window *w,
                               const ui_theme *th, const rd_doc *doc,
                               size_t start, int box_id);
void reconcile_boxes_below(cairo_t *cr, const browser_window *w,
                                  rc_layout *L, rc_state *s, const ui_theme *th,
                                  const rd_doc *doc, double content_w, int block_id,
                                  size_t run_i, int stop_at);
void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                          const ui_theme *th, const rd_doc *doc, double content_w,
                          size_t k, size_t end, int stop_at);
void reconcile_boxes(cairo_t *cr, const browser_window *w,
                            rc_layout *L, rc_state *s, const ui_theme *th,
                            const rd_doc *doc, double content_w, int block_id,
                            size_t run_i);
/* Records the static position of out-of-flow box `bid` (the first one wins). */
void oof_static_note(rc_layout *L, size_t bid, double x, double y);
/* The flex container whose own box is `box`, or NULL. An absolute child of one takes its static
 * position as the container's sole item (Flexbox 4.1), placed by docflow once the box is known. */
const pv_cont_def *flex_container_of(const rd_doc *doc, int box);
/* Moves every static position recorded since the log held `from` entries. */
void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);
void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w,
                          const pv_box_def *root, double *x, double *y);
int band_common_box(const rd_doc *doc, size_t start, size_t end);
int band_shared_box(const rd_doc *doc, const rc_state *s,
                           size_t start, size_t end);
int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);
void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L,
                              rc_state *s, const ui_theme *th, double content_w,
                              const rd_doc *doc, size_t start, size_t end,
                              int band_box, int founder_key,
                              int fml, int fmlpct, int fmr, int fmrpct);
void layout_doc(cairo_t *cr, const browser_window *w, double content_w,
                       rc_layout *L);
void position_doc(cairo_t *cr, const browser_window *w, double content_w,
                         double vp_h, rc_layout *L);
int defer_root_of(const rc_layout *L, int bid);
int defer_wants(const rc_layout *L, int bid, int only_root);
double input_box_width(double content_w);
double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);
double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);
double field_text_height(const rd_block *b, double line_h);
double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);
double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);
int control_atom_box(const rd_doc *doc, const rd_block *b);
double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);
void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                               double content_w);
void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b,
                           double left, double content_w, double ry,
                           double ascent, double height);
void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                           double x, double y, double dw, double dh);
int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                   double content_w, int flexed, double *x, double *y, double *dw, double *dh, int *pending);
void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                            double left, double ry, double content_w, double row_h, int flexed);
void video_stop(browser_window *w);
int video_read_frame(browser_window *w);
int video_play(browser_window *w, const char *m3u8_url);
void video_seek_to(browser_window *w, double t);
double video_position_s(const browser_window *w);
void video_toggle_pause(browser_window *w);
msp_hub *mse_for_tab(tab *t);
void *mse_for_frame(tab *t);
void mse_close_frame(void *engine);
void video_display_size(const browser_window *w, const rd_block *blk, double box_w,
                        double *dw, double *dh);
void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                    double content_w, double *x, double *y, double *dw, double *dh);
int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk,
                    double x, double y, double wd, double h);
int mse_timeout(browser_window *w, uint64_t now);
void mse_step(browser_window *w);
int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double y, double wd, double h);
void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                                double left, double ry, double content_w, double row_h);
double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);
double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);
void align_inline_boxes(rc_layout *L, double content_w);
double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);
void box_path4(cairo_t *cr, double x, double y, double w, double h,
                      const double *rc);
void box_path(cairo_t *cr, double x, double y, double w, double h, double r);
double box_ink_reach(const rc_box *bx);
extern const cairo_user_data_key_t bui_mask_cache_key;
cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h,
                                        int angle_deg, const int *cols,
                                        const int *pos1000, int nst, double alpha);
/* The colour of a border or outline the author gave none and no ancestor gave a `color`. */
int border_default_color(const ui_theme *th);
void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
                       double rad, const double radius_c[4], const ui_theme *th);
void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy,
                                 const ui_bg_image *bgimg, const ui_bg_image *bgimg2,
                                 const ui_theme *th);
void fip_clear_hits(browser_window *w);
void fip_sync(browser_window *w, const rc_layout *L);
void fip_reveal(browser_window *w, double content_h);
void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L,
                              const rc_row *r, double left, double ry,
                              double content_w, double band_w);
void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L,
                                 const rc_row *r, double left, double ry,
                                 double content_w, double band_w, int mode);
int ov_box_clips(const pv_box_def *d);
int box_is_transformed(const pv_box_def *d);
int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w,
                         double box_h, cairo_matrix_t *m, int64_t elapsed_ms);
/* An open compositing group of a replaced element (bui_replaced.c); def NULL = none was needed. */
typedef struct repl_fx { const pv_box_def *def; rc_box box; } repl_fx;
int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
                  double x, double y, double cw, double ch, repl_fx *fx);
void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);
/* The width a replaced element of a content_w column is sized in: its own edges out, and such that its
 * percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is
 * already the used width a flex container gave it. */
double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);
double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);
void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
                      double size, const rc_ext *x);
void valign_extend_line(const rc_state *s, double *h, double *baseline_off);
void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);
int valign_in_atom(const rc_state *s);
int valign_feed_parent(rc_state *s, const rc_ibox *ib);
void valign_raise_atom(const rc_state *s, rc_ibox *ib);
void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);
void valign_offset_line(rc_layout *L, const rc_state *s);
double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);
double repl_ascent(const rd_block *b, double h, double font_px);
void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y,
                   double ow, double oh, double cb_w);
int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);
int row_owner_block_id(const rc_layout *L, const rc_row *r);
void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth,
                         const rd_doc *doc, int block_id,
                         const rc_layout *L, double origin, double left);
int box_forms_stacking_context(const pv_box_def *def);
void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                    double bx, double by, double bw, double bh);
/* Opacity of the boxes around a flat-painted box or row (bui_stack.c). */
int flow_row_transparent(const browser_window *w, int box, int stop);
int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha);
int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha);
void flow_group_close(cairo_t *cr, double alpha);
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
                                    const rc_box *mbx, double mox, double moy,
                                    const bui_mask_ctx *mc);
void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                                         const rc_box *bx, double ox, double oy);
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
                                      const rc_box *bx, double left, double origin,
                                      double content_w, double page_w,
                                      double content_top, double content_h,
                                      char *row_done);
int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);
double pinned_dy_at(const browser_window *w, int box_index, double pin);
/* The painter's transform of positioned box pb, layout space -> window; *any = 0 when identity. */
int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                      double left, double origin, cairo_matrix_t *m, int *any);
/* (*px, *py) mapped into positioned box pb's untransformed layout space, through the transforms the
 * painter applies to it; 0 when it renders nothing. */
int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                         double left, double origin, double *px, double *py);
int box_within(const rd_doc *doc, int box, int root);
void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                          int anchor, double left, double origin, double page_w,
                          double content_top, double content_h, int only_root);
void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                                 const bt_positioned *pb, double left, double origin,
                                 double content_top, double content_h, double page_w,
                                 int *clip_stack, int *clip_depth, const rc_layout *L);
void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
                             double origin, double content_top, double content_h,
                             double page_w, int owner);
void paint_nested_children(cairo_t *cr, browser_window *w,
                                   const rc_layout *L, int parent_id,
                                   double left, double origin, double content_w,
                                   double content_top, double content_h,
                                   char *box_done, char *row_done);
void geom_from_layout(const browser_window *w, const rc_layout *L, double left,
                             double top0, double content_w, double pin, jg_table *g);
void paint_canvas_background(cairo_t *cr, rc_layout *L);
void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,
                                   rc_layout *L, double left, double origin,
                                   double content_top, double content_h, double view_w,
                                   defer_paint_fn paint_deferred, void *dctx);
double gui_prof_now_ms(void);
void gui_prof_log(const char *what, double ms);
rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,
                                   double content_h);
void layout_cache_free(browser_window *w);
void paint_structured(cairo_t *cr, browser_window *w, double content_top,
                             double content_h);
void export_pdf(browser_window *w);
void png_content_box(const browser_window *w, double page_w, double png_margin,
                            double *left, double *content_w);
const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,
                                      char abs[URL_MAX_LEN + 1]);
void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,
                            tab_fetch_fn img_fetch, void *fetch_ctx);
void refresh_canvas_slots(browser_window *w);
void images_land(browser_window *w);
void refresh_frame_images(browser_window *w);
void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);
void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);
void repaint_frames_of(browser_window *w, const void *engine);
void export_png(browser_window *w);
const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                                   double content_h, rc_layout *own, int *owned);
void hit_layout_done(rc_layout *own, int owned);
double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);
const char *link_at_point(browser_window *w, double px, double py);
const char *video_at_point(browser_window *w, double px, double py,
                                  const char **host_out);
int cursor_at_point(browser_window *w, double px, double py);
dom_node_id node_at_point(browser_window *w, double px, double py);
const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);
dom_node_id frag_at_point(browser_window *w, double px, double py,
                                 int *out_block_id);
void frames_after_input(browser_window *w);
int frame_press(browser_window *w, double px, double py);
int frame_capture_move(browser_window *w, double px, double py);
void frame_hover(browser_window *w, double px, double py);
int frame_capture_release(browser_window *w, double px, double py);
int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h,
                                int allow_anim);
const char *url_fragment(const char *url);
void scroll_to_url_fragment(browser_window *w);
void frag_hold_check(browser_window *w);
void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);
void navigate_fragment(browser_window *w, const char *fragment);
const char *js_same_doc_fragment(browser_window *w, const tab_page *p);
void open_internal(browser_window *w, const char *url);
void open_link_background(browser_window *w, const char *href);
void set_page_url(browser_window *w, const char *url);
void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);
void frames_drain(browser_window *w);
void ws_apply_ops(browser_window *w, const tab_page *page);
void apply_history_ops(browser_window *w, const tab_page *page);
void history_step(browser_window *w, int steps);
browser_status gui_navigate(browser_window *w, const char *url);
int tab_index_of_uid(const browser_window *w, uint32_t uid);
void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id,
                        const char *data, size_t len);
int win_background_ticks(browser_window *w, uint64_t now);
void win_drain(browser_window *w);
/* WebExtension backgrounds and runtime messaging (gui/bui_ext.c, spec/ext_background.md). */
void ext_bg_start(browser_window *w);
void ext_bg_stop(browser_window *w);
/* Re-reads the installed extensions and restarts their workers; 0, or -1 on OOM. */
int ext_reload(browser_window *w);
/* Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once
 * per FC_EXT_STORAGE_SAVE_MS unless force. Returns ms until the next save is due, or -1. */
int ext_storage_flush(browser_window *w, uint64_t now, int force);
void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url,
                    const char *tab_url, int frame_id, const tab_page *page);
void ext_from_bg(browser_window *w);

/* Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7). */
int ext_action_count(const browser_window *w);
/* The user invoked ext's action on the page in front: activeTab for that tab (bui_ext.c). */
void ext_grant_active(browser_window *w, size_t ext);
const char *ext_action_name(const browser_window *w, int k);
int ext_panel_action(const browser_window *w);   /* slot of the open popup, -1 none */
void ext_panel_open(browser_window *w, int action);
void ext_panel_close(browser_window *w);
int ext_panel_owns(const browser_window *w, uint32_t uid);
void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);
int ext_panel_timeout(const browser_window *w, uint64_t now);
void ext_panel_step(browser_window *w);
int ext_panel_press(browser_window *w, double px, double py);
void ext_panel_paint(cairo_t *cr, browser_window *w);
/* A view painted at bw wide (height = content, at most max_h); images via fetch. */
cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetch,
                                  void *ctx, int bw, int max_h, long *out_h);
/* The node under (lx, ly) of a view laid out at bw x bh (the frame/panel hit-test). */
dom_node_id frame_node_at(const pv_view *view, const char *url, int bw, int bh, double lx, double ly);
void ext_window_gone(browser_window *w, uint32_t uid);
/* The installed extension whose own page url is (spec/ext_pages.md), or (size_t)-1. */
size_t ext_page_index(const browser_window *w, const char *url);
int apply_click_result(browser_window *w, tab_page *page);
void focus_follow_page(browser_window *w, dom_node_id node);
void input_pump(browser_window *w);
void input_post(browser_window *w, iq_item *it);
int key_wait_step(browser_window *w, uint64_t now);
void on_tab_async(browser_window *w);
void settle_page(browser_window *w);
void dispatch_click(browser_window *w, double px, double py, int submit_node);
const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp,
                                       double px, double py, double origin, double left,
                                       double content_w);
const rd_block *input_at_point(browser_window *w, double px, double py);
void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len,
                           const char *content_type, nav_cause why);
void do_load_as(browser_window *w, const char *url, nav_cause why);
void save_current_page(browser_window *w);
void preview_drop(browser_window *w);
int preview_step(browser_window *w, uint64_t now);
void deliver_fetch_result(browser_window *w, fetch_job *j);
void drain_fetch_results(browser_window *w);
void click_control(browser_window *w, const rd_block *ctl);
void toggle_choice(browser_window *w, const rd_block *ctl);
void submit_form(browser_window *w, const rd_block *rep);
void submit_form_now(browser_window *w, const rd_block *rep);
void toggle_reader(browser_window *w);
void reopen_closed_tab(browser_window *w);
void open_site_panel(browser_window *w);
void menu_activate(browser_window *w, int row, am_part part);
int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);
void site_panel_act(browser_window *w, sp_action a);
void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
                             int *loading, bui_chrome_view *v);
void redraw(browser_window *w);
extern const struct xdg_wm_base_listener wm_base_listener;
extern const struct xdg_surface_listener xdg_surface_listener;
extern const struct xdg_toplevel_listener toplevel_listener;
extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;
void update_hover(browser_window *w);
size_t con_count(const browser_window *w);
const fb_entry *con_at(const browser_window *w, size_t i);
int con_overflow(const browser_window *w);
void freebug_redraw(browser_window *w);
void freebug_show(browser_window *w);
void freebug_toggle(browser_window *w);
void freebug_destroy(browser_window *w);
int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);
int freebug_is_open(const browser_window *w);
void freebug_panes_invalidate(browser_window *w);
void freebug_handle_key(browser_window *w, xkb_keysym_t sym,
                               const char *utf8, int n, int ctrl, int shift);
void freebug_pointer_button(browser_window *w, uint32_t serial,
                                    uint32_t button, uint32_t state);
void freebug_pointer_motion(browser_window *w);
void freebug_pointer_axis(browser_window *w, wl_fixed_t value);
int stop_loading(browser_window *w);
void load_current(browser_window *w);
void go_omnibox(browser_window *w);
double scroll_line_px(const browser_window *w);
double scroll_max(const browser_window *w);
double scroll_goal(browser_window *w);
void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);
void scroll_animate_to(browser_window *w, double target);
extern const struct wl_data_device_listener data_device_listener;
void freebug_copy_console(browser_window *w);
void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              const char *event_type, const char *key,
                              int key_code, const char *value);
void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                                 const char *event_type,
                                 int client_x, int client_y, int button);
/* The press ended: pointerup/mouseup on node_id (none = DOM_NODE_NONE), then the clicks the
 * press held (spec/input_queue.md "Pulsación"). */
void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y);
void fip_open_bar(browser_window *w);
void fip_close_bar(browser_window *w);
int fip_click(browser_window *w, double x, double y);
chl_find_part fip_hot_at(const browser_window *w, double x, double y);
void page_key_default(browser_window *w, xkb_keysym_t sym);
void key_repeat_fire(browser_window *w);
extern const struct wl_keyboard_listener keyboard_listener;

#endif /* FREEDOM_BUI_SHARED_H */
