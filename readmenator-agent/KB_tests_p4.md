# Subsystem: tests (page 4 of 12)
Previous: [KB_tests_p3.md](KB_tests_p3.md)

## tests/test_dom.c
- Doc: setup_doc: #include "dom.h" #include "html_parse.h" static const char HTML[] = "<!DOCTYPE...
- Layer: testing
- Language: c
- Symbols:
  - `setup_doc` (function, line 37) `static int setup_doc(void **state)`
  - `teardown_doc` (function, line 50) `static int teardown_doc(void **state)`
  - `test_build_null_args` (function, line 65) `static void test_build_null_args(void **state)`
  - `test_free_null_and_double` (function, line 75) `static void test_free_null_and_double(void **state)`
  - `test_node_count` (function, line 86) `static void test_node_count(void **state)`
  - `test_get_by_id` (function, line 93) `static void test_get_by_id(void **state)`
  - `test_get_by_id_absent` (function, line 107) `static void test_get_by_id_absent(void **state)`
  - `test_by_class` (function, line 114) `static void test_by_class(void **state)`
  - `test_by_tag` (function, line 123) `static void test_by_tag(void **state)`
  - `test_by_tag_results_in_document_order` (function, line 132) `static void test_by_tag_results_in_document_order(void **state)`
  - `test_document_order` (function, line 142) `static void test_document_order(void **state)`
  - `test_navigation` (function, line 156) `static void test_navigation(void **state)`
  - `test_attributes` (function, line 176) `static void test_attributes(void **state)`
  - `test_text_content_read` (function, line 190) `static void test_text_content_read(void **state)`
  - `test_set_text_content_changes_tree` (function, line 201) `static void test_set_text_content_changes_tree(void **state)`
  - `test_set_text_content_empty_clears` (function, line 219) `static void test_set_text_content_empty_clears(void **state)`
  - `test_set_text_content_invalid_node` (function, line 229) `static void test_set_text_content_invalid_node(void **state)`
  - `test_set_and_get_document_title` (function, line 234) `static void test_set_and_get_document_title(void **state)`
  - `test_create_and_append` (function, line 246) `static void test_create_and_append(void **state)`
  - `test_append_rejects_cycle` (function, line 264) `static void test_append_rejects_cycle(void **state)`
  - `test_remove_child` (function, line 274) `static void test_remove_child(void **state)`
  - `test_set_attribute_reindexes_id` (function, line 286) `static void test_set_attribute_reindexes_id(void **state)`
  - `test_remove_attribute` (function, line 299) `static void test_remove_attribute(void **state)`
  - `test_set_inner_html` (function, line 316) `static void test_set_inner_html(void **state)`
  - `test_construction_invalid_args` (function, line 332) `static void test_construction_invalid_args(void **state)`
  - `test_get_inner_html` (function, line 340) `static void test_get_inner_html(void **state)`
  - `test_attr_selector_behind_a_long_attribute` (function, line 395) `static void test_attr_selector_behind_a_long_attribute(void **state)`
  - `test_query_selector_scope` (function, line 477) `static void test_query_selector_scope(void **state)`
  - `test_query_selector_type_class_id` (function, line 501) `static void test_query_selector_type_class_id(void **state)`
  - `test_query_selector_all_counts` (function, line 515) `static void test_query_selector_all_counts(void **state)`
  - `test_query_selector_combinators` (function, line 526) `static void test_query_selector_combinators(void **state)`
  - `rule` (function, line 543) `* silently drops the whole rule (fail closed), so the title read black-on-teal
 * instead of the ...`
  - `test_query_selector_nth_and_structural` (function, line 573) `static void test_query_selector_nth_and_structural(void **state)`
  - `test_query_selector_scope_is_descendants_only` (function, line 586) `static void test_query_selector_scope_is_descendants_only(void **state)`
  - `test_matches_and_closest` (function, line 598) `static void test_matches_and_closest(void **state)`
  - `test_query_selector_fail_closed` (function, line 611) `static void test_query_selector_fail_closed(void **state)`
  - `test_insert_before` (function, line 631) `static void test_insert_before(void **state)`
  - `test_clone_node` (function, line 663) `static void test_clone_node(void **state)`
  - `test_take_template_content` (function, line 748) `static void test_take_template_content(void **state)`
  - `test_move_children` (function, line 778) `static void test_move_children(void **state)`
  - `test_mutation_count` (function, line 821) `static void test_mutation_count(void **state)`
  - `test_char_nodes` (function, line 853) `static void test_char_nodes(void **state)`
  - `test_qs_subject_prefilter_is_exact` (function, line 902) `static void test_qs_subject_prefilter_is_exact(void **state)`
  - `test_get_element_by_id_ignores_detached_nodes` (function, line 928) `static void test_get_element_by_id_ignores_detached_nodes(void **state)`
  - `test_has_pseudo_class` (function, line 962) `static void test_has_pseudo_class(void **state)`
  - `main` (function, line 1016) `int main(void)`
  - `_POSIX_C_SOURCE` (macro, line 1) `#define _POSIX_C_SOURCE`
  - `DOC` (macro, line 60) `#define DOC(state)`
  - `IDX` (macro, line 61) `#define IDX(state)`
