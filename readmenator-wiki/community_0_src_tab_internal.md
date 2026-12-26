# src: tab_internal

*Community 0 | 139 files | cohesion 0.71*

## Definition

This community groups 139 file(s) rooted at `src` with dominant language c (cohesion 0.71). Central symbols: `ANC_MAX_FRAGMENT`, `ANC_MAX_HANDLES`, `AROUND`, `AbortController`, `BASE_SCAN_MAX`, `Blob`, `CB_DEPTH`, `CB_SIBLINGS`. Core file: `tests/test_js_dom.c` (364 symbols). Documented purpose: Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a.

## Files

### `src` (67 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anchor.c` | c | utility | 11 | yes |
| `src/freebug.c` | c | utility | 9 | no |
| `src/html_parse.c` | c | utility | 34 | no |
| `src/js_addons.c` | c | utility | 1 | no |
| `src/js_adopt.c` | c | utility | 2 | no |

### `include` (47 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anchor.h` | h | utility | 9 | no |
| `include/dom.h` | h | utility | 48 | no |
| `include/freebug.h` | h | utility | 18 | no |
| `include/html_parse.h` | h | utility | 27 | no |
| `include/js_addons.h` | h | utility | 2 | yes |

### `tests` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_anchor.c` | c | testing | 16 | yes |
| `tests/test_dom.c` | c | testing | 50 | no |
| `tests/test_freebug.c` | c | testing | 13 | no |
| `tests/test_html_parse.c` | c | testing | 26 | no |
| `tests/test_js_debug.c` | c | testing | 16 | yes |

### `fuzz` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_anchor.c` | c | utility | 3 | yes |
| `fuzz/fuzz_dom.c` | c | utility | 2 | no |
| `fuzz/fuzz_freebug.c` | c | utility | 1 | no |
| `fuzz/fuzz_js_dom.c` | c | utility | 14 | no |
| `fuzz/fuzz_js_geom.c` | c | utility | 4 | no |

*... and 119 more files in this community.*


## Key Symbols

- `check_decode` (function, `fuzz/fuzz_anchor.c:15`) `static void check_decode(const char *frag)`
- `check_location` (function, `fuzz/fuzz_anchor.c:23`) `static void check_location(const char *frag)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_anchor.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `ensure_built` (function, `fuzz/fuzz_dom.c:42`) `static void ensure_built(void)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dom.c:49`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_freebug.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `PAGE_INPUTS` (macro, `fuzz/fuzz_js_dom.c:45`) `#define PAGE_INPUTS`
- `PAGE_MAX_NODES` (macro, `fuzz/fuzz_js_dom.c:46`) `#define PAGE_MAX_NODES`
- `TRAIL_MAX` (macro, `fuzz/fuzz_js_dom.c:47`) `#define TRAIL_MAX`
- `TRAIL_FILE` (macro, `fuzz/fuzz_js_dom.c:48`) `#define TRAIL_FILE`
- `fz_dom_parent` (function, `fuzz/fuzz_js_dom.c:85`) `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)`
- `page_drop` (function, `fuzz/fuzz_js_dom.c:89`) `static void page_drop(void)`
- `page_open` (function, `fuzz/fuzz_js_dom.c:100`) `static int page_open(void)`
- `trail_save` (function, `fuzz/fuzz_js_dom.c:148`) `static void trail_save(const char *report)`
- `trail_add` (function, `fuzz/fuzz_js_dom.c:156`) `static void trail_add(const uint8_t *data, size_t size)`
- `run` (function, `fuzz/fuzz_js_dom.c:165`) `static int run(const uint8_t *data, size_t size)` - if (f == NULL) return; (void)fwrite(P.trail, 1, P.trail_len, f); (void)fclose(f); } static void trai
- `one` (function, `fuzz/fuzz_js_dom.c:228`) `static void one(const uint8_t *data, size_t size)`
- `replay` (function, `fuzz/fuzz_js_dom.c:235`) `static void replay(const char *path)`
- `LLVMFuzzerInitialize` (function, `fuzz/fuzz_js_dom.c:253`) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_dom.c:263`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `fz_parent` (struct, `fuzz/fuzz_js_geom.c:17`)
- `fz_parent_of` (function, `fuzz/fuzz_js_geom.c:20`) `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)` - trigger UB, and a decoded table must re-encode to a table that decodes again.  Build & run: make fuz
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_geom.c:27`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `jg_move` (function, `fuzz/fuzz_js_geom.c:45`) `jg_move(&t, size % 3u, (const double[6])`
- `js_sandbox` (function, `fuzz/fuzz_js_sandbox.c:2`) `* libFuzzer harness for js_sandbox (Hito 3). * * Goal: arbitrary bytes treated a`
- `fz_mod` (struct, `fuzz/fuzz_js_sandbox.c:22`) - Module host for the fuzzer: every "./" specifier resolves, and "./self.js" loads the input itself (s
- `fz_resolve` (function, `fuzz/fuzz_js_sandbox.c:24`) `static int fz_resolve(void *host, const char *base, const char *spec, char *out,`
- `fz_fetch` (function, `fuzz/fuzz_js_sandbox.c:34`) `static char *fz_fetch(void *host, const char *url, size_t *len)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_sandbox.c:49`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `stable` (function, `fuzz/fuzz_url_whatwg.c:9`) `static void stable(const uw_url *u)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 325
- Cross-boundary resolved imports (EXTRACTED): 135

## Connections

- [EXTRACTED] depends_on community 0 <-> 2 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom.c imports fuzz/lexbor_quarantine.h.
- [EXTRACTED] depends_on community 12 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.

## Risks

- [taint medium] `include/tab.h` -> `include/web_storage.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [cycle] `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`

## Open Questions

- Why do 108 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom.c`)? What purpose do they serve?
- Can the cycle `include/js_dom.h` -> `include/js_location.h` be broken with an interface?
- What would break if the most connected file in src: tab_internal changed?
- Should src: tab_internal be split, given cohesion 0.71?

## Sources

- `fuzz/fuzz_anchor.c`
- `fuzz/fuzz_dom.c`
- `fuzz/fuzz_freebug.c`
- `fuzz/fuzz_js_dom.c`
- `fuzz/fuzz_js_geom.c`
- `fuzz/fuzz_js_sandbox.c`
- `fuzz/fuzz_url_whatwg.c`
- `fuzz/fuzz_wasm.c`
- `fuzz/fuzz_web_storage.c`
- `include/anchor.h`
- `include/dom.h`
- `include/freebug.h`
- `include/html_parse.h`
- `include/js_addons.h`
- `include/js_adopt.h`
- `include/js_blob.h`
- `include/js_clipboard.h`
- `include/js_collection.h`
- `include/js_console.h`
- `include/js_cookie.h`
- *... and 119 more*
