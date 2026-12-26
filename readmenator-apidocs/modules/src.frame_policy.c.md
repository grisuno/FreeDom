# `src/frame_policy.c`

> Source: [src/frame_policy.c:1](../../src/frame_policy.c#L1) | language `c` | coverage 75.0% | [API index](../index.md)

## Contents

- **Functions:** [`frp_embed_ok`](#frp_embed_ok), [`frp_sandbox`](#frp_sandbox), [`frp_sandbox_csp`](#frp_sandbox_csp)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_frame_policy_c__frp_sandbox_csp(["frp_sandbox_csp"])
    n_src_frame_policy_c__frp_sandbox(["frp_sandbox"])
    n_src_frame_policy_c__frp_embed_ok(["frp_embed_ok"])
    n_include_csp_match_h__cspm_ancestor_ok["csp_match.cspm_ancestor_ok"]
    n_src_csp_match_c__cspm_has_ancestors["csp_match.cspm_has_ancestors"]
    n_src_csp_internal_h__is["csp_internal.is"]
    n_src_csp_internal_h__next_token["csp_internal.next_token"]
    n_src_csp_internal_h__find_directive["csp_internal.find_directive"]
    n_src_csp_internal_h__next_part["csp_internal.next_part"]
    n_src_frame_policy_c__frp_sandbox_csp --> n_src_frame_policy_c__frp_sandbox
    n_src_frame_policy_c__frp_embed_ok -.-> n_include_csp_match_h__cspm_ancestor_ok
    n_src_frame_policy_c__frp_embed_ok -.-> n_src_csp_match_c__cspm_has_ancestors
    n_src_frame_policy_c__frp_sandbox -.-> n_src_csp_internal_h__is
    n_src_frame_policy_c__frp_sandbox -.-> n_src_csp_internal_h__next_token
    n_src_frame_policy_c__frp_sandbox_csp -.-> n_src_csp_internal_h__find_directive
    n_src_frame_policy_c__frp_sandbox_csp -.-> n_src_csp_internal_h__next_part
```

## Functions

<a id="frp_embed_ok"></a>

### `frp_embed_ok`

`function` | [src/frame_policy.c:47](../../src/frame_policy.c#L47)

```c
int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n)
```

hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its policies (cspm_from_headers), NULL = none. self: the document's origin; ancestors[0..n): the origins above it, up to the tab.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hdrs` | `char *` |  |  |
| `csp` | `char *` |  |  |
| `self` | `char *` |  |  |
| `ancestors` | `char *const *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`frp_embed_ok`](#frp_embed_ok) (include/frame_policy.h:22).

*Calls:* [`cspm_ancestor_ok`](include.csp_match.h.md#cspm_ancestor_ok), [`cspm_has_ancestors`](src.csp_match.c.md#cspm_has_ancestors)

---

<a id="frp_sandbox"></a>

### `frp_sandbox`

`function` | [src/frame_policy.c:55](../../src/frame_policy.c#L55)

```c
unsigned frp_sandbox(const char *tokens, size_t n)
```

What a sandbox attribute keeps (FRP_*). tokens NULL = no attribute = FRP_ALL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tokens` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`frp_sandbox`](#frp_sandbox) (include/frame_policy.h:25).

*Calls:* [`is`](src.csp_internal.h.md#is), [`next_token`](src.csp_internal.h.md#next_token)

*Called by:* [`frp_sandbox_csp`](#frp_sandbox_csp)

---

<a id="frp_sandbox_csp"></a>

### `frp_sandbox_csp`

`function` | [src/frame_policy.c:70](../../src/frame_policy.c#L70)

```c
unsigned frp_sandbox_csp(const char *csp)
```

The same for the sandbox directives of a policy list; every one of them restricts.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `csp` | `char *` |  |  |

**Returns:** `unsigned`

> **Inherited:** Documentation from [`frp_sandbox_csp`](#frp_sandbox_csp) (include/frame_policy.h:28).

*Calls:* [`find_directive`](src.csp_internal.h.md#find_directive), [`next_part`](src.csp_internal.h.md#next_part), [`frp_sandbox`](#frp_sandbox)

---
