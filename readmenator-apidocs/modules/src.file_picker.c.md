# `src/file_picker.c`

> Source: [src/file_picker.c:1](../../src/file_picker.c#L1) | language `c` | coverage 55.0% | [API index](../index.md)

## Contents

- **Functions:** [`fpk_mime`](#fpk_mime), [`fpk_accepts`](#fpk_accepts), [`fpk_cmp`](#fpk_cmp), [`fpk_join`](#fpk_join), [`fpk_parent`](#fpk_parent), [`fpk_label`](#fpk_label), [`fpk_size_text`](#fpk_size_text), [`fpk_build`](#fpk_build), [`fpk_hit`](#fpk_hit), [`fpk_scroll`](#fpk_scroll), [`fpk_type`](#fpk_type)
- **Macros:** [`PANEL_W`](#panel_w), [`MARGIN`](#margin), [`PAD`](#pad), [`PLACES_W`](#places_w), [`GAP`](#gap), [`BTN_W`](#btn_w), [`MIN_W`](#min_w), [`MIN_ROWS`](#min_rows)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_file_picker_c__fpk_parent(["fpk_parent"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_file_picker_c__fpk_label(["fpk_label"])
    n_include_utf8_step_h__u8_decode["utf8_step.u8_decode"]
    n_include_utf8_step_h__u8_is_hidden["utf8_step.u8_is_hidden"]
    n_src_file_picker_c__fpk_parent -.-> n_src_wamr_glue_c__memcpy
    n_src_file_picker_c__fpk_label -.-> n_include_utf8_step_h__u8_decode
    n_src_file_picker_c__fpk_label -.-> n_include_utf8_step_h__u8_is_hidden
    n_src_file_picker_c__fpk_label -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="fpk_mime"></a>

### `fpk_mime`

`function` `const` | [src/file_picker.c:36](../../src/file_picker.c#L36)

```c
const char *fpk_mime(const char *name)
```

The MIME type a name's extension says, "" when unknown.

Static.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`fpk_mime`](#fpk_mime) (include/file_picker.h:44).

---

<a id="fpk_accepts"></a>

### `fpk_accepts`

`function` | [src/file_picker.c:75](../../src/file_picker.c#L75)

```c
int fpk_accepts(const char *accept, const char *name)
```

1 when name satisfies the accept attribute (extensions, types, "image/" + "*").

NULL or blank: all.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `accept` | `char *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fpk_accepts`](#fpk_accepts) (include/file_picker.h:41).

---

<a id="fpk_cmp"></a>

### `fpk_cmp`

`function` | [src/file_picker.c:114](../../src/file_picker.c#L114)

```c
int fpk_cmp(const fpk_entry *a, const fpk_entry *b)
```

Total order: directories first, then natural and ASCII case-insensitive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `fpk_entry *` |  |  |
| `b` | `fpk_entry *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fpk_cmp`](#fpk_cmp) (include/file_picker.h:47).

---

<a id="fpk_join"></a>

### `fpk_join`

`function` | [src/file_picker.c:120](../../src/file_picker.c#L120)

```c
int fpk_join(const char *dir, const char *name, char *out, size_t cap)
```

dir + "/" + name. -1 (out "") when it does not fit or name is not one plain component.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dir` | `char *` |  |  |
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fpk_join`](#fpk_join) (include/file_picker.h:50).

---

<a id="fpk_parent"></a>

### `fpk_parent`

`function` | [src/file_picker.c:132](../../src/file_picker.c#L132)

```c
int fpk_parent(const char *path, char *out, size_t cap)
```

The directory above an absolute path; "/" is its own. -1 when it does not fit or is not absolute.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fpk_parent`](#fpk_parent) (include/file_picker.h:53).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="fpk_label"></a>

### `fpk_label`

`function` | [src/file_picker.c:146](../../src/file_picker.c#L146)

```c
size_t fpk_label(const char *name, char *out, size_t cap)
```

name as it can be shown: valid UTF-8 without control characters or bidi marks.

Returns its length.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fpk_label`](#fpk_label) (include/file_picker.h:56).

*Calls:* [`u8_decode`](include.utf8_step.h.md#u8_decode), [`u8_is_hidden`](include.utf8_step.h.md#u8_is_hidden), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="fpk_size_text"></a>

### `fpk_size_text`

`function` | [src/file_picker.c:167](../../src/file_picker.c#L167)

```c
void fpk_size_text(uint64_t bytes, char *out, size_t cap)
```

"812 bytes", "4.2 MB".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint64_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

> **Inherited:** Documentation from [`fpk_size_text`](#fpk_size_text) (include/file_picker.h:59).

---

<a id="fpk_build"></a>

### `fpk_build`

`function` | [src/file_picker.c:179](../../src/file_picker.c#L179)

```c
int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l)
```

Lays the panel out centred in the area under y = top. -1 (*l zeroed) when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `win_w` | `double` |  |  |
| `win_h` | `double` |  |  |
| `top` | `double` |  |  |
| `n_places` | `size_t` |  |  |
| `n_rows` | `size_t` |  |  |
| `l` | `fpk_layout *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`fpk_build`](#fpk_build) (include/file_picker.h:62).

---

<a id="fpk_hit"></a>

### `fpk_hit`

`function` | [src/file_picker.c:209](../../src/file_picker.c#L209)

```c
fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `fpk_layout *` |  |  |
| `first` | `size_t` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `index` | `size_t *` |  |  |

**Returns:** `fpk_part`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput), [`picker_hover`](gui.bui_picker.c.md#picker_hover), [`picker_press`](gui.bui_picker.c.md#picker_press)

---

<a id="fpk_scroll"></a>

### `fpk_scroll`

`function` | [src/file_picker.c:229](../../src/file_picker.c#L229)

```c
size_t fpk_scroll(const fpk_layout *l, size_t first, long row)
```

The first row in view so that row is visible; row -1 only clamps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `fpk_layout *` |  |  |
| `first` | `size_t` |  |  |
| `row` | `long` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`fpk_scroll`](#fpk_scroll) (include/file_picker.h:68).

---

<a id="fpk_type"></a>

### `fpk_type`

`function` | [src/file_picker.c:240](../../src/file_picker.c#L240)

```c
long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len)
```

The row whose name starts with prefix, looking from [`from`](include.smooth_scroll.h.md#from) on and around; -1 none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `fpk_entry *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `size_t` |  |  |
| `prefix` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `long`

> **Inherited:** Documentation from [`fpk_type`](#fpk_type) (include/file_picker.h:71).

---

## Macros

<a id="panel_w"></a>

### `PANEL_W`

`macro` | [src/file_picker.c:13](../../src/file_picker.c#L13)

```c
#define PANEL_W
```

---

<a id="margin"></a>

### `MARGIN`

`macro` | [src/file_picker.c:15](../../src/file_picker.c#L15)

```c
#define MARGIN
```

---

<a id="pad"></a>

### `PAD`

`macro` | [src/file_picker.c:16](../../src/file_picker.c#L16)

```c
#define PAD
```

kept free around the panel

---

<a id="places_w"></a>

### `PLACES_W`

`macro` | [src/file_picker.c:19](../../src/file_picker.c#L19)

```c
#define PLACES_W
```

---

<a id="gap"></a>

### `GAP`

`macro` | [src/file_picker.c:20](../../src/file_picker.c#L20)

```c
#define GAP
```

---

<a id="btn_w"></a>

### `BTN_W`

`macro` | [src/file_picker.c:22](../../src/file_picker.c#L22)

```c
#define BTN_W
```

---

<a id="min_w"></a>

### `MIN_W`

`macro` | [src/file_picker.c:24](../../src/file_picker.c#L24)

```c
#define MIN_W
```

---

<a id="min_rows"></a>

### `MIN_ROWS`

`macro` | [src/file_picker.c:25](../../src/file_picker.c#L25)

```c
#define MIN_ROWS
```

---
