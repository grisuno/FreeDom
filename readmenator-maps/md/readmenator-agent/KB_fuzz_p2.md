# Subsystem: fuzz (page 2 of 3)
Previous: [KB_fuzz.md](KB_fuzz.md)

## fuzz/fuzz_hit_stack.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
  - `MAXE` (macro, line 12) `#define MAXE`
- Depends on: `include/hit_stack.h`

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
- Depends on: `fuzz/lexbor_quarantine.h`, `include/css_import.h`, `include/html_parse.h`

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

## fuzz/fuzz_inner_scroll.c
- Doc: libFuzzer harness for inner_scroll (spec/inner_scroll.md): arbitrary doubles, contract checked...
- Layer: utility
- Language: c
- Symbols:
  - `take` (function, line 10) `static double take(const uint8_t **d, size_t *n)`
  - `LLVMFuzzerTestOneInput` (function, line 17) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/inner_scroll.h`

## fuzz/fuzz_input_queue.c
- Layer: infrastructure
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/input_queue.h`

## fuzz/fuzz_js_dom.c
- Doc: run: if (f == NULL) return; (void)fwrite(P.trail, 1, P.trail_len, f); (void)fclose(f); } static...
- Layer: utility
- Language: c
- Symbols:
  - `fz_dom_parent` (function, line 85) `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)`
  - `page_drop` (function, line 89) `static void page_drop(void)`
  - `page_open` (function, line 100) `static int page_open(void)`
  - `trail_save` (function, line 148) `static void trail_save(const char *report)`
  - `trail_add` (function, line 156) `static void trail_add(const uint8_t *data, size_t size)`
  - `run` (function, line 165) `static int run(const uint8_t *data, size_t size)`
  - `one` (function, line 228) `static void one(const uint8_t *data, size_t size)`
  - `replay` (function, line 235) `static void replay(const char *path)`
  - `LLVMFuzzerInitialize` (function, line 253) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
  - `LLVMFuzzerTestOneInput` (function, line 263) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `PAGE_INPUTS` (macro, line 45) `#define PAGE_INPUTS`
  - `PAGE_MAX_NODES` (macro, line 46) `#define PAGE_MAX_NODES`
  - `TRAIL_MAX` (macro, line 47) `#define TRAIL_MAX`
  - `TRAIL_FILE` (macro, line 48) `#define TRAIL_FILE`
- Depends on: `fuzz/lexbor_quarantine.h`, `include/dom.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_geom.h`, `include/js_native.h`, `include/js_sandbox.h`, `include/js_trusted.h`, `include/url.h`, `include/web_storage.h`

## fuzz/fuzz_js_geom.c
- Doc: fz_parent_of: trigger UB, and a decoded table must re-encode to a table that decodes again.
- Layer: utility
- Language: c
- Symbols:
  - `fz_parent` (struct, line 17)
  - `fz_parent_of` (function, line 20) `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)`
  - `LLVMFuzzerTestOneInput` (function, line 27) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `jg_move` (function, line 45) `jg_move(&t, size % 3u, (const double[6])`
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

## fuzz/fuzz_json_lite.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/json_lite.h`

## fuzz/fuzz_line_break.c
- Doc: the scanner ends, only moves forward, cuts on code point starts, and the two derived calls agree...
- Layer: utility
- Language: c
- Depends on: `include/line_break.h`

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

## fuzz/fuzz_media_convert.c
- Doc: fuzz_media_convert -- one converter across frames of hostile geometry and pixel format
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 16) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
  - `FMZ_CANARY` (macro, line 10) `#define FMZ_CANARY`
  - `FMZ_MAX` (macro, line 11) `#define FMZ_MAX`
- Depends on: `include/media_convert.h`

