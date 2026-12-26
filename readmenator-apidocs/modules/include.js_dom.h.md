# `include/js_dom.h`

> Source: [include/js_dom.h:1](../../include/js_dom.h#L1) | language `h` | coverage 39.3% | [API index](../index.md)

## Contents

- **Structs:** [`jd_iframe_track`](#jd_iframe_track), [`jd_opaque`](#jd_opaque)
- **Enums:** [`jd_status`](#jd_status)
- **Type Aliases:** [`jd_click_state`](#jd_click_state)
- **Functions:** [`opaque`](#opaque), [`global`](#global), [`jd_install_repl_api`](#jd_install_repl_api), [`place`](#place), [`getComputedStyle`](#getcomputedstyle), [`date`](#date), [`jd_click_state_free`](#jd_click_state_free), [`run`](#run), [`is`](#is), [`preventDefault`](#preventdefault), [`jd_fire_submit_from`](#jd_fire_submit_from), [`jd_fire_motion`](#jd_fire_motion), [`jd_wants_motion`](#jd_wants_motion), [`jd_fire_mouse_event`](#jd_fire_mouse_event), [`out_status`](#out_status), [`jd_process_iframes`](#jd_process_iframes), [`URLs`](#urls), [`jd_video_from_scripts`](#jd_video_from_scripts), [`jd_flush_custom_elements`](#jd_flush_custom_elements), [`jd_parser_script`](#jd_parser_script)
- **Macros:** [`JD_IFRAME_TRACK_MAX`](#jd_iframe_track_max), [`JD_REPL_CSS_MAX`](#jd_repl_css_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class jd_status
    <<enum>> jd_status
    class jd_click_state
    <<type_alias>> jd_click_state
    class jd_iframe_track
    <<struct>> jd_iframe_track
    class jd_iframe_track_processed
    <<type_alias>> jd_iframe_track_processed
    class jd_opaque
    <<struct>> jd_opaque
```

## Structs

<a id="jd_iframe_track"></a>

### `jd_iframe_track`

`struct` | [include/js_dom.h:41](../../include/js_dom.h#L41)

```c
typedef struct jd_iframe_track
```

Tracks iframes already processed by jd_process_iframes, to avoid re-fetching the same iframe on repeated calls.

Lives in jd_opaque (caller's stack), not * in a static — eliminates cross-page state leaks. Zero-init => fresh state. define JD_IFRAME_TRACK_MAX 16

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`processed`](#jd_iframe_track-processed) | type_alias | Tracks iframes already processed by jd_process_iframes, to avoid re-fetching the same iframe on repeated calls. |

<a id="jd_iframe_track-processed"></a>

#### `jd_iframe_track.processed`

`type_alias` | [include/js_dom.h:41](../../include/js_dom.h#L41)

```c
typedef struct jd_iframe_track { dom_node_id processed[JD_IFRAME_TRACK_MAX];
```

Tracks iframes already processed by jd_process_iframes, to avoid re-fetching the same iframe on repeated calls.

Lives in jd_opaque (caller's stack), not * in a static — eliminates cross-page state leaks. Zero-init => fresh state. define JD_IFRAME_TRACK_MAX 16

---

<a id="jd_opaque"></a>

### `jd_opaque`

`struct` | [include/js_dom.h:50](../../include/js_dom.h#L50)

```c
typedef struct jd_opaque
```

---

## Enums

<a id="jd_status"></a>

### `jd_status`

`enum` | [include/js_dom.h:25](../../include/js_dom.h#L25)

```c
typedef enum jd_status
```

---

## Type Aliases

<a id="jd_click_state"></a>

### `jd_click_state`

`type_alias` | [include/js_dom.h:35](../../include/js_dom.h#L35)

```c
typedef struct jd_click_state jd_click_state;
```

Per-context state shared between the binding layer and the trusted caller.

Lives in the caller's stack (or struct) and must outlive ctx. The caller zero-initialises it; jd_install wires it into the engine's context opaque.

---

## Functions

<a id="opaque"></a>

### `opaque`

`function` | [include/js_dom.h:87](../../include/js_dom.h#L87)

```c
* the engine runtime opaque (unreachable from script);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `script` | `unreachable from` |  |  |

**Returns:** `* the engine runtime`

---

<a id="global"></a>

### `global`

`function` | [include/js_dom.h:94](../../include/js_dom.h#L94)

```c
* globals: page scripts never see them and an existing page global (jQuery's `$`) is * never replaced. Read-only helpers over the sealed document facade -- no new capability. * spec/freebug_repl.md. *
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `$` | `` jQuery's ` ` `` |  |  |

**Returns:** `*`

---

<a id="jd_install_repl_api"></a>

### `jd_install_repl_api`

`function` | [include/js_dom.h:103](../../include/js_dom.h#L103)

```c
* jd_install_repl_api (the shim reads and deletes the carrier global, so a page script never * sees it). css == NULL clears. ctx == NULL => JD_ERR_NULL_ARG. */ jd_status jd_set_repl_css(js_context *ct
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `global` | `the shim reads and deletes the carrier` |  |  |
| `it` | `so a page script never * sees` |  |  |

**Returns:** `*`

---

<a id="place"></a>

### `place`

`function` | [include/js_dom.h:108](../../include/js_dom.h#L108)

```c
* configured place (spec/identity.md), no sensor, no network. Call it ONLY for a trusted host * with geolocation set to fixed. Out-of-range or non-finite values are refused with * JD_ERR_INTERNAL and
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/identity.` |  |  |

**Returns:** `* configured`

---

<a id="getcomputedstyle"></a>

### `getComputedStyle`

`function` | [include/js_dom.h:129](../../include/js_dom.h#L129)

```c
* getComputedStyle (spec/js_computed_style.md). fn writes the computed value of the * kebab-case `prop` of element h into out (cap bytes) and returns its length, 0 for * an unknown property (out "");
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/js_computed_style.` |  |  |

**Returns:** `*`

*Called by:* [`child_state.unchanged`](src.tab_internal.h.md#child_state-unchanged)

---

<a id="date"></a>

### `date`

`function` | [include/js_dom.h:142](../../include/js_dom.h#L142)

```c
* date (jd_set_geometry). */ jd_status jd_set_layout(js_context *ctx, jd_layout_fn fn, void *fn_ctx);
```

**Returns:** `*`

---

<a id="jd_click_state_free"></a>

### `jd_click_state_free`

`function` | [include/js_dom.h:162](../../include/js_dom.h#L162)

```c
* jd_click_state_free(). Bound to one context via jd_install_events(). */ jd_click_state *jd_click_state_new(void);
```

**Returns:** `*`

---

<a id="run"></a>

### `run`

`function` | [include/js_dom.h:171](../../include/js_dom.h#L171)

```c
* run (no handler registered, or handlers ran without calling preventDefault()), * and 0 if a handler called preventDefault(). ctx == NULL => 1 (fail-open for the * default action, since no script can
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `registered` | `no handler` |  |  |
| `preventDefault` | `or handlers ran without calling ()` |  |  |

**Returns:** `*`

*Called by:* [`jd_install_repl_api`](src.js_repl.c.md#jd_install_repl_api)

---

<a id="is"></a>

### `is`

`function` | [include/js_dom.h:176](../../include/js_dom.h#L176)

```c
* point is (client_x, client_y). The caller zeroes it for an untrusted page (spec/js_geom.md). */ int jd_fire_click_at(js_context *ctx, dom_node_id node_id, int client_x, int client_y);
```

**Returns:** `* point`

---

<a id="preventdefault"></a>

### `preventDefault`

`function` | [include/js_dom.h:181](../../include/js_dom.h#L181)

```c
* preventDefault() was called, 1 if the default (form submission) should proceed. * ctx == NULL or no form found => 1 (fail-open: submission proceeds). */ int jd_fire_submit(js_context *ctx, dom_node_
```

**Returns:** `*`

---

<a id="jd_fire_submit_from"></a>

### `jd_fire_submit_from`

`function` | [include/js_dom.h:188](../../include/js_dom.h#L188)

```c
int jd_fire_submit_from(js_context *ctx, dom_node_id form_node_id, dom_node_id from);
```

A submission the user started on control [`from`](include.smooth_scroll.h.md#from) (Enter in a field, a press on a submit input): the form's button gets its click, then submit fires with its submitter.

On a trusted page an uncancelled one is sent by the page itself (spec/form.md) and this returns 0; 1 = the host submits natively.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `form_node_id` | `dom_node_id` |  |  |
| `from` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="jd_fire_motion"></a>

### `jd_fire_motion`

`function` | [include/js_dom.h:192](../../include/js_dom.h#L192)

```c
void jd_fire_motion(js_context *ctx, dom_node_id node, int after, int ev, int anim, uint32_t what, double after_ms, double elapsed_ms);
```

An event of a CSS animation or transition of node will happen after_ms from now (spec/motion.md 5): ev and what as in motion.h; after: 0 its ::before, 1 its ::after, -1 the element.

The page's timers deliver it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node` | `dom_node_id` |  |  |
| `after` | `int` |  |  |
| `ev` | `int` |  |  |
| `anim` | `int` |  |  |
| `what` | `uint32_t` |  |  |
| `after_ms` | `double` |  |  |
| `elapsed_ms` | `double` |  |  |

---

<a id="jd_wants_motion"></a>

### `jd_wants_motion`

`function` | [include/js_dom.h:194](../../include/js_dom.h#L194)

```c
int jd_wants_motion(js_context *ctx);
```

1 once a script has listened to one of those events.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

**Returns:** `int`

---

<a id="jd_fire_mouse_event"></a>

### `jd_fire_mouse_event`

`function` | [include/js_dom.h:217](../../include/js_dom.h#L217)

```c
int jd_fire_mouse_event(js_context *ctx, dom_node_id node_id, const char *event_type, int client_x, int client_y, int button);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |

**Returns:** `int`

---

<a id="out_status"></a>

### `out_status`

`function` | [include/js_dom.h:228](../../include/js_dom.h#L228)

```c
* On success returns 0 and sets *out_status (HTTP status, 0 if unknown), *out_body / * *out_body_len (response bytes, malloc'd -- the bridge frees with free()), and * *out_ctype (Content-Type, malloc'
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `status` | `HTTP` |  |  |
| `unknown` | `0 if` |  |  |

**Returns:** `* On success returns 0 and sets *`

---

<a id="jd_process_iframes"></a>

### `jd_process_iframes`

`function` | [include/js_dom.h:270](../../include/js_dom.h#L270)

```c
* BEFORE jd_process_iframes() (so iframes are in the DOM for it to process). * ctx == NULL => JD_ERR_NULL_ARG. */ jd_status jd_inject_video_shim(js_context *ctx);
```

**Returns:** `* BEFORE`

---

<a id="urls"></a>

### `URLs`

`function` | [include/js_dom.h:277](../../include/js_dom.h#L277)

```c
* video URLs (.m3u8 then .mp4 patterns), and creates <video> elements in the document for * any found. Does NOT re-process iframes already processed (tracks them by node_id in * jd_opaque.iframe_track
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `patterns` | `.m3u8 then .mp4` |  |  |

**Returns:** `* video`

---

<a id="jd_video_from_scripts"></a>

### `jd_video_from_scripts`

`function` | [include/js_dom.h:291](../../include/js_dom.h#L291)

```c
size_t jd_video_from_scripts(dom_index *idx, const char *const *script_texts, const size_t *script_lens, size_t nscripts, const char *page_url);
```

Creates <iframe> elements in the DOM from video data (`video[N]` / `video_data`) found in inline script text, WITHOUT executing JS.

Runs before the pre-script preserve_view snapshot so video elements survive jQuery corruption fallback. Scans each script for patterns matching video array/data assignments, extracts the iframe src URL, and creates an <iframe> in the DOM. page_url resolves relative URLs (may be NULL). Returns the number of iframes created (0 if none/error).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `idx` | `dom_index *` |  |  |
| `script_texts` | `char *const *` |  |  |
| `script_lens` | `size_t *` |  |  |
| `nscripts` | `size_t` |  |  |
| `page_url` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="jd_flush_custom_elements"></a>

### `jd_flush_custom_elements`

`function` | [include/js_dom.h:302](../../include/js_dom.h#L302)

```c
void jd_flush_custom_elements(js_context *ctx);
```

Reconciles Custom Elements (spec/js_custom_elements.md): upgrades the elements whose tag was just defined and fires attributeChanged/connected/disconnected callbacks.

The embedder calls it after each script, so the page sees the lifecycle a real browser would have run. A context without the facade, or NULL, is a no-op.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |

---

<a id="jd_parser_script"></a>

### `jd_parser_script`

`function` | [include/js_dom.h:305](../../include/js_dom.h#L305)

```c
void jd_parser_script(js_context *ctx, const char *src, int ok);
```

The parser's own <script src> (not async) ran, or could not be had: its element gets load or error.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `js_context *` |  |  |
| `src` | `char *` |  |  |
| `ok` | `int` |  |  |

---

## Macros

<a id="jd_iframe_track_max"></a>

### `JD_IFRAME_TRACK_MAX`

`macro` | [include/js_dom.h:40](../../include/js_dom.h#L40)

```c
#define JD_IFRAME_TRACK_MAX
```

Tracks iframes already processed by jd_process_iframes, to avoid re-fetching the same iframe on repeated calls.

Lives in jd_opaque (caller's stack), not in a static — eliminates cross-page state leaks. Zero-init => fresh state.

---

<a id="jd_repl_css_max"></a>

### `JD_REPL_CSS_MAX`

`macro` | [include/js_dom.h:100](../../include/js_dom.h#L100)

```c
#define JD_REPL_CSS_MAX
```

Longest external-CSS text handed to rules(): anything beyond is cut, never an error.

---
