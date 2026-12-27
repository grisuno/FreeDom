# Subsystem: gui (page 8 of 8)
Previous: [KB_gui_p7.md](KB_gui_p7.md)

## gui/bui_tabs.c
- Doc: load_settings_page: bui_tabs — navigation entry (do_load), the tab strip state and the frame...
- Layer: utility
- Language: c
- Symbols:
  - `load_settings_page` (function, line 12) `static void load_settings_page(browser_window *w, const char *query)`
  - `load_bookmarks_page` (function, line 27) `static void load_bookmarks_page(browser_window *w, const char *url)`
  - `arrives` (function, line 44) `* on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local ...`
  - `strcmp` (function, line 112) `&& strcmp(auth_host_buf, w->auth_host) != 0)`
  - `tab_save` (function, line 242) `void tab_save(browser_window *w)`
  - `tab_restore` (function, line 276) `void tab_restore(browser_window *w)`
  - `wipe_text` (function, line 307) `static void wipe_text(char *s, size_t n)`
  - `page_sleep` (function, line 310) `static void page_sleep(browser_window *w)`
  - `tabs_sleep` (function, line 330) `void tabs_sleep(browser_window *w)`
  - `tab_wake` (function, line 348) `void tab_wake(browser_window *w)`
  - `free_live_page` (function, line 357) `static void free_live_page(browser_window *w)`
  - `tab_ctx_release` (function, line 369) `void tab_ctx_release(tab_ctx *c)`
  - `tab_show_ready` (function, line 399) `static void tab_show_ready(browser_window *w)`
  - `tab_switch` (function, line 408) `void tab_switch(browser_window *w, int idx)`
  - `tab_new_as` (function, line 437) `void tab_new_as(browser_window *w, const char *url, uint32_t uid)`
  - `uitab_close` (function, line 484) `void uitab_close(browser_window *w, int idx)`
  - `chrome_of` (function, line 543) `chl_layout chrome_of(const browser_window *w)`
  - `tab_move` (function, line 557) `void tab_move(browser_window *w, int from, int to)`
  - `tab_title` (function, line 584) `const char *tab_title(const browser_window *w, int i, char *buf, size_t cap)`
  - `tabbar_top` (function, line 604) `static double tabbar_top(const browser_window *w)`
  - `toolbar_top` (function, line 611) `double toolbar_top(const browser_window *w)`
  - `content_geometry` (function, line 616) `void content_geometry(const browser_window *w, double *top, double *height)`
  - `page_side` (function, line 646) `static double page_side(const browser_window *w, int side)`
  - `content_margin_x` (function, line 650) `double content_margin_x(const browser_window *w)`
  - `content_margins_x` (function, line 661) `static double content_margins_x(const browser_window *w)`
  - `root_cap` (function, line 666) `double root_cap(const rd_doc *doc)`
  - `content_width` (function, line 671) `double content_width(const browser_window *w)`
  - `html_center_offset` (function, line 681) `double html_center_offset(const browser_window *w)`
  - `content_left` (function, line 691) `double content_left(const browser_window *w)`
  - `scrollbar_metrics` (function, line 699) `int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                ...`
  - `scrollbar_drag_to` (function, line 727) `void scrollbar_drag_to(browser_window *w)`
  - `scrollbar_hot` (function, line 743) `int scrollbar_hot(const browser_window *w)`
  - `draw_scrollbar` (function, line 751) `void draw_scrollbar(cairo_t *cr, browser_window *w)`
  - `chrome_hot_at` (function, line 794) `ui_hot chrome_hot_at(const browser_window *w, double px, double py)`
  - `hot_actionable` (function, line 806) `int hot_actionable(const browser_window *w, ui_hot hot)`
  - `menu_layout_of` (function, line 818) `am_layout menu_layout_of(const browser_window *w)`
  - `resolve` (function, line 193) `* origin so its relative references and local images resolve (confined to the * document's directory) -- a local...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`

