# `src/tab_child_js.c`

> Source: [src/tab_child_js.c:1](../../src/tab_child_js.c#L1) | language `c` | coverage 13.3% | [API index](../index.md)

## Contents

- **Functions:** [`write_history`](#write_history), [`write_scroll`](#write_scroll), [`sheets`](#sheets), [`child_handle_load`](#child_handle_load), [`does`](#does), [`libraries`](#libraries), [`buffer`](#buffer), [`WHERE`](#where), [`content`](#content), [`page`](#page), [`once`](#once), [`swap`](#swap), [`tab_write_full`](#tab_write_full)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_js_c__write_history(["write_history"])
    n_src_tab_child_js_c__tab_write_full(["tab_write_full"])
    n_src_tab_child_js_c__write_scroll(["write_scroll"])
    n_src_tab_child_js_c__child_handle_load(["child_handle_load"])
    n_src_js_location_c__jd_take_scroll["js_location.jd_take_scroll"]
    n_src_tab_internal_h__child_scroll_margins["tab_internal.child_scroll_margins"]
    n_src_tab_child_js_c__sheets(["sheets"])
    n_src_html_parse_c__hp_extract_stylesheets["html_parse.hp_extract_stylesheets"]
    n_src_tab_internal_h__log_external_skip["tab_internal.log_external_skip"]
    n_src_dom_c__dom_mutation_count["dom.dom_mutation_count"]
    n_src_freebug_c__fb_buffer_push["freebug.fb_buffer_push"]
    n_src_html_parse_c__hp_extract_script_list["html_parse.hp_extract_script_list"]
    n_src_import_map_c__im_parse["import_map.im_parse"]
    n_src_js_canvas_c__jc_install["js_canvas.jc_install"]
    n_src_js_dom_c__jd_set_computed["js_dom.jd_set_computed"]
    n_src_js_dom_c__jd_set_cookies["js_dom.jd_set_cookies"]
    n_src_js_embed_c__jd_inject_video_shim["js_embed.jd_inject_video_shim"]
    n_src_js_location_c__jd_take_nav_request["js_location.jd_take_nav_request"]
    n_src_js_media_c__jm_install["js_media.jm_install"]
    n_src_js_native_c__jn_seal["js_native.jn_seal"]
    n_src_js_sandbox_c__js_eval["js_sandbox.js_eval"]
    n_src_js_sandbox_c__js_eval_module["js_sandbox.js_eval_module"]
    n_src_js_sandbox_c__js_eval_named["js_sandbox.js_eval_named"]
    n_src_js_sandbox_c__js_throws_enable["js_sandbox.js_throws_enable"]
    n_src_tab_child_js_c__write_history --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__write_scroll --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__tab_write_full
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__write_history
    n_src_tab_child_js_c__child_handle_load --> n_src_tab_child_js_c__write_scroll
    n_src_tab_child_js_c__write_scroll -.-> n_src_js_location_c__jd_take_scroll
    n_src_tab_child_js_c__write_scroll -.-> n_src_tab_internal_h__child_scroll_margins
    n_src_tab_child_js_c__sheets -.-> n_src_html_parse_c__hp_extract_stylesheets
    n_src_tab_child_js_c__sheets -.-> n_src_tab_internal_h__log_external_skip
    n_src_tab_child_js_c__child_handle_load -.-> n_src_dom_c__dom_mutation_count
    n_src_tab_child_js_c__child_handle_load -.-> n_src_freebug_c__fb_buffer_push
    n_src_tab_child_js_c__child_handle_load -.-> n_src_html_parse_c__hp_extract_script_list
    n_src_tab_child_js_c__child_handle_load -.-> n_src_import_map_c__im_parse
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_canvas_c__jc_install
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_dom_c__jd_set_computed
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_dom_c__jd_set_cookies
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_embed_c__jd_inject_video_shim
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_location_c__jd_take_nav_request
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_media_c__jm_install
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_native_c__jn_seal
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_sandbox_c__js_eval
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_sandbox_c__js_eval_module
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_sandbox_c__js_eval_named
    n_src_tab_child_js_c__child_handle_load -.-> n_src_js_sandbox_c__js_throws_enable
```

## Functions

<a id="write_history"></a>

### `write_history`

`function` | [src/tab_child_js.c:80](../../src/tab_child_js.c#L80)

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

`function` | [src/tab_child_js.c:111](../../src/tab_child_js.c#L111)

```c
int write_scroll(int wfd, child_state *cs)
```

The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for SRQ_ELEMENT, the target's anc_collect handles.

The JS values are page data: anything out of range is dropped here, and the parent re-checks the record anyway (srq_decode).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`jd_take_scroll`](src.js_location.c.md#jd_take_scroll), [`tab_write_full`](#tab_write_full), [`child_scroll_margins`](src.tab_internal.h.md#child_scroll_margins)

*Called by:* [`child_handle_load`](#child_handle_load)

---

<a id="sheets"></a>

### `sheets`

`function` | [src/tab_child_js.c:299](../../src/tab_child_js.c#L299)

```c
* sheets (their own text is read from the DOM by page_view). Every failure is * fail-open for th...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `page_view` | `their own text is read from the DOM by` |  |  |

**Returns:** `*`

*Calls:* [`hp_extract_stylesheets`](src.html_parse.c.md#hp_extract_stylesheets), [`log_external_skip`](src.tab_internal.h.md#log_external_skip)

---

<a id="child_handle_load"></a>

### `child_handle_load`

`function` | [src/tab_child_js.c:417](../../src/tab_child_js.c#L417)

```c
void child_handle_load(int wfd, child_state *cs, const char *html, size_t len, int run_js, int net, int reader, int prefers_dark, int css, int viewport_w, const char *page_url, const char *cookies, const char *storage, size_t storage_len)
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
| `cookies` | `char *` |  |  |
| `storage` | `char *` |  |  |
| `storage_len` | `size_t` |  |  |

*Calls:* [`dom_mutation_count`](src.dom.c.md#dom_mutation_count), [`fb_buffer_push`](src.freebug.c.md#fb_buffer_push), [`hp_extract_script_list`](src.html_parse.c.md#hp_extract_script_list), [`im_parse`](src.import_map.c.md#im_parse), [`jc_install`](src.js_canvas.c.md#jc_install), [`jd_set_computed`](src.js_dom.c.md#jd_set_computed), [`jd_set_cookies`](src.js_dom.c.md#jd_set_cookies), [`jd_inject_video_shim`](src.js_embed.c.md#jd_inject_video_shim), [`jd_take_nav_request`](src.js_location.c.md#jd_take_nav_request), [`jm_install`](src.js_media.c.md#jm_install), [`jn_seal`](src.js_native.c.md#jn_seal), [`js_eval`](src.js_sandbox.c.md#js_eval) and 39 more

---

<a id="does"></a>

### `does`

`function` | [src/tab_child_js.c:515](../../src/tab_child_js.c#L515)

```c
* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/js_native.` |  |  |

**Returns:** `* browser`

---

<a id="libraries"></a>

### `libraries`

`function` | [src/tab_child_js.c:537](../../src/tab_child_js.c#L537)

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

`function` | [src/tab_child_js.c:595](../../src/tab_child_js.c#L595)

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

`function` | [src/tab_child_js.c:707](../../src/tab_child_js.c#L707)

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

`function` | [src/tab_child_js.c:784](../../src/tab_child_js.c#L784)

```c
* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video> elements in the DOM for any * found. */ if (cs->idx != NULL) jd_process_iframes(cs->js, cs
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parent` | `same-origin fetches through the trusted` |  |  |

**Returns:** `*`

---

<a id="page"></a>

### `page`

`function` | [src/tab_child_js.c:792](../../src/tab_child_js.c#L792)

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

`function` | [src/tab_child_js.c:840](../../src/tab_child_js.c#L840)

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

`function` | [src/tab_child_js.c:849](../../src/tab_child_js.c#L849)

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

`function` | [src/tab_child_js.c:870](../../src/tab_child_js.c#L870)

```c
&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd, write_which) == 0 && tab_write_full(wfd, &nlen, sizeof nlen) == 0 && (nlen == 0 || tab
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
