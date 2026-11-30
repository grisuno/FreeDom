/* libFuzzer harness for settings_page + about_page (spec/settings_page.md,
 * spec/about_page.md): a hostile query (typed by anyone, or replayed) and hostile
 * identity text. Invariants: nothing but the category is decoded without the exact
 * token; the page is always NUL-terminated, never longer than its buffer, and never
 * carries an unescaped '<' from the User-Agent or the languages; an internal name is
 * recognised only as a whole word. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "about_page.h"
#include "settings_page.h"

static const char TOK[] = "00112233445566778899aabbccddeeff";

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char *q = (char *)malloc(size + 1);
    if (q == NULL) return 0;
    memcpy(q, data, size);
    q[size] = '\0';

    stp_changes c;
    stp_parse(q, TOK, &c);
    if (c.cat < 0 || c.cat >= STP_CAT_COUNT) abort();
    if (!c.token_ok && (c.set != 0 || c.clear_history || c.identity)) abort();
    if (c.token_ok && strstr(q, TOK) == NULL) abort();

    const char *aq = NULL;
    ab_page p = ab_classify(q, &aq);
    if (p != AB_NONE) {
        if (strncasecmp(q, "about:", 6) != 0) abort();
        if (aq != NULL && (aq <= q || aq > q + size || aq[-1] != '?')) abort();
        if (ab_canonical(p) == NULL) abort();
        (void)ab_query_len(aq);
    } else if (aq != NULL) {
        abort();
    }

    stp_state s;
    memset(&s, 0, sizeof s);
    idn_config id;
    idn_defaults(&id);
    (void)idn_set_user_agent(&id, q);
    (void)idn_set_languages(&id, q);
    s.identity = &id;
    memcpy(s.token, TOK, sizeof TOK);
    s.cat = (stp_cat)(size % (STP_CAT_COUNT + 2));
    s.theme = (stp_theme)(size % 3);
    s.js = (stp_js)(size % 3);
    static char page[STP_PAGE_MAX];
    size_t cap = (size & 1) ? sizeof page : (size % sizeof page);
    size_t n = stp_render(&s, page, cap);
    if (n != 0) {
        if (n >= cap || page[n] != '\0' || strlen(page) != n) abort();
        if (strstr(page, "<script>alert") != NULL) abort();
        /* the User-Agent value never closes its attribute */
        const char *ua = strstr(page, "name=\"ua\" value=\"");
        if (ua != NULL) {
            const char *v = ua + strlen("name=\"ua\" value=\"");
            const char *end = strchr(v, '"');
            if (end == NULL) abort();
            for (const char *k = v; k < end; ++k) if (*k == '<' || *k == '>') abort();
        }
    } else if (cap > 0 && page[0] != '\0') {
        abort();
    }
    free(q);
    return 0;
}
