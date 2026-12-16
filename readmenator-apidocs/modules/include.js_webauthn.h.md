# `include/js_webauthn.h`

> Source: [include/js_webauthn.h:1](../../include/js_webauthn.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md).

## Contents

- **Functions:** [`jwa_install`](#jwa_install)

## Functions

<a id="jwa_install"></a>

### `jwa_install`

`function` | [include/js_webauthn.h:13](../../include/js_webauthn.h#L13)

```c
int jwa_install(js_context *ctx);
```

Defines Credential, PublicKeyCredential and the authenticator responses, and replaces the CredentialsContainer members.

Requires navigator.credentials (jrf_install). 0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---
