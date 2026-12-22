/* libFuzzer harness for select_menu (spec/select_menu.md): a hostile options string (as a confined
 * worker could send it), and options built from hostile text, which must come back one for one.
 * Build & run: make fuzz-sm */
#include "select_menu.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 12 || size > 4096) return 0;
    char *s = (char *)malloc(size - 11);
    if (s == NULL) return 0;
    memcpy(s, data + 12, size - 12);
    s[size - 12] = '\0';
    static sm_opt o[4096];
    size_t n = sm_parse(s, 1, o, 4096);
    if (n > sm_parse(s, 0, NULL, 0) || n > 4096) abort();
    for (size_t i = 0; i < n; ++i)
        if (o[i].value < s || o[i].label + o[i].llen > s + size - 12 || (o[i].flags & SM_HIDDEN)) abort();
    sm_opt cur;
    (void)sm_current(s, (int8_t)data[0], &cur);
    int at = sm_step(o, n, (int)(data[1] % (n + 1)) - 1, (data[2] & 1) ? 1 : -1, data[3]);
    if (at >= (int)n || at < -1) abort();
    int ty = sm_type(o, n, at, s, data[4] % 4 < size - 12 ? data[4] % 4 : 0);
    if (ty >= (int)n || (ty >= 0 && !sm_pickable(&o[ty]))) abort();
    double row_h = 1.0 + data[5], vh = 4.0 * data[6], vw = 4.0 * data[7];
    sm_box b;
    if (sm_place(4.0 * (int8_t)data[8], 8.0 * (int8_t)data[9], data[10], data[11], 2.0 * data[10], n, row_h, 0, 0, vw, vh, &b) == 0) {
        if (b.rows < 1 || b.rows > n || b.y < -1e-6 || b.y + b.h > vh + 1e-6 || b.x < 0 || b.x + b.w > vw + 1e-6) abort();
        size_t f = sm_scroll(&b, n, data[3], ty);
        if (f + b.rows > n || (ty >= 0 && ((size_t)ty < f || (size_t)ty >= f + b.rows))) abort();
        if (ty >= 0 && sm_row_at(&b, n, f, b.x, b.y + b.row_h * ((double)((size_t)ty - f) + 0.5)) != ty) abort();
    }
    sm_buf w = { 0 };
    size_t half = (size - 12) / 2;
    for (unsigned k = 0; k < 3; ++k) if (sm_append(&w, data[k], s, half, s + half, size - 12 - half) != 0) abort();
    if (sm_parse(w.s, 0, o, 4) != 3 || o[2].vlen != half || o[2].llen != size - 12 - half
        || o[1].flags != (data[1] & SM_FLAGS)) abort();
    free(w.s);
    free(s);
    return 0;
}
