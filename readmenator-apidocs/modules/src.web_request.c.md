# `src/web_request.c`

> Source: [src/web_request.c:1](../../src/web_request.c#L1) | language `c` | coverage 40.0% | [API index](../index.md)

## Contents

- **Structs:** [`wr_list`](#wr_list), [`wr_listener`](#wr_listener), [`wr_ext`](#wr_ext), [`wr_filter`](#wr_filter), [`wr_state`](#wr_state), [`out`](#out), [`hdr`](#hdr)
- **Type Aliases:** [`id`](#id), [`perm_block`](#perm_block), [`id`](#id)
- **Functions:** [`wr_type_name`](#wr_type_name), [`wr_new`](#wr_new), [`wr_ext_gone`](#wr_ext_gone), [`wr_free`](#wr_free), [`wr_set_ext`](#wr_set_ext), [`wr_may_block`](#wr_may_block), [`wr_message`](#wr_message), [`wr_filter_take`](#wr_filter_take), [`wr_filter_piece`](#wr_filter_piece), [`wr_question`](#wr_question), [`wr_answer_id`](#wr_answer_id), [`wr_answer`](#wr_answer), [`wr_answer_headers`](#wr_answer_headers)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wr_list
    <<struct>> wr_list
    class id
    <<type_alias>> id
    class wr_listener
    <<struct>> wr_listener
    class perm_block
    <<type_alias>> perm_block
    class wr_ext
    <<struct>> wr_ext
    class id
    <<type_alias>> id
    class wr_filter
    <<struct>> wr_filter
    class wr_state
    <<struct>> wr_state
    class out
    <<struct>> out
    class hdr
    <<struct>> hdr
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_web_request_c__wr_question(["wr_question"])
    n_src_web_request_c__wr_type_name(["wr_type_name"])
    n_src_web_request_c__wr_set_ext(["wr_set_ext"])
    n_include_json_lite_h__jsl_first["json_lite.jsl_first"]
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_next["json_lite.jsl_next"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_include_json_lite_h__jsl_root["json_lite.jsl_root"]
    n_include_json_lite_h__jsl_str["json_lite.jsl_str"]
    n_src_json_lite_c__jsl_type_of["json_lite.jsl_type_of"]
    n_include_req_meta_h__rqm_origin_of["req_meta.rqm_origin_of"]
    n_include_request_policy_h__rp_same_site["request_policy.rp_same_site"]
    n_src_js_debug_c__puts__155["js_debug.puts_"]
    n_src_shims_font_face_js__FontFaceSet_has["font_face.FontFaceSet.has"]
    n_src_web_request_c__wr_answer(["wr_answer"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_web_request_c__wr_answer_headers(["wr_answer_headers"])
    n_include_json_lite_h__jsl_len["json_lite.jsl_len"]
    n_src_web_request_c__wr_question --> n_src_web_request_c__wr_type_name
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_first
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_free
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_get
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_next
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_parse
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_root
    n_src_web_request_c__wr_set_ext -.-> n_include_json_lite_h__jsl_str
    n_src_web_request_c__wr_set_ext -.-> n_src_json_lite_c__jsl_type_of
    n_src_web_request_c__wr_question -.-> n_include_req_meta_h__rqm_origin_of
    n_src_web_request_c__wr_question -.-> n_include_request_policy_h__rp_same_site
    n_src_web_request_c__wr_question -.-> n_src_js_debug_c__puts__155
    n_src_web_request_c__wr_question -.-> n_src_shims_font_face_js__FontFaceSet_has
    n_src_web_request_c__wr_answer -.-> n_include_json_lite_h__jsl_free
    n_src_web_request_c__wr_answer -.-> n_include_json_lite_h__jsl_get
    n_src_web_request_c__wr_answer -.-> n_include_json_lite_h__jsl_parse
    n_src_web_request_c__wr_answer -.-> n_include_json_lite_h__jsl_root
    n_src_web_request_c__wr_answer -.-> n_include_json_lite_h__jsl_str
    n_src_web_request_c__wr_answer -.-> n_src_json_lite_c__jsl_type_of
    n_src_web_request_c__wr_answer -.-> n_src_wamr_glue_c__memcpy
    n_src_web_request_c__wr_answer_headers -.-> n_include_json_lite_h__jsl_first
    n_src_web_request_c__wr_answer_headers -.-> n_include_json_lite_h__jsl_free
    n_src_web_request_c__wr_answer_headers -.-> n_include_json_lite_h__jsl_get
    n_src_web_request_c__wr_answer_headers -.-> n_include_json_lite_h__jsl_len
```

## Structs

<a id="wr_list"></a>

### `wr_list`

`struct` | [src/web_request.c:22](../../src/web_request.c#L22)

```c
typedef struct wr_list { char **v; size_t n; } wr_list;
```

---

<a id="wr_listener"></a>

### `wr_listener`

`struct` | [src/web_request.c:24](../../src/web_request.c#L24)

```c
typedef struct wr_listener
```

---

<a id="wr_ext"></a>

### `wr_ext`

`struct` | [src/web_request.c:33](../../src/web_request.c#L33)

```c
typedef struct wr_ext
```

---

<a id="wr_filter"></a>

### `wr_filter`

`struct` | [src/web_request.c:40](../../src/web_request.c#L40)

```c
typedef struct wr_filter { uint64_t id; uint16_t ext; } wr_filter;
```

---

<a id="wr_state"></a>

### `wr_state`

`struct` | [src/web_request.c:42](../../src/web_request.c#L42)

```c
struct wr_state
```

---

<a id="out"></a>

### `out`

`struct` | [src/web_request.c:277](../../src/web_request.c#L277)

```c
typedef struct out { char *p; size_t n, cap; int bad; } out;
```

---

<a id="hdr"></a>

### `hdr`

`struct` `const` | [src/web_request.c:453](../../src/web_request.c#L453)

```c
typedef struct hdr { const char *n, *v; size_t nl, vl; } hdr; /* v NULL: leave this name alone */
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/web_request.c:23](../../src/web_request.c#L23)

```c
typedef struct wr_listener { uint64_t id;
```

---

<a id="perm_block"></a>

### `perm_block`

`type_alias` | [src/web_request.c:32](../../src/web_request.c#L32)

```c
typedef struct wr_ext { int perm, perm_block;
```

---

<a id="id"></a>

### `id`

`type_alias` | [src/web_request.c:39](../../src/web_request.c#L39)

```c
typedef struct wr_filter { uint64_t id;
```

---

## Functions

<a id="wr_type_name"></a>

### `wr_type_name`

`function` `const` | [src/web_request.c:48](../../src/web_request.c#L48)

```c
const char *wr_type_name(int dest)
```

The webRequest.ResourceType of a destination.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dest` | `int` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`wr_type_name`](#wr_type_name) (include/web_request.h:91).

*Called by:* [`wr_question`](#wr_question)

---

<a id="wr_new"></a>

### `wr_new`

`function` | [src/web_request.c:103](../../src/web_request.c#L103)

```c
wr_state *wr_new(void)
```

**Returns:** `wr_state *`

---

<a id="wr_ext_gone"></a>

### `wr_ext_gone`

`function` | [src/web_request.c:105](../../src/web_request.c#L105)

```c
void wr_ext_gone(wr_state *s, uint16_t ext)
```

The background is gone: so are its listeners.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |

> **Inherited:** Documentation from [`wr_ext_gone`](#wr_ext_gone) (include/web_request.h:63).

---

<a id="wr_free"></a>

### `wr_free`

`function` | [src/web_request.c:119](../../src/web_request.c#L119)

```c
void wr_free(wr_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |

---

<a id="wr_set_ext"></a>

### `wr_set_ext`

`function` | [src/web_request.c:125](../../src/web_request.c#L125)

```c
int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)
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

> **Inherited:** Documentation from [`wr_set_ext`](#wr_set_ext) (include/web_request.h:53).

*Calls:* [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

<a id="wr_may_block"></a>

### `wr_may_block`

`function` | [src/web_request.c:150](../../src/web_request.c#L150)

```c
int wr_may_block(const wr_state *s, uint16_t ext)
```

1 when ext may hold requests back (both permissions): its start-up is worth waiting for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wr_may_block`](#wr_may_block) (include/web_request.h:56).

---

<a id="wr_message"></a>

### `wr_message`

`function` | [src/web_request.c:225](../../src/web_request.c#L225)

```c
int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)
```

A message of ext's background.

1 when it was a listener's or a filter's ("l\t", "u\t", "F\t"), applied or refused; 0 otherwise.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wr_message`](#wr_message) (include/web_request.h:60).

---

<a id="wr_filter_take"></a>

### `wr_filter_take`

`function` | [src/web_request.c:263](../../src/web_request.c#L263)

```c
int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wr_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `r` | `wr_request *` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput), [`xh_web_request`](src.ext_host.c.md#xh_web_request)

---

<a id="wr_filter_piece"></a>

### `wr_filter_piece`

`function` | [src/web_request.c:268](../../src/web_request.c#L268)

```c
int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, size_t *blen)
```

"G\t<n>\t<last><base64>": 1 with the id, whether it is the last piece and the borrowed base64.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `ask` | `uint64_t *` |  |  |
| `last` | `int *` |  |  |
| `b64` | `char **` |  |  |
| `blen` | `size_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wr_filter_piece`](#wr_filter_piece) (include/web_request.h:88).

---

<a id="wr_question"></a>

### `wr_question`

`function` | [src/web_request.c:351](../../src/web_request.c#L351)

```c
char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask, int *blocking, size_t *len)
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

> **Inherited:** Documentation from [`wr_question`](#wr_question) (include/web_request.h:67).

*Calls:* [`rqm_origin_of`](include.req_meta.h.md#rqm_origin_of), [`rp_same_site`](include.request_policy.h.md#rp_same_site), [`puts_`](src.js_debug.c.md#puts_), [`FontFaceSet.has`](src.shims.font_face.js.md#fontfaceset-has), [`wr_type_name`](#wr_type_name)

---

<a id="wr_answer_id"></a>

### `wr_answer_id`

`function` | [src/web_request.c:413](../../src/web_request.c#L413)

```c
int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)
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

> **Inherited:** Documentation from [`wr_answer_id`](#wr_answer_id) (include/web_request.h:71).

---

<a id="wr_answer"></a>

### `wr_answer`

`function` | [src/web_request.c:423](../../src/web_request.c#L423)

```c
wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `json` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `url` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `wr_verdict`

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_request.c.md#llvmfuzzertestoneinput)

---

<a id="wr_answer_headers"></a>

### `wr_answer_headers`

`function` | [src/web_request.c:501](../../src/web_request.c#L501)

```c
int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block, size_t cap)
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

> **Inherited:** Documentation from [`wr_answer_headers`](#wr_answer_headers) (include/web_request.h:81).

*Calls:* [`jsl_first`](include.json_lite.h.md#jsl_first), [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_len`](include.json_lite.h.md#jsl_len), [`jsl_next`](include.json_lite.h.md#jsl_next), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/web_request.c:4](../../src/web_request.c#L4)

```c
#define _GNU_SOURCE
```

web_request -- see include/web_request.h and spec/web_request.md.

---
