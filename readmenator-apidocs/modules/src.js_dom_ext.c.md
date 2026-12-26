# `src/js_dom_ext.c`

> Source: [src/js_dom_ext.c:1](../../src/js_dom_ext.c#L1) | language `c` | coverage 9.1% | [API index](../index.md)

## Contents

- **Functions:** [`identity`](#identity), [`one`](#one), [`id`](#id), [`registration`](#registration), [`cancels`](#cancels), [`focus`](#focus), [`jdx_install`](#jdx_install), [`jd_install_geolocation`](#jd_install_geolocation), [`jd_install_indexeddb`](#jd_install_indexeddb), [`jd_parser_script`](#jd_parser_script)

## Functions

<a id="identity"></a>

### `identity`

`function` | [src/js_dom_ext.c:110](../../src/js_dom_ext.c#L110)

```c
* identity (host/shadowRoot/mode preserved) but every mutation ALSO mirrors * into the host's light DOM via dom.*, so the next pv_build_styled paints it. * innerHTML/textContent append (never replace
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `preserved` | `host/shadowRoot/mode` |  |  |

**Returns:** `*`

*Called by:* [`UI_FACES_MAX`](gui.bui_window.h.md#ui_faces_max)

---

<a id="one"></a>

### `one`

`function` | [src/js_dom_ext.c:276](../../src/js_dom_ext.c#L276)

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

`function` | [src/js_dom_ext.c:297](../../src/js_dom_ext.c#L297)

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

`function` | [src/js_dom_ext.c:546](../../src/js_dom_ext.c#L546)

```c
* registration (options, attributeFilter, subtree) and delivered in one microtask. An * observer...
```

**Returns:** `*`

---

<a id="cancels"></a>

### `cancels`

`function` | [src/js_dom_ext.c:1002](../../src/js_dom_ext.c#L1002)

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

`function` | [src/js_dom_ext.c:1368](../../src/js_dom_ext.c#L1368)

```c
* focus() did nothing and activeElement was always <body>. */ static const char JDX_FOCUS_SHIM[] ...
```

**Returns:** `*`

---

<a id="jdx_install"></a>

### `jdx_install`

`function` | [src/js_dom_ext.c:1493](../../src/js_dom_ext.c#L1493)

```c
int jdx_install(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `int`

---

<a id="jd_install_geolocation"></a>

### `jd_install_geolocation`

`function` | [src/js_dom_ext.c:1503](../../src/js_dom_ext.c#L1503)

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

`function` | [src/js_dom_ext.c:1520](../../src/js_dom_ext.c#L1520)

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

<a id="jd_parser_script"></a>

### `jd_parser_script`

`function` | [src/js_dom_ext.c:1527](../../src/js_dom_ext.c#L1527)

```c
void jd_parser_script(js_context *ctx, const char *src, int ok)
```

The parser's own <script src> (not async) ran, or could not be had: its element gets load or error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `src` | `char *` |  |  |
| `ok` | `int` |  |  |

> **Inherited:** Documentation from [`jd_parser_script`](#jd_parser_script) (include/js_dom.h:305).

---
