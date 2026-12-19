# `src/js_dom_ext.c`

> Source: [src/js_dom_ext.c:1](../../src/js_dom_ext.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`identity`](#identity), [`one`](#one), [`id`](#id), [`registration`](#registration), [`cancels`](#cancels), [`order`](#order), [`__async`](#__async), [`focus`](#focus), [`jdx_install`](#jdx_install), [`jd_install_repl_api`](#jd_install_repl_api), [`jd_set_repl_css`](#jd_set_repl_css), [`jd_install_geolocation`](#jd_install_geolocation), [`jd_install_indexeddb`](#jd_install_indexeddb)

## Functions

<a id="identity"></a>

### `identity`

`function` | [src/js_dom_ext.c:109](../../src/js_dom_ext.c#L109)

```c
* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*, so the next pv_build_styled paints it. * innerHTML/textContent append (never replace
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `preserved` | `host/shadowRoot/mode` |  |  |

**Returns:** `*`

*Called by:* [`UI_MAX_TABS`](gui.bui_window.h.md#ui_max_tabs)

---

<a id="one"></a>

### `one`

`function` | [src/js_dom_ext.c:257](../../src/js_dom_ext.c#L257)

```c
* cascade parses one (spec/js_dom.md 7k.1). A root with no <style> yet keeps its own id. */ " var CANON=Object.create(null);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `spec/js_dom.md 7 .1` |  |  |

**Returns:** `* cascade parses`

---

<a id="id"></a>

### `id`

`function` | [src/js_dom_ext.c:278](../../src/js_dom_ext.c#L278)

```c
* reddit and left hosts on a stale scope id (spec/js_dom.md 7k.1). */ " g.__shRoots=function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` | `spec/js_dom.md 7 .1` |  |  |

**Returns:** `* reddit and left hosts on a stale scope`

---

<a id="registration"></a>

### `registration`

`function` | [src/js_dom_ext.c:594](../../src/js_dom_ext.c#L594)

```c
* registration (options, attributeFilter, subtree) and delivered in one microtask. An * observer...
```

**Returns:** `*`

---

<a id="cancels"></a>

### `cancels`

`function` | [src/js_dom_ext.c:1109](../../src/js_dom_ext.c#L1109)

```c
* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `activation` | `legacy pre-` |  |  |

**Returns:** `* toggled BEFORE the dispatch and restored when a listener`

---

<a id="order"></a>

### `order`

`function` | [src/js_dom_ext.c:1451](../../src/js_dom_ext.c#L1451)

```c
* run in insertion order (HTML's "list of scripts that will execute in order as soon as * possible"). Modules go through import(). A throw is reported like any uncaught * error and never propagates into the inserting script. Bounds: 4096 started scripts. */ static const char JDX_DYNSCRIPT_SHIM[] = "(function()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `possible` | `HTML's "list of scripts that will execute in order as soon as * "` |  |  |

**Returns:** `* run in insertion`

---

<a id="__async"></a>

### `__async`

`function` | [src/js_dom_ext.c:1493](../../src/js_dom_ext.c#L1493)

```c
* The written value lives in __async (js_reflect);
```

**Returns:** `* The written value lives in`

---

<a id="focus"></a>

### `focus`

`function` | [src/js_dom_ext.c:1519](../../src/js_dom_ext.c#L1519)

```c
* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...
```

**Returns:** `*`

---

<a id="jdx_install"></a>

### `jdx_install`

`function` | [src/js_dom_ext.c:1574](../../src/js_dom_ext.c#L1574)

```c
int jdx_install(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `int`

---

<a id="jd_install_repl_api"></a>

### `jd_install_repl_api`

`function` | [src/js_dom_ext.c:1584](../../src/js_dom_ext.c#L1584)

```c
jd_status jd_install_repl_api(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

---

<a id="jd_set_repl_css"></a>

### `jd_set_repl_css`

`function` | [src/js_dom_ext.c:1592](../../src/js_dom_ext.c#L1592)

```c
jd_status jd_set_repl_css(js_context *ctx, const char *css, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `jd_status`

---

<a id="jd_install_geolocation"></a>

### `jd_install_geolocation`

`function` | [src/js_dom_ext.c:1605](../../src/js_dom_ext.c#L1605)

```c
jd_status jd_install_geolocation(js_context *ctx, double lat, double lon, double accuracy_m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `lat` | `double` |  |  |
| `lon` | `double` |  |  |
| `accuracy_m` | `double` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---

<a id="jd_install_indexeddb"></a>

### `jd_install_indexeddb`

`function` | [src/js_dom_ext.c:1624](../../src/js_dom_ext.c#L1624)

```c
jd_status jd_install_indexeddb(js_context *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---