## fuzz/fuzz_media_frames.c
- Layer: utility
- Language: c
- Symbols:
  - `src` (struct, line 13)
  - `sink` (struct, line 21)
  - `rd` (function, line 14) `static int rd(void *c, void *buf, size_t n)`
  - `wr` (function, line 22) `static int wr(void *c, void *buf, size_t n)`
  - `sound` (function, line 35) `static void sound(const uint8_t *data, size_t size)`
  - `LLVMFuzzerTestOneInput` (function, line 49) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/media_frames.h`, `include/media_pcm.h`

## fuzz/fuzz_media_probe.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/media_probe.h`

## fuzz/fuzz_motion.c
- Layer: utility
- Language: c
- Symbols:
  - `longhand` (function, line 19) `static void longhand(const char *txt, int list)`
  - `shorthand` (function, line 37) `static void shorthand(const char *txt, int tr)`
  - `on_ev` (function, line 49) `static void on_ev(void *user, int32_t node, int ev, int anim, uint32_t what, double after, double...`
  - `within` (function, line 55) `static int within(const cmo_ease *e)`
  - `bound` (function, line 59) `static void bound(const cmo_table *t, const mo_state *s, const cmo_node *n, int first)`
  - `take` (function, line 81) `static size_t take(const uint8_t **p, size_t *n, void *dst, size_t want)`
  - `ease_of` (function, line 89) `static cmo_ease ease_of(uint8_t b)`
  - `wire` (function, line 96) `static void wire(const uint8_t *p, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 156) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
  - `CHECK` (macro, line 17) `#define CHECK(c)`
- Depends on: `include/motion.h`

## fuzz/fuzz_mp4_remux.c
- Layer: utility
- Language: c
- Depends on: `include/fmp4.h`, `include/mp4_remux.h`

## fuzz/fuzz_mse_wire.c
- Layer: utility
- Language: c
- Symbols:
  - `io` (struct, line 14)
  - `rd` (function, line 16) `static int rd(void *c, void *b, size_t n)`
  - `wr` (function, line 23) `static int wr(void *c, void *b, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 31) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/mse_wire.h`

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
- Depends on: `fuzz/lexbor_quarantine.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/sheet_cache.h`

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

## fuzz/fuzz_req_meta.c
- Doc: Request metadata (spec/req_meta.md) over two hostile URLs.
- Layer: utility
- Language: c
- Symbols:
  - `check_value` (function, line 11) `static void check_value(const char *v)`
  - `LLVMFuzzerTestOneInput` (function, line 20) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/csp_request.h`, `include/req_meta.h`

## fuzz/fuzz_request_headers.c
- Layer: utility
- Language: c
- Depends on: `include/request_policy.h`

## fuzz/fuzz_resource_gate.c
- Doc: resource_gate: no crash; without the two headers everything is admitted; the user is never...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `_GNU_SOURCE` (macro, line 2) `#define _GNU_SOURCE`
- Depends on: `include/cookie.h`, `include/resource_gate.h`

## fuzz/fuzz_scroll_req.c
- Doc: fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/scroll_req.h`

## fuzz/fuzz_sel_syntax.c
- Doc: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/sel_syntax.h`

