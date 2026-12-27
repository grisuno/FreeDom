/*
 * bui_events — fetch completion and page events: rendering a finished load, downloads,
 * form submission, the site panel, the app menu and chrome state.
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#define LOAD_BAR_H          3.0
#define LOAD_SHIMMER_W    160.0
#define LOAD_SHIMMER_MS  1300u
#define LOAD_TEXT_AFTER_MS 150u   /* a load that is over at once says nothing */


/* Renders a completed fetch on the main thread. A result whose generation no longer
 * matches w->net_gen is silently dropped: the user navigated again or switched tabs,
 * so the active tab is no longer this job's target (fail safe -- never paint a stale
 * or wrong-tab page). On success the page is rendered in place; a POST redirect is
 * followed as a fresh async GET (re-applying the full policy, Zero Trust). */
/* Builds ~/Downloads/freedom into out and creates both levels (best effort; an
 * existing directory is fine). Returns 1 on success. Falls back to $HOME or "."
 * for the base, matching export_pdf's directory choice. */
static int ensure_download_dir(char *out, size_t outsz) {
    const char *home = getenv("HOME");
    if (home == NULL || home[0] == '\0') home = ".";
    char base[PATH_MAX];
    if ((size_t)snprintf(base, sizeof base, "%s/Downloads", home) >= sizeof base) return 0;
    if ((size_t)snprintf(out, outsz, "%s/freedom", base) >= outsz) return 0;
    mkdir(base, 0700);   /* ignore EEXIST */
    mkdir(out, 0700);
    struct stat st;
    return (stat(out, &st) == 0 && S_ISDIR(st.st_mode));
}

/* Writes len bytes to path with 0600 perms via a temp file + atomic rename (the
 * disk_store convention): a crash mid-write never leaves a half file at path, and
 * a download is never world-readable. Returns 1 on success. */
static int write_file_atomic(const char *path, const void *bytes, size_t len) {
    char tmp[PATH_MAX];
    if ((size_t)snprintf(tmp, sizeof tmp, "%s.part", path) >= sizeof tmp) return 0;
    int fd = open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (fd < 0) return 0;
    const uint8_t *p = (const uint8_t *)bytes;
    size_t off = 0;
    int ok = 1;
    while (off < len) {
        ssize_t wr = write(fd, p + off, len - off);
        if (wr < 0) { if (errno == EINTR) continue; ok = 0; break; }
        off += (size_t)wr;
    }
    if (close(fd) != 0) ok = 0;
    if (ok && rename(tmp, path) == 0) return 1;
    unlink(tmp);
    return 0;
}

/* Saves a fetched resource to ~/Downloads/freedom instead of rendering it. The
 * filename is derived fail-closed from the hostile Content-Disposition / URL
 * (download module); the body is size-capped. The current page stays on screen. */
void save_download(browser_window *w, const char *url, const char *bytes,
                          size_t len, const char *ctype, const char *disp) {
    if (dl_check_size(len) != DL_OK) {
        browser_set_status(&w->bs, "Download refused: exceeds the size cap.", now_ms());
        redraw(w);
        return;
    }
    char dir[PATH_MAX];
    if (!ensure_download_dir(dir, sizeof dir)) {
        browser_set_status(&w->bs, "Could not create the downloads directory.", now_ms());
        redraw(w);
        return;
    }
    char name[DL_NAME_MAX + 8];
    char path[PATH_MAX];
    if (dl_pick_name(url, disp, ctype, name, sizeof name) != DL_OK ||
        dl_build_path(dir, name, path, sizeof path) != DL_OK) {
        browser_set_status(&w->bs, "Could not build a safe download path.", now_ms());
        redraw(w);
        return;
    }
    char msg[PATH_MAX + 64];
    if (write_file_atomic(path, bytes != NULL ? bytes : "", len)) {
        snprintf(msg, sizeof msg, "Downloaded (%zu bytes): %s", len, path);
    } else {
        snprintf(msg, sizeof msg, "Could not write the download: %s", path);
    }
    browser_set_status(&w->bs, msg, now_ms());
    redraw(w);
}

typedef struct png_buf { char *b; size_t n, cap; } png_buf;

static cairo_status_t png_grow(void *closure, const unsigned char *data, unsigned len) {
    png_buf *p = (png_buf *)closure;
    if (len > FC_IMAGE_PNG_MAX - p->n) return CAIRO_STATUS_WRITE_ERROR;
    if (p->n + len > p->cap) {
        size_t cap = p->cap != 0 ? p->cap : 64u * 1024u;
        while (cap < p->n + len) cap *= 2;
        char *b = (char *)realloc(p->b, cap);
        if (b == NULL) return CAIRO_STATUS_NO_MEMORY;
        p->b = b;
        p->cap = cap;
    }
    memcpy(p->b + p->n, data, len);
    p->n += len;
    return CAIRO_STATUS_SUCCESS;
}

/* The picture as the page shows it: decoded in the worker and written again here, so what the file
 * carried besides its pixels (EXIF, a camera's position) does not travel. 0 on failure. */
int png_encode(cairo_surface_t *s, char **out, size_t *len) {
    png_buf p = { NULL, 0, 0 };
    if (s == NULL || cairo_surface_write_to_png_stream(s, png_grow, &p) != CAIRO_STATUS_SUCCESS) {
        free(p.b);
        return 0;
    }
    *out = p.b;
    *len = p.n;
    return 1;
}

/* Saves a picture that has no address to ask again: a data: URL, a local file, a canvas. */
void image_save_png(browser_window *w, cairo_surface_t *s) {
    char *png = NULL;
    size_t n = 0;
    if (png_encode(s, &png, &n)) save_download(w, "image.png", png, n, "image/png", NULL);
    else { browser_set_status(&w->bs, "Could not save the image.", now_ms()); redraw(w); }
    free(png);
}

/* Ctrl+S: save the current page's cached source to ~/Downloads/freedom. No network
 * round-trip -- the bytes already in the page cache are written. */
void save_current_page(browser_window *w) {
    if (w->cur_html == NULL) {
        browser_set_status(&w->bs, "Nothing to save.", now_ms());
        redraw(w);
        return;
    }
    const char *url = (w->cur_top != NULL) ? w->cur_top : browser_current_url(&w->bs);
    char type[64];
    size_t n = 0;
    char *file = dl_original(w->cur_html, w->cur_html_len, type, sizeof type, &n);   /* a shown image or text */
    if (file != NULL) save_download(w, url, file, n, type, NULL);
    else save_download(w, url, w->cur_html, w->cur_html_len, "text/html", NULL);
    free(file);
}

