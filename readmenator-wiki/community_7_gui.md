# gui

*Community 7 | 30 files | cohesion 0.94*

## Definition

This community groups 30 file(s) rooted at `gui` with dominant language c (cohesion 0.94). Central symbols: `ALIVE`, `BALANCE_MAX_LINES`, `BOX_HIT_MAX`, `BUI_CONIC_SLICES`, `FBW_COPY_BTN_H`, `FBW_COPY_BTN_W`, `FBW_GUTTER`, `FBW_H`. Core file: `gui/bui_shared.h` (424 symbols). Documented purpose: bui_border -- the four borders of a box (CSS Backgrounds 3 section 5)..

## Files

### `gui` (30 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 47 | no |
| `gui/bui_border.c` | c | utility | 8 | yes |
| `gui/bui_boxes.c` | c | utility | 26 | no |
| `gui/bui_clamp.c` | c | utility | 2 | yes |
| `gui/bui_container.c` | c | infrastructure | 19 | no |
| `gui/bui_control.c` | c | utility | 19 | yes |
| `gui/bui_docflow.c` | c | utility | 13 | no |
| `gui/bui_events.c` | c | infrastructure | 38 | no |
| `gui/bui_export.c` | c | utility | 33 | no |
| `gui/bui_fetch.c` | c | utility | 50 | no |
| `gui/bui_flow.c` | c | utility | 21 | no |
| `gui/bui_frame.c` | c | utility | 24 | no |
| `gui/bui_freebug.c` | c | utility | 37 | no |
| `gui/bui_hit.c` | c | utility | 39 | no |
| `gui/bui_items.c` | c | utility | 49 | no |
| `gui/bui_keys.c` | c | utility | 48 | no |
| `gui/bui_layout.h` | h | presentation | 82 | no |
| `gui/bui_load.c` | c | utility | 64 | no |
| `gui/bui_media.c` | c | utility | 20 | no |
| `gui/bui_minsize.c` | c | utility | 7 | yes |

*... and 10 more files in this community.*


## Key Symbols

