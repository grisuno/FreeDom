# `include/cert_log.h`

> Source: [include/cert_log.h:1](../../include/cert_log.h#L1) | language `h` | coverage 45.5% | [API index](../index.md)

## Contents

- **Structs:** [`clg_log`](#clg_log), [`clg_list`](#clg_list), [`clg_receipt`](#clg_receipt)
- **Functions:** [`clg_days_left`](#clg_days_left), [`clg_known`](#clg_known), [`clg_check`](#clg_check), [`clg_policy`](#clg_policy)
- **Macros:** [`CLG_ID_LEN`](#clg_id_len), [`CLG_MAX_RECEIPTS`](#clg_max_receipts), [`CLG_WARN_DAYS`](#clg_warn_days)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class clg_log
    <<struct>> clg_log
    class clg_list
    <<struct>> clg_list
    class clg_receipt
    <<struct>> clg_receipt
```

## Structs

<a id="clg_log"></a>

### `clg_log`

`struct` | [include/cert_log.h:19](../../include/cert_log.h#L19)

```c
typedef struct clg_log
```

---

<a id="clg_list"></a>

### `clg_list`

`struct` | [include/cert_log.h:29](../../include/cert_log.h#L29)

```c
typedef struct clg_list
```

---

<a id="clg_receipt"></a>

### `clg_receipt`

`struct` | [include/cert_log.h:36](../../include/cert_log.h#L36)

```c
typedef struct clg_receipt
```

One receipt whose signature holds.

---

## Functions

<a id="clg_days_left"></a>

### `clg_days_left`

`function` | [include/cert_log.h:47](../../include/cert_log.h#L47)

```c
int clg_days_left(const clg_list *list, time_t now);
```

Days the list still speaks for, rounded up; 0 once it expired.

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `clg_list *` |  |  |
| `now` | `time_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`logs_note`](gui.bui_settings.c.md#logs_note)

---

<a id="clg_known"></a>

### `clg_known`

`function` `const` | [include/cert_log.h:50](../../include/cert_log.h#L50)

```c
const clg_list *clg_known(void);
```

The compiled list (generated: src/cert_log_known.c).

Never NULL.

**Returns:** `clg_list *`

*Called by:* [`LLVMFuzzerCustomMutator`](fuzz.fuzz_cert_log.c.md#llvmfuzzercustommutator), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cert_log.c.md#llvmfuzzertestoneinput), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`logs_note`](gui.bui_settings.c.md#logs_note)

---

<a id="clg_check"></a>

### `clg_check`

`function` | [include/cert_log.h:53](../../include/cert_log.h#L53)

```c
int clg_check(const SCT *sct, X509 *leaf, X509 *issuer, const clg_list *list, time_t now, clg_receipt *out);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_cert_log.c.md#llvmfuzzertestoneinput)

---

<a id="clg_policy"></a>

### `clg_policy`

`function` | [include/cert_log.h:57](../../include/cert_log.h#L57)

```c
int clg_policy(const clg_receipt *r, size_t n, int64_t lifetime_s);
```

Pure policy: 1 when these receipts make a certificate valid for lifetime_s seconds public.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` | `clg_receipt *` |  |  |
| `n` | `size_t` |  |  |
| `lifetime_s` | `int64_t` |  |  |

**Returns:** `int`

---

## Macros

<a id="clg_id_len"></a>

### `CLG_ID_LEN`

`macro` | [include/cert_log.h:16](../../include/cert_log.h#L16)

```c
#define CLG_ID_LEN
```

---

<a id="clg_max_receipts"></a>

### `CLG_MAX_RECEIPTS`

`macro` | [include/cert_log.h:17](../../include/cert_log.h#L17)

```c
#define CLG_MAX_RECEIPTS
```

---

<a id="clg_warn_days"></a>

### `CLG_WARN_DAYS`

`macro` | [include/cert_log.h:44](../../include/cert_log.h#L44)

```c
#define CLG_WARN_DAYS
```

---
