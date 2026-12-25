/*
 * css_select — selector engine of the author-CSS module. See include/css_select.h,
 * spec/css_select.md.
 *
 * Hostile content: bounded (compounds/attrs/token caps), fails closed (anything
 * unsupported drops the whole selector), pure (no allocation, no I/O).
 */

#include "css_select.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/* CSS Syntax 4.3.7 escape consumption (moved from css.c; shared by quoted
 * content values and selector identifiers). Backslash +
 * 1-6 hex digits (then one optional whitespace, eaten as the terminator) is the
 * codepoint, emitted UTF-8; backslash + newline eats both (continuation);
 * backslash + anything else is that char; a trailing backslash is dropped. Null,
 * surrogates and > U+10FFFF become U+FFFD. Decoded output only ever shrinks,
 * except \0-like escapes (2 chars -> 3 bytes), so the write is capped and a
 * hostile value truncates instead of overflowing. */
int csel_hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

size_t csel_emit_utf8(unsigned int cp, char *out) {
    if (cp == 0 || (cp >= 0xD800 && cp <= 0xDFFF) || cp > 0x10FFFF)
        cp = 0xFFFD;
    if (cp < 0x80) { out[0] = (char)cp; return 1; }
    if (cp < 0x800) {
        out[0] = (char)(0xC0 | (cp >> 6));
        out[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    }
    if (cp < 0x10000) {
        out[0] = (char)(0xE0 | (cp >> 12));
        out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    }
    out[0] = (char)(0xF0 | (cp >> 18));
    out[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
    out[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
    out[3] = (char)(0x80 | (cp & 0x3F));
    return 4;
}

void csel_unescape(char *dst, size_t cap, const char *src, size_t n) {
    size_t o = 0, i = 0;
    while (i < n && o + 1 < cap) {
        if (src[i] != '\\' || i + 1 >= n) {
            if (src[i] == '\\') break; /* trailing backslash: dropped */
            dst[o++] = src[i++];
            continue;
        }
        char nx = src[i + 1];
        if (nx == '\n') { i += 2; continue; }
        if (nx == '\r') { i += 2; if (i < n && src[i] == '\n') ++i; continue; }
        int hv = csel_hex_val(nx);
        if (hv < 0) {
            if (o + 1 >= cap) break;
            dst[o++] = nx;
            i += 2;
            continue;
        }
        unsigned int cp = 0;
        size_t k = 0;
        while (k < 6 && i + 1 + k < n && csel_hex_val(src[i + 1 + k]) >= 0) {
            cp = cp * 16u + (unsigned int)csel_hex_val(src[i + 1 + k]);
            ++k;
        }
        i += 1 + k;
        if (i < n && (src[i] == ' ' || src[i] == '\t')) ++i;
        else if (i < n && src[i] == '\n') ++i;
        else if (i + 1 < n && src[i] == '\r' && src[i + 1] == '\n') i += 2;
        else if (i < n && src[i] == '\r') ++i;
        char enc[4];
        size_t elen = csel_emit_utf8(cp, enc);
        if (o + elen >= cap) break;
        memcpy(dst + o, enc, elen);
        o += elen;
    }
    dst[o] = '\0';
}


size_t csel_escape_len(const char *s, size_t i, size_t b) {
    if (i >= b || s[i] != '\\') return 0;
    if (i + 1 >= b || s[i + 1] == '\n' || s[i + 1] == '\r' || s[i + 1] == '\f') return 0;
    size_t k = i + 1;
    if (csel_hex_val(s[k]) < 0) return 2;
    size_t h = 0;
    while (h < 6 && k < b && csel_hex_val(s[k]) >= 0) { ++k; ++h; }
    if (k + 1 < b && s[k] == '\r' && s[k + 1] == '\n') k += 2;
    else if (k < b && (s[k] == ' ' || s[k] == '\t' || s[k] == '\n' || s[k] == '\r' ||
                       s[k] == '\f')) ++k;
    return k - i;
}

size_t csel_decl_end(const char *s, size_t i, size_t b, int stop_brace) {
    int depth = 0;
    char q = 0;
    for (; i < b; ++i) {
        char c = s[i];
        if (c == '\\' && i + 1 < b) { ++i; continue; }
        if (q) { if (c == q) q = 0; continue; }
        if (c == '"' || c == '\'') q = c;
        else if (c == '(') ++depth;
        else if (c == ')') { if (depth > 0) --depth; }
        else if (depth == 0 && (c == ';' || (stop_brace && c == '}'))) return i;
    }
    return b;
}

/* 64-bit FNV-1a of the whole identifier: what makes a folded long name exact up to
 * a hash collision -- and a collision only lets a page style its own elements. */
static unsigned long long ident_hash(const char *s, size_t n) {
    unsigned long long h = 1469598103934665603ull;
    for (size_t i = 0; i < n; ++i) { h ^= (unsigned char)s[i]; h *= 1099511628211ull; }
    return h;
}

void csel_ident_fold(const char *src, size_t len, char *dst) {
    static const char hex[] = "0123456789abcdef";
    if (len < CSS_TOK_MAX) {
        memcpy(dst, src, len);
        dst[len] = '\0';
        return;
    }
    memcpy(dst, src, CSEL_FOLD_PREFIX);
    size_t o = CSEL_FOLD_PREFIX;
    dst[o++] = CSEL_FOLD_MARK;
    unsigned long long h = ident_hash(src, len);
    for (int k = 15; k >= 0; --k) dst[o++] = hex[(h >> (4 * k)) & 0xFu];
    dst[o] = '\0';
}

int csel_ident_eq(const char *stored, const char *tok, size_t tlen) {
    if (stored == NULL || tok == NULL) return 0;
    if (tlen < CSS_TOK_MAX) return strlen(stored) == tlen && memcmp(stored, tok, tlen) == 0;
    char f[CSS_TOK_MAX];
    csel_ident_fold(tok, tlen, f);
    return strcmp(stored, f) == 0;
}

int csel_read_ident(const char *s, size_t *ip, size_t b, char *dst, int lower) {
    size_t i = *ip;
    size_t a = i;
    while (i < b) {
        size_t el = csel_escape_len(s, i, b);
        if (el > 0) { i += el; continue; }
        if (csel_ident_ch(s[i]) || (unsigned char)s[i] >= 0x80) { ++i; continue; }
        break;
    }
    if (i == a) return 0;
    char buf[CSEL_IDENT_SCRATCH];
    size_t n;
    if (memchr(s + a, '\\', i - a) != NULL) {
        csel_unescape(buf, sizeof buf, s + a, i - a);
        n = strlen(buf);
    } else {
        n = i - a;
        if (n >= sizeof buf) n = sizeof buf - 1;
        memcpy(buf, s + a, n);
        buf[n] = '\0';
    }
    if (n == 0) return 0;
    if (lower) for (size_t k = 0; k < n; ++k) buf[k] = csel_lower_ch(buf[k]);
    csel_ident_fold(buf, n, dst);
    *ip = i;
    return 1;
}


/* Parses one attribute selector starting at s[*ip] == '[' (within s[.,b)) into *am.
 * Advances *ip past the closing ']'. Returns 1 if supported, 0 (fail closed) on any
 * malformation (no name, unknown operator, unterminated). Grammar:
 *   '[' ws name ws ( ']' | op '=' ws value ws (i|s)? ws ']' )
 * value may be quoted (single/double; quotes stripped, may contain whitespace). */
static int parse_attr_sel(const char *s, size_t *ip, size_t b, css_attr_match *am) {
    size_t i = *ip + 1;  /* past '[' */
    memset(am, 0, sizeof *am);
    while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;

    size_t k = 0;
    while (i < b && csel_ident_ch(s[i])) {
        if (k + 1 < CSS_TOK_MAX) am->name[k++] = csel_lower_ch(s[i]);
        ++i;
    }
    am->name[k] = '\0';
    if (k == 0) return 0;  /* no attribute name */
    while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;

    if (i < b && s[i] == ']') { am->op = ATTR_PRESENT; *ip = i + 1; return 1; }

    if (i < b && s[i] == '=') { am->op = ATTR_EQ; ++i; }
    else if (i + 1 < b && s[i + 1] == '=') {
        switch (s[i]) {
            case '~': am->op = ATTR_TILDE;  break;
            case '|': am->op = ATTR_PIPE;   break;
            case '^': am->op = ATTR_CARET;  break;
            case '$': am->op = ATTR_DOLLAR; break;
            case '*': am->op = ATTR_STAR;   break;
            default:  return 0;            /* unknown operator */
        }
        i += 2;
    } else {
        return 0;
    }

    while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;
    char q = 0;
    if (i < b && (s[i] == '"' || s[i] == '\'')) { q = s[i]; ++i; }
    size_t vk = 0;
    while (i < b) {
        char ch = s[i];
        if (q) { if (ch == q) { ++i; break; } }
        else if (ch == ']' || ch == ' ' || ch == '\t') break;
        if (vk + 1 < CSS_TOK_MAX) am->value[vk++] = ch;
        ++i;
    }
    am->value[vk] = '\0';

    while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;
    if (i < b && (s[i] == 'i' || s[i] == 'I')) { am->ci = 1; ++i; }
    else if (i < b && (s[i] == 's' || s[i] == 'S')) { am->ci = 0; ++i; }
    while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;
    if (i >= b || s[i] != ']') return 0;   /* unterminated attribute selector */
    *ip = i + 1;
    return 1;
}

/* Parses the An+B argument of the nth-child family, s[a,b) (surrounding space
 * trimmed here). Accepts odd/even, N, An, An+B, An-B, n, -n+B, +n... (spaces
 * around the +/- of the B part allowed, case-insensitive n). |A| and |B| are
 * bounded by CSS_NTH_MAX; anything else fails (drops the selector). */
static int parse_nth_arg(const char *s, size_t a, size_t b, int *A, int *B) {
    while (a < b && (s[a] == ' ' || s[a] == '\t')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t')) --b;
    if (a >= b) return 0;

    if (b - a == 3 && csel_span_eq(s + a, "odd", 3, 1))  { *A = 2; *B = 1; return 1; }
    if (b - a == 4 && csel_span_eq(s + a, "even", 4, 1)) { *A = 2; *B = 0; return 1; }

    size_t i = a;
    int sign1 = 1;
    if (s[i] == '+' || s[i] == '-') { sign1 = (s[i] == '-') ? -1 : 1; ++i; }
    long v1 = 0;
    int digits1 = 0;
    while (i < b && s[i] >= '0' && s[i] <= '9') {
        v1 = v1 * 10 + (s[i] - '0');
        if (v1 > CSS_NTH_MAX) return 0;
        digits1 = 1;
        ++i;
    }

    if (i < b && (s[i] == 'n' || s[i] == 'N')) {
        ++i;
        *A = sign1 * (int)(digits1 ? v1 : 1);
        while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;
        if (i >= b) { *B = 0; return 1; }
        int sign2;
        if (s[i] == '+') sign2 = 1;
        else if (s[i] == '-') sign2 = -1;
        else return 0;
        ++i;
        while (i < b && (s[i] == ' ' || s[i] == '\t')) ++i;
        long v2 = 0;
        int digits2 = 0;
        while (i < b && s[i] >= '0' && s[i] <= '9') {
            v2 = v2 * 10 + (s[i] - '0');
            if (v2 > CSS_NTH_MAX) return 0;
            digits2 = 1;
            ++i;
        }
        if (!digits2 || i < b) return 0;
        *B = sign2 * (int)v2;
        return 1;
    }

    if (!digits1 || i < b) return 0;   /* bare number only */
    *A = 0;
    *B = sign1 * (int)v1;
    return 1;
}

/* Forward declaration for parse_pseudo sub-selector parsing. */
typedef struct sub_fn { size_t a, b; int slot; } sub_fn;   /* a nested pseudo's argument list, unread */
static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn);
static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int rel);

/* Parses one pseudo-class starting at s[*ip] == ':' (within s[.,b)) into *pm.
 * Advances *ip past it (including a (arg) for the nth-child family). Returns 1
 * if supported, 0 (fail closed) otherwise — unknown names, functional pseudos
 * other than nth-child/nth-last-child, and pseudo-ELEMENTS other than
 * ::before/::after (including the legacy single-colon :first-line/:first-letter,
 * which have no first-line model here) drop the whole selector. Single-colon
 * :before/:after are the CSS 2.1 §5.12.3 legacy spelling of the pseudo-elements
 * and match exactly like the double-colon form. */
static int is_sel_space(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f';
}

/* 1 when the :not( / :is( / :where( at s[open] holds just one :has(...): *in is at that ':', *end at the closing
 * parenthesis of the :not(). */
static int only_has_arg(const char *s, size_t open, size_t b, size_t *in, size_t *end) {
    size_t i = open + 1;
    while (i < b && is_sel_space(s[i])) ++i;
    if (b - i < 5 || !csel_span_eq(s + i, ":has(", 5, 1)) return 0;
    *in = i;
    int depth = 0;
    for (i += 4; i < b;) {
        size_t esc = csel_escape_len(s, i, b);
        if (esc > 0) { i += esc; continue; }
        if (s[i] == '(' || s[i] == '[') ++depth;
        else if ((s[i] == ')' || s[i] == ']') && --depth == 0) break;
        ++i;
    }
    if (i >= b) return 0;
    for (++i; i < b && is_sel_space(s[i]); ++i) { }
    *end = i;
    return i < b && s[i] == ')';
}

static int parse_pseudo(const char *s, size_t *ip, size_t b, css_pseudo_match *pm,
                        css_sel *sel) {
    size_t i = *ip + 1;  /* past ':' */
    memset(pm, 0, sizeof *pm);
    if (i < b && s[i] == ':') {
        /* ::before / ::after pseudo-element */
        ++i;  /* past second ':' */
        char pename[CSS_TOK_MAX];
        size_t nk = 0;
        while (i < b && csel_ident_ch(s[i])) {
            if (nk + 1 < sizeof pename) pename[nk++] = csel_lower_ch(s[i]);
            ++i;
        }
        pename[nk] = '\0';
        if (csel_ci_eq(pename, "before"))       pm->kind = PSEUDO_BEFORE;
        else if (csel_ci_eq(pename, "after"))   pm->kind = PSEUDO_AFTER;
        /* The vendor spellings are the same pseudo-element (one selector list
         * with an unknown one is dropped whole, which is why authors split them). */
        else if (csel_ci_eq(pename, "placeholder") ||
                 csel_ci_eq(pename, "-webkit-input-placeholder") ||
                 csel_ci_eq(pename, "-moz-placeholder"))
            pm->kind = PSEUDO_PLACEHOLDER;
        else if (csel_ci_eq(pename, "backdrop")) pm->kind = PSEUDO_BACKDROP;
        else return 0;  /* unsupported pseudo-element */
        *ip = i;
        return 1;
    }

    char name[CSS_TOK_MAX];
    size_t nk = 0;
    while (i < b && csel_ident_ch(s[i])) {
        if (nk + 1 < sizeof name) name[nk++] = csel_lower_ch(s[i]);
        ++i;
    }
    name[nk] = '\0';
    if (nk == 0) return 0;

    int wants_arg = 0;
    if (csel_ci_eq(name, "link") || csel_ci_eq(name, "any-link")) pm->kind = PSEUDO_LINK;
    else if (csel_ci_eq(name, "visited"))
        pm->kind = PSEUDO_NEVER;
    else if (csel_ci_eq(name, "hover"))          pm->kind = PSEUDO_HOVER;
    else if (csel_ci_eq(name, "active"))         pm->kind = PSEUDO_ACTIVE;
    else if (csel_ci_eq(name, "focus"))          pm->kind = PSEUDO_FOCUS;
    else if (csel_ci_eq(name, "focus-within"))   pm->kind = PSEUDO_FOCUS_WITHIN;
    else if (csel_ci_eq(name, "focus-visible"))  pm->kind = PSEUDO_FOCUS_VISIBLE;
    else if (csel_ci_eq(name, "root"))        pm->kind = PSEUDO_ROOT;
    else if (csel_ci_eq(name, "first-child")) pm->kind = PSEUDO_FIRST_CHILD;
    else if (csel_ci_eq(name, "last-child"))  pm->kind = PSEUDO_LAST_CHILD;
    else if (csel_ci_eq(name, "only-child"))  pm->kind = PSEUDO_ONLY_CHILD;
    else if (csel_ci_eq(name, "nth-child"))      { pm->kind = PSEUDO_NTH_CHILD; wants_arg = 1; }
    else if (csel_ci_eq(name, "nth-last-child")) { pm->kind = PSEUDO_NTH_LAST_CHILD; wants_arg = 1; }
    else if (csel_ci_eq(name, "checked"))  pm->kind = PSEUDO_CHECKED;
    else if (csel_ci_eq(name, "disabled")) pm->kind = PSEUDO_DISABLED;
    else if (csel_ci_eq(name, "enabled"))  pm->kind = PSEUDO_ENABLED;
    else if (csel_ci_eq(name, "not"))      { pm->kind = PSEUDO_NOT; wants_arg = 2; }
    else if (csel_ci_eq(name, "is"))       { pm->kind = PSEUDO_IS; wants_arg = 2; }
    else if (csel_ci_eq(name, "where"))    { pm->kind = PSEUDO_WHERE; wants_arg = 2; }
    else if (csel_ci_eq(name, "has"))      { pm->kind = PSEUDO_HAS; wants_arg = 2; }
    else if (csel_ci_eq(name, "nth-of-type"))      { pm->kind = PSEUDO_NTH_OF_TYPE; wants_arg = 1; }
    else if (csel_ci_eq(name, "nth-last-of-type")) { pm->kind = PSEUDO_NTH_LAST_OF_TYPE; wants_arg = 1; }
    else if (csel_ci_eq(name, "first-of-type"))    pm->kind = PSEUDO_FIRST_OF_TYPE;
    else if (csel_ci_eq(name, "last-of-type"))     pm->kind = PSEUDO_LAST_OF_TYPE;
    else if (csel_ci_eq(name, "only-of-type"))     pm->kind = PSEUDO_ONLY_OF_TYPE;
    else if (csel_ci_eq(name, "empty"))            pm->kind = PSEUDO_EMPTY;
    else if (csel_ci_eq(name, "before"))           pm->kind = PSEUDO_BEFORE;
    else if (csel_ci_eq(name, "after"))            pm->kind = PSEUDO_AFTER;
    else if (csel_ci_eq(name, "target"))           pm->kind = PSEUDO_TARGET;
    else if (csel_ci_eq(name, "scope"))            pm->kind = PSEUDO_SCOPE;
    else if (csel_ci_eq(name, "defined"))          pm->kind = PSEUDO_DEFINED;
    else if (csel_ci_eq(name, "popover-open"))     pm->kind = PSEUDO_POPOVER_OPEN;
    else if (csel_ci_eq(name, "modal"))            pm->kind = PSEUDO_MODAL;
    else if (csel_ci_eq(name, "fullscreen"))       pm->kind = PSEUDO_FULLSCREEN;
    else if (csel_ci_eq(name, "open"))             pm->kind = PSEUDO_OPEN;
    else if (csel_ci_eq(name, "lang"))             { pm->kind = PSEUDO_LANG; wants_arg = 3; }
    else return 0;   /* unknown pseudo-class: drop the selector */

    if (wants_arg == 1) {
        if (i >= b || s[i] != '(') return 0;
        size_t as = ++i;
        while (i < b && s[i] != ')') ++i;
        if (i >= b) return 0;   /* unterminated */
        if (!parse_nth_arg(s, as, i, &pm->a, &pm->b)) return 0;
        ++i;   /* past ')' */
    } else if (wants_arg == 2) {
        /* Parse comma-separated sub-selectors inside (:not/.is/:where). The content
         * between ( and ) is split on commas (not inside [] or ()); each segment is
         * parsed as a simple compound (tag, .class, #id only, no combinators). At
         * most CSS_MAX_SUB_SELS total per selector, no nesting. */
        if (i >= b || s[i] != '(') return 0;
        if (pm->kind != PSEUDO_HAS) {
            size_t in = 0, end = 0;
            int outer = pm->kind;
            if (only_has_arg(s, i, b, &in, &end)) {   /* :not/:is/:where(:has(...)): one pseudo */
                if (!parse_pseudo(s, &in, end, pm, sel)) return 0;
                pm->negated = (outer == PSEUDO_NOT);
                pm->weightless = (outer == PSEUDO_WHERE);
                *ip = end + 1;
                return 1;
            }
        }
        /* :not() and :has() are not forgiving (Selectors 4 4.3): dropping an argument it
         * cannot read would exclude LESS than the author asked for. */
        int strict = (pm->kind == PSEUDO_NOT || pm->kind == PSEUDO_HAS), rel = (pm->kind == PSEUDO_HAS);
        size_t as = ++i;
        int depth = 0;
        size_t seg_start = as;
        pm->sub_first = sel->nsubs;
        pm->sub_count = 0;
        while (i < b) {
            size_t esc = csel_escape_len(s, i, b);
            if (esc > 0) { i += esc; continue; }
            if (s[i] == ')' && depth == 0) break;
            if (s[i] == '(') ++depth;
            else if (s[i] == '[') ++depth;
            else if (s[i] == ']' || s[i] == ')') { if (depth > 0) --depth; }
            else if (s[i] == ',' && depth == 0) {
                if (!take_sub_arg(s, seg_start, i, sel, strict, rel)) return 0;
                seg_start = i + 1;
            }
            ++i;
        }
        if (i >= b) return 0;   /* unterminated */
        /* Parse the last segment (after the last comma, or the only one). */
        if (!take_sub_arg(s, seg_start, i, sel, strict, rel)) return 0;
        pm->sub_count = sel->nsubs - pm->sub_first;
        ++i;   /* past ')' */
    } else if (wants_arg == 3) {
        /* :lang(ident): capture the language identifier (lowercased). */
        if (i >= b || s[i] != '(') return 0;
        size_t as = ++i;
        while (i < b && s[i] != ')') ++i;
        if (i >= b) return 0;
        size_t lk = 0;
        for (size_t j = as; j < i && lk + 1 < CSS_TOK_MAX; ++j) {
            if ((s[j] >= 'a' && s[j] <= 'z') || (s[j] >= 'A' && s[j] <= 'Z') ||
                s[j] == '-' || s[j] == '_')
                pm->lang[lk++] = csel_lower_ch(s[j]);
        }
        pm->lang[lk] = '\0';
        if (lk == 0) return 0;
        ++i;
    } else if (i < b && s[i] == '(') {
        return 0;   /* argument on a non-functional pseudo-class */
    }

    *ip = i;
    return 1;
}

/* The PSEUDO_* kind of an argument-less pseudo-class usable inside a
 * sub-selector, or -1. */
static int simple_pseudo_kind(const char *nm) {
    static const struct { const char *n; int k; } T[] = {
        { "link", PSEUDO_LINK }, { "any-link", PSEUDO_LINK }, { "visited", PSEUDO_NEVER },
        { "hover", PSEUDO_HOVER }, { "active", PSEUDO_ACTIVE }, { "focus", PSEUDO_FOCUS },
        { "focus-within", PSEUDO_FOCUS_WITHIN }, { "focus-visible", PSEUDO_FOCUS_VISIBLE },
        { "root", PSEUDO_ROOT }, { "first-child", PSEUDO_FIRST_CHILD },
        { "last-child", PSEUDO_LAST_CHILD }, { "only-child", PSEUDO_ONLY_CHILD },
        { "checked", PSEUDO_CHECKED }, { "disabled", PSEUDO_DISABLED },
        { "enabled", PSEUDO_ENABLED }, { "first-of-type", PSEUDO_FIRST_OF_TYPE },
        { "last-of-type", PSEUDO_LAST_OF_TYPE }, { "only-of-type", PSEUDO_ONLY_OF_TYPE },
        { "empty", PSEUDO_EMPTY }, { "target", PSEUDO_TARGET }, { "scope", PSEUDO_SCOPE },
        { "defined", PSEUDO_DEFINED }, { "popover-open", PSEUDO_POPOVER_OPEN },
        { "modal", PSEUDO_MODAL }, { "fullscreen", PSEUDO_FULLSCREEN }, { "open", PSEUDO_OPEN },
    };
    for (size_t k = 0; k < sizeof T / sizeof T[0]; ++k)
        if (strcmp(nm, T[k].n) == 0) return T[k].k;
    return -1;
}

/* Parses one SIMPLE sub-selector span s[a,b) for :not()/:is()/:where(): only
 * tag name, .class, #id, or [attr] (no pseudo-classes, no combinators).
 * The caller MUST trim leading/trailing space. Returns 1 if any component was
 * parsed; 0 means the span is empty or junk (fail closed for that alternative). */
int csel_sub_class(const css_sub_sel *sub, int k, char *out) {
    const char *p = sub->cls;
    for (; k > 0 && p != NULL; --k) { p = strchr(p, ' '); if (p != NULL) ++p; }
    if (p == NULL || *p == '\0') return 0;
    size_t n = strcspn(p, " ");
    memcpy(out, p, n);
    out[n] = '\0';
    return 1;
}

/* Adds one class to the sub-selector's list. 0 when it does not fit. */
static int sub_add_class(css_sub_sel *sub, const char *name) {
    size_t have = strlen(sub->cls), n = strlen(name);
    if (strchr(name, ' ') != NULL || have + n + 2 > sizeof sub->cls) return 0;
    if (have > 0) sub->cls[have++] = ' ';
    memcpy(sub->cls + have, name, n + 1);
    ++sub->has_cls;
    return 1;
}

static int parse_sub_compound(const char *s, size_t a, size_t b, css_sub_sel *sub, sub_fn *fn) {
    if (a >= b) return 0;
    memset(sub, 0, sizeof *sub);
    size_t i = a;
    if (s[i] == '*') {
        ++i;  /* universal: no type */
    } else if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z') ||
               s[i] == '_') {
        if (!csel_read_ident(s, &i, b, sub->tag, 1)) return 0;
        sub->has_tag = 1;
    }
    while (i < b) {
        if (s[i] == '.') {
            ++i;
            char name[CSS_TOK_MAX];
            if (!csel_read_ident(s, &i, b, name, 0) || !sub_add_class(sub, name)) return 0;
        } else if (s[i] == '#') {
            ++i;
            if (sub->has_id || !csel_read_ident(s, &i, b, sub->id, 0)) return 0;
            sub->has_id = 1;
        } else if (s[i] == '[') {
            if (sub->nattrs >= CSS_SUB_MAX_ATTRS) return 0;
            if (!parse_attr_sel(s, &i, b, &sub->attrs[sub->nattrs])) return 0;
            ++sub->nattrs;
        } else if (s[i] == ':' && i + 1 < b && s[i + 1] != ':') {
            /* A simple pseudo-class (state or structure): `:not(:focus)`,
             * `:not(:last-child)`. Functional ones stay out (fail closed). */
            ++i;
            char nm[CSS_TOK_MAX];
            size_t nk = 0;
            while (i < b && csel_ident_ch(s[i])) {
                if (nk + 1 < sizeof nm) nm[nk++] = csel_lower_ch(s[i]);
                ++i;
            }
            nm[nk] = '\0';
            if (i < b && s[i] == '(') {   /* functional: its span is read by the caller */
                int fk = strcmp(nm, "not") == 0 ? PSEUDO_NOT : strcmp(nm, "is") == 0 ? PSEUDO_IS
                       : strcmp(nm, "where") == 0 ? PSEUDO_WHERE : 0;
                if (fk == 0 || sub->fn_kind != 0) return 0;
                size_t e = i + 1;
                for (int depth = 0; e < b;) {
                    size_t esc = csel_escape_len(s, e, b);
                    if (esc > 0) { e += esc; continue; }
                    if (s[e] == ')' && depth == 0) break;
                    if (s[e] == '(' || s[e] == '[') ++depth;
                    else if ((s[e] == ')' || s[e] == ']') && depth > 0) --depth;
                    ++e;
                }
                if (e >= b) return 0;
                sub->fn_kind = fk;
                fn->a = i + 1;
                fn->b = e;
                i = e + 1;
                continue;
            }
            int kind = simple_pseudo_kind(nm);
            if (kind < 0 || sub->npseudos >= CSS_SUB_MAX_PSEUDOS) return 0;
            sub->pseudos[sub->npseudos++] = kind;
        } else {
            return 0;
        }
    }
    return sub->has_tag || sub->has_cls || sub->has_id || sub->nattrs > 0
        || sub->npseudos > 0 || sub->fn_kind != 0;
}

/* Reads the argument list of the functional pseudo-class of slot fn->slot into the free slots.
 * Returns 0 when the argument holding it cannot be represented. */
static int take_nested_list(const char *s, const sub_fn *fn, css_sel *sel) {
    int first = sel->nsubs, strict = sel->subs[fn->slot].fn_kind == PSEUDO_NOT, depth = 0;
    size_t seg = fn->a;
    for (size_t i = fn->a; i <= fn->b;) {
        size_t esc = i < fn->b ? csel_escape_len(s, i, fn->b) : 0;
        if (esc > 0) { i += esc; continue; }
        if (i == fn->b || (s[i] == ',' && depth == 0)) {
            if (!take_sub_arg(s, seg, i, sel, strict, 0)) return 0;
            seg = i + 1;
        } else if (s[i] == '(' || s[i] == '[') {
            ++depth;
        } else if ((s[i] == ')' || s[i] == ']') && depth > 0) {
            --depth;
        }
        ++i;
    }
    for (int k = first; k < sel->nsubs; ++k) {
        if (sel->subs[k].fn_kind != 0) return 0;   /* one level */
        sel->subs[k].nested = 1;
    }
    sel->subs[fn->slot].fn_first = first;
    sel->subs[fn->slot].fn_count = sel->nsubs - first;
    return 1;
}

/* The start of the LAST compound of s[a,b) (trimmed). *comb is the combinator on its left and
 * *left_end where what precedes it ends, or -1 when the span is that one compound. */
static size_t last_arg_compound(const char *s, size_t a, size_t b, int *comb, size_t *left_end) {
    size_t start = a, i = a;
    int depth = 0;
    *comb = -1;
    while (i < b) {
        size_t esc = csel_escape_len(s, i, b);
        if (esc > 0) { i += esc; continue; }
        char c = s[i];
        if (c == '(' || c == '[') ++depth;
        else if ((c == ')' || c == ']') && depth > 0) --depth;
        else if (depth == 0 && (is_sel_space(c) || c == '>' || c == '+' || c == '~')) {
            size_t e = i;
            int cb = COMB_DESCENDANT;
            for (; i < b && (is_sel_space(s[i]) || s[i] == '>' || s[i] == '+' || s[i] == '~'); ++i)
                if (!is_sel_space(s[i]))
                    cb = (s[i] == '>') ? COMB_CHILD : (s[i] == '+') ? COMB_ADJACENT : COMB_GENERAL;
            *comb = cb;
            *left_end = e;
            start = i;
            continue;
        }
        ++i;
    }
    return start;
}

/* Stores one functional-pseudo argument s[a,b) (untrimmed) into sel->subs[], a complex one
 * (several compounds) from right to left. rel: a :has() argument, which may start with a
 * combinator and join its compounds with any of the four.
 * Returns 0 only when strict (the :not() list) and the argument is unreadable or
 * the storage is full -- the caller then drops the whole selector. A forgiving
 * list (:is/:where) just skips such an argument. */
static int take_sub_arg(const char *s, size_t a, size_t b, css_sel *sel, int strict, int rel) {
    int anchor = COMB_DESCENDANT;
    while (a < b && is_sel_space(s[a])) ++a;
    if (rel && a < b && (s[a] == '>' || s[a] == '+' || s[a] == '~')) {
        anchor = (s[a] == '>') ? COMB_CHILD : (s[a] == '+') ? COMB_ADJACENT : COMB_GENERAL;
        ++a;
        while (a < b && is_sel_space(s[a])) ++a;
    }
    while (b > a && is_sel_space(s[b - 1])) --b;
    int first = sel->nsubs, comb = -1, nfn = 0;
    sub_fn fns[CSS_MAX_SUB_SELS];
    do {
        size_t left_end = a;
        size_t st = last_arg_compound(s, a, b, &comb, &left_end);
        if (sel->nsubs >= CSS_MAX_SUB_SELS ||
            (comb >= 0 && !rel && comb != COMB_DESCENDANT && comb != COMB_CHILD))
            break;
        css_sub_sel *sub = &sel->subs[sel->nsubs];
        int lone_star = (b - st == 1 && s[st] == '*' && (comb >= 0 || sel->nsubs > first));
        if (lone_star) memset(sub, 0, sizeof *sub);
        else if (!parse_sub_compound(s, st, b, sub, &fns[nfn])) break;
        if (sub->fn_kind != 0) fns[nfn++].slot = sel->nsubs;
        sub->is_left = (sel->nsubs > first);
        sub->has_left = (comb >= 0);
        sub->left_comb = (comb >= 0) ? comb : anchor;   /* of the leftmost: to :has()'s element */
        ++sel->nsubs;
        if (comb < 0) {   /* the argument is whole; the lists its compounds carry go after it */
            int k = 0;
            while (k < nfn && take_nested_list(s, &fns[k], sel)) ++k;
            if (k == nfn) return 1;
            break;
        }
        b = left_end;
    } while (b > a);
    sel->nsubs = first;   /* never half of an argument */
    return !strict;
}

/* Parses one COMPOUND selector span s[a,b) (no combinators, no surrounding space)
 * into *cp. sel holds the sub-selector storage for :not()/:is()/:where() 
 * pseudo-classes being parsed. Returns 1 if supported. */
static int parse_compound(const char *s, size_t a, size_t b, css_compound *cp,
                          css_sel *sel) {
    if (a >= b) return 0;
    memset(cp, 0, sizeof *cp);
    size_t i = a;
    if (s[i] == '*') {
        ++i;  /* universal: no type */
    } else if ((s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z')) {
        if (!csel_read_ident(s, &i, b, cp->tag, 1)) return 0;
        cp->has_tag = 1;
    } else if (s[i] != '.' && s[i] != '#' && s[i] != '[' && s[i] != ':') {
        return 0;
    }

    while (i < b) {
        if (s[i] == ':') {
            if (cp->npseudo >= CSS_MAX_PSEUDO_SEL) return 0;
            if (!parse_pseudo(s, &i, b, &cp->pseudos[cp->npseudo], sel)) return 0;
            ++cp->npseudo;
        } else if (s[i] == '.') {
            ++i;
            if (cp->ncls >= CSS_MAX_CLASSES_PER_SEL) return 0;
            if (!csel_read_ident(s, &i, b, cp->cls[cp->ncls], 0)) return 0;
            ++cp->ncls;
        } else if (s[i] == '#') {
            ++i;
            if (cp->has_id || !csel_read_ident(s, &i, b, cp->id, 0)) return 0;
            cp->has_id = 1;
        } else if (s[i] == '[') {
            if (cp->nattrs >= CSS_MAX_ATTR_SEL) return 0;
            if (!parse_attr_sel(s, &i, b, &cp->attrs[cp->nattrs])) return 0;
            ++cp->nattrs;
        } else {
            return 0;  /* unexpected char inside a compound */
        }
    }
    return 1;
}

/* Parses a complex selector span s[a,b) into *sel: a chain of compounds joined by
 * the descendant (whitespace), child (`>`), adjacent-sibling (`+`) or general-
 * sibling (`~`) combinator. Returns 1 if supported; anything unsupported drops
 * the whole selector (fail closed). A chain deeper than CSS_MAX_COMPOUNDS is
 * dropped. Whitespace inside a bracket (a quoted attribute value) or inside the
 * parentheses of :nth-child(...) does NOT split a compound. Specificity is the
 * sum over all compounds (id*100 + (class+attr+pseudo)*10 + type). */
/* ---- ancestor filter (include/css_select.h csel_anc_reject) ---- */

static unsigned long long feat_bits(unsigned kind, const char *tok, size_t len) {
    char folded[CSS_TOK_MAX];
    if (len >= CSS_TOK_MAX) {            /* the same fold csel_ident_eq applies to long names */
        csel_ident_fold(tok, len, folded);
        tok = folded;
        len = strlen(folded);
    }
    unsigned long long h = 1469598103934665603ull ^ ((unsigned long long)kind * 0x9E3779B97F4A7C15ull);
    for (size_t i = 0; i < len; ++i) { h ^= (unsigned char)tok[i]; h *= 1099511628211ull; }
    return (1ull << (h & 63u)) | (1ull << ((h >> 7) & 63u));
}

enum { FEAT_TAG = 1, FEAT_ID = 2, FEAT_CLASS = 3 };

/* One attribute name, as csel_ci_eq compares names. Bit 63 stays free for CSEL_ATTRS_KNOWN. */
static unsigned long long attr_bits(const char *name) {
    unsigned long long h = 1469598103934665603ull;
    for (; *name != '\0'; ++name) { h ^= (unsigned char)csel_lower_ch(*name); h *= 1099511628211ull; }
    return 1ull << ((h ^ (h >> 32)) % 63u);
}

typedef struct { unsigned long long feat, attr; } csel_req;

unsigned long long csel_element_feature_bits(const css_element *e) {
    unsigned long long b = 0;
    if (e == NULL) return 0;
    if (e->tag != NULL && e->tag[0] != '\0') b |= feat_bits(FEAT_TAG, e->tag, strlen(e->tag));
    if (e->id != NULL && e->id[0] != '\0') b |= feat_bits(FEAT_ID, e->id, strlen(e->id));
    for (size_t i = 0; i < e->nclasses; ++i)
        if (e->classes[i] != NULL && e->classes[i][0] != '\0')
            b |= feat_bits(FEAT_CLASS, e->classes[i], strlen(e->classes[i]));
    return b;
}

unsigned long long csel_element_attr_bits(const css_element *e) {
    unsigned long long b = CSEL_ATTRS_KNOWN;
    for (size_t i = 0; e != NULL && e->attrs != NULL && i < e->nattrs; ++i)
        if (e->attrs[i].name != NULL) b |= attr_bits(e->attrs[i].name);
    return b;
}

/* The bits one argument of :is()/:where() requires of the element it is tested against. */
static csel_req sub_req(const css_sub_sel *u) {
    csel_req r = { 0, 0 };
    char cls[CSS_TOK_MAX];
    if (u->has_tag && u->tag[0] != '\0') r.feat |= feat_bits(FEAT_TAG, u->tag, strlen(u->tag));
    if (u->has_id && u->id[0] != '\0') r.feat |= feat_bits(FEAT_ID, u->id, strlen(u->id));
    for (int k = 0; k < u->has_cls && csel_sub_class(u, k, cls); ++k)
        r.feat |= feat_bits(FEAT_CLASS, cls, strlen(cls));
    for (int k = 0; k < u->nattrs; ++k) r.attr |= attr_bits(u->attrs[k].name);
    for (int k = 0; k < u->npseudos; ++k)
        if (u->pseudos[k] == PSEUDO_ROOT) r.feat |= feat_bits(FEAT_TAG, "html", 4);
    return r;
}

/* What a compound requires of whatever element it is tested against: its tag, id, classes and
 * attribute names; :root is `html` (pseudo_matches); of :is()/:where(), what every argument
 * requires. Other pseudo-classes add nothing. */
static csel_req compound_req(const css_sel *sel, const css_compound *c) {
    csel_req r = { 0, 0 };
    if (c->has_tag && c->tag[0] != '\0') r.feat |= feat_bits(FEAT_TAG, c->tag, strlen(c->tag));
    if (c->has_id && c->id[0] != '\0') r.feat |= feat_bits(FEAT_ID, c->id, strlen(c->id));
    for (int k = 0; k < c->ncls; ++k)
        if (c->cls[k][0] != '\0') r.feat |= feat_bits(FEAT_CLASS, c->cls[k], strlen(c->cls[k]));
    for (int k = 0; k < c->nattrs; ++k) r.attr |= attr_bits(c->attrs[k].name);
    for (int k = 0; k < c->npseudo; ++k) {
        const css_pseudo_match *pm = &c->pseudos[k];
        if (pm->kind == PSEUDO_ROOT) r.feat |= feat_bits(FEAT_TAG, "html", 4);
        if ((pm->kind != PSEUDO_IS && pm->kind != PSEUDO_WHERE) || pm->sub_first < 0) continue;
        csel_req all = { ~0ull, ~0ull };
        int nargs = 0;
        for (int x = pm->sub_first; x < pm->sub_first + pm->sub_count && x < sel->nsubs; ++x) {
            if (!CSEL_SUB_IS_ARG(&sel->subs[x])) continue;
            csel_req a = sub_req(&sel->subs[x]);
            all.feat &= a.feat;
            all.attr &= a.attr;
            ++nargs;
        }
        if (nargs == 0) continue;
        r.feat |= all.feat;
        r.attr |= all.attr;
    }
    return r;
}

/* The filters of a parsed selector. The ancestors of the subject: walk left from it while the
 * combinator is descendant or child; each compound reached is an ancestor. A `+` or `~` stops the
 * walk (the compound to its left is a sibling, and nothing further is claimed). */
static void compute_reqs(css_sel *sel) {
    sel->anc_req = 0;
    int above = 1;
    for (int j = sel->nparts - 1; j >= 0; --j) {
        csel_req r = compound_req(sel, &sel->parts[j]);
        sel->part_req[j] = r.feat;
        if (j == sel->nparts - 1) {
            sel->subj_req = r.feat;
            sel->attr_req = r.attr;
        } else if (above) {
            sel->anc_req |= r.feat;
        }
        above = above && (sel->comb[j] == COMB_DESCENDANT || sel->comb[j] == COMB_CHILD);
    }
}

static int sub_slot_spec(const css_sub_sel *u) {
    return (u->has_id ? 100 : 0) + u->has_cls * 10 + u->nattrs * 10 + u->npseudos * 10
         + (u->has_tag ? 1 : 0);
}

/* What the slot's own functional pseudo-class adds: its most specific argument, :where() nothing. */
static int nested_spec(const css_sel *sel, const css_sub_sel *u) {
    int best = 0, arg = 0;
    if (u->fn_kind == PSEUDO_WHERE) return 0;
    for (int k = u->fn_first; k < u->fn_first + u->fn_count; ++k) {
        if (!sel->subs[k].is_left) arg = 0;
        arg += sub_slot_spec(&sel->subs[k]);
        if (arg > best) best = arg;
    }
    return best;
}

static int csel_parse_core(const char *s, size_t a, size_t b, css_sel *sel) {
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\n' || s[a] == '\r')) ++a;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\n' || s[b-1] == '\r')) --b;
    if (a >= b) return 0;

    /* Header only: each compound is cleared as it is started, so a one-compound selector does not
     * pay for the other seven (a css_sel is ~12.8 KiB). */
    memset(sel, 0, offsetof(css_sel, parts));
    int n = 0;
    size_t i = a;
    while (i < b) {
        /* Skip the separator before this compound, noting a combinator char. At
         * most ONE of `>`/`+`/`~` may appear between two compounds. */
        int comb = COMB_DESCENDANT, comb_seen = 0;
        while (i < b && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' ||
                         s[i] == '\r' || s[i] == '>' || s[i] == '+' || s[i] == '~')) {
            if (s[i] == '>' || s[i] == '+' || s[i] == '~') {
                if (comb_seen) return 0;   /* `>>`, `+ +`, `> +`... invalid */
                comb_seen = 1;
                comb = (s[i] == '>') ? COMB_CHILD :
                       (s[i] == '+') ? COMB_ADJACENT : COMB_GENERAL;
            }
            ++i;
        }
        if (i >= b) { if (comb_seen) return 0; break; } /* trailing combinator */
        if (n == 0 && comb_seen) return 0;              /* leading combinator */

        /* The compound runs until whitespace or a combinator char at bracket AND
         * paren depth 0; `[..]` keeps a quoted value with spaces in the same
         * compound, `(..)` keeps an nth-child argument with spaces/signs. */
        size_t ts = i;
        int br = 0, par = 0;
        while (i < b) {
            size_t esc = csel_escape_len(s, i, b);
            if (esc > 0) { i += esc; continue; }   /* `\(`, `\ `, `\>` are ident bytes */
            char c = s[i];
            if (c == '[') br = 1;
            else if (c == ']') br = 0;
            else if (!br && c == '(') ++par;
            else if (!br && c == ')') { if (par == 0) return 0; --par; }
            else if (!br && par == 0 &&
                     (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
                      c == '>' || c == '+' || c == '~'))
                break;
            ++i;
        }
        if (par != 0) return 0;                        /* unbalanced parenthesis */
        if (n >= CSS_MAX_COMPOUNDS) return 0;          /* too deep: fail closed */
        memset(&sel->parts[n], 0, sizeof sel->parts[n]);
        if (!parse_compound(s, ts, i, &sel->parts[n], sel)) return 0;
        sel->comb[n] = (n == 0) ? COMB_DESCENDANT : comb;
        ++n;
    }
    if (n == 0) return 0;
    sel->nparts = n;

    int spec = 0;
    for (int k = 0; k < n; ++k) {
        int psel = 0;
        for (int p = 0; p < sel->parts[k].npseudo; ++p) {
            int pk = sel->parts[k].pseudos[p].kind;
            if (pk == PSEUDO_WHERE || sel->parts[k].pseudos[p].weightless) {
                /* :where() contributes 0 specificity. */
            } else if (pk == PSEUDO_NOT || pk == PSEUDO_IS || pk == PSEUDO_HAS) {
                /* :not()/:is() contribute the max specificity of their sub-selectors.
                 * Each sub is a compound with tag=1, class=10, id=100, [attr]=10. */
                int max_sub = 0;
                int first = sel->parts[k].pseudos[p].sub_first;
                int cnt   = sel->parts[k].pseudos[p].sub_count;
                int arg = 0;   /* a complex argument adds up its compounds */
                for (int si = 0; si < cnt; ++si) {
                    int idx = first + si;
                    if (idx >= 0 && idx < sel->nsubs && !sel->subs[idx].nested) {
                        if (!sel->subs[idx].is_left) arg = 0;
                        arg += sub_slot_spec(&sel->subs[idx]) + nested_spec(sel, &sel->subs[idx]);
                        if (arg > max_sub) max_sub = arg;
                    }
                }
                psel += max_sub;
            } else {
                psel += 10;
            }
        }
        spec += 100 * (sel->parts[k].has_id ? 1 : 0) +
                10 * (sel->parts[k].ncls + sel->parts[k].nattrs) +
                psel +
                (sel->parts[k].has_tag ? 1 : 0);
    }
    sel->spec = spec;
    return 1;
}

