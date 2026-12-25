#ifndef FREEDOM_JS_SANDBOX_H
#define FREEDOM_JS_SANDBOX_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * js_sandbox — runs untrusted JavaScript in an isolated, bounded context.
 *
 * Second Zero-Trust boundary after parsing: remote script is hostile by
 * default. The sandbox has no host I/O (no filesystem, network, process or OS)
 * and enforces hard memory, stack and time limits, so a malicious script can
 * neither escape isolation, exfiltrate host data, exhaust memory, nor hang the
 * browser.
 *
 * The QuickJS-ng backend is fully encapsulated: no JS* / JSValue type appears
 * here. See spec/js_sandbox.md for the full contract.
 */

typedef enum js_status {
    JS_OK = 0,
    JS_ERR_NULL_ARG,   /* a required pointer argument was NULL */
    JS_ERR_EMPTY,      /* source length was zero */
    JS_ERR_TOO_LARGE,  /* source exceeded max_source_bytes */
    JS_ERR_SYNTAX,     /* compile/parse error */
    JS_ERR_RUNTIME,    /* uncaught JS exception at runtime */
    JS_ERR_TIMEOUT,    /* evaluation exceeded the time budget and was interrupted */
    JS_ERR_MEMORY,     /* engine hit the memory limit (or ran out of memory) */
    JS_ERR_OOM,        /* host allocation failed */
    JS_ERR_INTERNAL    /* backend returned an unexpected state */
} js_status;

/* Per-evaluation resource limits. A field set to 0 receives that field's
 * default: "no limit" is deliberately not representable (secure by default). */
typedef struct js_limits {
    size_t   max_source_bytes;   /* hard cap on script length */
    size_t   memory_limit_bytes; /* engine heap cap */
    size_t   max_stack_bytes;    /* engine stack cap */
    uint64_t time_budget_ms;     /* wall-clock budget for one evaluation */
} js_limits;

/* Opaque isolated sandbox (owns one engine runtime + context). */
typedef struct js_context js_context;

typedef struct js_result {
    js_status status;
    char     *value;     /* owned; textual result, or exception message; may be NULL */
    size_t    value_len; /* bytes in value excluding the trailing NUL */
    int       is_exception; /* nonzero if value holds an error message, not a value */
    /* Throw site of an exception, parsed from the engine's .stack (developer aid).
     * Only meaningful when is_exception != 0; file is NULL and line/col 0 when the
     * location could not be determined (e.g. a thrown non-Error primitive). file is
     * owned by this struct (freed by js_result_free). */
    char     *file;      /* owned; source name (the filename passed to js_eval_named) */
    int       line;      /* 1-based source line, or 0 if unknown */
    int       col;       /* 1-based source column, or 0 if unknown */
} js_result;

/* Upper bound on a stack-parsed source name (file) length, NUL excluded. */
#define JS_LOC_FILE_MAX ((size_t)512)

#define JS_DEFAULT_MAX_SOURCE   ((size_t)(32u * 1024u * 1024u))
#define JS_DEFAULT_MEM_LIMIT    ((size_t)(256u * 1024u * 1024u))
#define JS_MIN_STACK_LIMIT      ((size_t)(256u * 1024u))
#define JS_MAX_STACK_LIMIT      ((size_t)(6u * 1024u * 1024u))
#define JS_DEFAULT_STACK_LIMIT  JS_MIN_STACK_LIMIT   /* fallback when the process stack is unknown */
#define JS_DEFAULT_TIME_BUDGET  ((uint64_t)1000)

/* Engine stack cap for a process whose soft stack limit is `soft_stack` bytes (0 = unknown):
 * 75 % of it (the rest is for native frames), within [JS_MIN_STACK_LIMIT, JS_MAX_STACK_LIMIT]. Pure. */
size_t js_stack_limit_for(size_t soft_stack);

/* Reads the process stack limit now. A process that will confine itself with seccomp calls this
 * first: getrlimit is not allowed afterwards, and js_limits_default() needs the value. */
void js_prime_stack_limit(void);

/* Returns limits with the secure defaults applied (stack cap from the process's RLIMIT_STACK). */
js_limits js_limits_default(void);

/* --- Pure validator (no engine): NULL / empty / size-cap checks. --- */
js_status js_validate_source(const char *src, size_t len, const js_limits *lim);

/* --- Sandbox lifecycle. --- */

/* Creates an isolated, hardened sandbox (memory/stack/time limits armed; no I/O
 * modules). lim == NULL => js_limits_default().
 * out == NULL => JS_ERR_NULL_ARG. Allocation failure => JS_ERR_OOM.
 * On JS_OK, *out must be released with js_context_free. */
js_status js_context_new(const js_limits *lim, js_context **out);

/* Idempotent; safe on NULL and safe to call twice. */
void js_context_free(js_context *ctx);

/* Replaces ctx's heap cap (the page worker raises it for a trusted host once the host is known).
 * bytes == 0 or ctx == NULL => JS_ERR_NULL_ARG: "no limit" stays unrepresentable. A cap below the
 * heap already in use only denies further growth. */
