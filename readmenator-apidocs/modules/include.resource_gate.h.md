# `include/resource_gate.h`

> Source: [include/resource_gate.h:1](../../include/resource_gate.h#L1) | language `h` | coverage 83.3% | [API index](../index.md)

resource_gate (rsg_) -- X-Content-Type-Options and the Cross-Origin-*-Policy headers (spec/resource_gate.md).

Pure.

## Contents

- **Structs:** [`rsg_coop_hops`](#rsg_coop_hops)
- **Functions:** [`headers`](#headers), [`rsg_coop_keeps`](#rsg_coop_keeps), [`rsg_coop_hop`](#rsg_coop_hop), [`rsg_coop_keeps_via`](#rsg_coop_keeps_via)

## Structs

<a id="rsg_coop_hops"></a>

### `rsg_coop_hops`

`struct` | [include/resource_gate.h:28](../../include/resource_gate.h#L28)

```c
typedef struct { rsg_coop_policy via; char origin[RQM_ORIGIN_MAX]; } rsg_coop_hops;
```

The first redirect on the way to a document that carried a policy; via NONE = none did.

---

## Functions

<a id="headers"></a>

### `headers`

`function` | [include/resource_gate.h:13](../../include/resource_gate.h#L13)

```c
* ctype and headers ("Name: value" lines) may be NULL. */ int rsg_admits(rqm_dest dest, const char *initiator, const char *url, const char *ctype, const char *headers);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `lines` | `"Name: value"` |  |  |

**Returns:** `* ctype and`

---

<a id="rsg_coop_keeps"></a>

### `rsg_coop_keeps`

`function` | [include/resource_gate.h:25](../../include/resource_gate.h#L25)

```c
int rsg_coop_keeps(rsg_coop_policy prev, const char *prev_origin, int fresh, rsg_coop_policy next, const char *next_origin);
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

---

<a id="rsg_coop_hop"></a>

### `rsg_coop_hop`

`function` | [include/resource_gate.h:31](../../include/resource_gate.h#L31)

```c
void rsg_coop_hop(rsg_coop_hops *h, const char *from, const char *headers);
```

Notes a redirect answered by the url from. headers may be NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `h` | `rsg_coop_hops *` |  |  |
| `from` | `char *` |  |  |
| `headers` | `char *` |  |  |

---

<a id="rsg_coop_keeps_via"></a>

### `rsg_coop_keeps_via`

`function` | [include/resource_gate.h:34](../../include/resource_gate.h#L34)

```c
int rsg_coop_keeps_via(rsg_coop_policy prev, const char *prev_origin, int fresh, const rsg_coop_hops *h, rsg_coop_policy next, const char *next_origin);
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

---
