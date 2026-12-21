# src: secure_fetch

*Community 7 | 34 files | cohesion 0.70*

## Definition

This community groups 34 file(s) rooted at `src` with dominant language c (cohesion 0.70). Central symbols: `CHECK`, `EXCLUDED`, `FP_ACCEPT_LANGUAGE`, `FP_ACCEPT_LANGUAGE_HEADER`, `FP_TIMER_RESOLUTION_MS`, `FP_USER_AGENT`, `FREEDOM_ANTI_FP_H`, `FREEDOM_CACHED_FETCH_H`. Core file: `src/secure_fetch.c` (91 symbols). Documented purpose: libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md):.

## Files

### `src` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anti_fp.c` | c | utility | 23 | no |
| `src/cached_fetch.c` | c | infrastructure | 14 | no |
| `src/hostedit.c` | c | utility | 17 | no |
| `src/identity.c` | c | utility | 23 | no |
| `src/net_guard.c` | c | utility | 14 | yes |
| `src/secure_fetch.c` | c | utility | 91 | no |

### `include` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anti_fp.h` | h | utility | 30 | no |
| `include/cached_fetch.h` | h | infrastructure | 4 | no |
| `include/hostedit.h` | h | utility | 8 | no |
| `include/identity.h` | h | utility | 22 | no |
| `include/net_guard.h` | h | utility | 9 | no |
| `include/secure_fetch.h` | h | utility | 50 | no |

### `tests` (10 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/itest_secure_fetch.c` | c | testing | 3 | no |
| `tests/test_anti_fp.c` | c | testing | 15 | no |
| `tests/test_cached_fetch.c` | c | testing | 14 | no |
| `tests/test_hostedit.c` | c | testing | 14 | no |
| `tests/test_identity.c` | c | testing | 11 | no |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_identity.c` | c | utility | 1 | yes |
| `fuzz/fuzz_net_guard.c` | c | utility | 2 | yes |
| `fuzz/fuzz_wire_identity.c` | c | utility | 2 | yes |

*... and 14 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_identity.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `private` (function, `fuzz/fuzz_net_guard.c:3`) `* for text the binary classifier would call private (the two cannot disagree);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_net_guard.c:15`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXH` (macro, `fuzz/fuzz_wire_identity.c:10`) `#define MAXH`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wire_identity.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_ANTI_FP_H` (macro, `include/anti_fp.h:2`) `#define FREEDOM_ANTI_FP_H`
- `FP_TIMER_RESOLUTION_MS` (macro, `include/anti_fp.h:22`) `#define FP_TIMER_RESOLUTION_MS`
- `FP_USER_AGENT` (macro, `include/anti_fp.h:31`) `#define FP_USER_AGENT`
- `FP_ACCEPT_LANGUAGE` (macro, `include/anti_fp.h:33`) `#define FP_ACCEPT_LANGUAGE`
- `FP_ACCEPT_LANGUAGE_HEADER` (macro, `include/anti_fp.h:34`) `#define FP_ACCEPT_LANGUAGE_HEADER`
- `fp_timer_resolution_ms` (function, `include/anti_fp.h:38`) `uint64_t fp_timer_resolution_ms(void);`
- `fp_coarsen_time_ms` (function, `include/anti_fp.h:39`) `uint64_t fp_coarsen_time_ms(uint64_t raw_ms);`
- `fp_user_agent` (function, `include/anti_fp.h:43`) `const char *fp_user_agent(void);`
- `fp_accept_language` (function, `include/anti_fp.h:44`) `const char *fp_accept_language(void);`
- `fp_accept_language_header` (function, `include/anti_fp.h:45`) `const char *fp_accept_language_header(void);` - #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #de
- `fp_timezone` (function, `include/anti_fp.h:46`) `const char *fp_timezone(void);` - "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0" #define FP_ACCEPT_LANGUAGE
- `fp_platform` (function, `include/anti_fp.h:47`) `const char *fp_platform(void);` - #define FP_ACCEPT_LANGUAGE        "en-US,en"       /* list form (navigator.languages) #define FP_ACC
- `fp_vendor` (function, `include/anti_fp.h:48`) `const char *fp_vendor(void);` - #define FP_ACCEPT_LANGUAGE_HEADER "en-US,en;q=0.9" /* HTTP Accept-Language header value /* --- clock
- `fp_hardware_concurrency` (function, `include/anti_fp.h:49`) `int fp_hardware_concurrency(void);` - /* --- clocks: coarse granularity against high-resolution timing --- uint64_t fp_timer_resolution_ms
- `fp_device_memory_gb` (function, `include/anti_fp.h:50`) `int fp_device_memory_gb(void);`
- `properties` (function, `include/anti_fp.h:53`) `* Legacy navigator properties (Hito 30b): normalized Firefox values shared by *`
- `fp_app_code_name` (function, `include/anti_fp.h:57`) `const char *fp_app_code_name(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_product` (function, `include/anti_fp.h:58`) `const char *fp_product(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_app_name` (function, `include/anti_fp.h:59`) `const char *fp_app_name(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_product_sub` (function, `include/anti_fp.h:60`) `const char *fp_product_sub(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_oscpu` (function, `include/anti_fp.h:61`) `const char *fp_oscpu(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_build_id` (function, `include/anti_fp.h:62`) `const char *fp_build_id(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_max_touch_points` (function, `include/anti_fp.h:63`) `int fp_max_touch_points(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_on_line` (function, `include/anti_fp.h:64`) `int fp_on_line(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l
- `fp_cookie_enabled` (function, `include/anti_fp.h:65`) `int fp_cookie_enabled(void);` - Legacy navigator properties (Hito 30b): normalized Firefox values shared by js_env and the network l

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 35
- Cross-boundary resolved imports (EXTRACTED): 15

## Connections

- [EXTRACTED] depends_on community 1 <-> 7 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/identity.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 22 file(s) lack file-level docs (e.g. `include/anti_fp.h`)? What purpose do they serve?
- What would break if the most connected file in src: secure_fetch changed?
- Should src: secure_fetch be split, given cohesion 0.70?

## Sources

- `fuzz/fuzz_identity.c`
- `fuzz/fuzz_net_guard.c`
- `fuzz/fuzz_wire_identity.c`
- `include/anti_fp.h`
- `include/cached_fetch.h`
- `include/hostedit.h`
- `include/identity.h`
- `include/net_guard.h`
- `include/secure_fetch.h`
- `include/wire_identity.h`
- `include/wire_tls.h`
- `include/ws_hub.h`
- `include/xfer_loop.h`
- `src/anti_fp.c`
- `src/cached_fetch.c`
- `src/hostedit.c`
- `src/identity.c`
- `src/net_guard.c`
- `src/secure_fetch.c`
- `src/wire_h2.c`
- *... and 14 more*
