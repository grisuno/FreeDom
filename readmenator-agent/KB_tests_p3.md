# Subsystem: tests (page 3 of 11)
Previous: [KB_tests_p2.md](KB_tests_p2.md)

## tests/test_css_computed.c
- Doc: test_percentages_and_flex_items: (void)state; assert_true(ccm_property_count() >= 40); css_style...
- Layer: testing
- Language: c
- Symbols:
  - `get` (function, line 11) `static const char *get(const css_style *st, double fpx, int icol, const char *p)`
  - `blank` (function, line 18) `static css_style blank(void)`
  - `test_initial_values` (function, line 29) `static void test_initial_values(void **state)`
  - `test_declared_values` (function, line 48) `static void test_declared_values(void **state)`
  - `test_ua_display_by_tag` (function, line 75) `static void test_ua_display_by_tag(void **state)`
  - `test_color_inherits` (function, line 93) `static void test_color_inherits(void **state)`
  - `test_unknown_property_is_empty` (function, line 101) `static void test_unknown_property_is_empty(void **state)`
  - `test_enumeration` (function, line 113) `static void test_enumeration(void **state)`
  - `test_percentages_and_flex_items` (function, line 128) `static void test_percentages_and_flex_items(void **state)`
  - `main` (function, line 154) `int main(void)`
- Depends on: `include/css_computed.h`

## tests/test_css_counter.c
- Doc: Suite for css_counter (spec/css_counter.md).
- Layer: testing
- Language: c
- Symbols:
  - `h` (function, line 10) `static unsigned h(const char *s)`
  - `test_parse_decls_defaults_and_values` (function, line 12) `static void test_parse_decls_defaults_and_values(void **state)`
  - `test_parse_decls_fails_closed` (function, line 25) `static void test_parse_decls_fails_closed(void **state)`
  - `test_parse_decls_mediawiki_five_names` (function, line 40) `static void test_parse_decls_mediawiki_five_names(void **state)`
  - `test_counter_set_overwrites_or_instantiates` (function, line 50) `static void test_counter_set_overwrites_or_instantiates(void **state)`
  - `test_format_styles` (function, line 84) `static void test_format_styles(void **state)`
  - `attr_of` (function, line 101) `static const char *attr_of(void *ctx, const char *name)`
  - `test_content_marker_roundtrip` (function, line 106) `static void test_content_marker_roundtrip(void **state)`
  - `test_content_marker_malformed` (function, line 127) `static void test_content_marker_malformed(void **state)`
  - `test_scope_siblings_and_leave` (function, line 139) `static void test_scope_siblings_and_leave(void **state)`
  - `test_scope_nested_counters_join` (function, line 158) `static void test_scope_nested_counters_join(void **state)`
  - `test_reset_by_sibling_replaces_not_nests` (function, line 178) `static void test_reset_by_sibling_replaces_not_nests(void **state)`
  - `test_state_is_bounded` (function, line 193) `static void test_state_is_bounded(void **state)`
  - `main` (function, line 207) `int main(void)`
- Depends on: `include/css_counter.h`

