# `src/cert_log.c`

> Source: [src/cert_log.c:1](../../src/cert_log.c#L1) | language `c` | coverage 54.5% | [API index](../index.md)

cert_log -- see include/cert_log.h and spec/cert_log.md.

## Contents

- **Functions:** [`clg_check`](#clg_check), [`clg_policy`](#clg_policy), [`clg_judge`](#clg_judge), [`clg_days_left`](#clg_days_left)
- **Macros:** [`CLG_SKEW_MS`](#clg_skew_ms), [`CLG_SHORT_S`](#clg_short_s), [`CLG_ENTRY_X509`](#clg_entry_x509), [`CLG_ENTRY_PRE`](#clg_entry_pre), [`CLG_EXT_LEAF`](#clg_ext_leaf), [`CLG_EXT_LEAF_LEN`](#clg_ext_leaf_len)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_cert_log_c__clg_judge(["clg_judge"])
    n_src_cert_log_c__clg_check(["clg_check"])
    n_src_cert_log_c__clg_policy(["clg_policy"])
    n_src_js_dom_c__enough["js_dom.enough"]
    n_src_cert_log_c__clg_judge --> n_src_cert_log_c__clg_check
    n_src_cert_log_c__clg_judge --> n_src_cert_log_c__clg_policy
    n_src_cert_log_c__clg_policy -.-> n_src_js_dom_c__enough
```

## Functions

<a id="clg_check"></a>

### `clg_check`

`function` | [src/cert_log.c:97](../../src/cert_log.c#L97)

```c
int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now, clg_receipt *out)
```

1 and *out when `sct` is a valid receipt for leaf from a log of the list.

Hostile input.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sct` | `SCT *` |  |  |
| `leaf` | `X509 *` |  |  |
| `issuer` | `X509 *` |  |  |
| `list` | `clg_list *` |  |  |
| `now` | `time_t` |  |  |
| `out` | `clg_receipt *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`clg_check`](#clg_check) (include/cert_log.h:53).

*Called by:* [`clg_judge`](#clg_judge)

---

<a id="clg_policy"></a>

### `clg_policy`

`function` | [src/cert_log.c:146](../../src/cert_log.c#L146)

```c
int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s)
```

Pure policy: 1 when these receipts make a certificate valid for lifetime_s seconds public.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `clg_receipt *` |  |  |
| `n` | `size_t` |  |  |
| `lifetime_s` | `int64_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`clg_policy`](#clg_policy) (include/cert_log.h:57).

*Calls:* [`enough`](src.js_dom.c.md#enough)

*Called by:* [`clg_judge`](#clg_judge)

---

<a id="clg_judge"></a>

### `clg_judge`

`function` | [src/cert_log.c:159](../../src/cert_log.c#L159)

```c
clg_verdict clg_judge(X509 *leaf, X509 *issuer, X509 *root, const STACK_OF(SCT) *scts, ...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `leaf` | `X509 *` |  |  |
| `issuer` | `X509 *` |  |  |
| `root` | `X509 *` |  |  |
| `scts` | `STACK_OF(SCT) *` |  |  |
| `...` |  |  |  |

**Returns:** `clg_verdict`

*Calls:* [`clg_check`](#clg_check), [`clg_policy`](#clg_policy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cert_log.c.md#llvmfuzzertestoneinput)

---

<a id="clg_days_left"></a>

### `clg_days_left`

`function` | [src/cert_log.c:171](../../src/cert_log.c#L171)

```c
int clg_days_left(const clg_list *list, time_t now)
```

Days the list still speaks for, rounded up; 0 once it expired.

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `clg_list *` |  |  |
| `now` | `time_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`clg_days_left`](#clg_days_left) (include/cert_log.h:47).

---

## Macros

<a id="clg_skew_ms"></a>

### `CLG_SKEW_MS`

`macro` | [src/cert_log.c:10](../../src/cert_log.c#L10)

```c
#define CLG_SKEW_MS
```

---

<a id="clg_short_s"></a>

### `CLG_SHORT_S`

`macro` | [src/cert_log.c:11](../../src/cert_log.c#L11)

```c
#define CLG_SHORT_S
```

clocks disagree a little

---

<a id="clg_entry_x509"></a>

### `CLG_ENTRY_X509`

`macro` | [src/cert_log.c:12](../../src/cert_log.c#L12)

```c
#define CLG_ENTRY_X509
```

---

<a id="clg_entry_pre"></a>

### `CLG_ENTRY_PRE`

`macro` | [src/cert_log.c:13](../../src/cert_log.c#L13)

```c
#define CLG_ENTRY_PRE
```

---

<a id="clg_ext_leaf"></a>

### `CLG_EXT_LEAF`

`macro` | [src/cert_log.c:14](../../src/cert_log.c#L14)

```c
#define CLG_EXT_LEAF
```

---

<a id="clg_ext_leaf_len"></a>

### `CLG_EXT_LEAF_LEN`

`macro` | [src/cert_log.c:15](../../src/cert_log.c#L15)

```c
#define CLG_EXT_LEAF_LEN
```

leaf_index: type 0, five bytes

---
