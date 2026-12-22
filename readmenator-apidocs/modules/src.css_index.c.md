# `src/css_index.c`

> Source: [src/css_index.c:1](../../src/css_index.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

css_index -- see include/css_index.h and spec/css_index.md.

## Contents

- **Structs:** [`cix_run`](#cix_run)
- **Functions:** [`cix_free`](#cix_free), [`cix_candidates`](#cix_candidates), [`cix_build`](#cix_build), [`cix_build_ptrs`](#cix_build_ptrs)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_index_c__cix_build(["cix_build"])
    n_src_page_menu_c__build["page_menu.build"]
    n_src_css_index_c__cix_build_ptrs(["cix_build_ptrs"])
    n_src_css_index_c__cix_build -.-> n_src_page_menu_c__build
    n_src_css_index_c__cix_build_ptrs -.-> n_src_page_menu_c__build
```

## Structs

<a id="cix_run"></a>

### `cix_run`

`struct` | [src/css_index.c:96](../../src/css_index.c#L96)

```c
typedef struct
```

One sorted run of entries: the universal list, or the bucket of one key (entries with equal keys are stored in ascending selector order, see entry_cmp).

---

## Functions

<a id="cix_free"></a>

### `cix_free`

`function` | [src/css_index.c:40](../../src/css_index.c#L40)

```c
void cix_free(cix_index *idx)
```

Releases the index; idempotent.

Leaves it invalid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `cix_index *` |  |  |

> **Inherited:** Documentation from [`cix_free`](#cix_free) (include/css_index.h:44).

---

<a id="cix_candidates"></a>

### `cix_candidates`

`function` | [src/css_index.c:135](../../src/css_index.c#L135)

```c
size_t cix_candidates(const cix_index *idx, const css_element *el, uint32_t **buf, size_t *cap)
```

Candidates in ascending selector order without duplicates: a k-way merge of the (already sorted) universal list and the id, tag and class buckets, so no sort is needed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `cix_index *` |  |  |
| `el` | `css_element *` |  |  |
| `buf` | `uint32_t **` |  |  |
| `cap` | `size_t *` |  |  |

**Returns:** `size_t`

---

<a id="cix_build"></a>

### `cix_build`

`function` | [src/css_index.c:174](../../src/css_index.c#L174)

```c
void cix_build(const css_sel *sels, size_t n, cix_index *idx)
```

Builds the index over sels[0,n) into *idx, overwriting it (a built index must be cix_free'd first).

On OOM leaves *idx invalid (valid == 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sels` | `css_sel *` |  |  |
| `n` | `size_t` |  |  |
| `idx` | `cix_index *` |  |  |

> **Inherited:** Documentation from [`cix_build`](#cix_build) (include/css_index.h:38).

*Calls:* [`build`](src.page_menu.c.md#build)

---

<a id="cix_build_ptrs"></a>

### `cix_build_ptrs`

`function` | [src/css_index.c:176](../../src/css_index.c#L176)

```c
void cix_build_ptrs(css_sel *const *sels, size_t n, cix_index *idx)
```

Same over a table of pointers (a sheet keeps its selectors compact, one allocation each).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sels` | `css_sel *const *` |  |  |
| `n` | `size_t` |  |  |
| `idx` | `cix_index *` |  |  |

> **Inherited:** Documentation from [`cix_build_ptrs`](#cix_build_ptrs) (include/css_index.h:41).

*Calls:* [`build`](src.page_menu.c.md#build)

---
