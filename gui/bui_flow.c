/*
 * bui_flow — inline flow: words into lines, atomic inline replaced elements and the text
 * style of a block (CSS 2.1 9.4.2, 10.8).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

/* An inline-block opened on this line and still empty: its own first line starts here, where white
 * space collapses away (CSS 2.1 16.6.1). */
static int atom_starts(const rc_layout *L, const rc_state *s) {
    const rc_ibox *ib = (s->ibx_open > 0) ? &s->ibx[s->ibx_open - 1] : NULL;
    return ib != NULL && ib->def->display == CSS_DISP_INLINE_BLOCK && ib->frag0 == L->nfrag;
}


/* The right edge of an inline-block of declared width that opens at the pen, or `edge` when none does:
 * text that cannot wrap overflows such a box, and the line only has to hold the box (CSS 2.1 9.4.2). */
static double atom_line_edge(const rc_layout *L, const rc_state *s, double edge) {
    for (int i = 0; i < s->ibx_open; ++i) {
        const rc_ibox *ib = &s->ibx[i];
        if (ib->def == NULL || ib->def->display != CSS_DISP_INLINE_BLOCK || ib->frag0 != L->nfrag) continue;
        if (ib->def->box_w <= 0 || ib->def->box_w_pct != 0) continue;
        double w = (double)ib->def->box_w + (ib->def->box_sizing == CSS_BOXS_BORDER ? 0.0 : ib->pad_l + ib->pad_r);
        return fmin(edge, ib->pen0 + w);
    }
    return edge;
}

/* Places the words of text into the current inline line, wrapping at content_w.
 * href tags every fragment produced (NULL for non-link runs) so a later hit-test
 * can recover the click target without re-walking the document. node_id tags the
 * originating element for JS click dispatch (Stage 4 dispatcher); block_id tags the
 * owning box (for the hover-cursor lookup), -1 if none.
 *
 * word-break/overflow-wrap (s->break_words): a single word wider than the WHOLE
 * line (not just the remaining space -- a normal wrap already handles that) is
 * split at UTF-8 cluster boundaries into pieces that each fit, instead of
 * overflowing the box edge unbroken.
 *
 * text-overflow: ellipsis (s->text_overflow, only meaningful with s->nowrap: this
 * engine does not paint overflow:hidden clipping yet, so nowrap is the only signal
 * that the line is meant to stay on one row): once a word would push the line past
 * content_w, the line is truncated at the cluster boundary that fits, an ellipsis
 * is appended, and the rest of this call's text is dropped (single-line
 * truncation; text from a LATER sibling run on the same visual line, if any, is a
 * known v1 gap -- see spec/css.md). */
/* Advances the pen by the inter-word space `adv` before a word. The space belongs
 * to the text BEFORE an inline box that has not produced a fragment yet -- it
 * separates the box from what precedes it -- so the box's left edge moves with it
 * instead of keeping the gap inside its own padding. */
static void ibx_advance(const rc_layout *L, rc_state *s, double adv) {
    for (int o = (adv > 0.0) ? s->ibx_open : 0, guard = 0; o > 0 && guard < RC_IBOX_MAX;
         o = s->ibx[o - 1].parent, ++guard) {
        rc_ibox *ib = &s->ibx[o - 1];
        if (ib->frag0 == L->nfrag) ib->pen0 += adv;
    }
    s->pen_x += adv;
}

/* The right side the run's own inline box closes with: its last word cannot part from it. */
static double closing_side(const rc_state *s, int block_id) {
    const rc_ibox *ib = (s->ibx_open > 0) ? &s->ibx[s->ibx_open - 1] : NULL;
    return (ib != NULL && ib->id == block_id && ib->def != NULL &&
            ib->def->display == CSS_DISP_INLINE_BOX) ? ib->pad_r + ib->mar_r : 0.0;
}

/* Index of the first fragment of the word the open line ends with: fragments that touch, with no space
 * between them, are one word however many inline elements it crosses. An atom is a break opportunity. */
static size_t tail_word_start(const rc_layout *L, const rc_state *s) {
    size_t c = L->nfrag - 1;
    while (c > s->line_first && L->frags[c].repl == NULL && L->frags[c - 1].repl == NULL &&
           fabs(L->frags[c - 1].x + L->frags[c - 1].width - L->frags[c].x) < 0.01 &&
           !lbk_between(L->frags[c - 1].text, L->frags[c - 1].len, L->frags[c].text, L->frags[c].len, s->keep_all))
        --c;
    return c;
}

/* True when the open line is a single word that the next one is glued to: there is nowhere to break, so
 * the word overflows (CSS Text 3 5.1). A line a float shortens still parts, or it would paint over it. */
static int line_is_one_word(const rc_layout *L, const rc_state *s, double content_w) {
    return s->ibx_open == 0 && s->break_words == 0 && s->line_atoms == 0 && L->nfrag > s->line_first &&
           L->frags[L->nfrag - 1].repl == NULL && s->float_l <= 0.0 && line_limit(s, content_w) >= content_w - s->indent_px - 0.01 &&
           tail_word_start(L, s) == s->line_first &&
           lbk_last(L->frags[s->line_first].text, L->frags[s->line_first].len, s->keep_all) == 0;
}

/* The longest piece of the word w that ends at a wrap opportunity (spec/line_break.md) and fits in
 * budget, *width wide; w->len when all of it fits. With nothing that fits: the first piece when force,
 * else 0 and *width is that piece's. Never measures past the first piece that overflows. */
static size_t fit_piece(cairo_t *cr, const rc_frag *w, double budget, int force, int keep_all, double *width) {
    lbk_iter it;
    size_t best = 0, from = 0;
    double acc = 0.0, best_w = 0.0;
    lbk_init(&it, w->text, w->len, keep_all);
    while (from < w->len) {
        size_t end = lbk_next(&it);
        rc_frag piece = *w;
        piece.text = w->text + from;
        piece.len = end - from;
        acc += styled_advance(cr, &piece);
        double shown = acc + ((end < w->len && lbk_soft_hyphen(w->text, end)) ? measure_slice(cr, "-", 1) : 0.0);
        if (from == 0) best_w = acc;
        if (shown <= budget) { best = end; best_w = acc; }
        else if (from == 0 && force) { best = end; break; }
        if (acc > budget) break;
        from = end;
    }
    *width = best_w;
    return best;
}

/* Cuts the word that ends the open line at the last wrap opportunity inside its first fragment: what
 * goes before it stays, the rest becomes a fragment of its own at the returned index. */
static size_t split_tail(cairo_t *cr, rc_layout *L, size_t c, int keep_all) {
    size_t cut = (L->frags[c].repl == NULL) ? lbk_last(L->frags[c].text, L->frags[c].len, keep_all) : 0;
    if (cut == 0 || rc_add_frag(L) == NULL) return c;
    memmove(&L->frags[c + 1], &L->frags[c], (L->nfrag - 1 - c) * sizeof L->frags[0]);
    rc_frag *a = &L->frags[c], *b = &L->frags[c + 1];
    cairo_save(cr);
    content_font_ex(cr, a->font_size, a->bold, a->italic, a->family, a->webfont, a->localfont);
    a->len = cut;
    a->width = styled_advance(cr, a);
    cairo_restore(cr);
    b->text += cut;
    b->len -= cut;
    b->x += a->width;
    b->width -= a->width;
    return c + 1;
}

/* Emits the piece of a word a wrap opportunity ends and breaks the line after it. */
static void flow_piece(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, cairo_font_extents_t *fe,
                       const char *text, size_t len, double adv, double size, int bold, int italic,
                       int underline, int strike, int overline, ui_rgb color, const char *href,
                       dom_node_id node_id, int block_id, const rc_ext *x) {
    rc_frag f = (rc_frag){ 0 };
    f.text = text; f.len = len;
    f.transform = x->transform; f.letter_spacing = x->letter_spacing;
    ibx_advance(L, s, adv);
    flow_emit_frag(L, s, fe, text, len, styled_advance(cr, &f), size, bold, italic, underline, strike,
                   overline, color, href, node_id, block_id, x);
    if (lbk_soft_hyphen(text, len))
        flow_emit_frag(L, s, fe, "-", 1, measure_slice(cr, "-", 1), size, bold, italic, underline, strike,
                       overline, color, href, node_id, block_id, x);
    break_line(L, s, th);
}

/* Bytes above which a word is measured piece by piece: a Chinese paragraph is one word, and measuring
 * all of it for each of its lines is quadratic. */
#define FLOW_WHOLE_MAX 96

static int tab_columns(const rc_ext *x) {
    int n = (x->tab_size > 0) ? x->tab_size : 8;
    return n > 32 ? 32 : n;                /* anti-DoS: cap a hostile tab-size */
}

/* Columns the character c takes: a tab reaches the next stop (CSS Text 3 4.2), counted from the
 * start of the run. *col moves with it. */
