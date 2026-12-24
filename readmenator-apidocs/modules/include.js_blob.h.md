# `include/js_blob.h`

> Source: [include/js_blob.h:1](../../include/js_blob.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

## Contents

- **Functions:** [`jbl_install`](#jbl_install), [`jbl_install_input`](#jbl_install_input)
- **Macros:** [`JBL_SCHEME`](#jbl_scheme), [`JBL_PIECE_JS`](#jbl_piece_js), [`JBL_PIECE`](#jbl_piece)

## Functions

<a id="jbl_install"></a>

### `jbl_install`

`function` | [include/js_blob.h:26](../../include/js_blob.h#L26)

```c
int jbl_install(js_context *ctx);
```

Before the shims that build on Blob (js_dom_ext).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jbl_install_input"></a>

### `jbl_install_input`

`function` | [include/js_blob.h:28](../../include/js_blob.h#L28)

```c
int jbl_install_input(js_context *ctx);
```

After js_reflect: the members of <input type=file> and the form's files.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

## Macros

<a id="jbl_scheme"></a>

### `JBL_SCHEME`

`macro` | [include/js_blob.h:20](../../include/js_blob.h#L20)

```c
#define JBL_SCHEME
```

The address the worker asks the parent for a picked file's bytes: "freedom-file:TOKEN/OFFSET/LENGTH".

---

<a id="jbl_piece_js"></a>

### `JBL_PIECE_JS`

`macro` | [include/js_blob.h:22](../../include/js_blob.h#L22)

```c
#define JBL_PIECE_JS
```

Bytes of one piece.

---

<a id="jbl_piece"></a>

### `JBL_PIECE`

`macro` | [include/js_blob.h:23](../../include/js_blob.h#L23)

```c
#define JBL_PIECE
```

the same number, as script text

---
