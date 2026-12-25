/*
 * freedom_config -- the engine's single source of truth for rendering tunables.
 *
 * The project DoD ("no magic numbers, all in its config class") translates to C11
 * as this header: a constant that tunes layout, painting or headless export lives
 * here under a FC_ prefix and is consumed by name, never as a literal scattered
 * through the layout code. A module keeps its own CONTRACT constants (struct
 * limits, protocol bounds) in its own header; this is the shared policy layer.
 *
 * Every value carries its "why" in the comment above it -- a bare number here is
 * exactly the magic it exists to remove.
 */
#ifndef FREEDOM_CONFIG_H
#define FREEDOM_CONFIG_H

/* Width in px of the headless PNG export canvas (--download-png) and of the
 * parity viewport. The harness renders Firefox at this same width so both engines
 * measure the SAME document; the normalised desktop identity (anti-fingerprint)
 * stays 1920 and only this render viewport uses it. */
#define FC_PNG_PAGE_W 1000.0

/* Default size of the bare generic `monospace` (code/kbd/samp/tt/pre), against 16 px for
 * every other family. Firefox's pref says 13 (font.size.monospace.x-western) but on Linux
 * it computes 12 px (getComputedStyle, measured on the parity host, tanda 102): the
 * reference renderer is what we match. spec/page_view.md "monospace genérica". */
#define FC_MONO_DEFAULT_PX 12.0

/* Animated page scroll (spec/smooth_scroll.md): duration of one wheel/key scroll, as
 * Firefox's general.smoothScroll durations (~150 ms), and the loop's wake interval while
 * one is in flight (the paint itself paces the frames). */
#define FC_SMOOTH_SCROLL_MS 150.0
#define FC_SMOOTH_SCROLL_FRAME_MS 8
/* While CSS animations run, how often a trusted page is told the geometry they change. */
#define FC_MOTION_GEOM_MS 200
/* A main-loop turn longer than this is reported by FREEDOM_JS_PROFILE as a "stall" (make gstall):
 * past this a keystroke or a pointer move is visibly late. */
#define FC_GUI_STALL_LOG_MS 50.0
/* Parallel image transfers of one page (spec/page_load.md): Firefox's per-host connection count. */
#define FC_IMG_THREADS 6
/* A key the page may still cancel scrolls the window anyway once the page took this long to answer
 * (Firefox: apz.content_response_timeout). */
#define FC_KEY_RESPONSE_MS 400
/* First paint before the scripts (spec/page_load.md): a page with less inline script than this and no
 * external one is not worth a second derivation, and a page complete within the hold never flashes. */
#define FC_PREVIEW_SCRIPT_BYTES (64u * 1024u)
#define FC_PREVIEW_HOLD_MS 120
/* A load script that measures (spec/js_geom.md 11): how long it waits for the window to lay out, and
 * how many times the last layout's cost must pass before a changed page is laid out again. */
#define FC_LAYOUT_WAIT_MS 3000
#define FC_LAYOUT_SPACING 4
/* A fragment jump under `scroll-behavior: smooth` crosses a whole page, not a wheel
 * notch: longer, like Firefox's smooth scrollIntoView (spec/anchor.md). */
#define FC_SMOOTH_SCROLL_ANCHOR_MS 320.0
/* How long a landed document's fragment is re-applied while its height still moves
 * (late images, scripts) and the user has not scrolled (spec/anchor.md 3). */
#define FC_ANCHOR_HOLD_MS 6000u
/* A hashchange listener that sets the hash again re-enters the fragment navigation; past
 * this depth the request is dropped, like JS_NAV_MAX for redirects (spec/anchor.md 3b). */
#define FC_JS_FRAGMENT_DEPTH 4

/* Viewport height (px) the headless render reports to a trusted page's JS
 * (window.innerHeight, spec/js_geom.md); the parity harness's reference height. */
#define FC_HEADLESS_VIEW_H 1080

/* Page-wide script time budget (ms) for a TRUSTED page (allow.conf AND js.conf): a
 * modern app (github's React bundle) needs well over the untrusted 1 s budget in an
 * interpreter. The user consented to this host; the per-task interrupt still applies. 60 s: the
 * window runs the load off the UI thread, so a heavy app is slow, never frozen. */
#define FC_TRUSTED_JS_BUDGET_MS 60000

/* Per-task budget (ms) AFTER the load for a trusted page: each timer round, handler or message
 * delivery. Firefox's slow-script threshold (dom.max_script_run_time). A proof-of-work captcha
 * (hCaptcha's hsw) runs seconds in one task and was interrupted at the untrusted 1 s. The tab's and
 * the frames' ticks run off the window's thread, so a long task is slow, not a frozen window. */
#define FC_TRUSTED_TASK_BUDGET_MS 10000

/* Clock budget of one extension's content scripts in one phase (spec/webext.md section 6): its own,
 * so a page that spent its budget does not silence the user's extensions. */