static size_t shown_bytes(char c, int tab_n, size_t *col) {
    size_t n = 1;
    if (c == '\t') n = (size_t)tab_n - *col % (size_t)tab_n;
    if (c == '\n') *col = 0;
    else if (((unsigned char)c & 0xC0u) != 0x80u) *col += n;
    return n;
}

/* The fragments from `first` on that show the tab-expanded copy of text remember which bytes of text
 * they are: a selection speaks of the document. */
static void map_tab_frags(rc_layout *L, size_t first, size_t bufs, const char *text, int tab_n) {
    if (L->n_text_bufs == bufs) return;
    const char *buf = L->text_bufs[L->n_text_bufs - 1];
    size_t end = strlen(buf), shown = 0;
    for (size_t k = first; k < L->nfrag; ++k) {
        rc_frag *f = &L->frags[k];
        if ((uintptr_t)f->text < (uintptr_t)buf || (uintptr_t)f->text > (uintptr_t)buf + end) continue;
        size_t from = (size_t)(f->text - buf), to = from + f->len;
        const char *p = text, *at = NULL;
        size_t col = 0;
        for (shown = 0; *p != '\0' && shown < to; ++p) {
            shown += shown_bytes(*p, tab_n, &col);
            if (at == NULL && shown > from) at = p;
        }
        f->src = at != NULL ? at : p;
        f->src_len = (size_t)(p - f->src);
    }
}

