/*
 * motion (mo_) -- what each animated or transitioning element of one document shows at a given time
 * (spec/motion.md; CSS Animations 1, CSS Transitions 1). Pure: the caller gives the clock (ms). The
 * window keeps one per tab to paint; the worker keeps one to say when the page's events fire.
 */
#ifndef FREEDOM_MOTION_H
#define FREEDOM_MOTION_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

#include "css_motion.h"

typedef struct mo_state mo_state;

/* Events to fire after_ms from now. CANCEL withdraws what is still pending of the same (node, what). */
enum { MO_TRANS_RUN, MO_TRANS_START, MO_TRANS_END, MO_ANIM_START, MO_ANIM_ITER, MO_ANIM_END, MO_CANCEL };
/* what: the bit of a transition (CMO_G_*, or CMO_G_X << CMO_X_*), the name hash of an animation (anim nonzero). */
typedef void (*mo_event_fn)(void *user, int32_t node, int ev, int anim, uint32_t what, double after_ms, double elapsed_ms);

mo_state *mo_new(void);
void      mo_free(mo_state *s);
/* Forgets every element: another document. */
void      mo_reset(mo_state *s);
/* The document as derived now. An element already here whose value moved starts its transitions; one that
 * was not here only shows its value; an animation of the same name goes on. t may be NULL (nothing moves).
 * 0, or -1 without memory (nothing moves any more). */
int       mo_update(mo_state *s, const cmo_table *t, double now, mo_event_fn fn, void *user);
/* Fixes the time mo_get answers for. 1 when something still changes with time. */
int       mo_frame(mo_state *s, double now);
/* What replaces the element's own values in this frame (mask: which groups), or NULL. NULL-safe. */
const cmo_vals *mo_get(const mo_state *s, int32_t node);

#endif
