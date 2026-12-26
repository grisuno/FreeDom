# `src/shims/url_pattern.js`

> Source: [src/shims/url_pattern.js:1](../../src/shims/url_pattern.js#L1) | language `js` | coverage 25.0% | [API index](../index.md)

URL Pattern (spec/js_web.md 9): pathname-to-regexp syntax per URL component.

## Contents

- **Classes:** [`URLPattern`](#urlpattern)
- **Functions:** [`compile`](#compile), [`mod`](#mod), [`split`](#split)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_shims_url_pattern_js__compile(["compile"])
    n_src_shims_url_pattern_js__mod(["mod"])
    n_src_shims_url_pattern_js__URLPattern_constructor(["URLPattern.constructor"])
    n_src_shims_url_pattern_js__split(["split"])
    n_src_file_grant_c__token["file_grant.token"]
    n_src_shims_perf_js__flush["perf.flush"]
    n_src_shims_web_audio_js__bad["web_audio.bad"]
    n_src_js_webgl_c__exec["js_webgl.exec"]
    n_src_shims_url_pattern_js__URLPattern_test(["URLPattern.test"])
    n_src_shims_url_pattern_js__compile --> n_src_shims_url_pattern_js__mod
    n_src_shims_url_pattern_js__URLPattern_constructor --> n_src_shims_url_pattern_js__compile
    n_src_shims_url_pattern_js__URLPattern_constructor --> n_src_shims_url_pattern_js__split
    n_src_shims_url_pattern_js__compile -.-> n_src_file_grant_c__token
    n_src_shims_url_pattern_js__compile -.-> n_src_shims_perf_js__flush
    n_src_shims_url_pattern_js__compile -.-> n_src_shims_web_audio_js__bad
    n_src_shims_url_pattern_js__split -.-> n_src_js_webgl_c__exec
    n_src_shims_url_pattern_js__URLPattern_constructor -.-> n_src_shims_web_audio_js__bad
    n_src_shims_url_pattern_js__URLPattern_test -.-> n_src_js_webgl_c__exec
```

## Classes

<a id="urlpattern"></a>

### `URLPattern`

`class` | [src/shims/url_pattern.js:45](../../src/shims/url_pattern.js#L45)

```javascript
class URLPattern
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`constructor`](#urlpattern-constructor) | method |  |
| [`test`](#urlpattern-test) | method |  |
| [`hasRegExpGroups`](#urlpattern-hasregexpgroups) | method |  |

<a id="urlpattern-constructor"></a>

#### `URLPattern.constructor`

`method` | [src/shims/url_pattern.js:46](../../src/shims/url_pattern.js#L46)

```javascript
constructor(input, base, opts)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input` |  |  |  |
| `base` |  |  |  |
| `opts` |  |  |  |

*Calls:* [`compile`](#compile), [`split`](#split), [`bad`](src.shims.web_audio.js.md#bad)

<a id="urlpattern-test"></a>

#### `URLPattern.test`

`method` | [src/shims/url_pattern.js:58](../../src/shims/url_pattern.js#L58)

```javascript
test(i, b) { return this.#match(i === undefined ? {} : i, b) !== null; } exec(i, b) { return this.#match(i === undefined ? {} : i, b); }
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `i` |  |  |  |
| `b` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec)

<a id="urlpattern-hasregexpgroups"></a>

#### `URLPattern.hasRegExpGroups`

`method` | [src/shims/url_pattern.js:59](../../src/shims/url_pattern.js#L59)

```javascript
get hasRegExpGroups() { const c = V.get(this); return PARTS.some(k => c[k].groups); }
```

**Returns:** `get`

---

## Functions

<a id="compile"></a>

### `compile`

`function` | [src/shims/url_pattern.js:6](../../src/shims/url_pattern.js#L6)

```javascript
function compile(p, part, ic)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` |  |  |  |
| `part` |  |  |  |
| `ic` |  |  |  |

*Calls:* [`token`](src.file_grant.c.md#token), [`flush`](src.shims.perf.js.md#flush), [`mod`](#mod), [`bad`](src.shims.web_audio.js.md#bad)

*Called by:* [`URLPattern.constructor`](#urlpattern-constructor)

---

<a id="mod"></a>

### `mod`

`function` `const` | [src/shims/url_pattern.js:31](../../src/shims/url_pattern.js#L31)

```javascript
const mod = () => /[?*+]/.test(p[i] || '') ? p[i++] : '';
```

*Called by:* [`compile`](#compile)

---

<a id="split"></a>

### `split`

`function` | [src/shims/url_pattern.js:36](../../src/shims/url_pattern.js#L36)

```javascript
function split(s)
```

A pattern written as one string, cut at the component borders outside groups.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` |  |  |  |

*Calls:* [`exec`](src.js_webgl.c.md#exec)

*Called by:* [`URLPattern.constructor`](#urlpattern-constructor)

---
