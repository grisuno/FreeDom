/*
 * js_wasm -- the WebAssembly JS API over WAMR's wasm-c-api, inside the confined worker
 * (spec/js_wasm.md). C does the unsafe parts (bytes, linear memory, calls, traps); a host-only JS
 * shim (no source, jn_host_eval) shapes the public API from these natives and is the only thing that
 * keeps a reference to them.
 *
 * Lifetimes: a jw_mod lives while its JS Module object or any instance of it lives; a jw_inst lives
 * while its JS Instance object or any ArrayBuffer aliasing its memory lives (refcounts). The JS
 * functions an instance imports are owned by its JS object and reported to the GC (gc_mark), so an
 * import that closes over its own instance is still collectable.
 */
#include "js_wasm.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "freedom_config.h"
#include "js_native_internal.h"
#include "quickjs.h"
#include "wamr_glue.h"
#include "wasm_c_api.h"

/* WAMR's engine is a process singleton by design; one worker process serves one tab. */
static wasm_engine_t *g_engine;
static wasm_store_t  *g_store;
static JSClassID      g_mod_class, g_inst_class;

typedef struct jw_mod {
    int            refs;
    wasm_module_t *m;
} jw_mod;

typedef struct jw_inst jw_inst;

typedef struct jw_host {          /* one imported JS function */
    JSContext *ctx;
    JSValue    fn;
    jw_inst   *owner;
    wasm_valkind_t res[8];
    size_t     nres;
} jw_host;

struct jw_inst {
    int               refs;
    JSContext        *ctx;
    jw_mod           *mod;
    wasm_instance_t  *inst;
    wasm_extern_vec_t exports;
    wasm_extern_t   **owned;     /* the host funcs/globals we created for the imports */
    size_t            nowned;
    jw_host          *hosts;
    size_t            nhost;
    uint8_t          *mem_base;  /* the memory the current buffer aliases */
    size_t            mem_len;
    JSValue           mem_buf;   /* JS_UNDEFINED when none was handed out since the last move */
    JSValue           pending;   /* a JS exception thrown by an import, rethrown by the call */
    int               has_pending;
};

/* --- errors: thrown as Error with a WebAssembly name; the shim re-wraps them --- */

static JSValue jw_throw(JSContext *ctx, const char *name, const char *msg) {
    JSValue e = JS_NewError(ctx);
    JS_SetPropertyStr(ctx, e, "name", JS_NewString(ctx, name));
    JS_SetPropertyStr(ctx, e, "message", JS_NewString(ctx, msg != NULL ? msg : ""));
    return JS_Throw(ctx, e);
}

static int jw_ready(void) {
    if (g_store != NULL) return 1;
    g_engine = wg_engine_new(FC_WASM_HEAP_BYTES);
    if (g_engine == NULL) return 0;
    wg_quiet();   /* after init: the runtime resets the level when it starts */
    g_store = wasm_store_new(g_engine);
    return g_store != NULL;
}

/* --- refcounts --- */

static void mod_unref(jw_mod *m) {
    if (m == NULL || --m->refs > 0) return;
    if (m->m != NULL) wasm_module_delete(m->m);
    free(m);
}

static void inst_unref(JSRuntime *rt, jw_inst *in) {
    if (in == NULL || --in->refs > 0) return;
    if (in->inst != NULL) {
        wasm_extern_vec_delete(&in->exports);
        wasm_instance_delete(in->inst);
    }
    for (size_t i = 0; i < in->nowned; ++i) wasm_extern_delete(in->owned[i]);
    free(in->owned);
    for (size_t i = 0; i < in->nhost; ++i) JS_FreeValueRT(rt, in->hosts[i].fn);
    free(in->hosts);
    if (in->has_pending) JS_FreeValueRT(rt, in->pending);
    mod_unref(in->mod);
    free(in);
}

/* QuickJS calls this once on detach (with the data pointer) and AGAIN from the finalizer of a
 * detached buffer (with NULL): only the first call releases the instance. Buffers are therefore never
 * created over a NULL pointer (see n_mem_buffer). Found by ASan: the double release freed the
 * instance while mem_sync was still using it. */
static void buf_free(JSRuntime *rt, void *opaque, void *ptr) {
    if (ptr == NULL) return;   /* the finalizer of an already-detached buffer */
    inst_unref(rt, (jw_inst *)opaque);   /* the linear memory itself belongs to WAMR */
}

static uint8_t g_empty_mem[1];   /* the "address" of a 0-byte memory: never NULL, never read */

/* The memory may have moved or grown: an ArrayBuffer over the old range is detached BEFORE any JS
 * runs again (spec/js_wasm.md 3). */
static void mem_sync(jw_inst *in) {
    uint8_t *base = NULL;
    size_t len = 0;
    if (wg_memory(in->inst, &base, &len) != 0) { base = NULL; len = 0; }
    if (base == in->mem_base && len == in->mem_len) return;
    if (!JS_IsUndefined(in->mem_buf)) {
        JS_DetachArrayBuffer(in->ctx, in->mem_buf);
        JS_FreeValue(in->ctx, in->mem_buf);
        in->mem_buf = JS_UNDEFINED;
    }
    in->mem_base = base;
    in->mem_len = len;
}

/* --- classes --- */