size_t csel_compact_size(int nparts) {
    if (nparts < 1) nparts = 1;
    if (nparts > CSS_MAX_COMPOUNDS) nparts = CSS_MAX_COMPOUNDS;
    return offsetof(css_sel, parts) + (size_t)nparts * sizeof(css_compound);
}

css_sel *csel_compact_dup(const css_sel *sel) {
    if (sel == NULL || sel->nparts < 1 || sel->nparts > CSS_MAX_COMPOUNDS) return NULL;
    size_t n = csel_compact_size(sel->nparts);
    css_sel *d = (css_sel *)malloc(n);
    if (d == NULL) return NULL;
    memcpy(d, sel, n);
    return d;
}

int csel_parse(const char *s, size_t a, size_t b, css_sel *sel) {
    if (sel == NULL) return 0;
    if (!csel_parse_core(s, a, b, sel)) return 0;
    compute_reqs(sel);
    return 1;
}

/* The value of element attribute `name` (case-insensitive name), or NULL if absent.
 * A present attribute with no value reads as "". */
static const char *el_attr_value(const css_element *el, const char *name) {
    if (el->attrs == NULL) return NULL;
    for (size_t i = 0; i < el->nattrs; ++i) {
        if (el->attrs[i].name != NULL && csel_ci_eq(el->attrs[i].name, name))
            return el->attrs[i].value != NULL ? el->attrs[i].value : "";
    }
    return NULL;
}

