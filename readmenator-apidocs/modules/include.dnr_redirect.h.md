# `include/dnr_redirect.h`

> Source: [include/dnr_redirect.h:1](../../include/dnr_redirect.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Functions:** [`drd_parse`](#drd_parse), [`drd_apply`](#drd_apply)
- **Macros:** [`DRD_MAX_URL`](#drd_max_url), [`DRD_MAX_PLAN`](#drd_max_plan)

## Functions

<a id="drd_parse"></a>

### `drd_parse`

`function` | [include/dnr_redirect.h:27](../../include/dnr_redirect.h#L27)

```c
int drd_parse(const jsl_doc *d, int node, const drx *re, drd_kind *kind, char *plan, size_t cap);
```

Compiles the action.redirect object `node` into a NUL-terminated plan (never holding a NUL inside). re: the compiled regexFilter of the rule, or NULL.

0, or -1 when it is malformed (the rule is dropped). DRD_PATH: the plan is the package path without its leading '/'.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `jsl_doc *` |  |  |
| `node` | `int` |  |  |
| `re` | `drx *` |  |  |
| `kind` | `drd_kind *` |  |  |
| `plan` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

<a id="drd_apply"></a>

### `drd_apply`

`function` | [include/dnr_redirect.h:31](../../include/dnr_redirect.h#L31)

```c
int drd_apply(drd_kind kind, const char *plan, const drx *re, const char *url, char *out, size_t cap);
```

The address the plan gives for url, NUL-terminated into out.

1, or 0 when it gives none: not a usable address, too long, or the requested one again. Never for DRD_PATH.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` | `drd_kind` |  |  |
| `plan` | `char *` |  |  |
| `re` | `drx *` |  |  |
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

---

## Macros

<a id="drd_max_url"></a>

### `DRD_MAX_URL`

`macro` | [include/dnr_redirect.h:19](../../include/dnr_redirect.h#L19)

```c
#define DRD_MAX_URL
```

---

<a id="drd_max_plan"></a>

### `DRD_MAX_PLAN`

`macro` | [include/dnr_redirect.h:20](../../include/dnr_redirect.h#L20)

```c
#define DRD_MAX_PLAN
```

bytes of a target, NUL included (= SF_MAX_URL)

---
