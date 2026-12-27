/*
 * bui_tabs — navigation entry (do_load), the tab strip state and the
 * frame painting entry that composes chrome and content.
 */

#define _GNU_SOURCE

#include "bui_shared.h"


/* Shows about:preferences: the native panel (spec/settings_page.md). No document is loaded. */
static void load_settings_page(browser_window *w, const char *query) {
    clear_doc(w);
    set_cache(w, NULL, 0, NULL);
    w->scroll = 0.0; w->focused_input = -1;
    w->loading = 0;
    if (settings_open(w, query) != 0) {
        browser_set_page(&w->bs, NULL, "Out of memory.", 1);
        return;
    }
    w->config_page = PANEL_SETTINGS;
    browser_set_page(&w->bs, "Settings", "", 0);
    browser_set_url_bar(&w->bs, "about:preferences");
}

/* Shows about:bookmarks or about:history: the native manager (spec/bookmarks.md 4). */
static void load_bookmarks_page(browser_window *w, const char *url) {
    clear_doc(w);
    set_cache(w, NULL, 0, NULL);
    w->scroll = 0.0; w->focused_input = -1;
    w->loading = 0;
    if (bookmarks_open(w, strncasecmp(url, "about:history", 13) == 0) != 0) {
        browser_set_page(&w->bs, NULL, "Out of memory.", 1);
        return;
    }
    w->config_page = PANEL_BOOKMARKS;
    browser_set_page(&w->bs, "Bookmarks", "", 0);
    browser_set_url_bar(&w->bs, "about:bookmarks");
}

/* Starts a navigation. Network loads are ASYNCHRONOUS: prepare_fetch (pure, fast)
 * runs here, then fetch_launch hands the blocking transfer to a worker thread and we
 * return immediately -- the event loop stays responsive and the previous page stays
 * on screen until the result arrives (deliver_fetch_result renders it). about:blank
 * and local files are synchronous (no network). Every call bumps net_gen so an older
 * in-flight fetch is discarded when it completes. */
