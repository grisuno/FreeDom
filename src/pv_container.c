/*
 * pv_container — author flex/grid containers as structure: the builder helpers, the
 * container registry and the per-run container/item annotation (spec/page_view.md).
 */

#define _POSIX_C_SOURCE 200809L

#include "req_meta.h"
#include "page_view_internal.h"


/* --- builder helpers --- */

/* Iterative pre-order successor of node within the subtree rooted at root. */
lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root) {
    if (node->first_child != NULL) return node->first_child;
    while (node != root && node->next == NULL) {
        if (node->parent == NULL) return NULL;
        node = node->parent;
    }
    if (node == root) return NULL;
    return node->next;
}

int is_block_tag(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_BODY: case LXB_TAG_DIV: case LXB_TAG_P:
        case LXB_TAG_H1: case LXB_TAG_H2: case LXB_TAG_H3:
        case LXB_TAG_H4: case LXB_TAG_H5: case LXB_TAG_H6:
        case LXB_TAG_UL: case LXB_TAG_OL: case LXB_TAG_LI:
        case LXB_TAG_SECTION: case LXB_TAG_ARTICLE: case LXB_TAG_HEADER:
        case LXB_TAG_FOOTER: case LXB_TAG_NAV: case LXB_TAG_MAIN:
        case LXB_TAG_ASIDE: case LXB_TAG_BLOCKQUOTE: case LXB_TAG_PRE:
        case LXB_TAG_TABLE: case LXB_TAG_TR: case LXB_TAG_FIGURE:
        case LXB_TAG_FORM: case LXB_TAG_FIELDSET: case LXB_TAG_LEGEND:         case LXB_TAG_DL:
        case LXB_TAG_DT: case LXB_TAG_DD:
        case LXB_TAG_MENU: case LXB_TAG_HR:
        case LXB_TAG_DETAILS: case LXB_TAG_SUMMARY:
            return 1;
        default:
            return 0;
    }
}

/* An element should be treated as block-like (eligible for box registration,
 * hbox, float) when its CSS display property indicates a block-level box, even
 * if the tag itself is normally inline. This lets author CSS like
 *   a { display: inline-block; width: 22px; }
 * actually create a box for the <a> tag. */
int is_block_like(lxb_tag_id_t t, css_display display) {
    if (display == CSS_DISP_INLINE || display == CSS_DISP_CONTENTS) return 0;
    /* A flex or grid container generates a box whatever its tag (CSS Display 3
     * section 2): `<a style=display:flex>` is how card grids are written, and
     * leaving it to is_block_tag lost the card's height and background. */
    if (display == CSS_DISP_BLOCK || display == CSS_DISP_INLINE_BLOCK
        || display == CSS_DISP_LIST_ITEM || display == CSS_DISP_FLEX
        || display == CSS_DISP_GRID) return 1;
    /* Every box of the table family is a BLOCK CONTAINER (CSS 2.1 17.2): a
     * table, a row group, a row, a cell and a caption all establish a block
     * formatting context for their content. Only table-column generates no box
     * at all, so it is deliberately absent.
     *
     * Reaching is_block_tag for them meant a `figcaption{display:table-caption}`
     * -- how every MediaWiki thumbnail caption is written -- registered no box,
     * so nothing downstream could tell the caption apart from the picture it
     * describes. */
    if (display == CSS_DISP_TABLE || display == CSS_DISP_TABLE_ROW_GROUP ||
        display == CSS_DISP_TABLE_ROW || display == CSS_DISP_TABLE_CELL ||
        display == CSS_DISP_TABLE_CAPTION) return 1;
    return is_block_tag(t);
}

/* CSS 2.2 section 9.7: taking an element OUT OF FLOW -- position:absolute|fixed, or
 * any float other than none -- computes its `display` to `block`. An absolutely
 * positioned <span> is a block box, whatever its tag says.
 *
 * This matters beyond pedantry: without it such an element registered no box, and
 * with no box there is no entry in the positioned tree, so the right/bottom insets
 * box_tree already resolves (R4/R8) had nothing to place -- every badge/close
 * button/tooltip written on a <span> landed in the flow at full width instead of in
 * its corner. spec/page_view.md "position:absolute|fixed y float...". */
int is_out_of_flow(const css_style *cs) {
    /* display:contents generates no box to take out of flow (Display 3 2.5). */
    if (cs->display == CSS_DISP_CONTENTS) return 0;
    return cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED
        || cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT;
}

/* is_block_like with the out-of-flow coercion applied. Takes the resolved style
 * because the answer depends on position/float, not just the declared display. */
int is_block_like_style(lxb_tag_id_t t, const css_style *cs) {
    return is_out_of_flow(cs) || is_block_like(t, cs->display);
}

static int generates_box(lxb_tag_id_t t, css_display display) {
    /* Form controls (input/select/textarea/button) are inline-block by default
     * but can carry author CSS like position:absolute, opacity:0, borders, etc.
     * that need a box entry — otherwise they never register and the painter
     * ignores author styles on them entirely. */
    return is_block_like(t, display)
        || t == LXB_TAG_TD || t == LXB_TAG_TH
        || t == LXB_TAG_INPUT || t == LXB_TAG_SELECT
        || t == LXB_TAG_TEXTAREA || t == LXB_TAG_BUTTON;
}

/* generates_box with the out-of-flow coercion (see is_block_like_style). */
int generates_box_style(lxb_tag_id_t t, const css_style *cs) {
    return is_out_of_flow(cs) || generates_box(t, cs->display);
}

/* Returns 1 when the element should cause a block break (start a new line).
 * display:inline-block and display:inline do NOT cause a break; they flow
 * inline while still being eligible for box registration. */
int causes_block_break(lxb_tag_id_t t, css_display display) {
    if (display == CSS_DISP_INLINE || display == CSS_DISP_INLINE_BLOCK ||
        display == CSS_DISP_CONTENTS) return 0;
    /* A flex or grid container (and a list item) is block-LEVEL whatever its tag
     * (CSS Display 3 section 2): the text of `<a style=display:flex>` belongs to
     * the <a>, not to the block around it. */
    if (display == CSS_DISP_BLOCK || display == CSS_DISP_FLEX ||
        display == CSS_DISP_GRID || display == CSS_DISP_LIST_ITEM) return 1;
    return is_block_tag(t);
}

/* True when an ancestor element of `n` (inclusive) is one whose UA style is
 * `white-space: pre` (HTML Rendering 15.3.3: pre, listing, xmp, plaintext). */
int pre_ancestor(const lxb_dom_node_t *n) {
    for (int guard = 0; n != NULL && guard < 4096; ++guard, n = n->parent) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t == LXB_TAG_PRE || t == LXB_TAG_LISTING || t == LXB_TAG_XMP ||
            t == LXB_TAG_PLAINTEXT)
            return 1;
    }
    return 0;
}

int text_node_is_blank(const lxb_dom_node_t *c) {
    lxb_dom_text_t *tx = lxb_dom_interface_text((lxb_dom_node_t *)c);
    const char *d = (const char *)tx->char_data.data.data;
    size_t len = tx->char_data.data.length;
    for (size_t i = 0; i < len; ++i) {
        char ch = d[i];
        if (ch != ' ' && ch != '\t' && ch != '\n' && ch != '\r' && ch != '\f')
            return 0;
    }
    return 1;
}

/* element_is_content_leaf lives further down, next to the style cache it needs. */

/* User-agent box identity of a block-level element, from its lexbor tag id. Only the
 * tags the UA sheet gives a vertical margin need naming; everything else -- div,
 * section, header, article, footer, nav, main, the table family, the form family --
 * is BX_UA_NONE, which is the correct answer (no UA margin) and the fail-closed one.
 *
 * The lexbor id is page_view's own vocabulary, so the mapping lives here; the METRICS
 * behind each code stay in box_style's one table. spec/box_style.md 4d. */
bx_ua_tag ua_tag_of(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_P:          return BX_UA_P;
        case LXB_TAG_H1:         return BX_UA_H1;
        case LXB_TAG_H2:         return BX_UA_H2;
        case LXB_TAG_H3:         return BX_UA_H3;
        case LXB_TAG_H4:         return BX_UA_H4;
        case LXB_TAG_H5:         return BX_UA_H5;
        case LXB_TAG_H6:         return BX_UA_H6;
        case LXB_TAG_UL:         return BX_UA_UL;
        case LXB_TAG_OL:         return BX_UA_OL;
        case LXB_TAG_MENU:       return BX_UA_MENU;
        case LXB_TAG_DL:         return BX_UA_DL;
        case LXB_TAG_PRE:        return BX_UA_PRE;
        case LXB_TAG_BLOCKQUOTE: return BX_UA_BLOCKQUOTE;
        case LXB_TAG_FIGURE:     return BX_UA_FIGURE;
        case LXB_TAG_HR:         return BX_UA_HR;
        case LXB_TAG_LI:         return BX_UA_LI;
        default:                 return BX_UA_NONE;
    }
}

int heading_level(lxb_tag_id_t t) {
    switch (t) {
        case LXB_TAG_H1: return 1;
        case LXB_TAG_H2: return 2;
        case LXB_TAG_H3: return 3;
        case LXB_TAG_H4: return 4;
        case LXB_TAG_H5: return 5;
        case LXB_TAG_H6: return 6;
        default:         return 0;
    }
}

static int is_skipped_tag(lxb_tag_id_t t) {
    /* TEXTAREA/SELECT content is a control's value/label, emitted as a PV_INPUT,
     * not as page text; suppress their inner text from the normal walk. A <button>
     * is NOT here: its content is laid out like any box's (HTML Rendering 15.5.3).
     * NOSCRIPT is handled separately (in_skipped_subtree): its fallback content is
     * shown when JS is disabled and hidden when JS runs.
     * PROGRESS/METER content is captured as attributes/text and emitted
     * as PV_INPUT runs with their respective types.
     * VIDEO/AUDIO children are fallback content for browsers WITHOUT media
     * support; this browser renders the media element itself (PV_VIDEO run),
     * so the fallback text is never shown -- same as every modern engine. */
    /* SVG children are GEOMETRY, not prose: an <svg> is emitted whole as a PV_SVG
     * run, so its <text>/<title>/<desc> content must not also flow into the page
     * as paragraphs (it used to land mid-article as loose words). */
    return t == LXB_TAG_SCRIPT || t == LXB_TAG_STYLE || t == LXB_TAG_HEAD
        || t == LXB_TAG_TITLE
        || t == LXB_TAG_TEXTAREA || t == LXB_TAG_SELECT
        || t == LXB_TAG_PROGRESS || t == LXB_TAG_METER
        || t == LXB_TAG_VIDEO || t == LXB_TAG_AUDIO || t == LXB_TAG_SVG;
}

