# include: http_cache

include: http_cache groups 32 files (c, h) around FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN, LS_TAG_LEN. storage_restore: storage.local/sync of ext i from its sealed file...

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> gui
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (10.1)

fuzz groups 1 files (c) around LLVMFuzzerTestOneInput.

## gui (10.2)

gui groups 3 files (c) around storage_restore, ext_storage_flush, ext_bg_start, ext_bg_stop, inject_answer. storage_restore: storage.local/sync of ext i from its sealed file...

## include (10.3)

include groups 10 files (h) around FREEDOM_LOCAL_STORE_H, LS_KEY_LEN, LS_SALT_LEN, LS_NONCE_LEN, LS_TAG_LEN. ds_free: Reads and decrypts path.

## src (10.4)

src groups 9 files (c) around _POSIX_C_SOURCE, fsync_dir, map_ls, ds_write, ds_read. fsync_dir: Best-effort fsync of the directory holding path, for crash durability of...

## tests (10.5)

tests groups 9 files (c) around _POSIX_C_SOURCE, dir, fixture, setup, teardown. only_file: static int setup(void **state) { (void)state; strcpy(g_dir...

**Files**:

- fuzz/fuzz_prefs.c
- gui/bui_ext.c
- gui/freedom_view.c
- gui/ui_render.c
- include/disk_store.h
- include/ext_persist.h
- include/http_cache.h
- include/lazy_load.h
- include/local_store.h
- include/pq_seal.h
- include/prefs.h
- include/profile.h
- include/ui.h
- include/zoom.h
- src/disk_store.c
- src/ext_persist.c
- src/http_cache.c
- src/local_store.c
- src/pq_seal.c
- src/prefs.c
- src/profile.c
- src/ui_layout.c
- src/zoom.c
- tests/test_disk_store.c
- tests/test_ext_persist.c
- tests/test_http_cache.c
- tests/test_local_store.c
- tests/test_pq_seal.c
- tests/test_prefs.c
- tests/test_profile.c
- tests/test_ui.c
- tests/test_zoom.c
