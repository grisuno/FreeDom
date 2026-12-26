/*
 * TDD suite for js_sandbox (Hito 3).
 *
 * RED state until src/js_sandbox.c exists and the QuickJS-ng backend is
 * vendored: this links and fails on purpose. Implementing the module to satisfy
 * these assertions is the GREEN step.
 *
 * Build: make test   (requires libcmocka-dev + vendored third_party/quickjs)
 * ASan:  make asan
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <string.h>
#include <cmocka.h>
#include <stdio.h>
#include <stdlib.h>

#include "js_sandbox.h"

/* --- js_limits_default --- */

static void test_limits_default_is_secure(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    assert_true(l.max_source_bytes > 0);
    assert_true(l.memory_limit_bytes > 0);
    assert_true(l.max_stack_bytes > 0);
    assert_true(l.time_budget_ms > 0);
}

/* A real site bundle (YouTube: ~1.2 MB of minified script plus its object graph) overran the
 * old 64 MiB heap with "out of memory" and left the page dead; the heap must hold it while
 * still being bounded. */
static void test_limits_default_heap_holds_real_bundles(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    assert_true(l.memory_limit_bytes >= (size_t)256 * 1024 * 1024);
    assert_true(l.memory_limit_bytes <= (size_t)1024 * 1024 * 1024);
}

/* YouTube's base module is a single 10.8 MB script. The 4 MiB source cap refused it without a
 * word (0 ms "evaluation") and the app never started. The cap must admit real bundles. */
static void test_limits_default_source_admits_real_bundles(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    assert_true(l.max_source_bytes >= (size_t)16 * 1024 * 1024);
    assert_true(l.max_source_bytes <= (size_t)128 * 1024 * 1024);
}

/* --- js_validate_source --- */

static void test_validate_rejects_null(void **state) {
    (void)state;
    assert_int_equal(js_validate_source(NULL, 10, NULL), JS_ERR_NULL_ARG);
}

static void test_validate_rejects_empty(void **state) {
    (void)state;
    assert_int_equal(js_validate_source("x", 0, NULL), JS_ERR_EMPTY);
}

static void test_validate_rejects_oversize(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    l.max_source_bytes = 4;
    assert_int_equal(js_validate_source("12345", 5, &l), JS_ERR_TOO_LARGE);
}

static void test_validate_accepts_within_cap(void **state) {
    (void)state;
    assert_int_equal(js_validate_source("1+1", 3, NULL), JS_OK);
}

/* --- context lifecycle --- */

static void test_context_new_and_free(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_non_null(ctx);
    js_context_free(ctx);
}

static void test_context_new_null_out(void **state) {
    (void)state;
    assert_int_equal(js_context_new(NULL, NULL), JS_ERR_NULL_ARG);
}

/* --- evaluation: values --- */

static void test_eval_arithmetic(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, "1+2", 3, &r), JS_OK);
    assert_int_equal(r.is_exception, 0);
    assert_non_null(r.value);
    assert_string_equal(r.value, "3");
    js_result_free(&r);
    js_context_free(ctx);
}

static void test_eval_string_concat(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_once("'a'+'b'", 7, NULL, &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value, "ab");
    js_result_free(&r);
}

/* --- errors: syntax vs runtime --- */

static void test_eval_syntax_error(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_once("][", 2, NULL, &r), JS_ERR_SYNTAX);
    assert_int_equal(r.is_exception, 1);
    js_result_free(&r);
}

static void test_eval_runtime_exception(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_once("throw new Error('boom')", 23, NULL, &r),
                     JS_ERR_RUNTIME);
    assert_int_equal(r.is_exception, 1);
    assert_non_null(r.value);
    assert_non_null(strstr(r.value, "boom"));
    js_result_free(&r);
}

/* --- sandbox escape resistance --- */

static void test_no_io_globals(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    const char *src =
        "typeof std+typeof os+typeof require+typeof process+typeof fetch";
    assert_int_equal(js_eval_once(src, strlen(src), NULL, &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value,
                        "undefinedundefinedundefinedundefinedundefined");
    js_result_free(&r);
}

static void test_filesystem_access_is_reference_error(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    const char *src = "readFile('/etc/passwd')";
    /* readFile is not defined: a clean ReferenceError, not host access. */
    assert_int_equal(js_eval_once(src, strlen(src), NULL, &r), JS_ERR_RUNTIME);
    assert_int_equal(r.is_exception, 1);
    js_result_free(&r);
}

/* --- resource limits --- */

static void test_infinite_loop_times_out(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    l.time_budget_ms = 100; /* tight budget for a fast test */
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_once("while(true){}", 13, &l, &r), JS_ERR_TIMEOUT);
    js_result_free(&r);
}

