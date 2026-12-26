# `src/js_webaudio.c`

> Source: [src/js_webaudio.c:1](../../src/js_webaudio.c#L1) | language `c` | coverage 11.8% | [API index](../index.md)

## Contents

- **Structs:** [`slot`](#slot), [`jau_state`](#jau_state)
- **Functions:** [`jau_state_new`](#jau_state_new), [`jau_state_free`](#jau_state_free), [`NATIVE`](#native), [`NATIVE`](#native), [`NATIVE`](#native), [`NATIVE`](#native), [`jau_install`](#jau_install)
- **Macros:** [`PCM_FRAMES`](#pcm_frames), [`QUIET_S`](#quiet_s), [`RENDER_MAX`](#render_max), [`NATIVE`](#native), [`UNUSED`](#unused), [`I`](#i), [`F`](#f)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class slot
    <<struct>> slot
    class jau_state
    <<struct>> jau_state
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_js_webaudio_c__NATIVE_117(["NATIVE"])
    n_src_js_webaudio_c__NATIVE(["NATIVE"])
    n_src_js_webaudio_c__NATIVE_142(["NATIVE"])
    n_src_js_webaudio_c__NATIVE_219(["NATIVE"])
    n_src_js_webaudio_c__I(["I"])
    n_src_js_webaudio_c__NATIVE_317(["NATIVE"])
    n_include_web_audio_h__wau_new["web_audio.wau_new"]
    n_include_web_audio_h__wau_iir["web_audio.wau_iir"]
    n_include_web_audio_h__wau_response["web_audio.wau_response"]
    n_src_js_webaudio_c__jau_install(["jau_install"])
    n_include_js_web_h__jwb_install_audio["js_web.jwb_install_audio"]
    n_src_js_sandbox_c__js_context_raw["js_sandbox.js_context_raw"]
    n_src_js_webaudio_c__NATIVE_117 --> n_src_js_webaudio_c__NATIVE
    n_src_js_webaudio_c__NATIVE_142 --> n_src_js_webaudio_c__NATIVE
    n_src_js_webaudio_c__NATIVE_219 --> n_src_js_webaudio_c__I
    n_src_js_webaudio_c__NATIVE_219 --> n_src_js_webaudio_c__NATIVE
    n_src_js_webaudio_c__NATIVE_317 --> n_src_js_webaudio_c__I
    n_src_js_webaudio_c__NATIVE_317 --> n_src_js_webaudio_c__NATIVE
    n_src_js_webaudio_c__NATIVE_117 -.-> n_include_web_audio_h__wau_new
    n_src_js_webaudio_c__NATIVE_219 -.-> n_include_web_audio_h__wau_iir
    n_src_js_webaudio_c__NATIVE_317 -.-> n_include_web_audio_h__wau_response
    n_src_js_webaudio_c__jau_install -.-> n_include_js_web_h__jwb_install_audio
    n_src_js_webaudio_c__jau_install -.-> n_src_js_sandbox_c__js_context_raw
```

## Structs

<a id="slot"></a>

### `slot`

`struct` | [src/js_webaudio.c:21](../../src/js_webaudio.c#L21)

```c
typedef struct slot
```

---

<a id="jau_state"></a>

### `jau_state`

`struct` | [src/js_webaudio.c:30](../../src/js_webaudio.c#L30)

```c
struct jau_state
```

---

## Functions

<a id="jau_state_new"></a>

### `jau_state_new`

`function` | [src/js_webaudio.c:38](../../src/js_webaudio.c#L38)

```c
jau_state *jau_state_new(jme_request_fn play, jau_decode_fn decode, void *ctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `play` | `jme_request_fn` |  |  |
| `decode` | `jau_decode_fn` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `jau_state *`

---

<a id="jau_state_free"></a>

### `jau_state_free`

`function` | [src/js_webaudio.c:50](../../src/js_webaudio.c#L50)

```c
void jau_state_free(jau_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `jau_state *` |  |  |

---

<a id="native"></a>

### `NATIVE`

`function` | [src/js_webaudio.c:117](../../src/js_webaudio.c#L117)

```c
NATIVE(n_open)
```

*Calls:* [`wau_new`](include.web_audio.h.md#wau_new), [`NATIVE`](#native)

---

<a id="native"></a>

### `NATIVE`

`function` | [src/js_webaudio.c:142](../../src/js_webaudio.c#L142)

```c
NATIVE(n_hush)
```

*Calls:* [`NATIVE`](#native)

---

<a id="native"></a>

### `NATIVE`

`function` | [src/js_webaudio.c:219](../../src/js_webaudio.c#L219)

```c
NATIVE(n_iir)
```

*Calls:* [`wau_iir`](include.web_audio.h.md#wau_iir), [`I`](#i), [`NATIVE`](#native)

---

<a id="native"></a>

### `NATIVE`

`function` | [src/js_webaudio.c:317](../../src/js_webaudio.c#L317)

```c
NATIVE(n_response)
```

*Calls:* [`wau_response`](include.web_audio.h.md#wau_response), [`I`](#i), [`NATIVE`](#native)

---

<a id="jau_install"></a>

### `jau_install`

`function` | [src/js_webaudio.c:384](../../src/js_webaudio.c#L384)

```c
jd_status jau_install(js_context *jc, jau_state *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `jc` | `js_context *` |  |  |
| `s` | `jau_state *` |  |  |

**Returns:** `jd_status`

*Calls:* [`jwb_install_audio`](include.js_web.h.md#jwb_install_audio), [`js_context_raw`](src.js_sandbox.c.md#js_context_raw)

*Called by:* [`child_handle_load`](src.tab_child_js.c.md#child_handle_load)

---

## Macros

<a id="pcm_frames"></a>

### `PCM_FRAMES`

`macro` | [src/js_webaudio.c:17](../../src/js_webaudio.c#L17)

```c
#define PCM_FRAMES
```

---

<a id="quiet_s"></a>

### `QUIET_S`

`macro` | [src/js_webaudio.c:18](../../src/js_webaudio.c#L18)

```c
#define QUIET_S
```

S16 stereo held between two flushes

---

<a id="render_max"></a>

### `RENDER_MAX`

`macro` | [src/js_webaudio.c:19](../../src/js_webaudio.c#L19)

```c
#define RENDER_MAX
```

silence after which the player is let go

---

<a id="native"></a>

### `NATIVE`

`macro` | [src/js_webaudio.c:114](../../src/js_webaudio.c#L114)

```c
#define NATIVE(name)
```

*Called by:* [`NATIVE`](#native), [`NATIVE`](#native), [`NATIVE`](#native), [`NATIVE`](#native)

---

<a id="unused"></a>

### `UNUSED`

`macro` | [src/js_webaudio.c:115](../../src/js_webaudio.c#L115)

```c
#define UNUSED
```

---

<a id="i"></a>

### `I`

`macro` | [src/js_webaudio.c:166](../../src/js_webaudio.c#L166)

```c
#define I(k)
```

*Called by:* [`NATIVE`](#native), [`NATIVE`](#native), [`SVGTransform.setMatrix`](src.shims.svg_dom.js.md#svgtransform-setmatrix), [`SVGTransform.setRotate`](src.shims.svg_dom.js.md#svgtransform-setrotate), [`SVGTransformList.consolidate`](src.shims.svg_dom.js.md#svgtransformlist-consolidate), [`bounds`](src.shims.svg_dom.js.md#bounds), [`createSVGPoint`](src.shims.svg_dom.js.md#createsvgpoint), [`createSVGTransform`](src.shims.svg_dom.js.md#createsvgtransform), [`ctm`](src.shims.svg_dom.js.md#ctm), [`fit`](src.shims.svg_dom.js.md#fit), [`own`](src.shims.svg_dom.js.md#own), [`transforms`](src.shims.svg_dom.js.md#transforms)

---

<a id="f"></a>

### `F`

`macro` | [src/js_webaudio.c:167](../../src/js_webaudio.c#L167)

```c
#define F(k)
```

*Called by:* [`compile`](src.shims.inline_handler.js.md#compile)

---
