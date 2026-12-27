/*
 * pv_inline — inline content in the builder: emphasis, inline-block rows, column gaps,
 * plain wrappers and table cell spans.
 */

#define _POSIX_C_SOURCE 200809L

#include "page_view_internal.h"

static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
                                               const css_sheet *sheet, pv_style_cache *cache);


/* Inline emphasis carried by a tag: bold from <b>/<strong>/<th>, italic from
 * <i>/<em>. <th> is a header cell, conventionally bold. */
/* Tags the user-agent sheet renders bold. Headings belong here: making the UA bold
 * part of the RESOLVED weight is what lets an author turn it off -- the painter used
 * to force bold for every heading and only OR the author's value in, so
 * `h1{font-weight:normal}` was unrepresentable. */
static int is_bold_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_B || t == LXB_TAG_STRONG || t == LXB_TAG_TH
        || t == LXB_TAG_H1 || t == LXB_TAG_H2 || t == LXB_TAG_H3
        || t == LXB_TAG_H4 || t == LXB_TAG_H5 || t == LXB_TAG_H6;
}
static int is_italic_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_I || t == LXB_TAG_EM || t == LXB_TAG_VAR || t == LXB_TAG_CITE ||
           t == LXB_TAG_DFN;
}
/* Tags the UA sheet sets in monospace (HTML 15.3.3, 15.3.4). */
int is_mono_tag(lxb_tag_id_t t) {
    return t == LXB_TAG_CODE || t == LXB_TAG_KBD || t == LXB_TAG_SAMP || t == LXB_TAG_TT ||
           t == LXB_TAG_PRE || t == LXB_TAG_LISTING || t == LXB_TAG_PLAINTEXT || t == LXB_TAG_XMP;
}

/* A bare generic monospace (the UA family of code/kbd/samp/tt/pre, or an author list that
 * is exactly `monospace`) whose size still derives from `medium` is scaled to the generic's
 * own default; the relative product (em, %, the UA heading scale) rides on top of it. */
void mono_generic_size(const pv_text_ext *ext, int *font_scale) {
    if (!ext->size_from_medium || ext->font_family != CSS_FF_MONO) return;
    if (ext->font_list[0] != '\0' && strcmp(ext->font_list, "monospace") != 0) return;
    double pct = (*font_scale != 0) ? (double)*font_scale : (double)CSS_FONT_ONE;
    *font_scale = round_font(pct * FC_MONO_DEFAULT_PX / CL_INITIAL_FONT_SIZE);
}

/* Inline-level box (CSS 2.1 9.2.2): display inline or inline-block, or a tag the UA
 * sheet makes inline, and not taken out of flow (which blockifies it). */
static int is_inline_level_style(lxb_tag_id_t t, const css_style *cs) {
    return !is_out_of_flow(cs) && cs->display != CSS_DISP_NONE
        && cs->display != CSS_DISP_FLEX && cs->display != CSS_DISP_GRID
        && (cs->display == CSS_DISP_INLINE_BLOCK || !is_block_like(t, cs->display));
}

/* The baseline shift an inline element gives the text inside it (CSS 2.1 10.8.1), added to the one
 * of the inline elements it is in. The worker has no font: the middle of a box and the x-height are
 * those of the sans face every page falls back to; sub and super are Gecko's em fractions. */
static void inline_raise(const lxb_dom_node_t *p, const css_style *cs,
                         const pv_style_cache *cache, pv_text_ext *ext) {
    const double mid = 0.3465, half_ex = 0.26, sub_em = 0.2, super_em = 0.34, normal_lh = 1.15;
    double own = pv_cached_font_px(cache, p);
    double par = (p->parent != NULL) ? pv_cached_font_px(cache, p->parent) : 0.0;
    if (!(own > 0.0)) own = CL_INITIAL_FONT_SIZE;
    if (!(par > 0.0)) par = own;
    switch (cs->valign) {
        case CSS_VA_SUB:    ext->raise_px -= sub_em * par; break;
        case CSS_VA_SUPER:  ext->raise_px += super_em * par; break;
        case CSS_VA_MIDDLE: ext->raise_px += half_ex * par - mid * own; break;
        case CSS_VA_TOP:
        case CSS_VA_BOTTOM:
            ext->raise_line = (cs->valign == CSS_VA_TOP) ? PV_VALIGN_LINE_TOP : PV_VALIGN_LINE_BOTTOM;
            ext->raise_done = 1;   /* placed by the line box, whatever surrounds it */
            break;
        default: {
            double lh = (cs->line_scale > 0) ? bx_line_height_px(cs->line_scale, own) : own * normal_lh;
            if (cs->valign_shift != CSS_LEN_UNSET) ext->raise_px += (double)cs->valign_shift;
            ext->raise_px += lh * (double)cs->pct[CSS_PCT_VALIGN] / 1000.0;
        }
    }
}

/* position:relative of an inline-level element (CSS 2.1 9.4.3): left wins over right, top over
 * bottom. A percentage of an auto height is auto, and the ones of a width are left out. */
static void inline_rel_shift(const css_style *cs, pv_text_ext *ext) {
    long dx = (long)bx_rel_shift(cs->inset_left, 0, cs->inset_right, 0, 0.0) * 10 + ext->rel_dx;
    long dy = (long)bx_rel_shift(cs->inset_top, 0, cs->inset_bottom, 0, 0.0) * 10 + ext->rel_dy;
    if (dx >= -PV_RAISE_MAX && dx <= PV_RAISE_MAX) ext->rel_dx = (int)dx;
    if (dy >= -PV_RAISE_MAX && dy <= PV_RAISE_MAX) ext->rel_dy = (int)dy;
}

/* True when `p` shares a line with inline content: a sibling that is non-blank text
 * or an inline-level element. */
static int in_mixed_line(const lxb_dom_node_t *p, const css_sheet *sheet,
                         pv_style_cache *cache) {
    if (p->parent == NULL) return 0;
    for (const lxb_dom_node_t *c = p->parent->first_child; c != NULL; c = c->next) {
        if (c == p) continue;
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 1;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            const css_style *ccs = cached_element_style_ref(
                lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
            if (is_inline_level_style(node_tag(c), ccs)) return 1;
        }
    }
    return 0;
}

/* A FLOATED flex/grid container (in flow otherwise). Alone in its parent it is laid
 * out as the single item of the parent's anonymous row, packed to its float side:
 * shrink-to-fit (CSS 2.1 10.3.5) at the edge of the containing block, and -- unlike a
 * float band -- contained by a parent that establishes a formatting context (a flex
 * item holding one floated icon button). */
static int is_float_container_style(const css_style *cs) {
    return (cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID)
        && (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT)
        && cs->position != CSS_POS_ABSOLUTE && cs->position != CSS_POS_FIXED;
}

/* The float side of `p`'s LONE in-flow child when that child is a floated flex/grid
 * container and `p` has no text of its own; 0 otherwise. */
static int row_lone_float_side(const lxb_dom_node_t *p, const css_sheet *sheet,
                               pv_style_cache *cache) {
    int side = 0, nel = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 0;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            const css_style *ccs = cached_element_style_ref(
                lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
            if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
                || ccs->position == CSS_POS_FIXED)
                continue;
            if (++nel > 1 || !is_float_container_style(ccs)) return 0;
            side = ccs->float_side;
        }
    }
    return side;
}

static int atoms_under(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache, int depth);

/* An undecorated inline element that only wraps atoms: it adds nothing to the line, whose atoms
 * are the ones inside it (CSS 2.1 9.2.2). `depth` bounds nested wrappers. */
static int wraps_atoms(const lxb_dom_node_t *c, const css_style *cs, const css_sheet *sheet,
                       pv_style_cache *cache, int depth) {
    return depth < PV_ROW_WRAPPERS && is_inline_level_style(node_tag(c), cs)
        && cs->display != CSS_DISP_INLINE_BLOCK && !is_inline_container_style(cs)
        && cs->float_side != CSS_FLOAT_LEFT && cs->float_side != CSS_FLOAT_RIGHT
        && cs->position != CSS_POS_RELATIVE && cs->position != CSS_POS_STICKY
        && !css_inline_boxdeco(cs) && atoms_under(c, sheet, cache, depth + 1) > 0;
}

static int children_all_inline_block(const lxb_dom_node_t *p, const css_sheet *sheet,
                                     pv_style_cache *cache) {
    return atoms_under(p, sheet, cache, 0) > 0;
}

/* The atoms of the line of `p` when it holds nothing else, 0 otherwise. */
static int atoms_under(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache, int depth) {
    int nel = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 0;
        } else if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *ce = lxb_dom_interface_element((lxb_dom_node_t *)c);
            const css_style *ccs = cached_element_style_ref(ce, sheet, cache);
            /* Not part of the line at all (CSS 2.1 9.7 / display:none): an
             * absolute overlay beside the inline-blocks does not stop them
             * forming their row. */
            if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
                || ccs->position == CSS_POS_FIXED)
                continue;
            if (is_float_container_style(ccs))
                return row_lone_float_side(p, sheet, cache) != 0;
            if (ccs->display != CSS_DISP_INLINE_BLOCK && !is_inline_container_style(ccs)) {
                if (!wraps_atoms(c, ccs, sheet, cache, depth)) return 0;
                nel += atoms_under(c, sheet, cache, depth + 1) - 1;
            }
            if (++nel > PV_MAX_INLINE_ROW_ITEMS) return 0;
        }
    }
    return nel;
}

/* True iff EVERY pair of adjacent in-flow element children of an anonymous inline-block
 * row is separated by white-space text: that space collapses to one word space of the line
 * (CSS Text 3 4.1.1) and is what PV_GAP_WORD_SPACE stands for. A single pair written
 * without it (minified markup) keeps the row gapless -- the mixed case is a known limit. */
static int atoms_spaced(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache,
                        int depth, int *nel, int *blank_since) {
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (text_node_is_blank(c)) *blank_since = 1;
            continue;
        }
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
        if (ccs->display == CSS_DISP_NONE || ccs->position == CSS_POS_ABSOLUTE
            || ccs->position == CSS_POS_FIXED)
            continue;
        if (wraps_atoms(c, ccs, sheet, cache, depth)) {
            if (!atoms_spaced(c, sheet, cache, depth + 1, nel, blank_since)) return 0;
            continue;
        }
        if (*nel > 0 && !*blank_since) return 0;
        ++*nel;
        *blank_since = 0;
    }
    return 1;
}

static int row_atoms_space_separated(const lxb_dom_node_t *p, const css_sheet *sheet,
                                     pv_style_cache *cache) {
    int nel = 0, blank_since = 0;
    return atoms_spaced(p, sheet, cache, 0, &nel, &blank_since) && nel > 1;
}

/* True iff a column can have FREE space on its main axis: a px height or a px
 * min-height floor. Without one, auto margins distribute nothing, and block flow is
 * the same layout. Percentage heights are not resolved by this engine yet. */
static int col_has_free_space(const css_style *cs) {
    if (cs->min_height > 0) return 1;
    return cs->height > 0 && cs->height != CSS_LEN_AUTO && !CSS_LEN_IS_INTRINSIC(cs->height);
}

int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs,
                               const css_sheet *sheet, pv_style_cache *cache) {
    int verdict;
    if (cache != NULL && pv_ptrmap_get(&cache->flowcol, el, &verdict)) return verdict;
    verdict = flex_column_flows_as_block_uncached(el, cs, sheet, cache);
    if (cache != NULL) pv_ptrmap_put(&cache->flowcol, el, verdict);
    return verdict;
}

/* A child that may end up shorter than its content -- the scrolling pane of an application -- is
 * sized by the flex algorithm, not by the flow (Flexbox 4.5: its automatic minimum is 0). */
static int column_item_gives_way(const css_style *col, const css_style *item) {
    int clips = item->overflow_y > CSS_OF_VISIBLE || item->overflow_x > CSS_OF_VISIBLE;
    if (item->display == CSS_DISP_NONE || is_out_of_flow(item)) return 0;
    if (!clips && item->min_height != 0) return 0;
    return item->flex_grow > 0 || col_has_free_space(col) || col->max_height > 0;
}

