/*
 * bui_shared — functions and data one GUI unit provides to another. Every gui/bui_*.c
 * unit split from browser_ui.c includes this header. Internal to gui/.
 */

#ifndef FREEDOM_BUI_SHARED_H
#define FREEDOM_BUI_SHARED_H

#include "file_picker.h"
#include "bui_layout.h"

uint64_t now_ms(void);
void apply_theme(browser_window *w);
void apply_zoom(browser_window *w);
extern const struct wl_buffer_listener fb_buffer_listener;
int ensure_buffer(browser_window *w);
char *read_file(const char *path, size_t *out_len);
uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);
int build_file_origin(const char *path_or_url, char *out, size_t outsz);
void sites_start(browser_window *w);              /* the site lists; after the profile is open */
int sites_move(browser_window *w, int seal);      /* files into the profile (1) or back (0): slt_status */
int build_impersonate_optin(void);
int freedom_write_dir(char *out, size_t cap);
void aa_commit(browser_window *w);
int add_current_host_to_list(browser_window *w, int sel);
int host_list_edit(browser_window *w, int sel, const char *host, int add);
void http_cache_enable(browser_window *w, int on);

void clipboard_set(browser_window *w, const char *text);
void clipboard_set_image(browser_window *w, cairo_surface_t *s);
/* Writes bytes to ~/Downloads/freedom (0600) under a name made from url and says so. */
void save_download(browser_window *w, const char *url, const char *bytes, size_t len, const char *ctype, const char *disp);
void image_save_png(browser_window *w, cairo_surface_t *s);
int png_encode(cairo_surface_t *s, char **out, size_t *len);
void clipboard_from_page(browser_window *w, const tab_page *page);   /* bui_keys.c */

/* bui_textsel.c: selecting the page's text (spec/text_select.md). */
void textsel_free(browser_window *w);
void textsel_clear(browser_window *w);
void textsel_all(browser_window *w);
void textsel_press(browser_window *w, double x, double y, int shift);
void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown */
int  textsel_motion(browser_window *w, double x, double y); /* 1: a selecting press is down */
int  textsel_release(browser_window *w);
int  textsel_step(browser_window *w);                      /* scrolls while dragging outside; ms or -1 */
int  textsel_over_text(browser_window *w, double x, double y);
void textsel_sync(browser_window *w);                      /* before painting a frame */
const char *textsel_text(browser_window *w, size_t *len);  /* what Ctrl+C copies, or NULL */
void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                        double fx, double ry, double rh, double gap);

/* bui_addons.c: installing and managing extensions (spec/ext_prompt.md). */
#define ADDONS_MAX STP_MAX_EXTS
typedef struct ext_entry { char dir[PATH_MAX]; char file[256]; char name[256]; char shown[256]; int on; } ext_entry;
typedef enum addons_removed { ADDONS_REMOVED = 0, ADDONS_IS_FOLDER, ADDONS_NOT_REMOVED } addons_removed;
size_t addons_list(browser_window *w, ext_entry *out, size_t cap);
int  addons_enable(browser_window *w, const ext_entry *e, int on);     /* 0 ok */
addons_removed addons_remove(browser_window *w, const ext_entry *e);
/* Takes bytes (malloc'd) and asks the user about the package: 1. Not one: 0, bytes stay the caller's
 * and *why is a fixed sentence. */
int  addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why);
int  addons_offer_file(browser_window *w, const char *path, const char **why);   /* the same, from the disk */
void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);
int  addons_deliver(browser_window *w, fetch_job *j);                  /* 1: j was a package it asked for */
int  addons_press(browser_window *w, double x, double y);              /* 1: the press was the panel's */
int  addons_hover(browser_window *w, double x, double y);              /* css_cursor, -1 not over the panel */
int  addons_escape(browser_window *w);                                 /* 1: a panel was open */
int  addons_step(browser_window *w, uint64_t now);                     /* ms until its next step, -1 none */
int  addons_arm_wait(const browser_window *w, uint64_t now);
void addons_paint(cairo_t *cr, browser_window *w);
void addons_free(browser_window *w);
int  addons_store_state(const browser_window *w);                      /* store chip: 0 none, 1 add, 2 remove */
void addons_store_click(browser_window *w);
nt_token *addon_launch(browser_window *w, const char *url);            /* bui_fetch.c; one reference, NULL failed */

/* bui_settings.c: the native settings panel (spec/settings_page.md). */
int settings_open(browser_window *w, const char *query);   /* query names the category; 0 ok */
void settings_free(browser_window *w);
void settings_exts_changed(browser_window *w);              /* something was installed, removed or switched */
void settings_paint(cairo_t *cr, browser_window *w, double top, double h);
void settings_press(browser_window *w, double x, double y);
int settings_hover(browser_window *w, double x, double y);
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
void settings_focus_search(browser_window *w);
tf_field *settings_field(browser_window *w);
void settings_field_changed(browser_window *w);

/* bui_bookmarks.c: the bookmarks of the profile, their manager and the panel under the star
 * (spec/bookmarks.md). */
