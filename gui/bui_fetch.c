/*
 * bui_fetch — the fetch jobs and load threads: off-window loads, images and fonts, and their
 * completion records (spec/page_load.md, spec/image_loader.md).
 */

#define _GNU_SOURCE

#include "csp.h"
#include "csp_match.h"
#include "bui_shared.h"

static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
                                              void *fetch_ctx, const char *href,
                                              pf_pool *pool, int pooled,
                                              cairo_surface_t **out_surface,
                                              int *out_w, int *out_h);
static void frame_image_ask(browser_window *w, const rd_doc *doc, const char *href);
void gui_load_free(gui_load *g);


void fetch_job_free(fetch_job *j) {
    if (j == NULL) return;
    nt_unref(&j->nav);
    free(j->url);
    free(j->user_agent);
    free(j->proxy_address);
    free(j->username);
    free(j->password);
    free(j->body);
    free(j->content_type);
    free(j->redirect_from);
    free(j->html);
    free(j->forget);
    free(j->ext_block);
    free(j->ext_to);
    free(j->location);
    free(j->csp);
    free(j->nav_from);
    free(j->accept_language);
    free(j->resp_ctype);
    free(j->resp_disp);
    gui_load_free(j->load);
    pgl_fonts_free(j->fonts);
    gui_net_ctx_free(j->font_ctx);
    pv_free(j->preview);
    measure_drop(j->ask);
    free(j->preview_title);
    free(j);
}

/* Polled by libcurl on the fetch thread: a job whose navigation was superseded (Stop,
 * a new navigation, a tab switch) stops its transfer instead of finishing a download
 * nobody will see. */
static int fetch_job_cancelled(void *ctx) {
    const fetch_job *j = (const fetch_job *)ctx;
    return nt_cancelled(j->nav);
}

/* Transfer thread: what the loading bar and the status line say (spec/load_status.md). */
static void fetch_job_phase(void *ctx, sf_xfer_phase phase, int64_t now, int64_t total) {
    static const lds_phase as[] = { [SF_XFER_CONNECT] = LDS_CONNECT, [SF_XFER_WAIT] = LDS_WAIT, [SF_XFER_BODY] = LDS_RECEIVE };
    nt_set_progress(((const fetch_job *)ctx)->nav, (int)as[phase], now, total);
}

/* Worker body: runs the (blocking) policy-enforcing fetch, then posts the job pointer
 * back to the event loop. Pure with respect to the window: it reads/writes only the
 * job and writes one pointer to the pipe. */
static void *fetch_thread(void *arg) {
    fetch_job *j = (fetch_job *)arg;

    sf_config cfg = sf_config_default();
    cfg.user_agent = j->user_agent; /* NULL => sf default */
    cfg.proxy_type = j->proxy_type;
    cfg.proxy_address = j->proxy_address;
    cfg.allow_overlay_http = j->allow_overlay_http;
    cfg.doh = j->doh;
    cfg.policy = j->policy;
    cfg.insecure = j->insecure;
    cfg.impersonate = j->impersonate;
    cfg.username = j->username;
    cfg.password = j->password;
    cfg.redirect_from = j->redirect_from;
    cfg.nav_from = j->nav_from;
    cfg.nav_scripted = j->nav_scripted;
    cfg.share_referrer = j->share_referrer;
    cfg.referrer_policy = j->referrer_policy;
    cfg.accept_language = j->accept_language;
    cfg.cancel_cb = fetch_job_cancelled;
    cfg.cancel_ctx = j;
    cfg.phase_cb = fetch_job_phase;
    cfg.phase_ctx = j;

    sf_response resp;
    memset(&resp, 0, sizeof resp);
    /* The document itself is asked about like any other request (spec/web_request.md). */
    char to[SF_MAX_URL];
    uint16_t by = 0;
    /* A declarativeNetRequest rule that sends the document elsewhere. A form's POST stays: followed as a
     * GET it would lose its body (spec/dnr_redirect.md). */
    if (!j->is_post && wxs_net_route(j->wx, j->url, NULL, RQM_DOCUMENT, "GET", to, sizeof to).verdict == DNR_REDIRECT_URL
        && (j->ext_to = strdup(to)) != NULL) {
        j->status = SF_ERR_NETWORK;
        ssize_t rw = write(j->write_fd, &j, sizeof j);
        if (rw != (ssize_t)sizeof j) fetch_job_free(j);
        return NULL;
    }
    ext_req q = { j->url, NULL, NULL, j->is_post ? "POST" : "GET", RQM_DOCUMENT, j->tab, 0 };
    wr_verdict wv = ext_request_ask(&q, &by, to, sizeof to);
    if (wv != WR_PASS) {
        const char *id = wxs_ext_id(j->wx, by);
        if (wv == WR_REDIRECT) j->ext_to = strdup(to);
        if (j->ext_to == NULL) j->ext_block = strdup(id != NULL ? id : "?");
        j->status = SF_ERR_NETWORK;
        ssize_t bw = write(j->write_fd, &j, sizeof j);
        if (bw != (ssize_t)sizeof j) fetch_job_free(j);
        return NULL;
    }
    wxs_hdr_ask hq = { j->wx, NULL, RQM_DOCUMENT };
    ext_hdr_ask hk = { .q = &q, .a = j->wx != NULL ? &hq : NULL, .w = j->win, .page_trusted = -1, .to = to, .cap = sizeof to,
                       .coop = &j->coop_via, .forget = &j->forget };
    cfg.hop_cb = ext_hop;
    cfg.hop_ctx = &hk;
    if (j->wx != NULL) { cfg.hdr_cb = ext_request_headers; cfg.hdr_ctx = &hk; }
    sf_status s = j->is_post
        ? fetch_post_navigable(j->url, &cfg, j->body, j->body_len, j->content_type,
                               &resp, &j->downgraded, j->allowlisted)
        : fetch_follow_navigable(j->url, &cfg, &resp, &j->downgraded, j->allowlisted);

    if (hk.away) j->ext_to = strdup(to);
    if (s == SF_OK && resp.final_url != NULL) q.url = resp.final_url;
    if (s == SF_OK && j->wx != NULL && ext_response_judge(&hk, &resp, to, sizeof to) == WR_REDIRECT) j->ext_to = strdup(to);
    if (hk.cancelled || j->ext_to != NULL) {
        const char *id = wxs_ext_id(j->wx, hk.by);
        if (j->ext_to == NULL) j->ext_block = strdup(id != NULL ? id : "?");
        s = SF_ERR_NETWORK;
    }
    ext_request_done(&q, s == SF_OK ? (int)resp.http_code : 0);
    /* The document belongs to where it came from: its origin, trust, cookies and location are the
     * final URL's. One whose origin is unknown is refused, never lent the requested one's. */
    if (s == SF_OK && !j->is_post) {
        char doc_url[SF_MAX_URL];
        int rd = sf_document_url(j->url, resp.final_url, doc_url, sizeof doc_url);
        char *u = (rd == 1) ? strdup(doc_url) : NULL;
        if (rd < 0 || (rd == 1 && u == NULL)) s = SF_ERR_INVALID_URL;
        if (u != NULL) { free(j->url); j->url = u; j->redirected = 1; }
    }
    j->status = s;
    if (s == SF_OK) {
        j->html = (char *)resp.body; resp.body = NULL; /* move ownership to the job */
        j->html_len = resp.body_len;
        j->http_code = resp.http_code;
        j->location = (resp.location != NULL) ? strdup(resp.location) : NULL;
        j->rpolicy = (int)rqm_rp_from_headers(resp.headers);
        j->inline_ok = csp_headers_inline_attr_ok(resp.headers);
        j->coop = rsg_coop(resp.headers);
        storage_forget_note(&j->forget, resp.final_url, resp.headers);
        int no_mem = 0;
        j->csp = cspm_from_headers(resp.headers, &no_mem);
        if (no_mem) j->status = SF_ERR_OOM;
        /* Move the headers that drive the render-vs-download decision (no extra copy). */
        j->resp_ctype = resp.content_type; resp.content_type = NULL;
        j->resp_disp  = resp.content_disposition; resp.content_disposition = NULL;
        /* An image is shown, from the bytes that just came. */
        size_t in = 0;
        char *ip = j->save || dl_should_download("text/html", j->resp_disp) || j->resp_ctype == NULL ? NULL
                 : dl_image_page(j->html, j->html_len, j->resp_ctype, NULL, &in);
        char *ht = ip != NULL ? strdup("text/html") : NULL;
        if (ht != NULL) {
            free(j->html);
            j->html = ip;
            j->html_len = in;
            free(j->resp_ctype);
            j->resp_ctype = ht;
        } else {
            free(ip);
        }
        /* Text is shown, never parsed as markup; a file to save or install keeps its bytes. */
        if (!j->save && dl_is_text(j->resp_ctype) && !dl_should_download(j->resp_ctype, j->resp_disp)
            && !xi_offer(j->url, j->resp_ctype)) {
            size_t n = 0;
            char *page = dl_text_page(j->html, j->html_len, j->url, &n);
            free(j->html);
            j->html = page;
            j->html_len = n;
            if (page == NULL) j->status = SF_ERR_OOM;
        }
        int r1 = snprintf(j->tls, sizeof j->tls, "%s", resp.tls_version ? resp.tls_version : "");
        int r2 = snprintf(j->group, sizeof j->group, "%s",
                          resp.negotiated_group ? resp.negotiated_group : "");
        if (r1 < 0 || (size_t)r1 >= sizeof j->tls) j->tls[0] = '\0';       /* never a cut name */
        if (r2 < 0 || (size_t)r2 >= sizeof j->group) j->group[0] = '\0';
    }
    sf_response_free(&resp);

    ssize_t wr = write(j->write_fd, &j, sizeof j);
    if (wr != (ssize_t)sizeof j) fetch_job_free(j); /* pipe gone (shutdown): no reader */
    return NULL;
}

