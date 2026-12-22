# Subsystem: gui (page 7 of 7)
Previous: [KB_gui_p6.md](KB_gui_p6.md)

## gui/bui_window.h
- Doc: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc...
- Layer: utility
- Language: h
- Symbols:
  - `field_box` (struct, line 220)
  - `ui_input_state` (struct, line 222)
  - `ui_image` (struct, line 260)
  - `ui_bg_image` (struct, line 275)
  - `page_live` (struct, line 298)
  - `tab_ctx` (struct, line 346)
  - `browser_window` (struct, line 375)
  - `sub_defer_item` (struct, line 560)
  - `win_act` (struct, line 692)
  - `fip_hit` (struct, line 808)
  - `tab_page` (struct, line 820)
  - `repl_edges` (struct, line 852)
  - `gui_sub_prep` (struct, line 861)
  - `gui_net_ctx` (struct, line 882)
  - `fetch_prep` (struct, line 896)
  - `gui_load` (struct, line 905)
  - `fetch_job` (struct, line 907)
  - `gui_load` (struct, line 967)
  - `ui_hot` (type_alias, line 211) `typedef int ui_hot;`
  - `asc` (type_alias, line 220) `typedef struct field_box { double x, y, w, h, lh, asc;`
  - `bs` (type_alias, line 345) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 807) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 817) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 852) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 860) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 896) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 906) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 967) `typedef struct gui_load { pgl_load l;`
  - `painter` (function, line 128) `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...`
  - `fields` (function, line 290) `* fields (so the 200+ render/event call sites stay unchanged);`
  - `landed` (function, line 512) `* yet when the document landed (spec/anchor.md);`
  - `delay` (function, line 529) `* timer delay (tab_page.next_timer_ms);`
  - `main` (function, line 720) `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
  - `FREEDOM_BUI_WINDOW_H` (macro, line 7) `#define FREEDOM_BUI_WINDOW_H`
  - `UI_TOOLBAR_H` (macro, line 129) `#define UI_TOOLBAR_H`
  - `UI_MARGIN` (macro, line 130) `#define UI_MARGIN`
  - `UI_BTN_LEFT` (macro, line 131) `#define UI_BTN_LEFT`
  - `UI_BTN_MIDDLE` (macro, line 132) `#define UI_BTN_MIDDLE`
  - `UI_ACTIVATION_MS` (macro, line 133) `#define UI_ACTIVATION_MS`
  - `UI_DBLCLICK_MS` (macro, line 134) `#define UI_DBLCLICK_MS`
  - `UI_BTN_RIGHT` (macro, line 135) `#define UI_BTN_RIGHT`
  - `UI_LIST_INDENT` (macro, line 139) `#define UI_LIST_INDENT`
  - `UI_SCROLLBAR_W` (macro, line 144) `#define UI_SCROLLBAR_W`
  - `UI_SCROLLBAR_MIN` (macro, line 145) `#define UI_SCROLLBAR_MIN`
  - `UI_ISCROLL_W` (macro, line 146) `#define UI_ISCROLL_W`
  - `UI_SCROLLBAR_PAD` (macro, line 147) `#define UI_SCROLLBAR_PAD`
  - `UI_RESIZE_MARGIN` (macro, line 151) `#define UI_RESIZE_MARGIN`
  - `UI_CURSOR_SIZE` (macro, line 154) `#define UI_CURSOR_SIZE`
  - `UI_TOAST_PAD` (macro, line 155) `#define UI_TOAST_PAD`
  - `OMNI_MAX_SUGG` (macro, line 156) `#define OMNI_MAX_SUGG`
  - `UI_OMNI_ROW_H` (macro, line 157) `#define UI_OMNI_ROW_H`
  - `UI_TWO_PI` (macro, line 158) `#define UI_TWO_PI`
  - `UI_PLACEHOLDER_OPACITY` (macro, line 162) `#define UI_PLACEHOLDER_OPACITY`
  - `UI_FIELD_COLS` (macro, line 165) `#define UI_FIELD_COLS`
  - `UI_FIELD_AVG_ADVANCE` (macro, line 166) `#define UI_FIELD_AVG_ADVANCE`
  - `UI_FIELD_AVG_SERIF` (macro, line 167) `#define UI_FIELD_AVG_SERIF`
  - `UI_AREA_ROWS` (macro, line 168) `#define UI_AREA_ROWS`
  - `UI_AREA_SCROLL_W` (macro, line 169) `#define UI_AREA_SCROLL_W`
  - `UI_COLOR_H` (macro, line 170) `#define UI_COLOR_H`
  - `UI_TICK_SIZE` (macro, line 171) `#define UI_TICK_SIZE`
  - `UI_FIELD_RADIUS` (macro, line 172) `#define UI_FIELD_RADIUS`
  - `UI_SELECT_PAD_L` (macro, line 173) `#define UI_SELECT_PAD_L`
  - `UI_SELECT_ARROW_W` (macro, line 174) `#define UI_SELECT_ARROW_W`
  - `UI_SELECT_BOX_ARROW_W` (macro, line 175) `#define UI_SELECT_BOX_ARROW_W`
  - `UI_SELECT_CHEVRON_W` (macro, line 176) `#define UI_SELECT_CHEVRON_W`
  - `UI_INPUT_PAD` (macro, line 177) `#define UI_INPUT_PAD`
  - `UI_CONTROL_FONT` (macro, line 180) `#define UI_CONTROL_FONT`
  - `UI_INPUT_MEASURE_W` (macro, line 186) `#define UI_INPUT_MEASURE_W`
  - `UI_INPUT_WIDTH` (macro, line 187) `#define UI_INPUT_WIDTH`
  - `UI_BUTTON_HPAD` (macro, line 188) `#define UI_BUTTON_HPAD`
  - `UI_FORM_FIELDS_MAX` (macro, line 189) `#define UI_FORM_FIELDS_MAX`
  - `UI_UNDERLINE_OFFSET` (macro, line 194) `#define UI_UNDERLINE_OFFSET`
  - `UI_UNDERLINE_THICK` (macro, line 195) `#define UI_UNDERLINE_THICK`
  - `UI_STRIKE_OFFSET` (macro, line 196) `#define UI_STRIKE_OFFSET`
  - `UI_OVERLINE_OFFSET` (macro, line 197) `#define UI_OVERLINE_OFFSET`
  - `UI_SLICE_MAX` (macro, line 201) `#define UI_SLICE_MAX`
  - `AA_QUEUE_MAX` (macro, line 205) `#define AA_QUEUE_MAX`
  - `UI_HOT_NONE` (macro, line 212) `#define UI_HOT_NONE`
  - `UI_HOT_PART` (macro, line 213) `#define UI_HOT_PART(h)`
  - `UI_HOT_TAB` (macro, line 214) `#define UI_HOT_TAB(h)`
  - `UI_IMAGE_MAX_BODY` (macro, line 241) `#define UI_IMAGE_MAX_BODY`
  - `UI_MAX_TABS` (macro, line 286) `#define UI_MAX_TABS`
  - `UI_READER_COLUMN_W` (macro, line 829) `#define UI_READER_COLUMN_W`
  - `JS_NAV_MAX` (macro, line 962) `#define JS_NAV_MAX`
  - `HIST_STEP_DEPTH_MAX` (macro, line 964) `#define HIST_STEP_DEPTH_MAX`
- Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_inject.h`, `include/ext_install.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/inner_scroll.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/line_break.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/select_menu.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
- Imported by: `gui/bui_layout.h`

## gui/bui_xform.c
- Doc: bui_skew_tan: transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the...
- Layer: utility
- Language: c
- Symbols:
  - `box_is_transformed` (function, line 13) `int box_is_transformed(const pv_box_def *d)`
  - `bui_skew_tan` (function, line 34) `static double bui_skew_tan(int deg)`
  - `box_transform_matrix` (function, line 41) `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
  - `flow_matrix` (function, line 168) `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
     ...`
  - `cull_band` (function, line 195) `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)`
  - `flow_span_shown` (function, line 211) `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
 ...`
  - `positioned_matrix` (function, line 223) `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...`
  - `positioned_unproject` (function, line 243) `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...`
  - `frag_matrix` (function, line 256) `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
 ...`
  - `flow_unproject` (function, line 269) `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
  ...`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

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