lxb_tag_id_t node_tag(const lxb_dom_node_t *n) {
    return lxb_dom_element_tag_id(lxb_dom_interface_element((lxb_dom_node_t *)n));
}

/* Nonzero if any ancestor up to base is a non-rendered container. When js_enabled,
 * a <noscript> ancestor also suppresses content (the script would run, so the
 * fallback is hidden); when JS is off, <noscript> content IS rendered (a no-JS
 * browser shows the fallback). */
int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                              int js_enabled) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_tag_id_t t = node_tag(p);
            if (is_skipped_tag(t)) return 1;
            if (t == LXB_TAG_NOSCRIPT && js_enabled) return 1;
            /* With scripting the <canvas> is a replaced element: its content is fallback
             * that is not rendered (HTML 4.12.5), like <noscript>. */
            if (t == LXB_TAG_CANVAS && js_enabled) return 1;
        }
        if (p == base) break;
    }
    return 0;
}

/* A color-valued legacy attribute (e.g. <font color>, bgcolor) as a packed
 * 0xRRGGBB, or -1. Not CSS: a separate fallback consulted only when no CSS
 * declaration for that channel won. */
static int color_attr(lxb_dom_element_t *el, const char *name, size_t name_len) {
    size_t cl = 0;
    const lxb_char_t *col =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)name, name_len, &cl);
    if (col != NULL && cl > 0 && cl < PV_COLOR_TOKEN_MAX) {
        char buf[PV_COLOR_TOKEN_MAX];
        memcpy(buf, col, cl);
        buf[cl] = '\0';
        cc_rgb rgb;
        cc_status st = cc_parse(buf, &rgb);
        if (st == CC_OK) return cc_pack(rgb);
        if (st == CC_TRANSPARENT) return CC_COLOR_TRANSPARENT;
        if (st == CC_CURRENT_COLOR) return CC_COLOR_CURRENT;
    }
    return -1;
}

int font_color_attr(lxb_dom_element_t *el) {
    return color_attr(el, "color", 5);
}
static int item_space_before(const lxb_dom_node_t *item) {
    int blank = 0;
    for (const lxb_dom_node_t *p = item->prev; p != NULL; p = p->prev) {
        if (p->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(p)) return 0;
            blank = 1;
        } else if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            return blank;
        }
    }
    return 0;
}

/* Ordinal for a run of container `cid` whose direct-child item is `item` (NULL =
 * anonymous: every such run is its own item). -1 when the run has no container. */
int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item) {
    if (cid < 0 || (size_t)cid >= PV_MAX_CONTAINERS || tr->node == NULL) return -1;
    if (item == NULL || item != tr->node[cid]) {
        tr->ord[cid]++;
        tr->node[cid] = item;
        if (item != NULL && tr->nspaced < PV_ATOM_SPACE_MAX && item_space_before(item)) {
            if (tr->nspaced == tr->spaced_cap) {
                size_t nc = tr->spaced_cap ? tr->spaced_cap * 2 : 32;
                int (*g)[2] = realloc(tr->spaced, nc * sizeof *g);
                if (g == NULL) return tr->ord[cid];   /* the gap is lost, never the item */
                tr->spaced = g;
                tr->spaced_cap = nc;
            }
            tr->spaced[tr->nspaced][0] = cid;
            tr->spaced[tr->nspaced][1] = tr->ord[cid];
            ++tr->nspaced;
        }
    }
    return tr->ord[cid];
}

/* The author text-presentation extensions struct (pv_text_ext) is public now
 * (include/page_view.h): each field resolves from the nearest ancestor that sets
 * it (they inherit in CSS). list_style drives the <li> marker (structural); the
 * rest are gated by caps.css downstream. */

/* CSS 2.1 11.2, pure: see the contract in page_view.h. */
int pv_content_hidden(int box_hidden, int run_visibility) {
    if (run_visibility == CSS_VIS_HIDDEN || run_visibility == CSS_VIS_COLLAPSE) return 1;
    if (run_visibility == CSS_VIS_VISIBLE) return 0;
    return box_hidden ? 1 : 0;
}

void pv_text_ext_reset(pv_text_ext *e) {
    if (e == NULL) return;
    e->font_family = 0; e->fontface = 0u; e->weight = 0; e->font_list[0] = '\0'; e->text_transform = 0;
    e->family_locked = 0;
    e->size_from_medium = 0;
    e->letter_spacing = PV_LEN_UNSET; e->word_spacing = PV_LEN_UNSET;
    e->shadow_dx = 0; e->shadow_dy = 0; e->shadow_color = -1;
    e->raise_px = 0.0; e->raise_line = 0; e->raise_done = 0;
    e->rel_dx = 0; e->rel_dy = 0; e->rel_done = 0;
    e->opacity = -1; e->valign = 0; e->text_indent = PV_LEN_UNSET;
    e->white_space = 0; e->list_style = 0; e->text_balance = -1; e->user_select = CSS_US_UNSET;
    e->text_overflow = 0; e->word_break = 0;
    e->visibility = 0;
    e->text_decoration_color = -1;
    e->text_decoration_style = 0;
    e->text_decoration_thickness = -1;
    e->text_underline_offset = CSS_LEN_UNSET;
    e->tab_size = 0; e->direction = 0; e->font_variant = 0; e->list_style_pos = 0;
    e->image_rendering = 0;
    e->caret_color = -1;
    e->object_fit = 0;
    e->object_pos = 0;
    e->text_fill = -1;
    e->bgclip_seen = 0;
    e->bgclip_src_bg = -1;
    e->grad_text_n = 0;
    e->grad_text_angle = 0;
    for (int gt = 0; gt < 4; ++gt) e->grad_text_c[gt] = -1;
}

/* Merges one ancestor's resolved css_style into ext, nearest ancestor first (a field
 * already set is not overwritten — keeps the nearest, matching inheritance). */
void pv_text_ext_merge(pv_text_ext *e, const css_style *cs) {
    /* font-family is ONE property: the nearest element that declares it decides
     * the bucket, the @font-face and the name list together (a face-less
     * `pre{font-family:Consolas,monospace}` must not borrow body's webfont). */
    if (!e->family_locked &&
        (cs->font_family != CSS_FF_UNSET || cs->fontface != 0u || cs->font_list[0] != '\0')) {
        if (e->font_family == 0) e->font_family = cs->font_family != CSS_FF_UNSET ? cs->font_family : 0;
        if (e->fontface == 0u) e->fontface = cs->fontface;
        if (e->font_list[0] == '\0')
            memcpy(e->font_list, cs->font_list, sizeof e->font_list);
        e->family_locked = 1;
    }
    if (e->weight == 0 && cs->bold != -1) e->weight = cs->weight > 0 ? cs->weight : CSS_WEIGHT_NORMAL;
    if (e->text_transform == 0 && cs->text_transform != CSS_TT_UNSET) e->text_transform = cs->text_transform;
    if (e->letter_spacing == PV_LEN_UNSET && cs->letter_spacing != CSS_LEN_UNSET)
        e->letter_spacing = cs->letter_spacing;
    if (e->word_spacing == PV_LEN_UNSET && cs->word_spacing != CSS_LEN_UNSET)
        e->word_spacing = cs->word_spacing;
    if (e->shadow_color == -1 && cs->shadow_color != -1) {
        e->shadow_dx = cs->shadow_dx; e->shadow_dy = cs->shadow_dy;
        e->shadow_color = cs->shadow_color;
    }
    if (e->opacity == -1 && cs->opacity != -1) e->opacity = cs->opacity;
    if (e->valign == 0 && cs->valign != CSS_VA_UNSET) e->valign = cs->valign;
    if (e->text_indent == PV_LEN_UNSET && cs->text_indent != CSS_LEN_UNSET)
        e->text_indent = cs->text_indent;
    if (e->white_space == 0 && cs->white_space != CSS_WS_UNSET) e->white_space = cs->white_space;
    if (e->text_balance < 0 && cs->text_balance >= 0) e->text_balance = cs->text_balance;
    if (e->user_select == CSS_US_UNSET && cs->user_select != CSS_US_AUTO) e->user_select = cs->user_select;
    if (e->list_style == 0 && cs->list_style != CSS_LS_UNSET) e->list_style = cs->list_style;
    if (e->text_overflow == 0 && cs->text_overflow != CSS_TO_UNSET)
        e->text_overflow = cs->text_overflow;
    if (e->word_break == 0 && cs->word_break != CSS_WB_UNSET) e->word_break = cs->word_break;
    /* visibility inherits (CSS 2.1 11.2). Nearest-ancestor-wins is what lets a
     * descendant declare `visible` and reappear inside a hidden subtree. */
    if (e->visibility == 0 && cs->visibility != CSS_VIS_UNSET) e->visibility = cs->visibility;
    if (e->text_decoration_color == -1 && cs->text_decoration_color != -1)
        e->text_decoration_color = cs->text_decoration_color;
    if (e->text_decoration_style == 0 && cs->text_decoration_style != CSS_TDS_UNSET)
        e->text_decoration_style = cs->text_decoration_style;
    if (e->text_decoration_thickness == -1 && cs->text_decoration_thickness != -1)
        e->text_decoration_thickness = cs->text_decoration_thickness;
    if (e->text_underline_offset == CSS_LEN_UNSET && cs->text_underline_offset != CSS_LEN_UNSET)
        e->text_underline_offset = cs->text_underline_offset;
    if (e->tab_size == 0 && cs->tab_size > 0) e->tab_size = cs->tab_size;
    if (e->direction == 0 && cs->direction != CSS_DIR_UNSET) e->direction = cs->direction;
    if (e->font_variant == 0 && cs->font_variant != CSS_FV_UNSET) e->font_variant = cs->font_variant;
    if (e->list_style_pos == 0 && cs->list_style_pos != CSS_LP_UNSET) e->list_style_pos = cs->list_style_pos;
    if (e->image_rendering == 0 && cs->image_rendering != CSS_IR_UNSET)
        e->image_rendering = cs->image_rendering;
    /* caret-color: an explicit `auto` (CSS_LEN_AUTO) on a nearer ancestor is a
     * resolved value -- it stops the walk, and pv_set_text_ext maps it to -1. */
    if (e->caret_color == -1 && cs->caret_color != -1) e->caret_color = cs->caret_color;
    if (e->object_fit == 0 && cs->object_fit != CSS_OFI_UNSET) e->object_fit = cs->object_fit;
    if (e->object_pos == 0 && cs->object_pos != 0) e->object_pos = cs->object_pos;
    /* Gradient text (2026-07-19): -webkit-text-fill-color inherits like color;
     * the NEAREST ancestor with background-clip:text latches its background
     * (gradient or solid) as the glyph fill source. */
    if (e->text_fill == -1 && cs->text_fill_color != -1) e->text_fill = cs->text_fill_color;
    if (!e->bgclip_seen && cs->bg_clip == CSS_BGC_TEXT) {
        e->bgclip_seen = 1;
        if (cs->bg_grad_n >= 2) {
            e->grad_text_n = cs->bg_grad_n < 4 ? cs->bg_grad_n : 4;
            e->grad_text_angle = cs->bg_grad_angle;
            for (int gt = 0; gt < 4; ++gt) e->grad_text_c[gt] = cs->bg_grad_c[gt];
            if (cs->bg_grad_n > 4) e->grad_text_c[3] = cs->bg_grad_c[cs->bg_grad_n - 1];   /* the run holds 4 */
        } else if (cs->background >= 0) {
            e->bgclip_src_bg = cs->background;
        }
    }
}

