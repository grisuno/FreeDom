# `src/webfont.c`

> Source: [src/webfont.c:1](../../src/webfont.c#L1) | language `c` | coverage 12.5% | [API index](../index.md)

## Contents

- **Functions:** [`candidates`](#candidates), [`wf_list_free`](#wf_list_free), [`wf_ref_move`](#wf_ref_move), [`wf_supported_format`](#wf_supported_format), [`lower_ch`](#lower_ch), [`wf_declares_face`](#wf_declares_face), [`wf_scan`](#wf_scan)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webfont_c__wf_scan(["wf_scan"])
    n_src_webfont_c__lower_ch_368(["lower_ch"])
    n_src_webfont_c__wf_scan --> n_src_webfont_c__lower_ch_368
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

`function` | [src/webfont.c:49](../../src/webfont.c#L49)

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

`function` | [src/webfont.c:64](../../src/webfont.c#L64)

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

`function` | [src/webfont.c:74](../../src/webfont.c#L74)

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

`function` | [src/webfont.c:368](../../src/webfont.c#L368)

```c
&& lower_ch(s[k]) == 's' && k + 3 < bend && lower_ch(s[k + 1]) == 'r' && lower_ch...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `s[ ]` |  |  |

**Returns:** `&&`

*Called by:* [`wf_scan`](#wf_scan)

---

<a id="wf_declares_face"></a>

### `wf_declares_face`

`function` | [src/webfont.c:484](../../src/webfont.c#L484)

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

> **Inherited:** Documentation from [`wf_declares_face`](#wf_declares_face) (include/webfont.h:58).

---

<a id="wf_scan"></a>

### `wf_scan`

`function` | [src/webfont.c:496](../../src/webfont.c#L496)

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

*Calls:* [`lower_ch`](#lower_ch)

---
