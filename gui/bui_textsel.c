/*
 * bui_textsel -- selecting the text of the page with the pointer and copying it
 * (spec/text_select.md). The rules live in text_select; here only what the window knows: which
 * fragments are painted where, and which document they belong to.
 */
#define _GNU_SOURCE
#include "bui_shared.h"
#include "text_select.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define TSEL_SLOP       4.0     /* px a press may move and still be a click */
#define TSEL_SCROLL_MS  16
#define TSEL_CONTEXT    32u     /* characters before the selection the page gets to find it */
#define TSEL_PAGE_MAX   65536u  /* selected bytes the page is told about */

struct text_sel {
    uint64_t   serial;          /* the document b[] describes */
    txs_block *b;
    size_t     n;
    size_t    *by_addr;         /* the blocks sorted by where their text is */
    txs_sel    sel;
    int        on;              /* something is selected */
    int        down;            /* a press that selects is down */
    int        unit;            /* 1 character, 2 word, 3 paragraph */
    txs_pos    unit_s, unit_e;  /* what the press took */
    double     x, y;
    uint64_t   ms;
    int        clicks;
    char      *text;            /* the copy, to find the place again in a re-derived document */
    size_t     tlen;
    long       node, end_node;
    int        told;            /* the page knows of a selection */
};

static const txs_block *g_sort_b;   /* qsort has no context; the window has one thread */

static int by_text(const void *a, const void *c) {
    uintptr_t x = (uintptr_t)g_sort_b[*(const size_t *)a].text, y = (uintptr_t)g_sort_b[*(const size_t *)c].text;
    return (x > y) - (x < y);
}

static int is_text(const rd_block *b) {
    return b->text != NULL && (b->kind == RD_HEADING || b->kind == RD_PARAGRAPH || b->kind == RD_LINK);
}

static void drop_blocks(struct text_sel *t) {
    free(t->b);
    free(t->by_addr);
    t->b = NULL;
    t->by_addr = NULL;
    t->n = 0;
}

static void drop_text(struct text_sel *t) {
    free(t->text);
    t->text = NULL;
    t->tlen = 0;
}

void textsel_free(browser_window *w) {
    if (w->tsel == NULL) return;
    drop_blocks(w->tsel);
    drop_text(w->tsel);
    free(w->tsel);
    w->tsel = NULL;
}

/* Remembers what is selected; nothing between the ends is no selection. */
static void keep_text(struct text_sel *t) {
    txs_pos s, e;
    drop_text(t);
    t->on = 0;
    if (!txs_order(&t->sel, &s, &e) || s.block >= t->n) return;
    size_t need = txs_text(t->b, t->n, s, e, NULL, 0);
    if (need == 0 || need == (size_t)-1) return;
    t->text = (char *)malloc(need + 1);
    if (t->text == NULL) return;
    t->tlen = txs_text(t->b, t->n, s, e, t->text, need);
    t->text[t->tlen] = '\0';
    t->node = t->b[s.block].node;
    t->end_node = t->b[e.block].node;
    t->on = 1;
}

/* The blocks of the document on screen; a selection of the one before moves to its text here. */
static struct text_sel *synced(browser_window *w) {
    struct text_sel *t = w->tsel;
    if (t == NULL) t = w->tsel = (struct text_sel *)calloc(1, sizeof *t);
    if (t == NULL) return NULL;
    if (w->doc == NULL) return NULL;
    if (t->b != NULL && t->serial == w->doc_serial) return t;
    drop_blocks(t);
    t->serial = w->doc_serial;
    size_t n = rd_count(w->doc);
    if (n == 0) { t->on = t->down = 0; return NULL; }
    t->b = (txs_block *)calloc(n, sizeof *t->b);
    t->by_addr = (size_t *)calloc(n, sizeof *t->by_addr);
    if (t->b == NULL || t->by_addr == NULL) { drop_blocks(t); t->on = t->down = 0; return NULL; }
    t->n = n;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        txs_block *o = &t->b[i];
        int text = is_text(b);
        o->text = text ? b->text : "";
        o->len = text ? strlen(b->text) : 0;
        o->node = (long)b->node_id;
        o->brk = b->block_break != 0;
        o->pre = b->white_space == CSS_WS_PRE || b->white_space == CSS_WS_PRE_WRAP;
        o->skip = !text || b->unselectable
               || b->visibility == CSS_VIS_HIDDEN || b->visibility == CSS_VIS_COLLAPSE;
        t->by_addr[i] = i;
    }
    g_sort_b = t->b;
    qsort(t->by_addr, n, sizeof *t->by_addr, by_text);
    if (!t->on && !t->down) return t;
    txs_pos s, e;
    int back = txs_cmp(t->sel.anchor, t->sel.focus) > 0;
    (void)txs_order(&t->sel, &s, &e);
    /* A press that has taken nothing yet stays while its place is the same element. */
    if (t->text == NULL && t->down && e.block < n && t->b[s.block].node == t->node) return t;
    if (t->text == NULL || !txs_rebase(t->b, n, t->text, t->tlen, t->node, &s, &e)) {
        /* What is between its ends changed: it stays while both are where they were. */
        if (t->text != NULL && e.block < n && t->b[s.block].node == t->node && t->b[e.block].node == t->end_node) {
            if (e.off > t->b[e.block].len) e.off = t->b[e.block].len;
            if (s.off > t->b[s.block].len) s.off = t->b[s.block].len;
        } else {
            t->on = t->down = 0;
            drop_text(t);
            return t;
        }
    }
    t->sel.anchor = back ? e : s;
    t->sel.focus = back ? s : e;
    t->unit_s = t->unit_e = t->sel.anchor;
    keep_text(t);
    return t;
}