void do_load(browser_window *w, const char *url) {
    if (w->timing_path[0] != '\0' && w->nav_start_ms == 0) w->nav_start_ms = now_ms();
    if (url == NULL) return;
    w->asleep = 0;
    w->net_gen++;        /* new navigation: supersede any in-flight fetch */
    nav_supersede(w);
    w->menu_open = 0;
    w->config_page = PANEL_NONE;
    /* Only a network fetch keeps the history entry provisional (spec/browser.md 3c);
     * every other load lands before do_load returns. */
    if (!is_https_url(url) && !is_overlay_http_url(url)) browser_commit_pending(&w->bs);

    const char *ab_query = NULL;
    ab_page internal = ab_classify(url, &ab_query);
    if (internal == AB_BLANK) {
        clear_doc(w);
        w->scroll = 0.0; w->focused_input = -1;
        w->loading = 0;
        set_cache(w, NULL, 0, NULL);
        browser_set_page(&w->bs, "Freedom", "", 0);
        return;
    }

    /* The browser's own settings: a native panel, not a page. The query only names a category. */
    if (internal == AB_PREFERENCES || internal == AB_ADDONS) {
        load_settings_page(w, internal == AB_ADDONS ? "cat=extensions" : ab_query);
        return;
    }

    if (internal == AB_BOOKMARKS) {
        load_bookmarks_page(w, url);
        return;
    }

    /* A search-engine page whose results are built only by client-side JavaScript we
     * cannot fully run (DuckDuckGo's SPA) is transparently redirected to its no-JS
     * server-rendered endpoint, which Freedom renders directly. Pure decision in
     * url_search_rewrite. The redirect is transparent: the URL bar / history keep the
     * address the user requested, so Reload and Back re-apply the same rewrite. */
    char search_rw[URL_MAX_LEN + 1];
    if (url_search_rewrite(url, search_rw, sizeof search_rw) == URL_OK) {
        url = search_rw;
    }

    if (is_https_url(url) || is_overlay_http_url(url)) {
        /* Extract HTTP Basic Auth credentials from the URL (https://user:pass@host/)
         * before the pre-fetch gates: strip them from the URL and store in the window
         * so they are available for subresource fetches (images, XHR) too. The cleaned
         * URL (without userinfo) is what flows through the rest of the pipeline.
         * The auth is scoped to the origin host so it never leaks cross-tab. */
        char clean_url[SF_MAX_URL];
        char *url_user = NULL, *url_pass = NULL;
        url_status us = url_extract_userinfo(url, clean_url, sizeof clean_url,
                                             &url_user, &url_pass);
        const char *fetch_url = (us == URL_OK) ? clean_url : url;
        char auth_host_buf[256];
        int have_fetch_host = rp_host_of(fetch_url, auth_host_buf, sizeof auth_host_buf) == 0;
        if (url_user != NULL) {
            free(w->auth_user); w->auth_user = url_user;
            free(w->auth_pass); w->auth_pass = url_pass;
            if (have_fetch_host) {
                free(w->auth_host);
                w->auth_host = strdup(auth_host_buf);
            }
        } else if (have_fetch_host && w->auth_host != NULL
                   && strcmp(auth_host_buf, w->auth_host) != 0) {
            /* Navigation to a DIFFERENT host without userinfo: clear the previous
             * auth so credentials do not persist cross-host. */
            free(w->auth_host); w->auth_host = NULL;
            free(w->auth_user); w->auth_user = NULL;
            free(w->auth_pass); w->auth_pass = NULL;
        }

        w->ext_hops = 0;   /* ext_navigation_stopped restores it when it is the one navigating */
        /* Pre-fetch gates (host filter, exception, allowlist, Tor/I2P route) are
         * shared with the POST path so the two can never diverge (Zero Trust). */
        sf_config cfg;
        fetch_prep pr;
        if (!prepare_fetch(w, fetch_url, &cfg, &pr)) {
            browser_commit_pending(&w->bs);   /* the refusal page is this entry's document */
            clear_doc(w);
            w->scroll = 0.0; w->focused_input = -1;
            w->loading = 0;
            set_cache(w, NULL, 0, NULL);
            browser_set_page(&w->bs, NULL, pr.err, 1);
            return;
        }
        cfg.redirect_from = w->nav_redirect_from;
        if (!fetch_launch(w, fetch_url, &cfg, pr.allowlisted, 0, NULL, 0, NULL)) {
            browser_commit_pending(&w->bs);
            clear_doc(w);
            w->scroll = 0.0; w->loading = 0;
            set_cache(w, NULL, 0, NULL);
            browser_set_page(&w->bs, NULL,
                "Could not start the request (out of resources).", 1);
            return;
        }
        remember_visit(w, fetch_url); /* passed the gates: persist the visit */
        show_busy(w); /* spinner on; the old page stays visible until the result lands */
        return;
    }

    /* An installed extension's own page (spec/ext_pages.md): its HTML from its package, its
     * scripts and files served by the parent from the same package, never the network. Only
     * the user gets here: a page's link/form/script never resolves to this scheme. */
    {
        char id[160], path[300];
        if (wx_ext_url(url, id, sizeof id, path, sizeof path) == 0) {
            clear_doc(w);
            w->scroll = 0.0; w->focused_input = -1;
            w->loading = 0;
            size_t ext = wxs_ext_index(w->webext, id), hl = 0;
            char *html = ext != (size_t)-1 ? wxs_read(w->webext, ext, path, &hl) : NULL;
            if (html == NULL) {
                set_cache(w, NULL, 0, NULL);
                browser_set_page(&w->bs, NULL, "No installed extension has this page.", 1);
                return;
            }
            char top[SF_MAX_URL];
            if (wx_ext_canonical(url, top, sizeof top) != 0) { free(html); return; }
            set_cache(w, html, hl, top);
            browser_set_url_bar(&w->bs, top);
            render_current_ex(w, 1);
            return;
        }
        if (url_is_extension(url) || strncmp(url, "chrome-extension:", 17) == 0) {
            browser_set_page(&w->bs, NULL, "Not a valid extension page address.", 1);
            return;
        }
    }

    /* A package on this computer is offered like a downloaded one, and the page stays. */
    if (xi_offer(url, NULL)) {
        const char *file = url_is_file(url) ? url_file_path(url) : url, *why = NULL;
        if (file != NULL && access(file, F_OK) == 0) {
            if (addons_offer_file(w, file, &why)) (void)browser_abort_pending(&w->bs);
            else {
                char msg[240];
                snprintf(msg, sizeof msg, "This extension cannot be installed: %s", why);
                browser_set_page(&w->bs, NULL, msg, 1);
            }
            return;
        }
    }

    /* Local file: synchronous (no network, instant). The page is given a file://
     * origin so its relative references and local images resolve (confined to the
     * document's directory) -- a local page "acts like https" for resolution. */
    clear_doc(w);
    w->scroll = 0.0; w->focused_input = -1;
    w->loading = 0;
    /* A fragment names a place in the document, not part of its path (spec/anchor.md);
     * a file whose name really contains '#' still opens. */
    char doc_url[PATH_MAX + 16];
    const char *path = url_is_file(url) ? url_file_path(url) : url;
    if (path != NULL && strchr(url, '#') != NULL && access(path, F_OK) != 0
        && strcspn(url, "#") < sizeof doc_url) {
        snprintf(doc_url, sizeof doc_url, "%.*s", (int)strcspn(url, "#"), url);
        url = doc_url;
        path = url_is_file(url) ? url_file_path(url) : url;
    }
    size_t html_len = 0;
    char *html = read_file(path, &html_len);
    size_t image_len = 0;
    char *image = html != NULL ? dl_image_page(html, html_len, NULL, path, &image_len) : NULL;
    if (image != NULL) {
        free(html);
        html = image;
        html_len = image_len;
    }
    if (html != NULL && image == NULL && dl_is_text_path(path)) {
        char *page = dl_text_page(html, html_len, path, &html_len);
        free(html);
        html = page;
    }
    if (html == NULL) {
        char msg[256];
        snprintf(msg, sizeof msg, "Cannot read file '%.160s': %s.", path, strerror(errno));
        set_cache(w, NULL, 0, NULL);
        browser_set_page(&w->bs, NULL, msg, 1);
        return;
    }
    char origin[PATH_MAX + 16];
    const char *top = build_file_origin(url, origin, sizeof origin) ? origin : NULL;
    set_cache(w, html, html_len, top); w->cur_inline = 1;   /* a file has no response headers */
    remember_visit(w, url);  /* local pages count as visits too */
    render_current_ex(w, 1); /* a fresh load may honor a JS-requested navigation */
    scroll_to_url_fragment(w);
}

