# `include/motion.h`

> Source: [include/motion.h:1](../../include/motion.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

## Contents

- **Type Aliases:** [`mo_state`](#mo_state)
- **Functions:** [`mo_new`](#mo_new), [`mo_free`](#mo_free), [`mo_reset`](#mo_reset), [`mo_update`](#mo_update), [`mo_frame`](#mo_frame), [`mo_get`](#mo_get)

## Type Aliases

<a id="mo_state"></a>

### `mo_state`

`type_alias` | [include/motion.h:14](../../include/motion.h#L14)

```c
typedef struct mo_state mo_state;
```

include "css_motion.h"

---

## Functions

<a id="mo_new"></a>

### `mo_new`

`function` | [include/motion.h:22](../../include/motion.h#L22)

```c
mo_state *mo_new(void);
```

**Returns:** `mo_state *`

---

<a id="mo_free"></a>

### `mo_free`

`function` | [include/motion.h:23](../../include/motion.h#L23)

```c
void mo_free(mo_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |

---

<a id="mo_reset"></a>

### `mo_reset`

`function` | [include/motion.h:25](../../include/motion.h#L25)

```c
void mo_reset(mo_state *s);
```

Forgets every element: another document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |

---

<a id="mo_update"></a>

### `mo_update`

`function` | [include/motion.h:29](../../include/motion.h#L29)

```c
int mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);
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

---

<a id="mo_frame"></a>

### `mo_frame`

`function` | [include/motion.h:31](../../include/motion.h#L31)

```c
int mo_frame(mo_state *s, double now);
```

Fixes the time mo_get answers for.

1 when something still changes with time.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |
| `now` | `double` |  |  |

**Returns:** `int`

---

<a id="mo_get"></a>

### `mo_get`

`function` `const` | [include/motion.h:33](../../include/motion.h#L33)

```c
const cmo_vals *mo_get(const mo_state *s, int32_t node);
```

What replaces the element's own values in this frame (mask: which groups), or NULL.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `mo_state *` |  |  |
| `node` | `int32_t` |  |  |

**Returns:** `cmo_vals *`

---