/* The block whose text holds addr, or TXS_NONE (a hyphen, a list marker). */
static size_t block_of(const struct text_sel *t, const char *addr) {
    size_t lo = 0, hi = t->n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if ((uintptr_t)t->b[t->by_addr[mid]].text <= (uintptr_t)addr) lo = mid + 1; else hi = mid;
    }
    /* Blocks without text share one address: step over them. */
    while (lo > 0 && t->b[t->by_addr[lo - 1]].len == 0) --lo;
    if (lo == 0) return TXS_NONE;
    const txs_block *b = &t->b[t->by_addr[lo - 1]];
    return (uintptr_t)addr < (uintptr_t)b->text + b->len ? t->by_addr[lo - 1] : TXS_NONE;
}

/* The bytes of the document f shows. */
static const char *source_of(const rc_frag *f, size_t *len) {
    *len = f->src != NULL ? f->src_len : f->len;
    return f->src != NULL ? f->src : f->text;
}

typedef struct pieces { txs_piece *p; const rc_frag **f; double *gap; size_t n, cap; } pieces;

static int piece_room(pieces *q) {
    if (q->n < q->cap) return 1;
    size_t cap = q->cap ? q->cap * 2 : 256;
    txs_piece *p = (txs_piece *)realloc(q->p, cap * sizeof *p);
    if (p != NULL) q->p = p;
    const rc_frag **f = (const rc_frag **)realloc(q->f, cap * sizeof *f);
    if (f != NULL) q->f = f;
    if (p == NULL || f == NULL) return 0;
    q->cap = cap;
    return 1;
}

/* The selectable fragments of one layout where they are painted. */
static void collect(const struct text_sel *t, const rc_layout *L, double left, double origin,
                    double width, int layer, pieces *q) {
    for (size_t i = 0; i < L->nrow; ++i) {
        const rc_row *r = &L->rows[i];
        if (r->kind != RC_TEXT || r->hidden || r->count == 0
            || iscroll_misses(&r->view, r->top + r->height / 2.0)) continue;
        double x = left + r->x_off + row_align_offset(L, r, width);
        double jgap = row_justify_gap(L, r, width), jdx = 0.0;
        double c0 = left + r->x_off, c1 = c0 + (r->bg_w > 0.0 ? r->bg_w : width);
        for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
            const rc_frag *f = &L->frags[k];
            double fx = x + f->x + jdx, w = f->width;
            for (size_t j = 0; f->text != NULL && jgap > 0.0 && j < f->len; ++j)
                if (f->text[j] == ' ') jdx += jgap;
            if (f->hidden || f->repl != NULL || f->text == NULL || f->len == 0) continue;
            size_t slen;
            const char *src = source_of(f, &slen);
            size_t b = block_of(t, src);
            if (b == TXS_NONE || t->b[b].skip || !piece_room(q)) continue;
            q->f[q->n] = f;
            q->p[q->n++] = (txs_piece){ fx, origin + r->top, w, r->height, fmin(c0, fx), fmax(c1, fx + w),
                                        layer, b, (size_t)(src - t->b[b].text), slen };
        }
    }
}

/* How many bytes of f lie left of dx: the caret stop nearest to it. */
static size_t bytes_before(cairo_t *cr, const rc_frag *f, double dx) {
    if (dx <= 0.0) return 0;
    if (dx >= f->width) return f->len;
    content_font_ex(cr, f->font_size, f->bold, f->italic, f->family, f->webfont, f->localfont);
    double was = 0.0;
    for (size_t at = 0; at < f->len;) {
        size_t next = at + utf8_clen(f->text + at, f->len - at);
        rc_frag part = *f;
        part.len = next;
        double now = next >= f->len ? f->width : styled_advance(cr, &part);
        if (dx < (was + now) / 2.0) return at;
        was = now;
        at = next;
    }
    return f->len;
}

