/* clip_shape (spec/clip_shape.md): hostile text. Oracle: a held point lies inside the bounds of the resolved
 * shape, and the one-call form agrees with the three steps. */
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "clip_shape.h"

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 4) return 0;
    double w = d[0] * 4.0, h = d[1] * 4.0, x = d[2] * 4.0 + 0.3, y = d[3] * 4.0 + 0.3;
    char *t = (char *)malloc(n - 3);
    if (t == NULL) return 0;
    memcpy(t, d + 4, n - 4);
    t[n - 4] = '\0';
    csh_shape s;
    csh_path p;
    int ok = csh_parse(t, &s), all = csh_text_holds(t, w, h, x, y);
    if (!ok) { if (!all) abort(); free(t); return 0; }
    csh_resolve(&s, w, h, &p);
    int in = csh_holds(&p, x, y);
    if (in != all && t[0] != '\0') abort();
    if (in) {
        double x0 = p.cx - p.rx, x1 = p.cx + p.rx, y0 = p.cy - p.ry, y1 = p.cy + p.ry;
        if (p.kind == CSH_POLYGON) {
            x0 = y0 = INFINITY;
            x1 = y1 = -INFINITY;
            for (int i = 0; i < p.n; ++i) {
                x0 = fmin(x0, p.x[i]); x1 = fmax(x1, p.x[i]);
                y0 = fmin(y0, p.y[i]); y1 = fmax(y1, p.y[i]);
            }
        }
        if (p.kind == CSH_INSET) {
            x0 = p.x[0]; x1 = p.x[1]; y0 = p.y[0]; y1 = p.y[1];
            for (int k = 0; k < 2; ++k)      /* corners never overlap, whatever the radii asked for */
                for (int i = 0; i < 4; ++i)
                    if (!(p.round[k][i] >= 0.0) || p.round[k][i] > (k ? y1 - y0 : x1 - x0) + 1e-6) abort();
        }
        if (x < x0 - 1e-6 || x > x1 + 1e-6 || y < y0 - 1e-6 || y > y1 + 1e-6) abort();
    }
    free(t);
    return 0;
}
