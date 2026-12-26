# `src/wa_nodes.c`

> Source: [src/wa_nodes.c:1](../../src/wa_nodes.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Structs:** [`v3`](#v3)
- **Type Aliases:** [`z`](#z)
- **Functions:** [`wa_nodes_init`](#wa_nodes_init), [`wa_wave_ready`](#wa_wave_ready), [`wa_osc`](#wa_osc), [`wa_delay_write`](#wa_delay_write), [`wa_delay_read`](#wa_delay_read), [`wau_iir`](#wau_iir), [`wau_response`](#wau_response), [`wau_reduction`](#wau_reduction), [`wa_analyser_size`](#wa_analyser_size), [`wau_analyse`](#wau_analyse), [`wau_script_due`](#wau_script_due), [`wau_script_swap`](#wau_script_swap), [`wa_transform`](#wa_transform)
- **Macros:** [`LOG2_10`](#log2_10), [`ANALYSER_BINS`](#analyser_bins), [`IIR_MAX`](#iir_max), [`P`](#p)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class z
    <<type_alias>> z
    class v3
    <<struct>> v3
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wa_nodes_c__wa_nodes_init(["wa_nodes_init"])
    n_src_web_audio_internal_h__wa_hold["web_audio_internal.wa_hold"]
    n_src_wa_nodes_c__wa_wave_ready(["wa_wave_ready"])
    n_src_wa_nodes_c__wa_delay_write(["wa_delay_write"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_audio_internal_h__wa_bus_size["web_audio_internal.wa_bus_size"]
    n_src_web_audio_internal_h__wa_mix["web_audio_internal.wa_mix"]
    n_src_wa_nodes_c__wa_delay_read(["wa_delay_read"])
    n_src_wa_nodes_c__wau_iir(["wau_iir"])
    n_src_web_audio_internal_h__wa_get["web_audio_internal.wa_get"]
    n_src_wa_nodes_c__wau_response(["wau_response"])
    n_src_wa_nodes_c__wau_reduction(["wau_reduction"])
    n_src_wa_nodes_c__wau_analyse(["wau_analyse"])
    n_src_wa_nodes_c__wau_script_due(["wau_script_due"])
    n_src_wa_nodes_c__wau_script_swap(["wau_script_swap"])
    n_src_wa_nodes_c__wa_transform(["wa_transform"])
    n_src_web_audio_internal_h__wa_conv_run["web_audio_internal.wa_conv_run"]
    n_src_wa_nodes_c__wa_nodes_init -.-> n_src_web_audio_internal_h__wa_hold
    n_src_wa_nodes_c__wa_wave_ready -.-> n_src_web_audio_internal_h__wa_hold
    n_src_wa_nodes_c__wa_delay_write -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_nodes_c__wa_delay_write -.-> n_src_web_audio_internal_h__wa_bus_size
    n_src_wa_nodes_c__wa_delay_write -.-> n_src_web_audio_internal_h__wa_mix
    n_src_wa_nodes_c__wa_delay_read -.-> n_src_web_audio_internal_h__wa_bus_size
    n_src_wa_nodes_c__wau_iir -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wau_response -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_nodes_c__wau_response -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wau_reduction -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wau_analyse -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wau_script_due -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wau_script_swap -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_nodes_c__wau_script_swap -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_nodes_c__wa_transform -.-> n_src_web_audio_internal_h__wa_conv_run
```

## Structs

<a id="v3"></a>

### `v3`

`struct` | [src/wa_nodes.c:294](../../src/wa_nodes.c#L294)

```c
typedef struct v3 { double x, y, z; } v3;
```

---

## Type Aliases

<a id="z"></a>

### `z`

`type_alias` | [src/wa_nodes.c:293](../../src/wa_nodes.c#L293)

```c
typedef struct v3 { double x, y, z;
```

---

## Functions

<a id="wa_nodes_init"></a>

### `wa_nodes_init`

`function` | [src/wa_nodes.c:17](../../src/wa_nodes.c#L17)

```c
int wa_nodes_init(wau_ctx *c, wa_node *nd, double x)
```

wa_nodes.c: in = nd->mix, already summed; out = nd->out. pv: this node's parameter planes.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `x` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wa_nodes_init`](#wa_nodes_init) (src/web_audio_internal.h:89).

*Calls:* [`wa_hold`](src.web_audio_internal.h.md#wa_hold)

---

<a id="wa_wave_ready"></a>

### `wa_wave_ready`

`function` | [src/wa_nodes.c:75](../../src/wa_nodes.c#L75)

```c
int wa_wave_ready(wau_ctx *c, wa_node *nd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

**Returns:** `int`

*Calls:* [`wa_hold`](src.web_audio_internal.h.md#wa_hold)

---

<a id="wa_osc"></a>

### `wa_osc`

`function` | [src/wa_nodes.c:92](../../src/wa_nodes.c#L92)

```c
void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b)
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

<a id="wa_delay_write"></a>

### `wa_delay_write`

`function` | [src/wa_nodes.c:138](../../src/wa_nodes.c#L138)

```c
void wa_delay_write(wau_ctx *c, wa_node *nd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy), [`wa_bus_size`](src.web_audio_internal.h.md#wa_bus_size), [`wa_mix`](src.web_audio_internal.h.md#wa_mix)

---

<a id="wa_delay_read"></a>

### `wa_delay_read`

`function` | [src/wa_nodes.c:151](../../src/wa_nodes.c#L151)

```c
void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle)
```

in_cycle: this quantum's input is not written yet, so the shortest delay is a quantum.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `pv` | `float *` |  |  |
| `in_cycle` | `int` |  |  |

*Calls:* [`wa_bus_size`](src.web_audio_internal.h.md#wa_bus_size)

---

<a id="wau_iir"></a>

### `wau_iir`

`function` | [src/wa_nodes.c:211](../../src/wa_nodes.c#L211)

```c
int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb)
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

> **Inherited:** Documentation from [`wau_iir`](#wau_iir) (include/web_audio.h:85).

*Calls:* [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wau_response"></a>

### `wau_response`

`function` | [src/wa_nodes.c:244](../../src/wa_nodes.c#L244)

```c
int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n)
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

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy), [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wau_reduction"></a>

### `wau_reduction`

`function` | [src/wa_nodes.c:401](../../src/wa_nodes.c#L401)

```c
double wau_reduction(const wau_ctx *c, int id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `double`

*Calls:* [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wa_analyser_size"></a>

### `wa_analyser_size`

`function` | [src/wa_nodes.c:408](../../src/wa_nodes.c#L408)

```c
void wa_analyser_size(wa_node *nd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `nd` | `wa_node *` |  |  |

---

<a id="wau_analyse"></a>

### `wau_analyse`

`function` | [src/wa_nodes.c:445](../../src/wa_nodes.c#L445)

```c
int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n)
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

> **Inherited:** Documentation from [`wau_analyse`](#wau_analyse) (include/web_audio.h:96).

*Calls:* [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wau_script_due"></a>

### `wau_script_due`

`function` | [src/wa_nodes.c:497](../../src/wa_nodes.c#L497)

```c
int wau_script_due(const wau_ctx *c, int id)
```

SCRIPT: 1 when a block of input is waiting; in/out are planar blocks of the node's frames, 2 channels.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_script_due`](#wau_script_due) (include/web_audio.h:100).

*Calls:* [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wau_script_swap"></a>

### `wau_script_swap`

`function` | [src/wa_nodes.c:502](../../src/wa_nodes.c#L502)

```c
int wau_script_swap(wau_ctx *c, int id, float *in, const float *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `in` | `float *` |  |  |
| `out` | `float *` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy), [`wa_get`](src.web_audio_internal.h.md#wa_get)

---

<a id="wa_transform"></a>

### `wa_transform`

`function` | [src/wa_nodes.c:521](../../src/wa_nodes.c#L521)

```c
void wa_transform(wau_ctx *c, wa_node *nd, const float *pv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `pv` | `float *` |  |  |

*Calls:* [`wa_conv_run`](src.web_audio_internal.h.md#wa_conv_run)

---

## Macros

<a id="log2_10"></a>

### `LOG2_10`

`macro` | [src/wa_nodes.c:10](../../src/wa_nodes.c#L10)

```c
#define LOG2_10
```

---

<a id="analyser_bins"></a>

### `ANALYSER_BINS`

`macro` | [src/wa_nodes.c:11](../../src/wa_nodes.c#L11)

```c
#define ANALYSER_BINS
```

---

<a id="iir_max"></a>

### `IIR_MAX`

`macro` | [src/wa_nodes.c:12](../../src/wa_nodes.c#L12)

```c
#define IIR_MAX
```

---

<a id="p"></a>

### `P`

`macro` | [src/wa_nodes.c:342](../../src/wa_nodes.c#L342)

```c
#define P(i)
```

---
