/*
 * css_cascade — the element cascade: matched rules remembered between passes and
 * applied in specificity/layer/document order into a css_style.
 */

#include "css_internal.h"

css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                            const char *inline_style, size_t inline_len,
                            cvr_table *own_out);
static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                              const char *inline_style, size_t inline_len,
                              cvr_table *own_out, int want_pseudo);


static int cand_cmp(const void *pa, const void *pb) {
    const css_cand *a = (const css_cand *)pa, *b = (const css_cand *)pb;
    int nc = strcmp(a->entry, b->entry);   /* group by name ("--name\0...") */
    if (nc != 0) return nc;
    if (a->imp != b->imp) return a->imp < b->imp ? -1 : 1;
    if (a->espec != b->espec) return a->espec < b->espec ? -1 : 1;
    if (a->ord != b->ord) return a->ord < b->ord ? -1 : 1;
    return (a->idx > b->idx) - (a->idx < b->idx);
}

/* The element's winning custom properties from its matched rules: grouped by name
 * and sorted into cascade order, so the last of each group is the winner. A winner
 * whose value is already the one the element inherits (`inh`) is not stored: it
 * changes no lookup, and a universal rule re-declaring Tailwind's thirty --tw-*
 * resets on every element would otherwise cost a table per element. A
 * ::before/::after rule declares them for the pseudo box, not the element. */
static void element_custom_props(const css_sheet *sheet, const css_match *mt, size_t nm,
                                 const cvr_scope *inh, cvr_table *own) {
    if (sheet == NULL || nm == 0) return;
    size_t n = 0;
    for (size_t k = 0; k < nm; ++k) {
        if (mt[k].pseudo == PSEUDO_BEFORE || mt[k].pseudo == PSEUDO_AFTER) continue;
        const css_rule *r = &sheet->rules[mt[k].sel->rule];
        for (size_t d = 0; d < r->count; ++d)
            if (sheet->decls[r->start + d].prop == P_META_CUSTOM) ++n;
    }
    if (n == 0) return;
    css_cand *c = (css_cand *)calloc(n, sizeof *c);
    if (c == NULL) return;
    size_t o = 0;
    for (size_t k = 0; k < nm && o < n; ++k) {
        if (mt[k].pseudo == PSEUDO_BEFORE || mt[k].pseudo == PSEUDO_AFTER) continue;
        const css_sel *sel = mt[k].sel;
        const css_rule *r = &sheet->rules[sel->rule];
        for (size_t d = 0; d < r->count && o < n; ++d) {
            const css_decl *dc = &sheet->decls[r->start + d];
            if (dc->prop != P_META_CUSTOM || dc->ival < 0 || (size_t)dc->ival >= sheet->nraw)
                continue;
            c[o].imp = dc->important;
            c[o].espec = car_effective_spec(sel->spec, sel->layer, dc->important);
            c[o].ord = sel->order;
            c[o].idx = (int)(r->start + d);
            c[o].entry = sheet->raw[dc->ival];
            ++o;
        }
    }
    qsort(c, o, sizeof *c, cand_cmp);
    for (size_t k = 0; k < o; ++k) {
        if (k + 1 < o && strcmp(c[k].entry, c[k + 1].entry) == 0) continue;  /* not the winner */
        const char *name = c[k].entry;
        size_t nl = strlen(name);
        const char *val = name + nl + 1;
        const char *was = cvr_lookup(inh, name, nl);
        if (was != NULL && strcmp(was, val) == 0) continue;
        (void)cvr_set(own, name, nl, val, strlen(val));
    }
    free(c);
}

/* Re-resolves one var() source ("prop\0value") against the element's scope and
 * applies what it interprets to, exactly as the rule would have. */
/* The element's nearest query container's content box for container query units:
 * cqw/cqi from the nearest inline-size or size container, cqh/cqb from the nearest size
 * container; -1 where unknown (no container, or its size not yet measured). */
static void cq_container_box(const css_element *el, double *w, double *h) {
    *w = -1.0;
    *h = -1.0;
    int wdone = 0;
    for (const cmq_container *c = (el != NULL) ? el->containers : NULL; c != NULL; c = c->parent) {
        if (c->type == CMQ_CT_NORMAL) continue;
        if (!wdone) { *w = (c->width_px >= 0) ? (double)c->width_px : -1.0; wdone = 1; }
        if (c->type == CMQ_CT_SIZE) break;   /* its height is not measured yet: -1 */
    }
}

/* Rewrites container query units of v in place against el's container (spec/css_length.md
 * section 12). Returns 0 when the result does not fit (the declaration is dropped). */
static int cq_resolve_text(char *v, size_t cap, const css_element *el, const css_sheet *sheet) {
    if (!cl_has_cq_units(v)) return 1;
    double w, h;
    cq_container_box(el, &w, &h);
    double fw, fh;
    sheet_viewport(sheet, &fw, &fh);
    char out[CSS_URL_MAX];
    if (cl_cq_rewrite(v, w, h, fw, fh, out, sizeof out) == (size_t)-1 || strlen(out) >= cap)
        return 0;
    memcpy(v, out, strlen(out) + 1);
    return 1;
}

