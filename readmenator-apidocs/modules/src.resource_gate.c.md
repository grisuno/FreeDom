# `src/resource_gate.c`

> Source: [src/resource_gate.c:1](../../src/resource_gate.c#L1) | language `c` | coverage 42.9% | [API index](../index.md)

## Contents

- **Structs:** [`span`](#span)
- **Functions:** [`rsg_admits`](#rsg_admits), [`rsg_coop`](#rsg_coop), [`rsg_coop_keeps`](#rsg_coop_keeps), [`rsg_coop_hop`](#rsg_coop_hop), [`rsg_coop_keeps_via`](#rsg_coop_keeps_via)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_resource_gate_c__rsg_coop_hop(["rsg_coop_hop"])
    n_src_resource_gate_c__rsg_coop(["rsg_coop"])
    n_src_resource_gate_c__rsg_coop_keeps_via(["rsg_coop_keeps_via"])
    n_src_resource_gate_c__rsg_coop_keeps(["rsg_coop_keeps"])
    n_src_js_location_internal_h__header["js_location_internal.header"]
    n_src_resource_gate_c__rsg_coop_hop --> n_src_resource_gate_c__rsg_coop
    n_src_resource_gate_c__rsg_coop_keeps_via --> n_src_resource_gate_c__rsg_coop_keeps
    n_src_resource_gate_c__rsg_coop -.-> n_src_js_location_internal_h__header
```

## Structs

<a id="span"></a>

### `span`

`struct` `const` | [src/resource_gate.c:9](../../src/resource_gate.c#L9)

```c
typedef struct { const char *p; size_t n; } span;
```

---

## Functions

<a id="rsg_admits"></a>

### `rsg_admits`

`function` | [src/resource_gate.c:71](../../src/resource_gate.c#L71)

```c
int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const char *headers)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dest` | `rqm_dest` |  |  |
| `initiator` | `char *` |  |  |
| `url` | `char *` |  |  |
| `ctype` | `char *` |  |  |
| `headers` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_resource_gate.c.md#llvmfuzzertestoneinput), [`gets`](src.freedom.c.md#gets)

---

<a id="rsg_coop"></a>

### `rsg_coop`

`function` | [src/resource_gate.c:75](../../src/resource_gate.c#L75)

```c
rsg_coop_policy rsg_coop(const char *headers)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `headers` | `char *` |  |  |

*Calls:* [`header`](src.js_location_internal.h.md#header)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_resource_gate.c.md#llvmfuzzertestoneinput), [`rsg_coop_hop`](#rsg_coop_hop)

---

<a id="rsg_coop_keeps"></a>

### `rsg_coop_keeps`

`function` | [src/resource_gate.c:88](../../src/resource_gate.c#L88)

```c
int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char *next_origin)
```

1 when a window stays linked to its opener and its popups as its document changes from prev to next (origins as rqm_origin_of writes them, "" = opaque). fresh: prev is the blank document a script just opened the window with.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `rsg_coop_policy` |  |  |
| `prev_origin` | `char *` |  |  |
| `fresh` | `int` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `next_origin` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rsg_coop_keeps`](#rsg_coop_keeps) (include/resource_gate.h:25).

*Called by:* [`rsg_coop_keeps_via`](#rsg_coop_keeps_via)

---

<a id="rsg_coop_hop"></a>

### `rsg_coop_hop`

`function` | [src/resource_gate.c:96](../../src/resource_gate.c#L96)

```c
void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers)
```

Notes a redirect answered by the url from. headers may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `rsg_coop_hops *` |  |  |
| `from` | `char *` |  |  |
| `headers` | `char *` |  |  |

> **Inherited:** Documentation from [`rsg_coop_hop`](#rsg_coop_hop) (include/resource_gate.h:31).

*Calls:* [`rsg_coop`](#rsg_coop)

---

<a id="rsg_coop_keeps_via"></a>

### `rsg_coop_keeps_via`

`function` | [src/resource_gate.c:102](../../src/resource_gate.c#L102)

```c
int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h, rsg_coop_policy next, const char *next_origin)
```

rsg_coop_keeps through the redirects of h: each document in turn must keep the link.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prev` | `rsg_coop_policy` |  |  |
| `prev_origin` | `char *` |  |  |
| `fresh` | `int` |  |  |
| `h` | `rsg_coop_hops *` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `next_origin` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`rsg_coop_keeps_via`](#rsg_coop_keeps_via) (include/resource_gate.h:34).

*Calls:* [`rsg_coop_keeps`](#rsg_coop_keeps)

---
