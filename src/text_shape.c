/*
 * text_shape (tsh_) — HarfBuzz shaping for the trusted-side painter.
 *
 * Resolves a LOCAL font per generic family bucket (fontconfig), parses it with
 * FreeType (for Cairo glyph rendering) and HarfBuzz (for shaping) from the same
 * in-memory font program so glyph ids agree, then shapes hostile UTF-8 into
 * cairo_glyph_t positions. Trusted-side only; never runs in the confined worker.
 * Fail-closed: any backend/input problem returns a status the painter handles by
 * falling back to the Cairo toy API. See spec/text_shape.md.
 */

#define _POSIX_C_SOURCE 200809L

#define _DEFAULT_SOURCE   /* explicit_bzero */
#include "text_shape.h"
#include "css.h"
#include "webfont.h"
#include <hb-ft.h>
#include <hb-ot.h>

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <cairo/cairo-ft.h>
#include <ft2build.h>
#include FT_MULTIPLE_MASTERS_H
#include FT_FREETYPE_H
#include FT_TRUETYPE_TABLES_H
#include <harfbuzz/hb.h>
#include <fontconfig/fontconfig.h>

/* A single font file should never exceed this (CJK faces are the large case). */
#define TSH_MAX_FONT_BYTES ((long)(128 * 1024 * 1024))

/* One resolved face per (family, bold, italic). family is a CSS_FF_* bucket
 * (0..CSS_FF_FANTASY); idx = family*4 + bold*2 + italic. */
#define TSH_CACHE_SLOTS ((CSS_FF_FANTASY + 1) * 4)

/* From this weight class up a face is bold (CSS Fonts 4 5.2). */
#define TSH_WGHT_SEMIBOLD 600

typedef struct tsh_entry {
    int                loaded;  /* 0 untried, 1 ok, -1 failed (don't retry) */
    unsigned char     *bytes;   /* font file contents (owned; FT + hb reference it) */
    long               nbytes;
    FT_Face            ftface;
    cairo_font_face_t *cface;
    hb_blob_t         *blob;
    hb_face_t         *hbface;
    hb_font_t         *hbfont;
    /* Variable-font instance (spec/webfont.md), webfonts only. has_wght: the face was
     * instanced at `wght`. has_opsz: its optical-size axis follows the font size
     * (clamped to [opsz_min, opsz_max]); opsz_cur is the value HarfBuzz holds, 0 = none. */
    int                has_wght, has_opsz;
    int                wght, opsz_min, opsz_max, opsz_cur;
    /* What the face itself is, and its faux bold variant, made on demand. */
    int                is_bold, is_italic, no_synth;
    cairo_font_face_t *fauxbold;
    /* Which Latin-1 characters it has, asked once each: every measured letter needs the answer. */
    uint32_t           cov_known[8], cov_has[8];
} tsh_entry;

enum { SYN_BOLD = 1, SYN_OBLIQUE = 2 };

/* The optical size a face is set at for a font size of px (CSS Fonts 4 section 8.1,
 * font-optical-sizing:auto): the size in CSS px, whole, inside the axis range. */
static int entry_opsz_for(const tsh_entry *e, double px) {
    int o = (int)(px + 0.5);
    if (o < e->opsz_min) o = e->opsz_min;
    if (o > e->opsz_max) o = e->opsz_max;
    return o;
}

/* Points the entry's HarfBuzz font at the instance for this size. A face without an
 * optical-size axis is untouched; the coordinate is only pushed when it changes. */
static void entry_apply_size(tsh_entry *e, double px) {
    if (!e->has_opsz) return;
    int o = entry_opsz_for(e, px);
    if (o == e->opsz_cur) return;
    hb_variation_t v[2];
    unsigned n = 0;
    if (e->has_wght) { v[n].tag = HB_TAG('w', 'g', 'h', 't'); v[n].value = (float)e->wght; ++n; }
    v[n].tag = HB_TAG('o', 'p', 's', 'z'); v[n].value = (float)o; ++n;
    hb_font_set_variations(e->hbfont, v, n);
    e->opsz_cur = o;
}

/* The only shaper text ever goes through. hb_shape() tries every shaper the library
 * was built with, and a font carrying a `Silf` table selects Graphite2 -- a rule
 * interpreter of its own -- which a hostile WEBFONT can therefore reach on the trusted
 * side (found by fuzz-wfr: its failure path leaks). OpenType is what the web ships. */
static const char *const TSH_SHAPERS[] = { "ot", NULL };

static FT_Library   g_ft;
static int          g_init_attempted;
static int          g_backend_ok;
static hb_buffer_t *g_buf;
static tsh_entry    g_cache[TSH_CACHE_SLOTS];

/* Static scratch for the measure/draw convenience wrappers (single-threaded). */
static cairo_glyph_t g_scratch[TSH_MAX_GLYPHS];

static const char *generic_name(int family) {
    switch (family) {
        case CSS_FF_SERIF:   return "serif";
        case CSS_FF_MONO:    return "monospace";
        case CSS_FF_CURSIVE: return "cursive";
        case CSS_FF_FANTASY: return "fantasy";
        default:             return "sans-serif"; /* CSS_FF_SANS / UNSET */
    }
}

/* A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo keeps the
 * scaled fonts of a dropped face cached, and a face freed under it left a dangling FT_Face there --
 * or, once the address was reused, drew the new font with the old one's blanks. The library outlives
 * its last face for the same reason. */
typedef struct ft_lib {
    FT_Library ft;
    int        refs;
} ft_lib;
static ft_lib *g_lib;

static void lib_unref(ft_lib *l) {
    if (l == NULL || --l->refs > 0) return;
    FT_Done_FreeType(l->ft);
    free(l);
}

static int backend_init(void) {
    if (g_init_attempted) return g_backend_ok;
    g_init_attempted = 1;
    if (FT_Init_FreeType(&g_ft) != 0) { g_backend_ok = 0; return 0; }
    /* FcInit is idempotent; FcFontMatch(NULL,...) inits implicitly anyway. */
    FcInit();
    g_buf = hb_buffer_create();
    if (g_buf == NULL || !hb_buffer_allocation_successful(g_buf)) {
        if (g_buf != NULL) { hb_buffer_destroy(g_buf); g_buf = NULL; }
        FT_Done_FreeType(g_ft);
        g_backend_ok = 0;
        return 0;
    }
    g_lib = (ft_lib *)calloc(1, sizeof *g_lib);
    if (g_lib == NULL) { FT_Done_FreeType(g_ft); g_backend_ok = 0; return 0; }
    *g_lib = (ft_lib){ g_ft, 1 };
    g_backend_ok = 1;
    return 1;
}

static unsigned char *read_font_file(const char *path, long *out_n) {
    FILE *fp = fopen(path, "rb");
    if (fp == NULL) return NULL;
    if (fseek(fp, 0, SEEK_END) != 0) { fclose(fp); return NULL; }
    long sz = ftell(fp);
    if (sz <= 0 || sz > TSH_MAX_FONT_BYTES) { fclose(fp); return NULL; }
    if (fseek(fp, 0, SEEK_SET) != 0) { fclose(fp); return NULL; }
    unsigned char *b = (unsigned char *)malloc((size_t)sz);
    if (b == NULL) { fclose(fp); return NULL; }
    size_t rd = fread(b, 1, (size_t)sz, fp);
    fclose(fp);
    if (rd != (size_t)sz) { free(b); return NULL; }
    *out_n = sz;
    return b;
}

typedef struct ft_owned {
    FT_Face        face;
    unsigned char *bytes;
    ft_lib        *lib;
} ft_owned;

static void ft_owned_free(void *p) {
    ft_owned *o = (ft_owned *)p;
    FT_Done_Face(o->face);
    free(o->bytes);
    lib_unref(o->lib);
    free(o);
}

/* The cairo face that owns ft and bytes from here on, or NULL (both released). */
static cairo_font_face_t *cairo_owning(FT_Face ft, unsigned char *bytes) {
    static const cairo_user_data_key_t key;
    ft_owned *o = (ft_owned *)calloc(1, sizeof *o);
    cairo_font_face_t *cf = (o != NULL) ? cairo_ft_font_face_create_for_ft_face(ft, 0) : NULL;
    if (cf != NULL && cairo_font_face_status(cf) == CAIRO_STATUS_SUCCESS) {
        *o = (ft_owned){ ft, bytes, g_lib };
        if (cairo_font_face_set_user_data(cf, &key, o, ft_owned_free) == CAIRO_STATUS_SUCCESS) {
            g_lib->refs++;
            return cf;
        }
    }
    if (cf != NULL) cairo_font_face_destroy(cf);
    FT_Done_Face(ft);
    free(bytes);
    free(o);
    return NULL;
}

