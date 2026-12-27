/*
 * bui_sites — the user's site lists in the window: which sites are trusted, may run JavaScript or
 * are blocked. Where they are kept is site_lists' business (spec/site_lists.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

#define FAVORITES_MAX (1u << 20)

/* Host filter: the lists of the search path (host_conf) and those of the profile. NULL only on OOM
 * (hb_check then allows every host). */
static hb_set *build_host_filter(const browser_window *w) {
    hcf_dirs dirs;
    hcf_search_dirs_from_env(&dirs);
    hb_set *s = hcf_load_filter(&dirs);
    slt_load(&w->sites, SLT_BLOCK, s, HB_LIST_BLOCK);
    slt_load(&w->sites, SLT_ALLOW, s, HB_LIST_ALLOW);
    hb_refuse_google(s, w->prefs.refuse_google);
    return s;
}

/* The JavaScript list. NULL on OOM: no host is on it, so no page runs JS (fail closed). */
static hb_set *build_js_filter(const browser_window *w) {
    hcf_dirs dirs;
    hcf_search_dirs_from_env(&dirs);
    hb_set *s = hcf_load_allowlist(&dirs, "js.conf");
    slt_load(&w->sites, SLT_JS, s, HB_LIST_ALLOW);
    return s;
}

static const profile_ctx *saving_profile(const browser_window *w) { return w->profile_rw ? &w->profile : NULL; }

void sites_start(browser_window *w) {
    char dir[PATH_MAX];
    if (slt_open(&w->sites, freedom_write_dir(dir, sizeof dir) == 0 ? dir : "", saving_profile(w)) != 0) w->running = 0;
    w->hosts = build_host_filter(w);
    w->js_hosts = build_js_filter(w);
    load_favorites(w);
}

static void reload_host_list(browser_window *w, int sel) {
    net_ctx_lock(w);   /* the live page's deferred requests read the lists (gui_async_fetch) */
    if (sel == HOSTLIST_JS) {
        hb_free(w->js_hosts);
        w->js_hosts = build_js_filter(w);
    } else {
        hb_free(w->hosts);
        w->hosts = build_host_filter(w);
    }
    net_ctx_unlock(w);
    if (sel == HOSTLIST_ALLOW) load_favorites(w);  /* refresh omnibox favorites */
}

int sites_move(browser_window *w, int seal) {
    slt_status r = seal ? slt_seal(&w->sites, saving_profile(w)) : slt_unseal(&w->sites, saving_profile(w));
    reload_host_list(w, HOSTLIST_JS);
    reload_host_list(w, HOSTLIST_ALLOW);
    return r;
}

static int store_edit(browser_window *w, int sel, const char *host, he_edit op) {
    slt_which l = sel == HOSTLIST_JS ? SLT_JS : sel == HOSTLIST_ALLOW ? SLT_ALLOW : SLT_BLOCK;
    slt_status r = slt_edit(&w->sites, saving_profile(w), l, host, op);
    return r == SLT_OK ? LIST_APPENDED : r == SLT_ERR_HOST ? LIST_ERR_HOST : LIST_ERR_WRITE;
}

static int on_list(const browser_window *w, int sel, const char *host) {
    return hb_lists(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, sel == HOSTLIST_BLOCK ? HB_LIST_BLOCK : HB_LIST_ALLOW, host);
}

/* Adds host to one of the lists, or takes it out of it, and reloads the filter. A host a
 * read-only list still carries after that is taken out with "!host" (spec/hostblock.md). */
int host_list_edit(browser_window *w, int sel, const char *host, int add) {
    char line[HE_MAX_HOST + 2];
    if (he_make_line(host, line, sizeof line) != HE_OK) return LIST_ERR_HOST;
    line[strlen(line) - 1] = '\0';                    /* as the lists store it: lowercase */
    if (add && on_list(w, sel, line)) return LIST_DUPLICATE;
    int r = store_edit(w, sel, line, add ? HE_EDIT_ADD : HE_EDIT_DROP);
    if (r != LIST_APPENDED) return r;
    reload_host_list(w, sel);
    if (!add && on_list(w, sel, line)) {
        r = store_edit(w, sel, line, HE_EDIT_OFF);
        reload_host_list(w, sel);
    }
    return r == LIST_APPENDED && on_list(w, sel, line) != add ? LIST_ERR_WRITE : r;   /* another list has the last word */
}

int host_list_ensure(browser_window *w, int sel, const char *host, int *added) {
    if (hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host)) return 0;
    int r = host_list_edit(w, sel, host, 1);
    if (r == LIST_APPENDED) *added = 1;
    return (r == LIST_APPENDED || r == LIST_DUPLICATE) ? 0 : -1;
}

int site_trusted(const browser_window *w, const char *host) {
    return hb_is_allowlisted(w->hosts, host) && hb_is_allowlisted(w->js_hosts, host);
}

/* Takes off a list the entry that covers host: itself or a domain above it. */
static int host_list_uncover(browser_window *w, int sel, const char *host) {
    for (const char *d = host; d != NULL && hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host);) {
        if (hb_lists(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, HB_LIST_ALLOW, d) && host_list_edit(w, sel, d, 0) != LIST_APPENDED)
            return -1;
        d = strchr(d, '.');
        if (d != NULL) ++d;
    }
    return hb_is_allowlisted(sel == HOSTLIST_JS ? w->js_hosts : w->hosts, host) ? -1 : 0;
}