/* The document of j becomes the window's: its entry, source, origin and connection. */
static void adopt_document(browser_window *w, fetch_job *j) {
    browser_commit_pending(&w->bs);   /* the document landed: its entry is real now */
    clear_doc(w);
    w->scroll = 0.0; w->focused_input = -1;

    char *html = j->html;
    size_t len = j->html_len;
    j->html = NULL; /* ownership moves into the page cache */
    if (html == NULL) { html = strdup(""); len = 0; }

    /* Image policy resolves srcs against this origin (the requested URL, as before). */
    set_cache(w, html, len, j->url);
    coop_adopt(w, &j->coop_via, j->coop, j->url);
    w->cur_rpolicy = (int)rqm_rp_document((rqm_rpolicy)j->rpolicy, html, len);
    w->cur_inline = j->inline_ok;
    w->cur_csp = j->csp;             /* set_cache dropped the previous one */
    j->csp = NULL;
    w->conn_known = 1;               /* this document is exactly what this fetch delivered */
    w->conn_downgrade = j->downgraded;
    memcpy(w->conn_tls, j->tls, sizeof w->conn_tls);
    memcpy(w->conn_group, j->group, sizeof w->conn_group);
    if (j->redirected) (void)browser_replace_state(&w->bs, j->url);   /* same entry, its real address */
    if (j->is_post) browser_set_url_bar(&w->bs, j->url); /* reflect action URL; no history push */
}

/* The first paint of a navigation whose scripts are still running (spec/page_load.md). */
static void show_preview(browser_window *w, fetch_job *j) {
    adopt_document(w, j);
    page_leave(w);
    w->previewed_nav = nt_id(j->nav);
    w->caps.js = page_wc(w).js;
    browser_set_page(&w->bs, j->preview_title, "", 0);
    rd_doc *doc = NULL;
    if (rd_build(j->preview, wc_render_caps(page_wc(w)), w->cur_top, &doc) == RD_OK) set_doc(w, doc);
    w->page_load_mono_ms = now_ms();
    rebuild_inputs(w);
    show_images(w);
    redraw(w);
}

void preview_drop(browser_window *w) {
    fetch_job_free(w->preview);
    w->preview = NULL;
}

/* Shows a held first paint once the page had its chance to complete. Returns the ms left, or -1. */
int preview_step(browser_window *w, uint64_t now) {
    if (w->preview == NULL) return -1;
    if (w->preview->nav != w->nav || nt_cancelled(w->nav)) { preview_drop(w); return -1; }
    if (now < w->preview_due_ms) return (int)(w->preview_due_ms - now);
    fetch_job *j = w->preview;
    w->preview = NULL;
    show_preview(w, j);
    fetch_job_free(j);
    return -1;
}

/* The document of a navigation replaces the page on screen. g = its finished load, or NULL to render
 * here (no thread or worker could be had). */
static void show_loaded(browser_window *w, fetch_job *j, gui_load *g) {
    preview_drop(w);
    int keep = (g != NULL && w->previewed_nav != 0 && w->previewed_nav == nt_id(j->nav));
    w->previewed_nav = 0;
    if (!keep) adopt_document(w, j);
    if (g != NULL) render_apply(w, g, 1, keep);
    else render_current_ex(w, 1);
    if (!keep || w->scroll == 0.0) scroll_to_url_fragment(w);   /* the user may be reading already */

    if (j->downgraded == DOWNGRADE_ALLOWLISTED) {
        browser_set_status(&w->bs,
            "Warning: allowlisted host loaded below Freedom's standard "
            "(possibly TLS 1.2 / weak crypto).", now_ms());
    } else if (j->downgraded == DOWNGRADE_CLASSICAL_KE) {
        browser_set_status(&w->bs,
            "Warning: connection is not post-quantum (classical TLS 1.3).", now_ms());
    }
    redraw(w);
}

/* What started the navigation j fetched. A redirection keeps it: an address the user typed names no
 * page as its referrer wherever it ends (Fetch, HTTP-redirect fetch). */
static nav_cause job_cause(const fetch_job *j) {
    if (j->nav_from == NULL) return NAV_TYPED;
    return j->nav_scripted ? NAV_SCRIPT : NAV_LINK;
}

/* The navigation of j goes on to url: asked by the same document, under the same Referrer Policy. */
static void nav_again(browser_window *w, const fetch_job *j, const char *url) {
    nav_by(w, j->nav_from, j->share_referrer);
    w->nav_rpolicy = j->referrer_policy;
    do_load_as(w, url, job_cause(j));
    w->nav_rpolicy = RQM_RP_UNSET;
    nav_by(w, NULL, 0);
}

/* An extension's webRequest cancelled the document or sends the tab elsewhere: to an https address,
 * judged as any navigation the user did not make, or to a page of its own package. */
static void ext_navigation_stopped(browser_window *w, fetch_job *j) {
    char id[160], path[300];
    size_t ext = (size_t)-1;
    if (j->ext_to != NULL && w->ext_hops < WR_MAX_REDIRECTS) {
        int own = wx_ext_url(j->ext_to, id, sizeof id, path, sizeof path) == 0;
        /* The page must never sit under the address it was sent away from. */
        if ((own || strncmp(j->ext_to, "https://", 8) == 0)
            && browser_redirect_entry(&w->bs, j->ext_to) == BROWSER_OK) {
            int hops = w->ext_hops + 1;
            w->nav_redirect_from = j->url;
            nav_again(w, j, j->ext_to);
            w->nav_redirect_from = NULL;
            w->ext_hops = hops;
            redraw(w);
            return;
        }
    }
    /* A cancelled navigation never happened (Firefox): the page on screen and its history stay. The
     * extension that took it over (a script manager opening its install page) shows what it did. */
    if (j->ext_block != NULL) ext = wxs_ext_index(w->webext, j->ext_block);
    const char *who = ext != (size_t)-1 ? wxs_name(w->webext, ext) : NULL;
    (void)browser_abort_pending(&w->bs);
    w->url_bar_focused = 0;
    char msg[256];
    (void)snprintf(msg, sizeof msg, "%.160s stopped this page from loading.", who != NULL ? who : "An extension");
    browser_set_status(&w->bs, msg, now_ms());
    redraw(w);
}