/* Reads what the loaded face is: a weight class from semi-bold up is bold (CSS Fonts 4 5.2). */
/* The wght of the named instance fontconfig chose in a variable system font, or 0: its OS/2 table
 * still states the weight of the default instance. */
static int instance_weight(FT_Face ft) {
    if ((ft->face_index >> 16) == 0) return 0;
    FT_MM_Var *mm = NULL;
    if (FT_Get_MM_Var(ft, &mm) != 0 || mm == NULL) return 0;
    int weight = 0;
    FT_Fixed *at = (FT_Fixed *)calloc(mm->num_axis ? mm->num_axis : 1, sizeof *at);
    if (at != NULL && FT_Get_Var_Design_Coordinates(ft, mm->num_axis, at) == 0)
        for (FT_UInt k = 0; k < mm->num_axis; ++k)
            if (mm->axis[k].tag == FT_MAKE_TAG('w', 'g', 'h', 't')) weight = (int)(at[k] >> 16);
    free(at);
    FT_Done_MM_Var(ft->glyph->library, mm);
    return weight;
}

static void entry_describe(tsh_entry *e) {
    const TT_OS2 *os2 = (const TT_OS2 *)FT_Get_Sfnt_Table(e->ftface, FT_SFNT_OS2);
    int inst = instance_weight(e->ftface);
    int weight = e->has_wght ? e->wght : (inst > 0) ? inst : (os2 != NULL && os2->version != 0xFFFF) ? (int)os2->usWeightClass : 0;
    e->is_bold = weight >= TSH_WGHT_SEMIBOLD || (weight == 0 && (e->ftface->style_flags & FT_STYLE_FLAG_BOLD) != 0);
    e->is_italic = (e->ftface->style_flags & FT_STYLE_FLAG_ITALIC) != 0;
    e->no_synth = FT_HAS_COLOR(e->ftface);
}

/* The faux styles a run asking for bold/italic needs from this face (CSS Fonts 4 5.2, font-synthesis:auto). */
static int entry_synth(const tsh_entry *e, int bold, int italic) {
    if (e->no_synth) return 0;
    return (bold && !e->is_bold ? SYN_BOLD : 0) | (italic && !e->is_italic ? SYN_OBLIQUE : 0);
}

/* The space Gecko adds to each glyph it emboldens, measured: a 48th of the font size. */
static double synth_bold_advance(double px) { return px / 48.0; }

static void synth_base_free(void *p) { cairo_font_face_destroy((cairo_font_face_t *)p); }

/* The Cairo face that paints e, emboldened when faux. The variant keeps its base face alive: Cairo
 * retains scaled fonts of faces already dropped. */
static cairo_font_face_t *entry_face(tsh_entry *e, int faux) {
    static const cairo_user_data_key_t key;
    if (!faux) return e->cface;
    if (e->fauxbold != NULL) return e->fauxbold;
    /* Cairo shares faces by (FT face, load flags): without a flag of its own this would be e->cface. */
    cairo_font_face_t *cf = cairo_ft_font_face_create_for_ft_face(e->ftface, FT_LOAD_NO_BITMAP);
    if (cairo_font_face_status(cf) != CAIRO_STATUS_SUCCESS || cf == e->cface ||
        cairo_font_face_set_user_data(cf, &key, cairo_font_face_reference(e->cface), synth_base_free)
            != CAIRO_STATUS_SUCCESS) {
        cairo_font_face_destroy(cf);
        return e->cface;
    }
    cairo_ft_font_face_set_synthesize(cf, CAIRO_FT_SYNTHESIZE_BOLD);
    e->fauxbold = cf;
    return cf;
}

/* Slant of a faux oblique: tan 14 degrees (CSS Fonts 4 2.4). Through the font matrix, not Cairo's own
 * synthesis, whose extents forget the slant and cut the last glyph. */
#define TSH_OBLIQUE_SKEW 0.2493

static void set_run_font(cairo_t *cr, tsh_entry *e, int how, double px) {
    cairo_matrix_t m;
    cairo_set_font_face(cr, entry_face(e, (how & SYN_BOLD) != 0));
    cairo_matrix_init(&m, px, 0.0, (how & SYN_OBLIQUE) ? -TSH_OBLIQUE_SKEW * px : 0.0, px, 0.0, 0.0);
    cairo_set_font_matrix(cr, &m);
}

/* Loads the face fontconfig matches for family name fam (a generic keyword or
 * an exact local family). FcPatternAddString, not FcNameParse: a family name may
 * hold characters ('-', ':') that the pattern syntax treats specially. */
static int load_entry_file(tsh_entry *e, const char *path, int index);

static int load_entry_named(tsh_entry *e, const char *fam, int bold, int italic) {
    FcPattern *pat = FcPatternCreate();
    if (pat == NULL) return 0;
    if (!FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)fam)) {
        FcPatternDestroy(pat);
        return 0;
    }
    FcPatternAddInteger(pat, FC_WEIGHT, bold ? FC_WEIGHT_BOLD : FC_WEIGHT_NORMAL);
    FcPatternAddInteger(pat, FC_SLANT, italic ? FC_SLANT_ITALIC : FC_SLANT_ROMAN);
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult res;
    FcPattern *match = FcFontMatch(NULL, pat, &res);
    FcPatternDestroy(pat);
    if (match == NULL) return 0;

    FcChar8 *file = NULL;
    if (FcPatternGetString(match, FC_FILE, 0, &file) != FcResultMatch || file == NULL) {
        FcPatternDestroy(match);
        return 0;
    }
    int index = 0;
    FcPatternGetInteger(match, FC_INDEX, 0, &index);
    int ok = load_entry_file(e, (const char *)file, index);
    FcPatternDestroy(match);
    return ok;
}

/* Loads face `index` of the font file at `path` into e (FreeType + cairo +
 * HarfBuzz over one owned copy of the bytes). 1 on success. */
static int load_entry_file(tsh_entry *e, const char *path, int index) {
    long nbytes = 0;
    unsigned char *bytes = read_font_file(path, &nbytes);
    if (bytes == NULL) return 0;

    FT_Face ft = NULL;
    if (FT_New_Memory_Face(g_ft, bytes, nbytes, index, &ft) != 0) {
        free(bytes);
        return 0;
    }
    cairo_font_face_t *cf = cairo_owning(ft, bytes);
    if (cf == NULL) return 0;
    hb_blob_t *blob = hb_blob_create((const char *)bytes, (unsigned)nbytes,
                                     HB_MEMORY_MODE_READONLY, NULL, NULL);
    hb_face_t *hf = hb_face_create(blob, (unsigned)index);
    hb_font_t *hfont = hb_font_create(hf);
    if (hfont == NULL || hf == NULL) {
        if (hfont != NULL) hb_font_destroy(hfont);
        if (hf != NULL) hb_face_destroy(hf);
        hb_blob_destroy(blob);
        cairo_font_face_destroy(cf);
        return 0;
    }

    e->bytes = bytes; e->nbytes = nbytes; e->ftface = ft; e->cface = cf;
    e->blob = blob; e->hbface = hf; e->hbfont = hfont;
    entry_describe(e);
    return 1;
}

static int load_entry(tsh_entry *e, int family, int bold, int italic) {
    return load_entry_named(e, generic_name(family), bold, italic);
}

static tsh_entry *get_entry(int family, int bold, int italic) {
    if (!backend_init()) return NULL;
    int fam = (family >= 0 && family <= CSS_FF_FANTASY) ? family : CSS_FF_SANS;
    int idx = fam * 4 + (bold ? 2 : 0) + (italic ? 1 : 0);
    tsh_entry *e = &g_cache[idx];
    if (e->loaded == 1) return e;
    if (e->loaded == -1) return NULL;
    if (load_entry(e, fam, bold, italic)) { e->loaded = 1; return e; }
    e->loaded = -1;
    return NULL;
}

/* Per-document @font-face table (spec/webfont.md): registered by the trusted
 * parent from policy-gated fetches, keyed by (name hash, bold, italic). Memory
 * only, freed by tsh_webfont_clear (navigation) and tsh_shutdown. Never the
 * worker: shaping a registered face runs on the painter side like every face. */
#define TSH_WEB_SLOTS 32

typedef struct tsh_web {
    int       used;
    unsigned  hash;
    int       bold;
    int       italic;
    int       derived;   /* a weight instance made on demand (wf_weight_face): the first to go */
    tsh_entry e;
} tsh_web;