/* --- tabs --- */

/* Parks the active tab's live state into its slot (a shallow move: the slot and the
 * live fields briefly alias the same allocations; the live fields are overwritten
 * by tab_restore before anything is freed). */
void tab_save(browser_window *w) {
    tab_ctx *c = &w->tab_slots[w->active_tab];
    c->bs = w->bs;
    c->doc = w->doc;
    c->caps = w->caps;
    c->scroll = w->scroll;
    c->iscroll = w->iscroll;
    c->config_page = w->config_page;
    c->content_total_h = w->content_total_h;
    c->inputs = w->inputs; c->input_count = w->input_count; c->focused_input = w->focused_input;
    c->images = w->images; c->image_count = w->image_count;
    c->bg_images = w->bg_images; c->bg_image_count = w->bg_image_count;
    c->cur_html = w->cur_html; c->cur_html_len = w->cur_html_len; c->cur_top = w->cur_top;
    c->cur_rpolicy = w->cur_rpolicy;
    c->cur_inline = w->cur_inline;
    c->cur_csp = w->cur_csp;
    c->conn_known = w->conn_known; c->conn_downgrade = w->conn_downgrade;
    memcpy(c->conn_tls, w->conn_tls, sizeof c->conn_tls);
    memcpy(c->conn_group, w->conn_group, sizeof c->conn_group);
    c->loading = w->loading;
    c->asleep = w->asleep;
    c->nav = w->nav;           /* the navigation moves with its tab and keeps loading */
    nt_set_foreground(c->nav, 0);
    c->hover_href = w->hover_href;
    c->hover_cursor = w->hover_cursor;
    /* The page's JS realm moves with its tab (spec/popup_link.md 1): a full move, the window
     * keeps none of it. Its timers freeze (the virtual clock only advances in the foreground). */
    debug_on_screen(w, NULL);
    c->live = w->live;
    memset(&w->live, 0, sizeof w->live);
    w->live.mouse_hover_node = DOM_NODE_NONE;
}

/* Loads the active tab's slot into the live fields (the inverse move). */
void tab_restore(browser_window *w) {
    tab_ctx *c = &w->tab_slots[w->active_tab];
    w->bs = c->bs;
    w->caps = c->caps;
    w->scroll = c->scroll;
    w->iscroll = c->iscroll;
    sms_jump(&w->iscroll_anim, 0.0);
    w->config_page = c->config_page;   /* the panel itself is one per window */
    w->content_total_h = c->content_total_h;
    w->inputs = c->inputs; w->input_count = c->input_count; w->focused_input = c->focused_input;
    w->images = c->images; w->image_count = c->image_count;
    w->bg_images = c->bg_images; w->bg_image_count = c->bg_image_count;
    w->cur_html = c->cur_html; w->cur_html_len = c->cur_html_len; w->cur_top = c->cur_top;
    w->cur_rpolicy = c->cur_rpolicy;
    w->cur_inline = c->cur_inline;
    w->cur_csp = c->cur_csp;
    w->conn_known = c->conn_known; w->conn_downgrade = c->conn_downgrade;
    memcpy(w->conn_tls, c->conn_tls, sizeof w->conn_tls);
    memcpy(w->conn_group, c->conn_group, sizeof w->conn_group);
    w->loading = c->loading;
    w->asleep = c->asleep;
    w->nav = c->nav;
    nt_set_foreground(w->nav, 1);
    w->hover_href = c->hover_href;
    w->hover_cursor = c->hover_cursor;
    w->live = c->live;
    memset(&c->live, 0, sizeof c->live);
    debug_on_screen(w, w->live.tab_worker);
    set_doc(w, c->doc);              /* after its live page: the clock of its animations is there */
}

static void wipe_text(char *s, size_t n) { if (s != NULL) explicit_bzero(s, n); }

