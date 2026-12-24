# `include/css_motion.h`

> Source: [include/css_motion.h:1](../../include/css_motion.h#L1) | language `h` | coverage 57.1% | [API index](../index.md)

## Contents

- **Structs:** [`cmo_vals`](#cmo_vals), [`cmo_ease`](#cmo_ease), [`cmo_css`](#cmo_css), [`cmo_stop`](#cmo_stop), [`cmo_kf`](#cmo_kf), [`cmo_node`](#cmo_node), [`cmo_table`](#cmo_table)
- **Type Aliases:** [`mask`](#mask), [`jump`](#jump), [`at`](#at), [`n`](#n), [`spec`](#spec)
- **Functions:** [`cmo_hash`](#cmo_hash), [`cmo_longhand`](#cmo_longhand), [`cmo_set`](#cmo_set), [`cmo_text`](#cmo_text), [`cmo_shorthand`](#cmo_shorthand), [`cmo_parse_ease`](#cmo_parse_ease), [`cmo_ease_at`](#cmo_ease_at), [`cmo_trans_groups`](#cmo_trans_groups), [`cmo_has_anim`](#cmo_has_anim), [`cmo_kf_add`](#cmo_kf_add), [`cmo_table_add`](#cmo_table_add), [`cmo_table_kf`](#cmo_table_kf), [`cmo_table_copy`](#cmo_table_copy), [`cmo_table_free`](#cmo_table_free), [`cmo_table_ok`](#cmo_table_ok), [`cmo_mix`](#cmo_mix), [`cmo_diff`](#cmo_diff), [`cmo_take`](#cmo_take)
- **Macros:** [`CMO_ANIMS`](#cmo_anims), [`CMO_TRANS`](#cmo_trans), [`CMO_STOPS`](#cmo_stops), [`CMO_MAX_KF`](#cmo_max_kf), [`CMO_MAX_SPECS`](#cmo_max_specs), [`CMO_MAX_NODES`](#cmo_max_nodes), [`CMO_IDENT`](#cmo_ident), [`CMO_TEXT`](#cmo_text), [`CMO_X_NONE`](#cmo_x_none), [`CMO_ANY`](#cmo_any)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class mask
    <<type_alias>> mask
    class cmo_vals
    <<struct>> cmo_vals
    class jump
    <<type_alias>> jump
    class cmo_ease
    <<struct>> cmo_ease
    class cmo_css
    <<struct>> cmo_css
    class cmo_css_n
    <<type_alias>> cmo_css_n
    class at
    <<type_alias>> at
    class cmo_stop
    <<struct>> cmo_stop
    class n
    <<type_alias>> n
    class cmo_kf
    <<struct>> cmo_kf
    class spec
    <<type_alias>> spec
    class cmo_node
    <<struct>> cmo_node
    class cmo_table
    <<struct>> cmo_table
```

## Structs

<a id="cmo_vals"></a>

### `cmo_vals`

`struct` | [include/css_motion.h:48](../../include/css_motion.h#L48)

```c
typedef struct cmo_vals
```

---

<a id="cmo_ease"></a>

### `cmo_ease`

`struct` | [include/css_motion.h:56](../../include/css_motion.h#L56)

```c
typedef struct cmo_ease
```

---

<a id="cmo_css"></a>

### `cmo_css`

`struct` | [include/css_motion.h:63](../../include/css_motion.h#L63)

```c
typedef struct cmo_css
```

The computed longhands of one element; n[list] 0 = the initial value.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`n`](#cmo_css-n) | type_alias | The computed longhands of one element; n[list] 0 = the initial value. |

<a id="cmo_css-n"></a>

#### `cmo_css.n`

`type_alias` | [include/css_motion.h:63](../../include/css_motion.h#L63)

```c
typedef struct cmo_css { uint8_t n[CMO_LISTS];
```

The computed longhands of one element; n[list] 0 = the initial value.

---

<a id="cmo_stop"></a>

### `cmo_stop`

`struct` | [include/css_motion.h:76](../../include/css_motion.h#L76)

```c
typedef struct cmo_stop
```

---

<a id="cmo_kf"></a>

### `cmo_kf`

`struct` | [include/css_motion.h:83](../../include/css_motion.h#L83)

```c
typedef struct cmo_kf
```

---

<a id="cmo_node"></a>

### `cmo_node`

`struct` | [include/css_motion.h:88](../../include/css_motion.h#L88)

```c
typedef struct cmo_node
```

---

<a id="cmo_table"></a>

### `cmo_table`

`struct` | [include/css_motion.h:95](../../include/css_motion.h#L95)

```c
typedef struct cmo_table
```

A view's moving elements.

Zero = none; owned (cmo_table_free).

---

## Type Aliases

<a id="mask"></a>

### `mask`

`type_alias` | [include/css_motion.h:47](../../include/css_motion.h#L47)

```c
typedef struct cmo_vals { uint32_t mask;
```

---

<a id="jump"></a>

### `jump`

`type_alias` | [include/css_motion.h:55](../../include/css_motion.h#L55)

```c
typedef struct cmo_ease { uint8_t kind, jump;
```

---

<a id="at"></a>

### `at`

`type_alias` | [include/css_motion.h:75](../../include/css_motion.h#L75)

```c
typedef struct cmo_stop { float at;
```

---

<a id="n"></a>

### `n`

`type_alias` | [include/css_motion.h:82](../../include/css_motion.h#L82)

```c
typedef struct cmo_kf { uint32_t name, n;
```

---

<a id="spec"></a>

### `spec`

`type_alias` | [include/css_motion.h:87](../../include/css_motion.h#L87)

```c
typedef struct cmo_node { int32_t node, spec;
```

---

## Functions

<a id="cmo_hash"></a>

### `cmo_hash`

`function` | [include/css_motion.h:103](../../include/css_motion.h#L103)

```c
uint32_t cmo_hash(const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `uint32_t`

---

<a id="cmo_longhand"></a>

### `cmo_longhand`

`function` | [include/css_motion.h:106](../../include/css_motion.h#L106)

```c
int cmo_longhand(const char *prop);
```

The list a longhand names, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` | `char *` |  |  |

**Returns:** `int`

---

<a id="cmo_set"></a>

### `cmo_set`

`function` | [include/css_motion.h:109](../../include/css_motion.h#L109)

```c
int cmo_set(cmo_css *c, int list, const char *val);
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

---

<a id="cmo_text"></a>

### `cmo_text`

`function` | [include/css_motion.h:111](../../include/css_motion.h#L111)

```c
size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap);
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

---

<a id="cmo_shorthand"></a>

### `cmo_shorthand`

`function` | [include/css_motion.h:114](../../include/css_motion.h#L114)

```c
int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT]);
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

---

<a id="cmo_parse_ease"></a>

### `cmo_parse_ease`

`function` | [include/css_motion.h:116](../../include/css_motion.h#L116)

```c
int cmo_parse_ease(const char *val, size_t n, cmo_ease *out);
```

1 iff val is one <easing-function>.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `val` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `cmo_ease *` |  |  |

**Returns:** `int`

---

<a id="cmo_ease_at"></a>

### `cmo_ease_at`

`function` | [include/css_motion.h:118](../../include/css_motion.h#L118)

```c
double cmo_ease_at(const cmo_ease *e, double t);
```

Eased progress; t outside 0..1 is clamped, the result may overshoot.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `cmo_ease *` |  |  |
| `t` | `double` |  |  |

**Returns:** `double`

---

<a id="cmo_trans_groups"></a>

### `cmo_trans_groups`

`function` | [include/css_motion.h:121](../../include/css_motion.h#L121)

```c
uint32_t cmo_trans_groups(const cmo_css *c);
```

The groups c can move on the painter's side (its transitions; its animations are the keyframes').

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |

**Returns:** `uint32_t`

---

<a id="cmo_has_anim"></a>

### `cmo_has_anim`

`function` | [include/css_motion.h:122](../../include/css_motion.h#L122)

```c
int cmo_has_anim(const cmo_css *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `cmo_css *` |  |  |

**Returns:** `int`

---

<a id="cmo_kf_add"></a>

### `cmo_kf_add`

`function` | [include/css_motion.h:125](../../include/css_motion.h#L125)

```c
void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e);
```

A @keyframes as it is read: adds a stop, kept ascending; the same position merges, the later wins.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kf` | `cmo_kf *` |  |  |
| `at` | `double` |  |  |
| `v` | `cmo_vals *` |  |  |
| `e` | `cmo_ease *` |  |  |

---

<a id="cmo_table_add"></a>

### `cmo_table_add`

`function` | [include/css_motion.h:129](../../include/css_motion.h#L129)

```c
int cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const cmo_kf *kfs, size_t nkfs);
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

---

<a id="cmo_table_kf"></a>

### `cmo_table_kf`

`function` `const` | [include/css_motion.h:130](../../include/css_motion.h#L130)

```c
const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |
| `name` | `uint32_t` |  |  |

**Returns:** `cmo_kf *`

---

<a id="cmo_table_copy"></a>

### `cmo_table_copy`

`function` | [include/css_motion.h:131](../../include/css_motion.h#L131)

```c
int cmo_table_copy(cmo_table *dst, const cmo_table *src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `cmo_table *` |  |  |
| `src` | `cmo_table *` |  |  |

**Returns:** `int`

---

<a id="cmo_table_free"></a>

### `cmo_table_free`

`function` | [include/css_motion.h:132](../../include/css_motion.h#L132)

```c
void cmo_table_free(cmo_table *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |

---

<a id="cmo_table_ok"></a>

### `cmo_table_ok`

`function` | [include/css_motion.h:134](../../include/css_motion.h#L134)

```c
int cmo_table_ok(const cmo_table *t);
```

1 iff every index, enum and number of t is in range: run on whatever came from a worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `cmo_table *` |  |  |

**Returns:** `int`

---

<a id="cmo_mix"></a>

### `cmo_mix`

`function` | [include/css_motion.h:137](../../include/css_motion.h#L137)

```c
void cmo_mix(cmo_vals *out, const cmo_vals *a, const cmo_vals *b, double p);
```

From a to b at p, group by group: only groups both have.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `cmo_vals *` |  |  |
| `a` | `cmo_vals *` |  |  |
| `b` | `cmo_vals *` |  |  |
| `p` | `double` |  |  |

---

<a id="cmo_diff"></a>

### `cmo_diff`

`function` | [include/css_motion.h:139](../../include/css_motion.h#L139)

```c
uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g);
```

The groups of g in which a and b differ.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `cmo_vals *` |  |  |
| `b` | `cmo_vals *` |  |  |
| `g` | `uint32_t` |  |  |

**Returns:** `uint32_t`

---

<a id="cmo_take"></a>

### `cmo_take`

`function` | [include/css_motion.h:141](../../include/css_motion.h#L141)

```c
void cmo_take(cmo_vals *dst, const cmo_vals *src, uint32_t g);
```

Copies the groups of g.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dst` | `cmo_vals *` |  |  |
| `src` | `cmo_vals *` |  |  |
| `g` | `uint32_t` |  |  |

---

## Macros

<a id="cmo_anims"></a>

### `CMO_ANIMS`

`macro` | [include/css_motion.h:16](../../include/css_motion.h#L16)

```c
#define CMO_ANIMS
```

---

<a id="cmo_trans"></a>

### `CMO_TRANS`

`macro` | [include/css_motion.h:17](../../include/css_motion.h#L17)

```c
#define CMO_TRANS
```

animations of one element

---

<a id="cmo_stops"></a>

### `CMO_STOPS`

`macro` | [include/css_motion.h:18](../../include/css_motion.h#L18)

```c
#define CMO_STOPS
```

transitions of one element

---

<a id="cmo_max_kf"></a>

### `CMO_MAX_KF`

`macro` | [include/css_motion.h:19](../../include/css_motion.h#L19)

```c
#define CMO_MAX_KF
```

stops of one @keyframes

---

<a id="cmo_max_specs"></a>

### `CMO_MAX_SPECS`

`macro` | [include/css_motion.h:20](../../include/css_motion.h#L20)

```c
#define CMO_MAX_SPECS
```

@keyframes of one page

---

<a id="cmo_max_nodes"></a>

### `CMO_MAX_NODES`

`macro` | [include/css_motion.h:21](../../include/css_motion.h#L21)

```c
#define CMO_MAX_NODES
```

distinct sets of longhands of one view

---

<a id="cmo_ident"></a>

### `CMO_IDENT`

`macro` | [include/css_motion.h:22](../../include/css_motion.h#L22)

```c
#define CMO_IDENT
```

moving elements of one view

---

<a id="cmo_text"></a>

### `CMO_TEXT`

`macro` | [include/css_motion.h:23](../../include/css_motion.h#L23)

```c
#define CMO_TEXT
```

a name kept for getComputedStyle

---

<a id="cmo_x_none"></a>

### `CMO_X_NONE`

`macro` | [include/css_motion.h:38](../../include/css_motion.h#L38)

```c
#define CMO_X_NONE
```

---

<a id="cmo_any"></a>

### `CMO_ANY`

`macro` | [include/css_motion.h:39](../../include/css_motion.h#L39)

```c
#define CMO_ANY
```

auto or none: nothing to go from or to

---
