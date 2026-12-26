# `src/webext.c`

> Source: [src/webext.c:1](../../src/webext.c#L1) | language `c` | coverage 47.6% | [API index](../index.md)

--- small helpers ---

## Contents

- **Structs:** [`url_parts`](#url_parts), [`sbuf`](#sbuf)
- **Functions:** [`wx_locale_ok`](#wx_locale_ok), [`wx_path_ok`](#wx_path_ok), [`wx_match_pattern`](#wx_match_pattern), [`wx_glob`](#wx_glob), [`wx_cscript_applies`](#wx_cscript_applies), [`ok`](#ok), [`wx_cscripts_parse`](#wx_cscripts_parse), [`wx_manifest_free`](#wx_manifest_free), [`wx_ext_url`](#wx_ext_url), [`wx_ext_canonical`](#wx_ext_canonical), [`wx_manifest_parse`](#wx_manifest_parse), [`wx_i18n_expand`](#wx_i18n_expand), [`wx_buf_init`](#wx_buf_init), [`wx_buf_free`](#wx_buf_free), [`wx_buf_add`](#wx_buf_add), [`wx_buf_mark`](#wx_buf_mark), [`wx_buf_rollback`](#wx_buf_rollback), [`wx_buf_take`](#wx_buf_take), [`wx_empty_bundle`](#wx_empty_bundle), [`wx_bundle_ext_mask`](#wx_bundle_ext_mask), [`wx_bundle_decode`](#wx_bundle_decode), [`leads`](#leads), [`wx_js_world`](#wx_js_world), [`SLIT`](#slit), [`wx_js_user_world`](#wx_js_user_world), [`SLIT`](#slit), [`wx_js_user_begin`](#wx_js_user_begin), [`SLIT`](#slit), [`wx_js_inject_main`](#wx_js_inject_main), [`SLIT`](#slit), [`wx_js_program_ch`](#wx_js_program_ch), [`SLIT`](#slit)
- **Macros:** [`WX_MAX_PATTERN_LEN`](#wx_max_pattern_len), [`WX_MAX_PATH_LEN`](#wx_max_path_len), [`WX_ID_MAX`](#wx_id_max), [`WX_HDR`](#wx_hdr), [`WX_ITEM_HDR`](#wx_item_hdr), [`WX_RUN_INJECTION`](#wx_run_injection), [`SLIT`](#slit)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class url_parts
    <<struct>> url_parts
    class sbuf
    <<struct>> sbuf
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webext_c__wx_cscripts_parse(["wx_cscripts_parse"])
    n_src_webext_c__wx_manifest_free(["wx_manifest_free"])
    n_src_webext_c__wx_ext_url(["wx_ext_url"])
    n_src_webext_c__wx_path_ok(["wx_path_ok"])
    n_src_webext_c__wx_ext_canonical(["wx_ext_canonical"])
    n_src_webext_c__wx_manifest_parse(["wx_manifest_parse"])
    n_src_webext_c__wx_buf_take(["wx_buf_take"])
    n_src_webext_c__wx_buf_free(["wx_buf_free"])
    n_src_webext_c__wx_js_world(["wx_js_world"])
    n_src_webext_c__SLIT(["SLIT"])
    n_src_webext_c__SLIT_1084(["SLIT"])
    n_src_webext_c__wx_js_user_world(["wx_js_user_world"])
    n_src_webext_c__SLIT_1108(["SLIT"])
    n_src_webext_c__wx_js_user_begin(["wx_js_user_begin"])
    n_src_webext_c__SLIT_1120(["SLIT"])
    n_src_webext_c__wx_js_inject_main(["wx_js_inject_main"])
    n_src_webext_c__SLIT_1136(["SLIT"])
    n_src_webext_c__wx_js_program_ch(["wx_js_program_ch"])
    n_src_webext_c__SLIT_1163(["SLIT"])
    n_src_webext_c__WX_ITEM_HDR(["WX_ITEM_HDR"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_webext_c__wx_cscripts_parse --> n_src_webext_c__wx_manifest_free
    n_src_webext_c__wx_ext_url --> n_src_webext_c__wx_path_ok
    n_src_webext_c__wx_ext_canonical --> n_src_webext_c__wx_ext_url
    n_src_webext_c__wx_manifest_parse --> n_src_webext_c__wx_manifest_free
    n_src_webext_c__wx_manifest_parse --> n_src_webext_c__wx_path_ok
    n_src_webext_c__wx_buf_take --> n_src_webext_c__wx_buf_free
    n_src_webext_c__wx_js_world --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_1084 --> n_src_webext_c__SLIT
    n_src_webext_c__wx_js_user_world --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_1108 --> n_src_webext_c__SLIT
    n_src_webext_c__wx_js_user_begin --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_1120 --> n_src_webext_c__SLIT
    n_src_webext_c__wx_js_inject_main --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_1136 --> n_src_webext_c__SLIT
    n_src_webext_c__wx_js_program_ch --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_1163 --> n_src_webext_c__SLIT
    n_src_webext_c__WX_ITEM_HDR -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_c__wx_cscripts_parse -.-> n_include_json_lite_h__jsl_free
    n_src_webext_c__wx_cscripts_parse -.-> n_include_json_lite_h__jsl_parse
    n_src_webext_c__wx_cscripts_parse -.-> n_include_json_lite_h__jsl_root
    n_src_webext_c__wx_cscripts_parse -.-> n_src_json_lite_c__jsl_type_of
    n_src_webext_c__wx_ext_url -.-> n_src_css_color_c__strncmp
    n_src_webext_c__wx_ext_url -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_free
```

## Structs

<a id="url_parts"></a>

### `url_parts`

`struct` | [src/webext.c:85](../../src/webext.c#L85)

```c
typedef struct url_parts
```

---

<a id="sbuf"></a>

### `sbuf`

`struct` | [src/webext.c:1009](../../src/webext.c#L1009)

```c
typedef struct sbuf { char *p; size_t n, cap; int bad; } sbuf;
```

---

## Functions

<a id="wx_locale_ok"></a>

### `wx_locale_ok`

`function` | [src/webext.c:56](../../src/webext.c#L56)

```c
int wx_locale_ok(const char *s)
```

1 when s can name a directory of _locales/: letters, digits, '_' and '-', at most WX_LOCALE_MAX.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wx_locale_ok`](#wx_locale_ok) (include/webext.h:112).

---

<a id="wx_path_ok"></a>

### `wx_path_ok`

`function` | [src/webext.c:66](../../src/webext.c#L66)

```c
int wx_path_ok(const char *rel)
```

1 when rel is a safe relative path inside the extension: non-empty, <= 255 bytes, no NUL, no leading '/', no '\\', no empty / "." / ".." component.

A leading "./" is allowed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rel` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wx_path_ok`](#wx_path_ok) (include/webext.h:116).

*Called by:* [`wx_ext_url`](#wx_ext_url), [`wx_manifest_parse`](#wx_manifest_parse)

---

<a id="wx_match_pattern"></a>

### `wx_match_pattern`

`function` | [src/webext.c:125](../../src/webext.c#L125)

```c
int wx_match_pattern(const char *pattern, const char *url)
```

1 when url matches the match pattern (spec/webext.md section 4); a malformed pattern matches nothing.

The URL's fragment is ignored.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pattern` | `char *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wx_match_pattern`](#wx_match_pattern) (include/webext.h:120).

---

<a id="wx_glob"></a>

### `wx_glob`

`function` | [src/webext.c:172](../../src/webext.c#L172)

```c
int wx_glob(const char *glob, const char *url)
```

1 when the whole url matches glob ('*' any run, '?' one byte).

Bounded work.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `glob` | `char *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wx_glob`](#wx_glob) (include/webext.h:123).

---

<a id="wx_cscript_applies"></a>

### `wx_cscript_applies`

`function` | [src/webext.c:193](../../src/webext.c#L193)

```c
int wx_cscript_applies(const wx_cscript *cs, const char *url, int is_frame)
```

1 when entry cs injects into url (matches AND include_globs AND NOT excludes), and is_frame is 0 or the entry has all_frames.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `wx_cscript *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wx_cscript_applies`](#wx_cscript_applies) (include/webext.h:127).

---

<a id="ok"></a>

### `ok`

`function` | [src/webext.c:207](../../src/webext.c#L207)

```c
* 0 ok (absent key = empty list), -1 the entry must be dropped. */ _Static_assert(WX_MAX_FILES <= 32u, "one bit per file");
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` | `absent` | `empty list` |  |

**Returns:** `* 0`

---

<a id="wx_cscripts_parse"></a>

### `wx_cscripts_parse`

`function` | [src/webext.c:287](../../src/webext.c#L287)

```c
wx_status wx_cscripts_parse(const char *arr, size_t len, wx_manifest *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `arr` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `wx_manifest *` |  |  |

**Returns:** `wx_status`

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`wx_manifest_free`](#wx_manifest_free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_set_dynamic`](src.webext_store.c.md#wxs_set_dynamic)

---

<a id="wx_manifest_free"></a>

### `wx_manifest_free`

`function` | [src/webext.c:331](../../src/webext.c#L331)

```c
void wx_manifest_free(wx_manifest *m)
```

Idempotent; leaves *m zeroed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `wx_manifest *` |  |  |

> **Inherited:** Documentation from [`wx_manifest_free`](#wx_manifest_free) (include/webext.h:99).

*Called by:* [`wx_cscripts_parse`](#wx_cscripts_parse), [`wx_manifest_parse`](#wx_manifest_parse)

---

<a id="wx_ext_url"></a>

### `wx_ext_url`

`function` | [src/webext.c:454](../../src/webext.c#L454)

```c
int wx_ext_url(const char *url, char *id, size_t id_cap, char *path, size_t path_cap)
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

> **Inherited:** Documentation from [`wx_ext_url`](#wx_ext_url) (include/webext.h:104).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wx_path_ok`](#wx_path_ok)

*Called by:* [`wx_ext_canonical`](#wx_ext_canonical)

---

<a id="wx_ext_canonical"></a>

### `wx_ext_canonical`

`function` | [src/webext.c:481](../../src/webext.c#L481)

```c
int wx_ext_canonical(const char *url, char *out, size_t cap)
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

> **Inherited:** Documentation from [`wx_ext_canonical`](#wx_ext_canonical) (include/webext.h:109).

*Calls:* [`wx_ext_url`](#wx_ext_url)

---

<a id="wx_manifest_parse"></a>

### `wx_manifest_parse`

`function` | [src/webext.c:495](../../src/webext.c#L495)

```c
wx_status wx_manifest_parse(const char *text, size_t len, const char *fallback_id, wx_manifest *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `fallback_id` | `char *` |  |  |
| `out` | `wx_manifest *` |  |  |

**Returns:** `wx_status`

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_get_str`](include.json_lite.h.md#jsl_get_str), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`jsl_write`](src.json_lite.c.md#jsl_write), [`wx_manifest_free`](#wx_manifest_free), [`wx_path_ok`](#wx_path_ok)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`xi_check`](src.ext_install.c.md#xi_check)

---

<a id="wx_i18n_expand"></a>

### `wx_i18n_expand`

`function` | [src/webext.c:548](../../src/webext.c#L548)

```c
char *wx_i18n_expand(const char *text, const char *messages, size_t mlen)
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

> **Inherited:** Documentation from [`wx_i18n_expand`](#wx_i18n_expand) (include/webext.h:132).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_buf_init"></a>

### `wx_buf_init`

`function` | [src/webext.c:582](../../src/webext.c#L582)

```c
void wx_buf_init(wx_buf *b)
```

Starts an empty bundle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |

> **Inherited:** Documentation from [`wx_buf_init`](#wx_buf_init) (include/webext.h:143).

---

<a id="wx_buf_free"></a>

### `wx_buf_free`

`function` | [src/webext.c:584](../../src/webext.c#L584)

```c
void wx_buf_free(wx_buf *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |

*Called by:* [`wx_buf_take`](#wx_buf_take)

---

<a id="wx_buf_add"></a>

### `wx_buf_add`

`function` | [src/webext.c:586](../../src/webext.c#L586)

```c
int wx_buf_add(wx_buf *b, wx_item_kind kind, wx_run_at run_at, uint16_t ext, const char *data, size_t len)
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

> **Inherited:** Documentation from [`wx_buf_add`](#wx_buf_add) (include/webext.h:147).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_buf_mark"></a>

### `wx_buf_mark`

`function` | [src/webext.c:614](../../src/webext.c#L614)

```c
size_t wx_buf_mark(const wx_buf *b, uint32_t *count)
```

Size of the bundle as it stands (to roll back a partly added extension).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `count` | `uint32_t *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wx_buf_mark`](#wx_buf_mark) (include/webext.h:151).

---

<a id="wx_buf_rollback"></a>

### `wx_buf_rollback`

`function` | [src/webext.c:619](../../src/webext.c#L619)

```c
void wx_buf_rollback(wx_buf *b, size_t mark, uint32_t count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `mark` | `size_t` |  |  |
| `count` | `uint32_t` |  |  |

---

<a id="wx_buf_take"></a>

### `wx_buf_take`

`function` | [src/webext.c:625](../../src/webext.c#L625)

```c
uint8_t *wx_buf_take(wx_buf *b, size_t *len)
```

Finalizes the header and hands out the bytes (malloc'd; *len their size).

NULL for an empty bundle or OOM. The buffer is reset either way.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`wx_buf_take`](#wx_buf_take) (include/webext.h:156).

*Calls:* [`wx_buf_free`](#wx_buf_free)

---

<a id="wx_empty_bundle"></a>

### `wx_empty_bundle`

`function` | [src/webext.c:636](../../src/webext.c#L636)

```c
uint8_t *wx_empty_bundle(size_t *len)
```

A bundle with no item: nothing runs, but the page prepares for an injection later (js_world_prepare, spec/ext_inject.md). malloc'd; NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`wx_empty_bundle`](#wx_empty_bundle) (include/webext.h:170).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_bundle_ext_mask"></a>

### `wx_bundle_ext_mask`

`function` | [src/webext.c:645](../../src/webext.c#L645)

```c
uint64_t wx_bundle_ext_mask(const uint8_t *p, size_t n)
```

The extensions (bit = ext index < 64) a bundle carries a META for; 0 for anything malformed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uint64_t`

> **Inherited:** Documentation from [`wx_bundle_ext_mask`](#wx_bundle_ext_mask) (include/webext.h:173).

---

<a id="wx_bundle_decode"></a>

### `wx_bundle_decode`

`function` | [src/webext.c:662](../../src/webext.c#L662)

```c
int wx_bundle_decode(const uint8_t *p, size_t n, wx_item *items, size_t cap, size_t *count)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `items` | `wx_item *` |  |  |
| `cap` | `size_t` |  |  |
| `count` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`child_ext_decode`](src.tab_child_js.c.md#child_ext_decode)

---

<a id="leads"></a>

### `leads`

`function` | [src/webext.c:1041](../../src/webext.c#L1041)

```c
* page code leads (through .constructor) to the PAGE's Function, never to this global. */ static ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `constructor` | `through .` |  |  |

**Returns:** `* page code`

---

<a id="wx_js_world"></a>

### `wx_js_world`

`function` | [src/webext.c:1080](../../src/webext.c#L1080)

```c
char *wx_js_world(const wx_item *meta, const char *chan, size_t *len)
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

> **Inherited:** Documentation from [`wx_js_world`](#wx_js_world) (include/webext.h:185).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:1084](../../src/webext.c#L1084)

```c
SLIT(&s, "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `function` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="wx_js_user_world"></a>

### `wx_js_user_world`

`function` | [src/webext.c:1105](../../src/webext.c#L1105)

```c
char *wx_js_user_world(size_t *len)
```

The program that turns a fresh realm into the world of one user script: the page's platform names and unsafe access through wrappedJSObject, no browser/chrome.

NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wx_js_user_world`](#wx_js_user_world) (include/webext.h:189).

*Calls:* [`SLIT`](#slit)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:1108](../../src/webext.c#L1108)

```c
SLIT(&s, "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `function` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="wx_js_user_begin"></a>

### `wx_js_user_begin`

`function` | [src/webext.c:1116](../../src/webext.c#L1116)

```c
char *wx_js_user_begin(const char *metadata, size_t mlen, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `metadata` | `char *` |  |  |
| `mlen` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`SLIT`](#slit)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:1120](../../src/webext.c#L1120)

```c
SLIT(&s, "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `function` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="wx_js_inject_main"></a>

### `wx_js_inject_main`

`function` | [src/webext.c:1129](../../src/webext.c#L1129)

```c
char *wx_js_inject_main(const char *chan, uint64_t id, const char *json, size_t jlen, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `chan` | `char *` |  |  |
| `id` | `uint64_t` |  |  |
| `json` | `char *` |  |  |
| `jlen` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`SLIT`](#slit)

*Called by:* [`child_ext_inject`](src.tab_child_js.c.md#child_ext_inject)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:1136](../../src/webext.c#L1136)

```c
SLIT(&s, "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `function` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="wx_js_program_ch"></a>

### `wx_js_program_ch`

`function` | [src/webext.c:1149](../../src/webext.c#L1149)

```c
char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len)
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

> **Inherited:** Documentation from [`wx_js_program_ch`](#wx_js_program_ch) (include/webext.h:206).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:1163](../../src/webext.c#L1163)

```c
SLIT(&s, "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `function` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

---

## Macros

<a id="wx_max_pattern_len"></a>

### `WX_MAX_PATTERN_LEN`

`macro` | [src/webext.c:9](../../src/webext.c#L9)

```c
#define WX_MAX_PATTERN_LEN
```

---

<a id="wx_max_path_len"></a>

### `WX_MAX_PATH_LEN`

`macro` | [src/webext.c:10](../../src/webext.c#L10)

```c
#define WX_MAX_PATH_LEN
```

---

<a id="wx_id_max"></a>

### `WX_ID_MAX`

`macro` | [src/webext.c:11](../../src/webext.c#L11)

```c
#define WX_ID_MAX
```

---

<a id="wx_hdr"></a>

### `WX_HDR`

`macro` | [src/webext.c:12](../../src/webext.c#L12)

```c
#define WX_HDR
```

---

<a id="wx_item_hdr"></a>

### `WX_ITEM_HDR`

`macro` | [src/webext.c:13](../../src/webext.c#L13)

```c
#define WX_ITEM_HDR
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_run_injection"></a>

### `WX_RUN_INJECTION`

`macro` | [src/webext.c:701](../../src/webext.c#L701)

```c
#define WX_RUN_INJECTION
```

Runs one injection and answers "I" (spec/ext_inject.md).

The channel stays in the closure: in the page's own world the page sees the code, never ch.

---

<a id="slit"></a>

### `SLIT`

`macro` | [src/webext.c:1027](../../src/webext.c#L1027)

```c
#define SLIT(s, lit)
```

*Called by:* [`SLIT`](#slit), [`SLIT`](#slit), [`SLIT`](#slit), [`SLIT`](#slit), [`SLIT`](#slit), [`wx_js_inject_main`](#wx_js_inject_main), [`wx_js_program_ch`](#wx_js_program_ch), [`wx_js_user_begin`](#wx_js_user_begin), [`wx_js_user_world`](#wx_js_user_world), [`wx_js_world`](#wx_js_world)

---