## tests/test_css_drops.c
- Doc: Suite for the parser drop log (spec/css_drops.md).
- Layer: testing
- Language: c
- Symbols:
  - `find_drop` (function, line 33) `static const css_drop *find_drop(const css_drop_log *log, const char *prop)`
  - `test_unknown_property_is_logged` (function, line 41) `static void test_unknown_property_is_logged(void **state)`
  - `test_legacy_grid_gap_aliases_are_the_standard_properties` (function, line 57) `static void test_legacy_grid_gap_aliases_are_the_standard_properties(void **state)`
  - `test_inert_properties_are_recognised` (function, line 71) `static void test_inert_properties_are_recognised(void **state)`
  - `test_css_wide_keyword_on_time_easing_color_is_not_dropped` (function, line 93) `static void test_css_wide_keyword_on_time_easing_color_is_not_dropped(void **state)`
  - `test_individual_transform_properties` (function, line 107) `static void test_individual_transform_properties(void **state)`
  - `test_grid_auto_tracks_only_what_the_engine_does` (function, line 133) `static void test_grid_auto_tracks_only_what_the_engine_does(void **state)`
  - `test_bad_value_is_distinguished` (function, line 149) `static void test_bad_value_is_distinguished(void **state)`
  - `test_accepted_declaration_is_not_logged` (function, line 162) `static void test_accepted_declaration_is_not_logged(void **state)`
  - `test_repeats_coalesce_by_property_and_cause` (function, line 175) `static void test_repeats_coalesce_by_property_and_cause(void **state)`
  - `test_custom_property_is_not_a_drop` (function, line 202) `static void test_custom_property_is_not_a_drop(void **state)`
  - `test_full_log_still_counts_total` (function, line 214) `static void test_full_log_still_counts_total(void **state)`
  - `test_null_items_disables_listing` (function, line 225) `static void test_null_items_disables_listing(void **state)`
  - `test_long_value_truncates_and_control_bytes_are_stripped` (function, line 238) `static void test_long_value_truncates_and_control_bytes_are_stripped(void **state)`
  - `test_log_does_not_change_resolution` (function, line 266) `static void test_log_does_not_change_resolution(void **state)`
  - `parse_nodrop` (function, line 292) `static css_sheet *parse_nodrop(const char *text)`
  - `var` (function, line 306) `* was never collected and 40 var() declarations died as bad values. */
static void test_leading_b...`
  - `test_transform_function_names_are_case_insensitive` (function, line 331) `static void test_transform_function_names_are_case_insensitive(void **state)`
  - `test_transform_angle_units` (function, line 342) `static void test_transform_angle_units(void **state)`
  - `test_transform_3d_flattens` (function, line 353) `static void test_transform_3d_flattens(void **state)`
  - `test_transform_origin_number_component` (function, line 365) `static void test_transform_origin_number_component(void **state)`
  - `test_background_size_two_lengths` (function, line 376) `static void test_background_size_two_lengths(void **state)`
  - `test_background_position_percentages` (function, line 387) `static void test_background_position_percentages(void **state)`
  - `test_vertical_align_length` (function, line 406) `static void test_vertical_align_length(void **state)`
  - `test_css_wide_keyword_on_shorthand` (function, line 417) `static void test_css_wide_keyword_on_shorthand(void **state)`
  - `test_overflow_two_values` (function, line 427) `static void test_overflow_two_values(void **state)`
  - `test_intrinsic_sizing_keywords` (function, line 453) `static void test_intrinsic_sizing_keywords(void **state)`
  - `test_vendor_prefixed_value_keyword` (function, line 465) `static void test_vendor_prefixed_value_keyword(void **state)`
  - `test_font_shorthand_with_line_height` (function, line 475) `static void test_font_shorthand_with_line_height(void **state)`
  - `main` (function, line 485) `int main(void)`
  - `CSS_FONT_PCT` (macro, line 18) `#define CSS_FONT_PCT`
- Depends on: `include/css.h`

## tests/test_css_gradient.c
- Layer: testing
- Language: c
- Symbols:
  - `test_linear_basic` (function, line 9) `static void test_linear_basic(void **state)`
  - `test_junk_drops` (function, line 22) `static void test_junk_drops(void **state)`
  - `test_url_single` (function, line 32) `static void test_url_single(void **state)`
  - `test_shorthand_resets` (function, line 43) `static void test_shorthand_resets(void **state)`
  - `test_shorthand_broken_drops` (function, line 54) `static void test_shorthand_broken_drops(void **state)`
  - `test_degree_prelude_edges` (function, line 64) `static void test_degree_prelude_edges(void **state)`
  - `test_radial_prelude_github_glow` (function, line 85) `static void test_radial_prelude_github_glow(void **state)`
  - `test_radial_prelude_keywords_and_defaults` (function, line 98) `static void test_radial_prelude_keywords_and_defaults(void **state)`
  - `test_radial_prelude_px_sizes_and_failures` (function, line 123) `static void test_radial_prelude_px_sizes_and_failures(void **state)`
  - `test_radial_len_resolution` (function, line 148) `static void test_radial_len_resolution(void **state)`
  - `near_d` (function, line 157) `static int near_d(double a, double b)`
  - `test_radial_geometry_keywords` (function, line 159) `static void test_radial_geometry_keywords(void **state)`
  - `test_interpolation_method` (function, line 196) `static void test_interpolation_method(void **state)`
  - `main` (function, line 227) `int main(void)`
