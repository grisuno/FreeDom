# Subsystem: tests (page 9 of 15)
Previous: [KB_tests_p8.md](KB_tests_p8.md)

## tests/test_js_members.c
- Doc: What the interfaces declare (spec/js_idl.md, spec/js_web.md 13-14), through a real worker.
- Layer: testing
- Language: c
- Symbols:
  - `eval` (function, line 19) `static void eval(const char *js, const char *expected)`
  - `setup` (function, line 28) `static int setup(void **state)`
  - `teardown` (function, line 36) `static int teardown(void **state)`
  - `test_singletons_own_nothing` (function, line 38) `static void test_singletons_own_nothing(void **state)`
  - `eval` (function, line 40) `eval("[crypto,screen,performance,performance.timing,screen.orientation,navigator].map(function(o)`
  - `test_declared_on_the_prototype` (function, line 49) `static void test_declared_on_the_prototype(void **state)`
  - `eval` (function, line 51) `eval("['text','stream','arrayBuffer','size'].every(function(k)`
  - `eval` (function, line 52) `eval("Object.getOwnPropertyNames(Blob.prototype).some(function(k)`
  - `test_svg_attributes` (function, line 58) `static void test_svg_attributes(void **state)`
  - `test_legacy_members` (function, line 70) `static void test_legacy_members(void **state)`
  - `main` (function, line 79) `int main(int argc, char **argv)`
- Depends on: `include/tab.h`

## tests/test_js_native.c
- Doc: test_gecko_errors: The engine reports errors the way the claimed browser's engine (SpiderMonkey)...
- Layer: testing
- Language: c
- Symbols:
  - `fixture` (struct, line 29)
  - `K` (class, line 338)
  - `K` (class, line 338)
  - `setup` (function, line 36) `static int setup(void **state)`
  - `teardown` (function, line 50) `static int teardown(void **state)`
  - `test_gecko_errors` (function, line 74) `static void test_gecko_errors(void **state)`
  - `EXPECT` (function, line 77) `EXPECT(f, "(function probe()`
  - `EXPECT` (function, line 80) `EXPECT(f, "(function()`
  - `EXPECT` (function, line 97) `EXPECT(f, "(function pg()`
  - `EXPECT` (function, line 131) `EXPECT(f, "(function()`
  - `test_host_keys_hidden` (function, line 136) `static void test_host_keys_hidden(void **state)`
  - `EXPECT` (function, line 138) `EXPECT(f, "Object.getOwnPropertyNames(window).filter(function(k)`
  - `EXPECT` (function, line 139) `EXPECT(f, "Object.keys(window).filter(function(k)`
  - `test_firefox_small_fields` (function, line 158) `static void test_firefox_small_fields(void **state)`
  - `test_idl_lengths` (function, line 174) `static void test_idl_lengths(void **state)`
  - `test_engine_tells` (function, line 189) `static void test_engine_tells(void **state)`
  - `test_interface_inheritance_is_firefox` (function, line 204) `static void test_interface_inheritance_is_firefox(void **state)`
  - `test_element_interfaces_exist` (function, line 221) `static void test_element_interfaces_exist(void **state)`
  - `test_document_members_dispatch_on_receiver` (function, line 240) `static void test_document_members_dispatch_on_receiver(void **state)`
  - `test_event_target_is_shared` (function, line 252) `static void test_event_target_is_shared(void **state)`
  - `EXPECT` (function, line 254) `EXPECT(f, "(function()`
  - `EXPECT` (function, line 259) `EXPECT(f, "(function()`
  - `test_null_and_idempotent` (function, line 269) `static void test_null_and_idempotent(void **state)`
  - `test_members_live_on_their_interface` (function, line 278) `static void test_members_live_on_their_interface(void **state)`
  - `EXPECT` (function, line 280) `EXPECT(f, "(function()`
  - `EXPECT` (function, line 285) `EXPECT(f, "(function()`
  - `EXPECT` (function, line 294) `EXPECT(f, "(function()`
  - `test_host_functions_look_native` (function, line 302) `static void test_host_functions_look_native(void **state)`
  - `test_no_global_leaks_source` (function, line 318) `static void test_no_global_leaks_source(void **state)`
  - `EXPECT` (function, line 320) `EXPECT(f,
        "(function()`
  - `test_page_functions_keep_source` (function, line 332) `static void test_page_functions_keep_source(void **state)`
  - `EXPECT` (function, line 334) `EXPECT(f, "function page(a)`
  - `EXPECT` (function, line 335) `EXPECT(f, "(function()`
  - `EXPECT` (function, line 340) `EXPECT(f, "window.mine=function()`
  - `EXPECT` (function, line 342) `EXPECT(f, "'['+mine.name+']'+mine.toString()", "[]function()`
  - `test_names` (function, line 348) `static void test_names(void **state)`
  - `test_interface_tags` (function, line 355) `static void test_interface_tags(void **state)`
  - `test_singleton_interfaces` (function, line 375) `static void test_singleton_interfaces(void **state)`
  - `test_navigator_shape` (function, line 383) `static void test_navigator_shape(void **state)`
  - `EXPECT` (function, line 386) `EXPECT(f, "['userAgent','webdriver','languages','plugins','platform','hardwareConcurrency']"
    ...`
  - `test_firefox_plugins` (function, line 399) `static void test_firefox_plugins(void **state)`
  - `EXPECT` (function, line 402) `EXPECT(f, "Array.prototype.map.call(navigator.plugins,function(p)`
  - `EXPECT` (function, line 406) `EXPECT(f, "Array.prototype.map.call(navigator.mimeTypes,function(m)`
  - `test_css_supports` (function, line 412) `static void test_css_supports(void **state)`
  - `test_document_shape` (function, line 423) `static void test_document_shape(void **state)`
  - `EXPECT` (function, line 425) `EXPECT(f, "Object.getOwnPropertyNames(document).filter(function(k)`
  - `EXPECT` (function, line 427) `EXPECT(f, "['getElementById','querySelector','querySelectorAll','getElementsByTagName','getElemen...`
  - `test_function_constructor_is_one_function` (function, line 447) `static void test_function_constructor_is_one_function(void **state)`
  - `EXPECT` (function, line 453) `EXPECT(f, "[Function('a','b','return a+b')(1,2),Function('a=function()`
  - `test_regexp_statics` (function, line 458) `static void test_regexp_statics(void **state)`
  - `EXPECT` (function, line 465) `EXPECT(f, "'a1b2'.replace(/([a-z])(\\d)/g,function()`
  - `EXPECT` (function, line 469) `EXPECT(f, "(function()`
  - `main` (function, line 474) `int main(void)`
  - `EXPECT` (macro, line 61) `#define EXPECT(f, src, expected)`
  - `NATIVE` (macro, line 70) `#define NATIVE(n)`
