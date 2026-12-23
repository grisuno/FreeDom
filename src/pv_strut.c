/* pv_strut.c - the strut of the lines a small inline text sits on (spec/page_view.md "Strut").
 *
 * Every line box holds an empty inline box with the font and line-height of the block that opened it
 * (CSS 2.1 10.8.1), so a line of `<p><code>x</code></p>` is as tall as the lines of the paragraph. A run
 * only knows its own font: this gives it the block's when that one is larger. */
#include "page_view_internal.h"

#include <string.h>

#include "freedom_config.h"

/* The block container whose line holds what el prints: the nearest element that is no plain inline. */
static const lxb_dom_node_t *line_block(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache) {
    for (; el != NULL && el->type == LXB_DOM_NODE_TYPE_ELEMENT; el = el->parent) {
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)el), sheet, cache);
        if (cs->display == CSS_DISP_CONTENTS) continue;
        if (generates_box_style(node_tag(el), cs) || cs->float_side == CSS_FLOAT_LEFT ||
            cs->float_side == CSS_FLOAT_RIGHT || (cs->display != CSS_DISP_UNSET && cs->display != CSS_DISP_INLINE) ||
            is_layout_item(el, sheet, cache)) return el;
    }
    return NULL;
}

/* A list that says no more than its generic bucket. */
static int generic_only(const char *list) {
    static const char *const g[] = { "", "sans-serif", "serif", "monospace", "system-ui", "ui-sans-serif" };
    for (size_t i = 0; i < sizeof g / sizeof *g; ++i)
        if (strcmp(list, g[i]) == 0) return 1;
    return 0;
}

/* The element whose own style names the font el prints in, or NULL. */
static const lxb_dom_node_t *font_owner(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache) {
    for (; el != NULL && el->type == LXB_DOM_NODE_TYPE_ELEMENT; el = el->parent) {
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)el), sheet, cache);
        if (cs->font_family != CSS_FF_UNSET || cs->fontface != 0u || cs->font_list[0] != '\0' ||
            is_mono_tag(node_tag(el))) return el;
    }
    return NULL;
}

void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache) {
    pv_run *r = (v != NULL && v->count > 0) ? &v->runs[v->count - 1] : NULL;
    const lxb_dom_node_t *own = text->parent;
    const lxb_dom_document_t *od = text->owner_document;
    if (r == NULL || own == NULL || own->type != LXB_DOM_NODE_TYPE_ELEMENT || r->heading != 0 ||
        od == NULL || od->compat_mode == LXB_DOM_DOCUMENT_CMODE_QUIRKS) return;
    const lxb_dom_node_t *block = line_block(own, sheet, cache);
    if (block == NULL || block == own) return;
    /* The UA monospace of a <code> is smaller than its cascade says (HTML 15.3.4). */
    double mine = r->font_abs && r->font_scale > 0 ? (double)r->font_scale * CL_INITIAL_FONT_SIZE / CSS_FONT_ONE
                                                   : pv_cached_font_px(cache, own);
    double theirs = pv_cached_font_px(cache, block);
    const lxb_dom_node_t *bf = font_owner(block, sheet, cache);
    const css_style *cs = bf == NULL ? NULL
        : cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)bf), sheet, cache);
    int bucket = cs == NULL ? 0 : cs->font_family != CSS_FF_UNSET ? (int)cs->font_family
               : is_mono_tag(node_tag(bf)) ? (int)CSS_FF_MONO : 0;
    int generic = cs == NULL || (cs->fontface == 0u && generic_only(cs->font_list));
    if (bucket == CSS_FF_MONO && generic) theirs *= FC_MONO_DEFAULT_PX / CL_INITIAL_FONT_SIZE;
    if (!(mine > 0.0) || !(theirs > mine + 0.01)) return;
    int lh = pv_cached_line_scale(cache, block);
    int family = PV_STRUT_OWN_FONT;
    unsigned face = 0u;
    if (font_owner(own, sheet, cache) != bf) {
        /* A named face does not travel: its metrics only matter where no line-height rules. */
        if (!generic && cs->fontface == 0u && lh <= 0) return;
        family = bucket;
        face = cs != NULL ? cs->fontface : 0u;
    }
    r->strut_fs = (int)(theirs * CSS_FONT_ONE / CL_INITIAL_FONT_SIZE + 0.5);
    r->strut_lh = lh > 0 ? lh : 0;
    r->strut_family = family;
    r->strut_face = face;
}
