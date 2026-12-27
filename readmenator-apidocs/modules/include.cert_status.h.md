# `include/cert_status.h`

> Source: [include/cert_status.h:1](../../include/cert_status.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`cst_must_staple`](#cst_must_staple), [`cst_refuses`](#cst_refuses), [`cst_install`](#cst_install)
- **Macros:** [`CST_MAX_BYTES`](#cst_max_bytes)

## Functions

<a id="cst_must_staple"></a>

### `cst_must_staple`

`function` | [include/cert_status.h:26](../../include/cert_status.h#L26)

```c
int cst_must_staple(const X509 *leaf);
```

1 when the certificate demands a staple (RFC 7633).

NULL => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `leaf` | `X509 *` |  |  |

**Returns:** `int`

---

<a id="cst_refuses"></a>

### `cst_refuses`

`function` | [include/cert_status.h:29](../../include/cert_status.h#L29)

```c
int cst_refuses(cst_verdict v, int must_staple);
```

Pure policy: 1 when a connection with this verdict is refused.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `cst_verdict` |  |  |
| `must_staple` | `int` |  |  |

**Returns:** `int`

---

<a id="cst_install"></a>

### `cst_install`

`function` | [include/cert_status.h:37](../../include/cert_status.h#L37)

```c
void cst_install(SSL_CTX *ctx, const clg_list *logs, cst_refusal *refused);
```

Judges every full handshake of ctx: the staple, then the public logs of [`logs`](tools.cert_logs.py.md#logs) (spec/cert_log.md).

A refusal aborts it before any request is sent and writes *refused, which must outlive the handshake and is never touched after it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `SSL_CTX *` |  |  |
| `logs` | `clg_list *` |  |  |
| `refused` | `cst_refusal *` |  |  |

---

## Macros

<a id="cst_max_bytes"></a>

### `CST_MAX_BYTES`

`macro` | [include/cert_status.h:16](../../include/cert_status.h#L16)

```c
#define CST_MAX_BYTES
```

---
