/*
 * bui_text — text primitives of the content layout: fonts, shaped slices, fragments,
 * the open line, float exclusions and inline-level boxes.
 */

#define _GNU_SOURCE

#include "bui_shared.h"


/* Bottom of the lowest live float exclusion, or 0.0 when there is none. */
double rc_float_bottom(const rc_state *s) {
    double b = 0.0;
    for (int i = s->float_base; i < s->nfloats; ++i) if (s->floats[i].bottom > b) b = s->floats[i].bottom;
    return b;
}

/* Ends the float context: drops every exclusion and moves cur_top below the tallest
 * one. This is what puts a `clear:both` footer under the columns, and what keeps the
 * page tall enough when a float outlives the text beside it. */
void rc_float_clear(rc_state *s) {
    if (s->nfloats <= s->float_base) return;
    double b = rc_float_bottom(s);
    if (b > s->cur_top) s->cur_top = b;
    s->nfloats = s->float_base;
    s->float_l = 0.0;
    s->float_r = 0.0;
    s->float_line_avail = 0.0;
}

int rc_float_clear_side(rc_state *s, int clear, double margin) {
    double bottom = 0.0;
    int keep = s->float_base;
    /* A band of several floats is no exclusion: the flow already stands at its bottom. */
    if (clear != 0 && s->band_end > 0.0 && s->cur_top + s->prev_bottom == s->band_end) {
        double natural = s->band_flow + margin;
        s->cur_top = (natural > s->band_end ? natural : s->band_end) - margin;
        s->band_end = 0.0;
        return 1;
    }
    for (int i = s->float_base; i < s->nfloats; ++i) {
        int right = s->floats[i].side == 1;
        if (clear == CSS_CLEAR_BOTH || clear == (right ? CSS_CLEAR_RIGHT : CSS_CLEAR_LEFT)) {
            if (s->floats[i].bottom > bottom) bottom = s->floats[i].bottom;
        } else {
            s->floats[keep++] = s->floats[i];
        }
    }
    s->nfloats = keep;
    if (bottom <= s->cur_top + margin) return 0;
    s->cur_top = bottom - margin;
    return 1;
}

/* The empty elements before run b (rd_block.clear_before) cleared the floats above it: the boxes b is
 * not in end first, down to stop_at (-1: any). */
void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b,
                     int stop_at) {
    if (b->clear_before == 0) return;
    flush_line(L, s, th);
    while (s->box_depth > 0 && s->box_stack[s->box_depth - 1].block_id != stop_at &&
           (b->block_id < 0 || !box_path_has(doc, b->block_id, s->box_stack[s->box_depth - 1].block_id)))
        close_top_box(L, s, th);
    (void)rc_float_clear_side(s, b->clear_before, s->prev_bottom);
}

/* What the live floats take from the sides of [ctx_left, ctx_left + avail) over [y, y + h). */
void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail,
                   double *l, double *r) {
    fx_float_rect here[RC_FLOAT_MAX];
    size_t n = 0;
    for (int i = s->float_base; i < s->nfloats; ++i) {
        here[n] = s->floats[i];
        here[n++].edge -= ctx_left;
    }
    *l = *r = 0.0;
    if (fx_float_insets(here, n, y, h, avail, l, r) != FX_OK) *l = *r = 0.0;
}

/* The nearest bottom of a live float below y, or y when there is none. */
double rc_float_next(const rc_state *s, double y) {
    double next = y;
    for (int i = s->float_base; i < s->nfloats; ++i) {
        double b = s->floats[i].bottom;
        if (b > y && (next == y || b < next)) next = b;
    }
    return next;
}

/* Recomputes the open line's float insets for its own cur_top, discarding exclusions
 * the flow has already passed. Called once per line by open_line, so a paragraph
 * narrows beside a float and widens again below it. */
static void rc_float_refresh(rc_state *s, double line_h) {
    if (s->nfloats <= s->float_base) { s->float_l = 0.0; s->float_r = 0.0; s->float_line_avail = 0.0; return; }
    /* Leaving the context that registered the float ends the exclusion; ENTERING
     * a box nested inside it does not. A float shortens the line boxes of every
     * descendant in the same block formatting context (CSS 2.1 9.5), and
     * requiring the exact same depth meant the very next paragraph -- which
     * opens the article's own wrapper box -- dropped the exclusion and stacked
     * under the float instead of wrapping beside it. */
    int keep = s->float_base;
    for (int i = keep; i < s->nfloats; ++i)
        if (s->floats[i].bottom > s->cur_top) s->floats[keep++] = s->floats[i];
    s->nfloats = keep;
    double ctx_left, avail, l, r;
    rc_box_context(s, s->float_avail, &ctx_left, &avail);
    rc_float_band(s, s->cur_top, line_h, ctx_left, avail, &l, &r);
    s->float_l = l;
    s->float_r = r;
    s->float_line_avail = avail - l - r;
}

/* CSS 2.1 9.5: "if there is not enough horizontal room for the line box beside
 * the float, it is shifted downward until either it fits or there are no more
 * floats present". Without this a line beside a float that spans the whole
 * context still painted -- clamped to a sliver by line_limit -- ON TOP of the
 * float, which is how a full-width figure ended up with the next paragraph
 * written across its caption.
 *
 * Bounded by the number of live floats: each step drops past at least one of
 * them, so the loop cannot spin. */
static void rc_float_fit_line(rc_state *s, double line_h) {
    for (int guard = 0; guard <= RC_FLOAT_MAX; ++guard) {
        rc_float_refresh(s, line_h);
        if (s->nfloats <= s->float_base) return;
        if (s->float_line_avail >= (s->probe_w > 0.0 ? s->probe_w : RC_FLOAT_FIT_MIN)) return;
        /* Drop to the bottom of the nearest float still in the way. */
        double next = rc_float_next(s, s->cur_top);
        if (next <= s->cur_top) return;   /* nothing left to clear past */
        s->cur_top = next;
    }
}

/* The right edge available to the open line: the block's content width minus what a
 * float steals from the right at this line's y. Never below FX_FLOAT_MIN_LINE, so a
 * float wider than its container still leaves a line to wrap into. */