/* True if `v` ends with `suf` (non-empty), case-folded when ci. */
static int ends_with(const char *v, const char *suf, int ci) {
    size_t vl = strlen(v), fl = strlen(suf);
    if (fl == 0 || fl > vl) return 0;
    return csel_span_eq(v + vl - fl, suf, fl, ci);
}

/* True if `v` is a whitespace-separated list containing the word `w` (non-empty),
 * case-folded when ci (the `~=` operator). */
static int has_word(const char *v, const char *w, int ci) {
    size_t wl = strlen(w);
    if (wl == 0) return 0;
    const char *p = v;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == '\f') ++p;
        const char *st = p;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\n' &&
               *p != '\r' && *p != '\f') ++p;
        if ((size_t)(p - st) == wl && csel_span_eq(st, w, wl, ci)) return 1;
    }
    return 0;
}

/* True if attribute selector `am` matches element `el`. */
static int attr_matches(const css_attr_match *am, const css_element *el) {
    return csel_attr_value_ok(am, el_attr_value(el, am->name));
}

int csel_attr_value_ok(const css_attr_match *am, const char *v) {
    if (v == NULL) return 0;                 /* attribute absent */
    if (am->op == ATTR_PRESENT) return 1;
    size_t vl = strlen(v), nl = strlen(am->value);
    switch (am->op) {
        case ATTR_EQ:     return vl == nl && csel_span_eq(v, am->value, nl, am->ci);
        case ATTR_TILDE:  return has_word(v, am->value, am->ci);
        case ATTR_PIPE:   return (vl == nl && csel_span_eq(v, am->value, nl, am->ci)) ||
                                 (vl > nl && csel_span_eq(v, am->value, nl, am->ci) &&
                                  v[nl] == '-');
        case ATTR_CARET:  return nl > 0 && vl >= nl && csel_span_eq(v, am->value, nl, am->ci);
        case ATTR_DOLLAR: return ends_with(v, am->value, am->ci);
        case ATTR_STAR:   return csel_substr(v, am->value, am->ci);
        default:          return 0;
    }
}