static void flow_text(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
                      const char *text, double size, int bold, int italic, int underline,
                      int strike, int overline,
                      ui_rgb color, double content_w, const char *href,
                      dom_node_id node_id, int block_id, const rc_ext *x) {
    /* font-variant: small-caps is synthesized the way Gecko does it for a face
     * without `smcp` (spec/text_case.md): a word's lowercase runs are painted as
     * capitals at TC_SMALLCAPS_SCALE of the size (flow_smallcaps_word). The paths
     * that split words by cluster (break-word, ellipsis) fall back to full-size
     * capitals; xv carries that transform so measure and paint agree there. */
    L->cr = cr;
    int plain = x->transform == CSS_TT_UNSET || x->transform == CSS_TT_NONE;
    /* text-transform acts first (CSS Text 3 2.1): lowercased text is all small capitals. */
    int allcaps = x->font_variant == CSS_FV_ALL_SMALL_CAPS
               || (x->font_variant == CSS_FV_SMALL_CAPS && x->transform == CSS_TT_LOWERCASE);
    int smallcaps = allcaps || (x->font_variant == CSS_FV_SMALL_CAPS && plain);
    int xform = smallcaps ? CSS_TT_UPPERCASE : x->transform;
    rc_ext xv = *x;
    xv.transform = xform;
    if (allcaps) xv.font_variant = CSS_FV_ALL_SMALL_CAPS;
    x = &xv;

    /* 2026-07-10: author tab-size inside a <pre>-like block. Tabs become that many
     * spaces (the CSS default of 8 is used when the property is unset, so a
     * `<pre>` with no tab-size still aligns the way browsers do). The expansion
     * happens into a heap-allocated buffer owned by the layout (rc_layout.text_bufs),
     * so the rc_frag.text slice into it stays valid past this function. */
    const char *src = text;
    size_t src_len = strlen(text);
    if ((s->white_space == CSS_WS_PRE || s->white_space == CSS_WS_PRE_WRAP ||
         s->white_space == CSS_WS_PRE_LINE) && memchr(text, '\t', src_len) != NULL) {
        int tab_n = tab_columns(x);

        /* Heap-allocate the expanded text: the slice (f->text) must stay
         * valid past this function, and the rc_frag.text pointer is "not
         * owned" (it points into one of the layout's owned buffers).
         * Bounded to src_len * (tab_n <= 32) + 1 -- an over-long pre line
         * falls back to the raw text (tabs become font glyphs). */
        size_t need = src_len * tab_n + 1;
        if (need < src_len + 1) need = src_len + 1;  /* overflow guard */
        char *expanded = (char *)malloc(need);
        if (expanded == NULL) return;
        size_t o = 0, col = 0;
        for (size_t j = 0; j < src_len; ++j) {
            size_t cells = shown_bytes(text[j], tab_n, &col);
            for (size_t k = 0; k < cells && o + 1 < need; ++k)
                expanded[o++] = text[j] == '\t' ? ' ' : text[j];
        }
        expanded[o] = '\0';
        if (L->n_text_bufs == L->cap_text_bufs) {
            size_t nc = L->cap_text_bufs ? L->cap_text_bufs * 2 : 8;
            char **g = (char **)realloc(L->text_bufs, nc * sizeof *g);
            if (g == NULL) { free(expanded); return; }
            L->text_bufs = g;
            L->cap_text_bufs = nc;
        }
        L->text_bufs[L->n_text_bufs++] = expanded;
        src = expanded;
        src_len = o;
    }

    content_font_ex(cr, size, bold, italic, x->family, x->webfont, x->localfont);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    s->probe_h = fe.height;
    double space_w = measure_slice(cr, " ", 1) + x->word_spacing;
    if (space_w < 0.0) space_w = 0.0;

    size_t i = 0, n = src_len;
    int is_pre = (s->white_space == CSS_WS_PRE || s->white_space == CSS_WS_PRE_WRAP ||
                  s->white_space == CSS_WS_PRE_LINE);
    /* Whitespace at the two ENDS of this run decides whether it is separated from
     * its neighbours on the line (spec/page_view.md "Colapso de espacio en el borde
     * entre runs"). Read from src, the same buffer the loop scans, so a tab-expanded
     * <pre> agrees with itself. */
    int starts_ws = (n > 0 && src[0] == ' ');
    int ends_ws   = (n > 0 && src[n - 1] == ' ');
    int first_word = 1;
    while (i < n) {
        if (is_pre) {
            /* The pen must advance on an OPEN line: open_line resets it to the line
             * start, so indenting first and opening after threw the indent away. */
            size_t k = i;
            while (k < n && src[k] == ' ') ++k;
            /* A run of preserved spaces alone (the indent of a highlighted code line,
             * `  <span>return</span>`) is content of the line too: it must open it,
             * or the next run's open_line put the pen back at the line start. */
            if (k > i) open_line(L, s);
            while (i < n && src[i] == ' ') { ++i; s->pen_x += space_w; }
            if (i >= n) break;
        } else {
            while (i < n && src[i] == ' ') ++i;
        }
        size_t ws = i;
        while (i < n && src[i] != ' ') ++i;
        size_t wl = i - ws;
        if (wl == 0) break;

        if (!s->line_open && s->nfloats > s->float_base && wl <= FLOW_WHOLE_MAX) {
            rc_frag lead = (rc_frag){ 0 };
            lead.text = src + ws; lead.len = wl;
            lead.transform = xform; lead.letter_spacing = x->letter_spacing;
            s->probe_w = styled_advance(cr, &lead);
        }
        open_line(L, s);
        s->probe_w = 0.0;
        /* An atom the flow already left is content of this line like a word is. */
        int line_has_frag = (L->nfrag > s->line_first) || s->line_atoms > 0;
        /* Words WITHIN one run were split on a real space, so they always separate.
         * The FIRST word only separates from the previous run when one of the two
         * sides actually carried whitespace -- that is the collapse rule, and it is
         * what keeps `<strong>bold</strong>,` from painting as `bold ,`. */
        int separate = line_has_frag && !is_pre;
        if (separate && first_word) separate = s->prev_ended_ws || (starts_ws && !atom_starts(L, s));
        /* Glued to the previous run's last word (`<a>Champiñón</a>,`): no break between them. */
        int glued = line_has_frag && !is_pre && first_word && !separate;
        if (glued && L->nfrag > s->line_first) {
            const rc_frag *pf = &L->frags[L->nfrag - 1];
            if (pf->repl != NULL || lbk_between(pf->text, pf->len, src + ws, wl, s->keep_all)) glued = 0;
        }
        int parted = line_has_frag && !is_pre && first_word && !separate && !glued;
        int may_break = (parted && !s->nowrap) ||
                        (separate && (first_word ? s->prev_ws_wraps || (starts_ws && !s->nowrap) : !s->nowrap));
        if (may_break) s->break_frag = L->nfrag;
        /* The space is a glyph of the run that wrote it. */
        double adv = !separate ? 0.0 : (first_word && s->prev_ended_ws) ? s->prev_space_w : space_w;
        first_word = 0;

        rc_frag probe = (rc_frag){ 0 };
        probe.text = src + ws; probe.len = wl;
        probe.transform = xform; probe.letter_spacing = x->letter_spacing;
        /* A word may wrap inside itself (CJK text, hyphens, slashes). */
        int wraps_in = !s->nowrap && !smallcaps && s->break_words != 1 && L->cr != NULL;
        double ww = 0.0;
        size_t cut = 0;
        if (wraps_in && wl > FLOW_WHOLE_MAX) {
            cut = fit_piece(cr, &probe, line_limit(s, content_w) - s->pen_x - adv, 0, s->keep_all, &ww);
        } else ww = smallcaps
            ? flow_smallcaps_word(cr, NULL, NULL, &fe, src + ws, wl, size, bold, italic,
                                  underline, strike, overline, color, href, node_id,
                                  block_id, x)
            : styled_advance(cr, &probe);

        /* A `nowrap` word that does not fit takes down the ones it cannot part from. */
        int held = s->nowrap && !may_break;
        int can_break = !held || (s->ibx_open == 0 && s->break_frag > s->line_first
                                  && s->break_frag < L->nfrag
                                  && L->nfrag - s->break_frag <= RC_GLUE_TAIL_MAX);
        if (glued && line_is_one_word(L, s, content_w)) can_break = 0;
        size_t rest = i;
        while (rest < n && src[rest] == ' ') ++rest;
        double tail_w = (rest == n) ? closing_side(s, block_id) : 0.0;
        double edge = s->pen_x + adv + ww + tail_w;
        if (s->nowrap) edge = atom_line_edge(L, s, edge);
        double over = edge - line_limit(s, content_w);
        if (wraps_in && over > 0.0 && cut == 0 && wl <= FLOW_WHOLE_MAX) {
            double pw;
            cut = fit_piece(cr, &probe, line_limit(s, content_w) - s->pen_x - adv, 0, s->keep_all, &pw);
            if (cut == wl) cut = 0;        /* the sum of its pieces rounds under the budget */
        }
        if (cut > 0 && cut < wl) {
            flow_piece(cr, L, s, th, &fe, src + ws, cut, adv, size, bold, italic, underline, strike, overline,
                       color, href, node_id, block_id, x);
            i = ws + cut;
            continue;
        }
        if (line_has_frag && can_break && over > (tail_w > 0.0 ? 0.01 : 0.0)) {
            /* Greedy (word-break:break-all, mode 1) splits the word into the space
             * left on THIS line. Last-resort (overflow-wrap:break-word, mode 2) does
             * not: it wraps the whole word to the next line (the else branch) and only
             * splits it there if it is wider than a whole line -- see the block below. */
            if (s->break_words == 1 && content_w > 0.0) {
                ibx_advance(L, s, adv);
                double budget = line_limit(s, content_w) - s->pen_x;
                size_t p = ws;
                double acc = 0.0;
                if (budget > 0.0) {
                    while (p < ws + wl) {
                        size_t clen = utf8_clen(src + p, (ws + wl) - p);
                        rc_frag cprobe = (rc_frag){ 0 };
                        cprobe.text = src + p; cprobe.len = clen;
                        cprobe.transform = xform; cprobe.letter_spacing = x->letter_spacing;
                        double cw = styled_advance(cr, &cprobe);
                        if (acc + cw > budget) break;
                        acc += cw; p += clen;
                    }
                }
                if (p > ws)
                    flow_emit_frag(L, s, &fe, src + ws, p - ws, acc, size, bold, italic,
                                   underline, strike, overline, color, href, node_id,
                                   block_id, x);
                break_line(L, s, th);
                size_t rem_start = p;
                while (rem_start < ws + wl) {
                    size_t chunk_start = rem_start;
                    double chunk_w = 0.0;
                    while (rem_start < ws + wl) {
                        size_t clen = utf8_clen(src + rem_start, (ws + wl) - rem_start);
                        rc_frag cprobe = (rc_frag){ 0 };
                        cprobe.text = src + rem_start; cprobe.len = clen;
                        cprobe.transform = xform; cprobe.letter_spacing = x->letter_spacing;
                        double cw = styled_advance(cr, &cprobe);
                        if (chunk_w + cw > line_limit(s, content_w) && rem_start > chunk_start) break;
                        chunk_w += cw; rem_start += clen;
                    }
                    flow_emit_frag(L, s, &fe, src + chunk_start, rem_start - chunk_start,
                                   chunk_w, size, bold, italic, underline, strike,
                                   overline, color, href, node_id, block_id, x);
                    if (rem_start < ws + wl) break_line(L, s, th);
                }
                continue;
            } else {
                /* A word glued to the previous run's tail is ONE unbreakable word with it
                 * (CSS Text 3 5.1: no soft wrap opportunity between them), so the line
                 * breaks at the last real opportunity and that tail goes down too.
                 * Breaking between them started a line with the comma that follows a link
                 * (es.wikipedia: "Reino Champiñón" / ", donde reside"). */
                rc_frag tail[RC_GLUE_TAIL_MAX];
                size_t ntail = 0;
                double gap = 0.0;
                if ((glued || held) && s->ibx_open == 0 && L->nfrag > s->line_first) {
                    size_t c = held ? s->break_frag : tail_word_start(L, s);
                    if (held) gap = adv;
                    else c = split_tail(cr, L, c, s->keep_all);
                    if (c > s->line_first && L->nfrag - c <= RC_GLUE_TAIL_MAX) {
                        ntail = L->nfrag - c;
                        memcpy(tail, &L->frags[c], ntail * sizeof tail[0]);
                        L->nfrag = c;
                    }
                }
                break_line(L, s, th);
                adv = 0.0;
                line_has_frag = 0;
                if (ntail > 0) {
                    double x0 = tail[0].x, start = s->pen_x;
                    for (size_t t = 0; t < ntail; ++t) {
                        rc_frag *nf = rc_add_frag(L);
                        if (nf == NULL) break;
                        *nf = tail[t];
                        nf->x = start + (tail[t].x - x0);
                    }
                    s->pen_x = start + (tail[ntail - 1].x + tail[ntail - 1].width - x0);
                    line_has_frag = 1;
                    adv = gap;
                }
            }
        }

        if (wraps_in && s->pen_x + adv + ww > line_limit(s, content_w)) {
            /* On the line it was given: the pieces that fit, or its first one when nothing can part it. */
            double pw;
            cut = fit_piece(cr, &probe, line_limit(s, content_w) - s->pen_x - adv, s->break_words == 0,
                            s->keep_all, &pw);
            if (cut > 0 && cut < wl) {
                flow_piece(cr, L, s, th, &fe, src + ws, cut, adv, size, bold, italic, underline, strike, overline,
                           color, href, node_id, block_id, x);
                i = ws + cut;
                continue;
            }
            if (wl > FLOW_WHOLE_MAX) ww = styled_advance(cr, &probe);
        }

        /* A line cut short to be seen is as long as ever to a min-content measure (Sizing 3 5.1). */
        if (s->nowrap && s->text_overflow == CSS_TO_ELLIPSIS && content_w > FLEX_MIN_MEASURE_W &&
            s->pen_x + adv + ww > line_limit(s, content_w)) {
            double ell_w = measure_slice(cr, FLOW_ELLIPSIS, sizeof FLOW_ELLIPSIS - 1);
            double budget = line_limit(s, content_w) - s->pen_x - adv - ell_w;
            ibx_advance(L, s, adv);
            size_t take = 0;
            double acc = 0.0;
            size_t p = ws;
            while (budget > 0.0 && p < ws + wl) {
                size_t clen = utf8_clen(src + p, (ws + wl) - p);
                rc_frag cprobe = (rc_frag){ 0 };
                cprobe.text = src + p; cprobe.len = clen;
                cprobe.transform = xform; cprobe.letter_spacing = x->letter_spacing;
                double cw = styled_advance(cr, &cprobe);
                if (acc + cw > budget) break;
                acc += cw; p += clen; take += clen;
            }
            if (take > 0)
                flow_emit_frag(L, s, &fe, src + ws, take, acc, size, bold, italic,
                               underline, strike, overline, color, href, node_id,
                               block_id, x);
            flow_emit_frag(L, s, &fe, FLOW_ELLIPSIS, sizeof FLOW_ELLIPSIS - 1, ell_w,
                           size, bold, italic, underline, strike, overline, color,
                           href, node_id, block_id, x);
            return;
        }

        int breaks = s->break_words == 2 ? content_w > FLEX_MIN_MEASURE_W : s->break_words != 0;
        if (breaks && !line_has_frag && ww > line_limit(s, content_w) && content_w > 0.0) {
            ibx_advance(L, s, adv);
            size_t p = ws;
            while (p < ws + wl) {
                size_t chunk_start = p;
                double chunk_w = 0.0;
                while (p < ws + wl) {
                    size_t clen = utf8_clen(src + p, (ws + wl) - p);
                    rc_frag cprobe = (rc_frag){ 0 };
                    cprobe.text = src + p; cprobe.len = clen;
                    cprobe.transform = xform; cprobe.letter_spacing = x->letter_spacing;
                    double cw = styled_advance(cr, &cprobe);
                    if (chunk_w + cw > line_limit(s, content_w) && p > chunk_start) break;
                    chunk_w += cw; p += clen;
                }
                flow_emit_frag(L, s, &fe, src + chunk_start, p - chunk_start, chunk_w,
                               size, bold, italic, underline, strike, overline, color,
                               href, node_id, block_id, x);
                if (p < ws + wl) break_line(L, s, th);
            }
            continue;
        }

        ibx_advance(L, s, adv);
        if (smallcaps)
            (void)flow_smallcaps_word(cr, L, s, &fe, src + ws, wl, size, bold, italic,
                                      underline, strike, overline, color, href, node_id,
                                      block_id, x);
        else
            flow_emit_frag(L, s, &fe, src + ws, wl, ww, size, bold, italic, underline,
                           strike, overline, color, href, node_id, block_id, x);
    }
    /* Hand the trailing-whitespace half of the collapse rule to the next run. A run
     * that emitted nothing (all whitespace) still passes its whitespace along, which
     * is what makes `<b>a</b> <i>b</i>` separate through the blank text node. */
    s->prev_ws_wraps = ends_ws && (!s->nowrap || (first_word && s->prev_ws_wraps));
    s->prev_ended_ws = ends_ws;
    s->prev_space_w = space_w;
}

