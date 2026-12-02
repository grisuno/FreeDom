/*
 * fuzz_img_memo -- hostile put/get/clear sequences (spec/img_memo.md). Oracles: the entry and
 * byte bounds always hold, every value is freed exactly once (live counter returns to 0).
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "img_memo.h"

static long g_live;
static void fr(void *v) { g_live--; free(v); }

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2) return 0;
    size_t max_n = (size_t)(data[0] % 8) + 1, max_b = (size_t)(data[1] % 64) + 1;
    imc_cache *c = imc_new(max_n, max_b, fr);
    if (c == NULL) abort();
    g_live = 0;
    for (size_t i = 2; i + 2 < size; i += 3) {
        char key[3] = { (char)('a' + data[i] % 6), (char)('a' + data[i + 1] % 3), 0 };
        switch (data[i + 2] % 4) {
            case 0: case 1: {
                void *v = malloc(1);
                if (v == NULL) abort();
                g_live++;
                (void)imc_put(c, key, v, 1, 1, (size_t)(data[i + 1] % 80));
                break;
            }
            case 2: (void)imc_get(c, key, NULL, NULL); break;
            case 3: if ((data[i] & 7) == 0) imc_clear(c); break;
        }
        if (imc_count(c) > max_n || imc_bytes(c) > max_b || (long)imc_count(c) != g_live) abort();
    }
    imc_free(c);
    if (g_live != 0) abort();
    return 0;
}