#define LINE_FIT_SLACK 0.01
double line_limit(const rc_state *s, double content_w) {
    double lim = content_w - s->float_r;
    /* text-wrap: balance narrows where lines BREAK, never the line box they are
     * aligned in (balanced_wrap_width). */
    if (s->wrap_cap > 0.0 && s->wrap_cap < lim) lim = s->wrap_cap;
    /* A box as wide as its text lost and got back its padding: what fits exactly must still fit. */
    lim += LINE_FIT_SLACK;
    return (lim < FX_FLOAT_MIN_LINE) ? FX_FLOAT_MIN_LINE : lim;
}

void rc_free(rc_layout *L) {
    free(L->frags);
    free(L->rows);
    free(L->boxes);
    free(L->grow_conts);
    free(L->grow_items);
    free(L->mixed);
    L->mixed = NULL;
    L->nmixed = 0;
    L->grow_conts = NULL; L->grow_items = NULL;
    L->ngrow_cont = L->capgrow_cont = L->ngrow_item = L->capgrow_item = 0;
    /* Free every owned text buffer (2026-07-10: tab-expanded <pre> slices). */
    for (size_t i = 0; i < L->n_text_bufs; ++i) free(L->text_bufs[i]);
    free(L->text_bufs);
    if (L->oof_sub != NULL) {
        for (size_t i = 0; i < L->noof_sub; ++i) {
            if (L->oof_sub[i].L == NULL) continue;
            rc_free(L->oof_sub[i].L);
            free(L->oof_sub[i].L);
        }
        free(L->oof_sub);
    }
    L->frags = NULL; L->rows = NULL; L->boxes = NULL; L->text_bufs = NULL;
    L->oof_sub = NULL; L->noof_sub = 0;
    L->nfrag = L->nrow = L->nbox = L->n_text_bufs = 0;
}

rc_box *rc_add_box(rc_layout *L) {
    if (L->nbox == L->capbox) {
        size_t nc = L->capbox ? L->capbox * 2 : 8;
        rc_box *g = (rc_box *)realloc(L->boxes, nc * sizeof *g);
        if (g == NULL) return NULL;
        L->boxes = g; L->capbox = nc;
    }
    rc_box *b = &L->boxes[L->nbox++];
    memset(b, 0, sizeof *b);
    b->block_id = -1;  /* stamped by open_box; -1 = no associated pv_box_def */
    b->col_justify = 0;
    return b;
}

rc_frag *rc_add_frag(rc_layout *L) {
    if (L->nfrag == L->capfrag) {
        size_t nc = L->capfrag ? L->capfrag * 2 : 64;
        rc_frag *g = (rc_frag *)realloc(L->frags, nc * sizeof *g);
        if (g == NULL) return NULL;
        L->frags = g; L->capfrag = nc;
    }
    rc_frag *f = &L->frags[L->nfrag++];
    /* Zero by construction (V-002): realloc hands back uninitialised bytes, so
     * any field a caller forgets is garbage the painter would act on. The named
     * assignments below stay as documentation of what each input means. */
    memset(f, 0, sizeof *f);
    return f;
}

rc_row *rc_add_row(rc_layout *L) {
    if (L->nrow == L->caprow) {
        size_t nc = L->caprow ? L->caprow * 2 : 32;
        rc_row *g = (rc_row *)realloc(L->rows, nc * sizeof *g);
        if (g == NULL) return NULL;
        L->rows = g; L->caprow = nc;
    }
    /* Every field: a producer that skips one (atom_row) left heap garbage deciding where the line was
     * aligned, so the same page laid out differently from one load to the next. */
    rc_row *r = &L->rows[L->nrow++];
    memset(r, 0, sizeof *r);
    return r;
}

/* Maps an author font-family bucket (css_font_family) to a Cairo toy-font family.
 * The engine matches no exact families, only the generic groups. */
static const char *family_face(int family) {
    switch (family) {
        case CSS_FF_SERIF:   return "serif";
        case CSS_FF_MONO:    return "monospace";
        case CSS_FF_CURSIVE: return "cursive";
        case CSS_FF_FANTASY: return "fantasy";
        default:             return "sans-serif";  /* CSS_FF_SANS / unset */
    }
}

/* The font last selected by content_font. measure_slice/draw_slice shape with this
 * descriptor via HarfBuzz (text_shape); the painter always selects the font before
 * measuring/drawing a slice, so this single-threaded shadow is always current. The
 * toy face is still selected so the fallback path and direct cairo_show_text users
 * (chrome labels) keep working. */
static tsh_font g_cur_font;
static double    g_cur_px;

/* Selects the slice font: the toy face (for the fallback path and chrome) plus
 * the HarfBuzz descriptor the shapers measure/draw with. wfh names a registered
 * @font-face (spec/webfont.md b3b), 0 = local bucket stack. Author call sites
 * pass their frag/block hash; every chrome call site passes 0. */
void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family,
                            unsigned wfh, int local) {
    cairo_select_font_face(cr, family_face(family),
                           italic ? CAIRO_FONT_SLANT_ITALIC : CAIRO_FONT_SLANT_NORMAL,
                           bold ? CAIRO_FONT_WEIGHT_BOLD : CAIRO_FONT_WEIGHT_NORMAL);
    g_cur_font.family = family;
    g_cur_font.bold = bold;
    g_cur_font.italic = italic;
    g_cur_font.wfh = wfh;
    g_cur_font.local = local;
    /* Metrics come from the face that is DRAWN (a named local family or a
     * webfont), not the generic toy stand-in: line-height:normal of Arial is
     * Liberation Sans' ascent+descent, not Noto's (CSS 2.1 10.8.1). Chrome call
     * sites (wfh 0, local 0) get the bucket face, which is the toy face's twin. */
    if (wfh != 0u || local > 0) {
        cairo_font_face_t *ff = tsh_face(&g_cur_font);
        if (ff != NULL) cairo_set_font_face(cr, ff);
    }
    cairo_set_font_size(cr, size);
    g_cur_px = size;
}

void content_font(cairo_t *cr, double size, int bold, int italic, int family,
                         unsigned wfh) {
    content_font_ex(cr, size, bold, italic, family, wfh, 0);
}

/* Sets the source color, applying an author opacity (0..100) as an alpha when set
 * (-1 = fully opaque). Used for author text and its shadow. */
