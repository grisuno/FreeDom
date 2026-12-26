/*
 * bui_measure -- lays a page out for a load script that measures it (spec/js_geom.md 11).
 *
 * The script waits in the confined worker; its load thread posts the page as it stands to the window,
 * whose font caches belong to it alone, and waits for the table. The window lays out once per
 * question and never waits for anybody.
 */
#define _GNU_SOURCE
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
    rd_doc         *doc;     /* NULL = only the frame's box */
    char           *frame;   /* the <iframe src> the document is shown in; NULL = the window's page */
    jg_table        out;
    int             state;   /* 0 waiting, 1 answered, -1 nobody will */
} layout_ask;

static void ask_unref(layout_ask *a) {
    if (a == NULL || atomic_fetch_sub(&a->refs, 1) != 1) return;
    pthread_cond_destroy(&a->cond);
    pthread_mutex_destroy(&a->mu);
    rd_free(a->doc);
    free(a->frame);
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

static const rd_block *frame_block(const rd_doc *doc, int token) {
    for (size_t i = 0, n = doc != NULL ? rd_count(doc) : 0; i < n; ++i) {
        const rd_block *b = rd_at(doc, i);
        if (b->kind == RD_IMAGE && token > 0 && frame_href_token(b->href) == token) return b;
    }
    return NULL;
}

/* The box of the frame whose token is next, inside the document of the frame `name` laid out at bw x bh. */
static int inner_frame_box(const browser_window *w, const char *name, int token, int *bw, int *bh) {
    const pv_view *v = fh_frame_view(w->live.frames, name, NULL);
    rdp_caps caps = rdp_caps_safe();
    caps.images = caps.css = true;
    rd_doc *doc = NULL;
    jg_table g;
    jg_init(&g);
    int ok = v != NULL && rd_build(v, caps, NULL, &doc) == RD_OK && frame_doc_geometry(doc, *bw, *bh, &g) == 0;
    const rd_block *b = ok ? frame_block(doc, token) : NULL;
    if (b != NULL) {
        const jg_rect *r = jg_finish(&g) == 0 ? jg_find(&g, b->node_id) : NULL;
        if (r != NULL && r->lw > 0 && r->lh > 0) {
            *bw = (int)fmin(r->lw, FRAME_BOX_MAX);
            *bh = (int)fmin(r->lh, FRAME_BOX_MAX);
        } else frame_view_size(w, b, bw, bh);
    }
    jg_free(&g);
    rd_free(doc);
    return b != NULL ? 0 : -1;
}

/* The box a->frame has on the page on screen: its tokens from the page down (fh_name_url). */
static int frame_box(browser_window *w, const char *name, int *bw, int *bh) {
    char *end = NULL;
    const rd_block *b = frame_block(w->doc, (int)strtol(name, &end, 10));
    if (b == NULL) return -1;
    double x, y, rw, rh;
    frame_view_size(w, b, bw, bh);
    const ui_image *slot = find_image(w, b->href);
    if (b->box_w_pct != 0 && (slot == NULL || slot->box_w <= 0) && w->cairo_surface != NULL
        && box_on_window(w, b->node_id, &x, &y, &rw, &rh) && rw >= 1.0) *bw = (int)lround(fmin(rw, FRAME_BOX_MAX));
    while (*end == '.') {
        char outer[sizeof w->frame_path + 1];
        int n = snprintf(outer, sizeof outer, "%.*s:", (int)(end - name), name);
        if (n < 0 || (size_t)n >= sizeof outer) return -1;
        if (inner_frame_box(w, outer, (int)strtol(end + 1, &end, 10), bw, bh) != 0) return -1;
    }
    return 0;
}

/* The document in the box of the <iframe> of the page on screen that asked for a->frame. */
static int measure_in_frame(browser_window *w, layout_ask *a) {
    int bw = 0, bh = 0;
    if (frame_box(w, a->frame, &bw, &bh) != 0) return -1;
    a->out.view_w = bw;
    a->out.view_h = bh;
    return a->doc != NULL ? frame_doc_geometry(a->doc, bw, bh, &a->out) : 0;
}

int measure_wanted(const fetch_job *j) { return j->ask->frame != NULL || !nt_cancelled(j->nav); }

void measure_answer(browser_window *w, layout_ask *a) {
    ask_settle(a, (a->frame != NULL ? measure_in_frame(w, a) : measure_doc(w, a->doc, &a->out)) == 0 ? 1 : -1);
}

int measure_here(void *ctx, const pv_view *view, jg_table *out) {
    const measure_local *m = (const measure_local *)ctx;
    rd_doc *doc = NULL;
    int ok = rd_build(view, wc_render_caps(m->load->wc), m->load->url, &doc) == RD_OK && rd_count(doc) != 0
             && measure_doc(m->w, doc, out) == 0;
    rd_free(doc);
    return ok ? 0 : -1;
}

/* A question with nothing in it yet: one reference is the asker's, the other the job's. */
static layout_ask *ask_new(fetch_job **job) {
    layout_ask *a = (layout_ask *)calloc(1, sizeof *a);
    fetch_job *j = (fetch_job *)calloc(1, sizeof *j);
    if (a == NULL || j == NULL) { free(a); free(j); return NULL; }
    atomic_init(&a->refs, 2);
    jg_init(&a->out);
    pthread_mutex_init(&a->mu, NULL);
    pthread_cond_init(&a->cond, NULL);
    j->ask = a;
    *job = j;
    return a;
}

/* Posts j when ready and waits for the window, no longer than nav lives (NULL = nobody ends it). */
static int ask_window(layout_ask *a, fetch_job *j, int ready, int fd, const nt_token *nav, jg_table *out) {
    if (!ready || write(fd, &j, sizeof j) != (ssize_t)sizeof j) {
        fetch_job_free(j);
        ask_unref(a);
        return -1;
    }
    pthread_mutex_lock(&a->mu);
    for (int waited = 0; a->state == 0 && waited < FC_LAYOUT_WAIT_MS && !(nav != NULL && nt_cancelled(nav)); waited += MEASURE_POLL_MS) {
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

int measure_page(void *ctx, const pv_view *view, jg_table *out) {
    const fetch_job *lj = (const fetch_job *)ctx;
    fetch_job *j = NULL;
    layout_ask *a = ask_new(&j);
    if (a == NULL) return -1;
    j->nav = nt_ref(lj->nav);
    int ready = j->nav != NULL && rd_build(view, wc_render_caps(lj->load->wc), lj->load->url, &a->doc) == RD_OK
                && rd_count(a->doc) != 0;
    return ask_window(a, j, ready, lj->write_fd, lj->nav, out);
}

int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out) {
    fetch_job *j = NULL;
    layout_ask *a = ask_new(&j);
    if (a == NULL) return -1;
    a->frame = strdup(src);
    rdp_caps caps = rdp_caps_safe();
    caps.images = caps.css = true;
    int ready = a->frame != NULL
                && (view == NULL || (rd_build(view, caps, fh_name_url(src), &a->doc) == RD_OK && rd_count(a->doc) != 0));
    return ask_window(a, j, ready, (int)(intptr_t)ctx, NULL, out);
}
