/* svg_render — inline <svg> markup -> a bounded list of geometric shapes.
 *
 * PURE: no I/O, no allocation, no globals. See spec/svg_render.md.
 *
 * The accepted grammar deliberately contains NO element or attribute that can name
 * an external resource. <foreignObject>, <script> and <style> are dropped with their
 * whole subtree; <use>, gradients and clips only resolve `#id` inside this markup, and
 * <image> only records a data: payload, so a parsed SVG structurally cannot fetch,
 * execute or leak.
 * That is what lets inline SVG paint unconditionally while <img> stays gated. A
 * <style> body is still READ, as bounded simple rules fed to the same presentation
 * property path as style="" (section 4b of the spec): no new capability.
 */

#include "svg_render.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

#include "css_color.h"
#include "css_length.h"

/* --- small scanning helpers (no locale, no allocation) --- */

static int sv_is_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == '\v';
}

static int sv_is_digit(char c) { return c >= '0' && c <= '9'; }

static char sv_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

/* Case-insensitive compare of the span [s, s+n) against a NUL-terminated literal. */
static int sv_span_eq(const char *s, size_t n, const char *lit) {
    size_t i = 0;
    for (; i < n; ++i) {
        if (lit[i] == '\0') return 0;
        if (sv_lower(s[i]) != sv_lower(lit[i])) return 0;
    }
    return lit[i] == '\0';
}

/* Parses a decimal number at s[*i]; returns 1 and advances *i on success.
 * Accepts a leading sign, a fraction and an exponent -- the SVG number grammar.
 * Rejects (returns 0) anything else, leaving *i where it was: a malformed value
 * degrades to its default instead of poisoning the shape. */
static int sv_number(const char *s, size_t n, size_t *i, double *out) {
    size_t p = *i;
    while (p < n && sv_is_space(s[p])) ++p;
    size_t start = p;
    int neg = 0;
    if (p < n && (s[p] == '+' || s[p] == '-')) { neg = (s[p] == '-'); ++p; }
    double v = 0.0;
    int any = 0;
    while (p < n && sv_is_digit(s[p])) { v = v * 10.0 + (s[p] - '0'); ++p; any = 1; }
    if (p < n && s[p] == '.') {
        ++p;
        double f = 0.1;
        while (p < n && sv_is_digit(s[p])) { v += (s[p] - '0') * f; f *= 0.1; ++p; any = 1; }
    }
    if (!any) { *i = start; return 0; }
    if (p < n && (s[p] == 'e' || s[p] == 'E')) {
        size_t q = p + 1;
        int eneg = 0;
        if (q < n && (s[q] == '+' || s[q] == '-')) { eneg = (s[q] == '-'); ++q; }
        int edig = 0, ev = 0;
        while (q < n && sv_is_digit(s[q]) && ev < 1000) { ev = ev * 10 + (s[q] - '0'); ++q; edig = 1; }
        if (edig) {
            /* Bounded: a hostile exponent must not spin or produce inf. */
            if (ev > 300) ev = 300;
            double m = pow(10.0, eneg ? -(double)ev : (double)ev);
            v *= m;
            p = q;
        }
    }
    if (neg) v = -v;
    if (!isfinite(v)) v = 0.0;
    *out = v;
    *i = p;
    return 1;
}

/* Skips one separator run (whitespace and/or a single comma) in a coordinate list. */
static void sv_sep(const char *s, size_t n, size_t *i) {
    while (*i < n && sv_is_space(s[*i])) ++*i;
    if (*i < n && s[*i] == ',') ++*i;
    while (*i < n && sv_is_space(s[*i])) ++*i;
}

/* --- attribute lookup ---------------------------------------------------- */

/* One attribute of the tag currently being scanned. */
typedef struct sv_attr {
    const char *name; size_t nlen;
    const char *val;  size_t vlen;
} sv_attr;

#define SV_MAX_ATTRS 32

/* Value of attribute `name` among the parsed attrs, or NULL. */
static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len) {
    for (size_t i = 0; i < nat; ++i) {
        if (sv_span_eq(at[i].name, at[i].nlen, name)) { *len = at[i].vlen; return at[i].val; }
    }
    return NULL;
}

/* Numeric attribute, or `dflt` when absent/malformed. Unit suffixes (px, pt, %) are
 * ignored: the leading number is what the geometry uses. */
static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt) {
    size_t vl = 0;
    const char *v = sv_attr_get(at, nat, name, &vl);
    if (v == NULL) return dflt;
    size_t i = 0;
    double out = 0.0;
    if (!sv_number(v, vl, &i, &out)) return dflt;
    return out;
}

/* Copies a span into a NUL-terminated scratch buffer, trimmed. Returns 0 when it
 * does not fit (the caller then treats the value as absent -- fail closed). */
static int sv_span_copy(const char *s, size_t n, char *dst, size_t cap) {
    while (n > 0 && sv_is_space(*s)) { ++s; --n; }
    while (n > 0 && sv_is_space(s[n - 1])) --n;
    if (n + 1 > cap) return 0;
    memcpy(dst, s, n);
    dst[n] = '\0';
    return 1;
}

/* The root's `width`/`height` in px: a bare number or any <length> (SVG 2 8.1), the last one written.
 * 0 when there is none, it is not a length, or it is a percentage: no size of its own. */
static double sv_root_len(const sv_attr *at, size_t nat, const char *name) {
    for (size_t i = nat; i-- > 0; ) {
        if (!sv_span_eq(at[i].name, at[i].nlen, name)) continue;
        char v[32];
        size_t k = 0;
        double num = 0.0, px = 0.0;
        if (!sv_span_copy(at[i].val, at[i].vlen, v, sizeof v)) return sv_attr_num(at + i, 1, name, 0.0);
        if (!sv_number(v, strlen(v), &k, &num)) return 0.0;
        if (v[k] == '\0') return num;
        cl_ctx cx = cl_ctx_initial();
        return cl_resolve(v, &cx, &px) == CL_OK ? px : 0.0;
    }
    return 0.0;
}

/* Parses a paint value ("none" | "currentColor" | any CSS colour) into the packed
 * form the shapes carry: >= 0 RGB, -1 none, CC_COLOR_CURRENT currentColor.
 * Anything unrecognised becomes -1: no paint, never a fetch. A `url(#id)` server is the
 * caller's (sv_url_ref); its fallback colour is read here. */
static int sv_paint(const char *v, size_t vlen, int dflt) {
    char buf[64];
    size_t u = 0;
    while (u < vlen && sv_is_space(v[u])) ++u;
    if (vlen - u > 4 && sv_span_eq(v + u, 4, "url(")) {
        while (u < vlen && v[u] != ')') ++u;
        if (u >= vlen) return -1;
        v += u + 1; vlen -= u + 1;
        dflt = -1;
    }
    if (!sv_span_copy(v, vlen, buf, sizeof buf)) return dflt;
    if (buf[0] == '\0') return dflt;
    if (sv_span_eq(buf, strlen(buf), "none")) return -1;
    if (sv_span_eq(buf, strlen(buf), "transparent")) return -1;
    cc_rgb c;
    cc_status st = cc_parse(buf, &c);
    if (st == CC_OK) return cc_pack(c);
    if (st == CC_CURRENT_COLOR) return CC_COLOR_CURRENT;
    return -1;
}

typedef struct sv_span { const char *s; size_t n; } sv_span;

/* The id of a same-document reference: `url(#id)`, `url("#id")` or a bare `#id`. Empty otherwise. */
static sv_span sv_url_ref(const char *v, size_t n) {
    sv_span none = { NULL, 0 };
    size_t i = 0;
    while (i < n && sv_is_space(v[i])) ++i;
    if (n - i > 4 && sv_span_eq(v + i, 4, "url(")) i += 4;
    while (i < n && (sv_is_space(v[i]) || v[i] == '"' || v[i] == '\'' || v[i] == '&')) {
        if (v[i] == '&') {                     /* &quot; / &#39; around the fragment */
            while (i < n && v[i] != ';') ++i;
        }
        if (i < n) ++i;
    }
    if (i >= n || v[i] != '#') return none;
    size_t st = ++i;
    while (i < n && v[i] != ')' && v[i] != '"' && v[i] != '\'' && v[i] != '&' && !sv_is_space(v[i])) ++i;
    if (i == st) return none;
    return (sv_span){ v + st, i - st };
}

/* --- inherited presentation state --------------------------------------- */

/* The presentation context an element inherits from its <g> chain, plus the
 * accumulated transform. Copied by value at each level, so a group can never leak
 * its state to a later sibling. */
typedef struct sv_ctx {
    int    fill, stroke;
    double stroke_w;
    int    opacity, fill_opacity, stroke_opacity;
    int    fill_even_odd;
    int    linecap, linejoin;
    int    ndash;
    double dash[SV_MAX_DASHES], dash_offset;
    double font_size;
    double m[6];
    sv_span fill_ref, stroke_ref;    /* the `#id` of a url() paint server */
    sv_span clip_path;               /* the data of this element's own `clip-path: path()` */
    int     clip_path_eo;
    sv_span clip_ref, mask_ref, filter_ref;   /* this element's own (not inherited) */
    int tint;                        /* colour of the overlay filter in force, -1 none */
    int clip;                        /* sv_clip in force, -1 none */
} sv_ctx;

static void sv_mat_identity(double *m) {
    m[0] = 1.0; m[1] = 0.0; m[2] = 0.0; m[3] = 1.0; m[4] = 0.0; m[5] = 0.0;
}

/* out = a * b  (apply b first, then a -- Cairo/SVG convention). */
static void sv_mat_mul(const double *a, const double *b, double *out) {
    double r[6];
    r[0] = a[0] * b[0] + a[2] * b[1];
    r[1] = a[1] * b[0] + a[3] * b[1];
    r[2] = a[0] * b[2] + a[2] * b[3];
    r[3] = a[1] * b[2] + a[3] * b[3];
    r[4] = a[0] * b[4] + a[2] * b[5] + a[4];
    r[5] = a[1] * b[4] + a[3] * b[5] + a[5];
    memcpy(out, r, sizeof r);
}

/* Parses a `transform` list and composes it onto ctx->m. Unknown functions are
 * skipped; a malformed argument list ends the parse with what was composed. */
