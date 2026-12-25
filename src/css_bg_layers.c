/* The layers of `background` (CSS Backgrounds 3 section 2.4). Two are painted: the first that names an
 * image this engine draws, and the next. spec/css_bg_layers.md. */
#include "css_internal.h"

#include <stdlib.h>
#include <string.h>

int css_layer_slot(int prop, int base) {
    switch (prop) {
        case P_BG_REPEAT: return base + CSS_MG_REPEAT;
        case P_BG_SIZE:   return base + CSS_MG_SIZE;
        case P_BG_SIZE_W: return base + CSS_MG_SIZE_W;
        case P_BG_SIZE_H: return base + CSS_MG_SIZE_H;
        case P_BG_POS_X:  return base + CSS_MG_POS_X;
        case P_BG_POS_Y:  return base + CSS_MG_POS_Y;
        case P_PCT_FIRST + CSS_PCT_BG_SIZE_W: return base + CSS_MG_SIZE_WP;
        case P_PCT_FIRST + CSS_PCT_BG_SIZE_H: return base + CSS_MG_SIZE_HP;
        case P_PCT_FIRST + CSS_PCT_BG_POS_X:  return base + CSS_MG_POS_XP;
        case P_PCT_FIRST + CSS_PCT_BG_POS_Y:  return base + CSS_MG_POS_YP;
        default: return -1;
    }
}

int css_remap_layer(css_decl *dst, int n, int base) {
    for (int k = 0; k < n; ++k) {
        int m = css_layer_slot(dst[k].prop, base);
        if (m < 0) return 0;               /* an unexpected slot: drop rather than leak */
        dst[k].prop = m;
    }
    return n;
}

static int one(css_decl *dst, int cap, int prop, int ival) {
    if (cap < 1) return 0;
    dst[0].prop = prop;
    dst[0].ival = ival;
    return 1;
}

/* The item after the first top-level comma, or NULL. */
static const char *next_item(const char *v) {
    size_t n = comma_item_len(v);
    return v[n] == ',' ? v + n + 1 : NULL;
}

int cbl_geometry(const char *prop, const char *val, css_decl *dst, int cap) {
    char item[2][CSS_VAL_TOK_MAX];
    const char *second = css_wide_keyword(val) ? NULL : next_item(val);
    first_comma_item(val, item[0], sizeof item[0]);
    if (second != NULL) first_comma_item(second, item[1], sizeof item[1]);
    if (strcmp(prop, "background-repeat") == 0) {
        int r = interp_bg_repeat2(item[0]);
        int r2 = second != NULL ? interp_bg_repeat2(item[1]) : r;
        if (r < 0 || r2 < 0 || cap < 2) return 0;
        return one(dst, cap, P_BG_REPEAT, r) + one(dst + 1, cap - 1, P_BG2_GEO0 + CSS_MG_REPEAT, r2);
    }
    int size = strcmp(prop, "background-size") == 0;
    int (*expand)(const char *, css_decl *, int) = size ? expand_bg_size : expand_bg_position;
    int n = expand(item[0], dst, cap);
    if (n <= 0 || cap - n < 1) return n;
    int m = 0;
    if (second != NULL) {
        m = css_remap_layer(dst + n, expand(item[1], dst + n, cap - n), P_BG2_GEO0);
        if (m <= 0) return 0;               /* one bad item invalidates the list */
    }
    return n + m + one(dst + n + m, cap - n - m, size ? P_BG2_SIZE_N : P_BG2_POS_N, m > 0 ? 2 : 1);
}

/* What an expanded layer holds: 1 a url, 2 a gradient, 0 neither. */
static int image_kind(const css_decl *d, int n) {
    int kind = 0;
    for (int k = 0; k < n; ++k) {
        if (d[k].prop == P_BG_IMAGE_URL && d[k].ival >= 0) return 1;
        if (d[k].prop == P_BG_GRAD_N && d[k].ival >= 2) kind = 2;
    }
    return kind;
}

/* Adds to the n declarations of the first painted layer (`kind`) those of the first later one it can be
 * painted with: a url goes behind, a gradient only behind a url. Two gradients share one set of slots. */
