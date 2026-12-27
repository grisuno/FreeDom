# Subsystem: fuzz (page 1 of 3)
Pages: [KB_fuzz.md](KB_fuzz.md), [KB_fuzz_p2.md](KB_fuzz_p2.md), [KB_fuzz_p3.md](KB_fuzz_p3.md)

## fuzz/fuzz_anchor.c
- Doc: Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a
- Layer: utility
- Language: c
- Symbols:
  - `check_decode` (function, line 15) `static void check_decode(const char *frag)`
  - `check_location` (function, line 23) `static void check_location(const char *frag)`
  - `LLVMFuzzerTestOneInput` (function, line 37) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/anchor.h`, `include/dom.h`, `include/html_parse.h`, `include/url.h`

## fuzz/fuzz_app_menu.c
- Doc: libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes,
- Layer: utility
- Language: c
- Symbols:
  - `take` (function, line 13) `static double take(const uint8_t **p, size_t *n)`
  - `finite_rect` (function, line 19) `static void finite_rect(am_rect r)`
  - `LLVMFuzzerTestOneInput` (function, line 23) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/app_menu.h`

## fuzz/fuzz_blur_cache.c
- Doc: fuzz_blur_cache -- every answer of the cache equals a blur made from scratch (spec/blur_cache.md).
- Layer: infrastructure
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 8) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/blur_cache.h`

## fuzz/fuzz_bookmark_io.c
- Doc: bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md).
- Layer: utility
- Language: c
- Symbols:
  - `same` (function, line 13) `static void same(const bm_tree *a, const bm_tree *b)`
  - `check` (function, line 21) `static void check(const bm_tree *t)`
  - `walked` (function, line 44) `static size_t walked(const bm_tree *t, bm_id f)`
  - `edit` (function, line 50) `static void edit(bm_tree *t, const uint8_t *d, size_t len)`
  - `width` (function, line 66) `static double width(void *ctx, const char *s, size_t n, stp_font f)`
  - `show` (function, line 68) `static void show(const bm_tree *t, const uint8_t *d, size_t len)`
  - `bkp_star_build` (function, line 79) `bkp_star_build(&st, (stp_rect)`
  - `LLVMFuzzerTestOneInput` (function, line 83) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/bookmark_io.h`, `include/bookmark_page.h`

## fuzz/fuzz_border_collapse.c
- Doc: any grid: no crash, refusal leaves the cells alone, and between two plain neighbours the two...
- Layer: utility
- Language: c
- Symbols:
  - `NEXT` (macro, line 19) `#define NEXT`
  - `SIDE` (macro, line 20) `#define SIDE`
- Depends on: `include/border_collapse.h`, `include/css.h`

## fuzz/fuzz_box_blur.c
- Doc: libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma
- Layer: utility
- Language: c
- Symbols:
  - `ref_line` (function, line 12) `static void ref_line(unsigned char *p, int n, int step, int bw, unsigned char *tmp)`
  - `LLVMFuzzerTestOneInput` (function, line 25) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/box_blur.h`

## fuzz/fuzz_box_hit.c
- Layer: utility
- Language: c
- Symbols:
  - `valid_in` (function, line 15) `static int valid_in(const bh_rect *b, double px, double py)`
  - `LLVMFuzzerTestOneInput` (function, line 22) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXR` (macro, line 13) `#define MAXR`
- Depends on: `include/box_hit.h`

## fuzz/fuzz_box_tree.c
- Doc: Hostile box trees (any parent graph, cycles included) through the positioned paint
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 17) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `order` (function, line 12) `* order (spec/compositor.md "Anidado"): the output is a permutation of the positioned * boxes, and a non-negative...`
  - `FB_MAX` (macro, line 9) `#define FB_MAX`
- Depends on: `include/box_tree.h`, `include/page_view.h`

