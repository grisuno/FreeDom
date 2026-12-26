# `include/js_dynscript.h`

> Source: [include/js_dynscript.h:1](../../include/js_dynscript.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`own`](#own), [`jds_parser_done`](#jds_parser_done)

## Functions

<a id="own"></a>

### `own`

`function` | [include/js_dynscript.h:12](../../include/js_dynscript.h#L12)

```c
* Each one runs as a program of its own (its let/const are global, its errors carry its address), from the * parent-gated fetch, and its promises settle while document.currentScript is still that elem
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `global` | `its let/const are` |  |  |
| `address` | `its errors carry its` |  |  |

**Returns:** `* Each one runs as a program of its`

---

<a id="jds_parser_done"></a>

### `jds_parser_done`

`function` | [include/js_dynscript.h:20](../../include/js_dynscript.h#L20)

```c
void jds_parser_done(JSContext *ctx, const char *src, int ok);
```

The parser's own <script src> (not async) ran, or could not be fetched: its element gets load or error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |
| `src` | `char *` |  |  |
| `ok` | `int` |  |  |

---
