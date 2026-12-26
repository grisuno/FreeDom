# `include/freedom_config.h`

> Source: [include/freedom_config.h:1](../../include/freedom_config.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

## Contents

- **Macros:** [`FC_PNG_PAGE_W`](#fc_png_page_w), [`FC_MONO_DEFAULT_PX`](#fc_mono_default_px), [`FC_SMOOTH_SCROLL_MS`](#fc_smooth_scroll_ms), [`FC_SMOOTH_SCROLL_FRAME_MS`](#fc_smooth_scroll_frame_ms), [`FC_MOTION_GEOM_MS`](#fc_motion_geom_ms), [`FC_GUI_STALL_LOG_MS`](#fc_gui_stall_log_ms), [`FC_IMG_THREADS`](#fc_img_threads), [`FC_KEY_RESPONSE_MS`](#fc_key_response_ms), [`FC_PREVIEW_SCRIPT_BYTES`](#fc_preview_script_bytes), [`FC_PREVIEW_HOLD_MS`](#fc_preview_hold_ms), [`FC_LAYOUT_WAIT_MS`](#fc_layout_wait_ms), [`FC_LAYOUT_SPACING`](#fc_layout_spacing), [`FC_SMOOTH_SCROLL_ANCHOR_MS`](#fc_smooth_scroll_anchor_ms), [`FC_ANCHOR_HOLD_MS`](#fc_anchor_hold_ms), [`FC_JS_FRAGMENT_DEPTH`](#fc_js_fragment_depth), [`FC_TRUSTED_JS_BUDGET_MS`](#fc_trusted_js_budget_ms), [`FC_TRUSTED_TASK_BUDGET_MS`](#fc_trusted_task_budget_ms), [`FC_WEBEXT_TASK_BUDGET_MS`](#fc_webext_task_budget_ms), [`FC_PNG_MARGIN`](#fc_png_margin), [`FC_FLEX_MEASURE_W`](#fc_flex_measure_w), [`FC_FLEX_MIN_MEASURE_W`](#fc_flex_min_measure_w), [`FC_FONT_CHAIN_MAX`](#fc_font_chain_max), [`FC_MAX_BOXES`](#fc_max_boxes), [`FC_FONT_FALLBACK_PX`](#fc_font_fallback_px), [`FC_UI_FONT_SIZE`](#fc_ui_font_size), [`FC_MAX_AUTHOR_CSS_BYTES`](#fc_max_author_css_bytes), [`FC_SHC_MAX_TEXT_BYTES`](#fc_shc_max_text_bytes), [`FC_SHC_MAX_QUERIES`](#fc_shc_max_queries), [`FC_MASK_CACHE_BYTES`](#fc_mask_cache_bytes), [`FC_MASK_CACHE_ENTRIES`](#fc_mask_cache_entries), [`FC_SCALED_MAX_PIXELS`](#fc_scaled_max_pixels), [`FC_BLUR_CACHE_BYTES`](#fc_blur_cache_bytes), [`FC_BLUR_CACHE_ENTRIES`](#fc_blur_cache_entries), [`FC_LAZY_IMAGE_MARGIN_PX`](#fc_lazy_image_margin_px), [`FC_TAB_OP_NET_BUDGET_MS`](#fc_tab_op_net_budget_ms), [`FC_NET_LOAD_SETTLE_MS`](#fc_net_load_settle_ms), [`FC_NET_POLL_MS`](#fc_net_poll_ms), [`FC_NET_TICK_SETTLE_MS`](#fc_net_tick_settle_ms), [`FC_HOVER_VIEW_MS`](#fc_hover_view_ms), [`FC_TABLE_TRACK_MAX_PX`](#fc_table_track_max_px), [`FC_WASM_MAX_MODULE_BYTES`](#fc_wasm_max_module_bytes), [`FC_WASM_MAX_PAGES`](#fc_wasm_max_pages), [`FC_WASM_STACK_BYTES`](#fc_wasm_stack_bytes), [`FC_WASM_INSN_PER_CALL`](#fc_wasm_insn_per_call), [`FC_WASM_MAX_IMPORTS`](#fc_wasm_max_imports), [`FC_WORKER_DATA_BYTES`](#fc_worker_data_bytes), [`FC_TRUSTED_JS_HEAP_BYTES`](#fc_trusted_js_heap_bytes), [`FC_WASM_HEAP_BYTES`](#fc_wasm_heap_bytes), [`FC_CANVAS_MAX_PIXELS`](#fc_canvas_max_pixels), [`FC_CANVAS_TOTAL_BYTES`](#fc_canvas_total_bytes), [`FC_CANVAS_MAX_LIVE`](#fc_canvas_max_live), [`FC_LINKS_MAX`](#fc_links_max), [`FC_LINK_HREF_MAX`](#fc_link_href_max), [`FC_CANVAS_VIEW_BYTES`](#fc_canvas_view_bytes), [`FC_FRAME_IMG_MEMO_ENTRIES`](#fc_frame_img_memo_entries), [`FC_IMAGE_PNG_MAX`](#fc_image_png_max), [`FC_CLIPBOARD_MAX`](#fc_clipboard_max), [`FC_FRAME_IMG_MEMO_BYTES`](#fc_frame_img_memo_bytes), [`FC_JS_IMAGE_BYTES`](#fc_js_image_bytes), [`FC_EXT_STORAGE_SAVE_MS`](#fc_ext_storage_save_ms), [`FC_WEBREQUEST_TIMEOUT_MS`](#fc_webrequest_timeout_ms), [`FC_WEBREQUEST_LATE_MS`](#fc_webrequest_late_ms), [`FC_WEBREQUEST_WINDOW_MS`](#fc_webrequest_window_ms), [`FC_EXT_POPUP_W`](#fc_ext_popup_w), [`FC_EXT_POPUP_MIN_W`](#fc_ext_popup_min_w)

## Macros

<a id="fc_png_page_w"></a>

### `FC_PNG_PAGE_W`

`macro` | [include/freedom_config.h:20](../../include/freedom_config.h#L20)

```c
#define FC_PNG_PAGE_W
```

Width in px of the headless PNG export canvas (--download-png) and of the parity viewport.

The harness renders Firefox at this same width so both engines measure the SAME document; the normalised desktop identity (anti-fingerprint) stays 1920 and only this render viewport uses it.

---

<a id="fc_mono_default_px"></a>

### `FC_MONO_DEFAULT_PX`

`macro` | [include/freedom_config.h:26](../../include/freedom_config.h#L26)

```c
#define FC_MONO_DEFAULT_PX
```

Default size of the bare generic `monospace` (code/kbd/samp/tt/pre), against 16 px for every other family.

Firefox's pref says 13 (font.size.monospace.x-western) but on Linux it computes 12 px (getComputedStyle, measured on the parity host, tanda 102): the reference renderer is what we match. spec/page_view.md "monospace genérica".

---

<a id="fc_smooth_scroll_ms"></a>

### `FC_SMOOTH_SCROLL_MS`

`macro` | [include/freedom_config.h:31](../../include/freedom_config.h#L31)

```c
#define FC_SMOOTH_SCROLL_MS
```

Animated page scroll (spec/smooth_scroll.md): duration of one wheel/key scroll, as Firefox's general.smoothScroll durations (~150 ms), and the loop's wake interval while one is in flight (the paint itself paces the frames).

---

<a id="fc_smooth_scroll_frame_ms"></a>

### `FC_SMOOTH_SCROLL_FRAME_MS`

`macro` | [include/freedom_config.h:32](../../include/freedom_config.h#L32)

```c
#define FC_SMOOTH_SCROLL_FRAME_MS
```

---

<a id="fc_motion_geom_ms"></a>

### `FC_MOTION_GEOM_MS`

`macro` | [include/freedom_config.h:34](../../include/freedom_config.h#L34)

```c
#define FC_MOTION_GEOM_MS
```

While CSS animations run, how often a trusted page is told the geometry they change.

---

<a id="fc_gui_stall_log_ms"></a>

### `FC_GUI_STALL_LOG_MS`

`macro` | [include/freedom_config.h:37](../../include/freedom_config.h#L37)

```c
#define FC_GUI_STALL_LOG_MS
```

A main-loop turn longer than this is reported by FREEDOM_JS_PROFILE as a "stall" (make gstall): past this a keystroke or a pointer move is visibly late.

---

<a id="fc_img_threads"></a>

### `FC_IMG_THREADS`

`macro` | [include/freedom_config.h:39](../../include/freedom_config.h#L39)

```c
#define FC_IMG_THREADS
```

Parallel image transfers of one page (spec/page_load.md): Firefox's per-host connection count.

---

<a id="fc_key_response_ms"></a>

### `FC_KEY_RESPONSE_MS`

`macro` | [include/freedom_config.h:42](../../include/freedom_config.h#L42)

```c
#define FC_KEY_RESPONSE_MS
```

A key the page may still cancel scrolls the window anyway once the page took this long to answer (Firefox: apz.content_response_timeout).

---

<a id="fc_preview_script_bytes"></a>

### `FC_PREVIEW_SCRIPT_BYTES`

`macro` | [include/freedom_config.h:45](../../include/freedom_config.h#L45)

```c
#define FC_PREVIEW_SCRIPT_BYTES
```

First paint before the scripts (spec/page_load.md): a page with less inline script than this and no external one is not worth a second derivation, and a page complete within the hold never flashes.

---

<a id="fc_preview_hold_ms"></a>

### `FC_PREVIEW_HOLD_MS`

`macro` | [include/freedom_config.h:46](../../include/freedom_config.h#L46)

```c
#define FC_PREVIEW_HOLD_MS
```

---

<a id="fc_layout_wait_ms"></a>

### `FC_LAYOUT_WAIT_MS`

`macro` | [include/freedom_config.h:49](../../include/freedom_config.h#L49)

```c
#define FC_LAYOUT_WAIT_MS
```

A load script that measures (spec/js_geom.md 11): how long it waits for the window to lay out, and how many times the last layout's cost must pass before a changed page is laid out again.

---

<a id="fc_layout_spacing"></a>

### `FC_LAYOUT_SPACING`

`macro` | [include/freedom_config.h:50](../../include/freedom_config.h#L50)

```c
#define FC_LAYOUT_SPACING
```

---

<a id="fc_smooth_scroll_anchor_ms"></a>

### `FC_SMOOTH_SCROLL_ANCHOR_MS`

`macro` | [include/freedom_config.h:53](../../include/freedom_config.h#L53)

```c
#define FC_SMOOTH_SCROLL_ANCHOR_MS
```

A fragment jump under `scroll-behavior: smooth` crosses a whole page, not a wheel notch: longer, like Firefox's smooth scrollIntoView (spec/anchor.md).

---

<a id="fc_anchor_hold_ms"></a>

### `FC_ANCHOR_HOLD_MS`

`macro` | [include/freedom_config.h:56](../../include/freedom_config.h#L56)

```c
#define FC_ANCHOR_HOLD_MS
```

How long a landed document's fragment is re-applied while its height still moves (late images, scripts) and the user has not scrolled (spec/anchor.md 3).

---

<a id="fc_js_fragment_depth"></a>

### `FC_JS_FRAGMENT_DEPTH`

`macro` | [include/freedom_config.h:59](../../include/freedom_config.h#L59)

```c
#define FC_JS_FRAGMENT_DEPTH
```

A hashchange listener that sets the hash again re-enters the fragment navigation; past this depth the request is dropped, like JS_NAV_MAX for redirects (spec/anchor.md 3b).

---

<a id="fc_trusted_js_budget_ms"></a>

### `FC_TRUSTED_JS_BUDGET_MS`

`macro` | [include/freedom_config.h:69](../../include/freedom_config.h#L69)

```c
#define FC_TRUSTED_JS_BUDGET_MS
```

Page-wide script time budget (ms) for a TRUSTED page (allow.conf AND js.conf): a modern app (github's React bundle) needs well over the untrusted 1 s budget in an interpreter.

The user consented to this host; the per-task interrupt still applies. 60 s: the window runs the load off the UI thread, so a heavy app is slow, never frozen.

---

<a id="fc_trusted_task_budget_ms"></a>

### `FC_TRUSTED_TASK_BUDGET_MS`

`macro` | [include/freedom_config.h:75](../../include/freedom_config.h#L75)

```c
#define FC_TRUSTED_TASK_BUDGET_MS
```

Per-task budget (ms) AFTER the load for a trusted page: each timer round, handler or message delivery.

Firefox's slow-script threshold (dom.max_script_run_time). A proof-of-work captcha (hCaptcha's hsw) runs seconds in one task and was interrupted at the untrusted 1 s. The tab's and the frames' ticks run off the window's thread, so a long task is slow, not a frozen window.

---

<a id="fc_webext_task_budget_ms"></a>

### `FC_WEBEXT_TASK_BUDGET_MS`

`macro` | [include/freedom_config.h:79](../../include/freedom_config.h#L79)

```c
#define FC_WEBEXT_TASK_BUDGET_MS
```

Clock budget of one extension's content scripts in one phase (spec/webext.md section 6): its own, so a page that spent its budget does not silence the user's extensions.

---

<a id="fc_png_margin"></a>

### `FC_PNG_MARGIN`

`macro` | [include/freedom_config.h:83](../../include/freedom_config.h#L83)

```c
#define FC_PNG_MARGIN
```

Padding around the PNG export canvas (px): the document's content box is FC_PNG_PAGE_W minus twice this.

A page's own <html> margin overrides it.

---

<a id="fc_flex_measure_w"></a>

### `FC_FLEX_MEASURE_W`

`macro` | [include/freedom_config.h:94](../../include/freedom_config.h#L94)

```c
#define FC_FLEX_MEASURE_W
```

Wrap threshold in px used when measuring an item's MAX-CONTENT width: wide enough that no realistic line wraps, small enough to stay far from any overflow in the accumulating pen arithmetic.

A measurement device, not a layout value -- no rendered geometry is ever placed at this width.

---

<a id="fc_flex_min_measure_w"></a>

### `FC_FLEX_MIN_MEASURE_W`

`macro` | [include/freedom_config.h:100](../../include/freedom_config.h#L100)

```c
#define FC_FLEX_MIN_MEASURE_W
```

The other end of the same measuring stick (px): flowed this narrow, every legal break is taken, so the widest resulting line IS the item's MIN-CONTENT width (CSS Sizing 3 5.1).

Like FC_FLEX_MEASURE_W it is a measurement device, not a layout value.

---

<a id="fc_font_chain_max"></a>

### `FC_FONT_CHAIN_MAX`

`macro` | [include/freedom_config.h:105](../../include/freedom_config.h#L105)

```c
#define FC_FONT_CHAIN_MAX
```

Ceiling on the inherited font-size chain the renderer resolves per element.

The chain depth is chosen by the attacker, so this is an anti-DoS bound: the walk is iterative and capped here, never recursive.

---

<a id="fc_max_boxes"></a>

### `FC_MAX_BOXES`

`macro` | [include/freedom_config.h:110](../../include/freedom_config.h#L110)

```c
#define FC_MAX_BOXES
```

Ceiling on the per-page box registry.

Coupled to the out-of-flow resolver's indexed storage by _Static_assert in page_view.c -- a normal page can exceed a lower value, which is a render bug, not a DoS bound.

---

<a id="fc_font_fallback_px"></a>

### `FC_FONT_FALLBACK_PX`

`macro` | [include/freedom_config.h:115](../../include/freedom_config.h#L115)

```c
#define FC_FONT_FALLBACK_PX
```

Fallback font size in px when a text shape carries no resolved size.

Single source for the former scattered 16.0 literals in painters and harnesses; matches the UA root size so fallback text measures like body.

---

<a id="fc_ui_font_size"></a>

### `FC_UI_FONT_SIZE`

`macro` | [include/freedom_config.h:119](../../include/freedom_config.h#L119)

```c
#define FC_UI_FONT_SIZE
```

Chrome font size in px for the minimal Wayland UI shell.

Formerly duplicated as UI_FONT_SIZE in gui/ui_render.c and gui/browser_ui_internal.h.

---

<a id="fc_max_author_css_bytes"></a>

### `FC_MAX_AUTHOR_CSS_BYTES`

`macro` | [include/freedom_config.h:127](../../include/freedom_config.h#L127)

```c
#define FC_MAX_AUTHOR_CSS_BYTES
```

Ceiling on the author CSS text one page may feed the parser: the document's <style> blocks plus its fetched <link> sheets, together.

It is an anti-DoS bound on parser memory and time, and it must sit ABOVE what real pages ship: github.com's front page links ~2.4 MB of distinct CSS, and the former 1 MiB value was consumed by its four colour-theme sheets alone, so the layout sheets that follow them were dropped whole and the page rendered unstyled.

---

<a id="fc_shc_max_text_bytes"></a>

### `FC_SHC_MAX_TEXT_BYTES`

`macro` | [include/freedom_config.h:133](../../include/freedom_config.h#L133)

```c
#define FC_SHC_MAX_TEXT_BYTES
```

Largest stylesheet text (author CSS plus the prepended UA sheet) whose parsed form the worker retains between view derivations (spec/sheet_cache.md).

The retained copy of the text is the cache key, so this bounds that copy; a longer text is parsed on every derivation exactly as before the cache existed.

---

<a id="fc_shc_max_queries"></a>

### `FC_SHC_MAX_QUERIES`

`macro` | [include/freedom_config.h:139](../../include/freedom_config.h#L139)

```c
#define FC_SHC_MAX_QUERIES
```

Most root-matcher questions one parse may record for replay (spec/sheet_cache.md).

Each is a compact selector copy re-asked on every later derivation, so the bound caps both memory and the cost of a hit; a sheet that asks more is simply not retained. Sized against what real pages ask (measured on the allowlist corpus).

---

<a id="fc_mask_cache_bytes"></a>

### `FC_MASK_CACHE_BYTES`

`macro` | [include/freedom_config.h:144](../../include/freedom_config.h#L144)

```c
#define FC_MASK_CACHE_BYTES
```

Blurred box-shadow masks the window retains across frames (spec/mask_cache.md): the byte budget of all retained A8 buffers and how many masks.

A mask is a function of its geometry alone, so it stays valid across scrolls, frames and documents; LRU bounds the memory.

---

<a id="fc_mask_cache_entries"></a>

### `FC_MASK_CACHE_ENTRIES`

`macro` | [include/freedom_config.h:145](../../include/freedom_config.h#L145)

```c
#define FC_MASK_CACHE_ENTRIES
```

---

<a id="fc_scaled_max_pixels"></a>

### `FC_SCALED_MAX_PIXELS`

`macro` | [include/freedom_config.h:149](../../include/freedom_config.h#L149)

```c
#define FC_SCALED_MAX_PIXELS
```

The largest picture, in device pixels, whose resampled copy the window retains (spec/scaled_picture.md): one copy per decoded picture, freed with it.

---

<a id="fc_blur_cache_bytes"></a>

### `FC_BLUR_CACHE_BYTES`

`macro` | [include/freedom_config.h:152](../../include/freedom_config.h#L152)

```c
#define FC_BLUR_CACHE_BYTES
```

Blurs of [`filter`](src.shims.xpath.js.md#filter)/`backdrop-filter` the window retains across frames (spec/blur_cache.md).

---

<a id="fc_blur_cache_entries"></a>

### `FC_BLUR_CACHE_ENTRIES`

`macro` | [include/freedom_config.h:153](../../include/freedom_config.h#L153)

```c
#define FC_BLUR_CACHE_ENTRIES
```

---

<a id="fc_lazy_image_margin_px"></a>

### `FC_LAZY_IMAGE_MARGIN_PX`

`macro` | [include/freedom_config.h:156](../../include/freedom_config.h#L156)

```c
#define FC_LAZY_IMAGE_MARGIN_PX
```

Distance (px) beyond the viewport at which a loading="lazy" image starts loading.

---

<a id="fc_tab_op_net_budget_ms"></a>

### `FC_TAB_OP_NET_BUDGET_MS`

`macro` | [include/freedom_config.h:162](../../include/freedom_config.h#L162)

```c
#define FC_TAB_OP_NET_BUDGET_MS
```

Wall time (ms) the trusted parent spends serving ONE worker operation's network requests after the page load (a timer, click or observer callback).

The fetch is synchronous in the GUI thread, so this bounds how long a slow server can freeze the window; once spent, the rest of that operation's requests fail (status 0) instead of blocking.

---

<a id="fc_net_load_settle_ms"></a>

### `FC_NET_LOAD_SETTLE_MS`

`macro` | [include/freedom_config.h:169](../../include/freedom_config.h#L169)

```c
#define FC_NET_LOAD_SETTLE_MS
```

Deferred XHR/fetch delivery (spec/subreq_async.md, "Entrega con plazo").

The first view of a page waits at most FC_NET_LOAD_SETTLE_MS for its in-flight requests (a dead ad host must not hold the page back); what is still running is delivered by later ticks, which the worker asks for at most every FC_NET_POLL_MS while anything is pending (100 ms: an 8 s dead request costs 80 of the window's 240 ticks per load, not all of them).

---

<a id="fc_net_poll_ms"></a>

### `FC_NET_POLL_MS`

`macro` | [include/freedom_config.h:170](../../include/freedom_config.h#L170)

```c
#define FC_NET_POLL_MS
```

---

<a id="fc_net_tick_settle_ms"></a>

### `FC_NET_TICK_SETTLE_MS`

`macro` | [include/freedom_config.h:173](../../include/freedom_config.h#L173)

```c
#define FC_NET_TICK_SETTLE_MS
```

A tick or click waits this long for the requests its handlers issued: a typical API answers in the same operation, as before the plazo existed.

---

<a id="fc_hover_view_ms"></a>

### `FC_HOVER_VIEW_MS`

`macro` | [include/freedom_config.h:175](../../include/freedom_config.h#L175)

```c
#define FC_HOVER_VIEW_MS
```

A page whose view takes longer than this (ms) to derive does not follow :hover/:active.

---

<a id="fc_table_track_max_px"></a>

### `FC_TABLE_TRACK_MAX_PX`

`macro` | [include/freedom_config.h:179](../../include/freedom_config.h#L179)

```c
#define FC_TABLE_TRACK_MAX_PX
```

Widest column track (px) a table hands the grid engine: far past any real page, and small enough that TL_MAX_COLS of them sum inside an int.

---

<a id="fc_wasm_max_module_bytes"></a>

### `FC_WASM_MAX_MODULE_BYTES`

`macro` | [include/freedom_config.h:182](../../include/freedom_config.h#L182)

```c
#define FC_WASM_MAX_MODULE_BYTES
```

WebAssembly in the confined worker (spec/js_wasm.md): anti-DoS bounds.

---

<a id="fc_wasm_max_pages"></a>

### `FC_WASM_MAX_PAGES`

`macro` | [include/freedom_config.h:183](../../include/freedom_config.h#L183)

```c
#define FC_WASM_MAX_PAGES
```

one module's bytes

---

<a id="fc_wasm_stack_bytes"></a>

### `FC_WASM_STACK_BYTES`

`macro` | [include/freedom_config.h:184](../../include/freedom_config.h#L184)

```c
#define FC_WASM_STACK_BYTES
```

1 GiB of linear memory

---

<a id="fc_wasm_insn_per_call"></a>

### `FC_WASM_INSN_PER_CALL`

`macro` | [include/freedom_config.h:185](../../include/freedom_config.h#L185)

```c
#define FC_WASM_INSN_PER_CALL
```

interpreter operand stack

---

<a id="fc_wasm_max_imports"></a>

### `FC_WASM_MAX_IMPORTS`

`macro` | [include/freedom_config.h:186](../../include/freedom_config.h#L186)

```c
#define FC_WASM_MAX_IMPORTS
```

metered instructions per call

---

<a id="fc_worker_data_bytes"></a>

### `FC_WORKER_DATA_BYTES`

`macro` | [include/freedom_config.h:189](../../include/freedom_config.h#L189)

```c
#define FC_WORKER_DATA_BYTES
```

RLIMIT_DATA of a page worker (spec/os_sandbox.md 14): a hostile page cannot drive the host into the kernel's OOM killer.

Above every in-worker budget combined (JS heap, WASM, images).

---

<a id="fc_trusted_js_heap_bytes"></a>

### `FC_TRUSTED_JS_HEAP_BYTES`

`macro` | [include/freedom_config.h:192](../../include/freedom_config.h#L192)

```c
#define FC_TRUSTED_JS_HEAP_BYTES
```

JS heap of a trusted page (allow.conf AND js.conf): a modern app or a large ArrayBuffer needs more than the 256 MiB default; with FC_WASM_HEAP_BYTES it stays well inside FC_WORKER_DATA_BYTES.

---

<a id="fc_wasm_heap_bytes"></a>

### `FC_WASM_HEAP_BYTES`

`macro` | [include/freedom_config.h:193](../../include/freedom_config.h#L193)

```c
#define FC_WASM_HEAP_BYTES
```

---

<a id="fc_canvas_max_pixels"></a>

### `FC_CANVAS_MAX_PIXELS`

`macro` | [include/freedom_config.h:196](../../include/freedom_config.h#L196)

```c
#define FC_CANVAS_MAX_PIXELS
```

Canvas 2D and script images (spec/canvas2d.md, spec/js_canvas.md).

---

<a id="fc_canvas_total_bytes"></a>

### `FC_CANVAS_TOTAL_BYTES`

`macro` | [include/freedom_config.h:197](../../include/freedom_config.h#L197)

```c
#define FC_CANVAS_TOTAL_BYTES
```

one canvas (Firefox-class)

---

<a id="fc_canvas_max_live"></a>

### `FC_CANVAS_MAX_LIVE`

`macro` | [include/freedom_config.h:198](../../include/freedom_config.h#L198)

```c
#define FC_CANVAS_MAX_LIVE
```

all live canvases of a worker

---

<a id="fc_links_max"></a>

### `FC_LINKS_MAX`

`macro` | [include/freedom_config.h:199](../../include/freedom_config.h#L199)

```c
#define FC_LINKS_MAX
```

canvases with a context per worker

---

<a id="fc_link_href_max"></a>

### `FC_LINK_HREF_MAX`

`macro` | [include/freedom_config.h:200](../../include/freedom_config.h#L200)

```c
#define FC_LINK_HREF_MAX
```

elements / hrefs of one view's link table

---

<a id="fc_canvas_view_bytes"></a>

### `FC_CANVAS_VIEW_BYTES`

`macro` | [include/freedom_config.h:201](../../include/freedom_config.h#L201)

```c
#define FC_CANVAS_VIEW_BYTES
```

bytes of one href in it

---

<a id="fc_frame_img_memo_entries"></a>

### `FC_FRAME_IMG_MEMO_ENTRIES`

`macro` | [include/freedom_config.h:202](../../include/freedom_config.h#L202)

```c
#define FC_FRAME_IMG_MEMO_ENTRIES
```

canvas pixels carried by one view

---

<a id="fc_image_png_max"></a>

### `FC_IMAGE_PNG_MAX`

`macro` | [include/freedom_config.h:203](../../include/freedom_config.h#L203)

```c
#define FC_IMAGE_PNG_MAX
```

decoded frame images kept per page

---

<a id="fc_clipboard_max"></a>

### `FC_CLIPBOARD_MAX`

`macro` | [include/freedom_config.h:204](../../include/freedom_config.h#L204)

```c
#define FC_CLIPBOARD_MAX
```

"Copy Image": the PNG made of it

---

<a id="fc_frame_img_memo_bytes"></a>

### `FC_FRAME_IMG_MEMO_BYTES`

`macro` | [include/freedom_config.h:205](../../include/freedom_config.h#L205)

```c
#define FC_FRAME_IMG_MEMO_BYTES
```

text a page may copy (spec/js_clipboard.md)

---

<a id="fc_js_image_bytes"></a>

### `FC_JS_IMAGE_BYTES`

`macro` | [include/freedom_config.h:206](../../include/freedom_config.h#L206)

```c
#define FC_JS_IMAGE_BYTES
```

---

<a id="fc_ext_storage_save_ms"></a>

### `FC_EXT_STORAGE_SAVE_MS`

`macro` | [include/freedom_config.h:209](../../include/freedom_config.h#L209)

```c
#define FC_EXT_STORAGE_SAVE_MS
```

Extension storage.local/sync: at most one sealed save per this many ms (spec/ext_background.md 4b).

---

<a id="fc_webrequest_timeout_ms"></a>

### `FC_WEBREQUEST_TIMEOUT_MS`

`macro` | [include/freedom_config.h:212](../../include/freedom_config.h#L212)

```c
#define FC_WEBREQUEST_TIMEOUT_MS
```

How long a request waits for an extension that may block it (spec/web_request.md): a live background that does not answer cancels it; one still starting up lets it go.

---

<a id="fc_webrequest_late_ms"></a>

### `FC_WEBREQUEST_LATE_MS`

`macro` | [include/freedom_config.h:213](../../include/freedom_config.h#L213)

```c
#define FC_WEBREQUEST_LATE_MS
```

---

<a id="fc_webrequest_window_ms"></a>

### `FC_WEBREQUEST_WINDOW_MS`

`macro` | [include/freedom_config.h:214](../../include/freedom_config.h#L214)

```c
#define FC_WEBREQUEST_WINDOW_MS
```

and for one that already let a request run out of time

---

<a id="fc_ext_popup_w"></a>

### `FC_EXT_POPUP_W`

`macro` | [include/freedom_config.h:216](../../include/freedom_config.h#L216)

```c
#define FC_EXT_POPUP_W
```

An extension's action popup panel (spec/ext_pages.md 7): fixed width, height = its content.

---

<a id="fc_ext_popup_min_w"></a>

### `FC_EXT_POPUP_MIN_W`

`macro` | [include/freedom_config.h:219](../../include/freedom_config.h#L219)

```c
#define FC_EXT_POPUP_MIN_W
```

---