static void apply_var_source(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                             const char *entry, int important, const cvr_scope *sc,
                             int spec, int layer, int ord, int pseudo,
                             const css_element *el, const css_sheet *sheet) {
    const char *prop = entry;
    const char *val = entry + strlen(entry) + 1;
    char resolved[CSS_URL_MAX];
    /* Invalid at computed-value time: the property is unset, a weaker rule does not come back
     * (CSS Variables 1 section 3). */
    if (!cvr_resolve(val, resolved, sizeof resolved, sc)) memcpy(resolved, "unset", sizeof "unset");
    if (!cq_resolve_text(resolved, sizeof resolved, el, sheet)) return;
    char picked[CSS_URL_MAX];
    double vw, vh;
    sheet_viewport(sheet, &vw, &vh);
    if (cb_math_pick(prop, resolved, vw, vh, picked, sizeof picked))
        memcpy(resolved, picked, strlen(picked) + 1);
    css_decl tmp[CSS_DECL_SLOTS_MIN];
    memset(tmp, 0, sizeof tmp);
    char urls[CSS_VAR_POOL][CSS_URL_MAX];
    char texts[CSS_VAR_POOL][CSS_URL_MAX];
    size_t nu = 0, nt = 0;
    int known = 1;
    int nw = interpret_prop(prop, resolved, tmp, (int)CSS_DECL_SLOTS_MIN, urls, &nu,
                            CSS_VAR_POOL, texts, &nt, CSS_VAR_POOL, &known);
    /* What the variables gave is no value of this property (`background-color: none`): unset too. */
    if (nw <= 0 && known)
        nw = interpret_prop(prop, "unset", tmp, (int)CSS_DECL_SLOTS_MIN, urls, &nu,
                            CSS_VAR_POOL, texts, &nt, CSS_VAR_POOL, &known);
    for (int i = 0; i < nw; ++i) {
        tmp[i].important = important;
        apply_decl(o, wi, ws, wo, wem, wv, &tmp[i], spec, layer, ord,
                   (const char (*)[CSS_URL_MAX])urls, (const char (*)[CSS_URL_MAX])texts,
                   pseudo, el, sheet);
    }
}

/* Applies one matched rule. es == NULL: the page-global meaning of every var()
 * (markers skipped, their spans applied). Otherwise each marker is re-resolved
 * against es and its span skipped. */
static void apply_rule(css_style *o, int *wi, int *ws, int *wo, int *wem, int *wv,
                       const css_sheet *sheet, const css_sel *sel, int pseudo,
                       const cvr_scope *es, const css_element *el) {
    const css_rule *r = &sheet->rules[sel->rule];
    for (size_t d = 0; d < r->count; ++d) {
        const css_decl *dc = &sheet->decls[r->start + d];
        if (dc->prop == P_META_CUSTOM) continue;
        if (dc->prop == P_META_CQSRC) {
            /* Always per element: the container differs even where no var() scope does. */
            const cvr_scope gs = { NULL, &sheet->vars, NULL, &sheet->initial };
            if (dc->ival >= 0 && (size_t)dc->ival < sheet->nraw)
                apply_var_source(o, wi, ws, wo, wem, wv, sheet->raw[dc->ival], dc->important,
                                 es != NULL ? es : &gs, sel->spec, sel->layer, sel->order,
                                 pseudo, el, sheet);
            d += (size_t)dc->span;
            continue;
        }
        if (dc->prop == P_META_VARSRC) {
            if (es != NULL) {
                if (dc->ival >= 0 && (size_t)dc->ival < sheet->nraw)
                    apply_var_source(o, wi, ws, wo, wem, wv, sheet->raw[dc->ival],
                                     dc->important, es, sel->spec, sel->layer,
                                     sel->order, pseudo, el, sheet);
                d += (size_t)dc->span;
            }
            continue;
        }
        apply_decl(o, wi, ws, wo, wem, wv, dc, sel->spec, sel->layer, sel->order,
                   sheet->bg_urls, sheet->content_urls, pseudo, el, sheet);
    }
}

/*
 * Folds every font-relative length in the resolved style against this element's
 * computed font-size. This is the ONE place a font-relative length becomes
 * pixels, the way bx_lp_px is the one place a percentage does
 * (spec/css_length.md section 8.5).
 *
 * The correction is applied by re-running apply_decl with the winning
 * declaration's OWN specificity and order -- the cascade's test is
 * `ord >= wo[slot]`, so re-applying wins -- instead of a parallel slot->field
 * switch. A second mapping would be duplicated knowledge that goes stale the
 * next time a length property is added; this way a new property is folded as
 * soon as its emitter records a coefficient, with no edit here at all.
 *
 * Inert when the element computes to the initial font-size, which is what makes
 * the whole mechanism provably a no-op on a page that never restyles text.
 */