- Depends on: `include/dom.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_env.h`, `include/js_native.h`, `include/js_sandbox.h`

## tests/test_js_navigation.c
- Doc: window.navigation (spec/js_navigation.md) through a real worker.
- Layer: testing
- Language: c
- Symbols:
  - `expect_eval` (function, line 12) `static void expect_eval(tab *t, const char *js, const char *expected)`
  - `page` (function, line 27) `static tab *page(void)`
  - `node` (function, line 36) `static dom_node_id node(tab *t, const char *js)`
  - `test_surface` (function, line 44) `static void test_surface(void **state)`
  - `expect_eval` (function, line 50) `expect_eval(t, "Navigation.prototype.navigate.toString()", "function navigate()`
  - `test_push_state_is_seen_and_can_be_refused` (function, line 57) `static void test_push_state_is_seen_and_can_be_refused(void **state)`
  - `expect_eval` (function, line 65) `expect_eval(t, "navigation.onnavigate=function(e)`
  - `test_navigate_intercepted` (function, line 70) `static void test_navigate_intercepted(void **state)`
  - `expect_eval` (function, line 80) `expect_eval(t, "navigation.onnavigate=function(e)`
  - `test_limits` (function, line 89) `static void test_limits(void **state)`
  - `expect_eval` (function, line 98) `expect_eval(t, "navigation.onnavigate=function(e)`
  - `test_links_and_back` (function, line 103) `static void test_links_and_back(void **state)`
  - `expect_eval` (function, line 107) `expect_eval(t, "navigation.onnavigate=function(e)`
  - `main` (function, line 133) `int main(int argc, char **argv)`
- Depends on: `include/tab.h`