static void sv_parse_transform(const char *s, size_t n, double *m) {
    size_t i = 0;
    while (i < n) {
        while (i < n && (sv_is_space(s[i]) || s[i] == ',')) ++i;
        size_t ns = i;
        while (i < n && s[i] != '(' && !sv_is_space(s[i])) ++i;
        size_t nlen = i - ns;
        while (i < n && sv_is_space(s[i])) ++i;
        if (i >= n || s[i] != '(') break;
        ++i;
        double arg[6];
        size_t na = 0;
        while (na < 6 && i < n) {
            size_t save = i;
            double v = 0.0;
            if (!sv_number(s, n, &i, &v)) { i = save; break; }
            arg[na++] = v;
            sv_sep(s, n, &i);
        }
        while (i < n && s[i] != ')') ++i;
        if (i < n) ++i;

        double t[6];
        sv_mat_identity(t);
        if (sv_span_eq(s + ns, nlen, "translate") && na >= 1) {
            t[4] = arg[0];
            t[5] = (na >= 2) ? arg[1] : 0.0;
        } else if (sv_span_eq(s + ns, nlen, "scale") && na >= 1) {
            t[0] = arg[0];
            t[3] = (na >= 2) ? arg[1] : arg[0];
        } else if (sv_span_eq(s + ns, nlen, "rotate") && na >= 1) {
            double r = arg[0] * 3.14159265358979323846 / 180.0;
            double cs = cos(r), sn = sin(r);
            if (na >= 3) {
                /* rotate(a, cx, cy) == translate(c) rotate(a) translate(-c) */
                double pre[6] = { 1, 0, 0, 1, arg[1], arg[2] };
                double rot[6] = { cs, sn, -sn, cs, 0, 0 };
                double post[6] = { 1, 0, 0, 1, -arg[1], -arg[2] };
                sv_mat_mul(pre, rot, t);
                sv_mat_mul(t, post, t);
            } else {
                t[0] = cs; t[1] = sn; t[2] = -sn; t[3] = cs;
            }
        } else if (sv_span_eq(s + ns, nlen, "skewx") && na >= 1) {
            t[2] = tan(arg[0] * 3.14159265358979323846 / 180.0);
        } else if (sv_span_eq(s + ns, nlen, "skewy") && na >= 1) {
            t[1] = tan(arg[0] * 3.14159265358979323846 / 180.0);
        } else if (sv_span_eq(s + ns, nlen, "matrix") && na >= 6) {
            for (int k = 0; k < 6; ++k) t[k] = arg[k];
        } else {
            continue;   /* unknown function: identity, keep scanning */
        }
        sv_mat_mul(m, t, m);
    }
}

/* Reads one `name:value` declaration out of a style="" attribute. Returns 0 at the
 * end. Only the presentation properties this module honours are looked up by the
 * caller, so an unknown declaration is simply skipped. */
static int sv_style_next(const char *s, size_t n, size_t *i,
                         const char **np, size_t *nl,
                         const char **vp, size_t *vl) {
    while (*i < n && (sv_is_space(s[*i]) || s[*i] == ';')) ++*i;
    if (*i >= n) return 0;
    size_t ns = *i;
    while (*i < n && s[*i] != ':' && s[*i] != ';') ++*i;
    size_t ne = *i;
    if (*i >= n || s[*i] != ':') {      /* no value: an empty name the callers skip */
        while (*i < n && s[*i] != ';') ++*i;
        *np = s + ns; *nl = 0; *vp = s + ns; *vl = 0;
        return 1;
    }
    ++*i;
    size_t vs = *i;
    while (*i < n && s[*i] != ';') ++*i;
    size_t ve = *i;
    while (ne > ns && sv_is_space(s[ne - 1])) --ne;
    while (vs < ve && sv_is_space(s[vs])) ++vs;
    while (ve > vs && sv_is_space(s[ve - 1])) --ve;
    *np = s + ns; *nl = ne - ns;
    *vp = s + vs; *vl = ve - vs;
    return 1;
}

/* stroke-dasharray (SVG 2 13.5.6): none, or lengths in user units; a negative one, a percentage or
 * more than SV_MAX_DASHES draw a solid line, and so does a list that adds up to nothing. */
static void sv_parse_dashes(const char *v, size_t vl, sv_ctx *ctx) {
    double d[SV_MAX_DASHES], sum = 0.0;
    int n = 0;
    ctx->ndash = 0;
    for (size_t i = 0;;) {
        while (i < vl && (v[i] == ' ' || v[i] == ',' || v[i] == '\t' || v[i] == '\n' || v[i] == '\r')) ++i;
        if (i >= vl) break;
        if (n == SV_MAX_DASHES || !sv_number(v, vl, &i, &d[n]) || !(d[n] >= 0.0)) return;
        if (i + 1 < vl && v[i] == 'p' && v[i + 1] == 'x') i += 2;
        if (i < vl && v[i] != ' ' && v[i] != ',' && v[i] != '\t' && v[i] != '\n' && v[i] != '\r') return;
        sum += d[n++];
    }
    if (!(sum > 0.0)) return;
    memcpy(ctx->dash, d, (size_t)n * sizeof *d);
    ctx->ndash = n;
}

/* The quoted data of `path([evenodd|nonzero,] "...")` (CSS Shapes 1), empty when v is anything else. */
static sv_span sv_path_fn(const char *v, size_t n, int *even_odd) {
    const sv_span none = { NULL, 0 };
    *even_odd = 0;
    if (n < 6 || !sv_span_eq(v, 5, "path(")) return none;
    size_t i = 5;
    while (i < n && sv_is_space(v[i])) ++i;
    if (i + 7 < n && (sv_span_eq(v + i, 7, "evenodd") || sv_span_eq(v + i, 7, "nonzero"))) {
        *even_odd = sv_span_eq(v + i, 7, "evenodd");
        i += 7;
        while (i < n && (sv_is_space(v[i]) || v[i] == ',')) ++i;
    }
    if (i >= n || (v[i] != '"' && v[i] != '\'')) return none;
    size_t s = i + 1, e = s;
    while (e < n && v[e] != v[i]) ++e;
    return e < n ? (sv_span){ v + s, e - s } : none;
}

/* Applies one presentation property (from an attribute or from style="") to ctx. */
static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,
                          const char *v, size_t vl) {
    if (sv_span_eq(nm, nl, "fill")) {
        ctx->fill = sv_paint(v, vl, ctx->fill);
        ctx->fill_ref = sv_url_ref(v, vl);
    } else if (sv_span_eq(nm, nl, "stroke")) {
        ctx->stroke = sv_paint(v, vl, ctx->stroke);
        ctx->stroke_ref = sv_url_ref(v, vl);
    } else if (sv_span_eq(nm, nl, "stroke-width")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x) && x >= 0.0) ctx->stroke_w = x;
    } else if (sv_span_eq(nm, nl, "opacity")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x)) {
            if (x < 0.0) x = 0.0;
            if (x > 1.0) x = 1.0;
            ctx->opacity = (int)(x * 100.0 + 0.5);
        }
    } else if (sv_span_eq(nm, nl, "fill-opacity")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x)) {
            if (x < 0.0) x = 0.0;
            if (x > 1.0) x = 1.0;
            ctx->fill_opacity = (int)(x * 100.0 + 0.5);
        }
    } else if (sv_span_eq(nm, nl, "stroke-opacity")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x)) {
            if (x < 0.0) x = 0.0;
            if (x > 1.0) x = 1.0;
            ctx->stroke_opacity = (int)(x * 100.0 + 0.5);
        }
    } else if (sv_span_eq(nm, nl, "clip-path")) {
        ctx->clip_ref = sv_url_ref(v, vl);
        ctx->clip_path = sv_path_fn(v, vl, &ctx->clip_path_eo);
    } else if (sv_span_eq(nm, nl, "mask")) {
        ctx->mask_ref = sv_url_ref(v, vl);
    } else if (sv_span_eq(nm, nl, "filter")) {
        ctx->filter_ref = sv_url_ref(v, vl);
    } else if (sv_span_eq(nm, nl, "fill-rule") || sv_span_eq(nm, nl, "clip-rule")) {
        ctx->fill_even_odd = sv_span_eq(v, vl, "evenodd") ? 1 : 0;
    } else if (sv_span_eq(nm, nl, "stroke-linecap")) {
        ctx->linecap = sv_span_eq(v, vl, "round") ? 1 : sv_span_eq(v, vl, "square") ? 2 : 0;
    } else if (sv_span_eq(nm, nl, "stroke-linejoin")) {
        ctx->linejoin = sv_span_eq(v, vl, "round") ? 1 : sv_span_eq(v, vl, "bevel") ? 2 : 0;
    } else if (sv_span_eq(nm, nl, "stroke-dasharray")) {
        sv_parse_dashes(v, vl, ctx);
    } else if (sv_span_eq(nm, nl, "stroke-dashoffset")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x)) ctx->dash_offset = x;
    } else if (sv_span_eq(nm, nl, "font-size")) {
        size_t i = 0; double x = 0.0;
        if (sv_number(v, vl, &i, &x) && x > 0.0) ctx->font_size = x;
    } else if (sv_span_eq(nm, nl, "transform")) {
        sv_parse_transform(v, vl, ctx->m);
    }
}

/* --- the SVG's own <style> (spec/svg_render.md section 4b) ------------------
 * Bounded, allocation-free: rules with one compound selector of an optional type,
 * one optional class and one optional id (comma lists split); anything with a
 * combinator, pseudo-class or attribute test is skipped, as is every at-rule. A
 * rule's declarations go through sv_apply_prop, exactly like style="": the sheet
 * adds no capability (no url() can fetch here, the same paint grammar applies). */
#define SV_MAX_RULES 128

typedef struct sv_rule {
    const char *tag, *cls, *id;     /* spans into the markup; NULL = not part of it */
    size_t      tl, cl, il;
    const char *decl;               /* the declaration block, without braces */
    size_t      dl;
    int         spec;               /* id 100, class 10, type 1 */
} sv_rule;

typedef struct sv_sheet {
    sv_rule r[SV_MAX_RULES];
    size_t  n;
} sv_sheet;

static int sv_ident_ch(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || sv_is_digit(c)
        || c == '-' || c == '_' || (unsigned char)c >= 0x80;
}

