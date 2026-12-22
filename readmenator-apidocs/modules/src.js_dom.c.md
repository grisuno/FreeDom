# `src/js_dom.c`

> Source: [src/js_dom.c:1](../../src/js_dom.c#L1) | language `c` | coverage 9.1% | [API index](../index.md)

## Contents

- **Structs:** [`jd_method`](#jd_method)
- **Functions:** [`jd_opaque_get`](#jd_opaque_get), [`jd_idx`](#jd_idx), [`jd_handle`](#jd_handle), [`jd_handle_or_null`](#jd_handle_or_null), [`table`](#table), [`attrNames`](#attrnames), [`scripts`](#scripts), [`context`](#context), [`line`](#line), [`enough`](#enough), [`ms`](#ms), [`cancels`](#cancels), [`empty`](#empty), [`geometry`](#geometry), [`size`](#size), [`js_env`](#js_env), [`jd_install`](#jd_install), [`jd_rebind`](#jd_rebind), [`jd_flush_custom_elements`](#jd_flush_custom_elements), [`fails`](#fails), [`jd_install_console`](#jd_install_console), [`jd_set_cookies`](#jd_set_cookies), [`jd_get_cookies`](#jd_get_cookies), [`jd_set_computed`](#jd_set_computed), [`jd_set_link_sheet`](#jd_set_link_sheet), [`jd_set_point`](#jd_set_point), [`jd_set_geometry`](#jd_set_geometry)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`JD_COMPUTED_VALUE_MAX`](#jd_computed_value_max), [`JD_POINT_MAX`](#jd_point_max), [`JD_QSA_INLINE`](#jd_qsa_inline)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_dom_c__jd_idx(["jd_idx"])
    n_src_js_dom_c__jd_opaque_get(["jd_opaque_get"])
    n_src_js_dom_c__JD_COMPUTED_VALUE_MAX(["JD_COMPUTED_VALUE_MAX"])
    n_src_js_dom_c__jd_handle(["jd_handle"])
    n_src_js_dom_c__JD_POINT_MAX(["JD_POINT_MAX"])
    n_src_js_dom_c__jd_idx --> n_src_js_dom_c__jd_opaque_get
    n_src_js_dom_c__JD_COMPUTED_VALUE_MAX --> n_src_js_dom_c__jd_handle
    n_src_js_dom_c__JD_COMPUTED_VALUE_MAX --> n_src_js_dom_c__jd_opaque_get
    n_src_js_dom_c__JD_POINT_MAX --> n_src_js_dom_c__jd_opaque_get
```

## Structs

<a id="jd_method"></a>

### `jd_method`

`struct` | [src/js_dom.c:574](../../src/js_dom.c#L574)

```c
typedef struct jd_method
```

---

## Functions

<a id="jd_opaque_get"></a>

### `jd_opaque_get`

`function` | [src/js_dom.c:29](../../src/js_dom.c#L29)

```c
jd_opaque *jd_opaque_get(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `jd_opaque *`

*Called by:* [`JD_COMPUTED_VALUE_MAX`](#jd_computed_value_max), [`JD_POINT_MAX`](#jd_point_max), [`jd_idx`](#jd_idx)

---

<a id="jd_idx"></a>

### `jd_idx`

`function` | [src/js_dom.c:33](../../src/js_dom.c#L33)

```c
dom_index *jd_idx(JSContext *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |

**Returns:** `dom_index *`

*Calls:* [`jd_opaque_get`](#jd_opaque_get)

---

<a id="jd_handle"></a>

### `jd_handle`

`function` | [src/js_dom.c:42](../../src/js_dom.c#L42)

```c
int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out)
```

Coerces a JS argument to a node handle.

Returns -1 with a pending exception if coercion threw; otherwise stores the handle (out-of-range values stay out of range and are rejected later by the dom validators).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |
| `v` | `JSValueConst` |  |  |
| `out` | `dom_node_id *` |  |  |

**Returns:** `int`

*Called by:* [`JD_COMPUTED_VALUE_MAX`](#jd_computed_value_max)

---

<a id="jd_handle_or_null"></a>

### `jd_handle_or_null`

`function` | [src/js_dom.c:49](../../src/js_dom.c#L49)

```c
JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `JSContext *` |  |  |
| `h` | `dom_node_id` |  |  |

**Returns:** `JSValue`

---

<a id="table"></a>

### `table`

`function` | [src/js_dom.c:805](../../src/js_dom.c#L805)

```c
* a table (__dom.viewport() non-null);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `null` | `__dom.viewport() non-` |  |  |

**Returns:** `* a`

---

<a id="attrnames"></a>

### `attrNames`

`function` | [src/js_dom.c:877](../../src/js_dom.c#L877)

```c
* native attrNames(). jQuery's feature detection reads attrs[name].expando, so * a missing '...
```

**Returns:** `*`

---

<a id="scripts"></a>

### `scripts`

`function` | [src/js_dom.c:1102](../../src/js_dom.c#L1102)

```c
* player scripts (canPlayType feature-detection, play/pause, muted/loop * reflection, buffered ranges) run without throwing. No network, no real * playback in the worker -- actual decoding happens in
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `detection` | `canPlayType feature-` |  |  |
| `pause` | `play/` |  |  |
| `reflection` | `muted/loop *` |  |  |
| `ranges` | `buffered` |  |  |

**Returns:** `* player`

---

<a id="context"></a>

### `context`

`function` | [src/js_dom.c:1134](../../src/js_dom.c#L1134)

```c
* gives the software 2D context ('2d' only -- webgl is null, the standard "not * supported" answer), buffer area capped at 1 megapixel (worker memory). */ " if(tl==='img'&&__G.__imgWire) __G.__imgWire
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `null` | `'2d' only -- webgl is` |  |  |
| `answer` | `the standard "not * supported"` |  |  |

**Returns:** `* gives the software 2D`

---

<a id="line"></a>

### `line`

`function` | [src/js_dom.c:1170](../../src/js_dom.c#L1170)

```c
* Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */ " var NLN=new WeakMap();
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `isArray` | `Array.` |  |  |
| `tag` | `toString` |  |  |
| `NodeList` | `` `instanceof ` `` |  |  |

**Returns:** `* Array apart in one`

---

<a id="enough"></a>

### `enough`

`function` | [src/js_dom.c:1288](../../src/js_dom.c#L1288)

```c
* enough (cloneNode/lastChild/removeChild/insertBefore) that library feature * detection does not throw: jQuery clones a fragment twice and reads .lastChild * (b.checkClone);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `insertBefore` | `cloneNode/lastChild/removeChild/` |  |  |

**Returns:** `*`

---

<a id="ms"></a>

### `ms`

`function` `virtual` | [src/js_dom.c:1445](../../src/js_dom.c#L1445)

```c
* due is the remaining virtual ms (the trusted parent advances the clock via * OP_TICK -> __tickTimers(elapsed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `elapsed` | `the trusted parent advances the clock via * OP_TICK -> __tickTimers( );` |  |  |

**Returns:** `* due is the remaining`

*Called by:* [`main`](src.freedom.c.md#main), [`acquire_page_sheet`](src.pv_media.c.md#acquire_page_sheet)

---

<a id="cancels"></a>

### `cancels`

`function` | [src/js_dom.c:1671](../../src/js_dom.c#L1671)

```c
* cancels (HTML 4.10.5.4 legacy pre-activation);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `activation` | `HTML 4.10.5.4 legacy pre-` |  |  |

**Returns:** `*`

---

<a id="empty"></a>

### `empty`

`function` | [src/js_dom.c:1690](../../src/js_dom.c#L1690)

```c
* inert: DOM interface constructors are empty (instanceof yields false, harmless);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `false` | `instanceof yields` |  |  |

**Returns:** `* inert: DOM constructors are`

---

<a id="geometry"></a>

### `geometry`

`function` | [src/js_dom.c:1692](../../src/js_dom.c#L1692)

```c
* constant geometry (zero real leak);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `leak` | `zero real` |  |  |

**Returns:** `* constant`

---

<a id="size"></a>

### `size`

`function` | [src/js_dom.c:1695](../../src/js_dom.c#L1695)

```c
* the viewport reads a fixed normalized size (matches the 1920 width * anti_fp uses for @media, not the real window);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `media` | `matches the 1920 width * anti_fp uses for @` |  |  |
| `window` | `not the real` |  |  |

**Returns:** `* the viewport reads a fixed normalized`

---

<a id="js_env"></a>

### `js_env`

`function` | [src/js_dom.c:1698](../../src/js_dom.c#L1698)

```c
* are owned by js_env (anti_fp) and are NOT redefined here. Runs after the * document shim (uses...
```

**Returns:** `* are owned by`

---

<a id="jd_install"></a>

### `jd_install`

`function` | [src/js_dom.c:2162](../../src/js_dom.c#L2162)

```c
jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `idx` | `dom_index *` |  |  |
| `opaque` | `jd_opaque *` |  |  |

**Returns:** `jd_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput), [`child_load`](src.tab_child.c.md#child_load), [`run_js`](src.tab_child.c.md#run_js)

---

<a id="jd_rebind"></a>

### `jd_rebind`

`function` | [src/js_dom.c:2251](../../src/js_dom.c#L2251)

```c
jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `idx` | `dom_index *` |  |  |
| `from` | `jd_opaque *` |  |  |
| `to` | `jd_opaque *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---

<a id="jd_flush_custom_elements"></a>

### `jd_flush_custom_elements`

`function` | [src/js_dom.c:2261](../../src/js_dom.c#L2261)

```c
void jd_flush_custom_elements(js_context *ctx)
```

Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires attributeChanged/connected/disconnected callbacks.

The embedder calls it after each script, so the page sees the lifecycle a real browser would have run. A context without the facade, or NULL, is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

> **Inherited:** Documentation from [`jd_flush_custom_elements`](#jd_flush_custom_elements) (include/js_dom.h:293).

---

<a id="fails"></a>

### `fails`

`function` | [src/js_dom.c:2282](../../src/js_dom.c#L2282)

```c
* cap is reached or an allocation fails (caller stops), else 0. */ static int cb_append(char **bu...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `stops` | `caller` |  |  |

**Returns:** `* cap is reached or an allocation`

---

<a id="jd_install_console"></a>

### `jd_install_console`

`function` | [src/js_dom.c:2396](../../src/js_dom.c#L2396)

```c
jd_status jd_install_console(js_context *ctx, fb_buffer *log)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `log` | `fb_buffer *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_load`](src.tab_child.c.md#child_load)

---

<a id="jd_set_cookies"></a>

### `jd_set_cookies`

`function` | [src/js_dom.c:2433](../../src/js_dom.c#L2433)

```c
jd_status jd_set_cookies(js_context *ctx, const char *cookies)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `cookies` | `char *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jd_get_cookies"></a>

### `jd_get_cookies`

`function` | [src/js_dom.c:2453](../../src/js_dom.c#L2453)

```c
int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz)
```

Serialises the page's current cookie jar ("name=value; ...") into buf (bounded, NUL-terminated) and returns its length, so the trusted parent can fold JS-set cookies back into its ephemeral network jar.

Returns 0 when the jar is disabled/empty or on any error. Never throws into the page.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `buf` | `char *` |  |  |
| `bufsz` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`jd_get_cookies`](#jd_get_cookies) (include/js_dom.h:211).

---

<a id="jd_set_computed"></a>

### `jd_set_computed`

`function` | [src/js_dom.c:2476](../../src/js_dom.c#L2476)

```c
jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jd_computed_fn` |  |  |
| `fn_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jd_set_link_sheet"></a>

### `jd_set_link_sheet`

`function` | [src/js_dom.c:2487](../../src/js_dom.c#L2487)

```c
jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jd_link_sheet_fn` |  |  |
| `fn_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Called by:* [`window`](src.tab_child_css.c.md#window)

---

<a id="jd_set_point"></a>

### `jd_set_point`

`function` | [src/js_dom.c:2497](../../src/js_dom.c#L2497)

```c
jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `fn` | `jd_point_fn` |  |  |
| `fn_ctx` | `void *` |  |  |

**Returns:** `jd_status`

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

<a id="jd_set_geometry"></a>

### `jd_set_geometry`

`function` | [src/js_dom.c:2507](../../src/js_dom.c#L2507)

```c
jd_status jd_set_geometry(js_context *ctx, const jg_table *geom)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `geom` | `jg_table *` |  |  |

**Returns:** `jd_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_js_dom.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [src/js_dom.c:10](../../src/js_dom.c#L10)

```c
#define _GNU_SOURCE
```

---

<a id="jd_computed_value_max"></a>

### `JD_COMPUTED_VALUE_MAX`

`macro` | [src/js_dom.c:449](../../src/js_dom.c#L449)

```c
#define JD_COMPUTED_VALUE_MAX
```

*Calls:* [`jd_handle`](#jd_handle), [`jd_opaque_get`](#jd_opaque_get)

---

<a id="jd_point_max"></a>

### `JD_POINT_MAX`

`macro` | [src/js_dom.c:474](../../src/js_dom.c#L474)

```c
#define JD_POINT_MAX
```

*Calls:* [`jd_opaque_get`](#jd_opaque_get)

---

<a id="jd_qsa_inline"></a>

### `JD_QSA_INLINE`

`macro` | [src/js_dom.c:607](../../src/js_dom.c#L607)

```c
#define JD_QSA_INLINE
```

---
