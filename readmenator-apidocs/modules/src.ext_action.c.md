# `src/ext_action.c`

> Source: [src/ext_action.c:1](../../src/ext_action.c#L1) | language `c` | coverage 66.7% | [API index](../index.md)

ext_action (xc_) -- the toolbar button of an extension. spec/ext_action.md.

## Contents

- **Structs:** [`rec`](#rec), [`xc_action`](#xc_action)
- **Type Aliases:** [`tab`](#tab)
- **Functions:** [`xc_new`](#xc_new), [`xc_free`](#xc_free), [`xc_tab_load`](#xc_tab_load), [`xc_tab_reset`](#xc_tab_reset), [`xc_view_of`](#xc_view_of), [`xc_call_tab`](#xc_call_tab), [`xc_call`](#xc_call)
- **Macros:** [`DEFAULT_BG`](#default_bg)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class tab
    <<type_alias>> tab
    class rec
    <<struct>> rec
    class xc_action
    <<struct>> xc_action
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_action_c__xc_new(["xc_new"])
    n_src_ext_action_c__xc_free(["xc_free"])
    n_src_ext_action_c__xc_call(["xc_call"])
    n_src_ext_action_c__xc_call_tab(["xc_call_tab"])
    n_src_ext_action_c__xc_view_of(["xc_view_of"])
    n_include_freebug_h__fb_entry_level["freebug.fb_entry.level"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_include_page_view_h__declare["page_view.declare"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_ext_action_c__xc_new --> n_src_ext_action_c__xc_free
    n_src_ext_action_c__xc_call --> n_src_ext_action_c__xc_call_tab
    n_src_ext_action_c__xc_call --> n_src_ext_action_c__xc_view_of
    n_src_ext_action_c__xc_view_of -.-> n_include_freebug_h__fb_entry_level
    n_src_ext_action_c__xc_call_tab -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_action_c__xc_call -.-> n_include_page_view_h__declare
    n_src_ext_action_c__xc_call -.-> n_src_css_color_c__strncmp
    n_src_ext_action_c__xc_call -.-> n_src_json_lite_c__jsl_type_of
```

## Structs

<a id="rec"></a>

### `rec`

`struct` | [src/ext_action.c:16](../../src/ext_action.c#L16)

```c
typedef struct rec
```

---

<a id="xc_action"></a>

### `xc_action`

`struct` | [src/ext_action.c:29](../../src/ext_action.c#L29)

```c
struct xc_action
```

---

## Type Aliases

<a id="tab"></a>

### `tab`

`type_alias` | [src/ext_action.c:15](../../src/ext_action.c#L15)

```c
typedef struct rec { uint32_t tab;
```

Firefox's

---

## Functions

<a id="xc_new"></a>

### `xc_new`

`function` | [src/ext_action.c:140](../../src/ext_action.c#L140)

```c
xc_action *xc_new(const jsl_doc *d, int root)
```

From the manifest (root node of d); NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `root` | `int` |  |  |

**Returns:** `xc_action *`

> **Inherited:** Documentation from [`xc_new`](#xc_new) (include/ext_action.h:35).

*Calls:* [`xc_free`](#xc_free)

---

<a id="xc_free"></a>

### `xc_free`

`function` | [src/ext_action.c:146](../../src/ext_action.c#L146)

```c
void xc_free(xc_action *a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |

*Called by:* [`xc_new`](#xc_new)

---

<a id="xc_tab_load"></a>

### `xc_tab_load`

`function` | [src/ext_action.c:187](../../src/ext_action.c#L187)

```c
void xc_tab_load(xc_action *a, uint32_t tab)
```

tab starts loading: what is set for it until now belongs to the document it leaves.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `tab` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`xc_tab_load`](#xc_tab_load) (include/ext_action.h:49).

---

<a id="xc_tab_reset"></a>

### `xc_tab_reset`

`function` | [src/ext_action.c:194](../../src/ext_action.c#L194)

```c
int xc_tab_reset(xc_action *a, uint32_t tab, int gone)
```

tab has its new document: what belonged to the one before ends, what was set during the load stays; with gone (closed), or when no load was announced, all of it ends.

1 when the button may differ.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `tab` | `uint32_t` |  |  |
| `gone` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xc_tab_reset`](#xc_tab_reset) (include/ext_action.h:53).

---

<a id="xc_view_of"></a>

### `xc_view_of`

`function` | [src/ext_action.c:224](../../src/ext_action.c#L224)

```c
void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out)
```

The button while tab is in front (0: no tab). a may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `tab` | `uint32_t` |  |  |
| `out` | `xc_view *` |  |  |

> **Inherited:** Documentation from [`xc_view_of`](#xc_view_of) (include/ext_action.h:46).

*Calls:* [`fb_entry.level`](include.freebug.h.md#fb_entry-level)

*Called by:* [`xc_call`](#xc_call)

---

<a id="xc_call_tab"></a>

### `xc_call_tab`

`function` | [src/ext_action.c:253](../../src/ext_action.c#L253)

```c
uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args)
```

The tab a call names: its id, 0 when it names none, UINT32_MAX when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `args` | `int` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`xc_call_tab`](#xc_call_tab) (include/ext_action.h:39).

*Calls:* [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

*Called by:* [`xc_call`](#xc_call)

---

<a id="xc_call"></a>

### `xc_call`

`function` | [src/ext_action.c:373](../../src/ext_action.c#L373)

```c
int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why)
```

Runs action.<what>(args...).

0: *json the answer (owned), *changed when the button may look different. -1: *why the message (NULL = OOM) and nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `what` | `char *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `args` | `int` |  |  |
| `json` | `char **` |  |  |
| `changed` | `int *` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xc_call`](#xc_call) (include/ext_action.h:43).

*Calls:* [`declare`](include.page_view.h.md#declare), [`strncmp`](src.css_color.c.md#strncmp), [`xc_call_tab`](#xc_call_tab), [`xc_view_of`](#xc_view_of), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

## Macros

<a id="default_bg"></a>

### `DEFAULT_BG`

`macro` | [src/ext_action.c:14](../../src/ext_action.c#L14)

```c
#define DEFAULT_BG
```

---
