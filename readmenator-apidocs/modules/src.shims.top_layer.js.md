# `src/shims/top_layer.js`

> Source: [src/shims/top_layer.js:1](../../src/shims/top_layer.js#L1) | language `js` | coverage 11.4% | [API index](../index.md)

Popover API, <dialog>'s modal half, invoker commands and CloseWatcher (HTML 6.12, 6.13, 4.11.4).

## Contents

- **Classes:** [`CloseWatcher`](#closewatcher)
- **Functions:** [`mark`](#mark), [`toggled`](#toggled), [`queueToggle`](#queuetoggle), [`check`](#check), [`owner`](#owner), [`show`](#show), [`hide`](#hide), [`closeDialog`](#closedialog), [`openDialog`](#opendialog), [`requestClose`](#requestclose), [`byId`](#byid), [`target`](#target), [`setTarget`](#settarget), [`command`](#command)
- **Other Members:** [`popover`](#popover), [`popover`](#popover), [`showPopover`](#showpopover), [`hidePopover`](#hidepopover), [`togglePopover`](#togglepopover), [`returnValue`](#returnvalue), [`closedBy`](#closedby), [`closedBy`](#closedby), [`show`](#show), [`close`](#close), [`popoverTargetElement`](#popovertargetelement), [`popoverTargetAction`](#popovertargetaction), [`popoverTargetAction`](#popovertargetaction), [`commandForElement`](#commandforelement), [`command`](#command)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class CloseWatcher
    CloseWatcher : constructor()
    CloseWatcher : requestClose()
    CloseWatcher : close()
    CloseWatcher : destroy()
    class EventTarget
    EventTarget <|-- CloseWatcher
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_top_layer_js__queueToggle(["queueToggle"])
    n_src_shims_top_layer_js__toggled(["toggled"])
    n_src_shims_top_layer_js__show(["show"])
    n_src_shims_top_layer_js__check(["check"])
    n_src_shims_top_layer_js__mark(["mark"])
    n_src_shims_top_layer_js__owner(["owner"])
    n_src_shims_top_layer_js__hide(["hide"])
    n_src_shims_top_layer_js__popover_49(["popover"])
    n_src_shims_top_layer_js__popover(["popover"])
    n_src_shims_top_layer_js__showPopover(["showPopover"])
    n_src_shims_top_layer_js__hidePopover(["hidePopover"])
    n_src_shims_top_layer_js__togglePopover(["togglePopover"])
    n_src_shims_top_layer_js__closeDialog(["closeDialog"])
    n_src_shims_top_layer_js__openDialog(["openDialog"])
    n_src_shims_top_layer_js__closedBy_79(["closedBy"])
    n_src_shims_top_layer_js__closedBy(["closedBy"])
    n_src_shims_top_layer_js__queueToggle --> n_src_shims_top_layer_js__toggled
    n_src_shims_top_layer_js__show --> n_src_shims_top_layer_js__check
    n_src_shims_top_layer_js__show --> n_src_shims_top_layer_js__mark
    n_src_shims_top_layer_js__show --> n_src_shims_top_layer_js__owner
    n_src_shims_top_layer_js__show --> n_src_shims_top_layer_js__queueToggle
    n_src_shims_top_layer_js__show --> n_src_shims_top_layer_js__toggled
    n_src_shims_top_layer_js__hide --> n_src_shims_top_layer_js__check
    n_src_shims_top_layer_js__hide --> n_src_shims_top_layer_js__mark
    n_src_shims_top_layer_js__hide --> n_src_shims_top_layer_js__queueToggle
    n_src_shims_top_layer_js__hide --> n_src_shims_top_layer_js__toggled
    n_src_shims_top_layer_js__popover_49 --> n_src_shims_top_layer_js__popover
    n_src_shims_top_layer_js__showPopover --> n_src_shims_top_layer_js__show
    n_src_shims_top_layer_js__hidePopover --> n_src_shims_top_layer_js__hide
    n_src_shims_top_layer_js__togglePopover --> n_src_shims_top_layer_js__check
    n_src_shims_top_layer_js__togglePopover --> n_src_shims_top_layer_js__hide
    n_src_shims_top_layer_js__togglePopover --> n_src_shims_top_layer_js__show
    n_src_shims_top_layer_js__closeDialog --> n_src_shims_top_layer_js__mark
    n_src_shims_top_layer_js__closeDialog --> n_src_shims_top_layer_js__queueToggle
    n_src_shims_top_layer_js__closeDialog --> n_src_shims_top_layer_js__toggled
    n_src_shims_top_layer_js__openDialog --> n_src_shims_top_layer_js__mark
    n_src_shims_top_layer_js__openDialog --> n_src_shims_top_layer_js__owner
    n_src_shims_top_layer_js__openDialog --> n_src_shims_top_layer_js__queueToggle
    n_src_shims_top_layer_js__openDialog --> n_src_shims_top_layer_js__toggled
    n_src_shims_top_layer_js__closedBy_79 --> n_src_shims_top_layer_js__closedBy
```

## Classes

<a id="closewatcher"></a>

### `CloseWatcher`

`class` | [src/shims/top_layer.js:131](../../src/shims/top_layer.js#L131)

```javascript
class CloseWatcher extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#closewatcher-constructor) | method | on = true; |
| [`requestClose`](#closewatcher-requestclose) | method |  |
| [`close`](#closewatcher-close) | method |  |
| [`destroy`](#closewatcher-destroy) | method |  |

<a id="closewatcher-constructor"></a>

#### `CloseWatcher.constructor`

`method` | [src/shims/top_layer.js:133](../../src/shims/top_layer.js#L133)

```javascript
constructor(o) { super(); watchers.push(this); if (o && o.signal) { if (o.signal.aborted) this.destroy(); else o.signal.addEventListener('abort', () => this.destroy()); } }
```

on = true;

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`CloseWatcher.destroy`](#closewatcher-destroy)

<a id="closewatcher-requestclose"></a>

#### `CloseWatcher.requestClose`

`method` | [src/shims/top_layer.js:134](../../src/shims/top_layer.js#L134)

```javascript
requestClose() { if (this.#on && this.dispatchEvent(new g.Event('cancel', { cancelable: true }))) this.close(); }
```

*Calls:* [`requestClose`](#requestclose)

<a id="closewatcher-close"></a>

#### `CloseWatcher.close`

`method` | [src/shims/top_layer.js:135](../../src/shims/top_layer.js#L135)

```javascript
close() { if (!this.#on) return; this.destroy(); this.dispatchEvent(new g.Event('close')); }
```

*Calls:* [`CloseWatcher.destroy`](#closewatcher-destroy), [`close`](#close)

<a id="closewatcher-destroy"></a>

#### `CloseWatcher.destroy`

`method` | [src/shims/top_layer.js:136](../../src/shims/top_layer.js#L136)

```javascript
destroy() { this.#on = false; const i = watchers.indexOf(this); if (i >= 0) watchers.splice(i, 1); }
```

*Called by:* [`il_close`](src.image_loader.c.md#il_close), [`CloseWatcher.close`](#closewatcher-close), [`CloseWatcher.constructor`](#closewatcher-constructor)

---

## Functions

<a id="mark"></a>

### `mark`

`function` `const` | [src/shims/top_layer.js:9](../../src/shims/top_layer.js#L9)

```javascript
const mark = (e, v) => { if (v) e.setAttribute(MARK, v); else e.removeAttribute(MARK); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `v` |  |  |  |

*Called by:* [`closeDialog`](#closedialog), [`hide`](#hide), [`openDialog`](#opendialog), [`show`](#show)

---

<a id="toggled"></a>

### `toggled`

`function` `const` | [src/shims/top_layer.js:12](../../src/shims/top_layer.js#L12)

```javascript
const toggled = (e, type, was, is, source, cancelable) => e.dispatchEvent(new g.ToggleEvent(type, { oldState: was, newState: is, cancelable: !!cancelable, source: source || null }));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `type` |  |  |  |
| `was` |  |  |  |
| `is` |  |  |  |
| `source` |  |  |  |
| `cancelable` |  |  |  |

*Called by:* [`closeDialog`](#closedialog), [`hide`](#hide), [`openDialog`](#opendialog), [`queueToggle`](#queuetoggle), [`show`](#show)

---

<a id="queuetoggle"></a>

### `queueToggle`

`function` `const` | [src/shims/top_layer.js:13](../../src/shims/top_layer.js#L13)

```javascript
const queueToggle = (e, was, is, source) => { const s = state.get(e) || {}; state.set(e, s); if (s.queued) { s.queued.is = is; return; } s.queued = { was, is }; g.setTimeout(() => { const q = s.queued; s.queued = null; toggled(e, 'toggle', q.was, q.is, source); }, 0); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `was` |  |  |  |
| `is` |  |  |  |
| `source` |  |  |  |

*Calls:* [`toggled`](#toggled)

*Called by:* [`closeDialog`](#closedialog), [`hide`](#hide), [`openDialog`](#opendialog), [`show`](#show)

---

<a id="check"></a>

### `check`

`function` | [src/shims/top_layer.js:14](../../src/shims/top_layer.js#L14)

```javascript
function check(e, want)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `want` |  |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_ext_inject.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_media_probe.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_textfield.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_web_store.c.md#llvmfuzzertestoneinput), [`hide`](#hide), [`show`](#show), [`togglePopover`](#togglepopover), [`wst_decode_check`](src.web_storage.c.md#wst_decode_check), [`wst_foreach`](src.web_storage.c.md#wst_foreach), [`wst_pack`](src.web_storage.c.md#wst_pack), [`wst_replace`](src.web_storage.c.md#wst_replace)

---

<a id="owner"></a>

### `owner`

`function` | [src/shims/top_layer.js:22](../../src/shims/top_layer.js#L22)

```javascript
function owner(n)
```

The open auto popover an element belongs to: by containment, or through the control that opened it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Called by:* [`openDialog`](#opendialog), [`show`](#show)

---

<a id="show"></a>

### `show`

`function` | [src/shims/top_layer.js:27](../../src/shims/top_layer.js#L27)

```javascript
function show(e, source)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `source` |  |  |  |

*Calls:* [`check`](#check), [`mark`](#mark), [`owner`](#owner), [`queueToggle`](#queuetoggle), [`toggled`](#toggled)

*Called by:* [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`command`](#command), [`show`](#show), [`showPopover`](#showpopover), [`togglePopover`](#togglepopover)

---

<a id="hide"></a>

### `hide`

`function` | [src/shims/top_layer.js:37](../../src/shims/top_layer.js#L37)

```javascript
function hide(e, events, source)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `events` |  |  |  |
| `source` |  |  |  |

*Calls:* [`check`](#check), [`mark`](#mark), [`queueToggle`](#queuetoggle), [`toggled`](#toggled)

*Called by:* [`command`](#command), [`hidePopover`](#hidepopover), [`togglePopover`](#togglepopover)

---

<a id="closedialog"></a>

### `closeDialog`

`function` | [src/shims/top_layer.js:57](../../src/shims/top_layer.js#L57)

```javascript
function closeDialog(e, v, source)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `v` |  |  |  |
| `source` |  |  |  |

*Calls:* [`mark`](#mark), [`queueToggle`](#queuetoggle), [`toggled`](#toggled)

*Called by:* [`close`](#close), [`command`](#command)

---

<a id="opendialog"></a>

### `openDialog`

`function` | [src/shims/top_layer.js:66](../../src/shims/top_layer.js#L66)

```javascript
function openDialog(e, modal, source)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `modal` |  |  |  |
| `source` |  |  |  |

*Calls:* [`mark`](#mark), [`owner`](#owner), [`queueToggle`](#queuetoggle), [`toggled`](#toggled)

*Called by:* [`command`](#command), [`show`](#show)

---

<a id="requestclose"></a>

### `requestClose`

`function` | [src/shims/top_layer.js:75](../../src/shims/top_layer.js#L75)

```javascript
function requestClose(e, v, source) { if (e.hasAttribute('open') && e.dispatchEvent(new g.Event('cancel', { cancelable: true }))) closeDialog(e, v, source); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `v` |  |  |  |
| `source` |  |  |  |

*Called by:* [`CloseWatcher.requestClose`](#closewatcher-requestclose), [`close`](#close), [`command`](#command)

---

<a id="byid"></a>

### `byId`

`function` `const` | [src/shims/top_layer.js:85](../../src/shims/top_layer.js#L85)

```javascript
const byId = (e, a) => { const id = e.getAttribute(a); return id ? (e.getRootNode && e.getRootNode().getElementById ? e.getRootNode() : d).getElementById(id) : null; };
```

---- invokers ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `a` |  |  |  |

*Called by:* [`target`](#target)

---

<a id="target"></a>

### `target`

`function` `const` | [src/shims/top_layer.js:87](../../src/shims/top_layer.js#L87)

```javascript
const target = (e, k, a) => { const m = explicit.get(e); return m && m[k] && m[k].isConnected ? m[k] : byId(e, a); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `k` |  |  |  |
| `a` |  |  |  |

*Calls:* [`byId`](#byid)

*Called by:* [`commandForElement`](#commandforelement), [`popoverTargetElement`](#popovertargetelement)

---

<a id="settarget"></a>

### `setTarget`

`function` `const` | [src/shims/top_layer.js:88](../../src/shims/top_layer.js#L88)

```javascript
const setTarget = (e, k, a, v) => { let m = explicit.get(e); if (!m) explicit.set(e, m = {}); m[k] = v; if (v) e.setAttribute(a, v.id || ''); else e.removeAttribute(a); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `k` |  |  |  |
| `a` |  |  |  |
| `v` |  |  |  |

*Called by:* [`commandForElement`](#commandforelement), [`popoverTargetElement`](#popovertargetelement)

---

<a id="command"></a>

### `command`

`function` `const` | [src/shims/top_layer.js:99](../../src/shims/top_layer.js#L99)

```javascript
const command = (e, t, c) =>
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |
| `t` |  |  |  |
| `c` |  |  |  |

*Calls:* [`closeDialog`](#closedialog), [`hide`](#hide), [`openDialog`](#opendialog), [`requestClose`](#requestclose), [`show`](#show)

---

## Other Members

<a id="popover"></a>

### `popover`

`method` | [src/shims/top_layer.js:48](../../src/shims/top_layer.js#L48)

```javascript
get popover() { return kind(this); },
```

**Returns:** `get`

*Called by:* [`popover`](#popover)

---

<a id="popover"></a>

### `popover`

`method` | [src/shims/top_layer.js:49](../../src/shims/top_layer.js#L49)

```javascript
set popover(v) { if (v === null || v === undefined) this.removeAttribute('popover'); else this.setAttribute('popover', String(v)); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`popover`](#popover)

---

<a id="showpopover"></a>

### `showPopover`

`method` | [src/shims/top_layer.js:50](../../src/shims/top_layer.js#L50)

```javascript
showPopover(o) { show(this, src(o)); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`show`](#show)

---

<a id="hidepopover"></a>

### `hidePopover`

`method` | [src/shims/top_layer.js:51](../../src/shims/top_layer.js#L51)

```javascript
hidePopover() { hide(this, true); },
```

*Calls:* [`hide`](#hide)

---

<a id="togglepopover"></a>

### `togglePopover`

`method` | [src/shims/top_layer.js:52](../../src/shims/top_layer.js#L52)

```javascript
togglePopover(o) { const f = typeof o === 'boolean' ? o : o && o.force; if (open(this) && f !== true) hide(this, true); else if (!open(this) && f !== false) show(this, src(o)); else check(this, open(this)); return open(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`check`](#check), [`hide`](#hide), [`show`](#show)

---

<a id="returnvalue"></a>

### `returnValue`

`method` | [src/shims/top_layer.js:77](../../src/shims/top_layer.js#L77)

```javascript
get returnValue() { return returned.get(this) || ''; }, set returnValue(v) { returned.set(this, String(v)); },
```

**Returns:** `get`

---

<a id="closedby"></a>

### `closedBy`

`method` | [src/shims/top_layer.js:78](../../src/shims/top_layer.js#L78)

```javascript
get closedBy() { const v = K.lc(this.getAttribute('closedby') || ''); return v === 'any' || v === 'none' || v === 'closerequest' ? v : this.getAttribute(MARK) === 'm' ? 'closerequest' : 'none'; },
```

**Returns:** `get`

*Called by:* [`closedBy`](#closedby)

---

<a id="closedby"></a>

### `closedBy`

`method` | [src/shims/top_layer.js:79](../../src/shims/top_layer.js#L79)

```javascript
set closedBy(v) { this.setAttribute('closedby', String(v)); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`closedBy`](#closedby)

---

<a id="show"></a>

### `show`

`method` | [src/shims/top_layer.js:80](../../src/shims/top_layer.js#L80)

```javascript
show() { openDialog(this, false); }, showModal() { openDialog(this, true); },
```

*Calls:* [`openDialog`](#opendialog), [`show`](#show)

---

<a id="close"></a>

### `close`

`method` | [src/shims/top_layer.js:81](../../src/shims/top_layer.js#L81)

```javascript
close(v) { closeDialog(this, v); }, requestClose(v) { requestClose(this, v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`closeDialog`](#closedialog), [`requestClose`](#requestclose)

*Called by:* [`CloseWatcher.close`](#closewatcher-close)

---

<a id="popovertargetelement"></a>

### `popoverTargetElement`

`method` | [src/shims/top_layer.js:90](../../src/shims/top_layer.js#L90)

```javascript
get popoverTargetElement() { return target(this, 'p', 'popovertarget'); }, set popoverTargetElement(v) { setTarget(this, 'p', 'popovertarget', v); },
```

**Returns:** `get`

*Calls:* [`setTarget`](#settarget), [`target`](#target)

---

<a id="popovertargetaction"></a>

### `popoverTargetAction`

`method` | [src/shims/top_layer.js:91](../../src/shims/top_layer.js#L91)

```javascript
get popoverTargetAction() { const v = K.lc(this.getAttribute('popovertargetaction') || ''); return v === 'show' || v === 'hide' ? v : 'toggle'; },
```

**Returns:** `get`

*Called by:* [`popoverTargetAction`](#popovertargetaction)

---

<a id="popovertargetaction"></a>

### `popoverTargetAction`

`method` | [src/shims/top_layer.js:92](../../src/shims/top_layer.js#L92)

```javascript
set popoverTargetAction(v) { this.setAttribute('popovertargetaction', String(v)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`popoverTargetAction`](#popovertargetaction)

---

<a id="commandforelement"></a>

### `commandForElement`

`method` | [src/shims/top_layer.js:96](../../src/shims/top_layer.js#L96)

```javascript
get commandForElement() { return target(this, 'c', 'commandfor'); }, set commandForElement(v) { setTarget(this, 'c', 'commandfor', v); },
```

**Returns:** `get`

*Calls:* [`setTarget`](#settarget), [`target`](#target)

---

<a id="command"></a>

### `command`

`method` | [src/shims/top_layer.js:97](../../src/shims/top_layer.js#L97)

```javascript
get command() { const v = this.getAttribute('command') || '', l = K.lc(v); return v.startsWith('--') ? v : COMMANDS.includes(l) ? l : ''; }, set command(v) { this.setAttribute('command', String(v)); }
```

**Returns:** `get`

---