static int flex_column_flows_as_block_uncached(const lxb_dom_node_t *el, const css_style *cs,
                                               const css_sheet *sheet, pv_style_cache *cache) {
    if (!(cs->display == CSS_DISP_FLEX
          && cs->flex_direction == CSS_FD_COLUMN
          && (cs->flex_wrap == CSS_FW_UNSET || cs->flex_wrap == CSS_FW_NOWRAP)
          && (cs->justify == CSS_JUSTIFY_UNSET || cs->justify == CSS_JUSTIFY_START)
          && (cs->align_items == CSS_AK_UNSET || cs->align_items == CSS_AK_STRETCH)))
        return 0;
    /* `order` reorders a column too, and a per-item `align-self` other than
     * stretch shrink-wraps that item: either makes the column not block flow. */
    for (const lxb_dom_node_t *c = el->first_child; c != NULL; c = c->next) {
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c),
                                             sheet, cache);
        if (ccs->order != CSS_LEN_UNSET && ccs->order != 0) return 0;
        if (ccs->align_self != CSS_AK_UNSET && ccs->align_self != CSS_AK_AUTO &&
            ccs->align_self != CSS_AK_STRETCH) return 0;
        if (column_item_gives_way(cs, ccs)) return 0;
        /* A horizontal auto margin shrink-wraps the item just the same (Flexbox 8.1). One that says how
         * wide it is, or may be, is placed alike by the block flow. */
        if ((ccs->margin_left == CSS_LEN_AUTO || ccs->margin_right == CSS_LEN_AUTO) && !is_out_of_flow(ccs) &&
            ccs->width == CSS_LEN_UNSET && ccs->max_width == CSS_LEN_UNSET &&
            ccs->pct[CSS_PCT_WIDTH] == 0 && ccs->pct[CSS_PCT_MAX_WIDTH] == 0) return 0;
        /* A growing item or a vertical auto margin (the sticky footer) does NOT
         * leave block flow: the column's free space is handed to the painter as
         * each child's share (col_free_share) and spent when the column's box
         * closes, so the page keeps the full block engine. */
    }
    return 1;
}

/* A child of a flex column that flows as plain block (see above) is still a flex ITEM, and
 * every item is blockified (CSS Display 3 2.7): a `<span>` there is a block of its own, not an
 * inline fragment of its parent's line. A container that IS registered blockifies its items
 * through the container path instead, so this only answers for the block-flow case. The
 * parent's display is checked first because the flow test walks the siblings. */
static int is_flow_column_item(const lxb_dom_node_t *el, const css_sheet *sheet,
                               pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(
        lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
    if (pcs->display != CSS_DISP_FLEX || pcs->flex_direction != CSS_FD_COLUMN) return 0;
    return flex_column_flows_as_block(par, pcs, sheet, cache);
}

/* The share of its parent column's free space a child takes, when the parent is a
 * flex column that flows as block (above) with a definite height to distribute:
 * returns its PV_MAUTO_TOP/BOTTOM bits and stores its flex-grow (x100) in *grow.
 * 0 and *grow 0 for anything else. The painter spends that space when the
 * column's box closes (Flexbox 9.7 flexible lengths, then 8.1 auto margins). */
int col_free_share(const lxb_dom_node_t *el, const css_style *cs,
                          const css_sheet *sheet, pv_style_cache *cache, int *grow) {
    *grow = 0;
    if (el == NULL || el->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) return 0;
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                         sheet, cache);
    if (pcs->display != CSS_DISP_FLEX || pcs->flex_direction != CSS_FD_COLUMN ||
        !col_has_free_space(pcs) || !flex_column_flows_as_block(par, pcs, sheet, cache))
        return 0;
    int m = ((cs->margin_top == CSS_LEN_AUTO) ? PV_MAUTO_TOP : 0)
          | ((cs->margin_bottom == CSS_LEN_AUTO) ? PV_MAUTO_BOTTOM : 0);
    if (cs->flex_grow > 0) *grow = cs->flex_grow;
    return m;
}

/* The gap of a column that flows as block (above) is the space BETWEEN its items
 * (Flexbox 8.1), so every item but the first takes it as extra top margin. Folded
 * into the item's own style where the walk reads it, so the block margin and the
 * item's box both see it. (v1: a UA margin the item had is replaced, and margins
 * around the gap collapse, where flex keeps both.) */
static void fold_column_gap(const lxb_dom_node_t *el, css_style *cs,
                            const css_sheet *sheet, pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                                    sheet, cache);
    if (pcs->gap <= 0 || pcs->display != CSS_DISP_FLEX ||
        pcs->flex_direction != CSS_FD_COLUMN)
        return;
    if (is_out_of_flow(cs) || cs->display == CSS_DISP_NONE) return;
    int prev = 0;
    for (const lxb_dom_node_t *c = el->prev; c != NULL && !prev; c = c->prev) {
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *ccs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c),
                                                        sheet, cache);
        if (ccs->display != CSS_DISP_NONE && !is_out_of_flow(ccs)) prev = 1;
    }
    if (!prev || !flex_column_flows_as_block(par, pcs, sheet, cache)) return;
    int base = (cs->margin_top == CSS_LEN_UNSET || cs->margin_top == CSS_LEN_AUTO)
             ? 0 : cs->margin_top;
    cs->margin_top = base + pcs->gap;
}

/* Cheap prefilter: could fold_column_gap change this element's style? Only under a column flex
 * parent with a gap. resolve_context copies the (7 KB) style just when this is true. */
static int column_gap_candidate(const lxb_dom_node_t *el, const css_sheet *sheet,
                                pv_style_cache *cache) {
    const lxb_dom_node_t *par = el->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                                    sheet, cache);
    return pcs->gap > 0 && pcs->display == CSS_DISP_FLEX && pcs->flex_direction == CSS_FD_COLUMN;
}

/* A flex/grid container that lays its children out itself (see above). */
int is_layout_container(const lxb_dom_node_t *el, const css_style *cs,
                               const css_sheet *sheet, pv_style_cache *cache) {
    return (cs->display == CSS_DISP_FLEX
            && !flex_column_flows_as_block(el, cs, sheet, cache))
        || cs->display == CSS_DISP_GRID;
}

/* An element with a declared width (or max-width) needs a box even with no
 * decoration: the width bounds EVERYTHING inside it, nested boxes included, and
 * only a box can carry that to them. Without one, `.container{max-width:48rem;
 * margin:0 auto}` -- the page wrapper of every CSS framework -- capped its own text
 * runs but let a decorated child box span the whole page; and a flex item's size
 * (`.meter{width:280px}` in a centring column) had nowhere to be read from
 * (spec/page_view.md, tanda 40). */
/* True iff p's in-flow content is a run of `display: table-cell` children with no row or table around
 * them: CSS 2.1 17.2.1 wraps the run in an anonymous row, whose cells sit side by side. */
static int is_anon_cell_row(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *cache) {
    if (p == NULL || p->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    switch (cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)p), sheet, cache)->display) {
        case CSS_DISP_UNSET: {
            lxb_tag_id_t t = node_tag(p);
            if (t == LXB_TAG_TABLE || t == LXB_TAG_TBODY || t == LXB_TAG_THEAD || t == LXB_TAG_TFOOT ||
                t == LXB_TAG_TR) return 0;
            break;
        }
        case CSS_DISP_BLOCK: case CSS_DISP_LIST_ITEM: case CSS_DISP_INLINE_BLOCK: case CSS_DISP_TABLE_CELL: break;
        default: return 0;
    }
    int nel = 0;
    for (const lxb_dom_node_t *c = p->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT && !text_node_is_blank(c)) return 0;
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)c), sheet, cache);
        if (cs->display == CSS_DISP_NONE || is_out_of_flow(cs)) continue;
        if (cs->display != CSS_DISP_TABLE_CELL || ++nel > PV_MAX_INLINE_ROW_ITEMS) return 0;
    }
    return nel > 1;
}

/* A flex/grid ITEM: its parent element is a layout container. Such an item is
 * blockified whatever its display says (CSS Display 3 2.7, Flexbox 4). */
int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet,
                          pv_style_cache *cache) {
    /* A display:contents parent is transparent: the item belongs to the first
     * box-generating ancestor (Display 3 2.5). Bounded by the DOM depth. */
    const lxb_dom_node_t *par = el->parent;
    while (par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT) {
        const css_style *pcs = cached_element_style_ref(
            lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
        if (pcs->display != CSS_DISP_CONTENTS)
            return is_layout_container(par, pcs, sheet, cache) ||
                   (cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)el), sheet, cache)->display
                        == CSS_DISP_TABLE_CELL && is_anon_cell_row(par, sheet, cache));
        par = par->parent;
    }
    return 0;
}

/* `<input type=hidden>`: generates no box (HTML 15.3.1). */
static int is_hidden_input(const lxb_dom_node_t *n) {
    if (node_tag(n) != LXB_TAG_INPUT) return 0;
    size_t len = 0;
    const lxb_char_t *t = lxb_dom_element_get_attribute(lxb_dom_interface_element((lxb_dom_node_t *)n),
                                                        (const lxb_char_t *)"type", 4, &len);
    return t != NULL && len == 6 && strncasecmp((const char *)t, "hidden", 6) == 0;
}

/* Whether everything el renders is inside its descendant `inner`: at each level down to it, the
 * siblings are blank text, comments or elements that generate nothing. */
static int holds_only(const lxb_dom_node_t *el, const lxb_dom_node_t *inner, const css_sheet *sheet,
                      pv_style_cache *cache) {
    for (const lxb_dom_node_t *n = inner; n != NULL && n != el; n = n->parent) {
        const lxb_dom_node_t *par = n->parent;
        for (const lxb_dom_node_t *k = (par != NULL) ? par->first_child : NULL; k != NULL; k = k->next) {
            if (k == n) continue;
            if (k->type == LXB_DOM_NODE_TYPE_TEXT) {
                if (!text_node_is_blank(k)) return 0;
            } else if (k->type == LXB_DOM_NODE_TYPE_ELEMENT) {
                if (is_hidden_input(k)) continue;
                const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)k),
                                                               sheet, cache);
                if (cs == NULL || cs->display != CSS_DISP_NONE) return 0;
            }
        }
    }
    return 1;
}

/* A non-zero horizontal margin, either half. */
static int css_has_hmargin(const css_style *cs) {
    return (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO &&
            cs->margin_left != 0) ||
           (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO &&
            cs->margin_right != 0) ||
           cs->pct[CSS_PCT_MARGIN_LEFT] != 0 || cs->pct[CSS_PCT_MARGIN_RIGHT] != 0;
}

/* True when the decorations of p's ancestors do not reach its contents (CSS Text Decoration 3
 * 2): an out-of-flow box or an atomic inline. A flex or grid item is blockified, so its
 * `inline-block` is no atom. */
static int stops_decoration(const lxb_dom_node_t *p, const css_style *cs,
                            const css_sheet *sheet, pv_style_cache *cache) {
    if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED) return 1;
    int atom = (cs->display == CSS_DISP_INLINE_BLOCK || cs->display_inline);
    int floated = (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT);
    if (!atom && !floated) return 0;
    const lxb_dom_node_t *par = p->parent;
    if (par == NULL || par->type != LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    const css_style *ps = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par),
                                                   sheet, cache);
    return ps->display != CSS_DISP_FLEX && ps->display != CSS_DISP_GRID;
}

/* An INLINE element whose box model changes the line: horizontal padding, border or
 * margin (CSS 2.1 8.1, 10.3.1 -- they apply to inline boxes and move the text around
 * them), or a background that needs a shape (radius, vertical padding, a border).
 * A bare background alone stays on the per-fragment fill, which is the common
 * `<code>`/`<mark>` case and needs no box. */
int css_inline_boxdeco(const css_style *cs) {
    int hpad = (cs->pad_left != CSS_LEN_UNSET && cs->pad_left > 0) ||
               (cs->pad_right != CSS_LEN_UNSET && cs->pad_right > 0) ||
               cs->pct[CSS_PCT_PAD_LEFT] > 0 || cs->pct[CSS_PCT_PAD_RIGHT] > 0;
    int vpad = (cs->pad_top != CSS_LEN_UNSET && cs->pad_top > 0) ||
               (cs->pad_bottom != CSS_LEN_UNSET && cs->pad_bottom > 0);
    int border = (cs->border_left_width != CSS_LEN_UNSET && cs->border_left_width > 0) ||
                 (cs->border_right_width != CSS_LEN_UNSET && cs->border_right_width > 0) ||
                 (cs->border_top_width != CSS_LEN_UNSET && cs->border_top_width > 0) ||
                 (cs->border_bottom_width != CSS_LEN_UNSET && cs->border_bottom_width > 0);
    int bg = (cs->background >= 0 && (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0)) ||
             cs->bg_grad_n >= 2;
    int radius = cs->border_radius != CSS_LEN_UNSET && cs->border_radius > 0;
    /* The per-fragment fill is opaque: a translucent colour needs the box painter. */
    int translucent = cs->background >= 0 && cs->bg_alpha != CSS_LEN_UNSET;
    return hpad || css_has_hmargin(cs) || border || (bg && (vpad || radius || translucent));
}

