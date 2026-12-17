# `src/ext_api.c`

> Source: [src/ext_api.c:1](../../src/ext_api.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`xb`](#xb), [`xa_kv`](#xa_kv), [`xa_area`](#xa_area), [`xa_sl`](#xa_sl), [`xa_cs`](#xa_cs), [`xa_rule`](#xa_rule), [`xa_rules`](#xa_rules), [`xa_ext`](#xa_ext), [`xa_tabrec`](#xa_tabrec), [`xa_state`](#xa_state)
- **Type Aliases:** [`id`](#id), [`on`](#on), [`id`](#id)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_set_tabs`](#xa_set_tabs), [`xa_grant_active_tab`](#xa_grant_active_tab), [`xa_call`](#xa_call), [`xa_wire`](#xa_wire), [`xa_inject_message`](#xa_inject_message), [`xa_result_free`](#xa_result_free), [`xa_scripts_manifest`](#xa_scripts_manifest), [`xa_net_state`](#xa_net_state), [`xa_storage_dump`](#xa_storage_dump), [`xa_storage_restore`](#xa_storage_restore)
- **Macros:** [`XA_IMG_MAGIC`](#xa_img_magic)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xb
    <<struct>> xb
    class xa_kv
    <<struct>> xa_kv
    class xa_area
    <<struct>> xa_area
    class xa_sl
    <<struct>> xa_sl
    class xa_cs
    <<struct>> xa_cs
    class id
    <<type_alias>> id
    class xa_rule
    <<struct>> xa_rule
    class xa_rules
    <<struct>> xa_rules
    class on
    <<type_alias>> on
    class xa_ext
    <<struct>> xa_ext
    class id
    <<type_alias>> id
    class xa_tabrec
    <<struct>> xa_tabrec
    class xa_state
    <<struct>> xa_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_api_c__xa_free(["xa_free"])
    n_src_ext_api_c__xa_set_tabs(["xa_set_tabs"])
    n_src_ext_api_c__xa_call(["xa_call"])
    n_src_ext_api_c__xa_result_free(["xa_result_free"])
    n_src_ext_api_c__xa_wire(["xa_wire"])
    n_src_ext_api_c__xa_add_ext(["xa_add_ext"])
    n_include_json_lite_h__jsl_first["json_lite.jsl_first"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_len["json_lite.jsl_len"]
    n_include_json_lite_h__jsl_next["json_lite.jsl_next"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_json_lite_h__jsl_str["json_lite.jsl_str"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_include_json_lite_h__jsl_at["json_lite.jsl_at"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_api_c__xa_inject_message(["xa_inject_message"])
    n_src_css_nest_c__put_357["css_nest.put"]
    n_src_ext_api_c__xa_scripts_manifest(["xa_scripts_manifest"])
    n_src_ext_api_c__xa_net_state(["xa_net_state"])
    n_src_ext_api_c__xa_free --> n_src_ext_api_c__xa_set_tabs
    n_src_ext_api_c__xa_call --> n_src_ext_api_c__xa_result_free
    n_src_ext_api_c__xa_wire --> n_src_ext_api_c__xa_call
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_first
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_free
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_get
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_len
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_next
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_parse
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_root
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_str
    n_src_ext_api_c__xa_add_ext -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_api_c__xa_call -.-> n_gui_bui_tabs_c__strcmp
    n_src_ext_api_c__xa_call -.-> n_include_json_lite_h__jsl_at
    n_src_ext_api_c__xa_call -.-> n_include_json_lite_h__jsl_free
    n_src_ext_api_c__xa_call -.-> n_include_json_lite_h__jsl_parse
    n_src_ext_api_c__xa_call -.-> n_include_json_lite_h__jsl_root
    n_src_ext_api_c__xa_call -.-> n_include_json_lite_h__jsl_str
    n_src_ext_api_c__xa_call -.-> n_src_css_color_c__strncmp
    n_src_ext_api_c__xa_call -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_api_c__xa_wire -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_api_c__xa_inject_message -.-> n_src_css_nest_c__put_357
    n_src_ext_api_c__xa_scripts_manifest -.-> n_src_css_nest_c__put_357
    n_src_ext_api_c__xa_net_state -.-> n_src_css_nest_c__put_357
```

## Structs

<a id="xb"></a>

### `xb`

`struct` | [src/ext_api.c:17](../../src/ext_api.c#L17)

```c
typedef struct xb { char *p; size_t n, cap; int bad; } xb;
```

---

<a id="xa_kv"></a>

### `xa_kv`

`struct` | [src/ext_api.c:51](../../src/ext_api.c#L51)

```c
typedef struct xa_kv { char *key; size_t klen; char *val; size_t vlen; } xa_kv;
```

---

<a id="xa_area"></a>

### `xa_area`

`struct` | [src/ext_api.c:52](../../src/ext_api.c#L52)

```c
typedef struct xa_area { xa_kv *v; size_t n, cap, bytes; } xa_area;
```

---

<a id="xa_sl"></a>

### `xa_sl`

`struct` | [src/ext_api.c:53](../../src/ext_api.c#L53)

```c
typedef struct xa_sl { char **v; size_t n; } xa_sl;
```

---

<a id="xa_cs"></a>

### `xa_cs`

`struct` | [src/ext_api.c:55](../../src/ext_api.c#L55)

```c
typedef struct xa_cs
```

---

<a id="xa_rule"></a>

### `xa_rule`

`struct` | [src/ext_api.c:62](../../src/ext_api.c#L62)

```c
typedef struct xa_rule { long id; char *json; size_t len; } xa_rule;
```

---

<a id="xa_rules"></a>

### `xa_rules`

`struct` | [src/ext_api.c:63](../../src/ext_api.c#L63)

```c
typedef struct xa_rules { xa_rule *v; size_t n; } xa_rules;
```

---

<a id="xa_ext"></a>

### `xa_ext`

`struct` | [src/ext_api.c:65](../../src/ext_api.c#L65)

```c
typedef struct xa_ext
```

---

<a id="xa_tabrec"></a>

### `xa_tabrec`

`struct` | [src/ext_api.c:78](../../src/ext_api.c#L78)

```c
typedef struct xa_tabrec { uint32_t id; int index, active; char *url, *title; } xa_tabrec;
```

---

<a id="xa_state"></a>

### `xa_state`

`struct` | [src/ext_api.c:80](../../src/ext_api.c#L80)

```c
struct xa_state { xa_ext e[XA_MAX_EXTS]; xa_tabrec *tabs; size_t ntabs; };
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:61](../../src/ext_api.c#L61)

```c
typedef struct xa_rule { long id;
```

---

<a id="on"></a>

### `on`

`type_alias` | [src/ext_api.c:64](../../src/ext_api.c#L64)

```c
typedef struct xa_ext { int on;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:77](../../src/ext_api.c#L77)

```c
typedef struct xa_tabrec { uint32_t id;
```

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [src/ext_api.c:166](../../src/ext_api.c#L166)

```c
xa_state *xa_new(void)
```

**Returns:** `xa_state *`

---

<a id="xa_free"></a>

### `xa_free`

`function` | [src/ext_api.c:168](../../src/ext_api.c#L168)

```c
void xa_free(xa_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |

*Calls:* [`xa_set_tabs`](#xa_set_tabs)

---

<a id="xa_add_ext"></a>

### `xa_add_ext`

`function` | [src/ext_api.c:180](../../src/ext_api.c#L180)

```c
int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)
```

Declares extension ext from its manifest JSON.

0, or -1 (bad index, bad JSON, OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `manifest` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_add_ext`](#xa_add_ext) (include/ext_api.h:72).

*Calls:* [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

<a id="xa_set_tabs"></a>

### `xa_set_tabs`

`function` | [src/ext_api.c:974](../../src/ext_api.c#L974)

```c
int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)
```

The window's tabs now, for tabs.query/tabs.get (replaces the previous list).

0, or -1 (OOM, more than XA_MAX_TABS: nothing changed).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `t` | `xa_tab *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_set_tabs`](#xa_set_tabs) (include/ext_api.h:109).

*Called by:* [`xa_free`](#xa_free)

---

<a id="xa_grant_active_tab"></a>

### `xa_grant_active_tab`

`function` | [src/ext_api.c:994](../../src/ext_api.c#L994)

```c
int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)
```

activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab [`id`](#id) (a uid of the last xa_set_tabs).

With the "activeTab" permission, ext sees that tab's url/title while the tab stays on the URL it had then; one grant per extension. 0, or -1 (no such tab, bad args). Without the permission it grants nothing and returns 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `id` | `uint32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_grant_active_tab`](#xa_grant_active_tab) (include/ext_api.h:115).

---

<a id="xa_call"></a>

### `xa_call`

`function` | [src/ext_api.c:1010](../../src/ext_api.c#L1010)

```c
int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)
```

Runs one call.

0 with *out filled (answer or error), -1 on OOM / no such extension (out has nothing to free).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `call` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xa_result *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_call`](#xa_call) (include/ext_api.h:76).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`jsl_at`](include.json_lite.h.md#jsl_at), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`strncmp`](src.css_color.c.md#strncmp), [`xa_result_free`](#xa_result_free), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

*Called by:* [`xa_wire`](#xa_wire)

---

<a id="xa_wire"></a>

### `xa_wire`

`function` | [src/ext_api.c:1046](../../src/ext_api.c#L1046)

```c
int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen, xa_result *res)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `reply` | `char **` |  |  |
| `rlen` | `size_t *` |  |  |
| `res` | `xa_result *` |  |  |

**Returns:** `int`

*Calls:* [`xa_call`](#xa_call), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput)

---

<a id="xa_inject_message"></a>

### `xa_inject_message`

`function` | [src/ext_api.c:1090](../../src/ext_api.c#L1090)

```c
char *xa_inject_message(int css, const char *text, size_t len, size_t *out_len)
```

The wire message that makes a window run an injection: "e\t0\t{"css":0|1|2,"code":"..."}" (2: user origin, taken by the worker itself, never by page-reachable code). malloc'd; NULL on OOM or when text exceeds XA_MAX_INJECT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `int` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xa_inject_message`](#xa_inject_message) (include/ext_api.h:90).

*Calls:* [`put`](src.css_nest.c.md#put)

---

<a id="xa_result_free"></a>

### `xa_result_free`

`function` | [src/ext_api.c:1102](../../src/ext_api.c#L1102)

```c
void xa_result_free(xa_result *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `xa_result *` |  |  |

*Called by:* [`xa_call`](#xa_call)

---

<a id="xa_scripts_manifest"></a>

### `xa_scripts_manifest`

`function` | [src/ext_api.c:1112](../../src/ext_api.c#L1112)

```c
char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)
```

ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON array (owned; "[]" when none).

For the store's dynamic layer. NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xa_scripts_manifest`](#xa_scripts_manifest) (include/ext_api.h:94).

*Calls:* [`put`](src.css_nest.c.md#put)

---

<a id="xa_net_state"></a>

### `xa_net_state`

`function` | [src/ext_api.c:1125](../../src/ext_api.c#L1125)

```c
int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `ids` | `char **` |  |  |
| `ids_len` | `size_t *` |  |  |
| `rules` | `char **` |  |  |
| `rules_len` | `size_t *` |  |  |

**Returns:** `int`

*Calls:* [`put`](src.css_nest.c.md#put)

---

<a id="xa_storage_dump"></a>

### `xa_storage_dump`

`function` | [src/ext_api.c:1170](../../src/ext_api.c#L1170)

```c
uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Calls:* [`put`](src.css_nest.c.md#put)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`ext_storage_flush`](gui.bui_ext.c.md#ext_storage_flush)

---

<a id="xa_storage_restore"></a>

### `xa_storage_restore`

`function` | [src/ext_api.c:1193](../../src/ext_api.c#L1193)

```c
int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)
```

Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it (known area, key without NUL and not repeated, value is JSON, quotas).

0, or -1 with nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `img` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_storage_restore`](#xa_storage_restore) (include/ext_api.h:105).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse)

---

## Macros

<a id="xa_img_magic"></a>

### `XA_IMG_MAGIC`

`macro` | [src/ext_api.c:1159](../../src/ext_api.c#L1159)

```c
#define XA_IMG_MAGIC
```

*Calls:* [`put`](src.css_nest.c.md#put)

---