/* True if the 1-based index idx satisfies idx = A*m + B for some integer m >= 0.
 * idx <= 0 means "unknown sibling position" and never matches (fail closed). */
static int nth_matches(int A, int B, int idx) {
    if (idx <= 0) return 0;
    if (A == 0) return idx == B;
    long d = (long)idx - B;
    if (A > 0) return d >= 0 && d % A == 0;
    return d <= 0 && (-d) % (long)(-A) == 0;
}

/* Form controls for :enabled (per HTML: elements that can actually be disabled). */
static int is_form_control(const char *tag) {
    if (tag == NULL) return 0;
    return csel_ci_eq(tag, "input") || csel_ci_eq(tag, "button") ||
           csel_ci_eq(tag, "select") || csel_ci_eq(tag, "textarea") ||
           csel_ci_eq(tag, "option") || csel_ci_eq(tag, "optgroup") ||
           csel_ci_eq(tag, "fieldset");
}

/* True if a css_sub_sel (tag/class/id/[attr]) matches element el. */
static int pseudo_matches(const css_pseudo_match *pm, const css_element *el,
                          const css_sel *sel, const char *target_id,
                          int allow_pseudo_el);

static int sub_sel_matches(const css_sub_sel *sub, const css_element *el) {
    if (sub->has_tag && (el->tag == NULL || !csel_ci_eq(sub->tag, el->tag)))
        return 0;
    if (sub->has_id && (el->id == NULL || !csel_ident_eq(sub->id, el->id, strlen(el->id))))
        return 0;
    char cls[CSS_TOK_MAX];
    for (int k = 0; k < sub->has_cls && csel_sub_class(sub, k, cls); ++k) {
        int found = 0;
        for (size_t j = 0; j < el->nclasses && !found; ++j)
            found = el->classes[j] != NULL && csel_ident_eq(cls, el->classes[j], strlen(el->classes[j]));
        if (!found) return 0;
    }
    for (int i = 0; i < sub->nattrs; ++i)
        if (!attr_matches(&sub->attrs[i], el)) return 0;
    for (int i = 0; i < sub->npseudos; ++i) {
        css_pseudo_match pm;
        memset(&pm, 0, sizeof pm);
        pm.kind = sub->pseudos[i];
        pm.sub_first = -1;
        if (!pseudo_matches(&pm, el, NULL, NULL, 0)) return 0;
    }
    return 1;
}

