# src: tab_internal

*Community 1 | 96 files | cohesion 0.71*

## Definition

This community groups 96 file(s) rooted at `src` with dominant language c (cohesion 0.71). Central symbols: `ANC_MAX_FRAGMENT`, `ANC_MAX_HANDLES`, `AbortController`, `CCM_NPROPS`, `CCM_VALUE_MAX`, `CHANGE`, `CHECK`, `DOC`. Core file: `tests/test_js_dom.c` (316 symbols). Documented purpose: Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a.

## Files

### `src` (43 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anchor.c` | c | utility | 11 | yes |
| `src/css_computed.c` | c | utility | 46 | no |
| `src/html_parse.c` | c | utility | 31 | no |
| `src/js_css_props.inc` | inc | utility | 4 | yes |
| `src/js_cssom.c` | c | utility | 4 | no |

### `include` (30 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anchor.h` | h | utility | 9 | no |
| `include/css_computed.h` | h | utility | 7 | no |
| `include/dom.h` | h | utility | 35 | no |
| `include/html_parse.h` | h | utility | 26 | no |
| `include/js_canvas.h` | h | utility | 3 | no |

### `tests` (15 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_anchor.c` | c | testing | 16 | yes |
| `tests/test_css_computed.c` | c | testing | 9 | no |
| `tests/test_dom.c` | c | testing | 48 | no |
| `tests/test_html_parse.c` | c | testing | 26 | no |
| `tests/test_js_dom.c` | c | testing | 316 | no |

### `fuzz` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_anchor.c` | c | utility | 3 | yes |
| `fuzz/fuzz_dom.c` | c | utility | 2 | no |
| `fuzz/fuzz_js_dom.c` | c | utility | 3 | no |
| `fuzz/fuzz_js_geom.c` | c | utility | 3 | no |
| `fuzz/fuzz_js_sandbox.c` | c | utility | 5 | no |

*... and 76 more files in this community.*


## Key Symbols

- `check_decode` (function, `fuzz/fuzz_anchor.c:15`) `static void check_decode(const char *frag)`
- `check_location` (function, `fuzz/fuzz_anchor.c:23`) `static void check_location(const char *frag)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_anchor.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `ensure_built` (function, `fuzz/fuzz_dom.c:41`) `static void ensure_built(void)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dom.c:48`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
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
- `stable` (function, `fuzz/fuzz_url_whatwg.c:9`) `static void stable(const uw_url *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url_whatwg.c:21`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wasm.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n)`
- `FREEDOM_ANCHOR_H` (macro, `include/anchor.h:2`) `#define FREEDOM_ANCHOR_H`
- `ANC_MAX_FRAGMENT` (macro, `include/anchor.h:23`) `#define ANC_MAX_FRAGMENT`
- `ANC_MAX_HANDLES` (macro, `include/anchor.h:24`) `#define ANC_MAX_HANDLES`
- `anc_kind` (enum, `include/anchor.h:26`)
- `fit` (function, `include/anchor.h:35`) `* result does not fit (out is then "" when cap > 0). */ size_t anc_percent_decod`
- `anc_collect` (function, `include/anchor.h:50`) `size_t anc_collect(const dom_index *idx, dom_node_id target, dom_node_id *out, s` - Writes target and its element subtree in preorder (*nsub handles), then the elements that follow the
- `anc_target_top` (function, `include/anchor.h:57`) `int anc_target_top(const jg_table *g, const dom_node_id *h, size_t n, size_t nsu` - The document offset of the target from a FINISHED geometry table (jg_finish): the smallest y among t
- `anc_target_box` (function, `include/anchor.h:63`) `int anc_target_box(const jg_table *g, const dom_node_id *h, size_t n, size_t nsu` - As anc_target_top, plus the target's bottom: the largest y + h among the subtree's rects (= *top whe
- `anc_scroll_for` (function, `include/anchor.h:68`) `double anc_scroll_for(double top, double max_scroll);` - The scroll offset that puts top at the top of the viewport, clamped to * [0, max_scroll]. Non-finite
- `FREEDOM_CSS_COMPUTED_H` (macro, `include/css_computed.h:2`) `#define FREEDOM_CSS_COMPUTED_H`
- `CCM_VALUE_MAX` (macro, `include/css_computed.h:17`) `#define CCM_VALUE_MAX`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 226
- Cross-boundary resolved imports (EXTRACTED): 95

## Connections

- [EXTRACTED] depends_on community 2 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dom_debug.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 8 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_html_parse.c imports include/html_parse.h.
- [EXTRACTED] depends_on community 6 <-> 1 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_url.c imports include/url.h.
- [EXTRACTED] depends_on community 0 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/anchor.h.
- [EXTRACTED] depends_on community 9 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/freedom_view.c imports include/html_parse.h.

## Risks

- [taint medium] `include/tab.h` -> `include/js_geom.h` via `input` (1 hops)
- [taint medium] `include/tab.h` -> `include/dom.h` via `input` (2 hops)
- [taint medium] `include/tab.h` -> `include/html_parse.h` via `input` (2 hops)
- [cycle] `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`

## Open Questions

- Why do 73 file(s) lack file-level docs (e.g. `fuzz/fuzz_dom.c`)? What purpose do they serve?
- Can the cycle `include/js_dom.h` -> `include/js_location.h` be broken with an interface?
- What would break if the most connected file in src: tab_internal changed?
- Should src: tab_internal be split, given cohesion 0.71?

## Sources

- `fuzz/fuzz_anchor.c`
- `fuzz/fuzz_dom.c`
- `fuzz/fuzz_js_dom.c`
- `fuzz/fuzz_js_geom.c`
- `fuzz/fuzz_js_sandbox.c`
- `fuzz/fuzz_url_whatwg.c`
- `fuzz/fuzz_wasm.c`
- `fuzz/fuzz_web_storage.c`
- `include/anchor.h`
- `include/css_computed.h`
- `include/dom.h`
- `include/html_parse.h`
- `include/js_canvas.h`
- `include/js_cssom.h`
- `include/js_doc_all.h`
- `include/js_dom.h`
- `include/js_env.h`
- `include/js_event_model.h`
- `include/js_event_target.h`
- `include/js_geom.h`
- *... and 76 more*
