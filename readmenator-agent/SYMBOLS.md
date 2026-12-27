# Symbols (page 1 of 42)
Pages: [SYMBOLS.md](SYMBOLS.md), [SYMBOLS_p2.md](SYMBOLS_p2.md), [SYMBOLS_p3.md](SYMBOLS_p3.md), [SYMBOLS_p4.md](SYMBOLS_p4.md), [SYMBOLS_p5.md](SYMBOLS_p5.md), [SYMBOLS_p6.md](SYMBOLS_p6.md), [SYMBOLS_p7.md](SYMBOLS_p7.md), [SYMBOLS_p8.md](SYMBOLS_p8.md), [SYMBOLS_p9.md](SYMBOLS_p9.md), [SYMBOLS_p10.md](SYMBOLS_p10.md), [SYMBOLS_p11.md](SYMBOLS_p11.md), [SYMBOLS_p12.md](SYMBOLS_p12.md), [SYMBOLS_p13.md](SYMBOLS_p13.md), [SYMBOLS_p14.md](SYMBOLS_p14.md), [SYMBOLS_p15.md](SYMBOLS_p15.md), [SYMBOLS_p16.md](SYMBOLS_p16.md), [SYMBOLS_p17.md](SYMBOLS_p17.md), [SYMBOLS_p18.md](SYMBOLS_p18.md), [SYMBOLS_p19.md](SYMBOLS_p19.md), [SYMBOLS_p20.md](SYMBOLS_p20.md), [SYMBOLS_p21.md](SYMBOLS_p21.md), [SYMBOLS_p22.md](SYMBOLS_p22.md), [SYMBOLS_p23.md](SYMBOLS_p23.md), [SYMBOLS_p24.md](SYMBOLS_p24.md), [SYMBOLS_p25.md](SYMBOLS_p25.md), [SYMBOLS_p26.md](SYMBOLS_p26.md), [SYMBOLS_p27.md](SYMBOLS_p27.md), [SYMBOLS_p28.md](SYMBOLS_p28.md), [SYMBOLS_p29.md](SYMBOLS_p29.md), [SYMBOLS_p30.md](SYMBOLS_p30.md), [SYMBOLS_p31.md](SYMBOLS_p31.md), [SYMBOLS_p32.md](SYMBOLS_p32.md), [SYMBOLS_p33.md](SYMBOLS_p33.md), [SYMBOLS_p34.md](SYMBOLS_p34.md), [SYMBOLS_p35.md](SYMBOLS_p35.md), [SYMBOLS_p36.md](SYMBOLS_p36.md), [SYMBOLS_p37.md](SYMBOLS_p37.md), [SYMBOLS_p38.md](SYMBOLS_p38.md), [SYMBOLS_p39.md](SYMBOLS_p39.md), [SYMBOLS_p40.md](SYMBOLS_p40.md), [SYMBOLS_p41.md](SYMBOLS_p41.md), [SYMBOLS_p42.md](SYMBOLS_p42.md)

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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_bookmark_io.c:83` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `bkp_star_build` | function | `fuzz/fuzz_bookmark_io.c:79` | `bkp_star_build(&st, (stp_rect)` |
| `check` | function | `fuzz/fuzz_bookmark_io.c:21` | `static void check(const bm_tree *t)` |
| `edit` | function | `fuzz/fuzz_bookmark_io.c:50` | `static void edit(bm_tree *t, const uint8_t *d, size_t len)` |
| `same` | function | `fuzz/fuzz_bookmark_io.c:13` | `static void same(const bm_tree *a, const bm_tree *b)` |
| `show` | function | `fuzz/fuzz_bookmark_io.c:68` | `static void show(const bm_tree *t, const uint8_t *d, size_t len)` |
| `walked` | function | `fuzz/fuzz_bookmark_io.c:44` | `static size_t walked(const bm_tree *t, bm_id f)` |
| `width` | function | `fuzz/fuzz_bookmark_io.c:66` | `static double width(void *ctx, const char *s, size_t n, stp_font f)` |
| `NEXT` | macro | `fuzz/fuzz_border_collapse.c:19` | `#define NEXT` |
| `SIDE` | macro | `fuzz/fuzz_border_collapse.c:20` | `#define SIDE` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_blur.c:25` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ref_line` | function | `fuzz/fuzz_box_blur.c:12` | `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_hit.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXR` | macro | `fuzz/fuzz_box_hit.c:13` | `#define MAXR` |
| `valid_in` | function | `fuzz/fuzz_box_hit.c:15` | `static int valid_in(const bh_rect *b, double px, double py)` |
| `FB_MAX` | macro | `fuzz/fuzz_box_tree.c:9` | `#define FB_MAX` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_box_tree.c:17` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `order` | function | `fuzz/fuzz_box_tree.c:12` | `* order (spec/compositor.md "Anidado"): the output is a permutation of the positioned * boxes, and a non-negative...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_browser.c:74` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `SNAP_MAX` | macro | `fuzz/fuzz_browser.c:17` | `#define SNAP_MAX` |
| `_POSIX_C_SOURCE` | macro | `fuzz/fuzz_browser.c:8` | `#define _POSIX_C_SOURCE` |
| `flip` | function | `fuzz/fuzz_browser.c:54` | `static char *flip(const char *t, int seal, void *ctx)` |
| `invariants` | function | `fuzz/fuzz_browser.c:48` | `static void invariants(const browser_state *bs)` |
| `lock_check` | function | `fuzz/fuzz_browser.c:63` | `static void lock_check(browser_state *bs)` |
| `pos` | type_alias | `fuzz/fuzz_browser.c:18` | `typedef struct snap { size_t n, pos;` |
| `snap` | struct | `fuzz/fuzz_browser.c:19` | `` |
| `snap_check` | function | `fuzz/fuzz_browser.c:41` | `static void snap_check(const snap *s, const browser_state *bs)` |
| `snap_free` | function | `fuzz/fuzz_browser.c:25` | `static void snap_free(snap *s)` |
| `snap_take` | function | `fuzz/fuzz_browser.c:30` | `static void snap_take(snap *s, const browser_state *bs)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_canvas2d.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `num` | function | `fuzz/fuzz_canvas2d.c:13` | `static double num(const uint8_t **p, const uint8_t *end)` |
| `CHECK` | macro | `fuzz/fuzz_canvas_text.c:14` | `#define CHECK(c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_canvas_text.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `slow_check` | function | `fuzz/fuzz_canvas_text.c:16` | `static int slow_check(const float *p, size_t n)` |
| `LLVMFuzzerCustomMutator` | function | `fuzz/fuzz_cert_log.c:33` | `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)` |
| `LLVMFuzzerInitialize` | function | `fuzz/fuzz_cert_log.c:25` | `int LLVMFuzzerInitialize(int *argc, char ***argv)` |
| `LLVMFuzzerMutate` | function | `fuzz/fuzz_cert_log.c:12` | `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_cert_log.c:51` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `cert` | function | `fuzz/fuzz_cert_log.c:14` | `static X509 *cert(void)` |
| `LLVMFuzzerCustomMutator` | function | `fuzz/fuzz_cert_status.c:62` | `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)` |
| `LLVMFuzzerInitialize` | function | `fuzz/fuzz_cert_status.c:38` | `int LLVMFuzzerInitialize(int *argc, char ***argv)` |
| `LLVMFuzzerMutate` | function | `fuzz/fuzz_cert_status.c:15` | `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_cert_status.c:67` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `cert` | function | `fuzz/fuzz_cert_status.c:17` | `static X509 *cert(const char *cn, long serial, X509 *issuer, EVP_PKEY *key, EVP_PKEY *signer)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_chrome_layout.c:30` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_rect` | function | `fuzz/fuzz_chrome_layout.c:25` | `static void check_rect(chl_rect r)` |
| `take_double` | function | `fuzz/fuzz_chrome_layout.c:15` | `static double take_double(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_clip_shape.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_cookie.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_csp.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css.c:95` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fuzz_root_match` | function | `fuzz/fuzz_css.c:81` | `static int fuzz_root_match(void *ctx, const css_sel *sel)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css_counter.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_css_import.c:50` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_emit` | function | `fuzz/fuzz_css_import.c:15` | `static int fz_emit(void *ctx, const char *s, size_t n)` |
| `fz_out` | struct | `fuzz/fuzz_css_import.c:13` | `` |
| `fz_resolve` | function | `fuzz/fuzz_css_import.c:25` | `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz)` |
| `there` | function | `fuzz/fuzz_css_nest.c:7` | `* safety and the bound are required there (spec/css_nest.md). */ #include <stddef.h> #include <st...` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_data_refs.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `worker` | function | `fuzz/fuzz_data_url.c:6` | `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, never  * interpreted...` |
| `CHECK` | macro | `fuzz/fuzz_dbg_core.c:10` | `#define CHECK(c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dbg_core.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dnr.c:63` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `lo` | function | `fuzz/fuzz_dnr.c:18` | `static unsigned char lo(unsigned char c)` |
| `ref_glob` | function | `fuzz/fuzz_dnr.c:21` | `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n, int lead, int tr...` |
| `ref_match` | function | `fuzz/fuzz_dnr.c:39` | `static int ref_match(const char *f, const char *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_doc_title.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_dom.c:49` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `ensure_built` | function | `fuzz/fuzz_dom.c:42` | `static void ensure_built(void)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_install.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `_POSIX_C_SOURCE` | macro | `fuzz/fuzz_ext_install.c:8` | `#define _POSIX_C_SOURCE` |
| `all_zero` | function | `fuzz/fuzz_ext_install.c:21` | `static int all_zero(const void *p, size_t n)` |
| `stem_char` | function | `fuzz/fuzz_ext_install.c:16` | `static int stem_char(unsigned char c)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_ext_prompt.c:61` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `pins` | function | `fuzz/fuzz_ext_prompt.c:44` | `static void pins(const char *s, size_t n)` |
| `plain` | function | `fuzz/fuzz_ext_prompt.c:31` | `static void plain(const char *s)` |
| `px` | function | `fuzz/fuzz_ext_prompt.c:12` | `static double px(void *ctx, const char *s, size_t n, xpr_font f)` |
| `readable` | function | `fuzz/fuzz_ext_prompt.c:36` | `static void readable(const char *s)` |
| `take` | function | `fuzz/fuzz_ext_prompt.c:17` | `static char *take(const uint8_t **d, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_fb_cmdline.c:24` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `css_lines` | function | `fuzz/fuzz_fb_cmdline.c:8` | `static void css_lines(const char *t, size_t tn)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_file_picker.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `sign` | function | `fuzz/fuzz_file_picker.c:9` | `static int sign(int v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_find_text.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXP` | macro | `fuzz/fuzz_find_text.c:9` | `#define MAXP` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_fmp4.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `QUOTA` | macro | `fuzz/fuzz_fmp4.c:16` | `#define QUOTA` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_frame_policy.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_freebug.c:37` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_gl_wire.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `byte` | function | `fuzz/fuzz_gl_wire.c:3` | `* input byte for byte (nothing the decoder accepted is lost or invented);` |
| `A` | macro | `fuzz/fuzz_gpu_exec.c:36` | `#define A(...)` |
| `LLVMFuzzerInitialize` | function | `fuzz/fuzz_gpu_exec.c:86` | `int LLVMFuzzerInitialize(int *argc, char ***argv)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_gpu_exec.c:95` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `add` | function | `fuzz/fuzz_gpu_exec.c:17` | `static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t *a, uint16_t na,...` |
| `write_seed` | function | `fuzz/fuzz_gpu_exec.c:22` | `static void write_seed(const char *dir, int feedback)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_grid_minmax.c:22` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `NMAX` | macro | `fuzz/fuzz_grid_minmax.c:12` | `#define NMAX` |
| `rd_i32` | function | `fuzz/fuzz_grid_minmax.c:14` | `static int rd_i32(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_grid_names.c:19` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `cut` | function | `fuzz/fuzz_grid_names.c:11` | `static const char *cut(const uint8_t **p, size_t *n, char *buf, size_t cap)` |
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
| `LLVMFuzzerInitialize` | function | `fuzz/fuzz_js_dom.c:253` | `int LLVMFuzzerInitialize(int *argc, char ***argv)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_dom.c:263` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `PAGE_INPUTS` | macro | `fuzz/fuzz_js_dom.c:45` | `#define PAGE_INPUTS` |
| `PAGE_MAX_NODES` | macro | `fuzz/fuzz_js_dom.c:46` | `#define PAGE_MAX_NODES` |
| `TRAIL_FILE` | macro | `fuzz/fuzz_js_dom.c:48` | `#define TRAIL_FILE` |
| `TRAIL_MAX` | macro | `fuzz/fuzz_js_dom.c:47` | `#define TRAIL_MAX` |
| `fz_dom_parent` | function | `fuzz/fuzz_js_dom.c:85` | `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)` |
| `one` | function | `fuzz/fuzz_js_dom.c:228` | `static void one(const uint8_t *data, size_t size)` |
| `page_drop` | function | `fuzz/fuzz_js_dom.c:89` | `static void page_drop(void)` |
| `page_open` | function | `fuzz/fuzz_js_dom.c:100` | `static int page_open(void)` |
| `replay` | function | `fuzz/fuzz_js_dom.c:235` | `static void replay(const char *path)` |
| `run` | function | `fuzz/fuzz_js_dom.c:165` | `static int run(const uint8_t *data, size_t size)` |
| `trail_add` | function | `fuzz/fuzz_js_dom.c:156` | `static void trail_add(const uint8_t *data, size_t size)` |
| `trail_save` | function | `fuzz/fuzz_js_dom.c:148` | `static void trail_save(const char *report)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_js_geom.c:27` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `fz_parent` | struct | `fuzz/fuzz_js_geom.c:17` | `` |
| `fz_parent_of` | function | `fuzz/fuzz_js_geom.c:20` | `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)` |
| `jg_move` | function | `fuzz/fuzz_js_geom.c:45` | `jg_move(&t, size % 3u, (const double[6])` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_frames.c:49` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `rd` | function | `fuzz/fuzz_media_frames.c:14` | `static int rd(void *c, void *buf, size_t n)` |
| `sink` | struct | `fuzz/fuzz_media_frames.c:21` | `` |
| `sound` | function | `fuzz/fuzz_media_frames.c:35` | `static void sound(const uint8_t *data, size_t size)` |
| `src` | struct | `fuzz/fuzz_media_frames.c:13` | `` |
| `wr` | function | `fuzz/fuzz_media_frames.c:22` | `static int wr(void *c, void *buf, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_media_probe.c:28` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `CHECK` | macro | `fuzz/fuzz_motion.c:17` | `#define CHECK(c)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_motion.c:156` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `bound` | function | `fuzz/fuzz_motion.c:59` | `static void bound(const cmo_table *t, const mo_state *s, const cmo_node *n, int first)` |
| `ease_of` | function | `fuzz/fuzz_motion.c:89` | `static cmo_ease ease_of(uint8_t b)` |
| `longhand` | function | `fuzz/fuzz_motion.c:19` | `static void longhand(const char *txt, int list)` |
| `on_ev` | function | `fuzz/fuzz_motion.c:49` | `static void on_ev(void *user, int32_t node, int ev, int anim, uint32_t what, double after, double...` |
| `shorthand` | function | `fuzz/fuzz_motion.c:37` | `static void shorthand(const char *txt, int tr)` |
| `take` | function | `fuzz/fuzz_motion.c:81` | `static size_t take(const uint8_t **p, size_t *n, void *dst, size_t want)` |
| `wire` | function | `fuzz/fuzz_motion.c:96` | `static void wire(const uint8_t *p, size_t n)` |
| `within` | function | `fuzz/fuzz_motion.c:55` | `static int within(const cmo_ease *e)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_req_meta.c:20` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_value` | function | `fuzz/fuzz_req_meta.c:11` | `static void check_value(const char *v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_resource_gate.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `_GNU_SOURCE` | macro | `fuzz/fuzz_resource_gate.c:2` | `#define _GNU_SOURCE` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_scroll_req.c:11` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_sel_syntax.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_select_menu.c:10` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_settings_page.c:31` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_wrap` | function | `fuzz/fuzz_settings_page.c:22` | `static void check_wrap(const char *q, double w)` |
| `measure` | function | `fuzz/fuzz_settings_page.c:17` | `static double measure(void *ctx, const char *s, size_t n, stp_font f)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_site_lists.c:6` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_site_panel.c:33` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `check_rect` | function | `fuzz/fuzz_site_panel.c:28` | `static void check_rect(chl_rect r)` |
| `check_text` | function | `fuzz/fuzz_site_panel.c:20` | `static void check_text(const char *s, size_t cap)` |
| `take_double` | function | `fuzz/fuzz_site_panel.c:14` | `static double take_double(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_smooth_scroll.c:18` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_smooth_scroll.c:11` | `static double take(const uint8_t **d, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_sri.c:9` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url_clean.c:9` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_url_whatwg.c:21` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `stable` | function | `fuzz/fuzz_url_whatwg.c:9` | `static void stable(const uw_url *u)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_video_controls.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `take` | function | `fuzz/fuzz_video_controls.c:8` | `static double take(const uint8_t **p, size_t *n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_view_wire.c:48` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `_GNU_SOURCE` | macro | `fuzz/fuzz_view_wire.c:6` | `#define _GNU_SOURCE` |
| `bytes_of` | function | `fuzz/fuzz_view_wire.c:24` | `static uint8_t *bytes_of(int fd, size_t *n)` |
| `file_of` | function | `fuzz/fuzz_view_wire.c:18` | `static int file_of(void)` |
| `links_end` | function | `fuzz/fuzz_view_wire.c:33` | `static void links_end(const pv_view *v)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wasm.c:14` | `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_web_audio.c:81` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `at` | function | `fuzz/fuzz_web_audio.c:24` | `static double at(in *s)` |
| `in` | struct | `fuzz/fuzz_web_audio.c:16` | `` |
| `number` | function | `fuzz/fuzz_web_audio.c:18` | `static double number(in *s)` |
| `run` | function | `fuzz/fuzz_web_audio.c:26` | `static uint64_t run(const uint8_t *d, size_t n)` |
| `u8` | function | `fuzz/fuzz_web_audio.c:17` | `static unsigned u8(in *s)` |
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
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont.c:13` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `FZ_GLYPHS` | macro | `fuzz/fuzz_webfont_register.c:24` | `#define FZ_GLYPHS` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_webfont_register.c:26` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `LLVMFuzzerTestOneInput` | function | `fuzz/fuzz_wire_identity.c:12` | `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)` |
| `MAXH` | macro | `fuzz/fuzz_wire_identity.c:10` | `#define MAXH` |
| `FREEDOM_FUZZ_LEXBOR_QUARANTINE_H` | macro | `fuzz/lexbor_quarantine.h:2` | `#define FREEDOM_FUZZ_LEXBOR_QUARANTINE_H` |
| `__attribute__` | function | `fuzz/lexbor_quarantine.h:15` | `__attribute__((visibility("default"))) void *lexbor_mraw_free(lexbor_mraw_t *mraw, void *data)` |
| `__attribute__` | function | `fuzz/lexbor_quarantine.h:21` | `__attribute__((visibility("default"))) void *lexbor_dobject_free(lexbor_dobject_t *dobject, void ...` |
| `CURSOR_STEP_MS` | macro | `gui/browser_ui.c:119` | `#define CURSOR_STEP_MS` |
| `LOAD_FADE_STEP_MS` | macro | `gui/browser_ui.c:120` | `#define LOAD_FADE_STEP_MS` |
| `_GNU_SOURCE` | macro | `gui/browser_ui.c:10` | `#define _GNU_SOURCE` |
| `absolute_start` | function | `gui/browser_ui.c:1067` | `static const char *absolute_start(const char *start, char *abs, size_t cap)` |
| `any_tab_loading` | function | `gui/browser_ui.c:122` | `static int any_tab_loading(const browser_window *w)` |
| `apply_theme` | function | `gui/browser_ui.c:26` | `void apply_theme(browser_window *w)` |
| `apply_zoom` | function | `gui/browser_ui.c:40` | `void apply_zoom(browser_window *w)` |
| `buffer_release` | function | `gui/browser_ui.c:51` | `static void buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `cost` | function | `gui/browser_ui.c:1633` | `* measured cost (floor 33 ms = the existing ~30 fps ceiling):              * cheap pages paint at...` |
| `cursor_step` | function | `gui/browser_ui.c:178` | `static int cursor_step(browser_window *w)` |
| `destroy_buffer` | function | `gui/browser_ui.c:65` | `static void destroy_buffer(browser_window *w)` |
| `element` | function | `gui/browser_ui.c:164` | `* cursor:pointer element (a JS-driven button/div, not just an <a>) shows the hand  * even without...` |
| `ensure_buffer` | function | `gui/browser_ui.c:100` | `int ensure_buffer(browser_window *w)` |
| `env_ms` | function | `gui/browser_ui.c:983` | `static uint64_t env_ms(const char *name, uint64_t dflt)` |
| `eval_dump_console` | function | `gui/browser_ui.c:931` | `static void eval_dump_console(FILE *fp, const char *who, const fb_buffer *fc)` |
| `fb_buffer_release` | function | `gui/browser_ui.c:62` | `static void fb_buffer_release(void *data, struct wl_buffer *wl_buffer)` |
| `flow` | function | `gui/browser_ui.c:1611` | `* flow (counting them starved aplay). A video frame read while * overdue overwrites the held slot (standard player...` |
| `go_omnibox` | function | `gui/browser_ui.c:355` | `void go_omnibox(browser_window *w)` |
| `gui_eval_step` | function | `gui/browser_ui.c:992` | `static int gui_eval_step(browser_window *w, uint64_t now)` |
| `gui_is_idle` | function | `gui/browser_ui.c:942` | `static int gui_is_idle(const browser_window *w)` |
| `gui_timing_step` | function | `gui/browser_ui.c:948` | `static int gui_timing_step(browser_window *w, uint64_t now)` |
| `http_cache_enable` | function | `gui/browser_ui.c:1030` | `void http_cache_enable(browser_window *w, int on)` |
| `load_current` | function | `gui/browser_ui.c:342` | `void load_current(browser_window *w)` |
| `make_slot` | function | `gui/browser_ui.c:75` | `static int make_slot(browser_window *w, int i, size_t size, int stride)` |
| `moves` | function | `gui/browser_ui.c:1214` | `* client that stops reading its socket while the pointer moves (spec/wl_guard.md). */ if...` |
| `now_ms` | function | `gui/browser_ui.c:20` | `uint64_t now_ms(void)` |
| `prefs_to_window` | function | `gui/browser_ui.c:1074` | `static void prefs_to_window(browser_window *w)` |
| `profile_start` | function | `gui/browser_ui.c:1091` | `static void profile_start(browser_window *w, int opened)` |
| `ptr_axis` | function | `gui/browser_ui.c:805` | `static void ptr_axis(void *data, struct wl_pointer *p, uint32_t time,                      uint32...` |
| `ptr_axis_discrete` | function | `gui/browser_ui.c:863` | `static void ptr_axis_discrete(void *d, struct wl_pointer *p, uint32_t axis, int32_t discrete)` |
| `ptr_axis_source` | function | `gui/browser_ui.c:854` | `static void ptr_axis_source(void *d, struct wl_pointer *p, uint32_t source)` |
| `ptr_axis_stop` | function | `gui/browser_ui.c:859` | `static void ptr_axis_stop(void *d, struct wl_pointer *p, uint32_t time, uint32_t axis)` |
| `ptr_button` | function | `gui/browser_ui.c:407` | `static void ptr_button(void *d, struct wl_pointer *p, uint32_t serial, uint32_t t,               ...` |
| `ptr_enter` | function | `gui/browser_ui.c:253` | `static void ptr_enter(void *d, struct wl_pointer *p, uint32_t s,                       struct wl_...` |
| `ptr_frame` | function | `gui/browser_ui.c:848` | `static void ptr_frame(void *d, struct wl_pointer *p)` |
| `ptr_leave` | function | `gui/browser_ui.c:273` | `static void ptr_leave(void *d, struct wl_pointer *p, uint32_t s, struct wl_surface *sf)` |
| `ptr_motion` | function | `gui/browser_ui.c:291` | `static void ptr_motion(void *d, struct wl_pointer *p, uint32_t t, wl_fixed_t x, wl_fixed_t y)` |
| `redraws` | function | `gui/browser_ui.c:1201` | `* so a large page with frequent redraws (spinner, JS ticks, video frames) * never hits "Data too big for buffer". A...` |
| `registry_global` | function | `gui/browser_ui.c:899` | `static void registry_global(void *data, struct wl_registry *reg, uint32_t name,                  ...` |
| `registry_remove` | function | `gui/browser_ui.c:921` | `static void registry_remove(void *d, struct wl_registry *r, uint32_t name)` |
| `saving` | function | `gui/browser_ui.c:1089` | `* disables saving (never clobber);` |
| `scroll_animate_to` | function | `gui/browser_ui.c:801` | `void scroll_animate_to(browser_window *w, double target)` |
| `scroll_animate_to_ms` | function | `gui/browser_ui.c:782` | `void scroll_animate_to_ms(browser_window *w, double target, double dur_ms)` |
| `scroll_goal` | function | `gui/browser_ui.c:775` | `double scroll_goal(browser_window *w)` |
| `scroll_line_px` | function | `gui/browser_ui.c:742` | `double scroll_line_px(const browser_window *w)` |
| `scroll_max` | function | `gui/browser_ui.c:747` | `double scroll_max(const browser_window *w)` |
| `seat_caps` | function | `gui/browser_ui.c:881` | `static void seat_caps(void *data, struct wl_seat *seat, uint32_t caps)` |
| `seat_name` | function | `gui/browser_ui.c:892` | `static void seat_name(void *d, struct wl_seat *s, const char *name)` |
| `set_cursor` | function | `gui/browser_ui.c:131` | `void set_cursor(browser_window *w, int cur_kind)` |
| `smooth_scroll_step` | function | `gui/browser_ui.c:763` | `static int smooth_scroll_step(browser_window *w)` |
| `startup_abort_release` | function | `gui/browser_ui.c:1050` | `static void startup_abort_release(browser_window *w)` |
| `stop_loading` | function | `gui/browser_ui.c:330` | `int stop_loading(browser_window *w)` |
| `ui_run_browser` | function | `gui/browser_ui.c:1101` | `ui_status ui_run_browser(const char *start_url_arg)` |
| `update_hover` | function | `gui/browser_ui.c:188` | `void update_hover(browser_window *w)` |
| `update_hover_inner` | function | `gui/browser_ui.c:194` | `static void update_hover_inner(browser_window *w)` |
| `BUI_CHROME_FONT` | macro | `gui/browser_ui_internal.h:128` | `#define BUI_CHROME_FONT` |
| `BUI_CHROME_FONT_SIZE` | macro | `gui/browser_ui_internal.h:129` | `#define BUI_CHROME_FONT_SIZE` |
| `BUI_URL_FONT_SIZE` | macro | `gui/browser_ui_internal.h:130` | `#define BUI_URL_FONT_SIZE` |
| `FREEDOM_BROWSER_UI_INTERNAL_H` | macro | `gui/browser_ui_internal.h:2` | `#define FREEDOM_BROWSER_UI_INTERNAL_H` |
| `UI_FONT_SIZE` | macro | `gui/browser_ui_internal.h:30` | `#define UI_FONT_SIZE` |
| `UI_HEADING_LEVELS` | macro | `gui/browser_ui_internal.h:32` | `#define UI_HEADING_LEVELS` |
| `UI_TEXT_MARGIN` | macro | `gui/browser_ui_internal.h:31` | `#define UI_TEXT_MARGIN` |
| `area` | function | `gui/browser_ui_internal.h:230` | `* tiled over the mask area (ax, ay, aw, ah) by the layer geometry `geo` (css.h CSS_MG_*, * resolved by...` |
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
| `bui_paint_video_bar` | function | `gui/browser_ui_internal.h:190` | `void bui_paint_video_bar(cairo_t *cr, const vcl_geom *g, int paused, double pos, double total, double volume, int full);` |
| `bui_picture_ratio_only` | function | `gui/browser_ui_internal.h:228` | `int bui_picture_ratio_only(cairo_surface_t *s);` |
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
| `ADDON_MSG_MAX` | macro | `gui/bui_addons.c:24` | `#define ADDON_MSG_MAX` |
| `ADDON_STEP_MS` | macro | `gui/bui_addons.c:23` | `#define ADDON_STEP_MS` |
| `PINS_ID` | macro | `gui/bui_addons.c:147` | `#define PINS_ID` |
| `PKG_MAX` | macro | `gui/bui_addons.c:22` | `#define PKG_MAX` |
| `_GNU_SOURCE` | macro | `gui/bui_addons.c:6` | `#define _GNU_SOURCE` |
| `act` | function | `gui/bui_addons.c:436` | `static void act(browser_window *w, xpr_act a)` |
| `addons_arm_wait` | function | `gui/bui_addons.c:676` | `int addons_arm_wait(const browser_window *w, uint64_t now)` |
| `addons_deliver` | function | `gui/bui_addons.c:479` | `int addons_deliver(browser_window *w, fetch_job *j)` |
| `addons_enable` | function | `gui/bui_addons.c:236` | `int addons_enable(browser_window *w, const ext_entry *e, int on)` |
| `addons_escape` | function | `gui/bui_addons.c:466` | `int addons_escape(browser_window *w)` |
| `addons_free` | function | `gui/bui_addons.c:319` | `void addons_free(browser_window *w)` |
| `addons_from_page` | function | `gui/bui_addons.c:553` | `void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page)` |
| `addons_hover` | function | `gui/bui_addons.c:458` | `int addons_hover(browser_window *w, double x, double y)` |
| `addons_list` | function | `gui/bui_addons.c:60` | `size_t addons_list(browser_window *w, ext_entry *out, size_t cap)` |
| `addons_offer` | function | `gui/bui_addons.c:383` | `int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why)` |
| `addons_offer_file` | function | `gui/bui_addons.c:387` | `int addons_offer_file(browser_window *w, const char *path, const char **why)` |
| `addons_paint` | function | `gui/bui_addons.c:636` | `void addons_paint(cairo_t *cr, browser_window *w)` |
| `addons_press` | function | `gui/bui_addons.c:446` | `int addons_press(browser_window *w, double x, double y)` |
| `addons_remove` | function | `gui/bui_addons.c:249` | `addons_removed addons_remove(browser_window *w, const ext_entry *e)` |
| `addons_step` | function | `gui/bui_addons.c:585` | `int addons_step(browser_window *w, uint64_t now)` |
| `addons_store_click` | function | `gui/bui_addons.c:532` | `void addons_store_click(browser_window *w)` |
| `addons_store_state` | function | `gui/bui_addons.c:526` | `int addons_store_state(const browser_window *w)` |
| `addons_ui` | struct | `gui/bui_addons.c:26` | `` |
| `answer_get` | function | `gui/bui_addons.c:503` | `static void answer_get(browser_window *w, uint32_t uid, int req, const char *id)` |
| `ask` | function | `gui/bui_addons.c:347` | `static void ask(browser_window *w, const char *url, const char *from, char *bytes, size_t len, co...` |
| `digest_is` | function | `gui/bui_addons.c:474` | `static int digest_is(const uint8_t *b, size_t n, const char *want)` |
| `drop` | function | `gui/bui_addons.c:309` | `static void drop(browser_window *w)` |
| `entry_info` | function | `gui/bui_addons.c:115` | `static int entry_info(const ext_entry *e, xi_info *in)` |
| `entry_path` | function | `gui/bui_addons.c:91` | `static int entry_path(const ext_entry *e, char *out, size_t cap)` |
| `entry_stem` | function | `gui/bui_addons.c:53` | `static void entry_stem(const ext_entry *e, char *out, size_t cap)` |
| `ext_cmp` | function | `gui/bui_addons.c:48` | `static int ext_cmp(const void *a, const void *b)` |
| `fail` | function | `gui/bui_addons.c:334` | `static void fail(browser_window *w, const char *code, const char *why)` |
| `find_id` | function | `gui/bui_addons.c:129` | `static int find_id(browser_window *w, const char *id, ext_entry *out, xi_info *in)` |
| `hash_hex` | function | `gui/bui_addons.c:149` | `static int hash_hex(const uint8_t *b, size_t n, char hex[AAP_HASH_HEX + 1])` |
| `host_of` | function | `gui/bui_addons.c:342` | `static void host_of(const char *url, char *out, size_t cap)` |
| `install` | function | `gui/bui_addons.c:396` | `static void install(browser_window *w)` |
| `install_dir` | function | `gui/bui_addons.c:268` | `static int install_dir(char *out, size_t cap)` |
| `installed_rec` | function | `gui/bui_addons.c:191` | `static xpn_rec installed_rec(browser_window *w, const ext_entry *e, const xi_info *in)` |
| `measure` | function | `gui/bui_addons.c:608` | `static double measure(void *ctx, const char *s, size_t n, xpr_font f)` |
| `offer` | function | `gui/bui_addons.c:372` | `static int offer(browser_window *w, const char *url, const char *from, char *bytes, size_t len, c...` |
| `package_refused` | function | `gui/bui_addons.c:98` | `static const char *package_refused(const uint8_t *b, size_t n, const char *want, xi_info *in)` |
| `paint_button` | function | `gui/bui_addons.c:619` | `static void paint_button(cairo_t *cr, const ui_theme *th, const xpr_button *b, int hot, int armed)` |
| `panel_event` | function | `gui/bui_addons.c:428` | `static int panel_event(browser_window *w, xpr_panel *p)` |
| `panel_now` | function | `gui/bui_addons.c:417` | `static int panel_now(browser_window *w, cairo_t *cr, xpr_panel *p)` |
| `pins` | function | `gui/bui_addons.c:158` | `static xpn_list *pins(browser_window *w)` |
| `pins_save` | function | `gui/bui_addons.c:171` | `static void pins_save(browser_window *w)` |
| `rec_of` | function | `gui/bui_addons.c:180` | `static xpn_rec rec_of(const xi_info *in, const char *hash, const char *from)` |
| `show` | function | `gui/bui_addons.c:327` | `static void show(browser_window *w, xpr_stage s)` |
| `start_install` | function | `gui/bui_addons.c:511` | `static void start_install(browser_window *w, uint32_t uid, uint64_t doc, int req, const aap_req *q)` |
| `tab_live` | function | `gui/bui_addons.c:203` | `static const page_live *tab_live(const browser_window *w, int i, const char **top)` |
| `tell` | function | `gui/bui_addons.c:209` | `static void tell(browser_window *w, uint32_t uid, int req, const char *msg)` |
| `tell_asker` | function | `gui/bui_addons.c:214` | `static void tell_asker(browser_window *w, const char *msg)` |
| `tell_changed` | function | `gui/bui_addons.c:223` | `static void tell_changed(browser_window *w, const char *what, const char *id)` |
| `ui` | function | `gui/bui_addons.c:304` | `static struct addons_ui *ui(browser_window *w)` |
| `use_font` | function | `gui/bui_addons.c:603` | `static void use_font(cairo_t *cr, xpr_font f)` |
| `write_package` | function | `gui/bui_addons.c:280` | `static int write_package(const struct addons_ui *u)` |
| `_GNU_SOURCE` | macro | `gui/bui_bfc.c:7` | `#define _GNU_SOURCE` |
| `absorb` | function | `gui/bui_bfc.c:94` | `static void absorb(rc_layout *L, rc_layout *Ls, double view_w, double dy, const rd_block *copy,  ...` |
| `adopt_text_bufs` | function | `gui/bui_bfc.c:130` | `static int adopt_text_bufs(rc_layout *L, rc_layout *Ls)` |
| `blank_gap_run` | function | `gui/bui_bfc.c:145` | `int blank_gap_run(const rd_block *b)` |
| `drop_founder_clear` | function | `gui/bui_bfc.c:59` | `static void drop_founder_clear(rd_block *blk, size_t n)` |
| `float_beside_line` | function | `gui/bui_bfc.c:262` | `int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `float_founder_box` | function | `gui/bui_bfc.c:166` | `int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key)` |
| `float_gap_end` | function | `gui/bui_bfc.c:154` | `size_t float_gap_end(const rd_doc *doc, size_t k)` |
| `float_place_whole` | function | `gui/bui_bfc.c:324` | `size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,        ...` |
| `flow_line_atom` | function | `gui/bui_bfc.c:456` | `size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s,           ...` |
| `last_baseline` | function | `gui/bui_bfc.c:448` | `static double last_baseline(const rc_layout *L, size_t r0, size_t r1)` |
| `layout_bfc` | function | `gui/bui_bfc.c:194` | `double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc,         ...` |
| `lift_line` | function | `gui/bui_bfc.c:239` | `static rc_frag *lift_line(rc_layout *L, const rc_state *s, size_t *held)` |
| `lower_line` | function | `gui/bui_bfc.c:248` | `static void lower_line(rc_layout *L, rc_state *s, rc_frag *line, size_t held)` |
| `name_outer_founders` | function | `gui/bui_bfc.c:33` | `static void name_outer_founders(const rd_doc *vd, rd_block *blk, size_t n, int *run_of_box)` |
| `original_run` | function | `gui/bui_bfc.c:88` | `static const rd_block *original_run(const rd_block *p, const rd_block *copy, size_t n,           ...` |
| `place_line_atom` | function | `gui/bui_bfc.c:559` | `void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row)` |
| `reroot_run` | function | `gui/bui_bfc.c:13` | `static void reroot_run(rd_block *b, int key, int fbx)` |
| `settle_atom_runs` | function | `gui/bui_bfc.c:73` | `static void settle_atom_runs(const rd_doc *vd, rd_block *blk, size_t n, int atom, int valign)` |
| `unopened_atom` | function | `gui/bui_bfc.c:419` | `static int unopened_atom(const rc_state *s, const rd_doc *doc, const rd_block *b)` |
| `window_view` | function | `gui/bui_bfc.c:183` | `browser_window *window_view(const browser_window *w)` |
| `window_view_free` | function | `gui/bui_bfc.c:189` | `void window_view_free(browser_window *v)` |
| `MARKS_FILE` | macro | `gui/bui_bookmarks.c:13` | `#define MARKS_FILE` |
| `MARKS_SOURCES` | macro | `gui/bui_bookmarks.c:14` | `#define MARKS_SOURCES` |
| `_GNU_SOURCE` | macro | `gui/bui_bookmarks.c:7` | `#define _GNU_SOURCE` |
| `act` | function | `gui/bui_bookmarks.c:370` | `static void act(browser_window *w, bkp_act a, int arg)` |
| `bkp_star_build` | function | `gui/bui_bookmarks.c:602` | `bkp_star_build(&s, (stp_rect)` |
| `bookmarks_field` | function | `gui/bui_bookmarks.c:480` | `tf_field *bookmarks_field(browser_window *w)` |
| `bookmarks_field_changed` | function | `gui/bui_bookmarks.c:485` | `void bookmarks_field_changed(browser_window *w)` |
| `bookmarks_focus_search` | function | `gui/bui_bookmarks.c:489` | `void bookmarks_focus_search(browser_window *w)` |

Next: [SYMBOLS_p2.md](SYMBOLS_p2.md)
