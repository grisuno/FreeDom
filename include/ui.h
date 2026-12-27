#ifndef FREEDOM_UI_H
#define FREEDOM_UI_H

#include "prefs.h"
#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * ui — Wayland + Cairo presentation. Wayland only, never X11.
 *
 * The verifiable logic (text layout, scrolling) lives in pure, I/O-free
 * functions; the Wayland/Cairo orchestrator only wires them to a real display.
 *
 * See spec/ui.md for the full contract.
 */

typedef enum ui_status {
    UI_OK = 0,
    UI_ERR_NULL_ARG,
    UI_ERR_OOM,
    UI_ERR_DISPLAY,   /* could not connect to a Wayland display */
    UI_ERR_INTERNAL
} ui_status;

/* A laid-out line is a contiguous slice [offset, offset+len) of the source
 * text (no copy): render with text + offset over len bytes. */
typedef struct ui_line {
    size_t offset;
    size_t len;
} ui_line;

typedef struct ui_layout {
    ui_line *lines;
    size_t   count;
    size_t   cap;
} ui_layout;

/* --- Pure core (no I/O): the primary test surface. --- */

/* Word-wraps text into lines of at most max_cols columns (monospace model).
 * Breaks at the last fitting space (the break space is consumed), hard-breaks
 * words longer than max_cols, and treats '\n' as a forced break. max_cols == 0
 * is treated as 1. len == 0 yields zero lines.
 * text == NULL or out == NULL => UI_ERR_NULL_ARG. On UI_OK, *out is owned by
 * the caller and released with ui_layout_free. */
ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out);

/* Idempotent; safe on a zero-initialised struct and safe to call twice. */
void ui_layout_free(ui_layout *lay);

/* Clamps desired to [0, max(0, total_lines - viewport_lines)]. */
size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines);

/* --- Orchestrator (I/O; tested visually on a real display). --- */

/* Opens a Wayland window titled `title` and renders text as a scrollable,
 * word-wrapped monospace view. Blocks until the window is closed. Requires a
 * Wayland display; returns UI_ERR_DISPLAY if none is available. */
ui_status ui_run_text_view(const char *title, const char *text, size_t text_len);

/* Opens a minimal browser window with Back/Forward/URL bar and renders pages
 * via the secure tab pipeline. If start_url is non-NULL it is loaded on open.
 * Blocks until the window is closed. Visual-only (no headless test). */
ui_status ui_run_browser(const char *start_url);

/* Operator override (the --insecure flag): every GUI fetch skips certificate verification, exactly
 * as the headless flag does. Set once before ui_run_browser; never reachable from page content or
 * from a keyboard shortcut (Ctrl+Shift+E only relaxes a weak-but-valid certificate). */
void ui_set_operator_insecure(int on);

struct rd_doc;

/* Headless vector-PDF export: render an already-built render document to a PDF at
 * out_path without opening a Wayland window, using the exact same layout/paint
 * path as the on-screen renderer and the GUI "Save as PDF". This is the bridge
 * that lets the GUI render be inspected where no display is available (CI, an AI
 * agent): export, rasterise the PDF (e.g. `mutool draw`), and read the image. See
 * `--download-pdf` in spec/freedom.md and the visual-review validation step in
 * CLAUDE.md. *out_pages (optional) receives the page count.
 * Returns UI_OK on success; UI_ERR_NULL_ARG if doc/out_path is null or the
 * document is empty; UI_ERR_INTERNAL on a Cairo error. */
ui_status ui_render_pdf(const struct rd_doc *doc, const char *out_path, long *out_pages);

/* Headless raster-PNG export: render an already-built render document to a single
 * full-height PNG image at out_path without opening a Wayland window, using the
 * exact same layout/paint path as the on-screen renderer. Unlike the vector PDF
 * (paginated to US Letter), this is one continuous bitmap of the whole page -- the
 * cheapest artifact to inspect a render where no display is available (CI, an AI
 * agent): export, then read the PNG directly (no PDF rasterise step). The image
 * height is bounded (a hostile page cannot force an unbounded allocation); a taller
 * page is clipped at the cap. See `--download-png` in spec/freedom.md and the
 * visual-review validation step in CLAUDE.md. *out_h (optional) receives the image
 * height in pixels. Returns UI_OK on success; UI_ERR_NULL_ARG if doc/out_path is
 * null or the document is empty; UI_ERR_INTERNAL on a Cairo error. */