/* Intrinsic display size (px) of an inline <svg> block, resolving the CSS/attr width
 * and height (carried in video_w/video_h) against the parsed viewBox. When only ONE
 * axis is authored, the other is derived from the viewBox's aspect ratio -- exactly
 * how a browser sizes a replaced element (image_display_size does the same for <img>).
 * Before this, an SVG sized by `height` alone fell back to the raw viewBox width (a
 * 1792-unit icon ballooned to the container) instead of height x aspect. */
void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h) {
    double sw = (b->video_w > 0) ? (double)b->video_w : 0.0;
    double sh = (b->video_h > 0) ? (double)b->video_h : 0.0;
    if (sw <= 0.0 || sh <= 0.0) {
        double iw = 0.0, ih = 0.0;
        sv_image *probe = (sv_image *)malloc(sizeof *probe);
        if (probe != NULL) {
            if (b->text != NULL
                && sv_parse(b->text, strlen(b->text), probe) == SV_OK) {
                iw = probe->width; ih = probe->height;
            }
            free(probe);
        }
        if (sw > 0.0 && sh <= 0.0) {
            sh = (iw > 0.0) ? sw * ih / iw : 0.0;   /* width given -> derive height */
        } else if (sh > 0.0 && sw <= 0.0) {
            sw = (ih > 0.0) ? sh * iw / ih : 0.0;   /* height given -> derive width */
        } else {
            if (sw <= 0.0) sw = iw;
            if (sh <= 0.0) sh = ih;
        }
    }
    if (sw <= 0.0) sw = SV_DEFAULT_W;
    if (sh <= 0.0) sh = SV_DEFAULT_H;
    *out_w = sw;
    *out_h = sh;
}

/* `height: auto` of an <svg>: the viewBox ratio derives it (-1 leaves that to svg_display_size), and
 * without one it is the default replaced height, 150 px (CSS 2.1 10.6.2; Firefox: 373 x 150). */
static int svg_auto_height(const rd_block *b) {
    int vb = 0;
    sv_image *probe = (sv_image *)malloc(sizeof *probe);
    if (probe != NULL && b->text != NULL && sv_parse(b->text, strlen(b->text), probe) == SV_OK)
        vb = probe->has_viewbox && probe->vb_w > 0.0 && probe->vb_h > 0.0;
    free(probe);
    return vb ? -1 : (int)SV_DEFAULT_H;
}

/* The px height of an <svg> whose `height` is a percentage (PV_SVG_H_IS_PCT), against the content
 * height of the nearest box with a resolved one; a percentage box in between scales it. An auto-height
 * box first makes it auto (CSS 2.1 10.5; svg_auto_height). The box an absolutely positioned wrapper got
 * in Stage 2f (bui_docflow) is resolved already, which is the case the worker could not size. */
int svg_pct_height(const rd_doc *doc, const rd_block *b) {
    double f = (double)PV_SVG_H_PCT_OF(b->video_h) / 1000.0;
    size_t nbox = rd_box_count(doc);
    int id = b->block_id;
    for (size_t guard = 0; id >= 0 && (size_t)id < nbox && guard < nbox; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d->box_h > 0) {
            double h = (double)d->box_h;
            if (d->box_sizing == CSS_BOXS_BORDER)
                h -= d->pad_t + d->pad_b + box_edge_px(d->bord_tw) + box_edge_px(d->bord_bw);
            return h > 0.0 ? (int)(f * h + 0.5) : svg_auto_height(b);
        }
        if (d->box_h_pct <= 0) break;
        f *= (double)d->box_h_pct / 1000.0;
        id = d->parent_id;
    }
    return svg_auto_height(b);
}

/* The size an inline <svg> takes in a column of avail_w px: a percentage width IS the used
 * width (CSS 2.1 10.3.2) and leaves a declared height alone; one declared in px, or given by a
 * declared height and the ratio, spills out of a narrower column unless its max-width says otherwise; any other one is kept inside. */
static void svg_display_size(const rd_block *b, double avail_w, double *out_w, double *out_h) {
    svg_intrinsic_size(b, out_w, out_h);
    if (avail_w <= 0.0 || *out_w <= 0.0) return;
    double used = (b->box_w_pct > 0) ? avail_w * (double)b->box_w_pct / 1000.0 : *out_w;
    if (b->box_w_pct <= 0) {
        double cap = avail_w;
        if (b->video_w > 0 || b->video_h > 0) cap = bx_width_cap(b->box_mw, b->box_mw_pct, avail_w);
        if (cap <= 0.0 || used <= cap) return;
        used = cap;
    }
    if (b->box_w_pct <= 0 || b->video_h <= 0) *out_h *= used / *out_w;
    *out_w = used;
}

/* A native form control (no author box of its own -- one with a box goes through the
 * box engine) is an inline-level atom of its line, like an <img> (HTML Rendering
 * 15.5: input/button/select are inline-block). Invisible and structural controls
 * (hidden, the submit proxy of a <button>) never are. */
static int input_inline_eligible(const rd_block *b) {
    if (b->kind != RD_INPUT || b->own_box_id >= 0) return 0;
    if (rd_input_invisible(b->input_type)) return 0;
    switch (b->input_type) {
        case PV_IN_SUBMIT_BOX: case PV_IN_PROGRESS:
        case PV_IN_METER: case PV_IN_RANGE:
            return 0;
        default:
            return 1;
    }
}

/* A checkbox or radio with no label of its own: only the mark, standing on the baseline. */
static int bare_tick(const rd_block *b) {
    return (b->input_type == PV_IN_CHECKBOX || b->input_type == PV_IN_RADIO) &&
           (b->text == NULL || b->text[0] == '\0');
}

static double control_height(const rd_doc *doc, const rd_block *b, const cairo_font_extents_t *fe, double pad_y) {
    if (b->input_type == PV_IN_COLOR) {      /* the swatch fills the content box */
        const pv_box_def *d = (b->own_box_id >= 0) ? rd_box_at(doc, (size_t)b->own_box_id) : NULL;
        if (d == NULL || d->box_h <= 0) return UI_COLOR_H;
        double h = d->box_h - box_edge_px(d->bord_tw) - box_edge_px(d->bord_bw) - box_pad_px(d->pad_t, 0, 0.0)
                   - box_pad_px(d->pad_b, 0, 0.0);
        return (h > 2.0) ? h : 2.0;
    }
    return bare_tick(b) ? UI_TICK_SIZE : field_text_height(b, fe->ascent + fe->descent) + 2.0 * pad_y;
}

/* The size of a native control in its line: the same widths draw_input_row paints
 * and the field height the row path uses. */
static int input_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b,
                             double avail_w, double *out_w, double *out_h) {
    if (cr == NULL) return 0;
    control_font(cr, th, b);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    double wv = control_content_width(cr, w, b, avail_w);
    if (wv <= 0.0) return 0;
    *out_w = wv;
    double ppx, ppy;
    control_pad(w, b, &ppx, &ppy);
    *out_h = control_height(w->doc, b, &fe, ppy);
    return 1;
}

int is_picture(const rd_block *b) { return b->kind == RD_IMAGE || b->kind == RD_SVG || b->kind == RD_VIDEO; }