/* One selector s[0,n) (trimmed) into a rule; 0 when it is not a simple compound. */
static int sv_rule_selector(const char *s, size_t n, sv_rule *r) {
    while (n > 0 && sv_is_space(*s)) { ++s; --n; }
    while (n > 0 && sv_is_space(s[n - 1])) --n;
    if (n == 0) return 0;
    memset(r, 0, sizeof *r);
    size_t i = 0;
    if (s[0] == '*') { i = 1; }
    else if (sv_ident_ch(s[0])) {
        while (i < n && sv_ident_ch(s[i])) ++i;
        r->tag = s; r->tl = i; r->spec += 1;
    }
    while (i < n) {
        char k = s[i++];
        size_t st = i;
        while (i < n && sv_ident_ch(s[i])) ++i;
        if (i == st) return 0;
        if (k == '.' && r->cls == NULL) { r->cls = s + st; r->cl = i - st; r->spec += 10; }
        else if (k == '#' && r->id == NULL) { r->id = s + st; r->il = i - st; r->spec += 100; }
        else return 0;
    }
    return 1;
}

/* Parses one <style> body into sh (stops silently at SV_MAX_RULES). */
static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n) {
    size_t i = 0;
    while (i < n && sh->n < SV_MAX_RULES) {
        while (i < n && sv_is_space(s[i])) ++i;
        if (i + 1 < n && s[i] == '/' && s[i + 1] == '*') {
            i += 2;
            while (i + 1 < n && !(s[i] == '*' && s[i + 1] == '/')) ++i;
            i = (i + 1 < n) ? i + 2 : n;
            continue;
        }
        if (i >= n) break;
        size_t ps = i;
        while (i < n && s[i] != '{' && s[i] != ';' && s[i] != '}') ++i;
        if (i >= n) break;
        if (s[i] != '{') { ++i; continue; }          /* `@import ...;` or junk */
        size_t pe = i++;
        size_t bs = i;
        int nest = 1;
        while (i < n && nest > 0) {
            if (s[i] == '{') ++nest;
            else if (s[i] == '}') --nest;
            ++i;
        }
        size_t be = (nest == 0) ? i - 1 : i;
        if (s[ps] == '@' || be < bs) continue;         /* at-rule: skipped whole */
        int has_nest = 0;
        for (size_t k = bs; k < be; ++k) if (s[k] == '{') { has_nest = 1; break; }
        if (has_nest) continue;
        size_t q = ps;
        for (size_t k = ps; k <= pe && sh->n < SV_MAX_RULES; ++k) {
            if (k == pe || s[k] == ',') {
                sv_rule r;
                if (sv_rule_selector(s + q, k - q, &r)) {
                    r.decl = s + bs; r.dl = be - bs;
                    sh->r[sh->n++] = r;
                }
                q = k + 1;
            }
        }
    }
}

/* Every <style>...</style> of the markup, in document order. */
static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n) {
    sh->n = 0;
    for (size_t i = 0; i + 6 < n && sh->n < SV_MAX_RULES; ++i) {
        if (m[i] != '<' || !sv_span_eq(m + i + 1, 5, "style")) continue;
        if (sv_ident_ch(m[i + 6])) continue;           /* <styles> is another tag */
        size_t j = i + 6;
        while (j < n && m[j] != '>') ++j;
        if (j >= n) return;
        size_t bs = ++j;
        while (j + 7 < n && !(m[j] == '<' && m[j + 1] == '/' && sv_span_eq(m + j + 2, 5, "style"))) ++j;
        size_t be = (j + 7 < n) ? j : n;
        sv_sheet_parse(sh, m + bs, be - bs);
        i = be;
    }
}

/* 1 when the whitespace-separated list l[0,ln) holds the token t[0,tl). */
static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl) {
    size_t i = 0;
    while (i < ln) {
        while (i < ln && sv_is_space(l[i])) ++i;
        size_t st = i;
        while (i < ln && !sv_is_space(l[i])) ++i;
        if (i - st == tl && memcmp(l + st, t, tl) == 0) return 1;
    }
    return 0;
}

static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,
                           const sv_attr *at, size_t nat) {
    if (r->tag != NULL) {
        if (r->tl != nl) return 0;
        for (size_t k = 0; k < nl; ++k)
            if (sv_lower(r->tag[k]) != sv_lower(name[k])) return 0;
    }
    if (r->cls != NULL) {
        size_t cl = 0;
        const char *c = sv_attr_get(at, nat, "class", &cl);
        if (c == NULL || !sv_has_token(c, cl, r->cls, r->cl)) return 0;
    }
    if (r->id != NULL) {
        size_t il = 0;
        const char *d = sv_attr_get(at, nat, "id", &il);
        if (d == NULL || il != r->il || memcmp(d, r->id, il) != 0) return 0;
    }
    return 1;
}

static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl) {
    size_t i = 0;
    const char *np, *vp;
    size_t nl, vl;
    while (sv_style_next(st, sl, &i, &np, &nl, &vp, &vl)) {
        if (nl > 0) sv_apply_prop(ctx, np, nl, vp, vl);
    }
}

/* Folds every presentation attribute of the current tag, then the matching rules of
 * the SVG's own <style> (ascending specificity, document order among equals), then
 * its style="", into a copy of the inherited context: the CSS cascade order. */
static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,
                              const sv_sheet *sh, const char *name, size_t tnl) {
    int group = ctx->opacity;                /* opacity does not inherit: it composes */
    ctx->opacity = 100;
    ctx->clip_ref = ctx->mask_ref = ctx->clip_path = (sv_span){ NULL, 0 };
    for (size_t i = 0; i < nat; ++i)
        sv_apply_prop(ctx, at[i].name, at[i].nlen, at[i].val, at[i].vlen);
    if (sh != NULL && sh->n > 0) {
        static const int levels[] = { 0, 1, 10, 11, 100, 101, 110, 111 };
        for (size_t lv = 0; lv < sizeof levels / sizeof levels[0]; ++lv)
            for (size_t k = 0; k < sh->n; ++k)
                if (sh->r[k].spec == levels[lv] && sv_rule_matches(&sh->r[k], name, tnl, at, nat))
                    sv_apply_decls(ctx, sh->r[k].decl, sh->r[k].dl);
    }
    size_t sl = 0;
    const char *st = sv_attr_get(at, nat, "style", &sl);
    if (st != NULL) {
        size_t i = 0;
        const char *np, *vp;
        size_t nl, vl;
        while (sv_style_next(st, sl, &i, &np, &nl, &vp, &vl)) {
            if (nl > 0) sv_apply_prop(ctx, np, nl, vp, vl);
        }
    }
    ctx->opacity = (group * ctx->opacity + 50) / 100;
}

/* The outer <svg> of inline markup: opacity and transform declared in its `style` belong to its CSS
 * box, which the page compositor already applies. */
static void sv_ctx_from_inline_root(sv_ctx *ctx, const sv_attr *at, size_t nat, const sv_sheet *sh) {
    sv_ctx bare = *ctx;
    sv_attr kept[SV_MAX_ATTRS];
    size_t n = 0;
    for (size_t i = 0; i < nat && n < SV_MAX_ATTRS; ++i)
        if (!sv_span_eq(at[i].name, at[i].nlen, "style")) kept[n++] = at[i];
    sv_ctx_from_attrs(&bare, kept, n, sh, "svg", 3);
    sv_ctx_from_attrs(ctx, at, nat, sh, "svg", 3);
    ctx->opacity = bare.opacity;
    memcpy(ctx->m, bare.m, sizeof ctx->m);
}

/* --- shape emission ------------------------------------------------------ */

typedef struct sv_id { const char *s; size_t n, at; } sv_id;

/* One parse: the markup, its `id` index (built on the first reference) and the work budget. A chain
 * of <use> multiplies the elements visited, so visits are counted and not just nesting. */
typedef struct sv_parser {
    const char     *s;
    size_t          len;
    sv_image       *out;
    const sv_sheet *sheet;
    sv_id           ids[SV_MAX_IDS];
    size_t          nids;
    int             ids_ready;
    size_t          visits;
    int             in_clip;        /* shapes are clip geometry: 1 clipPath, 2 mask */
    size_t          grad_at[SV_MAX_GRADS];
} sv_parser;

static int sv_grad_of(sv_parser *P, sv_span ref);

static sv_shape *sv_new_shape(sv_parser *P, int kind, const sv_ctx *ctx) {
    sv_image *im = P->out;
    if (im->nshape >= SV_MAX_SHAPES) return NULL;
    if (P->in_clip == 2 && ctx->fill == 0x000000) return NULL;   /* luminance 0: masks nothing in */
    sv_shape *sh = &im->shapes[im->nshape++];
    memset(sh, 0, sizeof *sh);
    sh->kind = kind;
    sh->fill = ctx->fill;
    sh->stroke = ctx->stroke;
    sh->stroke_w = ctx->stroke_w;
    sh->opacity = ctx->opacity;
    sh->fill_opacity = ctx->fill_opacity;
    sh->stroke_opacity = ctx->stroke_opacity;
    sh->fill_even_odd = ctx->fill_even_odd;
    sh->linecap = ctx->linecap;
    sh->linejoin = ctx->linejoin;
    sh->ndash = ctx->ndash;
    memcpy(sh->dash, ctx->dash, sizeof sh->dash);
    sh->dash_offset = ctx->dash_offset;
    memcpy(sh->m, ctx->m, sizeof sh->m);
    sh->clip = ctx->clip;
    sh->clip_geometry = P->in_clip != 0;
    sh->fill_grad = sh->stroke_grad = -1;
    if (!P->in_clip && ctx->fill_ref.n != 0) sh->fill_grad = sv_grad_of(P, ctx->fill_ref);
    if (!P->in_clip && ctx->stroke_ref.n != 0) sh->stroke_grad = sv_grad_of(P, ctx->stroke_ref);
    if (!P->in_clip && ctx->tint >= 0) {
        if (sh->fill != -1 || sh->fill_grad >= 0) sh->fill = ctx->tint;
        if (sh->stroke != -1 || sh->stroke_grad >= 0) sh->stroke = ctx->tint;
        sh->fill_grad = sh->stroke_grad = -1;
    }
    return sh;
}

