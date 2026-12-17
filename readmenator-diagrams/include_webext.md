# include: webext

include: webext groups 20 files (c, h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. ref_glob: 0 manifest (every kept path is safe, lists are bounded), 1 match pattern +...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (12.1)

fuzz groups 3 files (c) around LLVMFuzzerTestOneInput, ref_glob, cstr, LLVMFuzzerTestOneInput. ref_glob: 0 manifest (every kept path is safe, lists are bounded), 1 match pattern +...

## include (12.2)

include groups 6 files (h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. hcf_shipped_dir: Pure.

## src (12.3)

src groups 6 files (c) around _DEFAULT_SOURCE, HCF_USER_SUBDIR, HCF_BIN_DIR, HCF_DATA_SUBDIR, HCF_REPO_SUBDIR. read_conf: } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof...

## tests (12.4)

tests groups 5 files (c) around _DEFAULT_SOURCE, write_file, make_dir, test_search_order_and_dedup, test_shipped_dir. test_working_directory_is_never_searched: assert_int_equal(hcf_shipped_dir("//freedom"...

**Files**:

- fuzz/fuzz_json_lite.c
- fuzz/fuzz_webext.c
- fuzz/fuzz_zip_read.c
- include/host_conf.h
- include/hostblock.h
- include/json_lite.h
- include/webext.h
- include/webext_store.h
- include/zip_read.h
- src/host_conf.c
- src/hostblock.c
- src/json_lite.c
- src/webext.c
- src/webext_store.c
- src/zip_read.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_json_lite.c
- tests/test_webext.c
- tests/test_zip_read.c
