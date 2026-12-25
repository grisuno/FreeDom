#define _GNU_SOURCE

#include "js_debug.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "dbg_core.h"
#include "js_native_internal.h"
#include "quickjs.h"

#define MAX_FRAMES  64
#define MAX_VARS    200
#define AROUND      5          /* source lines shown on each side of the stop */
#define LINE_SHOWN  200
#define EXPR_NAME   "<watch>"

typedef struct source {
    char          *name, *text;
    int            line;
    size_t         len, lines;
    unsigned char *code;        /* lines bytes: 1 where a statement begins */
} source;

struct js_debug {
    js_context   *js;
    JSContext    *ctx;
    dbg_stepper   st;
    JSAtom        ids[DBG_MAX_BREAKS];     /* the atoms st.breaks points at */
    size_t        nids;
    jdbg_pause_fn pause;
    void         *pause_ctx;
    int           stopped;                 /* what runs now is ours */
    unsigned long paused_ms;
    source        src[JDBG_MAX_SOURCES];
    size_t        nsrc, bytes;
    JSValue       show;                    /* value -> text */
};

/* --- text --- */

typedef struct text { char *p; size_t n, cap; } text;

static void put(text *t, const char *s, size_t n) {
    if (n > DBG_STATE_MAX - t->n) n = DBG_STATE_MAX - t->n;
    if (t->n + n + 1 > t->cap) {
        size_t cap = t->cap != 0 ? t->cap : 4096;
        while (cap < t->n + n + 1) cap *= 2;
        char *p = (char *)realloc(t->p, cap);
        if (p == NULL) return;
        t->p = p;
        t->cap = cap;
    }
    if (n > 0) memcpy(t->p + t->n, s, n);
    t->n += n;
    t->p[t->n] = '\0';
}
static void puts_(text *t, const char *s) { put(t, s, strlen(s)); }

/* One line of the panel: no control bytes, cut to max. */
static void put_line(text *t, const char *s, size_t n, size_t max) {
    size_t shown = n < max ? n : max;
    while (shown < n && shown > 0 && ((unsigned char)s[shown] & 0xC0u) == 0x80u) --shown;
    size_t from = 0;
    for (size_t i = 0; i <= shown; ++i)
        if (i == shown || (unsigned char)s[i] < 0x20 || s[i] == 0x7F) {
            put(t, s + from, i - from);
            if (i < shown) put(t, " ", 1);
            from = i + 1;
        }
    if (shown < n) puts_(t, "...");
}

/* --- values --- */

/* Reads own data properties only: a getter of the page does not run because the user looks. */
static const char SHOW[] =
    "(function(){ var D=Object.getOwnPropertyDescriptor, N=Object.getOwnPropertyNames, J=JSON.stringify, S=String, A=Array.isArray, P=Object.getPrototypeOf;\n"
    "  function data(o,k){ var d=D(o,k); return d&&'value' in d?d.value:undefined; }\n"
    "  function kind(o){ for(var p=P(o),i=0;p&&i<8;p=P(p),i++){ var c=data(p,'constructor'); if(typeof c==='function') return S(data(c,'name')||'Object'); } return 'Object'; }\n"
    "  function show(v,deep){\n"
    "    if(typeof v==='string') return J(v.length>300?v.slice(0,297)+'...':v);\n"
    "    if(typeof v==='bigint') return S(v)+'n';\n"
    "    if(typeof v==='function') return 'function '+S(data(v,'name')||'(anonymous)')+'()';\n"
    "    if(typeof v!=='object'||v===null) return S(v);\n"
    "    var k=kind(v), n=N(v), out=[], i, d;\n"
    "    if(A(v)){ if(deep) return k+'('+v.length+')'; for(i=0;i<v.length&&i<20;i++) out.push(show(data(v,i),1)); return '['+out.join(', ')+(v.length>20?', ... '+v.length:'')+']'; }\n"
    "    if(typeof data(v,'message')==='string') return k+': '+data(v,'message');\n"
    "    if(deep) return k+' {'+(n.length?'...':'')+'}';\n"
    "    for(i=0;i<n.length&&i<12;i++){ d=D(v,n[i]); if(n[i].charAt(0)==='_'&&!(d&&d.enumerable)) continue; out.push(n[i]+': '+(d&&'value' in d?show(d.value,1):'(getter)')); }\n"
    "    return k+' {'+out.join(', ')+(n.length>12?', ...':'')+'}'; }\n"
    "  return function(v){ try{ return show(v,0); }catch(e){ return '(unreadable)'; } }; })()";