static void fold_font_relative(css_style *o, int *wi, int *ws, int *wo,
                               const int *wem, const int *wv,
                               const css_element *el,
                               const char (*urltab)[CSS_URL_MAX],
                               const char (*contenttab)[CSS_URL_MAX],
                               const css_sheet *sheet) {
    double fs = computed_font_size(o, el);
    if (!isfinite(fs) || fs <= 0.0) return;
    /* `calc(.75em + 1px)`: the inherited size is known here, so the sum becomes a plain length. */
    if (wem[P_FONTSIZE] != 0 && !o->font_abs && o->font_scale > 0) {
        fs += (double)wem[P_FONTSIZE] / 1000.0;
        if (fs < 0.0) fs = 0.0;
        o->font_scale = css_round_clamp(fs / CL_INITIAL_FONT_SIZE * CSS_FONT_ONE,
                                        CSS_FONT_SCALE_MIN, CSS_FONT_SCALE_MAX);
        o->font_abs = 1;
        fs = computed_font_size(o, el);
    }
    /* 1lh is the element's computed line-height (CSS Values 4 6.1.1): its own
     * declaration, else the inherited one, else `normal`. ival took each lh at the
     * initial context's, so the correction is (lines) x (used - initial). */
    if (wem[P_LINEHEIGHT] != 0 && o->line_scale > 0 && o->line_scale < CSS_LINE_ABS_BASE)
        o->line_scale = CSS_LINE_ABS_BASE
                      + css_round_clamp(css_line_height_px(o->line_scale, fs) * 10.0, 1,
                                        CSS_LINE_ABS_MAX_PX * 10);
    else if (wem[P_LINEHEIGHT] != 0 && o->line_scale >= CSS_LINE_ABS_BASE)
        o->line_scale = CSS_LINE_ABS_BASE
                      + css_round_clamp((css_line_height_px(o->line_scale, fs)
                                         + (double)wem[P_LINEHEIGHT] / 1000.0
                                         * (fs - CL_INITIAL_FONT_SIZE)) * 10.0,
                                        0, CSS_LINE_ABS_MAX_PX * 10);
    int ls = o->line_scale != 0 ? o->line_scale : (el != NULL ? el->line_scale : 0);
    double lh_px = ls > 0 ? css_line_height_px(ls, fs) : CL_NORMAL_LINE_RATIO * fs;
    const double lh0 = CL_NORMAL_LINE_RATIO * CL_INITIAL_FONT_SIZE;
    if (!isfinite(lh_px) || lh_px <= 0.0) lh_px = lh0;
    if (fs == CL_INITIAL_FONT_SIZE && lh_px == lh0) return;

    for (int slot = 0; slot < P_NSLOTS; ++slot) {
        const int lhm = wem[P_NSLOTS + slot];
        if ((wem[slot] == 0 && lhm == 0) || slot == P_LINEHEIGHT || slot == P_FONTSIZE)
            continue;
        /* CSS_LEN_AUTO/UNSET are sentinels, not lengths: scaling them would turn
         * `width:auto` into a number. The emitter already refuses to record a
         * coefficient for auto; this is the belt to that braces. */
        if (wv[slot] == CSS_LEN_AUTO || wv[slot] == CSS_LEN_UNSET ||
            wv[slot] == CSS_WIDE_RESET) continue;

        double px = cl_em_refit((double)wv[slot], (double)wem[slot] / 1000.0,
                                CL_INITIAL_FONT_SIZE, fs);
        if (lhm != 0) px += (double)lhm / 1000.0 * (lh_px - lh0);
        css_decl folded = {
            .prop = slot,
            .ival = css_round_clamp(px, -CSS_LEN_MAX, CSS_LEN_MAX),
            .important = wi[slot],
            .emil = 0,   /* already folded: never fold twice */
            .lhil = 0,
        };
        if (folded.ival == wv[slot]) continue;   /* nothing moved */
        apply_decl(o, wi, ws, wo, NULL, NULL, &folded,
                   ws[slot], -1, wo[slot], urltab, contenttab, -1, el, sheet);
    }
}

/* A <length-percentage> for comparing only; layout resolves the real one (bx_lp_px). */
static double lp_at(int px, int pm, double basis) {
    const int none = px == CSS_LEN_UNSET || px == CSS_LEN_AUTO;
    return (none ? 0.0 : (double)px) + basis * (double)pm / 1000.0;
}

/* min-/max- (px, pm) meets one bound of the size itself: the tighter one stays, compared at a
 * containing block as large as the viewport when only one of them is a percentage. */
static void meet_bound(int *px, int *pm, const int bound[2], int is_max, double basis) {
    if (bound[0] == CSS_LEN_UNSET || CSS_LEN_IS_INTRINSIC(*px)) return;
    const int unset = (*px == CSS_LEN_UNSET || *px == CSS_LEN_AUTO) && *pm == 0;
    const double have = lp_at(*px, *pm, basis), b = lp_at(bound[0], bound[1], basis);
    if (!unset && (is_max ? have <= b : have >= b)) return;
    *px = (bound[1] != 0 && bound[0] == 0) ? CSS_LEN_UNSET : bound[0];
    *pm = bound[1];
}

static void fold_size_bounds(css_style *o, const int *wi, const int *ws, const int *wo,
                             const css_sheet *sheet) {
    static const int OWNER[2] = { P_WIDTH, P_HEIGHT }, FIRST[2] = { P_WIDTH_LO, P_HEIGHT_LO };
    double vw, vh;
    sheet_viewport(sheet, &vw, &vh);
    for (int ax = 0; ax < 2; ++ax) {
        for (int hi = 0; hi < 2; ++hi) {
            const int s = FIRST[ax] + 2 * hi, w = OWNER[ax];
            if (wi[s] < 0 || wi[s] != wi[w] || ws[s] != ws[w] || wo[s] != wo[w]) continue;
            const int *b = &o->size_bound[ax][2 * hi];
            if (ax == 0)
                meet_bound(hi ? &o->max_width : &o->min_width,
                           &o->pct[hi ? CSS_PCT_MAX_WIDTH : CSS_PCT_MIN_WIDTH], b, hi, vw);
            else
                meet_bound(hi ? &o->max_height : &o->min_height,
                           &o->pct[hi ? CSS_PCT_MAX_HEIGHT : CSS_PCT_MIN_HEIGHT], b, hi, vh);
        }
    }
}