/* True if the argument whose subject is sel->subs[idx] matches el, its left compounds against
 * the ancestors. Recursion is bounded by CSS_MAX_SUB_SELS. */
static int sub_arg_matches(const css_sel *sel, int idx, const css_element *el) {
    const css_sub_sel *sub = &sel->subs[idx];
    if (!sub_sel_matches(sub, el)) return 0;
    if (sub->fn_kind != 0) {
        int any = 0;
        for (int k = sub->fn_first; k < sub->fn_first + sub->fn_count && !any; ++k)
            any = !sel->subs[k].is_left && sub_arg_matches(sel, k, el);
        if (any != (sub->fn_kind != PSEUDO_NOT)) return 0;
    }
    if (!sub->has_left) return 1;
    if (idx + 1 >= sel->nsubs) return 0;
    for (const css_element *anc = el->parent; anc != NULL; anc = anc->parent) {
        if (sub_arg_matches(sel, idx + 1, anc)) return 1;
        if (sub->left_comb == COMB_CHILD) break;
    }
    return 0;
}

/* True if pseudo-class `pm` matches element `el`. Zero Knowledge semantics:
 * :link covers every a/area[href] (no history, everything is unvisited) and
 * PSEUDO_NEVER (:visited) never matches. The dynamic pseudos read el->state, so
 * a freshly loaded page (state == 0, pointer nowhere) matches none of them --
 * the page paints the way its author wrote it for the resting state.
 * Structural pseudos read nth/nsib, where 0 = unknown = no match (fail closed).
 * For :not/:is/:where, the sel pointer provides the sub-selector array. */
