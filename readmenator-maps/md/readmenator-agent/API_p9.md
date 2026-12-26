# API (page 9 of 32)
Previous: [API_p8.md](API_p8.md)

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
Depends on: `gui/bui_shared.h`, `include/cookie.h`, `include/freedom_config.h`
- `ext_gate_set` (function) `gui/bui_webreq.c:20` `void ext_gate_set(xh_group *g)`
- `frame_of` (function) `gui/bui_webreq.c:27` `static int frame_of(const char *url)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `same_document` (function) `gui/bui_webreq.c:34` `static int same_document(const char *a, const char *b)` -- A frame has no number of its own on the network side: its document's address names it, so every * request of one...
- `describe` (function) `gui/bui_webreq.c:39` `static wr_request describe(ext_req *q, int status)`
- `ask_wait` (function) `gui/bui_webreq.c:58` `static unsigned ask_wait(void)`
- `ext_request_ask` (function) `gui/bui_webreq.c:64` `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
- `ext_request_done` (function) `gui/bui_webreq.c:71` `void ext_request_done(ext_req *q, int status)`
- `ext_request_headers` (function) `gui/bui_webreq.c:77` `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
- `hop_ends` (function) `gui/bui_webreq.c:107` `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` -- ho_merge(out, cap, ops, 0); free(now); now = ho_apply(lines, out); } r.headers = now; r.ops = NULL...
- `storage_forget_note` (function) `gui/bui_webreq.c:114` `void storage_forget_note(char **list, const char *url, const char *headers)`
- `ext_hop` (function) `gui/bui_webreq.c:125` `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...`
- `refresh` (function) `gui/bui_webreq.c:169` `static void refresh(char **field, const char *lines, const char *name)` -- if (v != WR_PASS) h->by = (uint16_t)d.ext; if (v == WR_PASS) { ext_req q = *h->q; q.url = to; q.method = method; v =...
- `ext_response_judge` (function) `gui/bui_webreq.c:176` `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)`
- `ext_request_file` (function) `gui/bui_webreq.c:207` `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...`

## gui/bui_window.h
Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/blur_cache.h`, `include/bookmark_io.h`, `include/bookmark_page.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/canvas_text.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_inject.h`, `include/ext_install.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/inner_scroll.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/line_break.h`, `include/link_nav.h`, `include/load_status.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/media_pcm.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/resource_gate.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/select_menu.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
Imported by: `gui/bui_layout.h`
- `fields` (function) `gui/bui_window.h:316` `* fields (so the 200+ render/event call sites stay unchanged);`
- `landed` (function) `gui/bui_window.h:567` `* yet when the document landed (spec/anchor.md);`
- `delay` (function) `gui/bui_window.h:584` `* timer delay (tab_page.next_timer_ms);`
- `main` (function) `gui/bui_window.h:799` `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`

## gui/bui_xform.c
Depends on: `gui/bui_shared.h`
- `box_is_transformed` (function) `gui/bui_xform.c:13` `int box_is_transformed(const pv_box_def *d)`
- `bui_skew_tan` (function) `gui/bui_xform.c:35` `static double bui_skew_tan(double deg)` -- transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the box's full 2D affine transform...
- `box_transform_matrix` (function) `gui/bui_xform.c:42` `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
- `flow_matrix` (function) `gui/bui_xform.c:102` `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
     ...` -- The matrix the transforms of box `id` and of the boxes around it (up to `stop`, exclusive; -1 = the page) put on...
- `cull_band` (function) `gui/bui_xform.c:128` `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` -- The visible band [*y, *y + *h) as content painted under m sees it: the bounding box of the viewport taken back...
- `flow_span_shown` (function) `gui/bui_xform.c:144` `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
 ...` -- Whether the span [y, y + h) of box `id`, grown by `ink`, shows in the band [top, top + band_h) once * the transforms...
