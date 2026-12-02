# include: css_counter

*Community 15 | 4 files | cohesion 0.75*

## Definition

This community groups 4 file(s) rooted at `include` with dominant language c (cohesion 0.75). Central symbols: `CNT_FIELD_SEP`, `CNT_ITEM_END`, `CNT_MAX_DECL`, `CNT_MAX_INSTANCES`, `CNT_NAME_MAX`, `CNT_SEQ_MARK`, `CNT_STR_MAX`, `CNT_VALUE_LIMIT`. Core file: `src/css_counter.c` (35 symbols). Documented purpose: libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_css_counter.c` | c | utility | 1 | yes |
| `include/css_counter.h` | h | utility | 20 | no |
| `src/css_counter.c` | c | utility | 35 | no |
| `tests/test_css_counter.c` | c | testing | 14 | yes |

## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_css_counter.c:11`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_CSS_COUNTER_H` (macro, `include/css_counter.h:9`) `#define FREEDOM_CSS_COUNTER_H`
- `CNT_MAX_DECL` (macro, `include/css_counter.h:17`) `#define CNT_MAX_DECL`
- `CNT_MAX_INSTANCES` (macro, `include/css_counter.h:18`) `#define CNT_MAX_INSTANCES`
- `CNT_NAME_MAX` (macro, `include/css_counter.h:19`) `#define CNT_NAME_MAX`
- `name` (type_alias, `include/css_counter.h:20`) `typedef struct cnt_decl { unsigned name;` - define CNT_MAX_DECL       8 define CNT_MAX_INSTANCES  1024 define CNT_NAME_MAX       64
- `cnt_decl` (struct, `include/css_counter.h:21`)
- `cnt_style` (enum, `include/css_counter.h:26`)
- `cnt_hash` (function, `include/css_counter.h:34`) `unsigned cnt_hash(const char *name, size_t len);` - FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are * case-sensitive). N
- `written` (function, `include/css_counter.h:37`) `* written (0 for `none`) or -1 when invalid. `dflt` is the value of an entry wit`
- `cnt_parse_content` (function, `include/css_counter.h:44`) `int cnt_parse_content(const char *val, char *out, size_t cap);` - Parses a `content` value that uses counter()/counters(). Writes a marker into `out` and returns 1; r
- `cnt_is_marker` (function, `include/css_counter.h:45`) `int cnt_is_marker(const char *s);`
- `cnt_format` (function, `include/css_counter.h:49`) `size_t cnt_format(int style, long value, char *out, size_t cap);` - Formats `value` in `style` (unknown or unrepresentable falls back to decimal). * Returns the length
- `cnt_state` (type_alias, `include/css_counter.h:50`) `typedef struct cnt_state cnt_state;`
- `cnt_state_new` (function, `include/css_counter.h:52`) `cnt_state *cnt_state_new(void);`
- `cnt_state_free` (function, `include/css_counter.h:53`) `void cnt_state_free(cnt_state *s);`
- `cnt_reset` (function, `include/css_counter.h:58`) `void cnt_reset(cnt_state *s, int depth, const cnt_decl *d, int n);` - An element at tree depth `depth` runs these in order: reset, increment, then set (CSS Lists 3 sectio
- `cnt_increment` (function, `include/css_counter.h:59`) `void cnt_increment(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_set` (function, `include/css_counter.h:60`) `void cnt_set(cnt_state *s, int depth, const cnt_decl *d, int n);`
- `cnt_leave` (function, `include/css_counter.h:63`) `void cnt_leave(cnt_state *s, int depth);` - The children of an element have all been walked: drop what they created * (instances created at dept
- `cnt_resolve` (function, `include/css_counter.h:70`) `size_t cnt_resolve(const cnt_state *s, const char *marker, cnt_attr_fn attr, voi` - Expands a marker against the live state. A string that is not a marker is copied * verbatim. Returns
- `CNT_SEQ_MARK` (macro, `src/css_counter.c:12`) `#define CNT_SEQ_MARK`
- `CNT_ITEM_END` (macro, `src/css_counter.c:13`) `#define CNT_ITEM_END`
- `CNT_FIELD_SEP` (macro, `src/css_counter.c:14`) `#define CNT_FIELD_SEP`
- `CNT_VALUE_LIMIT` (macro, `src/css_counter.c:15`) `#define CNT_VALUE_LIMIT`
- `CNT_STR_MAX` (macro, `src/css_counter.c:16`) `#define CNT_STR_MAX`
- `cnt_hash` (function, `src/css_counter.c:18`) `unsigned cnt_hash(const char *name, size_t len)`
- `is_ws` (function, `src/css_counter.c:27`) `static int is_ws(char c)`
- `is_ident_start` (function, `src/css_counter.c:29`) `static int is_ident_start(unsigned char c)`
- `is_ident_char` (function, `src/css_counter.c:32`) `static int is_ident_char(unsigned char c)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 3
- Cross-boundary resolved imports (EXTRACTED): 1

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 2 file(s) lack file-level docs (e.g. `include/css_counter.h`)? What purpose do they serve?
- What would break if the most connected file in include: css_counter changed?
- Should include: css_counter be split, given cohesion 0.75?

## Sources

- `fuzz/fuzz_css_counter.c`
- `include/css_counter.h`
- `src/css_counter.c`
- `tests/test_css_counter.c`