/* points="x,y x,y ..." into the shared point pool. */
static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n) {
    sh->first = im->npt;
    sh->count = 0;
    size_t i = 0;
    for (;;) {
        double x = 0.0, y = 0.0;
        sv_sep(s, n, &i);
        if (!sv_number(s, n, &i, &x)) break;
        sv_sep(s, n, &i);
        if (!sv_number(s, n, &i, &y)) break;
        if (im->npt >= SV_MAX_POINTS) break;
        im->px[im->npt] = x;
        im->py[im->npt] = y;
        ++im->npt;
        ++sh->count;
    }
}

/* --- <path d="..."> ------------------------------------------------------ */

static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh) {
    if (im->nseg >= SV_MAX_SEGS) return NULL;
    sv_seg *sg = &im->segs[im->nseg++];
    memset(sg, 0, sizeof *sg);
    ++sh->count;
    return sg;
}

static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y) {
    sv_seg *sg = sv_new_seg(im, sh);
    if (sg == NULL) return 0;
    sg->verb = SV_MOVE; sg->x[0] = x; sg->y[0] = y;
    return 1;
}

static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y) {
    sv_seg *sg = sv_new_seg(im, sh);
    if (sg == NULL) return 0;
    sg->verb = SV_LINETO; sg->x[0] = x; sg->y[0] = y;
    return 1;
}

static int sv_seg_cubic(sv_image *im, sv_shape *sh,
                        double x1, double y1, double x2, double y2, double x, double y) {
    sv_seg *sg = sv_new_seg(im, sh);
    if (sg == NULL) return 0;
    sg->verb = SV_CUBIC;
    sg->x[0] = x1; sg->y[0] = y1;
    sg->x[1] = x2; sg->y[1] = y2;
    sg->x[2] = x;  sg->y[2] = y;
    return 1;
}

/* Endpoint-parameterised elliptical arc -> up to 4 cubic segments (F.6.5 of the SVG
 * spec). A degenerate arc (zero radius, coincident endpoints) degrades to a line,
 * which is what the spec itself prescribes. */
static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,
                            double x0, double y0, double rx, double ry,
                            double phi_deg, int large, int sweep,
                            double x, double y) {
    const double PI = 3.14159265358979323846;
    if (rx == 0.0 || ry == 0.0) return sv_seg_line(im, sh, x, y);
    rx = fabs(rx); ry = fabs(ry);
    double phi = phi_deg * PI / 180.0;
    double cp = cos(phi), sp = sin(phi);
    double dx2 = (x0 - x) / 2.0, dy2 = (y0 - y) / 2.0;
    double x1 =  cp * dx2 + sp * dy2;
    double y1 = -sp * dx2 + cp * dy2;
    double rx2 = rx * rx, ry2 = ry * ry, x12 = x1 * x1, y12 = y1 * y1;
    double lam = x12 / rx2 + y12 / ry2;
    if (lam > 1.0) {
        double s = sqrt(lam);
        rx *= s; ry *= s;
        rx2 = rx * rx; ry2 = ry * ry;
    }
    double denom = rx2 * y12 + ry2 * x12;
    if (denom <= 0.0) return sv_seg_line(im, sh, x, y);
    double num = rx2 * ry2 - denom;
    if (num < 0.0) num = 0.0;
    double co = sqrt(num / denom);
    if (large == sweep) co = -co;
    double cx1 =  co * rx * y1 / ry;
    double cy1 = -co * ry * x1 / rx;
    double cx = cp * cx1 - sp * cy1 + (x0 + x) / 2.0;
    double cy = sp * cx1 + cp * cy1 + (y0 + y) / 2.0;

    double ux = (x1 - cx1) / rx, uy = (y1 - cy1) / ry;
    double vx = (-x1 - cx1) / rx, vy = (-y1 - cy1) / ry;
    double n1 = sqrt(ux * ux + uy * uy);
    if (n1 <= 0.0) return sv_seg_line(im, sh, x, y);
    double th1 = acos(ux / n1 > 1.0 ? 1.0 : (ux / n1 < -1.0 ? -1.0 : ux / n1));
    if (uy < 0.0) th1 = -th1;
    double nd = sqrt((ux * ux + uy * uy) * (vx * vx + vy * vy));
    double dth = 0.0;
    if (nd > 0.0) {
        double cosd = (ux * vx + uy * vy) / nd;
        if (cosd > 1.0) cosd = 1.0;
        if (cosd < -1.0) cosd = -1.0;
        dth = acos(cosd);
        if (ux * vy - uy * vx < 0.0) dth = -dth;
    }
    if (!sweep && dth > 0.0) dth -= 2.0 * PI;
    else if (sweep && dth < 0.0) dth += 2.0 * PI;

    int nseg = (int)ceil(fabs(dth) / (PI / 2.0));
    if (nseg < 1) nseg = 1;
    if (nseg > 4) nseg = 4;
    double delta = dth / nseg;
    double t = 4.0 / 3.0 * tan(delta / 4.0);
    double th = th1;
    double px = x0, py = y0;
    for (int k = 0; k < nseg; ++k) {
        double th2 = th + delta;
        double c1 = cos(th), s1 = sin(th), c2 = cos(th2), s2 = sin(th2);
        /* endpoint of this sub-arc, in user space */
        double ex = cx + rx * cp * c2 - ry * sp * s2;
        double ey = cy + rx * sp * c2 + ry * cp * s2;
        /* control points, from the derivative at each end */
        double d1x = -rx * cp * s1 - ry * sp * c1;
        double d1y = -rx * sp * s1 + ry * cp * c1;
        double d2x = -rx * cp * s2 - ry * sp * c2;
        double d2y = -rx * sp * s2 + ry * cp * c2;
        if (!sv_seg_cubic(im, sh, px + t * d1x, py + t * d1y,
                          ex - t * d2x, ey - t * d2y, ex, ey))
            return 0;
        px = ex; py = ey;
        th = th2;
    }
    return 1;
}

/* An arc flag (SVG 1.1 path grammar): exactly one '0' or '1' character, with no
 * separator required after it -- `a5 5 0 1010 0` is flags 1,0 then 10,0. Anything
 * else ends the path like any other malformed argument. */
static int sv_flag(const char *s, size_t n, size_t *i, double *out) {
    while (*i < n && (sv_is_space(s[*i]) || s[*i] == ',')) ++(*i);
    if (*i >= n || (s[*i] != '0' && s[*i] != '1')) return 0;
    *out = (s[*i] == '1') ? 1.0 : 0.0;
    ++(*i);
    return 1;
}

/* Parses path data. An unrecognised command ENDS the path with whatever has been
 * accumulated: guessing at a malformed `d` would invent geometry the author never
 * wrote. Every emitter is bounded, so a hostile `d` cannot exhaust the pools. */
static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n) {
    sh->first = im->nseg;
    sh->count = 0;
    double cx = 0.0, cy = 0.0;      /* current point */
    double sx = 0.0, sy = 0.0;      /* subpath start */
    double px2 = 0.0, py2 = 0.0;    /* last cubic control point (for S/s) */
    double qx = 0.0, qy = 0.0;      /* last quadratic control point (for T/t) */
    char prev = '\0';
    char cmd = '\0';
    size_t i = 0;
    for (;;) {
        while (i < n && (sv_is_space(s[i]) || s[i] == ',')) ++i;
        if (i >= n) break;
        char c = s[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            cmd = c;
            ++i;
        } else if (cmd == '\0') {
            break;                  /* data before any command */
        } else if (cmd == 'M') {
            cmd = 'L';              /* implicit lineto after a moveto */
        } else if (cmd == 'm') {
            cmd = 'l';
        }
        int rel = (cmd >= 'a' && cmd <= 'z');
        char u = (char)(rel ? cmd - 'a' + 'A' : cmd);
        double a1, a2, a3, a4, a5, a6, a7;
        int ok = 1;
        switch (u) {
            case 'M':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i);
                if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                cx = rel ? cx + a1 : a1;
                cy = rel ? cy + a2 : a2;
                sx = cx; sy = cy;
                if (!sv_seg_move(im, sh, cx, cy)) return;
                break;
            case 'L':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i);
                if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                cx = rel ? cx + a1 : a1;
                cy = rel ? cy + a2 : a2;
                if (!sv_seg_line(im, sh, cx, cy)) return;
                break;
            case 'H':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                cx = rel ? cx + a1 : a1;
                if (!sv_seg_line(im, sh, cx, cy)) return;
                break;
            case 'V':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                cy = rel ? cy + a1 : a1;
                if (!sv_seg_line(im, sh, cx, cy)) return;
                break;
            case 'C':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a3)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a4)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a5)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a6)) { ok = 0; break; }
                {
                    double c1x = rel ? cx + a1 : a1, c1y = rel ? cy + a2 : a2;
                    double c2x = rel ? cx + a3 : a3, c2y = rel ? cy + a4 : a4;
                    double ex  = rel ? cx + a5 : a5, ey  = rel ? cy + a6 : a6;
                    if (!sv_seg_cubic(im, sh, c1x, c1y, c2x, c2y, ex, ey)) return;
                    px2 = c2x; py2 = c2y; cx = ex; cy = ey;
                }
                break;
            case 'S':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a3)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a4)) { ok = 0; break; }
                {
                    /* The first control point mirrors the previous one when the
                     * previous command was itself a cubic; otherwise it is the
                     * current point (SVG 8.3.6). */
                    int had = (prev == 'C' || prev == 'c' || prev == 'S' || prev == 's');
                    double c1x = had ? 2.0 * cx - px2 : cx;
                    double c1y = had ? 2.0 * cy - py2 : cy;
                    double c2x = rel ? cx + a1 : a1, c2y = rel ? cy + a2 : a2;
                    double ex  = rel ? cx + a3 : a3, ey  = rel ? cy + a4 : a4;
                    if (!sv_seg_cubic(im, sh, c1x, c1y, c2x, c2y, ex, ey)) return;
                    px2 = c2x; py2 = c2y; cx = ex; cy = ey;
                }
                break;
            case 'Q':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a3)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a4)) { ok = 0; break; }
                {
                    double qcx = rel ? cx + a1 : a1, qcy = rel ? cy + a2 : a2;
                    double ex  = rel ? cx + a3 : a3, ey  = rel ? cy + a4 : a4;
                    /* Exact degree elevation: a quadratic IS a cubic. */
                    double c1x = cx + 2.0 / 3.0 * (qcx - cx);
                    double c1y = cy + 2.0 / 3.0 * (qcy - cy);
                    double c2x = ex + 2.0 / 3.0 * (qcx - ex);
                    double c2y = ey + 2.0 / 3.0 * (qcy - ey);
                    if (!sv_seg_cubic(im, sh, c1x, c1y, c2x, c2y, ex, ey)) return;
                    qx = qcx; qy = qcy; cx = ex; cy = ey;
                }
                break;
            case 'T':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                {
                    int had = (prev == 'Q' || prev == 'q' || prev == 'T' || prev == 't');
                    double qcx = had ? 2.0 * cx - qx : cx;
                    double qcy = had ? 2.0 * cy - qy : cy;
                    double ex = rel ? cx + a1 : a1, ey = rel ? cy + a2 : a2;
                    double c1x = cx + 2.0 / 3.0 * (qcx - cx);
                    double c1y = cy + 2.0 / 3.0 * (qcy - cy);
                    double c2x = ex + 2.0 / 3.0 * (qcx - ex);
                    double c2y = ey + 2.0 / 3.0 * (qcy - ey);
                    if (!sv_seg_cubic(im, sh, c1x, c1y, c2x, c2y, ex, ey)) return;
                    qx = qcx; qy = qcy; cx = ex; cy = ey;
                }
                break;
            case 'A':
                if (!sv_number(s, n, &i, &a1)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a2)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a3)) { ok = 0; break; }
                if (!sv_flag(s, n, &i, &a4)) { ok = 0; break; }
                if (!sv_flag(s, n, &i, &a5)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a6)) { ok = 0; break; }
                sv_sep(s, n, &i); if (!sv_number(s, n, &i, &a7)) { ok = 0; break; }
                {
                    double ex = rel ? cx + a6 : a6, ey = rel ? cy + a7 : a7;
                    if (!sv_arc_to_cubics(im, sh, cx, cy, a1, a2, a3,
                                          a4 != 0.0, a5 != 0.0, ex, ey)) return;
                    cx = ex; cy = ey;
                }
                break;
            case 'Z':
                {
                    sv_seg *sg = sv_new_seg(im, sh);
                    if (sg == NULL) return;
                    sg->verb = SV_CLOSE;
                    cx = sx; cy = sy;
                }
                break;
            default:
                return;   /* unknown command: stop with what we have */
        }
        if (!ok) return;  /* malformed argument list: same fail-closed exit */
        prev = cmd;
    }
}