static int add_second(const char *rest, int kind, int shorthand, css_decl *dst, int n, int cap,
                      char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    int url2 = -1, m = 0;
    size_t len = rest != NULL ? strlen(rest) : 0;
    char *item = (rest != NULL && kind != 0) ? (char *)malloc(len + 1) : NULL;
    for (; item != NULL && rest != NULL && m == 0; rest = next_item(rest)) {
        css_decl t[CSS_DECL_SLOTS_MIN];
        memset(t, 0, sizeof t);
        first_comma_item(rest, item, len + 1);
        int tn = shorthand ? expand_background(item, t, (int)CSS_DECL_SLOTS_MIN, urltab, nurl, urlcap)
                           : expand_bg_image(item, t, (int)CSS_DECL_SLOTS_MIN, urltab, nurl, urlcap);
        int k2 = image_kind(t, tn);
        if (k2 == 0 || (k2 == 2 && kind == 2)) continue;
        int g = 0;
        for (int k = 0; k < tn; ++k) {
            if (t[k].prop == P_BG_IMAGE_URL) { if (k2 == 1) url2 = t[k].ival; continue; }
            if (k2 == 2 && t[k].prop != P_BG && t[k].prop != P_BG_ALPHA) t[g++] = t[k];
        }
        if (g > 0) {                         /* the first layer said "no gradient": this one speaks for both */
            int w = 0;
            for (int k = 0; k < n; ++k) if (dst[k].prop != P_BG_GRAD_N) dst[w++] = dst[k];
            if (cap - w < g) break;
            memcpy(dst + w, t, (size_t)g * sizeof *t);
            n = w + g;
        }
        m = 1;
        if (shorthand) {
            css_decl geo[CSS_MASK_GEO_N];
            memset(geo, 0, sizeof geo);
            int q = css_remap_layer(geo, expand_background_layer(item, geo, CSS_MASK_GEO_N), P_BG2_GEO0);
            if (cap - n < q + 2) break;
            memcpy(dst + n, geo, (size_t)q * sizeof *geo);
            n += q;
            n += one(dst + n, cap - n, P_BG2_SIZE_N, 2);
            n += one(dst + n, cap - n, P_BG2_POS_N, 2);
        }
    }
    free(item);
    return n + one(dst + n, cap - n, P_BG_IMAGE_URL2, url2);
}

int cbl_image(const char *val, css_decl *dst, int cap, char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    const char *rest = next_item(val);
    if (rest == NULL) {
        int n = expand_bg_image(val, dst, cap, urltab, nurl, urlcap);
        return n > 0 ? n + one(dst + n, cap - n, P_BG_IMAGE_URL2, -1) : n;
    }
    size_t len = strlen(val);
    char *item = (len != (size_t)-1) ? (char *)malloc(len + 1) : NULL;
    if (item == NULL) return 0;
    int n = 0, kind = 0, first_has_image = 0;
    for (const char *v = val; v != NULL && kind == 0; v = next_item(v)) {
        first_comma_item(v, item, len + 1);
        n = expand_bg_image(item, dst, cap, urltab, nurl, urlcap);
        kind = image_kind(dst, n);
        if (v == val) first_has_image = kind != 0;
        rest = next_item(v);
    }
    free(item);
    if (kind == 1 && !first_has_image) {
        /* `none, url(x)`: the picture stays the second layer, with the second geometry. */
        for (int k = 0; k < n; ++k) {
            if (dst[k].prop != P_BG_IMAGE_URL) continue;
            const int url = dst[k].ival;
            dst[k].ival = -1;
            return n + one(dst + n, cap - n, P_BG_IMAGE_URL2, url);
        }
    }
    return n > 0 ? add_second(rest, kind, 0, dst, n, cap, urltab, nurl, urlcap) : n;
}

int cbl_second_of_shorthand(const char *val, css_decl *dst, int n, int cap,
                            char (*urltab)[CSS_URL_MAX], size_t *nurl, size_t urlcap) {
    return add_second(next_item(val), image_kind(dst, n), 1, dst, n, cap, urltab, nurl, urlcap);
}

void cbl_resolve(const css_style *cs, int geo[CSS_MASK_GEO_N]) {
    const int first[CSS_MASK_GEO_N] = {
        cs->bg_repeat, cs->bg_size, cs->bg_size_w, cs->bg_size_h, cs->pct[CSS_PCT_BG_SIZE_W],
        cs->pct[CSS_PCT_BG_SIZE_H], cs->bg_pos_x, cs->bg_pos_y, cs->pct[CSS_PCT_BG_POS_X], cs->pct[CSS_PCT_BG_POS_Y] };
    for (int k = 0; k < CSS_MASK_GEO_N; ++k) {
        int own = k == CSS_MG_REPEAT ? cs->bg2_geo[k] != CSS_BGR_UNSET : (k < CSS_MG_POS_X ? cs->bg2_size_n : cs->bg2_pos_n) == 2;
        geo[k] = own ? cs->bg2_geo[k] : first[k];
    }
}
