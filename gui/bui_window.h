/*
 * bui_window — types shared by the GUI units: the window, tabs, loads and the
 * network context. Internal to gui/: not a public contract (those live in include/).
 */

#ifndef FREEDOM_BUI_WINDOW_H
#define FREEDOM_BUI_WINDOW_H


#include "resource_gate.h"
#include "smooth_scroll.h"
#include "inner_scroll.h"
#include "anchor.h"
#include "scroll_req.h"
#include "group_index.h"
#include "browser.h"
#include "block_flow.h"
#include "table_layout.h"
#include "box_style.h"
#include "box_tree.h"
#include "compositor.h"
#include "blur_cache.h"
#include "mask_cache.h"
#include "exact_key.h"
#include "box_blur.h"
#include "text_case.h"
#include "line_break.h"
#include "css.h"
#include "svg_paint.h"
#include "svg_render.h"
#include "css_color.h"
#include "data_url.h"
#include "download.h"
#include "frame_clock.h"
#include "freebug.h"
#include "fb_panes.h"
#include "fb_cmdline.h"
#include "identity.h"
#include "about_page.h"
#include "app_menu.h"
#include "select_menu.h"
#include "settings_page.h"
#include "bookmark_page.h"
#include "bookmark_io.h"
#include "ext_install.h"
#include "hostblock.h"
#include "hostedit.h"
#include "site_lists.h"
#include "image_decode.h"
#include "js_policy.h"
#include "link_nav.h"
#include "media_decoder.h"
#include "canvas_text.h"
#include "media_frames.h"
#include "media_pcm.h"
#include "mse_player.h"
#include "net_realm.h"
#include "pdf_export.h"
#include "prefetch.h"
#include "csp_request.h"
#include "webext_store.h"
#include "webext.h"
#include "ext_api.h"
#include "ext_host.h"
#include "ext_msg.h"
#include "ext_inject.h"
#include "prefs.h"
#include "profile.h"
#include "cached_fetch.h"
#include "lazy_load.h"
#include "wl_guard.h"
#include "shm_slots.h"
#include "render_doc.h"
#include "render_policy.h"
#include "request_policy.h"
#include "text_shape.h"
#include "webfont.h"
#include "webfont_load.h"
#include "textfield.h"
#include "find_text.h"
#include "site_panel.h"
#include "nav_token.h"
#include "load_status.h"
#include "popup_link.h"
#include "box_hit.h"
#include "img_memo.h"
#include "image_loader.h"
#include "page_load.h"
#include "page_load.h"
#include "msg_port.h"
#include "frame_broker.h"
#include "doc_title.h"
#include "webcaps.h"
#include "host_conf.h"
#include "css_gradient.h"
#include "css_mask.h"
#include "css_values.h"
#include "ui.h"
#include "url.h"
#include "zoom.h"

#include <math.h>
#include <sys/random.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <poll.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <errno.h>
#include <signal.h>
#include <fcntl.h>
#include <limits.h>
#include <pthread.h>

#include <wayland-client.h>
#include <wayland-cursor.h>
#include <cairo/cairo.h>
#include <cairo/cairo-pdf.h>
#include <fontconfig/fontconfig.h>
#include <xkbcommon/xkbcommon.h>

#include "xdg-shell-client-protocol.h"
#include "xdg-decoration-client-protocol.h"

#include "browser_ui_internal.h"

/* Chrome geometry lives in chrome_layout (spec/chrome_layout.md): one source of
 * truth for the painter (gui/bui_chrome.c) and every pointer hit-test. */
#define UI_TOOLBAR_H   CHL_TOOLBAR_H
#define UI_MARGIN      6.0
#define UI_BTN_LEFT    0x110  /* BTN_LEFT */
#define UI_BTN_MIDDLE  0x112  /* BTN_MIDDLE */
#define UI_ACTIVATION_MS 5000u /* how long a press or a key lets the page act for the user (Firefox) */
#define UI_DBLCLICK_MS 450u    /* two presses closer than this are one double click */
#define UI_BTN_RIGHT   0x111  /* BTN_RIGHT */
/* Left indent (px) per UA-padded list level: the HTML UA sheet gives ul/ol
 * `padding-inline-start: 40px` (HTML rendering 15.3.7). A level whose padding the
 * author declared does not count (page_view), its padding goes through the box model. */
#define UI_LIST_INDENT 40.0
/* A disc, circle or square marker in em, as Firefox draws it: its size, and its centre before the text
 * and above the baseline. */
#define UI_BULLET_SIZE   0.33
#define UI_BULLET_CENTRE 0.68
#define UI_BULLET_RISE   0.29
#define UI_BULLET_STROKE 0.022

/* The vertical scrollbar, over the content's right edge: it takes no width from the page. */
#define UI_SCROLLBAR_W   12.0  /* open, under the pointer; also what a press on it covers */
#define UI_SCROLLBAR_THIN 4.0  /* closed: only the thumb */
#define UI_SCROLLBAR_MIN 28.0  /* minimum thumb height so it stays grabbable */
#define UI_ISCROLL_W     10.0  /* overlay thumb of a scroll container inside the page */
#define UI_SCROLLBAR_PAD 2.0   /* inset of the thumb inside the track */

/* Border band (px) that starts an interactive window resize when dragged, used
 * only with client-side decorations (the compositor handles edges under SSD). */
#define UI_RESIZE_MARGIN 6.0

/* The pointer cursor size (the application menu geometry lives in app_menu.h). */
#define UI_CURSOR_SIZE  24     /* themed cursor size in px (XCURSOR_SIZE default) */
#define UI_TOAST_PAD    8.0    /* padding inside the toast banner */
#define OMNI_MAX_SUGG   6      /* max omnibox autocomplete rows shown */
#define UI_OMNI_ROW_H   24.0   /* height of one omnibox suggestion row */
#define UI_TWO_PI       6.28318530717958647692 /* radians of a full circle (busy clock) */

/* Form control geometry: inner padding of a text box, the preferred text-box width
 * (clamped to the content width), and the horizontal padding of a button. */
#define UI_PLACEHOLDER_OPACITY 54   /* percent, Firefox ::placeholder */
/* A text field's width: size characters (20 by default) of the font's average advance c, in whole
 * pixels, plus 2c - 4 (Gecko caps the widest glyph at 2c); a textarea adds its scrollbar. */
#define UI_FIELD_COLS        20.0
#define UI_FIELD_AVG_ADVANCE 0.58
#define UI_FIELD_AVG_SERIF   0.595
#define UI_AREA_ROWS         2
#define UI_AREA_SCROLL_W     12.0
#define UI_COLOR_H       20.0  /* the swatch of an <input type=color> whose box says no height */
#define UI_TICK_SIZE     13.0  /* checkbox and radio */
#define UI_FIELD_RADIUS  2.0   /* corners of the native frame */
#define UI_SELECT_PAD_L  5.0
#define UI_SELECT_ARROW_W 25.0
#define UI_SELECT_BOX_ARROW_W 18.0   /* the same inside a box that carries the padding */
#define UI_SELECT_CHEVRON_W 8.0
#define UI_INPUT_PAD     3.0   /* Firefox field: 1px border + 2px padding */
/* The form-control font: Firefox's `font: -moz-field` is 13.333px whatever the
 * page's body size (HTML Rendering 15.5.x via the UA sheet). */
#define UI_CONTROL_FONT  13.333   /* the UA size; an author size wins (control_font) */
/* The default width of a text field: Firefox's `size=20` field at its 13.33px
 * control font, measured border box (180px). ONE value for both the width a flex
 * item reserves and the width the field paints -- they were 175 and 360, so a
 * measured item overflowed its own slot. A real intrinsic-width model (size, font)
 * is roadmap R11. */
