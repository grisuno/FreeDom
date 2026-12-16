# `include/js_mse.h`

> Source: [include/js_mse.h:1](../../include/js_mse.h#L1) | language `h` | coverage 20.0% | [API index](../index.md)

## Contents

- **Type Aliases:** [`jme_state`](#jme_state)
- **Functions:** [`here`](#here), [`jme_state_new`](#jme_state_new), [`jme_state_free`](#jme_state_free)

## Type Aliases

<a id="jme_state"></a>

### `jme_state`

`type_alias` | [include/js_mse.h:21](../../include/js_mse.h#L21)

```c
typedef struct jme_state jme_state;
```

The page's partial segments, one parser per SourceBuffer.

Outlives the JS context.

---

## Functions

<a id="here"></a>

### `here`

`function` | [include/js_mse.h:10](../../include/js_mse.h#L10)

```c
* into segments here (fmp4) and stored, timed and played by the parent. js_media drives a <video> * whose source is a MediaSource through __mseAttach. */ #include "js_dom.h" #include "mse_wire.h" /* O
```

**Returns:** `* into segments`

---

<a id="jme_state_new"></a>

### `jme_state_new`

`function` | [include/js_mse.h:22](../../include/js_mse.h#L22)

```c
jme_state *jme_state_new(jme_request_fn fn, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fn` | `jme_request_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `jme_state *`

---

<a id="jme_state_free"></a>

### `jme_state_free`

`function` | [include/js_mse.h:23](../../include/js_mse.h#L23)

```c
void jme_state_free(jme_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `jme_state *` |  |  |

---