/* Cancels the active tab's network navigation (its transfer stops at the next libcurl
 * poll, its result is dropped) and lets go of it. Idempotent. */
void nav_supersede(browser_window *w) {
    nt_cancel(w->nav);
    nt_unref(&w->nav);
}

/* The Referrer Policy of the document at url: this tab's, one of its frames' or another tab's. */
static int doc_rpolicy(const browser_window *w, const char *url) {
    if (url == NULL || (w->cur_top != NULL && strcmp(url, w->cur_top) == 0)) return w->cur_rpolicy;
    tab *t = NULL;
    if (fh_frame_view(w->live.frames, url, &t) != NULL && t != NULL) return tab_referrer_policy(t);
    for (int i = 0; i < w->tab_count; ++i) {
        const tab_ctx *c = &w->tab_slots[i];
        if (i != w->active_tab && c->cur_top != NULL && strcmp(url, c->cur_top) == 0) return c->cur_rpolicy;
    }
    return RQM_RP_UNSET;
}

/* Spawns a detached worker to fetch url under cfg (already gated by prepare_fetch).
 * The caller has bumped w->net_gen for this navigation; the job snapshots it. Returns
 * nonzero on success. On failure nothing is launched and the caller shows an error. */
static int launch(browser_window *w, const char *url, const sf_config *cfg,
                        int allowlisted, int is_post, const void *body, size_t body_len,
                        const char *content_type, int save, nt_token **addon) {
    if (w->fetch_pipe[1] < 0) return 0;
    fetch_job *j = (fetch_job *)calloc(1, sizeof *j);
    if (j == NULL) return 0;

    j->write_fd = w->fetch_pipe[1];
    /* A launch supersedes this tab's previous navigation and opens its own. */
    if (!save) {
        nav_supersede(w);
        w->nav = nt_new();
    }
    j->nav = save ? nt_new() : nt_ref(w->nav);
    j->save = save;
    j->addon = addon != NULL;
    if (j->nav == NULL) { fetch_job_free(j); return 0; }
    j->tab = w->live.uid;
    j->wx = w->webext;
    j->win = w;
    j->is_post = is_post;
    j->proxy_type = cfg->proxy_type;
    j->allow_overlay_http = cfg->allow_overlay_http;
    j->doh = cfg->doh;
    j->policy = cfg->policy;
    j->insecure = cfg->insecure;
    j->allowlisted = allowlisted;
    j->impersonate = cfg->impersonate;
    j->url = strdup(url);
    j->user_agent = (cfg->user_agent != NULL) ? strdup(cfg->user_agent) : NULL;
    j->proxy_address = (cfg->proxy_address != NULL) ? strdup(cfg->proxy_address) : NULL;
    j->username = (cfg->username != NULL) ? strdup(cfg->username) : NULL;
    j->password = (cfg->password != NULL) ? strdup(cfg->password) : NULL;
    j->redirect_from = (cfg->redirect_from != NULL) ? strdup(cfg->redirect_from) : NULL;
    j->accept_language = (cfg->accept_language != NULL) ? strdup(cfg->accept_language) : NULL;
    if (w->nav_why != NAV_TYPED) {
        const char *from = (w->nav_opener != NULL) ? w->nav_opener : w->cur_top;
        j->nav_from = strdup(from != NULL ? from : "about:blank");   /* unknown is not the user */
        j->share_referrer = (w->nav_opener != NULL) ? w->nav_opener_trusted : page_trusted(w);
        j->referrer_policy = (w->nav_rpolicy != RQM_RP_UNSET) ? w->nav_rpolicy : doc_rpolicy(w, from);
        j->nav_scripted = (w->nav_why == NAV_SCRIPT);
    }
    if (is_post) {
        j->content_type = (content_type != NULL) ? strdup(content_type) : NULL;
        if (body_len > 0) {
            j->body = malloc(body_len);
            if (j->body != NULL) { memcpy(j->body, body, body_len); j->body_len = body_len; }
        }
    }
    /* Bail if any required copy failed (an OOM mid-setup must not fetch a truncated body). */
    if (j->url == NULL ||
        (cfg->user_agent != NULL && j->user_agent == NULL) ||
        (cfg->proxy_address != NULL && j->proxy_address == NULL) ||
        (cfg->redirect_from != NULL && j->redirect_from == NULL) ||
        (w->nav_why != NAV_TYPED && j->nav_from == NULL) ||
        (is_post && content_type != NULL && j->content_type == NULL) ||
        (is_post && body_len > 0 && j->body == NULL)) {
        fetch_job_free(j);
        return 0;
    }

    pthread_t th;
    nt_token *ref = addon != NULL ? nt_ref(j->nav) : NULL;     /* j is the thread's once it runs */
    if (pthread_create(&th, NULL, fetch_thread, j) != 0) {
        nt_unref(&ref);
        fetch_job_free(j);
        return 0;
    }
    pthread_detach(th);
    if (addon != NULL) *addon = ref;
    return 1;
}

int fetch_launch(browser_window *w, const char *url, const sf_config *cfg,
                        int allowlisted, int is_post, const void *body, size_t body_len,
                        const char *content_type) {
    return launch(w, url, cfg, allowlisted, is_post, body, body_len, content_type, 0, NULL);
}

void save_url_as(browser_window *w, const char *url) {
    sf_config cfg;
    fetch_prep pr;
    nav_cause was = w->nav_why;
    w->nav_why = NAV_LINK;          /* this page is where it was asked from: net_guard, Referer */
    int ok = prepare_fetch(w, url, &cfg, &pr) && launch(w, url, &cfg, pr.allowlisted, 0, NULL, 0, NULL, 1, NULL);
    w->nav_why = was;
    browser_set_status(&w->bs, ok ? "Downloading..." : pr.err[0] != '\0' ? pr.err : "Could not start the download.", now_ms());
    redraw(w);
}

nt_token *addon_launch(browser_window *w, const char *url) {
    sf_config cfg;
    fetch_prep pr;
    nt_token *t = NULL;
    nav_cause was = w->nav_why;
    w->nav_why = NAV_LINK;
    if (prepare_fetch(w, url, &cfg, &pr)) (void)launch(w, url, &cfg, pr.allowlisted, 0, NULL, 0, NULL, 1, &t);
    w->nav_why = was;
    return t;
}

void memo_surface_free(void *v) { cairo_surface_destroy((cairo_surface_t *)v); }
static img_fail_reason fetch_decode_image(browser_window *w, tab *t, tab_fetch_fn img_fetch,
                                          void *fetch_ctx, const char *href,
                                          pf_pool *pool, int pooled,
                                          cairo_surface_t **out_surface,
                                          int *out_w, int *out_h) {
    *out_surface = NULL;
    *out_w = 0;
    *out_h = 0;
    char key[URL_MAX_LEN + 1];
    if (w->painter != NULL && !du_is_data_url(href)) {      /* frames of one page share the memo */
        if (url_resolve_page(w->cur_top, href, key, sizeof key) != URL_OK) return IMG_FAIL_FETCH;
        href = key;
    }
    if (w->img_memo != NULL) {   /* decoded on an earlier repaint of this page (spec/img_memo.md) */
        int mw = 0, mh = 0;
        cairo_surface_t *ms = (cairo_surface_t *)imc_get(w->img_memo, href, &mw, &mh);
        if (ms != NULL) {
            *out_surface = cairo_surface_reference(ms);
            *out_w = mw;
            *out_h = mh;
            return IMG_FAIL_OK;
        }
    }
    if (w->painter != NULL) {              /* a frame is painted on the window's thread: never wait */
        frame_image_ask(w->painter, w->doc, href);
        return IMG_FAIL_FETCH;
    }
    img_fail_reason r = fetch_decode_image_now(w, t, img_fetch, fetch_ctx, href, pool, pooled,
                                               out_surface, out_w, out_h);
    if (r == IMG_FAIL_OK && w->img_memo != NULL && *out_surface != NULL) {
        size_t bytes = (size_t)cairo_image_surface_get_stride(*out_surface)
                       * (size_t)cairo_image_surface_get_height(*out_surface);
        (void)imc_put(w->img_memo, href, cairo_surface_reference(*out_surface), *out_w, *out_h, bytes);
    }
    return r;
}

