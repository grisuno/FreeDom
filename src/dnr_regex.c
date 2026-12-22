/*
 * dnr_regex -- see include/dnr_regex.h and spec/dnr_regex.md.
 *
 * Pattern -> tree (recursive descent, depth bounded) -> Pike VM program (counted repetitions
 * expanded, size bounded). drx_search simulates the NFA one text byte at a time; each position
 * visits each instruction at most once, so a hostile URL costs O(program * URL).
 */
#include "dnr_regex.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { N_EMPTY, N_BYTE, N_CLASS, N_CAT, N_ALT, N_REP, N_ASSERT, N_GROUP };
enum { A_BOL, A_EOL, A_WB, A_NWB };
enum { I_BYTE, I_CLASS, I_SPLIT, I_JMP, I_ASSERT, I_MATCH, I_SAVE };

#define REP_INF 0xffffu
#define DRX_LITS 4

typedef struct node {
    uint8_t  type, c, greedy;
    uint16_t min, max;
    int      a, b;                 /* children (CAT, ALT: both; REP: a) or class index */
} node;

typedef struct instr { uint8_t op, arg; int x, y; } instr;

typedef struct cls { uint8_t bits[32]; } cls;

struct drx {
    node  *nodes;
    size_t nn, ncap;
    cls   *classes;
    size_t nc, ccap;
    instr *prog;
    size_t np;
    int    root, fold;
    int    groups, save;           /* capturing groups; emit I_SAVE for the first 9 */
    int    anchored;               /* the program starts with ^: only position 0 can begin a match */
    char   lit[DRX_LITS][32];      /* byte runs every match contains (folded like the text) */
    size_t litn[DRX_LITS];
};

typedef struct parser {
    drx        *r;
    const char *p;
    size_t      n, i;
    int         err;               /* DRX_ERR_* */
} parser;