struct tsh_webset {
    tsh_web  slot[TSH_WEB_SLOTS];
    unsigned gen;
};
static tsh_webset  g_web_default = { .gen = 1 };
static tsh_webset *g_webs = &g_web_default;

/* Every generation comes from one counter, so no two states of any table share a number. */
static unsigned g_gen_last = 1, g_gen_local = 1;

static unsigned next_gen(void) {
    if (++g_gen_last == 0) g_gen_last = 1;
    return g_gen_last;
}


static void web_entry_free(tsh_web *w) {
    if (w->e.hbfont != NULL) hb_font_destroy(w->e.hbfont);
    if (w->e.hbface != NULL) hb_face_destroy(w->e.hbface);
    if (w->e.blob != NULL) hb_blob_destroy(w->e.blob);
    if (w->e.cface != NULL) cairo_font_face_destroy(w->e.cface);   /* owns the FT face and its bytes */
    memset(w, 0, sizeof *w);
}

/* True for font programs FreeType parses without new decoders: wOFF/TrueType/
 * CFF-OpenType (and the mac aliases). wOF2 is deliberately refused until the
 * woff2 slice (spec/webfont.md); eot/svg are never faces in any engine. */
static int web_magic_ok(const unsigned char *b, size_t n) {
    if (b == NULL || n < 4) return 0;
    if (b[0] == 'w' && b[1] == 'O' && b[2] == 'F' && (b[3] == 'F' || b[3] == '2')) return 1;
    if (b[0] == 0 && b[1] == 1 && b[2] == 0 && b[3] == 0) return 1;
    if (b[0] == 'O' && b[1] == 'T' && b[2] == 'T' && b[3] == 'O') return 1;
    if (b[0] == 't' && b[1] == 'r' && b[2] == 'u' && b[3] == 'e') return 1;
    if (b[0] == 't' && b[1] == 'y' && b[2] == 'p' && b[3] == '1') return 1;
    return 0;
}

/* Builds the shaping faces over an OWNED copy of bytes[0,nbytes) into e
 * (shared tail with load_entry's file path: same objects, same order, same
 * failure discipline -- free the copy on any failure, never half-register). */
/* Weights a variable face is instanced at (spec/webfont.md): the regular and the
 * bold key of the registry. */
#define TSH_WGHT_REGULAR 400.0
#define TSH_WGHT_BOLD    700.0
#define TSH_VAR_AXES_MAX 16u

/* Instances a variable face at the weight its registry key stands for: `wght` at
 * 400, 700 or the one asked for, clamped to the axis range, every other axis at its default. Must run
 * before the cairo face is created (cairo captures the coordinates then). Returns
 * 1 and the chosen weight when the face has a `wght` axis, 0 otherwise (a static
 * face, or one FreeType cannot vary: left exactly as loaded). */
static int web_instance_weight(FT_Face ft, double weight, double *wght_out, int *has_opsz,
                               int *opsz_min, int *opsz_max) {
    FT_MM_Var *mm = NULL;
    *has_opsz = 0;
    if (FT_Get_MM_Var(ft, &mm) != 0 || mm == NULL) return 0;
    int found = 0;
    if (mm->num_axis > 0 && mm->num_axis <= TSH_VAR_AXES_MAX) {
        FT_Fixed coords[TSH_VAR_AXES_MAX];
        for (FT_UInt i = 0; i < mm->num_axis; ++i) {
            coords[i] = mm->axis[i].def;
            if (mm->axis[i].tag == FT_MAKE_TAG('o', 'p', 's', 'z') &&
                mm->axis[i].maximum > mm->axis[i].minimum) {
                /* Whole units inside the range: ceil the floor, floor the ceiling. */
                *opsz_min = (int)((mm->axis[i].minimum + 65535) / 65536);
                *opsz_max = (int)(mm->axis[i].maximum / 65536);
                *has_opsz = (*opsz_max >= *opsz_min);
            }
            if (mm->axis[i].tag != FT_MAKE_TAG('w', 'g', 'h', 't')) continue;
            double lo = (double)mm->axis[i].minimum / 65536.0;
            double hi = (double)mm->axis[i].maximum / 65536.0;
            double w = weight;
            if (w < lo) w = lo;
            if (w > hi) w = hi;
            coords[i] = (FT_Fixed)(w * 65536.0);
            *wght_out = w;
            found = 1;
        }
        if (found && FT_Set_Var_Design_Coordinates(ft, mm->num_axis, coords) != 0) found = 0;
    }
    FT_Done_MM_Var(g_ft, mm);
    return found;
}

static int web_make_entry(tsh_entry *e, const unsigned char *bytes, size_t nbytes, double weight,
                          int *variable) {
    unsigned char *copy = (unsigned char *)malloc(nbytes);
    if (copy == NULL) return 0;
    memcpy(copy, bytes, nbytes);
    FT_Face ft = NULL;
    if (FT_New_Memory_Face(g_ft, copy, (FT_Long)nbytes, 0, &ft) != 0) {
        free(copy);
        return 0;
    }
    double wght = 0.0;
    int has_opsz = 0, opsz_min = 0, opsz_max = 0;
    int var = web_instance_weight(ft, weight, &wght, &has_opsz, &opsz_min, &opsz_max);
    if (variable != NULL) *variable = var;
    cairo_font_face_t *cf = cairo_owning(ft, copy);
    if (cf == NULL) return 0;
    hb_blob_t *blob = hb_blob_create((const char *)copy, (unsigned)nbytes,
                                     HB_MEMORY_MODE_READONLY, NULL, NULL);
    /* A WOFF/WOFF2 container holds compressed tables HarfBuzz cannot read from the
     * blob (it shaped every character to .notdef): its face is built over the tables
     * FreeType already decoded. A bare sfnt keeps the blob path. */
    int container = (nbytes >= 4 && copy[0] == 'w' && copy[1] == 'O' && copy[2] == 'F');
    hb_face_t *hf = container ? hb_ft_face_create_referenced(ft) : hb_face_create(blob, 0);
    hb_font_t *hfont = hb_font_create(hf);
    if (hfont == NULL || hf == NULL) {
        if (hfont != NULL) hb_font_destroy(hfont);
        if (hf != NULL) hb_face_destroy(hf);
        hb_blob_destroy(blob);
        cairo_font_face_destroy(cf);
        return 0;
    }
    if (var) {
        hb_variation_t v = { HB_TAG('w', 'g', 'h', 't'), (float)wght };
        hb_font_set_variations(hfont, &v, 1);
    }
    e->has_wght = var;
    e->wght = (int)(wght + 0.5);
    e->has_opsz = has_opsz;
    e->opsz_min = opsz_min;
    e->opsz_max = opsz_max;
    e->opsz_cur = 0;
    e->bytes = copy;
    e->nbytes = (long)nbytes;
    e->ftface = ft;
    e->cface = cf;
    e->blob = blob;
    e->hbface = hf;
    e->hbfont = hfont;
    e->loaded = 1;
    entry_describe(e);
    return 1;
}

static double key_weight(int bold) { return bold ? TSH_WGHT_BOLD : TSH_WGHT_REGULAR; }

/* Moves whenever a face may be freed or replaced: memoized measures hold entry pointers. */
unsigned tsh_face_generation(void) {
    return (g_webs->gen > g_gen_local) ? g_webs->gen : g_gen_local;
}

int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic) {
    return tsh_webfont_register_weight(name, bytes, nbytes, bold, italic, 0);
}

