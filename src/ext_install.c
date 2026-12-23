/*
 * ext_install -- offer, validate and describe a WebExtension package (spec/ext_install.md).
 * Pure: the same read path webext_store uses (zr_crx_payload -> zr_open -> manifest.json ->
 * wx_manifest_parse), with no network and no file system.
 */

#define _POSIX_C_SOURCE 200809L
#include "ext_install.h"

#include <stdlib.h>
#include <string.h>

#include "json_lite.h"
#include "webext.h"
#include "zip_read.h"

static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }

static int ieq_n(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; ++i)
        if (lower((unsigned char)a[i]) != lower((unsigned char)b[i])) return 0;
    return 1;
}

/* The MIME essence of ct (type/subtype, before any ';' and surrounding blanks) equals want. */
static int essence_is(const char *ct, const char *want) {
    while (*ct == ' ' || *ct == '\t') ++ct;
    size_t n = 0;
    while (ct[n] != '\0' && ct[n] != ';' && ct[n] != ' ' && ct[n] != '\t') ++n;
    return n == strlen(want) && ieq_n(ct, want, n);
}

int xi_offer(const char *url, const char *content_type) {
    if (content_type != NULL &&
        (essence_is(content_type, "application/x-xpinstall") ||
         essence_is(content_type, "application/x-chrome-extension")))
        return 1;
    if (url == NULL) return 0;
    size_t end = strcspn(url, "?#");
    return end >= 4 && (ieq_n(url + end - 4, ".xpi", 4) || ieq_n(url + end - 4, ".crx", 4));
}

static int stem_char(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
           c == '.' || c == '_' || c == '@' || c == '-';
}

/* src as a file stem: outside the alphabet becomes '_', no leading '.', bounded.
 * 0 when nothing usable is left. */
int xi_stem(const char *src, char *out, size_t cap) {
    size_t n = 0;
    for (const unsigned char *p = (const unsigned char *)src; *p != '\0' && n + 1 < cap && n < XI_STEM_MAX; ++p) {
        if (n == 0 && *p == '.') continue;
        if (*p >= 0x80) {                       /* one '_' per UTF-8 sequence */
            while ((p[1] & 0xC0) == 0x80) ++p;
            out[n++] = '_';
            continue;
        }
        out[n++] = stem_char(*p) ? (char)*p : '_';
    }
    while (n > 0 && out[n - 1] == '.') --n;     /* no trailing dot either */
    out[n] = '\0';
    for (size_t i = 0; i < n; ++i)
        if (out[i] != '_') return 1;
    return 0;
}

/* Copies text without control characters, cut on a UTF-8 boundary. */
static void copy_clean(char *dst, size_t cap, const char *src) {
    size_t n = 0;
    for (const unsigned char *p = (const unsigned char *)(src ? src : ""); *p != '\0'; ++p) {
        if (*p < 0x20 || *p == 0x7f) continue;
        if (n + 1 >= cap) break;
        dst[n++] = (char)*p;
    }
    while (n > 0 && ((unsigned char)dst[n - 1] & 0xC0) == 0x80) --n;   /* drop a split tail */
    if (n > 0 && (unsigned char)dst[n - 1] >= 0xC0) --n;
    dst[n] = '\0';
}

/* 1 when the list out already names s. */
static int perms_has(const char *out, const char *s, size_t len) {
    for (const char *p = out; *p != '\0';) {
        size_t l = strcspn(p, ",");
        if (l == len && memcmp(p, s, len) == 0) return 1;
        p += l;
        while (*p == ',' || *p == ' ') ++p;
    }
    return 0;
}

/* Appends one permission (printable ASCII only) to out, ", "-separated, once; when it would not
 * fit, ends the text with "..." and returns 0. */
static int perms_add(char *out, size_t cap, size_t *n, const char *s, size_t len) {
    if (*n > 0 && out[*n - 1] == '.' && *n >= 3 && strcmp(out + *n - 3, "...") == 0) return 0;
    if (perms_has(out, s, len)) return 1;
    size_t need = len + (*n ? 2 : 0);
    if (*n + need + 4 > cap) {
        size_t k = *n;
        if (k + 4 > cap) k = cap - 4;
        memcpy(out + k, "...", 4);
        *n = k + 3;
        return 0;
    }
    if (*n) { out[(*n)++] = ','; out[(*n)++] = ' '; }
    for (size_t i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)s[i];
        out[(*n)++] = (c >= 0x20 && c < 0x7f) ? (char)c : '?';
    }
    out[*n] = '\0';
    return 1;
}

/* Adds the strings of array arr. 0 once the text is full. */
static int perms_array(const jsl_doc *d, int arr, char *out, size_t cap, size_t *n) {
    if (arr < 0 || jsl_type_of(d, arr) != JSL_ARRAY) return 1;
    for (int c = jsl_first(d, arr); c >= 0; c = jsl_next(d, c)) {
        size_t l = 0;
        const char *s = jsl_type_of(d, c) == JSL_STRING ? jsl_str(d, c, &l) : NULL;
        if (s != NULL && l > 0 && !perms_add(out, cap, n, s, l)) return 0;
    }
    return 1;
}