#define FC_WEBEXT_TASK_BUDGET_MS 1000

/* Padding around the PNG export canvas (px): the document's content box is
 * FC_PNG_PAGE_W minus twice this. A page's own <html> margin overrides it. */
#define FC_PNG_MARGIN 24.0

/* Ceiling for a single exported page height in px. 1000 x 30000 x 4B ~= 120 MiB
 * worst-case buffer, which bounds a hostile page's ability to force an unbounded
 * allocation; a taller document is clipped at this height. */
#define FC_PNG_MAX_H 30000

/* Wrap threshold in px used when measuring an item's MAX-CONTENT width: wide
 * enough that no realistic line wraps, small enough to stay far from any overflow
 * in the accumulating pen arithmetic. A measurement device, not a layout value --
 * no rendered geometry is ever placed at this width. */
#define FC_FLEX_MEASURE_W 100000.0

/* The other end of the same measuring stick (px): flowed this narrow, every legal
 * break is taken, so the widest resulting line IS the item's MIN-CONTENT width
 * (CSS Sizing 3 5.1). Like FC_FLEX_MEASURE_W it is a measurement device, not a
 * layout value. */
#define FC_FLEX_MIN_MEASURE_W 1.0

/* Ceiling on the inherited font-size chain the renderer resolves per element.
 * The chain depth is chosen by the attacker, so this is an anti-DoS bound: the
 * walk is iterative and capped here, never recursive. */
#define FC_FONT_CHAIN_MAX 256

/* Ceiling on the per-page box registry. Coupled to the out-of-flow resolver's
 * indexed storage by _Static_assert in page_view.c -- a normal page can exceed a
 * lower value, which is a render bug, not a DoS bound. */
#define FC_MAX_BOXES 4096u

/* Fallback font size in px when a text shape carries no resolved size.
 * Single source for the former scattered 16.0 literals in painters and
 * harnesses; matches the UA root size so fallback text measures like body. */
#define FC_FONT_FALLBACK_PX 16.0

/* Chrome font size in px for the minimal Wayland UI shell. Formerly duplicated
 * as UI_FONT_SIZE in gui/ui_render.c and gui/browser_ui_internal.h. */
#define FC_UI_FONT_SIZE 16.0

/* Ceiling on the author CSS text one page may feed the parser: the document's
 * <style> blocks plus its fetched <link> sheets, together. It is an anti-DoS
 * bound on parser memory and time, and it must sit ABOVE what real pages ship:
 * github.com's front page links ~2.4 MB of distinct CSS, and the former 1 MiB
 * value was consumed by its four colour-theme sheets alone, so the layout sheets
 * that follow them were dropped whole and the page rendered unstyled. */
#define FC_MAX_AUTHOR_CSS_BYTES ((size_t)16u << 20)

/* Largest stylesheet text (author CSS plus the prepended UA sheet) whose parsed form
 * the worker retains between view derivations (spec/sheet_cache.md). The retained
 * copy of the text is the cache key, so this bounds that copy; a longer text is
 * parsed on every derivation exactly as before the cache existed. */
#define FC_SHC_MAX_TEXT_BYTES (FC_MAX_AUTHOR_CSS_BYTES * 2u)

/* Most root-matcher questions one parse may record for replay (spec/sheet_cache.md).
 * Each is a compact selector copy re-asked on every later derivation, so the bound
 * caps both memory and the cost of a hit; a sheet that asks more is simply not
 * retained. Sized against what real pages ask (measured on the allowlist corpus). */
#define FC_SHC_MAX_QUERIES 4096u

/* Blurred box-shadow masks the window retains across frames (spec/mask_cache.md): the byte
 * budget of all retained A8 buffers and how many masks. A mask is a function of its geometry
 * alone, so it stays valid across scrolls, frames and documents; LRU bounds the memory. */
#define FC_MASK_CACHE_BYTES   ((size_t)48u * 1024u * 1024u)
#define FC_MASK_CACHE_ENTRIES 256u

/* The largest picture, in device pixels, whose resampled copy the window retains (spec/scaled_picture.md):
 * one copy per decoded picture, freed with it. */
#define FC_SCALED_MAX_PIXELS (4u * 1024u * 1024u)

/* Blurs of `filter`/`backdrop-filter` the window retains across frames (spec/blur_cache.md). */
#define FC_BLUR_CACHE_BYTES   ((size_t)48u * 1024u * 1024u)
#define FC_BLUR_CACHE_ENTRIES 32u

/* Distance (px) beyond the viewport at which a loading="lazy" image starts loading. */
#define FC_LAZY_IMAGE_MARGIN_PX 1000.0

/* Wall time (ms) the trusted parent spends serving ONE worker operation's network requests after
 * the page load (a timer, click or observer callback). The fetch is synchronous in the GUI
 * thread, so this bounds how long a slow server can freeze the window; once spent, the rest of
 * that operation's requests fail (status 0) instead of blocking. */
