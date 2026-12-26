# `src/shims/platform.js`

> Source: [src/shims/platform.js:1](../../src/shims/platform.js#L1) | language `js` | coverage 11.6% | [API index](../index.md)

Smaller interfaces a page expects from a current browser (spec/js_web.md 7).

What would need a permission answers as when the user refuses it.

## Contents

- **Classes:** [`DOMQuad`](#domquad), [`Notification`](#notification), [`PermissionStatus`](#permissionstatus), [`ServiceWorkerContainer`](#serviceworkercontainer), [`WakeLock`](#wakelock), [`UserActivation`](#useractivation), [`GeolocationPositionError`](#geolocationpositionerror), [`GeolocationCoordinates`](#geolocationcoordinates), [`GeolocationPosition`](#geolocationposition), [`Geolocation`](#geolocation), [`Cache`](#cache), [`CacheStorage`](#cachestorage), [`MediaStreamTrack`](#mediastreamtrack), [`MediaStream`](#mediastream), [`MediaRecorder`](#mediarecorder), [`SpeechSynthesisUtterance`](#speechsynthesisutterance), [`SpeechSynthesis`](#speechsynthesis), [`ViewTransition`](#viewtransition), [`ReportingObserver`](#reportingobserver), [`TrustedTypePolicy`](#trustedtypepolicy), [`TrustedTypePolicyFactory`](#trustedtypepolicyfactory), [`id`](#id), [`ProcessingInstruction`](#processinginstruction)
- **Functions:** [`reject`](#reject), [`clock`](#clock), [`ask`](#ask), [`clean`](#clean)
- **Other Members:** [`setHTML`](#sethtml), [`setHTMLUnsafe`](#sethtmlunsafe), [`scrollLeftMax`](#scrollleftmax), [`srcObject`](#srcobject), [`srcObject`](#srcobject), [`requestVideoFrameCallback`](#requestvideoframecallback), [`cancelVideoFrameCallback`](#cancelvideoframecallback)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class DOMQuad
    DOMQuad : constructor()
    DOMQuad : fromRect()
    DOMQuad : fromQuad()
    DOMQuad : p1()
    DOMQuad : getBounds()
    DOMQuad : toJSON()
    class Notification
    Notification : constructor()
    Notification : close()
    Notification : permission()
    Notification : requestPermission()
    class PermissionStatus
    class ServiceWorkerContainer
    ServiceWorkerContainer : constructor()
    ServiceWorkerContainer : controller()
    ServiceWorkerContainer : register()
    class WakeLock
    class UserActivation
    class GeolocationPositionError
    class GeolocationCoordinates
    GeolocationCoordinates : latitude()
    GeolocationCoordinates : altitudeAccuracy()
    GeolocationCoordinates : toJSON()
    class GeolocationPosition
    GeolocationPosition : toJSON()
    class Geolocation
    Geolocation : watchPosition()
    class Cache
    Cache : match()
    Cache : matchAll()
    Cache : put()
    Cache : add()
    Cache : addAll()
    Cache : delete()
    Cache : keys()
    class CacheStorage
    CacheStorage : open()
    CacheStorage : match()
    class MediaStreamTrack
    MediaStreamTrack : kind()
    class MediaStream
    MediaStream : constructor()
    MediaStream : id()
    MediaStream : getTrackById()
    class MediaRecorder
    class SpeechSynthesisUtterance
    class SpeechSynthesis
    class ViewTransition
    class ReportingObserver
    class TrustedTypePolicy
    class TrustedTypePolicyFactory
    TrustedTypePolicyFactory : createPolicy()
    TrustedTypePolicyFactory : isHTML()
    TrustedTypePolicyFactory : emptyHTML()
    class id
    class ProcessingInstruction
    class EventTarget
    EventTarget <|-- Notification
    EventTarget <|-- PermissionStatus
    EventTarget <|-- ServiceWorkerContainer
    EventTarget <|-- MediaStreamTrack
    EventTarget <|-- MediaStream
    EventTarget <|-- MediaRecorder
    EventTarget <|-- SpeechSynthesisUtterance
    EventTarget <|-- SpeechSynthesis
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_platform_js__Notification_constructor(["Notification.constructor"])
    n_src_shims_platform_js__DOMQuad_constructor(["DOMQuad.constructor"])
    n_src_shims_platform_js__ServiceWorkerContainer_constructor(["ServiceWorkerContainer.constructor"])
    n_src_shims_platform_js__ServiceWorkerContainer_register(["ServiceWorkerContainer.register"])
    n_src_shims_platform_js__reject(["reject"])
    n_src_shims_platform_js__GeolocationCoordinates_toJSON(["GeolocationCoordinates.toJSON"])
    n_src_shims_platform_js__DOMQuad_toJSON(["DOMQuad.toJSON"])
    n_src_shims_platform_js__GeolocationPosition_toJSON(["GeolocationPosition.toJSON"])
    n_src_shims_platform_js__ask(["ask"])
    n_src_shims_platform_js__GeolocationCoordinates(["GeolocationCoordinates"])
    n_src_shims_platform_js__GeolocationPosition(["GeolocationPosition"])
    n_src_shims_platform_js__GeolocationPositionError(["GeolocationPositionError"])
    n_src_shims_platform_js__Geolocation_watchPosition(["Geolocation.watchPosition"])
    n_src_shims_platform_js__MediaStreamTrack_kind(["MediaStreamTrack.kind"])
    n_src_shims_platform_js__MediaStreamTrack(["MediaStreamTrack"])
    n_src_shims_platform_js__MediaStream_constructor(["MediaStream.constructor"])
    n_src_shims_platform_js__MediaStream_getTrackById(["MediaStream.getTrackById"])
    n_src_shims_platform_js__MediaStream(["MediaStream"])
    n_src_shims_platform_js__TrustedTypePolicyFactory_createPolicy(["TrustedTypePolicyFactory.createPolicy"])
    n_src_shims_platform_js__TrustedTypePolicy(["TrustedTypePolicy"])
    n_src_shims_platform_js__setHTML(["setHTML"])
    n_src_shims_platform_js__clean(["clean"])
    n_src_shims_platform_js__srcObject_155(["srcObject"])
    n_src_shims_platform_js__srcObject(["srcObject"])
    n_src_shims_web_audio_js__bad["web_audio.bad"]
    n_src_shims_platform_js__CacheStorage_open(["CacheStorage.open"])
    n_src_shims_font_face_js__FontFaceSet_has["font_face.FontFaceSet.has"]
    n_src_shims_clone_js__clone["clone.clone"]
    n_src_shims_platform_js__MediaStream_id(["MediaStream.id"])
    n_include_frame_clock_h__active["frame_clock.active"]
    n_src_shims_platform_js__Notification_constructor --> n_src_shims_platform_js__DOMQuad_constructor
    n_src_shims_platform_js__ServiceWorkerContainer_constructor --> n_src_shims_platform_js__DOMQuad_constructor
    n_src_shims_platform_js__ServiceWorkerContainer_register --> n_src_shims_platform_js__reject
    n_src_shims_platform_js__GeolocationCoordinates_toJSON --> n_src_shims_platform_js__DOMQuad_toJSON
    n_src_shims_platform_js__GeolocationPosition_toJSON --> n_src_shims_platform_js__DOMQuad_toJSON
    n_src_shims_platform_js__ask --> n_src_shims_platform_js__GeolocationCoordinates
    n_src_shims_platform_js__ask --> n_src_shims_platform_js__GeolocationPosition
    n_src_shims_platform_js__ask --> n_src_shims_platform_js__GeolocationPositionError
    n_src_shims_platform_js__Geolocation_watchPosition --> n_src_shims_platform_js__ask
    n_src_shims_platform_js__MediaStreamTrack_kind --> n_src_shims_platform_js__MediaStreamTrack
    n_src_shims_platform_js__MediaStream_constructor --> n_src_shims_platform_js__DOMQuad_constructor
    n_src_shims_platform_js__MediaStream_getTrackById --> n_src_shims_platform_js__MediaStream
    n_src_shims_platform_js__TrustedTypePolicyFactory_createPolicy --> n_src_shims_platform_js__TrustedTypePolicy
    n_src_shims_platform_js__setHTML --> n_src_shims_platform_js__clean
    n_src_shims_platform_js__srcObject_155 --> n_src_shims_platform_js__srcObject
    n_src_shims_platform_js__ask -.-> n_src_shims_web_audio_js__bad
    n_src_shims_platform_js__CacheStorage_open -.-> n_src_shims_font_face_js__FontFaceSet_has
    n_src_shims_platform_js__MediaStreamTrack_kind -.-> n_src_shims_clone_js__clone
    n_src_shims_platform_js__MediaStream_id -.-> n_include_frame_clock_h__active
    n_src_shims_platform_js__MediaStream_getTrackById -.-> n_src_shims_clone_js__clone
```

## Classes

<a id="domquad"></a>

### `DOMQuad`

`class` | [src/shims/platform.js:8](../../src/shims/platform.js#L8)

```javascript
class DOMQuad
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#domquad-constructor) | method |  |
| [`fromRect`](#domquad-fromrect) | method |  |
| [`fromQuad`](#domquad-fromquad) | method |  |
| [`p1`](#domquad-p1) | method |  |
| [`getBounds`](#domquad-getbounds) | method |  |
| [`toJSON`](#domquad-tojson) | method |  |

<a id="domquad-constructor"></a>

#### `DOMQuad.constructor`

`method` | [src/shims/platform.js:9](../../src/shims/platform.js#L9)

```javascript
constructor(...p) { V.set(this, [0, 1, 2, 3].map(i => { const o = p[i] || {}; return new g.DOMPoint(o.x, o.y, o.z, o.w); })); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |

*Called by:* [`MediaStream.constructor`](#mediastream-constructor), [`Notification.constructor`](#notification-constructor), [`ServiceWorkerContainer.constructor`](#serviceworkercontainer-constructor)

<a id="domquad-fromrect"></a>

#### `DOMQuad.fromRect`

`method` `static` | [src/shims/platform.js:10](../../src/shims/platform.js#L10)

```javascript
static fromRect(r) { r = r || {}; const x = +r.x || 0, y = +r.y || 0, w = +r.width || 0, h = +r.height || 0; return new DOMQuad({ x, y }, { x: x + w, y }, { x: x + w, y: y + h }, { x, y: y + h }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |

<a id="domquad-fromquad"></a>

#### `DOMQuad.fromQuad`

`method` `static` | [src/shims/platform.js:11](../../src/shims/platform.js#L11)

```javascript
static fromQuad(q) { q = q || {}; return new DOMQuad(q.p1, q.p2, q.p3, q.p4); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` |  |  |  |

<a id="domquad-p1"></a>

#### `DOMQuad.p1`

`method` | [src/shims/platform.js:12](../../src/shims/platform.js#L12)

```javascript
get p1() { return V.get(this)[0]; } get p2() { return V.get(this)[1]; } get p3() { return V.get(this)[2]; } get p4() { return V.get(this)[3]; }
```

**Returns:** `get`

<a id="domquad-getbounds"></a>

#### `DOMQuad.getBounds`

`method` | [src/shims/platform.js:13](../../src/shims/platform.js#L13)

```javascript
getBounds() { const p = V.get(this), x = p.map(q => q.x), y = p.map(q => q.y), l = Math.min(...x), t = Math.min(...y); return new g.DOMRect(l, t, Math.max(...x) - l, Math.max(...y) - t); }
```

<a id="domquad-tojson"></a>

#### `DOMQuad.toJSON`

`method` | [src/shims/platform.js:14](../../src/shims/platform.js#L14)

```javascript
toJSON() { return { p1: this.p1, p2: this.p2, p3: this.p3, p4: this.p4 }; }
```

*Called by:* [`GeolocationCoordinates.toJSON`](#geolocationcoordinates-tojson), [`GeolocationPosition.toJSON`](#geolocationposition-tojson)

---

<a id="notification"></a>

### `Notification`

`class` | [src/shims/platform.js:20](../../src/shims/platform.js#L20)

```javascript
class Notification extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#notification-constructor) | method |  |
| [`close`](#notification-close) | method |  |
| [`permission`](#notification-permission) | method |  |
| [`requestPermission`](#notification-requestpermission) | method |  |

<a id="notification-constructor"></a>

#### `Notification.constructor`

`method` | [src/shims/platform.js:21](../../src/shims/platform.js#L21)

```javascript
constructor(title, o) { if (!arguments.length) throw new TypeError('Notification constructor: At least 1 argument required, but only 0 passed'); super(); o = o || {}; V.set(this, Object.assign({ title: String(title) }, { body: '', dir: 'auto', icon: '', lang: '', tag: '', data: null, silent: null, requireInteraction: false }, o)); g.setTimeout(() => this.dispatchEvent(new g.Event('error')), 0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `title` |  |  |  |
| `o` |  |  |  |

*Calls:* [`DOMQuad.constructor`](#domquad-constructor)

<a id="notification-close"></a>

#### `Notification.close`

`method` | [src/shims/platform.js:22](../../src/shims/platform.js#L22)

```javascript
close() {}
```

<a id="notification-permission"></a>

#### `Notification.permission`

`method` `static` | [src/shims/platform.js:23](../../src/shims/platform.js#L23)

```javascript
static get permission() { return asked ? 'denied' : 'default'; }
```

**Returns:** `get`

<a id="notification-requestpermission"></a>

#### `Notification.requestPermission`

`method` `static` | [src/shims/platform.js:24](../../src/shims/platform.js#L24)

```javascript
static requestPermission(cb) { asked = true; const p = Promise.resolve('denied'); if (typeof cb === 'function') p.then(cb); return p; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cb` |  |  |  |

---

<a id="permissionstatus"></a>

### `PermissionStatus`

`class` | [src/shims/platform.js:28](../../src/shims/platform.js#L28)

```javascript
class PermissionStatus extends g.EventTarget { constructor(k, n) { K.guard(k); super(); V.set(this, n); } get name() { return V.get(this); } get state() { return 'denied'; } }
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

---

<a id="serviceworkercontainer"></a>

### `ServiceWorkerContainer`

`class` | [src/shims/platform.js:33](../../src/shims/platform.js#L33)

```javascript
class ServiceWorkerContainer extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#serviceworkercontainer-constructor) | method |  |
| [`controller`](#serviceworkercontainer-controller) | method |  |
| [`register`](#serviceworkercontainer-register) | method |  |

<a id="serviceworkercontainer-constructor"></a>

#### `ServiceWorkerContainer.constructor`

`method` | [src/shims/platform.js:34](../../src/shims/platform.js#L34)

```javascript
constructor(k) { K.guard(k); super(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

*Calls:* [`DOMQuad.constructor`](#domquad-constructor)

<a id="serviceworkercontainer-controller"></a>

#### `ServiceWorkerContainer.controller`

`method` | [src/shims/platform.js:35](../../src/shims/platform.js#L35)

```javascript
get controller() { return null; } get ready() { return new Promise(() => {}); } startMessages() {}
```

**Returns:** `get`

<a id="serviceworkercontainer-register"></a>

#### `ServiceWorkerContainer.register`

`method` | [src/shims/platform.js:36](../../src/shims/platform.js#L36)

```javascript
register() { return reject('SecurityError', 'The operation is insecure.'); } getRegistration() { return Promise.resolve(undefined); } getRegistrations() { return Promise.resolve([]); }
```

*Calls:* [`reject`](#reject)

---

<a id="wakelock"></a>

### `WakeLock`

`class` | [src/shims/platform.js:39](../../src/shims/platform.js#L39)

```javascript
class WakeLock { constructor(k) { K.guard(k); } request() { return reject('NotAllowedError', 'The request is not allowed by the user agent or the platform in the current context.'); } }
```

---

<a id="useractivation"></a>

### `UserActivation`

`class` | [src/shims/platform.js:43](../../src/shims/platform.js#L43)

```javascript
class UserActivation { constructor(k) { K.guard(k); } get isActive() { return ever && clock() - last < 5000; } get hasBeenActive() { return ever; } }
```

---

<a id="geolocationpositionerror"></a>

### `GeolocationPositionError`

`class` | [src/shims/platform.js:45](../../src/shims/platform.js#L45)

```javascript
class GeolocationPositionError { constructor(k, m) { K.guard(k); V.set(this, m); } get code() { return 1; } get message() { return V.get(this); } }
```

---

<a id="geolocationcoordinates"></a>

### `GeolocationCoordinates`

`class` | [src/shims/platform.js:49](../../src/shims/platform.js#L49)

```javascript
class GeolocationCoordinates { constructor(k) { K.guard(k); }
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`latitude`](#geolocationcoordinates-latitude) | method |  |
| [`altitudeAccuracy`](#geolocationcoordinates-altitudeaccuracy) | method |  |
| [`toJSON`](#geolocationcoordinates-tojson) | method |  |

<a id="geolocationcoordinates-latitude"></a>

#### `GeolocationCoordinates.latitude`

`method` | [src/shims/platform.js:50](../../src/shims/platform.js#L50)

```javascript
get latitude() { return place[0]; } get longitude() { return place[1]; } get altitude() { return null; } get accuracy() { return place[2]; }
```

**Returns:** `get`

<a id="geolocationcoordinates-altitudeaccuracy"></a>

#### `GeolocationCoordinates.altitudeAccuracy`

`method` | [src/shims/platform.js:51](../../src/shims/platform.js#L51)

```javascript
get altitudeAccuracy() { return null; } get heading() { return null; } get speed() { return null; }
```

**Returns:** `get`

<a id="geolocationcoordinates-tojson"></a>

#### `GeolocationCoordinates.toJSON`

`method` | [src/shims/platform.js:52](../../src/shims/platform.js#L52)

```javascript
toJSON() { return { accuracy: place[2], latitude: place[0], longitude: place[1], altitude: null, altitudeAccuracy: null, heading: null, speed: null }; } }
```

*Calls:* [`DOMQuad.toJSON`](#domquad-tojson)

---

<a id="geolocationposition"></a>

### `GeolocationPosition`

`class` | [src/shims/platform.js:53](../../src/shims/platform.js#L53)

```javascript
class GeolocationPosition { constructor(k, c) { K.guard(k); V.set(this, { c, t: Date.now() }); } get coords() { return V.get(this).c; } get timestamp() { return V.get(this).t; }
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`toJSON`](#geolocationposition-tojson) | method |  |

<a id="geolocationposition-tojson"></a>

#### `GeolocationPosition.toJSON`

`method` | [src/shims/platform.js:54](../../src/shims/platform.js#L54)

```javascript
toJSON() { return { coords: this.coords.toJSON(), timestamp: this.timestamp }; } }
```

*Calls:* [`DOMQuad.toJSON`](#domquad-tojson)

---

<a id="geolocation"></a>

### `Geolocation`

`class` | [src/shims/platform.js:64](../../src/shims/platform.js#L64)

```javascript
class Geolocation { constructor(k) { K.guard(k); } getCurrentPosition(ok, bad) { ask('getCurrentPosition', ok, bad); }
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`watchPosition`](#geolocation-watchposition) | method |  |

<a id="geolocation-watchposition"></a>

#### `Geolocation.watchPosition`

`method` | [src/shims/platform.js:65](../../src/shims/platform.js#L65)

```javascript
watchPosition(ok, bad) { ask('watchPosition', ok, bad, ++watch); return watch; } clearWatch(id) { if (id > 0 && id <= watch) gone.add(id); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ok` |  |  |  |
| `bad` |  |  |  |

*Calls:* [`ask`](#ask)

---

<a id="cache"></a>

### `Cache`

`class` | [src/shims/platform.js:75](../../src/shims/platform.js#L75)

```javascript
class Cache
```

---- caches, in memory ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`match`](#cache-match) | method | m = new Map(); constructor(k) { K.guard(k); } key(r, o) { const u = new g.URL(typeof r === 'string' \|\| r instanceof g.URL ? |
| [`matchAll`](#cache-matchall) | method |  |
| [`put`](#cache-put) | method |  |
| [`add`](#cache-add) | method |  |
| [`addAll`](#cache-addall) | method |  |
| [`delete`](#cache-delete) | method |  |
| [`keys`](#cache-keys) | method |  |

<a id="cache-match"></a>

#### `Cache.match`

`method` `async` | [src/shims/platform.js:79](../../src/shims/platform.js#L79)

```javascript
async match(r, o) { const e = this.#find(r, o)[0]; return e && e.res.clone(); }
```

m = new Map(); constructor(k) { K.guard(k); } key(r, o) { const u = new g.URL(typeof r === 'string' || r instanceof g.URL ?

String(r) : r.url, g.location.href); u.hash = ''; if (o && o.ignoreSearch) u.search = ''; return u.href; } find(r, o) { if (typeof r === 'object' && r.method && r.method !== 'GET' && !(o && o.ignoreMethod)) return []; const k = this.#key(r, o); return o && o.ignoreSearch ? [...this.#m.values()].filter(e => this.#key(e.req, o) === k) : this.#m.has(k) ? [this.#m.get(k)] : []; }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `o` |  |  |  |

<a id="cache-matchall"></a>

#### `Cache.matchAll`

`method` `async` | [src/shims/platform.js:80](../../src/shims/platform.js#L80)

```javascript
async matchAll(r, o) { return (r === undefined ? [...this.#m.values()] : this.#find(r, o)).map(e => e.res.clone()); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `o` |  |  |  |

<a id="cache-put"></a>

#### `Cache.put`

`method` `async` | [src/shims/platform.js:81](../../src/shims/platform.js#L81)

```javascript
async put(r, res) { const req = r instanceof g.Request ? r : new g.Request(r); if (req.method !== 'GET' || !/^https?:/.test(this.#key(req))) throw new TypeError('Cache.put: Invalid request'); if (this.#m.size >= 1024) this.#m.delete(this.#m.keys().next().value); this.#m.set(this.#key(req), { req, res }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `res` |  |  |  |

<a id="cache-add"></a>

#### `Cache.add`

`method` `async` | [src/shims/platform.js:82](../../src/shims/platform.js#L82)

```javascript
async add(r) { return this.addAll([r]); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |

<a id="cache-addall"></a>

#### `Cache.addAll`

`method` `async` | [src/shims/platform.js:83](../../src/shims/platform.js#L83)

```javascript
async addAll(l) { const got = await Promise.all(Array.from(l, async r => { const res = await g.fetch(r); if (!res.ok) throw new TypeError('Cache got ' + res.status + ' response with bad status'); return [r, res]; })); for (const [r, res] of got) await this.put(r, res); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` |  |  |  |

<a id="cache-delete"></a>

#### `Cache.delete`

`method` `async` | [src/shims/platform.js:84](../../src/shims/platform.js#L84)

```javascript
async delete(r, o) { const l = this.#find(r, o); for (const e of l) this.#m.delete(this.#key(e.req)); return l.length > 0; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `o` |  |  |  |

<a id="cache-keys"></a>

#### `Cache.keys`

`method` `async` | [src/shims/platform.js:85](../../src/shims/platform.js#L85)

```javascript
async keys(r, o) { return (r === undefined ? [...this.#m.values()] : this.#find(r, o)).map(e => e.req); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `o` |  |  |  |

---

<a id="cachestorage"></a>

### `CacheStorage`

`class` | [src/shims/platform.js:88](../../src/shims/platform.js#L88)

```javascript
class CacheStorage
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`open`](#cachestorage-open) | method | m = new Map(); constructor(k) { K.guard(k); } |
| [`match`](#cachestorage-match) | method |  |

<a id="cachestorage-open"></a>

#### `CacheStorage.open`

`method` `async` | [src/shims/platform.js:90](../../src/shims/platform.js#L90)

```javascript
async open(n) { n = String(n); if (!this.#m.has(n)) this.#m.set(n, new Cache(K.KEY)); return this.#m.get(n); } async has(n) { return this.#m.has(String(n)); } async delete(n) { return this.#m.delete(String(n)); } async keys() { return [...this.#m.keys()]; }
```

m = new Map(); constructor(k) { K.guard(k); }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Calls:* [`FontFaceSet.has`](src.shims.font_face.js.md#fontfaceset-has)

<a id="cachestorage-match"></a>

#### `CacheStorage.match`

`method` `async` | [src/shims/platform.js:91](../../src/shims/platform.js#L91)

```javascript
async match(r, o) { for (const [n, c] of this.#m) { if (o && o.cacheName !== undefined && o.cacheName !== n) continue; const x = await c.match(r, o); if (x) return x; } return undefined; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `r` |  |  |  |
| `o` |  |  |  |

---

<a id="mediastreamtrack"></a>

### `MediaStreamTrack`

`class` | [src/shims/platform.js:96](../../src/shims/platform.js#L96)

```javascript
class MediaStreamTrack extends g.EventTarget { constructor(k, kind) { K.guard(k); super(); V.set(this, { kind, id: g.crypto && g.crypto.randomUUID ? g.crypto.randomUUID() : String(Math.random()), on: true, live: true }); }
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

---- media objects without a device ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`kind`](#mediastreamtrack-kind) | method |  |

<a id="mediastreamtrack-kind"></a>

#### `MediaStreamTrack.kind`

`method` | [src/shims/platform.js:97](../../src/shims/platform.js#L97)

```javascript
get kind() { return V.get(this).kind; } get id() { return V.get(this).id; } get label() { return ''; } get enabled() { return V.get(this).on; } set enabled(v) { V.get(this).on = !!v; } get muted() { return false; } get readyState() { return V.get(this).live ? 'live' : 'ended'; } stop() { V.get(this).live = false; } clone() { return new MediaStreamTrack(K.KEY, this.kind); } getSettings() { return {}; } getConstraints() { return {}; } getCapabilities() { return {}; } applyConstraints() { return Promise.resolve(); } }
```

**Returns:** `get`

*Calls:* [`clone`](src.shims.clone.js.md#clone), [`MediaStreamTrack`](#mediastreamtrack)

---

<a id="mediastream"></a>

### `MediaStream`

`class` | [src/shims/platform.js:99](../../src/shims/platform.js#L99)

```javascript
class MediaStream extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#mediastream-constructor) | method |  |
| [`id`](#mediastream-id) | method |  |
| [`getTrackById`](#mediastream-gettrackbyid) | method |  |

<a id="mediastream-constructor"></a>

#### `MediaStream.constructor`

`method` | [src/shims/platform.js:100](../../src/shims/platform.js#L100)

```javascript
constructor(x) { super(); V.set(this, { id: g.crypto && g.crypto.randomUUID ? '{' + g.crypto.randomUUID() + '}' : 'stream', t: new Set(x instanceof MediaStream ? x.getTracks() : x || []) }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |

*Calls:* [`DOMQuad.constructor`](#domquad-constructor)

<a id="mediastream-id"></a>

#### `MediaStream.id`

`method` | [src/shims/platform.js:101](../../src/shims/platform.js#L101)

```javascript
get id() { return V.get(this).id; } get active() { return [...V.get(this).t].some(t => t.readyState === 'live'); } getTracks() { return [...V.get(this).t]; } getAudioTracks() { return this.getTracks().filter(t => t.kind === 'audio'); } getVideoTracks() { return this.getTracks().filter(t => t.kind === 'video'); }
```

**Returns:** `get`

*Calls:* [`active`](include.frame_clock.h.md#active)

<a id="mediastream-gettrackbyid"></a>

#### `MediaStream.getTrackById`

`method` | [src/shims/platform.js:102](../../src/shims/platform.js#L102)

```javascript
getTrackById(i) { return this.getTracks().find(t => t.id === String(i)) || null; } addTrack(t) { V.get(this).t.add(t); } removeTrack(t) { V.get(this).t.delete(t); } clone() { return new MediaStream(this.getTracks().map(t => t.clone())); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`clone`](src.shims.clone.js.md#clone), [`MediaStream`](#mediastream)

---

<a id="mediarecorder"></a>

### `MediaRecorder`

`class` | [src/shims/platform.js:105](../../src/shims/platform.js#L105)

```javascript
class MediaRecorder extends g.EventTarget { constructor() { super(); throw K.err('NotSupportedError', 'MediaRecorder constructor: no encoder is available'); } static isTypeSupported() { return false; } }
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

---

<a id="speechsynthesisutterance"></a>

### `SpeechSynthesisUtterance`

`class` | [src/shims/platform.js:107](../../src/shims/platform.js#L107)

```javascript
class SpeechSynthesisUtterance extends g.EventTarget { constructor(t) { super(); Object.assign(this, { text: t === undefined ? '' : String(t), lang: '', voice: null, volume: 1, rate: 1, pitch: 1 }); } }
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

---

<a id="speechsynthesis"></a>

### `SpeechSynthesis`

`class` | [src/shims/platform.js:109](../../src/shims/platform.js#L109)

```javascript
class SpeechSynthesis extends g.EventTarget { constructor(k) { K.guard(k); super(); } get pending() { return false; } get speaking() { return false; } get paused() { return false; } getVoices() { return []; } cancel() {} pause() {} resume() {} speak(u) { g.setTimeout(() => { const e = new g.Event('error'); Object.defineProperty(e, 'error', { value: 'synthesis-unavailable' }); u.dispatchEvent(e); }, 0); } }
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

---

<a id="viewtransition"></a>

### `ViewTransition`

`class` | [src/shims/platform.js:113](../../src/shims/platform.js#L113)

```javascript
class ViewTransition { constructor(k, f) { K.guard(k); const u = Promise.resolve().then(() => typeof f === 'function' ? f() : undefined).then(() => {}); V.set(this, u); u.catch(() => {}); } get updateCallbackDone() { return V.get(this); } get ready() { return V.get(this); } get finished() { return V.get(this); } skipTransition() {} get types() { return new Set(); } }
```

---- view transitions: the update, without the picture in between ----

---

<a id="reportingobserver"></a>

### `ReportingObserver`

`class` | [src/shims/platform.js:116](../../src/shims/platform.js#L116)

```javascript
class ReportingObserver { constructor(cb) { if (typeof cb !== 'function') throw new TypeError('ReportingObserver constructor: Argument 1 is not callable.'); } observe() {} disconnect() {} takeRecords() { return []; } }
```

---

<a id="trustedtypepolicy"></a>

### `TrustedTypePolicy`

`class` | [src/shims/platform.js:122](../../src/shims/platform.js#L122)

```javascript
class TrustedTypePolicy { constructor(k, name, r) { K.guard(k); V.set(this, { name, r }); } get name() { return V.get(this).name; } }
```

---

<a id="trustedtypepolicyfactory"></a>

### `TrustedTypePolicyFactory`

`class` | [src/shims/platform.js:125](../../src/shims/platform.js#L125)

```javascript
class TrustedTypePolicyFactory
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`createPolicy`](#trustedtypepolicyfactory-createpolicy) | method | d = null; constructor(k) { K.guard(k); } |
| [`isHTML`](#trustedtypepolicyfactory-ishtml) | method |  |
| [`emptyHTML`](#trustedtypepolicyfactory-emptyhtml) | method |  |

<a id="trustedtypepolicyfactory-createpolicy"></a>

#### `TrustedTypePolicyFactory.createPolicy`

`method` | [src/shims/platform.js:127](../../src/shims/platform.js#L127)

```javascript
createPolicy(name, rules) { name = String(name); if (name === 'default' && this.#d) throw new TypeError('Policy with name "default" already exists'); const p = new TrustedTypePolicy(K.KEY, name, rules || {}); if (name === 'default') this.#d = p; return p; }
```

d = null; constructor(k) { K.guard(k); }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `rules` |  |  |  |

*Calls:* [`TrustedTypePolicy`](#trustedtypepolicy)

<a id="trustedtypepolicyfactory-ishtml"></a>

#### `TrustedTypePolicyFactory.isHTML`

`method` | [src/shims/platform.js:128](../../src/shims/platform.js#L128)

```javascript
isHTML(v) { return v instanceof T.HTML; } isScript(v) { return v instanceof T.Script; } isScriptURL(v) { return v instanceof T.ScriptURL; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

<a id="trustedtypepolicyfactory-emptyhtml"></a>

#### `TrustedTypePolicyFactory.emptyHTML`

`method` | [src/shims/platform.js:129](../../src/shims/platform.js#L129)

```javascript
get emptyHTML() { return new T.HTML(K.KEY, ''); } get emptyScript() { return new T.Script(K.KEY, ''); } get defaultPolicy() { return this.#d; } getAttributeType() { return null; } getPropertyType() { return null; }
```

**Returns:** `get`

---

<a id="id"></a>

### `id`

`class` `const` | [src/shims/platform.js:135](../../src/shims/platform.js#L135)

```javascript
const ATTRS = new Set('dir lang title class id href hreflang type cite datetime start reversed value open colspan rowspan headers scope abbr span name'.split(' ')), DROP = new Set('script style iframe frame object embed noscript template svg math title textarea select option input button form link meta base'.split(' '));
```

---

<a id="processinginstruction"></a>

### `ProcessingInstruction`

`class` | [src/shims/platform.js:145](../../src/shims/platform.js#L145)

```javascript
class ProcessingInstruction { constructor(k, t, v) { K.guard(k); V.set(this, t); this.data = v; } get target() { return V.get(this); } get nodeType() { return 7; } get nodeName() { return V.get(this); } get nodeValue() { return this.data; } get textContent() { return this.data; } get parentNode() { return null; } get ownerDocument() { return d; } }
```

---- document ----

---

## Functions

<a id="reject"></a>

### `reject`

`function` `const` | [src/shims/platform.js:6](../../src/shims/platform.js#L6)

```javascript
const reject = (n, m) => Promise.reject(K.err(n, m));
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `m` |  |  |  |

*Called by:* [`ServiceWorkerContainer.register`](#serviceworkercontainer-register)

---

<a id="clock"></a>

### `clock`

`function` `const` | [src/shims/platform.js:41](../../src/shims/platform.js#L41)

```javascript
let last = -Infinity, ever = false; const clock = () => g.performance ? g.performance.now() : 0;
```

**Returns:** `last = -Infinity, ever = false;`

*Called by:* [`ahead`](src.shims.web_audio.js.md#ahead), [`go`](src.shims.web_audio.js.md#go), [`pump`](src.shims.web_audio.js.md#pump)

---

<a id="ask"></a>

### `ask`

`function` | [src/shims/platform.js:56](../../src/shims/platform.js#L56)

```javascript
function ask(name, ok, bad, id)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `ok` |  |  |  |
| `bad` |  |  |  |
| `id` |  |  |  |

*Calls:* [`GeolocationCoordinates`](#geolocationcoordinates), [`GeolocationPosition`](#geolocationposition), [`GeolocationPositionError`](#geolocationpositionerror), [`bad`](src.shims.web_audio.js.md#bad)

*Called by:* [`addons_deliver`](gui.bui_addons.c.md#addons_deliver), [`cvt_layout`](src.canvas_text.c.md#cvt_layout), [`Geolocation.watchPosition`](#geolocation-watchposition)

---

<a id="clean"></a>

### `clean`

`function` | [src/shims/platform.js:136](../../src/shims/platform.js#L136)

```javascript
function clean(n) { for (const c of Array.from(n.childNodes)) { if (c.nodeType === 8) { c.remove(); continue; } if (c.nodeType !== 1) continue; const t = K.lc(c.localName); if (DROP.has(t)) { c.remove(); continue; } clean(c); if (!SAFE.has(t)) { while (c.firstChild) c.parentNode.insertBefore(c.firstChild, c); c.remove(); continue; } for (const a of c.getAttributeNames()) if (!ATTRS.has(a) || (/^(href|cite)$/.test(a) && !/^\s*(https?:|mailto:|tel:|[^:]*$|[^:]*[/?#])/i.test(c.getAttribute(a)))) c.removeAttribute(a); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Called by:* [`setHTML`](#sethtml)

---

## Other Members

<a id="sethtml"></a>

### `setHTML`

`method` | [src/shims/platform.js:139](../../src/shims/platform.js#L139)

```javascript
setHTML(html) { const t = d.createElement('template'); t.innerHTML = String(html); clean(t.content); this.replaceChildren(t.content); },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` |  |  |  |

*Calls:* [`clean`](#clean)

---

<a id="sethtmlunsafe"></a>

### `setHTMLUnsafe`

`method` | [src/shims/platform.js:140](../../src/shims/platform.js#L140)

```javascript
setHTMLUnsafe(html) { this.innerHTML = html; }, getHTML() { return this.innerHTML; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` |  |  |  |

*Called by:* [`pictureInPictureElement`](src.shims.members.js.md#pictureinpictureelement)

---

<a id="scrollleftmax"></a>

### `scrollLeftMax`

`method` | [src/shims/platform.js:141](../../src/shims/platform.js#L141)

```javascript
get scrollLeftMax() { return Math.max(0, this.scrollWidth - this.clientWidth); }, get scrollTopMax() { return Math.max(0, this.scrollHeight - this.clientHeight); }
```

**Returns:** `get`

---

<a id="srcobject"></a>

### `srcObject`

`method` | [src/shims/platform.js:154](../../src/shims/platform.js#L154)

```javascript
get srcObject() { return V.get(this) || null; },
```

**Returns:** `get`

*Called by:* [`srcObject`](#srcobject)

---

<a id="srcobject"></a>

### `srcObject`

`method` | [src/shims/platform.js:155](../../src/shims/platform.js#L155)

```javascript
set srcObject(v) { if (v !== null && typeof v !== 'object') throw new TypeError('HTMLMediaElement.srcObject setter: Value being assigned does not implement interface MediaStream.'); V.set(this, v); if (v === null) this.removeAttribute('src'); else if (!(v instanceof MediaStream) && g.URL && g.URL.createObjectURL) this.src = g.URL.createObjectURL(v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`srcObject`](#srcobject)

---

<a id="requestvideoframecallback"></a>

### `requestVideoFrameCallback`

`method` | [src/shims/platform.js:158](../../src/shims/platform.js#L158)

```javascript
requestVideoFrameCallback(cb) { const me = ++id, from = this.currentTime; let n = 0; live.add(me); const wait = t => { if (!live.has(me)) return; if (this.currentTime !== from && this.readyState >= 2) { live.delete(me); cb(t, { presentationTime: t, expectedDisplayTime: t + 16, width: this.videoWidth, height: this.videoHeight, mediaTime: this.currentTime, presentedFrames: ++n, processingDuration: 0 }); } else g.requestAnimationFrame(wait); }; g.requestAnimationFrame(wait); return me; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cb` |  |  |  |

---

<a id="cancelvideoframecallback"></a>

### `cancelVideoFrameCallback`

`method` | [src/shims/platform.js:159](../../src/shims/platform.js#L159)

```javascript
cancelVideoFrameCallback(i) { live.delete(i); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

---
