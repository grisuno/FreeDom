# include: scroll_req

*Community 17 | 4 files | cohesion 0.50*

## Definition

This community groups 4 file(s) rooted at `include` with dominant language c (cohesion 0.50). Central symbols: `FREEDOM_SCROLL_REQ_H`, `LLVMFuzzerTestOneInput`, `SRQ_MAX_COORD`, `SRQ_WIRE_N`, `clamp_coord`, `clamp_count`, `coord_ok`, `element_scroll`. Core file: `include/scroll_req.h` (14 symbols). Documented purpose: fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_scroll_req.c` | c | utility | 1 | yes |
| `include/scroll_req.h` | h | utility | 14 | no |
| `src/scroll_req.c` | c | utility | 8 | no |
| `tests/test_scroll_req.c` | c | testing | 10 | yes |

## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_scroll_req.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_SCROLL_REQ_H` (macro, `include/scroll_req.h:2`) `#define FREEDOM_SCROLL_REQ_H`
- `SRQ_MAX_COORD` (macro, `include/scroll_req.h:21`) `#define SRQ_MAX_COORD`
- `SRQ_WIRE_N` (macro, `include/scroll_req.h:22`) `#define SRQ_WIRE_N`
- `srq_kind` (enum, `include/scroll_req.h:24`)
- `srq_behavior` (enum, `include/scroll_req.h:31`)
- `srq_block` (enum, `include/scroll_req.h:33`)
- `kind` (type_alias, `include/scroll_req.h:36`) `typedef struct srq_req { int kind;`
- `srq_req` (struct, `include/scroll_req.h:37`)
- `scroll` (type_alias, `include/scroll_req.h:46`) `typedef struct srq_view { double scroll;`
- `srq_view` (struct, `include/scroll_req.h:47`)
- `srq_encode` (function, `include/scroll_req.h:58`) `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N]);` - Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom, n, nsub. Doubles
- `srq_decode` (function, `include/scroll_req.h:64`) `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out);` - Reads a record written by srq_encode, validating EVERY field: enums in range, \|coords\| <= SRQ_MAX_CO
- `srq_target` (function, `include/scroll_req.h:71`) `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bot` - The scroll offset r asks for, in [0, v->max_scroll]. el_top/el_bottom are the target's document box
- `srq_smooth` (function, `include/scroll_req.h:76`) `int srq_smooth(const srq_req *r, int root_smooth);` - 1 when the scroll should animate: SRQ_SMOOTH, or SRQ_AUTO with the root's computed * scroll-behavior
- `clamp_coord` (function, `src/scroll_req.c:10`) `static int32_t clamp_coord(double v)`
- `clamp_count` (function, `src/scroll_req.c:17`) `static int32_t clamp_count(size_t n)`
- `srq_encode` (function, `src/scroll_req.c:21`) `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])`
- `coord_ok` (function, `src/scroll_req.c:33`) `static int coord_ok(int32_t v)`
- `srq_decode` (function, `src/scroll_req.c:37`) `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)`
- `element_scroll` (function, `src/scroll_req.c:60`) `static double element_scroll(int block, double cur, double h, double pt, double` - The element's scroll for one block alignment inside the optimal viewing region * [scroll + pt, scrol
- `srq_target` (function, `src/scroll_req.c:80`) `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bot`
- `srq_smooth` (function, `src/scroll_req.c:110`) `int srq_smooth(const srq_req *r, int root_smooth)`
- `view` (function, `tests/test_scroll_req.c:12`) `static srq_view view(double scroll, double max, double h)`
- `test_to_and_by_clamped` (function, `tests/test_scroll_req.c:16`) `static void test_to_and_by_clamped(void **state)`
- `test_element_blocks` (function, `tests/test_scroll_req.c:37`) `static void test_element_blocks(void **state)`
- `test_element_nearest` (function, `tests/test_scroll_req.c:53`) `static void test_element_nearest(void **state)` - srq_view v = view(0.0, 10000.0, 800.0); srq_req r = { .kind = SRQ_ELEMENT, .block = SRQ_START }; dou
- `test_padding_and_margin` (function, `tests/test_scroll_req.c:71`) `static void test_padding_and_margin(void **state)` - srq_view v = view(1000.0, 10000.0, 800.0); assert_int_equal(srq_target(&r, &v, 1200, 1300, &out), 0)
- `test_target_rejects` (function, `tests/test_scroll_req.c:100`) `static void test_target_rejects(void **state)`
- `test_encode_decode_roundtrip` (function, `tests/test_scroll_req.c:125`) `static void test_encode_decode_roundtrip(void **state)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 3

## Connections

- [EXTRACTED] depends_on community 0 <-> 17 (strength 0.9): Extracted import edge crosses communities: gui/browser_ui.c imports include/scroll_req.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 2 file(s) lack file-level docs (e.g. `include/scroll_req.h`)? What purpose do they serve?
- What would break if the most connected file in include: scroll_req changed?
- Should include: scroll_req be split, given cohesion 0.50?

## Sources

- `fuzz/fuzz_scroll_req.c`
- `include/scroll_req.h`
- `src/scroll_req.c`
- `tests/test_scroll_req.c`
