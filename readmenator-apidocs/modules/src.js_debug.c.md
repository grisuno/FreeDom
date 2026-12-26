# `src/js_debug.c`

> Source: [src/js_debug.c:1](../../src/js_debug.c#L1) | language `c` | coverage 26.3% | [API index](../index.md)

## Contents

- **Structs:** [`source`](#source), [`js_debug`](#js_debug), [`text`](#text), [`var`](#var), [`vars`](#vars)
- **Type Aliases:** [`at`](#at)
- **Functions:** [`puts_`](#puts_), [`jdbg_new`](#jdbg_new), [`jdbg_free`](#jdbg_free), [`jdbg_set_breaks`](#jdbg_set_breaks), [`jdbg_paused_ms`](#jdbg_paused_ms), [`jdbg_expose`](#jdbg_expose)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`MAX_FRAMES`](#max_frames), [`MAX_VARS`](#max_vars), [`AROUND`](#around), [`LINE_SHOWN`](#line_shown), [`EXPR_NAME`](#expr_name)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class source
    <<struct>> source
    class js_debug
    <<struct>> js_debug
    class text
    <<struct>> text
    class var
    <<struct>> var
    class at
    <<type_alias>> at
    class vars
    <<struct>> vars
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_debug_c__jdbg_new(["jdbg_new"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_debug_c__jdbg_free(["jdbg_free"])
    n_include_dbg_core_h__dbg_breaks_free["dbg_core.dbg_breaks_free"]
    n_src_js_debug_c__jdbg_set_breaks(["jdbg_set_breaks"])
    n_include_dbg_core_h__dbg_breaks_read["dbg_core.dbg_breaks_read"]
    n_src_js_debug_c__jdbg_new -.-> n_src_js_native_c__jn_host_eval
    n_src_js_debug_c__jdbg_new -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_debug_c__jdbg_free -.-> n_include_dbg_core_h__dbg_breaks_free
    n_src_js_debug_c__jdbg_set_breaks -.-> n_include_dbg_core_h__dbg_breaks_read
```

## Structs

<a id="source"></a>

### `source`

`struct` | [src/js_debug.c:20](../../src/js_debug.c#L20)

```c
typedef struct source
```

---

<a id="js_debug"></a>

### `js_debug`

`struct` | [src/js_debug.c:27](../../src/js_debug.c#L27)

```c
struct js_debug
```

---

<a id="text"></a>

### `text`

`struct` | [src/js_debug.c:44](../../src/js_debug.c#L44)

```c
typedef struct text { char *p; size_t n, cap; } text;
```

---

<a id="var"></a>

### `var`

`struct` | [src/js_debug.c:106](../../src/js_debug.c#L106)

```c
typedef struct var { char *name; JSValue v; int outer; } var;
```

---

<a id="vars"></a>

### `vars`

`struct` | [src/js_debug.c:107](../../src/js_debug.c#L107)

```c
typedef struct vars { var at[MAX_VARS]; size_t n; } vars;
```

---

## Type Aliases

<a id="at"></a>

### `at`

`type_alias` | [src/js_debug.c:107](../../src/js_debug.c#L107)

```c
typedef struct vars { var at[MAX_VARS];
```

---

## Functions

<a id="puts_"></a>

### `puts_`

`function` | [src/js_debug.c:155](../../src/js_debug.c#L155)

```c
puts_(&code, ")
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `code` |  |  |  |
| `"` |  |  |  |

*Called by:* [`wr_question`](src.web_request.c.md#wr_question)

---

<a id="jdbg_new"></a>

### `jdbg_new`

`function` | [src/js_debug.c:334](../../src/js_debug.c#L334)

```c
js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx)
```

Before any script of the page is compiled.

NULL on failure. The context must outlive it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js` | `js_context *` |  |  |
| `pause` | `jdbg_pause_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `js_debug *`

> **Inherited:** Documentation from [`jdbg_new`](#jdbg_new) (include/js_debug.h:27).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jdbg_free"></a>

### `jdbg_free`

`function` | [src/js_debug.c:358](../../src/js_debug.c#L358)

```c
void jdbg_free(js_debug *d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

*Calls:* [`dbg_breaks_free`](include.dbg_core.h.md#dbg_breaks_free)

---

<a id="jdbg_set_breaks"></a>

### `jdbg_set_breaks`

`function` | [src/js_debug.c:369](../../src/js_debug.c#L369)

```c
int jdbg_set_breaks(js_debug *d, const char *text_, size_t n)
```

The breakpoints, as dbg_breaks_write writes them.

0, or -1 (unchanged).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |
| `text_` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jdbg_set_breaks`](#jdbg_set_breaks) (include/js_debug.h:31).

*Calls:* [`dbg_breaks_read`](include.dbg_core.h.md#dbg_breaks_read)

---

<a id="jdbg_paused_ms"></a>

### `jdbg_paused_ms`

`function` | [src/js_debug.c:381](../../src/js_debug.c#L381)

```c
unsigned long jdbg_paused_ms(const js_debug *d)
```

Milliseconds the page has spent stopped: they are not the page's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

**Returns:** `unsigned long`

> **Inherited:** Documentation from [`jdbg_paused_ms`](#jdbg_paused_ms) (include/js_debug.h:34).

---

<a id="jdbg_expose"></a>

### `jdbg_expose`

`function` | [src/js_debug.c:410](../../src/js_debug.c#L410)

```c
int jdbg_expose(js_debug *d)
```

Puts __fbSources on the global for the REPL's shim to take: () = [{name,line,chars}], (i) = the text or null, (i, true) = an object with the lines a statement begins on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jdbg_expose`](#jdbg_expose) (include/js_debug.h:38).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_debug.c:1](../../src/js_debug.c#L1)

```c
#define _GNU_SOURCE
```

---

<a id="max_frames"></a>

### `MAX_FRAMES`

`macro` | [src/js_debug.c:14](../../src/js_debug.c#L14)

```c
#define MAX_FRAMES
```

---

<a id="max_vars"></a>

### `MAX_VARS`

`macro` | [src/js_debug.c:15](../../src/js_debug.c#L15)

```c
#define MAX_VARS
```

---

<a id="around"></a>

### `AROUND`

`macro` | [src/js_debug.c:16](../../src/js_debug.c#L16)

```c
#define AROUND
```

---

<a id="line_shown"></a>

### `LINE_SHOWN`

`macro` | [src/js_debug.c:17](../../src/js_debug.c#L17)

```c
#define LINE_SHOWN
```

source lines shown on each side of the stop

---

<a id="expr_name"></a>

### `EXPR_NAME`

`macro` | [src/js_debug.c:18](../../src/js_debug.c#L18)

```c
#define EXPR_NAME
```

---
