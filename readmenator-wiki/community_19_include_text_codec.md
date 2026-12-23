# include: text_codec

*Community 19 | 4 files | cohesion 0.75*

## Definition

This community groups 4 file(s) rooted at `include` with dominant language c (cohesion 0.75). Central symbols: `FREEDOM_TEXT_CODEC_H`, `LLVMFuzzerTestOneInput`, `R`, `ignore_bom`, `is_space`, `label_row`, `main`, `one`. Core file: `src/text_codec.c` (11 symbols). Documented purpose: text_codec -- Encoding Standard decoders (spec/text_codec.md)..

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_text_codec.c` | c | utility | 2 | no |
| `include/text_codec.h` | h | utility | 7 | no |
| `src/text_codec.c` | c | utility | 11 | yes |
| `tests/test_text_codec.c` | c | testing | 7 | yes |

## Key Symbols

- `well_formed` (function, `fuzz/fuzz_text_codec.c:13`) `static void well_formed(const uint8_t *p, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_codec.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_TEXT_CODEC_H` (macro, `include/text_codec.h:6`) `#define FREEDOM_TEXT_CODEC_H`
- `tcd_encoding` (enum, `include/text_codec.h:15`)
- `tcd_status` (enum, `include/text_codec.h:16`)
- `tcd_state` (struct, `include/text_codec.h:19`) - #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure
- `ignore_bom` (type_alias, `include/text_codec.h:19`) `typedef struct tcd_state { uint8_t enc, fatal, ignore_bom;` - #ifndef FREEDOM_TEXT_CODEC_H #define FREEDOM_TEXT_CODEC_H #ifdef __cplusplus #error "Freedom is pure
- `tcd_name` (function, `include/text_codec.h:29`) `const char *tcd_name(tcd_encoding e);` - typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE, TCD_UTF16BE, TCD_WINDOWS_1252 } tcd
- `tcd_scrub` (function, `include/text_codec.h:36`) `void tcd_scrub(char *utf8, size_t n);` - Decodes n more bytes to well-formed UTF-8 (NUL-terminated, the caller frees). stream = 0 ends the *
- `label_row` (struct, `src/text_codec.c:7`)
- `is_space` (function, `src/text_codec.c:29`) `static int is_space(char c)`
- `tcd_label` (function, `src/text_codec.c:31`) `tcd_encoding tcd_label(const char *s, size_t n)`
- `tcd_name` (function, `src/text_codec.c:44`) `const char *tcd_name(tcd_encoding e)`
- `put_cp` (function, `src/text_codec.c:49`) `static size_t put_cp(char *o, uint32_t c)`
- `utf8_at` (function, `src/text_codec.c:62`) `static int utf8_at(const uint8_t *p, size_t n, size_t *len)` - static size_t put_cp(char *o, uint32_t c) { if (c < 0x80) { o[0] = (char)c; return 1; } if (c < 0x80
- `unit_at` (function, `src/text_codec.c:77`) `static uint32_t unit_at(const uint8_t *p, int be)`
- `utf16_at` (function, `src/text_codec.c:80`) `static int utf16_at(const uint8_t *p, size_t n, int be, size_t *len, uint32_t *c` - if (need == 9) return 0; if (c == 0xE0) lo = 0xA0; else if (c == 0xED) hi = 0x9F; else if (c == 0xF0
- `restart` (function, `src/text_codec.c:95`) `static void restart(tcd_state *st)`
- `tcd_decode` (function, `src/text_codec.c:97`) `tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, ch`
- `tcd_scrub` (function, `src/text_codec.c:167`) `void tcd_scrub(char *s, size_t n)`
- `one` (function, `tests/test_text_codec.c:12`) `static void one(tcd_encoding e, int bom, const char *in, size_t n, const char *w`
- `R` (macro, `tests/test_text_codec.c:35`) `#define R`
- `test_utf8` (function, `tests/test_text_codec.c:37`) `static void test_utf8(void **state)`
- `test_others` (function, `tests/test_text_codec.c:50`) `static void test_others(void **state)`
- `test_labels` (function, `tests/test_text_codec.c:58`) `static void test_labels(void **state)`
- `test_bounds` (function, `tests/test_text_codec.c:70`) `static void test_bounds(void **state)`
- `main` (function, `tests/test_text_codec.c:85`) `int main(void)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- [dataflow DEAD_STORE] `fuzz/fuzz_text_codec.c:30` `LLVMFuzzerTestOneInput` `enc`: `enc` assigned at line 30 but never read afterwards.

## Open Questions

- Why do 2 file(s) lack file-level docs (e.g. `fuzz/fuzz_text_codec.c`)? What purpose do they serve?
- What would break if the most connected file in include: text_codec changed?
- Should include: text_codec be split, given cohesion 0.75?

## Sources

- `fuzz/fuzz_text_codec.c`
- `include/text_codec.h`
- `src/text_codec.c`
- `tests/test_text_codec.c`