- Depends on: `include/dom.h`, `include/html_parse.h`

## tests/test_dom_debug.c
- Doc: build: #include "dom_debug.h" #include "page_view.h" #include "render_doc.h" #include...
- Layer: testing
- Language: c
- Symbols:
  - `caps_css_on` (function, line 29) `static rdp_caps caps_css_on(void)`
  - `build` (function, line 36) `static rd_doc *build(pv_view *v, rdp_caps caps)`
  - `test_null_doc_is_empty_header` (function, line 45) `static void test_null_doc_is_empty_header(void **state)`
  - `test_heading_paragraph_link` (function, line 59) `static void test_heading_paragraph_link(void **state)`
  - `test_grid_container_annotation` (function, line 92) `static void test_grid_container_annotation(void **state)`
  - `test_box_tree_width_cap` (function, line 116) `static void test_box_tree_width_cap(void **state)`
  - `test_visibility_overflow_cursor_and_text_wrap` (function, line 154) `static void test_visibility_overflow_cursor_and_text_wrap(void **state)`
  - `test_no_box_tree_without_css` (function, line 197) `static void test_no_box_tree_without_css(void **state)`
  - `test_truncation_no_overflow` (function, line 217) `static void test_truncation_no_overflow(void **state)`
  - `test_control_bytes_kept_on_one_line` (function, line 245) `static void test_control_bytes_kept_on_one_line(void **state)`
  - `main` (function, line 269) `int main(void)`
- Depends on: `include/box_style.h`, `include/css.h`, `include/dom_debug.h`, `include/flex_layout.h`, `include/page_view.h`, `include/render_doc.h`, `include/render_policy.h`

## tests/test_download.c
- Doc: test_text_documents: assert_int_equal(dl_should_download(NULL, NULL), 0);          /* missing...
- Layer: testing
- Language: c
- Symbols:
  - `builder` (function, line 8) `* builder (join, separator rejection, overflow, NULL), and the size cap.
 */

#include <setjmp.h>...`
  - `test_should_renderable_types` (function, line 32) `static void test_should_renderable_types(void **state)`
  - `test_should_binary_types` (function, line 43) `static void test_should_binary_types(void **state)`
  - `test_text_documents` (function, line 53) `static void test_text_documents(void **state)`
  - `test_image_documents` (function, line 80) `static void test_image_documents(void **state)`
  - `test_original_round_trips` (function, line 105) `static void test_original_round_trips(void **state)`
  - `test_ext_known_types` (function, line 133) `static void test_ext_known_types(void **state)`
  - `test_ext_unknown_type` (function, line 144) `static void test_ext_unknown_type(void **state)`
  - `test_pick_from_disposition_quoted` (function, line 153) `static void test_pick_from_disposition_quoted(void **state)`
  - `test_pick_from_disposition_ext_form` (function, line 162) `static void test_pick_from_disposition_ext_form(void **state)`
  - `test_pick_from_url_segment` (function, line 172) `static void test_pick_from_url_segment(void **state)`
  - `test_pick_appends_extension_when_missing` (function, line 180) `static void test_pick_appends_extension_when_missing(void **state)`
  - `test_pick_keeps_existing_extension` (function, line 189) `static void test_pick_keeps_existing_extension(void **state)`
  - `test_pick_traversal_contained` (function, line 198) `static void test_pick_traversal_contained(void **state)`
  - `test_pick_fallback_when_empty` (function, line 210) `static void test_pick_fallback_when_empty(void **state)`
  - `test_pick_null_out` (function, line 222) `static void test_pick_null_out(void **state)`
  - `test_pick_overflow_fails_closed` (function, line 229) `static void test_pick_overflow_fails_closed(void **state)`
  - `test_build_path_basic` (function, line 239) `static void test_build_path_basic(void **state)`
  - `test_build_path_trailing_slash` (function, line 246) `static void test_build_path_trailing_slash(void **state)`
  - `test_build_path_rejects_separator_in_name` (function, line 253) `static void test_build_path_rejects_separator_in_name(void **state)`
  - `test_build_path_overflow` (function, line 260) `static void test_build_path_overflow(void **state)`
  - `test_build_path_null_args` (function, line 267) `static void test_build_path_null_args(void **state)`
  - `test_check_size` (function, line 278) `static void test_check_size(void **state)`
  - `main` (function, line 285) `int main(void)`
- Depends on: `include/download.h`

## tests/test_exact_key.c
- Layer: testing
- Language: c
- Symbols:
  - `test_same_puts_equal` (function, line 11) `static void test_same_puts_equal(void **state)`
  - `test_byte_or_length_differs` (function, line 28) `static void test_byte_or_length_differs(void **state)`
  - `test_growth_across_many_puts` (function, line 48) `static void test_growth_across_many_puts(void **state)`
  - `test_bad_never_equal` (function, line 67) `static void test_bad_never_equal(void **state)`
  - `test_swap_and_null_safety` (function, line 94) `static void test_swap_and_null_safety(void **state)`
  - `main` (function, line 123) `int main(void)`