int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes,
                                int bold, int italic, int weight) {
    if (name == NULL || name[0] == '\0') return -1;
    if (bytes == NULL || nbytes == 0 || nbytes > WF_MAX_FACE_BYTES) return -1;
    if (!web_magic_ok(bytes, nbytes)) return -1;
    if (!backend_init()) return -1;
    g_webs->gen = next_gen();
    unsigned h = wf_name_hash(name, strlen(name));
    if (h == 0) return -1;
    const unsigned family = h;
    if (weight > 0) h = wf_weight_face(h, weight);
    int bb = bold ? 1 : 0;
    int it = italic ? 1 : 0;
    tsh_web *slot = NULL;
    for (int i = 0; i < TSH_WEB_SLOTS; ++i) {
        if (g_webs->slot[i].used && g_webs->slot[i].hash == h
            && g_webs->slot[i].bold == bb && g_webs->slot[i].italic == it) {
            slot = &g_webs->slot[i];
            break;
        }
        if (slot == NULL && !g_webs->slot[i].used) slot = &g_webs->slot[i];
    }
    for (int i = 0; slot == NULL && i < TSH_WEB_SLOTS; ++i)
        if (g_webs->slot[i].derived) slot = &g_webs->slot[i];
    if (slot == NULL) return -1;   /* table full: fail closed */
    if (slot->used) web_entry_free(slot);
    memset(slot, 0, sizeof *slot);
    int variable = 0;
    if (!web_make_entry(&slot->e, bytes, nbytes, h != family ? (double)weight : key_weight(bb), &variable)) {
        memset(slot, 0, sizeof *slot);
        return -1;
    }
    slot->used = 1;
    slot->hash = h;
    slot->bold = bb;
    slot->italic = it;
    /* One file of a variable family covers both weights: fill the other key while it
     * is empty (an explicit registration of that key replaces it later). Best effort. */
    if (variable && h == family) {
        tsh_web *other = NULL;
        for (int i = 0; i < TSH_WEB_SLOTS; ++i) {
            if (g_webs->slot[i].used && g_webs->slot[i].hash == h && g_webs->slot[i].bold == !bb &&
                g_webs->slot[i].italic == it) { other = NULL; break; }
            if (other == NULL && !g_webs->slot[i].used) other = &g_webs->slot[i];
        }
        if (other != NULL) {
            memset(other, 0, sizeof *other);
            if (web_make_entry(&other->e, bytes, nbytes, key_weight(!bb), NULL)) {
                other->used = 1;
                other->hash = h;
                other->bold = !bb;
                other->italic = it;
            } else {
                memset(other, 0, sizeof *other);
            }
        }
    }
    return 0;
}

void tsh_webfont_clear(void) {
    g_webs->gen = next_gen();
    for (int i = 0; i < TSH_WEB_SLOTS; ++i)
        if (g_webs->slot[i].used) web_entry_free(&g_webs->slot[i]);
}

tsh_webset *tsh_webset_new(void) {
    tsh_webset *s = (tsh_webset *)calloc(1, sizeof *s);
    if (s != NULL) s->gen = next_gen();
    return s;
}

tsh_webset *tsh_webset_use(tsh_webset *s) {
    tsh_webset *was = g_webs;
    g_webs = (s != NULL) ? s : &g_web_default;
    return was;
}

void tsh_webset_free(tsh_webset *s) {
    if (s == NULL || s == &g_web_default) return;
    tsh_webset *was = tsh_webset_use(s);
    tsh_webfont_clear();
    g_webs = (was == s) ? &g_web_default : was;
    free(s);
}

static tsh_entry *web_slot(unsigned h, int bold, int italic) {
    if (h == 0) return NULL;
    for (int i = 0; i < TSH_WEB_SLOTS; ++i) {
        if (g_webs->slot[i].used && g_webs->slot[i].hash == h
            && g_webs->slot[i].bold == (bold ? 1 : 0)
            && g_webs->slot[i].italic == (italic ? 1 : 0)
            && g_webs->slot[i].e.loaded == 1)
            return &g_webs->slot[i].e;
    }
    return NULL;
}

/* The instance wf_weight_face names: made once from the family's variable face, or the family's own
 * 400/700 face when it is static or the table is full. */
static tsh_entry *web_weighted(unsigned face, int bold, int italic) {
    unsigned family = 0;
    int weight = 0, room = -1;
    for (int i = 0; i < TSH_WEB_SLOTS; ++i) {
        if (!g_webs->slot[i].used) { room = i; continue; }
        for (int w = 100; family == 0 && !g_webs->slot[i].derived && w <= 900; w += 100)
            if (wf_weight_face(g_webs->slot[i].hash, w) == face) { family = g_webs->slot[i].hash; weight = w; }
    }
    if (family == 0) return NULL;
    tsh_entry *base = web_slot(family, bold, italic);
    if (base == NULL) base = web_slot(family, !bold, italic);
    if (base == NULL) base = web_slot(family, bold, !italic);
    if (base == NULL) base = web_slot(family, !bold, !italic);
    if (base == NULL || !base->has_wght || room < 0) return base;
    tsh_web *made = &g_webs->slot[room];
    memset(made, 0, sizeof *made);
    if (!web_make_entry(&made->e, base->bytes, (size_t)base->nbytes, weight, NULL)) {
        memset(made, 0, sizeof *made);
        return base;
    }
    made->used = made->derived = 1;
    made->hash = face;
    made->bold = bold ? 1 : 0;
    made->italic = italic ? 1 : 0;
    return &made->e;
}

/* A family that lacks the style asked for answers with the nearest face it has (CSS Fonts 4 5.2): the
 * slope first, then the weight. Never another family. */
static tsh_entry *web_find(unsigned h, int bold, int italic) {
    tsh_entry *e = web_slot(h, bold, italic);
    if (e != NULL || h == 0) return e;
    if ((e = web_weighted(h, bold, italic)) != NULL) return e;
    if ((e = web_slot(h, !bold, italic)) != NULL) return e;
    if ((e = web_slot(h, bold, !italic)) != NULL) return e;
    return web_slot(h, !bold, !italic);
}

static void entry_free(tsh_entry *e) {
    if (e->loaded != 1) { memset(e, 0, sizeof *e); return; }
    if (e->hbfont != NULL) hb_font_destroy(e->hbfont);
    if (e->hbface != NULL) hb_face_destroy(e->hbface);
    if (e->blob != NULL) hb_blob_destroy(e->blob);
    if (e->fauxbold != NULL) cairo_font_face_destroy(e->fauxbold);
    if (e->cface != NULL) cairo_font_face_destroy(e->cface);       /* owns the FT face and its bytes */
    memset(e, 0, sizeof *e);
}

/* --- Named local families (spec/text_shape.md section 7) --- */

static int ascii_ieq(const char *a, const char *b) {
    for (; *a != '\0' && *b != '\0'; ++a, ++b) {
        char x = (*a >= 'A' && *a <= 'Z') ? (char)(*a + 32) : *a;
        char y = (*b >= 'A' && *b <= 'Z') ? (char)(*b + 32) : *b;
        if (x != y) return 0;
    }
    return *a == '\0' && *b == '\0';
}

int tsh_family_is_generic(const char *name) {
    static const char *const kw[] = {
        "serif", "sans-serif", "monospace", "cursive", "fantasy", "system-ui",
        "emoji", "math", "fangsong",
    };
    if (name == NULL || name[0] == '\0') return 0;
    for (size_t i = 0; i < sizeof kw / sizeof *kw; ++i)
        if (ascii_ieq(name, kw[i])) return 1;
    return (name[0] == 'u' || name[0] == 'U') && (name[1] == 'i' || name[1] == 'I')
           && name[2] == '-';
}

int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx,
                       char *out, size_t cap) {
    if (list == NULL || resolve == NULL || out == NULL || cap == 0) return 0;
    const char *p = list;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == ',') ++p;
        if (*p == '\0') break;
        const char *st = p;
        while (*p != '\0' && *p != ',') ++p;
        size_t n = (size_t)(p - st);
        while (n > 0 && (st[n - 1] == ' ' || st[n - 1] == '\t')) --n;
        char name[TSH_FAMILY_MAX];
        if (n == 0 || n >= sizeof name) continue;
        memcpy(name, st, n);
        name[n] = '\0';
        if (tsh_family_is_generic(name)) return 0;
        if (resolve(name, out, cap, ctx)) return 1;
    }
    return 0;
}

const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong,
                            size_t n, int (*installed)(const char *name, void *ctx),
                            void *ctx) {
    if (req == NULL || installed == NULL) return NULL;
    if (installed(req, ctx)) return req;
    if (subs == NULL || strong == NULL) return NULL;
    /* subs[0] is the request itself; the run of strong substitutes follows. */
    for (size_t k = 1; k < n && strong[k]; ++k)
        if (subs[k] != NULL && installed(subs[k], ctx)) return subs[k];
    return NULL;
}

/* An exact (case-insensitive) family that fontconfig really has on disk. */
static int fc_installed(const char *name, void *ctx) {
    (void)ctx;
    FcPattern *p = FcPatternCreate();
    if (p == NULL) return 0;
    FcPatternAddString(p, FC_FAMILY, (const FcChar8 *)name);
    FcObjectSet *os = FcObjectSetBuild(FC_FAMILY, (char *)NULL);
    FcFontSet *fs = (os != NULL) ? FcFontList(NULL, p, os) : NULL;
    int ok = fs != NULL && fs->nfont > 0;
    if (fs != NULL) FcFontSetDestroy(fs);
    if (os != NULL) FcObjectSetDestroy(os);
    FcPatternDestroy(p);
    return ok;
}