#define UI_INPUT_MEASURE_W 180.0
#define UI_INPUT_WIDTH   UI_INPUT_MEASURE_W
#define UI_BUTTON_HPAD   7.0   /* Firefox button: 6px padding + 1px border */
#define UI_FORM_FIELDS_MAX 64  /* matches FM_MAX_FIELDS; cap gathered controls */

/* Link/author text-decoration geometry, expressed relative to the run's font so it
 * scales with heading-sized text. Underline offset is below the baseline; the
 * line-through sits over the x-height and the overline above the ascent. */
#define UI_UNDERLINE_OFFSET 0.12
#define UI_UNDERLINE_THICK  1.0
#define UI_STRIKE_OFFSET    0.32   /* above the baseline (≈ through the x-height) */
#define UI_OVERLINE_OFFSET  0.78   /* above the baseline (≈ at the ascent) */

/* Largest text slice measured/drawn at once (one word, or one clipped label).
 * Words longer than this are still placed, just measured up to the cap. */
#define UI_SLICE_MAX 512

/* Which host list a UI_MENU_HOSTADD item edits (carried in the item's theme_val). */
enum { PANEL_NONE = 0, PANEL_SETTINGS, PANEL_BOOKMARKS };   /* config_page */
enum { HOSTLIST_BLOCK = 0, HOSTLIST_ALLOW = 1, HOSTLIST_JS = 2 };
#define AA_QUEUE_MAX 32   /* hosts queued per load; the rest are caught on the next one */

/* Toolbar control under the pointer, for the hover highlight (the same affordance
 * links already get). */
/* The chrome part under the pointer, packed with its tab: (tab + 1) << 8 | chl_part.
 * One integer so a hover that moves between tabs (same part) still repaints. */
typedef int ui_hot;
#define UI_HOT_NONE 0
#define UI_HOT_PART(h) ((chl_part)((h) & 0xff))
#define UI_HOT_TAB(h)  (((h) >> 8) - 1)

/* Live editable state for one form text control, aliasing a block of the current
 * rd_doc (not owned; valid until the doc is replaced). The field carries the value
 * the user is editing; submission reads it back. */
/* A field's text area: its top left, its size, and the metrics of its font. */
typedef struct field_box { double x, y, w, h, lh, asc; } field_box;

typedef struct ui_input_state {
    const rd_block *blk;   /* the RD_INPUT block (aliases w->doc) */
    tf_field        field; /* live editable value */
    int             checked; /* live state of a checkbox / radio (seeded from the markup) */
    int             choice;  /* option the user picked in a select, -1 = the document's */
    /* bui_field: the last painted text area (window pixels), its scroll, and its visual lines. */
    field_box       at;
    double          sx, sy;
    size_t         *rows;    /* where each starts (owned); valid for rows_gen/rows_w/rows_em */
    size_t          nrows;
    unsigned        rows_gen;
    double          rows_w, rows_em;
    size_t          seen;    /* the caret the scroll last followed */
    unsigned        seen_gen;
    char          **files;   /* a file input's: the paths the user picked (owned) */
    size_t          nfiles;
    char           *file_label; /* what it shows (owned), NULL: none selected */
    double          goal;    /* the x a run of Up / Down keeps, -1 none */
} ui_input_state;

/* Hard cap on the response body of an image subresource (a PNG/JPEG; the decoder
 * bounds the decoded pixels further). Keeps a hostile server from streaming forever. */
#define UI_IMAGE_MAX_BODY ((size_t)(8u * 1024u * 1024u))

/* The browser's controls of one media element of the page's engine, as painted. */
#define UI_MAX_MEDIA_BARS 32
typedef struct ui_media_bar {
    dom_node_id node;
    vcl_rect    rect;              /* window coordinates */
    vcl_geom    geom;
    int         audio, playing, shown, volume;
    long        second;
    double      total_s;
} ui_media_bar;

/* A decoded image for one RD_IMAGE block of the current doc. surface owns the
 * pixels (ARGB32) and is NULL when the image was blocked, not fetched, or could
 * not be decoded (the placeholder is drawn instead). nat_w/nat_h are the natural
 * pixel dimensions. The block aliases w->doc (not owned). */
enum { IMG_SETTLED = 0, IMG_DEFERRED = 1, IMG_ASKED = 2 };   /* ui_image / ui_bg_image.deferred */

/* href is an OWNED copy of the image's URL, not a pointer into w->doc (fixed
 * 2026-07-16): a worker result applied outside a fresh navigation (a click, or a
 * JS timer firing via OP_TICK -- see apply_click_result) rebuilds w->doc WHOLESALE
 * from scratch without re-running load_images, so any rd_block* recorded here
 * would immediately dangle and, worse, silently stop matching ANY block in the
 * new doc (find_image compared pointer identity) -- every already-decoded image
 * would revert to its placeholder on the very next repaint even though nothing
 * about the image actually changed. Matching by URL content instead is stable
 * across a doc rebuild with no re-fetch needed (the decoded surface is reused
 * as-is): a JS timer firing seconds into a page like an ad-heavy anime-streaming
 * site is exactly the case this fixes. */
typedef struct ui_image {
    char            *href;
    cairo_surface_t *surface;
    int              nat_w, nat_h;
    int              deferred;   /* IMG_DEFERRED: not asked for yet; IMG_ASKED: image_loader has it */
    int              box_w, box_h;   /* a live frame: the box it was last painted in = its viewport; 0 = none yet */
} ui_image;

/* A decoded CSS background-image for one box of the current doc (2026-07-16).
 * Same shape as ui_image and the same reasoning applies: url is an OWNED copy
 * (not a pv_box_def* into w->doc), so it survives a doc rebuild that does not
 * re-run load_bg_images. surface NULL means blocked/unset/failed (paint as if
 * there were no background-image at all, no placeholder: it is decoration, not
 * content with alt text, matching real-browser behaviour for a failed
 * background). */
typedef struct ui_bg_image {
    char             *url;
    cairo_surface_t  *surface;
    int               nat_w, nat_h;
    int               deferred;   /* as ui_image; a background waits for its box to near the viewport */
    int               box;        /* pv_box_def index that names this image (for the near-viewport test) */
} ui_bg_image;

/* Maximum concurrent tabs. Bounded so the per-tab snapshot array is a fixed,
 * auditable size (no unbounded growth from a hostile page opening tabs; this
 * browser never opens a tab on a page's behalf anyway). */
#define UI_MAX_TABS 16

/* One tab's complete per-page state: everything that must persist when the tab is
 * not the foreground one. The browser_window keeps the ACTIVE tab's copy in its own
 * fields (so the 200+ render/event call sites stay unchanged); tab_save/tab_restore
 * move this set in and out of the slot array on a switch. All owned pointers are
 * transferred by value (no deep copy, no free): exactly one of {live window field,
 * inactive slot} owns each allocation at any time. */
/* The live page of a tab (spec/popup_link.md 1): its confined JS worker and everything that
 * belongs to that realm. The foreground tab's lives in browser_window.live; a parked tab keeps its
 * own in tab_ctx.live, so leaving a tab no longer kills its scripts (an OAuth opener must still
 * be alive when its popup answers). */
#define UI_FACES_MAX ((size_t)2 << 20)   /* bytes of script-made @font-face text waiting */

