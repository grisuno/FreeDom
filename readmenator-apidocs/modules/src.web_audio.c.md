# `src/web_audio.c`

> Source: [src/web_audio.c:1](../../src/web_audio.c#L1) | language `c` | coverage 37.5% | [API index](../index.md)

## Contents

- **Functions:** [`wa_get`](#wa_get), [`wau_time`](#wau_time), [`wa_buf_new`](#wa_buf_new), [`wa_buf_drop`](#wa_buf_drop), [`wa_bus_size`](#wa_bus_size), [`wa_mix`](#wa_mix), [`wau_new`](#wau_new), [`wau_free`](#wau_free), [`wau_node`](#wau_node), [`wau_connect`](#wau_connect), [`link_nodes`](#link_nodes), [`wau_connect_param`](#wau_connect_param), [`wau_disconnect`](#wau_disconnect), [`wau_set`](#wau_set), [`wau_data`](#wau_data), [`wa_hold`](#wa_hold), [`wa_twiddle`](#wa_twiddle), [`wau_share`](#wau_share), [`wau_start`](#wau_start), [`wau_stop`](#wau_stop), [`wau_ended`](#wau_ended), [`wau_render`](#wau_render)
- **Macros:** [`WA_MAX_DEPTH`](#wa_max_depth)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_web_audio_c__wau_new(["wau_new"])
    n_src_web_audio_c__wau_free(["wau_free"])
    n_src_web_audio_c__wau_node(["wau_node"])
    n_src_web_audio_c__wau_connect_param(["wau_connect_param"])
    n_src_web_audio_c__link_nodes_232(["link_nodes"])
    n_src_web_audio_c__wau_disconnect(["wau_disconnect"])
    n_src_web_audio_c__wa_get(["wa_get"])
    n_src_web_audio_c__wau_set(["wau_set"])
    n_src_web_audio_c__wau_data(["wau_data"])
    n_src_web_audio_c__wa_buf_drop(["wa_buf_drop"])
    n_src_web_audio_c__wa_buf_new(["wa_buf_new"])
    n_src_web_audio_c__wau_share(["wau_share"])
    n_src_web_audio_c__wau_start(["wau_start"])
    n_src_web_audio_c__wau_time(["wau_time"])
    n_src_web_audio_c__wau_stop(["wau_stop"])
    n_src_web_audio_internal_h__wa_nodes_init["web_audio_internal.wa_nodes_init"]
    n_src_web_audio_internal_h__wa_analyser_size["web_audio_internal.wa_analyser_size"]
    n_src_web_audio_internal_h__wa_ir_ready["web_audio_internal.wa_ir_ready"]
    n_src_web_audio_internal_h__wa_wave_ready["web_audio_internal.wa_wave_ready"]
    n_include_image_decode_h__inputs["image_decode.inputs"]
    n_src_web_audio_c__wau_render(["wau_render"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_audio_c__wau_new --> n_src_web_audio_c__wau_free
    n_src_web_audio_c__wau_new --> n_src_web_audio_c__wau_node
    n_src_web_audio_c__wau_connect_param --> n_src_web_audio_c__link_nodes_232
    n_src_web_audio_c__wau_disconnect --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_set --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_data --> n_src_web_audio_c__wa_buf_drop
    n_src_web_audio_c__wau_data --> n_src_web_audio_c__wa_buf_new
    n_src_web_audio_c__wau_data --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_share --> n_src_web_audio_c__wa_buf_drop
    n_src_web_audio_c__wau_share --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_start --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_start --> n_src_web_audio_c__wau_time
    n_src_web_audio_c__wau_stop --> n_src_web_audio_c__wa_get
    n_src_web_audio_c__wau_node -.-> n_src_web_audio_internal_h__wa_nodes_init
    n_src_web_audio_c__wau_set -.-> n_src_web_audio_internal_h__wa_analyser_size
    n_src_web_audio_c__wau_data -.-> n_src_web_audio_internal_h__wa_ir_ready
    n_src_web_audio_c__wau_data -.-> n_src_web_audio_internal_h__wa_wave_ready
    n_src_web_audio_c__wau_start -.-> n_include_image_decode_h__inputs
    n_src_web_audio_c__wau_render -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="wa_get"></a>

### `wa_get`

`function` | [src/web_audio.c:13](../../src/web_audio.c#L13)

```c
wa_node *wa_get(const wau_ctx *c, int id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `wa_node *`

*Called by:* [`wau_data`](#wau_data), [`wau_disconnect`](#wau_disconnect), [`wau_set`](#wau_set), [`wau_share`](#wau_share), [`wau_start`](#wau_start), [`wau_stop`](#wau_stop)

---

<a id="wau_time"></a>

### `wau_time`

`function` | [src/web_audio.c:17](../../src/web_audio.c#L17)

```c
double wau_time(const wau_ctx *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

**Returns:** `double`

*Called by:* [`wau_start`](#wau_start)

---

<a id="wa_buf_new"></a>

### `wa_buf_new`

`function` | [src/web_audio.c:21](../../src/web_audio.c#L21)

```c
wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `ch` | `int` |  |  |
| `n` | `size_t` |  |  |
| `rate` | `double` |  |  |

**Returns:** `wa_buf *`

*Called by:* [`wau_data`](#wau_data)

---

<a id="wa_buf_drop"></a>

### `wa_buf_drop`

`function` | [src/web_audio.c:35](../../src/web_audio.c#L35)

```c
void wa_buf_drop(wau_ctx *c, wa_buf *b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `b` | `wa_buf *` |  |  |

*Called by:* [`wau_data`](#wau_data), [`wau_share`](#wau_share)

---

<a id="wa_bus_size"></a>

### `wa_bus_size`

`function` | [src/web_audio.c:42](../../src/web_audio.c#L42)

```c
int wa_bus_size(wa_bus *b, int ch)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wa_bus *` |  |  |
| `ch` | `int` |  |  |

**Returns:** `int`

---

<a id="wa_mix"></a>

### `wa_mix`

`function` | [src/web_audio.c:58](../../src/web_audio.c#L58)

```c
void wa_mix(wa_bus *dst, const float *src, int sch, int discrete)
```

Adds sch planes to dst with the up- and down-mixing of Web Audio 4.2.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `wa_bus *` |  |  |
| `src` | `float *` |  |  |
| `sch` | `int` |  |  |
| `discrete` | `int` |  |  |

---

<a id="wau_new"></a>

### `wau_new`

`function` | [src/web_audio.c:105](../../src/web_audio.c#L105)

```c
wau_ctx *wau_new(double rate, int ch)
```

A context whose node 1 is the destination with ch channels; NULL on a bad argument or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rate` | `double` |  |  |
| `ch` | `int` |  |  |

**Returns:** `wau_ctx *`

> **Inherited:** Documentation from [`wau_new`](#wau_new) (include/web_audio.h:58).

*Calls:* [`wau_free`](#wau_free), [`wau_node`](#wau_node)

---

<a id="wau_free"></a>

### `wau_free`

`function` | [src/web_audio.c:115](../../src/web_audio.c#L115)

```c
void wau_free(wau_ctx *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

*Called by:* [`wau_new`](#wau_new)

---

<a id="wau_node"></a>

### `wau_node`

`function` | [src/web_audio.c:159](../../src/web_audio.c#L159)

```c
int wau_node(wau_ctx *c, wau_kind k, int n, double x)
```

A node, id > 0, or 0. n: outputs of a SPLITTER, inputs of a MERGER, frames of a SCRIPT, else 0; x: the longest delay of a DELAY, seconds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `k` | `wau_kind` |  |  |
| `n` | `int` |  |  |
| `x` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_node`](#wau_node) (include/web_audio.h:64).

*Calls:* [`wa_nodes_init`](src.web_audio_internal.h.md#wa_nodes_init)

*Called by:* [`wau_new`](#wau_new)

---

<a id="wau_connect"></a>

### `wau_connect`

`function` | [src/web_audio.c:231](../../src/web_audio.c#L231)

```c
int wau_connect(wau_ctx *c, int src, int out, int dst, int in)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `src` | `int` |  |  |
| `out` | `int` |  |  |
| `dst` | `int` |  |  |
| `in` | `int` |  |  |

**Returns:** `int`

---

<a id="link_nodes"></a>

### `link_nodes`

`function` | [src/web_audio.c:232](../../src/web_audio.c#L232)

```c
return link_nodes(c, (wa_conn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wa_conn` |  |  |  |

**Returns:** `return`

*Called by:* [`wau_connect_param`](#wau_connect_param)

---

<a id="wau_connect_param"></a>

### `wau_connect_param`

`function` | [src/web_audio.c:234](../../src/web_audio.c#L234)

```c
int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `src` | `int` |  |  |
| `out` | `int` |  |  |
| `dst` | `int` |  |  |
| `param` | `int` |  |  |

**Returns:** `int`

*Calls:* [`link_nodes`](#link_nodes)

---

<a id="wau_disconnect"></a>

### `wau_disconnect`

`function` | [src/web_audio.c:238](../../src/web_audio.c#L238)

```c
int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param)
```

Removes the connections of src that match; -1 matches any (dst 0 = any node). param -1 = node inputs only when dst names one, -2 = everything.

The number removed, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `src` | `int` |  |  |
| `out` | `int` |  |  |
| `dst` | `int` |  |  |
| `in` | `int` |  |  |
| `param` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_disconnect`](#wau_disconnect) (include/web_audio.h:69).

*Calls:* [`wa_get`](#wa_get)

---

<a id="wau_set"></a>

### `wau_set`

`function` | [src/web_audio.c:260](../../src/web_audio.c#L260)

```c
int wau_set(wau_ctx *c, int id, wau_key k, double v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `k` | `wau_key` |  |  |
| `v` | `double` |  |  |

**Returns:** `int`

*Calls:* [`wa_get`](#wa_get), [`wa_analyser_size`](src.web_audio_internal.h.md#wa_analyser_size)

---

<a id="wau_data"></a>

### `wau_data`

`function` | [src/web_audio.c:285](../../src/web_audio.c#L285)

```c
int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate)
```

Samples: BUFFER_SRC and CONVOLVER (1, 2 or 4) take ch planes of n frames; SHAPER one curve; OSC two planes of n coefficients (cosine, sine; ch 2). ch 0 clears. rate: the buffer's.

0 or -1. A buffer may be shared: wau_share gives dst what src holds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `plane` | `float *const *` |  |  |
| `ch` | `int` |  |  |
| `n` | `size_t` |  |  |
| `rate` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_data`](#wau_data) (include/web_audio.h:82).

*Calls:* [`wa_buf_drop`](#wa_buf_drop), [`wa_buf_new`](#wa_buf_new), [`wa_get`](#wa_get), [`wa_ir_ready`](src.web_audio_internal.h.md#wa_ir_ready), [`wa_wave_ready`](src.web_audio_internal.h.md#wa_wave_ready)

---

<a id="wa_hold"></a>

### `wa_hold`

`function` | [src/web_audio.c:311](../../src/web_audio.c#L311)

```c
float *wa_hold(wau_ctx *c, wa_node *nd, size_t n)
```

n = 2^k <= WA_FFT; NULL on OOM

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `float *`

> **Inherited:** Documentation from [`wa_hold`](#wa_hold) (src/web_audio_internal.h:81).

---

<a id="wa_twiddle"></a>

### `wa_twiddle`

`function` `const` | [src/web_audio.c:320](../../src/web_audio.c#L320)

```c
const float *wa_twiddle(wau_ctx *c, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `float *`

---

<a id="wau_share"></a>

### `wau_share`

`function` | [src/web_audio.c:331](../../src/web_audio.c#L331)

```c
int wau_share(wau_ctx *c, int dst, int src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `dst` | `int` |  |  |
| `src` | `int` |  |  |

**Returns:** `int`

*Calls:* [`wa_buf_drop`](#wa_buf_drop), [`wa_get`](#wa_get)

---

<a id="wau_start"></a>

### `wau_start`

`function` | [src/web_audio.c:343](../../src/web_audio.c#L343)

```c
int wau_start(wau_ctx *c, int id, double when, double offset, double duration)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `when` | `double` |  |  |
| `offset` | `double` |  |  |
| `duration` | `double` |  |  |

**Returns:** `int`

*Calls:* [`inputs`](include.image_decode.h.md#inputs), [`wa_get`](#wa_get), [`wau_time`](#wau_time)

---

<a id="wau_stop"></a>

### `wau_stop`

`function` | [src/web_audio.c:354](../../src/web_audio.c#L354)

```c
int wau_stop(wau_ctx *c, int id, double when)
```

duration < 0 = all

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `when` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_stop`](#wau_stop) (include/web_audio.h:88).

*Calls:* [`wa_get`](#wa_get)

---

<a id="wau_ended"></a>

### `wau_ended`

`function` | [src/web_audio.c:361](../../src/web_audio.c#L361)

```c
int wau_ended(wau_ctx *c)
```

The next source that finished since the last call, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_ended`](#wau_ended) (include/web_audio.h:93).

---

<a id="wau_render"></a>

### `wau_render`

`function` | [src/web_audio.c:536](../../src/web_audio.c#L536)

```c
int wau_render(wau_ctx *c, float *const *out, size_t quanta)
```

Renders `quanta` quanta into planar out[ch][...] (out may be NULL: the sound is dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `out` | `float *const *` |  |  |
| `quanta` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_render`](#wau_render) (include/web_audio.h:91).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

## Macros

<a id="wa_max_depth"></a>

### `WA_MAX_DEPTH`

`macro` | [src/web_audio.c:11](../../src/web_audio.c#L11)

```c
#define WA_MAX_DEPTH
```

---
