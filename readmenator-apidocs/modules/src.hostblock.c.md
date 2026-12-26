# `src/hostblock.c`

> Source: [src/hostblock.c:1](../../src/hostblock.c#L1) | language `c` | coverage 50.0% | [API index](../index.md)

## Contents

- **Structs:** [`hb_table`](#hb_table), [`hb_set`](#hb_set)
- **Functions:** [`hb_new`](#hb_new), [`hb_free`](#hb_free), [`hb_load`](#hb_load), [`hb_is_google`](#hb_is_google), [`hb_refuse_google`](#hb_refuse_google), [`hb_check`](#hb_check), [`hb_check_subresource`](#hb_check_subresource), [`hb_is_allowlisted`](#hb_is_allowlisted), [`hb_each`](#hb_each), [`hb_lists`](#hb_lists), [`hb_count`](#hb_count)
- **Macros:** [`HB_MAX_HOST`](#hb_max_host), [`HB_INIT_CAP`](#hb_init_cap)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hb_table
    <<struct>> hb_table
    class hb_set
    <<struct>> hb_set
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_hostblock_c__hb_check_subresource(["hb_check_subresource"])
    n_src_hostblock_c__hb_check(["hb_check"])
    n_src_hostblock_c__hb_count(["hb_count"])
    n_src_hostblock_c__hb_each(["hb_each"])
    n_src_csp_internal_h__lower["csp_internal.lower"]
    n_src_hostblock_c__hb_is_allowlisted(["hb_is_allowlisted"])
    n_src_hostblock_c__hb_check_subresource --> n_src_hostblock_c__hb_check
    n_src_hostblock_c__hb_count --> n_src_hostblock_c__hb_each
    n_src_hostblock_c__hb_check -.-> n_src_csp_internal_h__lower
    n_src_hostblock_c__hb_is_allowlisted -.-> n_src_csp_internal_h__lower
```

## Structs

<a id="hb_table"></a>

### `hb_table`

`struct` | [src/hostblock.c:24](../../src/hostblock.c#L24)

```c
typedef struct hb_table
```

---

<a id="hb_set"></a>

### `hb_set`

`struct` | [src/hostblock.c:30](../../src/hostblock.c#L30)

```c
struct hb_set
```

---

## Functions

<a id="hb_new"></a>

### `hb_new`

`function` | [src/hostblock.c:151](../../src/hostblock.c#L151)

```c
hb_set *hb_new(void)
```

Allocates an empty set.

Returns NULL on OOM.

**Returns:** `hb_set *`

> **Inherited:** Documentation from [`hb_new`](#hb_new) (include/hostblock.h:49).

---

<a id="hb_free"></a>

### `hb_free`

`function` | [src/hostblock.c:156](../../src/hostblock.c#L156)

```c
void hb_free(hb_set *s)
```

Frees a set and every domain it owns.

Idempotent and safe on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |

> **Inherited:** Documentation from [`hb_free`](#hb_free) (include/hostblock.h:52).

---

<a id="hb_load"></a>

### `hb_load`

`function` | [src/hostblock.c:165](../../src/hostblock.c#L165)

```c
hb_status hb_load(hb_set *s, const char *text, hb_list list)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `text` | `char *` |  |  |
| `list` | `hb_list` |  |  |

**Returns:** `hb_status`

---

<a id="hb_is_google"></a>

### `hb_is_google`

`function` | [src/hostblock.c:230](../../src/hostblock.c#L230)

```c
int hb_is_google(const char *host)
```

1 when host belongs to Google: google.<any country>, .google, or one of its service domains.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`hb_is_google`](#hb_is_google) (include/hostblock.h:89).

---

<a id="hb_refuse_google"></a>

### `hb_refuse_google`

`function` | [src/hostblock.c:242](../../src/hostblock.c#L242)

```c
void hb_refuse_google(hb_set *s, int on)
```

The veto on Google (spec/hostblock.md "Veto"): with on != 0 every host Google serves from is HB_BLOCK and never allowlisted, for a trusted page's subresources too -- no list can take it back.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `on` | `int` |  |  |

> **Inherited:** Documentation from [`hb_refuse_google`](#hb_refuse_google) (include/hostblock.h:86).

---

<a id="hb_check"></a>

### `hb_check`

`function` | [src/hostblock.c:250](../../src/hostblock.c#L250)

```c
hb_decision hb_check(const hb_set *s, const char *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `hb_decision`

*Calls:* [`lower`](src.csp_internal.h.md#lower)

*Called by:* [`net_host_refused`](gui.bui_load.c.md#net_host_refused), [`prepare_fetch`](gui.bui_load.c.md#prepare_fetch), [`hb_check_subresource`](#hb_check_subresource)

---

<a id="hb_check_subresource"></a>

### `hb_check_subresource`

`function` | [src/hostblock.c:276](../../src/hostblock.c#L276)

```c
hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `host` | `char *` |  |  |
| `page_trusted` | `int` |  |  |

**Returns:** `hb_decision`

*Calls:* [`hb_check`](#hb_check)

*Called by:* [`EXT_INITIATOR`](gui.bui_load.c.md#ext_initiator), [`net_host_refused`](gui.bui_load.c.md#net_host_refused), [`ws_apply_ops`](gui.bui_nav.c.md#ws_apply_ops), [`gets`](src.freedom.c.md#gets)

---

<a id="hb_is_allowlisted"></a>

### `hb_is_allowlisted`

`function` | [src/hostblock.c:281](../../src/hostblock.c#L281)

```c
int hb_is_allowlisted(const hb_set *s, const char *host)
```

1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.

Distinct from hb_check: this reports an EXPLICIT allowlist entry, not the "allowed because nothing blocks it" default. The orchestrator uses it as the user's sovereign per-host override -- e.g. to navigate a site below Freedom's TLS standard. s/host NULL, empty, or longer than 253 chars => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`hb_is_allowlisted`](#hb_is_allowlisted) (include/hostblock.h:76).

*Calls:* [`lower`](src.csp_internal.h.md#lower)

---

<a id="hb_each"></a>

### `hb_each`

`function` | [src/hostblock.c:301](../../src/hostblock.c#L301)

```c
void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `list` | `hb_list` |  |  |
| `fn` | `hb_visit` |  |  |
| `ctx` | `void *` |  |  |

*Called by:* [`hb_count`](#hb_count)

---

<a id="hb_lists"></a>

### `hb_lists`

`function` | [src/hostblock.c:309](../../src/hostblock.c#L309)

```c
int hb_lists(const hb_set *s, hb_list list, const char *host)
```

1 when the list holds exactly this domain (no suffix walk).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `list` | `hb_list` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`hb_lists`](#hb_lists) (include/hostblock.h:100).

---

<a id="hb_count"></a>

### `hb_count`

`function` | [src/hostblock.c:322](../../src/hostblock.c#L322)

```c
size_t hb_count(const hb_set *s, hb_list list)
```

Number of unique domains on the given list (for tests/diagnostics).

0 if s is NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `hb_set *` |  |  |
| `list` | `hb_list` |  |  |

**Returns:** `size_t`

> **Inherited:** Documentation from [`hb_count`](#hb_count) (include/hostblock.h:93).

*Calls:* [`hb_each`](#hb_each)

---

## Macros

<a id="hb_max_host"></a>

### `HB_MAX_HOST`

`macro` | [src/hostblock.c:19](../../src/hostblock.c#L19)

```c
#define HB_MAX_HOST
```

---

<a id="hb_init_cap"></a>

### `HB_INIT_CAP`

`macro` | [src/hostblock.c:20](../../src/hostblock.c#L20)

```c
#define HB_INIT_CAP
```

longest domain we store or query

---
