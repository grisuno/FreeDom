# `src/req_meta.c`

> Source: [src/req_meta.c:1](../../src/req_meta.c#L1) | language `c` | coverage 30.4% | [API index](../index.md)

req_meta -- see include/req_meta.h and spec/req_meta.md.

## Contents

- **Functions:** [`rqm_accept`](#rqm_accept), [`rqm_dest_token`](#rqm_dest_token), [`rqm_mode`](#rqm_mode), [`rqm_priority`](#rqm_priority), [`rqm_dest_line`](#rqm_dest_line), [`rqm_is_navigation`](#rqm_is_navigation), [`rqm_origin_of`](#rqm_origin_of), [`rqm_site_of`](#rqm_site_of), [`rqm_site_token`](#rqm_site_token), [`rqm_referer_policy`](#rqm_referer_policy), [`rqm_referer`](#rqm_referer), [`rqm_rp_parse`](#rqm_rp_parse), [`rqm_rp_meta`](#rqm_rp_meta), [`rqm_rp_from_html`](#rqm_rp_from_html), [`rqm_origin`](#rqm_origin), [`rqm_take_dest`](#rqm_take_dest), [`rqm_set_ask`](#rqm_set_ask), [`rqm_get_ask`](#rqm_get_ask)
- **Macros:** [`ACCEPT_DOC`](#accept_doc), [`ACCEPT_IMAGE`](#accept_image), [`ACCEPT_FONT`](#accept_font), [`ACCEPT_MEDIA`](#accept_media)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_req_meta_c__rqm_site_of(["rqm_site_of"])
    n_src_req_meta_c__rqm_origin_of(["rqm_origin_of"])
    n_src_req_meta_c__rqm_referer_policy(["rqm_referer_policy"])
    n_src_req_meta_c__rqm_referer(["rqm_referer"])
    n_src_req_meta_c__rqm_rp_from_html(["rqm_rp_from_html"])
    n_src_req_meta_c__rqm_rp_meta(["rqm_rp_meta"])
    n_src_req_meta_c__rqm_origin(["rqm_origin"])
    n_src_req_meta_c__rqm_mode(["rqm_mode"])
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_include_request_policy_h__rp_same_site["request_policy.rp_same_site"]
    n_src_req_meta_c__rqm_site_of --> n_src_req_meta_c__rqm_origin_of
    n_src_req_meta_c__rqm_referer_policy --> n_src_req_meta_c__rqm_origin_of
    n_src_req_meta_c__rqm_referer --> n_src_req_meta_c__rqm_referer_policy
    n_src_req_meta_c__rqm_rp_from_html --> n_src_req_meta_c__rqm_rp_meta
    n_src_req_meta_c__rqm_origin --> n_src_req_meta_c__rqm_mode
    n_src_req_meta_c__rqm_origin --> n_src_req_meta_c__rqm_origin_of
    n_src_req_meta_c__rqm_origin --> n_src_req_meta_c__rqm_site_of
    n_src_req_meta_c__rqm_origin_of -.-> n_src_wamr_glue_c__memcpy
    n_src_req_meta_c__rqm_site_of -.-> n_gui_bui_tabs_c__strcmp
    n_src_req_meta_c__rqm_site_of -.-> n_include_request_policy_h__rp_same_site
    n_src_req_meta_c__rqm_referer_policy -.-> n_gui_bui_tabs_c__strcmp
    n_src_req_meta_c__rqm_origin -.-> n_gui_bui_tabs_c__strcmp
    n_src_req_meta_c__rqm_origin -.-> n_src_wamr_glue_c__memcpy
```

## Functions

<a id="rqm_accept"></a>

### `rqm_accept`

`function` `const` | [src/req_meta.c:36](../../src/req_meta.c#L36)

```c
const char *rqm_accept(rqm_dest d)
```

Header values for a destination; never NULL except rqm_priority (NULL = header not sent).

An out-of-range destination answers as RQM_FETCH.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rqm_accept`](#rqm_accept) (include/req_meta.h:22).

---

<a id="rqm_dest_token"></a>

### `rqm_dest_token`

`function` `const` | [src/req_meta.c:37](../../src/req_meta.c#L37)

```c
const char *rqm_dest_token(rqm_dest d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_mode"></a>

### `rqm_mode`

`function` `const` | [src/req_meta.c:38](../../src/req_meta.c#L38)

```c
const char *rqm_mode(rqm_dest d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

*Called by:* [`rqm_origin`](#rqm_origin)

---

<a id="rqm_priority"></a>

### `rqm_priority`

`function` `const` | [src/req_meta.c:39](../../src/req_meta.c#L39)

```c
const char *rqm_priority(rqm_dest d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

---

<a id="rqm_dest_line"></a>

### `rqm_dest_line`

`function` `const` | [src/req_meta.c:40](../../src/req_meta.c#L40)

```c
const char *rqm_dest_line(rqm_dest d)
```

That line for a destination (":image\n").

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rqm_dest_line`](#rqm_dest_line) (include/req_meta.h:70).

---

<a id="rqm_is_navigation"></a>

### `rqm_is_navigation`

`function` | [src/req_meta.c:41](../../src/req_meta.c#L41)

```c
int rqm_is_navigation(rqm_dest d)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rqm_dest` |  |  |

**Returns:** `int`

---

<a id="rqm_origin_of"></a>

### `rqm_origin_of`

`function` | [src/req_meta.c:61](../../src/req_meta.c#L61)

```c
int rqm_origin_of(const char *url, char *out, size_t cap)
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

> **Inherited:** Documentation from [`rqm_origin_of`](#rqm_origin_of) (include/req_meta.h:34).

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`rqm_origin`](#rqm_origin), [`rqm_referer_policy`](#rqm_referer_policy), [`rqm_site_of`](#rqm_site_of)

---

<a id="rqm_site_of"></a>

### `rqm_site_of`

`function` | [src/req_meta.c:86](../../src/req_meta.c#L86)

```c
rqm_site rqm_site_of(const char *initiator, const char *target)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `initiator` | `char *` |  |  |
| `target` | `char *` |  |  |

**Returns:** `rqm_site`

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`rp_same_site`](include.request_policy.h.md#rp_same_site), [`rqm_origin_of`](#rqm_origin_of)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput), [`rqm_origin`](#rqm_origin)

---

<a id="rqm_site_token"></a>

### `rqm_site_token`

`function` `const` | [src/req_meta.c:97](../../src/req_meta.c#L97)

```c
const char *rqm_site_token(rqm_site s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rqm_site` |  |  |

**Returns:** `char *`

---

<a id="rqm_referer_policy"></a>

### `rqm_referer_policy`

`function` | [src/req_meta.c:143](../../src/req_meta.c#L143)

```c
int rqm_referer_policy(const char *initiator, const char *target, int share, rqm_rpolicy p, char *out, size_t cap)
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

> **Inherited:** Documentation from [`rqm_referer_policy`](#rqm_referer_policy) (include/req_meta.h:51).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`rqm_origin_of`](#rqm_origin_of)

*Called by:* [`rqm_referer`](#rqm_referer)

---

<a id="rqm_referer"></a>

### `rqm_referer`

`function` | [src/req_meta.c:170](../../src/req_meta.c#L170)

```c
int rqm_referer(const char *initiator, const char *target, int share, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `initiator` | `char *` |  |  |
| `target` | `char *` |  |  |
| `share` | `int` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`rqm_referer_policy`](#rqm_referer_policy)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_rp_parse"></a>

### `rqm_rp_parse`

`function` | [src/req_meta.c:190](../../src/req_meta.c#L190)

```c
rqm_rpolicy rqm_rp_parse(const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `rqm_rpolicy`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput)

---

<a id="rqm_rp_meta"></a>

### `rqm_rp_meta`

`function` | [src/req_meta.c:204](../../src/req_meta.c#L204)

```c
rqm_rpolicy rqm_rp_meta(const char *s, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `rqm_rpolicy`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput), [`rqm_rp_from_html`](#rqm_rp_from_html)

---

<a id="rqm_rp_from_html"></a>

### `rqm_rp_from_html`

`function` | [src/req_meta.c:251](../../src/req_meta.c#L251)

```c
rqm_rpolicy rqm_rp_from_html(const char *html, size_t n)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `rqm_rpolicy`

*Calls:* [`rqm_rp_meta`](#rqm_rp_meta)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_req_meta.c.md#llvmfuzzertestoneinput), [`set_cache`](gui.bui_load.c.md#set_cache), [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max), [`tab_load_full`](src.tab_parent.c.md#tab_load_full)

---

<a id="rqm_origin"></a>

### `rqm_origin`

`function` | [src/req_meta.c:282](../../src/req_meta.c#L282)

```c
int rqm_origin(const char *initiator, const char *target, rqm_dest d, const char *method, int share, char *out, size_t cap)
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

> **Inherited:** Documentation from [`rqm_origin`](#rqm_origin) (include/req_meta.h:62).

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`rqm_mode`](#rqm_mode), [`rqm_origin_of`](#rqm_origin_of), [`rqm_site_of`](#rqm_site_of), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="rqm_take_dest"></a>

### `rqm_take_dest`

`function` `const` | [src/req_meta.c:302](../../src/req_meta.c#L302)

```c
const char *rqm_take_dest(const char *block, rqm_dest *d)
```

The worker's header block may start with one line ":token" naming the destination.

Stores it (RQM_FETCH when absent, unknown or not the worker's to claim) and returns the rest of the block; NULL in, NULL out.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `block` | `char *` |  |  |
| `d` | `rqm_dest *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`rqm_take_dest`](#rqm_take_dest) (include/req_meta.h:68).

---

<a id="rqm_set_ask"></a>

### `rqm_set_ask`

`function` | [src/req_meta.c:316](../../src/req_meta.c#L316)

```c
rqm_ask rqm_set_ask(rqm_ask a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `rqm_ask` |  |  |

**Returns:** `rqm_ask`

*Called by:* [`WF_DATA_URL_MAX`](src.webfont_load.c.md#wf_data_url_max)

---

<a id="rqm_get_ask"></a>

### `rqm_get_ask`

`function` | [src/req_meta.c:317](../../src/req_meta.c#L317)

```c
rqm_ask rqm_get_ask(void)
```

**Returns:** `rqm_ask`

*Called by:* [`gets`](src.freedom.c.md#gets)

---

## Macros

<a id="accept_doc"></a>

### `ACCEPT_DOC`

`macro` | [src/req_meta.c:9](../../src/req_meta.c#L9)

```c
#define ACCEPT_DOC
```

---

<a id="accept_image"></a>

### `ACCEPT_IMAGE`

`macro` | [src/req_meta.c:10](../../src/req_meta.c#L10)

```c
#define ACCEPT_IMAGE
```

---

<a id="accept_font"></a>

### `ACCEPT_FONT`

`macro` | [src/req_meta.c:11](../../src/req_meta.c#L11)

```c
#define ACCEPT_FONT
```

---

<a id="accept_media"></a>

### `ACCEPT_MEDIA`

`macro` | [src/req_meta.c:12](../../src/req_meta.c#L12)

```c
#define ACCEPT_MEDIA
```

---
