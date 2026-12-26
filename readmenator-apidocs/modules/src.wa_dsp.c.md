# `src/wa_dsp.c`

> Source: [src/wa_dsp.c:1](../../src/wa_dsp.c#L1) | language `c` | coverage 46.2% | [API index](../index.md)

## Contents

- **Functions:** [`wad_sin`](#wad_sin), [`wad_cos`](#wad_cos), [`wad_atan2`](#wad_atan2), [`wad_exp2`](#wad_exp2), [`wad_log2`](#wad_log2), [`wad_pow`](#wad_pow), [`wad_exp`](#wad_exp), [`wad_twiddle`](#wad_twiddle), [`wad_fft`](#wad_fft), [`wad_biquad`](#wad_biquad), [`wad_resampled`](#wad_resampled), [`wad_resample`](#wad_resample)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_wa_dsp_c__wad_pow(["wad_pow"])
    n_src_wa_dsp_c__wad_exp2(["wad_exp2"])
    n_src_wa_dsp_c__wad_log2(["wad_log2"])
    n_src_wa_dsp_c__wad_exp(["wad_exp"])
    n_src_wa_dsp_c__wad_biquad(["wad_biquad"])
    n_src_wa_dsp_c__wad_cos(["wad_cos"])
    n_src_wa_dsp_c__wad_sin(["wad_sin"])
    n_src_wa_dsp_c__wad_resample(["wad_resample"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_wa_dsp_c__wad_pow --> n_src_wa_dsp_c__wad_exp2
    n_src_wa_dsp_c__wad_pow --> n_src_wa_dsp_c__wad_log2
    n_src_wa_dsp_c__wad_exp --> n_src_wa_dsp_c__wad_exp2
    n_src_wa_dsp_c__wad_biquad --> n_src_wa_dsp_c__wad_cos
    n_src_wa_dsp_c__wad_biquad --> n_src_wa_dsp_c__wad_exp2
    n_src_wa_dsp_c__wad_biquad --> n_src_wa_dsp_c__wad_sin
    n_src_wa_dsp_c__wad_resample --> n_src_wa_dsp_c__wad_cos
    n_src_wa_dsp_c__wad_resample --> n_src_wa_dsp_c__wad_sin
    n_src_wa_dsp_c__wad_log2 -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_dsp_c__wad_biquad -.-> n_src_wamr_glue_c__memcpy
    n_src_wa_dsp_c__wad_resample -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="wad_sin"></a>

### `wad_sin`

`function` | [src/wa_dsp.c:34](../../src/wa_dsp.c#L34)

```c
double wad_sin(double x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

*Called by:* [`wad_biquad`](#wad_biquad), [`wad_resample`](#wad_resample)

---

<a id="wad_cos"></a>

### `wad_cos`

`function` | [src/wa_dsp.c:35](../../src/wa_dsp.c#L35)

```c
double wad_cos(double x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

*Called by:* [`wad_biquad`](#wad_biquad), [`wad_resample`](#wad_resample)

---

<a id="wad_atan2"></a>

### `wad_atan2`

`function` | [src/wa_dsp.c:48](../../src/wa_dsp.c#L48)

```c
double wad_atan2(double y, double x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `y` | `double` |  |  |
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_exp2"></a>

### `wad_exp2`

`function` | [src/wa_dsp.c:67](../../src/wa_dsp.c#L67)

```c
double wad_exp2(double x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

*Called by:* [`wad_biquad`](#wad_biquad), [`wad_exp`](#wad_exp), [`wad_pow`](#wad_pow)

---

<a id="wad_log2"></a>

### `wad_log2`

`function` | [src/wa_dsp.c:76](../../src/wa_dsp.c#L76)

```c
double wad_log2(double x)
```

clamped: never inf for a finite x

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`wad_log2`](#wad_log2) (include/wa_dsp.h:21).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`wad_pow`](#wad_pow)

---

<a id="wad_pow"></a>

### `wad_pow`

`function` | [src/wa_dsp.c:93](../../src/wa_dsp.c#L93)

```c
double wad_pow(double a, double b)
```

x <= 0 gives -1074

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `double` |  |  |
| `b` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`wad_pow`](#wad_pow) (include/wa_dsp.h:22).

*Calls:* [`wad_exp2`](#wad_exp2), [`wad_log2`](#wad_log2)

---

<a id="wad_exp"></a>

### `wad_exp`

`function` | [src/wa_dsp.c:94](../../src/wa_dsp.c#L94)

```c
double wad_exp(double x)
```

a <= 0 gives 0

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`wad_exp`](#wad_exp) (include/wa_dsp.h:23).

*Calls:* [`wad_exp2`](#wad_exp2)

---

<a id="wad_twiddle"></a>

### `wad_twiddle`

`function` | [src/wa_dsp.c:96](../../src/wa_dsp.c#L96)

```c
void wad_twiddle(float *tw, size_t n)
```

In-place complex FFT of n = 2^k <= 32768; inverse is unscaled. tw: n/2 pairs from wad_twiddle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tw` | `float *` |  |  |
| `n` | `size_t` |  |  |

> **Inherited:** Documentation from [`wad_twiddle`](#wad_twiddle) (include/wa_dsp.h:26).

---

<a id="wad_fft"></a>

### `wad_fft`

`function` | [src/wa_dsp.c:103](../../src/wa_dsp.c#L103)

```c
void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `re` | `float *` |  |  |
| `im` | `float *` |  |  |
| `n` | `size_t` |  |  |
| `tw` | `float *` |  |  |
| `inverse` | `int` |  |  |

---

<a id="wad_biquad"></a>

### `wad_biquad`

`function` | [src/wa_dsp.c:128](../../src/wa_dsp.c#L128)

```c
void wad_biquad(int type, double f, double q, double g, double c[5])
```

The biquad of Web Audio (type as WAU_K_TYPE): b0 b1 b2 a1 a2, a0 = 1. f in 0..1 of Nyquist.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` | `int` |  |  |
| `f` | `double` |  |  |
| `q` | `double` |  |  |
| `g` | `double` |  |  |
| `c` | `double [5]` |  |  |

> **Inherited:** Documentation from [`wad_biquad`](#wad_biquad) (include/wa_dsp.h:30).

*Calls:* [`wad_cos`](#wad_cos), [`wad_exp2`](#wad_exp2), [`wad_sin`](#wad_sin), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="wad_resampled"></a>

### `wad_resampled`

`function` | [src/wa_dsp.c:179](../../src/wa_dsp.c#L179)

```c
size_t wad_resampled(size_t n, double from, double to)
```

n samples at [`from`](include.smooth_scroll.h.md#from) Hz as m = wad_resampled(n, from, to) at `to` Hz, by a windowed sinc.

0 or -1 (OOM).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` | `size_t` |  |  |
| `from` | `double` |  |  |
| `to` | `double` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`wad_resampled`](#wad_resampled) (include/wa_dsp.h:33).

---

<a id="wad_resample"></a>

### `wad_resample`

`function` | [src/wa_dsp.c:181](../../src/wa_dsp.c#L181)

```c
int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `float *` |  |  |
| `n` | `size_t` |  |  |
| `from` | `double` |  |  |
| `out` | `float *` |  |  |
| `m` | `size_t` |  |  |
| `to` | `double` |  |  |

**Returns:** `int`

*Calls:* [`wad_cos`](#wad_cos), [`wad_sin`](#wad_sin), [`memcpy`](src.wamr_glue.c.md#memcpy)

---
