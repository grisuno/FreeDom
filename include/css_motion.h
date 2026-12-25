/*
 * css_motion (cmo_) -- CSS Animations 1 and Transitions 1 as data (spec/motion.md): the lists of the
 * animation-* and transition-* longhands, easing functions, @keyframes stops, and the table of a
 * page's moving elements that travels with its view. Pure: no I/O, no clock.
 */
#ifndef FREEDOM_CSS_MOTION_H
#define FREEDOM_CSS_MOTION_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>
#include <stdint.h>

#define CMO_ANIMS 4             /* animations of one element */
#define CMO_TRANS 8             /* transitions of one element */
#define CMO_STOPS 32            /* stops of one @keyframes */
#define CMO_MAX_KF 512u         /* @keyframes of one page */
#define CMO_MAX_SPECS 4096u     /* distinct sets of longhands of one view */
#define CMO_MAX_NODES 16384u    /* moving elements of one view */
#define CMO_IDENT 40            /* a name kept for getComputedStyle */
#define CMO_TEXT 640            /* longest longhand kept: utility sheets list every property (Tailwind, 322) */

/* The longhands, animation first. */
enum { CMO_NAME, CMO_DUR, CMO_DELAY, CMO_EASE, CMO_ITERS, CMO_DIR, CMO_FILL, CMO_PLAY,
       CMO_TPROP, CMO_TDUR, CMO_TDELAY, CMO_TEASE, CMO_LISTS };

/* What the painter can move, as groups a declaration sets whole. */
enum { CMO_G_OPACITY = 1, CMO_G_TRANSFORM = 2, CMO_G_BG = 4, CMO_G_BGPOS = 8, CMO_G_ALL = 15,
       CMO_G_X = 16 };          /* the first of CMO_NX properties the page is told about, not yet painted */

/* Those properties, in bit order: a change of one with a transition fires its events. */
enum { CMO_X_COLOR, CMO_X_WIDTH, CMO_X_HEIGHT, CMO_X_MIN_WIDTH, CMO_X_MIN_HEIGHT, CMO_X_MAX_WIDTH, CMO_X_MAX_HEIGHT,
       CMO_X_TOP, CMO_X_RIGHT, CMO_X_BOTTOM, CMO_X_LEFT, CMO_X_MARGIN_TOP, CMO_X_MARGIN_RIGHT, CMO_X_MARGIN_BOTTOM,
       CMO_X_MARGIN_LEFT, CMO_X_PADDING_TOP, CMO_X_PADDING_RIGHT, CMO_X_PADDING_BOTTOM, CMO_X_PADDING_LEFT,
       CMO_X_VISIBILITY, CMO_X_BOX_SHADOW, CMO_X_BORDER_COLOR, CMO_X_BORDER_RADIUS, CMO_X_FILTER, CMO_NX };
#define CMO_X_NONE INT32_MIN    /* auto or none: nothing to go from or to */
#define CMO_ANY ((CMO_G_X << CMO_NX) - 1)

enum { CMO_V_OPACITY,
       CMO_V_TX, CMO_V_TY, CMO_V_TXP, CMO_V_TYP,            /* px, and fraction of the own box */
       CMO_V_SX, CMO_V_SY, CMO_V_ROT, CMO_V_SKX, CMO_V_SKY, /* degrees */
       CMO_V_BG_R, CMO_V_BG_G, CMO_V_BG_B, CMO_V_BG_A,      /* premultiplied, 0..1 */
       CMO_V_BX, CMO_V_BXP, CMO_V_BY, CMO_V_BYP,
       CMO_NV };

typedef struct cmo_vals {
    uint32_t mask;              /* CMO_G_* set here */
    float    v[CMO_NV];
} cmo_vals;

enum { CMO_E_BEZIER, CMO_E_LINEAR, CMO_E_STEPS };
enum { CMO_S_END, CMO_S_START, CMO_S_NONE, CMO_S_BOTH };

typedef struct cmo_ease {
    uint8_t kind, jump;
    uint16_t steps;
    float   x1, y1, x2, y2;
} cmo_ease;

