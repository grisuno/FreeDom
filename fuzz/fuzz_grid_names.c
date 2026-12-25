/* libFuzzer harness for grid line names (spec/grid_areas.md section 7): track list, areas template
 * and placement, all three hostile.
 * Oracles: (1) a table holds at most its cap and lines in range; (2) no named side survives the
 * resolution; (3) a name written as `[x-start] ... [x-end]` and one written as an area agree. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "flex_layout.h"

static const char *cut(const uint8_t **p, size_t *n, char *buf, size_t cap) {
    size_t k = 0;
    while (*n > 0 && **p != '\0' && k + 1 < cap) { buf[k++] = (char)**p; ++*p; --*n; }
    if (*n > 0 && **p == '\0') { ++*p; --*n; }
    buf[k] = '\0';
    return buf;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2) return 0;
    char tracks[1024], areas[256], place[64];
    int ntracks = (int)(data[0] % 70) - 1, col = data[1] & 1;
    data += 2; size -= 2;
    cut(&data, &size, tracks, sizeof tracks);
    cut(&data, &size, areas, sizeof areas);
    cut(&data, &size, place, sizeof place);
    fx_line_names l;
    fx_line_names_parse(tracks, &l);
    if (l.n < 0 || l.n > FX_LINE_NAMES_MAX) __builtin_trap();
    for (int i = 0; i < l.n; ++i)
        if (l.line[i] < 1 || l.line[i] > FX_GL_LINE_MAX + 1 || (i > 0 && l.line[i] < l.line[i - 1]) ||
            l.name[i] > FX_GL_NAME_MASK) __builtin_trap();
    fx_area_map m;
    int have = fx_grid_areas_parse(areas, &m) == FX_OK;
    int s, e, pos, span;
    if (fx_grid_line_parse(place, &s, &e)) {
        fx_grid_names_resolve(&l, have ? &m : NULL, col, ntracks, &s, &e);
        if (s >= FX_GL_NAME_BASE || e >= FX_GL_NAME_BASE) __builtin_trap();
        fx_grid_line_resolve(s, e, ntracks, &pos, &span);
        if (pos < -1 || span < 1 || span > FX_GL_SPAN_MAX) __builtin_trap();
    }
    if (have && m.cell[0] != 0u) {
        int r, c, rs, cs, start = 0, end = 0;
        if (fx_grid_area_rect(&m, m.cell[0], &r, &c, &rs, &cs) == FX_OK) {
            start = end = FX_GL_NAME_BASE + (int)(m.cell[0] & FX_GL_NAME_MASK);
            fx_grid_names_resolve(NULL, &m, col, col ? m.cols : m.rows, &start, &end);
            if (start != (col ? c : r) + 1 || end != start + (col ? cs : rs)) __builtin_trap();
        }
    }
    return 0;
}