- `positioned_matrix` (function) `gui/bui_xform.c:156` `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...` -- The transform paint_positioned_one puts on positioned box pb (its ancestors', then its own when it forms a group)...
- `positioned_unproject` (function) `gui/bui_xform.c:175` `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...` -- Maps the window point (*px, *py) into positioned box pb's untransformed layout space, so a hit lands on * what is...
- `frag_matrix` (function) `gui/bui_xform.c:188` `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
 ...` -- The transforms a fragment has beyond its row's: those of the inline-level boxes it sits in, up to * the box that...
- `flow_unproject` (function) `gui/bui_xform.c:201` `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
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
- `ab_query_len` (function) `include/about_page.h:29` `unsigned long ab_query_len(const char *query);` -- Classifies url (case-insensitive name).
- `ab_canonical` (function) `include/about_page.h:32` `const char *ab_canonical(ab_page p);` -- Classifies url (case-insensitive name).

## include/addon_api.h
Imported by: `fuzz/fuzz_ext_prompt.c`, `gui/bui_addons.c`, `src/addon_api.c`, `src/js_addons.c`, `tests/test_ext_prompt.c`
- `aap_origin_ok` (function) `include/addon_api.h:32` `int aap_origin_ok(const char *url);` -- #define AAP_URL_MAX   2048u #define AAP_HASH_HEX  64u typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL...
- `aap_parse` (function) `include/addon_api.h:35` `int aap_parse(const char *data, size_t len, aap_req *out);` -- typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL, AAP_ENABLE, AAP_UNINSTALL } aap_verb; typedef struct...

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
- `am_count` (function) `include/app_menu.h:70` `int am_count(void);` -- const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark when the caller says it is on...
- `am_item_at` (function) `include/app_menu.h:73` `const am_item *am_item_at(int row);` -- typedef struct am_rect { double x, y, w, h; } am_rect; typedef struct am_layout { am_rect panel; int     n...
- `am_row_of` (function) `include/app_menu.h:76` `int am_row_of(am_action a);` -- typedef struct am_layout { am_rect panel; int     n;                        /* rows, separators included am_rect...
- `height` (function) `include/app_menu.h:79` `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...`
- `am_hit` (function) `include/app_menu.h:86` `int am_hit(const am_layout *l, double x, double y, am_part *part);` -- The row under (x, y), or -1 outside the panel. *part (may be NULL) receives which part: AM_PART_ROW for an action...
- `am_step` (function) `include/app_menu.h:90` `int am_step(int row, int dir);` -- Keyboard focus: the next row in direction dir (+1 / -1) after `row` that is not a * separator, wrapping around. row...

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

## include/blur_cache.h
Imported by: `fuzz/fuzz_blur_cache.c`, `gui/bui_window.h`, `src/blur_cache.c`, `tests/test_blur_cache.c`
- `bbc_new` (function) `include/blur_cache.h:17` `bbc_cache *bbc_new(size_t byte_budget, size_t max_entries);` -- Holds at most byte_budget bytes (each entry keeps its input and its output) in max_entries. * NULL when either bound...
- `bbc_free` (function) `include/blur_cache.h:18` `void bbc_free(bbc_cache *c);`
- `bbc_blur` (function) `include/blur_cache.h:23` `int bbc_blur(bbc_cache *c, unsigned char *px, int w, int h, int stride, double sigma);` -- Blurs the w x h premultiplied ARGB32 rectangle px in place, or writes what the same pixels gave before: a hit...
- `bbc_bytes` (function) `include/blur_cache.h:25` `size_t bbc_bytes(const bbc_cache *c);`
- `bbc_hits` (function) `include/blur_cache.h:26` `size_t bbc_hits(const bbc_cache *c);`

## include/bookmark_io.h
Depends on: `include/bookmarks.h`
Imported by: `fuzz/fuzz_bookmark_io.c`, `gui/bui_window.h`, `src/bookmark_io.c`, `tests/test_bookmark_io.c`
- `bio_export_html` (function) `include/bookmark_io.h:45` `char *bio_export_html(const bm_tree *t, size_t *len);` -- BIO_ERR_LARGE,      /* over BIO_MAX_FILE or BM_MAX_NODES BIO_ERR_EMPTY,      /* a known format with no bookmark in...
- `bio_format_name` (function) `include/bookmark_io.h:48` `const char *bio_format_name(bio_format f);` -- } bio_status; typedef struct bio_stats { bio_format format; size_t     skipped;   /* entries whose address is not...

## include/bookmark_page.h
Depends on: `include/bookmarks.h`, `include/settings_page.h`
Imported by: `fuzz/fuzz_bookmark_io.c`, `gui/bui_window.h`, `src/bookmark_page.c`, `tests/test_bookmark_page.c`
- `bkp_build` (function) `include/bookmark_page.h:75` `void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out);` -- Lays the manager out for an area w x h scrolled by scroll.
- `bkp_star_build` (function) `include/bookmark_page.h:87` `void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h, stp_measure m, void *ctx...` -- Lays the star panel out under anchor (x, y, w, h), inside a win_w x win_h window.

## include/bookmarks.h
Imported by: `include/bookmark_io.h`, `include/bookmark_page.h`, `src/bookmarks.c`, `tests/test_bookmarks.c`
- `bm_new` (function) `include/bookmarks.h:48` `bm_tree *bm_new(void);`
- `bm_free` (function) `include/bookmarks.h:49` `void bm_free(bm_tree *t);`
- `bm_clone` (function) `include/bookmarks.h:50` `bm_tree *bm_clone(const bm_tree *t);`
- `bm_url_ok` (function) `include/bookmarks.h:52` `int bm_url_ok(const char *url);`
- `bm_count` (function) `include/bookmarks.h:55` `void bm_count(const bm_tree *t, size_t *links, size_t *folders);` -- const char *title;         /* never NULL const char *url;           /* NULL for a folder int64_t     added...
- `bm_get` (function) `include/bookmarks.h:58` `int bm_get(const bm_tree *t, bm_id id, bm_info *out);` -- } bm_info; typedef struct bm_tree bm_tree; bm_tree *bm_new(void); void     bm_free(bm_tree *t); bm_tree...
- `bm_search` (function) `include/bookmarks.h:85` `size_t bm_search(const bm_tree *t, const char *query, bm_id *out, size_t cap);` -- Links whose title or address holds every word of query (ASCII case-insensitive), in tree order, * at most cap.
- `bm_format` (function) `include/bookmarks.h:95` `char *bm_format(const bm_tree *t, size_t *len);` -- The codec of the sealed file. bm_format: owned, NUL-terminated, NULL on failure. bm_parse: a * line it does not know...
- `bm_parse` (function) `include/bookmarks.h:96` `bm_tree *bm_parse(const char *text, size_t len, bm_status *st);`

## include/border_collapse.h
Imported by: `fuzz/fuzz_border_collapse.c`, `src/border_collapse.c`, `src/pv_collapse.c`, `tests/test_border_collapse.c`
- `bcl_resolve` (function) `include/border_collapse.h:38` `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);` -- Rewrites the sides of cells[0, n): the shared borders halved, the outer ones whole. rows holds the borders of nrows...

## include/box_blur.h
Imported by: `fuzz/fuzz_box_blur.c`, `gui/bui_window.h`, `src/blur_cache.c`, `src/box_blur.c`, `tests/test_box_blur.c`
- `bb_box_sizes` (function) `include/box_blur.h:16` `int bb_box_sizes(double sigma, int sizes[3]);` -- The three odd box widths approximating a Gaussian of standard deviation sigma. * Returns 0 (sizes untouched) when...
- `wider` (function) `include/box_blur.h:21` `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...`
- `alpha` (function) `include/box_blur.h:27` `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...`

## include/box_hit.h
Depends on: `include/dom.h`
Imported by: `fuzz/fuzz_box_hit.c`, `gui/bui_window.h`, `src/box_hit.c`, `tests/test_box_hit.c`
- `bh_pick_rect` (function) `include/box_hit.h:38` `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, const int *level...` -- The rect itself (NULL: none).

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
- `bx_background_layer` (function) `include/box_style.h:339` `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);`

## include/box_tree.h
Depends on: `include/box_style.h`, `include/flex_layout.h`, `include/page_view.h`
Imported by: `fuzz/fuzz_box_tree.c`, `fuzz/fuzz_view_wire.c`, `gui/bui_window.h`, `src/box_tree.c`, `src/page_view_internal.h`, `src/tab_internal.h`, `tests/test_box_tree.c`
- `closed` (function) `include/box_tree.h:34` `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...`
- `one` (function) `include/box_tree.h:115` `* of forcing them all onto one (flex-wrap);`
- `line` (function) `include/box_tree.h:136` `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...`
- `node` (function) `include/box_tree.h:186` `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...`
- `bt_abs_auto_shift` (function) `include/box_tree.h:226` `double bt_abs_auto_shift(double avail, double size, int horizontal);` -- Offset of an absolutely positioned box between two declared insets when BOTH its margins on that axis are auto (CSS...
- `bt_abs_auto_offset` (function) `include/box_tree.h:229` `double bt_abs_auto_offset(double room, int before, int after, int horizontal);` -- The same for the BT_MAUTO_* bits of one axis: the free room goes to the margins that are auto, all of it * to a...
- `bt_position_of` (function) `include/box_tree.h:234` `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` -- Border-box origin of the single positioned box i, by the rules of bt_resolve_positioning_ex and without its paint...
- `flow` (function) `include/box_tree.h:242` `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);`
- `bottom` (function) `include/box_tree.h:249` `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...`
- `placed` (function) `include/box_tree.h:256` `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....`
- `bt_box_hidden` (function) `include/box_tree.h:273` `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` -- Stage 2b visibility gate: 1 when the nearest box from `bid` up the parent_id chain that declares a visibility...
- `bt_in_subtree` (function) `include/box_tree.h:279` `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` -- 1 when box `bid` is `root` or a descendant of it on the parent_id chain, else 0 (ancestors, siblings, out-of-range...
- `bt_oof_anchor` (function) `include/box_tree.h:293` `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` -- Stage 2d out-of-flow subtree classification (spec/box_engine.md).
- `bt_oof_root` (function) `include/box_tree.h:294` `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);`
- `bt_fixed_pinned` (function) `include/box_tree.h:306` `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` -- Viewport pinning (spec/box_engine.md "Fixed pinned to the viewport"): 1 when box `bid` is position:fixed or lies...
- `insets` (function) `include/box_tree.h:310` `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...`
- `bt_containing_block` (function) `include/box_tree.h:320` `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` -- The containing block of box i as the positioning solver resolves it: the viewport for FIXED (and for ABSOLUTE with...
- `bt_defer_roots` (function) `include/box_tree.h:346` `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` -- `pos` is the positioned list (out-of-flow boxes), `in_flow[i]` nonzero when box i was laid out in flow.
- `higher` (function) `include/box_tree.h:351` `* nested in when higher (its own z is local to their context). root_of is bt_defer_roots' output. */ int...`
- `bt_behind_root` (function) `include/box_tree.h:356` `int bt_behind_root(const pv_box_def *boxes, size_t nbox, size_t i);` -- The out-of-flow box of negative z-index that box i paints with: i itself, or the nearest ancestor * whose stacking...
- `bt_behind_count` (function) `include/box_tree.h:360` `size_t bt_behind_count(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos);` -- How many of the first boxes of a resolved positioned list paint behind the flow: the negative * contexts and, right...
- `bt_fades` (function) `include/box_tree.h:364` `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i);` -- 1 when box i holds other boxes and shows them through a declared opacity (0 < opacity < 1), which * places it like a...