void marks_refresh(browser_window *w);
const char *logs_note(char *out, size_t cap);              /* NULL while the list of certificate logs is recent */
int  bookmarks_forget(browser_window *w);                   /* 1: they are only on disk now */
void bookmarks_load(browser_window *w);                     /* once, after the profile */
void bookmarks_free(browser_window *w);
int bookmarks_open(browser_window *w, int history);         /* 0 ok */
void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h);
void bookmarks_press(browser_window *w, double x, double y);
int bookmarks_open_background(browser_window *w, double x, double y);   /* 1: a link was there */
int bookmarks_hover(browser_window *w, double x, double y);
int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
void bookmarks_focus_search(browser_window *w);
tf_field *bookmarks_field(browser_window *w);
void bookmarks_field_changed(browser_window *w);
int star_shown(const browser_window *w);
void star_open(browser_window *w);                          /* keeps the page and offers its details */
void star_close(browser_window *w);
int star_press(browser_window *w, double x, double y);      /* 1: the press was the panel's */
int star_hover(browser_window *w, double x, double y);      /* css_cursor, -1 not over the panel */
int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);   /* 1 = used */
void star_paint(cairo_t *cr, browser_window *w);
tf_field *star_field(browser_window *w);
void star_field_changed(browser_window *w);

/* bui_unlock.c: the master password, before anything else (spec/profile.md 6). unlock_run returns 1 when
 * w->profile is open, 0 when the user goes on without it or quits (w->running is then 0). */
int unlock_run(browser_window *w, const char *dir);
void unlock_paint(cairo_t *cr, browser_window *w);
void unlock_press(browser_window *w, uint32_t serial);
void unlock_hover(browser_window *w);
void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
tf_field *unlock_field(browser_window *w);
void key_repeat_stop(browser_window *w);  /* bui_keys.c */
void lock_now(browser_window *w);         /* covers the window; without a master password, offers to set one */
int  lock_used(browser_window *w);        /* the user did something: 1 = it came too late, and is not to be handled */
int  lock_step(browser_window *w);        /* once per turn of the loop: ms until there is something to do, -1 = never */

/* bui_panel.c: what the native panels share. */
typedef struct panel_ui {
    tf_field *field;                 /* one per field id of the panel */
    int       focus, focus_arg;      /* what holds the keyboard: (act, arg) survives a relayout */
    int       focus_ring;            /* reached with Tab: the focus is drawn */
    int       hot, hot_arg;
} panel_ui;
double panel_measure(void *ctx, const char *s, size_t n, stp_font f);   /* stp_measure; ctx is the cairo_t */
void panel_focus(panel_ui *p, int act, int arg, int ring);
void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x);   /* a press on a field */
int panel_point(browser_window *w, panel_ui *p, const stp_item *it);    /* it may be NULL; returns the css_cursor */
int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n); /* 0 not a key of a field, 1 caret, 2 text */
void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l);     /* scrolls to the focus */
void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l);
void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, double top, double h);
/* The panel of the tab on screen; panel_field also answers for the star panel. */
int panel_shown(const browser_window *w);
void panel_paint(cairo_t *cr, browser_window *w, double top, double h);
void panel_press(browser_window *w, double x, double y);
int panel_hover(browser_window *w, double x, double y);     /* returns the css_cursor */
int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);   /* 1 = used */
void panel_focus_search(browser_window *w);
tf_field *panel_field(browser_window *w);                   /* the field that has the keyboard, or NULL */
void panel_field_changed(browser_window *w);

void load_favorites(browser_window *w);
void omni_refresh(browser_window *w);
void profile_sync(browser_window *w);
void remember_visit(browser_window *w, const char *url);
int bookmark_star_state(const browser_window *w);
/* The host of the page when the site lists accept it; 0 when there is none. */
int page_listable_host(const browser_window *w, char *host, size_t cap);
int site_trusted(const browser_window *w, const char *host);          /* on allow.conf and js.conf */
/* Puts host on both lists, or takes it off both, and says so in the status line. Both or neither:
 * 0 and nothing changed when a list cannot be written. */
int site_trust(browser_window *w, const char *host, int on);
int host_list_ensure(browser_window *w, int sel, const char *host, int *added);   /* 0: it is on the list */
void init_net_config(browser_window *w);
int is_https_url(const char *s);
int is_overlay_http_url(const char *s);
int host_from_url(const char *url, char *out, size_t outsz);
/* bui_fullscreen.c (spec/fullscreen.md) */
void toggle_fullscreen(browser_window *w, int video);
int  fullscreen_escape(browser_window *w);              /* 1: Esc was for the window */
void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);
void fullscreen_configured(browser_window *w, int width, int height, int on);
int  fullscreen_step(browser_window *w);                /* ms until it wants to run again, -1 = no */
int  viewport_step(browser_window *w);                  /* tells the page its window's size; same answer */
void fullscreen_pointer(browser_window *w);
int  chrome_hidden(const browser_window *w);
int input_is_editable(int input_type);
void free_images(browser_window *w);
const ui_image *find_image(const browser_window *w, const char *href);
void free_bg_images(browser_window *w);
const ui_bg_image *find_bg_image(const browser_window *w, const char *url);
repl_edges replaced_edges(const rd_doc *doc, const rd_block *b, double cb_w);
double repl_edges_x(const repl_edges *e);
double repl_edges_y(const repl_edges *e);
void set_packed_rgba(cairo_t *cr, int col);
void paint_replaced_frame(cairo_t *cr, const browser_window *w, const rd_block *b,
                          const repl_edges *e, double x, double y, double cw, double ch);
void repl_picture_clip(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e,
                       double x, double y, double cw, double ch);
double image_min_width(const rd_doc *doc, const rd_block *blk);   /* its own min-width in px, 0 none */
int image_display_size(const browser_window *w, const rd_block *blk,
                              double box_w, double *dw, double *dh);
