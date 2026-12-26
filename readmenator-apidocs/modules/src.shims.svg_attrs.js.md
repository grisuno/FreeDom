# `src/shims/svg_attrs.js`

> Source: [src/shims/svg_attrs.js:1](../../src/shims/svg_attrs.js#L1) | language `js` | coverage 17.9% | [API index](../index.md)

SVG attributes as their interfaces show them (spec/js_web.md 13): one table over the attributes, no state.

## Contents

- **Classes:** [`SVGNumber`](#svgnumber), [`SVGNumberList`](#svgnumberlist), [`SVGAngle`](#svgangle), [`SVGUnitTypes`](#svgunittypes)
- **Functions:** [`animated`](#animated), [`scalar`](#scalar), [`set`](#set), [`get2`](#get2), [`choice`](#choice), [`names`](#names), [`at`](#at), [`consts`](#consts), [`shared`](#shared), [`plain`](#plain)
- **Other Members:** [`at`](#at), [`crossOrigin`](#crossorigin), [`fetchPriority`](#fetchpriority), [`at`](#at)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class SVGNumber
    class SVGNumberList
    SVGNumberList : constructor()
    SVGNumberList : length()
    SVGNumberList : numberOfItems()
    SVGNumberList : clear()
    SVGNumberList : getItem()
    SVGNumberList : initialize()
    SVGNumberList : appendItem()
    SVGNumberList : insertItemBefore()
    SVGNumberList : replaceItem()
    SVGNumberList : removeItem()
    class SVGAngle
    SVGAngle : constructor()
    SVGAngle : unitType()
    SVGAngle : value()
    SVGAngle : value()
    SVGAngle : valueInSpecifiedUnits()
    SVGAngle : valueInSpecifiedUnits()
    SVGAngle : valueAsString()
    SVGAngle : valueAsString()
    SVGAngle : newValueSpecifiedUnits()
    SVGAngle : convertToSpecifiedUnits()
    class SVGUnitTypes
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_svg_attrs_js__SVGNumberList_getItem(["SVGNumberList.getItem"])
    n_src_shims_svg_attrs_js__SVGNumber(["SVGNumber"])
    n_src_shims_svg_attrs_js__at(["at"])
    n_src_shims_svg_attrs_js__SVGNumberList_initialize(["SVGNumberList.initialize"])
    n_src_shims_svg_attrs_js__SVGNumberList_appendItem(["SVGNumberList.appendItem"])
    n_src_shims_svg_attrs_js__SVGNumberList_insertItemBefore(["SVGNumberList.insertItemBefore"])
    n_src_shims_svg_attrs_js__SVGNumberList_replaceItem(["SVGNumberList.replaceItem"])
    n_src_shims_svg_attrs_js__SVGNumberList_removeItem(["SVGNumberList.removeItem"])
    n_src_shims_svg_attrs_js__SVGAngle_constructor(["SVGAngle.constructor"])
    n_src_shims_svg_attrs_js__SVGNumberList_constructor(["SVGNumberList.constructor"])
    n_src_shims_svg_attrs_js__SVGAngle_value_31(["SVGAngle.value"])
    n_src_shims_svg_attrs_js__SVGAngle_value(["SVGAngle.value"])
    n_src_shims_svg_attrs_js__SVGAngle_valueInSpecifiedUnits_33(["SVGAngle.valueInSpecifiedUnits"])
    n_src_shims_svg_attrs_js__SVGAngle_valueInSpecifiedUnits(["SVGAngle.valueInSpecifiedUnits"])
    n_src_shims_svg_attrs_js__SVGAngle_valueAsString_35(["SVGAngle.valueAsString"])
    n_src_shims_svg_attrs_js__SVGAngle_valueAsString(["SVGAngle.valueAsString"])
    n_src_shims_svg_attrs_js__SVGAngle_convertToSpecifiedUnits(["SVGAngle.convertToSpecifiedUnits"])
    n_src_shims_svg_attrs_js__SVGAngle_newValueSpecifiedUnits(["SVGAngle.newValueSpecifiedUnits"])
    n_src_shims_svg_attrs_js__scalar(["scalar"])
    n_src_shims_svg_attrs_js__SVGNumberList(["SVGNumberList"])
    n_src_shims_svg_attrs_js__animated(["animated"])
    n_src_shims_svg_attrs_js__set(["set"])
    n_src_shims_svg_attrs_js__get2(["get2"])
    n_src_shims_svg_attrs_js__choice(["choice"])
    n_src_shims_svg_attrs_js__consts(["consts"])
    n_src_shims_svg_attrs_js__names(["names"])
    n_src_shims_svg_attrs_js__at_81(["at"])
    n_src_shims_svg_attrs_js__shared(["shared"])
    n_src_shims_svg_attrs_js__at_127(["at"])
    n_src_shims_svg_attrs_js__SVGNumberList_length(["SVGNumberList.length"])
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_src_shims_svg_attrs_js__SVGNumberList_getItem --> n_src_shims_svg_attrs_js__SVGNumber
    n_src_shims_svg_attrs_js__SVGNumberList_getItem --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__SVGNumberList_initialize --> n_src_shims_svg_attrs_js__SVGNumberList_getItem
    n_src_shims_svg_attrs_js__SVGNumberList_appendItem --> n_src_shims_svg_attrs_js__SVGNumberList_getItem
    n_src_shims_svg_attrs_js__SVGNumberList_insertItemBefore --> n_src_shims_svg_attrs_js__SVGNumberList_getItem
    n_src_shims_svg_attrs_js__SVGNumberList_replaceItem --> n_src_shims_svg_attrs_js__SVGNumberList_getItem
    n_src_shims_svg_attrs_js__SVGNumberList_replaceItem --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__SVGNumberList_removeItem --> n_src_shims_svg_attrs_js__SVGNumber
    n_src_shims_svg_attrs_js__SVGNumberList_removeItem --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__SVGAngle_constructor --> n_src_shims_svg_attrs_js__SVGNumberList_constructor
    n_src_shims_svg_attrs_js__SVGAngle_value_31 --> n_src_shims_svg_attrs_js__SVGAngle_value
    n_src_shims_svg_attrs_js__SVGAngle_valueInSpecifiedUnits_33 --> n_src_shims_svg_attrs_js__SVGAngle_valueInSpecifiedUnits
    n_src_shims_svg_attrs_js__SVGAngle_valueAsString_35 --> n_src_shims_svg_attrs_js__SVGAngle_valueAsString
    n_src_shims_svg_attrs_js__SVGAngle_convertToSpecifiedUnits --> n_src_shims_svg_attrs_js__SVGAngle_newValueSpecifiedUnits
    n_src_shims_svg_attrs_js__scalar --> n_src_shims_svg_attrs_js__SVGNumberList
    n_src_shims_svg_attrs_js__scalar --> n_src_shims_svg_attrs_js__animated
    n_src_shims_svg_attrs_js__set --> n_src_shims_svg_attrs_js__get2
    n_src_shims_svg_attrs_js__choice --> n_src_shims_svg_attrs_js__animated
    n_src_shims_svg_attrs_js__consts --> n_src_shims_svg_attrs_js__names
    n_src_shims_svg_attrs_js__at_81 --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__shared --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__at_127 --> n_src_shims_svg_attrs_js__at
    n_src_shims_svg_attrs_js__SVGNumberList_length -.-> n_src_shims_dom_more_js__read
    n_src_shims_svg_attrs_js__SVGNumberList_getItem -.-> n_src_shims_dom_more_js__read
```

## Classes

<a id="svgnumber"></a>

### `SVGNumber`

`class` | [src/shims/svg_attrs.js:8](../../src/shims/svg_attrs.js#L8)

```javascript
class SVGNumber { #get; #set; constructor(k, get, set) { K.guard(k); this.#get = get; this.#set = set; } get value() { return this.#get(); } set value(v) { this.#set(+v); } }
```

---

<a id="svgnumberlist"></a>

### `SVGNumberList`

`class` | [src/shims/svg_attrs.js:9](../../src/shims/svg_attrs.js#L9)

```javascript
class SVGNumberList
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#svgnumberlist-constructor) | method | e; #a; |
| [`length`](#svgnumberlist-length) | method | read() { return String(this.#e.getAttribute(this.#a) \|\| '').trim().split(/[\s,]+/).map(parseFloat).filter(isFinite); } write(l) { this.#e.setAttribute(this.#a... |
| [`numberOfItems`](#svgnumberlist-numberofitems) | method |  |
| [`clear`](#svgnumberlist-clear) | method |  |
| [`getItem`](#svgnumberlist-getitem) | method |  |
| [`initialize`](#svgnumberlist-initialize) | method |  |
| [`appendItem`](#svgnumberlist-appenditem) | method |  |
| [`insertItemBefore`](#svgnumberlist-insertitembefore) | method |  |
| [`replaceItem`](#svgnumberlist-replaceitem) | method |  |
| [`removeItem`](#svgnumberlist-removeitem) | method |  |

<a id="svgnumberlist-constructor"></a>

#### `SVGNumberList.constructor`

`method` | [src/shims/svg_attrs.js:11](../../src/shims/svg_attrs.js#L11)

```javascript
constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; }
```

e; #a;

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `e` |  |  |  |
| `a` |  |  |  |

*Called by:* [`SVGAngle.constructor`](#svgangle-constructor)

<a id="svgnumberlist-length"></a>

#### `SVGNumberList.length`

`method` | [src/shims/svg_attrs.js:15](../../src/shims/svg_attrs.js#L15)

```javascript
get length() { return this.#read().length; }
```

read() { return String(this.#e.getAttribute(this.#a) || '').trim().split(/[\s,]+/).map(parseFloat).filter(isFinite); } write(l) { this.#e.setAttribute(this.#a, l.join(' ')); } at(i, n) { if (i >= n) throw K.err('IndexSizeError', 'Index or size is negative or greater than the allowed amount'); return i; }

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

<a id="svgnumberlist-numberofitems"></a>

#### `SVGNumberList.numberOfItems`

`method` | [src/shims/svg_attrs.js:16](../../src/shims/svg_attrs.js#L16)

```javascript
get numberOfItems() { return this.length; }
```

**Returns:** `get`

<a id="svgnumberlist-clear"></a>

#### `SVGNumberList.clear`

`method` | [src/shims/svg_attrs.js:17](../../src/shims/svg_attrs.js#L17)

```javascript
clear() { this.#write([]); }
```

<a id="svgnumberlist-getitem"></a>

#### `SVGNumberList.getItem`

`method` | [src/shims/svg_attrs.js:18](../../src/shims/svg_attrs.js#L18)

```javascript
getItem(index) { const i = this.#at(index >>> 0, this.length); return new SVGNumber(K.KEY, () => this.#read()[i] || 0, v => { const l = this.#read(); l[i] = v; this.#write(l); }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `index` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGNumber`](#svgnumber), [`at`](#at)

*Called by:* [`SVGNumberList.appendItem`](#svgnumberlist-appenditem), [`SVGNumberList.initialize`](#svgnumberlist-initialize), [`SVGNumberList.insertItemBefore`](#svgnumberlist-insertitembefore), [`SVGNumberList.replaceItem`](#svgnumberlist-replaceitem)

<a id="svgnumberlist-initialize"></a>

#### `SVGNumberList.initialize`

`method` | [src/shims/svg_attrs.js:19](../../src/shims/svg_attrs.js#L19)

```javascript
initialize(newItem) { this.#write([newItem.value]); return this.getItem(0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `newItem` |  |  |  |

*Calls:* [`SVGNumberList.getItem`](#svgnumberlist-getitem)

<a id="svgnumberlist-appenditem"></a>

#### `SVGNumberList.appendItem`

`method` | [src/shims/svg_attrs.js:20](../../src/shims/svg_attrs.js#L20)

```javascript
appendItem(newItem) { const l = this.#read(); l.push(newItem.value); this.#write(l); return this.getItem(l.length - 1); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `newItem` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGNumberList.getItem`](#svgnumberlist-getitem)

<a id="svgnumberlist-insertitembefore"></a>

#### `SVGNumberList.insertItemBefore`

`method` | [src/shims/svg_attrs.js:21](../../src/shims/svg_attrs.js#L21)

```javascript
insertItemBefore(newItem, index) { const l = this.#read(), i = Math.min(index >>> 0, l.length); l.splice(i, 0, newItem.value); this.#write(l); return this.getItem(i); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `newItem` |  |  |  |
| `index` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGNumberList.getItem`](#svgnumberlist-getitem)

<a id="svgnumberlist-replaceitem"></a>

#### `SVGNumberList.replaceItem`

`method` | [src/shims/svg_attrs.js:22](../../src/shims/svg_attrs.js#L22)

```javascript
replaceItem(newItem, index) { const l = this.#read(); l[this.#at(index >>> 0, l.length)] = newItem.value; this.#write(l); return this.getItem(index); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `newItem` |  |  |  |
| `index` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGNumberList.getItem`](#svgnumberlist-getitem), [`at`](#at)

<a id="svgnumberlist-removeitem"></a>

#### `SVGNumberList.removeItem`

`method` | [src/shims/svg_attrs.js:23](../../src/shims/svg_attrs.js#L23)

```javascript
removeItem(index) { const l = this.#read(), v = l.splice(this.#at(index >>> 0, l.length), 1)[0]; this.#write(l); return new SVGNumber(K.KEY, () => v, () => {}); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `index` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGNumber`](#svgnumber), [`at`](#at)

---

<a id="svgangle"></a>

### `SVGAngle`

`class` | [src/shims/svg_attrs.js:25](../../src/shims/svg_attrs.js#L25)

```javascript
class SVGAngle
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#svgangle-constructor) | method | e; #a; |
| [`unitType`](#svgangle-unittype) | method | read() { const m = /^\s*([-+]?[\d.]+(?:e[-+]?\d+)?)(deg\|grad\|rad)?\s*$/i.exec(this.#e.getAttribute(this.#a) \|\| ''); return m ? |
| [`value`](#svgangle-value) | method |  |
| [`value`](#svgangle-value) | method |  |
| [`valueInSpecifiedUnits`](#svgangle-valueinspecifiedunits) | method |  |
| [`valueInSpecifiedUnits`](#svgangle-valueinspecifiedunits) | method |  |
| [`valueAsString`](#svgangle-valueasstring) | method |  |
| [`valueAsString`](#svgangle-valueasstring) | method |  |
| [`newValueSpecifiedUnits`](#svgangle-newvaluespecifiedunits) | method |  |
| [`convertToSpecifiedUnits`](#svgangle-converttospecifiedunits) | method |  |

<a id="svgangle-constructor"></a>

#### `SVGAngle.constructor`

`method` | [src/shims/svg_attrs.js:27](../../src/shims/svg_attrs.js#L27)

```javascript
constructor(k, e, a) { K.guard(k); this.#e = e; this.#a = a; }
```

e; #a;

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `e` |  |  |  |
| `a` |  |  |  |

*Calls:* [`SVGNumberList.constructor`](#svgnumberlist-constructor)

<a id="svgangle-unittype"></a>

#### `SVGAngle.unitType`

`method` | [src/shims/svg_attrs.js:29](../../src/shims/svg_attrs.js#L29)

```javascript
get unitType() { return { '': 1, deg: 2, rad: 3, grad: 4 }[this.#read()[1]]; }
```

read() { const m = /^\s*([-+]?[\d.]+(?:e[-+]?\d+)?)(deg|grad|rad)?\s*$/i.exec(this.#e.getAttribute(this.#a) || ''); return m ?

[+m[1], K.lc(m[2] || '')] : [0, '']; }

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

<a id="svgangle-value"></a>

#### `SVGAngle.value`

`method` | [src/shims/svg_attrs.js:30](../../src/shims/svg_attrs.js#L30)

```javascript
get value() { const [v, u] = this.#read(); return u === 'rad' ? v * 180 / Math.PI : u === 'grad' ? v * 0.9 : v; }
```

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`SVGAngle.value`](#svgangle-value)

<a id="svgangle-value"></a>

#### `SVGAngle.value`

`method` | [src/shims/svg_attrs.js:31](../../src/shims/svg_attrs.js#L31)

```javascript
set value(v) { this.#e.setAttribute(this.#a, String(+v)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`SVGAngle.value`](#svgangle-value)

<a id="svgangle-valueinspecifiedunits"></a>

#### `SVGAngle.valueInSpecifiedUnits`

`method` | [src/shims/svg_attrs.js:32](../../src/shims/svg_attrs.js#L32)

```javascript
get valueInSpecifiedUnits() { return this.#read()[0]; }
```

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`SVGAngle.valueInSpecifiedUnits`](#svgangle-valueinspecifiedunits)

<a id="svgangle-valueinspecifiedunits"></a>

#### `SVGAngle.valueInSpecifiedUnits`

`method` | [src/shims/svg_attrs.js:33](../../src/shims/svg_attrs.js#L33)

```javascript
set valueInSpecifiedUnits(v) { this.#e.setAttribute(this.#a, +v + this.#read()[1]); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`SVGAngle.valueInSpecifiedUnits`](#svgangle-valueinspecifiedunits)

<a id="svgangle-valueasstring"></a>

#### `SVGAngle.valueAsString`

`method` | [src/shims/svg_attrs.js:34](../../src/shims/svg_attrs.js#L34)

```javascript
get valueAsString() { return this.#read().join(''); }
```

**Returns:** `get`

*Calls:* [`read`](src.shims.dom_more.js.md#read)

*Called by:* [`SVGAngle.valueAsString`](#svgangle-valueasstring)

<a id="svgangle-valueasstring"></a>

#### `SVGAngle.valueAsString`

`method` | [src/shims/svg_attrs.js:35](../../src/shims/svg_attrs.js#L35)

```javascript
set valueAsString(v) { this.#e.setAttribute(this.#a, String(v)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`SVGAngle.valueAsString`](#svgangle-valueasstring)

<a id="svgangle-newvaluespecifiedunits"></a>

#### `SVGAngle.newValueSpecifiedUnits`

`method` | [src/shims/svg_attrs.js:36](../../src/shims/svg_attrs.js#L36)

```javascript
newValueSpecifiedUnits(unitType, valueInSpecifiedUnits) { this.#e.setAttribute(this.#a, +valueInSpecifiedUnits + (['', '', 'deg', 'rad', 'grad'][unitType] || '')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unitType` |  |  |  |
| `valueInSpecifiedUnits` |  |  |  |

*Called by:* [`SVGAngle.convertToSpecifiedUnits`](#svgangle-converttospecifiedunits)

<a id="svgangle-converttospecifiedunits"></a>

#### `SVGAngle.convertToSpecifiedUnits`

`method` | [src/shims/svg_attrs.js:37](../../src/shims/svg_attrs.js#L37)

```javascript
convertToSpecifiedUnits(unitType) { const v = this.value; this.newValueSpecifiedUnits(unitType, unitType === 3 ? v * Math.PI / 180 : unitType === 4 ? v / 0.9 : v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `unitType` |  |  |  |

*Calls:* [`SVGAngle.newValueSpecifiedUnits`](#svgangle-newvaluespecifiedunits)

---

<a id="svgunittypes"></a>

### `SVGUnitTypes`

`class` | [src/shims/svg_attrs.js:110](../../src/shims/svg_attrs.js#L110)

```javascript
if (typeof g.SVGUnitTypes !== 'function') { class SVGUnitTypes { constructor(k) { K.guard(k); } } K.expose(SVGUnitTypes); K.constants(SVGUnitTypes, { SVG_UNIT_TYPE_UNKNOWN: 0, SVG_UNIT_TYPE_USERSPACEONUSE: 1, SVG_UNIT_TYPE_OBJECTBOUNDINGBOX: 2 }); }
```

---

## Functions

<a id="animated"></a>

### `animated`

`function` `const` | [src/shims/svg_attrs.js:42](../../src/shims/svg_attrs.js#L42)

```javascript
const animated = (p, k, make) => K.fill(p, { get [k]() { return once(this, '@' + k, () => make(this)); } });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `k` |  |  |  |
| `make` |  |  |  |

*Called by:* [`choice`](#choice), [`scalar`](#scalar)

---

<a id="scalar"></a>

### `scalar`

`function` | [src/shims/svg_attrs.js:44](../../src/shims/svg_attrs.js#L44)

```javascript
function scalar(p, kind, spec)
```

n number, i integer, b boolean, l number list, s string. part: which of the "x y" pair the attribute holds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `kind` |  |  |  |
| `spec` |  |  |  |

*Calls:* [`SVGNumberList`](#svgnumberlist), [`animated`](#animated)

---

<a id="set"></a>

### `set`

`function` `const` | [src/shims/svg_attrs.js:47](../../src/shims/svg_attrs.js#L47)

```javascript
const set = (e, v) => { if (part === undefined) { e.setAttribute(at, String(v)); return; } const l = [get2(e, 0), get2(e, 1)]; l[part] = v; e.setAttribute(at, l.join(' ')); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `v` |  |  |  |

*Calls:* [`get2`](#get2)

---

<a id="get2"></a>

### `get2`

`function` `const` | [src/shims/svg_attrs.js:48](../../src/shims/svg_attrs.js#L48)

```javascript
const get2 = (e, i) => { const v = String(e.getAttribute(at) || dflt).trim().split(/[\s,]+/); return +(v[i] === undefined ? v[0] : v[i]) || 0; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `i` |  |  |  |

*Called by:* [`set`](#set)

---

<a id="choice"></a>

### `choice`

`function` | [src/shims/svg_attrs.js:54](../../src/shims/svg_attrs.js#L54)

```javascript
function choice(p, spec)
```

An enumerated attribute answers its position (1-based) in the list of keywords; 0 is "unknown".

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `spec` |  |  |  |

*Calls:* [`animated`](#animated)

---

<a id="names"></a>

### `names`

`function` `const` | [src/shims/svg_attrs.js:59](../../src/shims/svg_attrs.js#L59)

```javascript
const names = (o, prefix, words) => ('UNKNOWN ' + words).split(' ').forEach((w, i) => { o[prefix + w] = i; });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `prefix` |  |  |  |
| `words` |  |  |  |

*Called by:* [`consts`](#consts)

---

<a id="at"></a>

### `at`

`function` `const` | [src/shims/svg_attrs.js:60](../../src/shims/svg_attrs.js#L60)

```javascript
const at = (tags, f) => tags.split(' ').forEach(t => { if (byTag[t]) f(byTag[t], t); });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `tags` |  |  |  |
| `f` |  |  |  |

*Called by:* [`SVGNumberList.getItem`](#svgnumberlist-getitem), [`SVGNumberList.removeItem`](#svgnumberlist-removeitem), [`SVGNumberList.replaceItem`](#svgnumberlist-replaceitem), [`at`](#at), [`at`](#at), [`shared`](#shared)

---

<a id="consts"></a>

### `consts`

`function` `const` | [src/shims/svg_attrs.js:61](../../src/shims/svg_attrs.js#L61)

```javascript
const consts = (iface, prefix, words) => { const C = g['SVG' + iface + 'Element'], o = {}; if (typeof C !== 'function') return; names(o, prefix, words); K.constants(C, o); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `iface` |  |  |  |
| `prefix` |  |  |  |
| `words` |  |  |  |

*Calls:* [`names`](#names)

---

<a id="shared"></a>

### `shared`

`function` `const` | [src/shims/svg_attrs.js:85](../../src/shims/svg_attrs.js#L85)

```javascript
const shared = (n, up, tags) => { const p = iface(n); link(p, up); at(tags, q => link(q, p)); return p; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `up` |  |  |  |
| `tags` |  |  |  |

*Calls:* [`at`](#at), [`link`](src.shims.svg_dom.js.md#link)

---

<a id="plain"></a>

### `plain`

`function` `const` | [src/shims/svg_attrs.js:119](../../src/shims/svg_attrs.js#L119)

```javascript
const plain = (kind, k) => { const a = K.lc(k); return kind === 'b' ? { get [k]() { return this.hasAttribute(a); }, set [k](v) { this.toggleAttribute(a, !!v); } } : { get [k]() { return this.getAttribute(a) || ''; }, set [k](v) { this.setAttribute(a, String(v)); } }; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` |  |  |  |
| `k` |  |  |  |

---

## Other Members

<a id="at"></a>

### `at`

`method` | [src/shims/svg_attrs.js:81](../../src/shims/svg_attrs.js#L81)

```javascript
at('fegaussianblur fedropshadow', p => K.fill(p, { setStdDeviation(stdDeviationX, stdDeviationY) { this.setAttribute('stdDeviation', +stdDeviationX + ' ' + +stdDeviationY); } }));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fedropshadow` | `'fegaussianblur '` |  |  |
| `stdDeviationY` | `p => K.fill(p, { setStdDeviation(stdDeviationX, stdDeviationY) { this.setAttribute('stdDeviation', +stdDeviationX + ' ' + + ); } })` |  |  |

*Calls:* [`at`](#at)

---

<a id="crossorigin"></a>

### `crossOrigin`

`method` | [src/shims/svg_attrs.js:123](../../src/shims/svg_attrs.js#L123)

```javascript
get crossOrigin() { const v = this.getAttribute('crossorigin'); return v === null ? null : K.lc(v) === 'use-credentials' ? 'use-credentials' : 'anonymous'; }, set crossOrigin(v) { if (v === null) this.removeAttribute('crossorigin'); else this.setAttribute('crossorigin', String(v)); },
```

**Returns:** `get`

---

<a id="fetchpriority"></a>

### `fetchPriority`

`method` | [src/shims/svg_attrs.js:124](../../src/shims/svg_attrs.js#L124)

```javascript
get fetchPriority() { const v = K.lc(this.getAttribute('fetchpriority') || ''); return v === 'high' || v === 'low' ? v : 'auto'; }, set fetchPriority(v) { this.setAttribute('fetchpriority', String(v)); }
```

**Returns:** `get`

---

<a id="at"></a>

### `at`

`method` | [src/shims/svg_attrs.js:127](../../src/shims/svg_attrs.js#L127)

```javascript
at('svg view', p => K.fill(p, { get zoomAndPan() { return this.getAttribute('zoomAndPan') === 'disable' ? 1 : 2; }, set zoomAndPan(v) { this.setAttribute('zoomAndPan', v === 1 ? 'disable' : 'magnify'); } }));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `'svg '` |  |  |
| `p => K.fill(p, { get zoomAndPan() { return this.getAttribute('zoomAndPan') === 'disable' ? 1` | `2; }, set zoomAndPan(v) { this.setAttribute('zoomAndPan', v === 1 ? 'disable' : 'magnify'); } })` |  |  |

*Calls:* [`at`](#at)

---
