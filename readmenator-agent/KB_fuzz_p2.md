# Subsystem: fuzz (page 2 of 2)
Previous: [KB_fuzz.md](KB_fuzz.md)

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