static img_fail_reason fetch_decode_image_now(browser_window *w, tab *t, tab_fetch_fn img_fetch,
                                              void *fetch_ctx, const char *href,
                                              pf_pool *pool, int pooled,
                                              cairo_surface_t **out_surface,
                                              int *out_w, int *out_h) {
    tab_image img;
    tab_status ds;

    if (du_is_data_url(href)) {
        ds = tab_decode_image_data_url(t, href, &img);
        if (ds != TAB_OK || img.data == NULL) { tab_image_free(&img); return IMG_FAIL_DECODE; }
        *out_surface = surface_from_pixels(&img);
        img_fail_reason r = IMG_FAIL_OK;
        if (*out_surface != NULL) { *out_w = (int)img_css_w(&img); *out_h = (int)img_css_h(&img); }
        else r = IMG_FAIL_SURFACE;
        tab_image_free(&img);
        return r;
    }

    uint8_t *bytes = NULL;
    size_t bytes_len = 0;
    if (url_is_file(w->cur_top)) {
        const char *p = url_file_path(href);
        if (p == NULL) return IMG_FAIL_LOCAL_READ;
        bytes = read_file_bounded(p, UI_IMAGE_MAX_BODY, &bytes_len);
        if (bytes == NULL) return IMG_FAIL_LOCAL_READ;
    } else {
        int rc = -1, st = 0;
        char *bd = NULL, *ct = NULL;
        size_t bl = 0;
        if (!(pooled && pool != NULL && pf_pool_take(pool, href, &rc, &st, &bd, &bl, &ct)))
        {
            rqm_ask who = rqm_get_ask();
            who.own_rp = rd_image_rpolicy(w->doc, href);
            rqm_ask outer = rqm_set_ask(who);
            rc = img_fetch(fetch_ctx, "GET", href, NULL, 0, &st, &bd, &bl, &ct);
            (void)rqm_set_ask(outer);
        }
        free(ct);
        if (rc != 0 || bd == NULL) { free(bd); return IMG_FAIL_FETCH; }
        bytes = (uint8_t *)bd;
        bytes_len = bl;
    }

    ds = tab_decode_image(t, bytes, bytes_len, &img);
    free(bytes);
    if (ds != TAB_OK || img.data == NULL) { tab_image_free(&img); return IMG_FAIL_DECODE; }
    *out_surface = surface_from_pixels(&img);
    img_fail_reason r = IMG_FAIL_OK;
    if (*out_surface != NULL) { *out_w = (int)img_css_w(&img); *out_h = (int)img_css_h(&img); }
    else r = IMG_FAIL_SURFACE;
    tab_image_free(&img);
    return r;
}

/* A lazy image (loading="lazy") is only DEFERRED in the window, where load_lazy_images
 * fetches it when it nears the viewport; a one-shot render (PNG/PDF) has no scroll, so it
 * loads everything (`defer` = 0), exactly as before. */
static int image_is_deferred(const browser_window *w, const rd_block *b, int defer) {
    return defer && b->img_lazy && b->img_decision == RDP_IMG_ALLOW && b->href != NULL
           && w->cur_top != NULL && !url_is_file(w->cur_top) && !du_is_data_url(b->href);
}

/* A live <iframe> run is painted from its frame's own document (spec/frame_broker.md section 5):
 * its "image" is a surface rendered here, never bytes fetched from the network. */
int is_frame_href(const char *href) {
    return href != NULL && strncmp(href, PV_FRAME_SCHEME, sizeof PV_FRAME_SCHEME - 1) == 0;
}
int is_canvas_href(const char *href) { return pv_canvas_src_node(href) >= 0; }

/* A scripted canvas's slot takes the pixels its document carries (spec/js_canvas.md 4): no
 * fetch, no decode. A canvas without pixels keeps no surface and paints nothing. */
void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot) {
    const pv_canvas *pc = rd_canvas_find(doc, b->href);
    if (slot->surface != NULL) cairo_surface_destroy(slot->surface);
    slot->surface = NULL;
    if (pc == NULL) return;
    cairo_surface_t *s = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, (int)pc->w, (int)pc->h);
    if (cairo_surface_status(s) != CAIRO_STATUS_SUCCESS) { cairo_surface_destroy(s); return; }
    cairo_surface_flush(s);
    unsigned char *d = cairo_image_surface_get_data(s);
    int st = cairo_image_surface_get_stride(s);
    for (uint32_t y = 0; y < pc->h; ++y)
        memcpy(d + (size_t)y * (size_t)st, pc->data + (size_t)y * pc->stride, (size_t)pc->w * 4u);
    cairo_surface_mark_dirty(s);
    slot->surface = s;
    slot->nat_w = (int)pc->w;
    slot->nat_h = (int)pc->h;
}

static il_loader *page_images(browser_window *w) {
    if (w->live.imgs == NULL)
        w->live.imgs = il_new(gui_image_fetch_bg, gui_net_ctx_new(w), gui_net_ctx_free, w->img_pipe[1]);
    return w->live.imgs;
}

/* Asks the page's loader under the image's own Referrer Policy, when doc gives it one. */
static int loader_ask(browser_window *w, const rd_doc *doc, const char *href, const char *data) {
    rqm_ask who = rqm_get_ask();
    who.own_rp = rd_image_rpolicy(doc, href);
    rqm_ask outer = rqm_set_ask(who);
    int r = il_request(page_images(w), href, data);
    (void)rqm_set_ask(outer);
    return r;
}

/* An image inside an iframe of this page: asked for once; the frame repaints when it lands. */
static void frame_image_ask(browser_window *w, const rd_doc *doc, const char *href) {
    page_live *l = &w->live;
    for (size_t i = 0; i < l->frame_wantn; ++i) if (strcmp(l->frame_want[i], href) == 0) return;
    if (l->frame_wantn >= sizeof l->frame_want / sizeof l->frame_want[0]) return;
    char *own = strdup(href);
    if (own == NULL) return;
    if (loader_ask(w, doc, href, NULL) != 0) { free(own); return; }
    l->frame_want[l->frame_wantn++] = own;
    l->imgs_pending++;
}

/* Hands one image to the page's loader (spec/page_load.md); the slot settles in images_land. A URL
 * already on its way is not asked for twice: images_land fills every slot that names it. */
void image_ask(browser_window *w, const char *href, int *state) {
    for (size_t i = 0; i < w->image_count; ++i)
        if (w->images[i].deferred == IMG_ASKED && strcmp(w->images[i].href, href) == 0) { *state = IMG_ASKED; return; }
    for (size_t i = 0; i < w->bg_image_count; ++i)
        if (w->bg_images[i].deferred == IMG_ASKED && strcmp(w->bg_images[i].url, href) == 0) { *state = IMG_ASKED; return; }
    const char *src = rd_image_url(w->doc, href);
    if (src != NULL && loader_ask(w, w->doc, href, src != href ? src : NULL) == 0) {
        *state = IMG_ASKED;
        w->live.imgs_pending++;
    } else {
        *state = IMG_SETTLED;      /* refused: the alt text, like any image that is not available */
    }
}

