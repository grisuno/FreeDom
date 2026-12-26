# `src/ext_api.c`

> Source: [src/ext_api.c:1](../../src/ext_api.c#L1) | language `c` | coverage 39.5% | [API index](../index.md)

## Contents

- **Structs:** [`xa_kv`](#xa_kv), [`xa_area`](#xa_area), [`xa_sl`](#xa_sl), [`xa_cs`](#xa_cs), [`xa_rule`](#xa_rule), [`xa_rules`](#xa_rules), [`xa_ext`](#xa_ext), [`xa_framerec`](#xa_framerec), [`xa_tabrec`](#xa_tabrec), [`xa_tablist`](#xa_tablist), [`xa_state`](#xa_state), [`evs`](#evs)
- **Type Aliases:** [`id`](#id), [`on`](#on), [`id`](#id), [`id`](#id), [`b`](#b)
- **Functions:** [`xa_new`](#xa_new), [`xa_free`](#xa_free), [`xa_add_ext`](#xa_add_ext), [`xa_may_inject`](#xa_may_inject), [`xa_set_tabs`](#xa_set_tabs), [`xa_tab_events`](#xa_tab_events), [`xa_action_clicked`](#xa_action_clicked), [`xa_grant_active_tab`](#xa_grant_active_tab), [`xa_set_next_tab`](#xa_set_next_tab), [`xa_set_caller`](#xa_set_caller), [`xa_action_view`](#xa_action_view), [`xa_menu_rows`](#xa_menu_rows), [`xa_menu_clicked`](#xa_menu_clicked), [`xa_call`](#xa_call), [`xa_wire`](#xa_wire), [`xa_inject_message`](#xa_inject_message), [`xa_result_free`](#xa_result_free), [`xa_scripts_manifest`](#xa_scripts_manifest), [`xa_net_state`](#xa_net_state), [`xa_storage_dump`](#xa_storage_dump), [`xa_storage_restore`](#xa_storage_restore)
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
    n_src_shims_clone_js__fail["clone.fail"]
    n_src_ext_api_c__xa_set_tabs(["xa_set_tabs"])
    n_include_bookmarks_h__dups["bookmarks.dups"]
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
    n_src_ext_api_c__XA_NO_ACCESS -.-> n_src_shims_clone_js__fail
    n_src_ext_api_c__xa_set_tabs -.-> n_include_bookmarks_h__dups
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

`struct` | [src/ext_api.c:36](../../src/ext_api.c#L36)

```c
typedef struct xa_rule { long id; char *json; size_t len; } xa_rule;
```

---

<a id="xa_rules"></a>

### `xa_rules`

`struct` | [src/ext_api.c:37](../../src/ext_api.c#L37)

```c
typedef struct xa_rules { xa_rule *v; size_t n; } xa_rules;
```

---

<a id="xa_ext"></a>

### `xa_ext`

`struct` | [src/ext_api.c:39](../../src/ext_api.c#L39)

```c
typedef struct xa_ext
```

---

<a id="xa_framerec"></a>

### `xa_framerec`

`struct` | [src/ext_api.c:58](../../src/ext_api.c#L58)

```c
typedef struct xa_framerec { uint32_t id; char *url; } xa_framerec;
```

---

<a id="xa_tabrec"></a>

### `xa_tabrec`

`struct` | [src/ext_api.c:59](../../src/ext_api.c#L59)

```c
typedef struct xa_tabrec
```

---

<a id="xa_tablist"></a>

### `xa_tablist`

`struct` | [src/ext_api.c:68](../../src/ext_api.c#L68)

```c
typedef struct xa_tablist { xa_tabrec *v; size_t n; } xa_tablist;
```

---

<a id="xa_state"></a>

### `xa_state`

`struct` | [src/ext_api.c:70](../../src/ext_api.c#L70)

```c
struct xa_state
```

---

<a id="evs"></a>

### `evs`

`struct` `const` | [src/ext_api.c:1229](../../src/ext_api.c#L1229)

```c
typedef struct evs { xb b; const xa_ext *x; int n, nav; } evs;
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:35](../../src/ext_api.c#L35)

```c
typedef struct xa_rule { long id;
```

scripting.*, contentScripts.register, userScripts.*

---

<a id="on"></a>

### `on`

`type_alias` | [src/ext_api.c:38](../../src/ext_api.c#L38)

```c
typedef struct xa_ext { int on;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:57](../../src/ext_api.c#L57)

```c
typedef struct xa_framerec { uint32_t id;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/ext_api.c:59](../../src/ext_api.c#L59)

```c
typedef struct xa_tabrec { uint32_t id;
```

---

<a id="b"></a>

### `b`

`type_alias` | [src/ext_api.c:1228](../../src/ext_api.c#L1228)

```c
typedef struct evs { xb b;
```

--- events: the difference between two tab lists ---

---

## Functions

<a id="xa_new"></a>

### `xa_new`

`function` | [src/ext_api.c:179](../../src/ext_api.c#L179)

```c
xa_state *xa_new(void)
```

**Returns:** `xa_state *`

---

<a id="xa_free"></a>

### `xa_free`

`function` | [src/ext_api.c:181](../../src/ext_api.c#L181)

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

`function` | [src/ext_api.c:204](../../src/ext_api.c#L204)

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

> **Inherited:** Documentation from [`xa_add_ext`](#xa_add_ext) (include/ext_api.h:92).

*Calls:* [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="xa_may_inject"></a>

### `xa_may_inject`

`function` | [src/ext_api.c:845](../../src/ext_api.c#L845)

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

> **Inherited:** Documentation from [`xa_may_inject`](#xa_may_inject) (include/ext_api.h:117).

---

<a id="xa_set_tabs"></a>

### `xa_set_tabs`

`function` | [src/ext_api.c:1186](../../src/ext_api.c#L1186)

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

> **Inherited:** Documentation from [`xa_set_tabs`](#xa_set_tabs) (include/ext_api.h:143).

*Calls:* [`dups`](include.bookmarks.h.md#dups)

---

<a id="xa_tab_events"></a>

### `xa_tab_events`

`function` | [src/ext_api.c:1312](../../src/ext_api.c#L1312)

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

> **Inherited:** Documentation from [`xa_tab_events`](#xa_tab_events) (include/ext_api.h:147).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xa_action_clicked"></a>

### `xa_action_clicked`

`function` | [src/ext_api.c:1345](../../src/ext_api.c#L1345)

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

> **Inherited:** Documentation from [`xa_action_clicked`](#xa_action_clicked) (include/ext_api.h:154).

*Calls:* [`xb_puts`](include.ext_buf.h.md#xb_puts)

---

<a id="xa_grant_active_tab"></a>

### `xa_grant_active_tab`

`function` | [src/ext_api.c:1398](../../src/ext_api.c#L1398)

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

> **Inherited:** Documentation from [`xa_grant_active_tab`](#xa_grant_active_tab) (include/ext_api.h:167).

---

<a id="xa_set_next_tab"></a>

### `xa_set_next_tab`

`function` | [src/ext_api.c:1414](../../src/ext_api.c#L1414)

```c
void xa_set_next_tab(xa_state *s, uint32_t id)
```

The id the window will give the next tab: what tabs.create answers with.

0 = unknown, the answer is null.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `id` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`xa_set_next_tab`](#xa_set_next_tab) (include/ext_api.h:105).

---

<a id="xa_set_caller"></a>

### `xa_set_caller`

`function` | [src/ext_api.c:1418](../../src/ext_api.c#L1418)

```c
void xa_set_caller(xa_state *s, uint32_t tab)
```

the extension's background: the only one runtime.started answers

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `xa_state *` |  |  |
| `tab` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`xa_set_caller`](#xa_set_caller) (include/ext_api.h:102).

---

<a id="xa_action_view"></a>

### `xa_action_view`

`function` | [src/ext_api.c:1464](../../src/ext_api.c#L1464)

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

> **Inherited:** Documentation from [`xa_action_view`](#xa_action_view) (include/ext_api.h:150).

---

<a id="xa_menu_rows"></a>

### `xa_menu_rows`

`function` | [src/ext_api.c:1478](../../src/ext_api.c#L1478)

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

> **Inherited:** Documentation from [`xa_menu_rows`](#xa_menu_rows) (include/ext_api.h:157).

*Calls:* [`xu_rows`](include.ext_menu.h.md#xu_rows)

---

<a id="xa_menu_clicked"></a>

### `xa_menu_clicked`

`function` | [src/ext_api.c:1482](../../src/ext_api.c#L1482)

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

`function` | [src/ext_api.c:1503](../../src/ext_api.c#L1503)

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

> **Inherited:** Documentation from [`xa_call`](#xa_call) (include/ext_api.h:96).

*Calls:* [`jsl_at`](include.json_lite.h.md#jsl_at), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`strncmp`](src.css_color.c.md#strncmp), [`xa_result_free`](#xa_result_free), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`fail`](src.shims.clone.js.md#fail)

*Called by:* [`xa_wire`](#xa_wire)

---

<a id="xa_wire"></a>

### `xa_wire`

`function` | [src/ext_api.c:1546](../../src/ext_api.c#L1546)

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

`function` | [src/ext_api.c:1591](../../src/ext_api.c#L1591)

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

> **Inherited:** Documentation from [`xa_inject_message`](#xa_inject_message) (include/ext_api.h:122).

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put), [`xb_puts`](include.ext_buf.h.md#xb_puts), [`xb_str`](include.ext_buf.h.md#xb_str)

---

<a id="xa_result_free"></a>

### `xa_result_free`

`function` | [src/ext_api.c:1610](../../src/ext_api.c#L1610)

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

`function` | [src/ext_api.c:1621](../../src/ext_api.c#L1621)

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

> **Inherited:** Documentation from [`xa_scripts_manifest`](#xa_scripts_manifest) (include/ext_api.h:127).

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put)

---

<a id="xa_net_state"></a>

### `xa_net_state`

`function` | [src/ext_api.c:1634](../../src/ext_api.c#L1634)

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

`function` | [src/ext_api.c:1681](../../src/ext_api.c#L1681)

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

`function` | [src/ext_api.c:1721](../../src/ext_api.c#L1721)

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

> **Inherited:** Documentation from [`xa_storage_restore`](#xa_storage_restore) (include/ext_api.h:139).

*Calls:* [`xu_free`](include.ext_menu.h.md#xu_free), [`xu_restore`](include.ext_menu.h.md#xu_restore), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="xa_no_access"></a>

### `XA_NO_ACCESS`

`macro` | [src/ext_api.c:862](../../src/ext_api.c#L862)

```c
#define XA_NO_ACCESS
```

*Calls:* [`have`](gui.bui_oof.c.md#have), [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_get_str`](include.json_lite.h.md#jsl_get_str), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_str`](include.json_lite.h.md#jsl_str), [`wx_path_ok`](include.webext.h.md#wx_path_ok), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`fail`](src.shims.clone.js.md#fail)

---

<a id="xa_img_magic"></a>

### `XA_IMG_MAGIC`

`macro` | [src/ext_api.c:1668](../../src/ext_api.c#L1668)

```c
#define XA_IMG_MAGIC
```

---

<a id="xa_img_version"></a>

### `XA_IMG_VERSION`

`macro` | [src/ext_api.c:1669](../../src/ext_api.c#L1669)

```c
#define XA_IMG_VERSION
```

---

<a id="xa_img_menus"></a>

### `XA_IMG_MENUS`

`macro` | [src/ext_api.c:1670](../../src/ext_api.c#L1670)

```c
#define XA_IMG_MENUS
```

the record of the version that last ran: no key, the bare version

*Calls:* [`xb_put`](include.ext_buf.h.md#xb_put)

---