static int replaced_inline_size(cairo_t *cr, const browser_window *w, const ui_theme *th,
                                const rd_block *b, double avail_w,
                                double *out_w, double *out_h) {
    if (b->kind == RD_INPUT) return input_inline_size(cr, w, th, b, avail_w, out_w, out_h);
    if (b->kind == RD_VIDEO) { video_display_size(w, b, avail_w, out_w, out_h); return 1; }
    if (b->kind == RD_SVG) {
        double sw, sh;
        svg_display_size(b, avail_w, &sw, &sh);
        if (sw <= 0.0 || sh <= 0.0) return 0;
        *out_w = sw; *out_h = sh;
        return 1;
    }
    if (b->kind == RD_IMAGE) {
        double dw, dh;
        if (!image_display_size(w, b, avail_w, &dw, &dh) &&
            !placeholder_display_size(w->doc, b, avail_w, &dw, &dh)) return 0;
        if (dw <= 0.0 || dh <= 0.0) return 0;
        *out_w = dw; *out_h = dh;
        return 1;
    }
    return 0;
}

/* True when a replaced block is INLINE-LEVEL content of the line already being
 * built, rather than a block of its own.
 *
 * The signal is structural, not a size threshold: `block_break` is exactly the
 * marker page_view sets when a block-level box starts. A replaced element that
 * arrives WITHOUT it appeared between two text runs of the same block -- which
 * is the definition of an atomic inline in an inline formatting context (CSS
 * 2.1 9.2.2). `<p>text <img> text</p>` flows; `<div><img></div>` still gets its
 * own row, because there the image opens the block. */
int replaced_is_inline_level(const rc_state *s, const rd_block *b) {
    if (!is_picture(b) && !input_inline_eligible(b)) return 0;
    if (b->block_break) return 0;
    return s->line_open;
}

/* The box a line-opening replaced element shares with the run that follows it on the line: the
 * mate's, or the one around the atom the mate is in (`<input><button>Go</button>`: the button opens
 * after the field, not around it). *align gets the line's text-align. */
int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align) {
    *align = rd_at(doc, mate)->text_align;
    int id = rd_at(doc, mate)->block_id, found = id;
    for (int guard = 0; id >= 0 && id != b->block_id && guard < RC_BOX_STACK_MAX; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (d->display == CSS_DISP_INLINE_BLOCK) { found = d->parent_id; *align = d->line_align; }
        id = d->parent_id;
    }
    return found;
}

/* True when the run is an inline-block's content, below the box `outside`. */
static int run_in_atom(const rd_doc *doc, const rd_block *n, int outside) {
    int id = n->block_id;
    for (int guard = 0; id >= 0 && id != outside && guard < RC_BOX_STACK_MAX; ++guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) return 0;
        if (d->display == CSS_DISP_INLINE_BLOCK) return 1;
        id = d->parent_id;
    }
    return 0;
}

static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end);

/* Whether run i starts a line of its own: a block break, or the first run of a flex/grid item or
 * table cell (only the first cell of a row carries a break). */
static int run_opens_block(const rd_doc *doc, size_t i) {
    const rd_block *b = rd_at(doc, i);
    if (b->block_break) return 1;
    if (i == 0 || b->cont_id < 0) return 0;
    const rd_block *p = rd_at(doc, i - 1);
    return p->cont_id != b->cont_id || p->cont_item != b->cont_item;
}

/* The same atomic inline when it OPENS its block's first line: a replaced element
 * whose next in-flow run continues the same line (no block break, same float and
 * container). A 16px avatar before " via author" is one line in every browser;
 * treating it as the block's own row put the text below it. Since tanda 42 the
 * next run may also be a replaced element without its own break: consecutive
 * atomic inlines (`<img><img><img>`, collapsing blanks skipped) share one line
 * and wrap like words (CSS 2.1 9.2.2) instead of stacking one row each. Returns
 * that next run's index, or 0 when the element is not followed by inline flow. */
size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end) {
    const rd_block *b = rd_at(doc, i);
    if (!is_picture(b) && !input_inline_eligible(b)) return 0;
    return line_mate_of(doc, i, end);
}

/* The box of author-styled control i of a nested flow when it is an atom of a line with other
 * content (the line already open, or the one it opens), or -1: alone it is its own box. */
int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end) {
    const rd_block *b = rd_at(doc, i);
    int box = control_atom_box(doc, b);
    if (box < 0) return -1;
    if (run_opens_block(doc, i)) return (line_mate_of(doc, i, end) > 0) ? box : -1;
    return s->line_open ? box : -1;
}

static size_t line_mate_of(const rd_doc *doc, size_t i, size_t end) {
    const rd_block *b = rd_at(doc, i);
    if (!run_opens_block(doc, i)) return 0;
    if (end > rd_count(doc)) end = rd_count(doc);
    for (size_t k = i + 1; k < end; ++k) {
        const rd_block *n = rd_at(doc, k);
        if (block_leaves_flow(doc, n)) continue;
        if (n->kind == RD_INPUT && rd_input_invisible(n->input_type)) continue;
        if (n->block_break) return 0;
        if (n->kind == RD_PARAGRAPH || n->kind == RD_LINK) {
            if (n->float_id != b->float_id || n->cont_id != b->cont_id || n->cont_item != b->cont_item) return 0;
            /* Collapsible white space alone does not make a line: keep looking. */
            int blank = 1;
            for (const char *t = n->text; t != NULL && *t != '\0' && blank; ++t)
                if (*t != ' ' && *t != '\t' && *t != '\n' && *t != '\r') blank = 0;
            /* ...unless it is an empty atom, or sits in one (the icon of a button). */
            if (blank && !run_in_atom(doc, n, b->block_id)) continue;
            return k;
        }
        if (is_picture(n) || input_inline_eligible(n) ||
            control_atom_box(doc, n) >= 0) {
            if (n->float_id != b->float_id || n->cont_id != b->cont_id || n->cont_item != b->cont_item) return 0;
            return k;
        }
        return 0;
    }
    return 0;
}

/* Places an inline-level replaced element inside the open line as an atomic
 * inline: it advances the pen like a word, and raises the line's ascent so the
 * line box grows to hold it (CSS 2.1 10.8 -- the line box is as tall as its
 * tallest inline box). An element that does not fit wraps to the next line, the
 * same way a word does; it never silently overflows.
 *
 * Returns 1 when it took the block. */
int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th,
                                 const browser_window *w, const rd_block *b,
                                 double content_w) {
    /* The line runs to the right edge of the box open now, whose content width is what a percentage
     * and the fit measure against (CSS 2.1 10.3.2). */
    double cb_l = s->indent_px, cb_w = content_w - s->indent_px;
    if (s->box_depth > 0) rc_box_context(s, content_w, &cb_l, &cb_w);
    double avail = cb_l + cb_w - s->indent_px;
    if (avail < 1.0) avail = 1.0;
    if (cb_w < 1.0) cb_w = 1.0;
    double rw, rh;
    /* An image atom occupies its MARGIN box: the picture plus its own margin,
     * border and padding (replaced_edges; a % edge resolves against nothing
     * inline, here and at paint alike). */
    repl_edges ed = (b->kind != RD_INPUT) ? replaced_edges(w->doc, b, 0.0)
                                          : replaced_edges(NULL, b, 0.0);
    double avail_in = repl_avail(w->doc, b, &ed, cb_w, s->flexed_repl == b || repl_is_oof_root(w->doc, b));
    if (!replaced_inline_size(cr, w, th, b, avail_in, &rw, &rh)) return 0;
    rw += repl_edges_x(&ed);
    rh += repl_edges_y(&ed);
    /* A control with its own box fills that box's declared width. */
    const rc_ibox *own = (s->ibx_open > 0 && b->kind == RD_INPUT &&
                          s->ibx[s->ibx_open - 1].id == b->own_box_id)
                       ? &s->ibx[s->ibx_open - 1] : NULL;
    if (own != NULL && own->min_w > 0.0 &&
        (rw < own->min_w || def_declared_width(own->def, avail) > 0.0)) rw = own->min_w;
    open_line(L, s);   /* no-op mid-line; opens it when the element starts one */

    /* The collapsible space the previous run ended with separates it from the
     * atom, exactly as it would separate the next word ("Name: <input>"). */
    if (cr != NULL && L->nfrag > s->line_first && s->prev_ended_ws) {
        content_font(cr, th->body_font, 0, 0, CSS_FF_UNSET, 0);
        s->pen_x += measure_slice(cr, " ", 1);
    }
    s->prev_ended_ws = 0;
    /* Wrap like a word when the rest of the line cannot hold it. */
    if (own == NULL && s->pen_x > 0.0 && s->pen_x + rw > avail) {
        flush_line(L, s, th);
        open_line(L, s);
    }
    rc_frag *f = rc_add_frag(L);
    if (f == NULL) return 0;
    f->x = s->pen_x;
    f->width = rw;
    f->font_size = th->body_font;
    f->color = th->text;
    f->bg_rgb = -1;
    f->node_id = b->node_id;
    f->block_id = b->block_id;
    f->opacity = -1;
    f->shadow_color = -1;
    f->deco_color = -1;
    f->deco_thick = -1;
    f->repl = b;
    f->repl_w = rw;
    f->repl_h = rh;
    /* A form control's baseline is the text inside it (CSS 2.1 10.8.1 for an
     * inline-block: its last line box), so it rises only its padding + ascent
     * above the line's baseline and hangs the rest below. */
    double rasc = rh;
    if (b->kind == RD_INPUT && cr != NULL) {
        double cpx, cpy;
        control_pad(w, b, &cpx, &cpy);
        control_font(cr, th, b);
        cairo_font_extents_t cfe;
        cairo_font_extents(cr, &cfe);
        /* A textarea stands on its last row. */
        rasc = bare_tick(b) ? rh : (b->input_type == PV_IN_TEXTAREA) ? rh - cpy - cfe.descent : cpy + cfe.ascent;
        if (rasc > rh) rasc = rh;
        f->repl_asc = rasc;
    } else if (b->valign != 0) {
        rasc = repl_ascent(b, rh, b->font_scale > 0 && b->font_abs
                                  ? th->body_font * (double)b->font_scale / CSS_FONT_ONE : th->body_font);
        f->repl_asc = rasc;
    }
    if (rh - rasc > s->line_desc) s->line_desc = rh - rasc;
    f->hidden = pv_content_hidden(s->hidden_from != 0, b->visibility);
    if (s->line_first == L->nfrag - 1) { s->line_bg = -1; s->line_bg_mixed = 0; }
    else if (s->line_bg != -1) s->line_bg_mixed = 1;

    s->pen_x += rw;
    /* The atom holding it takes its baseline from this line (CSS 2.1 10.8.1). */
    for (int o = s->ibx_open, guard = 0; o > 0 && guard < RC_IBOX_MAX; o = s->ibx[o - 1].parent, ++guard) {
        rc_ibox *ib = &s->ibx[o - 1];
        if (ib->def == NULL || ib->def->display != CSS_DISP_INLINE_BLOCK) continue;
        if (rasc > ib->max_asc) ib->max_asc = rasc;
        if (rh - rasc > ib->max_desc) ib->max_desc = rh - rasc;
    }
    /* An atomic inline sits on the baseline, so its whole height is ascent. */
    if (rasc > s->line_asc) s->line_asc = rasc;
    line_note_box(s, rasc, 0.0, 0.0);
    return 1;
}

