# `include/addon_api.h`

> Source: [include/addon_api.h:1](../../include/addon_api.h#L1) | language `h` | coverage 20.0% | [API index](../index.md)

## Contents

- **Structs:** [`aap_req`](#aap_req)
- **Enums:** [`aap_verb`](#aap_verb)
- **Type Aliases:** [`verb`](#verb)
- **Functions:** [`aap_origin_ok`](#aap_origin_ok), [`aap_parse`](#aap_parse)
- **Macros:** [`AAP_ORIGIN`](#aap_origin), [`AAP_ID_MAX`](#aap_id_max), [`AAP_URL_MAX`](#aap_url_max), [`AAP_HASH_HEX`](#aap_hash_hex)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class aap_verb
    <<enum>> aap_verb
    class verb
    <<type_alias>> verb
    class aap_req
    <<struct>> aap_req
```

## Structs

<a id="aap_req"></a>

### `aap_req`

`struct` | [include/addon_api.h:23](../../include/addon_api.h#L23)

```c
typedef struct aap_req
```

---

## Enums

<a id="aap_verb"></a>

### `aap_verb`

`enum` | [include/addon_api.h:21](../../include/addon_api.h#L21)

```c
typedef enum aap_verb { AAP_NONE = 0, AAP_GET, AAP_INSTALL, AAP_ENABLE, AAP_UNINSTALL } aap_verb;
```

---

## Type Aliases

<a id="verb"></a>

### `verb`

`type_alias` | [include/addon_api.h:22](../../include/addon_api.h#L22)

```c
typedef struct aap_req { aap_verb verb;
```

---

## Functions

<a id="aap_origin_ok"></a>

### `aap_origin_ok`

`function` | [include/addon_api.h:32](../../include/addon_api.h#L32)

```c
int aap_origin_ok(const char *url);
```

1 when a top-level document at url may use the API.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput), [`addons_from_page`](gui.bui_addons.c.md#addons_from_page), [`jam_install`](src.js_addons.c.md#jam_install)

---

<a id="aap_parse"></a>

### `aap_parse`

`function` | [include/addon_api.h:35](../../include/addon_api.h#L35)

```c
int aap_parse(const char *data, size_t len, aap_req *out);
```

One request.

0 on success; -1 (*out zeroed) for anything that is not exactly one.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `aap_req *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput), [`addons_from_page`](gui.bui_addons.c.md#addons_from_page)

---

## Macros

<a id="aap_origin"></a>

### `AAP_ORIGIN`

`macro` | [include/addon_api.h:16](../../include/addon_api.h#L16)

```c
#define AAP_ORIGIN
```

---

<a id="aap_id_max"></a>

### `AAP_ID_MAX`

`macro` | [include/addon_api.h:17](../../include/addon_api.h#L17)

```c
#define AAP_ID_MAX
```

---

<a id="aap_url_max"></a>

### `AAP_URL_MAX`

`macro` | [include/addon_api.h:18](../../include/addon_api.h#L18)

```c
#define AAP_URL_MAX
```

---

<a id="aap_hash_hex"></a>

### `AAP_HASH_HEX`

`macro` | [include/addon_api.h:19](../../include/addon_api.h#L19)

```c
#define AAP_HASH_HEX
```

---
