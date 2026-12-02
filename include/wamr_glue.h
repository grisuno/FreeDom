#ifndef FREEDOM_WAMR_GLUE_H
#define FREEDOM_WAMR_GLUE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * wamr_glue -- the few WAMR runtime services the wasm-c-api does not expose, compiled with WAMR's
 * own configuration so js_wasm.c never includes WAMR internals (spec/js_wasm.md). Every function
 * takes the opaque wasm_instance_t of the C API.
 */

struct wasm_instance_t;
struct wasm_engine_t;

/* WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a 40-byte module can
 * declare counts that make the loader ask for gigabytes -- found by fuzz-wasm). Over budget an
 * allocation fails and WAMR rejects the module cleanly. Linear memory is bounded separately
 * (max_memory_pages). NULL when the engine cannot start. */
struct wasm_engine_t *wg_engine_new(size_t budget);

/* Bytes currently allocated through the budgeted allocator (tests). */
size_t wg_heap_used(void);

/* Sets the instruction budget of the instance's next call (metering). 0 / -1. */
int wg_set_budget(struct wasm_instance_t *inst, int instructions);

/* Base address and byte size of the instance's default memory; 0 when it has one, -1 otherwise.
 * The base may move after any growth: callers re-read it at every JS<->wasm transition. */
int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size);

/* Grows the default memory by delta pages. Returns the previous page count, or -1 (over the
 * maximum, out of memory, no memory). */
int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta);

/* Computes and caches this thread's stack boundary for WAMR's stack-overflow check. Must run in the
 * worker BEFORE seccomp: the probe reads /proc/self/maps and calls getrlimit. */
void wg_prime_stack(void);

/* Silences WAMR's own logging (it prints to stdout): errors reach the page as exceptions. */
void wg_quiet(void);

#endif /* FREEDOM_WAMR_GLUE_H */
