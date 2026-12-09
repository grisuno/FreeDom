# Subsystem: fuzz (page 1 of 2)
Pages: [KB_fuzz.md](KB_fuzz.md), [KB_fuzz_p2.md](KB_fuzz_p2.md)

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
  - `LLVMFuzzerTestOneInput` (function, line 16) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `order` (function, line 11) `* order (spec/compositor.md "Anidado"): the output is a permutation of the positioned * boxes, and a non-negative...`
  - `FB_MAX` (macro, line 8) `#define FB_MAX`
- Depends on: `include/box_tree.h`, `include/page_view.h`

## fuzz/fuzz_browser.c
- Doc: pos: define SNAP_MAX 512
- Layer: utility
- Language: c
- Symbols:
  - `snap` (struct, line 19)
  - `pos` (type_alias, line 18) `typedef struct snap { size_t n, pos;`
  - `snap_free` (function, line 25) `static void snap_free(snap *s)`
  - `snap_take` (function, line 30) `static void snap_take(snap *s, const browser_state *bs)`
  - `snap_check` (function, line 41) `static void snap_check(const snap *s, const browser_state *bs)`
  - `invariants` (function, line 48) `static void invariants(const browser_state *bs)`
  - `LLVMFuzzerTestOneInput` (function, line 53) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## fuzz/fuzz_chrome_layout.c
- Doc: libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page
- Layer: presentation
- Language: c
- Symbols:
  - `take_double` (function, line 15) `static double take_double(const uint8_t **p, size_t *n)`
  - `check_rect` (function, line 25) `static void check_rect(chl_rect r)`
  - `LLVMFuzzerTestOneInput` (function, line 30) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/chrome_layout.h`

## fuzz/fuzz_css.c
- Doc: fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed <html...
- Layer: utility
- Language: c
- Symbols:
  - `fuzz_root_match` (function, line 80) `static int fuzz_root_match(void *ctx, const css_sel *sel)`
  - `LLVMFuzzerTestOneInput` (function, line 94) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## fuzz/fuzz_data_url.c
- Layer: data_access
- Language: c
- Symbols:
  - `worker` (function, line 6) `* confined tab worker (OP_DECODE_IMAGE_B64) on bytes the parent only sliced, never
 * interpreted...`
- Depends on: `include/data_url.h`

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
  - `ensure_built` (function, line 41) `static void ensure_built(void)`
  - `LLVMFuzzerTestOneInput` (function, line 48) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/dom.h`, `include/html_parse.h`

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

## fuzz/fuzz_fb_cmdline.c
- Doc: LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 5) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/fb_cmdline.h`

## fuzz/fuzz_find_text.c
- Doc: libFuzzer harness for find_text (spec/find_text.md).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXP` (macro, line 9) `#define MAXP`
- Depends on: `include/find_text.h`

## fuzz/fuzz_frame_broker.c
- Layer: utility
- Language: c
- Depends on: `include/frame_broker.h`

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
  - `write_seed` (function, line 22) `static void write_seed(const char *dir)`
  - `LLVMFuzzerInitialize` (function, line 66) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
  - `LLVMFuzzerTestOneInput` (function, line 75) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## fuzz/fuzz_group_index.c
- Doc: libFuzzer harness for group_index (spec/group_index.md): random keys (including out-of-range...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 9) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/group_index.h`

## fuzz/fuzz_hls.c
- Doc: libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 13) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/hls.h`, `include/request_policy.h`

## fuzz/fuzz_html_parse.c
- Layer: utility
- Language: c
- Depends on: `include/css_import.h`, `include/html_parse.h`

## fuzz/fuzz_identity.c
- Doc: libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md):
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 13) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/hostedit.h`, `include/identity.h`

## fuzz/fuzz_image_decode.c
- Doc: poke_and_free: Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent...
- Layer: utility
- Language: c
- Symbols:
  - `poke_and_free` (function, line 22) `static void poke_and_free(img_pixels *px)`
  - `LLVMFuzzerTestOneInput` (function, line 33) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/image_decode.h`, `include/svg_raster.h`

## fuzz/fuzz_img_memo.c
- Layer: utility
- Language: c
- Symbols:
  - `fr` (function, line 12) `static void fr(void *v)`
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/img_memo.h`

## fuzz/fuzz_import_map.c
- Layer: utility
- Language: c
- Symbols:
  - `fres` (function, line 17) `static int fres(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `LLVMFuzzerTestOneInput` (function, line 24) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/import_map.h`

## fuzz/fuzz_input_queue.c
- Layer: infrastructure
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/input_queue.h`

## fuzz/fuzz_js_dom.c
- Layer: utility
- Language: c
- Symbols:
  - `fz_dom_parent` (function, line 34) `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)`
  - `LLVMFuzzerTestOneInput` (function, line 41) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `FUZZ_JSDOM_MAX_NODES` (macro, line 39) `#define FUZZ_JSDOM_MAX_NODES`
- Depends on: `include/dom.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_geom.h`, `include/js_native.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/url.h`, `include/web_storage.h`

## fuzz/fuzz_js_geom.c
- Doc: fz_parent_of: trigger UB, and a decoded table must re-encode to a table that decodes again.
- Layer: utility
- Language: c
- Symbols:
  - `fz_parent` (struct, line 17)
  - `fz_parent_of` (function, line 20) `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)`
  - `LLVMFuzzerTestOneInput` (function, line 27) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/js_geom.h`

## fuzz/fuzz_js_sandbox.c
- Doc: fz_mod: Module host for the fuzzer: every "./" specifier resolves, and "./self.js" loads the...
- Layer: utility
- Language: c
- Symbols:
  - `fz_mod` (struct, line 22)
  - `fz_resolve` (function, line 24) `static int fz_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz)`
  - `fz_fetch` (function, line 34) `static char *fz_fetch(void *host, const char *url, size_t *len)`
  - `LLVMFuzzerTestOneInput` (function, line 49) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `js_sandbox` (function, line 2) `* libFuzzer harness for js_sandbox (Hito 3). * * Goal: arbitrary bytes treated as untrusted script through the full...`
- Depends on: `include/js_sandbox.h`

## fuzz/fuzz_link_preview.c
- Doc: Fuzzer for link_preview (spec/link_preview.md): input = base NUL href.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/link_nav.h`, `include/link_preview.h`