#define TSH_SUBS_MAX 16

/* An @font-face local(NAME) source, marked '=NAME' by the cascade: a face whose
 * exact full name or PostScript name is NAME (CSS Fonts 4 4.3), answered with
 * its family. Never a fontconfig substitute: local("Arial") is not Liberation. */
static int fc_resolve_full_name(const char *name, char *out, size_t cap) {
    static const char *const keys[] = { FC_FULLNAME, FC_POSTSCRIPT_NAME };
    for (size_t k = 0; k < sizeof keys / sizeof keys[0]; ++k) {
        FcPattern *p = FcPatternCreate();
        if (p == NULL) return 0;
        FcPatternAddString(p, keys[k], (const FcChar8 *)name);
        FcObjectSet *os = FcObjectSetBuild(FC_FAMILY, (char *)NULL);
        FcFontSet *fs = (os != NULL) ? FcFontList(NULL, p, os) : NULL;
        int ok = 0;
        FcChar8 *fam = NULL;
        if (fs != NULL && fs->nfont > 0 &&
            FcPatternGetString(fs->fonts[0], FC_FAMILY, 0, &fam) == FcResultMatch &&
            fam != NULL && strlen((const char *)fam) < cap) {
            memcpy(out, fam, strlen((const char *)fam) + 1);
            ok = 1;
        }
        if (fs != NULL) FcFontSetDestroy(fs);
        if (os != NULL) FcObjectSetDestroy(os);
        FcPatternDestroy(p);
        if (ok) return 1;
    }
    return 0;
}

static int fc_resolve(const char *name, char *out, size_t cap, void *ctx) {
    (void)ctx;
    if (name[0] == '=') return fc_resolve_full_name(name + 1, out, cap);
    FcPattern *p = FcPatternCreate();
    if (p == NULL) return 0;
    FcPatternAddString(p, FC_FAMILY, (const FcChar8 *)name);
    FcConfigSubstitute(NULL, p, FcMatchPattern);
    const char *subs[TSH_SUBS_MAX];
    int strong[TSH_SUBS_MAX];
    size_t n = 0;
    for (int id = 0; n < TSH_SUBS_MAX; ++id) {
        FcValue v;
        FcValueBinding b;
        if (FcPatternGetWithBinding(p, FC_FAMILY, id, &v, &b) != FcResultMatch) break;
        if (v.type != FcTypeString) continue;
        subs[n] = (const char *)v.u.s;
        strong[n] = (b == FcValueBindingStrong || b == FcValueBindingSame);
        ++n;
    }
    const char *pick = tsh_pick_family(name, subs, strong, n, fc_installed, NULL);
    int ok = 0;
    if (pick != NULL && strlen(pick) < cap) {
        memcpy(out, pick, strlen(pick) + 1);
        ok = 1;
    }
    FcPatternDestroy(p);
    return ok;
}

typedef struct tsh_lfam {
    char      name[TSH_FAMILY_MAX];
    tsh_entry e[4];   /* bold*2 + italic */
    int       tried[4];
} tsh_lfam;

typedef struct tsh_llist {
    char *list;       /* owned copy, the cache key */
    int   fam;        /* index into g_lfam, -1 = resolves to nothing */
} tsh_llist;

static tsh_lfam  g_lfam[TSH_LOCAL_FAMILIES];
static size_t    g_nlfam;
static tsh_llist g_llist[TSH_LOCAL_LISTS];
static size_t    g_nllist;

static void local_clear(void) {
    g_gen_local = next_gen();
    for (size_t i = 0; i < g_nlfam; ++i)
        for (int k = 0; k < 4; ++k) entry_free(&g_lfam[i].e[k]);
    for (size_t i = 0; i < g_nllist; ++i) free(g_llist[i].list);
    memset(g_lfam, 0, sizeof g_lfam);
    memset(g_llist, 0, sizeof g_llist);
    g_nlfam = 0;
    g_nllist = 0;
}

static int lfam_index(const char *fam) {
    for (size_t i = 0; i < g_nlfam; ++i)
        if (ascii_ieq(g_lfam[i].name, fam)) return (int)i;
    if (g_nlfam >= TSH_LOCAL_FAMILIES || strlen(fam) >= TSH_FAMILY_MAX) return -1;
    memcpy(g_lfam[g_nlfam].name, fam, strlen(fam) + 1);
    return (int)g_nlfam++;
}

int tsh_local_handle(const char *list) {
    if (list == NULL || list[0] == '\0') return 0;
    for (size_t i = 0; i < g_nllist; ++i)
        if (strcmp(g_llist[i].list, list) == 0)
            return g_llist[i].fam >= 0 ? (int)i + 1 : 0;
    if (g_nllist >= TSH_LOCAL_LISTS || !backend_init()) return 0;
    size_t n = strlen(list);
    if (n == (size_t)-1) return 0;
    char *copy = malloc(n + 1);
    if (copy == NULL) return 0;
    memcpy(copy, list, n + 1);
    char fam[TSH_FAMILY_MAX];
    int fi = tsh_pick_from_list(list, fc_resolve, NULL, fam, sizeof fam) ? lfam_index(fam) : -1;
    g_llist[g_nllist].list = copy;
    g_llist[g_nllist].fam = fi;
    ++g_nllist;
    return fi >= 0 ? (int)g_nllist : 0;
}

static tsh_entry *local_entry(int handle, int bold, int italic) {
    if (handle <= 0 || (size_t)handle > g_nllist) return NULL;
    int fi = g_llist[handle - 1].fam;
    if (fi < 0 || (size_t)fi >= g_nlfam) return NULL;
    tsh_lfam *lf = &g_lfam[fi];
    int k = (bold ? 2 : 0) + (italic ? 1 : 0);
    if (lf->e[k].loaded == 1) return &lf->e[k];
    if (lf->tried[k]) return NULL;
    lf->tried[k] = 1;
    if (load_entry_named(&lf->e[k], lf->name, bold, italic)) {
        lf->e[k].loaded = 1;
        return &lf->e[k];
    }
    return NULL;
}

/* Entry for a full font selector: a registered @font-face wins over the local
 * bucket stack; a set-but-unregistered hash falls through to it (the face may
 * belong to another document -- the table is per-document, cleared on
 * navigation -- so missing is routine, never an error). */
static tsh_entry *get_entry_ex(const tsh_font *f) {
    if (f->wfh != 0) {
        tsh_entry *w = web_find(f->wfh, f->bold, f->italic);
        if (w != NULL) return w;
    }
    if (f->local > 0) {
        tsh_entry *l = local_entry(f->local, f->bold, f->italic);
        if (l != NULL) return l;
    }
    return get_entry(f->family, f->bold, f->italic);
}

int tsh_ready(void) {
    /* Backend usable iff the default (sans) face resolves. */
    return get_entry(CSS_FF_SANS, 0, 0) != NULL;
}

tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len,
                     cairo_glyph_t *out, size_t cap, size_t *out_n, double *out_adv) {
    if (f == NULL || out == NULL || out_n == NULL || out_adv == NULL) return TSH_ERR_INPUT;
    if (cap == 0) return TSH_ERR_INPUT;
    if (text == NULL && len != 0) return TSH_ERR_INPUT;
    /* px must be finite and positive; px>1e9 catches +inf, !(px>0) catches NaN/<=0. */
    if (!(px > 0.0) || px > 1.0e9) return TSH_ERR_INPUT;
    if (len > (size_t)TSH_MAX_TEXT) return TSH_ERR_INPUT;

    *out_n = 0;
    *out_adv = 0.0;
    if (len == 0) return TSH_OK;

    tsh_entry *e = get_entry_ex(f);
    if (e == NULL) return TSH_ERR_UNAVAIL;

    int scale = (int)(px * 64.0 + 0.5);
    if (scale < 1) scale = 1;
    hb_font_set_scale(e->hbfont, scale, scale);
    entry_apply_size(e, px);

    hb_buffer_reset(g_buf);
    hb_buffer_add_utf8(g_buf, text, (int)len, 0, (int)len);
    hb_buffer_guess_segment_properties(g_buf);
    (void)hb_shape_full(e->hbfont, g_buf, NULL, 0, TSH_SHAPERS);

    unsigned gn = hb_buffer_get_length(g_buf);
    if ((size_t)gn > cap || gn > TSH_MAX_GLYPHS) return TSH_ERR_OVERFLOW;

    const hb_glyph_info_t     *info = hb_buffer_get_glyph_infos(g_buf, NULL);
    const hb_glyph_position_t  *pos  = hb_buffer_get_glyph_positions(g_buf, NULL);
    if ((gn != 0) && (info == NULL || pos == NULL)) return TSH_ERR_UNAVAIL;

    double penx = 0.0, peny = 0.0;
    for (unsigned i = 0; i < gn; ++i) {
        out[i].index = info[i].codepoint;            /* glyph id (matches cface) */
        out[i].x = penx + (double)pos[i].x_offset / 64.0;
        out[i].y = peny - (double)pos[i].y_offset / 64.0;
        penx += (double)pos[i].x_advance / 64.0;
        peny -= (double)pos[i].y_advance / 64.0;
    }
    *out_n = gn;
    *out_adv = penx;
    return TSH_OK;
}

