/*
 * bookmark_io (bio_) -- bookmark files of other browsers. Contract: spec/bookmarks.md 3.
 */

#include "bookmark_io.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"

#define RAW_TITLE  4096u                 /* title bytes read before entities are decoded */
#define EPOCH_1601 11644473600LL         /* seconds from 1601 (Chromium) to 1970 */

typedef struct reader {
    bm_tree  *t;
    size_t    skipped;
    bm_status st;                        /* the first error that ends the import */
} reader;

const char *bio_format_name(bio_format f) {
    switch (f) {
        case BIO_NETSCAPE: return "HTML";
        case BIO_FIREFOX:  return "Firefox";
        case BIO_CHROMIUM: return "Chromium";
        default:           return "unknown";
    }
}

/* Seconds, whatever unit the number is in: browsers write seconds, milliseconds or microseconds. */
static int64_t seconds(double v) {
    if (!(v > 0.0) || v > 9.0e18) return 0;
    if (v > 1.0e14) v /= 1.0e6;
    else if (v > 1.0e11) v /= 1.0e3;
    return (int64_t)v;
}

/* Adds an entry. A folder nested too deep is not made: its links stay in the last one that was. */
static bm_id put_in(reader *r, bm_id folder, const char *title, const char *url, int64_t added) {
    bm_id id = BM_NONE;
    bm_status st = bm_add(r->t, folder, title, url, added, &id);
    if (st == BM_ERR_URL) ++r->skipped;
    else if (st == BM_ERR_DEPTH) return folder;
    else if (st != BM_OK && r->st == BM_OK) r->st = st;
    return id;
}

/* --- Netscape HTML --- */