typedef struct page_live {
    struct mo_state   *motion;     /* its CSS animations and transitions, NULL until something moves */
    struct tab        *tab_worker; /* forward-declared; tab.h is included further down */
    iq_queue        inputs;        /* events the page has not seen yet (spec/input_queue.md) */
    uint64_t        key_wait_ms;   /* when the page was last asked about a key, 0 = answered */
    iq_item         input_now;     /* the one its worker is handling, for its default action */
    pgl_fonts      *fonts;         /* the page's web fonts, re-registered when it comes back on screen */
    char           *faces;         /* @font-face text scripts brought in, not looked at yet */
    size_t          faces_len;
    struct il_loader *imgs;        /* this page's images, fetched and decoded off this thread */
    size_t          imgs_pending;
    struct gui_net_ctx *net_ctx;   /* the live page's deferred-XHR context (owned by tab_worker) */
    fb_buffer          console;    /* captured console.* output + uncaught errors (Freebug) */
    uint64_t    js_tick_due_ms;   /* absolute now_ms() deadline, 0 = none */
    int         js_tick_elapsed;  /* virtual ms to advance when the tick fires */
    int         js_ticks_left;    /* remaining ticks for this page load */
    /* Mouse event dispatch (Phase 1.2): the DOM node under the pointer, DOM_NODE_NONE = none. */
    dom_node_id mouse_hover_node;
    /* Last geometry handed to the page's JS (spec/js_geom.md). */
    uint64_t geom_hash;
    uint64_t geom_page_ms;
    uint64_t geom_sent_ms;
    int      geom_w, geom_h;     /* the viewport it was measured in */
    /* The page's WebSockets (trusted host only), held on this side (spec/ws_hub.md). */
    struct wh_hub *ws_hub;   /* forward-declared; ws_hub.h is included further down */
    /* The page's iframes (trusted host only), routed by frame_host (spec/frame_broker.md).
     * Messages bound for the top document wait in frame_q until the call that produced them
     * returns. */
    struct fh_host *frames;
    msp_hub        *mse;             /* what its MediaSources play (spec/mse.md); one reference */
    uint64_t        mse_paint_ms, mse_paint_cost_ms;   /* repaint pacing of its pictures */
    uint64_t        frames_due_ms;   /* absolute now_ms() of the next frame tick, 0 = none */
    unsigned        frames_gen;      /* fh_generation the <iframe> boxes were last painted at */
    size_t          frames_con;      /* frame console entries Freebug last saw */
    uint64_t        frames_last_ms;  /* when the frames were last ticked */
    /* A press that began inside a frame captures the pointer there until the release (as in
     * Firefox): its moves and its release go to that frame, frame-local. */
    struct { int active, moved; uint32_t uid; dom_node_id node;
             double x0, y0, sx, sy, px, py; } fcap;
    char           *frame_want[FC_FRAME_IMG_MEMO_ENTRIES];  /* images of frames already asked for, landed or not */
    size_t          frame_wantn;
    imc_cache      *frame_imgs;      /* decoded images of this page's frames (spec/img_memo.md) */
    uint32_t        fkey_uid;        /* the frame holding the keyboard (its last press), 0 = none */
    dom_node_id     focus_seen;      /* 1 + the focused element of the page's last reply, 0 = none */
    int             js_edit_focus;   /* the page's focused element is a text control (last key echo) */
    struct { uint32_t uid; dom_node_id node; uint64_t last_ms; } fhov;   /* frame under the pointer */
    char           *frame_q[32];
    size_t          frame_qn;
    uint32_t        uid;             /* stable tab identity (tabs reorder; spec/popup_link.md) */
    uint64_t        doc_gen;         /* documents this tab has shown (ext_tabs_sync) */
    rsg_coop_policy coop;            /* of its document (spec/resource_gate.md); a popup starts with its opener's */
    int             coop_fresh;      /* no document has replaced the blank one it was opened with */
    char            coop_origin[RQM_ORIGIN_MAX];
    int             script_opened;   /* opened by window.open: window.close() may close it */
} page_live;

typedef struct tab_ctx {
    browser_state   bs;          /* history, URL bar, page text/title, exceptions */
    rd_doc         *doc;         /* structured render, or NULL (text mode) */
    rdp_caps        caps;        /* per-tab render capabilities (images/CSS/JS) */
    double          scroll, content_total_h;
    isc_table       iscroll;     /* offsets of its scroll containers */
    int             config_page; /* PANEL_*: the native panel it shows */
    ui_input_state *inputs; size_t input_count; int focused_input;
    ui_image       *images; size_t image_count;
    ui_bg_image    *bg_images; size_t bg_image_count;
    char           *cur_html; size_t cur_html_len; char *cur_top; char *cur_csp; int cur_rpolicy, cur_inline;
    int             conn_known, conn_downgrade; /* transport of cur_html (identity badge) */
    char            conn_tls[24], conn_group[48]; /* negotiated TLS version / KE group */
    int             loading;
    int             asleep;      /* its page was closed by the lock (tab_sleep) */
    nt_token       *nav;   /* this tab's network navigation in flight (spec/nav_token.md) */
    struct fetch_job *ready; /* its result, arrived while the tab was parked; shown on return */
    char            ready_title[256]; /* <title> of `ready` (spec/doc_title.md), "" = none */
    const char     *hover_href; /* aliases doc; moves with it */
    int             hover_cursor; /* css_cursor resolved at the pointer, moves with hover_href */
    page_live       live;        /* its JS realm, alive while parked */
} tab_ctx;

#include "hls.h"
#include "audio_sink.h"
#include "video_controls.h"

/* What started a navigation: the user's own typing, a gesture on the page, or its script. */
typedef enum { NAV_TYPED = 0, NAV_LINK, NAV_SCRIPT } nav_cause;

