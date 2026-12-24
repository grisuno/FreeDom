/* canvas_text (cvt_) -- implementation. Contract: include/canvas_text.h, spec/canvas_text.md. */
#define _GNU_SOURCE
#include "canvas_text.h"

#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include <fontconfig/fontconfig.h>
#include <ft2build.h>
#include FT_BBOX_H
#include FT_FREETYPE_H
#include FT_MULTIPLE_MASTERS_H
#include FT_OUTLINE_H
#include <harfbuzz/hb.h>
#include <harfbuzz/hb-ot.h>

enum { FACES = 16, QUERIES = 64, MAX_GLYPHS = 8192, FAUX_BOLD_DIV = 24 };
#define F26 64.0
#define SKEW 0.2493            /* tan 14 degrees (CSS Fonts 4 2.4) */

typedef struct face {
    char      *file;
    int        index, var_bold;
    FT_Face    ft;
    hb_blob_t *blob;
    hb_font_t *hb;
    unsigned long used;
} face;

/* A resolved question: family list, style and, for a fallback, the character. */
typedef struct query {
    char *family;
    int   bold, italic;
    uint32_t cp;
    char *file;
    int   index, is_bold, is_italic, variable;
    unsigned long used;
} query;

static struct {
    pthread_mutex_t mu;
    FT_Library lib;
    face  f[FACES];
    query q[QUERIES];
    unsigned long clock;
} G = { .mu = PTHREAD_MUTEX_INITIALIZER };

/* ---- fonts ---- */

static void add_families(FcPattern *pat, const char *list) {
    char one[CVT_MAX_FAMILY + 1];
    for (const char *p = list; *p != '\0';) {
        size_t n = strcspn(p, ","), a = 0, b = n;
        while (a < b && strchr(" \t\"'", p[a]) != NULL) ++a;
        while (b > a && strchr(" \t\"'", p[b - 1]) != NULL) --b;
        if (b > a) {
            memcpy(one, p + a, b - a);
            one[b - a] = '\0';
            FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)(strcmp(one, "system-ui") == 0 ? "sans-serif" : one));
        }
        p += n;
        if (*p == ',') ++p;
    }
}

static int resolve(query *q) {
    FcPattern *pat = FcPatternCreate();
    if (pat == NULL) return -1;
    add_families(pat, q->family);
    FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)"sans-serif");
    FcPatternAddInteger(pat, FC_WEIGHT, q->bold ? FC_WEIGHT_BOLD : FC_WEIGHT_NORMAL);
    FcPatternAddInteger(pat, FC_SLANT, q->italic ? FC_SLANT_ITALIC : FC_SLANT_ROMAN);
    FcPatternAddBool(pat, FC_OUTLINE, FcTrue);
    if (q->cp != 0) {
        FcCharSet *cs = FcCharSetCreate();
        if (cs != NULL) {
            FcCharSetAddChar(cs, q->cp);
            FcPatternAddCharSet(pat, FC_CHARSET, cs);
            FcCharSetDestroy(cs);
        }
    }
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult r;
    FcPattern *m = FcFontMatch(NULL, pat, &r);
    FcPatternDestroy(pat);
    FcChar8 *file = NULL;
    int rc = -1;
    if (m != NULL && FcPatternGetString(m, FC_FILE, 0, &file) == FcResultMatch && file != NULL) {
        int w = 0, s = 0;
        FcBool v = FcFalse;
        FcPatternGetInteger(m, FC_INDEX, 0, &q->index);
        FcPatternGetInteger(m, FC_WEIGHT, 0, &w);
        FcPatternGetInteger(m, FC_SLANT, 0, &s);
        FcPatternGetBool(m, FC_VARIABLE, 0, &v);
        q->is_bold = w >= FC_WEIGHT_DEMIBOLD;
        q->is_italic = s != FC_SLANT_ROMAN;
        q->variable = v == FcTrue;
        q->file = strdup((const char *)file);
        rc = q->file != NULL ? 0 : -1;
    }
    if (m != NULL) FcPatternDestroy(m);
    return rc;
}