## include/browser.h
Imported by: `fuzz/fuzz_browser.c`, `gui/bui_window.h`, `src/browser.c`, `tests/test_browser.c`
- `state` (function) `include/browser.h:76` `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);`
- `browser_free` (function) `include/browser.h:80` `void browser_free(browser_state *bs);` -- Zero-initialise or reset a state.
- `browser_set_page` (function) `include/browser.h:85` `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);`
- `one` (function) `include/browser.h:108` `* A navigate while pending first aborts the pending one (the new one replaces it);`
- `browser_commit_pending` (function) `include/browser.h:111` `void browser_commit_pending(browser_state *bs);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_abort_pending` (function) `include/browser.h:112` `int browser_abort_pending(browser_state *bs);`
- `browser_has_pending` (function) `include/browser.h:113` `int browser_has_pending(const browser_state *bs);`
- `browser_entry_doc` (function) `include/browser.h:116` `int browser_entry_doc(const browser_state *bs, size_t pos);` -- Provisional navigation (spec/browser.md 3c). commit: the document (or its error page) landed -- the entry stays and...
- `browser_doc_index` (function) `include/browser.h:120` `int browser_doc_index(const browser_state *bs);` -- Index of the current entry within its document's contiguous run of entries (0 for * the entry the document was...
- `browser_set_entry_scroll` (function) `include/browser.h:126` `void browser_set_entry_scroll(browser_state *bs, double scroll);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_entry_scroll` (function) `include/browser.h:127` `double browser_entry_scroll(const browser_state *bs);`
- `browser_can_back` (function) `include/browser.h:130` `int browser_can_back(const browser_state *bs);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_can_forward` (function) `include/browser.h:131` `int browser_can_forward(const browser_state *bs);`
- `browser_current_url` (function) `include/browser.h:132` `const char *browser_current_url(const browser_state *bs);`
- `browser_is_exception` (function) `include/browser.h:135` `int browser_is_exception(const browser_state *bs, const char *host);` -- Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry, read it when a same-document...
- `browser_url_bar_selection` (function) `include/browser.h:167` `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` -- If a selection exists, writes its start offset and length and returns 1; else 0. * Lets the GUI copy/cut the...
- `browser_url_bar_delete_selection` (function) `include/browser.h:171` `int browser_url_bar_delete_selection(browser_state *bs);` -- Removes the selected range (if any), placing the cursor at its start; returns 1 if * something was removed, else 0.
- `copied` (function) `include/browser.h:179` `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...`
- `browser_status_text` (function) `include/browser.h:186` `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` -- Transient status line (a toast, e.g. "blocked: insecure http link"). msg is copied (truncated to fit) and shown...
- `browser_closed_pop` (function) `include/browser.h:201` `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` -- Takes the most recently closed URL into out[cap].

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