typedef struct browser_window {
    struct wl_display    *display;
    struct wl_registry   *registry;
    struct wl_compositor *compositor;
    struct wl_shm        *shm;
    struct xdg_wm_base   *wm_base;
    struct wl_seat       *seat;
    struct wl_pointer    *pointer;
    struct wl_keyboard   *keyboard;

    struct wl_surface    *surface;
    struct xdg_surface   *xdg_surface;
    struct xdg_toplevel  *xdg_toplevel;

    int width, height;
    int configured;
    int running;
    int redraw_pending;
    hc_store *http_cache;   /* sealed HTTP cache + redirect memory (NULL = off) */
    mkc_cache *mask_cache;  /* blurred box-shadow masks retained across frames (NULL = off) */
    bbc_cache *blur_cache;  /* blurred groups and backdrops, the same way */
    /* The layout retained across frames (spec/exact_key.md): lc_layout was laid out for the
     * inputs lc_key observed; a frame whose observed inputs are byte-identical paints it.
     * doc_serial advances on every reassignment of doc (set_doc), so a new document that
     * lands at the address of a freed one never matches. */
    struct rc_layout *lc_layout;
    ek_key            lc_key, lc_probe;
    uint64_t          doc_serial;
    const void       *blend_doc;      /* the document blend_any was read from (doc_blends) */
    uint64_t          blend_serial;
    int               blend_any;
#define UI_FADE_MAX 64
    int               fade_open[UI_FADE_MAX];   /* the boxes whose compositing group is open (bui_fade.c) */
    int               nfade_open;
    wl_guard *wl_guard;     /* drains the Wayland socket while this thread is busy */

    /* Double buffer (spec/shm_slots.md): the page is repainted whole every frame, so painting
     * into a buffer the compositor still reads shows half a frame (a video flickered). The
     * fields below alias the slot being painted; slot[i] is BUSY from commit to `release`. */
    struct {
        struct wl_buffer *buf;
        void             *data;
        cairo_surface_t  *surf;
    } slot[SS_COUNT];
    ss_state          ss;
    int               redraw_wanted;   /* a repaint was deferred: both buffers were held */
    /* Render-to-idle timing (spec/parity.md "Timing"): FREEDOM_GUI_TIMING=path makes the REAL
     * window write how long it took, from the navigation request to the last paint of a quiet
     * page. Same code path as a user's session; nothing is measured in a separate mode. */
    char              timing_path[512];
    int               timing_done;
    int               gui_eval_done;   /* FREEDOM_GUI_EVAL already ran for this window */
    uint64_t          nav_start_ms;    /* first navigation requested */
    uint64_t          last_paint_ms;   /* last frame committed */
    uint64_t          first_doc_paint_ms; /* first frame committed with the page's document */
    uint64_t          idle_paint_ms;   /* last_paint_ms when the page was first seen idle */
    uint64_t          idle_seen_ms;
    char              as_host[256];    /* FREEDOM_AS_HOST: policy host for a local file (corpus) */
    struct wl_buffer *buffer;
    void             *shm_data;
    size_t            shm_size;
    cairo_surface_t  *cairo_surface;

    struct zxdg_decoration_manager_v1  *deco_mgr;
    struct zxdg_toplevel_decoration_v1 *deco;
    int use_csd;

    double ptr_x, ptr_y;

    browser_state bs;
    int url_bar_focused;
    /* Omnibox autocomplete: allow.conf treated as a favorites list. `favorites` holds
     * the concatenated allow.conf bodies (loaded at startup, refreshed on edit);
     * omni_sugg/omni_sugg_n are the live matches for what is typed; omni_sel is the
     * highlighted row (-1 = none). The matching is the pure he_suggest. */
    char  *favorites;
    char   omni_sugg[OMNI_MAX_SUGG][HE_MAX_HOST + 1];
    int    omni_sugg_n;
    int    omni_sel;

    /* Persisted profile (Hito 10): preferences + bookmarks + history, sealed to
     * the config dir via profile (AEAD, per-device key). profile_rw is 1 only
     * when the profile opened AND authenticated; otherwise saves are disabled so
     * a foreign/corrupt prefs.bin is never clobbered (session stays memory-only). */
    prefs_state prefs;
    profile_ctx profile;
    int         profile_rw;
    bm_tree    *bookmarks;       /* bookmarks.bin of the profile (spec/bookmarks.md 2) */
    int         bookmarks_rw;    /* 0: that file is not ours to write; the session is memory-only */

    ui_theme  theme;
    int       theme_mode;  /* ui_theme_mode selected in the options menu */
    int       zoom_pct;    /* page zoom percentage (window-level; see zoom.h) */
    int       force_theme; /* ignore author fg/bg colors, use the theme (reading) */
    int       reader;      /* distraction-free mode: drop boilerplate + author CSS, wide margins */
    int       asleep;    /* tab_ctx.asleep of the tab in front */
    int       loading;   /* a network request is in flight (busy clock shown) */
    ui_hot    hot;       /* chrome part under the pointer, or UI_HOT_NONE */
    char      tab_labels[UI_MAX_TABS][160]; /* fallback tab titles (chl_tab_fallback_title) */
    /* Background link opens from one tab line up after it in opening order (Firefox): the
     * tab they came from, how many so far, and the tab count right after the last one (any
     * other open/close/switch in between restarts the run). */
    int       bg_open_from, bg_open_n, bg_open_count;
    int       menu_hot_row; /* application-menu row under the pointer / keyboard focus, or -1 */
    am_part   menu_hot_part; /* which part of that row (the zoom buttons) */
    rd_doc   *doc;      /* structured render of the current page; NULL => text mode */
    rdp_caps  caps;     /* per-page render capabilities (images off by default) */
    slt_store sites;    /* the user's own lists and where they live (spec/site_lists.md) */
    hb_set   *hosts;    /* /etc/hosts-format blocklist + allowlist; consulted pre-fetch */
    hb_set   *js_hosts; /* js.conf allowlist (HB_LIST_ALLOW): hosts permitted to run JS */
    wxs_store *webext;  /* the user's WebExtensions, read-only (spec/webext.md); replaced by ext_reload */
    wxs_store **webext_retired;   /* stores replaced by ext_reload: loads and frames may still read them, */
    size_t      n_webext_retired; /* so they live until the window closes (spec/ext_install.md) */
    int        ext_hops;  /* webRequest redirects of the navigation in flight (WR_MAX_REDIRECTS) */
    xh_group  *xhosts;  /* their backgrounds, one thread + worker each (spec/ext_background.md) */
    il_loader *icon_loader; /* icons of the extensions' buttons (gui/bui_action.c) */
    imc_cache *icons;
    xj_table  *xinj;    /* executeScript waiting for its windows (spec/ext_inject.md) */
    xm_router *xmr;     /* runtime messages in flight between pages and backgrounds */
    xa_state  *xapi;    /* storage, registrations, rulesets: the APIs that outlive a worker */
    struct xpn_list *ext_pins; /* what was installed under each id (spec/ext_install.md), NULL until needed */
    int        ext_pins_ro;   /* their sealed file did not open: never written over this session */
    uint64_t   xp_dirty;      /* extensions whose storage.local/sync changed since the last save */
    uint64_t   xp_off;        /* extensions whose sealed file did not open: never written this session */
    uint64_t   xp_last_ms;    /* when the storage was last saved (spec/ext_background.md 4b) */
    int       impersonate_optin; /* user opt-in: FREEDOM_IMPERSONATE=1, --impersonate or the settings panel */
    jsp_mode  js_mode;  /* global JS policy (Secure by Default: JSP_ALLOWLIST) */
    nr_config net_cfg;  /* Tor/I2P routing (Privacy by Default: opt-in, off by default) */
    char      tor_addr[64];  /* Tor SOCKS5h proxy "host:port" (default 127.0.0.1:9050) */
    char      i2p_addr[64];  /* I2P HTTP proxy "host:port" (default 127.0.0.1:4444) */
    double    scroll;   /* content scroll offset in pixels */
    double    pin_dy;   /* during a window frame: the scroll a viewport-pinned (position:fixed)
                         * box adds back to its origin; 0 outside paint_structured (PNG/PDF) */
    double    content_total_h;  /* full height of the laid-out content, cached each paint */
     int       maximized;        /* toplevel currently maximized (from xdg states) */
     int       fullscreen;       /* toplevel currently fullscreen */
     int       fs_user, fs_video, fs_reveal, fs_seen;  /* F11 asked; the video fills it; chrome shown; compositor agreed */
     int       fs_back_w, fs_back_h;                   /* the window's size before it */
     uint32_t  fs_page_uid;                            /* the page that asked, 0 = none (spec/fullscreen.md) */
     int       fs_answer;                              /* its request, answered once the page has its new size */
     uint64_t  fs_asked_ms, resize_ms;                 /* when; and when the window last changed size */
     int       resize_w, resize_h;
     uint64_t  fs_page_doc;
     int       scroll_hot;       /* the scrollbar was last painted open */
     int       dragging_scroll;  /* the scrollbar thumb is being dragged */
    double    scroll_grab_dy;   /* pointer offset within the thumb at drag start */
    int       pending_g;        /* a 'g' was pressed; a second one scrolls to the top (vim gg) */
    /* Scroll containers inside the page (spec/inner_scroll.md): their offsets, the page they belong
     * to, and the one in motion. */
    isc_table   iscroll;
    uint64_t    iscroll_page_ms;
    sms_state   iscroll_anim;
    dom_node_id iscroll_node;
    int         iscroll_drag;    /* its thumb is held, iscroll_grab below its top */
    double      iscroll_grab;
    sms_state sscroll;          /* animated page scroll (spec/smooth_scroll.md) */
    int       smooth_off;       /* the setting, or FREEDOM_SMOOTH_SCROLL=0: wheel and keys jump instantly */
    /* The loaded URL's fragment still has to be scrolled to: the window had no surface
     * yet when the document landed (spec/anchor.md); the next redraw does it. */
    int     frag_pending;
    /* HTML "try to scroll to the fragment": while the landed document is still settling
     * (until frag_hold_until) and the user has not scrolled away from frag_hold_scroll,
     * a new document height re-applies the fragment (spec/anchor.md 3). "" = none. */
    char     frag_hold[ANC_MAX_FRAGMENT];
    double   frag_hold_scroll, frag_hold_h;
    /* Back/Forward to ANOTHER document (spec/anchor.md 3d): the entry's saved scroll is
     * restored once it lands (restore_pending), then held like a fragment while the page
     * settles (restore_hold >= 0). */
    int      restore_pending;
    double   restore_scroll;
    double   restore_hold;
    uint64_t frag_hold_until;
    uint32_t  axis_source;      /* wl_pointer axis_source of the pending pointer frame (v5) */

    /* Real async JS timers (2026-07-11): the worker reports its smallest pending
     * timer delay (tab_page.next_timer_ms); the trusted parent schedules an
     * OP_TICK from it via the event-loop poll timeout. js_ticks_left caps the
     * ticks per page load (anti battery-drain; the shared per-page JS budget
     * bounds the work itself). js_tick_due_ms 0 = no tick pending. */

    struct text_sel *tsel;    /* the selected text of the page (bui_textsel.c), or NULL */
    struct sel_menu *sel;     /* the open list of a <select> (bui_select.c), or NULL */
    struct page_menu *pmenu;  /* the open right-click menu, or one the page may still refuse (bui_pagemenu.c) */
    uint64_t    press_ms;     /* the last press of the left button on the page, and where: a second one */
    double      press_x, press_y;                       /* soon and near makes a double click */
    int         press_twice;
    dom_node_id pm_node;      /* the element the right button went down on */
    int         sel_release;  /* the press now down was that list's: so is its release */
    int         menu_open;     /* the options (gear) panel is showing */
    const char *hover_href;    /* link target under the pointer (aliases doc), or NULL */
    double      ls_zone[3];    /* link status strip, left placement (left, top, right) */
    int         ls_flipped;    /* the last paint put the strip on the right */
    int         hover_cursor;  /* author cursor (css_cursor) resolved at the pointer, or
                                 * CSS_CUR_UNSET; drives the hand-vs-arrow decision alongside
                                 * hover_href/hot */

    /* Live form text controls of the current page (rebuilt with the doc). */
    ui_input_state *inputs;
    size_t          input_count;
    int             focused_input; /* index into inputs, or -1 */
    double          layout_ms;     /* what the last headless layout took */
    jg_table       *paint_geom;    /* painter scratch: paint_doc_surface fills it from its layout */
    imc_cache      *img_memo;      /* painter scratch: decoded images reused by URL (borrowed) */
    char            frame_path[48];  /* a frame's private window: its tokens from the page down ("3.1") */
    tab_fetch_fn    frame_fetch;     /* and what fetches the pictures of the frames inside it */
    void           *frame_fetch_ctx;
    struct browser_window *painter;   /* set on a frame's private window: who fetches its images */
    /* Painter scratch (paint_positioned_layer): subtrees of a positioned box's sub-layout that
     * form a positive z-index stacking level, painted at their turn among the positioned boxes. */
    int             sub_defer_on;
    struct sub_defer_item {
        const struct rc_oof_sub *sub;
        int    anchor, root, z;
        double left, origin, page_w, ct, ch;
        int    clip;
        double clx, cly, clw, clh;
    } sub_defer[16];
    int             nsub_defer;
    /* The pass painting the flow of layout L right now: one deferred subtree or the rest. A line
     * whose inline boxes belong to another pass shows only its own fragments (frag_in_pass). */
    struct frag_pass { const struct rc_layout *L; const struct rc_oof_sub *sub; int root, anchor; } frag_pass;

    /* Decoded images of the current page (rebuilt with the doc; one per RD_IMAGE). */
    ui_image       *images;
    size_t          image_count;

    /* Decoded CSS background-images of the current page (2026-07-16; rebuilt with
     * the doc, one per box with a resolved bg_image_url). */
    ui_bg_image    *bg_images;
    size_t          bg_image_count;

    int         config_page;     /* PANEL_*: the native panel this tab shows (set only by do_load) */
    struct settings_panel *settings; /* the native panel's state (bui_settings.c), NULL until first shown */
    struct marks_panel *marks;       /* bookmarks manager and star panel (bui_bookmarks.c), NULL until first used */
    struct unlock_ui *unlock;        /* the master password is being asked (bui_unlock.c), NULL = no */
    uint64_t    used_ms;             /* the user's last key, press or movement (lock clock) */
    struct picker_ui *picker;        /* the open file panel (bui_picker.c), NULL = none */
    char       *picker_dir;          /* where the last pick was made (this session only) */
    struct addons_ui *addons;        /* installing an extension (bui_addons.c), NULL until first used */
    lds_state   lds;                 /* the loading bar and the status line (spec/load_status.md) */
    int         load_bar_drawn;      /* the last frame shows it */
    idn_config  identity;        /* user identity override (spec/identity.md), one source for wire + navigator */
    char        accept_lang[160]; /* idn_accept_language of identity, for sf_config.accept_language */
    /* Auto-allow of CDN hosts (spec/identity.md): the fetch threads only QUEUE a host here
     * (they read w->hosts, which must not change under them); the GUI thread commits the queue
     * to allow.conf at a point where no fetch thread is alive (aa_commit). */
    pthread_mutex_t aa_lock;
    char        aa_host[AA_QUEUE_MAX][HE_MAX_HOST + 1];
    size_t      aa_n;

    /* Cached source of the current page, so a capability toggle re-renders without
     * a network round-trip. cur_top is the https origin (image policy) or NULL. */
    char  *cur_html;
    size_t cur_html_len;
    char  *cur_top;
    char  *cur_csp;      /* the policies it came with, owned; NULL = none */
    int    cur_inline;   /* its policy admits inline handlers; only what delivered it says so (spec/csp.md) */
    int    cur_rpolicy;  /* the document's Referrer Policy (rqm_rpolicy, spec/req_meta.md) */
    /* How cur_html arrived (spec/chrome_layout.md): set only by the fetch that delivered
     * this document; any other document change clears it (fail-closed badge). */
    int    conn_known;
    int    conn_downgrade;
    char   conn_tls[24];    /* TLS version and KE group that fetch negotiated (site panel) */
    char   conn_group[48];

    struct fetch_job *preview;  /* a first paint held back a moment in case the page completes */
    uint64_t  preview_due_ms;
    uint64_t  previewed_nav;  /* nt_id of the navigation whose first paint is on screen */
    int      fonts_pending;   /* their download runs behind the first paint */

    uint32_t            pointer_serial; /* last pointer-enter serial, for set_cursor */
    struct wl_cursor_theme *cursor_theme;
    struct wl_cursor       *cursor_default;   /* left_ptr */
    struct wl_cursor       *cursor_hand;      /* pointer / hand2 / hand1 */
    struct wl_cursor       *cursor_text;      /* xterm */
    struct wl_cursor       *cursor_move;      /* move */
    struct wl_cursor       *cursor_wait;      /* watch */
    struct wl_cursor       *cursor_not_allowed; /* not-allowed */
    struct wl_cursor       *cursor_progress;  /* arrow + clock, while a page loads */
    int                     cursor_shown;     /* css_cursor on screen, -1 none yet */
    int                     cursor_frame;     /* its animation frame */
    struct wl_surface      *cursor_surface;

    /* xkbcommon state for keyboard input. */
    struct xkb_context *xkb_ctx;
    struct xkb_keymap  *xkb_keymap;
    struct xkb_state   *xkb_state;

    /* Key auto-repeat. Wayland delivers one key event per physical press; a held key
     * (e.g. Backspace to clear the URL bar) repeats only if the client re-fires it on
     * a timer. repeat_key is the evdev code currently held (0 => none); rate/delay come
     * from the compositor (keyboard_repeat_info) with sane fallbacks. */
    int      repeat_timer_fd;  /* timerfd in the poll set; -1 if unavailable */
    uint32_t repeat_key;       /* evdev keycode being repeated, or 0 */
    uint32_t        key_now;            /* key being handled */
    uint8_t         keys_sent[96];      /* bit per key the page saw go down: it sees it come up */
    int32_t  repeat_rate;      /* repeats per second (0 disables repeat) */
    int32_t  repeat_delay;     /* ms held before the first repeat */

    /* Clipboard (wl_data_device): paste into the focused text field, copy the address.
     * A selection offer's mime types are scanned as it is introduced (incoming_*); on
     * the selection event the chosen text mime is committed for a later paste. */
    struct wl_data_device_manager *data_device_manager;
    struct wl_data_device         *data_device;
    struct wl_data_offer          *selection_offer;  /* current clipboard offer, or NULL */
    struct wl_data_offer          *incoming_offer;   /* offer being introduced (mime scan) */
    int      selection_offer_has_text;
    int      incoming_offer_has_text;
    char     sel_mime[64];      /* committed selection's preferred text mime */
    char     incoming_mime[64]; /* preferred text mime while scanning the incoming offer */
    struct wl_data_source *copy_source; /* our active copy offer, or NULL */
    uint64_t activation_ms;             /* last press or key the user gave to page content */
    char    *copy_png;                  /* the image exposed instead, or NULL (owned) */
    size_t   copy_png_len;
    char    *copy_text;                 /* text exposed for copy (owned) */
    uint32_t last_serial;               /* latest input-event serial, for set_selection */

    /* Asynchronous network fetch. The blocking sf_get/sf_post runs on a detached
     * worker thread so the event loop stays responsive; the thread posts a completed
     * fetch_job pointer down fetch_pipe, which the loop polls and renders on the main
     * thread (Cairo/Wayland are single-threaded). net_gen is bumped on every new
     * navigation and every tab context change, so a result whose gen no longer matches
     * is discarded -- the active tab is then guaranteed unchanged since the launch. */
    int      img_pipe[2];    /* il_result pointers, same shape as fetch_pipe */
    int      fetch_pipe[2];  /* [0] read end (polled), [1] write end (threads) */
    uint64_t net_gen;        /* current navigation generation */
    nt_token *nav;           /* the active tab's network navigation (spec/nav_token.md): a
                              * parked tab keeps loading under its own token */
    nav_cause   nav_why;           /* what started the navigation do_load/do_submit_post runs */
    const char *nav_opener;        /* borrowed during do_load: the document a new tab was opened from */
    int         nav_opener_trusted;
    int         nav_rpolicy;      /* during do_load: this navigation's own Referrer Policy; 0 = its document's */
    const char *nav_redirect_from; /* borrowed, non-NULL only while do_load runs for a
                                    * navigation a server redirect caused: the hop that
                                    * sent it is the initiator the private-network guard
                                    * judges (spec/net_guard.md), not the user */
    int js_nav_depth;        /* consecutive JS-driven navigations (location.href=); capped */
    int js_frag_depth;       /* nested script fragment navigations (spec/anchor.md 3b) */
    unsigned frag_nav_serial; /* bumped by every fragment navigation (supersession check) */
    /* A load script set THIS document's fragment (location.hash=): applied, as a replace,
     * once the document is on screen (scroll_to_url_fragment). "" = none. */
    char load_js_frag[ANC_MAX_FRAGMENT];
    int  load_js_frag_set;
    /* A load script's scroll request (spec/scroll_req.md), applied after the fragment. */
    srq_req      load_scroll;
    dom_node_id *load_scroll_h;


    /* Tabs. The active tab's state lives in the fields above; the other tabs are
     * parked in tab_slots. tab_count >= 1 always; active_tab is in [0, tab_count). */
    tab_ctx tab_slots[UI_MAX_TABS];
    page_live live;          /* the foreground tab's live page (worker, sockets, frames) */
    uint32_t  next_tab_uid;  /* last uid handed out; 0 is never a tab */
    struct ext_panel *xpanel; /* the open extension action popup (gui/bui_popup.c), or NULL */
    pl_table  popups;        /* script-opened windows: opener <-> popup (spec/popup_link.md) */
    mp_table  ports;         /* transferred MessagePort ends: which window holds each (spec/msg_port.md) */
    /* Cross-window actions recorded while a page operation is being applied, run from the event
     * loop (win_drain) so a delivery never closes or swaps the tab a caller is still using. */
    struct win_act { int act; uint32_t dest; int kind, id; char *data; size_t len;
                     char *from; } win_q[64];   /* from: the document that asks (NULL: the browser) */
    size_t    win_qn;
    int       win_draining;
    int     tab_count;
    int     active_tab;

    /* HTTP Basic Authentication, scoped to the origin (scheme + host + port) from
     * which the credentials were extracted (https://user:pass@host/). Only injected
     * into requests whose origin matches auth_host, so credentials never leak cross-
     * origin across tabs or redirects. auth_user/auth_pass are owned; NULL = no auth. */
    char *auth_host;
    char *auth_user;
    char *auth_pass;

    /* Freebug developer console (F12 / hamburger). The active page's worker is kept
     * ALIVE after rendering (tab_worker) so the console REPL can tab_eval against the
     * live page context; console holds the captured console.* output + uncaught script
     * errors of the active page; freebug is the second Wayland toplevel (NULL until
     * first opened). kbd_focus/ptr_focus track which surface holds input focus, so the
     * shared seat listeners route keys/pointer to the right window. */
    struct freebug_window *freebug;
    struct debug_hub *debug;     /* bui_debug.c; NULL until the first time */
    dom_node_id insp_node;       /* the element Freebug looks at, outlined on the page (bui_inspect.c) */
    dom_node_id insp_hover;      /* ...and the one under the pointer while one is being picked */
    int         insp_picking;
    int         insp_box[4];     /* where the page says it is (document px): for an element without a box here */
    char        insp_label[96];
    struct wl_surface *kbd_focus;
    struct wl_surface *ptr_focus;

    /* Video playback (Fase 1+): the media decoder child process, its pipe fds,
     * and the current decoded frame for the active video element.
     *
     * Feeder thread: downloads TS segments and writes them to the decoder pipe
     * so the main (Wayland) thread never blocks on HTTP. The thread is spawned by
     * video_play() and joined by video_stop(); it reads video_pl/video_base_url
     * (set once before spawn, freed after join) and checks video_active (set to 0
     * by the main thread before join) at the top of each segment loop. The eventfd
     * signals the event loop to drain decoder frames + redraw. */
    pid_t        decoder_pid;      /* 0 = not running */
    int          decoder_out_fd;   /* read decoded frames from decoder */
    int          decoder_cmd_fd;   /* write commands to decoder (thread writes, main never) */
    uint8_t     *video_frame;      /* current decoded ARGB frame (owned) */
    int          video_w, video_h; /* frame dimensions */
    int          video_active;     /* nonzero when playing; set to 0 to stop the feeder thread */
    int          video_pending;    /* nonzero when a frame may be on the pipe */
    hls_playlist *video_pl;        /* parsed segment list (owned; freed in video_stop after join) */
    char         *video_from;      /* document that plays it: what its requests name (owned) */
    char         *video_self, *video_csp;   /* the document that holds it (an iframe's, maybe) and its policies (owned) */
    int           video_from_trusted, video_scripted;
    char         *video_base_url;  /* m3u8 base URL for segment resolution (owned) */
    char         *video_host_href; /* freedom-frame: href of the live frame box the playback is
                                    * painted in (owned; NULL = the <video> row), spec/video_pick.md */
    char         *video_row_href;  /* else the <video> row it is painted in (owned) */
    int           video_eof;       /* feeder thread has sent MD_FLUSH */
    pthread_t     video_thread;    /* feeder thread handle */
    int           video_evfd;      /* eventfd: feeder thread → main thread wake */
    md_pacer      video_pacer;     /* pure PTS→wall-clock pacing brain */
    uint64_t      video_due_ms;    /* when the last-read frame is due on screen */
    uint64_t      video_last_paint_ms; /* paint rate limiter: last video repaint */
    uint64_t      video_paint_cost_ms; /* measured cost of that repaint */
    /* Browser player bar (spec/video_controls.md). */
    int           video_paused;    /* nonzero: the decoder fd leaves the poll set */
    size_t        video_start_seg; /* segment the feeder (re)started from */
    double        video_base_s;    /* start time of that segment */
    double        video_total_s;   /* sanitised playlist duration */
    int64_t       video_pts0_us;   /* PTS of the first frame since (re)start */
    int64_t       video_pts_us;    /* PTS of the frame on screen */
    int           video_pts0_set;
    ui_media_bar  mbar[UI_MAX_MEDIA_BARS];   /* the bars of the last painted frame */
    size_t        nmbar;
    vcl_rect      video_rect;      /* last painted video rect, window coordinates */
    int           video_rect_ok;   /* nonzero once painted this playback */
    /* Audio output: aplay subprocess for PCM S16LE playback. Spawned on first
     * audio frame, killed on video_stop. */
    aus_sink      audio;

    /* Mouse event dispatch (Phase 1.2). Caches the DOM node under the pointer for
     * mouseover/mouseout detection between motion events. DOM_NODE_NONE = no hover. */

    /* Animation frame clock (Phase R1). page_load_mono_ms is the monotonic timestamp
     * when the current page finished rendering. Animation state is derived from
     * elapsed wall-clock time relative to this. fc is the pure frame_clock that
     * signals whether the repaint loop should run when animations are active. */
    uint64_t page_load_mono_ms;
    fc_clock fc;
    /* Last geometry handed to the page's JS (spec/js_geom.md): the table hash and
     * the page it was sent for, so an unchanged frame sends nothing. */
    int      hist_depth;   /* nested history.go() steps (popstate handlers that step again) */
    /* The page's WebSocket connections (trusted host only), held on this side: the
     * worker never touches a socket (spec/ws_hub.md). Closed with the page worker. */
    /* The page's iframes (trusted host only): one confined worker per frame, routed by frame_host.
     * Lives and dies with the page worker (spec/frame_broker.md). Messages bound for the top
     * document wait in frame_q until the call that produced them returns. */
    int             frame_draining;
    /* In-memory localStorage of trusted origins, shared by every tab of the window and
     * never written to disk (owner decision; spec/web_storage.md). */
    struct wst_db *web_store;
    struct wst_db *session_store;   /* sessionStorage, by tab uid and origin (wst_scoped) */
    /* Find in page (spec/find_text.md): a bar docked at the bottom, searching the text the
     * retained layout painted. fip_hits are the match spans by text address (sorted), so
     * the painter finds them in whichever pass paints the fragment. Never sent to the
     * worker, never persisted. lc_gen advances on every fresh layout. */
    int        fip_open, fip_focused, fip_selected, fip_dirty, fip_scroll;
    tf_field   fip_field;
    struct fip_hit *fip_hits;
    size_t     fip_nhit;
    double    *fip_y;        /* layout-space top of each match's row */
    size_t     fip_total;
    long       fip_cur;
    int        fip_trunc;
    uint64_t   fip_gen;      /* lc_gen the hits were computed for */
    uint64_t   fip_serial;   /* doc_serial they were computed for */
    struct { int down, unit, clicks; size_t a, b; double x, y; uint64_t ms; } fld;   /* a press in a field */
    int        fip_painting; /* 1 only while the on-screen painter runs: matches and selection show */
    chl_find_part fip_hot;
    /* Site identity panel (spec/site_panel.md), anchored to the badge. */
    int    site_panel_open;
    int    site_panel_hot;  /* action under the pointer, or -1 */
    /* Tab drag-reorder: the pressed tab and whether it has moved past the threshold. */
    int    tab_press;       /* -1 = none */
    double tab_press_x;
    int    tab_dragging;
    uint64_t   lc_gen;
    browser_closed closed_tabs;  /* Ctrl+Shift+T; in RAM only */
} browser_window;