void deliver_fetch_result(browser_window *w, fetch_job *j) {
    if (j->nav == NULL || j->nav != w->nav || nt_cancelled(j->nav))
        return;                       /* superseded or abandoned navigation */
    if (j->fonts != NULL) {           /* font-display: swap */
        w->fonts_pending = 0;
        fonts_drop(w->live.fonts);
        w->live.fonts = j->fonts;
        j->fonts = NULL;
        fonts_grow(w);
        redraw(w);
        return;
    }
    if (j->preview != NULL) {         /* held a moment: a page that completes now never flashes */
        fetch_job *pj = (fetch_job *)malloc(sizeof *pj);
        if (pj == NULL) return;
        *pj = *j;
        memset(j, 0, sizeof *j);
        preview_drop(w);
        w->preview = pj;
        w->preview_due_ms = now_ms() + FC_PREVIEW_HOLD_MS;
        return;
    }
    w->loading = 0;
    if (j->load != NULL) {
        gui_load *g = j->load;
        j->load = NULL;
        if (j->rerender) {
            render_apply(w, g, 0, 0);
            redraw(w);
        } else {
            show_loaded(w, j, g);
        }
        return;
    }

    if (j->ext_to != NULL || j->ext_block != NULL) {
        ext_navigation_stopped(w, j);
        return;
    }

    if (j->status != SF_OK) {
        browser_commit_pending(&w->bs);   /* the error page is this entry's document */
        show_fetch_error(w, j->url, j->status, j->allowlisted);
        w->scroll = 0.0; w->focused_input = -1;
        redraw(w);
        return;
    }

    if (j->is_post && sf_is_redirect_code(j->http_code) && j->location != NULL) {
        char next[SF_MAX_URL];
        if (sf_resolve_redirect(j->url, j->location, next, sizeof next) == SF_OK) {
            if (gui_navigate(w, next) == BROWSER_OK) {
                /* The server sent us there, not the user: a POST answered with a
                 * redirect to a private address is refused like any other hop. */
                w->nav_redirect_from = j->url;
                nav_again(w, j, next);
                w->nav_redirect_from = NULL;
            }
            redraw(w);
            return;
        }
    }

    /* An extension package (an "Add to Firefox" link, a .crx) is offered for install, never
     * installed without the user's click (spec/ext_install.md). One that does not validate is
     * an ordinary download. */
    if (xi_offer(j->url, j->resp_ctype)) {
        (void)browser_abort_pending(&w->bs);
        const char *why = NULL;
        if (j->html != NULL && addons_offer(w, j->url, j->html, j->html_len, &why)) {
            j->html = NULL;                 /* the panel owns the bytes now; the page stays */
            j->html_len = 0;
            return;
        }
        save_download(w, j->url, j->html, j->html_len, j->resp_ctype, j->resp_disp);
        if (why != NULL) {
            char msg[240];
            snprintf(msg, sizeof msg, "Saved as a download, not installed: %s", why);
            browser_set_status(&w->bs, msg, now_ms());
            redraw(w);
        }
        return;
    }

    /* A non-renderable response (PDF, archive, ...) or an explicit attachment is
     * saved to disk rather than parsed as HTML. The current page stays on screen. */
    if (dl_should_download(j->resp_ctype, j->resp_disp)) {
        /* A download is not a document: no history entry, the page stays (Firefox). */
        (void)browser_abort_pending(&w->bs);
        save_download(w, j->url, j->html, j->html_len, j->resp_ctype, j->resp_disp);
        return;
    }

    /* The document is in; its scripts run on another thread and the page on screen stays alive until
     * the new one can replace it (spec/page_load.md). */
    if (!load_launch(w, j)) show_loaded(w, j, NULL);
}

/* A finished "Save ... As". 1 when j was one. */
static int save_deliver(browser_window *w, const fetch_job *j) {
    if (!j->save) return 0;
    if (j->status == SF_OK && j->http_code < 400) {
        save_download(w, j->url, j->html, j->html_len, j->resp_ctype, j->resp_disp);
    } else {
        char msg[160];
        if (j->status == SF_OK) snprintf(msg, sizeof msg, "Not saved: the server answered %ld.", j->http_code);
        else snprintf(msg, sizeof msg, "Not saved: %s", j->ext_block != NULL ? "an extension blocked it." : "the transfer failed.");
        browser_set_status(&w->bs, msg, now_ms());
        redraw(w);
    }
    return 1;
}

/* Drains every completed fetch the worker threads have posted (the read end is
 * non-blocking; pointer-sized writes are atomic). Called when the loop sees the
 * fetch pipe readable. */
void drain_fetch_results(browser_window *w) {
    fetch_job *j;
    while (read(w->fetch_pipe[0], &j, sizeof j) == (ssize_t)sizeof j) {
        if (j->ask != NULL) {              /* its script is waiting; a navigation given up needs none */
            if (measure_wanted(j)) measure_answer(w, j->ask);
            fetch_job_free(j);
            continue;
        }
        if (ext_panel_deliver(w, j) || addons_deliver(w, j) || save_deliver(w, j)) { fetch_job_free(j); continue; }
        /* Route by token identity, not tab position (tabs are reordered by drag). */
        nt_token *parked[UI_MAX_TABS];
        for (int i = 0; i < w->tab_count && i < UI_MAX_TABS; ++i)
            parked[i] = (i == w->active_tab) ? NULL : w->tab_slots[i].nav;
        int slot = -1;
        switch (nt_route(j->nav, w->nav, parked, w->tab_count, &slot)) {
            case NT_DELIVER:
                deliver_fetch_result(w, j);
                break;
            case NT_PARK: {                /* a parked tab finished: keep it for its return */
                tab_ctx *c = &w->tab_slots[slot];
                fetch_job_free(c->ready);
                c->ready = j;
                if (j->html == NULL || !dt_scan(j->html, j->html_len, c->ready_title,
                                                sizeof c->ready_title))
                    c->ready_title[0] = '\0';
                if (j->preview == NULL) c->loading = 0;      /* a first paint: the page still loads */
                j = NULL;
                redraw(w);
                break;
            }
            case NT_DROP:
            default:
                break;
        }
        fetch_job_free(j);
    }
}

/* A click on a checkbox flips it; on a radio it selects it and clears the others of the same
 * group (same form, same non-empty name) -- HTML 4.10.5.1.16 / .17. Only the live state changes:
 * the markup is never rewritten, and a submit reads this state. */