/* The place in the text a press at (px, py) means. exact: only when the pointer is on the text. */
static int pos_at(browser_window *w, double px, double py, int exact, txs_pos *out) {
    struct text_sel *t = synced(w);
    if (t == NULL || w->cairo_surface == NULL || settings_shown(w)) return 0;
    double top, h, cw = content_width(w), left = content_left(w);
    content_geometry(w, &top, &h);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout own;
    int owned = 0;
    const rc_layout *L = hit_layout(cr, w, cw, h, &own, &owned);
    double scroll = hit_scroll(w, L, h), origin = top + page_gutter(w) - scroll;
    pieces q = { 0 };
    collect(t, L, left, origin, cw, 0, &q);
    for (size_t i = 0; i < L->noof_sub; ++i) {
        const rc_oof_sub *s = &L->oof_sub[i];
        if (s->L != NULL)
            collect(t, s->L, left + s->dx, origin + s->dy + pinned_dy_at(w, (int)i, scroll), s->w, 1, &q);
    }
    size_t k = txs_nearest(q.p, q.n, px, py);
    int ok = k != TXS_NONE;
    if (ok && exact)
        ok = px >= q.p[k].x && px <= q.p[k].x + q.p[k].w && py >= q.p[k].y && py <= q.p[k].y + q.p[k].h;
    if (ok) {
        /* Above the first line of all, or under the last one: its start, its end. */
        size_t off = py < q.p[k].y && px < q.p[k].cx0 ? 0 : bytes_before(cr, q.f[k], px - q.p[k].x);
        *out = (txs_pos){ q.p[k].block, q.p[k].off + (off == q.f[k]->len || off > q.p[k].len ? q.p[k].len : off) };
    }
    free(q.p);
    free(q.f);
    hit_layout_done(&own, owned);
    cairo_destroy(cr);
    return ok;
}

int textsel_over_text(browser_window *w, double x, double y) {
    txs_pos p;
    return pos_at(w, x, y, 1, &p);
}

const char *textsel_text(browser_window *w, size_t *len) {
    struct text_sel *t = w->tsel != NULL && w->tsel->on ? synced(w) : NULL;
    if (t == NULL || !t->on) return NULL;
    if (len != NULL) *len = t->tlen;
    return t->text;
}

/* Tells the page what the user selected (getSelection, selectionchange): the characters and some
 * before them, never where they are on the screen. */
static void tell_page(browser_window *w) {
    struct text_sel *t = w->tsel;
    if (t == NULL || !w->caps.js || w->live.tab_worker == NULL || (!t->on && !t->told)) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)(t->on ? t->node : (long)DOM_NODE_NONE));
    (void)snprintf(it.type, sizeof it.type, "hostselection");
    txs_pos s, e;
    char pre[TSEL_CONTEXT * 4 + 1];
    size_t np = 0;
    if (t->on && t->tlen <= TSEL_PAGE_MAX && txs_order(&t->sel, &s, &e)) {
        txs_pos from = { s.block, s.off > TSEL_CONTEXT ? s.off - TSEL_CONTEXT : 0 };
        np = txs_text(t->b, t->n, from, s, pre, sizeof pre - 1);
        if (np > sizeof pre - 1) np = 0;
        it.value = (char *)malloc(np + 1 + t->tlen + 1);
        if (it.value == NULL) return;
        memcpy(it.value, pre, np);
        it.value[np] = '\x1f';
        memcpy(it.value + np + 1, t->text, t->tlen + 1);
        it.value_len = np + 1 + t->tlen;
    }
    t->told = t->on;
    input_post(w, &it);
}

void textsel_clear(browser_window *w) {
    struct text_sel *t = w->tsel;
    if (t == NULL) return;
    int was = t->on;
    t->on = t->down = 0;
    drop_text(t);
    if (was) { tell_page(w); redraw(w); }
}

/* The page cancelled the press: it is not the start of a selection. */
void textsel_cancel_press(browser_window *w) {
    if (w->tsel != NULL && w->tsel->down) { w->tsel->down = 0; textsel_clear(w); }
}

void textsel_all(browser_window *w) {
    struct text_sel *t = synced(w);
    txs_pos s, e;
    if (t == NULL || !txs_all(t->b, t->n, &s, &e)) return;
    t->sel = (txs_sel){ s, e };
    keep_text(t);
    tell_page(w);
    redraw(w);
}

/* The focus goes to p; a press that took a word or a paragraph grows by them. */
static void extend_to(struct text_sel *t, txs_pos p) {
    txs_pos s = p, e = p;
    if (t->unit == 2) (void)txs_word(t->b, t->n, p, &s, &e);
    if (t->unit == 3) (void)txs_para(t->b, t->n, p, &s, &e);
    int back = txs_cmp(p, t->unit_s) < 0;
    t->sel.anchor = back ? t->unit_e : t->unit_s;
    t->sel.focus = back ? s : (txs_cmp(e, t->unit_e) < 0 ? t->unit_e : e);
}

