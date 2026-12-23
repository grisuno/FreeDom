# `include/webext.h`

> Source: [include/webext.h:1](../../include/webext.h#L1) | language `h` | coverage 56.5% | [API index](../index.md)

## Contents

- **Structs:** [`wx_list`](#wx_list), [`wx_cscript`](#wx_cscript), [`wx_manifest`](#wx_manifest), [`wx_buf`](#wx_buf), [`wx_item`](#wx_item)
- **Type Aliases:** [`exclude_globs`](#exclude_globs), [`manifest_version`](#manifest_version), [`kind`](#kind)
- **Functions:** [`wx_manifest_free`](#wx_manifest_free), [`wx_ext_url`](#wx_ext_url), [`wx_ext_canonical`](#wx_ext_canonical), [`wx_path_ok`](#wx_path_ok), [`wx_match_pattern`](#wx_match_pattern), [`wx_glob`](#wx_glob), [`wx_cscript_applies`](#wx_cscript_applies), [`wx_i18n_expand`](#wx_i18n_expand), [`wx_buf_init`](#wx_buf_init), [`wx_buf_add`](#wx_buf_add), [`wx_buf_mark`](#wx_buf_mark), [`wx_buf_rollback`](#wx_buf_rollback), [`wx_buf_take`](#wx_buf_take), [`wx_buf_free`](#wx_buf_free), [`wx_empty_bundle`](#wx_empty_bundle), [`wx_bundle_ext_mask`](#wx_bundle_ext_mask), [`inconsistency`](#inconsistency), [`page`](#page), [`wx_js_world`](#wx_js_world), [`wx_js_user_world`](#wx_js_user_world), [`WX_USER_GLOBAL`](#wx_user_global), [`chan`](#chan), [`wx_js_program_ch`](#wx_js_program_ch)
- **Macros:** [`WX_MAX_MANIFEST`](#wx_max_manifest), [`WX_MAX_SCRIPTS`](#wx_max_scripts), [`WX_MAX_PATTERNS`](#wx_max_patterns), [`WX_MAX_FILES`](#wx_max_files), [`WX_MAX_REGISTERED`](#wx_max_registered), [`WX_MAX_RULESETS`](#wx_max_rulesets), [`WX_MAX_DECLARED_RULESETS`](#wx_max_declared_rulesets), [`WX_MAX_FILE_BYTES`](#wx_max_file_bytes), [`WX_MAX_BUNDLE`](#wx_max_bundle), [`WX_MAX_ITEMS`](#wx_max_items), [`WX_MAX_EXTS`](#wx_max_exts), [`WX_MAX_TEXT_FIELD`](#wx_max_text_field), [`WX_URL_MAX`](#wx_url_max), [`WX_USER_GLOBAL`](#wx_user_global)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wx_list
    <<struct>> wx_list
    class exclude_globs
    <<type_alias>> exclude_globs
    class wx_cscript
    <<struct>> wx_cscript
    class manifest_version
    <<type_alias>> manifest_version
    class wx_manifest
    <<struct>> wx_manifest
    class wx_buf
    <<struct>> wx_buf
    class kind
    <<type_alias>> kind
    class wx_item
    <<struct>> wx_item
```

## Structs

<a id="wx_list"></a>

### `wx_list`

`struct` | [include/webext.h:48](../../include/webext.h#L48)

```c
typedef struct wx_list
```

---

<a id="wx_cscript"></a>

### `wx_cscript`

`struct` | [include/webext.h:54](../../include/webext.h#L54)

```c
typedef struct wx_cscript
```

One content_scripts entry.

---

<a id="wx_manifest"></a>

### `wx_manifest`

`struct` | [include/webext.h:64](../../include/webext.h#L64)

```c
typedef struct wx_manifest
```

---

<a id="wx_buf"></a>

### `wx_buf`

`struct` | [include/webext.h:132](../../include/webext.h#L132)

```c
typedef struct wx_buf
```

---

<a id="wx_item"></a>

### `wx_item`

`struct` | [include/webext.h:156](../../include/webext.h#L156)

```c
typedef struct wx_item
```

---

## Type Aliases

<a id="exclude_globs"></a>

### `exclude_globs`

`type_alias` | [include/webext.h:54](../../include/webext.h#L54)

```c
typedef struct wx_cscript { wx_list matches, exclude_matches, include_globs, exclude_globs;
```

One content_scripts entry.

---

<a id="manifest_version"></a>

### `manifest_version`

`type_alias` | [include/webext.h:63](../../include/webext.h#L63)

```c
typedef struct wx_manifest { int manifest_version;
```

---

<a id="kind"></a>

### `kind`

`type_alias` | [include/webext.h:155](../../include/webext.h#L155)

```c
typedef struct wx_item { wx_item_kind kind;
```

---

## Functions

<a id="wx_manifest_free"></a>

### `wx_manifest_free`

`function` | [include/webext.h:98](../../include/webext.h#L98)

```c
void wx_manifest_free(wx_manifest *m);
```

Idempotent; leaves *m zeroed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `wx_manifest *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="wx_ext_url"></a>

### `wx_ext_url`

`function` | [include/webext.h:103](../../include/webext.h#L103)

```c
int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap);
```

Splits moz-extension://<id>/<path>[?q][#f] (or chrome-extension://) into id and path; the id uses only the characters of a sanitized id, the path passes wx_path_ok.

0, or -1 (nothing written that the caller may use) when malformed or a buffer is too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `id` | `char *` |  |  |
| `id_cap` | `size_t` |  |  |
| `path` | `char *` |  |  |
| `path_cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_ext_applies`](src.webext_store.c.md#wxs_ext_applies), [`wxs_page_read`](src.webext_store.c.md#wxs_page_read)

---

<a id="wx_ext_canonical"></a>

### `wx_ext_canonical`

`function` | [include/webext.h:108](../../include/webext.h#L108)

```c
int wx_ext_canonical(const char *url, char *out, size_t cap);
```

The one spelling of an extension address: moz-extension://<id>/<path> with its query and fragment kept, where an extension passes its page what to show.

0, or -1 (out empty) when wx_ext_url refuses it, the tail holds a control character or a space, or out is too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wx_path_ok"></a>

### `wx_path_ok`

`function` | [include/webext.h:112](../../include/webext.h#L112)

```c
int wx_path_ok(const char *rel);
```

1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL, no leading '/', no '\\', no empty / "." / ".." component.

A leading "./" is allowed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rel` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`zr_open`](src.zip_read.c.md#zr_open)

---

<a id="wx_match_pattern"></a>

### `wx_match_pattern`

`function` | [include/webext.h:116](../../include/webext.h#L116)

```c
int wx_match_pattern(const char *pattern, const char *url);
```

1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern matches nothing.

The URL's fragment is ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pattern` | `char *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed)

---

<a id="wx_glob"></a>

### `wx_glob`

`function` | [include/webext.h:119](../../include/webext.h#L119)

```c
int wx_glob(const char *glob, const char *url);
```

1 when the whole url matches glob ('*' any run, '?' one byte).

Bounded work.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `glob` | `char *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput)

---

<a id="wx_cscript_applies"></a>

### `wx_cscript_applies`

`function` | [include/webext.h:123](../../include/webext.h#L123)

```c
int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame);
```

1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and is_frame is 0 or the entry has all_frames.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `wx_cscript *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput)

---

<a id="wx_i18n_expand"></a>

### `wx_i18n_expand`

`function` | [include/webext.h:128](../../include/webext.h#L128)

```c
char *wx_i18n_expand(const char *text, const char *messages, size_t mlen);
```

Replaces every __MSG_name__ in text with the message of that name from a messages.json document (name compared ASCII case-insensitively, as Chrome; unknown => "").

Returns a malloc'd string, or NULL on OOM / over WX_MAX_TEXT_FIELD. messages may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `messages` | `char *` |  |  |
| `mlen` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="wx_buf_init"></a>

### `wx_buf_init`

`function` | [include/webext.h:139](../../include/webext.h#L139)

```c
void wx_buf_init(wx_buf *b);
```

Starts an empty bundle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle), [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for), [`wxs_page_bundle`](src.webext_store.c.md#wxs_page_bundle)

---

<a id="wx_buf_add"></a>

### `wx_buf_add`

`function` | [include/webext.h:143](../../include/webext.h#L143)

```c
int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len);
```

Appends one item. -1 (bundle unchanged) when it would exceed WX_MAX_BUNDLE/WX_MAX_ITEMS, kind/run_at are invalid, or on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `kind` | `wx_item_kind` |  |  |
| `run_at` | `wx_run_at` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle), [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for), [`wxs_page_bundle`](src.webext_store.c.md#wxs_page_bundle)

---

<a id="wx_buf_mark"></a>

### `wx_buf_mark`

`function` | [include/webext.h:147](../../include/webext.h#L147)

```c
size_t wx_buf_mark(const wx_buf *b, uint32_t *count);
```

Size of the bundle as it stands (to roll back a partly added extension).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `count` | `uint32_t *` |  |  |

**Returns:** `size_t`

*Called by:* [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for)

---

<a id="wx_buf_rollback"></a>

### `wx_buf_rollback`

`function` | [include/webext.h:148](../../include/webext.h#L148)

```c
void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `mark` | `size_t` |  |  |
| `count` | `uint32_t` |  |  |

*Called by:* [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for)

---

<a id="wx_buf_take"></a>

### `wx_buf_take`

`function` | [include/webext.h:152](../../include/webext.h#L152)

```c
uint8_t *wx_buf_take(wx_buf *b, size_t *len);
```

Finalizes the header and hands out the bytes (malloc'd; *len their size).

NULL for an empty bundle or OOM. The buffer is reset either way.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle), [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for), [`wxs_page_bundle`](src.webext_store.c.md#wxs_page_bundle)

---

<a id="wx_buf_free"></a>

### `wx_buf_free`

`function` | [include/webext.h:154](../../include/webext.h#L154)

```c
void wx_buf_free(wx_buf *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_bg_bundle`](src.webext_store.c.md#wxs_bg_bundle), [`wxs_page_bundle`](src.webext_store.c.md#wxs_page_bundle)

---

<a id="wx_empty_bundle"></a>

### `wx_empty_bundle`

`function` | [include/webext.h:166](../../include/webext.h#L166)

```c
uint8_t *wx_empty_bundle(size_t *len);
```

A bundle with no item: nothing runs, but the page prepares for an injection later (js_world_prepare, spec/ext_inject.md). malloc'd; NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_bundle_for`](src.webext_store.c.md#wxs_bundle_for)

---

<a id="wx_bundle_ext_mask"></a>

### `wx_bundle_ext_mask`

`function` | [include/webext.h:169](../../include/webext.h#L169)

```c
uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n);
```

The extensions (bit = ext index < 64) a bundle carries a META for; 0 for anything malformed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uint64_t`

---

<a id="inconsistency"></a>

### `inconsistency`

`function` | [include/webext.h:172](../../include/webext.h#L172)

```c
* inconsistency (the bundle is then ignored whole). Every JS/CSS item's ext must have a * META item with the same ext. */ int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, s
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `whole` | `the bundle is then ignored` |  |  |

**Returns:** `*`

---

<a id="page"></a>

### `page`

`function` | [include/webext.h:179](../../include/webext.h#L179)

```c
* under that global of the page (js_ext.h: an identifier, taken and deleted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `identifier` | `js_ext.h: an` |  |  |
| `deleted` | `taken and` |  |  |

**Returns:** `* under that global of the`

---

<a id="wx_js_world"></a>

### `wx_js_world`

`function` | [include/webext.h:181](../../include/webext.h#L181)

```c
char *wx_js_world(const wx_item *meta, const char *chan, size_t *len);
```

The program that turns a fresh realm (js_world_open: the page's global is its __page) into the isolated world of the extension whose META item is meta: browser/chrome as globals, the page's platform names, none of the page's script (spec/webext.md 6). chan: the messaging channel offered under that global of the page (js_ext.h: an identifier, taken and deleted); NULL = none, the API then answers like Firefox with no receiver.

NULL on a bad argument or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `meta` | `wx_item *` |  |  |
| `chan` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput)

---

<a id="wx_js_user_world"></a>

### `wx_js_user_world`

`function` | [include/webext.h:185](../../include/webext.h#L185)

```c
char *wx_js_user_world(size_t *len);
```

The program that turns a fresh realm into the world of one user script: the page's platform names and unsafe access through wrappedJSObject, no browser/chrome.

NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="wx_user_global"></a>

### `WX_USER_GLOBAL`

`function` | [include/webext.h:188](../../include/webext.h#L188)

```c
* the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: * JSON. NULL on OOM. */ #define WX_USER_GLOBAL "__freedomUser" char *wx_js_user_begin(const char *metada
```

The program, run in the extension's isolated world, that tells userScripts.onBeforeScript about the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: JSON.

NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `deleted` | `taken and` |  |  |

**Returns:** `* the user world whose global is offered there as`

> **Inherited:** Documentation from [`WX_USER_GLOBAL`](#wx_user_global) (include/webext.h:190).

---

<a id="chan"></a>

### `chan`

`function` | [include/webext.h:194](../../include/webext.h#L194)

```c
* channel offered as chan (taken and deleted first). json: the object of the wire message "i" * (spec/ext_inject.md), parent-made. NULL on a bad argument or OOM. */ char *wx_js_inject_main(const char
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `first` | `taken and deleted` |  |  |

**Returns:** `*`

---

<a id="wx_js_program_ch"></a>

### `wx_js_program_ch`

`function` | [include/webext.h:202](../../include/webext.h#L202)

```c
char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len);
```

The program that opens a background (WX_RUN_BG) or the extension's own page (WX_RUN_PAGE): browser/chrome as globals.

The JS items of ext at run_at run after it, each a script of its own: joined, a "use strict" was no directive and [`this`](src.secure_fetch.c.md#this) was the window inside every function. NULL for any other phase, when there is no such item, no META, or on OOM. chan as above.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `items` | `wx_item *` |  |  |
| `n` | `size_t` |  |  |
| `ext` | `uint16_t` |  |  |
| `run_at` | `wx_run_at` |  |  |
| `chan` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="wx_max_manifest"></a>

### `WX_MAX_MANIFEST`

`macro` | [include/webext.h:18](../../include/webext.h#L18)

```c
#define WX_MAX_MANIFEST
```

---

<a id="wx_max_scripts"></a>

### `WX_MAX_SCRIPTS`

`macro` | [include/webext.h:19](../../include/webext.h#L19)

```c
#define WX_MAX_SCRIPTS
```

---

<a id="wx_max_patterns"></a>

### `WX_MAX_PATTERNS`

`macro` | [include/webext.h:20](../../include/webext.h#L20)

```c
#define WX_MAX_PATTERNS
```

---

<a id="wx_max_files"></a>

### `WX_MAX_FILES`

`macro` | [include/webext.h:21](../../include/webext.h#L21)

```c
#define WX_MAX_FILES
```

per list: ClearURLs lists 193 sites

---

<a id="wx_max_registered"></a>

### `WX_MAX_REGISTERED`

`macro` | [include/webext.h:22](../../include/webext.h#L22)

```c
#define WX_MAX_REGISTERED
```

---

<a id="wx_max_rulesets"></a>

### `WX_MAX_RULESETS`

`macro` `static` | [include/webext.h:23](../../include/webext.h#L23)

```c
#define WX_MAX_RULESETS
```

scripts registered at run time, per extension

---

<a id="wx_max_declared_rulesets"></a>

### `WX_MAX_DECLARED_RULESETS`

`macro` `static` | [include/webext.h:24](../../include/webext.h#L24)

```c
#define WX_MAX_DECLARED_RULESETS
```

enabled static rulesets per extension (Chrome's limit)

---

<a id="wx_max_file_bytes"></a>

### `WX_MAX_FILE_BYTES`

`macro` | [include/webext.h:25](../../include/webext.h#L25)

```c
#define WX_MAX_FILE_BYTES
```

declared static rulesets per extension (Chrome's limit)

---

<a id="wx_max_bundle"></a>

### `WX_MAX_BUNDLE`

`macro` | [include/webext.h:26](../../include/webext.h#L26)

```c
#define WX_MAX_BUNDLE
```

Return YouTube Dislike: one of 5 MiB

---

<a id="wx_max_items"></a>

### `WX_MAX_ITEMS`

`macro` | [include/webext.h:27](../../include/webext.h#L27)

```c
#define WX_MAX_ITEMS
```

---

<a id="wx_max_exts"></a>

### `WX_MAX_EXTS`

`macro` | [include/webext.h:28](../../include/webext.h#L28)

```c
#define WX_MAX_EXTS
```

---

<a id="wx_max_text_field"></a>

### `WX_MAX_TEXT_FIELD`

`macro` | [include/webext.h:29](../../include/webext.h#L29)

```c
#define WX_MAX_TEXT_FIELD
```

---

<a id="wx_url_max"></a>

### `WX_URL_MAX`

`macro` | [include/webext.h:30](../../include/webext.h#L30)

```c
#define WX_URL_MAX
```

---

<a id="wx_user_global"></a>

### `WX_USER_GLOBAL`

`macro` | [include/webext.h:190](../../include/webext.h#L190)

```c
#define WX_USER_GLOBAL
```

The program, run in the extension's isolated world, that tells userScripts.onBeforeScript about the user world whose global is offered there as WX_USER_GLOBAL (taken and deleted). metadata: JSON.

NULL on OOM.

---
