# `src/shims/kit.js`

> Source: [src/shims/kit.js:1](../../src/shims/kit.js#L1) | language `js` | coverage 33.3% | [API index](../index.md)

Helpers the other shims of this directory share; __kit is a host name, hidden from the page.

## Contents

- **Functions:** [`mix`](#mix)
- **Other Members:** [`guard`](#guard), [`err`](#err), [`expose`](#expose), [`fill`](#fill), [`constants`](#constants), [`handlers`](#handlers), [`mix`](#mix), [`proto`](#proto), [`later`](#later), [`lc`](#lc)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_kit_js__fill(["fill"])
    n_src_shims_kit_js__mix(["mix"])
    n_src_shims_kit_js__mix_49(["mix"])
    n_src_shims_worker_js__def["worker.def"]
    n_src_shims_kit_js__expose(["expose"])
    n_src_shims_kit_js__constants(["constants"])
    n_src_css_expand_fx_c__function["css_expand_fx.function"]
    n_src_shims_kit_js__fill --> n_src_shims_kit_js__mix
    n_src_shims_kit_js__mix_49 --> n_src_shims_kit_js__mix
    n_src_shims_kit_js__mix -.-> n_src_shims_worker_js__def
    n_src_shims_kit_js__expose -.-> n_src_shims_worker_js__def
    n_src_shims_kit_js__constants -.-> n_src_shims_worker_js__def
    n_src_shims_kit_js__mix_49 -.-> n_src_css_expand_fx_c__function
```

## Functions

<a id="mix"></a>

### `mix`

`function` | [src/shims/kit.js:7](../../src/shims/kit.js#L7)

```javascript
function mix(target, members)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `target` |  |  |  |
| `members` |  |  |  |

*Calls:* [`def`](src.shims.worker.js.md#def)

*Called by:* [`fill`](#fill), [`mix`](#mix)

---

## Other Members

<a id="guard"></a>

### `guard`

`method` | [src/shims/kit.js:19](../../src/shims/kit.js#L19)

```javascript
guard(k) { if (k !== KEY) throw new TypeError('Illegal constructor.'); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

---

<a id="err"></a>

### `err`

`method` | [src/shims/kit.js:20](../../src/shims/kit.js#L20)

```javascript
err(name, message) { return new g.DOMException(message, name); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `message` |  |  |  |

---

<a id="expose"></a>

### `expose`

`method` | [src/shims/kit.js:22](../../src/shims/kit.js#L22)

```javascript
expose(C, name)
```

The WebIDL shape of an interface: enumerable members, a tag, a non-enumerable global.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `C` |  |  |  |
| `name` |  |  |  |

*Calls:* [`def`](src.shims.worker.js.md#def)

---

<a id="fill"></a>

### `fill`

`method` | [src/shims/kit.js:37](../../src/shims/kit.js#L37)

```javascript
fill(target, members)
```

Members only where nothing defines them yet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `target` |  |  |  |
| `members` |  |  |  |

*Calls:* [`mix`](#mix)

---

<a id="constants"></a>

### `constants`

`method` | [src/shims/kit.js:42](../../src/shims/kit.js#L42)

```javascript
constants(C, table)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `C` |  |  |  |
| `table` |  |  |  |

*Calls:* [`def`](src.shims.worker.js.md#def)

---

<a id="handlers"></a>

### `handlers`

`method` | [src/shims/kit.js:46](../../src/shims/kit.js#L46)

```javascript
handlers(P, types)
```

on<type> attributes of an EventTarget subclass: one listener slot per object and type.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `P` |  |  |  |
| `types` |  |  |  |

---

<a id="mix"></a>

### `mix`

`method` | [src/shims/kit.js:49](../../src/shims/kit.js#L49)

```javascript
mix(P, { get [key]()
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `P` |  |  |  |
| `key` | `{ get [ ]()` |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`mix`](#mix)

---

<a id="proto"></a>

### `proto`

`method` | [src/shims/kit.js:63](../../src/shims/kit.js#L63)

```javascript
proto(name) { const C = g[name]; return typeof C === 'function' ? C.prototype : null; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |

---

<a id="later"></a>

### `later`

`method` | [src/shims/kit.js:64](../../src/shims/kit.js#L64)

```javascript
later(f) { Promise.resolve().then(f); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |

*Called by:* [`js_extend_deadline`](src.js_sandbox.c.md#js_extend_deadline), [`nameOf`](src.shims.motion.js.md#nameof)

---

<a id="lc"></a>

### `lc`

`method` | [src/shims/kit.js:65](../../src/shims/kit.js#L65)

```javascript
lc(s) { return String(s).toLowerCase(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Called by:* [`BX_DISPLAY_MAX`](src.box_style.c.md#bx_display_max), [`dl_is_text_path`](src.download.c.md#dl_is_text_path), [`fbk_origin_of`](src.frame_broker.c.md#fbk_origin_of)

---