/* The array functions walk whatever length an object claims, in C: they keep the deadline too. */
static void test_array_functions_time_out(void **state) {
    (void)state;
    static const char *const SRC[] = {
        "Array.prototype.push.call({length:2**53-3},1); Array.prototype.unshift.call({length:2**53-3},1)",
        "Array.prototype.copyWithin.call({length:2**53-1},0,1)", "Array.prototype.indexOf.call({length:2**53-1},1)",
        "Array.prototype.includes.call({length:2**53-1},1)", "Array.prototype.reverse.call({length:2**53-1})",
        "Array.prototype.fill.call(Object.defineProperty(new Uint8Array(1),'length',{value:2**53-1}),1)",
        "Array.prototype.lastIndexOf.call({length:2**53-1},1)", "Array.prototype.join.call({length:2**31},'')",
        "Array.prototype.forEach.call({length:2**53-1},function(){})", "Array.prototype.splice.call({length:2**53-1},0,1)",
        "Array.prototype.sort.call({length:2**53-1})", "Array.prototype.flat.call({length:2**53-1})",
    };
    js_limits l = js_limits_default();
    l.time_budget_ms = 100;
    for (size_t i = 0; i < sizeof SRC / sizeof SRC[0]; ++i) {
        js_result r;
        memset(&r, 0, sizeof r);
        assert_int_equal(js_eval_once(SRC[i], strlen(SRC[i]), &l, &r), JS_ERR_TIMEOUT);
        js_result_free(&r);
    }
}

/* js_set_time_budget lowers the wall-clock cap armed on subsequent evals, so a
 * caller can enforce a single page-wide budget across many evaluations. A tiny
 * budget interrupts an infinite loop; a NULL context is a safe no-op. */
static void test_set_time_budget_applies(void **state) {
    (void)state;
    js_set_time_budget(NULL, 1000); /* no-op, must not crash */
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK); /* default budget = 1000ms */
    js_set_time_budget(ctx, 50); /* shrink it for a fast test */
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, "while(true){}", 13, &r), JS_ERR_TIMEOUT);
    js_result_free(&r);
    /* A subsequent eval still honours the lowered budget (it persists on the ctx). */
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, "for(;;){}", 9, &r), JS_ERR_TIMEOUT);
    js_result_free(&r);
    js_context_free(ctx);
}

/* The sampling profiler names the JS function that burned the time, charges native-call time
 * to its caller, stays inert until enabled, and is a safe no-op on NULL. */
static void test_profiler_names_the_hot_function(void **state) {
    (void)state;
    char out[1024];
    js_profile_enable(NULL);
    assert_int_equal((int)js_profile_report(NULL, out, sizeof out, 5), 0);

    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_set_time_budget(ctx, 60000);   /* a sanitizer build is far slower than the 1 s default allows */
    js_result r;
    memset(&r, 0, sizeof r);
    static const char busy[] =
        "function spinHere(){var t=Date.now(),n=0;for(var i=0;i<2e6;i++){n+=i%7;}return n;}"
        "spinHere();spinHere();0";
    assert_int_equal(js_eval(ctx, busy, sizeof busy - 1, &r), JS_OK); /* profiler off */
    js_result_free(&r);
    assert_int_equal((int)js_profile_report(ctx, out, sizeof out, 5), 0);

    js_profile_enable(ctx);
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, busy, sizeof busy - 1, &r), JS_OK);
    js_result_free(&r);
    size_t n = js_profile_report(ctx, out, sizeof out, 5);
    assert_true(n > 0);
    assert_true(n < sizeof out);
    assert_non_null(strstr(out, "spinHere"));
    assert_non_null(strstr(out, "%"));
    char tiny[8];
    assert_true(js_profile_report(ctx, tiny, sizeof tiny, 5) < sizeof tiny);
    js_context_free(ctx);
}

