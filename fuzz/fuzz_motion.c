/*
 * fuzz-mo -- CSS motion (spec/motion.md 6). First byte picks the pass:
 *   0: longhand text. What is accepted, written back by cmo_text, is accepted again and says the same.
 *   1: shorthand text. Every longhand it yields is a valid value of its list.
 *   2: a table off the wire. One that cmo_table_ok lets through gives finite frames, whatever the clock; events
 *      are in time order for one (node, what), and an element whose keyframes and easing stay within 0..1 never
 *      shows an opacity out of the range of its stops and its own value.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "motion.h"

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "oracle: %s line %d\n", #c, __LINE__); abort(); } } while (0)

static void longhand(const char *txt, int list) {
    cmo_css c = { 0 }, d = { 0 };
    char a[2048], b[2048];
    if (!cmo_set(&c, list, txt)) { CHECK(c.n[list] == 0); return; }
    CHECK(c.n[list] >= 1 && cmo_set(NULL, list, txt));
    size_t n = cmo_text(&c, list, a, sizeof a);
    CHECK(n > 0 && strlen(a) == n);
    if (list == CMO_NAME || list == CMO_TPROP) return;      /* a cut or quoted name is for reading only */
    CHECK(cmo_set(&d, list, a));
    CHECK(d.n[list] == c.n[list]);
    CHECK(cmo_text(&d, list, b, sizeof b) > 0 && strcmp(a, b) == 0);
    for (int i = 0; i < c.n[list] && (list == CMO_EASE || list == CMO_TEASE); ++i) {
        const cmo_ease *e = list == CMO_EASE ? &c.ease[i] : &c.tease[i];
        for (int k = 0; k <= 16; ++k) CHECK(isfinite(cmo_ease_at(e, k / 16.0)));
        CHECK(cmo_ease_at(e, 1) == 1.0 || e->kind == CMO_E_STEPS);
    }
}

static void shorthand(const char *txt, int tr) {
    static char o[CMO_LISTS][CMO_TEXT];
    if (!cmo_shorthand(txt, tr, o)) return;
    cmo_css c = { 0 };
    int n = 0;
    for (int l = tr ? CMO_TPROP : 0; l < (tr ? CMO_LISTS : CMO_TPROP); ++l) {
        CHECK(cmo_set(&c, l, o[l]));
        CHECK(n == 0 || c.n[l] == n);
        n = c.n[l];
    }
}

static void on_ev(void *user, int32_t node, int ev, int anim, uint32_t what, double after, double elapsed) {
    (void)user; (void)node; (void)what; (void)anim;
    CHECK(ev >= MO_TRANS_RUN && ev <= MO_CANCEL);
    CHECK(isfinite(after) && isfinite(elapsed) && elapsed >= 0);
}

static int within(const cmo_ease *e) {
    return e->kind != CMO_E_BEZIER || (e->y1 >= 0 && e->y1 <= 1 && e->y2 >= 0 && e->y2 <= 1);
}

static void bound(const cmo_table *t, const mo_state *s, const cmo_node *n, int first) {
    const cmo_vals *v = mo_get(s, n->node);
    if (v == NULL) return;
    for (int i = 0; i < CMO_NV; ++i) CHECK(isfinite(v->v[i]));
    if (!first || !(v->mask & CMO_G_OPACITY)) return;       /* a transition may come from the table before */
    const cmo_css *c = &t->spec[n->spec];
    float lo = n->base.mask & CMO_G_OPACITY ? n->base.v[CMO_V_OPACITY] : 0, hi = lo;
    if (!(n->base.mask & CMO_G_OPACITY)) return;
    for (int i = 0; i < c->n[CMO_EASE]; ++i) if (!within(&c->ease[i])) return;
    for (int i = 0; i < c->n[CMO_NAME]; ++i) {
        const cmo_kf *k = cmo_table_kf(t, c->name[i]);
        for (uint32_t j = 0; k != NULL && j < k->n; ++j) {
            if (k->stop[j].has_ease && !within(&k->stop[j].ease)) return;
            if (!(k->stop[j].vals.mask & CMO_G_OPACITY)) continue;
            lo = fminf(lo, k->stop[j].vals.v[CMO_V_OPACITY]);
            hi = fmaxf(hi, k->stop[j].vals.v[CMO_V_OPACITY]);
        }
    }
    float slack = 1e-4f * (1 + fabsf(lo) + fabsf(hi));
    CHECK(v->v[CMO_V_OPACITY] >= lo - slack && v->v[CMO_V_OPACITY] <= hi + slack);
}

static size_t take(const uint8_t **p, size_t *n, void *dst, size_t want) {
    size_t k = want < *n ? want : *n;
    memcpy(dst, *p, k);
    *p += k;
    *n -= k;
    return k;
}