/* The click event of a form control the window handled itself (focus, a toggle): the page hears it too. */
void click_control(browser_window *w, const rd_block *ctl) {
    if (!w->caps.js || w->live.tab_worker == NULL || ctl->node_id == DOM_NODE_NONE) return;
    double ctop, ch;
    content_geometry(w, &ctop, &ch);
    iq_item it;
    iq_item_init(&it, IQ_CLICK, (int)ctl->node_id);
    it.x = (int)lround(w->ptr_x);
    it.y = (int)lround(w->ptr_y - ctop);
    input_post(w, &it);
}

void toggle_choice(browser_window *w, const rd_block *ctl) {
    ui_input_state *st = find_input_state(w, ctl);
    if (st == NULL) return;
    if (ctl->input_type == PV_IN_CHECKBOX) {
        st->checked = !st->checked;
        return;
    }
    if (st->checked) return;                       /* a selected radio stays selected */
    for (size_t i = 0; i < w->input_count; ++i) {
        const rd_block *o = w->inputs[i].blk;
        if (o != NULL && o->input_type == PV_IN_RADIO && o->form_id == ctl->form_id
            && o->name != NULL && ctl->name != NULL && o->name[0] != '\0'
            && strcmp(o->name, ctl->name) == 0)
            w->inputs[i].checked = 0;
    }
    st->checked = 1;
}

/* Submits the form that owns rep (any control of the form supplies the action and
 * method). Gathers the named controls' current values, builds the plan with the
 * pure form module (fail closed to https), and dispatches GET (navigate) or POST.
 * The caller is responsible for the follow-up redraw. */
void submit_form(browser_window *w, const rd_block *rep) {
    if (w->doc == NULL || rep == NULL) return;
    if (w->caps.js && w->live.tab_worker != NULL && rep->node_id != DOM_NODE_NONE && rep->form_id >= 0) {
        iq_item it;
        iq_item_init(&it, IQ_SUBMIT, (int)rep->node_id);   /* the submit event, then submit_form_now */
        input_post(w, &it);
        return;
    }
    submit_form_now(w, rep);
}

/* See bui_shared.h. */
size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from) {
    size_t nf = 0;
    for (size_t i = 0; i < rd_count(w->doc) && nf < UI_FORM_FIELDS_MAX; ++i) {
        const rd_block *b = rd_at(w->doc, i);
        if (b->kind != RD_INPUT || b->form_id != rep->form_id) continue;
        if (b->name == NULL || b->name[0] == '\0') continue;
        const char *value;
        if (input_is_editable(b->input_type)) {
            ui_input_state *st = find_input_state(w, b);
            value = (st != NULL) ? tf_text(&st->field) : (b->value != NULL ? b->value : "");
        } else if (b->input_type == PV_IN_HIDDEN) {
            value = (b->value != NULL) ? b->value : "";
        } else if (b->input_type == PV_IN_CHECKBOX || b->input_type == PV_IN_RADIO) {
            /* Successful only when checked (HTML 4.10.21.4); the value defaults to "on". */
            ui_input_state *st = find_input_state(w, b);
            if (st == NULL || !st->checked) continue;
            value = (b->value != NULL && b->value[0] != '\0') ? b->value : "on";
        } else if (b->input_type == PV_IN_SELECT) {
            ui_input_state *st = find_input_state(w, b);
            sm_opt cur;
            if (!sm_current(b->select_opts, st != NULL ? st->choice : -1, &cur) || (cur.flags & SM_DISABLED)) continue;
            if ((picked[nf] = strndup(cur.value, cur.vlen)) == NULL) continue;
            value = picked[nf];
        } else if (b->input_type == PV_IN_FILE) {
            const ui_input_state *st = find_input_state(w, b);        /* outside multipart, its name (HTML 4.10.21.5) */
            value = (st != NULL && st->nfiles > 0) ? strrchr(st->files[0], '/') + 1 : "";
        } else {
            continue; /* submit/button controls are not value fields (v1) */
        }
        from[nf] = b;
        fields[nf].name = b->name;
        fields[nf].value = value;
        nf++;
    }
    return nf;
}

static void form_told(browser_window *w, const char *msg) {
    browser_set_status(&w->bs, msg, now_ms());
    redraw(w);
}

void submit_form_now(browser_window *w, const rd_block *rep) {
    if (w->doc == NULL || rep == NULL) return;
    if (rep->form_id < 0) {
        form_told(w, "This control is not part of a form.");
        return;
    }

    fm_field fields[UI_FORM_FIELDS_MAX];
    char *picked[UI_FORM_FIELDS_MAX] = { NULL };   /* the selects' values */
    const rd_block *from[UI_FORM_FIELDS_MAX];
    int multi = rep->form_method == PV_METHOD_POST_MULTIPART;
    size_t nf = multi ? 0 : form_fields(w, rep, fields, picked, from);   /* the plan then only resolves the target */

    const char *base = browser_current_url(&w->bs);
    if (base == NULL) base = ""; /* "" => fm_build blocks (no https base, fail closed) */
    fm_plan plan;
    int built = fm_build(base, rep->href, rep->form_method == PV_METHOD_GET ? FM_GET : FM_POST, fields, nf, &plan) == FM_OK;
    for (size_t i = 0; i < nf; ++i) free(picked[i]);
    if (!built) {
        form_told(w, "Could not build the form submission.");
        return;
    }
    if (plan.kind == FM_BLOCKED) {
        const char *why = "Form blocked: insecure target (https required).";
        if (plan.reason == FM_BLOCK_OVERFLOW) why = "Form blocked: data too large.";
        else if (plan.reason == FM_BLOCK_INVALID) why = "Form blocked: invalid fields.";
        form_told(w, why);
        return;
    }
    if (!cspm_url_ok(w->cur_csp, CSPM_FORM, plan.url, base, NULL, 0)) {
        form_told(w, "Form not sent: this page's own policy does not allow that address.");
        return;
    }
    if (plan.kind == FM_NAVIGATE) {
        if (gui_navigate(w, plan.url) == BROWSER_OK) do_load_as(w, plan.url, NAV_LINK);
        return;
    }
    if (plan.kind == FM_POST_REQUEST && multi) {
        char *body = NULL, type[160];
        size_t len = 0;
        if (files_form_multipart(w, rep, &body, &len) != 0 || fm_multipart_type(body, len, type, sizeof type) != FM_OK)
            form_told(w, "Form not sent: a file could not be read or they are too large.");
        else do_submit_post(w, plan.url, body, len, type, NAV_LINK);
        free(body);
        return;
    }
    if (plan.kind == FM_POST_REQUEST) {
        do_submit_post(w, plan.url, plan.body, plan.body_len, plan.content_type, NAV_LINK);
    }
}

