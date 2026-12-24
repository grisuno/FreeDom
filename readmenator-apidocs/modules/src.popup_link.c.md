# `src/popup_link.c`

> Source: [src/popup_link.c:1](../../src/popup_link.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

## Contents

- **Functions:** [`pl_init`](#pl_init), [`pl_link`](#pl_link), [`pl_opener_of`](#pl_opener_of), [`pl_popup_of`](#pl_popup_of), [`pl_route`](#pl_route), [`pl_gone`](#pl_gone)

## Functions

<a id="pl_init"></a>

### `pl_init`

`function` | [src/popup_link.c:10](../../src/popup_link.c#L10)

```c
void pl_init(pl_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |

---

<a id="pl_link"></a>

### `pl_link`

`function` | [src/popup_link.c:28](../../src/popup_link.c#L28)

```c
int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)
```

Records that opener_uid opened popup_uid as [`token`](src.file_grant.c.md#token).

0 / -1 (zero uid, opener == popup, token out of 1..PL_MAX_TOKEN, popup already has an opener, (opener, token) already used, full table).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `opener_uid` | `uint32_t` |  |  |
| `popup_uid` | `uint32_t` |  |  |
| `token` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pl_link`](#pl_link) (include/popup_link.h:36).

---

<a id="pl_opener_of"></a>

### `pl_opener_of`

`function` | [src/popup_link.c:42](../../src/popup_link.c#L42)

```c
int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)
```

1 and the opener/token when popup_uid has a live opener; 0 otherwise.

Outputs may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `popup_uid` | `uint32_t` |  |  |
| `opener_uid` | `uint32_t *` |  |  |
| `token` | `int *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pl_opener_of`](#pl_opener_of) (include/popup_link.h:39).

---

<a id="pl_popup_of"></a>

### `pl_popup_of`

`function` | [src/popup_link.c:50](../../src/popup_link.c#L50)

```c
uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)
```

The popup opener_uid opened as token, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `opener_uid` | `uint32_t` |  |  |
| `token` | `int` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`pl_popup_of`](#pl_popup_of) (include/popup_link.h:42).

---

<a id="pl_route"></a>

### `pl_route`

`function` | [src/popup_link.c:55](../../src/popup_link.c#L55)

```c
int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap)
```

Routes a message from from_uid. id == 0: to its opener, rel "w<token>". id > 0: to its popup `id`, rel "o".

0 and dest/rel written; -1 when there is no such link or the buffer is short.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `from_uid` | `uint32_t` |  |  |
| `id` | `int` |  |  |
| `dest_uid` | `uint32_t *` |  |  |
| `rel` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`pl_route`](#pl_route) (include/popup_link.h:46).

---

<a id="pl_gone"></a>

### `pl_gone`

`function` | [src/popup_link.c:65](../../src/popup_link.c#L65)

```c
size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)
```

Tab uid is gone: removes every link it is part of and writes up to cap notifications (openers learn their popup [`token`](src.file_grant.c.md#token) closed; popups learn id 0, their opener is gone).

Returns how many were written; links beyond cap are removed all the same.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `uid` | `uint32_t` |  |  |
| `out` | `pl_note *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`pl_gone`](#pl_gone) (include/popup_link.h:51).

---
