# src: secure_fetch

*Community 6 | 60 files | cohesion 0.66*

## Definition

This community groups 60 file(s) rooted at `src` with dominant language c (cohesion 0.66). Central symbols: `CDN`, `CHECK`, `CJ_JARS_MAX`, `CJ_MARKS_MAX`, `CJ_SITE_MAX`, `CK_EXPIRED`, `CK_MAX_ATTR`, `CK_MAX_LINE`. Core file: `src/secure_fetch.c` (103 symbols). Documented purpose: libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile.

## Files

### `src` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anti_fp.c` | c | utility | 23 | no |
| `src/cached_fetch.c` | c | infrastructure | 14 | no |
| `src/cookie.c` | c | utility | 28 | no |
| `src/cookie_jar.c` | c | utility | 32 | yes |
| `src/hls.c` | c | utility | 20 | no |

### `include` (17 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anti_fp.h` | h | utility | 30 | no |
| `include/cached_fetch.h` | h | infrastructure | 4 | no |
| `include/cookie.h` | h | utility | 20 | no |
| `include/cookie_jar.h` | h | utility | 9 | no |
| `include/hls.h` | h | utility | 11 | no |

### `tests` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/itest_secure_fetch.c` | c | testing | 3 | no |
| `tests/test_anti_fp.c` | c | testing | 15 | no |
| `tests/test_cached_fetch.c` | c | testing | 14 | no |
| `tests/test_cookie.c` | c | testing | 12 | no |
| `tests/test_hls.c` | c | testing | 25 | no |

### `fuzz` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_cookie.c` | c | utility | 1 | no |
| `fuzz/fuzz_hls.c` | c | utility | 1 | yes |
| `fuzz/fuzz_identity.c` | c | utility | 1 | yes |
| `fuzz/fuzz_net_guard.c` | c | utility | 2 | yes |

### `gui` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_webreq.c` | c | utility | 15 | no |

*... and 40 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_cookie.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hls.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_identity.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `private` (function, `fuzz/fuzz_net_guard.c:3`) `* for text the binary classifier would call private (the two cannot disagree);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_net_guard.c:15`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `fuzz/fuzz_resource_gate.c:2`) `#define _GNU_SOURCE`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_resource_gate.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url_clean.c:9`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXH` (macro, `fuzz/fuzz_wire_identity.c:10`) `#define MAXH`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wire_identity.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_webreq.c:6`) `#define _GNU_SOURCE`
- `ext_gate_set` (function, `gui/bui_webreq.c:20`) `void ext_gate_set(xh_group *g)`
- `frame_of` (function, `gui/bui_webreq.c:27`) `static int frame_of(const char *url)` - A frame has no number of its own on the network side: its document's address names it, so every * re
- `same_document` (function, `gui/bui_webreq.c:34`) `static int same_document(const char *a, const char *b)` - A frame has no number of its own on the network side: its document's address names it, so every * re
- `describe` (function, `gui/bui_webreq.c:39`) `static wr_request describe(ext_req *q, int status)`
- `ask_wait` (function, `gui/bui_webreq.c:58`) `static unsigned ask_wait(void)`
- `ext_request_ask` (function, `gui/bui_webreq.c:64`) `wr_verdict ext_request_ask(ext_req *q, uint16_t *ext, char *to, size_t cap)`
- `ext_request_done` (function, `gui/bui_webreq.c:71`) `void ext_request_done(ext_req *q, int status)`
- `ext_request_headers` (function, `gui/bui_webreq.c:77`) `size_t ext_request_headers(void *ctx, const char *url, const char *method, const`
- `hop_ends` (function, `gui/bui_webreq.c:107`) `static int hop_ends(ext_hdr_ask *h, wr_verdict v, const char *method)` - ho_merge(out, cap, ops, 0); free(now); now = ho_apply(lines, out); } r.headers = now; r.ops = NULL;
- `storage_forget_note` (function, `gui/bui_webreq.c:114`) `void storage_forget_note(char **list, const char *url, const char *headers)`
- `ext_hop` (function, `gui/bui_webreq.c:125`) `int ext_hop(void *ctx, const char *from, const char *to, const char *method, lon`
- `refresh` (function, `gui/bui_webreq.c:169`) `static void refresh(char **field, const char *lines, const char *name)` - if (v != WR_PASS) h->by = (uint16_t)d.ext; if (v == WR_PASS) { ext_req q = *h->q; q.url = to; q.meth
- `ext_response_judge` (function, `gui/bui_webreq.c:176`) `wr_verdict ext_response_judge(ext_hdr_ask *h, sf_response *resp, char *to, size_`
- `ext_request_file` (function, `gui/bui_webreq.c:207`) `char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_`
- `FREEDOM_ANTI_FP_H` (macro, `include/anti_fp.h:2`) `#define FREEDOM_ANTI_FP_H`
- `FP_TIMER_RESOLUTION_MS` (macro, `include/anti_fp.h:22`) `#define FP_TIMER_RESOLUTION_MS`
- `FP_USER_AGENT` (macro, `include/anti_fp.h:31`) `#define FP_USER_AGENT`
- `FP_ACCEPT_LANGUAGE` (macro, `include/anti_fp.h:33`) `#define FP_ACCEPT_LANGUAGE`
- `FP_ACCEPT_LANGUAGE_HEADER` (macro, `include/anti_fp.h:34`) `#define FP_ACCEPT_LANGUAGE_HEADER`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 66
- Cross-boundary resolved imports (EXTRACTED): 34

## Connections

- [EXTRACTED] depends_on community 6 <-> 5 (strength 0.9): Extracted import edge crosses communities: gui/bui_webreq.c imports gui/bui_shared.h.

## Risks

- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)

## Open Questions

- Why do 40 file(s) lack file-level docs (e.g. `fuzz/fuzz_cookie.c`)? What purpose do they serve?
- What would break if the most connected file in src: secure_fetch changed?
- Should src: secure_fetch be split, given cohesion 0.66?

## Sources

- `fuzz/fuzz_cookie.c`
- `fuzz/fuzz_hls.c`
- `fuzz/fuzz_identity.c`
- `fuzz/fuzz_net_guard.c`
- `fuzz/fuzz_request_headers.c`
- `fuzz/fuzz_resource_gate.c`
- `fuzz/fuzz_url_clean.c`
- `fuzz/fuzz_wire_identity.c`
- `gui/bui_webreq.c`
- `include/anti_fp.h`
- `include/cached_fetch.h`
- `include/cookie.h`
- `include/cookie_jar.h`
- `include/hls.h`
- `include/hostedit.h`
- `include/identity.h`
- `include/net_guard.h`
- `include/psl_data.h`
- `include/request_policy.h`
- `include/resource_gate.h`
- *... and 40 more*
