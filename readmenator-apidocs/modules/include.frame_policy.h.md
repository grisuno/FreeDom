# `include/frame_policy.h`

> Source: [include/frame_policy.h:1](../../include/frame_policy.h#L1) | language `h` | coverage 75.0% | [API index](../index.md)

## Contents

- **Functions:** [`frp_embed_ok`](#frp_embed_ok), [`frp_sandbox`](#frp_sandbox), [`frp_sandbox_csp`](#frp_sandbox_csp)

## Functions

<a id="frp_embed_ok"></a>

### `frp_embed_ok`

`function` | [include/frame_policy.h:22](../../include/frame_policy.h#L22)

```c
int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n);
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

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_frame_policy.c.md#llvmfuzzertestoneinput)

---

<a id="frp_sandbox"></a>

### `frp_sandbox`

`function` | [include/frame_policy.h:25](../../include/frame_policy.h#L25)

```c
unsigned frp_sandbox(const char *tokens, size_t n);
```

What a sandbox attribute keeps (FRP_*). tokens NULL = no attribute = FRP_ALL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tokens` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `unsigned`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_frame_policy.c.md#llvmfuzzertestoneinput)

---

<a id="frp_sandbox_csp"></a>

### `frp_sandbox_csp`

`function` | [include/frame_policy.h:28](../../include/frame_policy.h#L28)

```c
unsigned frp_sandbox_csp(const char *csp);
```

The same for the sandbox directives of a policy list; every one of them restricts.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `csp` | `char *` |  |  |

**Returns:** `unsigned`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_frame_policy.c.md#llvmfuzzertestoneinput)

---