## tests/test_js_policy.c
- Doc: test_trusted_requires_both_signals: Hito 28: a host is TRUSTED (full author CSS + images, on top...
- Layer: testing
- Language: c
- Symbols:
  - `test_enabled_fail_closed_on_bad_mode` (function, line 31) `static void test_enabled_fail_closed_on_bad_mode(void **state)`
  - `test_mode_from_str` (function, line 36) `static void test_mode_from_str(void **state)`
  - `test_mode_str_roundtrip` (function, line 53) `static void test_mode_str_roundtrip(void **state)`
  - `test_trusted_requires_both_signals` (function, line 68) `static void test_trusted_requires_both_signals(void **state)`
  - `main` (function, line 89) `int main(void)`
- Depends on: `include/js_policy.h`

## tests/test_js_reflect.c
- Doc: test_js_reflect -- spec/js_reflect.md: each row is one page expression and the answer Firefox...
- Layer: testing
- Language: c
- Symbols:
  - `fixture` (struct, line 31)
  - `row` (struct, line 63)
  - `setup` (function, line 33) `static int setup(void **state)`
  - `teardown` (function, line 54) `static int teardown(void **state)`
  - `check` (function, line 65) `static void check(void **state, const row *rows, size_t n)`
  - `test_host_bridge_names` (function, line 89) `static void test_host_bridge_names(void **state)`
  - `test_event_model` (function, line 103) `static void test_event_model(void **state)`
  - `test_idl_members` (function, line 133) `static void test_idl_members(void **state)`
  - `test_document_all` (function, line 163) `static void test_document_all(void **state)`
  - `test_node_constants` (function, line 189) `static void test_node_constants(void **state)`
  - `test_namespaced_attributes` (function, line 199) `static void test_namespaced_attributes(void **state)`
  - `test_reflection` (function, line 212) `static void test_reflection(void **state)`
  - `test_tables` (function, line 240) `static void test_tables(void **state)`
  - `test_dialog` (function, line 252) `static void test_dialog(void **state)`
  - `test_forms` (function, line 260) `static void test_forms(void **state)`
  - `test_sheet_internals_fragments` (function, line 272) `static void test_sheet_internals_fragments(void **state)`
  - `test_document` (function, line 301) `static void test_document(void **state)`
  - `test_url_classes` (function, line 316) `static void test_url_classes(void **state)`
  - `test_navigator` (function, line 334) `static void test_navigator(void **state)`
  - `main` (function, line 345) `int main(void)`
  - `CHECK` (macro, line 187) `#define CHECK(rows)`
- Depends on: `include/dom.h`, `include/html_parse.h`, `include/js_dom.h`, `include/js_native.h`, `include/js_reflect.h`, `include/js_sandbox.h`, `include/url.h`

## tests/test_js_sandbox.c
- Doc: test_limits_default_heap_holds_real_bundles: A real site bundle (YouTube: ~1.2 MB of minified...
- Layer: testing
- Language: c
- Symbols:
  - `mod_host` (struct, line 516)
  - `fetches` (type_alias, line 515) `typedef struct mod_host { int fetches;`
  - `test_limits_default_heap_holds_real_bundles` (function, line 37) `static void test_limits_default_heap_holds_real_bundles(void **state)`
  - `test_validate_rejects_null` (function, line 55) `static void test_validate_rejects_null(void **state)`
  - `test_validate_rejects_empty` (function, line 60) `static void test_validate_rejects_empty(void **state)`
  - `test_validate_rejects_oversize` (function, line 65) `static void test_validate_rejects_oversize(void **state)`
  - `test_validate_accepts_within_cap` (function, line 72) `static void test_validate_accepts_within_cap(void **state)`
  - `test_context_new_and_free` (function, line 79) `static void test_context_new_and_free(void **state)`
  - `test_context_new_null_out` (function, line 87) `static void test_context_new_null_out(void **state)`
  - `test_eval_arithmetic` (function, line 94) `static void test_eval_arithmetic(void **state)`
  - `test_eval_string_concat` (function, line 108) `static void test_eval_string_concat(void **state)`
  - `test_eval_syntax_error` (function, line 120) `static void test_eval_syntax_error(void **state)`
  - `test_eval_runtime_exception` (function, line 129) `static void test_eval_runtime_exception(void **state)`
  - `test_no_io_globals` (function, line 143) `static void test_no_io_globals(void **state)`
  - `test_filesystem_access_is_reference_error` (function, line 156) `static void test_filesystem_access_is_reference_error(void **state)`
  - `test_infinite_loop_times_out` (function, line 169) `static void test_infinite_loop_times_out(void **state)`
  - `assert_int_equal` (function, line 175) `assert_int_equal(js_eval_once("while(true)`
  - `test_array_functions_time_out` (function, line 180) `static void test_array_functions_time_out(void **state)`
  - `test_set_time_budget_applies` (function, line 204) `static void test_set_time_budget_applies(void **state)`
  - `assert_int_equal` (function, line 212) `assert_int_equal(js_eval(ctx, "while(true)`
  - `test_profiler_names_the_hot_function` (function, line 223) `static void test_profiler_names_the_hot_function(void **state)`
  - `test_throw_tracer_records_caught_exceptions` (function, line 257) `static void test_throw_tracer_records_caught_exceptions(void **state)`
  - `test_memory_limit_is_enforced` (function, line 288) `static void test_memory_limit_is_enforced(void **state)`
  - `test_memory_limit_can_be_raised` (function, line 304) `static void test_memory_limit_can_be_raised(void **state)`
  - `test_stack_limit_follows_process_stack` (function, line 323) `static void test_stack_limit_follows_process_stack(void **state)`
  - `test_deep_recursion_runs_and_runaway_is_caught` (function, line 336) `static void test_deep_recursion_runs_and_runaway_is_caught(void **state)`
  - `test_result_free_on_zeroed` (function, line 354) `static void test_result_free_on_zeroed(void **state)`
  - `test_context_free_null_and_double` (function, line 363) `static void test_context_free_null_and_double(void **state)`
  - `test_eval_null_args` (function, line 371) `static void test_eval_null_args(void **state)`
  - `test_loc_parses_named_frame` (function, line 385) `static void test_loc_parses_named_frame(void **state)`
  - `test_loc_parses_gecko_frame` (function, line 396) `static void test_loc_parses_gecko_frame(void **state)`
  - `test_loc_parses_bare_frame` (function, line 410) `static void test_loc_parses_bare_frame(void **state)`
  - `test_loc_file_may_contain_colons` (function, line 419) `static void test_loc_file_may_contain_colons(void **state)`
  - `test_loc_line_only_sets_col_zero` (function, line 430) `static void test_loc_line_only_sets_col_zero(void **state)`
  - `test_loc_truncates_to_cap` (function, line 439) `static void test_loc_truncates_to_cap(void **state)`
  - `test_loc_rejects_garbage_and_null` (function, line 447) `static void test_loc_rejects_garbage_and_null(void **state)`
  - `test_eval_named_captures_location` (function, line 462) `static void test_eval_named_captures_location(void **state)`
  - `test_eval_named_null_filename_defaults` (function, line 483) `static void test_eval_named_null_filename_defaults(void **state)`
  - `test_eval_thrown_primitive_has_no_location` (function, line 498) `static void test_eval_thrown_primitive_has_no_location(void **state)`
  - `mh_resolve` (function, line 518) `static int mh_resolve(void *host, const char *base, const char *spec, char *out, size_t outsz)`
  - `mh_fetch` (function, line 539) `static char *mh_fetch(void *host, const char *url, size_t *len)`
  - `test_module_imports_resolve_and_run` (function, line 563) `static void test_module_imports_resolve_and_run(void **state)`
  - `test_module_errors_are_reported` (function, line 584) `static void test_module_errors_are_reported(void **state)`
  - `test_dynamic_import_of_long_data_url` (function, line 638) `static void test_dynamic_import_of_long_data_url(void **state)`
  - `test_module_without_host_cannot_import` (function, line 664) `static void test_module_without_host_cannot_import(void **state)`
  - `self_fetch` (function, line 686) `static char *self_fetch(void *host, const char *url, size_t *len)`
  - `test_module_self_await_teardown` (function, line 696) `static void test_module_self_await_teardown(void **state)`
  - `realm_expect` (function, line 725) `static void realm_expect(js_context *ctx, const char *src, const char *want)`
  - `test_realms_isolate_and_clone` (function, line 733) `static void test_realms_isolate_and_clone(void **state)`
  - `test_realm_shares_time_budget` (function, line 758) `static void test_realm_shares_time_budget(void **state)`
  - `main` (function, line 772) `int main(void)`
- Depends on: `include/js_sandbox.h`

## tests/test_js_wasm.c
- Doc: test_standalone_memory: new WebAssembly.Memory(descriptor) (JS API 5.2): a standalone memory...
- Layer: testing
- Language: c
- Symbols:
  - `open_page` (function, line 34) `static tab *open_page(int net)`
  - `expect` (function, line 44) `static void expect(tab *t, const char *js, const char *want)`
  - `test_add_and_validate` (function, line 52) `static void test_add_and_validate(void **state)`
  - `test_imports_and_errors` (function, line 66) `static void test_imports_and_errors(void **state)`
  - `test_memory_aliases_and_detaches_on_grow` (function, line 81) `static void test_memory_aliases_and_detaches_on_grow(void **state)`
  - `test_standalone_memory` (function, line 95) `static void test_standalone_memory(void **state)`
  - `test_spin_is_bounded_and_i64` (function, line 110) `static void test_spin_is_bounded_and_i64(void **state)`
  - `test_promise_api` (function, line 121) `static void test_promise_api(void **state)`
  - `test_huge_declared_count_is_refused` (function, line 136) `static void test_huge_declared_count_is_refused(void **state)`
  - `test_absent_for_untrusted` (function, line 146) `static void test_absent_for_untrusted(void **state)`
  - `main` (function, line 153) `int main(int argc, char **argv)`
  - `HDR` (macro, line 16) `#define HDR`
  - `WASM_ADD` (macro, line 18) `#define WASM_ADD`
  - `WASM_IMP` (macro, line 20) `#define WASM_IMP`
  - `WASM_MEM` (macro, line 24) `#define WASM_MEM`
  - `WASM_SPIN` (macro, line 28) `#define WASM_SPIN`
  - `WASM_BIG` (macro, line 30) `#define WASM_BIG`
- Depends on: `include/tab.h`

## tests/test_js_web.c
- Doc: test_body: tab *t = *state; expect(t, "var out=''; async function rt(f){ var src=new Blob(['hola...
- Layer: testing
- Language: c
- Symbols:
  - `no_net` (function, line 24) `static int no_net(void *ctx, const char *method, const char *url, const char *body, size_t blen,
...`
  - `setup` (function, line 34) `static int setup(void **state)`
  - `teardown` (function, line 47) `static int teardown(void **state)`
  - `expect` (function, line 49) `static void expect(tab *t, const char *js, const char *want)`
  - `ticks` (function, line 59) `static void ticks(tab *t, int n)`
  - `test_no_leftovers` (function, line 69) `static void test_no_leftovers(void **state)`
  - `test_popover` (function, line 77) `static void test_popover(void **state)`
  - `test_dialog` (function, line 88) `static void test_dialog(void **state)`
  - `test_animation` (function, line 95) `static void test_animation(void **state)`
  - `test_performance` (function, line 106) `static void test_performance(void **state)`
  - `test_svg` (function, line 116) `static void test_svg(void **state)`
  - `test_xpath` (function, line 127) `static void test_xpath(void **state)`
  - `test_compression` (function, line 137) `static void test_compression(void **state)`
  - `test_body` (function, line 152) `static void test_body(void **state)`
  - `test_url_pattern` (function, line 164) `static void test_url_pattern(void **state)`
  - `test_refusals` (function, line 181) `static void test_refusals(void **state)`
  - `test_scheduler` (function, line 191) `static void test_scheduler(void **state)`
  - `test_dom_members` (function, line 203) `static void test_dom_members(void **state)`
  - `test_set_html` (function, line 216) `static void test_set_html(void **state)`
  - `main` (function, line 221) `int main(int argc, char **argv)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `T` (macro, line 223) `#define T(f)`
- Depends on: `include/tab.h`

## tests/test_json_lite.c
- Doc: test_large_and_iteration: } static void test_null_safety(void **state) { (void)state...
- Layer: testing
- Language: c
- Symbols:
  - `test_scalars_and_containers` (function, line 17) `static void test_scalars_and_containers(void **state)`
  - `test_string_escapes` (function, line 38) `static void test_string_escapes(void **state)`
  - `test_rejects_malformed` (function, line 49) `static void test_rejects_malformed(void **state)`
  - `test_comments_flag` (function, line 57) `static void test_comments_flag(void **state)`
  - `test_write_is_canonical_and_js_safe` (function, line 78) `static void test_write_is_canonical_and_js_safe(void **state)`
  - `test_null_safety` (function, line 94) `static void test_null_safety(void **state)`
  - `test_large_and_iteration` (function, line 106) `static void test_large_and_iteration(void **state)`
  - `main` (function, line 125) `int main(void)`
- Depends on: `include/json_lite.h`

## tests/test_line_break.c
- Doc: soft wrap opportunities against what Firefox does (spec/line_break.md).
- Layer: testing
- Language: c
- Symbols:
  - `put_utf8` (function, line 13) `static size_t put_utf8(char *o, unsigned c)`
  - `mark` (function, line 26) `static void mark(const char *s, size_t n, int keep_all, char *out)`
  - `test_agrees_with_firefox` (function, line 41) `static void test_agrees_with_firefox(void **st)`
  - `check` (function, line 69) `static void check(const char *s, int keep_all, const char *want)`
  - `test_words` (function, line 75) `static void test_words(void **st)`
  - `test_between_runs` (function, line 84) `static void test_between_runs(void **st)`
  - `test_last_and_soft_hyphen` (function, line 94) `static void test_last_and_soft_hyphen(void **st)`
  - `test_malformed_utf8_ends` (function, line 102) `static void test_malformed_utf8_ends(void **st)`
  - `main` (function, line 117) `int main(void)`
- Depends on: `include/line_break.h`

## tests/test_link_nav.c
- Doc: test_resolve_long_bundle_target: Modern bundle URLs exceed the old 4096 target cap (google's xjs...
- Layer: testing
- Language: c
- Symbols:
  - `test_null_out` (function, line 24) `static void test_null_out(void **state)`
  - `test_null_href_blocked` (function, line 29) `static void test_null_href_blocked(void **state)`
  - `test_fragment_is_same_document` (function, line 37) `static void test_fragment_is_same_document(void **state)`
  - `test_https_absolute` (function, line 49) `static void test_https_absolute(void **state)`
  - `test_https_relative` (function, line 57) `static void test_https_relative(void **state)`
  - `test_https_absolute_path_and_parent` (function, line 65) `static void test_https_absolute_path_and_parent(void **state)`
  - `test_https_blocks_downgrade_and_schemes` (function, line 76) `static void test_https_blocks_downgrade_and_schemes(void **state)`
  - `test_https_scheme_relative` (function, line 91) `static void test_https_scheme_relative(void **state)`
  - `test_resolve_long_bundle_target` (function, line 101) `static void test_resolve_long_bundle_target(void **state)`
  - `test_href_cleaning` (function, line 114) `static void test_href_cleaning(void **state)`
  - `test_file_relative` (function, line 125) `static void test_file_relative(void **state)`
  - `test_file_parent` (function, line 133) `static void test_file_parent(void **state)`
  - `test_file_absolute_path` (function, line 141) `static void test_file_absolute_path(void **state)`
  - `test_file_drops_fragment` (function, line 149) `static void test_file_drops_fragment(void **state)`
  - `test_file_base_to_https` (function, line 157) `static void test_file_base_to_https(void **state)`
  - `test_file_base_blocks_schemes_and_scheme_relative` (function, line 165) `static void test_file_base_blocks_schemes_and_scheme_relative(void **state)`
  - `test_no_base` (function, line 179) `static void test_no_base(void **state)`
  - `test_overflow_blocked` (function, line 195) `static void test_overflow_blocked(void **state)`
  - `test_block_reasons` (function, line 207) `static void test_block_reasons(void **state)`
  - `test_block_reason_text` (function, line 234) `static void test_block_reason_text(void **state)`
  - `test_fragment_capture` (function, line 244) `static void test_fragment_capture(void **state)`
  - `main` (function, line 273) `int main(void)`
- Depends on: `include/link_nav.h`

## tests/test_link_preview.c
- Doc: Suite for link_preview (spec/link_preview.md).
- Layer: testing
- Language: c
- Symbols:
  - `assert_clean` (function, line 11) `static void assert_clean(const lp_preview *p)`
  - `host_is` (function, line 21) `static void host_is(const lp_preview *p, const char *host)`
  - `test_null_out` (function, line 26) `static void test_null_out(void **state)`
  - `test_relative_resolves_to_absolute` (function, line 31) `static void test_relative_resolves_to_absolute(void **state)`
  - `test_userinfo_and_port_not_host` (function, line 42) `static void test_userinfo_and_port_not_host(void **state)`
  - `test_javascript_blocked` (function, line 52) `static void test_javascript_blocked(void **state)`
  - `test_downgrade_blocked` (function, line 63) `static void test_downgrade_blocked(void **state)`
  - `test_bidi_and_controls_escaped` (function, line 71) `static void test_bidi_and_controls_escaped(void **state)`
  - `test_fragment_same_document` (function, line 84) `static void test_fragment_same_document(void **state)`
  - `test_local_file` (function, line 97) `static void test_local_file(void **state)`
  - `test_long_path_keeps_host` (function, line 106) `static void test_long_path_keeps_host(void **state)`
  - `test_long_blocked_bounded` (function, line 124) `static void test_long_blocked_bounded(void **state)`
  - `main` (function, line 139) `int main(void)`
- Depends on: `include/link_preview.h`

## tests/test_link_sheets.c
- Doc: test_link_sheets -- spec/link_sheets.md.
- Layer: testing
- Language: c
- Symbols:
  - `test_classify` (function, line 11) `static void test_classify(void **state)`
  - `test_tree_order_and_stale_reply` (function, line 27) `static void test_tree_order_and_stale_reply(void **state)`
  - `test_kinds_failures_bounds` (function, line 72) `static void test_kinds_failures_bounds(void **state)`
  - `test_source_and_replace` (function, line 103) `static void test_source_and_replace(void **state)`
  - `main` (function, line 125) `int main(void)`
- Depends on: `include/link_sheets.h`

## tests/test_load_status.c
- Doc: Suite for load_status (spec/load_status.md).
- Layer: testing
- Language: c
- Symbols:
  - `test_never_goes_back` (function, line 11) `static void test_never_goes_back(void **s)`
  - `test_each_navigation_starts_over` (function, line 27) `static void test_each_navigation_starts_over(void **s)`
  - `test_end_fills_and_fades` (function, line 34) `static void test_end_fills_and_fades(void **s)`
  - `test_unknown_or_false_totals` (function, line 49) `static void test_unknown_or_false_totals(void **s)`
  - `test_text` (function, line 59) `static void test_text(void **s)`
  - `main` (function, line 82) `int main(void)`
- Depends on: `include/load_status.h`

## tests/test_local_store.c
- Layer: testing
- Language: c
- Symbols:
  - `roundtrip_raw` (function, line 30) `static void roundtrip_raw(ls_aead aead)`
  - `test_roundtrip_aes` (function, line 48) `static void test_roundtrip_aes(void **s)`
  - `test_roundtrip_chacha` (function, line 49) `static void test_roundtrip_chacha(void **s)`
  - `test_empty_plaintext` (function, line 53) `static void test_empty_plaintext(void **s)`
  - `test_wrong_key` (function, line 67) `static void test_wrong_key(void **s)`
  - `tamper_at` (function, line 85) `static void tamper_at(size_t off)`
  - `test_tamper_ciphertext` (function, line 99) `static void test_tamper_ciphertext(void **s)`
  - `test_tamper_tag` (function, line 100) `static void test_tamper_tag(void **s)`
  - `test_tamper_nonce` (function, line 101) `static void test_tamper_nonce(void **s)`
  - `test_tamper_salt` (function, line 102) `static void test_tamper_salt(void **s)`
  - `test_tamper_aead_id` (function, line 103) `static void test_tamper_aead_id(void **s)`
  - `test_nondeterministic` (function, line 107) `static void test_nondeterministic(void **s)`
  - `test_passphrase_roundtrip` (function, line 121) `static void test_passphrase_roundtrip(void **s)`
  - `test_derive_key` (function, line 149) `static void test_derive_key(void **s)`
  - `test_format_errors` (function, line 166) `static void test_format_errors(void **s)`
  - `test_null_and_limits` (function, line 181) `static void test_null_and_limits(void **s)`
  - `main` (function, line 193) `int main(void)`
  - `local_store` (function, line 2) `* TDD suite for local_store (Hito 5 - Zero Knowledge: encrypted local state). * * RED state until src/local_store.c...`
- Depends on: `include/local_store.h`

## tests/test_mask_cache.c
- Layer: testing
- Language: c
- Symbols:
  - `key_of` (function, line 11) `static mkc_key key_of(int w, int h, double sigma)`
  - `test_empty_misses` (function, line 16) `static void test_empty_misses(void **state)`
  - `test_put_then_get_same_buffer` (function, line 28) `static void test_put_then_get_same_buffer(void **state)`
  - `test_any_field_differs_misses` (function, line 46) `static void test_any_field_differs_misses(void **state)`
  - `test_lru_eviction_by_bytes` (function, line 65) `static void test_lru_eviction_by_bytes(void **state)`
  - `test_entry_cap` (function, line 81) `static void test_entry_cap(void **state)`
  - `test_over_budget_and_invalid_fail_closed` (function, line 97) `static void test_over_budget_and_invalid_fail_closed(void **state)`
  - `test_replace_keeps_one_entry` (function, line 119) `static void test_replace_keeps_one_entry(void **state)`
  - `test_clear_and_null_safety` (function, line 133) `static void test_clear_and_null_safety(void **state)`
  - `main` (function, line 158) `int main(void)`
- Depends on: `include/mask_cache.h`

## tests/test_media_convert.c
- Doc: test_media_convert -- spec/media_convert.md.
- Layer: testing
- Language: c
- Symbols:
  - `gray_frame` (function, line 15) `static AVFrame *gray_frame(int w, int h, int fmt, int luma)`
  - `canary_buf` (function, line 27) `static uint8_t *canary_buf(size_t n)`
  - `assert_canary` (function, line 34) `static void assert_canary(const uint8_t *b, size_t n)`
  - `test_no_write_past_buffer` (function, line 39) `static void test_no_write_past_buffer(void **state)`
  - `test_frame_geometry_change` (function, line 57) `static void test_frame_geometry_change(void **state)`
  - `test_video_rejects` (function, line 76) `static void test_video_rejects(void **state)`
  - `pcm_frame` (function, line 89) `static AVFrame *pcm_frame(int ch, int n, float v)`
  - `s16` (function, line 100) `static int16_t s16(const uint8_t *b, int i)`
  - `test_audio_fewer_channels_is_silence` (function, line 104) `static void test_audio_fewer_channels_is_silence(void **state)`
  - `test_audio_hostile_samples` (function, line 118) `static void test_audio_hostile_samples(void **state)`
  - `main` (function, line 136) `int main(void)`
  - `CANARY` (macro, line 13) `#define CANARY`
- Depends on: `include/media_convert.h`

## tests/test_media_decoder.c
- Doc: test_pacer_paces_by_pts_delta: #include "media_decoder.h" /* First frame anchors the epoch and...
- Layer: testing
- Language: c
- Symbols:
  - `test_pacer_paces_by_pts_delta` (function, line 28) `static void test_pacer_paces_by_pts_delta(void **state)`
  - `test_pacer_backwards_pts_reanchors` (function, line 40) `static void test_pacer_backwards_pts_reanchors(void **state)`
  - `test_pacer_lag_reanchors` (function, line 52) `static void test_pacer_lag_reanchors(void **state)`
  - `test_pacer_hostile_pts_bounded` (function, line 69) `static void test_pacer_hostile_pts_bounded(void **state)`
  - `test_pacer_null_safe` (function, line 84) `static void test_pacer_null_safe(void **state)`
  - `main` (function, line 89) `int main(void)`
- Depends on: `include/media_decoder.h`

## tests/test_media_frames.c
- Doc: test_media_frames -- spec/media_frames.md.
- Layer: testing
- Language: c
- Symbols:
  - `mem` (struct, line 70)
  - `px` (function, line 20) `static uint8_t *px(uint32_t w, uint32_t h, uint8_t v)`
  - `test_admit_push_at` (function, line 26) `static void test_admit_push_at(void **state)`
  - `test_byte_budget_and_count` (function, line 53) `static void test_byte_budget_and_count(void **state)`
  - `mem_wr` (function, line 71) `static int mem_wr(void *c, void *buf, size_t n)`
  - `mem_rd` (function, line 81) `static int mem_rd(void *c, void *buf, size_t n)`
  - `test_wire_roundtrip_and_hostile` (function, line 87) `static void test_wire_roundtrip_and_hostile(void **state)`
  - `test_pcm_wire` (function, line 120) `static void test_pcm_wire(void **state)`
  - `test_decode_real_wav` (function, line 148) `static void test_decode_real_wav(void **state)`
  - `test_decode_real_mp4` (function, line 165) `static void test_decode_real_mp4(void **state)`
  - `status_field` (function, line 186) `static int status_field(pid_t pid, const char *key)`
  - `test_decoder_process_is_confined` (function, line 199) `static void test_decoder_process_is_confined(void **state)`
  - `rd_n` (function, line 219) `static int rd_n(int fd, void *b, size_t n)`
  - `test_confined_decoder_decodes_ts` (function, line 227) `static void test_confined_decoder_decodes_ts(void **state)`
  - `main` (function, line 277) `int main(int argc, char **argv)`
  - `_DEFAULT_SOURCE` (macro, line 2) `#define _DEFAULT_SOURCE`
- Depends on: `include/media_decoder.h`, `include/media_frames.h`, `include/media_pcm.h`, `tests/tiny_mp4.h`, `tests/tiny_ts.h`

## tests/test_media_probe.c
- Doc: make_mp4: #include <cmocka.h> #include "media_probe.h" static size_t put32(uint8_t *p, uint32_t...
- Layer: testing
- Language: c
- Symbols:
  - `put32` (function, line 14) `static size_t put32(uint8_t *p, uint32_t v)`
  - `box` (function, line 15) `static size_t box(uint8_t *p, const char *type, const uint8_t *payload, size_t n)`
  - `make_mp4` (function, line 23) `static size_t make_mp4(uint8_t *out, int v1, uint32_t w, uint32_t h, const char *handler)`
  - `test_mp4_v0_and_v1` (function, line 53) `static void test_mp4_v0_and_v1(void **state)`
  - `test_mp4_hostile_sizes` (function, line 76) `static void test_mp4_hostile_sizes(void **state)`
  - `ebml` (function, line 91) `static size_t ebml(uint8_t *p, uint32_t id, const uint8_t *payload, size_t n)`
  - `test_webm` (function, line 103) `static void test_webm(void **state)`
  - `length_of` (function, line 143) `static double length_of(const uint8_t *d, size_t n)`
  - `test_sound_files` (function, line 152) `static void test_sound_files(void **state)`
  - `test_not_media` (function, line 195) `static void test_not_media(void **state)`
  - `main` (function, line 204) `int main(void)`
- Depends on: `include/media_probe.h`

## tests/test_motion.c
- Doc: show: cmo_css c = { 0 }; char o[CMO_LISTS][CMO_TEXT]; if (animation != NULL) {...
- Layer: testing
- Language: c
- Symbols:
  - `opacity` (function, line 16) `static cmo_vals opacity(double v)`
  - `css` (function, line 22) `static cmo_css css(const char *animation, const char *transition)`
  - `show` (function, line 37) `static void show(mo_state *s, double now, const char *animation, const char *transition, double b...`
  - `at` (function, line 53) `static double at(mo_state *s, double now, int *moving)`
  - `log_ev` (function, line 60) `static void log_ev(void *user, int32_t node, int ev, int anim, uint32_t what, double after, doubl...`
  - `test_animation_over_time` (function, line 69) `static void test_animation_over_time(void **state)`
  - `test_animation_keeps_its_place` (function, line 98) `static void test_animation_keeps_its_place(void **state)`
  - `test_transition_and_reversal` (function, line 117) `static void test_transition_and_reversal(void **state)`
  - `test_events` (function, line 137) `static void test_events(void **state)`
  - `test_null_and_unknown` (function, line 164) `static void test_null_and_unknown(void **state)`
  - `main` (function, line 177) `int main(void)`
- Depends on: `include/motion.h`


Next: [KB_tests_p10.md](KB_tests_p10.md)
