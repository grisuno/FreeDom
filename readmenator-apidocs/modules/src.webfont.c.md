# `src/webfont.c`

> Source: [src/webfont.c:1](../../src/webfont.c#L1) | language `c` | coverage 27.3% | [API index](../index.md)

## Contents

- **Functions:** [`candidates`](#candidates), [`wf_list_free`](#wf_list_free), [`wf_ref_move`](#wf_ref_move), [`wf_supported_format`](#wf_supported_format), [`lower_ch`](#lower_ch), [`wf_declares_face`](#wf_declares_face), [`wf_scan`](#wf_scan), [`wf_weights_used`](#wf_weights_used), [`wf_only_faces`](#wf_only_faces), [`wf_new_faces`](#wf_new_faces)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webfont_c__lower_ch_370(["lower_ch"])
    n_src_csp_internal_h__is_ws["csp_internal.is_ws"]
    n_src_webfont_c__wf_only_faces(["wf_only_faces"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webfont_c__wf_new_faces(["wf_new_faces"])
    n_src_webfont_c__lower_ch_370 -.-> n_src_csp_internal_h__is_ws
    n_src_webfont_c__wf_only_faces -.-> n_src_wamr_glue_c__memcpy
    n_src_webfont_c__wf_new_faces -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="candidates"></a>

### `candidates`

`function` | [src/webfont.c:7](../../src/webfont.c#L7)

```c
* understanding just far enough to find candidates (family + first url() per * src entry + weight/style descriptors);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `descriptors` | `family + first url() per * src entry + weight/style` |  |  |

**Returns:** `* understanding just far enough to find`

---

<a id="wf_list_free"></a>

### `wf_list_free`

`function` | [src/webfont.c:50](../../src/webfont.c#L50)

```c
void wf_list_free(wf_list *l)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `wf_list *` |  |  |

---

<a id="wf_ref_move"></a>

### `wf_ref_move`

`function` | [src/webfont.c:65](../../src/webfont.c#L65)

```c
void wf_ref_move(wf_ref *dst, wf_ref *src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `wf_ref *` |  |  |
| `src` | `wf_ref *` |  |  |

---

<a id="wf_supported_format"></a>

### `wf_supported_format`

`function` | [src/webfont.c:75](../../src/webfont.c#L75)

```c
int wf_supported_format(const char *fmt)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fmt` | `char *` |  |  |

**Returns:** `int`

---

<a id="lower_ch"></a>

### `lower_ch`

`function` | [src/webfont.c:370](../../src/webfont.c#L370)

```c
&& lower_ch(s[k]) == 's' && k + 3 < bend && lower_ch(s[k + 1]) == 'r' && lower_ch...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `s[ ]` |  |  |

**Returns:** `&&`

*Calls:* [`is_ws`](src.csp_internal.h.md#is_ws)

---

<a id="wf_declares_face"></a>

### `wf_declares_face`

`function` | [src/webfont.c:486](../../src/webfont.c#L486)

```c
int wf_declares_face(const char *css, size_t len)
```

1 when css names an @font-face at all: only such a sheet is worth retaining for the font pass (a page may link hundreds of sheets and declare its faces in one).

Pure, no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wf_declares_face`](#wf_declares_face) (include/webfont.h:59).

---

<a id="wf_scan"></a>

### `wf_scan`

`function` | [src/webfont.c:544](../../src/webfont.c#L544)

```c
int wf_scan(const char *css, size_t len, wf_list *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `wf_list *` |  |  |

**Returns:** `int`

---

<a id="wf_weights_used"></a>

### `wf_weights_used`

`function` | [src/webfont.c:562](../../src/webfont.c#L562)

```c
unsigned wf_weights_used(const char *css, size_t len)
```

The weights the rules of css (or of a page's html) name outside its @font-face blocks -- font-weight, a `--*weight*` variable, the font shorthand: bit k for k * 100.

Pure, linear.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`wf_weights_used`](#wf_weights_used) (include/webfont.h:64).

---

<a id="wf_only_faces"></a>

### `wf_only_faces`

`function` | [src/webfont.c:596](../../src/webfont.c#L596)

```c
char *wf_only_faces(const char *css, size_t len, size_t *out_len)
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

> **Inherited:** Documentation from [`wf_only_faces`](#wf_only_faces) (include/webfont.h:69).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wf_new_faces"></a>

### `wf_new_faces`

`function` | [src/webfont.c:619](../../src/webfont.c#L619)

```c
size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `seen` | `wf_seen *` |  |  |
| `out` | `char **` |  |  |

**Returns:** `size_t`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