int image_is_alt_text(const rd_block *blk);
int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);
int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w,
                                    double *dw, double *dh);
void rebuild_inputs(browser_window *w);
void refresh_inputs(browser_window *w, const rd_doc *old_doc);
ui_input_state *find_input_state(browser_window *w, const rd_block *blk);
const char *key_sym_to_js_key(xkb_keysym_t sym);
int key_sym_to_keycode(xkb_keysym_t sym);
/* bui_field (spec/textfield.md 4) */
void set_fg_packed(cairo_t *cr, int fg);
void field_state_free(ui_input_state *st);
void field_states_free(ui_input_state *st, size_t n);
ui_input_state *field_focused(const browser_window *w);     /* the text field that has the keyboard, or NULL */
void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);
int  field_paste(browser_window *w, const char *text, size_t len);  /* 1: a field took it */
char *field_selected(const browser_window *w);               /* malloc'd, NULL without a selection */
void field_cut(browser_window *w);
void field_select_all(browser_window *w);
int  field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);
void field_press(browser_window *w, double x, double y, int shift);
int  field_motion(browser_window *w, double x, double y);    /* 1 while a press selects */
void field_release(browser_window *w);
int  field_wheel(browser_window *w, double x, double y, double dy);  /* 1: the field scrolled */
void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);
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
int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method,
                  const char *url, const char *body, size_t body_len, int *out_status, char **out_body,
                  size_t *out_body_len, char **out_ctype);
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
/* One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md). The
 * strings are borrowed for each call; id links the events of one request (0: not asked yet). */
typedef struct ext_req {
    const char *url, *from, *top, *method;
    int         dest;     /* rqm_dest */
    uint32_t    tab;
    uint64_t    id;
} ext_req;
/* The current backgrounds (NULL none); returns when no network thread is inside the previous
 * ones. On the window's thread. */
void ext_gate_set(xh_group *g);
/* What the extensions decide about q; may wait for them. */
wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap);
/* Tells them how it ended: the HTTP status, or 0 when it failed. */
void ext_request_done(ext_req *q, int status);
/* Who asks for a transfer's headers to be judged: the ctx of ext_request_headers. q and a are borrowed. */
typedef struct ext_hdr_ask {
    ext_req     *q;
    wxs_hdr_ask *a;
    int          cancelled;  /* an extension stopped it, */
    uint16_t     by;         /* this one */
    /* Judging redirects (ext_hop): the user's block list through w, for as long as *alive (NULL: the
     * window's life); page_trusted as hb_check_subresource takes it, or -1 for a document. */
    browser_window *w;
    const int   *alive;
    int          page_trusted;
    char        *to;         /* takes where an extension sends it instead, */
    size_t       cap;
    int          away;       /* and that it did; */
    int          to_get;     /* the request had become a GET by then */
    const rqm_ask *ask;      /* whose own policies judge them too (spec/csp.md), NULL = nobody's */
    int          hops;       /* redirects judged */
    char       **forget;     /* a document: the origins on the way that emptied their storage, one a line */
    rsg_coop_hops *coop;     /* a document: what they say of its openers (spec/resource_gate.md) */
} ext_hdr_ask;
/* sf_config.hdr_cb: modifyHeaders rules, then onBeforeSendHeaders. On the transfer's thread, each hop. */
size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);
/* sf_config.hop_cb: a redirect is a new request to its target, judged by the block list, the network
 * rules and webRequest before anything is asked of it. a NULL: by the block list alone. */
/* Adds the origin of url to *list (owned, one a line) when headers empty its storage (spec/cookie.md). */
void storage_forget_note(char **list, const char *url, const char *headers);
int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);
/* 1 when the user's block list refuses url (see ext_hdr_ask), or the asker is gone. Any thread. */
int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);
/* The answer that came: onHeadersReceived and the modifyHeaders rules change resp's headers and what is
 * read from them. WR_REDIRECT: to names where to; else the body is the page's, or nobody's. */
wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_t cap);
/* The file of ext's OWN package a redirect names, malloc'd; NULL for any other address. */
char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);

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
/* The user's WebExtension content scripts for a top document at url (spec/webext.md). */
void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);
void seed_page_storage(browser_window *w, tab *t, int trusted);
void collect_page_storage(browser_window *w, const tab_page *page);
void live_release(page_live *l);
void close_page_worker(browser_window *w);
void drop_repl_worker(browser_window *w);
int gui_viewport_w(const browser_window *w);
int gui_viewport_h(const browser_window *w);
void schedule_js_tick(browser_window *w, int next_ms);
void fonts_drop(pgl_fonts *f);
void fonts_from_page(browser_window *w, const tab_page *page);  /* TAB_WS_FACES of the page on screen */
void fonts_grow(browser_window *w);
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
void tabs_sleep(browser_window *w);
void tab_wake(browser_window *w);
void tab_ctx_release(tab_ctx *c);
void tab_switch(browser_window *w, int idx);
void tab_new(browser_window *w, const char *url);
/* tab_new with the window id promised for it (0: the next one). */
void tab_new_as(browser_window *w, const char *url, uint32_t uid);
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
double content_left(const browser_window *w);      /* where the painted content starts */
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                             double *track_h, double *thumb_y, double *thumb_h);
void scrollbar_drag_to(browser_window *w);
void draw_scrollbar(cairo_t *cr, browser_window *w);
int scrollbar_hot(const browser_window *w);
uint32_t resize_edge_at(const browser_window *w, double x, double y);
ui_hot chrome_hot_at(const browser_window *w, double px, double py);
int hot_actionable(const browser_window *w, ui_hot hot);
am_layout menu_layout_of(const browser_window *w);
double rc_float_bottom(const rc_state *s);
void rc_float_clear(rc_state *s);
int rc_box_is_open(const rc_state *s, int block_id);
/* `clear` (css_clear) of an element whose collapsed top margin is `margin`: forgets the floats it
 * clears and puts cur_top where the margin ends at their bottom, if that is lower (CSS 2.1 9.5.2).
 * 1 when the clearance moved it. */