/* True if the resolved style declares any HORIZONTAL box property, in either
 * half of the <length-percentage>: `width: 50%` states a width just as much as
 * `width: 400px` does. */
int css_has_hbox(const css_style *cs) {
    return cs->margin_left != CSS_LEN_UNSET || cs->margin_right != CSS_LEN_UNSET ||
           cs->pad_left   != CSS_LEN_UNSET || cs->pad_right   != CSS_LEN_UNSET ||
           cs->width != CSS_LEN_UNSET || cs->max_width != CSS_LEN_UNSET ||
           cs->pct[CSS_PCT_WIDTH] != 0 || cs->pct[CSS_PCT_MAX_WIDTH] != 0 ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0 ||
           cs->pct[CSS_PCT_PAD_LEFT] != 0 || cs->pct[CSS_PCT_PAD_RIGHT] != 0 ||
           cs->min_width > 0;
}

/* Pre-resolves the horizontal box (px) into a run's wire fields: l/r insets =
 * padding + non-auto margin of each side (clamped >= 0); w = the tightest of
 * width/max-width (0 = none); center = margin: 0 auto with a width cap. */
/* The PV_MAUTO_* bits of an element's own horizontal auto margins. */
int pv_mauto_of(const css_style *cs) {
    return ((cs->margin_left == CSS_LEN_AUTO) ? PV_MAUTO_LEFT : 0)
         | ((cs->margin_right == CSS_LEN_AUTO) ? PV_MAUTO_RIGHT : 0)
         | ((cs->margin_top == CSS_LEN_AUTO) ? PV_MAUTO_TOP : 0)
         | ((cs->margin_bottom == CSS_LEN_AUTO) ? PV_MAUTO_BOTTOM : 0);
}

static int is_table_box(const css_style *cs) {
    return cs->display == CSS_DISP_TABLE || (cs->table_box && (cs->display == CSS_DISP_UNSET || cs->display == CSS_DISP_TABLE));
}

void css_hbox_resolve(const css_style *cs, pv_box_info *out) {
    int ml = cs->margin_left, mr = cs->margin_right;
    int pl = (cs->pad_left  != CSS_LEN_UNSET) ? cs->pad_left  : 0;
    int pr = (cs->pad_right != CSS_LEN_UNSET) ? cs->pad_right : 0;
    int l = pl + ((ml != CSS_LEN_UNSET && ml != CSS_LEN_AUTO) ? ml : 0);
    int r = pr + ((mr != CSS_LEN_UNSET && mr != CSS_LEN_AUTO) ? mr : 0);
    /* An intrinsic sizing keyword is not a px cap: it names a measurement, and the
     * measurement this engine takes for an undeclared dimension IS content sizing
     * (CSS Sizing 3 section 5.1). Feeding the sentinel forward as a length would
     * hand layout a large negative width, so it reads as "no cap" here -- the same
     * answer `auto` gets -- and the keyword survives in cs->width for the
     * shrink-to-fit path that can act on it. */
    int cw = CSS_LEN_IS_INTRINSIC(cs->width) ? CSS_LEN_UNSET : cs->width;
    int cmw = CSS_LEN_IS_INTRINSIC(cs->max_width) ? CSS_LEN_UNSET : cs->max_width;
    /* width and max-width are two <length-percentage> values, each kept whole
     * (px half + per-mille half) and only compared at layout, where the basis is
     * known (bx_width_cap2). Racing their px halves and their percentage halves
     * separately and then SUMMING the winners turned `width:100%;max-width:768px`
     * into 768px + 100% = no cap at all. */
    int w = (cw != CSS_LEN_UNSET) ? cw : CSS_LEN_UNSET;
    int wp = (cs->pct[CSS_PCT_WIDTH] > 0) ? cs->pct[CSS_PCT_WIDTH] : 0;
    int mwp = (cs->pct[CSS_PCT_MAX_WIDTH] > 0) ? cs->pct[CSS_PCT_MAX_WIDTH] : 0;
    out->mw = (cmw != CSS_LEN_UNSET && (cmw > 0 || (mwp > 0 && cmw != CSS_LEN_AUTO)))
              ? cmw : 0;
    out->mw_pct = mwp;
    /* The inset percentages add exactly like the px ones: padding and margin on
     * one side share the containing block width as their basis, so their
     * per-mille shares are additive (CSS 2.1 8.3/8.4). An `auto` margin has no
     * percentage half by definition. */
    int lp = cs->pct[CSS_PCT_PAD_LEFT]  + ((ml != CSS_LEN_AUTO) ? cs->pct[CSS_PCT_MARGIN_LEFT]  : 0);
    int rp = cs->pct[CSS_PCT_PAD_RIGHT] + ((mr != CSS_LEN_AUTO) ? cs->pct[CSS_PCT_MARGIN_RIGHT] : 0);
    /* margin + padding: negative only through a negative margin (padding is >= 0), which
     * is real and pulls the box outward (CSS 2.1 10.3.3), so it is kept, not clamped. */
    out->l = l;
    out->r = r;
    /* A negative px half is real when a percentage half rides with it: it is
     * `calc(50% - 16px)`, the gutter-aware column width of every grid. */
    out->w = (w != CSS_LEN_UNSET && (w > 0 || (wp > 0 && !CSS_LEN_IS_INTRINSIC(w)
                                                && w != CSS_LEN_AUTO))) ? w : 0;
    /* 0 means "no width" all through the layout, so a declared `width:0` (a collapsed slider, a
     * `flex:1;width:0` column) travels as the smallest width there is instead of as `auto`,
     * which opened it to its whole content. A CSS triangle is its borders alone: left out. */
    if (cs->width == 0 && wp == 0 && cs->border_left_width <= 0 && cs->border_right_width <= 0 &&
        cs->border_top_width <= 0 && cs->border_bottom_width <= 0)
        out->w = 1;
    /* `width:0;min-width:100%` (a carousel that must not size its parent): the minimum wins over
     * every width there is (CSS 2.1 10.4), so it is the width. */
    if (cs->width == 0 && wp == 0) {
        int mnp = cs->pct[CSS_PCT_MIN_WIDTH];
        if (mnp > 0) { out->w = (cs->min_width != CSS_LEN_UNSET && !CSS_LEN_IS_INTRINSIC(cs->min_width)) ? cs->min_width : 0; wp = mnp; }
        else if (cs->min_width > 0) out->w = cs->min_width;
    }
    out->w_pct = wp;
    out->l_pct = lp;
    out->r_pct = rp;
    /* An intrinsic width (fit-content / max-content) is a definite shrink-wrapped
     * width once measured, so auto margins centre it like any other declared one. */
    out->center = (ml == CSS_LEN_AUTO && mr == CSS_LEN_AUTO &&
                   (out->w > 0 || wp > 0 || out->mw > 0 || out->mw_pct > 0 || is_table_box(cs) ||
                    cs->width == CSS_LEN_FIT_CONTENT || cs->width == CSS_LEN_MAX_CONTENT)) ? 1 : 0;
}

/* True if the resolved style declares any paintable box (border/padding/radius/
 * shadow/outline). box-sizing alone is not a box (it only matters with a width). */
/* A real (non-static) position makes a block box-carrying too, so its position/insets/
 * z-index ride the box-def tree (painted for relative; carried for the box engine). */
static int css_has_position(const css_style *cs) {
    return cs->position == CSS_POS_RELATIVE || cs->position == CSS_POS_ABSOLUTE ||
           cs->position == CSS_POS_FIXED   || cs->position == CSS_POS_STICKY;
}

/* A side whose border the author zeroed (`border:0`, `border-width:0`) or switched off
 * (`border:none`); an unset side is the UA's, so it keeps its frame. */
static int border_side_cleared(int width, int style) {
    return width == 0 || style == CSS_BST_NONE;
}

/* The author cleared the control's frame on all four sides (pure): Firefox then paints
 * no native field chrome at all. */
int pv_control_frame_cleared(const css_style *cs) {
    return cs != NULL &&
           border_side_cleared(cs->border_top_width, cs->border_top_style) &&
           border_side_cleared(cs->border_right_width, cs->border_right_style) &&
           border_side_cleared(cs->border_bottom_width, cs->border_bottom_style) &&
           border_side_cleared(cs->border_left_width, cs->border_left_style);
}

/* A text field whose author frame replaces the native chrome (frame cleared, a border
 * or a radius: the painter then draws no field of its own) still has the UA's
 * `background-color: Field` unless the author set one (HTML Rendering 15.5.15): Firefox
 * paints jkanime's `border:0;border-radius:25px` search box white, not see-through. */