/* Closes the page in front: its processes, its document and its pictures. The tab keeps its history and title. */
static void page_sleep(browser_window *w) {
    fetch_job **ready = &w->tab_slots[w->active_tab].ready;
    if (w->config_page != PANEL_NONE || browser_current_url(&w->bs) == NULL) return;
    nav_supersede(w);
    browser_commit_pending(&w->bs);                  /* what was on its way is what comes back */
    fetch_job_free(*ready);
    *ready = NULL;
    drop_repl_worker(w);
    clear_doc(w);
    wipe_text(w->cur_html, w->cur_html_len);
    set_cache(w, NULL, 0, NULL);
    if (w->bs.page_text != NULL) wipe_text(w->bs.page_text, strlen(w->bs.page_text));
    char *title = w->bs.page_title != NULL ? strdup(w->bs.page_title) : NULL;
    browser_set_page(&w->bs, title, "", 0);
    free(title);
    w->loading = 0;
    w->asleep = 1;
}

/* Every page, for a window that is being locked (spec/profile.md 7). */
void tabs_sleep(browser_window *w) {
    const int front = w->active_tab;
    for (int i = 0; i < w->tab_count; ++i) {
        const int at = (front + i) % w->tab_count;
        if (at != w->active_tab) {
            tab_save(w);
            w->active_tab = at;
            tab_restore(w);
        }
        page_sleep(w);
    }
    if (w->active_tab == front) return;
    tab_save(w);
    w->active_tab = front;
    tab_restore(w);
}

/* The tab in front loads again the page the lock closed. */
void tab_wake(browser_window *w) {
    const char *u = w->asleep ? browser_current_url(&w->bs) : NULL;
    w->asleep = 0;
    char *url = u != NULL ? strdup(u) : NULL;
    if (url != NULL) do_load(w, url);
    free(url);
}

/* Frees the LIVE page's owned state (used when closing the foreground tab). */
static void free_live_page(browser_window *w) {
    nav_supersede(w);             /* a closed tab's load stops */
    clear_doc(w);                 /* inputs, images, doc, hover_href */
    free(w->cur_html); w->cur_html = NULL;
    free(w->cur_top);  w->cur_top = NULL;
    free(w->cur_csp);  w->cur_csp = NULL;
    load_requests_reset(w);
    browser_free(&w->bs);
    memset(&w->bs, 0, sizeof w->bs);
}

/* Frees a parked (inactive) tab's owned state. */
void tab_ctx_release(tab_ctx *c) {
    live_release(&c->live);       /* its worker, sockets and frames */
    nt_cancel(c->nav);            /* a closed tab's load stops */
    nt_unref(&c->nav);
    fetch_job_free(c->ready);
    c->ready = NULL;
    if (c->images != NULL) {
        for (size_t i = 0; i < c->image_count; ++i) {
            if (c->images[i].surface != NULL) cairo_surface_destroy(c->images[i].surface);
            free(c->images[i].href);
        }
        free(c->images);
    }
    if (c->bg_images != NULL) {
        for (size_t i = 0; i < c->bg_image_count; ++i) {
            if (c->bg_images[i].surface != NULL) cairo_surface_destroy(c->bg_images[i].surface);
            free(c->bg_images[i].url);
        }
        free(c->bg_images);
    }
    field_states_free(c->inputs, c->input_count);
    if (c->doc != NULL) rd_free(c->doc);
    free(c->cur_html);
    free(c->cur_top);
    free(c->cur_csp);
    browser_free(&c->bs);
    memset(c, 0, sizeof *c);
}

/* The tab just brought to the foreground finished loading while parked: show it now. */
static void tab_show_ready(browser_window *w) {
    fetch_job *ready = w->tab_slots[w->active_tab].ready;
    w->tab_slots[w->active_tab].ready = NULL;
    w->tab_slots[w->active_tab].ready_title[0] = '\0';
    if (ready != NULL) deliver_fetch_result(w, ready);
    fetch_job_free(ready);
}

/* Brings tab idx to the foreground (no network: the cached doc is restored). */
void tab_switch(browser_window *w, int idx) {
    if (idx < 0 || idx >= w->tab_count || idx == w->active_tab) return;
    picker_cancel(w);
    ext_panel_close(w);   /* an action popup belongs to the page it was opened over */
    /* Leaving a tab does NOT abandon its load (spec/nav_token.md): its navigation moves
     * into the slot with its provisional history entry and keeps downloading; a result
     * that lands meanwhile is kept and shown when the tab comes back. */
    tab_save(w);         /* the leaving tab keeps its live worker (spec/popup_link.md 1) */
    w->active_tab = idx;
    tab_restore(w);
    freebug_panes_invalidate(w);
    if (w->freebug != NULL) freebug_redraw(w);
    w->menu_open = 0;
    w->site_panel_open = 0;
    star_close(w);
    fip_close_bar(w);
    w->url_bar_focused = 0;
    const char *u = browser_current_url(&w->bs);
    browser_set_url_bar(&w->bs, (u != NULL) ? u : "");
    tab_show_ready(w);
    tab_wake(w);
    redraw(w);
}

/* Opens a new tab after the active one and loads url (the start page when NULL). A
 * url (a window.open target, already policy-gated by the parent) is a navigation of
 * the new tab: it enters its history and stays in the URL bar. */
