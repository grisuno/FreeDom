# `src/sheet_cache.c`

> Source: [src/sheet_cache.c:1](../../src/sheet_cache.c#L1) | language `c` | coverage 85.7% | [API index](../index.md)

sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md.

## Contents

- **Structs:** [`shc_query`](#shc_query), [`shc_sheet`](#shc_sheet), [`shc_cache`](#shc_cache), [`shc_probe`](#shc_probe)
- **Functions:** [`shc_new`](#shc_new), [`shc_release`](#shc_release), [`shc_free`](#shc_free), [`shc_css`](#shc_css), [`shc_current`](#shc_current), [`shc_current_text`](#shc_current_text), [`shc_stats_get`](#shc_stats_get), [`shc_set_clock`](#shc_set_clock), [`shc_acquire`](#shc_acquire)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class shc_query
    <<struct>> shc_query
    class shc_sheet
    <<struct>> shc_sheet
    class shc_cache
    <<struct>> shc_cache
    class shc_probe
    <<struct>> shc_probe
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_sheet_cache_c__shc_free(["shc_free"])
    n_src_sheet_cache_c__shc_release(["shc_release"])
    n_src_sheet_cache_c__shc_current(["shc_current"])
    n_src_sheet_cache_c__shc_css(["shc_css"])
    n_src_sheet_cache_c__shc_acquire(["shc_acquire"])
    n_src_css_rebase_c__css_parse_scoped["css_rebase.css_parse_scoped"]
    n_src_sheet_cache_c__shc_free --> n_src_sheet_cache_c__shc_release
    n_src_sheet_cache_c__shc_current --> n_src_sheet_cache_c__shc_css
    n_src_sheet_cache_c__shc_acquire --> n_src_sheet_cache_c__shc_release
    n_src_sheet_cache_c__shc_acquire -.-> n_src_css_rebase_c__css_parse_scoped
```

## Structs

<a id="shc_query"></a>

### `shc_query`

`struct` | [src/sheet_cache.c:12](../../src/sheet_cache.c#L12)

```c
typedef struct shc_query
```

One question the parse asked the root matcher, and the answer it got.

---

<a id="shc_sheet"></a>

### `shc_sheet`

`struct` | [src/sheet_cache.c:17](../../src/sheet_cache.c#L17)

```c
struct shc_sheet
```

---

<a id="shc_cache"></a>

### `shc_cache`

`struct` | [src/sheet_cache.c:31](../../src/sheet_cache.c#L31)

```c
struct shc_cache
```

---

<a id="shc_probe"></a>

### `shc_probe`

`struct` | [src/sheet_cache.c:41](../../src/sheet_cache.c#L41)

```c
typedef struct shc_probe
```

Records what the root matcher is asked and what it answers.

The parse depends on the live DOM through these answers and nothing else, so a later derivation may reuse the sheet iff the matcher still answers every recorded question the same way.

---

## Functions

<a id="shc_new"></a>

### `shc_new`

`function` | [src/sheet_cache.c:92](../../src/sheet_cache.c#L92)

```c
shc_cache *shc_new(size_t max_text_bytes)
```

max_text_bytes: texts longer than this are parsed but never retained; 0 selects FC_SHC_MAX_TEXT_BYTES.

NULL on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `max_text_bytes` | `size_t` |  |  |

**Returns:** `shc_cache *`

> **Inherited:** Documentation from [`shc_new`](#shc_new) (include/sheet_cache.h:54).

---

<a id="shc_release"></a>

### `shc_release`

`function` | [src/sheet_cache.c:99](../../src/sheet_cache.c#L99)

```c
void shc_release(shc_sheet *s)
```

Drops one reference.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `shc_sheet *` |  |  |

> **Inherited:** Documentation from [`shc_release`](#shc_release) (include/sheet_cache.h:72).

*Called by:* [`shc_acquire`](#shc_acquire), [`shc_free`](#shc_free)

---

<a id="shc_free"></a>

### `shc_free`

`function` | [src/sheet_cache.c:104](../../src/sheet_cache.c#L104)

```c
void shc_free(shc_cache *c)
```

Drops the cache's own reference to its entry.

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `shc_cache *` |  |  |

> **Inherited:** Documentation from [`shc_free`](#shc_free) (include/sheet_cache.h:60).

*Calls:* [`shc_release`](#shc_release)

---

<a id="shc_css"></a>

### `shc_css`

`function` `const` | [src/sheet_cache.c:110](../../src/sheet_cache.c#L110)

```c
const css_sheet *shc_css(const shc_sheet *s)
```

The read-only sheet behind a handle; NULL when the parse itself failed (the css module treats a NULL sheet as empty) or s is NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `shc_sheet *` |  |  |

**Returns:** `css_sheet *`

> **Inherited:** Documentation from [`shc_css`](#shc_css) (include/sheet_cache.h:69).

*Called by:* [`shc_current`](#shc_current)

---

<a id="shc_current"></a>

### `shc_current`

`function` `const` | [src/sheet_cache.c:114](../../src/sheet_cache.c#L114)

```c
const css_sheet *shc_current(const shc_cache *c)
```

The retained sheet, or NULL when none is (borrowed until the next acquire).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `shc_cache *` |  |  |

**Returns:** `css_sheet *`

> **Inherited:** Documentation from [`shc_current`](#shc_current) (include/sheet_cache.h:75).

*Calls:* [`shc_css`](#shc_css)

---

<a id="shc_current_text"></a>

### `shc_current_text`

`function` `const` | [src/sheet_cache.c:118](../../src/sheet_cache.c#L118)

```c
const char *shc_current_text(const shc_cache *c, size_t *len)
```

The text that sheet was parsed from (borrowed likewise), its length in *len; NULL when none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `shc_cache *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`shc_current_text`](#shc_current_text) (include/sheet_cache.h:78).

---

<a id="shc_stats_get"></a>

### `shc_stats_get`

`function` | [src/sheet_cache.c:124](../../src/sheet_cache.c#L124)

```c
void shc_stats_get(const shc_cache *c, shc_stats *out)
```

Counters since shc_new; zeroes *out on a NULL cache.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `shc_cache *` |  |  |
| `out` | `shc_stats *` |  |  |

> **Inherited:** Documentation from [`shc_stats_get`](#shc_stats_get) (include/sheet_cache.h:81).

---

<a id="shc_set_clock"></a>

### `shc_set_clock`

`function` | [src/sheet_cache.c:176](../../src/sheet_cache.c#L176)

```c
void shc_set_clock(shc_cache *c, uint64_t (*now_us)(void))
```

A monotonic microsecond clock to time the parses with; the module reads none of its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `shc_cache *` |  |  |
| `void` | `uint64_t (*now_us)( )` |  |  |

> **Inherited:** Documentation from [`shc_set_clock`](#shc_set_clock) (include/sheet_cache.h:57).

---

<a id="shc_acquire"></a>

### `shc_acquire`

`function` | [src/sheet_cache.c:180](../../src/sheet_cache.c#L180)

```c
shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)
```

The parsed sheet for *key: the retained one when every input matches, a fresh parse otherwise. cache == NULL parses without retaining.

Returns NULL on a NULL key, a NULL text with len > 0, len == SIZE_MAX, or OOM of the handle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cache` | `shc_cache *` |  |  |
| `key` | `shc_key *` |  |  |

**Returns:** `shc_sheet *`

> **Inherited:** Documentation from [`shc_acquire`](#shc_acquire) (include/sheet_cache.h:65).

*Calls:* [`css_parse_scoped`](src.css_rebase.c.md#css_parse_scoped), [`shc_release`](#shc_release)

---