void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color) {
    if (d == NULL || d->bg_rgb != -1 || d->grad_n > 0 || d->bg_image_url[0] != '\0') return;
    int framed = frame_cleared || d->border_radius > 0 || d->bord_tw > 0 || d->bord_rw > 0
              || d->bord_bw > 0 || d->bord_lw > 0;
    if (framed) d->bg_rgb = ua_color;
}

static int css_moves(const css_style *cs) {
    return cmo_has_anim(&cs->motion) || (cmo_trans_groups(&cs->motion) & (CMO_G_OPACITY | CMO_G_TRANSFORM)) != 0;
}

int css_has_boxdeco(const css_style *cs) {
    if (cs->legend != 0 || cs->item_box != 0) return 1;
    /* A ZERO-valued edge is not decoration: `padding: 0` / `border: 0` (the
     * universal reset half the web ships) paints nothing and insets nothing, and
     * registering a box for it makes the painter flush lines at every element
     * (e.g. every `td {padding:0}` cell of a flowed table split its row).
     * Same for `visibility: visible` (the default, declared or not). */
    return cs->pad_top > 0 || cs->pad_right > 0 ||
           cs->pad_bottom > 0 || cs->pad_left > 0 ||
           /* ...and the percentage half: `padding-top:56.25%` (the aspect-ratio
            * box of every thumbnail grid) has no px half at all. */
           cs->pct[CSS_PCT_PAD_TOP] > 0 || cs->pct[CSS_PCT_PAD_RIGHT] > 0 ||
           cs->pct[CSS_PCT_PAD_BOTTOM] > 0 || cs->pct[CSS_PCT_PAD_LEFT] > 0 ||
           cs->border_top_width > 0 || cs->border_right_width > 0 ||
           cs->border_bottom_width > 0 || cs->border_left_width > 0 ||
           (cs->border_radius != CSS_LEN_UNSET && cs->border_radius > 0) ||
           (cs->border_radius_tr != CSS_LEN_UNSET && cs->border_radius_tr > 0) ||
           (cs->border_radius_br != CSS_LEN_UNSET && cs->border_radius_br > 0) ||
           (cs->border_radius_bl != CSS_LEN_UNSET && cs->border_radius_bl > 0) ||
           cs->pct[CSS_PCT_RADIUS_TL] > 0 || cs->pct[CSS_PCT_RADIUS_TR] > 0 ||
           cs->pct[CSS_PCT_RADIUS_BR] > 0 || cs->pct[CSS_PCT_RADIUS_BL] > 0 ||
           cs->box_shadow_color != -1 ||
           (cs->outline_width != CSS_LEN_UNSET && cs->outline_width > 0) ||
           css_has_position(cs) ||
           cs->visibility == CSS_VIS_HIDDEN || cs->visibility == CSS_VIS_COLLAPSE ||
           cs->overflow_x != CSS_OF_UNSET ||
           cs->overflow_y != CSS_OF_UNSET || cs->cursor != CSS_CUR_UNSET ||
           /* pointer-events / content-visibility:hidden alone make the box worth
            * tracking (hit-test skip / the visibility fold need the def). */
           cs->pointer_events != CSS_PE_UNSET ||
           cs->content_visibility == CSS_CV_HIDDEN ||
           /* A non-zero VERTICAL MARGIN alone makes the box worth tracking. A margin
            * is space OUTSIDE the border box, so the only place the painter can
            * apply it is where that element's box begins -- and without a box entry
            * it had nowhere to live. The engine only ever carried the NEAREST block
            * ancestor's margins on the text run, so an undecorated wrapper
            * (`section { margin-bottom: 24px }` around a couple of <div>s, or any
            * `.row`/`.section`/`.stack` class whose whole job is vertical rhythm)
            * lost its margins entirely -- and a page whose blocks are all decorated
            * boxes had no run to carry anything at all. Zero and `auto` are not
            * margins for this purpose: `margin: 0` is the universal reset and
            * registering a box for it would make the painter flush a line at every
            * element that ships one. Negative counts -- overlapping borders with
            * `margin-top:-1px` is exactly a case that must survive. */
           (cs->margin_top != CSS_LEN_UNSET && cs->margin_top != CSS_LEN_AUTO &&
            cs->margin_top != 0) ||
           (cs->margin_bottom != CSS_LEN_UNSET && cs->margin_bottom != CSS_LEN_AUTO &&
            cs->margin_bottom != 0) ||
           cs->pct[CSS_PCT_MARGIN_TOP] != 0 || cs->pct[CSS_PCT_MARGIN_BOTTOM] != 0 ||
           /* HORIZONTAL margins generate a box too: `margin-right: 320px` on a bare
            * block (no padding/border/width) is how a two-column layout reserves the
            * gap for a floated sidebar (CSS 2.1 section 10.3.3 -- an auto-width
            * block's used width shrinks by its margins). Without a box the painter
            * had nowhere to apply the right margin, so the main column of slashdot's
            * float+margin layout painted at full page width with the rail pushed
            * below instead of beside it. `auto` is excluded (that is the centring
            * idiom, handled by box_center) and zero is the reset, as above. */
           (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO &&
            cs->margin_left != 0) ||
           (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO &&
            cs->margin_right != 0) ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0 ||
           /* Author vertical dimensions or aspect-ratio alone make the box worth
            * tracking (the painter needs them at open_box). */
           cs->height > 0 || cs->min_height > 0 || cs->max_height >= 0 ||
           (cs->aspect_num > 0 && cs->aspect_den > 0) ||
           /* min-width alone too: a div with only `min-width:Npx` is a paintable
            * floor; the painter needs the box entry to honour it. */
           cs->min_width > 0 ||
           /* ...and a declared WIDTH, for the same reason the declared HEIGHT
            * above needs one. It matters most for a flex/grid container: its
            * items are laid out inside the box the painter finds for it, so a
            * `.row{display:flex;width:300px}` with no other decoration had no
            * box at all and its items wrapped against the PAGE width instead of
            * the 300px the author declared. */
           (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID
            ? (cs->width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 ||
               cs->max_width > 0 || cs->pct[CSS_PCT_MAX_WIDTH] > 0)
            : 0) ||
           /* A multi-column container is a box even with no decoration at all:
            * the painter fragments its content into columns, which it can only
            * do from a box def. `.refs { column-count: 3 }` on a bare <div> is
            * the entire wikipedia reference-list idiom. */
           cs->column_count > 0 || cs->column_width > 0 ||
           /* A clamped block needs a box for the painter to cut its lines in. */
           cs->line_clamp > 0 ||
           /* a linear-gradient background needs the box machinery to paint (a solid
            * background alone still rides the runs, unchanged). */
           cs->bg_grad_n >= 2 ||
           /* M1.1 increments 3-4 / M1.2: opacity, mix-blend-mode, isolation and
            * transform all need the box def to reach the painter's group-
            * compositing path (gui/browser_ui.c box_forms_stacking_context) --
            * without a box entry a plain `<div style="opacity:.5">` (no padding/
            * border/position alongside it) would silently never fade, exactly
            * the class of bug this whole box-registration gate exists to avoid
            * for every other author-CSS box property above. */
           cs->opacity != -1 || cs->mix_blend_mode != CSS_MB_UNSET ||
           cs->isolation != CSS_ISO_UNSET ||
           cs->transform_tx != CSS_LEN_UNSET || cs->transform_ty != CSS_LEN_UNSET ||
           cs->pct[CSS_PCT_TRANSLATE_X] != 0 || cs->pct[CSS_PCT_TRANSLATE_Y] != 0 ||
           cs->transform_sx != CSS_LEN_UNSET || cs->transform_sy != CSS_LEN_UNSET ||
           cs->transform_rotate != CSS_LEN_UNSET ||
           /* M1.2c: skew triggers like any other transform function; origin
            * alone is inert (no transform -> nothing to pivot). */
           cs->transform_skx != CSS_LEN_UNSET || cs->transform_sky != CSS_LEN_UNSET ||
           /* background-image: url(...) (2026-07-16): same reasoning as the
            * gradient case above -- a `<div style="background-image:url(x)">`
            * with no other box-triggering property alone still needs the box
            * def to reach the painter's image path. */
            cs->bg_image_url[0] != '\0' ||
            cs->bg_image_url2[0] != '\0' ||
            /* What moves needs a box to move (spec/motion.md 3). */
            css_moves(cs) ||
            /* A table is as wide as its columns: auto margins place it (CSS 2.1 17.5.2). */
            (is_table_box(cs) && (cs->margin_left == CSS_LEN_AUTO || cs->margin_right == CSS_LEN_AUTO)) ||
            /* filter (Phase R3): needs box def for group compositing path */
            cs->filter_blur > 0 || cs->filter_grayscale > 0 ||
            cs->filter_brightness > 0 || cs->filter_contrast > 0 ||
            cs->filter_sepia > 0 || cs->filter_invert > 0 ||
            cs->filter_saturate > 0 || cs->filter_hue_rotate > 0 ||
            /* drop-shadow (2026-07-19): same group-compositing reasoning */
            cs->filter_drop_color != -1 ||
            /* backdrop-filter (2026-07-19): needs the box def for the painter's
             * backdrop-sampling path, same reasoning as filter. */
            cs->backdrop_blur > 0 ||
            /* clip:rect(...) (2026-07-30): a positioned box with a clip rect
             * needs the box def so paint_positioned_one can apply the Cairo
             * clip. Without the box entry the painter never sees it. */
            cs->clip_top != CSS_LEN_UNSET || cs->clip_right != CSS_LEN_UNSET ||
            cs->clip_bottom != CSS_LEN_UNSET || cs->clip_left != CSS_LEN_UNSET ||
            cs->content_str[0] != '\0';
}

/* Resets a descriptor to "registered but undescribed": no parent, no parameters. */
static void cont_def_reset(pv_cont_def *d) {
    memset(d, 0, sizeof *d);
    d->parent_id = -1;
    d->parent_item = -1;
    d->row_gap = -1;
    d->box_id = -1;
    d->item_grow = -1;
    d->item_shrink = -1;
    d->item_basis = CSS_LEN_UNSET;
    d->item_order = CSS_LEN_UNSET;
    d->item_align_self = CSS_AK_UNSET;
    d->item_justify_self = CSS_AK_UNSET;
    d->item_mauto = 0;
    d->item_col_start = -1;
    d->item_row_start = -1;
    d->node_id = DOM_NODE_NONE;
}

