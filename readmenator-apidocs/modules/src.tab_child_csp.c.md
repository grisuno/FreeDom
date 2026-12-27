# `src/tab_child_csp.c`

> Source: [src/tab_child_csp.c:1](../../src/tab_child_csp.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`child_csp_metas`](#child_csp_metas), [`child_csp_styles`](#child_csp_styles), [`child_csp_style_attrs`](#child_csp_style_attrs), [`child_csp_install`](#child_csp_install), [`child_csp_script_ok`](#child_csp_script_ok), [`child_csp_request_ok`](#child_csp_request_ok)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`SHUT`](#shut)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_csp_c__SHUT(["SHUT"])
    n_src_freebug_c__fb_buffer_push["freebug.fb_buffer_push"]
    n_src_tab_child_csp_c__child_csp_metas(["child_csp_metas"])
    n_src_tab_internal_h__tab_write_full["tab_internal.tab_write_full"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_tab_child_csp_c__child_csp_styles(["child_csp_styles"])
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_dom_c__dom_text_content["dom.dom_text_content"]
    n_src_tab_child_csp_c__child_csp_style_attrs(["child_csp_style_attrs"])
    n_src_dom_c__dom_remove_attribute["dom.dom_remove_attribute"]
    n_src_tab_child_csp_c__child_csp_install(["child_csp_install"])
    n_src_js_csp_c__jcsp_install["js_csp.jcsp_install"]
    n_src_tab_child_csp_c__child_csp_script_ok(["child_csp_script_ok"])
    n_src_tab_internal_h__child_abs["tab_internal.child_abs"]
    n_src_tab_child_csp_c__SHUT -.-> n_src_freebug_c__fb_buffer_push
    n_src_tab_child_csp_c__child_csp_metas -.-> n_src_tab_internal_h__tab_write_full
    n_src_tab_child_csp_c__child_csp_metas -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_csp_c__child_csp_styles -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_csp_c__child_csp_styles -.-> n_src_dom_c__dom_text_content
    n_src_tab_child_csp_c__child_csp_style_attrs -.-> n_src_dom_c__dom_remove_attribute
    n_src_tab_child_csp_c__child_csp_install -.-> n_src_js_csp_c__jcsp_install
    n_src_tab_child_csp_c__child_csp_script_ok -.-> n_src_tab_internal_h__child_abs
```

## Functions

<a id="child_csp_metas"></a>

### `child_csp_metas`

`function` | [src/tab_child_csp.c:21](../../src/tab_child_csp.c#L21)

```c
int child_csp_metas(child_state *cs)
```

tab_child_csp.c: adds the document's <meta> policies to cs->csp (-1: no memory), gives the page's script its own share, and judges a script of the source and a subrequest.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`child_csp_metas`](#child_csp_metas) (src/tab_internal.h:493).

*Calls:* [`tab_write_full`](src.tab_internal.h.md#tab_write_full), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="child_csp_styles"></a>

### `child_csp_styles`

`function` | [src/tab_child_csp.c:43](../../src/tab_child_csp.c#L43)

```c
int child_csp_styles(child_state *cs)
```

What the policies refuse of the document's own style: a <style> stops counting, now or when a script writes it; a style="" of the source goes away.

Without memory the page keeps none of it (-1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`child_csp_styles`](#child_csp_styles) (src/tab_internal.h:497).

*Calls:* [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`dom_text_content`](src.dom.c.md#dom_text_content)

---

<a id="child_csp_style_attrs"></a>

### `child_csp_style_attrs`

`function` | [src/tab_child_csp.c:83](../../src/tab_child_csp.c#L83)

```c
int child_csp_style_attrs(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`dom_remove_attribute`](src.dom.c.md#dom_remove_attribute)

---

<a id="child_csp_install"></a>

### `child_csp_install`

`function` | [src/tab_child_csp.c:99](../../src/tab_child_csp.c#L99)

```c
int child_csp_install(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`jcsp_install`](src.js_csp.c.md#jcsp_install)

---

<a id="child_csp_script_ok"></a>

### `child_csp_script_ok`

`function` | [src/tab_child_csp.c:101](../../src/tab_child_csp.c#L101)

```c
int child_csp_script_ok(child_state *cs, const hp_script *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `s` | `hp_script *` |  |  |

**Returns:** `int`

*Calls:* [`child_abs`](src.tab_internal.h.md#child_abs)

---

<a id="child_csp_request_ok"></a>

### `child_csp_request_ok`

`function` | [src/tab_child_csp.c:116](../../src/tab_child_csp.c#L116)

```c
int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `url` | `char *` |  |  |
| `ask` | `rqm_ask *` |  |  |

**Returns:** `int`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_csp.c:5](../../src/tab_child_csp.c#L5)

```c
#define _GNU_SOURCE
```

tab_child_csp -- the page's Content-Security-Policy in the worker (spec/csp.md): the scripts of its source, what its subrequests ask for, and the functions its own script meets (js_csp).

---

<a id="shut"></a>

### `SHUT`

`macro` | [src/tab_child_csp.c:11](../../src/tab_child_csp.c#L11)

```c
#define SHUT
```

*Calls:* [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push)

---