/* --- element dispatch ----------------------------------------------------- */

/* True for elements whose whole subtree is not painted where it stands: foreign content, code, and
 * the definitions a reference resolves (a gradient, a clip, a symbol). */
static int sv_is_dropped_element(const char *name, size_t n) {
    return sv_span_eq(name, n, "foreignobject") || sv_span_eq(name, n, "script")
        || sv_span_eq(name, n, "style") || sv_span_eq(name, n, "defs")
        || sv_span_eq(name, n, "pattern") || sv_span_eq(name, n, "filter")
        || sv_span_eq(name, n, "mask") || sv_span_eq(name, n, "clippath")
        || sv_span_eq(name, n, "lineargradient") || sv_span_eq(name, n, "radialgradient")
        || sv_span_eq(name, n, "symbol") || sv_span_eq(name, n, "marker");
}

/* Scans the attributes of a tag whose body starts at s[*i] (just past the name).
 * Stops at '>' and reports whether the tag was self-closing. */
static void sv_scan_attrs(const char *s, size_t n, size_t *i,
                          sv_attr *at, size_t *nat, int *self_close) {
    *nat = 0;
    *self_close = 0;
    while (*i < n) {
        while (*i < n && sv_is_space(s[*i])) ++*i;
        if (*i >= n) return;
        if (s[*i] == '>') { ++*i; return; }
        if (s[*i] == '/') {
            *self_close = 1;
            ++*i;
            continue;
        }
        size_t ns = *i;
        while (*i < n && !sv_is_space(s[*i]) && s[*i] != '=' && s[*i] != '>' && s[*i] != '/') ++*i;
        size_t nlen = *i - ns;
        while (*i < n && sv_is_space(s[*i])) ++*i;
        const char *vp = NULL;
        size_t vlen = 0;
        if (*i < n && s[*i] == '=') {
            ++*i;
            while (*i < n && sv_is_space(s[*i])) ++*i;
            if (*i < n && (s[*i] == '"' || s[*i] == '\'')) {
                char q = s[*i];
                ++*i;
                size_t vs = *i;
                while (*i < n && s[*i] != q) ++*i;
                vp = s + vs; vlen = *i - vs;
                if (*i < n) ++*i;
            } else {
                size_t vs = *i;
                while (*i < n && !sv_is_space(s[*i]) && s[*i] != '>') ++*i;
                vp = s + vs; vlen = *i - vs;
            }
        }
        if (nlen > 0 && *nat < SV_MAX_ATTRS) {
            at[*nat].name = s + ns; at[*nat].nlen = nlen;
            at[*nat].val = (vp != NULL) ? vp : "";
            at[*nat].vlen = vlen;
            ++*nat;
        }
    }
}

/* Skips to just past the matching close tag of `name`, honouring nesting. Used to
 * drop a whole disallowed subtree. */
static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen) {
    int depth = 1;
    while (*i < n && depth > 0) {
        if (s[*i] != '<') { ++*i; continue; }
        size_t p = *i + 1;
        int closing = 0;
        if (p < n && s[p] == '/') { closing = 1; ++p; }
        size_t ns = p;
        while (p < n && !sv_is_space(s[p]) && s[p] != '>' && s[p] != '/') ++p;
        int match = sv_span_eq(s + ns, p - ns, "") ? 0 : 0;
        if (p - ns == nlen) {
            match = 1;
            for (size_t k = 0; k < nlen; ++k)
                if (sv_lower(s[ns + k]) != sv_lower(name[k])) { match = 0; break; }
        }
        int selfc = 0;
        while (p < n && s[p] != '>') {
            if (s[p] == '/') selfc = 1;
            else if (!sv_is_space(s[p])) selfc = 0;
            ++p;
        }
        if (p < n) ++p;
        if (match) {
            if (closing) --depth;
            else if (!selfc) ++depth;
        }
        *i = p;
    }
}

/* Collects the literal text of the element that just opened, up to its close tag,
 * into a bounded buffer. Entities are not expanded (v1); markup inside is skipped. */
static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap) {
    size_t o = 0;
    while (*i < n) {
        if (s[*i] == '<') break;
        char c = s[*i];
        if (sv_is_space(c)) c = ' ';
        if (o + 1 < cap) {
            /* collapse whitespace runs, like the HTML text pipeline does */
            if (!(c == ' ' && o > 0 && dst[o - 1] == ' ')) dst[o++] = c;
        }
        ++*i;
    }
    while (o > 0 && dst[o - 1] == ' ') --o;
    dst[o] = '\0';
}

/* --- viewBox / fitting ---------------------------------------------------- */

void sv_fit(const sv_image *img, double dw, double dh,
            double *scale_x, double *scale_y, double *off_x, double *off_y) {
    double sx = 1.0, sy = 1.0, ox = 0.0, oy = 0.0;
    /* Without a viewBox nothing maps the drawing to the box: a user unit is a CSS px from the top
     * left corner, whatever size the box has (SVG 2 8.2). */
    if (img != NULL && img->has_viewbox) {
        double uw = img->vb_w, uh = img->vb_h;
        if (uw > 0.0 && uh > 0.0 && dw > 0.0 && dh > 0.0) {
            sx = dw / uw;
            sy = dh / uh;
            if (img->fit != SV_FIT_NONE) {
                int by_x = (img->fit == SV_FIT_SLICE) ? sx > sy : sx < sy;
                sx = sy = by_x ? sx : sy;
                ox = (dw - uw * sx) * (img->align_x + 1) / 2.0;
                oy = (dh - uh * sy) * (img->align_y + 1) / 2.0;
            }
        }
    }
    if (scale_x != NULL) *scale_x = sx;
    if (scale_y != NULL) *scale_y = sy;
    if (off_x != NULL) *off_x = ox;
    if (off_y != NULL) *off_y = oy;
}

/* preserveAspectRatio="<align> [meet|slice]"; anything unreadable keeps the default. */
static void sv_aspect(const sv_attr *at, size_t nat, sv_image *out) {
    static const char *const POS[3] = { "min", "mid", "max" };
    size_t l = 0, i = 0;
    const char *v = sv_attr_get(at, nat, "preserveaspectratio", &l);
    if (v == NULL) return;
    while (i < l && (unsigned char)v[i] <= ' ') ++i;
    size_t st = i;
    while (i < l && (unsigned char)v[i] > ' ') ++i;
    if (sv_span_eq(v + st, i - st, "none")) { out->fit = SV_FIT_NONE; return; }
    if (i - st != 8 || !sv_span_eq(v + st, 1, "x") || !sv_span_eq(v + st + 4, 1, "y")) return;
    int ax = -2, ay = -2;
    for (int k = 0; k < 3; ++k) {
        if (sv_span_eq(v + st + 1, 3, POS[k])) ax = k - 1;
        if (sv_span_eq(v + st + 5, 3, POS[k])) ay = k - 1;
    }
    if (ax < -1 || ay < -1) return;
    out->align_x = ax;
    out->align_y = ay;
    while (i < l && (unsigned char)v[i] <= ' ') ++i;
    st = i;
    while (i < l && (unsigned char)v[i] > ' ') ++i;
    if (sv_span_eq(v + st, i - st, "slice")) out->fit = SV_FIT_SLICE;
}

/* --- entry point ---------------------------------------------------------- */

static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
                               int inline_root, double box_w, double box_h);

sv_status sv_parse(const char *markup, size_t len, sv_image *out) {
    return sv_parse_root(markup, len, out, 0x000000, 0, 0.0, 0.0);
}

sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill) {
    return sv_parse_root(markup, len, out, root_fill, 1, 0.0, 0.0);
}

sv_status sv_parse_box(const char *markup, size_t len, sv_image *out, int root_fill,
                       double box_w, double box_h) {
    return sv_parse_root(markup, len, out, root_fill, 1, box_w, box_h);
}

