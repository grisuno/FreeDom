# include: webext

*Community 11 | 20 files | cohesion 0.70*

## Definition

This community groups 20 file(s) rooted at `include` with dominant language c (cohesion 0.70). Central symbols: `FREEDOM_HOSTBLOCK_H`, `FREEDOM_HOST_CONF_H`, `FREEDOM_JSON_LITE_H`, `FREEDOM_WEBEXT_H`, `FREEDOM_WEBEXT_STORE_H`, `FREEDOM_ZIP_READ_H`, `HB_INIT_CAP`, `HB_MAX_HOST`. Core file: `src/webext.c` (45 symbols). Documented purpose: --- small helpers ---.

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `fuzz/fuzz_json_lite.c` | c | utility | 1 | no |
| `fuzz/fuzz_webext.c` | c | utility | 3 | no |
| `fuzz/fuzz_zip_read.c` | c | utility | 0 | no |
| `include/host_conf.h` | h | utility | 10 | no |
| `include/hostblock.h` | h | utility | 10 | no |
| `include/json_lite.h` | h | utility | 17 | no |
| `include/webext.h` | h | utility | 33 | no |
| `include/webext_store.h` | h | data_access | 10 | no |
| `include/zip_read.h` | h | utility | 12 | no |
| `src/host_conf.c` | c | utility | 14 | no |
| `src/hostblock.c` | c | utility | 19 | no |
| `src/json_lite.c` | c | utility | 31 | no |
| `src/webext.c` | c | utility | 45 | yes |
| `src/webext_store.c` | c | data_access | 28 | no |
| `src/zip_read.c` | c | utility | 21 | no |
| `tests/test_host_conf.c` | c | testing | 10 | no |
| `tests/test_hostblock.c` | c | testing | 24 | no |
| `tests/test_json_lite.c` | c | testing | 7 | no |
| `tests/test_webext.c` | c | testing | 21 | no |
| `tests/test_zip_read.c` | c | testing | 13 | no |

## Key Symbols

- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_json_lite.c:28`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `ref_glob` (function, `fuzz/fuzz_webext.c:17`) `static int ref_glob(const char *p, const char *s)` - 0 manifest (every kept path is safe, lists are bounded), 1 match pattern + URL (the fragment never c
- `cstr` (function, `fuzz/fuzz_webext.c:31`) `static char *cstr(const uint8_t *d, size_t n)`
- `LLVMFuzzerTestOneInput` (function, `fuzz/fuzz_webext.c:40`) `int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)`
- `FREEDOM_HOST_CONF_H` (macro, `include/host_conf.h:2`) `#define FREEDOM_HOST_CONF_H`
- `HCF_MAX_DIRS` (macro, `include/host_conf.h:15`) `#define HCF_MAX_DIRS`
- `HCF_PATH_MAX` (macro, `include/host_conf.h:16`) `#define HCF_PATH_MAX`
- `HCF_MAX_FILE_BYTES` (macro, `include/host_conf.h:18`) `#define HCF_MAX_FILE_BYTES`
- `hcf_dirs` (struct, `include/host_conf.h:20`)
- `hcf_shipped_dir` (function, `include/host_conf.h:29`) `int hcf_shipped_dir(const char *exe, char *out, size_t cap);` - Pure. The directory of the lists shipped with the executable at the absolute path exe: PREFIX/bin/NA
- `hcf_search_dirs` (function, `include/host_conf.h:35`) `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dir` - Pure. Fills out with, in order: env (when non-empty), home + "/.config/freedom" (when home is non-em
- `hcf_search_dirs_from_env` (function, `include/host_conf.h:38`) `void hcf_search_dirs_from_env(hcf_dirs *out);` - Pure. Fills out with, in order: env (when non-empty), home + "/.config/freedom" (when home is non-em
- `hcf_load_filter` (function, `include/host_conf.h:42`) `hb_set *hcf_load_filter(const hcf_dirs *dirs);` - block.conf (BLOCK) + allow.conf (ALLOW) from every directory, cumulative. Missing or * unreadable fi
- `hcf_load_allowlist` (function, `include/host_conf.h:46`) `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname);` - One file (js.conf, allow.conf, ...) from every directory as an ALLOW list. NULL only on * OOM or a N
- `FREEDOM_HOSTBLOCK_H` (macro, `include/hostblock.h:2`) `#define FREEDOM_HOSTBLOCK_H`
- `hb_set` (type_alias, `include/hostblock.h:29`) `typedef struct hb_set hb_set;` - caller reads the list files and passes their text in; this module parses them into hash tables and d
- `hb_list` (enum, `include/hostblock.h:32`)
- `hb_decision` (enum, `include/hostblock.h:37`)
- `hb_status` (enum, `include/hostblock.h:42`)
- `hb_new` (function, `include/hostblock.h:49`) `hb_set *hb_new(void);` - } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /*
- `hb_free` (function, `include/hostblock.h:52`) `void hb_free(hb_set *s);` - HB_ALLOW = 0,  /* the host may be contacted HB_BLOCK       /* the host is on the blocklist (and not
- `walked` (function, `include/hostblock.h:65`) `* walked (the host, then without its first label, ...): any suffix on the allowl`
- `hb_is_allowlisted` (function, `include/hostblock.h:75`) `int hb_is_allowlisted(const hb_set *s, const char *host);` - 1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0. Distinct f
- `hb_count` (function, `include/hostblock.h:85`) `size_t hb_count(const hb_set *s, hb_list list);` - Number of unique domains on the given list (for tests/diagnostics). 0 if s is * NULL.
- `FREEDOM_JSON_LITE_H` (macro, `include/json_lite.h:2`) `#define FREEDOM_JSON_LITE_H`
- `JSL_MAX_TEXT` (macro, `include/json_lite.h:18`) `#define JSL_MAX_TEXT`
- `JSL_MAX_NODES` (macro, `include/json_lite.h:19`) `#define JSL_MAX_NODES`
- `JSL_MAX_DEPTH` (macro, `include/json_lite.h:20`) `#define JSL_MAX_DEPTH`
- `JSL_COMMENTS` (macro, `include/json_lite.h:27`) `#define JSL_COMMENTS`
- `jsl_doc` (type_alias, `include/json_lite.h:28`) `typedef struct jsl_doc jsl_doc;` - becomes U+FFFD) and NUL-terminated; a decoded string may contain an embedded NUL only via \u0000, so

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 23
- Cross-boundary resolved imports (EXTRACTED): 10

## Connections

- [EXTRACTED] depends_on community 0 <-> 11 (strength 0.9): Extracted import edge crosses communities: gui/bui_window.h imports include/hostblock.h.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- Why do 19 file(s) lack file-level docs (e.g. `fuzz/fuzz_json_lite.c`)? What purpose do they serve?
- What would break if the most connected file in include: webext changed?
- Should include: webext be split, given cohesion 0.70?

## Sources

- `fuzz/fuzz_json_lite.c`
- `fuzz/fuzz_webext.c`
- `fuzz/fuzz_zip_read.c`
- `include/host_conf.h`
- `include/hostblock.h`
- `include/json_lite.h`
- `include/webext.h`
- `include/webext_store.h`
- `include/zip_read.h`
- `src/host_conf.c`
- `src/hostblock.c`
- `src/json_lite.c`
- `src/webext.c`
- `src/webext_store.c`
- `src/zip_read.c`
- `tests/test_host_conf.c`
- `tests/test_hostblock.c`
- `tests/test_json_lite.c`
- `tests/test_webext.c`
- `tests/test_zip_read.c`