static void mod_finalizer(JSRuntime *rt, JSValue v) {
    (void)rt;
    mod_unref((jw_mod *)JS_GetOpaque(v, g_mod_class));
}

static void inst_finalizer(JSRuntime *rt, JSValue v) {
    jw_inst *in = (jw_inst *)JS_GetOpaque(v, g_inst_class);
    if (in == NULL) return;
    for (size_t i = 0; i < in->nhost; ++i) { JS_FreeValueRT(rt, in->hosts[i].fn); in->hosts[i].fn = JS_UNDEFINED; }
    if (!JS_IsUndefined(in->mem_buf)) { JS_FreeValueRT(rt, in->mem_buf); in->mem_buf = JS_UNDEFINED; }
    if (in->has_pending) { JS_FreeValueRT(rt, in->pending); in->has_pending = 0; }
    inst_unref(rt, in);
}

static void inst_mark(JSRuntime *rt, JSValueConst v, JS_MarkFunc *mark) {
    jw_inst *in = (jw_inst *)JS_GetOpaque(v, g_inst_class);
    if (in == NULL) return;
    for (size_t i = 0; i < in->nhost; ++i) JS_MarkValue(rt, in->hosts[i].fn, mark);
    JS_MarkValue(rt, in->mem_buf, mark);
    if (in->has_pending) JS_MarkValue(rt, in->pending, mark);
}

static const JSClassDef MOD_CLASS = { "WebAssemblyModuleHandle", mod_finalizer, NULL, NULL, NULL };
static const JSClassDef INST_CLASS = { "WebAssemblyInstanceHandle", inst_finalizer, inst_mark, NULL, NULL };

/* --- values --- */

static int bytes_of(JSContext *ctx, JSValueConst v, const uint8_t **p, size_t *n) {
    size_t len = 0;
    uint8_t *b = NULL;
    if (JS_IsArrayBuffer(v)) {
        b = JS_GetArrayBuffer(ctx, &len, v);
    } else {
        size_t off = 0, bl = 0, bpe = 0;
        JSValue ab = JS_GetTypedArrayBuffer(ctx, v, &off, &bl, &bpe);
        if (JS_IsException(ab)) return -1;
        size_t al = 0;
        uint8_t *ap = JS_GetArrayBuffer(ctx, &al, ab);
        JS_FreeValue(ctx, ab);
        if (ap == NULL || off > al || bl > al - off) { jw_throw(ctx, "TypeError", "detached or out-of-range view"); return -1; }
        b = ap + off;
        len = bl;
    }
    if (b == NULL && len != 0) { jw_throw(ctx, "TypeError", "expected an ArrayBuffer or a view"); return -1; }
    if (len > FC_WASM_MAX_MODULE_BYTES) { jw_throw(ctx, "CompileError", "module too large"); return -1; }
    *p = b;
    *n = len;
    return 0;
}

static int to_wasm(JSContext *ctx, JSValueConst v, wasm_valkind_t k, wasm_val_t *out) {
    memset(out, 0, sizeof *out);
    out->kind = k;
    switch (k) {
    case WASM_I32: { int32_t x; if (JS_ToInt32(ctx, &x, v)) return -1; out->of.i32 = x; return 0; }
    case WASM_I64: { int64_t x; if (JS_ToBigInt64(ctx, &x, v)) return -1; out->of.i64 = x; return 0; }
    case WASM_F32: { double x; if (JS_ToFloat64(ctx, &x, v)) return -1; out->of.f32 = (float)x; return 0; }
    case WASM_F64: { double x; if (JS_ToFloat64(ctx, &x, v)) return -1; out->of.f64 = x; return 0; }
    default: out->of.ref = NULL; return 0;   /* externref/funcref: null (spec/js_wasm.md 2) */
    }
}

static JSValue to_js(JSContext *ctx, const wasm_val_t *v) {
    switch (v->kind) {
    case WASM_I32: return JS_NewInt32(ctx, v->of.i32);
    case WASM_I64: return JS_NewBigInt64(ctx, v->of.i64);
    case WASM_F32: return JS_NewFloat64(ctx, (double)v->of.f32);
    case WASM_F64: return JS_NewFloat64(ctx, v->of.f64);
    default:       return JS_NULL;
    }
}

/* WAMR's names count their terminating NUL in `size`; a wasm name never contains one. */
static JSValue name_js(JSContext *ctx, const wasm_name_t *n) {
    if (n == NULL || n->data == NULL) return JS_NewString(ctx, "");
    size_t len = n->size;
    while (len > 0 && n->data[len - 1] == '\0') --len;
    return JS_NewStringLen(ctx, n->data, len);
}

static const char *kind_name(wasm_externkind_t k) {
    switch (k) {
    case WASM_EXTERN_FUNC: return "function";
    case WASM_EXTERN_GLOBAL: return "global";
    case WASM_EXTERN_TABLE: return "table";
    default: return "memory";
    }
}

/* Export idx of `in` when it is of kind k (WAMR's wasm_extern_as_* do NOT check the kind: casting a
 * memory to a func reads past it -- found by fuzz-wasm). */