/* Allocates a registry of `cap` slots. 0 on success; on OOM the registry stays
 * empty with cap 0, so every container_id() fails closed to -1. */
int cont_reg_init(pv_container_reg *reg, size_t cap) {
    memset(reg, 0, sizeof *reg);
    reg->node = calloc(cap, sizeof *reg->node);
    reg->def = calloc(cap, sizeof *reg->def);
    if (reg->node == NULL || reg->def == NULL) {
        free(reg->node); free(reg->def);
        reg->node = NULL; reg->def = NULL;
        return -1;
    }
    reg->cap = cap;
    return 0;
}

void cont_reg_free(pv_container_reg *reg) {
    free(reg->node); free(reg->def);
    memset(reg, 0, sizeof *reg);
}

/* Id of node in reg, registering it on first sight. -1 when reg is full. */
int container_id(pv_container_reg *reg, const lxb_dom_node_t *node) {
    for (size_t i = 0; i < reg->count; ++i)
        if (reg->node[i] == node) return (int)i;
    if (reg->count >= reg->cap) return -1;
    reg->node[reg->count] = node;
    cont_def_reset(&reg->def[reg->count]);
    reg->def[reg->count].node_id = pv_node_map_id(reg->nodes, node);
    return (int)reg->count++;
}

/* Links the ancestor container chain of one run onto the descriptor table: for each
 * pair (inner, outer) on the chain, records that `inner` is item N of `outer`. The
 * ordinal comes from the SAME per-container tracker the runs use, called here in
 * document order, so a nested container occupies exactly one of its parent's item
 * slots -- interleaved with the parent's own direct runs, in the right order.
 *
 * Idempotent per (inner, outer): the link is written every time a run of `inner` is
 * seen, and item_ordinal only advances when the direct-child element changes, so
 * repeated calls for the same child keep the same ordinal. */
void link_cont_chain(pv_container_reg *reg, pv_item_track *tr,
                            const pv_cont_info *cont) {
    if (reg == NULL || tr == NULL || cont == NULL) return;
    for (int k = 0; k + 1 < cont->anc_n; ++k) {
        int inner = cont->anc_id[k];
        int outer = cont->anc_id[k + 1];
        if (inner < 0 || (size_t)inner >= reg->count) continue;
        if (outer < 0 || (size_t)outer >= reg->count) continue;
        reg->def[inner].parent_id = outer;
        reg->def[inner].parent_item = item_ordinal(tr, outer, cont->anc_item[k + 1]);
        reg->def[inner].is_item = cont->anc_item[k + 1] == reg->node[inner];
        /* The flex props of the wrapper element (outer's direct child = anc_item[k+1])
         * that `inner` sits inside: this is how a nested container's item grow/shrink/
         * basis/order/align-self reach its parent's layout. */
        reg->def[inner].item_grow       = cont->anc_item_grow[k + 1];
        reg->def[inner].item_shrink     = cont->anc_item_shrink[k + 1];
        reg->def[inner].item_basis      = cont->anc_item_basis[k + 1];
        reg->def[inner].item_order      = cont->anc_item_order[k + 1];
        reg->def[inner].item_align_self = cont->anc_item_align[k + 1];
        reg->def[inner].item_justify_self = cont->anc_item_jself[k + 1];
        reg->def[inner].item_mauto      = cont->anc_item_mauto[k + 1];
        const int *gl = cont->anc_item_gl[k + 1];
        const pv_cont_def *od = &reg->def[outer];
        int pos, span;
        fx_grid_line_resolve(gl[0], gl[1], od->cols > 0 ? od->cols : 0, &pos, &span);
        reg->def[inner].item_col_start = pos;
        reg->def[inner].item_col_span  = (span > 1) ? span : 0;
        fx_grid_line_resolve(gl[2], gl[3], od->rows > 0 ? od->rows : 0, &pos, &span);
        reg->def[inner].item_row_start = pos;
        reg->def[inner].item_row_span  = (span > 1) ? span : 0;
    }
}

/* A data table's grid container is synthesised from its cells, so resolve_context never
 * sees it on a run's ancestor chain. Link it as an item of the container that encloses
 * the cell (chain[0]): the chain with the table prepended is exactly what
 * link_cont_chain consumes, with every per-item array shifted by one. Written once per
 * table (parent_id is the "already linked" mark). */
void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid,
                            const pv_cont_info *cont) {
    if (reg == NULL || tr == NULL || cont == NULL || cont->anc_n < 1) return;
    if (cid < 0 || (size_t)cid >= reg->count || reg->def[cid].parent_id >= 0) return;
    if (cont->anc_id[0] == cid) return;
    pv_cont_info ext = *cont;
    int n = cont->anc_n < PV_CONT_DEPTH ? cont->anc_n : PV_CONT_DEPTH - 1;
    for (int a = n; a > 0; --a) {
        ext.anc_id[a] = cont->anc_id[a - 1];
        ext.anc_item[a] = cont->anc_item[a - 1];
        ext.anc_item_grow[a] = cont->anc_item_grow[a - 1];
        ext.anc_item_shrink[a] = cont->anc_item_shrink[a - 1];
        ext.anc_item_basis[a] = cont->anc_item_basis[a - 1];
        ext.anc_item_order[a] = cont->anc_item_order[a - 1];
        ext.anc_item_align[a] = cont->anc_item_align[a - 1];
        ext.anc_item_jself[a] = cont->anc_item_jself[a - 1];
        ext.anc_item_mauto[a] = cont->anc_item_mauto[a - 1];
        memcpy(ext.anc_item_gl[a], cont->anc_item_gl[a - 1], sizeof ext.anc_item_gl[a]);
    }
    ext.anc_id[0] = cid;
    ext.anc_item[0] = NULL;
    ext.anc_n = n + 1;
    link_cont_chain(reg, tr, &ext);
}



/* Stamps the last run with its element's layout annotation: container membership
 * and item slot, flex/grid item properties, float band and author box. Shared by a
 * text run and by the ::before run that opens the same element's first line (CSS
 * 2.1 12.1): the marker must ride the SAME float/container/box or the painter
 * separates the two -- a floated upvote triangle became a full-width row. */
void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                              const pv_cont_info *cont, const pv_box_info *box) {
    pv_set_container(v, cont->id, cont->display, cont->gap, cont->justify, cont->cols,
                     cont->wrap, cont->row_gap, cont->align_items);
    pv_set_grid(v, cont->col_w, PV_GRID_TRACKS, cont->col_span);
    pv_set_grid_rows(v, cont->grid_rows);
    pv_set_cont_box(v, cont->box_id);
    pv_set_row_span(v, cont->row_span);
    pv_set_grid_area(v, cont->grid_row_start, cont->grid_col_start);
    pv_set_flex(v, cont->grow, cont->shrink, cont->basis, cont->order, cont->direction,
                cont->align_self);
    pv_set_flex_mauto(v, cont->mauto);
    pv_set_justify_self(v, cont->justify_self);
    pv_set_cont_item(v, item_ordinal(items, cont->id, cont->item));
    link_cont_chain(reg, items, cont);
    pv_set_float(v, cont->float_side, cont->float_id, cont->float_clear,
                 cont->float_ml, cont->float_ml_pct,
                 cont->float_mr, cont->float_mr_pct,
                 cont->float_oid, cont->float_oside,
                 cont->float_oml, cont->float_oml_pct,
                 cont->float_omr, cont->float_omr_pct);
    pv_set_float_w(v, cont->float_w, cont->float_w_pct, cont->float_box, cont->float_ow, cont->float_ow_pct, cont->float_obox);
    pv_set_box(v, box->l, box->r, box->w, box->center, box->mt, box->mb);
    pv_set_ua_tag(v, box->ua);
    pv_set_box_pct(v, box->w_pct, box->l_pct, box->r_pct, box->mt_pct, box->mb_pct);
    pv_set_box_maxw(v, box->mw, box->mw_pct);
    pv_set_block_node(v, box->block_node);
}

pv_status after_pending_emit(pv_view *v, pv_container_reg *reg, pv_item_track *items,
                                    pv_after_pending *ap, int node_id,
                                    int *pending_break) {
    pv_status st = pv_append(v, PV_TEXT, ap->heading, (ap->box >= 0) ? ap->brk : 0, ap->text, NULL);
    if (st != PV_OK) return st;
    pv_set_node_id(v, node_id);
    if (ap->color >= 0) pv_set_color(v, ap->color);
    pv_set_bgcolor(v, ap->bg);
    if (ap->bg >= 0) v->runs[v->count - 1].bg_inline = ap->bg_inline;
    pv_set_emphasis(v, ap->bold, ap->italic);
    pv_set_indent(v, ap->indent);
    pv_set_text_style(v, ap->align, ap->font_scale, ap->font_abs, ap->line_scale,
                      ap->text_decoration);
    annotate_flow_run(v, reg, items, &ap->cont, &ap->boxinfo);
    pv_set_text_ext(v, &ap->ext);
    pv_set_block_id(v, ap->box >= 0 ? ap->box : ap->bdeco);
    if (ap->box >= 0 && ap->brk && pending_break != NULL) *pending_break = 1;
    free(ap->text);
    ap->text = NULL;
    ap->el = NULL;
    ap->box = -1;
    return PV_OK;
}

/* The registry grows on the HEAP, doubling, up to PV_MAX_BOXES.
 *
 * It used to be two fixed arrays inline in the struct, which put 1.5 MiB of
 * pv_box_def on pv_build's stack frame AND capped a page at 256 boxes -- a bound
 * a real page passes without trying (slashdot's front page saturates it), and past
 * it box_reg_id returns -1, so an element silently loses its box: no decoration, no
 * margins, and its descendants lay out against the page instead of against it. A
 * limit that a normal page hits is not an anti-DoS bound, it is a rendering bug.
 * PV_MAX_BOXES is the real bound and it is still hard: past it the page renders
 * with the boxes it has rather than growing without limit.
 *
 * Returns 0 on success, -1 when the cap or memory is exhausted (the caller then
 * degrades to "no box for this element", never a crash). */
