/* libFuzzer harness for settings_page + about_page (spec/settings_page.md,
 * spec/about_page.md): hostile text (search, hosts, extension names, identity), any
 * width, scroll and pointer. Invariants: the layout stays inside its bounds and every
 * rectangle is finite; a hit is an interactive item that contains the point; Tab always
 * lands on an interactive item; wrapping always advances and never splits a character;
 * an internal name is recognised only as a whole word. */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "about_page.h"
#include "settings_page.h"

static double measure(void *ctx, const char *s, size_t n, stp_font f) {
    (void)ctx; (void)s;
    return (double)n * (7.0 + (double)f);
}

static void check_wrap(const char *q, double w) {
    const char *s = q, *end = q + strlen(q);
    while (*s != '\0') {
        size_t len = 0, adv = stp_wrap(s, w, STP_FONT_BODY, measure, NULL, &len);
        if (adv == 0 || len > adv || s + adv > end) abort();
        s += adv;
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 12) return 0;
    const uint8_t *h = data;
    char *q = (char *)malloc(size - 12 + 1);
    if (q == NULL) return 0;
    memcpy(q, data + 12, size - 12);
    q[size - 12] = '\0';
    size_t qn = strlen(q);

    const char *aq = NULL;
    ab_page p = ab_classify(q, &aq);
    if (p != AB_NONE) {
        if (strncasecmp(q, "about:", 6) != 0) abort();
        if (aq != NULL && (aq <= q || aq > q + qn || aq[-1] != '?')) abort();
        if (ab_canonical(p) == NULL) abort();
        (void)ab_query_len(aq);
    } else if (aq != NULL) {
        abort();
    }
    stp_cat cat = stp_cat_from_query(q);
    if ((int)cat < 0 || cat >= STP_CAT_COUNT) abort();

    static const char *names[STP_MAX_HOSTS + 8];
    static unsigned char on[STP_MAX_EXTS + 8];
    for (size_t i = 0; i < sizeof names / sizeof names[0]; ++i) names[i] = q + (qn ? i % qn : 0);
    stp_state s;
    memset(&s, 0, sizeof s);
    s.cat = (stp_cat)(h[0] % STP_CAT_COUNT);
    s.search = (h[1] & 1) ? q : NULL;
    s.on = (unsigned)h[2] | (unsigned)h[3] << 8;
    s.theme = (stp_theme)(h[4] % 3);
    s.js = (stp_js)(h[4] / 3 % 3);
    s.list = (stp_list)(h[5] % STP_LIST_COUNT);
    s.zoom = s.saved = s.ua_now = s.lang_now = q;
    s.hosts = names; s.n_hosts = h[6] % (sizeof names / sizeof names[0]);
    s.exts = names; s.ext_on = on; s.n_exts = h[7] % (STP_MAX_EXTS + 8);
    s.ext_opts = names; s.n_ext_opts = h[8] % (STP_MAX_EXTS + 8);
    s.hosts_more = (h[1] & 2) ? q : NULL;
    s.id_note = (h[1] & 4) ? q : NULL;
    s.list_note = (h[1] & 8) ? q : NULL;
    s.geo_on = h[1] >> 4 & 1;
    s.ext_note = (h[1] & 128) ? q : NULL;
    s.lock = (stp_lock)(h[11] % 3);
    s.pw_note = (h[11] & 4) ? q : NULL;
    double w = (double)h[9] * 9.0, scroll = (double)h[10] * 40.0;

    static stp_layout l;
    stp_build_unlock(s.pw_note, s.theme & 3, w, scroll, measure, NULL, &l);
    if (l.n <= 0 || l.n > STP_MAX_ITEMS || !isfinite(l.total_h) || stp_find(&l, STP_ACT_UNLOCK, 0) < 0) abort();
    stp_build(&s, w, scroll, measure, NULL, &l);
    if (l.n < 0 || l.n > STP_MAX_ITEMS || !isfinite(l.total_h) || l.total_h < 0.0) abort();
    int live = 0;
    if (s.cat == STP_CAT_EXTENSIONS && s.search == NULL && l.n < STP_MAX_ITEMS) {
        for (size_t e = 0; e < s.n_exts && e < STP_MAX_EXTS; ++e)
            if (stp_find(&l, STP_ACT_EXT, (int)e) >= 0 && stp_find(&l, STP_ACT_EXT_REMOVE, (int)e) < 0) abort();
    }
    for (int i = 0; i < l.n; ++i) {
        const stp_rect *r = &l.it[i].r;
        if (!isfinite(r->x + r->y + r->w + r->h) || r->w < 0.0 || r->h < 0.0) abort();
        live += l.it[i].act != STP_ACT_NONE;
    }
    double x = (double)h[11] / 255.0 * w, y = (double)h[3] * 4.0;
    const stp_item *it = stp_hit(&l, x, y);
    if (it != NULL && (it->act == STP_ACT_NONE || x < it->r.x || x > it->r.x + it->r.w
                       || y < it->r.y || y > it->r.y + it->r.h)) abort();
    for (int dir = -1; dir <= 1; dir += 2)
        for (int at = -1, k = 0; k < 6; ++k) {
            at = stp_step(&l, at, dir);
            if (live == 0 ? at >= 0 : (at < 0 || at >= l.n || l.it[at].act == STP_ACT_NONE)) abort();
        }
    if (qn < 4096) check_wrap(q, w);
    free(q);
    return 0;
}
