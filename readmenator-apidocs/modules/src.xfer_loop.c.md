# `src/xfer_loop.c`

> Source: [src/xfer_loop.c:1](../../src/xfer_loop.c#L1) | language `c` | coverage 57.1% | [API index](../index.md)

## Contents

- **Structs:** [`xl_job`](#xl_job)
- **Functions:** [`xl_run`](#xl_run)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`XL_MAX_IDLE_CONNS`](#xl_max_idle_conns), [`XL_POLL_MS`](#xl_poll_ms), [`XL_IDLE_POLL_MS`](#xl_idle_poll_ms)

## Structs

<a id="xl_job"></a>

### `xl_job`

`struct` | [src/xfer_loop.c:17](../../src/xfer_loop.c#L17)

```c
typedef struct xl_job
```

A transfer waiting for its result; lives on its caller's stack.

---

## Functions

<a id="xl_run"></a>

### `xl_run`

`function` | [src/xfer_loop.c:96](../../src/xfer_loop.c#L96)

```c
CURLcode xl_run(CURL *h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `CURL *` |  |  |

**Returns:** `CURLcode`

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/xfer_loop.c:4](../../src/xfer_loop.c#L4)

```c
#define _GNU_SOURCE
```

xfer_loop -- see include/xfer_loop.h and spec/xfer_loop.md.

---

<a id="xl_max_idle_conns"></a>

### `XL_MAX_IDLE_CONNS`

`macro` | [src/xfer_loop.c:12](../../src/xfer_loop.c#L12)

```c
#define XL_MAX_IDLE_CONNS
```

---

<a id="xl_poll_ms"></a>

### `XL_POLL_MS`

`macro` | [src/xfer_loop.c:13](../../src/xfer_loop.c#L13)

```c
#define XL_POLL_MS
```

pooled connections kept across requests

---

<a id="xl_idle_poll_ms"></a>

### `XL_IDLE_POLL_MS`

`macro` | [src/xfer_loop.c:14](../../src/xfer_loop.c#L14)

```c
#define XL_IDLE_POLL_MS
```

progress/cancel callbacks run at least this often

---
