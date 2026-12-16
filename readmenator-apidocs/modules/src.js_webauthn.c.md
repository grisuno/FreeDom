# `src/js_webauthn.c`

> Source: [src/js_webauthn.c:1](../../src/js_webauthn.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`jwa_install`](#jwa_install)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_webauthn_c__jwa_install(["jwa_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_webauthn_c__jwa_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_webauthn_c__jwa_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Functions

<a id="jwa_install"></a>

### `jwa_install`

`function` | [src/js_webauthn.c:102](../../src/js_webauthn.c#L102)

```c
int jwa_install(js_context *jc)
```

Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the CredentialsContainer members.

Requires navigator.credentials (jrf_install). 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jwa_install`](#jwa_install) (include/js_webauthn.h:13).

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
