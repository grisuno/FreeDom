/* fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export under
 * the same metering and memory cap the worker uses (spec/js_wasm.md). */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "freedom_config.h"
#include "wamr_glue.h"
#include "wasm_c_api.h"

static wasm_engine_t *E;
static wasm_store_t *S;

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    if (S == NULL) { E = wg_engine_new(256u * 1024u * 1024u); wg_quiet(); S = wasm_store_new(E); }
    if (S == NULL || n > (1u << 20)) return 0;
    wasm_byte_vec_t bin;
    wasm_byte_vec_new(&bin, n, (const char *)d);
    (void)wasm_module_validate(S, &bin);
    wasm_module_t *m = wasm_module_new(S, &bin);
    wasm_byte_vec_delete(&bin);
    if (m == NULL) return 0;
    wasm_importtype_vec_t iv;
    wasm_module_imports(m, &iv);
    size_t ni = iv.num_elems;
    wasm_importtype_vec_delete(&iv);
    if (ni == 0) {
        InstantiationArgs ia = { 64u * 1024u, 0, 64 };   /* 4 MiB of linear memory */
        wasm_trap_t *trap = NULL;
        wasm_instance_t *in = wasm_instance_new_with_args_ex(S, m, NULL, &trap, &ia);
        if (trap != NULL) wasm_trap_delete(trap);
        if (in != NULL) {
            wasm_extern_vec_t ex;
            wasm_instance_exports(in, &ex);
            for (size_t i = 0; i < ex.num_elems && i < 8; ++i) {
                if (wasm_extern_kind(ex.data[i]) != WASM_EXTERN_FUNC) continue;   /* as_func does not check */
                wasm_func_t *f = wasm_extern_as_func(ex.data[i]);
                if (f == NULL || wasm_func_param_arity(f) != 0 || wasm_func_result_arity(f) > 4) continue;
                wasm_val_t rv[4];
                memset(rv, 0, sizeof rv);
                wasm_val_vec_t args = { 0, NULL, 0, sizeof(wasm_val_t), NULL };
                wasm_val_vec_t res = { wasm_func_result_arity(f), rv, wasm_func_result_arity(f), sizeof(wasm_val_t), NULL };
                (void)wg_set_budget(in, 200000);
                wasm_trap_t *t = wasm_func_call(f, &args, &res);
                if (t != NULL) wasm_trap_delete(t);
                uint8_t *base; size_t len;
                if (wg_memory(in, &base, &len) == 0 && len > 0 && base != NULL) { volatile uint8_t x = base[len - 1]; (void)x; }
            }
            wasm_extern_vec_delete(&ex);
            wasm_instance_delete(in);
        }
    }
    wasm_module_delete(m);
    return 0;
}