## gui/bui_text.c
- Doc: rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices...
- Layer: utility
- Language: c
- Symbols:
  - `rc_float_bottom` (function, line 12) `double rc_float_bottom(const rc_state *s)`
  - `rc_float_clear` (function, line 21) `void rc_float_clear(rc_state *s)`
  - `rc_float_clear_side` (function, line 31) `int rc_float_clear_side(rc_state *s, int clear, double margin)`
  - `rc_clear_before` (function, line 57) `void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...`
  - `rc_float_band` (function, line 68) `void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
        ...`
  - `rc_float_next` (function, line 81) `double rc_float_next(const rc_state *s, double y)`
  - `rc_float_refresh` (function, line 93) `static void rc_float_refresh(rc_state *s, double line_h)`
  - `rc_float_fit_line` (function, line 122) `static void rc_float_fit_line(rc_state *s, double line_h)`
  - `line_limit` (function, line 138) `double line_limit(const rc_state *s, double content_w)`
  - `rc_free` (function, line 148) `void rc_free(rc_layout *L)`
  - `rc_add_box` (function, line 175) `rc_box *rc_add_box(rc_layout *L)`
  - `rc_add_frag` (function, line 189) `rc_frag *rc_add_frag(rc_layout *L)`
  - `rc_add_row` (function, line 204) `rc_row *rc_add_row(rc_layout *L)`
  - `family_face` (function, line 220) `static const char *family_face(int family)`
  - `content_font_ex` (function, line 242) `void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                ...`
  - `sites` (function, line 255) `* sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u ...`
  - `content_font` (function, line 264) `void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                   ...`
  - `set_rgb_alpha` (function, line 271) `void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity)`
  - `utf8_clen` (function, line 280) `size_t utf8_clen(const char *s, size_t n)`
  - `draw_slice` (function, line 313) `void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n)`
  - `frag_styled` (function, line 331) `int frag_styled(const rc_frag *f)`
  - `styled_advance` (function, line 338) `double styled_advance(cairo_t *cr, const rc_frag *f)`
  - `draw_bullet` (function, line 361) `static void draw_bullet(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `styled_draw` (function, line 377) `void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f)`
  - `block_style` (function, line 401) `void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int...`
  - `block_margins` (function, line 429) `void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, ...`
  - `slice_box_side` (function, line 462) `static void slice_box_side(rc_box *bx, int right)`
  - `area` (function, line 477) `* box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border...`
  - `leave_inline_box` (function, line 537) `void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id)`
  - `atoms_extend_line` (function, line 566) `static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                       ...`
  - `line_owner` (function, line 645) `static int line_owner(const rc_layout *L, const rc_state *s)`
  - `line_note_box` (function, line 657) `void line_note_box(rc_state *s, double asc, double desc, double lead)`
  - `line_note_strut` (function, line 670) `void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b)`
  - `nothing` (function, line 683) `* nothing (an empty block opening one) takes the block's own leading when `fallback`. */
static d...`
  - `flush_line` (function, line 705) `void flush_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `open_line_height` (function, line 769) `double open_line_height(const rc_state *s, const ui_theme *th)`
  - `break_line` (function, line 776) `void break_line(rc_layout *L, rc_state *s, const ui_theme *th)`
  - `end_line_before` (function, line 818) `void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_b...`
  - `open_line` (function, line 824) `void open_line(rc_layout *L, rc_state *s)`
  - `flow_emit_frag` (function, line 844) `void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                        ...`
  - `flow_smallcaps_word` (function, line 912) `double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                              ...`
  - `HarfBuzz` (function, line 231) `* descriptor via HarfBuzz (text_shape);`
  - `it` (function, line 834) `* it (a default strut for an atom): a gap lower than the line, between two floats, does not * hold it. */...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `LINE_FIT_SLACK` (macro, line 137) `#define LINE_FIT_SLACK`
- Depends on: `gui/bui_shared.h`

