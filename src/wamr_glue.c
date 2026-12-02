/*
 * wamr_glue -- WAMR runtime services the wasm-c-api lacks (spec/js_wasm.md). Compiled with WAMR's
 * configuration (WAMR_CFLAGS); the only translation unit outside third_party that sees WAMR
 * internals.
 */
#include "wamr_glue.h"

#include <stdlib.h>
#include <string.h>

#include "wasm_c_api_internal.h"
#include "wasm_export.h"
#include "platform_api_vmcore.h"
#include "wasm_c_api.h"

static wasm_module_inst_t rt_of(struct wasm_instance_t *inst) {
    return (inst != NULL) ? (wasm_module_inst_t)inst->inst_comm_rt : NULL;
}

int wg_set_budget(struct wasm_instance_t *inst, int instructions) {
    wasm_module_inst_t mi = rt_of(inst);
    if (mi == NULL) return -1;
    wasm_exec_env_t env = wasm_runtime_get_exec_env_singleton(mi);
    if (env == NULL) return -1;
    wasm_runtime_set_instruction_count_limit(env, instructions);
    return 0;
}

int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size) {
    wasm_module_inst_t mi = rt_of(inst);
    if (mi == NULL || base == NULL || size == NULL) return -1;
    wasm_memory_inst_t m = wasm_runtime_get_default_memory(mi);
    if (m == NULL) return -1;
    uint64_t pages = wasm_memory_get_cur_page_count(m);
    uint64_t per = wasm_memory_get_bytes_per_page(m);
    if (per != 0 && pages > SIZE_MAX / per) return -1;
    *base = (uint8_t *)wasm_memory_get_base_address(m);
    *size = (size_t)(pages * per);
    return 0;
}

int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta) {
    wasm_module_inst_t mi = rt_of(inst);
    if (mi == NULL) return -1;
    wasm_memory_inst_t m = wasm_runtime_get_default_memory(mi);
    if (m == NULL) return -1;
    uint64_t before = wasm_memory_get_cur_page_count(m);
    if (delta == 0) return (int64_t)before;
    if (!wasm_runtime_enlarge_memory(mi, delta)) return -1;
    return (int64_t)before;
}

void wg_quiet(void) {
    wasm_runtime_set_log_level(WASM_LOG_LEVEL_FATAL);
}

void wg_prime_stack(void) {
    (void)os_thread_get_stack_boundary();
}

/* One engine per process (WAMR's design); the allocator's accounting is process-wide with it. Each
 * block carries its size in a 16-byte header (keeps malloc's alignment). */
static size_t g_budget, g_used;

#define WG_HDR 16u

static void *wg_malloc(unsigned int size) {
    if ((size_t)size > g_budget || g_used > g_budget - size) return NULL;
    unsigned char *p = (unsigned char *)malloc((size_t)size + WG_HDR);
    if (p == NULL) return NULL;
    memcpy(p, &(size_t){ size }, sizeof(size_t));
    g_used += size;
    return p + WG_HDR;
}

static void wg_free(void *ptr) {
    if (ptr == NULL) return;
    unsigned char *p = (unsigned char *)ptr - WG_HDR;
    size_t n;
    memcpy(&n, p, sizeof n);
    g_used -= (n <= g_used) ? n : g_used;
    free(p);
}

static void *wg_realloc(void *ptr, unsigned int size) {
    if (ptr == NULL) return wg_malloc(size);
    unsigned char *p = (unsigned char *)ptr - WG_HDR;
    size_t old;
    memcpy(&old, p, sizeof old);
    if ((size_t)size > old && ((size_t)size - old > g_budget || g_used > g_budget - ((size_t)size - old)))
        return NULL;
    unsigned char *q = (unsigned char *)realloc(p, (size_t)size + WG_HDR);
    if (q == NULL) return NULL;
    memcpy(q, &(size_t){ size }, sizeof(size_t));
    g_used = g_used - old + size;
    return q + WG_HDR;
}

struct wasm_engine_t *wg_engine_new(size_t budget) {
    g_budget = budget;
    MemAllocOption opt;
    memset(&opt, 0, sizeof opt);
    opt.allocator.malloc_func = (void *)wg_malloc;
    opt.allocator.realloc_func = (void *)wg_realloc;
    opt.allocator.free_func = (void *)wg_free;
    return wasm_engine_new_with_args(Alloc_With_Allocator, &opt);
}

size_t wg_heap_used(void) { return g_used; }