void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);
void caption_place(rc_layout *L, const rc_open_box *tbl);
void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
                   double *l, double *r);
double rc_float_next(const rc_state *s, double y);
int rc_float_clear_side(rc_state *s, int clear, double margin);
void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at);
/* The content width html{max-width} leaves its body: the cap is the root box's, the body's margins are
 * inside it. Only meaningful with doc->html_max_width > 0. */
double root_cap(const rd_doc *doc);
double line_limit(const rc_state *s, double content_w);
void spend_last_margin(rc_state *s, double top);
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
/* flush_line at a soft wrap: the inline boxes still open go on in the line it opens. */
void break_line(rc_layout *L, rc_state *s, const ui_theme *th);
/* Ends the open line where run b, which carries a break, begins: after a <br> an inline box that
 * holds both sides continues on the next line. */
void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b);
void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);
void line_note_box(rc_state *s, double asc, double desc, double lead);
/* How far the strut of the line of b (img_strut) reaches over and under its baseline; 0 = it has none.
 * Leaves the font of that line set. */
/* An <img>, <svg>, <video> or <audio>. */
int is_picture(const rd_block *b);
int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down);
/* The strut of the line an EMPTY inline-block (b, its placeholder run) stands on: its block's font. */
void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b);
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
double box_min_width(const pv_box_def *d, double cb_w);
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
double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                  const rd_block *b, double W);
/* The widest line of runs [b0, b1) flowed at measure_w, with the sides of every box between them and
 * `root` (-1: their container's box), whose own sides the caller adds. */
double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                             size_t b0, size_t b1, int root);
double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                       size_t b0, size_t b1, double measure_w, int root);
/* run_width_cap for a run flowing in the innermost open box: 0 (no cap) when that box is the run's own
 * element, which already took the percentage. */
double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);
double run_width_cap(const rd_block *b, double avail_w);
double def_width_cap(const pv_box_def *d, double avail_w);
double def_declared_width(const pv_box_def *d, double avail_w);
double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, const pv_cont_def *cd, size_t first_run);
double item_least_w(const item_sides *sd);
double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w);
double item_declared_basis(const rd_doc *doc, const item_sides *sd,
                                  double content_w);
int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);
double nested_cont_basis(cairo_t *cr, const browser_window *w,
                                const ui_theme *th, const rd_doc *doc,
                                size_t b0, size_t b1, int cid, double content_w,
                                int depth, int cyclic);
double flex_item_basis(cairo_t *cr, const browser_window *w,
                              const ui_theme *th, const rd_doc *doc,
                              size_t b0, size_t b1, const item_sides *sd,
                              double content_w, int row_axis);
double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);
double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
                             const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                             double content_w, int depth);
double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                         const rd_doc *doc, size_t b0, size_t b1, int box, double content_w);
double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th,
                             const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                             double content_w, int depth);
/* Where a grid item asked to be: 0-based line (-1 = auto) and span, per axis. */
typedef struct grid_cell { int col, col_span, row, row_span; } grid_cell;
void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);
/* grid-auto-flow: column over explicit rows: auto-placed items of one cell fill each column
 * top to bottom. Any placed or spanning item leaves the cells as they are. */
void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);
/* Column widths and left edges of grid cd over its items [b0[i], b1[i]), sized by content
 * (spec/grid_tracks.md); `mode` is a gtk_mode. Returns their sum with gaps, < 0 = unsolved. */
double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                          const pv_cont_def *cd, int cid, int bound, const size_t *b0,
                          const size_t *b1, const grid_cell *cell, size_t n, size_t ncols,
                          double gap, double avail, int mode, int depth, double *col_x, double *col_w);
/* The grid's own min-content or max-content width, or < 0 when it cannot be solved. */
double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc,
                        size_t b0, size_t b1, int cid, int bound, double content_w, int mode,
                        int depth);
double flex_item_min_main(cairo_t *cr, const browser_window *w,
                                 const ui_theme *th, const rd_doc *doc,
                                 size_t b0, size_t b1, const item_sides *sd,
                                 double content_w, int cid, int cont_box);
double box_declared_content_w(const pv_box_def *d);
size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);
int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);
int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);
int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);
void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);
/* Spends `extra` px of new cross space inside the recorded flex container `cont_id` (its own box
 * already grew). 0 = no such container. */
int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);
/* Container cont_id has a definite content height H: its column's items grow and shrink into it
 * (Flexbox 9.7), its single row is as tall as it (9.4 step 8), and so down through the containers
 * that are items. An item left shorter than its content scrolls when it is a scroll container.
 * Returns the height the content takes; H for a container with no record. */
double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);
int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);
int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
int atom_opens_line(const rd_doc *doc, size_t i);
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
double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th,
                              const rd_doc *doc, size_t k, size_t e, int cid, int bound,
                              const item_sides *sd, double content_w, int depth);
