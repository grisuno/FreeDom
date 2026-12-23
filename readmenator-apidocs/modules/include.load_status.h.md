# `include/load_status.h`

> Source: [include/load_status.h:1](../../include/load_status.h#L1) | language `h` | coverage 66.7% | [API index](../index.md)

## Contents

- **Structs:** [`lds_state`](#lds_state)
- **Enums:** [`lds_phase`](#lds_phase)
- **Functions:** [`lds_step`](#lds_step), [`lds_alpha`](#lds_alpha), [`lds_text`](#lds_text)
- **Macros:** [`LDS_FADE_MS`](#lds_fade_ms), [`LDS_TEXT_MAX`](#lds_text_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class lds_phase
    <<enum>> lds_phase
    class lds_state
    <<struct>> lds_state
    class lds_state_nav
    <<type_alias>> lds_state_nav
```

## Structs

<a id="lds_state"></a>

### `lds_state`

`struct` | [include/load_status.h:23](../../include/load_status.h#L23)

```c
typedef struct lds_state
```

Zero-initialised = nothing has loaded yet.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`nav`](#lds_state-nav) | type_alias | Zero-initialised = nothing has loaded yet. |

<a id="lds_state-nav"></a>

#### `lds_state.nav`

`type_alias` | [include/load_status.h:23](../../include/load_status.h#L23)

```c
typedef struct lds_state { uint64_t nav;
```

Zero-initialised = nothing has loaded yet.

---

## Enums

<a id="lds_phase"></a>

### `lds_phase`

`enum` | [include/load_status.h:20](../../include/load_status.h#L20)

```c
typedef enum lds_phase { LDS_CONNECT = 0, LDS_WAIT, LDS_RECEIVE, LDS_RENDER } lds_phase;
```

---

## Functions

<a id="lds_step"></a>

### `lds_step`

`function` | [include/load_status.h:34](../../include/load_status.h#L34)

```c
double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput)

---

<a id="lds_alpha"></a>

### `lds_alpha`

`function` | [include/load_status.h:37](../../include/load_status.h#L37)

```c
double lds_alpha(const lds_state *st, uint64_t t_ms);
```

Opacity of the bar at t_ms: 1 while loading, then down to 0 (also: nothing to draw).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `lds_state *` |  |  |
| `t_ms` | `uint64_t` |  |  |

**Returns:** `double`

---

<a id="lds_text"></a>

### `lds_text`

`function` | [include/load_status.h:40](../../include/load_status.h#L40)

```c
size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="lds_fade_ms"></a>

### `LDS_FADE_MS`

`macro` | [include/load_status.h:17](../../include/load_status.h#L17)

```c
#define LDS_FADE_MS
```

---

<a id="lds_text_max"></a>

### `LDS_TEXT_MAX`

`macro` | [include/load_status.h:18](../../include/load_status.h#L18)

```c
#define LDS_TEXT_MAX
```

a finished bar fills up and fades for this long

---
