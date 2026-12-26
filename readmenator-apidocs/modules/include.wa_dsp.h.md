# `include/wa_dsp.h`

> Source: [include/wa_dsp.h:1](../../include/wa_dsp.h#L1) | language `h` | coverage 42.9% | [API index](../index.md)

## Contents

- **Functions:** [`wad_sin`](#wad_sin), [`wad_cos`](#wad_cos), [`wad_atan2`](#wad_atan2), [`wad_exp2`](#wad_exp2), [`wad_log2`](#wad_log2), [`wad_pow`](#wad_pow), [`wad_exp`](#wad_exp), [`wad_twiddle`](#wad_twiddle), [`wad_fft`](#wad_fft), [`wad_biquad`](#wad_biquad), [`wad_resampled`](#wad_resampled), [`wad_resample`](#wad_resample)
- **Macros:** [`WAD_PI`](#wad_pi)

## Functions

<a id="wad_sin"></a>

### `wad_sin`

`function` | [include/wa_dsp.h:17](../../include/wa_dsp.h#L17)

```c
double wad_sin(double x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_cos"></a>

### `wad_cos`

`function` | [include/wa_dsp.h:18](../../include/wa_dsp.h#L18)

```c
double wad_cos(double x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_atan2"></a>

### `wad_atan2`

`function` | [include/wa_dsp.h:19](../../include/wa_dsp.h#L19)

```c
double wad_atan2(double y, double x);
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

`function` | [include/wa_dsp.h:20](../../include/wa_dsp.h#L20)

```c
double wad_exp2(double x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_log2"></a>

### `wad_log2`

`function` | [include/wa_dsp.h:21](../../include/wa_dsp.h#L21)

```c
double wad_log2(double x);
```

clamped: never inf for a finite x

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_pow"></a>

### `wad_pow`

`function` | [include/wa_dsp.h:22](../../include/wa_dsp.h#L22)

```c
double wad_pow(double a, double b);
```

x <= 0 gives -1074

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `double` |  |  |
| `b` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_exp"></a>

### `wad_exp`

`function` | [include/wa_dsp.h:23](../../include/wa_dsp.h#L23)

```c
double wad_exp(double x);
```

a <= 0 gives 0

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |

**Returns:** `double`

---

<a id="wad_twiddle"></a>

### `wad_twiddle`

`function` | [include/wa_dsp.h:26](../../include/wa_dsp.h#L26)

```c
void wad_twiddle(float *tw, size_t n);
```

In-place complex FFT of n = 2^k <= 32768; inverse is unscaled. tw: n/2 pairs from wad_twiddle.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tw` | `float *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="wad_fft"></a>

### `wad_fft`

`function` | [include/wa_dsp.h:27](../../include/wa_dsp.h#L27)

```c
void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse);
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

`function` | [include/wa_dsp.h:30](../../include/wa_dsp.h#L30)

```c
void wad_biquad(int type, double f, double q, double gain_db, double c[5]);
```

The biquad of Web Audio (type as WAU_K_TYPE): b0 b1 b2 a1 a2, a0 = 1. f in 0..1 of Nyquist.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` | `int` |  |  |
| `f` | `double` |  |  |
| `q` | `double` |  |  |
| `gain_db` | `double` |  |  |
| `c` | `double [5]` |  |  |

---

<a id="wad_resampled"></a>

### `wad_resampled`

`function` | [include/wa_dsp.h:33](../../include/wa_dsp.h#L33)

```c
size_t wad_resampled(size_t n, double from, double to);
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

---

<a id="wad_resample"></a>

### `wad_resample`

`function` | [include/wa_dsp.h:34](../../include/wa_dsp.h#L34)

```c
int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to);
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

---

## Macros

<a id="wad_pi"></a>

### `WAD_PI`

`macro` | [include/wa_dsp.h:15](../../include/wa_dsp.h#L15)

```c
#define WAD_PI
```

---
