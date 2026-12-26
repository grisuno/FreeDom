# `include/js_debug.h`

> Source: [include/js_debug.h:1](../../include/js_debug.h#L1) | language `h` | coverage 55.6% | [API index](../index.md)

## Contents

- **Type Aliases:** [`js_debug`](#js_debug)
- **Functions:** [`jdbg_new`](#jdbg_new), [`jdbg_free`](#jdbg_free), [`jdbg_set_breaks`](#jdbg_set_breaks), [`jdbg_paused_ms`](#jdbg_paused_ms), [`jdbg_expose`](#jdbg_expose)
- **Macros:** [`JDBG_MAX_SOURCES`](#jdbg_max_sources), [`JDBG_MAX_BYTES`](#jdbg_max_bytes)

## Type Aliases

<a id="js_debug"></a>

### `js_debug`

`type_alias` | [include/js_debug.h:19](../../include/js_debug.h#L19)

```c
typedef struct js_debug js_debug;
```

of kept source, per page; past it a script is listed without text

---

## Functions

<a id="jdbg_new"></a>

### `jdbg_new`

`function` | [include/js_debug.h:27](../../include/js_debug.h#L27)

```c
js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx);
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

---

<a id="jdbg_free"></a>

### `jdbg_free`

`function` | [include/js_debug.h:28](../../include/js_debug.h#L28)

```c
void jdbg_free(js_debug *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

---

<a id="jdbg_set_breaks"></a>

### `jdbg_set_breaks`

`function` | [include/js_debug.h:31](../../include/js_debug.h#L31)

```c
int jdbg_set_breaks(js_debug *d, const char *text, size_t n);
```

The breakpoints, as dbg_breaks_write writes them.

0, or -1 (unchanged).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="jdbg_paused_ms"></a>

### `jdbg_paused_ms`

`function` | [include/js_debug.h:34](../../include/js_debug.h#L34)

```c
unsigned long jdbg_paused_ms(const js_debug *d);
```

Milliseconds the page has spent stopped: they are not the page's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

**Returns:** `unsigned long`

---

<a id="jdbg_expose"></a>

### `jdbg_expose`

`function` | [include/js_debug.h:38](../../include/js_debug.h#L38)

```c
int jdbg_expose(js_debug *d);
```

Puts __fbSources on the global for the REPL's shim to take: () = [{name,line,chars}], (i) = the text or null, (i, true) = an object with the lines a statement begins on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `js_debug *` |  |  |

**Returns:** `int`

---

## Macros

<a id="jdbg_max_sources"></a>

### `JDBG_MAX_SOURCES`

`macro` | [include/js_debug.h:17](../../include/js_debug.h#L17)

```c
#define JDBG_MAX_SOURCES
```

---

<a id="jdbg_max_bytes"></a>

### `JDBG_MAX_BYTES`

`macro` | [include/js_debug.h:18](../../include/js_debug.h#L18)

```c
#define JDBG_MAX_BYTES
```

---