typedef struct fip_hit {
    uintptr_t addr;   /* first byte of the span */
    size_t    len;    /* bytes */
    size_t    match;
    int       cont;   /* the match goes on in a later piece: fill the pen gap after it */
} fip_hit;

/* Freebug second-window forward declarations (defined further down, but referenced
 * by render_current_ex, the menu and the input listeners above their definition). */
typedef struct freebug_window freebug_window;
typedef struct debug_hub debug_hub;
/* The kind of a WIN_ACT_NAV an extension asked for (tabs.update): no page is behind it. */
#define WIN_NAV_BROWSER 1
enum { WIN_ACT_EVENT = 1, WIN_ACT_CLOSE, WIN_ACT_FOCUS, WIN_ACT_NAV, WIN_ACT_TICK, WIN_ACT_OPEN,
       WIN_ACT_POST, WIN_ACT_RELOAD, WIN_ACT_NEWTAB, WIN_ACT_HISTORY };   /* spec/popup_link.md, spec/ext_pages.md 8 */
struct tab_page;

/* Rebuilds the live theme for the current mode and scales the font-driven metrics
 * by the page zoom. Layout and text flow read these straight from the theme, so a
 * zoom change is just "rebuild + repaint" -- no new pure layout path. The page
 * gutter (content_margin) is intentionally left unzoomed, like a browser's text
 * zoom. The PDF export keeps its own forced light theme and never calls this. */