/* Toggles distraction-free (reader) mode and re-renders from cache (no network):
 * the worker drops boilerplate, author styling/images are gated off, and the content
 * is centered in a reading column. Shared by the menu item and the Ctrl+D shortcut. */
void toggle_reader(browser_window *w) {
    w->reader = !w->reader;
    apply_theme(w); /* recompute the reading-column margin for the new state */
    browser_set_status(&w->bs, w->reader
        ? "Distraction-free mode ON (boilerplate and author styles hidden)."
        : "Distraction-free mode OFF.", now_ms());
    profile_sync(w);
    render_current(w);
}

/* Ctrl+Shift+T and the menu: reopens the most recently closed tab. */
void reopen_closed_tab(browser_window *w) {
    char u[BROWSER_URL_MAX];
    if (browser_closed_pop(&w->closed_tabs, u, sizeof u)) tab_new(w, u);
    else browser_set_status(&w->bs, "No recently closed tabs.", now_ms());
}

/* The identity badge and the menu: opens the site information panel (spec/site_panel.md). */
void open_site_panel(browser_window *w) {
    w->site_panel_open = 1;
    w->site_panel_hot = -1;
    w->menu_open = 0;
    w->url_bar_focused = 0;
}

/* Rows of the application menu that show a check mark (bit per row). */
static unsigned menu_checked_bits(const browser_window *w) {
    unsigned b = 0;
    int r;
    if ((r = am_row_of(AM_READER)) >= 0 && w->reader) b |= 1u << (unsigned)r;
    if ((r = am_row_of(AM_FREEBUG)) >= 0 && freebug_is_open(w)) b |= 1u << (unsigned)r;
    if ((r = am_row_of(AM_BOOKMARK_PAGE)) >= 0
        && bookmark_star_state(w) == 2) b |= 1u << (unsigned)r;
    return b;
}

/* Runs a row of the application menu (spec/app_menu.md). The zoom buttons keep the menu
 * open, showing the new level (Firefox); every other action closes it first. */
void menu_activate(browser_window *w, int row, am_part part) {
    const am_item *it = am_item_at(row);
    if (it == NULL || it->action == AM_SEPARATOR) return;
    if (it->action == AM_ZOOM) {
        if (part == AM_PART_ZOOM_IN)         w->zoom_pct = zm_zoom_in(w->zoom_pct);
        else if (part == AM_PART_ZOOM_OUT)   w->zoom_pct = zm_zoom_out(w->zoom_pct);
        else if (part == AM_PART_ZOOM_RESET) w->zoom_pct = zm_reset();
        else return;
        apply_zoom(w);
        return;
    }
    w->menu_open = 0;
    switch (it->action) {
        case AM_NEW_TAB:       tab_new(w, NULL); break;
        case AM_REOPEN_TAB:    reopen_closed_tab(w); break;
        case AM_OPEN_FILE:     open_file_dialog(w); break;
        case AM_BOOKMARK_PAGE: star_open(w); break;
        case AM_BOOKMARKS:     open_internal(w, "about:bookmarks"); break;
        case AM_FIND:          fip_open_bar(w); break;
        case AM_READER:        toggle_reader(w); break;
        case AM_SAVE_PDF:      export_pdf(w); break;
        case AM_SAVE_PNG:      export_png(w); break;
        case AM_SITE_INFO:     open_site_panel(w); break;
        case AM_FREEBUG:       freebug_toggle(w); break;
        case AM_EXTENSIONS:    open_internal(w, "about:addons"); break;
        case AM_SETTINGS:      open_internal(w, "about:preferences"); break;
        case AM_LOCK:          lock_now(w); break;
        case AM_QUIT:          w->running = 0; break;
        default:               break;
    }
}

/* Draws the application menu when open (gui/bui_menu.c, geometry from app_menu). */
static void draw_menu(cairo_t *cr, browser_window *w) {
    if (!w->menu_open) return;
    am_layout ml = menu_layout_of(w);
    bui_menu_view v = {
        .layout = &ml,
        .hot_row = w->menu_hot_row,
        .hot_part = w->menu_hot_part,
        .zoom_pct = w->zoom_pct,
        .bookmarked = bookmark_star_state(w) == 2,
        .checked = menu_checked_bits(w),
    };
    bui_paint_menu(cr, &w->theme, &v);
}

/* The loading bar under the toolbar (spec/load_status.md). */
static void draw_load_bar(cairo_t *cr, browser_window *w) {
    int64_t got = 0, total = 0;
    uint64_t t = now_ms();
    int phase = nt_progress(w->nav, &got, &total);
    double f = lds_step(&w->lds, w->loading ? nt_id(w->nav) : 0, (lds_phase)phase, got, total, t), a = lds_alpha(&w->lds, t);
    w->load_bar_drawn = a > 0.0;
    if (a <= 0.0) return;
    double y = chrome_of(w).content_top, bw = (double)w->width * f, at = (double)(t % LOAD_SHIMMER_MS) / (double)LOAD_SHIMMER_MS;
    ui_rgb c = w->theme.accent;
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
    cairo_rectangle(cr, 0.0, y, bw, LOAD_BAR_H);
    cairo_fill(cr);
    double x = at * (bw + LOAD_SHIMMER_W) - LOAD_SHIMMER_W;      /* a light runs along it: the browser is alive */
    cairo_pattern_t *g = cairo_pattern_create_linear(x, 0.0, x + LOAD_SHIMMER_W, 0.0);
    cairo_pattern_add_color_stop_rgba(g, 0.0, 1.0, 1.0, 1.0, 0.0);
    cairo_pattern_add_color_stop_rgba(g, 0.5, 1.0, 1.0, 1.0, 0.7 * a);
    cairo_pattern_add_color_stop_rgba(g, 1.0, 1.0, 1.0, 1.0, 0.0);
    cairo_set_source(cr, g);
    cairo_rectangle(cr, 0.0, y, bw, LOAD_BAR_H);
    cairo_fill(cr);
    cairo_pattern_destroy(g);
}

/* Persistent bottom strip showing where a click on the link under the pointer goes:
 * the destination ln_resolve decides (absolute, escaped, host emphasised), or why the
 * click is blocked -- never the author's raw href (spec/link_preview.md). Returns the
 * strip height (0 when nothing is hovered; an extension's button shows its title) so the toast can stack above it. */