int site_trust(browser_window *w, const char *host, int on) {
    char msg[HE_MAX_HOST + 96];
    int ok, allow_new = 0, js_new = 0;
    if (on) {
        ok = host_list_ensure(w, HOSTLIST_ALLOW, host, &allow_new) == 0 && host_list_ensure(w, HOSTLIST_JS, host, &js_new) == 0;
        if (!ok && allow_new) (void)host_list_edit(w, HOSTLIST_ALLOW, host, 0);
    } else {                                     /* JavaScript first: what is left if the other fails is the lesser grant */
        ok = host_list_uncover(w, HOSTLIST_JS, host) == 0;
        ok = host_list_uncover(w, HOSTLIST_ALLOW, host) == 0 && ok;
    }
    snprintf(msg, sizeof msg, !ok ? "%s: the site lists could not be written." : on ? "%s is a trusted site now."
                                                                                    : "%s is no longer a trusted site.", host);
    browser_set_status(&w->bs, msg, now_ms());
    return ok;
}

int page_listable_host(const browser_window *w, char *host, size_t cap) {
    char line[HE_MAX_HOST + 2];
    return rp_host_of(browser_current_url(&w->bs), host, cap) == 0 && he_make_line(host, line, sizeof line) == HE_OK;
}

/* Commits the queued auto-allow hosts to the trusted list and reloads the filter. GUI thread only, and
 * only where no fetch thread is alive (after the page's image pass). */
void aa_commit(browser_window *w) {
    pthread_mutex_lock(&w->aa_lock);
    size_t n = w->aa_n;
    char batch[AA_QUEUE_MAX][HE_MAX_HOST + 1];
    memcpy(batch, w->aa_host, n * sizeof batch[0]);
    w->aa_n = 0;
    pthread_mutex_unlock(&w->aa_lock);
    if (getenv("FREEDOM_TRACE_FETCH") != NULL && n != 0)
        fprintf(stderr, "aa[commit] %zu queued\n", n);
    if (n == 0) return;
    size_t added = 0;
    char names[200];
    names[0] = '\0';
    for (size_t i = 0; i < n; ++i) {
        if (hb_lists(w->hosts, HB_LIST_ALLOW, batch[i]) || store_edit(w, HOSTLIST_ALLOW, batch[i], HE_EDIT_ADD) != LIST_APPENDED) continue;
        if (added < 3) {
            size_t used = strlen(names);
            size_t space = sizeof names - used;
            int r = snprintf(names + used, space, "%s%.*s", added ? ", " : "",
                             (int)(HE_MAX_HOST), batch[i]);
            if (r < 0 || (size_t)r >= space) names[used] = '\0';   /* does not fit: leave it out */
        }
        ++added;
    }
    if (added == 0) return;
    reload_host_list(w, HOSTLIST_ALLOW);
    char msg[300];
    snprintf(msg, sizeof msg, "Auto-allowed %zu host%s: %s%s", added, added == 1 ? "" : "s",
             names, added > 3 ? ", ..." : "");
    browser_set_status(&w->bs, msg, now_ms());
}

/* Appends the current page's host to one of the user's lists (block/allow/js), then
 * reloads the in-memory filter so it applies. Feedback goes through the status toast. */
int add_current_host_to_list(browser_window *w, int sel) {
    const char *list = (sel == HOSTLIST_BLOCK) ? "blocked" : (sel == HOSTLIST_ALLOW) ? "trusted" : "JavaScript";
    w->menu_open = 0;
    char host[HE_MAX_HOST + 1];
    if (rp_host_of(browser_current_url(&w->bs), host, sizeof host) != 0) {
        browser_set_status(&w->bs, "Cannot edit lists: this page has no host.", now_ms());
        return 0;
    }
    char msg[HE_MAX_HOST + 96];
    int r = host_list_edit(w, sel, host, 1);
    if (r == LIST_DUPLICATE) {
        snprintf(msg, sizeof msg, "%s is already on the %s list.", host, list);
        browser_set_status(&w->bs, msg, now_ms());
        return 0;
    }
    if (r != LIST_APPENDED) {
        browser_set_status(&w->bs,
            r == LIST_ERR_HOST ? "Cannot edit lists: invalid host."
                               : "Cannot edit lists: write failed.", now_ms());
        return 0;
    }
    snprintf(msg, sizeof msg, "Added %s to the %s list%s. Reload to apply.", host, list, w->sites.home == SLT_SESSION ? " for this session" : "");
    browser_set_status(&w->bs, msg, now_ms());
    render_current(w);
    return 1;
}

struct names { char *t; size_t n, cap; };

static int add_name(void *ctx, const char *host) {
    struct names *v = (struct names *)ctx;
    size_t l = strlen(host);
    if (v->n + l + 2 > FAVORITES_MAX) return 1;
    if (v->n + l + 2 > v->cap) {
        size_t cap = (v->cap + l + 2) * 2;
        char *t = (char *)realloc(v->t, cap);
        if (t == NULL) return 1;
        v->t = t;
        v->cap = cap;
    }
    memcpy(v->t + v->n, host, l);
    v->n += l;
    v->t[v->n++] = '\n';
    v->t[v->n] = '\0';
    return 0;
}

/* The trusted sites as one text, for the omnibox to suggest from (he_suggest): the files of the
 * search path and what the profile keeps sealed. On OOM: no suggestions. */
void load_favorites(browser_window *w) {
    struct names n = { NULL, 0, 0 };
    free(w->favorites);
    hb_each(w->hosts, HB_LIST_ALLOW, add_name, &n);
    w->favorites = n.t;
}