static wasm_extern_t *export_of(const jw_inst *in, int32_t idx, wasm_externkind_t k) {
    if (in == NULL || in->inst == NULL || idx < 0 || (size_t)idx >= in->exports.num_elems) return NULL;
    wasm_extern_t *e = in->exports.data[idx];
    return (e != NULL && wasm_extern_kind(e) == k) ? e : NULL;
}

/* --- natives --- */

static JSValue n_validate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    const uint8_t *p; size_t n;
    if (argc < 1 || bytes_of(ctx, argv[0], &p, &n) != 0) return JS_EXCEPTION;
    if (!jw_ready()) return JS_FALSE;
    wasm_byte_vec_t bin;
    wasm_byte_vec_new(&bin, n, (const char *)p);
    bool ok = wasm_module_validate(g_store, &bin);
    wasm_byte_vec_delete(&bin);
    return JS_NewBool(ctx, ok);
}

static JSValue n_compile(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    const uint8_t *p; size_t n;
    if (argc < 1 || bytes_of(ctx, argv[0], &p, &n) != 0) return JS_EXCEPTION;
    if (!(JS_GetCodeGeneration(ctx) & JS_CODEGEN_WASM)) return jw_throw(ctx, "CompileError", "call to WebAssembly.Module() blocked by CSP");
    if (!jw_ready()) return jw_throw(ctx, "CompileError", "WebAssembly runtime unavailable");
    wasm_byte_vec_t bin;
    wasm_byte_vec_new(&bin, n, (const char *)p);
    wasm_module_t *m = wasm_module_new(g_store, &bin);
    wasm_byte_vec_delete(&bin);
    if (m == NULL) return jw_throw(ctx, "CompileError", "invalid WebAssembly module");
    jw_mod *jm = (jw_mod *)calloc(1, sizeof *jm);
    JSValue obj = JS_NewObjectClass(ctx, (int)g_mod_class);
    if (jm == NULL || JS_IsException(obj)) {
        wasm_module_delete(m); free(jm); JS_FreeValue(ctx, obj);
        return JS_ThrowOutOfMemory(ctx);
    }
    jm->refs = 1;
    jm->m = m;
    JS_SetOpaque(obj, jm);
    return obj;
}

/* [[module, name, kind], ...] */
static JSValue n_mod_imports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_mod *jm = (argc > 0) ? (jw_mod *)JS_GetOpaque(argv[0], g_mod_class) : NULL;
    if (jm == NULL) return jw_throw(ctx, "TypeError", "not a WebAssembly.Module");
    wasm_importtype_vec_t v;
    wasm_module_imports(jm->m, &v);
    JSValue arr = JS_NewArray(ctx);
    for (size_t i = 0; i < v.num_elems && i < FC_WASM_MAX_IMPORTS; ++i) {
        const wasm_importtype_t *it = v.data[i];
        JSValue e = JS_NewArray(ctx);
        JS_SetPropertyUint32(ctx, e, 0, name_js(ctx, wasm_importtype_module(it)));
        JS_SetPropertyUint32(ctx, e, 1, name_js(ctx, wasm_importtype_name(it)));
        JS_SetPropertyUint32(ctx, e, 2,
            JS_NewString(ctx, kind_name(wasm_externtype_kind(wasm_importtype_type(it)))));
        JS_SetPropertyUint32(ctx, arr, (uint32_t)i, e);
    }
    wasm_importtype_vec_delete(&v);
    return arr;
}

/* [[name, kind], ...] */
static JSValue n_mod_exports(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_mod *jm = (argc > 0) ? (jw_mod *)JS_GetOpaque(argv[0], g_mod_class) : NULL;
    if (jm == NULL) return jw_throw(ctx, "TypeError", "not a WebAssembly.Module");
    wasm_exporttype_vec_t v;
    wasm_module_exports(jm->m, &v);
    JSValue arr = JS_NewArray(ctx);
    for (size_t i = 0; i < v.num_elems; ++i) {
        JSValue e = JS_NewArray(ctx);
        JS_SetPropertyUint32(ctx, e, 0, name_js(ctx, wasm_exporttype_name(v.data[i])));
        JS_SetPropertyUint32(ctx, e, 1,
            JS_NewString(ctx, kind_name(wasm_externtype_kind(wasm_exporttype_type(v.data[i])))));
        JS_SetPropertyUint32(ctx, arr, (uint32_t)i, e);
    }
    wasm_exporttype_vec_delete(&v);
    return arr;
}

/* An imported JS function, called by wasm. A JS throw is kept and rethrown by the exported call
 * that led here (the original value propagates, spec/js_wasm.md 2). */
