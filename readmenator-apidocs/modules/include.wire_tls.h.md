# `include/wire_tls.h`

> Source: [include/wire_tls.h:1](../../include/wire_tls.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello.

Trusted side only (the parent's fetcher).

## Contents

- **Structs:** [`wtl_opts`](#wtl_opts)
- **Functions:** [`closed`](#closed)

## Structs

<a id="wtl_opts"></a>

### `wtl_opts`

`struct` | [include/wire_tls.h:10](../../include/wire_tls.h#L10)

```c
typedef struct
```

---

## Functions

<a id="closed"></a>

### `closed`

`function` | [include/wire_tls.h:19](../../include/wire_tls.h#L19)

```c
* 0 when OpenSSL refused a part: the caller fails closed (no connection with a half profile). */ int wtl_apply(void *ssl_ctx, const wtl_opts *opts);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `profile` | `no connection with a half` |  |  |

**Returns:** `* 0 when OpenSSL refused a part: the caller fails`

---