css_style css_resolve_el(const css_sheet *sheet, const css_element *el,
                         const char *inline_style, size_t inline_len) {
    return css_resolve_el_ex(sheet, el, inline_style, inline_len, NULL);
}

css_style css_resolve_el_ex(const css_sheet *sheet, const css_element *el,
                            const char *inline_style, size_t inline_len,
                            cvr_table *own_out) {
    return resolve_core(sheet, el, inline_style, inline_len, own_out, 0);
}

/* The selector engine's pseudo-element kind for a css_resolve_pseudo `which`. */
static int pseudo_of(int which) {
    switch (which) {
        case CSS_PSEUDO_BEFORE:      return PSEUDO_BEFORE;
        case CSS_PSEUDO_AFTER:       return PSEUDO_AFTER;
        case CSS_PSEUDO_PLACEHOLDER: return PSEUDO_PLACEHOLDER;
        case CSS_PSEUDO_BACKDROP:    return PSEUDO_BACKDROP;
        default:                     return -1;
    }
}

css_style css_resolve_pseudo(const css_sheet *sheet, const css_element *el, int which) {
    if (which != CSS_PSEUDO_BEFORE && which != CSS_PSEUDO_AFTER &&
        which != CSS_PSEUDO_PLACEHOLDER && which != CSS_PSEUDO_BACKDROP) {
        return resolve_core(NULL, NULL, NULL, 0, NULL, 0);   /* all-unset style */
    }
    return resolve_core(sheet, el, NULL, 0, NULL, which);
}

/* The cascade. want_pseudo 0 resolves the ELEMENT (a ::before/::after rule only
 * hands it `content`); CSS_PSEUDO_BEFORE/AFTER resolves that generated box: only
 * the rules whose subject carries it, applying all their declarations. */
