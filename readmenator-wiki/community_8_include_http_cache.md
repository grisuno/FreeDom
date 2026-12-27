# include: http_cache

*Community 8 | 39 files | cohesion 0.76*

## Definition

This community groups 39 file(s) rooted at `include` with dominant language c (cohesion 0.76). Central symbols: `FREEDOM_DISK_STORE_H`, `FREEDOM_EXT_PERSIST_H`, `FREEDOM_HTTP_CACHE_H`, `FREEDOM_IDLE_LOCK_H`, `FREEDOM_LAZY_LOAD_H`, `FREEDOM_LOCAL_STORE_H`, `FREEDOM_PQ_SEAL_H`, `FREEDOM_PREFS_H`. Core file: `src/http_cache.c` (42 symbols). Documented purpose: idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7). Pure..

## Files

### `include` (12 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `include/disk_store.h` | h | data_access | 3 | no |
| `include/ext_persist.h` | h | utility | 7 | no |
| `include/http_cache.h` | h | presentation | 20 | no |
| `include/idle_lock.h` | h | utility | 4 | yes |
| `include/lazy_load.h` | h | utility | 1 | no |

### `src` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `src/disk_store.c` | c | data_access | 6 | no |
| `src/ext_persist.c` | c | utility | 5 | no |
| `src/http_cache.c` | c | presentation | 42 | no |
| `src/idle_lock.c` | c | utility | 3 | yes |
| `src/local_store.c` | c | data_access | 34 | no |

### `tests` (11 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tests/test_disk_store.c` | c | testing | 16 | no |
| `tests/test_ext_persist.c` | c | testing | 7 | no |
| `tests/test_http_cache.c` | c | testing | 18 | no |
| `tests/test_idle_lock.c` | c | testing | 3 | yes |
| `tests/test_local_store.c` | c | testing | 18 | no |

### `gui` (4 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `gui/bui_ext.c` | c | utility | 21 | no |
| `gui/bui_unlock.c` | c | utility | 23 | no |
| `gui/freedom_view.c` | c | presentation | 2 | no |
| `gui/ui_render.c` | c | presentation | 29 | no |