static double draw_hover_url(cairo_t *cr, browser_window *w) {
    lp_preview p;
    if (w->hover_href != NULL) {
        if (lp_describe(browser_current_url(&w->bs), w->hover_href, &p) != LP_OK) return 0.0;
    } else if (!ext_action_tip(w, &p)) {
        if (!w->loading || now_ms() - w->lds.since_ms < LOAD_TEXT_AFTER_MS) return 0.0;
        int64_t got = 0;
        memset(&p, 0, sizeof p);
        (void)nt_progress(w->nav, &got, NULL);
        if (lds_text(w->lds.phase, browser_current_url(&w->bs), got, p.text, sizeof p.text) == 0) return 0.0;
    }
    double bottom = (double)w->height - (w->fip_open ? CHL_FIND_H : 0.0);
    double hh = bui_paint_link_status(cr, &w->theme, &p, 0.0, (double)w->width - UI_SCROLLBAR_W,
                                      bottom, w->ptr_x, w->ptr_y, w->ls_zone);
    w->ls_flipped = bui_link_status_flips(w->ls_zone, w->ptr_x, w->ptr_y);
    return hh;
}

/* Draws the transient status toast (a banner near the bottom of the window),
 * raised by bottom_offset so it stacks above the hover-URL strip when both show. */
static void draw_toast(cairo_t *cr, browser_window *w, double bottom_offset) {
    const char *msg = debug_stopped(w) != NULL ? "Paused in the debugger: F8 resumes, F10 steps" : browser_status_text(&w->bs, now_ms());
    if (msg == NULL) return;
    const ui_theme *th = &w->theme;

    cairo_select_font_face(cr, "sans-serif", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, th->body_font);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    cairo_text_extents_t te;
    cairo_text_extents(cr, msg, &te);

    double bh = fe.height + 2.0 * UI_TOAST_PAD;
    double bw = te.width + 2.0 * UI_TOAST_PAD;
    double bx = 2.0 * UI_MARGIN;
    double by = (double)w->height - bh - 2.0 * UI_MARGIN - bottom_offset;

    set_rgb(cr, th->toast_bg);
    bui_round_rect(cr, bx, by, bw, bh, 6.0);
    cairo_fill(cr);
    set_rgb(cr, th->toast_text);
    cairo_move_to(cr, bx + UI_TOAST_PAD, by + UI_TOAST_PAD + fe.ascent);
    cairo_show_text(cr, msg);
}

/* The connection identity of the page on screen (spec/chrome_layout.md). */
static chl_identity page_identity(const browser_window *w) {
    return chl_identity_of(w->cur_top, w->conn_known, w->conn_downgrade, g_operator_insecure);
}

/* The site identity panel for the page on screen and where it sits (spec/site_panel.md).
 * Built from live state every time, so it never shows a stale page. 1 on success. */
int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g) {
    sp_facts f;
    memset(&f, 0, sizeof f);
    f.url = w->cur_top;
    f.identity = page_identity(w);
    f.tls_version = (w->conn_tls[0] != '\0') ? w->conn_tls : NULL;
    f.group = (w->conn_group[0] != '\0') ? w->conn_group : NULL;
    nr_route r = (w->cur_top != NULL) ? nr_route_for(w->cur_top, w->net_cfg) : NR_ROUTE_DIRECT;
    f.route = (r == NR_ROUTE_TOR) ? SP_ROUTE_TOR : (r == NR_ROUTE_I2P) ? SP_ROUTE_I2P : SP_ROUTE_DIRECT;
    f.js_site = page_js_host_allowlisted(w);
    f.trusted = page_trusted(w);
    char host[HE_MAX_HOST + 1];
    f.listable = page_listable_host(w, host, sizeof host);
    f.listed = f.listable && site_trusted(w, host);
    if (sp_build(&f, p) != SP_OK) return 0;
    chl_layout l = chrome_of(w);
    return sp_layout(p, l.identity, (double)w->width, (double)w->height, g) == SP_OK;
}

static void draw_site_panel(cairo_t *cr, browser_window *w) {
    if (!w->site_panel_open) return;
    sp_panel p;
    sp_geom g;
    if (site_panel_now(w, &p, &g)) bui_paint_site_panel(cr, &w->theme, &p, &g, w->site_panel_hot);
}

/* The panel's action: the site goes on both lists or off both, and the page reloads under that. */
void site_panel_act(browser_window *w, sp_action a) {
    char host[HE_MAX_HOST + 1];
    if (a == SP_ACT_NONE || !page_listable_host(w, host, sizeof host)) return;
    if (site_trust(w, host, a == SP_ACT_TRUST)) load_current(w);
}

/* Gathers what the chrome painter shows; titles/loading must hold UI_MAX_TABS. */
void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles,
                             int *loading, bui_chrome_view *v) {
    memset(v, 0, sizeof *v);
    for (int i = 0; i < l->tab_count && i < UI_MAX_TABS; ++i) {
        titles[i] = tab_title(w, i, w->tab_labels[i], sizeof w->tab_labels[i]);
        loading[i] = (i == w->active_tab) ? w->loading : w->tab_slots[i].loading;
    }
    v->l = l;
    v->th = &w->theme;
    v->hot_part = UI_HOT_PART(w->hot);
    v->hot_tab = UI_HOT_TAB(w->hot);
    v->titles = titles;
    v->tab_loading = loading;
    v->phase = (double)(now_ms() % 1000u) / 1000.0;
    v->can_back = browser_can_back(&w->bs);
    v->can_fwd = browser_can_forward(&w->bs);
    v->loading = w->loading;
    v->maximized = w->maximized;
    v->url = w->bs.url_bar;
    v->url_len = w->bs.url_bar_len;
    v->cursor = w->bs.url_bar_cursor;
    v->url_focused = w->url_bar_focused;
    size_t ss = 0, sl = 0;
    if (w->url_bar_focused && browser_url_bar_selection(&w->bs, &ss, &sl)) {
        v->sel_start = ss;
        v->sel_len = sl;
    }
    v->identity = page_identity(w);
    v->star = bookmark_star_state(w);
    v->offer = addons_store_state(w);
    for (int i = 0; i < l->n_actions && i < (int)CHL_MAX_ACTIONS; ++i) ext_action_fill(w, i, v);
    v->action_open = ext_panel_action(w);
}

static void paint_chrome(cairo_t *cr, browser_window *w) {
    chl_layout l = chrome_of(w);
    const char *titles[UI_MAX_TABS];
    int loading[UI_MAX_TABS];
    bui_chrome_view v;
    chrome_view_fill(w, &l, titles, loading, &v);
    bui_paint_chrome(cr, &v);
}

