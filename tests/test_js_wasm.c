/*
 * test_js_wasm -- CMocka suite for WebAssembly in the confined worker (spec/js_wasm.md). Every
 * module is hand-assembled; every case runs in a REAL sandboxed tab worker (seccomp W^X, Landlock).
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "tab.h"

#define HDR "0,97,115,109,1,0,0,0"
/* (func (export "add") (param i32 i32) (result i32) local.get 0 local.get 1 i32.add) */
#define WASM_ADD "[" HDR ",1,7,1,96,2,127,127,1,127,3,2,1,0,7,7,1,3,97,100,100,0,0,10,9,1,7,0,32,0,32,1,106,11]"
/* (import "env" "log" (func (param i32))) (func (export "run") (param i32) local.get 0 call 0) */
#define WASM_IMP "[" HDR ",1,5,1,96,1,127,0,2,11,1,3,101,110,118,3,108,111,103,0,0,3,2,1,0," \
                 "7,7,1,3,114,117,110,0,1,10,8,1,6,0,32,0,16,0,11]"
/* (memory (export "mem") 1 4) (func (export "grow") (result i32) i32.const 1 memory.grow)
 * (func (export "poke") i32.const 0 i32.const 42 i32.store) */
#define WASM_MEM "[" HDR ",1,8,2,96,0,1,127,96,0,0,3,3,2,0,1,5,4,1,1,1,4," \
                 "7,21,3,3,109,101,109,2,0,4,103,114,111,119,0,0,4,112,111,107,101,0,1," \
                 "10,18,2,6,0,65,1,64,0,11,9,0,65,0,65,42,54,2,0,11]"
/* (func (export "spin") loop br 0 end) */
#define WASM_SPIN "[" HDR ",1,4,1,96,0,0,3,2,1,0,7,8,1,4,115,112,105,110,0,0,10,9,1,7,0,3,64,12,0,11,11]"
/* (func (export "big") (param i64) (result i64) local.get 0 i64.const 1 i64.add) */
#define WASM_BIG "[" HDR ",1,6,1,96,1,126,1,126,3,2,1,0,7,7,1,3,98,105,103,0,0,10,9,1,7,0,32,0,66,1,124,11]"

static const char PAGE[] = "<html><body><p>w</p></body></html>";

static tab *open_page(int net) {
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, net);
    tab_page p;
    assert_int_equal(tab_load_full(t, PAGE, sizeof PAGE - 1, "https://w.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    return t;
}

static void expect(tab *t, const char *js, const char *want) {
    tab_eval_result e;
    assert_int_equal(tab_eval(t, js, strlen(js), &e), TAB_OK);
    if (e.value == NULL || strcmp(e.value, want) != 0)
        fail_msg("eval `%s`\n  got  %s\n  want %s", js, e.value ? e.value : "(null)", want);
    tab_eval_result_free(&e);
}

static void test_add_and_validate(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var b=new Uint8Array(" WASM_ADD ");"
              "[WebAssembly.validate(b), WebAssembly.validate(new Uint8Array([1,2,3])),"
              " new WebAssembly.Instance(new WebAssembly.Module(b)).exports.add(2,3),"
              " WebAssembly.Module.exports(new WebAssembly.Module(b))[0].kind].join()",
           "true,false,5,function");
    expect(t, "try{ new WebAssembly.Module(new Uint8Array([0,97,115,109,9,9])); 'no' }"
              "catch(e){ (e instanceof WebAssembly.CompileError)+' '+e.name }",
           "true CompileError");
    tab_close(t);
}

static void test_imports_and_errors(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var got=[]; var m=new WebAssembly.Module(new Uint8Array(" WASM_IMP "));"
              "var i=new WebAssembly.Instance(m,{env:{log:function(x){ got.push(x); }}});"
              "i.exports.run(7); i.exports.run(-1); got.join()",
           "7,-1");
    expect(t, "var i2=new WebAssembly.Instance(m,{env:{log:function(){ throw new Error('boom'); }}});"
              "try{ i2.exports.run(1); 'no' }catch(e){ e.message }",   /* the JS throw itself propagates */
           "boom");
    expect(t, "try{ new WebAssembly.Instance(m,{}); 'no' }catch(e){ e instanceof WebAssembly.LinkError }",
           "true");
    tab_close(t);
}