- Depends on: `include/exact_key.h`

## tests/test_ext_action.c
- Doc: Suite for ext_action (spec/ext_action.md).
- Layer: testing
- Language: c
- Symbols:
  - `from` (function, line 12) `static xc_action *from(const char *manifest)`
  - `run` (function, line 22) `static const char *run(xc_action *a, const char *what, const char *args)`
  - `look` (function, line 40) `static xc_view look(const xc_action *a, uint32_t tab)`
  - `test_manifest` (function, line 45) `static void test_manifest(void **state)`
  - `test_levels` (function, line 70) `static void test_levels(void **state)`
  - `test_load_keeps_what_is_new` (function, line 96) `static void test_load_keeps_what_is_new(void **state)`
  - `test_popup_and_enabled` (function, line 117) `static void test_popup_and_enabled(void **state)`
  - `test_colors` (function, line 140) `static void test_colors(void **state)`
  - `test_icon` (function, line 157) `static void test_icon(void **state)`
  - `test_refusals_and_bounds` (function, line 183) `static void test_refusals_and_bounds(void **state)`
  - `main` (function, line 215) `int main(void)`
  - `SAYS` (macro, line 36) `#define SAYS(what, args, answer)`
  - `DOES` (macro, line 37) `#define DOES(what, args)`
  - `NO` (macro, line 38) `#define NO(what, args)`
  - `MANIFEST` (macro, line 42) `#define MANIFEST`
- Depends on: `include/ext_action.h`

## tests/test_ext_api.c
- Doc: call: #include <string.h> #include <cmocka.h> #include "ext_api.h" static const char MANIFEST[]...
- Layer: testing
- Language: c
- Symbols:
  - `call` (function, line 24) `static const char *call(xa_state *s, const char *c)`
  - `fresh` (function, line 33) `static xa_state *fresh(void)`
  - `test_storage` (function, line 41) `static void test_storage(void **state)`
  - `test_permissions_and_rulesets` (function, line 75) `static void test_permissions_and_rulesets(void **state)`
  - `test_registered_content_scripts` (function, line 145) `static void test_registered_content_scripts(void **state)`
  - `test_wire` (function, line 180) `static void test_wire(void **state)`
  - `test_inject` (function, line 222) `static void test_inject(void **state)`
  - `test_inject_permission` (function, line 303) `static void test_inject_permission(void **state)`
  - `changes` (function, line 341) `static const char *changes(xa_state *s, const char *c, int *bg_only)`
  - `test_storage_changes` (function, line 351) `static void test_storage_changes(void **state)`
  - `test_active_tab` (function, line 398) `static void test_active_tab(void **state)`
  - `test_tab_actions` (function, line 427) `static void test_tab_actions(void **state)`
  - `test_tabs` (function, line 472) `static void test_tabs(void **state)`
  - `events` (function, line 524) `static const char *events(xa_state *s, uint16_t ext)`
  - `test_tab_events` (function, line 545) `static void test_tab_events(void **state)`
  - `test_storage_persist` (function, line 623) `static void test_storage_persist(void **state)`
  - `test_started_once_per_version` (function, line 668) `static void test_started_once_per_version(void **state)`
  - `badge` (function, line 696) `static const char *badge(const xa_state *s, uint32_t tab)`
  - `test_action` (function, line 703) `static void test_action(void **state)`
  - `main` (function, line 736) `int main(void)`
  - `STARTS` (macro, line 543) `#define STARTS(got, want)`
- Depends on: `include/ext_api.h`

