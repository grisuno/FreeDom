# `src/tab_child_css.c`

> Source: [src/tab_child_css.c:1](../../src/tab_child_css.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`child_ext_css_compose`](#child_ext_css_compose), [`window`](#window), [`child_links_free`](#child_links_free), [`child_links_install`](#child_links_install), [`child_links_sync`](#child_links_sync), [`child_user_css`](#child_user_css), [`child_js_flush`](#child_js_flush)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_css_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_tab_child_css_c__window(["window"])
    n_include_link_sheets_h__lks_deliver["link_sheets.lks_deliver"]
    n_include_link_sheets_h__lks_new["link_sheets.lks_new"]
    n_include_link_sheets_h__lks_take_new["link_sheets.lks_take_new"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_tab_internal_h__child_fetch_stylesheets["tab_internal.child_fetch_stylesheets"]
    n_src_tab_child_css_c__child_links_free(["child_links_free"])
    n_include_link_sheets_h__lks_free["link_sheets.lks_free"]
    n_src_tab_child_css_c__child_links_install(["child_links_install"])
    n_src_js_link_c__jl_install["js_link.jl_install"]
    n_src_tab_child_css_c__child_links_sync(["child_links_sync"])
    n_include_data_url_h__du_is_data_url["data_url.du_is_data_url"]
    n_include_js_link_h__jl_fire["js_link.jl_fire"]
    n_include_js_link_h__jl_start["js_link.jl_start"]
    n_src_tab_child_css_c__child_user_css(["child_user_css"])
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_json_lite_h__jsl_str["json_lite.jsl_str"]
    n_src_css_atrule_c__css_defang_origin["css_atrule.css_defang_origin"]
    n_src_tab_child_css_c__child_js_flush(["child_js_flush"])
    n_src_js_adopt_c__jad_take["js_adopt.jad_take"]
    n_src_tab_child_css_c___GNU_SOURCE -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_css_c__window -.-> n_include_link_sheets_h__lks_deliver
    n_src_tab_child_css_c__window -.-> n_include_link_sheets_h__lks_new
    n_src_tab_child_css_c__window -.-> n_include_link_sheets_h__lks_take_new
    n_src_tab_child_css_c__window -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_css_c__window -.-> n_src_tab_internal_h__child_fetch_stylesheets
    n_src_tab_child_css_c__child_links_free -.-> n_include_link_sheets_h__lks_free
    n_src_tab_child_css_c__child_links_install -.-> n_src_js_link_c__jl_install
    n_src_tab_child_css_c__child_links_sync -.-> n_include_data_url_h__du_is_data_url
    n_src_tab_child_css_c__child_links_sync -.-> n_include_js_link_h__jl_fire
    n_src_tab_child_css_c__child_links_sync -.-> n_include_js_link_h__jl_start
    n_src_tab_child_css_c__child_links_sync -.-> n_include_link_sheets_h__lks_take_new
    n_src_tab_child_css_c__child_links_sync -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_css_c__child_user_css -.-> n_include_json_lite_h__jsl_free
    n_src_tab_child_css_c__child_user_css -.-> n_include_json_lite_h__jsl_get
    n_src_tab_child_css_c__child_user_css -.-> n_include_json_lite_h__jsl_parse
    n_src_tab_child_css_c__child_user_css -.-> n_include_json_lite_h__jsl_root
    n_src_tab_child_css_c__child_user_css -.-> n_include_json_lite_h__jsl_str
    n_src_tab_child_css_c__child_user_css -.-> n_src_css_atrule_c__css_defang_origin
    n_src_tab_child_css_c__child_user_css -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_css_c__child_js_flush -.-> n_src_js_adopt_c__jad_take
```

## Functions

<a id="child_ext_css_compose"></a>

### `child_ext_css_compose`

`function` | [src/tab_child_css.c:223](../../src/tab_child_css.c#L223)

```c
void child_ext_css_compose(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="window"></a>

### `window`

`function` | [src/tab_child_css.c:323](../../src/tab_child_css.c#L323)

```c
* the net window (cs->net_active). */ void child_fetch_stylesheets(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `net_active` | `cs->` |  |  |

**Returns:** `* the net`

*Calls:* [`lks_deliver`](include.link_sheets.h.md#lks_deliver), [`lks_new`](include.link_sheets.h.md#lks_new), [`lks_take_new`](include.link_sheets.h.md#lks_take_new), [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`child_fetch_stylesheets`](src.tab_internal.h.md#child_fetch_stylesheets)

---

<a id="child_links_free"></a>

### `child_links_free`

`function` | [src/tab_child_css.c:343](../../src/tab_child_css.c#L343)

```c
void child_links_free(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Calls:* [`lks_free`](include.link_sheets.h.md#lks_free)

---

<a id="child_links_install"></a>

### `child_links_install`

`function` | [src/tab_child_css.c:378](../../src/tab_child_css.c#L378)

```c
int child_links_install(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`jl_install`](src.js_link.c.md#jl_install)

---

<a id="child_links_sync"></a>

### `child_links_sync`

`function` | [src/tab_child_css.c:384](../../src/tab_child_css.c#L384)

```c
void child_links_sync(child_state *cs)
```

Follows what scripts did to the page's <link> elements: new sheets are requested, removed, disabled or re-targeted ones stop applying.

Trusted page with the network window open only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

*Calls:* [`du_is_data_url`](include.data_url.h.md#du_is_data_url), [`jl_fire`](include.js_link.h.md#jl_fire), [`jl_start`](include.js_link.h.md#jl_start), [`lks_take_new`](include.link_sheets.h.md#lks_take_new), [`dom_mutation_count`](src.dom.c.md#dom_mutation_count)

---

<a id="child_user_css"></a>

### `child_user_css`

`function` | [src/tab_child_css.c:406](../../src/tab_child_css.c#L406)

```c
int child_user_css(child_state *cs, const char *data, size_t len)
```

An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and composed.

Returns 1 when data was such a message (taken or refused), 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`child_user_css`](#child_user_css) (src/tab_internal.h:454).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`css_defang_origin`](src.css_atrule.c.md#css_defang_origin), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="child_js_flush"></a>

### `child_js_flush`

`function` | [src/tab_child_css.c:429](../../src/tab_child_css.c#L429)

```c
void child_js_flush(child_state *cs)
```

Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change recomposes the sheet text and marks the page for repaint.

Call before deriving a view.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

> **Inherited:** Documentation from [`child_js_flush`](#child_js_flush) (src/tab_internal.h:451).

*Calls:* [`jad_take`](src.js_adopt.c.md#jad_take)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_css.c:6](../../src/tab_child_css.c#L6)

```c
#define _GNU_SOURCE
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
