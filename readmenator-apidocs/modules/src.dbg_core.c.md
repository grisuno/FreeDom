# `src/dbg_core.c`

> Source: [src/dbg_core.c:1](../../src/dbg_core.c#L1) | language `c` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`dbg_breaks_free`](#dbg_breaks_free), [`dbg_breaks_has`](#dbg_breaks_has), [`dbg_breaks_toggle`](#dbg_breaks_toggle), [`dbg_breaks_write`](#dbg_breaks_write), [`dbg_breaks_read`](#dbg_breaks_read), [`dbg_needs_depth`](#dbg_needs_depth), [`dbg_stmt`](#dbg_stmt), [`dbg_go`](#dbg_go)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_dbg_core_c__dbg_breaks_read(["dbg_breaks_read"])
    n_src_dbg_core_c__dbg_breaks_free(["dbg_breaks_free"])
    n_src_dbg_core_c__dbg_breaks_has(["dbg_breaks_has"])
    n_src_dbg_core_c__dbg_breaks_toggle(["dbg_breaks_toggle"])
    n_src_dbg_core_c__dbg_stmt(["dbg_stmt"])
    n_src_dbg_core_c__dbg_needs_depth(["dbg_needs_depth"])
    n_src_dbg_core_c__dbg_breaks_read --> n_src_dbg_core_c__dbg_breaks_free
    n_src_dbg_core_c__dbg_breaks_read --> n_src_dbg_core_c__dbg_breaks_has
    n_src_dbg_core_c__dbg_breaks_read --> n_src_dbg_core_c__dbg_breaks_toggle
    n_src_dbg_core_c__dbg_stmt --> n_src_dbg_core_c__dbg_needs_depth
```

## Functions

<a id="dbg_breaks_free"></a>

### `dbg_breaks_free`

`function` | [src/dbg_core.c:9](../../src/dbg_core.c#L9)

```c
void dbg_breaks_free(dbg_breaks *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |

*Called by:* [`dbg_breaks_read`](#dbg_breaks_read)

---

<a id="dbg_breaks_has"></a>

### `dbg_breaks_has`

`function` | [src/dbg_core.c:27](../../src/dbg_core.c#L27)

```c
int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line)
```

1 = there is one there.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dbg_breaks_has`](#dbg_breaks_has) (include/dbg_core.h:36).

*Called by:* [`dbg_breaks_read`](#dbg_breaks_read)

---

<a id="dbg_breaks_toggle"></a>

### `dbg_breaks_toggle`

`function` | [src/dbg_core.c:31](../../src/dbg_core.c#L31)

```c
int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line)
```

Adds or removes it: 1 = now set, 0 = now not, -1 = refused (full, OOM, a name or line out of range).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dbg_breaks_toggle`](#dbg_breaks_toggle) (include/dbg_core.h:38).

*Called by:* [`dbg_breaks_read`](#dbg_breaks_read)

---

<a id="dbg_breaks_write"></a>

### `dbg_breaks_write`

`function` | [src/dbg_core.c:47](../../src/dbg_core.c#L47)

```c
size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap)
```

One "<line>\t<file>\n" each, NUL-terminated.

The length, or (size_t)-1 when cap is short.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`dbg_breaks_write`](#dbg_breaks_write) (include/dbg_core.h:40).

---

<a id="dbg_breaks_read"></a>

### `dbg_breaks_read`

`function` | [src/dbg_core.c:59](../../src/dbg_core.c#L59)

```c
int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n)
```

Replaces b with what text[0,n) says.

0, or -1 for anything dbg_breaks_write cannot have written (b untouched).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `dbg_breaks *` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dbg_breaks_read`](#dbg_breaks_read) (include/dbg_core.h:42).

*Calls:* [`dbg_breaks_free`](#dbg_breaks_free), [`dbg_breaks_has`](#dbg_breaks_has), [`dbg_breaks_toggle`](#dbg_breaks_toggle)

---

<a id="dbg_needs_depth"></a>

### `dbg_needs_depth`

`function` | [src/dbg_core.c:80](../../src/dbg_core.c#L80)

```c
int dbg_needs_depth(const dbg_stepper *s)
```

Nonzero when dbg_stmt reads at->depth.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `dbg_stepper *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`dbg_needs_depth`](#dbg_needs_depth) (include/dbg_core.h:60).

*Called by:* [`dbg_stmt`](#dbg_stmt)

---

<a id="dbg_stmt"></a>

### `dbg_stmt`

`function` | [src/dbg_core.c:94](../../src/dbg_core.c#L94)

```c
dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int is_debugger_statement)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `dbg_stepper *` |  |  |
| `at` | `dbg_place *` |  |  |
| `is_debugger_statement` | `int` |  |  |

**Returns:** `dbg_why`

*Calls:* [`dbg_needs_depth`](#dbg_needs_depth)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_dbg_core.c.md#llvmfuzzertestoneinput)

---

<a id="dbg_go"></a>

### `dbg_go`

`function` | [src/dbg_core.c:106](../../src/dbg_core.c#L106)

```c
void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at)
```

The user lets it go on from `at`.

Any other command byte runs.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `dbg_stepper *` |  |  |
| `cmd` | `int` |  |  |
| `at` | `dbg_place *` |  |  |

> **Inherited:** Documentation from [`dbg_go`](#dbg_go) (include/dbg_core.h:65).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/dbg_core.c:1](../../src/dbg_core.c#L1)

```c
#define _GNU_SOURCE
```

---