/* What it asks for. The sites its content scripts run on are access to those sites too. */
static void perms_of(const jsl_doc *d, char *out, size_t cap) {
    static const char *const keys[] = { "permissions", "host_permissions" };
    size_t n = 0;
    out[0] = '\0';
    for (size_t k = 0; k < sizeof keys / sizeof keys[0]; ++k) {
        if (!perms_array(d, jsl_get(d, jsl_root(d), keys[k]), out, cap, &n)) return;
    }
    int cs = jsl_get(d, jsl_root(d), "content_scripts");
    if (cs < 0 || jsl_type_of(d, cs) != JSL_ARRAY) return;
    for (int c = jsl_first(d, cs); c >= 0; c = jsl_next(d, c))
        if (jsl_type_of(d, c) == JSL_OBJECT && !perms_array(d, jsl_get(d, c, "matches"), out, cap, &n)) return;
}

/* The default locale's messages.json as canonical JSON text, or "{}". */
static char *messages_of(const zr_archive *z, const jsl_doc *d, size_t *len) {
    const char *loc = jsl_get_str(d, jsl_root(d), "default_locale");
    if (loc == NULL || loc[0] == '\0' || strchr(loc, '/') != NULL || strlen(loc) > 32) loc = "en";
    char rel[64];
    memcpy(rel, "_locales/", 9);
    size_t ll = strlen(loc);
    memcpy(rel + 9, loc, ll);
    memcpy(rel + 9 + ll, "/messages.json", 15);
    char *out = NULL;
    long i = zr_find(z, rel);
    size_t n = 0;
    char *raw = i >= 0 ? (char *)zr_extract(z, (size_t)i, WX_MAX_MANIFEST, &n) : NULL;
    jsl_doc *md = raw ? jsl_parse(raw, n, JSL_COMMENTS) : NULL;
    if (md != NULL && jsl_type_of(md, jsl_root(md)) == JSL_OBJECT) out = jsl_write(md, jsl_root(md), len);
    jsl_free(md);
    free(raw);
    if (out == NULL) {
        out = strdup("{}");
        *len = out ? 2 : 0;
    }
    return out;
}

const char *xi_status_text(xi_status st) {
    switch (st) {
        case XI_OK:           return "The extension package is valid.";
        case XI_ERR_NULL:     return "No extension package.";
        case XI_ERR_SIZE:     return "The extension package is empty or too large.";
        case XI_ERR_PACKAGE:  return "Not a readable extension package (.xpi, .crx or .zip).";
        case XI_ERR_MANIFEST: return "The extension package has no valid manifest.json.";
        case XI_ERR_NAME:     return "The extension has no usable name or id.";
    }
    return "Unknown extension package error.";
}

xi_status xi_check(const uint8_t *data, size_t len, xi_info *out) {
    if (out != NULL) memset(out, 0, sizeof *out);
    if (data == NULL || out == NULL) return XI_ERR_NULL;
    if (len == 0 || len > ZR_MAX_ARCHIVE) return XI_ERR_SIZE;
    size_t zl = 0;
    const uint8_t *zp = zr_crx_payload(data, len, &zl);
    int is_crx = (zp != NULL && zp != data);
    zr_archive *z = zp != NULL ? zr_open(zp, zl) : NULL;
    if (z == NULL) return XI_ERR_PACKAGE;

    xi_status st = XI_ERR_MANIFEST;
    size_t ml = 0, msl = 0;
    long mi = zr_find(z, "manifest.json");
    char *mt = mi >= 0 ? (char *)zr_extract(z, (size_t)mi, WX_MAX_MANIFEST, &ml) : NULL;
    jsl_doc *d = mt ? jsl_parse(mt, ml, JSL_COMMENTS) : NULL;
    char *msgs = NULL, *shown = NULL;
    wx_manifest m;
    memset(&m, 0, sizeof m);
    int parsed = 0;
    if (d == NULL || jsl_type_of(d, jsl_root(d)) != JSL_OBJECT) goto done;

    msgs = messages_of(z, d, &msl);
    const char *raw_name = jsl_get_str(d, jsl_root(d), "name");
    shown = (raw_name != NULL && msgs != NULL) ? wx_i18n_expand(raw_name, msgs, msl) : NULL;
    copy_clean(out->name, sizeof out->name, shown != NULL ? shown : raw_name);

    char fallback[XI_STEM_MAX + 1];
    if (!xi_stem(out->name, fallback, sizeof fallback)) memcpy(fallback, "extension", 10);
    if (wx_manifest_parse(mt, ml, fallback, &m) != WX_OK || m.id == NULL) goto done;
    parsed = 1;

    char stem[XI_STEM_MAX + 1];
    if (!xi_stem(m.id, stem, sizeof stem)) { st = XI_ERR_NAME; goto done; }
    copy_clean(out->id, sizeof out->id, m.id);
    copy_clean(out->version, sizeof out->version, m.version);
    size_t sl = strlen(stem);
    memcpy(out->file, stem, sl);
    memcpy(out->file + sl, is_crx ? ".crx" : ".xpi", 5);
    perms_of(d, out->perms, sizeof out->perms);
    out->manifest_version = m.manifest_version;
    st = XI_OK;

done:
    if (parsed) wx_manifest_free(&m);
    if (st != XI_OK) memset(out, 0, sizeof *out);
    free(shown);
    free(msgs);
    jsl_free(d);
    free(mt);
    zr_free(z);
    return st;
}
