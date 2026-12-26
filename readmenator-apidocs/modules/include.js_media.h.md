# `include/js_media.h`

> Source: [include/js_media.h:1](../../include/js_media.h#L1) | language `h` | coverage 33.3% | [API index](../index.md)

## Contents

- **Functions:** [`NULL`](#null), [`jm_touch`](#jm_touch)

## Functions

<a id="null"></a>

### `NULL`

`function` | [include/js_media.h:25](../../include/js_media.h#L25)

```c
* be NULL (drawImage(video) then draws nothing). Call before jn_seal. */ jd_status jm_install(js_context *ctx, jm_frames_fn frames, void *frames_ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nothing` | `drawImage(video) then draws` |  |  |

**Returns:** `* be`

---

<a id="jm_touch"></a>

### `jm_touch`

`function` | [include/js_media.h:30](../../include/js_media.h#L30)

```c
void jm_touch(js_context *ctx, dom_node_id node);
```

The page shows this <video>: it loads as its attributes say, even when no script ever touched it.

DOM_NODE_NONE: the page's <audio> elements, which no view shows. Idempotent per element; nothing on a page without jm_install.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node` | `dom_node_id` |  |  |

---