static int pseudo_matches(const css_pseudo_match *pm, const css_element *el,
                          const css_sel *sel, const char *target_id,
                          int allow_pseudo_el) {
    switch (pm->kind) {
        case PSEUDO_LINK:
            return el->tag != NULL &&
                   (csel_ci_eq(el->tag, "a") || csel_ci_eq(el->tag, "area")) &&
                   el_attr_value(el, "href") != NULL;
        case PSEUDO_NEVER:        return 0;
        /* Driven by the engine, never by a constant. See CSEL_STATE_*. */
        case PSEUDO_HOVER:          return (el->state & CSEL_STATE_HOVER) != 0;
        case PSEUDO_ACTIVE:         return (el->state & CSEL_STATE_ACTIVE) != 0;
        case PSEUDO_FOCUS:          return (el->state & CSEL_STATE_FOCUS) != 0;
        case PSEUDO_FOCUS_WITHIN:   return (el->state & CSEL_STATE_FOCUS_WITHIN) != 0;
        case PSEUDO_FOCUS_VISIBLE:  return (el->state & CSEL_STATE_FOCUS_VISIBLE) != 0;
        case PSEUDO_ROOT:         return el->tag != NULL && csel_ci_eq(el->tag, "html");
        case PSEUDO_FIRST_CHILD:  return el->nth == 1;
        case PSEUDO_LAST_CHILD:   return el->nth > 0 && el->nth == el->nsib;
        case PSEUDO_ONLY_CHILD:   return el->nth == 1 && el->nsib == 1;
        case PSEUDO_NTH_CHILD:    return nth_matches(pm->a, pm->b, el->nth);
        case PSEUDO_NTH_LAST_CHILD:
            return el->nth > 0 && el->nsib >= el->nth &&
                   nth_matches(pm->a, pm->b, el->nsib - el->nth + 1);
        case PSEUDO_CHECKED:      return el_attr_value(el, "checked") != NULL;
        case PSEUDO_DISABLED:     return el_attr_value(el, "disabled") != NULL;
        case PSEUDO_ENABLED:
            return is_form_control(el->tag) && el_attr_value(el, "disabled") == NULL;
        case PSEUDO_NOT:
            if (sel == NULL || pm->sub_first < 0) return 0;
            for (int si = 0; si < pm->sub_count; ++si) {
                int idx = pm->sub_first + si;
                if (idx < sel->nsubs && CSEL_SUB_IS_ARG(&sel->subs[idx]) && sub_arg_matches(sel, idx, el))
                    return 0;  /* a sub-selector matches → :not() fails */
            }
            return 1;  /* no sub-selector matched */
        case PSEUDO_IS:
        case PSEUDO_WHERE:
            if (sel == NULL || pm->sub_first < 0) return 0;
            for (int si = 0; si < pm->sub_count; ++si) {
                int idx = pm->sub_first + si;
                if (idx < sel->nsubs && CSEL_SUB_IS_ARG(&sel->subs[idx]) && sub_arg_matches(sel, idx, el))
                    return 1;  /* any sub-selector matches → succeed */
            }
            return 0;  /* none matched */
        /* R2: structural-of-type — reuses nth with type counting */
        case PSEUDO_FIRST_OF_TYPE:  return el->nth_of_type == 1 && el->nsib_of_type >= 1;
        case PSEUDO_LAST_OF_TYPE:   return el->nth_of_type > 0 && el->nsib_of_type > 0 &&
                                           el->nth_of_type == el->nsib_of_type;
        case PSEUDO_ONLY_OF_TYPE:   return el->nth_of_type == 1 && el->nsib_of_type == 1;
        case PSEUDO_NTH_OF_TYPE:    return el->nth_of_type > 0 &&
                                           nth_matches(pm->a, pm->b, el->nth_of_type);
        case PSEUDO_NTH_LAST_OF_TYPE:
            return el->nth_of_type > 0 && el->nsib_of_type >= el->nth_of_type &&
                   nth_matches(pm->a, pm->b, el->nsib_of_type - el->nth_of_type + 1);
        /* R2: element-state pseudos */
        case PSEUDO_EMPTY:          return el->child_count == 0;
        case PSEUDO_SCOPE:          return (el->state & CSEL_STATE_SCOPE) != 0;
        case PSEUDO_DEFINED:        return (el->state & CSEL_STATE_UNDEFINED) == 0;
        case PSEUDO_POPOVER_OPEN:
        case PSEUDO_FULLSCREEN:
        case PSEUDO_MODAL: {
            const char *top = el_attr_value(el, CSEL_TOP_ATTR);
            return top != NULL && strcmp(top, pm->kind == PSEUDO_MODAL ? "m" : pm->kind == PSEUDO_FULLSCREEN ? "f" : "p") == 0;
        }
        case PSEUDO_OPEN:
            return el->tag != NULL && (csel_ci_eq(el->tag, "dialog") || csel_ci_eq(el->tag, "details")) &&
                   el_attr_value(el, "open") != NULL;
        case PSEUDO_TARGET:         return (el->state & CSEL_STATE_TARGET) != 0 ||
                                           (target_id != NULL && el->id != NULL &&
                                            strcmp(el->id, target_id) == 0);
        case PSEUDO_LANG: {
            /* The element's language is its nearest `lang` (HTML 3.2.6.2), "en" matching "en" and
             * "en-US" (Selectors 4 8.3); lang="" says it is unknown and matches nothing. */
            const char *lv = NULL;
            for (const css_element *e = el; e != NULL && lv == NULL; e = e->parent)
                lv = el_attr_value(e, "lang");
            if (lv == NULL) return 0;
            size_t pl = strlen(pm->lang);
            if (strlen(lv) < pl) return 0;
            if (!csel_span_eq(lv, pm->lang, pl, 1)) return 0;
            return (lv[pl] == '\0' || lv[pl] == '-');
        }
        case PSEUDO_HAS:
            return (sel != NULL && pm->sub_first >= 0 && el->dom_node != NULL)
                   ? csel_has_matches(sel, pm, el->dom_node) != pm->negated : 0;
        case PSEUDO_BEFORE:
        case PSEUDO_AFTER:
        case PSEUDO_BACKDROP:
        case PSEUDO_PLACEHOLDER:  return allow_pseudo_el;  /* R8: match only in CSS cascade */
        default:                  return 0;
    }
}

/* True if one compound matches one element (no ancestor context).
 * When pseudo_kind is non-NULL and the compound matches via PSEUDO_BEFORE or
 * PSEUDO_AFTER, *pseudo_kind is set to that pseudo-element kind; otherwise -1. */
static int compound_matches(const css_compound *c, const css_element *el,
                            const css_sel *sel, const char *target_id,
                            int allow_pseudo_el, int *pseudo_kind) {
    if (el == NULL) return 0;
    if (c->has_tag) { if (el->tag == NULL || !csel_ci_eq(c->tag, el->tag)) return 0; }
    if (c->has_id && (el->id == NULL || !csel_ident_eq(c->id, el->id, strlen(el->id))))
        return 0;
    for (int i = 0; i < c->ncls; ++i) {
        int found = 0;
        for (size_t j = 0; j < el->nclasses; ++j) {
            if (el->classes[j] != NULL &&
                csel_ident_eq(c->cls[i], el->classes[j], strlen(el->classes[j]))) {
                found = 1; break;
            }
        }
        if (!found) return 0;
    }
    for (int i = 0; i < c->nattrs; ++i)
        if (!attr_matches(&c->attrs[i], el)) return 0;
    int pk = -1;
    for (int i = 0; i < c->npseudo; ++i) {
        if (!pseudo_matches(&c->pseudos[i], el, sel, target_id, allow_pseudo_el)) return 0;
        if (allow_pseudo_el) {
            int k = c->pseudos[i].kind;
            if (k == PSEUDO_BEFORE || k == PSEUDO_AFTER || k == PSEUDO_PLACEHOLDER || k == PSEUDO_BACKDROP) pk = k;
        }
    }
    if (pseudo_kind != NULL) *pseudo_kind = pk;
    return 1;
}

/* True if parts[0..k] match the ancestor/sibling chains ending at el (el matches
 * parts[k]). Right-to-left: child requires the immediate parent; descendant tries
 * each ancestor; adjacent requires the immediately preceding sibling; general
 * tries each preceding sibling. Bounded by k (<= CSS_MAX_COMPOUNDS) and by the
 * chains the caller built (an element without parent/prev links never matches
 * through that combinator — fail closed). When pseudo_kind is non-NULL and the
 * subject compound (rightmost, index k) matches via PSEUDO_BEFORE or
 * PSEUDO_AFTER, *pseudo_kind is set to that kind. */
static int complex_matches(const css_sel *sel, int k, const css_element *el,
                           const char *target_id, int allow_pseudo_el,
                           int *pseudo_kind) {
    /* The element's own tag/id/class bits are only known for chain elements (anc_bloom_valid). */
    if (el != NULL && el->anc_bloom_valid && (sel->part_req[k] & ~el->own_bloom) != 0ull)
        return 0;
    if (!compound_matches(&sel->parts[k], el, sel, target_id, allow_pseudo_el, pseudo_kind))
        return 0;
    if (k == 0) return 1;
    /* Only the SUBJECT compound reports the pseudo-element, and the call above --
     * this level's own compound_matches -- is the one that just did it when k is the
     * subject index. Every recursive call below walks to an ANCESTOR (k-1), which by
     * definition carries no pseudo-element and would report "none", so it must write
     * to a scratch slot instead of the caller's.
     *
     * This ternary used to name pseudo_kind for `k == nparts - 1`, which is exactly
     * backwards: at the subject level it handed the caller's slot to the ancestor
     * walk, which promptly overwrote PSEUDO_BEFORE with -1. So the marker survived
     * only for single-compound selectors, and every real-world rule -- they all have
     * combinators -- silently lost it, leaking the pseudo's declarations onto the
     * originating element (spec/css.md "pseudo-elementos"). Also matters for the
     * descendant/general loops, where a FAILED attempt must not leave a mark. */
    int dummy = -1;
    int *pk = &dummy;
    switch (sel->comb[k]) {
        case COMB_CHILD:
            return (el->parent != NULL) && complex_matches(sel, k - 1, el->parent, target_id, allow_pseudo_el, pk);
        case COMB_ADJACENT:
            el = css_prev_element(el);
            return el != NULL && complex_matches(sel, k - 1, el, target_id, allow_pseudo_el, pk);
        case COMB_GENERAL:
            for (const css_element *sib = css_prev_element(el); sib != NULL; sib = css_prev_element(sib))
                if (complex_matches(sel, k - 1, sib, target_id, allow_pseudo_el, pk)) return 1;
            return 0;
        default:
            for (const css_element *anc = el->parent; anc != NULL; anc = anc->parent)
                if (complex_matches(sel, k - 1, anc, target_id, allow_pseudo_el, pk)) return 1;
            return 0;
    }
}

