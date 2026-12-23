# `src/js_crypto.c`

> Source: [src/js_crypto.c:1](../../src/js_crypto.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md).

## Contents

- **Functions:** [`jcr_install`](#jcr_install)
- **Macros:** [`JCR_MAX_DATA`](#jcr_max_data)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_crypto_c__jcr_install(["jcr_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_crypto_c__jcr_install -.-> n_src_js_native_c__jn_host_eval
```

## Functions

<a id="jcr_install"></a>

### `jcr_install`

`function` | [src/js_crypto.c:614](../../src/js_crypto.c#L614)

```c
int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |
| `crypto` | `JSValueConst` |  |  |
| `digest_fn` | `JSValueConst` |  |  |

**Returns:** `int`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval)

*Called by:* [`PERF_ORIGIN_EPOCH`](src.js_env.c.md#perf_origin_epoch)

---

## Macros

<a id="jcr_max_data"></a>

### `JCR_MAX_DATA`

`macro` | [src/js_crypto.c:18](../../src/js_crypto.c#L18)

```c
#define JCR_MAX_DATA
```

---
