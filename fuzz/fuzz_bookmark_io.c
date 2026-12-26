/* bookmark files of other browsers and the codec of the sealed file (spec/bookmarks.md). Oracles:
 * what was imported survives the codec, an HTML export read back is the same tree, and merging a
 * tree a second time adds nothing. The manager and the star panel lay out any tree at any size. */

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bookmark_io.h"
#include "bookmark_page.h"

static void same(const bm_tree *a, const bm_tree *b) {
    size_t n = 0, m = 0;
    char *x = bm_format(a, &n), *y = bm_format(b, &m);
    if (x == NULL || y == NULL || n != m || memcmp(x, y, n) != 0) abort();
    free(x);
    free(y);
}

static void check(const bm_tree *t) {
    size_t n = 0, links = 0;
    char *text = bm_format(t, &n), *html = bio_export_html(t, NULL);
    bm_tree *u = bm_parse(text, n, NULL), *v = NULL;
    if (u == NULL) abort();
    same(t, u);
    bm_count(t, &links, NULL);
    if (links > 0) {
        bio_stats st;
        if (bio_import(html, strlen(html), &v, &st) != BIO_OK || st.skipped != 0) abort();
        same(t, v);
    }
    bm_merged m;
    bm_tree *w = bm_new();
    if (bm_merge(w, BM_ROOT, t, NULL) != BM_OK || bm_merge(w, BM_ROOT, t, &m) != BM_OK || m.links + m.folders != 0) abort();
    bm_free(u);
    bm_free(v);
    bm_free(w);
    free(text);
    free(html);
}

/* Random edits: the counts must match a walk. */
static size_t walked(const bm_tree *t, bm_id f) {
    size_t n = 0;
    for (bm_id i = bm_first(t, f); i != BM_NONE; i = bm_next(t, i)) n += 1 + walked(t, i);
    return n;
}

static void edit(bm_tree *t, const uint8_t *d, size_t len) {
    for (size_t i = 0; i + 3 < len && i < 400; i += 4) {
        bm_id a = d[i + 1] % 40u, b = d[i + 2] % 40u, c = d[i + 3] % 40u;
        switch (d[i] % 5u) {
            case 0: (void)bm_move(t, a, b, d[i + 3] & 1 ? c : BM_NONE); break;
            case 1: (void)bm_remove(t, a); break;
            case 2: (void)bm_add(t, a, "n", d[i + 3] & 1 ? "https://n/" : NULL, c, NULL); break;
            case 3: (void)bm_set(t, a, "s", d[i + 3] & 1 ? "https://s/" : NULL); break;
            default: (void)bm_sort(t, a); break;
        }
    }
    size_t links = 0, folders = 0;
    bm_count(t, &links, &folders);
    if (walked(t, BM_ROOT) != links + folders) abort();
}

static double width(void *ctx, const char *s, size_t n, stp_font f) { (void)ctx; (void)s; (void)f; return 7.0 * (double)n; }

static void show(const bm_tree *t, const uint8_t *d, size_t len) {
    static stp_layout l;
    double v[4] = { 900.0, 600.0, 0.0, 40.0 };
    if (len >= sizeof v) memcpy(v, d, sizeof v);
    bm_id hit[32];
    bkp_state s = { .t = t, .folder = len, .editing = len > 0 ? d[0] % 40u : 0, .moving = len > 1 ? d[1] % 9u : 0,
                    .search = len % 3 == 0 ? "s" : "", .hits = hit, .n_hits = bm_search(t, "s", hit, 32), .can_undo = 1 };
    bkp_build(&s, v[0], v[1], v[2], width, NULL, &l);
    for (int i = 0; i < l.n; ++i) if (!isfinite(l.it[i].r.x + l.it[i].r.y + l.it[i].r.w + l.it[i].r.h)) abort();
    bkp_star st = { .t = t, .id = s.editing, .picking = 1, .host = "a.test" };
    stp_rect box;
    bkp_star_build(&st, (stp_rect){ v[3], v[2], v[1], v[0] }, v[0], v[1], width, NULL, &box, &l);
    for (int i = 0; i < l.n; ++i) if (l.it[i].r.y + l.it[i].r.h > box.y + box.h + 1.0) abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    bm_tree *t = NULL;
    if (bio_import(data, size, &t, NULL) == BIO_OK) check(t);
    if (t == NULL) t = bm_parse((const char *)data, size, NULL);
    if (t == NULL) t = bm_new();
    edit(t, data, size);
    check(t);
    show(t, data, size);
    bm_free(t);
    return 0;
}