## gui/bui_textsel.c
- Doc: keep_text: free(t->text); t->text = NULL; t->tlen = 0; } void textsel_free(browser_window *w) {...
- Layer: utility
- Language: c
- Symbols:
  - `text_sel` (struct, line 19)
  - `pieces` (struct, line 162)
  - `by_text` (function, line 40) `static int by_text(const void *a, const void *c)`
  - `is_text` (function, line 45) `static int is_text(const rd_block *b)`
  - `drop_blocks` (function, line 49) `static void drop_blocks(struct text_sel *t)`
  - `drop_text` (function, line 57) `static void drop_text(struct text_sel *t)`
  - `textsel_free` (function, line 63) `void textsel_free(browser_window *w)`
  - `keep_text` (function, line 72) `static void keep_text(struct text_sel *t)`
  - `synced` (function, line 89) `static struct text_sel *synced(browser_window *w)`
  - `block_of` (function, line 143) `static size_t block_of(const struct text_sel *t, const char *addr)`
  - `source_of` (function, line 157) `static const char *source_of(const rc_frag *f, size_t *len)`
  - `piece_room` (function, line 164) `static int piece_room(pieces *q)`
  - `collect` (function, line 177) `static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,
   ...`
  - `bytes_before` (function, line 204) `static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx)`
  - `pos_at` (function, line 222) `static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out)`
  - `textsel_over_text` (function, line 255) `int textsel_over_text(browser_window *w, double x, double y)`
  - `textsel_text` (function, line 260) `const char *textsel_text(browser_window *w, size_t *len)`
  - `tell_page` (function, line 269) `static void tell_page(browser_window *w)`
  - `textsel_clear` (function, line 293) `void textsel_clear(browser_window *w)`
  - `textsel_cancel_press` (function, line 303) `void textsel_cancel_press(browser_window *w)`
  - `textsel_all` (function, line 307) `void textsel_all(browser_window *w)`
  - `extend_to` (function, line 318) `static void extend_to(struct text_sel *t, txs_pos p)`
  - `textsel_press` (function, line 327) `void textsel_press(browser_window *w, double x, double y, int shift)`
  - `textsel_motion` (function, line 357) `int textsel_motion(browser_window *w, double x, double y)`
  - `textsel_release` (function, line 372) `int textsel_release(browser_window *w)`
  - `textsel_step` (function, line 381) `int textsel_step(browser_window *w)`
  - `textsel_sync` (function, line 395) `void textsel_sync(browser_window *w)`
  - `textsel_paint_frag` (function, line 400) `void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                 ...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
  - `TSEL_SLOP` (macro, line 14) `#define TSEL_SLOP`
  - `TSEL_SCROLL_MS` (macro, line 15) `#define TSEL_SCROLL_MS`
  - `TSEL_CONTEXT` (macro, line 16) `#define TSEL_CONTEXT`
  - `TSEL_PAGE_MAX` (macro, line 17) `#define TSEL_PAGE_MAX`
- Depends on: `gui/bui_shared.h`, `include/text_select.h`

## gui/bui_theme.c
- Doc: ui_theme_default: bui_theme — presentation palettes for the Wayland/Cairo GUI.
- Layer: utility
- Language: c
- Symbols:
  - `ui_theme_default` (function, line 15) `ui_theme ui_theme_default(void)`
  - `ui_theme_dark` (function, line 92) `ui_theme ui_theme_dark(void)`
  - `ui_theme_sepia` (function, line 138) `ui_theme ui_theme_sepia(void)`
  - `ui_theme_for` (function, line 190) `ui_theme ui_theme_for(int mode)`
  - `rgb_from_packed` (function, line 199) `ui_rgb rgb_from_packed(int packed)`
  - `set_rgb` (function, line 204) `void set_rgb(cairo_t *cr, ui_rgb c)`
- Depends on: `gui/browser_ui_internal.h`, `include/css.h`, `include/css_color.h`

## gui/bui_unlock.c
- Doc: under_key: stp_layout  layout; }; static const stp_layout *lay(browser_window *w, cairo_t *cr) {...
- Layer: utility
- Language: c
- Symbols:
  - `unlock_ui` (struct, line 16)
  - `lay` (function, line 28) `static const stp_layout *lay(browser_window *w, cairo_t *cr)`
  - `unlock_field` (function, line 34) `tf_field *unlock_field(browser_window *w)`
  - `under_key` (function, line 39) `static char *under_key(const char *text, int seal, void *ctx)`
  - `wipe_leftovers` (function, line 69) `static void wipe_leftovers(browser_window *w)`
  - `seal_trails` (function, line 85) `static void seal_trails(browser_window *w, int seal)`
  - `history_back` (function, line 94) `static void history_back(browser_window *w)`
  - `try_password` (function, line 113) `static void try_password(browser_window *w)`
  - `act_on` (function, line 131) `static void act_on(browser_window *w, int act)`
  - `unlock_key` (function, line 137) `void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl)`
  - `unlock_press` (function, line 156) `void unlock_press(browser_window *w, uint32_t serial)`
  - `unlock_hover` (function, line 168) `void unlock_hover(browser_window *w)`
  - `unlock_paint` (function, line 173) `void unlock_paint(cairo_t *cr, browser_window *w)`
  - `screen_new` (function, line 180) `static struct unlock_ui *screen_new(browser_window *w, const char *dir)`
  - `screen_free` (function, line 191) `static void screen_free(browser_window *w)`
  - `unlock_run` (function, line 198) `int unlock_run(browser_window *w, const char *dir)`
  - `lock_clock` (function, line 226) `static uint64_t lock_clock(void)`
  - `can_lock` (function, line 232) `static int can_lock(const browser_window *w)`
  - `cover` (function, line 234) `static void cover(browser_window *w)`
  - `lock_now` (function, line 260) `void lock_now(browser_window *w)`
  - `lock_used` (function, line 269) `int lock_used(browser_window *w)`
  - `lock_step` (function, line 279) `int lock_step(browser_window *w)`
  - `_GNU_SOURCE` (macro, line 7) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/idle_lock.h`, `include/local_store.h`, `include/xfer_loop.h`

## gui/bui_valign.c
- Doc: Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).
- Layer: utility
- Language: c
- Symbols:
  - `valign_note_frag` (function, line 11) `void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
 ...`
  - `valign_extend_line` (function, line 28) `void valign_extend_line(const rc_state *s, double *h, double *baseline_off)`
  - `valign_place_line` (function, line 44) `void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off)`
  - `valign_half_ex` (function, line 61) `double valign_half_ex(const rc_state *s)`
  - `valign_raise_atom` (function, line 67) `void valign_raise_atom(const rc_state *s, rc_ibox *ib)`
  - `valign_ibox_raise` (function, line 80) `double valign_ibox_raise(const rc_state *s, const rc_ibox *ib)`
  - `valign_ibox_offset` (function, line 92) `void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y)`
  - `valign_offset_line` (function, line 104) `void valign_offset_line(rc_layout *L, const rc_state *s)`
  - `valign_in_atom` (function, line 125) `int valign_in_atom(const rc_state *s)`
- Depends on: `gui/bui_shared.h`, `include/css_length.h`

## gui/bui_webreq.c
- Doc: frame_of: A frame has no number of its own on the network side: its document's address names it...
- Layer: utility
- Language: c
- Symbols:
  - `ext_gate_set` (function, line 20) `void ext_gate_set(xh_group *g)`
  - `frame_of` (function, line 27) `static int frame_of(const char *url)`
  - `same_document` (function, line 34) `static int same_document(const char *a, const char *b)`
  - `describe` (function, line 39) `static wr_request describe(ext_req *q, int status)`
  - `ask_wait` (function, line 58) `static unsigned ask_wait(void)`
  - `ext_request_ask` (function, line 64) `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
  - `ext_request_done` (function, line 71) `void ext_request_done(ext_req *q, int status)`
  - `ext_request_headers` (function, line 77) `size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, cha...`
  - `hop_ends` (function, line 107) `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)`
  - `storage_forget_note` (function, line 114) `void storage_forget_note(char **list, const char *url, const char *headers)`
  - `ext_hop` (function, line 125) `int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const cha...`
  - `refresh` (function, line 173) `static void refresh(char **field, const char *lines, const char *name)`
  - `ext_response_judge` (function, line 180) `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap)`
  - `ext_request_file` (function, line 211) `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const cha...`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `gui/bui_shared.h`, `include/cookie.h`, `include/freedom_config.h`