static int sv_viewbox(const sv_attr *at, size_t nat, double v[4]) {
    size_t vl = 0, k = 0;
    const char *vb = sv_attr_get(at, nat, "viewbox", &vl);
    if (vb == NULL) return 0;
    for (int got = 0; got < 4; ++got) {
        sv_sep(vb, vl, &k);
        if (!sv_number(vb, vl, &k, &v[got])) return 0;
    }
    return v[2] > 0.0 && v[3] > 0.0;
}

/* --- references: ids, gradients, clips, <use> ------------------------------ */

static void sv_index_ids(sv_parser *P) {
    P->ids_ready = 1;
    const char *s = P->s;
    for (size_t i = 0; i < P->len && P->nids < SV_MAX_IDS;) {
        if (s[i] != '<') { ++i; continue; }
        size_t at0 = i, p = i + 1;
        while (p < P->len && !sv_is_space(s[p]) && s[p] != '>') ++p;
        sv_attr at[SV_MAX_ATTRS];
        size_t nat = 0, il = 0;
        int sc = 0;
        sv_scan_attrs(s, P->len, &p, at, &nat, &sc);
        const char *id = sv_attr_get(at, nat, "id", &il);
        if (id != NULL && il > 0) P->ids[P->nids++] = (sv_id){ id, il, at0 };
        i = p;
    }
}

/* One open tag: its name, its attributes and where its content starts. */
typedef struct sv_tag {
    const char *name;
    size_t      nlen, body, nat;
    int         self_close;
    sv_attr     at[SV_MAX_ATTRS];
} sv_tag;

static void sv_read_tag(const sv_parser *P, size_t at, sv_tag *t) {
    size_t p = at + 1;
    t->name = P->s + p;
    while (p < P->len && !sv_is_space(P->s[p]) && P->s[p] != '>' && P->s[p] != '/') ++p;
    t->nlen = (size_t)(P->s + p - t->name);
    t->nat = 0;
    sv_scan_attrs(P->s, P->len, &p, t->at, &t->nat, &t->self_close);
    t->body = p;
}

/* The element named by ref (the first with that id). 0 when there is none. */
static int sv_find(sv_parser *P, sv_span ref, size_t *at, sv_tag *t) {
    if (ref.n == 0) return 0;
    if (!P->ids_ready) sv_index_ids(P);
    for (size_t i = 0; i < P->nids; ++i) {
        if (P->ids[i].n != ref.n || memcmp(P->ids[i].s, ref.s, ref.n) != 0) continue;
        *at = P->ids[i].at;
        sv_read_tag(P, *at, t);
        return 1;
    }
    return 0;
}

static sv_span sv_href(const sv_tag *t) {
    size_t n = 0;
    const char *v = sv_attr_get(t->at, t->nat, "href", &n);
    if (v == NULL) v = sv_attr_get(t->at, t->nat, "xlink:href", &n);
    return (v != NULL) ? (sv_span){ v, n } : (sv_span){ NULL, 0 };
}

/* A length attribute: a percentage is of `ref`. */
static double sv_attr_len(const sv_attr *at, size_t nat, const char *name, double dflt, double ref) {
    size_t vl = 0, i = 0;
    double x = 0.0;
    const char *v = sv_attr_get(at, nat, name, &vl);
    if (v == NULL || !sv_number(v, vl, &i, &x)) return dflt;
    return (i < vl && v[i] == '%') ? x / 100.0 * ref : x;
}

static double sv_vw(const sv_image *im) { return im->has_viewbox ? im->vb_w : im->box_w > 0.0 ? im->box_w : im->width > 0.0 ? im->width : SV_DEFAULT_W; }
static double sv_vh(const sv_image *im) { return im->has_viewbox ? im->vb_h : im->box_h > 0.0 ? im->box_h : im->height > 0.0 ? im->height : SV_DEFAULT_H; }

static void sv_stop_prop(sv_stop *st, const char *n, size_t nl, const char *v, size_t vl) {
    size_t i = 0;
    double x = 0.0;
    if (sv_span_eq(n, nl, "stop-color")) {
        int c = sv_paint(v, vl, 0x000000);
        st->color = (c >= 0 || c == CC_COLOR_CURRENT) ? c : 0x000000;
        if (sv_span_eq(v, vl, "transparent")) st->opacity = 0.0;
    } else if (sv_span_eq(n, nl, "stop-opacity") && sv_number(v, vl, &i, &x)) {
        if (i < vl && v[i] == '%') x /= 100.0;
        st->opacity = x < 0.0 ? 0.0 : x > 1.0 ? 1.0 : x;
    }
}

static void sv_stop_decls(sv_stop *st, const char *d, size_t dl) {
    size_t i = 0, nl, vl;
    const char *np, *vp;
    while (sv_style_next(d, dl, &i, &np, &nl, &vp, &vl)) if (nl > 0) sv_stop_prop(st, np, nl, vp, vl);
}

/* The <stop> children of a gradient, replacing the inherited ones when there is any. */
static void sv_grad_stops(const sv_parser *P, const sv_tag *t, sv_grad *g) {
    size_t n = 0;
    for (size_t i = t->body; !t->self_close && i < P->len;) {
        if (P->s[i] != '<') { ++i; continue; }
        if (i + 1 < P->len && P->s[i + 1] == '/' && i + 2 + t->nlen <= P->len &&
            memcmp(P->s + i + 2, t->name, t->nlen) == 0) break;
        sv_tag c;
        sv_read_tag(P, i, &c);
        i = c.body;
        if (!sv_span_eq(c.name, c.nlen, "stop") || n >= SV_MAX_STOPS) continue;
        sv_stop st = { 0.0, 1.0, 0x000000 };
        st.offset = sv_attr_len(c.at, c.nat, "offset", 0.0, 1.0);
        if (!(st.offset >= 0.0)) st.offset = 0.0;
        if (st.offset > 1.0) st.offset = 1.0;
        if (n > 0 && st.offset < g->stop[n - 1].offset) st.offset = g->stop[n - 1].offset;
        for (size_t k = 0; k < c.nat; ++k)
            sv_stop_prop(&st, c.at[k].name, c.at[k].nlen, c.at[k].val, c.at[k].vlen);
        for (size_t k = 0; P->sheet != NULL && k < P->sheet->n; ++k)
            if (sv_rule_matches(&P->sheet->r[k], c.name, c.nlen, c.at, c.nat))
                sv_stop_decls(&st, P->sheet->r[k].decl, P->sheet->r[k].dl);
        size_t sl = 0;
        const char *d = sv_attr_get(c.at, c.nat, "style", &sl);
        if (d != NULL) sv_stop_decls(&st, d, sl);
        g->stop[n++] = st;
    }
    if (n > 0) g->nstop = n;
}

/* Folds the gradient t over what its href chain declares (SVG 2 14.2). Absent coordinates are NaN. */
static void sv_grad_read(sv_parser *P, const sv_tag *t, sv_grad *g, int depth) {
    sv_span h = sv_href(t);
    size_t at;
    sv_tag up;
    if (h.n != 0 && depth < SV_MAX_HREF && sv_find(P, sv_url_ref(h.s, h.n), &at, &up) &&
        (sv_span_eq(up.name, up.nlen, "lineargradient") || sv_span_eq(up.name, up.nlen, "radialgradient")))
        sv_grad_read(P, &up, g, depth + 1);
    size_t vl = 0;
    const char *v = sv_attr_get(t->at, t->nat, "gradientunits", &vl);
    if (v != NULL) g->user_space = sv_span_eq(v, vl, "userspaceonuse");
    v = sv_attr_get(t->at, t->nat, "spreadmethod", &vl);
    if (v != NULL) g->spread = sv_span_eq(v, vl, "reflect") ? 1 : sv_span_eq(v, vl, "repeat") ? 2 : 0;
    v = sv_attr_get(t->at, t->nat, "gradienttransform", &vl);
    if (v != NULL) { sv_mat_identity(g->m); sv_parse_transform(v, vl, g->m); }
    double w = g->user_space ? sv_vw(P->out) : 1.0, hh = g->user_space ? sv_vh(P->out) : 1.0;
    static const char *const lin[] = { "x1", "y1", "x2", "y2" };
    static const char *const rad[] = { "cx", "cy", "r", "fx", "fy" };
    int radial = sv_span_eq(t->name, t->nlen, "radialgradient");
    for (int k = 0; k < (radial ? 5 : 4); ++k) {
        const char *nm = radial ? rad[k] : lin[k];
        g->c[k] = sv_attr_len(t->at, t->nat, nm, g->c[k], (radial ? (k == 1 || k == 4) : (k & 1)) ? hh : w);
    }
    sv_grad_stops(P, t, g);
}

static int sv_grad_of(sv_parser *P, sv_span ref) {
    size_t at;
    sv_tag t;
    if (!sv_find(P, ref, &at, &t)) return -1;
    int radial = sv_span_eq(t.name, t.nlen, "radialgradient");
    if (!radial && !sv_span_eq(t.name, t.nlen, "lineargradient")) return -1;
    for (size_t i = 0; i < P->out->ngrad; ++i) if (P->grad_at[i] == at) return (int)i;
    if (P->out->ngrad >= SV_MAX_GRADS) return -1;
    sv_grad *g = &P->out->grads[P->out->ngrad];
    memset(g, 0, sizeof *g);
    sv_mat_identity(g->m);
    for (int k = 0; k < 5; ++k) g->c[k] = NAN;
    sv_grad_read(P, &t, g, 0);
    g->radial = radial;
    double w = g->user_space ? sv_vw(P->out) : 1.0, h = g->user_space ? sv_vh(P->out) : 1.0;
    const double lin[5] = { 0.0, 0.0, w, 0.0, 0.0 };
    const double rad[5] = { w / 2.0, h / 2.0, (w + h) / 4.0, NAN, NAN };
    for (int k = 0; k < 5; ++k) if (isnan(g->c[k])) g->c[k] = radial ? rad[k] : lin[k];
    if (radial && isnan(g->c[3])) g->c[3] = g->c[0];
    if (radial && isnan(g->c[4])) g->c[4] = g->c[1];
    if (g->nstop == 0) return -1;
    P->grad_at[P->out->ngrad] = at;
    return (int)P->out->ngrad++;
}

