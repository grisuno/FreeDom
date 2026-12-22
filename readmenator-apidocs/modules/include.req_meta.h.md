# `include/req_meta.h`

> Source: [include/req_meta.h:1](../../include/req_meta.h#L1) | language `h` | coverage 44.4% | [API index](../index.md)

req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md).

Pure: no I/O, no allocation.

## Contents

- **Structs:** [`rqm_ask`](#rqm_ask)
- **Functions:** [`rqm_accept`](#rqm_accept), [`rqm_dest_token`](#rqm_dest_token), [`rqm_mode`](#rqm_mode), [`rqm_priority`](#rqm_priority), [`rqm_is_navigation`](#rqm_is_navigation), [`rqm_site_token`](#rqm_site_token), [`rqm_origin_of`](#rqm_origin_of), [`is`](#is), [`rqm_referer_policy`](#rqm_referer_policy), [`rqm_origin`](#rqm_origin), [`rqm_take_dest`](#rqm_take_dest), [`rqm_dest_line`](#rqm_dest_line)
- **Macros:** [`RQM_REFERER_MAX`](#rqm_referer_max), [`RQM_ORIGIN_MAX`](#rqm_origin_max), [`RQM_RP_DEFAULT`](#rqm_rp_default), [`RQM_RP_SCAN_MAX`](#rqm_rp_scan_max)

## Structs

<a id="rqm_ask"></a>

### `rqm_ask`

`struct` `const` | [include/req_meta.h:75](../../include/req_meta.h#L75)

```c
typedef struct { rqm_dest dest; const char *initiator; int rpolicy; /* rqm_rpolicy of initiator */ } rqm_ask;
```

Who asks and what for, published by whoever calls a page fetcher and read by the fetcher on the same thread (the fetcher signature is shared by every caller). initiator NULL = the page the fetcher was made for.

The default is { RQM_FETCH, NULL }. Returns the previous value, to restore.

---

## Functions

<a id="rqm_accept"></a>

### `rqm_accept`

`function` `const` | [include/req_meta.h:22](../../include/req_meta.h#L22)

```c
const char *rqm_accept(rqm_dest d);
```

Header values for a destination; never NULL except rqm_priority (NULL = header not sent).

An out-of-range destination answers as RQM_FETCH.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_dest_token"></a>

### `rqm_dest_token`

`function` `const` | [include/req_meta.h:23](../../include/req_meta.h#L23)

```c
const char *rqm_dest_token(rqm_dest d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_mode"></a>

### `rqm_mode`

`function` `const` | [include/req_meta.h:24](../../include/req_meta.h#L24)

```c
const char *rqm_mode(rqm_dest d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_priority"></a>

### `rqm_priority`

`function` `const` | [include/req_meta.h:25](../../include/req_meta.h#L25)

```c
const char *rqm_priority(rqm_dest d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_is_navigation"></a>

### `rqm_is_navigation`

`function` | [include/req_meta.h:26](../../include/req_meta.h#L26)

```c
int rqm_is_navigation(rqm_dest d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `int`

---

<a id="rqm_site_token"></a>

### `rqm_site_token`

`function` `const` | [include/req_meta.h:30](../../include/req_meta.h#L30)

```c
const char *rqm_site_token(rqm_site s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rqm_site` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_origin_of"></a>

### `rqm_origin_of`

`function` | [include/req_meta.h:34](../../include/req_meta.h#L34)

```c
int rqm_origin_of(const char *url, char *out, size_t cap);
```

"scheme://host[:port]" of url, lower case, default port dropped; wss reads as https.

Returns 0, or -1 when url has no such origin (nothing usable is written).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput), [`TAB_EXT_PATH_CAP`](src.tab_child_css.c.md#tab_ext_path_cap), [`wr_question`](src.web_request.c.md#wr_question)

---

<a id="is"></a>

### `is`

`function` | [include/req_meta.h:37](../../include/req_meta.h#L37)

```c
* origin where it is (a trusted page). */ int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page` | `a trusted` |  |  |

**Returns:** `* origin where it`

*Called by:* [`SF_HDR_CANCEL`](include.secure_fetch.h.md#sf_hdr_cancel)

---

<a id="rqm_referer_policy"></a>

### `rqm_referer_policy`

`function` | [include/req_meta.h:51](../../include/req_meta.h#L51)

```c
int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap);
```

rqm_referer under the initiator's policy (8.3), capped by the doctrine: across origins only when share, never from an overlay, never https -> http. rqm_referer == policy DEFAULT.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `initiator` | `char *` |  |  |
| `target` | `char *` |  |  |
| `share` | `int` |  |  |
| `p` | `rqm_rpolicy` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_origin"></a>

### `rqm_origin`

`function` | [include/req_meta.h:62](../../include/req_meta.h#L62)

```c
int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out, size_t cap);
```

Origin header for a request: 1 = written ("null" when it must be sent but may not be told), 0 = none is sent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `initiator` | `char *` |  |  |
| `target` | `char *` |  |  |
| `d` | `rqm_dest` |  |  |
| `method` | `char *` |  |  |
| `share` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_take_dest"></a>

### `rqm_take_dest`

`function` `const` | [include/req_meta.h:68](../../include/req_meta.h#L68)

```c
const char *rqm_take_dest(const char *block, rqm_dest *d);
```

The worker's header block may start with one line ":token" naming the destination.

Stores it (RQM_FETCH when absent, unknown or not the worker's to claim) and returns the rest of the block; NULL in, NULL out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `d` | `rqm_dest *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_dest_line"></a>

### `rqm_dest_line`

`function` `const` | [include/req_meta.h:70](../../include/req_meta.h#L70)

```c
const char *rqm_dest_line(rqm_dest d);
```

That line for a destination (":image\n").

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

## Macros

<a id="rqm_referer_max"></a>

### `RQM_REFERER_MAX`

`macro` | [include/req_meta.h:17](../../include/req_meta.h#L17)

```c
#define RQM_REFERER_MAX
```

---

<a id="rqm_origin_max"></a>

### `RQM_ORIGIN_MAX`

`macro` | [include/req_meta.h:18](../../include/req_meta.h#L18)

```c
#define RQM_ORIGIN_MAX
```

---

<a id="rqm_rp_default"></a>

### `RQM_RP_DEFAULT`

`macro` | [include/req_meta.h:46](../../include/req_meta.h#L46)

```c
#define RQM_RP_DEFAULT
```

---

<a id="rqm_rp_scan_max"></a>

### `RQM_RP_SCAN_MAX`

`macro` | [include/req_meta.h:47](../../include/req_meta.h#L47)

```c
#define RQM_RP_SCAN_MAX
```

---