double item_segments_basis(cairo_t *cr, const browser_window *w,
                                  const ui_theme *th, const rd_doc *doc,
                                  size_t b0, size_t b1, int cid, int item_box,
                                  int outer_box, double content_w, int depth, int cyclic);
double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox,
                          double avail, double table_w, double *out,
                          double *min_out, double *max_out, int depth);
/* The content width of table box `box` when its columns need more than the width it declares (CSS 2.1
 * 17.5.2: the declared width is a minimum), 0 when they do not or it is no table. */
double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc,
                     int box, double ctx_w);
void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,
                             rc_state *s, const ui_theme *th,
                             double origin_x, double content_w,
                             const rd_doc *doc, size_t start, size_t end, int cid);
int box_line_visible(int style);
void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);
void rc_box_context(const rc_state *s, double content_w,
                           double *ctx_left, double *ctx_w);
int box_path_of(const rd_doc *doc, int block_id, int *out);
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
double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);
double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);
int run_width_in_float(const rd_doc *doc, const rd_block *b);
void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);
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
/* A copy of the window for a layout of a part of it. It holds the profile's key and every address the
 * window does: free it with window_view_free, which wipes it. */
browser_window *window_view(const browser_window *w);
void window_view_free(browser_window *v);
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
/* Places the float that starts at run i and holds floats of its own (an infobox, a panel of columns) by the
 * float rules of CSS 2.1 9.5.1, its content laid out as one formatting context, and leaves the flow where it
 * was. One past its runs, or i when this is not such a float or part of it is elsewhere in the page. */
size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                         const ui_theme *th, double content_w, const rd_doc *doc, size_t i, size_t j);
double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,
                          const rd_doc *doc, const rc_defer_col *dc, double ctx_w);
/* Places the float [start, end), met in the middle of a line, at the top of that line when it fits
 * beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */
int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,
                      const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end, int band_box);
int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j);
void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th,
                      double content_w, const rd_doc *doc, size_t i, size_t j, int band_box, int under);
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
int inline_box_is_open(const rc_state *s, int bid);
void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w,
                          const pv_box_def *root, double *x, double *y);
int band_common_box(const rd_doc *doc, size_t start, size_t end);
int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end);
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
int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);
double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);
void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                               double content_w);
void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b,
                           double left, double content_w, double ry,
                           double ascent, double height);
/* Paints a picture of nat_w x nat_h under the current matrix, inside the clip already set: the box of
 * dw x dh whose matrix was `box`. On screen the resampled pixels are retained (spec/scaled_picture.md). */
void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box,
                      double dw, double dh, int nearest);
void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,
                           double x, double y, double dw, double dh);
int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry,
                   double content_w, int flexed, double *x, double *y, double *dw, double *dh, int *pending);
void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                            double left, double ry, double content_w, double row_h, int flexed);
void video_stop(browser_window *w);
int video_read_frame(browser_window *w);
/* self and csp: the document that holds the video and its policies (NULL: none); scripted: its script named
 * the address, not a <video>. 1: they refuse it. */
int video_play(browser_window *w, const char *m3u8_url, const char *self, const char *csp, int scripted);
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
void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);
int media_bar_press(browser_window *w, double px, double py);
int media_bars_stale(browser_window *w);
int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double y, double wd, double h);
void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, double dh);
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
extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;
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
                         double box_h, cairo_matrix_t *m);
/* An open compositing group of a replaced element (bui_replaced.c); def NULL = none was needed. */
typedef struct repl_fx { const pv_box_def *def; rc_box box; int group; } repl_fx;
int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e,
                  double x, double y, double cw, double ch, repl_fx *fx);
void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);
/* The width a replaced element of a content_w column is sized in: its own edges out, and such that its
 * percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is
 * already the used width a flex container gave it. */
int repl_is_oof_root(const rd_doc *doc, const rd_block *b);
double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);
double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);
void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
                      double size, const rc_ext *x);
void valign_extend_line(const rc_state *s, double *h, double *baseline_off);
void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);
int valign_in_atom(const rc_state *s);
int valign_feed_parent(rc_state *s, const rc_ibox *ib);
double valign_half_ex(const rc_state *s);
void valign_raise_atom(const rc_state *s, rc_ibox *ib);
void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);
void valign_offset_line(rc_layout *L, const rc_state *s);
double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);
double repl_ascent(const rd_block *b, double h, double font_px);
void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y,
                   double ow, double oh, double cb_w);
int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);
int iscroll_container(const pv_box_def *d);
/* Nothing of [top, top + h) is in sight / y is out of sight. */
int iscroll_out_of_view(const rc_view *v, double top, double h);
int iscroll_misses(const rc_view *v, double y);
/* Moves what each scroll container of the laid-out page holds to its offset; 1 when something moved.
 * fresh: the layout was just made. */
int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);
/* What each container leaves in sight, again: something else moved the finished layout. */
void iscroll_views(const browser_window *w, rc_layout *L);
/* Every layout of a page: its own (i = 0, *anchor = -1) and those of its out-of-flow boxes, *dy down. */
size_t page_layout_count(const rc_layout *L);
rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);
/* Moves the sticky boxes to where a window showing [view_top, view_top + view_h) of the page keeps them;
 * 1 when something moved. */
