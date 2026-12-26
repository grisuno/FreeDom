# `src/ext_install.c`

> Source: [src/ext_install.c:1](../../src/ext_install.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`xi_offer`](#xi_offer), [`xi_stem`](#xi_stem), [`xi_status_text`](#xi_status_text), [`xi_check`](#xi_check)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_ext_install_c__xi_check(["xi_check"])
    n_src_ext_install_c__xi_stem(["xi_stem"])
    n_src_ext_install_c___POSIX_C_SOURCE(["_POSIX_C_SOURCE"])
    n_src_csp_internal_h__lower["csp_internal.lower"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get_str["json_lite.jsl_get_str"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_utf8_step_h__u8_label["utf8_step.u8_label"]
    n_include_webext_h__wx_i18n_expand["webext.wx_i18n_expand"]
    n_include_webext_h__wx_manifest_free["webext.wx_manifest_free"]
    n_include_zip_read_h__zr_crx_payload["zip_read.zr_crx_payload"]
    n_include_zip_read_h__zr_find["zip_read.zr_find"]
    n_include_zip_read_h__zr_free["zip_read.zr_free"]
    n_include_zip_read_h__zr_open["zip_read.zr_open"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_webext_c__wx_manifest_parse["webext.wx_manifest_parse"]
    n_src_zip_read_c__zr_extract["zip_read.zr_extract"]
    n_src_ext_install_c__xi_check --> n_src_ext_install_c__xi_stem
    n_src_ext_install_c___POSIX_C_SOURCE -.-> n_src_csp_internal_h__lower
    n_src_ext_install_c__xi_check -.-> n_include_json_lite_h__jsl_free
    n_src_ext_install_c__xi_check -.-> n_include_json_lite_h__jsl_get_str
    n_src_ext_install_c__xi_check -.-> n_include_json_lite_h__jsl_parse
    n_src_ext_install_c__xi_check -.-> n_include_json_lite_h__jsl_root
    n_src_ext_install_c__xi_check -.-> n_include_utf8_step_h__u8_label
    n_src_ext_install_c__xi_check -.-> n_include_webext_h__wx_i18n_expand
    n_src_ext_install_c__xi_check -.-> n_include_webext_h__wx_manifest_free
    n_src_ext_install_c__xi_check -.-> n_include_zip_read_h__zr_crx_payload
    n_src_ext_install_c__xi_check -.-> n_include_zip_read_h__zr_find
    n_src_ext_install_c__xi_check -.-> n_include_zip_read_h__zr_free
    n_src_ext_install_c__xi_check -.-> n_include_zip_read_h__zr_open
    n_src_ext_install_c__xi_check -.-> n_src_json_lite_c__jsl_type_of
    n_src_ext_install_c__xi_check -.-> n_src_wamr_glue_c__memcpy
    n_src_ext_install_c__xi_check -.-> n_src_webext_c__wx_manifest_parse
    n_src_ext_install_c__xi_check -.-> n_src_zip_read_c__zr_extract
```

## Functions

<a id="xi_offer"></a>

### `xi_offer`

`function` | [src/ext_install.c:34](../../src/ext_install.c#L34)

```c
int xi_offer(const char *url, const char *content_type)
```

1 when the response is a package to offer: a package Content-Type, or a URL path ending in .xpi/.crx (query and fragment ignored).

NULL-safe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `content_type` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`xi_offer`](#xi_offer) (include/ext_install.h:46).

---

<a id="xi_stem"></a>

### `xi_stem`

`function` | [src/ext_install.c:51](../../src/ext_install.c#L51)

```c
int xi_stem(const char *src, char *out, size_t cap)
```

src as a file stem: outside the alphabet becomes '_', no leading '.', bounded.

0 when nothing usable is left.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`xi_check`](#xi_check)

---

<a id="xi_status_text"></a>

### `xi_status_text`

`function` `const` | [src/ext_install.c:140](../../src/ext_install.c#L140)

```c
const char *xi_status_text(xi_status st)
```

A fixed English sentence for st (never NULL).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `xi_status` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`xi_status_text`](#xi_status_text) (include/ext_install.h:56).

---

<a id="xi_check"></a>

### `xi_check`

`function` | [src/ext_install.c:152](../../src/ext_install.c#L152)

```c
xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `xi_info *` |  |  |

**Returns:** `xi_status`

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get_str`](include.json_lite.h.md#jsl_get_str), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`u8_label`](include.utf8_step.h.md#u8_label), [`wx_i18n_expand`](include.webext.h.md#wx_i18n_expand), [`wx_manifest_free`](include.webext.h.md#wx_manifest_free), [`zr_crx_payload`](include.zip_read.h.md#zr_crx_payload), [`zr_find`](include.zip_read.h.md#zr_find), [`zr_free`](include.zip_read.h.md#zr_free), [`zr_open`](include.zip_read.h.md#zr_open), [`xi_stem`](#xi_stem) and 4 more

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_install.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/ext_install.c:7](../../src/ext_install.c#L7)

```c
#define _POSIX_C_SOURCE
```

*Calls:* [`lower`](src.csp_internal.h.md#lower)

---
