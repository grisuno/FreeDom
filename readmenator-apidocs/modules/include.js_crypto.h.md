# `include/js_crypto.h`

> Source: [include/js_crypto.h:1](../../include/js_crypto.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).

## Contents

- **Functions:** [`digest`](#digest)

## Functions

<a id="digest"></a>

### `digest`

`function` | [include/js_crypto.h:10](../../include/js_crypto.h#L10)

```c
* digest_fn is the native digest(algorithm, data). 0 on success, -1 on failure. */ int jcr_install(JSContext *ctx, JSValueConst crypto, JSValueConst digest_fn);
```

**Returns:** `*`

---