ui_status ui_render_png(const struct rd_doc *doc, const char *out_path, long *out_h);

struct jg_table;

/* Headless layout geometry (spec/js_geom.md): lays doc out exactly as
 * ui_render_png does and fills *out (jg_init'ed by the caller) with one rect per
 * element in document coordinates, plus a FC_PNG_PAGE_W x FC_HEADLESS_VIEW_H
 * viewport at scroll 0. The caller hands it to the page's JS with tab_set_geometry,
 * which only sends it for a trusted (--js=on) load. Returns UI_OK, UI_ERR_NULL_ARG
 * on a null/empty doc. */
ui_status ui_page_geometry(const struct rd_doc *doc, struct jg_table *out);

struct tab;

/* Headless PNG/PDF export WITH image decoding. The plain ui_render_png/ui_render_pdf
 * above always draw image placeholders (no worker to decode hostile bytes); these
 * decode the page's allowed images through the still-open confined worker `t`, so
 * `--download-png --images` (and the visual-review workflow) shows the real bitmaps
 * instead of "image (allowed)" placeholders. Remote image bytes are fetched via
 * `img_fetch` (the caller's policy-applying fetcher; ctx = fetch_ctx); local file://
 * images are read from disk (confined to the document directory by render_doc).
 * top_url is the page origin (https or file://); a NULL origin, NULL worker or NULL
 * fetcher loads no images (placeholders, as before). Any image that fails falls back
 * to its placeholder, byte-identical to the on-screen window path. The fetcher type
 * matches tab_fetch_fn (include/tab.h). Same return contract as ui_render_png/pdf. */
ui_status ui_render_png_images(const struct rd_doc *doc, struct tab *t, const char *top_url,
                               int (*img_fetch)(void *, const char *, const char *,
                                                const char *, size_t, int *, char **,
                                                size_t *, char **),
                               void *fetch_ctx, const char *out_path, long *out_h);
/* ui_render_png_images, plus the live <iframe>s of a trusted page: `frames` (may be NULL) is the
 * frame host whose documents are painted into the frame boxes, exactly as the window does.
 * layout_ms (may be NULL): what the layout alone took. */
struct fh_host;
ui_status ui_render_png_frames(const struct rd_doc *doc, struct tab *t, const char *top_url,
                               int (*img_fetch)(void *, const char *, const char *,
                                                const char *, size_t, int *, char **,
                                                size_t *, char **),
                               void *fetch_ctx, struct fh_host *frames,
                               const char *out_path, long *out_h, double *layout_ms);
ui_status ui_render_pdf_images(const struct rd_doc *doc, struct tab *t, const char *top_url,
                               int (*img_fetch)(void *, const char *, const char *,
                                                const char *, size_t, int *, char **,
                                                size_t *, char **),
                               void *fetch_ctx, const char *out_path, long *out_pages);

/* Headless layout dump: runs the same layout_doc + position_doc pass as the
 * on-screen/PNG renderer and prints the resolved in-flow box rects and the
 * out-of-flow positioned boxes (stacking-ordered) to stdout as agent-readable
 * text. The layout-side counterpart to --dump-dom (which prints the pre-layout
 * render tree): it makes the EFFECT of the layout engine (box geometry,
 * positioning, z-stacking) verifiable without a display or a rasterised image.
 * See `--dump-layout` in spec/freedom.md. Returns UI_OK on success;
 * UI_ERR_NULL_ARG if doc is null or empty. */
ui_status ui_dump_layout(const struct rd_doc *doc);

/* The fixed canvas width (px) every headless render (ui_render_png/pdf, ui_dump_layout)
 * lays out at. The headless driver feeds it to tab_set_viewport_w so @media width
 * queries match the width the page is actually painted at. */
int ui_render_viewport_w(void);

/* The GUI's persisted choices (JS mode, images/CSS toggles, reader) from the encrypted
 * profile, so `--as-gui` shows what the window shows. Fills safe defaults and returns -1
 * when the profile is absent or unreadable. Never writes prefs. */
int ui_persisted_prefs(prefs_state *out);

/* The site lists the profile keeps sealed (spec/site_lists.md), added to those already read from
 * files. Nothing without a profile or with a locked one. Never writes. */
struct hb_set;
void ui_persisted_sites(struct hb_set *hosts, struct hb_set *js_hosts);

#endif /* FREEDOM_UI_H */
