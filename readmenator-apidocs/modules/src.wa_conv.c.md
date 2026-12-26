# `src/wa_conv.c`

> Source: [src/wa_conv.c:1](../../src/wa_conv.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

## Contents

- **Structs:** [`stage`](#stage), [`wa_conv`](#wa_conv)
- **Type Aliases:** [`fill`](#fill), [`nstage`](#nstage)
- **Functions:** [`wa_conv_free`](#wa_conv_free), [`wa_ir_ready`](#wa_ir_ready), [`wa_conv_run`](#wa_conv_run)
- **Macros:** [`BIG`](#big), [`H`](#h)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class fill
    <<type_alias>> fill
    class stage
    <<struct>> stage
    class nstage
    <<type_alias>> nstage
    class wa_conv
    <<struct>> wa_conv
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wa_conv_c__wa_ir_ready(["wa_ir_ready"])
    n_src_wa_conv_c__wa_conv_free(["wa_conv_free"])
    n_gui_browser_ui_c__cost["browser_ui.cost"]
    n_src_web_audio_internal_h__wa_twiddle["web_audio_internal.wa_twiddle"]
    n_src_wa_conv_c__wa_conv_run(["wa_conv_run"])
    n_src_shims_web_audio_js__turn["web_audio.turn"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_audio_internal_h__wa_bus_size["web_audio_internal.wa_bus_size"]
    n_src_wa_conv_c__wa_ir_ready --> n_src_wa_conv_c__wa_conv_free
    n_src_wa_conv_c__wa_ir_ready -.-> n_gui_browser_ui_c__cost
    n_src_wa_conv_c__wa_ir_ready -.-> n_src_web_audio_internal_h__wa_twiddle
    n_src_wa_conv_c__wa_conv_run -.-> n_src_shims_web_audio_js__turn
    n_src_wa_conv_c__wa_conv_run -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_conv_c__wa_conv_run -.-> n_src_web_audio_internal_h__wa_bus_size
```

## Structs

<a id="stage"></a>

### `stage`

`struct` | [src/wa_conv.c:13](../../src/wa_conv.c#L13)

```c
typedef struct stage
```

---

<a id="wa_conv"></a>

### `wa_conv`

`struct` | [src/wa_conv.c:21](../../src/wa_conv.c#L21)

```c
typedef struct wa_conv { int ir_ch, wide, nstage; stage s[2]; float re[2 * BIG], im[2 * BIG]; } wa_conv;
```

---

## Type Aliases

<a id="fill"></a>

### `fill`

`type_alias` | [src/wa_conv.c:12](../../src/wa_conv.c#L12)

```c
typedef struct stage { size_t b, parts, at, fill;
```

define BIG 2048u

---

<a id="nstage"></a>

### `nstage`

`type_alias` | [src/wa_conv.c:20](../../src/wa_conv.c#L20)

```c
typedef struct wa_conv { int ir_ch, wide, nstage;
```

---

## Functions

<a id="wa_conv_free"></a>

### `wa_conv_free`

`function` | [src/wa_conv.c:23](../../src/wa_conv.c#L23)

```c
void wa_conv_free(wa_conv *v)
```

wa_conv.c: partitioned convolution.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `wa_conv *` |  |  |

> **Inherited:** Documentation from [`wa_conv_free`](#wa_conv_free) (src/web_audio_internal.h:99).

*Called by:* [`wa_ir_ready`](#wa_ir_ready)

---

<a id="wa_ir_ready"></a>

### `wa_ir_ready`

`function` | [src/wa_conv.c:44](../../src/wa_conv.c#L44)

```c
int wa_ir_ready(wau_ctx *c, wa_node *nd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

**Returns:** `int`

*Calls:* [`cost`](gui.browser_ui.c.md#cost), [`wa_conv_free`](#wa_conv_free), [`wa_twiddle`](src.web_audio_internal.h.md#wa_twiddle)

---

<a id="wa_conv_run"></a>

### `wa_conv_run`

`function` | [src/wa_conv.c:134](../../src/wa_conv.c#L134)

```c
void wa_conv_run(wau_ctx *c, wa_node *nd)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |

*Calls:* [`turn`](src.shims.web_audio.js.md#turn), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wa_bus_size`](src.web_audio_internal.h.md#wa_bus_size)

---

## Macros

<a id="big"></a>

### `BIG`

`macro` | [src/wa_conv.c:11](../../src/wa_conv.c#L11)

```c
#define BIG
```

---

<a id="h"></a>

### `H`

`macro` | [src/wa_conv.c:117](../../src/wa_conv.c#L117)

```c
#define H(i)
```

---