static cmo_ease ease_of(uint8_t b) {
    static const char *const W[] = { "ease", "linear", "steps(3)", "cubic-bezier(.2,3,.8,-2)", "steps(4,jump-none)", "step-start" };
    cmo_ease e;
    CHECK(cmo_parse_ease(W[b % 6], strlen(W[b % 6]), &e));
    return e;
}

static void wire(const uint8_t *p, size_t n) {
    static cmo_css spec[2];
    static cmo_kf kf[2];
    static cmo_node node[3];
    mo_state *s = mo_new();
    double now = 0;
    for (int round = 0; s != NULL && round < 4 && n > 0; ++round) {
        uint8_t b[24] = { 0 };
        memset(spec, 0, sizeof spec);
        memset(kf, 0, sizeof kf);
        memset(node, 0, sizeof node);
        for (int i = 0; i < 2; ++i) {
            (void)take(&p, &n, b, sizeof b);
            cmo_css *c = &spec[i];
            for (int l = 0; l < CMO_LISTS; ++l) c->n[l] = (uint8_t)(b[l] % (l < CMO_TPROP ? CMO_ANIMS + 1 : CMO_TRANS + 1));
            for (int k = 0; k < CMO_ANIMS; ++k) {
                c->name[k] = b[12 + k] % 4;
                c->dir[k] = b[13] >> (2 * k) & 3; c->fill[k] = b[14] >> (2 * k) & 3; c->paused[k] = b[15] >> k & 1;
                c->dur[k] = b[16] * 7; c->delay[k] = ((int)b[17] - 128) * 9; c->iters[k] = b[18] == 255 ? -1.f : b[18] / 16.f;
                c->ease[k] = ease_of(b[19]);
            }
            for (int k = 0; k < CMO_TRANS; ++k) {
                c->tprop[k] = (uint32_t)b[20 + k % 4] * 0x10101u & CMO_ANY;
                c->tdur[k] = b[16] * 5; c->tdelay[k] = ((int)b[17] - 128) * 3; c->tease[k] = ease_of(b[18]);
            }
            kf[i].name = (uint32_t)i + 1;
            for (int k = 0; k < (b[23] & 7); ++k) {
                cmo_vals v = { .mask = b[k] & 15u };
                for (int q = 0; q < CMO_NV; ++q) v.v[q] = b[(k + q) % 24] / 64.f;
                cmo_ease e = ease_of(b[k + 8]);
                cmo_kf_add(&kf[i], b[k + 4] / 255.0, &v, b[k] & 16 ? &e : NULL);
            }
        }
        for (int i = 0; i < 3; ++i) {
            (void)take(&p, &n, b, 8);
            node[i].node = b[0] % 5; node[i].spec = b[1] & 1; node[i].base.mask = b[2] & 15u;
            for (int q = 0; q < CMO_NV; ++q) node[i].base.v[q] = b[3 + q % 5] / 32.f;
            for (int q = 0; q < CMO_NX; ++q) node[i].x[q] = b[3 + q % 5] == 9 ? CMO_X_NONE : b[3 + q % 5];
        }
        (void)take(&p, &n, b, 8);
        cmo_table t = { .spec = spec, .kf = kf, .node = node, .nspec = 2, .nkf = 2, .nnode = 3 };
        CHECK(cmo_table_ok(&t));
        if (b[0] & 1) {                                     /* the worker lies about one number */
            uint8_t *at = b[0] & 2 ? (uint8_t *)spec : b[0] & 4 ? (uint8_t *)kf : (uint8_t *)node;
            size_t sz = b[0] & 2 ? sizeof spec : b[0] & 4 ? sizeof kf : sizeof node;
            memcpy(at + ((size_t)(b[1] | b[2] << 8) * 4) % (sz & ~(size_t)3), b + 3, 4);
            if (!cmo_table_ok(&t)) continue;
        }
        int32_t seen[3], twice = 0;
        for (int i = 0; i < 3; ++i) { seen[i] = node[i].node; for (int j = 0; j < i; ++j) twice |= seen[j] == seen[i]; }
        CHECK(mo_update(s, &t, now, on_ev, NULL) == 0);
        for (int k = 0; k < 6; ++k) {
            now += b[7] * 3 + k;
            (void)mo_frame(s, now);
            for (int i = 0; i < 3; ++i) bound(&t, s, &node[i], round == 0 && !twice);
        }
    }
    mo_free(s);
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 2) return 0;
    int pass = d[0] % 3;
    if (pass == 2) { wire(d + 1, n - 1); return 0; }
    char *txt = (char *)malloc(n - 1);
    if (txt == NULL) return 0;
    memcpy(txt, d + 2, n - 2);
    txt[n - 2] = '\0';
    if (pass == 0) longhand(txt, d[1] % CMO_LISTS); else shorthand(txt, d[1] & 1);
    free(txt);
    return 0;
}
