# `include/webfont.h`

> Source: [include/webfont.h:1](../../include/webfont.h#L1) | language `h` | coverage 40.7% | [API index](../index.md)

## Contents

- **Structs:** [`wf_ref`](#wf_ref), [`wf_list`](#wf_list), [`wf_seen`](#wf_seen)
- **Type Aliases:** [`family`](#family), [`hash`](#hash)
- **Functions:** [`wf_scan`](#wf_scan), [`wf_declares_face`](#wf_declares_face), [`wf_list_free`](#wf_list_free), [`wf_weights_used`](#wf_weights_used), [`wf_only_faces`](#wf_only_faces), [`out`](#out), [`wf_new_faces`](#wf_new_faces), [`boundaries`](#boundaries), [`wf_supported_format`](#wf_supported_format), [`wf_name_hash`](#wf_name_hash), [`wf_weight_face`](#wf_weight_face)
- **Macros:** [`WF_FAMILY_MAX`](#wf_family_max), [`WF_URL_MAX`](#wf_url_max), [`WF_FORMAT_MAX`](#wf_format_max), [`WF_MAX_REFS`](#wf_max_refs), [`WF_MAX_FACE_BYTES`](#wf_max_face_bytes), [`WF_MAX_TOTAL_BYTES`](#wf_max_total_bytes), [`WF_DATA_URL_MAX`](#wf_data_url_max), [`WF_SEEN_MAX`](#wf_seen_max), [`WF_NEW_MAX_BYTES`](#wf_new_max_bytes)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class family
    <<type_alias>> family
    class wf_ref
    <<struct>> wf_ref
    wf_ref : here()
    class wf_list
    <<struct>> wf_list
    class hash
    <<type_alias>> hash
    class wf_seen
    <<struct>> wf_seen
```

## Structs

<a id="wf_ref"></a>

### `wf_ref`

`struct` | [include/webfont.h:31](../../include/webfont.h#L31)

```c
typedef struct wf_ref
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`here`](#wf_ref-here) | method |  |

<a id="wf_ref-here"></a>

#### `wf_ref.here`

`method` | [include/webfont.h:41](../../include/webfont.h#L41)

```c
* set with the decoded bytes owned here (freed by wf_list_free);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wf_list_free` | `freed by` |  |  |

**Returns:** `* set with the decoded bytes owned`

---

<a id="wf_list"></a>

### `wf_list`

`struct` | [include/webfont.h:49](../../include/webfont.h#L49)

```c
typedef struct wf_list
```

---

<a id="wf_seen"></a>

### `wf_seen`

`struct` | [include/webfont.h:77](../../include/webfont.h#L77)

```c
typedef struct wf_seen
```

The @font-face blocks of css that `seen` does not know yet, one after another, NUL-terminated and owned by the caller in *out (NULL for none); returns their length.

They are then known. The worker tells its parent with them which faces a script brought in (spec/webfont.md). Blocks past * WF_SEEN_MAX, or that do not fit WF_NEW_MAX_BYTES, are left out. Pure. define WF_SEEN_MAX      512 define WF_NEW_MAX_BYTES ((size_t)256u * 1024u)

---

## Type Aliases

<a id="family"></a>

### `family`

`type_alias` | [include/webfont.h:30](../../include/webfont.h#L30)

```c
typedef struct wf_ref { char family[WF_FAMILY_MAX];
```

Upper bound on a data: font URL string: it must decode within the face cap (base64 inflates 4/3), plus scheme/mime slack.

Longer is rejected before * decoding (fail closed, no big allocation). define WF_DATA_URL_MAX ((WF_MAX_FACE_BYTES * 4u) / 3u + 256u)

---

<a id="hash"></a>

### `hash`

`type_alias` | [include/webfont.h:77](../../include/webfont.h#L77)

```c
typedef struct wf_seen { unsigned long long hash[WF_SEEN_MAX];
```

The @font-face blocks of css that `seen` does not know yet, one after another, NUL-terminated and owned by the caller in *out (NULL for none); returns their length.

They are then known. The worker tells its parent with them which faces a script brought in (spec/webfont.md). Blocks past * WF_SEEN_MAX, or that do not fit WF_NEW_MAX_BYTES, are left out. Pure. define WF_SEEN_MAX      512 define WF_NEW_MAX_BYTES ((size_t)256u * 1024u)

---

## Functions

<a id="wf_scan"></a>

### `wf_scan`

`function` | [include/webfont.h:55](../../include/webfont.h#L55)

```c
int wf_scan(const char *css, size_t len, wf_list *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `wf_list *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont.c.md#llvmfuzzertestoneinput)

---

<a id="wf_declares_face"></a>

### `wf_declares_face`

`function` | [include/webfont.h:59](../../include/webfont.h#L59)

```c
int wf_declares_face(const char *css, size_t len);
```

1 when css names an @font-face at all: only such a sheet is worth retaining for the font pass (a page may link hundreds of sheets and declare its faces in one).

Pure, no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wf_list_free"></a>

### `wf_list_free`

`function` | [include/webfont.h:60](../../include/webfont.h#L60)

```c
void wf_list_free(wf_list *l);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `wf_list *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont.c.md#llvmfuzzertestoneinput)

---

<a id="wf_weights_used"></a>

### `wf_weights_used`

`function` | [include/webfont.h:64](../../include/webfont.h#L64)

```c
unsigned wf_weights_used(const char *css, size_t len);
```

The weights the rules of css (or of a page's html) name outside its @font-face blocks -- font-weight, a `--*weight*` variable, the font shorthand: bit k for k * 100.

Pure, linear.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `unsigned`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont.c.md#llvmfuzzertestoneinput), [`pgl_fonts_more`](src.page_load.c.md#pgl_fonts_more)

---

<a id="wf_only_faces"></a>

### `wf_only_faces`

`function` | [include/webfont.h:69](../../include/webfont.h#L69)

```c
char *wf_only_faces(const char *css, size_t len, size_t *out_len);
```

The @font-face blocks of css[0,len) and nothing else, one per line: what wf_scan reads of a sheet, a few KiB of the megabytes a site serves.

NUL-terminated, owned by the caller; "" when there is none, NULL on OOM. Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont.c.md#llvmfuzzertestoneinput)

---

<a id="out"></a>

### `out`

`function` | [include/webfont.h:72](../../include/webfont.h#L72)

```c
* owned by the caller in *out (NULL for none);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `none` | `NULL for` |  |  |

**Returns:** `* owned by the caller in *`

---

<a id="wf_new_faces"></a>

### `wf_new_faces`

`function` | [include/webfont.h:81](../../include/webfont.h#L81)

```c
size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `seen` | `wf_seen *` |  |  |
| `out` | `char **` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont.c.md#llvmfuzzertestoneinput)

---

<a id="boundaries"></a>

### `boundaries`

`function` | [include/webfont.h:85](../../include/webfont.h#L85)

```c
* boundaries (scan_inline accumulation, loader collection). */ void wf_ref_move(wf_ref *dst, wf_ref *src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `accumulation` | `scan_inline` |  |  |
| `collection` | `loader` |  |  |

**Returns:** `*`

---

<a id="wf_supported_format"></a>

### `wf_supported_format`

`function` | [include/webfont.h:88](../../include/webfont.h#L88)

```c
int wf_supported_format(const char *fmt);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fmt` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`WF_DATA_URL_MAX`](src.webfont_load.c.md#wf_data_url_max)

---

<a id="wf_name_hash"></a>

### `wf_name_hash`

`function` `inline` `static` | [include/webfont.h:97](../../include/webfont.h#L97)

```c
static inline unsigned wf_name_hash(const char *s, size_t n)
```

FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names.

The worker hashes the cascaded first-name, the parent hashes scanned @font-face families; equal names hash equal on both sides regardless of the author's capitalisation. Empty/NULL hashes to 0 (="no webfont"); a nonempty name that hashes to 0 is remapped to 1 so 0 keeps its single meaning. Pure, no allocation. Static inline (like the csel_* ASCII helpers) so the cascade side needs no new link edge: every css.o consumer already links.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `unsigned`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont_register.c.md#llvmfuzzertestoneinput), [`apply_decl`](src.css_rebase.c.md#apply_decl), [`tsh_webfont_register_weight`](src.text_shape.c.md#tsh_webfont_register_weight), [`WF_DATA_URL_MAX`](src.webfont_load.c.md#wf_data_url_max)

---

<a id="wf_weight_face"></a>

### `wf_weight_face`

`function` `inline` `static` | [include/webfont.h:111](../../include/webfont.h#L111)

```c
static inline unsigned wf_weight_face(unsigned h, int weight)
```

The face of family `h` (a wf_name_hash) at a weight that is neither of the registry's two, 400 and 700: another name for the same family, which text_shape undoes (weights go by hundreds).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `unsigned` |  |  |
| `weight` | `int` |  |  |

**Returns:** `unsigned`

*Called by:* [`pv_settle_weights`](src.page_view.c.md#pv_settle_weights), [`tsh_webfont_register_weight`](src.text_shape.c.md#tsh_webfont_register_weight), [`WF_DATA_URL_MAX`](src.webfont_load.c.md#wf_data_url_max)

---

## Macros

<a id="wf_family_max"></a>

### `WF_FAMILY_MAX`

`macro` | [include/webfont.h:20](../../include/webfont.h#L20)

```c
#define WF_FAMILY_MAX
```

---

<a id="wf_url_max"></a>

### `WF_URL_MAX`

`macro` | [include/webfont.h:21](../../include/webfont.h#L21)

```c
#define WF_URL_MAX
```

---

<a id="wf_format_max"></a>

### `WF_FORMAT_MAX`

`macro` | [include/webfont.h:22](../../include/webfont.h#L22)

```c
#define WF_FORMAT_MAX
```

---

<a id="wf_max_refs"></a>

### `WF_MAX_REFS`

`macro` | [include/webfont.h:23](../../include/webfont.h#L23)

```c
#define WF_MAX_REFS
```

---

<a id="wf_max_face_bytes"></a>

### `WF_MAX_FACE_BYTES`

`macro` | [include/webfont.h:24](../../include/webfont.h#L24)

```c
#define WF_MAX_FACE_BYTES
```

a font service declares one face per script: 120 for one CJK weight

---

<a id="wf_max_total_bytes"></a>

### `WF_MAX_TOTAL_BYTES`

`macro` | [include/webfont.h:25](../../include/webfont.h#L25)

```c
#define WF_MAX_TOTAL_BYTES
```

---

<a id="wf_data_url_max"></a>

### `WF_DATA_URL_MAX`

`macro` | [include/webfont.h:29](../../include/webfont.h#L29)

```c
#define WF_DATA_URL_MAX
```

Upper bound on a data: font URL string: it must decode within the face cap (base64 inflates 4/3), plus scheme/mime slack.

Longer is rejected before decoding (fail closed, no big allocation).

---

<a id="wf_seen_max"></a>

### `WF_SEEN_MAX`

`macro` | [include/webfont.h:75](../../include/webfont.h#L75)

```c
#define WF_SEEN_MAX
```

The @font-face blocks of css that `seen` does not know yet, one after another, NUL-terminated and owned by the caller in *out (NULL for none); returns their length.

They are then known. The worker tells its parent with them which faces a script brought in (spec/webfont.md). Blocks past WF_SEEN_MAX, or that do not fit WF_NEW_MAX_BYTES, are left out. Pure.

---

<a id="wf_new_max_bytes"></a>

### `WF_NEW_MAX_BYTES`

`macro` | [include/webfont.h:76](../../include/webfont.h#L76)

```c
#define WF_NEW_MAX_BYTES
```

---