static query *ask(const char *family, int bold, int italic, uint32_t cp) {
    query *old = &G.q[0];
    for (int i = 0; i < QUERIES; ++i) {
        query *q = &G.q[i];
        if (q->family != NULL && q->bold == bold && q->italic == italic && q->cp == cp && strcmp(q->family, family) == 0) {
            q->used = ++G.clock;
            return q->file != NULL ? q : NULL;
        }
        if (q->used < old->used) old = q;
    }
    free(old->family);
    free(old->file);
    *old = (query){ .family = strdup(family), .bold = bold, .italic = italic, .cp = cp, .used = ++G.clock };
    return old->family != NULL && resolve(old) == 0 ? old : NULL;
}

static void drop(face *f) {
    if (f->hb != NULL) hb_font_destroy(f->hb);
    if (f->blob != NULL) hb_blob_destroy(f->blob);
    if (f->ft != NULL) FT_Done_Face(f->ft);
    free(f->file);
    memset(f, 0, sizeof *f);
}

/* A variable face set at the bold weight, in both libraries. */
static void set_weight(face *f, double w) {
    FT_MM_Var *mm = NULL;
    if (FT_Get_MM_Var(f->ft, &mm) != 0) return;
    FT_Fixed at[16];
    FT_UInt n = mm->num_axis < 16 ? mm->num_axis : 16;
    int has = 0;
    for (FT_UInt i = 0; i < n; ++i) {
        at[i] = mm->axis[i].def;
        if (mm->axis[i].tag != FT_MAKE_TAG('w', 'g', 'h', 't')) continue;
        FT_Fixed v = (FT_Fixed)(w * 65536.0);
        at[i] = v > mm->axis[i].maximum ? mm->axis[i].maximum : v;
        has = 1;
    }
    FT_Done_MM_Var(G.lib, mm);
    if (!has || FT_Set_Var_Design_Coordinates(f->ft, n, at) != 0) return;
    hb_variation_t v = { HB_TAG('w', 'g', 'h', 't'), (float)w };
    hb_font_set_variations(f->hb, &v, 1);
}

static face *open_face(const query *q) {
    int var_bold = q->variable && q->bold;
    face *old = &G.f[0];
    for (int i = 0; i < FACES; ++i) {
        face *f = &G.f[i];
        if (f->file != NULL && f->index == q->index && f->var_bold == var_bold && strcmp(f->file, q->file) == 0) {
            f->used = ++G.clock;
            return f;
        }
        if (f->used < old->used) old = f;
    }
    drop(old);
    if (G.lib == NULL && FT_Init_FreeType(&G.lib) != 0) { G.lib = NULL; return NULL; }
    old->blob = hb_blob_create_from_file(q->file);
    unsigned len = 0;
    const char *bytes = old->blob != NULL ? hb_blob_get_data(old->blob, &len) : NULL;
    if (len == 0 || FT_New_Memory_Face(G.lib, (const FT_Byte *)bytes, (FT_Long)len, q->index & 0xffff, &old->ft) != 0) {
        old->ft = NULL;
        drop(old);
        return NULL;
    }
    hb_face_t *hf = hb_face_create(old->blob, (unsigned)q->index & 0xffffu);
    old->hb = hb_font_create(hf);
    hb_face_destroy(hf);
    hb_ot_font_set_funcs(old->hb);
    old->file = strdup(q->file);
    old->index = q->index;
    old->var_bold = var_bold;
    old->used = ++G.clock;
    if (old->file == NULL || !FT_IS_SCALABLE(old->ft)) { drop(old); return NULL; }
    if (var_bold) set_weight(old, 700.0);
    return old;
}

/* ---- outlines ---- */

typedef struct pen {
    float *p;
    size_t n, cap;
    double x, y;
    int open, bad;
} pen;

static void put(pen *w, int code, const FT_Vector *const *pt, int npt) {
    size_t need = 1u + 2u * (size_t)npt;
    if (w->bad || w->n + need > CVT_MAX_PATH) { w->bad = 1; return; }
    if (w->n + need > w->cap) {
        size_t c = w->cap ? w->cap * 2 : 1024;
        float *g = (float *)realloc(w->p, c * sizeof *g);
        if (g == NULL) { w->bad = 1; return; }
        w->p = g;
        w->cap = c;
    }
    w->p[w->n++] = (float)code;
    for (int i = 0; i < npt; ++i) {
        w->p[w->n++] = (float)(w->x + (double)pt[i]->x / F26);
        w->p[w->n++] = (float)(w->y - (double)pt[i]->y / F26);
    }
}

