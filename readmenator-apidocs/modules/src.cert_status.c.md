# `src/cert_status.c`

> Source: [src/cert_status.c:1](../../src/cert_status.c#L1) | language `c` | coverage 71.4% | [API index](../index.md)

cert_status -- see include/cert_status.h and spec/cert_status.md.

## Contents

- **Functions:** [`cst_judge`](#cst_judge), [`cst_must_staple`](#cst_must_staple), [`cst_refuses`](#cst_refuses), [`cst_install`](#cst_install)
- **Macros:** [`CST_SKEW_S`](#cst_skew_s), [`CST_FEATURE_STATUS`](#cst_feature_status)

## Functions

<a id="cst_judge"></a>

### `cst_judge`

`function` | [src/cert_status.c:50](../../src/cert_status.c#L50)

```c
cst_verdict cst_judge(const unsigned char *der, size_t n, X509 *leaf, STACK_OF(X509) *chain, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `der` | `unsigned char *` |  |  |
| `n` | `size_t` |  |  |
| `leaf` | `X509 *` |  |  |
| `chain` | `STACK_OF(X509) *` |  |  |
| `...` |  |  |  |

**Returns:** `cst_verdict`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cert_status.c.md#llvmfuzzertestoneinput)

---

<a id="cst_must_staple"></a>

### `cst_must_staple`

`function` | [src/cert_status.c:73](../../src/cert_status.c#L73)

```c
int cst_must_staple(const X509 *leaf)
```

1 when the certificate demands a staple (RFC 7633).

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `leaf` | `X509 *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cst_must_staple`](#cst_must_staple) (include/cert_status.h:26).

---

<a id="cst_refuses"></a>

### `cst_refuses`

`function` | [src/cert_status.c:83](../../src/cert_status.c#L83)

```c
int cst_refuses(cst_verdict v, int must_staple)
```

Pure policy: 1 when a connection with this verdict is refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `cst_verdict` |  |  |
| `must_staple` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cst_refuses`](#cst_refuses) (include/cert_status.h:29).

---

<a id="cst_install"></a>

### `cst_install`

`function` | [src/cert_status.c:131](../../src/cert_status.c#L131)

```c
void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused)
```

Judges every full handshake of ctx: the staple, then the public logs of [`logs`](tools.cert_logs.py.md#logs) (spec/cert_log.md).

A refusal aborts it before any request is sent and writes *refused, which must outlive the handshake and is never touched after it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `SSL_CTX *` |  |  |
| `logs` | `clg_list *` |  |  |
| `refused` | `cst_refusal *` |  |  |

> **Inherited:** Documentation from [`cst_install`](#cst_install) (include/cert_status.h:37).

---

## Macros

<a id="cst_skew_s"></a>

### `CST_SKEW_S`

`macro` | [src/cert_status.c:10](../../src/cert_status.c#L10)

```c
#define CST_SKEW_S
```

---

<a id="cst_feature_status"></a>

### `CST_FEATURE_STATUS`

`macro` | [src/cert_status.c:11](../../src/cert_status.c#L11)

```c
#define CST_FEATURE_STATUS
```

clocks disagree a little

---
