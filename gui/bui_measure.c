/*
 * bui_measure -- lays a page out for a load script that measures it (spec/js_geom.md 11).
 *
 * The script waits in the confined worker; its load thread posts the page as it stands to the window,
 * whose font caches belong to it alone, and waits for the table. The window lays out once per
 * question and never waits for anybody.
 */
#include "browser_ui_internal.h"
#include "bui_layout.h"
#include "bui_shared.h"

#include <stdatomic.h>
#include <time.h>

#define MEASURE_POLL_MS 50   /* how often the waiting thread looks whether the navigation is over */

typedef struct layout_ask {
    atomic_int      refs;    /* the load thread and the posted job */
    pthread_mutex_t mu;
    pthread_cond_t  cond;
    rd_doc         *doc;
    jg_table        out;
    int             state;   /* 0 waiting, 1 answered, -1 nobody will */
} layout_ask;

static void ask_unref(layout_ask *a) {
    if (a == NULL || atomic_fetch_sub(&a->refs, 1) != 1) return;
    pthread_cond_destroy(&a->cond);
    pthread_mutex_destroy(&a->mu);
    rd_free(a->doc);
    jg_free(&a->out);
    free(a);
}

static void ask_settle(layout_ask *a, int state) {
    pthread_mutex_lock(&a->mu);
    if (a->state == 0) a->state = state;
    pthread_cond_signal(&a->cond);
    pthread_mutex_unlock(&a->mu);
}

void measure_drop(layout_ask *a) {
    if (a == NULL) return;
    ask_settle(a, -1);
    ask_unref(a);
}

/* doc as the window would lay it out now, before any of its images. */
static int measure_doc(browser_window *w, rd_doc *doc, jg_table *out) {
    browser_window *mw = (browser_window *)calloc(1, sizeof *mw);
    if (mw == NULL) return -1;
    mw->theme = w->theme;
    mw->zoom_pct = w->zoom_pct;
    mw->width = w->width;
    mw->height = w->height;
    mw->reader = w->reader;
    mw->doc = doc;
    mw->focused_input = -1;
    double cw = content_width(mw), vh = (double)gui_viewport_h(w), top = page_gutter(mw);
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *cr = cairo_create(s);
    rc_layout L;
    layout_doc(cr, mw, cw, &L);
    position_doc(cr, mw, cw, vh, &L);
    out->view_w = out->doc_w = w->width;
    out->view_h = (int32_t)lround(vh);
    out->doc_h = (int32_t)lround(L.total_h + 2.0 * top);
    geom_from_layout(mw, &L, content_left(mw), top, cw, 0.0, out);
    rc_free(&L);
    cairo_destroy(cr);
    cairo_surface_destroy(s);
    free(mw);
    return 0;
}

void measure_answer(browser_window *w, layout_ask *a) {
    ask_settle(a, measure_doc(w, a->doc, &a->out) == 0 ? 1 : -1);
}

int measure_here(void *ctx, const pv_view *view, jg_table *out) {
    const measure_local *m = (const measure_local *)ctx;
    rd_doc *doc = NULL;
    int ok = rd_build(view, wc_render_caps(m->load->wc), m->load->url, &doc) == RD_OK && rd_count(doc) != 0
             && measure_doc(m->w, doc, out) == 0;
    rd_free(doc);
    return ok ? 0 : -1;
}

int measure_page(void *ctx, const pv_view *view, jg_table *out) {
    const fetch_job *lj = (const fetch_job *)ctx;
    layout_ask *a = (layout_ask *)calloc(1, sizeof *a);
    fetch_job *j = (fetch_job *)calloc(1, sizeof *j);
    if (a == NULL || j == NULL) { free(a); free(j); return -1; }
    atomic_init(&a->refs, 2);
    jg_init(&a->out);
    pthread_mutex_init(&a->mu, NULL);
    pthread_cond_init(&a->cond, NULL);
    j->ask = a;
    j->nav = nt_ref(lj->nav);
    if (rd_build(view, wc_render_caps(lj->load->wc), lj->load->url, &a->doc) != RD_OK || rd_count(a->doc) == 0
        || j->nav == NULL || write(lj->write_fd, &j, sizeof j) != (ssize_t)sizeof j) {
        fetch_job_free(j);
        ask_unref(a);
        return -1;
    }
    pthread_mutex_lock(&a->mu);
    for (int waited = 0; a->state == 0 && waited < FC_LAYOUT_WAIT_MS && !nt_cancelled(lj->nav); waited += MEASURE_POLL_MS) {
        struct timespec until;
        clock_gettime(CLOCK_REALTIME, &until);
        until.tv_nsec += MEASURE_POLL_MS * 1000000L;
        if (until.tv_nsec >= 1000000000L) { until.tv_nsec -= 1000000000L; ++until.tv_sec; }
        (void)pthread_cond_timedwait(&a->cond, &a->mu, &until);
    }
    int ok = a->state == 1;
    if (ok) {                        /* the window is done with it */
        *out = a->out;
        jg_init(&a->out);
    }
    pthread_mutex_unlock(&a->mu);
    ask_unref(a);
    return ok ? 0 : -1;
}
