# `src/shims/dom_more.js`

> Source: [src/shims/dom_more.js:1](../../src/shims/dom_more.js#L1) | language `js` | coverage 7.1% | [API index](../index.md)

Members of the DOM interfaces that have no home of their own (spec/js_web.md 12).

Nothing here may touch an element while it installs: the page is not parsed yet, and a wrapper made now would answer for its nodes.

## Contents

- **Classes:** [`VideoPlaybackQuality`](#videoplaybackquality), [`DOMPointReadOnly`](#dompointreadonly), [`DOMPoint`](#dompoint)
- **Functions:** [`num`](#num), [`attr`](#attr), [`setNum`](#setnum), [`list`](#list), [`read`](#read)
- **Other Members:** [`min`](#min), [`max`](#max), [`value`](#value), [`low`](#low), [`high`](#high), [`optimum`](#optimum), [`fastSeek`](#fastseek), [`defaultMuted`](#defaultmuted), [`preservesPitch`](#preservespitch), [`mediaKeys`](#mediakeys), [`caretRangeFromPoint`](#caretrangefrompoint), [`replaceChildren`](#replacechildren), [`moveBefore`](#movebefore)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class VideoPlaybackQuality
    VideoPlaybackQuality : constructor()
    VideoPlaybackQuality : creationTime()
    class DOMPointReadOnly
    DOMPointReadOnly : constructor()
    DOMPointReadOnly : fromPoint()
    DOMPointReadOnly : matrixTransform()
    DOMPointReadOnly : toJSON()
    class DOMPoint
    DOMPointReadOnly <|-- DOMPoint
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_dom_more_js__attr(["attr"])
    n_src_shims_dom_more_js__num(["num"])
    n_src_shims_dom_more_js__min(["min"])
    n_src_shims_dom_more_js__setNum(["setNum"])
    n_src_shims_dom_more_js__max(["max"])
    n_src_shims_dom_more_js__value(["value"])
    n_src_shims_dom_more_js__low(["low"])
    n_src_shims_dom_more_js__high(["high"])
    n_src_shims_dom_more_js__optimum(["optimum"])
    n_src_shims_dom_more_js__DOMPointReadOnly_constructor(["DOMPointReadOnly.constructor"])
    n_src_shims_dom_more_js__VideoPlaybackQuality_constructor(["VideoPlaybackQuality.constructor"])
    n_src_shims_dom_more_js__DOMPointReadOnly_fromPoint(["DOMPointReadOnly.fromPoint"])
    n_src_secure_fetch_c__this["secure_fetch.this"]
    n_src_svg_render_c__point["svg_render.point"]
    n_src_shims_dom_more_js__attr --> n_src_shims_dom_more_js__num
    n_src_shims_dom_more_js__min --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__min --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__max --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__max --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__value --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__value --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__low --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__low --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__high --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__high --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__optimum --> n_src_shims_dom_more_js__attr
    n_src_shims_dom_more_js__optimum --> n_src_shims_dom_more_js__setNum
    n_src_shims_dom_more_js__DOMPointReadOnly_constructor --> n_src_shims_dom_more_js__VideoPlaybackQuality_constructor
    n_src_shims_dom_more_js__DOMPointReadOnly_fromPoint -.-> n_src_secure_fetch_c__this
    n_src_shims_dom_more_js__DOMPointReadOnly_fromPoint -.-> n_src_svg_render_c__point
```

## Classes

<a id="videoplaybackquality"></a>

### `VideoPlaybackQuality`

`class` | [src/shims/dom_more.js:32](../../src/shims/dom_more.js#L32)

```javascript
class VideoPlaybackQuality
```

---- media ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#videoplaybackquality-constructor) | method |  |
| [`creationTime`](#videoplaybackquality-creationtime) | method |  |

<a id="videoplaybackquality-constructor"></a>

#### `VideoPlaybackQuality.constructor`

`method` | [src/shims/dom_more.js:33](../../src/shims/dom_more.js#L33)

```javascript
constructor(k, t, n) { K.guard(k); V.set(this, { t, n }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `t` |  |  |  |
| `n` |  |  |  |

*Called by:* [`DOMPointReadOnly.constructor`](#dompointreadonly-constructor)

<a id="videoplaybackquality-creationtime"></a>

#### `VideoPlaybackQuality.creationTime`

`method` | [src/shims/dom_more.js:34](../../src/shims/dom_more.js#L34)

```javascript
get creationTime() { return V.get(this).t; } get totalVideoFrames() { return V.get(this).n; } get droppedVideoFrames() { return 0; } get corruptedVideoFrames() { return 0; }
```

**Returns:** `get`

---

<a id="dompointreadonly"></a>

### `DOMPointReadOnly`

`class` | [src/shims/dom_more.js:64](../../src/shims/dom_more.js#L64)

```javascript
class DOMPointReadOnly
```

Subclasses: [`DOMPoint`](#dompoint)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#dompointreadonly-constructor) | method |  |
| [`fromPoint`](#dompointreadonly-frompoint) | method |  |
| [`matrixTransform`](#dompointreadonly-matrixtransform) | method |  |
| [`toJSON`](#dompointreadonly-tojson) | method |  |

<a id="dompointreadonly-constructor"></a>

#### `DOMPointReadOnly.constructor`

`method` | [src/shims/dom_more.js:65](../../src/shims/dom_more.js#L65)

```javascript
constructor(x = 0, y = 0, z = 0, w = 1) { at.set(this, { x: +x, y: +y, z: +z, w: +w }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  | `0` |  |
| `y` |  | `0` |  |
| `z` |  | `0` |  |
| `w` |  | `1` |  |

*Calls:* [`VideoPlaybackQuality.constructor`](#videoplaybackquality-constructor)

<a id="dompointreadonly-frompoint"></a>

#### `DOMPointReadOnly.fromPoint`

`method` `static` | [src/shims/dom_more.js:66](../../src/shims/dom_more.js#L66)

```javascript
static fromPoint(o) { return new this(...point(o)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`this`](src.secure_fetch.c.md#this), [`point`](src.svg_render.c.md#point)

<a id="dompointreadonly-matrixtransform"></a>

#### `DOMPointReadOnly.matrixTransform`

`method` | [src/shims/dom_more.js:67](../../src/shims/dom_more.js#L67)

```javascript
matrixTransform(m) { return g.DOMMatrix.fromMatrix(m).transformPoint(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` |  |  |  |

<a id="dompointreadonly-tojson"></a>

#### `DOMPointReadOnly.toJSON`

`method` | [src/shims/dom_more.js:68](../../src/shims/dom_more.js#L68)

```javascript
toJSON() { const { x, y, z, w } = this; return { x, y, z, w }; }
```

---

<a id="dompoint"></a>

### `DOMPoint`

`class` | [src/shims/dom_more.js:70](../../src/shims/dom_more.js#L70)

```javascript
class DOMPoint extends DOMPointReadOnly {}
```

Bases: [`DOMPointReadOnly`](#dompointreadonly)

---

## Functions

<a id="num"></a>

### `num`

`function` `const` | [src/shims/dom_more.js:6](../../src/shims/dom_more.js#L6)

```javascript
const num = (v, or) => { v = parseFloat(v); return isFinite(v) ? v : or; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `or` |  |  |  |

*Called by:* [`attr`](#attr)

---

<a id="attr"></a>

### `attr`

`function` `const` | [src/shims/dom_more.js:7](../../src/shims/dom_more.js#L7)

```javascript
const attr = (e, n, or) => num(e.getAttribute(n), or);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `n` |  |  |  |
| `or` |  |  |  |

*Calls:* [`num`](#num)

*Called by:* [`cnt_resolve`](src.css_counter.c.md#cnt_resolve), [`high`](#high), [`low`](#low), [`max`](#max), [`min`](#min), [`optimum`](#optimum), [`value`](#value)

---

<a id="setnum"></a>

### `setNum`

`function` `const` | [src/shims/dom_more.js:8](../../src/shims/dom_more.js#L8)

```javascript
const setNum = (e, n, v) => { v = +v; if (!isFinite(v)) throw new TypeError('Value being assigned is not a finite floating-point value.'); e.setAttribute(n, String(v)); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `n` |  |  |  |
| `v` |  |  |  |

*Called by:* [`high`](#high), [`low`](#low), [`max`](#max), [`min`](#min), [`optimum`](#optimum), [`value`](#value)

---

<a id="list"></a>

### `list`

`function` `const` | [src/shims/dom_more.js:9](../../src/shims/dom_more.js#L9)

```javascript
const list = (e, sel) => e.querySelectorAll(sel);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `sel` |  |  |  |

---

<a id="read"></a>

### `read`

`function` | [src/shims/dom_more.js:116](../../src/shims/dom_more.js#L116)

```javascript
function read()
```

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`debug_wake`](gui.bui_debug.c.md#debug_wake), [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results), [`images_land`](gui.bui_export.c.md#images_land), [`read_full`](include.util.h.md#read_full), [`xh_group_take`](src.ext_host.c.md#xh_group_take), [`os_is_helper_image`](src.os_sandbox.c.md#os_is_helper_image), [`profile_open`](src.profile.c.md#profile_open), [`SVGAngle.unitType`](src.shims.svg_attrs.js.md#svgangle-unittype), [`SVGAngle.value`](src.shims.svg_attrs.js.md#svgangle-value), [`SVGAngle.valueAsString`](src.shims.svg_attrs.js.md#svgangle-valueasstring), [`SVGAngle.valueInSpecifiedUnits`](src.shims.svg_attrs.js.md#svgangle-valueinspecifiedunits) and 21 more

---

## Other Members

<a id="min"></a>

### `min`

`method` | [src/shims/dom_more.js:13](../../src/shims/dom_more.js#L13)

```javascript
get min() { return attr(this, 'min', 0); }, set min(v) { setNum(this, 'min', v); },
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

---

<a id="max"></a>

### `max`

`method` | [src/shims/dom_more.js:14](../../src/shims/dom_more.js#L14)

```javascript
get max() { return Math.max(attr(this, 'max', 1), this.min); }, set max(v) { setNum(this, 'max', v); },
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

---

<a id="value"></a>

### `value`

`method` | [src/shims/dom_more.js:15](../../src/shims/dom_more.js#L15)

```javascript
get value() { return Math.min(Math.max(attr(this, 'value', 0), this.min), this.max); }, set value(v) { setNum(this, 'value', v); },
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

---

<a id="low"></a>

### `low`

`method` | [src/shims/dom_more.js:16](../../src/shims/dom_more.js#L16)

```javascript
get low() { return Math.min(Math.max(attr(this, 'low', this.min), this.min), this.max); }, set low(v) { setNum(this, 'low', v); },
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

*Called by:* [`IN`](src.header_ops.c.md#in), [`ho_add`](src.header_ops.c.md#ho_add), [`sm_type`](src.select_menu.c.md#sm_type)

---

<a id="high"></a>

### `high`

`method` | [src/shims/dom_more.js:17](../../src/shims/dom_more.js#L17)

```javascript
get high() { return Math.min(Math.max(attr(this, 'high', this.max), this.low), this.max); }, set high(v) { setNum(this, 'high', v); },
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

---

<a id="optimum"></a>

### `optimum`

`method` | [src/shims/dom_more.js:18](../../src/shims/dom_more.js#L18)

```javascript
get optimum() { return Math.min(Math.max(attr(this, 'optimum', (this.min + this.max) / 2), this.min), this.max); }, set optimum(v) { setNum(this, 'optimum', v); }
```

**Returns:** `get`

*Calls:* [`attr`](#attr), [`setNum`](#setnum)

---

<a id="fastseek"></a>

### `fastSeek`

`method` | [src/shims/dom_more.js:41](../../src/shims/dom_more.js#L41)

```javascript
fastSeek(t) { if (!arguments.length) throw new TypeError('HTMLMediaElement.fastSeek: At least 1 argument required, but only 0 passed'); this.currentTime = +t; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

---

<a id="defaultmuted"></a>

### `defaultMuted`

`method` | [src/shims/dom_more.js:42](../../src/shims/dom_more.js#L42)

```javascript
get defaultMuted() { return this.hasAttribute('muted'); }, set defaultMuted(v) { this.toggleAttribute('muted', !!v); },
```

**Returns:** `get`

---

<a id="preservespitch"></a>

### `preservesPitch`

`method` | [src/shims/dom_more.js:43](../../src/shims/dom_more.js#L43)

```javascript
get preservesPitch() { return pitch.get(this) !== false; }, set preservesPitch(v) { pitch.set(this, !!v); },
```

**Returns:** `get`

---

<a id="mediakeys"></a>

### `mediaKeys`

`method` | [src/shims/dom_more.js:44](../../src/shims/dom_more.js#L44)

```javascript
get mediaKeys() { return null; }
```

**Returns:** `get`

---

<a id="caretrangefrompoint"></a>

### `caretRangeFromPoint`

`method` | [src/shims/dom_more.js:49](../../src/shims/dom_more.js#L49)

```javascript
caretRangeFromPoint(x, y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |

---

<a id="replacechildren"></a>

### `replaceChildren`

`method` | [src/shims/dom_more.js:55](../../src/shims/dom_more.js#L55)

```javascript
replaceChildren(...n) { const f = d.createDocumentFragment(); f.append(...n); for (const c of Array.from(this.childNodes)) this.removeChild(c); this.appendChild(f); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

---

<a id="movebefore"></a>

### `moveBefore`

`method` | [src/shims/dom_more.js:56](../../src/shims/dom_more.js#L56)

```javascript
moveBefore(n, r) { this.insertBefore(n, r); }, clear() {}
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `r` |  |  |  |

---