static int item_sizes_itself(const lxb_dom_node_t *el, const css_style *cs,
                             const css_sheet *sheet, pv_style_cache *cache) {
    if (!(cs->width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 ||
          cs->max_width > 0 || cs->pct[CSS_PCT_MAX_WIDTH] > 0))
        return 0;
    if (is_layout_item(el, sheet, cache)) return 1;
    /* Otherwise only a BLOCK-level box: an inline-block with a width is an atom of
     * its line, sized on its run, and a box here would break the line around it. */
    if (cs->display == CSS_DISP_INLINE_BLOCK || cs->display == CSS_DISP_INLINE)
        return 0;
    return is_block_like_style(node_tag(el), cs);
}

/* A marker is generated by a `display:list-item` box (CSS Lists 3 3.1), which is
 * what the UA sheet makes an <li>; an author display (inline-block chips, a flex
 * nav) removes it. */
int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet,
                           pv_style_cache *cache) {
    const css_style *lcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)li),
                                         sheet, cache);
    return lcs->display == CSS_DISP_UNSET || lcs->display == CSS_DISP_LIST_ITEM;
}

/* The px half of a float's declared width; negative only beside a percentage (`calc(100% - 324px)`). */
static int float_width_px(const css_style *cs) {
    if (cs->width == CSS_LEN_UNSET || cs->width == CSS_LEN_AUTO || CSS_LEN_IS_INTRINSIC(cs->width)) return 0;
    return (cs->width > 0 || cs->pct[CSS_PCT_WIDTH] != 0) ? cs->width : 0;
}

/* The anonymous row is a BLOCK-level box, so only a parent that may be one gets it.
 * An inline-level parent (inline / inline-block) sitting in its own parent's mixed
 * line is an atom of that line (CSS 2.1 9.2.2): a row there split lobste.rs' story
 * title from its domain. It stays a row when its own parent is itself a row of
 * inline-blocks (it is then an item of that row, a nested container). */
static int is_inline_block_row(const lxb_dom_node_t *p, const css_sheet *sheet,
                               pv_style_cache *cache) {
    if (!children_all_inline_block(p, sheet, cache)) return 0;
    if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    const css_style *pcs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)p),
                                         sheet, cache);
    if (!is_inline_level_style(node_tag(p), pcs)) return 1;
    const lxb_dom_node_t *gp = p->parent;
    if (gp == NULL || gp->type != LXB_DOM_NODE_TYPE_ELEMENT) return 1;
    if (is_layout_item(p, sheet, cache)) return 1;                 /* blockified (Display 3 2.7) */
    return children_all_inline_block(gp, sheet, cache) && !wraps_atoms(p, pcs, sheet, cache, 0);
}

/* The element whose anonymous row the child `p` of `par` would be an item of: the nearest one that
 * does not merely wrap atoms. */
static const lxb_dom_node_t *row_element(const lxb_dom_node_t *par, const css_sheet *sheet,
                                         pv_style_cache *cache) {
    for (int k = 0; k < PV_ROW_WRAPPERS && par != NULL && par->type == LXB_DOM_NODE_TYPE_ELEMENT; ++k) {
        const css_style *cs = cached_element_style_ref(lxb_dom_interface_element((lxb_dom_node_t *)par), sheet, cache);
        if (is_layout_item(par, sheet, cache) || !wraps_atoms(par, cs, sheet, cache, 0)) break;
        par = par->parent;
    }
    return par;
}

/* `p` wraps atoms of a row further out: like display:contents, it is no item of that row. */
static int is_row_wrapper(const lxb_dom_node_t *p, const css_style *cs, const css_sheet *sheet,
                          pv_style_cache *cache) {
    if (p->parent == NULL || is_layout_item(p, sheet, cache) || !wraps_atoms(p, cs, sheet, cache, 0)) return 0;
    const lxb_dom_node_t *row = row_element(p->parent, sheet, cache);
    return row != NULL && is_inline_block_row(row, sheet, cache);
}

/* True iff an element has NO IN-FLOW content of its own: no in-flow child elements
 * and no non-whitespace text. Such a decorated element (a styled bar, spacer, tile,
 * icon) is never reached by the text-node walk, so page_view emits a placeholder run
 * for it so its box reserves space and paints (spec/page_view.md §4 "Cajas vacías").
 *
 * A child that is display:none or OUT OF FLOW (position:absolute/fixed) is not
 * content: it is painted by the positioning pass, not by the parent's flow. Counting
 * such a child as content meant a `position:relative` wrapper holding only absolutely
 * positioned children (a hero with an overlay, a card with a corner badge) registered
 * no box at all -- so it painted nothing, reserved no height, and, worst of all, its
 * children lost their containing block and resolved their insets against a degenerate
 * 0x0 rect, landing off-screen. Comment and other node types carry no content. */
/* True when a child TEXT node of n carries non-blank text. The ::before text path fires from
 * a text node whose DIRECT parent is the host; a host whose text lives only in descendant
 * elements (a frame wrapping an sr-only caption and a video) never reaches it, so its
 * generated box is emitted at the host's entry instead. */
static int has_direct_text(const lxb_dom_node_t *n) {
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        lxb_dom_text_t *tx = lxb_dom_interface_text((lxb_dom_node_t *)c);
        const char *t = (const char *)tx->char_data.data.data;
        size_t len = tx->char_data.data.length;
        for (size_t i = 0; t != NULL && i < len; ++i)
            if (t[i] != ' ' && t[i] != '\t' && t[i] != '\n' && t[i] != '\r' && t[i] != '\f')
                return 1;
    }
    return 0;
}

/* A host whose text lives only in descendant elements and whose ::before is an OUT-OF-FLOW
 * generated box (a glow, a frame, an overlay): the text path never fires from the host, so
 * the box is emitted at the host's entry. Out-of-flow only: such a box reserves no flow
 * space, whereas an in-flow one (clearfix `content:" "` tables) would add rows to every
 * wrapper that holds text deeper -- the pre-existing, benchmark-stable behaviour. */
int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet,
                                   pv_style_cache *cache) {
    if (has_direct_text(n)) return 0;
    const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    if (!ecs->content_before_on) return 0;
    css_style bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, cache,
                                        CSS_PSEUDO_BEFORE);
    return bps.display != CSS_DISP_NONE && pseudo_generates_box(&bps) && pseudo_is_oof(&bps);
}

/* True when the element's resolved style carries ::before generated content
 * (spec/css.md ::before/::after: only `content` crosses over). BEFORE-only by
 * design: ::before has no pending mechanism, so entry emission (which needs a
 * textless subtree, where the text-node path can never fire) is single-fire by
 * construction. ::after stays on the pre-existing pending path: its content is
 * routinely zero-geometry by its own rule (`content:"."` + `height:0` +
 * `visibility:hidden`, the clearfix idiom), and this engine has no generated-box
 * model to honor that with -- emitting it as a normal run would paint a visible
 * line where every browser paints nothing. */
int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet,
                                 pv_style_cache *cache) {
    const css_style *ecs = cached_element_style_ref(lxb_dom_interface_element(n), sheet, cache);
    if (ecs->content_before_str[0] != '\0') return 1;
    /* `content:""` generates a BOX when the pseudo has a style of its own (a glow, a frame,
     * an aspect-ratio spacer): the string is empty but the element does own ::before. A host
     * with no text of its own has no text node to fire it from. */
    if (!ecs->content_before_on) return 0;
    css_style bps = cached_pseudo_style(lxb_dom_interface_element(n), sheet, cache,
                                        CSS_PSEUDO_BEFORE);
    return bps.display != CSS_DISP_NONE && pseudo_generates_box(&bps);
}

int has_flow_content(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet,
                     pv_style_cache *cache, int js_enabled, int reader, int depth) {
    if (depth > PV_TEXTLESS_DEPTH_MAX) return 0;
    for (lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 1;
            continue;
        }
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT || in_skipped_subtree(c, base, js_enabled) ||
            in_hidden_subtree(c, base, sheet, cache, js_enabled) || in_closed_details_subtree(c, base) ||
            (reader && in_boilerplate_subtree(c, base)) || subtree_is_oof(c, sheet, cache)) continue;
        if (c->local_name == LXB_TAG_IMG || c->local_name == LXB_TAG_SVG || c->local_name == LXB_TAG_INPUT ||
            has_flow_content(c, base, sheet, cache, js_enabled, reader, depth + 1)) return 1;
    }
    return 0;
}

/* True when the subtree holds no non-blank text of its own outside skipped /
 * hidden / closed-details subtrees -- exactly the text the walk could ever visit
 * (blank text is skipped at emit, hidden/skipped/closed text never is). Lets an
 * element whose only content would be generated (::before on an icon wrapper
 * holding one empty span) emit it at entry; with own text the text-node path
 * stays the single emitter, so double emission is impossible by construction. */
int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                                const css_sheet *sheet, pv_style_cache *cache,
                                int js_enabled, int reader, int depth) {
    if (depth > PV_TEXTLESS_DEPTH_MAX) return 1;
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_TEXT) {
            if (!text_node_is_blank(c)) return 1;
            continue;
        }
        if (c->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        if (in_skipped_subtree(c, base, js_enabled)) continue;
        if (in_hidden_subtree(c, base, sheet, cache, js_enabled)) continue;
        if (in_closed_details_subtree(c, base)) continue;
        if (reader && in_boilerplate_subtree(c, base)) continue;
        if (subtree_has_own_text(c, base, sheet, cache, js_enabled, reader, depth + 1))
            return 1;
    }
    return 0;
}

/* A plain wrapper: a generic container with no decoration and no size of its own, so
 * it adds nothing to its parent's geometry (a `<div>` around an absolute <video>). */
static int is_plain_wrapper(const lxb_dom_node_t *c, const css_style *cs) {
    switch (lxb_dom_node_tag_id((lxb_dom_node_t *)c)) {
        case LXB_TAG_DIV: case LXB_TAG_SPAN: case LXB_TAG_SECTION: case LXB_TAG_ARTICLE:
        case LXB_TAG_HEADER: case LXB_TAG_FOOTER: case LXB_TAG_ASIDE: case LXB_TAG_FIGURE:
        case LXB_TAG_NAV: case LXB_TAG_MAIN: case LXB_TAG_SLOT: case LXB_TAG_A: case LXB_TAG_B:
        case LXB_TAG_I: case LXB_TAG_EM: case LXB_TAG_STRONG: case LXB_TAG_SMALL: case LXB_TAG_LABEL:
            break;
        default:
            return 0;
    }
    /* An icon font's <i> is its generated glyph. */
    if (cs->content_before_on || cs->content_after_on) return 0;
    return !css_has_boxdeco(cs) && cs->height <= 0 && cs->min_height <= 0 && cs->width <= 0 &&
           cs->aspect_num <= 0;
}

static int element_is_content_leaf_d(const lxb_dom_node_t *n, const css_sheet *sheet,
                                     pv_style_cache *cache, int depth) {
    for (const lxb_dom_node_t *c = n->first_child; c != NULL; c = c->next) {
        if (c->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *ce = lxb_dom_interface_element((lxb_dom_node_t *)c);
            const css_style *ccs = cached_element_style_ref(ce, sheet, cache);
            if (ccs->display == CSS_DISP_NONE) continue;
            if (ccs->position == CSS_POS_ABSOLUTE || ccs->position == CSS_POS_FIXED) continue;
            /* Out-of-flow content is not content of the box: a wrapper holding only
             * such children contributes nothing either, so the frame around it is as
             * empty as if the wrapper were not there (CSS 2.1 9.3.1: the box exists
             * whatever its content). */
            if (depth < PV_TEXTLESS_DEPTH_MAX && is_plain_wrapper(c, ccs) &&
                element_is_content_leaf_d(c, sheet, cache, depth + 1))
                continue;
            return 0;
        }
        if (c->type == LXB_DOM_NODE_TYPE_TEXT && !text_node_is_blank(c)) return 0;
    }
    return 1;
}

