# `gui/bui_load.c`

> Source: [gui/bui_load.c:1](../../gui/bui_load.c#L1) | language `c` | coverage 59.0% | [API index](../index.md)

## Contents

- **Functions:** [`build_file_origin`](#build_file_origin), [`build_host_filter`](#build_host_filter), [`build_js_filter`](#build_js_filter), [`build_impersonate_optin`](#build_impersonate_optin), [`freedom_write_dir`](#freedom_write_dir), [`host_list_edit`](#host_list_edit), [`host_list_ensure`](#host_list_ensure), [`site_trusted`](#site_trusted), [`site_trust`](#site_trust), [`page_listable_host`](#page_listable_host), [`add_current_host_to_list`](#add_current_host_to_list), [`load_favorites`](#load_favorites), [`omni_refresh`](#omni_refresh), [`profile_sync`](#profile_sync), [`remember_visit`](#remember_visit), [`bookmark_star_state`](#bookmark_star_state), [`proxy`](#proxy), [`init_net_config`](#init_net_config), [`is_https_url`](#is_https_url), [`host_from_url`](#host_from_url), [`input_is_editable`](#input_is_editable), [`free_images`](#free_images), [`find_bg_image`](#find_bg_image), [`set_packed_rgba`](#set_packed_rgba), [`image_min_width`](#image_min_width), [`image_display_size`](#image_display_size), [`placeholder_display_size`](#placeholder_display_size), [`rebuild_inputs`](#rebuild_inputs), [`refresh_inputs`](#refresh_inputs), [`find_input_state`](#find_input_state), [`set_doc`](#set_doc), [`clear_doc`](#clear_doc), [`load_requests_reset`](#load_requests_reset), [`set_cache`](#set_cache), [`img_css_w`](#img_css_w), [`img_css_h`](#img_css_h), [`surface_from_pixels`](#surface_from_pixels), [`bui_picture_ratio_only`](#bui_picture_ratio_only), [`fetch_follow_navigable`](#fetch_follow_navigable), [`fetch_post_navigable`](#fetch_post_navigable), [`page_host_allowlisted`](#page_host_allowlisted), [`ui_set_operator_insecure`](#ui_set_operator_insecure), [`apply_operator_override`](#apply_operator_override), [`net_ctx_lock`](#net_ctx_lock), [`net_ctx_unlock`](#net_ctx_unlock), [`net_host_refused`](#net_host_refused), [`gui_subresource_fetch`](#gui_subresource_fetch), [`gui_ext_fetch`](#gui_ext_fetch), [`gui_net_ctx_free`](#gui_net_ctx_free), [`gui_net_ctx_new`](#gui_net_ctx_new), [`gui_net_ctx_retire`](#gui_net_ctx_retire), [`gui_async_fetch`](#gui_async_fetch), [`hb_is_allowlisted`](#hb_is_allowlisted), [`gui_image_fetch`](#gui_image_fetch), [`gui_image_fetch_bg`](#gui_image_fetch_bg), [`proceed`](#proceed), [`prepare_fetch`](#prepare_fetch)
- **Macros:** [`_GNU_SOURCE`](#_gnu_source), [`EXT_INITIATOR`](#ext_initiator), [`SUB_REDIRECT`](#sub_redirect)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_gui_bui_load_c__host_list_edit(["host_list_edit"])
    n_gui_bui_load_c__freedom_write_dir(["freedom_write_dir"])
    n_gui_bui_load_c__host_list_ensure(["host_list_ensure"])
    n_gui_bui_load_c__hb_is_allowlisted(["hb_is_allowlisted"])
    n_gui_bui_load_c__site_trusted(["site_trusted"])
    n_gui_bui_load_c__site_trust(["site_trust"])
    n_gui_bui_load_c__add_current_host_to_list(["add_current_host_to_list"])
    n_gui_bui_load_c__host_from_url(["host_from_url"])
    n_gui_bui_load_c__is_https_url(["is_https_url"])
    n_gui_bui_load_c__image_display_size(["image_display_size"])
    n_gui_bui_load_c__image_min_width(["image_min_width"])
    n_gui_bui_load_c__refresh_inputs(["refresh_inputs"])
    n_gui_bui_load_c__rebuild_inputs(["rebuild_inputs"])
    n_gui_bui_load_c__clear_doc(["clear_doc"])
    n_gui_bui_load_c__free_images(["free_images"])
    n_gui_bui_load_c__set_doc(["set_doc"])
    n_gui_bui_load_c__set_cache(["set_cache"])
    n_gui_bui_load_c__load_requests_reset(["load_requests_reset"])
    n_gui_bui_load_c__page_host_allowlisted(["page_host_allowlisted"])
    n_gui_bui_load_c__EXT_INITIATOR(["EXT_INITIATOR"])
    n_gui_bui_load_c__apply_operator_override(["apply_operator_override"])
    n_gui_bui_load_c__gui_net_ctx_new(["gui_net_ctx_new"])
    n_gui_bui_load_c__prepare_fetch(["prepare_fetch"])
    n_gui_bui_load_c___GNU_SOURCE(["_GNU_SOURCE"])
    n_gui_bui_shared_h__read_file["bui_shared.read_file"]
    n_gui_bui_load_c__build_file_origin(["build_file_origin"])
    n_src_url_c__url_is_file["url.url_is_file"]
    n_src_hostedit_c__he_make_line["hostedit.he_make_line"]
    n_gui_bui_shared_h__now_ms["bui_shared.now_ms"]
    n_src_browser_c__browser_set_status["browser.browser_set_status"]
    n_gui_bui_load_c__host_list_edit --> n_gui_bui_load_c__freedom_write_dir
    n_gui_bui_load_c__host_list_ensure --> n_gui_bui_load_c__hb_is_allowlisted
    n_gui_bui_load_c__host_list_ensure --> n_gui_bui_load_c__host_list_edit
    n_gui_bui_load_c__site_trusted --> n_gui_bui_load_c__hb_is_allowlisted
    n_gui_bui_load_c__site_trust --> n_gui_bui_load_c__host_list_edit
    n_gui_bui_load_c__site_trust --> n_gui_bui_load_c__host_list_ensure
    n_gui_bui_load_c__add_current_host_to_list --> n_gui_bui_load_c__host_list_edit
    n_gui_bui_load_c__host_from_url --> n_gui_bui_load_c__is_https_url
    n_gui_bui_load_c__image_display_size --> n_gui_bui_load_c__image_min_width
    n_gui_bui_load_c__refresh_inputs --> n_gui_bui_load_c__rebuild_inputs
    n_gui_bui_load_c__clear_doc --> n_gui_bui_load_c__free_images
    n_gui_bui_load_c__clear_doc --> n_gui_bui_load_c__set_doc
    n_gui_bui_load_c__set_cache --> n_gui_bui_load_c__load_requests_reset
    n_gui_bui_load_c__page_host_allowlisted --> n_gui_bui_load_c__hb_is_allowlisted
    n_gui_bui_load_c__EXT_INITIATOR --> n_gui_bui_load_c__apply_operator_override
    n_gui_bui_load_c__gui_net_ctx_new --> n_gui_bui_load_c__page_host_allowlisted
    n_gui_bui_load_c__prepare_fetch --> n_gui_bui_load_c__apply_operator_override
    n_gui_bui_load_c__prepare_fetch --> n_gui_bui_load_c__hb_is_allowlisted
    n_gui_bui_load_c__prepare_fetch --> n_gui_bui_load_c__host_from_url
    n_gui_bui_load_c___GNU_SOURCE -.-> n_gui_bui_shared_h__read_file
    n_gui_bui_load_c__build_file_origin -.-> n_src_url_c__url_is_file
    n_gui_bui_load_c__host_list_edit -.-> n_src_hostedit_c__he_make_line
    n_gui_bui_load_c__site_trust -.-> n_gui_bui_shared_h__now_ms
    n_gui_bui_load_c__site_trust -.-> n_src_browser_c__browser_set_status
```

## Functions

<a id="build_file_origin"></a>

### `build_file_origin`

`function` | [gui/bui_load.c:53](../../gui/bui_load.c#L53)

```c
int build_file_origin(const char *path_or_url, char *out, size_t outsz)
```

Builds a "file:///<canonical absolute path>" origin from a local path (or passes through a file:// URL's path). realpath canonicalizes; on failure (file gone, too long) returns 0 and the caller proceeds with no origin (local images then simply do not resolve).

This origin makes a local page "act like https": relative references and images resolve against it, confined to its own directory.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path_or_url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`url_is_file`](src.url.c.md#url_is_file)

---

<a id="build_host_filter"></a>

### `build_host_filter`

`function` | [gui/bui_load.c:67](../../gui/bui_load.c#L67)

```c
hb_set *build_host_filter(void)
```

Builds the host filter from the user's .conf lists.

Privacy by Default: block.conf (a /etc/hosts-format blocklist) blocks trackers/ads and their subdomains; allow.conf re-enables specific (sub)domains and wins over the blocklist. Directories are tried in order -- $FREEDOM_HOSTS_DIR, then ~/.config/freedom, then the lists shipped with the binary (host_conf) -- and each that exists is loaded cumulatively. Returns NULL only on OOM (hb_check then treats every host as allowed).

**Returns:** `hb_set *`

---

<a id="build_js_filter"></a>

### `build_js_filter`

`function` | [gui/bui_load.c:83](../../gui/bui_load.c#L83)

```c
hb_set *build_js_filter(void)
```

**Returns:** `hb_set *`

---

<a id="build_impersonate_optin"></a>

### `build_impersonate_optin`

`function` | [gui/bui_load.c:86](../../gui/bui_load.c#L86)

```c
int build_impersonate_optin(void)
```

No impersonate.conf: third signal is the user flag (FREEDOM_IMPERSONATE=1). allow.conf AND js.conf AND this flag => TLS blend.

Default 0 = hardened fallback.

**Returns:** `int`

---

<a id="freedom_write_dir"></a>

### `freedom_write_dir`

`function` | [gui/bui_load.c:95](../../gui/bui_load.c#L95)

```c
int freedom_write_dir(char *out, size_t cap)
```

The writable Freedom config dir: $FREEDOM_HOSTS_DIR if set, else ~/.config/freedom (created if absent).

Returns 0 on success. Mirrors the read search path so an edit lands where build_host_filter/build_js_filter will read it back.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`host_list_edit`](#host_list_edit)

---

<a id="host_list_edit"></a>

### `host_list_edit`

`function` | [gui/bui_load.c:217](../../gui/bui_load.c#L217)

```c
int host_list_edit(browser_window *w, int sel, const char *host, int add)
```

Adds host to one of the lists, or takes it out of it, and reloads the filter.

A host a read-only list still carries after that is taken out with "!host" (spec/hostblock.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `add` | `int` |  |  |

**Returns:** `int`

*Calls:* [`freedom_write_dir`](#freedom_write_dir), [`he_make_line`](src.hostedit.c.md#he_make_line)

*Called by:* [`add_current_host_to_list`](#add_current_host_to_list), [`host_list_ensure`](#host_list_ensure), [`site_trust`](#site_trust)

---

<a id="host_list_ensure"></a>

### `host_list_ensure`

`function` | [gui/bui_load.c:236](../../gui/bui_load.c#L236)

```c
int host_list_ensure(browser_window *w, int sel, const char *host, int *added)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `added` | `int *` |  |  |

**Returns:** `int`

*Calls:* [`hb_is_allowlisted`](#hb_is_allowlisted), [`host_list_edit`](#host_list_edit)

*Called by:* [`site_trust`](#site_trust)

---

<a id="site_trusted"></a>

### `site_trusted`

`function` | [gui/bui_load.c:243](../../gui/bui_load.c#L243)

```c
int site_trusted(const browser_window *w, const char *host)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`hb_is_allowlisted`](#hb_is_allowlisted)

---

<a id="site_trust"></a>

### `site_trust`

`function` | [gui/bui_load.c:258](../../gui/bui_load.c#L258)

```c
int site_trust(browser_window *w, const char *host, int on)
```

Puts host on both lists, or takes it off both, and says so in the status line.

Both or neither: 0 and nothing changed when a list cannot be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`site_trust`](#site_trust) (gui/bui_shared.h:146).

*Calls:* [`host_list_edit`](#host_list_edit), [`host_list_ensure`](#host_list_ensure), [`now_ms`](gui.bui_shared.h.md#now_ms), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="page_listable_host"></a>

### `page_listable_host`

`function` | [gui/bui_load.c:274](../../gui/bui_load.c#L274)

```c
int page_listable_host(const browser_window *w, char *host, size_t cap)
```

The host of the page when the site lists accept it; 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`page_listable_host`](#page_listable_host) (gui/bui_shared.h:142).

*Calls:* [`he_make_line`](src.hostedit.c.md#he_make_line)

---

<a id="add_current_host_to_list"></a>

### `add_current_host_to_list`

`function` | [gui/bui_load.c:315](../../gui/bui_load.c#L315)

```c
int add_current_host_to_list(browser_window *w, int sel)
```

Appends the current page's host to one of the user's .conf lists (block/allow/js), then reloads the in-memory filter so it applies.

Feedback goes through the status toast.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |

**Returns:** `int`

*Calls:* [`host_list_edit`](#host_list_edit), [`now_ms`](gui.bui_shared.h.md#now_ms), [`render_current`](gui.bui_shared.h.md#render_current), [`browser_set_status`](src.browser.c.md#browser_set_status)

---

<a id="load_favorites"></a>

### `load_favorites`

`function` | [gui/bui_load.c:348](../../gui/bui_load.c#L348)

```c
void load_favorites(browser_window *w)
```

Concatenates the allow.conf bodies along the same search path build_host_filter uses into one string: the omnibox "favorites".

Frees any previous value. Best-effort (a missing/oversized file is skipped); on OOM favorites stays NULL (no suggestions).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`read_file`](gui.bui_shared.h.md#read_file), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="omni_refresh"></a>

### `omni_refresh`

`function` | [gui/bui_load.c:385](../../gui/bui_load.c#L385)

```c
void omni_refresh(browser_window *w)
```

Recomputes the omnibox autocomplete suggestions for the current URL-bar text.

Shown only while the URL bar is focused and something is typed; otherwise cleared. Pure matching: the user's own bookmarks/history first (prefs_suggest), then the allow.conf favorites (he_suggest), deduplicated; no I/O.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="profile_sync"></a>

### `profile_sync`

`function` | [gui/bui_load.c:423](../../gui/bui_load.c#L423)

```c
void profile_sync(browser_window *w)
```

Mirrors the session's persistable choices into w->prefs and seals them to disk.

Called after any preference change; with a read-only profile (absent config dir, foreign/corrupt prefs.bin) it is memory-only, so the session still works.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`profile_save`](src.profile.c.md#profile_save)

---

<a id="remember_visit"></a>

### `remember_visit`

`function` | [gui/bui_load.c:440](../../gui/bui_load.c#L440)

```c
void remember_visit(browser_window *w, const char *url)
```

Records a committed navigation in the persistent history (dedup + cap live in prefs).

Opt-out via the "Remember history" toggle; internal pages are never recorded. Only URLs that already passed the pre-fetch gates reach this.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Calls:* [`strncmp`](src.css_color.c.md#strncmp), [`prefs_history_add`](src.prefs.c.md#prefs_history_add), [`profile_save`](src.profile.c.md#profile_save)

---

<a id="bookmark_star_state"></a>

### `bookmark_star_state`

`function` | [gui/bui_load.c:449](../../gui/bui_load.c#L449)

```c
int bookmark_star_state(const browser_window *w)
```

The pill's bookmark star: 0 hidden (nothing to bookmark: start page, about:), 1 the page is not bookmarked, 2 it is (spec/chrome_layout.md, tanda 102).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`bm_find_url`](src.bookmarks.c.md#bm_find_url)

---

<a id="proxy"></a>

### `proxy`

`function` | [gui/bui_load.c:469](../../gui/bui_load.c#L469)

```c
* and enable each proxy ("1" => the default port);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `port` | `"1" => the default` |  |  |

**Returns:** `* and enable each`

*Called by:* [`EXIT_USAGE`](src.freedom.c.md#exit_usage)

---

<a id="init_net_config"></a>

### `init_net_config`

`function` | [gui/bui_load.c:472](../../gui/bui_load.c#L472)

```c
void init_net_config(browser_window *w)
```

Builds the Tor/I2P routing config from the environment (Privacy by Default: opt-in, everything off unless explicitly enabled).

FREEDOM_TOR_PROXY / FREEDOM_I2P_PROXY set and enable each proxy ("1" => the default port); FREEDOM_TORIFY_CLEARNET=1 routes ordinary clearnet through Tor too. The addresses are always seeded with the defaults so the menu toggles work even when the env vars are absent.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="is_https_url"></a>

### `is_https_url`

`function` | [gui/bui_load.c:482](../../gui/bui_load.c#L482)

```c
int is_https_url(const char *s)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Calls:* [`strncmp`](src.css_color.c.md#strncmp)

*Called by:* [`host_from_url`](#host_from_url)

---

<a id="host_from_url"></a>

### `host_from_url`

`function` | [gui/bui_load.c:497](../../gui/bui_load.c#L497)

```c
int host_from_url(const char *url, char *out, size_t outsz)
```

Extract hostname from https://host[:port][/path].

Returns 0 on parse failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`is_https_url`](#is_https_url), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`prepare_fetch`](#prepare_fetch)

---

<a id="input_is_editable"></a>

### `input_is_editable`

`function` | [gui/bui_load.c:524](../../gui/bui_load.c#L524)

```c
int input_is_editable(int input_type)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `int`

---

<a id="free_images"></a>

### `free_images`

`function` | [gui/bui_load.c:538](../../gui/bui_load.c#L538)

```c
void free_images(browser_window *w)
```

Releases the decoded image surfaces of the current page and the array.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clear_doc`](#clear_doc)

---

<a id="find_bg_image"></a>

### `find_bg_image`

`function` `const` | [gui/bui_load.c:577](../../gui/bui_load.c#L577)

```c
const ui_bg_image *find_bg_image(const browser_window *w, const char *url)
```

The decoded background-image for url (a box's bg_image_url), or NULL when it has none (unset / blocked / failed -- the caller paints as if there were no background-image).

Matches by URL content, not box identity; see find_image.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `ui_bg_image *`

---

<a id="set_packed_rgba"></a>

### `set_packed_rgba`

`function` | [gui/bui_load.c:590](../../gui/bui_load.c#L590)

```c
void set_packed_rgba(cairo_t *cr, int col)
```

Sets a packed author color whose bits 24..30 carry its transparency (cv_parse_color_t7): an opaque color is exactly set_rgb.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `col` | `int` |  |  |

*Calls:* [`rgb_from_packed`](gui.bui_theme.c.md#rgb_from_packed)

---

<a id="image_min_width"></a>

### `image_min_width`

`function` | [gui/bui_load.c:605](../../gui/bui_load.c#L605)

```c
double image_min_width(const rd_doc *doc, const rd_block *blk)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `blk` | `rd_block *` |  |  |

**Returns:** `double`

*Called by:* [`image_display_size`](#image_display_size)

---

<a id="image_display_size"></a>

### `image_display_size`

`function` | [gui/bui_load.c:618](../../gui/bui_load.c#L618)

```c
int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh)
```

its own min-width in px, 0 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`image_display_size`](#image_display_size) (gui/bui_shared.h:175).

*Calls:* [`image_min_width`](#image_min_width), [`find_image`](gui.bui_shared.h.md#find_image), [`ratio`](src.shims.svg_dom.js.md#ratio)

---

<a id="placeholder_display_size"></a>

### `placeholder_display_size`

`function` | [gui/bui_load.c:709](../../gui/bui_load.c#L709)

```c
int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

**Returns:** `int`

*Calls:* [`image_is_alt_text`](gui.bui_shared.h.md#image_is_alt_text)

---

<a id="rebuild_inputs"></a>

### `rebuild_inputs`

`function` | [gui/bui_load.c:743](../../gui/bui_load.c#L743)

```c
void rebuild_inputs(browser_window *w)
```

Builds the live editable state for the current doc: one entry per editable control, seeded with its declared value.

Aliases the doc blocks (not owned).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`tf_set`](src.textfield.c.md#tf_set)

*Called by:* [`refresh_inputs`](#refresh_inputs)

---

<a id="refresh_inputs"></a>

### `refresh_inputs`

`function` | [gui/bui_load.c:775](../../gui/bui_load.c#L775)

```c
void refresh_inputs(browser_window *w, const rd_doc *old_doc)
```

The controls of a document a script rebuilt.

A text field is the user's while an event carrying its text is still on the way, or while the page left its value alone; otherwise the page's value stands. Focus and caret stay where they were (spec/input_queue.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `old_doc` | `rd_doc *` |  |  |

*Calls:* [`rebuild_inputs`](#rebuild_inputs), [`field_states_free`](gui.bui_shared.h.md#field_states_free), [`files_move`](gui.bui_shared.h.md#files_move)

---

<a id="find_input_state"></a>

### `find_input_state`

`function` | [gui/bui_load.c:813](../../gui/bui_load.c#L813)

```c
ui_input_state *find_input_state(browser_window *w, const rd_block *blk)
```

The live state for a given doc block, or NULL when it has none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |

**Returns:** `ui_input_state *`

---

<a id="set_doc"></a>

### `set_doc`

`function` | [gui/bui_load.c:821](../../gui/bui_load.c#L821)

```c
void set_doc(browser_window *w, rd_doc *d)
```

The ONE way the window's document changes: every reassignment advances doc_serial, which the retained layout's key holds (spec/exact_key.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `d` | `rd_doc *` |  |  |

*Calls:* [`motion_document`](gui.bui_shared.h.md#motion_document)

*Called by:* [`clear_doc`](#clear_doc)

---

<a id="clear_doc"></a>

### `clear_doc`

`function` | [gui/bui_load.c:829](../../gui/bui_load.c#L829)

```c
void clear_doc(browser_window *w)
```

Releases the structured render of the previous page (text mode resumes).

The hovered link and the live form controls alias the doc, so they are cleared too.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Calls:* [`free_images`](#free_images), [`set_doc`](#set_doc), [`free_bg_images`](gui.bui_shared.h.md#free_bg_images), [`motion_forget`](gui.bui_shared.h.md#motion_forget), [`pagemenu_close`](gui.bui_shared.h.md#pagemenu_close), [`select_close`](gui.bui_shared.h.md#select_close), [`textsel_free`](gui.bui_shared.h.md#textsel_free)

---

<a id="load_requests_reset"></a>

### `load_requests_reset`

`function` | [gui/bui_load.c:843](../../gui/bui_load.c#L843)

```c
void load_requests_reset(browser_window *w)
```

Drops what a load script asked for that the window has not applied yet.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`set_cache`](#set_cache)

---

<a id="set_cache"></a>

### `set_cache`

`function` | [gui/bui_load.c:851](../../gui/bui_load.c#L851)

```c
void set_cache(browser_window *w, char *html, size_t len, const char *top)
```

Replaces the cached page source.

Takes ownership of html; copies top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `top` | `char *` |  |  |

*Calls:* [`load_requests_reset`](#load_requests_reset), [`rqm_rp_from_html`](src.req_meta.c.md#rqm_rp_from_html)

---

<a id="img_css_w"></a>

### `img_css_w`

`function` | [gui/bui_load.c:871](../../gui/bui_load.c#L871)

```c
uint32_t img_css_w(const tab_image *img)
```

A decoded image's size in CSS px: its pixel size over its density.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `uint32_t`

---

<a id="img_css_h"></a>

### `img_css_h`

`function` | [gui/bui_load.c:872](../../gui/bui_load.c#L872)

```c
uint32_t img_css_h(const tab_image *img)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `uint32_t`

---

<a id="surface_from_pixels"></a>

### `surface_from_pixels`

`function` | [gui/bui_load.c:877](../../gui/bui_load.c#L877)

```c
cairo_surface_t *surface_from_pixels(const tab_image *img)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `cairo_surface_t *`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="bui_picture_ratio_only"></a>

### `bui_picture_ratio_only`

`function` | [gui/bui_load.c:904](../../gui/bui_load.c#L904)

```c
int bui_picture_ratio_only(cairo_surface_t *s)
```

1 for the surface of an image with proportions but no size of its own (bui_load.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cairo_surface_t *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`bui_picture_ratio_only`](#bui_picture_ratio_only) (gui/browser_ui_internal.h:228).

---

<a id="fetch_follow_navigable"></a>

### `fetch_follow_navigable`

`function` | [gui/bui_load.c:941](../../gui/bui_load.c#L941)

```c
sf_status fetch_follow_navigable(const char *url, sf_config *cfg, sf_response *out, int *downgraded, int allowlisted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `out` | `sf_response *` |  |  |
| `downgraded` | `int *` |  |  |
| `allowlisted` | `int` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_get_follow_navigable`](src.secure_fetch.c.md#sf_get_follow_navigable)

---

<a id="fetch_post_navigable"></a>

### `fetch_post_navigable`

`function` | [gui/bui_load.c:947](../../gui/bui_load.c#L947)

```c
sf_status fetch_post_navigable(const char *url, sf_config *cfg, const void *body, size_t body_len, const char *content_type, sf_response *out, int *downgraded, int allowlisted)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |
| `out` | `sf_response *` |  |  |
| `downgraded` | `int *` |  |  |
| `allowlisted` | `int` |  |  |

**Returns:** `sf_status`

*Calls:* [`sf_post_navigable`](src.secure_fetch.c.md#sf_post_navigable)

---

<a id="page_host_allowlisted"></a>

### `page_host_allowlisted`

`function` | [gui/bui_load.c:971](../../gui/bui_load.c#L971)

```c
int page_host_allowlisted(const browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Calls:* [`hb_is_allowlisted`](#hb_is_allowlisted), [`page_policy_host`](gui.bui_shared.h.md#page_policy_host)

*Called by:* [`gui_net_ctx_new`](#gui_net_ctx_new)

---

<a id="ui_set_operator_insecure"></a>

### `ui_set_operator_insecure`

`function` | [gui/bui_load.c:980](../../gui/bui_load.c#L980)

```c
void ui_set_operator_insecure(int on)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `on` | `int` |  |  |

*Called by:* [`main`](src.freedom.c.md#main)

---

<a id="apply_operator_override"></a>

### `apply_operator_override`

`function` | [gui/bui_load.c:981](../../gui/bui_load.c#L981)

```c
void apply_operator_override(sf_config *cfg)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cfg` | `sf_config *` |  |  |

*Called by:* [`EXT_INITIATOR`](#ext_initiator), [`prepare_fetch`](#prepare_fetch)

---

<a id="net_ctx_lock"></a>

### `net_ctx_lock`

`function` | [gui/bui_load.c:1023](../../gui/bui_load.c#L1023)

```c
void net_ctx_lock(browser_window *w)
```

the window is gone (under g_net_mu)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="net_ctx_unlock"></a>

### `net_ctx_unlock`

`function` | [gui/bui_load.c:1024](../../gui/bui_load.c#L1024)

```c
void net_ctx_unlock(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="net_host_refused"></a>

### `net_host_refused`

`function` | [gui/bui_load.c:1026](../../gui/bui_load.c#L1026)

```c
int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted)
```

1 when the user's block list refuses url (see ext_hdr_ask), or the asker is gone.

Any thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `alive` | `int *` |  |  |
| `url` | `char *` |  |  |
| `page_trusted` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`net_host_refused`](#net_host_refused) (gui/bui_shared.h:289).

*Calls:* [`hb_check`](src.hostblock.c.md#hb_check), [`hb_check_subresource`](src.hostblock.c.md#hb_check_subresource)

---

<a id="gui_subresource_fetch"></a>

### `gui_subresource_fetch`

`function` | [gui/bui_load.c:1367](../../gui/bui_load.c#L1367)

```c
int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_body_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="gui_ext_fetch"></a>

### `gui_ext_fetch`

`function` | [gui/bui_load.c:1378](../../gui/bui_load.c#L1378)

```c
int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *me...
```

xh_net.fetch: a background asks, on its own thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vw` | `void *` |  |  |
| `page` | `char *` |  |  |
| `void` | `int (*stop)( *)` |  |  |
| `stop_ctx` | `void *` |  |  |
| `me` | `char * ...` |  |  |

**Returns:** `int`

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="gui_net_ctx_free"></a>

### `gui_net_ctx_free`

`function` | [gui/bui_load.c:1390](../../gui/bui_load.c#L1390)

```c
void gui_net_ctx_free(void *p)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

---

<a id="gui_net_ctx_new"></a>

### `gui_net_ctx_new`

`function` | [gui/bui_load.c:1397](../../gui/bui_load.c#L1397)

```c
gui_net_ctx *gui_net_ctx_new(browser_window *w)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `gui_net_ctx *`

*Calls:* [`page_host_allowlisted`](#page_host_allowlisted), [`page_trusted`](gui.bui_shared.h.md#page_trusted)

---

<a id="gui_net_ctx_retire"></a>

### `gui_net_ctx_retire`

`function` | [gui/bui_load.c:1412](../../gui/bui_load.c#L1412)

```c
void gui_net_ctx_retire(gui_net_ctx *c)
```

GUI thread: the page is leaving; requests still in flight are on their own from now on.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `gui_net_ctx *` |  |  |

---

<a id="gui_async_fetch"></a>

### `gui_async_fetch`

`function` | [gui/bui_load.c:1419](../../gui/bui_load.c#L1419)

```c
int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_body_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="hb_is_allowlisted"></a>

### `hb_is_allowlisted`

`function` | [gui/bui_load.c:1456](../../gui/bui_load.c#L1456)

```c
&& hb_is_allowlisted(w->hosts, phost) && hb_is_allowlisted(w->js_hosts, phost);
```

1 iff a domain suffix of host is explicitly on the allowlist (covers subdomains), else 0.

Distinct from hb_check: this reports an EXPLICIT allowlist entry, not the "allowed because nothing blocks it" default. The orchestrator uses it as the user's sovereign per-host override -- e.g. to navigate a site below Freedom's TLS standard. s/host NULL, empty, or longer than 253 chars => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `hosts` | `w->` |  |  |

**Returns:** `&&`

> **Inherited:** Documentation from [`hb_is_allowlisted`](#hb_is_allowlisted) (include/hostblock.h:76).

*Called by:* [`host_list_ensure`](#host_list_ensure), [`page_host_allowlisted`](#page_host_allowlisted), [`prepare_fetch`](#prepare_fetch), [`site_trusted`](#site_trusted)

---

<a id="gui_image_fetch"></a>

### `gui_image_fetch`

`function` | [gui/bui_load.c:1472](../../gui/bui_load.c#L1472)

```c
int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_len, char **out_ctype)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="gui_image_fetch_bg"></a>

### `gui_image_fetch_bg`

`function` | [gui/bui_load.c:1485](../../gui/bui_load.c#L1485)

```c
int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_len, char **out_ctype)
```

The same fetch for the page's image_loader threads: a gui_net_ctx names the page.

A local page's images are files, confined to its directory by rd_build.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

*Calls:* [`read_file_bounded`](gui.bui_shared.h.md#read_file_bounded), [`url_is_file`](src.url.c.md#url_is_file)

---

<a id="proceed"></a>

### `proceed`

`function` | [gui/bui_load.c:1502](../../gui/bui_load.c#L1502)

```c
* may proceed (cfg and pr->allowlisted are then set);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `set` | `cfg and pr->allowlisted are then` |  |  |

**Returns:** `* may`

---

<a id="prepare_fetch"></a>

### `prepare_fetch`

`function` | [gui/bui_load.c:1505](../../gui/bui_load.c#L1505)

```c
int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr)
```

Builds cfg for url and applies the pre-fetch gates.

Returns nonzero when the fetch may proceed (cfg and pr->allowlisted are then set); returns 0 when the request is blocked, with pr->err holding the user-facing reason (host filter or realm fail- closed). Pure orchestration over already-tested validators (hostblock, net_realm).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `pr` | `fetch_prep *` |  |  |

**Returns:** `int`

*Calls:* [`apply_operator_override`](#apply_operator_override), [`hb_is_allowlisted`](#hb_is_allowlisted), [`host_from_url`](#host_from_url), [`apply_auth`](gui.bui_shared.h.md#apply_auth), [`hb_check`](src.hostblock.c.md#hb_check), [`nr_classify_url`](src.net_realm.c.md#nr_classify_url), [`wxs_net_decide`](src.webext_store.c.md#wxs_net_decide)

---

## Macros

<a id="_gnu_source"></a>

### `_GNU_SOURCE`

`macro` | [gui/bui_load.c:6](../../gui/bui_load.c#L6)

```c
#define _GNU_SOURCE
```

*Calls:* [`read_file`](gui.bui_shared.h.md#read_file)

---

<a id="ext_initiator"></a>

### `EXT_INITIATOR`

`macro` | [gui/bui_load.c:1080](../../gui/bui_load.c#L1080)

```c
#define EXT_INITIATOR
```

The initiator of an extension's own requests: a name that is never local nor anyone's site, so the private network stays closed, and no server learns which extension asks.

*Calls:* [`apply_operator_override`](#apply_operator_override), [`ext_page_index`](gui.bui_shared.h.md#ext_page_index), [`hb_check_subresource`](src.hostblock.c.md#hb_check_subresource), [`ln_resolve`](src.link_nav.c.md#ln_resolve), [`sf_config_default`](src.secure_fetch.c.md#sf_config_default), [`memcpy`](src.wamr_glue.c.md#memcpy), [`wxs_host_allowed`](src.webext_store.c.md#wxs_host_allowed)

---

<a id="sub_redirect"></a>

### `SUB_REDIRECT`

`macro` | [gui/bui_load.c:1199](../../gui/bui_load.c#L1199)

```c
#define SUB_REDIRECT
```

*Calls:* [`ext_request_done`](gui.bui_shared.h.md#ext_request_done), [`ext_request_file`](gui.bui_shared.h.md#ext_request_file), [`strncmp`](src.css_color.c.md#strncmp)

---