### `fuzz` (1 files)

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_prefs.c` | c | utility | 1 | no |

*... and 19 more files in this community.*


## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_prefs.c:21`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `storage_restore` (function, `gui/bui_ext.c:16`) `static void storage_restore(browser_window *w, size_t i)` - storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b). A file that does * not
- `ext_storage_flush` (function, `gui/bui_ext.c:30`) `int ext_storage_flush(browser_window *w, uint64_t now, int force)`
- `ext_bg_start` (function, `gui/bui_ext.c:48`) `void ext_bg_start(browser_window *w)`
- `ext_bg_stop` (function, `gui/bui_ext.c:84`) `void ext_bg_stop(browser_window *w)`
- `inject_answer` (function, `gui/bui_ext.c:101`) `static void inject_answer(browser_window *w, xj_done *d)` - ext_icons_free(w); xh_group_free(w->xhosts); w->xhosts = NULL; free(w->xmr); w->xmr = NULL; xj_free(
- `inject_gone` (function, `gui/bui_ext.c:111`) `static void inject_gone(browser_window *w, uint32_t uid, uint64_t id)` - static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, size_t len); /* A fin
- `ext_inject_drop` (function, `gui/bui_ext.c:162`) `int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, siz` - Delivery (win_drain): the tab may have navigated since the call was checked. 1: the message is * an
- `ext_inject_lost` (function, `gui/bui_ext.c:171`) `void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len)` - Delivery (win_drain): the tab may have navigated since the call was checked. 1: the message is * an
- `trace` (function, `gui/bui_ext.c:179`) `static void trace(const char *what, unsigned ext, uint32_t uid, const char *d, s` - if (ext >= 0 && ext <= 0xffff && xa_may_inject(w->xapi, (uint16_t)ext, uid)) return 0; ext_inject_lo
- `post_own_pages` (function, `gui/bui_ext.c:185`) `static void post_own_pages(browser_window *w, uint16_t ext, const char *m, size_` - void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len) { uint64_t id = 0;
- `ext_tabs_sync` (function, `gui/bui_ext.c:200`) `void ext_tabs_sync(browser_window *w)` - The window's tabs as the extensions see them, and what changed since the last look as events * (spec
- `ext_action_clicked` (function, `gui/bui_ext.c:234`) `void ext_action_clicked(browser_window *w, size_t ext)`
- `ext_menu_clicked` (function, `gui/bui_ext.c:243`) `void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ct`
- `is_tabs_call` (function, `gui/bui_ext.c:256`) `static int is_tabs_call(const char *d, size_t len)` - void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c) { if (w->xapi
- `tab_action` (function, `gui/bui_ext.c:281`) `static void tab_action(browser_window *w, uint16_t ext, const xa_result *f)` - tabs.reload/update/create/remove, runtime.openOptionsPage (spec/ext_pages.md 8): queued for the loop
- `deliver` (function, `gui/bui_ext.c:375`) `static void deliver(browser_window *w, xm_delivery *d)` - Hands one delivery to its end: a window through the cross-window queue (it may be parked or a * fram
- `notices` (function, `gui/bui_ext.c:389`) `static void notices(browser_window *w, const xm_req *g, size_t n)`
- `ext_route_page` (function, `gui/bui_ext.c:396`) `void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const cha`
- `ext_from_bg` (function, `gui/bui_ext.c:423`) `void ext_from_bg(browser_window *w)`
- `ext_grant_active` (function, `gui/bui_ext.c:445`) `void ext_grant_active(browser_window *w, size_t ext)`
- `ext_window_gone` (function, `gui/bui_ext.c:452`) `void ext_window_gone(browser_window *w, uint32_t uid)`
- `_GNU_SOURCE` (macro, `gui/bui_unlock.c:7`) `#define _GNU_SOURCE`
- `unlock_ui` (struct, `gui/bui_unlock.c:16`)
- `lay` (function, `gui/bui_unlock.c:28`) `static const stp_layout *lay(browser_window *w, cairo_t *cr)`
- `unlock_field` (function, `gui/bui_unlock.c:34`) `tf_field *unlock_field(browser_window *w)`
- `under_key` (function, `gui/bui_unlock.c:39`) `static char *under_key(const char *text, int seal, void *ctx)` - stp_layout  layout; }; static const stp_layout *lay(browser_window *w, cairo_t *cr) { struct unlock_
- `wipe_leftovers` (function, `gui/bui_unlock.c:69`) `static void wipe_leftovers(browser_window *w)` - if (blob == NULL) return NULL; for (size_t i = 0; i < len / 2 * 2; ++i) { const char *d = strchr(HEX
- `seal_trails` (function, `gui/bui_unlock.c:85`) `static void seal_trails(browser_window *w, int seal)` - if (used < sizeof w->bs.url_bar) explicit_bzero(w->bs.url_bar + used, sizeof w->bs.url_bar - used);
- `history_back` (function, `gui/bui_unlock.c:94`) `static void history_back(browser_window *w)` - } (void)malloc_trim(0);                                     /* whole freed pages go back to the syst

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 47
- Cross-boundary resolved imports (EXTRACTED): 15

## Connections

- [EXTRACTED] depends_on community 11 <-> 8 (strength 0.9): Extracted import edge crosses communities: gui/bui_addons.c imports include/ext_persist.h.
- [EXTRACTED] depends_on community 8 <-> 4 (strength 0.9): Extracted import edge crosses communities: gui/bui_ext.c imports gui/bui_shared.h.

## Risks

- [layer strict] `include/http_cache.h` (presentation) -> `include/local_store.h` (data_access)
- [layer strict] `src/http_cache.c` (presentation) -> `include/disk_store.h` (data_access)
- [layer strict] `tests/test_http_cache.c` (testing) -> `include/http_cache.h` (presentation)
- [layer strict] `tests/test_ui.c` (testing) -> `include/ui.h` (presentation)

## Open Questions

- Why do 35 file(s) lack file-level docs (e.g. `fuzz/fuzz_prefs.c`)? What purpose do they serve?
- What would break if the most connected file in include: http_cache changed?
- Should include: http_cache be split, given cohesion 0.76?

## Sources

- `fuzz/fuzz_prefs.c`
- `gui/bui_ext.c`
- `gui/bui_unlock.c`
- `gui/freedom_view.c`
- `gui/ui_render.c`
- `include/disk_store.h`
- `include/ext_persist.h`
- `include/http_cache.h`
- `include/idle_lock.h`
- `include/lazy_load.h`
- `include/local_store.h`
- `include/pq_seal.h`
- `include/prefs.h`
- `include/profile.h`
- `include/ui.h`
- `include/xfer_loop.h`
- `include/zoom.h`
- `src/disk_store.c`
- `src/ext_persist.c`
- `src/http_cache.c`
- *... and 19 more*