/* What sv_walk covers: the whole markup, the content of one element, or one element. */
enum { SV_WALK_ALL = 0, SV_WALK_CONTENT, SV_WALK_ONE };

static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
                    int inline_root, int use_depth, int *seen_svg);

/* The one filter drawn (spec/svg_render.md 4e): the colour overlay drawing programs export -- a flood,
 * kept `in` the source, laid over it. Its colour, or -1 for any other filter. */
static int sv_overlay_of(sv_parser *P, sv_span ref) {
    size_t at, n = 0;
    sv_tag t;
    int color = -1, step = 0;
    if (!sv_find(P, ref, &at, &t) || t.self_close || !sv_span_eq(t.name, t.nlen, "filter")) return -1;
    for (size_t i = t.body; i < P->len;) {
        if (P->s[i] != '<') { ++i; continue; }
        if (i + 1 < P->len && P->s[i + 1] == '/') {
            if (i + 2 + t.nlen <= P->len && memcmp(P->s + i + 2, t.name, t.nlen) == 0) break;
            ++i;
            continue;
        }
        sv_tag c;
        sv_read_tag(P, i, &c);
        i = c.body;
        const char *in2 = sv_attr_get(c.at, c.nat, "in2", &n);
        int source = in2 != NULL && (sv_span_eq(in2, n, "sourcegraphic") || sv_span_eq(in2, n, "sourcealpha"));
        const char *v;
        if (step == 0 && sv_span_eq(c.name, c.nlen, "feflood")) {
            v = sv_attr_get(c.at, c.nat, "flood-color", &n);
            color = v != NULL ? sv_paint(v, n, 0x000000) : 0x000000;
            if (sv_attr_get(c.at, c.nat, "flood-opacity", &n) != NULL) return -1;
        } else if (step == 1 && source && sv_span_eq(c.name, c.nlen, "fecomposite")) {
            v = sv_attr_get(c.at, c.nat, "operator", &n);
            if (v == NULL || !sv_span_eq(v, n, "in")) return -1;
        } else if (step == 2 && source && sv_span_eq(c.name, c.nlen, "feblend")) {
            v = sv_attr_get(c.at, c.nat, "mode", &n);
            if (v != NULL && !sv_span_eq(v, n, "normal")) return -1;
        } else return -1;
        ++step;
    }
    return step >= 2 ? color : -1;
}

/* The clip of ctx's own clip-path and mask, on top of the inherited one. A mask is approximated by
 * the geometry of its non-black shapes. An unresolvable reference clips nothing. */
static void sv_take_clip(sv_parser *P, sv_ctx *ctx, int use_depth) {
    if (ctx->clip_path.n != 0 && !P->in_clip && P->out->nclip < SV_MAX_CLIPS) {
        size_t first = P->out->nshape;
        P->in_clip = 1;
        sv_shape *sh = sv_new_shape(P, SV_PATH, ctx);
        P->in_clip = 0;
        if (sh != NULL) {
            sh->fill_even_odd = ctx->clip_path_eo;
            sv_parse_path(P->out, sh, ctx->clip_path.s, ctx->clip_path.n);
            P->out->clips[P->out->nclip] = (sv_clip){ .first = first, .count = 1, .parent = ctx->clip };
            ctx->clip = (int)P->out->nclip++;
        }
    }
    ctx->clip_path = (sv_span){ NULL, 0 };
    for (int mask = 0; mask < 2; ++mask) {
        sv_span ref = mask ? ctx->mask_ref : ctx->clip_ref;
        size_t at, vl = 0;
        sv_tag t;
        if (ref.n == 0 || P->in_clip || P->out->nclip >= SV_MAX_CLIPS || !sv_find(P, ref, &at, &t)) continue;
        if (!sv_span_eq(t.name, t.nlen, mask ? "mask" : "clippath")) continue;
        const char *u = sv_attr_get(t.at, t.nat, mask ? "maskcontentunits" : "clippathunits", &vl);
        if (u != NULL && sv_span_eq(u, vl, "objectboundingbox")) continue;
        sv_ctx c = *ctx;
        c.fill = mask ? 0xffffff : 0x000000;
        c.fill_ref = c.stroke_ref = (sv_span){ NULL, 0 };
        c.clip = -1;
        c.fill_even_odd = 0;
        size_t first = P->out->nshape;
        int seen = 1;
        P->in_clip = 1 + mask;
        if (!t.self_close)
            sv_walk(P, t.body, SV_WALK_CONTENT, (sv_span){ t.name, t.nlen }, &c, 0, use_depth + 1, &seen);
        P->in_clip = 0;
        if (mask && P->out->nshape == first) continue;
        sv_clip *k = &P->out->clips[P->out->nclip];
        k->first = first;
        k->count = P->out->nshape - first;
        k->parent = ctx->clip;
        ctx->clip = (int)P->out->nclip++;
    }
    if (ctx->filter_ref.n != 0 && ctx->tint < 0) ctx->tint = sv_overlay_of(P, ctx->filter_ref);
    ctx->clip_ref = ctx->mask_ref = ctx->filter_ref = (sv_span){ NULL, 0 };
}

/* <use href="#id">: the referenced element drawn here, shifted by x/y (SVG 2 5.6). */
static void sv_use(sv_parser *P, const sv_tag *u, const sv_ctx *ctx, int use_depth) {
    size_t at;
    sv_tag t;
    sv_span h = sv_href(u);
    if (use_depth >= SV_MAX_USE || h.n == 0 || !sv_find(P, sv_url_ref(h.s, h.n), &at, &t)) return;
    double vw = sv_vw(P->out), vh = sv_vh(P->out);
    const double shift[6] = { 1, 0, 0, 1, sv_attr_len(u->at, u->nat, "x", 0.0, vw),
                              sv_attr_len(u->at, u->nat, "y", 0.0, vh) };
    sv_ctx c = *ctx;
    sv_mat_mul(c.m, shift, c.m);
    int seen = 1;
    if (!sv_span_eq(t.name, t.nlen, "symbol") && !sv_span_eq(t.name, t.nlen, "svg")) {
        sv_walk(P, at, SV_WALK_ONE, (sv_span){ NULL, 0 }, &c, 0, use_depth + 1, &seen);
        return;
    }
    sv_ctx_from_attrs(&c, t.at, t.nat, P->sheet, t.name, t.nlen);
    double vb[4];
    if (sv_viewbox(t.at, t.nat, vb)) {
        double w = sv_attr_len(u->at, u->nat, "width", sv_attr_len(t.at, t.nat, "width", vw, vw), vw);
        double hh = sv_attr_len(u->at, u->nat, "height", sv_attr_len(t.at, t.nat, "height", vh, vh), vh);
        double k = (w / vb[2] < hh / vb[3]) ? w / vb[2] : hh / vb[3];
        const double fit[6] = { k, 0, 0, k, (w - vb[2] * k) / 2.0 - vb[0] * k, (hh - vb[3] * k) / 2.0 - vb[1] * k };
        sv_mat_mul(c.m, fit, c.m);
    }
    if (!t.self_close)
        sv_walk(P, t.body, SV_WALK_CONTENT, (sv_span){ t.name, t.nlen }, &c, 0, use_depth + 1, &seen);
}

