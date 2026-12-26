# `src/shims/font_face.js`

> Source: [src/shims/font_face.js:1](../../src/shims/font_face.js#L1) | language `js` | coverage 8.6% | [API index](../index.md)

CSS Font Loading 3: FontFace and document.fonts.

A face added to the set is an @font-face rule of

## Contents

- **Classes:** [`FontFace`](#fontface), [`FontFaceSet`](#fontfaceset)
- **Functions:** [`clean`](#clean), [`source`](#source), [`urls`](#urls), [`embedded`](#embedded), [`settle`](#settle), [`rule`](#rule), [`reset`](#reset), [`touch`](#touch), [`named`](#named), [`fire`](#fire)
- **Other Members:** [`loading`](#loading), [`settled`](#settled)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class FontFace
    FontFace : constructor()
    FontFace : family()
    FontFace : family()
    FontFace : status()
    FontFace : loaded()
    FontFace : load()
    class FontFaceSet
    FontFaceSet : constructor()
    FontFaceSet : add()
    FontFaceSet : delete()
    FontFaceSet : clear()
    FontFaceSet : has()
    FontFaceSet : size()
    FontFaceSet : entries()
    FontFaceSet : keys()
    FontFaceSet : values()
    FontFaceSet : forEach()
    FontFaceSet : ready()
    FontFaceSet : status()
    FontFaceSet : check()
    FontFaceSet : load()
    class EventTarget
    EventTarget <|-- FontFaceSet
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_font_face_js__FontFace_constructor(["FontFace.constructor"])
    n_src_shims_font_face_js__clean(["clean"])
    n_src_shims_font_face_js__embedded(["embedded"])
    n_src_shims_font_face_js__settle(["settle"])
    n_src_shims_font_face_js__source(["source"])
    n_src_shims_font_face_js__FontFace_family_60(["FontFace.family"])
    n_src_shims_font_face_js__FontFace_family(["FontFace.family"])
    n_src_shims_font_face_js__touch(["touch"])
    n_src_shims_font_face_js__FontFace_load(["FontFace.load"])
    n_src_shims_font_face_js__urls(["urls"])
    n_src_shims_font_face_js__FontFaceSet_constructor(["FontFaceSet.constructor"])
    n_src_shims_font_face_js__FontFaceSet_add(["FontFaceSet.add"])
    n_src_shims_font_face_js__rule(["rule"])
    n_src_shims_font_face_js__FontFaceSet_delete(["FontFaceSet.delete"])
    n_src_shims_font_face_js__FontFaceSet_clear(["FontFaceSet.clear"])
    n_src_shims_font_face_js__FontFaceSet_status(["FontFaceSet.status"])
    n_src_shims_font_face_js__FontFace_status(["FontFace.status"])
    n_src_shims_font_face_js__FontFaceSet_check(["FontFaceSet.check"])
    n_src_shims_font_face_js__named(["named"])
    n_src_shims_font_face_js__FontFaceSet_load(["FontFaceSet.load"])
    n_src_shims_font_face_js__loading(["loading"])
    n_src_shims_font_face_js__fire(["fire"])
    n_src_shims_font_face_js__reset(["reset"])
    n_src_shims_font_face_js__settled(["settled"])
    n_src_shims_clone_js__of["clone.of"]
    n_src_shims_font_face_js__FontFace_loaded(["FontFace.loaded"])
    n_src_shims_font_face_js__FontFace_constructor --> n_src_shims_font_face_js__clean
    n_src_shims_font_face_js__FontFace_constructor --> n_src_shims_font_face_js__embedded
    n_src_shims_font_face_js__FontFace_constructor --> n_src_shims_font_face_js__settle
    n_src_shims_font_face_js__FontFace_constructor --> n_src_shims_font_face_js__source
    n_src_shims_font_face_js__FontFace_family_60 --> n_src_shims_font_face_js__FontFace_family
    n_src_shims_font_face_js__FontFace_family_60 --> n_src_shims_font_face_js__touch
    n_src_shims_font_face_js__FontFace_load --> n_src_shims_font_face_js__settle
    n_src_shims_font_face_js__FontFace_load --> n_src_shims_font_face_js__urls
    n_src_shims_font_face_js__FontFaceSet_constructor --> n_src_shims_font_face_js__FontFace_constructor
    n_src_shims_font_face_js__FontFaceSet_add --> n_src_shims_font_face_js__rule
    n_src_shims_font_face_js__FontFaceSet_add --> n_src_shims_font_face_js__touch
    n_src_shims_font_face_js__FontFaceSet_delete --> n_src_shims_font_face_js__touch
    n_src_shims_font_face_js__FontFaceSet_clear --> n_src_shims_font_face_js__touch
    n_src_shims_font_face_js__FontFaceSet_status --> n_src_shims_font_face_js__FontFace_status
    n_src_shims_font_face_js__FontFaceSet_check --> n_src_shims_font_face_js__named
    n_src_shims_font_face_js__FontFaceSet_load --> n_src_shims_font_face_js__FontFace_load
    n_src_shims_font_face_js__FontFaceSet_load --> n_src_shims_font_face_js__named
    n_src_shims_font_face_js__loading --> n_src_shims_font_face_js__fire
    n_src_shims_font_face_js__loading --> n_src_shims_font_face_js__reset
    n_src_shims_font_face_js__settled --> n_src_shims_font_face_js__fire
    n_src_shims_font_face_js__FontFace_family -.-> n_src_shims_clone_js__of
    n_src_shims_font_face_js__FontFace_family_60 -.-> n_src_shims_clone_js__of
    n_src_shims_font_face_js__FontFace_status -.-> n_src_shims_clone_js__of
    n_src_shims_font_face_js__FontFace_loaded -.-> n_src_shims_clone_js__of
```

## Classes

<a id="fontface"></a>

### `FontFace`

`class` | [src/shims/font_face.js:42](../../src/shims/font_face.js#L42)

```javascript
class FontFace
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#fontface-constructor) | method |  |
| [`family`](#fontface-family) | method |  |
| [`family`](#fontface-family) | method |  |
| [`status`](#fontface-status) | method |  |
| [`loaded`](#fontface-loaded) | method |  |
| [`load`](#fontface-load) | method |  |

<a id="fontface-constructor"></a>

#### `FontFace.constructor`

`method` | [src/shims/font_face.js:43](../../src/shims/font_face.js#L43)

```javascript
constructor(family, src, desc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `family` |  |  |  |
| `src` |  |  |  |
| `desc` |  |  |  |

*Calls:* [`clean`](#clean), [`embedded`](#embedded), [`settle`](#settle), [`source`](#source)

*Called by:* [`FontFaceSet.constructor`](#fontfaceset-constructor)

<a id="fontface-family"></a>

#### `FontFace.family`

`method` | [src/shims/font_face.js:59](../../src/shims/font_face.js#L59)

```javascript
get family() { return of(this).family; }
```

**Returns:** `get`

*Calls:* [`of`](src.shims.clone.js.md#of)

*Called by:* [`FontFace.family`](#fontface-family)

<a id="fontface-family"></a>

#### `FontFace.family`

`method` | [src/shims/font_face.js:60](../../src/shims/font_face.js#L60)

```javascript
set family(v) { of(this).family = String(v); touch(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`of`](src.shims.clone.js.md#of), [`FontFace.family`](#fontface-family), [`touch`](#touch)

<a id="fontface-status"></a>

#### `FontFace.status`

`method` | [src/shims/font_face.js:61](../../src/shims/font_face.js#L61)

```javascript
get status() { return of(this).status; }
```

**Returns:** `get`

*Calls:* [`of`](src.shims.clone.js.md#of)

*Called by:* [`FontFaceSet.status`](#fontfaceset-status)

<a id="fontface-loaded"></a>

#### `FontFace.loaded`

`method` | [src/shims/font_face.js:62](../../src/shims/font_face.js#L62)

```javascript
get loaded() { return of(this).loaded; }
```

**Returns:** `get`

*Calls:* [`of`](src.shims.clone.js.md#of)

<a id="fontface-load"></a>

#### `FontFace.load`

`method` | [src/shims/font_face.js:63](../../src/shims/font_face.js#L63)

```javascript
load()
```

*Calls:* [`of`](src.shims.clone.js.md#of), [`settle`](#settle), [`urls`](#urls)

*Called by:* [`FontFaceSet.load`](#fontfaceset-load)

---

<a id="fontfaceset"></a>

### `FontFaceSet`

`class` | [src/shims/font_face.js:102](../../src/shims/font_face.js#L102)

```javascript
class FontFaceSet extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#fontfaceset-constructor) | method |  |
| [`add`](#fontfaceset-add) | method |  |
| [`delete`](#fontfaceset-delete) | method |  |
| [`clear`](#fontfaceset-clear) | method |  |
| [`has`](#fontfaceset-has) | method |  |
| [`size`](#fontfaceset-size) | method |  |
| [`entries`](#fontfaceset-entries) | method |  |
| [`keys`](#fontfaceset-keys) | method |  |
| [`values`](#fontfaceset-values) | method |  |
| [`forEach`](#fontfaceset-foreach) | method |  |
| [`ready`](#fontfaceset-ready) | method |  |
| [`status`](#fontfaceset-status) | method |  |
| [`check`](#fontfaceset-check) | method |  |
| [`load`](#fontfaceset-load) | method |  |

<a id="fontfaceset-constructor"></a>

#### `FontFaceSet.constructor`

`method` | [src/shims/font_face.js:103](../../src/shims/font_face.js#L103)

```javascript
constructor(k) { K.guard(k); super(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

*Calls:* [`FontFace.constructor`](#fontface-constructor)

<a id="fontfaceset-add"></a>

#### `FontFaceSet.add`

`method` | [src/shims/font_face.js:104](../../src/shims/font_face.js#L104)

```javascript
add(f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Calls:* [`of`](src.shims.clone.js.md#of), [`rule`](#rule), [`touch`](#touch)

<a id="fontfaceset-delete"></a>

#### `FontFaceSet.delete`

`method` | [src/shims/font_face.js:115](../../src/shims/font_face.js#L115)

```javascript
delete(f) { const had = faces.delete(f); if (had) touch(); return had; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Calls:* [`touch`](#touch)

<a id="fontfaceset-clear"></a>

#### `FontFaceSet.clear`

`method` | [src/shims/font_face.js:116](../../src/shims/font_face.js#L116)

```javascript
clear() { if (faces.size) touch(); faces.clear(); }
```

*Calls:* [`touch`](#touch)

<a id="fontfaceset-has"></a>

#### `FontFaceSet.has`

`method` | [src/shims/font_face.js:117](../../src/shims/font_face.js#L117)

```javascript
has(f) { return faces.has(f); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Called by:* [`CSEL_SUB_IS_ARG`](include.css_select.h.md#csel_sub_is_arg), [`strict`](src.css_select.c.md#strict), [`CacheStorage.open`](src.shims.platform.js.md#cachestorage-open), [`child_elements_at`](src.tab_child_point.c.md#child_elements_at), [`wr_question`](src.web_request.c.md#wr_question)

<a id="fontfaceset-size"></a>

#### `FontFaceSet.size`

`method` | [src/shims/font_face.js:118](../../src/shims/font_face.js#L118)

```javascript
get size() { return faces.size; }
```

**Returns:** `get`

<a id="fontfaceset-entries"></a>

#### `FontFaceSet.entries`

`method` | [src/shims/font_face.js:119](../../src/shims/font_face.js#L119)

```javascript
entries() { return faces.entries(); }
```

<a id="fontfaceset-keys"></a>

#### `FontFaceSet.keys`

`method` | [src/shims/font_face.js:120](../../src/shims/font_face.js#L120)

```javascript
keys() { return faces.keys(); }
```

<a id="fontfaceset-values"></a>

#### `FontFaceSet.values`

`method` | [src/shims/font_face.js:121](../../src/shims/font_face.js#L121)

```javascript
values() { return faces.values(); }
```

<a id="fontfaceset-foreach"></a>

#### `FontFaceSet.forEach`

`method` | [src/shims/font_face.js:122](../../src/shims/font_face.js#L122)

```javascript
forEach(fn, self) { faces.forEach(f => fn.call(self, f, f, this)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fn` |  |  |  |

<a id="fontfaceset-ready"></a>

#### `FontFaceSet.ready`

`method` | [src/shims/font_face.js:124](../../src/shims/font_face.js#L124)

```javascript
get ready() { return ready; }
```

**Returns:** `get`

<a id="fontfaceset-status"></a>

#### `FontFaceSet.status`

`method` | [src/shims/font_face.js:125](../../src/shims/font_face.js#L125)

```javascript
get status() { return busy.size ? 'loading' : 'loaded'; }
```

**Returns:** `get`

*Calls:* [`FontFace.status`](#fontface-status)

<a id="fontfaceset-check"></a>

#### `FontFaceSet.check`

`method` | [src/shims/font_face.js:126](../../src/shims/font_face.js#L126)

```javascript
check(font) { return named(font).every(f => f.status === 'loaded'); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `font` |  |  |  |

*Calls:* [`named`](#named)

<a id="fontfaceset-load"></a>

#### `FontFaceSet.load`

`method` | [src/shims/font_face.js:127](../../src/shims/font_face.js#L127)

```javascript
load(font) { try { return Promise.all(named(font).map(f => f.load())); } catch (e) { return Promise.reject(e); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `font` |  |  |  |

*Calls:* [`FontFace.load`](#fontface-load), [`named`](#named)

---

## Functions

<a id="clean"></a>

### `clean`

`function` | [src/shims/font_face.js:17](../../src/shims/font_face.js#L17)

```javascript
function clean(v)
```

One descriptor's value, or a SyntaxError: nothing in it may end the rule it is written into.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Called by:* [`FontFace.constructor`](#fontface-constructor)

---

<a id="source"></a>

### `source`

`function` | [src/shims/font_face.js:22](../../src/shims/font_face.js#L22)

```javascript
function source(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Called by:* [`FontFace.constructor`](#fontface-constructor)

---

<a id="urls"></a>

### `urls`

`function` | [src/shims/font_face.js:27](../../src/shims/font_face.js#L27)

```javascript
function urls(src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` |  |  |  |

*Called by:* [`OV_MAX_DEPTH`](gui.bui_layout.h.md#ov_max_depth), [`FontFace.load`](#fontface-load)

---

<a id="embedded"></a>

### `embedded`

`function` | [src/shims/font_face.js:32](../../src/shims/font_face.js#L32)

```javascript
function embedded(b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` |  |  |  |

*Called by:* [`FontFace.constructor`](#fontface-constructor)

---

<a id="settle"></a>

### `settle`

`function` | [src/shims/font_face.js:83](../../src/shims/font_face.js#L83)

```javascript
function settle(f, s, ok, e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |
| `s` |  |  |  |
| `ok` |  |  |  |
| `e` |  |  |  |

*Called by:* [`FontFace.constructor`](#fontface-constructor), [`FontFace.load`](#fontface-load)

---

<a id="rule"></a>

### `rule`

`function` | [src/shims/font_face.js:88](../../src/shims/font_face.js#L88)

```javascript
function rule(f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Calls:* [`of`](src.shims.clone.js.md#of)

*Called by:* [`FontFaceSet.add`](#fontfaceset-add)

---

<a id="reset"></a>

### `reset`

`function` `const` | [src/shims/font_face.js:99](../../src/shims/font_face.js#L99)

```javascript
const reset = () => { ready = new Promise(r => { open = r; }); };
```

*Called by:* [`loading`](#loading)

---

<a id="touch"></a>

### `touch`

`function` | [src/shims/font_face.js:100](../../src/shims/font_face.js#L100)

```javascript
function touch() { stale = true; }
```

*Called by:* [`FontFace.family`](#fontface-family), [`FontFaceSet.add`](#fontfaceset-add), [`FontFaceSet.clear`](#fontfaceset-clear), [`FontFaceSet.delete`](#fontfaceset-delete)

---

<a id="named"></a>

### `named`

`function` | [src/shims/font_face.js:130](../../src/shims/font_face.js#L130)

```javascript
function named(font)
```

The faces of the set a [`font`](include.css_length.h.md#font) shorthand names.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `font` |  |  |  |

*Called by:* [`FontFaceSet.check`](#fontfaceset-check), [`FontFaceSet.load`](#fontfaceset-load)

---

<a id="fire"></a>

### `fire`

`function` `const` | [src/shims/font_face.js:137](../../src/shims/font_face.js#L137)

```javascript
const fire = (type, list) => fonts.dispatchEvent(new g.FontFaceSetLoadEvent(type, { fontfaces: list }));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` |  |  |  |
| `list` |  |  |  |

*Called by:* [`loading`](#loading), [`settled`](#settled)

---

## Other Members

<a id="loading"></a>

### `loading`

`method` | [src/shims/font_face.js:139](../../src/shims/font_face.js#L139)

```javascript
loading(f)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Calls:* [`fire`](#fire), [`reset`](#reset)

*Called by:* [`tab_worker_run`](src.tab_child_ev.c.md#tab_worker_run)

---

<a id="settled"></a>

### `settled`

`method` | [src/shims/font_face.js:144](../../src/shims/font_face.js#L144)

```javascript
settled(f, ok)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |
| `ok` |  |  |  |

*Calls:* [`fire`](#fire)

*Called by:* [`PV_W_MIN_CONTENT`](include.page_view.h.md#pv_w_min_content)

---