static css_style resolve_core(const css_sheet *sheet, const css_element *el,
                              const char *inline_style, size_t inline_len,
                              cvr_table *own_out, int want_pseudo) {
    /* Designated initializers: robust against field insertion/reordering (every
     * "unset" sentinel is named, so a new field cannot silently default to 0). */
    static const css_style initial = {
        .color = -1, .svg_fill = -1, .svg_stroke = -1, .svg_stroke_w = -1, .text_balance = -1, .background = -1, .bg_alpha = CSS_LEN_UNSET, .text_align = CSS_ALIGN_UNSET,
        .font_scale = 0, .font_abs = 0, .line_scale = 0, .text_decoration = -1, .text_decoration_color = -1,
        .text_decoration_style = CSS_TDS_UNSET,
        .bold = -1, .italic = -1, .display = CSS_DISP_UNSET,
        .gap = -1, .justify = CSS_JUSTIFY_UNSET, .grid_cols = 0,
        .grid_col_w = { 0 },
        .grid_col_min = { 0 },
        .grid_areas = { 0 }, .grid_area_name = 0u,
        .margin_top = CSS_LEN_UNSET, .margin_right = CSS_LEN_UNSET,
        .margin_bottom = CSS_LEN_UNSET, .margin_left = CSS_LEN_UNSET,
        .pad_top = CSS_LEN_UNSET, .pad_right = CSS_LEN_UNSET,
        .pad_bottom = CSS_LEN_UNSET, .pad_left = CSS_LEN_UNSET,
        .width = CSS_LEN_UNSET, .max_width = CSS_LEN_UNSET,
        .min_width = CSS_LEN_UNSET, .height = CSS_LEN_UNSET,
        .min_height = CSS_LEN_UNSET, .max_height = CSS_LEN_UNSET,
        .font_family = CSS_FF_UNSET, .fontface = 0u, .font_list = "", .text_transform = CSS_TT_UNSET,
        .letter_spacing = CSS_LEN_UNSET, .word_spacing = CSS_LEN_UNSET,
        .shadow_dx = 0, .shadow_dy = 0, .shadow_color = -1,
        .opacity = -1, .valign = CSS_VA_UNSET, .valign_shift = CSS_LEN_UNSET,
        .text_indent = CSS_LEN_UNSET, .white_space = CSS_WS_UNSET,
        .tab_size = 0,
        .list_style = CSS_LS_UNSET,
        .direction = CSS_DIR_UNSET,
        .position = CSS_POS_UNSET,
        .inset_top = CSS_LEN_UNSET, .inset_right = CSS_LEN_UNSET,
        .inset_bottom = CSS_LEN_UNSET, .inset_left = CSS_LEN_UNSET,
        .z_index = CSS_LEN_UNSET, .box_sizing = CSS_BOXS_UNSET,
        .border_top_width = CSS_LEN_UNSET, .border_right_width = CSS_LEN_UNSET,
        .border_bottom_width = CSS_LEN_UNSET, .border_left_width = CSS_LEN_UNSET,
        .border_top_style = CSS_BST_UNSET, .border_right_style = CSS_BST_UNSET,
        .border_bottom_style = CSS_BST_UNSET, .border_left_style = CSS_BST_UNSET,
        .border_top_color = -1, .border_right_color = -1,
        .border_bottom_color = -1, .border_left_color = -1,
        .border_radius = CSS_LEN_UNSET, .border_radius_tr = CSS_LEN_UNSET,
        .border_radius_br = CSS_LEN_UNSET, .border_radius_bl = CSS_LEN_UNSET,
        .shadow2_dx = 0, .shadow2_dy = 0, .shadow2_blur = 0, .shadow2_spread = 0,
        .box_shadow_color = -1, .box_shadow_inset = -1,
        .outline_width = CSS_LEN_UNSET, .outline_style = CSS_BST_UNSET,
        .outline_color = -1, .outline_offset = CSS_LEN_UNSET,
        .flex_grow = -1, .flex_shrink = -1, .flex_basis = CSS_LEN_UNSET,
        .order = CSS_LEN_UNSET,
        .align_items = CSS_AK_UNSET, .align_self = CSS_AK_UNSET,
        .align_content = CSS_AK_UNSET, .justify_items = CSS_AK_UNSET,
        .justify_self = CSS_AK_UNSET,
        .flex_direction = CSS_FD_UNSET, .flex_wrap = CSS_FW_UNSET,
        .grid_rows = 0, .row_gap = -1, .grid_auto_flow = CSS_GF_UNSET,
        .grid_col_start = 0, .grid_col_end = 0, .grid_row_start = 0, .grid_row_end = 0,
        .float_side = CSS_FLOAT_UNSET, .clear = CSS_CLEAR_UNSET,
        .visibility = CSS_VIS_UNSET,
        .overflow_x = CSS_OF_UNSET, .overflow_y = CSS_OF_UNSET,
        .cursor = CSS_CUR_UNSET,
        .text_overflow = CSS_TO_UNSET, .word_break = CSS_WB_UNSET,
        .border_collapse = CSS_BCOL_UNSET, .border_spacing = CSS_LEN_UNSET,
        .empty_cells = CSS_EC_UNSET, .caption_side = CSS_CS_UNSET,
        .table_layout = CSS_TL_UNSET,
        .font_variant = CSS_FV_UNSET,
        .hyphens = CSS_HY_UNSET, .user_select = CSS_US_UNSET,
        .caret_color = -1,
        .appearance = CSS_AP_UNSET, .pointer_events = CSS_PE_UNSET,
        .bg_repeat = CSS_BGR_UNSET, .bg_size = CSS_BGS_UNSET,
        .bg_size_w = CSS_LEN_UNSET, .bg_size_h = CSS_LEN_UNSET,
        .bg_clip = CSS_BGC_UNSET, .bg_origin = CSS_BGO_UNSET,
        .bg_attachment = CSS_BGA_UNSET,
        .isolation = CSS_ISO_UNSET, .contain = 0,
        .content_visibility = CSS_CV_UNSET,
        .image_rendering = CSS_IR_UNSET,
        .color_scheme = CSS_CSH_UNSET, .accent_color = -1,
        .print_color_adjust = CSS_PCA_UNSET,
        .forced_color_adjust = CSS_FCA_UNSET,
        .mix_blend_mode = CSS_MB_UNSET, .object_fit = CSS_OFI_UNSET,
        .list_style_pos = CSS_LP_UNSET,
        .font_kerning = CSS_FK_UNSET, .text_rendering = CSS_TR_UNSET,
        .font_stretch = CSS_FS_UNSET,
        .resize = CSS_RS_UNSET, .scroll_behavior = CSS_SB_UNSET,
        .touch_action = CSS_TA_UNSET, .overscroll_behavior = CSS_OS_UNSET,
        .backface_visibility = CSS_BF_UNSET,
        .text_decoration_thickness = -1, .text_underline_offset = CSS_LEN_UNSET,
        .scroll_margin_top = CSS_LEN_UNSET, .scroll_margin_bottom = CSS_LEN_UNSET,
        .scroll_pad_top = CSS_LEN_UNSET, .scroll_pad_bottom = CSS_LEN_UNSET,
        .aspect_num = 0, .aspect_den = 0,
        .bg_grad_n = 0, .bg_grad_angle = 180, .bg_grad_radial = 0,
        .bg_rad_size = 0, .bg_rad_cx = 500, .bg_rad_cy = 500,
        .bg_rad_rx = CG_LEN_UNSET, .bg_rad_ry = CG_LEN_UNSET,
        .bg_grad_c = { -1, -1, -1, -1, -1, -1, -1, -1 },
        .bg_grad_pos = { -1, -1, -1, -1, -1, -1, -1, -1 },
        .transform_tx = CSS_LEN_UNSET, .transform_ty = CSS_LEN_UNSET,
        .transform_sx = CSS_LEN_UNSET, .transform_sy = CSS_LEN_UNSET,
        .transform_rotate = CSS_LEN_UNSET,
        .indiv_tx = CSS_LEN_UNSET, .indiv_ty = CSS_LEN_UNSET,
        .indiv_sx = CSS_LEN_UNSET, .indiv_sy = CSS_LEN_UNSET, .indiv_rotate = CSS_LEN_UNSET,
        .transform_skx = CSS_LEN_UNSET, .transform_sky = CSS_LEN_UNSET,
        .transform_ox = CSS_LEN_UNSET, .transform_oy = CSS_LEN_UNSET,
        .filter_blur = 0, .filter_grayscale = 0, .backdrop_blur = 0,
        .filter_drop_dx = 0, .filter_drop_dy = 0, .filter_drop_blur = 0,
        .filter_drop_color = -1,
        .text_fill_color = -1,
        .bg_pos_x = CSS_LEN_UNSET, .bg_pos_y = CSS_LEN_UNSET,
        .clip_top = CSS_LEN_UNSET, .clip_right = CSS_LEN_UNSET,
        .clip_bottom = CSS_LEN_UNSET, .clip_left = CSS_LEN_UNSET,
        /* Multi-column: 0 is `auto` for both count and width, which is the CSS
         * initial value and means "not a multi-column container". */
        .line_clamp = 0,
        .column_count = 0, .column_width = 0,
        .column_fill = CSS_CF_UNSET, .column_span = CSS_CSP_UNSET,
        .column_rule_width = CSS_LEN_UNSET, .column_rule_style = CSS_BST_UNSET,
        .column_rule_color = -1,
        .pct = { 0 },
        .size_bound = { { CSS_LEN_UNSET, 0, CSS_LEN_UNSET, 0 }, { CSS_LEN_UNSET, 0, CSS_LEN_UNSET, 0 } },
        .mask_geo = { CSS_BGR_UNSET, CSS_BGS_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0,
                      CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0 },
        .bg2_geo = { CSS_BGR_UNSET, CSS_BGS_UNSET, CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0,
                     CSS_LEN_UNSET, CSS_LEN_UNSET, 0, 0 },
    };
    css_style out = initial;
    /* wem holds two coefficients per slot: [slot] the winner's em, [P_NSLOTS + slot] its lh. */
    int wi[P_NSLOTS], ws[P_NSLOTS], wo[P_NSLOTS], wem[2 * P_NSLOTS], wv[P_NSLOTS];
    for (int k = 0; k < P_NSLOTS; ++k) {
        wi[k] = -1; ws[k] = -1; wo[k] = -1; wem[k] = 0; wem[P_NSLOTS + k] = 0; wv[k] = 0;
    }

    /* Pass 1: match once, remembering the rules. OOM degrades to the page-global
     * meaning of var() (never a partial cascade). */
    css_match *mt = NULL;
    size_t nm = 0, mcap = 0;
    int m_oom = 0;
    const int shadow = csel_in_shadow(el);
    if (sheet != NULL && el != NULL) {
        /* Only the selectors the rule index says CAN match, in document order; a
         * missing, stale or OOM index scans them all (same answer, slower). */
        uint32_t *cand = NULL;
        size_t ccap = 0, ncand = (size_t)-1;
        if (sheet->idx.valid && sheet->idx.nsels == sheet->nsels)
            ncand = cix_candidates(&sheet->idx, el, &cand, &ccap);
        const int scan_all = (ncand == (size_t)-1);
        const size_t nloop = scan_all ? sheet->nsels : ncand;
        for (size_t ci = 0; ci < nloop; ++ci) {
            const size_t si = scan_all ? ci : (size_t)cand[ci];
            if (si >= sheet->nsels) continue;
            const css_sel *sel = sheet->sels[si];
            int pseudo_kind = -1;
            if (shadow && !sel->pierces) continue;
            if (scan_all && csel_anc_reject(sel, el)) continue;   /* the index already did it */
            if (!csel_matches(sel, el, NULL, 1, &pseudo_kind)) continue;
            if (sel->cq != 0 && !cq_holds(sheet, sel->cq, el->containers)) continue;
            if (want_pseudo != 0) {
                if (pseudo_kind != pseudo_of(want_pseudo)) continue;
                pseudo_kind = -1;   /* the generated box takes every declaration */
            } else if (pseudo_kind == PSEUDO_PLACEHOLDER || pseudo_kind == PSEUDO_BACKDROP) {
                continue;   /* styles the placeholder text, never the control */
            }
            if (nm == mcap) {
                size_t nc = mcap ? mcap * 2 : 32;
                css_match *g = (css_match *)realloc(mt, nc * sizeof *g);
                if (g == NULL) { m_oom = 1; break; }
                mt = g;
                mcap = nc;
            }
            mt[nm].sel = sel;
            mt[nm].pseudo = pseudo_kind;
            ++nm;
        }
        free(cand);
    }

    /* Pass 2: the element's own custom properties (spec/css_vars.md, "Alcance por
     * elemento"), inline ones last so they win. */
    cvr_table local = { 0 };
    cvr_table *own = (own_out != NULL) ? own_out : &local;
    const cvr_scope inh_scope = { NULL, sheet != NULL ? &sheet->vars : NULL,
                                  (el != NULL) ? el->vars : NULL,
                                  sheet != NULL ? &sheet->initial : NULL };
    if (!m_oom) element_custom_props(sheet, mt, nm, &inh_scope, own);
    if (want_pseudo != 0) inline_style = NULL;   /* an attribute styles the element */
    char *inl_clean = NULL;
    if (inline_style != NULL) {
        if (inline_len == 0) inline_len = strlen(inline_style);
        if (memchr(inline_style, '*', inline_len) != NULL) {   /* may hold a comment */
            size_t cl = 0;
            inl_clean = strip_comments(inline_style, inline_len, &cl);
            if (inl_clean != NULL) { inline_style = inl_clean; inline_len = cl; }
        }
        cvr_collect_decls(own, inline_style, 0, inline_len);
    }
    const cvr_chain *inherited = (el != NULL) ? el->vars : NULL;
    int per_element = !m_oom && (cvr_count(own) > 0 || inherited != NULL);
    const cvr_scope es = { own, sheet != NULL ? &sheet->vars : NULL, inherited,
                           sheet != NULL ? &sheet->initial : NULL };

    /* Pass 3: the declarations. A var() source marker is re-resolved against the
     * element's scope when it has one, replacing the page-global declarations it
     * spans; otherwise the marker is skipped and they apply as always.
     *
     * Run at most twice. A CSS-wide keyword that won a slot after a loser had
     * already written it (wv == CSS_WIDE_RESET) re-runs the pass from the initial
     * style with exactly those slots pre-claimed at the keyword's precedence: the
     * loser then cannot write, and the keyword (equal precedence, `ord >=`) wins
     * again without writing. Every other slot replays identically. */
    /* The inline declarations get the unit rewrite their sheet got. Done ONCE,
     * before the (possibly repeated) pass below, which reads it on every run. */
    char *inl_rw = NULL;
    if (inline_style != NULL && sheet != NULL &&
        (sheet->rw_rem_px > 0.0 || sheet->rw_vw_px > 0.0)) {
        const len_rebase_ctx ic = { sheet->rw_rem_px, sheet->rw_vw_px,
                                    sheet->rw_vh_px, 1 };
        size_t il = (inline_len != 0) ? inline_len : strlen(inline_style), ol = 0;
        inl_rw = len_rebase(inline_style, il, &ic, &ol);
        if (inl_rw != NULL) { inline_style = inl_rw; inline_len = ol; }
    }
    /* Container query units in the style attribute, against this element's container. */
    char *inl_cq = NULL;
    if (inline_style != NULL) {
        size_t il = (inline_len != 0) ? inline_len : strlen(inline_style);
        char *t = (char *)malloc(il + 1);
        if (t != NULL) {
            memcpy(t, inline_style, il);
            t[il] = '\0';
            if (cl_has_cq_units(t)) {
                double w, h;
                cq_container_box(el, &w, &h);
                double fw, fh;
                sheet_viewport(sheet, &fw, &fh);
                size_t cap = il * 4 + 64;
                inl_cq = (cap > il) ? (char *)malloc(cap) : NULL;
                size_t ol = (inl_cq != NULL) ? cl_cq_rewrite(t, w, h, fw, fh, inl_cq, cap) : (size_t)-1;
                if (ol != (size_t)-1) { inline_style = inl_cq; inline_len = ol; }
            }
            free(t);
        }
    }
    for (int cpass = 0; cpass < 2; ++cpass) {
    if (cpass == 1) {
        int need = 0;
        for (int k = 0; k < P_NSLOTS; ++k) if (wv[k] == CSS_WIDE_RESET) { need = 1; break; }
        if (!need) break;
        out = initial;
        for (int k = 0; k < P_NSLOTS; ++k) {
            if (wv[k] != CSS_WIDE_RESET) { wi[k] = -1; ws[k] = -1; wo[k] = -1; }
            wem[k] = 0;
            wem[P_NSLOTS + k] = 0;
            wv[k] = 0;
        }
    }
    if (m_oom && sheet != NULL && el != NULL) {
        for (size_t si = 0; si < sheet->nsels; ++si) {
            const css_sel *sel = sheet->sels[si];
            int pseudo_kind = -1;
            if (shadow && !sel->pierces) continue;
            if (csel_anc_reject(sel, el)) continue;   /* an ancestor it needs is absent */
            if (!csel_matches(sel, el, NULL, 1, &pseudo_kind)) continue;
            if (want_pseudo != 0) {
                if (pseudo_kind != pseudo_of(want_pseudo)) continue;
                pseudo_kind = -1;
            } else if (pseudo_kind == PSEUDO_PLACEHOLDER || pseudo_kind == PSEUDO_BACKDROP) {
                continue;
            }
            apply_rule(&out, wi, ws, wo, wem, wv, sheet, sel, pseudo_kind, NULL, el);
        }
    }
    for (size_t k = 0; k < nm && !m_oom; ++k)
        apply_rule(&out, wi, ws, wo, wem, wv, sheet, mt[k].sel, mt[k].pseudo,
                   per_element ? &es : NULL, el);

    if (inline_style != NULL) {
        css_decl tmp[CSS_INLINE_DECLS] = { { 0 } };  /* V-002, as above */
        char inline_bg_urls[CSS_INLINE_BG_URLS][CSS_URL_MAX];
        size_t n_inline_bg_urls = 0;
        char inline_content_urls[CSS_INLINE_BG_URLS][CSS_URL_MAX];
        size_t n_inline_content_urls = 0;
        size_t dn = interpret_decls(inline_style, inline_len, tmp, CSS_INLINE_DECLS, &es, NULL,
                                    inline_bg_urls, &n_inline_bg_urls, CSS_INLINE_BG_URLS,
                                    inline_content_urls, &n_inline_content_urls, CSS_INLINE_BG_URLS,
                                    NULL);
        for (size_t d = 0; d < dn; ++d)
            apply_decl(&out, wi, ws, wo, wem, wv, &tmp[d], CAR_INLINE_SPEC, -1, INT_MAX,
                       inline_bg_urls, inline_content_urls, -1, el, sheet);
    }
    }
    free(inl_clean);
    free(inl_rw);
    free(inl_cq);
    free(mt);
    cvr_free(&local);

    /* CSS Overflow 4: `display:-webkit-box` + `-webkit-box-orient:vertical` +
     * `-webkit-line-clamp` is laid out as a block container (flow-root), so its
     * inline children share lines instead of each becoming a flex item. */
    if (out.display_legacy_box && out.display == CSS_DISP_FLEX && out.line_clamp > 0 &&
        (out.flex_direction == CSS_FD_COLUMN || out.flex_direction == CSS_FD_COLUMN_REVERSE))
        out.display = CSS_DISP_BLOCK;

    fold_font_relative(&out, wi, ws, wo, wem, wv, el,
                       sheet != NULL ? sheet->bg_urls : NULL,
                       sheet != NULL ? sheet->content_urls : NULL,
                       sheet);

    fold_size_bounds(&out, wi, ws, wo, sheet);
    fold_individual_transforms(&out);
    return out;
}