void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity) {
    if (opacity >= 0 && opacity < 100)
        cairo_set_source_rgba(cr, c.r, c.g, c.b, (double)opacity / 100.0);
    else
        cairo_set_source_rgb(cr, c.r, c.g, c.b);
}

/* Bytes in the UTF-8 cluster starting at s[0] (1 for a stray/continuation byte),
 * clamped to n. */
size_t utf8_clen(const char *s, size_t n) {
    unsigned char c = (unsigned char)s[0];
    size_t l = (c < 0x80) ? 1 : ((c >> 5) == 0x6) ? 2 :
               ((c >> 4) == 0xe) ? 3 : ((c >> 3) == 0x1e) ? 4 : 1;
    return (l > n) ? n : l;
}

/* Copies one cluster s[0,cl) into out (>= 4 bytes), applying text-transform
 * (text_case: length-preserving Unicode case mapping). first marks the word's
 * first cluster (for capitalize). Returns cl. */
static size_t xform_cluster(const char *s, size_t cl, int transform, int first, char *out) {
    if (tc_transform(s, cl, transform, first, out, 8) != cl) memcpy(out, s, cl);
    return cl;
}

/* Advance (px) of a text slice in the current content font. Shapes with HarfBuzz
 * (text_shape) when the backend is available, otherwise falls back to the Cairo
 * toy API (byte-identical to the pre-Hito-25 renderer). */
double measure_slice(cairo_t *cr, const char *s, size_t n) {
    double adv = tsh_measure(&g_cur_font, g_cur_px, s, n);
    if (adv >= 0.0) return adv;
    char buf[UI_SLICE_MAX];
    if (n >= sizeof buf) n = sizeof buf - 1;
    memcpy(buf, s, n);
    buf[n] = '\0';
    cairo_text_extents_t te;
    cairo_text_extents(cr, buf, &te);
    return te.x_advance;
}

/* Draws a text slice at (x, baseline) in the current content font/source. Shapes
 * with HarfBuzz when available; otherwise the Cairo toy API. Mirrors measure_slice
 * so layout and paint stay consistent for the same slice. */
void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n) {
    /* An untransformed baseline lands on a whole device pixel, as Firefox snaps it: Cairo
     * places glyphs on whole pixels anyway but clipped their last row at a fraction. */
    cairo_matrix_t m;
    cairo_get_matrix(cr, &m);
    if (m.xy == 0.0 && m.yx == 0.0 && m.yy == 1.0) baseline = round(baseline + m.y0) - m.y0;
    if (tsh_draw(cr, &g_cur_font, g_cur_px, x, baseline, s, n) == TSH_OK) return;
    char buf[UI_SLICE_MAX];
    if (n >= sizeof buf) n = sizeof buf - 1;
    memcpy(buf, s, n);
    buf[n] = '\0';
    cairo_move_to(cr, x, baseline);
    cairo_show_text(cr, buf);
}

/* True if a fragment needs the per-cluster path (text-transform other than
 * none/unset, or a non-zero letter-spacing). Otherwise the fast whole-slice path is
 * byte-identical to the pre-Hito-23b-6 renderer. */
int frag_styled(const rc_frag *f) {
    return f->transform > CSS_TT_NONE || f->letter_spacing != 0.0;
}

/* Advance (px) of a fragment's text under its text-transform + letter-spacing. The
 * current Cairo font must already be selected. Mirrors styled_draw exactly so layout
 * and paint stay consistent. */
double styled_advance(cairo_t *cr, const rc_frag *f) {
    if (!frag_styled(f)) return measure_slice(cr, f->text, f->len);
    /* A transform alone keeps the word one shaped slice (kerning, ligatures), as a
     * browser shapes the transformed text; only letter-spacing needs clusters. */
    char whole[UI_SLICE_MAX];
    if (f->letter_spacing == 0.0
        && tc_transform(f->text, f->len, f->transform, 1, whole, sizeof whole) == f->len)
        return measure_slice(cr, whole, f->len);
    double adv = 0.0;
    int first = 1;
    char cl[8];
    for (size_t i = 0; i < f->len; first = 0) {
        size_t clen = utf8_clen(f->text + i, f->len - i);
        size_t ol = xform_cluster(f->text + i, clen, f->transform, first, cl);
        adv += measure_slice(cr, cl, ol) + f->letter_spacing;
        i += clen;
    }
    return adv;
}

/* Draws a fragment's text starting at (x, baseline) under its text-transform +
 * letter-spacing. The current Cairo font/source must already be set. */
/* In the current source, like the glyphs it stands for. */
static void draw_bullet(cairo_t *cr, double x, double baseline, const rc_frag *f) {
    double d = f->font_size * UI_BULLET_SIZE, cy = baseline - f->font_size * UI_BULLET_RISE;
    cairo_new_path(cr);
    if (f->bullet == 3) {
        d = fmax(1.0, floor(d + 0.5));
        cairo_rectangle(cr, floor(x + 0.5), floor(cy - d / 2.0 + 0.5), d, d);
        cairo_fill(cr);
        return;
    }
    double pen = f->bullet == 2 ? f->font_size * UI_BULLET_STROKE : 0.0;
    cairo_arc(cr, x + d / 2.0, cy, d / 2.0, 0.0, 6.283185307179586);
    if (f->bullet == 1) { cairo_fill(cr); return; }
    cairo_set_line_width(cr, pen);
    cairo_stroke(cr);
}

void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f) {
    if (f->bullet != 0) { draw_bullet(cr, x, baseline, f); return; }
    if (!frag_styled(f)) {
        draw_slice(cr, x, baseline, f->text, f->len);
        return;
    }
    char whole[UI_SLICE_MAX];
    if (f->letter_spacing == 0.0
        && tc_transform(f->text, f->len, f->transform, 1, whole, sizeof whole) == f->len) {
        draw_slice(cr, x, baseline, whole, f->len);
        return;
    }
    double px = x;
    int first = 1;
    char cl[8];
    for (size_t i = 0; i < f->len; first = 0) {
        size_t clen = utf8_clen(f->text + i, f->len - i);
        size_t ol = xform_cluster(f->text + i, clen, f->transform, first, cl);
        draw_slice(cr, px, baseline, cl, ol);
        px += measure_slice(cr, cl, ol) + f->letter_spacing;
        i += clen;
    }
}

