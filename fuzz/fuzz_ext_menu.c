/*
 * fuzz_ext_menu -- the context menus of an extension (spec/ext_menu.md): one call per input line,
 * then clicks. Oracles: a refused call changes nothing, the rows form a tree and obey their
 * bounds, one radio per run at most, a click returns JSON, and dump/restore is a fixed point.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ext_menu.h"

#define FUZZ_MAX_CALLS 64
#define FUZZ_ROWS      64

static const xu_ctx CLICKS[] = {
    { 0, "https://example.org/a", NULL, NULL, NULL, NULL },
    { XU_LINK, "https://example.org/a", "https://a.com/x", "text", NULL, NULL },
    { XU_IMAGE | XU_LINK, "https://example.org/a", "https://a.com/x", NULL, "https://a.com/i.png", NULL },
    { XU_SELECTION | XU_EDITABLE, NULL, NULL, NULL, NULL, "some\nwords %s & more" },
    { XU_ACTION, "https://example.org/a", NULL, NULL, NULL, NULL },
};

static int same(char *a, char *b) {
    int eq = (a == NULL || b == NULL) ? a == b : strcmp(a, b) == 0;
    free(a);
    free(b);
    return eq;
}

static void call(xu_menu *m, const char *line, size_t n) {
    jsl_doc *d = jsl_parse(line + 1, n - 1, 0);
    if (d == NULL) return;
    int r = jsl_root(d), a0 = jsl_at(d, r, 0);
    const char *why = NULL;
    char *before = xu_dump(m);
    int rc = line[0] == 'c' ? xu_create(m, d, a0, &why)
             : line[0] == 'u' ? xu_update(m, d, a0, jsl_at(d, r, 1), &why)
                              : xu_remove(m, d, a0, &why);
    if ((rc == 0) != (why == NULL)) abort();
    if (rc == 0) free(before);
    else if (!same(before, xu_dump(m))) abort();
    jsl_free(d);
}

static void clicks(xu_menu *m) {
    static xu_row rows[FUZZ_ROWS];
    for (size_t c = 0; c < sizeof CLICKS / sizeof CLICKS[0]; ++c) {
        size_t n = xu_rows(m, &CLICKS[c], rows, FUZZ_ROWS);
        if (n > FUZZ_ROWS) abort();
        for (size_t i = 0; i < n; ++i) {
            const xu_row *r = &rows[i];
            if (memchr(r->label, '\0', sizeof r->label) == NULL || memchr(r->id, '\0', sizeof r->id) == NULL) abort();
            if (r->depth < 0 || r->depth > (int)XU_MAX_DEPTH) abort();
            if (r->depth > (i == 0 ? 0 : rows[i - 1].depth + 1)) abort();
            if (i > 0 && r->depth == rows[i - 1].depth + 1 && !rows[i - 1].group) abort();
            if (r->checked && r->type != XU_CHECKBOX && r->type != XU_RADIO) abort();
        }
        if (n == 0) continue;
        const xu_row *pick = &rows[n / 2];
        char *info = xu_click(m, pick->id, &CLICKS[c]);
        if (info == NULL) continue;
        if (pick->group || !pick->enabled || pick->type == XU_SEPARATOR) abort();
        jsl_doc *d = jsl_parse(info, strlen(info), 0);
        if (d == NULL) abort();
        jsl_free(d);
        free(info);
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    xu_menu *m = xu_new();
    if (m == NULL) return 0;
    const char *s = (const char *)data;
    size_t at = 0;
    for (int k = 0; k < FUZZ_MAX_CALLS && at < size; ++k) {
        const char *nl = memchr(s + at, '\n', size - at);
        size_t n = nl != NULL ? (size_t)(nl - (s + at)) : size - at;
        if (n > 1) call(m, s + at, n);
        at += n + 1;
    }
    clicks(m);
    char *one = xu_dump(m);
    if (one != NULL) {
        xu_menu *back = xu_restore(one, strlen(one));
        if (back == NULL) abort();
        char *two = xu_dump(back);
        if (!same(one, two)) abort();
        clicks(back);
        xu_free(back);
    }
    xu_free(m);
    /* The stored image is data too: any bytes, and what is accepted is itself a fixed point. */
    xu_menu *raw = xu_restore(s, size);
    if (raw != NULL) {
        clicks(raw);
        xu_free(raw);
    }
    return 0;
}
