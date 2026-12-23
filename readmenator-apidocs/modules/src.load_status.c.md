# `src/load_status.c`

> Source: [src/load_status.c:1](../../src/load_status.c#L1) | language `c` | coverage 80.0% | [API index](../index.md)

load_status -- see include/load_status.h and spec/load_status.md.

## Contents

- **Functions:** [`lds_step`](#lds_step), [`lds_alpha`](#lds_alpha), [`lds_text`](#lds_text)
- **Macros:** [`LDS_HOST_MAX`](#lds_host_max)

## Functions

<a id="lds_step"></a>

### `lds_step`

`function` | [src/load_status.c:18](../../src/load_status.c#L18)

```c
double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms)
```

Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in [0, 1]. now/total: body bytes received / announced (total <= 0: unknown).

NULL st: 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `lds_state *` |  |  |
| `nav` | `uint64_t` |  |  |
| `phase` | `lds_phase` |  |  |
| `now` | `int64_t` |  |  |
| `total` | `int64_t` |  |  |
| `t_ms` | `uint64_t` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`lds_step`](#lds_step) (include/load_status.h:34).

---

<a id="lds_alpha"></a>

### `lds_alpha`

`function` | [src/load_status.c:47](../../src/load_status.c#L47)

```c
double lds_alpha(const lds_state *st, uint64_t t_ms)
```

Opacity of the bar at t_ms: 1 while loading, then down to 0 (also: nothing to draw).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `lds_state *` |  |  |
| `t_ms` | `uint64_t` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`lds_alpha`](#lds_alpha) (include/load_status.h:37).

---

<a id="lds_text"></a>

### `lds_text`

`function` | [src/load_status.c:81](../../src/load_status.c#L81)

```c
size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap)
```

"Waiting for HOST..." into out (always terminated).

Returns its length, 0 when url has no host.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `phase` | `lds_phase` |  |  |
| `url` | `char *` |  |  |
| `now` | `int64_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`lds_text`](#lds_text) (include/load_status.h:40).

---

## Macros

<a id="lds_host_max"></a>

### `LDS_HOST_MAX`

`macro` | [src/load_status.c:8](../../src/load_status.c#L8)

```c
#define LDS_HOST_MAX
```

---