/* The throw tracer records EVERY thrown value, caught or not, with its site and a count, in a
 * fixed-size table, and stays inert until enabled. */
static void test_throw_tracer_records_caught_exceptions(void **state) {
    (void)state;
    char out[2048];
    js_throws_enable(NULL);
    assert_int_equal((int)js_throws_report(NULL, out, sizeof out, 5), 0);
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    static const char code[] =
        "function boomHere(){ throw new Error('boom'); }"
        "for(var i=0;i<3;i++){ try{ boomHere(); }catch(e){} }"
        "try{ null.x; }catch(e){} try{ throw 'plain string'; }catch(e){} 0";
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, code, sizeof code - 1, &r), JS_OK);   /* tracer off */
    js_result_free(&r);
    assert_int_equal((int)js_throws_report(ctx, out, sizeof out, 5), 0);

    js_throws_enable(ctx);
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, code, sizeof code - 1, &r), JS_OK);
    js_result_free(&r);
    size_t n = js_throws_report(ctx, out, sizeof out, 8);
    assert_true(n > 0 && n < sizeof out);
    assert_non_null(strstr(out, "3x boom"));
    assert_non_null(strstr(out, "boomHere"));
    assert_non_null(strstr(out, "cannot read property"));
    assert_non_null(strstr(out, "plain string"));
    assert_true(strstr(out, "3x boom") < strstr(out, "plain string"));   /* most frequent first */
    js_context_free(ctx);
}

static void test_memory_limit_is_enforced(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    l.memory_limit_bytes = 8u * 1024u * 1024u; /* 8 MiB */
    js_result r;
    memset(&r, 0, sizeof r);
    /* Unbounded object allocation exhausts the heap and is denied by the cap.
     * (A doubling string instead trips the engine's max-string-length first,
     * which is a normal RangeError, not a memory-exhaustion event.) */
    const char *src = "var a=[];for(;;){a.push([0,1,2,3,4,5,6,7,8,9]);}";
    assert_int_equal(js_eval_once(src, strlen(src), &l, &r), JS_ERR_MEMORY);
    js_result_free(&r);
}

/* A trusted page's heap is raised after the context exists (the prewarmed one is built before the
 * host is known): a 384 MiB buffer is out of memory at the default cap and fits after the raise. */
static void test_memory_limit_can_be_raised(void **state) {
    (void)state;
    js_context *c = NULL;
    assert_int_equal(js_context_new(NULL, &c), JS_OK);
    static const char src[] = "new ArrayBuffer(384*1024*1024).byteLength";
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_not_equal(js_eval(c, src, sizeof src - 1, &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(js_set_memory_limit(c, 0), JS_ERR_NULL_ARG);      /* "no limit" is not representable */
    assert_int_equal(js_set_memory_limit(c, (size_t)1 << 30), JS_OK);
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(c, src, sizeof src - 1, &r), JS_OK);
    assert_string_equal(r.value, "402653184");
    js_result_free(&r);
    js_context_free(c);
}

/* The engine stack cap follows the process stack (spec/js_sandbox.md section 3). */
static void test_stack_limit_follows_process_stack(void **state) {
    (void)state;
    assert_int_equal(js_stack_limit_for(0), JS_MIN_STACK_LIMIT);
    assert_int_equal(js_stack_limit_for(64u * 1024u), JS_MIN_STACK_LIMIT);        /* never below the floor */
    assert_int_equal(js_stack_limit_for(4u * 1024u * 1024u), 3u * 1024u * 1024u); /* 75 % of the stack */
    assert_int_equal(js_stack_limit_for(8u * 1024u * 1024u), 6u * 1024u * 1024u);
    assert_int_equal(js_stack_limit_for((size_t)1 << 40), JS_MAX_STACK_LIMIT);    /* and never above the cap */
    js_limits l = js_limits_default();
    assert_true(l.max_stack_bytes >= JS_MIN_STACK_LIMIT && l.max_stack_bytes <= JS_MAX_STACK_LIMIT);
}

/* Real pages recurse far past 180 frames (component trees, parsers); unbounded recursion stays
 * a catchable RangeError, never a crash of the host. */
static void test_deep_recursion_runs_and_runaway_is_caught(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    js_result r;
    memset(&r, 0, sizeof r);
    const char *deep = "var f=function(n){return n?1+f(n-1):0}; f(2000)";
    assert_int_equal(js_eval_once(deep, strlen(deep), &l, &r), JS_OK);
    assert_string_equal(r.value, "2000");
    js_result_free(&r);
    const char *runaway = "var g=function(){return g()+1}; try{ g(); 'no' }catch(e){ e instanceof RangeError ? 'caught' : 'other' }";
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval_once(runaway, strlen(runaway), &l, &r), JS_OK);
    assert_string_equal(r.value, "caught");
    js_result_free(&r);
}

