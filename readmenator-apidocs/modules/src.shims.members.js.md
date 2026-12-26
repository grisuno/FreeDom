# `src/shims/members.js`

> Source: [src/shims/members.js:1](../../src/shims/members.js#L1) | language `js` | coverage 10.5% | [API index](../index.md)

Members of the platform's interfaces that need no engine (spec/js_web.md 14): legacy reflections, constants, prefixed aliases and what a browser answers when the thing behind them is not there.

## Contents

- **Classes:** [`External`](#external)
- **Functions:** [`own`](#own), [`member`](#member), [`declare`](#declare), [`word`](#word)
- **Other Members:** [`willValidate`](#willvalidate), [`validity`](#validity), [`contentDocument`](#contentdocument), [`mozFullScreen`](#mozfullscreen), [`mozCancelFullScreen`](#mozcancelfullscreen), [`releaseCapture`](#releasecapture), [`activeViewTransition`](#activeviewtransition), [`clonable`](#clonable), [`pictureInPictureElement`](#pictureinpictureelement), [`styleSheets`](#stylesheets), [`elementsFromPoint`](#elementsfrompoint), [`scrollByLines`](#scrollbylines), [`dump`](#dump)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_members_js__declare(["declare"])
    n_src_shims_members_js__own(["own"])
    n_src_shims_members_js__word(["word"])
    n_src_shims_members_js__pictureInPictureElement(["pictureInPictureElement"])
    n_src_shims_platform_js__setHTMLUnsafe["platform.setHTMLUnsafe"]
    n_src_shims_waapi_js__getAnimations["waapi.getAnimations"]
    n_src_shims_members_js__declare --> n_src_shims_members_js__own
    n_src_shims_members_js__word --> n_src_shims_members_js__declare
    n_src_shims_members_js__pictureInPictureElement -.-> n_src_shims_platform_js__setHTMLUnsafe
    n_src_shims_members_js__pictureInPictureElement -.-> n_src_shims_waapi_js__getAnimations
```

## Classes

<a id="external"></a>

### `External`

`class` | [src/shims/members.js:102](../../src/shims/members.js#L102)

```javascript
class External { constructor(k) { K.guard(k); } AddSearchProvider() {} IsSearchProviderInstalled() {} }
```

---

## Functions

<a id="own"></a>

### `own`

`function` `const` | [src/shims/members.js:6](../../src/shims/members.js#L6)

```javascript
const own = (o, k) => Object.prototype.hasOwnProperty.call(o, k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |

*Called by:* [`declare`](#declare)

---

<a id="member"></a>

### `member`

`function` | [src/shims/members.js:17](../../src/shims/members.js#L17)

```javascript
function member(kind, k, a, dflt)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` |  |  |  |
| `k` |  |  |  |
| `a` |  |  |  |
| `dflt` |  |  |  |

---

<a id="declare"></a>

### `declare`

`function` `const` | [src/shims/members.js:24](../../src/shims/members.js#L24)

```javascript
const declare = (p, k, m) => { if (p && p !== P('HTMLElement') && !own(p, k)) K.mix(p, m); };
```

Where the member is only inherited (every element once had it) the interface declares its own.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `k` |  |  |  |
| `m` |  |  |  |

*Calls:* [`own`](#own)

*Called by:* [`word`](#word)

---

<a id="word"></a>

### `word`

`function` `const` | [src/shims/members.js:29](../../src/shims/members.js#L29)

```javascript
const word = (p, k, l, bad) => { const a = K.lc(k); declare(p, k, { get [k]() { const v = K.lc(this.getAttribute(a) || ''); return l.includes(v) ? v : bad; }, set [k](v) { this.setAttribute(a, String(v)); } }); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `k` |  |  |  |
| `l` |  |  |  |
| `bad` |  |  |  |

*Calls:* [`declare`](#declare)

*Called by:* [`cmo_longhand`](src.css_motion.c.md#cmo_longhand), [`cmo_parse_ease`](src.css_motion.c.md#cmo_parse_ease), [`decode`](tools.ffgeom.py.md#decode)

---

## Other Members

<a id="willvalidate"></a>

### `willValidate`

`method` | [src/shims/members.js:38](../../src/shims/members.js#L38)

```javascript
get willValidate() { return false; }, get validationMessage() { return ''; }, checkValidity() { return true; }, reportValidity() { return true; }, setCustomValidity(error) { said.set(this, String(error)); },
```

**Returns:** `get`

---

<a id="validity"></a>

### `validity`

`method` | [src/shims/members.js:39](../../src/shims/members.js#L39)

```javascript
get validity() { const v = g.ValidityState ? Object.create(g.ValidityState.prototype) : {}, c = !!said.get(this); for (const k of VALID) Object.defineProperty(v, k, { value: k === 'customError' && c }); return Object.defineProperty(v, 'valid', { value: !c }); },
```

**Returns:** `get`

---

<a id="contentdocument"></a>

### `contentDocument`

`method` | [src/shims/members.js:40](../../src/shims/members.js#L40)

```javascript
get contentDocument() { return null; }, get contentWindow() { return null; }, getSVGDocument() { return null; }
```

**Returns:** `get`

---

<a id="mozfullscreen"></a>

### `mozFullScreen`

`method` | [src/shims/members.js:48](../../src/shims/members.js#L48)

```javascript
get mozFullScreen() { return d.fullscreenElement !== null; }, get fullscreen() { return d.fullscreenElement !== null; }, get mozFullScreenElement() { return d.fullscreenElement; }, get mozFullScreenEnabled() { return d.fullscreenEnabled; },
```

**Returns:** `get`

---

<a id="mozcancelfullscreen"></a>

### `mozCancelFullScreen`

`method` | [src/shims/members.js:49](../../src/shims/members.js#L49)

```javascript
mozCancelFullScreen() { return d.exitFullscreen(); }, get rootElement() { const e = d.documentElement; return e && e.localName === 'svg' ? e : null; }, get applets() { return d.createElement('p').getElementsByTagName('applet'); },
```

---

<a id="releasecapture"></a>

### `releaseCapture`

`method` | [src/shims/members.js:50](../../src/shims/members.js#L50)

```javascript
releaseCapture() {}, ariaNotify() {}, exitPictureInPicture() { return Promise.reject(K.err('InvalidStateError', 'There is no picture-in-picture window')); },
```

---

<a id="activeviewtransition"></a>

### `activeViewTransition`

`method` | [src/shims/members.js:51](../../src/shims/members.js#L51)

```javascript
get activeViewTransition() { return null; }, get preferredStyleSheetSet() { return ''; }, get lastStyleSheetSet() { return null; }, get selectedStyleSheetSet() { return ''; }, enableStyleSheetsForSet() {}
```

**Returns:** `get`

---

<a id="clonable"></a>

### `clonable`

`method` | [src/shims/members.js:55](../../src/shims/members.js#L55)

```javascript
get clonable() { return false; }, get delegatesFocus() { return false; }, get serializable() { return false; }, get slotAssignment() { return 'named'; }, get pointerLockElement() { return null; },
```

**Returns:** `get`

---

<a id="pictureinpictureelement"></a>

### `pictureInPictureElement`

`method` | [src/shims/members.js:56](../../src/shims/members.js#L56)

```javascript
get pictureInPictureElement() { return null; }, getAnimations() { const all = d.getAnimations ? d.getAnimations() : []; return all.filter(a => a.effect && a.effect.target && a.effect.target.getRootNode() === this); }, getHTML() { return this.innerHTML; }, setHTMLUnsafe(html) { this.innerHTML = String(html); },
```

**Returns:** `get`

*Calls:* [`setHTMLUnsafe`](src.shims.platform.js.md#sethtmlunsafe), [`getAnimations`](src.shims.waapi.js.md#getanimations)

---

<a id="stylesheets"></a>

### `styleSheets`

`method` | [src/shims/members.js:57](../../src/shims/members.js#L57)

```javascript
get styleSheets() { return Array.from(this.querySelectorAll('style')).map(s => s.sheet).filter(Boolean); },
```

**Returns:** `get`

---

<a id="elementsfrompoint"></a>

### `elementsFromPoint`

`method` | [src/shims/members.js:58](../../src/shims/members.js#L58)

```javascript
elementsFromPoint(x, y) { return d.elementsFromPoint(x, y).filter(e => e.getRootNode() === this); }, elementFromPoint(x, y) { return this.elementsFromPoint(x, y)[0] || null; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |

---

<a id="scrollbylines"></a>

### `scrollByLines`

`method` | [src/shims/members.js:97](../../src/shims/members.js#L97)

```javascript
scrollByLines(numLines) { g.scrollBy(0, LINE * (numLines | 0)); }, scrollByPages(numPages) { g.scrollBy(0, Math.round(PAGE * g.innerHeight) * (numPages | 0)); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `numLines` |  |  |  |

---

<a id="dump"></a>

### `dump`

`method` | [src/shims/members.js:98](../../src/shims/members.js#L98)

```javascript
dump() {}, updateCommands() {}, setResizable() {}
```

*Called by:* [`EXIT_USAGE`](src.freedom.c.md#exit_usage)

---
