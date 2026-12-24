/*
 * fuzz-cvt -- text of a canvas (spec/canvas_text.md 5). Odd inputs: any floats to cvt_check, against a second
 * reader written the other way round (from a grammar state, one float at a time). Even: any bytes as text and
 * family to cvt_layout; its outline always passes cvt_check and its numbers are finite.
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas_text.h"

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "oracle: %s line %d\n", #c, __LINE__); abort(); } } while (0)

static int slow_check(const float *p, size_t n) {
    int left = 0, drawing = 0;
    for (size_t i = 0; i < n; ++i) {
        if (left > 0) { if (p[i] - p[i] != 0.f) return 0; --left; continue; }
        if (p[i] == 0.f) { left = 2; drawing = 1; }
        else if (!drawing) return 0;
        else if (p[i] == 1.f) left = 2;
        else if (p[i] == 2.f) left = 4;
        else if (p[i] == 3.f) left = 6;
        else if (p[i] == 4.f) drawing = 0;
        else return 0;
    }
    return left == 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 6) return 0;
    if (d[0] & 1) {
        static float p[4096];
        size_t k = 0;
        for (size_t i = 1; i < n && k < 4096; ++i) {        /* a byte is a code, a point, or the start of any float */
            if (d[i] < 8) p[k++] = d[i];
            else if (d[i] < 200) p[k++] = d[i] / 16.f;
            else if (n - i > 4) { memcpy(&p[k++], d + i + 1, 4); i += 4; }
        }
        CHECK(!!cvt_check(p, k) == slow_check(p, k));
        return 0;
    }
    size_t fl = d[1] % 24, tl;
    if (fl > n - 6) fl = n - 6;
    tl = n - 6 - fl;
    if (tl > 300) tl = 300;
    char fam[32], txt[320];
    memcpy(fam, d + 6, fl);
    memcpy(txt, d + 6 + fl, tl);
    fam[fl] = txt[tl] = '\0';
    cvt_req q = { .px = d[2] * d[3] / 16.0, .letter_spacing = (d[4] - 128) / 4.0, .bold = d[5] & 1, .italic = d[5] >> 1 & 1,
                  .outline = d[5] >> 2 & 1, .rtl = d[5] >> 3 & 1, .family_len = (uint32_t)strlen(fam), .text_len = (uint32_t)strlen(txt) };
    cvt_metrics m;
    float *p = NULL;
    int rc = cvt_layout(&q, fam, txt, &m, &p);
    CHECK(rc == 0 || p == NULL);
    CHECK(rc != 0 || cvt_req_ok(&q));
    if (rc == 0) {
        CHECK(isfinite(m.advance) && isfinite(m.left) && isfinite(m.right) && isfinite(m.top) && isfinite(m.bottom));
        CHECK(m.npath <= CVT_MAX_PATH && (m.npath == 0) == (p == NULL) && cvt_check(p, m.npath));
        CHECK(q.outline || m.npath == 0);
    }
    free(p);
    return 0;
}