static int box_reg_grow(pv_box_reg *r) {
    size_t ncap = (r->cap == 0) ? 64u : r->cap * 2u;
    if (ncap > PV_MAX_BOXES) ncap = PV_MAX_BOXES;
    if (ncap <= r->cap) return -1;
    const lxb_dom_node_t **nn =
        (const lxb_dom_node_t **)realloc(r->node, ncap * sizeof *nn);
    if (nn == NULL) return -1;
    r->node = nn;
    pv_box_def *nd = (pv_box_def *)realloc(r->def, ncap * sizeof *nd);
    if (nd == NULL) return -1;
    r->def = nd;
    /* V-002: realloc leaves the new tail uninitialised, and a pv_box_def read
     * before boxdef_from_style fills it would make the render depend on heap
     * residue. Zero it here so a slot is never live before it is defined. */
    memset(r->node + r->cap, 0, (ncap - r->cap) * sizeof *nn);
    memset(r->def  + r->cap, 0, (ncap - r->cap) * sizeof *nd);
    r->cap = ncap;
    return 0;
}

/* The id registered under key, or -1. An index that lost an entry to OOM is not trusted. */
int box_reg_find(const pv_box_reg *r, const lxb_dom_node_t *key) {
    int id = -1;
    if (r->index.n == r->count) return pv_ptrmap_get(&r->index, key, &id) ? id : -1;
    for (size_t i = 0; i < r->count; ++i)
        if (r->node[i] == key) return (int)i;
    return -1;
}

int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node) {
    return box_reg_find(r, node) >= 0;
}

void box_reg_free(pv_box_reg *r) {
    free(r->node); free(r->def);
    pv_ptrmap_free(&r->index);
    r->node = NULL; r->def = NULL;
    r->count = r->cap = 0;
}

static int border_side_off(int style) {
    return style == CSS_BST_NONE || style == CSS_BST_HIDDEN;
}

/* Fills *d (decoration + hbox + bg; parent_id defaults to -1) from a resolved style.
 * Padding unset -> 0 (geometry default); the rest keep the css module's sentinels
 * (PV_LEN_UNSET width/radius/outline width, -1 colors, 0 the rest). */