/* Comfortable reading-column width (px) used by distraction-free mode: the text is
 * centered in a column no wider than this, so long lines do not sprawl edge to edge. */
#define UI_READER_COLUMN_W 720.0

/* Outcomes of host_list_edit. */
enum { LIST_APPENDED = 1, LIST_DUPLICATE = 0, LIST_ERR_HOST = -1, LIST_ERR_WRITE = -2 };

#include "form.h"
#include "secure_fetch.h"
#include "tab.h"
#include "ws_hub.h"
#include "frame_host.h"
#include "video_pick.h"
#include "web_storage.h"
#include "tls_impersonate.h"

/* On-screen size of a decoded image: fit to the content width, never upscaled past
 * the natural size. Returns 1 and sets dw/dh when a decoded surface exists for the
 * block; 0 otherwise (the caller draws the placeholder). The single source of truth
 * shared by layout (row height) and paint (blit), so they cannot drift apart. */
/* A replaced element's own box edges, px per side (spec/box_engine.md "Bordes
 * del reemplazado"): its margin, border and padding from own_box_id -- what
 * `img{border:1px solid;margin:3px}` adds around the picture in every browser
 * (the wikipedia thumbnail frame). All zero without an own box. */
typedef struct repl_edges {
    double mt, mr, mb, ml, bt, br, bb, bl, pt, pr, pb, pl;
    double pull_t, pull_b;      /* a negative margin: how far it draws in what is beside it (<= 0) */
} repl_edges;