static void shut(pen *w) { if (w->open) put(w, CVT_CLOSE, NULL, 0); w->open = 0; }
static int on_move(const FT_Vector *a, void *v) { pen *w = v; shut(w); put(w, CVT_MOVE, &a, 1); w->open = 1; return w->bad; }
static int on_line(const FT_Vector *a, void *v) { put(v, CVT_LINE, &a, 1); return ((pen *)v)->bad; }
static int on_quad(const FT_Vector *a, const FT_Vector *b, void *v) {
    const FT_Vector *p[2] = { a, b };
    put(v, CVT_QUAD, p, 2);
    return ((pen *)v)->bad;
}
static int on_cubic(const FT_Vector *a, const FT_Vector *b, const FT_Vector *c, void *v) {
    const FT_Vector *p[3] = { a, b, c };
    put(v, CVT_CUBIC, p, 3);
    return ((pen *)v)->bad;
}

static void ink(cvt_metrics *m, int *has, double l, double t, double r, double b) {
    if (!*has) { m->left = l; m->top = t; m->right = r; m->bottom = b; *has = 1; return; }
    if (l < m->left) m->left = l;
    if (t < m->top) m->top = t;
    if (r > m->right) m->right = r;
    if (b > m->bottom) m->bottom = b;
}

/* One glyph with its origin at the pen. */
static void glyph(face *f, const query *q, unsigned gid, double px, pen *w, cvt_metrics *m, int *has, int outline) {
    static const FT_Outline_Funcs FN = { on_move, on_line, on_quad, on_cubic, 0, 0 };
    if (FT_Load_Glyph(f->ft, gid, FT_LOAD_NO_HINTING | FT_LOAD_NO_BITMAP) != 0 ||
        f->ft->glyph->format != FT_GLYPH_FORMAT_OUTLINE || f->ft->glyph->outline.n_points == 0)
        return;
    FT_Outline *o = &f->ft->glyph->outline;
    if (q->bold && !q->is_bold && !f->var_bold) FT_Outline_Embolden(o, (FT_Pos)(px * F26 / FAUX_BOLD_DIV));
    if (q->italic && !q->is_italic) {
        FT_Matrix s = { 0x10000, (FT_Fixed)(SKEW * 65536.0), 0, 0x10000 };
        FT_Outline_Transform(o, &s);
    }
    FT_BBox b;
    if (FT_Outline_Get_BBox(o, &b) != 0) return;
    ink(m, has, w->x + (double)b.xMin / F26, w->y - (double)b.yMax / F26, w->x + (double)b.xMax / F26, w->y - (double)b.yMin / F26);
    if (!outline) return;
    (void)FT_Outline_Decompose(o, &FN, w);
    shut(w);
}

/* Shapes [s, s+n), of one script and direction, in one face at the pen. */
static int run(const query *q, const cvt_req *rq, const char *text, size_t s, size_t n, hb_direction_t dir, hb_script_t script,
               pen *w, cvt_metrics *m, int *has) {
    face *f = open_face(q);
    if (f == NULL || FT_Set_Char_Size(f->ft, 0, (FT_F26Dot6)(rq->px * F26 + .5), 72, 72) != 0) return -1;
    int scale = (int)(rq->px * F26 + .5);
    hb_font_set_scale(f->hb, scale, scale);
    if (m->ascent == 0.0 && m->descent == 0.0) {
        hb_font_extents_t e;
        if (hb_font_get_h_extents(f->hb, &e)) { m->ascent = e.ascender / F26; m->descent = -e.descender / F26; }
    }
    hb_buffer_t *b = hb_buffer_create();
    static const char *const OT[] = { "ot", NULL };          /* a font never picks its shaper */
    hb_buffer_add_utf8(b, text, (int)rq->text_len, (unsigned)s, (int)n);
    hb_buffer_set_direction(b, dir);
    hb_buffer_set_script(b, script);
    hb_buffer_set_language(b, hb_language_get_default());
    int rc = hb_shape_full(f->hb, b, NULL, 0, OT) ? 0 : -1;
    unsigned ng = 0;
    const hb_glyph_info_t *gi = hb_buffer_get_glyph_infos(b, &ng);
    const hb_glyph_position_t *gp = hb_buffer_get_glyph_positions(b, &ng);
    if (ng > MAX_GLYPHS) rc = -1;
    for (unsigned i = 0; rc == 0 && i < ng; ++i) {
        double x0 = w->x;
        w->x += gp[i].x_offset / F26;
        w->y = -gp[i].y_offset / F26;
        glyph(f, q, gi[i].codepoint, rq->px, w, m, has, rq->outline != 0);
        w->x = x0 + gp[i].x_advance / F26;
        if (i + 1 == ng || gi[i + 1].cluster != gi[i].cluster) w->x += rq->letter_spacing;
    }
    hb_buffer_destroy(b);
    return w->bad ? -1 : rc;
}

