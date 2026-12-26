# `src/js_event_target.c`

> Source: [src/js_event_target.c:1](../../src/js_event_target.c#L1) | language `c` | coverage 25.0% | [API index](../index.md)

## Contents

- **Classes:** [`EventTarget`](#eventtarget), [`AbortController`](#abortcontroller)
- **Functions:** [`jet_install`](#jet_install)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class EventTarget
    class AbortController
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_event_target_c__jet_install(["jet_install"])
    n_src_js_native_c__jn_host_eval["js_native.jn_host_eval"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_event_target_c__jet_install -.-> n_src_js_native_c__jn_host_eval
    n_src_js_event_target_c__jet_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Classes

<a id="eventtarget"></a>

### `EventTarget`

`class` | [src/js_event_target.c:39](../../src/js_event_target.c#L39)

```c
" class EventTarget{}\n"
```

Subclasses: [`EventSource`](src.shims.event_source.js.md#eventsource), [`FontFaceSet`](src.shims.font_face.js.md#fontfaceset), [`MediaRecorder`](src.shims.platform.js.md#mediarecorder), [`MediaStream`](src.shims.platform.js.md#mediastream), [`MediaStreamTrack`](src.shims.platform.js.md#mediastreamtrack), [`Notification`](src.shims.platform.js.md#notification), [`PermissionStatus`](src.shims.platform.js.md#permissionstatus), [`ServiceWorkerContainer`](src.shims.platform.js.md#serviceworkercontainer), [`SpeechSynthesis`](src.shims.platform.js.md#speechsynthesis), [`SpeechSynthesisUtterance`](src.shims.platform.js.md#speechsynthesisutterance), [`CloseWatcher`](src.shims.top_layer.js.md#closewatcher), [`TextTrack`](src.shims.tracks.js.md#texttrack), [`TextTrackCue`](src.shims.tracks.js.md#texttrackcue), [`Animation`](src.shims.waapi.js.md#animation), [`AudioNode`](src.shims.web_audio.js.md#audionode), [`BaseAudioContext`](src.shims.web_audio.js.md#baseaudiocontext), [`Worker`](src.shims.worker.js.md#worker)

Its three methods are the DOM shims': one function for every kind of receiver.

---

<a id="abortcontroller"></a>

### `AbortController`

`class` | [src/js_event_target.c:55](../../src/js_event_target.c#L55)

```c
" class AbortController{ constructor(){ CTL.set(this,new AbortSignal(KEY)); }\n"
```

Subclasses: [`TaskController`](src.shims.scheduler.js.md#taskcontroller)

---

## Functions

<a id="jet_install"></a>

### `jet_install`

`function` | [src/js_event_target.c:63](../../src/js_event_target.c#L63)

```c
int jet_install(js_context *jc)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |

**Returns:** `int`

*Calls:* [`jn_host_eval`](src.js_native.c.md#jn_host_eval), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

---
