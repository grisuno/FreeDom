# Subsystem: fuzz (page 3 of 3)
Previous: [KB_fuzz_p2.md](KB_fuzz_p2.md)

## fuzz/fuzz_web_audio.c
- Layer: utility
- Language: c
- Symbols:
  - `in` (struct, line 16)
  - `u8` (function, line 17) `static unsigned u8(in *s)`
  - `number` (function, line 18) `static double number(in *s)`
  - `at` (function, line 24) `static double at(in *s)`
  - `run` (function, line 26) `static uint64_t run(const uint8_t *d, size_t n)`
  - `LLVMFuzzerTestOneInput` (function, line 81) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `src/web_audio_internal.h`

## fuzz/fuzz_web_request.c
- Layer: utility
- Language: c
- Symbols:
  - `cut` (function, line 17) `static char *cut(const uint8_t **p, size_t *n, uint8_t sep)`
  - `LLVMFuzzerTestOneInput` (function, line 30) `int LLVMFuzzerTestOneInput(const uint8_t *p, size_t n)`
  - `CHECK` (macro, line 15) `#define CHECK(c)`
- Depends on: `include/json_lite.h`, `include/web_request.h`

## fuzz/fuzz_web_storage.c
- Layer: data_access
- Language: c
- Depends on: `include/web_storage.h`

## fuzz/fuzz_web_store.c
- Layer: data_access
- Language: c
- Symbols:
  - `check` (function, line 12) `static void check(const char *id, int ok)`
  - `LLVMFuzzerTestOneInput` (function, line 18) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- Depends on: `include/web_store.h`

## fuzz/fuzz_webcrypto.c
- Doc: webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to
- Layer: utility
- Language: c
- Symbols:
  - `check_keys` (function, line 15) `static void check_keys(const uint8_t *data, size_t size)`
  - `check_rsa` (function, line 43) `static void check_rsa(const uint8_t *data, size_t size)`
  - `check_ciphers` (function, line 55) `static void check_ciphers(const uint8_t *data, size_t size)`
  - `LLVMFuzzerTestOneInput` (function, line 88) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
  - `MAXN` (macro, line 13) `#define MAXN`
- Depends on: `include/webcrypto.h`, `include/webcrypto_rsa.h`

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
  - `LLVMFuzzerTestOneInput` (function, line 13) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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

## fuzz/lexbor_quarantine.h
- Layer: utility
- Language: h
- Symbols:
  - `__attribute__` (function, line 15) `__attribute__((visibility("default"))) void *lexbor_mraw_free(lexbor_mraw_t *mraw, void *data)`
  - `__attribute__` (function, line 21) `__attribute__((visibility("default"))) void *lexbor_dobject_free(lexbor_dobject_t *dobject, void ...`
  - `FREEDOM_FUZZ_LEXBOR_QUARANTINE_H` (macro, line 2) `#define FREEDOM_FUZZ_LEXBOR_QUARANTINE_H`
- Imported by: `fuzz/fuzz_dom.c`, `fuzz/fuzz_html_parse.c`, `fuzz/fuzz_js_dom.c`, `fuzz/fuzz_page_view.c`

