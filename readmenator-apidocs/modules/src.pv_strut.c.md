# `src/pv_strut.c`

> Source: [src/pv_strut.c:1](../../src/pv_strut.c#L1) | language `c` | coverage 100.0% | [API index](../index.md)

pv_strut.c - the strut of the lines a small inline text sits on (spec/page_view.md "Strut").

## Contents

- **Functions:** [`pv_set_strut`](#pv_set_strut)

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_pv_strut_c__pv_set_strut(["pv_set_strut"])
    n_src_page_view_internal_h__cached_element_style_ref["page_view_internal.cached_element_style_ref"]
    n_src_page_view_internal_h__is_mono_tag["page_view_internal.is_mono_tag"]
    n_src_page_view_internal_h__node_tag["page_view_internal.node_tag"]
    n_src_page_view_internal_h__pv_cached_font_px["page_view_internal.pv_cached_font_px"]
    n_src_page_view_internal_h__pv_cached_line_scale["page_view_internal.pv_cached_line_scale"]
    n_src_pv_strut_c__pv_set_strut -.-> n_src_page_view_internal_h__cached_element_style_ref
    n_src_pv_strut_c__pv_set_strut -.-> n_src_page_view_internal_h__is_mono_tag
    n_src_pv_strut_c__pv_set_strut -.-> n_src_page_view_internal_h__node_tag
    n_src_pv_strut_c__pv_set_strut -.-> n_src_page_view_internal_h__pv_cached_font_px
    n_src_pv_strut_c__pv_set_strut -.-> n_src_page_view_internal_h__pv_cached_line_scale
```

## Functions

<a id="pv_set_strut"></a>

### `pv_set_strut`

`function` | [src/pv_strut.c:42](../../src/pv_strut.c#L42)

```c
void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache)
```

pv_run.strut_* of the last run, printed by the text node [`text`](include.ext_prompt.h.md#text) (src/pv_strut.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `pv_view *` |  |  |
| `text` | `lxb_dom_node_t *` |  |  |
| `sheet` | `css_sheet *` |  |  |
| `cache` | `pv_style_cache *` |  |  |

> **Inherited:** Documentation from [`pv_set_strut`](#pv_set_strut) (src/page_view_internal.h:719).

*Calls:* [`cached_element_style_ref`](src.page_view_internal.h.md#cached_element_style_ref), [`is_mono_tag`](src.page_view_internal.h.md#is_mono_tag), [`node_tag`](src.page_view_internal.h.md#node_tag), [`pv_cached_font_px`](src.page_view_internal.h.md#pv_cached_font_px), [`pv_cached_line_scale`](src.page_view_internal.h.md#pv_cached_line_scale)

---