/* Navigability fallbacks live in secure_fetch (sf_get_follow_navigable /
 * sf_post_navigable) so the GUI and the headless renderer climb the SAME ladder. */
enum { DOWNGRADE_NONE = SF_DOWNGRADE_NONE, DOWNGRADE_CLASSICAL_KE = SF_DOWNGRADE_CLASSICAL_KE,
       DOWNGRADE_ALLOWLISTED = SF_DOWNGRADE_ALLOWLISTED };

typedef struct gui_sub_prep {
    ln_result  ln;                 /* ln.target = absolute URL */
    sf_config  cfg;
    int        relaxed;
    char       part[256];          /* cache partition (page host); "" = uncached */
    char       own[5][512];        /* what cfg points at: the window may change it meanwhile */
    char       from[RQM_REFERER_MAX]; /* cfg.referrer_url: the document that asks */
    char       top[RQM_ORIGIN_MAX];   /* cfg.top_url: the origin of the page in the address bar; "" = a local file */
    const wxs_store *wx;           /* the extensions' network rules (read-only after load) */
    uint32_t   tab;                /* the tab that asks (0 none), for webRequest */
    int        top_rpolicy;        /* the Referrer Policy of the page in the tab */
    const char *top_csp;           /* and its policies; whoever asked keeps them until the answer */
    rqm_ask    ask;                /* who asks, for its policies: initiator is from */
    browser_window *w;             /* whose lists judge a redirect, while *alive (NULL: the window's life) */
    const int *alive;
    int        trusted;            /* a page on allow.conf and js.conf asks */
    int        to_get;             /* out: an extension sent it elsewhere after it had become a GET */
    int        ext;                /* 1 + the extension that asks the network, 0 = a page */
    char       ext_origin[320];    /* its origin; cfg.origin when it is sent */
    int        cors;               /* that extension was not given the host: it reads what CORS lets it */
    int        nocors;             /* shown, never read back: an <img> of its page */
    char       ext_top[2048];      /* an extension page asks (spec/ext_pages.md): served from its package */
    char       ext_url[2048];
} gui_sub_prep;