void tab_new(browser_window *w, const char *url) { tab_new_as(w, url, 0); }

void tab_new_as(browser_window *w, const char *url, uint32_t uid) {
    picker_cancel(w);
    fip_close_bar(w);
    w->site_panel_open = 0;
    star_close(w);
    if (w->tab_count >= UI_MAX_TABS) {
        browser_set_status(&w->bs, "Tab limit reached.", now_ms());
        redraw(w);
        return;
    }
    tab_save(w);   /* the current tab keeps loading in the background (spec/nav_token.md) */
    w->nav = NULL; /* the new tab has no navigation yet; the slot owns the old one */
    int idx = w->active_tab + 1;
    for (int i = w->tab_count; i > idx; --i) w->tab_slots[i] = w->tab_slots[i - 1];
    memset(&w->tab_slots[idx], 0, sizeof w->tab_slots[idx]); /* drop the stale duplicate */
    w->tab_count++;
    w->active_tab = idx;

    /* Blank live page, then load. */
    drop_repl_worker(w); /* the previous tab's worker/console must not bleed into the new one */
    w->live.uid = uid != 0 ? uid : ++w->next_tab_uid;
    if (w->live.uid == 0) w->live.uid = ++w->next_tab_uid;
    set_doc(w, NULL); w->hover_href = NULL; w->hover_cursor = CSS_CUR_UNSET;
    w->inputs = NULL; w->input_count = 0; w->focused_input = -1;
    w->images = NULL; w->image_count = 0;
    w->bg_images = NULL; w->bg_image_count = 0;
    w->asleep = 0;
    w->cur_html = NULL; w->cur_html_len = 0; w->cur_top = NULL; w->cur_rpolicy = RQM_RP_UNSET; w->cur_inline = 0; w->cur_csp = NULL;
    w->scroll = 0.0; w->content_total_h = 0.0; w->loading = 0;
    w->config_page = PANEL_NONE;
    w->caps = rdp_caps_safe();
    memset(&w->bs, 0, sizeof w->bs);
    if (browser_init(&w->bs) != BROWSER_OK) { browser_set_page(&w->bs, "Freedom", "", 0); }
    if (url != NULL) {
        w->url_bar_focused = 0;
        if (gui_navigate(w, url) == BROWSER_OK) do_load(w, url);
        redraw(w);
        return;
    }
    w->url_bar_focused = 1;
    do_load(w, "docs/index.html");
    browser_url_bar_clear(&w->bs);
    redraw(w);
}

/* Closes tab idx. Never closes the last tab (always keeps one). */

void uitab_close(browser_window *w, int idx) {
    if (w->tab_count <= 1 || idx < 0 || idx >= w->tab_count) return;
    /* Script-opened windows (spec/popup_link.md): the closing tab's links go away and the other
     * side learns it (popup.closed / opener = null), after anything it already posted. Closing the
     * foreground popup returns to its opener, like Firefox with popups in tabs. */
    uint32_t gone_uid = (idx == w->active_tab) ? w->live.uid : w->tab_slots[idx].live.uid;
    mp_gone(&w->ports, gone_uid);
    ext_window_gone(w, gone_uid);
    wst_drop_scope(w->session_store, gone_uid);
    uint32_t back_to = 0;
    if (idx == w->active_tab) (void)pl_opener_of(&w->popups, gone_uid, &back_to, NULL);
    {
        pl_note notes[PL_MAX_LINKS];
        size_t nn = pl_gone(&w->popups, gone_uid, notes, PL_MAX_LINKS);
        for (size_t i = 0; i < nn; ++i)
            win_enqueue(w, WIN_ACT_EVENT, notes[i].dest, TAB_WSE_WIN_CLOSED, notes[i].id, NULL, 0);
    }
    {
        const char *u = browser_current_url(idx == w->active_tab ? &w->bs : &w->tab_slots[idx].bs);
        if (u != NULL) (void)browser_closed_push(&w->closed_tabs, u);
    }
    if (idx == w->active_tab) fip_close_bar(w);

    if (idx == w->active_tab) {
        /* The active tab may have a fetch in flight; abandon it so its result is not
         * later painted onto whichever tab becomes active. Closing a BACKGROUND tab
         * leaves the active tab's load untouched (its generation still matches). */
        w->net_gen++;
        drop_repl_worker(w); /* the active page is going away; rebind on next eval */
        live_release(&w->live);
        free_live_page(w);   /* cancels its navigation */
        w->tab_slots[idx].nav = NULL;   /* the slot held a stale alias of the live one */
        w->tab_slots[idx].ready = NULL;
    } else {
        tab_ctx_release(&w->tab_slots[idx]);
    }
    for (int i = idx; i < w->tab_count - 1; ++i) w->tab_slots[i] = w->tab_slots[i + 1];
    memset(&w->tab_slots[w->tab_count - 1], 0, sizeof w->tab_slots[0]);
    w->tab_count--;

    if (idx == w->active_tab) {
        if (w->active_tab >= w->tab_count) w->active_tab = w->tab_count - 1;
        tab_restore(w);
            const char *u = browser_current_url(&w->bs);
        browser_set_url_bar(&w->bs, (u != NULL) ? u : "");
        w->menu_open = 0; w->url_bar_focused = 0;
        tab_show_ready(w);
        tab_wake(w);
    } else if (idx < w->active_tab) {
        w->active_tab--;
    }
    if (back_to != 0) {
        int b = tab_index_of_uid(w, back_to);
        if (b >= 0 && b != w->active_tab) tab_switch(w, b);
    }
    redraw(w);
}