## tests/test_ext_host.c
- Doc: test_blocking_background_page: static wr_verdict ask(xh_group *g, const char *url, char *to...
- Layer: testing
- Language: c
- Symbols:
  - `job` (struct, line 47)
  - `wfile` (function, line 21) `static void wfile(const char *dir, const char *name, const char *text)`
  - `new_ext` (function, line 30) `static char *new_ext(const char *root, const char *id, const char *perms, const char *bg, char d[...`
  - `ask` (function, line 42) `static wr_verdict ask(xh_group *g, const char *url, char *to, size_t cap, uint16_t *ext)`
  - `ask_thread` (function, line 48) `static void *ask_thread(void *a)`
  - `test_blocking_background_page` (function, line 56) `static void test_blocking_background_page(void **state)`
  - `test_header_events` (function, line 108) `static void test_header_events(void **state)`
  - `wfile` (function, line 122) `wfile(d, "bg.js", "browser.webRequest.onBeforeSendHeaders.addListener(function(q)`
  - `gate_thread` (function, line 145) `static void *gate_thread(void *a)`
  - `test_gate_releases_waiters` (function, line 154) `static void test_gate_releases_waiters(void **state)`
  - `wfile` (function, line 159) `wfile(d, "bg.js", "browser.webRequest.onBeforeRequest.addListener(function(q)`
  - `test_storage_structured_clone` (function, line 184) `static void test_storage_structured_clone(void **state)`
  - `wfile` (function, line 189) `wfile(d, "bg.js",
          "(async function()`
  - `test_background_hears_tabs` (function, line 233) `static void test_background_hears_tabs(void **state)`
  - `wfile` (function, line 243) `wfile(sub, "index.js",
          "browser.runtime.onInstalled.addListener(function(d)`
  - `main` (function, line 301) `int main(int argc, char **argv)`
  - `_GNU_SOURCE` (macro, line 1) `#define _GNU_SOURCE`
  - `BLOCK` (macro, line 40) `#define BLOCK`
- Depends on: `include/ext_api.h`, `include/ext_host.h`, `include/req_meta.h`, `include/tab.h`

## tests/test_ext_inject.c
- Doc: test_invalid_json_is_an_error: assert_int_equal(ans(t, id, 7, 3, "1null", &d), -1);    /*...
- Layer: testing
- Language: c
- Symbols:
  - `ans` (function, line 13) `static int ans(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *b, xj_done *o)`
  - `test_gathers_in_order` (function, line 17) `static void test_gathers_in_order(void **state)`
  - `test_invalid_json_is_an_error` (function, line 40) `static void test_invalid_json_is_an_error(void **state)`
  - `test_gone` (function, line 58) `static void test_gone(void **state)`
  - `test_bounds_and_parse` (function, line 85) `static void test_bounds_and_parse(void **state)`
  - `main` (function, line 104) `int main(void)`
- Depends on: `include/ext_inject.h`

## tests/test_ext_install.c
- Layer: testing
- Language: c
- Symbols:
  - `zb` (struct, line 17)
  - `put16` (function, line 19) `static void put16(uint8_t *p, unsigned v)`
  - `put32` (function, line 20) `static void put32(uint8_t *p, uint32_t v)`
  - `app` (function, line 22) `static void app(zb *z, const void *d, size_t n)`
  - `add` (function, line 28) `static void add(zb *z, const char *name, const char *data)`
  - `finish` (function, line 48) `static void finish(zb *z)`
  - `pkg1` (function, line 58) `static zb pkg1(const char *manifest)`
  - `test_xpi_with_gecko_id` (function, line 65) `static void test_xpi_with_gecko_id(void **state)`
  - `test_crx_v3_with_localized_name` (function, line 81) `static void test_crx_v3_with_localized_name(void **state)`
  - `test_zip_without_manifest` (function, line 102) `static void test_zip_without_manifest(void **state)`
  - `test_truncated_crx_and_garbage` (function, line 115) `static void test_truncated_crx_and_garbage(void **state)`
  - `test_hostile_id_cannot_choose_a_path` (function, line 126) `static void test_hostile_id_cannot_choose_a_path(void **state)`
  - `test_control_characters_stripped_from_name` (function, line 140) `static void test_control_characters_stripped_from_name(void **state)`
  - `test_long_permissions_truncate` (function, line 149) `static void test_long_permissions_truncate(void **state)`
  - `test_offer` (function, line 165) `static void test_offer(void **state)`
  - `main` (function, line 176) `int main(void)`
- Depends on: `include/ext_install.h`

## tests/test_ext_menu.c
- Doc: Suite for ext_menu (spec/ext_menu.md).
- Layer: testing
- Language: c
- Symbols:
  - `run` (function, line 11) `static const char *run(xu_menu *m, char op, const char *json)`
  - `seen` (function, line 26) `static const char *seen(const xu_menu *m, xu_ctx c)`
  - `test_contexts` (function, line 44) `static void test_contexts(void **state)`
  - `assert_string_equal` (function, line 52) `assert_string_equal(seen(m, (xu_ctx)`
  - `assert_string_equal` (function, line 54) `assert_string_equal(seen(m, (xu_ctx)`
  - `assert_string_equal` (function, line 55) `assert_string_equal(seen(m, (xu_ctx)`
  - `assert_string_equal` (function, line 56) `assert_string_equal(seen(m, (xu_ctx)`
  - `assert_string_equal` (function, line 57) `assert_string_equal(seen(m, (xu_ctx)`
  - `test_click_on_a_parent` (function, line 62) `static void test_click_on_a_parent(void **state)`
  - `assert_null` (function, line 67) `assert_null(xu_click(m, "\"q\"", &(xu_ctx)`
  - `assert_string_equal` (function, line 68) `assert_string_equal(seen(m, (xu_ctx)`
  - `test_ids` (function, line 75) `static void test_ids(void **state)`
  - `assert_string_equal` (function, line 84) `assert_string_equal(seen(m, (xu_ctx)`
  - `test_patterns_and_flags` (function, line 88) `static void test_patterns_and_flags(void **state)`
  - `test_tree_and_separators` (function, line 109) `static void test_tree_and_separators(void **state)`
  - `test_choices_and_info` (function, line 144) `static void test_choices_and_info(void **state)`
  - `test_errors_change_nothing` (function, line 163) `static void test_errors_change_nothing(void **state)`
  - `assert_string_equal` (function, line 176) `assert_string_equal(seen(m, (xu_ctx)`
  - `assert_int_equal` (function, line 180) `assert_int_equal(xu_rows(NULL, &(xu_ctx)`
  - `main` (function, line 184) `int main(void)`
  - `OK` (macro, line 22) `#define OK(op, json)`
  - `NO` (macro, line 23) `#define NO(op, json)`
  - `PAGE` (macro, line 42) `#define PAGE`
- Depends on: `include/ext_menu.h`

## tests/test_ext_msg.c
- Doc: win: /* a tab that owes an answer goes away: the bg hears "x" assert_int_equal(xm_from_bg(&x, 2...
- Layer: testing
- Language: c
- Symbols:
  - `test_parse_and_format` (function, line 13) `static void test_parse_and_format(void **state)`
  - `test_router` (function, line 40) `static void test_router(void **state)`
  - `test_capacity` (function, line 77) `static void test_capacity(void **state)`
  - `test_round_trips` (function, line 91) `static void test_round_trips(void **state)`
  - `win` (function, line 154) `static void win(xm_router *x, uint32_t uid, uint16_t ext, const char *m, xm_delivery *d, int want)`
  - `test_bg_ports` (function, line 160) `static void test_bg_ports(void **state)`
  - `test_ports` (function, line 233) `static void test_ports(void **state)`
  - `main` (function, line 323) `int main(void)`
- Depends on: `include/ext_msg.h`

## tests/test_ext_persist.c
- Doc: only_file: static int setup(void **state) { (void)state; strcpy(g_dir...
- Layer: testing
- Language: c
- Symbols:
  - `setup` (function, line 21) `static int setup(void **state)`
  - `teardown` (function, line 27) `static int teardown(void **state)`
  - `only_file` (function, line 35) `static void only_file(char *out, size_t cap)`
  - `test_round_trip_and_names` (function, line 51) `static void test_round_trip_and_names(void **state)`
  - `test_tampered` (function, line 94) `static void test_tampered(void **state)`
  - `main` (function, line 115) `int main(void)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
- Depends on: `include/ext_persist.h`

## tests/test_fb_cmdline.c
- Layer: testing
- Language: c
- Symbols:
  - `test_history_walks_and_restores_the_draft` (function, line 11) `static void test_history_walks_and_restores_the_draft(void **state)`
  - `test_history_is_bounded_and_push_returns_to_live` (function, line 31) `static void test_history_is_bounded_and_push_returns_to_live(void **state)`
  - `test_complete_split` (function, line 50) `static void test_complete_split(void **state)`
  - `test_names_expr_quotes_the_base` (function, line 69) `static void test_names_expr_quotes_the_base(void **state)`
  - `test_pick_common_prefix_and_list` (function, line 79) `static void test_pick_common_prefix_and_list(void **state)`
  - `test_filter` (function, line 98) `static void test_filter(void **state)`
  - `main` (function, line 117) `int main(void)`
- Depends on: `include/fb_cmdline.h`, `include/freebug.h`

## tests/test_fb_panes.c
- Doc: test_net_pane_shows_timing_and_headers: assert_int_equal(fbp_expr(FBP_CONSOLE, "", 0, out...
- Layer: testing
- Language: c
- Symbols:
  - `test_labels_and_names` (function, line 9) `static void test_labels_and_names(void **state)`
  - `test_wrap_is_cyclic_and_total` (function, line 28) `static void test_wrap_is_cyclic_and_total(void **state)`
  - `test_hit_test_inverts_the_layout` (function, line 38) `static void test_hit_test_inverts_the_layout(void **state)`
  - `test_quote_escapes_and_fails_closed` (function, line 57) `static void test_quote_escapes_and_fails_closed(void **state)`
  - `test_expr_per_tab` (function, line 83) `static void test_expr_per_tab(void **state)`
  - `assert_true` (function, line 91) `assert_true(strncmp(out, "(function(q)`
  - `test_net_pane_shows_timing_and_headers` (function, line 100) `static void test_net_pane_shows_timing_and_headers(void **state)`
  - `test_profile_and_throws_tabs` (function, line 112) `static void test_profile_and_throws_tabs(void **state)`
  - `test_dom_and_storage_tabs` (function, line 127) `static void test_dom_and_storage_tabs(void **state)`
  - `test_expr_selector_cannot_escape_the_literal` (function, line 144) `static void test_expr_selector_cannot_escape_the_literal(void **state)`
  - `main` (function, line 167) `int main(void)`
- Depends on: `include/fb_panes.h`

## tests/test_find_text.c
- Doc: Suite for find_text (spec/find_text.md).
- Layer: testing
- Language: c
- Symbols:
  - `run` (function, line 10) `static size_t run(const ft_piece *p, size_t n, const char *q, ft_match *m, size_t cap,
          ...`
  - `test_across_gap` (function, line 19) `static void test_across_gap(void **state)`
  - `test_across_pieces_without_gap` (function, line 31) `static void test_across_pieces_without_gap(void **state)`
  - `test_diacritics_and_case` (function, line 42) `static void test_diacritics_and_case(void **state)`
  - `test_whitespace_runs` (function, line 58) `static void test_whitespace_runs(void **state)`
  - `test_non_overlapping_and_cap` (function, line 71) `static void test_non_overlapping_and_cap(void **state)`
  - `test_match_never_starts_on_space` (function, line 83) `static void test_match_never_starts_on_space(void **state)`
  - `test_invalid_utf8_bounded` (function, line 91) `static void test_invalid_utf8_bounded(void **state)`
  - `test_spans` (function, line 101) `static void test_spans(void **state)`
  - `test_step` (function, line 120) `static void test_step(void **state)`
  - `test_rejects_bad_input` (function, line 130) `static void test_rejects_bad_input(void **state)`
  - `main` (function, line 144) `int main(void)`
- Depends on: `include/find_text.h`

## tests/test_flex_layout.c
- Doc: test_grid_column_count_for_column_flow: Given `grid-auto-flow: column` with no explicit rows...
- Layer: testing
- Language: c
- Symbols:
  - `assert_item` (function, line 26) `static void assert_item(fx_result r, double pos, double size)`
  - `test_grow_equal` (function, line 31) `static void test_grow_equal(void **state)`
  - `test_grow_weighted` (function, line 40) `static void test_grow_weighted(void **state)`
  - `test_shrink_equal` (function, line 49) `static void test_shrink_equal(void **state)`
  - `test_shrink_with_min_clamp` (function, line 58) `static void test_shrink_with_min_clamp(void **state)`
  - `test_gap_start` (function, line 68) `static void test_gap_start(void **state)`
  - `test_justify_center` (function, line 77) `static void test_justify_center(void **state)`
  - `test_justify_end` (function, line 86) `static void test_justify_end(void **state)`
  - `test_justify_space_between` (function, line 95) `static void test_justify_space_between(void **state)`
  - `test_justify_space_around` (function, line 104) `static void test_justify_space_around(void **state)`
  - `test_justify_space_evenly` (function, line 113) `static void test_justify_space_evenly(void **state)`
  - `test_space_between_single_item_is_start` (function, line 123) `static void test_space_between_single_item_is_start(void **state)`
  - `test_negative_fields_clamped` (function, line 131) `static void test_negative_fields_clamped(void **state)`
  - `test_grid_column_count_for_column_flow` (function, line 145) `static void test_grid_column_count_for_column_flow(void **state)`
  - `test_autofill_count` (function, line 158) `static void test_autofill_count(void **state)`
  - `test_flex_zero_items_is_noop` (function, line 168) `static void test_flex_zero_items_is_noop(void **state)`
  - `test_flex_errors` (function, line 173) `static void test_flex_errors(void **state)`
  - `test_grid_columns` (function, line 185) `static void test_grid_columns(void **state)`
  - `test_grid_columns_too_narrow_clamps_to_zero` (function, line 197) `static void test_grid_columns_too_narrow_clamps_to_zero(void **state)`
  - `test_grid_columns_edges` (function, line 204) `static void test_grid_columns_edges(void **state)`
  - `test_grid_cell` (function, line 214) `static void test_grid_cell(void **state)`
  - `test_grid_weighted_fr` (function, line 225) `static void test_grid_weighted_fr(void **state)`
  - `test_grid_weighted_fixed_px_reserved_first` (function, line 237) `static void test_grid_weighted_fixed_px_reserved_first(void **state)`
  - `test_grid_weighted_all_auto_matches_equal` (function, line 249) `static void test_grid_weighted_all_auto_matches_equal(void **state)`
  - `test_grid_weighted_fixed_overflow_zeroes_fr` (function, line 262) `static void test_grid_weighted_fixed_overflow_zeroes_fr(void **state)`
  - `test_grid_weighted_errors` (function, line 272) `static void test_grid_weighted_errors(void **state)`
  - `test_grid_place_span_basic` (function, line 282) `static void test_grid_place_span_basic(void **state)`
  - `test_grid_place_span_wraps_when_it_does_not_fit` (function, line 293) `static void test_grid_place_span_wraps_when_it_does_not_fit(void **state)`
  - `test_grid_place_span_clamps_and_defaults` (function, line 305) `static void test_grid_place_span_clamps_and_defaults(void **state)`
  - `test_grid_place_below_a_tall_named_item` (function, line 321) `static void test_grid_place_below_a_tall_named_item(void **state)`
  - `test_grid_place_rowspan` (function, line 336) `static void test_grid_place_rowspan(void **state)`
  - `test_float_pack_left` (function, line 353) `static void test_float_pack_left(void **state)`
  - `test_float_pack_left_and_right` (function, line 364) `static void test_float_pack_left_and_right(void **state)`
  - `test_float_pack_two_right` (function, line 376) `static void test_float_pack_two_right(void **state)`
  - `article` (function, line 393) `* article (slashdot-cols probe: score 13.41). */

static void test_float_pack_m_holy_grail_pull_u...`
  - `quantum` (function, line 416) `* rounding quantum (half a per-mille of the band), summed along the row. */
static void test_floa...`
  - `test_grid_minmax_mdn` (function, line 442) `static void test_grid_minmax_mdn(void **state)`
  - `test_grid_minmax_fr_floor` (function, line 461) `static void test_grid_minmax_fr_floor(void **state)`
  - `test_grid_minmax_legacy_identical` (function, line 477) `static void test_grid_minmax_legacy_identical(void **state)`
  - `test_float_pack_m_zero_margins_match_wrap` (function, line 493) `static void test_float_pack_m_zero_margins_match_wrap(void **state)`
  - `test_float_pack_m_positive_margin_widens` (function, line 513) `static void test_float_pack_m_positive_margin_widens(void **state)`
  - `test_float_pack_m_right_float_negative_margin` (function, line 529) `static void test_float_pack_m_right_float_negative_margin(void **state)`
  - `test_float_pack_m_errors` (function, line 545) `static void test_float_pack_m_errors(void **state)`
  - `test_float_insets_left_overlapping_line` (function, line 570) `static void test_float_insets_left_overlapping_line(void **state)`
  - `test_float_insets_line_past_bottom_is_full_width` (function, line 580) `static void test_float_insets_line_past_bottom_is_full_width(void **state)`
  - `test_float_insets_right` (function, line 597) `static void test_float_insets_right(void **state)`
  - `test_float_insets_both_sides_take_the_tightest` (function, line 607) `static void test_float_insets_both_sides_take_the_tightest(void **state)`
  - `test_float_insets_never_starve_the_line` (function, line 622) `static void test_float_insets_never_starve_the_line(void **state)`
  - `test_float_insets_edges` (function, line 644) `static void test_float_insets_edges(void **state)`
  - `test_float_pack_edges` (function, line 664) `static void test_float_pack_edges(void **state)`
  - `test_float_pack_wrap_full_width_stack` (function, line 680) `static void test_float_pack_wrap_full_width_stack(void **state)`
  - `test_float_pack_wrap_fits_matches_v1` (function, line 694) `static void test_float_pack_wrap_fits_matches_v1(void **state)`
  - `test_float_pack_wrap_partial` (function, line 717) `static void test_float_pack_wrap_partial(void **state)`
  - `test_float_pack_wrap_errors` (function, line 740) `static void test_float_pack_wrap_errors(void **state)`
  - `test_justify_name` (function, line 749) `static void test_justify_name(void **state)`
  - `test_auto_min_size_is_min_content` (function, line 765) `static void test_auto_min_size_is_min_content(void **state)`
  - `test_multicol_used_counts` (function, line 798) `static void test_multicol_used_counts(void **state)`
  - `test_multicol_used_edges` (function, line 835) `static void test_multicol_used_edges(void **state)`
  - `test_area_hash_basics` (function, line 904) `static void test_area_hash_basics(void **state)`
  - `test_areas_parse_and_resolve` (function, line 916) `static void test_areas_parse_and_resolve(void **state)`
  - `test_areas_null_cell` (function, line 950) `static void test_areas_null_cell(void **state)`
  - `test_areas_rect_spans_rows_and_cols` (function, line 965) `static void test_areas_rect_spans_rows_and_cols(void **state)`
  - `test_areas_non_rectangular_is_rejected` (function, line 982) `static void test_areas_non_rectangular_is_rejected(void **state)`
  - `test_areas_parse_fails_closed` (function, line 996) `static void test_areas_parse_fails_closed(void **state)`
  - `test_areas_parse_bounds` (function, line 1014) `static void test_areas_parse_bounds(void **state)`
  - `test_grid_line_side` (function, line 1043) `static void test_grid_line_side(void **state)`
  - `test_grid_line_parse` (function, line 1071) `static void test_grid_line_parse(void **state)`
  - `test_grid_line_resolve_table` (function, line 1090) `static void test_grid_line_resolve_table(void **state)`
  - `test_grid_place_fixed_col_auto_row` (function, line 1121) `static void test_grid_place_fixed_col_auto_row(void **state)`
  - `test_grid_place_null_fixed_is_unchanged` (function, line 1152) `static void test_grid_place_null_fixed_is_unchanged(void **state)`
  - `test_grid_place_explicit_out_of_range_clamps` (function, line 1164) `static void test_grid_place_explicit_out_of_range_clamps(void **state)`
  - `test_auto_margins_push_right_and_center` (function, line 1175) `static void test_auto_margins_push_right_and_center(void **state)`
  - `test_column_place_stack_and_justify` (function, line 1208) `static void test_column_place_stack_and_justify(void **state)`
  - `test_cross_offset` (function, line 1237) `static void test_cross_offset(void **state)`
  - `test_column_place_auto_margins` (function, line 1251) `static void test_column_place_auto_margins(void **state)`
  - `test_flex_bounds_do_not_shift_the_share` (function, line 1293) `static void test_flex_bounds_do_not_shift_the_share(void **state)`
  - `main` (function, line 1350) `int main(void)`
  - `to` (function, line 296) `* jumps to (1,0);`
- Depends on: `include/flex_layout.h`

## tests/test_flow_details.c
- Doc: The geometry the shipped binary gives to small pages, each value measured in Firefox (`make geom`):
- Layer: testing
- Language: c
- Symbols:
  - `flow_case` (struct, line 16)
  - `check` (function, line 18) `static void check(const flow_case *c, size_t n)`
  - `test_generated_boxes_are_items` (function, line 40) `static void test_generated_boxes_are_items(void **state)`
  - `test_boxes_of_no_height` (function, line 54) `static void test_boxes_of_no_height(void **state)`
  - `test_sheet_defaults` (function, line 64) `static void test_sheet_defaults(void **state)`
  - `test_calc_values` (function, line 79) `static void test_calc_values(void **state)`
  - `test_grid_columns` (function, line 91) `static void test_grid_columns(void **state)`
  - `test_line_height_in_em_is_inherited_as_a_length` (function, line 110) `static void test_line_height_in_em_is_inherited_as_a_length(void **state)`
  - `test_inline_boxes` (function, line 121) `static void test_inline_boxes(void **state)`
  - `test_buttons_and_paragraphs` (function, line 135) `static void test_buttons_and_paragraphs(void **state)`
  - `test_sticky_rests_in_the_flow` (function, line 150) `static void test_sticky_rests_in_the_flow(void **state)`
  - `test_contexts_beside_a_float` (function, line 162) `static void test_contexts_beside_a_float(void **state)`
  - `test_floated_elements` (function, line 183) `static void test_floated_elements(void **state)`
  - `test_captions` (function, line 194) `static void test_captions(void **state)`
  - `test_language_and_alignment` (function, line 207) `static void test_language_and_alignment(void **state)`
  - `test_empty_blocks_and_ceilings` (function, line 224) `static void test_empty_blocks_and_ceilings(void **state)`
  - `test_table_columns_and_rows` (function, line 250) `static void test_table_columns_and_rows(void **state)`
  - `main` (function, line 274) `int main(void)`
  - `PAGE_FILE` (macro, line 13) `#define PAGE_FILE`
  - `OUT_FILE` (macro, line 14) `#define OUT_FILE`
  - `FLOATED` (macro, line 160) `#define FLOATED`
  - `EMPTY_` (macro, line 226) `#define EMPTY_`
  - `ECSS_` (macro, line 227) `#define ECSS_`
  - `TCSS_` (macro, line 252) `#define TCSS_`

## tests/test_form.c
- Layer: testing
- Language: c
- Symbols:
  - `test_encode_basic` (function, line 24) `static void test_encode_basic(void **state)`
  - `test_encode_space_and_reserved` (function, line 34) `static void test_encode_space_and_reserved(void **state)`
  - `test_encode_unreserved_kept` (function, line 43) `static void test_encode_unreserved_kept(void **state)`
  - `test_encode_empty_and_nameless` (function, line 51) `static void test_encode_empty_and_nameless(void **state)`
  - `test_encode_overflow_fails_closed` (function, line 59) `static void test_encode_overflow_fails_closed(void **state)`
  - `test_encode_null_args` (function, line 67) `static void test_encode_null_args(void **state)`
  - `test_get_relative_action_on_https_base` (function, line 78) `static void test_get_relative_action_on_https_base(void **state)`
  - `test_get_absolute_https_action_ignores_base` (function, line 89) `static void test_get_absolute_https_action_ignores_base(void **state)`
  - `test_get_empty_action_submits_to_base` (function, line 100) `static void test_get_empty_action_submits_to_base(void **state)`
  - `test_get_replaces_existing_query` (function, line 109) `static void test_get_replaces_existing_query(void **state)`
  - `test_get_action_cleaned_of_whitespace` (function, line 119) `static void test_get_action_cleaned_of_whitespace(void **state)`
  - `test_post_builds_body` (function, line 130) `static void test_post_builds_body(void **state)`
  - `test_block_http_downgrade` (function, line 145) `static void test_block_http_downgrade(void **state)`
  - `test_block_foreign_scheme` (function, line 155) `static void test_block_foreign_scheme(void **state)`
  - `test_block_relative_action_on_local_base` (function, line 164) `static void test_block_relative_action_on_local_base(void **state)`
  - `test_block_too_many_fields` (function, line 173) `static void test_block_too_many_fields(void **state)`
  - `test_block_null_field_name` (function, line 183) `static void test_block_null_field_name(void **state)`
  - `test_build_null_args` (function, line 192) `static void test_build_null_args(void **state)`
  - `test_get_no_fields_still_navigates` (function, line 199) `static void test_get_no_fields_still_navigates(void **state)`
  - `main` (function, line 207) `int main(void)`
- Depends on: `include/form.h`


Next: [KB_tests_p5.md](KB_tests_p5.md)
