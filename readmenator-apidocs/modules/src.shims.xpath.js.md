# `src/shims/xpath.js`

> Source: [src/shims/xpath.js:1](../../src/shims/xpath.js#L1) | language `js` | coverage 11.5% | [API index](../index.md)

XPath 1.0 over the live tree (spec/js_web.md 6): document.evaluate, createExpression, XPathResult.

## Contents

- **Classes:** [`XPathResult`](#xpathresult), [`XPathExpression`](#xpathexpression), [`XPathEvaluator`](#xpathevaluator)
- **Functions:** [`lex`](#lex), [`compile`](#compile), [`is`](#is), [`bin`](#bin), [`primary`](#primary), [`preds`](#preds), [`step`](#step), [`starts`](#starts), [`path`](#path), [`expr`](#expr), [`attributes`](#attributes), [`order`](#order), [`run`](#run), [`spend`](#spend), [`test`](#test), [`filter`](#filter), [`cmp`](#cmp), [`ev`](#ev)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class XPathResult
    XPathResult : constructor()
    XPathResult : resultType()
    XPathResult : singleNodeValue()
    XPathResult : iterateNext()
    class XPathExpression
    class XPathEvaluator
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_xpath_js__compile(["compile"])
    n_src_shims_xpath_js__expr(["expr"])
    n_src_shims_xpath_js__lex(["lex"])
    n_src_shims_xpath_js__primary(["primary"])
    n_src_shims_xpath_js__is(["is"])
    n_src_shims_xpath_js__step(["step"])
    n_src_shims_xpath_js__preds(["preds"])
    n_src_shims_xpath_js__path(["path"])
    n_src_shims_xpath_js__starts(["starts"])
    n_src_shims_xpath_js__run(["run"])
    n_src_shims_xpath_js__attributes(["attributes"])
    n_src_shims_xpath_js__ev(["ev"])
    n_src_shims_xpath_js__spend(["spend"])
    n_src_shims_xpath_js__filter(["filter"])
    n_src_shims_xpath_js__cmp(["cmp"])
    n_src_shims_xpath_js__order(["order"])
    n_src_shims_web_audio_js__bad["web_audio.bad"]
    n_src_shims_storage_js__need["storage.need"]
    n_src_shims_xpath_js__compile --> n_src_shims_xpath_js__expr
    n_src_shims_xpath_js__compile --> n_src_shims_xpath_js__lex
    n_src_shims_xpath_js__primary --> n_src_shims_xpath_js__expr
    n_src_shims_xpath_js__primary --> n_src_shims_xpath_js__is
    n_src_shims_xpath_js__step --> n_src_shims_xpath_js__preds
    n_src_shims_xpath_js__path --> n_src_shims_xpath_js__is
    n_src_shims_xpath_js__path --> n_src_shims_xpath_js__preds
    n_src_shims_xpath_js__path --> n_src_shims_xpath_js__primary
    n_src_shims_xpath_js__path --> n_src_shims_xpath_js__starts
    n_src_shims_xpath_js__path --> n_src_shims_xpath_js__step
    n_src_shims_xpath_js__run --> n_src_shims_xpath_js__attributes
    n_src_shims_xpath_js__run --> n_src_shims_xpath_js__ev
    n_src_shims_xpath_js__run --> n_src_shims_xpath_js__spend
    n_src_shims_xpath_js__filter --> n_src_shims_xpath_js__ev
    n_src_shims_xpath_js__filter --> n_src_shims_xpath_js__spend
    n_src_shims_xpath_js__cmp --> n_src_shims_xpath_js__spend
    n_src_shims_xpath_js__ev --> n_src_shims_xpath_js__cmp
    n_src_shims_xpath_js__ev --> n_src_shims_xpath_js__order
    n_src_shims_xpath_js__ev --> n_src_shims_xpath_js__spend
    n_src_shims_xpath_js__lex -.-> n_src_shims_web_audio_js__bad
    n_src_shims_xpath_js__compile -.-> n_src_shims_web_audio_js__bad
    n_src_shims_xpath_js__is -.-> n_src_shims_web_audio_js__bad
    n_src_shims_xpath_js__primary -.-> n_src_shims_storage_js__need
    n_src_shims_xpath_js__primary -.-> n_src_shims_web_audio_js__bad
```

## Classes

<a id="xpathresult"></a>

### `XPathResult`

`class` | [src/shims/xpath.js:107](../../src/shims/xpath.js#L107)

```javascript
class XPathResult
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#xpathresult-constructor) | method | t; #v; #i = 0; #l; |
| [`resultType`](#xpathresult-resulttype) | method | want(ok) { if (!ok) throw new TypeError('Result type mismatch'); } |
| [`singleNodeValue`](#xpathresult-singlenodevalue) | method |  |
| [`iterateNext`](#xpathresult-iteratenext) | method |  |

<a id="xpathresult-constructor"></a>

#### `XPathResult.constructor`

`method` | [src/shims/xpath.js:109](../../src/shims/xpath.js#L109)

```javascript
constructor(k, v, t)
```

t; #v; #i = 0; #l;

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `v` |  |  |  |
| `t` |  |  |  |

<a id="xpathresult-resulttype"></a>

#### `XPathResult.resultType`

`method` | [src/shims/xpath.js:115](../../src/shims/xpath.js#L115)

```javascript
get resultType() { return this.#t; } get numberValue() { this.#want(this.#t === 1); return this.#v; } get stringValue() { this.#want(this.#t === 2); return this.#v; } get booleanValue() { this.#want(this.#t === 3); return this.#v; }
```

want(ok) { if (!ok) throw new TypeError('Result type mismatch'); }

**Returns:** `get`

<a id="xpathresult-singlenodevalue"></a>

#### `XPathResult.singleNodeValue`

`method` | [src/shims/xpath.js:116](../../src/shims/xpath.js#L116)

```javascript
get singleNodeValue() { this.#want(this.#t === 8 || this.#t === 9); return this.#l[0] || null; } get snapshotLength() { this.#want(this.#t === 6 || this.#t === 7); return this.#l.length; } get invalidIteratorState() { return false; }
```

**Returns:** `get`

<a id="xpathresult-iteratenext"></a>

#### `XPathResult.iterateNext`

`method` | [src/shims/xpath.js:117](../../src/shims/xpath.js#L117)

```javascript
iterateNext() { this.#want(this.#t === 4 || this.#t === 5); return this.#l[this.#i++] || null; } snapshotItem(i) { this.#want(this.#t === 6 || this.#t === 7); return this.#l[i] || null; }
```

---

<a id="xpathexpression"></a>

### `XPathExpression`

`class` | [src/shims/xpath.js:120](../../src/shims/xpath.js#L120)

```javascript
class XPathExpression { #a; constructor(k, s) { K.guard(k); this.#a = compile(String(s)); } evaluate(n, t) { return new XPathResult(K.KEY, run(this.#a, n), t | 0); } }
```

---

<a id="xpathevaluator"></a>

### `XPathEvaluator`

`class` | [src/shims/xpath.js:121](../../src/shims/xpath.js#L121)

```javascript
class XPathEvaluator { createExpression(s) { return new XPathExpression(K.KEY, s); } createNSResolver(n) { return n; } evaluate(s, n, r, t) { return new XPathExpression(K.KEY, s).evaluate(n, t); } }
```

---

## Functions

<a id="lex"></a>

### `lex`

`function` | [src/shims/xpath.js:8](../../src/shims/xpath.js#L8)

```javascript
function lex(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Calls:* [`bad`](src.shims.web_audio.js.md#bad)

*Called by:* [`compile`](#compile)

---

<a id="compile"></a>

### `compile`

`function` | [src/shims/xpath.js:15](../../src/shims/xpath.js#L15)

```javascript
function compile(src)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `src` |  |  |  |

*Calls:* [`bad`](src.shims.web_audio.js.md#bad), [`expr`](#expr), [`lex`](#lex)

---

<a id="is"></a>

### `is`

`function` `const` | [src/shims/xpath.js:17](../../src/shims/xpath.js#L17)

```javascript
const is = (v, t) => T[i] && T[i].v === v && T[i].t !== 's' && (!t || T[i].t === t), take = (v, t) => is(v, t) ? (i++, true) : false, need = v => { if (!take(v)) throw bad(); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `t` |  |  |  |

*Calls:* [`bad`](src.shims.web_audio.js.md#bad)

*Called by:* [`path`](#path), [`primary`](#primary)

---

<a id="bin"></a>

### `bin`

`function` `const` | [src/shims/xpath.js:18](../../src/shims/xpath.js#L18)

```javascript
const bin = (next, ops) => () => { let a = next(); while (T[i] && T[i].t !== 's' && T[i].t !== 'w' && ops.includes(T[i].v)) { const o = T[i++].v; a = { k: 'bin', o, a, b: next() }; } return a; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `next` |  |  |  |
| `ops` |  |  |  |

---

<a id="primary"></a>

### `primary`

`function` | [src/shims/xpath.js:19](../../src/shims/xpath.js#L19)

```javascript
function primary()
```

*Calls:* [`need`](src.shims.storage.js.md#need), [`bad`](src.shims.web_audio.js.md#bad), [`expr`](#expr), [`is`](#is)

*Called by:* [`bkp_star_build`](src.bookmark_page.c.md#bkp_star_build), [`path`](#path)

---

<a id="preds"></a>

### `preds`

`function` | [src/shims/xpath.js:26](../../src/shims/xpath.js#L26)

```javascript
function preds() { const p = []; while (take('[')) { p.push(expr()); need(']'); } return p; }
```

*Calls:* [`need`](src.shims.storage.js.md#need)

*Called by:* [`path`](#path), [`step`](#step)

---

<a id="step"></a>

### `step`

`function` | [src/shims/xpath.js:27](../../src/shims/xpath.js#L27)

```javascript
function step()
```

*Calls:* [`need`](src.shims.storage.js.md#need), [`bad`](src.shims.web_audio.js.md#bad), [`preds`](#preds)

*Called by:* [`path`](#path)

---

<a id="starts"></a>

### `starts`

`function` `const` | [src/shims/xpath.js:34](../../src/shims/xpath.js#L34)

```javascript
const starts = () => T[i] && (T[i].t === 'w' || /^(\.|\.\.|@|\*)$/.test(T[i].v)) && T[i].t !== 's' && T[i].t !== 'op';
```

*Called by:* [`path`](#path)

---

<a id="path"></a>

### `path`

`function` | [src/shims/xpath.js:36](../../src/shims/xpath.js#L36)

```javascript
function path()
```

*Calls:* [`bad`](src.shims.web_audio.js.md#bad), [`is`](#is), [`preds`](#preds), [`primary`](#primary), [`starts`](#starts), [`step`](#step)

---

<a id="expr"></a>

### `expr`

`function` | [src/shims/xpath.js:46](../../src/shims/xpath.js#L46)

```javascript
function expr() { if (++depth > MAX_DEPTH) throw bad('too deep'); const e = expr0(); depth--; return e; }
```

*Calls:* [`bad`](src.shims.web_audio.js.md#bad)

*Called by:* [`compile`](#compile), [`primary`](#primary)

---

<a id="attributes"></a>

### `attributes`

`function` | [src/shims/xpath.js:51](../../src/shims/xpath.js#L51)

```javascript
function attributes(e) { let m = attrs.get(e); if (!m) attrs.set(e, m = new Map()); return e.getAttributeNames().filter(n => !n.startsWith('data-fz')).map(n => { let a = typeof e.getAttributeNode === 'function' ? e.getAttributeNode(n) : null; if (!a) { a = m.get(n); if (!a) m.set(n, a = { nodeType: 2, name: n, nodeName: n, localName: n, ownerElement: e, get value() { return e.getAttribute(n); }, get nodeValue() { return e.getAttribute(n); }, get textContent() { return e.getAttribute(n); } }); } return a; }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Called by:* [`run`](#run)

---

<a id="order"></a>

### `order`

`function` | [src/shims/xpath.js:69](../../src/shims/xpath.js#L69)

```javascript
function order(l) { const u = [...new Set(l)]; if (u.length < 2) return u; const own = n => n.nodeType === 2 ? n.ownerElement : n; return u.sort((a, b) => { const x = own(a), y = own(b); if (x === y) return a.nodeType === 2 && b.nodeType === 2 ? x.getAttributeNames().indexOf(a.name) - x.getAttributeNames().indexOf(b.name) : a.nodeType === 2 ? 1 : -1; if (x.nodeType === 9) return -1; if (y.nodeType === 9) return 1; return x.compareDocumentPosition(y) & 4 ? -1 : 1; }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` |  |  |  |

*Called by:* [`ev`](#ev)

---

<a id="run"></a>

### `run`

`function` | [src/shims/xpath.js:70](../../src/shims/xpath.js#L70)

```javascript
function run(ast, node)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ast` |  |  |  |
| `node` |  |  |  |

*Calls:* [`attributes`](#attributes), [`ev`](#ev), [`spend`](#spend)

---

<a id="spend"></a>

### `spend`

`function` `const` | [src/shims/xpath.js:71](../../src/shims/xpath.js#L71)

```javascript
let budget = MAX_STEPS; const spend = () => { if (--budget < 0) throw K.err('OperationError', 'The expression is too costly.'); };
```

**Returns:** `budget = MAX_STEPS;`

*Called by:* [`cmp`](#cmp), [`ev`](#ev), [`filter`](#filter), [`run`](#run)

---

<a id="test"></a>

### `test`

`function` | [src/shims/xpath.js:84](../../src/shims/xpath.js#L84)

```javascript
function test(t, n, x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |
| `n` |  |  |  |
| `x` |  |  |  |

---

<a id="filter"></a>

### `filter`

`function` `const` | [src/shims/xpath.js:89](../../src/shims/xpath.js#L89)

```javascript
const filter = (l, p) => { for (const e of p) { const size = l.length; l = l.filter((n, i) => { spend(); const v = ev(e, { node: n, pos: i + 1, size }); return typeof v === 'number' ? v === i + 1 : B(v); }); } return l; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` |  |  |  |
| `p` |  |  |  |

*Calls:* [`ev`](#ev), [`spend`](#spend)

---

<a id="cmp"></a>

### `cmp`

`function` | [src/shims/xpath.js:90](../../src/shims/xpath.js#L90)

```javascript
function cmp(o, a, b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `a` |  |  |  |
| `b` |  |  |  |

*Calls:* [`spend`](#spend)

*Called by:* [`ev`](#ev)

---

<a id="ev"></a>

### `ev`

`function` | [src/shims/xpath.js:96](../../src/shims/xpath.js#L96)

```javascript
function ev(e, c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `c` |  |  |  |

*Calls:* [`cmp`](#cmp), [`order`](#order), [`spend`](#spend)

*Called by:* [`AudioParam.exponentialRampToValueAtTime`](src.shims.web_audio.js.md#audioparam-exponentialramptovalueattime), [`AudioParam.linearRampToValueAtTime`](src.shims.web_audio.js.md#audioparam-linearramptovalueattime), [`AudioParam.setTargetAtTime`](src.shims.web_audio.js.md#audioparam-settargetattime), [`AudioParam.setValueAtTime`](src.shims.web_audio.js.md#audioparam-setvalueattime), [`filter`](#filter), [`run`](#run)

---