## include/canvas_text.h
Imported by: `fuzz/fuzz_canvas_text.c`, `gui/bui_window.h`, `include/js_canvas.h`, `src/canvas_text.c`, `src/canvas_text_wire.c`, `tests/test_canvas_text.c`
- `cvt_req_ok` (function) `include/canvas_text.h:45` `int cvt_req_ok(const cvt_req *q);` -- uint32_t bold, italic, outline;          /* outline 0: metrics only uint32_t rtl, pad;                       /* the...
- `cvt_layout` (function) `include/canvas_text.h:47` `int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);` -- uint32_t family_len, text_len; } cvt_req; typedef struct cvt_metrics { double advance; double left, right, top...
- `cvt_check` (function) `include/canvas_text.h:49` `int cvt_check(const float *path, size_t n);` -- typedef struct cvt_metrics { double advance; double left, right, top, bottom;         /* ink box; top/bottom y down...

## include/chrome_layout.h
Imported by: `fuzz/fuzz_chrome_layout.c`, `gui/browser_ui_internal.h`, `include/ext_prompt.h`, `include/file_picker.h`, `src/chrome_layout.c`, `tests/test_chrome_layout.c`, `tests/test_fullscreen.c`
- `chl_set_actions` (function) `include/chrome_layout.h:98` `void chl_set_actions(chl_layout *l, int n);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_set_offer` (function) `include/chrome_layout.h:101` `void chl_set_offer(chl_layout *l, int on);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_hide` (function) `include/chrome_layout.h:104` `void chl_hide(chl_layout *l);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_rect` (function) `include/chrome_layout.h:107` `int chl_tab_rect(const chl_layout *l, int i, chl_rect *r);` -- Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu; the pill (and its star) give up the width.
- `chl_tab_close_rect` (function) `include/chrome_layout.h:108` `int chl_tab_close_rect(const chl_layout *l, int i, chl_rect *r);`
- `chl_rect_has` (function) `include/chrome_layout.h:111` `int chl_rect_has(chl_rect r, double x, double y);` -- it again with another n re-places them (0 gives the pill its width back). void chl_set_actions(chl_layout *l, int...
- `chl_tab_drop_index` (function) `include/chrome_layout.h:119` `int chl_tab_drop_index(const chl_layout *l, double x);` -- Absolute index of the visible tab slot under x (clamped to the visible tabs): where a * dragged tab dropped at x...
- `chl_move_index` (function) `include/chrome_layout.h:123` `int chl_move_index(int i, int from, int to);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_for_digit` (function) `include/chrome_layout.h:126` `int chl_tab_for_digit(int digit, int tab_count);` -- Where element i ends up after the element at `from` moves to `to` (the others shift to * close the gap and open the...
- `chl_tab_fallback_title` (function) `include/chrome_layout.h:131` `void chl_tab_fallback_title(const char *url, char *out, size_t cap);` -- A tab label for a page without <title> (Firefox): a file's name for file: URLs and local paths, otherwise the URL...
- `chl_identity_label` (function) `include/chrome_layout.h:182` `const char *chl_identity_label(chl_identity id);` -- CHL_ID_CLASSICAL,   /* https, TLS 1.3 classical key exchange CHL_ID_WEAK,        /* https under the per-host...

## include/clip_shape.h
Imported by: `fuzz/fuzz_clip_shape.c`, `include/css.h`, `src/clip_shape.c`, `src/css_expand_fx.c`, `tests/test_clip_shape.c`
- `csh_parse` (function) `include/clip_shape.h:46` `int csh_parse(const char *text, csh_shape *out);` -- Used values for one box: an ellipse (cx, cy, rx, ry), n points, or a rectangle from (x[0], y[0]) to * (x[1], y[1])...
- `csh_resolve` (function) `include/clip_shape.h:49` `void csh_resolve(const csh_shape *s, double w, double h, csh_path *out);` -- Used values for one box: an ellipse (cx, cy, rx, ry), n points, or a rectangle from (x[0], y[0]) to * (x[1], y[1])...
- `csh_holds` (function) `include/clip_shape.h:52` `int csh_holds(const csh_path *p, double x, double y);` -- csh_kind kind; double   cx, cy, rx, ry; int      evenodd, n; double   x[CSH_MAX_PTS], y[CSH_MAX_PTS]; double...
- `csh_text_holds` (function) `include/clip_shape.h:55` `int csh_text_holds(const char *text, double w, double h, double x, double y);` -- double   x[CSH_MAX_PTS], y[CSH_MAX_PTS]; double   round[2][4]; } csh_path; /* 1 and the shape, or 0: another...

## include/compositor.h
Imported by: `gui/bui_window.h`, `src/box_tree.c`, `src/compositor.c`, `tests/test_compositor.c`
- `cx_forms_stacking_context` (function) `include/compositor.h:60` `int cx_forms_stacking_context(const cx_style *s);` -- Does this box establish a stacking context?
- `cx_item_compare` (function) `include/compositor.h:80` `int cx_item_compare(const cx_item *a, const cx_item *b);` -- Total paint order: layer ascending, then z-index ascending (auto == 0), then document order ascending.
- `cx_sort` (function) `include/compositor.h:84` `void cx_sort(cx_item *items, size_t n);` -- Stable in-place sort of `items` into paint order (uses cx_item_compare).
- `cx_ink_reach` (function) `include/compositor.h:91` `double cx_ink_reach(const int (*layers)[6], int n, int outline_w, int outline_offset);` -- How far (px, >= 0) a box's paint may reach beyond its border box (spec/compositor.md, tanda 95): each outset...
- `cx_span_visible` (function) `include/compositor.h:95` `int cx_span_visible(double top, double h, double reach, double view_top, double view_h);` -- 1 when [top - reach, top + h + reach] touches [view_top, view_top + view_h] (edges * included), else 0.

## include/cookie.h
Imported by: `fuzz/fuzz_cookie.c`, `fuzz/fuzz_resource_gate.c`, `gui/bui_webreq.c`, `include/cookie_jar.h`, `src/cookie.c`, `src/js_cookie.c`, `src/tab_internal.h`, `tests/test_cookie.c`
- `ck_from_script` (function) `include/cookie.h:38` `int ck_from_script(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` -- One document.cookie assignment on the document at host (lowercase) and path.
- `ck_from_response` (function) `include/cookie.h:41` `int ck_from_response(const char *set, const char *host, const char *path, long long now, ck_cookie *out);` -- One document.cookie assignment on the document at host (lowercase) and path.
- `ck_make` (function) `include/cookie.h:45` `int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_parse_line` (function) `include/cookie.h:49` `int ck_parse_line(const char *line, ck_cookie *out);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_line` (function) `include/cookie.h:52` `size_t ck_line(const ck_cookie *c, char *out, size_t cap);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_applies` (function) `include/cookie.h:55` `int ck_applies(const ck_cookie *c, const char *host, const char *path);` -- A cookie from its parts (the extensions' cookies.set), under the same rules but for HttpOnly. * domain and path may...
- `ck_expired` (function) `include/cookie.h:56` `int ck_expired(const ck_cookie *c, long long now);`
- `ck_shadowed` (function) `include/cookie.h:59` `int ck_shadowed(const ck_cookie *c, const ck_cookie *old);` -- int ck_make(ck_str name, ck_str value, const char *domain, const char *cpath, int secure, int http_only, long long...
- `ck_same` (function) `include/cookie.h:60` `int ck_same(const ck_cookie *a, const ck_cookie *b);`
- `ck_clears` (function) `include/cookie.h:64` `unsigned ck_clears(const char *headers);`
- `ck_date` (function) `include/cookie.h:67` `long long ck_date(const char *s, size_t n);` -- /* 1 when c is sent to host and path.
- `ck_document` (function) `include/cookie.h:71` `char *ck_document(const char *const *lines, size_t n, const char *host, const char *path, long long now, int http_only);` -- "name=value; ..." of the n jar lines for host and path: longest path first, no expired one; * http_only 0: what a...

## include/cookie_jar.h
Depends on: `include/cookie.h`
Imported by: `src/cookie_jar.c`, `src/secure_fetch.c`
- `cj_site` (function) `include/cookie_jar.h:20` `void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]);` -- #define FREEDOM_COOKIE_JAR_H #ifdef __cplusplus #error "Freedom is pure C (C11).
- `cj_url_parts` (function) `include/cookie_jar.h:23` `int cj_url_parts(const char *url, char *host, size_t hostsz, char *path, size_t pathsz);` -- #error "Freedom is pure C (C11).
- `subresource` (function) `include/cookie_jar.h:26` `* subresource (NULL = a top-level navigation);`
- `cj_attach` (function) `include/cookie_jar.h:32` `int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may);`
- `cj_take` (function) `include/cookie_jar.h:35` `void cj_take(const char *jar, const char *url, const char *set_cookies, int how);` -- Gives h the cookies of a jar for url.
- `cj_forget` (function) `include/cookie_jar.h:38` `void cj_forget(const char *jar, const char *url);` -- Gives h the cookies of a jar for url.
- `cj_cookies` (function) `include/cookie_jar.h:41` `char *cj_cookies(const char *jar, const char *url, int http_only, ck_samesite may);` -- Gives h the cookies of a jar for url.

## include/csp.h
Imported by: `fuzz/fuzz_csp.c`, `gui/bui_fetch.c`, `src/csp.c`, `src/frame_host.c`, `src/freedom.c`, `src/html_parse.c`, `tests/test_csp.c`
- `csp_inline_attr_ok` (function) `include/csp.h:16` `int csp_inline_attr_ok(const char *list, size_t n);` -- csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md).
- `csp_headers_inline_attr_ok` (function) `include/csp.h:19` `int csp_headers_inline_attr_ok(const char *lines);` -- csp -- whether a document's Content-Security-Policy lets its inline event handlers run (spec/csp.md).

## include/csp_match.h
Imported by: `gui/bui_fetch.c`, `src/csp_match.c`, `src/frame_host.c`, `src/frame_policy.c`, `src/freedom.c`, `src/js_csp.c`, `src/tab_internal.h`, `tests/test_csp_match.c`
- `cspm_url_ok` (function) `include/csp_match.h:28` `int cspm_url_ok(const char *list, cspm_kind k, const char *url, const char *self, const cspm_asker *who, int...` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_inline_ok` (function) `include/csp_match.h:31` `int cspm_inline_ok(const char *list, cspm_kind k, const char *s, size_t n, const cspm_asker *who);` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_eval_ok` (function) `include/csp_match.h:34` `int cspm_eval_ok(const char *list);` -- The element that asks. nonce: its nonce, "" or NULL when none. inserted: a script put it there, the parser did not *...
- `cspm_wasm_ok` (function) `include/csp_match.h:35` `int cspm_wasm_ok(const char *list);`
- `ancestor` (function) `include/csp_match.h:38` `* origin is ancestor ("null" = opaque: only a list that declares none) above the document at self. */ int...`
- `cspm_ancestor_ok` (function) `include/csp_match.h:40` `int cspm_ancestor_ok(const char *list, const char *ancestor, const char *self);`
- `cspm_directive` (function) `include/csp_match.h:43` `const char *cspm_directive(cspm_kind k);` -- frame-ancestors: whether a policy of list declares it, and whether every one that does admits a document whose *...
- `memory` (function) `include/csp_match.h:46` `* memory (*bad = 1). A set longer than CSPM_LIST_MAX becomes one that shuts everything. */ char...`

## include/css.h
Depends on: `include/clip_shape.h`, `include/css_color.h`, `include/css_counter.h`, `include/css_motion.h`, `include/css_mq.h`, `include/flex_layout.h`
Imported by: `fuzz/fuzz_border_collapse.c`, `fuzz/fuzz_css.c`, `fuzz/fuzz_ext_api.c`, `fuzz/fuzz_grid_tracks.c`, `fuzz/fuzz_text_case.c`, `gui/bui_mask_img.c`, `gui/bui_theme.c`, `gui/bui_window.h`, `include/box_style.h`, `include/css_chain.h`, `include/css_computed.h`, `include/css_decl.h`, `include/css_select.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `src/border_collapse.c`, `src/box_tree.c`, `src/compositor.c`, `src/css_atrule.c`, `src/css_box.c`, `src/css_internal.h`, `src/css_length.c`, `src/css_text.c`, `src/css_values.c`, `src/dom_debug.c`, `src/grid_tracks.c`, `src/js_native.c`, `src/page_view_internal.h`, `src/render_doc.c`, `src/tab_internal.h`, `src/text_case.c`, `src/text_shape.c`, `tests/test_border_collapse.c`, `tests/test_box_tree.c`, `tests/test_compositor.c`, `tests/test_css.c`, `tests/test_css_drops.c`, `tests/test_css_gradient.c`, `tests/test_css_length.c`, `tests/test_css_text.c`, `tests/test_css_values.c`, `tests/test_dom_debug.c`, `tests/test_grid_tracks.c`, `tests/test_page_view.c`, `tests/test_render_doc.c`, `tests/test_tab.c`, `tests/test_text_case.c`, `tests/test_text_shape.c`, `tests/test_webfont_load.c`
- `verbatim` (function) `include/css.h:107` `* the quoted row strings verbatim (flex_layout parses them);`
- `css_line_height_px` (function) `include/css.h:123` `static inline double css_line_height_px(int line_scale, double font_px)` -- A line-height that is an absolute <length> (px, pt, rem, ...) is NOT a multiple of the font-size (CSS 2.1 10.8.1)...
- `POINTER` (function) `include/css.h:262` `* POINTER (shows the hand cursor already used for links) from every other value * (shows the default arrow);`
- `interp_color_scheme` (function) `include/css.h:414` `int interp_color_scheme(const char *v);` -- /* content-visibility.
- `container` (function) `include/css.h:752` `* container (Display 3 section 2);`
- `family` (function) `include/css.h:813` `* LOCAL family (spec/text_shape.md section 7);`
- `translate` (function) `include/css.h:993` `* translate()/translateX()/translateY();`
- `scaleY` (function) `include/css.h:994` `* scaleY() as a PERCENT of identity (100 = scale(1) * convention);`
- `declared` (function) `include/css.h:998` `* function was not declared (identity: 0 offset / 100% scale / 0deg). * Percentage translate arguments are not...`
- `slots` (function) `include/css.h:1007` `* parse time into ALL seven slots (singular matrices fail closed);`
- `parent` (function) `include/css.h:1100` `* parent (the root) leaves the initial values. */ void css_inherit_from(css_style *st, const css_style *parent);`
- `css_sheet_uses_counters` (function) `include/css.h:1145` `int css_sheet_uses_counters(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_viewport_h` (function) `include/css.h:1148` `double css_sheet_viewport_h(const css_sheet *sheet);` -- 1 when any rule of the sheet declares counter-reset / counter-increment. page_view * runs its document-order counter...
- `css_sheet_uses_containers` (function) `include/css.h:1152` `int css_sheet_uses_containers(const css_sheet *sheet);` -- 1 when the sheet holds any rule gated by an @container condition: only then does * the engine need to track query...
- `palette` (function) `include/css.h:1169` `* so an inactive theme * palette (a dark palette in a light render) can never clobber the active one. *...`
- `them` (function) `include/css.h:1224` `* all of them (CSS Cascade 5 section 6.2). Page text must pass through css_defang_origin first. */ #define...`
- `css_free` (function) `include/css.h:1232` `void css_free(css_sheet *s);` -- Replaces every U+FFFF in s[0,n) (UTF-8 EF BF BF) by U+FFFD in place, so hostile text can never * spell...
- `order` (function) `include/css.h:1235` `* cascade order (specificity, then document order), then the element's own * inline_style (which wins)....`
- `css_prev_element` (function) `include/css.h:1330` `static inline const css_element *css_prev_element(const css_element *e)` -- Loads `prev` when a selector asks for it (css_prev_element); NULL = prev is already final. * May cache into the...
- `css_custom_value` (function) `include/css.h:1341` `int css_custom_value(const css_sheet *sheet, const struct cvr_chain *vars, const char *name, char *out, size_t cap);` -- As css_resolve, but matches descendant (`A B`) and child (`A > B`) combinators against el's ancestor chain. el ==...
- `inherited_px` (function) `include/css.h:1368` `* whose PARENT computes to inherited_px (<= 0 = unknown -> the CSS initial). * * Exported because the caller that...`
- `css_ua_heading_em` (function) `include/css.h:1380` `double css_ua_heading_em(int level);` -- The user-agent sheet's font-size of <h1>..<h6> as a multiple of the parent's (HTML Rendering 15.3.6: 2em, 1.5em...
- `name` (function) `include/css.h:1385` `* name (NULL = not a heading). */ double css_computed_font_size_for_tag(const css_style *o, double inherited_px...`
- `css_font_face_count` (function) `include/css.h:1395` `size_t css_font_face_count(const css_sheet *sheet);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_font_face_at` (function) `include/css.h:1396` `int css_font_face_at(const css_sheet *sheet, size_t i, char *family, size_t fam_cap, char *src_url, size_t url_cap);`
- `css_keyframes` (function) `include/css.h:1401` `const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_motion_vals` (function) `include/css.h:1403` `void css_motion_vals(const css_style *s, cmo_vals *out);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_motion_x` (function) `include/css.h:1405` `void css_motion_x(const css_style *s, int32_t out[CMO_NX]);` -- Web font access: returns the number of @font-face declarations parsed into the sheet, and copies the i-th...
- `css_sheet_state_hit` (function) `include/css.h:1410` `int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const struct css_element *el);` -- True when a compound of some selector asks for one of the CSEL_STATE_* bits (also inside :not() and the like) and...
- `one` (function) `include/css.h:1413` `* one (spec/css_bg_layers.md). */ void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N]);`

## include/css_atrule.h
Imported by: `src/css_atrule.c`, `src/css_internal.h`, `tests/test_css_atrule.c`
- `car_supports` (function) `include/css_atrule.h:30` `int car_supports(const char *s, size_t a, size_t b, const car_ops *ops);` -- The questions @supports asks the caller's own engine. prop is lowercased and * both strings are trimmed and...
- `car_layer_rank` (function) `include/css_atrule.h:41` `int car_layer_rank(car_layers *L, const char *name, size_t len);` -- Rank (1..CAR_MAX_LAYERS) of the layer whose full dotted name is name[0,len), registering it on first sight. len == 0...
- `car_effective_spec` (function) `include/css_atrule.h:45` `int car_effective_spec(int spec, int layer, int important);` -- Folds layer rank and specificity into one comparable value (layer first). layer * 0 = unlayered.


Next: [API_p10.md](API_p10.md)