void block_style(const ui_theme *th, const rd_block *b,
                        double *size, int *bold, int *italic, int *underline, ui_rgb *color) {
    *bold = 0; *italic = 0; *underline = 0; *size = th->body_font; *color = th->text;
    int hl = rd_block_heading_level(b);
    if (hl > 0) {
        int lv = hl <= UI_HEADING_LEVELS ? hl : 1;
        *size = th->body_font * th->heading_scale[lv];
        /* The heading's user-agent bold rides the RESOLVED weight (is_bold_tag), not
         * a force here: forcing it made `h1{font-weight:normal}` unrepresentable. */
        *color = b->kind == RD_LINK ? th->link : th->heading;
        if (b->kind == RD_LINK) *underline = 1;
    } else if (b->kind == RD_LINK) {
        *color = th->link; *underline = 1;
    } else if (b->kind == RD_NOTICE) {
        *color = th->notice_text;
    }
    /* Inline emphasis (b/strong/i/em) layers on top of the block's base style: a
     * heading stays bold, a bold link stays a link. */
    if (b->bold) *bold = 1;
    if (b->italic) *italic = 1;
}

/* Vertical margins (px) of a block from the user-agent box model (box_style),
 * resolved against the block's own font size (em -> px). The user-agent notice has
 * no HTML tag, so it keeps the theme's paragraph gap as a separator and does not
 * regress. The single place that turns "what tag is this" into block spacing. */
/* cb_w is the containing block's content width: a PERCENTAGE vertical margin
 * resolves against it, not against any height (CSS 2.1 8.3). */
void block_margins(const ui_theme *th, const rd_block *b,
                          double cb_w, double *top_px, double *bottom_px) {
    const char *tag = rd_block_tag(b);
    if (tag == NULL) { *top_px = th->paragraph_gap; *bottom_px = th->paragraph_gap; return; }
    /* Which user-agent box applies is a question about the SOURCE ELEMENT, and
     * rd_kind cannot answer it: every body-text block arrives as RD_PARAGRAPH, so
     * asking rd_block_tag returns "p" for a <div>, a <section>, a <td> and a <nav>
     * alike -- a phantom blank line before every block on every page -- and it
     * returns "a"/"img"/"svg"/"input" for a block whose content happens to be one
     * inline-level element, which has NO vertical margin to give and so silently
     * deleted the containing block's (spec/box_style.md 4f). ua_tag carries the real
     * answer from page_view for every kind alike; the three-way decision is the pure
     * bx_block_ua_box, so the user-agent sheet keeps deciding it, not the painter. */
    bx_box box = bx_block_ua_box(rd_block_heading_level(b),
                                 b->indent > 0, (bx_ua_tag)b->ua_tag);
    double size; int bold, italic, underline; ui_rgb color;
    block_style(th, b, &size, &bold, &italic, &underline, &color);
    /* The UA margins are in em of the block's COMPUTED font-size, author
     * font-size included (`p{margin:1em 0}` on a 30px paragraph is 30px). */
    if (b->font_scale > 0) {
        double base = b->font_abs ? th->body_font : size;
        size = base * (double)b->font_scale / CSS_FONT_ONE;
    }
    /* An author margin-top/bottom (px, only with caps.css) overrides the UA margin;
     * PV_LEN_UNSET keeps the UA value. */
    *top_px = (b->box_mt != PV_LEN_UNSET || b->box_mt_pct != 0)
            ? bx_lp_px(b->box_mt, b->box_mt_pct, cb_w) : box.margin.top * size;
    *bottom_px = (b->box_mb != PV_LEN_UNSET || b->box_mb_pct != 0)
               ? bx_lp_px(b->box_mb, b->box_mb_pct, cb_w) : box.margin.bottom * size;
}

/* `box-decoration-break: slice` (CSS Fragmentation 5.4): the side a line break cut has no border, padding
 * or round corners. */
static void slice_box_side(rc_box *bx, int right) {
    if (right) bx->bord_rw = 0; else bx->bord_lw = 0;
    bx->pad_px[right ? 1 : 3] = 0;
    bx->pad_pct[right ? 1 : 3] = 0;
    for (int c = 0; c < 4; ++c) {
        if ((c == 1 || c == 2) != right) continue;
        bx->radius_c[c] = 0.0;
        bx->radius_pct[c] = 0;
    }
}

/* Materialises every inline-level box of the line as an rc_box spanning the
 * fragments it produced, then clears them. The rect is known only now: x/width come
 * from the fragment extents, y/height from the row the caller is about to add
 * (top/h/baseline passed in). An inline-block spans the whole row; a display:inline
 * box spans its CONTENT area (the font's ascent + descent plus its vertical padding
 * and border), centred on the baseline, as in CSS 2.1 10.6.1. */