## fuzz/fuzz_mask_cache.c
- Doc: libFuzzer harness for mask_cache (spec/mask_cache.md).
- Layer: infrastructure
- Language: c
- Symbols:
  - `key_for` (function, line 15) `static mkc_key key_for(unsigned id, int w, int h)`
  - `LLVMFuzzerTestOneInput` (function, line 21) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `KEYS` (macro, line 13) `#define KEYS`
- Depends on: `include/mask_cache.h`

## fuzz/fuzz_media_frames.c
- Layer: utility
- Language: c
- Symbols:
  - `src` (struct, line 12)
  - `sink` (struct, line 20)
  - `rd` (function, line 13) `static int rd(void *c, void *buf, size_t n)`
  - `wr` (function, line 21) `static int wr(void *c, void *buf, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 34) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/media_frames.h`

## fuzz/fuzz_media_probe.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/media_probe.h`

## fuzz/fuzz_msg_port.c
- Doc: fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse.
- Layer: utility
- Language: c
- Symbols:
  - `mch` (struct, line 9)
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/msg_port.h`

## fuzz/fuzz_nav_token.c
- Doc: libFuzzer harness for nav_token (spec/nav_token.md): a byte program of new / ref
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 13) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `POOL` (macro, line 11) `#define POOL`
- Depends on: `include/nav_token.h`

## fuzz/fuzz_net_guard.c
- Doc: libFuzzer harness for net_guard (spec/net_guard.md): hostile host and address text.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 15) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `private` (function, line 3) `* for text the binary classifier would call private (the two cannot disagree);`
- Depends on: `include/net_guard.h`

## fuzz/fuzz_page_view.c
- Layer: presentation
- Language: c
- Depends on: `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/sheet_cache.h`

## fuzz/fuzz_pdf_export.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 30) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/pdf_export.h`

## fuzz/fuzz_popup_link.c
- Doc: fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md).
- Layer: utility
- Language: c
- Symbols:
  - `mlink` (struct, line 10)
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/frame_broker.h`, `include/popup_link.h`

## fuzz/fuzz_prefetch.c
- Doc: libFuzzer harness for the prefetch lookahead scanner (Hito 29).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/prefetch.h`

## fuzz/fuzz_prefs.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 21) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/prefs.h`

## fuzz/fuzz_request_headers.c
- Layer: utility
- Language: c
- Depends on: `include/request_policy.h`

## fuzz/fuzz_scroll_req.c
- Doc: fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/scroll_req.h`

## fuzz/fuzz_settings_page.c
- Doc: libFuzzer harness for settings_page + about_page (spec/settings_page.md,
- Layer: presentation
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 18) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/about_page.h`, `include/settings_page.h`

## fuzz/fuzz_site_panel.c
- Doc: libFuzzer harness for site_panel (spec/site_panel.md): a hostile URL and KE-group text
- Layer: utility
- Language: c
- Symbols:
  - `take_double` (function, line 14) `static double take_double(const uint8_t **p, size_t *n)`
  - `check_text` (function, line 20) `static void check_text(const char *s, size_t cap)`
  - `check_rect` (function, line 28) `static void check_rect(chl_rect r)`
  - `LLVMFuzzerTestOneInput` (function, line 33) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

## fuzz/fuzz_smooth_scroll.c
- Doc: libFuzzer harness for smooth_scroll (spec/smooth_scroll.md): drives random sequences of
- Layer: utility
- Language: c
- Symbols:
  - `take` (function, line 11) `static double take(const uint8_t **d, size_t *n)`
  - `LLVMFuzzerTestOneInput` (function, line 18) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/smooth_scroll.h`

## fuzz/fuzz_svg_render.c
- Layer: presentation
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 24) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/svg_render.h`

## fuzz/fuzz_table_layout.c
- Doc: libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md).
- Layer: presentation
- Language: c
- Symbols:
  - `attr_src` (struct, line 15)
  - `attr_get` (function, line 17) `static const char *attr_get(void *ctx, const char *name, size_t *len)`
  - `LLVMFuzzerTestOneInput` (function, line 24) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/pres_hints.h`, `include/table_layout.h`

## fuzz/fuzz_text_case.c
- Doc: libFuzzer harness for text_case (spec/text_case.md): case mapping and the
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 13) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/css.h`, `include/text_case.h`

## fuzz/fuzz_text_shape.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 25) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `glyph` (function, line 54) `* one lacks a glyph (spec/text_shape.md 8);`
  - `ASCII` (function, line 56) `* printable ASCII (one run, the requested face) the two must agree. */ double m = tsh_measure(&f, px, text, len);`
  - `FZ_CAP` (macro, line 23) `#define FZ_CAP`
- Depends on: `include/text_shape.h`


Next: [KB_fuzz_p2.md](KB_fuzz_p2.md)
