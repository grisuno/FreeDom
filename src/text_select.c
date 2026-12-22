/* text_select (txs_) -- selecting and copying the text of a page. spec/text_select.md. */
#include "text_select.h"

#include <string.h>

int txs_cmp(txs_pos a, txs_pos b) {
    if (a.block != b.block) return a.block < b.block ? -1 : 1;
    return (a.off > b.off) - (a.off < b.off);
}

int txs_order(const txs_sel *sel, txs_pos *s, txs_pos *e) {
    int c = txs_cmp(sel->anchor, sel->focus);
    *s = c <= 0 ? sel->anchor : sel->focus;
    *e = c <= 0 ? sel->focus : sel->anchor;
    return c != 0;
}

static double outside(double v, double lo, double hi) {
    return v < lo ? lo - v : v > hi ? v - hi : 0.0;
}

size_t txs_nearest(const txs_piece *p, size_t n, double x, double y) {
    size_t best = TXS_NONE;
    double bd = 0.0, bx = 0.0;
    for (size_t i = 0; p != NULL && i < n; ++i) {
        double d = outside(x, p[i].cx0, p[i].cx1) + outside(y, p[i].y, p[i].y + p[i].h);
        double dx = outside(x, p[i].x, p[i].x + p[i].w);
        if (best != TXS_NONE
            && (d > bd || (d == bd && (p[i].layer < p[best].layer
                                       || (p[i].layer == p[best].layer && dx >= bx))))) continue;
        best = i;
        bd = d;
        bx = dx;
    }
    return best;
}

/* off, moved back to where its UTF-8 character starts. */
static size_t char_start(const txs_block *b, size_t off) {
    if (off >= b->len) return b->len;
    for (int k = 0; k < 3 && off > 0 && ((unsigned char)b->text[off] & 0xC0u) == 0x80u; ++k) --off;
    return off;
}

static size_t char_end(const txs_block *b, size_t off) {
    if (off < b->len) ++off;
    for (int k = 0; k < 3 && off < b->len && ((unsigned char)b->text[off] & 0xC0u) == 0x80u; ++k) ++off;
    return off;
}

static int is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

enum { CLS_SPACE, CLS_WORD, CLS_MARK };

/* What the character starting at off belongs to. Every non-ASCII one is part of a word except the
 * general punctuation and CJK punctuation blocks. */
static int class_at(const txs_block *b, size_t off) {
    unsigned char c = (unsigned char)b->text[off];
    if (is_space((char)c)) return CLS_SPACE;
    if (c >= 0x80u) {
        size_t left = b->len - off;
        unsigned char d = left > 1 ? (unsigned char)b->text[off + 1] : 0;
        if (c == 0xC2u && d == 0xA0u) return CLS_SPACE;
        if (c == 0xC2u && d < 0xC0u && d != 0xAAu && d != 0xB5u && d != 0xBAu) return CLS_MARK;
        if (c == 0xE2u && (d == 0x80u || d == 0x81u))
            return left > 2 && d == 0x80u && (unsigned char)b->text[off + 2] == 0x99u ? CLS_WORD : CLS_MARK;
        if (c == 0xE3u && d == 0x80u) return CLS_MARK;
        return CLS_WORD;
    }
    if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '\'')
        return CLS_WORD;
    return CLS_MARK;
}

/* One character back / forward without leaving the line; 0 when there is none. */
static int step_back(const txs_block *b, txs_pos *p) {
    while (p->off == 0) {
        if (b[p->block].brk || p->block == 0 || b[p->block - 1].skip) return 0;
        --p->block;
        p->off = b[p->block].len;
    }
    p->off = char_start(&b[p->block], p->off - 1);
    return 1;
}

static int settle_forward(const txs_block *b, size_t n, txs_pos *p) {
    while (p->off >= b[p->block].len) {
        if (p->block + 1 >= n || b[p->block + 1].brk || b[p->block + 1].skip) return 0;
        ++p->block;
        p->off = 0;
    }
    return 1;
}

int txs_word(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e) {
    if (b == NULL || pos.block >= n || b[pos.block].skip) return 0;
    txs_pos at = { pos.block, char_start(&b[pos.block], pos.off) };
    if (!settle_forward(b, n, &at) && !step_back(b, &at)) return 0;
    int cls = class_at(&b[at.block], at.off);
    *s = at;
    *e = (txs_pos){ at.block, char_end(&b[at.block], at.off) };
    if (cls == CLS_MARK) return 1;
    for (txs_pos q = at; step_back(b, &q) && class_at(&b[q.block], q.off) == cls;) *s = q;
    for (txs_pos q = *e; settle_forward(b, n, &q) && class_at(&b[q.block], q.off) == cls;) {
        q.off = char_end(&b[q.block], q.off);
        *e = q;
    }
    return 1;
}

