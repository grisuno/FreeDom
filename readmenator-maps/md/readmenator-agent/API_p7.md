# API (page 7 of 25)
Previous: [API_p6.md](API_p6.md)

## gui/bui_shared.h (continued)
- `ext_panel_close` (function) `gui/bui_shared.h:836` `void ext_panel_close(browser_window *w);`
- `ext_panel_owns` (function) `gui/bui_shared.h:837` `int ext_panel_owns(const browser_window *w, uint32_t uid);`
- `ext_panel_event` (function) `gui/bui_shared.h:838` `void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);`
- `ext_panel_timeout` (function) `gui/bui_shared.h:839` `int ext_panel_timeout(const browser_window *w, uint64_t now);`
- `ext_panel_step` (function) `gui/bui_shared.h:840` `void ext_panel_step(browser_window *w);`
- `ext_panel_press` (function) `gui/bui_shared.h:841` `int ext_panel_press(browser_window *w, double px, double py);`
- `ext_panel_paint` (function) `gui/bui_shared.h:842` `void ext_panel_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_deliver` (function) `gui/bui_shared.h:843` `int ext_panel_deliver(browser_window *w, fetch_job *j);`
- `ext_panel_fd` (function) `gui/bui_shared.h:844` `int ext_panel_fd(const browser_window *w);` -- int  ext_action_tip(browser_window *w, lp_preview *p); /* A decoded icon (images_land): 1 when it was one of them....
- `ext_panel_async` (function) `gui/bui_shared.h:845` `void ext_panel_async(browser_window *w);` -- /* A decoded icon (images_land): 1 when it was one of them. int  ext_icon_land(browser_window *w, const il_result...
- `ext_panel_release` (function) `gui/bui_shared.h:847` `int ext_panel_release(browser_window *w, double px, double py);` -- void ext_icons_free(browser_window *w); int ext_panel_action(const browser_window *w);   /* slot of the open popup...
- `ext_panel_motion` (function) `gui/bui_shared.h:848` `int ext_panel_motion(browser_window *w, double px, double py);`
- `ext_panel_wheel` (function) `gui/bui_shared.h:849` `int ext_panel_wheel(browser_window *w, double px, double py, double delta);`
- `ext_panel_key` (function) `gui/bui_shared.h:850` `int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);`
- `ext_panel_editing` (function) `gui/bui_shared.h:851` `int ext_panel_editing(const browser_window *w);` -- int ext_panel_owns(const browser_window *w, uint32_t uid); void ext_panel_event(browser_window *w, int kind, int id...
- `ext_panel_cursor` (function) `gui/bui_shared.h:852` `int ext_panel_cursor(const browser_window *w);` -- void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len); int ext_panel_timeout(const...
- `panel_launch` (function) `gui/bui_shared.h:854` `int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);` -- void ext_panel_step(browser_window *w); int ext_panel_press(browser_window *w, double px, double py); void...
- `gui_load_free` (function) `gui/bui_shared.h:855` `void gui_load_free(gui_load *g);`
- `pane_new` (function) `gui/bui_shared.h:860` `doc_pane *pane_new(int view_w, int view_h);` -- /* Input over the open popup; 1 when it was the popup's. int ext_panel_release(browser_window *w, double px, double...
- `pane_free` (function) `gui/bui_shared.h:861` `void pane_free(doc_pane *p);`
- `pane_set_fonts` (function) `gui/bui_shared.h:862` `void pane_set_fonts(doc_pane *p, pgl_fonts *f);`
- `pane_set` (function) `gui/bui_shared.h:863` `int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id...` -- int ext_panel_wheel(browser_window *w, double px, double py, double delta); int ext_panel_key(browser_window *w...
- `pane_ready` (function) `gui/bui_shared.h:865` `int pane_ready(const doc_pane *p);`
- `pane_focus` (function) `gui/bui_shared.h:866` `void pane_focus(doc_pane *p, dom_node_id focus);`
- `pane_caret` (function) `gui/bui_shared.h:868` `void pane_caret(doc_pane *p, int delta, int edge);`
- `pane_height` (function) `gui/bui_shared.h:869` `int pane_height(const doc_pane *p);`
- `pane_paint` (function) `gui/bui_shared.h:870` `cairo_surface_t *pane_paint(doc_pane *p);`
- `pane_hit` (function) `gui/bui_shared.h:871` `void pane_hit(doc_pane *p, double x, double y, doc_hit *out);`
- `pane_wheel` (function) `gui/bui_shared.h:872` `int pane_wheel(doc_pane *p, double x, double y, double delta);`
- `pane_geometry` (function) `gui/bui_shared.h:873` `void pane_geometry(const doc_pane *p, jg_table *g);` -- typedef struct doc_hit { dom_node_id node; int box; const char *href; int cursor; } doc_hit;   /* href borrowed...
- `doc_hit_at` (function) `gui/bui_shared.h:874` `void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double...`
- `paint_doc_layout` (function) `gui/bui_shared.h:876` `void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w...`
- `ext_window_gone` (function) `gui/bui_shared.h:880` `void ext_window_gone(browser_window *w, uint32_t uid);`
- `ext_inject_drop` (function) `gui/bui_shared.h:881` `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);`
- `ext_inject_lost` (function) `gui/bui_shared.h:882` `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);`
- `ext_page_index` (function) `gui/bui_shared.h:884` `size_t ext_page_index(const browser_window *w, const char *url);` -- cairo_surface_t *pane_paint(doc_pane *p); void pane_hit(doc_pane *p, double x, double y, doc_hit *out); int...
- `apply_click_result` (function) `gui/bui_shared.h:885` `int apply_click_result(browser_window *w, tab_page *page);`
- `focus_follow_page` (function) `gui/bui_shared.h:886` `void focus_follow_page(browser_window *w, dom_node_id node);`
- `input_pump` (function) `gui/bui_shared.h:887` `void input_pump(browser_window *w);`
- `input_post` (function) `gui/bui_shared.h:888` `void input_post(browser_window *w, iq_item *it);`
- `key_wait_step` (function) `gui/bui_shared.h:889` `int key_wait_step(browser_window *w, uint64_t now);`
- `on_tab_async` (function) `gui/bui_shared.h:890` `void on_tab_async(browser_window *w);`
- `settle_page` (function) `gui/bui_shared.h:891` `void settle_page(browser_window *w);`
- `dispatch_click` (function) `gui/bui_shared.h:892` `void dispatch_click(browser_window *w, double px, double py, int submit_node);`
- `input_in_layout` (function) `gui/bui_shared.h:893` `const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py...`
- `input_at_point` (function) `gui/bui_shared.h:896` `const rd_block *input_at_point(browser_window *w, double px, double py);`
- `do_submit_post` (function) `gui/bui_shared.h:897` `void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type...`
- `do_load_as` (function) `gui/bui_shared.h:899` `void do_load_as(browser_window *w, const char *url, nav_cause why);`
- `save_current_page` (function) `gui/bui_shared.h:900` `void save_current_page(browser_window *w);`
- `preview_drop` (function) `gui/bui_shared.h:901` `void preview_drop(browser_window *w);`
- `preview_step` (function) `gui/bui_shared.h:902` `int preview_step(browser_window *w, uint64_t now);`
- `deliver_fetch_result` (function) `gui/bui_shared.h:903` `void deliver_fetch_result(browser_window *w, fetch_job *j);`
- `drain_fetch_results` (function) `gui/bui_shared.h:904` `void drain_fetch_results(browser_window *w);`
- `click_control` (function) `gui/bui_shared.h:905` `void click_control(browser_window *w, const rd_block *ctl);`
- `toggle_choice` (function) `gui/bui_shared.h:906` `void toggle_choice(browser_window *w, const rd_block *ctl);`
- `submit_form` (function) `gui/bui_shared.h:907` `void submit_form(browser_window *w, const rd_block *rep);`
- `submit_form_now` (function) `gui/bui_shared.h:908` `void submit_form_now(browser_window *w, const rd_block *rep);`
- `toggle_reader` (function) `gui/bui_shared.h:909` `void toggle_reader(browser_window *w);`
- `reopen_closed_tab` (function) `gui/bui_shared.h:910` `void reopen_closed_tab(browser_window *w);`
- `open_site_panel` (function) `gui/bui_shared.h:911` `void open_site_panel(browser_window *w);`
- `menu_activate` (function) `gui/bui_shared.h:912` `void menu_activate(browser_window *w, int row, am_part part);`
- `site_panel_now` (function) `gui/bui_shared.h:913` `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);`
- `site_panel_act` (function) `gui/bui_shared.h:914` `void site_panel_act(browser_window *w, sp_action a);`
- `chrome_view_fill` (function) `gui/bui_shared.h:915` `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);`
- `redraw` (function) `gui/bui_shared.h:917` `void redraw(browser_window *w);`
- `update_hover` (function) `gui/bui_shared.h:922` `void update_hover(browser_window *w);`
- `con_count` (function) `gui/bui_shared.h:923` `size_t con_count(const browser_window *w);`
- `con_at` (function) `gui/bui_shared.h:924` `const fb_entry *con_at(const browser_window *w, size_t i);`
- `con_overflow` (function) `gui/bui_shared.h:925` `int con_overflow(const browser_window *w);`
- `freebug_redraw` (function) `gui/bui_shared.h:926` `void freebug_redraw(browser_window *w);`
- `freebug_show` (function) `gui/bui_shared.h:927` `void freebug_show(browser_window *w);`
- `freebug_toggle` (function) `gui/bui_shared.h:928` `void freebug_toggle(browser_window *w);`
- `freebug_destroy` (function) `gui/bui_shared.h:929` `void freebug_destroy(browser_window *w);`
- `freebug_owns_surface` (function) `gui/bui_shared.h:930` `int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);`
- `freebug_is_open` (function) `gui/bui_shared.h:931` `int freebug_is_open(const browser_window *w);`
- `freebug_panes_invalidate` (function) `gui/bui_shared.h:932` `void freebug_panes_invalidate(browser_window *w);`
- `freebug_handle_key` (function) `gui/bui_shared.h:933` `void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);`
- `freebug_pointer_button` (function) `gui/bui_shared.h:935` `void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);`
- `freebug_pointer_motion` (function) `gui/bui_shared.h:937` `void freebug_pointer_motion(browser_window *w);`
- `freebug_pointer_axis` (function) `gui/bui_shared.h:938` `void freebug_pointer_axis(browser_window *w, wl_fixed_t value);`
- `stop_loading` (function) `gui/bui_shared.h:939` `int stop_loading(browser_window *w);`
- `load_current` (function) `gui/bui_shared.h:940` `void load_current(browser_window *w);`
- `go_omnibox` (function) `gui/bui_shared.h:941` `void go_omnibox(browser_window *w);`
- `scroll_line_px` (function) `gui/bui_shared.h:942` `double scroll_line_px(const browser_window *w);`
- `scroll_max` (function) `gui/bui_shared.h:943` `double scroll_max(const browser_window *w);`
- `scroll_goal` (function) `gui/bui_shared.h:944` `double scroll_goal(browser_window *w);`
- `scroll_animate_to_ms` (function) `gui/bui_shared.h:945` `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);`
- `scroll_animate_to` (function) `gui/bui_shared.h:946` `void scroll_animate_to(browser_window *w, double target);`
- `freebug_copy_console` (function) `gui/bui_shared.h:948` `void freebug_copy_console(browser_window *w);`
- `dispatch_js_event` (function) `gui/bui_shared.h:949` `void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int...`
- `dispatch_mouse_event` (function) `gui/bui_shared.h:952` `void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int...`
- `held` (function) `gui/bui_shared.h:956` `* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id...`
- `fip_open_bar` (function) `gui/bui_shared.h:958` `void fip_open_bar(browser_window *w);`
- `fip_close_bar` (function) `gui/bui_shared.h:959` `void fip_close_bar(browser_window *w);`
- `fip_click` (function) `gui/bui_shared.h:960` `int fip_click(browser_window *w, double x, double y);`
- `page_key_default` (function) `gui/bui_shared.h:962` `void page_key_default(browser_window *w, xkb_keysym_t sym);`
- `key_repeat_fire` (function) `gui/bui_shared.h:963` `void key_repeat_fire(browser_window *w);`
- `select_rows` (function) `gui/bui_shared.h:968` `size_t select_rows(const char *opts, sm_opt **out);` -- The press ended: pointerup/mouseup on node_id (none = DOM_NODE_NONE), then the clicks the * press held...
- `select_open` (function) `gui/bui_shared.h:969` `void select_open(browser_window *w, const rd_block *b);`
- `select_open_panel` (function) `gui/bui_shared.h:970` `void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);` -- press held (spec/input_queue.md "Pulsación"). void dispatch_mouse_release(browser_window *w, dom_node_id node_id...
- `select_close` (function) `gui/bui_shared.h:971` `void select_close(browser_window *w);`
- `select_open_focused` (function) `gui/bui_shared.h:973` `int select_open_focused(browser_window *w, xkb_keysym_t sym);` -- void fip_close_bar(browser_window *w); int fip_click(browser_window *w, double x, double y); chl_find_part...
- `select_press` (function) `gui/bui_shared.h:975` `int select_press(browser_window *w, double x, double y);` -- chl_find_part fip_hot_at(const browser_window *w, double x, double y); void page_key_default(browser_window *w...
- `select_release` (function) `gui/bui_shared.h:976` `int select_release(browser_window *w);`
- `select_motion` (function) `gui/bui_shared.h:977` `int select_motion(browser_window *w, double x, double y);`
- `select_wheel` (function) `gui/bui_shared.h:978` `int select_wheel(browser_window *w, double delta);`
- `select_key` (function) `gui/bui_shared.h:979` `int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);`
- `select_paint` (function) `gui/bui_shared.h:980` `void select_paint(cairo_t *cr, browser_window *w);`
- `ext_panel_select` (function) `gui/bui_shared.h:982` `void ext_panel_select(browser_window *w, dom_node_id node, int option);` -- size_t select_rows(const char *opts, sm_opt **out); void select_open(browser_window *w, const rd_block *b)...
- `pane_select` (function) `gui/bui_shared.h:984` `const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);` -- void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh); void...
- `pagemenu_open` (function) `gui/bui_shared.h:987` `void pagemenu_open(browser_window *w, double x, double y, int force);` -- int  select_open_focused(browser_window *w, xkb_keysym_t sym); /* Each returns 1 when the open list took the event....
- `pagemenu_release` (function) `gui/bui_shared.h:988` `void pagemenu_release(browser_window *w, double x, double y);` -- /* Each returns 1 when the open list took the event. int  select_press(browser_window *w, double x, double y); int...
- `pagemenu_allowed` (function) `gui/bui_shared.h:989` `void pagemenu_allowed(browser_window *w, int prevented);` -- int  select_press(browser_window *w, double x, double y); int  select_release(browser_window *w); int...
- `pagemenu_step` (function) `gui/bui_shared.h:990` `int pagemenu_step(browser_window *w, uint64_t now);` -- int  select_release(browser_window *w); int  select_motion(browser_window *w, double x, double y); int...
- `pagemenu_close` (function) `gui/bui_shared.h:991` `void pagemenu_close(browser_window *w);` -- int  select_motion(browser_window *w, double x, double y); int  select_wheel(browser_window *w, double delta); int...
- `pagemenu_shown` (function) `gui/bui_shared.h:992` `int pagemenu_shown(const browser_window *w);`
- `pagemenu_press` (function) `gui/bui_shared.h:994` `int pagemenu_press(browser_window *w, double x, double y);` -- void select_paint(cairo_t *cr, browser_window *w); /* The popup's page hears that option of its select node was...
- `pagemenu_motion` (function) `gui/bui_shared.h:995` `int pagemenu_motion(browser_window *w, double x, double y);`
- `pagemenu_key` (function) `gui/bui_shared.h:996` `int pagemenu_key(browser_window *w, xkb_keysym_t sym);`
- `pagemenu_paint` (function) `gui/bui_shared.h:997` `void pagemenu_paint(cairo_t *cr, browser_window *w);`
- `image_at_point` (function) `gui/bui_shared.h:999` `const rd_block *image_at_point(browser_window *w, double px, double py);` -- /* --- The right-click menu (bui_pagemenu.c, spec/page_menu.md) --- void pagemenu_open(browser_window *w, double x...
- `field_focus` (function) `gui/bui_shared.h:1001` `void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);` -- void pagemenu_open(browser_window *w, double x, double y, int force);   /* the right button went down void...
- `clipboard_copy` (function) `gui/bui_shared.h:1002` `void clipboard_copy(browser_window *w);`
- `clipboard_cut` (function) `gui/bui_shared.h:1003` `void clipboard_cut(browser_window *w);`
- `clipboard_paste` (function) `gui/bui_shared.h:1004` `void clipboard_paste(browser_window *w);`
- `save_url_as` (function) `gui/bui_shared.h:1006` `void save_url_as(browser_window *w, const char *url);` -- int  pagemenu_shown(const browser_window *w); /* Each returns 1 when the open menu took the event. int...
- `ext_menu_clicked` (function) `gui/bui_shared.h:1010` `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);` -- int  pagemenu_key(browser_window *w, xkb_keysym_t sym); void pagemenu_paint(cairo_t *cr, browser_window *w); /* The...

## gui/bui_stack.c
Depends on: `gui/bui_shared.h`
- `ov_box_bounds` (function) `gui/bui_stack.c:19` `int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out)` -- Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying block_id bid, returning 1 if any exists.
- `ov_content_rect` (function) `gui/bui_stack.c:62` `static void ov_content_rect(const rc_box *bx, const pv_box_def *d,
                            do...` -- Computes the PADDING-box rect (in page coords: y, x, w, h) of a box: the region overflow clips to (CSS Overflow 3...
- `rows` (function) `gui/bui_stack.c:77` `* RC_IMAGE rows (see its declaration);`
- `fragment` (function) `gui/bui_stack.c:78` `* first fragment (rc_frag.block_id, stamped at flow_emit_frag time) -- using
 * blk->block_id alo...`
- `ov_reconcile_at` (function) `gui/bui_stack.c:97` `static void ov_reconcile_at(cairo_t *cr, int *clip_stack, int *clip_depth,
                      ...` -- Reconciles the cairo overflow clip stack: pops clips that are no longer ancestors of block_id (common-prefix rule)...
- `ov_reconcile` (function) `gui/bui_stack.c:141` `void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int blo...`
- `box_forms_stacking_context` (function) `gui/bui_stack.c:151` `int box_forms_stacking_context(const pv_box_def *def)` -- Does this box need its own offscreen compositing group?
- `bui_blend_operator` (function) `gui/bui_stack.c:187` `static cairo_operator_t bui_blend_operator(int mix_blend)` -- Maps CSS mix-blend-mode to the Cairo compositing operator used when a box's offscreen group is blended back over its...
- `bui_gaussian_blur_surface` (function) `gui/bui_stack.c:213` `static void bui_gaussian_blur_surface(cairo_surface_t *surf, double sigma)` -- Gaussian blur of a premultiplied ARGB32 surface, standard deviation `sigma` px, in place (CSS Filter Effects 1...
- `bui_paint_backdrop_blur` (function) `gui/bui_stack.c:256` `void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                ...` -- backdrop-filter: blur (2026-07-19, glassmorphism v1).
- `bui_mask_ref_rect` (function) `gui/bui_stack.c:312` `static int bui_mask_ref_rect(const rc_layout *L, int ref, rc_box *out)` -- The layout rect (x, y, w, h) and rc_box of box `ref`, found among the in-flow boxes or the * positioned ones; 0 when...
- `bui_build_mask` (function) `gui/bui_stack.c:328` `static cairo_surface_t *bui_build_mask(const pv_box_def *def, const rc_box *bx_in,
              ...`
- `box_alpha_now` (function) `gui/bui_stack.c:441` `static double box_alpha_now(const pv_box_def *def, uint64_t elapsed_ms)` -- cairo_set_source_rgba(c2, 0.0, 0.0, 0.0, alpha); cairo_mask_surface(c2, res, 0.0, 0.0); cairo_destroy(c2)...
- `ancestor_alpha` (function) `gui/bui_stack.c:489` `static double ancestor_alpha(const browser_window *w, int box, int stop)` -- The product of the opacities around `box` up to `stop` (excluded; -1 = the root): CSS Color 4 section 3.2, opacity...
- `flow_row_transparent` (function) `gui/bui_stack.c:503` `int flow_row_transparent(const browser_window *w, int box, int stop)` -- 1 when a row of `box` shows nothing: the box or one around it, inside `stop`, has opacity 0. * (A partial opacity...
- `flow_group_open_self` (function) `gui/bui_stack.c:511` `int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha)` -- 1 when a row of `box` shows nothing: the box or one around it, inside `stop`, has opacity 0. * (A partial opacity...
- `flow_group_open` (function) `gui/bui_stack.c:519` `int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha)` -- if (d == NULL) return 0; return (box != stop && box_alpha_now(d, now_ms() - w->page_load_mono_ms) <= 0.0) ||...
- `flow_group_close` (function) `gui/bui_stack.c:526` `void flow_group_close(cairo_t *cr, double alpha)`
- `bui_pop_group_composite` (function) `gui/bui_stack.c:536` `void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms,
           ...` -- Composites the currently-pushed group back onto cr using def's opacity/mix-blend (the group must already be open via...
- `corner` (function) `gui/bui_stack.c:569` `* the shift a filtered box came out displaced by that corner (the window's toolbar). */ cairo_translate(fcr, -x1, -y1);`
- `made` (function) `gui/bui_stack.c:605` `* its zero channels made (255,255,255,alpha 0) -- an invalid * premultiplied value Cairo composites as ADDITIVE...`
- `the` (function) `gui/bui_stack.c:709` `* the (already filtered) group with the shadow color, blur it, and * paint it under the group at the declared offset...`
- `limits` (function) `gui/bui_stack.c:755` `* documents narrower v1 limits (no overflow:hidden, no negative z-index). A box
 * grouped this w...`
- `paint_box_decoration_grouped` (function) `gui/bui_stack.c:824` `void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                               ...`
- `fill` (function) `gui/bui_stack.c:854` `* fill (paint_content_row's r->bg_rgb branch) cascades the SAME author * background-color as the box, but paints in...`
- `paint_box_and_direct_rows` (function) `gui/bui_stack.c:865` `void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
              ...` -- (blk->block_id match), together, when the box forms a stacking context -- so a translucent/blended box's background...
- `box_transform_matrix` (function) `gui/bui_stack.c:902` `&& box_transform_matrix(def, left + bx->x, origin + bx->top, bx->w, bx->h, &m, elapsed);`
- `bui_pop_group_composite` (function) `gui/bui_stack.c:958` `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,
             ...`
- `compositing` (function) `gui/bui_stack.c:974` `* * Group compositing (M1.1 increments 3-4): a box that forms a CSS stacking context * (box_forms_stacking_context...`
- `pinned_dy_at` (function) `gui/bui_stack.c:1015` `double pinned_dy_at(const browser_window *w, int box_index, double pin)` -- The scroll a viewport-pinned box adds back to the page origin in this frame: the window's pin_dy for a box...
- `pinned_dy` (function) `gui/bui_stack.c:1020` `static double pinned_dy(const browser_window *w, int box_index)`
- `sub_defer_root` (function) `gui/bui_stack.c:1027` `static int sub_defer_root(const rd_doc *doc, int box, int anchor)` -- The outermost box between `box` (inclusive) and `anchor` (exclusive) that is an in-flow positioned box with a...
- `box_within` (function) `gui/bui_stack.c:1039` `int box_within(const rd_doc *doc, int box, int root)`
- `paint_oof_sub` (function) `gui/bui_stack.c:1065` `void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                       ...` -- only_root < 0: the whole sub-layout, except (when the layer is collecting, sub_defer_on) the * positive-z subtrees...
- `paint_positioned_one` (function) `gui/bui_stack.c:1135` `void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                   ...`
- `paint_positioned_placed` (function) `gui/bui_stack.c:1173` `static void paint_positioned_placed(cairo_t *cr, browser_window *w, const ui_theme *th,
         ...` -- /* The ancestors' transforms move this box too: what is on screen is judged after them. cairo_matrix_t above, undo =...
- `box` (function) `gui/bui_stack.c:1309` `* content belongs to that box (painted by its own positioned entry). */
    if (sub == NULL)`
- `paint_owned_negz` (function) `gui/bui_stack.c:1425` `void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left,
                ...` -- Paints the negative-z positioned boxes owned by stacking-context box `owner`, right after * that box's own...
- `paint_nested_children` (function) `gui/bui_stack.c:1441` `void paint_nested_children(cairo_t *cr, browser_window *w,
                                   con...` -- R6: recursively paints child boxes of `parent_id` that form stacking contexts, inside the parent's already-open...
- `bui_pop_group_composite` (function) `gui/bui_stack.c:1464` `bui_pop_group_composite(cr, cdef, now_ms() - w->page_load_mono_ms, &L->boxes[j], left, origin,
  ...`

## gui/bui_sticky.c
Depends on: `gui/bui_shared.h`
- `carried` (function) `gui/bui_sticky.c:19` `static double carried(const stick_ctx *c, int bid)` -- #include "bui_shared.h" #include <math.h> #include <stdlib.h> typedef struct stick_ctx { const rd_doc *doc; double...
- `box_of` (function) `gui/bui_sticky.c:30` `static const rc_box *box_of(const rc_layout *S, int bid)`
- `scrollport` (function) `gui/bui_sticky.c:38` `static int scrollport(const rd_doc *doc, const rc_layout *S, const pv_box_def *d, double view[2])` -- The scrollport of sticky box `d` in S's coordinates: its nearest scroll container, else the window (`view`, in the...
- `inset_px` (function) `gui/bui_sticky.c:61` `static double inset_px(int px, int pct, double h)` -- if (bx != NULL && bx->scroll_max > 0.0) { view[0] = bx->top + box_edge_px(bx->bord_tw); view[1] = bx->top + bx->h...
- `settle` (function) `gui/bui_sticky.c:66` `static void settle(const browser_window *w, stick_ctx *c, rc_layout *L, rc_layout *S, double dy,
...`
- `sticky_apply` (function) `gui/bui_sticky.c:90` `int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h)`

## gui/bui_tabs.c
Depends on: `gui/bui_shared.h`
- `load_settings_page` (function) `gui/bui_tabs.c:12` `static void load_settings_page(browser_window *w, const char *query)` -- bui_tabs — navigation entry (do_load), the tab strip state and the frame painting entry that composes chrome and...
- `arrives` (function) `gui/bui_tabs.c:29` `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
- `strcmp` (function) `gui/bui_tabs.c:111` `&& strcmp(auth_host_buf, w->auth_host) != 0)`
- `resolve` (function) `gui/bui_tabs.c:179` `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
- `tab_save` (function) `gui/bui_tabs.c:228` `void tab_save(browser_window *w)` -- Parks the active tab's live state into its slot (a shallow move: the slot and the live fields briefly alias the same...
- `tab_restore` (function) `gui/bui_tabs.c:258` `void tab_restore(browser_window *w)` -- The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window * keeps none of it.
- `free_live_page` (function) `gui/bui_tabs.c:286` `static void free_live_page(browser_window *w)` -- w->cur_rpolicy = c->cur_rpolicy; w->conn_known = c->conn_known; w->conn_downgrade = c->conn_downgrade...
- `tab_ctx_release` (function) `gui/bui_tabs.c:297` `void tab_ctx_release(tab_ctx *c)` -- } /* Frees the LIVE page's owned state (used when closing the foreground tab). static void...
- `tab_show_ready` (function) `gui/bui_tabs.c:326` `static void tab_show_ready(browser_window *w)` -- if (c->bg_images[i].surface != NULL) cairo_surface_destroy(c->bg_images[i].surface); free(c->bg_images[i].url); }...
- `tab_switch` (function) `gui/bui_tabs.c:335` `void tab_switch(browser_window *w, int idx)` -- browser_free(&c->bs); memset(c, 0, sizeof *c); } /* The tab just brought to the foreground finished loading while...
- `uitab_close` (function) `gui/bui_tabs.c:403` `void uitab_close(browser_window *w, int idx)`
- `chrome_of` (function) `gui/bui_tabs.c:460` `chl_layout chrome_of(const browser_window *w)` -- browser_set_url_bar(&w->bs, (u != NULL) ? u : ""); w->menu_open = 0; w->url_bar_focused = 0; tab_show_ready(w); }...
- `tab_move` (function) `gui/bui_tabs.c:472` `void tab_move(browser_window *w, int from, int to)` -- Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping).
- `tab_title` (function) `gui/bui_tabs.c:499` `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)` -- void tab_drag_motion(browser_window *w) { if (!w->tab_dragging) { if (fabs(w->ptr_x - w->tab_press_x) <...
- `tabbar_top` (function) `gui/bui_tabs.c:519` `static double tabbar_top(const browser_window *w)` -- Top of the tab strip: directly under the client-side titlebar (or at the surface * top under server-side decorations).
- `toolbar_top` (function) `gui/bui_tabs.c:526` `double toolbar_top(const browser_window *w)` -- Top of the toolbar: under the tab strip, which is always reserved.
- `content_geometry` (function) `gui/bui_tabs.c:530` `void content_geometry(const browser_window *w, double *top, double *height)`
- `page_side` (function) `gui/bui_tabs.c:560` `static double page_side(const browser_window *w, int side)`
- `content_margin_x` (function) `gui/bui_tabs.c:564` `double content_margin_x(const browser_window *w)`
- `content_margins_x` (function) `gui/bui_tabs.c:575` `static double content_margins_x(const browser_window *w)` -- return (w->doc != NULL) ?
- `root_cap` (function) `gui/bui_tabs.c:580` `double root_cap(const rd_doc *doc)`
- `content_width` (function) `gui/bui_tabs.c:585` `double content_width(const browser_window *w)`
- `html_center_offset` (function) `gui/bui_tabs.c:595` `double html_center_offset(const browser_window *w)`
- `content_left` (function) `gui/bui_tabs.c:605` `double content_left(const browser_window *w)`
- `scrollbar_metrics` (function) `gui/bui_tabs.c:613` `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...` -- Geometry of the vertical scrollbar in surface coordinates, plus the current thumb position.
- `scrollbar_drag_to` (function) `gui/bui_tabs.c:641` `void scrollbar_drag_to(browser_window *w)` -- Maps the current pointer Y (less the grab offset) to a scroll offset while the * thumb is being dragged, then repaints.
- `draw_scrollbar` (function) `gui/bui_tabs.c:658` `void draw_scrollbar(cairo_t *cr, const browser_window *w)` -- Paints the scrollbar track and thumb.
- `chrome_hot_at` (function) `gui/bui_tabs.c:697` `ui_hot chrome_hot_at(const browser_window *w, double px, double py)` -- The chrome part under (px, py), packed with its tab (ui_hot).
- `hot_actionable` (function) `gui/bui_tabs.c:709` `int hot_actionable(const browser_window *w, ui_hot hot)` -- A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would * do something: Back/Forward...
- `menu_layout_of` (function) `gui/bui_tabs.c:721` `am_layout menu_layout_of(const browser_window *w)` -- The application menu's geometry (spec/app_menu.md): one am_layout for the painter, * the pointer and the keyboard...

## gui/bui_text.c
Depends on: `gui/bui_shared.h`
- `rc_float_bottom` (function) `gui/bui_text.c:12` `double rc_float_bottom(const rc_state *s)` -- bui_text — text primitives of the content layout: fonts, shaped slices, fragments, the open line, float exclusions...
- `rc_float_clear` (function) `gui/bui_text.c:21` `void rc_float_clear(rc_state *s)` -- Ends the float context: drops every exclusion and moves cur_top below the tallest one.
- `rc_float_clear_side` (function) `gui/bui_text.c:31` `int rc_float_clear_side(rc_state *s, int clear, double margin)`
- `rc_float_band` (function) `gui/bui_text.c:56` `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
        ...` -- int right = s->floats[i].side == 1; if (clear == CSS_CLEAR_BOTH || clear == (right ?
- `rc_float_next` (function) `gui/bui_text.c:69` `double rc_float_next(const rc_state *s, double y)` -- /* What the live floats take from the sides of [ctx_left, ctx_left + avail) over [y, y + h). void...
- `rc_float_refresh` (function) `gui/bui_text.c:81` `static void rc_float_refresh(rc_state *s, double line_h)` -- Recomputes the open line's float insets for its own cur_top, discarding exclusions the flow has already passed.
- `rc_float_fit_line` (function) `gui/bui_text.c:110` `static void rc_float_fit_line(rc_state *s, double line_h)` -- CSS 2.1 9.5: "if there is not enough horizontal room for the line box beside the float, it is shifted downward until...
- `line_limit` (function) `gui/bui_text.c:125` `double line_limit(const rc_state *s, double content_w)` -- The right edge available to the open line: the block's content width minus what a float steals from the right at...
- `rc_free` (function) `gui/bui_text.c:133` `void rc_free(rc_layout *L)`
- `rc_add_box` (function) `gui/bui_text.c:157` `rc_box *rc_add_box(rc_layout *L)`
- `rc_add_frag` (function) `gui/bui_text.c:171` `rc_frag *rc_add_frag(rc_layout *L)`
- `rc_add_row` (function) `gui/bui_text.c:186` `rc_row *rc_add_row(rc_layout *L)`
- `family_face` (function) `gui/bui_text.c:202` `static const char *family_face(int family)` -- Maps an author font-family bucket (css_font_family) to a Cairo toy-font family. * The engine matches no exact...
- `HarfBuzz` (function) `gui/bui_text.c:213` `* descriptor via HarfBuzz (text_shape);`
- `content_font_ex` (function) `gui/bui_text.c:224` `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...` -- Selects the slice font: the toy face (for the fallback path and chrome) plus the HarfBuzz descriptor the shapers...
- `sites` (function) `gui/bui_text.c:237` `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
- `content_font` (function) `gui/bui_text.c:246` `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
- `set_rgb_alpha` (function) `gui/bui_text.c:253` `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` -- Sets the source color, applying an author opacity (0..100) as an alpha when set * (-1 = fully opaque).
- `utf8_clen` (function) `gui/bui_text.c:262` `size_t utf8_clen(const char *s, size_t n)` -- Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte), * clamped to n.
- `draw_slice` (function) `gui/bui_text.c:295` `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)` -- Draws a text slice at (x, baseline) in the current content font/source.
- `frag_styled` (function) `gui/bui_text.c:313` `int frag_styled(const rc_frag *f)` -- True if a fragment needs the per-cluster path (text-transform other than none/unset, or a non-zero letter-spacing).
- `styled_advance` (function) `gui/bui_text.c:320` `double styled_advance(cairo_t *cr, const rc_frag *f)` -- Advance (px) of a fragment's text under its text-transform + letter-spacing.
- `styled_draw` (function) `gui/bui_text.c:342` `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` -- Draws a fragment's text starting at (x, baseline) under its text-transform + * letter-spacing.
- `block_style` (function) `gui/bui_text.c:365` `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
- `block_margins` (function) `gui/bui_text.c:393` `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...` -- cb_w is the containing block's content width: a PERCENTAGE vertical margin * resolves against it, not against any...
- `slice_box_side` (function) `gui/bui_text.c:426` `static void slice_box_side(rc_box *bx, int right)` -- `box-decoration-break: slice` (CSS Fragmentation 5.4): the side a line break cut has no border, padding * or round...
- `area` (function) `gui/bui_text.c:441` `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
- `leave_inline_box` (function) `gui/bui_text.c:502` `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
- `atoms_extend_line` (function) `gui/bui_text.c:531` `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...` -- A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold it, above the baseline for an...
- `line_owner` (function) `gui/bui_text.c:609` `static int line_owner(const rc_layout *L, const rc_state *s)` -- The box around every fragment of the line: the first fragment's, or the parent of the outermost * inline-level box...
- `flush_line` (function) `gui/bui_text.c:620` `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line_height` (function) `gui/bui_text.c:701` `double open_line_height(const rc_state *s, const ui_theme *th)` -- Height the currently open line WILL have when it flushes (same formula flush_line uses): an out-of-flow static...
- `break_line` (function) `gui/bui_text.c:716` `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)`
- `open_line` (function) `gui/bui_text.c:758` `void open_line(rc_layout *L, rc_state *s)`
- `it` (function) `gui/bui_text.c:768` `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...`
- `flow_emit_frag` (function) `gui/bui_text.c:778` `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
- `flow_smallcaps_word` (function) `gui/bui_text.c:851` `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...` -- One word under synthesized small caps (spec/text_case.md): its lowercase runs are capitals at TC_SMALLCAPS_SCALE of...

## gui/bui_textsel.c
Depends on: `gui/bui_shared.h`, `include/text_select.h`
- `by_text` (function) `gui/bui_textsel.c:40` `static int by_text(const void *a, const void *c)`
- `is_text` (function) `gui/bui_textsel.c:45` `static int is_text(const rd_block *b)`
- `drop_blocks` (function) `gui/bui_textsel.c:49` `static void drop_blocks(struct text_sel *t)`
- `drop_text` (function) `gui/bui_textsel.c:57` `static void drop_text(struct text_sel *t)`
- `textsel_free` (function) `gui/bui_textsel.c:63` `void textsel_free(browser_window *w)`
- `keep_text` (function) `gui/bui_textsel.c:72` `static void keep_text(struct text_sel *t)` -- free(t->text); t->text = NULL; t->tlen = 0; } void textsel_free(browser_window *w) { if (w->tsel == NULL) return...
- `synced` (function) `gui/bui_textsel.c:89` `static struct text_sel *synced(browser_window *w)` -- t->on = 0; if (!txs_order(&t->sel, &s, &e) || s.block >= t->n) return; size_t need = txs_text(t->b, t->n, s, e...
- `block_of` (function) `gui/bui_textsel.c:143` `static size_t block_of(const struct text_sel *t, const char *addr)` -- } else { t->on = t->down = 0; drop_text(t); return t; } } t->sel.anchor = back ? e : s; t->sel.focus = back ? s : e...
- `source_of` (function) `gui/bui_textsel.c:157` `static const char *source_of(const rc_frag *f, size_t *len)` -- static size_t block_of(const struct text_sel *t, const char *addr) { size_t lo = 0, hi = t->n; while (lo < hi) {...
- `piece_room` (function) `gui/bui_textsel.c:164` `static int piece_room(pieces *q)`
- `collect` (function) `gui/bui_textsel.c:177` `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,
   ...` -- static int piece_room(pieces *q) { if (q->n < q->cap) return 1; size_t cap = q->cap ? q->cap * 2 : 256; txs_piece *p...
- `bytes_before` (function) `gui/bui_textsel.c:204` `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)` -- if (f->text[j] == ' ') jdx += jgap; if (f->hidden || f->repl != NULL || f->text == NULL || f->len == 0) continue...
- `pos_at` (function) `gui/bui_textsel.c:222` `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)` -- double was = 0.0; for (size_t at = 0; at < f->len;) { size_t next = at + utf8_clen(f->text + at, f->len - at)...
- `textsel_over_text` (function) `gui/bui_textsel.c:255` `int textsel_over_text(browser_window *w, double x, double y)`
- `textsel_text` (function) `gui/bui_textsel.c:260` `const char *textsel_text(browser_window *w, size_t *len)`
- `tell_page` (function) `gui/bui_textsel.c:269` `static void tell_page(browser_window *w)` -- Tells the page what the user selected (getSelection, selectionchange): the characters and some * before them, never...
- `textsel_clear` (function) `gui/bui_textsel.c:293` `void textsel_clear(browser_window *w)`
- `textsel_cancel_press` (function) `gui/bui_textsel.c:303` `void textsel_cancel_press(browser_window *w)` -- t->told = t->on; input_post(w, &it); } void textsel_clear(browser_window *w) { struct text_sel *t = w->tsel; if (t...
- `textsel_all` (function) `gui/bui_textsel.c:307` `void textsel_all(browser_window *w)`
- `extend_to` (function) `gui/bui_textsel.c:318` `static void extend_to(struct text_sel *t, txs_pos p)` -- if (w->tsel != NULL && w->tsel->down) { w->tsel->down = 0; textsel_clear(w); } } void textsel_all(browser_window *w)...
- `textsel_press` (function) `gui/bui_textsel.c:327` `void textsel_press(browser_window *w, double x, double y, int shift)`
- `textsel_motion` (function) `gui/bui_textsel.c:357` `int textsel_motion(browser_window *w, double x, double y)`
- `textsel_release` (function) `gui/bui_textsel.c:372` `int textsel_release(browser_window *w)`
- `textsel_step` (function) `gui/bui_textsel.c:381` `int textsel_step(browser_window *w)` -- redraw(w); } return 1; } int textsel_release(browser_window *w) { struct text_sel *t = w->tsel; if (t == NULL ||...
- `textsel_sync` (function) `gui/bui_textsel.c:395` `void textsel_sync(browser_window *w)`
- `textsel_paint_frag` (function) `gui/bui_textsel.c:400` `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                 ...` -- double past = w->ptr_y < top ? w->ptr_y - top : w->ptr_y > top + h - 1.0 ? w->ptr_y - top - h + 1.0 : 0.0; double to...

## gui/bui_theme.c
Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`
- `ui_theme_default` (function) `gui/bui_theme.c:15` `ui_theme ui_theme_default(void)` -- bui_theme — presentation palettes for the Wayland/Cairo GUI.
- `ui_theme_dark` (function) `gui/bui_theme.c:92` `ui_theme ui_theme_dark(void)` -- Dark reading palette.
- `ui_theme_sepia` (function) `gui/bui_theme.c:138` `ui_theme ui_theme_sepia(void)` -- Sepia reading palette: warm paper background and dark-brown ink, easier on the eyes for long-form text.
- `ui_theme_for` (function) `gui/bui_theme.c:190` `ui_theme ui_theme_for(int mode)` -- t.menu_bg        = (ui_rgb){ 0.95, 0.90, 0.80 }; t.menu_border    = (ui_rgb){ 0.55, 0.46, 0.32 }; t.menu_text      =...
- `rgb_from_packed` (function) `gui/bui_theme.c:199` `ui_rgb rgb_from_packed(int packed)` -- t.scrollbar_thumb_hot = (ui_rgb){ 0.44, 0.35, 0.22 }; return t; } /* The single place that maps the theme mode to a...
- `set_rgb` (function) `gui/bui_theme.c:204` `void set_rgb(cairo_t *cr, ui_rgb c)`

## gui/bui_valign.c
Depends on: `gui/bui_shared.h`, `include/css_length.h`
- `valign_note_frag` (function) `gui/bui_valign.c:11` `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...` -- A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts * where it ends up...
- `valign_extend_line` (function) `gui/bui_valign.c:28` `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)` -- : fe->ascent + fe->descent + 2.0 * half_gap; double half = (lead - fe->ascent - fe->descent) / 2.0; double up =...
- `valign_place_line` (function) `gui/bui_valign.c:44` `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)` -- The line box is final: the fragments that hang from its edges get their shift, and the ones * inside a raised atom...
- `valign_half_ex` (function) `gui/bui_valign.c:61` `double valign_half_ex(const rc_state *s)` -- Half the x-height `middle` centres on.
- `valign_raise_atom` (function) `gui/bui_valign.c:67` `void valign_raise_atom(const rc_state *s, rc_ibox *ib)` -- An atom with text stands with its first baseline on the line's unless vertical-align says * otherwise. up/down are...
- `valign_ibox_raise` (function) `gui/bui_valign.c:80` `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)` -- otherwise. up/down are its border box around that baseline, and come back moved. void valign_raise_atom(const...
- `valign_ibox_offset` (function) `gui/bui_valign.c:92` `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_offset_line` (function) `gui/bui_valign.c:104` `void valign_offset_line(rc_layout *L, const rc_state *s)` -- position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is * painted off its...
- `valign_in_atom` (function) `gui/bui_valign.c:125` `int valign_in_atom(const rc_state *s)` -- An atom directly inside another one (an icon in a button) is a line of THAT box: it sets the * outer baseline (CSS...

## gui/bui_webreq.c
Depends on: `gui/bui_shared.h`, `include/freedom_config.h`
- `ext_gate_set` (function) `gui/bui_webreq.c:19` `void ext_gate_set(xh_group *g)`
- `frame_of` (function) `gui/bui_webreq.c:26` `static int frame_of(const char *url)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `same_document` (function) `gui/bui_webreq.c:33` `static int same_document(const char *a, const char *b)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `describe` (function) `gui/bui_webreq.c:38` `static wr_request describe(ext_req *q, int status)`
- `ask_wait` (function) `gui/bui_webreq.c:57` `static unsigned ask_wait(void)`
- `ext_request_ask` (function) `gui/bui_webreq.c:63` `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
- `ext_request_done` (function) `gui/bui_webreq.c:70` `void ext_request_done(ext_req *q, int status)`
- `ext_request_headers` (function) `gui/bui_webreq.c:76` `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `hop_ends` (function) `gui/bui_webreq.c:106` `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` -- ho_merge(out, cap, ops, 0); free(now); now = ho_apply(lines, out); } r.headers = now; r.ops = NULL...
- `ext_hop` (function) `gui/bui_webreq.c:113` `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...`
- `refresh` (function) `gui/bui_webreq.c:155` `static void refresh(char **field, const char *lines, const char *name)` -- if (v != WR_PASS) h->by = (uint16_t)d.ext; if (v == WR_PASS) { ext_req q = *h->q; q.url = to; q.method = method; v =...
- `ext_response_judge` (function) `gui/bui_webreq.c:162` `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)`
- `ext_request_file` (function) `gui/bui_webreq.c:192` `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...`

## gui/bui_window.h
Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_inject.h`, `include/ext_install.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/inner_scroll.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/line_break.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/select_menu.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
Imported by: `gui/bui_layout.h`
- `painter` (function) `gui/bui_window.h:128` `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...`
- `fields` (function) `gui/bui_window.h:290` `* fields (so the 200+ render/event call sites stay unchanged);`
- `landed` (function) `gui/bui_window.h:512` `* yet when the document landed (spec/anchor.md);`
- `delay` (function) `gui/bui_window.h:529` `* timer delay (tab_page.next_timer_ms);`
- `main` (function) `gui/bui_window.h:720` `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`

## gui/bui_xform.c
Depends on: `gui/bui_shared.h`
- `box_is_transformed` (function) `gui/bui_xform.c:13` `int box_is_transformed(const pv_box_def *d)`
- `bui_skew_tan` (function) `gui/bui_xform.c:34` `static double bui_skew_tan(int deg)` -- transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the box's full 2D affine transform...
- `box_transform_matrix` (function) `gui/bui_xform.c:41` `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
- `flow_matrix` (function) `gui/bui_xform.c:168` `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
     ...` -- The matrix the transforms of box `id` and of the boxes around it (up to `stop`, exclusive; -1 = the page) put on...
- `cull_band` (function) `gui/bui_xform.c:195` `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` -- The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the viewport taken back...
- `flow_span_shown` (function) `gui/bui_xform.c:211` `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
 ...` -- Whether the span [y, y + h) of box `id`, grown by `ink`, shows in the band [top, top + band_h) once * the transforms...
- `positioned_matrix` (function) `gui/bui_xform.c:223` `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...` -- The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it forms a group)...
- `positioned_unproject` (function) `gui/bui_xform.c:243` `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...` -- Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on * what is...
- `frag_matrix` (function) `gui/bui_xform.c:256` `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
 ...` -- The transforms a fragment has beyond its row's: those of the inline-level boxes it sits in, up to * the box that...
- `flow_unproject` (function) `gui/bui_xform.c:269` `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
  ...` -- Maps (*px, *py) into the space box `id`'s content was laid out in, back through its transforms and * those around it...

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

## include/border_collapse.h
Imported by: `fuzz/fuzz_border_collapse.c`, `src/border_collapse.c`, `src/pv_collapse.c`, `tests/test_border_collapse.c`
- `bcl_resolve` (function) `include/border_collapse.h:38` `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);` -- Rewrites the sides of cells[0, n): the shared borders halved, the outer ones whole. rows holds the borders of nrows...

## include/box_blur.h
Imported by: `fuzz/fuzz_box_blur.c`, `gui/bui_window.h`, `src/box_blur.c`, `tests/test_box_blur.c`
- `bb_box_sizes` (function) `include/box_blur.h:16` `int bb_box_sizes(double sigma, int sizes[3]);` -- The three odd box widths approximating a Gaussian of standard deviation sigma. * Returns 0 (sizes untouched) when...
- `wider` (function) `include/box_blur.h:21` `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...`
- `alpha` (function) `include/box_blur.h:27` `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...`

## include/box_hit.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_box_hit.c`, `gui/bui_window.h`, `src/box_hit.c`, `tests/test_box_hit.c`
- `bh_pick_rect` (function) `include/box_hit.h:36` `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, size_t nparent);` -- bh_pick, but a box never loses to one of its own ancestors: a child overflowing a narrower parent is the innermost...


Next: [API_p8.md](API_p8.md)
