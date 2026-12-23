/* load_status -- see include/load_status.h and spec/load_status.md. */
#include "load_status.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define LDS_HOST_MAX 80u

/* Where each phase starts and ends, and the time scale of its unmeasured approach. */
static const struct { double from, to, tau_ms; } SPAN[] = {
    [LDS_CONNECT] = { 0.02, 0.20, 900.0 },
    [LDS_WAIT]    = { 0.20, 0.40, 1500.0 },
    [LDS_RECEIVE] = { 0.40, 0.75, 1500.0 },
    [LDS_RENDER]  = { 0.75, 0.97, 2500.0 },
};

double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms) {
    if (st == NULL) return 0.0;
    if (nav == 0) {
        if (st->nav != 0) {
            st->nav = 0;
            st->done_ms = t_ms;
            st->fading = 1;
            st->frac = 1.0;
        }
        return st->frac;
    }
    if ((int)phase < (int)LDS_CONNECT || (int)phase > (int)LDS_RENDER) phase = LDS_CONNECT;
    if (nav != st->nav) {
        memset(st, 0, sizeof *st);
        st->nav = nav;
        st->phase = phase;
        st->since_ms = t_ms;
    } else if (phase != st->phase) {
        st->phase = phase;
        st->since_ms = t_ms;
    }
    double in = t_ms > st->since_ms ? (double)(t_ms - st->since_ms) : 0.0;
    double k = 1.0 - exp(-in / SPAN[phase].tau_ms);
    if (phase == LDS_RECEIVE && total > 0 && now >= 0 && now <= total) k = (double)now / (double)total;
    double f = SPAN[phase].from + (SPAN[phase].to - SPAN[phase].from) * k;
    if (f > st->frac) st->frac = f;
    return st->frac;
}

double lds_alpha(const lds_state *st, uint64_t t_ms) {
    if (st == NULL) return 0.0;
    if (st->nav != 0) return 1.0;
    if (!st->fading || t_ms < st->done_ms || t_ms - st->done_ms >= LDS_FADE_MS) return 0.0;
    return 1.0 - (double)(t_ms - st->done_ms) / (double)LDS_FADE_MS;
}

/* The host of url (userinfo and port left out), printable ASCII only. */
static size_t host_text(const char *url, char *out, size_t cap) {
    static const char HEX[] = "0123456789ABCDEF";
    const char *s = strstr(url, "://");
    size_t n = 0;
    if (s == NULL) return 0;
    s += 3;
    size_t len = strcspn(s, "/?#\\");
    for (size_t i = len; i > 0; --i)
        if (s[i - 1] == '@') { s += i; len -= i; break; }
    if (s[0] != '[') {
        const char *colon = memchr(s, ':', len);
        if (colon != NULL) len = (size_t)(colon - s);
    }
    for (size_t i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)s[i];
        int plain = c > 0x20 && c < 0x7f;
        if (n + (plain ? 1u : 3u) >= cap) break;
        if (plain) { out[n++] = (char)c; continue; }
        out[n++] = '%';
        out[n++] = HEX[c >> 4];
        out[n++] = HEX[c & 15];
    }
    out[n] = '\0';
    return n;
}

size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap) {
    char host[LDS_HOST_MAX], size[32] = "";
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (url == NULL || host_text(url, host, sizeof host) == 0) return 0;
    const char *verb = phase == LDS_WAIT ? "Waiting for" : phase == LDS_RECEIVE ? "Transferring data from"
                     : phase == LDS_RENDER ? "Opening" : "Connecting to";
    if (phase == LDS_RECEIVE && now >= 1024 * 1024) snprintf(size, sizeof size, " %.1f MB", (double)now / (1024.0 * 1024.0));
    else if (phase == LDS_RECEIVE && now >= 1024) snprintf(size, sizeof size, " %.0f KB", (double)now / 1024.0);
    int r = snprintf(out, cap, "%s %s...%s", verb, host, size);
    if (r < 0 || (size_t)r >= cap) { out[0] = '\0'; return 0; }
    return (size_t)r;
}