static char low(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

static int is_name(const char *s, size_t n, const char *want) {
    for (size_t i = 0; i < n; ++i) if (want[i] == '\0' || low(s[i]) != want[i]) return 0;
    return want[n] == '\0';
}

static size_t put_utf8(char *d, uint32_t cp) {
    if (cp == 0 || cp > 0x10ffffu || (cp >= 0xd800u && cp < 0xe000u)) cp = 0xfffdu;
    if (cp < 0x80u) { d[0] = (char)cp; return 1; }
    if (cp < 0x800u) { d[0] = (char)(0xc0u | (cp >> 6)); d[1] = (char)(0x80u | (cp & 0x3fu)); return 2; }
    if (cp < 0x10000u) {
        d[0] = (char)(0xe0u | (cp >> 12)); d[1] = (char)(0x80u | ((cp >> 6) & 0x3fu)); d[2] = (char)(0x80u | (cp & 0x3fu));
        return 3;
    }
    d[0] = (char)(0xf0u | (cp >> 18)); d[1] = (char)(0x80u | ((cp >> 12) & 0x3fu));
    d[2] = (char)(0x80u | ((cp >> 6) & 0x3fu)); d[3] = (char)(0x80u | (cp & 0x3fu));
    return 4;
}

/* The character an entity at s (after '&') names, and its length with the ';'. 0: not one. */
static size_t entity(const char *s, size_t n, uint32_t *cp) {
    static const struct { const char *name; uint32_t cp; } NAMED[] = {
        { "amp;", '&' }, { "lt;", '<' }, { "gt;", '>' }, { "quot;", '"' }, { "apos;", '\'' }, { "nbsp;", ' ' },
    };
    for (size_t i = 0; i < sizeof NAMED / sizeof NAMED[0]; ++i) {
        size_t k = strlen(NAMED[i].name);
        if (n >= k && memcmp(s, NAMED[i].name, k) == 0) { *cp = NAMED[i].cp; return k; }
    }
    if (n < 3 || s[0] != '#') return 0;
    int hex = low(s[1]) == 'x';
    uint32_t v = 0;
    size_t i = hex ? 2 : 1, from = i;
    for (; i < n && i < from + 8; ++i) {
        char c = low(s[i]);
        if (c >= '0' && c <= '9') v = v * (hex ? 16u : 10u) + (uint32_t)(c - '0');
        else if (hex && c >= 'a' && c <= 'f') v = v * 16u + (uint32_t)(c - 'a') + 10u;
        else break;
    }
    if (i == from || i >= n || s[i] != ';') return 0;
    *cp = v;
    return i + 1;
}

/* s[0..n) with its entities decoded, NUL-terminated. -1 when it does not fit. */
static int decode(const char *s, size_t n, char *out, size_t cap) {
    size_t o = 0;
    for (size_t i = 0; i < n;) {
        uint32_t cp = 0;
        size_t k = s[i] == '&' ? entity(s + i + 1, n - i - 1, &cp) : 0;
        if (o + 5 > cap) return -1;
        if (k > 0) { o += put_utf8(out + o, cp); i += k + 1; }
        else if (s[i] == '\0') ++i;
        else out[o++] = s[i++];
    }
    out[o] = '\0';
    return 0;
}

typedef struct slice { const char *p; size_t n; } slice;
typedef struct tag { slice name, href, date; int close; } tag;

/* Reads the tag at p (which holds '<' and a letter or '/'); returns after its '>'. */
static const char *read_tag(const char *p, const char *end, tag *g) {
    memset(g, 0, sizeof *g);
    ++p;
    if (p < end && *p == '/') { g->close = 1; ++p; }
    g->name.p = p;
    while (p < end && *p != '>' && *p != '/' && (unsigned char)*p > ' ') ++p;
    g->name.n = (size_t)(p - g->name.p);
    while (p < end && *p != '>') {
        if ((unsigned char)*p <= ' ' || *p == '/' || *p == '=') { ++p; continue; }
        slice k = { p, 0 }, v = { NULL, 0 };
        while (p < end && *p != '>' && *p != '=' && (unsigned char)*p > ' ') ++p;
        k.n = (size_t)(p - k.p);
        const char *q = p;
        while (q < end && (unsigned char)*q <= ' ') ++q;
        if (q < end && *q == '=') {
            for (++q; q < end && (unsigned char)*q <= ' ';) ++q;
            if (q < end && (*q == '"' || *q == '\'')) {
                const char *e = (const char *)memchr(q + 1, *q, (size_t)(end - q - 1));
                v.p = q + 1;
                p = e != NULL ? e : end;
                v.n = (size_t)(p - v.p);
                if (p < end) ++p;
            } else {
                for (v.p = q; q < end && *q != '>' && (unsigned char)*q > ' ';) ++q;
                v.n = (size_t)(q - v.p);
                p = q;
            }
        }
        if (is_name(k.p, k.n, "href") && g->href.p == NULL) g->href = v;
        else if (is_name(k.p, k.n, "add_date") && g->date.p == NULL) g->date = v;
    }
    return p < end ? p + 1 : end;
}

static int64_t date_of(slice s) {
    double v = 0.0;
    for (size_t i = 0; i < s.n && i < 18 && s.p[i] >= '0' && s.p[i] <= '9'; ++i) v = v * 10.0 + (double)(s.p[i] - '0');
    return seconds(v);
}

/* The entry whose text is being read. */
typedef struct entry { int kind; slice href; int64_t added; char raw[RAW_TITLE]; size_t n; } entry;

static void take_text(entry *e, const char *p, size_t n) {
    if (e->kind == 0) return;
    size_t room = sizeof e->raw - e->n;
    if (n > room) n = room;
    memcpy(e->raw + e->n, p, n);
    e->n += n;
}

/* Ends the open entry. Returns the folder it made, or BM_NONE. */
static bm_id flush(reader *r, bm_id in, entry *e, char *url) {
    char title[RAW_TITLE + 8];
    int kind = e->kind;
    e->kind = 0;
    if (kind == 0) return BM_NONE;
    if (decode(e->raw, e->n, title, sizeof title) != 0) title[0] = '\0';
    if (kind == 'h') return put_in(r, in, title, NULL, e->added);
    if (e->href.p == NULL || decode(e->href.p, e->href.n, url, BM_MAX_URL) != 0) { ++r->skipped; return BM_NONE; }
    (void)put_in(r, in, title, url, e->added);
    return BM_NONE;
}

static void read_html(reader *r, const char *p, const char *end) {
    bm_id stack[BM_MAX_DEPTH + 1] = { BM_ROOT }, made = BM_NONE;
    size_t open = 0, over = 0;                   /* lists open, and those past the stack */
    int seen = 0;
    entry e = { .kind = 0 };
    char *url = (char *)malloc(BM_MAX_URL);
    if (url == NULL) { r->st = BM_ERR_OOM; return; }
    while (p < end && r->st == BM_OK) {
        const char *lt = (const char *)memchr(p, '<', (size_t)(end - p));
        take_text(&e, p, (size_t)((lt != NULL ? lt : end) - p));
        if (lt == NULL || lt + 1 >= end) break;
        char c = low(lt[1]);
        if (c == '!' || c == '?') {
            const char *q = lt + 2;
            if (end - lt > 4 && memcmp(lt, "<!--", 4) == 0) {
                for (q = lt + 4; q < end && !(*q == '>' && q[-1] == '-' && q[-2] == '-');) ++q;
            } else {
                while (q < end && *q != '>') ++q;
            }
            p = q < end ? q + 1 : end;
            continue;
        }
        if (c != '/' && (c < 'a' || c > 'z')) { take_text(&e, lt, 1); p = lt + 1; continue; }
        tag g;
        p = read_tag(lt, end, &g);
        int a = is_name(g.name.p, g.name.n, "a"), h = is_name(g.name.p, g.name.n, "h3"), dl = is_name(g.name.p, g.name.n, "dl");
        if (!a && !h && !dl && !is_name(g.name.p, g.name.n, "dt") && !is_name(g.name.p, g.name.n, "dd")
            && !is_name(g.name.p, g.name.n, "hr")) continue;          /* markup inside a title */
        bm_id f = flush(r, stack[open], &e, url);
        if (f != BM_NONE) made = f;
        if (dl && !g.close) {
            if (!seen) seen = 1;                                      /* the list of the root */
            else if (open < BM_MAX_DEPTH) { stack[open + 1] = made != BM_NONE ? made : stack[open]; ++open; }
            else ++over;
            made = BM_NONE;
        } else if (dl) {
            if (over > 0) --over;
            else if (open > 0) --open;
            made = BM_NONE;
        } else if (!g.close && (a || h)) {
            e.kind = a ? 'a' : 'h';
            e.href = g.href;
            e.added = date_of(g.date);
            e.n = 0;
        }
    }
    if (r->st == BM_OK) (void)flush(r, stack[open], &e, url);
    free(url);
}

/* --- JSON --- */

static int text_is(const jsl_doc *d, int node, const char *key, const char *want) {
    const char *s = jsl_get_str(d, node, key);
    return s != NULL && strcmp(s, want) == 0;
}

/* A container of Firefox's backup. The four roots carry internal names: they get the ones Firefox
 * shows, and the menu is the root itself, as in its HTML export. */
static void read_firefox(reader *r, const jsl_doc *d, int node, bm_id in) {
    static const struct { const char *root, *name; } ROOTS[] = {
        { "bookmarksMenuFolder", NULL }, { "toolbarFolder", "Bookmarks Toolbar" },
        { "unfiledBookmarksFolder", "Other Bookmarks" }, { "mobileFolder", "Mobile Bookmarks" },
    };
    for (int c = jsl_first(d, jsl_get(d, node, "children")); c >= 0 && r->st == BM_OK; c = jsl_next(d, c)) {
        if (jsl_type_of(d, c) != JSL_OBJECT) continue;
        const char *title = jsl_get_str(d, c, "title"), *uri = jsl_get_str(d, c, "uri"), *root = jsl_get_str(d, c, "root");
        int64_t added = seconds(jsl_num(d, jsl_get(d, c, "dateAdded")));
        if (uri != NULL) { (void)put_in(r, in, title, uri, added); continue; }
        if (!text_is(d, c, "type", "text/x-moz-place-container")) continue;       /* a separator */
        if (root != NULL && strcmp(root, "tagsFolder") == 0) continue;
        if (jsl_len(d, jsl_get(d, c, "children")) == 0 && root != NULL) continue;  /* an empty root is no folder */
        bm_id f = BM_NONE;
        for (size_t i = 0; root != NULL && i < sizeof ROOTS / sizeof ROOTS[0]; ++i)
            if (strcmp(root, ROOTS[i].root) == 0) { title = ROOTS[i].name; f = title == NULL ? in : BM_NONE; }
        if (f == BM_NONE) f = put_in(r, in, title, NULL, added);
        if (f != BM_NONE) read_firefox(r, d, c, f);
    }
}

static int64_t chromium_date(const jsl_doc *d, int node) {
    const char *s = jsl_get_str(d, node, "date_added");           /* microseconds since 1601 */
    double v = s != NULL ? strtod(s, NULL) / 1.0e6 - (double)EPOCH_1601 : 0.0;
    return (v > 0.0 && v < 1.0e11) ? (int64_t)v : 0;
}

static void read_chromium(reader *r, const jsl_doc *d, int node, bm_id in) {
    for (int c = jsl_first(d, jsl_get(d, node, "children")); c >= 0 && r->st == BM_OK; c = jsl_next(d, c)) {
        if (text_is(d, c, "type", "url")) {
            const char *url = jsl_get_str(d, c, "url");
            (void)put_in(r, in, jsl_get_str(d, c, "name"), url != NULL ? url : "", chromium_date(d, c));
        } else if (text_is(d, c, "type", "folder")) {
            bm_id f = put_in(r, in, jsl_get_str(d, c, "name"), NULL, chromium_date(d, c));
            if (f != BM_NONE) read_chromium(r, d, c, f);
        }
    }
}

/* The members of "roots": the folders of Chromium's bar, and the groups Opera adds a level down. */
static void read_roots(reader *r, const jsl_doc *d, int node, int level) {
    for (int c = jsl_first(d, node); c >= 0 && r->st == BM_OK; c = jsl_next(d, c)) {
        const char *key = jsl_key_of(d, c, NULL);
        if (jsl_type_of(d, c) != JSL_OBJECT || key == NULL || strcmp(key, "trash") == 0) continue;
        if (!text_is(d, c, "type", "folder")) { if (level == 0) read_roots(r, d, c, 1); continue; }
        if (jsl_len(d, jsl_get(d, c, "children")) == 0) continue;
        bm_id f = put_in(r, BM_ROOT, jsl_get_str(d, c, "name"), NULL, chromium_date(d, c));
        if (f != BM_NONE) read_chromium(r, d, c, f);
    }
}

/* --- mozLz4 --- */

static const char LZ_MAGIC[8] = { 'm', 'o', 'z', 'L', 'z', '4', '0', '\0' };

/* A length that goes on in further bytes while they are 255. -1: past the end or over cap. */
static int lz_len(const uint8_t **p, const uint8_t *end, size_t cap, size_t *n) {
    if (*n != 15) return 0;
    uint8_t b;
    do {
        if (*p >= end) return -1;
        b = *(*p)++;
        *n += b;
        if (*n > cap) return -1;
    } while (b == 255);
    return 0;
}

/* The text of a mozLz4 file: 8 bytes of magic, its size, one LZ4 block. Owned; NULL when damaged. */
static char *unlz4(const uint8_t *s, size_t len, size_t *out_len) {
    if (len < 12) return NULL;
    size_t size = (size_t)s[8] | ((size_t)s[9] << 8) | ((size_t)s[10] << 16) | ((size_t)s[11] << 24);
    if (size == 0 || size > JSL_MAX_TEXT || size / 255u > len) return NULL;     /* LZ4 cannot shrink more */
    uint8_t *out = (uint8_t *)malloc(size + 1);
    if (out == NULL) return NULL;
    const uint8_t *p = s + 12, *end = s + len;
    size_t o = 0;
    int ok = 0;
    while (p < end) {
        uint8_t token = *p++;
        size_t lit = token >> 4, run = token & 15u;
        if (lz_len(&p, end, size, &lit) != 0 || lit > (size_t)(end - p) || lit > size - o) break;
        memcpy(out + o, p, lit);
        o += lit;
        p += lit;
        if (p == end) { ok = o == size; break; }
        if (end - p < 2) break;
        size_t back = (size_t)p[0] | ((size_t)p[1] << 8);
        p += 2;
        if (lz_len(&p, end, size, &run) != 0) break;
        run += 4;
        if (back == 0 || back > o || run > size - o) break;
        for (size_t i = 0; i < run; ++i, ++o) out[o] = out[o - back];
    }
    if (!ok) { free(out); return NULL; }
    out[size] = '\0';
    *out_len = size;
    return (char *)out;
}

/* --- entry --- */

static bio_format read_json(reader *r, const char *text, size_t len) {
    jsl_doc *d = jsl_parse(text, len, JSL_LARGE);
    int root = jsl_root(d), roots = root >= 0 ? jsl_get(d, root, "roots") : -1;
    bio_format f = BIO_UNKNOWN;
    if (roots >= 0 && jsl_type_of(d, roots) == JSL_OBJECT) {
        f = BIO_CHROMIUM;
        read_roots(r, d, roots, 0);
    } else if (root >= 0 && text_is(d, root, "type", "text/x-moz-place-container")) {
        f = BIO_FIREFOX;
        read_firefox(r, d, root, BM_ROOT);
    }
    jsl_free(d);
    return f;
}

bio_status bio_import(const void *data, size_t len, bm_tree **out, bio_stats *st) {
    if (st != NULL) *st = (bio_stats){ BIO_UNKNOWN, 0 };
    if (data == NULL || out == NULL) return BIO_ERR_ARG;
    *out = NULL;
    if (len > BIO_MAX_FILE) return BIO_ERR_LARGE;
    reader r = { bm_new(), 0, BM_OK };
    if (r.t == NULL) return BIO_ERR_OOM;
    const char *p = (const char *)data, *end = p + len;
    char *plain = NULL;
    size_t n = 0;
    if (len >= sizeof LZ_MAGIC && memcmp(p, LZ_MAGIC, sizeof LZ_MAGIC) == 0) {
        plain = unlz4((const uint8_t *)data, len, &n);
        p = plain;
        end = plain != NULL ? plain + n : NULL;
    }
    if (p != NULL && end - p >= 3 && memcmp(p, "\xEF\xBB\xBF", 3) == 0) p += 3;
    while (p != NULL && p < end && (unsigned char)*p <= ' ') ++p;
    bio_format f = BIO_UNKNOWN;
    if (p != NULL && p < end && *p == '{') f = read_json(&r, p, (size_t)(end - p));
    else if (p != NULL && p < end && *p == '<') { f = BIO_NETSCAPE; read_html(&r, p, end); }
    free(plain);
    size_t links = 0;
    bm_count(r.t, &links, NULL);
    if (st != NULL) *st = (bio_stats){ f, r.skipped };
    bio_status s = r.st == BM_ERR_FULL ? BIO_ERR_LARGE : r.st != BM_OK ? BIO_ERR_OOM
                 : f == BIO_UNKNOWN ? BIO_ERR_FORMAT : links == 0 ? BIO_ERR_EMPTY : BIO_OK;
    if (s == BIO_OK) *out = r.t; else bm_free(r.t);
    return s;
}

/* --- export --- */

/* Writes into buf, or only measures when buf is NULL. */
typedef struct sink { char *buf; size_t n; } sink;

static void put(sink *s, const char *p) {
    size_t n = strlen(p);
    if (s->buf != NULL) memcpy(s->buf + s->n, p, n);
    s->n += n;
}

static void put_escaped(sink *s, const char *p) {
    for (; *p != '\0'; ++p) {
        char one[2] = { *p, '\0' };
        put(s, *p == '&' ? "&amp;" : *p == '<' ? "&lt;" : *p == '>' ? "&gt;" : *p == '"' ? "&quot;" : *p == '\'' ? "&#39;" : one);
    }
}

static void put_list(sink *s, const bm_tree *t, bm_id folder, int depth) {
    for (bm_id i = bm_first(t, folder); i != BM_NONE; i = bm_next(t, i)) {
        bm_info x;
        char date[40] = "";
        if (bm_get(t, i, &x) != 0) return;
        if (x.added > 0) (void)snprintf(date, sizeof date, " ADD_DATE=\"%lld\"", (long long)x.added);
        for (int k = 0; k <= depth; ++k) put(s, "    ");
        put(s, x.folder ? "<DT><H3" : "<DT><A HREF=\"");
        if (!x.folder) { put_escaped(s, x.url); put(s, "\""); }
        put(s, date);
        put(s, ">");
        put_escaped(s, x.title);
        put(s, x.folder ? "</H3>\n" : "</A>\n");
        if (!x.folder) continue;
        for (int k = 0; k <= depth; ++k) put(s, "    ");
        put(s, "<DL><p>\n");
        put_list(s, t, i, depth + 1);            /* at most BM_MAX_DEPTH deep */
        for (int k = 0; k <= depth; ++k) put(s, "    ");
        put(s, "</DL><p>\n");
    }
}

static void put_file(sink *s, const bm_tree *t) {
    put(s, "<!DOCTYPE NETSCAPE-Bookmark-file-1>\n"
           "<!-- This is an automatically generated file.\n"
           "     It will be read and overwritten.\n"
           "     DO NOT EDIT! -->\n"
           "<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=UTF-8\">\n"
           "<TITLE>Bookmarks</TITLE>\n<H1>Bookmarks</H1>\n<DL><p>\n");
    put_list(s, t, BM_ROOT, 0);
    put(s, "</DL><p>\n");
}

char *bio_export_html(const bm_tree *t, size_t *len) {
    if (len != NULL) *len = 0;
    if (t == NULL) return NULL;
    sink s = { NULL, 0 };
    put_file(&s, t);
    if (s.n == (size_t)-1) return NULL;
    char *buf = (char *)malloc(s.n + 1);
    if (buf == NULL) return NULL;
    s = (sink){ buf, 0 };
    put_file(&s, t);
    buf[s.n] = '\0';
    if (len != NULL) *len = s.n;
    return buf;
}
