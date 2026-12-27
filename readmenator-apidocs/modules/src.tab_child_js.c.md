# `src/tab_child_js.c`

> Source: [src/tab_child_js.c:1](../../src/tab_child_js.c#L1) | language `c` | coverage 31.8% | [API index](../index.md)

## Contents

- **Structs:** [`inject_msg`](#inject_msg)
- **Type Aliases:** [`id`](#id)
- **Functions:** [`tab_url_resolve`](#tab_url_resolve), [`URL`](#url), [`write_history`](#write_history), [`write_scroll`](#write_scroll), [`child_ext_decode`](#child_ext_decode), [`child_ext_run`](#child_ext_run), [`child_ext_inject`](#child_ext_inject), [`child_handle_load`](#child_handle_load), [`does`](#does), [`libraries`](#libraries), [`buffer`](#buffer), [`WHERE`](#where), [`content`](#content), [`page`](#page), [`once`](#once), [`swap`](#swap), [`tab_write_full`](#tab_write_full)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`EXT_USER_KEY`](#ext_user_key)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class id
    <<type_alias>> id
    class inject_msg
    <<struct>> inject_msg
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_js_c__write_history(["write_history"])
    n_src_tab_child_js_c__tab_write_full(["tab_write_full"])
    n_src_tab_child_js_c__write_scroll(["write_scroll"])
    n_src_tab_child_js_c__child_handle_load(["child_handle_load"])
    n_src_tab_child_js_c__child_ext_decode(["child_ext_decode"])
    n_src_tab_child_js_c__child_ext_run(["child_ext_run"])
    n_src_tab_child_js_c__tab_url_resolve(["tab_url_resolve"])
    n_src_url_c__url_is_file["url.url_is_file"]
    n_src_url_c__url_resolve_extension["url.url_resolve_extension"]
    n_src_url_c__url_resolve_file["url.url_resolve_file"]
    n_src_url_c__url_resolve_https["url.url_resolve_https"]
    n_src_js_events_c__jd_focus_node["js_events.jd_focus_node"]
    n_src_js_location_c__jd_take_scroll["js_location.jd_take_scroll"]
    n_src_tab_internal_h__child_scroll_margins["tab_internal.child_scroll_margins"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_freebug_c__fb_buffer_push["freebug.fb_buffer_push"]
    n_src_webext_c__wx_bundle_decode["webext.wx_bundle_decode"]
    n_src_tab_child_js_c__child_ext_inject(["child_ext_inject"])
    n_include_json_lite_h__jsl_free["json_lite.jsl_free"]
    n_include_json_lite_h__jsl_get["json_lite.jsl_get"]
    n_include_json_lite_h__jsl_num["json_lite.jsl_num"]
    n_include_json_lite_h__jsl_parse["json_lite.jsl_parse"]
    n_src_tab_child_js_c__write_history --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__write_scroll --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__child_ext_decode
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__child_ext_run
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__tab_url_resolve
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__write_history
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__write_scroll
    n_src_tab_child_js_c__tab_url_resolve -.-> n_src_url_c__url_is_file
    n_src_tab_child_js_c__tab_url_resolve -.-> n_src_url_c__url_resolve_extension
    n_src_tab_child_js_c__tab_url_resolve -.-> n_src_url_c__url_resolve_file
    n_src_tab_child_js_c__tab_url_resolve -.-> n_src_url_c__url_resolve_https
    n_src_tab_child_js_c__write_scroll -.-> n_src_js_events_c__jd_focus_node
    n_src_tab_child_js_c__write_scroll -.-> n_src_js_location_c__jd_take_scroll
    n_src_tab_child_js_c__write_scroll -.-> n_src_tab_internal_h__child_scroll_margins
    n_src_tab_child_js_c__write_scroll -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_js_c__child_ext_decode -.-> n_src_freebug_c__fb_buffer_push
    n_src_tab_child_js_c__child_ext_decode -.-> n_src_wamr_glue_c__memcpy
    n_src_tab_child_js_c__child_ext_decode -.-> n_src_webext_c__wx_bundle_decode
    n_src_tab_child_js_c__child_ext_run -.-> n_src_freebug_c__fb_buffer_push
    n_src_tab_child_js_c__child_ext_inject -.-> n_include_json_lite_h__jsl_free
    n_src_tab_child_js_c__child_ext_inject -.-> n_include_json_lite_h__jsl_get
    n_src_tab_child_js_c__child_ext_inject -.-> n_include_json_lite_h__jsl_num
    n_src_tab_child_js_c__child_ext_inject -.-> n_include_json_lite_h__jsl_parse
```

## Structs

<a id="inject_msg"></a>

### `inject_msg`

`struct` `const` | [src/tab_child_js.c:404](../../src/tab_child_js.c#L404)

```c
typedef struct inject_msg { uint64_t id; const char *json; size_t len; } inject_msg;
```

---

## Type Aliases

<a id="id"></a>

### `id`

`type_alias` | [src/tab_child_js.c:403](../../src/tab_child_js.c#L403)

```c
typedef struct inject_msg { uint64_t id;
```

---

## Functions

<a id="tab_url_resolve"></a>

### `tab_url_resolve`

`function` | [src/tab_child_js.c:16](../../src/tab_child_js.c#L16)

```c
int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz)
```

Plain URL resolution of ref against base (https, or a local file confined to its document's directory). ctx is unused: the signature is the module loader's and the import map's.

0 or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `base` | `char *` |  |  |
| `ref` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tab_url_resolve`](#tab_url_resolve) (src/tab_internal.h:536).

*Calls:* [`url_is_file`](src.url.c.md#url_is_file), [`url_resolve_extension`](src.url.c.md#url_resolve_extension), [`url_resolve_file`](src.url.c.md#url_resolve_file), [`url_resolve_https`](src.url.c.md#url_resolve_https)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="url"></a>

### `URL`

`function` | [src/tab_child_js.c:36](../../src/tab_child_js.c#L36)

```c
* base that IS a URL (a module, a data: URL) is left alone. */ if (!url_has_scheme(base) && cs != NULL && cs->page_url != NULL) base = child_base(cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `module` | `a` |  |  |
| `URL` | `a data:` |  |  |

**Returns:** `* base that IS a`

---

<a id="write_history"></a>

### `write_history`

`function` | [src/tab_child_js.c:82](../../src/tab_child_js.c#L82)

```c
int write_history(int wfd, child_state *cs)
```

Writes the history block of a response: [len][ops "K url\n"...][go:int32] (spec/js_dom.md 7e).

Empty when JS is absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="write_scroll"></a>

### `write_scroll`

`function` | [src/tab_child_js.c:129](../../src/tab_child_js.c#L129)

```c
int write_scroll(int wfd, child_state *cs)
```

The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's anc_collect handles.

The JS values are page data: anything out of range is dropped here, and the parent re-checks the record anyway (srq_decode). The document's focused element closes the block: [focus:dom_node_id].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`jd_focus_node`](src.js_events.c.md#jd_focus_node), [`jd_take_scroll`](src.js_location.c.md#jd_take_scroll), [`tab_write_full`](#tab_write_full), [`child_scroll_margins`](src.tab_internal.h.md#child_scroll_margins), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="child_ext_decode"></a>

### `child_ext_decode`

`function` | [src/tab_child_js.c:241](../../src/tab_child_js.c#L241)

```c
wx_item *child_ext_decode(child_state *cs, size_t *n)
```

Decodes this load's bundle and keeps its sheets in cs->ext_css.

Returns the items (pointing into cs->ext; caller frees the array) or NULL, with *n their count.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `n` | `size_t *` |  |  |

**Returns:** `wx_item *`

> **Inherited:** Documentation from [`child_ext_decode`](#child_ext_decode) (src/tab_internal.h:554).

*Calls:* [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wx_bundle_decode`](src.webext.c.md#wx_bundle_decode)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="child_ext_run"></a>

### `child_ext_run`

`function` | [src/tab_child_js.c:373](../../src/tab_child_js.c#L373)

```c
void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at)
```

Runs the extensions' content scripts of phase at (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `it` | `wx_item *` |  |  |
| `n` | `size_t` |  |  |
| `at` | `wx_run_at` |  |  |

> **Inherited:** Documentation from [`child_ext_run`](#child_ext_run) (src/tab_internal.h:558).

*Calls:* [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="child_ext_inject"></a>

### `child_ext_inject`

`function` | [src/tab_child_js.c:424](../../src/tab_child_js.c#L424)

```c
void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len)
```

One "i" message of the parent (spec/ext_inject.md): the grant to run ext here, and the injection.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |
| `ext` | `uint16_t` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

> **Inherited:** Documentation from [`child_ext_inject`](#child_ext_inject) (src/tab_internal.h:560).

*Calls:* [`jsl_free`](include.json_lite.h.md#jsl_free), [`jsl_get`](include.json_lite.h.md#jsl_get), [`jsl_num`](include.json_lite.h.md#jsl_num), [`jsl_parse`](include.json_lite.h.md#jsl_parse), [`jsl_root`](include.json_lite.h.md#jsl_root), [`jsl_str`](include.json_lite.h.md#jsl_str), [`jsl_type_of`](src.json_lite.c.md#jsl_type_of), [`child_user_css`](src.tab_internal.h.md#child_user_css), [`wx_js_inject_main`](src.webext.c.md#wx_js_inject_main)

---

<a id="child_handle_load"></a>

### `child_handle_load`

`function` | [src/tab_child_js.c:469](../../src/tab_child_js.c#L469)

```c
void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int prefers_dark, int css, int viewport_w, const char *page_url, const tab_stored *storage)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `run_js` | `int` |  |  |
| `net` | `int` |  |  |
| `reader` | `int` |  |  |
| `prefers_dark` | `int` |  |  |
| `css` | `int` |  |  |
| `viewport_w` | `int` |  |  |
| `page_url` | `char *` |  |  |
| `storage` | `tab_stored *` |  |  |

*Calls:* [`du_is_data_url`](include.data_url.h.md#du_is_data_url), [`PV_VIEWPORT_W`](include.page_view.h.md#pv_viewport_w), [`skipped`](include.secure_fetch.h.md#skipped), [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push), [`hp_extract_script_list`](src.html_parse.c.md#hp_extract_script_list), [`im_parse`](src.import_map.c.md#im_parse), [`jck_install`](src.js_cookie.c.md#jck_install), [`jd_set_computed`](src.js_dom.c.md#jd_set_computed), [`jd_set_layout`](src.js_dom.c.md#jd_set_layout), [`jd_set_point`](src.js_dom.c.md#jd_set_point), [`jd_set_rect`](src.js_dom.c.md#jd_set_rect) and 69 more

---

<a id="does"></a>

### `does`

`function` | [src/tab_child_js.c:585](../../src/tab_child_js.c#L585)

```c
* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net, net ? child_text : NULL, cs);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/js_native.` |  |  |

**Returns:** `* browser`

*Calls:* [`jc_install`](src.js_canvas.c.md#jc_install), [`jme_install`](src.js_mse.c.md#jme_install)

---

<a id="libraries"></a>

### `libraries`

`function` | [src/tab_child_js.c:623](../../src/tab_child_js.c#L623)

```c
* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget (1s) to limit abuse. */ prof_lap("js-enable", &ph);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `etc` |  |  |  |

**Returns:** `* load heavier`

---

<a id="buffer"></a>

### `buffer`

`function` | [src/tab_child_js.c:703](../../src/tab_child_js.c#L703)

```c
* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script synthetic data: name. */ int r = snprintf(sname, sizeof sname, "%s", scripts[i].src);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `KiB` | `reddit ships one > 8` |  |  |

**Returns:** `* longer than any URL`

---

<a id="where"></a>

### `WHERE`

`function` | [src/tab_child_js.c:844](../../src/tab_child_js.c#L844)

```c
* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value != NULL) fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len, r.file != NUL
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` | `a module's URL, "inline #n", a` |  |  |

**Returns:** `* the console still says`

---

<a id="content"></a>

### `content`

`function` | [src/tab_child_js.c:927](../../src/tab_child_js.c#L927)

```c
* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video> elements in the DOM for any * found. */ if (cs->idx != NULL && !cs->live_frames) jd_proces
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `same-origin fetches through the trusted` |  |  |

**Returns:** `*`

---

<a id="page"></a>

### `page`

`function` | [src/tab_child_js.c:935](../../src/tab_child_js.c#L935)

```c
* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js, cs->last_net ? (uint64_t)FC_TRUSTED_TASK_BUDGET_MS : JS_DEFAULT_TIME_BUDGET);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `thread` | `its ticks run off the window's` |  |  |

**Returns:** `* threshold for a trusted`

---

<a id="once"></a>

### `once`

`function` | [src/tab_child_js.c:1001](../../src/tab_child_js.c#L1001)

```c
* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `load` | `initial` |  |  |

**Returns:** `* ensures the preserved view gets the video only`

---

<a id="swap"></a>

### `swap`

`function` | [src/tab_child_js.c:1017](../../src/tab_child_js.c#L1017)

```c
* display:none hiding an element via class swap (CSS, not * DOM removal). */ if (ok && v...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `removal` | `not * DOM` |  |  |

**Returns:** `* display:none hiding an element via`

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab_child_js.c:1033](../../src/tab_child_js.c#L1033)

```c
&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && child_write_view(wfd, cs, write_which) == 0 && tab_write_full(wfd, &nlen, sizeof nlen) == 0 && (nlen =
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xl` |  |  |  |
| `xl` | `sizeof` |  |  |

**Returns:** `&&`

*Called by:* [`child_handle_load`](#child_handle_load), [`write_history`](#write_history), [`write_scroll`](#write_scroll)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_js.c:6](../../src/tab_child_js.c#L6)

```c
#define _GNU_SOURCE
```

---

<a id="ext_user_key"></a>

### `EXT_USER_KEY`

`macro` | [src/tab_child_js.c:272](../../src/tab_child_js.c#L272)

```c
#define EXT_USER_KEY(ext, ord)
```

The world of the ord-th user script of a bundle; an extension's own world is its index.

---
