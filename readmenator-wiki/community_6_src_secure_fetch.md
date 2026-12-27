# src: secure_fetch

*Community 6 | 65 files | cohesion 0.64*

## Definition

This community groups 65 file(s) rooted at `src` with dominant language c (cohesion 0.64). Central symbols: `ACCEPT_DOC`, `ACCEPT_FONT`, `ACCEPT_IMAGE`, `ACCEPT_MEDIA`, `ADD`, `CDN`, `CHECK`, `CJ_JARS_MAX`. Core file: `src/secure_fetch.c` (109 symbols). Documented purpose: libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile.

## Files

### `src` (20 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/anti_fp.c` | c | utility | 23 | no |
| `src/cached_fetch.c` | c | infrastructure | 14 | no |
| `src/cookie.c` | c | utility | 28 | no |
| `src/cookie_jar.c` | c | utility | 33 | yes |
| `src/dnr.c` | c | utility | 66 | yes |

### `include` (18 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/anti_fp.h` | h | utility | 30 | no |
| `include/cached_fetch.h` | h | infrastructure | 4 | no |
| `include/cookie.h` | h | utility | 20 | no |
| `include/cookie_jar.h` | h | utility | 10 | no |
| `include/dnr.h` | h | utility | 19 | no |

### `tests` (16 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/itest_secure_fetch.c` | c | testing | 3 | no |
| `tests/test_anti_fp.c` | c | testing | 15 | no |
| `tests/test_cached_fetch.c` | c | testing | 14 | no |
| `tests/test_cookie.c` | c | testing | 12 | no |

### `fuzz` (9 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_cookie.c` | c | utility | 1 | no |
| `fuzz/fuzz_dnr.c` | c | utility | 4 | no |
| `fuzz/fuzz_hls.c` | c | utility | 1 | yes |
| `fuzz/fuzz_identity.c` | c | utility | 1 | yes |

### `gui` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_load.c` | c | utility | 71 | no |
| `gui/bui_webreq.c` | c | utility | 15 | no |

*... and 45 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_cookie.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `lo` (function, `fuzz/fuzz_dnr.c:18`) `static unsigned char lo(unsigned char c)`
- `ref_glob` (function, `fuzz/fuzz_dnr.c:21`) `static int ref_glob(const char *b, size_t m, const char *u, size_t s0, size_t n,` - #include <stdint.h> #include <stdlib.h> #include <string.h> #include "dnr.h" #include "header_ops.h"
- `ref_match` (function, `fuzz/fuzz_dnr.c:39`) `static int ref_match(const char *f, const char *u)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_dnr.c:63`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_hls.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_identity.c:13`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `private` (function, `fuzz/fuzz_net_guard.c:3`) `* for text the binary classifier would call private (the two cannot disagree);`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_net_guard.c:15`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `fuzz/fuzz_resource_gate.c:2`) `#define _GNU_SOURCE`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_resource_gate.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_url_clean.c:9`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `MAXH` (macro, `fuzz/fuzz_wire_identity.c:10`) `#define MAXH`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_wire_identity.c:12`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `_GNU_SOURCE` (macro, `gui/bui_load.c:6`) `#define _GNU_SOURCE`
- `build_file_origin` (function, `gui/bui_load.c:54`) `int build_file_origin(const char *path_or_url, char *out, size_t outsz)` - Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// U
- `build_impersonate_optin` (function, `gui/bui_load.c:64`) `int build_impersonate_optin(void)` - No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). * allow.conf AND js.conf
- `freedom_write_dir` (function, `gui/bui_load.c:73`) `int freedom_write_dir(char *out, size_t cap)` - The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absen
- `omni_refresh` (function, `gui/bui_load.c:95`) `void omni_refresh(browser_window *w)` - Recomputes the omnibox autocomplete suggestions for the current URL-bar text. Shown only while the U
- `profile_sync` (function, `gui/bui_load.c:133`) `void profile_sync(browser_window *w)` - Mirrors the session's persistable choices into w->prefs and seals them to disk. Called after any pre
- `remember_visit` (function, `gui/bui_load.c:150`) `void remember_visit(browser_window *w, const char *url)` - Records a committed navigation in the persistent history (dedup + cap live in prefs). Opt-out via th
- `bookmark_star_state` (function, `gui/bui_load.c:159`) `int bookmark_star_state(const browser_window *w)` - The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the * page is not bo
- `proxy_addr_from_env` (function, `gui/bui_load.c:168`) `static int proxy_addr_from_env(const char *envname, const char *deflt,` - Copies a proxy "host:port" into dst: if the env value is unset/empty the default is used; the litera
- `proxy` (function, `gui/bui_load.c:179`) `* and enable each proxy ("1" => the default port);`
- `init_net_config` (function, `gui/bui_load.c:182`) `void init_net_config(browser_window *w)` - Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off u
- `is_https_url` (function, `gui/bui_load.c:192`) `int is_https_url(const char *s)`
- `is_http_url` (function, `gui/bui_load.c:196`) `static int is_http_url(const char *s)`
- `host_from_url` (function, `gui/bui_load.c:207`) `int host_from_url(const char *url, char *out, size_t outsz)` - A plain-http URL whose realm self-authenticates (an i2p eepsite today): it is * fetched over the net
- `input_is_interactive` (function, `gui/bui_load.c:227`) `static int input_is_interactive(int input_type)` - An editable control gets a live text field; submit/button/hidden do not. Checkboxes, radios, and sel
- `input_is_editable` (function, `gui/bui_load.c:234`) `int input_is_editable(int input_type)`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 75
- Cross-boundary resolved imports (EXTRACTED): 42

## Connections

- [EXTRACTED] depends_on community 6 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_load.c imports gui/bui_shared.h.

## Risks

- [layer strict] `src/render_policy.c` (presentation) -> `include/data_url.h` (data_access)

## Open Questions

- Why do 44 file(s) lack file-level docs (e.g. `fuzz/fuzz_cookie.c`)? What purpose do they serve?
- What would break if the most connected file in src: secure_fetch changed?
- Should src: secure_fetch be split, given cohesion 0.64?

## Sources

- `fuzz/fuzz_cookie.c`
- `fuzz/fuzz_dnr.c`
- `fuzz/fuzz_hls.c`
- `fuzz/fuzz_identity.c`
- `fuzz/fuzz_net_guard.c`
- `fuzz/fuzz_request_headers.c`
- `fuzz/fuzz_resource_gate.c`
- `fuzz/fuzz_url_clean.c`
- `fuzz/fuzz_wire_identity.c`
- `gui/bui_load.c`
- `gui/bui_webreq.c`
- `include/anti_fp.h`
- `include/cached_fetch.h`
- `include/cookie.h`
- `include/cookie_jar.h`
- `include/dnr.h`
- `include/header_ops.h`
- `include/hls.h`
- `include/hostedit.h`
- `include/identity.h`
- *... and 45 more*