/* Flows one text/link/notice block into L at content_w using state s. The caller
 * sets s->bg_rgb (the block's author background, or -1) beforehand; the foreground
 * color and link/heading styling are derived here. */
/* Replaced/atomic blocks (image, inline SVG, form control, video) emit ONE special
 * row sized to the element rather than flowing as text. The top-level layout loop and
 * the flex/grid item flow (layout_container) share this so a replaced element inside a
 * flex column paints exactly as one at top level -- before extraction it only ran at
 * top level, so an <img>/<select> that became flex content (its cont_id now keeps it
 * inside the container's run) produced a zero-width text placeholder and vanished.
 * Returns 1 when it emitted the row (caller advances), 0 for a normal text block. */
/* The box an unavailable replaced element gets from its own CSS: a definite width
 * plus an aspect-ratio (CSS Sizing 4 section 4). The two inputs live on the
 * element's own pv_box_def -- css_has_boxdeco already makes an aspect-ratio generate
 * a box, so nothing new has to cross the IPC codec. The RULE is bx_replaced_box,
 * pure and unit-tested; this only fetches its inputs. */
static int css_replaced_box(const rd_doc *doc, const rd_block *b, double avail_w,
                            double *dw, double *dh) {
    if (b->own_box_id < 0 || image_is_alt_text(b)) return 0;
    const pv_box_def *d = rd_box_at(doc, (size_t)b->own_box_id);
    if (d == NULL) return 0;
    return bx_replaced_box(d->box_w, d->box_w_pct, d->aspect_num, d->aspect_den,
                           avail_w, dw, dh);
}

/* position:relative on an image (CSS 2.1 9.4.3): the picture moves, the flow keeps its place. Its own
 * box never opens in the flow (own_box_id), so the shift is applied to what paints it: the row, or the
 * fragment of an inline picture. The containing block is the box the image sits in. */
void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w) {
    if (doc == NULL || rd_box_count(doc) == 0) return;
    int last_id = -1;                      /* consecutive images usually share their parent box */
    double cb_w = content_w, cb_h = 0.0;
    for (size_t r = 0; r < L->nrow; ++r) {
        rc_row *row = &L->rows[r];
        size_t n = (row->kind == RC_IMAGE || row->kind == RC_SVG || row->kind == RC_VIDEO) ? 1 : (row->kind == RC_TEXT) ? row->count : 0;
        for (size_t k = 0; k < n; ++k) {
            rc_frag *f = (row->kind == RC_TEXT) ? &L->frags[row->first + k] : NULL;
            const rd_block *b = (f != NULL) ? f->repl : row->blk;
            if (b == NULL || !is_picture(b) || b->own_box_id < 0) continue;
            const pv_box_def *d = rd_box_at(doc, (size_t)b->own_box_id);
            if (d == NULL || d->position != BT_POS_RELATIVE) continue;
            if (b->block_id != last_id) {
                last_id = b->block_id;
                cb_w = content_w;
                cb_h = 0.0;
                for (size_t i = 0; b->block_id >= 0 && i < L->nbox; ++i) {
                    const rc_box *x = &L->boxes[i];
                    if (x->block_id != b->block_id) continue;
                    cb_w = x->w - box_edge_px(x->bord_lw) - box_edge_px(x->bord_rw);
                    cb_h = (double)x->box_h;
                    break;
                }
            }
            double dx = bx_rel_shift(d->inset_left, d->inset_left_pct, d->inset_right, d->inset_right_pct, cb_w);
            double dy = bx_rel_shift(d->inset_top, d->inset_top_pct, d->inset_bottom, d->inset_bottom_pct, cb_h);
            if (f != NULL) { f->x += dx; f->repl_dy = dy; }
            else { row->x_off += dx; row->top += dy; }
        }
    }
}

static int emit_replaced_row_at(cairo_t *cr, const browser_window *w, rc_layout *L,
                             rc_state *s, const ui_theme *th, const rd_block *b,
                             double content_w, const rd_doc *doc) {
    if (b->kind == RD_INPUT) {
        control_font(cr, th, b);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        double ppx, ppy;
        control_pad(w, b, &ppx, &ppy);
        double h = control_height(w->doc, b, &fe, ppy);
        double top = s->cur_top + s->pending_gap;
        s->pending_gap = 0;
        rc_row *r = rc_add_row(L);
        if (r != NULL) {
            r->kind = RC_INPUT; r->top = top; r->height = h; r->ascent = fe.ascent;
            r->first = 0; r->count = 0; r->banner = 0; r->bg_rgb = -1; r->x_off = 0.0;
            r->align = 0; r->blk = b; r->hidden = pv_content_hidden(s->hidden_from != 0, b->visibility);
            r->bg_w = content_w;   /* the column width; the translation pass adds x_off */
        }
        s->cur_top = top + h;
        return 1;
    }
    int resolved = s->flexed_repl == b || repl_is_oof_root(doc, b);   /* its % width is the column's already */
    if (b->kind == RD_SVG) {
        double sw, sh;
        repl_edges ed = replaced_edges(doc, b, content_w);
        double avail = content_w - repl_edges_x(&ed);
        rd_block sized = *b;   /* a percentage height resolved against the box it lays out in */
        if (PV_SVG_H_IS_PCT(b->video_h)) sized.video_h = svg_pct_height(doc, b);
        svg_display_size(&sized, repl_avail(doc, b, &ed, content_w, resolved), &sw, &sh);
        double top = s->cur_top + s->pending_gap;
        s->pending_gap = 0;
        rc_row *r = rc_add_row(L);
        if (r != NULL) {
            r->kind = RC_SVG; r->top = top; r->height = sh + repl_edges_y(&ed); r->ascent = r->height;
            r->first = 0; r->count = 0; r->banner = 0; r->bg_rgb = -1;
            /* The parent's text-align places it in its COLUMN, known here and not at
             * paint time (an icon button that is a flex item). */
            r->x_off = repl_row_shift(doc, b, avail - sw);
            r->align = 0; r->blk = b;
            r->hidden = pv_content_hidden(s->hidden_from != 0, b->visibility);
            r->bg_w = sw + repl_edges_x(&ed);
        }
        s->cur_top = top + sh + repl_edges_y(&ed);
        return 1;
    }
    if (b->kind == RD_IMAGE) {
        content_font(cr, th->body_font, 0, 0, CSS_FF_UNSET, 0);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        double dw, dh;
        repl_edges ed = replaced_edges(doc, b, content_w);
        double box_w = repl_avail(doc, b, &ed, content_w, resolved);
        /* A decoded image sizes the row to its blit; an unavailable image with a
         * declared intrinsic size reserves that box (broken-image parity); one sized
         * only by CSS -- a definite width plus an aspect-ratio, which is how every
         * responsive thumbnail is written -- reserves the box that ratio gives it;
         * anything else falls back to a one-line labelled bar.
         *
         * The CSS case matters because it is Freedom's DEFAULT: images are off, and a
         * third-party thumbnail stays blocked even when they are on. Without it a
         * blocked tile collapsed to text height and its `alt` reflowed the card,
         * so a four-across catalogue grid grew to several times its real height. */
        double h;
        if (image_display_size(w, b, box_w, &dw, &dh) ||
            placeholder_display_size(doc, b, box_w, &dw, &dh) ||
            css_replaced_box(doc, b, box_w, &dw, &dh)) {
            h = dh + repl_edges_y(&ed);
        } else {
            h = fe.height + repl_edges_y(&ed);
        }
        double top = s->cur_top + s->pending_gap;
        s->pending_gap = 0;
        rc_row *r = rc_add_row(L);
        if (r != NULL) {
            r->flexed = resolved;
            r->kind = RC_IMAGE; r->top = top; r->height = h; r->ascent = fe.ascent;
            r->first = 0; r->count = 0; r->banner = 0; r->bg_rgb = -1; r->x_off = 0.0;
            r->align = 0; r->blk = b; r->hidden = pv_content_hidden(s->hidden_from != 0, b->visibility);
            r->bg_w = content_w;   /* the column width; the translation pass adds x_off */
        }
        s->cur_top = top + h;
        return 1;
    }
    if (b->kind == RD_VIDEO) {
        repl_edges ed = replaced_edges(doc, b, content_w);
        double dw, dh;
        video_display_size(w, b, content_w - repl_edges_x(&ed), &dw, &dh);
        double vh = dh + repl_edges_y(&ed);
        double top = s->cur_top + s->pending_gap;
        s->pending_gap = 0;
        rc_row *r = rc_add_row(L);
        if (r != NULL) {
            r->kind = RC_VIDEO; r->top = top; r->height = vh; r->ascent = vh;
            r->first = 0; r->count = 0; r->banner = 0; r->bg_rgb = -1; r->x_off = 0.0;
            r->align = 0; r->blk = b; r->hidden = pv_content_hidden(s->hidden_from != 0, b->visibility);
            r->bg_w = content_w;
        }
        s->cur_top = top + vh;
        return 1;
    }
    return 0;
}