css_style css_resolve(const css_sheet *sheet, const char *tag, const char *id,
                      const char *const *classes, size_t nclasses,
                      const char *inline_style, size_t inline_len) {
    /* No ancestor context: a parentless element. A complex (multi-compound) selector
     * therefore cannot match through its combinator (complex_matches needs parents).
     * No attributes are supplied, so [attr] selectors do not match via this entry
     * point (callers that need them build a css_element with attrs). */
    /* Designated and zero-based: a field added to css_element must not silently
     * shift the meaning of the ones after it (V-002 applied to view structs).
     * child_count -1 = unknown, so :empty keeps failing closed; font_size 0 =
     * unknown, so font-relative lengths keep the CSS initial context. */
    css_element el = {
        .tag = tag, .id = id, .classes = classes, .nclasses = nclasses,
        .attrs = NULL, .nattrs = 0, .parent = NULL,
        .nth = 0, .nsib = 0, .prev = NULL,
        .nth_of_type = 0, .nsib_of_type = 0,
        .child_count = -1, .dom_node = NULL, .state = 0, .font_size = 0.0,
    };
    return css_resolve_el(sheet, &el, inline_style, inline_len);
}

css_style css_style_of_decls(const css_decl *d, int n, const char (*urls)[CSS_URL_MAX], const char (*txt)[CSS_URL_MAX]) {
    css_style o = css_resolve(NULL, NULL, NULL, NULL, 0, NULL, 0);
    int wi[P_NSLOTS], ws[P_NSLOTS], wo[P_NSLOTS], wem[2 * P_NSLOTS], wv[P_NSLOTS];
    memset(wem, 0, sizeof wem);
    for (int k = 0; k < P_NSLOTS; ++k) { wi[k] = -1; ws[k] = -1; wo[k] = -1; wv[k] = 0; }
    for (int i = 0; i < n; ++i)
        if (d[i].prop >= 0 && d[i].prop < P_NSLOTS) apply_decl(&o, wi, ws, wo, wem, wv, &d[i], 0, 0, i, urls, txt, -1, NULL, NULL);
    fold_individual_transforms(&o);
    return o;
}

