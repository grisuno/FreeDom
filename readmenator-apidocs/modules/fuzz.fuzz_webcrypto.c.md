# `fuzz/fuzz_webcrypto.c`

> Source: [fuzz/fuzz_webcrypto.c:1](../../fuzz/fuzz_webcrypto.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to

## Contents

- **Functions:** [`LLVMFuzzerTestOneInput`](#llvmfuzzertestoneinput)
- **Macros:** [`MAXN`](#maxn)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_fuzz_fuzz_webcrypto_c__MAXN(["MAXN"])
    n_include_webcrypto_h__wcr_ec_check["webcrypto.wcr_ec_check"]
    n_include_webcrypto_h__wcr_ec_pair_check["webcrypto.wcr_ec_pair_check"]
    n_include_webcrypto_h__wcr_pkcs8_decode["webcrypto.wcr_pkcs8_decode"]
    n_include_webcrypto_h__wcr_pkcs8_encode["webcrypto.wcr_pkcs8_encode"]
    n_include_webcrypto_h__wcr_point_len["webcrypto.wcr_point_len"]
    n_include_webcrypto_h__wcr_scalar_len["webcrypto.wcr_scalar_len"]
    n_include_webcrypto_h__wcr_spki_decode["webcrypto.wcr_spki_decode"]
    n_include_webcrypto_h__wcr_spki_encode["webcrypto.wcr_spki_encode"]
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_ec_check
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_ec_pair_check
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_pkcs8_decode
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_pkcs8_encode
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_point_len
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_scalar_len
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_spki_decode
    n_fuzz_fuzz_webcrypto_c__MAXN -.-> n_include_webcrypto_h__wcr_spki_encode
```

## Functions

<a id="llvmfuzzertestoneinput"></a>

### `LLVMFuzzerTestOneInput`

`function` | [fuzz/fuzz_webcrypto.c:74](../../fuzz/fuzz_webcrypto.c#L74)

```c
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `uint8_t *` |  |  |
| `size` | `size_t` |  |  |

**Returns:** `int`

---

## Macros

<a id="maxn"></a>

### `MAXN`

`macro` | [fuzz/fuzz_webcrypto.c:12](../../fuzz/fuzz_webcrypto.c#L12)

```c
#define MAXN
```

*Calls:* [`wcr_ec_check`](include.webcrypto.h.md#wcr_ec_check), [`wcr_ec_pair_check`](include.webcrypto.h.md#wcr_ec_pair_check), [`wcr_pkcs8_decode`](include.webcrypto.h.md#wcr_pkcs8_decode), [`wcr_pkcs8_encode`](include.webcrypto.h.md#wcr_pkcs8_encode), [`wcr_point_len`](include.webcrypto.h.md#wcr_point_len), [`wcr_scalar_len`](include.webcrypto.h.md#wcr_scalar_len), [`wcr_spki_decode`](include.webcrypto.h.md#wcr_spki_decode), [`wcr_spki_encode`](include.webcrypto.h.md#wcr_spki_encode)

---
