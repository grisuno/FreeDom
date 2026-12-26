# `src/shims/storage.js`

> Source: [src/shims/storage.js:1](../../src/shims/storage.js#L1) | language `js` | coverage 5.0% | [API index](../index.md)

Storage (HTML 12.2): named properties are the stored items, except where the interface has a member of that name (spec/web_storage.md). __mkStorage() = a new area with what the host needs of it.

## Contents

- **Classes:** [`Storage`](#storage)
- **Functions:** [`P`](#p), [`need`](#need), [`put`](#put), [`drop`](#drop), [`make`](#make), [`item`](#item)
- **Other Members:** [`set`](#set), [`deleteProperty`](#deleteproperty), [`defineProperty`](#defineproperty), [`seed`](#seed), [`take`](#take)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_storage_js__Storage_length(["Storage.length"])
    n_src_shims_storage_js__P(["P"])
    n_src_shims_storage_js__Storage_key(["Storage.key"])
    n_src_shims_storage_js__need(["need"])
    n_src_shims_storage_js__Storage_getItem(["Storage.getItem"])
    n_src_shims_storage_js__Storage_setItem(["Storage.setItem"])
    n_src_shims_storage_js__put(["put"])
    n_src_shims_storage_js__Storage_removeItem(["Storage.removeItem"])
    n_src_shims_storage_js__drop(["drop"])
    n_src_shims_storage_js__Storage_clear(["Storage.clear"])
    n_src_shims_storage_js__make(["make"])
    n_src_shims_storage_js__Storage(["Storage"])
    n_src_shims_storage_js__item(["item"])
    n_src_shims_storage_js__set(["set"])
    n_src_shims_storage_js__deleteProperty(["deleteProperty"])
    n_src_shims_storage_js__defineProperty(["defineProperty"])
    n_src_shims_storage_js__Storage_length --> n_src_shims_storage_js__P
    n_src_shims_storage_js__Storage_key --> n_src_shims_storage_js__P
    n_src_shims_storage_js__Storage_key --> n_src_shims_storage_js__need
    n_src_shims_storage_js__Storage_getItem --> n_src_shims_storage_js__P
    n_src_shims_storage_js__Storage_getItem --> n_src_shims_storage_js__need
    n_src_shims_storage_js__Storage_setItem --> n_src_shims_storage_js__P
    n_src_shims_storage_js__Storage_setItem --> n_src_shims_storage_js__need
    n_src_shims_storage_js__Storage_setItem --> n_src_shims_storage_js__put
    n_src_shims_storage_js__Storage_removeItem --> n_src_shims_storage_js__P
    n_src_shims_storage_js__Storage_removeItem --> n_src_shims_storage_js__drop
    n_src_shims_storage_js__Storage_removeItem --> n_src_shims_storage_js__need
    n_src_shims_storage_js__Storage_clear --> n_src_shims_storage_js__P
    n_src_shims_storage_js__make --> n_src_shims_storage_js__Storage
    n_src_shims_storage_js__make --> n_src_shims_storage_js__item
    n_src_shims_storage_js__set --> n_src_shims_storage_js__put
    n_src_shims_storage_js__deleteProperty --> n_src_shims_storage_js__drop
    n_src_shims_storage_js__deleteProperty --> n_src_shims_storage_js__item
    n_src_shims_storage_js__defineProperty --> n_src_shims_storage_js__put
```

## Classes

<a id="storage"></a>

### `Storage`

`class` | [src/shims/storage.js:15](../../src/shims/storage.js#L15)

```javascript
class Storage
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#storage-constructor) | method |  |
| [`length`](#storage-length) | method |  |
| [`key`](#storage-key) | method |  |
| [`getItem`](#storage-getitem) | method |  |
| [`setItem`](#storage-setitem) | method |  |
| [`removeItem`](#storage-removeitem) | method |  |
| [`clear`](#storage-clear) | method |  |

<a id="storage-constructor"></a>

#### `Storage.constructor`

`method` | [src/shims/storage.js:16](../../src/shims/storage.js#L16)

```javascript
constructor(k) { K.guard(k); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

<a id="storage-length"></a>

#### `Storage.length`

`method` | [src/shims/storage.js:17](../../src/shims/storage.js#L17)

```javascript
get length() { return P(this).m.size; }
```

**Returns:** `get`

*Calls:* [`P`](#p)

<a id="storage-key"></a>

#### `Storage.key`

`method` | [src/shims/storage.js:18](../../src/shims/storage.js#L18)

```javascript
key(index) { need(1, arguments.length, 'key'); const a = P(this); let i = index >>> 0; if (i >= a.m.size) return null; for (const k of a.m.keys()) if (i-- === 0) return k; return null; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `index` |  |  |  |

*Calls:* [`P`](#p), [`need`](#need)

<a id="storage-getitem"></a>

#### `Storage.getItem`

`method` | [src/shims/storage.js:19](../../src/shims/storage.js#L19)

```javascript
getItem(key) { need(1, arguments.length, 'getItem'); const a = P(this); key = String(key); return a.m.has(key) ? a.m.get(key) : null; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` |  |  |  |

*Calls:* [`P`](#p), [`need`](#need)

<a id="storage-setitem"></a>

#### `Storage.setItem`

`method` | [src/shims/storage.js:20](../../src/shims/storage.js#L20)

```javascript
setItem(key, value) { need(2, arguments.length, 'setItem'); put(P(this), String(key), String(value)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` |  |  |  |
| `value` |  |  |  |

*Calls:* [`P`](#p), [`need`](#need), [`put`](#put)

<a id="storage-removeitem"></a>

#### `Storage.removeItem`

`method` | [src/shims/storage.js:21](../../src/shims/storage.js#L21)

```javascript
removeItem(key) { need(1, arguments.length, 'removeItem'); drop(P(this), String(key)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `key` |  |  |  |

*Calls:* [`P`](#p), [`drop`](#drop), [`need`](#need)

<a id="storage-clear"></a>

#### `Storage.clear`

`method` | [src/shims/storage.js:22](../../src/shims/storage.js#L22)

```javascript
clear() { const a = P(this); if (a.m.size) { a.m.clear(); a.bytes = 0; a.dirty = true; } }
```

*Calls:* [`P`](#p)

---

## Functions

<a id="p"></a>

### `P`

`function` | [src/shims/storage.js:7](../../src/shims/storage.js#L7)

```javascript
function P(s) { const a = areas.get(s); if (!a) throw new TypeError("'getItem' called on an object that does not implement interface Storage."); return a; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Called by:* [`Storage.clear`](#storage-clear), [`Storage.getItem`](#storage-getitem), [`Storage.key`](#storage-key), [`Storage.length`](#storage-length), [`Storage.removeItem`](#storage-removeitem), [`Storage.setItem`](#storage-setitem)

---

<a id="need"></a>

### `need`

`function` | [src/shims/storage.js:8](../../src/shims/storage.js#L8)

```javascript
function need(n, got, name) { if (got < n) throw new TypeError(`Storage.${name}: At least ${n} argument${n > 1 ? 's' : ''} required, but only ${got} passed`); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `got` |  |  |  |
| `name` |  |  |  |

*Called by:* [`Storage.getItem`](#storage-getitem), [`Storage.key`](#storage-key), [`Storage.removeItem`](#storage-removeitem), [`Storage.setItem`](#storage-setitem), [`preds`](src.shims.xpath.js.md#preds), [`primary`](src.shims.xpath.js.md#primary), [`step`](src.shims.xpath.js.md#step)

---

<a id="put"></a>

### `put`

`function` | [src/shims/storage.js:9](../../src/shims/storage.js#L9)

```javascript
function put(a, k, v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `k` |  |  |  |
| `v` |  |  |  |

*Called by:* [`Storage.setItem`](#storage-setitem), [`defineProperty`](#defineproperty), [`set`](#set)

---

<a id="drop"></a>

### `drop`

`function` | [src/shims/storage.js:14](../../src/shims/storage.js#L14)

```javascript
function drop(a, k) { if (a.m.has(k)) { a.bytes -= size(k) + size(a.m.get(k)); a.m.delete(k); a.dirty = true; } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `k` |  |  |  |

*Called by:* [`addons_free`](gui.bui_addons.c.md#addons_free), [`addons_press`](gui.bui_addons.c.md#addons_press), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`bbc_free`](src.blur_cache.c.md#bbc_free), [`imc_clear`](src.img_memo.c.md#imc_clear), [`imc_put`](src.img_memo.c.md#imc_put), [`mkc_clear`](src.mask_cache.c.md#mkc_clear), [`mkc_put`](src.mask_cache.c.md#mkc_put), [`mst_add`](src.mse_store.c.md#mst_add), [`mst_remove`](src.mse_store.c.md#mst_remove), [`nameOf`](src.shims.motion.js.md#nameof), [`stop`](src.shims.scheduler.js.md#stop) and 2 more

---

<a id="make"></a>

### `make`

`function` | [src/shims/storage.js:26](../../src/shims/storage.js#L26)

```javascript
function make()
```

*Calls:* [`Storage`](#storage), [`item`](#item)

---

<a id="item"></a>

### `item`

`function` `const` | [src/shims/storage.js:28](../../src/shims/storage.js#L28)

```javascript
const item = (o, k) => typeof k === 'string' && a.m.has(k) && !(k in o);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |

*Called by:* [`deleteProperty`](#deleteproperty), [`make`](#make)

---

## Other Members

<a id="set"></a>

### `set`

`method` | [src/shims/storage.js:31](../../src/shims/storage.js#L31)

```javascript
set(o, k, v, r) { if (typeof k !== 'string' || r !== px) return R.set(o, k, v, r === px ? o : r); put(a, k, String(v)); return true; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |
| `v` |  |  |  |
| `r` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="deleteproperty"></a>

### `deleteProperty`

`method` | [src/shims/storage.js:33](../../src/shims/storage.js#L33)

```javascript
deleteProperty(o, k) { if (item(o, k)) { drop(a, k); return true; } return R.deleteProperty(o, k); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |

*Calls:* [`drop`](#drop), [`item`](#item)

---

<a id="defineproperty"></a>

### `defineProperty`

`method` | [src/shims/storage.js:36](../../src/shims/storage.js#L36)

```javascript
defineProperty(o, k, d) { if (typeof k !== 'string') return R.defineProperty(o, k, d); if (!('value' in d)) return false; put(a, k, String(d.value)); return true; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `k` |  |  |  |
| `d` |  |  |  |

*Calls:* [`put`](#put)

---

<a id="seed"></a>

### `seed`

`method` | [src/shims/storage.js:42](../../src/shims/storage.js#L42)

```javascript
seed(k, v) { if (!a.m.has(k)) { a.m.set(k, v); a.bytes += size(k) + size(v); } },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `v` |  |  |  |

---

<a id="take"></a>

### `take`

`method` | [src/shims/storage.js:43](../../src/shims/storage.js#L43)

```javascript
take() { if (!a.dirty) return null; a.dirty = false; const out = []; for (const [k, v] of a.m) out.push(k, v); return out; }
```

---