/* Omnibox autocomplete dropdown: a panel of favorite-host suggestions below the URL
 * bar, drawn as an overlay (on top of content) while the URL bar is focused and a
 * query matches. The highlighted row (omni_sel) is shaded. */
static void draw_omnibox(cairo_t *cr, browser_window *w) {
    omni_refresh(w);
    if (w->omni_sugg_n <= 0) return;
    const ui_theme *th = &w->theme;
    chl_layout cl = chrome_of(w);
    double url_x = cl.url.x, url_w = cl.url.w;
    double top = cl.content_top;
    double h = UI_OMNI_ROW_H * (double)w->omni_sugg_n;

    set_rgb(cr, th->url_bg_focused);
    bui_round_rect(cr, url_x, top, url_w, h, 6.0);
    cairo_fill(cr);
    set_rgb(cr, th->url_border);
    cairo_set_line_width(cr, 1.0);
    bui_round_rect(cr, url_x + 0.5, top + 0.5, url_w - 1.0, h - 1.0, 6.0);
    cairo_stroke(cr);

    bui_chrome_font(cr, BUI_URL_FONT_SIZE);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    for (int i = 0; i < w->omni_sugg_n; ++i) {
        double ry = top + UI_OMNI_ROW_H * (double)i;
        if (i == w->omni_sel) {
            set_rgb(cr, th->btn_hover_bg);
            cairo_rectangle(cr, url_x, ry, url_w, UI_OMNI_ROW_H);
            cairo_fill(cr);
        }
        set_rgb(cr, th->url_text);
        cairo_move_to(cr, cl.identity.x + cl.identity.w + 4.0,
                      ry + (UI_OMNI_ROW_H + fe.ascent - fe.descent) / 2.0);
        cairo_show_text(cr, w->omni_sugg[i]);
    }
}

/* The find bar over the bottom of the window (spec/find_text.md). */
static void draw_findbar(cairo_t *cr, browser_window *w) {
    if (!w->fip_open) return;
    chl_findbar f;
    if (chl_findbar_compute((double)w->width, (double)w->height, &f) != CHL_OK) return;
    bui_find_view v = {
        .f = &f, .th = &w->theme,
        .text = tf_text(&w->fip_field), .len = tf_len(&w->fip_field),
        .cursor = tf_cursor(&w->fip_field),
        .focused = w->fip_focused, .selected = w->fip_selected && w->fip_focused,
        .total = w->fip_total, .current = w->fip_cur, .truncated = w->fip_trunc,
        .hot = w->fip_hot,
    };
    bui_paint_findbar(cr, &v);
}

static void paint(browser_window *w) {
    cairo_t *cr = cairo_create(w->cairo_surface);
    if (w->mask_cache != NULL) cairo_set_user_data(cr, &bui_mask_cache_key, w->mask_cache, NULL);
    if (w->blur_cache != NULL) cairo_set_user_data(cr, &bui_blur_cache_key, w->blur_cache, NULL);
    const ui_theme *th = &w->theme;
    if (w->unlock != NULL) {
        unlock_paint(cr, w);
        cairo_surface_flush(w->cairo_surface);
        cairo_destroy(cr);
        return;
    }

    /* Background. */
    set_rgb(cr, th->window_bg);
    cairo_paint(cr);

    const int revealed = w->fullscreen && !chrome_hidden(w);   /* over the page, which keeps the whole window */
    if (!w->fullscreen) paint_chrome(cr, w);

    /* The plain-text viewer (start and error pages) keeps a monospace cell grid. */
    cairo_select_font_face(cr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_NORMAL);
    cairo_set_font_size(cr, th->body_font);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);

    /* Content area. CSS 2.1 §14.2: root <html> background fills the canvas. */
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);

    if (w->doc != NULL && w->doc->canvas_bg >= 0 && !w->force_theme)
        set_rgb(cr, rgb_from_packed(w->doc->canvas_bg));
    else
        set_rgb(cr, th->content_bg);
    cairo_rectangle(cr, 0, content_top, w->width, (double)w->height - content_top);
    cairo_fill(cr);

    /* Clip every page paint to the content viewport. Rows that straddle the top
     * edge (partly scrolled above content_top) would otherwise bleed up over the
     * toolbar/tab strip; the clip is the single guard that keeps content under the
     * chrome no matter the scroll offset. Released before the chrome overlays
     * (scrollbar, menu, toast) so those still paint over the full surface. */
    cairo_save(cr);
    cairo_rectangle(cr, 0, content_top, w->width, (double)w->height - content_top);
    cairo_clip(cr);

    w->content_total_h = 0.0;  /* each branch sets the real height; 0 => no scrollbar */
    if (panel_shown(w)) {
        panel_paint(cr, w, content_top, content_h);
    } else if (w->doc != NULL) {
        textsel_sync(w);
        w->fip_painting = 1;
        paint_structured(cr, w, content_top, content_h);
        w->fip_painting = 0;
    } else {
        /* Plain-text fallback for the start page and error pages: monospace,
         * word-wrapped, scrolled by the same pixel offset (converted to lines). */
        const char *text = w->bs.page_text ? w->bs.page_text : "";
        size_t text_len = strlen(text);

        cairo_text_extents_t te;
        cairo_text_extents(cr, "M", &te);
        double cell_w = (te.x_advance > 0) ? te.x_advance : 8.0;
        double cell_h = (fe.height > 0) ? fe.height : th->body_font;

        size_t max_cols = (size_t)(content_width(w) / cell_w);
        if (max_cols == 0) max_cols = 1;
        size_t viewport_lines = (size_t)(content_h / cell_h);
        if (viewport_lines == 0) viewport_lines = 1;

        ui_layout lay;
        if (ui_wrap_text(text, text_len, max_cols, &lay) == UI_OK) {
            w->content_total_h = (double)lay.count * cell_h;  /* cached for the scrollbar */
            size_t first = (size_t)(w->scroll / cell_h);
            first = ui_clamp_scroll(first, lay.count, viewport_lines);
            w->scroll = (double)first * cell_h;

            /* A line is at most max_cols columns; in UTF-8 each column is up to 4
             * bytes, so size for that and copy whole lines (ui_wrap_text already
             * breaks on character boundaries, so no byte cap can split a glyph). */
            size_t linecap = max_cols * 4 + 1;
            char *linebuf = (char *)malloc(linecap);
            if (linebuf != NULL) {
                set_rgb(cr, th->text);
                double y = content_top + th->content_margin + fe.ascent;
                for (size_t row = 0; row < viewport_lines; ++row) {
                    size_t idx = first + row;
                    if (idx >= lay.count) break;
                    size_t n = lay.lines[idx].len;
                    if (n > linecap - 1) n = linecap - 1;
                    memcpy(linebuf, text + lay.lines[idx].offset, n);
                    linebuf[n] = '\0';
                    cairo_move_to(cr, content_margin_x(w), y);
                    cairo_show_text(cr, linebuf);
                    y += cell_h;
                }
                free(linebuf);
            }
            ui_layout_free(&lay);
        }
    }

    cairo_restore(cr);  /* end content-viewport clip */
    if (revealed) paint_chrome(cr, w);

    /* Scrollbar over the content's right gutter, then overlays on top. */
    inspect_paint(cr, w);
    iscroll_paint_thumb(cr, w);
    draw_scrollbar(cr, w);
    draw_findbar(cr, w);
    draw_load_bar(cr, w);
    draw_menu(cr, w);
    draw_site_panel(cr, w);
    star_paint(cr, w);
    ext_panel_paint(cr, w);
    addons_paint(cr, w);
    select_paint(cr, w);
    picker_paint(cr, w);
    draw_omnibox(cr, w);
    pagemenu_paint(cr, w);
    double hover_h = draw_hover_url(cr, w);
    draw_toast(cr, w, hover_h);

    cairo_surface_flush(w->cairo_surface);
    cairo_destroy(cr);
}

