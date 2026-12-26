# `src/shims/fullscreen.js`

> Source: [src/shims/fullscreen.js:1](../../src/shims/fullscreen.js#L1) | language `js` | coverage 9.1% | [API index](../index.md)

The Fullscreen API's page half (spec/fullscreen.md).

The window decides: a request is recorded with an id and

## Contents

- **Functions:** [`allowed`](#allowed), [`fire`](#fire), [`top`](#top), [`refuse`](#refuse), [`laid`](#laid), [`enter`](#enter), [`left`](#left)
- **Other Members:** [`requestFullscreen`](#requestfullscreen), [`fullscreenEnabled`](#fullscreenenabled), [`exitFullscreen`](#exitfullscreen)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_fullscreen_js__refuse(["refuse"])
    n_src_shims_fullscreen_js__fire(["fire"])
    n_src_shims_fullscreen_js__laid(["laid"])
    n_src_shims_fullscreen_js__top(["top"])
    n_src_shims_fullscreen_js__enter(["enter"])
    n_src_shims_fullscreen_js__left(["left"])
    n_src_shims_fullscreen_js__requestFullscreen(["requestFullscreen"])
    n_src_shims_fullscreen_js__fullscreenEnabled(["fullscreenEnabled"])
    n_src_shims_fullscreen_js__allowed(["allowed"])
    n_src_shims_fullscreen_js__exitFullscreen(["exitFullscreen"])
    n_src_shims_fullscreen_js__refuse --> n_src_shims_fullscreen_js__fire
    n_src_shims_fullscreen_js__laid --> n_src_shims_fullscreen_js__top
    n_src_shims_fullscreen_js__enter --> n_src_shims_fullscreen_js__fire
    n_src_shims_fullscreen_js__enter --> n_src_shims_fullscreen_js__laid
    n_src_shims_fullscreen_js__enter --> n_src_shims_fullscreen_js__top
    n_src_shims_fullscreen_js__left --> n_src_shims_fullscreen_js__fire
    n_src_shims_fullscreen_js__left --> n_src_shims_fullscreen_js__top
    n_src_shims_fullscreen_js__requestFullscreen --> n_src_shims_fullscreen_js__refuse
    n_src_shims_fullscreen_js__fullscreenEnabled --> n_src_shims_fullscreen_js__allowed
    n_src_shims_fullscreen_js__exitFullscreen --> n_src_shims_fullscreen_js__fire
```

## Functions

<a id="allowed"></a>

### `allowed`

`function` `const` | [src/shims/fullscreen.js:10](../../src/shims/fullscreen.js#L10)

```javascript
const allowed = () => !!g.__wsOps && g.parent === g;
```

*Called by:* [`fullscreenEnabled`](#fullscreenenabled)

---

<a id="fire"></a>

### `fire`

`function` `const` | [src/shims/fullscreen.js:13](../../src/shims/fullscreen.js#L13)

```javascript
const fire = (e, type) => (e.isConnected ? e : d).dispatchEvent(new g.Event(type, { bubbles: true, composed: true }));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `type` |  |  |  |

*Called by:* [`enter`](#enter), [`exitFullscreen`](#exitfullscreen), [`left`](#left), [`refuse`](#refuse)

---

<a id="top"></a>

### `top`

`function` `const` | [src/shims/fullscreen.js:14](../../src/shims/fullscreen.js#L14)

```javascript
const top = () => stack.length ? stack[stack.length - 1] : null;
```

*Called by:* [`pe_paginate`](src.pdf_export.c.md#pe_paginate), [`enter`](#enter), [`laid`](#laid), [`left`](#left)

---

<a id="refuse"></a>

### `refuse`

`function` `const` | [src/shims/fullscreen.js:17](../../src/shims/fullscreen.js#L17)

```javascript
const refuse = (e, no) => { fire(e, 'fullscreenerror'); no(new TypeError('Fullscreen request denied')); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `no` |  |  |  |

*Calls:* [`fire`](#fire)

*Called by:* [`requestFullscreen`](#requestfullscreen)

---

<a id="laid"></a>

### `laid`

`function` | [src/shims/fullscreen.js:20](../../src/shims/fullscreen.js#L20)

```javascript
function laid(e, then, tries)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `then` |  |  |  |
| `tries` |  |  |  |

*Calls:* [`top`](#top)

*Called by:* [`enter`](#enter)

---

<a id="enter"></a>

### `enter`

`function` | [src/shims/fullscreen.js:24](../../src/shims/fullscreen.js#L24)

```javascript
function enter(e, ok)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `ok` |  |  |  |

*Calls:* [`fire`](#fire), [`laid`](#laid), [`top`](#top)

---

<a id="left"></a>

### `left`

`function` | [src/shims/fullscreen.js:31](../../src/shims/fullscreen.js#L31)

```javascript
function left()
```

*Calls:* [`fire`](#fire), [`top`](#top)

---

## Other Members

<a id="requestfullscreen"></a>

### `requestFullscreen`

`method` | [src/shims/fullscreen.js:45](../../src/shims/fullscreen.js#L45)

```javascript
requestFullscreen()
```

*Calls:* [`refuse`](#refuse)

---

<a id="fullscreenenabled"></a>

### `fullscreenEnabled`

`method` | [src/shims/fullscreen.js:53](../../src/shims/fullscreen.js#L53)

```javascript
get fullscreenEnabled() { return allowed(); }, get fullscreenElement() { return seen(d); },
```

**Returns:** `get`

*Calls:* [`allowed`](#allowed)

---

<a id="exitfullscreen"></a>

### `exitFullscreen`

`method` | [src/shims/fullscreen.js:54](../../src/shims/fullscreen.js#L54)

```javascript
exitFullscreen()
```

*Calls:* [`fire`](#fire)

---