/* The chrome geometry for the window as it is now (spec/chrome_layout.md). */
chl_layout chrome_of(const browser_window *w) {
    chl_layout l;
    int n = (w->tab_count > 0) ? w->tab_count : 1;
    int a = (w->active_tab >= 0 && w->active_tab < n) ? w->active_tab : 0;
    if (chl_compute((double)w->width, w->use_csd, n, a, &l) != CHL_OK)
        (void)chl_compute((double)w->width, w->use_csd, 1, 0, &l);
    chl_set_actions(&l, ext_action_count(w));
    chl_set_offer(&l, addons_store_state(w) != 0);
    if (chrome_hidden(w)) chl_hide(&l);
    return l;
}

/* Moves tab `from` to slot `to`; the others shift (chl_move_index is the one remapping). The
 * live tab's fields stay in the window: only the parked slots and the active index move. */
void tab_move(browser_window *w, int from, int to) {
    if (from < 0 || to < 0 || from >= w->tab_count || to >= w->tab_count || from == to) return;
    tab_ctx moving = w->tab_slots[from];
    if (from < to)
        memmove(&w->tab_slots[from], &w->tab_slots[from + 1], (size_t)(to - from) * sizeof moving);
    else
        memmove(&w->tab_slots[to + 1], &w->tab_slots[to], (size_t)(from - to) * sizeof moving);
    w->tab_slots[to] = moving;
    w->active_tab = chl_move_index(w->active_tab, from, to);
}

/* Pointer motion with a tab pressed: past the threshold the tab follows the pointer,
 * swapping slots as it crosses its neighbours (spec/chrome_layout.md). */
void tab_drag_motion(browser_window *w) {
    if (!w->tab_dragging) {
        if (fabs(w->ptr_x - w->tab_press_x) < CHL_DRAG_THRESHOLD) return;
        w->tab_dragging = 1;
    }
    chl_layout cl = chrome_of(w);
    int to = chl_tab_drop_index(&cl, w->ptr_x);
    if (to < 0 || to == w->active_tab) return;
    tab_move(w, w->active_tab, to);
    w->tab_press = w->active_tab;
    redraw(w);
}

/* Title shown on a tab: the page title, else the URL, else a placeholder. */
const char *tab_title(const browser_window *w, int i, char *buf, size_t cap) {
    const browser_state *bs = (i == w->active_tab) ? &w->bs : &w->tab_slots[i].bs;
    if (bs->page_title != NULL && bs->page_title[0] != '\0') return bs->page_title;
    /* Loaded while parked: its title shows before the page is laid out on return. */
    if (i != w->active_tab && w->tab_slots[i].ready != NULL && w->tab_slots[i].ready_title[0] != '\0')
        return w->tab_slots[i].ready_title;
    /* No <title>: the file's name, or the URL without its scheme (Firefox). */
    const char *u = browser_current_url(bs);
    if (u != NULL && u[0] != '\0') {
        chl_tab_fallback_title(u, buf, cap);
        if (buf[0] != '\0') return buf;
    }
    if (bs->url_bar[0] != '\0') return bs->url_bar;
    return "New tab";
}

/* --- painting --- */

/* Top of the tab strip: directly under the client-side titlebar (or at the surface
 * top under server-side decorations). */
static double tabbar_top(const browser_window *w) {
    (void)w;
    return 0.0;
}

/* Top of the toolbar: under the tab strip, which is always reserved. The whole
 * content area derives from this, so adding the strip reflows everything below it. */
double toolbar_top(const browser_window *w) {
    if (chrome_hidden(w)) return -(double)UI_TOOLBAR_H;        /* the page starts at the window's edge */
    return tabbar_top(w) + CHL_TABBAR_H;
}

void content_geometry(const browser_window *w, double *top, double *height) {
    double t = w->fullscreen ? 0.0 : toolbar_top(w) + UI_TOOLBAR_H;   /* a revealed chrome lies over the page */
    /* The viewport reaches the window's bottom edge, as the page is painted there: only the
     * plain-text viewer keeps the theme's breathing room. Subtracting it for a document left
     * its last 40 px painted but dead to the pointer and put `bottom:0` 40 px above the edge. */
    double h = (double)w->height - t - 2.0 * page_gutter(w);
    if (w->fip_open) h -= CHL_FIND_H;      /* the find bar takes the bottom of the viewport */
    if (h < 1.0) h = 1.0;
    *top = t;
    *height = h;
}