/* The next character of valid UTF-8, or U+FFFD and one byte. */
static uint32_t next_cp(const char *s, size_t n, size_t *len) {
    const unsigned char *u = (const unsigned char *)s;
    int k = u[0] < 0x80 ? 1 : (u[0] >> 5) == 6 ? 2 : (u[0] >> 4) == 14 ? 3 : (u[0] >> 3) == 30 ? 4 : 0;
    *len = 1;
    if (k == 0 || (size_t)k > n) return 0xfffd;
    uint32_t c = k == 1 ? u[0] : u[0] & (0x7fu >> k);
    for (int i = 1; i < k; ++i) {
        if ((u[i] & 0xc0) != 0x80) return 0xfffd;
        c = c << 6 | (u[i] & 0x3f);
    }
    *len = (size_t)k;
    return c;
}

/* Characters that stay in the run before them whatever its face holds. */
static int sticks(uint32_t c) {
    return c <= 0x20 || (c >= 0x300 && c < 0x370) || (c >= 0x200b && c <= 0x200f) || (c >= 0xfe00 && c <= 0xfe0f) || c == 0x20e3;
}

/* One character, then (compacted in place) one run of them: fallback 0 is the author's own font,
 * else the character whose fallback face draws the run. */
typedef struct item {
    uint32_t off, len, cp, fallback;
    hb_script_t script;
    signed char level, dir;                  /* dir: 1 rtl, 0 ltr, 2 number, -1 neutral */
} item;

static signed char dir_of(uint32_t c) {
    hb_unicode_funcs_t *u = hb_unicode_funcs_get_default();
    switch (hb_unicode_general_category(u, c)) {
        case HB_UNICODE_GENERAL_CATEGORY_DECIMAL_NUMBER: return 2;
        case HB_UNICODE_GENERAL_CATEGORY_LOWERCASE_LETTER: case HB_UNICODE_GENERAL_CATEGORY_MODIFIER_LETTER:
        case HB_UNICODE_GENERAL_CATEGORY_OTHER_LETTER: case HB_UNICODE_GENERAL_CATEGORY_TITLECASE_LETTER:
        case HB_UNICODE_GENERAL_CATEGORY_UPPERCASE_LETTER:
            return hb_script_get_horizontal_direction(hb_unicode_script(u, c)) == HB_DIRECTION_RTL;
        default: return -1;
    }
}

static int neutral_script(hb_script_t s) {
    return s == HB_SCRIPT_COMMON || s == HB_SCRIPT_INHERITED || s == HB_SCRIPT_UNKNOWN || s == HB_SCRIPT_INVALID;
}

/* Levels of UAX #9 without explicit embeddings: a number after rtl text is ltr inside it, and what
 * has no direction takes that of its two neighbours when they agree, else the base. */
static void levels(item *v, size_t n, int rtl) {
    int strong = rtl;
    for (size_t i = 0; i < n; ++i) {
        if (v[i].dir == 0 || v[i].dir == 1) strong = v[i].dir;
        else if (v[i].dir == 2 && strong == 0) v[i].dir = 0;
    }
    for (size_t i = 0; i < n;) {
        if (v[i].dir >= 0) { v[i].level = v[i].dir == 0 ? (signed char)(rtl ? 2 : 0) : v[i].dir; ++i; continue; }
        size_t e = i;
        while (e < n && v[e].dir < 0) ++e;
        int l = i > 0 ? v[i - 1].dir != 0 : rtl, r = e < n ? v[e].dir != 0 : rtl, d = l == r ? l : rtl;
        for (; i < e; ++i) v[i].level = (signed char)(d ? 1 : rtl ? 2 : 0);
    }
    hb_script_t s = HB_SCRIPT_LATIN;
    for (size_t i = 0; i < n; ++i) if (!neutral_script(v[i].script)) { s = v[i].script; break; }
    for (size_t i = 0; i < n; ++i) if (neutral_script(v[i].script)) v[i].script = s; else s = v[i].script;
}