## fuzz/fuzz_browser.c
- Doc: flip: static void snap_check(const snap *s, const browser_state *bs) { if (bs->history_len !=...
- Layer: utility
- Language: c
- Symbols:
  - `snap` (struct, line 19)
  - `pos` (type_alias, line 18) `typedef struct snap { size_t n, pos;`
  - `snap_free` (function, line 25) `static void snap_free(snap *s)`
  - `snap_take` (function, line 30) `static void snap_take(snap *s, const browser_state *bs)`
  - `snap_check` (function, line 41) `static void snap_check(const snap *s, const browser_state *bs)`
  - `invariants` (function, line 48) `static void invariants(const browser_state *bs)`
  - `flip` (function, line 54) `static char *flip(const char *t, int seal, void *ctx)`
  - `lock_check` (function, line 63) `static void lock_check(browser_state *bs)`
  - `LLVMFuzzerTestOneInput` (function, line 74) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `_POSIX_C_SOURCE` (macro, line 8) `#define _POSIX_C_SOURCE`
  - `SNAP_MAX` (macro, line 17) `#define SNAP_MAX`
- Depends on: `include/browser.h`

## fuzz/fuzz_canvas2d.c
- Layer: utility
- Language: c
- Symbols:
  - `num` (function, line 13) `static double num(const uint8_t **p, const uint8_t *end)`
  - `LLVMFuzzerTestOneInput` (function, line 26) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/canvas2d.h`

## fuzz/fuzz_canvas_text.c
- Layer: utility
- Language: c
- Symbols:
  - `slow_check` (function, line 16) `static int slow_check(const float *p, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 31) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
  - `CHECK` (macro, line 14) `#define CHECK(c)`
- Depends on: `include/canvas_text.h`

## fuzz/fuzz_cert_log.c
- Doc: Receipts are the server's bytes: no crash, no leak, and without a log's key none may count...
- Layer: utility
- Language: c
- Symbols:
  - `cert` (function, line 14) `static X509 *cert(void)`
  - `LLVMFuzzerInitialize` (function, line 25) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
  - `LLVMFuzzerCustomMutator` (function, line 33) `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)`
  - `LLVMFuzzerTestOneInput` (function, line 51) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `LLVMFuzzerMutate` (function, line 12) `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);`
- Depends on: `include/cert_log.h`

## fuzz/fuzz_cert_status.c
- Doc: Stapled OCSP bytes come from the server: no crash, no leak, and without the authority's key no...
- Layer: utility
- Language: c
- Symbols:
  - `cert` (function, line 17) `static X509 *cert(const char *cn, long serial, X509 *issuer, EVP_PKEY *key, EVP_PKEY *signer)`
  - `LLVMFuzzerInitialize` (function, line 38) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
  - `LLVMFuzzerCustomMutator` (function, line 62) `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned int seed)`
  - `LLVMFuzzerTestOneInput` (function, line 67) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `LLVMFuzzerMutate` (function, line 15) `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);`
- Depends on: `include/cert_status.h`

## fuzz/fuzz_chrome_layout.c
- Doc: libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page
- Layer: presentation
- Language: c
- Symbols:
  - `take_double` (function, line 15) `static double take_double(const uint8_t **p, size_t *n)`
  - `check_rect` (function, line 25) `static void check_rect(chl_rect r)`
  - `LLVMFuzzerTestOneInput` (function, line 30) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/chrome_layout.h`

## fuzz/fuzz_clip_shape.c
- Doc: clip_shape (spec/clip_shape.md): hostile text.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/clip_shape.h`

## fuzz/fuzz_cookie.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/cookie.h`

## fuzz/fuzz_csp.c
- Doc: csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/csp.h`

## fuzz/fuzz_css.c
- Doc: fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed <html...
- Layer: utility
- Language: c
- Symbols:
  - `fuzz_root_match` (function, line 81) `static int fuzz_root_match(void *ctx, const css_sel *sel)`
  - `LLVMFuzzerTestOneInput` (function, line 95) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/css.h`, `include/css_mq.h`, `include/css_select.h`, `include/flex_layout.h`

## fuzz/fuzz_css_counter.c
- Doc: libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/css_counter.h`

## fuzz/fuzz_css_import.c
- Doc: fuzz_css_import -- hostile stylesheet text through the @import prelude reader
- Layer: utility
- Language: c
- Symbols:
  - `fz_out` (struct, line 13)
  - `fz_emit` (function, line 15) `static int fz_emit(void *ctx, const char *s, size_t n)`
  - `fz_resolve` (function, line 25) `static int fz_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `LLVMFuzzerTestOneInput` (function, line 50) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/css_import.h`

## fuzz/fuzz_css_nest.c
- Doc: libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets.
- Layer: utility
- Language: c
- Symbols:
  - `there` (function, line 7) `* safety and the bound are required there (spec/css_nest.md). */
#include <stddef.h>
#include <st...`
- Depends on: `include/css_nest.h`

## fuzz/fuzz_data_refs.c
- Doc: data_refs over hostile sheet text.
- Layer: data_access
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/data_refs.h`

## fuzz/fuzz_data_url.c
- Layer: data_access
- Language: c
- Symbols:
  - `worker` (function, line 6) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, never
 * interpreted...`
- Depends on: `include/data_url.h`

## fuzz/fuzz_dbg_core.c
- Doc: The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `CHECK` (macro, line 10) `#define CHECK(c)`
- Depends on: `include/dbg_core.h`, `include/fb_panes.h`

## fuzz/fuzz_dnr.c
- Doc: ref_glob: #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" #include...
- Layer: utility
- Language: c
- Symbols:
  - `lo` (function, line 18) `static unsigned char lo(unsigned char c)`
  - `ref_glob` (function, line 21) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n, int lead, int tr...`
  - `ref_match` (function, line 39) `static int ref_match(const char *f, const char *u)`
  - `LLVMFuzzerTestOneInput` (function, line 63) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/dnr.h`, `include/header_ops.h`

## fuzz/fuzz_dnr_regex.c
- Layer: utility
- Language: c
- Depends on: `include/dnr_regex.h`

## fuzz/fuzz_doc_title.c
- Doc: Fuzzer for doc_title (spec/doc_title.md): the title is always valid UTF-8, bounded by
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 26) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/doc_title.h`

## fuzz/fuzz_dom.c
- Layer: utility
- Language: c
- Symbols:
  - `ensure_built` (function, line 42) `static void ensure_built(void)`
  - `LLVMFuzzerTestOneInput` (function, line 49) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `fuzz/lexbor_quarantine.h`, `include/dom.h`, `include/html_parse.h`

## fuzz/fuzz_dom_debug.c
- Layer: utility
- Language: c
- Symbols:
  - `pass` (function, line 8) `* the measure pass (cap 0) must agree with the would-write return value.
 *
 * Build & run: make ...`
- Depends on: `include/dom_debug.h`, `include/html_parse.h`, `include/page_view.h`, `include/render_doc.h`, `include/render_policy.h`

## fuzz/fuzz_download.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 31) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/download.h`

## fuzz/fuzz_exact_key.c
- Doc: libFuzzer harness for exact_key (spec/exact_key.md).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 22) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/exact_key.h`

## fuzz/fuzz_ext_action.c
- Doc: h: define FUZZ_TABS 4u
- Layer: presentation
- Language: c
- Symbols:
  - `snap` (struct, line 15)
  - `h` (type_alias, line 14) `typedef struct snap { uint64_t h[FUZZ_TABS + 1];`
  - `mix` (function, line 17) `static uint64_t mix(uint64_t h, const void *p, size_t n)`
  - `hash_of` (function, line 23) `static uint64_t hash_of(const xc_view *v)`
  - `text_ok` (function, line 35) `static void text_ok(const char *s, size_t max)`
  - `look` (function, line 41) `static snap look(const xc_action *a)`
  - `LLVMFuzzerTestOneInput` (function, line 62) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `FUZZ_TABS` (macro, line 13) `#define FUZZ_TABS`
- Depends on: `include/ext_action.h`, `include/webext.h`

## fuzz/fuzz_ext_api.c
- Layer: presentation
- Language: c
- Symbols:
  - `kv` (struct, line 25)
  - `run` (function, line 29) `static char *run(xa_state *s, const char *c)`
  - `LLVMFuzzerTestOneInput` (function, line 46) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/css.h`, `include/ext_api.h`, `include/json_lite.h`

## fuzz/fuzz_ext_inject.c
- Doc: ext_inject: random opens, answers and departures against a shadow count; every finished answer...
- Layer: infrastructure
- Language: c
- Symbols:
  - `check` (function, line 11) `static void check(xj_done *d)`
  - `LLVMFuzzerTestOneInput` (function, line 26) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/ext_inject.h`, `include/json_lite.h`

## fuzz/fuzz_ext_install.c
- Layer: utility
- Language: c
- Symbols:
  - `stem_char` (function, line 16) `static int stem_char(unsigned char c)`
  - `all_zero` (function, line 21) `static int all_zero(const void *p, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `_POSIX_C_SOURCE` (macro, line 8) `#define _POSIX_C_SOURCE`
- Depends on: `include/ext_install.h`, `include/utf8_step.h`

## fuzz/fuzz_ext_menu.c
- Layer: utility
- Language: c
- Symbols:
  - `same` (function, line 23) `static int same(char *a, char *b)`
  - `call` (function, line 30) `static void call(xu_menu *m, const char *line, size_t n)`
  - `clicks` (function, line 45) `static void clicks(xu_menu *m)`
  - `LLVMFuzzerTestOneInput` (function, line 71) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `FUZZ_MAX_CALLS` (macro, line 12) `#define FUZZ_MAX_CALLS`
  - `FUZZ_ROWS` (macro, line 13) `#define FUZZ_ROWS`
- Depends on: `include/ext_menu.h`

## fuzz/fuzz_ext_msg.c
- Doc: pshadow: #include "ext_msg.h" typedef struct { uint64_t id, local; uint32_t from, to; uint16_t...
- Layer: utility
- Language: c
- Symbols:
  - `shadow` (struct, line 14)
  - `pshadow` (struct, line 26)
  - `find` (function, line 18) `static shadow *find(uint64_t id)`
  - `live` (function, line 23) `static size_t live(void)`
  - `pwin` (function, line 30) `static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local)`
  - `pbg` (function, line 35) `static pshadow *pbg(uint16_t ext, uint64_t id)`
  - `plive` (function, line 40) `static size_t plive(void)`
  - `LLVMFuzzerTestOneInput` (function, line 42) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/ext_msg.h`

## fuzz/fuzz_ext_prompt.c
- Doc: libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry.
- Layer: utility
- Language: c
- Symbols:
  - `px` (function, line 12) `static double px(void *ctx, const char *s, size_t n, xpr_font f)`
  - `take` (function, line 17) `static char *take(const uint8_t **d, size_t *n)`
  - `plain` (function, line 31) `static void plain(const char *s)`
  - `readable` (function, line 36) `static void readable(const char *s)`
  - `pins` (function, line 44) `static void pins(const char *s, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 61) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/addon_api.h`, `include/ext_pin.h`, `include/ext_prompt.h`, `include/load_status.h`

## fuzz/fuzz_fb_cmdline.c
- Doc: A line of the CSS panel stays inside its line, and an edit's expression holds no quote that ends...
- Layer: utility
- Language: c
- Symbols:
  - `css_lines` (function, line 8) `static void css_lines(const char *t, size_t tn)`
  - `LLVMFuzzerTestOneInput` (function, line 24) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/fb_cmdline.h`, `include/fb_panes.h`

## fuzz/fuzz_file_picker.c
- Doc: libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows.
- Layer: utility
- Language: c
- Symbols:
  - `sign` (function, line 9) `static int sign(int v)`
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/file_picker.h`

## fuzz/fuzz_find_text.c
- Doc: libFuzzer harness for find_text (spec/find_text.md).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXP` (macro, line 9) `#define MAXP`
- Depends on: `include/find_text.h`

## fuzz/fuzz_fmp4.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 18) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `QUOTA` (macro, line 16) `#define QUOTA`
- Depends on: `include/fmp4.h`, `include/mse_store.h`

## fuzz/fuzz_frame_broker.c
- Layer: utility
- Language: c
- Depends on: `include/frame_broker.h`

## fuzz/fuzz_frame_policy.c
- Doc: frame_policy: no crash; one more policy, header or ancestor never turns a refusal into a grant...
- Layer: business_logic
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/frame_policy.h`

## fuzz/fuzz_freebug.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 37) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/freebug.h`

## fuzz/fuzz_gl_wire.c
- Doc: fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `byte` (function, line 3) `* input byte for byte (nothing the decoder accepted is lost or invented);`
- Depends on: `include/gl_wire.h`

## fuzz/fuzz_gpu_exec.c
- Doc: fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams
- Layer: utility
- Language: c
- Symbols:
  - `add` (function, line 17) `static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t *a, uint16_t na,...`
  - `write_seed` (function, line 22) `static void write_seed(const char *dir, int feedback)`
  - `LLVMFuzzerInitialize` (function, line 86) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
  - `LLVMFuzzerTestOneInput` (function, line 95) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `A` (macro, line 36) `#define A(...)`
- Depends on: `include/gl_wire.h`, `include/gpu_proc.h`

## fuzz/fuzz_grid_minmax.c
- Doc: libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md).
- Layer: utility
- Language: c
- Symbols:
  - `rd_i32` (function, line 14) `static int rd_i32(const uint8_t **p, size_t *n)`
  - `LLVMFuzzerTestOneInput` (function, line 22) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `NMAX` (macro, line 12) `#define NMAX`
