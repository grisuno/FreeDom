# `src/wire_tls.c`

> Source: [src/wire_tls.c:1](../../src/wire_tls.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

Firefox 153's ClientHello on an OpenSSL SSL_CTX (spec/wire_identity.md section 2.1).

## Contents

- **Functions:** [`wtl_apply`](#wtl_apply)

## Functions

<a id="wtl_apply"></a>

### `wtl_apply`

`function` | [src/wire_tls.c:68](../../src/wire_tls.c#L68)

```c
int wtl_apply(void *ssl_ctx, const wtl_opts *opts)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ssl_ctx` | `void *` |  |  |
| `opts` | `wtl_opts *` |  |  |

**Returns:** `int`

---
