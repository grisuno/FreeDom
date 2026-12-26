# `src/shims/tracks.js`

> Source: [src/shims/tracks.js:1](../../src/shims/tracks.js#L1) | language `js` | coverage 13.3% | [API index](../index.md)

Timed text (HTML 4.8.11.11, WebVTT), media metadata, and the collections and event interfaces that hold the pieces together (spec/js_web.md 9).

Nothing here shows a cue: a page that draws its own captions does.

## Contents

- **Classes:** [`TextTrackCue`](#texttrackcue), [`VTTCue`](#vttcue), [`VTTRegion`](#vttregion), [`extends`](#extends), [`Empty`](#empty), [`TextTrack`](#texttrack), [`MediaMetadata`](#mediametadata), [`AnimationPlaybackEvent`](#animationplaybackevent)
- **Functions:** [`time`](#time), [`listClass`](#listclass), [`list`](#list), [`watch`](#watch), [`parse`](#parse), [`load`](#load), [`named`](#named)
- **Other Members:** [`textTracks`](#texttracks), [`addTextTrack`](#addtexttrack), [`track`](#track), [`kind`](#kind), [`src`](#src), [`default`](#default), [`value`](#value), [`value`](#value)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class TextTrackCue
    TextTrackCue : constructor()
    TextTrackCue : track()
    TextTrackCue : startTime()
    TextTrackCue : endTime()
    TextTrackCue : pauseOnExit()
    class VTTCue
    VTTCue : constructor()
    VTTCue : getCueAsHTML()
    class VTTRegion
    class extends
    class Empty
    class TextTrack
    TextTrack : constructor()
    TextTrack : kind()
    TextTrack : language()
    TextTrack : mode()
    TextTrack : mode()
    TextTrack : cues()
    TextTrack : activeCues()
    TextTrack : addCue()
    TextTrack : removeCue()
    class MediaMetadata
    MediaMetadata : constructor()
    MediaMetadata : artwork()
    MediaMetadata : artwork()
    class AnimationPlaybackEvent
    AnimationPlaybackEvent : constructor()
    AnimationPlaybackEvent : currentTime()
    class EventTarget
    EventTarget <|-- TextTrackCue
    TextTrackCue <|-- VTTCue
    EventTarget <|-- TextTrack
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_tracks_js__TextTrackCue_startTime(["TextTrackCue.startTime"])
    n_src_shims_tracks_js__time(["time"])
    n_src_shims_tracks_js__TextTrackCue_endTime(["TextTrackCue.endTime"])
    n_src_shims_tracks_js__VTTCue_constructor(["VTTCue.constructor"])
    n_src_shims_tracks_js__TextTrackCue_constructor(["TextTrackCue.constructor"])
    n_src_shims_tracks_js__listClass(["listClass"])
    n_src_shims_tracks_js__TextTrack_constructor(["TextTrack.constructor"])
    n_src_shims_tracks_js__TextTrack_mode_60(["TextTrack.mode"])
    n_src_shims_tracks_js__TextTrack_mode(["TextTrack.mode"])
    n_src_shims_tracks_js__load(["load"])
    n_src_shims_tracks_js__TextTrack_addCue(["TextTrack.addCue"])
    n_src_shims_tracks_js__watch(["watch"])
    n_src_shims_tracks_js__addTextTrack(["addTextTrack"])
    n_src_shims_tracks_js__TextTrack(["TextTrack"])
    n_src_shims_tracks_js__parse(["parse"])
    n_src_shims_tracks_js__VTTCue(["VTTCue"])
    n_src_shims_tracks_js__track(["track"])
    n_src_shims_tracks_js__TextTrackCue_track(["TextTrackCue.track"])
    n_src_shims_tracks_js__kind(["kind"])
    n_src_shims_tracks_js__TextTrack_kind(["TextTrack.kind"])
    n_src_shims_tracks_js__MediaMetadata_constructor(["MediaMetadata.constructor"])
    n_src_shims_tracks_js__MediaMetadata_artwork_123(["MediaMetadata.artwork"])
    n_src_shims_tracks_js__MediaMetadata_artwork(["MediaMetadata.artwork"])
    n_src_shims_tracks_js__AnimationPlaybackEvent_constructor(["AnimationPlaybackEvent.constructor"])
    n_src_shims_tracks_js__value_149(["value"])
    n_src_shims_tracks_js__value(["value"])
    n_src_shims_tracks_js__list(["list"])
    n_src_shims_dom_more_js__read["dom_more.read"]
    n_src_shims_web_audio_js__C["web_audio.C"]
    n_src_js_webgl_c__exec["js_webgl.exec"]
    n_src_shims_tracks_js__TextTrackCue_startTime --> n_src_shims_tracks_js__time
    n_src_shims_tracks_js__TextTrackCue_endTime --> n_src_shims_tracks_js__time
    n_src_shims_tracks_js__VTTCue_constructor --> n_src_shims_tracks_js__TextTrackCue_constructor
    n_src_shims_tracks_js__VTTCue_constructor --> n_src_shims_tracks_js__time
    n_src_shims_tracks_js__listClass --> n_src_shims_tracks_js__TextTrackCue_constructor
    n_src_shims_tracks_js__TextTrack_constructor --> n_src_shims_tracks_js__TextTrackCue_constructor
    n_src_shims_tracks_js__TextTrack_mode_60 --> n_src_shims_tracks_js__TextTrack_mode
    n_src_shims_tracks_js__TextTrack_mode_60 --> n_src_shims_tracks_js__load
    n_src_shims_tracks_js__TextTrack_addCue --> n_src_shims_tracks_js__watch
    n_src_shims_tracks_js__addTextTrack --> n_src_shims_tracks_js__TextTrack
    n_src_shims_tracks_js__parse --> n_src_shims_tracks_js__VTTCue
    n_src_shims_tracks_js__load --> n_src_shims_tracks_js__parse
    n_src_shims_tracks_js__track --> n_src_shims_tracks_js__TextTrackCue_track
    n_src_shims_tracks_js__kind --> n_src_shims_tracks_js__TextTrack_kind
    n_src_shims_tracks_js__MediaMetadata_constructor --> n_src_shims_tracks_js__TextTrackCue_constructor
    n_src_shims_tracks_js__MediaMetadata_artwork_123 --> n_src_shims_tracks_js__MediaMetadata_artwork
    n_src_shims_tracks_js__AnimationPlaybackEvent_constructor --> n_src_shims_tracks_js__TextTrackCue_constructor
    n_src_shims_tracks_js__value_149 --> n_src_shims_tracks_js__value
    n_src_shims_tracks_js__list -.-> n_src_shims_dom_more_js__read
    n_src_shims_tracks_js__list -.-> n_src_shims_web_audio_js__C
    n_src_shims_tracks_js__parse -.-> n_src_js_webgl_c__exec
```

## Classes

<a id="texttrackcue"></a>

### `TextTrackCue`

`class` | [src/shims/tracks.js:10](../../src/shims/tracks.js#L10)

```javascript
class TextTrackCue extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

Subclasses: [`VTTCue`](#vttcue)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#texttrackcue-constructor) | method |  |
| [`track`](#texttrackcue-track) | method |  |
| [`startTime`](#texttrackcue-starttime) | method |  |
| [`endTime`](#texttrackcue-endtime) | method |  |
| [`pauseOnExit`](#texttrackcue-pauseonexit) | method |  |

<a id="texttrackcue-constructor"></a>

#### `TextTrackCue.constructor`

`method` | [src/shims/tracks.js:11](../../src/shims/tracks.js#L11)

```javascript
constructor(k, s) { K.guard(k); super(); V.set(this, Object.assign({ track: null, id: '', pause: false }, s)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `s` |  |  |  |

*Called by:* [`AnimationPlaybackEvent.constructor`](#animationplaybackevent-constructor), [`MediaMetadata.constructor`](#mediametadata-constructor), [`TextTrack.constructor`](#texttrack-constructor), [`VTTCue.constructor`](#vttcue-constructor), [`listClass`](#listclass)

<a id="texttrackcue-track"></a>

#### `TextTrackCue.track`

`method` | [src/shims/tracks.js:12](../../src/shims/tracks.js#L12)

```javascript
get track() { return P(this).track; } get id() { return P(this).id; } set id(v) { P(this).id = String(v); }
```

**Returns:** `get`

*Called by:* [`track`](#track)

<a id="texttrackcue-starttime"></a>

#### `TextTrackCue.startTime`

`method` | [src/shims/tracks.js:13](../../src/shims/tracks.js#L13)

```javascript
get startTime() { return P(this).start; } set startTime(v) { P(this).start = time('TextTrackCue.startTime', v); }
```

**Returns:** `get`

*Calls:* [`time`](#time)

<a id="texttrackcue-endtime"></a>

#### `TextTrackCue.endTime`

`method` | [src/shims/tracks.js:14](../../src/shims/tracks.js#L14)

```javascript
get endTime() { return P(this).end; } set endTime(v) { P(this).end = time('TextTrackCue.endTime', v); }
```

**Returns:** `get`

*Calls:* [`time`](#time)

<a id="texttrackcue-pauseonexit"></a>

#### `TextTrackCue.pauseOnExit`

`method` | [src/shims/tracks.js:15](../../src/shims/tracks.js#L15)

```javascript
get pauseOnExit() { return P(this).pause; } set pauseOnExit(v) { P(this).pause = !!v; }
```

**Returns:** `get`

---

<a id="vttcue"></a>

### `VTTCue`

`class` | [src/shims/tracks.js:18](../../src/shims/tracks.js#L18)

```javascript
class VTTCue extends TextTrackCue
```

Bases: [`TextTrackCue`](#texttrackcue)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#vttcue-constructor) | method |  |
| [`getCueAsHTML`](#vttcue-getcueashtml) | method |  |

<a id="vttcue-constructor"></a>

#### `VTTCue.constructor`

`method` | [src/shims/tracks.js:19](../../src/shims/tracks.js#L19)

```javascript
constructor(start, end, text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `start` |  |  |  |
| `end` |  |  |  |
| `text` |  |  |  |

*Calls:* [`TextTrackCue.constructor`](#texttrackcue-constructor), [`time`](#time)

<a id="vttcue-getcueashtml"></a>

#### `VTTCue.getCueAsHTML`

`method` | [src/shims/tracks.js:23](../../src/shims/tracks.js#L23)

```javascript
getCueAsHTML() { const f = d.createDocumentFragment(), t = d.createElement('div'); t.innerHTML = P(this).text.replace(/<(\/?)(b|i|u|ruby|rt)(?:\.[^>\s]*)?>/g, '<$1$2>').replace(/<\/?(?:c|v|lang|\d)[^>]*>/g, ''); while (t.firstChild) f.appendChild(t.firstChild); return f; }
```

---

<a id="vttregion"></a>

### `VTTRegion`

`class` | [src/shims/tracks.js:28](../../src/shims/tracks.js#L28)

```javascript
class VTTRegion { constructor() { V.set(this, { id: '', width: 100, lines: 3, regionAnchorX: 0, regionAnchorY: 100, viewportAnchorX: 0, viewportAnchorY: 100, scroll: '' }); } }
```

---

<a id="extends"></a>

### `extends`

`class` `const` | [src/shims/tracks.js:34](../../src/shims/tracks.js#L34)

```javascript
const C = { [name]: class extends base { constructor(k) { K.guard(k); super(); } get length() { return P(this).read().length; } } }[name];
```

---

<a id="empty"></a>

### `Empty`

`class` | [src/shims/tracks.js:47](../../src/shims/tracks.js#L47)

```javascript
class Empty {}
```

---

<a id="texttrack"></a>

### `TextTrack`

`class` | [src/shims/tracks.js:55](../../src/shims/tracks.js#L55)

```javascript
class TextTrack extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#texttrack-constructor) | method |  |
| [`kind`](#texttrack-kind) | method |  |
| [`language`](#texttrack-language) | method |  |
| [`mode`](#texttrack-mode) | method |  |
| [`mode`](#texttrack-mode) | method |  |
| [`cues`](#texttrack-cues) | method |  |
| [`activeCues`](#texttrack-activecues) | method |  |
| [`addCue`](#texttrack-addcue) | method |  |
| [`removeCue`](#texttrack-removecue) | method |  |

<a id="texttrack-constructor"></a>

#### `TextTrack.constructor`

`method` | [src/shims/tracks.js:56](../../src/shims/tracks.js#L56)

```javascript
constructor(k, s) { K.guard(k); super(); V.set(this, Object.assign({ mode: 'disabled', cues: [], owner: null, el: null }, s)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `s` |  |  |  |

*Calls:* [`TextTrackCue.constructor`](#texttrackcue-constructor)

<a id="texttrack-kind"></a>

#### `TextTrack.kind`

`method` | [src/shims/tracks.js:57](../../src/shims/tracks.js#L57)

```javascript
get kind() { const e = P(this).el, v = e ? e.kind : P(this).kind; return v; } get label() { return P(this).el ? P(this).el.label : P(this).label; }
```

**Returns:** `get`

*Called by:* [`kind`](#kind)

<a id="texttrack-language"></a>

#### `TextTrack.language`

`method` | [src/shims/tracks.js:58](../../src/shims/tracks.js#L58)

```javascript
get language() { return P(this).el ? P(this).el.srclang : P(this).lang; } get id() { return P(this).el ? P(this).el.id : ''; } get inBandMetadataTrackDispatchType() { return ''; }
```

**Returns:** `get`

<a id="texttrack-mode"></a>

#### `TextTrack.mode`

`method` | [src/shims/tracks.js:59](../../src/shims/tracks.js#L59)

```javascript
get mode() { return P(this).mode; }
```

**Returns:** `get`

*Called by:* [`TextTrack.mode`](#texttrack-mode)

<a id="texttrack-mode"></a>

#### `TextTrack.mode`

`method` | [src/shims/tracks.js:60](../../src/shims/tracks.js#L60)

```javascript
set mode(v) { v = String(v); const s = P(this); if (!['disabled', 'hidden', 'showing'].includes(v) || v === s.mode) return; s.mode = v; if (s.el && v !== 'disabled') load(s.el); const l = s.owner && lists.get(s.owner); if (l) K.later(() => l.dispatchEvent(new g.Event('change'))); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`TextTrack.mode`](#texttrack-mode), [`load`](#load)

<a id="texttrack-cues"></a>

#### `TextTrack.cues`

`method` | [src/shims/tracks.js:61](../../src/shims/tracks.js#L61)

```javascript
get cues() { const s = P(this); return s.mode === 'disabled' ? null : s.list || (s.list = list(CueList, () => s.cues)); }
```

**Returns:** `get`

<a id="texttrack-activecues"></a>

#### `TextTrack.activeCues`

`method` | [src/shims/tracks.js:62](../../src/shims/tracks.js#L62)

```javascript
get activeCues() { const s = P(this); return s.mode === 'disabled' ? null : s.active || (s.active = list(CueList, () => { const t = s.owner ? s.owner.currentTime : -1; return s.cues.filter(c => c.startTime <= t && t < c.endTime); })); }
```

**Returns:** `get`

<a id="texttrack-addcue"></a>

#### `TextTrack.addCue`

`method` | [src/shims/tracks.js:63](../../src/shims/tracks.js#L63)

```javascript
addCue(c) { if (!(c instanceof TextTrackCue)) throw new TypeError('TextTrack.addCue: Argument 1 does not implement interface TextTrackCue.'); const s = P(this); if (c.track) c.track.removeCue(c); P(c).track = this; let i = s.cues.length; while (i > 0 && s.cues[i - 1].startTime > c.startTime) i--; if (s.cues.length < 100000) s.cues.splice(i, 0, c); watch(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Calls:* [`watch`](#watch)

<a id="texttrack-removecue"></a>

#### `TextTrack.removeCue`

`method` | [src/shims/tracks.js:64](../../src/shims/tracks.js#L64)

```javascript
removeCue(c) { const s = P(this), i = s.cues.indexOf(c); if (i < 0) throw K.err('NotFoundError', 'Node was not found'); s.cues.splice(i, 1); P(c).track = null; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

---

<a id="mediametadata"></a>

### `MediaMetadata`

`class` | [src/shims/tracks.js:120](../../src/shims/tracks.js#L120)

```javascript
class MediaMetadata
```

---- Media Session's description of what plays ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#mediametadata-constructor) | method |  |
| [`artwork`](#mediametadata-artwork) | method |  |
| [`artwork`](#mediametadata-artwork) | method |  |

<a id="mediametadata-constructor"></a>

#### `MediaMetadata.constructor`

`method` | [src/shims/tracks.js:121](../../src/shims/tracks.js#L121)

```javascript
constructor(o) { o = o || {}; V.set(this, { title: '', artist: '', album: '', artwork: [] }); for (const k of ['title', 'artist', 'album', 'artwork']) if (o[k] !== undefined) this[k] = o[k]; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`TextTrackCue.constructor`](#texttrackcue-constructor)

<a id="mediametadata-artwork"></a>

#### `MediaMetadata.artwork`

`method` | [src/shims/tracks.js:122](../../src/shims/tracks.js#L122)

```javascript
get artwork() { return P(this).artwork; }
```

**Returns:** `get`

*Called by:* [`MediaMetadata.artwork`](#mediametadata-artwork)

<a id="mediametadata-artwork"></a>

#### `MediaMetadata.artwork`

`method` | [src/shims/tracks.js:123](../../src/shims/tracks.js#L123)

```javascript
set artwork(v) { P(this).artwork = Object.freeze(Array.from(v, a => { let src; try { src = new g.URL(a.src, d.baseURI).href; } catch (e) { throw new TypeError(`MediaMetadata: ${a && a.src} is not a valid URL.`); } return Object.freeze({ sizes: String(a.sizes || ''), src, type: String(a.type || '') }); })); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`MediaMetadata.artwork`](#mediametadata-artwork)

---

<a id="animationplaybackevent"></a>

### `AnimationPlaybackEvent`

`class` | [src/shims/tracks.js:129](../../src/shims/tracks.js#L129)

```javascript
class AnimationPlaybackEvent extends g.Event
```

Bases: `g.Event`, `g`

---- events ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#animationplaybackevent-constructor) | method |  |
| [`currentTime`](#animationplaybackevent-currenttime) | method |  |

<a id="animationplaybackevent-constructor"></a>

#### `AnimationPlaybackEvent.constructor`

`method` | [src/shims/tracks.js:130](../../src/shims/tracks.js#L130)

```javascript
constructor(type, o) { super(type, o); o = o || {}; V.set(this, { c: o.currentTime === undefined ? null : o.currentTime, t: o.timelineTime === undefined ? null : o.timelineTime }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `type` |  |  |  |
| `o` |  |  |  |

*Calls:* [`TextTrackCue.constructor`](#texttrackcue-constructor)

<a id="animationplaybackevent-currenttime"></a>

#### `AnimationPlaybackEvent.currentTime`

`method` | [src/shims/tracks.js:131](../../src/shims/tracks.js#L131)

```javascript
get currentTime() { return P(this).c; } get timelineTime() { return P(this).t; }
```

**Returns:** `get`

---

## Functions

<a id="time"></a>

### `time`

`function` `const` | [src/shims/tracks.js:9](../../src/shims/tracks.js#L9)

```javascript
const time = (n, v) => { v = +v; if (Number.isNaN(v)) throw new TypeError(`${n} setter: Value being assigned is not a finite floating-point value.`); return v; };
```

---- cues ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `v` |  |  |  |

*Called by:* [`TextTrackCue.endTime`](#texttrackcue-endtime), [`TextTrackCue.startTime`](#texttrackcue-starttime), [`VTTCue.constructor`](#vttcue-constructor)

---

<a id="listclass"></a>

### `listClass`

`function` | [src/shims/tracks.js:33](../../src/shims/tracks.js#L33)

```javascript
function listClass(name, base, extra)
```

---- lists: own indices over a live source ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` |  |  |  |
| `base` |  |  |  |
| `extra` |  |  |  |

*Calls:* [`TextTrackCue.constructor`](#texttrackcue-constructor)

---

<a id="list"></a>

### `list`

`function` | [src/shims/tracks.js:37](../../src/shims/tracks.js#L37)

```javascript
function list(C, read)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `C` |  |  |  |
| `read` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read), [`C`](src.shims.web_audio.js.md#c)

---

<a id="watch"></a>

### `watch`

`function` | [src/shims/tracks.js:69](../../src/shims/tracks.js#L69)

```javascript
function watch(t)
```

cuechange, enter and exit follow the media's own timeupdate.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Called by:* [`TextTrack.addCue`](#texttrack-addcue)

---

<a id="parse"></a>

### `parse`

`function` | [src/shims/tracks.js:93](../../src/shims/tracks.js#L93)

```javascript
function parse(text)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec), [`VTTCue`](#vttcue)

*Called by:* [`SVGLength.unitType`](src.shims.svg_dom.js.md#svglength-unittype), [`SVGLength.valueInSpecifiedUnits`](src.shims.svg_dom.js.md#svglength-valueinspecifiedunits), [`SVGLength.valueInSpecifiedUnits`](src.shims.svg_dom.js.md#svglength-valueinspecifiedunits), [`length`](src.shims.svg_dom.js.md#length), [`load`](#load), [`cws_crx_id`](src.web_store.c.md#cws_crx_id), [`cws_crx_verify`](src.web_store.c.md#cws_crx_verify)

---

<a id="load"></a>

### `load`

`function` | [src/shims/tracks.js:104](../../src/shims/tracks.js#L104)

```javascript
function load(e)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` |  |  |  |

*Calls:* [`parse`](#parse)

*Called by:* [`TextTrack.mode`](#texttrack-mode)

---

<a id="named"></a>

### `named`

`function` `const` | [src/shims/tracks.js:153](../../src/shims/tracks.js#L153)

```javascript
const named = (c, n) => { if (n === '') return null; const l = Array.from(c).filter(e => e.id === n || e.getAttribute('name') === n); if (l.length < 2) return l[0] || null; const r = nodes(l); Object.setPrototypeOf(r, RL); return r; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |
| `n` |  |  |  |

---

## Other Members

<a id="texttracks"></a>

### `textTracks`

`method` | [src/shims/tracks.js:82](../../src/shims/tracks.js#L82)

```javascript
get textTracks() { let l = lists.get(this); if (!l) lists.set(this, l = list(TrackList, () => tracksOf(this))); return l; },
```

**Returns:** `get`

---

<a id="addtexttrack"></a>

### `addTextTrack`

`method` | [src/shims/tracks.js:83](../../src/shims/tracks.js#L83)

```javascript
addTextTrack(kind, label, lang)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kind` |  |  |  |
| `label` |  |  |  |
| `lang` |  |  |  |

*Calls:* [`TextTrack`](#texttrack)

---

<a id="track"></a>

### `track`

`method` | [src/shims/tracks.js:111](../../src/shims/tracks.js#L111)

```javascript
get track() { return trackOf(this); }, get readyState() { return state.get(this) || 0; },
```

**Returns:** `get`

*Calls:* [`TextTrackCue.track`](#texttrackcue-track)

---

<a id="kind"></a>

### `kind`

`method` | [src/shims/tracks.js:112](../../src/shims/tracks.js#L112)

```javascript
get kind() { const v = this.getAttribute('kind'); return v === null ? 'subtitles' : KINDS.includes(K.lc(v)) ? K.lc(v) : 'metadata'; }, set kind(v) { this.setAttribute('kind', String(v)); },
```

**Returns:** `get`

*Calls:* [`TextTrack.kind`](#texttrack-kind)

---

<a id="src"></a>

### `src`

`method` | [src/shims/tracks.js:113](../../src/shims/tracks.js#L113)

```javascript
get src() { const v = this.getAttribute('src'); if (!v) return ''; try { return new g.URL(v, d.baseURI).href; } catch (e) { return v; } }, set src(v) { state.delete(this); this.setAttribute('src', String(v)); },
```

**Returns:** `get`

---

<a id="default"></a>

### `default`

`method` | [src/shims/tracks.js:114](../../src/shims/tracks.js#L114)

```javascript
get default() { return this.hasAttribute('default'); }, set default(v) { if (v) this.setAttribute('default', ''); else this.removeAttribute('default'); }
```

**Returns:** `get`

---

<a id="value"></a>

### `value`

`method` | [src/shims/tracks.js:148](../../src/shims/tracks.js#L148)

```javascript
get value() { for (const e of Array.from(this)) if (e.type === 'radio' && e.checked) return e.value; return ''; },
```

**Returns:** `get`

*Called by:* [`value`](#value)

---

<a id="value"></a>

### `value`

`method` | [src/shims/tracks.js:149](../../src/shims/tracks.js#L149)

```javascript
set value(v) { for (const e of Array.from(this)) if (e.type === 'radio' && e.value === String(v)) { e.checked = true; return; } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`value`](#value)

---
