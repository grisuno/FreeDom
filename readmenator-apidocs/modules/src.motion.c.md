# `src/motion.c`

> Source: [src/motion.c:1](../../src/motion.c#L1) | language `c` | coverage 41.7% | [API index](../index.md)

motion (mo_) -- implementation.

Contract: include/motion.h, spec/motion.md.

## Contents

- **Structs:** [`mo_run`](#mo_run), [`mo_el`](#mo_el), [`mo_state`](#mo_state)
- **Type Aliases:** [`to`](#to), [`spec`](#spec)
- **Functions:** [`mo_new`](#mo_new), [`mo_reset`](#mo_reset), [`mo_free`](#mo_free), [`mo_update`](#mo_update), [`mo_frame`](#mo_frame), [`mo_get`](#mo_get)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class to
    <<type_alias>> to
    class mo_run
    <<struct>> mo_run
    class spec
    <<type_alias>> spec
    class mo_el
    <<struct>> mo_el
    class mo_state
    <<struct>> mo_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_motion_c__mo_free(["mo_free"])
    n_src_motion_c__mo_reset(["mo_reset"])
    n_src_motion_c__mo_update(["mo_update"])
    n_src_motion_c__mo_frame(["mo_frame"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_shims_waapi_js__sample["waapi.sample"]
    n_src_motion_c__mo_free --> n_src_motion_c__mo_reset
    n_src_motion_c__mo_update --> n_src_motion_c__mo_frame
    n_src_motion_c__mo_update --> n_src_motion_c__mo_reset
    n_src_motion_c__mo_update -.-> n_src_wamr_glue_c__memcpy
    n_src_motion_c__mo_frame -.-> n_src_shims_waapi_js__sample
```

## Structs

<a id="mo_run"></a>

### `mo_run`

`struct` | [src/motion.c:10](../../src/motion.c#L10)

```c
typedef struct mo_run { /* one group on its way */
```

---

<a id="mo_el"></a>

### `mo_el`

`struct` | [src/motion.c:16](../../src/motion.c#L16)

```c
typedef struct mo_el
```

---

<a id="mo_state"></a>

### `mo_state`

`struct` | [src/motion.c:27](../../src/motion.c#L27)

```c
struct mo_state
```

---

## Type Aliases

<a id="to"></a>

### `to`

`type_alias` | [src/motion.c:9](../../src/motion.c#L9)

```c
typedef struct mo_run { /* one group on its way */ cmo_vals from, to;
```

---

<a id="spec"></a>

### `spec`

`type_alias` | [src/motion.c:15](../../src/motion.c#L15)

```c
typedef struct mo_el { int32_t node, spec;
```

---

## Functions

<a id="mo_new"></a>

### `mo_new`

`function` | [src/motion.c:33](../../src/motion.c#L33)

```c
mo_state *mo_new(void)
```

**Returns:** `mo_state *`

---

<a id="mo_reset"></a>

### `mo_reset`

`function` | [src/motion.c:35](../../src/motion.c#L35)

```c
void mo_reset(mo_state *s)
```

Forgets every element: another document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |

> **Inherited:** Documentation from [`mo_reset`](#mo_reset) (include/motion.h:25).

*Called by:* [`mo_free`](#mo_free), [`mo_update`](#mo_update)

---

<a id="mo_free"></a>

### `mo_free`

`function` | [src/motion.c:42](../../src/motion.c#L42)

```c
void mo_free(mo_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |

*Calls:* [`mo_reset`](#mo_reset)

---

<a id="mo_update"></a>

### `mo_update`

`function` | [src/motion.c:217](../../src/motion.c#L217)

```c
int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user)
```

The document as derived now.

An element already here whose value moved starts its transitions; one that was not here only shows its value; an animation of the same name goes on. t may be NULL (nothing moves). 0, or -1 without memory (nothing moves any more).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |
| `t` | `cmo_table *` |  |  |
| `now` | `double` |  |  |
| `fn` | `mo_event_fn` |  |  |
| `user` | `void *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mo_update`](#mo_update) (include/motion.h:29).

*Calls:* [`mo_frame`](#mo_frame), [`mo_reset`](#mo_reset), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="mo_frame"></a>

### `mo_frame`

`function` | [src/motion.c:252](../../src/motion.c#L252)

```c
int mo_frame(mo_state *s, double now)
```

Fixes the time mo_get answers for.

1 when something still changes with time.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |
| `now` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`mo_frame`](#mo_frame) (include/motion.h:31).

*Calls:* [`sample`](src.shims.waapi.js.md#sample)

*Called by:* [`mo_update`](#mo_update)

---

<a id="mo_get"></a>

### `mo_get`

`function` `const` | [src/motion.c:258](../../src/motion.c#L258)

```c
const cmo_vals *mo_get(const mo_state *s, int32_t node)
```

What replaces the element's own values in this frame (mask: which groups), or NULL.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |
| `node` | `int32_t` |  |  |

**Returns:** `cmo_vals *`

> **Inherited:** Documentation from [`mo_get`](#mo_get) (include/motion.h:33).

---