- `_GNU_SOURCE` (macro, `gui/browser_ui.c:10`) `#define _GNU_SOURCE`
- `now_ms` (function, `gui/browser_ui.c:18`) `uint64_t now_ms(void)` - Owns the window lifecycle: shm buffers, the redraw entry point, the pointer, the seat/registry wirin
- `apply_theme` (function, `gui/browser_ui.c:24`) `void apply_theme(browser_window *w)`
- `apply_zoom` (function, `gui/browser_ui.c:38`) `void apply_zoom(browser_window *w)` - Applies a new zoom level: rebuild the theme and repaint. The page is laid out fresh from w->theme on
- `buffer_release` (function, `gui/browser_ui.c:49`) `static void buffer_release(void *data, struct wl_buffer *wl_buffer)`
- `fb_buffer_release` (function, `gui/browser_ui.c:60`) `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` - Freebug's window keeps its single buffer: its user data is the freebug window, not a * browser_windo
- `destroy_buffer` (function, `gui/browser_ui.c:63`) `static void destroy_buffer(browser_window *w)`
- `make_slot` (function, `gui/browser_ui.c:73`) `static int make_slot(browser_window *w, int i, size_t size, int stride)`
- `ensure_buffer` (function, `gui/browser_ui.c:98`) `int ensure_buffer(browser_window *w)` - Selects the slot to paint into and points the legacy aliases (buffer/shm_data/cairo_surface) * at it
- `set_cursor` (function, `gui/browser_ui.c:119`) `static void set_cursor(browser_window *w, int cur_kind)` - Applies the appropriate Wayland cursor for the given CSS cursor value. * A no-op when no themed curs
- `element` (function, `gui/browser_ui.c:149`) `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the han`
- `update_hover` (function, `gui/browser_ui.c:161`) `void update_hover(browser_window *w)` - The pointer shape: the page's `cursor` when it set one, else a hand over a link or * an actionable c
- `update_hover_inner` (function, `gui/browser_ui.c:167`) `static void update_hover_inner(browser_window *w)`
- `ptr_enter` (function, `gui/browser_ui.c:210`) `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,`
- `ptr_leave` (function, `gui/browser_ui.c:228`) `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surfa`
- `ptr_motion` (function, `gui/browser_ui.c:246`) `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x,`
- `stop_loading` (function, `gui/browser_ui.c:277`) `int stop_loading(browser_window *w)` - Stop (spec/browser.md 3c): the in-flight navigation is superseded -- its transfer aborts at the next
- `load_current` (function, `gui/browser_ui.c:289`) `void load_current(browser_window *w)`
- `go_omnibox` (function, `gui/browser_ui.c:302`) `void go_omnibox(browser_window *w)` - Commits the URL bar like a real omnibox: an existing local file is opened as before; otherwise url_o
- `ptr_button` (function, `gui/browser_ui.c:356`) `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t`
- `scroll_line_px` (function, `gui/browser_ui.c:630`) `double scroll_line_px(const browser_window *w)` - /* Clicking non-input: dispatch blur on old if any. if (old_nid != DOM_NODE_NONE) dispatch_js_event(
- `scroll_max` (function, `gui/browser_ui.c:635`) `double scroll_max(const browser_window *w)` - (void)frag_at_point(w, w->ptr_x, w->ptr_y, &hit_bid); const rd_block *proxy = submit_proxy_for_box(w
- `smooth_scroll_step` (function, `gui/browser_ui.c:651`) `static int smooth_scroll_step(browser_window *w)` - Cancel by observation (spec/smooth_scroll.md): a scroll offset the animation did not write means ano
- `scroll_goal` (function, `gui/browser_ui.c:662`) `double scroll_goal(browser_window *w)` - Where the page is heading: a running animation's target, else where it is. Steps * accumulate on it,
- `scroll_animate_to_ms` (function, `gui/browser_ui.c:669`) `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` - Scrolls the page to target (clamped to the document) over dur_ms, animated unless * disabled.
- `scroll_animate_to` (function, `gui/browser_ui.c:687`) `void scroll_animate_to(browser_window *w, double target)`
- `ptr_axis` (function, `gui/browser_ui.c:691`) `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,`
- `ptr_frame` (function, `gui/browser_ui.c:724`) `static void ptr_frame(void *d, struct wl_pointer *p)`
- `ptr_axis_source` (function, `gui/browser_ui.c:730`) `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` - dom_node_id nid = node_at_point(w, w->ptr_x, w->ptr_y); if (nid != DOM_NODE_NONE) { dispatch_mouse_e
- `ptr_axis_stop` (function, `gui/browser_ui.c:735`) `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 29
- Cross-boundary resolved imports (EXTRACTED): 2

## Connections

- [EXTRACTED] depends_on community 6 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 7 <-> 0 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.

## Risks

- [dataflow DEAD_STORE] `gui/bui_border.c:98` `paint_box_borders` `bw`: `bw` assigned at line 98 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:115` `paint_box_borders` `on`: `on` assigned at line 115 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:164` `cairo_set_dash` `on`: `on` assigned at line 164 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:199` `convention` `nr`: `nr` assigned at line 199 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:200` `convention` `ng`: `ng` assigned at line 200 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:201` `convention` `nb`: `nb` assigned at line 201 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:98` `close_top_box` `capped`: `capped` assigned at line 98 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:883` `reconcile_boxes_below` `n`: `n` assigned at line 883 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1024` `descriptor` `sb`: `sb` assigned at line 1024 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1025` `descriptor` `sr`: `sr` assigned at line 1025 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1026` `descriptor` `so`: `so` assigned at line 1026 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1244` `own` `ih`: `ih` assigned at line 1244 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:260` `draw_area_text` `tw`: `tw` assigned at line 260 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_docflow.c:304` `position_boxes` `gx`: `gx` assigned at line 304 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_docflow.c:305` `position_boxes` `gy`: `gy` assigned at line 305 but never read afterwards.

## Open Questions

- Why do 25 file(s) lack file-level docs (e.g. `gui/browser_ui.c`)? What purpose do they serve?
- What would break if the most connected file in gui changed?
- Should gui be split, given cohesion 0.94?

## Sources

- `gui/browser_ui.c`
- `gui/bui_border.c`
- `gui/bui_boxes.c`
- `gui/bui_clamp.c`
- `gui/bui_container.c`
- `gui/bui_control.c`
- `gui/bui_docflow.c`
- `gui/bui_events.c`
- `gui/bui_export.c`
- `gui/bui_fetch.c`
- `gui/bui_flow.c`
- `gui/bui_frame.c`
- `gui/bui_freebug.c`
- `gui/bui_hit.c`
- `gui/bui_items.c`
- `gui/bui_keys.c`
- `gui/bui_layout.h`
- `gui/bui_load.c`
- `gui/bui_media.c`
- `gui/bui_minsize.c`
- *... and 10 more*
