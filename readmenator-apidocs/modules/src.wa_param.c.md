# `src/wa_param.c`

> Source: [src/wa_param.c:1](../../src/wa_param.c#L1) | language `c` | coverage 20.0% | [API index](../index.md)

## Contents

- **Functions:** [`wa_param_init`](#wa_param_init), [`wa_param_free`](#wa_param_free), [`wa_param_run`](#wa_param_run), [`wau_param_event`](#wau_param_event), [`wau_param_set`](#wau_param_set), [`wau_param_get`](#wau_param_get), [`wau_param_krate`](#wau_param_krate), [`wau_param_cancel`](#wau_param_cancel), [`insert`](#insert)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wa_param_c__wau_param_event(["wau_param_event"])
    n_src_wa_param_c__insert_234(["insert"])
    n_src_wa_param_c__wau_param_set(["wau_param_set"])
    n_src_wa_param_c__wau_param_cancel(["wau_param_cancel"])
    n_src_wa_param_c__wa_param_run(["wa_param_run"])
    n_include_canvas_text_h__advance["canvas_text.advance"]
    n_src_web_audio_internal_h__wa_bus_size["web_audio_internal.wa_bus_size"]
    n_src_web_audio_internal_h__wa_get["web_audio_internal.wa_get"]
    n_src_web_audio_internal_h__wa_mix["web_audio_internal.wa_mix"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_wa_param_c__wau_param_event --> n_src_wa_param_c__insert_234
    n_src_wa_param_c__wau_param_set --> n_src_wa_param_c__wau_param_event
    n_src_wa_param_c__wau_param_cancel --> n_src_wa_param_c__insert_234
    n_src_wa_param_c__wa_param_run -.-> n_include_canvas_text_h__advance
    n_src_wa_param_c__wa_param_run -.-> n_src_web_audio_internal_h__wa_bus_size
    n_src_wa_param_c__wa_param_run -.-> n_src_web_audio_internal_h__wa_get
    n_src_wa_param_c__wa_param_run -.-> n_src_web_audio_internal_h__wa_mix
    n_src_wa_param_c__wau_param_event -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_param_c__wau_param_cancel -.-> n_include_canvas_text_h__advance
```

## Functions

<a id="wa_param_init"></a>

### `wa_param_init`

`function` | [src/wa_param.c:11](../../src/wa_param.c#L11)

```c
void wa_param_init(wa_param *p, double v, double lo, double hi)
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

`function` | [src/wa_param.c:19](../../src/wa_param.c#L19)

```c
void wa_param_free(wa_param *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `wa_param *` |  |  |

---

<a id="wa_param_run"></a>

### `wa_param_run`

`function` | [src/wa_param.c:82](../../src/wa_param.c#L82)

```c
void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat)
```

wa_param.c: Q values of parameter p for this quantum. *flat: they are all the same.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `nd` | `wa_node *` |  |  |
| `pi` | `int` |  |  |
| `out` | `float *` |  |  |
| `flat` | `int *` |  |  |

> **Inherited:** Documentation from [`wa_param_run`](#wa_param_run) (src/web_audio_internal.h:84).

*Calls:* [`advance`](include.canvas_text.h.md#advance), [`wa_bus_size`](src.web_audio_internal.h.md#wa_bus_size), [`wa_get`](src.web_audio_internal.h.md#wa_get), [`wa_mix`](src.web_audio_internal.h.md#wa_mix)

---

<a id="wau_param_event"></a>

### `wau_param_event`

`function` | [src/wa_param.c:170](../../src/wa_param.c#L170)

```c
int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const float *curve, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `pi` | `int` |  |  |
| `ev` | `wau_event` |  |  |
| `v` | `double` |  |  |
| `t` | `double` |  |  |
| `x` | `double` |  |  |
| `curve` | `float *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`insert`](#insert), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`wau_param_set`](#wau_param_set)

---

<a id="wau_param_set"></a>

### `wau_param_set`

`function` | [src/wa_param.c:193](../../src/wa_param.c#L193)

```c
int wau_param_set(wau_ctx *c, int id, int pi, double v)
```

AudioParam.

Times are context seconds. 0, or -1 (bad argument, overlap with a curve, too many).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `pi` | `int` |  |  |
| `v` | `double` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wau_param_set`](#wau_param_set) (include/web_audio.h:73).

*Calls:* [`wau_param_event`](#wau_param_event)

---

<a id="wau_param_get"></a>

### `wau_param_get`

`function` | [src/wa_param.c:201](../../src/wa_param.c#L201)

```c
double wau_param_get(const wau_ctx *c, int id, int pi)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `pi` | `int` |  |  |

**Returns:** `double`

---

<a id="wau_param_krate"></a>

### `wau_param_krate`

`function` | [src/wa_param.c:206](../../src/wa_param.c#L206)

```c
int wau_param_krate(wau_ctx *c, int id, int pi, int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `pi` | `int` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

---

<a id="wau_param_cancel"></a>

### `wau_param_cancel`

`function` | [src/wa_param.c:213](../../src/wa_param.c#L213)

```c
int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wau_ctx *` |  |  |
| `id` | `int` |  |  |
| `pi` | `int` |  |  |
| `t` | `double` |  |  |
| `hold` | `int` |  |  |

**Returns:** `int`

*Calls:* [`advance`](include.canvas_text.h.md#advance), [`insert`](#insert)

---

<a id="insert"></a>

### `insert`

`function` | [src/wa_param.c:234](../../src/wa_param.c#L234)

```c
return insert(p, (wa_ev)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wa_ev` |  |  |  |

**Returns:** `return`

*Called by:* [`wau_param_cancel`](#wau_param_cancel), [`wau_param_event`](#wau_param_event)

---
