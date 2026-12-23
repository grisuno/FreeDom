# Symbols (page 6 of 34)
Previous: [SYMBOLS_p5.md](SYMBOLS_p5.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `rc_clear_before` | function | `gui/bui_text.c:57` | `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...` |
| `rc_float_band` | function | `gui/bui_text.c:68` | `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,         ...` |
| `rc_float_bottom` | function | `gui/bui_text.c:12` | `double rc_float_bottom(const rc_state *s)` |
| `rc_float_clear` | function | `gui/bui_text.c:21` | `void rc_float_clear(rc_state *s)` |
| `rc_float_clear_side` | function | `gui/bui_text.c:31` | `int rc_float_clear_side(rc_state *s, int clear, double margin)` |
| `rc_float_fit_line` | function | `gui/bui_text.c:122` | `static void rc_float_fit_line(rc_state *s, double line_h)` |
| `rc_float_next` | function | `gui/bui_text.c:81` | `double rc_float_next(const rc_state *s, double y)` |
| `rc_float_refresh` | function | `gui/bui_text.c:93` | `static void rc_float_refresh(rc_state *s, double line_h)` |
| `rc_free` | function | `gui/bui_text.c:145` | `void rc_free(rc_layout *L)` |
| `set_rgb_alpha` | function | `gui/bui_text.c:265` | `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)` |
| `sites` | function | `gui/bui_text.c:249` | `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */     if (wfh != 0u ...` |
| `slice_box_side` | function | `gui/bui_text.c:438` | `static void slice_box_side(rc_box *bx, int right)` |
| `styled_advance` | function | `gui/bui_text.c:332` | `double styled_advance(cairo_t *cr, const rc_frag *f)` |
| `styled_draw` | function | `gui/bui_text.c:354` | `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)` |
| `utf8_clen` | function | `gui/bui_text.c:274` | `size_t utf8_clen(const char *s, size_t n)` |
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
| `ask_wait` | function | `gui/bui_webreq.c:57` | `static unsigned ask_wait(void)` |
| `describe` | function | `gui/bui_webreq.c:38` | `static wr_request describe(ext_req *q, int status)` |
| `ext_gate_set` | function | `gui/bui_webreq.c:19` | `void ext_gate_set(xh_group *g)` |
| `ext_hop` | function | `gui/bui_webreq.c:113` | `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...` |
| `ext_request_ask` | function | `gui/bui_webreq.c:63` | `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)` |
| `ext_request_done` | function | `gui/bui_webreq.c:70` | `void ext_request_done(ext_req *q, int status)` |
| `ext_request_file` | function | `gui/bui_webreq.c:193` | `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...` |
| `ext_request_headers` | function | `gui/bui_webreq.c:76` | `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...` |
| `ext_response_judge` | function | `gui/bui_webreq.c:162` | `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)` |
| `frame_of` | function | `gui/bui_webreq.c:26` | `static int frame_of(const char *url)` |
| `hop_ends` | function | `gui/bui_webreq.c:106` | `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` |
| `refresh` | function | `gui/bui_webreq.c:155` | `static void refresh(char **field, const char *lines, const char *name)` |
| `same_document` | function | `gui/bui_webreq.c:33` | `static int same_document(const char *a, const char *b)` |
| `AA_QUEUE_MAX` | macro | `gui/bui_window.h:207` | `#define AA_QUEUE_MAX` |
| `FREEDOM_BUI_WINDOW_H` | macro | `gui/bui_window.h:7` | `#define FREEDOM_BUI_WINDOW_H` |
| `HIST_STEP_DEPTH_MAX` | macro | `gui/bui_window.h:982` | `#define HIST_STEP_DEPTH_MAX` |
| `JS_NAV_MAX` | macro | `gui/bui_window.h:980` | `#define JS_NAV_MAX` |
| `OMNI_MAX_SUGG` | macro | `gui/bui_window.h:158` | `#define OMNI_MAX_SUGG` |
| `UI_ACTIVATION_MS` | macro | `gui/bui_window.h:135` | `#define UI_ACTIVATION_MS` |
| `UI_AREA_ROWS` | macro | `gui/bui_window.h:170` | `#define UI_AREA_ROWS` |
| `UI_AREA_SCROLL_W` | macro | `gui/bui_window.h:171` | `#define UI_AREA_SCROLL_W` |
| `UI_BTN_LEFT` | macro | `gui/bui_window.h:133` | `#define UI_BTN_LEFT` |
| `UI_BTN_MIDDLE` | macro | `gui/bui_window.h:134` | `#define UI_BTN_MIDDLE` |
| `UI_BTN_RIGHT` | macro | `gui/bui_window.h:137` | `#define UI_BTN_RIGHT` |
| `UI_BUTTON_HPAD` | macro | `gui/bui_window.h:190` | `#define UI_BUTTON_HPAD` |
| `UI_COLOR_H` | macro | `gui/bui_window.h:172` | `#define UI_COLOR_H` |
| `UI_CONTROL_FONT` | macro | `gui/bui_window.h:182` | `#define UI_CONTROL_FONT` |
| `UI_CURSOR_SIZE` | macro | `gui/bui_window.h:156` | `#define UI_CURSOR_SIZE` |
| `UI_DBLCLICK_MS` | macro | `gui/bui_window.h:136` | `#define UI_DBLCLICK_MS` |
| `UI_FADE_MAX` | macro | `gui/bui_window.h:408` | `#define UI_FADE_MAX` |
| `UI_FIELD_AVG_ADVANCE` | macro | `gui/bui_window.h:168` | `#define UI_FIELD_AVG_ADVANCE` |
| `UI_FIELD_AVG_SERIF` | macro | `gui/bui_window.h:169` | `#define UI_FIELD_AVG_SERIF` |
| `UI_FIELD_COLS` | macro | `gui/bui_window.h:167` | `#define UI_FIELD_COLS` |
| `UI_FIELD_RADIUS` | macro | `gui/bui_window.h:174` | `#define UI_FIELD_RADIUS` |
| `UI_FORM_FIELDS_MAX` | macro | `gui/bui_window.h:191` | `#define UI_FORM_FIELDS_MAX` |
| `UI_HOT_NONE` | macro | `gui/bui_window.h:214` | `#define UI_HOT_NONE` |
| `UI_HOT_PART` | macro | `gui/bui_window.h:215` | `#define UI_HOT_PART(h)` |
| `UI_HOT_TAB` | macro | `gui/bui_window.h:216` | `#define UI_HOT_TAB(h)` |
| `UI_IMAGE_MAX_BODY` | macro | `gui/bui_window.h:243` | `#define UI_IMAGE_MAX_BODY` |
| `UI_INPUT_MEASURE_W` | macro | `gui/bui_window.h:188` | `#define UI_INPUT_MEASURE_W` |
| `UI_INPUT_PAD` | macro | `gui/bui_window.h:179` | `#define UI_INPUT_PAD` |
| `UI_INPUT_WIDTH` | macro | `gui/bui_window.h:189` | `#define UI_INPUT_WIDTH` |
| `UI_ISCROLL_W` | macro | `gui/bui_window.h:148` | `#define UI_ISCROLL_W` |
| `UI_LIST_INDENT` | macro | `gui/bui_window.h:141` | `#define UI_LIST_INDENT` |
| `UI_MARGIN` | macro | `gui/bui_window.h:132` | `#define UI_MARGIN` |
| `UI_MAX_TABS` | macro | `gui/bui_window.h:288` | `#define UI_MAX_TABS` |
| `UI_OMNI_ROW_H` | macro | `gui/bui_window.h:159` | `#define UI_OMNI_ROW_H` |
| `UI_OVERLINE_OFFSET` | macro | `gui/bui_window.h:199` | `#define UI_OVERLINE_OFFSET` |
| `UI_PLACEHOLDER_OPACITY` | macro | `gui/bui_window.h:164` | `#define UI_PLACEHOLDER_OPACITY` |
| `UI_READER_COLUMN_W` | macro | `gui/bui_window.h:843` | `#define UI_READER_COLUMN_W` |
| `UI_RESIZE_MARGIN` | macro | `gui/bui_window.h:153` | `#define UI_RESIZE_MARGIN` |
| `UI_SCROLLBAR_MIN` | macro | `gui/bui_window.h:147` | `#define UI_SCROLLBAR_MIN` |
| `UI_SCROLLBAR_PAD` | macro | `gui/bui_window.h:149` | `#define UI_SCROLLBAR_PAD` |
| `UI_SCROLLBAR_W` | macro | `gui/bui_window.h:146` | `#define UI_SCROLLBAR_W` |
| `UI_SELECT_ARROW_W` | macro | `gui/bui_window.h:176` | `#define UI_SELECT_ARROW_W` |
| `UI_SELECT_BOX_ARROW_W` | macro | `gui/bui_window.h:177` | `#define UI_SELECT_BOX_ARROW_W` |
| `UI_SELECT_CHEVRON_W` | macro | `gui/bui_window.h:178` | `#define UI_SELECT_CHEVRON_W` |
| `UI_SELECT_PAD_L` | macro | `gui/bui_window.h:175` | `#define UI_SELECT_PAD_L` |
| `UI_SLICE_MAX` | macro | `gui/bui_window.h:203` | `#define UI_SLICE_MAX` |
| `UI_STRIKE_OFFSET` | macro | `gui/bui_window.h:198` | `#define UI_STRIKE_OFFSET` |
| `UI_TICK_SIZE` | macro | `gui/bui_window.h:173` | `#define UI_TICK_SIZE` |
| `UI_TOAST_PAD` | macro | `gui/bui_window.h:157` | `#define UI_TOAST_PAD` |
| `UI_TOOLBAR_H` | macro | `gui/bui_window.h:131` | `#define UI_TOOLBAR_H` |
| `UI_TWO_PI` | macro | `gui/bui_window.h:160` | `#define UI_TWO_PI` |
| `UI_UNDERLINE_OFFSET` | macro | `gui/bui_window.h:196` | `#define UI_UNDERLINE_OFFSET` |
| `UI_UNDERLINE_THICK` | macro | `gui/bui_window.h:197` | `#define UI_UNDERLINE_THICK` |
| `WIN_NAV_BROWSER` | macro | `gui/bui_window.h:831` | `#define WIN_NAV_BROWSER` |
| `addr` | type_alias | `gui/bui_window.h:819` | `typedef struct fip_hit { uintptr_t addr;` |
| `allowlisted` | type_alias | `gui/bui_window.h:913` | `typedef struct fetch_prep { int allowlisted;` |
| `asc` | type_alias | `gui/bui_window.h:222` | `typedef struct field_box { double x, y, w, h, lh, asc;` |
| `browser_window` | struct | `gui/bui_window.h:377` | `` |
| `bs` | type_alias | `gui/bui_window.h:347` | `typedef struct tab_ctx { browser_state bs;` |
| `delay` | function | `gui/bui_window.h:538` | `* timer delay (tab_page.next_timer_ms);` |
| `fetch_job` | struct | `gui/bui_window.h:924` | `` |
| `fetch_prep` | struct | `gui/bui_window.h:913` | `` |
| `field_box` | struct | `gui/bui_window.h:222` | `` |
| `fields` | function | `gui/bui_window.h:292` | `* fields (so the 200+ render/event call sites stay unchanged);` |
| `fip_hit` | struct | `gui/bui_window.h:820` | `` |
| `freebug_window` | type_alias | `gui/bui_window.h:829` | `typedef struct freebug_window freebug_window;` |
| `gui_load` | struct | `gui/bui_window.h:922` | `` |
| `gui_load` | struct | `gui/bui_window.h:985` | `` |
| `gui_net_ctx` | struct | `gui/bui_window.h:899` | `` |
| `gui_sub_prep` | struct | `gui/bui_window.h:875` | `` |
| `l` | type_alias | `gui/bui_window.h:985` | `typedef struct gui_load { pgl_load l;` |
| `landed` | function | `gui/bui_window.h:521` | `* yet when the document landed (spec/anchor.md);` |
| `ln` | type_alias | `gui/bui_window.h:874` | `typedef struct gui_sub_prep { ln_result ln;` |
| `main` | function | `gui/bui_window.h:732` | `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...` |
| `page_live` | struct | `gui/bui_window.h:300` | `` |
| `painter` | function | `gui/bui_window.h:130` | `* truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */ #define UI_TOOLBAR_H CHL_TOOLBAR_H #define...` |
| `pl` | type_alias | `gui/bui_window.h:866` | `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;` |
| `repl_edges` | struct | `gui/bui_window.h:866` | `` |
| `sub_defer_item` | struct | `gui/bui_window.h:569` | `` |
| `tab_ctx` | struct | `gui/bui_window.h:348` | `` |
| `tab_page` | struct | `gui/bui_window.h:834` | `` |
| `ui_bg_image` | struct | `gui/bui_window.h:277` | `` |
| `ui_hot` | type_alias | `gui/bui_window.h:213` | `typedef int ui_hot;` |
| `ui_image` | struct | `gui/bui_window.h:262` | `` |
| `ui_input_state` | struct | `gui/bui_window.h:224` | `` |
| `win_act` | struct | `gui/bui_window.h:704` | `` |
| `write_fd` | type_alias | `gui/bui_window.h:923` | `typedef struct fetch_job { int write_fd;` |
| `_GNU_SOURCE` | macro | `gui/bui_xform.c:7` | `#define _GNU_SOURCE` |
| `box_is_transformed` | function | `gui/bui_xform.c:13` | `int box_is_transformed(const pv_box_def *d)` |
| `box_transform_matrix` | function | `gui/bui_xform.c:41` | `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,                      ...` |
| `bui_skew_tan` | function | `gui/bui_xform.c:34` | `static double bui_skew_tan(int deg)` |
| `cull_band` | function | `gui/bui_xform.c:195` | `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)` |
| `flow_matrix` | function | `gui/bui_xform.c:168` | `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,      ...` |
| `flow_span_shown` | function | `gui/bui_xform.c:211` | `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,  ...` |
| `flow_unproject` | function | `gui/bui_xform.c:269` | `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,   ...` |
| `frag_matrix` | function | `gui/bui_xform.c:256` | `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,  ...` |
| `positioned_matrix` | function | `gui/bui_xform.c:223` | `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,      ...` |
| `positioned_unproject` | function | `gui/bui_xform.c:243` | `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,   ...` |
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
| `ab_canonical` | function | `include/about_page.h:31` | `const char *ab_canonical(ab_page p);` |
| `ab_page` | enum | `include/about_page.h:14` | `` |
| `ab_query_len` | function | `include/about_page.h:28` | `unsigned long ab_query_len(const char *query);` |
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
| `action` | type_alias | `include/app_menu.h:50` | `typedef struct am_item { am_action action;` |
| `am_action` | enum | `include/app_menu.h:26` | `` |
| `am_count` | function | `include/app_menu.h:68` | `int am_count(void);` |
| `am_hit` | function | `include/app_menu.h:84` | `int am_hit(const am_layout *l, double x, double y, am_part *part);` |
| `am_item` | struct | `include/app_menu.h:51` | `` |
| `am_item_at` | function | `include/app_menu.h:71` | `const am_item *am_item_at(int row);` |
| `am_layout` | struct | `include/app_menu.h:60` | `` |
| `am_part` | enum | `include/app_menu.h:43` | `` |
| `am_rect` | struct | `include/app_menu.h:58` | `` |
| `am_row_of` | function | `include/app_menu.h:74` | `int am_row_of(am_action a);` |
| `am_step` | function | `include/app_menu.h:88` | `int am_step(int row, int dir);` |
| `h` | type_alias | `include/app_menu.h:57` | `typedef struct am_rect { double x, y, w, h;` |
| `height` | function | `include/app_menu.h:77` | `* bounds the panel height (rows compress down to AM_ROW_MIN_H, never beyond the * panel). Non-finite inputs are...` |
| `panel` | type_alias | `include/app_menu.h:59` | `typedef struct am_layout { am_rect panel;` |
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
| `BCL_MAX_SLOTS` | macro | `include/border_collapse.h:19` | `#define BCL_MAX_SLOTS` |
| `BORDER_COLLAPSE_H` | macro | `include/border_collapse.h:7` | `#define BORDER_COLLAPSE_H` |
| `bcl_cell` | struct | `include/border_collapse.h:27` | `` |
| `bcl_resolve` | function | `include/border_collapse.h:38` | `int bcl_resolve(bcl_cell *cells, size_t n, const bcl_side *rows, int nrows, int ncols, const bcl_side table[4]);` |
| `bcl_side` | struct | `include/border_collapse.h:21` | `` |
| `BB_MAX_PIXELS` | macro | `include/box_blur.h:12` | `#define BB_MAX_PIXELS` |
| `FREEDOM_BOX_BLUR_H` | macro | `include/box_blur.h:2` | `#define FREEDOM_BOX_BLUR_H` |
| `alpha` | function | `include/box_blur.h:27` | `* no pixel has alpha (nothing to blur), 1 otherwise. Everything outside rect stays 0 after the blur, * so blurring...` |
| `bb_box_sizes` | function | `include/box_blur.h:16` | `int bb_box_sizes(double sigma, int sizes[3]);` |
| `wider` | function | `include/box_blur.h:21` | `* BB_BOX_MAX px or wider (buffer untouched). One scratch copy of w x h bytes. */ int bb_blur_a8(unsigned char *buf...` |
| `FREEDOM_BOX_HIT_H` | macro | `include/box_hit.h:2` | `#define FREEDOM_BOX_HIT_H` |
| `bh_pick_rect` | function | `include/box_hit.h:36` | `const bh_rect *bh_pick_rect(const bh_rect *r, size_t n, double px, double py, const int *parent, size_t nparent);` |
| `bh_rect` | struct | `include/box_hit.h:17` | `` |
| `h` | type_alias | `include/box_hit.h:16` | `typedef struct bh_rect { double x, y, w, h;` |
| `BX_TAG_NAME_MAX` | macro | `include/box_style.h:33` | `#define BX_TAG_NAME_MAX` |
| `BX_TROLE_NONE` | function | `include/box_style.h:144` | `* BX_TROLE_NONE (an unrecognised element joins no table -- fail closed). */ bx_table_role bx_table_role_of(const...` |
| `FREEDOM_BOX_STYLE_H` | macro | `include/box_style.h:2` | `#define FREEDOM_BOX_STYLE_H` |
| `block` | function | `include/box_style.h:227` | `* indefinite containing block (cb_h < 0) the value behaves as auto: -1. * Without a percentage it is px_val...` |
| `box` | function | `include/box_style.h:115` | `* in_list nonzero when the block sits inside a list item: it then takes * the <li> box (zero margin), keeping items...` |
| `bx_background_layer` | function | `include/box_style.h:338` | `int bx_background_layer(const bx_bg_layer *in, double *out_w, double *out_h, double *out_x, double *out_y);` |
| `bx_bg_layer` | struct | `include/box_style.h:328` | `` |
| `bx_border_box_h` | function | `include/box_style.h:221` | `double bx_border_box_h(double declared_h, int border_box, double pad_t, double pad_b, double bord_t, double bord_b);` |
| `bx_border_span` | function | `include/box_style.h:293` | `double bx_border_span(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_box` | struct | `include/box_style.h:50` | `` |
| `bx_content_cap` | function | `include/box_style.h:282` | `double bx_content_cap(double width_cap, int border_box, double pad_l, double pad_r, double bord_l, double bord_r);` |
| `bx_definite_content_h` | function | `include/box_style.h:242` | `double bx_definite_content_h(double h, double min_h, double max_h, int border_box, double v_edges);` |
| `bx_display` | enum | `include/box_style.h:35` | `` |
| `bx_display_name` | function | `include/box_style.h:156` | `const char *bx_display_name(bx_display d);` |
| `bx_edges` | struct | `include/box_style.h:46` | `` |
| `bx_flex_max_clamp` | function | `include/box_style.h:299` | `double bx_flex_max_clamp(double outer_basis, double mw_cap, int border_box, double pad_bord_h, double margin_h);` |
| `bx_flex_min_clamp` | function | `include/box_style.h:305` | `double bx_flex_min_clamp(double outer_basis, double min_w, int border_box, double pad_bord_h, double margin_h);` |
| `bx_hplace` | struct | `include/box_style.h:63` | `` |
| `bx_line_height_px` | function | `include/box_style.h:240` | `double bx_line_height_px(int line_scale, double font_px);` |
| `bx_lp_px` | function | `include/box_style.h:268` | `double bx_lp_px(int px_val, int pct_pm, double basis);` |
| `bx_rel_shift` | function | `include/box_style.h:274` | `double bx_rel_shift(int start_px, int start_pct, int end_px, int end_pct, double basis);` |
| `bx_replaced_box` | function | `include/box_style.h:207` | `int bx_replaced_box(int w_px, int w_pct, int aspect_num, int aspect_den, double avail_w, double *out_w, double *out_h);` |
| `bx_status` | enum | `include/box_style.h:56` | `` |
| `bx_table_role` | enum | `include/box_style.h:127` | `` |
| `bx_ua_tag` | enum | `include/box_style.h:84` | `` |
| `bx_width_cap` | function | `include/box_style.h:183` | `double bx_width_cap(int w_px, int w_pct, double avail_w);` |
| `bx_width_cap2` | function | `include/box_style.h:188` | `double bx_width_cap2(int w_px, int w_pct, int mw_px, int mw_pct, double avail_w);` |
| `display` | type_alias | `include/box_style.h:49` | `typedef struct bx_box { bx_display display;` |
| `left` | type_alias | `include/box_style.h:46` | `typedef struct bx_edges { double top, right, bottom, left;` |
| `nat_h` | type_alias | `include/box_style.h:328` | `typedef struct bx_bg_layer { double nat_w, nat_h;` |
| `page` | function | `include/box_style.h:246` | `* instead of letting it extend the page (CSS 2.1 section 10.7 + 11.1.1). That * is the case unless BOTH overflow...` |
| `x_off` | type_alias | `include/box_style.h:63` | `typedef struct bx_hplace { double x_off;` |
| `BT_ALIGN_CENTER` | macro | `include/box_tree.h:59` | `#define BT_ALIGN_CENTER` |
| `BT_ALIGN_END` | macro | `include/box_tree.h:60` | `#define BT_ALIGN_END` |
| `BT_ALIGN_START` | macro | `include/box_tree.h:58` | `#define BT_ALIGN_START` |
| `BT_ALIGN_STRETCH` | macro | `include/box_tree.h:61` | `#define BT_ALIGN_STRETCH` |
| `BT_MAUTO_LEFT` | macro | `include/box_tree.h:64` | `#define BT_MAUTO_LEFT` |
| `BT_MAUTO_RIGHT` | macro | `include/box_tree.h:65` | `#define BT_MAUTO_RIGHT` |
| `BT_MAX_CHILDREN` | macro | `include/box_tree.h:36` | `#define BT_MAX_CHILDREN` |
| `BT_MAX_DEPTH` | macro | `include/box_tree.h:35` | `#define BT_MAX_DEPTH` |
| `BT_MAX_POSITIONED` | macro | `include/box_tree.h:42` | `#define BT_MAX_POSITIONED` |
| `BT_POS_ABSOLUTE` | macro | `include/box_tree.h:49` | `#define BT_POS_ABSOLUTE` |
| `BT_POS_FIXED` | macro | `include/box_tree.h:50` | `#define BT_POS_FIXED` |
| `BT_POS_RELATIVE` | macro | `include/box_tree.h:48` | `#define BT_POS_RELATIVE` |
| `BT_POS_STATIC` | macro | `include/box_tree.h:47` | `#define BT_POS_STATIC` |
| `BT_POS_STICKY` | macro | `include/box_tree.h:51` | `#define BT_POS_STICKY` |
| `FREEDOM_BOX_TREE_H` | macro | `include/box_tree.h:2` | `#define FREEDOM_BOX_TREE_H` |
| `bottom` | function | `include/box_tree.h:243` | `* bottom with auto top still anchors bottom (R8). * `placed` (may be NULL) marks which boxes have an in-flow rect in...` |
| `box_index` | type_alias | `include/box_tree.h:167` | `typedef struct bt_positioned { size_t box_index;` |
| `bt_abs_auto_shift` | function | `include/box_tree.h:223` | `double bt_abs_auto_shift(double avail, double size, int horizontal);` |
| `bt_box_hidden` | function | `include/box_tree.h:267` | `int bt_box_hidden(const pv_box_def *boxes, size_t nbox, size_t bid);` |
| `bt_containing_block` | function | `include/box_tree.h:314` | `void bt_containing_block(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y...` |
| `bt_defer_roots` | function | `include/box_tree.h:338` | `size_t bt_defer_roots(const pv_box_def *boxes, size_t nbox, const bt_positioned *pos, size_t npos, const char...` |
| `bt_fades` | function | `include/box_tree.h:344` | `int bt_fades(const pv_box_def *boxes, size_t nbox, size_t i);` |
| `bt_fixed_pinned` | function | `include/box_tree.h:300` | `int bt_fixed_pinned(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_in_subtree` | function | `include/box_tree.h:273` | `int bt_in_subtree(const pv_box_def *boxes, size_t nbox, size_t root, size_t bid);` |
| `bt_node` | struct | `include/box_tree.h:74` | `` |
| `bt_oof_anchor` | function | `include/box_tree.h:287` | `int bt_oof_anchor(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_oof_root` | function | `include/box_tree.h:288` | `int bt_oof_root(const pv_box_def *boxes, size_t nbox, int bid);` |
| `bt_position_of` | function | `include/box_tree.h:228` | `int bt_position_of(const pv_box_def *boxes, size_t nbox, size_t i, const double *box_x, const double *box_y, const...` |
| `bt_positioned` | struct | `include/box_tree.h:167` | `` |
| `bt_size` | struct | `include/box_tree.h:68` | `` |
| `bt_status` | enum | `include/box_tree.h:174` | `` |
| `closed` | function | `include/box_tree.h:34` | `* fails closed (BT_ERR_RANGE) instead of overflowing the stack. */ #define BT_MAX_DEPTH 64u #define BT_MAX_CHILDREN...` |
| `display` | type_alias | `include/box_tree.h:73` | `typedef struct bt_node { bx_display display;` |
| `flow` | function | `include/box_tree.h:236` | `* position is where the box would have started in flow (CSS 2.2 §10.3.7/§10.6.4);` |
| `insets` | function | `include/box_tree.h:304` | `* minus the two insets (px half + per-mille half of cb), an auto/unset inset * counting 0, never below 0. *both (may...` |
| `line` | function | `include/box_tree.h:133` | `* its line (already resolved from align-self / the * container's align-items by the caller). */ /* this node as a...` |
| `node` | function | `include/box_tree.h:183` | `* node (x/y parent-relative, w/h border-box). display:none nodes get a zero rect and * take no space. The caller...` |
| `one` | function | `include/box_tree.h:112` | `* of forcing them all onto one (flex-wrap);` |
| `placed` | function | `include/box_tree.h:250` | `* box counts as placed (legacy behaviour). * bt_resolve_positioning delegates with NULL arrays (legacy behaviour)....` |
| `set` | type_alias | `include/box_tree.h:68` | `typedef struct bt_size { int set;` |
| `BROWSER_CLOSED_MAX` | macro | `include/browser.h:189` | `#define BROWSER_CLOSED_MAX` |
| `BROWSER_STATUS_DURATION_MS` | macro | `include/browser.h:25` | `#define BROWSER_STATUS_DURATION_MS` |
| `BROWSER_STATUS_MAX` | macro | `include/browser.h:24` | `#define BROWSER_STATUS_MAX` |
| `BROWSER_URL_MAX` | macro | `include/browser.h:21` | `#define BROWSER_URL_MAX` |
| `FREEDOM_BROWSER_H` | macro | `include/browser.h:2` | `#define FREEDOM_BROWSER_H` |
| `browser_abort_pending` | function | `include/browser.h:112` | `int browser_abort_pending(browser_state *bs);` |
| `browser_can_back` | function | `include/browser.h:130` | `int browser_can_back(const browser_state *bs);` |
| `browser_can_forward` | function | `include/browser.h:131` | `int browser_can_forward(const browser_state *bs);` |
| `browser_closed` | struct | `include/browser.h:190` | `` |
| `browser_closed_pop` | function | `include/browser.h:201` | `int browser_closed_pop(browser_closed *c, char *out, size_t cap);` |
| `browser_commit_pending` | function | `include/browser.h:111` | `void browser_commit_pending(browser_state *bs);` |
| `browser_current_url` | function | `include/browser.h:132` | `const char *browser_current_url(const browser_state *bs);` |
| `browser_doc_index` | function | `include/browser.h:120` | `int browser_doc_index(const browser_state *bs);` |
| `browser_entry_doc` | function | `include/browser.h:116` | `int browser_entry_doc(const browser_state *bs, size_t pos);` |
| `browser_entry_scroll` | function | `include/browser.h:127` | `double browser_entry_scroll(const browser_state *bs);` |
| `browser_free` | function | `include/browser.h:80` | `void browser_free(browser_state *bs);` |
| `browser_has_pending` | function | `include/browser.h:113` | `int browser_has_pending(const browser_state *bs);` |
| `browser_is_exception` | function | `include/browser.h:135` | `int browser_is_exception(const browser_state *bs, const char *host);` |
| `browser_set_entry_scroll` | function | `include/browser.h:126` | `void browser_set_entry_scroll(browser_state *bs, double scroll);` |
| `browser_set_page` | function | `include/browser.h:85` | `* browser_set_page() with the result. */ browser_status browser_navigate(browser_state *bs, const char *url);` |
| `browser_state` | struct | `include/browser.h:27` | `` |
| `browser_status` | enum | `include/browser.h:65` | `` |
| `browser_status_text` | function | `include/browser.h:186` | `const char *browser_status_text(const browser_state *bs, uint64_t now_ms);` |
| `browser_url_bar_delete_selection` | function | `include/browser.h:171` | `int browser_url_bar_delete_selection(browser_state *bs);` |
| `browser_url_bar_selection` | function | `include/browser.h:167` | `int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);` |
| `copied` | function | `include/browser.h:179` | `* copied (truncated to fit) and shown until now_ms reaches the expiry * (now_ms + BROWSER_STATUS_DURATION_MS). A...` |
| `one` | function | `include/browser.h:108` | `* A navigate while pending first aborts the pending one (the new one replaces it);` |
| `state` | function | `include/browser.h:76` | `* state (frees old history and page buffers). */ browser_status browser_init(browser_state *bs);` |
| `FREEDOM_CACHED_FETCH_H` | macro | `include/cached_fetch.h:2` | `#define FREEDOM_CACHED_FETCH_H` |
| `cf_attach_redirect_memory` | function | `include/cached_fetch.h:38` | `void cf_attach_redirect_memory(hc_store *store);` |
| `cf_set_store` | function | `include/cached_fetch.h:30` | `void cf_set_store(hc_store *store);` |
| `cf_store` | function | `include/cached_fetch.h:31` | `hc_store *cf_store(void);` |
| `C2D_MAX_CLIPS` | macro | `include/canvas2d.h:33` | `#define C2D_MAX_CLIPS` |
| `C2D_MAX_CLIP_DATA` | macro | `include/canvas2d.h:34` | `#define C2D_MAX_CLIP_DATA` |
| `C2D_MAX_DASH` | macro | `include/canvas2d.h:25` | `#define C2D_MAX_DASH` |
| `C2D_MAX_DASH_SEGMENTS` | macro | `include/canvas2d.h:30` | `#define C2D_MAX_DASH_SEGMENTS` |
| `C2D_MAX_PIXELS` | macro | `include/canvas2d.h:22` | `#define C2D_MAX_PIXELS` |
| `C2D_MAX_SCALE` | macro | `include/canvas2d.h:28` | `#define C2D_MAX_SCALE` |
| `C2D_MAX_SIDE` | macro | `include/canvas2d.h:23` | `#define C2D_MAX_SIDE` |
| `C2D_MAX_STATE` | macro | `include/canvas2d.h:24` | `#define C2D_MAX_STATE` |
| `C2D_MAX_STOPS` | macro | `include/canvas2d.h:26` | `#define C2D_MAX_STOPS` |
| `FREEDOM_CANVAS2D_H` | macro | `include/canvas2d.h:2` | `#define FREEDOM_CANVAS2D_H` |
| `c2d_begin_path` | function | `include/canvas2d.h:88` | `void c2d_begin_path(c2d_canvas *c);` |
| `c2d_bezier_to` | function | `include/canvas2d.h:93` | `void c2d_bezier_to(c2d_canvas *c, double c1x, double c1y, double c2x, double c2y, double x, double y);` |
| `c2d_canvas` | type_alias | `include/canvas2d.h:35` | `typedef struct c2d_canvas c2d_canvas;` |
| `c2d_cap` | enum | `include/canvas2d.h:46` | `` |
| `c2d_clear_rect` | function | `include/canvas2d.h:113` | `void c2d_clear_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_clip` | function | `include/canvas2d.h:102` | `void c2d_clip(c2d_canvas *c, int evenodd);` |
| `c2d_close_path` | function | `include/canvas2d.h:91` | `void c2d_close_path(c2d_canvas *c);` |
| `c2d_composite` | function | `include/canvas2d.h:69` | `const char *c2d_composite(const c2d_canvas *c);` |
| `c2d_fill` | function | `include/canvas2d.h:100` | `void c2d_fill(c2d_canvas *c, int evenodd);` |
| `c2d_fill_rect` | function | `include/canvas2d.h:111` | `void c2d_fill_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_free` | function | `include/canvas2d.h:51` | `void c2d_free(c2d_canvas *c);` |
| `c2d_get_transform` | function | `include/canvas2d.h:63` | `void c2d_get_transform(const c2d_canvas *c, double m[6]);` |
| `c2d_global_alpha` | function | `include/canvas2d.h:65` | `double c2d_global_alpha(const c2d_canvas *c);` |
| `c2d_height` | function | `include/canvas2d.h:56` | `uint32_t c2d_height(const c2d_canvas *c);` |
| `c2d_is_point_in_path` | function | `include/canvas2d.h:103` | `int c2d_is_point_in_path(c2d_canvas *c, double x, double y, int evenodd);` |
| `c2d_join` | enum | `include/canvas2d.h:47` | `` |
| `c2d_line_to` | function | `include/canvas2d.h:90` | `void c2d_line_to(c2d_canvas *c, double x, double y);` |
| `c2d_move_to` | function | `include/canvas2d.h:89` | `void c2d_move_to(c2d_canvas *c, double x, double y);` |
| `c2d_parse_color` | function | `include/canvas2d.h:141` | `int c2d_parse_color(const char *s, double rgba[4]);` |
| `c2d_path_stash` | function | `include/canvas2d.h:107` | `void c2d_path_stash(c2d_canvas *c);` |
| `c2d_path_unstash` | function | `include/canvas2d.h:108` | `void c2d_path_unstash(c2d_canvas *c);` |
| `c2d_pixels` | function | `include/canvas2d.h:135` | `const uint8_t *c2d_pixels(c2d_canvas *c, uint32_t *w, uint32_t *h, uint32_t *stride);` |
| `c2d_quad_to` | function | `include/canvas2d.h:92` | `void c2d_quad_to(c2d_canvas *c, double cx, double cy, double x, double y);` |
| `c2d_rect` | function | `include/canvas2d.h:99` | `void c2d_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_restore` | function | `include/canvas2d.h:60` | `void c2d_restore(c2d_canvas *c);` |
| `c2d_save` | function | `include/canvas2d.h:59` | `void c2d_save(c2d_canvas *c);` |
| `c2d_set_color` | function | `include/canvas2d.h:79` | `void c2d_set_color(c2d_canvas *c, int which, const double rgba[4]);` |
| `c2d_set_global_alpha` | function | `include/canvas2d.h:64` | `void c2d_set_global_alpha(c2d_canvas *c, double a);` |
| `c2d_set_line_cap` | function | `include/canvas2d.h:71` | `void c2d_set_line_cap(c2d_canvas *c, c2d_cap cap);` |
| `c2d_set_line_join` | function | `include/canvas2d.h:72` | `void c2d_set_line_join(c2d_canvas *c, c2d_join join);` |
| `c2d_set_line_width` | function | `include/canvas2d.h:70` | `void c2d_set_line_width(c2d_canvas *c, double w);` |
| `c2d_set_miter_limit` | function | `include/canvas2d.h:73` | `void c2d_set_miter_limit(c2d_canvas *c, double m);` |
| `c2d_set_none` | function | `include/canvas2d.h:85` | `void c2d_set_none(c2d_canvas *c, int which);` |
| `c2d_set_smoothing` | function | `include/canvas2d.h:76` | `void c2d_set_smoothing(c2d_canvas *c, int on);` |
| `c2d_set_transform` | function | `include/canvas2d.h:61` | `void c2d_set_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_status` | enum | `include/canvas2d.h:38` | `` |
| `c2d_stroke` | function | `include/canvas2d.h:101` | `void c2d_stroke(c2d_canvas *c);` |
| `c2d_stroke_rect` | function | `include/canvas2d.h:112` | `void c2d_stroke_rect(c2d_canvas *c, double x, double y, double w, double h);` |
| `c2d_take_dirty` | function | `include/canvas2d.h:137` | `int c2d_take_dirty(c2d_canvas *c);` |
| `c2d_transform` | function | `include/canvas2d.h:62` | `void c2d_transform(c2d_canvas *c, double a, double b, double cc, double d, double e, double f);` |
| `c2d_width` | function | `include/canvas2d.h:55` | `uint32_t c2d_width(const c2d_canvas *c);` |
| `written` | function | `include/canvas2d.h:143` | `* written (cap >= 32 always suffices) or 0 when it does not fit. */ size_t c2d_serialize_color(const double rgba[4]...` |
| `CHL_ACTIONS_MIN_URL` | macro | `include/chrome_layout.h:40` | `#define CHL_ACTIONS_MIN_URL` |
| `CHL_BTN` | macro | `include/chrome_layout.h:29` | `#define CHL_BTN` |
| `CHL_BTN_GAP` | macro | `include/chrome_layout.h:30` | `#define CHL_BTN_GAP` |
| `CHL_DRAG_MIN` | macro | `include/chrome_layout.h:28` | `#define CHL_DRAG_MIN` |
| `CHL_DRAG_THRESHOLD` | macro | `include/chrome_layout.h:38` | `#define CHL_DRAG_THRESHOLD` |
| `CHL_FIND_BTN` | macro | `include/chrome_layout.h:135` | `#define CHL_FIND_BTN` |
| `CHL_FIND_COUNT_W` | macro | `include/chrome_layout.h:136` | `#define CHL_FIND_COUNT_W` |
| `CHL_FIND_FIELD_H` | macro | `include/chrome_layout.h:134` | `#define CHL_FIND_FIELD_H` |
| `CHL_FIND_FIELD_W` | macro | `include/chrome_layout.h:133` | `#define CHL_FIND_FIELD_W` |
| `CHL_FIND_H` | macro | `include/chrome_layout.h:132` | `#define CHL_FIND_H` |
| `CHL_ID_W` | macro | `include/chrome_layout.h:32` | `#define CHL_ID_W` |
| `CHL_MAX_ACTIONS` | macro | `include/chrome_layout.h:39` | `#define CHL_MAX_ACTIONS` |
| `CHL_MORE_W` | macro | `include/chrome_layout.h:37` | `#define CHL_MORE_W` |
| `CHL_NEWTAB_W` | macro | `include/chrome_layout.h:26` | `#define CHL_NEWTAB_W` |
| `CHL_OFFER_MIN_URL` | macro | `include/chrome_layout.h:35` | `#define CHL_OFFER_MIN_URL` |
| `CHL_OFFER_W` | macro | `include/chrome_layout.h:34` | `#define CHL_OFFER_W` |
| `CHL_PAD` | macro | `include/chrome_layout.h:19` | `#define CHL_PAD` |
| `CHL_STAR_MIN_URL` | macro | `include/chrome_layout.h:36` | `#define CHL_STAR_MIN_URL` |
| `CHL_STAR_W` | macro | `include/chrome_layout.h:33` | `#define CHL_STAR_W` |
| `CHL_TABBAR_H` | macro | `include/chrome_layout.h:17` | `#define CHL_TABBAR_H` |

Next: [SYMBOLS_p7.md](SYMBOLS_p7.md)