/* The page's DEFERRED XHR/fetch (tab_set_async_fetcher, spec/subreq_async.md): one per page,
 * owned by its tab. It snapshots the page it serves, and once the page is gone (retired) a
 * request still in flight never touches the window again. g_net_mu covers the window reads. */
typedef struct gui_net_ctx {
    browser_window *w;
    char           *top;
    int             trusted, top_allowed;
    int             rpolicy;       /* its document's Referrer Policy */
    char           *csp;           /* and its policies (spec/csp.md), NULL = none */
    uint32_t        uid;           /* the tab whose page it is */
    int             alive;
    int           (*stop)(void *);   /* an extension background's: polled while it waits */
    void           *stop_ctx;
} gui_net_ctx;

/* Outcome of the pre-fetch gates shared by GET (do_load) and POST (do_submit_post).
 * Both MUST pass through the SAME host filter, per-host exception, allowlist override
 * and Tor/I2P realm route before any socket opens -- otherwise a POST could reach the
 * network under laxer rules than a GET, or leak a .onion lookup over clearnet. */
typedef struct fetch_prep {
    int  allowlisted;  /* host is explicitly on allow.conf (sovereign override eligible) */
    char err[768];     /* when prepare_fetch returns 0: the ready-to-show block reason */
} fetch_prep;

/* A network request handed to the fetch thread. It owns deep copies of every input
 * string (the window's buffers may change while the fetch runs), and is filled with
 * the result before being posted back to the main thread, which owns it from then on.
 * The thread never touches the window: it posts the job through write_fd. */
struct gui_load;

typedef struct fetch_job {
    int       write_fd;     /* fetch_pipe[1]: where the thread posts itself when done */
    nt_token *nav;          /* the tab navigation this job serves (one reference) */
    int       is_post;

    /* Input (owned). cfg is rebuilt from these on the thread. */
    char         *url;
    char         *user_agent;    /* may be NULL => sf default */
    char         *proxy_address; /* may be NULL */
    sf_proxy_type proxy_type;
    int           allow_overlay_http;
    int doh;
    sf_policy     policy;
    int           insecure;      /* operator --insecure: skip certificate verification */
    int           allowlisted;
    int           impersonate;   /* TLS-ClientHello blend for triple-opt-in hosts */
    char         *username;      /* HTTP Basic Auth username (may be NULL) */
    char         *password;      /* HTTP Basic Auth password (may be NULL) */
    void         *body;          /* POST body (owned), or NULL */
    size_t        body_len;
    char         *content_type;  /* POST content type (owned), or NULL */
    char         *nav_from;      /* document this navigation leaves (owned), or NULL = typed */
    char         *accept_language;
    int           nav_scripted, share_referrer, referrer_policy;
    char         *redirect_from; /* hop whose redirect caused this fetch (owned), or NULL */

    /* Output (filled by the thread). */
    sf_status status;
    int       downgraded;        /* DOWNGRADE_* */
    int       redirected;        /* url is now where the document came from, not what was asked */
    char      tls[24], group[48]; /* negotiated by the transfer that delivered html */
    char     *html;              /* response body (owned), or NULL */
    size_t    html_len;
    long      http_code;
    uint32_t  tab;               /* in: the tab that navigates */
    browser_window *win;         /* in: only for net_host_refused */
    const wxs_store *wx;         /* in: the installed extensions (never freed while the window lives) */
    char     *ext_block;         /* id of the extension whose webRequest cancelled it (owned) */
    char     *ext_to;            /* where an extension's webRequest sends it instead (owned) */
    char     *location;          /* POST redirect target (owned), or NULL */
    char     *resp_ctype;        /* response Content-Type (owned), or NULL */
    char         *csp;           /* the policies of the response, NULL = none (spec/csp.md) */
    char *forget;                /* origins whose storage it empties, one a line; owned */
    rsg_coop_hops coop_via;      /* the redirects that led to it */
    rsg_coop_policy coop;        /* the response's Cross-Origin-Opener-Policy */
    int           rpolicy;       /* the response's Referrer-Policy header (spec/req_meta.md) */
    int           inline_ok;     /* the response admits inline event handlers (spec/csp.md) */
    char         *resp_disp;     /* response Content-Disposition (owned, hostile), or NULL */

    /* Later stages of the same navigation (spec/page_load.md), posted through the same pipe. */
    struct gui_load *load;       /* the document, rendered by its worker */
    int              rerender;   /* load re-renders the page on screen (a toggle): same entry, same scroll */
    pgl_fonts       *fonts;      /* its web fonts, downloaded */
    pv_view         *preview;    /* the document before its scripts (first paint) */
    char            *preview_title;
    struct layout_ask *ask;      /* a load script measures the page (gui/bui_measure.c) */
    int              addon;      /* an extension package for gui/bui_addons.c */
    int              save;       /* bytes the user asked to keep: written to disk, never shown */
    int              panel;      /* an extension popup's load, with its fonts (gui/bui_popup.c) */
    gui_net_ctx     *font_ctx;   /* owned: what its fonts are read through */
} fetch_job;

/* Cap on consecutive JS-driven navigations (location.href=) without a settling page,
 * so a hostile redirect loop cannot pin the browser. Reset when a page settles. */
#define JS_NAV_MAX 10
/* Nested history steps a page can chain (a popstate handler that calls back()). */
#define HIST_STEP_DEPTH_MAX 8

/* One page's load (spec/page_load.md): prepared and applied on this thread, run on any. */
typedef struct gui_load {
    pgl_load     l;
    gui_net_ctx *nctx;          /* owned by l.t */
    msp_hub     *mse;           /* one reference */
    wc_caps      wc;
    char        *url;
} gui_load;

#endif /* FREEDOM_BUI_WINDOW_H */