void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
                        int defer) {
    if (w->doc == NULL) return;
    size_t n = rd_count(w->doc);
    size_t nimg = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind == RD_IMAGE) nimg++;
        else if (b->kind == RD_VIDEO && b->poster_src != NULL) nimg++;
    }
    if (nimg == 0) return;

    w->images = (ui_image *)calloc(nimg, sizeof *w->images);
    if (w->images == NULL) return; /* fail closed: no images, page still shows */
    if (defer) w->image_count = nimg;   /* image_ask looks for a URL already on its way */

    /* Hito 29: fetch the page's network images IN PARALLEL through the same
     * per-image gates (gui_image_fetch); decoding stays serial in the confined
     * worker (one pipe). The pooled URL list is exactly what the serial loop
     * would fetch -- rd_build already applied the per-image policy -- so the
     * pool changes WHEN bytes move, never WHAT is fetched. */
    const char *purls[PF_MAX_REFS];
    size_t np = 0;
    if (w->cur_top != NULL && !url_is_file(w->cur_top)) {
        for (size_t i = 0; i < n && np < PF_MAX_REFS; ++i) {
            const rd_block *b = rd_at(w->doc, i);
            /* A data: URI's bytes are already in the document -- nothing to
             * prefetch, and it is not a real network request the pool fetcher
             * could perform. */
            if (b->kind == RD_IMAGE && b->img_decision == RDP_IMG_ALLOW
                && b->href != NULL && !du_is_data_url(b->href) && !is_frame_href(b->href)
                && !is_canvas_href(b->href) && b->img_rp == 0      /* the pool asks for all under one policy */
                && !image_is_deferred(w, b, defer))
                purls[np++] = b->href;
        }
    }
    pf_pool imgpool;
    int pooled = np > 1 && !defer && w->painter == NULL   /* a frame in the window: its loader asks */
                 && pf_pool_start(&imgpool, purls, np, img_fetch, fetch_ctx) == 0;

    size_t k = 0;
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        /* Process both <img> tags (RD_IMAGE) and <video> poster images (RD_VIDEO
         * with poster_src). Non-matching blocks are skipped entirely. */
        int is_poster = (b->kind == RD_VIDEO);
        if (b->kind != RD_IMAGE && (!is_poster || b->poster_src == NULL)) continue;
        const char *img_href = is_poster ? b->poster_src : b->href;
        ui_image *slot = &w->images[k++];
        slot->href = (img_href != NULL) ? strdup(img_href) : NULL;

        /* render_doc already applied the policy: only an ALLOW image with a src is
         * loaded. cur_top is the origin (https remote, or file:// local) that a
         * fetched image is resolved/routed against -- a data: URL needs no origin
         * at all (render_doc's decision for it is origin-independent too), so it
         * is exempt from this guard. */
        const char *target_url = is_poster ? b->poster_src : b->href;
        if (target_url == NULL) continue;
        if (is_poster) {
            /* Poster: always ALLOW (the video block itself was gated by caps.images
             * in rd_build). No fail reason to set on the block. */
            if (defer) { if (slot->href != NULL) image_ask(w, slot->href, &slot->deferred); continue; }
            fetch_decode_image(w, t, img_fetch, fetch_ctx, target_url,
                               &imgpool, pooled,
                               &slot->surface, &slot->nat_w, &slot->nat_h);
        } else {
            if (b->img_decision != RDP_IMG_ALLOW) continue;
            if (is_frame_href(b->href)) { fill_frame_slot(w, b, slot, img_fetch, fetch_ctx); continue; }
            if (is_canvas_href(b->href)) { fill_canvas_slot(w->doc, b, slot); continue; }
            if (w->cur_top == NULL && !du_is_data_url(b->href)) continue;
            if (image_is_deferred(w, b, defer)) { slot->deferred = IMG_DEFERRED; continue; }
            if (defer) { if (slot->href != NULL) image_ask(w, slot->href, &slot->deferred); continue; }
            img_fail_reason reason = fetch_decode_image(w, t, img_fetch, fetch_ctx, target_url,
                                                         &imgpool, pooled,
                                                         &slot->surface, &slot->nat_w, &slot->nat_h);
            if (reason != IMG_FAIL_OK) {
                rd_block *rw = (rd_block *)b;
                rw->img_fail = reason;
            }
        }
    }
    w->image_count = k;
    if (pooled) pf_pool_finish(&imgpool);
}

/* Fetches and decodes every box's resolved CSS background-image into w->bg_images
 * (2026-07-16, mirrors load_images -- see fetch_decode_image). rd_build already
 * resolved+gated bg_image_url: a box here either has an ALLOW'd absolute/data URL
 * or an empty string (unset, blocked, or off by caps.images), so there is no
 * decision to re-check, unlike load_images which still reads b->img_decision (a
 * box def carries no decision field, only the already-cleared-or-not URL). Not
 * prefetch-pooled in v1 (see fetch_decode_image); a page with many distinct
 * background-images fetches them serially, same as it would without a pool. */
/* lazy != 0 (the window): every image is only REGISTERED, deferred until its box nears the
 * viewport (load_lazy_bg_images). lazy == 0 (headless export): fetched now, a page export is whole. */
static void load_box_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx,
                           int lazy) {
    if (w->doc == NULL) return;
    size_t nb = rd_box_count(w->doc);
    size_t nwith = 0;
    for (size_t i = 0; i < nb; ++i) {
        const pv_box_def *bx = rd_box_at(w->doc, i);
        if (bx->bg_image_url[0] != '\0') nwith++;
        if (bx->bg_image_url2[0] != '\0') nwith++;
        if (bx->mask_url[0] != '\0') nwith++;
    }
    if (nwith == 0) return;

    w->bg_images = (ui_bg_image *)calloc(nwith, sizeof *w->bg_images);
    if (w->bg_images == NULL) return; /* fail closed: no backgrounds, page still shows */

    size_t k = 0;
    for (size_t i = 0; i < nb; ++i) {
        const pv_box_def *bx = rd_box_at(w->doc, i);
        /* layer 0/1: the two background-image layers (R5b); 2: the mask-image url (tanda 83),
         * which find_bg_image serves to the mask builder by URL like any background. */
        for (int layer = 0; layer < 3; ++layer) {
            const char *u = layer == 0 ? bx->bg_image_url
                          : layer == 1 ? bx->bg_image_url2 : bx->mask_url;
            if (u[0] == '\0' || k >= nwith) continue;
            const char *src = rd_image_url(w->doc, u);
            if (src == NULL || (w->cur_top == NULL && !du_is_data_url(src))) continue;
            ui_bg_image *slot = &w->bg_images[k++];
            slot->url = strdup(u);
            slot->box = (int)i;
            /* data: costs no network, but a data: MASK still costs a worker round trip and
             * a raster per URL (GitHub: 30 icon masks): in the window it waits for its box
             * to near the viewport like any lazy image. */
            if (lazy) { slot->deferred = (slot->url != NULL) ? IMG_DEFERRED : IMG_SETTLED; continue; }
            /* Many boxes share one image (GitHub: 30 masked icons over a handful of
             * data: SVGs): decode each URL once and share the surface by reference,
             * so free_bg_images' per-slot destroy stays balanced. */
            const ui_bg_image *same = NULL;
            for (size_t q = 0; q + 1 < k && same == NULL; ++q)
                if (w->bg_images[q].surface != NULL && w->bg_images[q].url != NULL &&
                    strcmp(w->bg_images[q].url, u) == 0)
                    same = &w->bg_images[q];
            if (same != NULL) {
                slot->surface = cairo_surface_reference(same->surface);
                slot->nat_w = same->nat_w;
                slot->nat_h = same->nat_h;
                continue;
            }
            fetch_decode_image(w, t, img_fetch, fetch_ctx, src, NULL, 0,
                               &slot->surface, &slot->nat_w, &slot->nat_h);
        }
    }
    w->bg_image_count = k;
}

void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy) {
    if (w->doc == NULL) return;
    load_box_images(w, t, img_fetch, fetch_ctx, lazy);
    size_t from = w->bg_image_count;
    svg_picture_slots(w);
    for (size_t i = from; !lazy && i < w->bg_image_count; ++i) {
        ui_bg_image *s = &w->bg_images[i];
        s->deferred = IMG_SETTLED;
        fetch_decode_image(w, t, img_fetch, fetch_ctx, s->url, NULL, 0, &s->surface, &s->nat_w, &s->nat_h);
    }
}

/* Renders the cached page source into the page/doc using the current capabilities.
 * No network: a capability toggle (images/CSS) re-renders from cache. Does nothing
 * when there is no cached source (start/error pages stay in plain-text mode).
 *
 * allow_js_nav: on a FRESH load (not a toggle re-render) the page's JS may request a
 * navigation (location.href=/assign/replace); the worker reports it and the trusted
 * parent (tab) already gated it (ln_resolve). We then drive it through the normal
 * load path so it re-applies ALL network policy. A toggle re-render passes 0 so a
 * settled page is not re-navigated every time the user flips a switch. */
/* Resolves the JS policy for the current page's host (Secure by Default: off unless
 * the global mode is ON or the host is on the js.conf allowlist). Pure read of the
 * window state; reused by render_current_ex and the Freebug REPL's lazy worker. */
int page_js_host_allowlisted(const browser_window *w) {
    char js_host[256];
    if (page_policy_host(w, js_host, sizeof js_host))
        return hb_is_allowlisted(w->js_hosts, js_host);
    return 0;
}
int compute_page_js(const browser_window *w) {
    return jsp_enabled(w->js_mode, page_js_host_allowlisted(w));
}

/* Trusted-host doctrine (Hito 28): a host the user declared trustworthy twice --
 * JS enabled for it AND explicitly on allow.conf -- gets the full modern
 * experience (author CSS + images on, and page-JS network access) without
 * per-session toggles. Reader mode is applied afterwards by callers and wins. */
int page_trusted(const browser_window *w) {
    return jsp_trusted(compute_page_js(w), page_host_allowlisted(w));
}

/* The capabilities of THIS page (webcaps): the user's toggles widened by the host's trust,
 * or an extension's own page. One derivation for the load, every re-render and the Freebug REPL worker. */
wc_caps page_wc(const browser_window *w) {
    return wc_derive((wc_input){
        .js_mode       = w->js_mode,
        .host_in_js    = page_js_host_allowlisted(w),
        .host_in_allow = page_host_allowlisted(w),
        .reader        = w->reader,
        .user_css      = w->caps.css,
        .user_images   = w->caps.images || dl_is_image_page(w->cur_html, w->cur_html_len),
        .ext_styles    = w->cur_top != NULL && wxs_styles(w->webext, w->cur_top, 0),
        .ext_page      = ext_page_index(w, w->cur_top) != (size_t)-1,
    });
}

size_t ext_page_index(const browser_window *w, const char *url) {
    char id[160], path[300];
    if (w == NULL || url == NULL || wx_ext_url(url, id, sizeof id, path, sizeof path) != 0) return (size_t)-1;
    return wxs_ext_index(w->webext, id);
}

