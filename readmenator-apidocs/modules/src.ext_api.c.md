# `src/ext_api.c`

> Source: [src/ext_api.c:1](../../src/ext_api.c#L1) | language `c` | coverage 35.7% | [API index](../index.md)

## Contents

- **Structs:** [`xa_kv`](#xa_kv), [`xa_area`](#xa_area), [`xa_sl`](#xa_sl), [`xa_cs`](#xa_cs), [`xa_rule`](#xa_rule), [`xa_rules`](#xa_rules), [`xa_ext`](#xa_ext), [`xa_framerec`](#xa_framerec), [`xa_tabrec`](#xa_tabrec), [`xa_tablist`](#xa_tablist), [`xa_state`](#xa_state), [`evs`](#evs)
- **Type Aliases:** [`id`](#id), [`on`](#on), [`id`](#id), [`id`](#id), [`b`](#b)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_may_inject`](#xa_may_inject), [`xa_set_tabs`](#xa_set_tabs), [`xa_tab_events`](#xa_tab_events), [`xa_action_clicked`](#xa_action_clicked), [`xa_grant_active_tab`](#xa_grant_active_tab), [`xa_set_caller`](#xa_set_caller), [`xa_action_view`](#xa_action_view), [`xa_menu_rows`](#xa_menu_rows), [`xa_menu_clicked`](#xa_menu_clicked), [`xa_call`](#xa_call), [`xa_wire`](#xa_wire), [`xa_inject_message`](#xa_inject_message), [`xa_result_free`](#xa_result_free), [`xa_scripts_manifest`](#xa_scripts_manifest), [`xa_net_state`](#xa_net_state), [`xa_storage_dump`](#xa_storage_dump), [`xa_storage_restore`](#xa_storage_restore)
- **Macros:** [`XA_NO_ACCESS`](#xa_no_access), [`XA_IMG_MAGIC`](#xa_img_magic), [`XA_IMG_VERSION`](#xa_img_version), [`XA_IMG_MENUS`](#xa_img_menus)

## Type Diagram

```mermaid
classDiagram
    direction LR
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
    class xa_framerec
    <<struct>> xa_framerec
    class id
    <<type_alias>> id
    class xa_tabrec
    <<struct>> xa_tabrec
    class xa_tablist
    <<struct>> xa_tablist
    class xa_state
    <<struct>> xa_state
    class b
    <<type_alias>> b
    class evs
    <<struct>> evs
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_api_c__xa_call(["xa_call"])
    n_src_ext_api_c__xa_result_free(["xa_result_free"])
    n_src_ext_api_c__xa_wire(["xa_wire"])
    n_src_ext_api_c__xa_add_ext(["xa_add_ext"])
    n_include_json_lite_h__jsl_first["json_lite.jsl_first"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_len["json_lite.jsl_len"]
    n_include_json_lite_h__jsl_next["json_lite.jsl_next"]
    n_include_json_lite_h__jsl_num["json_lite.jsl_num"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_json_lite_h__jsl_str["json_lite.jsl_str"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_ext_api_c__XA_NO_ACCESS(["XA_NO_ACCESS"])
    n_gui_bui_oof_c__have["bui_oof.have"]
    n_include_json_lite_h__jsl_get_str["json_lite.jsl_get_str"]
    n_include_webext_h__wx_path_ok["webext.wx_path_ok"]
    n_src_ext_api_c__xa_tab_events(["xa_tab_events"])
    n_include_ext_buf_h__xb_puts["ext_buf.xb_puts"]
    n_src_ext_api_c__xa_action_clicked(["xa_action_clicked"])
    n_src_ext_api_c__xa_call --> n_src_ext_api_c__xa_result_free
    n_src_ext_api_c__xa_wire --> n_src_ext_api_c__xa_call
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_first
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_free
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_get
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_len
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_next
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_num
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_parse
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_root
    n_src_ext_api_c__xa_add_ext -.-> n_include_json_lite_h__jsl_str
    n_src_ext_api_c__xa_add_ext -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_api_c__xa_add_ext -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_gui_bui_oof_c__have
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_first
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_get
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_get_str
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_next
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_num
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_json_lite_h__jsl_str
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_include_webext_h__wx_path_ok
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_api_c__xa_tab_events -.-> n_include_ext_buf_h__xb_puts
    n_src_ext_api_c__xa_action_clicked -.-> n_include_ext_buf_h__xb_puts
```

## Structs

<a id="xa_kv"></a>

### `xa_kv`

`struct` | [src/ext_api.c:19](../../src/ext_api.c#L19)

```c
typedef struct xa_kv { char *key; size_t klen; char *val; size_t vlen; } xa_kv;
```

---

<a id="xa_area"></a>

### `xa_area`

`struct` | [src/ext_api.c:20](../../src/ext_api.c#L20)

```c
typedef struct xa_area { xa_kv *v; size_t n, cap, bytes; } xa_area;
```

---

<a id="xa_sl"></a>

### `xa_sl`

`struct` | [src/ext_api.c:21](../../src/ext_api.c#L21)

```c
typedef struct xa_sl { char **v; size_t n; } xa_sl;
```

---

<a id="xa_cs"></a>

### `xa_cs`

`struct` | [src/ext_api.c:23](../../src/ext_api.c#L23)

```c
typedef struct xa_cs
```

---

<a id="xa_rule"></a>

### `xa_rule`

`struct` | [src/ext_api.c:30](../../src/ext_api.c#L30)

```c
typedef struct xa_rule { long id; char *json; size_t len; } xa_rule;
```

---

<a id="xa_rules"></a>

### `xa_rules`

`struct` | [src/ext_api.c:31](../../src/ext_api.c#L31)

```c
typedef struct xa_rules { xa_rule *v; size_t n; } xa_rules;
```

---

<a id="xa_ext"></a>

### `xa_ext`

`struct` | [src/ext_api.c:33](../../src/ext_api.c#L33)

```c
typedef struct xa_ext
```

---

<a id="xa_framerec"></a>

### `xa_framerec`

`struct` | [src/ext_api.c:52](../../src/ext_api.c#L52)

```c
typedef struct xa_framerec { uint32_t id; char *url; } xa_framerec;
```

---

<a id="xa_tabrec"></a>

### `xa_tabrec`

`struct` | [src/ext_api.c:53](../../src/ext_api.c#L53)

```c
typedef struct xa_tabrec
```

---

<a id="xa_tablist"></a>

### `xa_tablist`

`struct` | [src/ext_api.c:62](../../src/ext_api.c#L62)

```c
typedef struct xa_tablist { xa_tabrec *v; size_t n; } xa_tablist;
```

---

<a id="xa_state"></a>

### `xa_state`

`struct` | [src/ext_api.c:64](../../src/ext_api.c#L64)

```c
struct xa_state
```

---

<a id="evs"></a>

### `evs`

`struct` `const` | [src/ext_api.c:1106](../../src/ext_api.c#L1106)

```c
typedef struct evs { xb b; const xa_ext *x; int n, nav; } evs;
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:29](../../src/ext_api.c#L29)

```c
typedef struct xa_rule { long id;
```

---

<a id="on"></a>

### `on`

`type_alias` | [src/ext_api.c:32](../../src/ext_api.c#L32)

```c
typedef struct xa_ext { int on;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:51](../../src/ext_api.c#L51)

```c
typedef struct xa_framerec { uint32_t id;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:53](../../src/ext_api.c#L53)

```c
typedef struct xa_tabrec { uint32_t id;
```

---

<a id="b"></a>

### `b`

`type_alias` | [src/ext_api.c:1105](../../src/ext_api.c#L1105)

```c
typedef struct evs { xb b;
```

--- events: the difference between two tab lists ---

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [src/ext_api.c:170](../../src/ext_api.c#L170)

```c
xa_state *xa_new(void)
```

**Returns:** `xa_state *`

---

<a id="xa_free"></a>

### `xa_free`

`function` | [src/ext_api.c:172](../../src/ext_api.c#L172)

```c
void xa_free(xa_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |

---

<a id="xa_add_ext"></a>

### `xa_add_ext`

`function` | [src/ext_api.c:195](../../src/ext_api.c#L195)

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

> **Inherited:** Documentation from [`xa_add_ext`](#xa_add_ext) (include/ext_api.h:90).

*Calls:* [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xa_may_inject"></a>

### `xa_may_inject`

`function` | [src/ext_api.c:774](../../src/ext_api.c#L774)

```c
int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid)
```

1 when ext may run code in window uid (a tab or frame of the last xa_set_tabs) as it is now: a host permission covers its document, or activeTab does.

Checked again when it is delivered.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_may_inject`](#xa_may_inject) (include/ext_api.h:112).

---

<a id="xa_set_tabs"></a>

### `xa_set_tabs`

`function` | [src/ext_api.c:1063](../../src/ext_api.c#L1063)

```c
int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)
```

The window's tabs now, for tabs.query/tabs.get.

0: same as the last list. 1: replaced, and xa_tab_events says what happened. -1: OOM or over XA_MAX_TABS/XA_MAX_FRAMES, nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `t` | `xa_tab *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xa_set_tabs`](#xa_set_tabs) (include/ext_api.h:138).

---

<a id="xa_tab_events"></a>

### `xa_tab_events`

`function` | [src/ext_api.c:1189](../../src/ext_api.c#L1189)

```c
char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len)
```

What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets ("n\t0\t[[event,args],...]", spec/ext_background.md 4c): owned, or NULL (nothing ext may see).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xa_tab_events`](#xa_tab_events) (include/ext_api.h:142).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xa_action_clicked"></a>

### `xa_action_clicked`

`function` | [src/ext_api.c:1222](../../src/ext_api.c#L1222)

```c
char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len)
```

The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the same wire message.

Owned, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `id` | `uint32_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xa_action_clicked`](#xa_action_clicked) (include/ext_api.h:149).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xa_grant_active_tab"></a>

### `xa_grant_active_tab`

`function` | [src/ext_api.c:1275](../../src/ext_api.c#L1275)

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

> **Inherited:** Documentation from [`xa_grant_active_tab`](#xa_grant_active_tab) (include/ext_api.h:162).

---

<a id="xa_set_caller"></a>

### `xa_set_caller`

`function` | [src/ext_api.c:1291](../../src/ext_api.c#L1291)

```c
void xa_set_caller(xa_state *s, uint32_t tab)
```

the extension's background: the only one runtime.started answers

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `tab` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`xa_set_caller`](#xa_set_caller) (include/ext_api.h:100).

---

<a id="xa_action_view"></a>

### `xa_action_view`

`function` | [src/ext_api.c:1337](../../src/ext_api.c#L1337)

```c
void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out)
```

ext's toolbar button while tab is in front (spec/ext_action.md); borrowed until the next call.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `tab` | `uint32_t` |  |  |
| `out` | `xc_view *` |  |  |

> **Inherited:** Documentation from [`xa_action_view`](#xa_action_view) (include/ext_api.h:145).

---

<a id="xa_menu_rows"></a>

### `xa_menu_rows`

`function` | [src/ext_api.c:1351](../../src/ext_api.c#L1351)

```c
size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap)
```

ext's context menu items for a click c (spec/ext_menu.md), as xu_rows.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `c` | `xu_ctx *` |  |  |
| `rows` | `xu_row *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`xa_menu_rows`](#xa_menu_rows) (include/ext_api.h:152).

*Calls:* [`xu_rows`](include.ext_menu.h.md#xu_rows)

---

<a id="xa_menu_clicked"></a>

### `xa_menu_clicked`

`function` | [src/ext_api.c:1355](../../src/ext_api.c#L1355)

```c
char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, int *kept, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `id` | `char *` |  |  |
| `c` | `xu_ctx *` |  |  |
| `tab` | `uint32_t` |  |  |
| `kept` | `int *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts), [`xu_click`](include.ext_menu.h.md#xu_click)

*Called by:* [`ext_menu_clicked`](gui.bui_ext.c.md#ext_menu_clicked)

---

<a id="xa_call"></a>

### `xa_call`

`function` | [src/ext_api.c:1376](../../src/ext_api.c#L1376)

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

> **Inherited:** Documentation from [`xa_call`](#xa_call) (include/ext_api.h:94).

*Calls:* [`jsl_at`](include.json_lite.h.md#jsl_at), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`strncmp`](src.css_color.c.md#strncmp), [`xa_result_free`](#xa_result_free), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

*Called by:* [`xa_wire`](#xa_wire)

---

<a id="xa_wire"></a>

### `xa_wire`

`function` | [src/ext_api.c:1417](../../src/ext_api.c#L1417)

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

`function` | [src/ext_api.c:1462](../../src/ext_api.c#L1462)

```c
char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t mlen, size_t *out_len)
```

The wire message that makes a window run injection r (spec/ext_inject.md): "i\t<id>\t{...}"; id 0 when no answer is awaited; meta: the extension's WX_ITEM_META text, for a page without its world. malloc'd; NULL on OOM or when text or meta exceeds XA_MAX_INJECT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `xa_result *` |  |  |
| `id` | `uint64_t` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `meta` | `char *` |  |  |
| `mlen` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xa_inject_message`](#xa_inject_message) (include/ext_api.h:117).

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put), [`xb_puts`](include.ext_buf.h.md#xb_puts), [`xb_str`](include.ext_buf.h.md#xb_str)

---

<a id="xa_result_free"></a>

### `xa_result_free`

`function` | [src/ext_api.c:1481](../../src/ext_api.c#L1481)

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

`function` | [src/ext_api.c:1492](../../src/ext_api.c#L1492)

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

> **Inherited:** Documentation from [`xa_scripts_manifest`](#xa_scripts_manifest) (include/ext_api.h:122).

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put)

---

<a id="xa_net_state"></a>

### `xa_net_state`

`function` | [src/ext_api.c:1505](../../src/ext_api.c#L1505)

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

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put), [`xb_str`](include.ext_buf.h.md#xb_str)

---

<a id="xa_storage_dump"></a>

### `xa_storage_dump`

`function` | [src/ext_api.c:1552](../../src/ext_api.c#L1552)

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

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put), [`xb_puts`](include.ext_buf.h.md#xb_puts), [`xu_dump`](include.ext_menu.h.md#xu_dump)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_api.c.md#llvmfuzzertestoneinput), [`ext_storage_flush`](gui.bui_ext.c.md#ext_storage_flush)

---

<a id="xa_storage_restore"></a>

### `xa_storage_restore`

`function` | [src/ext_api.c:1592](../../src/ext_api.c#L1592)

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

> **Inherited:** Documentation from [`xa_storage_restore`](#xa_storage_restore) (include/ext_api.h:134).

*Calls:* [`xu_free`](include.ext_menu.h.md#xu_free), [`xu_restore`](include.ext_menu.h.md#xu_restore), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="xa_no_access"></a>

### `XA_NO_ACCESS`

`macro` | [src/ext_api.c:791](../../src/ext_api.c#L791)

```c
#define XA_NO_ACCESS
```

*Calls:* [`have`](gui.bui_oof.c.md#have), [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_get_str`](include.json_lite.h.md#jsl_get_str), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_str`](include.json_lite.h.md#jsl_str), [`wx_path_ok`](include.webext.h.md#wx_path_ok), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

<a id="xa_img_magic"></a>

### `XA_IMG_MAGIC`

`macro` | [src/ext_api.c:1539](../../src/ext_api.c#L1539)

```c
#define XA_IMG_MAGIC
```

---

<a id="xa_img_version"></a>

### `XA_IMG_VERSION`

`macro` | [src/ext_api.c:1540](../../src/ext_api.c#L1540)

```c
#define XA_IMG_VERSION
```

---

<a id="xa_img_menus"></a>

### `XA_IMG_MENUS`

`macro` | [src/ext_api.c:1541](../../src/ext_api.c#L1541)

```c
#define XA_IMG_MENUS
```

the record of the version that last ran: no key, the bare version

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put)

---
