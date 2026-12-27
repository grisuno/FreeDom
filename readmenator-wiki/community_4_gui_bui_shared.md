# gui: bui_shared

*Community 4 | 86 files | cohesion 0.73*

## Definition

This community groups 86 file(s) rooted at `gui` with dominant language c (cohesion 0.73). Central symbols: `ADDONS_MAX`, `BALANCE_MAX_LINES`, `BEVEL_BLACK`, `BOX`, `BOX_HIT_MAX`, `BUI_CONIC_LUT`, `CAP`, `CLG_ENTRY_PRE`. Core file: `gui/bui_shared.h` (843 symbols). Documented purpose: Receipts are the server's bytes: no crash, no leak, and without a log's key none may count (spec/cert_log.md). The input is an SCT list, judged both inside and .

## Files

### `gui` (51 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/browser_ui.c` | c | presentation | 55 | no |
| `gui/bui_action.c` | c | presentation | 17 | no |
| `gui/bui_bfc.c` | c | utility | 22 | no |
| `gui/bui_bookmarks.c` | c | utility | 56 | no |

### `src` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/cert_log.c` | c | utility | 21 | yes |
| `src/cert_log_known.c` | c | utility | 1 | yes |
| `src/cert_status.c` | c | utility | 14 | yes |
| `src/dbg_core.c` | c | utility | 12 | no |

### `tests` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/ct_fixture.h` | h | testing | 5 | yes |
| `tests/test_cert_log.c` | c | testing | 16 | yes |
| `tests/test_cert_status.c` | c | testing | 24 | yes |
| `tests/test_dbg_core.c` | c | testing | 7 | no |

### `include` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/cert_log.h` | h | utility | 11 | no |
| `include/cert_status.h` | h | utility | 5 | no |
| `include/dbg_core.h` | h | utility | 23 | no |
| `include/form.h` | h | utility | 15 | no |

### `fuzz` (6 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_cert_log.c` | c | utility | 5 | yes |
| `fuzz/fuzz_cert_status.c` | c | utility | 5 | yes |
| `fuzz/fuzz_grid_tracks.c` | c | utility | 6 | yes |
| `fuzz/fuzz_hit_stack.c` | c | utility | 2 | no |

*... and 66 more files in this community.*


## Key Symbols

- `LLVMFuzzerMutate` (function, `fuzz/fuzz_cert_log.c:12`) `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);`
- `cert` (function, `fuzz/fuzz_cert_log.c:14`) `static X509 *cert(void)`
- `LLVMFuzzerInitialize` (function, `fuzz/fuzz_cert_log.c:25`) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
- `LLVMFuzzerCustomMutator` (function, `fuzz/fuzz_cert_log.c:33`) `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned` - X509_gmtime_adj(X509_getm_notAfter(c), 86400); X509_set_pubkey(c, g_key); X509_sign(c, g_key, EVP_sh
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_cert_log.c:51`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerMutate` (function, `fuzz/fuzz_cert_status.c:15`) `size_t LLVMFuzzerMutate(uint8_t *data, size_t size, size_t max);`
- `cert` (function, `fuzz/fuzz_cert_status.c:17`) `static X509 *cert(const char *cn, long serial, X509 *issuer, EVP_PKEY *key, EVP_`
- `LLVMFuzzerInitialize` (function, `fuzz/fuzz_cert_status.c:38`) `int LLVMFuzzerInitialize(int *argc, char ***argv)`
- `LLVMFuzzerCustomMutator` (function, `fuzz/fuzz_cert_status.c:62`) `size_t LLVMFuzzerCustomMutator(uint8_t *data, size_t size, size_t max, unsigned`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_cert_status.c:67`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `NMAX` (macro, `fuzz/fuzz_grid_tracks.c:10`) `#define NMAX`
- `rd` (struct, `fuzz/fuzz_grid_tracks.c:12`)
- `u16` (function, `fuzz/fuzz_grid_tracks.c:14`) `static unsigned u16(rd *r)`
- `track_code` (function, `fuzz/fuzz_grid_tracks.c:22`) `static int track_code(rd *r)`
- `min_code` (function, `fuzz/fuzz_grid_tracks.c:35`) `static int min_code(rd *r)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_grid_tracks.c:47`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXE` (macro, `fuzz/fuzz_hit_stack.c:12`) `#define MAXE`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hit_stack.c:14`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `take` (function, `fuzz/fuzz_inner_scroll.c:10`) `static double take(const uint8_t **d, size_t *n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_inner_scroll.c:17`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXB` (macro, `fuzz/fuzz_text_select.c:8`) `#define MAXB`
- `CAP` (macro, `fuzz/fuzz_text_select.c:9`) `#define CAP`
- `blank` (function, `fuzz/fuzz_text_select.c:11`) `static int blank(char c)`
- `slow` (function, `fuzz/fuzz_text_select.c:14`) `static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o)` - libFuzzer harness for text_select (spec/text_select.md). Input: 8 bytes of ends, then runs split * a
- `is_start` (function, `fuzz/fuzz_text_select.c:33`) `static int is_start(const txs_block *b, size_t off)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_text_select.c:37`) `int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size)`
- `_GNU_SOURCE` (macro, `gui/browser_ui.c:10`) `#define _GNU_SOURCE`
- `now_ms` (function, `gui/browser_ui.c:20`) `uint64_t now_ms(void)` - and the tab sandbox live in src/; layout, painting and input handling live in the gui/bui_*.c units
- `apply_theme` (function, `gui/browser_ui.c:26`) `void apply_theme(browser_window *w)`
- `apply_zoom` (function, `gui/browser_ui.c:40`) `void apply_zoom(browser_window *w)` - Applies a new zoom level: rebuild the theme and repaint. The page is laid out fresh from w->theme on

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 91
- Cross-boundary resolved imports (EXTRACTED): 34