int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down) {
    if (cr == NULL || b->img_strut != 1) return 0;
    double size = th->body_font;
    if (b->font_scale > 0) size = size * (double)b->font_scale / CSS_FONT_ONE;
    content_font_ex(cr, size, 0, 0, b->font_family, b->fontface, tsh_local_handle(b->font_list));
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    double lead = (b->line_scale > 0) ? (bx_line_height_px(b->line_scale, size) - fe.ascent - fe.descent) / 2.0 : 0.0;
    *up = fe.ascent + lead;
    *down = fe.descent + lead;
    return 1;
}

/* The room the strut of its line leaves over and under a lone inline picture h px tall (CSS 2.1 10.8.1): its
 * block's font and line-height reach past the picture, which stands on the baseline or is raised off it. */
static int lone_strut(cairo_t *cr, const ui_theme *th, const rd_block *b, double h, double *above, double *below) {
    double up = 0.0, down = 0.0, drop = 0.0;
    if (!strut_extents(cr, th, b, &up, &down)) return 0;
    if (b->valign == CSS_VA_TOP || b->valign == CSS_VA_BOTTOM) {
        double room = fmax(0.0, up + down - h);
        *above = (b->valign == CSS_VA_BOTTOM) ? room : 0.0;
        *below = room - *above;
        return 1;
    }
    if (b->valign == CSS_VA_MIDDLE) {
        cairo_text_extents_t xe;
        cairo_text_extents(cr, "x", &xe);
        drop = (h + xe.y_bearing) / 2.0;
    } else if (b->valign != CSS_VA_UNSET && b->valign != CSS_VA_BASELINE) {
        return 0;
    }
    *above = fmax(0.0, up - (h - drop));     /* drop: how far its bottom edge is under the baseline */
    *below = fmax(0.0, down - drop);
    return 1;
}

/* Lays a replaced element out as a row of its own. Inside an open box it is sized against
 * that box's content width (an img{width:100%} in a card is the card's width) and placed at
 * its content edge, exactly as text rows are through s->indent_px; with no open box both are
 * the caller's column. Returns 1 when it took the block. */
int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L,
                      rc_state *s, const ui_theme *th, const rd_block *b,
                      double content_w, const rd_doc *doc) {
    double left = 0.0, width = content_w;
    if (s->box_depth > 0) rc_box_context(s, content_w, &left, &width);
    size_t before = L->nrow;
    repl_edges ed = replaced_edges(doc, b, width);
    const double gap = s->pending_gap;
    const int block = b->img_strut == PV_STRUT_BLOCK;
    if (block) {   /* the row holds its margins: only what they add to the neighbours' moves it */
        double mt = ed.mt + ed.pull_t;
        s->pending_gap = (collapse_into_parent(L, s, mt) ? 0.0 : bf_collapse(gap, mt)) - ed.mt;
    } else {
        s->pending_gap += ed.pull_t;
    }
    if (!emit_replaced_row_at(cr, w, L, s, th, b, width, doc)) {
        s->pending_gap = gap;
        return 0;
    }
    if (block) {
        s->cur_top -= ed.mb;
        s->prev_bottom = bf_collapse(s->prev_bottom, ed.mb + ed.pull_b);
    } else {
        s->cur_top += ed.pull_b;
    }
    double above, below;
    if (L->nrow > before && lone_strut(cr, th, b, L->rows[L->nrow - 1].height, &above, &below)) {
        L->rows[L->nrow - 1].top += above;
        s->cur_top += above + below;
    }
    if (L->nrow > before) L->rows[L->nrow - 1].x_off += left;
    return 1;
}

/* The text style a block's text is drawn in: the UA style of its kind, the
 * author colour (unless the theme is forced) and the author font-size. An
 * ABSOLUTE size (px/pt/rem/viewport/keyword) REPLACES the block's base size --
 * the user-agent heading scale is discarded, exactly as a real cascade discards
 * it when the author sets the property; multiplying it instead rendered every
 * author-styled <h1> at double size. A RELATIVE size (em/%) still scales the
 * base, which is what an inline inside a heading needs. render_doc already gated
 * both behind caps.css (0 when off). spec/css.md "font-size: absolute vs
 * relative". */
void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b,
                             double *size, int *bold, int *italic, int *underline,
                             ui_rgb *color) {
    block_style(th, b, size, bold, italic, underline, color);
    if (!w->force_theme && b->fg_rgb >= 0) *color = rgb_from_packed(b->fg_rgb);
    if (b->font_scale > 0) {
        double base = b->font_abs ? th->body_font : *size;
        *size = base * (double)b->font_scale / CSS_FONT_ONE;
    }
}

/* The three markers a UA draws as shapes (CSS Lists 3 6.1), whatever the glyphs of the font. */
static int bullet_of(const char *t, size_t n) {
    static const char *const G[3] = { "\xE2\x80\xA2 ", "\xE2\x97\xA6 ", "\xE2\x96\xAA " };
    for (int k = 0; k < 3; ++k) if (n == strlen(G[k]) && memcmp(t, G[k], n) == 0) return k + 1;
    return 0;
}

/* The marker of an outside list item: a fragment ending where the item's first line starts, that the inline
 * boxes open there do not hold. Returns the bytes of b->text it took. */
static size_t hang_marker(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double size,
                          int bold, int italic, ui_rgb color, const rc_ext *x) {
    size_t ml = b->marker_len > 0 ? (size_t)b->marker_len : 0;
    if (ml == 0 || cr == NULL || strlen(b->text) < ml) return 0;
    if (b->marker_rgb >= 0) color = rgb_from_packed(b->marker_rgb);
    else if (b->kind == RD_LINK) color = th->text;
    content_font_ex(cr, size, bold, italic, x->family, x->webfont, x->localfont);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    const int bullet = bullet_of(b->text, ml);
    double mw = bullet ? size * (UI_BULLET_CENTRE + UI_BULLET_SIZE / 2.0) : measure_slice(cr, b->text, ml);
    open_line(L, s);
    const size_t f0 = L->nfrag;
    double pen = s->pen_x;
    s->pen_x -= mw;
    int bg = s->bg_rgb;
    if (s->bg_inline) s->bg_rgb = -1;
    for (int o = 0; o < s->n_ibx; ++o) if (s->ibx[o].frag0 == L->nfrag) ++s->ibx[o].frag0;
    flow_emit_frag(L, s, &fe, b->text, ml, mw, size, bold, italic, 0, 0, 0, color, NULL,
                   b->node_id, b->block_id, x);
    if (L->nfrag > f0) L->frags[f0].bullet = bullet;
    s->bg_rgb = bg;
    s->pen_x = pen;
    s->prev_ended_ws = 0;
    return ml;
}