#define FC_TAB_OP_NET_BUDGET_MS 3000

/* Deferred XHR/fetch delivery (spec/subreq_async.md, "Entrega con plazo"). The first view of a
 * page waits at most FC_NET_LOAD_SETTLE_MS for its in-flight requests (a dead ad host must not
 * hold the page back); what is still running is delivered by later ticks, which the worker asks
 * for at most every FC_NET_POLL_MS while anything is pending (100 ms: an 8 s dead request costs
 * 80 of the window's 240 ticks per load, not all of them). */
#define FC_NET_LOAD_SETTLE_MS 1500
#define FC_NET_POLL_MS        100
/* A tick or click waits this long for the requests its handlers issued: a typical API answers
 * in the same operation, as before the plazo existed. */
#define FC_NET_TICK_SETTLE_MS 250
/* A page whose view takes longer than this (ms) to derive does not follow :hover/:active. */
#define FC_HOVER_VIEW_MS 200.0

/* Widest column track (px) a table hands the grid engine: far past any real page, and small
 * enough that TL_MAX_COLS of them sum inside an int. */
#define FC_TABLE_TRACK_MAX_PX 1000000

/* WebAssembly in the confined worker (spec/js_wasm.md): anti-DoS bounds. */
#define FC_WASM_MAX_MODULE_BYTES ((size_t)(32u * 1024u * 1024u))  /* one module's bytes */
#define FC_WASM_MAX_PAGES        16384u                           /* 1 GiB of linear memory */
#define FC_WASM_STACK_BYTES      (256u * 1024u)                   /* interpreter operand stack */
#define FC_WASM_INSN_PER_CALL    1000000000                       /* metered instructions per call */
#define FC_WASM_MAX_IMPORTS      4096u                            /* imports resolved per instance */
/* RLIMIT_DATA of a page worker (spec/os_sandbox.md 14): a hostile page cannot drive the host
 * into the kernel's OOM killer. Above every in-worker budget combined (JS heap, WASM, images). */
#define FC_WORKER_DATA_BYTES     ((size_t)4u << 30)
/* JS heap of a trusted page (allow.conf AND js.conf): a modern app or a large ArrayBuffer needs more
 * than the 256 MiB default; with FC_WASM_HEAP_BYTES it stays well inside FC_WORKER_DATA_BYTES. */
#define FC_TRUSTED_JS_HEAP_BYTES ((size_t)2u << 30)
#define FC_WASM_HEAP_BYTES       ((size_t)512u * 1024u * 1024u)   /* WAMR's own allocations, live */

/* Canvas 2D and script images (spec/canvas2d.md, spec/js_canvas.md). */
#define FC_CANVAS_MAX_PIXELS     (4096u * 4096u)                  /* one canvas (Firefox-class) */
#define FC_CANVAS_TOTAL_BYTES    ((size_t)256u * 1024u * 1024u)   /* all live canvases of a worker */
#define FC_CANVAS_MAX_LIVE       256u                             /* canvases with a context per worker */
#define FC_LINKS_MAX             16384u                           /* elements / hrefs of one view's link table */
#define FC_LINK_HREF_MAX         8192u                            /* bytes of one href in it */
#define FC_CANVAS_VIEW_BYTES     ((size_t)64u * 1024u * 1024u)    /* canvas pixels carried by one view */
#define FC_FRAME_IMG_MEMO_ENTRIES 256u                            /* decoded frame images kept per page */
#define FC_IMAGE_PNG_MAX         ((size_t)64u * 1024u * 1024u)    /* "Copy Image": the PNG made of it */
#define FC_CLIPBOARD_MAX         ((size_t)4u * 1024u * 1024u)   /* text a page may copy (spec/js_clipboard.md) */
#define FC_FRAME_IMG_MEMO_BYTES  ((size_t)128u * 1024u * 1024u)
#define FC_JS_IMAGE_BYTES        ((size_t)256u * 1024u * 1024u)   /* decoded script images per worker */

/* Extension storage.local/sync: at most one sealed save per this many ms (spec/ext_background.md 4b). */
#define FC_EXT_STORAGE_SAVE_MS 1000u
/* How long a request waits for an extension that may block it (spec/web_request.md): a live
 * background that does not answer cancels it; one still starting up lets it go. */
#define FC_WEBREQUEST_TIMEOUT_MS 30000u
#define FC_WEBREQUEST_LATE_MS    250u     /* and for one that already let a request run out of time */
#define FC_WEBREQUEST_WINDOW_MS  1000u    /* the same on the window's own thread, which must not stall */
/* An extension's action popup panel (spec/ext_pages.md 7): fixed width, height = its content. */
#define FC_EXT_POPUP_W     380.0
#define FC_EXT_POPUP_MIN_H 60.0
#define FC_EXT_POPUP_MAX_H 600.0
#define FC_EXT_POPUP_MIN_W 120.0

#endif /* FREEDOM_CONFIG_H */