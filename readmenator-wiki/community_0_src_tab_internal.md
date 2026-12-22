# src: tab_internal

*Community 0 | 117 files | cohesion 0.72*

## Definition

This community groups 117 file(s) rooted at `src` with dominant language c (cohesion 0.72). Central symbols: `ANC_MAX_FRAGMENT`, `ANC_MAX_HANDLES`, `AbortController`, `BOX`, `CCM_NPROPS`, `CCM_VALUE_MAX`, `CHANGE`, `CHECK`. Core file: `tests/test_js_dom.c` (339 symbols). Documented purpose: Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a.

## Files

### `src` (51 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anchor.c` | c | utility | 11 | yes |
| `src/css_computed.c` | c | utility | 54 | no |
| `src/freebug.c` | c | utility | 9 | no |
| `src/hit_stack.c` | c | utility | 11 | no |
| `src/html_parse.c` | c | utility | 31 | no |

### `include` (38 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anchor.h` | h | utility | 9 | no |
| `include/css_computed.h` | h | utility | 7 | no |
| `include/dom.h` | h | utility | 43 | no |
| `include/freebug.h` | h | utility | 18 | no |
| `include/hit_stack.h` | h | utility | 6 | no |

### `tests` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_anchor.c` | c | testing | 16 | yes |
| `tests/test_css_computed.c` | c | testing | 10 | no |
| `tests/test_dom.c` | c | testing | 49 | no |
| `tests/test_freebug.c` | c | testing | 13 | no |
| `tests/test_hit_stack.c` | c | testing | 9 | yes |

### `fuzz` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_anchor.c` | c | utility | 3 | yes |
| `fuzz/fuzz_dom.c` | c | utility | 2 | no |
| `fuzz/fuzz_freebug.c` | c | utility | 1 | no |
| `fuzz/fuzz_hit_stack.c` | c | utility | 2 | no |
| `fuzz/fuzz_js_dom.c` | c | utility | 3 | no |

*... and 97 more files in this community.*


## Key Symbols

- `check_decode` (function, `fuzz/fuzz_anchor.c:15`) `static void check_decode(const char *frag)`
- `check_location` (function, `fuzz/fuzz_anchor.c:23`) `static void check_location(const char *frag)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_anchor.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `ensure_built` (function, `fuzz/fuzz_dom.c:41`) `static void ensure_built(void)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dom.c:48`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_freebug.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXE` (macro, `fuzz/fuzz_hit_stack.c:12`) `#define MAXE`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hit_stack.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `fz_dom_parent` (function, `fuzz/fuzz_js_dom.c:34`) `static dom_node_id fz_dom_parent(void *ctx, dom_node_id n)`
- `FUZZ_JSDOM_MAX_NODES` (macro, `fuzz/fuzz_js_dom.c:39`) `#define FUZZ_JSDOM_MAX_NODES`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_dom.c:41`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `fz_parent` (struct, `fuzz/fuzz_js_geom.c:17`)
- `fz_parent_of` (function, `fuzz/fuzz_js_geom.c:20`) `static dom_node_id fz_parent_of(void *ctx, dom_node_id n)` - trigger UB, and a decoded table must re-encode to a table that decodes again.  Build & run: make fuz
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_geom.c:27`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `js_sandbox` (function, `fuzz/fuzz_js_sandbox.c:2`) `* libFuzzer harness for js_sandbox (Hito 3). * * Goal: arbitrary bytes treated a`
- `fz_mod` (struct, `fuzz/fuzz_js_sandbox.c:22`) - Module host for the fuzzer: every "./" specifier resolves, and "./self.js" loads the input itself (s
- `fz_resolve` (function, `fuzz/fuzz_js_sandbox.c:24`) `static int fz_resolve(void *host, const char *base, const char *spec, char *out,`
- `fz_fetch` (function, `fuzz/fuzz_js_sandbox.c:34`) `static char *fz_fetch(void *host, const char *url, size_t *len)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_js_sandbox.c:49`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `src` (struct, `fuzz/fuzz_media_frames.c:12`)
- `rd` (function, `fuzz/fuzz_media_frames.c:13`) `static int rd(void *c, void *buf, size_t n)`
- `sink` (struct, `fuzz/fuzz_media_frames.c:20`)
- `wr` (function, `fuzz/fuzz_media_frames.c:21`) `static int wr(void *c, void *buf, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_media_frames.c:34`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `stable` (function, `fuzz/fuzz_url_whatwg.c:9`) `static void stable(const uw_url *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url_whatwg.c:21`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_ANCHOR_H` (macro, `include/anchor.h:2`) `#define FREEDOM_ANCHOR_H`
- `ANC_MAX_FRAGMENT` (macro, `include/anchor.h:23`) `#define ANC_MAX_FRAGMENT`
- `ANC_MAX_HANDLES` (macro, `include/anchor.h:24`) `#define ANC_MAX_HANDLES`
- `anc_kind` (enum, `include/anchor.h:26`)

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 272
- Cross-boundary resolved imports (EXTRACTED): 107

## Connections

- [EXTRACTED] depends_on community 3 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom_debug.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 11 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_html_parse.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 7 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_page_view.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 9 <-> 0 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.

## Risks

- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/freebug.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [cycle] `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`

## Open Questions

- Why do 91 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom.c`)? What purpose do they serve?
- Can the cycle `include/js_dom.h` -> `include/js_location.h` be broken with an interface?
- What would break if the most connected file in src: tab_internal changed?
- Should src: tab_internal be split, given cohesion 0.72?

## Sources

- `fuzz/fuzz_anchor.c`
- `fuzz/fuzz_dom.c`
- `fuzz/fuzz_freebug.c`
- `fuzz/fuzz_hit_stack.c`
- `fuzz/fuzz_js_dom.c`
- `fuzz/fuzz_js_geom.c`
- `fuzz/fuzz_js_sandbox.c`
- `fuzz/fuzz_media_frames.c`
- `fuzz/fuzz_url_whatwg.c`
- `fuzz/fuzz_web_storage.c`
- `include/anchor.h`
- `include/css_computed.h`
- `include/dom.h`
- `include/freebug.h`
- `include/hit_stack.h`
- `include/html_parse.h`
- `include/js_adopt.h`
- `include/js_canvas.h`
- `include/js_clipboard.h`
- `include/js_collection.h`
- *... and 97 more*