static wasm_trap_t *host_call(void *env, const wasm_val_vec_t *args, wasm_val_vec_t *results) {
    jw_host *h = (jw_host *)env;
    JSContext *ctx = h->ctx;
    jw_inst *in = h->owner;
    mem_sync(in);
    JSValue jargs[16];
    size_t na = (args != NULL) ? args->num_elems : 0;
    if (na > 16) na = 16;
    for (size_t i = 0; i < na; ++i) jargs[i] = to_js(ctx, &args->data[i]);
    JSValue r = JS_Call(ctx, h->fn, JS_UNDEFINED, (int)na, (JSValueConst *)jargs);
    for (size_t i = 0; i < na; ++i) JS_FreeValue(ctx, jargs[i]);
    wasm_trap_t *trap = NULL;
    if (JS_IsException(r)) {
        if (!in->has_pending) { in->pending = JS_GetException(ctx); in->has_pending = 1; }
        else JS_FreeValue(ctx, JS_GetException(ctx));
    } else if (h->nres == 1 && results != NULL && results->size >= 1) {
        if (to_wasm(ctx, r, h->res[0], &results->data[0]) != 0 && !in->has_pending) {
            in->pending = JS_GetException(ctx); in->has_pending = 1;
        }
        results->num_elems = 1;
    } else if (h->nres > 1 && results != NULL) {
        for (size_t i = 0; i < h->nres && i < results->size && !in->has_pending; ++i) {
            JSValue x = JS_GetPropertyUint32(ctx, r, (uint32_t)i);
            if (to_wasm(ctx, x, h->res[i], &results->data[i]) != 0) { in->pending = JS_GetException(ctx); in->has_pending = 1; }
            JS_FreeValue(ctx, x);
        }
        results->num_elems = h->nres;
    }
    JS_FreeValue(ctx, r);
    if (in->has_pending) {
        wasm_message_t msg;
        wasm_name_new_from_string_nt(&msg, "JavaScript exception");
        trap = wasm_trap_new(g_store, &msg);
        wasm_byte_vec_delete(&msg);
    }
    mem_sync(in);
    return trap;
}

/* Calls export idx of the instance in data[0]: metered, memory re-synced, traps as RuntimeError. */
static JSValue n_call(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv,
                      int magic, JSValueConst *data) {
    (void)this_val; (void)magic;
    jw_inst *in = (jw_inst *)JS_GetOpaque(data[0], g_inst_class);
    int32_t idx = 0;
    if (in == NULL || JS_ToInt32(ctx, &idx, data[1])) return jw_throw(ctx, "TypeError", "dead WebAssembly function");
    wasm_extern_t *ext = export_of(in, idx, WASM_EXTERN_FUNC);
    wasm_func_t *f = (ext != NULL) ? wasm_extern_as_func(ext) : NULL;
    if (f == NULL) return jw_throw(ctx, "TypeError", "not a function export");
    wasm_functype_t *ft = wasm_func_type(f);
    const wasm_valtype_vec_t *ps = wasm_functype_params(ft), *rs = wasm_functype_results(ft);
    size_t np = ps->num_elems, nr = rs->num_elems;
    if (np > 64 || nr > 16) { wasm_functype_delete(ft); return jw_throw(ctx, "TypeError", "signature too wide"); }
    wasm_val_t av[64], rv[16];
    memset(rv, 0, sizeof rv);
    for (size_t i = 0; i < np; ++i) {
        JSValueConst a = ((int)i < argc) ? argv[i] : JS_UNDEFINED;
        if (to_wasm(ctx, a, wasm_valtype_kind(ps->data[i]), &av[i]) != 0) { wasm_functype_delete(ft); return JS_EXCEPTION; }
    }
    for (size_t i = 0; i < nr; ++i) rv[i].kind = wasm_valtype_kind(rs->data[i]);
    wasm_functype_delete(ft);
    wasm_val_vec_t args = { np, av, np, sizeof(wasm_val_t), NULL };
    wasm_val_vec_t res = { nr, rv, nr, sizeof(wasm_val_t), NULL };
    (void)wg_set_budget(in->inst, FC_WASM_INSN_PER_CALL);
    in->refs++;                          /* a host import may drop the last JS reference */
    wasm_trap_t *trap = wasm_func_call(f, &args, &res);
    mem_sync(in);
    JSValue out;
    if (in->has_pending) {
        in->has_pending = 0;
        out = JS_Throw(ctx, in->pending);
        in->pending = JS_UNDEFINED;
    } else if (trap != NULL) {
        wasm_message_t msg;
        wasm_trap_message(trap, &msg);
        char text[256];
        size_t ml = (msg.size < sizeof text - 1) ? msg.size : sizeof text - 1;
        if (msg.data != NULL && ml > 0) memcpy(text, msg.data, ml);
        text[ml] = '\0';
        if (ml > 0 && text[ml - 1] == '\0') ml--;
        wasm_byte_vec_delete(&msg);
        out = jw_throw(ctx, "RuntimeError", text[0] != '\0' ? text : "unreachable");
    } else if (nr == 0) {
        out = JS_UNDEFINED;
    } else if (nr == 1) {
        out = to_js(ctx, &rv[0]);
    } else {
        out = JS_NewArray(ctx);
        for (size_t i = 0; i < nr; ++i) JS_SetPropertyUint32(ctx, out, (uint32_t)i, to_js(ctx, &rv[i]));
    }
    if (trap != NULL) wasm_trap_delete(trap);
    inst_unref(JS_GetRuntime(ctx), in);
    return out;
}

/* instantiate(module, values[]) -> [instanceHandle, [[name, kind, value|index], ...]]. values are
 * the resolved imports in module order (the shim resolves importObject). */
