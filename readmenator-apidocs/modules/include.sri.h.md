# `include/sri.h`

> Source: [include/sri.h:1](../../include/sri.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

## Contents

- **Functions:** [`sri_hash_ok`](#sri_hash_ok), [`sri_ok`](#sri_ok)
- **Macros:** [`SRI_REFUSED`](#sri_refused)

## Functions

<a id="sri_hash_ok"></a>

### `sri_hash_ok`

`function` | [include/sri.h:19](../../include/sri.h#L19)

```c
int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);
```

tok[0..n) is "sha256-<base64>" (sha384, sha512; no quotes, no options).

1 when data hashes to it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tok` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `data` | `void *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_sri.c.md#llvmfuzzertestoneinput)

---

<a id="sri_ok"></a>

### `sri_ok`

`function` | [include/sri.h:22](../../include/sri.h#L22)

```c
int sri_ok(const char *integrity, const void *data, size_t len);
```

An integrity attribute.

1 when data may be used: no known metadata, or a match of the strongest algorithm named.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `integrity` | `char *` |  |  |
| `data` | `void *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_sri.c.md#llvmfuzzertestoneinput), [`child_sri_ok`](src.tab_child.c.md#child_sri_ok)

---

## Macros

<a id="sri_refused"></a>

### `SRI_REFUSED`

`macro` | [include/sri.h:16](../../include/sri.h#L16)

```c
#define SRI_REFUSED
```

What the console says before the address of a refused resource.

---
