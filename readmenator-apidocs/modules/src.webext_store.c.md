# `src/webext_store.c`

> Source: [src/webext_store.c:1](../../src/webext_store.c#L1) | language `c` | coverage 58.5% | [API index](../index.md)

## Contents

- **Structs:** [`wxs_file`](#wxs_file), [`wxs_entry`](#wxs_entry), [`wxs_src`](#wxs_src), [`wxs_ext`](#wxs_ext), [`wxs_dyn`](#wxs_dyn), [`wxs_store`](#wxs_store)
- **Type Aliases:** [`dfd`](#dfd), [`m`](#m), [`m`](#m)
- **Functions:** [`wxs_is_disabled`](#wxs_is_disabled), [`wxs_load_root`](#wxs_load_root), [`wxs_load_dirs`](#wxs_load_dirs), [`wxs_count`](#wxs_count), [`wxs_id`](#wxs_id), [`wxs_name`](#wxs_name), [`wxs_bundle_for`](#wxs_bundle_for), [`wxs_styles`](#wxs_styles), [`wxs_ext_applies`](#wxs_ext_applies), [`wxs_manifest_json`](#wxs_manifest_json), [`wxs_set_dynamic`](#wxs_set_dynamic), [`wxs_net_decide`](#wxs_net_decide), [`wxs_redirect_body`](#wxs_redirect_body), [`wxs_mime_of`](#wxs_mime_of), [`wxs_net_rule_count`](#wxs_net_rule_count), [`wxs_set_net`](#wxs_set_net), [`wxs_free`](#wxs_free), [`wxs_ext_id`](#wxs_ext_id), [`wxs_read`](#wxs_read), [`wxs_bg_bundle`](#wxs_bg_bundle), [`wxs_ext_index`](#wxs_ext_index), [`wxs_popup`](#wxs_popup), [`wxs_options`](#wxs_options), [`wxs_page_bundle`](#wxs_page_bundle), [`wxs_page_read`](#wxs_page_read), [`wxs_bg_doc`](#wxs_bg_doc), [`wxs_apply_api`](#wxs_apply_api)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`WXS_MAX_RULES_FILE`](#wxs_max_rules_file), [`WXS_MAX_REDIRECTS`](#wxs_max_redirects), [`WXS_ID_CAP`](#wxs_id_cap)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wxs_file
    <<struct>> wxs_file
    class wxs_entry
    <<struct>> wxs_entry
    class dfd
    <<type_alias>> dfd
    class wxs_src
    <<struct>> wxs_src
    class m
    <<type_alias>> m
    class wxs_ext
    <<struct>> wxs_ext
    class m
    <<type_alias>> m
    class wxs_dyn
    <<struct>> wxs_dyn
    class wxs_store
    <<struct>> wxs_store
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webext_store_c__wxs_page_read(["wxs_page_read"])
    n_src_webext_store_c__wxs_ext_index(["wxs_ext_index"])
    n_src_webext_store_c__wxs_mime_of(["wxs_mime_of"])
    n_src_webext_store_c__wxs_read(["wxs_read"])
    n_src_webext_store_c__wxs_apply_api(["wxs_apply_api"])
    n_src_webext_store_c__wxs_set_dynamic(["wxs_set_dynamic"])
    n_src_webext_store_c__wxs_set_net(["wxs_set_net"])
    n_src_webext_store_c__wxs_is_disabled(["wxs_is_disabled"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_webext_store_c__wxs_bundle_for(["wxs_bundle_for"])
    n_include_webext_h__wx_buf_add["webext.wx_buf_add"]
    n_include_webext_h__wx_buf_init["webext.wx_buf_init"]
    n_include_webext_h__wx_buf_mark["webext.wx_buf_mark"]
    n_include_webext_h__wx_buf_rollback["webext.wx_buf_rollback"]
    n_include_webext_h__wx_buf_take["webext.wx_buf_take"]
    n_src_webext_store_c__wxs_ext_applies(["wxs_ext_applies"])
    n_include_webext_h__wx_ext_url["webext.wx_ext_url"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webext_c__wx_manifest_parse["webext.wx_manifest_parse"]
    n_src_webext_store_c__wxs_net_decide(["wxs_net_decide"])
    n_src_dnr_c__dnr_decide["dnr.dnr_decide"]
    n_src_webext_store_c__wxs_redirect_body(["wxs_redirect_body"])
    n_include_json_lite_h__jsl_first["json_lite.jsl_first"]
    n_src_webext_store_c__wxs_page_read --> n_src_webext_store_c__wxs_ext_index
    n_src_webext_store_c__wxs_page_read --> n_src_webext_store_c__wxs_mime_of
    n_src_webext_store_c__wxs_page_read --> n_src_webext_store_c__wxs_read
    n_src_webext_store_c__wxs_apply_api --> n_src_webext_store_c__wxs_set_dynamic
    n_src_webext_store_c__wxs_apply_api --> n_src_webext_store_c__wxs_set_net
    n_src_webext_store_c__wxs_is_disabled -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_add
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_init
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_mark
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_rollback
    n_src_webext_store_c__wxs_bundle_for -.-> n_include_webext_h__wx_buf_take
    n_src_webext_store_c__wxs_ext_applies -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_store_c__wxs_ext_applies -.-> n_include_webext_h__wx_ext_url
    n_src_webext_store_c__wxs_set_dynamic -.-> n_include_json_lite_h__jsl_free
    n_src_webext_store_c__wxs_set_dynamic -.-> n_include_json_lite_h__jsl_parse
    n_src_webext_store_c__wxs_set_dynamic -.-> n_include_json_lite_h__jsl_root
    n_src_webext_store_c__wxs_set_dynamic -.-> n_src_json_lite_c__jsl_type_of
    n_src_webext_store_c__wxs_set_dynamic -.-> n_src_wamr_glue_c__memcpy
    n_src_webext_store_c__wxs_set_dynamic -.-> n_src_webext_c__wx_manifest_parse
    n_src_webext_store_c__wxs_net_decide -.-> n_src_dnr_c__dnr_decide
    n_src_webext_store_c__wxs_redirect_body -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_store_c__wxs_mime_of -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_store_c__wxs_set_net -.-> n_gui_bui_tabs_c__strcmp
    n_src_webext_store_c__wxs_set_net -.-> n_include_json_lite_h__jsl_first
```

## Structs

<a id="wxs_file"></a>

### `wxs_file`

`struct` | [src/webext_store.c:21](../../src/webext_store.c#L21)

```c
typedef struct wxs_file
```

---

<a id="wxs_entry"></a>

### `wxs_entry`

`struct` | [src/webext_store.c:26](../../src/webext_store.c#L26)

```c
typedef struct wxs_entry
```

---

<a id="wxs_src"></a>

### `wxs_src`

`struct` | [src/webext_store.c:32](../../src/webext_store.c#L32)

```c
typedef struct wxs_src
```

Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip package (spec/webext.md section 8).

Every read goes through src_read.

---

<a id="wxs_ext"></a>

### `wxs_ext`

`struct` | [src/webext_store.c:37](../../src/webext_store.c#L37)

```c
typedef struct wxs_ext
```

---

<a id="wxs_dyn"></a>

### `wxs_dyn`

`struct` | [src/webext_store.c:60](../../src/webext_store.c#L60)

```c
typedef struct wxs_dyn
```

Content scripts an extension registered at run time (scripting.registerContentScripts): a second manifest-shaped layer, replaced whole under dmu (bundles are built on other threads).

---

<a id="wxs_store"></a>

### `wxs_store`

`struct` | [src/webext_store.c:66](../../src/webext_store.c#L66)

```c
struct wxs_store
```

---

## Type Aliases

<a id="dfd"></a>

### `dfd`

`type_alias` | [src/webext_store.c:32](../../src/webext_store.c#L32)

```c
typedef struct wxs_src { int dfd;
```

Where an extension's files come from: its directory, or the ZIP of a .xpi/.crx/.zip package (spec/webext.md section 8).

Every read goes through src_read.

---

<a id="m"></a>

### `m`

`type_alias` | [src/webext_store.c:36](../../src/webext_store.c#L36)

```c
typedef struct wxs_ext { wx_manifest m;
```

---

<a id="m"></a>

### `m`

`type_alias` | [src/webext_store.c:60](../../src/webext_store.c#L60)

```c
typedef struct wxs_dyn { wx_manifest m;
```

Content scripts an extension registered at run time (scripting.registerContentScripts): a second manifest-shaped layer, replaced whole under dmu (bundles are built on other threads).

---

## Functions

<a id="wxs_is_disabled"></a>

### `wxs_is_disabled`

`function` | [src/webext_store.c:392](../../src/webext_store.c#L392)

```c
int wxs_is_disabled(const char *name)
```

An entry of the extensions directory with this suffix is installed but switched off * (about:preferences renames it): it is not loaded. define WXS_DISABLED_EXT ".disabled"

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_is_disabled`](#wxs_is_disabled) (include/webext_store.h:31).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="wxs_load_root"></a>

### `wxs_load_root`

`function` | [src/webext_store.c:411](../../src/webext_store.c#L411)

```c
wxs_store *wxs_load_root(const char *root)
```

Loads every extension under root (a directory whose subdirectories are extensions), in name order.

A broken extension is skipped (a line on stderr), never fatal. NULL only on OOM or root == NULL; a missing root gives an empty store.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `char *` |  |  |

**Returns:** `wxs_store *`

> **Inherited:** Documentation from [`wxs_load_root`](#wxs_load_root) (include/webext_store.h:26).

---

<a id="wxs_load_dirs"></a>

### `wxs_load_dirs`

`function` | [src/webext_store.c:419](../../src/webext_store.c#L419)

```c
wxs_store *wxs_load_dirs(const hcf_dirs *dirs)
```

Loads <d>/extensions for every directory of dirs (first wins on a repeated id).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |

**Returns:** `wxs_store *`

> **Inherited:** Documentation from [`wxs_load_dirs`](#wxs_load_dirs) (include/webext_store.h:34).

---

<a id="wxs_count"></a>

### `wxs_count`

`function` | [src/webext_store.c:432](../../src/webext_store.c#L432)

```c
size_t wxs_count(const wxs_store *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_id"></a>

### `wxs_id`

`function` `const` | [src/webext_store.c:433](../../src/webext_store.c#L433)

```c
const char *wxs_id(const wxs_store *s, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_name"></a>

### `wxs_name`

`function` `const` | [src/webext_store.c:434](../../src/webext_store.c#L434)

```c
const char *wxs_name(const wxs_store *s, size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_bundle_for"></a>

### `wxs_bundle_for`

`function` | [src/webext_store.c:454](../../src/webext_store.c#L454)

```c
uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len)
```

The bundle for a load of url (is_frame: an iframe document).

NULL (*len 0) when no extension applies. malloc'd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`wxs_bundle_for`](#wxs_bundle_for) (include/webext_store.h:42).

*Calls:* [`wx_buf_add`](include.webext.h.md#wx_buf_add), [`wx_buf_init`](include.webext.h.md#wx_buf_init), [`wx_buf_mark`](include.webext.h.md#wx_buf_mark), [`wx_buf_rollback`](include.webext.h.md#wx_buf_rollback), [`wx_buf_take`](include.webext.h.md#wx_buf_take)

---

<a id="wxs_styles"></a>

### `wxs_styles`

`function` | [src/webext_store.c:475](../../src/webext_store.c#L475)

```c
int wxs_styles(const wxs_store *s, const char *url, int is_frame)
```

1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open the page's presentation, never its network (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_styles`](#wxs_styles) (include/webext_store.h:46).

---

<a id="wxs_ext_applies"></a>

### `wxs_ext_applies`

`function` | [src/webext_store.c:486](../../src/webext_store.c#L486)

```c
int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame)
```

1 when extension ext injects at least one content script (manifest or registered) into a document at url: the parent's own test of who may speak for ext from that window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_ext_applies`](#wxs_ext_applies) (include/webext_store.h:92).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`wx_ext_url`](include.webext.h.md#wx_ext_url)

---

<a id="wxs_manifest_json"></a>

### `wxs_manifest_json`

`function` `const` | [src/webext_store.c:498](../../src/webext_store.c#L498)

```c
const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len)
```

ext's manifest as canonical JSON (borrowed), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_manifest_json`](#wxs_manifest_json) (include/webext_store.h:95).

---

<a id="wxs_set_dynamic"></a>

### `wxs_set_dynamic`

`function` | [src/webext_store.c:505](../../src/webext_store.c#L505)

```c
int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len)
```

Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with scripts, a JSON array in the manifest's content_scripts shape; their files are read now from the package.

Later wxs_bundle_for/wxs_styles include them. 0, or -1 (nothing changed). Thread-safe against bundle building.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `scripts` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_set_dynamic`](#wxs_set_dynamic) (include/webext_store.h:88).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wx_manifest_parse`](src.webext.c.md#wx_manifest_parse)

*Called by:* [`wxs_apply_api`](#wxs_apply_api)

---

<a id="wxs_net_decide"></a>

### `wxs_net_decide`

`function` | [src/webext_store.c:557](../../src/webext_store.c#L557)

```c
dnr_result wxs_net_decide(const wxs_store *s, const char *url, const char *initiator, int dest, const char *method)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `initiator` | `char *` |  |  |
| `dest` | `int` |  |  |
| `method` | `char *` |  |  |

**Returns:** `dnr_result`

*Calls:* [`dnr_decide`](src.dnr.c.md#dnr_decide)

*Called by:* [`prepare_fetch`](gui.bui_load.c.md#prepare_fetch), [`ws_apply_ops`](gui.bui_nav.c.md#ws_apply_ops), [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max), [`gets`](src.freedom.c.md#gets)

---

<a id="wxs_redirect_body"></a>

### `wxs_redirect_body`

`function` `const` | [src/webext_store.c:567](../../src/webext_store.c#L567)

```c
const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len)
```

The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL when the extension does not ship that file.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `int` |  |  |
| `path` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_redirect_body`](#wxs_redirect_body) (include/webext_store.h:55).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

---

<a id="wxs_mime_of"></a>

### `wxs_mime_of`

`function` `const` | [src/webext_store.c:580](../../src/webext_store.c#L580)

```c
const char *wxs_mime_of(const char *path)
```

The Content-Type a redirect target is served with, by its file extension.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_mime_of`](#wxs_mime_of) (include/webext_store.h:58).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

*Called by:* [`wxs_page_read`](#wxs_page_read)

---

<a id="wxs_net_rule_count"></a>

### `wxs_net_rule_count`

`function` | [src/webext_store.c:596](../../src/webext_store.c#L596)

```c
size_t wxs_net_rule_count(const wxs_store *s)
```

Number of network rules the extensions brought.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wxs_net_rule_count`](#wxs_net_rule_count) (include/webext_store.h:75).

---

<a id="wxs_set_net"></a>

### `wxs_set_net`

`function` | [src/webext_store.c:605](../../src/webext_store.c#L605)

```c
int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len)
```

Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets whose ids are in enabled_ids (a JSON array of strings) plus rules (a JSON array of dynamic and session rules).

Rebuilds the engine and swaps it in; concurrent wxs_net_decide calls see the old or the new engine, never a partial one. An extension without the DNR permission keeps no rules. Returns 0, or -1 (unknown ruleset id, bad JSON, OOM) with nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `enabled_ids` | `char *` |  |  |
| `ids_len` | `size_t` |  |  |
| `rules` | `char *` |  |  |
| `rules_len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_set_net`](#wxs_set_net) (include/webext_store.h:65).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`wxs_apply_api`](#wxs_apply_api)

---

<a id="wxs_free"></a>

### `wxs_free`

`function` | [src/webext_store.c:651](../../src/webext_store.c#L651)

```c
void wxs_free(wxs_store *s)
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

> **Inherited:** Documentation from [`wxs_free`](#wxs_free) (include/webext_store.h:78).

---

<a id="wxs_ext_id"></a>

### `wxs_ext_id`

`function` `const` | [src/webext_store.c:663](../../src/webext_store.c#L663)

```c
const char *wxs_ext_id(const wxs_store *s, size_t ext)
```

The id of extension ext, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_ext_id`](#wxs_ext_id) (include/webext_store.h:105).

---

<a id="wxs_read"></a>

### `wxs_read`

`function` | [src/webext_store.c:667](../../src/webext_store.c#L667)

```c
char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `path` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`wxs_page_read`](#wxs_page_read)

---

<a id="wxs_bg_bundle"></a>

### `wxs_bg_bundle`

`function` | [src/webext_store.c:676](../../src/webext_store.c#L676)

```c
uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Calls:* [`wx_buf_add`](include.webext.h.md#wx_buf_add), [`wx_buf_free`](include.webext.h.md#wx_buf_free), [`wx_buf_init`](include.webext.h.md#wx_buf_init), [`wx_buf_take`](include.webext.h.md#wx_buf_take)

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="wxs_ext_index"></a>

### `wxs_ext_index`

`function` | [src/webext_store.c:693](../../src/webext_store.c#L693)

```c
size_t wxs_ext_index(const wxs_store *s, const char *id)
```

Extension pages (spec/ext_pages.md).

The index of the extension with that id, or (size_t)-1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wxs_ext_index`](#wxs_ext_index) (include/webext_store.h:112).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp)

*Called by:* [`wxs_page_read`](#wxs_page_read)

---

<a id="wxs_popup"></a>

### `wxs_popup`

`function` `const` | [src/webext_store.c:700](../../src/webext_store.c#L700)

```c
const char *wxs_popup(const wxs_store *s, size_t ext)
```

The extension's popup / options page path, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_popup`](#wxs_popup) (include/webext_store.h:115).

---

<a id="wxs_options"></a>

### `wxs_options`

`function` `const` | [src/webext_store.c:704](../../src/webext_store.c#L704)

```c
const char *wxs_options(const wxs_store *s, size_t ext)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_page_bundle"></a>

### `wxs_page_bundle`

`function` | [src/webext_store.c:708](../../src/webext_store.c#L708)

```c
uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, size_t *len)
```

The worker bundle of one of ext's own pages: META + the API as globals at WX_RUN_PAGE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

> **Inherited:** Documentation from [`wxs_page_bundle`](#wxs_page_bundle) (include/webext_store.h:119).

*Calls:* [`wx_buf_add`](include.webext.h.md#wx_buf_add), [`wx_buf_free`](include.webext.h.md#wx_buf_free), [`wx_buf_init`](include.webext.h.md#wx_buf_init), [`wx_buf_take`](include.webext.h.md#wx_buf_take)

---

<a id="wxs_page_read"></a>

### `wxs_page_read`

`function` | [src/webext_store.c:723](../../src/webext_store.c#L723)

```c
char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime)
```

What the parent serves to the page at page_url when it asks for url: a file of the page's OWN extension package, and only when page_url is itself that extension's page.

Anything else (network, another extension, a web page asking) is NULL. *mime is a static string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `page_url` | `char *` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t *` |  |  |
| `mime` | `char **` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_page_read`](#wxs_page_read) (include/webext_store.h:124).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`url_has_scheme`](include.url.h.md#url_has_scheme), [`url_is_extension`](include.url.h.md#url_is_extension), [`wx_ext_url`](include.webext.h.md#wx_ext_url), [`url_resolve_extension`](src.url.c.md#url_resolve_extension), [`wxs_ext_index`](#wxs_ext_index), [`wxs_mime_of`](#wxs_mime_of), [`wxs_read`](#wxs_read)

---

<a id="wxs_bg_doc"></a>

### `wxs_bg_doc`

`function` | [src/webext_store.c:741](../../src/webext_store.c#L741)

```c
char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len)
```

The generated background page of extension ext: a blank document, plus one module script per background file when the background is an ES module (loaded from moz-extension://<id>/...).

Owned; NULL on OOM or a bad index.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wxs_bg_doc`](#wxs_bg_doc) (include/webext_store.h:102).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wxs_apply_api"></a>

### `wxs_apply_api`

`function` | [src/webext_store.c:774](../../src/webext_store.c#L774)

```c
int wxs_apply_api(wxs_store *s, const xa_state *api, size_t ext, const xa_result *res)
```

Applies what an ext_api call changed to the store: registered content scripts (later loads carry them) and network rules (the next request sees them).

0, or -1 if a part failed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `api` | `xa_state *` |  |  |
| `ext` | `size_t` |  |  |
| `res` | `xa_result *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wxs_apply_api`](#wxs_apply_api) (include/webext_store.h:72).

*Calls:* [`xa_net_state`](include.ext_api.h.md#xa_net_state), [`xa_scripts_manifest`](include.ext_api.h.md#xa_scripts_manifest), [`wxs_set_dynamic`](#wxs_set_dynamic), [`wxs_set_net`](#wxs_set_net)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/webext_store.c:1](../../src/webext_store.c#L1)

```c
#define _GNU_SOURCE
```

---

<a id="wxs_max_rules_file"></a>

### `WXS_MAX_RULES_FILE`

`macro` | [src/webext_store.c:54](../../src/webext_store.c#L54)

```c
#define WXS_MAX_RULES_FILE
```

---

<a id="wxs_max_redirects"></a>

### `WXS_MAX_REDIRECTS`

`macro` | [src/webext_store.c:55](../../src/webext_store.c#L55)

```c
#define WXS_MAX_REDIRECTS
```

---

<a id="wxs_id_cap"></a>

### `WXS_ID_CAP`

`macro` | [src/webext_store.c:56](../../src/webext_store.c#L56)

```c
#define WXS_ID_CAP
```

---