int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);
/* Scrolls the innermost container under the point that can still move by delta: 0 = none, the page's. */
int iscroll_by(browser_window *w, double px, double py, double delta, int animate);
/* The same at once, for box bid of a layout that is not the window's: only the offset is set. */
int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);
void iscroll_step(browser_window *w);
/* Forgets the offsets of the previous document. */
void iscroll_page(browser_window *w);
/* What the content left of an offset asked for: the page never keeps one past its end. */
void iscroll_settle(browser_window *w, const rc_layout *L);
/* n (node, offset) pairs a script asked for. */
void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);
/* Brings [*top, *bottom] of the element the request names into view inside every container around
 * it, and moves both to where that leaves it. 1 when a container moved. */
int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h,
                   double *top, double *bottom);
/* A press on that thumb takes hold of it (1); the pointer then carries it until released. */
int iscroll_press(browser_window *w);
void iscroll_drag_to(browser_window *w);
void iscroll_paint_thumb(cairo_t *cr, browser_window *w);
/* The innermost box under the point (pv_box_def index), or -1. */
int box_at_point(browser_window *w, double px, double py);
int row_owner_block_id(const rc_layout *L, const rc_row *r);
/* The same for the decoration of box block_id: its own clip-path counts, its overflow does not. */
void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id,
                      int stop, const rc_layout *L, double origin, double left);
void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth,
                         const browser_window *w, int block_id, int stop,
                         const rc_layout *L, double origin, double left);
int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);
/* bui_xform.c: the transforms of a box and of those around it. */
enum { FLOW_NOT_RENDERED = 0, FLOW_STILL = 1, FLOW_MOVED = 2 };
int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                double origin, cairo_matrix_t *m);
int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                   double origin, double *px, double *py);
int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f,
                double left, double origin, cairo_matrix_t *m);
void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);
int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left,
                    double origin, double page_w, double y, double h, double ink, double top,
                    double band_h, cairo_matrix_t *m);
int box_forms_stacking_context(const pv_box_def *def);
void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def,
                                    double bx, double by, double bw, double bh);
/* Opacity of the boxes around a flat-painted box or row (bui_stack.c). */
/* bui_fade.c: what is painted takes the opacity of every box around it once. */
#define UI_FADE_REACH 8.0
typedef struct flow_fade { double alpha; int mark; } flow_fade;
/* gui/bui_motion.c (spec/motion.md 4): the clock of CSS animations and transitions. */
void motion_document(browser_window *w);   /* w->doc has just changed */
void motion_forget(browser_window *w);     /* the next document is another page */
int  motion_frame(browser_window *w);      /* what this frame shows; 1 while something moves */
void motion_background(const pv_box_def *def, rc_box *bx);  /* bx with the background def shows now */
double box_alpha_now(const pv_box_def *def);
int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);
int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);
int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);
void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);
int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);
void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);
int bui_group_begin(cairo_t *cr, browser_window *w, int bid);
void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx,
                   double ox, double oy, const bui_mask_ctx *mc);
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def,
                                    const rc_box *mbx, double mox, double moy,
                                    const bui_mask_ctx *mc);
void paint_box_decoration_grouped(cairo_t *cr, browser_window *w,
                                         const rc_box *bx, double ox, double oy);
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L,
                                      const rc_box *bx, double left, double origin,
                                      double content_w, double page_w,
                                      double content_top, double content_h,
                                      int stop, char *row_done);
/* Positioned boxes painted before the flow (bt_behind_count): the first ones of the list. */
size_t behind_count(const browser_window *w, const rc_layout *L);
int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);
double pinned_dy_at(const browser_window *w, int box_index, double pin);
/* The painter's transform of positioned box pb, layout space -> window; *any = 0 when identity. */
int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                      double left, double origin, cairo_matrix_t *m, int *any);
/* (*px, *py) mapped into positioned box pb's untransformed layout space, through the transforms the
 * painter applies to it; 0 when it renders nothing. */
int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb,
                         double left, double origin, double *px, double *py);
/* Whether fragment f (any of line r) belongs to the pass that is painting L (browser_window.frag_pass). */
int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f);
int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r);
int box_within(const rd_doc *doc, int box, int root);
void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub,
                          int anchor, double left, double origin, double page_w,
                          double content_top, double content_h, int only_root);
void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th,
                                 const bt_positioned *pb, double left, double origin,
                                 double content_top, double content_h, double page_w,
                                 int *clip_stack, int *clip_depth, const rc_layout *L);
void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left,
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
/* bui_inspect.c: where node is on the window; 0 when the layout has no box for it. */
int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh);
/* The geometry of a frame document laid out in a bw x bh box, as its painter would. 0 / -1. */
int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out);
/* fw = the private window of the frame `name` of outer's page, able to reach the frames inside it.
 * The caller frees fw->cur_top. */
void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name);
/* The token in a freedom-frame: href, 0 = none. */
int frame_href_token(const char *href);
/* The name (fh_name_url) of the frame a freedom-frame: block shows. 0 when href is not one or this page has no frames. */
int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]);
/* bui_replaced.c: the data: pictures an inline <svg> embeds, when images are allowed; the caller frees each. */
#define SVG_EMBEDDED_MAX 16
int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX]);
/* bui_export.c: a waiting slot for each of those pictures the page has none for. */
void svg_picture_slots(browser_window *w);
void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);
void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh);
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
dom_node_id event_node_at(browser_window *w, double px, double py);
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
/* Cross-Origin-Opener-Policy (spec/resource_gate.md): whether the tab on screen stays linked to the other windows when
 * the document at url, with this policy, replaces its own; and the document taking its place. */
