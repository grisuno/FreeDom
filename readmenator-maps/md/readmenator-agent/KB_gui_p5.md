# Subsystem: gui (page 5 of 5)
Previous: [KB_gui_p4.md](KB_gui_p4.md)

## gui/bui_text.c
- Doc: rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices...
- Layer: utility
- Language: c
- Symbols:
  - `rc_float_bottom` (function, line 12) `static double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 21) `void rc_float_clear(rc_state *s)`
  - `rc_float_refresh` (function, line 34) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 80) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 99) `double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 107) `void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 127) `rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 140) `rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 155) `rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 167) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 189) `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...`
  - `sites` (function, line 202) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 211) `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
  - `set_rgb_alpha` (function, line 218) `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 227) `size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 260) `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 278) `int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 285) `double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `styled_draw` (function, line 307) `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 330) `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
  - `block_margins` (function, line 358) `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...`
  - `area` (function, line 393) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 448) `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 477) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `flush_line` (function, line 525) `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 596) `double open_line_height(const rc_state *s, const ui_theme *th)`
  - `open_line` (function, line 611) `void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 630) `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
  - `flow_smallcaps_word` (function, line 697) `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...`
  - `HarfBuzz` (function, line 178) `* descriptor via HarfBuzz (text_shape);`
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

## gui/bui_window.h
- Doc: ui_input_state: Live editable state for one form text control, aliasing a block of the current...
- Layer: utility
- Language: h
- Symbols:
  - `ui_input_state` (struct, line 194)
  - `ui_image` (struct, line 221)
  - `ui_bg_image` (struct, line 235)
  - `page_live` (struct, line 258)
  - `tab_ctx` (struct, line 303)
  - `browser_window` (struct, line 329)
  - `sub_defer_item` (struct, line 485)
  - `win_act` (struct, line 612)
  - `fip_hit` (struct, line 732)
  - `tab_page` (struct, line 744)
  - `repl_edges` (struct, line 776)
  - `gui_sub_prep` (struct, line 785)
  - `gui_net_ctx` (struct, line 797)
  - `fetch_prep` (struct, line 808)
  - `gui_load` (struct, line 817)
  - `fetch_job` (struct, line 819)
  - `gui_load` (struct, line 871)
  - `ui_hot` (type_alias, line 186) `typedef int ui_hot;`
  - `bs` (type_alias, line 302) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 731) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 741) `typedef struct freebug_window freebug_window;`
  - `pl` (type_alias, line 776) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 784) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 808) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 818) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 871) `typedef struct gui_load { pgl_load l;`
  - `fields` (function, line 250) `* fields (so the 200+ render/event call sites stay unchanged);`
  - `landed` (function, line 445) `* yet when the document landed (spec/anchor.md);`
  - `delay` (function, line 462) `* timer delay (tab_page.next_timer_ms);`
  - `main` (function, line 640) `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
  - `FREEDOM_BUI_WINDOW_H` (macro, line 7) `#define FREEDOM_BUI_WINDOW_H`
  - `UI_TOOLBAR_H` (macro, line 118) `#define UI_TOOLBAR_H`
  - `UI_MARGIN` (macro, line 119) `#define UI_MARGIN`
  - `UI_BTN_LEFT` (macro, line 120) `#define UI_BTN_LEFT`
  - `UI_BTN_MIDDLE` (macro, line 121) `#define UI_BTN_MIDDLE`
  - `UI_LIST_INDENT` (macro, line 125) `#define UI_LIST_INDENT`
  - `UI_SCROLLBAR_W` (macro, line 130) `#define UI_SCROLLBAR_W`
  - `UI_SCROLLBAR_MIN` (macro, line 131) `#define UI_SCROLLBAR_MIN`
  - `UI_SCROLLBAR_PAD` (macro, line 132) `#define UI_SCROLLBAR_PAD`
  - `UI_RESIZE_MARGIN` (macro, line 136) `#define UI_RESIZE_MARGIN`
  - `UI_CURSOR_SIZE` (macro, line 139) `#define UI_CURSOR_SIZE`
  - `UI_TOAST_PAD` (macro, line 140) `#define UI_TOAST_PAD`
  - `OMNI_MAX_SUGG` (macro, line 141) `#define OMNI_MAX_SUGG`
  - `UI_OMNI_ROW_H` (macro, line 142) `#define UI_OMNI_ROW_H`
  - `UI_TWO_PI` (macro, line 143) `#define UI_TWO_PI`
  - `UI_PLACEHOLDER_OPACITY` (macro, line 147) `#define UI_PLACEHOLDER_OPACITY`
  - `UI_FIELD_PAD_X` (macro, line 148) `#define UI_FIELD_PAD_X`
  - `UI_FIELD_PAD_Y` (macro, line 149) `#define UI_FIELD_PAD_Y`
  - `UI_SELECT_PAD_L` (macro, line 150) `#define UI_SELECT_PAD_L`
  - `UI_SELECT_ARROW_W` (macro, line 151) `#define UI_SELECT_ARROW_W`
  - `UI_INPUT_PAD` (macro, line 152) `#define UI_INPUT_PAD`
  - `UI_CONTROL_FONT` (macro, line 155) `#define UI_CONTROL_FONT`
  - `UI_INPUT_MEASURE_W` (macro, line 161) `#define UI_INPUT_MEASURE_W`
  - `UI_INPUT_WIDTH` (macro, line 162) `#define UI_INPUT_WIDTH`
  - `UI_BUTTON_HPAD` (macro, line 163) `#define UI_BUTTON_HPAD`
  - `UI_FORM_FIELDS_MAX` (macro, line 164) `#define UI_FORM_FIELDS_MAX`
  - `UI_UNDERLINE_OFFSET` (macro, line 169) `#define UI_UNDERLINE_OFFSET`
  - `UI_UNDERLINE_THICK` (macro, line 170) `#define UI_UNDERLINE_THICK`
  - `UI_STRIKE_OFFSET` (macro, line 171) `#define UI_STRIKE_OFFSET`
  - `UI_OVERLINE_OFFSET` (macro, line 172) `#define UI_OVERLINE_OFFSET`
  - `UI_SLICE_MAX` (macro, line 176) `#define UI_SLICE_MAX`
  - `AA_QUEUE_MAX` (macro, line 180) `#define AA_QUEUE_MAX`
  - `UI_HOT_NONE` (macro, line 187) `#define UI_HOT_NONE`
  - `UI_HOT_PART` (macro, line 188) `#define UI_HOT_PART(h)`
  - `UI_HOT_TAB` (macro, line 189) `#define UI_HOT_TAB(h)`
  - `UI_IMAGE_MAX_BODY` (macro, line 202) `#define UI_IMAGE_MAX_BODY`
  - `UI_MAX_TABS` (macro, line 246) `#define UI_MAX_TABS`
  - `UI_READER_COLUMN_W` (macro, line 753) `#define UI_READER_COLUMN_W`
  - `JS_NAV_MAX` (macro, line 866) `#define JS_NAV_MAX`
  - `HIST_STEP_DEPTH_MAX` (macro, line 868) `#define HIST_STEP_DEPTH_MAX`
- Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/block_flow.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/compositor.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/interp.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/link_nav.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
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

