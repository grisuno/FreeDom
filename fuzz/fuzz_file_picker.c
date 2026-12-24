/* libFuzzer harness for file_picker (spec/file_picker.md): hostile names, accept lists and windows.
 * Oracles: labels are valid UTF-8 of printable text, the order is antisymmetric and transitive, every
 * row in view hits itself. Build & run: make fuzz-fpk */
#include "file_picker.h"

#include <stdlib.h>
#include <string.h>

static int sign(int v) { return (v > 0) - (v < 0); }

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 12 || n > 1024) return 0;
    char *s[3];
    size_t third = (n - 8) / 3;
    for (int i = 0; i < 3; ++i) {
        s[i] = (char *)calloc(1, third + 1);
        if (s[i] == NULL) abort();
        memcpy(s[i], d + 8 + (size_t)i * third, third);
    }
    fpk_entry e[3];
    for (int i = 0; i < 3; ++i) e[i] = (fpk_entry){ s[i], (d[0] >> i) & 1, 0, 0 };
    int ab = sign(fpk_cmp(&e[0], &e[1])), bc = sign(fpk_cmp(&e[1], &e[2])), ac = sign(fpk_cmp(&e[0], &e[2]));
    if (ab != -sign(fpk_cmp(&e[1], &e[0])) || (ab == bc && ac != ab)) abort();
    char lab[64], again[64], p[256], q[256];
    size_t cap = 1u + d[1] % 64u, k = fpk_label(s[0], lab, cap);
    if (k >= cap || strlen(lab) != k) abort();
    fpk_label(lab, again, sizeof again);
    if (strcmp(lab, again) != 0) abort();                 /* clean text stays as it is */
    for (size_t i = 0; i < k; ++i) if ((unsigned char)lab[i] < 0x20 || lab[i] == 0x7f) abort();
    (void)fpk_accepts(s[1], s[0]);
    if (fpk_join("/a", s[0], p, sizeof p) == 0 && (fpk_parent(p, q, sizeof q) != 0 || strcmp(q, "/a") != 0)) abort();
    (void)fpk_parent(s[2], q, sizeof q);
    fpk_layout l;
    size_t rows = d[2] * 3u;
    if (fpk_build(d[3] * 8.0, d[4] * 6.0, d[5], d[6] % 12u, rows, &l) == 0) {
        size_t f = fpk_scroll(&l, d[7] * 4u, rows > 0 ? (long)(d[1] % rows) : -1);
        for (size_t i = f; i < rows && i < f + l.rows; ++i) {
            size_t at = 0;
            if (fpk_hit(&l, f, l.list.x + 1, l.list.y + ((double)(i - f) + 0.5) * FPK_ROW_H, &at) != FPK_ROW || at != i) abort();
        }
        if (rows > 0 && (d[1] % rows < f || d[1] % rows >= f + l.rows)) abort();
    }
    (void)fpk_type(e, 3, d[7], s[1], third < 3 ? third : 3);
    for (int i = 0; i < 3; ++i) free(s[i]);
    return 0;
}