## gui/bui_window.h
- Doc: field_box: Live editable state for one form text control, aliasing a block of the current rd_doc...
- Layer: utility
- Language: h
- Symbols:
  - `field_box` (struct, line 234)
  - `ui_input_state` (struct, line 236)
  - `ui_media_bar` (struct, line 262)
  - `ui_image` (struct, line 288)
  - `ui_bg_image` (struct, line 303)
  - `page_live` (struct, line 328)
  - `tab_ctx` (struct, line 384)
  - `browser_window` (struct, line 414)
  - `sub_defer_item` (struct, line 624)
  - `frag_pass` (struct, line 634)
  - `win_act` (struct, line 772)
  - `fip_hit` (struct, line 900)
  - `tab_page` (struct, line 915)
  - `repl_edges` (struct, line 946)
  - `gui_sub_prep` (struct, line 956)
  - `gui_net_ctx` (struct, line 984)
  - `fetch_prep` (struct, line 1000)
  - `gui_load` (struct, line 1009)
  - `fetch_job` (struct, line 1011)
  - `gui_load` (struct, line 1080)
  - `ui_hot` (type_alias, line 225) `typedef int ui_hot;`
  - `asc` (type_alias, line 234) `typedef struct field_box { double x, y, w, h, lh, asc;`
  - `node` (type_alias, line 262) `typedef struct ui_media_bar { dom_node_id node;`
  - `bs` (type_alias, line 383) `typedef struct tab_ctx { browser_state bs;`
  - `addr` (type_alias, line 899) `typedef struct fip_hit { uintptr_t addr;`
  - `freebug_window` (type_alias, line 909) `typedef struct freebug_window freebug_window;`
  - `debug_hub` (type_alias, line 910) `typedef struct debug_hub debug_hub;`
  - `pl` (type_alias, line 946) `typedef struct repl_edges { double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;`
  - `ln` (type_alias, line 955) `typedef struct gui_sub_prep { ln_result ln;`
  - `allowlisted` (type_alias, line 1000) `typedef struct fetch_prep { int allowlisted;`
  - `write_fd` (type_alias, line 1010) `typedef struct fetch_job { int write_fd;`
  - `l` (type_alias, line 1080) `typedef struct gui_load { pgl_load l;`
  - `fields` (function, line 318) `* fields (so the 200+ render/event call sites stay unchanged);`
  - `landed` (function, line 572) `* yet when the document landed (spec/anchor.md);`
  - `delay` (function, line 589) `* timer delay (tab_page.next_timer_ms);`
  - `main` (function, line 807) `* * Feeder thread: downloads TS segments and writes them to the decoder pipe * so the main (Wayland) thread never...`
  - `FREEDOM_BUI_WINDOW_H` (macro, line 7) `#define FREEDOM_BUI_WINDOW_H`
  - `UI_TOOLBAR_H` (macro, line 137) `#define UI_TOOLBAR_H`
  - `UI_MARGIN` (macro, line 138) `#define UI_MARGIN`
  - `UI_BTN_LEFT` (macro, line 139) `#define UI_BTN_LEFT`
  - `UI_BTN_MIDDLE` (macro, line 140) `#define UI_BTN_MIDDLE`
  - `UI_ACTIVATION_MS` (macro, line 141) `#define UI_ACTIVATION_MS`
  - `UI_DBLCLICK_MS` (macro, line 142) `#define UI_DBLCLICK_MS`
  - `UI_BTN_RIGHT` (macro, line 143) `#define UI_BTN_RIGHT`
  - `UI_LIST_INDENT` (macro, line 147) `#define UI_LIST_INDENT`
  - `UI_BULLET_SIZE` (macro, line 150) `#define UI_BULLET_SIZE`
  - `UI_BULLET_CENTRE` (macro, line 151) `#define UI_BULLET_CENTRE`
  - `UI_BULLET_RISE` (macro, line 152) `#define UI_BULLET_RISE`
  - `UI_BULLET_STROKE` (macro, line 153) `#define UI_BULLET_STROKE`
  - `UI_SCROLLBAR_W` (macro, line 156) `#define UI_SCROLLBAR_W`
  - `UI_SCROLLBAR_THIN` (macro, line 157) `#define UI_SCROLLBAR_THIN`
  - `UI_SCROLLBAR_MIN` (macro, line 158) `#define UI_SCROLLBAR_MIN`
  - `UI_ISCROLL_W` (macro, line 159) `#define UI_ISCROLL_W`
  - `UI_SCROLLBAR_PAD` (macro, line 160) `#define UI_SCROLLBAR_PAD`
  - `UI_RESIZE_MARGIN` (macro, line 164) `#define UI_RESIZE_MARGIN`
  - `UI_CURSOR_SIZE` (macro, line 167) `#define UI_CURSOR_SIZE`
  - `UI_TOAST_PAD` (macro, line 168) `#define UI_TOAST_PAD`
  - `OMNI_MAX_SUGG` (macro, line 169) `#define OMNI_MAX_SUGG`
  - `UI_OMNI_ROW_H` (macro, line 170) `#define UI_OMNI_ROW_H`
  - `UI_TWO_PI` (macro, line 171) `#define UI_TWO_PI`
  - `UI_PLACEHOLDER_OPACITY` (macro, line 175) `#define UI_PLACEHOLDER_OPACITY`
  - `UI_FIELD_COLS` (macro, line 178) `#define UI_FIELD_COLS`
  - `UI_FIELD_AVG_ADVANCE` (macro, line 179) `#define UI_FIELD_AVG_ADVANCE`
  - `UI_FIELD_AVG_SERIF` (macro, line 180) `#define UI_FIELD_AVG_SERIF`
  - `UI_AREA_ROWS` (macro, line 181) `#define UI_AREA_ROWS`
  - `UI_AREA_SCROLL_W` (macro, line 182) `#define UI_AREA_SCROLL_W`
  - `UI_COLOR_H` (macro, line 183) `#define UI_COLOR_H`
  - `UI_TICK_SIZE` (macro, line 184) `#define UI_TICK_SIZE`
  - `UI_FIELD_RADIUS` (macro, line 185) `#define UI_FIELD_RADIUS`
  - `UI_SELECT_PAD_L` (macro, line 186) `#define UI_SELECT_PAD_L`
  - `UI_SELECT_ARROW_W` (macro, line 187) `#define UI_SELECT_ARROW_W`
  - `UI_SELECT_BOX_ARROW_W` (macro, line 188) `#define UI_SELECT_BOX_ARROW_W`
  - `UI_SELECT_CHEVRON_W` (macro, line 189) `#define UI_SELECT_CHEVRON_W`
  - `UI_INPUT_PAD` (macro, line 190) `#define UI_INPUT_PAD`
  - `UI_CONTROL_FONT` (macro, line 193) `#define UI_CONTROL_FONT`
  - `UI_INPUT_MEASURE_W` (macro, line 199) `#define UI_INPUT_MEASURE_W`
  - `UI_INPUT_WIDTH` (macro, line 200) `#define UI_INPUT_WIDTH`
  - `UI_BUTTON_HPAD` (macro, line 201) `#define UI_BUTTON_HPAD`
  - `UI_FORM_FIELDS_MAX` (macro, line 202) `#define UI_FORM_FIELDS_MAX`
  - `UI_UNDERLINE_OFFSET` (macro, line 207) `#define UI_UNDERLINE_OFFSET`
  - `UI_UNDERLINE_THICK` (macro, line 208) `#define UI_UNDERLINE_THICK`
  - `UI_STRIKE_OFFSET` (macro, line 209) `#define UI_STRIKE_OFFSET`
  - `UI_OVERLINE_OFFSET` (macro, line 210) `#define UI_OVERLINE_OFFSET`
  - `UI_SLICE_MAX` (macro, line 214) `#define UI_SLICE_MAX`
  - `AA_QUEUE_MAX` (macro, line 219) `#define AA_QUEUE_MAX`
  - `UI_HOT_NONE` (macro, line 226) `#define UI_HOT_NONE`
  - `UI_HOT_PART` (macro, line 227) `#define UI_HOT_PART(h)`
  - `UI_HOT_TAB` (macro, line 228) `#define UI_HOT_TAB(h)`
  - `UI_IMAGE_MAX_BODY` (macro, line 258) `#define UI_IMAGE_MAX_BODY`
  - `UI_MAX_MEDIA_BARS` (macro, line 261) `#define UI_MAX_MEDIA_BARS`
  - `UI_MAX_TABS` (macro, line 314) `#define UI_MAX_TABS`
  - `UI_FACES_MAX` (macro, line 326) `#define UI_FACES_MAX`
  - `UI_FADE_MAX` (macro, line 445) `#define UI_FADE_MAX`
  - `WIN_NAV_BROWSER` (macro, line 912) `#define WIN_NAV_BROWSER`
  - `UI_READER_COLUMN_W` (macro, line 924) `#define UI_READER_COLUMN_W`
  - `JS_NAV_MAX` (macro, line 1075) `#define JS_NAV_MAX`
  - `HIST_STEP_DEPTH_MAX` (macro, line 1077) `#define HIST_STEP_DEPTH_MAX`
