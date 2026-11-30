# `include/css_import.h`

> Source: [include/css_import.h:1](../../include/css_import.h#L1) | language `h` | coverage 70.6% | [API index](../index.md)

## Contents

- **Structs:** [`ci_import`](#ci_import)
- **Type Aliases:** [`url`](#url)
- **Functions:** [`ci_scan`](#ci_scan), [`ci_wrap`](#ci_wrap), [`ci_link_media`](#ci_link_media), [`ci_balanced`](#ci_balanced), [`zero`](#zero), [`url`](#url)
- **Macros:** [`CI_URL_MAX`](#ci_url_max), [`CI_COND_MAX`](#ci_cond_max), [`CI_MAX_DEPTH`](#ci_max_depth), [`CI_MAX_PER_PAGE`](#ci_max_per_page), [`CI_MAX_PER_SHEET`](#ci_max_per_sheet), [`CI_LM_ALL`](#ci_lm_all), [`CI_LM_WRAP`](#ci_lm_wrap), [`CI_LM_SKIP`](#ci_lm_skip)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class url
    <<type_alias>> url
    class ci_import
    <<struct>> ci_import
```

## Structs

<a id="ci_import"></a>

### `ci_import`

`struct` | [include/css_import.h:25](../../include/css_import.h#L25)

```c
typedef struct ci_import
```

---

## Type Aliases

<a id="url"></a>

### `url`

`type_alias` | [include/css_import.h:24](../../include/css_import.h#L24)

```c
typedef struct ci_import { char url[CI_URL_MAX];
```

caller: imports read from one sheet

---

## Functions

<a id="ci_scan"></a>

### `ci_scan`

`function` | [include/css_import.h:36](../../include/css_import.h#L36)

```c
size_t ci_scan(const char *css, size_t len, ci_import *out, size_t cap);
```

Reads the leading @import rules of css[0,len) into out (at most cap).

Skips whitespace, comments, @charset and @layer statements; stops at the first other rule. A malformed or oversized import is ignored. NULL/0 args => 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `ci_import *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_import.c.md#llvmfuzzertestoneinput)

---

<a id="ci_wrap"></a>

### `ci_wrap`

`function` | [include/css_import.h:41](../../include/css_import.h#L41)

```c
int ci_wrap(const ci_import *im, char *open, size_t ocap, char *close, size_t ccap);
```

Builds the wrapper for one import: open = "@layer N {@supports (S) {@media M {" (only the parts present) and close = the matching braces.

No condition => both empty. Returns 0, or -1 when an argument is NULL or a buffer is too small.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `im` | `ci_import *` |  |  |
| `open` | `char *` |  |  |
| `ocap` | `size_t` |  |  |
| `close` | `char *` |  |  |
| `ccap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_import.c.md#llvmfuzzertestoneinput)

---

<a id="ci_link_media"></a>

### `ci_link_media`

`function` | [include/css_import.h:53](../../include/css_import.h#L53)

```c
int ci_link_media(const char *m, size_t len, char *out, size_t cap);
```

Classifies a <link media> attribute m[0,len) and, for CI_LM_WRAP, copies the whitespace-trimmed list into out (NUL-terminated).

Any brace, semicolon, backslash, quote, comment opener/closer, '@', NUL or control byte, or a list that does not fit out / CI_COND_MAX, is CI_LM_SKIP. out is "" on every other verdict. NULL out or cap 0 => CI_LM_SKIP.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`sheets`](src.tab.c.md#sheets)

---

<a id="ci_balanced"></a>

### `ci_balanced`

`function` | [include/css_import.h:57](../../include/css_import.h#L57)

```c
int ci_balanced(const char *css, size_t len);
```

1 iff every comment and string in css[0,len) terminates and the braces outside them never go negative and end at zero; else 0.

NULL => 0 (empty text => 1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `css` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_css_import.c.md#llvmfuzzertestoneinput)

---

<a id="zero"></a>

### `zero`

`function` | [include/css_import.h:60](../../include/css_import.h#L60)

```c
* outside comments and strings that would take the depth below zero (a stray closer, which * the parser folds into the NEXT rule's prelude, dropping that one rule) becomes '!' (an * invalid prelude by
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `closer` | `a stray` |  |  |
| `rule` | `which * the parser folds into the NEXT rule's prelude, dropping that one` |  |  |

**Returns:** `* outside comments and strings that would take the depth below`

---

<a id="url"></a>

### `url`

`function` | [include/css_import.h:75](../../include/css_import.h#L75)

```c
* rewritten to url("ABS"), ABS = resolve(base, ref) (spec/css_import.md, "Rebase"). * Fragment-only, schemed, empty, escaped, unterminated or unresolvable references * are emitted unchanged. Returns 0
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ABS` |  |  |  |

**Returns:** `* rewritten to`

---

## Macros

<a id="ci_url_max"></a>

### `CI_URL_MAX`

`macro` | [include/css_import.h:19](../../include/css_import.h#L19)

```c
#define CI_URL_MAX
```

---

<a id="ci_cond_max"></a>

### `CI_COND_MAX`

`macro` | [include/css_import.h:20](../../include/css_import.h#L20)

```c
#define CI_COND_MAX
```

longest import URL kept (raw, unresolved)

---

<a id="ci_max_depth"></a>

### `CI_MAX_DEPTH`

`macro` | [include/css_import.h:21](../../include/css_import.h#L21)

```c
#define CI_MAX_DEPTH
```

longest layer name / supports() / media list

---

<a id="ci_max_per_page"></a>

### `CI_MAX_PER_PAGE`

`macro` | [include/css_import.h:22](../../include/css_import.h#L22)

```c
#define CI_MAX_PER_PAGE
```

caller: nesting bound (breaks a -> b -> a)

---

<a id="ci_max_per_sheet"></a>

### `CI_MAX_PER_SHEET`

`macro` | [include/css_import.h:23](../../include/css_import.h#L23)

```c
#define CI_MAX_PER_SHEET
```

caller: imports followed per load

---

<a id="ci_lm_all"></a>

### `CI_LM_ALL`

`macro` | [include/css_import.h:44](../../include/css_import.h#L44)

```c
#define CI_LM_ALL
```

ci_link_media verdicts (spec/css_import.md "<link media>").

---

<a id="ci_lm_wrap"></a>

### `CI_LM_WRAP`

`macro` | [include/css_import.h:45](../../include/css_import.h#L45)

```c
#define CI_LM_WRAP
```

no condition: the sheet applies unwrapped

---

<a id="ci_lm_skip"></a>

### `CI_LM_SKIP`

`macro` | [include/css_import.h:46](../../include/css_import.h#L46)

```c
#define CI_LM_SKIP
```

out holds the trimmed list for "@media <out> {"

---