void boxdef_from_style(pv_box_def *d, const css_style *cs) {
    d->parent_id = -1;
    d->node_id = DOM_NODE_NONE;
    pv_box_info hb = { .mt = PV_LEN_UNSET, .mb = PV_LEN_UNSET, .ua = BX_UA_NONE };
    css_hbox_resolve(cs, &hb);
    d->box_l = hb.l; d->box_r = hb.r; d->box_w = hb.w; d->box_center = hb.center;
    d->box_w_pct = hb.w_pct;
    d->box_mw = hb.mw; d->box_mw_pct = hb.mw_pct;
    d->box_h_pct = cs->pct[CSS_PCT_HEIGHT];
    d->box_l_pct = hb.l_pct; d->box_r_pct = hb.r_pct;
    /* The box's own vertical margins, straight from its cascade. They are NOT
     * folded into box_l/box_r like the horizontal ones: a vertical margin has to
     * meet its neighbour's before either is used up (CSS 2.1 8.3.1 collapsing).
     * ua_tag is stamped by the caller, which is where the element's tag is known. */
    d->box_mt = (cs->margin_top    != CSS_LEN_UNSET) ? cs->margin_top    : PV_LEN_UNSET;
    d->box_mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : PV_LEN_UNSET;
    d->box_mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
    d->box_mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
    d->ua_tag = BX_UA_NONE;
    d->font_px = 0;
    d->box_min_w_pct = (cs->pct[CSS_PCT_MIN_WIDTH] > 0) ? cs->pct[CSS_PCT_MIN_WIDTH] : 0;
    int bg = cs->background;
    d->bg_rgb = (bg >= 0) ? bg
              : (bg == CC_COLOR_TRANSPARENT) ? CC_COLOR_TRANSPARENT
              : (bg == CC_COLOR_CURRENT) ? -1
              : -1;
    d->bg_alpha = cs->bg_alpha;
    d->bg_clip = (cs->bg_clip == CSS_BGC_PADDING_BOX || cs->bg_clip == CSS_BGC_CONTENT_BOX) ? cs->bg_clip : 0;
    d->oof_inline = 0;
    d->oof_mauto = (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) ? pv_mauto_of(cs) : 0;
    d->vcenter = 0;
    d->valign = (cs->valign_shift == CSS_LEN_UNSET) ? (int)cs->valign
              : PV_VALIGN_LEN(css_round_clamp((double)cs->valign_shift, -PV_VALIGN_LEN_MAX, PV_VALIGN_LEN_MAX));
    d->holds_floats = 0;
    d->clear = (cs->clear == CSS_CLEAR_NONE) ? CSS_CLEAR_UNSET : cs->clear;
    d->box_sizing = cs->box_sizing;
    d->pad_t = (cs->pad_top    != CSS_LEN_UNSET) ? cs->pad_top    : 0;
    d->pad_r = (cs->pad_right  != CSS_LEN_UNSET) ? cs->pad_right  : 0;
    d->pad_b = (cs->pad_bottom != CSS_LEN_UNSET) ? cs->pad_bottom : 0;
    d->pad_l = (cs->pad_left   != CSS_LEN_UNSET) ? cs->pad_left   : 0;
    /* All four padding percentages measure the containing block WIDTH (CSS 2.1
     * 8.4, including padding-top/-bottom): that is what makes a percentage
     * padding produce a constant-ratio box. */
    d->pad_t_pct = cs->pct[CSS_PCT_PAD_TOP];
    d->pad_r_pct = cs->pct[CSS_PCT_PAD_RIGHT];
    d->pad_b_pct = cs->pct[CSS_PCT_PAD_BOTTOM];
    d->pad_l_pct = cs->pct[CSS_PCT_PAD_LEFT];
    d->bord_tw = cs->border_top_width;    d->bord_rw = cs->border_right_width;
    d->bord_bw = cs->border_bottom_width; d->bord_lw = cs->border_left_width;
    d->bord_ts = cs->border_top_style;    d->bord_rs = cs->border_right_style;
    d->bord_bs = cs->border_bottom_style; d->bord_ls = cs->border_left_style;
    /* The used width of a `none`/`hidden` border is 0 (CSS Backgrounds 3 4.3): the UA's 1px of a
     * button outlived its author's `border:none`. */
    if (border_side_off(d->bord_ts)) d->bord_tw = 0;
    if (border_side_off(d->bord_rs)) d->bord_rw = 0;
    if (border_side_off(d->bord_bs)) d->bord_bw = 0;
    if (border_side_off(d->bord_ls)) d->bord_lw = 0;
    d->bord_tc = cs->border_top_color;    d->bord_rc = cs->border_right_color;
    d->bord_bc = cs->border_bottom_color; d->bord_lc = cs->border_left_color;
    d->border_radius = cs->border_radius;
    d->border_radius_tr = cs->border_radius_tr;
    d->border_radius_br = cs->border_radius_br;
    d->border_radius_bl = cs->border_radius_bl;
    d->radius_tl_pct = cs->pct[CSS_PCT_RADIUS_TL];
    d->radius_tr_pct = cs->pct[CSS_PCT_RADIUS_TR];
    d->radius_br_pct = cs->pct[CSS_PCT_RADIUS_BR];
    d->radius_bl_pct = cs->pct[CSS_PCT_RADIUS_BL];
    d->transform_tx_pct = cs->pct[CSS_PCT_TRANSLATE_X];
    d->transform_ty_pct = cs->pct[CSS_PCT_TRANSLATE_Y];
    d->bsh_dx = cs->shadow2_dx; d->bsh_dy = cs->shadow2_dy;
    d->bsh_blur = cs->shadow2_blur; d->bsh_spread = cs->shadow2_spread;
    d->bsh_color = cs->box_shadow_color; d->bsh_inset = cs->box_shadow_inset;
    d->bsh_n = (cs->box_shadow_n > 0 && cs->box_shadow_n <= PV_BSHADOW_LAYERS)
             ? cs->box_shadow_n : (cs->box_shadow_color != -1 ? 1 : 0);
    for (int k = 0; k < PV_BSHADOW_LAYERS - 1; ++k)
        for (int f = 0; f < 6; ++f) d->bsh_x[k][f] = cs->box_shadow_x[k][f];
    /* An omitted shadow color is currentColor (CSS Backgrounds 3 7.1): the
     * element's own color, black when it inherits none here. */
    if (d->bsh_color == CC_COLOR_CURRENT) d->bsh_color = (cs->color >= 0) ? cs->color : 0;
    for (int k = 0; k < PV_BSHADOW_LAYERS - 1; ++k)
        if (d->bsh_x[k][4] == CC_COLOR_CURRENT) d->bsh_x[k][4] = (cs->color >= 0) ? cs->color : 0;
    d->outline_w = cs->outline_width; d->outline_style = cs->outline_style;
    d->outline_color = cs->outline_color;
    d->outline_offset = cs->outline_offset;
    d->position = cs->position;
    d->display = cs->display;
    d->line_clamp = cs->line_clamp;
    d->col_count = cs->column_count;
    d->col_width = cs->column_width;
    d->col_gap = cs->gap;                 /* column-gap and the box-alignment gap are one property */
    d->col_fill = cs->column_fill;
    d->col_span = cs->column_span;
    d->col_rule_w = cs->column_rule_width;
    d->col_rule_style = cs->column_rule_style;
    d->col_rule_color = cs->column_rule_color;
    d->inset_top = cs->inset_top; d->inset_right = cs->inset_right;
    d->inset_bottom = cs->inset_bottom; d->inset_left = cs->inset_left;
    d->inset_top_pct = cs->pct[CSS_PCT_INSET_TOP];
    d->inset_right_pct = cs->pct[CSS_PCT_INSET_RIGHT];
    d->inset_bottom_pct = cs->pct[CSS_PCT_INSET_BOTTOM];
    d->inset_left_pct = cs->pct[CSS_PCT_INSET_LEFT];
    d->z_index = cs->z_index;
    d->visibility = cs->visibility;
    /* content-visibility: hidden folds into visibility (skip paint, keep space --
     * the documented visibility:collapse simplification). An explicit visibility
     * on the element wins. */
    if (d->visibility == CSS_VIS_UNSET && cs->content_visibility == CSS_CV_HIDDEN)
        d->visibility = CSS_VIS_HIDDEN;
    d->overflow_x = cs->overflow_x; d->overflow_y = cs->overflow_y;
    d->cursor = cs->cursor;
    d->pointer_events = cs->pointer_events;
    d->aspect_num = cs->aspect_num; d->aspect_den = cs->aspect_den;
    /* Author vertical dimensions (this batch, 2026-07-10): height/min-height/
     * max-height in px, 0 unset; min-width too. A negative css_style value is the
     * CSS_LEN_AUTO sentinel for height/width -- the user-agent's auto-sizing is
     * always 0 here (the engine sizes boxes by their content). An intrinsic
     * keyword on the block axis (CSS Sizing 3 section 5.1) is content height
     * with indefinite available space, i.e. `auto`: letting CSS_LEN_FIT_CONTENT
     * arm box_h_set collapsed the box to zero and buried max-height with it
     * (jkanime's trending_div sidebar). */
    int h_intrinsic = CSS_LEN_IS_INTRINSIC(cs->height);
    d->box_h = (!h_intrinsic && cs->height > 0) ? cs->height : 0;
    d->box_h_set = (!h_intrinsic && cs->height != CSS_LEN_UNSET) ? 1 : 0;
    d->box_min_h = (cs->min_height > 0) ? cs->min_height : 0;
    d->box_min_h_pct = (cs->pct[CSS_PCT_MIN_HEIGHT] > 0) ? cs->pct[CSS_PCT_MIN_HEIGHT] : 0;
    d->box_min_h_set = (cs->min_height >= 0 && !CSS_LEN_IS_INTRINSIC(cs->min_height)) ? 1 : 0;
    d->box_max_h = (cs->max_height > 0) ? cs->max_height : 0;
    d->legend = cs->legend;
    d->ua_flow = cs->ua_flow;
    d->box_max_h_zero = cs->max_height == 0 && cs->pct[CSS_PCT_MAX_HEIGHT] == 0;
    d->box_min_w = (cs->min_width > 0) ? cs->min_width : 0;
    d->box_min_w_set = (cs->min_width == CSS_LEN_MAX_CONTENT) ? PV_MINW_MAX_CONTENT
                     : (cs->min_width == CSS_LEN_MIN_CONTENT) ? PV_MINW_MIN_CONTENT
                     : ((cs->min_width >= 0 && !CSS_LEN_IS_INTRINSIC(cs->min_width)) ||
                        cs->pct[CSS_PCT_MIN_WIDTH] > 0) ? 1 : 0;
    /* width:max-content|fit-content (CSS Sizing 3 3.1): the box shrink-wraps its
     * content, exactly the inline-block measurement; fit-content is that clamped
     * to the available width, which the shrink path already does. */
    d->box_w_intrinsic = (cs->width == CSS_LEN_MIN_CONTENT) ? PV_W_MIN_CONTENT
                       : (cs->width == CSS_LEN_MAX_CONTENT || cs->width == CSS_LEN_FIT_CONTENT);
    d->grad_n = (cs->bg_grad_n >= 2) ? cs->bg_grad_n : 0;
    d->grad_angle = cs->bg_grad_angle;
    d->grad_c0 = cs->bg_grad_c[0]; d->grad_c1 = cs->bg_grad_c[1];
    d->grad_c2 = cs->bg_grad_c[2]; d->grad_c3 = cs->bg_grad_c[3];
    d->opacity = cs->opacity;
    d->mix_blend = cs->mix_blend_mode;
    d->isolation = cs->isolation;
    d->transform_tx = cs->transform_tx;
    d->transform_ty = cs->transform_ty;
    d->transform_sx = cs->transform_sx;
    d->transform_sy = cs->transform_sy;
    d->transform_rotate = cs->transform_rotate;
    d->transform_skx = cs->transform_skx;
    d->transform_sky = cs->transform_sky;
    d->transform_ox = cs->transform_ox;
    d->transform_oy = cs->transform_oy;
    /* background-image: url(...) (2026-07-16). Raw, unresolved -- render_doc.c
     * resolves it against the page origin and gates it like an <img>. */
    memcpy(d->bg_image_url, cs->bg_image_url, PV_BG_URL_MAX);
    d->bg_image_url[PV_BG_URL_MAX - 1] = '\0';
    memcpy(d->bg_image_url2, cs->bg_image_url2, PV_BG_URL_MAX);
    d->bg_image_url2[PV_BG_URL_MAX - 1] = '\0';
    for (int k = 0; k < CSS_GRAD_STOPS_MAX; ++k) d->bg_grad_pos[k] = cs->bg_grad_pos[k];
    memcpy(d->grad_more, cs->bg_grad_c + 4, sizeof d->grad_more);
    d->bg_grad_radial = cs->bg_grad_radial;
    d->bg_rad_size = cs->bg_rad_size; d->bg_rad_cx = cs->bg_rad_cx; d->bg_rad_cy = cs->bg_rad_cy;
    d->bg_rad_rx = cs->bg_rad_rx; d->bg_rad_ry = cs->bg_rad_ry;
    d->mask_n = cs->mask_n; d->mask_comp = cs->mask_comp; d->mask_clip = cs->mask_clip;
    for (int mk = 0; mk < 6; ++mk) d->mask_w[mk] = cs->mask_w[mk];
    memcpy(d->clip_shape, cs->clip_shape, sizeof d->clip_shape);
    memcpy(d->mask_url, cs->mask_url, PV_BG_URL_MAX);
    d->mask_url[PV_BG_URL_MAX - 1] = '\0';
    for (int mk = 0; mk < PV_MASK_GEO_N; ++mk) d->mask_geo[mk] = cs->mask_geo[mk];
    cbl_resolve(cs, d->bg2_geo);
    d->bg_size = cs->bg_size;
    d->bg_repeat = cs->bg_repeat;
    /* background-clip:text (2026-07-19): the background lives INSIDE the
     * glyphs (the runs carry it as their fill source); the box paints none
     * of it (no band, no gradient rect, no image). */
    if (cs->bg_clip == CSS_BGC_TEXT) {
        d->bg_rgb = -1;
        d->grad_n = 0;
        d->bg_image_url[0] = '\0';
        d->bg_image_url2[0] = '\0';
    }
    d->animated = css_moves(cs);
    d->motion_key = -1;
    d->filter_blur = cs->filter_blur;
    d->filter_grayscale = cs->filter_grayscale;
    d->filter_brightness = cs->filter_brightness;
    d->filter_contrast = cs->filter_contrast;
    d->filter_sepia = cs->filter_sepia;
    d->filter_invert = cs->filter_invert;
    d->filter_saturate = cs->filter_saturate;
    d->filter_hue_rotate = cs->filter_hue_rotate;
    d->filter_drop_dx = cs->filter_drop_dx;
    d->filter_drop_dy = cs->filter_drop_dy;
    d->filter_drop_blur = cs->filter_drop_blur;
    d->filter_drop_color = cs->filter_drop_color;
    d->backdrop_blur = cs->backdrop_blur;
    d->bg_pos_x = cs->bg_pos_x;
    d->bg_pos_x_pct = cs->pct[CSS_PCT_BG_POS_X];
    d->bg_pos_y_pct = cs->pct[CSS_PCT_BG_POS_Y];
    d->bg_size_w = cs->bg_size_w;
    d->bg_size_h = cs->bg_size_h;
    d->bg_size_w_pct = cs->pct[CSS_PCT_BG_SIZE_W];
    d->bg_size_h_pct = cs->pct[CSS_PCT_BG_SIZE_H];
    d->clip_top = cs->clip_top;
    d->clip_right = cs->clip_right;
    d->clip_bottom = cs->clip_bottom;
    d->clip_left = cs->clip_left;
    d->clip_top_pm = cs->clip_top_pm;
    d->clip_right_pm = cs->clip_right_pm;
    d->clip_bottom_pm = cs->clip_bottom_pm;
    d->clip_left_pm = cs->clip_left_pm;
    d->bg_pos_y = cs->bg_pos_y;
    /* R8: ::before/::after generated content. Copy up to the field size. */
    if (cs->content_str[0] != '\0') {
        size_t clen = strlen(cs->content_str);
        if (clen >= sizeof d->content_str) clen = sizeof d->content_str - 1;
        memcpy(d->content_str, cs->content_str, clen);
        d->content_str[clen] = '\0';
    } else {
        d->content_str[0] = '\0';
    }
    if (cs->content_before_str[0] != '\0') {
        size_t clen = strlen(cs->content_before_str);
        if (clen >= sizeof d->content_before_str) clen = sizeof d->content_before_str - 1;
        memcpy(d->content_before_str, cs->content_before_str, clen);
        d->content_before_str[clen] = '\0';
    } else {
        d->content_before_str[0] = '\0';
    }
    if (cs->content_after_str[0] != '\0') {
        size_t clen = strlen(cs->content_after_str);
        if (clen >= sizeof d->content_after_str) clen = sizeof d->content_after_str - 1;
        memcpy(d->content_after_str, cs->content_after_str, clen);
        d->content_after_str[clen] = '\0';
    } else {
        d->content_after_str[0] = '\0';
    }
}

/* Id of node in the box registry, recording its decoration on first sight. -1 when
 * full. The parent link is stamped separately as the ancestor walk continues. */
/* Registers (or finds) the box for `node`. font_px is the element's COMPUTED
 * font-size, needed because the user-agent margins this box may fall back on are
 * expressed in em; <= 0 means the caller could not resolve it and the painter uses
 * the theme's body size instead. */
int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,
                      double font_px) {
    int seen = box_reg_find(r, node);
    if (seen >= 0) return seen;
    if (r->count == r->cap && box_reg_grow(r) != 0) return -1;
    size_t id = r->count++;
    r->node[id] = node;
    pv_ptrmap_put(&r->index, node, (int)id);
    boxdef_from_style(&r->def[id], cs);
    /* The user-agent identity of the element behind the box, so the painter can ask
     * bx_block_ua_box for the margin the UA sheet gives it when the author declares
     * none -- the same question, answered from the same table, that a text run
     * already carries as pv_run.ua_tag. A non-element node keeps BX_UA_NONE (zero
     * UA margin), which is also the answer for div/section/td and every unknown tag. */
    if (node != NULL && node->type == LXB_DOM_NODE_TYPE_ELEMENT) {
        lxb_dom_element_t *bel = lxb_dom_interface_element((lxb_dom_node_t *)node);
        r->def[id].ua_tag = (int)ua_tag_of(lxb_dom_element_tag_id(bel));
    }
    if (font_px > 0.0 && font_px < (double)CSS_LEN_MAX)
        r->def[id].font_px = (int)(font_px + 0.5);
    return (int)id;
}