static void close_inline_boxes(rc_layout *L, rc_state *s, double row_top, double row_h,
                               double baseline) {
    for (int bi = 0; bi < s->n_ibx; ++bi) {
        const rc_ibox *ib = &s->ibx[bi];
        const pv_box_def *d = ib->def;
        if (d == NULL) continue;
        if (ib->sub) {
            place_line_atom(L, ib, s->indent_px + ib->pen0, row_top + baseline, (int)L->nrow + 1);
            continue;
        }
        double x0 = ib->pen0;
        double x1 = x0 + ib->pad_l + ib->min_w;
        size_t fend = (ib->frag1 != (size_t)-1) ? ib->frag1 : L->nfrag;
        if (fend > L->nfrag) fend = L->nfrag;
        for (size_t i = ib->frag0; i < fend; ++i) {
            double e = L->frags[i].x + L->frags[i].width;
            if (e > x1) x1 = e;
        }
        x1 += ib->pad_r;
        if (x1 <= x0) continue;               /* produced nothing: no box to paint */
        /* Border edges land on whole pixels, as Firefox snaps them: a 1px border at
         * x = 47.5 painted as a 2px grey smear beside the text. */
        x1 = x0 + round(x1 - x0);
        rc_box *bx = rc_add_box(L);
        if (bx == NULL) continue;
        memset(bx, 0, sizeof *bx);
        bx->block_id = ib->id;
        bx->x = s->indent_px + x0;
        /* The row this box closes with is the next one flush_line adds: its text-align
         * shift is applied to the box too once the layout is final (align_inline_boxes). */
        bx->ibox_row = (int)L->nrow + 1;
        bx->top = row_top;
        bx->w = x1 - x0;
        bx->h = row_h;
        if (d->display == CSS_DISP_INLINE_BOX) {
            double pt = box_pad_px(d->pad_t, d->pad_t_pct, 0.0) + box_edge_px(d->bord_tw);
            double pb = box_pad_px(d->pad_b, d->pad_b_pct, 0.0) + box_edge_px(d->bord_bw);
            double asc = (ib->max_asc > 0.0) ? ib->max_asc : 0.0;
            double desc = (ib->max_desc > 0.0) ? ib->max_desc : 0.0;
            bx->top = row_top + baseline - asc - pt - valign_ibox_raise(s, ib);
            bx->h = asc + desc + pt + pb;
        } else if (ib->up + ib->down > 0.0) {
            /* An empty atom sits on the baseline, bottom edge first; one with text has
             * its first line's baseline on the line's baseline (CSS 2.1 10.8.1). The
             * extents were fixed by atoms_extend_line, which also sized the row. */
            bx->top = row_top + baseline - ib->up - (valign_ibox_raise(s, ib) - ib->raise);
            bx->h = ib->up + ib->down;
        }
        valign_ibox_offset(s, ib, &bx->x, &bx->top);
        rc_box_copy_decoration(bx, d);
        if (ib->cut_l) slice_box_side(bx, 0);
        if (ib->cut_r) slice_box_side(bx, 1);
        bx->hidden = ib->hidden;
    }
    s->n_ibx = 0;
    s->ibx_open = 0;
}

void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id) {
    /* Closes the open inline-level boxes, innermost first, until the block is inside
     * the one left open: a run of a pill nested in an atom keeps the atom open. */
    while (s->ibx_open > 0) {
        rc_ibox *ib = &s->ibx[s->ibx_open - 1];
        if (block_id == ib->id || (block_id >= 0 && box_path_has(doc, block_id, ib->id))) return;
        if (ib->frag1 == (size_t)-1) {
            ib->frag1 = L->nfrag;
            /* A sized atom whose content was narrower still occupies its declared width. */
            double slack = ib->pen0 + ib->pad_l + ib->min_w - s->pen_x;
            if (ib->min_w > 0.0 && slack > 0.0) {
                /* Its own line is as wide as the box: text-align places the text in it. */
                double dx = (ib->talign == CSS_ALIGN_CENTER) ? slack / 2.0
                          : (ib->talign == CSS_ALIGN_RIGHT) ? slack : 0.0;
                for (size_t i = ib->frag0; dx > 0.0 && i < ib->frag1; ++i) L->frags[i].x += dx;
                for (int c = s->ibx_open; dx > 0.0 && c < s->n_ibx; ++c) s->ibx[c].pen0 += dx;
                s->pen_x += slack;
            }
            s->pen_x += ib->pad_r + ib->mar_r;
            if (ib->def != NULL && ib->def->display == CSS_DISP_INLINE_BLOCK) ++s->line_atoms;
        }
        s->ibx_open = ib->parent;
    }
}

/* A sized inline-block is part of the line box (CSS 2.1 10.8): the line grows to hold
 * it, above the baseline for an empty atom (it sits on the baseline, bottom edge
 * first) and on both sides for one with text (its first baseline is the line's). The
 * same placement close_inline_boxes paints, so the row and the box cannot disagree. */
static void atoms_extend_line(const rc_layout *L, rc_state *s, double *h,
                              double *baseline_off) {
    double above0 = *baseline_off, below0 = *h - *baseline_off;
    double above = above0, below = below0;
    int hung = 0;   /* atoms aligned to the line box itself: placed once the rest has made it */
    /* Innermost first: an atom holding another takes its baseline from it. */
    for (int bi = s->n_ibx - 1; bi >= 0; --bi) {
        rc_ibox *ib = &s->ibx[bi];
        const pv_box_def *d = ib->def;
        ib->up = ib->down = 0.0;
        ib->raise = 0.0;
        if (ib->sub) {
            ib->up = ib->sub_base;
            ib->down = ib->sub_h - ib->sub_base;
            if (ib->valign == CSS_VA_TOP || ib->valign == CSS_VA_BOTTOM) { hung = 1; continue; }
            valign_raise_atom(s, ib);
            if (ib->up > above) above = ib->up;
            if (ib->down > below) below = ib->down;
            continue;
        }
        if (d == NULL || (d->display != CSS_DISP_INLINE_BLOCK && !ib->inner_block)) continue;
        double pt = box_pad_px(d->pad_t, d->pad_t_pct, 0.0) + box_edge_px(d->bord_tw);
        double pb = box_pad_px(d->pad_b, d->pad_b_pct, 0.0) + box_edge_px(d->bord_bw);
        size_t fend = (ib->frag1 != (size_t)-1) ? ib->frag1 : L->nfrag;
        int has_text = (fend > ib->frag0 || ib->holds_atom);
        if (ib->min_h > 0.0) {
            double bh = ib->min_h + pt + pb;
            double asc = (ib->max_asc > 0.0) ? ib->max_asc : 0.0;
            ib->up = (has_text && asc > 0.0) ? asc + pt : bh;
            /* Centred in the content box: the padding is not room (`padding: 18px 16px 0` under a label). */
            if (d->vcenter && has_text && bh > asc + ib->max_desc)
                ib->up = pt + (ib->min_h - asc - ib->max_desc) / 2.0 + asc;
            /* vertical-align of an empty atom (CSS 2.1 10.8.1): top/text-top hang it from
             * the parent's ascent, bottom/text-bottom stand it on the descent, middle
             * centres it a quarter em (half the x-height) above the baseline. */
            if (!has_text) {
                double lasc = s->line_asc, ldesc = s->line_desc;
                if (ib->valign == CSS_VA_TOP && lasc > 0.0) ib->up = lasc;
                else if (ib->valign == CSS_VA_BOTTOM) ib->up = bh - ldesc;
                else if (ib->valign == CSS_VA_MIDDLE) ib->up = bh / 2.0 + valign_half_ex(s);
            }
            ib->down = bh - ib->up;
        } else if (has_text) {
            /* Auto height: its content is one line of its OWN (an inline-block is a block
             * formatting context, CSS 2.1 10.8): a 13 px button in a 20 px sentence keeps
             * its own height. */
            double asc = (ib->max_asc > 0.0) ? ib->max_asc : above0;
            double desc = (ib->max_desc > 0.0) ? ib->max_desc : below0;
            double half = (ib->lead_px > 0.0) ? (ib->lead_px - asc - desc) / 2.0 : 0.0;
            ib->up = asc + half + pt;
            ib->down = desc + half + pb;
        } else {
            continue;
        }
        if (has_text) valign_raise_atom(s, ib);
        if (valign_feed_parent(s, ib)) continue;
        /* Its margin box is what the line holds. */
        double mt = bx_lp_px(d->box_mt, 0, 0.0), mb = bx_lp_px(d->box_mb, 0, 0.0);
        if (ib->up + mt > above) above = ib->up + mt;
        if (ib->down + mb > below) below = ib->down + mb;
    }
    for (int bi = 0; hung && bi < s->n_ibx; ++bi) {
        rc_ibox *ib = &s->ibx[bi];
        if (!ib->sub || (ib->valign != CSS_VA_TOP && ib->valign != CSS_VA_BOTTOM)) continue;
        if (ib->valign == CSS_VA_TOP) {
            if (ib->sub_h - above > below) below = ib->sub_h - above;
            ib->up = above;
        } else {
            if (ib->sub_h - below > above) above = ib->sub_h - below;
            ib->up = ib->sub_h - below;
        }
        ib->down = ib->sub_h - ib->up;
    }
    *baseline_off = above;
    *h = above + below;
}

