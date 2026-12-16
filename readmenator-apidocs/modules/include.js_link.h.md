# `include/js_link.h`

> Source: [include/js_link.h:1](../../include/js_link.h#L1) | language `h` | coverage 50.0% | [API index](../index.md)

## Contents

- **Functions:** [`accepted`](#accepted), [`jl_start`](#jl_start), [`jl_fire`](#jl_fire)

## Functions

<a id="accepted"></a>

### `accepted`

`function` | [include/js_link.h:20](../../include/js_link.h#L20)

```c
* resource was accepted (load), 0 when refused (error), -1 when the link is gone (no event). */ typedef int (*jl_reply_fn)(void *ctx, uint32_t id, int status, const char *ctype, const char *body, size
```

**Returns:** `* resource was`

---

<a id="jl_start"></a>

### `jl_start`

`function` | [include/js_link.h:29](../../include/js_link.h#L29)

```c
int jl_start(js_context *ctx, uint32_t id, dom_node_id h, const char *url, const char *dest);
```

Starts the request of link id on element h. dest is "style" or "script"; a data: url is the caller's to answer, not the network's.

Returns 0, or -1 when it could not be queued.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `id` | `uint32_t` |  |  |
| `h` | `dom_node_id` |  |  |
| `url` | `char *` |  |  |
| `dest` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`child_links_sync`](src.tab_child_css.c.md#child_links_sync)

---

<a id="jl_fire"></a>

### `jl_fire`

`function` | [include/js_link.h:32](../../include/js_link.h#L32)

```c
int jl_fire(js_context *ctx, dom_node_id h, int ok);
```

Queues load (ok) or error on element h, as a task of its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `h` | `dom_node_id` |  |  |
| `ok` | `int` |  |  |

**Returns:** `int`

*Called by:* [`child_links_sync`](src.tab_child_css.c.md#child_links_sync)

---