js_status js_set_memory_limit(js_context *ctx, size_t bytes);

/* --- Evaluation. --- */

/* Evaluates untrusted JS in the sandbox; captures the result (or exception) in
 * *res. No host I/O is ever performed.
 * Any NULL argument => JS_ERR_NULL_ARG.
 * On return, *res is populated and must be released with js_result_free. */
js_status js_eval(js_context *ctx, const char *src, size_t len, js_result *res);

/* As js_eval, but tags the source with `filename` so an exception's location
 * (res->file/line/col) and the engine's .stack carry a meaningful name instead
 * of the generic "<sandbox>". filename == NULL => "<sandbox>". The name is used
 * for diagnostics only; it grants the script no capability. */
js_status js_eval_named(js_context *ctx, const char *src, size_t len,
                        const char *filename, js_result *res);

/* js_eval_named whose first source line is `line` (< 1 => 1): an inline <script> is named
 * after its document and numbered by the document's lines, as a browser reports it. */
js_status js_eval_named_at(js_context *ctx, const char *src, size_t len,
                           const char *filename, int line, js_result *res);

/* --- ES modules (spec/js_sandbox.md 7b) --- */

#define JS_MODULE_MAX       4096                            /* modules per context */
#define JS_MODULE_BYTES_MAX ((size_t)(64u * 1024u * 1024u)) /* module source per context */

/* Resolves specifier against the importing module's base URL into out (absolute URL).
 * Returns 0, or -1 when it cannot be resolved (e.g. a bare specifier). */
typedef int (*js_module_resolve_fn)(void *host, const char *base, const char *specifier,
                                    char *out, size_t outsz);

/* Returns the module source at an absolute URL as an owned buffer (*len bytes), or
 * NULL when it cannot be loaded (policy refusal, network error, not JavaScript). */
typedef char *(*js_module_fetch_fn)(void *host, const char *url, size_t *len);

/* Installs the host every static import and dynamic import() goes through. host must
 * outlive ctx. NULL functions uninstall it (every import then fails). */
void js_set_module_host(js_context *ctx, js_module_resolve_fn resolve,
                        js_module_fetch_fn fetch, void *host);

/* Evaluates src as an ES module named name (also its import.meta.url), loading its
 * imports through the module host, then drains the job queue. A rejected evaluation
 * (a throw in any module, a failed load) => JS_ERR_RUNTIME with the message in res. */
js_status js_eval_module(js_context *ctx, const char *src, size_t len, const char *name,
                         js_result *res);

/* Convenience: new context, evaluate once, free the context. Same error codes
 * as js_eval. lim == NULL => defaults. */
js_status js_eval_once(const char *src, size_t len, const js_limits *lim, js_result *res);

/* Pure parser: extracts the throw site (file, line, column) from the FIRST frame
 * of a QuickJS .stack string. Recognised frame forms:
 *     at <name> (<file>:<line>:<col>)
 *     at <file>:<line>:<col>
 *     <name>@<file>:<line>:<col>      (Gecko shape, see JS_SetGeckoErrors)
 * Writes up to file_cap-1 bytes of <file> (NUL-terminated) into file_out and the
 * numbers into *line / *col (*col is 0 when the frame carries only a line). Returns
 * 1 when a line number was parsed, else 0 (file_out emptied, *line=*col=0). Tolerant
 * of NULL/garbage input. No I/O, no allocation, reentrant. */
int js_loc_from_stack(const char *stack, char *file_out, size_t file_cap,
                      int *line, int *col);

/* Starts one host task (an event, a message, a tick): JS the host enters without a deadline of
 * its own -- a listener, a custom-element reaction, an observer callback -- is interrupted once
 * it outlives the context's time budget (never under JS_DEFAULT_TIME_BUDGET). */
void js_task_begin(js_context *ctx);

/* How many tasks have begun: tells code of one task from code of the next. */
unsigned js_task_count(const js_context *ctx);

/* The page was held for ms by the user's tools: every armed deadline moves that much. */
void js_extend_deadline(js_context *ctx, unsigned long ms);

/* Called with every script the page runs (classic, module, inline) before it is compiled. NULL = none. */
typedef void (*js_source_fn)(void *opaque, const char *name, int line, const char *src, size_t len);
void js_set_source_hook(js_context *ctx, js_source_fn fn, void *opaque);

/* Adjusts the wall-clock budget armed on each subsequent js_eval. Used to enforce
 * a single page-wide budget across a sequence of evaluations (e.g. a page's inline
 * scripts run one by one): the caller lowers the budget to the time remaining before
 * each call, so isolating scripts into separate evals does not multiply the cap.
 * No-op on a NULL context. Does not affect an evaluation already in progress. */
void js_set_time_budget(js_context *ctx, uint64_t budget_ms);