- Depends on: `include/flex_layout.h`

## fuzz/fuzz_grid_names.c
- Doc: libFuzzer harness for grid line names (spec/grid_areas.md section 7): track list, areas template
- Layer: utility
- Language: c
- Symbols:
  - `cut` (function, line 11) `static const char *cut(const uint8_t **p, size_t *n, char *buf, size_t cap)`
  - `LLVMFuzzerTestOneInput` (function, line 19) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/flex_layout.h`

## fuzz/fuzz_grid_tracks.c
- Doc: libFuzzer harness for gtk_columns (spec/grid_tracks.md).
- Layer: utility
- Language: c
- Symbols:
  - `rd` (struct, line 12)
  - `u16` (function, line 14) `static unsigned u16(rd *r)`
  - `track_code` (function, line 22) `static int track_code(rd *r)`
  - `min_code` (function, line 35) `static int min_code(rd *r)`
  - `LLVMFuzzerTestOneInput` (function, line 47) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `NMAX` (macro, line 10) `#define NMAX`
- Depends on: `include/css.h`, `include/grid_tracks.h`

## fuzz/fuzz_group_index.c
- Doc: libFuzzer harness for group_index (spec/group_index.md): random keys (including out-of-range...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 9) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/group_index.h`


Next: [KB_fuzz_p2.md](KB_fuzz_p2.md)
