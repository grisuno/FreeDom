/* The debugger's list of breakpoints crosses a pipe as text (spec/debugger.md): what is read writes back the
 * same, a refused text changes nothing, and the panel's line reader stays inside what it is given. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "dbg_core.h"
#include "fb_panes.h"

#define CHECK(c) do { if (!(c)) abort(); } while (0)

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    static char out[DBG_TEXT_MAX + 1];
    char *s = (char *)malloc(size + 1);
    if (s == NULL) return 0;
    if (size > 0) memcpy(s, data, size);
    s[size] = '\0';
    dbg_breaks b = { 0 };
    CHECK(dbg_breaks_toggle(&b, "k", 1, 1) == 1);
    if (dbg_breaks_read(&b, s, size) == 0) {
        size_t n = dbg_breaks_write(&b, out, sizeof out);
        CHECK(n == size && memcmp(out, s, n) == 0 && b.n <= DBG_MAX_BREAKS);
        for (size_t i = 0; i < b.n; ++i) CHECK(dbg_breaks_has(&b, b.at[i].file, strlen(b.at[i].file), b.at[i].line));
    } else CHECK(b.n == 1 && dbg_breaks_has(&b, "k", 1, 1));
    /* Every line as a statement of a program that is being stepped. */
    dbg_stepper st = { 0 };
    for (size_t i = 0; i + 1 < size; i += 2) {
        dbg_place at = { data[i] & 3u, 1 + (data[i] >> 2), data[i + 1] & 7, data[i + 1] >> 6 };
        dbg_why why = dbg_stmt(&st, &at, (data[i + 1] >> 3) & 1);
        if (why == DBG_NO) continue;
        CHECK(why != DBG_BREAKPOINT);
        CHECK(why != DBG_STEP || st.mode != DBG_CMD_RUN);
        dbg_go(&st, "cino"[(data[i + 1] >> 4) & 3], &at);
    }
    size_t lines = 1;
    for (const char *p = s; *p != '\0'; ++p) lines += *p == '\n';
    size_t text = strlen(s);
    if (lines <= 64)
        for (size_t l = 0; l <= lines; ++l) {
            size_t at = 0, len = 0;
            int num = fbp_src_line(s, (long)l, &at, &len);
            CHECK(num >= 0 && (num == 0 || (len > 0 && at + len <= text)));
            long c = fbp_src_code(s, (long)l);
            CHECK(c == -1 || (c >= (long)l && c < (long)lines && num > 0));
            CHECK(fbp_src_pick(s, (long)l) >= 0);
        }
    dbg_breaks_free(&b);
    free(s);
    return 0;
}
