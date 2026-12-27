# `include/csp_request.h`

> Source: [include/csp_request.h:1](../../include/csp_request.h#L1) | language `h` | coverage 100.0% | [API index](../index.md)

csp_request (cspr_) -- whether the policies of the document that asks admit a request (spec/csp.md).

Pure.

## Contents

- **Functions:** [`cspr_kind`](#cspr_kind), [`cspr_admits`](#cspr_admits)

## Functions

<a id="cspr_kind"></a>

### `cspr_kind`

`function` | [include/csp_request.h:12](../../include/csp_request.h#L12)

```c
int cspr_kind(rqm_dest d);
```

The directive that rules a destination, or -1: none does (a document of the tab itself).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `int`

---

<a id="cspr_admits"></a>

### `cspr_admits`

`function` | [include/csp_request.h:15](../../include/csp_request.h#L15)

```c
int cspr_admits(const rqm_ask *a, const char *url, int redirected);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput), [`gets`](src.freedom.c.md#gets)

---
