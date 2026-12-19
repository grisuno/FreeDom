# Subsystem: fuzz (page 2 of 2)
Previous: [KB_fuzz.md](KB_fuzz.md)

## fuzz/fuzz_req_meta.c
- Doc: Request metadata (spec/req_meta.md) over two hostile URLs.
- Layer: utility
- Language: c
- Symbols:
  - `check_value` (function, line 10) `static void check_value(const char *v)`
  - `LLVMFuzzerTestOneInput` (function, line 19) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/req_meta.h`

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

## fuzz/fuzz_sel_syntax.c
- Doc: sel_syntax (spec/sel_syntax.md) over hostile selector strings.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 10) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/sel_syntax.h`

## fuzz/fuzz_settings_page.c
- Doc: libFuzzer harness for settings_page + about_page (spec/settings_page.md,
- Layer: presentation
- Language: c
- Symbols:
  - `measure` (function, line 17) `static double measure(void *ctx, const char *s, size_t n, stp_font f)`
  - `check_wrap` (function, line 22) `static void check_wrap(const char *q, double w)`
  - `LLVMFuzzerTestOneInput` (function, line 31) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## fuzz/fuzz_text_shape.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 25) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `glyph` (function, line 54) `* one lacks a glyph (spec/text_shape.md 8);`
  - `ASCII` (function, line 56) `* printable ASCII (one run, the requested face) the two must agree. */ double m = tsh_measure(&f, px, text, len);`
  - `FZ_CAP` (macro, line 23) `#define FZ_CAP`
- Depends on: `include/text_shape.h`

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

## fuzz/fuzz_wasm.c
- Doc: fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export...
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 14) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- Depends on: `include/freedom_config.h`, `include/wamr_glue.h`

## fuzz/fuzz_web_storage.c
- Layer: data_access
- Language: c
- Depends on: `include/web_storage.h`

## fuzz/fuzz_webcrypto.c
- Doc: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
- Layer: utility
- Language: c
- Symbols:
  - `check_keys` (function, line 14) `static void check_keys(const uint8_t *data, size_t size)`
  - `check_ciphers` (function, line 41) `static void check_ciphers(const uint8_t *data, size_t size)`
  - `LLVMFuzzerTestOneInput` (function, line 74) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXN` (macro, line 12) `#define MAXN`
- Depends on: `include/webcrypto.h`

## fuzz/fuzz_webext.c
- Doc: ref_glob: 1 match pattern + URL (the fragment never changes the verdict), 2 glob vs a recursive...
- Layer: utility
- Language: c
- Symbols:
  - `ref_glob` (function, line 18) `static int ref_glob(const char *p, const char *s)`
  - `cstr` (function, line 32) `static char *cstr(const uint8_t *d, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 41) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/webext.h`

## fuzz/fuzz_webfont.c
- Doc: libFuzzer harness for the webfont lookahead scanner (spec/webfont.md).
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 11) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/webfont.h`

## fuzz/fuzz_webfont_register.c
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 26) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `FZ_GLYPHS` (macro, line 24) `#define FZ_GLYPHS`
- Depends on: `include/text_shape.h`, `include/webfont.h`

## fuzz/fuzz_wire_identity.c
- Doc: wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies.
- Layer: utility
- Language: c
- Symbols:
  - `LLVMFuzzerTestOneInput` (function, line 12) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXH` (macro, line 10) `#define MAXH`
- Depends on: `include/wire_identity.h`

## fuzz/fuzz_zip_read.c
- Layer: utility
- Language: c
- Depends on: `include/webext.h`, `include/zip_read.h`

