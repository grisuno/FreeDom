# `include/file_picker.h`

> Source: [include/file_picker.h:1](../../include/file_picker.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

## Contents

- **Structs:** [`fpk_entry`](#fpk_entry), [`fpk_layout`](#fpk_layout)
- **Enums:** [`fpk_part`](#fpk_part)
- **Type Aliases:** [`open`](#open)
- **Functions:** [`fpk_accepts`](#fpk_accepts), [`fpk_mime`](#fpk_mime), [`fpk_cmp`](#fpk_cmp), [`fpk_join`](#fpk_join), [`fpk_parent`](#fpk_parent), [`fpk_label`](#fpk_label), [`fpk_size_text`](#fpk_size_text), [`fpk_build`](#fpk_build), [`fpk_scroll`](#fpk_scroll), [`fpk_type`](#fpk_type)
- **Macros:** [`FPK_LABEL_MAX`](#fpk_label_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fpk_entry
    <<struct>> fpk_entry
    class fpk_part
    <<enum>> fpk_part
    class open
    <<type_alias>> open
    class fpk_layout
    <<struct>> fpk_layout
```

## Structs

<a id="fpk_entry"></a>

### `fpk_entry`

`struct` | [include/file_picker.h:22](../../include/file_picker.h#L22)

```c
typedef struct fpk_entry
```

---

<a id="fpk_layout"></a>

### `fpk_layout`

`struct` | [include/file_picker.h:33](../../include/file_picker.h#L33)

```c
typedef struct fpk_layout
```

---

## Enums

<a id="fpk_part"></a>

### `fpk_part`

`enum` | [include/file_picker.h:29](../../include/file_picker.h#L29)

```c
typedef enum fpk_part
```

---

## Type Aliases

<a id="open"></a>

### `open`

`type_alias` | [include/file_picker.h:32](../../include/file_picker.h#L32)

```c
typedef struct fpk_layout { chl_rect panel, title, up, path, places, list, all, cancel, open;
```

---

## Functions

<a id="fpk_accepts"></a>

### `fpk_accepts`

`function` | [include/file_picker.h:41](../../include/file_picker.h#L41)

```c
int fpk_accepts(const char *accept, const char *name);
```

1 when name satisfies the accept attribute (extensions, types, "image/" + "*").

NULL or blank: all.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `accept` | `char *` |  |  |
| `name` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_mime"></a>

### `fpk_mime`

`function` `const` | [include/file_picker.h:44](../../include/file_picker.h#L44)

```c
const char *fpk_mime(const char *name);
```

The MIME type a name's extension says, "" when unknown.

Static.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `char *`

*Called by:* [`fg_add`](src.file_grant.c.md#fg_add)

---

<a id="fpk_cmp"></a>

### `fpk_cmp`

`function` | [include/file_picker.h:47](../../include/file_picker.h#L47)

```c
int fpk_cmp(const fpk_entry *a, const fpk_entry *b);
```

Total order: directories first, then natural and ASCII case-insensitive.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `fpk_entry *` |  |  |
| `b` | `fpk_entry *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_join"></a>

### `fpk_join`

`function` | [include/file_picker.h:50](../../include/file_picker.h#L50)

```c
int fpk_join(const char *dir, const char *name, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_parent"></a>

### `fpk_parent`

`function` | [include/file_picker.h:53](../../include/file_picker.h#L53)

```c
int fpk_parent(const char *path, char *out, size_t cap);
```

The directory above an absolute path; "/" is its own. -1 when it does not fit or is not absolute.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_label"></a>

### `fpk_label`

`function` | [include/file_picker.h:56](../../include/file_picker.h#L56)

```c
size_t fpk_label(const char *name, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput), [`fg_add`](src.file_grant.c.md#fg_add)

---

<a id="fpk_size_text"></a>

### `fpk_size_text`

`function` | [include/file_picker.h:59](../../include/file_picker.h#L59)

```c
void fpk_size_text(uint64_t bytes, char *out, size_t cap);
```

"812 bytes", "4.2 MB".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `uint64_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

---

<a id="fpk_build"></a>

### `fpk_build`

`function` | [include/file_picker.h:62](../../include/file_picker.h#L62)

```c
int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_scroll"></a>

### `fpk_scroll`

`function` | [include/file_picker.h:68](../../include/file_picker.h#L68)

```c
size_t fpk_scroll(const fpk_layout *l, size_t first, long row);
```

The first row in view so that row is visible; row -1 only clamps.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `fpk_layout *` |  |  |
| `first` | `size_t` |  |  |
| `row` | `long` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

<a id="fpk_type"></a>

### `fpk_type`

`function` | [include/file_picker.h:71](../../include/file_picker.h#L71)

```c
long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_file_picker.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="fpk_label_max"></a>

### `FPK_LABEL_MAX`

`macro` | [include/file_picker.h:20](../../include/file_picker.h#L20)

```c
#define FPK_LABEL_MAX
```

---
