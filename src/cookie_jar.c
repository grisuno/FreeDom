#define _POSIX_C_SOURCE 200809L

#include "cookie_jar.h"

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>

#include "request_policy.h"
#include "secure_fetch.h"
#include "url.h"

/* --- ephemeral cookie jars (in-memory, zero persistence, Zero Knowledge) --- */

/* One share -- cookies and resolved names -- per site in the address bar (spec/cookie.md 4). */
#define CJ_JARS_MAX 512u
#define CJ_MARKS_MAX 2048u
typedef struct jar_mark { char *key; ck_samesite mode; } jar_mark;     /* a cookie with SameSite: libcurl forgets it */
typedef struct cj_jar {
    char      site[CJ_SITE_MAX];
    CURLSH   *share;
    uint64_t  used;
    jar_mark *mark;
    size_t    nmark, next;               /* next: the one replaced when full */
} cj_jar;
static cj_jar          cj_jars[CJ_JARS_MAX];      /* under cj_jars_mu */
static size_t          cj_jars_n;
static uint64_t        cj_jars_clock;
static pthread_mutex_t cj_jars_mu = PTHREAD_MUTEX_INITIALIZER;
/* One mutex PER shared data kind: libcurl may take the resolver lock while a cookie
 * operation is in flight on another handle, and a single non-recursive mutex would deadlock. */
static pthread_mutex_t cj_share_locks[CURL_LOCK_DATA_LAST] = {
    [0 ... CURL_LOCK_DATA_LAST - 1] = PTHREAD_MUTEX_INITIALIZER
};

static void cj_share_lock(CURL *handle, curl_lock_data data,
                          curl_lock_access access, void *userptr) {
    (void)handle; (void)access; (void)userptr;
    if ((int)data >= 0 && data < CURL_LOCK_DATA_LAST) pthread_mutex_lock(&cj_share_locks[data]);
}

static void cj_share_unlock(CURL *handle, curl_lock_data data, void *userptr) {
    (void)handle; (void)userptr;
    if ((int)data >= 0 && data < CURL_LOCK_DATA_LAST) pthread_mutex_unlock(&cj_share_locks[data]);
}

/* Extracts host + path from a validated https url into caller buffers (path defaults
 * to "/"). Returns 0 on success, -1 on failure. */
int cj_url_parts(const char *url, char *host, size_t hostsz,
                            char *path, size_t pathsz) {
    url_parts p;
    if (url_split(url, &p) != URL_OK || p.hostname_len == 0
        || p.hostname_len >= hostsz) return -1;
    memcpy(host, p.hostname, p.hostname_len); host[p.hostname_len] = '\0';
    if (p.pathname_len == 0 || pathsz < 2) {
        if (pathsz >= 2) { path[0] = '/'; path[1] = '\0'; }
    } else {
        size_t pl = (p.pathname_len < pathsz - 1) ? p.pathname_len : pathsz - 1;
        memcpy(path, p.pathname, pl); path[pl] = '\0';
    }
    return 0;
}

/* The site whose jar a request uses: the page in the address bar's, or its own when it is that page. */
void cj_site(const char *url, const char *top, char out[CJ_SITE_MAX]) {
    char host[CJ_SITE_MAX], path[8];
    int ok = cj_url_parts(top != NULL ? top : url, host, sizeof host, path, sizeof path) == 0;
    if (!ok) memcpy(host, "-", 2);                /* a local file: no site is called that */
    for (char *c = host; *c != '\0'; ++c) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32);
    int ip = strchr(host, ':') != NULL || strspn(host, "0123456789.") == strlen(host);
    if (ip || rp_site_of(host, out, CJ_SITE_MAX) != 0) memcpy(out, host, sizeof host);
}

static CURLSH *share_new(void) {
    CURLSH *sh = curl_share_init();
    if (sh == NULL) return NULL;
    curl_share_setopt(sh, CURLSHOPT_SHARE, CURL_LOCK_DATA_COOKIE);
    /* One resolver cache for the handles of a site: strace showed ~10 connect() calls per fetch
     * (DNS retries + happy-eyeballs) because every handle resolved from scratch. */
    curl_share_setopt(sh, CURLSHOPT_SHARE, CURL_LOCK_DATA_DNS);
    curl_share_setopt(sh, CURLSHOPT_LOCKFUNC, cj_share_lock);
    curl_share_setopt(sh, CURLSHOPT_UNLOCKFUNC, cj_share_unlock);
    return sh;
}

