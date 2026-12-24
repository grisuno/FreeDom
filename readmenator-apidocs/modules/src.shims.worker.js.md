# `src/shims/worker.js`

> Source: [src/shims/worker.js:1](../../src/shims/worker.js#L1) | language `js` | coverage 11.5% | [API index](../index.md)

Dedicated workers (HTML 10, spec/js_worker.md).

Each one is a realm of this runtime: its own global and intrinsics, no window and no document, reached only through copies. Delivery is always a task.

## Contents

- **Classes:** [`Worker`](#worker)
- **Functions:** [`IFACES`](#ifaces), [`def`](#def), [`mk`](#mk), [`text`](#text), [`data`](#data), [`load`](#load), [`workerOf`](#workerof), [`start`](#start), [`alive`](#alive), [`toOwner`](#toowner), [`def`](#def), [`emit`](#emit), [`failed`](#failed), [`timed`](#timed), [`open`](#open)
- **Other Members:** [`get`](#get), [`def`](#def), [`def`](#def), [`def`](#def), [`def`](#def), [`def`](#def)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class Worker
    Worker : constructor()
    Worker : postMessage()
    Worker : terminate()
    class EventTarget
    EventTarget <|-- Worker
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_worker_js__mk(["mk"])
    n_src_shims_worker_js__def(["def"])
    n_src_shims_worker_js__data(["data"])
    n_src_shims_worker_js__text(["text"])
    n_src_shims_worker_js__load(["load"])
    n_src_shims_worker_js__Worker_constructor(["Worker.constructor"])
    n_src_shims_worker_js__start(["start"])
    n_src_shims_worker_js__alive(["alive"])
    n_src_shims_worker_js__emit(["emit"])
    n_src_shims_worker_js__failed(["failed"])
    n_src_shims_worker_js__toOwner(["toOwner"])
    n_src_shims_worker_js__workerOf(["workerOf"])
    n_src_shims_worker_js__def_98(["def"])
    n_src_shims_worker_js__Worker_postMessage(["Worker.postMessage"])
    n_src_shims_worker_js__def_99(["def"])
    n_src_shims_worker_js__def_100(["def"])
    n_src_shims_worker_js__timed(["timed"])
    n_src_shims_worker_js__def_102(["def"])
    n_src_shims_worker_js__mk --> n_src_shims_worker_js__def
    n_src_shims_worker_js__data --> n_src_shims_worker_js__text
    n_src_shims_worker_js__load --> n_src_shims_worker_js__data
    n_src_shims_worker_js__load --> n_src_shims_worker_js__text
    n_src_shims_worker_js__Worker_constructor --> n_src_shims_worker_js__start
    n_src_shims_worker_js__start --> n_src_shims_worker_js__alive
    n_src_shims_worker_js__start --> n_src_shims_worker_js__def
    n_src_shims_worker_js__start --> n_src_shims_worker_js__emit
    n_src_shims_worker_js__start --> n_src_shims_worker_js__failed
    n_src_shims_worker_js__start --> n_src_shims_worker_js__load
    n_src_shims_worker_js__start --> n_src_shims_worker_js__mk
    n_src_shims_worker_js__start --> n_src_shims_worker_js__toOwner
    n_src_shims_worker_js__start --> n_src_shims_worker_js__workerOf
    n_src_shims_worker_js__emit --> n_src_shims_worker_js__failed
    n_src_shims_worker_js__failed --> n_src_shims_worker_js__emit
    n_src_shims_worker_js__failed --> n_src_shims_worker_js__toOwner
    n_src_shims_worker_js__def_98 --> n_src_shims_worker_js__Worker_postMessage
    n_src_shims_worker_js__def_98 --> n_src_shims_worker_js__alive
    n_src_shims_worker_js__def_98 --> n_src_shims_worker_js__def
    n_src_shims_worker_js__def_99 --> n_src_shims_worker_js__def
    n_src_shims_worker_js__def_100 --> n_src_shims_worker_js__def
    n_src_shims_worker_js__def_100 --> n_src_shims_worker_js__load
    n_src_shims_worker_js__timed --> n_src_shims_worker_js__alive
    n_src_shims_worker_js__def_102 --> n_src_shims_worker_js__def
```

## Classes

<a id="worker"></a>

### `Worker`

`class` | [src/shims/worker.js:48](../../src/shims/worker.js#L48)

```javascript
class Worker extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#worker-constructor) | method |  |
| [`postMessage`](#worker-postmessage) | method |  |
| [`terminate`](#worker-terminate) | method |  |

<a id="worker-constructor"></a>

#### `Worker.constructor`

`method` | [src/shims/worker.js:49](../../src/shims/worker.js#L49)

```javascript
constructor(scriptURL, options)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scriptURL` |  |  |  |
| `options` |  |  |  |

*Calls:* [`start`](#start)

<a id="worker-postmessage"></a>

#### `Worker.postMessage`

`method` | [src/shims/worker.js:53](../../src/shims/worker.js#L53)

```javascript
postMessage(message, transfer) { const s = priv.get(this); if (s.dead) return; s.toWorker(clone(message, s.G || H.to, list(transfer))); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `message` |  |  |  |
| `transfer` |  |  |  |

*Calls:* [`clone`](src.shims.clone.js.md#clone)

*Called by:* [`def`](#def)

<a id="worker-terminate"></a>

#### `Worker.terminate`

`method` | [src/shims/worker.js:54](../../src/shims/worker.js#L54)

```javascript
terminate() { priv.get(this).end(); }
```

---

## Functions

<a id="ifaces"></a>

### `IFACES`

`function` `const` | [src/shims/worker.js:11](../../src/shims/worker.js#L11)

```javascript
const IFACES = ('AbortController AbortSignal Blob BroadcastChannel ByteLengthQueuingStrategy Cache CacheStorage CanvasGradient CanvasPattern CloseEvent CompressionStream CountQueuingStrategy Crypto CryptoKey CustomEvent DOMException DOMMatrix DOMMatrixReadOnly DOMPoint DOMPointReadOnly DOMQuad DOMRect DOMRectReadOnly DOMStringList ' + 'DecompressionStream ErrorEvent Event EventSource EventTarget File FileList FileReader FileReaderSync FormData Headers IDBCursor IDBCursorWithValue IDBDatabase IDBFactory IDBIndex IDBKeyRange IDBObjectStore IDBOpenDBRequest IDBRequest IDBTransaction IDBVersionChangeEvent ImageBitmap ImageBitmapRenderingContext ImageData Lock LockManager ' + 'MediaCapabilities MessageChannel MessageEvent MessagePort NetworkInformation Notification OffscreenCanvas OffscreenCanvasRenderingContext2D Path2D Performance PerformanceEntry PerformanceMark PerformanceMeasure PerformanceObserver PerformanceObserverEntryList PerformanceResourceTiming PerformanceServerTiming PermissionStatus Permissions ' + 'ProgressEvent PromiseRejectionEvent ReadableByteStreamController ReadableStream ReadableStreamBYOBReader ReadableStreamBYOBRequest ReadableStreamDefaultController ReadableStreamDefaultReader Request Response Scheduler StorageManager SubtleCrypto TaskController TaskPriorityChangeEvent TaskSignal TextDecoder TextDecoderStream TextEncoder TextEncoderStream ' + 'TextMetrics TransformStream TransformStreamDefaultController URL URLPattern URLSearchParams WebGL2RenderingContext WebGLActiveInfo WebGLBuffer WebGLContextEvent WebGLFramebuffer WebGLProgram WebGLRenderbuffer WebGLRenderingContext WebGLShader WebGLShaderPrecisionFormat WebGLTexture WebGLUniformLocation WebSocket WritableStream WritableStreamDefaultController WritableStreamDefaultWriter ' + 'XMLHttpRequest XMLHttpRequestEventTarget XMLHttpRequestUpload').split(' ')
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `XMLHttpRequestUpload` | `'AbortController AbortSignal Blob BroadcastChannel ByteLengthQueuingStrategy Cache CacheStorage CanvasGradient CanvasPattern CloseEvent CompressionStream CountQueuingStrategy Crypto CryptoKey CustomEvent DOMException DOMMatrix DOMMatrixReadOnly DOMPoint DOMPointReadOnly DOMQuad DOMRect DOMRectReadOnly DOMStringList ' + 'DecompressionStream ErrorEvent Event EventSource EventTarget File FileList FileReader FileReaderSync FormData Headers IDBCursor IDBCursorWithValue IDBDatabase IDBFactory IDBIndex IDBKeyRange IDBObjectStore IDBOpenDBRequest IDBRequest IDBTransaction IDBVersionChangeEvent ImageBitmap ImageBitmapRenderingContext ImageData Lock LockManager ' + 'MediaCapabilities MessageChannel MessageEvent MessagePort NetworkInformation Notification OffscreenCanvas OffscreenCanvasRenderingContext2D Path2D Performance PerformanceEntry PerformanceMark PerformanceMeasure PerformanceObserver PerformanceObserverEntryList PerformanceResourceTiming PerformanceServerTiming PermissionStatus Permissions ' + 'ProgressEvent PromiseRejectionEvent ReadableByteStreamController ReadableStream ReadableStreamBYOBReader ReadableStreamBYOBRequest ReadableStreamDefaultController ReadableStreamDefaultReader Request Response Scheduler StorageManager SubtleCrypto TaskController TaskPriorityChangeEvent TaskSignal TextDecoder TextDecoderStream TextEncoder TextEncoderStream ' + 'TextMetrics TransformStream TransformStreamDefaultController URL URLPattern URLSearchParams WebGL2RenderingContext WebGLActiveInfo WebGLBuffer WebGLContextEvent WebGLFramebuffer WebGLProgram WebGLRenderbuffer WebGLRenderingContext WebGLShader WebGLShaderPrecisionFormat WebGLTexture WebGLUniformLocation WebSocket WritableStream WritableStreamDefaultController WritableStreamDefaultWriter ' + 'XMLHttpRequest XMLHttpRequestEventTarget '` |  |  |

---

<a id="def"></a>

### `def`

`function` `const` | [src/shims/worker.js:20](../../src/shims/worker.js#L20)

```javascript
const def = (o, k, v, e) => Object.defineProperty(o, k, { value: v, writable: true, configurable: true, enumerable: !!e });
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |
| `v` |  |  |  |
| `e` |  |  |  |

*Called by:* [`jme_install`](src.js_mse.c.md#jme_install), [`constants`](src.shims.kit.js.md#constants), [`expose`](src.shims.kit.js.md#expose), [`mix`](src.shims.kit.js.md#mix), [`def`](#def), [`def`](#def), [`def`](#def), [`def`](#def), [`def`](#def), [`mk`](#mk), [`start`](#start)

---

<a id="mk"></a>

### `mk`

`function` `const` | [src/shims/worker.js:24](../../src/shims/worker.js#L24)

```javascript
const mk = (n, o) => { const C = illegal(n); def(C.prototype, Symbol.toStringTag, n); def(G, n, C); for (const k of Object.keys(o)) Object.defineProperty(C.prototype, k, { get: typeof o[k] === 'function' ? undefined : function () { return o[k]; }, enumerable: true, configurable: true }); return Object.create(C.prototype); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `o` |  |  |  |

*Calls:* [`function`](src.css_expand_fx.c.md#function), [`def`](#def)

*Called by:* [`start`](#start)

---

<a id="text"></a>

### `text`

`function` | [src/shims/worker.js:28](../../src/shims/worker.js#L28)

```javascript
function text(u8) { return new g.TextDecoder().decode(u8); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u8` |  |  |  |

*Called by:* [`data`](#data), [`load`](#load)

---

<a id="data"></a>

### `data`

`function` | [src/shims/worker.js:29](../../src/shims/worker.js#L29)

```javascript
function data(u)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `u` |  |  |  |

*Calls:* [`text`](#text)

*Called by:* [`load`](#load)

---

<a id="load"></a>

### `load`

`function` | [src/shims/worker.js:35](../../src/shims/worker.js#L35)

```javascript
function load(url, base, dest)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` |  |  |  |
| `base` |  |  |  |
| `dest` |  |  |  |

*Calls:* [`data`](#data), [`text`](#text)

*Called by:* [`def`](#def), [`start`](#start)

---

<a id="workerof"></a>

### `workerOf`

`function` | [src/shims/worker.js:47](../../src/shims/worker.js#L47)

```javascript
function workerOf(H)
```

The Worker of one global: H = {to, base, live(), kids}.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `H` |  |  |  |

*Called by:* [`start`](#start)

---

<a id="start"></a>

### `start`

`function` | [src/shims/worker.js:58](../../src/shims/worker.js#L58)

```javascript
function start(w, url, o, H)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` |  |  |  |
| `url` |  |  |  |
| `o` |  |  |  |
| `H` |  |  |  |

*Calls:* [`task`](src.js_fetch.c.md#task), [`alive`](#alive), [`def`](#def), [`emit`](#emit), [`failed`](#failed), [`load`](#load), [`mk`](#mk), [`toOwner`](#toowner), [`workerOf`](#workerof)

*Called by:* [`Worker.constructor`](#worker-constructor)

---

<a id="alive"></a>

### `alive`

`function` `const` | [src/shims/worker.js:63](../../src/shims/worker.js#L63)

```javascript
const alive = () => !s.dead && !s.closed && H.live();
```

*Called by:* [`def`](#def), [`def`](#def), [`start`](#start), [`timed`](#timed)

---

<a id="toowner"></a>

### `toOwner`

`function` | [src/shims/worker.js:65](../../src/shims/worker.js#L65)

```javascript
function toOwner(message, at, err)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `message` |  |  |  |
| `at` |  |  |  |
| `err` |  |  |  |

*Called by:* [`failed`](#failed), [`start`](#start)

---

<a id="def"></a>

### `def`

`function` `const` | [src/shims/worker.js:74](../../src/shims/worker.js#L74)

```javascript
const def = (k, v, e) => Object.defineProperty(G, k, { value: v, writable: true, configurable: true, enumerable: e !== false });
```

---- the worker's scope ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `v` |  |  |  |
| `e` |  |  |  |

---

<a id="emit"></a>

### `emit`

`function` | [src/shims/worker.js:83](../../src/shims/worker.js#L83)

```javascript
function emit(t, e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |
| `e` |  |  |  |

*Calls:* [`failed`](#failed)

*Called by:* [`failed`](#failed), [`start`](#start)

---

<a id="failed"></a>

### `failed`

`function` | [src/shims/worker.js:91](../../src/shims/worker.js#L91)

```javascript
function failed(x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |

*Calls:* [`emit`](#emit), [`toOwner`](#toowner)

*Called by:* [`show_fetch_error`](gui.bui_fetch.c.md#show_fetch_error), [`main`](gui.freedom_view.c.md#main), [`emit`](#emit), [`start`](#start), [`TSH_WGHT_SEMIBOLD`](src.text_shape.c.md#tsh_wght_semibold)

---

<a id="timed"></a>

### `timed`

`function` `const` | [src/shims/worker.js:101](../../src/shims/worker.js#L101)

```javascript
const timed = (f, a) => () => { if (alive()) run(() => (typeof f === 'function' ? f.apply(G, a) : EVAL(G, String(f), abs))); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |
| `a` |  |  |  |

*Calls:* [`alive`](#alive)

*Called by:* [`def`](#def)

---

<a id="open"></a>

### `open`

`function` `const` | [src/shims/worker.js:115](../../src/shims/worker.js#L115)

```javascript
const open = () => { s.ready = true; for (const c of s.box.splice(0)) s.toWorker(c); };
```

---

## Other Members

<a id="get"></a>

### `get`

`method` | [src/shims/worker.js:79](../../src/shims/worker.js#L79)

```javascript
get() { const r = at(t).find(x => x.on); return r ? r.f : null; }, set(f) { const a = at(t), i = a.findIndex(x => x.on); if (typeof f !== 'function') { if (i >= 0) a.splice(i, 1); } else if (i >= 0) a[i].f = f; else a.push({ f, on: true }); } });
```

*Called by:* [`ph_apply`](src.pres_hints.c.md#ph_apply), [`ph_table_border`](src.pres_hints.c.md#ph_table_border), [`ph_table_cellpadding`](src.pres_hints.c.md#ph_table_cellpadding), [`SVGStringList.appendItem`](src.shims.svg_dom.js.md#svgstringlist-appenditem), [`SVGStringList.getItem`](src.shims.svg_dom.js.md#svgstringlist-getitem), [`SVGStringList.length`](src.shims.svg_dom.js.md#svgstringlist-length)

---

<a id="def"></a>

### `def`

`method` | [src/shims/worker.js:98](../../src/shims/worker.js#L98)

```javascript
def('postMessage', { postMessage(message, transfer) { if (!alive()) return; const c = clone(message, H.to, list(transfer)); task(() => w.dispatchEvent(g.__msgEvent(c.value, '', null, c.ports))); } }.postMessage);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `postMessage` |  |  |  |
| `postMessage` | `{ postMessage(message, transfer) { if (!alive()) return; const c = clone(message, H.to, list(transfer)); task(() => w.dispatchEvent(g.__msgEvent(c.value, '', null, c.ports))); } }.` |  |  |

*Calls:* [`task`](src.js_fetch.c.md#task), [`clone`](src.shims.clone.js.md#clone), [`Worker.postMessage`](#worker-postmessage), [`alive`](#alive), [`def`](#def)

---

<a id="def"></a>

### `def`

`method` | [src/shims/worker.js:99](../../src/shims/worker.js#L99)

```javascript
def('close', { close() { s.closed = true; } }.close);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `close` |  |  |  |
| `closed` | `{ close() { s.` | `true; } }.close` |  |

*Calls:* [`def`](#def)

---

<a id="def"></a>

### `def`

`method` | [src/shims/worker.js:100](../../src/shims/worker.js#L100)

```javascript
def('importScripts', { importScripts(...urls) { if (type === 'module') throw new G.TypeError('importScripts is not available in a module worker.'); for (const u of urls.map(x => (/^(data|blob):/i.test(x) ? String(x) : new g.URL(String(x), /^(data|blob):/i.test(abs) ? H.base : abs).href))) EVAL(G, load(u, H.base), u); } }.importScripts);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `importScripts` |  |  |  |
| `{ importScripts(...urls) { if (type === 'module') throw new G.TypeError('importScripts is not available in a module worker.'); for (const u of urls.map(x => (/^(data|blob)` | `/i.test(x) ? String(x) : new g.URL(String(x), /^(data\|blob):/i.test(abs) ? H.base : abs).href))) EVAL(G, load(u, H.base), u); } }.importScripts` |  |  |

*Calls:* [`def`](#def), [`load`](#load)

---

<a id="def"></a>

### `def`

`method` | [src/shims/worker.js:102](../../src/shims/worker.js#L102)

```javascript
def('setTimeout', { setTimeout(f, ms, ...a) { return g.__later(timed(f, a), ms); } }.setTimeout); def('setInterval', { setInterval(f, ms, ...a) { return g.setInterval(timed(f, a), ms); } }.setInterval);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `setTimeout` |  |  |  |
| `setTimeout` | `{ setTimeout(f, ms, ...a) { return g.__later(timed(f, a), ms); } }.` |  |  |

*Calls:* [`def`](#def), [`timed`](#timed)

---

<a id="def"></a>

### `def`

`method` | [src/shims/worker.js:104](../../src/shims/worker.js#L104)

```javascript
def('requestAnimationFrame', { requestAnimationFrame(f) { return g.requestAnimationFrame(t => { if (alive()) run(() => f.call(G, t)); }); } }.requestAnimationFrame); def('cancelAnimationFrame', g.cancelAnimationFrame);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `requestAnimationFrame` |  |  |  |
| `requestAnimationFrame` | `{ requestAnimationFrame(f) { return g.requestAnimationFrame(t => { if (alive()) run(() => f.call(G, t)); }); } }.` |  |  |

*Calls:* [`alive`](#alive), [`def`](#def)

---
