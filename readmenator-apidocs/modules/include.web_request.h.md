# `include/web_request.h`

> Source: [include/web_request.h:1](../../include/web_request.h#L1) | language `h` | coverage 60.0% | [API index](../index.md)

## Contents

- **Structs:** [`wr_request`](#wr_request)
- **Type Aliases:** [`wr_state`](#wr_state)
- **Functions:** [`wr_new`](#wr_new), [`wr_free`](#wr_free), [`wr_set_ext`](#wr_set_ext), [`wr_may_block`](#wr_may_block), [`wr_message`](#wr_message), [`wr_ext_gone`](#wr_ext_gone), [`wr_question`](#wr_question), [`wr_answer_id`](#wr_answer_id), [`url`](#url), [`wr_answer_headers`](#wr_answer_headers), [`wr_type_name`](#wr_type_name)
- **Macros:** [`WR_MAX_EXTS`](#wr_max_exts), [`WR_MAX_LISTENERS`](#wr_max_listeners), [`WR_MAX_URLS`](#wr_max_urls), [`WR_MAX_HEADERS`](#wr_max_headers), [`WR_MAX_URL`](#wr_max_url), [`WR_MAX_REDIRECTS`](#wr_max_redirects)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wr_state
    <<type_alias>> wr_state
    class wr_request
    <<struct>> wr_request
```

## Structs

<a id="wr_request"></a>

### `wr_request`

`struct` | [include/web_request.h:31](../../include/web_request.h#L31)

```c
typedef struct wr_request
```

---

## Type Aliases

<a id="wr_state"></a>

### `wr_state`

`type_alias` | [include/web_request.h:28](../../include/web_request.h#L28)

```c
typedef struct wr_state wr_state;
```

---

## Functions

<a id="wr_new"></a>

### `wr_new`

`function` | [include/web_request.h:47](../../include/web_request.h#L47)

```c
wr_state *wr_new(void);
```

**Returns:** `wr_state *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_free"></a>

### `wr_free`

`function` | [include/web_request.h:48](../../include/web_request.h#L48)

```c
void wr_free(wr_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_set_ext"></a>

### `wr_set_ext`

`function` | [include/web_request.h:52](../../include/web_request.h#L52)

```c
int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len);
```

Declares extension ext from its manifest: webRequest, webRequestBlocking and the host permissions.

Drops what it had. 0, or -1 (bad index, bad JSON, OOM: nothing may listen).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `manifest` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_may_block"></a>

### `wr_may_block`

`function` | [include/web_request.h:55](../../include/web_request.h#L55)

```c
int wr_may_block(const wr_state *s, uint16_t ext);
```

1 when ext may hold requests back (both permissions): its start-up is worth waiting for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |

**Returns:** `int`

---

<a id="wr_message"></a>

### `wr_message`

`function` | [include/web_request.h:59](../../include/web_request.h#L59)

```c
int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len);
```

A message of ext's background.

1 when it was a listener's ("l\t", "u\t"), applied or refused; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_ext_gone"></a>

### `wr_ext_gone`

`function` | [include/web_request.h:62](../../include/web_request.h#L62)

```c
void wr_ext_gone(wr_state *s, uint16_t ext);
```

The background is gone: so are its listeners.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |

---

<a id="wr_question"></a>

### `wr_question`

`function` | [include/web_request.h:66](../../include/web_request.h#L66)

```c
char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking, size_t *len);
```

The message that asks ext about r, "w\t<ask>\t{...}", malloc'd; NULL when none of its listeners wants it (or OOM). *blocking: an answer must be awaited; else ask is sent as 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `ev` | `wr_event` |  |  |
| `r` | `wr_request *` |  |  |
| `ask` | `uint64_t` |  |  |
| `blocking` | `int *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_answer_id"></a>

### `wr_answer_id`

`function` | [include/web_request.h:70](../../include/web_request.h#L70)

```c
int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen);
```

"W\t<ask>\t<json>": 1 with the id and the borrowed JSON; 0 when data is not an answer.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `ask` | `uint64_t *` |  |  |
| `json` | `char **` |  |  |
| `jlen` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="url"></a>

### `url`

`function` | [include/web_request.h:73](../../include/web_request.h#L73)

```c
* goes to url (cap bytes);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bytes` | `cap` |  |  |

**Returns:** `* goes to`

---

<a id="wr_answer_headers"></a>

### `wr_answer_headers`

`function` | [include/web_request.h:80](../../include/web_request.h#L80)

```c
int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap);
```

What an answer's header list ({"headers":[{"name","value"}]}) changes of lines, as a header_ops block: a header it leaves out is removed, a new or different one set.

What ho_allowed refuses, a null value and an ill-formed one stay as they were. 0 (block "" when nothing changes), or -1 when the change does not fit: the request must not go on as if the extension had agreed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `json` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `side` | `ho_side` |  |  |
| `lines` | `char *` |  |  |
| `block` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_type_name"></a>

### `wr_type_name`

`function` `const` | [include/web_request.h:83](../../include/web_request.h#L83)

```c
const char *wr_type_name(int dest);
```

The webRequest.ResourceType of a destination.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dest` | `int` |  |  |

**Returns:** `char *`

---

## Macros

<a id="wr_max_exts"></a>

### `WR_MAX_EXTS`

`macro` | [include/web_request.h:17](../../include/web_request.h#L17)

```c
#define WR_MAX_EXTS
```

---

<a id="wr_max_listeners"></a>

### `WR_MAX_LISTENERS`

`macro` | [include/web_request.h:18](../../include/web_request.h#L18)

```c
#define WR_MAX_LISTENERS
```

---

<a id="wr_max_urls"></a>

### `WR_MAX_URLS`

`macro` | [include/web_request.h:19](../../include/web_request.h#L19)

```c
#define WR_MAX_URLS
```

per extension

---

<a id="wr_max_headers"></a>

### `WR_MAX_HEADERS`

`macro` | [include/web_request.h:20](../../include/web_request.h#L20)

```c
#define WR_MAX_HEADERS
```

match patterns per listener

---

<a id="wr_max_url"></a>

### `WR_MAX_URL`

`macro` | [include/web_request.h:21](../../include/web_request.h#L21)

```c
#define WR_MAX_URL
```

headers of one answer

---

<a id="wr_max_redirects"></a>

### `WR_MAX_REDIRECTS`

`macro` | [include/web_request.h:22](../../include/web_request.h#L22)

```c
#define WR_MAX_REDIRECTS
```

longest URL asked about (data: excluded: never a request)

---