/* Whether a <video>/<audio> names anything to play: its own `src`, or a <source> child
 * with one. A source-less element has no frame to show but still has its CSS BOX (a
 * `background-color` placeholder, a radius, a declared size), exactly like any empty
 * decorated element -- so it must reach the empty-box path instead of vanishing. */
int media_has_source(const lxb_dom_node_t *n) {
    size_t sl = 0;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    if (lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl) != NULL && sl > 0)
        return 1;
    for (const lxb_dom_node_t *ch = n->first_child; ch != NULL; ch = ch->next) {
        if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(ch) != LXB_TAG_SOURCE) continue;
        lxb_dom_element_t *sel = lxb_dom_interface_element((lxb_dom_node_t *)ch);
        if (lxb_dom_element_get_attribute(sel, (const lxb_char_t *)"src", 3, &sl) != NULL && sl > 0)
            return 1;
    }
    return 0;
}

int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet,
                                   pv_style_cache *cache) {
    return element_is_content_leaf_d(n, sheet, cache, 0);
}

/* The placement sides gl (column start/end, row start/end) of an item in container cs, as
 * numbers: the lines its `grid-area: <name>` spans, where the author left them auto, and the
 * lines the names of the template stand for. Resolved in the worker: only numbers cross the
 * codec. An area the template does not hold leaves the item on auto-placement. */
static void area_lines(const css_style *cs, const pv_cont_def *cd, unsigned name, int gl[4]) {
    fx_area_map am;
    int named = 0;
    for (int k = 0; k < 4; ++k) named |= gl[k] >= FX_GL_NAME_BASE;
    if (name == 0u && !named) return;
    int areas = cs->grid_areas[0] != '\0' && fx_grid_areas_parse(cs->grid_areas, &am) == FX_OK;
    const fx_line_names *names[2] = { &cs->grid_col_names, &cs->grid_row_names };
    const int count[2] = { cd->cols, cd->rows };
    int at[2], span[2];     /* column, row */
    int found = name != 0u && areas &&
                fx_grid_area_rect(&am, name, &at[1], &at[0], &span[1], &span[0]) == FX_OK;
    for (int k = 0; k < 2; ++k) {
        int *s = &gl[2 * k];
        if (found && s[0] == FX_GL_AUTO) s[0] = at[k] + 1;
        if (found && s[1] == FX_GL_AUTO) s[1] = at[k] + span[k] + 1;
        if (name != 0u && !found && s[0] == FX_GL_AUTO && s[1] == FX_GL_AUTO && names[k]->n > 0)
            fx_grid_area_side(names[k], name, &s[0], &s[1]);
        fx_grid_names_resolve(names[k], areas ? &am : NULL, k == 0, count[k], &s[0], &s[1]);
    }
}

