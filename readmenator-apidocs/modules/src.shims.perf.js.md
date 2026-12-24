# `src/shims/perf.js`

> Source: [src/shims/perf.js:1](../../src/shims/perf.js#L1) | language `js` | coverage 4.9% | [API index](../index.md)

User Timing, the performance timeline and PerformanceObserver (spec/js_web.md 4).

Entries are what the page itself marked, its own navigation and its own first paint, on the page's clock.

## Contents

- **Classes:** [`PerformanceEntry`](#performanceentry), [`PerformanceMark`](#performancemark), [`PerformanceMeasure`](#performancemeasure), [`PerformancePaintTiming`](#performancepainttiming), [`PerformanceResourceTiming`](#performanceresourcetiming), [`PerformanceNavigationTiming`](#performancenavigationtiming), [`PerformanceObserverEntryList`](#performanceobserverentrylist), [`PerformanceObserver`](#performanceobserver), [`EventCounts`](#eventcounts)
- **Functions:** [`perf`](#perf), [`now`](#now), [`byTime`](#bytime), [`flush`](#flush), [`wake`](#wake), [`push`](#push), [`navigation`](#navigation), [`at`](#at), [`clear`](#clear)
- **Other Members:** [`getEntries`](#getentries), [`getEntriesByType`](#getentriesbytype), [`getEntriesByName`](#getentriesbyname), [`mark`](#mark), [`measure`](#measure), [`clearMarks`](#clearmarks), [`eventCounts`](#eventcounts), [`toJSON`](#tojson)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class PerformanceEntry
    PerformanceEntry : constructor()
    PerformanceEntry : name()
    PerformanceEntry : startTime()
    PerformanceEntry : toJSON()
    class PerformanceMark
    PerformanceMark : constructor()
    PerformanceMark : detail()
    class PerformanceMeasure
    class PerformancePaintTiming
    class PerformanceResourceTiming
    class PerformanceNavigationTiming
    class PerformanceObserverEntryList
    PerformanceObserverEntryList : getEntries()
    PerformanceObserverEntryList : getEntriesByType()
    PerformanceObserverEntryList : getEntriesByName()
    class PerformanceObserver
    PerformanceObserver : constructor()
    PerformanceObserver : observe()
    PerformanceObserver : disconnect()
    PerformanceObserver : takeRecords()
    PerformanceObserver : supportedEntryTypes()
    class EventCounts
    PerformanceEntry <|-- PerformanceMark
    PerformanceEntry <|-- PerformanceMeasure
    PerformanceEntry <|-- PerformancePaintTiming
    PerformanceEntry <|-- PerformanceResourceTiming
    PerformanceResourceTiming <|-- PerformanceNavigationTiming
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_perf_js__now(["now"])
    n_src_shims_perf_js__perf(["perf"])
    n_src_shims_perf_js__PerformanceMark_constructor(["PerformanceMark.constructor"])
    n_src_shims_perf_js__PerformanceEntry_constructor(["PerformanceEntry.constructor"])
    n_src_shims_perf_js__PerformanceObserver_constructor(["PerformanceObserver.constructor"])
    n_src_shims_perf_js__PerformanceObserver_observe(["PerformanceObserver.observe"])
    n_src_shims_perf_js__wake(["wake"])
    n_src_shims_perf_js__at(["at"])
    n_src_shims_perf_js__getEntries(["getEntries"])
    n_src_shims_perf_js__PerformanceObserverEntryList_getEntries(["PerformanceObserverEntryList.getEntries"])
    n_src_shims_perf_js__navigation(["navigation"])
    n_src_shims_perf_js__getEntriesByType(["getEntriesByType"])
    n_src_shims_perf_js__PerformanceObserverEntryList_getEntriesByType(["PerformanceObserverEntryList.getEntriesByType"])
    n_src_shims_perf_js__getEntriesByName(["getEntriesByName"])
    n_src_shims_perf_js__PerformanceObserverEntryList_getEntriesByName(["PerformanceObserverEntryList.getEntriesByName"])
    n_src_shims_perf_js__mark(["mark"])
    n_src_shims_perf_js__PerformanceMark(["PerformanceMark"])
    n_src_shims_perf_js__push(["push"])
    n_src_shims_perf_js__measure(["measure"])
    n_src_shims_perf_js__PerformanceMeasure(["PerformanceMeasure"])
    n_src_shims_perf_js__clearMarks(["clearMarks"])
    n_src_shims_perf_js__clear(["clear"])
    n_src_shims_perf_js__toJSON(["toJSON"])
    n_src_shims_perf_js__PerformanceEntry_toJSON(["PerformanceEntry.toJSON"])
    n_src_shims_perf_js__now --> n_src_shims_perf_js__perf
    n_src_shims_perf_js__PerformanceMark_constructor --> n_src_shims_perf_js__PerformanceEntry_constructor
    n_src_shims_perf_js__PerformanceMark_constructor --> n_src_shims_perf_js__now
    n_src_shims_perf_js__PerformanceObserver_constructor --> n_src_shims_perf_js__PerformanceEntry_constructor
    n_src_shims_perf_js__PerformanceObserver_observe --> n_src_shims_perf_js__wake
    n_src_shims_perf_js__at --> n_src_shims_perf_js__perf
    n_src_shims_perf_js__getEntries --> n_src_shims_perf_js__PerformanceObserverEntryList_getEntries
    n_src_shims_perf_js__getEntries --> n_src_shims_perf_js__navigation
    n_src_shims_perf_js__getEntriesByType --> n_src_shims_perf_js__PerformanceObserverEntryList_getEntriesByType
    n_src_shims_perf_js__getEntriesByType --> n_src_shims_perf_js__navigation
    n_src_shims_perf_js__getEntriesByName --> n_src_shims_perf_js__PerformanceObserverEntryList_getEntriesByName
    n_src_shims_perf_js__getEntriesByName --> n_src_shims_perf_js__navigation
    n_src_shims_perf_js__mark --> n_src_shims_perf_js__PerformanceMark
    n_src_shims_perf_js__mark --> n_src_shims_perf_js__push
    n_src_shims_perf_js__measure --> n_src_shims_perf_js__PerformanceMeasure
    n_src_shims_perf_js__measure --> n_src_shims_perf_js__at
    n_src_shims_perf_js__measure --> n_src_shims_perf_js__now
    n_src_shims_perf_js__measure --> n_src_shims_perf_js__push
    n_src_shims_perf_js__clearMarks --> n_src_shims_perf_js__clear
    n_src_shims_perf_js__toJSON --> n_src_shims_perf_js__PerformanceEntry_toJSON
```

## Classes

<a id="performanceentry"></a>

### `PerformanceEntry`

`class` | [src/shims/perf.js:8](../../src/shims/perf.js#L8)

```javascript
class PerformanceEntry
```

Subclasses: [`PerformanceMark`](#performancemark), [`PerformanceMeasure`](#performancemeasure), [`PerformancePaintTiming`](#performancepainttiming), [`PerformanceResourceTiming`](#performanceresourcetiming)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#performanceentry-constructor) | method |  |
| [`name`](#performanceentry-name) | method |  |
| [`startTime`](#performanceentry-starttime) | method |  |
| [`toJSON`](#performanceentry-tojson) | method |  |

<a id="performanceentry-constructor"></a>

#### `PerformanceEntry.constructor`

`method` | [src/shims/perf.js:9](../../src/shims/perf.js#L9)

```javascript
constructor(k, v) { K.guard(k); V.set(this, v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `v` |  |  |  |

*Called by:* [`PerformanceMark.constructor`](#performancemark-constructor), [`PerformanceObserver.constructor`](#performanceobserver-constructor)

<a id="performanceentry-name"></a>

#### `PerformanceEntry.name`

`method` | [src/shims/perf.js:10](../../src/shims/perf.js#L10)

```javascript
get name() { return V.get(this).name; } get entryType() { return V.get(this).entryType; }
```

**Returns:** `get`

<a id="performanceentry-starttime"></a>

#### `PerformanceEntry.startTime`

`method` | [src/shims/perf.js:11](../../src/shims/perf.js#L11)

```javascript
get startTime() { return V.get(this).startTime; } get duration() { return V.get(this).duration; }
```

**Returns:** `get`

<a id="performanceentry-tojson"></a>

#### `PerformanceEntry.toJSON`

`method` | [src/shims/perf.js:12](../../src/shims/perf.js#L12)

```javascript
toJSON() { const o = {}; for (const k in this) if (typeof this[k] !== 'function') o[k] = this[k]; return o; }
```

*Called by:* [`toJSON`](#tojson)

---

<a id="performancemark"></a>

### `PerformanceMark`

`class` | [src/shims/perf.js:14](../../src/shims/perf.js#L14)

```javascript
class PerformanceMark extends PerformanceEntry
```

Bases: [`PerformanceEntry`](#performanceentry)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#performancemark-constructor) | method |  |
| [`detail`](#performancemark-detail) | method |  |

<a id="performancemark-constructor"></a>

#### `PerformanceMark.constructor`

`method` | [src/shims/perf.js:15](../../src/shims/perf.js#L15)

```javascript
constructor(name, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `o` |  |  |  |

*Calls:* [`PerformanceEntry.constructor`](#performanceentry-constructor), [`now`](#now)

<a id="performancemark-detail"></a>

#### `PerformanceMark.detail`

`method` | [src/shims/perf.js:21](../../src/shims/perf.js#L21)

```javascript
get detail() { return V.get(this).detail; }
```

**Returns:** `get`

---

<a id="performancemeasure"></a>

### `PerformanceMeasure`

`class` | [src/shims/perf.js:23](../../src/shims/perf.js#L23)

```javascript
class PerformanceMeasure extends PerformanceEntry { get detail() { return V.get(this).detail; } }
```

Bases: [`PerformanceEntry`](#performanceentry)

---

<a id="performancepainttiming"></a>

### `PerformancePaintTiming`

`class` | [src/shims/perf.js:24](../../src/shims/perf.js#L24)

```javascript
class PerformancePaintTiming extends PerformanceEntry {}
```

Bases: [`PerformanceEntry`](#performanceentry)

---

<a id="performanceresourcetiming"></a>

### `PerformanceResourceTiming`

`class` | [src/shims/perf.js:25](../../src/shims/perf.js#L25)

```javascript
class PerformanceResourceTiming extends PerformanceEntry {}
```

Bases: [`PerformanceEntry`](#performanceentry)

Subclasses: [`PerformanceNavigationTiming`](#performancenavigationtiming)

---

<a id="performancenavigationtiming"></a>

### `PerformanceNavigationTiming`

`class` | [src/shims/perf.js:26](../../src/shims/perf.js#L26)

```javascript
class PerformanceNavigationTiming extends PerformanceResourceTiming {}
```

Bases: [`PerformanceResourceTiming`](#performanceresourcetiming)

---

<a id="performanceobserverentrylist"></a>

### `PerformanceObserverEntryList`

`class` | [src/shims/perf.js:33](../../src/shims/perf.js#L33)

```javascript
class PerformanceObserverEntryList
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`getEntries`](#performanceobserverentrylist-getentries) | method | l; constructor(k, l) { K.guard(k); this.#l = l.slice().sort(byTime); } |
| [`getEntriesByType`](#performanceobserverentrylist-getentriesbytype) | method |  |
| [`getEntriesByName`](#performanceobserverentrylist-getentriesbyname) | method |  |

<a id="performanceobserverentrylist-getentries"></a>

#### `PerformanceObserverEntryList.getEntries`

`method` | [src/shims/perf.js:35](../../src/shims/perf.js#L35)

```javascript
getEntries() { return this.#l.slice(); }
```

l; constructor(k, l) { K.guard(k); this.#l = l.slice().sort(byTime); }

*Called by:* [`getEntries`](#getentries)

<a id="performanceobserverentrylist-getentriesbytype"></a>

#### `PerformanceObserverEntryList.getEntriesByType`

`method` | [src/shims/perf.js:36](../../src/shims/perf.js#L36)

```javascript
getEntriesByType(t) { return this.#l.filter(e => e.entryType === String(t)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Called by:* [`getEntriesByType`](#getentriesbytype)

<a id="performanceobserverentrylist-getentriesbyname"></a>

#### `PerformanceObserverEntryList.getEntriesByName`

`method` | [src/shims/perf.js:37](../../src/shims/perf.js#L37)

```javascript
getEntriesByName(n, t) { return this.#l.filter(e => e.name === String(n) && (t === undefined || e.entryType === String(t))); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `t` |  |  |  |

*Called by:* [`getEntriesByName`](#getentriesbyname)

---

<a id="performanceobserver"></a>

### `PerformanceObserver`

`class` | [src/shims/perf.js:43](../../src/shims/perf.js#L43)

```javascript
class PerformanceObserver
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#performanceobserver-constructor) | method |  |
| [`observe`](#performanceobserver-observe) | method |  |
| [`disconnect`](#performanceobserver-disconnect) | method |  |
| [`takeRecords`](#performanceobserver-takerecords) | method |  |
| [`supportedEntryTypes`](#performanceobserver-supportedentrytypes) | method |  |

<a id="performanceobserver-constructor"></a>

#### `PerformanceObserver.constructor`

`method` | [src/shims/perf.js:44](../../src/shims/perf.js#L44)

```javascript
constructor(cb) { if (typeof cb !== 'function') throw new TypeError('PerformanceObserver constructor: Argument 1 is not callable.'); V.set(this, { cb, types: new Set(), q: [], mode: null }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cb` |  |  |  |

*Calls:* [`PerformanceEntry.constructor`](#performanceentry-constructor)

<a id="performanceobserver-observe"></a>

#### `PerformanceObserver.observe`

`method` | [src/shims/perf.js:45](../../src/shims/perf.js#L45)

```javascript
observe(o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`wake`](#wake)

<a id="performanceobserver-disconnect"></a>

#### `PerformanceObserver.disconnect`

`method` | [src/shims/perf.js:55](../../src/shims/perf.js#L55)

```javascript
disconnect() { const s = V.get(this); s.q = []; s.types.clear(); s.mode = null; obs.delete(this); }
```

<a id="performanceobserver-takerecords"></a>

#### `PerformanceObserver.takeRecords`

`method` | [src/shims/perf.js:56](../../src/shims/perf.js#L56)

```javascript
takeRecords() { const s = V.get(this), q = s.q; s.q = []; return q; }
```

<a id="performanceobserver-supportedentrytypes"></a>

#### `PerformanceObserver.supportedEntryTypes`

`method` `static` | [src/shims/perf.js:57](../../src/shims/perf.js#L57)

```javascript
static get supportedEntryTypes() { return TYPES; }
```

**Returns:** `get`

---

<a id="eventcounts"></a>

### `EventCounts`

`class` | [src/shims/perf.js:96](../../src/shims/perf.js#L96)

```javascript
class EventCounts { #m = new Map(); constructor(k) { K.guard(k); } get size() { return this.#m.size; } get(k) { return this.#m.get(String(k)); } has(k) { return this.#m.has(String(k)); } keys() { return this.#m.keys(); } values() { return this.#m.values(); } entries() { return this.#m.entries(); } forEach(f, t) { this.#m.forEach(f, t); } [Symbol.iterator]() { return this.#m.entries(); } }
```

---

## Functions

<a id="perf"></a>

### `perf`

`function` `const` | [src/shims/perf.js:6](../../src/shims/perf.js#L6)

```javascript
const perf = () => g.performance;
```

*Called by:* [`at`](#at), [`now`](#now)

---

<a id="now"></a>

### `now`

`function` `const` | [src/shims/perf.js:7](../../src/shims/perf.js#L7)

```javascript
const now = () => { const p = perf(); return p && typeof p.now === 'function' ? p.now() : 0; };
```

*Calls:* [`perf`](#perf)

*Called by:* [`PerformanceMark.constructor`](#performancemark-constructor), [`measure`](#measure)

---

<a id="bytime"></a>

### `byTime`

`function` `const` | [src/shims/perf.js:32](../../src/shims/perf.js#L32)

```javascript
const byTime = (a, b) => a.startTime - b.startTime;
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |

---

<a id="flush"></a>

### `flush`

`function` | [src/shims/perf.js:41](../../src/shims/perf.js#L41)

```javascript
function flush() { sched = false; for (const o of [...obs]) { const s = V.get(o); if (!s.q.length) continue; const l = new PerformanceObserverEntryList(K.KEY, s.q); s.q = []; try { s.cb.call(o, l, o, { droppedEntriesCount: 0 }); } catch (e) { g.reportError(e); } } }
```

*Called by:* [`constructor`](src.shims.streams.js.md#constructor), [`compile`](src.shims.url_pattern.js.md#compile)

---

<a id="wake"></a>

### `wake`

`function` | [src/shims/perf.js:42](../../src/shims/perf.js#L42)

```javascript
function wake() { if (!sched) { sched = true; g.setTimeout(flush, 0); } }
```

*Called by:* [`PerformanceObserver.observe`](#performanceobserver-observe)

---

<a id="push"></a>

### `push`

`function` | [src/shims/perf.js:60](../../src/shims/perf.js#L60)

```javascript
function push(e) { if (log.length < MAX) log.push(e); let any = false; for (const o of obs) { const s = V.get(o); if (s.types.has(e.entryType) && s.q.length < MAX) { s.q.push(e); any = true; } } if (any) wake(); return e; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Called by:* [`cix_candidates`](src.css_index.c.md#cix_candidates), [`fg_add`](src.file_grant.c.md#fg_add), [`jg_decode`](src.js_geom.c.md#jg_decode), [`mark`](#mark), [`measure`](#measure)

---

<a id="navigation"></a>

### `navigation`

`function` | [src/shims/perf.js:64](../../src/shims/perf.js#L64)

```javascript
function navigation() { if (!navEntry) { nav.name = String(g.location && g.location.href || ''); navEntry = new PerformanceNavigationTiming(K.KEY, nav); log.unshift(navEntry); } return navEntry; }
```

*Called by:* [`getEntries`](#getentries), [`getEntriesByName`](#getentriesbyname), [`getEntriesByType`](#getentriesbytype)

---

<a id="at"></a>

### `at`

`function` | [src/shims/perf.js:72](../../src/shims/perf.js#L72)

```javascript
function at(v, fallback)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `fallback` |  |  |  |

*Calls:* [`perf`](#perf)

*Called by:* [`measure`](#measure)

---

<a id="clear"></a>

### `clear`

`function` `const` | [src/shims/perf.js:80](../../src/shims/perf.js#L80)

```javascript
const clear = (type, name) => { for (let i = log.length - 1; i >= 0; i--) if (log[i].entryType === type && (name === undefined || log[i].name === String(name))) log.splice(i, 1); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` |  |  |  |
| `name` |  |  |  |

*Called by:* [`clearMarks`](#clearmarks)

---

## Other Members

<a id="getentries"></a>

### `getEntries`

`method` | [src/shims/perf.js:82](../../src/shims/perf.js#L82)

```javascript
getEntries() { navigation(); return log.slice().sort(byTime); },
```

*Calls:* [`PerformanceObserverEntryList.getEntries`](#performanceobserverentrylist-getentries), [`navigation`](#navigation)

---

<a id="getentriesbytype"></a>

### `getEntriesByType`

`method` | [src/shims/perf.js:83](../../src/shims/perf.js#L83)

```javascript
getEntriesByType(t) { navigation(); return log.filter(e => e.entryType === String(t)).sort(byTime); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`PerformanceObserverEntryList.getEntriesByType`](#performanceobserverentrylist-getentriesbytype), [`navigation`](#navigation)

---

<a id="getentriesbyname"></a>

### `getEntriesByName`

`method` | [src/shims/perf.js:84](../../src/shims/perf.js#L84)

```javascript
getEntriesByName(n, t) { navigation(); return log.filter(e => e.name === String(n) && (t === undefined || e.entryType === String(t))).sort(byTime); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `t` |  |  |  |

*Calls:* [`PerformanceObserverEntryList.getEntriesByName`](#performanceobserverentrylist-getentriesbyname), [`navigation`](#navigation)

---

<a id="mark"></a>

### `mark`

`method` | [src/shims/perf.js:85](../../src/shims/perf.js#L85)

```javascript
mark(name, o) { return push(new PerformanceMark(name, o)); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `o` |  |  |  |

*Calls:* [`PerformanceMark`](#performancemark), [`push`](#push)

---

<a id="measure"></a>

### `measure`

`method` | [src/shims/perf.js:86](../../src/shims/perf.js#L86)

```javascript
measure(name, a, b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `a` |  |  |  |
| `b` |  |  |  |

*Calls:* [`PerformanceMeasure`](#performancemeasure), [`at`](#at), [`now`](#now), [`push`](#push)

---

<a id="clearmarks"></a>

### `clearMarks`

`method` | [src/shims/perf.js:92](../../src/shims/perf.js#L92)

```javascript
clearMarks(n) { clear('mark', n); }, clearMeasures(n) { clear('measure', n); }, clearResourceTimings() { clear('resource'); }, setResourceTimingBufferSize() {},
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Calls:* [`clear`](#clear)

---

<a id="eventcounts"></a>

### `eventCounts`

`method` | [src/shims/perf.js:93](../../src/shims/perf.js#L93)

```javascript
get eventCounts() { return counts; }, get interactionCount() { return 0; },
```

**Returns:** `get`

---

<a id="tojson"></a>

### `toJSON`

`method` | [src/shims/perf.js:94](../../src/shims/perf.js#L94)

```javascript
toJSON() { return { timeOrigin: this.timeOrigin, timing: this.timing, navigation: this.navigation }; }
```

*Calls:* [`PerformanceEntry.toJSON`](#performanceentry-tojson)

---