int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);
void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);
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
/* The document the next navigation is asked by, when it is not the page of w (SameSite, Referer).
 * from is borrowed until nav_by(w, NULL, 0). */
void nav_by(browser_window *w, const char *from, int trusted);
int win_background_ticks(browser_window *w, uint64_t now);
int win_drain(browser_window *w);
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
void ext_tabs_sync(browser_window *w);
void ext_action_clicked(browser_window *w, size_t ext);
uint32_t ext_panel_uid(const browser_window *w, size_t ext);

/* Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7). */
int ext_action_count(const browser_window *w);
/* The user invoked ext's action on the page in front: activeTab for that tab (bui_ext.c). */
void ext_grant_active(browser_window *w, size_t ext);
const char *ext_action_name(const browser_window *w, int k);
size_t action_ext(const browser_window *w, int k);
/* The button of toolbar slot k for the tab in front, into v (gui/bui_action.c, spec/ext_action.md). */
void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);
/* The title of the button under the pointer; 0 when there is none. */
int  ext_action_tip(browser_window *w, lp_preview *p);
/* A decoded icon (images_land): 1 when it was one of them. */
int  ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);
void ext_icons_free(browser_window *w);
int ext_panel_action(const browser_window *w);   /* slot of the open popup, -1 none */
void ext_panel_open(browser_window *w, int action);
void ext_panel_close(browser_window *w);
int ext_panel_owns(const browser_window *w, uint32_t uid);
void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);
int ext_panel_timeout(const browser_window *w, uint64_t now);
void ext_panel_step(browser_window *w);
int ext_panel_press(browser_window *w, double px, double py);
void ext_panel_paint(cairo_t *cr, browser_window *w);
int ext_panel_deliver(browser_window *w, fetch_job *j);   /* 1: j was a popup's load */
int ext_panel_fd(const browser_window *w);       /* its worker's completion fd, -1 none */
void ext_panel_async(browser_window *w);
/* Input over the open popup; 1 when it was the popup's. */
int ext_panel_release(browser_window *w, double px, double py);
int ext_panel_motion(browser_window *w, double px, double py);
int ext_panel_wheel(browser_window *w, double px, double py, double delta);
int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);   /* text NULL: released */
int ext_panel_editing(const browser_window *w);  /* an element of it holds the focus */
int ext_panel_cursor(const browser_window *w);   /* css_cursor under the pointer, -1 when not over it */
/* Loads an extension page beside the page on screen (bui_fetch.c); takes html. 0, or -1. */
int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);
void gui_load_free(gui_load *g);

/* A document shown beside the page (gui/bui_pane.c). */
typedef struct doc_pane doc_pane;
typedef struct doc_hit { dom_node_id node; int box; const char *href; int cursor; } doc_hit;   /* href borrowed */
doc_pane *pane_new(int view_w, int view_h);
void pane_free(doc_pane *p);
void pane_set_fonts(doc_pane *p, pgl_fonts *f);  /* takes f (NULL ok) */
int  pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx,
              dom_node_id focus);
int  pane_ready(const doc_pane *p);
void pane_focus(doc_pane *p, dom_node_id focus);
dom_node_id pane_focused(const doc_pane *p);
void pane_caret(doc_pane *p, int delta, int edge);
int  pane_height(const doc_pane *p);
cairo_surface_t *pane_paint(doc_pane *p);
void pane_hit(doc_pane *p, double x, double y, doc_hit *out);
int  pane_wheel(doc_pane *p, double x, double y, double delta);   /* 1 = something moved */
void pane_geometry(const doc_pane *p, jg_table *g);
void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
                double origin, double left, double content_w, double scroll, doc_hit *out);
void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin,
                      double content_w, double page_w);
/* The node under (lx, ly) of a view laid out at bw x bh (the frame/panel hit-test). */
void ext_window_gone(browser_window *w, uint32_t uid);
int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);
void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);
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
/* gui/bui_measure.c: the page as a load script finds it, laid out (spec/js_geom.md 11). measure_page
 * is the load thread's tab_layout_fn over its fetch_job, measure_here the window's own over a
 * measure_local, for a load it runs itself; the other two answer the former. */
typedef struct measure_local { browser_window *w; const gui_load *load; } measure_local;
int measure_here(void *ctx, const pv_view *view, jg_table *out);
int measure_page(void *ctx, const pv_view *view, jg_table *out);
/* fh_layout_fn: a frame's document in the box the page gives it. ctx is the write end of the window's fetch pipe. */
int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out);
void measure_answer(browser_window *w, struct layout_ask *a);
/* 0 when the navigation j measures for is over. */
int measure_wanted(const fetch_job *j);
void measure_drop(struct layout_ask *a);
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
void freebug_geometry_sent(browser_window *w);
void freebug_idle(browser_window *w);
void freebug_touch_page(browser_window *w);
/* The debugger (bui_debug.c, spec/debugger.md). */
int  debug_fd(const browser_window *w);            /* poll it, then debug_wake; -1 = none */
void debug_wake(browser_window *w);
void debug_idle(browser_window *w);                /* once per turn of the loop */
void debug_reload(browser_window *w);              /* the page again, stoppable from its first script */
void debug_watch(browser_window *w, int open);     /* Freebug opened or closed: with it closed nothing stops */
int  debug_is_on(const browser_window *w);
void debug_arm(browser_window *w, tab *t);         /* before t loads */
void debug_on_screen(browser_window *w, const tab *t);   /* only this page stops; any other goes on */
const char *debug_stopped(const browser_window *w);   /* what a stopped script shows, NULL = none is */
void debug_answer(browser_window *w, int cmd, const char *text, size_t n);   /* DBG_CMD_* */
int  debug_key(browser_window *w, xkb_keysym_t sym, int shift);              /* 1 = it was one of its keys */
int  debug_has_break(const browser_window *w, const char *file, size_t flen, int line);
int  debug_toggle_break(browser_window *w, const char *file, size_t flen, int line);   /* 0, or -1: refused */
void freebug_debug_changed(browser_window *w, int was_stopped);
/* Opens the HTML panel on the element of a page handle and outlines it. */
void freebug_inspect(browser_window *w, dom_node_id node, double x, double y);
/* The element at (x, y) without picking it. 0 = done. */
int  freebug_peek(browser_window *w, dom_node_id node, double x, double y);