static void test_memory_aliases_and_detaches_on_grow(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var x=new WebAssembly.Instance(new WebAssembly.Module(new Uint8Array(" WASM_MEM "))).exports;"
              "var b0=x.mem.buffer; x.poke(); var v=new Uint32Array(b0)[0];"
              "var old=x.grow();"
              "[v, b0.byteLength, x.mem.buffer.byteLength, old, x.mem.grow(1), x.mem.buffer.byteLength,"
              " x.mem instanceof WebAssembly.Memory].join()",
           "42,0,131072,1,2,196608,true");
    tab_close(t);
}

/* new WebAssembly.Memory(descriptor) (JS API 5.2): a standalone memory with its buffer and grow;
 * a bad descriptor throws like a browser; the internal handle is not an enumerable key. */
static void test_standalone_memory(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var m=new WebAssembly.Memory({initial:2,maximum:3}); var b=m.buffer;"
              "new Uint8Array(b)[5]=7; var r=[b.byteLength, m.grow(1), m.buffer.byteLength, new Uint8Array(m.buffer)[5],"
              " m instanceof WebAssembly.Memory, Object.keys(m).length];"
              "try{ m.grow(1); r.push('nogrow'); }catch(e){ r.push(e instanceof RangeError); }"
              "try{ new WebAssembly.Memory({initial:3,maximum:2}); r.push('bad'); }catch(e){ r.push(e instanceof RangeError); }"
              "try{ WebAssembly.Memory({initial:1}); r.push('nonew'); }catch(e){ r.push(e instanceof TypeError); }"
              "try{ new WebAssembly.Memory({}); r.push('noinit'); }catch(e){ r.push(e instanceof TypeError); }"
              "r.push(new WebAssembly.Memory({initial:0}).buffer.byteLength); r.join()",
           "131072,2,196608,7,true,0,true,true,true,true,0");
    tab_close(t);
}

static void test_spin_is_bounded_and_i64(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var s=new WebAssembly.Instance(new WebAssembly.Module(new Uint8Array(" WASM_SPIN "))).exports;"
              "try{ s.spin(); 'no' }catch(e){ e instanceof WebAssembly.RuntimeError }",
           "true");
    expect(t, "String(new WebAssembly.Instance(new WebAssembly.Module(new Uint8Array(" WASM_BIG "))).exports.big(41n))",
           "42");
    tab_close(t);
}

static void test_promise_api(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "var r='pending'; WebAssembly.instantiate(new Uint8Array(" WASM_ADD ")).then(function(o){"
              " r=String(o.instance.exports.add(20,22))+' '+(o.module instanceof WebAssembly.Module); }); 'ok'",
           "ok");
    tab_page c;
    assert_int_equal(tab_tick(t, 1, &c), TAB_OK);
    tab_page_free(&c);
    expect(t, "r", "42 true");
    tab_close(t);
}

/* A few bytes declaring 2^32-1 functions made WAMR's loader ask for gigabytes (fuzz-wasm): the
 * budgeted allocator refuses, the module is a CompileError and the worker lives on. */
static void test_huge_declared_count_is_refused(void **state) {
    (void)state;
    tab *t = open_page(1);
    expect(t, "try{ new WebAssembly.Module(new Uint8Array([" HDR ",1,4,1,96,0,0,3,5,255,255,255,255,15])); 'no' }"
              "catch(e){ e instanceof WebAssembly.CompileError }",
           "true");
    expect(t, "new WebAssembly.Instance(new WebAssembly.Module(new Uint8Array(" WASM_ADD "))).exports.add(1,1)", "2");
    tab_close(t);
}

static void test_absent_for_untrusted(void **state) {
    (void)state;
    tab *t = open_page(0);
    expect(t, "typeof WebAssembly", "undefined");
    tab_close(t);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_add_and_validate),
        cmocka_unit_test(test_imports_and_errors),
        cmocka_unit_test(test_memory_aliases_and_detaches_on_grow),
        cmocka_unit_test(test_standalone_memory),
        cmocka_unit_test(test_spin_is_bounded_and_i64),
        cmocka_unit_test(test_promise_api),
        cmocka_unit_test(test_huge_declared_count_is_refused),
        cmocka_unit_test(test_absent_for_untrusted),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