/* Pseudo-classes that read nothing but the element itself, its state bits or its attributes. */
static int pseudo_is_local(int kind) {
    switch (kind) {
        case PSEUDO_LINK: case PSEUDO_NEVER: case PSEUDO_HOVER: case PSEUDO_ROOT:
        case PSEUDO_CHECKED: case PSEUDO_DISABLED: case PSEUDO_ENABLED:
        case PSEUDO_TARGET: case PSEUDO_LANG: case PSEUDO_BEFORE: case PSEUDO_AFTER:
        case PSEUDO_ACTIVE: case PSEUDO_FOCUS: case PSEUDO_FOCUS_WITHIN:
        case PSEUDO_FOCUS_VISIBLE: case PSEUDO_PLACEHOLDER: case PSEUDO_BACKDROP: case PSEUDO_SCOPE:
            return 1;
        default:
            return 0;   /* nth-*, first/last/only-*, :empty, :has(), :not/:is/:where handled apart */
    }
}

int csel_needs_structure(const css_sel *sel) {
    if (sel == NULL) return 1;
    for (int i = 0; i < sel->nparts; ++i) {
        if (i >= 1 && (sel->comb[i] == COMB_ADJACENT || sel->comb[i] == COMB_GENERAL)) return 1;
        const css_compound *c = &sel->parts[i];
        for (int k = 0; k < c->npseudo; ++k) {
            const css_pseudo_match *p = &c->pseudos[k];
            if (p->kind == PSEUDO_NOT || p->kind == PSEUDO_IS || p->kind == PSEUDO_WHERE) {
                /* the sub-selectors' own simple pseudo-classes decide */
                for (int j = 0; j < p->sub_count; ++j) {
                    int si = p->sub_first + j;
                    if (si < 0 || si >= sel->nsubs) return 1;
                    for (int q = 0; q < sel->subs[si].npseudos; ++q)
                        if (!pseudo_is_local(sel->subs[si].pseudos[q])) return 1;
                }
                continue;
            }
            if (!pseudo_is_local(p->kind)) return 1;
        }
    }
    return 0;
}

int csel_is_shadow_scoped(const css_sel *sel) {
    static const char mark[] = "data-fz";
    for (int p = 0; p < sel->nparts; ++p)
        for (int a = 0; a < sel->parts[p].nattrs; ++a)
            if (strncmp(sel->parts[p].attrs[a].name, mark, sizeof mark - 1) == 0) return 1;
    return 0;
}

int csel_in_shadow(const css_element *el) {
    for (; el != NULL; el = el->parent)
        if ((el->state & CSEL_STATE_SHADOW_TOP) != 0) return 1;
    return 0;
}

static unsigned pseudo_state(int kind) {
    switch (kind) {
        case PSEUDO_HOVER:         return CSEL_STATE_HOVER;
        case PSEUDO_ACTIVE:        return CSEL_STATE_ACTIVE;
        case PSEUDO_FOCUS:         return CSEL_STATE_FOCUS;
        case PSEUDO_FOCUS_WITHIN:  return CSEL_STATE_FOCUS_WITHIN;
        case PSEUDO_FOCUS_VISIBLE: return CSEL_STATE_FOCUS_VISIBLE;
        default:                   return 0u;
    }
}

/* Whether a pseudo asks for one of bits about an element el could be. An argument that names another
 * element (the left side of `:not(.a:hover .b)`, anything of :has()) is asked of every element. */
static int pseudo_asks(const css_sel *sel, const css_pseudo_match *p, unsigned bits) {
    if ((pseudo_state(p->kind) & bits) != 0u) return 1;
    for (int k = 0; k < p->sub_count; ++k) {
        int si = p->sub_first + k;
        if (si < 0 || si >= sel->nsubs) break;
        for (int q = 0; q < sel->subs[si].npseudos; ++q)
            if ((pseudo_state(sel->subs[si].pseudos[q]) & bits) != 0u) return 1;
    }
    return 0;
}

int csel_state_hit(const css_sel *sel, unsigned bits, const css_element *el) {
    for (int p = 0; p < sel->nparts; ++p) {
        const css_compound *c = &sel->parts[p];
        int asks = 0, wide = 0;
        for (int i = 0; i < c->npseudo; ++i) {
            if (!pseudo_asks(sel, &c->pseudos[i], bits)) continue;
            asks = 1;
            wide |= c->pseudos[i].sub_count > 0;
        }
        if (!asks) continue;
        if (wide) return 1;
        css_compound plain = *c;
        plain.npseudo = 0;
        plain.nattrs = 0;
        int pk = -1;
        if (compound_matches(&plain, el, sel, NULL, 1, &pk)) return 1;
    }
    return 0;
}

int csel_matches(const css_sel *sel, const css_element *el, const char *target_id,
                 int allow_pseudo_el, int *pseudo_kind) {
    int pk = -1;
    int ok = complex_matches(sel, sel->nparts - 1, el, target_id, allow_pseudo_el, &pk);
    if (pseudo_kind != NULL) *pseudo_kind = pk;
    return ok;
}

/* ---- :is()/:where() with complex arguments (spec/css_select.md "Argumentos complejos") ---- */

static int is_sel_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; }

/* End of the compound starting at i: the first whitespace or combinator at bracket and paren
 * depth 0, or b. (size_t)-1 on unbalanced brackets/parentheses. */
static size_t compound_end(const char *s, size_t i, size_t b) {
    int br = 0, par = 0;
    while (i < b) {
        size_t esc = csel_escape_len(s, i, b);
        if (esc > 0) { i += esc; continue; }
        char c = s[i];
        if (c == '[') ++br;
        else if (c == ']') { if (br == 0) return (size_t)-1; --br; }
        else if (!br && c == '(') ++par;
        else if (!br && c == ')') { if (par == 0) return (size_t)-1; --par; }
        else if (!br && par == 0 && (is_sel_ws(c) || c == '>' || c == '+' || c == '~')) break;
        ++i;
    }
    return (br == 0 && par == 0) ? i : (size_t)-1;
}

/* Index of the ')' closing the '(' at s[i-1], or (size_t)-1. */
static size_t close_paren(const char *s, size_t i, size_t b) {
    int par = 0, br = 0;
    while (i < b) {
        size_t esc = csel_escape_len(s, i, b);
        if (esc > 0) { i += esc; continue; }
        char c = s[i];
        if (c == '[') ++br;
        else if (c == ']') { if (br > 0) --br; }
        else if (!br && c == '(') ++par;
        else if (!br && c == ')') { if (par == 0) return i; --par; }
        ++i;
    }
    return (size_t)-1;
}

/* Start of the LAST compound of the trimmed complex selector s[x,y), or x when it has a single
 * compound (no combinator at depth 0). */
static size_t last_compound(const char *s, size_t x, size_t y) {
    size_t q = x, i = x;
    while (i < y) {
        size_t e = compound_end(s, i, y);
        if (e == (size_t)-1) return x;
        if (e >= y) break;
        i = e;
        while (i < y && (is_sel_ws(s[i]) || s[i] == '>' || s[i] == '+' || s[i] == '~')) ++i;
        q = i;
    }
    return q;
}

static void trim_span(const char *s, size_t *x, size_t *y) {
    while (*x < *y && is_sel_ws(s[*x])) ++*x;
    while (*y > *x && is_sel_ws(s[*y - 1])) --*y;
}

/* Length of the type selector that opens the compound t[0,n) (`*` included), 0 = none. */
static size_t type_len(const char *t, size_t n) {
    if (n == 0) return 0;
    if (t[0] == '*') return 1;
    unsigned char c0 = (unsigned char)t[0];
    if (!((c0 >= 'a' && c0 <= 'z') || (c0 >= 'A' && c0 <= 'Z') || c0 == '_' || c0 >= 0x80))
        return 0;
    size_t i = 0;
    while (i < n) {
        size_t esc = csel_escape_len(t, i, n);
        if (esc > 0) { i += esc; continue; }
        if (!csel_ident_ch(t[i])) break;
        ++i;
    }
    return i;
}

typedef struct sel_buf { char *p; size_t n, cap; int bad; } sel_buf;

static void sb_put(sel_buf *w, const char *t, size_t n) {
    if (w->bad) return;
    if (n >= w->cap - w->n) { w->bad = 1; return; }
    memcpy(w->p + w->n, t, n);
    w->n += n;
    w->p[w->n] = '\0';
}

typedef struct is_site {
    size_t cs, ce;      /* the first compound */
    size_t ps, pe;      /* the pseudo-class `:is(...)` inside it, pe past ')' */
    size_t as, ae;      /* its argument list */
    int    where;
    int    split;                    /* more arguments than slots: deal the simple ones out */
} is_site;

static int arg_is_complex(const char *s, size_t x, size_t y) {
    trim_span(s, &x, &y);
    if (x >= y) return 0;
    size_t e = compound_end(s, x, y);
    return e != (size_t)-1 && e < y;
}

/* Finds, in the first compound of the trimmed s[a,b), an :is()/:where() with at least one
 * complex argument. */
