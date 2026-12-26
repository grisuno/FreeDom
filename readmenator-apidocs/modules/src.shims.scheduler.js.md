# `src/shims/scheduler.js`

> Source: [src/shims/scheduler.js:1](../../src/shims/scheduler.js#L1) | language `js` | coverage 11.8% | [API index](../index.md)

Prioritized Task Scheduling (spec/js_web.md 11): one task a turn, the most urgent first.

## Contents

- **Classes:** [`Scheduler`](#scheduler), [`TaskPriorityChangeEvent`](#taskprioritychangeevent), [`TaskController`](#taskcontroller)
- **Functions:** [`pump`](#pump), [`arm`](#arm), [`post`](#post), [`stop`](#stop), [`enter`](#enter), [`fixed`](#fixed)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class Scheduler
    Scheduler : constructor()
    Scheduler : postTask()
    Scheduler : yield()
    class TaskPriorityChangeEvent
    TaskPriorityChangeEvent : constructor()
    TaskPriorityChangeEvent : previousPriority()
    class TaskController
    TaskController : constructor()
    TaskController : setPriority()
    class AbortController
    AbortController <|-- TaskController
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_scheduler_js__pump(["pump"])
    n_src_shims_scheduler_js__arm(["arm"])
    n_src_shims_scheduler_js__post(["post"])
    n_src_shims_scheduler_js__enter(["enter"])
    n_src_shims_scheduler_js__Scheduler_postTask(["Scheduler.postTask"])
    n_src_shims_scheduler_js__fixed(["fixed"])
    n_src_shims_scheduler_js__Scheduler_yield(["Scheduler.yield"])
    n_src_shims_scheduler_js__TaskPriorityChangeEvent_constructor(["TaskPriorityChangeEvent.constructor"])
    n_src_shims_scheduler_js__Scheduler_constructor(["Scheduler.constructor"])
    n_src_shims_scheduler_js__TaskController_constructor(["TaskController.constructor"])
    n_src_shims_scheduler_js__TaskController_setPriority(["TaskController.setPriority"])
    n_src_shims_scheduler_js__TaskPriorityChangeEvent(["TaskPriorityChangeEvent"])
    n_include_ext_api_h__res["ext_api.res"]
    n_src_shims_web_audio_js__go["web_audio.go"]
    n_src_shims_scheduler_js__stop(["stop"])
    n_src_shims_storage_js__drop["storage.drop"]
    n_src_dnr_c__priority["dnr.priority"]
    n_src_shims_scheduler_js__pump --> n_src_shims_scheduler_js__arm
    n_src_shims_scheduler_js__post --> n_src_shims_scheduler_js__enter
    n_src_shims_scheduler_js__enter --> n_src_shims_scheduler_js__arm
    n_src_shims_scheduler_js__Scheduler_postTask --> n_src_shims_scheduler_js__fixed
    n_src_shims_scheduler_js__Scheduler_postTask --> n_src_shims_scheduler_js__post
    n_src_shims_scheduler_js__Scheduler_yield --> n_src_shims_scheduler_js__post
    n_src_shims_scheduler_js__TaskPriorityChangeEvent_constructor --> n_src_shims_scheduler_js__Scheduler_constructor
    n_src_shims_scheduler_js__TaskController_constructor --> n_src_shims_scheduler_js__Scheduler_constructor
    n_src_shims_scheduler_js__TaskController_setPriority --> n_src_shims_scheduler_js__TaskPriorityChangeEvent
    n_src_shims_scheduler_js__post -.-> n_include_ext_api_h__res
    n_src_shims_scheduler_js__post -.-> n_src_shims_web_audio_js__go
    n_src_shims_scheduler_js__stop -.-> n_src_shims_storage_js__drop
    n_src_shims_scheduler_js__Scheduler_postTask -.-> n_src_dnr_c__priority
    n_src_shims_scheduler_js__TaskPriorityChangeEvent_constructor -.-> n_src_dnr_c__priority
    n_src_shims_scheduler_js__TaskController_constructor -.-> n_src_dnr_c__priority
    n_src_shims_scheduler_js__TaskController_setPriority -.-> n_src_dnr_c__priority
```

## Classes

<a id="scheduler"></a>

### `Scheduler`

`class` | [src/shims/scheduler.js:29](../../src/shims/scheduler.js#L29)

```javascript
class Scheduler
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#scheduler-constructor) | method |  |
| [`postTask`](#scheduler-posttask) | method |  |
| [`yield`](#scheduler-yield) | method |  |

<a id="scheduler-constructor"></a>

#### `Scheduler.constructor`

`method` | [src/shims/scheduler.js:30](../../src/shims/scheduler.js#L30)

```javascript
constructor(k) { K.guard(k); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

*Called by:* [`TaskController.constructor`](#taskcontroller-constructor), [`TaskPriorityChangeEvent.constructor`](#taskprioritychangeevent-constructor)

<a id="scheduler-posttask"></a>

#### `Scheduler.postTask`

`method` | [src/shims/scheduler.js:31](../../src/shims/scheduler.js#L31)

```javascript
postTask(f, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` |  |  |  |
| `o` |  |  |  |

*Calls:* [`priority`](src.dnr.c.md#priority), [`fixed`](#fixed), [`post`](#post)

<a id="scheduler-yield"></a>

#### `Scheduler.yield`

`method` | [src/shims/scheduler.js:36](../../src/shims/scheduler.js#L36)

```javascript
yield() { return post(() => undefined, 'user-visible'); }
```

*Calls:* [`post`](#post)

---

<a id="taskprioritychangeevent"></a>

### `TaskPriorityChangeEvent`

`class` | [src/shims/scheduler.js:42](../../src/shims/scheduler.js#L42)

```javascript
class TaskPriorityChangeEvent extends g.Event
```

Bases: `g.Event`, `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#taskprioritychangeevent-constructor) | method |  |
| [`previousPriority`](#taskprioritychangeevent-previouspriority) | method |  |

<a id="taskprioritychangeevent-constructor"></a>

#### `TaskPriorityChangeEvent.constructor`

`method` | [src/shims/scheduler.js:43](../../src/shims/scheduler.js#L43)

```javascript
constructor(type, o) { if (!o || o.previousPriority === undefined) throw new TypeError("TaskPriorityChangeEvent constructor: Missing required 'previousPriority' member of TaskPriorityChangeEventInit."); super(type, o); V.set(this, priority(o.previousPriority)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` |  |  |  |
| `o` |  |  |  |

*Calls:* [`priority`](src.dnr.c.md#priority), [`Scheduler.constructor`](#scheduler-constructor)

<a id="taskprioritychangeevent-previouspriority"></a>

#### `TaskPriorityChangeEvent.previousPriority`

`method` | [src/shims/scheduler.js:44](../../src/shims/scheduler.js#L44)

```javascript
get previousPriority() { return V.get(this); }
```

**Returns:** `get`

---

<a id="taskcontroller"></a>

### `TaskController`

`class` | [src/shims/scheduler.js:51](../../src/shims/scheduler.js#L51)

```javascript
class TaskController extends g.AbortController
```

Bases: [`g.AbortController`](src.js_event_target.c.md#abortcontroller), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#taskcontroller-constructor) | method |  |
| [`setPriority`](#taskcontroller-setpriority) | method |  |

<a id="taskcontroller-constructor"></a>

#### `TaskController.constructor`

`method` | [src/shims/scheduler.js:52](../../src/shims/scheduler.js#L52)

```javascript
constructor(o) { super(); const p = o && o.priority !== undefined ? priority(o.priority) : 'user-visible'; Object.setPrototypeOf(this.signal, TaskSignal.prototype); V.set(this.signal, { p }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`priority`](src.dnr.c.md#priority), [`Scheduler.constructor`](#scheduler-constructor)

<a id="taskcontroller-setpriority"></a>

#### `TaskController.setPriority`

`method` | [src/shims/scheduler.js:53](../../src/shims/scheduler.js#L53)

```javascript
setPriority(p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |

*Calls:* [`priority`](src.dnr.c.md#priority), [`TaskPriorityChangeEvent`](#taskprioritychangeevent)

---

## Functions

<a id="pump"></a>

### `pump`

`function` | [src/shims/scheduler.js:9](../../src/shims/scheduler.js#L9)

```javascript
function pump()
```

*Calls:* [`arm`](#arm)

---

<a id="arm"></a>

### `arm`

`function` | [src/shims/scheduler.js:17](../../src/shims/scheduler.js#L17)

```javascript
function arm() { if (!armed && queue.length) { armed = true; soon(pump, 0); } }
```

*Called by:* [`enter`](#enter), [`pump`](#pump)

---

<a id="post"></a>

### `post`

`function` | [src/shims/scheduler.js:18](../../src/shims/scheduler.js#L18)

```javascript
function post(go, p, signal, delay)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `go` |  |  |  |
| `p` |  |  |  |
| `signal` |  |  |  |
| `delay` |  |  |  |

*Calls:* [`res`](include.ext_api.h.md#res), [`enter`](#enter), [`go`](src.shims.web_audio.js.md#go)

*Called by:* [`Scheduler.postTask`](#scheduler-posttask), [`Scheduler.yield`](#scheduler-yield)

---

<a id="stop"></a>

### `stop`

`function` | [src/shims/scheduler.js:23](../../src/shims/scheduler.js#L23)

```javascript
function stop() { drop(timer); const i = queue.indexOf(t); if (i >= 0) queue.splice(i, 1); rej(signal.reason); }
```

*Calls:* [`drop`](src.shims.storage.js.md#drop)

---

<a id="enter"></a>

### `enter`

`function` `const` | [src/shims/scheduler.js:25](../../src/shims/scheduler.js#L25)

```javascript
const enter = () => { t.n = ++seq; queue.push(t); arm(); };
```

*Calls:* [`arm`](#arm)

*Called by:* [`post`](#post)

---

<a id="fixed"></a>

### `fixed`

`function` | [src/shims/scheduler.js:39](../../src/shims/scheduler.js#L39)

```javascript
function fixed(s) { return g.AbortSignal.any([s]); }
```

An explicit priority wins over the signal's, which still aborts.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Called by:* [`Scheduler.postTask`](#scheduler-posttask)

---