/* --- memory safety --- */

static void test_result_free_on_zeroed(void **state) {
    (void)state;
    js_result r;
    memset(&r, 0, sizeof r);
    js_result_free(&r);  /* must not crash on all-NULL members */
    js_result_free(&r);  /* idempotent */
    js_result_free(NULL); /* NULL is a no-op */
}

static void test_context_free_null_and_double(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_context_free(ctx);
    js_context_free(NULL); /* NULL is a no-op */
}

static void test_eval_null_args(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(NULL, "1", 1, &r), JS_ERR_NULL_ARG);
    assert_int_equal(js_eval(ctx, NULL, 1, &r), JS_ERR_NULL_ARG);
    assert_int_equal(js_eval(ctx, "1", 1, NULL), JS_ERR_NULL_ARG);
    js_context_free(ctx);
}

/* --- js_loc_from_stack (pure parser) --- */

static void test_loc_parses_named_frame(void **state) {
    (void)state;
    char file[64]; int line = -1, col = -1;
    /* The real QuickJS-ng top frame form. */
    assert_int_equal(js_loc_from_stack("    at e (inline #9:2:54)\n    at x (a:1:1)",
                                       file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "inline #9");
    assert_int_equal(line, 2);
    assert_int_equal(col, 54);
}

static void test_loc_parses_gecko_frame(void **state) {
    (void)state;
    char file[128]; int line = 0, col = 0;
    /* SpiderMonkey form (the page-facing shape, spec/js_native.md): name@file:line:col. */
    assert_int_equal(js_loc_from_stack("e@https://h/p.js:12:5\n@inline #1:1:1\n",
                                       file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "https://h/p.js");
    assert_int_equal(line, 12);
    assert_int_equal(col, 5);
    assert_int_equal(js_loc_from_stack("@inline #3:4:9\n", file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "inline #3");
    assert_int_equal(line, 4);
}

static void test_loc_parses_bare_frame(void **state) {
    (void)state;
    char file[64]; int line = 0, col = 0;
    assert_int_equal(js_loc_from_stack("    at <repl>:7:3", file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "<repl>");
    assert_int_equal(line, 7);
    assert_int_equal(col, 3);
}

static void test_loc_file_may_contain_colons(void **state) {
    (void)state;
    /* A URL-like name (https://...) has its own colons; the two trailing ones win. */
    char file[128]; int line = 0, col = 0;
    assert_int_equal(js_loc_from_stack("    at f (https://h/p:10:200)",
                                       file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "https://h/p");
    assert_int_equal(line, 10);
    assert_int_equal(col, 200);
}

static void test_loc_line_only_sets_col_zero(void **state) {
    (void)state;
    char file[64]; int line = -1, col = -1;
    assert_int_equal(js_loc_from_stack("    at g (foo:42)", file, sizeof file, &line, &col), 1);
    assert_string_equal(file, "foo");
    assert_int_equal(line, 42);
    assert_int_equal(col, 0);
}

static void test_loc_truncates_to_cap(void **state) {
    (void)state;
    char file[8]; int line = 0, col = 0;
    assert_int_equal(js_loc_from_stack("    at z (abcdefghij:1:2)", file, sizeof file, &line, &col), 1);
    assert_int_equal((int)strlen(file), 7); /* cap-1, NUL-terminated */
    assert_int_equal(line, 1);
}

static void test_loc_rejects_garbage_and_null(void **state) {
    (void)state;
    char file[16]; int line = 9, col = 9;
    assert_int_equal(js_loc_from_stack(NULL, file, sizeof file, &line, &col), 0);
    assert_string_equal(file, ""); /* emptied */
    assert_int_equal(line, 0);
    assert_int_equal(col, 0);
    assert_int_equal(js_loc_from_stack("native code, no numbers", file, sizeof file, &line, &col), 0);
    assert_int_equal(js_loc_from_stack("", file, sizeof file, &line, &col), 0);
    /* NULL outputs must be tolerated. */
    assert_int_equal(js_loc_from_stack("    at q (f:1:2)", NULL, 0, NULL, NULL), 1);
}

/* --- js_eval_named: an uncaught error carries its throw site --- */

static void test_eval_named_captures_location(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    memset(&r, 0, sizeof r);
    /* Throw on the 2nd line so a non-trivial line number is asserted. */
    const char *src = "var x = 1;\nnull.boom;";
    assert_int_equal(js_eval_named(ctx, src, strlen(src), "myscript", &r), JS_ERR_RUNTIME);
    assert_int_equal(r.is_exception, 1);
    assert_non_null(r.file);
    assert_string_equal(r.file, "myscript");
    assert_int_equal(r.line, 2);
    assert_true(r.col > 0);
    js_result_free(&r);
    /* After free the location is cleared. */
    assert_null(r.file);
    assert_int_equal(r.line, 0);
    js_context_free(ctx);
}

static void test_eval_named_null_filename_defaults(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    memset(&r, 0, sizeof r);
    /* NULL filename must behave like js_eval (no crash, sandbox name). */
    assert_int_equal(js_eval_named(ctx, "null.x", 6, NULL, &r), JS_ERR_RUNTIME);
    assert_int_equal(r.is_exception, 1);
    assert_non_null(r.file);
    assert_string_equal(r.file, "<sandbox>");
    js_result_free(&r);
    js_context_free(ctx);
}

static void test_eval_thrown_primitive_has_no_location(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    memset(&r, 0, sizeof r);
    /* A thrown non-Error has no .stack: location stays unknown, never crashes. */
    assert_int_equal(js_eval_named(ctx, "throw 'oops';", 13, "s", &r), JS_ERR_RUNTIME);
    assert_int_equal(r.is_exception, 1);
    assert_null(r.file);
    assert_int_equal(r.line, 0);
    assert_int_equal(r.col, 0);
    js_result_free(&r);
    js_context_free(ctx);
}

/* --- ES modules (spec/js_sandbox.md 7b) --- */

typedef struct mod_host { int fetches; } mod_host;

static int mh_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz) {
    (void)host;
    if (strncmp(spec, "data:", 5) == 0) {          /* its own URL, as the real host resolves it */
        size_t dn = strlen(spec);
        if (dn >= outsz) return -1;
        memcpy(out, spec, dn + 1);
        return 0;
    }
    if (strncmp(spec, "./", 2) != 0 && strncmp(spec, "https://", 8) != 0) return -1;
    const char *rel = (spec[0] == '.') ? spec + 2 : NULL;
    int n;
    if (rel == NULL) {
        n = snprintf(out, outsz, "%s", spec);
    } else {
        const char *slash = strrchr(base, '/');
        size_t dir = (slash != NULL) ? (size_t)(slash - base) + 1 : 0;
        n = snprintf(out, outsz, "%.*s%s", (int)dir, base, rel);
    }
    return (n > 0 && (size_t)n < outsz) ? 0 : -1;
}

static char *mh_fetch(void *host, const char *url, size_t *len) {
    mod_host *h = (mod_host *)host;
    h->fetches++;
    const char *src = NULL;
    if (strncmp(url, "data:", 5) == 0)
        src = "export const d = 7;";
    else if (strcmp(url, "https://m.test/app/a.js") == 0)
        src = "import { k } from './b.js'; export const v = k * 2;";
    else if (strcmp(url, "https://m.test/app/b.js") == 0)
        src = "export const k = 21; globalThis.bUrl = import.meta.url;";
    else if (strcmp(url, "https://m.test/app/cyc1.js") == 0)
        src = "import { c2 } from './cyc2.js'; export const c1 = 1; globalThis.cyc = () => c2;";
    else if (strcmp(url, "https://m.test/app/cyc2.js") == 0)
        src = "import { c1 } from './cyc1.js'; export const c2 = 2;";
    else if (strcmp(url, "https://m.test/app/throws.js") == 0)
        src = "throw new Error('boom in module');";
    if (src == NULL) return NULL;
    size_t n = strlen(src);
    char *c = (char *)malloc(n + 1);
    if (c != NULL) memcpy(c, src, n + 1);
    *len = n;
    return c;
}

static void test_module_imports_resolve_and_run(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    mod_host h = { 0 };
    js_set_module_host(ctx, mh_resolve, mh_fetch, &h);
    const char *main_src =
        "import { v } from './a.js'; import './cyc1.js';"
        "globalThis.out = v + '|' + import.meta.url + '|' + globalThis.cyc();";
    js_result r;
    assert_int_equal(js_eval_module(ctx, main_src, strlen(main_src),
                                    "https://m.test/app/main.js", &r), JS_OK);
    js_result_free(&r);
    assert_int_equal(js_eval(ctx, "out + '|' + bUrl", 16, &r), JS_OK);
    assert_string_equal(r.value,
        "42|https://m.test/app/main.js|2|https://m.test/app/b.js");
    js_result_free(&r);
    assert_int_equal(h.fetches, 4);                 /* a, b, cyc1, cyc2: each once */
    js_context_free(ctx);
}

static void test_module_errors_are_reported(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    mod_host h = { 0 };
    js_set_module_host(ctx, mh_resolve, mh_fetch, &h);
    js_result r;
    const char *bare = "import x from 'lodash';";
    assert_int_equal(js_eval_module(ctx, bare, strlen(bare), "https://m.test/app/m1.js", &r),
                     JS_ERR_RUNTIME);
    assert_true(r.is_exception);
    js_result_free(&r);
    const char *missing = "import './nope.js';";
    assert_int_equal(js_eval_module(ctx, missing, strlen(missing), "https://m.test/app/m2.js", &r),
                     JS_ERR_RUNTIME);
    js_result_free(&r);
    const char *thr = "import './throws.js';";
    assert_int_equal(js_eval_module(ctx, thr, strlen(thr), "https://m.test/app/m3.js", &r),
                     JS_ERR_RUNTIME);
    assert_non_null(r.value);
    assert_non_null(strstr(r.value, "boom in module"));
    js_result_free(&r);
    const char *syn = "export const = ;";
    assert_int_equal(js_eval_module(ctx, syn, strlen(syn), "https://m.test/app/m4.js", &r),
                     JS_ERR_SYNTAX);
    js_result_free(&r);
    js_context_free(ctx);
}

/* A dynamic import() from a CLASSIC script resolves through the host even when no module
 * script has run yet (code-splitting bundles do exactly this): the module loader used to be
 * installed lazily by the first js_eval_module, so the import failed with "could not load
 * module" until some module had been evaluated. */
static void test_dynamic_import_from_classic_script(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    mod_host h = { 0 };
    js_set_module_host(ctx, mh_resolve, mh_fetch, &h);
    js_result r;
    const char *src = "import('https://m.test/app/a.js').then(function(m){ globalThis.dyn = m.v; },"
                      " function(e){ globalThis.dyn = 'fail:' + e; });";
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    js_result_free(&r);
    (void)js_pump_jobs(ctx, 256);
    const char *rd = "String(globalThis.dyn)";
    assert_int_equal(js_eval(ctx, rd, strlen(rd), &r), JS_OK);
    assert_string_equal(r.value, "42");
    js_result_free(&r);
    js_context_free(ctx);
}

/* A data: module URL is its own name and may be far longer than any URL buffer (reddit's
 * shreddit imports a 35 KB one): the normalizer must not cap it at the host's URL limit. */
static void test_dynamic_import_of_long_data_url(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    mod_host h = { 0 };
    js_set_module_host(ctx, mh_resolve, mh_fetch, &h);
    enum { PAD = 20000 };
    char *src = (char *)malloc(PAD + 256);
    assert_non_null(src);
    int n = snprintf(src, 200, "import('data:text/javascript,export%%20const%%20x%%3D1;/*");
    memset(src + n, 'x', PAD);
    n += PAD;
    n += snprintf(src + n, 120, "*/').then(function(m){ globalThis.ldm = m.d; },"
                                " function(e){ globalThis.ldm = 'fail:' + e; });");
    js_result r;
    assert_int_equal(js_eval(ctx, src, (size_t)n, &r), JS_OK);
    js_result_free(&r);
    free(src);
    (void)js_pump_jobs(ctx, 256);
    const char *rd = "String(globalThis.ldm)";
    assert_int_equal(js_eval(ctx, rd, strlen(rd), &r), JS_OK);
    assert_string_equal(r.value, "7");
    js_result_free(&r);
    js_context_free(ctx);
}

static void test_module_without_host_cannot_import(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_result r;
    const char *ok = "globalThis.plain = 7; export const z = 1;";
    assert_int_equal(js_eval_module(ctx, ok, strlen(ok), "inline", &r), JS_OK);
    js_result_free(&r);
    const char *imp = "import './a.js';";
    assert_int_equal(js_eval_module(ctx, imp, strlen(imp), "https://m.test/app/x.js", &r),
                     JS_ERR_RUNTIME);
    js_result_free(&r);
    assert_int_equal(js_eval_module(NULL, ok, strlen(ok), "x", &r), JS_ERR_NULL_ARG);
    js_context_free(ctx);
}

/* A module that awaits its own dynamic import never settles; tearing the context down
 * afterwards used to free the module def while an unsettled resolving function still
 * held it (use-after-free found by fuzz-js; fixed in the vendored QuickJS, see
 * third_party/quickjs/VERSION.md). Meaningful under make asan. */
static const char *g_self_src;

static char *self_fetch(void *host, const char *url, size_t *len) {
    (void)host;
    if (strcmp(url, "https://m.test/app/self.js") != 0) return NULL;
    size_t n = strlen(g_self_src);
    char *c = (char *)malloc(n + 1);
    if (c != NULL) memcpy(c, g_self_src, n + 1);
    *len = n;
    return c;
}

static void test_module_self_await_teardown(void **state) {
    (void)state;
    g_self_src = "import './self.js'; await import('./self.js'); globalThis.never = 1;";
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    js_set_module_host(ctx, mh_resolve, self_fetch, NULL);
    js_result r;
    (void)js_eval_module(ctx, g_self_src, strlen(g_self_src), "https://m.test/app/self.js", &r);
    js_result_free(&r);
    assert_int_equal(js_eval(ctx, "typeof never", 12, &r), JS_OK);
    assert_string_equal(r.value, "undefined");      /* deadlocked, never ran on */
    js_result_free(&r);
    js_context_free(ctx);                           /* must not touch freed memory */
}

/* A page-controlled stack line with an absurd line/column number saturates instead of
 * overflowing int (UB found by fuzz-js). */
static void test_loc_from_stack_saturates_huge_numbers(void **state) {
    (void)state;
    char file[JS_LOC_FILE_MAX];
    int line = 0, col = 0;
    assert_int_equal(js_loc_from_stack("    at f (https://x.test/a.js:44884888812345:99999999999999)",
                                       file, sizeof file, &line, &col), 1);
    assert_int_equal(line, 1000000000);
    assert_int_equal(col, 1000000000);
}

/* --- realms (spec/js_sandbox.md 7c) --- */

static void realm_expect(js_context *ctx, const char *src, const char *want) {
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, src, strlen(src), &r), JS_OK);
    assert_non_null(r.value);
    assert_string_equal(r.value, want);
    js_result_free(&r);
}

static void test_realms_isolate_and_clone(void **state) {
    (void)state;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(NULL, &ctx), JS_OK);
    assert_int_equal(js_install_realms(NULL), JS_ERR_NULL_ARG);
    assert_int_equal(js_install_realms(ctx), JS_OK);
    /* separate global: page bindings invisible; evaluation result stays there */
    realm_expect(ctx, "var pageOnly=1; var g=__realmNew();"
                      "__realmEval(g, 'var inner=typeof pageOnly; self=this; var n=40+2;', 'w.js');"
                      "[g.inner, g.n, typeof g.pageOnly, g.self===g].join(',')",
                 "undefined,42,undefined,true");
    /* errors come back as ours; a module's promise is handed over */
    realm_expect(ctx, "var r=[];"
                      "try{ __realmEval({},'1','x'); r.push('bad'); }catch(e){ r.push(e.name); }"
                      "r.push(typeof __realmModule(g,'export var a=1;','m.js').then);"
                      "try{ __realmEval(g,'null.x','boom.js'); }catch(e){ r.push(e instanceof Error, e.name); }"
                      "try{ __realmEval(g,'][','syn.js'); }catch(e){ r.push(e.name); }"
                      "r.join(',')",
                 "TypeError,function,true,TypeError,SyntaxError");
    /* bounded count */
    realm_expect(ctx, "var k=0; while(__realmNew()!==null && k<100) k++; k", "15");   /* JS_REALM_MAX 16, one already made */
    js_context_free(ctx);
}

/* The context's time budget covers code running in a realm. */
static void test_realm_shares_time_budget(void **state) {
    (void)state;
    js_limits l = js_limits_default();
    l.time_budget_ms = 100;
    js_context *ctx = NULL;
    assert_int_equal(js_context_new(&l, &ctx), JS_OK);
    assert_int_equal(js_install_realms(ctx), JS_OK);
    static const char SRC[] = "var g=__realmNew(); __realmEval(g,'for(;;){}','spin.js'); 1";
    js_result r; memset(&r, 0, sizeof r);
    assert_int_equal(js_eval(ctx, SRC, sizeof SRC - 1, &r), JS_ERR_TIMEOUT);
    js_result_free(&r);
    js_context_free(ctx);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_limits_default_is_secure),
        cmocka_unit_test(test_array_functions_time_out),
        cmocka_unit_test(test_memory_limit_can_be_raised),
        cmocka_unit_test(test_limits_default_heap_holds_real_bundles),
        cmocka_unit_test(test_limits_default_source_admits_real_bundles),
        cmocka_unit_test(test_validate_rejects_null),
        cmocka_unit_test(test_validate_rejects_empty),
        cmocka_unit_test(test_validate_rejects_oversize),
        cmocka_unit_test(test_validate_accepts_within_cap),
        cmocka_unit_test(test_context_new_and_free),
        cmocka_unit_test(test_context_new_null_out),
        cmocka_unit_test(test_eval_arithmetic),
        cmocka_unit_test(test_eval_string_concat),
        cmocka_unit_test(test_eval_syntax_error),
        cmocka_unit_test(test_eval_runtime_exception),
        cmocka_unit_test(test_no_io_globals),
        cmocka_unit_test(test_filesystem_access_is_reference_error),
        cmocka_unit_test(test_infinite_loop_times_out),
        cmocka_unit_test(test_set_time_budget_applies),
        cmocka_unit_test(test_profiler_names_the_hot_function),
        cmocka_unit_test(test_throw_tracer_records_caught_exceptions),
        cmocka_unit_test(test_stack_limit_follows_process_stack),
        cmocka_unit_test(test_deep_recursion_runs_and_runaway_is_caught),
        cmocka_unit_test(test_memory_limit_is_enforced),
        cmocka_unit_test(test_result_free_on_zeroed),
        cmocka_unit_test(test_context_free_null_and_double),
        cmocka_unit_test(test_eval_null_args),
        cmocka_unit_test(test_loc_parses_named_frame),
        cmocka_unit_test(test_loc_parses_bare_frame),
        cmocka_unit_test(test_loc_parses_gecko_frame),
        cmocka_unit_test(test_loc_file_may_contain_colons),
        cmocka_unit_test(test_loc_line_only_sets_col_zero),
        cmocka_unit_test(test_loc_truncates_to_cap),
        cmocka_unit_test(test_loc_rejects_garbage_and_null),
        cmocka_unit_test(test_eval_named_captures_location),
        cmocka_unit_test(test_eval_named_null_filename_defaults),
        cmocka_unit_test(test_eval_thrown_primitive_has_no_location),
        cmocka_unit_test(test_module_imports_resolve_and_run),
        cmocka_unit_test(test_module_errors_are_reported),
        cmocka_unit_test(test_dynamic_import_from_classic_script),
        cmocka_unit_test(test_dynamic_import_of_long_data_url),
        cmocka_unit_test(test_module_without_host_cannot_import),
        cmocka_unit_test(test_module_self_await_teardown),
        cmocka_unit_test(test_loc_from_stack_saturates_huge_numbers),
        cmocka_unit_test(test_realms_isolate_and_clone),
        cmocka_unit_test(test_realm_shares_time_budget),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
