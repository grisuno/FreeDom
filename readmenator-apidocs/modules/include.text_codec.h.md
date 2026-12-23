# `include/text_codec.h`

> Source: [include/text_codec.h:1](../../include/text_codec.h#L1) | language `h` | coverage 57.1% | [API index](../index.md)

## Contents

- **Structs:** [`tcd_state`](#tcd_state)
- **Enums:** [`tcd_encoding`](#tcd_encoding), [`tcd_status`](#tcd_status)
- **Type Aliases:** [`ignore_bom`](#ignore_bom)
- **Functions:** [`tcd_name`](#tcd_name), [`tcd_scrub`](#tcd_scrub)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class tcd_encoding
    <<enum>> tcd_encoding
    class tcd_status
    <<enum>> tcd_status
    class ignore_bom
    <<type_alias>> ignore_bom
    class tcd_state
    <<struct>> tcd_state
```

## Structs

<a id="tcd_state"></a>

### `tcd_state`

`struct` | [include/text_codec.h:19](../../include/text_codec.h#L19)

```c
typedef struct tcd_state
```

One decoder between two chunks.

Zero it, then set enc, fatal and ignore_bom.

---

## Enums

<a id="tcd_encoding"></a>

### `tcd_encoding`

`enum` | [include/text_codec.h:15](../../include/text_codec.h#L15)

```c
typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE, TCD_UTF16BE, TCD_WINDOWS_1252 } tcd_encoding;
```

---

<a id="tcd_status"></a>

### `tcd_status`

`enum` | [include/text_codec.h:16](../../include/text_codec.h#L16)

```c
typedef enum tcd_status { TCD_OK = 0, TCD_ERR_NULL_ARG, TCD_ERR_INVALID, TCD_ERR_NOMEM } tcd_status;
```

---

## Type Aliases

<a id="ignore_bom"></a>

### `ignore_bom`

`type_alias` | [include/text_codec.h:19](../../include/text_codec.h#L19)

```c
typedef struct tcd_state { uint8_t enc, fatal, ignore_bom;
```

One decoder between two chunks.

Zero it, then set enc, fatal and ignore_bom.

---

## Functions

<a id="tcd_name"></a>

### `tcd_name`

`function` `const` | [include/text_codec.h:29](../../include/text_codec.h#L29)

```c
const char *tcd_name(tcd_encoding e);
```

Its lowercase name, "" for TCD_NONE.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `tcd_encoding` |  |  |

**Returns:** `char *`

---

<a id="tcd_scrub"></a>

### `tcd_scrub`

`function` | [include/text_codec.h:36](../../include/text_codec.h#L36)

```c
void tcd_scrub(char *utf8, size_t n);
```

UTF-8 that may hold encoded lone surrogates: each becomes U+FFFD, in place (same length).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `utf8` | `char *` |  |  |
| `n` | `size_t` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_codec.c.md#llvmfuzzertestoneinput)

---