static void sv_walk(sv_parser *P, size_t i, int mode, sv_span stop, const sv_ctx *base,
                    int inline_root, int use_depth, int *seen_svg) {
    const char *markup = P->s;
    const size_t len = P->len;
    sv_image *out = P->out;
    const sv_sheet *sheet = P->sheet;
    /* The <g> context stack. Explicit, not recursion: a hostile document must not
     * be able to drive the C stack (spec 2, SV_MAX_DEPTH); only <use> recurses. */
    sv_ctx stack[SV_MAX_DEPTH + 1];
    size_t depth = 0;
    stack[0] = *base;
    /* Names of the currently open elements that pushed a context, so a close tag
     * pops exactly the level it opened. */
    const char *open_name[SV_MAX_DEPTH + 1];
    size_t open_nlen[SV_MAX_DEPTH + 1];
    int opened = 0;
    while (i < len) {
        if (mode == SV_WALK_ONE && opened && depth == 0) return;
        if (markup[i] != '<') { ++i; continue; }
        size_t p = i + 1;
        if (p < len && (markup[p] == '!' || markup[p] == '?')) {
            /* comment / doctype / PI: skip to the next '>' */
            while (p < len && markup[p] != '>') ++p;
            i = (p < len) ? p + 1 : len;
            continue;
        }
        int closing = 0;
        if (p < len && markup[p] == '/') { closing = 1; ++p; }
        size_t ns = p;
        while (p < len && !sv_is_space(markup[p]) && markup[p] != '>' && markup[p] != '/') ++p;
        size_t nlen = p - ns;
        if (nlen == 0) { i = p + 1; continue; }
        const char *name = markup + ns;

        if (closing) {
            if (mode == SV_WALK_CONTENT && depth == 0 && nlen == stop.n && memcmp(name, stop.s, nlen) == 0) return;
            /* Pop the context this element pushed, if it is the one on top. */
            if (depth > 0 && open_nlen[depth] == nlen) {
                int same = 1;
                for (size_t k = 0; k < nlen; ++k)
                    if (sv_lower(open_name[depth][k]) != sv_lower(name[k])) { same = 0; break; }
                if (same) --depth;
            }
            while (p < len && markup[p] != '>') ++p;
            i = (p < len) ? p + 1 : len;
            continue;
        }

        sv_attr at[SV_MAX_ATTRS];
        size_t nat = 0;
        int self_close = 0;
        sv_scan_attrs(markup, len, &p, at, &nat, &self_close);
        i = p;
        opened = 1;
        if (++P->visits > SV_MAX_VISITS) return;

        if (sv_is_dropped_element(name, nlen)) {
            if (!self_close) sv_skip_subtree(markup, len, &i, name, nlen);
            continue;
        }

        if (sv_span_eq(name, nlen, "svg")) {
            double v[4];
            int root = !*seen_svg || (mode == SV_WALK_ALL && depth == 0);
            if (root && sv_viewbox(at, nat, v)) {
                out->vb_x = v[0]; out->vb_y = v[1];
                out->vb_w = v[2]; out->vb_h = v[3];
                out->has_viewbox = 1;
            }
            if (root) sv_aspect(at, nat, out);
            *seen_svg = 1;
            /* the page appends the used size after the author's attributes: the last one counts */
            double w = sv_root_len(at, nat, "width");
            double h = sv_root_len(at, nat, "height");
            if (root && w > 0.0) out->width = w;
            if (root && h > 0.0) out->height = h;
            /* A nested <svg> keeps the outer dimensions; only the root sets them. */
            if (depth < SV_MAX_DEPTH) {
                sv_ctx next = stack[depth];
                if (inline_root && depth == 0) sv_ctx_from_inline_root(&next, at, nat, sheet);
                else sv_ctx_from_attrs(&next, at, nat, sheet, name, nlen);
                ++depth;
                stack[depth] = next;
                open_name[depth] = name;
                open_nlen[depth] = nlen;
            }
            continue;
        }

        if (!*seen_svg) continue;   /* markup outside any <svg> is not ours */

        if (sv_span_eq(name, nlen, "g") || sv_span_eq(name, nlen, "a")
            || sv_span_eq(name, nlen, "switch")) {
            if (!self_close && depth < SV_MAX_DEPTH) {
                sv_ctx next = stack[depth];
                sv_ctx_from_attrs(&next, at, nat, sheet, name, nlen);
                sv_take_clip(P, &next, use_depth);
                ++depth;
                stack[depth] = next;
                open_name[depth] = name;
                open_nlen[depth] = nlen;
            }
            continue;
        }

        sv_ctx ctx = stack[depth];
        sv_ctx_from_attrs(&ctx, at, nat, sheet, name, nlen);
        sv_take_clip(P, &ctx, use_depth);

        if (sv_span_eq(name, nlen, "rect")) {
            double w = sv_attr_len(at, nat, "width", 0.0, sv_vw(out));
            double h = sv_attr_len(at, nat, "height", 0.0, sv_vh(out));
            if (w <= 0.0 || h <= 0.0) continue;
            sv_shape *sh = sv_new_shape(P, SV_RECT, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_len(at, nat, "x", 0.0, sv_vw(out));
            sh->b = sv_attr_len(at, nat, "y", 0.0, sv_vh(out));
            sh->c = w; sh->d = h;
            sh->rx = sv_attr_num(at, nat, "rx", 0.0);
            sh->ry = sv_attr_num(at, nat, "ry", sh->rx);
            if (sh->rx <= 0.0) sh->rx = sh->ry;
            if (sh->rx > w / 2.0) sh->rx = w / 2.0;
            if (sh->ry > h / 2.0) sh->ry = h / 2.0;
        } else if (sv_span_eq(name, nlen, "use")) {
            sv_tag u = { .name = name, .nlen = nlen, .nat = nat, .self_close = self_close };
            memcpy(u.at, at, sizeof u.at);
            sv_use(P, &u, &ctx, use_depth);
            if (!self_close) sv_skip_subtree(markup, len, &i, name, nlen);
        } else if (sv_span_eq(name, nlen, "image")) {
            sv_tag u = { .nat = nat };
            memcpy(u.at, at, sizeof u.at);
            sv_span hr = sv_href(&u);
            double w = sv_attr_len(at, nat, "width", 0.0, sv_vw(out));
            double h = sv_attr_len(at, nat, "height", 0.0, sv_vh(out));
            if (!self_close) sv_skip_subtree(markup, len, &i, name, nlen);
            /* Only bytes the markup itself carries: any other address is not representable. */
            if (P->in_clip || w <= 0.0 || h <= 0.0 || hr.n < 11 || !sv_span_eq(hr.s, 11, "data:image/")) continue;
            sv_shape *sh = sv_new_shape(P, SV_IMAGE, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_len(at, nat, "x", 0.0, sv_vw(out));
            sh->b = sv_attr_len(at, nat, "y", 0.0, sv_vh(out));
            sh->c = w; sh->d = h;
            sh->first = (size_t)(hr.s - markup);
            sh->count = hr.n;
        } else if (sv_span_eq(name, nlen, "circle")) {
            double r = sv_attr_num(at, nat, "r", 0.0);
            if (r <= 0.0) continue;
            sv_shape *sh = sv_new_shape(P, SV_CIRCLE, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_num(at, nat, "cx", 0.0);
            sh->b = sv_attr_num(at, nat, "cy", 0.0);
            sh->c = r;
        } else if (sv_span_eq(name, nlen, "ellipse")) {
            double rx = sv_attr_num(at, nat, "rx", 0.0);
            double ry = sv_attr_num(at, nat, "ry", 0.0);
            if (rx <= 0.0 || ry <= 0.0) continue;
            sv_shape *sh = sv_new_shape(P, SV_ELLIPSE, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_num(at, nat, "cx", 0.0);
            sh->b = sv_attr_num(at, nat, "cy", 0.0);
            sh->c = rx; sh->d = ry;
        } else if (sv_span_eq(name, nlen, "line")) {
            sv_shape *sh = sv_new_shape(P, SV_LINE, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_num(at, nat, "x1", 0.0);
            sh->b = sv_attr_num(at, nat, "y1", 0.0);
            sh->c = sv_attr_num(at, nat, "x2", 0.0);
            sh->d = sv_attr_num(at, nat, "y2", 0.0);
            /* A line has no interior: only the stroke can paint it. */
            sh->fill = -1;
            if (sh->stroke < 0 && sh->stroke != CC_COLOR_CURRENT) sh->stroke = 0x000000;
        } else if (sv_span_eq(name, nlen, "polyline") || sv_span_eq(name, nlen, "polygon")) {
            size_t vl = 0;
            const char *pts = sv_attr_get(at, nat, "points", &vl);
            if (pts == NULL) continue;
            int is_poly = sv_span_eq(name, nlen, "polygon");
            sv_shape *sh = sv_new_shape(P, is_poly ? SV_POLYGON : SV_POLYLINE, &ctx);
            if (sh == NULL) continue;
            sv_parse_points(out, sh, pts, vl);
            if (sh->count < 2) { --out->nshape; continue; }
            if (!is_poly) sh->fill = -1;   /* an open polyline is stroked, not filled */
        } else if (sv_span_eq(name, nlen, "path")) {
            size_t vl = 0;
            const char *d = sv_attr_get(at, nat, "d", &vl);
            if (d == NULL) continue;
            sv_shape *sh = sv_new_shape(P, SV_PATH, &ctx);
            if (sh == NULL) continue;
            sv_parse_path(out, sh, d, vl);
            if (sh->count == 0) { --out->nshape; continue; }
        } else if (sv_span_eq(name, nlen, "text") || sv_span_eq(name, nlen, "tspan")) {
            sv_shape *sh = P->in_clip ? NULL : sv_new_shape(P, SV_TEXT, &ctx);
            if (sh == NULL) continue;
            sh->a = sv_attr_num(at, nat, "x", 0.0);
            sh->b = sv_attr_num(at, nat, "y", 0.0);
            sh->c = ctx.font_size;
            if (!self_close) sv_collect_text(markup, len, &i, sh->text, sizeof sh->text);
            if (sh->text[0] == '\0') { --out->nshape; continue; }
        }
        /* Any other element: ignored, its children still visited (a <title> or
         * <desc> carries no geometry, and an unknown wrapper must not hide one). */
    }
}

static sv_status sv_parse_root(const char *markup, size_t len, sv_image *out, int root_fill,
                               int inline_root, double box_w, double box_h) {
    if (markup == NULL || out == NULL) return SV_ERR_NULL_ARG;
    memset(out, 0, offsetof(sv_image, segs));
    if (len > SV_MAX_INPUT) return SV_ERR_LIMIT;
    /* root_fill seeds the default fill every shape inherits until a fill attribute up
     * its <g> chain overrides it: the CSS `fill` on the <svg> element. A negative
     * value other than currentColor is meaningless as a root default, so it falls back
     * to the SVG default (black) -- sv_parse's own callers pass black. */
    if (root_fill < 0 && root_fill != CC_COLOR_CURRENT) root_fill = 0x000000;

    out->width = 0.0; out->height = 0.0;
    if (box_w > 0.0 && box_h > 0.0 && box_w <= SV_MAX_BOX && box_h <= SV_MAX_BOX) {
        out->box_w = box_w;
        out->box_h = box_h;
    }

    sv_ctx base;
    memset(&base, 0, sizeof base);
    base.fill = root_fill;     /* SVG default fill is black, or the CSS override */
    base.stroke = -1;          /* ...and the default stroke is none */
    base.stroke_w = 1.0;
    base.opacity = 100;
    base.fill_opacity = 100;
    base.stroke_opacity = 100;
    base.font_size = 16.0;
    base.clip = base.tint = -1;
    sv_mat_identity(base.m);

    /* The SVG's own <style> rules, gathered first: a sheet may follow its shapes. */
    sv_sheet sheet_store;
    sv_sheet_collect(&sheet_store, markup, len);

    sv_parser P;
    memset(&P, 0, sizeof P);
    P.s = markup;
    P.len = len;
    P.out = out;
    P.sheet = &sheet_store;
    int seen_svg = 0;
    sv_walk(&P, 0, SV_WALK_ALL, (sv_span){ NULL, 0 }, &base, inline_root, 0, &seen_svg);

    if (!seen_svg || out->nshape == 0) {
        memset(out, 0, offsetof(sv_image, segs));
        return SV_ERR_PARSE;
    }

    /* Intrinsic size: explicit width/height (one alone takes the other from the viewBox's ratio), else
     * the viewBox, else the CSS default replaced-element size. */
    if (out->has_viewbox && out->vb_w > 0.0 && out->vb_h > 0.0) {
        if (out->width > 0.0 && out->height <= 0.0) out->height = out->width * out->vb_h / out->vb_w;
        else if (out->height > 0.0 && out->width <= 0.0) out->width = out->height * out->vb_w / out->vb_h;
    }
    out->ratio_only = out->has_viewbox && out->width <= 0.0 && out->height <= 0.0;
    if (out->width <= 0.0)
        out->width = out->has_viewbox ? out->vb_w : SV_DEFAULT_W;
    if (out->height <= 0.0)
        out->height = out->has_viewbox ? out->vb_h : SV_DEFAULT_H;
    return SV_OK;
}
