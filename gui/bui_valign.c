/* Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md).
 *
 * The worker says how far the inline elements around a text shift it (PV_RAISE) or which edge of
 * the line box it hangs from; here, where the fonts are, the line grows to hold it. A line with
 * nothing shifted is laid out exactly as if this unit did not exist. */
#include "bui_shared.h"
#include "css_length.h"

/* A shifted fragment never sets the line's own ascent/descent/leading: its line-height box counts
 * where it ends up, and a hanging one only by its height (10.8, step 3). */
void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap,
                      double size, const rc_ext *x) {
    double lead = (s->line_scale > 0) ? bx_line_height_px(s->line_scale, size)
                                      : fe->ascent + fe->descent + 2.0 * half_gap;
    double half = (lead - fe->ascent - fe->descent) / 2.0;
    double up = fe->ascent + half, dn = fe->descent + half;
    if (x->valign_edge != 0) {
        if (f != NULL) { f->va_up = up; f->va_dn = dn; }
        if (up + dn > s->line_edge_h) s->line_edge_h = up + dn;
        return;
    }
    int first = (s->line_up == 0.0 && s->line_dn == 0.0);
    if (first || up - x->valign_dy > s->line_up) s->line_up = up - x->valign_dy;
    if (first || dn + x->valign_dy > s->line_dn) s->line_dn = dn + x->valign_dy;
}

/* Grows the line box (height, baseline offset from its top) over the shifted fragments. */
void valign_extend_line(const rc_state *s, double *h, double *baseline_off) {
    double above = *baseline_off, below = *h - *baseline_off;
    if (s->line_up + s->line_dn > 0.0) {
        if (s->line_up > above) above = s->line_up;
        if (s->line_dn > below) below = s->line_dn;
    }
    if (s->line_edge_h > above + below) {
        if (above + below <= 0.0) above = s->line_edge_h * 0.8;
        below = s->line_edge_h - above;
    }
    *h = above + below;
    *baseline_off = above;
}

/* The line box is final: the fragments that hang from its edges get their shift, and the ones
 * inside a raised atom rise with it. */
void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off) {
    if (s->line_edge_h > 0.0)
        for (size_t i = s->line_first; i < L->nfrag; ++i) {
            rc_frag *f = &L->frags[i];
            if (f->valign_edge == 1) f->valign_dy = f->va_up - baseline_off;
            else if (f->valign_edge == 2) f->valign_dy = h - baseline_off - f->va_dn;
        }
    for (int bi = 0; bi < s->n_ibx; ++bi) {
        const rc_ibox *ib = &s->ibx[bi];
        if (ib->raise == 0.0) continue;
        size_t end = (ib->frag1 != (size_t)-1 && ib->frag1 < L->nfrag) ? ib->frag1 : L->nfrag;
        for (size_t i = ib->frag0; i < end; ++i) L->frags[i].valign_dy -= ib->raise;
    }
}

/* Half the x-height `middle` centres on. A line whose text is all shifted has no ascent of its own:
 * the initial font's stands for the parent's. */
double valign_half_ex(const rc_state *s) {
    return s->line_asc > 0.0 ? s->line_asc * 0.27 : CL_INITIAL_FONT_SIZE * 0.26;
}

/* An atom with text stands with its first baseline on the line's unless vertical-align says
 * otherwise. up/down are its border box around that baseline, and come back moved. */
void valign_raise_atom(const rc_state *s, rc_ibox *ib) {
    double tall = ib->up + ib->down, up = ib->up;
    if (!(tall > 0.0)) return;
    if (PV_VALIGN_IS_LEN(ib->valign)) up += (double)PV_VALIGN_PX(ib->valign);
    else if (ib->valign == CSS_VA_MIDDLE) up = tall / 2.0 + valign_half_ex(s);
    else if (ib->valign == CSS_VA_TOP && s->line_asc > 0.0) up = s->line_asc;
    else if (ib->valign == CSS_VA_BOTTOM && s->line_asc > 0.0) up = tall - s->line_desc;
    ib->raise = up - ib->up;
    ib->up = up;
    ib->down = tall - up;
}

/* How far the atoms an inline-level box sits in (and itself) are raised. */
double valign_ibox_raise(const rc_state *s, const rc_ibox *ib) {
    double r = ib->raise;
    int o = ib->parent;
    for (int guard = 0; o > 0 && o <= RC_IBOX_MAX && guard < RC_IBOX_MAX; ++guard) {
        r += s->ibx[o - 1].raise;
        o = s->ibx[o - 1].parent;
    }
    return r;
}

/* position:relative of an inline-level box and of the ones it sits in (CSS 2.1 9.4.3): the rect is
 * painted off its place, which the line keeps. */
void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y) {
    for (int guard = 0; ib != NULL && guard < RC_IBOX_MAX; ++guard) {
        const pv_box_def *d = ib->def;
        if (d != NULL && d->position == BT_POS_RELATIVE) {
            *x += bx_rel_shift(d->inset_left, 0, d->inset_right, 0, 0.0);
            *y += bx_rel_shift(d->inset_top, 0, d->inset_bottom, 0, 0.0);
        }
        ib = (ib->parent > 0 && ib->parent <= RC_IBOX_MAX) ? &s->ibx[ib->parent - 1] : NULL;
    }
}

/* The same for the line's text, once every width was measured where the text was laid out. */
void valign_offset_line(rc_layout *L, const rc_state *s) {
    for (size_t i = s->line_first; i < L->nfrag; ++i) {
        rc_frag *f = &L->frags[i];
        f->x += f->rel_dx;
        f->valign_dy += f->rel_dy;
    }
}

/* An atom directly inside another one (an icon in a button) is a line of THAT box: it sets the
 * outer baseline (CSS 2.1 10.8.1) and not the line's. Returns 1 when it has such a parent. */
int valign_feed_parent(rc_state *s, const rc_ibox *ib) {
    if (ib->parent <= 0 || ib->parent > s->n_ibx) return 0;
    rc_ibox *out = &s->ibx[ib->parent - 1];
    if (out->def == NULL || out->def->display != CSS_DISP_INLINE_BLOCK) return 0;
    out->holds_atom = 1;
    if (ib->up > out->max_asc) out->max_asc = ib->up;
    if (ib->down > out->max_desc) out->max_desc = ib->down;
    return 1;
}

/* True while the text being flowed belongs to an open inline-block. */
int valign_in_atom(const rc_state *s) {
    int o = s->ibx_open;
    for (int guard = 0; o > 0 && o <= RC_IBOX_MAX && guard < RC_IBOX_MAX; ++guard) {
        const rc_ibox *ib = &s->ibx[o - 1];
        if (ib->def != NULL && ib->def->display == CSS_DISP_INLINE_BLOCK) return 1;
        o = ib->parent;
    }
    return 0;
}
