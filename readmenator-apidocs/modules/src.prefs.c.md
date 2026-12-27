# `src/prefs.c`

> Source: [src/prefs.c:1](../../src/prefs.c#L1) | language `c` | coverage 46.7% | [API index](../index.md)

## Contents

- **Functions:** [`prefs_init`](#prefs_init), [`prefs_free`](#prefs_free), [`prefs_bookmark_index`](#prefs_bookmark_index), [`prefs_bookmark_toggle`](#prefs_bookmark_toggle), [`prefs_history_add`](#prefs_history_add), [`prefs_history_forget`](#prefs_history_forget), [`prefs_history_join`](#prefs_history_join), [`prefs_format`](#prefs_format), [`prefs_parse`](#prefs_parse), [`prefs_history_remove`](#prefs_history_remove), [`prefs_bookmarks_clear`](#prefs_bookmarks_clear), [`prefs_suggest`](#prefs_suggest)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`PREFS_MAGIC`](#prefs_magic)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_prefs_c__prefs_free(["prefs_free"])
    n_src_prefs_c__prefs_bookmarks_clear(["prefs_bookmarks_clear"])
    n_src_prefs_c__prefs_bookmark_toggle(["prefs_bookmark_toggle"])
    n_src_prefs_c__prefs_bookmark_index(["prefs_bookmark_index"])
    n_src_prefs_c__prefs_parse(["prefs_parse"])
    n_src_prefs_c__prefs_init(["prefs_init"])
    n_include_zoom_h__zm_reset["zoom.zm_reset"]
    n_include_prefs_h__free["prefs.free"]
    n_src_prefs_c__prefs_history_add(["prefs_history_add"])
    n_src_prefs_c__prefs_history_forget(["prefs_history_forget"])
    n_src_prefs_c__prefs_format(["prefs_format"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_prefs_c__prefs_history_remove(["prefs_history_remove"])
    n_src_prefs_c__prefs_free --> n_src_prefs_c__prefs_bookmarks_clear
    n_src_prefs_c__prefs_bookmark_toggle --> n_src_prefs_c__prefs_bookmark_index
    n_src_prefs_c__prefs_parse --> n_src_prefs_c__prefs_free
    n_src_prefs_c__prefs_parse --> n_src_prefs_c__prefs_init
    n_src_prefs_c__prefs_init -.-> n_include_zoom_h__zm_reset
    n_src_prefs_c__prefs_free -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_bookmark_toggle -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_history_add -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_history_forget -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_format -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_parse -.-> n_src_wamr_glue_c__memcpy
    n_src_prefs_c__prefs_history_remove -.-> n_include_prefs_h__free
    n_src_prefs_c__prefs_bookmarks_clear -.-> n_include_prefs_h__free
```

## Functions

<a id="prefs_init"></a>

### `prefs_init`

`function` | [src/prefs.c:70](../../src/prefs.c#L70)

```c
void prefs_init(prefs_state *p)
```

Safe defaults (a virgin session: everything private/off, zoom 100%, remember_history on).

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |

> **Inherited:** Documentation from [`prefs_init`](#prefs_init) (include/prefs.h:74).

*Calls:* [`zm_reset`](include.zoom.h.md#zm_reset)

*Called by:* [`prefs_parse`](#prefs_parse)

---

<a id="prefs_free"></a>

### `prefs_free`

`function` | [src/prefs.c:81](../../src/prefs.c#L81)

```c
void prefs_free(prefs_state *p)
```

Releases owned lists.

Idempotent; NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |

> **Inherited:** Documentation from [`prefs_free`](#prefs_free) (include/prefs.h:77).

*Calls:* [`free`](include.prefs.h.md#free), [`prefs_bookmarks_clear`](#prefs_bookmarks_clear)

*Called by:* [`prefs_parse`](#prefs_parse)

---

<a id="prefs_bookmark_index"></a>

### `prefs_bookmark_index`

`function` | [src/prefs.c:128](../../src/prefs.c#L128)

```c
int prefs_bookmark_index(const prefs_state *p, const char *url)
```

Index of the bookmark with exactly that URL, or -1.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`prefs_bookmark_index`](#prefs_bookmark_index) (include/prefs.h:90).

*Called by:* [`prefs_bookmark_toggle`](#prefs_bookmark_toggle)

---

<a id="prefs_bookmark_toggle"></a>

### `prefs_bookmark_toggle`

`function` | [src/prefs.c:135](../../src/prefs.c#L135)

```c
prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url, const char *title, int *added)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `url` | `char *` |  |  |
| `title` | `char *` |  |  |
| `added` | `int *` |  |  |

**Returns:** `prefs_status`

*Calls:* [`free`](include.prefs.h.md#free), [`prefs_bookmark_index`](#prefs_bookmark_index)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_prefs.c.md#llvmfuzzertestoneinput)

---

<a id="prefs_history_add"></a>

### `prefs_history_add`

`function` | [src/prefs.c:155](../../src/prefs.c#L155)

```c
prefs_status prefs_history_add(prefs_state *p, const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `prefs_status`

*Calls:* [`free`](include.prefs.h.md#free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_prefs.c.md#llvmfuzzertestoneinput), [`remember_visit`](gui.bui_load.c.md#remember_visit)

---

<a id="prefs_history_forget"></a>

### `prefs_history_forget`

`function` | [src/prefs.c:184](../../src/prefs.c#L184)

```c
void prefs_history_forget(prefs_state *p)
```

A locked window (spec/profile.md 7). forget wipes the visits from memory; join puts those of saved after the ones made since, as far as they fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |

> **Inherited:** Documentation from [`prefs_history_forget`](#prefs_history_forget) (include/prefs.h:105).

*Calls:* [`free`](include.prefs.h.md#free)

---

<a id="prefs_history_join"></a>

### `prefs_history_join`

`function` | [src/prefs.c:195](../../src/prefs.c#L195)

```c
prefs_status prefs_history_join(prefs_state *p, const prefs_state *saved)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `saved` | `prefs_state *` |  |  |

**Returns:** `prefs_status`

---

<a id="prefs_format"></a>

### `prefs_format`

`function` | [src/prefs.c:206](../../src/prefs.c#L206)

```c
prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `prefs_status`

*Calls:* [`free`](include.prefs.h.md#free)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_prefs.c.md#llvmfuzzertestoneinput), [`profile_save`](src.profile.c.md#profile_save)

---

<a id="prefs_parse"></a>

### `prefs_parse`

`function` | [src/prefs.c:283](../../src/prefs.c#L283)

```c
prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `prefs_state *` |  |  |

**Returns:** `prefs_status`

*Calls:* [`prefs_free`](#prefs_free), [`prefs_init`](#prefs_init), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_prefs.c.md#llvmfuzzertestoneinput), [`profile_load`](src.profile.c.md#profile_load)

---

<a id="prefs_history_remove"></a>

### `prefs_history_remove`

`function` | [src/prefs.c:393](../../src/prefs.c#L393)

```c
void prefs_history_remove(prefs_state *p, size_t i)
```

Forgets one visit.

An index that is not there does nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `i` | `size_t` |  |  |

> **Inherited:** Documentation from [`prefs_history_remove`](#prefs_history_remove) (include/prefs.h:109).

*Calls:* [`free`](include.prefs.h.md#free)

---

<a id="prefs_bookmarks_clear"></a>

### `prefs_bookmarks_clear`

`function` | [src/prefs.c:400](../../src/prefs.c#L400)

```c
void prefs_bookmarks_clear(prefs_state *p)
```

Drops the bookmarks kept here before they had a file of their own (spec/bookmarks.md 2).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |

> **Inherited:** Documentation from [`prefs_bookmarks_clear`](#prefs_bookmarks_clear) (include/prefs.h:112).

*Calls:* [`free`](include.prefs.h.md#free)

*Called by:* [`prefs_free`](#prefs_free)

---

<a id="prefs_suggest"></a>

### `prefs_suggest`

`function` | [src/prefs.c:411](../../src/prefs.c#L411)

```c
int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *query, char *out, size_t row_len, int max_rows)
```

Omnibox autocomplete: up to max_rows distinct URLs matching query (case- insensitive) written to out (rows of row_len bytes, NUL-terminated), from the n_marks bookmarks and the history.

Priority: bookmark-prefix, history-prefix, bookmark-substring (URL or title), history-substring; "prefix" also matches past the scheme and a leading "www.". Empty query matches everything (bookmarks first). Returns the count written. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `prefs_state *` |  |  |
| `marks` | `prefs_entry *` |  |  |
| `n_marks` | `size_t` |  |  |
| `query` | `char *` |  |  |
| `out` | `char *` |  |  |
| `row_len` | `size_t` |  |  |
| `max_rows` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`prefs_suggest`](#prefs_suggest) (include/prefs.h:120).

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/prefs.c:11](../../src/prefs.c#L11)

```c
#define _POSIX_C_SOURCE
```

---

<a id="prefs_magic"></a>

### `PREFS_MAGIC`

`macro` | [src/prefs.c:24](../../src/prefs.c#L24)

```c
#define PREFS_MAGIC
```

---