/* --- Per-glyph font fallback (spec/text_shape.md section 8) --- */

/* Decodes one UTF-8 sequence at s[0..n): the code point (U+FFFD for a malformed
 * sequence) and its byte length (>= 1, <= n). */
static unsigned utf8_next(const char *s, size_t n, size_t *len) {
    const unsigned char *u = (const unsigned char *)s;
    unsigned c = u[0];
    size_t l = (c < 0x80) ? 1 : ((c >> 5) == 0x6) ? 2 : ((c >> 4) == 0xe) ? 3
             : ((c >> 3) == 0x1e) ? 4 : 1;
    if (l > n) l = 1;
    if (l == 1) { *len = 1; return (c < 0x80) ? c : 0xFFFDu; }
    unsigned cp = c & (0x7fu >> l);
    for (size_t k = 1; k < l; ++k) {
        if ((u[k] & 0xc0) != 0x80) { *len = 1; return 0xFFFDu; }
        cp = (cp << 6) | (u[k] & 0x3fu);
    }
    *len = l;
    return cp;
}

#define TSH_BLANK_GLYPH ((unsigned long)-1)

/* Private Use Area: no standard glyph, so with no face for it a browser draws nothing. */
static int is_private_use(unsigned cp) {
    return (cp >= 0xe000 && cp <= 0xf8ff) || cp >= 0xf0000;
}

/* A character that never chooses a face of its own: it rides the run before it. */
static int rides_previous(unsigned cp) {
    return cp < 0x20 || cp == 0x7f ||
           (cp >= 0x300 && cp <= 0x36f) || (cp >= 0x1ab0 && cp <= 0x1aff) ||
           (cp >= 0x20d0 && cp <= 0x20ff) || (cp >= 0xfe20 && cp <= 0xfe2f) ||
           (cp >= 0xfe00 && cp <= 0xfe0f) || cp == 0x200c || cp == 0x200d ||
           (cp >= 0xe0100 && cp <= 0xe01ef);
}

/* UTS #51 Emoji_Presentation: painted in colour unless U+FE0E follows. */
static int emoji_by_default(unsigned cp) {
    static const unsigned range[][2] = {
#include "emoji_pres.inc"
    };
    size_t lo = 0, hi = sizeof range / sizeof range[0];
    if (cp < range[0][0]) return 0;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (cp > range[mid][1]) lo = mid + 1;
        else if (cp < range[mid][0]) hi = mid;
        else return 1;
    }
    return 0;
}

int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx,
                tsh_run *runs, size_t cap) {
    if (text == NULL || cover == NULL || runs == NULL) return -1;
    size_t n = 0, i = 0;
    int emoji = 0, joined = 0;   /* the last character asked for emoji; a ZWJ came right before */
    while (i < len) {
        size_t cl;
        unsigned cp = utf8_next(text + i, len - i, &cl);
        int face;
        if (rides_previous(cp)) {
            face = n > 0 ? runs[n - 1].face : 0;
        } else if (emoji && joined) {
            face = runs[n - 1].face;
        } else {
            size_t nl;
            unsigned next = i + cl < len ? utf8_next(text + i + cl, len - i - cl, &nl) : 0;
            emoji = next == 0xfe0f || (next != 0xfe0e && emoji_by_default(cp));
            face = cover(emoji ? cp | TSH_COVER_EMOJI : cp, ctx);
        }
        joined = cp == 0x200d;
        if (n > 0 && runs[n - 1].face == face) {
            runs[n - 1].end = i + cl;
        } else {
            if (n >= cap) return -1;
            runs[n].start = i;
            runs[n].end = i + cl;
            runs[n].face = face;
            ++n;
        }
        i += cl;
    }
    return (int)n;
}

/* Fallback faces, one per font file fontconfig picked (bold/italic folded into
 * the match). The block cache maps (code point >> 8, bold) to a slot + 1, or -1
 * for "no installed face covers this block" (0 = not asked yet). */
#define TSH_FB_SLOTS 24
#define TSH_FB_BLOCKS (0x110000u >> 8)

typedef struct tsh_fb {
    char      file[512];
    int       index;
    int       bold;
    tsh_entry e;
} tsh_fb;

static tsh_fb g_fb[TSH_FB_SLOTS];
static size_t g_nfb;
static short  g_emoji;   /* slot + 1 of the colour emoji face; -1 none, 0 not asked yet */
static short  g_fb_block[2][TSH_FB_BLOCKS];

/* Per-code-point verdicts of fb_entry. The block cache above only remembers which face a
 * 256-code-point block asked for first; a code point that face lacks used to go back to
 * fontconfig on every occurrence (Wikipedia: a third of its render time). Direct-mapped,
 * stale entries simply miss. */
#define TSH_FB_CP_SLOTS 1024u
typedef struct {
    unsigned cp;
    int      bold;
    int      valid;
    short    slot;   /* index into g_fb, or -1 = no installed face has it */
} tsh_fb_cp;
static tsh_fb_cp g_fb_cp[TSH_FB_CP_SLOTS];

static void fb_clear(void) {
    g_gen_local = next_gen();
    for (size_t i = 0; i < g_nfb; ++i) entry_free(&g_fb[i].e);
    memset(g_fb, 0, sizeof g_fb);
    memset(g_fb_block, 0, sizeof g_fb_block);
    memset(g_fb_cp, 0, sizeof g_fb_cp);
    g_nfb = 0;
    g_emoji = 0;
}

/* The fallback entry covering cp (bold or regular), or NULL. Looks up
 * fontconfig once per 256-code-point block: scripts live in blocks, so one
 * match serves a whole language. */
static tsh_entry *fb_entry_uncached(unsigned cp, int bold);

/* FcFontMatch(pat) among the installed fonts that have cp. FcFontMatch scores ALL installed fonts
 * (thousands, against a sans-serif alias list of hundreds of names): ~2 ms per lookup, and a page
 * naming languages in thirty scripts paid it thirty times. Asking each font's charset for one code
 * point is cheap, and the match then scores only those, in the same order: same answer. Falls back
 * to the plain match when the list cannot be built. Caller destroys the result. */
static FcPattern *fb_match_covering(FcPattern *pat, unsigned cp) {
    static const FcSetName names[] = { FcSetSystem, FcSetApplication };
    FcResult res;
    FcFontSet *fs = FcFontSetCreate();
    if (fs == NULL) return FcFontMatch(NULL, pat, &res);
    for (size_t k = 0; k < sizeof names / sizeof names[0]; ++k) {
        const FcFontSet *all = FcConfigGetFonts(NULL, names[k]);   /* borrowed */
        for (int i = 0; all != NULL && i < all->nfont; ++i) {
            FcCharSet *cs = NULL;
            if (FcPatternGetCharSet(all->fonts[i], FC_CHARSET, 0, &cs) != FcResultMatch || !FcCharSetHasChar(cs, cp)) continue;
            FcPatternReference(all->fonts[i]);
            if (!FcFontSetAdd(fs, all->fonts[i])) {
                FcPatternDestroy(all->fonts[i]);
                FcFontSetDestroy(fs);
                return FcFontMatch(NULL, pat, &res);
            }
        }
    }
    FcFontSet *sets[1] = { fs };
    FcPattern *match = fs->nfont > 0 ? FcFontSetMatch(NULL, sets, 1, pat, &res) : NULL;
    FcFontSetDestroy(fs);
    return match;
}