void textsel_press(browser_window *w, double x, double y, int shift) {
    struct text_sel *t = synced(w);
    txs_pos p;
    if (t == NULL) return;
    uint64_t now = now_ms();
    int again = t->clicks > 0 && now - t->ms < UI_DBLCLICK_MS && fabs(x - t->x) <= TSEL_SLOP && fabs(y - t->y) <= TSEL_SLOP;
    t->clicks = again ? t->clicks % 3 + 1 : 1;
    t->ms = now;
    t->x = x;
    t->y = y;
    if (!pos_at(w, x, y, t->clicks > 1, &p)) { textsel_clear(w); return; }
    if (shift && t->on) {
        t->unit = 1;
        t->unit_s = t->unit_e = t->sel.anchor;
        extend_to(t, p);
    } else {
        int had = t->on;
        t->unit = t->clicks;
        t->unit_s = t->unit_e = p;
        if (t->unit == 2) (void)txs_word(t->b, t->n, p, &t->unit_s, &t->unit_e);
        if (t->unit == 3) (void)txs_para(t->b, t->n, p, &t->unit_s, &t->unit_e);
        t->sel = (txs_sel){ t->unit_s, t->unit_e };
        if (had && t->unit == 1) { t->on = 0; tell_page(w); }
    }
    t->down = 1;
    t->node = t->b[t->unit_s.block].node;
    keep_text(t);
    redraw(w);
}

int textsel_motion(browser_window *w, double x, double y) {
    struct text_sel *t = w->tsel;
    txs_pos p;
    if (t == NULL || !t->down) return 0;
    if (!t->on && fabs(x - t->x) <= TSEL_SLOP && fabs(y - t->y) <= TSEL_SLOP) return 1;
    if (!pos_at(w, x, y, 0, &p) || !t->down) return 1;
    txs_sel was = t->sel;
    extend_to(t, p);
    if (txs_cmp(was.anchor, t->sel.anchor) != 0 || txs_cmp(was.focus, t->sel.focus) != 0) {
        keep_text(t);
        redraw(w);
    }
    return 1;
}

int textsel_release(browser_window *w) {
    struct text_sel *t = w->tsel;
    if (t == NULL || !t->down) return 0;
    t->down = 0;
    if (t->on) tell_page(w);
    return t->on;
}

/* A drag held past the edge keeps scrolling. ms until the next step, -1 none. */
int textsel_step(browser_window *w) {
    struct text_sel *t = w->tsel;
    if (t == NULL || !t->down || !t->on) return -1;
    double top, h;
    content_geometry(w, &top, &h);
    double past = w->ptr_y < top ? w->ptr_y - top : w->ptr_y > top + h - 1.0 ? w->ptr_y - top - h + 1.0 : 0.0;
    double to = fmin(fmax(w->scroll + past / 4.0, 0.0), scroll_max(w));
    if (past == 0.0 || to == w->scroll) return -1;
    w->scroll = to;
    redraw(w);
    (void)textsel_motion(w, w->ptr_x, w->ptr_y);
    return TSEL_SCROLL_MS;
}

void textsel_sync(browser_window *w) {
    if (w->tsel != NULL && (w->tsel->on || w->tsel->down)) (void)synced(w);
}

/* The selected part of fragment f, behind its glyphs. Its font is already the current one. */
void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f,
                        double fx, double ry, double rh, double gap) {
    const struct text_sel *t = w->tsel;
    txs_pos s, e;
    if (t == NULL || !t->on || t->serial != w->doc_serial || f->text == NULL || f->len == 0) return;
    if (!txs_order(&t->sel, &s, &e)) return;
    size_t slen;
    const char *src = source_of(f, &slen);
    size_t b = block_of(t, src);
    if (b == TXS_NONE || t->b[b].skip || b < s.block || b > e.block) return;
    size_t from = (size_t)(src - t->b[b].text), to = from + slen;
    size_t a = b == s.block && s.off > from ? s.off : from;
    size_t z = b == e.block && e.off < to ? e.off : to;
    if (a >= z) return;
    rc_frag part = *f;
    part.len = a - from < f->len ? a - from : f->len;
    double x0 = part.len > 0 ? styled_advance(cr, &part) : 0.0;
    part.len = z - from < f->len ? z - from : f->len;
    double x1 = z < to ? styled_advance(cr, &part) : f->width;
    if (z == to && gap > 0.0 && txs_cmp((txs_pos){ b, to }, e) < 0) x1 += gap;
    ui_rgb c = w->theme.select_bg;
    cairo_set_source_rgba(cr, c.r, c.g, c.b, 0.45);
    cairo_rectangle(cr, fx + x0, ry, x1 - x0, rh);
    cairo_fill(cr);
}
