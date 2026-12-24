# `include/js_console.h`

> Source: [include/js_console.h:1](../../include/js_console.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`code`](#code), [`jcn_page_frame`](#jcn_page_frame)

## Functions

<a id="code"></a>

### `code`

`function` | [include/js_console.h:13](../../include/js_console.h#L13)

```c
* * What a page logs is formatted without running its code (no getter, no toString, no proxy trap) and stored with * the file, line and column of the call in the fb_buffer the runtime carries as its o
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `getter` | `no` |  |  |
| `toString` | `no` |  |  |
| `trap` | `no proxy` |  |  |

**Returns:** `* * What a page logs is formatted without running its`

---

<a id="jcn_page_frame"></a>

### `jcn_page_frame`

`function` | [include/js_console.h:22](../../include/js_console.h#L22)

```c
int jcn_page_frame(const char *stack, char *file, size_t cap, int *line, int *col);
```

The first frame of [`stack`](src.textfield.c.md#stack) that is not host code ("<name>"): 1 with its place, 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `stack` | `char *` |  |  |
| `file` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `line` | `int *` |  |  |
| `col` | `int *` |  |  |

**Returns:** `int`

---
