/* The bounds of canvas_text's wire, checked on both sides: no font library here. */
#include "canvas_text.h"

#include <math.h>

int cvt_req_ok(const cvt_req *q) {
    return q != NULL && isfinite(q->px) && q->px >= CVT_MIN_PX && q->px <= CVT_MAX_PX && isfinite(q->letter_spacing) &&
           fabs(q->letter_spacing) <= CVT_MAX_PX && q->family_len <= CVT_MAX_FAMILY && q->text_len <= CVT_MAX_TEXT;
}

int cvt_check(const float *p, size_t n) {
    static const unsigned char ARGS[] = { 2, 2, 4, 6, 0 };
    if (p == NULL) return n == 0;
    int open = 0;
    for (size_t i = 0; i < n;) {
        float c = p[i++];
        if (!(c >= CVT_MOVE && c <= CVT_CLOSE) || c != floorf(c)) return 0;
        size_t a = ARGS[(int)c];
        if (a > n - i || (!open && c != CVT_MOVE)) return 0;
        for (size_t k = 0; k < a; ++k) if (!isfinite(p[i + k])) return 0;
        open = c != CVT_CLOSE;
        i += a;
    }
    return 1;
}