static void marks_drop(cj_jar *j) {
    for (size_t i = 0; i < j->nmark; ++i) free(j->mark[i].key);
    free(j->mark);
    j->mark = NULL;
    j->nmark = j->next = 0;
}

/* A slot for a new jar: a free one, else that of the site used longest ago with no request running. */
static cj_jar *jar_slot(void) {
    if (cj_jars_n < CJ_JARS_MAX) return &cj_jars[cj_jars_n];
    cj_jar *old = NULL;
    for (size_t tries = 0; tries < 8; ++tries) {
        cj_jar *next = NULL;
        for (size_t i = 0; i < cj_jars_n; ++i)
            if ((old == NULL || cj_jars[i].used > old->used) && (next == NULL || cj_jars[i].used < next->used)) next = &cj_jars[i];
        if (next == NULL) return NULL;
        if (curl_share_cleanup(next->share) == CURLSHE_OK) { marks_drop(next); return next; }
        old = next;
    }
    return NULL;
}

/* The jar of a site, made when there is none; NULL on OOM. Under cj_jars_mu. */
static cj_jar *jar_of(const char *site) {
    for (size_t i = 0; i < cj_jars_n; ++i)
        if (strcmp(cj_jars[i].site, site) == 0) { cj_jars[i].used = ++cj_jars_clock; return &cj_jars[i]; }
    CURLSH *sh = share_new();
    cj_jar *j = sh != NULL ? jar_slot() : NULL;
    if (j == NULL) { if (sh != NULL) curl_share_cleanup(sh); return NULL; }
    if (j == &cj_jars[cj_jars_n]) ++cj_jars_n;
    j->share = sh;
    j->used = ++cj_jars_clock;
    memcpy(j->site, site, strlen(site) + 1);
    return j;
}

/* Attached under the lock: a jar in use is never dropped. */
static int jar_attach(CURL *h, const char *site) {
    pthread_mutex_lock(&cj_jars_mu);
    cj_jar *j = jar_of(site);
    int rc = j != NULL && curl_easy_setopt(h, CURLOPT_SHARE, j->share) == CURLE_OK ? 0 : -1;
    pthread_mutex_unlock(&cj_jars_mu);
    return rc;
}

/* What names a cookie in its jar. The jar drops a path's last '/'. 0, or -1 when it does not fit. */
static int mark_key(const ck_cookie *c, char *out, size_t cap) {
    size_t pn = c->path.n;
    if (pn > 1 && c->path.p[pn - 1] == '/') --pn;
    int n = snprintf(out, cap, "%.*s\t%.*s\t%.*s", (int)c->domain.n, c->domain.p, (int)pn, c->path.p, (int)c->name.n, c->name.p);
    if (n < 0 || (size_t)n >= cap) return -1;
    for (size_t i = 0; i < c->domain.n; ++i) if (out[i] >= 'A' && out[i] <= 'Z') out[i] = (char)(out[i] + 32);
    return 0;
}

static jar_mark *mark_find(cj_jar *j, const char *key) {
    for (size_t i = 0; i < j->nmark; ++i) if (strcmp(j->mark[i].key, key) == 0) return &j->mark[i];
    return NULL;
}

static ck_samesite mark_of(const char *site, const ck_cookie *c) {
    char key[CK_MAX_LINE];
    if (mark_key(c, key, sizeof key) != 0) return CK_SS_NONE;
    pthread_mutex_lock(&cj_jars_mu);
    cj_jar *j = jar_of(site);
    const jar_mark *m = j != NULL ? mark_find(j, key) : NULL;
    ck_samesite mode = m != NULL ? m->mode : CK_SS_NONE;
    pthread_mutex_unlock(&cj_jars_mu);
    return mode;
}

static void mark_set(const char *site, const ck_cookie *c) {
    char key[CK_MAX_LINE];
    if (mark_key(c, key, sizeof key) != 0) return;
    pthread_mutex_lock(&cj_jars_mu);
    cj_jar *j = jar_of(site);
    jar_mark *m = j != NULL ? mark_find(j, key) : NULL;
    if (m != NULL) m->mode = (ck_samesite)c->same_site;
    else if (j != NULL && c->same_site != CK_SS_NONE) {
        if (j->mark == NULL) j->mark = (jar_mark *)calloc(CJ_MARKS_MAX, sizeof *j->mark);
        char *own = j->mark != NULL ? strdup(key) : NULL;
        if (own != NULL) {
            m = j->nmark < CJ_MARKS_MAX ? &j->mark[j->nmark++] : &j->mark[j->next++ % CJ_MARKS_MAX];
            free(m->key);
            *m = (jar_mark){ own, (ck_samesite)c->same_site };
        }
    }
    pthread_mutex_unlock(&cj_jars_mu);
}

