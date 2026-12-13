# `src/js_events.c`

> Source: [src/js_events.c:1](../../src/js_events.c#L1) | language `c` | coverage 15.4% | [API index](../index.md)

## Contents

- **Structs:** [`jd_click_state`](#jd_click_state)
- **Functions:** [`jd_click_state_new`](#jd_click_state_new), [`jd_click_state_free`](#jd_click_state_free), [`jd_install_events`](#jd_install_events), [`jd_fire_click`](#jd_fire_click), [`jd_fire_click_at`](#jd_fire_click_at), [`jd_fire_submit_from`](#jd_fire_submit_from), [`jd_fire_submit`](#jd_fire_submit), [`jd_fire_event`](#jd_fire_event), [`jd_focus_node`](#jd_focus_node), [`jd_fire_mouse_event`](#jd_fire_mouse_event)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_events_c__jd_fire_click(["jd_fire_click"])
    n_src_js_events_c__jd_fire_click_at(["jd_fire_click_at"])
    n_src_js_events_c__jd_install_events(["jd_install_events"])
    n_src_js_dom_internal_h__jd_opaque_get["js_dom_internal.jd_opaque_get"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_events_c__jd_fire_submit_from(["jd_fire_submit_from"])
    n_src_js_events_c__jd_fire_submit(["jd_fire_submit"])
    n_src_js_events_c__jd_fire_event(["jd_fire_event"])
    n_gui_bui_tabs_c__strcmp["bui_tabs.strcmp"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_js_events_c__jd_focus_node(["jd_focus_node"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_events_c__jd_fire_mouse_event(["jd_fire_mouse_event"])
    n_src_js_events_c__jd_fire_click --> n_src_js_events_c__jd_fire_click_at
    n_src_js_events_c__jd_install_events -.-> n_src_js_dom_internal_h__jd_opaque_get
    n_src_js_events_c__jd_install_events -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_fire_click_at -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_fire_submit_from -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_fire_submit -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_fire_event -.-> n_gui_bui_tabs_c__strcmp
    n_src_js_events_c__jd_fire_event -.-> n_src_css_color_c__strncmp
    n_src_js_events_c__jd_fire_event -.-> n_src_css_expand_fx_c__function
    n_src_js_events_c__jd_fire_event -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_focus_node -.-> n_src_js_native_c__jn_host_eval
    n_src_js_events_c__jd_focus_node -.-> n_src_js_sandbox_c__js_context_raw
    n_src_js_events_c__jd_fire_mouse_event -.-> n_src_css_expand_fx_c__function
    n_src_js_events_c__jd_fire_mouse_event -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="jd_click_state"></a>

### `jd_click_state`

`struct` | [src/js_events.c:26](../../src/js_events.c#L26)

```c
struct jd_click_state
```

---

## Functions

<a id="jd_click_state_new"></a>

### `jd_click_state_new`

`function` | [src/js_events.c:30](../../src/js_events.c#L30)

```c
jd_click_state *jd_click_state_new(void)
```

**Returns:** `jd_click_state *`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---

<a id="jd_click_state_free"></a>

### `jd_click_state_free`

`function` | [src/js_events.c:35](../../src/js_events.c#L35)

```c
void jd_click_state_free(jd_click_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `jd_click_state *` |  |  |

---

<a id="jd_install_events"></a>

### `jd_install_events`

`function` | [src/js_events.c:39](../../src/js_events.c#L39)

```c
jd_status jd_install_events(js_context *ctx, jd_click_state *state)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `state` | `jd_click_state *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jd_opaque_get`](src.js_dom_internal.h.md#jd_opaque_get), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---

<a id="jd_fire_click"></a>

### `jd_fire_click`

`function` | [src/js_events.c:67](../../src/js_events.c#L67)

```c
int jd_fire_click(js_context *ctx, dom_node_id node_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node_id` | `dom_node_id` |  |  |

**Returns:** `int`

*Calls:* [`jd_fire_click_at`](#jd_fire_click_at)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

<a id="jd_fire_click_at"></a>

### `jd_fire_click_at`

`function` | [src/js_events.c:71](../../src/js_events.c#L71)

```c
int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |

**Returns:** `int`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`jd_fire_click`](#jd_fire_click)

---

<a id="jd_fire_submit_from"></a>

### `jd_fire_submit_from`

`function` | [src/js_events.c:85](../../src/js_events.c#L85)

```c
int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from)
```

Fires the submit event for form_node_id.

Returns 0 if preventDefault() was called, 1 if the default action should proceed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `form_node_id` | `dom_node_id` |  |  |
| `from` | `dom_node_id` |  |  |

**Returns:** `int`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

<a id="jd_fire_submit"></a>

### `jd_fire_submit`

`function` | [src/js_events.c:97](../../src/js_events.c#L97)

```c
int jd_fire_submit(js_context *ctx, dom_node_id form_node_id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `form_node_id` | `dom_node_id` |  |  |

**Returns:** `int`

*Calls:* [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

<a id="jd_fire_event"></a>

### `jd_fire_event`

`function` | [src/js_events.c:150](../../src/js_events.c#L150)

```c
int jd_fire_event(js_context *ctx, dom_node_id node_id, const char *event_type, const char *key, int key_code, const char *value)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `value` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strcmp`](gui.bui_tabs.c.md#strcmp), [`strncmp`](src.css_color.c.md#strncmp), [`function`](src.css_expand_fx.c.md#function), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

<a id="jd_focus_node"></a>

### `jd_focus_node`

`function` | [src/js_events.c:187](../../src/js_events.c#L187)

```c
dom_node_id jd_focus_node(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `dom_node_id`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`write_scroll`](src.tab_child_js.c.md#write_scroll)

---

<a id="jd_fire_mouse_event"></a>

### `jd_fire_mouse_event`

`function` | [src/js_events.c:199](../../src/js_events.c#L199)

```c
int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y, int button)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |

**Returns:** `int`

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_events.c:6](../../src/js_events.c#L6)

```c
#define _GNU_SOURCE
```

js_events.c -- click / submit / input / mouse event entry points from the host.

Split out of js_dom.c (anti-monolith clause, CLAUDE.md 3.4); contract in include/js_dom.h and spec/js_dom.md.

---
