# `src/tab_view_in.c`

> Source: [src/tab_view_in.c:1](../../src/tab_view_in.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`read_view`](#read_view), [`tests`](#tests), [`layout`](#layout), [`column`](#column)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_view_in_c__read_view(["read_view"])
    n_include_view_check_h__vck_links["view_check.vck_links"]
    n_src_tab_view_in_c__read_view -.-> n_include_view_check_h__vck_links
```

## Functions

<a id="read_view"></a>

### `read_view`

`function` | [src/tab_view_in.c:74](../../src/tab_view_in.c#L74)

```c
int read_view(int fd, pv_view **out)
```

its mirror; NULL travels as ""

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fd` | `int` |  |  |
| `out` | `pv_view **` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`read_view`](#read_view) (src/tab_internal.h:568).

*Calls:* [`vck_links`](include.view_check.h.md#vck_links)

---

<a id="tests"></a>

### `tests`

`function` | [src/tab_view_in.c:162](../../src/tab_view_in.c#L162)

```c
* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed green. */ st = pv_append_image(v, heading, brk, text, (src != NULL) ? src : "", img_w,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `pipe` | `which never cross the` |  |  |

**Returns:** `* here lost the reserved box in the real browser while the page_view *`

---

<a id="layout"></a>

### `layout`

`function` | [src/tab_view_in.c:298](../../src/tab_view_in.c#L298)

```c
* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property. */ pv_set_box_pct(v, (int)bwpct, (int)b[36], (int)b[37], (int)b[38], (int)b[39]);
```

**Returns:** `setting one without the other would make * the pair disagree about the same property. */ pv_set_box_pct(v, (int)bwpct, (int)b[36], (int)b[37], (int)b[38], (int)b[39])`

---

<a id="column"></a>

### `column`

`function` | [src/tab_view_in.c:309](../../src/tab_view_in.c#L309)

```c
* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation as text runs. */ pv_set_container(v, (int)cid, (int)cdisp, (int)cgap, (int)cjust, (in
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `player` | `jkanime's` |  |  |

**Returns:** `* a narrow`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_view_in.c:6](../../src/tab_view_in.c#L6)

```c
#define _GNU_SOURCE
```

tab_view_in -- the parent's reader of a derived view (spec/ipc_codec.md).

The bytes come from a worker that is presumed taken over: every count is bounded before it allocates, every enum and length is judged here, and view_check settles the ids that link one record to another.

---