static void flip(item *v, size_t a, size_t b) {
    while (a + 1 < b) { item t = v[a]; v[a++] = v[--b]; v[b] = t; }
}

/* UAX #9 L2 over whole runs. */
static void reorder(item *v, size_t n) {
    for (int l = 2; l >= 1; --l)
        for (size_t i = 0; i < n; ++i) {
            size_t e = i;
            while (e < n && v[e].level >= l) ++e;
            if (e > i) { flip(v, i, e); i = e; }
        }
}

/* The face each character is drawn with, and the characters gathered into runs. How many, or 0. */
static size_t gather(item *v, size_t n, const char *family, int bold, int italic) {
    query *own = ask(family, bold, italic, 0);
    if (own == NULL) return 0;
    size_t k = 0;
    for (size_t i = 0; i < n; ++i) {
        uint32_t fb = 0;
        if (sticks(v[i].cp)) fb = i > 0 ? v[k - 1].fallback : 0;
        else {
            const face *mf = open_face(own);
            if (mf == NULL) return 0;
            if (FT_Get_Char_Index(mf->ft, v[i].cp) == 0) {
                fb = v[i].cp;
                if (k > 0 && v[k - 1].fallback != 0) {          /* the run's face may hold it too */
                    query *last = ask(family, bold, italic, v[k - 1].fallback);
                    const face *lf = last != NULL ? open_face(last) : NULL;
                    if (lf != NULL && FT_Get_Char_Index(lf->ft, v[i].cp) != 0) fb = v[k - 1].fallback;
                    own = ask(family, bold, italic, 0);
                    if (own == NULL) return 0;
                }
            }
        }
        if (k > 0 && v[k - 1].fallback == fb && v[k - 1].level == v[i].level && v[k - 1].script == v[i].script) {
            v[k - 1].len += v[i].len;
            continue;
        }
        item it = v[i];
        it.fallback = fb;
        v[k++] = it;
    }
    return k;
}

int cvt_layout(const cvt_req *rq, const char *family, const char *text, cvt_metrics *m, float **path) {
    if (path != NULL) *path = NULL;
    if (!cvt_req_ok(rq) || family == NULL || text == NULL || m == NULL || path == NULL) return -1;
    memset(m, 0, sizeof *m);
    item *v = (item *)calloc((size_t)rq->text_len + 1, sizeof *v);
    if (v == NULL) return -1;
    size_t n = 0;
    for (size_t i = 0; i < rq->text_len; ++n) {
        size_t len = 0;
        uint32_t cp = next_cp(text + i, rq->text_len - i, &len);
        v[n] = (item){ .off = (uint32_t)i, .len = (uint32_t)len, .cp = cp, .dir = dir_of(cp),
                       .script = hb_unicode_script(hb_unicode_funcs_get_default(), cp) };
        i += len;
    }
    levels(v, n, rq->rtl != 0);
    pen w = { 0 };
    int has = 0, bold = rq->bold != 0, italic = rq->italic != 0;
    pthread_mutex_lock(&G.mu);
    const query *q = ask(family, bold, italic, 0);
    /* The font's own metrics, whatever the text falls back to. */
    int rc = q != NULL ? run(q, rq, text, 0, 0, HB_DIRECTION_LTR, HB_SCRIPT_LATIN, &w, m, &has) : -1;
    size_t k = rc == 0 ? gather(v, n, family, bold, italic) : 0;
    if (rc == 0 && n > 0 && k == 0) rc = -1;
    reorder(v, k);
    for (size_t i = 0; rc == 0 && i < k; ++i) {
        q = ask(family, bold, italic, v[i].fallback);
        rc = q == NULL ? -1 : run(q, rq, text, v[i].off, v[i].len, v[i].level == 1 ? HB_DIRECTION_RTL : HB_DIRECTION_LTR,
                                  v[i].script, &w, m, &has);
    }
    pthread_mutex_unlock(&G.mu);
    free(v);
    if (rc != 0 || w.n == 0) { free(w.p); w.p = NULL; w.n = 0; }
    m->advance = w.x;
    m->npath = (uint32_t)w.n;
    *path = w.p;
    return rc;
}