static JSValue n_instantiate(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_mod *jm = (argc > 0) ? (jw_mod *)JS_GetOpaque(argv[0], g_mod_class) : NULL;
    if (jm == NULL) return jw_throw(ctx, "TypeError", "not a WebAssembly.Module");
    if (!jw_ready()) return jw_throw(ctx, "LinkError", "WebAssembly runtime unavailable");
    wasm_importtype_vec_t iv;
    wasm_module_imports(jm->m, &iv);
    size_t ni = iv.num_elems;
    if (ni > FC_WASM_MAX_IMPORTS) { wasm_importtype_vec_delete(&iv); return jw_throw(ctx, "LinkError", "too many imports"); }
    jw_inst *in = (jw_inst *)calloc(1, sizeof *in);
    wasm_extern_t **ext = (ni > 0) ? (wasm_extern_t **)calloc(ni, sizeof *ext) : NULL;
    jw_host *hosts = (ni > 0) ? (jw_host *)calloc(ni, sizeof *hosts) : NULL;
    JSValue obj = JS_NewObjectClass(ctx, (int)g_inst_class);
    if (in == NULL || (ni > 0 && (ext == NULL || hosts == NULL)) || JS_IsException(obj)) {
        free(in); free(ext); free(hosts); JS_FreeValue(ctx, obj); wasm_importtype_vec_delete(&iv);
        return JS_ThrowOutOfMemory(ctx);
    }
    in->refs = 1;
    in->ctx = ctx;
    in->mod = jm;
    jm->refs++;
    in->mem_buf = JS_UNDEFINED;
    in->pending = JS_UNDEFINED;
    in->owned = ext;
    in->hosts = hosts;
    JS_SetOpaque(obj, in);   /* from here the finalizer owns everything in `in` */
    const char *err = NULL;
    for (size_t i = 0; i < ni && err == NULL; ++i) {
        const wasm_externtype_t *et = wasm_importtype_type(iv.data[i]);
        JSValue val = JS_GetPropertyUint32(ctx, argv[1], (uint32_t)i);
        wasm_externkind_t k = wasm_externtype_kind(et);
        if (k == WASM_EXTERN_FUNC) {
            if (!JS_IsFunction(ctx, val)) { err = "import is not a function"; JS_FreeValue(ctx, val); break; }
            const wasm_functype_t *ft = wasm_externtype_as_functype_const(et);
            jw_host *h = &hosts[in->nhost];
            const wasm_valtype_vec_t *rs = wasm_functype_results(ft);
            if (rs->num_elems > 8) { err = "import returns too many values"; JS_FreeValue(ctx, val); break; }
            h->ctx = ctx; h->fn = val; h->owner = in; h->nres = rs->num_elems;
            for (size_t r = 0; r < rs->num_elems; ++r) h->res[r] = wasm_valtype_kind(rs->data[r]);
            in->nhost++;
            ext[i] = wasm_func_as_extern(wasm_func_new_with_env(g_store, ft, host_call, h, NULL));
        } else if (k == WASM_EXTERN_GLOBAL) {
            const wasm_globaltype_t *gt = wasm_externtype_as_globaltype_const(et);
            wasm_val_t gv;
            int bad = to_wasm(ctx, val, wasm_valtype_kind(wasm_globaltype_content(gt)), &gv);
            JS_FreeValue(ctx, val);
            if (bad) { JS_FreeValue(ctx, JS_GetException(ctx)); err = "bad global import"; break; }
            ext[i] = wasm_global_as_extern(wasm_global_new(g_store, gt, &gv));
        } else {
            JS_FreeValue(ctx, val);
            err = "imported memories and tables are not supported";
            break;
        }
        if (ext[i] == NULL) err = "import could not be created";
        in->nowned = i + 1;
    }
    wasm_importtype_vec_delete(&iv);
    if (err != NULL) { JS_FreeValue(ctx, obj); return jw_throw(ctx, "LinkError", err); }
    wasm_extern_vec_t imports = { ni, ext, ni, sizeof(wasm_extern_t *), NULL };
    InstantiationArgs ia = { FC_WASM_STACK_BYTES, 0, FC_WASM_MAX_PAGES };
    wasm_trap_t *trap = NULL;
    in->inst = wasm_instance_new_with_args_ex(g_store, jm->m, &imports, &trap, &ia);
    if (in->inst == NULL) {
        JSValue ex = JS_UNDEFINED;
        if (in->has_pending) { ex = in->pending; in->pending = JS_UNDEFINED; in->has_pending = 0; }
        if (trap != NULL) wasm_trap_delete(trap);
        JS_FreeValue(ctx, obj);
        if (!JS_IsUndefined(ex)) return JS_Throw(ctx, ex);
        return jw_throw(ctx, trap != NULL ? "RuntimeError" : "LinkError", "instantiation failed");
    }
    if (trap != NULL) wasm_trap_delete(trap);
    wasm_instance_exports(in->inst, &in->exports);
    mem_sync(in);
    wasm_exporttype_vec_t ev;
    wasm_module_exports(jm->m, &ev);
    JSValue list = JS_NewArray(ctx);
    for (size_t i = 0; i < ev.num_elems && i < in->exports.num_elems; ++i) {
        wasm_externkind_t k = wasm_extern_kind(in->exports.data[i]);
        JSValue e = JS_NewArray(ctx);
        JS_SetPropertyUint32(ctx, e, 0, name_js(ctx, wasm_exporttype_name(ev.data[i])));
        JS_SetPropertyUint32(ctx, e, 1, JS_NewString(ctx, kind_name(k)));
        if (k == WASM_EXTERN_FUNC) {
            wasm_functype_t *ft = wasm_func_type(wasm_extern_as_func(in->exports.data[i]));   /* kind checked */
            int arity = (int)wasm_functype_params(ft)->num_elems;
            wasm_functype_delete(ft);
            JSValue d[2] = { obj, JS_NewInt32(ctx, (int32_t)i) };
            JS_SetPropertyUint32(ctx, e, 2, JS_NewCFunctionData(ctx, n_call, arity, 0, 2, d));
        } else {
            JS_SetPropertyUint32(ctx, e, 2, JS_NewInt32(ctx, (int32_t)i));
        }
        JS_SetPropertyUint32(ctx, list, (uint32_t)i, e);
    }
    wasm_exporttype_vec_delete(&ev);
    JSValue pair = JS_NewArray(ctx);
    JS_SetPropertyUint32(ctx, pair, 0, obj);
    JS_SetPropertyUint32(ctx, pair, 1, list);
    return pair;
}

