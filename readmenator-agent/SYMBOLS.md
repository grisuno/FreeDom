# Symbols (page 1 of 29)
Pages: [SYMBOLS.md](SYMBOLS.md), [SYMBOLS_p2.md](SYMBOLS_p2.md), [SYMBOLS_p3.md](SYMBOLS_p3.md), [SYMBOLS_p4.md](SYMBOLS_p4.md), [SYMBOLS_p5.md](SYMBOLS_p5.md), [SYMBOLS_p6.md](SYMBOLS_p6.md), [SYMBOLS_p7.md](SYMBOLS_p7.md), [SYMBOLS_p8.md](SYMBOLS_p8.md), [SYMBOLS_p9.md](SYMBOLS_p9.md), [SYMBOLS_p10.md](SYMBOLS_p10.md), [SYMBOLS_p11.md](SYMBOLS_p11.md), [SYMBOLS_p12.md](SYMBOLS_p12.md), [SYMBOLS_p13.md](SYMBOLS_p13.md), [SYMBOLS_p14.md](SYMBOLS_p14.md), [SYMBOLS_p15.md](SYMBOLS_p15.md), [SYMBOLS_p16.md](SYMBOLS_p16.md), [SYMBOLS_p17.md](SYMBOLS_p17.md), [SYMBOLS_p18.md](SYMBOLS_p18.md), [SYMBOLS_p19.md](SYMBOLS_p19.md), [SYMBOLS_p20.md](SYMBOLS_p20.md), [SYMBOLS_p21.md](SYMBOLS_p21.md), [SYMBOLS_p22.md](SYMBOLS_p22.md), [SYMBOLS_p23.md](SYMBOLS_p23.md), [SYMBOLS_p24.md](SYMBOLS_p24.md), [SYMBOLS_p25.md](SYMBOLS_p25.md), [SYMBOLS_p26.md](SYMBOLS_p26.md), [SYMBOLS_p27.md](SYMBOLS_p27.md), [SYMBOLS_p28.md](SYMBOLS_p28.md), [SYMBOLS_p29.md](SYMBOLS_p29.md)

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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dnr.c:62` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `lo` | function | `fuzz/fuzz_dnr.c:17` | `static unsigned char lo(unsigned char c)` |
| `ref_glob` | function | `fuzz/fuzz_dnr.c:20` | `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n, int lead, int tr...` |
| `ref_match` | function | `fuzz/fuzz_dnr.c:38` | `static int ref_match(const char *f, const char *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_doc_title.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dom.c:48` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ensure_built` | function | `fuzz/fuzz_dom.c:41` | `static void ensure_built(void)` |
| `pass` | function | `fuzz/fuzz_dom_debug.c:8` | `* the measure pass (cap 0) must agree with the would-write return value.  *  * Build & run: make ...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_download.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_exact_key.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_api.c:45` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `kv` | struct | `fuzz/fuzz_ext_api.c:24` | `` |
| `run` | function | `fuzz/fuzz_ext_api.c:28` | `static char *run(xa_state *s, const char *c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_msg.c:42` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `find` | function | `fuzz/fuzz_ext_msg.c:18` | `static shadow *find(uint64_t id)` |
| `live` | function | `fuzz/fuzz_ext_msg.c:23` | `static size_t live(void)` |
| `pbg` | function | `fuzz/fuzz_ext_msg.c:35` | `static pshadow *pbg(uint16_t ext, uint64_t id)` |
| `plive` | function | `fuzz/fuzz_ext_msg.c:40` | `static size_t plive(void)` |
| `pshadow` | struct | `fuzz/fuzz_ext_msg.c:26` | `` |
| `pwin` | function | `fuzz/fuzz_ext_msg.c:30` | `static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local)` |
| `shadow` | struct | `fuzz/fuzz_ext_msg.c:14` | `` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_fb_cmdline.c:5` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_find_text.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXP` | macro | `fuzz/fuzz_find_text.c:9` | `#define MAXP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_fmp4.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `QUOTA` | macro | `fuzz/fuzz_fmp4.c:16` | `#define QUOTA` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_freebug.c:37` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_gl_wire.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `byte` | function | `fuzz/fuzz_gl_wire.c:3` | `* input byte for byte (nothing the decoder accepted is lost or invented);` |
| `A` | macro | `fuzz/fuzz_gpu_exec.c:36` | `#define A(...)` |
| `LLVMFuzzerInitialize` | function | `fuzz/fuzz_gpu_exec.c:66` | `int LLVMFuzzerInitialize(int *argc, char ***argv)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_gpu_exec.c:75` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `add` | function | `fuzz/fuzz_gpu_exec.c:17` | `static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t *a, uint16_t na,...` |
| `write_seed` | function | `fuzz/fuzz_gpu_exec.c:22` | `static void write_seed(const char *dir)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_sandbox.c:49` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_fetch` | function | `fuzz/fuzz_js_sandbox.c:34` | `static char *fz_fetch(void *host, const char *url, size_t *len)` |
| `fz_mod` | struct | `fuzz/fuzz_js_sandbox.c:22` | `` |
| `fz_resolve` | function | `fuzz/fuzz_js_sandbox.c:24` | `static int fz_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz)` |
| `js_sandbox` | function | `fuzz/fuzz_js_sandbox.c:2` | `* libFuzzer harness for js_sandbox (Hito 3). * * Goal: arbitrary bytes treated as untrusted script through the full...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_json_lite.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_link_preview.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `KEYS` | macro | `fuzz/fuzz_mask_cache.c:13` | `#define KEYS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_mask_cache.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `key_for` | function | `fuzz/fuzz_mask_cache.c:15` | `static mkc_key key_for(unsigned id, int w, int h)` |
| `FMZ_CANARY` | macro | `fuzz/fuzz_media_convert.c:10` | `#define FMZ_CANARY` |
| `FMZ_MAX` | macro | `fuzz/fuzz_media_convert.c:11` | `#define FMZ_MAX` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_convert.c:16` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_frames.c:34` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `rd` | function | `fuzz/fuzz_media_frames.c:13` | `static int rd(void *c, void *buf, size_t n)` |
| `sink` | struct | `fuzz/fuzz_media_frames.c:20` | `` |
| `src` | struct | `fuzz/fuzz_media_frames.c:12` | `` |
| `wr` | function | `fuzz/fuzz_media_frames.c:21` | `static int wr(void *c, void *buf, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_probe.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_mse_wire.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `io` | struct | `fuzz/fuzz_mse_wire.c:14` | `` |
| `rd` | function | `fuzz/fuzz_mse_wire.c:16` | `static int rd(void *c, void *b, size_t n)` |
| `wr` | function | `fuzz/fuzz_mse_wire.c:23` | `static int wr(void *c, void *b, size_t n)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_req_meta.c:19` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_value` | function | `fuzz/fuzz_req_meta.c:10` | `static void check_value(const char *v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_scroll_req.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_sel_syntax.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_settings_page.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_wrap` | function | `fuzz/fuzz_settings_page.c:22` | `static void check_wrap(const char *q, double w)` |
| `measure` | function | `fuzz/fuzz_settings_page.c:17` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_site_panel.c:33` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_rect` | function | `fuzz/fuzz_site_panel.c:28` | `static void check_rect(chl_rect r)` |
| `check_text` | function | `fuzz/fuzz_site_panel.c:20` | `static void check_text(const char *s, size_t cap)` |
| `take_double` | function | `fuzz/fuzz_site_panel.c:14` | `static double take_double(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_smooth_scroll.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_smooth_scroll.c:11` | `static double take(const uint8_t **d, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_style_set.c:25` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `lower_ascii` | function | `fuzz/fuzz_style_set.c:12` | `static int lower_ascii(int c)` |
| `oracle_layer` | function | `fuzz/fuzz_style_set.c:14` | `static int oracle_layer(const char *s, size_t n)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url_whatwg.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `stable` | function | `fuzz/fuzz_url_whatwg.c:9` | `static void stable(const uw_url *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_video_controls.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_video_controls.c:8` | `static double take(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wasm.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webcrypto.c:74` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXN` | macro | `fuzz/fuzz_webcrypto.c:12` | `#define MAXN` |
| `check_ciphers` | function | `fuzz/fuzz_webcrypto.c:41` | `static void check_ciphers(const uint8_t *data, size_t size)` |
| `check_keys` | function | `fuzz/fuzz_webcrypto.c:14` | `static void check_keys(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webext.c:41` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `cstr` | function | `fuzz/fuzz_webext.c:32` | `static char *cstr(const uint8_t *d, size_t n)` |
| `ref_glob` | function | `fuzz/fuzz_webext.c:18` | `static int ref_glob(const char *p, const char *s)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `FZ_GLYPHS` | macro | `fuzz/fuzz_webfont_register.c:24` | `#define FZ_GLYPHS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont_register.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wire_identity.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXH` | macro | `fuzz/fuzz_wire_identity.c:10` | `#define MAXH` |
| `_GNU_SOURCE` | macro | `gui/browser_ui.c:10` | `#define _GNU_SOURCE` |
| `absolute_start` | function | `gui/browser_ui.c:948` | `static const char *absolute_start(const char *start, char *abs, size_t cap)` |
| `apply_theme` | function | `gui/browser_ui.c:25` | `void apply_theme(browser_window *w)` |
| `apply_zoom` | function | `gui/browser_ui.c:39` | `void apply_zoom(browser_window *w)` |
| `buffer_release` | function | `gui/browser_ui.c:50` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `cost` | function | `gui/browser_ui.c:1461` | `* measured cost (floor 33 ms = the existing ~30 fps ceiling):              * cheap pages paint at...` |
| `destroy_buffer` | function | `gui/browser_ui.c:64` | `static void destroy_buffer(browser_window *w)` |
| `element` | function | `gui/browser_ui.c:150` | `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand  * even without...` |
| `ensure_buffer` | function | `gui/browser_ui.c:99` | `int ensure_buffer(browser_window *w)` |
| `eval_dump_console` | function | `gui/browser_ui.c:822` | `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)` |
| `fb_buffer_release` | function | `gui/browser_ui.c:61` | `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `flow` | function | `gui/browser_ui.c:1439` | `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...` |
| `go_omnibox` | function | `gui/browser_ui.c:306` | `void go_omnibox(browser_window *w)` |
| `gui_eval_step` | function | `gui/browser_ui.c:874` | `static int gui_eval_step(browser_window *w, uint64_t now)` |
| `gui_is_idle` | function | `gui/browser_ui.c:833` | `static int gui_is_idle(const browser_window *w)` |
| `gui_timing_step` | function | `gui/browser_ui.c:839` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `http_cache_enable` | function | `gui/browser_ui.c:913` | `void http_cache_enable(browser_window *w, int on)` |
| `load_current` | function | `gui/browser_ui.c:293` | `void load_current(browser_window *w)` |
| `make_slot` | function | `gui/browser_ui.c:74` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `moves` | function | `gui/browser_ui.c:1086` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `now_ms` | function | `gui/browser_ui.c:19` | `uint64_t now_ms(void)` |
| `ptr_axis` | function | `gui/browser_ui.c:706` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:754` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:745` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:750` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:360` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:213` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:739` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:231` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:249` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraws` | function | `gui/browser_ui.c:1073` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `registry_global` | function | `gui/browser_ui.c:790` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:812` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `saving` | function | `gui/browser_ui.c:979` | `* disables saving (never clobber);` |
| `scroll_animate_to` | function | `gui/browser_ui.c:702` | `void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:684` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_goal` | function | `gui/browser_ui.c:677` | `double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:645` | `double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:650` | `double scroll_max(const browser_window *w)` |
| `seat_caps` | function | `gui/browser_ui.c:772` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:783` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `set_cursor` | function | `gui/browser_ui.c:120` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:666` | `static int smooth_scroll_step(browser_window *w)` |
| `startup_abort_release` | function | `gui/browser_ui.c:933` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:281` | `int stop_loading(browser_window *w)` |
| `ui_run_browser` | function | `gui/browser_ui.c:954` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `update_hover` | function | `gui/browser_ui.c:162` | `void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:168` | `static void update_hover_inner(browser_window *w)` |
| `BUI_CHROME_FONT` | macro | `gui/browser_ui_internal.h:127` | `#define BUI_CHROME_FONT` |
| `BUI_CHROME_FONT_SIZE` | macro | `gui/browser_ui_internal.h:128` | `#define BUI_CHROME_FONT_SIZE` |
| `BUI_URL_FONT_SIZE` | macro | `gui/browser_ui_internal.h:129` | `#define BUI_URL_FONT_SIZE` |
| `FREEDOM_BROWSER_UI_INTERNAL_H` | macro | `gui/browser_ui_internal.h:2` | `#define FREEDOM_BROWSER_UI_INTERNAL_H` |
| `UI_FONT_SIZE` | macro | `gui/browser_ui_internal.h:30` | `#define UI_FONT_SIZE` |
| `UI_HEADING_LEVELS` | macro | `gui/browser_ui_internal.h:32` | `#define UI_HEADING_LEVELS` |
| `UI_TEXT_MARGIN` | macro | `gui/browser_ui_internal.h:31` | `#define UI_TEXT_MARGIN` |
| `area` | function | `gui/browser_ui_internal.h:218` | `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...` |
| `b` | type_alias | `gui/browser_ui_internal.h:40` | `typedef struct ui_rgb { double r, g, b;` |
| `body_font` | type_alias | `gui/browser_ui_internal.h:42` | `typedef struct ui_theme { double body_font;` |
| `bui_chrome_font` | function | `gui/browser_ui_internal.h:168` | `void bui_chrome_font(cairo_t *cr, double size);` |
| `bui_chrome_view` | struct | `gui/browser_ui_internal.h:132` | `` |
| `bui_find_view` | struct | `gui/browser_ui_internal.h:153` | `` |
| `bui_link_status_flips` | function | `gui/browser_ui_internal.h:198` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` |
| `bui_menu_view` | struct | `gui/browser_ui_internal.h:204` | `` |
| `bui_paint_chrome` | function | `gui/browser_ui_internal.h:170` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` |
| `bui_paint_findbar` | function | `gui/browser_ui_internal.h:166` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);` |
| `bui_paint_link_status` | function | `gui/browser_ui_internal.h:193` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` |
| `bui_paint_menu` | function | `gui/browser_ui_internal.h:213` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);` |
| `bui_paint_site_panel` | function | `gui/browser_ui_internal.h:186` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` |
| `bui_paint_video_bar` | function | `gui/browser_ui_internal.h:182` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` |
| `bui_round_rect` | function | `gui/browser_ui_internal.h:177` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `bui_url_index_at` | function | `gui/browser_ui_internal.h:175` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` |
| `bui_url_text_x` | function | `gui/browser_ui_internal.h:173` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` |
| `set_rgb` | function | `gui/browser_ui_internal.h:120` | `void set_rgb(cairo_t *cr, ui_rgb c);` |
| `ui_rgb` | struct | `gui/browser_ui_internal.h:41` | `` |
| `ui_theme` | struct | `gui/browser_ui_internal.h:43` | `` |
| `ui_theme_mode` | enum | `gui/browser_ui_internal.h:107` | `` |
| `_GNU_SOURCE` | macro | `gui/bui_bfc.c:7` | `#define _GNU_SOURCE` |
| `absorb` | function | `gui/bui_bfc.c:92` | `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,  ...` |
| `adopt_text_bufs` | function | `gui/bui_bfc.c:127` | `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` |
| `blank_gap_run` | function | `gui/bui_bfc.c:142` | `int blank_gap_run(const rd_block *b)` |
| `drop_founder_clear` | function | `gui/bui_bfc.c:57` | `static void drop_founder_clear(rd_block *blk, size_t n)` |
| `float_beside_line` | function | `gui/bui_bfc.c:249` | `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `float_founder_box` | function | `gui/bui_bfc.c:163` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)` |
| `float_gap_end` | function | `gui/bui_bfc.c:151` | `size_t float_gap_end(const rd_doc *doc, size_t k)` |
| `flow_line_atom` | function | `gui/bui_bfc.c:342` | `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `last_baseline` | function | `gui/bui_bfc.c:334` | `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` |
| `layout_bfc` | function | `gui/bui_bfc.c:180` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,         ...` |
| `lift_line` | function | `gui/bui_bfc.c:226` | `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` |
| `lower_line` | function | `gui/bui_bfc.c:235` | `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)` |
| `name_outer_founders` | function | `gui/bui_bfc.c:31` | `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` |
| `original_run` | function | `gui/bui_bfc.c:86` | `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,           ...` |
| `place_line_atom` | function | `gui/bui_bfc.c:444` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)` |
| `reroot_run` | function | `gui/bui_bfc.c:13` | `static void reroot_run(rd_block *b, int key, int fbx)` |
| `settle_atom_runs` | function | `gui/bui_bfc.c:71` | `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` |
| `unopened_atom` | function | `gui/bui_bfc.c:305` | `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` |
| `border_default_color` | function | `gui/bui_border.c:9` | `int border_default_color(const ui_theme *th)` |
| `cairo_set_dash` | function | `gui/bui_border.c:132` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:135` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:181` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:184` | `cairo_set_dash(cr, (double[])` |
| `paint_box_borders` | function | `gui/bui_border.c:100` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,    ...` |
| `set_bevel` | function | `gui/bui_border.c:16` | `static void set_bevel(cairo_t *cr, int col, int dark)` |
| `set_rgb` | function | `gui/bui_border.c:19` | `set_rgb(cr, (ui_rgb)` |
| `side_color` | function | `gui/bui_border.c:23` | `static int side_color(int style, int col, int k, const ui_theme *th)` |
| `_GNU_SOURCE` | macro | `gui/bui_boxes.c:6` | `#define _GNU_SOURCE` |
| `atom_edges` | function | `gui/bui_boxes.c:937` | `double atom_edges(const pv_box_def *d, double cb_w)` |
| `atom_outer_width` | function | `gui/bui_boxes.c:942` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,                ...` |
| `behind` | function | `gui/bui_boxes.c:317` | `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...` |
| `box_line_visible` | function | `gui/bui_boxes.c:13` | `int box_line_visible(int style)` |
| `box_margin_bottom` | function | `gui/bui_boxes.c:262` | `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_margin_top` | function | `gui/bui_boxes.c:255` | `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_path_has` | function | `gui/bui_boxes.c:664` | `int box_path_has(const rd_doc *doc, int block_id, int want)` |
| `box_shrink_width` | function | `gui/bui_boxes.c:855` | `double box_shrink_width(cairo_t *cr, const browser_window *w,                                cons...` |
| `children` | function | `gui/bui_boxes.c:308` | `* own content rect onto the stack so its children (text or nested boxes) place inside  * it. At t...` |
| `close_top_box` | function | `gui/bui_boxes.c:69` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `col_spend_free_space` | function | `gui/bui_boxes.c:16` | `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)` |
| `collapse_into_parent` | function | `gui/bui_boxes.c:286` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` |
| `column` | function | `gui/bui_boxes.c:570` | `*  * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...` |
| `columns` | function | `gui/bui_boxes.c:678` | `* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...` |
| `float_item_stop` | function | `gui/bui_boxes.c:703` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` |
| `it` | function | `gui/bui_boxes.c:1125` | `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...` |
| `multicol_fragment` | function | `gui/bui_boxes.c:10` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nested_stop` | function | `gui/bui_boxes.c:730` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `open_box_definite_h` | function | `gui/bui_boxes.c:272` | `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` |
| `outer_cont_below` | function | `gui/bui_boxes.c:805` | `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` |
| `picture` | function | `gui/bui_boxes.c:962` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `rc_box_context` | function | `gui/bui_boxes.c:228` | `void rc_box_context(const rc_state *s, double content_w,                            double *ctx_l...` |
| `reconcile_boxes` | function | `gui/bui_boxes.c:1162` | `void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_layout ...` |
| `reconcile_boxes_below` | function | `gui/bui_boxes.c:955` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                                 ...` |
| `reconcile_nested_run` | function | `gui/bui_boxes.c:1151` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,       ...` |
| `run_out_of_flow_below` | function | `gui/bui_boxes.c:792` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `shrink_text_w` | function | `gui/bui_boxes.c:824` | `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,            ...` |
| `table_box_shrink_width` | function | `gui/bui_boxes.c:741` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `treatment` | function | `gui/bui_boxes.c:1032` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `two` | function | `gui/bui_boxes.c:83` | `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...` |
| `wins` | function | `gui/bui_boxes.c:118` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `BUI_DISABLED` | macro | `gui/bui_chrome.c:30` | `#define BUI_DISABLED` |
| `BUI_FOCUS_RING` | macro | `gui/bui_chrome.c:28` | `#define BUI_FOCUS_RING` |
| `BUI_ICON_LINE` | macro | `gui/bui_chrome.c:19` | `#define BUI_ICON_LINE` |
| `BUI_INACTIVE_TEXT` | macro | `gui/bui_chrome.c:29` | `#define BUI_INACTIVE_TEXT` |
| `BUI_LS_FONT` | macro | `gui/bui_chrome.c:990` | `#define BUI_LS_FONT` |
| `BUI_LS_MAX_FRAC` | macro | `gui/bui_chrome.c:989` | `#define BUI_LS_MAX_FRAC` |
| `BUI_LS_PAD_X` | macro | `gui/bui_chrome.c:986` | `#define BUI_LS_PAD_X` |
| `BUI_LS_PAD_Y` | macro | `gui/bui_chrome.c:987` | `#define BUI_LS_PAD_Y` |
| `BUI_LS_RADIUS` | macro | `gui/bui_chrome.c:988` | `#define BUI_LS_RADIUS` |
| `BUI_PILL_RADIUS` | macro | `gui/bui_chrome.c:21` | `#define BUI_PILL_RADIUS` |
| `BUI_SPINNER_R` | macro | `gui/bui_chrome.c:24` | `#define BUI_SPINNER_R` |
| `BUI_SP_LABEL_W` | macro | `gui/bui_chrome.c:812` | `#define BUI_SP_LABEL_W` |
| `BUI_SP_RADIUS` | macro | `gui/bui_chrome.c:811` | `#define BUI_SP_RADIUS` |
| `BUI_STOP_HALF` | macro | `gui/bui_chrome.c:25` | `#define BUI_STOP_HALF` |
| `BUI_TAB_FADE` | macro | `gui/bui_chrome.c:23` | `#define BUI_TAB_FADE` |
| `BUI_TAB_PAD` | macro | `gui/bui_chrome.c:22` | `#define BUI_TAB_PAD` |
| `BUI_TAB_RADIUS` | macro | `gui/bui_chrome.c:20` | `#define BUI_TAB_RADIUS` |
| `BUI_TWO_PI` | macro | `gui/bui_chrome.c:18` | `#define BUI_TWO_PI` |
| `BUI_URL_END_PAD` | macro | `gui/bui_chrome.c:27` | `#define BUI_URL_END_PAD` |
| `BUI_URL_MEASURE` | macro | `gui/bui_chrome.c:31` | `#define BUI_URL_MEASURE` |
| `BUI_URL_TEXT_PAD` | macro | `gui/bui_chrome.c:26` | `#define BUI_URL_TEXT_PAD` |
| `BUI_VBAR_ALPHA` | macro | `gui/bui_chrome.c:928` | `#define BUI_VBAR_ALPHA` |
| `BUI_VKNOB_R` | macro | `gui/bui_chrome.c:930` | `#define BUI_VKNOB_R` |
| `BUI_VTEXT_SIZE` | macro | `gui/bui_chrome.c:931` | `#define BUI_VTEXT_SIZE` |
| `BUI_VTRACK_ALPHA` | macro | `gui/bui_chrome.c:929` | `#define BUI_VTRACK_ALPHA` |
| `bui_chrome_font` | function | `gui/bui_chrome.c:61` | `void bui_chrome_font(cairo_t *cr, double size)` |
| `bui_link_status_flips` | function | `gui/bui_chrome.c:992` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)` |
| `bui_paint_chrome` | function | `gui/bui_chrome.c:676` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)` |
| `bui_paint_findbar` | function | `gui/bui_chrome.c:762` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)` |
| `bui_paint_link_status` | function | `gui/bui_chrome.c:996` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,  ...` |
| `bui_paint_site_panel` | function | `gui/bui_chrome.c:845` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,  ...` |
| `bui_paint_video_bar` | function | `gui/bui_chrome.c:933` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)` |
| `bui_round_rect` | function | `gui/bui_chrome.c:35` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `bui_url_index_at` | function | `gui/bui_chrome.c:349` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)` |
| `bui_url_text_x` | function | `gui/bui_chrome.c:335` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)` |
| `find_button` | function | `gui/bui_chrome.c:742` | `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,     ...` |
| `glyph_info` | function | `gui/bui_chrome.c:210` | `static void glyph_info(cairo_t *cr, double cx, double cy)` |
| `glyph_lock` | function | `gui/bui_chrome.c:161` | `static void glyph_lock(cairo_t *cr, double cx, double cy)` |
| `glyph_overlay` | function | `gui/bui_chrome.c:192` | `static void glyph_overlay(cairo_t *cr, double cx, double cy)` |
| `glyph_page` | function | `gui/bui_chrome.c:200` | `static void glyph_page(cairo_t *cr, double cx, double cy)` |
| `glyph_shield` | function | `gui/bui_chrome.c:137` | `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)` |
| `glyph_warning` | function | `gui/bui_chrome.c:173` | `static void glyph_warning(cairo_t *cr, double cx, double cy)` |
| `icon_arrow` | function | `gui/bui_chrome.c:76` | `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_chevron` | function | `gui/bui_chrome.c:754` | `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_cross` | function | `gui/bui_chrome.c:107` | `static void icon_cross(cairo_t *cr, double cx, double cy, double h)` |
| `icon_menu` | function | `gui/bui_chrome.c:99` | `static void icon_menu(cairo_t *cr, double cx, double cy)` |
| `icon_plus` | function | `gui/bui_chrome.c:115` | `static void icon_plus(cairo_t *cr, double cx, double cy, double h)` |
| `icon_reload` | function | `gui/bui_chrome.c:87` | `static void icon_reload(cairo_t *cr, double cx, double cy)` |
| `icon_side_chevron` | function | `gui/bui_chrome.c:549` | `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_stroke` | function | `gui/bui_chrome.c:69` | `static void icon_stroke(cairo_t *cr)` |
| `mix_rgb` | function | `gui/bui_chrome.c:815` | `static ui_rgb mix_rgb(ui_rgb a, ui_rgb b, double t)` |
| `paint_find_field` | function | `gui/bui_chrome.c:693` | `static void paint_find_field(cairo_t *cr, const bui_find_view *v)` |
| `paint_identity` | function | `gui/bui_chrome.c:220` | `static void paint_identity(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_star` | function | `gui/bui_chrome.c:280` | `static void paint_star(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_tabstrip` | function | `gui/bui_chrome.c:582` | `static void paint_tabstrip(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_toolbar` | function | `gui/bui_chrome.c:497` | `static void paint_toolbar(cairo_t *cr, const bui_chrome_view *v)` |
| `paint_url` | function | `gui/bui_chrome.c:386` | `static void paint_url(cairo_t *cr, const bui_chrome_view *v)` |
| `rcx` | function | `gui/bui_chrome.c:66` | `static double rcx(chl_rect r)` |
| `rcy` | function | `gui/bui_chrome.c:67` | `static double rcy(chl_rect r)` |
| `round_button` | function | `gui/bui_chrome.c:459` | `static void round_button(cairo_t *cr, const bui_chrome_view *v, chl_rect r, chl_part part,       ...` |
| `set_rgba` | function | `gui/bui_chrome.c:57` | `static void set_rgba(cairo_t *cr, ui_rgb c, double a)` |
| `show_n` | function | `gui/bui_chrome.c:327` | `static void show_n(cairo_t *cr, const char *s, size_t n)` |
| `spinner` | function | `gui/bui_chrome.c:123` | `static void spinner(cairo_t *cr, ui_rgb c, double cx, double cy, double phase)` |
| `star_path` | function | `gui/bui_chrome.c:269` | `static void star_path(cairo_t *cr, double cx, double cy, double ro)` |
| `tab_path` | function | `gui/bui_chrome.c:48` | `static void tab_path(cairo_t *cr, chl_rect t, double r)` |
| `tab_title` | function | `gui/bui_chrome.c:517` | `static void tab_title(cairo_t *cr, const char *s, ui_rgb c, double alpha,                       d...` |
| `text_in` | function | `gui/bui_chrome.c:834` | `static void text_in(cairo_t *cr, const char *s, double x, double baseline, double w, double top, ...` |
| `text_w` | function | `gui/bui_chrome.c:317` | `static double text_w(cairo_t *cr, const char *s, size_t n)` |
| `tone_rgb` | function | `gui/bui_chrome.c:823` | `static ui_rgb tone_rgb(const ui_theme *th, sp_tone t)` |
| `url_text_end` | function | `gui/bui_chrome.c:302` | `static double url_text_end(const bui_chrome_view *v)` |
| `utf8_next` | function | `gui/bui_chrome.c:310` | `static size_t utf8_next(const char *s, size_t n, size_t i)` |
| `clamp_lines` | function | `gui/bui_clamp.c:55` | `void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right)` |
| `drop_rows_past` | function | `gui/bui_clamp.c:80` | `void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom)` |
| `stack` | function | `gui/bui_clamp.c:6` | `* box stack (close_top_box) and a flex/grid item (layout_container) -- come through here. */  #in...` |
| `TABLE` | function | `gui/bui_container.c:12` | `* container TABLE (rd_cont_at) rather than from the head run, because a container * whose children are all...` |
| `_GNU_SOURCE` | macro | `gui/bui_container.c:6` | `#define _GNU_SOURCE` |
| `axis` | function | `gui/bui_container.c:565` | `* differs: items stack on the vertical main axis (fx_column_place) and align on * the horizontal cross axis...` |
| `block_is_oof` | function | `gui/bui_container.c:24` | `static int block_is_oof(const rd_doc *doc, const rd_block *bk)` |
| `box` | function | `gui/bui_container.c:1260` | `* the declared value as the border box (which this path used to do, * despite the comment above claiming the two...` |
| `builds` | function | `gui/bui_container.c:1044` | `* wraps beside it: the same band the top level builds (spec/float.md). */ const rd_block *fk = rd_at(doc, k);` |
| `cont_next_item` | function | `gui/bui_container.c:159` | `int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e)` |
| `container_inner_h` | function | `gui/bui_container.c:124` | `static double container_inner_h(const rd_doc *doc, const pv_cont_def *cdv, double content_w)` |
| `container_inner_h` | function | `gui/bui_container.c:1447` | `container_inner_h(doc, ncd, content_w) <= 0.0)` |
| `descriptor` | function | `gui/bui_container.c:785` | `* placement rides the nested descriptor (spec/grid_areas.md 6). */ int nbc = child_cont_at_level(doc, bk, cid);` |
| `flow` | function | `gui/bui_container.c:1152` | `* it collapse their vertical margins with each other exactly as in * the main flow (CSS 2.1 8.3.1), and none escapes...` |
| `grow_record` | function | `gui/bui_container.c:1534` | `grow_record(L, &(rc_grow_cont)` |
| `item_vmargins` | function | `gui/bui_container.c:103` | `static void item_vmargins(const ui_theme *th, const rd_doc *doc, const pv_box_def *ib,           ...` |
| `items` | function | `gui/bui_container.c:1291` | `* items (Flexbox 4.2);` |
| `layout_container` | function | `gui/bui_container.c:413` | `void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L,                        ...` |
| `own` | function | `gui/bui_container.c:1195` | `* root box of its own (rb < 0) the walk must still stop at the * container's box, or it re-opens the container (and...` |
| `struct` | function | `gui/bui_container.c:776` | `* struct (0 = auto);` |
| `table_item_slot` | function | `gui/bui_container.c:176` | `static void table_item_slot(const rd_doc *doc, size_t k, int cid, int *row, int *col, int *span)` |
| `table_solve` | function | `gui/bui_container.c:193` | `double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th,                     ...` |
| `_GNU_SOURCE` | macro | `gui/bui_control.c:6` | `#define _GNU_SOURCE` |
| `area_line_len` | function | `gui/bui_control.c:227` | `static size_t area_line_len(cairo_t *cr, const char *t, double maxw)` |
| `button_box_width` | function | `gui/bui_control.c:112` | `double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,                      ...` |
| `control_atom_box` | function | `gui/bui_control.c:124` | `int control_atom_box(const rd_doc *doc, const rd_block *b)` |
| `control_atom_width` | function | `gui/bui_control.c:156` | `double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,               ...` |
| `control_content_width` | function | `gui/bui_control.c:134` | `double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avai...` |
| `control_font` | function | `gui/bui_control.c:102` | `void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `control_pad` | function | `gui/bui_control.c:62` | `void control_pad(const browser_window *w, const rd_block *b, double *px, double *py)` |
| `draw_area_text` | function | `gui/bui_control.c:241` | `static void draw_area_text(cairo_t *cr, const browser_window *w, const rd_block *b, int author_fa...` |
| `field_chars_width` | function | `gui/bui_control.c:41` | `double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b)` |
| `field_text_height` | function | `gui/bui_control.c:56` | `double field_text_height(const rd_block *b, double line_h)` |
| `input_box_width` | function | `gui/bui_control.c:11` | `double input_box_width(double content_w)` |
| `input_field_width` | function | `gui/bui_control.c:32` | `double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,                ...` |
| `next_option` | function | `gui/bui_control.c:70` | `static const char *next_option(const char **cursor, const char **value, size_t *vlen,            ...` |
| `paint_button_face` | function | `gui/bui_control.c:206` | `static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,          ...` |
| `paint_tick` | function | `gui/bui_control.c:168` | `static void paint_tick(cairo_t *cr, const ui_theme *th, int radio, int checked, int focused,     ...` |
| `rd_build` | function | `gui/bui_control.c:661` | `* rd_build (-1 = auto/off -> theme caret). */ if (b->caret_color >= 0 && !w->force_theme) set_rgb(cr...` |
| `select_box_width` | function | `gui/bui_control.c:86` | `double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w)` |
| `set_rgb` | function | `gui/bui_control.c:300` | `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)` |
| `set_rgb` | function | `gui/bui_control.c:347` | `else set_rgb(cr, (b->fg_rgb >= 0) ? rgb_from_packed(b->fg_rgb) : (ui_rgb)` |
| `_GNU_SOURCE` | macro | `gui/bui_defer.c:6` | `#define _GNU_SOURCE` |
| `beside` | function | `gui/bui_defer.c:172` | `* margin: nothing to pull up beside (CSS 2.1 9.5.1 rule 5 -- a float's top is never * above an earlier block). They...` |
| `block_in_table_caption` | function | `gui/bui_defer.c:16` | `static int block_in_table_caption(const rd_doc *doc, const rd_block *b)` |
| `defer_append` | function | `gui/bui_defer.c:218` | `static int defer_append(rc_defer *d, int key, int side,                         int ml, int mlpct...` |
| `defer_col_shrink_w` | function | `gui/bui_defer.c:308` | `static double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th,       ...` |
| `defer_flush` | function | `gui/bui_defer.c:392` | `void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L,                         rc_s...` |
| `defer_key_block` | function | `gui/bui_defer.c:31` | `int defer_key_block(const rd_block *bk)` |
| `defer_split` | function | `gui/bui_defer.c:63` | `int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end,                        ...` |
| `float_founder_edges` | function | `gui/bui_defer.c:283` | `double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w)` |
| `run_width_in_float` | function | `gui/bui_defer.c:355` | `int run_width_in_float(const rd_doc *doc, const rd_block *b)` |
| `runs_take_room` | function | `gui/bui_defer.c:294` | `static int runs_take_room(const rd_doc *doc, size_t k, size_t e)` |
| `width` | function | `gui/bui_defer.c:422` | `* box width (an inline-block icon `width:12px` inside the float) is * not the float's. */ double t =...` |
| `x` | function | `gui/bui_defer.c:474` | `* reported x is already the BORDER x (the §7c.2 rule);` |
| `_GNU_SOURCE` | macro | `gui/bui_docflow.c:6` | `#define _GNU_SOURCE` |
| `approximation` | function | `gui/bui_docflow.c:39` | `* anchors on the Stage 2d approximation (fail-open: content never vanishes). */ static void oof_s...` |
| `blit_image_box` | function | `gui/bui_docflow.c:532` | `void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk,                         ...` |
| `count` | function | `gui/bui_docflow.c:17` | `* the box count (a hostile parent cycle terminates). */ static int oof_depth(const rd_doc *doc, s...` |
| `defer_root_of` | function | `gui/bui_docflow.c:515` | `int defer_root_of(const rc_layout *L, int bid)` |
| `defer_wants` | function | `gui/bui_docflow.c:523` | `int defer_wants(const rc_layout *L, int bid, int only_root)` |
| `it` | function | `gui/bui_docflow.c:197` | `* can make layout_doc open boxes above it (the page's <body>, a nav wrapper);` |
| `margin` | function | `gui/bui_docflow.c:245` | `* own left margin (the margin box starts at the anchor point), a right- * anchored one ends at it. Same for the...` |
| `one` | function | `gui/bui_docflow.c:415` | `* the padding of the boxes between the text and this one (a padded * `<a display:flex>` entry is as wide as its...` |
| `page` | function | `gui/bui_docflow.c:298` | `* such a page (Wikipedia's Vector skin) at 1080px, and a page made only of boxes has no  * in-flo...` |
| `paint_image_row` | function | `gui/bui_docflow.c:627` | `void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk,                        ...` |
| `position_boxes` | function | `gui/bui_docflow.c:320` | `static void position_boxes(cairo_t *cr, const browser_window *w, double content_w,               ...` |
| `position_doc` | function | `gui/bui_docflow.c:314` | `void position_doc(cairo_t *cr, const browser_window *w, double content_w,                        ...` |
| `_GNU_SOURCE` | macro | `gui/bui_events.c:6` | `#define _GNU_SOURCE` |
| `adopt_document` | function | `gui/bui_events.c:100` | `static void adopt_document(browser_window *w, fetch_job *j)` |
| `chrome_view_fill` | function | `gui/bui_events.c:552` | `void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,               ...` |
| `deco_configure` | function | `gui/bui_events.c:854` | `static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode)` |
| `deliver_fetch_result` | function | `gui/bui_events.c:174` | `void deliver_fetch_result(browser_window *w, fetch_job *j)` |
| `drain_fetch_results` | function | `gui/bui_events.c:248` | `void drain_fetch_results(browser_window *w)` |
| `draw_findbar` | function | `gui/bui_events.c:632` | `static void draw_findbar(cairo_t *cr, browser_window *w)` |
| `draw_menu` | function | `gui/bui_events.c:454` | `static void draw_menu(cairo_t *cr, browser_window *w)` |
| `draw_omnibox` | function | `gui/bui_events.c:597` | `static void draw_omnibox(cairo_t *cr, browser_window *w)` |
| `draw_site_panel` | function | `gui/bui_events.c:537` | `static void draw_site_panel(cairo_t *cr, browser_window *w)` |
| `draw_toast` | function | `gui/bui_events.c:485` | `static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset)` |
| `ensure_download_dir` | function | `gui/bui_events.c:19` | `static int ensure_download_dir(char *out, size_t outsz)` |
| `it` | function | `gui/bui_events.c:241` | `* the new one can replace it (spec/page_load.md). */ if (!load_launch(w, j)) show_loaded(w, j, NULL);` |
| `menu_activate` | function | `gui/bui_events.c:424` | `void menu_activate(browser_window *w, int row, am_part part)` |
| `menu_checked_bits` | function | `gui/bui_events.c:412` | `static unsigned menu_checked_bits(const browser_window *w)` |
| `open_site_panel` | function | `gui/bui_events.c:404` | `void open_site_panel(browser_window *w)` |
| `page_identity` | function | `gui/bui_events.c:511` | `static chl_identity page_identity(const browser_window *w)` |
| `paint` | function | `gui/bui_events.c:647` | `static void paint(browser_window *w)` |
| `paint_chrome` | function | `gui/bui_events.c:585` | `static void paint_chrome(cairo_t *cr, browser_window *w)` |
| `preview_drop` | function | `gui/bui_events.c:135` | `void preview_drop(browser_window *w)` |
| `preview_step` | function | `gui/bui_events.c:141` | `int preview_step(browser_window *w, uint64_t now)` |
| `redraw` | function | `gui/bui_events.c:755` | `void redraw(browser_window *w)` |
| `reopen_closed_tab` | function | `gui/bui_events.c:397` | `void reopen_closed_tab(browser_window *w)` |
| `resizes` | function | `gui/bui_events.c:831` | `* when the window resizes (a no-op for the other modes). */ if (w->reader) apply_theme(w);` |
| `save_current_page` | function | `gui/bui_events.c:89` | `void save_current_page(browser_window *w)` |
| `save_download` | function | `gui/bui_events.c:56` | `static void save_download(browser_window *w, const char *url, const char *bytes,                 ...` |
| `show_preview` | function | `gui/bui_events.c:121` | `static void show_preview(browser_window *w, fetch_job *j)` |
| `site_panel_act` | function | `gui/bui_events.c:545` | `void site_panel_act(browser_window *w, sp_action a)` |
| `site_panel_now` | function | `gui/bui_events.c:517` | `int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g)` |
| `submit_form_now` | function | `gui/bui_events.c:328` | `void submit_form_now(browser_window *w, const rd_block *rep)` |
| `toggle_choice` | function | `gui/bui_events.c:295` | `void toggle_choice(browser_window *w, const rd_block *ctl)` |
| `toggle_reader` | function | `gui/bui_events.c:386` | `void toggle_reader(browser_window *w)` |
| `toplevel_close` | function | `gui/bui_events.c:845` | `static void toplevel_close(void *data, struct xdg_toplevel *t)` |
| `toplevel_configure` | function | `gui/bui_events.c:823` | `static void toplevel_configure(void *data, struct xdg_toplevel *t,                               ...` |
| `wl_array_for_each` | function | `gui/bui_events.c:839` | `wl_array_for_each(st, states)` |
| `wm_base_ping` | function | `gui/bui_events.c:809` | `static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial)` |
| `write_file_atomic` | function | `gui/bui_events.c:34` | `static int write_file_atomic(const char *path, const void *bytes, size_t len)` |
| `xdg_surface_configure` | function | `gui/bui_events.c:815` | `static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial)` |
| `_GNU_SOURCE` | macro | `gui/bui_export.c:6` | `#define _GNU_SOURCE` |
| `blit_frame_box` | function | `gui/bui_export.c:476` | `void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh)` |
| `caller` | function | `gui/bui_export.c:728` | `* caller (freedom.c --download-pdf) owns the fetch/parse pipeline and supplies the  * out_path ve...` |
| `ensure_bg_slots` | function | `gui/bui_export.c:569` | `static void ensure_bg_slots(browser_window *w)` |
| `ensure_image_slots` | function | `gui/bui_export.c:539` | `static int ensure_image_slots(browser_window *w)` |
| `export_pdf` | function | `gui/bui_export.c:140` | `void export_pdf(browser_window *w)` |
| `export_png` | function | `gui/bui_export.c:694` | `void export_png(browser_window *w)` |
| `ext_view_surface` | function | `gui/bui_export.c:368` | `cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetc...` |
| `fill_frame_slot` | function | `gui/bui_export.c:493` | `void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot,                       ...` |

Next: [SYMBOLS_p2.md](SYMBOLS_p2.md)