static CURL *jar_open(const char *site) {
    CURL *h = curl_easy_init();
    if (h == NULL) return NULL;
    if (jar_attach(h, site) != 0) { curl_easy_cleanup(h); return NULL; }
    curl_easy_setopt(h, CURLOPT_COOKIEFILE, "");
    return h;
}

static char **jar_lines(const char *site, size_t *n) {
    *n = 0;
    CURL *h = jar_open(site);
    if (h == NULL) return NULL;
    struct curl_slist *list = NULL;
    curl_easy_getinfo(h, CURLINFO_COOKIELIST, &list);
    size_t k = 0;
    for (struct curl_slist *c = list; c != NULL; c = c->next) ++k;
    char **v = k > 0 ? (char **)calloc(k, sizeof *v) : NULL;
    for (struct curl_slist *c = list; v != NULL && c != NULL; c = c->next)
        if ((v[*n] = strdup(c->data)) != NULL) ++*n;
    curl_slist_free_all(list);
    curl_easy_cleanup(h);
    return v;
}

static void lines_free(char **v, size_t n) {
    for (size_t i = 0; v != NULL && i < n; ++i) free(v[i]);
    free(v);
}

static int jar_put(const char *site, const char *line) {
    CURL *h = jar_open(site);
    if (h == NULL) return -1;
    CURLcode rc = curl_easy_setopt(h, CURLOPT_COOKIELIST, line);
    curl_easy_cleanup(h);
    return rc == CURLE_OK ? 0 : -1;
}

int sf_cookie_store(const char *line) {
    ck_cookie c;
    char url[CK_MAX_ATTR + 16], site[CJ_SITE_MAX];
    if (ck_parse_line(line, &c) != 0 || c.domain.n > CK_MAX_ATTR) return -1;
    snprintf(url, sizeof url, "https://%.*s/", (int)c.domain.n, c.domain.p);
    cj_site(url, NULL, site);
    return jar_put(site, line);
}

/* The lines a request may carry; *held: some that apply to host and path may not go. */
static char **jar_lines_for(const char *site, ck_samesite may, size_t *n, int *held) {
    char **v = jar_lines(site, n);
    size_t k = 0;
    if (may == CK_SS_STRICT) return v;
    for (size_t i = 0; i < *n; ++i) {
        ck_cookie c;
        if (ck_parse_line(v[i], &c) == 0 && mark_of(site, &c) > may) {
            if (held != NULL) *held = 1;
            free(v[i]);
        } else v[k++] = v[i];
    }
    *n = k;
    return v;
}

ck_samesite cj_may_send(const char *url, const char *top, const char *asker, const char *nav_from, const char *method) {
    char own[CJ_SITE_MAX], jar[CJ_SITE_MAX], from[CJ_SITE_MAX];
    cj_site(url, NULL, own);
    cj_site(url, top, jar);
    if (asker != NULL || top != NULL) {          /* part of a page: all three of one site, or it is a third party's */
        cj_site(url, asker != NULL ? asker : top, from);
        return strcmp(own, jar) == 0 && strcmp(from, jar) == 0 ? CK_SS_STRICT : CK_SS_NONE;
    }
    if (nav_from == NULL) return CK_SS_STRICT;
    cj_site(nav_from, NULL, from);
    if (strcmp(from, own) == 0) return CK_SS_STRICT;
    return method != NULL && (strcmp(method, "GET") == 0 || strcmp(method, "HEAD") == 0) ? CK_SS_LAX : CK_SS_NONE;
}

int cj_foreign(const char *url, const char *top, const char *asker, int alone) {
    char own[CJ_SITE_MAX], jar[CJ_SITE_MAX], from[CJ_SITE_MAX];
    if (top == NULL) return alone;
    cj_site(url, NULL, own);
    cj_site(url, top, jar);
    if (strcmp(own, jar) != 0) return 0;
    if (alone || asker == NULL) return alone;
    cj_site(asker, NULL, from);
    return strcmp(from, jar) != 0;
}

