/*
 * clip_shape -- the basic shapes of `clip-path` (CSS Shapes 1 3.1, CSS Masking 1 3.5): circle(), ellipse(),
 * polygon(), inset(), rect() and xywh(). Pure. The shape travels as the author's text; the painter and both hit tests parse it and
 * resolve it against the same box, so what is cut off is never clickable. spec/clip_shape.md.
 */
#ifndef FREEDOM_CLIP_SHAPE_H
#define FREEDOM_CLIP_SHAPE_H

#ifdef __cplusplus
#error "Freedom is C-only"
#endif

#define CSH_TEXT_MAX 512   /* longest text kept, terminator included; past it the shape is not modelled */
#define CSH_MAX_PTS  128

typedef enum { CSH_NONE = 0, CSH_ELLIPSE, CSH_POLYGON, CSH_INSET } csh_kind;

/* px from the box's border edge plus a fraction of its size, still unresolved. */
typedef struct { double px, frac; } csh_len;

/* A radius: a length, or a side of the box. */
typedef enum { CSH_R_LEN = 0, CSH_R_CLOSEST, CSH_R_FARTHEST } csh_side;

typedef struct {
    csh_kind kind;
    int      circle;                     /* one radius for both axes */
    csh_side rside[2];
    csh_len  r[2], cx, cy;
    int      evenodd, n;
    struct { csh_len x, y; } pt[CSH_MAX_PTS];
    csh_len  box[4];                     /* CSH_INSET: left, top, right, bottom, from the box's top left */
    csh_len  round[2][4];                /* its corner radii, horizontal and vertical: tl, tr, br, bl */
} csh_shape;

/* Used values for one box: an ellipse (cx, cy, rx, ry), n points, or a rectangle from (x[0], y[0]) to
 * (x[1], y[1]) with elliptical corners. */
typedef struct {
    csh_kind kind;
    double   cx, cy, rx, ry;
    int      evenodd, n;
    double   x[CSH_MAX_PTS], y[CSH_MAX_PTS];
    double   round[2][4];
} csh_path;

/* 1 and the shape, or 0: another function, bad syntax, too many points, text too long. */
int csh_parse(const char *text, csh_shape *out);

/* The shape on a box of w x h px, its origin at the border box's top left. */
void csh_resolve(const csh_shape *s, double w, double h, csh_path *out);

/* Whether (x, y) is inside. An empty shape holds nothing. */
int csh_holds(const csh_path *p, double x, double y);

/* The three in one, for a hit test: 1 when `text` is no shape (nothing is cut) or holds the point. */
int csh_text_holds(const char *text, double w, double h, double x, double y);

#endif