static void put_value(js_debug *d, text *t, JSValueConst v) {
    JSValue s = JS_Call(d->ctx, d->show, JS_UNDEFINED, 1, &v);
    size_t n = 0;
    const char *c = JS_IsException(s) ? NULL : JS_ToCStringLen(d->ctx, &n, s);
    if (c != NULL) put_line(t, c, n, 1000);
    else { puts_(t, "(unreadable)"); JS_FreeValue(d->ctx, JS_GetException(d->ctx)); }
    if (c != NULL) JS_FreeCString(d->ctx, c);
    JS_FreeValue(d->ctx, s);
}

typedef struct var { char *name; JSValue v; int outer; } var;
typedef struct vars { var at[MAX_VARS]; size_t n; } vars;

static int is_name(const char *s) {
    static const char *const NOT[] = { "this", "arguments", "eval", "new", "super", "home_object" };
    if (!((*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z') || *s == '_' || *s == '$' || (unsigned char)*s >= 0x80)) return 0;
    for (size_t i = 0; i < sizeof NOT / sizeof *NOT; ++i) if (strcmp(s, NOT[i]) == 0) return 0;
    for (; *s != '\0'; ++s)
        if ((unsigned char)*s < 0x80 && *s != '_' && *s != '$' && !(*s >= '0' && *s <= '9')
            && !(*s >= 'a' && *s <= 'z') && !(*s >= 'A' && *s <= 'Z')) return 0;
    return 1;
}

/* A name twice in one frame is two scopes: the one that holds something is the live one. */
static void take_var(void *opaque, JSContext *ctx, JSAtom name, JSValueConst v, bool outer) {
    vars *V = (vars *)opaque;
    const char *s = JS_AtomToCString(ctx, name);
    if (s == NULL) { JS_FreeValue(ctx, JS_GetException(ctx)); return; }
    if (is_name(s)) {
        size_t i = 0;
        while (i < V->n && strcmp(V->at[i].name, s) != 0) ++i;
        if (i < V->n) {
            if (!outer && !JS_IsUndefined(v)) {
                JS_FreeValue(ctx, V->at[i].v);
                V->at[i].v = JS_DupValue(ctx, v);
            }
        } else if (V->n < MAX_VARS && (V->at[V->n].name = strdup(s)) != NULL) {
            V->at[V->n].v = JS_DupValue(ctx, v);
            V->at[V->n++].outer = outer;
        }
    }
    JS_FreeCString(ctx, s);
}

static void vars_free(JSContext *ctx, vars *V) {
    for (size_t i = 0; i < V->n; ++i) { free(V->at[i].name); JS_FreeValue(ctx, V->at[i].v); }
    V->n = 0;
}

/* expr over the variables of the stopped function, each a parameter: they can be read, not assigned. */
static void put_watch(js_debug *d, text *t, const vars *V, const char *expr, size_t n) {
    JSValueConst args[MAX_VARS];
    text code = { 0 };
    puts_(&code, "(function(");
    for (size_t i = 0; i < V->n; ++i) {
        if (i > 0) puts_(&code, ",");
        puts_(&code, V->at[i].name);
        args[i] = V->at[i].v;
    }
    puts_(&code, "){return (");
    put(&code, expr, n);
    puts_(&code, "\n)})");
    puts_(t, "== ");
    put_line(t, expr, n, LINE_SHOWN);
    puts_(t, " ==\n  ");
    JSValue f = code.p != NULL ? JS_Eval(d->ctx, code.p, code.n, EXPR_NAME, JS_EVAL_TYPE_GLOBAL) : JS_UNDEFINED;
    JSValue r = JS_IsFunction(d->ctx, f) ? JS_Call(d->ctx, f, JS_UNDEFINED, (int)V->n, args) : JS_EXCEPTION;
    if (JS_IsException(r)) {
        r = JS_GetException(d->ctx);
        puts_(t, "threw ");
    }
    put_value(d, t, r);
    puts_(t, "\n");
    JS_FreeValue(d->ctx, r);
    JS_FreeValue(d->ctx, f);
    free(code.p);
}

/* --- source --- */

/* The line `line` of what source s holds; NULL past it. */
static const char *line_at(const source *s, int line, size_t *n) {
    const char *p = s->text, *end = p + s->len;
    for (int l = s->line; l < line; ++l) {
        p = p < end ? memchr(p, '\n', (size_t)(end - p)) : NULL;
        if (p == NULL) return NULL;
        ++p;
    }
    const char *nl = p < end ? memchr(p, '\n', (size_t)(end - p)) : NULL;
    *n = (size_t)((nl != NULL ? nl : end) - p);
    return p;
}

static void put_source(js_debug *d, text *t, const char *file, int line) {
    const source *best = NULL;
    size_t n = 0;
    for (size_t i = 0; i < d->nsrc; ++i)
        if (d->src[i].text != NULL && d->src[i].line <= line && strcmp(d->src[i].name, file) == 0
            && (best == NULL || d->src[i].line >= best->line) && line_at(&d->src[i], line, &n) != NULL) best = &d->src[i];
    if (best == NULL) return;
    puts_(t, "== source ");
    put_line(t, file, strlen(file), DBG_FILE_MAX);
    puts_(t, " ==\n");
    for (int l = line - AROUND < best->line ? best->line : line - AROUND; l <= line + AROUND; ++l) {
        const char *p = line_at(best, l, &n);
        if (p == NULL) break;
        char head[24];
        (void)snprintf(head, sizeof head, "%c%6d%c ", l == line ? '>' : ' ', l,
                       best->code[l - best->line] ? '|' : ' ');
        puts_(t, head);
        put_line(t, p, n, LINE_SHOWN);
        puts_(t, "\n");
    }
}

static void keep_source(void *opaque, const char *name, int line, const char *src, size_t len) {
    js_debug *d = (js_debug *)opaque;
    if (d->stopped || d->nsrc >= JDBG_MAX_SOURCES || name[0] == '<' || len == (size_t)-1) return;
    source *s = &d->src[d->nsrc];
    s->name = strdup(name);
    if (s->name == NULL) return;
    s->line = line;
    s->len = len;
    s->text = len <= JDBG_MAX_BYTES - d->bytes ? (char *)malloc(len + 1) : NULL;
    if (s->text != NULL) {
        memcpy(s->text, src, len);
        s->text[len] = '\0';
        d->bytes += len;
        s->lines = 1;
        for (size_t i = 0; i < len; ++i) s->lines += src[i] == '\n';
        s->code = (unsigned char *)calloc(s->lines, 1);
        if (s->code == NULL) { free(s->text); s->text = NULL; }
    }
    ++d->nsrc;
}

/* A script is kept right before it compiles. */
static void on_line(void *opaque, const char *file, int line) {
    js_debug *d = (js_debug *)opaque;
    source *s = d->nsrc > 0 ? &d->src[d->nsrc - 1] : NULL;
    if (!d->stopped && s != NULL && s->code != NULL && line >= s->line && (size_t)(line - s->line) < s->lines
        && strcmp(file, s->name) == 0)
        s->code[line - s->line] = 1;
}

/* --- the stop --- */

static void put_atom(js_debug *d, text *t, JSAtom a, const char *none, size_t max) {
    const char *s = a != JS_ATOM_NULL ? JS_AtomToCString(d->ctx, a) : NULL;
    if (s != NULL && s[0] != '\0') put_line(t, s, strlen(s), max); else puts_(t, none);
    if (s != NULL) JS_FreeCString(d->ctx, s);
}

static void write_state(js_debug *d, text *t, dbg_why why, const dbg_place *at, const char *file, const vars *V,
                        const char *expr, size_t expr_n) {
    char num[32];
    (void)snprintf(num, sizeof num, "%d\t", at->line);
    puts_(t, num);
    put_line(t, file, strlen(file), DBG_FILE_MAX);
    puts_(t, why == DBG_BREAKPOINT ? "\n== paused on a breakpoint ==\n" : why == DBG_STEP ? "\n== paused after a step ==\n"
                                                                 : "\n== paused on a debugger statement ==\n");
    puts_(t, "  F8 resume   F10 step over   F11 step in   Shift+F11 step out   Enter evaluates below\n");
    if (expr != NULL) put_watch(d, t, V, expr, expr_n);
    put_source(d, t, file, at->line);
    puts_(t, "== variables ==\n");
    for (int outer = 0; outer < 2; ++outer)
        for (size_t i = 0; i < V->n; ++i) {
            if (V->at[i].outer != outer) continue;
            puts_(t, outer ? "  (outer) " : "  ");
            puts_(t, V->at[i].name);
            puts_(t, " = ");
            put_value(d, t, V->at[i].v);
            puts_(t, "\n");
        }
    puts_(t, "== call stack ==\n");
    JSDebugFrame f;
    for (int i = 0; i < MAX_FRAMES && JS_GetDebugFrame(d->ctx, i, &f) == 0; ++i) {
        puts_(t, "  ");
        put_atom(d, t, f.name, "(top level)", LINE_SHOWN);
        puts_(t, "  ");
        put_atom(d, t, f.file, "?", LINE_SHOWN);
        (void)snprintf(num, sizeof num, ":%d\n", i == 0 ? at->line : f.line);
        puts_(t, num);
    }
}

static unsigned long ms_since(const struct timespec *a) {
    struct timespec b;
    clock_gettime(CLOCK_MONOTONIC, &b);
    return (unsigned long)((b.tv_sec - a->tv_sec) * 1000L + (b.tv_nsec - a->tv_nsec) / 1000000L);
}

static void stop_here(js_debug *d, dbg_why why, const dbg_place *at, JSAtom file_atom) {
    d->stopped = 1;
    vars V;
    V.n = 0;
    JS_DebugVars(d->ctx, 0, take_var, &V);
    const char *file = JS_AtomToCString(d->ctx, file_atom);
    char *cmd = NULL;
    int go = DBG_CMD_RUN;
    for (;;) {
        text t = { 0 };
        int watch = cmd != NULL && cmd[0] == DBG_CMD_EVAL;
        write_state(d, &t, why, at, file != NULL ? file : "?", &V, watch ? cmd + 1 : NULL, watch ? strlen(cmd + 1) : 0);
        free(cmd);
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        cmd = t.p != NULL ? d->pause(d->pause_ctx, t.p, t.n) : NULL;
        unsigned long ms = ms_since(&t0);
        d->paused_ms += ms;
        js_extend_deadline(d->js, ms);
        free(t.p);
        if (cmd == NULL) break;
        if (cmd[0] == DBG_CMD_BREAKS) (void)jdbg_set_breaks(d, cmd + 1, strlen(cmd + 1));
        else if (cmd[0] != DBG_CMD_EVAL) { go = cmd[0]; break; }
    }
    free(cmd);
    if (file != NULL) JS_FreeCString(d->ctx, file);
    vars_free(d->ctx, &V);
    dbg_place from = *at;
    from.depth = JS_DebugDepth(d->ctx);
    dbg_go(&d->st, go, &from);
    d->stopped = 0;
}

static int on_statement(JSContext *ctx, void *opaque, JSAtom file, int line, bool debugger_statement) {
    js_debug *d = (js_debug *)opaque;
    if (d->stopped || ctx != d->ctx) return 0;      /* another realm: an extension, a worker */
    dbg_place at = { file, line, 0, js_task_count(d->js) };
    if (dbg_needs_depth(&d->st)) at.depth = JS_DebugDepth(ctx);
    dbg_why why = dbg_stmt(&d->st, &at, debugger_statement);
    if (why == DBG_NO) return 0;
    stop_here(d, why, &at, file);
    return 0;
}

/* --- API --- */

js_debug *jdbg_new(js_context *js, jdbg_pause_fn pause, void *ctx) {
    JSContext *jc = js != NULL ? (JSContext *)js_context_raw(js) : NULL;
    js_debug *d = jc != NULL && pause != NULL ? (js_debug *)calloc(1, sizeof *d) : NULL;
    if (d == NULL) return NULL;
    d->js = js;
    d->ctx = jc;
    d->pause = pause;
    d->pause_ctx = ctx;
    d->show = jn_host_eval(jc, SHOW, sizeof SHOW - 1, "<debug>");
    if (JS_IsException(d->show)) {
        JS_FreeValue(jc, JS_GetException(jc));
        free(d);
        return NULL;
    }
    JS_SetDebugHandler(JS_GetRuntime(jc), on_statement, on_line, d);
    js_set_source_hook(js, keep_source, d);
    return d;
}

static void drop_ids(js_debug *d) {
    for (size_t i = 0; i < d->nids; ++i) JS_FreeAtom(d->ctx, d->ids[i]);
    d->nids = 0;
}

void jdbg_free(js_debug *d) {
    if (d == NULL) return;
    JS_SetDebugHandler(JS_GetRuntime(d->ctx), NULL, NULL, NULL);
    js_set_source_hook(d->js, NULL, NULL);
    drop_ids(d);
    JS_FreeValue(d->ctx, d->show);
    dbg_breaks_free(&d->st.breaks);
    for (size_t i = 0; i < d->nsrc; ++i) { free(d->src[i].name); free(d->src[i].text); free(d->src[i].code); }
    free(d);
}

int jdbg_set_breaks(js_debug *d, const char *text_, size_t n) {
    if (d == NULL || dbg_breaks_read(&d->st.breaks, text_, n) != 0) return -1;
    drop_ids(d);
    for (size_t i = 0; i < d->st.breaks.n; ++i) {
        JSAtom a = JS_NewAtom(d->ctx, d->st.breaks.at[i].file);
        if (a == JS_ATOM_NULL) { JS_FreeValue(d->ctx, JS_GetException(d->ctx)); break; }
        d->ids[d->nids++] = a;
        d->st.breaks.at[i].id = a;
    }
    return 0;
}

unsigned long jdbg_paused_ms(const js_debug *d) { return d != NULL ? d->paused_ms : 0; }

static JSValue m_sources(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv, int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    uint32_t lo = 0, hi = 0;
    if (JS_ToUint32(ctx, &lo, data[0]) != 0 || JS_ToUint32(ctx, &hi, data[1]) != 0) return JS_EXCEPTION;
    const js_debug *d = (const js_debug *)(uintptr_t)(((uint64_t)hi << 32) | lo);
    if (argc > 0 && !JS_IsUndefined(argv[0])) {
        uint32_t i = 0;
        if (JS_ToUint32(ctx, &i, argv[0]) != 0) return JS_EXCEPTION;
        const source *s = i < d->nsrc && d->src[i].text != NULL ? &d->src[i] : NULL;
        if (s == NULL) return JS_NULL;
        if (argc < 2 || !JS_ToBool(ctx, argv[1])) return JS_NewStringLen(ctx, s->text, s->len);
        JSValue at = JS_NewObject(ctx);
        for (size_t l = 0; l < s->lines && !JS_IsException(at); ++l)
            if (s->code[l]) (void)JS_SetPropertyUint32(ctx, at, (uint32_t)((size_t)s->line + l), JS_TRUE);
        return at;
    }
    JSValue a = JS_NewArray(ctx);
    for (uint32_t i = 0; i < d->nsrc && !JS_IsException(a); ++i) {
        JSValue o = JS_NewObject(ctx);
        JS_SetPropertyStr(ctx, o, "name", JS_NewString(ctx, d->src[i].name));
        JS_SetPropertyStr(ctx, o, "line", JS_NewInt32(ctx, d->src[i].line));
        JS_SetPropertyStr(ctx, o, "chars", JS_NewInt64(ctx, (int64_t)d->src[i].len));
        JS_SetPropertyUint32(ctx, a, i, o);
    }
    return a;
}

int jdbg_expose(js_debug *d) {
    if (d == NULL) return -1;
    uint64_t u = (uint64_t)(uintptr_t)d;
    JSValue data[2] = { JS_NewUint32(d->ctx, (uint32_t)u), JS_NewUint32(d->ctx, (uint32_t)(u >> 32)) };
    JSValue f = JS_NewCFunctionData(d->ctx, m_sources, 1, 0, 2, data);
    JSValue g = JS_GetGlobalObject(d->ctx);
    int rc = JS_DefinePropertyValueStr(d->ctx, g, "__fbSources", f, JS_PROP_CONFIGURABLE | JS_PROP_WRITABLE);
    JS_FreeValue(d->ctx, g);
    JS_FreeValue(d->ctx, data[0]);
    JS_FreeValue(d->ctx, data[1]);
    return rc < 0 ? -1 : 0;
}