void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup) {
    size_t n = 0;
    size_t pe = ext_page_index(w, url);
    uint8_t *b = pe != (size_t)-1 ? wxs_page_bundle(w->webext, pe, popup, &n)   /* its own page: the API */
               : (url != NULL) ? wxs_bundle_for(w->webext, url, 0, &n) : NULL;
    tab_set_extensions(t, b, n);
    free(b);
}

/* The page origin ("https://host[:port]") localStorage is keyed by, or 0 when the
 * page has none (a local file never reaches the store: it is never trusted). */
static int page_origin(const char *url, char *out, size_t outsz) {
    url_parts u;
    if (url == NULL || url_split(url, &u) != URL_OK || u.origin_len == 0
        || u.origin_len >= outsz) return 0;
    memcpy(out, u.origin, u.origin_len);
    out[u.origin_len] = '\0';
    return 1;
}

/* The store of an area and the key of the page on screen in it: sessionStorage is of this tab too. */
static wst_db **page_store(browser_window *w, wst_area a, char *key, size_t cap) {
    char origin[WST_ORIGIN_MAX];
    if (!page_origin(w->cur_top, origin, sizeof origin)) return NULL;
    if (a == WST_SESSION) return wst_scoped(w->live.uid, origin, key, cap) == 0 ? &w->session_store : NULL;
    int n = snprintf(key, cap, "%s", origin);
    return (n > 0 && (size_t)n < cap) ? &w->web_store : NULL;
}

/* Seeds the next load's localStorage and sessionStorage from the window's in-memory stores
 * (trusted host only; cleared otherwise so a reused worker never carries another page's). */
void seed_page_storage(browser_window *w, tab *t, int trusted) {
    for (int a = 0; a < WST_AREAS; ++a) {
        char key[WST_ORIGIN_MAX], *blob = NULL;
        size_t len = 0;
        wst_db **db = trusted ? page_store(w, (wst_area)a, key, sizeof key) : NULL;
        if (db != NULL && *db != NULL) (void)wst_encode(*db, key, &blob, &len);
        tab_set_storage(t, (wst_area)a, blob, len);
        free(blob);
    }
}

/* Takes the page's changed storage (already validated by the tab reader) into the window's stores. */
void collect_page_storage(browser_window *w, const tab_page *page) {
    for (int a = 0; a < WST_AREAS; ++a) {
        char key[WST_ORIGIN_MAX];
        const tab_stored *s = &page->storage[a];
        wst_db **db = s->blob != NULL ? page_store(w, (wst_area)a, key, sizeof key) : NULL;
        if (db == NULL) continue;
        if (*db == NULL) *db = wst_new();
        if (*db != NULL) (void)wst_replace(*db, key, s->blob, s->len);
    }
}

static void live_close(page_live *l) {
    wh_close_all(l->ws_hub);
    fh_free(l->frames);
    l->frames = NULL;
    l->frames_due_ms = 0;
    for (size_t i = 0; i < l->frame_wantn; ++i) free(l->frame_want[i]);
    l->frame_wantn = 0;
    imc_free(l->frame_imgs);
    l->frame_imgs = NULL;
    l->fcap.active = 0;
    l->fkey_uid = 0;
    memset(&l->fhov, 0, sizeof l->fhov);
    for (size_t i = 0; i < l->frame_qn; ++i) free(l->frame_q[i]);
    l->frame_qn = 0;
    iq_clear(&l->inputs);
    iq_item_free(&l->input_now);
    fonts_drop(l->fonts);
    l->fonts = NULL;
    free(l->faces);
    l->faces = NULL;
    l->faces_len = 0;
    il_close(l->imgs);
    l->imgs = NULL;
    l->imgs_pending = 0;
    gui_net_ctx_retire(l->net_ctx);   /* in-flight requests never touch the window again */
    l->net_ctx = NULL;
    msp_stop(l->mse);                 /* sound and decoders end now, whatever the worker is doing */
    msp_unref(l->mse);
    l->mse = NULL;
    l->mse_paint_ms = l->mse_paint_cost_ms = 0;
    tab_dispose(l->tab_worker);       /* its running job, if any, is not waited for */
    l->tab_worker = NULL;
    l->js_tick_due_ms = 0;
}

/* The tab itself goes away: its worker, sockets, frames and console with it. */
void live_release(page_live *l) {
    live_close(l);
    wh_free(l->ws_hub);
    l->ws_hub = NULL;
    fb_buffer_free(&l->console);
}

void close_page_worker(browser_window *w) {
    mp_gone(&w->ports, w->live.uid);   /* the document's ports die with it (spec/msg_port.md) */
    ext_window_gone(w, w->live.uid);   /* and its runtime.connect ports (spec/ext_background.md 3) */
    live_close(&w->live);
}

void drop_repl_worker(browser_window *w) {
    close_page_worker(w);
    fb_buffer_reset(&w->live.console);
    freebug_panes_invalidate(w);
    if (w->freebug != NULL) freebug_redraw(w);
}

/* The viewport width @media and the viewport units see: the WINDOW width, scrollbar
 * gutter included (Media Queries 4 §4.1 "including the size of a rendered scroll bar";
 * CSS Values 4 §6.1.2: scrollbars are assumed not to exist). Firefox at a 1012 px window
 * matches min-width:1012px and never max-width:1000px; subtracting our gutter put jkanime
 * and GitHub on their narrow breakpoint. The paint width is still content_width(). */
int gui_viewport_w(const browser_window *w) {
    return (w->width > 0) ? w->width : 0;
}

/* The height a laid-out document gets: content_geometry's, without the margin only the text viewer
 * keeps (at load time there is no document yet and that margin would be counted). */
int gui_viewport_h(const browser_window *w) {
    double h = (double)w->height - (w->fullscreen ? 0.0 : toolbar_top(w) + UI_TOOLBAR_H) - (w->fip_open ? CHL_FIND_H : 0.0);
    return (h >= 1.0) ? (int)lround(h) : 0;
}

/* Schedules the next JS timer tick from the worker's reported smallest pending
 * delay (tab_page.next_timer_ms; < 0 = nothing pending). The event loop fires it
 * through the poll timeout; a 16 ms floor keeps a 0 ms chain from busy-spinning. */
void schedule_js_tick(browser_window *w, int next_ms) {
    if (next_ms < 0 || w->live.js_ticks_left <= 0) {
        w->live.js_tick_due_ms = 0;
        return;
    }
    int delay = (next_ms < 16) ? 16 : next_ms;
    w->live.js_tick_elapsed = next_ms;
    w->live.js_tick_due_ms = now_ms() + (uint64_t)delay;
}

/* Lets go of a load that was not applied; never waits for its worker. */
void gui_load_free(gui_load *g) {
    if (g == NULL) return;
    tab_page_free(&g->l.page);
    pgl_css_free(&g->l.css);
    gui_net_ctx_retire(g->nctx);
    msp_stop(g->mse);
    msp_unref(g->mse);
    tab_dispose(g->l.t);
    free(g->url);
    free(g);
}

/* Spawns and configures the worker for `html` as the document of `top`. html stays the caller's
 * until the load ran. NULL when no worker could be had. */
static gui_load *gui_load_new(browser_window *w, char *html, size_t len, const char *top, int inline_ok, const char *csp, int rpolicy) {
    gui_load *g = (gui_load *)calloc(1, sizeof *g);
    if (g == NULL) return NULL;
    if (top != NULL && (g->url = strdup(top)) == NULL) { free(g); return NULL; }
    if (tab_open(&g->l.t) != TAB_OK) { free(g->url); free(g); return NULL; }
    tab *t = g->l.t;
    if (tab_set_csp(t, csp) != 0) { tab_close(t); free(g->url); free(g); return NULL; }
    /* Every policy question is asked for THIS document, which is not yet the page on screen. */
    char *shown = w->cur_top, *shown_html = w->cur_html, *shown_csp = w->cur_csp;
    const int shown_rpolicy = w->cur_rpolicy;
    size_t shown_len = w->cur_html_len;
    w->cur_top = g->url;
    w->cur_html = html;
    w->cur_html_len = len;
    w->cur_csp = (char *)(uintptr_t)csp;
    w->cur_rpolicy = (int)rqm_rp_document((rqm_rpolicy)rpolicy, html, len);
    /* Every subresource, immediate or deferred, runs on a context of its own: a reply may land
     * after the first paint and no fetch thread ever reads the window (spec/subreq_async.md). */
    g->nctx = gui_net_ctx_new(w);
    if (g->nctx != NULL) tab_set_async_fetcher(t, gui_async_fetch, g->nctx, gui_net_ctx_free);
    /* An operation that left the document untouched sends no view (spec/tab.md). */
    tab_set_lazy_ticks(t, 1);
    /* A script-opened window keeps window.opener across its navigations (spec/popup_link.md 3). */
    tab_set_has_opener(t, pl_opener_of(&w->popups, w->live.uid, NULL, NULL));
    /* Page-JS network is granted only for a host in allow.conf AND js.conf; stylesheets follow the
     * author-styles opt-in or the trusted-host doctrine (webcaps). */
    g->wc = page_wc(w);
    tab_set_net_allowed(t, g->wc.net);
    tab_set_inline_handlers(t, inline_ok);
    tab_set_referrer_policy(t, rpolicy);
    tab_set_identity(t, w->prefs.identity);
    tab_set_css_allowed(t, g->wc.css);
    gui_seed_extensions(w, t, w->cur_top, 0);
    tab_set_cookie_jar(t, g->wc.cookies ? sf_document_cookie : NULL, NULL);
    seed_page_storage(w, t, g->wc.cookies);
    tab_set_text(t, cvt_layout);
    tab_set_media_decoder(t, mf_decode_media, mpc_decode_media);   /* drawImage(video) (spec/media_frames.md) */
    g->mse = mse_for_tab(t);
    tab_set_live_frames(t, 1);                   /* frame_host runs them */
    (void)tab_set_webgl(t, 1, "/proc/self/exe");  /* served only on allow∩js loads (spec/webgl.md) */
    tab_set_viewport(t, gui_viewport_w(w), gui_viewport_h(w));
    g->l.keep_css = page_trusted(w) || url_is_extension(w->cur_top);             /* for the @font-face pass */
    w->cur_top = shown;
    w->cur_html = shown_html;
    w->cur_html_len = shown_len;
    w->cur_csp = shown_csp;
    w->cur_rpolicy = shown_rpolicy;

    g->l.html = html;
    g->l.html_len = len;
    g->l.url = g->url;
    g->l.run_js = g->wc.js;
    g->l.reader = w->reader;
    /* The dark theme makes the author's prefers-color-scheme rules apply; reader forces a clean view. */
    g->l.dark = (!w->reader && w->theme_mode == UI_THEME_DARK);
    g->l.css_grant = g->wc.css;
    g->l.js_grant = g->wc.net;
    g->l.fetch = gui_async_fetch;
    g->l.fetch_ctx = g->nctx;
    return g;
}