/* The picked element on the page (bui_inspect.c). motion/press: 1 = the pointer was the picker's. */
void set_cursor(browser_window *w, int kind);
void inspect_reset(browser_window *w);
void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label);
void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label);
void inspect_pick_mode(browser_window *w, int on);
int  inspect_motion(browser_window *w, double x, double y);
int  inspect_press(browser_window *w, double x, double y);
void inspect_paint(cairo_t *cr, browser_window *w);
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

/* --- <input type=file> (bui_files.c, spec/js_blob.md) --- */
void files_forget(ui_input_state *st);
void files_move(ui_input_state *to, ui_input_state *from);
void files_press(browser_window *w, const rd_block *b);                       /* the user pressed the control */
void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);  /* TAB_WS_FILES of a window on screen */
int  files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);   /* owned body; -1 a file did not read or fit */
double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);
void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width,
                 double baseline, double height);
/* The named, successful controls of rep's form: at most UI_FORM_FIELDS_MAX. picked[i]: owned value or NULL. */
size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);
void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);

/* --- The file panel (bui_picker.c, spec/file_picker.md) --- */
#define PICKER_MAX_FILES 256u
/* Told once per panel: the absolute paths chosen (borrowed), n = 0 when it was cancelled. */
typedef struct picker_for { uint32_t uid; uint64_t doc; int node; } picker_for;   /* the page control that asked */
typedef void (*picker_done)(browser_window *w, const picker_for *who, char **paths, size_t n);
void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi,
                 picker_done done, const picker_for *who);   /* who NULL: the window itself */
void picker_cancel(browser_window *w);
void picker_free(browser_window *w);
int  picker_shown(const browser_window *w);
int  picker_press(browser_window *w, double x, double y, int ctrl, int shift);   /* 1: the panel's */
int  picker_hover(browser_window *w, double x, double y);                        /* css_cursor, -1 none open */
int  picker_wheel(browser_window *w, double delta);
int  picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);
void picker_paint(cairo_t *cr, browser_window *w);
void open_file_dialog(browser_window *w);

/* --- The open list of a <select> (bui_select.c, spec/select_menu.md) --- */
/* The visible rows of an options string; *out is the caller's to free. */
size_t select_rows(const char *opts, sm_opt **out);
void select_open(browser_window *w, const rd_block *b);                 /* a control of the page */
void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);
void select_close(browser_window *w);
/* Space, Enter or a vertical arrow on the page's focused select opens it: 1 when it did. */
int  select_open_focused(browser_window *w, xkb_keysym_t sym);
/* Each returns 1 when the open list took the event. */
int  select_press(browser_window *w, double x, double y);
int  select_release(browser_window *w);
int  select_motion(browser_window *w, double x, double y);
int  select_wheel(browser_window *w, double delta);
int  select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);
void select_paint(cairo_t *cr, browser_window *w);
/* The popup's page hears that option of its select node was picked. */
void ext_panel_select(browser_window *w, dom_node_id node, int option);
/* The select node of a pane, or NULL, and its rectangle in the pane. */
const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);

/* --- The right-click menu (bui_pagemenu.c, spec/page_menu.md) --- */
void pagemenu_open(browser_window *w, double x, double y, int force);   /* the right button went down */
void pagemenu_release(browser_window *w, double x, double y);           /* ...and up */
void pagemenu_allowed(browser_window *w, int prevented);                /* the page answered its contextmenu */
int  pagemenu_step(browser_window *w, uint64_t now);                    /* ms until an unanswered one opens, or -1 */
void pagemenu_close(browser_window *w);
int  pagemenu_shown(const browser_window *w);
/* Each returns 1 when the open menu took the event. */
int  pagemenu_press(browser_window *w, double x, double y);
int  pagemenu_motion(browser_window *w, double x, double y);
int  pagemenu_key(browser_window *w, xkb_keysym_t sym);
void pagemenu_paint(cairo_t *cr, browser_window *w);
/* The picture painted at a point, or NULL. */
const rd_block *image_at_point(browser_window *w, double px, double py);
/* Puts the keyboard in a text control of the page; was: the node that had it. */
void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);
void clipboard_copy(browser_window *w);
void clipboard_cut(browser_window *w);
void clipboard_paste(browser_window *w);
/* Downloads url for the user, from this page: its own request, the load in flight is not touched. */
void save_url_as(browser_window *w, const char *url);
/* The extension behind toolbar button k, or (size_t)-1. */
size_t action_ext(const browser_window *w, int k);
/* The user chose an item an extension put in the menu. */
void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);

#endif /* FREEDOM_BUI_SHARED_H */
