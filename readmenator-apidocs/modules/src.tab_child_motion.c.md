# `src/tab_child_motion.c`

> Source: [src/tab_child_motion.c:1](../../src/tab_child_motion.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`child_motion`](#child_motion), [`child_motion_free`](#child_motion_free)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_motion_c__child_motion(["child_motion"])
    n_src_tab_internal_h__prof_now_ms["tab_internal.prof_now_ms"]
    n_src_tab_child_motion_c__child_motion -.-> n_src_tab_internal_h__prof_now_ms
```

## Functions

<a id="child_motion"></a>

### `child_motion`

`function` | [src/tab_child_motion.c:17](../../src/tab_child_motion.c#L17)

```c
void child_motion(child_state *cs, const pv_view *v)
```

The view just derived starts or stops animations: their events (spec/motion.md 5).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `v` | `pv_view *` |  |  |

> **Inherited:** Documentation from [`child_motion`](#child_motion) (src/tab_internal.h:507).

*Calls:* [`prof_now_ms`](src.tab_internal.h.md#prof_now_ms)

---

<a id="child_motion_free"></a>

### `child_motion_free`

`function` | [src/tab_child_motion.c:25](../../src/tab_child_motion.c#L25)

```c
void child_motion_free(child_state *cs)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_motion.c:6](../../src/tab_child_motion.c#L6)

```c
#define _GNU_SOURCE
```

tab_child_motion -- the page's side of CSS animations and transitions (spec/motion.md 5): after each view the worker derives, what starts, ends or stops becomes the events its scripts listen to.

What is painted is the window's business; both sides run the same rules (motion.h).

---