/* Runs a stage on its own thread and posts the job back through the fetch pipe. */
static void *stage_thread(void *arg) {
    fetch_job *j = (fetch_job *)arg;
    if (j->load != NULL) pgl_run(&j->load->l);
    if (j->panel) {              /* its package is local: the first paint already has its fonts */
        j->fonts = pgl_fonts_new(&j->load->l.css, j->html, j->html_len, j->url, gui_async_fetch, j->font_ctx,
                                 gui_net_ctx_free);
        j->font_ctx = NULL;
    }
    if (j->fonts != NULL) pgl_fonts_run(j->fonts);
    if (write(j->write_fd, &j, sizeof j) != (ssize_t)sizeof j) fetch_job_free(j);   /* shutdown */
    return NULL;
}

static int stage_launch(browser_window *w, fetch_job *j) {
    pthread_t th;
    j->write_fd = w->fetch_pipe[1];
    if (j->write_fd < 0 || j->nav == NULL || pthread_create(&th, NULL, stage_thread, j) != 0) return 0;
    pthread_detach(th);
    return 1;
}

int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh) {
    fetch_job *j = (fetch_job *)calloc(1, sizeof *j);
    if (j == NULL) { free(html); return -1; }
    j->panel = 1;
    j->nav = nt_ref(nav);
    j->html = html;
    j->html_len = len;
    j->url = strdup(url);
    if (j->url != NULL) j->load = gui_load_new(w, j->html, len, j->url, j->inline_ok, j->csp, j->rpolicy);
    if (j->load != NULL && j->load->nctx != NULL) {
        tab *t = j->load->l.t;
        j->load->nctx->uid = 0;              /* a window, never a tab */
        tab_set_has_opener(t, 0);
        gui_seed_extensions(w, t, url, 1);
        tab_set_viewport(t, vw, vh);
        char *shown = w->cur_top;
        w->cur_top = j->url;
        j->font_ctx = gui_net_ctx_new(w);
        w->cur_top = shown;
        if (j->font_ctx != NULL && stage_launch(w, j)) return 0;
    }
    fetch_job_free(j);
    return -1;
}

/* The page whose faces the text shaper holds: the registry is one per process, the pages are many. */
static const pgl_fonts *g_fonts_in;

void fonts_drop(pgl_fonts *f) {
    if (f != NULL && f == g_fonts_in) {
        tsh_webfont_clear();
        g_fonts_in = NULL;
    }
    pgl_fonts_free(f);
}

/* Before a frame: the shaper holds the faces of the page on screen. Never opens the network. */
void fonts_sync(browser_window *w) {
    if (g_fonts_in == w->live.fonts) return;
    tsh_webfont_clear();
    (void)pgl_fonts_apply(w->live.fonts);
    g_fonts_in = w->live.fonts;
}

/* Sends f to its download thread; it comes back through deliver_fetch_result. 0 = it could not. */
static int fonts_launch(browser_window *w, pgl_fonts *f) {
    fetch_job *j = (w->nav != NULL) ? (fetch_job *)calloc(1, sizeof *j) : NULL;
    if (j == NULL) return 0;
    j->nav = nt_ref(w->nav);
    j->fonts = f;
    w->fonts_pending = 1;
    if (stage_launch(w, j)) return 1;
    w->fonts_pending = 0;
    j->fonts = NULL;
    fetch_job_free(j);
    return 0;
}

/* Faces a script brought in (a <style> it wrote, an adopted sheet, a FontFace): downloaded once the
 * pass before them is back, on top of what it got (spec/webfont.md). */
void fonts_grow(browser_window *w) {
    if (w->fonts_pending || w->live.faces == NULL || w->nav == NULL) return;
    pgl_fonts *f = pgl_fonts_more(w->live.fonts, w->live.faces, w->live.faces_len, w->cur_top,
                                  gui_async_fetch, gui_net_ctx_new(w), gui_net_ctx_free);
    free(w->live.faces);
    w->live.faces = NULL;
    w->live.faces_len = 0;
    if (f != NULL && !fonts_launch(w, f)) pgl_fonts_free(f);
}

void fonts_from_page(browser_window *w, const tab_page *page) {
    if (!page_trusted(w)) return;
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        if (op->kind != TAB_WS_FACES || op->len == 0 || op->len > UI_FACES_MAX - w->live.faces_len) continue;
        char *g = (char *)realloc(w->live.faces, w->live.faces_len + op->len);
        if (g == NULL) return;
        memcpy(g + w->live.faces_len, op->data, op->len);
        w->live.faces = g;
        w->live.faces_len += op->len;
    }
    fonts_grow(w);
}

/* Downloads the page's web fonts behind the first paint (font-display: swap, spec/page_load.md).
 * A page with no navigation (a local file) has data: faces only, and runs here. */
static void start_fonts(browser_window *w, gui_load *g) {
    if ((!page_trusted(w) && !url_is_extension(w->cur_top)) || w->live.fonts != NULL) {   /* a re-render keeps the ones it has */
        pgl_css_free(&g->l.css);
        return;
    }
    pgl_fonts *f = pgl_fonts_new(&g->l.css, w->cur_html, w->cur_html_len, w->cur_top,
                                 gui_async_fetch, gui_net_ctx_new(w), gui_net_ctx_free);
    if (f == NULL) return;
    if (fonts_launch(w, f)) return;
    pgl_fonts_run(f);
    w->live.fonts = f;
}

/* The document on screen ends here: its controls, images and JS realm. Web fonts stay when the next
 * document is the same URL (a re-render). */
void page_leave(browser_window *w) {
    clear_doc(w);
    pgl_fonts *fonts = w->live.fonts;
    const char *fu = pgl_fonts_url(fonts);
    if (fu != NULL && w->cur_top != NULL && strcmp(fu, w->cur_top) == 0) w->live.fonts = NULL;
    else fonts = NULL;
    close_page_worker(w);
    ++w->live.doc_gen;
    w->live.fonts = fonts;
}

/* Asks for the page's images; they land as they arrive, backgrounds near the viewport. */
void show_images(browser_window *w) {
    load_images(w, w->live.tab_worker, gui_image_fetch, w, 1);
    load_bg_images(w, w->live.tab_worker, gui_image_fetch, w, 1);
}

/* Puts a finished load on screen: it becomes the window's document. Consumes g. allow_js_nav: a
 * fresh load may honor a JS-requested navigation; a re-render from cache may not. keep: this page's
 * first paint is on screen (spec/page_load.md) -- its scroll, controls and images carry over. */