void redraw(browser_window *w) {
    if (!w->configured) return;
    if (ensure_buffer(w) != 0) return;
    double prof_p0 = gui_prof_now_ms();
    fonts_sync(w);
    (void)motion_frame(w);
    paint(w);
    gui_prof_log("paint(total)", gui_prof_now_ms() - prof_p0);
    /* FREEDOM_GUI_SHOT=path: write what the window just painted (the real on-screen
     * painter, not the headless PNG one) at most every 3 s, so the GUI can be reviewed
     * and diffed against --download-png without driving the compositor by hand. */
    {
        const char *shot = getenv("FREEDOM_GUI_SHOT");
        static uint64_t last_shot_ms;
        static const void *last_shot_doc;
        uint64_t now = now_ms();
        if (shot != NULL && shot[0] != '\0' && w->doc != NULL &&
            (w->doc != last_shot_doc || now - last_shot_ms >= 3000)) {
            last_shot_ms = now;
            last_shot_doc = w->doc;
            char tmp[4096];   /* whole or not at all: a reader never sees half a PNG */
            int tl = snprintf(tmp, sizeof tmp, "%s.tmp", shot);
            if (tl > 0 && (size_t)tl < sizeof tmp
                && cairo_surface_write_to_png(w->cairo_surface, tmp) == CAIRO_STATUS_SUCCESS)
                (void)rename(tmp, shot);
        }
    }
    wl_surface_attach(w->surface, w->buffer, 0, 0);
    wl_surface_damage_buffer(w->surface, 0, 0, w->width, w->height);
    wl_surface_commit(w->surface);
    ss_committed(&w->ss, w->ss.back);      /* the compositor owns this buffer until `release` */
    wl_display_flush(w->display);  /* drain connection buffer after each paint */
    w->last_paint_ms = now_ms();
    if (w->first_doc_paint_ms == 0 && w->doc != NULL && w->page_load_mono_ms != 0) {
        w->first_doc_paint_ms = w->last_paint_ms;
        /* FREEDOM_GUI_TIMING: the first paint is known now, even on a page that never idles
         * (the idle line, if it comes, rewrites the file with both numbers). */
        if (w->timing_path[0] != '\0' && !w->timing_done && w->nav_start_ms != 0
            && w->first_doc_paint_ms >= w->nav_start_ms) {
            FILE *fp = fopen(w->timing_path, "w");
            if (fp != NULL) {
                fprintf(fp, "{\"first_ms\":%llu}\n",
                        (unsigned long long)(w->first_doc_paint_ms - w->nav_start_ms));
                fclose(fp);
            }
        }
    }
    /* The fragment of a document that landed before the window had a surface: now that a
     * frame is on screen, scroll to it (clears the flag; repaints only if it moves). */
    if (w->frag_pending && w->doc != NULL) scroll_to_url_fragment(w);
    else if (w->doc != NULL) frag_hold_check(w);
}

/* --- xdg-shell --- */

static void wm_base_ping(void *data, struct xdg_wm_base *b, uint32_t serial) {
    (void)data;
    xdg_wm_base_pong(b, serial);
}
const struct xdg_wm_base_listener wm_base_listener = { wm_base_ping };

static void xdg_surface_configure(void *data, struct xdg_surface *s, uint32_t serial) {
    browser_window *w = (browser_window *)data;
    xdg_surface_ack_configure(s, serial);
    w->configured = 1;
    redraw(w);
}
const struct xdg_surface_listener xdg_surface_listener = { xdg_surface_configure };

static void toplevel_configure(void *data, struct xdg_toplevel *t,
                               int32_t width, int32_t height, struct wl_array *states) {
    (void)t;
    browser_window *w = (browser_window *)data;
    if (width > 0 && height > 0) {
        w->width = width;
        w->height = height;
        /* Reader mode centers the content in a width-derived margin, so recompute it
         * when the window resizes (a no-op for the other modes). */
        if (w->reader) apply_theme(w);
    }
    /* Track the maximized state so the titlebar button toggles correctly. */
    int full = 0;
    w->maximized = 0;
    if (states != NULL) {
        const uint32_t *st;
        wl_array_for_each(st, states) {
            if (*st == XDG_TOPLEVEL_STATE_MAXIMIZED) w->maximized = 1;
            if (*st == XDG_TOPLEVEL_STATE_FULLSCREEN) full = 1;
        }
    }
    fullscreen_configured(w, width, height, full);
}
static void toplevel_close(void *data, struct xdg_toplevel *t) {
    (void)t;
    ((browser_window *)data)->running = 0;
}
const struct xdg_toplevel_listener toplevel_listener = {
    .configure = toplevel_configure,
    .close = toplevel_close,
};

static void deco_configure(void *data, struct zxdg_toplevel_decoration_v1 *d, uint32_t mode) {
    (void)d;
    browser_window *w = (browser_window *)data;
    w->use_csd = (mode == ZXDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE);
    redraw(w);
}
const struct zxdg_toplevel_decoration_v1_listener deco_listener = { deco_configure };
