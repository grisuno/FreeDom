/*
 * css_keyframes -- where CSS motion meets the cascade (spec/motion.md 2): the animation-* and
 * transition-* declarations, @keyframes, and a computed style as the numbers the painter moves.
 */
#include "css_internal.h"

#include <stdlib.h>
#include <string.h>

static const int SLOT[CMO_LISTS] = {
    P_ANIM_NAME, P_ANIM_DURATION, P_ANIM_DELAY, P_ANIM_TIMING, P_ANIM_ITERS, P_ANIM_DIR, P_ANIM_FILL, P_ANIM_PLAY,
    P_TRANSITION_PROPERTY, P_TRANSITION_DURATION, P_TRANSITION_DELAY, P_TRANSITION_TIMING };

int css_motion_list(int slot) {
    for (int i = 0; i < CMO_LISTS; ++i) if (SLOT[i] == slot) return i;
    return -1;
}

/* The text goes to the content pool, once per distinct text: a design system repeats the same few. */
static void emit(css_decl *d, int list, const char *txt, char (*tab)[CSS_URL_MAX], size_t *n, size_t cap) {
    d->prop = SLOT[list];
    d->ival = -1;
    size_t len = strlen(txt) + 1;
    for (size_t i = 0; i < *n && tab != NULL; ++i)
        if (memcmp(tab[i], txt, len) == 0) { d->ival = (int)i; return; }
    if (tab == NULL || *n >= cap) return;
    memset(tab[*n], 0, CSS_URL_MAX);
    memcpy(tab[*n], txt, len);
    d->ival = (int)(*n)++;
}

int expand_motion(const char *prop, const char *val, css_decl *dst, int cap,
                  char (*tab)[CSS_URL_MAX], size_t *n, size_t tabcap) {
    int list = cmo_longhand(prop);
    if (list >= 0) {
        if (cap < 1 || strlen(val) >= CMO_TEXT || !cmo_set(NULL, list, val)) return 0;
        emit(&dst[0], list, val, tab, n, tabcap);
        return 1;
    }
    char out[CMO_LISTS][CMO_TEXT];
    int tr = strcmp(prop, "transition") == 0, k = 0;
    if (!cmo_shorthand(val, tr, out)) return 0;
    for (int l = tr ? CMO_TPROP : 0; l < (tr ? CMO_LISTS : CMO_TPROP); ++l) {
        if (k >= cap) return 0;
        emit(&dst[k++], l, out[l], tab, n, tabcap);
    }
    return k;
}

void css_motion_vals(const css_style *s, cmo_vals *o) {
#define PX(f)  (s->f != CSS_LEN_UNSET ? (float)s->f : 0.f)
#define PC(f)  (s->f != CSS_LEN_UNSET ? (float)s->f / 100.f : 1.f)
    memset(o, 0, sizeof *o);
    o->mask = CMO_G_ALL;
    o->v[CMO_V_OPACITY] = s->opacity >= 0 ? (float)s->opacity / 100.f : 1.f;
    o->v[CMO_V_TX] = PX(transform_tx);
    o->v[CMO_V_TY] = PX(transform_ty);
    o->v[CMO_V_TXP] = (float)s->pct[CSS_PCT_TRANSLATE_X] / 1000.f;
    o->v[CMO_V_TYP] = (float)s->pct[CSS_PCT_TRANSLATE_Y] / 1000.f;
    o->v[CMO_V_SX] = PC(transform_sx);
    o->v[CMO_V_SY] = PC(transform_sy);
    o->v[CMO_V_ROT] = PX(transform_rotate);
    o->v[CMO_V_SKX] = PX(transform_skx);
    o->v[CMO_V_SKY] = PX(transform_sky);
    if (s->background >= 0) {
        float a = s->bg_alpha == CSS_LEN_UNSET ? 1.f : (float)s->bg_alpha / 100.f;
        o->v[CMO_V_BG_R] = (float)(s->background >> 16 & 255) / 255.f * a;
        o->v[CMO_V_BG_G] = (float)(s->background >> 8 & 255) / 255.f * a;
        o->v[CMO_V_BG_B] = (float)(s->background & 255) / 255.f * a;
        o->v[CMO_V_BG_A] = a;
    }
    o->v[CMO_V_BX] = PX(bg_pos_x);
    o->v[CMO_V_BY] = PX(bg_pos_y);
    o->v[CMO_V_BXP] = (float)s->pct[CSS_PCT_BG_POS_X] / 1000.f;
    o->v[CMO_V_BYP] = (float)s->pct[CSS_PCT_BG_POS_Y] / 1000.f;
#undef PX
#undef PC
}

