# `src/shims/waapi.js`

> Source: [src/shims/waapi.js:1](../../src/shims/waapi.js#L1) | language `js` | coverage 5.2% | [API index](../index.md)

Web Animations 1 (spec/js_web.md 2): a running animation writes the interpolated value over the inline style once a frame and puts back what the page had when it stops taking effect.

## Contents

- **Classes:** [`AnimationEffect`](#animationeffect), [`KeyframeEffect`](#keyframeeffect), [`Animation`](#animation), [`AnimationTimeline`](#animationtimeline), [`DocumentTimeline`](#documenttimeline)
- **Functions:** [`now`](#now), [`bezier`](#bezier), [`f`](#f), [`steps`](#steps), [`linearFn`](#linearfn), [`easing`](#easing), [`rgba`](#rgba), [`split`](#split), [`blend`](#blend), [`add`](#add), [`frames`](#frames), [`timing`](#timing), [`computed`](#computed), [`overall`](#overall), [`own`](#own), [`sample`](#sample), [`base`](#base), [`paint`](#paint), [`release`](#release), [`attach`](#attach), [`frame`](#frame), [`tick`](#tick), [`wake`](#wake), [`promise`](#promise), [`fire`](#fire), [`replaced`](#replaced), [`settle`](#settle), [`relevant`](#relevant), [`Home`](#home)
- **Other Members:** [`animate`](#animate), [`getAnimations`](#getanimations)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class AnimationEffect
    AnimationEffect : constructor()
    AnimationEffect : getTiming()
    AnimationEffect : getComputedTiming()
    AnimationEffect : updateTiming()
    class KeyframeEffect
    KeyframeEffect : constructor()
    KeyframeEffect : target()
    KeyframeEffect : target()
    KeyframeEffect : pseudoElement()
    KeyframeEffect : pseudoElement()
    KeyframeEffect : composite()
    KeyframeEffect : composite()
    KeyframeEffect : iterationComposite()
    KeyframeEffect : iterationComposite()
    KeyframeEffect : getKeyframes()
    KeyframeEffect : setKeyframes()
    class Animation
    Animation : constructor()
    Animation : id()
    Animation : effect()
    Animation : effect()
    Animation : timeline()
    Animation : startTime()
    Animation : startTime()
    Animation : currentTime()
    Animation : t()
    Animation : currentTime()
    Animation : playbackRate()
    Animation : playbackRate()
    Animation : playState()
    Animation : replaceState()
    Animation : pending()
    Animation : ready()
    Animation : finished()
    Animation : play()
    Animation : pause()
    Animation : finish()
    Animation : cancel()
    Animation : reverse()
    Animation : updatePlaybackRate()
    Animation : persist()
    class AnimationTimeline
    class DocumentTimeline
    AnimationEffect <|-- KeyframeEffect
    class EventTarget
    EventTarget <|-- Animation
    AnimationTimeline <|-- DocumentTimeline
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_waapi_js__bezier(["bezier"])
    n_src_shims_waapi_js__f(["f"])
    n_src_shims_waapi_js__easing(["easing"])
    n_src_shims_waapi_js__linearFn(["linearFn"])
    n_src_shims_waapi_js__steps(["steps"])
    n_src_shims_waapi_js__split(["split"])
    n_src_shims_waapi_js__rgba(["rgba"])
    n_src_shims_waapi_js__blend(["blend"])
    n_src_shims_waapi_js__add(["add"])
    n_src_shims_waapi_js__frames(["frames"])
    n_src_shims_waapi_js__timing(["timing"])
    n_src_shims_waapi_js__AnimationEffect_getComputedTiming(["AnimationEffect.getComputedTiming"])
    n_src_shims_waapi_js__computed(["computed"])
    n_src_shims_waapi_js__AnimationEffect_updateTiming(["AnimationEffect.updateTiming"])
    n_src_shims_waapi_js__wake(["wake"])
    n_src_shims_waapi_js__KeyframeEffect_constructor(["KeyframeEffect.constructor"])
    n_src_shims_waapi_js__AnimationEffect_constructor(["AnimationEffect.constructor"])
    n_src_shims_waapi_js__KeyframeEffect_target_205(["KeyframeEffect.target"])
    n_src_shims_waapi_js__KeyframeEffect_target(["KeyframeEffect.target"])
    n_src_shims_waapi_js__release(["release"])
    n_src_shims_waapi_js__KeyframeEffect_pseudoElement_207(["KeyframeEffect.pseudoElement"])
    n_src_shims_waapi_js__KeyframeEffect_pseudoElement(["KeyframeEffect.pseudoElement"])
    n_src_shims_waapi_js__KeyframeEffect_composite_209(["KeyframeEffect.composite"])
    n_src_shims_waapi_js__KeyframeEffect_composite(["KeyframeEffect.composite"])
    n_src_shims_waapi_js__KeyframeEffect_iterationComposite_211(["KeyframeEffect.iterationComposite"])
    n_src_shims_waapi_js__KeyframeEffect_iterationComposite(["KeyframeEffect.iterationComposite"])
    n_src_shims_waapi_js__KeyframeEffect_setKeyframes(["KeyframeEffect.setKeyframes"])
    n_src_shims_waapi_js__bezier --> n_src_shims_waapi_js__f
    n_src_shims_waapi_js__easing --> n_src_shims_waapi_js__bezier
    n_src_shims_waapi_js__easing --> n_src_shims_waapi_js__linearFn
    n_src_shims_waapi_js__easing --> n_src_shims_waapi_js__steps
    n_src_shims_waapi_js__split --> n_src_shims_waapi_js__rgba
    n_src_shims_waapi_js__blend --> n_src_shims_waapi_js__split
    n_src_shims_waapi_js__add --> n_src_shims_waapi_js__split
    n_src_shims_waapi_js__frames --> n_src_shims_waapi_js__easing
    n_src_shims_waapi_js__timing --> n_src_shims_waapi_js__easing
    n_src_shims_waapi_js__AnimationEffect_getComputedTiming --> n_src_shims_waapi_js__computed
    n_src_shims_waapi_js__AnimationEffect_updateTiming --> n_src_shims_waapi_js__timing
    n_src_shims_waapi_js__AnimationEffect_updateTiming --> n_src_shims_waapi_js__wake
    n_src_shims_waapi_js__KeyframeEffect_constructor --> n_src_shims_waapi_js__AnimationEffect_constructor
    n_src_shims_waapi_js__KeyframeEffect_constructor --> n_src_shims_waapi_js__frames
    n_src_shims_waapi_js__KeyframeEffect_constructor --> n_src_shims_waapi_js__timing
    n_src_shims_waapi_js__KeyframeEffect_target_205 --> n_src_shims_waapi_js__KeyframeEffect_target
    n_src_shims_waapi_js__KeyframeEffect_target_205 --> n_src_shims_waapi_js__release
    n_src_shims_waapi_js__KeyframeEffect_target_205 --> n_src_shims_waapi_js__wake
    n_src_shims_waapi_js__KeyframeEffect_pseudoElement_207 --> n_src_shims_waapi_js__KeyframeEffect_pseudoElement
    n_src_shims_waapi_js__KeyframeEffect_composite_209 --> n_src_shims_waapi_js__KeyframeEffect_composite
    n_src_shims_waapi_js__KeyframeEffect_iterationComposite_211 --> n_src_shims_waapi_js__KeyframeEffect_iterationComposite
    n_src_shims_waapi_js__KeyframeEffect_setKeyframes --> n_src_shims_waapi_js__frames
    n_src_shims_waapi_js__KeyframeEffect_setKeyframes --> n_src_shims_waapi_js__release
    n_src_shims_waapi_js__KeyframeEffect_setKeyframes --> n_src_shims_waapi_js__wake
```

## Classes

<a id="animationeffect"></a>

### `AnimationEffect`

`class` | [src/shims/waapi.js:187](../../src/shims/waapi.js#L187)

```javascript
class AnimationEffect
```

Subclasses: [`KeyframeEffect`](#keyframeeffect)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#animationeffect-constructor) | method |  |
| [`getTiming`](#animationeffect-gettiming) | method |  |
| [`getComputedTiming`](#animationeffect-getcomputedtiming) | method |  |
| [`updateTiming`](#animationeffect-updatetiming) | method |  |

<a id="animationeffect-constructor"></a>

#### `AnimationEffect.constructor`

`method` | [src/shims/waapi.js:188](../../src/shims/waapi.js#L188)

```javascript
constructor(k) { K.guard(k); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |

*Called by:* [`Animation.constructor`](#animation-constructor), [`KeyframeEffect.constructor`](#keyframeeffect-constructor)

<a id="animationeffect-gettiming"></a>

#### `AnimationEffect.getTiming`

`method` | [src/shims/waapi.js:189](../../src/shims/waapi.js#L189)

```javascript
getTiming() { return plain(P(this).timing); }
```

*Calls:* [`of.plain`](src.shims.clone.js.md#of-plain)

<a id="animationeffect-getcomputedtiming"></a>

#### `AnimationEffect.getComputedTiming`

`method` | [src/shims/waapi.js:190](../../src/shims/waapi.js#L190)

```javascript
getComputedTiming()
```

*Calls:* [`active`](include.frame_clock.h.md#active), [`of.plain`](src.shims.clone.js.md#of-plain), [`computed`](#computed)

<a id="animationeffect-updatetiming"></a>

#### `AnimationEffect.updateTiming`

`method` | [src/shims/waapi.js:195](../../src/shims/waapi.js#L195)

```javascript
updateTiming(o) { const s = P(this); timing(o, s.timing); if (s.animation) wake(s.animation); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`timing`](#timing), [`wake`](#wake)

---

<a id="keyframeeffect"></a>

### `KeyframeEffect`

`class` | [src/shims/waapi.js:197](../../src/shims/waapi.js#L197)

```javascript
class KeyframeEffect extends AnimationEffect
```

Bases: [`AnimationEffect`](#animationeffect)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#keyframeeffect-constructor) | method |  |
| [`target`](#keyframeeffect-target) | method |  |
| [`target`](#keyframeeffect-target) | method |  |
| [`pseudoElement`](#keyframeeffect-pseudoelement) | method |  |
| [`pseudoElement`](#keyframeeffect-pseudoelement) | method |  |
| [`composite`](#keyframeeffect-composite) | method |  |
| [`composite`](#keyframeeffect-composite) | method |  |
| [`iterationComposite`](#keyframeeffect-iterationcomposite) | method |  |
| [`iterationComposite`](#keyframeeffect-iterationcomposite) | method |  |
| [`getKeyframes`](#keyframeeffect-getkeyframes) | method |  |
| [`setKeyframes`](#keyframeeffect-setkeyframes) | method |  |

<a id="keyframeeffect-constructor"></a>

#### `KeyframeEffect.constructor`

`method` | [src/shims/waapi.js:198](../../src/shims/waapi.js#L198)

```javascript
constructor(target, kf, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `target` |  |  |  |
| `kf` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AnimationEffect.constructor`](#animationeffect-constructor), [`frames`](#frames), [`timing`](#timing)

<a id="keyframeeffect-target"></a>

#### `KeyframeEffect.target`

`method` | [src/shims/waapi.js:204](../../src/shims/waapi.js#L204)

```javascript
get target() { return P(this).target; }
```

**Returns:** `get`

*Called by:* [`KeyframeEffect.target`](#keyframeeffect-target)

<a id="keyframeeffect-target"></a>

#### `KeyframeEffect.target`

`method` | [src/shims/waapi.js:205](../../src/shims/waapi.js#L205)

```javascript
set target(v) { const s = P(this); if (s.animation) release(s.animation); s.target = v; if (s.animation) wake(s.animation); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`KeyframeEffect.target`](#keyframeeffect-target), [`release`](#release), [`wake`](#wake)

<a id="keyframeeffect-pseudoelement"></a>

#### `KeyframeEffect.pseudoElement`

`method` | [src/shims/waapi.js:206](../../src/shims/waapi.js#L206)

```javascript
get pseudoElement() { return P(this).pseudo; }
```

**Returns:** `get`

*Called by:* [`KeyframeEffect.pseudoElement`](#keyframeeffect-pseudoelement)

<a id="keyframeeffect-pseudoelement"></a>

#### `KeyframeEffect.pseudoElement`

`method` | [src/shims/waapi.js:207](../../src/shims/waapi.js#L207)

```javascript
set pseudoElement(v) { P(this).pseudo = v === null ? null : String(v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`KeyframeEffect.pseudoElement`](#keyframeeffect-pseudoelement)

<a id="keyframeeffect-composite"></a>

#### `KeyframeEffect.composite`

`method` | [src/shims/waapi.js:208](../../src/shims/waapi.js#L208)

```javascript
get composite() { return P(this).composite; }
```

**Returns:** `get`

*Called by:* [`KeyframeEffect.composite`](#keyframeeffect-composite)

<a id="keyframeeffect-composite"></a>

#### `KeyframeEffect.composite`

`method` | [src/shims/waapi.js:209](../../src/shims/waapi.js#L209)

```javascript
set composite(v) { P(this).composite = String(v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`KeyframeEffect.composite`](#keyframeeffect-composite)

<a id="keyframeeffect-iterationcomposite"></a>

#### `KeyframeEffect.iterationComposite`

`method` | [src/shims/waapi.js:210](../../src/shims/waapi.js#L210)

```javascript
get iterationComposite() { return P(this).iter; }
```

**Returns:** `get`

*Called by:* [`KeyframeEffect.iterationComposite`](#keyframeeffect-iterationcomposite)

<a id="keyframeeffect-iterationcomposite"></a>

#### `KeyframeEffect.iterationComposite`

`method` | [src/shims/waapi.js:211](../../src/shims/waapi.js#L211)

```javascript
set iterationComposite(v) { P(this).iter = String(v); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`KeyframeEffect.iterationComposite`](#keyframeeffect-iterationcomposite)

<a id="keyframeeffect-getkeyframes"></a>

#### `KeyframeEffect.getKeyframes`

`method` | [src/shims/waapi.js:212](../../src/shims/waapi.js#L212)

```javascript
getKeyframes() { return P(this).frames.map(f => Object.assign({ offset: f.offset, computedOffset: f.computed, easing: f.easing, composite: f.composite }, f.props)); }
```

<a id="keyframeeffect-setkeyframes"></a>

#### `KeyframeEffect.setKeyframes`

`method` | [src/shims/waapi.js:213](../../src/shims/waapi.js#L213)

```javascript
setKeyframes(kf) { const s = P(this), l = frames(kf); if (s.animation) release(s.animation); s.frames = l; s.base = null; if (s.animation) wake(s.animation); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kf` |  |  |  |

*Calls:* [`frames`](#frames), [`release`](#release), [`wake`](#wake)

---

<a id="animation"></a>

### `Animation`

`class` | [src/shims/waapi.js:293](../../src/shims/waapi.js#L293)

```javascript
class Animation extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#animation-constructor) | method |  |
| [`id`](#animation-id) | method |  |
| [`effect`](#animation-effect) | method |  |
| [`effect`](#animation-effect) | method |  |
| [`timeline`](#animation-timeline) | method |  |
| [`startTime`](#animation-starttime) | method |  |
| [`startTime`](#animation-starttime) | method |  |
| [`currentTime`](#animation-currenttime) | method |  |
| [`t`](#animation-t) | method |  |
| [`currentTime`](#animation-currenttime) | method |  |
| [`playbackRate`](#animation-playbackrate) | method |  |
| [`playbackRate`](#animation-playbackrate) | method |  |
| [`playState`](#animation-playstate) | method |  |
| [`replaceState`](#animation-replacestate) | method |  |
| [`pending`](#animation-pending) | method |  |
| [`ready`](#animation-ready) | method |  |
| [`finished`](#animation-finished) | method |  |
| [`play`](#animation-play) | method | over() { const s = P(this), t = this.currentTime, end = s.effect ? endOf(P(s.effect).timing) : 0; return t !== null && (s.rate > 0 ? t >= end : s.rate < 0 && t... |
| [`pause`](#animation-pause) | method |  |
| [`finish`](#animation-finish) | method |  |
| [`cancel`](#animation-cancel) | method |  |
| [`reverse`](#animation-reverse) | method |  |
| [`updatePlaybackRate`](#animation-updateplaybackrate) | method |  |
| [`persist`](#animation-persist) | method |  |
| [`commitStyles`](#animation-commitstyles) | method |  |

<a id="animation-constructor"></a>

#### `Animation.constructor`

`method` | [src/shims/waapi.js:294](../../src/shims/waapi.js#L294)

```javascript
constructor(effect, timeline)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `effect` |  |  |  |
| `timeline` |  |  |  |

*Calls:* [`AnimationEffect.constructor`](#animationeffect-constructor), [`promise`](#promise)

<a id="animation-id"></a>

#### `Animation.id`

`method` | [src/shims/waapi.js:301](../../src/shims/waapi.js#L301)

```javascript
get id() { return P(this).id; } set id(v) { P(this).id = String(v); }
```

**Returns:** `get`

<a id="animation-effect"></a>

#### `Animation.effect`

`method` | [src/shims/waapi.js:302](../../src/shims/waapi.js#L302)

```javascript
get effect() { return P(this).effect; }
```

**Returns:** `get`

*Called by:* [`Animation.effect`](#animation-effect)

<a id="animation-effect"></a>

#### `Animation.effect`

`method` | [src/shims/waapi.js:303](../../src/shims/waapi.js#L303)

```javascript
set effect(v) { release(this); const s = P(this); if (s.effect) P(s.effect).animation = null; s.effect = v; if (v) { const e = P(v); if (e.animation) e.animation.effect = null; e.animation = this; wake(this); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`Animation.effect`](#animation-effect), [`release`](#release), [`wake`](#wake)

<a id="animation-timeline"></a>

#### `Animation.timeline`

`method` | [src/shims/waapi.js:304](../../src/shims/waapi.js#L304)

```javascript
get timeline() { return P(this).timeline; } set timeline(v) { P(this).timeline = v; }
```

**Returns:** `get`

<a id="animation-starttime"></a>

#### `Animation.startTime`

`method` | [src/shims/waapi.js:305](../../src/shims/waapi.js#L305)

```javascript
get startTime() { return P(this).start; }
```

**Returns:** `get`

*Called by:* [`Animation.startTime`](#animation-starttime)

<a id="animation-starttime"></a>

#### `Animation.startTime`

`method` | [src/shims/waapi.js:306](../../src/shims/waapi.js#L306)

```javascript
set startTime(v) { const s = P(this); if (v === null) { s.hold = this.currentTime; s.start = null; } else { s.start = +v; s.hold = null; } wake(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`Animation.startTime`](#animation-starttime), [`wake`](#wake)

<a id="animation-currenttime"></a>

#### `Animation.currentTime`

`method` | [src/shims/waapi.js:307](../../src/shims/waapi.js#L307)

```javascript
get currentTime() { const s = P(this); if (s.hold !== null) return s.hold; if (s.start === null) return null; const t = (now() - s.start) * s.rate, end = s.effect ? endOf(P(s.effect).timing) : 0; return s.rate > 0 ? Math.min(t, end) : Math.max(t, 0); }
```

**Returns:** `get`

*Called by:* [`Animation.currentTime`](#animation-currenttime), [`Animation.t`](#animation-t)

<a id="animation-t"></a>

#### `Animation.t`

`method` | [src/shims/waapi.js:307](../../src/shims/waapi.js#L307)

```javascript
get currentTime() { const s = P(this); if (s.hold !== null) return s.hold; if (s.start === null) return null; const t = (now() - s.start) * s.rate, end = s.effect ? endOf(P(s.effect).timing) : 0; return s.rate > 0 ? Math.min(t, end) : Math.max(t, 0); }
```

**Returns:** `ge`

*Calls:* [`Animation.currentTime`](#animation-currenttime), [`now`](#now)

<a id="animation-currenttime"></a>

#### `Animation.currentTime`

`method` | [src/shims/waapi.js:308](../../src/shims/waapi.js#L308)

```javascript
set currentTime(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`over`](gui.bui_events.c.md#over), [`Animation.currentTime`](#animation-currenttime), [`now`](#now), [`promise`](#promise), [`wake`](#wake)

<a id="animation-playbackrate"></a>

#### `Animation.playbackRate`

`method` | [src/shims/waapi.js:315](../../src/shims/waapi.js#L315)

```javascript
get playbackRate() { return P(this).rate; }
```

**Returns:** `get`

*Called by:* [`Animation.playbackRate`](#animation-playbackrate)

<a id="animation-playbackrate"></a>

#### `Animation.playbackRate`

`method` | [src/shims/waapi.js:316](../../src/shims/waapi.js#L316)

```javascript
set playbackRate(v) { const s = P(this), t = this.currentTime; s.rate = +v; if (t !== null && s.start !== null) { s.start = now() - t / s.rate; } wake(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`Animation.playbackRate`](#animation-playbackrate), [`now`](#now), [`wake`](#wake)

<a id="animation-playstate"></a>

#### `Animation.playState`

`method` | [src/shims/waapi.js:317](../../src/shims/waapi.js#L317)

```javascript
get playState() { const s = P(this), t = this.currentTime; if (t === null) return 'idle'; if (this.#over() && !s.paused) return 'finished'; return s.start === null ? 'paused' : 'running'; }
```

**Returns:** `get`

*Calls:* [`over`](gui.bui_events.c.md#over)

<a id="animation-replacestate"></a>

#### `Animation.replaceState`

`method` | [src/shims/waapi.js:318](../../src/shims/waapi.js#L318)

```javascript
get replaceState() { return P(this).replace; }
```

**Returns:** `get`

<a id="animation-pending"></a>

#### `Animation.pending`

`method` | [src/shims/waapi.js:319](../../src/shims/waapi.js#L319)

```javascript
get pending() { return false; }
```

**Returns:** `get`

<a id="animation-ready"></a>

#### `Animation.ready`

`method` | [src/shims/waapi.js:320](../../src/shims/waapi.js#L320)

```javascript
get ready() { return P(this).ready; }
```

**Returns:** `get`

*Called by:* [`ServiceWorkerContainer.controller`](src.shims.platform.js.md#serviceworkercontainer-controller)

<a id="animation-finished"></a>

#### `Animation.finished`

`method` | [src/shims/waapi.js:321](../../src/shims/waapi.js#L321)

```javascript
get finished() { return P(this).finished; }
```

**Returns:** `get`

*Called by:* [`tab_async_done`](include.tab.h.md#tab_async_done)

<a id="animation-play"></a>

#### `Animation.play`

`method` | [src/shims/waapi.js:323](../../src/shims/waapi.js#L323)

```javascript
play()
```

over() { const s = P(this), t = this.currentTime, end = s.effect ? endOf(P(s.effect).timing) : 0; return t !== null && (s.rate > 0 ? t >= end : s.rate < 0 && t <= 0); }

*Calls:* [`now`](#now), [`promise`](#promise), [`wake`](#wake)

*Called by:* [`UI_MAX_TABS`](gui.bui_window.h.md#ui_max_tabs), [`Animation.reverse`](#animation-reverse)

<a id="animation-pause"></a>

#### `Animation.pause`

`method` | [src/shims/waapi.js:330](../../src/shims/waapi.js#L330)

```javascript
pause() { const s = P(this); let t = this.currentTime; if (t === null) t = s.rate >= 0 ? 0 : endOf(P(s.effect).timing); s.hold = t; s.start = null; s.paused = true; if (s.done) promise(s); wake(this); }
```

*Calls:* [`promise`](#promise), [`wake`](#wake)

<a id="animation-finish"></a>

#### `Animation.finish`

`method` | [src/shims/waapi.js:331](../../src/shims/waapi.js#L331)

```javascript
finish()
```

*Calls:* [`wake`](#wake)

*Called by:* [`picker_cancel`](gui.bui_picker.c.md#picker_cancel), [`xj_answer`](src.ext_inject.c.md#xj_answer), [`xj_gone`](src.ext_inject.c.md#xj_gone)

<a id="animation-cancel"></a>

#### `Animation.cancel`

`method` | [src/shims/waapi.js:336](../../src/shims/waapi.js#L336)

```javascript
cancel()
```

*Calls:* [`fire`](#fire), [`promise`](#promise), [`release`](#release)

<a id="animation-reverse"></a>

#### `Animation.reverse`

`method` | [src/shims/waapi.js:340](../../src/shims/waapi.js#L340)

```javascript
reverse() { const s = P(this); s.rate = -s.rate; const t = this.currentTime; s.hold = t; this.play(); }
```

*Calls:* [`Animation.play`](#animation-play)

<a id="animation-updateplaybackrate"></a>

#### `Animation.updatePlaybackRate`

`method` | [src/shims/waapi.js:341](../../src/shims/waapi.js#L341)

```javascript
updatePlaybackRate(v) { this.playbackRate = v; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

<a id="animation-persist"></a>

#### `Animation.persist`

`method` | [src/shims/waapi.js:342](../../src/shims/waapi.js#L342)

```javascript
persist() { const s = P(this); s.keep = true; if (s.replace === 'removed') { s.replace = 'persisted'; wake(this); } }
```

*Calls:* [`wake`](#wake)

<a id="animation-commitstyles"></a>

#### `Animation.commitStyles`

`method` | [src/shims/waapi.js:343](../../src/shims/waapi.js#L343)

```javascript
commitStyles()
```

*Calls:* [`sample`](#sample)

---

<a id="animationtimeline"></a>

### `AnimationTimeline`

`class` | [src/shims/waapi.js:349](../../src/shims/waapi.js#L349)

```javascript
class AnimationTimeline { constructor(k) { K.guard(k); } get currentTime() { return now(); } }
```

Subclasses: [`DocumentTimeline`](#documenttimeline)

---

<a id="documenttimeline"></a>

### `DocumentTimeline`

`class` | [src/shims/waapi.js:350](../../src/shims/waapi.js#L350)

```javascript
class DocumentTimeline extends AnimationTimeline { #o; constructor(o) { super(K.KEY); this.#o = o && +o.originTime || 0; } get currentTime() { return now() - this.#o; } }
```

Bases: [`AnimationTimeline`](#animationtimeline)

---

## Functions

<a id="now"></a>

### `now`

`function` `const` | [src/shims/waapi.js:8](../../src/shims/waapi.js#L8)

```javascript
const now = () => { const p = g.performance; return p && typeof p.now === 'function' ? p.now() : 0; };
```

*Called by:* [`Animation.currentTime`](#animation-currenttime), [`Animation.play`](#animation-play), [`Animation.playbackRate`](#animation-playbackrate), [`Animation.t`](#animation-t)

---

<a id="bezier"></a>

### `bezier`

`function` | [src/shims/waapi.js:11](../../src/shims/waapi.js#L11)

```javascript
function bezier(x1, y1, x2, y2)
```

---- easing ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x1` |  |  |  |
| `y1` |  |  |  |
| `x2` |  |  |  |
| `y2` |  |  |  |

*Calls:* [`f`](#f)

*Called by:* [`easing`](#easing)

---

<a id="f"></a>

### `f`

`function` `const` | [src/shims/waapi.js:12](../../src/shims/waapi.js#L12)

```javascript
const f = (a, b, t) => ((1 - 3 * b + 3 * a) * t + (3 * b - 6 * a)) * t * t + 3 * a * t;
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `t` |  |  |  |

*Called by:* [`bezier`](#bezier)

---

<a id="steps"></a>

### `steps`

`function` | [src/shims/waapi.js:21](../../src/shims/waapi.js#L21)

```javascript
function steps(n, pos)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `pos` |  |  |  |

*Called by:* [`easing`](#easing)

---

<a id="linearfn"></a>

### `linearFn`

`function` | [src/shims/waapi.js:26](../../src/shims/waapi.js#L26)

```javascript
function linearFn(args)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `args` |  |  |  |

*Called by:* [`easing`](#easing)

---

<a id="easing"></a>

### `easing`

`function` | [src/shims/waapi.js:36](../../src/shims/waapi.js#L36)

```javascript
function easing(s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec), [`bezier`](#bezier), [`linearFn`](#linearfn), [`steps`](#steps)

*Called by:* [`frames`](#frames), [`timing`](#timing)

---

<a id="rgba"></a>

### `rgba`

`function` | [src/shims/waapi.js:54](../../src/shims/waapi.js#L54)

```javascript
function rgba(c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Called by:* [`c2d_serialize_color`](src.canvas2d.c.md#c2d_serialize_color), [`split`](#split)

---

<a id="split"></a>

### `split`

`function` | [src/shims/waapi.js:73](../../src/shims/waapi.js#L73)

```javascript
function split(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

*Calls:* [`rgba`](#rgba)

*Called by:* [`add`](#add), [`blend`](#blend)

---

<a id="blend"></a>

### `blend`

`function` | [src/shims/waapi.js:86](../../src/shims/waapi.js#L86)

```javascript
function blend(a, b, t)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `b` |  |  |  |
| `t` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec), [`split`](#split)

*Called by:* [`sample`](#sample)

---

<a id="add"></a>

### `add`

`function` | [src/shims/waapi.js:112](../../src/shims/waapi.js#L112)

```javascript
function add(prop, base, v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `prop` |  |  |  |
| `base` |  |  |  |
| `v` |  |  |  |

*Calls:* [`split`](#split)

*Called by:* [`sample`](#sample)

---

<a id="frames"></a>

### `frames`

`function` | [src/shims/waapi.js:122](../../src/shims/waapi.js#L122)

```javascript
function frames(kf)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `kf` |  |  |  |

*Calls:* [`easing`](#easing)

*Called by:* [`UI_MAX_TABS`](gui.bui_window.h.md#ui_max_tabs), [`KeyframeEffect.constructor`](#keyframeeffect-constructor), [`KeyframeEffect.setKeyframes`](#keyframeeffect-setkeyframes)

---

<a id="timing"></a>

### `timing`

`function` | [src/shims/waapi.js:152](../../src/shims/waapi.js#L152)

```javascript
function timing(o, into)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |
| `into` |  |  |  |

*Calls:* [`easing`](#easing)

*Called by:* [`AnimationEffect.updateTiming`](#animationeffect-updatetiming), [`KeyframeEffect.constructor`](#keyframeeffect-constructor)

---

<a id="computed"></a>

### `computed`

`function` | [src/shims/waapi.js:169](../../src/shims/waapi.js#L169)

```javascript
function computed(t, local)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |
| `local` |  |  |  |

*Calls:* [`active`](include.frame_clock.h.md#active)

*Called by:* [`AnimationEffect.getComputedTiming`](#animationeffect-getcomputedtiming), [`relevant`](#relevant), [`sample`](#sample), [`settle`](#settle)

---

<a id="overall"></a>

### `overall`

`function` `const` | [src/shims/waapi.js:178](../../src/shims/waapi.js#L178)

```javascript
const overall = (D === 0 ? (before ? 0 : t.iterations) : at / D) + t.iterationStart;
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `D` |  | `== 0 ? (before ? 0 : t.iterations) : at / D` |  |

---

<a id="own"></a>

### `own`

`function` | [src/shims/waapi.js:218](../../src/shims/waapi.js#L218)

```javascript
function own(el, prop) { return { v: el.style.getPropertyValue(prop), p: el.style.getPropertyPriority(prop), w: null }; }
```

element -> { list: [animation], own: { prop: page's inline value } }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` |  |  |  |
| `prop` |  |  |  |

*Called by:* [`paint`](#paint)

---

<a id="sample"></a>

### `sample`

`function` | [src/shims/waapi.js:219](../../src/shims/waapi.js#L219)

```javascript
function sample(a, under)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `under` |  |  |  |

*Calls:* [`add`](#add), [`base`](#base), [`blend`](#blend), [`computed`](#computed)

*Called by:* [`mo_frame`](src.motion.c.md#mo_frame), [`Animation.commitStyles`](#animation-commitstyles), [`paint`](#paint)

---

<a id="base"></a>

### `base`

`function` `const` | [src/shims/waapi.js:225](../../src/shims/waapi.js#L225)

```javascript
const base = () => { if (name in under) return under[name]; if (!e.base) e.base = {}; if (!(name in e.base)) { try { e.base[name] = g.getComputedStyle(e.target).getPropertyValue(name); } catch (x) { e.base[name] = ''; } } return e.base[name]; };
```

*Called by:* [`sample`](#sample)

---

<a id="paint"></a>

### `paint`

`function` | [src/shims/waapi.js:236](../../src/shims/waapi.js#L236)

```javascript
function paint(el)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `el` |  |  |  |

*Calls:* [`own`](#own), [`sample`](#sample)

*Called by:* [`redraw`](gui.bui_events.c.md#redraw), [`frame`](#frame), [`release`](#release), [`wake`](#wake)

---

<a id="release"></a>

### `release`

`function` | [src/shims/waapi.js:249](../../src/shims/waapi.js#L249)

```javascript
function release(a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`paint`](#paint)

*Called by:* [`Animation.cancel`](#animation-cancel), [`Animation.effect`](#animation-effect), [`KeyframeEffect.setKeyframes`](#keyframeeffect-setkeyframes), [`KeyframeEffect.target`](#keyframeeffect-target), [`replaced`](#replaced), [`settle`](#settle), [`wake`](#wake)

---

<a id="attach"></a>

### `attach`

`function` | [src/shims/waapi.js:253](../../src/shims/waapi.js#L253)

```javascript
function attach(a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Called by:* [`wake`](#wake)

---

<a id="frame"></a>

### `frame`

`function` | [src/shims/waapi.js:262](../../src/shims/waapi.js#L262)

```javascript
function frame()
```

*Calls:* [`paint`](#paint), [`settle`](#settle), [`tick`](#tick)

---

<a id="tick"></a>

### `tick`

`function` | [src/shims/waapi.js:269](../../src/shims/waapi.js#L269)

```javascript
function tick() { if (!queued) { queued = true; g.requestAnimationFrame(frame); } }
```

*Called by:* [`frame`](#frame), [`wake`](#wake)

---

<a id="wake"></a>

### `wake`

`function` | [src/shims/waapi.js:270](../../src/shims/waapi.js#L270)

```javascript
function wake(a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`attach`](#attach), [`paint`](#paint), [`release`](#release), [`settle`](#settle), [`tick`](#tick)

*Called by:* [`Animation.currentTime`](#animation-currenttime), [`Animation.effect`](#animation-effect), [`Animation.finish`](#animation-finish), [`Animation.pause`](#animation-pause), [`Animation.persist`](#animation-persist), [`Animation.play`](#animation-play), [`Animation.playbackRate`](#animation-playbackrate), [`Animation.startTime`](#animation-starttime), [`AnimationEffect.updateTiming`](#animationeffect-updatetiming), [`KeyframeEffect.setKeyframes`](#keyframeeffect-setkeyframes), [`KeyframeEffect.target`](#keyframeeffect-target)

---

<a id="promise"></a>

### `promise`

`function` | [src/shims/waapi.js:275](../../src/shims/waapi.js#L275)

```javascript
function promise(s) { s.done = false; s.finished = new Promise((res, rej) => { s.res = res; s.rej = rej; }); s.finished.catch(() => {}); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Called by:* [`Animation.cancel`](#animation-cancel), [`Animation.constructor`](#animation-constructor), [`Animation.currentTime`](#animation-currenttime), [`Animation.pause`](#animation-pause), [`Animation.play`](#animation-play)

---

<a id="fire"></a>

### `fire`

`function` | [src/shims/waapi.js:276](../../src/shims/waapi.js#L276)

```javascript
function fire(a, type, ct) { a.dispatchEvent(new g.AnimationPlaybackEvent(type, { currentTime: ct, timelineTime: now() })); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |
| `type` |  |  |  |
| `ct` |  |  |  |

*Called by:* [`nameOf`](src.shims.motion.js.md#nameof), [`Animation.cancel`](#animation-cancel), [`replaced`](#replaced), [`settle`](#settle)

---

<a id="replaced"></a>

### `replaced`

`function` | [src/shims/waapi.js:277](../../src/shims/waapi.js#L277)

```javascript
function replaced(a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`fire`](#fire), [`release`](#release)

*Called by:* [`settle`](#settle)

---

<a id="settle"></a>

### `settle`

`function` | [src/shims/waapi.js:285](../../src/shims/waapi.js#L285)

```javascript
function settle(a)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`computed`](#computed), [`fire`](#fire), [`release`](#release), [`replaced`](#replaced)

*Called by:* [`sticky_apply`](gui.bui_sticky.c.md#sticky_apply), [`ft_search`](src.find_text.c.md#ft_search), [`frame`](#frame), [`wake`](#wake)

---

<a id="relevant"></a>

### `relevant`

`function` | [src/shims/waapi.js:353](../../src/shims/waapi.js#L353)

```javascript
function relevant(root, sub)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` |  |  |  |
| `sub` |  |  |  |

*Calls:* [`computed`](#computed)

*Called by:* [`getAnimations`](#getanimations)

---

<a id="home"></a>

### `Home`

`function` `const` | [src/shims/waapi.js:359](../../src/shims/waapi.js#L359)

```javascript
const Home = (g.Element && Object.getOwnPropertyDescriptor(g.Element.prototype, 'animate')) ? g.Element.prototype : EP;
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `animate` | `g.Element && Object.getOwnPropertyDescriptor(g.Element.prototype, ' ')` |  |  |

---

## Other Members

<a id="animate"></a>

### `animate`

`method` | [src/shims/waapi.js:361](../../src/shims/waapi.js#L361)

```javascript
animate(keyframes, options) { const a = new Animation(new KeyframeEffect(this, keyframes, options)); if (options && typeof options === 'object' && options.id !== undefined) a.id = options.id; a.play(); return a; },
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `keyframes` |  |  |  |
| `options` |  |  |  |

*Calls:* [`Animation`](#animation), [`KeyframeEffect`](#keyframeeffect)

---

<a id="getanimations"></a>

### `getAnimations`

`method` | [src/shims/waapi.js:362](../../src/shims/waapi.js#L362)

```javascript
getAnimations(o) { return relevant(this, !!(o && o.subtree)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`relevant`](#relevant)

---