/* Width available to page content: the window width minus the left/right margins
 * and the always-reserved scrollbar gutter. The single source of truth shared by
 * the painter and the click/link hit-tests so the laid-out lines and the hit
 * geometry cannot drift. */
/* Horizontal page margin (left edge to content, and symmetric right gutter). Equals
 * the base content_margin, except in distraction-free mode it widens to center the
 * content in a fixed reading column (UI_READER_COLUMN_W). This is HORIZONTAL only --
 * the vertical margin stays w->theme.content_margin (see content_geometry), so reader
 * centering never shrinks the vertical viewport. */
/* A rendered document gets no chrome gutter: its margin is the <body>'s -- the
 * author's, or the UA 8px carried as root insets (rd_doc.root_m, laid out by
 * layout_doc) -- exactly as in Firefox, where the two used to stack. Only the
 * plain-text viewer (no document) keeps the theme's breathing room. side is
 * 1 = right, 3 = left (rd_doc.root_m order). */
double page_gutter(const browser_window *w) {
    return (w->doc != NULL || w->config_page) ? 0.0 : w->theme.content_margin;
}

static double page_side(const browser_window *w, int side) {
    return (w->doc != NULL) ? (double)w->doc->root_m[side] : w->theme.content_margin;
}

double content_margin_x(const browser_window *w) {
    double m = page_side(w, 3);
    if (w->reader) {
        double avail = (double)w->width;
        double margin = (avail - UI_READER_COLUMN_W) / 2.0;
        if (margin > m) m = margin;
    }
    return m;
}

/* Left + right page margins (reader centering is symmetric). */
static double content_margins_x(const browser_window *w) {
    double l = content_margin_x(w);
    return w->reader ? 2.0 * l : l + page_side(w, 1);
}

double root_cap(const rd_doc *doc) {
    double cap = (double)(doc->html_max_width - doc->root_m[1] - doc->root_m[3]);
    return (cap < 1.0) ? 1.0 : cap;
}

double content_width(const browser_window *w) {
    double cw = (double)w->width - content_margins_x(w);
    if (cw < 1.0) cw = 1.0;
    if (w->doc != NULL && w->doc->html_max_width > 0) {
        double cap = root_cap(w->doc);
        if (cap < cw) cw = cap;
    }
    return cw;
}

double html_center_offset(const browser_window *w) {
    if (w->doc == NULL || !w->doc->html_center || w->doc->html_max_width <= 0)
        return 0.0;
    double avail = (double)w->width - content_margins_x(w);
    if (avail < 1.0) return 0.0;
    double cap = root_cap(w->doc);
    if (cap >= avail) return 0.0;
    return (avail - cap) / 2.0;
}

double content_left(const browser_window *w) {
    return content_margin_x(w) + html_center_offset(w);
}

/* Geometry of the vertical scrollbar in surface coordinates, plus the current
 * thumb position. Returns 0 (and leaves outputs untouched) when the content fits
 * and no scrollbar is needed. content_total_h is the height cached by the last
 * paint; the track spans the content area down to the bottom edge. */
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y,
                             double *track_h, double *thumb_y, double *thumb_h) {
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    double total = w->content_total_h;
    if (content_h <= 0.0 || total <= content_h) return 0;

    double trh = (double)w->height - content_top;
    if (trh < 1.0) trh = 1.0;
    double thh = trh * (content_h / total);
    if (thh < UI_SCROLLBAR_MIN) thh = UI_SCROLLBAR_MIN;
    if (thh > trh) thh = trh;

    double max_scroll = total - content_h;
    double frac = (max_scroll > 0.0) ? (w->scroll / max_scroll) : 0.0;
    if (frac < 0.0) frac = 0.0;
    if (frac > 1.0) frac = 1.0;

    *track_x = (double)w->width - UI_SCROLLBAR_W;
    *track_y = content_top;
    *track_h = trh;
    *thumb_h = thh;
    *thumb_y = content_top + frac * (trh - thh);
    return 1;
}

/* Maps the current pointer Y (less the grab offset) to a scroll offset while the
 * thumb is being dragged, then repaints. No-op when there is no scrollbar. */
void scrollbar_drag_to(browser_window *w) {
    double tx, ty, trh, thy, thh;
    if (!scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)) return;
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    double max_scroll = w->content_total_h - content_h;
    if (max_scroll < 0.0) max_scroll = 0.0;
    double travel = trh - thh;
    double frac = (travel > 0.0) ? ((w->ptr_y - w->scroll_grab_dy) - ty) / travel : 0.0;
    if (frac < 0.0) frac = 0.0;
    if (frac > 1.0) frac = 1.0;
    w->scroll = frac * max_scroll;
    redraw(w);
}

