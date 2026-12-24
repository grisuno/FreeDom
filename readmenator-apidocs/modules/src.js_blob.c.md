# `src/js_blob.c`

> Source: [src/js_blob.c:1](../../src/js_blob.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Classes:** [`Blob`](#blob), [`FileList`](#filelist), [`FormData`](#formdata)
- **Functions:** [`jbl_install`](#jbl_install), [`jbl_install_input`](#jbl_install_input)
- **Macros:** [`STR_`](#str_), [`STR`](#str)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class Blob
    class FileList
    class FormData
```

## Classes

<a id="blob"></a>

### `Blob`

`class` | [src/js_blob.c:31](../../src/js_blob.c#L31)

```c
" class Blob{ constructor(){ init(this,arguments[0],arguments[1],new.target===File?'File':'Blob'); }\n"
```

---

<a id="filelist"></a>

### `FileList`

`class` | [src/js_blob.c:50](../../src/js_blob.c#L50)

```c
" class FileList{ constructor(){ throw new TypeError('Illegal constructor.'); }\n"
```

---

<a id="formdata"></a>

### `FormData`

`class` | [src/js_blob.c:88](../../src/js_blob.c#L88)

```c
" class FormData{ constructor(){ var f=arguments[0]; Object.defineProperty(this,'_e',{value:[],writable:true,configurable:true}); if(f===undefined||f===null) return;\n"
```

---

## Functions

<a id="jbl_install"></a>

### `jbl_install`

`function` | [src/js_blob.c:160](../../src/js_blob.c#L160)

```c
int jbl_install(js_context *ctx)
```

Before the shims that build on Blob (js_dom_ext).

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jbl_install`](#jbl_install) (include/js_blob.h:26).

---

<a id="jbl_install_input"></a>

### `jbl_install_input`

`function` | [src/js_blob.c:162](../../src/js_blob.c#L162)

```c
int jbl_install_input(js_context *ctx)
```

After js_reflect: the members of <input type=file> and the form's files.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jbl_install_input`](#jbl_install_input) (include/js_blob.h:28).

---

## Macros

<a id="str_"></a>

### `STR_`

`macro` | [src/js_blob.c:9](../../src/js_blob.c#L9)

```c
#define STR_(x)
```

---

<a id="str"></a>

### `STR`

`macro` | [src/js_blob.c:10](../../src/js_blob.c#L10)

```c
#define STR(x)
```

---
