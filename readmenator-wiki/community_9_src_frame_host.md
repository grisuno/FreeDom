# src: frame_host

*Community 9 | 31 files | cohesion 0.59*

## Definition

This community groups 31 file(s) rooted at `src` with dominant language c (cohesion 0.59). Central symbols: `A`, `ALIVE`, `BAD`, `BANK`, `CSPM_LIST_MAX`, `CSS`, `END`, `EVIL`. Core file: `src/frame_host.c` (80 symbols). Documented purpose: csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids scripts always refuses..

## Files

### `src` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/csp.c` | c | utility | 4 | no |
| `src/csp_internal.h` | h | utility | 9 | yes |
| `src/csp_match.c` | c | utility | 39 | no |
| `src/frame_host.c` | c | utility | 80 | no |
| `src/frame_policy.c` | c | business_logic | 6 | no |

### `include` (8 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/csp.h` | h | utility | 3 | no |
| `include/csp_match.h` | h | utility | 13 | no |
| `include/frame_policy.h` | h | business_logic | 4 | no |
| `include/js_csp.h` | h | utility | 2 | no |
| `include/sha2.h` | h | utility | 6 | no |

### `tests` (7 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_csp.c` | c | testing | 6 | yes |
| `tests/test_csp_match.c` | c | testing | 15 | yes |
| `tests/test_frame_policy.c` | c | testing | 9 | yes |
| `tests/test_sha2.c` | c | testing | 7 | yes |
| `tests/test_sri.c` | c | testing | 12 | yes |

### `fuzz` (3 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_csp.c` | c | utility | 1 | yes |
| `fuzz/fuzz_frame_policy.c` | c | business_logic | 1 | yes |
| `fuzz/fuzz_sri.c` | c | utility | 1 | yes |

### `gui` (2 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_fetch.c` | c | utility | 61 | no |
| `gui/bui_media.c` | c | utility | 22 | no |

*... and 11 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_csp.c:10`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_frame_policy.c:10`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_sri.c:9`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `records` (function, `gui/bui_fetch.c:3`) `* completion records (spec/page_load.md, spec/image_loader.md). */ #define _GNU_`
- `_GNU_SOURCE` (macro, `gui/bui_fetch.c:6`) `#define _GNU_SOURCE`
- `fetch_job_free` (function, `gui/bui_fetch.c:21`) `void fetch_job_free(fetch_job *j)`
- `fetch_job_cancelled` (function, `gui/bui_fetch.c:54`) `static int fetch_job_cancelled(void *ctx)` - Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation
- `fetch_job_phase` (function, `gui/bui_fetch.c:60`) `static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t` - Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop, a new navigation
- `fetch_thread` (function, `gui/bui_fetch.c:68`) `static void *fetch_thread(void *arg)` - Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer back to the even
- `nav_supersede` (function, `gui/bui_fetch.c:202`) `void nav_supersede(browser_window *w)` - Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its resu
- `doc_rpolicy` (function, `gui/bui_fetch.c:208`) `static int doc_rpolicy(const browser_window *w, const char *url)` - Cancels the active tab's network navigation (its transfer stops at the next libcurl * poll, its resu
- `launch` (function, `gui/bui_fetch.c:222`) `static int launch(browser_window *w, const char *url, const sf_config *cfg,` - Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch). The caller has bum
- `fetch_launch` (function, `gui/bui_fetch.c:295`) `int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,`
- `save_url_as` (function, `gui/bui_fetch.c:301`) `void save_url_as(browser_window *w, const char *url)`
- `addon_launch` (function, `gui/bui_fetch.c:312`) `nt_token *addon_launch(browser_window *w, const char *url)`
- `memo_surface_free` (function, `gui/bui_fetch.c:323`) `void memo_surface_free(void *v)`
- `fetch_decode_image` (function, `gui/bui_fetch.c:324`) `static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_f`
- `fetch_decode_image_now` (function, `gui/bui_fetch.c:361`) `static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fet`
- `is_frame_href` (function, `gui/bui_fetch.c:426`) `int is_frame_href(const char *href)` - A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5): * its
- `is_canvas_href` (function, `gui/bui_fetch.c:429`) `int is_canvas_href(const char *href)`
- `fill_canvas_slot` (function, `gui/bui_fetch.c:433`) `void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot)` - A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no * fetch, no
- `page_images` (function, `gui/bui_fetch.c:451`) `static il_loader *page_images(browser_window *w)`
- `loader_ask` (function, `gui/bui_fetch.c:458`) `static int loader_ask(browser_window *w, const rd_doc *doc, const char *href, co` - memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u); cairo_sur
- `frame_image_ask` (function, `gui/bui_fetch.c:468`) `static void frame_image_ask(browser_window *w, const rd_doc *doc, const char *hr` - return w->live.imgs; } /* Asks the page's loader under the image's own Referrer Policy, when doc giv
- `image_ask` (function, `gui/bui_fetch.c:481`) `void image_ask(browser_window *w, const char *href, int *state)` - Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land. A URL * a
- `load_images` (function, `gui/bui_fetch.c:495`) `void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_`
- `string` (function, `gui/bui_fetch.c:583`) `* or an empty string (unset, blocked, or off by caps.images), so there is no * d`
- `load_bg_images` (function, `gui/bui_fetch.c:645`) `void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fet`
- `toggle` (function, `gui/bui_fetch.c:658`) `* No network: a capability toggle (images/CSS) re-renders from cache. Does nothi`
- `page_js_host_allowlisted` (function, `gui/bui_fetch.c:669`) `int page_js_host_allowlisted(const browser_window *w)` - Resolves the JS policy for the current page's host (Secure by Default: off unless the global mode is

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 35
- Cross-boundary resolved imports (EXTRACTED): 24

## Connections

- [EXTRACTED] depends_on community 9 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_fetch.c imports gui/bui_shared.h.

## Risks

- [dataflow DEAD_STORE] `gui/bui_fetch.c:871` `gui_load_new` `shown_rpolicy`: `shown_rpolicy` assigned at line 871 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_fetch.c:872` `gui_load_new` `shown_len`: `shown_len` assigned at line 872 but never read afterwards.
- [dataflow DEAD_STORE] `gui/bui_fetch.c:1227` `post_preview` `csp`: `csp` assigned at line 1227 but never read afterwards.

## Open Questions

- Why do 18 file(s) lack file-level docs (e.g. `gui/bui_fetch.c`)? What purpose do they serve?
- What would break if the most connected file in src: frame_host changed?
- Should src: frame_host be split, given cohesion 0.59?

## Sources

- `fuzz/fuzz_csp.c`
- `fuzz/fuzz_frame_policy.c`
- `fuzz/fuzz_sri.c`
- `gui/bui_fetch.c`
- `gui/bui_media.c`
- `include/csp.h`
- `include/csp_match.h`
- `include/frame_policy.h`
- `include/js_csp.h`
- `include/sha2.h`
- `include/sri.h`
- `include/video_pick.h`
- `include/video_scan.h`
- `src/csp.c`
- `src/csp_internal.h`
- `src/csp_match.c`
- `src/frame_host.c`
- `src/frame_policy.c`
- `src/js_csp.c`
- `src/sha2.c`
- *... and 11 more*
