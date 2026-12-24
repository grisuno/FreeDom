# `src/css_computed.c`

> Source: [src/css_computed.c:1](../../src/css_computed.c#L1) | language `c` | coverage 33.3% | [API index](../index.md)

## Contents

- **Structs:** [`ccm_prop`](#ccm_prop)
- **Functions:** [`ccm_ua_display`](#ccm_ua_display), [`ccm_get`](#ccm_get), [`ccm_property_count`](#ccm_property_count), [`ccm_property_name`](#ccm_property_name)
- **Macros:** [`LEN_FIELD`](#len_field), [`LP_FIELD`](#lp_field), [`CCM_NPROPS`](#ccm_nprops)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_css_computed_c__ccm_get(["ccm_get"])
    n_include_css_computed_h__ccm_more["css_computed.ccm_more"]
    n_src_css_computed_c__ccm_get -.-> n_include_css_computed_h__ccm_more
```

## Structs

<a id="ccm_prop"></a>

### `ccm_prop`

`struct` `const` | [src/css_computed.c:349](../../src/css_computed.c#L349)

```c
typedef struct ccm_prop { const char *name; ccm_fn fn; } ccm_prop;
```

---

## Functions

<a id="ccm_ua_display"></a>

### `ccm_ua_display`

`function` `const` | [src/css_computed.c:57](../../src/css_computed.c#L57)

```c
const char *ccm_ua_display(const char *tag)
```

The HTML Rendering UA sheet's `display` for a tag when the cascade declared none (the engine keeps block-ness of plain tags in its own tables, not in the sheet).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tag` | `char *` |  |  |

**Returns:** `char *`

---

<a id="ccm_get"></a>

### `ccm_get`

`function` | [src/css_computed.c:383](../../src/css_computed.c#L383)

```c
size_t ccm_get(const ccm_input *in, const char *prop, char *out, size_t cap)
```

Writes the computed value of the kebab-case property [`prop`](include.css_decl.h.md#prop) into out (cap bytes, NUL terminated).

Returns its length, or 0 when the property is unknown, in which case out is "". in == NULL or cap == 0 => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `ccm_input *` |  |  |
| `prop` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`ccm_get`](#ccm_get) (include/css_computed.h:31).

*Calls:* [`ccm_more`](include.css_computed.h.md#ccm_more)

---

<a id="ccm_property_count"></a>

### `ccm_property_count`

`function` | [src/css_computed.c:398](../../src/css_computed.c#L398)

```c
size_t ccm_property_count(void)
```

The properties ccm_get knows, for enumeration (length/item/cssText).

**Returns:** `size_t`

> **Inherited:** Documentation from [`ccm_property_count`](#ccm_property_count) (include/css_computed.h:42).

---

<a id="ccm_property_name"></a>

### `ccm_property_name`

`function` `const` | [src/css_computed.c:400](../../src/css_computed.c#L400)

```c
const char *ccm_property_name(size_t i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

## Macros

<a id="len_field"></a>

### `LEN_FIELD`

`macro` | [src/css_computed.c:276](../../src/css_computed.c#L276)

```c
#define LEN_FIELD(NAME, FIELD, UNSET)
```

---

<a id="lp_field"></a>

### `LP_FIELD`

`macro` | [src/css_computed.c:300](../../src/css_computed.c#L300)

```c
#define LP_FIELD(NAME, FIELD, SLOT, UNSET)
```

---

<a id="ccm_nprops"></a>

### `CCM_NPROPS`

`macro` | [src/css_computed.c:381](../../src/css_computed.c#L381)

```c
#define CCM_NPROPS
```

---
