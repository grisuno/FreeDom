/*
 * webfont — trusted-side @font-face lookahead scanner. See include/webfont.h,
 * spec/webfont.md.
 *
 * Hostile CSS in, bounded refs out. No allocation except the caller's list, no
 * I/O, no global state. It mirrors the worker parser's @font-face
 * understanding just far enough to find candidates (family + first url() per
 * src entry + weight/style descriptors); the fetch layer picks the first
 * SUPPORTED format and policy-gates the download.
 */

#include "webfont.h"
#include "data_url.h"

#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int is_ws(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

static int lower_ch(char c) {
    return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

/* Case-insensitive span equality: s[0,n) vs NUL-terminated kw. */
static int ci_eq_span(const char *s, size_t n, const char *kw) {
    size_t k = 0;
    while (kw[k] != '\0') ++k;
    if (k != n) return 0;
    for (size_t i = 0; i < n; ++i)
        if (lower_ch(s[i]) != kw[i]) return 0;
    return 1;
}

/* Copies [a,b) trimmed of ASCII blanks into dst (cap bytes, NUL-terminated).
 * Truncates (fail closed: a truncated token simply will not match anything). */
static void copy_trim(const char *s, size_t a, size_t b, char *dst, size_t cap) {
    while (a < b && is_ws(s[a])) ++a;
    while (b > a && is_ws(s[b - 1])) --b;
    size_t n = b - a;
    if (cap == 0) return;
    if (n + 1 > cap) n = cap - 1;
    if (n > 0) memcpy(dst, s + a, n);
    dst[n] = '\0';
}

void wf_list_free(wf_list *l) {
    if (l == NULL) return;
    if (l->refs != NULL) {
        for (size_t i = 0; i < l->count; ++i) {
            free(l->refs[i].data_bytes);
            l->refs[i].data_bytes = NULL;
            l->refs[i].data_len = 0;
        }
        free(l->refs);
    }
    l->refs = NULL;
    l->count = 0;
    l->cap = 0;
}

void wf_ref_move(wf_ref *dst, wf_ref *src) {
    if (dst == NULL || src == NULL || dst == src) return;
    *dst = *src;
    src->data_bytes = NULL;
    src->data_len = 0;
    src->is_data = 0;
}



int wf_supported_format(const char *fmt) {
    if (fmt == NULL) return 0;
    if (fmt[0] == '\0') return 1;   /* no hint: fetch, sniff magic at receipt */
    /* The base token: `woff2-variations` and `woff2 supports variations` (which the
     * scanner may have truncated) name the woff2 container. */
    size_t n = 0;
    while (fmt[n] != '\0' && fmt[n] != ' ' && fmt[n] != '-') ++n;
    return ci_eq_span(fmt, n, "woff") || ci_eq_span(fmt, n, "woff2")
        || ci_eq_span(fmt, n, "truetype") || ci_eq_span(fmt, n, "opentype");
}

/* Grows out for one more ref. Returns the slot, or NULL (full/OOM). */
static wf_ref *emit_slot(wf_list *out) {
    if (out->count >= WF_MAX_REFS) return NULL;
    if (out->count >= out->cap) {
        size_t nc = (out->cap != 0) ? out->cap * 2 : 8;
        if (nc > WF_MAX_REFS) nc = WF_MAX_REFS;
        wf_ref *g = (wf_ref *)realloc(out->refs, nc * sizeof *g);
        if (g == NULL) return NULL;
        out->refs = g;
        out->cap = nc;
    }
    wf_ref *r = &out->refs[out->count++];
    memset(r, 0, sizeof *r);
    return r;
}

static void emit_family_format(wf_ref *r, const char *family, const char *format) {
    size_t fl = strlen(family);
    if (fl >= WF_FAMILY_MAX) fl = WF_FAMILY_MAX - 1;
    memcpy(r->family, family, fl);
    r->family[fl] = '\0';
    if (format != NULL) {
        size_t xl = strlen(format);
        if (xl >= WF_FORMAT_MAX) xl = WF_FORMAT_MAX - 1;
        for (size_t i = 0; i < xl; ++i) r->format[i] = (char)lower_ch(format[i]);
        r->format[xl] = '\0';
    } else {
        r->format[0] = '\0';
    }
}

/* True when span[0,slen) is a data: URL (case-insensitive scheme). */
static int span_is_data(const char *span, size_t slen) {
    static const char pre[] = "data:";
    if (slen < sizeof pre - 1) return 0;
    for (size_t i = 0; i < sizeof pre - 1; ++i) {
        char a = span[i], b = pre[i];
        if (a >= 'A' && a <= 'Z') a = (char)(a + 32);
        if (a != b) return 0;
    }
    return 1;
}

/* Appends one https ref; drops silently past WF_MAX_REFS (bounded, fail closed). */
static void emit(wf_list *out, const char *family,
                 const char *url, size_t ulen,
                 const char *format, int bold, int italic, int subset) {
    if (family == NULL || family[0] == '\0') return;
    if (url == NULL || ulen == 0 || ulen >= WF_URL_MAX) return;
    wf_ref *r = emit_slot(out);
    if (r == NULL) return;
    emit_family_format(r, family, format);
    memcpy(r->url, url, ulen);
    r->url[ulen] = '\0';
    r->bold = bold ? 1 : 0;
    r->italic = italic ? 1 : 0;
    r->subset = subset;
}

/* Appends one data: ref, decoding the bytes NOW (a data: URL never fits url[];
 * the bytes ride the ref instead). Garbage/oversize decodes emit nothing. */
static void emit_data(wf_list *out, const char *family,
                      const char *span, size_t slen,
                      const char *format, int bold, int italic, int subset) {
    if (family == NULL || family[0] == '\0') return;
    if (span == NULL || slen == 0 || slen > WF_DATA_URL_MAX) return;
    char *tmp = (char *)malloc(slen + 1);
    if (tmp == NULL) return;
    memcpy(tmp, span, slen);
    tmp[slen] = '\0';
    uint8_t *bytes = NULL;
    size_t bn = 0;
    char mime[128];
    int ok = (du_decode(tmp, mime, sizeof mime, &bytes, &bn) == DU_OK)
             && bn > 0 && bn <= WF_MAX_FACE_BYTES;
    free(tmp);
    if (!ok) {
        free(bytes);
        return;
    }
    wf_ref *r = emit_slot(out);
    if (r == NULL) {
        free(bytes);
        return;
    }
    emit_family_format(r, family, format);
    r->url[0] = '\0';
    r->bold = bold ? 1 : 0;
    r->italic = italic ? 1 : 0;
    r->subset = subset;
    r->is_data = 1;
    r->data_bytes = bytes;
    r->data_len = bn;
}

/* One hexadecimal run of a unicode-range token; '?' is a wildcard digit (lo takes 0, hi F). */
static size_t range_hex(const char *s, size_t n, unsigned long *lo, unsigned long *hi) {
    size_t i = 0;
    *lo = *hi = 0;
    for (; i < n && i < 6; ++i) {
        int c = lower_ch(s[i]);
        unsigned v;
        if (c >= '0' && c <= '9') v = (unsigned)(c - '0');
        else if (c >= 'a' && c <= 'f') v = (unsigned)(c - 'a') + 10u;
        else if (c == '?') { *lo *= 16u; *hi = *hi * 16u + 15u; continue; }
        else break;
        *lo = *lo * 16u + v;
        *hi = *hi * 16u + v;
    }
    return i;
}

/* Whether a unicode-range value (CSS Fonts 4 4.5) holds cp. One with no readable range is invalid,
 * so the descriptor does not apply and every character is covered. */
static int range_covers(const char *s, size_t n, unsigned long cp) {
    int any = 0;
    size_t i = 0;
    while (i < n) {
        if (lower_ch(s[i]) != 'u' || i + 1 >= n || s[i + 1] != '+') { ++i; continue; }
        i += 2;
        unsigned long lo, hi, lo2, hi2;
        size_t k = range_hex(s + i, n - i, &lo, &hi);
        if (k == 0) continue;
        i += k;
        if (i < n && s[i] == '-') {
            k = range_hex(s + i + 1, n - i - 1, &lo2, &hi2);
            if (k != 0) { hi = hi2; i += 1 + k; }
        }
        any = 1;
        if (cp >= lo && cp <= hi) return 1;
    }
    return !any;
}

static int has_face(const wf_list *l, const char *family, int bold, int italic) {
    for (size_t i = 0; i < l->count; ++i)
        if (l->refs[i].bold == bold && l->refs[i].italic == italic &&
            strcmp(l->refs[i].family, family) == 0) return 1;
    return 0;
}

/* Parses one @font-face {...} body (bstart..bend, braces excluded) into the
 * block's family/weight/style, then emits one ref per url() in src, in order.
 * A block without a usable family emits nothing. Malformed pieces are skipped,
 * never aborting the scan. */
static void scan_face_block(const char *s, size_t bstart, size_t bend,
                            wf_list *out, int *exact_out) {
    char family[WF_FAMILY_MAX];
    family[0] = '\0';
    int bold = 0, italic = 0, subset = 0, exact = 1;
    size_t j = bstart;
    /* Pass 1: descriptors (family first, so src entries below inherit them). */
    while (j < bend) {
        while (j < bend && (is_ws(s[j]) || s[j] == ';')) ++j;
        if (j >= bend) break;
        size_t pstart = j;
        while (j < bend && s[j] != ':' && s[j] != ';' && s[j] != '{' && s[j] != '}') ++j;
        if (j >= bend || s[j] != ':') {
            /* Junk to the next separator, and PAST it: stopping on a '}' without
             * consuming it re-entered this branch at the same byte forever (a stray
             * brace inside the block is all it took). Every turn of the loop must
             * advance j. */
            while (j < bend && s[j] != ';' && s[j] != '}') ++j;
            if (j < bend) ++j;
            continue;
        }
        /* Trim the name for comparison (pstart..j). */
        size_t na = pstart, nb = j;
        while (na < nb && is_ws(s[na])) ++na;
        while (nb > na && is_ws(s[nb - 1])) --nb;
        size_t vstart = j + 1;
        /* Value ends at ';' or at a paren-aware boundary (a data: URL holds
         * inner semicolons, so track depth and quotes). */
        size_t vend = vstart;
        {
            int depth = 0;
            char quote = 0;
            while (vend < bend) {
                char c = s[vend];
                if (quote != 0) {
                    if (c == quote) quote = 0;
                } else if (c == '"' || c == '\'') {
                    quote = c;
                } else if (c == '(') {
                    ++depth;
                } else if (c == ')') {
                    if (depth > 0) --depth;
                } else if (c == ';' && depth == 0) {
                    break;
                }
                ++vend;
            }
        }
        size_t nlen = nb - na;
        if (nlen == 10) {
            char nm[11];
            for (size_t k = 0; k < 10; ++k) nm[k] = (char)lower_ch(s[na + k]);
            nm[10] = '\0';
            if (memcmp(nm, "font-style", 10) == 0) {
                char tmp[32];
                copy_trim(s, vstart, vend, tmp, sizeof tmp);
                if (ci_eq_span(tmp, strlen(tmp), "italic")
                    || ci_eq_span(tmp, strlen(tmp), "oblique"))
                    italic = 1;
            }
        } else if (nlen == 11) {
            char nm[12];
            for (size_t k = 0; k < 11; ++k) nm[k] = (char)lower_ch(s[na + k]);
            nm[11] = '\0';
            if (memcmp(nm, "font-family", 11) == 0) {
                /* First name only (stacks are selection's job, out of scope):
                 * up to the first top-level comma, quotes stripped. */
                size_t vs = vstart, ve = vend;
                while (vs < ve && is_ws(s[vs])) ++vs;
                while (ve > vs && is_ws(s[ve - 1])) --ve;
                {
                    int d2 = 0;
                    char q2 = 0;
                    size_t k = vs;
                    while (k < ve) {
                        char c = s[k];
                        if (q2 != 0) { if (c == q2) q2 = 0; }
                        else if (c == '"' || c == '\'') q2 = c;
                        else if (c == '(') ++d2;
                        else if (c == ')') { if (d2 > 0) --d2; }
                        else if (c == ',' && d2 == 0) break;
                        ++k;
                    }
                    ve = k;
                }
                while (vs < ve && is_ws(s[vs])) ++vs;
                while (ve > vs && is_ws(s[ve - 1])) --ve;
                if (ve > vs && (s[vs] == '"' || s[vs] == '\'')) {
                    char q = s[vs];
                    ++vs;
                    if (ve > vs && s[ve - 1] == q) --ve;
                }
                if (ve > vs) {
                    size_t fl = ve - vs;
                    if (fl >= WF_FAMILY_MAX) fl = WF_FAMILY_MAX - 1;
                    memcpy(family, s + vs, fl);
                    family[fl] = '\0';
                }
            } else if (memcmp(nm, "font-weight", 11) == 0) {
                char tmp[32];
                copy_trim(s, vstart, vend, tmp, sizeof tmp);
                if (ci_eq_span(tmp, strlen(tmp), "bold")) {
                    bold = 1;
                } else {
                    /* Numeric 100..900: >= 600 is bold. */
                    size_t q = 0;
                    if (tmp[0] == '+') q = 1;
                    long v = 0;
                    int digits = 0;
                    while (tmp[q] >= '0' && tmp[q] <= '9') {
                        v = v * 10 + (tmp[q] - '0');
                        if (v > 9000) break;
                        ++q;
                        digits = 1;
                    }
                    if (digits && tmp[q] == '\0') {
                        bold = v >= 600;
                        exact = v == 400 || v == 700;
                        if (!exact && v >= 100 && v <= 900 && v % 100 == 0) exact = -(int)v;
                    }
                }
            }
            /* Any other 11-char name: not tracked, still consumed. */
        } else if (nlen == 13 && ci_eq_span(s + na, 13, "unicode-range")) {
            subset = !range_covers(s + vstart, vend - vstart, 'a');
        }
        j = (vend < bend) ? vend + 1 : bend;
    }
    *exact_out = exact;
    if (family[0] == '\0') return;
    if (subset && has_face(out, family, bold, italic)) return;
    /* Pass 2: every url() in src:, in order, with its format() hint. */
    j = bstart;
    while (j < bend) {
        /* Find "src" as a declaration name (not inside another word). */
        size_t k = j;
        int found = 0;
        while (k < bend) {
            if ((k == bstart || s[k - 1] == ';' || is_ws(s[k - 1]) || s[k - 1] == '{')
                && lower_ch(s[k]) == 's' && k + 3 < bend
                && lower_ch(s[k + 1]) == 'r' && lower_ch(s[k + 2]) == 'c'
                && (s[k + 3] == ':' || is_ws(s[k + 3]))) {
                found = 1;
                break;
            }
            ++k;
        }
        if (!found) break;
        /* Value span: to ';' at depth 0 (a data: URL holds inner semicolons). */
        size_t vs = k + 3;
        while (vs < bend && s[vs] != ':') ++vs;
        if (vs < bend) ++vs;
        size_t ve = vs;
        {
            int depth = 0;
            char quote = 0;
            while (ve < bend) {
                char c = s[ve];
                if (quote != 0) { if (c == quote) quote = 0; }
                else if (c == '"' || c == '\'') quote = c;
                else if (c == '(') ++depth;
                else if (c == ')') { if (depth > 0) --depth; }
                else if (c == ';' && depth == 0) break;
                ++ve;
            }
        }
        /* Walk url(...) entries; each may carry format(...). */
        size_t u = vs;
        while (u < ve) {
            /* Next url( (case-insensitive), not local(. */
            size_t f = ve;
            for (size_t q = u; q + 4 < ve + 1; ++q) {
                if (q + 4 <= ve && lower_ch(s[q]) == 'u' && lower_ch(s[q + 1]) == 'r'
                    && lower_ch(s[q + 2]) == 'l' && s[q + 3] == '(') {
                    f = q;
                    break;
                }
                if (q + 6 <= ve && lower_ch(s[q]) == 'l' && lower_ch(s[q + 1]) == 'o'
                    && lower_ch(s[q + 2]) == 'c' && lower_ch(s[q + 3]) == 'a'
                    && lower_ch(s[q + 4]) == 'l' && s[q + 5] == '(') {
                    /* Skip local(...) entirely (never a fetch). */
                    int d2 = 1;
                    q += 6;
                    while (q < ve && d2 > 0) {
                        if (s[q] == '(') ++d2;
                        else if (s[q] == ')') --d2;
                        ++q;
                    }
                    u = q;
                    f = ve;
                    break;
                }
            }
            if (f >= ve) break;
            /* An opening quote is consumed up front, so the span holds the
             * URL proper; an unterminated quote ends at the value end (CSS
             * Syntax closes strings at EOF), never emitting a stray ". */
            size_t us = f + 4, ue = us;
            {
                char qq = 0;
                if (ue < ve && (s[ue] == '"' || s[ue] == '\'')) {
                    qq = s[ue];
                    us = ++ue;
                }
                while (ue < ve && (qq != 0 ? s[ue] != qq : s[ue] != ')')) ++ue;
            }
            size_t ua = us, ub = ue;
            while (ua < ub && is_ws(s[ua])) ++ua;
            while (ub > ua && is_ws(s[ub - 1])) --ub;
            /* Optional format(...) right after this url(...). */
            char fmt[WF_FORMAT_MAX];
            fmt[0] = '\0';
            {
                size_t q = ue;
                if (q < ve && (s[q] == '"' || s[q] == '\'')) ++q;
                if (q < ve && s[q] == ')') ++q;
                while (q < ve && (is_ws(s[q]) || s[q] == ',')) ++q;
                if (q + 7 <= ve && lower_ch(s[q]) == 'f' && lower_ch(s[q + 1]) == 'o'
                    && lower_ch(s[q + 2]) == 'r' && lower_ch(s[q + 3]) == 'm'
                    && lower_ch(s[q + 4]) == 'a' && lower_ch(s[q + 5]) == 't'
                    && s[q + 6] == '(') {
                    size_t fs = q + 7, fe = fs;
                    while (fs < ve && is_ws(s[fs])) ++fs;
                    fe = fs;
                    char fq = 0;
                    if (fe < ve && (s[fe] == '"' || s[fe] == '\'')) {
                        fq = s[fe];
                        fs = ++fe;
                    }
                    while (fe < ve && (fq != 0 ? s[fe] != fq : s[fe] != ')')) ++fe;
                    size_t fa = fs, fb = fe;
                    while (fa < fb && is_ws(s[fa])) ++fa;
                    while (fb > fa && is_ws(s[fb - 1])) --fb;
                    size_t fl = fb - fa;
                    if (fl >= WF_FORMAT_MAX) fl = WF_FORMAT_MAX - 1;
                    for (size_t t = 0; t < fl; ++t)
                        fmt[t] = (char)lower_ch(s[fa + t]);
                    fmt[fl] = '\0';
                    u = fe + 1;
                } else {
                    u = ue + 1;
                }
            }
            if (ub > ua) {
                if (span_is_data(s + ua, ub - ua))
                    emit_data(out, family, s + ua, ub - ua, fmt, bold, italic, subset);
                else
                    emit(out, family, s + ua, ub - ua, fmt, bold, italic, subset);
            }
            if (out->count >= WF_MAX_REFS) return;
        }
        j = (ve < bend) ? ve + 1 : bend;
    }
}

int wf_declares_face(const char *css, size_t len) {
    static const char AT[] = "@font-face";
    const size_t n = sizeof AT - 1;
    if (css == NULL) return 0;
    for (size_t i = 0; len >= n && i <= len - n; ++i) {
        size_t k = 0;
        while (k < n && (css[i + k] == AT[k] || (css[i + k] >= 'A' && css[i + k] <= 'Z' && css[i + k] + 32 == AT[k]))) ++k;
        if (k == n) return 1;
    }
    return 0;
}

/* The next @font-face block of css at or after *i: *at is its '@', *open its '{' and *end one past its
 * '}'. Moves *i past it. 0 when there is none, or it never closes (nothing after it is safe). */
static int next_face(const char *css, size_t len, size_t *i, size_t *at, size_t *open, size_t *end) {
    static const char AT[] = "@font-face";
    const size_t n = sizeof AT - 1;
    while (*i + n <= len) {
        size_t f = *i;
        for (; f + n <= len; ++f) {
            size_t k = 0;
            while (k < n && lower_ch(css[f + k]) == AT[k]) ++k;
            if (k == n) break;
        }
        if (f + n > len) return 0;
        size_t bs = f + n;
        while (bs < len && css[bs] != '{' && css[bs] != ';') ++bs;   /* ';': not a block at-rule */
        if (bs >= len || css[bs] != '{') { *i = f + n; continue; }
        size_t be = bs + 1;
        int depth = 1, comment = 0;
        char quote = 0;
        for (; be < len && depth > 0; ++be) {
            char c = css[be];
            if (comment) {
                if (c == '*' && be + 1 < len && css[be + 1] == '/') { comment = 0; ++be; }
            } else if (quote != 0) {
                if (c == quote) quote = 0;
            } else if (c == '/' && be + 1 < len && css[be + 1] == '*') {
                comment = 1;
                ++be;
            } else if (c == '"' || c == '\'') {
                quote = c;
            } else if (c == '{') {
                ++depth;
            } else if (c == '}') {
                --depth;
            }
        }
        if (depth != 0) return 0;
        *at = f;
        *open = bs;
        *end = be;
        *i = be;
        return 1;
    }
    return 0;
}

int wf_scan(const char *css, size_t len, wf_list *out) {
    if (css == NULL || out == NULL) return -1;
    out->refs = NULL;
    out->count = 0;
    out->cap = 0;
    size_t i = 0, at = 0, bs = 0, be = 0;
    while (out->count < WF_MAX_REFS && next_face(css, len, &i, &at, &bs, &be)) {
        size_t had = out->count;
        int exact = 1;
        scan_face_block(css, bs + 1, be - 1, out, &exact);
        for (; had < out->count; ++had) {
            out->refs[had].exact = exact > 0;
            out->refs[had].weight = exact < 0 ? -exact : 0;
        }
    }
    return 0;
}

unsigned wf_weights_used(const char *css, size_t len) {
    unsigned mask = 0;
    size_t i = 0, at = 0, bs = 0, be = 0, face = 0, face_end = 0;
    int more = css != NULL && next_face(css, len, &i, &at, &bs, &be);
    face = more ? at : len;
    face_end = more ? be : len;
    for (size_t k = 0; css != NULL && k + 7 < len; ++k) {
        while (more && k >= face_end) {
            more = next_face(css, len, &i, &at, &bs, &be);
            face = more ? at : len;
            face_end = more ? be : len;
        }
        if (k >= face && k < face_end) { k = face_end - 1; continue; }     /* a descriptor, not a use */
        const char c = (char)(css[k] | 0x20);
        size_t p;
        if (c == 'w' && ci_eq_span(css + k, 6, "weight")) p = k + 6;       /* font-weight and the variables it reads */
        else if (c == 'f' && ci_eq_span(css + k, 5, "font:")) p = k + 4;
        else continue;
        const int shorthand = css[p] == ':';
        while (p < len && (isalnum((unsigned char)css[p]) || css[p] == '-' || css[p] == '_')) ++p;
        while (p < len && (css[p] == ' ' || css[p] == '\t')) ++p;
        if (p >= len || css[p] != ':') continue;
        for (size_t end = (len - p > 48) ? p + 48 : len; p < end && css[p] != ';' && css[p] != '}'; ++p) {
            const char after = (p + 3 < len) ? css[p + 3] : ' ';
            if (p + 2 < len && css[p] >= '1' && css[p] <= '9' && css[p + 1] == '0' && css[p + 2] == '0'
                && (css[p - 1] == ' ' || css[p - 1] == ':') && !isalnum((unsigned char)after)
                && after != '.' && after != '%')
                mask |= 1u << (css[p] - '0');
            else if (!shorthand && css[p] == ',') break;
        }
    }
    return mask;
}

char *wf_only_faces(const char *css, size_t len, size_t *out_len) {
    size_t n = 0, i = 0, at = 0, bs = 0, be = 0;
    *out_len = 0;
    if (css == NULL) return NULL;
    while (next_face(css, len, &i, &at, &bs, &be)) n += be - at + 1;   /* disjoint blocks: at most 2 * len */
    char *t = (n < (size_t)-1) ? (char *)malloc(n + 1) : NULL;
    if (t == NULL) return NULL;
    size_t w = 0;
    for (i = 0; w < n && next_face(css, len, &i, &at, &bs, &be) && be - at < n - w; t[w++] = '\n') {
        memcpy(t + w, css + at, be - at);
        w += be - at;
    }
    t[w] = '\0';
    *out_len = w;
    return t;
}

static unsigned long long block_hash(const char *s, size_t n) {
    unsigned long long h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) h = (h ^ (unsigned char)s[i]) * 1099511628211ull;
    return h;
}

size_t wf_new_faces(const char *css, size_t len, wf_seen *seen, char **out) {
    *out = NULL;
    if (css == NULL || seen == NULL) return 0;
    char *t = NULL;
    size_t tn = 0, i = 0, at = 0, bs = 0, be = 0;
    while (seen->n < WF_SEEN_MAX && next_face(css, len, &i, &at, &bs, &be)) {
        const size_t n = be - at;
        unsigned long long h = block_hash(css + at, n);
        size_t k = 0;
        while (k < seen->n && seen->hash[k] != h) ++k;
        if (k < seen->n || n > WF_NEW_MAX_BYTES - tn - 1) continue;
        char *g = (char *)realloc(t, tn + n + 2);
        if (g == NULL) break;
        t = g;
        memcpy(t + tn, css + at, n);
        tn += n;
        t[tn++] = '\n';
        t[tn] = '\0';
        seen->hash[seen->n++] = h;
        if (tn + 1 >= WF_NEW_MAX_BYTES) break;
    }
    *out = t;
    return tn;
}