size_t css_font_face_count(const css_sheet *sheet) {
    return (sheet != NULL) ? sheet->nfont_faces : 0;
}

int css_font_face_at(const css_sheet *sheet, size_t i,
                     char *family, size_t fam_cap,
                     char *src_url, size_t url_cap) {
    if (sheet == NULL || i >= sheet->nfont_faces
        || family == NULL || src_url == NULL) return -1;
    snprintf(family, fam_cap, "%s", sheet->font_faces[i].family);
    snprintf(src_url, url_cap, "%s", sheet->font_faces[i].src_url);
    return 0;
}

css_style css_parse_inline(const char *style, size_t len) {
    return css_resolve(NULL, NULL, NULL, NULL, 0, style, len);
}

int css_sheet_uses_containers(const css_sheet *sheet) {
    if (sheet == NULL) return 0;
    if (sheet->ncq > 0) return 1;
    for (size_t i = 0; i < sheet->ndecls; ++i)   /* container query units need them too */
        if (sheet->decls[i].prop == P_META_CQSRC) return 1;
    return 0;
}

int css_sheet_uses_counters(const css_sheet *sheet) {
    if (sheet == NULL) return 0;
    for (size_t i = 0; i < sheet->ndecls; ++i)
        if (sheet->decls[i].prop == P_CNT_RESET || sheet->decls[i].prop == P_CNT_INC ||
            sheet->decls[i].prop == P_CNT_SET ||
            (sheet->decls[i].prop == P_CONTENT && sheet->decls[i].ival >= 0 &&
             cnt_is_marker(sheet->content_urls[sheet->decls[i].ival]))) return 1;
    return 0;
}

int css_sheet_state_hit(const css_sheet *sheet, unsigned bits, const css_element *el) {
    for (size_t i = 0; sheet != NULL && i < sheet->nsels; ++i)
        if (csel_state_hit(sheet->sels[i], bits, el)) return 1;
    return 0;
}

int css_custom_value(const css_sheet *sheet, const cvr_chain *vars, const char *name, char *out, size_t cap) {
    if (name == NULL || out == NULL || cap == 0) return 0;
    out[0] = '\0';
    const cvr_scope sc = { NULL, sheet != NULL ? &sheet->vars : NULL, vars, sheet != NULL ? &sheet->initial : NULL };
    const char *v = cvr_lookup(&sc, name, strlen(name));
    if (v == NULL || !cvr_resolve(v, out, cap, &sc)) { out[0] = '\0'; return 0; }
    return 1;
}