/* The computed longhands of one element; n[list] 0 = the initial value. */
typedef struct cmo_css {
    uint8_t  n[CMO_LISTS];
    uint8_t  dir[CMO_ANIMS], fill[CMO_ANIMS], paused[CMO_ANIMS];
    uint32_t tprop[CMO_TRANS];                       /* CMO_G_* and CMO_G_X bits */
    uint32_t name[CMO_ANIMS];                        /* cmo_hash, 0 = none */
    int32_t  dur[CMO_ANIMS], delay[CMO_ANIMS];       /* ms */
    float    iters[CMO_ANIMS];                       /* < 0 = infinite */
    cmo_ease ease[CMO_ANIMS];
    int32_t  tdur[CMO_TRANS], tdelay[CMO_TRANS];
    cmo_ease tease[CMO_TRANS];
    char     name_txt[CMO_ANIMS][CMO_IDENT], prop_txt[CMO_TRANS][CMO_IDENT];   /* as written, for cmo_text; cut when longer */
} cmo_css;

typedef struct cmo_stop {
    float    at;                /* 0..1, ascending */
    uint32_t has_ease;
    cmo_ease ease;
    cmo_vals vals;
} cmo_stop;

typedef struct cmo_kf {
    uint32_t name, n;
    cmo_stop stop[CMO_STOPS];
} cmo_kf;

typedef struct cmo_node {
    int32_t  node, spec;
    cmo_vals base;              /* what the cascade gives, without motion */
    int32_t  x[CMO_NX];         /* a number that is the same iff the value is, or CMO_X_NONE */
} cmo_node;

/* A view's moving elements. Zero = none; owned (cmo_table_free). */
typedef struct cmo_table {
    cmo_css  *spec;
    cmo_kf   *kf;
    cmo_node *node;
    size_t    nspec, nkf, nnode;
    size_t    capspec, capkf, capnode;
} cmo_table;

uint32_t cmo_hash(const char *s, size_t n);

/* The list a longhand names, or -1. */
int cmo_longhand(const char *prop);
/* Writes val into its list of *c, the whole list or nothing. 1, or 0 = not a value of that longhand
 * (*c untouched). c NULL only checks. */
int cmo_set(cmo_css *c, int list, const char *val);
/* The computed value of a list as getComputedStyle writes it; its length, 0 when it does not fit. */
size_t cmo_text(const cmo_css *c, int list, char *out, size_t cap);
/* The longhands of an `animation` (transition 0) or `transition` value: out[list] gets its text.
 * 1, or 0 when the value is not valid. */
int cmo_shorthand(const char *val, int transition, char out[CMO_LISTS][CMO_TEXT]);
/* 1 iff val is one <easing-function>. */
int cmo_parse_ease(const char *val, size_t n, cmo_ease *out);
/* Eased progress; t outside 0..1 is clamped, the result may overshoot. */
double cmo_ease_at(const cmo_ease *e, double t);

/* The groups c can move on the painter's side (its transitions; its animations are the keyframes'). */
uint32_t cmo_trans_groups(const cmo_css *c);
int      cmo_has_anim(const cmo_css *c);

/* A @keyframes as it is read: adds a stop, kept ascending; the same position merges, the later wins. */
void cmo_kf_add(cmo_kf *kf, double at, const cmo_vals *v, const cmo_ease *e);

/* Adds an element; the spec is shared with an equal one. kfs: where its keyframes are looked up
 * (the last of a name wins), copied once. 0, or -1 when a bound or memory ran out. */
int  cmo_table_add(cmo_table *t, int32_t node, const cmo_css *c, const cmo_vals *base, const int32_t x[CMO_NX], const cmo_kf *kfs, size_t nkfs);
const cmo_kf *cmo_table_kf(const cmo_table *t, uint32_t name);
int  cmo_table_copy(cmo_table *dst, const cmo_table *src);
void cmo_table_free(cmo_table *t);
/* 1 iff every index, enum and number of t is in range: run on whatever came from a worker. */
int  cmo_table_ok(const cmo_table *t);

/* From a to b at p, group by group: only groups both have. */
void cmo_mix(cmo_vals *out, const cmo_vals *a, const cmo_vals *b, double p);
/* The groups of g in which a and b differ. */
uint32_t cmo_diff(const cmo_vals *a, const cmo_vals *b, uint32_t g);
/* Copies the groups of g. */
void cmo_take(cmo_vals *dst, const cmo_vals *src, uint32_t g);

#endif
