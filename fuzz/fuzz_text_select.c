/* libFuzzer harness for text_select (spec/text_select.md). Input: 8 bytes of ends, then runs split
 * at 0x00, each led by a flag byte. The copied text is checked against a plain second writer. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "text_select.h"

#define MAXB 48
#define CAP  8192

static int blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

/* Oracle: the ends are already on characters; every kept byte with what must stand before it. */
static size_t slow(const txs_block *b, size_t n, txs_pos s, txs_pos e, char *o) {
    size_t k = 0, nl = 0;
    int sp = 0;
    for (size_t i = s.block; i < n && i <= e.block; ++i) {
        if (i > s.block && b[i].brk) { nl = b[i].pre ? nl + 1 : 1; sp = 0; }
        for (size_t j = 0; !b[i].skip && j < b[i].len; ++j) {
            if ((i == s.block && j < s.off) || (i == e.block && j >= e.off)) continue;
            if (!b[i].pre && blank(b[i].text[j])) { sp = 1; continue; }
            if (k == 0) sp = 0;
            else if (nl > 0) { while (nl > 0) { o[k++] = '\n'; --nl; } sp = 0; }
            if (sp) o[k++] = ' ';
            o[k++] = b[i].text[j];
            sp = 0;
            nl = 0;
        }
    }
    return k;
}

static int is_start(const txs_block *b, size_t off) {
    return off >= b->len || ((unsigned char)b->text[off] & 0xC0u) != 0x80u;
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t size) {
    if (size < 9 || size > 2048) return 0;
    txs_block b[MAXB];
    size_t n = 0, st = 8;
    for (size_t i = 8; i <= size && n < MAXB; ++i) {
        if (i < size && d[i] != 0) continue;
        if (i > st) {
            b[n] = (txs_block){ (const char *)d + st + 1, i - st - 1, d[st] & 3, (d[st] >> 2) & 1, (d[st] >> 3) & 1, (d[st] >> 4) & 1 };
            ++n;
        }
        st = i + 1;
    }
    txs_sel sel = { { d[0] % (MAXB + 2u), d[1] }, { d[2] % (MAXB + 2u), d[3] } };
    txs_pos s, e, a, z;
    int any = txs_order(&sel, &s, &e);
    if (any && txs_cmp(s, e) >= 0) abort();
    static char out[CAP], ref[CAP];
    size_t k = txs_text(b, n, s, e, out, sizeof out);
    if (k > sizeof out || txs_text(b, n, s, e, NULL, 0) != k) abort();
    if (n > 0 && s.block < n && e.block < n && is_start(&b[s.block], s.off) && is_start(&b[e.block], e.off)) {
        if (slow(b, n, s, e, ref) != k || memcmp(ref, out, k) != 0) abort();
        txs_pos s2 = s, e2 = e;
        if (k > 0 && s.off <= b[s.block].len && e.off <= b[e.block].len) {
            if (!txs_rebase(b, n, out, k, b[s.block].node, &s2, &e2) || txs_cmp(s, s2) != 0) abort();
            s2.block = d[4] % n;                       /* told a wrong place */
            e2.block = s2.block + (e.block - s.block);
            if (txs_rebase(b, n, out, k, b[s.block].node, &s2, &e2)
                && (txs_text(b, n, s2, e2, ref, sizeof ref) != k || memcmp(ref, out, k) != 0)) abort();
        }
    }
    if (txs_word(b, n, s, &a, &z) && (txs_cmp(a, z) >= 0 || z.block >= n || z.off > b[z.block].len
        || !is_start(&b[a.block], a.off))) {
        if (txs_cmp(a, z) >= 0 || z.block >= n || z.off > b[z.block].len) abort();
    }
    if (txs_para(b, n, e, &a, &z) && (txs_cmp(a, z) >= 0 || z.block >= n)) abort();
    if (txs_all(b, n, &a, &z) && (txs_cmp(a, z) >= 0 || z.block >= n)) abort();
    txs_piece p[16];
    size_t np = 0;
    for (size_t i = 8; i + 6 <= size && np < 16; i += 6, ++np)
        p[np] = (txs_piece){ d[i], d[i + 1], d[i + 2], d[i + 3], d[i] - d[i + 4] / 4.0, d[i] + d[i + 2] + 1.0, d[i + 5] & 1, np, 0, 1 };
    size_t hit = txs_nearest(p, np, d[5], d[6]);
    if (np == 0 ? hit != TXS_NONE : hit >= np) abort();
    for (size_t i = 0; i < np; ++i)                    /* a piece under the point is never missed */
        if (d[5] >= p[i].x && d[5] <= p[i].x + p[i].w && d[6] >= p[i].y && d[6] <= p[i].y + p[i].h
            && !(d[6] >= p[hit].y && d[6] <= p[hit].y + p[hit].h && d[5] >= p[hit].cx0 && d[5] <= p[hit].cx1)) abort();
    return 0;
}
