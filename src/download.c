/*
 * download — pure helpers for "save this resource to disk".
 * See include/download.h and spec/download.md.
 */

#include "download.h"
#include "pdf_export.h"   /* pe_safe_basename: the single audited sanitizer */

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ASCII lowercase, locale-independent (the C locale's tolower for bytes < 0x80). */
static int lc(int c) {
    if (c >= 'A' && c <= 'Z') return c - 'A' + 'a';
    return c;
}

/* Case-insensitive substring search (ASCII). Returns a pointer into hay or NULL. */
static const char *ci_find(const char *hay, const char *needle) {
    if (hay == NULL || needle == NULL) return NULL;
    size_t nl = strlen(needle);
    if (nl == 0) return hay;
    for (const char *p = hay; *p != '\0'; ++p) {
        size_t i = 0;
        while (i < nl && p[i] != '\0' && lc((unsigned char)p[i]) == lc((unsigned char)needle[i])) ++i;
        if (i == nl) return p;
    }
    return NULL;
}

/* Writes the lowercased media type of content_type (the part before ';', with
 * surrounding spaces trimmed) into buf. Empty/NULL -> empty buf. */
static void media_type(const char *content_type, char *buf, size_t bufsz) {
    if (bufsz == 0) return;
    buf[0] = '\0';
    if (content_type == NULL) return;
    const char *p = content_type;
    while (*p == ' ' || *p == '\t') ++p;
    size_t n = 0;
    for (; *p != '\0' && *p != ';' && n + 1 < bufsz; ++p) {
        if (*p == ' ' || *p == '\t') break;
        buf[n++] = (char)lc((unsigned char)*p);
    }
    buf[n] = '\0';
}

static int ends_with(const char *s, const char *tail) {
    size_t n = strlen(s), t = strlen(tail);
    return n > t && strcmp(s + n - t, tail) == 0;
}

int dl_is_text(const char *content_type) {
    static const char *const APP[] = { "json", "javascript", "x-javascript", "ecmascript", "xml", "x-sh", "toml",
                                       "yaml", "x-yaml", "sql", "x-ndjson", "manifest" };
    char mt[96];
    media_type(content_type, mt, sizeof mt);
    if (strncmp(mt, "text/", 5) == 0) return strcmp(mt + 5, "html") != 0;
    if (strncmp(mt, "application/", 12) != 0 || strcmp(mt + 12, "xhtml+xml") == 0) return 0;
    for (size_t i = 0; i < sizeof APP / sizeof APP[0]; ++i) if (strcmp(mt + 12, APP[i]) == 0) return 1;
    return ends_with(mt, "+json") || ends_with(mt, "+xml");
}

int dl_is_text_path(const char *path) {
    static const char *const EXT[] = { "txt", "text", "log", "md", "json", "xml", "csv", "c", "h", "js", "mjs", "css",
                                       "py", "sh", "conf", "ini", "toml", "yaml", "yml", "diff", "patch" };
    const char *dot = path != NULL ? strrchr(path, '.') : NULL;
    if (dot == NULL) return 0;
    char e[8];
    size_t n = 0;
    for (const char *p = dot + 1; *p != '\0'; ++p) {
        if (n + 1 >= sizeof e) return 0;
        e[n++] = (char)lc((unsigned char)*p);
    }
    e[n] = '\0';
    for (size_t i = 0; i < sizeof EXT / sizeof EXT[0]; ++i) if (strcmp(e, EXT[i]) == 0) return 1;
    return 0;
}

#define DL_ESC_MAX 5u   /* "&amp;", the longest escape */

static size_t escape_to(char *o, const char *s, size_t n) {
    char *start = o;
    for (size_t i = 0; i < n; ++i) {
        const char *e = s[i] == '&' ? "&amp;" : s[i] == '<' ? "&lt;" : s[i] == '>' ? "&gt;" : NULL;
        if (e != NULL) { size_t l = strlen(e); memcpy(o, e, l); o += l; }
        else if (s[i] != '\0') *o++ = s[i];
    }
    return (size_t)(o - start);
}

static const char HEAD[] = "<!DOCTYPE html><html><head><title>";
static const char MID[] = "</title></head><body><pre style=\"white-space:pre-wrap;overflow-wrap:break-word\">\n";
static const char TAIL[] = "</pre></body></html>";

char *dl_text_page(const char *body, size_t len, const char *title, size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    if (body == NULL) len = 0;
    size_t tl = title != NULL ? strlen(title) : 0, fixed = sizeof HEAD + sizeof MID + sizeof TAIL;
    if (len > (SIZE_MAX - fixed) / DL_ESC_MAX || tl > (SIZE_MAX - fixed) / DL_ESC_MAX - len) return NULL;
    size_t cap = fixed + (len + tl) * DL_ESC_MAX;
    char *out = (char *)malloc(cap);
    if (out == NULL) return NULL;
    size_t n = sizeof HEAD - 1;
    memcpy(out, HEAD, n);
    n += escape_to(out + n, title, tl);
    memcpy(out + n, MID, sizeof MID - 1);
    n += sizeof MID - 1;
    n += escape_to(out + n, body, len);
    memcpy(out + n, TAIL, sizeof TAIL);
    n += sizeof TAIL - 1;
    if (out_len != NULL) *out_len = n;
    char *fit = (char *)realloc(out, n + 1);
    return fit != NULL ? fit : out;
}

static const char IMG_HEAD[] = "<!DOCTYPE html><html><body style=\"margin:0\"><img style=\"max-width:100%;height:auto\" "
                               "src=\"data:image/";
static const char IMG_TAIL[] = "\"></body></html>";

#define DL_IMAGE_MAX_BYTES (12u * 1024u * 1024u - 64u)   /* its base64 fits DU_MAX_ENCODED_LEN */

char *dl_image_page(const char *body, size_t len, const char *content_type, const char *path, size_t *out_len) {
    static const struct { const char *ext, *mime; } IMG[] = {
        { "png", "png" }, { "jpg", "jpeg" }, { "jpeg", "jpeg" }, { "gif", "gif" }, { "webp", "webp" }, { "svg", "svg+xml" },
    };
    static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    if (out_len != NULL) *out_len = 0;
    if (body == NULL || len == 0 || len > DL_IMAGE_MAX_BYTES) return NULL;
    char mt[96];
    media_type(content_type, mt, sizeof mt);
    const char *mime = NULL, *dot = path != NULL ? strrchr(path, '.') : NULL;
    for (size_t i = 0; i < sizeof IMG / sizeof IMG[0] && mime == NULL; ++i) {
        const char *e = IMG[i].ext;
        if (content_type != NULL) {
            if (strncmp(mt, "image/", 6) == 0 && strcmp(mt + 6, IMG[i].mime) == 0) mime = IMG[i].mime;
        } else if (dot != NULL && strlen(dot + 1) == strlen(e) && ci_find(dot + 1, e) != NULL) mime = IMG[i].mime;
    }
    if (mime == NULL) return NULL;
    size_t h = sizeof IMG_HEAD - 1, ml = strlen(mime);
    char *out = (char *)malloc(h + ml + 8 + (len + 2) / 3 * 4 + sizeof IMG_TAIL);
    if (out == NULL) return NULL;
    memcpy(out, IMG_HEAD, h);
    memcpy(out + h, mime, ml);
    memcpy(out + h + ml, ";base64,", 8);
    size_t n = h + ml + 8;
    for (size_t i = 0; i < len; i += 3) {
        size_t left = len - i;
        unsigned v = (unsigned)(unsigned char)body[i] << 16;
        if (left > 1) v |= (unsigned)(unsigned char)body[i + 1] << 8;
        if (left > 2) v |= (unsigned char)body[i + 2];
        out[n++] = B64[v >> 18];
        out[n++] = B64[(v >> 12) & 63u];
        out[n++] = left > 1 ? B64[(v >> 6) & 63u] : '=';
        out[n++] = left > 2 ? B64[v & 63u] : '=';
    }
    memcpy(out + n, IMG_TAIL, sizeof IMG_TAIL);
    n += sizeof IMG_TAIL - 1;
    if (out_len != NULL) *out_len = n;
    return out;
}

int dl_is_image_page(const char *html, size_t len) {
    size_t h = sizeof IMG_HEAD - 1, t = sizeof IMG_TAIL - 1;
    if (html == NULL || len < h + t || memcmp(html, IMG_HEAD, h) != 0) return 0;
    return memchr(html + h, '"', len - h) == html + len - t && memcmp(html + len - t, IMG_TAIL, t) == 0;
}

static int b64_value(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    return c == '+' ? 62 : c == '/' ? 63 : -1;
}

char *dl_original(const char *html, size_t len, char *type, size_t type_cap, size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    if (html == NULL || type == NULL || type_cap == 0 || len == (size_t)-1) return NULL;
    type[0] = '\0';
    const char *end = html + len, *from;
    size_t n = 0;
    if (dl_is_image_page(html, len)) {
        const char *mime = html + sizeof IMG_HEAD - 1 - 6;                 /* "image/" is part of the head */
        end -= sizeof IMG_TAIL - 1;
        const char *semi = memchr(mime, ';', (size_t)(end - mime));
        if (semi == NULL || end - semi < 8 || memcmp(semi, ";base64,", 8) != 0 || (size_t)(semi - mime) >= type_cap) return NULL;
        from = semi + 8;
        char *out = (char *)malloc((size_t)(end - from) + 1);
        if (out == NULL) return NULL;
        unsigned acc = 0, bits = 0;
        for (const char *p = from; p < end; ++p) {
            int v = b64_value(*p);
            if (v < 0) continue;                                           /* padding */
            acc = (acc << 6 | (unsigned)v) & 0xffffffu;
            bits += 6;
            if (bits >= 8) { bits -= 8; out[n++] = (char)(acc >> bits & 0xffu); }
        }
        memcpy(type, mime, (size_t)(semi - mime));
        type[semi - mime] = '\0';
        if (out_len != NULL) *out_len = n;
        return out;
    }
    if (len < sizeof HEAD + sizeof MID + sizeof TAIL - 3u || type_cap < sizeof "text/plain"
        || memcmp(html, HEAD, sizeof HEAD - 1) != 0) return NULL;
    end -= sizeof TAIL - 1;
    const char *lt = memchr(html + sizeof HEAD - 1, '<', (size_t)(end - html) - (sizeof HEAD - 1));
    if (memcmp(end, TAIL, sizeof TAIL - 1) != 0 || lt == NULL || (size_t)(end - lt) < sizeof MID - 1
        || memcmp(lt, MID, sizeof MID - 1) != 0) return NULL;
    from = lt + sizeof MID - 1;
    if (memchr(from, '<', (size_t)(end - from)) != NULL) return NULL;
    char *out = (char *)malloc((size_t)(end - from) + 1);
    if (out == NULL) return NULL;
    static const struct { const char *esc; size_t n; char c; } E[] = { { "&amp;", 5, '&' }, { "&lt;", 4, '<' }, { "&gt;", 4, '>' } };
    while (from < end) {
        size_t k = 0;
        while (k < 3 && ((size_t)(end - from) < E[k].n || memcmp(from, E[k].esc, E[k].n) != 0)) ++k;
        out[n++] = k < 3 ? E[k].c : *from;
        from += k < 3 ? E[k].n : 1u;
    }
    memcpy(type, "text/plain", sizeof "text/plain");
    if (out_len != NULL) *out_len = n;
    return out;
}

int dl_should_download(const char *content_type, const char *content_disposition) {
    if (ci_find(content_disposition, "attachment") != NULL) return 1;

    char mt[96];
    media_type(content_type, mt, sizeof mt);
    if (mt[0] == '\0') return 0;                       /* missing type: render */
    if (strncmp(mt, "text/", 5) == 0) return 0;        /* any text subtype renders */
    if (strcmp(mt, "application/xhtml+xml") == 0 || dl_is_text(mt)) return 0;
    return 1;                                          /* everything else: save */
}

const char *dl_ext_for_type(const char *content_type) {
    char mt[96];
    media_type(content_type, mt, sizeof mt);
    if (mt[0] == '\0') return "";

    static const struct { const char *type; const char *ext; } MAP[] = {
        { "application/pdf",       ".pdf"  },
        { "application/zip",       ".zip"  },
        { "application/epub+zip",  ".epub" },
        { "application/gzip",      ".gz"   },
        { "application/x-tar",     ".tar"  },
        { "application/json",      ".json" },
        { "text/html",             ".html" },
        { "application/xhtml+xml",  ".html" },
        { "text/plain",            ".txt"  },
        { "image/png",             ".png"  },
        { "image/jpeg",            ".jpg"  },
        { "image/gif",             ".gif"  },
        { "image/svg+xml",         ".svg"  },
    };
    for (size_t i = 0; i < sizeof MAP / sizeof MAP[0]; ++i) {
        if (strcmp(mt, MAP[i].type) == 0) return MAP[i].ext;
    }
    return "";
}

/* Copies [src, end) into buf, bounded and NUL-terminated. */
static void copy_span(const char *src, const char *end, char *buf, size_t bufsz) {
    if (bufsz == 0) return;
    size_t n = 0;
    for (const char *p = src; p < end && n + 1 < bufsz; ++p) buf[n++] = *p;
    buf[n] = '\0';
}

/* Extracts a filename candidate from a Content-Disposition value into buf.
 * Handles filename="...", filename=..., and RFC 5987 filename*=charset''value
 * (the part after the second quote; not percent-decoded). Returns 1 if a
 * non-empty candidate was written. */
static int extract_disposition_name(const char *cd, char *buf, size_t bufsz) {
    if (bufsz == 0) return 0;
    buf[0] = '\0';
    const char *p = ci_find(cd, "filename");
    if (p == NULL) return 0;
    p += 8; /* strlen("filename") */

    int ext_form = 0;
    if (*p == '*') { ext_form = 1; ++p; }
    while (*p == ' ' || *p == '\t') ++p;
    if (*p != '=') return 0;
    ++p;
    while (*p == ' ' || *p == '\t') ++p;

    if (ext_form) {
        const char *q1 = strchr(p, '\'');
        if (q1 != NULL) {
            const char *q2 = strchr(q1 + 1, '\'');
            if (q2 != NULL) p = q2 + 1;
        }
        const char *end = p;
        while (*end != '\0' && *end != ';' && *end != ' ' && *end != '\t') ++end;
        copy_span(p, end, buf, bufsz);
    } else if (*p == '"') {
        ++p;
        const char *end = strchr(p, '"');
        if (end == NULL) end = p + strlen(p);
        copy_span(p, end, buf, bufsz);
    } else {
        const char *end = p;
        while (*end != '\0' && *end != ';' && *end != ' ' && *end != '\t') ++end;
        copy_span(p, end, buf, bufsz);
    }
    return buf[0] != '\0';
}

/* Extracts the last path segment of url (without ?query or #fragment) into buf.
 * Returns 1 if a non-empty candidate was written. */
static int extract_url_name(const char *url, char *buf, size_t bufsz) {
    if (bufsz == 0) return 0;
    buf[0] = '\0';
    if (url == NULL) return 0;
    const char *end = url;
    while (*end != '\0' && *end != '?' && *end != '#') ++end;
    const char *seg = end;
    while (seg > url && seg[-1] != '/') --seg;
    copy_span(seg, end, buf, bufsz);
    return buf[0] != '\0';
}

/* Does name already carry an extension (a '.' past the first byte with at least
 * one character after it)? */
static int has_extension(const char *name) {
    const char *dot = strrchr(name, '.');
    return dot != NULL && dot != name && dot[1] != '\0';
}

dl_status dl_pick_name(const char *url, const char *content_disposition,
                       const char *content_type, char *out, size_t outsz) {
    if (out == NULL || outsz == 0) return DL_ERR_NULL_ARG;
    out[0] = '\0';

    char cand[512];
    cand[0] = '\0';
    if (!(content_disposition != NULL && extract_disposition_name(content_disposition, cand, sizeof cand))) {
        if (!extract_url_name(url, cand, sizeof cand)) cand[0] = '\0';
    }

    /* If the candidate has no alphanumeric byte, it would sanitize to nothing;
     * use the controlled fallback instead of pe_safe_basename's generic one. */
    int has_alnum = 0;
    for (const char *p = cand; *p != '\0'; ++p) {
        if (isalnum((unsigned char)*p)) { has_alnum = 1; break; }
    }
    if (!has_alnum) {
        size_t fl = strlen(DL_FALLBACK_NAME);
        memcpy(cand, DL_FALLBACK_NAME, fl + 1);
    }

    char name[DL_NAME_MAX + 1];
    if (pe_safe_basename(cand, name, sizeof name) != PE_OK || name[0] == '\0') {
        size_t fl = strlen(DL_FALLBACK_NAME);
        memcpy(name, DL_FALLBACK_NAME, fl + 1);
    }

    if (!has_extension(name)) {
        const char *ext = dl_ext_for_type(content_type);
        if (ext[0] != '\0') {
            size_t l = strlen(name), e = strlen(ext);
            if (l + e < sizeof name) memcpy(name + l, ext, e + 1);
        }
    }

    size_t need = strlen(name) + 1;
    if (need > outsz) { out[0] = '\0'; return DL_ERR_OVERFLOW; }
    memcpy(out, name, need);
    return DL_OK;
}

dl_status dl_build_path(const char *dir, const char *name, char *out, size_t outsz) {
    if (dir == NULL || name == NULL || out == NULL || outsz == 0) return DL_ERR_NULL_ARG;
    out[0] = '\0';
    if (strchr(name, '/') != NULL) return DL_ERR_OVERFLOW; /* never escape dir */

    size_t dl = strlen(dir);
    int need_sep = (dl > 0 && dir[dl - 1] != '/');
    size_t need = dl + (need_sep ? 1u : 0u) + strlen(name) + 1u;
    if (need > outsz) { out[0] = '\0'; return DL_ERR_OVERFLOW; }

    memcpy(out, dir, dl);
    size_t pos = dl;
    if (need_sep) out[pos++] = '/';
    size_t nl = strlen(name);
    memcpy(out + pos, name, nl + 1);
    return DL_OK;
}

dl_status dl_check_size(size_t len) {
    return (len <= DL_MAX_BYTES) ? DL_OK : DL_ERR_TOO_LARGE;
}