int txs_para(const txs_block *b, size_t n, txs_pos pos, txs_pos *s, txs_pos *e) {
    if (b == NULL || pos.block >= n) return 0;
    size_t a = pos.block, z = pos.block;
    while (a > 0 && !b[a].brk) --a;
    while (z + 1 < n && !b[z + 1].brk) ++z;
    *s = (txs_pos){ a, 0 };
    *e = (txs_pos){ z, b[z].len };
    return txs_cmp(*s, *e) != 0;
}

int txs_all(const txs_block *b, size_t n, txs_pos *s, txs_pos *e) {
    size_t a = 0, z = n;
    if (b == NULL) return 0;
    while (a < n && (b[a].skip || b[a].len == 0)) ++a;
    while (z > a && (b[z - 1].skip || b[z - 1].len == 0)) --z;
    if (a >= z) return 0;
    *s = (txs_pos){ a, 0 };
    *e = (txs_pos){ z - 1, b[z - 1].len };
    return 1;
}

/* Where the text goes: into out, or against want (differs is then set at the first other byte). */
typedef struct sink { char *out; size_t cap, n; const char *want; size_t wlen; int differs; } sink;

static void put(sink *k, const char *s, size_t n) {
    if (k->want != NULL && (n > k->wlen - k->n || memcmp(k->want + k->n, s, n) != 0)) { k->differs = 1; return; }
    if (k->out != NULL && k->n < k->cap) memcpy(k->out + k->n, s, n < k->cap - k->n ? n : k->cap - k->n);
    k->n += n;
}

static void walk(const txs_block *b, size_t n, txs_pos s, txs_pos e, sink *k) {
    size_t lines = 0;       /* breaks waiting for text to separate */
    int blank = 0, some = 0;
    for (size_t i = s.block; i < n && i <= e.block && !k->differs; ++i) {
        const txs_block *t = &b[i];
        if (i > s.block && t->brk) {
            /* Outside a <pre> the empty blocks between two paragraphs are one break. */
            lines = t->pre ? lines + 1 : 1;
            blank = 0;
        }
        if (t->skip) continue;
        size_t from = i == s.block ? char_start(t, s.off) : 0;
        size_t to = i == e.block ? char_start(t, e.off) : t->len;
        for (size_t at = from; at < to && !k->differs;) {
            size_t run = at;
            while (run < to && (t->pre || !is_space(t->text[run]))) ++run;
            if (run > at) {
                for (; some && lines > 0; --lines) { put(k, "\n", 1); blank = 0; }
                if (some && blank) put(k, " ", 1);
                put(k, t->text + at, run - at);
                some = 1;
                blank = 0;
                lines = 0;
            }
            for (; run < to && is_space(t->text[run]) && !t->pre; ++run) blank = 1;
            at = run;
        }
    }
}

size_t txs_text(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *out, size_t cap) {
    sink k = { out, cap, 0, NULL, 0, 0 };
    if (b != NULL) walk(b, n, s, e, &k);
    return k.n;
}

/* 1 when [s, e) reads exactly want. */
static int reads(const txs_block *b, size_t n, txs_pos s, txs_pos e, const char *want, size_t wlen) {
    sink k = { NULL, 0, 0, want, wlen, 0 };
    if (e.block >= n || s.off > b[s.block].len || e.off > b[e.block].len) return 0;
    walk(b, n, s, e, &k);
    return !k.differs && k.n == wlen;
}

int txs_rebase(const txs_block *b, size_t n, const char *want, size_t wlen, long node,
               txs_pos *s, txs_pos *e) {
    if (b == NULL || want == NULL || wlen == 0 || e->block < s->block) return 0;
    size_t span = e->block - s->block, tries = 0;
    if (s->block < n && reads(b, n, *s, *e, want, wlen)) return 1;
    for (size_t i = 0; i < n && tries < TXS_REBASE_MAX; ++i) {
        if (b[i].node != node || i == s->block) continue;
        txs_pos s2 = { i, s->off }, e2 = { i + span, e->off };
        ++tries;
        if (e2.block < i || !reads(b, n, s2, e2, want, wlen)) continue;
        *s = s2;
        *e = e2;
        return 1;
    }
    return 0;
}