/* A length with its percentage: equal iff both are. none: what an undeclared one is. */
static int32_t len_x(const css_style *s, int px, int pct, int32_t none) {
    if (px == CSS_LEN_AUTO || (px == CSS_LEN_UNSET && s->pct[pct] == 0)) return none;
    uint32_t v = (uint32_t)(px == CSS_LEN_UNSET ? 0 : px) + (uint32_t)s->pct[pct] * 65599u;
    return v == (uint32_t)CMO_X_NONE ? 0 : (int32_t)v;
}

static int32_t mix_x(const int *v, int n) {
    int32_t h = (int32_t)(cmo_hash((const char *)v, (size_t)n * sizeof *v) & 0x7fffffffu);
    return h;
}

void css_motion_x(const css_style *s, int32_t o[CMO_NX]) {
    const int32_t N = CMO_X_NONE;
    o[CMO_X_COLOR] = s->color >= 0 ? s->color : N;
    o[CMO_X_WIDTH] = len_x(s, s->width, CSS_PCT_WIDTH, N);
    o[CMO_X_HEIGHT] = len_x(s, s->height, CSS_PCT_HEIGHT, N);
    o[CMO_X_MIN_WIDTH] = len_x(s, s->min_width, CSS_PCT_MIN_WIDTH, N);
    o[CMO_X_MIN_HEIGHT] = len_x(s, s->min_height, CSS_PCT_MIN_HEIGHT, N);
    o[CMO_X_MAX_WIDTH] = len_x(s, s->max_width, CSS_PCT_MAX_WIDTH, N);
    o[CMO_X_MAX_HEIGHT] = len_x(s, s->max_height, CSS_PCT_MAX_HEIGHT, N);
    o[CMO_X_TOP] = len_x(s, s->inset_top, CSS_PCT_INSET_TOP, N);
    o[CMO_X_RIGHT] = len_x(s, s->inset_right, CSS_PCT_INSET_RIGHT, N);
    o[CMO_X_BOTTOM] = len_x(s, s->inset_bottom, CSS_PCT_INSET_BOTTOM, N);
    o[CMO_X_LEFT] = len_x(s, s->inset_left, CSS_PCT_INSET_LEFT, N);
    o[CMO_X_MARGIN_TOP] = len_x(s, s->margin_top, CSS_PCT_MARGIN_TOP, 0);
    o[CMO_X_MARGIN_RIGHT] = len_x(s, s->margin_right, CSS_PCT_MARGIN_RIGHT, 0);
    o[CMO_X_MARGIN_BOTTOM] = len_x(s, s->margin_bottom, CSS_PCT_MARGIN_BOTTOM, 0);
    o[CMO_X_MARGIN_LEFT] = len_x(s, s->margin_left, CSS_PCT_MARGIN_LEFT, 0);
    o[CMO_X_PADDING_TOP] = len_x(s, s->pad_top, CSS_PCT_PAD_TOP, 0);
    o[CMO_X_PADDING_RIGHT] = len_x(s, s->pad_right, CSS_PCT_PAD_RIGHT, 0);
    o[CMO_X_PADDING_BOTTOM] = len_x(s, s->pad_bottom, CSS_PCT_PAD_BOTTOM, 0);
    o[CMO_X_PADDING_LEFT] = len_x(s, s->pad_left, CSS_PCT_PAD_LEFT, 0);
    o[CMO_X_VISIBILITY] = s->visibility == CSS_VIS_HIDDEN || s->visibility == CSS_VIS_COLLAPSE;
    const int sh[] = { s->box_shadow_color, s->box_shadow_n, s->box_shadow_inset, s->shadow2_dx, s->shadow2_dy, s->shadow2_blur, s->shadow2_spread };
    o[CMO_X_BOX_SHADOW] = mix_x(sh, 7);
    const int bc[] = { s->border_top_color, s->border_right_color, s->border_bottom_color, s->border_left_color };
    o[CMO_X_BORDER_COLOR] = mix_x(bc, 4);
    const int br[] = { s->border_radius, s->border_radius_tr, s->border_radius_br, s->border_radius_bl,
                       s->pct[CSS_PCT_RADIUS_TL], s->pct[CSS_PCT_RADIUS_TR], s->pct[CSS_PCT_RADIUS_BR], s->pct[CSS_PCT_RADIUS_BL] };
    o[CMO_X_BORDER_RADIUS] = mix_x(br, 8);
    const int fi[] = { s->filter_blur, s->filter_grayscale, s->filter_brightness, s->filter_contrast, s->filter_sepia,
                       s->filter_invert, s->filter_saturate, s->filter_hue_rotate, s->filter_drop_color };
    o[CMO_X_FILTER] = mix_x(fi, 9);
}

