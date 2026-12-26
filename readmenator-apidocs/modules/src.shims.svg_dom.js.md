# `src/shims/svg_dom.js`

> Source: [src/shims/svg_dom.js:1](../../src/shims/svg_dom.js#L1) | language `js` | coverage 8.9% | [API index](../index.md)

SVG 2 DOM (spec/js_web.md 5): interfaces per tag, lengths, transforms, points, path geometry and the matrices between an element and the screen, computed from the attributes.

## Contents

- **Classes:** [`SVGLength`](#svglength), [`SVGRect`](#svgrect), [`SVGPreserveAspectRatio`](#svgpreserveaspectratio), [`SVGTransform`](#svgtransform), [`SVGTransformList`](#svgtransformlist), [`SVGPointList`](#svgpointlist), [`SVGStringList`](#svgstringlist)
- **Functions:** [`link`](#link), [`viewport`](#viewport), [`length`](#length), [`size`](#size), [`once`](#once), [`lengths`](#lengths), [`text`](#text), [`box`](#box), [`ratio`](#ratio), [`M`](#m), [`set`](#set), [`transforms`](#transforms), [`tlist`](#tlist), [`own`](#own), [`fit`](#fit), [`ctm`](#ctm), [`arc`](#arc), [`k`](#k), [`flatten`](#flatten), [`to`](#to), [`cubic`](#cubic), [`quad`](#quad), [`n`](#n), [`ring`](#ring), [`outline`](#outline), [`L`](#l), [`join`](#join), [`textBox`](#textbox), [`bounds`](#bounds), [`step`](#step), [`measure`](#measure), [`even`](#even), [`w`](#w), [`iface0`](#iface0)
- **Other Members:** [`viewBox`](#viewbox), [`preserveAspectRatio`](#preserveaspectratio), [`pathLength`](#pathlength), [`getTotalLength`](#gettotallength), [`getPointAtLength`](#getpointatlength), [`isPointInFill`](#ispointinfill), [`isPointInStroke`](#ispointinstroke), [`getNumberOfChars`](#getnumberofchars), [`getSubStringLength`](#getsubstringlength), [`createSVGPoint`](#createsvgpoint), [`createSVGLength`](#createsvglength), [`createSVGTransform`](#createsvgtransform)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class SVGLength
    SVGLength : constructor()
    SVGLength : unitType()
    SVGLength : value()
    SVGLength : value()
    SVGLength : valueInSpecifiedUnits()
    SVGLength : valueInSpecifiedUnits()
    SVGLength : valueAsString()
    SVGLength : valueAsString()
    SVGLength : newValueSpecifiedUnits()
    SVGLength : convertToSpecifiedUnits()
    class SVGRect
    class SVGPreserveAspectRatio
    class SVGTransform
    SVGTransform : constructor()
    SVGTransform : type()
    SVGTransform : setMatrix()
    SVGTransform : setRotate()
    class SVGTransformList
    SVGTransformList : constructor()
    SVGTransformList : numberOfItems()
    SVGTransformList : clear()
    SVGTransformList : initialize()
    SVGTransformList : getItem()
    SVGTransformList : insertItemBefore()
    SVGTransformList : replaceItem()
    SVGTransformList : removeItem()
    SVGTransformList : appendItem()
    SVGTransformList : createSVGTransformFromMatrix()
    SVGTransformList : consolidate()
    class SVGPointList
    SVGPointList : numberOfItems()
    SVGPointList : clear()
    SVGPointList : getItem()
    SVGPointList : appendItem()
    SVGPointList : insertItemBefore()
    SVGPointList : replaceItem()
    SVGPointList : removeItem()
    class SVGStringList
    SVGStringList : length()
    SVGStringList : getItem()
    SVGStringList : appendItem()
    SVGStringList : clear()
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_svg_dom_js__length(["length"])
    n_src_shims_svg_dom_js__viewport(["viewport"])
    n_src_shims_svg_dom_js__size(["size"])
    n_src_shims_svg_dom_js__SVGLength_value(["SVGLength.value"])
    n_src_shims_svg_dom_js__SVGLength_value_34(["SVGLength.value"])
    n_src_shims_svg_dom_js__SVGLength_valueInSpecifiedUnits_36(["SVGLength.valueInSpecifiedUnits"])
    n_src_shims_svg_dom_js__SVGLength_valueInSpecifiedUnits(["SVGLength.valueInSpecifiedUnits"])
    n_src_shims_svg_dom_js__SVGLength_valueAsString_38(["SVGLength.valueAsString"])
    n_src_shims_svg_dom_js__SVGLength_valueAsString(["SVGLength.valueAsString"])
    n_src_shims_svg_dom_js__lengths(["lengths"])
    n_src_shims_svg_dom_js__SVGLength(["SVGLength"])
    n_src_shims_svg_dom_js__once(["once"])
    n_src_shims_svg_dom_js__text(["text"])
    n_src_shims_svg_dom_js__viewBox(["viewBox"])
    n_src_shims_svg_dom_js__SVGRect(["SVGRect"])
    n_src_shims_svg_dom_js__preserveAspectRatio(["preserveAspectRatio"])
    n_src_shims_svg_dom_js__SVGPreserveAspectRatio(["SVGPreserveAspectRatio"])
    n_src_shims_svg_dom_js__SVGTransform_constructor(["SVGTransform.constructor"])
    n_src_shims_svg_dom_js__SVGLength_constructor(["SVGLength.constructor"])
    n_src_shims_svg_dom_js__transforms(["transforms"])
    n_src_shims_svg_dom_js__M(["M"])
    n_src_shims_svg_dom_js__SVGTransformList_constructor(["SVGTransformList.constructor"])
    n_src_shims_svg_dom_js__SVGTransformList_numberOfItems(["SVGTransformList.numberOfItems"])
    n_src_shims_svg_dom_js__SVGTransformList_initialize(["SVGTransformList.initialize"])
    n_src_shims_svg_dom_js__own(["own"])
    n_src_shims_svg_dom_js__SVGTransformList_insertItemBefore(["SVGTransformList.insertItemBefore"])
    n_src_shims_svg_dom_js__SVGTransformList_replaceItem(["SVGTransformList.replaceItem"])
    n_src_shims_svg_dom_js__SVGTransformList_getItem(["SVGTransformList.getItem"])
    n_src_shims_svg_dom_js__SVGTransformList_removeItem(["SVGTransformList.removeItem"])
    n_src_shims_svg_dom_js__SVGTransformList_appendItem(["SVGTransformList.appendItem"])
    n_src_shims_svg_dom_js__SVGTransformList_createSVGTransformFromMatrix(["SVGTransformList.createSVGTransformFromMatrix"])
    n_src_shims_svg_dom_js__SVGTransform(["SVGTransform"])
    n_src_shims_svg_dom_js__length --> n_src_shims_svg_dom_js__viewport
    n_src_shims_svg_dom_js__size --> n_src_shims_svg_dom_js__length
    n_src_shims_svg_dom_js__SVGLength_value --> n_src_shims_svg_dom_js__length
    n_src_shims_svg_dom_js__SVGLength_value_34 --> n_src_shims_svg_dom_js__SVGLength_value
    n_src_shims_svg_dom_js__SVGLength_valueInSpecifiedUnits_36 --> n_src_shims_svg_dom_js__SVGLength_valueInSpecifiedUnits
    n_src_shims_svg_dom_js__SVGLength_valueAsString_38 --> n_src_shims_svg_dom_js__SVGLength_valueAsString
    n_src_shims_svg_dom_js__lengths --> n_src_shims_svg_dom_js__SVGLength
    n_src_shims_svg_dom_js__lengths --> n_src_shims_svg_dom_js__once
    n_src_shims_svg_dom_js__text --> n_src_shims_svg_dom_js__once
    n_src_shims_svg_dom_js__viewBox --> n_src_shims_svg_dom_js__SVGRect
    n_src_shims_svg_dom_js__viewBox --> n_src_shims_svg_dom_js__once
    n_src_shims_svg_dom_js__preserveAspectRatio --> n_src_shims_svg_dom_js__SVGPreserveAspectRatio
    n_src_shims_svg_dom_js__preserveAspectRatio --> n_src_shims_svg_dom_js__once
    n_src_shims_svg_dom_js__SVGTransform_constructor --> n_src_shims_svg_dom_js__SVGLength_constructor
    n_src_shims_svg_dom_js__transforms --> n_src_shims_svg_dom_js__M
    n_src_shims_svg_dom_js__SVGTransformList_constructor --> n_src_shims_svg_dom_js__SVGLength_constructor
    n_src_shims_svg_dom_js__SVGTransformList_numberOfItems --> n_src_shims_svg_dom_js__length
    n_src_shims_svg_dom_js__SVGTransformList_initialize --> n_src_shims_svg_dom_js__own
    n_src_shims_svg_dom_js__SVGTransformList_insertItemBefore --> n_src_shims_svg_dom_js__own
    n_src_shims_svg_dom_js__SVGTransformList_replaceItem --> n_src_shims_svg_dom_js__SVGTransformList_getItem
    n_src_shims_svg_dom_js__SVGTransformList_replaceItem --> n_src_shims_svg_dom_js__own
    n_src_shims_svg_dom_js__SVGTransformList_removeItem --> n_src_shims_svg_dom_js__SVGTransformList_getItem
    n_src_shims_svg_dom_js__SVGTransformList_appendItem --> n_src_shims_svg_dom_js__own
    n_src_shims_svg_dom_js__SVGTransformList_createSVGTransformFromMatrix --> n_src_shims_svg_dom_js__SVGTransform
```

## Classes

<a id="svglength"></a>

### `SVGLength`

`class` | [src/shims/svg_dom.js:30](../../src/shims/svg_dom.js#L30)

```javascript
class SVGLength
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#svglength-constructor) | method |  |
| [`unitType`](#svglength-unittype) | method |  |
| [`value`](#svglength-value) | method |  |
| [`value`](#svglength-value) | method |  |
| [`valueInSpecifiedUnits`](#svglength-valueinspecifiedunits) | method |  |
| [`valueInSpecifiedUnits`](#svglength-valueinspecifiedunits) | method |  |
| [`valueAsString`](#svglength-valueasstring) | method |  |
| [`valueAsString`](#svglength-valueasstring) | method |  |
| [`newValueSpecifiedUnits`](#svglength-newvaluespecifiedunits) | method |  |
| [`convertToSpecifiedUnits`](#svglength-converttospecifiedunits) | method |  |

<a id="svglength-constructor"></a>

#### `SVGLength.constructor`

`method` | [src/shims/svg_dom.js:31](../../src/shims/svg_dom.js#L31)

```javascript
constructor(k, e, attr, dim, dflt) { K.guard(k); owner.set(this, { e, attr, dim, dflt }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `e` |  |  |  |
| `attr` |  |  |  |
| `dim` |  |  |  |
| `dflt` |  |  |  |

*Called by:* [`SVGTransform.constructor`](#svgtransform-constructor), [`SVGTransformList.constructor`](#svgtransformlist-constructor)

<a id="svglength-unittype"></a>

#### `SVGLength.unitType`

`method` | [src/shims/svg_dom.js:32](../../src/shims/svg_dom.js#L32)

```javascript
get unitType() { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); return m ? m[2] ? UNITS.lastIndexOf(m[2].toLowerCase()) : 1 : 0; }
```

**Returns:** `get`

*Calls:* [`parse`](src.shims.tracks.js.md#parse)

<a id="svglength-value"></a>

#### `SVGLength.value`

`method` | [src/shims/svg_dom.js:33](../../src/shims/svg_dom.js#L33)

```javascript
get value() { const o = owner.get(this); return length(o.e, o.attr, o.dim, o.dflt); }
```

**Returns:** `get`

*Calls:* [`length`](#length)

*Called by:* [`SVGLength.value`](#svglength-value)

<a id="svglength-value"></a>

#### `SVGLength.value`

`method` | [src/shims/svg_dom.js:34](../../src/shims/svg_dom.js#L34)

```javascript
set value(v) { const o = owner.get(this); o.e.setAttribute(o.attr, String(+v)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`SVGLength.value`](#svglength-value)

<a id="svglength-valueinspecifiedunits"></a>

#### `SVGLength.valueInSpecifiedUnits`

`method` | [src/shims/svg_dom.js:35](../../src/shims/svg_dom.js#L35)

```javascript
get valueInSpecifiedUnits() { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); return m ? +m[1] : 0; }
```

**Returns:** `get`

*Calls:* [`parse`](src.shims.tracks.js.md#parse)

*Called by:* [`SVGLength.valueInSpecifiedUnits`](#svglength-valueinspecifiedunits)

<a id="svglength-valueinspecifiedunits"></a>

#### `SVGLength.valueInSpecifiedUnits`

`method` | [src/shims/svg_dom.js:36](../../src/shims/svg_dom.js#L36)

```javascript
set valueInSpecifiedUnits(v) { const o = owner.get(this), m = parse(o.e.getAttribute(o.attr) || o.dflt); o.e.setAttribute(o.attr, +v + (m ? m[2] : '')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`SVGLength.valueInSpecifiedUnits`](#svglength-valueinspecifiedunits), [`parse`](src.shims.tracks.js.md#parse)

<a id="svglength-valueasstring"></a>

#### `SVGLength.valueAsString`

`method` | [src/shims/svg_dom.js:37](../../src/shims/svg_dom.js#L37)

```javascript
get valueAsString() { const o = owner.get(this); return o.e.getAttribute(o.attr) || o.dflt; }
```

**Returns:** `get`

*Called by:* [`SVGLength.valueAsString`](#svglength-valueasstring)

<a id="svglength-valueasstring"></a>

#### `SVGLength.valueAsString`

`method` | [src/shims/svg_dom.js:38](../../src/shims/svg_dom.js#L38)

```javascript
set valueAsString(v) { const o = owner.get(this); o.e.setAttribute(o.attr, String(v)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`SVGLength.valueAsString`](#svglength-valueasstring)

<a id="svglength-newvaluespecifiedunits"></a>

#### `SVGLength.newValueSpecifiedUnits`

`method` | [src/shims/svg_dom.js:39](../../src/shims/svg_dom.js#L39)

```javascript
newValueSpecifiedUnits(u, v) { const o = owner.get(this); o.e.setAttribute(o.attr, +v + (UNITS[u] || '')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` |  |  |  |
| `v` |  |  |  |

<a id="svglength-converttospecifiedunits"></a>

#### `SVGLength.convertToSpecifiedUnits`

`method` | [src/shims/svg_dom.js:40](../../src/shims/svg_dom.js#L40)

```javascript
convertToSpecifiedUnits(u) { const o = owner.get(this), n = UNITS[u] || '', x = this.value; o.e.setAttribute(o.attr, x / (PX[n] || 1) + n); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` |  |  |  |

---

<a id="svgrect"></a>

### `SVGRect`

`class` | [src/shims/svg_dom.js:60](../../src/shims/svg_dom.js#L60)

```javascript
class SVGRect { constructor(k, e) { K.guard(k); owner.set(this, e); } }
```

---

<a id="svgpreserveaspectratio"></a>

### `SVGPreserveAspectRatio`

`class` | [src/shims/svg_dom.js:66](../../src/shims/svg_dom.js#L66)

```javascript
class SVGPreserveAspectRatio { constructor(k, e) { K.guard(k); owner.set(this, e); } get align() { return ratio(owner.get(this)).align; } get meetOrSlice() { return ratio(owner.get(this)).slice ? 2 : 1; } }
```

---

<a id="svgtransform"></a>

### `SVGTransform`

`class` | [src/shims/svg_dom.js:77](../../src/shims/svg_dom.js#L77)

```javascript
class SVGTransform
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#svgtransform-constructor) | method |  |
| [`type`](#svgtransform-type) | method |  |
| [`setMatrix`](#svgtransform-setmatrix) | method |  |
| [`setRotate`](#svgtransform-setrotate) | method |  |

<a id="svgtransform-constructor"></a>

#### `SVGTransform.constructor`

`method` | [src/shims/svg_dom.js:78](../../src/shims/svg_dom.js#L78)

```javascript
constructor(k, t, m, a, list) { if (k !== K.KEY) K.guard(k); tdata.set(this, { t, m, a, list: list || null }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `t` |  |  |  |
| `m` |  |  |  |
| `a` |  |  |  |
| `list` |  |  |  |

*Calls:* [`SVGLength.constructor`](#svglength-constructor)

<a id="svgtransform-type"></a>

#### `SVGTransform.type`

`method` | [src/shims/svg_dom.js:79](../../src/shims/svg_dom.js#L79)

```javascript
get type() { return tdata.get(this).t; } get matrix() { return tdata.get(this).m; } get angle() { return tdata.get(this).a; }
```

**Returns:** `get`

*Calls:* [`matrix`](src.css_expand_fx.c.md#matrix)

<a id="svgtransform-setmatrix"></a>

#### `SVGTransform.setMatrix`

`method` | [src/shims/svg_dom.js:80](../../src/shims/svg_dom.js#L80)

```javascript
setMatrix(m) { set(this, 1, new g.DOMMatrix(m), 0); } setTranslate(x, y) { set(this, 2, I().translate(+x, +y), 0); } setScale(x, y) { set(this, 3, I().scale(+x, +y), 0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i)

<a id="svgtransform-setrotate"></a>

#### `SVGTransform.setRotate`

`method` | [src/shims/svg_dom.js:81](../../src/shims/svg_dom.js#L81)

```javascript
setRotate(a, x, y) { set(this, 4, I().translate(+x, +y).rotate(+a).translate(-x, -y), +a); } setSkewX(a) { set(this, 5, I().skewX(+a), +a); } setSkewY(a) { set(this, 6, I().skewY(+a), +a); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `x` |  |  |  |
| `y` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i)

---

<a id="svgtransformlist"></a>

### `SVGTransformList`

`class` | [src/shims/svg_dom.js:94](../../src/shims/svg_dom.js#L94)

```javascript
class SVGTransformList
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#svgtransformlist-constructor) | method | e; #attr; #seen = null; #l = []; |
| [`numberOfItems`](#svgtransformlist-numberofitems) | method | read() { const v = this.#e.getAttribute(this.#attr) \|\| ''; if (v !== this.#seen) { this.#seen = v; this.#l = transforms(v).map(t => new SVGTransform(K.KEY... |
| [`clear`](#svgtransformlist-clear) | method |  |
| [`initialize`](#svgtransformlist-initialize) | method |  |
| [`getItem`](#svgtransformlist-getitem) | method |  |
| [`insertItemBefore`](#svgtransformlist-insertitembefore) | method |  |
| [`replaceItem`](#svgtransformlist-replaceitem) | method |  |
| [`removeItem`](#svgtransformlist-removeitem) | method |  |
| [`appendItem`](#svgtransformlist-appenditem) | method |  |
| [`createSVGTransformFromMatrix`](#svgtransformlist-createsvgtransformfrommatrix) | method |  |
| [`consolidate`](#svgtransformlist-consolidate) | method |  |

<a id="svgtransformlist-constructor"></a>

#### `SVGTransformList.constructor`

`method` | [src/shims/svg_dom.js:96](../../src/shims/svg_dom.js#L96)

```javascript
constructor(k, e, attr) { K.guard(k); this.#e = e; this.#attr = attr; }
```

e; #attr; #seen = null; #l = [];

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `e` |  |  |  |
| `attr` |  |  |  |

*Calls:* [`SVGLength.constructor`](#svglength-constructor)

<a id="svgtransformlist-numberofitems"></a>

#### `SVGTransformList.numberOfItems`

`method` | [src/shims/svg_dom.js:100](../../src/shims/svg_dom.js#L100)

```javascript
get numberOfItems() { return this.#read().length; } get length() { return this.#read().length; }
```

read() { const v = this.#e.getAttribute(this.#attr) || ''; if (v !== this.#seen) { this.#seen = v; this.#l = transforms(v).map(t => new SVGTransform(K.KEY, t[0], t[1], t[2], () => this.#write())); } return this.#l; } write() { const v = this.#l.map(str).join(' '); this.#seen = v; if (v) this.#e.setAttribute(this.#attr, v); else this.#e.removeAttribute(this.#attr); } own(t) { const s = tdata.get(t); return new SVGTransform(K.KEY, s.t, s.m, s.a, () => this.#write()); }

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`length`](#length)

*Called by:* [`SVGPointList.numberOfItems`](#svgpointlist-numberofitems), [`SVGStringList.length`](#svgstringlist-length)

<a id="svgtransformlist-clear"></a>

#### `SVGTransformList.clear`

`method` | [src/shims/svg_dom.js:101](../../src/shims/svg_dom.js#L101)

```javascript
clear() { this.#read(); this.#l = []; this.#write(); }
```

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`SVGPointList.clear`](#svgpointlist-clear), [`SVGStringList.clear`](#svgstringlist-clear)

<a id="svgtransformlist-initialize"></a>

#### `SVGTransformList.initialize`

`method` | [src/shims/svg_dom.js:102](../../src/shims/svg_dom.js#L102)

```javascript
initialize(t) { this.#read(); this.#l = [this.#own(t)]; this.#write(); return this.#l[0]; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`own`](#own)

*Called by:* [`SVGPointList.clear`](#svgpointlist-clear)

<a id="svgtransformlist-getitem"></a>

#### `SVGTransformList.getItem`

`method` | [src/shims/svg_dom.js:103](../../src/shims/svg_dom.js#L103)

```javascript
getItem(i) { const l = this.#read(); if (!(i >= 0 && i < l.length)) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return l[i]; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`SVGPointList.getItem`](#svgpointlist-getitem), [`SVGStringList.getItem`](#svgstringlist-getitem), [`SVGTransformList.removeItem`](#svgtransformlist-removeitem), [`SVGTransformList.replaceItem`](#svgtransformlist-replaceitem)

<a id="svgtransformlist-insertitembefore"></a>

#### `SVGTransformList.insertItemBefore`

`method` | [src/shims/svg_dom.js:104](../../src/shims/svg_dom.js#L104)

```javascript
insertItemBefore(t, i) { const l = this.#read(), o = this.#own(t); l.splice(Math.min(i, l.length), 0, o); this.#write(); return o; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |
| `i` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`own`](#own)

*Called by:* [`SVGPointList.insertItemBefore`](#svgpointlist-insertitembefore)

<a id="svgtransformlist-replaceitem"></a>

#### `SVGTransformList.replaceItem`

`method` | [src/shims/svg_dom.js:105](../../src/shims/svg_dom.js#L105)

```javascript
replaceItem(t, i) { this.getItem(i); const o = this.#own(t); this.#l[i] = o; this.#write(); return o; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |
| `i` |  |  |  |

*Calls:* [`SVGTransformList.getItem`](#svgtransformlist-getitem), [`own`](#own)

*Called by:* [`SVGPointList.replaceItem`](#svgpointlist-replaceitem)

<a id="svgtransformlist-removeitem"></a>

#### `SVGTransformList.removeItem`

`method` | [src/shims/svg_dom.js:106](../../src/shims/svg_dom.js#L106)

```javascript
removeItem(i) { const o = this.getItem(i); this.#l.splice(i, 1); this.#write(); return o; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`SVGTransformList.getItem`](#svgtransformlist-getitem)

*Called by:* [`SVGPointList.removeItem`](#svgpointlist-removeitem)

<a id="svgtransformlist-appenditem"></a>

#### `SVGTransformList.appendItem`

`method` | [src/shims/svg_dom.js:107](../../src/shims/svg_dom.js#L107)

```javascript
appendItem(t) { const l = this.#read(), o = this.#own(t); l.push(o); this.#write(); return o; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`own`](#own)

*Called by:* [`SVGPointList.appendItem`](#svgpointlist-appenditem), [`SVGStringList.appendItem`](#svgstringlist-appenditem)

<a id="svgtransformlist-createsvgtransformfrommatrix"></a>

#### `SVGTransformList.createSVGTransformFromMatrix`

`method` | [src/shims/svg_dom.js:108](../../src/shims/svg_dom.js#L108)

```javascript
createSVGTransformFromMatrix(m) { return new SVGTransform(K.KEY, 1, new g.DOMMatrix(m), 0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` |  |  |  |

*Calls:* [`SVGTransform`](#svgtransform)

*Called by:* [`createSVGTransform`](#createsvgtransform)

<a id="svgtransformlist-consolidate"></a>

#### `SVGTransformList.consolidate`

`method` | [src/shims/svg_dom.js:109](../../src/shims/svg_dom.js#L109)

```javascript
consolidate() { const l = this.#read(); if (!l.length) return null; let m = I(); for (const t of l) m = m.multiply(tdata.get(t).m); this.#l = [new SVGTransform(K.KEY, 1, m, 0, () => this.#write())]; this.#write(); return this.#l[0]; }
```

*Calls:* [`I`](src.js_webaudio.c.md#i), [`read`](src.shims.dom_more.js.md#read), [`SVGTransform`](#svgtransform)

---

<a id="svgpointlist"></a>

### `SVGPointList`

`class` | [src/shims/svg_dom.js:227](../../src/shims/svg_dom.js#L227)

```javascript
class SVGPointList
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`numberOfItems`](#svgpointlist-numberofitems) | method | e; constructor(k, e) { K.guard(k); this.#e = e; } put(l) { this.#e.setAttribute('points', l.map(p => p.join(',')).join(' ')); } |
| [`clear`](#svgpointlist-clear) | method |  |
| [`getItem`](#svgpointlist-getitem) | method |  |
| [`appendItem`](#svgpointlist-appenditem) | method |  |
| [`insertItemBefore`](#svgpointlist-insertitembefore) | method |  |
| [`replaceItem`](#svgpointlist-replaceitem) | method |  |
| [`removeItem`](#svgpointlist-removeitem) | method |  |

<a id="svgpointlist-numberofitems"></a>

#### `SVGPointList.numberOfItems`

`method` | [src/shims/svg_dom.js:230](../../src/shims/svg_dom.js#L230)

```javascript
get numberOfItems() { return points(this.#e).length; } get length() { return points(this.#e).length; }
```

e; constructor(k, e) { K.guard(k); this.#e = e; } put(l) { this.#e.setAttribute('points', l.map(p => p.join(',')).join(' ')); }

**Returns:** `get`

*Calls:* [`SVGTransformList.numberOfItems`](#svgtransformlist-numberofitems), [`length`](#length)

<a id="svgpointlist-clear"></a>

#### `SVGPointList.clear`

`method` | [src/shims/svg_dom.js:231](../../src/shims/svg_dom.js#L231)

```javascript
clear() { this.#put([]); } initialize(p) { this.#put([[p.x, p.y]]); return p; }
```

*Calls:* [`SVGTransformList.clear`](#svgtransformlist-clear), [`SVGTransformList.initialize`](#svgtransformlist-initialize)

<a id="svgpointlist-getitem"></a>

#### `SVGPointList.getItem`

`method` | [src/shims/svg_dom.js:232](../../src/shims/svg_dom.js#L232)

```javascript
getItem(i) { const p = points(this.#e)[i]; if (!p) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return new g.DOMPoint(p[0], p[1]); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`SVGTransformList.getItem`](#svgtransformlist-getitem)

<a id="svgpointlist-appenditem"></a>

#### `SVGPointList.appendItem`

`method` | [src/shims/svg_dom.js:233](../../src/shims/svg_dom.js#L233)

```javascript
appendItem(p) { this.#put(points(this.#e).concat([[p.x, p.y]])); return p; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |

*Calls:* [`SVGTransformList.appendItem`](#svgtransformlist-appenditem)

<a id="svgpointlist-insertitembefore"></a>

#### `SVGPointList.insertItemBefore`

`method` | [src/shims/svg_dom.js:234](../../src/shims/svg_dom.js#L234)

```javascript
insertItemBefore(p, i) { const l = points(this.#e); l.splice(i, 0, [p.x, p.y]); this.#put(l); return p; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `i` |  |  |  |

*Calls:* [`SVGTransformList.insertItemBefore`](#svgtransformlist-insertitembefore)

<a id="svgpointlist-replaceitem"></a>

#### `SVGPointList.replaceItem`

`method` | [src/shims/svg_dom.js:235](../../src/shims/svg_dom.js#L235)

```javascript
replaceItem(p, i) { this.getItem(i); const l = points(this.#e); l[i] = [p.x, p.y]; this.#put(l); return p; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `i` |  |  |  |

*Calls:* [`SVGTransformList.replaceItem`](#svgtransformlist-replaceitem)

<a id="svgpointlist-removeitem"></a>

#### `SVGPointList.removeItem`

`method` | [src/shims/svg_dom.js:236](../../src/shims/svg_dom.js#L236)

```javascript
removeItem(i) { const o = this.getItem(i), l = points(this.#e); l.splice(i, 1); this.#put(l); return o; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`SVGTransformList.removeItem`](#svgtransformlist-removeitem)

---

<a id="svgstringlist"></a>

### `SVGStringList`

`class` | [src/shims/svg_dom.js:269](../../src/shims/svg_dom.js#L269)

```javascript
class SVGStringList
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`length`](#svgstringlist-length) | method | e; #a; constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; } get() { return String(this.#e.getAttribute(this.#a) \|\|... |
| [`getItem`](#svgstringlist-getitem) | method |  |
| [`appendItem`](#svgstringlist-appenditem) | method |  |
| [`clear`](#svgstringlist-clear) | method |  |

<a id="svgstringlist-length"></a>

#### `SVGStringList.length`

`method` | [src/shims/svg_dom.js:272](../../src/shims/svg_dom.js#L272)

```javascript
get length() { return this.#get().length; } get numberOfItems() { return this.#get().length; }
```

e; #a; constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; } get() { return String(this.#e.getAttribute(this.#a) || '').split(/[\s,]+/).filter(Boolean); }

**Returns:** `get`

*Calls:* [`SVGTransformList.numberOfItems`](#svgtransformlist-numberofitems), [`length`](#length)

<a id="svgstringlist-getitem"></a>

#### `SVGStringList.getItem`

`method` | [src/shims/svg_dom.js:273](../../src/shims/svg_dom.js#L273)

```javascript
getItem(i) { const v = this.#get()[i]; if (v === undefined) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return v; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`SVGTransformList.getItem`](#svgtransformlist-getitem)

<a id="svgstringlist-appenditem"></a>

#### `SVGStringList.appendItem`

`method` | [src/shims/svg_dom.js:274](../../src/shims/svg_dom.js#L274)

```javascript
appendItem(v) { this.#e.setAttribute(this.#a, this.#get().concat(String(v)).join(' ')); return String(v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`SVGTransformList.appendItem`](#svgtransformlist-appenditem)

<a id="svgstringlist-clear"></a>

#### `SVGStringList.clear`

`method` | [src/shims/svg_dom.js:275](../../src/shims/svg_dom.js#L275)

```javascript
clear() { this.#e.setAttribute(this.#a, ''); }
```

*Calls:* [`SVGTransformList.clear`](#svgtransformlist-clear)

---

## Functions

<a id="link"></a>

### `link`

`function` `const` | [src/shims/svg_dom.js:11](../../src/shims/svg_dom.js#L11)

```javascript
const link = (p, q) => { if (Object.getPrototypeOf(p) !== q) Object.setPrototypeOf(p, q); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `q` |  |  |  |

*Called by:* [`shared`](src.shims.svg_attrs.js.md#shared)

---

<a id="viewport"></a>

### `viewport`

`function` | [src/shims/svg_dom.js:22](../../src/shims/svg_dom.js#L22)

```javascript
function viewport(e) { const s = e.localName === 'svg' && !outer(e) ? null : outer(e); if (!s) { const r = e.getBoundingClientRect(); return [r.width, r.height]; } const v = box(s); return v ? [v[2], v[3]] : [size(s, 'width'), size(s, 'height')]; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Called by:* [`length`](#length)

---

<a id="length"></a>

### `length`

`function` | [src/shims/svg_dom.js:24](../../src/shims/svg_dom.js#L24)

```javascript
function length(e, attr, dim, dflt)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `attr` |  |  |  |
| `dim` |  |  |  |
| `dflt` |  |  |  |

*Calls:* [`viewport`](#viewport), [`parse`](src.shims.tracks.js.md#parse)

*Called by:* [`L`](#l), [`SVGLength.value`](#svglength-value), [`SVGPointList.numberOfItems`](#svgpointlist-numberofitems), [`SVGStringList.length`](#svgstringlist-length), [`SVGTransformList.numberOfItems`](#svgtransformlist-numberofitems), [`bounds`](#bounds), [`ctm`](#ctm), [`measure`](#measure), [`size`](#size), [`textBox`](#textbox)

---

<a id="size"></a>

### `size`

`function` `const` | [src/shims/svg_dom.js:29](../../src/shims/svg_dom.js#L29)

```javascript
const size = (s, k) => { const v = s.getAttribute(k); if (v !== null && !/%/.test(v)) return length(s, k, k === 'width' ? 'x' : 'y', '0'); const r = s.getBoundingClientRect(); return r[k]; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `k` |  |  |  |

*Calls:* [`length`](#length)

*Called by:* [`fit`](#fit)

---

<a id="once"></a>

### `once`

`function` `const` | [src/shims/svg_dom.js:50](../../src/shims/svg_dom.js#L50)

```javascript
const once = (e, k, make) => { let m = cache.get(e); if (!m) cache.set(e, m = {}); return m[k] || (m[k] = make()); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `k` |  |  |  |
| `make` |  |  |  |

*Called by:* [`lengths`](#lengths), [`pathLength`](#pathlength), [`preserveAspectRatio`](#preserveaspectratio), [`text`](#text), [`tlist`](#tlist), [`viewBox`](#viewbox)

---

<a id="lengths"></a>

### `lengths`

`function` `const` | [src/shims/svg_dom.js:51](../../src/shims/svg_dom.js#L51)

```javascript
const lengths = (p, spec) => { for (const s of spec.split(' ')) { const [k, dim, dflt] = s.split(':'); K.mix(p, { get [k]() { return once(this, k, () => { const l = new SVGLength(K.KEY, this, k, dim, dflt || '0'); return pair.Length(() => l); }); } }); } };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `spec` |  |  |  |

*Calls:* [`SVGLength`](#svglength), [`once`](#once)

---

<a id="text"></a>

### `text`

`function` `const` | [src/shims/svg_dom.js:56](../../src/shims/svg_dom.js#L56)

```javascript
const text = (k, a) => ({ get [k]() { return once(this, k, () => pair.String(() => { const v = this.getAttribute(a); return v === null ? a === 'href' ? this.getAttribute('xlink:href') || '' : '' : v; }, v => this.setAttribute(a, String(v)))); } });
```

svg_attrs.js

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `a` |  |  |  |

*Calls:* [`once`](#once)

---

<a id="box"></a>

### `box`

`function` | [src/shims/svg_dom.js:63](../../src/shims/svg_dom.js#L63)

```javascript
function box(e) { const n = String(e.getAttribute('viewBox') || '').trim().split(/[\s,]+/).map(Number); return n.length === 4 && n.every(isFinite) ? n : null; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Called by:* [`fit`](#fit)

---

<a id="ratio"></a>

### `ratio`

`function` | [src/shims/svg_dom.js:65](../../src/shims/svg_dom.js#L65)

```javascript
function ratio(e) { const p = K.lc(e.getAttribute('preserveAspectRatio') || 'xMidYMid meet').trim().split(/\s+/); return { align: Math.max(0, ALIGN.indexOf(p[0])), slice: p[1] === 'slice' }; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Called by:* [`image_display_size`](gui.bui_load.c.md#image_display_size), [`fit`](#fit)

---

<a id="m"></a>

### `M`

`function` `const` | [src/shims/svg_dom.js:74](../../src/shims/svg_dom.js#L74)

```javascript
const M = (a, b, c, e, f, h) => new g.DOMMatrix([a, b, c, e, f, h]), I = () => new g.DOMMatrix();
```

---- transforms ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `c` |  |  |  |
| `e` |  |  |  |
| `f` |  |  |  |
| `h` |  |  |  |

*Called by:* [`fit`](#fit), [`transforms`](#transforms)

---

<a id="set"></a>

### `set`

`function` | [src/shims/svg_dom.js:84](../../src/shims/svg_dom.js#L84)

```javascript
function set(o, t, m, a) { const s = tdata.get(o); s.t = t; s.m = m; s.a = a; if (s.list) s.list(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `t` |  |  |  |
| `m` |  |  |  |
| `a` |  |  |  |

---

<a id="transforms"></a>

### `transforms`

`function` | [src/shims/svg_dom.js:85](../../src/shims/svg_dom.js#L85)

```javascript
function transforms(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i), [`M`](#m)

---

<a id="tlist"></a>

### `tlist`

`function` `const` | [src/shims/svg_dom.js:113](../../src/shims/svg_dom.js#L113)

```javascript
const tlist = (p, k, attr) => K.mix(p, { get [k]() { return once(this, k, () => { const l = new SVGTransformList(K.KEY, this, attr); return pair.TransformList(() => l); }); } });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `k` |  |  |  |
| `attr` |  |  |  |

*Calls:* [`SVGTransformList`](#svgtransformlist), [`once`](#once)

---

<a id="own"></a>

### `own`

`function` | [src/shims/svg_dom.js:116](../../src/shims/svg_dom.js#L116)

```javascript
function own(e) { let m = I(); for (const t of transforms(e.getAttribute('transform'))) m = m.multiply(t[1]); return m; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i)

*Called by:* [`SVGTransformList.appendItem`](#svgtransformlist-appenditem), [`SVGTransformList.initialize`](#svgtransformlist-initialize), [`SVGTransformList.insertItemBefore`](#svgtransformlist-insertitembefore), [`SVGTransformList.replaceItem`](#svgtransformlist-replaceitem), [`bounds`](#bounds), [`ctm`](#ctm)

---

<a id="fit"></a>

### `fit`

`function` | [src/shims/svg_dom.js:117](../../src/shims/svg_dom.js#L117)

```javascript
function fit(e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i), [`M`](#m), [`box`](#box), [`ratio`](#ratio), [`size`](#size)

*Called by:* [`ctm`](#ctm)

---

<a id="ctm"></a>

### `ctm`

`function` | [src/shims/svg_dom.js:123](../../src/shims/svg_dom.js#L123)

```javascript
function ctm(e, screen)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `screen` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i), [`fit`](#fit), [`length`](#length), [`own`](#own)

---

<a id="arc"></a>

### `arc`

`function` | [src/shims/svg_dom.js:135](../../src/shims/svg_dom.js#L135)

```javascript
function arc(out, x0, y0, rx, ry, phi, large, sweep, x, y)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` |  |  |  |
| `x0` |  |  |  |
| `y0` |  |  |  |
| `rx` |  |  |  |
| `ry` |  |  |  |
| `phi` |  |  |  |
| `large` |  |  |  |
| `sweep` |  |  |  |
| `x` |  |  |  |
| `y` |  |  |  |

*Called by:* [`flatten`](#flatten)

---

<a id="k"></a>

### `k`

`function` `const` | [src/shims/svg_dom.js:139](../../src/shims/svg_dom.js#L139)

```javascript
const k = (large === sweep ? -1 : 1) * Math.sqrt(Math.max(0, (rx * rx * ry * ry - rx * rx * Y * Y - ry * ry * X * X) / (rx * rx * Y * Y + ry * ry * X * X))), cX = k * rx * Y / ry, cY = -k * ry * X / rx;
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `large` |  | `== sweep ? -1 : 1` |  |

---

<a id="flatten"></a>

### `flatten`

`function` | [src/shims/svg_dom.js:145](../../src/shims/svg_dom.js#L145)

```javascript
function flatten(ds)
```

A path as polylines, one per subpath.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ds` |  |  |  |

*Calls:* [`arc`](#arc), [`cubic`](#cubic), [`quad`](#quad), [`to`](#to)

*Called by:* [`outline`](#outline)

---

<a id="to"></a>

### `to`

`function` `const` | [src/shims/svg_dom.js:157](../../src/shims/svg_dom.js#L157)

```javascript
const to = (X, Y) => { if (!cur) { cur = [[x, y]]; subs.push(cur); } cur.push([X, Y]); x = X; y = Y; total++; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `X` |  |  |  |
| `Y` |  |  |  |

*Called by:* [`cubic`](#cubic), [`flatten`](#flatten), [`quad`](#quad)

---

<a id="cubic"></a>

### `cubic`

`function` `const` | [src/shims/svg_dom.js:158](../../src/shims/svg_dom.js#L158)

```javascript
const cubic = (a, b, c, e, X, Y) => { const x0 = x, y0 = y; for (let i = 1; i <= STEPS; i++) { const t = i / STEPS, u = 1 - t; to(u * u * u * x0 + 3 * u * u * t * a + 3 * u * t * t * c + t * t * t * X, u * u * u * y0 + 3 * u * u * t * b + 3 * u * t * t * e + t * t * t * Y); } x = X; y = Y; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `c` |  |  |  |
| `e` |  |  |  |
| `X` |  |  |  |
| `Y` |  |  |  |

*Calls:* [`to`](#to)

*Called by:* [`flatten`](#flatten)

---

<a id="quad"></a>

### `quad`

`function` `const` | [src/shims/svg_dom.js:159](../../src/shims/svg_dom.js#L159)

```javascript
const quad = (a, b, X, Y) => { const x0 = x, y0 = y; for (let i = 1; i <= STEPS; i++) { const t = i / STEPS, u = 1 - t; to(u * u * x0 + 2 * u * t * a + t * t * X, u * u * y0 + 2 * u * t * b + t * t * Y); } x = X; y = Y; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `X` |  |  |  |
| `Y` |  |  |  |

*Calls:* [`to`](#to)

*Called by:* [`flatten`](#flatten)

---

<a id="n"></a>

### `n`

`function` `const` | [src/shims/svg_dom.js:177](../../src/shims/svg_dom.js#L177)

```javascript
const points = e => { const n = (String(e.getAttribute('points') || '').match(/[-+]?(?:\d+\.?\d*|\.\d+)(?:e[-+]?\d+)?/gi) || []).map(Number), o = []; for (let i = 0; i + 1 < n.length; i += 2) o.push([n[i], n[i + 1]]); return o; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `String(e.getAttribute('points') || '').match(/[-+]?(?` | `\d+\.?\d*\|\.\d+)(?:e[-+]?\d+)?/gi) \|\| []` |  |  |

**Returns:** `co`

---

<a id="ring"></a>

### `ring`

`function` `const` | [src/shims/svg_dom.js:178](../../src/shims/svg_dom.js#L178)

```javascript
const ring = (cx, cy, rx, ry) => { const o = [], N = 256; for (let i = 0; i <= N; i++) { const a = 2 * Math.PI * i / N; o.push([cx + rx * Math.cos(a), cy + ry * Math.sin(a)]); } return [o]; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cx` |  |  |  |
| `cy` |  |  |  |
| `rx` |  |  |  |
| `ry` |  |  |  |

*Called by:* [`outline`](#outline)

---

<a id="outline"></a>

### `outline`

`function` | [src/shims/svg_dom.js:179](../../src/shims/svg_dom.js#L179)

```javascript
function outline(e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`L`](#l), [`flatten`](#flatten), [`ring`](#ring)

*Called by:* [`bounds`](#bounds), [`getPointAtLength`](#getpointatlength), [`isPointInFill`](#ispointinfill), [`measure`](#measure), [`w`](#w)

---

<a id="l"></a>

### `L`

`function` `const` | [src/shims/svg_dom.js:180](../../src/shims/svg_dom.js#L180)

```javascript
const L = (a, dim, v) => length(e, a, dim, v || '0');
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `dim` |  |  |  |
| `v` |  |  |  |

*Calls:* [`length`](#length)

*Called by:* [`outline`](#outline)

---

<a id="join"></a>

### `join`

`function` `const` | [src/shims/svg_dom.js:192](../../src/shims/svg_dom.js#L192)

```javascript
const join = (r, x, y) => { if (!r) return [x, y, x, y]; if (x < r[0]) r[0] = x; if (y < r[1]) r[1] = y; if (x > r[2]) r[2] = x; if (y > r[3]) r[3] = y; return r; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `x` |  |  |  |
| `y` |  |  |  |

*Called by:* [`bounds`](#bounds)

---

<a id="textbox"></a>

### `textBox`

`function` | [src/shims/svg_dom.js:195](../../src/shims/svg_dom.js#L195)

```javascript
function textBox(e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`length`](#length)

*Called by:* [`bounds`](#bounds), [`getNumberOfChars`](#getnumberofchars)

---

<a id="bounds"></a>

### `bounds`

`function` | [src/shims/svg_dom.js:202](../../src/shims/svg_dom.js#L202)

```javascript
function bounds(e, depth)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `depth` |  |  |  |

*Calls:* [`I`](src.js_webaudio.c.md#i), [`join`](#join), [`length`](#length), [`outline`](#outline), [`own`](#own), [`textBox`](#textbox)

---

<a id="step"></a>

### `step`

`function` `const` | [src/shims/svg_dom.js:215](../../src/shims/svg_dom.js#L215)

```javascript
const step = (a, b) => Math.hypot(b[0] - a[0], b[1] - a[1]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |

*Called by:* [`getPointAtLength`](#getpointatlength), [`measure`](#measure), [`w`](#w)

---

<a id="measure"></a>

### `measure`

`function` | [src/shims/svg_dom.js:216](../../src/shims/svg_dom.js#L216)

```javascript
function measure(e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`length`](#length), [`outline`](#outline), [`step`](#step)

*Called by:* [`getTotalLength`](#gettotallength)

---

<a id="even"></a>

### `even`

`function` | [src/shims/svg_dom.js:224](../../src/shims/svg_dom.js#L224)

```javascript
isPointInFill(q) { let w = 0; const even = (this.getAttribute('fill-rule') || '') === 'evenodd'; for (const p of outline(this)) for (let i = 0; i < p.length; i++) { const a = p[i], b = p[(i + 1) % p.length]; if ((a[1] <= q.y) !== (b[1] <= q.y) && q.x < a[0] + (q.y - a[1]) * (b[0] - a[0]) / (b[1] - a[1])) w += a[1] < b[1] ? 1 : -1; } return even ? (w & 1) === 1 : w !== 0; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `rule` | `this.getAttribute('fill- ') \|\| ''` |  |  |

**Returns:** `isPointInFill(q) { w = 0;`

---

<a id="w"></a>

### `w`

`function` | [src/shims/svg_dom.js:225](../../src/shims/svg_dom.js#L225)

```javascript
isPointInStroke(q) { const w = (parseFloat(g.getComputedStyle(this).strokeWidth) || 1) / 2; for (const p of outline(this)) for (let i = 1; i < p.length; i++) { const a = p[i - 1], b = p[i], l = step(a, b) || 1, t = Math.max(0, Math.min(1, ((q.x - a[0]) * (b[0] - a[0]) + (q.y - a[1]) * (b[1] - a[1])) / (l * l))); if (Math.hypot(q.x - a[0] - t * (b[0] - a[0]), q.y - a[1] - t * (b[1] - a[1])) <= w) return true; } return false; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `strokeWidth` | `parseFloat(g.getComputedStyle(this). ) \|\| 1` |  |  |

**Returns:** `isPointInStroke(q) {`

*Calls:* [`isPointInStroke`](#ispointinstroke), [`outline`](#outline), [`step`](#step)

*Called by:* [`mw_write_rep`](src.mse_wire.c.md#mw_write_rep), [`mw_write_req`](src.mse_wire.c.md#mw_write_req)

---

<a id="iface0"></a>

### `iface0`

`function` | [src/shims/svg_dom.js:254](../../src/shims/svg_dom.js#L254)

```javascript
function iface0(n) { if (typeof g[n] !== 'function') { const F = { [n]: function () { throw new TypeError('Illegal constructor.'); } }[n]; Object.defineProperty(g, n, { value: F, writable: true, configurable: true }); } return g[n].prototype; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function)

---

## Other Members

<a id="viewbox"></a>

### `viewBox`

`method` | [src/shims/svg_dom.js:69](../../src/shims/svg_dom.js#L69)

```javascript
get viewBox() { return once(this, 'viewBox', () => { const r = new SVGRect(K.KEY, this); return pair.Rect(() => r); }); },
```

**Returns:** `get`

*Calls:* [`SVGRect`](#svgrect), [`once`](#once)

---

<a id="preserveaspectratio"></a>

### `preserveAspectRatio`

`method` | [src/shims/svg_dom.js:70](../../src/shims/svg_dom.js#L70)

```javascript
get preserveAspectRatio() { return once(this, 'par', () => { const r = new SVGPreserveAspectRatio(K.KEY, this); return pair.PreserveAspectRatio(() => r); }); }
```

**Returns:** `get`

*Calls:* [`SVGPreserveAspectRatio`](#svgpreserveaspectratio), [`once`](#once)

---

<a id="pathlength"></a>

### `pathLength`

`method` | [src/shims/svg_dom.js:221](../../src/shims/svg_dom.js#L221)

```javascript
get pathLength() { return once(this, 'pathLength', () => pair.Number(() => +this.getAttribute('pathLength') || 0, v => this.setAttribute('pathLength', String(+v)))); },
```

**Returns:** `get`

*Calls:* [`once`](#once)

---

<a id="gettotallength"></a>

### `getTotalLength`

`method` | [src/shims/svg_dom.js:222](../../src/shims/svg_dom.js#L222)

```javascript
getTotalLength() { return measure(this); },
```

*Calls:* [`measure`](#measure)

---

<a id="getpointatlength"></a>

### `getPointAtLength`

`method` | [src/shims/svg_dom.js:223](../../src/shims/svg_dom.js#L223)

```javascript
getPointAtLength(at) { at = Math.max(0, +at || 0); let last = [0, 0]; for (const p of outline(this)) for (let i = 1; i < p.length; i++) { const n = step(p[i - 1], p[i]); last = p[i]; if (n && at <= n) return new g.DOMPoint(p[i - 1][0] + (p[i][0] - p[i - 1][0]) * at / n, p[i - 1][1] + (p[i][1] - p[i - 1][1]) * at / n); at -= n; } return new g.DOMPoint(last[0], last[1]); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `at` |  |  |  |

*Calls:* [`outline`](#outline), [`step`](#step)

---

<a id="ispointinfill"></a>

### `isPointInFill`

`method` | [src/shims/svg_dom.js:224](../../src/shims/svg_dom.js#L224)

```javascript
isPointInFill(q) { let w = 0; const even = (this.getAttribute('fill-rule') || '') === 'evenodd'; for (const p of outline(this)) for (let i = 0; i < p.length; i++) { const a = p[i], b = p[(i + 1) % p.length]; if ((a[1] <= q.y) !== (b[1] <= q.y) && q.x < a[0] + (q.y - a[1]) * (b[0] - a[0]) / (b[1] - a[1])) w += a[1] < b[1] ? 1 : -1; } return even ? (w & 1) === 1 : w !== 0; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` |  |  |  |

*Calls:* [`outline`](#outline)

---

<a id="ispointinstroke"></a>

### `isPointInStroke`

`method` | [src/shims/svg_dom.js:225](../../src/shims/svg_dom.js#L225)

```javascript
isPointInStroke(q) { const w = (parseFloat(g.getComputedStyle(this).strokeWidth) || 1) / 2; for (const p of outline(this)) for (let i = 1; i < p.length; i++) { const a = p[i - 1], b = p[i], l = step(a, b) || 1, t = Math.max(0, Math.min(1, ((q.x - a[0]) * (b[0] - a[0]) + (q.y - a[1]) * (b[1] - a[1])) / (l * l))); if (Math.hypot(q.x - a[0] - t * (b[0] - a[0]), q.y - a[1] - t * (b[1] - a[1])) <= w) return true; } return false; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` |  |  |  |

*Called by:* [`w`](#w)

---

<a id="getnumberofchars"></a>

### `getNumberOfChars`

`method` | [src/shims/svg_dom.js:242](../../src/shims/svg_dom.js#L242)

```javascript
getNumberOfChars() { return String(this.textContent || '').length; }, getComputedTextLength() { const b = textBox(this); return b ? b[2] - b[0] : 0; },
```

*Calls:* [`textBox`](#textbox)

---

<a id="getsubstringlength"></a>

### `getSubStringLength`

`method` | [src/shims/svg_dom.js:243](../../src/shims/svg_dom.js#L243)

```javascript
getSubStringLength(i, n) { const s = String(this.textContent || ''); return s.length ? this.getComputedTextLength() * s.substr(i, n).length / s.length : 0; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |
| `n` |  |  |  |

---

<a id="createsvgpoint"></a>

### `createSVGPoint`

`method` | [src/shims/svg_dom.js:247](../../src/shims/svg_dom.js#L247)

```javascript
createSVGPoint() { return new g.DOMPoint(0, 0); }, createSVGMatrix() { return I(); }, createSVGRect() { return new g.DOMRect(0, 0, 0, 0); }, createSVGNumber() { return { value: 0 }; },
```

*Calls:* [`I`](src.js_webaudio.c.md#i)

---

<a id="createsvglength"></a>

### `createSVGLength`

`method` | [src/shims/svg_dom.js:248](../../src/shims/svg_dom.js#L248)

```javascript
createSVGLength() { const e = d.createElementNS('http://www.w3.org/2000/svg', 'rect'); return new SVGLength(K.KEY, e, 'width', 'x', '0'); }, createSVGAngle() { return { unitType: 1, value: 0, valueInSpecifiedUnits: 0, valueAsString: '0' }; },
```

*Calls:* [`SVGLength`](#svglength)

---

<a id="createsvgtransform"></a>

### `createSVGTransform`

`method` | [src/shims/svg_dom.js:249](../../src/shims/svg_dom.js#L249)

```javascript
createSVGTransform() { return new SVGTransform(K.KEY, 1, I(), 0); }, createSVGTransformFromMatrix(m) { return new SVGTransform(K.KEY, 1, new g.DOMMatrix(m), 0); }, get currentTranslate() { return new g.DOMPoint(0, 0); }
```

*Calls:* [`I`](src.js_webaudio.c.md#i), [`SVGTransform`](#svgtransform), [`SVGTransformList.createSVGTransformFromMatrix`](#svgtransformlist-createsvgtransformfrommatrix)

---