/* The box around every fragment of the line: the first fragment's, or the parent of the outermost
 * inline-level box that holds it and ends before the line does. */
static int line_owner(const rc_layout *L, const rc_state *s) {
    int owner = L->frags[s->line_first].block_id;
    for (int k = s->n_ibx - 1; k >= 0; --k) {
        const rc_ibox *ib = &s->ibx[k];
        if (ib->def != NULL && ib->frag0 == s->line_first && ib->frag1 > ib->frag0 &&
            ib->frag1 < L->nfrag)
            owner = ib->def->parent_id;
    }
    return owner;
}

/* An inline box of the open line on its baseline: `lead` px of line-height, 0 for `normal`. */
void line_note_box(rc_state *s, double asc, double desc, double lead) {
    if (!(lead > 0.0)) {
        if (asc > s->line_tasc) s->line_tasc = asc;
        if (desc > s->line_tdesc) s->line_tdesc = desc;
        s->line_any_theme = 1;
        return;
    }
    double hi = asc + (lead - asc - desc) / 2.0;
    if (!s->line_led || hi > s->line_hi) s->line_hi = hi;
    if (!s->line_led || lead - hi > s->line_lo) s->line_lo = lead - hi;
    s->line_led = 1;
}

void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b) {
    if (cr == NULL || b == NULL || b->kind != RD_PARAGRAPH || b->img_strut != 1) return;
    double size = th->body_font;
    if (b->font_scale > 0) size = size * (double)b->font_scale / CSS_FONT_ONE;
    content_font_ex(cr, size, 0, 0, b->font_family, b->fontface, tsh_local_handle(b->font_list));
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    line_note_box(s, fe.ascent, fe.descent, b->line_scale > 0 ? bx_line_height_px(b->line_scale, size) : 0.0);
}

/* Height of the open line and where its baseline sits. Each inline box takes its leading half above
 * and half below its own glyphs, and the line reaches from the highest top to the lowest bottom (CSS
 * 2.1 10.8.1): two sizes on one line-height make a taller line than either. A line that emitted
 * nothing (an empty block opening one) takes the block's own leading when `fallback`. */
static double line_box(const rc_state *s, const ui_theme *th, int fallback, double *baseline) {
    double extra = (s->line_tasc + s->line_tdesc) * (th->line_spacing - 1.0) / 2.0;
    double hi = s->line_tasc + extra, lo = s->line_tdesc + extra;
    if (s->line_led) {
        hi = (s->line_any_theme && hi > s->line_hi) ? hi : s->line_hi;
        lo = (s->line_any_theme && lo > s->line_lo) ? lo : s->line_lo;
    }
    double h = (s->line_led || s->line_any_theme) ? hi + lo : 0.0;
    *baseline = hi;
    if (h > 0.0) return h;
    double sum = s->line_asc + s->line_desc;
    if (fallback)
        h = (s->line_scale >= CSS_LINE_ABS_BASE) ? bx_line_height_px(s->line_scale, 0.0)
          : (s->line_scale > 0) ? sum * (double)s->line_scale / 100.0
          : sum * th->line_spacing;
    else
        h = 0.0;
    *baseline = s->line_asc + (h - sum) / 2.0;
    return h;
}