static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }
static int is_word(int c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static int new_node(parser *ps, uint8_t type) {
    drx *r = ps->r;
    if (r->nn == r->ncap) { ps->err = DRX_ERR_MEMORY; return -1; }
    node *x = &r->nodes[r->nn];
    memset(x, 0, sizeof *x);
    x->type = type;
    x->a = x->b = -1;
    return (int)r->nn++;
}

static int new_class(parser *ps) {
    drx *r = ps->r;
    if (r->nc == r->ccap) { ps->err = DRX_ERR_MEMORY; return -1; }
    memset(&r->classes[r->nc], 0, sizeof(cls));
    return (int)r->nc++;
}

static void set_bit(cls *c, int b) { c->bits[b >> 3] |= (uint8_t)(1u << (b & 7)); }
static int has_bit(const cls *c, int b) { return (c->bits[b >> 3] >> (b & 7)) & 1; }

/* \d \w \s and their negations into c; 0 when e is not one of them. */
static int perl_class(cls *c, char e) {
    cls t;
    memset(&t, 0, sizeof t);
    char k = (char)lower((unsigned char)e);
    if (k == 'd') for (int b = '0'; b <= '9'; ++b) set_bit(&t, b);
    else if (k == 'w') { for (int b = 0; b < 256; ++b) if (is_word(b)) set_bit(&t, b); }
    else if (k == 's') { set_bit(&t, '\t'); set_bit(&t, '\n'); set_bit(&t, '\f'); set_bit(&t, '\r'); set_bit(&t, ' '); }
    else return 0;
    int neg = e != k;
    for (int i = 0; i < 32; ++i) c->bits[i] |= neg ? (uint8_t)~t.bits[i] : t.bits[i];
    return 1;
}

static int hexv(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    c = (char)lower((unsigned char)c);
    return (c >= 'a' && c <= 'f') ? c - 'a' + 10 : -1;
}

/* A single-byte escape after '\' (n r t f v xHH, escaped punctuation): the byte, or -1. */
static int byte_escape(parser *ps) {
    if (ps->i >= ps->n) return -1;
    char e = ps->p[ps->i++];
    switch (e) {
    case 'n': return '\n';
    case 'r': return '\r';
    case 't': return '\t';
    case 'f': return '\f';
    case 'v': return '\v';
    case 'x': {
        if (ps->i + 2 > ps->n) return -1;
        int h = hexv(ps->p[ps->i]), l = hexv(ps->p[ps->i + 1]);
        if (h < 0 || l < 0) return -1;
        ps->i += 2;
        return h * 16 + l;
    }
    default:
        if ((unsigned char)e >= 0x21 && (unsigned char)e < 0x7f && !is_word((unsigned char)e)) return (unsigned char)e;
        return -1;
    }
}

/* Folds a set for case-insensitive matching: the text is lowered, so a letter in either case
 * must be present lowered. */
static void fold_class(cls *c) {
    for (int b = 'A'; b <= 'Z'; ++b) if (has_bit(c, b)) set_bit(c, b + 32);
    for (int b = 'a'; b <= 'z'; ++b) if (has_bit(c, b)) set_bit(c, b - 32);
}

static int parse_class(parser *ps) {
    int ci = new_class(ps);
    if (ci < 0) return -1;
    cls *c = &ps->r->classes[ci];
    int neg = 0, first = 1;
    if (ps->i < ps->n && ps->p[ps->i] == '^') { neg = 1; ++ps->i; }
    for (;;) {
        if (ps->i >= ps->n) { ps->err = DRX_ERR_SYNTAX; return -1; }
        char ch = ps->p[ps->i];
        if (ch == ']' && !first) { ++ps->i; break; }
        first = 0;
        if (ch == '[' && ps->i + 1 < ps->n && ps->p[ps->i + 1] == ':') { ps->err = DRX_ERR_SYNTAX; return -1; }
        int lo;
        ++ps->i;
        if (ch == '\\') {
            if (ps->i < ps->n && perl_class(c, ps->p[ps->i])) { ++ps->i; continue; }
            lo = byte_escape(ps);
            if (lo < 0) { ps->err = DRX_ERR_SYNTAX; return -1; }
        } else {
            lo = (unsigned char)ch;
        }
        int hi = lo;
        if (ps->i + 1 < ps->n && ps->p[ps->i] == '-' && ps->p[ps->i + 1] != ']') {
            ++ps->i;
            char h = ps->p[ps->i++];
            if (h == '\\') { hi = byte_escape(ps); if (hi < 0) { ps->err = DRX_ERR_SYNTAX; return -1; } }
            else hi = (unsigned char)h;
            if (hi < lo) { ps->err = DRX_ERR_SYNTAX; return -1; }
        }
        for (int b = lo; b <= hi; ++b) set_bit(c, b);
    }
    if (ps->r->fold) fold_class(c);
    if (neg) for (int i = 0; i < 32; ++i) c->bits[i] = (uint8_t)~c->bits[i];
    int x = new_node(ps, N_CLASS);
    if (x >= 0) ps->r->nodes[x].a = ci;
    return x;
}

static int leaf_class(parser *ps, char e) {
    int ci = new_class(ps);
    if (ci < 0) return -1;
    if (e == '.') { for (int b = 0; b < 256; ++b) if (b != '\n') set_bit(&ps->r->classes[ci], b); }
    else (void)perl_class(&ps->r->classes[ci], e);
    int x = new_node(ps, N_CLASS);
    if (x >= 0) ps->r->nodes[x].a = ci;
    return x;
}

static int leaf_byte(parser *ps, int b) {
    int x = new_node(ps, N_BYTE);
    if (x >= 0) ps->r->nodes[x].c = (uint8_t)(ps->r->fold ? lower(b) : b);
    return x;
}

static int leaf_assert(parser *ps, int k) {
    int x = new_node(ps, N_ASSERT);
    if (x >= 0) ps->r->nodes[x].c = (uint8_t)k;
    return x;
}

static int pair(parser *ps, uint8_t type, int a, int b) {
    int x = new_node(ps, type);
    if (x >= 0) { ps->r->nodes[x].a = a; ps->r->nodes[x].b = b; }
    return x;
}

static int parse_alt(parser *ps, unsigned depth);

static int parse_atom(parser *ps, unsigned depth) {
    char ch = ps->p[ps->i++];
    switch (ch) {
    case '(': {
        if (depth >= DRX_MAX_DEPTH) { ps->err = DRX_ERR_SYNTAX; return -1; }
        int gi = 0;
        if (ps->i < ps->n && ps->p[ps->i] == '?') {
            size_t j = ps->i + 1;
            if (j < ps->n && ps->p[j] == ':') { ps->i = j + 1; gi = -1; }
            else {
                if (j < ps->n && ps->p[j] == 'P') ++j;
                if (j >= ps->n || ps->p[j] != '<') { ps->err = DRX_ERR_SYNTAX; return -1; }
                size_t k = ++j;
                while (k < ps->n && is_word((unsigned char)ps->p[k])) ++k;
                if (k == j || k >= ps->n || ps->p[k] != '>') { ps->err = DRX_ERR_SYNTAX; return -1; }
                ps->i = k + 1;
            }
        }
        if (gi == 0) gi = ++ps->r->groups;         /* numbered by its '(' */
        int in = parse_alt(ps, depth + 1);
        if (in < 0) return -1;
        if (ps->i >= ps->n || ps->p[ps->i] != ')') { ps->err = DRX_ERR_SYNTAX; return -1; }
        ++ps->i;
        if (gi < 1 || gi > 9 || !ps->r->save) return in;
        int gn = new_node(ps, N_GROUP);
        if (gn < 0) return -1;
        ps->r->nodes[gn].a = in;
        ps->r->nodes[gn].c = (uint8_t)gi;
        return gn;
    }
    case '[': return parse_class(ps);
    case '.': return leaf_class(ps, '.');
    case '^': return leaf_assert(ps, A_BOL);
    case '$': return leaf_assert(ps, A_EOL);
    case '*': case '+': case '?': ps->err = DRX_ERR_SYNTAX; return -1;
    case '\\': {
        if (ps->i >= ps->n) { ps->err = DRX_ERR_SYNTAX; return -1; }
        char e = ps->p[ps->i];
        if (strchr("dDwWsS", e) != NULL) { ++ps->i; return leaf_class(ps, e); }
        if (e == 'b' || e == 'B') { ++ps->i; return leaf_assert(ps, e == 'b' ? A_WB : A_NWB); }
        if (e == 'A' || e == 'z') { ++ps->i; return leaf_assert(ps, e == 'A' ? A_BOL : A_EOL); }
        int b = byte_escape(ps);
        if (b < 0) { ps->err = DRX_ERR_SYNTAX; return -1; }
        return leaf_byte(ps, b);
    }
    default:
        return leaf_byte(ps, (unsigned char)ch);
    }
}

/* {n}, {n,}, {n,m} at ps->i: 1 and the bounds, 0 when it is not a repetition (a literal '{'),
 * -1 on a bad count. */
static int parse_count(parser *ps, unsigned *mn, unsigned *mx) {
    size_t j = ps->i + 1;
    unsigned a = 0, b;
    size_t d = 0;
    while (j < ps->n && ps->p[j] >= '0' && ps->p[j] <= '9') { if (a <= 100000u) a = a * 10u + (unsigned)(ps->p[j] - '0'); ++j; ++d; }
    if (d == 0 || j >= ps->n) return 0;
    if (ps->p[j] == '}') b = a;
    else if (ps->p[j] == ',') {
        ++j;
        size_t e = 0;
        b = 0;
        while (j < ps->n && ps->p[j] >= '0' && ps->p[j] <= '9') { if (b <= 100000u) b = b * 10u + (unsigned)(ps->p[j] - '0'); ++j; ++e; }
        if (j >= ps->n || ps->p[j] != '}') return 0;
        if (e == 0) b = REP_INF;
    } else return 0;
    if (a > DRX_MAX_REPEAT || (b != REP_INF && (b > DRX_MAX_REPEAT || b < a))) return -1;
    ps->i = j + 1;
    *mn = a;
    *mx = b;
    return 1;
}

static int parse_rep(parser *ps, unsigned depth) {
    int a = parse_atom(ps, depth);
    if (a < 0) return -1;
    int repeated = 0;
    while (ps->i < ps->n) {
        char ch = ps->p[ps->i];
        unsigned mn, mx;
        if (ch == '*') { mn = 0; mx = REP_INF; ++ps->i; }
        else if (ch == '+') { mn = 1; mx = REP_INF; ++ps->i; }
        else if (ch == '?') { mn = 0; mx = 1; ++ps->i; }
        else if (ch == '{') {
            int c = parse_count(ps, &mn, &mx);
            if (c < 0) { ps->err = DRX_ERR_SYNTAX; return -1; }
            if (c == 0) break;
        } else break;
        if (repeated) { ps->err = DRX_ERR_SYNTAX; return -1; }   /* a** and a*+ */
        repeated = 1;
        int greedy = 1;
        if (ps->i < ps->n && ps->p[ps->i] == '?') { greedy = 0; ++ps->i; }
        int x = new_node(ps, N_REP);
        if (x < 0) return -1;
        node *r = &ps->r->nodes[x];
        r->a = a;
        r->min = (uint16_t)mn;
        r->max = (uint16_t)mx;
        r->greedy = (uint8_t)greedy;
        a = x;
    }
    return a;
}

static int parse_cat(parser *ps, unsigned depth) {
    int t = -1;
    while (ps->i < ps->n && ps->p[ps->i] != '|' && ps->p[ps->i] != ')') {
        int a = parse_rep(ps, depth);
        if (a < 0) return -1;
        t = t < 0 ? a : pair(ps, N_CAT, t, a);
        if (t < 0) return -1;
    }
    return t < 0 ? new_node(ps, N_EMPTY) : t;
}

static int parse_alt(parser *ps, unsigned depth) {
    int t = parse_cat(ps, depth);
    while (t >= 0 && ps->i < ps->n && ps->p[ps->i] == '|') {
        ++ps->i;
        int b = parse_cat(ps, depth);
        if (b < 0) return -1;
        t = pair(ps, N_ALT, t, b);
    }
    return t;
}

/* --- prefilter: the longest run of literal bytes in the top-level concatenation --- */

static void top_items(const drx *r, int ni, int *out, size_t *n, size_t cap) {
    const node *x = &r->nodes[ni];
    if (x->type == N_CAT) { top_items(r, x->a, out, n, cap); top_items(r, x->b, out, n, cap); return; }
    if (x->type == N_GROUP) { top_items(r, x->a, out, n, cap); return; }
    if (*n < cap) out[(*n)++] = ni;
}

static void find_literal(drx *r) {
    int items[DRX_MAX_PATTERN * 2 + 4];
    size_t n = 0;
    top_items(r, r->root, items, &n, sizeof items / sizeof items[0]);
    for (size_t i = 0; i < n;) {   /* keep the DRX_LITS longest runs of >= 2 bytes */
        if (r->nodes[items[i]].type != N_BYTE) { ++i; continue; }
        size_t j = i;
        while (j < n && r->nodes[items[j]].type == N_BYTE) ++j;
        size_t len = j - i, slot = DRX_LITS;
        if (len > sizeof r->lit[0]) len = sizeof r->lit[0];
        for (size_t s = 0; s < DRX_LITS; ++s)
            if (r->litn[s] < len && (slot == DRX_LITS || r->litn[s] < r->litn[slot])) slot = s;
        if (len >= 2 && slot < DRX_LITS) {
            for (size_t k = 0; k < len; ++k) r->lit[slot][k] = (char)r->nodes[items[i + k]].c;
            r->litn[slot] = len;
        }
        i = j;
    }
}

/* --- code generation --- */

static int emit(drx *r, uint8_t op, uint8_t arg, int x, int y) {
    if (r->np >= DRX_MAX_PROG) return -1;
    r->prog[r->np] = (instr){ op, arg, x, y };
    return (int)r->np++;
}

static int gen(drx *r, int ni) {
    const node *x = &r->nodes[ni];
    switch (x->type) {
    case N_EMPTY: return 0;
    case N_BYTE: return emit(r, I_BYTE, x->c, 0, 0) < 0 ? -1 : 0;
    case N_CLASS: return emit(r, I_CLASS, 0, x->a, 0) < 0 ? -1 : 0;
    case N_ASSERT: return emit(r, I_ASSERT, x->c, 0, 0) < 0 ? -1 : 0;
    case N_CAT: return (gen(r, x->a) < 0 || gen(r, x->b) < 0) ? -1 : 0;
    case N_GROUP:
        if (emit(r, I_SAVE, (uint8_t)(2 * x->c), 0, 0) < 0 || gen(r, x->a) < 0) return -1;
        return emit(r, I_SAVE, (uint8_t)(2 * x->c + 1), 0, 0) < 0 ? -1 : 0;
    case N_ALT: {
        int s = emit(r, I_SPLIT, 0, 0, 0);
        if (s < 0) return -1;
        r->prog[s].x = (int)r->np;
        if (gen(r, x->a) < 0) return -1;
        int j = emit(r, I_JMP, 0, 0, 0);
        if (j < 0) return -1;
        r->prog[s].y = (int)r->np;
        if (gen(r, x->b) < 0) return -1;
        r->prog[j].x = (int)r->np;
        return 0;
    }
    case N_REP: {
        for (unsigned k = 0; k < x->min; ++k) if (gen(r, x->a) < 0) return -1;
        if (x->max == REP_INF) {
            int s = emit(r, I_SPLIT, 0, 0, 0);
            if (s < 0 || gen(r, x->a) < 0 || emit(r, I_JMP, 0, s, 0) < 0) return -1;
            int body = s + 1, out = (int)r->np;
            r->prog[s].x = x->greedy ? body : out;
            r->prog[s].y = x->greedy ? out : body;
            return 0;
        }
        int splits[DRX_MAX_REPEAT];
        unsigned ns = 0;
        for (unsigned k = x->min; k < x->max; ++k) {
            int s = emit(r, I_SPLIT, 0, 0, 0);
            if (s < 0) return -1;
            splits[ns++] = s;
            if (gen(r, x->a) < 0) return -1;
        }
        int out = (int)r->np;
        for (unsigned k = 0; k < ns; ++k) {
            int body = splits[k] + 1;
            r->prog[splits[k]].x = x->greedy ? body : out;
            r->prog[splits[k]].y = x->greedy ? out : body;
        }
        return 0;
    }
    default: return -1;
    }
}

void drx_free(drx *r) {
    if (r == NULL) return;
    free(r->nodes);
    free(r->classes);
    free(r->prog);
    free(r);
}

static drx_status compile(const char *pat, size_t len, int case_sensitive, int save, drx **out) {
    if (out != NULL) *out = NULL;
    if (pat == NULL || out == NULL || len > DRX_MAX_PATTERN) return DRX_ERR_SYNTAX;
    drx *r = (drx *)calloc(1, sizeof *r);
    if (r == NULL) return DRX_ERR_MEMORY;
    r->fold = !case_sensitive;
    r->save = save;
    if (len >= 4 && memcmp(pat, "(?i)", 4) == 0) { r->fold = 1; pat += 4; len -= 4; }
    r->ncap = 2 * len + 4;
    r->ccap = len + 1;
    r->nodes = (node *)calloc(r->ncap, sizeof *r->nodes);
    r->classes = (cls *)calloc(r->ccap, sizeof *r->classes);
    r->prog = (instr *)calloc(DRX_MAX_PROG, sizeof *r->prog);
    if (r->nodes == NULL || r->classes == NULL || r->prog == NULL) { drx_free(r); return DRX_ERR_MEMORY; }
    parser ps = { r, pat, len, 0, DRX_OK };
    r->root = parse_alt(&ps, 0);
    if (r->root >= 0 && ps.i != len) ps.err = DRX_ERR_SYNTAX;   /* an unmatched ')' */
    if (r->root < 0 || ps.err != DRX_OK) {
        drx_free(r);
        return ps.err != DRX_OK ? (drx_status)ps.err : DRX_ERR_SYNTAX;
    }
    if (gen(r, r->root) < 0 || emit(r, I_MATCH, 0, 0, 0) < 0) { drx_free(r); return DRX_ERR_MEMORY; }
    find_literal(r);
    r->anchored = r->prog[0].op == I_ASSERT && r->prog[0].arg == A_BOL;
    *out = r;
    return DRX_OK;
}

drx_status drx_compile(const char *pat, size_t len, int case_sensitive, drx **out) {
    return compile(pat, len, case_sensitive, 0, out);
}

drx_status drx_compile_groups(const char *pat, size_t len, int case_sensitive, drx **out) {
    return compile(pat, len, case_sensitive, 1, out);
}

int drx_groups(const drx *r) { return r == NULL ? 0 : r->groups > 9 ? 9 : r->groups; }

/* --- matching --- */

static int assert_holds(int k, const unsigned char *t, size_t len, size_t pos) {
    switch (k) {
    case A_BOL: return pos == 0;
    case A_EOL: return pos == len;
    default: {
        int w = (pos > 0 && is_word(t[pos - 1])) != (pos < len && is_word(t[pos]));
        return k == A_WB ? w : !w;
    }
    }
}

typedef struct vm {
    const drx           *r;
    const unsigned char *t;
    size_t               len;
    uint32_t            *mark;
    int                 *stack;
} vm;

/* Follows the epsilon closure of pc at text position pos (visit generation g) into list l.
 * 1 when MATCH is reached. */
static int add(vm *v, int *l, size_t *ln, int pc, size_t pos, uint32_t g) {
    size_t sp = 0;
    v->stack[sp++] = pc;
    while (sp > 0) {
        int p = v->stack[--sp];
        if (v->mark[p] == g) continue;
        v->mark[p] = g;
        const instr *in = &v->r->prog[p];
        switch (in->op) {
        case I_MATCH: return 1;
        case I_JMP: v->stack[sp++] = in->x; break;
        case I_SAVE: v->stack[sp++] = p + 1; break;
        case I_SPLIT: v->stack[sp++] = in->y; v->stack[sp++] = in->x; break;
        case I_ASSERT: if (assert_holds(in->arg, v->t, v->len, pos)) v->stack[sp++] = p + 1; break;
        default: l[(*ln)++] = p; break;
        }
    }
    return 0;
}

/* Does text contain every required run (text folded as the pattern was)? */
static int has_run(const drx *r, const char *lit, size_t ln, const unsigned char *t, size_t len) {
    for (size_t i = 0; i + ln <= len; ++i) {
        size_t k = 0;
        while (k < ln && (r->fold ? lower(t[i + k]) : t[i + k]) == (unsigned char)lit[k]) ++k;
        if (k == ln) return 1;
    }
    return 0;
}

static int has_literal(const drx *r, const unsigned char *t, size_t len) {
    for (size_t s = 0; s < DRX_LITS; ++s)
        if (r->litn[s] > 0 && !has_run(r, r->lit[s], r->litn[s], t, len)) return 0;
    return 1;
}

#define DRX_STACK_PROG 512u   /* programs up to this size search with scratch on the stack */

int drx_search(const drx *r, const char *text, size_t len) {
    if (r == NULL || text == NULL || len >= UINT32_MAX - 4u) return 0;
    if (!has_literal(r, (const unsigned char *)text, len)) return 0;
    size_t np = r->np;
    uint32_t smark[DRX_STACK_PROG];
    int scur[DRX_STACK_PROG], snxt[DRX_STACK_PROG], sstack[2 * DRX_STACK_PROG + 2];
    int heap = np > DRX_STACK_PROG;
    uint32_t *mark = heap ? (uint32_t *)calloc(np, sizeof *mark) : smark;
    int *cur = heap ? (int *)calloc(np, sizeof *cur) : scur, *nxt = heap ? (int *)calloc(np, sizeof *nxt) : snxt;
    int *stack = heap ? (int *)calloc(2 * np + 2, sizeof *stack) : sstack;
    int found = 0;
    if (mark == NULL || cur == NULL || nxt == NULL || stack == NULL) goto out;
    if (!heap) memset(smark, 0, np * sizeof *smark);
    vm v = { r, (const unsigned char *)text, len, mark, stack };
    size_t nc = 0;
    for (size_t i = 0;; ++i) {
        uint32_t g = (uint32_t)i + 1u;
        if ((i == 0 || !r->anchored) && add(&v, cur, &nc, 0, i, g)) { found = 1; break; }
        if (i == len || (nc == 0 && r->anchored)) break;   /* past position 0 nothing new can start */
        int c = r->fold ? lower(v.t[i]) : v.t[i];
        size_t nn = 0;
        for (size_t k = 0; k < nc; ++k) {
            const instr *in = &r->prog[cur[k]];
            int ok = in->op == I_BYTE ? in->arg == c : has_bit(&r->classes[in->x], c);
            if (ok && add(&v, nxt, &nn, cur[k] + 1, i + 1, g + 1u)) { found = 1; goto out; }
        }
        int *tmp = cur; cur = nxt; nxt = tmp;
        nc = nn;
    }
out:
    if (heap) {
        free(mark);
        free(cur);
        free(nxt);
        free(stack);
    }
    return found;
}

/* --- groups: a depth-first walk that never visits an (instruction, position) pair twice --- */

#define DRX_MAX_VISITS ((size_t)1 << 27)   /* bits */
#define DRX_MAX_JOBS   ((size_t)1 << 20)

typedef struct job { int pc; size_t pos; } job;   /* pc < 0: put pos back into cap[-pc - 1] */

typedef struct walk { job *j; size_t n, cap; } walk;

static int push(walk *w, int pc, size_t pos) {
    if (w->n == w->cap) {
        size_t nc = w->cap ? w->cap * 2 : 64;
        if (nc > DRX_MAX_JOBS) return -1;
        job *g = (job *)realloc(w->j, nc * sizeof *g);
        if (g == NULL) return -1;
        w->j = g;
        w->cap = nc;
    }
    w->j[w->n++] = (job){ pc, pos };
    return 0;
}

static int walk_from(const drx *r, const unsigned char *t, size_t len, size_t start, unsigned char *seen,
                     walk *w, size_t *cap) {
    w->n = 0;
    if (push(w, 0, start) != 0) return -1;
    while (w->n > 0) {
        job j = w->j[--w->n];
        if (j.pc < 0) { cap[-j.pc - 1] = j.pos; continue; }
        int pc = j.pc;
        size_t pos = j.pos;
        for (;;) {
            size_t bit = (size_t)pc * (len + 1) + pos;
            if (seen[bit >> 3] & (1u << (bit & 7))) break;
            seen[bit >> 3] |= (unsigned char)(1u << (bit & 7));
            const instr *in = &r->prog[pc];
            if (in->op == I_MATCH) { cap[0] = start; cap[1] = pos; return 1; }
            if (in->op == I_JMP) { pc = in->x; continue; }
            if (in->op == I_SPLIT) { if (push(w, in->y, pos) != 0) return -1; pc = in->x; continue; }
            if (in->op == I_ASSERT) { if (!assert_holds(in->arg, t, len, pos)) break; ++pc; continue; }
            if (in->op == I_SAVE) {
                if (push(w, -(int)in->arg - 1, cap[in->arg]) != 0) return -1;
                cap[in->arg] = pos;
                ++pc;
                continue;
            }
            if (pos >= len) break;
            int c = r->fold ? lower(t[pos]) : t[pos];
            if (in->op == I_BYTE ? in->arg != c : !has_bit(&r->classes[in->x], c)) break;
            ++pc;
            ++pos;
        }
    }
    return 0;
}

int drx_match(const drx *r, const char *text, size_t len, size_t cap[DRX_CAPS]) {
    if (r == NULL || text == NULL || cap == NULL) return 0;
    for (size_t i = 0; i < DRX_CAPS; ++i) cap[i] = DRX_NONE;
    if (!has_literal(r, (const unsigned char *)text, len)) return 0;
    if (len >= DRX_MAX_VISITS / r->np) return -1;
    unsigned char *seen = (unsigned char *)calloc((r->np * (len + 1) + 7) / 8, 1);
    walk w = { NULL, 0, 0 };
    int m = seen == NULL ? -1 : 0;
    /* What failed from an earlier start fails from a later one too, so `seen` is never cleared. */
    for (size_t i = 0; m == 0 && i <= len && (i == 0 || !r->anchored); ++i)
        m = walk_from(r, (const unsigned char *)text, len, i, seen, &w, cap);
    free(w.j);
    free(seen);
    return m;
}

/* --- reference: backtracking over the tree --- */

typedef struct kont { int node, count; size_t start; const struct kont *next; } kont;
typedef struct bt { const drx *r; const unsigned char *t; size_t len; long budget; } bt;

static int bt_cont(bt *b, size_t pos, const kont *k);

static int bt_node(bt *b, int ni, size_t pos, const kont *k) {
    if (--b->budget < 0) return -1;
    const node *x = &b->r->nodes[ni];
    switch (x->type) {
    case N_EMPTY: return bt_cont(b, pos, k);
    case N_BYTE:
    case N_CLASS: {
        if (pos >= b->len) return 0;
        int c = b->r->fold ? lower(b->t[pos]) : b->t[pos];
        int ok = x->type == N_BYTE ? x->c == c : has_bit(&b->r->classes[x->a], c);
        return ok ? bt_cont(b, pos + 1, k) : 0;
    }
    case N_ASSERT: return assert_holds(x->c, b->t, b->len, pos) ? bt_cont(b, pos, k) : 0;
    case N_CAT: { kont nk = { ni, 1, pos, k }; return bt_node(b, x->a, pos, &nk); }
    case N_ALT: {
        int r = bt_node(b, x->a, pos, k);
        return r != 0 ? r : bt_node(b, x->b, pos, k);
    }
    case N_GROUP: return bt_node(b, x->a, pos, k);
    case N_REP: { kont nk = { ni, 0, pos, k }; return bt_cont(b, pos, &nk) ; }
    default: return -1;
    }
}

/* A REP continuation with count iterations done (the last began at start). */
static int bt_rep(bt *b, const node *x, int ni, int count, size_t pos, const kont *next) {
    if ((unsigned)count < x->max) {
        kont nk = { ni, count + 1, pos, next };
        int r = bt_node(b, x->a, pos, &nk);
        if (r != 0) return r;
    }
    return (unsigned)count >= x->min ? bt_cont(b, pos, next) : 0;
}

static int bt_cont(bt *b, size_t pos, const kont *k) {
    if (k == NULL) return 1;
    if (--b->budget < 0) return -1;
    const node *x = &b->r->nodes[k->node];
    if (x->type == N_CAT) return bt_node(b, x->b, pos, k->next);
    /* N_REP: the iteration that ended here began at k->start (count 0: none yet) */
    if (k->count > 0 && pos == k->start && (unsigned)k->count > x->min) return 0;
    return bt_rep(b, x, k->node, k->count, pos, k->next);
}

int drx_search_slow(const drx *r, const char *text, size_t len, size_t *at) {
    if (r == NULL || text == NULL) return 0;
    bt b = { r, (const unsigned char *)text, len, 20000 };
    for (size_t i = 0; i <= len; ++i) {
        int m = bt_node(&b, r->root, i, NULL);
        if (m != 0) { if (at != NULL) *at = i; return m; }
    }
    return 0;
}
