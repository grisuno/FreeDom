/*
 * canvas_text (cvt_) -- text of a <canvas> as outlines (spec/canvas_text.md). The confined worker never
 * touches a font: it names the font and the text, the trusted side shapes them with local fonts and
 * answers with metrics and a list of path segments, which the worker fills or strokes itself.
 *
 * Trusted side only, except cvt_check, which the worker applies to what it receives. Safe from any
 * thread: its faces are its own, apart from the painter's, behind one lock.
 */
#ifndef FREEDOM_CANVAS_TEXT_H
#define FREEDOM_CANVAS_TEXT_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include <stddef.h>
#include <stdint.h>

#define CVT_MAX_FAMILY 512u
#define CVT_MAX_TEXT   8192u
#define CVT_MIN_PX     0.1
#define CVT_MAX_PX     2048.0
/* Floats of one outline. */
#define CVT_MAX_PATH   (1u << 20)

/* Path segments: the code, then its points, y down from the baseline. */
enum { CVT_MOVE = 0, CVT_LINE = 1, CVT_QUAD = 2, CVT_CUBIC = 3, CVT_CLOSE = 4 };

typedef struct cvt_req {
    double   px, letter_spacing;
    uint32_t bold, italic, outline;          /* outline 0: metrics only */
    uint32_t rtl, pad;                       /* the base direction */
    uint32_t family_len, text_len;
} cvt_req;

typedef struct cvt_metrics {
    double advance;
    double left, right, top, bottom;         /* ink box; top/bottom y down, all 0 without ink */
    double ascent, descent;                  /* of the font, both positive */
    uint32_t npath;                          /* floats that follow */
    uint32_t pad;
} cvt_metrics;

/* Nonzero iff *q is within bounds. */
int cvt_req_ok(const cvt_req *q);
/* Shapes text in the family list. 0 and *path (malloc'd, NULL when npath is 0), or -1. */
int cvt_layout(const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);
/* Nonzero iff path is a well formed list of n floats, every number finite. */
int cvt_check(const float *path, size_t n);

#endif
