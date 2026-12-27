# `src/csp_request.c`

> Source: [src/csp_request.c:1](../../src/csp_request.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

csp_request -- see include/csp_request.h and spec/csp.md.

## Contents

- **Functions:** [`cspr_kind`](#cspr_kind), [`cspr_admits`](#cspr_admits)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_csp_request_c__cspr_admits(["cspr_admits"])
    n_src_csp_request_c__cspr_kind(["cspr_kind"])
    n_src_csp_request_c__cspr_admits --> n_src_csp_request_c__cspr_kind
```

## Functions

<a id="cspr_kind"></a>

### `cspr_kind`

`function` | [src/csp_request.c:4](../../src/csp_request.c#L4)

```c
int cspr_kind(rqm_dest d)
```

The directive that rules a destination, or -1: none does (a document of the tab itself).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspr_kind`](#cspr_kind) (include/csp_request.h:12).

*Called by:* [`cspr_admits`](#cspr_admits)

---

<a id="cspr_admits"></a>

### `cspr_admits`

`function` | [src/csp_request.c:19](../../src/csp_request.c#L19)

```c
int cspr_admits(const rqm_ask *a, const char *url, int redirected)
```

a->csp admits url. redirected: url is where a redirect leads.

1 when the asker has no policy.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `rqm_ask *` |  |  |
| `url` | `char *` |  |  |
| `redirected` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`cspr_admits`](#cspr_admits) (include/csp_request.h:15).

*Calls:* [`cspr_kind`](#cspr_kind)

---