void flush_line(rc_layout *L, rc_state *s, const ui_theme *th) {
    if (!s->line_open) return;
    leave_inline_box(L, s, NULL, -1);   /* the atoms still open end with the line */
    int owned = (L->nfrag > s->line_first);
    int owner = owned ? line_owner(L, s) : -1;
    /* The right padding of a box that ends the line is part of the line text-align places. */
    double trail = (owned && s->n_ibx > 0) ? s->pen_x - L->frags[L->nfrag - 1].x - L->frags[L->nfrag - 1].width
                 : (!owned && s->line_atoms > 0) ? s->pen_x : 0.0;
    int only_shifted = (s->line_asc <= 0.0 && s->line_desc <= 0.0 &&
                        (s->line_up + s->line_dn > 0.0 || s->line_edge_h > 0.0));
    double baseline_off;
    double h = line_box(s, th, !only_shifted, &baseline_off);
    valign_extend_line(s, &h, &baseline_off);
    atoms_extend_line(L, s, &h, &baseline_off);
    valign_place_line(L, s, h, baseline_off);
    /* An inline-level box ends at the line end at the latest: its rect needs the
     * row's top, height and baseline, which are only known now. */
    close_inline_boxes(L, s, s->cur_top, h, baseline_off);
    valign_offset_line(L, s);
    rc_row *r = rc_add_row(L);
    if (r != NULL) {
        r->kind = RC_TEXT; r->top = s->cur_top; r->height = h;
        r->ascent = baseline_off;
        r->first = s->line_first; r->count = L->nfrag - s->line_first;
        r->banner = s->banner;
        /* Only a line whose fragments all share one background gets a full-width
         * band; a mixed line (body text with an inline <code>/<mark> highlight)
         * leaves the painting to the per-fragment fills, instead of smearing the
         * LAST run's colour across the whole line. The band is the colour the line's
         * fragments SHARE, not the current run's: a line closed because an inline
         * <code> wrapped to the next one took the <code>'s colour across all of it. */
        r->bg_rgb = (r->count == 0) ? s->bg_rgb : (s->line_bg_mixed ? -1 : s->line_bg);
        r->bg_w = s->bg_w;
        r->x_off = s->indent_px;
        r->align = s->align; r->blk = NULL;
        r->trail = trail > 0.0 ? trail : 0.0;
        r->owned = owned; r->owner = owner;
        /* Each fragment carries its own visibility gate, so the ROW only short-
         * circuits when every one of them is hidden (an empty row inherits the box
         * stack's answer). Short-circuiting on the box stack alone would bury a
         * descendant that declared `visibility:visible` inside a hidden subtree. */
        {
            int all_hidden = (s->hidden_from != 0);
            for (size_t fk = r->first; fk < r->first + r->count && fk < L->nfrag; ++fk) {
                if (!L->frags[fk].hidden) { all_hidden = 0; break; }
                all_hidden = 1;
            }
            r->hidden = all_hidden;
        }
    }
    s->cur_top += h;
    s->line_open = 0; s->pen_x = 0; s->line_asc = 0; s->line_desc = 0;
    s->line_hi = s->line_lo = s->line_tasc = s->line_tdesc = 0.0;
    s->line_led = s->line_any_theme = 0;
    s->line_up = s->line_dn = s->line_edge_h = 0.0;
    s->line_first = L->nfrag;
    s->line_atoms = 0;
}

/* Height the currently open line WILL have when it flushes (same formula
 * flush_line uses): an out-of-flow static position recorded mid-line must sit
 * below the whole line, not at its top — otherwise a badge/Posted bar whose
 * block is skipped while its title line is still open lands ON the title
 * instead of below it. 0 when no line is open. Pure reader, no state change. */
double open_line_height(const rc_state *s, const ui_theme *th) {
    if (!s->line_open) return 0.0;
    double base;
    double h = line_box(s, th, 1, &base);
    return (h > 0.0) ? h : 0.0;
}

void break_line(rc_layout *L, rc_state *s, const ui_theme *th) {
    rc_ibox next[RC_IBOX_MAX];
    int chain[RC_IBOX_MAX], n = 0, m = 0;
    for (int o = s->ibx_open; o > 0 && n < RC_IBOX_MAX; o = s->ibx[o - 1].parent) chain[n++] = o - 1;
    int whole = 0;                      /* boxes that hold nothing yet: they go down whole */
    while (whole < n) {
        const rc_ibox *ib = &s->ibx[chain[whole]];
        if (chain[whole] != s->n_ibx - 1 - whole || ib->frag0 != L->nfrag ||
            (whole == 0 && fabs(s->pen_x - ib->pen0 - ib->pad_l) > 0.01)) break;
        ++whole;
    }
    for (int i = n - 1; i >= 0; --i) {
        rc_ibox *ib = &s->ibx[chain[i]];
        if (i >= whole && (ib->def == NULL || ib->def->display != CSS_DISP_INLINE_BOX)) continue;
        next[m] = *ib;
        if (i >= whole) {
            next[m].cut_l = 1;
            next[m].pad_l = next[m].mar_l = 0.0;
            next[m].max_asc = next[m].max_desc = next[m].lead_px = 0.0;
            next[m].holds_atom = 0;
            ib->cut_r = 1;
            ib->pad_r = ib->mar_r = 0.0;
        }
        ++m;
    }
    s->n_ibx -= whole;
    s->ibx_open = (whole < n) ? chain[whole] + 1 : 0;
    flush_line(L, s, th);
    open_line(L, s);
    for (int i = 0; i < m; ++i) {
        rc_ibox *ib = &s->ibx[s->n_ibx++];
        *ib = next[i];
        s->pen_x += ib->mar_l;
        ib->pen0 = s->pen_x;
        ib->frag0 = L->nfrag;
        ib->frag1 = (size_t)-1;
        ib->parent = s->ibx_open;
        s->ibx_open = s->n_ibx;
        s->pen_x += ib->pad_l;
    }
}

void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b) {
    if (b->br_line & PV_BR_CONT) leave_inline_box(L, s, doc, b->block_id);
    if ((b->br_line & PV_BR_CONT) && s->ibx_open > 0) break_line(L, s, th);
    else flush_line(L, s, th);
}

void open_line(rc_layout *L, rc_state *s) {
    if (s->line_open) return;
    /* The first block's margin applies too: it collapses with the root top inset
     * (the UA body margin) through prev_bottom, never with the canvas. */
    s->cur_top += s->pending_gap;
    s->pending_gap = 0;
    s->line_open = 1;
    /* This line's float insets, measured at its own top: a line overlapping a float
     * starts past it, a line below it starts at 0 again (spec/float.md §6b). The
     * height is not known until flush_line, so the line is probed as high as the text that opens
     * it (a default strut for an atom): a gap lower than the line, between two floats, does not
     * hold it. */
    rc_float_fit_line(s, s->probe_h > 0.0 ? s->probe_h : RC_FLOAT_STRUT);
    /* Author text-indent (px) offsets the first line a block opens; cleared so wrapped
     * lines start at 0. Default pending_indent 0 -> identical to before. */
    s->pen_x = s->pending_indent + s->float_l;
    s->pending_indent = 0;
    s->line_first = L->nfrag;
}

