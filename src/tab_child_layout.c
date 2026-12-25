/*
 * tab_child_layout -- the page's geometry inside the worker (spec/js_geom.md).
 *
 * A table arrives after each paint (OP_GEOM), or because a load script measured before there was any
 * paint: then the page as it stands goes to the parent, which lays it out and answers with a table.
 */
#define _GNU_SOURCE

#include "tab_internal.h"

static dom_node_id geom_parent(void *ctx, dom_node_id n) {
    return dom_parent((const dom_index *)ctx, n);
}

int child_install_geometry(child_state *cs, const int32_t *words, size_t n) {
    if (!cs->last_net || cs->js == NULL || cs->idx == NULL) return 0;
    jg_table tmp;
    jg_init(&tmp);
    if (jg_decode(words, n, &tmp) != 0) { jg_free(&tmp); return 0; }
    /* A full table past JG_MAX_RECTS still holds every rect it fit. */
    (void)jg_aggregate(&tmp, geom_parent, cs->idx);
    (void)jd_set_geometry(cs->js, NULL);
    jg_free(&cs->geom);
    cs->geom = tmp;
    return jd_set_geometry(cs->js, &cs->geom) == JD_OK;
}

/* One TAG_LAYOUT exchange. The words are the caller's to free; NULL = refused or a broken pipe. */
static int32_t *ask_parent(child_state *cs, pv_view *v, size_t *n) {
    uint8_t tag = TAG_LAYOUT;
    *n = 0;
    if (tab_write_full(cs->wfd, &tag, 1) != 0 || child_write_view(cs->wfd, cs, v) != 0
        || tab_read_full(cs->rfd, n, sizeof *n) != 0 || *n == 0 || *n > TAB_MAX_GEOM_WORDS) return NULL;
    int32_t *w = (int32_t *)calloc(*n, sizeof *w);
    if (w != NULL && tab_read_full(cs->rfd, w, *n * sizeof *w) != 0) { free(w); w = NULL; }
    return w;
}

void child_layout(void *ctx) {
    child_state *cs = (child_state *)ctx;
    if (cs == NULL || !cs->lay_open || !cs->net_active || cs->doc == NULL) return;
    uint64_t gen = dom_mutation_count(cs->idx);
    double t0 = prof_now_ms();
    if (cs->geom.n > 0 && (gen == cs->lay_gen || t0 < cs->lay_next_ms)) return;
    pv_view *v = NULL;
    if (pv_build_live(cs->doc, cs->last_run_js, cs->last_reader, cs->last_prefers_dark, cs->extern_css,
                      cs->extern_css_len, cs->last_viewport_w, child_sheets(cs), child_cq(cs),
                      &(pv_node_ids){ child_node_id, cs }, &v) != PV_OK) { cs->lay_open = 0; return; }
    size_t n = 0;
    int32_t *w = ask_parent(cs, v, &n);
    pv_free(v);
    if (w == NULL || !child_install_geometry(cs, w, n)) cs->lay_open = 0;   /* nobody to ask */
    free(w);
    double now = prof_now_ms();
    cs->lay_gen = gen;
    cs->lay_next_ms = now + FC_LAYOUT_SPACING * (now - t0);
}
