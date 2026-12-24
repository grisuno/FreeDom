# `include/popup_link.h`

> Source: [include/popup_link.h:1](../../include/popup_link.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`pl_link_entry`](#pl_link_entry), [`pl_table`](#pl_table), [`pl_note`](#pl_note)
- **Type Aliases:** [`opener`](#opener), [`e`](#e), [`dest`](#dest)
- **Functions:** [`pl_init`](#pl_init), [`pl_link`](#pl_link), [`pl_opener_of`](#pl_opener_of), [`pl_popup_of`](#pl_popup_of), [`pl_route`](#pl_route), [`pl_gone`](#pl_gone)
- **Macros:** [`PL_MAX_LINKS`](#pl_max_links), [`PL_MAX_TOKEN`](#pl_max_token), [`PL_REL_MAX`](#pl_rel_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class opener
    <<type_alias>> opener
    class pl_link_entry
    <<struct>> pl_link_entry
    class e
    <<type_alias>> e
    class pl_table
    <<struct>> pl_table
    class dest
    <<type_alias>> dest
    class pl_note
    <<struct>> pl_note
```

## Structs

<a id="pl_link_entry"></a>

### `pl_link_entry`

`struct` | [include/popup_link.h:21](../../include/popup_link.h#L21)

```c
typedef struct pl_link_entry
```

---

<a id="pl_table"></a>

### `pl_table`

`struct` | [include/popup_link.h:27](../../include/popup_link.h#L27)

```c
typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS]; } pl_table;
```

---

<a id="pl_note"></a>

### `pl_note`

`struct` | [include/popup_link.h:30](../../include/popup_link.h#L30)

```c
typedef struct pl_note { uint32_t dest; int id; } pl_note;
```

One notification produced when a tab goes away: deliver WIN_CLOSED(id) to dest.

---

## Type Aliases

<a id="opener"></a>

### `opener`

`type_alias` | [include/popup_link.h:20](../../include/popup_link.h#L20)

```c
typedef struct pl_link_entry { uint32_t opener;
```

"w65535" + NUL

---

<a id="e"></a>

### `e`

`type_alias` | [include/popup_link.h:26](../../include/popup_link.h#L26)

```c
typedef struct pl_table { pl_link_entry e[PL_MAX_LINKS];
```

---

<a id="dest"></a>

### `dest`

`type_alias` | [include/popup_link.h:30](../../include/popup_link.h#L30)

```c
typedef struct pl_note { uint32_t dest;
```

One notification produced when a tab goes away: deliver WIN_CLOSED(id) to dest.

---

## Functions

<a id="pl_init"></a>

### `pl_init`

`function` | [include/popup_link.h:32](../../include/popup_link.h#L32)

```c
void pl_init(pl_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_popup_link.c.md#llvmfuzzertestoneinput)

---

<a id="pl_link"></a>

### `pl_link`

`function` | [include/popup_link.h:36](../../include/popup_link.h#L36)

```c
int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_popup_link.c.md#llvmfuzzertestoneinput)

---

<a id="pl_opener_of"></a>

### `pl_opener_of`

`function` | [include/popup_link.h:39](../../include/popup_link.h#L39)

```c
int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token);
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

---

<a id="pl_popup_of"></a>

### `pl_popup_of`

`function` | [include/popup_link.h:42](../../include/popup_link.h#L42)

```c
uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token);
```

The popup opener_uid opened as token, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `pl_table *` |  |  |
| `opener_uid` | `uint32_t` |  |  |
| `token` | `int` |  |  |

**Returns:** `uint32_t`

---

<a id="pl_route"></a>

### `pl_route`

`function` | [include/popup_link.h:46](../../include/popup_link.h#L46)

```c
int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_popup_link.c.md#llvmfuzzertestoneinput)

---

<a id="pl_gone"></a>

### `pl_gone`

`function` | [include/popup_link.h:51](../../include/popup_link.h#L51)

```c
size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_popup_link.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="pl_max_links"></a>

### `PL_MAX_LINKS`

`macro` | [include/popup_link.h:17](../../include/popup_link.h#L17)

```c
#define PL_MAX_LINKS
```

---

<a id="pl_max_token"></a>

### `PL_MAX_TOKEN`

`macro` | [include/popup_link.h:18](../../include/popup_link.h#L18)

```c
#define PL_MAX_TOKEN
```

---

<a id="pl_rel_max"></a>

### `PL_REL_MAX`

`macro` | [include/popup_link.h:19](../../include/popup_link.h#L19)

```c
#define PL_REL_MAX
```

---