static jw_inst *inst_arg(JSContext *ctx, int argc, JSValueConst *argv) {
    jw_inst *in = (argc > 0) ? (jw_inst *)JS_GetOpaque(argv[0], g_inst_class) : NULL;
    if (in == NULL || in->inst == NULL) jw_throw(ctx, "TypeError", "not a WebAssembly instance");
    return in;
}

/* The ArrayBuffer over the default memory, created once per memory range. */
static JSValue n_mem_buffer(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_inst *in = inst_arg(ctx, argc, argv);
    if (in == NULL) return JS_EXCEPTION;
    mem_sync(in);
    if (JS_IsUndefined(in->mem_buf)) {
        in->refs++;
        uint8_t *base = (in->mem_base != NULL && in->mem_len > 0) ? in->mem_base : g_empty_mem;
        JSValue ab = JS_NewArrayBuffer(ctx, base, (base == g_empty_mem) ? 0 : in->mem_len, buf_free, in, false);
        if (JS_IsException(ab)) { in->refs--; return ab; }
        in->mem_buf = ab;
    }
    return JS_DupValue(ctx, in->mem_buf);
}

static JSValue n_mem_grow(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_inst *in = inst_arg(ctx, argc, argv);
    uint32_t d = 0;
    if (in == NULL || argc < 2 || JS_ToUint32(ctx, &d, argv[1])) return JS_EXCEPTION;
    int64_t old = (d <= FC_WASM_MAX_PAGES) ? wg_memory_grow(in->inst, d) : -1;
    mem_sync(in);
    if (old < 0) return jw_throw(ctx, "RangeError", "WebAssembly.Memory.grow(): could not grow");
    return JS_NewInt64(ctx, old);
}

static wasm_global_t *global_arg(JSContext *ctx, jw_inst *in, int argc, JSValueConst *argv) {
    int32_t idx = -1;
    wasm_extern_t *e = (argc >= 2 && JS_ToInt32(ctx, &idx, argv[1]) == 0) ? export_of(in, idx, WASM_EXTERN_GLOBAL) : NULL;
    wasm_global_t *g = (e != NULL) ? wasm_extern_as_global(e) : NULL;
    if (g == NULL) jw_throw(ctx, "TypeError", "not a global export");
    return g;
}

static JSValue n_global_get(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_inst *in = inst_arg(ctx, argc, argv);
    if (in == NULL) return JS_EXCEPTION;
    wasm_global_t *g = global_arg(ctx, in, argc, argv);
    if (g == NULL) return JS_EXCEPTION;
    wasm_val_t v;
    memset(&v, 0, sizeof v);
    wasm_global_get(g, &v);
    return to_js(ctx, &v);
}

static JSValue n_global_set(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_inst *in = inst_arg(ctx, argc, argv);
    if (in == NULL) return JS_EXCEPTION;
    wasm_global_t *g = global_arg(ctx, in, argc, argv);
    if (g == NULL) return JS_EXCEPTION;
    wasm_globaltype_t *gt = wasm_global_type(g);
    int mut = (wasm_globaltype_mutability(gt) == WASM_VAR);
    wasm_valkind_t k = wasm_valtype_kind(wasm_globaltype_content(gt));
    wasm_globaltype_delete(gt);
    if (!mut) return jw_throw(ctx, "TypeError", "immutable global");
    wasm_val_t v;
    if (to_wasm(ctx, (argc > 2) ? argv[2] : JS_UNDEFINED, k, &v) != 0) return JS_EXCEPTION;
    wasm_global_set(g, &v);
    return JS_UNDEFINED;
}

static JSValue n_table_len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    jw_inst *in = inst_arg(ctx, argc, argv);
    int32_t idx = -1;
    if (in == NULL || argc < 2 || JS_ToInt32(ctx, &idx, argv[1])) return JS_EXCEPTION;
    wasm_extern_t *e = export_of(in, idx, WASM_EXTERN_TABLE);
    wasm_table_t *t = (e != NULL) ? wasm_extern_as_table(e) : NULL;
    return (t != NULL) ? JS_NewUint32(ctx, wasm_table_size(t)) : jw_throw(ctx, "TypeError", "not a table");
}

