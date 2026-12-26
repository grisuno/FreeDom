# `src/shims/streams.js`

> Source: [src/shims/streams.js:1](../../src/shims/streams.js#L1) | language `js` | coverage 25.0% | [API index](../index.md)

Queuing strategies and compression over the engine's streams (spec/js_web.md 8); __zlib is native.

## Contents

- **Functions:** [`one`](#one)
- **Other Members:** [`constructor`](#constructor), [`readable`](#readable)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_streams_js__constructor(["constructor"])
    n_include_js_geom_h__transform["js_geom.transform"]
    n_include_tab_h__view["tab.view"]
    n_src_shims_perf_js__flush["perf.flush"]
    n_src_shims_streams_js__constructor -.-> n_include_js_geom_h__transform
    n_src_shims_streams_js__constructor -.-> n_include_tab_h__view
    n_src_shims_streams_js__constructor -.-> n_src_shims_perf_js__flush
```

## Functions

<a id="one"></a>

### `one`

`function` `const` | [src/shims/streams.js:5](../../src/shims/streams.js#L5)

```javascript
const one = () => 1, bytes = c => c.byteLength;
```

---

## Other Members

<a id="constructor"></a>

### `constructor`

`method` | [src/shims/streams.js:14](../../src/shims/streams.js#L14)

```javascript
constructor(format)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `format` |  |  |  |

*Calls:* [`transform`](include.js_geom.h.md#transform), [`view`](include.tab.h.md#view), [`flush`](src.shims.perf.js.md#flush)

---

<a id="readable"></a>

### `readable`

`method` | [src/shims/streams.js:19](../../src/shims/streams.js#L19)

```javascript
get readable() { return V.get(this).readable; } get writable() { return V.get(this).writable; }
```

**Returns:** `get`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_prompt.c.md#llvmfuzzertestoneinput)

---