- Depends on: `include/css.h`, `include/css_gradient.h`

## tests/test_css_import.c
- Doc: test_css_import -- @import prelude reader (spec/css_import.md).
- Layer: testing
- Language: c
- Symbols:
  - `rb_out` (struct, line 180)
  - `scan` (function, line 14) `static size_t scan(const char *s)`
  - `test_plain_url` (function, line 16) `static void test_plain_url(void **state)`
  - `test_url_forms` (function, line 29) `static void test_url_forms(void **state)`
  - `test_lobsters_media` (function, line 39) `static void test_lobsters_media(void **state)`
  - `assert_string_equal` (function, line 52) `assert_string_equal(o,
        "@media (prefers-color-scheme: dark) and (not (prefers-contrast: m...`
  - `test_layer_supports_media` (function, line 57) `static void test_layer_supports_media(void **state)`
  - `test_prelude_skips` (function, line 76) `static void test_prelude_skips(void **state)`
  - `test_late_import_ignored` (function, line 83) `static void test_late_import_ignored(void **state)`
  - `test_malformed_fail_closed` (function, line 90) `static void test_malformed_fail_closed(void **state)`
  - `test_oversize` (function, line 106) `static void test_oversize(void **state)`
  - `test_cap_and_null` (function, line 121) `static void test_cap_and_null(void **state)`
  - `test_link_media_multiline` (function, line 140) `static void test_link_media_multiline(void **state)`
  - `test_repair_braces` (function, line 149) `static void test_repair_braces(void **state)`
  - `test_balanced` (function, line 166) `static void test_balanced(void **state)`
  - `rb_emit` (function, line 181) `static int rb_emit(void *ctx, const char *s, size_t n)`
  - `rb_resolve` (function, line 191) `static int rb_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
  - `rebase` (function, line 208) `static const char *rebase(const char *css, int fail)`
  - `test_link_media` (function, line 219) `static void test_link_media(void **state)`
  - `test_rebase_relative` (function, line 246) `static void test_rebase_relative(void **state)`
  - `test_rebase_left_alone` (function, line 256) `static void test_rebase_left_alone(void **state)`
  - `test_rebase_args` (function, line 268) `static void test_rebase_args(void **state)`
  - `main` (function, line 277) `int main(void)`
- Depends on: `include/css_import.h`

## tests/test_css_index.c
- Doc: test_css_index -- cascade rule index (spec/css_index.md).
- Layer: testing
- Language: c
- Symbols:
  - `parse_all` (function, line 14) `static css_sel *parse_all(const char *const *src, size_t n)`
  - `elem` (function, line 24) `static css_element elem(const char *tag, const char *id,
                        const char *cons...`
  - `has` (function, line 35) `static int has(const uint32_t *v, size_t n, uint32_t x)`
  - `test_buckets_and_order` (function, line 40) `static void test_buckets_and_order(void **state)`
  - `test_id_key` (function, line 61) `static void test_id_key(void **state)`
  - `test_long_class_folds` (function, line 82) `static void test_long_class_folds(void **state)`
  - `test_matching_implies_candidate` (function, line 105) `static void test_matching_implies_candidate(void **state)`
  - `test_invalid_index_reports_fallback` (function, line 140) `static void test_invalid_index_reports_fallback(void **state)`
  - `test_anc_filter_rejects_when_a_required_ancestor_is_absent` (function, line 167) `static void test_anc_filter_rejects_when_a_required_ancestor_is_absent(void **state)`
  - `test_anc_filter_is_off_without_a_bloom_and_ignores_sibling_combinators` (function, line 188) `static void test_anc_filter_is_off_without_a_bloom_and_ignores_sibling_combinators(void **state)`
  - `test_anc_filter_long_class_names_fold_the_same_way` (function, line 202) `static void test_anc_filter_long_class_names_fold_the_same_way(void **state)`
  - `test_anc_filter_never_rejects_a_matching_selector` (function, line 217) `static void test_anc_filter_never_rejects_a_matching_selector(void **state)`
  - `test_anc_filter_also_checks_the_subjects_own_tag_id_and_classes` (function, line 234) `static void test_anc_filter_also_checks_the_subjects_own_tag_id_and_classes(void **state)`
  - `main` (function, line 252) `int main(void)`
- Depends on: `include/css_index.h`

## tests/test_css_length.c
- Doc: test_unitless: static double px_of(const char *value, const cl_ctx *ctx) { double px = -12345.0...
- Layer: testing
- Language: c
- Symbols:
  - `px_of` (function, line 21) `static double px_of(const char *value, const cl_ctx *ctx)`
  - `expect_err` (function, line 27) `static void expect_err(const char *value, const cl_ctx *ctx, cl_status want)`
  - `test_unitless` (function, line 34) `static void test_unitless(void **state)`
  - `test_absolute_units` (function, line 45) `static void test_absolute_units(void **state)`
  - `test_font_relative_em_rem` (function, line 61) `static void test_font_relative_em_rem(void **state)`
  - `test_font_metric_fallbacks` (function, line 75) `static void test_font_metric_fallbacks(void **state)`
  - `test_line_height_units` (function, line 92) `static void test_line_height_units(void **state)`
  - `test_viewport_units` (function, line 104) `static void test_viewport_units(void **state)`
  - `test_case_insensitive` (function, line 129) `static void test_case_insensitive(void **state)`
  - `test_number_grammar` (function, line 140) `static void test_number_grammar(void **state)`
  - `test_not_a_length` (function, line 152) `static void test_not_a_length(void **state)`
  - `test_syntax` (function, line 164) `static void test_syntax(void **state)`
  - `test_null_args` (function, line 180) `static void test_null_args(void **state)`
  - `test_range` (function, line 192) `static void test_range(void **state)`
  - `test_unit_scale` (function, line 207) `static void test_unit_scale(void **state)`
  - `test_font_relative_classifier` (function, line 226) `static void test_font_relative_classifier(void **state)`
  - `test_is_length_unit` (function, line 244) `static void test_is_length_unit(void **state)`
  - `test_initial_ctx` (function, line 258) `static void test_initial_ctx(void **state)`
  - `test_cl_number` (function, line 273) `static void test_cl_number(void **state)`
  - `test_lp_parse` (function, line 304) `static void test_lp_parse(void **state)`
  - `test_lp_used` (function, line 356) `static void test_lp_used(void **state)`
  - `test_em_derivative` (function, line 379) `static void test_em_derivative(void **state)`
  - `test_em_refit` (function, line 425) `static void test_em_refit(void **state)`
  - `test_cq_rewrite` (function, line 451) `static void test_cq_rewrite(void **state)`
  - `main` (function, line 475) `int main(void)`
  - `EPS` (macro, line 19) `#define EPS`
- Depends on: `include/css.h`, `include/css_length.h`

## tests/test_css_mask.c
- Doc: Finds the value a decl list assigns to prop, or def when absent.
- Layer: testing
- Language: c
- Symbols:
  - `val_of` (function, line 10) `static int val_of(const css_decl *d, int n, int prop, int def)`
  - `has` (function, line 14) `static int has(const css_decl *d, int n, int prop)`
  - `test_prop_names` (function, line 19) `static void test_prop_names(void **state)`
  - `test_fade_gradient` (function, line 32) `static void test_fade_gradient(void **state)`
  - `test_gradient_border_technique` (function, line 77) `static void test_gradient_border_technique(void **state)`
  - `test_composite_vocabularies` (function, line 102) `static void test_composite_vocabularies(void **state)`
  - `test_clip_property` (function, line 122) `static void test_clip_property(void **state)`
  - `test_unsupported_fails_closed` (function, line 134) `static void test_unsupported_fails_closed(void **state)`
  - `test_none_resets` (function, line 151) `static void test_none_resets(void **state)`
  - `test_encode_decode_roundtrip` (function, line 164) `static void test_encode_decode_roundtrip(void **state)`
  - `test_split_never_overruns` (function, line 187) `static void test_split_never_overruns(void **state)`
  - `main` (function, line 202) `int main(void)`
- Depends on: `include/css_mask.h`

## tests/test_css_mq.c
- Doc: test_math_function_values: assert_true(m("(width>=48rem)")); assert_false(m("(width>=64rem)"))...
- Layer: testing
- Language: c
- Symbols:
  - `m` (function, line 13) `static int m(const char *q)`
  - `test_range_syntax` (function, line 15) `static void test_range_syntax(void **state)`
  - `test_math_function_values` (function, line 31) `static void test_math_function_values(void **state)`
  - `test_plain_and_types` (function, line 49) `static void test_plain_and_types(void **state)`
  - `test_not_or` (function, line 63) `static void test_not_or(void **state)`
  - `test_desktop_identity` (function, line 75) `static void test_desktop_identity(void **state)`
  - `test_fail_closed` (function, line 97) `static void test_fail_closed(void **state)`
  - `surely` (function, line 111) `static int surely(const char *q)`
  - `test_container_surely` (function, line 114) `static void test_container_surely(void **state)`
  - `holds` (function, line 135) `static int holds(const char *q, const cmq_container *sc)`
  - `test_container_holds` (function, line 139) `static void test_container_holds(void **state)`
  - `main` (function, line 167) `int main(void)`
- Depends on: `include/css_mq.h`

## tests/test_css_nest.c
- Doc: Suite for css_nest (spec/css_nest.md).
- Layer: testing
- Language: c
- Symbols:
  - `expect_flat` (function, line 11) `static void expect_flat(const char *in, const char *want)`
  - `test_flat_css_has_no_nesting` (function, line 23) `static void test_flat_css_has_no_nesting(void **state)`
  - `test_ampersand_child_rule` (function, line 41) `static void test_ampersand_child_rule(void **state)`
  - `test_implicit_descendant` (function, line 51) `static void test_implicit_descendant(void **state)`
  - `test_selector_lists_cross` (function, line 57) `static void test_selector_lists_cross(void **state)`
  - `test_nested_at_rules` (function, line 65) `static void test_nested_at_rules(void **state)`
  - `test_passthrough` (function, line 73) `static void test_passthrough(void **state)`
  - `test_strings_parens_custom_props` (function, line 81) `static void test_strings_parens_custom_props(void **state)`
  - `test_declarations_after_nested` (function, line 91) `static void test_declarations_after_nested(void **state)`
  - `test_unbalanced_closes_at_eof` (function, line 98) `static void test_unbalanced_closes_at_eof(void **state)`
  - `main` (function, line 141) `int main(void)`
- Depends on: `include/css_nest.h`

## tests/test_css_text.c
- Doc: test_aspect_ratio_large_keeps_shape: A large ratio (video sizes, `1206/684`) must keep its...
- Layer: testing
- Language: c
- Symbols:
  - `test_fontfamily_bucket` (function, line 10) `static void test_fontfamily_bucket(void **state)`
  - `test_opacity_shapes` (function, line 18) `static void test_opacity_shapes(void **state)`
  - `test_whitespace_direction` (function, line 26) `static void test_whitespace_direction(void **state)`
  - `test_shadow_needs_both_offsets` (function, line 34) `static void test_shadow_needs_both_offsets(void **state)`
  - `test_aspect_ratio` (function, line 44) `static void test_aspect_ratio(void **state)`
  - `test_aspect_ratio_large_keeps_shape` (function, line 59) `static void test_aspect_ratio_large_keeps_shape(void **state)`
  - `main` (function, line 73) `int main(void)`
- Depends on: `include/css.h`, `include/css_decl.h`, `include/css_text.h`

## tests/test_css_values.c
- Doc: test_light_dark_takes_the_light_branch: light-dark(<light>, <dark>) (CSS Color 5 section 6): the...
- Layer: testing
- Language: c
- Symbols:
  - `test_parse_named` (function, line 9) `static void test_parse_named(void **state)`
  - `test_sentinels_ok` (function, line 16) `static void test_sentinels_ok(void **state)`
  - `test_junk_fails_closed` (function, line 24) `static void test_junk_fails_closed(void **state)`
  - `test_alpha` (function, line 33) `static void test_alpha(void **state)`
  - `test_light_dark_takes_the_light_branch` (function, line 56) `static void test_light_dark_takes_the_light_branch(void **state)`
  - `test_alpha_modern_functions` (function, line 70) `static void test_alpha_modern_functions(void **state)`
  - `test_bg_skips_url` (function, line 113) `static void test_bg_skips_url(void **state)`
  - `test_filter_scale_neutral_when_undeclared` (function, line 120) `static void test_filter_scale_neutral_when_undeclared(void **state)`
  - `main` (function, line 133) `int main(void)`
  - `digit` (function, line 43) `* digit(s) -- the minifier writes `transparent` as #0000. */ assert_int_equal(cv_bg_alpha_of("#0000"), 0);`
- Depends on: `include/css.h`, `include/css_values.h`

## tests/test_css_vars.c
- Doc: test_css_vars -- the custom-property table and var() substitution (spec/css_vars.md).
- Layer: testing
- Language: c
- Symbols:
  - `set` (function, line 15) `static int set(cvr_table *t, const char *n, const char *v)`
  - `get` (function, line 19) `static const char *get(const cvr_table *t, const char *n)`
  - `test_set_get_overwrite` (function, line 23) `static void test_set_get_overwrite(void **state)`
  - `test_names_are_case_sensitive` (function, line 36) `static void test_names_are_case_sensitive(void **state)`
  - `test_bounds_drop_whole` (function, line 46) `static void test_bounds_drop_whole(void **state)`
  - `test_grows_to_thousands` (function, line 66) `static void test_grows_to_thousands(void **state)`
  - `test_collect_strips_important_and_trims` (function, line 86) `static void test_collect_strips_important_and_trims(void **state)`
  - `test_collect_keeps_semicolon_inside_url` (function, line 98) `static void test_collect_keeps_semicolon_inside_url(void **state)`
  - `test_resolve_scope_order_and_fallback` (function, line 110) `static void test_resolve_scope_order_and_fallback(void **state)`
  - `test_resolve_depth_and_cycle` (function, line 129) `static void test_resolve_depth_and_cycle(void **state)`
  - `test_cycle_takes_fallback` (function, line 149) `static void test_cycle_takes_fallback(void **state)`
  - `test_fallback_fanout_is_budgeted` (function, line 162) `static void test_fallback_fanout_is_budgeted(void **state)`
  - `test_resolve_overflow_fails` (function, line 174) `static void test_resolve_overflow_fails(void **state)`
  - `test_css_wide_keyword_values` (function, line 185) `static void test_css_wide_keyword_values(void **state)`
  - `main` (function, line 219) `int main(void)`
- Depends on: `include/css_vars.h`

## tests/test_data_url.c
- Layer: testing
- Language: c
- Symbols:
  - `test_is_data_url_true` (function, line 23) `static void test_is_data_url_true(void **state)`
  - `test_is_data_url_false` (function, line 31) `static void test_is_data_url_false(void **state)`
  - `test_payload_basic` (function, line 43) `static void test_payload_basic(void **state)`
  - `test_payload_no_mediatype` (function, line 54) `static void test_payload_no_mediatype(void **state)`
  - `test_payload_empty` (function, line 63) `static void test_payload_empty(void **state)`
  - `test_payload_not_data_url` (function, line 73) `static void test_payload_not_data_url(void **state)`
  - `test_payload_percent_encoded_not_supported` (function, line 81) `static void test_payload_percent_encoded_not_supported(void **state)`
  - `test_payload_no_comma` (function, line 89) `static void test_payload_no_comma(void **state)`
  - `test_payload_base64_flag_case_insensitive` (function, line 97) `static void test_payload_base64_flag_case_insensitive(void **state)`
  - `test_payload_too_large` (function, line 106) `static void test_payload_too_large(void **state)`
  - `test_payload_nulls` (function, line 122) `static void test_payload_nulls(void **state)`
  - `test_decode_one_byte_double_pad` (function, line 135) `static void test_decode_one_byte_double_pad(void **state)`
  - `test_decode_two_bytes_single_pad` (function, line 146) `static void test_decode_two_bytes_single_pad(void **state)`
  - `test_decode_no_padding_needed` (function, line 159) `static void test_decode_no_padding_needed(void **state)`
  - `test_decode_multi_group` (function, line 171) `static void test_decode_multi_group(void **state)`
  - `test_decode_empty` (function, line 183) `static void test_decode_empty(void **state)`
  - `test_decode_bad_length_not_multiple_of_4` (function, line 193) `static void test_decode_bad_length_not_multiple_of_4(void **state)`
  - `test_decode_padding_in_wrong_position` (function, line 201) `static void test_decode_padding_in_wrong_position(void **state)`
  - `test_decode_invalid_character` (function, line 210) `static void test_decode_invalid_character(void **state)`
  - `test_decode_too_large` (function, line 221) `static void test_decode_too_large(void **state)`
  - `test_decode_nulls` (function, line 236) `static void test_decode_nulls(void **state)`
  - `test_end_to_end_png_data_uri` (function, line 247) `static void test_end_to_end_png_data_uri(void **state)`
  - `test_decode_percent_encoded_script` (function, line 270) `static void test_decode_percent_encoded_script(void **state)`
  - `test_decode_base64_forgiving_and_mime` (function, line 284) `static void test_decode_base64_forgiving_and_mime(void **state)`
  - `test_decode_rejects` (function, line 302) `static void test_decode_rejects(void **state)`
  - `main` (function, line 317) `int main(void)`
- Depends on: `include/data_url.h`

## tests/test_disk_store.c
- Layer: testing
- Language: c
- Symbols:
  - `fixture` (struct, line 33)
  - `dir` (type_alias, line 32) `typedef struct fixture { char dir[64];`
  - `setup` (function, line 35) `static int setup(void **state)`
  - `teardown` (function, line 45) `static int teardown(void **state)`
  - `count_dir_entries` (function, line 65) `static size_t count_dir_entries(const char *dir)`
  - `test_roundtrip` (function, line 78) `static void test_roundtrip(void **state)`
  - `test_roundtrip_chacha` (function, line 89) `static void test_roundtrip_chacha(void **state)`
  - `test_empty` (function, line 99) `static void test_empty(void **state)`
  - `test_permissions` (function, line 108) `static void test_permissions(void **state)`
  - `test_no_temp_left` (function, line 117) `static void test_no_temp_left(void **state)`
  - `test_overwrite` (function, line 124) `static void test_overwrite(void **state)`
  - `test_wrong_key` (function, line 138) `static void test_wrong_key(void **state)`
  - `test_tamper_on_disk` (function, line 150) `static void test_tamper_on_disk(void **state)`
  - `test_missing_and_null` (function, line 168) `static void test_missing_and_null(void **state)`
  - `main` (function, line 181) `int main(void)`
  - `_POSIX_C_SOURCE` (macro, line 8) `#define _POSIX_C_SOURCE`
- Depends on: `include/disk_store.h`, `include/local_store.h`

## tests/test_dnr.c
- Doc: test_partial_tokens_not_indexed: A token cut by the end of an unanchored filter (or by a `*`) is...
- Layer: testing
- Language: c
- Symbols:
  - `ask` (function, line 66) `static dnr_result ask(dnr_engine *e, const char *url, const char *init, dnr_type t, const char *m)`
  - `engine` (function, line 75) `static dnr_engine *engine(void)`
  - `test_conditions` (function, line 83) `static void test_conditions(void **state)`
  - `test_redirect_and_allow_all` (function, line 109) `static void test_redirect_and_allow_all(void **state)`
  - `test_priority_ties_and_extensions` (function, line 124) `static void test_priority_ties_and_extensions(void **state)`
  - `test_rejects_and_null` (function, line 147) `static void test_rejects_and_null(void **state)`
  - `test_partial_tokens_not_indexed` (function, line 166) `static void test_partial_tokens_not_indexed(void **state)`
  - `test_index_scale` (function, line 180) `static void test_index_scale(void **state)`
  - `test_regex_filter` (function, line 203) `static void test_regex_filter(void **state)`
  - `main` (function, line 229) `int main(void)`
- Depends on: `include/dnr.h`

## tests/test_dnr_regex.c
- Doc: test_linear: drx_status st = drx_compile(bad[i], strlen(bad[i]), 1, &r); if (st == DRX_OK)...
- Layer: testing
- Language: c
- Symbols:
  - `m` (function, line 16) `static int m(const char *pat, int cs, const char *text)`
  - `test_basics` (function, line 27) `static void test_basics(void **state)`
  - `assert_int_equal` (function, line 48) `assert_int_equal(m("(?<n>q)`
  - `test_rejects` (function, line 59) `static void test_rejects(void **state)`
  - `test_linear` (function, line 81) `static void test_linear(void **state)`
  - `main` (function, line 101) `int main(void)`
- Depends on: `include/dnr_regex.h`

## tests/test_doc_title.c
- Doc: Tests for doc_title (spec/doc_title.md).
- Layer: testing
- Language: c
- Symbols:
  - `scan` (function, line 11) `static const char *scan(const char *html, size_t cap)`
  - `test_entities` (function, line 19) `static void test_entities(void **state)`
  - `test_skips_raw_text_and_comments` (function, line 27) `static void test_skips_raw_text_and_comments(void **state)`
  - `test_absent_or_empty` (function, line 36) `static void test_absent_or_empty(void **state)`
  - `test_utf8_sanitized` (function, line 50) `static void test_utf8_sanitized(void **state)`
  - `test_scan_bound` (function, line 59) `static void test_scan_bound(void **state)`
  - `main` (function, line 68) `int main(void)`
- Depends on: `include/doc_title.h`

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
  - `main` (function, line 961) `int main(void)`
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
- Layer: testing
- Language: c
- Symbols:
  - `builder` (function, line 8) `* builder (join, separator rejection, overflow, NULL), and the size cap.
 */

#include <setjmp.h>...`
  - `test_should_renderable_types` (function, line 30) `static void test_should_renderable_types(void **state)`
  - `test_should_binary_types` (function, line 41) `static void test_should_binary_types(void **state)`
  - `test_ext_known_types` (function, line 52) `static void test_ext_known_types(void **state)`
  - `test_ext_unknown_type` (function, line 63) `static void test_ext_unknown_type(void **state)`
  - `test_pick_from_disposition_quoted` (function, line 72) `static void test_pick_from_disposition_quoted(void **state)`
  - `test_pick_from_disposition_ext_form` (function, line 81) `static void test_pick_from_disposition_ext_form(void **state)`
  - `test_pick_from_url_segment` (function, line 91) `static void test_pick_from_url_segment(void **state)`
  - `test_pick_appends_extension_when_missing` (function, line 99) `static void test_pick_appends_extension_when_missing(void **state)`
  - `test_pick_keeps_existing_extension` (function, line 108) `static void test_pick_keeps_existing_extension(void **state)`
  - `test_pick_traversal_contained` (function, line 117) `static void test_pick_traversal_contained(void **state)`
  - `test_pick_fallback_when_empty` (function, line 129) `static void test_pick_fallback_when_empty(void **state)`
  - `test_pick_null_out` (function, line 141) `static void test_pick_null_out(void **state)`
  - `test_pick_overflow_fails_closed` (function, line 148) `static void test_pick_overflow_fails_closed(void **state)`
  - `test_build_path_basic` (function, line 158) `static void test_build_path_basic(void **state)`
  - `test_build_path_trailing_slash` (function, line 165) `static void test_build_path_trailing_slash(void **state)`
  - `test_build_path_rejects_separator_in_name` (function, line 172) `static void test_build_path_rejects_separator_in_name(void **state)`
  - `test_build_path_overflow` (function, line 179) `static void test_build_path_overflow(void **state)`
  - `test_build_path_null_args` (function, line 186) `static void test_build_path_null_args(void **state)`
  - `test_check_size` (function, line 197) `static void test_check_size(void **state)`
  - `main` (function, line 204) `int main(void)`
- Depends on: `include/download.h`


Next: [KB_tests_p4.md](KB_tests_p4.md)
