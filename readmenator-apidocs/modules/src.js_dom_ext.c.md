# `src/js_dom_ext.c`

> Source: [src/js_dom_ext.c:1](../../src/js_dom_ext.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Functions:** [`identity`](#identity), [`one`](#one), [`id`](#id), [`registration`](#registration), [`cancels`](#cancels), [`focus`](#focus), [`jdx_install`](#jdx_install), [`jd_install_repl_api`](#jd_install_repl_api), [`jd_set_repl_css`](#jd_set_repl_css), [`jd_install_geolocation`](#jd_install_geolocation), [`jd_install_indexeddb`](#jd_install_indexeddb)

## Functions

<a id="identity"></a>

### `identity`

`function` | [src/js_dom_ext.c:112](../../src/js_dom_ext.c#L112)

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

`function` | [src/js_dom_ext.c:278](../../src/js_dom_ext.c#L278)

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

`function` | [src/js_dom_ext.c:299](../../src/js_dom_ext.c#L299)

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

`function` | [src/js_dom_ext.c:548](../../src/js_dom_ext.c#L548)

```c
* registration (options, attributeFilter, subtree) and delivered in one microtask. An * observer...
```

**Returns:** `*`

---

<a id="cancels"></a>

### `cancels`

`function` | [src/js_dom_ext.c:1147](../../src/js_dom_ext.c#L1147)

```c
* toggled BEFORE the dispatch and restored when a listener cancels (legacy pre-activation);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `activation` | `legacy pre-` |  |  |

**Returns:** `* toggled BEFORE the dispatch and restored when a listener`

---

<a id="focus"></a>

### `focus`

`function` | [src/js_dom_ext.c:1513](../../src/js_dom_ext.c#L1513)

```c
* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...
```

**Returns:** `*`

---

<a id="jdx_install"></a>

### `jdx_install`

`function` | [src/js_dom_ext.c:1633](../../src/js_dom_ext.c#L1633)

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

`function` | [src/js_dom_ext.c:1643](../../src/js_dom_ext.c#L1643)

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

`function` | [src/js_dom_ext.c:1651](../../src/js_dom_ext.c#L1651)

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

`function` | [src/js_dom_ext.c:1664](../../src/js_dom_ext.c#L1664)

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

`function` | [src/js_dom_ext.c:1681](../../src/js_dom_ext.c#L1681)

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
