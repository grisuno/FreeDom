# Symbols (page 1 of 23)
Pages: [SYMBOLS.md](SYMBOLS.md), [SYMBOLS_p2.md](SYMBOLS_p2.md), [SYMBOLS_p3.md](SYMBOLS_p3.md), [SYMBOLS_p4.md](SYMBOLS_p4.md), [SYMBOLS_p5.md](SYMBOLS_p5.md), [SYMBOLS_p6.md](SYMBOLS_p6.md), [SYMBOLS_p7.md](SYMBOLS_p7.md), [SYMBOLS_p8.md](SYMBOLS_p8.md), [SYMBOLS_p9.md](SYMBOLS_p9.md), [SYMBOLS_p10.md](SYMBOLS_p10.md), [SYMBOLS_p11.md](SYMBOLS_p11.md), [SYMBOLS_p12.md](SYMBOLS_p12.md), [SYMBOLS_p13.md](SYMBOLS_p13.md), [SYMBOLS_p14.md](SYMBOLS_p14.md), [SYMBOLS_p15.md](SYMBOLS_p15.md), [SYMBOLS_p16.md](SYMBOLS_p16.md), [SYMBOLS_p17.md](SYMBOLS_p17.md), [SYMBOLS_p18.md](SYMBOLS_p18.md), [SYMBOLS_p19.md](SYMBOLS_p19.md), [SYMBOLS_p20.md](SYMBOLS_p20.md), [SYMBOLS_p21.md](SYMBOLS_p21.md), [SYMBOLS_p22.md](SYMBOLS_p22.md), [SYMBOLS_p23.md](SYMBOLS_p23.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `list_unique_crashes` | function | `app.py:39` | `def list_unique_crashes()` |
| `read_fuzz_stats` | function | `app.py:30` | `def read_fuzz_stats()` |
| `run_freedom_headless` | function | `app.py:47` | `def run_freedom_headless(payload_path)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_anchor.c:37` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_decode` | function | `fuzz/fuzz_anchor.c:15` | `static void check_decode(const char *frag)` |
| `check_location` | function | `fuzz/fuzz_anchor.c:23` | `static void check_location(const char *frag)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_app_menu.c:23` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `finite_rect` | function | `fuzz/fuzz_app_menu.c:19` | `static void finite_rect(am_rect r)` |
| `take` | function | `fuzz/fuzz_app_menu.c:13` | `static double take(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_blur.c:25` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ref_line` | function | `fuzz/fuzz_box_blur.c:12` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_hit.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXR` | macro | `fuzz/fuzz_box_hit.c:13` | `#define MAXR` |
| `valid_in` | function | `fuzz/fuzz_box_hit.c:15` | `static int valid_in(const bh_rect *b, double px, double py)` |
| `FB_MAX` | macro | `fuzz/fuzz_box_tree.c:8` | `#define FB_MAX` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_tree.c:16` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `order` | function | `fuzz/fuzz_box_tree.c:11` | `* order (spec/compositor.md "Anidado"): the output is a permutation of the positioned * boxes, and a non-negative...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_browser.c:53` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `SNAP_MAX` | macro | `fuzz/fuzz_browser.c:17` | `#define SNAP_MAX` |
| `_POSIX_C_SOURCE` | macro | `fuzz/fuzz_browser.c:8` | `#define _POSIX_C_SOURCE` |
| `invariants` | function | `fuzz/fuzz_browser.c:48` | `static void invariants(const browser_state *bs)` |
| `pos` | type_alias | `fuzz/fuzz_browser.c:18` | `typedef struct snap { size_t n, pos;` |
| `snap` | struct | `fuzz/fuzz_browser.c:19` | `` |
| `snap_check` | function | `fuzz/fuzz_browser.c:41` | `static void snap_check(const snap *s, const browser_state *bs)` |
| `snap_free` | function | `fuzz/fuzz_browser.c:25` | `static void snap_free(snap *s)` |
| `snap_take` | function | `fuzz/fuzz_browser.c:30` | `static void snap_take(snap *s, const browser_state *bs)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_canvas2d.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `num` | function | `fuzz/fuzz_canvas2d.c:13` | `static double num(const uint8_t **p, const uint8_t *end)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_chrome_layout.c:30` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_rect` | function | `fuzz/fuzz_chrome_layout.c:25` | `static void check_rect(chl_rect r)` |
| `take_double` | function | `fuzz/fuzz_chrome_layout.c:15` | `static double take_double(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css.c:94` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fuzz_root_match` | function | `fuzz/fuzz_css.c:80` | `static int fuzz_root_match(void *ctx, const css_sel *sel)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css_counter.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css_import.c:50` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_emit` | function | `fuzz/fuzz_css_import.c:15` | `static int fz_emit(void *ctx, const char *s, size_t n)` |
| `fz_out` | struct | `fuzz/fuzz_css_import.c:13` | `` |
| `fz_resolve` | function | `fuzz/fuzz_css_import.c:25` | `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `there` | function | `fuzz/fuzz_css_nest.c:7` | `* safety and the bound are required there (spec/css_nest.md). */ #include <stddef.h> #include <st...` |
| `worker` | function | `fuzz/fuzz_data_url.c:6` | `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, never  * interpreted...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_doc_title.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dom.c:48` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ensure_built` | function | `fuzz/fuzz_dom.c:41` | `static void ensure_built(void)` |
| `pass` | function | `fuzz/fuzz_dom_debug.c:8` | `* the measure pass (cap 0) must agree with the would-write return value.  *  * Build & run: make ...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_download.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_exact_key.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_fb_cmdline.c:5` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_find_text.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXP` | macro | `fuzz/fuzz_find_text.c:9` | `#define MAXP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_freebug.c:37` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_grid_minmax.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `NMAX` | macro | `fuzz/fuzz_grid_minmax.c:12` | `#define NMAX` |
| `rd_i32` | function | `fuzz/fuzz_grid_minmax.c:14` | `static int rd_i32(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_group_index.c:9` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_hls.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_identity.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_image_decode.c:33` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `poke_and_free` | function | `fuzz/fuzz_image_decode.c:22` | `static void poke_and_free(img_pixels *px)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_img_memo.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fr` | function | `fuzz/fuzz_img_memo.c:12` | `static void fr(void *v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_import_map.c:24` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fres` | function | `fuzz/fuzz_import_map.c:17` | `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_input_queue.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `FUZZ_JSDOM_MAX_NODES` | macro | `fuzz/fuzz_js_dom.c:39` | `#define FUZZ_JSDOM_MAX_NODES` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_dom.c:41` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_dom_parent` | function | `fuzz/fuzz_js_dom.c:34` | `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_geom.c:27` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_parent` | struct | `fuzz/fuzz_js_geom.c:17` | `` |
| `fz_parent_of` | function | `fuzz/fuzz_js_geom.c:20` | `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_sandbox.c:48` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_fetch` | function | `fuzz/fuzz_js_sandbox.c:33` | `static char *fz_fetch(void *host, const char *url, size_t *len)` |
| `fz_mod` | struct | `fuzz/fuzz_js_sandbox.c:21` | `` |
| `fz_resolve` | function | `fuzz/fuzz_js_sandbox.c:23` | `static int fz_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz)` |
| `js_sandbox` | function | `fuzz/fuzz_js_sandbox.c:2` | `* libFuzzer harness for js_sandbox (Hito 3). * * Goal: arbitrary bytes treated as untrusted script through the full...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_link_preview.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `KEYS` | macro | `fuzz/fuzz_mask_cache.c:13` | `#define KEYS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_mask_cache.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `key_for` | function | `fuzz/fuzz_mask_cache.c:15` | `static mkc_key key_for(unsigned id, int w, int h)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_frames.c:34` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `rd` | function | `fuzz/fuzz_media_frames.c:13` | `static int rd(void *c, void *buf, size_t n)` |
| `sink` | struct | `fuzz/fuzz_media_frames.c:20` | `` |
| `src` | struct | `fuzz/fuzz_media_frames.c:12` | `` |
| `wr` | function | `fuzz/fuzz_media_frames.c:21` | `static int wr(void *c, void *buf, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_probe.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_msg_port.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `mch` | struct | `fuzz/fuzz_msg_port.c:9` | `` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_nav_token.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `POOL` | macro | `fuzz/fuzz_nav_token.c:11` | `#define POOL` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_net_guard.c:15` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `private` | function | `fuzz/fuzz_net_guard.c:3` | `* for text the binary classifier would call private (the two cannot disagree);` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_pdf_export.c:30` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_popup_link.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `mlink` | struct | `fuzz/fuzz_popup_link.c:10` | `` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_prefetch.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_prefs.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_scroll_req.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_settings_page.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_site_panel.c:33` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_rect` | function | `fuzz/fuzz_site_panel.c:28` | `static void check_rect(chl_rect r)` |
| `check_text` | function | `fuzz/fuzz_site_panel.c:20` | `static void check_text(const char *s, size_t cap)` |
| `take_double` | function | `fuzz/fuzz_site_panel.c:14` | `static double take_double(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_smooth_scroll.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_smooth_scroll.c:11` | `static double take(const uint8_t **d, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_svg_render.c:24` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_table_layout.c:24` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `attr_get` | function | `fuzz/fuzz_table_layout.c:17` | `static const char *attr_get(void *ctx, const char *name, size_t *len)` |
| `attr_src` | struct | `fuzz/fuzz_table_layout.c:15` | `` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_text_case.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ASCII` | function | `fuzz/fuzz_text_shape.c:56` | `* printable ASCII (one run, the requested face) the two must agree. */ double m = tsh_measure(&f, px, text, len);` |
| `FZ_CAP` | macro | `fuzz/fuzz_text_shape.c:23` | `#define FZ_CAP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_text_shape.c:25` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `glyph` | function | `fuzz/fuzz_text_shape.c:54` | `* one lacks a glyph (spec/text_shape.md 8);` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url.c:59` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_split` | function | `fuzz/fuzz_url.c:31` | `static void check_split(const char *url)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_video_controls.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_video_controls.c:8` | `static double take(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wasm.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `FZ_GLYPHS` | macro | `fuzz/fuzz_webfont_register.c:24` | `#define FZ_GLYPHS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont_register.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `_GNU_SOURCE` | macro | `gui/browser_ui.c:10` | `#define _GNU_SOURCE` |
| `absolute_start` | function | `gui/browser_ui.c:877` | `static const char *absolute_start(const char *start, char *abs, size_t cap)` |
| `apply_theme` | function | `gui/browser_ui.c:24` | `void apply_theme(browser_window *w)` |
| `apply_zoom` | function | `gui/browser_ui.c:38` | `void apply_zoom(browser_window *w)` |
| `buffer_release` | function | `gui/browser_ui.c:49` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `cost` | function | `gui/browser_ui.c:1377` | `* measured cost (floor 33 ms = the existing ~30 fps ceiling):              * cheap pages paint at...` |
| `destroy_buffer` | function | `gui/browser_ui.c:63` | `static void destroy_buffer(browser_window *w)` |
| `element` | function | `gui/browser_ui.c:149` | `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand  * even without...` |
| `ensure_buffer` | function | `gui/browser_ui.c:98` | `int ensure_buffer(browser_window *w)` |
| `fb_buffer_release` | function | `gui/browser_ui.c:60` | `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `flow` | function | `gui/browser_ui.c:1355` | `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...` |
| `go_omnibox` | function | `gui/browser_ui.c:301` | `void go_omnibox(browser_window *w)` |
| `gui_eval_step` | function | `gui/browser_ui.c:821` | `static int gui_eval_step(browser_window *w, uint64_t now)` |
| `gui_is_idle` | function | `gui/browser_ui.c:798` | `static int gui_is_idle(const browser_window *w)` |
| `gui_timing_step` | function | `gui/browser_ui.c:804` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `load_current` | function | `gui/browser_ui.c:288` | `void load_current(browser_window *w)` |
| `make_slot` | function | `gui/browser_ui.c:73` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `moves` | function | `gui/browser_ui.c:1027` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `now_ms` | function | `gui/browser_ui.c:18` | `uint64_t now_ms(void)` |
| `ptr_axis` | function | `gui/browser_ui.c:679` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:727` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:718` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:723` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:344` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:210` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:712` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:228` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:245` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraws` | function | `gui/browser_ui.c:1014` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `registry_global` | function | `gui/browser_ui.c:763` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:785` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `saving` | function | `gui/browser_ui.c:908` | `* disables saving (never clobber);` |
| `scroll_animate_to` | function | `gui/browser_ui.c:675` | `void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:657` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_goal` | function | `gui/browser_ui.c:650` | `double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:618` | `double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:623` | `double scroll_max(const browser_window *w)` |
| `seat_caps` | function | `gui/browser_ui.c:745` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:756` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `set_cursor` | function | `gui/browser_ui.c:119` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:639` | `static int smooth_scroll_step(browser_window *w)` |
| `startup_abort_release` | function | `gui/browser_ui.c:862` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:276` | `int stop_loading(browser_window *w)` |
| `ui_run_browser` | function | `gui/browser_ui.c:883` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `update_hover` | function | `gui/browser_ui.c:161` | `void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:167` | `static void update_hover_inner(browser_window *w)` |
| `BUI_CHROME_FONT` | macro | `gui/browser_ui_internal.h:127` | `#define BUI_CHROME_FONT` |
| `BUI_CHROME_FONT_SIZE` | macro | `gui/browser_ui_internal.h:128` | `#define BUI_CHROME_FONT_SIZE` |
| `BUI_URL_FONT_SIZE` | macro | `gui/browser_ui_internal.h:129` | `#define BUI_URL_FONT_SIZE` |
| `FREEDOM_BROWSER_UI_INTERNAL_H` | macro | `gui/browser_ui_internal.h:2` | `#define FREEDOM_BROWSER_UI_INTERNAL_H` |
| `UI_FONT_SIZE` | macro | `gui/browser_ui_internal.h:30` | `#define UI_FONT_SIZE` |
| `UI_HEADING_LEVELS` | macro | `gui/browser_ui_internal.h:32` | `#define UI_HEADING_LEVELS` |
| `UI_TEXT_MARGIN` | macro | `gui/browser_ui_internal.h:31` | `#define UI_TEXT_MARGIN` |
| `area` | function | `gui/browser_ui_internal.h:216` | `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...` |
| `b` | type_alias | `gui/browser_ui_internal.h:40` | `typedef struct ui_rgb { double r, g, b;` |
| `body_font` | type_alias | `gui/browser_ui_internal.h:42` | `typedef struct ui_theme { double body_font;` |
| `bui_chrome_font` | function | `gui/browser_ui_internal.h:166` | `void bui_chrome_font(cairo_t *cr, double size);` |
| `bui_chrome_view` | struct | `gui/browser_ui_internal.h:132` | `` |
| `bui_find_view` | struct | `gui/browser_ui_internal.h:151` | `` |
| `bui_link_status_flips` | function | `gui/browser_ui_internal.h:196` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` |
| `bui_menu_view` | struct | `gui/browser_ui_internal.h:202` | `` |
| `bui_paint_chrome` | function | `gui/browser_ui_internal.h:168` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` |
| `bui_paint_findbar` | function | `gui/browser_ui_internal.h:164` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);` |
| `bui_paint_link_status` | function | `gui/browser_ui_internal.h:191` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` |
| `bui_paint_menu` | function | `gui/browser_ui_internal.h:211` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);` |
| `bui_paint_site_panel` | function | `gui/browser_ui_internal.h:184` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` |
| `bui_paint_video_bar` | function | `gui/browser_ui_internal.h:180` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` |
| `bui_round_rect` | function | `gui/browser_ui_internal.h:175` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `bui_url_index_at` | function | `gui/browser_ui_internal.h:173` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` |
| `bui_url_text_x` | function | `gui/browser_ui_internal.h:171` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` |
| `set_rgb` | function | `gui/browser_ui_internal.h:120` | `void set_rgb(cairo_t *cr, ui_rgb c);` |
| `ui_rgb` | struct | `gui/browser_ui_internal.h:41` | `` |
| `ui_theme` | struct | `gui/browser_ui_internal.h:43` | `` |
| `ui_theme_mode` | enum | `gui/browser_ui_internal.h:107` | `` |
| `_GNU_SOURCE` | macro | `gui/bui_boxes.c:6` | `#define _GNU_SOURCE` |
| `behind` | function | `gui/bui_boxes.c:297` | `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...` |
| `box_line_visible` | function | `gui/bui_boxes.c:13` | `int box_line_visible(int style)` |
| `box_margin_bottom` | function | `gui/bui_boxes.c:278` | `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_margin_top` | function | `gui/bui_boxes.c:271` | `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_path_has` | function | `gui/bui_boxes.c:633` | `int box_path_has(const rd_doc *doc, int block_id, int want)` |
| `box_shrink_width` | function | `gui/bui_boxes.c:755` | `double box_shrink_width(cairo_t *cr, const browser_window *w,                                cons...` |
| `children` | function | `gui/bui_boxes.c:288` | `* own content rect onto the stack so its children (text or nested boxes) place inside  * it. At t...` |
| `close_top_box` | function | `gui/bui_boxes.c:69` | `static void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `col_spend_free_space` | function | `gui/bui_boxes.c:16` | `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)` |
| `column` | function | `gui/bui_boxes.c:539` | `*  * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...` |
| `columns` | function | `gui/bui_boxes.c:647` | `* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...` |
| `float_item_stop` | function | `gui/bui_boxes.c:664` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` |
| `it` | function | `gui/bui_boxes.c:1003` | `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...` |
| `multicol_fragment` | function | `gui/bui_boxes.c:10` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nested_stop` | function | `gui/bui_boxes.c:683` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `picture` | function | `gui/bui_boxes.c:871` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `rc_box_context` | function | `gui/bui_boxes.c:244` | `void rc_box_context(const rc_state *s, double content_w,                            double *ctx_l...` |
| `reconcile_boxes` | function | `gui/bui_boxes.c:1027` | `void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_layout ...` |
| `reconcile_boxes_below` | function | `gui/bui_boxes.c:864` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                                 ...` |
| `run_out_of_flow_below` | function | `gui/bui_boxes.c:745` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `table_box_shrink_width` | function | `gui/bui_boxes.c:694` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `treatment` | function | `gui/bui_boxes.c:935` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `wins` | function | `gui/bui_boxes.c:137` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `BUI_DISABLED` | macro | `gui/bui_chrome.c:30` | `#define BUI_DISABLED` |
| `BUI_FOCUS_RING` | macro | `gui/bui_chrome.c:28` | `#define BUI_FOCUS_RING` |
| `BUI_ICON_LINE` | macro | `gui/bui_chrome.c:19` | `#define BUI_ICON_LINE` |
| `BUI_INACTIVE_TEXT` | macro | `gui/bui_chrome.c:29` | `#define BUI_INACTIVE_TEXT` |
| `BUI_LS_FONT` | macro | `gui/bui_chrome.c:962` | `#define BUI_LS_FONT` |
| `BUI_LS_MAX_FRAC` | macro | `gui/bui_chrome.c:961` | `#define BUI_LS_MAX_FRAC` |
| `BUI_LS_PAD_X` | macro | `gui/bui_chrome.c:958` | `#define BUI_LS_PAD_X` |
| `BUI_LS_PAD_Y` | macro | `gui/bui_chrome.c:959` | `#define BUI_LS_PAD_Y` |
| `BUI_LS_RADIUS` | macro | `gui/bui_chrome.c:960` | `#define BUI_LS_RADIUS` |
| `BUI_PILL_RADIUS` | macro | `gui/bui_chrome.c:21` | `#define BUI_PILL_RADIUS` |
| `BUI_SPINNER_R` | macro | `gui/bui_chrome.c:24` | `#define BUI_SPINNER_R` |
| `BUI_SP_LABEL_W` | macro | `gui/bui_chrome.c:784` | `#define BUI_SP_LABEL_W` |
| `BUI_SP_RADIUS` | macro | `gui/bui_chrome.c:783` | `#define BUI_SP_RADIUS` |
| `BUI_STOP_HALF` | macro | `gui/bui_chrome.c:25` | `#define BUI_STOP_HALF` |
| `BUI_TAB_FADE` | macro | `gui/bui_chrome.c:23` | `#define BUI_TAB_FADE` |
| `BUI_TAB_PAD` | macro | `gui/bui_chrome.c:22` | `#define BUI_TAB_PAD` |
| `BUI_TAB_RADIUS` | macro | `gui/bui_chrome.c:20` | `#define BUI_TAB_RADIUS` |
| `BUI_TWO_PI` | macro | `gui/bui_chrome.c:18` | `#define BUI_TWO_PI` |
| `BUI_URL_END_PAD` | macro | `gui/bui_chrome.c:27` | `#define BUI_URL_END_PAD` |
| `BUI_URL_MEASURE` | macro | `gui/bui_chrome.c:31` | `#define BUI_URL_MEASURE` |
| `BUI_URL_TEXT_PAD` | macro | `gui/bui_chrome.c:26` | `#define BUI_URL_TEXT_PAD` |
| `BUI_VBAR_ALPHA` | macro | `gui/bui_chrome.c:900` | `#define BUI_VBAR_ALPHA` |
| `BUI_VKNOB_R` | macro | `gui/bui_chrome.c:902` | `#define BUI_VKNOB_R` |
| `BUI_VTEXT_SIZE` | macro | `gui/bui_chrome.c:903` | `#define BUI_VTEXT_SIZE` |
| `BUI_VTRACK_ALPHA` | macro | `gui/bui_chrome.c:901` | `#define BUI_VTRACK_ALPHA` |
| `bui_chrome_font` | function | `gui/bui_chrome.c:61` | `void bui_chrome_font(cairo_t *cr, double size)` |
| `bui_link_status_flips` | function | `gui/bui_chrome.c:964` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)` |
| `bui_paint_chrome` | function | `gui/bui_chrome.c:648` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)` |
| `bui_paint_findbar` | function | `gui/bui_chrome.c:734` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)` |
| `bui_paint_link_status` | function | `gui/bui_chrome.c:968` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,  ...` |
| `bui_paint_site_panel` | function | `gui/bui_chrome.c:817` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,  ...` |
| `bui_paint_video_bar` | function | `gui/bui_chrome.c:905` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)` |
| `bui_round_rect` | function | `gui/bui_chrome.c:35` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `bui_url_index_at` | function | `gui/bui_chrome.c:349` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)` |
| `bui_url_text_x` | function | `gui/bui_chrome.c:335` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)` |
| `find_button` | function | `gui/bui_chrome.c:714` | `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,     ...` |
| `glyph_info` | function | `gui/bui_chrome.c:210` | `static void glyph_info(cairo_t *cr, double cx, double cy)` |
| `glyph_lock` | function | `gui/bui_chrome.c:161` | `static void glyph_lock(cairo_t *cr, double cx, double cy)` |
| `glyph_overlay` | function | `gui/bui_chrome.c:192` | `static void glyph_overlay(cairo_t *cr, double cx, double cy)` |
| `glyph_page` | function | `gui/bui_chrome.c:200` | `static void glyph_page(cairo_t *cr, double cx, double cy)` |
| `glyph_shield` | function | `gui/bui_chrome.c:137` | `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)` |
| `glyph_warning` | function | `gui/bui_chrome.c:173` | `static void glyph_warning(cairo_t *cr, double cx, double cy)` |
| `icon_arrow` | function | `gui/bui_chrome.c:76` | `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_chevron` | function | `gui/bui_chrome.c:726` | `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_cross` | function | `gui/bui_chrome.c:107` | `static void icon_cross(cairo_t *cr, double cx, double cy, double h)` |
| `icon_menu` | function | `gui/bui_chrome.c:99` | `static void icon_menu(cairo_t *cr, double cx, double cy)` |
| `icon_plus` | function | `gui/bui_chrome.c:115` | `static void icon_plus(cairo_t *cr, double cx, double cy, double h)` |
| `icon_reload` | function | `gui/bui_chrome.c:87` | `static void icon_reload(cairo_t *cr, double cx, double cy)` |
| `icon_side_chevron` | function | `gui/bui_chrome.c:521` | `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_stroke` | function | `gui/bui_chrome.c:69` | `static void icon_stroke(cairo_t *cr)` |
| `mix_rgb` | function | `gui/bui_chrome.c:787` | `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` |
| `paint_find_field` | function | `gui/bui_chrome.c:665` | `static void paint_find_field(cairo_t *cr, const bui_find_view *v)` |
| `paint_identity` | function | `gui/bui_chrome.c:220` | `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_star` | function | `gui/bui_chrome.c:280` | `static void paint_star(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_tabstrip` | function | `gui/bui_chrome.c:554` | `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_toolbar` | function | `gui/bui_chrome.c:470` | `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_url` | function | `gui/bui_chrome.c:386` | `static void paint_url(cairo_t *cr, const bui_chrome_view *v)` |
| `rcx` | function | `gui/bui_chrome.c:66` | `static double rcx(chl_rect r)` |
| `rcy` | function | `gui/bui_chrome.c:67` | `static double rcy(chl_rect r)` |
| `round_button` | function | `gui/bui_chrome.c:459` | `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,       ...` |
| `set_rgba` | function | `gui/bui_chrome.c:57` | `static void set_rgba(cairo_t *cr, ui_rgb c, double a)` |
| `show_n` | function | `gui/bui_chrome.c:327` | `static void show_n(cairo_t *cr, const char *s, size_t n)` |
| `spinner` | function | `gui/bui_chrome.c:123` | `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)` |
| `star_path` | function | `gui/bui_chrome.c:269` | `static void star_path(cairo_t *cr, double cx, double cy, double ro)` |
| `tab_path` | function | `gui/bui_chrome.c:48` | `static void tab_path(cairo_t *cr, chl_rect t, double r)` |
| `tab_title` | function | `gui/bui_chrome.c:489` | `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,                       d...` |
| `text_in` | function | `gui/bui_chrome.c:806` | `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top, ...` |
| `text_w` | function | `gui/bui_chrome.c:317` | `static double text_w(cairo_t *cr, const char *s, size_t n)` |
| `tone_rgb` | function | `gui/bui_chrome.c:795` | `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)` |
| `url_text_end` | function | `gui/bui_chrome.c:302` | `static double url_text_end(const bui_chrome_view *v)` |
| `utf8_next` | function | `gui/bui_chrome.c:310` | `static size_t utf8_next(const char *s, size_t n, size_t i)` |
| `TABLE` | function | `gui/bui_container.c:12` | `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...` |
| `_GNU_SOURCE` | macro | `gui/bui_container.c:6` | `#define _GNU_SOURCE` |
| `axis` | function | `gui/bui_container.c:557` | `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...` |
| `block_is_oof` | function | `gui/bui_container.c:24` | `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` |
| `box` | function | `gui/bui_container.c:1238` | `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...` |
| `builds` | function | `gui/bui_container.c:1041` | `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);` |
| `cont_next_item` | function | `gui/bui_container.c:159` | `static int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` |
| `container_inner_h` | function | `gui/bui_container.c:124` | `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` |
| `descriptor` | function | `gui/bui_container.c:788` | `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);` |
| `flow` | function | `gui/bui_container.c:1137` | `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...` |
| `item_vmargins` | function | `gui/bui_container.c:103` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/bui_container.c:1269` | `* items (Flexbox 4.2);` |
| `layout_container` | function | `gui/bui_container.c:413` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                        ...` |
| `own` | function | `gui/bui_container.c:1185` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `slot` | function | `gui/bui_container.c:625` | `* layout slot (item 0 → rightmost, last item → leftmost). */     if (use_flex && cdv.direction ==...` |
| `struct` | function | `gui/bui_container.c:779` | `* struct (0 = auto);` |
| `table_item_slot` | function | `gui/bui_container.c:176` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/bui_container.c:193` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `_GNU_SOURCE` | macro | `gui/bui_docflow.c:6` | `#define _GNU_SOURCE` |
| `approximation` | function | `gui/bui_docflow.c:36` | `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...` |
| `blit_image_box` | function | `gui/bui_docflow.c:941` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,                         ...` |
| `button_box_width` | function | `gui/bui_docflow.c:500` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,                      ...` |
| `count` | function | `gui/bui_docflow.c:17` | `* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...` |
| `defer_root_of` | function | `gui/bui_docflow.c:456` | `int defer_root_of(const rc_layout *L, int bid)` |
| `defer_wants` | function | `gui/bui_docflow.c:464` | `int defer_wants(const rc_layout *L, int bid, int only_root)` |
| `input_box_width` | function | `gui/bui_docflow.c:470` | `double input_box_width(double content_w)` |
| `input_field_width` | function | `gui/bui_docflow.c:491` | `double input_field_width(const browser_window *w, const rd_block *b, double content_w)` |
| `it` | function | `gui/bui_docflow.c:172` | `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);` |
| `margin` | function | `gui/bui_docflow.c:202` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `one` | function | `gui/bui_docflow.c:366` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `page` | function | `gui/bui_docflow.c:252` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `position_boxes` | function | `gui/bui_docflow.c:274` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/bui_docflow.c:268` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w,                        ...` |
| `rd_build` | function | `gui/bui_docflow.c:926` | `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...` |
| `select_box_width` | function | `gui/bui_docflow.c:495` | `double select_box_width(double content_w)` |
| `_GNU_SOURCE` | macro | `gui/bui_events.c:6` | `#define _GNU_SOURCE` |
| `adopt_document` | function | `gui/bui_events.c:100` | `static void adopt_document(browser_window *w, fetch_job *j)` |
| `chrome_view_fill` | function | `gui/bui_events.c:585` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,               ...` |
| `deco_configure` | function | `gui/bui_events.c:878` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `deliver_fetch_result` | function | `gui/bui_events.c:174` | `void deliver_fetch_result(browser_window *w, fetch_job *j)` |
| `drain_fetch_results` | function | `gui/bui_events.c:248` | `void drain_fetch_results(browser_window *w)` |
| `draw_findbar` | function | `gui/bui_events.c:663` | `static void draw_findbar(cairo_t *cr, browser_window *w)` |
| `draw_menu` | function | `gui/bui_events.c:484` | `static void draw_menu(cairo_t *cr, browser_window *w)` |
| `draw_omnibox` | function | `gui/bui_events.c:628` | `static void draw_omnibox(cairo_t *cr, browser_window *w)` |
| `draw_site_panel` | function | `gui/bui_events.c:570` | `static void draw_site_panel(cairo_t *cr, browser_window *w)` |
| `draw_toast` | function | `gui/bui_events.c:518` | `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` |
| `ensure_download_dir` | function | `gui/bui_events.c:19` | `static int ensure_download_dir(char *out, size_t outsz)` |
| `it` | function | `gui/bui_events.c:241` | `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);` |
| `menu_activate` | function | `gui/bui_events.c:454` | `void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/bui_events.c:442` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `open_site_panel` | function | `gui/bui_events.c:434` | `void open_site_panel(browser_window *w)` |
| `page_identity` | function | `gui/bui_events.c:544` | `static chl_identity page_identity(const browser_window *w)` |
| `paint` | function | `gui/bui_events.c:678` | `static void paint(browser_window *w)` |
| `paint_chrome` | function | `gui/bui_events.c:616` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `preview_drop` | function | `gui/bui_events.c:135` | `void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/bui_events.c:141` | `int preview_step(browser_window *w, uint64_t now)` |
| `redraw` | function | `gui/bui_events.c:783` | `void redraw(browser_window *w)` |
| `reopen_closed_tab` | function | `gui/bui_events.c:427` | `void reopen_closed_tab(browser_window *w)` |
| `resizes` | function | `gui/bui_events.c:855` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `save_current_page` | function | `gui/bui_events.c:89` | `void save_current_page(browser_window *w)` |
| `save_download` | function | `gui/bui_events.c:56` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `show_preview` | function | `gui/bui_events.c:121` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/bui_events.c:578` | `void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/bui_events.c:550` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `submit_form_now` | function | `gui/bui_events.c:329` | `void submit_form_now(browser_window *w, const rd_block *rep)` |
| `toggle_choice` | function | `gui/bui_events.c:295` | `void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_reader` | function | `gui/bui_events.c:416` | `void toggle_reader(browser_window *w)` |
| `toplevel_close` | function | `gui/bui_events.c:869` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/bui_events.c:847` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `wl_array_for_each` | function | `gui/bui_events.c:863` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/bui_events.c:833` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_file_atomic` | function | `gui/bui_events.c:34` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `xdg_surface_configure` | function | `gui/bui_events.c:839` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `_GNU_SOURCE` | macro | `gui/bui_export.c:6` | `#define _GNU_SOURCE` |
| `caller` | function | `gui/bui_export.c:652` | `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the  * out_path ve...` |
| `ensure_bg_slots` | function | `gui/bui_export.c:500` | `static void ensure_bg_slots(browser_window *w)` |
| `ensure_image_slots` | function | `gui/bui_export.c:470` | `static int ensure_image_slots(browser_window *w)` |
| `export_pdf` | function | `gui/bui_export.c:136` | `void export_pdf(browser_window *w)` |
| `export_png` | function | `gui/bui_export.c:618` | `void export_png(browser_window *w)` |
| `fill_frame_slot` | function | `gui/bui_export.c:423` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,                       ...` |
| `first` | function | `gui/bui_export.c:189` | `* decoration first (behind the rows), then the rows, at a constant origin (no * pagination);` |
| `frame_image_land` | function | `gui/bui_export.c:557` | `static int frame_image_land(page_live *l, const il_result *r, cairo_surface_t *surf)` |
| `image_fill` | function | `gui/bui_export.c:531` | `static void image_fill(const il_result *r, cairo_surface_t *surf, ui_image *im, size_t nim,      ...` |
| `images_land` | function | `gui/bui_export.c:569` | `void images_land(browser_window *w)` |
| `in` | function | `gui/bui_export.c:817` | `* a line landed in (Stage 3), which no other dump shows. Text stays out (it is * --dump-dom's job);` |
| `live_frame_view` | function | `gui/bui_export.c:409` | `const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft,              ...` |
| `origin` | function | `gui/bui_export.c:731` | `* top_url is the page origin (https or file://);` |
| `paint_doc_surface` | function | `gui/bui_export.c:259` | `static cairo_surface_t *paint_doc_surface(browser_window *w, double page_w, double png_margin,   ...` |
| `paint_png_deferred` | function | `gui/bui_export.c:228` | `static void paint_png_deferred(void *ctx, int root)` |
| `paint_png_inflow` | function | `gui/bui_export.c:191` | `static void paint_png_inflow(const png_flow_ctx *c, int only_root)` |
| `refresh_canvas_slots` | function | `gui/bui_export.c:452` | `void refresh_canvas_slots(browser_window *w)` |
| `refresh_frame_images` | function | `gui/bui_export.c:594` | `void refresh_frame_images(browser_window *w)` |
| `render_doc_images` | function | `gui/bui_export.c:735` | `static ui_status render_doc_images(const rd_doc *doc, tab *t, const char *top_url,               ...` |
| `render_frame_surface` | function | `gui/bui_export.c:360` | `static cairo_surface_t *render_frame_surface(const pv_view *view, tab *ft, const char *url,      ...` |
| `ui_dump_layout` | function | `gui/bui_export.c:795` | `ui_status ui_dump_layout(const rd_doc *doc)` |
| `ui_persisted_prefs` | function | `gui/bui_export.c:174` | `int ui_persisted_prefs(prefs_state *out)` |
| `ui_render_pdf_images` | function | `gui/bui_export.c:780` | `ui_status ui_render_pdf_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png` | function | `gui/bui_export.c:675` | `ui_status ui_render_png(const rd_doc *doc, const char *out_path, long *out_h)` |
| `ui_render_png_frames` | function | `gui/bui_export.c:774` | `ui_status ui_render_png_frames(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_png_images` | function | `gui/bui_export.c:768` | `ui_status ui_render_png_images(const rd_doc *doc, tab *t, const char *top_url,                   ...` |
| `ui_render_viewport_w` | function | `gui/bui_export.c:185` | `int ui_render_viewport_w(void)` |
| `write_doc_pdf` | function | `gui/bui_export.c:26` | `static long write_doc_pdf(browser_window *w, const char *path)` |
| `write_doc_png` | function | `gui/bui_export.c:348` | `static long write_doc_png(browser_window *w, const char *path)` |
| `ALIVE` | function | `gui/bui_fetch.c:887` | `* keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */...` |
| `_GNU_SOURCE` | macro | `gui/bui_fetch.c:6` | `#define _GNU_SOURCE` |
| `close_page_worker` | function | `gui/bui_fetch.c:620` | `void close_page_worker(browser_window *w)` |
| `collect_local_storage` | function | `gui/bui_fetch.c:559` | `void collect_local_storage(browser_window *w, const tab_page *page)` |
| `compute_page_js` | function | `gui/bui_fetch.c:491` | `int compute_page_js(const browser_window *w)` |
| `drop_repl_worker` | function | `gui/bui_fetch.c:625` | `void drop_repl_worker(browser_window *w)` |
| `fetch_decode_image` | function | `gui/bui_fetch.c:170` | `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,     ...` |
| `fetch_decode_image_now` | function | `gui/bui_fetch.c:207` | `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch, ...` |
| `fetch_job_cancelled` | function | `gui/bui_fetch.c:44` | `static int fetch_job_cancelled(void *ctx)` |
| `fetch_job_free` | function | `gui/bui_fetch.c:19` | `void fetch_job_free(fetch_job *j)` |
| `fetch_launch` | function | `gui/bui_fetch.c:117` | `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,                       ...` |
| `fetch_thread` | function | `gui/bui_fetch.c:52` | `static void *fetch_thread(void *arg)` |
| `fill_canvas_slot` | function | `gui/bui_fetch.c:273` | `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` |
| `foldback_session_cookies` | function | `gui/bui_fetch.c:569` | `static void foldback_session_cookies(const char *url, const char *jar)` |
| `fonts_drop` | function | `gui/bui_fetch.c:731` | `void fonts_drop(pgl_fonts *f)` |
| `fonts_sync` | function | `gui/bui_fetch.c:740` | `void fonts_sync(browser_window *w)` |
| `frame_image_ask` | function | `gui/bui_fetch.c:298` | `static void frame_image_ask(browser_window *w, const char *href)` |
| `gui_load_free` | function | `gui/bui_fetch.c:655` | `static void gui_load_free(gui_load *g)` |
| `gui_load_new` | function | `gui/bui_fetch.c:667` | `static gui_load *gui_load_new(browser_window *w, const char *html, size_t len, const char *top)` |
| `gui_viewport_w` | function | `gui/bui_fetch.c:637` | `int gui_viewport_w(const browser_window *w)` |
| `identity_load` | function | `gui/bui_fetch.c:1087` | `void identity_load(browser_window *w)` |
| `image_ask` | function | `gui/bui_fetch.c:311` | `void image_ask(browser_window *w, const char *href, int *state)` |
| `is_canvas_href` | function | `gui/bui_fetch.c:269` | `int is_canvas_href(const char *href)` |
| `is_frame_href` | function | `gui/bui_fetch.c:266` | `int is_frame_href(const char *href)` |
| `live_close` | function | `gui/bui_fetch.c:584` | `static void live_close(page_live *l)` |
| `live_release` | function | `gui/bui_fetch.c:613` | `void live_release(page_live *l)` |
| `load_images` | function | `gui/bui_fetch.c:324` | `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,             ...` |
| `memo_surface_free` | function | `gui/bui_fetch.c:169` | `void memo_surface_free(void *v)` |
| `nav_supersede` | function | `gui/bui_fetch.c:109` | `void nav_supersede(browser_window *w)` |
| `page_images` | function | `gui/bui_fetch.c:291` | `static il_loader *page_images(browser_window *w)` |
| `page_js_host_allowlisted` | function | `gui/bui_fetch.c:485` | `int page_js_host_allowlisted(const browser_window *w)` |
| `page_wc` | function | `gui/bui_fetch.c:506` | `wc_caps page_wc(const browser_window *w)` |
| `post_preview` | function | `gui/bui_fetch.c:928` | `static void post_preview(void *ctx, char *title, pv_view *view)` |
| `records` | function | `gui/bui_fetch.c:3` | `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_SOURCE #include "bui_shared.h"...` |
| `render_current` | function | `gui/bui_fetch.c:978` | `void render_current(browser_window *w)` |
| `render_current_ex` | function | `gui/bui_fetch.c:915` | `void render_current_ex(browser_window *w, int allow_js_nav)` |
| `schedule_js_tick` | function | `gui/bui_fetch.c:644` | `void schedule_js_tick(browser_window *w, int next_ms)` |
| `seed_local_storage` | function | `gui/bui_fetch.c:544` | `void seed_local_storage(browser_window *w, tab *t, int trusted)` |
| `seed_session_cookies` | function | `gui/bui_fetch.c:520` | `void seed_session_cookies(tab *t, int trusted, const char *url)` |
| `show_busy` | function | `gui/bui_fetch.c:1011` | `void show_busy(browser_window *w)` |
| `show_fetch_error` | function | `gui/bui_fetch.c:1020` | `void show_fetch_error(browser_window *w, const char *url, sf_status ss,                          ...` |
| `show_images` | function | `gui/bui_fetch.c:784` | `void show_images(browser_window *w)` |
| `stage_launch` | function | `gui/bui_fetch.c:720` | `static int stage_launch(browser_window *w, fetch_job *j)` |
| `stage_thread` | function | `gui/bui_fetch.c:712` | `static void *stage_thread(void *arg)` |
| `string` | function | `gui/bui_fetch.c:412` | `* or an empty string (unset, blocked, or off by caps.images), so there is no * decision to re-check, unlike...` |
| `toggle` | function | `gui/bui_fetch.c:474` | `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothing * when there is no cached source...` |
| `wc_derive` | function | `gui/bui_fetch.c:507` | `return wc_derive((wc_input)` |
| `window` | function | `gui/bui_fetch.c:677` | `* after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */ g->nctx =...` |
| `_GNU_SOURCE` | macro | `gui/bui_flow.c:6` | `#define _GNU_SOURCE` |
| `block` | function | `gui/bui_flow.c:3` | `* style of a block (CSS 2.1 9.4.2, 10.8). */ #define _GNU_SOURCE #include "bui_shared.h" /* Places the words of text...` |
| `block_text_style` | function | `gui/bui_flow.c:707` | `void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,            ...` |
| `box` | function | `gui/bui_flow.c:640` | `* declared intrinsic size reserves that box (broken-image parity);` |
| `css_replaced_box` | function | `gui/bui_flow.c:549` | `static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,                ...` |
| `emit_replaced_row` | function | `gui/bui_flow.c:594` | `int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,                        ...` |
| `flow_text` | function | `gui/bui_flow.c:42` | `static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,                ...` |
| `flow_text_block` | function | `gui/bui_flow.c:718` | `void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,                         ...` |
| `ibx_advance` | function | `gui/bui_flow.c:33` | `static void ibx_advance(const rc_layout *L, rc_state *s, double adv)` |
| `inlines` | function | `gui/bui_flow.c:427` | `* next run may also be a replaced element without its own break: consecutive  * atomic inlines (`...` |
| `input_inline_eligible` | function | `gui/bui_flow.c:348` | `static int input_inline_eligible(const rd_block *b)` |
| `input_inline_size` | function | `gui/bui_flow.c:362` | `static int input_inline_size(cairo_t *cr, const ui_theme *th, const rd_block *b,                 ...` |
| `line` | function | `gui/bui_flow.c:112` | `* its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde * entre runs"). Read from src, the...` |
| `place_inline_replaced` | function | `gui/bui_flow.c:464` | `int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,            ...` |
| `replaced_inline_size` | function | `gui/bui_flow.c:384` | `static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,        ...` |
| `replaced_is_inline_level` | function | `gui/bui_flow.c:416` | `int replaced_is_inline_level(const rc_state *s, const rd_block *b)` |
| `_GNU_SOURCE` | macro | `gui/bui_frame.c:6` | `#define _GNU_SOURCE` |
| `bui_pop_group_composite` | function | `gui/bui_frame.c:382` | `bui_pop_group_composite(cr, def, now_ms() - w->page_load_mono_ms, bx, left, origin,              ...` |
| `defer_root_before` | function | `gui/bui_frame.c:114` | `static int defer_root_before(const rd_doc *doc, const rc_layout *L, size_t a, size_t b)` |
| `defer_root_z` | function | `gui/bui_frame.c:108` | `static int defer_root_z(const rd_doc *doc, size_t root)` |
| `flow_box_of` | function | `gui/bui_frame.c:210` | `static const rc_box *flow_box_of(const screen_flow_ctx *c, int bid)` |
| `flow_index_build` | function | `gui/bui_frame.c:224` | `static void flow_index_build(screen_flow_ctx *c, void **blob)` |
| `flow_index_free` | function | `gui/bui_frame.c:288` | `static void flow_index_free(void **blob)` |
| `frame_undo_restore` | function | `gui/bui_frame.c:668` | `static void frame_undo_restore(rc_layout *L, frame_undo *u)` |
| `gui_prof_log` | function | `gui/bui_frame.c:522` | `void gui_prof_log(const char *what, double ms)` |
| `gui_prof_now_ms` | function | `gui/bui_frame.c:517` | `double gui_prof_now_ms(void)` |
| `layout_cache_free` | function | `gui/bui_frame.c:658` | `void layout_cache_free(browser_window *w)` |
| `layout_diff` | function | `gui/bui_frame.c:577` | `static const char *layout_diff(const rc_layout *a, const rc_layout *b)` |
| `layout_for_frame` | function | `gui/bui_frame.c:617` | `rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w,                    ...` |
| `layout_key_build` | function | `gui/bui_frame.c:533` | `static void layout_key_build(const browser_window *w, double content_w, double content_h,        ...` |
| `lazy_slot` | function | `gui/bui_frame.c:427` | `static ui_image *lazy_slot(browser_window *w, const char *href, size_t *idx)` |
| `load_lazy_bg_images` | function | `gui/bui_frame.c:480` | `static void load_lazy_bg_images(browser_window *w, const rc_layout *L, double origin,            ...` |
| `once` | function | `gui/bui_frame.c:479` | `* box the layout never placed loads at once (fail open);` |
| `paint_positioned_layer` | function | `gui/bui_frame.c:147` | `void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th,                  ...` |
| `paint_screen_deferred` | function | `gui/bui_frame.c:512` | `static void paint_screen_deferred(void *ctx, int root)` |
| `paint_screen_inflow` | function | `gui/bui_frame.c:297` | `static void paint_screen_inflow(const screen_flow_ctx *c, int only_root)` |
| `paint_structured` | function | `gui/bui_frame.c:679` | `void paint_structured(cairo_t *cr, browser_window *w, double content_top,                        ...` |
| `publish_geometry` | function | `gui/bui_frame.c:50` | `static void publish_geometry(browser_window *w, const rc_layout *L, double left,                 ...` |
| `_GNU_SOURCE` | macro | `gui/bui_freebug.c:5` | `#define _GNU_SOURCE` |
| `con_at` | function | `gui/bui_freebug.c:63` | `const fb_entry *con_at(const browser_window *w, size_t i)` |
| `con_count` | function | `gui/bui_freebug.c:59` | `size_t con_count(const browser_window *w)` |
| `con_overflow` | function | `gui/bui_freebug.c:68` | `int con_overflow(const browser_window *w)` |
| `fbw_arg_hint` | function | `gui/bui_freebug.c:99` | `static const char *fbw_arg_hint(int which)` |
| `fbw_cell_w` | function | `gui/bui_freebug.c:86` | `static double fbw_cell_w(cairo_t *cr)` |
| `fbw_console_lines` | function | `gui/bui_freebug.c:74` | `static size_t fbw_console_lines(const browser_window *w, int filter)` |
| `fbw_level_rgb` | function | `gui/bui_freebug.c:47` | `static void fbw_level_rgb(int level, double *r, double *g, double *b)` |
| `fbw_paint_pane` | function | `gui/bui_freebug.c:143` | `static void fbw_paint_pane(cairo_t *cr, const freebug_window *fb, double y, double split_y)` |
| `fbw_paint_tabs` | function | `gui/bui_freebug.c:110` | `static void fbw_paint_tabs(cairo_t *cr, const freebug_window *fb)` |
| `fbw_split_y` | function | `gui/bui_freebug.c:11` | `static double fbw_split_y(const freebug_window *fb)` |
| `fbw_text_lines` | function | `gui/bui_freebug.c:92` | `static size_t fbw_text_lines(const char *t)` |
| `fbw_toplevel_close` | function | `gui/bui_freebug.c:432` | `static void fbw_toplevel_close(void *data, struct xdg_toplevel *t)` |
| `fbw_toplevel_configure` | function | `gui/bui_freebug.c:423` | `static void fbw_toplevel_configure(void *data, struct xdg_toplevel *t,                           ...` |
| `fbw_xdg_surface_configure` | function | `gui/bui_freebug.c:415` | `static void fbw_xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |

Next: [SYMBOLS_p2.md](SYMBOLS_p2.md)
