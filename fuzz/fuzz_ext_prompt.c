/* libFuzzer: ext_prompt, addon_api and load_status over hostile text and geometry. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "addon_api.h"
#include "ext_pin.h"
#include "ext_prompt.h"
#include "load_status.h"

static double px(void *ctx, const char *s, size_t n, xpr_font f) {
    (void)s;
    return (double)n * (*(const double *)ctx + (double)f);
}

static char *take(const uint8_t **d, size_t *n) {
    size_t l = 0;
    while (l < *n && (*d)[l] != 0) ++l;
    char *s = (char *)malloc(l + 1);
    if (s == NULL) abort();
    memcpy(s, *d, l);
    s[l] = '\0';
    size_t used = l < *n ? l + 1 : l;
    *d += used;
    *n -= used;
    return s;
}

/* A protocol field: looked up or fetched, never painted as it came. */
static void plain(const char *s) {
    for (; *s; ++s)
        if ((unsigned char)*s < 0x20 || *s == 0x7f) abort();
}

static void readable(const char *s) {
    for (const unsigned char *p = (const unsigned char *)s; *p; ++p) {
        if (*p < 0x20 || *p == 0x7f) abort();
        if (p[0] == 0xe2 && p[1] == 0x80 && p[2] >= 0xaa && p[2] <= 0xae) abort();
    }
}

/* A stored list either reads back whole and writes the same, or leaves nothing. */
static void pins(const char *s, size_t n) {
    static xpn_list a, b;
    static char t[XPN_TEXT_MAX];
    char say[XPN_SAY_MAX];
    if (xpn_read(s, n, &a) != 0) {
        if (a.n != 0) abort();
        return;
    }
    size_t k = xpn_write(&a, t, sizeof t);
    if (k == (size_t)-1 || xpn_read(t, k, &b) != 0 || a.n != b.n) abort();
    for (size_t i = 0; i + 1 < a.n; ++i) {
        unsigned f = xpn_judge(&a.v[i], &a.v[i + 1], (int)(i & 1), a.v[i].from, a.v[i + 1].from);
        if (xpn_say(f, &a.v[i], &a.v[i + 1], say) != strlen(say)) abort();
        if (xpn_version_cmp(a.v[i].version, a.v[i + 1].version) != -xpn_version_cmp(a.v[i + 1].version, a.v[i].version)) abort();
    }
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    pins((const char *)data, size);
    aap_req r;
    if (aap_parse((const char *)data, size, &r) == 0) {
        if (r.verb == AAP_NONE) abort();
        if (r.verb == AAP_INSTALL && !aap_origin_ok(r.url)) abort();
        plain(r.id);
        plain(r.url);
    }
    if (size < 12) return 0;
    double w = (double)(data[0] | data[1] << 8) / 16.0, h = (double)(data[2] | data[3] << 8) / 16.0;
    double cw = 1.0 + data[4] / 16.0;
    xpr_in in = { .stage = (xpr_stage)(data[5] % 6), .update = data[6] & 1, .now = (int8_t)data[7], .total = (int8_t)data[8] };
    lds_state st = { 0 };
    double last = 0.0;
    for (int i = 0; i < 8; ++i) {
        double f = lds_step(&st, 1, (lds_phase)(data[9] >> (i & 3) & 7), (int8_t)data[7] * (int64_t)i, (int8_t)data[8], (uint64_t)(data[10] * (unsigned)(i ^ 3)));
        if (!(f >= last && f <= 1.0)) abort();
        last = f;
    }
    double ax = (double)(int8_t)data[11] * 8.0;
    data += 12;
    size -= 12;
    char *name = take(&data, &size), *ver = take(&data, &size), *from = take(&data, &size), *perms = take(&data, &size);
    in.name = name; in.version = ver; in.from = from; in.perms = perms; in.why = name;
    in.perms_more = (size_t)(in.now & 3); in.sha256 = "00";
    char line[LDS_TEXT_MAX];
    if (lds_text((lds_phase)(in.stage & 3), from, in.now, line, sizeof line) >= sizeof line) abort();
    readable(line);
    static xpr_panel p;
    if (xpr_build(&in, w, h, ax, 40.0, px, &cw, &p) == 0) {
        if (p.n_rows > XPR_MAX_ROWS || p.n_buttons < 1) abort();
        for (int i = 0; i < p.n_rows; ++i) {
            readable(p.rows[i].text);
            if (i > 0 && p.rows[i].y < p.rows[i - 1].y + p.rows[i - 1].h - 0.01) abort();
        }
        for (int i = 0; i < p.n_buttons; ++i) {
            chl_rect b = p.buttons[i].r;
            if (!(b.w > 0.0) || xpr_hit(&p, b.x + b.w / 2.0, b.y + b.h / 2.0) != i) abort();
        }
        /* A window tall enough shows everything it announces or says that it does not. */
        if (in.stage == XPR_ASK && h > 300.0 && w > 300.0 && strstr(perms, "<all_urls>, ") == perms) {
            int seen = 0;
            for (int i = 0; i < p.n_rows; ++i)
                seen |= strstr(p.rows[i].text, "Access your") != NULL || strstr(p.rows[i].text, "more permissions") != NULL;
            if (!seen && name[0] != '\0' && cw < 3.0) abort();
        }
    }
    free(name); free(ver); free(from); free(perms);
    return 0;
}
