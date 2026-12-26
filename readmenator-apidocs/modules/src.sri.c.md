# `src/sri.c`

> Source: [src/sri.c:1](../../src/sri.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`sri_hash_ok`](#sri_hash_ok), [`sri_ok`](#sri_ok)
- **Macros:** [`PREFIX`](#prefix)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_sri_c__sri_ok(["sri_ok"])
    n_src_sri_c__sri_hash_ok(["sri_hash_ok"])
    n_src_sri_c__PREFIX(["PREFIX"])
    n_src_csp_internal_h__starts["csp_internal.starts"]
    n_include_sha2_h__sha_digest["sha2.sha_digest"]
    n_include_sha2_h__sha_digest_len["sha2.sha_digest_len"]
    n_src_csp_internal_h__next_token["csp_internal.next_token"]
    n_src_sri_c__sri_ok --> n_src_sri_c__sri_hash_ok
    n_src_sri_c__PREFIX -.-> n_src_csp_internal_h__starts
    n_src_sri_c__sri_hash_ok -.-> n_include_sha2_h__sha_digest
    n_src_sri_c__sri_hash_ok -.-> n_include_sha2_h__sha_digest_len
    n_src_sri_c__sri_ok -.-> n_src_csp_internal_h__next_token
```

## Functions

<a id="sri_hash_ok"></a>

### `sri_hash_ok`

`function` | [src/sri.c:27](../../src/sri.c#L27)

```c
int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len)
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

> **Inherited:** Documentation from [`sri_hash_ok`](#sri_hash_ok) (include/sri.h:19).

*Calls:* [`sha_digest`](include.sha2.h.md#sha_digest), [`sha_digest_len`](include.sha2.h.md#sha_digest_len)

*Called by:* [`sri_ok`](#sri_ok)

---

<a id="sri_ok"></a>

### `sri_ok`

`function` | [src/sri.c:50](../../src/sri.c#L50)

```c
int sri_ok(const char *integrity, const void *data, size_t len)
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

> **Inherited:** Documentation from [`sri_ok`](#sri_ok) (include/sri.h:22).

*Calls:* [`next_token`](src.csp_internal.h.md#next_token), [`sri_hash_ok`](#sri_hash_ok)

---

## Macros

<a id="prefix"></a>

### `PREFIX`

`macro` | [src/sri.c:12](../../src/sri.c#L12)

```c
#define PREFIX
```

*Calls:* [`starts`](src.csp_internal.h.md#starts)

---
