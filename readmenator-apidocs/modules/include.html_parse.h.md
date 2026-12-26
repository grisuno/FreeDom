# `include/html_parse.h`

> Source: [include/html_parse.h:1](../../include/html_parse.h#L1) | language `h` | coverage 51.9% | [API index](../index.md)

## Contents

- **Structs:** [`hp_config`](#hp_config), [`hp_script`](#hp_script), [`hp_stylesheet`](#hp_stylesheet)
- **Enums:** [`hp_status`](#hp_status)
- **Type Aliases:** [`max_bytes`](#max_bytes), [`hp_document`](#hp_document)
- **Functions:** [`dropped`](#dropped), [`cfg`](#cfg), [`hp_element_count`](#hp_element_count), [`hp_script_count`](#hp_script_count), [`hp_event_handler_count`](#hp_event_handler_count), [`hp_extract_text`](#hp_extract_text), [`hp_get_title`](#hp_get_title), [`hp_line_of`](#hp_line_of), [`src`](#src), [`modules`](#modules), [`hp_free_scripts`](#hp_free_scripts), [`hp_meta_csp`](#hp_meta_csp), [`NULL`](#null), [`hp_free_stylesheets`](#hp_free_stylesheets), [`hp_free`](#hp_free), [`hp_document_free`](#hp_document_free), [`hp_document_root`](#hp_document_root)
- **Macros:** [`HP_DEFAULT_MAX_BYTES`](#hp_default_max_bytes), [`HP_MAX_SCRIPTS`](#hp_max_scripts), [`HP_MAX_STYLESHEETS`](#hp_max_stylesheets)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class hp_status
    <<enum>> hp_status
    class max_bytes
    <<type_alias>> max_bytes
    class hp_config
    <<struct>> hp_config
    class hp_document
    <<type_alias>> hp_document
    class hp_script
    <<struct>> hp_script
    class hp_stylesheet
    <<struct>> hp_stylesheet
```

## Structs

<a id="hp_config"></a>

### `hp_config`

`struct` | [include/html_parse.h:32](../../include/html_parse.h#L32)

```c
typedef struct hp_config
```

---

<a id="hp_script"></a>

### `hp_script`

`struct` | [include/html_parse.h:80](../../include/html_parse.h#L80)

```c
typedef struct hp_script
```

One executable <script>.

Inline: text is a NUL-terminated buffer of `len` bytes (the NUL is not counted in len) and src == NULL. External: src is the RAW, unresolved value of the src attribute (hostile input; the parser never fetches) and text == NULL. Both buffers are owned by the hp_script array.

---

<a id="hp_stylesheet"></a>

### `hp_stylesheet`

`struct` | [include/html_parse.h:134](../../include/html_parse.h#L134)

```c
typedef struct hp_stylesheet
```

One <link rel=stylesheet>: owned NUL-terminated strings. media is NULL when the attribute is absent or empty, else its raw text (spec/html_parse.md).

---

## Enums

<a id="hp_status"></a>

### `hp_status`

`enum` | [include/html_parse.h:22](../../include/html_parse.h#L22)

```c
typedef enum hp_status
```

---

## Type Aliases

<a id="max_bytes"></a>

### `max_bytes`

`type_alias` | [include/html_parse.h:31](../../include/html_parse.h#L31)

```c
typedef struct hp_config { size_t max_bytes;
```

---

<a id="hp_document"></a>

### `hp_document`

`type_alias` | [include/html_parse.h:43](../../include/html_parse.h#L43)

```c
typedef struct hp_document hp_document;
```

Opaque parsed document.

---

## Functions

<a id="dropped"></a>

### `dropped`

`function` | [include/html_parse.h:51](../../include/html_parse.h#L51)

```c
* dropped (not executed). */ #define HP_MAX_SCRIPTS ((size_t)4096) /* Returns a configuration with the secure defaults applied. */ hp_config hp_config_default(void);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `executed` | `not` |  |  |

**Returns:** `*`

---

<a id="cfg"></a>

### `cfg`

`function` | [include/html_parse.h:61](../../include/html_parse.h#L61)

```c
* policy in cfg (cfg == NULL => secure defaults). No script is ever executed. * html == NULL or out == NULL => HP_ERR_NULL_ARG. * On HP_OK, *out is set and must be released with hp_document_free. */ h
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `defaults` | `cfg == NULL => secure` |  |  |

**Returns:** `* policy in`

---

<a id="hp_element_count"></a>

### `hp_element_count`

`function` | [include/html_parse.h:67](../../include/html_parse.h#L67)

```c
size_t hp_element_count(const hp_document *doc);
```

Read-only queries over the (already sanitised) tree.

NULL doc => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

---

<a id="hp_script_count"></a>

### `hp_script_count`

`function` | [include/html_parse.h:68](../../include/html_parse.h#L68)

```c
size_t hp_script_count(const hp_document *doc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

---

<a id="hp_event_handler_count"></a>

### `hp_event_handler_count`

`function` | [include/html_parse.h:69](../../include/html_parse.h#L69)

```c
size_t hp_event_handler_count(const hp_document *doc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `size_t`

---

<a id="hp_extract_text"></a>

### `hp_extract_text`

`function` | [include/html_parse.h:73](../../include/html_parse.h#L73)

```c
char *hp_extract_text(const hp_document *doc, size_t *out_len);
```

Owned, NUL-terminated buffers; release with hp_free. *out_len (optional) excludes the trailing NUL.

Returns NULL on allocation failure or NULL doc.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`main`](gui.freedom_view.c.md#main)

---

<a id="hp_get_title"></a>

### `hp_get_title`

`function` | [include/html_parse.h:74](../../include/html_parse.h#L74)

```c
char *hp_get_title(const hp_document *doc, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`main`](gui.freedom_view.c.md#main)

---

<a id="hp_line_of"></a>

### `hp_line_of`

`function` | [include/html_parse.h:97](../../include/html_parse.h#L97)

```c
size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from);
```

Line (1-based) of the first occurrence of `needle` in `html` at or after byte *from, and *from moves past it, so successive scripts are found in document order.

0 when not found, when needle is empty or on NULL input (*from untouched). Pure; no allocation.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `html` | `char *` |  |  |
| `hlen` | `size_t` |  |  |
| `needle` | `char *` |  |  |
| `nlen` | `size_t` |  |  |
| `from` | `size_t *` |  |  |

**Returns:** `size_t`

---

<a id="src"></a>

### `src`

`function` | [include/html_parse.h:101](../../include/html_parse.h#L101)

```c
* carry their raw src (a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present the content is ignored). A script executes * only when its type is absent/empty or a
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ignored` | `a <script src> with an inline body lists ONLY the src -- * browser rule: when src is present the content is` |  |  |

**Returns:** `* carry their raw`

---

<a id="modules"></a>

### `modules`

`function` | [include/html_parse.h:105](../../include/html_parse.h#L105)

```c
* ES modules (import/export cannot run as a classic script), and template blocks * (text/x-jquery-tmpl, text/html, text/template), whose markup would throw a * SyntaxError if evaluated as JS. Each ent
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `script` | `import/export cannot run as a classic` |  |  |

**Returns:** `* ES`

---

<a id="hp_free_scripts"></a>

### `hp_free_scripts`

`function` | [include/html_parse.h:122](../../include/html_parse.h#L122)

```c
void hp_free_scripts(hp_script *scripts, size_t count);
```

Releases an array returned by hp_extract_script_list (each text/src and the array).

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `scripts` | `hp_script *` |  |  |
| `count` | `size_t` |  |  |

---

<a id="hp_meta_csp"></a>

### `hp_meta_csp`

`function` | [include/html_parse.h:126](../../include/html_parse.h#L126)

```c
char *hp_meta_csp(const hp_document *doc, int *bad);
```

The policies of the document's <meta http-equiv=content-security-policy> as one comma separated list, owned by the caller.

NULL: none, or no memory (*bad = 1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |
| `bad` | `int *` |  |  |

**Returns:** `char *`

---

<a id="null"></a>

### `NULL`

`function` | [include/html_parse.h:144](../../include/html_parse.h#L144)

```c
* NULL (with *out_count == 0) when there are none or on allocation failure. * Release with hp_free_stylesheets. */ hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out_count` | `with *` | `= 0` |  |

**Returns:** `*`

---

<a id="hp_free_stylesheets"></a>

### `hp_free_stylesheets`

`function` | [include/html_parse.h:149](../../include/html_parse.h#L149)

```c
void hp_free_stylesheets(hp_stylesheet *sheets, size_t count);
```

Releases an array returned by hp_extract_stylesheets.

Idempotent on NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sheets` | `hp_stylesheet *` |  |  |
| `count` | `size_t` |  |  |

---

<a id="hp_free"></a>

### `hp_free`

`function` | [include/html_parse.h:152](../../include/html_parse.h#L152)

```c
void hp_free(char *buf);
```

Release a buffer returned by hp_extract_text / hp_get_title.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `buf` | `char *` |  |  |

*Called by:* [`main`](gui.freedom_view.c.md#main)

---

<a id="hp_document_free"></a>

### `hp_document_free`

`function` | [include/html_parse.h:155](../../include/html_parse.h#L155)

```c
void hp_document_free(hp_document *doc);
```

Idempotent; safe on NULL and safe to call twice.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_anchor.c.md#llvmfuzzertestoneinput), [`main`](gui.freedom_view.c.md#main)

---

<a id="hp_document_root"></a>

### `hp_document_root`

`function` `const` | [include/html_parse.h:161](../../include/html_parse.h#L161)

```c
const void *hp_document_root(const hp_document *doc);
```

Internal seam for the dom layer: returns the document's root node as an opaque handle (so html_parse.h stays free of backend types), or NULL.

The returned pointer is owned by doc and valid only while doc is alive. The dom module is the only intended consumer; general code should use the queries.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `hp_document *` |  |  |

**Returns:** `void *`

*Called by:* [`dom_build`](src.dom.c.md#dom_build)

---

## Macros

<a id="hp_default_max_bytes"></a>

### `HP_DEFAULT_MAX_BYTES`

`macro` | [include/html_parse.h:45](../../include/html_parse.h#L45)

```c
#define HP_DEFAULT_MAX_BYTES
```

---

<a id="hp_max_scripts"></a>

### `HP_MAX_SCRIPTS`

`macro` | [include/html_parse.h:52](../../include/html_parse.h#L52)

```c
#define HP_MAX_SCRIPTS
```

Upper bound on the number of executable <script> elements returned by hp_extract_script_list.

A real page has a handful; the cap is a fail-closed, anti-DoS limit so a hostile document (up to HP_DEFAULT_MAX_BYTES of tiny scripts) cannot force an unbounded eval loop. Scripts beyond the cap are dropped (not executed).

---

<a id="hp_max_stylesheets"></a>

### `HP_MAX_STYLESHEETS`

`macro` | [include/html_parse.h:130](../../include/html_parse.h#L130)

```c
#define HP_MAX_STYLESHEETS
```

Upper bound on external stylesheets reported per document (an application links one per bundle: discord.com has 311; extras are dropped, fail-closed anti-DoS).

---
