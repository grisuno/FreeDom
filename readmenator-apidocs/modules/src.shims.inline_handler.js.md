# `src/shims/inline_handler.js`

> Source: [src/shims/inline_handler.js:1](../../src/shims/inline_handler.js#L1) | language `js` | coverage 50.0% | [API index](../index.md)

Event handler content attributes (spec/js_dom.md "Manejadores en línea"): on<type>="..." compiled when it is first needed.

Only a page of an allow and js host whose CSP admits them gets this script.

## Contents

- **Functions:** [`bodyOf`](#bodyof), [`compile`](#compile), [`on`](#on)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_inline_handler_js__compile(["compile"])
    n_src_js_webaudio_c__F["js_webaudio.F"]
    n_src_shims_inline_handler_js__compile -.-> n_src_js_webaudio_c__F
```

## Functions

<a id="bodyof"></a>

### `bodyOf`

`function` `const` | [src/shims/inline_handler.js:9](../../src/shims/inline_handler.js#L9)

```javascript
const bodyOf = () => { const b = d.body; return b && String(b.localName).toLowerCase() === 'body' ? b : null; };
```

---

<a id="compile"></a>

### `compile`

`function` | [src/shims/inline_handler.js:12](../../src/shims/inline_handler.js#L12)

```javascript
function compile(raw, type, el, win)
```

The body sees the element, its form and the document before the globals.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `raw` |  |  |  |
| `type` |  |  |  |
| `el` |  |  |  |
| `win` |  |  |  |

*Calls:* [`F`](src.js_webaudio.c.md#f)

---

<a id="on"></a>

### `on`

`function` `const` | [src/shims/inline_handler.js:16](../../src/shims/inline_handler.js#L16)

```javascript
const src = 'return function on' + type + '(' + args + ') {\n' + raw + '\n}';
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

**Returns:** `c`

---
