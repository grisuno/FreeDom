# `src/freedom.c`

> Source: [src/freedom.c:1](../../src/freedom.c#L1) | language `c` | coverage 21.7% | [API index](../index.md)

## Contents

- **Structs:** [`hl_frames`](#hl_frames), [`headless_hop`](#headless_hop), [`hl_font_stash`](#hl_font_stash), [`hl_layout`](#hl_layout)
- **Type Aliases:** [`wc`](#wc)
- **Functions:** [`gets`](#gets), [`pool`](#pool), [`first`](#first), [`only`](#only), [`BLOCKED`](#blocked), [`elsewhere`](#elsewhere), [`parent`](#parent), [`main`](#main)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`_DEFAULT_SOURCE`](#_default_source), [`EXIT_OK`](#exit_ok), [`EXIT_ERROR`](#exit_error), [`EXIT_USAGE`](#exit_usage), [`CSS_DROPS_REPORT_MAX`](#css_drops_report_max), [`HL_FONT_MAX_SHEETS`](#hl_font_max_sheets), [`HL_FONT_MAX_BYTES`](#hl_font_max_bytes), [`HL_JS_NAV_MAX`](#hl_js_nav_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hl_frames
    <<struct>> hl_frames
    class headless_hop
    <<struct>> headless_hop
    class hl_font_stash
    <<struct>> hl_font_stash
    class wc
    <<type_alias>> wc
    class hl_layout
    <<struct>> hl_layout
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_freedom_c__EXIT_USAGE(["EXIT_USAGE"])
    n_gui_bui_load_c__proxy["bui_load.proxy"]
    n_include_page_view_h__policy["page_view.policy"]
    n_include_page_view_h__pv_box_def_tree["page_view.pv_box_def.tree"]
    n_src_shims_members_js__dump["members.dump"]
    n_src_freedom_c__gets(["gets"])
    n_include_csp_request_h__cspr_admits["csp_request.cspr_admits"]
    n_include_hostblock_h__hb_is_allowlisted["hostblock.hb_is_allowlisted"]
    n_include_request_policy_h__rp_host_of["request_policy.rp_host_of"]
    n_include_secure_fetch_h__sf_response_free["secure_fetch.sf_response_free"]
    n_include_tab_h__tab_inflight_request_headers["tab.tab_inflight_request_headers"]
    n_include_tab_h__tab_report_final_url["tab.tab_report_final_url"]
    n_include_tab_h__tab_report_response_headers["tab.tab_report_response_headers"]
    n_include_tls_impersonate_h__ti_should_impersonate["tls_impersonate.ti_should_impersonate"]
    n_include_webext_store_h__wxs_redirect_body["webext_store.wxs_redirect_body"]
    n_include_webext_store_h__wxs_response_headers["webext_store.wxs_response_headers"]
    n_include_webfont_load_h__free["webfont_load.free"]
    n_src_css_color_c__strncmp["css_color.strncmp"]
    n_src_hostblock_c__hb_check_subresource["hostblock.hb_check_subresource"]
    n_src_link_nav_c__ln_resolve["link_nav.ln_resolve"]
    n_src_net_realm_c__nr_route_for["net_realm.nr_route_for"]
    n_src_req_meta_c__rqm_get_ask["req_meta.rqm_get_ask"]
    n_src_resource_gate_c__rsg_admits["resource_gate.rsg_admits"]
    n_src_secure_fetch_c__sf_config_default["secure_fetch.sf_config_default"]
    n_src_secure_fetch_c__sf_request_navigable["secure_fetch.sf_request_navigable"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_freedom_c__EXIT_USAGE -.-> n_gui_bui_load_c__proxy
    n_src_freedom_c__EXIT_USAGE -.-> n_include_page_view_h__policy
    n_src_freedom_c__EXIT_USAGE -.-> n_include_page_view_h__pv_box_def_tree
    n_src_freedom_c__EXIT_USAGE -.-> n_src_shims_members_js__dump
    n_src_freedom_c__gets -.-> n_include_csp_request_h__cspr_admits
    n_src_freedom_c__gets -.-> n_include_hostblock_h__hb_is_allowlisted
    n_src_freedom_c__gets -.-> n_include_request_policy_h__rp_host_of
    n_src_freedom_c__gets -.-> n_include_secure_fetch_h__sf_response_free
    n_src_freedom_c__gets -.-> n_include_tab_h__tab_inflight_request_headers
    n_src_freedom_c__gets -.-> n_include_tab_h__tab_report_final_url
    n_src_freedom_c__gets -.-> n_include_tab_h__tab_report_response_headers
    n_src_freedom_c__gets -.-> n_include_tls_impersonate_h__ti_should_impersonate
    n_src_freedom_c__gets -.-> n_include_webext_store_h__wxs_redirect_body
    n_src_freedom_c__gets -.-> n_include_webext_store_h__wxs_response_headers
    n_src_freedom_c__gets -.-> n_include_webfont_load_h__free
    n_src_freedom_c__gets -.-> n_src_css_color_c__strncmp
    n_src_freedom_c__gets -.-> n_src_hostblock_c__hb_check_subresource
    n_src_freedom_c__gets -.-> n_src_link_nav_c__ln_resolve
    n_src_freedom_c__gets -.-> n_src_net_realm_c__nr_route_for
    n_src_freedom_c__gets -.-> n_src_req_meta_c__rqm_get_ask
    n_src_freedom_c__gets -.-> n_src_resource_gate_c__rsg_admits
    n_src_freedom_c__gets -.-> n_src_secure_fetch_c__sf_config_default
    n_src_freedom_c__gets -.-> n_src_secure_fetch_c__sf_request_navigable
    n_src_freedom_c__gets -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="hl_frames"></a>

### `hl_frames`

`struct` | [src/freedom.c:226](../../src/freedom.c#L226)

```c
typedef struct hl_frames
```

Frames of a trusted page, headless: the same frame_host the window drives, so the export shows what the window paints.

A message a frame posts to the top document is delivered to the page worker; whatever that produces (further frame ops) goes back to the host.

---

<a id="headless_hop"></a>

### `headless_hop`

`struct` `const` | [src/freedom.c:491](../../src/freedom.c#L491)

```c
typedef struct headless_hop { const wxs_hdr_ask *a; int page_trusted; /* -1: a document */ const rqm_ask *ask; } headless_hop;
```

sf_config.hop_cb without a window: a redirect to a blocked host, or one an extension's rules stop or send elsewhere, is not followed.

---

<a id="hl_font_stash"></a>

### `hl_font_stash`

`struct` | [src/freedom.c:695](../../src/freedom.c#L695)

```c
typedef struct
```

---

<a id="hl_layout"></a>

### `hl_layout`

`struct` `const` | [src/freedom.c:765](../../src/freedom.c#L765)

```c
typedef struct hl_layout { wc_caps wc; const char *top_url; } hl_layout;
```

---

## Type Aliases

<a id="wc"></a>

### `wc`

`type_alias` | [src/freedom.c:764](../../src/freedom.c#L764)

```c
typedef struct hl_layout { wc_caps wc;
```

---

## Functions

<a id="gets"></a>

### `gets`

`function` | [src/freedom.c:512](../../src/freedom.c#L512)

```c
* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed (fail-closed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `only` | `https-` |  |  |
| `downgrade` | `no` |  |  |
| `scheme` | `no foreign` |  |  |

**Returns:** `* gate a click`

*Calls:* [`cspr_admits`](include.csp_request.h.md#cspr_admits), [`hb_is_allowlisted`](include.hostblock.h.md#hb_is_allowlisted), [`rp_host_of`](include.request_policy.h.md#rp_host_of), [`sf_response_free`](include.secure_fetch.h.md#sf_response_free), [`tab_inflight_request_headers`](include.tab.h.md#tab_inflight_request_headers), [`tab_report_final_url`](include.tab.h.md#tab_report_final_url), [`tab_report_response_headers`](include.tab.h.md#tab_report_response_headers), [`ti_should_impersonate`](include.tls_impersonate.h.md#ti_should_impersonate), [`wxs_redirect_body`](include.webext_store.h.md#wxs_redirect_body), [`wxs_response_headers`](include.webext_store.h.md#wxs_response_headers), [`free`](include.webfont_load.h.md#free), [`strncmp`](src.css_color.c.md#strncmp) and 9 more

---

<a id="pool"></a>

### `pool`

`function` | [src/freedom.c:891](../../src/freedom.c#L891)

```c
* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void *)(uintptr_t)top_url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `freed` | `unconsumed results` |  |  |
| `joined` | `in-flight fetches` |  |  |

**Returns:** `* the`

---

<a id="first"></a>

### `first`

`function` | [src/freedom.c:905](../../src/freedom.c#L905)

```c
* always cleared first (fetch_and_render may paint several pages per * process). A NULL top_...
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `process` | `fetch_and_render may paint several pages per *` |  |  |

**Returns:** `* always cleared`

*Calls:* [`tsh_webfont_clear`](include.text_shape.h.md#tsh_webfont_clear), [`wf_load_document`](include.webfont_load.h.md#wf_load_document)

---

<a id="only"></a>

### `only`

`function` | [src/freedom.c:972](../../src/freedom.c#L972)

```c
* styling for the local render only (no network). --images enables image loading * AND rendering, including remote fetches (so --download-png --images actually * shows images in the bitmap). */ rdp_ca
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `network` | `no` |  |  |

**Returns:** `* styling for the render`

---

<a id="blocked"></a>

### `BLOCKED`

`function` | [src/freedom.c:1172](../../src/freedom.c#L1172)

```c
* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closed` | `fail` |  |  |

**Returns:** `* is`

---

<a id="elsewhere"></a>

### `elsewhere`

`function` | [src/freedom.c:1229](../../src/freedom.c#L1229)

```c
* page whose script immediately forwards elsewhere (e.g. a search engine's * JS-capability interstitial) renders as an empty husk instead of its destination. */ static int fetch_and_render(const char *url)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `interstitial` | `e.g. a search engine's * JS-capability` |  |  |

**Returns:** `* page whose script immediately forwards`

*Calls:* [`free`](include.webfont_load.h.md#free)

---

<a id="parent"></a>

### `parent`

`function` | [src/freedom.c:1255](../../src/freedom.c#L1255)

```c
* gated by the parent (ln_resolve: a local target stays under the document's * directory, a remote one must be https), bounded by HL_JS_NAV_MAX hops. */ static int render_local(const char *target, int hop)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `https` | `ln_resolve: a local target stays under the document's * directory, a remote one must be` |  |  |

**Returns:** `* gated by the`

*Calls:* [`read_file`](gui.bui_shared.h.md#read_file), [`pt_elapsed_us`](include.perf_trace.h.md#pt_elapsed_us), [`pt_record`](include.perf_trace.h.md#pt_record), [`free`](include.webfont_load.h.md#free), [`strncmp`](src.css_color.c.md#strncmp)

---

<a id="main"></a>

### `main`

`function` | [src/freedom.c:1502](../../src/freedom.c#L1502)

```c
int main(int argc, char **argv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `argc` | `int` |  |  |
| `argv` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_set_operator_insecure`](gui.bui_load.c.md#ui_set_operator_insecure), [`fbp_expr`](include.fb_panes.h.md#fbp_expr), [`fbp_is_pane`](include.fb_panes.h.md#fbp_is_pane), [`fbp_tab_from_name`](include.fb_panes.h.md#fbp_tab_from_name), [`gpu_proc_main`](include.gpu_proc.h.md#gpu_proc_main), [`media_decoder_run`](include.media_decoder.h.md#media_decoder_run), [`tab_worker_dispatch`](include.tab.h.md#tab_worker_dispatch), [`wd_resolve_env`](include.wl_display.h.md#wd_resolve_env), [`strncmp`](src.css_color.c.md#strncmp), [`ms`](src.js_dom.c.md#ms), [`jsp_mode_from_str`](src.js_policy.c.md#jsp_mode_from_str) and 1 more

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/freedom.c:9](../../src/freedom.c#L9)

```c
#define _POSIX_C_SOURCE
```

---

<a id="_default_source"></a>

### `_DEFAULT_SOURCE`

`macro` | [src/freedom.c:10](../../src/freedom.c#L10)

```c
#define _DEFAULT_SOURCE
```

---

<a id="exit_ok"></a>

### `EXIT_OK`

`macro` | [src/freedom.c:62](../../src/freedom.c#L62)

```c
#define EXIT_OK
```

---

<a id="exit_error"></a>

### `EXIT_ERROR`

`macro` | [src/freedom.c:63](../../src/freedom.c#L63)

```c
#define EXIT_ERROR
```

---

<a id="exit_usage"></a>

### `EXIT_USAGE`

`macro` | [src/freedom.c:64](../../src/freedom.c#L64)

```c
#define EXIT_USAGE
```

*Calls:* [`proxy`](gui.bui_load.c.md#proxy), [`policy`](include.page_view.h.md#policy), [`pv_box_def.tree`](include.page_view.h.md#pv_box_def-tree), [`dump`](src.shims.members.js.md#dump)

---

<a id="css_drops_report_max"></a>

### `CSS_DROPS_REPORT_MAX`

`macro` | [src/freedom.c:186](../../src/freedom.c#L186)

```c
#define CSS_DROPS_REPORT_MAX
```

Distinct (property, cause) pairs the drop report lists.

The corpus's worst page has ~25; the cap keeps the report readable and the buffer on the stack, and the log's `total` still counts past it so the header never understates the number.

---

<a id="hl_font_max_sheets"></a>

### `HL_FONT_MAX_SHEETS`

`macro` | [src/freedom.c:692](../../src/freedom.c#L692)

```c
#define HL_FONT_MAX_SHEETS
```

@font-face stash for one headless render (spec/webfont.md b3b): the served extern sheets retained via the tab css sink, freed right after the font pass.

Same 16-sheet / 2 MiB bounds as the GUI stash (anti-DoS).

---

<a id="hl_font_max_bytes"></a>

### `HL_FONT_MAX_BYTES`

`macro` | [src/freedom.c:693](../../src/freedom.c#L693)

```c
#define HL_FONT_MAX_BYTES
```

---

<a id="hl_js_nav_max"></a>

### `HL_JS_NAV_MAX`

`macro` | [src/freedom.c:1125](../../src/freedom.c#L1125)

```c
#define HL_JS_NAV_MAX
```

Anti-loop cap on JS-requested navigations followed headless (mirrors the GUI's JS_NAV_MAX): a hostile page cannot chain the renderer through endless hops.

*Calls:* [`csp_headers_inline_attr_ok`](include.csp.h.md#csp_headers_inline_attr_ok), [`dl_is_text`](include.download.h.md#dl_is_text), [`hb_is_allowlisted`](include.hostblock.h.md#hb_is_allowlisted), [`nr_realm_allows_http`](include.net_realm.h.md#nr_realm_allows_http), [`nr_realm_name`](include.net_realm.h.md#nr_realm_name), [`pt_elapsed_us`](include.perf_trace.h.md#pt_elapsed_us), [`pt_record`](include.perf_trace.h.md#pt_record), [`rp_host_of`](include.request_policy.h.md#rp_host_of), [`sf_document_url`](include.secure_fetch.h.md#sf_document_url), [`sf_response_free`](include.secure_fetch.h.md#sf_response_free), [`ti_should_impersonate`](include.tls_impersonate.h.md#ti_should_impersonate), [`wxs_name`](include.webext_store.h.md#wxs_name) and 11 more

---
