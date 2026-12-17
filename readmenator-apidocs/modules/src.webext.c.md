# `src/webext.c`

> Source: [src/webext.c:1](../../src/webext.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

--- small helpers ---

## Contents

- **Structs:** [`url_parts`](#url_parts), [`sbuf`](#sbuf)
- **Functions:** [`wx_path_ok`](#wx_path_ok), [`wx_match_pattern`](#wx_match_pattern), [`wx_glob`](#wx_glob), [`wx_cscript_applies`](#wx_cscript_applies), [`wx_manifest_free`](#wx_manifest_free), [`wx_ext_url`](#wx_ext_url), [`wx_manifest_parse`](#wx_manifest_parse), [`wx_i18n_expand`](#wx_i18n_expand), [`wx_buf_init`](#wx_buf_init), [`wx_buf_free`](#wx_buf_free), [`wx_buf_add`](#wx_buf_add), [`wx_buf_mark`](#wx_buf_mark), [`wx_buf_rollback`](#wx_buf_rollback), [`wx_buf_take`](#wx_buf_take), [`wx_bundle_ext_mask`](#wx_bundle_ext_mask), [`wx_bundle_decode`](#wx_bundle_decode), [`wx_js_program_ch`](#wx_js_program_ch), [`SLIT`](#slit), [`wx_js_program`](#wx_js_program)
- **Macros:** [`WX_MAX_PATTERN_LEN`](#wx_max_pattern_len), [`WX_MAX_PATH_LEN`](#wx_max_path_len), [`WX_ID_MAX`](#wx_id_max), [`WX_HDR`](#wx_hdr), [`WX_ITEM_HDR`](#wx_item_hdr), [`SLIT`](#slit)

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
    n_src_webext_c__wx_ext_url(["wx_ext_url"])
    n_src_webext_c__wx_path_ok(["wx_path_ok"])
    n_src_webext_c__wx_manifest_parse(["wx_manifest_parse"])
    n_src_webext_c__wx_manifest_free(["wx_manifest_free"])
    n_src_webext_c__wx_buf_take(["wx_buf_take"])
    n_src_webext_c__wx_buf_free(["wx_buf_free"])
    n_src_webext_c__wx_js_program_ch(["wx_js_program_ch"])
    n_src_webext_c__SLIT(["SLIT"])
    n_src_webext_c__SLIT_797(["SLIT"])
    n_src_webext_c__wx_js_program(["wx_js_program"])
    n_src_webext_c__WX_ITEM_HDR(["WX_ITEM_HDR"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webext_c__wx_match_pattern(["wx_match_pattern"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_include_json_lite_h__jsl_at["json_lite.jsl_at"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_len["json_lite.jsl_len"]
    n_include_json_lite_h__jsl_num["json_lite.jsl_num"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_json_lite_c__jsl_write["json_lite.jsl_write"]
    n_src_webext_c__wx_i18n_expand(["wx_i18n_expand"])
    n_src_webext_c__wx_buf_add(["wx_buf_add"])
    n_src_webext_c__wx_ext_url --> n_src_webext_c__wx_path_ok
    n_src_webext_c__wx_manifest_parse --> n_src_webext_c__wx_manifest_free
    n_src_webext_c__wx_buf_take --> n_src_webext_c__wx_buf_free
    n_src_webext_c__wx_js_program_ch --> n_src_webext_c__SLIT
    n_src_webext_c__SLIT_797 --> n_src_webext_c__SLIT
    n_src_webext_c__wx_js_program --> n_src_webext_c__wx_js_program_ch
    n_src_webext_c__WX_ITEM_HDR -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_c__wx_match_pattern -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_c__wx_ext_url -.-> n_src_css_color_c__strncmp
    n_src_webext_c__wx_ext_url -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_at
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_free
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_get
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_len
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_num
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_parse
    n_src_webext_c__wx_manifest_parse -.-> n_include_json_lite_h__jsl_root
    n_src_webext_c__wx_manifest_parse -.-> n_src_json_lite_c__jsl_type_of
    n_src_webext_c__wx_manifest_parse -.-> n_src_json_lite_c__jsl_write
    n_src_webext_c__wx_i18n_expand -.-> n_include_json_lite_h__jsl_free
    n_src_webext_c__wx_i18n_expand -.-> n_include_json_lite_h__jsl_parse
    n_src_webext_c__wx_i18n_expand -.-> n_src_css_color_c__strncmp
    n_src_webext_c__wx_i18n_expand -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_c__wx_buf_add -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="url_parts"></a>

### `url_parts`

`struct` | [src/webext.c:74](../../src/webext.c#L74)

```c
typedef struct url_parts
```

---

<a id="sbuf"></a>

### `sbuf`

`struct` | [src/webext.c:755](../../src/webext.c#L755)

```c
typedef struct sbuf { char *p; size_t n, cap; int bad; } sbuf;
```

---

## Functions

<a id="wx_path_ok"></a>

### `wx_path_ok`

`function` | [src/webext.c:55](../../src/webext.c#L55)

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

> **Inherited:** Documentation from [`wx_path_ok`](#wx_path_ok) (include/webext.h:88).

*Called by:* [`wx_ext_url`](#wx_ext_url)

---

<a id="wx_match_pattern"></a>

### `wx_match_pattern`

`function` | [src/webext.c:114](../../src/webext.c#L114)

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

> **Inherited:** Documentation from [`wx_match_pattern`](#wx_match_pattern) (include/webext.h:92).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="wx_glob"></a>

### `wx_glob`

`function` | [src/webext.c:161](../../src/webext.c#L161)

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

> **Inherited:** Documentation from [`wx_glob`](#wx_glob) (include/webext.h:95).

---

<a id="wx_cscript_applies"></a>

### `wx_cscript_applies`

`function` | [src/webext.c:182](../../src/webext.c#L182)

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

> **Inherited:** Documentation from [`wx_cscript_applies`](#wx_cscript_applies) (include/webext.h:99).

---

<a id="wx_manifest_free"></a>

### `wx_manifest_free`

`function` | [src/webext.c:279](../../src/webext.c#L279)

```c
void wx_manifest_free(wx_manifest *m)
```

Idempotent; leaves *m zeroed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `wx_manifest *` |  |  |

> **Inherited:** Documentation from [`wx_manifest_free`](#wx_manifest_free) (include/webext.h:79).

*Called by:* [`wx_manifest_parse`](#wx_manifest_parse)

---

<a id="wx_ext_url"></a>

### `wx_ext_url`

`function` | [src/webext.c:390](../../src/webext.c#L390)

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

> **Inherited:** Documentation from [`wx_ext_url`](#wx_ext_url) (include/webext.h:84).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wx_path_ok`](#wx_path_ok)

---

<a id="wx_manifest_parse"></a>

### `wx_manifest_parse`

`function` | [src/webext.c:417](../../src/webext.c#L417)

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

*Calls:* [`jsl_at`](include.json_lite.h.md#jsl_at), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`jsl_write`](src.json_lite.c.md#jsl_write), [`wx_manifest_free`](#wx_manifest_free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput), [`wxs_set_dynamic`](src.webext_store.c.md#wxs_set_dynamic)

---

<a id="wx_i18n_expand"></a>

### `wx_i18n_expand`

`function` | [src/webext.c:474](../../src/webext.c#L474)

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

> **Inherited:** Documentation from [`wx_i18n_expand`](#wx_i18n_expand) (include/webext.h:104).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`strncmp`](src.css_color.c.md#strncmp), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_buf_init"></a>

### `wx_buf_init`

`function` | [src/webext.c:508](../../src/webext.c#L508)

```c
void wx_buf_init(wx_buf *b)
```

Starts an empty bundle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wx_buf *` |  |  |

> **Inherited:** Documentation from [`wx_buf_init`](#wx_buf_init) (include/webext.h:115).

---

<a id="wx_buf_free"></a>

### `wx_buf_free`

`function` | [src/webext.c:510](../../src/webext.c#L510)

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

`function` | [src/webext.c:512](../../src/webext.c#L512)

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

> **Inherited:** Documentation from [`wx_buf_add`](#wx_buf_add) (include/webext.h:119).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wx_buf_mark"></a>

### `wx_buf_mark`

`function` | [src/webext.c:540](../../src/webext.c#L540)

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

> **Inherited:** Documentation from [`wx_buf_mark`](#wx_buf_mark) (include/webext.h:123).

---

<a id="wx_buf_rollback"></a>

### `wx_buf_rollback`

`function` | [src/webext.c:545](../../src/webext.c#L545)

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

`function` | [src/webext.c:551](../../src/webext.c#L551)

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

> **Inherited:** Documentation from [`wx_buf_take`](#wx_buf_take) (include/webext.h:128).

*Calls:* [`wx_buf_free`](#wx_buf_free)

---

<a id="wx_bundle_ext_mask"></a>

### `wx_bundle_ext_mask`

`function` | [src/webext.c:562](../../src/webext.c#L562)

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

> **Inherited:** Documentation from [`wx_bundle_ext_mask`](#wx_bundle_ext_mask) (include/webext.h:141).

---

<a id="wx_bundle_decode"></a>

### `wx_bundle_decode`

`function` | [src/webext.c:579](../../src/webext.c#L579)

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

<a id="wx_js_program_ch"></a>

### `wx_js_program_ch`

`function` | [src/webext.c:784](../../src/webext.c#L784)

```c
char *wx_js_program_ch(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, const char *chan, size_t *len)
```

wx_js_program whose code receives the messaging channel offered under the global `chan` (js_ext.h: an identifier, captured and deleted before anything else runs); NULL = none, the API then answers like Firefox with no receiver. run_at WX_RUN_BG builds the background.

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

> **Inherited:** Documentation from [`wx_js_program_ch`](#wx_js_program_ch) (include/webext.h:157).

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`SLIT`](#slit)

*Called by:* [`wx_js_program`](#wx_js_program)

---

<a id="slit"></a>

### `SLIT`

`function` | [src/webext.c:797](../../src/webext.c#L797)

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

<a id="wx_js_program"></a>

### `wx_js_program`

`function` | [src/webext.c:826](../../src/webext.c#L826)

```c
char *wx_js_program(const wx_item *items, size_t n, uint16_t ext, wx_run_at run_at, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `items` | `wx_item *` |  |  |
| `n` | `size_t` |  |  |
| `ext` | `uint16_t` |  |  |
| `run_at` | `wx_run_at` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`wx_js_program_ch`](#wx_js_program_ch)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webext.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="wx_max_pattern_len"></a>

### `WX_MAX_PATTERN_LEN`

`macro` | [src/webext.c:8](../../src/webext.c#L8)

```c
#define WX_MAX_PATTERN_LEN
```

---

<a id="wx_max_path_len"></a>

### `WX_MAX_PATH_LEN`

`macro` | [src/webext.c:9](../../src/webext.c#L9)

```c
#define WX_MAX_PATH_LEN
```

---

<a id="wx_id_max"></a>

### `WX_ID_MAX`

`macro` | [src/webext.c:10](../../src/webext.c#L10)

```c
#define WX_ID_MAX
```

---

<a id="wx_hdr"></a>

### `WX_HDR`

`macro` | [src/webext.c:11](../../src/webext.c#L11)

```c
#define WX_HDR
```

---

<a id="wx_item_hdr"></a>

### `WX_ITEM_HDR`

`macro` | [src/webext.c:12](../../src/webext.c#L12)

```c
#define WX_ITEM_HDR
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="slit"></a>

### `SLIT`

`macro` | [src/webext.c:773](../../src/webext.c#L773)

```c
#define SLIT(s, lit)
```

*Called by:* [`SLIT`](#slit), [`wx_js_program_ch`](#wx_js_program_ch)

---
