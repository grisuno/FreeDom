# `src/shims/web_audio.js`

> Source: [src/shims/web_audio.js:1](../../src/shims/web_audio.js#L1) | language `js` | coverage 7.1% | [API index](../index.md)

Web Audio (spec/web_audio.md) over the engine in __waN: nodes and contexts are numbers there and WebIDL objects here.

Only for a trusted page.

## Contents

- **Classes:** [`AudioBuffer`](#audiobuffer), [`AudioParam`](#audioparam), [`AudioNode`](#audionode), [`AudioDestinationNode`](#audiodestinationnode), [`AudioScheduledSourceNode`](#audioscheduledsourcenode), [`and`](#and), [`GainNode`](#gainnode), [`ConstantSourceNode`](#constantsourcenode), [`StereoPannerNode`](#stereopannernode), [`DelayNode`](#delaynode), [`PeriodicWave`](#periodicwave), [`OscillatorNode`](#oscillatornode), [`AudioBufferSourceNode`](#audiobuffersourcenode), [`MediaElementAudioSourceNode`](#mediaelementaudiosourcenode), [`BiquadFilterNode`](#biquadfilternode), [`IIRFilterNode`](#iirfilternode), [`DynamicsCompressorNode`](#dynamicscompressornode), [`WaveShaperNode`](#waveshapernode), [`ConvolverNode`](#convolvernode), [`ChannelSplitterNode`](#channelsplitternode), [`ChannelMergerNode`](#channelmergernode), [`AnalyserNode`](#analysernode), [`PannerNode`](#pannernode), [`AudioListener`](#audiolistener), [`AudioProcessingEvent`](#audioprocessingevent), [`ScriptProcessorNode`](#scriptprocessornode), [`BaseAudioContext`](#baseaudiocontext), [`AudioContext`](#audiocontext), [`OfflineAudioCompletionEvent`](#offlineaudiocompletionevent), [`OfflineAudioContext`](#offlineaudiocontext)
- **Functions:** [`num`](#num), [`time`](#time), [`bad`](#bad), [`C`](#c), [`plane`](#plane), [`makeBuffer`](#makebuffer), [`load`](#load), [`param`](#param), [`begin`](#begin), [`setup`](#setup), [`get`](#get), [`response`](#response), [`scripts`](#scripts), [`ended`](#ended), [`release`](#release), [`turn`](#turn), [`go`](#go), [`wake`](#wake), [`pump`](#pump), [`ahead`](#ahead)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class AudioBuffer
    AudioBuffer : constructor()
    AudioBuffer : sampleRate()
    AudioBuffer : getChannelData()
    AudioBuffer : copyFromChannel()
    AudioBuffer : copyToChannel()
    class AudioParam
    AudioParam : constructor()
    AudioParam : value()
    AudioParam : value()
    AudioParam : defaultValue()
    AudioParam : automationRate()
    AudioParam : automationRate()
    AudioParam : setValueAtTime()
    AudioParam : linearRampToValueAtTime()
    AudioParam : exponentialRampToValueAtTime()
    AudioParam : setTargetAtTime()
    AudioParam : setValueCurveAtTime()
    AudioParam : cancelScheduledValues()
    AudioParam : cancelAndHoldAtTime()
    class AudioNode
    AudioNode : constructor()
    AudioNode : context()
    AudioNode : channelCount()
    AudioNode : channelCount()
    AudioNode : channelCountMode()
    AudioNode : channelCountMode()
    AudioNode : channelInterpretation()
    AudioNode : channelInterpretation()
    AudioNode : connect()
    AudioNode : disconnect()
    class AudioDestinationNode
    class AudioScheduledSourceNode
    AudioScheduledSourceNode : start()
    AudioScheduledSourceNode : stop()
    class and
    and : params()
    class GainNode
    class ConstantSourceNode
    class StereoPannerNode
    class DelayNode
    DelayNode : constructor()
    class PeriodicWave
    PeriodicWave : constructor()
    class OscillatorNode
    OscillatorNode : constructor()
    OscillatorNode : type()
    OscillatorNode : type()
    OscillatorNode : setPeriodicWave()
    class AudioBufferSourceNode
    AudioBufferSourceNode : constructor()
    AudioBufferSourceNode : buffer()
    AudioBufferSourceNode : buffer()
    AudioBufferSourceNode : start()
    class MediaElementAudioSourceNode
    class BiquadFilterNode
    BiquadFilterNode : constructor()
    BiquadFilterNode : type()
    BiquadFilterNode : getFrequencyResponse()
    class IIRFilterNode
    IIRFilterNode : constructor()
    IIRFilterNode : getFrequencyResponse()
    class DynamicsCompressorNode
    class WaveShaperNode
    WaveShaperNode : constructor()
    WaveShaperNode : curve()
    WaveShaperNode : curve()
    WaveShaperNode : oversample()
    class ConvolverNode
    ConvolverNode : constructor()
    ConvolverNode : normalize()
    ConvolverNode : buffer()
    class ChannelSplitterNode
    class ChannelMergerNode
    class AnalyserNode
    AnalyserNode : constructor()
    AnalyserNode : frequencyBinCount()
    AnalyserNode : getFloatFrequencyData()
    AnalyserNode : getFloatTimeDomainData()
    class PannerNode
    PannerNode : constructor()
    PannerNode : panningModel()
    PannerNode : distanceModel()
    PannerNode : setPosition()
    PannerNode : setOrientation()
    class AudioListener
    AudioListener : constructor()
    AudioListener : setPosition()
    AudioListener : setOrientation()
    class EventTarget
    EventTarget <|-- AudioNode
    AudioNode <|-- AudioDestinationNode
    AudioNode <|-- AudioScheduledSourceNode
    AudioNode <|-- GainNode
    AudioScheduledSourceNode <|-- ConstantSourceNode
    AudioNode <|-- StereoPannerNode
    AudioNode <|-- DelayNode
    AudioScheduledSourceNode <|-- OscillatorNode
    AudioScheduledSourceNode <|-- AudioBufferSourceNode
    AudioNode <|-- MediaElementAudioSourceNode
    AudioNode <|-- BiquadFilterNode
    AudioNode <|-- IIRFilterNode
    AudioNode <|-- DynamicsCompressorNode
    AudioNode <|-- WaveShaperNode
    AudioNode <|-- ConvolverNode
    AudioNode <|-- ChannelSplitterNode
    AudioNode <|-- ChannelMergerNode
    AudioNode <|-- AnalyserNode
    AudioNode <|-- PannerNode
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_web_audio_js__time(["time"])
    n_src_shims_web_audio_js__num(["num"])
    n_src_shims_web_audio_js__AudioBuffer_constructor(["AudioBuffer.constructor"])
    n_src_shims_web_audio_js__bad(["bad"])
    n_src_shims_web_audio_js__AudioBuffer_sampleRate(["AudioBuffer.sampleRate"])
    n_src_shims_web_audio_js__OfflineAudioContext_length(["OfflineAudioContext.length"])
    n_src_shims_web_audio_js__AudioBuffer_getChannelData(["AudioBuffer.getChannelData"])
    n_src_shims_web_audio_js__plane(["plane"])
    n_src_shims_web_audio_js__AudioBuffer_copyFromChannel(["AudioBuffer.copyFromChannel"])
    n_src_shims_web_audio_js__AudioBuffer_copyToChannel(["AudioBuffer.copyToChannel"])
    n_src_shims_web_audio_js__C(["C"])
    n_src_shims_web_audio_js__load(["load"])
    n_src_shims_web_audio_js__AudioParam_constructor(["AudioParam.constructor"])
    n_src_shims_web_audio_js__AudioParam_value(["AudioParam.value"])
    n_src_shims_web_audio_js__AudioParam_value_50(["AudioParam.value"])
    n_src_shims_web_audio_js__AudioParam_automationRate_53(["AudioParam.automationRate"])
    n_src_shims_web_audio_js__AudioParam_automationRate(["AudioParam.automationRate"])
    n_src_shims_web_audio_js__AudioParam_setValueAtTime(["AudioParam.setValueAtTime"])
    n_src_shims_web_audio_js__AudioParam_linearRampToValueAtTime(["AudioParam.linearRampToValueAtTime"])
    n_src_shims_web_audio_js__AudioParam_exponentialRampToValueAtTime(["AudioParam.exponentialRampToValueAtTime"])
    n_src_shims_web_audio_js__time --> n_src_shims_web_audio_js__num
    n_src_shims_web_audio_js__AudioBuffer_constructor --> n_src_shims_web_audio_js__bad
    n_src_shims_web_audio_js__AudioBuffer_constructor --> n_src_shims_web_audio_js__num
    n_src_shims_web_audio_js__AudioBuffer_sampleRate --> n_src_shims_web_audio_js__OfflineAudioContext_length
    n_src_shims_web_audio_js__AudioBuffer_getChannelData --> n_src_shims_web_audio_js__plane
    n_src_shims_web_audio_js__AudioBuffer_copyFromChannel --> n_src_shims_web_audio_js__plane
    n_src_shims_web_audio_js__AudioBuffer_copyToChannel --> n_src_shims_web_audio_js__C
    n_src_shims_web_audio_js__AudioBuffer_copyToChannel --> n_src_shims_web_audio_js__plane
    n_src_shims_web_audio_js__load --> n_src_shims_web_audio_js__C
    n_src_shims_web_audio_js__load --> n_src_shims_web_audio_js__bad
    n_src_shims_web_audio_js__AudioParam_constructor --> n_src_shims_web_audio_js__AudioBuffer_constructor
    n_src_shims_web_audio_js__AudioParam_value --> n_src_shims_web_audio_js__C
    n_src_shims_web_audio_js__AudioParam_value_50 --> n_src_shims_web_audio_js__AudioParam_value
    n_src_shims_web_audio_js__AudioParam_value_50 --> n_src_shims_web_audio_js__C
    n_src_shims_web_audio_js__AudioParam_value_50 --> n_src_shims_web_audio_js__bad
    n_src_shims_web_audio_js__AudioParam_value_50 --> n_src_shims_web_audio_js__num
    n_src_shims_web_audio_js__AudioParam_automationRate_53 --> n_src_shims_web_audio_js__AudioParam_automationRate
    n_src_shims_web_audio_js__AudioParam_automationRate_53 --> n_src_shims_web_audio_js__C
    n_src_shims_web_audio_js__AudioParam_automationRate_53 --> n_src_shims_web_audio_js__bad
    n_src_shims_web_audio_js__AudioParam_setValueAtTime --> n_src_shims_web_audio_js__num
    n_src_shims_web_audio_js__AudioParam_setValueAtTime --> n_src_shims_web_audio_js__time
    n_src_shims_web_audio_js__AudioParam_linearRampToValueAtTime --> n_src_shims_web_audio_js__num
    n_src_shims_web_audio_js__AudioParam_linearRampToValueAtTime --> n_src_shims_web_audio_js__time
    n_src_shims_web_audio_js__AudioParam_exponentialRampToValueAtTime --> n_src_shims_web_audio_js__num
```

## Classes

<a id="audiobuffer"></a>

### `AudioBuffer`

`class` | [src/shims/web_audio.js:23](../../src/shims/web_audio.js#L23)

```javascript
class AudioBuffer
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audiobuffer-constructor) | method |  |
| [`sampleRate`](#audiobuffer-samplerate) | method |  |
| [`getChannelData`](#audiobuffer-getchanneldata) | method |  |
| [`copyFromChannel`](#audiobuffer-copyfromchannel) | method |  |
| [`copyToChannel`](#audiobuffer-copytochannel) | method |  |

<a id="audiobuffer-constructor"></a>

#### `AudioBuffer.constructor`

`method` | [src/shims/web_audio.js:24](../../src/shims/web_audio.js#L24)

```javascript
constructor(o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`bad`](#bad), [`num`](#num)

*Called by:* [`AnalyserNode.constructor`](#analysernode-constructor), [`AudioBufferSourceNode.constructor`](#audiobuffersourcenode-constructor), [`AudioContext.constructor`](#audiocontext-constructor), [`AudioListener.constructor`](#audiolistener-constructor), [`AudioNode.constructor`](#audionode-constructor), [`AudioParam.constructor`](#audioparam-constructor), [`BaseAudioContext.constructor`](#baseaudiocontext-constructor), [`BiquadFilterNode.constructor`](#biquadfilternode-constructor), [`ConvolverNode.constructor`](#convolvernode-constructor), [`DelayNode.constructor`](#delaynode-constructor), [`IIRFilterNode.constructor`](#iirfilternode-constructor), [`OfflineAudioContext.constructor`](#offlineaudiocontext-constructor) and 4 more

<a id="audiobuffer-samplerate"></a>

#### `AudioBuffer.sampleRate`

`method` | [src/shims/web_audio.js:30](../../src/shims/web_audio.js#L30)

```javascript
get sampleRate() { return S(this).rate; } get length() { return S(this).n; } get duration() { const s = S(this); return s.n / s.rate; } get numberOfChannels() { return S(this).d.length; }
```

**Returns:** `get`

*Calls:* [`OfflineAudioContext.length`](#offlineaudiocontext-length)

*Called by:* [`BaseAudioContext.destination`](#baseaudiocontext-destination)

<a id="audiobuffer-getchanneldata"></a>

#### `AudioBuffer.getChannelData`

`method` | [src/shims/web_audio.js:31](../../src/shims/web_audio.js#L31)

```javascript
getChannelData(i) { const d = plane(this, i); S(this).seen = true; return d; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |

*Calls:* [`plane`](#plane)

<a id="audiobuffer-copyfromchannel"></a>

#### `AudioBuffer.copyFromChannel`

`method` | [src/shims/web_audio.js:32](../../src/shims/web_audio.js#L32)

```javascript
copyFromChannel(to, i, at) { const d = plane(this, i); at = at >>> 0; if (at < d.length) to.set(d.subarray(at, at + Math.min(to.length, d.length - at))); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` |  |  |  |
| `i` |  |  |  |
| `at` |  |  |  |

*Calls:* [`plane`](#plane)

<a id="audiobuffer-copytochannel"></a>

#### `AudioBuffer.copyToChannel`

`method` | [src/shims/web_audio.js:33](../../src/shims/web_audio.js#L33)

```javascript
copyToChannel(from, i, at) { const d = plane(this, i), s = S(this); at = at >>> 0; for (const [c, id] of s.held) C(c, O.SET, id, P.ORPHAN, 1); s.held.clear(); if (at < d.length) d.set(from.subarray(0, d.length - at), at); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `from` |  |  |  |
| `i` |  |  |  |
| `at` |  |  |  |

*Calls:* [`C`](#c), [`plane`](#plane)

---

<a id="audioparam"></a>

### `AudioParam`

`class` | [src/shims/web_audio.js:47](../../src/shims/web_audio.js#L47)

```javascript
class AudioParam
```

---- parameters ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audioparam-constructor) | method |  |
| [`value`](#audioparam-value) | method |  |
| [`value`](#audioparam-value) | method |  |
| [`defaultValue`](#audioparam-defaultvalue) | method |  |
| [`automationRate`](#audioparam-automationrate) | method |  |
| [`automationRate`](#audioparam-automationrate) | method |  |
| [`setValueAtTime`](#audioparam-setvalueattime) | method | ev(type, v, t, x) { const s = S(this); if (C(s.c, O.EVENT, s.id, s.p, type, v, t, x \|\| 0) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add events... |
| [`linearRampToValueAtTime`](#audioparam-linearramptovalueattime) | method |  |
| [`exponentialRampToValueAtTime`](#audioparam-exponentialramptovalueattime) | method |  |
| [`setTargetAtTime`](#audioparam-settargetattime) | method |  |
| [`setValueCurveAtTime`](#audioparam-setvaluecurveattime) | method |  |
| [`cancelScheduledValues`](#audioparam-cancelscheduledvalues) | method |  |
| [`cancelAndHoldAtTime`](#audioparam-cancelandholdattime) | method |  |

<a id="audioparam-constructor"></a>

#### `AudioParam.constructor`

`method` | [src/shims/web_audio.js:48](../../src/shims/web_audio.js#L48)

```javascript
constructor(k, node, id, p, def, lo, hi, fixed) { K.guard(k); V.set(this, { node, c: node ? S(node).c : null, id, p, def, lo, hi, rate: 'a-rate', fixed }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `node` |  |  |  |
| `id` |  |  |  |
| `p` |  |  |  |
| `def` |  |  |  |
| `lo` |  |  |  |
| `hi` |  |  |  |
| `fixed` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor)

<a id="audioparam-value"></a>

#### `AudioParam.value`

`method` | [src/shims/web_audio.js:49](../../src/shims/web_audio.js#L49)

```javascript
get value() { const s = S(this); return s.last !== undefined && s.c.slot < 0 ? s.last : Math.fround(C(s.c, O.PGET, s.id, s.p)); }
```

**Returns:** `get`

*Calls:* [`C`](#c)

*Called by:* [`AudioParam.value`](#audioparam-value)

<a id="audioparam-value"></a>

#### `AudioParam.value`

`method` | [src/shims/web_audio.js:50](../../src/shims/web_audio.js#L50)

```javascript
set value(v) { const s = S(this); v = s.last = Math.fround(num(v)); if (C(s.c, O.PSET, s.id, s.p, v) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add events during a curve event'); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioParam.value`](#audioparam-value), [`C`](#c), [`bad`](#bad), [`num`](#num)

<a id="audioparam-defaultvalue"></a>

#### `AudioParam.defaultValue`

`method` | [src/shims/web_audio.js:51](../../src/shims/web_audio.js#L51)

```javascript
get defaultValue() { return S(this).def; } get minValue() { return S(this).lo; } get maxValue() { return S(this).hi; }
```

**Returns:** `get`

<a id="audioparam-automationrate"></a>

#### `AudioParam.automationRate`

`method` | [src/shims/web_audio.js:52](../../src/shims/web_audio.js#L52)

```javascript
get automationRate() { return S(this).rate; }
```

**Returns:** `get`

*Called by:* [`AudioParam.automationRate`](#audioparam-automationrate)

<a id="audioparam-automationrate"></a>

#### `AudioParam.automationRate`

`method` | [src/shims/web_audio.js:53](../../src/shims/web_audio.js#L53)

```javascript
set automationRate(v) { const s = S(this); if (v !== 'a-rate' && v !== 'k-rate') return; if (s.fixed && v !== s.rate) bad('InvalidStateError', 'The automation rate of this parameter cannot change'); s.rate = v; C(s.c, O.KRATE, s.id, s.p, v === 'k-rate' ? 1 : 0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioParam.automationRate`](#audioparam-automationrate), [`C`](#c), [`bad`](#bad)

<a id="audioparam-setvalueattime"></a>

#### `AudioParam.setValueAtTime`

`method` | [src/shims/web_audio.js:55](../../src/shims/web_audio.js#L55)

```javascript
setValueAtTime(v, t) { return this.#ev(0, num(v), time(t, 'startTime')); }
```

ev(type, v, t, x) { const s = S(this); if (C(s.c, O.EVENT, s.id, s.p, type, v, t, x || 0) !== 0 && s.c.slot >= 0) bad('NotSupportedError', 'Can\'t add events during a curve event'); return this; }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `t` |  |  |  |

*Calls:* [`num`](#num), [`time`](#time), [`ev`](src.shims.xpath.js.md#ev)

<a id="audioparam-linearramptovalueattime"></a>

#### `AudioParam.linearRampToValueAtTime`

`method` | [src/shims/web_audio.js:56](../../src/shims/web_audio.js#L56)

```javascript
linearRampToValueAtTime(v, t) { return this.#ev(1, num(v), time(t, 'endTime')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `t` |  |  |  |

*Calls:* [`num`](#num), [`time`](#time), [`ev`](src.shims.xpath.js.md#ev)

<a id="audioparam-exponentialramptovalueattime"></a>

#### `AudioParam.exponentialRampToValueAtTime`

`method` | [src/shims/web_audio.js:57](../../src/shims/web_audio.js#L57)

```javascript
exponentialRampToValueAtTime(v, t) { v = num(v); if (v === 0) throw new RangeError('The value passed to exponentialRampToValueAtTime must be non-zero.'); return this.#ev(2, v, time(t, 'endTime')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `t` |  |  |  |

*Calls:* [`num`](#num), [`time`](#time), [`ev`](src.shims.xpath.js.md#ev)

<a id="audioparam-settargetattime"></a>

#### `AudioParam.setTargetAtTime`

`method` | [src/shims/web_audio.js:58](../../src/shims/web_audio.js#L58)

```javascript
setTargetAtTime(v, t, x) { return this.#ev(3, num(v), time(t, 'startTime'), time(x, 'timeConstant')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `t` |  |  |  |
| `x` |  |  |  |

*Calls:* [`num`](#num), [`time`](#time), [`ev`](src.shims.xpath.js.md#ev)

<a id="audioparam-setvaluecurveattime"></a>

#### `AudioParam.setValueCurveAtTime`

`method` | [src/shims/web_audio.js:59](../../src/shims/web_audio.js#L59)

```javascript
setValueCurveAtTime(cv, t, x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cv` |  |  |  |
| `t` |  |  |  |
| `x` |  |  |  |

*Calls:* [`bad`](#bad), [`num`](#num), [`time`](#time)

<a id="audioparam-cancelscheduledvalues"></a>

#### `AudioParam.cancelScheduledValues`

`method` | [src/shims/web_audio.js:64](../../src/shims/web_audio.js#L64)

```javascript
cancelScheduledValues(t) { const s = S(this); C(s.c, O.CANCEL, s.id, s.p, time(t, 'startTime'), 0); return this; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`C`](#c), [`time`](#time)

<a id="audioparam-cancelandholdattime"></a>

#### `AudioParam.cancelAndHoldAtTime`

`method` | [src/shims/web_audio.js:65](../../src/shims/web_audio.js#L65)

```javascript
cancelAndHoldAtTime(t) { const s = S(this); C(s.c, O.CANCEL, s.id, s.p, time(t, 'cancelTime'), 1); return this; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`C`](#c), [`time`](#time)

---

<a id="audionode"></a>

### `AudioNode`

`class` | [src/shims/web_audio.js:71](../../src/shims/web_audio.js#L71)

```javascript
class AudioNode extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

Subclasses: [`AnalyserNode`](#analysernode), [`AudioDestinationNode`](#audiodestinationnode), [`AudioScheduledSourceNode`](#audioscheduledsourcenode), [`BiquadFilterNode`](#biquadfilternode), [`ChannelMergerNode`](#channelmergernode), [`ChannelSplitterNode`](#channelsplitternode), [`ConvolverNode`](#convolvernode), [`DelayNode`](#delaynode), [`DynamicsCompressorNode`](#dynamicscompressornode), [`GainNode`](#gainnode), [`IIRFilterNode`](#iirfilternode), [`MediaElementAudioSourceNode`](#mediaelementaudiosourcenode), [`PannerNode`](#pannernode), [`ScriptProcessorNode`](#scriptprocessornode), [`StereoPannerNode`](#stereopannernode), [`WaveShaperNode`](#waveshapernode)

---- nodes ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audionode-constructor) | method |  |
| [`context`](#audionode-context) | method |  |
| [`channelCount`](#audionode-channelcount) | method |  |
| [`channelCount`](#audionode-channelcount) | method |  |
| [`channelCountMode`](#audionode-channelcountmode) | method |  |
| [`channelCountMode`](#audionode-channelcountmode) | method |  |
| [`channelInterpretation`](#audionode-channelinterpretation) | method |  |
| [`channelInterpretation`](#audionode-channelinterpretation) | method |  |
| [`connect`](#audionode-connect) | method |  |
| [`disconnect`](#audionode-disconnect) | method |  |

<a id="audionode-constructor"></a>

#### `AudioNode.constructor`

`method` | [src/shims/web_audio.js:72](../../src/shims/web_audio.js#L72)

```javascript
constructor(k, ctx, kind, n, x, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `ctx` |  |  |  |
| `kind` |  |  |  |
| `n` |  |  |  |
| `x` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`C`](#c), [`bad`](#bad)

<a id="audionode-context"></a>

#### `AudioNode.context`

`method` | [src/shims/web_audio.js:84](../../src/shims/web_audio.js#L84)

```javascript
get context() { return S(this).ctx; } get numberOfInputs() { return S(this).ni; } get numberOfOutputs() { return S(this).no; }
```

**Returns:** `get`

<a id="audionode-channelcount"></a>

#### `AudioNode.channelCount`

`method` | [src/shims/web_audio.js:85](../../src/shims/web_audio.js#L85)

```javascript
get channelCount() { return S(this).count; }
```

**Returns:** `get`

*Called by:* [`AudioNode.channelCount`](#audionode-channelcount)

<a id="audionode-channelcount"></a>

#### `AudioNode.channelCount`

`method` | [src/shims/web_audio.js:86](../../src/shims/web_audio.js#L86)

```javascript
set channelCount(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioNode.channelCount`](#audionode-channelcount), [`C`](#c), [`bad`](#bad)

<a id="audionode-channelcountmode"></a>

#### `AudioNode.channelCountMode`

`method` | [src/shims/web_audio.js:92](../../src/shims/web_audio.js#L92)

```javascript
get channelCountMode() { return MODES[S(this).mode]; }
```

**Returns:** `get`

*Called by:* [`AudioNode.channelCountMode`](#audionode-channelcountmode)

<a id="audionode-channelcountmode"></a>

#### `AudioNode.channelCountMode`

`method` | [src/shims/web_audio.js:93](../../src/shims/web_audio.js#L93)

```javascript
set channelCountMode(v)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioNode.channelCountMode`](#audionode-channelcountmode), [`C`](#c), [`bad`](#bad)

<a id="audionode-channelinterpretation"></a>

#### `AudioNode.channelInterpretation`

`method` | [src/shims/web_audio.js:99](../../src/shims/web_audio.js#L99)

```javascript
get channelInterpretation() { return S(this).discrete ? 'discrete' : 'speakers'; }
```

**Returns:** `get`

*Called by:* [`AudioNode.channelInterpretation`](#audionode-channelinterpretation)

<a id="audionode-channelinterpretation"></a>

#### `AudioNode.channelInterpretation`

`method` | [src/shims/web_audio.js:100](../../src/shims/web_audio.js#L100)

```javascript
set channelInterpretation(v) { const s = S(this); if (v !== 'discrete' && v !== 'speakers') return; if (s.kind === KIND.SPLITTER) { if (v !== 'discrete') bad('InvalidStateError', 'Cannot change the channel interpretation of this node'); return; } s.discrete = v === 'discrete'; C(s.c, O.SET, s.id, P.DISCRETE, s.discrete ? 1 : 0); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioNode.channelInterpretation`](#audionode-channelinterpretation), [`C`](#c), [`bad`](#bad)

<a id="audionode-connect"></a>

#### `AudioNode.connect`

`method` | [src/shims/web_audio.js:101](../../src/shims/web_audio.js#L101)

```javascript
connect(to, out, inn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` |  |  |  |
| `out` |  |  |  |
| `inn` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad)

<a id="audionode-disconnect"></a>

#### `AudioNode.disconnect`

`method` | [src/shims/web_audio.js:110](../../src/shims/web_audio.js#L110)

```javascript
disconnect(to, out, inn)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` |  |  |  |
| `out` |  |  |  |
| `inn` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad)

---

<a id="audiodestinationnode"></a>

### `AudioDestinationNode`

`class` | [src/shims/web_audio.js:121](../../src/shims/web_audio.js#L121)

```javascript
class AudioDestinationNode extends AudioNode { constructor(k, ctx, n) { super(k, ctx, 0, n); } get maxChannelCount() { const c = S(this).c; return c.offline ? c.ch : 2; } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="audioscheduledsourcenode"></a>

### `AudioScheduledSourceNode`

`class` | [src/shims/web_audio.js:124](../../src/shims/web_audio.js#L124)

```javascript
class AudioScheduledSourceNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

Subclasses: [`AudioBufferSourceNode`](#audiobuffersourcenode), [`ConstantSourceNode`](#constantsourcenode), [`OscillatorNode`](#oscillatornode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`start`](#audioscheduledsourcenode-start) | method |  |
| [`stop`](#audioscheduledsourcenode-stop) | method |  |

<a id="audioscheduledsourcenode-start"></a>

#### `AudioScheduledSourceNode.start`

`method` | [src/shims/web_audio.js:125](../../src/shims/web_audio.js#L125)

```javascript
start(when) { begin(this, when === undefined ? 0 : time(when, 'when'), 0, -1); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `when` |  |  |  |

*Calls:* [`begin`](#begin), [`time`](#time)

*Called by:* [`AudioBufferSourceNode.start`](#audiobuffersourcenode-start)

<a id="audioscheduledsourcenode-stop"></a>

#### `AudioScheduledSourceNode.stop`

`method` | [src/shims/web_audio.js:126](../../src/shims/web_audio.js#L126)

```javascript
stop(when) { const s = S(this); when = when === undefined ? 0 : time(when, 'when'); if (!s.on) bad('InvalidStateError', 'Start has not been called on this node'); C(s.c, O.STOP, s.id, when); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `when` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad), [`time`](#time)

---

<a id="and"></a>

### `and`

`class` | [src/shims/web_audio.js:134](../../src/shims/web_audio.js#L134)

```javascript
/* Defines the parameters of a node class and applies the options of its constructor. */
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`params`](#and-params) | method | Defines the parameters of a node class and applies the options of its constructor. |

<a id="and-params"></a>

#### `and.params`

`method` | [src/shims/web_audio.js:135](../../src/shims/web_audio.js#L135)

```javascript
function params(C1, list) { for (const [name] of list) K.mix(C1.prototype, { get [name]() { return S(this).params[name]; } }); C1.__p = list; }
```

Defines the parameters of a node class and applies the options of its constructor.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `C1` |  |  |  |
| `list` |  |  |  |

---

<a id="gainnode"></a>

### `GainNode`

`class` | [src/shims/web_audio.js:145](../../src/shims/web_audio.js#L145)

```javascript
class GainNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.GAIN, 0, 0, o); setup(this, G.gain, o); } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="constantsourcenode"></a>

### `ConstantSourceNode`

`class` | [src/shims/web_audio.js:147](../../src/shims/web_audio.js#L147)

```javascript
class ConstantSourceNode extends AudioScheduledSourceNode { constructor(ctx, o) { super(KEY, ctx, KIND.CONST, 0, 0, o); setup(this, G.con, o); } }
```

Bases: [`AudioScheduledSourceNode`](#audioscheduledsourcenode)

---

<a id="stereopannernode"></a>

### `StereoPannerNode`

`class` | [src/shims/web_audio.js:149](../../src/shims/web_audio.js#L149)

```javascript
class StereoPannerNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.PAN, 0, 0, o); setup(this, G.pan, o); } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="delaynode"></a>

### `DelayNode`

`class` | [src/shims/web_audio.js:151](../../src/shims/web_audio.js#L151)

```javascript
class DelayNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#delaynode-constructor) | method |  |

<a id="delaynode-constructor"></a>

#### `DelayNode.constructor`

`method` | [src/shims/web_audio.js:152](../../src/shims/web_audio.js#L152)

```javascript
constructor(ctx, o) { const m = o && o.maxDelayTime !== undefined ? num(o.maxDelayTime) : 1; if (m <= 0 || m >= 180) bad('NotSupportedError', '"maxDelayTime" is not in the range (0, 180)'); super(KEY, ctx, KIND.DELAY, 0, m, o); setup(this, [['delayTime', 0, 0, m]], o); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad), [`num`](#num), [`setup`](#setup)

---

<a id="periodicwave"></a>

### `PeriodicWave`

`class` | [src/shims/web_audio.js:156](../../src/shims/web_audio.js#L156)

```javascript
class PeriodicWave
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#periodicwave-constructor) | method |  |

<a id="periodicwave-constructor"></a>

#### `PeriodicWave.constructor`

`method` | [src/shims/web_audio.js:157](../../src/shims/web_audio.js#L157)

```javascript
constructor(ctx, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad), [`num`](#num)

---

<a id="oscillatornode"></a>

### `OscillatorNode`

`class` | [src/shims/web_audio.js:166](../../src/shims/web_audio.js#L166)

```javascript
class OscillatorNode extends AudioScheduledSourceNode
```

Bases: [`AudioScheduledSourceNode`](#audioscheduledsourcenode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#oscillatornode-constructor) | method |  |
| [`type`](#oscillatornode-type) | method |  |
| [`type`](#oscillatornode-type) | method |  |
| [`setPeriodicWave`](#oscillatornode-setperiodicwave) | method |  |

<a id="oscillatornode-constructor"></a>

#### `OscillatorNode.constructor`

`method` | [src/shims/web_audio.js:167](../../src/shims/web_audio.js#L167)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.OSC, 0, 0, o); setup(this, G.osc, o); S(this).type = 'sine'; if (o && o.periodicWave) this.setPeriodicWave(o.periodicWave); else if (o && o.type !== undefined) { if (o.type === 'custom') bad('InvalidStateError', 'A custom oscillator needs a periodicWave'); this.type = o.type; } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`OscillatorNode.setPeriodicWave`](#oscillatornode-setperiodicwave), [`bad`](#bad), [`setup`](#setup)

<a id="oscillatornode-type"></a>

#### `OscillatorNode.type`

`method` | [src/shims/web_audio.js:168](../../src/shims/web_audio.js#L168)

```javascript
get type() { return S(this).type; }
```

**Returns:** `get`

<a id="oscillatornode-type"></a>

#### `OscillatorNode.type`

`method` | [src/shims/web_audio.js:169](../../src/shims/web_audio.js#L169)

```javascript
set type(v) { const s = S(this), i = OSC.indexOf(v); if (i < 0) return; if (i === 4) { if (s.type !== 'custom') bad('InvalidStateError', 'Cannot set the type to custom'); return; } s.type = v; C(s.c, O.SET, s.id, P.TYPE, i); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`C`](#c), [`bad`](#bad)

<a id="oscillatornode-setperiodicwave"></a>

#### `OscillatorNode.setPeriodicWave`

`method` | [src/shims/web_audio.js:170](../../src/shims/web_audio.js#L170)

```javascript
setPeriodicWave(w) { const s = S(this), q = S(w); C(s.c, O.SET, s.id, P.NORM, q.raw ? 0 : 1); if (s.c.slot >= 0 && N.data(s.c.slot, s.id, [q.re, q.im], s.c.rate) !== 0) bad('NotSupportedError', 'The wave is too large'); s.type = 'custom'; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad)

*Called by:* [`OscillatorNode.constructor`](#oscillatornode-constructor)

---

<a id="audiobuffersourcenode"></a>

### `AudioBufferSourceNode`

`class` | [src/shims/web_audio.js:173](../../src/shims/web_audio.js#L173)

```javascript
class AudioBufferSourceNode extends AudioScheduledSourceNode
```

Bases: [`AudioScheduledSourceNode`](#audioscheduledsourcenode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audiobuffersourcenode-constructor) | method |  |
| [`buffer`](#audiobuffersourcenode-buffer) | method |  |
| [`buffer`](#audiobuffersourcenode-buffer) | method |  |
| [`start`](#audiobuffersourcenode-start) | method |  |

<a id="audiobuffersourcenode-constructor"></a>

#### `AudioBufferSourceNode.constructor`

`method` | [src/shims/web_audio.js:174](../../src/shims/web_audio.js#L174)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.BUFFER, 0, 0, o); setup(this, G.src, o); Object.assign(S(this), { buf: null, loop: false, loopStart: 0, loopEnd: 0 }); if (o) for (const k of ['buffer', 'loop', 'loopStart', 'loopEnd']) if (o[k] !== undefined) this[k] = o[k]; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`setup`](#setup)

<a id="audiobuffersourcenode-buffer"></a>

#### `AudioBufferSourceNode.buffer`

`method` | [src/shims/web_audio.js:175](../../src/shims/web_audio.js#L175)

```javascript
get buffer() { return S(this).buf; }
```

**Returns:** `get`

*Called by:* [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer), [`ConvolverNode.buffer`](#convolvernode-buffer), [`ConvolverNode.normalize`](#convolvernode-normalize)

<a id="audiobuffersourcenode-buffer"></a>

#### `AudioBufferSourceNode.buffer`

`method` | [src/shims/web_audio.js:176](../../src/shims/web_audio.js#L176)

```javascript
set buffer(b) { const s = S(this); if (b === null || b === undefined) { s.buf = null; if (s.c.slot >= 0) N.data(s.c.slot, s.id, [], s.c.rate); return; } if (!(b instanceof AudioBuffer)) throw new TypeError('AudioBufferSourceNode.buffer setter: Value being assigned does not implement interface AudioBuffer.'); if (s.had) bad('InvalidStateError', 'Cannot set the buffer attribute more than once'); s.had = true; s.buf = b; if (s.on && s.c.slot >= 0) load(s, b); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer), [`bad`](#bad), [`load`](#load)

<a id="audiobuffersourcenode-start"></a>

#### `AudioBufferSourceNode.start`

`method` | [src/shims/web_audio.js:177](../../src/shims/web_audio.js#L177)

```javascript
start(when, offset, dur) { begin(this, when === undefined ? 0 : time(when, 'when'), offset === undefined ? 0 : time(offset, 'offset'), dur === undefined ? -1 : time(dur, 'duration')); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `when` |  |  |  |
| `offset` |  |  |  |
| `dur` |  |  |  |

*Calls:* [`AudioScheduledSourceNode.start`](#audioscheduledsourcenode-start), [`begin`](#begin), [`time`](#time)

---

<a id="mediaelementaudiosourcenode"></a>

### `MediaElementAudioSourceNode`

`class` | [src/shims/web_audio.js:181](../../src/shims/web_audio.js#L181)

```javascript
class MediaElementAudioSourceNode extends AudioNode { constructor(ctx, o) { if (!(o && o.mediaElement instanceof g.HTMLMediaElement)) throw new TypeError('MediaElementAudioSourceNode constructor: Argument 2 needs a mediaElement.'); super(KEY, ctx, KIND.GAIN); S(this).el = o.mediaElement; S(this).ni = 0; } get mediaElement() { return S(this).el; } }
```

Bases: [`AudioNode`](#audionode)

The element keeps playing through its own path; its samples never reach the page.

---

<a id="biquadfilternode"></a>

### `BiquadFilterNode`

`class` | [src/shims/web_audio.js:185](../../src/shims/web_audio.js#L185)

```javascript
class BiquadFilterNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#biquadfilternode-constructor) | method |  |
| [`type`](#biquadfilternode-type) | method |  |
| [`getFrequencyResponse`](#biquadfilternode-getfrequencyresponse) | method |  |

<a id="biquadfilternode-constructor"></a>

#### `BiquadFilterNode.constructor`

`method` | [src/shims/web_audio.js:186](../../src/shims/web_audio.js#L186)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.BIQUAD, 0, 0, o); setup(this, G.bq, o); S(this).type = 'lowpass'; if (o && o.type !== undefined) this.type = o.type; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`setup`](#setup)

<a id="biquadfilternode-type"></a>

#### `BiquadFilterNode.type`

`method` | [src/shims/web_audio.js:187](../../src/shims/web_audio.js#L187)

```javascript
get type() { return S(this).type; } set type(v) { const s = S(this), i = FILTERS.indexOf(v); if (i < 0) return; s.type = v; C(s.c, O.SET, s.id, P.TYPE, i); }
```

**Returns:** `get`

*Calls:* [`C`](#c)

<a id="biquadfilternode-getfrequencyresponse"></a>

#### `BiquadFilterNode.getFrequencyResponse`

`method` | [src/shims/web_audio.js:188](../../src/shims/web_audio.js#L188)

```javascript
getFrequencyResponse(hz, mag, ph) { response(this, hz, mag, ph); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hz` |  |  |  |
| `mag` |  |  |  |
| `ph` |  |  |  |

*Calls:* [`response`](#response)

*Called by:* [`IIRFilterNode.getFrequencyResponse`](#iirfilternode-getfrequencyresponse)

---

<a id="iirfilternode"></a>

### `IIRFilterNode`

`class` | [src/shims/web_audio.js:191](../../src/shims/web_audio.js#L191)

```javascript
class IIRFilterNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#iirfilternode-constructor) | method |  |
| [`getFrequencyResponse`](#iirfilternode-getfrequencyresponse) | method |  |

<a id="iirfilternode-constructor"></a>

#### `IIRFilterNode.constructor`

`method` | [src/shims/web_audio.js:192](../../src/shims/web_audio.js#L192)

```javascript
constructor(ctx, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad), [`num`](#num)

<a id="iirfilternode-getfrequencyresponse"></a>

#### `IIRFilterNode.getFrequencyResponse`

`method` | [src/shims/web_audio.js:198](../../src/shims/web_audio.js#L198)

```javascript
getFrequencyResponse(hz, mag, ph) { response(this, hz, mag, ph); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hz` |  |  |  |
| `mag` |  |  |  |
| `ph` |  |  |  |

*Calls:* [`BiquadFilterNode.getFrequencyResponse`](#biquadfilternode-getfrequencyresponse), [`response`](#response)

---

<a id="dynamicscompressornode"></a>

### `DynamicsCompressorNode`

`class` | [src/shims/web_audio.js:201](../../src/shims/web_audio.js#L201)

```javascript
class DynamicsCompressorNode extends AudioNode { constructor(ctx, o) { super(KEY, ctx, KIND.COMPRESSOR, 0, 0, o); setup(this, G.cmp, o); } get reduction() { const s = S(this); return Math.fround(s.c.slot < 0 ? 0 : C(s.c, O.REDUCTION, s.id)); } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="waveshapernode"></a>

### `WaveShaperNode`

`class` | [src/shims/web_audio.js:203](../../src/shims/web_audio.js#L203)

```javascript
class WaveShaperNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#waveshapernode-constructor) | method |  |
| [`curve`](#waveshapernode-curve) | method |  |
| [`curve`](#waveshapernode-curve) | method |  |
| [`oversample`](#waveshapernode-oversample) | method |  |

<a id="waveshapernode-constructor"></a>

#### `WaveShaperNode.constructor`

`method` | [src/shims/web_audio.js:204](../../src/shims/web_audio.js#L204)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.SHAPER, 0, 0, o); Object.assign(S(this), { curve: null, over: 'none' }); if (o && o.curve !== undefined) this.curve = o.curve; if (o && o.oversample !== undefined) this.oversample = o.oversample; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor)

<a id="waveshapernode-curve"></a>

#### `WaveShaperNode.curve`

`method` | [src/shims/web_audio.js:205](../../src/shims/web_audio.js#L205)

```javascript
get curve() { return S(this).curve; }
```

**Returns:** `get`

*Called by:* [`WaveShaperNode.curve`](#waveshapernode-curve)

<a id="waveshapernode-curve"></a>

#### `WaveShaperNode.curve`

`method` | [src/shims/web_audio.js:206](../../src/shims/web_audio.js#L206)

```javascript
set curve(v) { const s = S(this); v = v === null || v === undefined ? null : Float32Array.from(v); if (v && v.length < 2) bad('InvalidStateError', 'The curve must have at least 2 values'); s.curve = v; if (s.c.slot >= 0) N.data(s.c.slot, s.id, v ? [v] : [], s.c.rate); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |

**Returns:** `set`

*Calls:* [`WaveShaperNode.curve`](#waveshapernode-curve), [`bad`](#bad)

<a id="waveshapernode-oversample"></a>

#### `WaveShaperNode.oversample`

`method` | [src/shims/web_audio.js:207](../../src/shims/web_audio.js#L207)

```javascript
get oversample() { return S(this).over; } set oversample(v) { if (v === 'none' || v === '2x' || v === '4x') S(this).over = v; }
```

**Returns:** `get`

---

<a id="convolvernode"></a>

### `ConvolverNode`

`class` | [src/shims/web_audio.js:210](../../src/shims/web_audio.js#L210)

```javascript
class ConvolverNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#convolvernode-constructor) | method |  |
| [`normalize`](#convolvernode-normalize) | method |  |
| [`buffer`](#convolvernode-buffer) | method |  |

<a id="convolvernode-constructor"></a>

#### `ConvolverNode.constructor`

`method` | [src/shims/web_audio.js:211](../../src/shims/web_audio.js#L211)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.CONVOLVER, 0, 0, o); Object.assign(S(this), { buf: null, norm: !(o && o.disableNormalization) }); if (o && o.buffer) this.buffer = o.buffer; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor)

<a id="convolvernode-normalize"></a>

#### `ConvolverNode.normalize`

`method` | [src/shims/web_audio.js:212](../../src/shims/web_audio.js#L212)

```javascript
get normalize() { return S(this).norm; } set normalize(v) { S(this).norm = !!v; } get buffer() { return S(this).buf; }
```

**Returns:** `get`

*Calls:* [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer)

*Called by:* [`cc_parse`](src.css_color.c.md#cc_parse)

<a id="convolvernode-buffer"></a>

#### `ConvolverNode.buffer`

`method` | [src/shims/web_audio.js:213](../../src/shims/web_audio.js#L213)

```javascript
set buffer(b)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` |  |  |  |

**Returns:** `set`

*Calls:* [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer), [`C`](#c), [`bad`](#bad)

---

<a id="channelsplitternode"></a>

### `ChannelSplitterNode`

`class` | [src/shims/web_audio.js:220](../../src/shims/web_audio.js#L220)

```javascript
class ChannelSplitterNode extends AudioNode { constructor(ctx, o) { const n = o && o.numberOfOutputs !== undefined ? o.numberOfOutputs >>> 0 : 6; if (n < 1 || n > 32) bad('IndexSizeError', `${n} is not a valid number of outputs`); super(KEY, ctx, KIND.SPLITTER, n, 0, o); } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="channelmergernode"></a>

### `ChannelMergerNode`

`class` | [src/shims/web_audio.js:222](../../src/shims/web_audio.js#L222)

```javascript
class ChannelMergerNode extends AudioNode { constructor(ctx, o) { const n = o && o.numberOfInputs !== undefined ? o.numberOfInputs >>> 0 : 6; if (n < 1 || n > 32) bad('IndexSizeError', `${n} is not a valid number of inputs`); super(KEY, ctx, KIND.MERGER, n, 0, o); } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="analysernode"></a>

### `AnalyserNode`

`class` | [src/shims/web_audio.js:224](../../src/shims/web_audio.js#L224)

```javascript
class AnalyserNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#analysernode-constructor) | method |  |
| [`frequencyBinCount`](#analysernode-frequencybincount) | method |  |
| [`getFloatFrequencyData`](#analysernode-getfloatfrequencydata) | method | read(what, a, T) { const s = S(this); if (!(a instanceof T)) throw new TypeError(`Argument 1 does not implement interface ${T.name}.`); if (s.c.slot >= 0)... |
| [`getFloatTimeDomainData`](#analysernode-getfloattimedomaindata) | method |  |

<a id="analysernode-constructor"></a>

#### `AnalyserNode.constructor`

`method` | [src/shims/web_audio.js:225](../../src/shims/web_audio.js#L225)

```javascript
constructor(ctx, o) { super(KEY, ctx, KIND.ANALYSER, 0, 0, o); Object.assign(S(this), { fftSize: 2048, minDecibels: -100, maxDecibels: -30, smoothingTimeConstant: 0.8 }); if (o) { if (o.minDecibels !== undefined && o.maxDecibels !== undefined && !(o.minDecibels < o.maxDecibels)) bad('IndexSizeError', 'minDecibels must be less than maxDecibels'); for (const k of ['fftSize', 'maxDecibels', 'minDecibels', 'smoothingTimeConstant']) if (o[k] !== undefined) this[k] = o[k]; } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad)

<a id="analysernode-frequencybincount"></a>

#### `AnalyserNode.frequencyBinCount`

`method` | [src/shims/web_audio.js:226](../../src/shims/web_audio.js#L226)

```javascript
get frequencyBinCount() { return S(this).fftSize / 2; }
```

**Returns:** `get`

<a id="analysernode-getfloatfrequencydata"></a>

#### `AnalyserNode.getFloatFrequencyData`

`method` | [src/shims/web_audio.js:228](../../src/shims/web_audio.js#L228)

```javascript
getFloatFrequencyData(a) { this.#read(0, a, Float32Array); } getByteFrequencyData(a) { this.#read(1, a, Uint8Array); }
```

read(what, a, T) { const s = S(this); if (!(a instanceof T)) throw new TypeError(`Argument 1 does not implement interface ${T.name}.`); if (s.c.slot >= 0) N.analyse(s.c.slot, s.id, what, a); }

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read)

<a id="analysernode-getfloattimedomaindata"></a>

#### `AnalyserNode.getFloatTimeDomainData`

`method` | [src/shims/web_audio.js:229](../../src/shims/web_audio.js#L229)

```javascript
getFloatTimeDomainData(a) { this.#read(2, a, Float32Array); } getByteTimeDomainData(a) { this.#read(3, a, Uint8Array); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`read`](src.shims.dom_more.js.md#read)

---

<a id="pannernode"></a>

### `PannerNode`

`class` | [src/shims/web_audio.js:239](../../src/shims/web_audio.js#L239)

```javascript
class PannerNode extends AudioNode
```

Bases: [`AudioNode`](#audionode)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#pannernode-constructor) | method |  |
| [`panningModel`](#pannernode-panningmodel) | method |  |
| [`distanceModel`](#pannernode-distancemodel) | method |  |
| [`setPosition`](#pannernode-setposition) | method |  |
| [`setOrientation`](#pannernode-setorientation) | method |  |

<a id="pannernode-constructor"></a>

#### `PannerNode.constructor`

`method` | [src/shims/web_audio.js:240](../../src/shims/web_audio.js#L240)

```javascript
constructor(ctx, o)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`setup`](#setup)

<a id="pannernode-panningmodel"></a>

#### `PannerNode.panningModel`

`method` | [src/shims/web_audio.js:244](../../src/shims/web_audio.js#L244)

```javascript
get panningModel() { return S(this).model; } set panningModel(v) { if (v === 'equalpower' || v === 'HRTF') S(this).model = v; }
```

**Returns:** `get`

<a id="pannernode-distancemodel"></a>

#### `PannerNode.distanceModel`

`method` | [src/shims/web_audio.js:245](../../src/shims/web_audio.js#L245)

```javascript
get distanceModel() { return S(this).dist; } set distanceModel(v) { const s = S(this), i = MODELS.indexOf(v); if (i < 0) return; s.dist = v; C(s.c, O.SET, s.id, P.MODEL, i); }
```

**Returns:** `get`

*Calls:* [`C`](#c)

<a id="pannernode-setposition"></a>

#### `PannerNode.setPosition`

`method` | [src/shims/web_audio.js:246](../../src/shims/web_audio.js#L246)

```javascript
setPosition(x, y, z) { this.positionX.value = x; this.positionY.value = y; this.positionZ.value = z; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |
| `z` |  |  |  |

*Called by:* [`AudioListener.setPosition`](#audiolistener-setposition)

<a id="pannernode-setorientation"></a>

#### `PannerNode.setOrientation`

`method` | [src/shims/web_audio.js:247](../../src/shims/web_audio.js#L247)

```javascript
setOrientation(x, y, z) { this.orientationX.value = x; this.orientationY.value = y; this.orientationZ.value = z; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |
| `z` |  |  |  |

*Called by:* [`AudioListener.setOrientation`](#audiolistener-setorientation)

---

<a id="audiolistener"></a>

### `AudioListener`

`class` | [src/shims/web_audio.js:251](../../src/shims/web_audio.js#L251)

```javascript
class AudioListener
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audiolistener-constructor) | method |  |
| [`setPosition`](#audiolistener-setposition) | method |  |
| [`setOrientation`](#audiolistener-setorientation) | method |  |

<a id="audiolistener-constructor"></a>

#### `AudioListener.constructor`

`method` | [src/shims/web_audio.js:252](../../src/shims/web_audio.js#L252)

```javascript
constructor(k, ctx) { K.guard(k); V.set(this, { c: S(ctx), id: 1, params: {} }); LIS.forEach(([n, d], i) => { S(this).params[n] = param(this, i, d, -FMAX, FMAX); }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `ctx` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`param`](#param)

<a id="audiolistener-setposition"></a>

#### `AudioListener.setPosition`

`method` | [src/shims/web_audio.js:253](../../src/shims/web_audio.js#L253)

```javascript
setPosition(x, y, z) { this.positionX.value = x; this.positionY.value = y; this.positionZ.value = z; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` |  |  |  |
| `y` |  |  |  |
| `z` |  |  |  |

*Calls:* [`PannerNode.setPosition`](#pannernode-setposition)

<a id="audiolistener-setorientation"></a>

#### `AudioListener.setOrientation`

`method` | [src/shims/web_audio.js:254](../../src/shims/web_audio.js#L254)

```javascript
setOrientation(...a) { ['forwardX', 'forwardY', 'forwardZ', 'upX', 'upY', 'upZ'].forEach((n, i) => { this[n].value = a[i]; }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` |  |  |  |

*Calls:* [`PannerNode.setOrientation`](#pannernode-setorientation)

---

<a id="audioprocessingevent"></a>

### `AudioProcessingEvent`

`class` | [src/shims/web_audio.js:259](../../src/shims/web_audio.js#L259)

```javascript
class AudioProcessingEvent extends g.Event { constructor(t, o) { super(t, o); V.set(this, o); } get playbackTime() { return S(this).playbackTime; } get inputBuffer() { return S(this).inputBuffer; } get outputBuffer() { return S(this).outputBuffer; } }
```

Bases: `g.Event`, `g`

---

<a id="scriptprocessornode"></a>

### `ScriptProcessorNode`

`class` | [src/shims/web_audio.js:261](../../src/shims/web_audio.js#L261)

```javascript
class ScriptProcessorNode extends AudioNode { constructor(k, ctx, n, i, o) { super(k, ctx, KIND.SCRIPT, n); const s = S(this); s.n = n; s.i = i; s.o = o; s.count = i || 1; if (s.id > 0) s.c.scripts.set(s.id, this); } get bufferSize() { return S(this).n; } }
```

Bases: [`AudioNode`](#audionode)

---

<a id="baseaudiocontext"></a>

### `BaseAudioContext`

`class` | [src/shims/web_audio.js:277](../../src/shims/web_audio.js#L277)

```javascript
class BaseAudioContext extends g.EventTarget
```

Bases: [`g.EventTarget`](src.js_event_target.c.md#eventtarget), `g`

Subclasses: [`AudioContext`](#audiocontext), [`OfflineAudioContext`](#offlineaudiocontext)

---- contexts ----

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#baseaudiocontext-constructor) | method |  |
| [`destination`](#baseaudiocontext-destination) | method |  |
| [`currentTime`](#baseaudiocontext-currenttime) | method |  |
| [`createBuffer`](#baseaudiocontext-createbuffer) | method |  |
| [`createBufferSource`](#baseaudiocontext-createbuffersource) | method |  |
| [`createGain`](#baseaudiocontext-creategain) | method |  |
| [`createBiquadFilter`](#baseaudiocontext-createbiquadfilter) | method |  |
| [`createWaveShaper`](#baseaudiocontext-createwaveshaper) | method |  |
| [`createChannelSplitter`](#baseaudiocontext-createchannelsplitter) | method |  |
| [`createPeriodicWave`](#baseaudiocontext-createperiodicwave) | method |  |
| [`createScriptProcessor`](#baseaudiocontext-createscriptprocessor) | method |  |
| [`decodeAudioData`](#baseaudiocontext-decodeaudiodata) | method |  |

<a id="baseaudiocontext-constructor"></a>

#### `BaseAudioContext.constructor`

`method` | [src/shims/web_audio.js:278](../../src/shims/web_audio.js#L278)

```javascript
constructor(k, rate, ch, offline)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `k` |  |  |  |
| `rate` |  |  |  |
| `ch` |  |  |  |
| `offline` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`AudioDestinationNode`](#audiodestinationnode), [`AudioListener`](#audiolistener), [`bad`](#bad)

<a id="baseaudiocontext-destination"></a>

#### `BaseAudioContext.destination`

`method` | [src/shims/web_audio.js:284](../../src/shims/web_audio.js#L284)

```javascript
get destination() { return S(this).dest; } get sampleRate() { return S(this).rate; } get listener() { return S(this).ear; } get state() { return S(this).state; }
```

**Returns:** `get`

*Calls:* [`state`](include.browser.h.md#state), [`AudioBuffer.sampleRate`](#audiobuffer-samplerate)

<a id="baseaudiocontext-currenttime"></a>

#### `BaseAudioContext.currentTime`

`method` | [src/shims/web_audio.js:285](../../src/shims/web_audio.js#L285)

```javascript
get currentTime() { const c = S(this); return c.slot < 0 ? c.end : C(c, O.TIME); }
```

**Returns:** `get`

*Calls:* [`C`](#c)

<a id="baseaudiocontext-createbuffer"></a>

#### `BaseAudioContext.createBuffer`

`method` | [src/shims/web_audio.js:286](../../src/shims/web_audio.js#L286)

```javascript
createBuffer(ch, n, rate) { return new AudioBuffer({ numberOfChannels: ch >>> 0, length: n, sampleRate: rate }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ch` |  |  |  |
| `n` |  |  |  |
| `rate` |  |  |  |

*Calls:* [`AudioBuffer`](#audiobuffer)

<a id="baseaudiocontext-createbuffersource"></a>

#### `BaseAudioContext.createBufferSource`

`method` | [src/shims/web_audio.js:287](../../src/shims/web_audio.js#L287)

```javascript
createBufferSource() { return new AudioBufferSourceNode(this); } createConstantSource() { return new ConstantSourceNode(this); } createOscillator() { return new OscillatorNode(this); }
```

*Calls:* [`AudioBufferSourceNode`](#audiobuffersourcenode), [`ConstantSourceNode`](#constantsourcenode), [`OscillatorNode`](#oscillatornode)

<a id="baseaudiocontext-creategain"></a>

#### `BaseAudioContext.createGain`

`method` | [src/shims/web_audio.js:288](../../src/shims/web_audio.js#L288)

```javascript
createGain() { return new GainNode(this); } createDelay(m) { return new DelayNode(this, m === undefined ? undefined : { maxDelayTime: m }); } createStereoPanner() { return new StereoPannerNode(this); } createPanner() { return new PannerNode(this); }
```

*Calls:* [`DelayNode`](#delaynode), [`GainNode`](#gainnode), [`PannerNode`](#pannernode), [`StereoPannerNode`](#stereopannernode)

<a id="baseaudiocontext-createbiquadfilter"></a>

#### `BaseAudioContext.createBiquadFilter`

`method` | [src/shims/web_audio.js:289](../../src/shims/web_audio.js#L289)

```javascript
createBiquadFilter() { return new BiquadFilterNode(this); } createIIRFilter(feedforward, feedback) { return new IIRFilterNode(this, { feedforward, feedback }); } createDynamicsCompressor() { return new DynamicsCompressorNode(this); }
```

*Calls:* [`BiquadFilterNode`](#biquadfilternode), [`DynamicsCompressorNode`](#dynamicscompressornode), [`IIRFilterNode`](#iirfilternode)

<a id="baseaudiocontext-createwaveshaper"></a>

#### `BaseAudioContext.createWaveShaper`

`method` | [src/shims/web_audio.js:290](../../src/shims/web_audio.js#L290)

```javascript
createWaveShaper() { return new WaveShaperNode(this); } createConvolver() { return new ConvolverNode(this); } createAnalyser() { return new AnalyserNode(this); }
```

*Calls:* [`AnalyserNode`](#analysernode), [`ConvolverNode`](#convolvernode), [`WaveShaperNode`](#waveshapernode)

<a id="baseaudiocontext-createchannelsplitter"></a>

#### `BaseAudioContext.createChannelSplitter`

`method` | [src/shims/web_audio.js:291](../../src/shims/web_audio.js#L291)

```javascript
createChannelSplitter(n) { return new ChannelSplitterNode(this, { numberOfOutputs: n }); } createChannelMerger(n) { return new ChannelMergerNode(this, { numberOfInputs: n }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |

*Calls:* [`ChannelMergerNode`](#channelmergernode), [`ChannelSplitterNode`](#channelsplitternode)

<a id="baseaudiocontext-createperiodicwave"></a>

#### `BaseAudioContext.createPeriodicWave`

`method` | [src/shims/web_audio.js:292](../../src/shims/web_audio.js#L292)

```javascript
createPeriodicWave(real, imag, o) { if (!real || !imag) throw new TypeError('BaseAudioContext.createPeriodicWave: At least 2 arguments required.'); return new PeriodicWave(this, { real, imag, disableNormalization: !!(o && o.disableNormalization) }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `real` |  |  |  |
| `imag` |  |  |  |
| `o` |  |  |  |

*Calls:* [`PeriodicWave`](#periodicwave)

<a id="baseaudiocontext-createscriptprocessor"></a>

#### `BaseAudioContext.createScriptProcessor`

`method` | [src/shims/web_audio.js:293](../../src/shims/web_audio.js#L293)

```javascript
createScriptProcessor(n, i, o) { n = n === undefined ? 0 : n >>> 0; i = i === undefined ? 2 : i >>> 0; o = o === undefined ? 2 : o >>> 0; if (n === 0) n = 1024; if (n < 256 || n > 16384 || (n & (n - 1)) || (!i && !o) || i > 32 || o > 32) bad('IndexSizeError', 'The buffer size or the number of channels is not valid'); return new ScriptProcessorNode(KEY, this, n, i, o); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `i` |  |  |  |
| `o` |  |  |  |

*Calls:* [`ScriptProcessorNode`](#scriptprocessornode), [`bad`](#bad)

<a id="baseaudiocontext-decodeaudiodata"></a>

#### `BaseAudioContext.decodeAudioData`

`method` | [src/shims/web_audio.js:294](../../src/shims/web_audio.js#L294)

```javascript
decodeAudioData(ab, ok, no)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ab` |  |  |  |
| `ok` |  |  |  |
| `no` |  |  |  |

*Calls:* [`fail`](src.shims.clone.js.md#fail), [`makeBuffer`](#makebuffer)

---

<a id="audiocontext"></a>

### `AudioContext`

`class` | [src/shims/web_audio.js:326](../../src/shims/web_audio.js#L326)

```javascript
class AudioContext extends BaseAudioContext
```

Bases: [`BaseAudioContext`](#baseaudiocontext)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#audiocontext-constructor) | method |  |
| [`baseLatency`](#audiocontext-baselatency) | method |  |
| [`getOutputTimestamp`](#audiocontext-getoutputtimestamp) | method |  |
| [`resume`](#audiocontext-resume) | method |  |
| [`suspend`](#audiocontext-suspend) | method |  |
| [`close`](#audiocontext-close) | method |  |
| [`createMediaElementSource`](#audiocontext-createmediaelementsource) | method |  |

<a id="audiocontext-constructor"></a>

#### `AudioContext.constructor`

`method` | [src/shims/web_audio.js:327](../../src/shims/web_audio.js#L327)

```javascript
constructor(o) { let r = o && o.sampleRate !== undefined ? num(o.sampleRate, 'sampleRate') : 44100; if (r < 8000 || r > 192000) bad('NotSupportedError', `Sample rate ${r} is not in the range [8000, 192000]`); super(KEY, r, 2, false); go(this); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `o` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad), [`go`](#go), [`num`](#num)

<a id="audiocontext-baselatency"></a>

#### `AudioContext.baseLatency`

`method` | [src/shims/web_audio.js:328](../../src/shims/web_audio.js#L328)

```javascript
get baseLatency() { return 0; } get outputLatency() { return S(this).state === 'running' ? 0.025 : 0; }
```

**Returns:** `get`

<a id="audiocontext-getoutputtimestamp"></a>

#### `AudioContext.getOutputTimestamp`

`method` | [src/shims/web_audio.js:329](../../src/shims/web_audio.js#L329)

```javascript
getOutputTimestamp() { return { contextTime: Math.max(0, this.currentTime - LEAD), performanceTime: g.performance.now() }; }
```

<a id="audiocontext-resume"></a>

#### `AudioContext.resume`

`method` | [src/shims/web_audio.js:330](../../src/shims/web_audio.js#L330)

```javascript
resume() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.want = true; if (c.state === 'running') return Promise.resolve(); return new Promise(f => { c.wait.push(f); go(this); }); }
```

*Calls:* [`go`](#go)

*Called by:* [`OfflineAudioContext.resume`](#offlineaudiocontext-resume)

<a id="audiocontext-suspend"></a>

#### `AudioContext.suspend`

`method` `suspend` | [src/shims/web_audio.js:331](../../src/shims/web_audio.js#L331)

```javascript
suspend() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.want = false; waiting.delete(this); N.hush(c.slot); turn(this, 'suspended'); c.ctx = null; return Promise.resolve(); }
```

*Calls:* [`turn`](#turn)

*Called by:* [`OfflineAudioContext.suspend`](#offlineaudiocontext-suspend)

<a id="audiocontext-close"></a>

#### `AudioContext.close`

`method` | [src/shims/web_audio.js:332](../../src/shims/web_audio.js#L332)

```javascript
close() { const c = S(this); if (c.slot < 0) return Promise.reject(K.err('InvalidStateError', 'The AudioContext is closed')); c.end = C(c, O.TIME); waiting.delete(this); release(c); c.ctx = null; turn(this, 'closed'); return Promise.resolve(); }
```

*Calls:* [`C`](#c), [`release`](#release), [`turn`](#turn)

<a id="audiocontext-createmediaelementsource"></a>

#### `AudioContext.createMediaElementSource`

`method` | [src/shims/web_audio.js:333](../../src/shims/web_audio.js#L333)

```javascript
createMediaElementSource(mediaElement) { return new MediaElementAudioSourceNode(this, { mediaElement }); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `mediaElement` |  |  |  |

*Calls:* [`MediaElementAudioSourceNode`](#mediaelementaudiosourcenode)

---

<a id="offlineaudiocompletionevent"></a>

### `OfflineAudioCompletionEvent`

`class` | [src/shims/web_audio.js:336](../../src/shims/web_audio.js#L336)

```javascript
class OfflineAudioCompletionEvent extends g.Event { constructor(t, o) { super(t, o); V.set(this, { b: o.renderedBuffer }); } get renderedBuffer() { return S(this).b; } }
```

Bases: `g.Event`, `g`

---

<a id="offlineaudiocontext"></a>

### `OfflineAudioContext`

`class` | [src/shims/web_audio.js:338](../../src/shims/web_audio.js#L338)

```javascript
class OfflineAudioContext extends BaseAudioContext
```

Bases: [`BaseAudioContext`](#baseaudiocontext)

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#offlineaudiocontext-constructor) | method |  |
| [`length`](#offlineaudiocontext-length) | method |  |
| [`suspend`](#offlineaudiocontext-suspend) | method |  |
| [`resume`](#offlineaudiocontext-resume) | method |  |
| [`startRendering`](#offlineaudiocontext-startrendering) | method |  |

<a id="offlineaudiocontext-constructor"></a>

#### `OfflineAudioContext.constructor`

`method` | [src/shims/web_audio.js:339](../../src/shims/web_audio.js#L339)

```javascript
constructor(ch, n, rate)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ch` |  |  |  |
| `n` |  |  |  |
| `rate` |  |  |  |

*Calls:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`bad`](#bad), [`num`](#num)

<a id="offlineaudiocontext-length"></a>

#### `OfflineAudioContext.length`

`method` | [src/shims/web_audio.js:344](../../src/shims/web_audio.js#L344)

```javascript
get length() { return S(this).n; }
```

**Returns:** `get`

*Called by:* [`AudioBuffer.sampleRate`](#audiobuffer-samplerate)

<a id="offlineaudiocontext-suspend"></a>

#### `OfflineAudioContext.suspend`

`method` `suspend` | [src/shims/web_audio.js:345](../../src/shims/web_audio.js#L345)

```javascript
suspend(t) { const c = S(this), q = Math.floor(time(t, 'suspendTime') * c.rate / 128); if (c.slot < 0 || q * 128 < C(c, O.TIME) * c.rate || q * 128 >= c.n || c.holds.has(q)) return Promise.reject(K.err('InvalidStateError', 'Cannot suspend at this time')); return new Promise(f => c.holds.set(q, f)); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` |  |  |  |

*Calls:* [`AudioContext.suspend`](#audiocontext-suspend), [`C`](#c), [`time`](#time)

<a id="offlineaudiocontext-resume"></a>

#### `OfflineAudioContext.resume`

`method` | [src/shims/web_audio.js:346](../../src/shims/web_audio.js#L346)

```javascript
resume() { const c = S(this); if (!c.next || c.state !== 'suspended') return Promise.reject(K.err('InvalidStateError', 'The context is not suspended while rendering')); turn(this, 'running'); later.call(g, c.next, 0); return Promise.resolve(); }
```

*Calls:* [`AudioContext.resume`](#audiocontext-resume), [`turn`](#turn)

<a id="offlineaudiocontext-startrendering"></a>

#### `OfflineAudioContext.startRendering`

`method` | [src/shims/web_audio.js:347](../../src/shims/web_audio.js#L347)

```javascript
startRendering()
```

*Calls:* [`OfflineAudioCompletionEvent`](#offlineaudiocompletionevent), [`ended`](#ended), [`makeBuffer`](#makebuffer), [`release`](#release), [`scripts`](#scripts), [`turn`](#turn)

---

## Functions

<a id="num"></a>

### `num`

`function` `const` | [src/shims/web_audio.js:15](../../src/shims/web_audio.js#L15)

```javascript
const num = (v, what) => { v = +v; if (!isFinite(v)) throw new TypeError(`${what || 'Value'} is not a finite floating-point value.`); return v; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `what` |  |  |  |

*Called by:* [`AudioBuffer.constructor`](#audiobuffer-constructor), [`AudioContext.constructor`](#audiocontext-constructor), [`AudioParam.exponentialRampToValueAtTime`](#audioparam-exponentialramptovalueattime), [`AudioParam.linearRampToValueAtTime`](#audioparam-linearramptovalueattime), [`AudioParam.setTargetAtTime`](#audioparam-settargetattime), [`AudioParam.setValueAtTime`](#audioparam-setvalueattime), [`AudioParam.setValueCurveAtTime`](#audioparam-setvaluecurveattime), [`AudioParam.value`](#audioparam-value), [`DelayNode.constructor`](#delaynode-constructor), [`IIRFilterNode.constructor`](#iirfilternode-constructor), [`OfflineAudioContext.constructor`](#offlineaudiocontext-constructor), [`PeriodicWave.constructor`](#periodicwave-constructor) and 1 more

---

<a id="time"></a>

### `time`

`function` `const` | [src/shims/web_audio.js:16](../../src/shims/web_audio.js#L16)

```javascript
const time = (v, what) => { v = num(v, what); if (v < 0) throw new RangeError(`${what} must be a non-negative number`); return v; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` |  |  |  |
| `what` |  |  |  |

*Calls:* [`num`](#num)

*Called by:* [`AudioBufferSourceNode.start`](#audiobuffersourcenode-start), [`AudioParam.cancelAndHoldAtTime`](#audioparam-cancelandholdattime), [`AudioParam.cancelScheduledValues`](#audioparam-cancelscheduledvalues), [`AudioParam.exponentialRampToValueAtTime`](#audioparam-exponentialramptovalueattime), [`AudioParam.linearRampToValueAtTime`](#audioparam-linearramptovalueattime), [`AudioParam.setTargetAtTime`](#audioparam-settargetattime), [`AudioParam.setValueAtTime`](#audioparam-setvalueattime), [`AudioParam.setValueCurveAtTime`](#audioparam-setvaluecurveattime), [`AudioScheduledSourceNode.start`](#audioscheduledsourcenode-start), [`AudioScheduledSourceNode.stop`](#audioscheduledsourcenode-stop), [`OfflineAudioContext.suspend`](#offlineaudiocontext-suspend)

---

<a id="bad"></a>

### `bad`

`function` `const` | [src/shims/web_audio.js:17](../../src/shims/web_audio.js#L17)

```javascript
const bad = (n, m) => { throw K.err(n, m); };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `n` |  |  |  |
| `m` |  |  |  |

*Called by:* [`build`](src.shims.clone.js.md#build), [`ask`](src.shims.platform.js.md#ask), [`URLPattern.constructor`](src.shims.url_pattern.js.md#urlpattern-constructor), [`compile`](src.shims.url_pattern.js.md#compile), [`AnalyserNode.constructor`](#analysernode-constructor), [`AudioBuffer.constructor`](#audiobuffer-constructor), [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer), [`AudioContext.constructor`](#audiocontext-constructor), [`AudioNode.channelCount`](#audionode-channelcount), [`AudioNode.channelCountMode`](#audionode-channelcountmode), [`AudioNode.channelInterpretation`](#audionode-channelinterpretation), [`AudioNode.connect`](#audionode-connect) and 26 more

---

<a id="c"></a>

### `C`

`function` `const` | [src/shims/web_audio.js:18](../../src/shims/web_audio.js#L18)

```javascript
const C = (c, op, a, b, d, e, f, h) => c.slot < 0 ? -1 : N.call(c.slot, op, a, b, d, e, f, h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |
| `op` |  |  |  |
| `a` |  |  |  |
| `b` |  |  |  |
| `d` |  |  |  |
| `e` |  |  |  |
| `f` |  |  |  |
| `h` |  |  |  |

*Called by:* [`build`](src.shims.clone.js.md#build), [`copy`](src.shims.clone.js.md#copy), [`list`](src.shims.tracks.js.md#list), [`AudioBuffer.copyToChannel`](#audiobuffer-copytochannel), [`AudioContext.close`](#audiocontext-close), [`AudioNode.channelCount`](#audionode-channelcount), [`AudioNode.channelCountMode`](#audionode-channelcountmode), [`AudioNode.channelInterpretation`](#audionode-channelinterpretation), [`AudioNode.connect`](#audionode-connect), [`AudioNode.constructor`](#audionode-constructor), [`AudioNode.disconnect`](#audionode-disconnect), [`AudioParam.automationRate`](#audioparam-automationrate) and 19 more

---

<a id="plane"></a>

### `plane`

`function` | [src/shims/web_audio.js:22](../../src/shims/web_audio.js#L22)

```javascript
function plane(b, i) { const s = S(b); i = i >>> 0; if (i >= s.d.length) bad('IndexSizeError', `Channel number (${i}) out of range`); return s.d[i]; }
```

---- samples ----

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` |  |  |  |
| `i` |  |  |  |

*Called by:* [`AudioBuffer.copyFromChannel`](#audiobuffer-copyfromchannel), [`AudioBuffer.copyToChannel`](#audiobuffer-copytochannel), [`AudioBuffer.getChannelData`](#audiobuffer-getchanneldata)

---

<a id="makebuffer"></a>

### `makeBuffer`

`function` | [src/shims/web_audio.js:36](../../src/shims/web_audio.js#L36)

```javascript
function makeBuffer(d, rate) { const b = Object.create(AudioBuffer.prototype); V.set(b, { d, n: d[0].length, rate, seen: false, held: new Map() }); return b; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` |  |  |  |
| `rate` |  |  |  |

*Called by:* [`BaseAudioContext.decodeAudioData`](#baseaudiocontext-decodeaudiodata), [`OfflineAudioContext.startRendering`](#offlineaudiocontext-startrendering), [`scripts`](#scripts)

---

<a id="load"></a>

### `load`

`function` | [src/shims/web_audio.js:38](../../src/shims/web_audio.js#L38)

```javascript
function load(s, buf)
```

A buffer the page cannot write to is copied to the engine once and shared by every source that plays it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |
| `buf` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad)

*Called by:* [`AudioBufferSourceNode.buffer`](#audiobuffersourcenode-buffer), [`begin`](#begin)

---

<a id="param"></a>

### `param`

`function` `const` | [src/shims/web_audio.js:68](../../src/shims/web_audio.js#L68)

```javascript
const param = (node, p, def, lo, hi, rate, fixed) => { const s = S(node), q = new AudioParam(KEY, node, s.id, p, Math.fround(def), Math.fround(lo), Math.fround(hi), fixed); if (rate === 'k') S(q).rate = 'k-rate'; return q; };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` |  |  |  |
| `p` |  |  |  |
| `def` |  |  |  |
| `lo` |  |  |  |
| `hi` |  |  |  |
| `rate` |  |  |  |
| `fixed` |  |  |  |

*Calls:* [`AudioParam`](#audioparam)

*Called by:* [`AudioListener.constructor`](#audiolistener-constructor)

---

<a id="begin"></a>

### `begin`

`function` | [src/shims/web_audio.js:129](../../src/shims/web_audio.js#L129)

```javascript
function begin(node, when, offset, dur)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` |  |  |  |
| `when` |  |  |  |
| `offset` |  |  |  |
| `dur` |  |  |  |

*Calls:* [`C`](#c), [`bad`](#bad), [`load`](#load), [`wake`](#wake)

*Called by:* [`AudioBufferSourceNode.start`](#audiobuffersourcenode-start), [`AudioScheduledSourceNode.start`](#audioscheduledsourcenode-start)

---

<a id="setup"></a>

### `setup`

`function` | [src/shims/web_audio.js:136](../../src/shims/web_audio.js#L136)

```javascript
function setup(node, list, o) { const s = S(node), ny = s.c.rate / 2, m = {}; list.forEach((q, i) => { const lim = q[3] === 'ny' ? ny : q[3]; m[q[0]] = param(node, i, q[1], q[2] === '-ny' ? -ny : q[2], lim, q[4], q[5]); if (o && o[q[0]] !== undefined) m[q[0]].value = o[q[0]]; }); s.params = m; }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` |  |  |  |
| `list` |  |  |  |
| `o` |  |  |  |

*Called by:* [`AudioBufferSourceNode.constructor`](#audiobuffersourcenode-constructor), [`BiquadFilterNode.constructor`](#biquadfilternode-constructor), [`DelayNode.constructor`](#delaynode-constructor), [`OscillatorNode.constructor`](#oscillatornode-constructor), [`PannerNode.constructor`](#pannernode-constructor)

---

<a id="get"></a>

### `get`

`function` `const` | [src/shims/web_audio.js:143](../../src/shims/web_audio.js#L143)

```javascript
const get = (P1, table) => { for (const k of Object.keys(table)) { const [key, check] = table[k]; K.mix(P1, { get [k]() { const s = S(this); return s[k]; }, set [k](v) { const s = S(this); v = check(v, s); if (v === undefined) return; s[k] = v; C(s.c, O.SET, s.id, key, typeof v === 'boolean' ? +v : v); } }); } };
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `P1` |  |  |  |
| `table` |  |  |  |

*Calls:* [`C`](#c)

---

<a id="response"></a>

### `response`

`function` | [src/shims/web_audio.js:184](../../src/shims/web_audio.js#L184)

```javascript
function response(node, hz, mag, ph) { const s = S(node); if (!(hz instanceof Float32Array && mag instanceof Float32Array && ph instanceof Float32Array)) throw new TypeError('getFrequencyResponse: Arguments must be Float32Array.'); if (hz.length !== mag.length || hz.length !== ph.length) bad('InvalidAccessError', 'The arrays must have the same length'); if (s.c.slot >= 0) N.response(s.c.slot, s.id, hz, mag, ph); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `node` |  |  |  |
| `hz` |  |  |  |
| `mag` |  |  |  |
| `ph` |  |  |  |

*Called by:* [`BiquadFilterNode.getFrequencyResponse`](#biquadfilternode-getfrequencyresponse), [`IIRFilterNode.getFrequencyResponse`](#iirfilternode-getfrequencyresponse)

---

<a id="scripts"></a>

### `scripts`

`function` | [src/shims/web_audio.js:263](../../src/shims/web_audio.js#L263)

```javascript
function scripts(c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Calls:* [`AudioProcessingEvent`](#audioprocessingevent), [`C`](#c), [`makeBuffer`](#makebuffer)

*Called by:* [`OfflineAudioContext.startRendering`](#offlineaudiocontext-startrendering), [`pump`](#pump)

---

<a id="ended"></a>

### `ended`

`function` | [src/shims/web_audio.js:273](../../src/shims/web_audio.js#L273)

```javascript
function ended(c) { let id; while ((id = C(c, O.ENDED)) > 0) { const n = c.live.get(id); c.live.delete(id); if (n) n.dispatchEvent(new g.Event('ended')); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Called by:* [`OfflineAudioContext.startRendering`](#offlineaudiocontext-startrendering), [`pump`](#pump)

---

<a id="release"></a>

### `release`

`function` | [src/shims/web_audio.js:274](../../src/shims/web_audio.js#L274)

```javascript
function release(c) { if (c.slot >= 0) { N.close(c.slot); c.slot = -1; } c.live.clear(); c.scripts.clear(); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Called by:* [`AudioContext.close`](#audiocontext-close), [`OfflineAudioContext.startRendering`](#offlineaudiocontext-startrendering)

---

<a id="turn"></a>

### `turn`

`function` | [src/shims/web_audio.js:306](../../src/shims/web_audio.js#L306)

```javascript
function turn(ctx, state) { const c = S(ctx); if (c.state === state) return; c.state = state; K.later(() => ctx.dispatchEvent(new g.Event('statechange'))); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |
| `state` |  |  |  |

*Called by:* [`AudioContext.close`](#audiocontext-close), [`AudioContext.suspend`](#audiocontext-suspend), [`OfflineAudioContext.resume`](#offlineaudiocontext-resume), [`OfflineAudioContext.startRendering`](#offlineaudiocontext-startrendering), [`go`](#go), [`wa_conv_run`](src.wa_conv.c.md#wa_conv_run)

---

<a id="go"></a>

### `go`

`function` | [src/shims/web_audio.js:311](../../src/shims/web_audio.js#L311)

```javascript
function go(ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` |  |  |  |

*Calls:* [`clock`](src.shims.platform.js.md#clock), [`C`](#c), [`pump`](#pump), [`turn`](#turn)

*Called by:* [`picker_open`](gui.bui_picker.c.md#picker_open), [`picker_press`](gui.bui_picker.c.md#picker_press), [`post`](src.shims.scheduler.js.md#post), [`AudioContext.constructor`](#audiocontext-constructor), [`AudioContext.resume`](#audiocontext-resume)

---

<a id="wake"></a>

### `wake`

`function` | [src/shims/web_audio.js:316](../../src/shims/web_audio.js#L316)

```javascript
function wake(c) { if (c.idle && c.state === 'running' && c.ctx) { c.idle = false; g.clearTimeout(c.timer); c.timer = later.call(g, () => pump(c), 0); } }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Called by:* [`begin`](#begin)

---

<a id="pump"></a>

### `pump`

`function` | [src/shims/web_audio.js:317](../../src/shims/web_audio.js#L317)

```javascript
function pump(c)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` |  |  |  |

*Calls:* [`clock`](src.shims.platform.js.md#clock), [`C`](#c), [`ended`](#ended), [`scripts`](#scripts)

*Called by:* [`go`](#go)

---

<a id="ahead"></a>

### `ahead`

`function` | [src/shims/web_audio.js:319](../../src/shims/web_audio.js#L319)

```javascript
let ahead = (clock() - c.t0) / 1000 + LEAD - (C(c, O.TIME) - c.c0);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t0` | `clock() - c.` |  |  |

*Calls:* [`clock`](src.shims.platform.js.md#clock), [`C`](#c)

---