## Connections

- [EXTRACTED] depends_on community 17 <-> 4 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_dbg_core.c imports include/dbg_core.h.
- [EXTRACTED] depends_on community 4 <-> 3 (strength 0.9): Extracted import edge crosses communities: fuzz/fuzz_grid_tracks.c imports include/css.h.
- [EXTRACTED] depends_on community 4 <-> 2 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/dom_debug.h.
- [EXTRACTED] depends_on community 11 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 8 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 9 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_fetch.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 4 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_field.c imports include/utf8_step.h.
- [EXTRACTED] depends_on community 4 <-> 1 (strength 0.9): Extracted import edge crosses communities: gui/bui_layout.h imports gui/bui_window.h.
- [EXTRACTED] depends_on community 6 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_load.c imports gui/bui_shared.h.
- [EXTRACTED] depends_on community 4 <-> 12 (strength 0.9): Extracted import edge crosses communities: gui/bui_measure.c imports gui/browser_ui_internal.h.

## Risks

- [dataflow DEAD_STORE] `gui/bui_action.c:42` `from_rgba` `row`: `row` assigned at line 42 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:120` `paint_box_borders` `bw`: `bw` assigned at line 120 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:138` `paint_box_borders` `on`: `on` assigned at line 138 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_border.c:187` `cairo_set_dash` `on`: `on` assigned at line 187 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:119` `two` `h`: `h` assigned at line 119 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_boxes.c:106` `two` `capped`: `capped` assigned at line 106 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1183` `descriptor` `sb`: `sb` assigned at line 1183 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1184` `descriptor` `sr`: `sr` assigned at line 1184 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1185` `descriptor` `so`: `so` assigned at line 1185 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1433` `own` `ih`: `ih` assigned at line 1433 but never read afterwards.
- [dataflow UNINIT_USE] `gui/bui_container.c:1527` `items` `fixed`: `fixed` may be read before initialization (declared line 1524).
- [dataflow DEAD_STORE] `gui/bui_container.c:1770` `container_inner_h` `lines`: `lines` assigned at line 1770 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_container.c:1773` `container_inner_h` `pack`: `pack` assigned at line 1773 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:238` `paint_button_face` `tw`: `tw` assigned at line 238 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_control.c:543` `set_rgb` `h`: `h` assigned at line 543 but never read afterwards.

## Open Questions

- Why do 58 file(s) lack file-level docs (e.g. `fuzz/fuzz_hit_stack.c`)? What purpose do they serve?
- What would break if the most connected file in gui: bui_shared changed?
- Should gui: bui_shared be split, given cohesion 0.73?

## Sources

- `fuzz/fuzz_cert_log.c`
- `fuzz/fuzz_cert_status.c`
- `fuzz/fuzz_grid_tracks.c`
- `fuzz/fuzz_hit_stack.c`
- `fuzz/fuzz_inner_scroll.c`
- `fuzz/fuzz_text_select.c`
- `gui/browser_ui.c`
- `gui/bui_action.c`
- `gui/bui_bfc.c`
- `gui/bui_bookmarks.c`
- `gui/bui_border.c`
- `gui/bui_boxes.c`
- `gui/bui_caption.c`
- `gui/bui_clamp.c`
- `gui/bui_container.c`
- `gui/bui_control.c`
- `gui/bui_debug.c`
- `gui/bui_defer.c`
- `gui/bui_docflow.c`
- `gui/bui_events.c`
- *... and 66 more*
