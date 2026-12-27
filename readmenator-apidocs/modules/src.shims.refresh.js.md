# `src/shims/refresh.js`

> Source: [src/shims/refresh.js:1](../../src/shims/refresh.js#L1) | language `js` | coverage 100.0% | [API index](../index.md)

<meta http-equiv=refresh> (HTML 4.2.5.3, spec/js_dom.md 7e.2): once the document has loaded, and after its delay, the page goes where it says, as its own script would.

## Contents

- **Functions:** [`parse`](#parse)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_refresh_js__parse(["parse"])
    n_src_js_webgl_c__exec["js_webgl.exec"]
    n_src_shims_refresh_js__parse -.-> n_src_js_webgl_c__exec
```

## Functions

<a id="parse"></a>

### `parse`

`function` | [src/shims/refresh.js:9](../../src/shims/refresh.js#L9)

```javascript
function parse(text)
```

[seconds, address or ''], or null when the text says nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec)

---