/* Registers (or finds) the GENERATED box of el's ::before / ::after (which =
 * CSS_PSEUDO_BEFORE / CSS_PSEUDO_AFTER) under the box `parent` (spec/page_view.md
 * "Cajas generadas"). The registry is keyed by node pointer; a generated box has no
 * node, so its key is el's address with `which` in the low bits -- an element is at
 * least 4-byte aligned, so the key can never equal a real node, and it is only ever
 * COMPARED, never dereferenced (the published node_id lookup simply misses: a
 * pseudo-element is not a DOM node). -1 when full or misaligned. */
/* The generated text of el's `which` pseudo rides a run, as any box's text does: left on a
 * definition (the pseudo's own or the element's), the painter drew it a second time inside
 * the box, in the theme's colour (slashdot's `icon-angle-right:before` inline-block arrow). */
static void pseudo_text_to_run(pv_box_reg *r, const lxb_dom_node_t *el, int which, size_t id) {
    r->def[id].content_str[0] = '\0';
    r->def[id].content_before_str[0] = '\0';
    r->def[id].content_after_str[0] = '\0';
    int own = box_reg_find(r, el);
    if (own < 0) return;
    if (which == CSS_PSEUDO_AFTER) {
        r->def[own].content_after_str[0] = '\0';
    } else {
        r->def[own].content_str[0] = '\0';
        r->def[own].content_before_str[0] = '\0';
    }
}

/* Adds an element that moves; 1 when it did. */
static int motion_add(cmo_table *t, int32_t key, const css_style *cs, const css_sheet *sheet) {
    if (!cmo_has_anim(&cs->motion) && cmo_trans_groups(&cs->motion) == 0) return 0;
    cmo_vals base;
    size_t nkf = 0;
    const cmo_kf *kf = css_keyframes(sheet, &nkf);
    int32_t x[CMO_NX];
    css_motion_vals(cs, &base);
    css_motion_x(cs, x);
    return cmo_table_add(t, key, &cs->motion, &base, x, kf, nkf) == 0;
}

int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                          const css_style *ps, int parent, double font_px) {
    uintptr_t k = (uintptr_t)el;
    if (el == NULL || (k & 3u) != 0) return -1;
    const lxb_dom_node_t *key = (const lxb_dom_node_t *)(k | (uintptr_t)which);
    int seen = box_reg_find(r, key);
    if (seen >= 0) return seen;
    if (r->count == r->cap && box_reg_grow(r) != 0) return -1;
    size_t id = r->count++;
    r->node[id] = key;
    pv_ptrmap_put(&r->index, key, (int)id);
    boxdef_from_style(&r->def[id], ps);
    r->def[id].parent_id = parent;
    r->def[id].ua_tag = (int)BX_UA_NONE;
    r->def[id].oof_inline = pseudo_is_oof(ps) && (!pseudo_is_block(ps) || is_inline_container_style(ps));
    if (font_px > 0.0 && font_px < (double)CSS_LEN_MAX)
        r->def[id].font_px = (int)(font_px + 0.5);
    pseudo_text_to_run(r, el, which, id);
    int32_t node = r->ids != NULL ? (int32_t)pv_node_map_id(r->ids, el) : -1;
    if (node >= 0 && r->motion != NULL && motion_add(r->motion, pv_motion_key(node, which == CSS_PSEUDO_AFTER), ps, r->sheet))
        r->def[id].motion_key = pv_motion_key(node, which == CSS_PSEUDO_AFTER);
    return (int)id;
}

/* The elements whose style was asked for, each with an animation or a transition (spec/motion.md 3). */
void pv_motion_elements(pv_view *v, const pv_style_cache *cache, const pv_node_map *ids, const css_sheet *sheet) {
    for (size_t i = 0; i < cache->count; ++i) {
        const css_style *cs = &cache->style[i];
        if (cs->display == CSS_DISP_NONE || cache->node[i]->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        int32_t node = (int32_t)pv_node_map_id(ids, cache->node[i]);
        if (node >= 0) (void)motion_add(&v->motion, node, cs, sheet);
    }
}

int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which,
                      const css_style *ps, int parent, double font_px) {
    int id = pseudo_box_reg(r, el, which, ps, parent, font_px);
    if (id < 0) return id;
    r->def[id].display = CSS_DISP_INLINE_BOX;   /* its text was moved to the run already */
    return id;
}

/* True iff a generated box paints or sizes something of its own: the same gate as
 * any element's box, plus a declared width or a plain background colour (a
 * `content:""` bar or swatch is nothing but that). display:none never does. */
int pseudo_generates_box(const css_style *ps) {
    if (ps->display == CSS_DISP_NONE) return 0;
    /* Only a box that is not plain inline-level: an inline generated box (the
     * `[`/`]` round every Wikipedia reference) is part of its line, and a box here
     * would break the line at each one. Its text still flows as before. */
    int level = (ps->display != CSS_DISP_UNSET && ps->display != CSS_DISP_INLINE)
             || ps->position == CSS_POS_ABSOLUTE || ps->position == CSS_POS_FIXED
             || ps->float_side == CSS_FLOAT_LEFT || ps->float_side == CSS_FLOAT_RIGHT;
    if (!level) return 0;
    return css_has_boxdeco(ps) || ps->width > 0 || ps->pct[CSS_PCT_WIDTH] > 0
        || ps->background >= 0 || ps->bg_image_url[0] != '\0';
}

/* HTML 7.3.1.7: a target other than the current window or its ancestors asks for another window. */
static int opens_window(const lxb_dom_node_t *a) {
    size_t n = 0;
    const lxb_char_t *t = lxb_dom_element_get_attribute(lxb_dom_interface_element((lxb_dom_node_t *)(uintptr_t)a),
                                                        (const lxb_char_t *)"target", 6, &n);
    if (t == NULL || n == 0) return 0;
    static const char *const same[] = { "_self", "_top", "_parent" };
    for (size_t i = 0; i < sizeof same / sizeof same[0]; ++i)
        if (strlen(same[i]) == n && strncasecmp((const char *)t, same[i], n) == 0) return 0;
    return 1;
}

/* The element's own Referrer Policy, 0 = none (spec/req_meta.md). */
static int own_policy(const lxb_dom_node_t *a) {
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)(uintptr_t)a);
    size_t n = 0;
    const char *p = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"rel", 3, &n);
    static const char word[] = "noreferrer", ws[] = " \t\r\n\f";
    for (size_t i = 0; a->local_name == LXB_TAG_A && p != NULL && i < n;) {
        size_t e = i;
        while (e < n && memchr(ws, p[e], sizeof ws - 1) == NULL) ++e;
        if (e - i == sizeof word - 1 && strncasecmp(p + i, word, e - i) == 0) return RQM_RP_NO_REFERRER;
        i = e + 1;
    }
    p = (const char *)lxb_dom_element_get_attribute(el, (const lxb_char_t *)"referrerpolicy", 14, &n);
    return (int)rqm_rp_attr(p, n);
}

/* The policy of a picture goes with the address its runs carry (its srcset already chosen). */
static void picture_policy(pv_view *v, dom_node_id id, int rp) {
    for (size_t i = 0; i < v->count; ++i) {
        const pv_run *r = &v->runs[i];
        if (r->kind != PV_IMAGE || r->node_id != id || r->src == NULL || r->src[0] == '\0') continue;
        int href = pv_links_href(&v->links, r->src, strlen(r->src));
        if (href < 0 || pv_links_policy_add(&v->links, PV_LINK_POLICY(href, 1, rp)) != 0) return;
    }
}

void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids) {
    pv_ptrmap boxed;
    memset(&boxed, 0, sizeof boxed);
    for (size_t i = 0; i < boxes->count; ++i)
        if (boxes->node[i] != NULL) pv_ptrmap_put(&boxed, boxes->node[i], 1);
    for (lxb_dom_node_t *a = root; a != NULL; a = node_next(a, root)) {
        if (a->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const int rp = (a->local_name == LXB_TAG_A || a->local_name == LXB_TAG_IMG) ? own_policy(a) : 0;
        if (a->local_name == LXB_TAG_IMG && rp != 0) picture_policy(v, pv_node_map_id(ids, a), rp);
        if (a->local_name != LXB_TAG_A) continue;
        size_t len = 0;
        const lxb_char_t *h = lxb_dom_element_get_attribute(lxb_dom_interface_element(a),
                                                            (const lxb_char_t *)"href", 4, &len);
        if (h == NULL || len == 0) continue;
        int href = -1, seen;
        const int window = opens_window(a);
        if (window || rp != 0) href = pv_links_href(&v->links, (const char *)h, len);
        if (window && href >= 0) (void)pv_links_blank_add(&v->links, href);
        if (rp != 0 && href >= 0) (void)pv_links_policy_add(&v->links, PV_LINK_POLICY(href, 0, rp));
        for (lxb_dom_node_t *n = a; n != NULL; n = node_next(n, a)) {
            if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
            int picture = n->local_name == LXB_TAG_IMG || n->local_name == LXB_TAG_SVG
                          || n->local_name == LXB_TAG_CANVAS;
            if (!picture && !pv_ptrmap_get(&boxed, n, &seen)) continue;
            if (href < 0) href = pv_links_href(&v->links, (const char *)h, len);
            if (href < 0 || pv_links_add(&v->links, pv_node_map_id(ids, n), href) != 0) break;
        }
    }
    pv_ptrmap_free(&boxed);
}

char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen) {
    return dr_lift((dr_table *)refs, style, len, outlen);
}

void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d) {
    if (refs->n == 0) return;
    const char *u[3] = { d->bg_image_url, d->bg_image_url2, d->mask_url };
    for (int i = 0; i < 3; ++i) {
        const char *data = dr_find(refs, u[i]);
        if (data != NULL && dr_find(&v->data, u[i]) == NULL) (void)dr_add(&v->data, data, strlen(data));
    }
}