/* The opacity an inline element without a box puts on a run. That of a box is its group's
 * (bui_fade.c): counted here too, `opacity: .5` text came out at a quarter. */
static int run_inline_opacity(const rd_doc *doc, const rd_block *b) {
    const pv_box_def *d = (doc != NULL && b->block_id >= 0) ? rd_box_at(doc, (size_t)b->block_id) : NULL;
    for (size_t guard = 0; d != NULL && d->opacity < 0 && guard < rd_box_count(doc); ++guard)
        d = (d->parent_id >= 0) ? rd_box_at(doc, (size_t)d->parent_id) : NULL;
    return (d != NULL && d->opacity == b->opacity) ? -1 : b->opacity;
}

void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L,
                            rc_state *s, const ui_theme *th, const rd_block *b,
                            double content_w) {
    double size; int bold, italic, underline; ui_rgb color;
    block_text_style(w, th, b, &size, &bold, &italic, &underline, &color);
    /* Author text-align travels on the rows this block flushes (paint centers/right-
     * aligns each line); render_doc gated it behind caps.css (0 when off). */
    if (!valign_in_atom(s)) s->align = b->text_align;   /* inside an atom it is the atom's */
    s->line_scale = b->line_scale;
    /* Author text-decoration overrides the base underline (e.g. `a {text-decoration:
     * none}` drops the link underline) and adds line-through/overline. -1 means the
     * author set none (render_doc gated it off, or no rule), so the base style stands. */
    int strike = 0, overline = 0;
    if (b->text_decoration != -1) {
        underline = (b->text_decoration & CSS_DECO_UNDERLINE) ? 1 : 0;
        strike    = (b->text_decoration & CSS_DECO_LINE_THROUGH) ? 1 : 0;
        overline  = (b->text_decoration & CSS_DECO_OVERLINE) ? 1 : 0;
    }
    const char *href = (b->kind == RD_LINK) ? b->href : NULL;

    /* Author text-presentation extensions (gated by caps.css upstream; no-effect
     * defaults otherwise). vertical-align sub/super shrinks the run and shifts its
     * baseline; text-indent applies to the first line this block opens; white-space
     * nowrap/pre suppresses wrapping. */
    rc_ext x = (rc_ext){ 0 };
    x.family = b->font_family;
    /* A page that declares no font family at all gets the browser's default
     * font, which in Firefox is a SERIF face (the `standard` font, Times-like).
     * Only under author CSS: with it off the page is the reader's plain text and
     * keeps the theme's sans. */
    if (x.family == CSS_FF_UNSET && w->doc != NULL && w->doc->author_css && !w->force_theme)
        x.family = CSS_FF_SERIF;
    x.webfont = b->fontface;
    /* Named LOCAL family (spec/text_shape.md section 7): resolved through
     * fontconfig on the trusted side, cached per list; 0 keeps the bucket. */
    x.localfont = tsh_local_handle(b->font_list);
    x.transform = b->text_transform;
    x.letter_spacing = (b->letter_spacing != PV_LEN_UNSET) ? (double)b->letter_spacing / CSS_SPACING_ONE : 0.0;
    x.word_spacing = (b->word_spacing != PV_LEN_UNSET) ? (double)b->word_spacing / CSS_SPACING_ONE : 0.0;
    x.shadow_dx = b->shadow_dx; x.shadow_dy = b->shadow_dy; x.shadow_color = b->shadow_color;
    x.opacity = run_inline_opacity(w->doc, b);
    /* The text colour's own alpha (transparency in bits 24..30, css_values)
     * multiplies the run's opacity; gradient-clipped text paints its fill
     * instead of the colour, so its alpha does not apply there. */
    if (!w->force_theme && b->fg_rgb >= 0 && b->grad_text_n == 0) {
        int t7 = (b->fg_rgb >> 24) & 0x7f;
        if (t7 > 0) {
            double base = (x.opacity >= 0 && x.opacity <= 100) ? (double)x.opacity : 100.0;
            x.opacity = (int)lround(base * (double)(127 - t7) / 127.0);
        }
    }
    /* Author text-decoration sub-properties: -1/0/UNSET already set by the
     * (rc_ext){ 0 } init, just lift from the block. */
    x.deco_color = b->text_decoration_color;
    x.deco_style = b->text_decoration_style;
    x.deco_thick = b->text_decoration_thickness;
    x.deco_ul_off = b->text_underline_offset;
    /* 2026-07-10 text-extension batch. */
    x.tab_size = b->tab_size;
    x.direction = b->direction;
    x.font_variant = b->font_variant;
    x.list_style_pos = b->list_style_pos;
    x.visibility = b->visibility;
    /* Gradient text (2026-07-19). */
    x.grad_n = b->grad_text_n;
    x.grad_angle = b->grad_text_angle;
    for (int gt = 0; gt < 4; ++gt) x.grad_c[gt] = b->grad_text_c[gt];
    x.rel_dx = (double)b->rel_dx / 10.0;
    x.rel_dy = (double)b->rel_dy / 10.0;
    if (cr != NULL && b->strut_fs > 0) {
        int own = b->strut_family == PV_STRUT_OWN_FONT;
        double ss = th->body_font * (double)b->strut_fs / CSS_FONT_ONE;
        cairo_font_extents_t fe;
        content_font_ex(cr, ss, 0, 0, own ? x.family : b->strut_family, own ? x.webfont : b->strut_face,
                        own ? x.localfont : 0);
        cairo_font_extents(cr, &fe);
        double gap = fe.height - fe.ascent - fe.descent;
        x.strut_asc = fe.ascent + (gap > 0.0 ? gap / 2.0 : 0.0);
        x.strut_desc = fe.descent + (gap > 0.0 ? gap / 2.0 : 0.0);
        x.strut_lead = b->strut_lh > 0 ? bx_line_height_px(b->strut_lh, ss) : 0.0;
    }
    if (PV_IS_RAISE(b->valign)) x.valign_dy = -PV_RAISE_PX(b->valign);
    else if (b->valign == PV_VALIGN_LINE_TOP || b->valign == PV_VALIGN_LINE_BOTTOM)
        x.valign_edge = (b->valign == PV_VALIGN_LINE_TOP) ? 1 : 2;

    s->nowrap = (b->white_space == CSS_WS_NOWRAP || b->white_space == CSS_WS_PRE);
    s->break_words = (b->word_break == CSS_WB_BREAK)      ? 1 :   /* break-all: greedy */
                     (b->word_break == CSS_WB_BREAK_WORD) ? 2 :   /* break-word: last resort */
                     (b->word_break == CSS_WB_ANYWHERE)   ? 3 : 0;/* the same, min-content too */
    s->keep_all = (b->word_break == CSS_WB_KEEP_ALL);
    if (s->nowrap) s->break_words = 0;                            /* no wrapping at all (Text 3 5.5) */
    s->text_overflow = b->text_overflow;
    s->white_space = b->white_space;  /* 2026-07-10: page_view fills the pre UA default (CSS_WS_PRE) upstream */
    s->tab_size = b->tab_size;        /* 0 -> 8 at expand time */
    if (!s->line_open && b->text_indent != PV_LEN_UNSET)
        s->pending_indent = (double)b->text_indent;

    if (b->br_line & PV_BR_EMPTY) {
        /* The empty line a <br> leaves (pv_run.br_line): one zero-width fragment
         * so the line takes this block's strut -- the font's ascent/descent, or
         * its author line-height -- exactly like a line of text would. */
        open_line(L, s);
        cairo_font_extents_t fe = { 0 };
        if (cr != NULL) {
            content_font_ex(cr, size, bold, italic, x.family, x.webfont, x.localfont);
            cairo_font_extents(cr, &fe);
        }
        flow_emit_frag(L, s, &fe, "", 0, 0.0, size, bold, italic, 0, 0, 0,
                       color, NULL, b->node_id, b->block_id, &x);
        flush_line(L, s, th);
    } else if (b->kind == RD_NOTICE) {
        s->banner = 1;
        flow_text(cr, L, s, th, b->text, size, bold, italic, underline, strike, overline,
                  color, content_w, href, b->node_id, b->block_id, &x);
        flush_line(L, s, th);
        s->banner = 0;
    } else {
        size_t ml = hang_marker(cr, L, s, th, b, size, bold, italic, color, &x);
        size_t frag0 = L->nfrag, bufs0 = L->n_text_bufs;
        flow_text(cr, L, s, th, b->text + ml, size, bold, italic, underline, strike, overline,
                  color, content_w, href, b->node_id, b->block_id, &x);
        map_tab_frags(L, frag0, bufs0, b->text + ml, tab_columns(&x));
    }
    s->nowrap = 0;
    s->break_words = 0;
    s->text_overflow = 0;
}
