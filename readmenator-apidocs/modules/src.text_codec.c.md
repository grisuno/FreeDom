# `src/text_codec.c`

> Source: [src/text_codec.c:1](../../src/text_codec.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

text_codec -- Encoding Standard decoders (spec/text_codec.md).

## Contents

- **Structs:** [`label_row`](#label_row)
- **Functions:** [`tcd_label`](#tcd_label), [`tcd_name`](#tcd_name), [`tcd_decode`](#tcd_decode), [`tcd_scrub`](#tcd_scrub)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_text_codec_c__tcd_decode(["tcd_decode"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_text_codec_c__tcd_scrub(["tcd_scrub"])
    n_src_text_codec_c__tcd_decode -.-> n_src_wamr_glue_c__memcpy
    n_src_text_codec_c__tcd_scrub -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="label_row"></a>

### `label_row`

`struct` `const` | [src/text_codec.c:7](../../src/text_codec.c#L7)

```c
typedef struct { const char *label; uint8_t enc; } label_row;
```

---

## Functions

<a id="tcd_label"></a>

### `tcd_label`

`function` | [src/text_codec.c:31](../../src/text_codec.c#L31)

```c
tcd_encoding tcd_label(const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `tcd_encoding`

---

<a id="tcd_name"></a>

### `tcd_name`

`function` `const` | [src/text_codec.c:44](../../src/text_codec.c#L44)

```c
const char *tcd_name(tcd_encoding e)
```

Its lowercase name, "" for TCD_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `tcd_encoding` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`tcd_name`](#tcd_name) (include/text_codec.h:29).

---

<a id="tcd_decode"></a>

### `tcd_decode`

`function` | [src/text_codec.c:97](../../src/text_codec.c#L97)

```c
tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `tcd_state *` |  |  |
| `in` | `uint8_t *` |  |  |
| `n` | `size_t` |  |  |
| `stream` | `int` |  |  |
| `out` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `tcd_status`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_codec.c.md#llvmfuzzertestoneinput)

---

<a id="tcd_scrub"></a>

### `tcd_scrub`

`function` | [src/text_codec.c:167](../../src/text_codec.c#L167)

```c
void tcd_scrub(char *s, size_t n)
```

UTF-8 that may hold encoded lone surrogates: each becomes U+FFFD, in place (same length).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

> **Inherited:** Documentation from [`tcd_scrub`](#tcd_scrub) (include/text_codec.h:36).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---
