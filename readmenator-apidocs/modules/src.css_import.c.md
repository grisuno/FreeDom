# `src/css_import.c`

> Source: [src/css_import.c:1](../../src/css_import.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

css_import -- @import prelude reader (spec/css_import.md).

Pure: no I/O, no allocation, no global state. Every read is bounded by len.

## Contents

- **Functions:** [`ci_scan`](#ci_scan), [`ci_wrap`](#ci_wrap), [`ci_link_media`](#ci_link_media), [`ci_balanced`](#ci_balanced), [`ci_repair_braces`](#ci_repair_braces), [`ci_rebase_urls`](#ci_rebase_urls)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_import_c__ci_rebase_urls(["ci_rebase_urls"])
    n_gui_bui_tabs_c__resolve["bui_tabs.resolve"]
    n_include_css_import_h__url["css_import.url"]
    n_src_css_internal_h__emit["css_internal.emit"]
    n_src_css_import_c__ci_rebase_urls -.-> n_gui_bui_tabs_c__resolve
    n_src_css_import_c__ci_rebase_urls -.-> n_include_css_import_h__url
    n_src_css_import_c__ci_rebase_urls -.-> n_src_css_internal_h__emit
```

## Functions

<a id="ci_scan"></a>

### `ci_scan`

`function` | [src/css_import.c:156](../../src/css_import.c#L156)

```c
size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap)
```

Reads the leading @import rules of css[0,len) into out (at most cap).

Skips whitespace, comments, @charset and @layer statements; stops at the first other rule. A malformed or oversized import is ignored. NULL/0 args => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `ci_import *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ci_scan`](#ci_scan) (include/css_import.h:36).

---

<a id="ci_wrap"></a>

### `ci_wrap`

`function` | [src/css_import.c:194](../../src/css_import.c#L194)

```c
int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap)
```

Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {" (only the parts present) and close = the matching braces.

No condition => both empty. Returns 0, or -1 when an argument is NULL or a buffer is too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `im` | `ci_import *` |  |  |
| `open` | `char *` |  |  |
| `ocap` | `size_t` |  |  |
| `close` | `char *` |  |  |
| `ccap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ci_wrap`](#ci_wrap) (include/css_import.h:41).

---

<a id="ci_link_media"></a>

### `ci_link_media`

`function` | [src/css_import.c:220](../../src/css_import.c#L220)

```c
int ci_link_media(const char *m, size_t len, char *out, size_t cap)
```

Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the whitespace-trimmed list into out (NUL-terminated).

Any brace, semicolon, backslash, quote, comment opener/closer, '@', NUL or control byte, or a list that does not fit out / CI_COND_MAX, is CI_LM_SKIP. out is "" on every other verdict. NULL out or cap 0 => CI_LM_SKIP.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ci_link_media`](#ci_link_media) (include/css_import.h:53).

---

<a id="ci_balanced"></a>

### `ci_balanced`

`function` | [src/css_import.c:251](../../src/css_import.c#L251)

```c
int ci_balanced(const char *css, size_t len)
```

1 iff every comment and string in css[0,len) terminates and the braces outside them never go negative and end at zero; else 0.

NULL => 0 (empty text => 1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`ci_balanced`](#ci_balanced) (include/css_import.h:57).

---

<a id="ci_repair_braces"></a>

### `ci_repair_braces`

`function` | [src/css_import.c:274](../../src/css_import.c#L274)

```c
int ci_repair_braces(char *css, size_t len, size_t *missing)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `missing` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_import.c.md#llvmfuzzertestoneinput)

---

<a id="ci_rebase_urls"></a>

### `ci_rebase_urls`

`function` | [src/css_import.c:359](../../src/css_import.c#L359)

```c
int ci_rebase_urls(const char *css, size_t len, const char *base, ci_resolve_fn resolve, void *rctx, ci_emit_fn emit, void *ectx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `base` | `char *` |  |  |
| `resolve` | `ci_resolve_fn` |  |  |
| `rctx` | `void *` |  |  |
| `emit` | `ci_emit_fn` |  |  |
| `ectx` | `void *` |  |  |

**Returns:** `int`

*Calls:* [`resolve`](gui.bui_tabs.c.md#resolve), [`url`](include.css_import.h.md#url), [`emit`](src.css_internal.h.md#emit)

---