## fuzz/fuzz_select_menu.c
- Doc: libFuzzer harness for select_menu (spec/select_menu.md): a hostile options string (as a confined
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/select_menu.h`

## fuzz/fuzz_settings_page.c
- Doc: libFuzzer harness for settings_page + about_page (spec/settings_page.md,
- Layer: presentation
- Language: c
- Symbols:
  - `measure` (function, line 17) `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
  - `check_wrap` (function, line 22) `static void check_wrap(const char *q, double w)`
  - `LLVMFuzzerTestOneInput` (function, line 31) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/about_page.h`, `include/settings_page.h`

## fuzz/fuzz_site_lists.c
- Doc: The sealed site lists (spec/site_lists.md): parsed whole or not at all, and byte-identical back.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 6) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`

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

## fuzz/fuzz_sri.c
- Doc: sri: no crash; a matching sha512 beside anything weaker admits, and a broken sha512 beside...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 9) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/sri.h`

## fuzz/fuzz_style_set.c
- Doc: libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md).
- Layer: utility
- Language: c
- Symbols:
  - `lower_ascii` (function, line 12) `static int lower_ascii(int c)`
  - `oracle_layer` (function, line 14) `static int oracle_layer(const char *s, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 25) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/style_set.h`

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

## fuzz/fuzz_text_codec.c
- Layer: utility
- Language: c
- Symbols:
  - `well_formed` (function, line 13) `static void well_formed(const uint8_t *p, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 28) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/text_codec.h`

## fuzz/fuzz_text_select.c
- Doc: libFuzzer harness for text_select (spec/text_select.md).
- Layer: utility
- Language: c
- Symbols:
  - `blank` (function, line 11) `static int blank(char c)`
  - `slow` (function, line 14) `static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o)`
  - `is_start` (function, line 33) `static int is_start(const txs_block *b, size_t off)`
  - `LLVMFuzzerTestOneInput` (function, line 37) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
  - `MAXB` (macro, line 8) `#define MAXB`
  - `CAP` (macro, line 9) `#define CAP`
- Depends on: `include/text_select.h`

## fuzz/fuzz_text_shape.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 25) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `glyph` (function, line 54) `* one lacks a glyph (spec/text_shape.md 8);`
  - `ASCII` (function, line 56) `* printable ASCII (one run, the requested face) the two must agree. */ double m = tsh_measure(&f, px, text, len);`
  - `FZ_CAP` (macro, line 23) `#define FZ_CAP`
- Depends on: `include/text_shape.h`

## fuzz/fuzz_textfield.c
- Doc: fuzz_textfield -- random edits against a plain model: the text of a field is what replacing the...
- Layer: utility
- Language: c
- Symbols:
  - `check` (function, line 14) `static void check(const tf_field *f)`
  - `LLVMFuzzerTestOneInput` (function, line 19) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MODEL_MAX` (macro, line 10) `#define MODEL_MAX`
- Depends on: `include/textfield.h`

## fuzz/fuzz_tls_impersonate.c
- Layer: utility
- Language: c
- Depends on: `include/tls_impersonate.h`

## fuzz/fuzz_url.c
- Layer: utility
- Language: c
- Symbols:
  - `check_split` (function, line 31) `static void check_split(const char *url)`
  - `LLVMFuzzerTestOneInput` (function, line 59) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/link_nav.h`, `include/url.h`

## fuzz/fuzz_url_clean.c
- Doc: url_clean: no crash; the result is shorter, stable, and has the same path and fragment.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 9) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/url_clean.h`

## fuzz/fuzz_url_whatwg.c
- Doc: Hostile URLs and setter values.
- Layer: utility
- Language: c
- Symbols:
  - `stable` (function, line 9) `static void stable(const uw_url *u)`
  - `LLVMFuzzerTestOneInput` (function, line 21) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/url_whatwg.h`

## fuzz/fuzz_video_controls.c
- Layer: utility
- Language: c
- Symbols:
  - `take` (function, line 8) `static double take(const uint8_t **p, size_t *n)`
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/video_controls.h`

## fuzz/fuzz_view_wire.c
- Layer: presentation
- Language: c
- Symbols:
  - `file_of` (function, line 18) `static int file_of(void)`
  - `bytes_of` (function, line 24) `static uint8_t *bytes_of(int fd, size_t *n)`
  - `links_end` (function, line 33) `static void links_end(const pv_view *v)`
  - `LLVMFuzzerTestOneInput` (function, line 48) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `_GNU_SOURCE` (macro, line 6) `#define _GNU_SOURCE`
- Depends on: `include/box_tree.h`, `include/render_doc.h`, `include/view_check.h`, `src/tab_internal.h`

## fuzz/fuzz_wasm.c
- Doc: fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/freedom_config.h`, `include/wamr_glue.h`


Next: [KB_fuzz_p3.md](KB_fuzz_p3.md)
