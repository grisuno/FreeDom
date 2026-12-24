# `src/tab_child_ev.c`

> Source: [src/tab_child_ev.c:1](../../src/tab_child_ev.c#L1) | language `c` | coverage 46.7% | [API index](../index.md)

## Contents

- **Functions:** [`write_ws`](#write_ws), [`write_storage`](#write_storage), [`write_opens`](#write_opens), [`child_next_timer_ms`](#child_next_timer_ms), [`here`](#here), [`tab_write_full`](#tab_write_full), [`navigation`](#navigation), [`child_attach_canvases`](#child_attach_canvases), [`tab_worker_run`](#tab_worker_run), [`EPIPE`](#epipe), [`tzset`](#tzset), [`depth`](#depth), [`jx_port_deliver`](#jx_port_deliver)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_tab_child_ev_c__write_ws(["write_ws"])
    n_src_tab_child_ev_c__tab_write_full(["tab_write_full"])
    n_src_tab_child_ev_c__write_storage(["write_storage"])
    n_src_tab_child_ev_c__write_opens(["write_opens"])
    n_src_tab_child_ev_c__navigation(["navigation"])
    n_src_tab_child_ev_c__tab_worker_run(["tab_worker_run"])
    n_src_tab_child_ev_c__tzset(["tzset"])
    n_src_tab_child_ev_c__child_next_timer_ms(["child_next_timer_ms"])
    n_src_js_sandbox_c__js_eval["js_sandbox.js_eval"]
    n_src_anchor_c__anc_resolve["anchor.anc_resolve"]
    n_src_css_chain_c__cch_set_target["css_chain.cch_set_target"]
    n_src_dom_c__dom_native_node["dom.dom_native_node"]
    n_src_js_location_c__jd_frag_push["js_location.jd_frag_push"]
    n_src_tab_internal_h__child_scroll_margins["tab_internal.child_scroll_margins"]
    n_src_tab_child_ev_c__child_attach_canvases(["child_attach_canvases"])
    n_src_pv_canvas_c__pv_canvas_add["pv_canvas.pv_canvas_add"]
    n_include_tab_h__view["tab.view"]
    n_include_webcrypto_h__wcr_prime["webcrypto.wcr_prime"]
    n_src_os_sandbox_c__os_cap_memory["os_sandbox.os_cap_memory"]
    n_src_os_sandbox_c__os_harden["os_sandbox.os_harden"]
    n_src_os_sandbox_c__os_isolate_namespaces["os_sandbox.os_isolate_namespaces"]
    n_src_os_sandbox_c__os_landlock_restrict["os_sandbox.os_landlock_restrict"]
    n_src_os_sandbox_c__os_no_dump["os_sandbox.os_no_dump"]
    n_src_tab_internal_h__child_cookie_forget["tab_internal.child_cookie_forget"]
    n_src_tab_internal_h__child_ext_inject["tab_internal.child_ext_inject"]
    n_src_tab_internal_h__child_handle_load["tab_internal.child_handle_load"]
    n_src_tab_internal_h__child_prepare_js["tab_internal.child_prepare_js"]
    n_src_tab_child_ev_c__write_ws --> n_src_tab_child_ev_c__tab_write_full
    n_src_tab_child_ev_c__write_storage --> n_src_tab_child_ev_c__tab_write_full
    n_src_tab_child_ev_c__write_opens --> n_src_tab_child_ev_c__tab_write_full
    n_src_tab_child_ev_c__navigation --> n_src_tab_child_ev_c__tab_write_full
    n_src_tab_child_ev_c__tab_worker_run --> n_src_tab_child_ev_c__tab_write_full
    n_src_tab_child_ev_c__tab_worker_run --> n_src_tab_child_ev_c__tzset
    n_src_tab_child_ev_c__child_next_timer_ms -.-> n_src_js_sandbox_c__js_eval
    n_src_tab_child_ev_c__navigation -.-> n_src_anchor_c__anc_resolve
    n_src_tab_child_ev_c__navigation -.-> n_src_css_chain_c__cch_set_target
    n_src_tab_child_ev_c__navigation -.-> n_src_dom_c__dom_native_node
    n_src_tab_child_ev_c__navigation -.-> n_src_js_location_c__jd_frag_push
    n_src_tab_child_ev_c__navigation -.-> n_src_tab_internal_h__child_scroll_margins
    n_src_tab_child_ev_c__child_attach_canvases -.-> n_src_pv_canvas_c__pv_canvas_add
    n_src_tab_child_ev_c__tab_worker_run -.-> n_include_tab_h__view
    n_src_tab_child_ev_c__tab_worker_run -.-> n_include_webcrypto_h__wcr_prime
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_os_sandbox_c__os_cap_memory
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_os_sandbox_c__os_harden
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_os_sandbox_c__os_isolate_namespaces
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_os_sandbox_c__os_landlock_restrict
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_os_sandbox_c__os_no_dump
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_tab_internal_h__child_cookie_forget
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_tab_internal_h__child_ext_inject
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_tab_internal_h__child_handle_load
    n_src_tab_child_ev_c__tab_worker_run -.-> n_src_tab_internal_h__child_prepare_js
```

## Functions

<a id="write_ws"></a>

### `write_ws`

`function` | [src/tab_child_ev.c:18](../../src/tab_child_ev.c#L18)

```c
int write_ws(int wfd, child_state *cs)
```

Writes the WebSocket block of a response: [n:int32] then per op [kind:int32][id:int32][len][bytes] (spec/js_dom.md 7f).

Empty without JS.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

---

<a id="write_storage"></a>

### `write_storage`

`function` | [src/tab_child_ev.c:45](../../src/tab_child_ev.c#L45)

```c
int write_storage(int wfd, child_state *cs)
```

Writes the localStorage block of a response: [dirty:int32][len][snapshot].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

---

<a id="write_opens"></a>

### `write_opens`

`function` | [src/tab_child_ev.c:59](../../src/tab_child_ev.c#L59)

```c
int write_opens(int wfd, child_state *cs)
```

Writes the window.open block of a response: [len][targets "url\n"...].

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wfd` | `int` |  |  |
| `cs` | `child_state *` |  |  |

**Returns:** `int`

*Calls:* [`tab_write_full`](#tab_write_full)

---

<a id="child_next_timer_ms"></a>

### `child_next_timer_ms`

`function` | [src/tab_child_ev.c:71](../../src/tab_child_ev.c#L71)

```c
int32_t child_next_timer_ms(child_state *cs)
```

Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the eval fails, or nothing is pending.

Does NOT touch the console transcript.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cs` | `child_state *` |  |  |

**Returns:** `int32_t`

*Calls:* [`js_eval`](src.js_sandbox.c.md#js_eval)

---

<a id="here"></a>

### `here`

`function` | [src/tab_child_ev.c:140](../../src/tab_child_ev.c#L140)

```c
* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers never gets. */ if (!is_tick && cs->js != NULL) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JO
```

**Returns:** `*`

---

<a id="tab_write_full"></a>

### `tab_write_full`

`function` | [src/tab_child_ev.c:203](../../src/tab_child_ev.c#L203)

```c
&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 || tab_write_full(wfd, text, xl) == 0) && write_view(wfd, write_which) == 0)) && tab_write_full(wfd, &navlen, sizeof navlen) == 0 && (navlen ==
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xl` |  |  |  |
| `xl` | `sizeof` |  |  |

**Returns:** `&&`

*Called by:* [`navigation`](#navigation), [`tab_worker_run`](#tab_worker_run), [`write_opens`](#write_opens), [`write_storage`](#write_storage), [`write_ws`](#write_ws)

---

<a id="navigation"></a>

### `navigation`

`function` | [src/tab_child_ev.c:229](../../src/tab_child_ev.c#L229)

```c
* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written * befo...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scroll` | `HTML 7.4.6.4:` |  |  |
| `hashchange` | `then queue` |  |  |

**Returns:** `* the`

*Calls:* [`anc_resolve`](src.anchor.c.md#anc_resolve), [`cch_set_target`](src.css_chain.c.md#cch_set_target), [`dom_native_node`](src.dom.c.md#dom_native_node), [`jd_frag_push`](src.js_location.c.md#jd_frag_push), [`tab_write_full`](#tab_write_full), [`child_scroll_margins`](src.tab_internal.h.md#child_scroll_margins)

---

<a id="child_attach_canvases"></a>

### `child_attach_canvases`

`function` | [src/tab_child_ev.c:473](../../src/tab_child_ev.c#L473)

```c
void child_attach_canvases(js_context *js, pv_view *v)
```

Attaches the pixels of every scripted canvas the view emitted (spec/js_canvas.md 4).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js` | `js_context *` |  |  |
| `v` | `pv_view *` |  |  |

*Calls:* [`pv_canvas_add`](src.pv_canvas.c.md#pv_canvas_add)

---

<a id="tab_worker_run"></a>

### `tab_worker_run`

`function` | [src/tab_child_ev.c:553](../../src/tab_child_ev.c#L553)

```c
void tab_worker_run(int rfd, int wfd)
```

The confined request loop.

Runs in the re-exec'd worker image (see tab_worker_dispatch). Never returns to the caller (always _exit).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rfd` | `int` |  |  |
| `wfd` | `int` |  |  |

*Calls:* [`view`](include.tab.h.md#view), [`wcr_prime`](include.webcrypto.h.md#wcr_prime), [`os_cap_memory`](src.os_sandbox.c.md#os_cap_memory), [`os_harden`](src.os_sandbox.c.md#os_harden), [`os_isolate_namespaces`](src.os_sandbox.c.md#os_isolate_namespaces), [`os_landlock_restrict`](src.os_sandbox.c.md#os_landlock_restrict), [`os_no_dump`](src.os_sandbox.c.md#os_no_dump), [`tab_write_full`](#tab_write_full), [`tzset`](#tzset), [`child_cookie_forget`](src.tab_internal.h.md#child_cookie_forget), [`child_ext_inject`](src.tab_internal.h.md#child_ext_inject), [`child_handle_load`](src.tab_internal.h.md#child_handle_load) and 6 more

---

<a id="epipe"></a>

### `EPIPE`

`function` | [src/tab_child_ev.c:555](../../src/tab_child_ev.c#L555)

```c
* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `exit` | `graceful loop` |  |  |

**Returns:** `* surfaces as`

---

<a id="tzset"></a>

### `tzset`

`function` | [src/tab_child_ev.c:571](../../src/tab_child_ev.c#L571)

```c
* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);
```

**Returns:** `*`

*Called by:* [`tab_worker_run`](#tab_worker_run)

---

<a id="depth"></a>

### `depth`

`function` | [src/tab_child_ev.c:587](../../src/tab_child_ev.c#L587)

```c
* defense in depth (seccomp already excludes open/socket/exec);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `exec` | `seccomp already excludes open/socket/` |  |  |

**Returns:** `* defense in`

*Called by:* [`RD_UA_CONTROL_INK`](include.render_doc.h.md#rd_ua_control_ink), [`img_decode_png`](src.image_decode.c.md#img_decode_png)

---

<a id="jx_port_deliver"></a>

### `jx_port_deliver`

`function` | [src/tab_child_ev.c:657](../../src/tab_child_ev.c#L657)

```c
&& jx_port_deliver(cs.xport, (uint16_t)wid, wdata, wlen) == 0 && wlen > 2 && ...
```

Calls every receiver of ext with data (a JS string VALUE, never source) and runs the microtasks.

Returns how many took it (0: nobody listens).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `xport` | `cs.` |  |  |
| `wid` | `(uint16_t)` |  |  |

**Returns:** `&&`

> **Inherited:** Documentation from [`jx_port_deliver`](#jx_port_deliver) (include/js_ext.h:63).

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/tab_child_ev.c:6](../../src/tab_child_ev.c#L6)

```c
#define _GNU_SOURCE
```

---
