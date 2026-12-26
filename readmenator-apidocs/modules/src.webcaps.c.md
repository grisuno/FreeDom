# `src/webcaps.c`

> Source: [src/webcaps.c:1](../../src/webcaps.c#L1) | language `c` | coverage 16.7% | [API index](../index.md)

## Contents

- **Functions:** [`wc_safe`](#wc_safe), [`wc_derive`](#wc_derive), [`wc_from_flags`](#wc_from_flags), [`wc_render_caps`](#wc_render_caps), [`wc_tick_quota`](#wc_tick_quota)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_webcaps_c__wc_derive(["wc_derive"])
    n_src_js_policy_c__jsp_enabled["js_policy.jsp_enabled"]
    n_src_webcaps_c__wc_derive -.-> n_src_js_policy_c__jsp_enabled
```

## Functions

<a id="wc_safe"></a>

### `wc_safe`

`function` | [src/webcaps.c:12](../../src/webcaps.c#L12)

```c
wc_caps wc_safe(void)
```

**Returns:** `wc_caps`

---

<a id="wc_derive"></a>

### `wc_derive`

`function` | [src/webcaps.c:17](../../src/webcaps.c#L17)

```c
wc_caps wc_derive(wc_input in)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `in` | `wc_input` |  |  |

**Returns:** `wc_caps`

*Calls:* [`jsp_enabled`](src.js_policy.c.md#jsp_enabled)

---

<a id="wc_from_flags"></a>

### `wc_from_flags`

`function` | [src/webcaps.c:45](../../src/webcaps.c#L45)

```c
wc_caps wc_from_flags(bool js, bool css, bool images)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `js` | `bool` |  |  |
| `css` | `bool` |  |  |
| `images` | `bool` |  |  |

**Returns:** `wc_caps`

---

<a id="wc_render_caps"></a>

### `wc_render_caps`

`function` | [src/webcaps.c:56](../../src/webcaps.c#L56)

```c
rdp_caps wc_render_caps(wc_caps c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wc_caps` |  |  |

**Returns:** `rdp_caps`

*Called by:* [`measure_here`](gui.bui_measure.c.md#measure_here), [`measure_page`](gui.bui_measure.c.md#measure_page)

---

<a id="wc_tick_quota"></a>

### `wc_tick_quota`

`function` | [src/webcaps.c:63](../../src/webcaps.c#L63)

```c
int wc_tick_quota(const wc_caps *c)
```

JS timer ticks a page load may run (the window's OP_TICK budget).

A trusted page (js AND net, allow∩js) is unlimited, as in Firefox: its timers, rAF and media clocks keep running while it * lives. Any other JS page keeps WC_TICKS_UNTRUSTED (anti battery-drain); no JS = 0. define WC_TICKS_UNTRUSTED 240 define WC_TICKS_UNLIMITED 2147483647

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `wc_caps *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`wc_tick_quota`](#wc_tick_quota) (include/webcaps.h:93).

---