- Depends on: `gui/browser_ui_internal.h`, `include/about_page.h`, `include/anchor.h`, `include/app_menu.h`, `include/audio_sink.h`, `include/block_flow.h`, `include/blur_cache.h`, `include/bookmark_io.h`, `include/bookmark_page.h`, `include/box_blur.h`, `include/box_hit.h`, `include/box_style.h`, `include/box_tree.h`, `include/browser.h`, `include/cached_fetch.h`, `include/canvas_text.h`, `include/compositor.h`, `include/csp_request.h`, `include/css.h`, `include/css_color.h`, `include/css_gradient.h`, `include/css_mask.h`, `include/css_values.h`, `include/data_url.h`, `include/doc_title.h`, `include/download.h`, `include/exact_key.h`, `include/ext_api.h`, `include/ext_host.h`, `include/ext_inject.h`, `include/ext_install.h`, `include/ext_msg.h`, `include/fb_cmdline.h`, `include/fb_panes.h`, `include/find_text.h`, `include/form.h`, `include/frame_broker.h`, `include/frame_clock.h`, `include/frame_host.h`, `include/freebug.h`, `include/group_index.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/hostedit.h`, `include/identity.h`, `include/image_decode.h`, `include/image_loader.h`, `include/img_memo.h`, `include/inner_scroll.h`, `include/js_policy.h`, `include/lazy_load.h`, `include/line_break.h`, `include/link_nav.h`, `include/load_status.h`, `include/mask_cache.h`, `include/media_decoder.h`, `include/media_frames.h`, `include/media_pcm.h`, `include/mse_player.h`, `include/msg_port.h`, `include/nav_token.h`, `include/net_realm.h`, `include/page_load.h`, `include/pdf_export.h`, `include/popup_link.h`, `include/prefetch.h`, `include/prefs.h`, `include/profile.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/resource_gate.h`, `include/scroll_req.h`, `include/secure_fetch.h`, `include/select_menu.h`, `include/settings_page.h`, `include/shm_slots.h`, `include/smooth_scroll.h`, `include/svg_paint.h`, `include/svg_render.h`, `include/tab.h`, `include/table_layout.h`, `include/text_case.h`, `include/text_shape.h`, `include/textfield.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/video_controls.h`, `include/video_pick.h`, `include/web_storage.h`, `include/webcaps.h`, `include/webext.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_guard.h`, `include/ws_hub.h`, `include/zoom.h`
- Imported by: `gui/bui_layout.h`

## gui/bui_xform.c
- Doc: bui_skew_tan: transform (M1.2 translate; M1.2b scale/rotate; M1.2c skew + origin): builds the...
- Layer: utility
- Language: c
- Symbols:
  - `box_is_transformed` (function, line 13) `int box_is_transformed(const pv_box_def *d)`
  - `bui_skew_tan` (function, line 35) `static double bui_skew_tan(double deg)`
  - `box_transform_matrix` (function, line 42) `int box_transform_matrix(const pv_box_def *def, double box_x, double box_y,
                     ...`
  - `flow_matrix` (function, line 102) `int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
     ...`
  - `cull_band` (function, line 128) `void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h)`
  - `flow_span_shown` (function, line 144) `int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
 ...`
  - `positioned_matrix` (function, line 156) `int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
     ...`
  - `positioned_unproject` (function, line 175) `int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
  ...`
  - `frag_matrix` (function, line 188) `int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
 ...`
  - `flow_unproject` (function, line 201) `int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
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