/* Which groups a stop's declarations set. */
static uint32_t groups_of(const css_decl *d, int n) {
    uint32_t g = 0;
    for (int i = 0; i < n; ++i) {
        int p = d[i].prop;
        if (p == P_OPACITY) g |= CMO_G_OPACITY;
        else if (p == P_BG) g |= CMO_G_BG;
        else if (p == P_BG_POS_X || p == P_BG_POS_Y || p == P_PCT_FIRST + CSS_PCT_BG_POS_X || p == P_PCT_FIRST + CSS_PCT_BG_POS_Y) g |= CMO_G_BGPOS;
        else if ((p >= P_TRANSFORM_TX && p <= P_TRANSFORM_SKY) || p == P_INDIV_TX || p == P_INDIV_TY || p == P_INDIV_TX_PM || p == P_INDIV_TY_PM ||
                 p == P_INDIV_SX || p == P_INDIV_SY || p == P_INDIV_ROTATE) g |= CMO_G_TRANSFORM;
    }
    return g;
}

static cmo_kf *kf_slot(css_sheet *sh) {
    if (sh->nkf == sh->kfcap) {
        size_t c = sh->kfcap ? sh->kfcap * 2 : 8;
        cmo_kf *g = sh->nkf < CMO_MAX_KF ? (cmo_kf *)realloc(sh->kf, c * sizeof *g) : NULL;
        if (g == NULL) return NULL;
        sh->kf = g;
        sh->kfcap = c;
    }
    memset(&sh->kf[sh->nkf], 0, sizeof *sh->kf);
    return &sh->kf[sh->nkf];
}

static int ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

void css_parse_keyframes(css_sheet *sh, const char *s, size_t name, size_t open, size_t end, css_drop_log *log) {
    while (name < open && ws(s[name])) ++name;
    size_t ne = open;
    while (ne > name && ws(s[ne - 1])) --ne;
    if (ne - name >= 2 && (s[name] == '"' || s[name] == '\'') && s[ne - 1] == s[name]) { ++name; --ne; }
    cmo_kf *kf = ne > name ? kf_slot(sh) : NULL;
    if (kf == NULL) return;
    kf->name = cmo_hash(s + name, ne - name);
    for (size_t p = open + 1; p < end;) {
        size_t sel = p;
        while (p < end && s[p] != '{') ++p;
        size_t db = p + 1, de = db;
        while (de < end && s[de] != '}') ++de;
        if (p >= end) break;
        css_decl d[CSS_MAX_KEYFRAME_DECLS] = { { 0 } };      /* V-002 */
        const cvr_scope vs = { &sh->vars, NULL, NULL, &sh->initial };
        char urls[CSS_INLINE_BG_URLS][CSS_URL_MAX], txt[CSS_INLINE_BG_URLS][CSS_URL_MAX];
        size_t nu = 0, nt = 0;
        int n = (int)interpret_decls(s + db, de - db, d, CSS_MAX_KEYFRAME_DECLS, &vs, NULL, urls, &nu, CSS_INLINE_BG_URLS, txt, &nt,
                                     CSS_INLINE_BG_URLS, log);
        css_style st = css_style_of_decls(d, n, (const char (*)[CSS_URL_MAX])urls, (const char (*)[CSS_URL_MAX])txt);
        cmo_vals v;
        css_motion_vals(&st, &v);
        v.mask = groups_of(d, n);
        const cmo_ease *e = st.motion.n[CMO_EASE] > 0 ? &st.motion.ease[0] : NULL;
        for (size_t a = sel; a < p;) {                       /* 0%, 50%, to */
            while (a < p && (ws(s[a]) || s[a] == ',')) ++a;
            size_t b = a;
            while (b < p && s[b] != ',') ++b;
            char t[32];
            size_t tn = b - a < sizeof t - 1 ? b - a : sizeof t - 1;
            memcpy(t, s + a, tn);
            while (tn > 0 && ws(t[tn - 1])) --tn;
            t[tn] = '\0';
            double at;
            const char *rest;
            if (csel_ci_eq(t, "from")) cmo_kf_add(kf, 0.0, &v, e);
            else if (csel_ci_eq(t, "to")) cmo_kf_add(kf, 1.0, &v, e);
            else if (parse_num(t, &at, &rest) && strcmp(rest, "%") == 0) cmo_kf_add(kf, at / 100.0, &v, e);
            a = b;
        }
        p = de + 1;
    }
    ++sh->nkf;
}

const cmo_kf *css_keyframes(const css_sheet *sheet, size_t *n) {
    *n = sheet != NULL ? sheet->nkf : 0;
    return sheet != NULL ? sheet->kf : NULL;
}
