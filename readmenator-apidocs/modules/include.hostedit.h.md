# `include/hostedit.h`

> Source: [include/hostedit.h:1](../../include/hostedit.h#L1) | language `h` | coverage 62.5% | [API index](../index.md)

## Contents

- **Enums:** [`he_status`](#he_status), [`he_edit`](#he_edit), [`he_cdn_kind_t`](#he_cdn_kind_t)
- **Functions:** [`he_text_has_host`](#he_text_has_host), [`he_suggest`](#he_suggest), [`he_cdn_kind`](#he_cdn_kind)
- **Macros:** [`HE_MAX_HOST`](#he_max_host)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class he_status
    <<enum>> he_status
    class he_edit
    <<enum>> he_edit
    class he_cdn_kind_t
    <<enum>> he_cdn_kind_t
```

## Enums

<a id="he_status"></a>

### `he_status`

`enum` | [include/hostedit.h:24](../../include/hostedit.h#L24)

```c
typedef enum he_status
```

---

<a id="he_edit"></a>

### `he_edit`

`enum` | [include/hostedit.h:52](../../include/hostedit.h#L52)

```c
typedef enum he_edit { HE_EDIT_DROP = 0, HE_EDIT_ADD, HE_EDIT_OFF } he_edit;
```

Rewrites a hosts-format text without any mention of host (nor of "!host"), then appends what op says: nothing, "host" or "!host" (taken out wherever it came from, spec/hostblock.md).

A line that was only about host goes whole; comments and every other line stay byte for byte. out needs strlen(text) + strlen(host) + 4 bytes; on error its content is not a list.

---

<a id="he_cdn_kind_t"></a>

### `he_cdn_kind_t`

`enum` | [include/hostedit.h:68](../../include/hostedit.h#L68)

```c
typedef enum he_cdn_kind_t { HE_CDN_CSS = 0, HE_CDN_JS = 1, HE_CDN_RES = 2 } he_cdn_kind_t;
```

Which auto-allow switch (config page) a subresource falls under, decided from the URL PATH only (the query and fragment never count): a stylesheet, a script, or any other resource (images, fonts, media, XHR).

Pure; NULL -> HE_CDN_RES.

---

## Functions

<a id="he_text_has_host"></a>

### `he_text_has_host`

`function` | [include/hostedit.h:46](../../include/hostedit.h#L46)

```c
int he_text_has_host(const char *text, const char *host);
```

Returns 1 if text (the body of a hosts-format file) already lists host as a domain token on a non-comment line (case-insensitive; a leading IP token like "0.0.0.0" is ignored, matching hostblock), else 0.

NULL args -> 0. Lets the orchestrator skip a duplicate append.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

---

<a id="he_suggest"></a>

### `he_suggest`

`function` | [include/hostedit.h:62](../../include/hostedit.h#L62)

```c
int he_suggest(const char *text, const char *query, char results[][HE_MAX_HOST + 1], int max);
```

Omnibar autocomplete: treats allow.conf (a hosts-format text) as a favorites list.

Fills results[0..max) with up to max distinct domain tokens of text that match query case-insensitively -- PREFIX matches first (document order), then non-prefix SUBSTRING matches. query "" matches everything (favorites browsing). Each result is lowercased and NUL-terminated; hosts longer than HE_MAX_HOST are skipped. results is a caller array results[max][HE_MAX_HOST+1]. Returns the count written. Pure (no allocation, no I/O). NULL args / max <= 0 -> 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `query` | `char *` |  |  |
| `HE_MAX_HOST` | `char results[][ + 1]` |  |  |
| `max` | `int` |  |  |

**Returns:** `int`

---

<a id="he_cdn_kind"></a>

### `he_cdn_kind`

`function` | [include/hostedit.h:69](../../include/hostedit.h#L69)

```c
he_cdn_kind_t he_cdn_kind(const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_identity.c.md#llvmfuzzertestoneinput)

---

## Macros

<a id="he_max_host"></a>

### `HE_MAX_HOST`

`macro` | [include/hostedit.h:32](../../include/hostedit.h#L32)

```c
#define HE_MAX_HOST
```

Maximum hostname length written (DNS limit).

---
