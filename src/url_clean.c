/*
 * url_clean -- see include/url_clean.h and spec/url_clean.md.
 */
#include "url_clean.h"

#include <string.h>

static int is_click_id(const char *name, size_t n) {
    static const char *const ID[] = {
        "fbclid", "gclid", "dclid", "gbraid", "wbraid", "msclkid", "twclid", "ttclid", "yclid", "ysclid", "igshid", "li_fat_id",
        "mc_eid", "mkt_tok", "_hsenc", "__hssc", "__hstc", "__hsfp", "vero_id", "oly_anon_id", "oly_enc_id", "wickedid",
        "_openstat", "__s",
    };
    for (size_t i = 0; i < sizeof ID / sizeof ID[0]; ++i)
        if (strlen(ID[i]) == n && memcmp(ID[i], name, n) == 0) return 1;
    return 0;
}

/* Copies url to out without them (out NULL: only counts). The length written, NUL excluded. */
static size_t rewrite(const char *url, char *out) {
    const size_t len = strlen(url), path = strcspn(url, "?#");
    size_t w = path, i = path;
    if (out != NULL) memcpy(out, url, path);
    if (url[i] == '?') {
        const size_t end = i + strcspn(url + i, "#");
        char sep = '?';
        int removed = 0;
        for (++i; i <= end; ) {
            const size_t n = strcspn(url + i, "&#");
            if (is_click_id(url + i, strcspn(url + i, "=&#"))) {
                removed = 1;
            } else {
                if (out != NULL) { out[w] = sep; memcpy(out + w + 1, url + i, n); }
                w += n + 1;
                sep = '&';
            }
            i += n + 1;
        }
        if (removed && w == path + 1) w = path;          /* "?&fbclid=x": only an empty piece is left */
        i = end;
    }
    if (out != NULL) { memcpy(out + w, url + i, len - i); out[w + len - i] = '\0'; }
    return w + len - i;
}

int ucl_strip(const char *url, char *out, size_t cap) {
    if (url == NULL || out == NULL) return 0;
    const size_t n = rewrite(url, NULL);
    if (n == strlen(url) || n >= cap) return 0;
    (void)rewrite(url, out);
    return 1;
}
