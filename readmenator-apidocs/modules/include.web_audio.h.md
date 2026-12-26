# `include/web_audio.h`

> Source: [include/web_audio.h:1](../../include/web_audio.h#L1) | language `h` | coverage 32.5% | [API index](../index.md)

## Contents

- **Enums:** [`wau_kind`](#wau_kind), [`wau_key`](#wau_key), [`wau_event`](#wau_event)
- **Type Aliases:** [`wau_ctx`](#wau_ctx)
- **Functions:** [`wau_new`](#wau_new), [`wau_free`](#wau_free), [`wau_time`](#wau_time), [`wau_node`](#wau_node), [`wau_connect`](#wau_connect), [`wau_connect_param`](#wau_connect_param), [`wau_disconnect`](#wau_disconnect), [`wau_set`](#wau_set), [`wau_param_set`](#wau_param_set), [`wau_param_get`](#wau_param_get), [`wau_param_krate`](#wau_param_krate), [`wau_param_event`](#wau_param_event), [`wau_param_cancel`](#wau_param_cancel), [`wau_data`](#wau_data), [`wau_share`](#wau_share), [`wau_iir`](#wau_iir), [`wau_start`](#wau_start), [`wau_stop`](#wau_stop), [`wau_render`](#wau_render), [`wau_ended`](#wau_ended), [`wau_analyse`](#wau_analyse), [`wau_reduction`](#wau_reduction), [`wau_response`](#wau_response), [`wau_script_due`](#wau_script_due), [`wau_script_swap`](#wau_script_swap)
- **Macros:** [`WAU_QUANTUM`](#wau_quantum), [`WAU_MAX_NODES`](#wau_max_nodes), [`WAU_MAX_CH`](#wau_max_ch), [`WAU_MAX_EVENTS`](#wau_max_events), [`WAU_MAX_CONNS`](#wau_max_conns), [`WAU_MAX_SAMPLES`](#wau_max_samples), [`WAU_MAX_DELAY_S`](#wau_max_delay_s), [`WAU_MIN_RATE`](#wau_min_rate), [`WAU_MAX_RATE`](#wau_max_rate), [`WAU_MAX_PARAMS`](#wau_max_params)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wau_kind
    <<enum>> wau_kind
    class wau_key
    <<enum>> wau_key
    class wau_event
    <<enum>> wau_event
    class wau_ctx
    <<type_alias>> wau_ctx
```

## Enums

<a id="wau_kind"></a>

### `wau_kind`

`enum` | [include/web_audio.h:27](../../include/web_audio.h#L27)

```c
typedef enum wau_kind
```

---

<a id="wau_key"></a>

### `wau_key`

`enum` | [include/web_audio.h:39](../../include/web_audio.h#L39)

```c
typedef enum wau_key
```

---

<a id="wau_event"></a>

### `wau_event`

`enum` | [include/web_audio.h:53](../../include/web_audio.h#L53)

```c
typedef enum wau_event { WAU_EV_SET = 0, WAU_EV_LINEAR, WAU_EV_EXP, WAU_EV_TARGET, WAU_EV_CURVE } wau_event;
```

---

## Type Aliases

<a id="wau_ctx"></a>

### `wau_ctx`

`type_alias` | [include/web_audio.h:54](../../include/web_audio.h#L54)

```c
typedef struct wau_ctx wau_ctx;
```

---

## Functions

<a id="wau_new"></a>

### `wau_new`

`function` | [include/web_audio.h:58](../../include/web_audio.h#L58)

```c
wau_ctx *wau_new(double rate, int ch);
```

A context whose node 1 is the destination with ch channels; NULL on a bad argument or OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rate` | `double` |  |  |
| `ch` | `int` |  |  |

**Returns:** `wau_ctx *`

*Called by:* [`NATIVE`](src.js_webaudio.c.md#native)

---

<a id="wau_free"></a>

### `wau_free`

`function` | [include/web_audio.h:59](../../include/web_audio.h#L59)

```c
void wau_free(wau_ctx *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

---

<a id="wau_time"></a>

### `wau_time`

`function` | [include/web_audio.h:60](../../include/web_audio.h#L60)

```c
double wau_time(const wau_ctx *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

**Returns:** `double`

---

<a id="wau_node"></a>

### `wau_node`

`function` | [include/web_audio.h:64](../../include/web_audio.h#L64)

```c
int wau_node(wau_ctx *c, wau_kind k, int n, double x);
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

---

<a id="wau_connect"></a>

### `wau_connect`

`function` | [include/web_audio.h:65](../../include/web_audio.h#L65)

```c
int wau_connect(wau_ctx *c, int src, int out, int dst, int in);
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

<a id="wau_connect_param"></a>

### `wau_connect_param`

`function` | [include/web_audio.h:66](../../include/web_audio.h#L66)

```c
int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param);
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

---

<a id="wau_disconnect"></a>

### `wau_disconnect`

`function` | [include/web_audio.h:69](../../include/web_audio.h#L69)

```c
int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param);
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

---

<a id="wau_set"></a>

### `wau_set`

`function` | [include/web_audio.h:70](../../include/web_audio.h#L70)

```c
int wau_set(wau_ctx *c, int id, wau_key k, double v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `k` | `wau_key` |  |  |
| `v` | `double` |  |  |

**Returns:** `int`

---

<a id="wau_param_set"></a>

### `wau_param_set`

`function` | [include/web_audio.h:73](../../include/web_audio.h#L73)

```c
int wau_param_set(wau_ctx *c, int id, int p, double v);
```

AudioParam.

Times are context seconds. 0, or -1 (bad argument, overlap with a curve, too many).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `p` | `int` |  |  |
| `v` | `double` |  |  |

**Returns:** `int`

---

<a id="wau_param_get"></a>

### `wau_param_get`

`function` | [include/web_audio.h:74](../../include/web_audio.h#L74)

```c
double wau_param_get(const wau_ctx *c, int id, int p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `p` | `int` |  |  |

**Returns:** `double`

---

<a id="wau_param_krate"></a>

### `wau_param_krate`

`function` | [include/web_audio.h:75](../../include/web_audio.h#L75)

```c
int wau_param_krate(wau_ctx *c, int id, int p, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `p` | `int` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

---

<a id="wau_param_event"></a>

### `wau_param_event`

`function` | [include/web_audio.h:76](../../include/web_audio.h#L76)

```c
int wau_param_event(wau_ctx *c, int id, int p, wau_event e, double v, double t, double x, const float *curve, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `p` | `int` |  |  |
| `e` | `wau_event` |  |  |
| `v` | `double` |  |  |
| `t` | `double` |  |  |
| `x` | `double` |  |  |
| `curve` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wau_param_cancel"></a>

### `wau_param_cancel`

`function` | [include/web_audio.h:77](../../include/web_audio.h#L77)

```c
int wau_param_cancel(wau_ctx *c, int id, int p, double t, int hold);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `p` | `int` |  |  |
| `t` | `double` |  |  |
| `hold` | `int` |  |  |

**Returns:** `int`

---

<a id="wau_data"></a>

### `wau_data`

`function` | [include/web_audio.h:82](../../include/web_audio.h#L82)

```c
int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate);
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

---

<a id="wau_share"></a>

### `wau_share`

`function` | [include/web_audio.h:83](../../include/web_audio.h#L83)

```c
int wau_share(wau_ctx *c, int dst, int src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `dst` | `int` |  |  |
| `src` | `int` |  |  |

**Returns:** `int`

---

<a id="wau_iir"></a>

### `wau_iir`

`function` | [include/web_audio.h:85](../../include/web_audio.h#L85)

```c
int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb);
```

The coefficients of an IIR, at most 20 each; feedback[0] != 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `ff` | `double *` |  |  |
| `nff` | `int` |  |  |
| `fb` | `double *` |  |  |
| `nfb` | `int` |  |  |

**Returns:** `int`

*Called by:* [`NATIVE`](src.js_webaudio.c.md#native)

---

<a id="wau_start"></a>

### `wau_start`

`function` | [include/web_audio.h:87](../../include/web_audio.h#L87)

```c
int wau_start(wau_ctx *c, int id, double when, double offset, double duration);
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

---

<a id="wau_stop"></a>

### `wau_stop`

`function` | [include/web_audio.h:88](../../include/web_audio.h#L88)

```c
int wau_stop(wau_ctx *c, int id, double when);
```

duration < 0 = all

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `when` | `double` |  |  |

**Returns:** `int`

---

<a id="wau_render"></a>

### `wau_render`

`function` | [include/web_audio.h:91](../../include/web_audio.h#L91)

```c
int wau_render(wau_ctx *c, float *const *out, size_t quanta);
```

Renders `quanta` quanta into planar out[ch][...] (out may be NULL: the sound is dropped).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `out` | `float *const *` |  |  |
| `quanta` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wau_ended"></a>

### `wau_ended`

`function` | [include/web_audio.h:93](../../include/web_audio.h#L93)

```c
int wau_ended(wau_ctx *c);
```

The next source that finished since the last call, or 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |

**Returns:** `int`

---

<a id="wau_analyse"></a>

### `wau_analyse`

`function` | [include/web_audio.h:96](../../include/web_audio.h#L96)

```c
int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n);
```

ANALYSER: what 0 dB floats, 1 bytes, 2 time floats, 3 time bytes (as 0..255 floats).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `what` | `int` |  |  |
| `out` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wau_reduction"></a>

### `wau_reduction`

`function` | [include/web_audio.h:97](../../include/web_audio.h#L97)

```c
double wau_reduction(const wau_ctx *c, int id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `double`

---

<a id="wau_response"></a>

### `wau_response`

`function` | [include/web_audio.h:98](../../include/web_audio.h#L98)

```c
int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `hz` | `float *` |  |  |
| `mag` | `float *` |  |  |
| `phase` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`NATIVE`](src.js_webaudio.c.md#native)

---

<a id="wau_script_due"></a>

### `wau_script_due`

`function` | [include/web_audio.h:100](../../include/web_audio.h#L100)

```c
int wau_script_due(const wau_ctx *c, int id);
```

SCRIPT: 1 when a block of input is waiting; in/out are planar blocks of the node's frames, 2 channels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `int`

---

<a id="wau_script_swap"></a>

### `wau_script_swap`

`function` | [include/web_audio.h:101](../../include/web_audio.h#L101)

```c
int wau_script_swap(wau_ctx *c, int id, float *in, const float *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `in` | `float *` |  |  |
| `out` | `float *` |  |  |

**Returns:** `int`

---

## Macros

<a id="wau_quantum"></a>

### `WAU_QUANTUM`

`macro` | [include/web_audio.h:17](../../include/web_audio.h#L17)

```c
#define WAU_QUANTUM
```

---

<a id="wau_max_nodes"></a>

### `WAU_MAX_NODES`

`macro` | [include/web_audio.h:18](../../include/web_audio.h#L18)

```c
#define WAU_MAX_NODES
```

---

<a id="wau_max_ch"></a>

### `WAU_MAX_CH`

`macro` | [include/web_audio.h:19](../../include/web_audio.h#L19)

```c
#define WAU_MAX_CH
```

---

<a id="wau_max_events"></a>

### `WAU_MAX_EVENTS`

`macro` | [include/web_audio.h:20](../../include/web_audio.h#L20)

```c
#define WAU_MAX_EVENTS
```

---

<a id="wau_max_conns"></a>

### `WAU_MAX_CONNS`

`macro` | [include/web_audio.h:21](../../include/web_audio.h#L21)

```c
#define WAU_MAX_CONNS
```

---

<a id="wau_max_samples"></a>

### `WAU_MAX_SAMPLES`

`macro` | [include/web_audio.h:22](../../include/web_audio.h#L22)

```c
#define WAU_MAX_SAMPLES
```

---

<a id="wau_max_delay_s"></a>

### `WAU_MAX_DELAY_S`

`macro` | [include/web_audio.h:23](../../include/web_audio.h#L23)

```c
#define WAU_MAX_DELAY_S
```

floats held by one context: 256 MiB

---

<a id="wau_min_rate"></a>

### `WAU_MIN_RATE`

`macro` | [include/web_audio.h:24](../../include/web_audio.h#L24)

```c
#define WAU_MIN_RATE
```

---

<a id="wau_max_rate"></a>

### `WAU_MAX_RATE`

`macro` | [include/web_audio.h:25](../../include/web_audio.h#L25)

```c
#define WAU_MAX_RATE
```

---

<a id="wau_max_params"></a>

### `WAU_MAX_PARAMS`

`macro` | [include/web_audio.h:37](../../include/web_audio.h#L37)

```c
#define WAU_MAX_PARAMS
```

Parameters by kind: GAIN gain; OSC frequency, detune; BUFFER_SRC playbackRate, detune; CONST offset; BIQUAD frequency, detune, Q, gain; DELAY delayTime; PAN pan; COMPRESSOR threshold, knee, ratio, attack, release; PANNER position x y z, orientation x y z.

The destination holds the listener's nine: position, forward, up.

---