void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                            const css_sheet *sheet,
                            const char **href, size_t *href_len,
                            const lxb_dom_node_t **block, int *heading,
                            int *fg, int *bg, int *bold, int *italic,
                            int *align, int *font_scale, int *font_abs,
                            int *line_scale, int *deco,
                            const lxb_dom_node_t **li, int *list_depth, int *ordered,
                            pv_container_reg *reg, pv_cont_info *cont, pv_box_info *box,
                            pv_text_ext *ext, pv_box_reg *box_reg,
                            pv_container_reg *float_reg, int *block_id_out,
                            pv_style_cache *style_cache, struct pv_flow_reg *flowreg) {
    *href = NULL; *href_len = 0; *block = base; *heading = 0; *fg = -1; *bg = -1;
    *bold = 0; *italic = 0; *align = CSS_ALIGN_UNSET; *font_scale = 0; *font_abs = 0;
    *line_scale = 0;
    *deco = -1;
    *li = NULL; *list_depth = 0; *ordered = 0;
    cont->id = -1; cont->display = 0; cont->gap = 0;
    cont->justify = FX_JUSTIFY_START; cont->cols = 0;
    for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cont->col_w[gk] = 0;
    cont->col_span = 0;
    cont->grow = -1; cont->shrink = -1; cont->basis = CSS_LEN_UNSET;
    cont->order = CSS_LEN_UNSET; cont->direction = 0;
    cont->item = NULL;
    cont->float_side = 0; cont->float_id = -1; cont->float_clear = 0;
    cont->float_ml = 0; cont->float_ml_pct = 0;
    cont->float_mr = 0; cont->float_mr_pct = 0;
    cont->float_w = 0; cont->float_w_pct = 0; cont->float_box = -1;
    cont->float_ow = 0; cont->float_ow_pct = 0; cont->float_obox = -1;
    cont->float_oid = -1; cont->float_oside = 0;
    cont->float_oml = 0; cont->float_oml_pct = 0;
    cont->float_omr = 0; cont->float_omr_pct = 0;
    cont->wrap = 0; cont->row_gap = -1; cont->align_items = 0; cont->align_self = 0;
    cont->justify_self = CSS_AK_UNSET;
    cont->mauto = 0;
    cont->align_content = 0; cont->justify_items = 0;
    cont->grid_rows = 0; cont->grid_flow = 0; cont->row_span = 0;
    cont->grid_row_start = -1; cont->grid_col_start = -1;
    cont->box_id = -1; cont->box_pending = 0; cont->anon_row = 0;
    cont->anc_n = 0;
    for (int ak = 0; ak < PV_CONT_DEPTH; ++ak) {
        cont->anc_id[ak] = -1;
        cont->anc_item[ak] = NULL;
    }
    box->l = 0; box->r = 0; box->w = 0; box->center = 0;
    box->mt = PV_LEN_UNSET; box->mb = PV_LEN_UNSET;
    box->ua = BX_UA_NONE;
    /* Symbolic halves start at none: without this they are stack garbage on
     * every caller that declares pv_box_info without zeroing it (all of
     * them), and the merge below reads them — nondeterministic render. */
    box->w_pct = 0; box->l_pct = 0; box->r_pct = 0;
    box->mt_pct = 0; box->mb_pct = 0;
    box->mw = 0; box->mw_pct = 0;
    pv_text_ext_reset(ext);
    *block_id_out = -1;
    int own_margins = 0;
    int got_link = 0, got_block = 0, got_heading = 0, heading_in_atom = 0, got_color = 0, got_bg = 0, got_cont = 0;
    int color_inherits = 0;   /* an element on the walk said `color:inherit|currentColor` */
    int got_align = 0, got_fs = 0, got_lh = 0, got_deco = 0, got_hbox = 0, got_boxdeco = 0;
    /* The text-align the run's anonymous inline-block row inherits (see below). */
    int row_align = CSS_ALIGN_UNSET, row_align_seek = 0, row_align_found = 0;
    /* font-size chaining (spec/css.md "font-size: absolute vs relative"): a RELATIVE
     * declaration (em/%/smaller/larger) does not end the search -- it multiplies into
     * fs_rel and the walk continues outward until an ABSOLUTE one anchors the chain
     * (`.card{font-size:14px} .card h3{font-size:1.2em}` -> 16.8px). A chain that
     * reaches the root with no anchor stays relative, which is what an inline inside
     * a heading needs. */
    double fs_rel = 1.0;
    int fs_rel_any = 0;
    /* The heading itself declared font-size (any unit): that declaration, not the
     * UA `h1{font-size:2em}`, is the heading's font-size, so the painter must not
     * apply the UA heading scale on top of it. */
    int heading_fs_own = 0;
    int got_li = 0, got_list_kind = 0, got_float = 0;
    const lxb_dom_node_t *float_el = NULL;   /* the nearest float founder */
    const lxb_dom_node_t *float_oel = NULL;  /* the OUTERMOST float founder (last one met) */
    /* Set once the walk passes through (or starts at) an absolutely/fixed positioned
     * element. Per CSS 2.2 section 9.7 such an element computes `float` to none and is
     * taken out of flow, so it does NOT join an ancestor float's column -- the OOF
     * positioner places it against its containing block instead. Without this a
     * `position:absolute` comment badge inside a floated story card inherited the
     * card's float and flowed as an extra line (slashdot's teal header ballooning). */
    int oof_seen = 0;
    /* Set once the walk reaches the run's INNERMOST flex/grid container. `width` is not
     * an inherited property: a container's own width (or a container-float's column
     * width) sizes the container, never its items. So the run's box width may be seeded
     * only from its OWN element or inline wrappers BELOW the container; at or above the
     * container the width belongs to the container's layout, not to this item. Without
     * this an `.ua{width:50%}` bar of inline-block <li> made every login/sign-up item
     * 50% of the PAGE (three page-half teal blocks) instead of small shrink-wrapped
     * links inside the bar. A plain (non-flex) run never crosses a container, so its
     * float-column/max-width seeding is unchanged. */
    int crossed_container = 0;
    int prev_box_id = -1;  /* the box-carrying block seen one step more inner, for parent linking */
    int got_bold = 0, got_italic = 0;
    /* Stage 3: the flex ITEM is the element visited just before the container on
     * this walk (its direct child on the run's path). Track the previous element's
     * flex values so the container hit can adopt them; text directly inside the
     * container (anonymous item) has no previous element and keeps the sentinels. */
    int prev_grow = -1, prev_shrink = -1;
    int prev_basis = CSS_LEN_UNSET, prev_order = CSS_LEN_UNSET;
    int prev_align_self = CSS_AK_UNSET, prev_valign = CSS_VA_UNSET;
    int prev_justify_self = CSS_AK_UNSET;
    int prev_mauto = 0;
    /* The item's raw placement sides (FX_GL_*): resolved only at its container,
     * the one place that knows how many tracks a negative line counts back from. */
    int prev_gcs = FX_GL_AUTO, prev_gce = FX_GL_AUTO;
    int prev_grs = FX_GL_AUTO, prev_gre = FX_GL_AUTO;
    unsigned prev_area_name = 0u;
    int have_prev_el = 0;
    const lxb_dom_node_t *prev_el = NULL;
    /* The nearest RICH table cell on the chain, pending until the walk reaches its
     * table: that table is then the run's grid container and the cell its item. */
    const lxb_dom_node_t *tcell = NULL;

    /* A text node's context starts at its parent element; an ELEMENT passed
     * directly (a collected table cell, an input, an image) starts at itself,
     * so its own rules (td{...}) and inline style= are not skipped. */
    const lxb_dom_node_t *start =
        (n->type == LXB_DOM_NODE_TYPE_ELEMENT) ? n : n->parent;
    for (const lxb_dom_node_t *p = start; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT) {
            lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)p);
            lxb_tag_id_t t = lxb_dom_element_tag_id(el);
            /* A read-only view of the memoized style (7 KB: copying it at every ancestor of every
             * run was the single biggest cost of the cascade). A private copy exists only for the
             * level this walk adjusts: a column-flex gap fold. */
            const css_style *cs = cached_element_style_ref(el, sheet, style_cache);
            css_style cs_own;
            if (column_gap_candidate(p, sheet, style_cache)) {
                cs_own = *cs;
                fold_column_gap(p, &cs_own, sheet, style_cache);
                cs = &cs_own;
            }
            /* The UA monospace of code/kbd/samp/tt sits below the element's own author
             * family and above anything it would inherit. */
            if (is_mono_tag(t) && !ext->family_locked && ext->font_family == 0 &&
                cs->font_family == CSS_FF_UNSET) {
                ext->font_family = CSS_FF_MONO;
                ext->family_locked = 1;
            }
            /* vertical-align places inline-level boxes and cells only (CSS 2.1 10.8.1): on a
             * block, a flex/grid container (its box is what moves) or a blockified item it says
             * nothing about the text inside; on an inline element it shifts that text. */
            int outer_valign = ext->valign;
            pv_text_ext_merge(ext, cs);
            int item = is_layout_item(p, sheet, style_cache);
            int inl = !item && cs->display != CSS_DISP_INLINE_BLOCK
                      && cs->float_side != CSS_FLOAT_LEFT && cs->float_side != CSS_FLOAT_RIGHT
                      && node_tag(p) != LXB_TAG_TD && node_tag(p) != LXB_TAG_TH
                      && is_inline_level_style(t, cs);
            if (inl && !ext->raise_done) inline_raise(p, cs, style_cache, ext);
            if (!inl) ext->raise_done = 1;
            if (inl || (!item && cs->display == CSS_DISP_INLINE_BLOCK)) {
                /* An atom of an anonymous row is laid out as an item, which moves whole. */
                if (!ext->rel_done && cs->position == CSS_POS_RELATIVE
                    && (inl || !is_inline_block_row(row_element(p->parent, sheet, style_cache), sheet, style_cache)))
                    inline_rel_shift(cs, ext);
            } else {
                ext->rel_done = 1;
            }
            if (ext->valign != outer_valign &&
                (inl || item || cs->display == CSS_DISP_BLOCK || cs->display == CSS_DISP_LIST_ITEM ||
                 cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID))
                ext->valign = outer_valign;

            /* The nearest element that settles the weight or style wins. The UA sheet gives
             * the tags theirs, so `h2{font-weight:inherit}` is unset here and looks further
             * up; the tag tables only serve a page parsed without any sheet. Merging the tags apart from the
             * cascade let `body{font-weight:400}` unbold every <b> and heading below it. */
            if (!got_bold && (cs->bold != -1 || (sheet == NULL && is_bold_tag(t)))) {
                *bold = (cs->bold != -1) ? cs->bold : 1;
                got_bold = 1;
            }
            if (!got_italic && (cs->italic != -1 || (sheet == NULL && is_italic_tag(t)))) {
                *italic = (cs->italic != -1) ? cs->italic : 1;
                got_italic = 1;
            }
            /* Is THIS ancestor a flex/grid container of the run? (Same test used to
             * register the container below, computed once and reused there.) The moment
             * the walk reaches it, the item's own width is settled -- see crossed_container. */
            int is_real_cont = is_layout_container(p, cs, sheet, style_cache);
            bx_table_role trole = (reg != NULL && flowreg != NULL)
                                  ? node_table_role(p, flowreg) : BX_TROLE_NONE;
            if (trole == BX_TROLE_CELL && tcell == NULL && cell_is_grid_item(p, base, flowreg))
                tcell = p;
            /* An author display:flex|grid on the <table> itself wins: the cell then is
             * whatever that container makes of it, not a synthesised grid item. */
            /* `table{display:block}` is a block around an anonymous table (CSS 2.1 17.2.1; nearest_table). */
            int tabled = trole == BX_TROLE_TABLE || t == LXB_TAG_TABLE;
            int is_table_cont = (tabled && tcell != NULL && !is_real_cont);
            if (tabled && !is_table_cont) tcell = NULL;
            int is_cell_row = reg != NULL && !is_real_cont && !is_table_cont &&
                              is_anon_cell_row(p, sheet, style_cache);
            int is_anon_cont = is_cell_row || ((reg != NULL && !is_real_cont && !is_table_cont) &&
                               is_inline_block_row(p, sheet, style_cache));
            int p_is_container = (reg != NULL) &&
                                 (is_real_cont || is_anon_cont || is_table_cont);
            int crossed_below = crossed_container;
            if (p_is_container) crossed_container = 1;
            if (!got_li && t == LXB_TAG_LI) { *li = p; got_li = 1; }
            if (t == LXB_TAG_UL || t == LXB_TAG_OL || t == LXB_TAG_MENU) {
                /* The UA indent of a list level IS its padding-inline-start, which the style cache
                 * declares (ua_flow_box); a level resolved without it still counts here. */
                if (cs->pad_left == CSS_LEN_UNSET && cs->pct[CSS_PCT_PAD_LEFT] == 0)
                    ++(*list_depth);
                if (!got_list_kind) { *ordered = (t == LXB_TAG_OL); got_list_kind = 1; }
            }
            if (!got_link && t == LXB_TAG_A) {
                size_t hl = 0;
                const lxb_char_t *h =
                    lxb_dom_element_get_attribute(el, (const lxb_char_t *)"href", 4, &hl);
                if (h != NULL && hl > 0) { *href = (const char *)h; *href_len = hl; got_link = 1; }
            }
            /* Is THIS ancestor the heading itself? (Distinct from got_heading, which
             * only says the walk has PASSED one.) The font-size rule below needs the
             * difference. */
            int heading_here = 0;
            if (!got_heading) {
                int lv = heading_level(t);
                if (lv) {
                    *heading = lv; got_heading = 1; heading_here = 1;
                    /* The run's block is a strict descendant of the heading (a
                     * `display:block` link inside `h2{margin:0}`): the flat run model
                     * folds the heading's box into the run, so the heading's DECLARED
                     * margin must ride along or the UA heading margin fills the gap
                     * the author zeroed. Undeclared stays UA; the block's own wins. */
                    if (got_block && *block != p) {
                        if (box->mt == PV_LEN_UNSET && box->mt_pct == 0) {
                            box->mt = (cs->margin_top != CSS_LEN_UNSET) ? cs->margin_top : PV_LEN_UNSET;
                            box->mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
                        }
                        if (box->mb == PV_LEN_UNSET && box->mb_pct == 0) {
                            box->mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : PV_LEN_UNSET;
                            box->mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
                        }
                    }
                }
            }
            /* A block INSIDE an inline-block that sits in a mixed line is internal
             * to that atom (CSS 2.1 9.2.2): the line belongs to the block around the
             * inline-block, so the search starts over above it. Without this the
             * <summary> of lobste.rs' inline-block `details.caches` broke the byline
             * into three lines. (v1: a multi-block inline-block inside a sentence
             * flattens into the line.) */
            if (got_block && !oof_seen && *block != p && cs->display == CSS_DISP_INLINE_BLOCK &&
                !is_out_of_flow(cs) && in_mixed_line(p, sheet, style_cache)) {
                got_block = own_margins = 0;
                /* A heading seen on the way up lives INSIDE this atom: its margin is the
                 * atom's own (laid out by the item), not the margin of the block found
                 * above, which the UA heading margin would otherwise leak into. */
                if (got_heading) heading_in_atom = 1;
            }
            int block_set_here = (!got_block &&
                                  (causes_block_break(t, cs->display) ||
                                   (reg != NULL && is_flow_column_item(p, sheet, style_cache))));
            /* A floated or out-of-flow inline element is a block (CSS 2.1 9.7): the vertical margins
             * of its text are its own, not those of the block it leaves (a floating field label). */
            int blockified = !got_block && !block_set_here && !own_margins &&
                             (is_out_of_flow(cs) || cs->float_side == CSS_FLOAT_LEFT ||
                              cs->float_side == CSS_FLOAT_RIGHT);
            if ((block_set_here && !own_margins) || blockified) {
                /* The leaf block's OWN vertical margins override the UA (a wrapper's
                 * do not, so they are not duplicated across its inner blocks).
                 * A table row has NO margins in real CSS (margins do not apply to
                 * table-row boxes): default it to 0 explicitly, or the painter
                 * spaces every row a full paragraph apart (4x-tall tables). */
                int row_zero = (t == LXB_TAG_TR || blockified ||
                                (heading_in_atom && ua_tag_of(t) == BX_UA_NONE)) ? 0 : PV_LEN_UNSET;
                box->mt = (cs->margin_top != CSS_LEN_UNSET) ? cs->margin_top : row_zero;
                box->mb = (cs->margin_bottom != CSS_LEN_UNSET) ? cs->margin_bottom : row_zero;
                /* The percentage half of the same two margins. It resolves against
                 * the containing block WIDTH, not its height (CSS 2.1 8.3) -- the
                 * one rule about percentage margins that surprises everyone. */
                box->mt_pct = cs->pct[CSS_PCT_MARGIN_TOP];
                box->mb_pct = cs->pct[CSS_PCT_MARGIN_BOTTOM];
                /* ...and WHICH element it is, so the painter can apply that element's
                 * user-agent margin instead of assuming <p>. Same nearest-block-
                 * ancestor rule as the margins it rides with. spec/box_style.md 4d. */
                box->ua = ua_tag_of(t);
                own_margins = 1;
            }
            if (block_set_here) {
                *block = p; got_block = 1;
                /* The leaf block's own `clear` ends any preceding float band (float.md). */
                cont->float_clear = (cs->clear != CSS_CLEAR_UNSET) ? cs->clear : 0;
            }
            /* Out-of-flow state BELOW this element: whether the run already crossed
             * an absolutely/fixed positioned boundary strictly inside `p`. A flex/grid
             * container's item is `prev_el` (p's direct child on this walk), so this
             * -- not the post-update oof_seen -- is what decides item membership: an
             * element that is ITSELF the container still owns its own children. */
            int oof_below = oof_seen;
            /* An absolutely/fixed positioned self-or-ancestor takes this run out of
             * flow: mark it so no enclosing float claims the run (float:none per
             * CSS 2.2 section 9.7). Checked before the float test below so the
             * positioned element itself is never treated as a float either. */
            if (cs->position == CSS_POS_ABSOLUTE || cs->position == CSS_POS_FIXED)
                oof_seen = 1;
            /* Nearest floated self-or-ancestor block: its side + a document-order id so
             * the painter groups the runs of one floated element into one column. A run
             * inside an out-of-flow (absolute/fixed) subtree is excluded: it is placed
             * by the positioner, not the float column. */
            /* `float` does not apply to a flex/grid item (Flexbox 1 section 4, Grid 1
             * section 6.1): the item stays in its container's line. jkanime's dark-mode
             * switch (`float:left` inside a Bootstrap `.row`) became a float band and
             * pushed the search field to the next line. */
            if (!oof_seen && float_reg != NULL && is_block_like_style(t, cs) &&
                (cs->float_side == CSS_FLOAT_LEFT || cs->float_side == CSS_FLOAT_RIGHT) &&
                !parent_is_author_container(p, sheet, style_cache) &&
                /* ...unless it is the lone item of its parent's anonymous row, which
                 * places it (see is_float_container_style). */
                !(is_float_container_style(cs) && p->parent != NULL &&
                  row_lone_float_side(p->parent, sheet, style_cache) != 0 &&
                  is_inline_block_row(p->parent, sheet, style_cache))) {
                /* The OUTERMOST founder (spec/float.md §7d.1): EVERY floated
                 * ancestor refreshes it, so when the walk ends it names the
                 * highest one. Same halves as the nearest founder's margins;
                 * the post-walk fixup below folds it back to -1 when the
                 * nearest IS the outermost (single-level float, old path). */
                cont->float_oid = container_id(float_reg, p);
                cont->float_oside = cs->float_side;
                cont->float_oml = 0; cont->float_oml_pct = 0;
                cont->float_omr = 0; cont->float_omr_pct = 0;
                if (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO)
                    cont->float_oml = cs->margin_left;
                cont->float_oml_pct = cs->pct[CSS_PCT_MARGIN_LEFT];
                if (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO)
                    cont->float_omr = cs->margin_right;
                cont->float_omr_pct = cs->pct[CSS_PCT_MARGIN_RIGHT];
                cont->float_ow = float_width_px(cs);
                cont->float_ow_pct = cs->pct[CSS_PCT_WIDTH];
                cont->float_obox = -1;
                float_oel = p;
                if (!got_float) {
                    cont->float_side = cs->float_side;
                    /* The float's own `clear`, not that of the leaf block inside it (a table's row). */
                    cont->float_clear = (cs->clear != CSS_CLEAR_UNSET) ? cs->clear : 0;
                    cont->float_id = container_id(float_reg, p);
                    got_float = 1;
                    float_el = p;
                    /* The founder's OWN margins travel with the float context
                     * (spec/float.md §7c.1): the band packer positions outer
                     * (margin) boxes, and only the founder's style answers that —
                     * the run's nearest-hbox insets below belong to descendants.
                     * Both <length-percentage> halves, so a % margin resolves
                     * against the band width at layout time. Gated by caps.css
                     * upstream like every other author length: without it the
                     * cascade fields below read UNSET/0. */
                    if (cs->margin_left != CSS_LEN_UNSET && cs->margin_left != CSS_LEN_AUTO)
                        cont->float_ml = cs->margin_left;
                    cont->float_ml_pct = cs->pct[CSS_PCT_MARGIN_LEFT];
                    if (cs->margin_right != CSS_LEN_UNSET && cs->margin_right != CSS_LEN_AUTO)
                        cont->float_mr = cs->margin_right;
                    cont->float_mr_pct = cs->pct[CSS_PCT_MARGIN_RIGHT];
                    cont->float_w = float_width_px(cs);
                    cont->float_w_pct = cs->pct[CSS_PCT_WIDTH];
                    /* The float COLUMN is sized by the floated element's own width, which
                     * the nearest-hbox search misses whenever a width-less inner wrapper
                     * (a padding-only <header>/<div>) claimed the hbox first. Seed the box
                     * width from the float element when still unset, so the whole column
                     * (headers included) takes the float's width instead of being mistaken
                     * for width-less and split evenly across the row (slashdot grid_24
                     * stories collapsing into thin columns). A width-less float seeds
                     * nothing and keeps its even-split. */
                    /* Only the px half: a `%` is the column's width, resolved ONCE by the
                     * band packer from float_w_pct. Seeded on the runs too, the painter
                     * resolved it again against the column (25% of a 225px float). */
                    if (box != NULL && !crossed_container && box->w == 0 && box->w_pct == 0) {
                        if (cs->pct[CSS_PCT_WIDTH] == 0) box->w = float_width_px(cs);
                    }
                }
            }
            /* Horizontal box from the nearest block ancestor that declares one, so a
             * wrapper's max-width/centering/padding reaches all its descendants. Skipped
             * once the walk crossed the run's flex/grid container: that container's width
             * sizes the container, not this item (crossed_container). A margin-only
             * wrapper above the container (like `.main-content{margin-right:320px}`)
             * does NOT seed runs: its margin lives on its own box def, and the
             * painter applies it when the box opens (band/shared context) — seeding
             * it onto runs too counts it twice (slashdot's column came out ~540px
             * instead of ~654). */
            if (!got_hbox && !crossed_container && is_block_like_style(t, cs) && css_has_hbox(cs)) {
                css_hbox_resolve(cs, box);
                /* The float founder's own `%` width is its column (float_w_pct), see above. */
                if (p == float_el && box != NULL) box->w_pct = 0;
                got_hbox = 1;
            }
            /* Box engine (Hito 23b-8 Step D): EVERY box-carrying block ancestor is
             * registered so the box tree has an entry for it (text-less wrappers
             * included). The nearest one is the run's block_id (*block_id_out). As the
             * walk moves outward, each inner box's parent_id is stamped with the next
             * (outer) box found, so the registry holds the parent links. block_id is
             * structure; the decoration (on the box def) is author presentation that
             * render_doc gates behind caps.css. */
            int this_box = -1;   /* box registered for THIS ancestor, or -1 */
            /* A flex/grid item is blockified (CSS Display 3 2.7): `li{display:inline}`
             * in a flex nav is still a box, and a horizontal margin is reason enough
             * for one -- the item's box is the only place its margin can live, so
             * without it a Bootstrap footer's links ran together. Asked only for an
             * element that would otherwise not get a box, so the item lookup stays
             * off the common path. */
            int want_box = 0;
            int inline_deco_box = 0;
            /* display:contents generates no box at all (Display 3 2.5): its own
             * background, padding and margins never paint or inset anything. */
            if (box_reg != NULL && cs->display != CSS_DISP_CONTENTS) {
                int gen = generates_box_style(t, cs);
                int has_deco = css_has_boxdeco(cs);
                /* A block paints its own BORDER BOX (CSS 2.1 14.2.1): a `background-color`
                 * alone is decoration. Left on the runs it is only a band behind the lines
                 * of text, so a wrapper whose content is all floats or boxes (slashdot's
                 * `body > section{background:#fff}`) painted nothing and the page showed
                 * the body colour through it. */
                /* A <table> too: its background shows through the border-spacing
                 * around and between the cells (CSS 2.1 17.5.1). Rows and row groups
                 * stay on the runs. */
                bx_table_role brole = (!has_deco && cs->background >= 0)
                    ? node_table_role((const lxb_dom_node_t *)p, flowreg) : BX_TROLE_NONE;
                if (!has_deco && cs->background >= 0 &&
                    (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0) &&
                    (brole == BX_TROLE_NONE || brole == BX_TROLE_TABLE))
                    has_deco = 1;
                int cgrow = 0;
                if (gen && has_deco) {
                    want_box = 1;
                } else if (gen && cs->display == CSS_DISP_INLINE_BLOCK &&
                           (cs->width > 0 || cs->height > 0 || cs->min_width > 0) &&
                           !is_layout_item(p, sheet, style_cache)) {
                    /* A sized inline-block is an ATOM of its line (CSS 2.1 10.3.9, 10.8):
                     * its width is its box's, never a line width. Without a box the run
                     * carried `w=` as a block width and `Fire <b style="display:
                     * inline-block;width:1em">&gt;</b> end` broke into three lines. */
                    want_box = 1;
                } else if (gen && (cs->float_side == CSS_FLOAT_LEFT ||
                                   cs->float_side == CSS_FLOAT_RIGHT)) {
                    /* A float IS a box (CSS 2.1 9.5): the root of its own BFC, and the
                     * only edge its shrink-to-fit width can be measured up to. Without
                     * one a bare `li{float:left}` left the padding of its inner
                     * `a{display:block}` uncounted and every nav label was squeezed by
                     * exactly that padding (Bootstrap 3 navbars, telegram). */
                    want_box = 1;
                } else if (!gen && (cs->display == CSS_DISP_UNSET ||
                                    cs->display == CSS_DISP_INLINE) &&
                           css_inline_boxdeco(cs) &&
                           !is_layout_item(p, sheet, style_cache)) {
                    /* An inline-level box: it flows in its line (the painter keeps it
                     * off the box stack) but carries the padding/border/margin the
                     * text must clear and the decoration painted around it. */
                    want_box = 1;
                    inline_deco_box = 1;
                } else if (col_free_share(p, cs, sheet, style_cache, &cgrow) != 0 ||
                           cgrow > 0) {
                    /* A share of a column's free space moves or grows this child:
                     * only a box can carry that to the painter. */
                    want_box = 1;
                } else {
                    /* item_sizes_itself already blockifies an item with a width. */
                    int sized = item_sizes_itself(p, cs, sheet, style_cache);
                    /* A layout item's BACKGROUND alone needs a box too: in flow
                     * the row background paints the same rect, but an item is
                     * sized by its line or grid area (stretch), not by its text. */
                    int has_bg = (cs->background >= 0 &&
                                  (cs->bg_alpha == CSS_LEN_UNSET || cs->bg_alpha > 0)) ||
                                 cs->bg_grad_n >= 2 || cs->bg_image_url[0] != '\0';
                    /* A table cell laid out as a grid item is one too (tcell == p). */
                    /* A flex column the block flow lays out, and each of its items, is a formatting
                     * context (Flexbox 3, 4): only a box keeps the margins inside. */
                    /* A cell's width sizes its column (CSS 2.1 17.5.2.2), decorated or not, and its
                     * background fills its row, which its text does not. */
                    if ((cs->width > 0 || cs->pct[CSS_PCT_WIDTH] > 0 || has_bg) &&
                        node_table_role((const lxb_dom_node_t *)p, flowreg) == BX_TROLE_CELL) sized = 1;
                    /* An undecorated item that holds a box needs its own: the outermost box of an item is
                     * the one its container stretches and places, and that is not a descendant's. So does a
                     * block that is one inline-block: its margins stay out of the atom's. */
                    int one_atom = prev_box_id >= 0 && !crossed_below && block_set_here &&
                                   ua_tag_of(t) != BX_UA_NONE &&
                                   box_reg->def[prev_box_id].display == CSS_DISP_INLINE_BLOCK;
                    int holds = prev_box_id >= 0 &&
                                (one_atom || (!crossed_container &&
                                 (is_layout_item(p, sheet, style_cache) || tcell == p ||
                                  (block_set_here && box_reg->def[prev_box_id].display == CSS_DISP_INLINE_BLOCK) ||
                                  node_table_role((const lxb_dom_node_t *)p, flowreg) == BX_TROLE_CELL))) &&
                                holds_only(p, box_reg->node[prev_box_id], sheet, style_cache);
                    /* `clear` moves the element, not the blocks inside it (CSS 2.1 9.5.2): when it is
                     * not the block of this text, only its box can carry it. */
                    int clears = gen && clears_floats(cs) && (!block_set_here || cs->display == CSS_DISP_FLEX || cs->display == CSS_DISP_GRID);
                    want_box = sized || holds || clears || is_flow_column_item(p, sheet, style_cache) ||
                               (cs->display == CSS_DISP_FLEX &&
                                flex_column_flows_as_block(p, cs, sheet, style_cache)) ||
                               ((has_deco || has_bg || css_has_hmargin(cs)) &&
                                (is_layout_item(p, sheet, style_cache) || tcell == p));
                }
            }
            if (want_box) {
                int bid = box_reg_id_ex(box_reg, p, cs, pv_cached_font_px(style_cache, p),
                                         sheet, style_cache);
                if (bid >= 0 && inline_deco_box) box_reg->def[bid].display = CSS_DISP_INLINE_BOX;
                if (bid >= 0) {
                    if (!got_boxdeco) {
                        *block_id_out = bid;
                        got_boxdeco = 1;
                    }
                    {
                        /* A margin belongs to an ELEMENT and is applied exactly once,
                         * where that element's box begins -- OUTSIDE its border box.
                         * When this very ancestor is the run's nearest block and has a
                         * box (its own, or one around the inline-level box the run is in),
                         * the box def already carries these
                         * margins (boxdef_from_style) and the painter applies them when
                         * it opens the box. Leaving them on the run too would apply the
                         * same margin a second time INSIDE the box, which is where the
                         * old engine put a block's whole margin-top: it made every
                         * decorated block that much taller instead of moving it down. */
                        if ((block_set_here || blockified) && box != NULL) {
                            box->mt = 0; box->mb = 0;
                            box->mt_pct = 0; box->mb_pct = 0;
                        }
                    }
                    if (prev_box_id >= 0)
                        box_reg->def[prev_box_id].parent_id = bid;
                    prev_box_id = bid;
                    this_box = bid;
                }
            }
            if (cont != NULL && float_el == p && this_box >= 0) cont->float_box = this_box;
            if (cont != NULL && float_oel == p && this_box >= 0) cont->float_obox = this_box;
            /* The container found one step in carried no box of its own: the first
             * box further out is the rect its items lay out in. */
            if (cont != NULL && cont->box_pending && this_box >= 0) {
                cont->box_id = this_box;
                cont->box_pending = 0;
            }
            if (!got_color) {
                int c = -1;
                if (cs->color >= 0) c = cs->color;
                else if (t == LXB_TAG_FONT) c = font_color_attr(el);
                if (c >= 0) { *fg = c; got_color = 1; }
                else if (cs->color == CC_COLOR_CURRENT) color_inherits = 1;
            }
            /* background-color does not inherit in CSS; in this flat model we take
             * the nearest ancestor's so a block's background shows behind its text.
             * The legacy bgcolor attribute is the fallback when no CSS won.
             * currentColor resolves to the element's own color (already resolved in
             * this pass), and transparent propagates as a sentinel. */
            /* background-clip:text (2026-07-19): that ancestor's background
             * lives INSIDE the glyphs (pv_text_ext_merge captures it as the
             * fill source), never as a band behind the text -- skip it here
             * and let an outer ancestor still supply a band background. */
            /* An ancestor that REGISTERS A BOX and paints a background of its own
             * (colour, gradient or image) ends the search with NO row band: that
             * box paints the background itself, over its exact rect. Letting the
             * walk continue past it handed the row an OUTER element's colour and
             * painted it, full width, on top of what the box had just drawn --
             * every gradient hero lost its heading to a band of the page colour,
             * and a narrow box's band overhung its edges. */
            if (!got_bg && cs->bg_clip != CSS_BGC_TEXT && this_box >= 0 &&
                (cs->background >= 0 || cs->bg_grad_n >= 2 || cs->bg_image_url[0] != '\0')) {
                *bg = -1;
                got_bg = 1;
            }
            if (!got_bg && cs->bg_clip != CSS_BGC_TEXT) {
                int b = -1;
                if (cs->background >= 0) b = cs->background;
                else if (cs->background == CC_COLOR_CURRENT && got_color) b = *fg;
                else if (cs->background == CC_COLOR_TRANSPARENT) b = CC_COLOR_TRANSPARENT;
                if (b >= 0 || b == CC_COLOR_TRANSPARENT) { *bg = b; got_bg = 1; }
            }
            if (!got_align && cs->text_align != CSS_ALIGN_UNSET) {
                *align = (int)cs->text_align; got_align = 1;
            }
            if (row_align_seek && !row_align_found && cs->text_align != CSS_ALIGN_UNSET) {
                row_align = (int)cs->text_align; row_align_found = 1;
            }
            if (!got_fs && cs->font_scale != 0) {
                if (heading_here) heading_fs_own = 1;
                if (cs->font_abs) {
                    *font_scale = round_font(cs->font_scale * fs_rel);
                    /* An absolute font-size REPLACES the user-agent heading scale
                     * only when the author declared it ON the heading (or inside
                     * it): that is a declaration for the same property on the same
                     * element, and a real cascade lets it win. Declared on an
                     * ANCESTOR it is merely the heading's INHERITED value, and the
                     * UA rule `h1 { font-size: 2em }` still doubles it -- so it must
                     * stay a multiplier of the UA base, not replace it.
                     *
                     * Treating every absolute size as a replacement made
                     * `body { font-size: 16px }` -- which is on essentially every
                     * real page, and is what the `font` shorthand expands to --
                     * render h1, h2 and p at exactly the same size: the whole
                     * document lost its heading hierarchy. The multiplier is exact
                     * rather than approximate because font_scale is already a
                     * percent of the same 16px root that the UA base is built from,
                     * so base(= scale x 16) x font_scale(= px/16) == scale x px. */
                    *font_abs = (got_heading && !heading_here && !heading_fs_own) ? 0 : 1;
                    got_fs = 1;
                } else {
                    fs_rel *= (double)cs->font_scale / CSS_FONT_ONE;
                    /* Clamp every step, not just the product: a hostile page nesting
                     * hundreds of `font-size:2em` must not overflow the accumulator. */
                    if (fs_rel > PV_FONT_REL_MAX) fs_rel = PV_FONT_REL_MAX;
                    else if (fs_rel < PV_FONT_REL_MIN) fs_rel = PV_FONT_REL_MIN;
                    fs_rel_any = 1;
                }
            }
            if (!got_lh && cs->line_scale != 0) {
                *line_scale = (cs->line_scale > 0) ? cs->line_scale : 0;   /* CSS_LINE_NORMAL */
                got_lh = 1;
            }
            /* text-decoration: nearest ancestor that sets it (incl. an explicit
             * `none` = 0, which drops a link underline). -1 means still unset. */
            if (!got_deco && cs->text_decoration != -1) { *deco = cs->text_decoration; got_deco = 1; }
            if (!got_deco && stops_decoration(p, cs, sheet, style_cache)) {
                /* The UA underline of the link the run is in -- this element or one inside it -- is
                 * the link's own: -1 leaves it to the painter. */
                *deco = (node_tag(p) == LXB_TAG_A || *href != NULL) ? -1 : 0;
                got_deco = 1;
            }
            /* Nearest flex/grid container: derived from the SAME resolved css_style
             * (cs) as the colors above, so a <style> rule feeds gap/justify/columns,
             * not just an inline style=. Its runs share one id so the presentation
             * layer can lay the container out. Structure, so render_doc applies it
             * regardless of caps.css. */
            /* Flex/grid containers on the walk. EVERY one is registered and
             * DESCRIBED (reg->def), not just the innermost: laying out an outer
             * container needs its own parameters, and a grid whose children are all
             * flex containers has no run that would otherwise carry them. The
             * ancestor chain (anc_id/anc_item) is recorded innermost-first so
             * pv_build can link parent_id/parent_item. The INNERMOST one additionally
             * fills *cont (the run's own container annotation), exactly as before.
             *
             * A real display:flex|grid wins over the anonymous inline-block row: the
             * two are mutually exclusive for one element, and the author's own
             * declaration is never overwritten by the synthesised row. */
            {
                int is_real = is_real_cont || is_table_cont;
                int is_anon = is_anon_cont;
                /* The item of a table grid is the CELL, two or three levels in (past the
                 * row and the row group), and it carries no flex/grid item properties. */
                const lxb_dom_node_t *item_el = is_table_cont ? tcell : prev_el;
                int have_item = is_table_cont ? 1 : have_prev_el;
                int item_props = have_prev_el && !is_table_cont;
                /* CSS Flexbox 4.1: an absolutely positioned child of a flex (or grid)
                 * container is NOT an item -- it is placed by the positioner and takes
                 * no share of the line. Skipping the whole block leaves the run with no
                 * membership in this container (and none in any container further out,
                 * since it is out of flow with respect to those too), while the
                 * container itself is still registered by the in-flow siblings that DO
                 * belong to it. Without this an absolutely positioned sibling ate a
                 * full item share and starved the growing items beside it. */
                if (reg != NULL && (is_real || is_anon) && !oof_below) {
                    int cid_here = container_id(reg, p);
                    if (cid_here >= 0) {
                        pv_cont_def *cd = &reg->def[cid_here];
                        if (is_table_cont) {
                            cd->display = BX_DISPLAY_GRID;
                            cd->cols = table_columns(p, flowreg);
                            cd->justify = FX_JUSTIFY_START;
                            cd->gap = pv_table_spacing(cs);
                            cd->row_gap = cd->gap;
                            cd->is_table = (cs->table_layout == CSS_TL_FIXED) ? PV_TABLE_FIXED : PV_TABLE_AUTO;
                        } else if (is_real) {
                            cd->display = (cs->display == CSS_DISP_FLEX) ? BX_DISPLAY_FLEX
                                                                        : BX_DISPLAY_GRID;
                            cd->gap = (cs->gap >= 0) ? cs->gap : 0;
                            cd->justify = (cs->display == CSS_DISP_GRID && cs->justify == CSS_JUSTIFY_UNSET)
                                          ? FX_JUSTIFY_NORMAL : css_to_fx_justify(cs->justify);
                            /* grid_cols < 0 is the repeat(auto-fill) marker
                             * (-min_px, spec/css.md 2026-10-09): it MUST survive
                             * to layout_container, which counts tracks itself.
                             * Clamping it to 1 here would silently unmark it. */
                            cd->cols = (cs->display == CSS_DISP_GRID)
                                       ? (cs->grid_cols != 0 ? cs->grid_cols : 1) : 0;
                            if (cs->display == CSS_DISP_GRID) {
                                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) {
                                    cd->col_w[gk] = cs->grid_col_w[gk];
                                    cd->col_min[gk] = cs->grid_col_min[gk];
                                }
                                cd->rows = (cs->grid_rows > 0) ? cs->grid_rows : 0;
                                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
                                    cd->row_h[gk] = cs->grid_row_h[gk];
                                cd->auto_col = cs->grid_auto_col;
                                cd->auto_col_min = cs->grid_auto_col_min;
                                cd->grid_flow = (cs->grid_auto_flow != CSS_GF_UNSET)
                                                ? cs->grid_auto_flow : 0;
                                /* grid-template-areas defines the EXPLICIT grid just
                                 * as grid-template-columns/-rows do (CSS Grid 1 7.3):
                                 * a template with more columns than the track list
                                 * creates the missing ones. Taking the larger of the
                                 * two is what makes `grid-template-areas` work on its
                                 * own, which is how it is usually written. */
                                fx_area_map am;
                                if (fx_grid_areas_parse(cs->grid_areas, &am) == FX_OK) {
                                    if (am.cols > cd->cols) cd->cols = am.cols;
                                    if (am.rows > cd->rows) cd->rows = am.rows;
                                }
                                /* A column no template names is an implicit one. */
                                for (int gk = cs->grid_cols; gk >= 0 && gk < cd->cols && gk < PV_GRID_TRACKS; ++gk) {
                                    cd->col_w[gk] = cd->auto_col;
                                    cd->col_min[gk] = cd->auto_col_min;
                                }
                            }
                            cd->direction = (cs->flex_direction != CSS_FD_UNSET)
                                            ? cs->flex_direction : 0;
                            cd->wrap = (cs->flex_wrap != CSS_FW_UNSET) ? cs->flex_wrap : 0;
                            cd->row_gap = (cs->row_gap >= 0) ? cs->row_gap : 0;
                            cd->align_items = (cs->align_items != CSS_AK_UNSET)
                                              ? cs->align_items : 0;
                            cd->align_content = (cs->align_content != CSS_AK_UNSET)
                                                ? cs->align_content : 0;
                            cd->justify_items = (cs->justify_items != CSS_AK_UNSET)
                                                ? cs->justify_items : 0;
                        } else if (is_cell_row) {
                            cd->display = BX_DISPLAY_FLEX;
                            cd->justify = FX_JUSTIFY_START;
                            cd->align_items = CSS_AK_STRETCH;
                            cd->direction = CSS_FD_ROW;
                            cd->wrap = CSS_FW_NOWRAP;
                        } else {
                            cd->display = BX_DISPLAY_FLEX;
                            cd->gap = row_atoms_space_separated(p, sheet, style_cache)
                                      ? PV_GAP_WORD_SPACE : 0;
                            cd->anon_row = 1;
                            cd->cols = 0;
                            /* This row models an INLINE FORMATTING CONTEXT, and an
                             * inline box that does not fit the current line box opens
                             * a new one (CSS 2.1 9.4.2). A nowrap flex row instead
                             * puts every item on ONE line by definition, so a nav bar
                             * or tag cloud ran off the page sideways. An AUTHOR
                             * display:flex is untouched -- there the absence of
                             * flex-wrap really does mean nowrap. */
                            cd->wrap = CSS_FW_WRAP;
                            cd->justify = (cs->text_align == CSS_ALIGN_CENTER) ? FX_JUSTIFY_CENTER
                                        : (cs->text_align == CSS_ALIGN_RIGHT)  ? FX_JUSTIFY_END
                                                                              : FX_JUSTIFY_START;
                            /* A lone floated container packs to its float side. */
                            int fside = row_lone_float_side(p, sheet, style_cache);
                            if (fside == CSS_FLOAT_RIGHT) cd->justify = FX_JUSTIFY_END;
                            else if (fside == CSS_FLOAT_LEFT) cd->justify = FX_JUSTIFY_START;
                        }
                        if (this_box >= 0 && cd->box_id < 0) {
                            cd->box_id = this_box;
                            cd->box_own = 1;
                        }
                        if (cont != NULL && cont->anc_n < PV_CONT_DEPTH) {
                            int a = cont->anc_n;
                            cont->anc_id[a] = cid_here;
                            cont->anc_item[a] = have_item ? item_el : NULL;
                            /* prev_* hold the flex props of prev_el, the direct child
                             * of this container (p) on the chain -- exactly the item
                             * whose slot the NEXT-inner container occupies. */
                            cont->anc_item_grow[a]   = item_props ? prev_grow       : -1;
                            cont->anc_item_shrink[a] = item_props ? prev_shrink     : -1;
                            cont->anc_item_basis[a]  = item_props ? prev_basis      : CSS_LEN_UNSET;
                            cont->anc_item_order[a]  = item_props ? prev_order      : CSS_LEN_UNSET;
                            cont->anc_item_align[a]  = is_table_cont ? cell_content_align(tcell, sheet, style_cache)
                                                     : !item_props ? CSS_AK_UNSET
                                                     : cd->anon_row ? PV_ITEM_VA(prev_valign) : prev_align_self;
                            cont->anc_item_jself[a]  = item_props ? prev_justify_self : CSS_AK_UNSET;
                            cont->anc_item_mauto[a]  = item_props ? prev_mauto      : 0;
                            cont->anc_item_gl[a][0]  = item_props ? prev_gcs : FX_GL_AUTO;
                            cont->anc_item_gl[a][1]  = item_props ? prev_gce : FX_GL_AUTO;
                            cont->anc_item_gl[a][2]  = item_props ? prev_grs : FX_GL_AUTO;
                            cont->anc_item_gl[a][3]  = item_props ? prev_gre : FX_GL_AUTO;
                            if (item_props) area_lines(cs, cd, prev_area_name, cont->anc_item_gl[a]);
                            /* A cell that is itself a container (it holds a nested table)
                             * sits in its table by its row and column, as grid lines. */
                            pv_slot slot;
                            if (is_table_cont && table_cell_slot(flowreg, p, tcell, &slot) &&
                                slot.row + 1 + slot.rows <= FX_GL_LINE_MAX) {
                                cont->anc_item_gl[a][0] = slot.col + 1;
                                cont->anc_item_gl[a][1] = slot.col + 1 + slot.cols;
                                cont->anc_item_gl[a][2] = slot.row + 1;
                                cont->anc_item_gl[a][3] = slot.row + 1 + slot.rows;
                            }
                            cont->anc_n++;
                        }

                        /* A container with NO box of its own inherits the first box
                         * found FURTHER OUT -- the same "box_pending" rule the run's
                         * own annotation uses. Without it such a container reported
                         * box_id -1, the presentation layer had no boundary to stop
                         * the item box walk at, and it re-opened the wrapper box
                         * inside every item. Applied to every container recorded so
                         * far on this walk (they are all inside this element). */

                        /* The innermost container is also the run's own annotation. */
                        if (!got_cont && cont != NULL) {
                            /* An anonymous inline-block row is aligned by the
                             * text-align its OWN element inherits -- found from here
                             * outward -- never by one declared inside an item (a
                             * <button>'s UA text-align:center). */
                            if (cd->anon_row) {
                                row_align_seek = 1;
                                if (cs->text_align != CSS_ALIGN_UNSET) {
                                    row_align = (int)cs->text_align; row_align_found = 1;
                                }
                            }
                            cont->id = cid_here;
                            cont->display = cd->display;
                            cont->gap = cd->gap;
                            cont->justify = cd->justify;
                            cont->cols = cd->cols;
                            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
                                cont->col_w[gk] = cd->col_w[gk];
                            cont->direction = cd->direction;
                            cont->wrap = cd->wrap;
                            cont->row_gap = cd->row_gap;
                            cont->align_items = cd->align_items;
                            cont->align_content = cd->align_content;
                            cont->justify_items = cd->justify_items;
                            cont->grid_rows = cd->rows;
                            cont->grid_flow = cd->grid_flow;
                            cont->anon_row = cd->anon_row;
                            /* Stage 3: direction is the CONTAINER's; grow/shrink/basis/
                             * order are the ITEM's (the element one step more inner). */
                            if (is_table_cont) {
                                /* HTML colspan/rowspan are the cell's grid spans. */
                                cont->item = tcell;
                                cont->align_self = cell_content_align(tcell, sheet, style_cache);
                                /* The cell's own slot: a short row, an empty row or a
                                 * colspan must not let the next row's cells slide into
                                 * the gap, which auto-placement would do. */
                                pv_slot slot = { -1, -1, 1, 1 };
                                if (table_cell_slot(flowreg, p, tcell, &slot)) {
                                    cont->grid_row_start = slot.row;
                                    cont->grid_col_start = slot.col;
                                }
                                cont->col_span = (slot.cols > 1) ? slot.cols : 0;
                                cont->row_span = (slot.rows > 1) ? slot.rows : 0;
                            } else if (have_prev_el) {
                                cont->grow = prev_grow; cont->shrink = prev_shrink;
                                cont->basis = prev_basis; cont->order = prev_order;
                                cont->align_self = cd->anon_row ? PV_ITEM_VA(prev_valign) : prev_align_self;
                                cont->justify_self = prev_justify_self;
                                cont->mauto = prev_mauto;
                                if (is_real) {
                                    /* Line placement (CSS Grid 1 8.3, spec/grid_areas.md
                                     * 6): resolved against THIS container's explicit
                                     * tracks; an auto-fill count (negative marker) is
                                     * only known at layout, so it passes as unknown. */
                                    int gl[4] = { prev_gcs, prev_gce, prev_grs, prev_gre }, span;
                                    area_lines(cs, cd, prev_area_name, gl);
                                    fx_grid_line_resolve(gl[0], gl[1], cd->cols > 0 ? cd->cols : 0,
                                                         &cont->grid_col_start, &span);
                                    cont->col_span = (span > 1) ? span : 0;
                                    fx_grid_line_resolve(gl[2], gl[3], cd->rows > 0 ? cd->rows : 0,
                                                         &cont->grid_row_start, &span);
                                    cont->row_span = (span > 1) ? span : 0;
                                }
                                cont->item = prev_el;
                            }
                            if (this_box >= 0) cont->box_id = this_box;
                            else cont->box_pending = 1;
                            got_cont = 1;
                        }
                    }
                }
                if (this_box >= 0 && cont != NULL) {
                    for (int ak = 0; ak < cont->anc_n; ++ak) {
                        int aid = cont->anc_id[ak];
                        if (aid >= 0 && (size_t)aid < reg->count &&
                            reg->def[aid].box_id < 0)
                            reg->def[aid].box_id = this_box;
                    }
                }
            }
            if (is_table_cont) tcell = NULL;
            /* A display:contents element is transparent to box generation: the
             * item of the container above it is ITS child, with that child's own
             * flex/grid properties (Display 3 2.5). */
            if (cs->display != CSS_DISP_CONTENTS && !(reg != NULL && is_row_wrapper(p, cs, sheet, style_cache))) {
                prev_grow = cs->flex_grow; prev_shrink = cs->flex_shrink;
                prev_basis = cs->flex_basis; prev_order = cs->order;
                prev_align_self = cs->align_self;
                prev_valign = cs->valign;
                prev_justify_self = cs->justify_self;
                prev_mauto = pv_mauto_of(cs);
                prev_gcs = cs->grid_col_start; prev_gce = cs->grid_col_end;
                prev_grs = cs->grid_row_start; prev_gre = cs->grid_row_end;
                prev_area_name = cs->grid_area_name;
                have_prev_el = 1;
                prev_el = p;
            }
        }
        /* NOT stopped at `base`. Inheritance in CSS starts at the ROOT element, and
         * base is the RENDERING root (<body>), one level below it. Breaking here
         * dropped every `html { ... }` declaration -- font-size, color, font-family --
         * and `html{font-size:90%|62.5%|...}` is an ordinary idiom, so the whole page
         * rendered at the wrong text size. Only the document node sits above <html>
         * and it is not an element, so the loop ends immediately after it either way;
         * the walk stays bounded by the DOM depth exactly as before. */
    }
    /* `color:inherit` (or currentColor, its synonym in `color`) with no ancestor
     * that sets a colour inherits the INITIAL colour -- CanvasText, black -- never a
     * UA link colour: `a{color:inherit}` is how every reset strips the link blue. */
    if (!got_color && color_inherits) *fg = 0x000000;

    /* The OUTERMOST founder folds back to -1 when the nearest IS the outermost
     * (spec/float.md §7d.1): a single-level float matched once, so oid == id,
     * and the painter must take the old inline path byte-identically. Only a
     * genuinely nested float (oid != id) takes the deferred-column path. */
    if (cont->float_oid == cont->float_id) {
        cont->float_oid = -1;
        cont->float_oside = 0;
        cont->float_oml = 0; cont->float_oml_pct = 0;
        cont->float_omr = 0; cont->float_omr_pct = 0;
        cont->float_ow = 0; cont->float_ow_pct = 0; cont->float_obox = -1;
    }

    /* The walk ended with relative font-sizes and no absolute anchor: the product
     * stays RELATIVE to the block's user-agent size, which is exactly right for an
     * inline inside a heading (`<h1>big <span style="font-size:.5em">small</span>`). */
    if (!got_fs && fs_rel_any) {
        *font_scale = round_font(CSS_FONT_ONE * fs_rel);
        *font_abs = heading_fs_own;
    }
    ext->size_from_medium = !got_fs;
    if (ext->raise_line != 0) {
        ext->valign = ext->raise_line;
    } else {
        double t10 = ext->raise_px * 10.0;
        int r10 = (t10 > PV_RAISE_MAX) ? PV_RAISE_MAX : (t10 < -PV_RAISE_MAX) ? -PV_RAISE_MAX
                : (int)(t10 + (t10 < 0.0 ? -0.5 : 0.5));
        if (r10 != 0) ext->valign = PV_RAISE(r10);
    }

    /* text-align INHERITS, so the anonymous inline-block row's own element rarely
     * declares it -- a `body{text-align:center}` page centres its buttons through
     * inheritance. The resolved value is only known now that the walk has finished,
     * so the row adopts it here. A real flex container keeps its justify-content. */
    if (cont != NULL && cont->anon_row && cont->justify == FX_JUSTIFY_START) {
        if (row_align == CSS_ALIGN_CENTER)     cont->justify = FX_JUSTIFY_CENTER;
        else if (row_align == CSS_ALIGN_RIGHT) cont->justify = FX_JUSTIFY_END;
        /* The DESCRIPTOR must learn it too: the presentation layer lays a container
         * out from the table, so leaving the inherited alignment only on the run
         * annotation put every centred call-to-action button back on the left. */
        if (reg != NULL && cont->id >= 0 && (size_t)cont->id < reg->count)
            reg->def[cont->id].justify = cont->justify;
    }
    if (box != NULL) {
        /* A float is blockified (CSS 2.1 9.7): a run of a floated <span> is the span's, not the
         * surrounding <p>'s, while a <p> inside a floated <div> is its own block. */
        const lxb_dom_node_t *b = *block;
        for (const lxb_dom_node_t *a = b; float_el != NULL && a != NULL; a = a->parent)
            if (a == float_el) float_el = NULL;
        if (float_el != NULL) b = float_el;
        box->block_node = (reg != NULL) ? pv_node_map_id(reg->nodes, b) : DOM_NODE_NONE;
    }
}

