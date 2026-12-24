/*
 * tab_child_motion -- the page's side of CSS animations and transitions (spec/motion.md 5): after each
 * view the worker derives, what starts, ends or stops becomes the events its scripts listen to. What is
 * painted is the window's business; both sides run the same rules (motion.h).
 */
#define _GNU_SOURCE

#include "tab_internal.h"

static void motion_event(void *user, int32_t node, int ev, int anim, uint32_t what, double after_ms, double elapsed_ms) {
    child_state *cs = (child_state *)user;
    int after = node >= 0 ? -1 : (-2 - node) & 1;                    /* pv_motion_key */
    dom_node_id id = (dom_node_id)(node >= 0 ? node : (-2 - node) / 2);
    jd_fire_motion(cs->js, id, after, ev, anim, what, after_ms, elapsed_ms);
}

void child_motion(child_state *cs, const pv_view *v) {
    if (cs->js == NULL || v == NULL) return;
    if (cs->motion == NULL && v->motion.nnode == 0) return;
    if (cs->motion == NULL && (cs->motion = mo_new()) == NULL) return;
    /* A page that never listened still has its state followed: a listener may come later. */
    (void)mo_update(cs->motion, &v->motion, prof_now_ms(), jd_wants_motion(cs->js) ? motion_event : NULL, cs);
}

void child_motion_free(child_state *cs) {
    mo_free(cs->motion);
    cs->motion = NULL;
}
