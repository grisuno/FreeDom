# `src/form.c`

> Source: [src/form.c:1](../../src/form.c#L1) | language `c` | coverage 0.0% | [API index](../index.md)

## Contents

- **Structs:** [`mp_buf`](#mp_buf)
- **Functions:** [`fm_encode`](#fm_encode), [`fm_build`](#fm_build), [`fm_multipart`](#fm_multipart), [`fm_multipart_type`](#fm_multipart_type)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_form_c__fm_build(["fm_build"])
    n_src_form_c__fm_encode(["fm_encode"])
    n_src_url_c__url_validate_https["url.url_validate_https"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_form_c__fm_build --> n_src_form_c__fm_encode
    n_src_form_c__fm_build -.-> n_src_url_c__url_validate_https
    n_src_form_c__fm_build -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="mp_buf"></a>

### `mp_buf`

`struct` | [src/form.c:198](../../src/form.c#L198)

```c
typedef struct mp_buf { char *s; size_t n, cap; int bad; } mp_buf;
```

---

## Functions

<a id="fm_encode"></a>

### `fm_encode`

`function` | [src/form.c:45](../../src/form.c#L45)

```c
fm_status fm_encode(const fm_field *fields, size_t n, char *out, size_t outsz, size_t *out_len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fields` | `fm_field *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `fm_status`

*Called by:* [`fm_build`](#fm_build)

---

<a id="fm_build"></a>

### `fm_build`

`function` | [src/form.c:122](../../src/form.c#L122)

```c
fm_status fm_build(const char *base, const char *action, fm_method method, const fm_field *fields, size_t n, fm_plan *out)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `base` | `char *` |  |  |
| `action` | `char *` |  |  |
| `method` | `fm_method` |  |  |
| `fields` | `fm_field *` |  |  |
| `n` | `size_t` |  |  |
| `out` | `fm_plan *` |  |  |

**Returns:** `fm_status`

*Calls:* [`fm_encode`](#fm_encode), [`url_validate_https`](src.url.c.md#url_validate_https), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now)

---

<a id="fm_multipart"></a>

### `fm_multipart`

`function` | [src/form.c:244](../../src/form.c#L244)

```c
fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `parts` | `fm_part *` |  |  |
| `n` | `size_t` |  |  |
| `boundary` | `char *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `fm_status`

*Called by:* [`files_form_multipart`](gui.bui_files.c.md#files_form_multipart)

---

<a id="fm_multipart_type"></a>

### `fm_multipart_type`

`function` | [src/form.c:280](../../src/form.c#L280)

```c
fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `body` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `fm_status`

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now)

---
