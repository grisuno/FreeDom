#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "fb_cmdline.h"
#include "fb_panes.h"

/* A line of the CSS panel stays inside its line, and an edit's expression holds no quote that ends its literal. */
static void css_lines(const char *t, size_t tn) {
    static char ex[FBP_EDIT_EXPR_MAX];
    for (long i = -1; i < 40; ++i) {
        size_t at = 0, len = 0;
        fbp_css_kind k = fbp_css_line(t, i, &at, &len);
        if (k == FBP_CSS_NONE) continue;
        if (i < 1 || at + len > tn || memchr(t + at, '\n', len) != NULL || (at > 0 && k == FBP_CSS_RULE && t[at - 1] != '\n')) abort();
        if ((k == FBP_CSS_DECL) != (len > 0)) abort();
    }
    size_t n = fbp_css_edit_expr((long)tn, t, tn, (int)(tn & 1), ex, sizeof ex);
    if (n == 0) { if (tn <= FBP_EDIT_MAX && memchr(t, 0, tn) == NULL) abort(); return; }
    size_t q = 0;
    for (size_t i = 0; i < n; ++i) { if (ex[i] == '\\') ++i; else if (ex[i] == '"') ++q; else if ((unsigned char)ex[i] < 0x20) abort(); }
    if (q != 2 || ex[n] != '\0') abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (n < 2) return 0;
    size_t cut = d[0] % n; char *t = (char *)malloc(n); memcpy(t, d + 1, n - 1); t[n - 1] = '\0';
    size_t tn = n - 1; if (cut > tn) cut = tn;
    char base[FBC_BASE_MAX]; size_t off = 0;
    long pl = fbc_complete_split(t, cut, base, sizeof base, &off);
    char ins[256], list[1024], ex[2048]; size_t cnt;
    if (pl >= 0 && off + (size_t)pl <= cut) fbc_complete_pick(t, t + off, (size_t)pl, ins, sizeof ins, list, sizeof list, &cnt);
    fbc_complete_pick(t, "a", 1, ins, sizeof ins, list, sizeof list, &cnt);
    fbc_names_expr(t, ex, sizeof ex);
    fbc_history h; fbc_history_init(&h); fbc_history_push(&h, t, tn); fbc_history_prev(&h, t, tn); fbc_history_next(&h); fbc_history_free(&h);
    css_lines(t, strlen(t)); free(t); return 0;
}
