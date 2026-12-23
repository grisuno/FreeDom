# Symbols (page 1 of 34)
Pages: [SYMBOLS.md](SYMBOLS.md), [SYMBOLS_p2.md](SYMBOLS_p2.md), [SYMBOLS_p3.md](SYMBOLS_p3.md), [SYMBOLS_p4.md](SYMBOLS_p4.md), [SYMBOLS_p5.md](SYMBOLS_p5.md), [SYMBOLS_p6.md](SYMBOLS_p6.md), [SYMBOLS_p7.md](SYMBOLS_p7.md), [SYMBOLS_p8.md](SYMBOLS_p8.md), [SYMBOLS_p9.md](SYMBOLS_p9.md), [SYMBOLS_p10.md](SYMBOLS_p10.md), [SYMBOLS_p11.md](SYMBOLS_p11.md), [SYMBOLS_p12.md](SYMBOLS_p12.md), [SYMBOLS_p13.md](SYMBOLS_p13.md), [SYMBOLS_p14.md](SYMBOLS_p14.md), [SYMBOLS_p15.md](SYMBOLS_p15.md), [SYMBOLS_p16.md](SYMBOLS_p16.md), [SYMBOLS_p17.md](SYMBOLS_p17.md), [SYMBOLS_p18.md](SYMBOLS_p18.md), [SYMBOLS_p19.md](SYMBOLS_p19.md), [SYMBOLS_p20.md](SYMBOLS_p20.md), [SYMBOLS_p21.md](SYMBOLS_p21.md), [SYMBOLS_p22.md](SYMBOLS_p22.md), [SYMBOLS_p23.md](SYMBOLS_p23.md), [SYMBOLS_p24.md](SYMBOLS_p24.md), [SYMBOLS_p25.md](SYMBOLS_p25.md), [SYMBOLS_p26.md](SYMBOLS_p26.md), [SYMBOLS_p27.md](SYMBOLS_p27.md), [SYMBOLS_p28.md](SYMBOLS_p28.md), [SYMBOLS_p29.md](SYMBOLS_p29.md), [SYMBOLS_p30.md](SYMBOLS_p30.md), [SYMBOLS_p31.md](SYMBOLS_p31.md), [SYMBOLS_p32.md](SYMBOLS_p32.md), [SYMBOLS_p33.md](SYMBOLS_p33.md), [SYMBOLS_p34.md](SYMBOLS_p34.md)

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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_blur_cache.c:8` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `NEXT` | macro | `fuzz/fuzz_border_collapse.c:19` | `#define NEXT` |
| `SIDE` | macro | `fuzz/fuzz_border_collapse.c:20` | `#define SIDE` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_data_refs.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `worker` | function | `fuzz/fuzz_data_url.c:6` | `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, never  * interpreted...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dnr.c:63` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `lo` | function | `fuzz/fuzz_dnr.c:18` | `static unsigned char lo(unsigned char c)` |
| `ref_glob` | function | `fuzz/fuzz_dnr.c:21` | `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n, int lead, int tr...` |
| `ref_match` | function | `fuzz/fuzz_dnr.c:39` | `static int ref_match(const char *f, const char *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_doc_title.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dom.c:48` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ensure_built` | function | `fuzz/fuzz_dom.c:41` | `static void ensure_built(void)` |
| `pass` | function | `fuzz/fuzz_dom_debug.c:8` | `* the measure pass (cap 0) must agree with the would-write return value.  *  * Build & run: make ...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_download.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_exact_key.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `FUZZ_TABS` | macro | `fuzz/fuzz_ext_action.c:13` | `#define FUZZ_TABS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_action.c:62` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `h` | type_alias | `fuzz/fuzz_ext_action.c:14` | `typedef struct snap { uint64_t h[FUZZ_TABS + 1];` |
| `hash_of` | function | `fuzz/fuzz_ext_action.c:23` | `static uint64_t hash_of(const xc_view *v)` |
| `look` | function | `fuzz/fuzz_ext_action.c:41` | `static snap look(const xc_action *a)` |
| `mix` | function | `fuzz/fuzz_ext_action.c:17` | `static uint64_t mix(uint64_t h, const void *p, size_t n)` |
| `snap` | struct | `fuzz/fuzz_ext_action.c:15` | `` |
| `text_ok` | function | `fuzz/fuzz_ext_action.c:35` | `static void text_ok(const char *s, size_t max)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_api.c:46` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `kv` | struct | `fuzz/fuzz_ext_api.c:25` | `` |
| `run` | function | `fuzz/fuzz_ext_api.c:29` | `static char *run(xa_state *s, const char *c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_inject.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `check` | function | `fuzz/fuzz_ext_inject.c:11` | `static void check(xj_done *d)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_install.c:27` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `_POSIX_C_SOURCE` | macro | `fuzz/fuzz_ext_install.c:8` | `#define _POSIX_C_SOURCE` |
| `all_zero` | function | `fuzz/fuzz_ext_install.c:20` | `static int all_zero(const void *p, size_t n)` |
| `stem_char` | function | `fuzz/fuzz_ext_install.c:15` | `static int stem_char(unsigned char c)` |
| `FUZZ_MAX_CALLS` | macro | `fuzz/fuzz_ext_menu.c:12` | `#define FUZZ_MAX_CALLS` |
| `FUZZ_ROWS` | macro | `fuzz/fuzz_ext_menu.c:13` | `#define FUZZ_ROWS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_menu.c:71` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `call` | function | `fuzz/fuzz_ext_menu.c:30` | `static void call(xu_menu *m, const char *line, size_t n)` |
| `clicks` | function | `fuzz/fuzz_ext_menu.c:45` | `static void clicks(xu_menu *m)` |
| `same` | function | `fuzz/fuzz_ext_menu.c:23` | `static int same(char *a, char *b)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_msg.c:42` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `find` | function | `fuzz/fuzz_ext_msg.c:18` | `static shadow *find(uint64_t id)` |
| `live` | function | `fuzz/fuzz_ext_msg.c:23` | `static size_t live(void)` |
| `pbg` | function | `fuzz/fuzz_ext_msg.c:35` | `static pshadow *pbg(uint16_t ext, uint64_t id)` |
| `plive` | function | `fuzz/fuzz_ext_msg.c:40` | `static size_t plive(void)` |
| `pshadow` | struct | `fuzz/fuzz_ext_msg.c:26` | `` |
| `pwin` | function | `fuzz/fuzz_ext_msg.c:30` | `static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local)` |
| `shadow` | struct | `fuzz/fuzz_ext_msg.c:14` | `` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_prompt.c:42` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `plain` | function | `fuzz/fuzz_ext_prompt.c:30` | `static void plain(const char *s)` |
| `px` | function | `fuzz/fuzz_ext_prompt.c:11` | `static double px(void *ctx, const char *s, size_t n, xpr_font f)` |
| `readable` | function | `fuzz/fuzz_ext_prompt.c:35` | `static void readable(const char *s)` |
| `take` | function | `fuzz/fuzz_ext_prompt.c:16` | `static char *take(const uint8_t **d, size_t *n)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_grid_tracks.c:47` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `NMAX` | macro | `fuzz/fuzz_grid_tracks.c:10` | `#define NMAX` |
| `min_code` | function | `fuzz/fuzz_grid_tracks.c:35` | `static int min_code(rd *r)` |
| `rd` | struct | `fuzz/fuzz_grid_tracks.c:12` | `` |
| `track_code` | function | `fuzz/fuzz_grid_tracks.c:22` | `static int track_code(rd *r)` |
| `u16` | function | `fuzz/fuzz_grid_tracks.c:14` | `static unsigned u16(rd *r)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_group_index.c:9` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_hit_stack.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)` |
| `MAXE` | macro | `fuzz/fuzz_hit_stack.c:12` | `#define MAXE` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_hls.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_identity.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_image_decode.c:33` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `poke_and_free` | function | `fuzz/fuzz_image_decode.c:22` | `static void poke_and_free(img_pixels *px)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_img_memo.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fr` | function | `fuzz/fuzz_img_memo.c:12` | `static void fr(void *v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_import_map.c:24` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fres` | function | `fuzz/fuzz_import_map.c:17` | `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_inner_scroll.c:17` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_inner_scroll.c:10` | `static double take(const uint8_t **d, size_t *n)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_select_menu.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_text_codec.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `well_formed` | function | `fuzz/fuzz_text_codec.c:13` | `static void well_formed(const uint8_t *p, size_t n)` |
| `CAP` | macro | `fuzz/fuzz_text_select.c:9` | `#define CAP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_text_select.c:37` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)` |
| `MAXB` | macro | `fuzz/fuzz_text_select.c:8` | `#define MAXB` |
| `blank` | function | `fuzz/fuzz_text_select.c:11` | `static int blank(char c)` |
| `is_start` | function | `fuzz/fuzz_text_select.c:33` | `static int is_start(const txs_block *b, size_t off)` |
| `slow` | function | `fuzz/fuzz_text_select.c:14` | `static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o)` |
| `ASCII` | function | `fuzz/fuzz_text_shape.c:56` | `* printable ASCII (one run, the requested face) the two must agree. */ double m = tsh_measure(&f, px, text, len);` |
| `FZ_CAP` | macro | `fuzz/fuzz_text_shape.c:23` | `#define FZ_CAP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_text_shape.c:25` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `glyph` | function | `fuzz/fuzz_text_shape.c:54` | `* one lacks a glyph (spec/text_shape.md 8);` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_textfield.c:19` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MODEL_MAX` | macro | `fuzz/fuzz_textfield.c:10` | `#define MODEL_MAX` |
| `check` | function | `fuzz/fuzz_textfield.c:14` | `static void check(const tf_field *f)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url.c:59` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_split` | function | `fuzz/fuzz_url.c:31` | `static void check_split(const char *url)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url_whatwg.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `stable` | function | `fuzz/fuzz_url_whatwg.c:9` | `static void stable(const uw_url *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_video_controls.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_video_controls.c:8` | `static double take(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wasm.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `CHECK` | macro | `fuzz/fuzz_web_request.c:15` | `#define CHECK(c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_web_request.c:30` | `int LLVMFuzzerTestOneInput(const uint8_t *p, size_t n)` |
| `cut` | function | `fuzz/fuzz_web_request.c:17` | `static char *cut(const uint8_t **p, size_t *n, uint8_t sep)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_web_store.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check` | function | `fuzz/fuzz_web_store.c:12` | `static void check(const char *id, int ok)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webcrypto.c:88` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXN` | macro | `fuzz/fuzz_webcrypto.c:13` | `#define MAXN` |
| `check_ciphers` | function | `fuzz/fuzz_webcrypto.c:55` | `static void check_ciphers(const uint8_t *data, size_t size)` |
| `check_keys` | function | `fuzz/fuzz_webcrypto.c:15` | `static void check_keys(const uint8_t *data, size_t size)` |
| `check_rsa` | function | `fuzz/fuzz_webcrypto.c:43` | `static void check_rsa(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webext.c:41` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `cstr` | function | `fuzz/fuzz_webext.c:32` | `static char *cstr(const uint8_t *d, size_t n)` |
| `ref_glob` | function | `fuzz/fuzz_webext.c:18` | `static int ref_glob(const char *p, const char *s)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `FZ_GLYPHS` | macro | `fuzz/fuzz_webfont_register.c:24` | `#define FZ_GLYPHS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont_register.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wire_identity.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXH` | macro | `fuzz/fuzz_wire_identity.c:10` | `#define MAXH` |
| `CURSOR_STEP_MS` | macro | `gui/browser_ui.c:118` | `#define CURSOR_STEP_MS` |
| `LOAD_FADE_STEP_MS` | macro | `gui/browser_ui.c:119` | `#define LOAD_FADE_STEP_MS` |
| `_GNU_SOURCE` | macro | `gui/browser_ui.c:10` | `#define _GNU_SOURCE` |
| `absolute_start` | function | `gui/browser_ui.c:1020` | `static const char *absolute_start(const char *start, char *abs, size_t cap)` |
| `any_tab_loading` | function | `gui/browser_ui.c:121` | `static int any_tab_loading(const browser_window *w)` |
| `apply_theme` | function | `gui/browser_ui.c:25` | `void apply_theme(browser_window *w)` |
| `apply_zoom` | function | `gui/browser_ui.c:39` | `void apply_zoom(browser_window *w)` |
| `buffer_release` | function | `gui/browser_ui.c:50` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `cost` | function | `gui/browser_ui.c:1559` | `* measured cost (floor 33 ms = the existing ~30 fps ceiling):              * cheap pages paint at...` |
| `cursor_step` | function | `gui/browser_ui.c:177` | `static int cursor_step(browser_window *w)` |
| `destroy_buffer` | function | `gui/browser_ui.c:64` | `static void destroy_buffer(browser_window *w)` |
| `element` | function | `gui/browser_ui.c:163` | `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand  * even without...` |
| `ensure_buffer` | function | `gui/browser_ui.c:99` | `int ensure_buffer(browser_window *w)` |
| `eval_dump_console` | function | `gui/browser_ui.c:892` | `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)` |
| `fb_buffer_release` | function | `gui/browser_ui.c:61` | `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `flow` | function | `gui/browser_ui.c:1537` | `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...` |
| `go_omnibox` | function | `gui/browser_ui.c:339` | `void go_omnibox(browser_window *w)` |
| `gui_eval_step` | function | `gui/browser_ui.c:944` | `static int gui_eval_step(browser_window *w, uint64_t now)` |
| `gui_is_idle` | function | `gui/browser_ui.c:903` | `static int gui_is_idle(const browser_window *w)` |
| `gui_timing_step` | function | `gui/browser_ui.c:909` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `http_cache_enable` | function | `gui/browser_ui.c:983` | `void http_cache_enable(browser_window *w, int on)` |
| `load_current` | function | `gui/browser_ui.c:326` | `void load_current(browser_window *w)` |
| `make_slot` | function | `gui/browser_ui.c:74` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `moves` | function | `gui/browser_ui.c:1160` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `now_ms` | function | `gui/browser_ui.c:19` | `uint64_t now_ms(void)` |
| `ptr_axis` | function | `gui/browser_ui.c:769` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:824` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:815` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:820` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:391` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:242` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:809` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:261` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:279` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraws` | function | `gui/browser_ui.c:1147` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `registry_global` | function | `gui/browser_ui.c:860` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:882` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `saving` | function | `gui/browser_ui.c:1052` | `* disables saving (never clobber);` |
| `scroll_animate_to` | function | `gui/browser_ui.c:765` | `void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:747` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_goal` | function | `gui/browser_ui.c:740` | `double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:708` | `double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:713` | `double scroll_max(const browser_window *w)` |
| `seat_caps` | function | `gui/browser_ui.c:842` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:853` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `set_cursor` | function | `gui/browser_ui.c:130` | `static void set_cursor(browser_window *w, int cur_kind)` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:729` | `static int smooth_scroll_step(browser_window *w)` |
| `startup_abort_release` | function | `gui/browser_ui.c:1003` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:314` | `int stop_loading(browser_window *w)` |
| `ui_run_browser` | function | `gui/browser_ui.c:1026` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `update_hover` | function | `gui/browser_ui.c:187` | `void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:193` | `static void update_hover_inner(browser_window *w)` |
| `BUI_CHROME_FONT` | macro | `gui/browser_ui_internal.h:128` | `#define BUI_CHROME_FONT` |
| `BUI_CHROME_FONT_SIZE` | macro | `gui/browser_ui_internal.h:129` | `#define BUI_CHROME_FONT_SIZE` |
| `BUI_URL_FONT_SIZE` | macro | `gui/browser_ui_internal.h:130` | `#define BUI_URL_FONT_SIZE` |
| `FREEDOM_BROWSER_UI_INTERNAL_H` | macro | `gui/browser_ui_internal.h:2` | `#define FREEDOM_BROWSER_UI_INTERNAL_H` |
| `UI_FONT_SIZE` | macro | `gui/browser_ui_internal.h:30` | `#define UI_FONT_SIZE` |
| `UI_HEADING_LEVELS` | macro | `gui/browser_ui_internal.h:32` | `#define UI_HEADING_LEVELS` |
| `UI_TEXT_MARGIN` | macro | `gui/browser_ui_internal.h:31` | `#define UI_TEXT_MARGIN` |
| `area` | function | `gui/browser_ui_internal.h:228` | `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...` |
| `b` | type_alias | `gui/browser_ui_internal.h:40` | `typedef struct ui_rgb { double r, g, b;` |
| `body_font` | type_alias | `gui/browser_ui_internal.h:42` | `typedef struct ui_theme { double body_font;` |
| `bui_chrome_font` | function | `gui/browser_ui_internal.h:176` | `void bui_chrome_font(cairo_t *cr, double size);` |
| `bui_chrome_view` | struct | `gui/browser_ui_internal.h:133` | `` |
| `bui_find_view` | struct | `gui/browser_ui_internal.h:161` | `` |
| `bui_link_status_flips` | function | `gui/browser_ui_internal.h:208` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y);` |
| `bui_menu_view` | struct | `gui/browser_ui_internal.h:214` | `` |
| `bui_paint_chrome` | function | `gui/browser_ui_internal.h:178` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v);` |
| `bui_paint_findbar` | function | `gui/browser_ui_internal.h:174` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v);` |
| `bui_paint_link_status` | function | `gui/browser_ui_internal.h:203` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left, double right, double...` |
| `bui_paint_menu` | function | `gui/browser_ui_internal.h:223` | `void bui_paint_menu(cairo_t *cr, const ui_theme *th, const bui_menu_view *v);` |
| `bui_paint_popup_box` | function | `gui/browser_ui_internal.h:194` | `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b);` |
| `bui_paint_site_panel` | function | `gui/browser_ui_internal.h:196` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g, int hot_action);` |
| `bui_paint_video_bar` | function | `gui/browser_ui_internal.h:190` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total);` |
| `bui_round_rect` | function | `gui/browser_ui_internal.h:185` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r);` |
| `bui_url_index_at` | function | `gui/browser_ui_internal.h:183` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x);` |
| `bui_url_text_x` | function | `gui/browser_ui_internal.h:181` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift);` |
| `set_rgb` | function | `gui/browser_ui_internal.h:121` | `void set_rgb(cairo_t *cr, ui_rgb c);` |
| `ui_rgb` | struct | `gui/browser_ui_internal.h:41` | `` |
| `ui_theme` | struct | `gui/browser_ui_internal.h:43` | `` |
| `ui_theme_mode` | enum | `gui/browser_ui_internal.h:108` | `` |
| `ICON_BYTES` | macro | `gui/bui_action.c:13` | `#define ICON_BYTES` |
| `ICON_ENTRIES` | macro | `gui/bui_action.c:12` | `#define ICON_ENTRIES` |
| `ICON_FILE_MAX` | macro | `gui/bui_action.c:14` | `#define ICON_FILE_MAX` |
| `ICON_KEY_MAX` | macro | `gui/bui_action.c:15` | `#define ICON_KEY_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_action.c:5` | `#define _GNU_SOURCE` |
| `data_url_of` | function | `gui/bui_action.c:61` | `static char *data_url_of(const uint8_t *b, size_t n)` |
| `ext_action_fill` | function | `gui/bui_action.c:122` | `void ext_action_fill(browser_window *w, int k, bui_chrome_view *v)` |
| `ext_action_tip` | function | `gui/bui_action.c:135` | `int ext_action_tip(browser_window *w, lp_preview *p)` |
| `ext_icon_land` | function | `gui/bui_action.c:109` | `int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf)` |
| `ext_icons_free` | function | `gui/bui_action.c:115` | `void ext_icons_free(browser_window *w)` |
| `from_rgba` | function | `gui/bui_action.c:36` | `static cairo_surface_t *from_rgba(const uint8_t *px, int iw, int ih)` |
| `icon` | struct | `gui/bui_action.c:18` | `` |
| `icon_free` | function | `gui/bui_action.c:20` | `static void icon_free(void *p)` |
| `icon_of` | function | `gui/bui_action.c:82` | `static cairo_surface_t *icon_of(browser_window *w, size_t ext, const xc_view *v)` |
| `keep` | function | `gui/bui_action.c:27` | `static void keep(browser_window *w, const char *key, cairo_surface_t *s)` |
| `no_ctx` | function | `gui/bui_action.c:59` | `static void no_ctx(void *ctx)` |
| `no_fetch` | function | `gui/bui_action.c:53` | `static int no_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body...` |
| `ADDON_MSG_MAX` | macro | `gui/bui_addons.c:22` | `#define ADDON_MSG_MAX` |
| `ADDON_STEP_MS` | macro | `gui/bui_addons.c:21` | `#define ADDON_STEP_MS` |
| `PKG_MAX` | macro | `gui/bui_addons.c:20` | `#define PKG_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_addons.c:6` | `#define _GNU_SOURCE` |
| `act` | function | `gui/bui_addons.c:342` | `static void act(browser_window *w, xpr_act a)` |
| `addons_arm_wait` | function | `gui/bui_addons.c:583` | `int addons_arm_wait(const browser_window *w, uint64_t now)` |
| `addons_deliver` | function | `gui/bui_addons.c:390` | `int addons_deliver(browser_window *w, fetch_job *j)` |
| `addons_enable` | function | `gui/bui_addons.c:176` | `int addons_enable(browser_window *w, const ext_entry *e, int on)` |
| `addons_escape` | function | `gui/bui_addons.c:372` | `int addons_escape(browser_window *w)` |
| `addons_free` | function | `gui/bui_addons.c:255` | `void addons_free(browser_window *w)` |
| `addons_from_page` | function | `gui/bui_addons.c:464` | `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)` |
| `addons_hover` | function | `gui/bui_addons.c:364` | `int addons_hover(browser_window *w, double x, double y)` |
| `addons_list` | function | `gui/bui_addons.c:56` | `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)` |
| `addons_offer` | function | `gui/bui_addons.c:294` | `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)` |
| `addons_paint` | function | `gui/bui_addons.c:547` | `void addons_paint(cairo_t *cr, browser_window *w)` |
| `addons_press` | function | `gui/bui_addons.c:352` | `int addons_press(browser_window *w, double x, double y)` |
| `addons_remove` | function | `gui/bui_addons.c:189` | `addons_removed addons_remove(browser_window *w, const ext_entry *e)` |
| `addons_step` | function | `gui/bui_addons.c:496` | `int addons_step(browser_window *w, uint64_t now)` |
| `addons_store_click` | function | `gui/bui_addons.c:443` | `void addons_store_click(browser_window *w)` |
| `addons_store_state` | function | `gui/bui_addons.c:437` | `int addons_store_state(const browser_window *w)` |
| `addons_ui` | struct | `gui/bui_addons.c:24` | `` |
| `answer_get` | function | `gui/bui_addons.c:414` | `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)` |
| `ask` | function | `gui/bui_addons.c:281` | `static void ask(browser_window *w, const char *url, char *bytes, size_t len, const xi_info *in)` |
| `digest_is` | function | `gui/bui_addons.c:380` | `static int digest_is(const uint8_t *b, size_t n, const char *want)` |
| `drop` | function | `gui/bui_addons.c:245` | `static void drop(browser_window *w)` |
| `entry_info` | function | `gui/bui_addons.c:111` | `static int entry_info(const ext_entry *e, xi_info *in)` |
| `entry_path` | function | `gui/bui_addons.c:87` | `static int entry_path(const ext_entry *e, char *out, size_t cap)` |
| `entry_stem` | function | `gui/bui_addons.c:49` | `static void entry_stem(const ext_entry *e, char *out, size_t cap)` |
| `ext_cmp` | function | `gui/bui_addons.c:44` | `static int ext_cmp(const void *a, const void *b)` |
| `fail` | function | `gui/bui_addons.c:268` | `static void fail(browser_window *w, const char *code, const char *why)` |
| `find_id` | function | `gui/bui_addons.c:125` | `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)` |
| `host_of` | function | `gui/bui_addons.c:276` | `static void host_of(const char *url, char *out, size_t cap)` |
| `install` | function | `gui/bui_addons.c:305` | `static void install(browser_window *w)` |
| `install_dir` | function | `gui/bui_addons.c:204` | `static int install_dir(char *out, size_t cap)` |
| `measure` | function | `gui/bui_addons.c:519` | `static double measure(void *ctx, const char *s, size_t n, xpr_font f)` |
| `package_refused` | function | `gui/bui_addons.c:94` | `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)` |
| `paint_button` | function | `gui/bui_addons.c:530` | `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)` |
| `panel_event` | function | `gui/bui_addons.c:334` | `static int panel_event(browser_window *w, xpr_panel *p)` |
| `panel_now` | function | `gui/bui_addons.c:324` | `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)` |
| `show` | function | `gui/bui_addons.c:261` | `static void show(browser_window *w, xpr_stage s)` |
| `start_install` | function | `gui/bui_addons.c:422` | `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)` |
| `tab_live` | function | `gui/bui_addons.c:143` | `static const page_live *tab_live(const browser_window *w, int i, const char **top)` |
| `tell` | function | `gui/bui_addons.c:149` | `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)` |
| `tell_asker` | function | `gui/bui_addons.c:154` | `static void tell_asker(browser_window *w, const char *msg)` |
| `tell_changed` | function | `gui/bui_addons.c:163` | `static void tell_changed(browser_window *w, const char *what, const char *id)` |
| `ui` | function | `gui/bui_addons.c:240` | `static struct addons_ui *ui(browser_window *w)` |
| `use_font` | function | `gui/bui_addons.c:514` | `static void use_font(cairo_t *cr, xpr_font f)` |
| `write_package` | function | `gui/bui_addons.c:216` | `static int write_package(const struct addons_ui *u)` |
| `_GNU_SOURCE` | macro | `gui/bui_bfc.c:7` | `#define _GNU_SOURCE` |
| `absorb` | function | `gui/bui_bfc.c:92` | `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,  ...` |
| `adopt_text_bufs` | function | `gui/bui_bfc.c:128` | `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` |
| `blank_gap_run` | function | `gui/bui_bfc.c:143` | `int blank_gap_run(const rd_block *b)` |
| `drop_founder_clear` | function | `gui/bui_bfc.c:57` | `static void drop_founder_clear(rd_block *blk, size_t n)` |
| `float_beside_line` | function | `gui/bui_bfc.c:250` | `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `float_founder_box` | function | `gui/bui_bfc.c:164` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)` |
| `float_gap_end` | function | `gui/bui_bfc.c:152` | `size_t float_gap_end(const rd_doc *doc, size_t k)` |
| `flow_line_atom` | function | `gui/bui_bfc.c:344` | `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `last_baseline` | function | `gui/bui_bfc.c:336` | `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` |
| `layout_bfc` | function | `gui/bui_bfc.c:181` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,         ...` |
| `lift_line` | function | `gui/bui_bfc.c:227` | `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` |
| `lower_line` | function | `gui/bui_bfc.c:236` | `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)` |
| `name_outer_founders` | function | `gui/bui_bfc.c:31` | `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` |
| `original_run` | function | `gui/bui_bfc.c:86` | `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,           ...` |
| `place_line_atom` | function | `gui/bui_bfc.c:447` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)` |
| `reroot_run` | function | `gui/bui_bfc.c:13` | `static void reroot_run(rd_block *b, int key, int fbx)` |
| `settle_atom_runs` | function | `gui/bui_bfc.c:71` | `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` |
| `unopened_atom` | function | `gui/bui_bfc.c:307` | `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` |
| `BEVEL_BLACK` | macro | `gui/bui_border.c:16` | `#define BEVEL_BLACK` |
| `bevel_shade` | function | `gui/bui_border.c:20` | `static int bevel_shade(int col, int dark)` |
| `border_default_color` | function | `gui/bui_border.c:9` | `int border_default_color(const ui_theme *th)` |
| `cairo_set_dash` | function | `gui/bui_border.c:139` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:142` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:188` | `cairo_set_dash(cr, (double[])` |
| `cairo_set_dash` | function | `gui/bui_border.c:191` | `cairo_set_dash(cr, (double[])` |
| `paint_box_borders` | function | `gui/bui_border.c:107` | `void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,    ...` |
| `set_bevel` | function | `gui/bui_border.c:28` | `static void set_bevel(cairo_t *cr, int col, int dark)` |
| `side_color` | function | `gui/bui_border.c:31` | `static int side_color(int style, int col, int k, const ui_theme *th)` |
| `_GNU_SOURCE` | macro | `gui/bui_boxes.c:6` | `#define _GNU_SOURCE` |
| `atom_edges` | function | `gui/bui_boxes.c:959` | `double atom_edges(const pv_box_def *d, double cb_w)` |
| `atom_outer_width` | function | `gui/bui_boxes.c:964` | `double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th,                ...` |
| `behind` | function | `gui/bui_boxes.c:339` | `* previous block left behind (CSS 2.1 8.3.1) -- read from the element's cascade, * never a theme constant. The old...` |
| `box_line_visible` | function | `gui/bui_boxes.c:13` | `int box_line_visible(int style)` |
| `box_margin_bottom` | function | `gui/bui_boxes.c:284` | `static double box_margin_bottom(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_margin_top` | function | `gui/bui_boxes.c:277` | `static double box_margin_top(const ui_theme *th, const pv_box_def *def, double cb_w)` |
| `box_path_has` | function | `gui/bui_boxes.c:714` | `int box_path_has(const rd_doc *doc, int block_id, int want)` |
| `box_shrink_width` | function | `gui/bui_boxes.c:894` | `double box_shrink_width(cairo_t *cr, const browser_window *w,                                cons...` |
| `children` | function | `gui/bui_boxes.c:330` | `* own content rect onto the stack so its children (text or nested boxes) place inside  * it. At t...` |
| `close_top_box` | function | `gui/bui_boxes.c:69` | `void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th)` |
| `col_spend_free_space` | function | `gui/bui_boxes.c:16` | `static void col_spend_free_space(rc_layout *L, const rc_open_box *ob, double free_px)` |
| `collapse_into_parent` | function | `gui/bui_boxes.c:308` | `int collapse_into_parent(rc_layout *L, rc_state *s, double mt)` |
| `column` | function | `gui/bui_boxes.c:620` | `*  * Returns the height of the tallest column (0 when there is nothing to fragment). */ static do...` |
| `columns` | function | `gui/bui_boxes.c:728` | `* each card made 1080px columns (huggingface, github). */ int deepest_open_on_path(const rc_state...` |
| `float_item_stop` | function | `gui/bui_boxes.c:753` | `int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop)` |
| `inside_atom` | function | `gui/bui_boxes.c:980` | `static int inside_atom(const rc_state *s)` |
| `it` | function | `gui/bui_boxes.c:1150` | `* sized atom with text reaches it when the flow leaves it (leave_inline_box). */ s->pen_x += ib->pad_l + (ib_empty ?...` |
| `multicol_fragment` | function | `gui/bui_boxes.c:10` | `static double multicol_fragment(rc_layout *L, const rc_open_box *ob, double content_bottom);` |
| `nested_stop` | function | `gui/bui_boxes.c:780` | `int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at)` |
| `open_box_definite_h` | function | `gui/bui_boxes.c:294` | `static double open_box_definite_h(const rc_layout *L, const rc_open_box *ob)` |
| `outer_cont_below` | function | `gui/bui_boxes.c:855` | `static int outer_cont_below(const rd_doc *doc, const rd_block *bk, int box_id)` |
| `picture` | function | `gui/bui_boxes.c:992` | `* painter around the picture (paint_replaced_frame): opening it here too as an inline box * left two empty fragments...` |
| `rc_box_context` | function | `gui/bui_boxes.c:250` | `void rc_box_context(const rc_state *s, double content_w,                            double *ctx_l...` |
| `reconcile_boxes` | function | `gui/bui_boxes.c:1207` | `void reconcile_boxes(cairo_t *cr, const browser_window *w,                             rc_layout ...` |
| `reconcile_boxes_below` | function | `gui/bui_boxes.c:986` | `void reconcile_boxes_below(cairo_t *cr, const browser_window *w,                                 ...` |
| `reconcile_nested_run` | function | `gui/bui_boxes.c:1186` | `void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,       ...` |
| `run_out_of_flow_below` | function | `gui/bui_boxes.c:842` | `static int run_out_of_flow_below(const rd_doc *doc, int id, int box_id)` |
| `shrink_text_w` | function | `gui/bui_boxes.c:873` | `static double shrink_text_w(cairo_t *cr, const browser_window *w, const ui_theme *th,            ...` |
| `table_box_shrink_width` | function | `gui/bui_boxes.c:791` | `static double table_box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th,   ...` |
| `treatment` | function | `gui/bui_boxes.c:1056` | `* block treatment (shrink-wrapped and placed by text-align), which is what a * standalone centred call-to-action...` |
| `two` | function | `gui/bui_boxes.c:83` | `* two (CSS 2.1 8.3.1). With a bottom border or padding it CANNOT escape, so it * is real space inside the content...` |
| `wins` | function | `gui/bui_boxes.c:118` | `* content taller than the ratio still wins (min-height:auto). */         if (bx->aspect_num > 0 &...` |
| `caption_note` | function | `gui/bui_caption.c:9` | `void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom)` |
| `caption_place` | function | `gui/bui_caption.c:20` | `void caption_place(rc_layout *L, const rc_open_box *tbl)` |
| `BUI_ACT_BADGE` | macro | `gui/bui_chrome.c:494` | `#define BUI_ACT_BADGE` |
| `BUI_ACT_BCHARS` | macro | `gui/bui_chrome.c:496` | `#define BUI_ACT_BCHARS` |
| `BUI_ACT_BFONT` | macro | `gui/bui_chrome.c:495` | `#define BUI_ACT_BFONT` |
| `BUI_ACT_ICON` | macro | `gui/bui_chrome.c:493` | `#define BUI_ACT_ICON` |
| `BUI_DISABLED` | macro | `gui/bui_chrome.c:30` | `#define BUI_DISABLED` |
| `BUI_FOCUS_RING` | macro | `gui/bui_chrome.c:28` | `#define BUI_FOCUS_RING` |
| `BUI_ICON_LINE` | macro | `gui/bui_chrome.c:19` | `#define BUI_ICON_LINE` |
| `BUI_INACTIVE_TEXT` | macro | `gui/bui_chrome.c:29` | `#define BUI_INACTIVE_TEXT` |
| `BUI_LS_FONT` | macro | `gui/bui_chrome.c:1079` | `#define BUI_LS_FONT` |
| `BUI_LS_MAX_FRAC` | macro | `gui/bui_chrome.c:1078` | `#define BUI_LS_MAX_FRAC` |
| `BUI_LS_PAD_X` | macro | `gui/bui_chrome.c:1075` | `#define BUI_LS_PAD_X` |
| `BUI_LS_PAD_Y` | macro | `gui/bui_chrome.c:1076` | `#define BUI_LS_PAD_Y` |
| `BUI_LS_RADIUS` | macro | `gui/bui_chrome.c:1077` | `#define BUI_LS_RADIUS` |
| `BUI_PILL_RADIUS` | macro | `gui/bui_chrome.c:21` | `#define BUI_PILL_RADIUS` |
| `BUI_SPINNER_R` | macro | `gui/bui_chrome.c:24` | `#define BUI_SPINNER_R` |
| `BUI_SP_LABEL_W` | macro | `gui/bui_chrome.c:896` | `#define BUI_SP_LABEL_W` |
| `BUI_SP_RADIUS` | macro | `gui/bui_chrome.c:895` | `#define BUI_SP_RADIUS` |
| `BUI_STOP_HALF` | macro | `gui/bui_chrome.c:25` | `#define BUI_STOP_HALF` |
| `BUI_TAB_FADE` | macro | `gui/bui_chrome.c:23` | `#define BUI_TAB_FADE` |
| `BUI_TAB_PAD` | macro | `gui/bui_chrome.c:22` | `#define BUI_TAB_PAD` |
| `BUI_TAB_RADIUS` | macro | `gui/bui_chrome.c:20` | `#define BUI_TAB_RADIUS` |
| `BUI_TWO_PI` | macro | `gui/bui_chrome.c:18` | `#define BUI_TWO_PI` |
| `BUI_URL_END_PAD` | macro | `gui/bui_chrome.c:27` | `#define BUI_URL_END_PAD` |
| `BUI_URL_MEASURE` | macro | `gui/bui_chrome.c:31` | `#define BUI_URL_MEASURE` |
| `BUI_URL_TEXT_PAD` | macro | `gui/bui_chrome.c:26` | `#define BUI_URL_TEXT_PAD` |
| `BUI_VBAR_ALPHA` | macro | `gui/bui_chrome.c:1017` | `#define BUI_VBAR_ALPHA` |
| `BUI_VKNOB_R` | macro | `gui/bui_chrome.c:1019` | `#define BUI_VKNOB_R` |
| `BUI_VTEXT_SIZE` | macro | `gui/bui_chrome.c:1020` | `#define BUI_VTEXT_SIZE` |
| `BUI_VTRACK_ALPHA` | macro | `gui/bui_chrome.c:1018` | `#define BUI_VTRACK_ALPHA` |
| `bui_chrome_font` | function | `gui/bui_chrome.c:61` | `void bui_chrome_font(cairo_t *cr, double size)` |
| `bui_link_status_flips` | function | `gui/bui_chrome.c:1081` | `int bui_link_status_flips(const double zone[3], double ptr_x, double ptr_y)` |
| `bui_paint_chrome` | function | `gui/bui_chrome.c:760` | `void bui_paint_chrome(cairo_t *cr, const bui_chrome_view *v)` |
| `bui_paint_findbar` | function | `gui/bui_chrome.c:846` | `void bui_paint_findbar(cairo_t *cr, const bui_find_view *v)` |
| `bui_paint_link_status` | function | `gui/bui_chrome.c:1085` | `double bui_paint_link_status(cairo_t *cr, const ui_theme *th, const lp_preview *p, double left,  ...` |
| `bui_paint_popup_box` | function | `gui/bui_chrome.c:930` | `void bui_paint_popup_box(cairo_t *cr, const ui_theme *th, chl_rect b)` |
| `bui_paint_site_panel` | function | `gui/bui_chrome.c:948` | `void bui_paint_site_panel(cairo_t *cr, const ui_theme *th, const sp_panel *p, const sp_geom *g,  ...` |
| `bui_paint_video_bar` | function | `gui/bui_chrome.c:1022` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total)` |
| `bui_round_rect` | function | `gui/bui_chrome.c:35` | `void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r)` |
| `bui_url_index_at` | function | `gui/bui_chrome.c:371` | `size_t bui_url_index_at(cairo_t *cr, const bui_chrome_view *v, double x)` |
| `bui_url_text_x` | function | `gui/bui_chrome.c:357` | `double bui_url_text_x(const bui_chrome_view *v, cairo_t *cr, double *shift)` |
| `find_button` | function | `gui/bui_chrome.c:826` | `static void find_button(cairo_t *cr, const bui_find_view *v, chl_rect r, chl_find_part part,     ...` |
| `glyph_info` | function | `gui/bui_chrome.c:210` | `static void glyph_info(cairo_t *cr, double cx, double cy)` |
| `glyph_lock` | function | `gui/bui_chrome.c:161` | `static void glyph_lock(cairo_t *cr, double cx, double cy)` |
| `glyph_overlay` | function | `gui/bui_chrome.c:192` | `static void glyph_overlay(cairo_t *cr, double cx, double cy)` |
| `glyph_page` | function | `gui/bui_chrome.c:200` | `static void glyph_page(cairo_t *cr, double cx, double cy)` |
| `glyph_shield` | function | `gui/bui_chrome.c:137` | `static void glyph_shield(cairo_t *cr, double cx, double cy, int check, int fill)` |
| `glyph_warning` | function | `gui/bui_chrome.c:173` | `static void glyph_warning(cairo_t *cr, double cx, double cy)` |
| `icon_arrow` | function | `gui/bui_chrome.c:76` | `static void icon_arrow(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_chevron` | function | `gui/bui_chrome.c:838` | `static void icon_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_cross` | function | `gui/bui_chrome.c:107` | `static void icon_cross(cairo_t *cr, double cx, double cy, double h)` |
| `icon_menu` | function | `gui/bui_chrome.c:99` | `static void icon_menu(cairo_t *cr, double cx, double cy)` |
| `icon_plus` | function | `gui/bui_chrome.c:115` | `static void icon_plus(cairo_t *cr, double cx, double cy, double h)` |
| `icon_reload` | function | `gui/bui_chrome.c:87` | `static void icon_reload(cairo_t *cr, double cx, double cy)` |
| `icon_side_chevron` | function | `gui/bui_chrome.c:633` | `static void icon_side_chevron(cairo_t *cr, double cx, double cy, int dir)` |
| `icon_stroke` | function | `gui/bui_chrome.c:69` | `static void icon_stroke(cairo_t *cr)` |

Next: [SYMBOLS_p2.md](SYMBOLS_p2.md)