/* Collapses ASCII whitespace runs to a single space into a fresh buffer. */
char *collapse_ws(const char *s, size_t n) {
    if (n == (size_t)-1) return NULL;
    char *out = (char *)malloc(n + 1);
    if (out == NULL) return NULL;
    size_t o = 0;
    int prev_ws = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        int ws = (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f');
        if (ws) {
            if (!prev_ws) out[o++] = ' ';
            prev_ws = 1;
        } else {
            out[o++] = (char)c;
            prev_ws = 0;
        }
    }
    out[o] = '\0';
    return out;
}

int pv_frame_srcdoc(const lxb_dom_node_t *n) {
    size_t l = 0;
    return n != NULL && n->local_name == LXB_TAG_IFRAME
           && lxb_dom_element_get_attribute(lxb_dom_interface_element((lxb_dom_node_t *)n), (const lxb_char_t *)"srcdoc", 6, &l) != NULL && l > 0;
}

int pv_frame_marked(const lxb_dom_node_t *n) {
    if (n == NULL || n->local_name != LXB_TAG_IFRAME) return 0;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    size_t fl = 0, sl = 0;
    const lxb_char_t *f = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"data-fzf", 8, &fl);
    const lxb_char_t *src = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl);
    /* A blank frame is an empty box of its size, not a link to follow. */
    if (f == NULL && pv_frame_srcdoc(n)) return 1;
    if (!pv_frame_srcdoc(n) && (src == NULL || sl == 0 || (sl >= 11 && strncasecmp((const char *)src, "about:blank", 11) == 0))) return 1;
    return f != NULL && fl > 0;
}