int cj_attach(CURL *h, const char *jar, const char *url, ck_samesite may) {
    char host[256], path[8];
    int held = 0;
    size_t n = 0;
    if (cj_url_parts(url, host, sizeof host, path, sizeof path) != 0) return CJ_NONE;
    char **v = may != CK_SS_STRICT ? jar_lines_for(jar, may, &n, &held) : NULL;
    int how = held ? CJ_COPY : jar_attach(h, jar) == 0 ? CJ_SHARED : CJ_NONE;
    if (held) curl_easy_setopt(h, CURLOPT_COOKIEFILE, "");
    for (size_t i = 0; held && i < n; ++i) curl_easy_setopt(h, CURLOPT_COOKIELIST, v[i]);
    lines_free(v, n);
    return how;
}

void cj_take(const char *jar, const char *url, const char *set_cookies, int how) {
    char host[256], path[2048], line[CK_MAX_LINE], *own = set_cookies != NULL ? strdup(set_cookies) : NULL, *save = NULL;
    if (own == NULL || how == CJ_NONE || cj_url_parts(url, host, sizeof host, path, sizeof path) != 0) { free(own); return; }
    for (char *l = strtok_r(own, "\n", &save); l != NULL; l = strtok_r(NULL, "\n", &save)) {
        ck_cookie c;
        if (ck_from_response(l, host, path, (long long)time(NULL), &c) != 0) continue;
        mark_set(jar, &c);                       /* before the cookie, when it is this one that puts it */
        if (how == CJ_COPY && ck_line(&c, line, sizeof line) > 0) (void)jar_put(jar, line);
    }
    free(own);
}

/* Every cookie of the site of url in one jar, whatever its host below it, path or HttpOnly. */
void cj_forget(const char *jar, const char *url) {
    char site[CJ_SITE_MAX], of[CJ_SITE_MAX], dom[CK_MAX_ATTR + 16], line[CK_MAX_LINE];
    size_t n = 0;
    cj_site(url, NULL, site);
    char **v = jar_lines(jar, &n);
    for (size_t i = 0; i < n; ++i) {
        ck_cookie c;
        if (ck_parse_line(v[i], &c) != 0 || c.domain.n > CK_MAX_ATTR) continue;
        snprintf(dom, sizeof dom, "https://%.*s/", (int)c.domain.n, c.domain.p);
        cj_site(dom, NULL, of);
        if (strcmp(of, site) != 0) continue;
        c.expires = 1;                    /* the jar drops one that is over */
        if (ck_line(&c, line, sizeof line) > 0) (void)jar_put(jar, line);
    }
    lines_free(v, n);
}

char *cj_cookies(const char *site, const char *url, int http_only, ck_samesite may) {
    char host[256], path[2048];
    if (url == NULL || cj_url_parts(url, host, sizeof host, path, sizeof path) != 0) return NULL;
    size_t n = 0;
    char **v = jar_lines_for(site, may, &n, NULL);
    char *s = ck_document((const char *const *)v, n, host, path, (long long)time(NULL), http_only);
    lines_free(v, n);
    return s;
}

size_t sf_cookie_sent_for(const char *url, const char *top, char *out, size_t outsz) {
    if (out == NULL || outsz == 0) return 0;
    out[0] = '\0';
    char site[CJ_SITE_MAX];
    if (url == NULL) return 0;
    cj_site(url, top, site);
    char *s = cj_cookies(site, url, 1, cj_may_send(url, top, NULL, NULL, "GET"));
    size_t n = s != NULL ? strlen(s) : 0;
    if (n > 0 && n < outsz) memcpy(out, s, n + 1);
    else n = 0;
    free(s);
    return n;
}

char *sf_document_cookie(const char *url, const char *top, const char *set) {
    char host[256], path[2048], site[CJ_SITE_MAX];
    ck_cookie c, old;
    if (url == NULL || cj_url_parts(url, host, sizeof host, path, sizeof path) != 0) return NULL;
    cj_site(url, top, site);
    if (set != NULL && ck_from_script(set, host, path, (long long)time(NULL), &c) == 0) {
        char line[CK_MAX_LINE];
        size_t n = 0;
        char **v = jar_lines(site, &n);
        int taken = 0;
        for (size_t i = 0; i < n && !taken; ++i) taken = ck_parse_line(v[i], &old) == 0 && ck_shadowed(&c, &old);
        lines_free(v, n);
        if (!taken && ck_line(&c, line, sizeof line) > 0) {
            mark_set(site, &c);
            (void)jar_put(site, line);
        }
    }
    return cj_cookies(site, url, 0, cj_may_send(url, top, NULL, NULL, "GET"));
}

