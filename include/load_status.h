#ifndef FREEDOM_LOAD_STATUS_H
#define FREEDOM_LOAD_STATUS_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * load_status (lds_) -- how far a navigation is and what the window says about it: a fraction that
 * never goes back, its fade at the end, and one line of text. Pure: explicit state, the caller's
 * clock, no I/O. Contract: spec/load_status.md.
 */

#include <stddef.h>
#include <stdint.h>

#define LDS_FADE_MS  350u   /* a finished bar fills up and fades for this long */
#define LDS_TEXT_MAX 160u   /* bytes of the status line, NUL included */

typedef enum lds_phase { LDS_CONNECT = 0, LDS_WAIT, LDS_RECEIVE, LDS_RENDER } lds_phase;

/* Zero-initialised = nothing has loaded yet. */
typedef struct lds_state {
    uint64_t  nav;        /* navigation shown, 0 = none */
    lds_phase phase;
    uint64_t  since_ms;   /* when phase began */
    double    frac;
    uint64_t  done_ms;    /* when the last load ended */
    int       fading;
} lds_state;

/* Advances st to what navigation nav (0: none is loading) shows at t_ms; returns the fraction in
 * [0, 1]. now/total: body bytes received / announced (total <= 0: unknown). NULL st: 0. */
double lds_step(lds_state *st, uint64_t nav, lds_phase phase, int64_t now, int64_t total, uint64_t t_ms);

/* Opacity of the bar at t_ms: 1 while loading, then down to 0 (also: nothing to draw). */
double lds_alpha(const lds_state *st, uint64_t t_ms);

/* "Waiting for HOST..." into out (always terminated). Returns its length, 0 when url has no host. */
size_t lds_text(lds_phase phase, const char *url, int64_t now, char *out, size_t cap);

#endif /* FREEDOM_LOAD_STATUS_H */