static const JSCFunctionListEntry NATIVES[] = {
    JS_CFUNC_DEF("validate", 1, n_validate),
    JS_CFUNC_DEF("compile", 1, n_compile),
    JS_CFUNC_DEF("imports", 1, n_mod_imports),
    JS_CFUNC_DEF("exports", 1, n_mod_exports),
    JS_CFUNC_DEF("instantiate", 2, n_instantiate),
    JS_CFUNC_DEF("memBuffer", 1, n_mem_buffer),
    JS_CFUNC_DEF("memGrow", 2, n_mem_grow),
    JS_CFUNC_DEF("globalGet", 2, n_global_get),
    JS_CFUNC_DEF("globalSet", 3, n_global_set),
    JS_CFUNC_DEF("tableLength", 2, n_table_len),
};

/* The public API, shaped in JS from the natives in N (deleted from the global once captured). */
static const char JW_SHIM[] =
    "(function(){ var g=__G, N=g.__wasmN; try{ delete g.__wasmN; }catch(e){}"
    "  function mkErr(name){ function E(m){ if(!(this instanceof E)) return new E(m);"
    "      var e=new Error(m===undefined?'':String(m)); this.message=e.message; this.stack=e.stack; }"
    "    E.prototype=Object.create(Error.prototype,{constructor:{value:E,writable:true,configurable:true},"
    "      name:{value:name,writable:true,configurable:true}}); return E; }"
    "  var CE=mkErr('CompileError'), LE=mkErr('LinkError'), RE=mkErr('RuntimeError');"
    "  function wrap(f){ try{ return f(); }catch(e){"
    "    if(e&&e.name==='CompileError'&&!(e instanceof CE)) throw new CE(e.message);"
    "    if(e&&e.name==='LinkError'&&!(e instanceof LE)) throw new LE(e.message);"
    "    if(e&&e.name==='RuntimeError'&&!(e instanceof RE)) throw new RE(e.message);"
    "    if(e&&e.name==='TypeError'&&!(e instanceof TypeError)) throw new TypeError(e.message);"
    "    if(e&&e.name==='RangeError'&&!(e instanceof RangeError)) throw new RangeError(e.message);"
    "    throw e; } }"
    "  function bytes(b){ if(b&&typeof DataView!=='undefined'&&b instanceof DataView) b=new Uint8Array(b.buffer,b.byteOffset,b.byteLength);"
    "    return b; }"
    "  var H=new WeakMap();"
    "  function Module(b){ if(!(this instanceof Module)) throw new TypeError(\"WebAssembly.Module must be invoked with 'new'\");"
    "    var h=wrap(function(){ return N.compile(bytes(b)); }); H.set(this,h); }"
    "  function mh(m){ var h=H.get(m); if(!h) throw new TypeError('WebAssembly.Module expected'); return h; }"
    "  Module.exports=function(m){ return N.exports(mh(m)).map(function(e){ return {name:e[0],kind:e[1]}; }); };"
    "  Module.imports=function(m){ return N.imports(mh(m)).map(function(e){ return {module:e[0],name:e[1],kind:e[2]}; }); };"
    "  Module.customSections=function(m){ mh(m); return []; };"
    /* A memory is an instance handle that exports it; the handle is not an enumerable key. */
    "  function memOf(inst){ var m=Object.create(Memory.prototype);"
    "    Object.defineProperty(m,'__i',{value:inst}); return m; }"
    /* new WebAssembly.Memory(d) (JS API 5.2): WAMR's C API has no standalone memory, so it is the one
     * export of a module generated here: (module (memory (export \"m\") initial maximum?)). */
    "  function leb(n,o){ do{ var b=n&127; n=Math.floor(n/128); o.push(n?b|128:b); }while(n); }"
    "  function pages(v,what){ var n=Number(v); if(v===undefined||!isFinite(n)||n<0) throw new TypeError('WebAssembly.Memory(): '+what+' must be a non-negative number');"
    "    n=Math.floor(n); if(n>65536) throw new RangeError('WebAssembly.Memory(): '+what+' exceeds 65536 pages'); return n; }"
    "  function Memory(d){ if(!(this instanceof Memory)) throw new TypeError(\"WebAssembly.Memory must be invoked with 'new'\");"
    "    if(d===null||typeof d!=='object') throw new TypeError('WebAssembly.Memory(): descriptor must be an object');"
    "    var ini=pages(d.initial!==undefined?d.initial:d.minimum,'initial'), max=(d.maximum===undefined)?-1:pages(d.maximum,'maximum');"
    "    if(max>=0&&max<ini) throw new RangeError('WebAssembly.Memory(): maximum is below initial');"
    "    var lim=[max>=0?1:0]; leb(ini,lim); if(max>=0) leb(max,lim);"
    /* the unexported (func i32.const 0 memory.grow drop) keeps the memory growable: WAMR pins max to
     * initial in a module that never grows its memory */
    "    var b=[0,97,115,109,1,0,0,0,1,4,1,96,0,0,3,2,1,0,5,lim.length+1,1].concat(lim,[7,5,1,1,109,2,0,"
    "      10,9,1,7,0,65,0,64,0,26,11]);"
    "    var h=wrap(function(){ return N.compile(new Uint8Array(b)); });"
    "    var r=wrap(function(){ return N.instantiate(h,[]); });"
    "    Object.defineProperty(this,'__i',{value:r[0]}); }"
    "  Object.defineProperty(Memory.prototype,'buffer',{get:function(){ var i=this.__i; return wrap(function(){ return N.memBuffer(i); }); }});"
    "  Memory.prototype.grow=function(d){ var i=this.__i; return wrap(function(){ return N.memGrow(i,d); }); };"
    "  function Global(inst,idx){ this.__i=inst; this.__x=idx; }"
    "  Object.defineProperty(Global.prototype,'value',{get:function(){ var s=this; return wrap(function(){ return N.globalGet(s.__i,s.__x); }); },"
    "    set:function(v){ var s=this; wrap(function(){ N.globalSet(s.__i,s.__x,v); }); }});"
    "  Global.prototype.valueOf=function(){ return this.value; };"
    "  function Table(inst,idx){ this.__i=inst; this.__x=idx; }"
    "  Object.defineProperty(Table.prototype,'length',{get:function(){ var s=this; return wrap(function(){ return N.tableLength(s.__i,s.__x); }); }});"
    "  Table.prototype.get=function(){ return null; };"
    "  function Instance(m,imp){ if(!(this instanceof Instance)) throw new TypeError(\"WebAssembly.Instance must be invoked with 'new'\");"
    "    var h=mh(m), want=N.imports(h), vals=[];"
    "    for(var i=0;i<want.length;i++){ var w=want[i], ns=imp&&imp[w[0]];"
    "      if(ns===undefined||ns===null||(typeof ns!=='object'&&typeof ns!=='function')) throw new LE('Import #'+i+' \"'+w[0]+'\": module is not an object or function');"
    "      var v=ns[w[1]]; if(v instanceof Global) v=v.value; vals.push(v); }"
    "    var r=wrap(function(){ return N.instantiate(h,vals); }), ex=Object.create(null), ih=r[0];"
    "    r[1].forEach(function(e){ var v=e[2];"
    "      if(e[1]==='memory') v=memOf(ih); else if(e[1]==='global') v=new Global(ih,v); else if(e[1]==='table') v=new Table(ih,v);"
    "      else { var f=v; v=function(){ var a=arguments; return wrap(function(){ return f.apply(null,a); }); };"
    "        try{ Object.defineProperty(v,'name',{value:String(Object.keys(ex).length)}); }catch(x){} }"
    "      ex[e[0]]=v; });"
    "    Object.freeze(ex); Object.defineProperty(this,'exports',{value:ex,enumerable:true}); }"
    "  function later(f){ return new Promise(function(ok,no){ Promise.resolve().then(function(){ try{ ok(f()); }catch(e){ no(e); } }); }); }"
    "  var W={ Module:Module, Instance:Instance, Memory:Memory, Global:Global, Table:Table,"
    "    CompileError:CE, LinkError:LE, RuntimeError:RE,"
    "    validate:function(b){ return wrap(function(){ return N.validate(bytes(b)); }); },"
    "    compile:function(b){ return later(function(){ return new Module(b); }); },"
    "    instantiate:function(src,imp){"
    "      if(src instanceof Module) return later(function(){ return new Instance(src,imp); });"
    "      return later(function(){ var m=new Module(src); return {module:m, instance:new Instance(m,imp)}; }); },"
    "    compileStreaming:function(r){ return Promise.resolve(r).then(function(x){ return x.arrayBuffer(); }).then(function(b){ return new Module(b); }); },"
    "    instantiateStreaming:function(r,imp){ return Promise.resolve(r).then(function(x){ return x.arrayBuffer(); })"
    "      .then(function(b){ var m=new Module(b); return {module:m, instance:new Instance(m,imp)}; }); } };"
    "  Object.defineProperty(W,Symbol.toStringTag,{value:'WebAssembly',configurable:true});"
    "  ['Module','Instance','Memory','Global','Table'].forEach(function(k){"
    "    Object.defineProperty(W[k].prototype,Symbol.toStringTag,{value:'WebAssembly.'+k,configurable:true}); });"
    "  Object.defineProperty(g,'WebAssembly',{value:W,writable:true,configurable:true,enumerable:false});"
    "})()";

jd_status jw_install(js_context *ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    JSRuntime *rt = JS_GetRuntime(jsctx);
    jn_class_id(rt, &g_mod_class);
    jn_class_id(rt, &g_inst_class);
    if (!JS_IsRegisteredClass(rt, g_mod_class) && JS_NewClass(rt, g_mod_class, &MOD_CLASS) != 0) return JD_ERR_INTERNAL;
    if (!JS_IsRegisteredClass(rt, g_inst_class) && JS_NewClass(rt, g_inst_class, &INST_CLASS) != 0) return JD_ERR_INTERNAL;
    JSValue global = JS_GetGlobalObject(jsctx);
    JSValue n = JS_NewObject(jsctx);
    JS_SetPropertyFunctionList(jsctx, n, NATIVES, (int)(sizeof NATIVES / sizeof NATIVES[0]));
    JS_SetPropertyStr(jsctx, global, "__wasmN", n);
    JS_FreeValue(jsctx, global);
    JSValue r = jn_host_eval(jsctx, JW_SHIM, sizeof JW_SHIM - 1, "<wasm-shim>");
    int ok = !JS_IsException(r);
    if (!ok) JS_FreeValue(jsctx, JS_GetException(jsctx));
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}
