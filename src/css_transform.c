/*
 * css_transform -- `transform` as ONE property, and the individual `translate`, `rotate` and `scale`
 * (CSS Transforms 1 section 6, Transforms 2 section 3). Pure: no I/O, no allocation.
 */

#include "css_internal.h"

#include <math.h>

enum { TRANSFORM_DECLS = 9 };   /* seven px/percent/degree slots plus the two translate percentages */

/* Maps a P_TRANSFORM_* / translate-percentage slot to the individual property's own, -1 for none. */
static int individual_slot(int slot) {
    switch (slot) {
        case P_TRANSFORM_TX:                       return P_INDIV_TX;
        case P_TRANSFORM_TY:                       return P_INDIV_TY;
        case P_TRANSFORM_SX:                       return P_INDIV_SX;
        case P_TRANSFORM_SY:                       return P_INDIV_SY;
        case P_TRANSFORM_ROTATE:                   return P_INDIV_ROTATE;
        case P_PCT_FIRST + CSS_PCT_TRANSLATE_X:    return P_INDIV_TX_PM;
        case P_PCT_FIRST + CSS_PCT_TRANSLATE_Y:    return P_INDIV_TY_PM;
        default:                                   return -1;
    }
}

/* `transform` replaces the whole transform of a weaker rule: every slot is claimed, the ones the
 * value does not name with "unset". Emitting only the named ones left `rotate(180deg)` under a later
 * `transform: translateX(4px)`, and the text upside down. */
int expand_transform(const char *val, css_decl *dst, int cap) {
    static const int slots[TRANSFORM_DECLS] = {
        P_TRANSFORM_TX, P_TRANSFORM_TY, P_TRANSFORM_SX, P_TRANSFORM_SY, P_TRANSFORM_ROTATE,
        P_TRANSFORM_SKX, P_TRANSFORM_SKY,
        P_PCT_FIRST + CSS_PCT_TRANSLATE_X, P_PCT_FIRST + CSS_PCT_TRANSLATE_Y,
    };
    css_decl named[TRANSFORM_DECLS + 1];
    memset(named, 0, sizeof named);
    const char *p = val;
    while (*p == ' ' || *p == '\t') ++p;
    int n = 0;
    if (!csel_ci_eq(p, "none")) {
        n = expand_transform_functions(p, named, TRANSFORM_DECLS);
        if (n <= 0) return 0;
    }
    if (cap < TRANSFORM_DECLS) return 0;
    for (int k = 0; k < TRANSFORM_DECLS; ++k) {
        memset(&dst[k], 0, sizeof dst[k]);
        dst[k].prop = slots[k];
        dst[k].ival = (slots[k] >= P_PCT_FIRST && slots[k] <= P_PCT_LAST) ? 0 : CSS_LEN_UNSET;
        for (int i = 0; i < n; ++i)
            if (named[i].prop == slots[k]) dst[k] = named[i];
    }
    return TRANSFORM_DECLS;
}

/* `translate`, `scale`, `rotate`: slots of their own, folded with `transform` once the cascade is
 * done (fold_individual_transforms). A z component or a 3D axis fails closed. */
int expand_individual_transform(const char *prop, const char *val, css_decl *dst, int cap) {
    char t1[CSS_VAL_TOK_MAX], t2[CSS_VAL_TOK_MAX], t3[CSS_VAL_TOK_MAX], fn[3 * CSS_VAL_TOK_MAX + 16];
    const char *q = val;
    int n = 0;
    if (next_ws_token(&q, t1, sizeof t1)) ++n;
    if (n == 1 && next_ws_token(&q, t2, sizeof t2)) ++n;
    if (n == 2 && next_ws_token(&q, t3, sizeof t3)) ++n;
    if (n == 0 || next_ws_token(&q, fn, sizeof fn)) return 0;
    int is_tr = strcmp(prop, "translate") == 0;
    int is_sc = strcmp(prop, "scale") == 0;
    int w;
    if (n == 1 && csel_ci_eq(t1, "none")) {
        static const int tr[] = { P_INDIV_TX, P_INDIV_TY, P_INDIV_TX_PM, P_INDIV_TY_PM };
        static const int sc[] = { P_INDIV_SX, P_INDIV_SY };
        static const int ro[] = { P_INDIV_ROTATE };
        const int *s = is_tr ? tr : is_sc ? sc : ro;
        int m = is_tr ? 4 : is_sc ? 2 : 1;
        if (cap < m) return 0;
        for (int k = 0; k < m; ++k) {
            memset(&dst[k], 0, sizeof dst[k]);
            dst[k].prop = s[k];
            dst[k].ival = (is_tr && k >= 2) ? 0 : CSS_LEN_UNSET;
        }
        return m;
    }
    if (!is_tr && !is_sc) {
        /* rotate: <angle> | z <angle>. x / y / <vector> would need 3D. */
        if (n == 1) w = snprintf(fn, sizeof fn, "rotate(%s)", t1);
        else if (n == 2 && csel_ci_eq(t1, "z")) w = snprintf(fn, sizeof fn, "rotate(%s)", t2);
        else return 0;
    } else {
        const char *name = is_tr ? "translate" : "scale";
        if (n == 3) {
            if (!is_tr || !(csel_ci_eq(t3, "0") || csel_ci_eq(t3, "0px"))) return 0;
            n = 2;
        }
        w = (n == 1) ? snprintf(fn, sizeof fn, "%s(%s)", name, t1)
                     : snprintf(fn, sizeof fn, "%s(%s, %s)", name, t1, t2);
    }
    if (w < 0 || (size_t)w >= sizeof fn) return 0;
    int m = expand_transform_functions(fn, dst, cap);
    for (int k = 0; k < m; ++k) {
        int own = individual_slot(dst[k].prop);
        if (own < 0) return 0;
        dst[k].prop = own;
    }
    return m;
}

