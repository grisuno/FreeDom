# `src/shims/clone.js`

> Source: [src/shims/clone.js:1](../../src/shims/clone.js#L1) | language `js` | coverage 46.2% | [API index](../index.md)

Structured clone (HTML 2.7, spec/js_clone.md): one algorithm for structuredClone, workers, ports and windows.

No recursion (a long list is only a long list), and nothing is transferred if the copy fails.

## Contents

- **Classes:** [`of`](#of)
- **Functions:** [`fail`](#fail), [`platform`](#platform), [`kind`](#kind), [`transfers`](#transfers), [`clone`](#clone), [`put`](#put), [`copy`](#copy), [`json`](#json), [`set`](#set), [`build`](#build)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_clone_js__transfers(["transfers"])
    n_src_shims_clone_js__fail(["fail"])
    n_src_shims_clone_js__clone(["clone"])
    n_src_shims_clone_js__copy(["copy"])
    n_src_shims_clone_js__put(["put"])
    n_src_shims_clone_js__kind(["kind"])
    n_src_shims_clone_js__of_plain(["of.plain"])
    n_src_shims_clone_js__platform(["platform"])
    n_src_shims_clone_js__json(["json"])
    n_src_ext_inject_c__call["ext_inject.call"]
    n_src_shims_web_audio_js__C["web_audio.C"]
    n_src_shims_clone_js__build(["build"])
    n_include_page_load_h__new["page_load.new"]
    n_include_tab_h__bytes["tab.bytes"]
    n_src_shims_web_audio_js__bad["web_audio.bad"]
    n_src_shims_clone_js__transfers --> n_src_shims_clone_js__fail
    n_src_shims_clone_js__clone --> n_src_shims_clone_js__copy
    n_src_shims_clone_js__clone --> n_src_shims_clone_js__put
    n_src_shims_clone_js__clone --> n_src_shims_clone_js__transfers
    n_src_shims_clone_js__copy --> n_src_shims_clone_js__fail
    n_src_shims_clone_js__copy --> n_src_shims_clone_js__kind
    n_src_shims_clone_js__copy --> n_src_shims_clone_js__of_plain
    n_src_shims_clone_js__copy --> n_src_shims_clone_js__platform
    n_src_shims_clone_js__json --> n_src_shims_clone_js__kind
    n_src_shims_clone_js__kind -.-> n_src_ext_inject_c__call
    n_src_shims_clone_js__transfers -.-> n_src_ext_inject_c__call
    n_src_shims_clone_js__copy -.-> n_src_shims_web_audio_js__C
    n_src_shims_clone_js__build -.-> n_include_page_load_h__new
    n_src_shims_clone_js__build -.-> n_include_tab_h__bytes
    n_src_shims_clone_js__build -.-> n_src_shims_web_audio_js__C
    n_src_shims_clone_js__build -.-> n_src_shims_web_audio_js__bad
```

## Classes

<a id="of"></a>

### `of`

`class` | [src/shims/clone.js:11](../../src/shims/clone.js#L11)

```javascript
/* Whether objects of this prototype are plain ones: a class of the page is, an interface of the platform is not. */
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`plain`](#of-plain) | method | Whether objects of this prototype are plain ones: a class of the page is, an interface of the platform is not. |

<a id="of-plain"></a>

#### `of.plain`

`method` | [src/shims/clone.js:12](../../src/shims/clone.js#L12)

```javascript
function plain(p)
```

Whether objects of this prototype are plain ones: a class of the page is, an interface of the platform is not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |

*Called by:* [`copy`](#copy)

---

## Functions

<a id="fail"></a>

### `fail`

`function` `const` | [src/shims/clone.js:8](../../src/shims/clone.js#L8)

```javascript
const fail = () => { throw K.err('DataCloneError', 'The object could not be cloned.'); };
```

*Called by:* [`addons_deliver`](gui.bui_addons.c.md#addons_deliver), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`XA_NO_ACCESS`](src.ext_api.c.md#xa_no_access), [`xa_call`](src.ext_api.c.md#xa_call), [`copy`](#copy), [`transfers`](#transfers), [`BaseAudioContext.decodeAudioData`](src.shims.web_audio.js.md#baseaudiocontext-decodeaudiodata)

---

<a id="platform"></a>

### `platform`

`function` | [src/shims/clone.js:24](../../src/shims/clone.js#L24)

```javascript
function platform(v)
```

A platform object that serializes: its copy, or undefined.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Called by:* [`copy`](#copy)

---

<a id="kind"></a>

### `kind`

`function` | [src/shims/clone.js:40](../../src/shims/clone.js#L40)

```javascript
function kind(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`call`](src.ext_inject.c.md#call)

*Called by:* [`copy`](#copy), [`json`](#json)

---

<a id="transfers"></a>

### `transfers`

`function` | [src/shims/clone.js:49](../../src/shims/clone.js#L49)

```javascript
function transfers(list, self)
```

The ports and buffers of a transfer list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` |  |  |  |

*Calls:* [`call`](src.ext_inject.c.md#call), [`fail`](#fail)

*Called by:* [`clone`](#clone)

---

<a id="clone"></a>

### `clone`

`function` | [src/shims/clone.js:63](../../src/shims/clone.js#L63)

```javascript
function clone(v, to, list, self)
```

-> {value, ports}: a copy of v whose objects belong to the global `to`.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `to` |  |  |  |
| `list` |  |  |  |

*Calls:* [`copy`](#copy), [`put`](#put), [`transfers`](#transfers)

*Called by:* [`MediaStream.getTrackById`](src.shims.platform.js.md#mediastream-gettrackbyid), [`MediaStreamTrack.kind`](src.shims.platform.js.md#mediastreamtrack-kind), [`Worker.postMessage`](src.shims.worker.js.md#worker-postmessage), [`def`](src.shims.worker.js.md#def)

---

<a id="put"></a>

### `put`

`function` `const` | [src/shims/clone.js:69](../../src/shims/clone.js#L69)

```javascript
const put = (o, k, c) => { if (typeof c === 'object' && c !== null && late.includes(c)) holes.push([o, k, c]); else o[k] = c; };
```

where a moved port goes, once the copy is known to work

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |
| `c` |  |  |  |

*Called by:* [`clone`](#clone)

---

<a id="copy"></a>

### `copy`

`function` | [src/shims/clone.js:70](../../src/shims/clone.js#L70)

```javascript
function copy(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Calls:* [`fail`](#fail), [`kind`](#kind), [`of.plain`](#of-plain), [`platform`](#platform), [`C`](src.shims.web_audio.js.md#c)

*Called by:* [`mst_add`](src.mse_store.c.md#mst_add), [`mst_set_file`](src.mse_store.c.md#mst_set_file), [`mst_set_init`](src.mse_store.c.md#mst_set_init), [`clone`](#clone)

---

<a id="json"></a>

### `json`

`function` | [src/shims/clone.js:114](../../src/shims/clone.js#L114)

```javascript
function json(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`kind`](#kind)

---

<a id="set"></a>

### `set`

`function` `const` | [src/shims/clone.js:160](../../src/shims/clone.js#L160)

```javascript
const set = (o, k, c) => O.defineProperty(o, k, { value: c, writable: true, enumerable: true, configurable: true });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |
| `c` |  |  |  |

---

<a id="build"></a>

### `build`

`function` | [src/shims/clone.js:163](../../src/shims/clone.js#L163)

```javascript
function build(i)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`new`](include.page_load.h.md#new), [`bytes`](include.tab.h.md#bytes), [`C`](src.shims.web_audio.js.md#c), [`bad`](src.shims.web_audio.js.md#bad)

---