/* Sampling profiler (FREEDOM_JS_PROFILE=2). Once enabled, the interrupt handler samples
 * the running JS stack at most once per JS_PROFILE_PERIOD_MS and counts the innermost two
 * frames. js_profile_report writes "<percent>% <frame> <- <caller>" lines, hottest first,
 * into out (NUL-terminated, truncated at cap); returns bytes written. Both are no-ops on a
 * NULL context; the table is fixed-size, so a hostile page cannot grow it. */
#define JS_PROFILE_PERIOD_MS 1
void   js_profile_enable(js_context *ctx);
size_t js_profile_report(js_context *ctx, char *out, size_t cap, size_t top_n);

/* Throw tracer: while enabled, EVERY thrown value -- caught or not -- is recorded as
 * "<message> @ <innermost frames>" with a hit count (devtools "log on exception"). A page that
 * fails silently (an exception swallowed by a try/catch, a rejected promise nobody awaits) shows
 * its real first failure here. js_throws_report writes "<n>x <message> @ <frames>" lines, most
 * frequent first. Fixed-size table (JS_THROW_SLOTS): a hostile page cannot grow it. */
#define JS_THROW_SLOTS 64
void   js_throws_enable(js_context *ctx);
size_t js_throws_report(js_context *ctx, char *out, size_t cap, size_t top_n);

/* Devtools for a TRUSTED page. js_devtools_enable turns the profiler and the throw tracer on when
 * the page loads (recording only; nothing is exposed to the page). js_devtools_expose defines the
 * non-enumerable globals __fbProfile() / __fbThrows() (report text) and is called only when the
 * Freebug REPL installs: its shim takes them once and deletes them from the global (like
 * __netLog), because the report carries real timings a page must never read. */
void      js_devtools_enable(js_context *ctx);
js_status js_devtools_expose(js_context *ctx);

/* Idempotent; safe on a zero-initialised struct and safe to call twice. */
void js_result_free(js_result *res);

/* Runs up to max_jobs pending microtasks/jobs (promise reactions queued by the last
 * eval), under the context's current time budget. Job exceptions (rejected promises
 * with no handler, etc.) are swallowed -- a job never aborts the caller. Returns the
 * number of jobs run. Needed because js_eval does not drain the queue itself, so
 * promise/.then/await continuations (e.g. from fetch) would otherwise never run.
 * No-op (returns 0) on a NULL context. */
int js_pump_jobs(js_context *ctx, int max_jobs);

/* Internal seam for binding layers (e.g. js_dom): the underlying engine context
 * as an opaque handle (so this header stays free of backend types), or NULL.
 * Valid only while ctx is alive. Binding modules are the intended consumers. */
void *js_context_raw(js_context *ctx);

/* Sets document.currentScript on the global object so external scripts can
 * read their own src / type / data-* attributes through getAttribute. The
 * script element is a fabricated plain object with {src, type, getAttribute}
 * that answers these three keys. Pass src=NULL for an inline script (no src
 * attribute). Call after the evaluation to restore currentScript to null. */
void js_set_current_script(js_context *ctx, const char *src, const char *type);

/* --- realms (spec/js_sandbox.md 7c) ---
 * Extra global environments on this context's runtime (same heap cap, time budget and
 * interrupt handler): the substrate for dedicated Workers. Defines the natives
 * __realmNew / __realmEval / __realmClone on the global object, for a trusted shim
 * to capture and delete. Realms are freed with the context. ctx NULL =>
 * JS_ERR_NULL_ARG; OOM => JS_ERR_OOM. */
#define JS_REALM_MAX 16

/* --- isolated worlds (spec/webext.md 6) ---
 * A world is a realm of this runtime for host code that must not share a global with the page:
 * its own built-ins and global scope, the page's global handed over once as `__page` (the first
 * program evaluated there takes and deletes it). Keyed by the caller, freed with the context.
 * js_world_prepare: takes the page's globals and prototypes as they are now, for every world opened
 * later (`__clean`, taken and deleted like `__page`): called before the page's scripts, a world
 * opened after them sees neither their variables nor their overrides. js_world_open calls it when
 * nobody did. 0, or -1 (NULL, OOM).
 * js_world_open: 1 = created now, 0 = it already existed, -1 = no room, OOM or NULL ctx.
 * js_world_eval: js_eval_named inside that world; an unknown key => JS_ERR_NULL_ARG. */
#define JS_WORLD_MAX 64
int js_world_prepare(js_context *ctx);
int js_world_open(js_context *ctx, uint32_t key);
/* js_world_share: defines, on the global of world `to`, a configurable property `name` holding the
 * global of world `from`. 0, or -1 (an unknown key, NULL, OOM). */
int js_world_share(js_context *ctx, uint32_t from, uint32_t to, const char *name);
js_status js_world_eval(js_context *ctx, uint32_t key, const char *src, size_t len,
                        const char *filename, js_result *res);

/* Unhandled promise rejections remembered per context between job checkpoints. */
#define JS_REJECT_MAX 64
js_status js_install_realms(js_context *ctx);

#endif /* FREEDOM_JS_SANDBOX_H */