static int find_is_site(const char *s, size_t a, size_t b, is_site *st) {
    size_t ce = compound_end(s, a, b);
    if (ce == (size_t)-1 || ce == a) return 0;
    size_t i = a;
    int br = 0;
    while (i < ce) {
        size_t esc = csel_escape_len(s, i, ce);
        if (esc > 0) { i += esc; continue; }
        char c = s[i];
        if (c == '[') { ++br; ++i; continue; }
        if (c == ']') { if (br > 0) --br; ++i; continue; }
        if (br == 0 && c == '(') {                 /* skip any other functional argument */
            size_t cp = close_paren(s, i + 1, ce);
            if (cp == (size_t)-1) return 0;
            i = cp + 1;
            continue;
        }
        if (br == 0 && c == ':' && i + 1 < ce && s[i + 1] != ':') {
            size_t n0 = i + 1, n1 = n0;
            while (n1 < ce && csel_ident_ch(s[n1])) ++n1;
            int is = (n1 - n0 == 2 && csel_span_eq(s + n0, "is", 2, 1));
            int wh = (n1 - n0 == 5 && csel_span_eq(s + n0, "where", 5, 1));
            if ((is || wh) && n1 < ce && s[n1] == '(') {
                size_t cp = close_paren(s, n1 + 1, ce);
                if (cp == (size_t)-1) return 0;
                /* Any complex argument? */
                size_t x = n1 + 1, k = x;
                int complex = 0, par = 0, br2 = 0, nargs = 0;
                while (k <= cp) {
                    size_t e2 = (k < cp) ? csel_escape_len(s, k, cp) : 0;
                    if (e2 > 0) { k += e2; continue; }
                    char d = (k < cp) ? s[k] : ',';
                    if (d == '[') ++br2;
                    else if (d == ']') { if (br2 > 0) --br2; }
                    else if (!br2 && d == '(') ++par;
                    else if (!br2 && d == ')') { if (par > 0) --par; }
                    else if (!br2 && par == 0 && d == ',') {
                        if (arg_is_complex(s, x, k)) complex = 1;
                        ++nargs;
                        x = k + 1;
                    }
                    ++k;
                }
                if (complex || nargs > CSS_MAX_SUB_SELS) {
                    st->split = nargs > CSS_MAX_SUB_SELS;
                    st->cs = a; st->ce = ce; st->ps = i; st->pe = cp + 1;
                    st->as = n1 + 1; st->ae = cp; st->where = wh;
                    return 1;
                }
                i = cp + 1;
                continue;
            }
            i = n1;
            continue;
        }
        ++i;
    }
    return 0;
}

static int text_spec(const char *t, size_t n, int depth);

/* The specificity of the original selector: everything but the pseudo, plus (for :is) its
 * most specific argument. */
static int site_spec(const char *s, size_t b, const is_site *st, int depth) {
    char buf[CSEL_IS_TEXT_MAX];
    sel_buf w = { buf, 0, sizeof buf, 0 };
    buf[0] = '\0';
    size_t pre = st->ps - st->cs, post = st->ce - st->pe;
    if (pre + post == 0) sb_put(&w, "*", 1);
    sb_put(&w, s + st->cs, pre);
    sb_put(&w, s + st->pe, post);
    sb_put(&w, s + st->ce, b - st->ce);
    if (w.bad) return -1;
    int spec = text_spec(buf, w.n, depth);
    if (spec < 0) return -1;
    if (st->where) return spec;
    int best = 0;
    size_t x = st->as, k = st->as;
    int par = 0, br = 0;
    while (k <= st->ae) {
        size_t e2 = (k < st->ae) ? csel_escape_len(s, k, st->ae) : 0;
        if (e2 > 0) { k += e2; continue; }
        char d = (k < st->ae) ? s[k] : ',';
        if (d == '[') ++br;
        else if (d == ']') { if (br > 0) --br; }
        else if (!br && d == '(') ++par;
        else if (!br && d == ')') { if (par > 0) --par; }
        else if (!br && par == 0 && d == ',') {
            size_t x0 = x, y0 = k;
            trim_span(s, &x0, &y0);
            int as = (y0 > x0) ? text_spec(s + x0, y0 - x0, depth) : -1;
            if (as > best) best = as;
            x = k + 1;
        }
        ++k;
    }
    return spec + best;
}

static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
                           int depth, size_t *nout);

/* Specificity of a selector text as csel_parse sees it, or through its own :is() rewrite;
 * -1 when it is not a supported selector. */
static int text_spec(const char *t, size_t n, int depth) {
    css_sel *tmp = (css_sel *)malloc(sizeof *tmp);
    if (tmp == NULL) return -1;
    int spec = -1;
    if (csel_parse(t, 0, n, tmp)) {
        spec = tmp->spec;
    } else if (depth < 3) {
        csel_is_alt *alts = (csel_is_alt *)malloc(CSEL_IS_MAX_ALT * sizeof *alts);
        if (alts != NULL) {
            size_t na = 0;
            if (expand_is_depth(t, 0, n, alts, CSEL_IS_MAX_ALT, depth + 1, &na))
                spec = (na > 0) ? alts[0].spec : 0;
            free(alts);
        }
    }
    free(tmp);
    return spec;
}

/* One alternative for the complex argument s[x,y): prefix chain + merged subject + rest. */
static int complex_alt(const char *s, size_t b, const is_site *st, size_t x, size_t y,
                       sel_buf *w) {
    size_t q = last_compound(s, x, y);
    if (q == x) return 0;
    const char *Q = s + q;
    size_t qn = y - q;
    size_t qt = type_len(Q, qn);
    /* The compound around the pseudo, with its own type selector split off. */
    const char *X = s + st->cs;
    size_t xb = st->ps - st->cs;                      /* bytes before the pseudo */
    size_t xt = type_len(X, xb);
    int qtag = (qt > 0 && !(qt == 1 && Q[0] == '*'));
    int xtag = (xt > 0 && !(xt == 1 && X[0] == '*'));
    if (qtag && xtag && (qt != xt || !csel_span_eq(X, Q, qt, 1))) return -1;  /* never matches */
    sb_put(w, s + x, q - x);                          /* P c */
    size_t mark = w->n;
    if (xtag) sb_put(w, X, xt);
    else if (qtag) sb_put(w, Q, qt);
    sb_put(w, X + xt, xb - xt);
    sb_put(w, Q + qt, qn - qt);
    sb_put(w, s + st->pe, st->ce - st->pe);
    if (w->n == mark) sb_put(w, "*", 1);
    sb_put(w, s + st->ce, b - st->ce);
    return w->bad ? 0 : 1;
}

static size_t push_alt(const char *t, size_t n, int spec, csel_is_alt *out, size_t cap,
                       size_t got, int depth, int *bad) {
    if (depth < 3) {
        csel_is_alt *sub = (csel_is_alt *)malloc(CSEL_IS_MAX_ALT * sizeof *sub);
        if (sub == NULL) { *bad = 1; return got; }
        size_t ns = 0;
        if (expand_is_depth(t, 0, n, sub, CSEL_IS_MAX_ALT, depth + 1, &ns)) {
            for (size_t k = 0; k < ns; ++k) {
                if (got >= cap) { *bad = 1; break; }
                memcpy(out[got].text, sub[k].text, strlen(sub[k].text) + 1);
                out[got].spec = spec;
                ++got;
            }
            free(sub);
            return got;
        }
        free(sub);
    }
    if (got >= cap || n >= CSEL_IS_TEXT_MAX) { *bad = 1; return got; }
    memcpy(out[got].text, t, n);
    out[got].text[n] = '\0';
    out[got].spec = spec;
    return got + 1;
}

static int expand_is_depth(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
                           int depth, size_t *nout) {
    *nout = 0;
    if (s == NULL || out == NULL || cap == 0 || depth > 3) return 0;
    trim_span(s, &a, &b);
    is_site st;
    if (a >= b || !find_is_site(s, a, b, &st)) return 0;
    int spec = site_spec(s, b, &st, depth);
    if (spec < 0) return 0;

    char buf[CSEL_IS_TEXT_MAX];
    size_t got = 0;
    int bad = 0;
    /* The simple arguments stay together in the original pseudo. */
    sel_buf ws = { buf, 0, sizeof buf, 0 };
    buf[0] = '\0';
    sb_put(&ws, s + a, st.as - a);
    int nsimple = 0;
    size_t x = st.as, k = st.as;
    int par = 0, br = 0;
    while (k <= st.ae) {
        size_t e2 = (k < st.ae) ? csel_escape_len(s, k, st.ae) : 0;
        if (e2 > 0) { k += e2; continue; }
        char d = (k < st.ae) ? s[k] : ',';
        if (d == '[') ++br;
        else if (d == ']') { if (br > 0) --br; }
        else if (!br && d == '(') ++par;
        else if (!br && d == ')') { if (par > 0) --par; }
        else if (!br && par == 0 && d == ',') {
            size_t x0 = x, y0 = k;
            trim_span(s, &x0, &y0);
            if (y0 > x0 && !arg_is_complex(s, x0, y0)) {
                enum { GROUP = CSS_MAX_SUB_SELS - 2 };      /* leaves slots to the rest of the selector */
                if (st.split && nsimple == GROUP) {
                    sb_put(&ws, s + st.ae, b - st.ae);
                    if (ws.bad) return 0;
                    got = push_alt(buf, ws.n, spec, out, cap, got, depth, &bad);
                    ws = (sel_buf){ buf, 0, sizeof buf, 0 };
                    sb_put(&ws, s + a, st.as - a);
                    nsimple = 0;
                }
                if (nsimple++ > 0) sb_put(&ws, ",", 1);
                sb_put(&ws, s + x0, y0 - x0);
            }
            x = k + 1;
        }
        ++k;
    }
    sb_put(&ws, s + st.ae, b - st.ae);
    if (ws.bad) return 0;
    if (nsimple > 0) got = push_alt(buf, ws.n, spec, out, cap, got, depth, &bad);

    x = st.as; k = st.as; par = 0; br = 0;
    while (k <= st.ae && !bad) {
        size_t e2 = (k < st.ae) ? csel_escape_len(s, k, st.ae) : 0;
        if (e2 > 0) { k += e2; continue; }
        char d = (k < st.ae) ? s[k] : ',';
        if (d == '[') ++br;
        else if (d == ']') { if (br > 0) --br; }
        else if (!br && d == '(') ++par;
        else if (!br && d == ')') { if (par > 0) --par; }
        else if (!br && par == 0 && d == ',') {
            size_t x0 = x, y0 = k;
            trim_span(s, &x0, &y0);
            if (y0 > x0 && arg_is_complex(s, x0, y0)) {
                sel_buf wc = { buf, 0, sizeof buf, 0 };
                buf[0] = '\0';
                int r = complex_alt(s, b, &st, x0, y0, &wc);
                if (r == 0) return 0;                 /* did not fit: parse as written */
                if (r > 0) got = push_alt(buf, wc.n, spec, out, cap, got, depth, &bad);
            }
            x = k + 1;
        }
        ++k;
    }
    if (bad) return 0;
    *nout = got;
    return 1;
}

int csel_expand_is(const char *s, size_t a, size_t b, csel_is_alt *out, size_t cap,
                   size_t *nout) {
    size_t dummy = 0;
    return expand_is_depth(s, a, b, out, cap, 0, (nout != NULL) ? nout : &dummy);
}
