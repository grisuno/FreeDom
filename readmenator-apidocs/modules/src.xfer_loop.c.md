# `src/xfer_loop.c`

> Source: [src/xfer_loop.c:1](../../src/xfer_loop.c#L1) | language `c` | coverage 70.0% | [API index](../index.md)

## Contents

- **Structs:** [`xl_job`](#xl_job), [`xl_site`](#xl_site)
- **Functions:** [`xl_run`](#xl_run)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`XL_MAX_IDLE_CONNS`](#xl_max_idle_conns), [`XL_IDLE_SITES`](#xl_idle_sites), [`XL_IDLE_MS`](#xl_idle_ms), [`XL_POLL_MS`](#xl_poll_ms), [`XL_IDLE_POLL_MS`](#xl_idle_poll_ms)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class xl_job
    <<struct>> xl_job
    class xl_site
    <<struct>> xl_site
```

## Structs

<a id="xl_job"></a>

### `xl_job`

`struct` | [src/xfer_loop.c:26](../../src/xfer_loop.c#L26)

```c
typedef struct xl_job
```

A transfer waiting for its result; lives on its caller's stack.

---

<a id="xl_site"></a>

### `xl_site`

`struct` | [src/xfer_loop.c:41](../../src/xfer_loop.c#L41)

```c
typedef struct xl_site
```

The connections of one site.

The list is the network thread's.

---

## Functions

<a id="xl_run"></a>

### `xl_run`

`function` | [src/xfer_loop.c:208](../../src/xfer_loop.c#L208)

```c
CURLcode xl_run(CURL *h, const char *site)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `CURL *` |  |  |
| `site` | `char *` |  |  |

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

`macro` | [src/xfer_loop.c:19](../../src/xfer_loop.c#L19)

```c
#define XL_MAX_IDLE_CONNS
```

---

<a id="xl_idle_sites"></a>

### `XL_IDLE_SITES`

`macro` | [src/xfer_loop.c:20](../../src/xfer_loop.c#L20)

```c
#define XL_IDLE_SITES
```

connections one site keeps across requests

---

<a id="xl_idle_ms"></a>

### `XL_IDLE_MS`

`macro` | [src/xfer_loop.c:21](../../src/xfer_loop.c#L21)

```c
#define XL_IDLE_MS
```

sites with no request running that keep their connections

---

<a id="xl_poll_ms"></a>

### `XL_POLL_MS`

`macro` | [src/xfer_loop.c:22](../../src/xfer_loop.c#L22)

```c
#define XL_POLL_MS
```

and for how long

---

<a id="xl_idle_poll_ms"></a>

### `XL_IDLE_POLL_MS`

`macro` | [src/xfer_loop.c:23](../../src/xfer_loop.c#L23)

```c
#define XL_IDLE_POLL_MS
```

progress/cancel callbacks run at least this often

---
