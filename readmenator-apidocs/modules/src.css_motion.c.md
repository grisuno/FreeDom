# `src/css_motion.c`

> Source: [src/css_motion.c:1](../../src/css_motion.c#L1) | language `c` | coverage 63.6% | [API index](../index.md)

css_motion (cmo_) -- implementation.

Contract: include/css_motion.h, spec/motion.md.

## Contents

- **Functions:** [`cmo_hash`](#cmo_hash), [`cmo_parse_ease`](#cmo_parse_ease), [`cmo_ease_at`](#cmo_ease_at), [`cmo_longhand`](#cmo_longhand), [`cmo_set`](#cmo_set), [`cmo_shorthand`](#cmo_shorthand), [`cmo_text`](#cmo_text), [`cmo_trans_groups`](#cmo_trans_groups), [`cmo_has_anim`](#cmo_has_anim), [`cmo_take`](#cmo_take), [`cmo_mix`](#cmo_mix), [`cmo_diff`](#cmo_diff), [`cmo_kf_add`](#cmo_kf_add), [`cmo_table_kf`](#cmo_table_kf), [`cmo_table_add`](#cmo_table_add), [`cmo_table_copy`](#cmo_table_copy), [`cmo_table_free`](#cmo_table_free), [`cmo_table_ok`](#cmo_table_ok)
- **Macros:** [`CMO_MAX_MS`](#cmo_max_ms), [`X`](#x), [`X4`](#x4)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_motion_c__cmo_kf_add(["cmo_kf_add"])
    n_src_css_motion_c__cmo_take(["cmo_take"])
    n_src_css_motion_c__cmo_table_add(["cmo_table_add"])
    n_src_css_motion_c__cmo_table_kf(["cmo_table_kf"])
    n_src_css_motion_c__cmo_table_copy(["cmo_table_copy"])
    n_src_css_motion_c__cmo_table_free(["cmo_table_free"])
    n_src_css_motion_c__cmo_parse_ease(["cmo_parse_ease"])
    n_src_shims_members_js__word["members.word"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_css_motion_c__cmo_longhand(["cmo_longhand"])
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_css_motion_c__cmo_shorthand(["cmo_shorthand"])
    n_src_css_motion_c__cmo_text(["cmo_text"])
    n_src_css_motion_c__cmo_kf_add --> n_src_css_motion_c__cmo_take
    n_src_css_motion_c__cmo_table_add --> n_src_css_motion_c__cmo_table_kf
    n_src_css_motion_c__cmo_table_copy --> n_src_css_motion_c__cmo_table_free
    n_src_css_motion_c__cmo_parse_ease -.-> n_src_shims_members_js__word
    n_src_css_motion_c__cmo_parse_ease -.-> n_src_wamr_glue_c__memcpy
    n_src_css_motion_c__cmo_longhand -.-> n_src_css_color_c__strncmp
    n_src_css_motion_c__cmo_longhand -.-> n_src_shims_members_js__word
    n_src_css_motion_c__cmo_shorthand -.-> n_src_wamr_glue_c__memcpy
    n_src_css_motion_c__cmo_text -.-> n_src_wamr_glue_c__memcpy
    n_src_css_motion_c__cmo_table_add -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="cmo_hash"></a>

### `cmo_hash`

`function` | [src/css_motion.c:15](../../src/css_motion.c#L15)

```c
uint32_t cmo_hash(const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uint32_t`

---

<a id="cmo_parse_ease"></a>

### `cmo_parse_ease`

`function` | [src/css_motion.c:79](../../src/css_motion.c#L79)

```c
int cmo_parse_ease(const char *a, size_t n, cmo_ease *out)
```

1 iff val is one <easing-function>.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `cmo_ease *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_parse_ease`](#cmo_parse_ease) (include/css_motion.h:116).

*Calls:* [`word`](src.shims.members.js.md#word), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cmo_ease_at"></a>

### `cmo_ease_at`

`function` | [src/css_motion.c:125](../../src/css_motion.c#L125)

```c
double cmo_ease_at(const cmo_ease *e, double t)
```

Eased progress; t outside 0..1 is clamped, the result may overshoot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `cmo_ease *` |  |  |
| `t` | `double` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`cmo_ease_at`](#cmo_ease_at) (include/css_motion.h:118).

---

<a id="cmo_longhand"></a>

### `cmo_longhand`

`function` | [src/css_motion.c:149](../../src/css_motion.c#L149)

```c
int cmo_longhand(const char *p)
```

The list a longhand names, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_longhand`](#cmo_longhand) (include/css_motion.h:106).

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`word`](src.shims.members.js.md#word)

---

<a id="cmo_set"></a>

### `cmo_set`

`function` | [src/css_motion.c:229](../../src/css_motion.c#L229)

```c
int cmo_set(cmo_css *c, int list, const char *val)
```

Writes val into its list of *c, the whole list or nothing.

1, or 0 = not a value of that longhand (*c untouched). c NULL only checks.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |
| `list` | `int` |  |  |
| `val` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_set`](#cmo_set) (include/css_motion.h:109).

---

<a id="cmo_shorthand"></a>

### `cmo_shorthand`

`function` | [src/css_motion.c:256](../../src/css_motion.c#L256)

```c
int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT])
```

The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text.

1, or 0 when the value is not valid.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `transition` | `int` |  |  |
| `CMO_TEXT` | `char out[CMO_LISTS][ ]` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_shorthand`](#cmo_shorthand) (include/css_motion.h:114).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cmo_text"></a>

### `cmo_text`

`function` | [src/css_motion.c:307](../../src/css_motion.c#L307)

```c
size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap)
```

The computed value of a list as getComputedStyle writes it; its length, 0 when it does not fit.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |
| `list` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`cmo_text`](#cmo_text) (include/css_motion.h:111).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cmo_trans_groups"></a>

### `cmo_trans_groups`

`function` | [src/css_motion.c:333](../../src/css_motion.c#L333)

```c
uint32_t cmo_trans_groups(const cmo_css *c)
```

The groups c can move on the painter's side (its transitions; its animations are the keyframes').

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`cmo_trans_groups`](#cmo_trans_groups) (include/css_motion.h:121).

---

<a id="cmo_has_anim"></a>

### `cmo_has_anim`

`function` | [src/css_motion.c:342](../../src/css_motion.c#L342)

```c
int cmo_has_anim(const cmo_css *c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |

**Returns:** `int`

---

<a id="cmo_take"></a>

### `cmo_take`

`function` | [src/css_motion.c:349](../../src/css_motion.c#L349)

```c
void cmo_take(cmo_vals *d, const cmo_vals *s, uint32_t g)
```

Copies the groups of g.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `cmo_vals *` |  |  |
| `s` | `cmo_vals *` |  |  |
| `g` | `uint32_t` |  |  |

> **Inherited:** Documentation from [`cmo_take`](#cmo_take) (include/css_motion.h:141).

*Called by:* [`cmo_kf_add`](#cmo_kf_add)

---

<a id="cmo_mix"></a>

### `cmo_mix`

`function` | [src/css_motion.c:356](../../src/css_motion.c#L356)

```c
void cmo_mix(cmo_vals *o, const cmo_vals *a, const cmo_vals *b, double p)
```

From a to b at p, group by group: only groups both have.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` | `cmo_vals *` |  |  |
| `a` | `cmo_vals *` |  |  |
| `b` | `cmo_vals *` |  |  |
| `p` | `double` |  |  |

> **Inherited:** Documentation from [`cmo_mix`](#cmo_mix) (include/css_motion.h:137).

---

<a id="cmo_diff"></a>

### `cmo_diff`

`function` | [src/css_motion.c:363](../../src/css_motion.c#L363)

```c
uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g)
```

The groups of g in which a and b differ.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `cmo_vals *` |  |  |
| `b` | `cmo_vals *` |  |  |
| `g` | `uint32_t` |  |  |

**Returns:** `uint32_t`

> **Inherited:** Documentation from [`cmo_diff`](#cmo_diff) (include/css_motion.h:139).

---

<a id="cmo_kf_add"></a>

### `cmo_kf_add`

`function` | [src/css_motion.c:371](../../src/css_motion.c#L371)

```c
void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e)
```

A @keyframes as it is read: adds a stop, kept ascending; the same position merges, the later wins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kf` | `cmo_kf *` |  |  |
| `at` | `double` |  |  |
| `v` | `cmo_vals *` |  |  |
| `e` | `cmo_ease *` |  |  |

> **Inherited:** Documentation from [`cmo_kf_add`](#cmo_kf_add) (include/css_motion.h:125).

*Calls:* [`cmo_take`](#cmo_take)

---

<a id="cmo_table_kf"></a>

### `cmo_table_kf`

`function` `const` | [src/css_motion.c:400](../../src/css_motion.c#L400)

```c
const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |
| `name` | `uint32_t` |  |  |

**Returns:** `cmo_kf *`

*Called by:* [`cmo_table_add`](#cmo_table_add)

---

<a id="cmo_table_add"></a>

### `cmo_table_add`

`function` | [src/css_motion.c:405](../../src/css_motion.c#L405)

```c
int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const cmo_kf *kfs, size_t nkfs)
```

Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up (the last of a name wins), copied once.

0, or -1 when a bound or memory ran out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |
| `node` | `int32_t` |  |  |
| `c` | `cmo_css *` |  |  |
| `base` | `cmo_vals *` |  |  |
| `CMO_NX` | `int32_t x[ ]` |  |  |
| `kfs` | `cmo_kf *` |  |  |
| `nkfs` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_table_add`](#cmo_table_add) (include/css_motion.h:129).

*Calls:* [`cmo_table_kf`](#cmo_table_kf), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="cmo_table_copy"></a>

### `cmo_table_copy`

`function` | [src/css_motion.c:437](../../src/css_motion.c#L437)

```c
int cmo_table_copy(cmo_table *d, const cmo_table *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `cmo_table *` |  |  |
| `s` | `cmo_table *` |  |  |

**Returns:** `int`

*Calls:* [`cmo_table_free`](#cmo_table_free)

---

<a id="cmo_table_free"></a>

### `cmo_table_free`

`function` | [src/css_motion.c:448](../../src/css_motion.c#L448)

```c
void cmo_table_free(cmo_table *t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |

*Called by:* [`cmo_table_copy`](#cmo_table_copy)

---

<a id="cmo_table_ok"></a>

### `cmo_table_ok`

`function` | [src/css_motion.c:467](../../src/css_motion.c#L467)

```c
int cmo_table_ok(const cmo_table *t)
```

1 iff every index, enum and number of t is in range: run on whatever came from a worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cmo_table_ok`](#cmo_table_ok) (include/css_motion.h:134).

---

## Macros

<a id="cmo_max_ms"></a>

### `CMO_MAX_MS`

`macro` | [src/css_motion.c:10](../../src/css_motion.c#L10)

```c
#define CMO_MAX_MS
```

---

<a id="x"></a>

### `X`

`macro` | [src/css_motion.c:167](../../src/css_motion.c#L167)

```c
#define X(p)
```

---

<a id="x4"></a>

### `X4`

`macro` | [src/css_motion.c:168](../../src/css_motion.c#L168)

```c
#define X4(p)
```

---
