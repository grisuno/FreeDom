# `include/ext_action.h`

> Source: [include/ext_action.h:1](../../include/ext_action.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`xc_view`](#xc_view)
- **Type Aliases:** [`xc_action`](#xc_action)
- **Functions:** [`xc_new`](#xc_new), [`xc_free`](#xc_free), [`xc_call_tab`](#xc_call_tab), [`xc_call`](#xc_call), [`xc_view_of`](#xc_view_of), [`xc_tab_load`](#xc_tab_load), [`xc_tab_reset`](#xc_tab_reset)
- **Macros:** [`XC_ICON_PX`](#xc_icon_px), [`XC_ICON_MAX`](#xc_icon_max), [`XC_TITLE_MAX`](#xc_title_max), [`XC_BADGE_MAX`](#xc_badge_max), [`XC_MAX_TABS`](#xc_max_tabs)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xc_action
    <<type_alias>> xc_action
    class xc_view
    <<struct>> xc_view
```

## Structs

<a id="xc_view"></a>

### `xc_view`

`struct` | [include/ext_action.h:22](../../include/ext_action.h#L22)

```c
typedef struct xc_view
```

Borrowed until the next call on the action.

Colours are 0xAARRGGBB.

---

## Type Aliases

<a id="xc_action"></a>

### `xc_action`

`type_alias` | [include/ext_action.h:18](../../include/ext_action.h#L18)

```c
typedef struct xc_action xc_action;
```

#ifndef FREEDOM_EXT_ACTION_H #define FREEDOM_EXT_ACTION_H #include <stddef.h> #include <stdint.h> #include "json_lite.h" #define XC_ICON_PX   32u     /* the size wanted of an icon given in several #define XC_ICON_MAX  128u    /* side of a setIcon({imageData}) define XC_TITLE_MAX 512u define XC_BADGE_MAX 32u define XC_MAX_TABS  256u

---

## Functions

<a id="xc_new"></a>

### `xc_new`

`function` | [include/ext_action.h:35](../../include/ext_action.h#L35)

```c
xc_action *xc_new(const jsl_doc *d, int root);
```

From the manifest (root node of d); NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `root` | `int` |  |  |

**Returns:** `xc_action *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

<a id="xc_free"></a>

### `xc_free`

`function` | [include/ext_action.h:36](../../include/ext_action.h#L36)

```c
void xc_free(xc_action *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

<a id="xc_call_tab"></a>

### `xc_call_tab`

`function` | [include/ext_action.h:39](../../include/ext_action.h#L39)

```c
uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);
```

The tab a call names: its id, 0 when it names none, UINT32_MAX when it is not one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `d` | `jsl_doc *` |  |  |
| `args` | `int` |  |  |

**Returns:** `uint32_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

<a id="xc_call"></a>

### `xc_call`

`function` | [include/ext_action.h:43](../../include/ext_action.h#L43)

```c
int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

<a id="xc_view_of"></a>

### `xc_view_of`

`function` | [include/ext_action.h:46](../../include/ext_action.h#L46)

```c
void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);
```

The button while tab is in front (0: no tab). a may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `tab` | `uint32_t` |  |  |
| `out` | `xc_view *` |  |  |

---

<a id="xc_tab_load"></a>

### `xc_tab_load`

`function` | [include/ext_action.h:49](../../include/ext_action.h#L49)

```c
void xc_tab_load(xc_action *a, uint32_t tab);
```

tab starts loading: what is set for it until now belongs to the document it leaves.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `xc_action *` |  |  |
| `tab` | `uint32_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

<a id="xc_tab_reset"></a>

### `xc_tab_reset`

`function` | [include/ext_action.h:53](../../include/ext_action.h#L53)

```c
int xc_tab_reset(xc_action *a, uint32_t tab, int gone);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_action.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="xc_icon_px"></a>

### `XC_ICON_PX`

`macro` | [include/ext_action.h:13](../../include/ext_action.h#L13)

```c
#define XC_ICON_PX
```

---

<a id="xc_icon_max"></a>

### `XC_ICON_MAX`

`macro` | [include/ext_action.h:14](../../include/ext_action.h#L14)

```c
#define XC_ICON_MAX
```

the size wanted of an icon given in several

---

<a id="xc_title_max"></a>

### `XC_TITLE_MAX`

`macro` | [include/ext_action.h:15](../../include/ext_action.h#L15)

```c
#define XC_TITLE_MAX
```

side of a setIcon({imageData})

---

<a id="xc_badge_max"></a>

### `XC_BADGE_MAX`

`macro` | [include/ext_action.h:16](../../include/ext_action.h#L16)

```c
#define XC_BADGE_MAX
```

---

<a id="xc_max_tabs"></a>

### `XC_MAX_TABS`

`macro` | [include/ext_action.h:17](../../include/ext_action.h#L17)

```c
#define XC_MAX_TABS
```

---