static int or_identity(int v, int identity) { return v == CSS_LEN_UNSET ? identity : v; }

/* The element's current transform is translate, then rotate, then scale, then `transform`
 * (Transforms 2 section 3): `rotate:180deg` under `transform:rotate(180deg)` is upright. The product
 * goes back to the seven slots the painter reads. A percentage of one axis cannot become one of the
 * other (they measure different sides), so a turn that is not a half one keeps only its own share. */
void fold_individual_transforms(css_style *o) {
    if (o->indiv_tx == CSS_LEN_UNSET && o->indiv_ty == CSS_LEN_UNSET && o->indiv_tx_pm == 0 &&
        o->indiv_ty_pm == 0 && o->indiv_sx == CSS_LEN_UNSET && o->indiv_sy == CSS_LEN_UNSET &&
        o->indiv_rotate == CSS_LEN_UNSET) return;
    int *pmx = &o->pct[CSS_PCT_TRANSLATE_X], *pmy = &o->pct[CSS_PCT_TRANSLATE_Y];
    int fn = o->transform_tx != CSS_LEN_UNSET || o->transform_ty != CSS_LEN_UNSET || *pmx != 0 ||
             *pmy != 0 || o->transform_sx != CSS_LEN_UNSET || o->transform_sy != CSS_LEN_UNSET ||
             o->transform_rotate != CSS_LEN_UNSET || o->transform_skx != CSS_LEN_UNSET ||
             o->transform_sky != CSS_LEN_UNSET;
    if (!fn) {
        o->transform_tx = o->indiv_tx; o->transform_ty = o->indiv_ty;
        *pmx = o->indiv_tx_pm;         *pmy = o->indiv_ty_pm;
        o->transform_sx = o->indiv_sx; o->transform_sy = o->indiv_sy;
        o->transform_rotate = o->indiv_rotate;
        return;
    }
    const double rad = acos(-1.0) / 180.0;
    double r = or_identity(o->indiv_rotate, 0) * rad;
    double sx = or_identity(o->indiv_sx, 100) / 100.0, sy = or_identity(o->indiv_sy, 100) / 100.0;
    double a = cos(r) * sx, b = sin(r) * sx, c = -sin(r) * sy, d = cos(r) * sy;
    double x = or_identity(o->transform_tx, 0), y = or_identity(o->transform_ty, 0);
    int tx = css_round_clamp(or_identity(o->indiv_tx, 0) + a * x + c * y, -CSS_LEN_MAX, CSS_LEN_MAX);
    int ty = css_round_clamp(or_identity(o->indiv_ty, 0) + b * x + d * y, -CSS_LEN_MAX, CSS_LEN_MAX);
    *pmx = css_round_clamp(o->indiv_tx_pm + a * *pmx, -CSS_PCT_MAX, CSS_PCT_MAX);
    *pmy = css_round_clamp(o->indiv_ty_pm + d * *pmy, -CSS_PCT_MAX, CSS_PCT_MAX);
    double fr = or_identity(o->transform_rotate, 0) * rad;
    double fx = or_identity(o->transform_sx, 100) / 100.0, fy = or_identity(o->transform_sy, 100) / 100.0;
    double kx = tan(or_identity(o->transform_skx, 0) * rad), ky = tan(or_identity(o->transform_sky, 0) * rad);
    const double outer[6] = { a, b, c, d, 0.0, 0.0 };
    const double turn[6] = { cos(fr) * fx, sin(fr) * fx, -sin(fr) * fy, cos(fr) * fy, 0.0, 0.0 };
    const double shear[6] = { 1.0, isfinite(ky) ? ky : 0.0, isfinite(kx) ? kx : 0.0, 1.0, 0.0, 0.0 };
    double linear[6], m[6];
    tr_mul(linear, outer, turn);
    tr_mul(m, linear, shear);
    int zx, zy, rot, msx, msy, skx;
    if (tr_decompose(m, &zx, &zy, &rot, &msx, &msy, &skx)) {
        o->transform_rotate = rot;
        o->transform_sx = msx;
        o->transform_sy = msy;
        o->transform_skx = skx;
        o->transform_sky = CSS_LEN_UNSET;
    } else {                          /* singular: renders nothing, whichever axis collapsed */
        o->transform_sx = 0;
        o->transform_sy = 0;
    }
    o->transform_tx = tx;
    o->transform_ty = ty;
}
