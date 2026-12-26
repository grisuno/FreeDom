# `src/web_audio_internal.h`

> Source: [src/web_audio_internal.h:1](../../src/web_audio_internal.h#L1) | language `h` | coverage 34.2% | [API index](../index.md)

Shared by the units of web_audio: web_audio.c (graph, sources, render), wa_param.c (AudioParam) and wa_nodes.c (the nodes that transform).

## Contents

- **Structs:** [`wa_buf`](#wa_buf), [`wa_bus`](#wa_bus), [`wa_ev`](#wa_ev), [`wa_param`](#wa_param), [`wa_conn`](#wa_conn), [`wa_node`](#wa_node), [`wau_ctx`](#wau_ctx)
- **Type Aliases:** [`ch`](#ch), [`silent`](#silent), [`v0_ok`](#v0_ok), [`value`](#value), [`param`](#param), [`looped`](#looped)
- **Functions:** [`wa_get`](#wa_get), [`wa_bus_size`](#wa_bus_size), [`wa_mix`](#wa_mix), [`wa_buf_new`](#wa_buf_new), [`wa_buf_drop`](#wa_buf_drop), [`wa_twiddle`](#wa_twiddle), [`wa_hold`](#wa_hold), [`wa_param_run`](#wa_param_run), [`wa_param_init`](#wa_param_init), [`wa_param_free`](#wa_param_free), [`wa_nodes_init`](#wa_nodes_init), [`wa_transform`](#wa_transform), [`wa_delay_read`](#wa_delay_read), [`wa_delay_write`](#wa_delay_write), [`wa_wave_ready`](#wa_wave_ready), [`wa_osc`](#wa_osc), [`wa_ir_ready`](#wa_ir_ready), [`wa_analyser_size`](#wa_analyser_size), [`wa_conv_free`](#wa_conv_free), [`wa_conv_run`](#wa_conv_run)
- **Macros:** [`Q`](#q), [`WA_WAVE`](#wa_wave), [`WA_BANDS`](#wa_bands), [`WA_FFT`](#wa_fft)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class ch
    <<type_alias>> ch
    class wa_buf
    <<struct>> wa_buf
    class silent
    <<type_alias>> silent
    class wa_bus
    <<struct>> wa_bus
    class v0_ok
    <<type_alias>> v0_ok
    class wa_ev
    <<struct>> wa_ev
    class value
    <<type_alias>> value
    class wa_param
    <<struct>> wa_param
    class param
    <<type_alias>> param
    class wa_conn
    <<struct>> wa_conn
    class looped
    <<type_alias>> looped
    class wa_node
    <<struct>> wa_node
    class wau_ctx
    <<struct>> wau_ctx
```

## Structs

<a id="wa_buf"></a>

### `wa_buf`

`struct` | [src/web_audio_internal.h:12](../../src/web_audio_internal.h#L12)

```c
typedef struct wa_buf { int refs, ch; size_t n; double rate; float *d; } wa_buf; /* ch planes of n */
```

---

<a id="wa_bus"></a>

### `wa_bus`

`struct` | [src/web_audio_internal.h:13](../../src/web_audio_internal.h#L13)

```c
typedef struct wa_bus { int ch, cap, silent; float *d; } wa_bus; /* ch planes of Q */
```

ch planes of n

---

<a id="wa_ev"></a>

### `wa_ev`

`struct` | [src/web_audio_internal.h:15](../../src/web_audio_internal.h#L15)

```c
typedef struct wa_ev { int type, v0_ok; double v, t, x, v0; float *curve; size_t n; } wa_ev;
```

---

<a id="wa_param"></a>

### `wa_param`

`struct` | [src/web_audio_internal.h:16](../../src/web_audio_internal.h#L16)

```c
typedef struct wa_param
```

---

<a id="wa_conn"></a>

### `wa_conn`

`struct` | [src/web_audio_internal.h:25](../../src/web_audio_internal.h#L25)

```c
typedef struct wa_conn { int src, out, in, param; } wa_conn; /* param -1: a node input */
```

---

<a id="wa_node"></a>

### `wa_node`

`struct` | [src/web_audio_internal.h:27](../../src/web_audio_internal.h#L27)

```c
typedef struct wa_node
```

---

<a id="wau_ctx"></a>

### `wau_ctx`

`struct` | [src/web_audio_internal.h:60](../../src/web_audio_internal.h#L60)

```c
struct wau_ctx
```

---

## Type Aliases

<a id="ch"></a>

### `ch`

`type_alias` | [src/web_audio_internal.h:11](../../src/web_audio_internal.h#L11)

```c
typedef struct wa_buf { int refs, ch;
```

define Q WAU_QUANTUM

---

<a id="silent"></a>

### `silent`

`type_alias` | [src/web_audio_internal.h:13](../../src/web_audio_internal.h#L13)

```c
typedef struct wa_bus { int ch, cap, silent;
```

ch planes of n

---

<a id="v0_ok"></a>

### `v0_ok`

`type_alias` | [src/web_audio_internal.h:14](../../src/web_audio_internal.h#L14)

```c
typedef struct wa_ev { int type, v0_ok;
```

ch planes of Q

---

<a id="value"></a>

### `value`

`type_alias` | [src/web_audio_internal.h:16](../../src/web_audio_internal.h#L16)

```c
typedef struct wa_param { double value;
```

---

<a id="param"></a>

### `param`

`type_alias` | [src/web_audio_internal.h:24](../../src/web_audio_internal.h#L24)

```c
typedef struct wa_conn { int src, out, in, param;
```

---

<a id="looped"></a>

### `looped`

`type_alias` | [src/web_audio_internal.h:26](../../src/web_audio_internal.h#L26)

```c
typedef struct wa_node { int used, kind, orphan, busy, looped;
```

param -1: a node input

---

## Functions

<a id="wa_get"></a>

### `wa_get`

`function` | [src/web_audio_internal.h:75](../../src/web_audio_internal.h#L75)

```c
wa_node *wa_get(const wau_ctx *c, int id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `wa_node *`

*Called by:* [`wau_analyse`](src.wa_nodes.c.md#wau_analyse), [`wau_iir`](src.wa_nodes.c.md#wau_iir), [`wau_reduction`](src.wa_nodes.c.md#wau_reduction), [`wau_response`](src.wa_nodes.c.md#wau_response), [`wau_script_due`](src.wa_nodes.c.md#wau_script_due), [`wau_script_swap`](src.wa_nodes.c.md#wau_script_swap), [`wa_param_run`](src.wa_param.c.md#wa_param_run)

---

<a id="wa_bus_size"></a>

### `wa_bus_size`

`function` | [src/web_audio_internal.h:76](../../src/web_audio_internal.h#L76)

```c
int wa_bus_size(wa_bus *b, int ch);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `wa_bus *` |  |  |
| `ch` | `int` |  |  |

**Returns:** `int`

*Called by:* [`wa_conv_run`](src.wa_conv.c.md#wa_conv_run), [`wa_delay_read`](src.wa_nodes.c.md#wa_delay_read), [`wa_delay_write`](src.wa_nodes.c.md#wa_delay_write), [`wa_param_run`](src.wa_param.c.md#wa_param_run)

---

<a id="wa_mix"></a>

### `wa_mix`

`function` | [src/web_audio_internal.h:77](../../src/web_audio_internal.h#L77)

```c
void wa_mix(wa_bus *dst, const float *src, int sch, int discrete);
```

0 or -1; planes zeroed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `wa_bus *` |  |  |
| `src` | `float *` |  |  |
| `sch` | `int` |  |  |
| `discrete` | `int` |  |  |

*Called by:* [`wa_delay_write`](src.wa_nodes.c.md#wa_delay_write), [`wa_param_run`](src.wa_param.c.md#wa_param_run)

---

<a id="wa_buf_new"></a>

### `wa_buf_new`

`function` | [src/web_audio_internal.h:78](../../src/web_audio_internal.h#L78)

```c
wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `ch` | `int` |  |  |
| `n` | `size_t` |  |  |
| `rate` | `double` |  |  |

**Returns:** `wa_buf *`

---

<a id="wa_buf_drop"></a>

### `wa_buf_drop`

`function` | [src/web_audio_internal.h:79](../../src/web_audio_internal.h#L79)

```c
void wa_buf_drop(wau_ctx *c, wa_buf *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `b` | `wa_buf *` |  |  |

---

<a id="wa_twiddle"></a>

### `wa_twiddle`

`function` `const` | [src/web_audio_internal.h:80](../../src/web_audio_internal.h#L80)

```c
const float *wa_twiddle(wau_ctx *c, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `float *`

*Called by:* [`wa_ir_ready`](src.wa_conv.c.md#wa_ir_ready)

---

<a id="wa_hold"></a>

### `wa_hold`

`function` | [src/web_audio_internal.h:81](../../src/web_audio_internal.h#L81)

```c
float *wa_hold(wau_ctx *c, wa_node *nd, size_t n);
```

n = 2^k <= WA_FFT; NULL on OOM

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `float *`

*Called by:* [`wa_nodes_init`](src.wa_nodes.c.md#wa_nodes_init), [`wa_wave_ready`](src.wa_nodes.c.md#wa_wave_ready)

---

<a id="wa_param_run"></a>

### `wa_param_run`

`function` | [src/web_audio_internal.h:84](../../src/web_audio_internal.h#L84)

```c
void wa_param_run(wau_ctx *c, wa_node *nd, int p, float *out, int *flat);
```

wa_param.c: Q values of parameter p for this quantum. *flat: they are all the same.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `p` | `int` |  |  |
| `out` | `float *` |  |  |
| `flat` | `int *` |  |  |

---

<a id="wa_param_init"></a>

### `wa_param_init`

`function` | [src/web_audio_internal.h:85](../../src/web_audio_internal.h#L85)

```c
void wa_param_init(wa_param *p, double v, double lo, double hi);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `wa_param *` |  |  |
| `v` | `double` |  |  |
| `lo` | `double` |  |  |
| `hi` | `double` |  |  |

---

<a id="wa_param_free"></a>

### `wa_param_free`

`function` | [src/web_audio_internal.h:86](../../src/web_audio_internal.h#L86)

```c
void wa_param_free(wa_param *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `wa_param *` |  |  |

---

<a id="wa_nodes_init"></a>

### `wa_nodes_init`

`function` | [src/web_audio_internal.h:89](../../src/web_audio_internal.h#L89)

```c
int wa_nodes_init(wau_ctx *c, wa_node *nd, double x);
```

wa_nodes.c: in = nd->mix, already summed; out = nd->out. pv: this node's parameter planes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `x` | `double` |  |  |

**Returns:** `int`

*Called by:* [`wau_node`](src.web_audio.c.md#wau_node)

---

<a id="wa_transform"></a>

### `wa_transform`

`function` | [src/web_audio_internal.h:90](../../src/web_audio_internal.h#L90)

```c
void wa_transform(wau_ctx *c, wa_node *nd, const float *pv);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `pv` | `float *` |  |  |

---

<a id="wa_delay_read"></a>

### `wa_delay_read`

`function` | [src/web_audio_internal.h:91](../../src/web_audio_internal.h#L91)

```c
void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `pv` | `float *` |  |  |
| `in_cycle` | `int` |  |  |

---

<a id="wa_delay_write"></a>

### `wa_delay_write`

`function` | [src/web_audio_internal.h:92](../../src/web_audio_internal.h#L92)

```c
void wa_delay_write(wau_ctx *c, wa_node *nd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

---

<a id="wa_wave_ready"></a>

### `wa_wave_ready`

`function` | [src/web_audio_internal.h:93](../../src/web_audio_internal.h#L93)

```c
int wa_wave_ready(wau_ctx *c, wa_node *nd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

**Returns:** `int`

*Called by:* [`wau_data`](src.web_audio.c.md#wau_data)

---

<a id="wa_osc"></a>

### `wa_osc`

`function` | [src/web_audio_internal.h:94](../../src/web_audio_internal.h#L94)

```c
void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `hz` | `float *` |  |  |
| `cents` | `float *` |  |  |
| `a` | `int` |  |  |
| `b` | `int` |  |  |

---

<a id="wa_ir_ready"></a>

### `wa_ir_ready`

`function` | [src/web_audio_internal.h:95](../../src/web_audio_internal.h#L95)

```c
int wa_ir_ready(wau_ctx *c, wa_node *nd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

**Returns:** `int`

*Called by:* [`wau_data`](src.web_audio.c.md#wau_data)

---

<a id="wa_analyser_size"></a>

### `wa_analyser_size`

`function` | [src/web_audio_internal.h:96](../../src/web_audio_internal.h#L96)

```c
void wa_analyser_size(wa_node *nd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nd` | `wa_node *` |  |  |

*Called by:* [`wau_set`](src.web_audio.c.md#wau_set)

---

<a id="wa_conv_free"></a>

### `wa_conv_free`

`function` | [src/web_audio_internal.h:99](../../src/web_audio_internal.h#L99)

```c
void wa_conv_free(struct wa_conv *v);
```

wa_conv.c: partitioned convolution.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `struct wa_conv *` |  |  |

---

<a id="wa_conv_run"></a>

### `wa_conv_run`

`function` | [src/web_audio_internal.h:100](../../src/web_audio_internal.h#L100)

```c
void wa_conv_run(wau_ctx *c, wa_node *nd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

*Called by:* [`wa_transform`](src.wa_nodes.c.md#wa_transform)

---

## Macros

<a id="q"></a>

### `Q`

`macro` | [src/web_audio_internal.h:10](../../src/web_audio_internal.h#L10)

```c
#define Q
```

---

<a id="wa_wave"></a>

### `WA_WAVE`

`macro` | [src/web_audio_internal.h:71](../../src/web_audio_internal.h#L71)

```c
#define WA_WAVE
```

---

<a id="wa_bands"></a>

### `WA_BANDS`

`macro` | [src/web_audio_internal.h:72](../../src/web_audio_internal.h#L72)

```c
#define WA_BANDS
```

samples of one table

---

<a id="wa_fft"></a>

### `WA_FFT`

`macro` | [src/web_audio_internal.h:73](../../src/web_audio_internal.h#L73)

```c
#define WA_FFT
```

tables per waveform, each with half the partials of the one before

---