static tsh_entry *fb_entry(unsigned cp, int bold) {
    if (cp >= 0x110000u) return NULL;
    tsh_fb_cp *c = &g_fb_cp[(cp * 2654435761u + (unsigned)(bold ? 1 : 0)) % TSH_FB_CP_SLOTS];
    if (c->valid && c->cp == cp && c->bold == (bold ? 1 : 0))
        return c->slot >= 0 ? &g_fb[c->slot].e : NULL;
    tsh_entry *e = fb_entry_uncached(cp, bold);
    if (!backend_init()) return e;
    short slot = -1;
    for (size_t i = 0; e != NULL && i < g_nfb; ++i)
        if (&g_fb[i].e == e) { slot = (short)i; break; }
    c->cp = cp;
    c->bold = bold ? 1 : 0;
    c->slot = slot;
    c->valid = 1;
    return e;
}

/* The family that covers the East Asian scripts in every weight, asked for first; fontconfig's
 * substitution answers when it is not installed. */
static const char *cjk_family(unsigned cp) {
    if ((cp >= 0x1100 && cp <= 0x11FF) || (cp >= 0x3130 && cp <= 0x318F) || (cp >= 0xAC00 && cp <= 0xD7FF))
        return "Noto Sans CJK KR";
    if ((cp >= 0x2E80 && cp <= 0x9FFF) || (cp >= 0xF900 && cp <= 0xFAFF) ||
        (cp >= 0xFF00 && cp <= 0xFFEF) || (cp >= 0x20000 && cp <= 0x3FFFF))
        return "Noto Sans CJK JP";
    return NULL;
}

/* The slot + 1 of the face a match names, loading it the first time; 0 = it cannot be had. */
static size_t fb_load(FcPattern *match, int bold) {
    FcChar8 *file = NULL;
    int index = 0;
    if (FcPatternGetString(match, FC_FILE, 0, &file) != FcResultMatch || file == NULL) return 0;
    size_t len = strlen((const char *)file);
    if (len >= sizeof g_fb[0].file) return 0;
    FcPatternGetInteger(match, FC_INDEX, 0, &index);
    for (size_t i = 0; i < g_nfb; ++i)
        if (g_fb[i].index == index && g_fb[i].bold == bold &&
            strcmp(g_fb[i].file, (const char *)file) == 0)
            return i + 1;
    if (g_nfb >= TSH_FB_SLOTS) return 0;
    tsh_fb *fb = &g_fb[g_nfb];
    memset(fb, 0, sizeof *fb);
    memcpy(fb->file, file, len + 1);
    fb->index = index;
    fb->bold = bold;
    if (!load_entry_file(&fb->e, fb->file, index)) return 0;
    fb->e.loaded = 1;
    return ++g_nfb;
}

static tsh_entry *fb_entry_uncached(unsigned cp, int bold) {
    if (cp >= 0x110000u || !backend_init()) return NULL;
    short *slot = &g_fb_block[bold ? 1 : 0][cp >> 8];
    if (*slot > 0) {
        tsh_entry *e = &g_fb[*slot - 1].e;
        FT_UInt g = FT_Get_Char_Index(e->ftface, cp);
        if (g != 0) return e;
    } else if (*slot < 0) {
        return NULL;
    }
    FcPattern *pat = FcPatternCreate();
    FcCharSet *cs = FcCharSetCreate();
    if (pat == NULL || cs == NULL) {
        if (pat != NULL) FcPatternDestroy(pat);
        if (cs != NULL) FcCharSetDestroy(cs);
        return NULL;
    }
    FcCharSetAddChar(cs, cp);
    const char *cjk = cjk_family(cp);
    if (cjk != NULL) FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)cjk);
    FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)"sans-serif");
    FcPatternAddCharSet(pat, FC_CHARSET, cs);
    FcPatternAddInteger(pat, FC_WEIGHT, bold ? FC_WEIGHT_BOLD : FC_WEIGHT_NORMAL);
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcPattern *match = fb_match_covering(pat, cp);
    FcPatternDestroy(pat);
    FcCharSetDestroy(cs);
    FcCharSet *mcs = NULL;
    size_t at = 0;
    if (match != NULL && FcPatternGetCharSet(match, FC_CHARSET, 0, &mcs) == FcResultMatch &&
        mcs != NULL && FcCharSetHasChar(mcs, cp))
        at = fb_load(match, bold);
    if (match != NULL) FcPatternDestroy(match);
    if (at > 0) *slot = (short)at;
    else if (*slot <= 0) *slot = -1;
    return at > 0 ? &g_fb[at - 1].e : NULL;
}

/* The installed colour emoji font, or NULL. Asked for once. */
static tsh_entry *emoji_entry(void) {
    if (g_emoji != 0) return g_emoji > 0 ? &g_fb[g_emoji - 1].e : NULL;
    g_emoji = -1;
    FcPattern *pat = backend_init() ? FcPatternCreate() : NULL;
    if (pat == NULL) return NULL;
    FcPatternAddString(pat, FC_FAMILY, (const FcChar8 *)"emoji");
    FcPatternAddBool(pat, FC_COLOR, FcTrue);
    FcConfigSubstitute(NULL, pat, FcMatchPattern);
    FcDefaultSubstitute(pat);
    FcResult res;
    FcBool colour = FcFalse;
    FcPattern *match = FcFontMatch(NULL, pat, &res);
    FcPatternDestroy(pat);
    if (match != NULL && FcPatternGetBool(match, FC_COLOR, 0, &colour) == FcResultMatch && colour) {
        size_t at = fb_load(match, 0);
        if (at > 0) g_emoji = (short)at;
    }
    if (match != NULL) FcPatternDestroy(match);
    return g_emoji > 0 ? &g_fb[g_emoji - 1].e : NULL;
}

typedef struct tsh_cover_ctx {
    tsh_entry *primary;
    int        bold;
    tsh_entry *faces[16];  /* face id k -> entry (k = 0 is the primary) */
    int        nfaces;
} tsh_cover_ctx;

static int entry_has(tsh_entry *e, unsigned cp) {
    hb_codepoint_t g;
    if (cp >= 256u) return hb_font_get_nominal_glyph(e->hbfont, cp, &g) != 0;
    uint32_t bit = (uint32_t)1 << (cp & 31u);
    if ((e->cov_known[cp >> 5] & bit) == 0) {
        e->cov_known[cp >> 5] |= bit;
        if (hb_font_get_nominal_glyph(e->hbfont, cp, &g)) e->cov_has[cp >> 5] |= bit;
    }
    return (e->cov_has[cp >> 5] & bit) != 0;
}

/* cover callback: 0 when the requested face has the glyph (or nothing else
 * does), else the id of the fallback face that has it. */
static int cover_cp(unsigned cp, void *vctx) {
    tsh_cover_ctx *c = (tsh_cover_ctx *)vctx;
    tsh_entry *e = NULL;
    if ((cp & TSH_COVER_EMOJI) != 0) {
        cp &= ~TSH_COVER_EMOJI;
        if (!FT_HAS_COLOR(c->primary->ftface) || !entry_has(c->primary, cp)) e = emoji_entry();
        if (e != NULL && !entry_has(e, cp)) e = NULL;
    }
    if (e == NULL) {
        if (cp == ' ' || entry_has(c->primary, cp)) return 0;
        if (is_private_use(cp)) return 0;
        e = fb_entry(cp, c->bold);
    }
    if (e == NULL || e == c->primary) return 0;
    for (int k = 1; k < c->nfaces; ++k) if (c->faces[k] == e) return k;
    if (c->nfaces >= (int)(sizeof c->faces / sizeof c->faces[0])) return 0;
    c->faces[c->nfaces] = e;
    return c->nfaces++;
}

/* Shapes one run with one entry into g_scratch (n glyphs, advance adv). */
static tsh_status shape_entry(tsh_entry *e, double px, const char *text, size_t len,
                              size_t *out_n, double *out_adv) {
    int scale = (int)(px * 64.0 + 0.5);
    if (scale < 1) scale = 1;
    hb_font_set_scale(e->hbfont, scale, scale);
    entry_apply_size(e, px);
    hb_buffer_reset(g_buf);
    hb_buffer_add_utf8(g_buf, text, (int)len, 0, (int)len);
    hb_buffer_guess_segment_properties(g_buf);
    (void)hb_shape_full(e->hbfont, g_buf, NULL, 0, TSH_SHAPERS);
    unsigned gn = hb_buffer_get_length(g_buf);
    if (gn > TSH_MAX_GLYPHS) return TSH_ERR_OVERFLOW;
    const hb_glyph_info_t     *info = hb_buffer_get_glyph_infos(g_buf, NULL);
    const hb_glyph_position_t  *pos  = hb_buffer_get_glyph_positions(g_buf, NULL);
    if (gn != 0 && (info == NULL || pos == NULL)) return TSH_ERR_UNAVAIL;
    double penx = 0.0, peny = 0.0;
    for (unsigned i = 0; i < gn; ++i) {
        g_scratch[i].index = info[i].codepoint;
        if (info[i].codepoint == 0 && info[i].cluster < len) {
            size_t cl;
            if (is_private_use(utf8_next(text + info[i].cluster, len - info[i].cluster, &cl)))
                g_scratch[i].index = TSH_BLANK_GLYPH;
        }
        g_scratch[i].x = penx + (double)pos[i].x_offset / 64.0;
        g_scratch[i].y = peny - (double)pos[i].y_offset / 64.0;
        penx += (double)pos[i].x_advance / 64.0;
        peny -= (double)pos[i].y_advance / 64.0;
    }
    *out_n = gn;
    *out_adv = penx;
    return TSH_OK;
}

