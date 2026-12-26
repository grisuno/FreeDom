# `include/js_webaudio.h`

> Source: [include/js_webaudio.h:1](../../include/js_webaudio.h#L1) | language `h` | coverage 20.0% | [API index](../index.md)

## Contents

- **Type Aliases:** [`jau_state`](#jau_state)
- **Functions:** [`jau_state_new`](#jau_state_new), [`jau_state_free`](#jau_state_free)
- **Macros:** [`JAU_MAX_CONTEXTS`](#jau_max_contexts)

## Type Aliases

<a id="jau_state"></a>

### `jau_state`

`type_alias` | [include/js_webaudio.h:24](../../include/js_webaudio.h#L24)

```c
typedef struct jau_state jau_state;
```

The page's contexts.

Outlives the JS context.

---

## Functions

<a id="jau_state_new"></a>

### `jau_state_new`

`function` | [include/js_webaudio.h:25](../../include/js_webaudio.h#L25)

```c
jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `play` | `jme_request_fn` |  |  |
| `decode` | `jau_decode_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `jau_state *`

---

<a id="jau_state_free"></a>

### `jau_state_free`

`function` | [include/js_webaudio.h:26](../../include/js_webaudio.h#L26)

```c
void jau_state_free(jau_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `jau_state *` |  |  |

---

## Macros

<a id="jau_max_contexts"></a>

### `JAU_MAX_CONTEXTS`

`macro` | [include/js_webaudio.h:18](../../include/js_webaudio.h#L18)

```c
#define JAU_MAX_CONTEXTS
```

---
