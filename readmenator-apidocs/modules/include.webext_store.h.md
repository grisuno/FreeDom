# `include/webext_store.h`

> Source: [include/webext_store.h:1](../../include/webext_store.h#L1) | language `h` | coverage 71.8% | [API index](../index.md)

## Contents

- **Structs:** [`wxs_hdr_ask`](#wxs_hdr_ask), [`xa_state`](#xa_state), [`xa_result`](#xa_result)
- **Type Aliases:** [`wxs_store`](#wxs_store)
- **Functions:** [`wxs_load_root`](#wxs_load_root), [`wxs_is_disabled`](#wxs_is_disabled), [`wxs_load_dirs`](#wxs_load_dirs), [`wxs_count`](#wxs_count), [`wxs_id`](#wxs_id), [`wxs_name`](#wxs_name), [`wxs_bundle_for`](#wxs_bundle_for), [`wxs_styles`](#wxs_styles), [`make`](#make), [`wxs_request_headers`](#wxs_request_headers), [`wxs_response_headers`](#wxs_response_headers), [`wxs_redirect_body`](#wxs_redirect_body), [`wxs_mime_of`](#wxs_mime_of), [`wxs_set_net`](#wxs_set_net), [`wxs_apply_api`](#wxs_apply_api), [`wxs_net_rule_count`](#wxs_net_rule_count), [`wxs_free`](#wxs_free), [`wxs_set_dynamic`](#wxs_set_dynamic), [`wxs_ext_applies`](#wxs_ext_applies), [`wxs_manifest_json`](#wxs_manifest_json), [`wxs_meta`](#wxs_meta), [`wxs_read`](#wxs_read), [`wxs_bg_path`](#wxs_bg_path), [`wxs_bg_doc`](#wxs_bg_doc), [`reach`](#reach), [`wxs_ext_id`](#wxs_ext_id), [`none`](#none), [`wxs_ext_index`](#wxs_ext_index), [`wxs_has_action`](#wxs_has_action), [`wxs_popup`](#wxs_popup), [`wxs_options`](#wxs_options), [`wxs_page_bundle`](#wxs_page_bundle), [`wxs_page_read`](#wxs_page_read)
- **Macros:** [`WXS_DISABLED_EXT`](#wxs_disabled_ext)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class wxs_store
    <<type_alias>> wxs_store
    class wxs_hdr_ask
    <<struct>> wxs_hdr_ask
    class xa_state
    <<struct>> xa_state
    class xa_result
    <<struct>> xa_result
```

## Structs

<a id="wxs_hdr_ask"></a>

### `wxs_hdr_ask`

`struct` `const` | [include/webext_store.h:59](../../include/webext_store.h#L59)

```c
typedef struct wxs_hdr_ask { const wxs_store *s; const char *initiator; int dest; } wxs_hdr_ask;
```

Who asks for a request whose headers the extensions may change (spec/dnr.md 2b).

Borrowed; the url and method come with each hop.

---

<a id="xa_state"></a>

### `xa_state`

`struct` | [include/webext_store.h:82](../../include/webext_store.h#L82)

```c
struct xa_state;
```

---

<a id="xa_result"></a>

### `xa_result`

`struct` | [include/webext_store.h:83](../../include/webext_store.h#L83)

```c
struct xa_result;
```

---

## Type Aliases

<a id="wxs_store"></a>

### `wxs_store`

`type_alias` | [include/webext_store.h:20](../../include/webext_store.h#L20)

```c
typedef struct wxs_store wxs_store;
```

webext_store -- the trusted side of WebExtensions: loads the user's unpacked extensions from <dir>/extensions/<name>/ once, and picks the per-load bundle (webext.h) for a URL.

Reads only regular files inside each extension directory (O_NOFOLLOW, no "..", bounded). Read-only after load, so one store may serve several threads. See spec/webext.md.

---

## Functions

<a id="wxs_load_root"></a>

### `wxs_load_root`

`function` | [include/webext_store.h:26](../../include/webext_store.h#L26)

```c
wxs_store *wxs_load_root(const char *root);
```

Loads every extension under root (a directory whose subdirectories are extensions), in name order.

A broken extension is skipped (a line on stderr), never fatal. NULL only on OOM or root == NULL; a missing root gives an empty store.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `root` | `char *` |  |  |

**Returns:** `wxs_store *`

---

<a id="wxs_is_disabled"></a>

### `wxs_is_disabled`

`function` | [include/webext_store.h:31](../../include/webext_store.h#L31)

```c
int wxs_is_disabled(const char *name);
```

An entry of the extensions directory with this suffix is installed but switched off * (about:preferences renames it): it is not loaded. define WXS_DISABLED_EXT ".disabled"

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

---

<a id="wxs_load_dirs"></a>

### `wxs_load_dirs`

`function` | [include/webext_store.h:34](../../include/webext_store.h#L34)

```c
wxs_store *wxs_load_dirs(const hcf_dirs *dirs);
```

Loads <d>/extensions for every directory of dirs (first wins on a repeated id).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `dirs` | `hcf_dirs *` |  |  |

**Returns:** `wxs_store *`

---

<a id="wxs_count"></a>

### `wxs_count`

`function` | [include/webext_store.h:36](../../include/webext_store.h#L36)

```c
size_t wxs_count(const wxs_store *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="wxs_id"></a>

### `wxs_id`

`function` `const` | [include/webext_store.h:37](../../include/webext_store.h#L37)

```c
const char *wxs_id(const wxs_store *s, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_name"></a>

### `wxs_name`

`function` `const` | [include/webext_store.h:38](../../include/webext_store.h#L38)

```c
const char *wxs_name(const wxs_store *s, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`HL_JS_NAV_MAX`](src.freedom.c.md#hl_js_nav_max)

---

<a id="wxs_bundle_for"></a>

### `wxs_bundle_for`

`function` | [include/webext_store.h:42](../../include/webext_store.h#L42)

```c
uint8_t *wxs_bundle_for(const wxs_store *s, const char *url, int is_frame, size_t *len);
```

The bundle for a load of url (is_frame: an iframe document).

NULL (*len 0) when no extension applies. malloc'd.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

---

<a id="wxs_styles"></a>

### `wxs_styles`

`function` | [include/webext_store.h:46](../../include/webext_store.h#L46)

```c
int wxs_styles(const wxs_store *s, const char *url, int is_frame);
```

1 when some extension has CSS for a load of url (wc_input.ext_styles): the user's own styles open the page's presentation, never its network (spec/webext.md section 6).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

---

<a id="make"></a>

### `make`

`function` | [include/webext_store.h:49](../../include/webext_store.h#L49)

```c
* parent is about to make (spec/dnr.md): dest is an rqm_dest, initiator the asking document * (NULL = the user), method NULL = GET. A NULL store passes. */ dnr_result wxs_net_decide(const wxs_store *s
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/dnr.` |  |  |

**Returns:** `dest is an rqm_dest, initiator the asking document * (NULL`

*Called by:* [`once`](src.shims.svg_dom.js.md#once)

---

<a id="wxs_request_headers"></a>

### `wxs_request_headers`

`function` | [include/webext_store.h:62](../../include/webext_store.h#L62)

```c
size_t wxs_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);
```

sf_config.hdr_cb: the header_ops block of a request about to leave. ctx is a wxs_hdr_ask.

Any thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `url` | `char *` |  |  |
| `method` | `char *` |  |  |
| `lines` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="wxs_response_headers"></a>

### `wxs_response_headers`

`function` | [include/webext_store.h:65](../../include/webext_store.h#L65)

```c
char *wxs_response_headers(const wxs_hdr_ask *a, const char *url, const char *method, const char *lines);
```

The response header lines as the extensions leave them: a new string, or NULL when they change nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `wxs_hdr_ask *` |  |  |
| `url` | `char *` |  |  |
| `method` | `char *` |  |  |
| `lines` | `char *` |  |  |

**Returns:** `char *`

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="wxs_redirect_body"></a>

### `wxs_redirect_body`

`function` `const` | [include/webext_store.h:69](../../include/webext_store.h#L69)

```c
const char *wxs_redirect_body(const wxs_store *s, int ext, const char *path, size_t *len);
```

The bytes of a DNR redirect target (r->ext, r->path), preloaded at startup: borrowed, NULL when the extension does not ship that file.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `int` |  |  |
| `path` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`gets`](src.freedom.c.md#gets)

---

<a id="wxs_mime_of"></a>

### `wxs_mime_of`

`function` `const` | [include/webext_store.h:72](../../include/webext_store.h#L72)

```c
const char *wxs_mime_of(const char *path);
```

The Content-Type a redirect target is served with, by its file extension.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |

**Returns:** `char *`

---

<a id="wxs_set_net"></a>

### `wxs_set_net`

`function` | [include/webext_store.h:79](../../include/webext_store.h#L79)

```c
int wxs_set_net(wxs_store *s, size_t ext, const char *enabled_ids, size_t ids_len, const char *rules, size_t rules_len);
```

Replaces extension ext's network rules at run time (spec/dnr.md 1b): the declared rulesets whose ids are in enabled_ids (a JSON array of strings) plus rules (a JSON array of dynamic and session rules).

Rebuilds the engine and swaps it in; concurrent wxs_net_decide calls see the old or the new engine, never a partial one. An extension without the DNR permission keeps no rules. Returns 0, or -1 (unknown ruleset id, bad JSON, OOM) with nothing changed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `enabled_ids` | `char *` |  |  |
| `ids_len` | `size_t` |  |  |
| `rules` | `char *` |  |  |
| `rules_len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wxs_apply_api"></a>

### `wxs_apply_api`

`function` | [include/webext_store.h:86](../../include/webext_store.h#L86)

```c
int wxs_apply_api(wxs_store *s, const struct xa_state *api, size_t ext, const struct xa_result *res);
```

Applies what an ext_api call changed to the store: registered content scripts (later loads carry them) and network rules (the next request sees them).

0, or -1 if a part failed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `api` | `struct xa_state *` |  |  |
| `ext` | `size_t` |  |  |
| `res` | `struct xa_result *` |  |  |

**Returns:** `int`

---

<a id="wxs_net_rule_count"></a>

### `wxs_net_rule_count`

`function` | [include/webext_store.h:89](../../include/webext_store.h#L89)

```c
size_t wxs_net_rule_count(const wxs_store *s);
```

Number of network rules the extensions brought.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_free"></a>

### `wxs_free`

`function` | [include/webext_store.h:92](../../include/webext_store.h#L92)

```c
void wxs_free(wxs_store *s);
```

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |

---

<a id="wxs_set_dynamic"></a>

### `wxs_set_dynamic`

`function` | [include/webext_store.h:102](../../include/webext_store.h#L102)

```c
int wxs_set_dynamic(wxs_store *s, size_t ext, const char *scripts, size_t len);
```

Replaces extension ext's run-time content scripts (scripting.registerContentScripts) with scripts, a JSON array in the manifest's content_scripts shape; their files are read now from the package.

Later wxs_bundle_for/wxs_styles include them. 0, or -1 (nothing changed). Thread-safe against bundle building.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `scripts` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wxs_ext_applies"></a>

### `wxs_ext_applies`

`function` | [include/webext_store.h:106](../../include/webext_store.h#L106)

```c
int wxs_ext_applies(const wxs_store *s, size_t ext, const char *url, int is_frame);
```

1 when extension ext injects at least one content script (manifest or registered) into a document at url: the parent's own test of who may speak for ext from that window.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `url` | `char *` |  |  |
| `is_frame` | `int` |  |  |

**Returns:** `int`

---

<a id="wxs_manifest_json"></a>

### `wxs_manifest_json`

`function` `const` | [include/webext_store.h:109](../../include/webext_store.h#L109)

```c
const char *wxs_manifest_json(const wxs_store *s, size_t ext, size_t *len);
```

ext's manifest as canonical JSON (borrowed), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="wxs_meta"></a>

### `wxs_meta`

`function` `const` | [include/webext_store.h:112](../../include/webext_store.h#L112)

```c
const char *wxs_meta(const wxs_store *s, size_t ext, size_t *len);
```

ext's WX_ITEM_META text ({"id","manifest","messages"}, borrowed), or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="wxs_read"></a>

### `wxs_read`

`function` | [include/webext_store.h:114](../../include/webext_store.h#L114)

```c
char *wxs_read(const wxs_store *s, size_t ext, const char *path, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `path` | `char *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

---

<a id="wxs_bg_path"></a>

### `wxs_bg_path`

`function` `const` | [include/webext_store.h:118](../../include/webext_store.h#L118)

```c
const char *wxs_bg_path(const wxs_store *s, size_t ext);
```

The package path of extension ext's background document (background.page, or the name of the generated one), or NULL on a bad index.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="wxs_bg_doc"></a>

### `wxs_bg_doc`

`function` | [include/webext_store.h:124](../../include/webext_store.h#L124)

```c
char *wxs_bg_doc(const wxs_store *s, size_t ext, size_t *len);
```

The background page of extension ext: its background.page file, or a generated blank document, plus one module script per background file when the background is an ES module (loaded from moz-extension://<id>/...).

Owned; NULL on OOM or a bad index.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="reach"></a>

### `reach`

`function` | [include/webext_store.h:128](../../include/webext_store.h#L128)

```c
* its own pages reach (spec/ext_background.md "Red"). */ int wxs_host_allowed(const wxs_store *s, size_t ext, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Red` | `spec/ext_background.md " "` |  |  |

**Returns:** `* its own pages`

---

<a id="wxs_ext_id"></a>

### `wxs_ext_id`

`function` `const` | [include/webext_store.h:132](../../include/webext_store.h#L132)

```c
const char *wxs_ext_id(const wxs_store *s, size_t ext);
```

The id of extension ext, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`xh_group_start`](src.ext_host.c.md#xh_group_start)

---

<a id="none"></a>

### `none`

`function` | [include/webext_store.h:135](../../include/webext_store.h#L135)

```c
* when it has none (spec/ext_background.md). Free with free(). */ uint8_t *wxs_bg_bundle(const wxs_store *s, size_t ext, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/ext_background.` |  |  |

**Returns:** `* when it has`

---

<a id="wxs_ext_index"></a>

### `wxs_ext_index`

`function` | [include/webext_store.h:139](../../include/webext_store.h#L139)

```c
size_t wxs_ext_index(const wxs_store *s, const char *id);
```

Extension pages (spec/ext_pages.md).

The index of the extension with that id, or (size_t)-1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `id` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="wxs_has_action"></a>

### `wxs_has_action`

`function` | [include/webext_store.h:142](../../include/webext_store.h#L142)

```c
int wxs_has_action(const wxs_store *s, size_t ext);
```

The extension's popup / options page path, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `int`

---

<a id="wxs_popup"></a>

### `wxs_popup`

`function` `const` | [include/webext_store.h:143](../../include/webext_store.h#L143)

```c
const char *wxs_popup(const wxs_store *s, size_t ext);
```

a toolbar button, with a popup or without

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_options"></a>

### `wxs_options`

`function` `const` | [include/webext_store.h:144](../../include/webext_store.h#L144)

```c
const char *wxs_options(const wxs_store *s, size_t ext);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `char *`

---

<a id="wxs_page_bundle"></a>

### `wxs_page_bundle`

`function` | [include/webext_store.h:148](../../include/webext_store.h#L148)

```c
uint8_t *wxs_page_bundle(const wxs_store *s, size_t ext, int popup, size_t *len);
```

The worker bundle of one of ext's own pages: META + the API as globals at WX_RUN_PAGE. popup: it is shown in the action's panel, not in a tab (extension.getViews tells it).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `ext` | `size_t` |  |  |
| `popup` | `int` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

---

<a id="wxs_page_read"></a>

### `wxs_page_read`

`function` | [include/webext_store.h:153](../../include/webext_store.h#L153)

```c
char *wxs_page_read(const wxs_store *s, const char *page_url, const char *url, size_t *len, const char **mime);
```

What the parent serves to the page at page_url when it asks for url: a file of the page's OWN extension package, and only when page_url is itself that extension's page.

Anything else (network, another extension, a web page asking) is NULL. *mime is a static string.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `wxs_store *` |  |  |
| `page_url` | `char *` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t *` |  |  |
| `mime` | `char **` |  |  |

**Returns:** `char *`

---

## Macros

<a id="wxs_disabled_ext"></a>

### `WXS_DISABLED_EXT`

`macro` | [include/webext_store.h:30](../../include/webext_store.h#L30)

```c
#define WXS_DISABLED_EXT
```

An entry of the extensions directory with this suffix is installed but switched off (about:preferences renames it): it is not loaded.

---