#define TSH_MAX_RUNS 64

/* Measures (cr == NULL) or draws [text,len) run by run, each with the face that
 * has its glyphs. Returns the status and the total advance. */
static tsh_status shape_runs(cairo_t *cr, const tsh_font *f, double px, double x,
                             double baseline, const char *text, size_t len,
                             double *out_adv) {
    *out_adv = 0.0;
    if (f == NULL || text == NULL || !(px > 0.0) || px > 1.0e9) return TSH_ERR_INPUT;
    if (len > (size_t)TSH_MAX_TEXT) return TSH_ERR_INPUT;
    if (len == 0) return TSH_OK;
    tsh_entry *e = get_entry_ex(f);
    if (e == NULL) return TSH_ERR_UNAVAIL;
    tsh_cover_ctx cc;
    memset(&cc, 0, sizeof cc);
    cc.primary = e;
    cc.bold = f->bold;
    cc.faces[0] = e;
    cc.nfaces = 1;
    tsh_run runs[TSH_MAX_RUNS];
    int nr = tsh_segment(text, len, cover_cp, &cc, runs, TSH_MAX_RUNS);
    if (nr <= 0) { nr = 1; runs[0].start = 0; runs[0].end = len; runs[0].face = 0; }
    double pen = 0.0;
    for (int r = 0; r < nr; ++r) {
        int how = 0;
        tsh_entry *re = (runs[r].face > 0 && runs[r].face < cc.nfaces) ? cc.faces[runs[r].face] : e;
        size_t n = 0;
        double adv = 0.0;
        tsh_status st = shape_entry(re, px, text + runs[r].start,
                                    runs[r].end - runs[r].start, &n, &adv);
        if (st != TSH_OK) return st;
        how = entry_synth(re, f->bold, f->italic);
        if ((how & SYN_BOLD) != 0) {
            double more = synth_bold_advance(px);
            for (size_t i = 0; i < n; ++i) g_scratch[i].x += more * (double)i;
            adv += more * (double)n;
        }
        if (cr != NULL && n > 0) {
            /* The painted outlines take the same optical-size instance the advances
             * were shaped at: cairo applies it per scaled font from the font options.
             * Whole numbers only -- a locale decimal comma would not parse. */
            int vary = re->has_opsz;
            if (vary) {
                cairo_save(cr);
                cairo_font_options_t *fo = cairo_font_options_create();
                char vs[64];
                int vr = re->has_wght
                      ? snprintf(vs, sizeof vs, "wght=%d,opsz=%d", re->wght, entry_opsz_for(re, px))
                      : snprintf(vs, sizeof vs, "opsz=%d", entry_opsz_for(re, px));
                if (fo != NULL && cairo_font_options_status(fo) == CAIRO_STATUS_SUCCESS &&
                    vr > 0 && (size_t)vr < sizeof vs) {
                    cairo_get_font_options(cr, fo);
                    cairo_font_options_set_variations(fo, vs);
                    cairo_set_font_options(cr, fo);
                }
                if (fo != NULL) cairo_font_options_destroy(fo);
            }
            set_run_font(cr, re, how, px);
            size_t shown = 0;
            for (size_t i = 0; i < n; ++i) {
                if (g_scratch[i].index == TSH_BLANK_GLYPH) continue;
                g_scratch[shown] = g_scratch[i];
                g_scratch[shown].x += x + pen;
                g_scratch[shown].y += baseline;
                ++shown;
            }
            if (shown > 0) cairo_show_glyphs(cr, g_scratch, (int)shown);
            if (vary) cairo_restore(cr);
        }
        pen += adv;
    }
    if (cr != NULL) set_run_font(cr, e, 0, px);
    *out_adv = pen;
    return TSH_OK;
}

/* Memoized measures. A page measures the same words over and over (every line break decision,
 * every flex basis probe), and each miss is a HarfBuzz shape plus fontconfig coverage lookups.
 * Direct-mapped; the key is the RESOLVED face, so two descriptors that land on one face share. */
#define TSH_MEASURE_SLOTS 8192u   /* pairs: a text goes to either of two, the older one gives way */
#define TSH_MEASURE_TEXT_MAX 48u
typedef struct {
    const tsh_entry *e;
    unsigned         gen;
    int              scale, bold, victim;   /* victim: of a pair, the one that goes next (kept in its first) */
    size_t           len;
    double           adv;
    char             text[TSH_MEASURE_TEXT_MAX];
} tsh_measure_slot;
static tsh_measure_slot g_measure[TSH_MEASURE_SLOTS];

double tsh_measure(const tsh_font *f, double px, const char *text, size_t len) {
    double adv = 0.0;
    tsh_measure_slot *slot = NULL;
    if (f != NULL && text != NULL && len > 0 && len <= TSH_MEASURE_TEXT_MAX && px > 0.0 &&
        px <= 1.0e9 && backend_init()) {
        const tsh_entry *e = get_entry_ex(f);
        if (e != NULL) {
            int scale = (int)(px * 64.0 + 0.5);
            unsigned long long h = 1469598103934665603ull ^ (unsigned long long)(uintptr_t)e;
            h = (h ^ (unsigned)scale) * 1099511628211ull;
            h = (h ^ (unsigned)(f->bold ? 1 : 0)) * 1099511628211ull;
            for (size_t i = 0; i < len; ++i) h = (h ^ (unsigned char)text[i]) * 1099511628211ull;
            tsh_measure_slot *pair = &g_measure[(h ^ (h >> 29)) % (TSH_MEASURE_SLOTS / 2u) * 2u];
            int bold = f->bold ? 1 : 0;
            slot = &pair[pair[0].victim];
            for (int k = 0; k < 2; ++k)
                if (pair[k].e == e && pair[k].gen == tsh_face_generation() && pair[k].scale == scale &&
                    pair[k].bold == bold && pair[k].len == len && memcmp(pair[k].text, text, len) == 0) {
                    pair[0].victim = !k;
                    return pair[k].adv;
                }
            pair[0].victim = slot == pair;
            slot->e = NULL;   /* a failed shape below must not leave a half-written key */
            slot->gen = tsh_face_generation();
            slot->scale = scale;
            slot->bold = bold;
            slot->len = len;
            memcpy(slot->text, text, len);
            slot->adv = 0.0;
            slot->e = e;
            tsh_status st0 = shape_runs(NULL, f, px, 0.0, 0.0, text, len, &adv);
            if (st0 == TSH_OK) { slot->adv = adv; return adv; }
            slot->e = NULL;
            return -1.0;
        }
    }
    tsh_status st = shape_runs(NULL, f, px, 0.0, 0.0, text, len, &adv);
    return (st == TSH_OK) ? adv : -1.0;
}

tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px,
                    double x, double baseline, const char *text, size_t len) {
    if (cr == NULL) return TSH_ERR_INPUT;
    double adv = 0.0;
    return shape_runs(cr, f, px, x, baseline, text, len, &adv);
}

cairo_font_face_t *tsh_face(const tsh_font *f) {
    if (f == NULL || !backend_init()) return NULL;
    tsh_entry *e = get_entry_ex(f);
    return (e != NULL) ? e->cface : NULL;
}

void tsh_forget_text(void) { explicit_bzero(g_measure, sizeof g_measure); }

void tsh_shutdown(void) {
    tsh_webfont_clear();
    fb_clear();
    for (int i = 0; i < TSH_CACHE_SLOTS; ++i) entry_free(&g_cache[i]);
    local_clear();
    if (g_buf != NULL) { hb_buffer_destroy(g_buf); g_buf = NULL; }
    lib_unref(g_lib);      /* faces cairo still holds keep it */
    g_lib = NULL;
    g_backend_ok = 0;
    g_init_attempted = 0;
}