void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep) {
    w->live.js_tick_due_ms = 0;   /* a new render cancels any pending JS tick */
    if (keep && g->l.status != TAB_OK) {
        browser_set_status(&w->bs, "This page's scripts stopped responding; it is shown without them.", now_ms());
        gui_load_free(g);
        return;
    }
    if (!keep) page_leave(w);
    w->caps.js = g->wc.js;        /* drives <noscript> handling and the event dispatch */
    if (g->l.status != TAB_OK) {
        browser_set_page(&w->bs, NULL, "Failed to render page in sandbox.", 1);
        gui_load_free(g);
        return;
    }
    /* What its worker read in the document joined what its headers said (spec/csp.md). */
    const char *csp = tab_csp(g->l.t);
    char *own = (csp != NULL) ? strdup(csp) : NULL;
    if (csp != NULL && own == NULL) {
        browser_set_page(&w->bs, NULL, "Out of memory.", 1);
        gui_load_free(g);
        return;
    }
    free(w->cur_csp);
    w->cur_csp = own;
    wc_caps wc = g->wc;
    tab_page page = g->l.page;
    memset(&g->l.page, 0, sizeof g->l.page);
    collect_page_storage(w, &page);   /* before anything below leaves for another page: a login writes, then redirects */
    start_fonts(w, g);

    /* JS-requested navigation (location.href=/assign/replace). page.nav_url is already
     * resolved AND policy-gated by the trusted parent; we never render the transient
     * page, we navigate (re-applying ALL network policy via do_load). Capped so a
     * redirect loop cannot pin the browser; a settled page resets the chain. */
    if (allow_js_nav) {   /* a load script's scrollTo: applied once the document is on screen */
        free(w->load_scroll_h);
        w->load_scroll = page.scroll;
        w->load_scroll_h = page.scroll_handles;
        page.scroll_handles = NULL;
        page.scroll = (srq_req){ .kind = SRQ_NONE };
    }
    const dom_node_id load_focus = page.focus_node;
    const char *load_frag = allow_js_nav ? js_same_doc_fragment(w, &page) : NULL;
    if (load_frag != NULL) {   /* spec/anchor.md 3b: never a reload of this document */
        snprintf(w->load_js_frag, sizeof w->load_js_frag, "%s", load_frag);
        w->load_js_frag_set = 1;
        w->js_nav_depth = 0;
    } else if (allow_js_nav && page.nav_url != NULL && page.nav_url[0] != '\0') {
        if (w->js_nav_depth < JS_NAV_MAX) {
            char target[LN_MAX_TARGET];
            snprintf(target, sizeof target, "%s", page.nav_url);
            const int quiet = page.nav_quiet;
            w->js_nav_depth++;
            tab_page_free(&page);
            gui_load_free(g);
            w->nav_rpolicy = quiet ? RQM_RP_NO_REFERRER : RQM_RP_UNSET;
            if (gui_navigate(w, target) == BROWSER_OK) do_load_as(w, target, NAV_SCRIPT);
            w->nav_rpolicy = RQM_RP_UNSET;
            return;
        }
        browser_set_status(&w->bs, "Stopped a JavaScript redirect loop.", now_ms());
    } else {
        w->js_nav_depth = 0; /* a page that did not auto-navigate ends the chain */
    }

    /* history.pushState/replaceState run by the load scripts (spec/js_dom.md 7e) --
     * only on a real navigation: a re-render from cache re-runs the same scripts and
     * would push the same entries again. A back/forward delta at load is ignored. */
    if (allow_js_nav) apply_history_ops(w, &page);

    browser_set_page(&w->bs, page.title, page.text, 0);

    /* Author presentation follows the page's grants (webcaps), never w->caps: the user's
     * persistent toggles are not disturbed. The top-level URL is the https origin (per-image
     * policy) or NULL for a page without one, which fails image loads closed. On failure doc
     * stays NULL and the plain-text painter still shows the extracted text. */
    rd_doc *doc = NULL;
    rd_doc *shown = w->doc;           /* NULL unless keep */
    set_doc(w, NULL);
    if (rd_build(page.view, wc_render_caps(wc), w->cur_top, &doc) == RD_OK) {
        set_doc(w, doc);
    }
    w->page_load_mono_ms = now_ms();
    if (keep) {
        w->hover_href = NULL;         /* aliased the document it was found in */
        w->hover_cursor = CSS_CUR_UNSET;
        refresh_inputs(w, shown);
        if (shown != NULL) rd_free(shown);
    } else {
        rebuild_inputs(w);            /* live editable state for this page's controls */
        w->live.focus_seen = 0;
    }
    if (allow_js_nav) focus_follow_page(w, load_focus);
    video_stop(w);     /* playback is user-initiated (a click on the placeholder), never auto-played */

    /* Move the page's captured console transcript into the window for Freebug, then
     * keep the worker ALIVE (tab_worker): its handlers, timers and the console REPL run in it. */
    fb_buffer_free(&w->live.console);
    w->live.console = page.console;
    fb_buffer_init(&page.console); /* ownership moved; tab_page_free frees an empty buffer */

    /* Real async timers: a fresh load resets the per-page tick budget and schedules
     * the first OP_TICK from the worker's reported smallest pending delay. */
    w->live.js_ticks_left = wc_tick_quota(&wc);   /* trusted: as long as the page lives */
    schedule_js_tick(w, page.next_timer_ms);

    tab_set_layout(g->l.t, NULL, NULL);   /* the load it measured for is over */
    w->live.tab_worker = g->l.t;
    w->live.net_ctx = g->nctx;
    w->live.mse = g->mse;
    g->mse = NULL;
    g->l.t = NULL;
    g->nctx = NULL;
    if (keep) refresh_canvas_slots(w);   /* what the first paint loaded stays; new images join it */
    else show_images(w);
    for (size_t i = 0; i < page.ndropped; ++i)   /* window.open at load: a blocked popup */
        win_enqueue(w, WIN_ACT_EVENT, w->live.uid, TAB_WSE_WIN_CLOSED, page.open_dropped[i], NULL, 0);
    ws_apply_ops(w, &page);   /* sockets the load scripts opened (needs the live worker) */
    tab_page_free(&page);
    gui_load_free(g);
    freebug_panes_invalidate(w);               /* the HTML/CSS/Script/Net panels describe the old page */
    if (w->freebug != NULL) freebug_redraw(w); /* refresh the console pane if open */
}

/* Renders the cached source here and now. For a page without network (about:, a local file): it
 * lands before the call returns. */
void render_current_ex(browser_window *w, int allow_js_nav) {
    if (w->cur_html == NULL) { clear_doc(w); return; }
    gui_load *g = gui_load_new(w, w->cur_html, w->cur_html_len, w->cur_top, w->cur_inline, w->cur_csp, w->cur_rpolicy);
    if (g == NULL) {
        clear_doc(w);
        browser_set_page(&w->bs, NULL, "Failed to spawn sandboxed tab.", 1);
        return;
    }
    debug_arm(w, g->l.t);
    measure_local here = { w, g };
    tab_set_layout(g->l.t, measure_here, &here);
    pgl_run(&g->l);
    render_apply(w, g, allow_js_nav, 0);
}

/* tab_preview_fn, on the loading thread: posts the first paint as its own job of the navigation. */
static void post_preview(void *ctx, char *title, pv_view *view) {
    const fetch_job *lj = (const fetch_job *)ctx;
    fetch_job *j = (fetch_job *)calloc(1, sizeof *j);
    if (j == NULL) { free(title); pv_free(view); return; }
    j->preview = view;
    j->preview_title = title;
    j->nav = nt_ref(lj->nav);
    j->url = strdup(lj->url);
    j->html = (lj->html_len != (size_t)-1) ? (char *)malloc(lj->html_len + 1) : NULL;
    if (j->html != NULL) {
        memcpy(j->html, lj->html, lj->html_len);
        j->html[lj->html_len] = '\0';
        j->html_len = lj->html_len;
    }
    j->downgraded = lj->downgraded;
    j->redirected = lj->redirected;
    j->is_post = lj->is_post;
    /* The document's own terms come with its first paint: its images are asked for now. */
    const char *csp = tab_csp(lj->load->l.t);
    j->csp = (csp != NULL) ? strdup(csp) : NULL;
    j->rpolicy = lj->rpolicy;
    j->inline_ok = lj->inline_ok;
    j->coop = lj->coop;
    j->coop_via = lj->coop_via;
    memcpy(j->tls, lj->tls, sizeof j->tls);
    memcpy(j->group, lj->group, sizeof j->group);
    if (j->url == NULL || j->html == NULL || j->nav == NULL || (csp != NULL && j->csp == NULL)
        || write(lj->write_fd, &j, sizeof j) != (ssize_t)sizeof j) fetch_job_free(j);
}

/* Empties the localStorage, and this tab's sessionStorage, of the origins the answers named, before the document is given its copy. */
static void storage_forget(browser_window *w, fetch_job *j) {
    static const char EMPTY[4] = { 0 };          /* a snapshot of no pairs */
    for (char *o = j->forget; o != NULL && *o != '\0'; ) {
        char *end = strchr(o, '\n');
        if (end == NULL) break;
        *end = '\0';
        char key[WST_ORIGIN_MAX];
        if (w->web_store != NULL) (void)wst_replace(w->web_store, o, EMPTY, sizeof EMPTY);
        if (w->session_store != NULL && wst_scoped(w->live.uid, o, key, sizeof key) == 0)
            (void)wst_replace(w->session_store, key, EMPTY, sizeof EMPTY);
        o = end + 1;
    }
    free(j->forget);
    j->forget = NULL;
}

/* Starts rendering a document on its own thread: j carries the source and the navigation it serves,
 * and is consumed (its shell stays the caller's). 0 = not started, j untouched. */