void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe,
                           const char *text, size_t len, double width, double size,
                           int bold, int italic, int underline, int strike, int overline,
                           ui_rgb color, const char *href, dom_node_id node_id,
                           int block_id, const rc_ext *x) {
    rc_frag *f = rc_add_frag(L);
    if (f != NULL) {
        f->x = s->pen_x; f->width = width; f->font_size = size;
        f->bold = bold; f->italic = italic; f->underline = underline;
        f->strike = strike; f->overline = overline; f->color = color;
        f->text = text; f->len = len; f->href = href; f->node_id = node_id;
        f->block_id = block_id;
        f->bg_rgb = s->bg_rgb;
        /* Track whether this line's fragments all share one background, so flush_line
         * knows if a full-width row band is right (they agree) or would smear an
         * inline highlight across the whole line (they do not). */
        if (s->line_first == L->nfrag - 1) { s->line_bg = s->bg_rgb; s->line_bg_mixed = 0; }
        else if (s->bg_rgb != s->line_bg) s->line_bg_mixed = 1;
        /* An inline element's background is its glyphs' own fill (the per-fragment
         * paint), never the line's band, even when it is all the line holds. */
        if (s->bg_inline && s->bg_rgb >= 0) s->line_bg_mixed = 1;
        f->family = x->family; f->webfont = x->webfont; f->localfont = x->localfont;
        f->transform = x->transform;
        f->letter_spacing = x->letter_spacing; f->valign_dy = x->valign_dy;
        f->valign_edge = x->valign_edge;
        f->rel_dx = x->rel_dx; f->rel_dy = x->rel_dy;
        f->shadow_dx = x->shadow_dx; f->shadow_dy = x->shadow_dy;
        f->shadow_color = x->shadow_color; f->opacity = x->opacity;
        f->deco_color = x->deco_color; f->deco_style = x->deco_style;
        f->deco_thick = x->deco_thick;
        f->deco_ul_on = (x->deco_ul_off != CSS_LEN_UNSET && x->deco_ul_off != CSS_LEN_AUTO);
        f->deco_ul_px = f->deco_ul_on ? x->deco_ul_off : 0;
        f->font_variant = x->font_variant;
        f->grad_n = x->grad_n; f->grad_angle = x->grad_angle;
        for (int gt = 0; gt < 4; ++gt) f->grad_c[gt] = x->grad_c[gt];
        f->hidden = pv_content_hidden(s->hidden_from != 0, x->visibility);
    }
    s->pen_x += width;
    for (int o = s->ibx_open, guard = 0; o > 0 && guard < RC_IBOX_MAX; o = s->ibx[o - 1].parent, ++guard) {
        rc_ibox *ib = &s->ibx[o - 1];
        if (fe->ascent - x->valign_dy > ib->max_asc) ib->max_asc = fe->ascent - x->valign_dy;
        if (fe->descent + x->valign_dy > ib->max_desc) ib->max_desc = fe->descent + x->valign_dy;
        double ilead = (s->line_scale > 0) ? bx_line_height_px(s->line_scale, size) : 0.0;
        if (ilead > ib->lead_px) ib->lead_px = ilead;
    }
    /* line-height:normal is the face's ascent + descent + line gap (what Gecko
     * uses), the gap split as half-leading above and below. Noto's gap is 0, so
     * the generic faces are unchanged; Liberation Sans (Arial) has one. */
    double half_gap = (fe->height - fe->ascent - fe->descent) / 2.0;
    if (!(half_gap > 0.0)) half_gap = 0.0;
    if (x->strut_asc > s->line_asc) s->line_asc = x->strut_asc;
    if (x->strut_desc > s->line_desc) s->line_desc = x->strut_desc;
    if (x->strut_asc > 0.0) line_note_box(s, x->strut_asc, x->strut_desc, x->strut_lead);
    if (x->valign_dy != 0.0 || x->valign_edge != 0) {
        valign_note_frag(s, f, fe, half_gap, size, x);
        return;
    }
    if (fe->ascent + half_gap  > s->line_asc)  s->line_asc  = fe->ascent + half_gap;
    if (fe->descent + half_gap > s->line_desc) s->line_desc = fe->descent + half_gap;
    /* An author `line-height` is a multiple of THIS fragment's font-size. */
    if (s->line_scale > 0) line_note_box(s, fe->ascent, fe->descent, bx_line_height_px(s->line_scale, size));
    else line_note_box(s, fe->ascent + half_gap, fe->descent + half_gap, 0.0);
}

/* One word under synthesized small caps (spec/text_case.md): its lowercase runs
 * are capitals at TC_SMALLCAPS_SCALE of size, the rest stays at size. Measures
 * only when L is NULL; otherwise also emits one fragment per run at the pen.
 * Returns the word's advance. The current font is left at size. */
double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s,
                                  cairo_font_extents_t *fe, const char *w, size_t wl,
                                  double size, int bold, int italic, int underline,
                                  int strike, int overline, ui_rgb color,
                                  const char *href, dom_node_id node_id, int block_id,
                                  const rc_ext *x) {
    tc_run runs[16];
    size_t nr = tc_smallcaps_runs(w, wl, x->font_variant == CSS_FV_ALL_SMALL_CAPS, runs, sizeof runs / sizeof runs[0]);
    rc_ext xr = *x;
    double total = 0.0;
    for (size_t k = 0; k < nr; ++k) {
        double rs = runs[k].lowered ? size * TC_SMALLCAPS_SCALE : size;
        xr.transform = runs[k].lowered ? CSS_TT_UPPERCASE : CSS_TT_UNSET;
        content_font_ex(cr, rs, bold, italic, x->family, x->webfont, x->localfont);
        rc_frag probe = (rc_frag){ 0 };
        probe.text = w + runs[k].off; probe.len = runs[k].len;
        probe.transform = xr.transform; probe.letter_spacing = x->letter_spacing;
        double rw = styled_advance(cr, &probe);
        if (L != NULL && s != NULL) {
            flow_emit_frag(L, s, fe, w + runs[k].off, runs[k].len, rw, rs, bold, italic,
                           underline, strike, overline, color, href, node_id, block_id,
                           &xr);
        }
        total += rw;
    }
    content_font_ex(cr, size, bold, italic, x->family, x->webfont, x->localfont);
    return total;
}

/* U+2026 HORIZONTAL ELLIPSIS, UTF-8. Static storage: safe for a zero-copy rc_frag.text
 * (like every other frag, which aliases the source rd_block text). */
const char FLOW_ELLIPSIS[] = "\xE2\x80\xA6";
