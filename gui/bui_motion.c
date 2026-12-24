/*
 * bui_motion -- the window's side of CSS animations and transitions (spec/motion.md 4): one clock per
 * page, read once per frame, and the values the painters ask the boxes for.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

void motion_document(browser_window *w) {
    if (w->doc == NULL) return;                  /* between two views of the same page */
    const cmo_table *t = rd_motion(w->doc);
    if (t == NULL && w->live.motion == NULL) return;
    if (w->live.motion == NULL) w->live.motion = mo_new();
    double now = (double)now_ms();
    (void)mo_update(w->live.motion, t, now, NULL, NULL);
    rd_motion_show(w->doc, w->live.motion);
    fc_set_active(&w->fc, mo_frame(w->live.motion, now));
}

void motion_forget(browser_window *w) {
    mo_free(w->live.motion);
    w->live.motion = NULL;
    fc_set_active(&w->fc, 0);
}

int motion_frame(browser_window *w) {
    int moving = w->live.motion != NULL && w->doc != NULL && mo_frame(w->live.motion, (double)now_ms());
    if (w->live.motion != NULL && w->doc != NULL) rd_motion_show(w->doc, w->live.motion);
    fc_set_active(&w->fc, moving);
    return moving;
}

void motion_background(const pv_box_def *def, rc_box *bx) {
    if (def == NULL || def->mo == NULL) return;
    const float *v = def->mo->v;
    if (def->mo->mask & CMO_G_BG) {
        double a = v[CMO_V_BG_A] < 0.f ? 0.0 : v[CMO_V_BG_A] > 1.f ? 1.0 : (double)v[CMO_V_BG_A];
        int c = 0;
        for (int k = CMO_V_BG_R; k <= CMO_V_BG_B; ++k) {
            double x = a > 0.0 ? (double)v[k] / a : 0.0;
            c = c << 8 | (int)lround((x < 0.0 ? 0.0 : x > 1.0 ? 1.0 : x) * 255.0);
        }
        bx->bg_rgb = a > 0.0 ? c : -1;
        bx->bg_alpha = (int)lround(a * 100.0);
    }
    if (def->mo->mask & CMO_G_BGPOS) {
        bx->bg_pos_x = (int)lround((double)v[CMO_V_BX]);
        bx->bg_pos_y = (int)lround((double)v[CMO_V_BY]);
        bx->bg_pos_x_pct = (int)lround((double)v[CMO_V_BXP] * 1000.0);
        bx->bg_pos_y_pct = (int)lround((double)v[CMO_V_BYP] * 1000.0);
    }
}