int load_launch(browser_window *w, fetch_job *j) {
    if (j->html == NULL || j->nav == NULL) return 0;
    storage_forget(w, j);
    fetch_job *lj = (fetch_job *)calloc(1, sizeof *lj);
    gui_load *g = (lj != NULL) ? gui_load_new(w, j->html, j->html_len, j->url, j->inline_ok, j->csp, j->rpolicy) : NULL;
    if (g == NULL) { free(lj); return 0; }
    if (!coop_keeps(w, &j->coop_via, j->coop, j->url)) tab_set_has_opener(g->l.t, 0);
    *lj = *j;
    lj->load = g;
    debug_arm(w, g->l.t);
    g->l.cancelled = fetch_job_cancelled;
    g->l.cancel_ctx = lj;
    nt_set_progress(lj->nav, LDS_RENDER, 0, 0);
    tab_set_layout(g->l.t, measure_page, lj);
    if (!lj->rerender) {              /* a re-render has the page on screen already */
        g->l.preview = post_preview;
        g->l.preview_ctx = lj;
    }
    if (!stage_launch(w, lj)) {
        gui_load_free(g);
        free(lj);
        return 0;
    }
    memset(j, 0, sizeof *j);
    w->loading = 1;
    return 1;
}

/* Re-renders the page on screen from its cached source (a toggle changed what it may show). A
 * network page re-runs off this thread and swaps in when ready, keeping its scroll. */
void render_current(browser_window *w) {
    if (w->cur_html != NULL && w->cur_top != NULL && !w->loading && !url_is_file(w->cur_top)
        && w->cur_html_len != (size_t)-1) {
        fetch_job j;
        memset(&j, 0, sizeof j);
        j.rerender = 1;
        j.inline_ok = w->cur_inline;
        j.rpolicy = w->cur_rpolicy;
        j.csp = (w->cur_csp != NULL) ? strdup(w->cur_csp) : NULL;
        j.html = (char *)malloc(w->cur_html_len + 1);
        j.url = strdup(w->cur_top);
        nt_token *was = w->nav;
        w->nav = nt_new();
        j.nav = nt_ref(w->nav);
        if (j.html != NULL && j.url != NULL && (w->cur_csp == NULL || j.csp != NULL)) {
            memcpy(j.html, w->cur_html, w->cur_html_len);
            j.html[w->cur_html_len] = '\0';
            j.html_len = w->cur_html_len;
            if (load_launch(w, &j)) {
                nt_cancel(was);
                nt_unref(&was);
                return;
            }
        }
        free(j.html);
        free(j.url);
        free(j.csp);
        nt_unref(&j.nav);
        nt_unref(&w->nav);
        w->nav = was;
    }
    render_current_ex(w, 0);
}

/* Marks a request in flight and paints a frame so the spinner appears at once. The
 * fetch now runs on a worker thread, so the event loop keeps animating the spinner
 * and stays responsive until deliver_fetch_result lands the page. */
void show_busy(browser_window *w) {
    w->loading = 1;
    redraw(w);
    if (w->display != NULL) wl_display_flush(w->display);
}

/* Replaces the page with the standard "Failed to load" diagnostic for status ss on
 * url. allowlisted tailors the hint (already retried vs. how to override). Shared by
 * the GET and POST async-result handlers so the message stays in one place. */
void show_fetch_error(browser_window *w, const char *url, sf_status ss,
                             int allowlisted) {
    char host[256];
    const char *reason = "";
    switch (ss) {
        case SF_ERR_TLS_VERSION:  reason = "TLS version below 1.3"; break;
        case SF_ERR_KEM_NOT_PQ:   reason = "key exchange is not PQ-hybrid"; break;
        case SF_ERR_WEAK_ALGO:    reason = "weak certificate/key algorithm"; break;
        case SF_ERR_CERT_INVALID: reason = "the site's certificate is not valid"; break;
        case SF_ERR_HANDSHAKE:    reason = "the site and Freedom have no secure connection both accept"; break;
        case SF_ERR_CERT_REVOKED: reason = "the site's certificate was revoked by its authority"; break;
        case SF_ERR_CERT_UNPROVEN: reason = "the site's certificate requires a proof of validity that did not come"; break;
        case SF_ERR_CERT_HIDDEN: reason = "the site's certificate is missing from the public logs"; break;
        case SF_ERR_CERT_NOT_PQ:  reason = "strict PQ signature missing"; break;
        case SF_ERR_NETWORK:      reason = "network error"; break;
        case SF_ERR_UNREACHABLE:  reason = "host unreachable"; break;
        case SF_ERR_TOO_MANY_REDIRECTS: reason = "too many redirects"; break;
        case SF_ERR_PRIVATE_NET:  reason = "a page tried to reach a private network address"; break;
        default:                  reason = "fetch error"; break;
    }
    char bypass[768];
    bypass[0] = '\0';
    if (ss == SF_ERR_CERT_INVALID) {
        snprintf(bypass, sizeof bypass,
            "\n\nIt has expired, belongs to another site, or no authority Freedom knows\n"
            "signed it. Someone between you and the site looks the same, so trusting\n"
            "the site does not change this. Check this computer's date, or try again on\n"
            "another network. For a server of your own: freedom --insecure <url>.");
    } else if (ss == SF_ERR_CERT_REVOKED) {
        snprintf(bypass, sizeof bypass,
            "\n\nWhoever holds this certificate's key may not be the site: the authority\n"
            "withdrew it. No setting overrides this. Try again later, or tell the\n"
            "site's owner.");
    } else if (ss == SF_ERR_CERT_UNPROVEN) {
        snprintf(bypass, sizeof bypass,
            "\n\nThis certificate says it must come with a fresh proof that it was not\n"
            "withdrawn, and the server sent none. No setting overrides this. Try again\n"
            "later, or tell the site's owner.");
    } else if (ss == SF_ERR_CERT_HIDDEN) {
        snprintf(bypass, sizeof bypass,
            "\n\nAn authority signed this certificate, but not enough public logs have\n"
            "recorded it. That is how a certificate issued by mistake or in secret to\n"
            "impersonate a site looks. No setting overrides this.");
    } else if (allowlisted) {
        if (host_from_url(url, host, sizeof host))
            snprintf(bypass, sizeof bypass,
                "\n\n'%s' is on your allowlist, so Freedom already retried it accepting\n"
                "TLS 1.2 and weak-but-valid crypto. This failure is real: the network\n"
                "failed, or the site only offers encryption that is broken.", host);
    } else if (ss == SF_ERR_TLS_VERSION || ss == SF_ERR_WEAK_ALGO
               || ss == SF_ERR_HANDSHAKE || ss == SF_ERR_CERT_NOT_PQ
               || ss == SF_ERR_KEM_NOT_PQ) {
        if (host_from_url(url, host, sizeof host))
            snprintf(bypass, sizeof bypass,
                "\n\nThis site is below Freedom's security standard. To navigate it\n"
                "anyway, add '%s' to allow.conf -- your sovereign per-host override:\n"
                "TLS 1.2, a classical key exchange, and weak-but-valid certificates\n"
                "are then accepted for this host (with a warning). The chain is still\n"
                "authenticated, so you reach the real site, not an impostor.\n"
                "Ctrl+Shift+E relaxes only a weak certificate for this session.", host);
    }
    char msg[1536];
    snprintf(msg, sizeof msg,
             "Failed to load '%s'.\nStatus %d: %s.\n\n"
             "Freedom rejects TLS < 1.3, a site (leaf) certificate with RSA\n"
             "< 3072, any SHA-1 signature in the chain, and certificates that\n"
             "fail strict validation. A host that cannot do a post-quantum key\n"
             "exchange is loaded over classical TLS 1.3 with a warning, not\n"
             "blocked.\n%s",
             url, (int)ss, reason, bypass);
    clear_doc(w);
    set_cache(w, NULL, 0, NULL);
    browser_set_page(&w->bs, NULL, msg, 1);
}

/* Commits w->identity: refreshes the cached Accept-Language, mirrors the serialized text into
 * the persisted prefs (default => "") and the User-Agent editor, and hands it to the live
 * worker. Every other reader (wire headers, navigator, geolocation) derives from this one
 * struct, so they cannot disagree. */
void identity_commit(browser_window *w) {
    (void)idn_accept_language(&w->identity, w->accept_lang, sizeof w->accept_lang);
    if (idn_is_default(&w->identity)) {
        w->prefs.identity[0] = '\0';
    } else if (idn_serialize(&w->identity, w->prefs.identity, sizeof w->prefs.identity) == 0) {
        w->prefs.identity[0] = '\0';           /* does not fit: no override rather than a cut one */
    }
    if (w->live.tab_worker != NULL) tab_set_identity(w->live.tab_worker, w->prefs.identity);
    profile_sync(w);
}

/* Loads the persisted identity into the window (startup). An unreadable line is the default. */
void identity_load(browser_window *w) {
    idn_parse(&w->identity, w->prefs.identity);
    (void)idn_accept_language(&w->identity, w->accept_lang, sizeof w->accept_lang);
}