/* The width/height of an <svg> are CSS lengths (SVG 2 8.2), `em` ones included. */
int parse_svg_dim(const lxb_char_t *s, size_t len, double font_px) {
    char v[32];
    int px = parse_dim(s, len);
    if (px < 0 && (s == NULL || len == 0 || s[0] != '.')) return px;
    if (len >= sizeof v || !isalpha((unsigned char)s[len - 1])) return px;
    memcpy(v, s, len);
    v[len] = '\0';
    cl_ctx cx = cl_ctx_initial();
    double used = 0.0;
    if (font_px > 0.0) cx.font_size = font_px;
    if (cl_resolve(v, &cx, &used) != CL_OK || !(used > 0.0)) return px;
    return used < PV_MAX_DIM ? (int)(used + 0.5) : PV_MAX_DIM;
}

int parse_dim(const lxb_char_t *s, size_t len) {
    if (s == NULL || len == 0) return -1;
    size_t i = 0;
    while (i < len && (s[i] == ' ' || s[i] == '\t')) ++i;
    if (i >= len || s[i] < '0' || s[i] > '9') return -1;
    long v = 0;
    for (; i < len && s[i] >= '0' && s[i] <= '9'; ++i) {
        v = v * 10 + (s[i] - '0');
        if (v > PV_MAX_DIM) { v = PV_MAX_DIM; break; }
    }
    /* `width="30%"` is a percentage of the containing block (HTML 2.4.4.5), never 30 px. */
    while (i < len && ((s[i] >= '0' && s[i] <= '9') || s[i] == '.')) ++i;
    if (i < len && s[i] == '%') return -1;
    return (int)v;
}