/* The pointer is on the strip the scrollbar takes when it opens. */
int scrollbar_hot(const browser_window *w) {
    double tx, ty, trh, thy, thh;
    if (!scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)) return 0;
    return w->dragging_scroll || (w->ptr_x >= tx && w->ptr_x <= tx + UI_SCROLLBAR_W && w->ptr_y >= ty && w->ptr_y <= ty + trh);
}

/* Over the page, taking no width from it (as Firefox does here): a thin mark of where one is, which
 * opens into a track and a thumb under the pointer. */
void draw_scrollbar(cairo_t *cr, browser_window *w) {
    double tx, ty, trh, thy, thh;
    w->scroll_hot = 0;
    if (!scrollbar_metrics(w, &tx, &ty, &trh, &thy, &thh)) return;
    const ui_theme *th = &w->theme;
    w->scroll_hot = scrollbar_hot(w);
    double wide = w->scroll_hot ? UI_SCROLLBAR_W - 2.0 * UI_SCROLLBAR_PAD : UI_SCROLLBAR_THIN;
    if (w->scroll_hot) {
        cairo_set_source_rgba(cr, th->scrollbar_track.r, th->scrollbar_track.g, th->scrollbar_track.b, 0.85);
        cairo_rectangle(cr, tx, ty, UI_SCROLLBAR_W, trh);
        cairo_fill(cr);
    }
    ui_rgb c = w->scroll_hot ? th->scrollbar_thumb_hot : th->scrollbar_thumb;
    double x = tx + UI_SCROLLBAR_W - UI_SCROLLBAR_PAD - wide, y = thy + UI_SCROLLBAR_PAD, h = thh - 2.0 * UI_SCROLLBAR_PAD, r = wide / 2.0;
    cairo_new_sub_path(cr);
    cairo_arc(cr, x + r, y + r, r, M_PI, 2.0 * M_PI);
    cairo_arc(cr, x + r, y + h - r, r, 0.0, M_PI);
    cairo_close_path(cr);
    cairo_set_source_rgba(cr, c.r, c.g, c.b, w->scroll_hot ? 1.0 : 0.7);
    cairo_fill(cr);
}

/* Interactive-resize edge for a pointer near the window border (CSD only). Returns
 * an xdg_toplevel resize edge, or 0 (NONE) away from the edges. The top edge is
 * excluded: it belongs to the titlebar (move / window buttons). */
uint32_t resize_edge_at(const browser_window *w, double x, double y) {
    double m = UI_RESIZE_MARGIN;
    int left   = x < m;
    int right  = x > (double)w->width - m;
    int bottom = y > (double)w->height - m;
    /* The side edges live in the page margins; keep them out of the titlebar and
     * toolbar rows so the chrome buttons stay clickable. */
    if (y < toolbar_top(w) + UI_TOOLBAR_H) { left = 0; right = 0; }
    if (bottom && left)  return XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_LEFT;
    if (bottom && right) return XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM_RIGHT;
    if (bottom) return XDG_TOPLEVEL_RESIZE_EDGE_BOTTOM;
    if (left)   return XDG_TOPLEVEL_RESIZE_EDGE_LEFT;
    if (right)  return XDG_TOPLEVEL_RESIZE_EDGE_RIGHT;
    return XDG_TOPLEVEL_RESIZE_EDGE_NONE;
}

/* The chrome part under (px, py), packed with its tab (ui_hot). Shared by the hover
 * highlight and the cursor shape so they cannot drift from the click hit-test. */
ui_hot chrome_hot_at(const browser_window *w, double px, double py) {
    chl_layout l = chrome_of(w);
    int ti = -1;
    chl_part part = chl_hit(&l, px, py, &ti);
    if (part == CHL_PART_STAR && !bookmark_star_state(w)) part = CHL_PART_URL; /* hidden star */
    if (part == CHL_PART_CONTENT || part == CHL_PART_DRAG) return UI_HOT_NONE;
    if (w->menu_open && part != CHL_PART_MENU) return UI_HOT_NONE;
    return (ui_hot)(((ti + 1) << 8) | (int)part);
}

/* A hovered chrome part is "actionable" (gets the hand cursor) when clicking it would
 * do something: Back/Forward only when there is history. */
int hot_actionable(const browser_window *w, ui_hot hot) {
    switch (UI_HOT_PART(hot)) {
        case CHL_PART_BACK: return browser_can_back(&w->bs);
        case CHL_PART_FWD:  return browser_can_forward(&w->bs);
        case CHL_PART_NONE: case CHL_PART_URL: case CHL_PART_DRAG: case CHL_PART_CONTENT:
            return 0;
        default: return 1;
    }
}

/* The application menu's geometry (spec/app_menu.md): one am_layout for the painter,
 * the pointer and the keyboard, right-aligned under the menu button. */
am_layout menu_layout_of(const browser_window *w) {
    chl_layout l = chrome_of(w);
    double top = l.menu.y + l.menu.h;
    am_layout m;
    am_compute(l.menu.x + l.menu.w, top, (double)w->height - top - AM_GAP_Y, &m);
    return m;
}
