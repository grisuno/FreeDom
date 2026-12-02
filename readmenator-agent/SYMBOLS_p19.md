# Symbols (page 19 of 21)
Previous: [SYMBOLS_p18.md](SYMBOLS_p18.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `find_input` | function | `tests/test_page_view.c:3941` | `static const pv_run *find_input(const pv_view *v, const char *name)` |
| `find_link` | function | `tests/test_page_view.c:75` | `static const pv_run *find_link(const pv_view *v, const char *href)` |
| `find_sub` | function | `tests/test_page_view.c:48` | `static const pv_run *find_sub(const pv_view *v, const char *sub)` |
| `find_svg` | function | `tests/test_page_view.c:83` | `static const pv_run *find_svg(const pv_view *v)` |
| `find_text` | function | `tests/test_page_view.c:39` | `static const pv_run *find_text(const pv_view *v, const char *text)` |
| `find_video` | function | `tests/test_page_view.c:66` | `static const pv_run *find_video(const pv_view *v, const char *src)` |
| `float_id` | function | `tests/test_page_view.c:1911` | `* A run inside a float nested in another float reports the inner element as * float_id (unchanged) plus the outer...` |
| `form` | function | `tests/test_page_view.c:4007` | `* invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */ assert_non_null(find_text(v, "Log in"));` |
| `height` | function | `tests/test_page_view.c:5526` | `* real height (jkanime's donghuas/ovas panes are display:none, yet all their  * thumbnails flowed...` |
| `ids_probe` | struct | `tests/test_page_view.c:1661` | `` |
| `ids_probe_fn` | function | `tests/test_page_view.c:1662` | `static dom_node_id ids_probe_fn(void *ctx, const void *native)` |
| `it` | function | `tests/test_page_view.c:694` | `* the rest of the row share it (so an overflowing table degrades to one row per * line, not one blob). */...` |
| `line` | function | `tests/test_page_view.c:2380` | `* contiguous item run and dropped every cell onto its own line (Wikipedia's sister  * projects ta...` |
| `main` | function | `tests/test_page_view.c:6360` | `int main(void)` |
| `margin` | function | `tests/test_page_view.c:4597` | `* inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose  * style...` |
| `ordinal` | function | `tests/test_page_view.c:2213` | `* cont_item ordinal (they are one flex/grid item and must flow together in one * cell);` |
| `parse` | function | `tests/test_page_view.c:31` | `static hp_document *parse(const char *html)` |
| `reverted` | function | `tests/test_page_view.c:5512` | `* behavior of treating inline display:none as visible when JS is off * was reverted (commit 897f414 regression)...` |
| `run_with_text` | function | `tests/test_page_view.c:4537` | `static const pv_run *run_with_text(const pv_view *v, const char *text)` |
| `scales` | function | `tests/test_page_view.c:5428` | `* value the UA rule scales (tanda 19). */ static void test_build_heading_own_relative_size_replac...` |
| `short` | function | `tests/test_page_view.c:2097` | `* heading came out two thirds short (and its UA margin with it, once it had a box). */ static voi...` |
| `size` | function | `tests/test_page_view.c:832` | `* size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */ static void ...` |
| `table` | function | `tests/test_page_view.c:6317` | `* table (the cache replays the root matcher), and must equal the uncached build. */ static void t...` |
| `test_after_box_on_empty_element` | function | `tests/test_page_view.c:4975` | `static void test_after_box_on_empty_element(void **state)` |
| `test_after_content_stays_in_flex_item` | function | `tests/test_page_view.c:4952` | `static void test_after_content_stays_in_flex_item(void **state)` |
| `test_append_copies_fields` | function | `tests/test_page_view.c:102` | `static void test_append_copies_fields(void **state)` |
| `test_append_image_copies_fields` | function | `tests/test_page_view.c:129` | `static void test_append_image_copies_fields(void **state)` |
| `test_append_image_null_args` | function | `tests/test_page_view.c:145` | `static void test_append_image_null_args(void **state)` |
| `test_append_null_args` | function | `tests/test_page_view.c:209` | `static void test_append_null_args(void **state)` |
| `test_append_transcodes_cp1252_quotes` | function | `tests/test_page_view.c:181` | `static void test_append_transcodes_cp1252_quotes(void **state)` |
| `test_append_transcodes_latin1` | function | `tests/test_page_view.c:160` | `static void test_append_transcodes_latin1(void **state)` |
| `test_append_transcodes_word` | function | `tests/test_page_view.c:170` | `static void test_append_transcodes_word(void **state)` |
| `test_append_undefined_cp1252_is_qmark` | function | `tests/test_page_view.c:191` | `static void test_append_undefined_cp1252_is_qmark(void **state)` |
| `test_append_valid_utf8_passthrough` | function | `tests/test_page_view.c:201` | `static void test_append_valid_utf8_passthrough(void **state)` |
| `test_append_video_copies_fields` | function | `tests/test_page_view.c:6105` | `static void test_append_video_copies_fields(void **state)` |
| `test_append_video_no_poster` | function | `tests/test_page_view.c:6124` | `static void test_append_video_no_poster(void **state)` |
| `test_append_video_null_args` | function | `tests/test_page_view.c:6140` | `static void test_append_video_null_args(void **state)` |
| `test_author_list_padding_replaces_ua_indent` | function | `tests/test_page_view.c:5585` | `static void test_author_list_padding_replaces_ua_indent(void **state)` |
| `test_before_box_before_text` | function | `tests/test_page_view.c:4845` | `static void test_before_box_before_text(void **state)` |
| `test_before_box_on_empty_element` | function | `tests/test_page_view.c:4699` | `static void test_before_box_on_empty_element(void **state)` |
| `test_before_box_on_host_with_only_element_children` | function | `tests/test_page_view.c:4718` | `static void test_before_box_on_host_with_only_element_children(void **state)` |
| `test_before_rides_float_and_container` | function | `tests/test_page_view.c:5610` | `static void test_before_rides_float_and_container(void **state)` |
| `test_block_inside_inline_block_in_line` | function | `tests/test_page_view.c:5708` | `static void test_block_inside_inline_block_in_line(void **state)` |
| `test_body_background_propagates_to_canvas` | function | `tests/test_page_view.c:4737` | `static void test_body_background_propagates_to_canvas(void **state)` |
| `test_box_defaults_and_setter` | function | `tests/test_page_view.c:3271` | `static void test_box_defaults_and_setter(void **state)` |
| `test_box_min_width_zero_is_declared` | function | `tests/test_page_view.c:4418` | `static void test_box_min_width_zero_is_declared(void **state)` |
| `test_br_continuation_flag` | function | `tests/test_page_view.c:4213` | `static void test_br_continuation_flag(void **state)` |
| `test_br_opening_line_is_empty_line` | function | `tests/test_page_view.c:4182` | `static void test_br_opening_line_is_empty_line(void **state)` |
| `test_build_abs_child_is_not_a_flex_item` | function | `tests/test_page_view.c:3023` | `static void test_build_abs_child_is_not_a_flex_item(void **state)` |
| `test_build_absolute_inside_float_escapes` | function | `tests/test_page_view.c:2060` | `static void test_build_absolute_inside_float_escapes(void **state)` |
| `test_build_anon_inline_block_row_wraps` | function | `tests/test_page_view.c:1732` | `static void test_build_anon_inline_block_row_wraps(void **state)` |
| `test_build_anon_row_word_space_gap` | function | `tests/test_page_view.c:1694` | `static void test_build_anon_row_word_space_gap(void **state)` |
| `test_build_audio_as_video_kind` | function | `tests/test_page_view.c:6234` | `static void test_build_audio_as_video_kind(void **state)` |
| `test_build_author_color` | function | `tests/test_page_view.c:1446` | `static void test_build_author_color(void **state)` |
| `test_build_bgcolor_attr_fallback` | function | `tests/test_page_view.c:642` | `static void test_build_bgcolor_attr_fallback(void **state)` |
| `test_build_block_break_between_paragraphs` | function | `tests/test_page_view.c:731` | `static void test_build_block_break_between_paragraphs(void **state)` |
| `test_build_box_leaf_inline` | function | `tests/test_page_view.c:3236` | `static void test_build_box_leaf_inline(void **state)` |
| `test_build_box_tree_empty_no_box` | function | `tests/test_page_view.c:3929` | `static void test_build_box_tree_empty_no_box(void **state)` |
| `test_build_box_tree_textless_wrapper` | function | `tests/test_page_view.c:3837` | `static void test_build_box_tree_textless_wrapper(void **state)` |
| `test_build_boxdeco_border_padding` | function | `tests/test_page_view.c:3423` | `static void test_build_boxdeco_border_padding(void **state)` |
| `test_build_boxdeco_defaults_no_box` | function | `tests/test_page_view.c:3743` | `static void test_build_boxdeco_defaults_no_box(void **state)` |
| `test_build_boxdeco_dims_alone_trigger_box` | function | `tests/test_page_view.c:3638` | `static void test_build_boxdeco_dims_alone_trigger_box(void **state)` |
| `test_build_boxdeco_fit_content_height_is_auto` | function | `tests/test_page_view.c:3383` | `static void test_build_boxdeco_fit_content_height_is_auto(void **state)` |
| `test_build_boxdeco_h_margin_alone_creates_box` | function | `tests/test_page_view.c:3302` | `static void test_build_boxdeco_h_margin_alone_creates_box(void **state)` |
| `test_build_boxdeco_h_margin_zero_auto_no_box` | function | `tests/test_page_view.c:3322` | `static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state)` |
| `test_build_boxdeco_min_content_height_is_auto` | function | `tests/test_page_view.c:3405` | `static void test_build_boxdeco_min_content_height_is_auto(void **state)` |
| `test_build_boxdeco_shadow_outline` | function | `tests/test_page_view.c:3536` | `static void test_build_boxdeco_shadow_outline(void **state)` |
| `test_build_boxdeco_shared_id_within_block` | function | `tests/test_page_view.c:3775` | `static void test_build_boxdeco_shared_id_within_block(void **state)` |
| `test_build_boxdeco_sibling_blocks_distinct_ids` | function | `tests/test_page_view.c:3757` | `static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state)` |
| `test_build_boxdeco_visibility_overflow_cursor` | function | `tests/test_page_view.c:3559` | `static void test_build_boxdeco_visibility_overflow_cursor(void **state)` |
| `test_build_boxdef_carries_node_id` | function | `tests/test_page_view.c:3346` | `static void test_build_boxdef_carries_node_id(void **state)` |
| `test_build_caret_color_inherited` | function | `tests/test_page_view.c:6081` | `static void test_build_caret_color_inherited(void **state)` |
| `test_build_closed_dialog_hidden` | function | `tests/test_page_view.c:2332` | `static void test_build_closed_dialog_hidden(void **state)` |
| `test_build_combinator_selectors` | function | `tests/test_page_view.c:1578` | `static void test_build_combinator_selectors(void **state)` |
| `test_build_component_custom_props` | function | `tests/test_page_view.c:5461` | `static void test_build_component_custom_props(void **state)` |
| `test_build_cont_item_identity` | function | `tests/test_page_view.c:2215` | `static void test_build_cont_item_identity(void **state)` |
| `test_build_container_registry_holds_a_real_page` | function | `tests/test_page_view.c:2825` | `static void test_build_container_registry_holds_a_real_page(void **state)` |
| `test_build_content_visibility_hidden_folds` | function | `tests/test_page_view.c:6036` | `static void test_build_content_visibility_hidden_folds(void **state)` |
| `test_build_control_without_form` | function | `tests/test_page_view.c:5048` | `static void test_build_control_without_form(void **state)` |
| `test_build_css_bold_and_inline_wins` | function | `tests/test_page_view.c:5405` | `static void test_build_css_bold_and_inline_wins(void **state)` |
| `test_build_cursor_alone_triggers_box` | function | `tests/test_page_view.c:3583` | `static void test_build_cursor_alone_triggers_box(void **state)` |
| `test_build_display_inherit_contents` | function | `tests/test_page_view.c:2281` | `static void test_build_display_inherit_contents(void **state)` |
| `test_build_display_none_hidden` | function | `tests/test_page_view.c:5500` | `static void test_build_display_none_hidden(void **state)` |
| `test_build_empty_box_gets_run_and_box` | function | `tests/test_page_view.c:3454` | `static void test_build_empty_box_gets_run_and_box(void **state)` |
| `test_build_empty_document` | function | `tests/test_page_view.c:1410` | `static void test_build_empty_document(void **state)` |
| `test_build_empty_flex_grow_spacer` | function | `tests/test_page_view.c:1228` | `static void test_build_empty_flex_grow_spacer(void **state)` |
| `test_build_flex_anchor_is_its_own_block` | function | `tests/test_page_view.c:2121` | `static void test_build_flex_anchor_is_its_own_block(void **state)` |
| `test_build_flex_container` | function | `tests/test_page_view.c:1616` | `static void test_build_flex_container(void **state)` |
| `test_build_flex_container_from_sheet` | function | `tests/test_page_view.c:3124` | `static void test_build_flex_container_from_sheet(void **state)` |
| `test_build_flex_item_values` | function | `tests/test_page_view.c:1804` | `static void test_build_flex_item_values(void **state)` |
| `test_build_flex_whitespace_not_item` | function | `tests/test_page_view.c:2137` | `static void test_build_flex_whitespace_not_item(void **state)` |
| `test_build_flex_wrap_align_row_gap` | function | `tests/test_page_view.c:1763` | `static void test_build_flex_wrap_align_row_gap(void **state)` |
| `test_build_float_ignored_in_flex_item` | function | `tests/test_page_view.c:2693` | `static void test_build_float_ignored_in_flex_item(void **state)` |
| `test_build_float_outermost_founder` | function | `tests/test_page_view.c:1914` | `static void test_build_float_outermost_founder(void **state)` |
| `test_build_float_threading` | function | `tests/test_page_view.c:1868` | `static void test_build_float_threading(void **state)` |
| `test_build_float_widthless_stays_unset` | function | `tests/test_page_view.c:1172` | `static void test_build_float_widthless_stays_unset(void **state)` |
| `test_build_flow_table_row_is_one_block` | function | `tests/test_page_view.c:3496` | `static void test_build_flow_table_row_is_one_block(void **state)` |
| `test_build_font_family_one_property` | function | `tests/test_page_view.c:2309` | `static void test_build_font_family_one_property(void **state)` |
| `test_build_font_list_inherits` | function | `tests/test_page_view.c:2953` | `static void test_build_font_list_inherits(void **state)` |
| `test_build_fontface_hash` | function | `tests/test_page_view.c:2550` | `static void test_build_fontface_hash(void **state)` |
| `test_build_form_post_and_hidden` | function | `tests/test_page_view.c:3984` | `static void test_build_form_post_and_hidden(void **state)` |
| `test_build_frame_with_only_oof_content_keeps_box` | function | `tests/test_page_view.c:3865` | `static void test_build_frame_with_only_oof_content_keeps_box(void **state)` |
| `test_build_generic_mono_default_size` | function | `tests/test_page_view.c:1036` | `static void test_build_generic_mono_default_size(void **state)` |
| `test_build_grid_autofill_marker` | function | `tests/test_page_view.c:2530` | `static void test_build_grid_autofill_marker(void **state)` |
| `test_build_grid_columns_from_sheet` | function | `tests/test_page_view.c:3146` | `static void test_build_grid_columns_from_sheet(void **state)` |
| `test_build_grid_container` | function | `tests/test_page_view.c:2510` | `static void test_build_grid_container(void **state)` |
| `test_build_hbox_container_width_never_seeds_items` | function | `tests/test_page_view.c:2031` | `static void test_build_hbox_container_width_never_seeds_items(void **state)` |
| `test_build_hbox_margin_above_container_merges` | function | `tests/test_page_view.c:2011` | `static void test_build_hbox_margin_above_container_merges(void **state)` |
| `test_build_heading_level` | function | `tests/test_page_view.c:248` | `static void test_build_heading_level(void **state)` |
| `test_build_iframe_display_none_hidden` | function | `tests/test_page_view.c:6301` | `static void test_build_iframe_display_none_hidden(void **state)` |
| `test_build_iframe_emits_navigable_link` | function | `tests/test_page_view.c:6248` | `static void test_build_iframe_emits_navigable_link(void **state)` |
| `test_build_iframe_without_src_ignored` | function | `tests/test_page_view.c:6288` | `static void test_build_iframe_without_src_ignored(void **state)` |
| `test_build_image_auto_size_keeps_attr` | function | `tests/test_page_view.c:1208` | `static void test_build_image_auto_size_keeps_attr(void **state)` |
| `test_build_image_css_size_overrides_attr` | function | `tests/test_page_view.c:1191` | `static void test_build_image_css_size_overrides_attr(void **state)` |
| `test_build_image_in_skipped_subtree_ignored` | function | `tests/test_page_view.c:1246` | `static void test_build_image_in_skipped_subtree_ignored(void **state)` |
| `test_build_image_no_src_and_no_srcset_ignored` | function | `tests/test_page_view.c:1395` | `static void test_build_image_no_src_and_no_srcset_ignored(void **state)` |
| `test_build_image_plain_src_wins_over_srcset` | function | `tests/test_page_view.c:1352` | `static void test_build_image_plain_src_wins_over_srcset(void **state)` |
| `test_build_image_px_and_tracking_dims` | function | `tests/test_page_view.c:807` | `static void test_build_image_px_and_tracking_dims(void **state)` |
| `test_build_image_rendering_inherited` | function | `tests/test_page_view.c:6062` | `static void test_build_image_rendering_inherited(void **state)` |
| `test_build_image_srcset_data_url_not_truncated_at_comma` | function | `tests/test_page_view.c:1380` | `static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state)` |
| `test_build_image_srcset_fallback_when_no_src` | function | `tests/test_page_view.c:1336` | `static void test_build_image_srcset_fallback_when_no_src(void **state)` |
| `test_build_image_srcset_single_no_descriptor` | function | `tests/test_page_view.c:1367` | `static void test_build_image_srcset_single_no_descriptor(void **state)` |
| `test_build_image_unknown_dims` | function | `tests/test_page_view.c:792` | `static void test_build_image_unknown_dims(void **state)` |
| `test_build_image_with_dims` | function | `tests/test_page_view.c:775` | `static void test_build_image_with_dims(void **state)` |
| `test_build_image_without_src_dims_emit_broken` | function | `tests/test_page_view.c:1319` | `static void test_build_image_without_src_dims_emit_broken(void **state)` |
| `test_build_image_without_src_ignored` | function | `tests/test_page_view.c:1288` | `static void test_build_image_without_src_ignored(void **state)` |
| `test_build_img_css_auto_beats_attributes` | function | `tests/test_page_view.c:990` | `static void test_build_img_css_auto_beats_attributes(void **state)` |
| `test_build_img_loading_lazy_is_recorded` | function | `tests/test_page_view.c:2646` | `static void test_build_img_loading_lazy_is_recorded(void **state)` |
| `test_build_inline_block_row_alignment` | function | `tests/test_page_view.c:2622` | `static void test_build_inline_block_row_alignment(void **state)` |
| `test_build_inline_block_row_ignores_oof_child` | function | `tests/test_page_view.c:2765` | `static void test_build_inline_block_row_ignores_oof_child(void **state)` |
| `test_build_inline_emphasis` | function | `tests/test_page_view.c:265` | `static void test_build_inline_emphasis(void **state)` |
| `test_build_inline_flex_is_inline_level` | function | `tests/test_page_view.c:2789` | `static void test_build_inline_flex_is_inline_level(void **state)` |
| `test_build_inline_link_no_break_within_paragraph` | function | `tests/test_page_view.c:757` | `static void test_build_inline_link_no_break_within_paragraph(void **state)` |
| `test_build_inline_whitespace_kept` | function | `tests/test_page_view.c:2193` | `static void test_build_inline_whitespace_kept(void **state)` |
| `test_build_input_bare_chrome` | function | `tests/test_page_view.c:2671` | `static void test_build_input_bare_chrome(void **state)` |
| `test_build_input_keeps_ua_field_background` | function | `tests/test_page_view.c:2713` | `static void test_build_input_keeps_ua_field_background(void **state)` |
| `test_build_input_own_box_and_placeholder` | function | `tests/test_page_view.c:2738` | `static void test_build_input_own_box_and_placeholder(void **state)` |
| `test_build_intrinsic_width_flag` | function | `tests/test_page_view.c:2879` | `static void test_build_intrinsic_width_flag(void **state)` |
| `test_build_link_with_href` | function | `tests/test_page_view.c:712` | `static void test_build_link_with_href(void **state)` |
| `test_build_live_iframe_is_a_sized_replaced_run` | function | `tests/test_page_view.c:6268` | `static void test_build_live_iframe_is_a_sized_replaced_run(void **state)` |
| `test_build_live_uses_resolver_ids` | function | `tests/test_page_view.c:1671` | `static void test_build_live_uses_resolver_ids(void **state)` |
| `test_build_lone_float_container_is_row_item` | function | `tests/test_page_view.c:2851` | `static void test_build_lone_float_container_is_row_item(void **state)` |
| `test_build_long_class_attribute_keeps_classes` | function | `tests/test_page_view.c:2575` | `static void test_build_long_class_attribute_keeps_classes(void **state)` |
| `test_build_nested_table_not_flattened` | function | `tests/test_page_view.c:663` | `static void test_build_nested_table_not_flattened(void **state)` |
| `test_build_node_id_matches_dom_index` | function | `tests/test_page_view.c:5947` | `static void test_build_node_id_matches_dom_index(void **state)` |
| `test_build_noscript_hidden_when_js_on` | function | `tests/test_page_view.c:1275` | `static void test_build_noscript_hidden_when_js_on(void **state)` |
| `test_build_noscript_shown_when_js_off` | function | `tests/test_page_view.c:1262` | `static void test_build_noscript_shown_when_js_off(void **state)` |
| `test_build_null_args` | function | `tests/test_page_view.c:226` | `static void test_build_null_args(void **state)` |
| `test_build_oof_flag_badges_idiom` | function | `tests/test_page_view.c:3104` | `static void test_build_oof_flag_badges_idiom(void **state)` |
| `test_build_oof_flag_via_cascade` | function | `tests/test_page_view.c:3080` | `static void test_build_oof_flag_via_cascade(void **state)` |
| `test_build_oof_image_carries_block_id` | function | `tests/test_page_view.c:1946` | `static void test_build_oof_image_carries_block_id(void **state)` |
| `test_build_ordered_and_nested_list` | function | `tests/test_page_view.c:324` | `static void test_build_ordered_and_nested_list(void **state)` |
| `test_build_plain_text` | function | `tests/test_page_view.c:235` | `static void test_build_plain_text(void **state)` |
| `test_build_pointer_events_on_box` | function | `tests/test_page_view.c:6017` | `static void test_build_pointer_events_on_box(void **state)` |
| `test_build_pre_inherited_by_child_blocks` | function | `tests/test_page_view.c:904` | `static void test_build_pre_inherited_by_child_blocks(void **state)` |
| `test_build_pre_trailing_newline_breaks` | function | `tests/test_page_view.c:882` | `static void test_build_pre_trailing_newline_breaks(void **state)` |
| `test_build_pseudo_classes_and_siblings` | function | `tests/test_page_view.c:5120` | `static void test_build_pseudo_classes_and_siblings(void **state)` |
| `test_build_reader_skips_boilerplate` | function | `tests/test_page_view.c:5903` | `static void test_build_reader_skips_boilerplate(void **state)` |
| `test_build_root_element_style_inherits` | function | `tests/test_page_view.c:2985` | `static void test_build_root_element_style_inherits(void **state)` |
| `test_build_root_font_size_is_overridable` | function | `tests/test_page_view.c:3003` | `static void test_build_root_font_size_is_overridable(void **state)` |
| `test_build_search_form_get` | function | `tests/test_page_view.c:3951` | `static void test_build_search_form_get(void **state)` |
| `test_build_select_defaults_to_first_option` | function | `tests/test_page_view.c:5031` | `static void test_build_select_defaults_to_first_option(void **state)` |
| `test_build_select_shows_selected_option` | function | `tests/test_page_view.c:4992` | `static void test_build_select_shows_selected_option(void **state)` |
| `test_build_skips_script_and_style` | function | `tests/test_page_view.c:743` | `static void test_build_skips_script_and_style(void **state)` |
| `test_build_sourceless_video_keeps_its_box` | function | `tests/test_page_view.c:3889` | `static void test_build_sourceless_video_keeps_its_box(void **state)` |
| `test_build_space_after_leading_float_img_dropped` | function | `tests/test_page_view.c:932` | `static void test_build_space_after_leading_float_img_dropped(void **state)` |
| `test_build_style_cache_distinct_siblings` | function | `tests/test_page_view.c:5243` | `static void test_build_style_cache_distinct_siblings(void **state)` |
| `test_build_styled_external_css` | function | `tests/test_page_view.c:5556` | `static void test_build_styled_external_css(void **state)` |
| `test_build_svg_css_stroke_inherited` | function | `tests/test_page_view.c:2917` | `static void test_build_svg_css_stroke_inherited(void **state)` |
| `test_build_svg_fills_border_box_ancestor` | function | `tests/test_page_view.c:1107` | `static void test_build_svg_fills_border_box_ancestor(void **state)` |
| `test_build_svg_no_ancestor_width_unset` | function | `tests/test_page_view.c:1127` | `static void test_build_svg_no_ancestor_width_unset(void **state)` |
| `test_build_table_cell_author_styles` | function | `tests/test_page_view.c:5183` | `static void test_build_table_cell_author_styles(void **state)` |
| `test_build_table_cellless_display_table_is_not_nested` | function | `tests/test_page_view.c:2438` | `static void test_build_table_cellless_display_table_is_not_nested(void **state)` |
| `test_build_table_colspan_rowspan` | function | `tests/test_page_view.c:2464` | `static void test_build_table_colspan_rowspan(void **state)` |
| `test_build_table_flattens_cell` | function | `tests/test_page_view.c:455` | `static void test_build_table_flattens_cell(void **state)` |
| `test_build_table_grid` | function | `tests/test_page_view.c:347` | `static void test_build_table_grid(void **state)` |
| `test_build_table_intercell_whitespace_dropped` | function | `tests/test_page_view.c:387` | `static void test_build_table_intercell_whitespace_dropped(void **state)` |
| `test_build_text_align_and_font_size` | function | `tests/test_page_view.c:5335` | `static void test_build_text_align_and_font_size(void **state)` |
| `test_build_text_balance_inherits` | function | `tests/test_page_view.c:2938` | `static void test_build_text_balance_inherits(void **state)` |
| `test_build_text_decoration` | function | `tests/test_page_view.c:5382` | `static void test_build_text_decoration(void **state)` |
| `test_build_text_overflow_and_word_break` | function | `tests/test_page_view.c:3683` | `static void test_build_text_overflow_and_word_break(void **state)` |
| `test_build_textarea_value` | function | `tests/test_page_view.c:4048` | `static void test_build_textarea_value(void **state)` |
| `test_build_two_forms_distinct_groups` | function | `tests/test_page_view.c:5061` | `static void test_build_two_forms_distinct_groups(void **state)` |
| `test_build_ua_mono_and_italic_tags` | function | `tests/test_page_view.c:851` | `static void test_build_ua_mono_and_italic_tags(void **state)` |
| `test_build_unordered_list` | function | `tests/test_page_view.c:306` | `static void test_build_unordered_list(void **state)` |
| `test_build_video_fallback_suppressed` | function | `tests/test_page_view.c:6208` | `static void test_build_video_fallback_suppressed(void **state)` |
| `test_build_video_source_type_preference` | function | `tests/test_page_view.c:6190` | `static void test_build_video_source_type_preference(void **state)` |
| `test_build_video_uses_source_child` | function | `tests/test_page_view.c:6170` | `static void test_build_video_uses_source_child(void **state)` |
| `test_build_video_with_source` | function | `tests/test_page_view.c:6150` | `static void test_build_video_with_source(void **state)` |
| `test_build_video_without_src_ignored` | function | `tests/test_page_view.c:6223` | `static void test_build_video_without_src_ignored(void **state)` |
| `test_build_zero_padding_is_not_a_box` | function | `tests/test_page_view.c:3479` | `static void test_build_zero_padding_is_not_a_box(void **state)` |
| `test_button_content_flows` | function | `tests/test_page_view.c:4089` | `static void test_button_content_flows(void **state)` |
| `test_button_icon_invents_no_label` | function | `tests/test_page_view.c:4074` | `static void test_button_icon_invents_no_label(void **state)` |
| `test_button_submit_proxy` | function | `tests/test_page_view.c:4103` | `static void test_button_submit_proxy(void **state)` |
| `test_button_ua_face_loses_to_author` | function | `tests/test_page_view.c:4128` | `static void test_button_ua_face_loses_to_author(void **state)` |
| `test_checked_boolean_attribute_is_detected` | function | `tests/test_page_view.c:4514` | `static void test_checked_boolean_attribute_is_detected(void **state)` |
| `test_container_defaults` | function | `tests/test_page_view.c:3185` | `static void test_container_defaults(void **state)` |
| `test_counters_mediawiki_counter_set_sections` | function | `tests/test_page_view.c:4571` | `static void test_counters_mediawiki_counter_set_sections(void **state)` |
| `test_flex_item_inline_is_blockified` | function | `tests/test_page_view.c:4438` | `static void test_flex_item_inline_is_blockified(void **state)` |
| `test_float_inner_blocks_keep_breaks` | function | `tests/test_page_view.c:4265` | `static void test_float_inner_blocks_keep_breaks(void **state)` |
| `test_float_pct_width_resolves_once` | function | `tests/test_page_view.c:4640` | `static void test_float_pct_width_resolves_once(void **state)` |
| `test_free_null_and_double` | function | `tests/test_page_view.c:217` | `static void test_free_null_and_double(void **state)` |
| `test_gradient_text_runs` | function | `tests/test_page_view.c:1500` | `static void test_gradient_text_runs(void **state)` |
| `test_grid_line_placement_nested_container_item` | function | `tests/test_page_view.c:4330` | `static void test_grid_line_placement_nested_container_item(void **state)` |
| `test_grid_line_placement_plain_item` | function | `tests/test_page_view.c:4305` | `static void test_grid_line_placement_plain_item(void **state)` |
| `test_hidden_attribute_is_display_none` | function | `tests/test_page_view.c:4282` | `static void test_hidden_attribute_is_display_none(void **state)` |
| `test_hidden_input_keeps_block_break` | function | `tests/test_page_view.c:4024` | `static void test_hidden_input_keeps_block_break(void **state)` |
| `test_inline_level_tag_list_stays_in_line` | function | `tests/test_page_view.c:5641` | `static void test_inline_level_tag_list_stays_in_line(void **state)` |
| `test_inline_pseudo_registers_no_box` | function | `tests/test_page_view.c:4879` | `static void test_inline_pseudo_registers_no_box(void **state)` |
| `test_link_color_inherit` | function | `tests/test_page_view.c:4484` | `static void test_link_color_inherit(void **state)` |
| `test_marker_only_for_list_item_display` | function | `tests/test_page_view.c:5669` | `static void test_marker_only_for_list_item_display(void **state)` |
| `test_mask_reaches_the_box` | function | `tests/test_page_view.c:4782` | `static void test_mask_reaches_the_box(void **state)` |
| `test_new_is_empty` | function | `tests/test_page_view.c:93` | `static void test_new_is_empty(void **state)` |
| `test_oof_before_text_not_left_on_host_box` | function | `tests/test_page_view.c:4823` | `static void test_oof_before_text_not_left_on_host_box(void **state)` |
| `test_pct_padding_generates_box` | function | `tests/test_page_view.c:4498` | `static void test_pct_padding_generates_box(void **state)` |
| `test_phrasing_ua_faces` | function | `tests/test_page_view.c:4150` | `static void test_phrasing_ua_faces(void **state)` |
| `test_pseudo_after_on_element_with_children` | function | `tests/test_page_view.c:5784` | `static void test_pseudo_after_on_element_with_children(void **state)` |
| `test_pseudo_after_on_whitespace_only_no_run` | function | `tests/test_page_view.c:5862` | `static void test_pseudo_after_on_whitespace_only_no_run(void **state)` |
| `test_pseudo_before_escape_end_to_end` | function | `tests/test_page_view.c:5849` | `static void test_pseudo_before_escape_end_to_end(void **state)` |
| `test_pseudo_before_fires_with_nested_text` | function | `tests/test_page_view.c:5876` | `static void test_pseudo_before_fires_with_nested_text(void **state)` |
| `test_pseudo_before_on_element_with_children` | function | `tests/test_page_view.c:5769` | `static void test_pseudo_before_on_element_with_children(void **state)` |
| `test_pseudo_before_on_empty` | function | `tests/test_page_view.c:5756` | `static void test_pseudo_before_on_empty(void **state)` |
| `test_pseudo_before_on_textless_subtree` | function | `tests/test_page_view.c:5833` | `static void test_pseudo_before_on_textless_subtree(void **state)` |
| `test_pseudo_both_before_and_after` | function | `tests/test_page_view.c:5799` | `static void test_pseudo_both_before_and_after(void **state)` |
| `test_pseudo_content_inherits_color` | function | `tests/test_page_view.c:4932` | `static void test_pseudo_content_inherits_color(void **state)` |
| `test_pseudo_display_none_generates_nothing` | function | `tests/test_page_view.c:4861` | `static void test_pseudo_display_none_generates_nothing(void **state)` |
| `test_pseudo_no_content_no_run` | function | `tests/test_page_view.c:5889` | `static void test_pseudo_no_content_no_run(void **state)` |
| `test_root_insets` | function | `tests/test_page_view.c:2602` | `static void test_root_insets(void **state)` |
| `test_set_color_model` | function | `tests/test_page_view.c:1424` | `static void test_set_color_model(void **state)` |
| `test_set_node_id_model` | function | `tests/test_page_view.c:5931` | `static void test_set_node_id_model(void **state)` |
| `test_set_text_style_model` | function | `tests/test_page_view.c:5986` | `static void test_set_text_style_model(void **state)` |
| `test_style_path_matches_uncached_chain` | function | `tests/test_page_view.c:5275` | `static void test_style_path_matches_uncached_chain(void **state)` |
| `test_svg_append_root_attrs` | function | `tests/test_page_view.c:2900` | `static void test_svg_append_root_attrs(void **state)` |
| `test_text_fill_color_runs` | function | `tests/test_page_view.c:1532` | `static void test_text_fill_color_runs(void **state)` |
| `unset` | function | `tests/test_page_view.c:1087` | `* unset (-1) so the render step derives it from the viewBox aspect. */ static void test_build_svg...` |
| `main` | function | `tests/test_pdf_export.c:290` | `int main(void)` |
| `pagination` | function | `tests/test_pdf_export.c:8` | `* deterministic pagination (single/multi page, no row splitting, oversized row,  * gap preservati...` |
| `test_basename_all_separators_fall_back` | function | `tests/test_pdf_export.c:105` | `static void test_basename_all_separators_fall_back(void **state)` |
| `test_basename_collapses_underscores` | function | `tests/test_pdf_export.c:72` | `static void test_basename_collapses_underscores(void **state)` |
| `test_basename_control_bytes_mapped` | function | `tests/test_pdf_export.c:79` | `static void test_basename_control_bytes_mapped(void **state)` |
| `test_basename_dotdot_only_falls_back` | function | `tests/test_pdf_export.c:57` | `static void test_basename_dotdot_only_falls_back(void **state)` |
| `test_basename_empty_and_null_fall_back` | function | `tests/test_pdf_export.c:96` | `static void test_basename_empty_and_null_fall_back(void **state)` |
| `test_basename_length_bound` | function | `tests/test_pdf_export.c:112` | `static void test_basename_length_bound(void **state)` |
| `test_basename_maps_spaces_and_reserved` | function | `tests/test_pdf_export.c:31` | `static void test_basename_maps_spaces_and_reserved(void **state)` |
| `test_basename_neutralizes_traversal` | function | `tests/test_pdf_export.c:49` | `static void test_basename_neutralizes_traversal(void **state)` |
| `test_basename_non_ascii_mapped` | function | `tests/test_pdf_export.c:87` | `static void test_basename_non_ascii_mapped(void **state)` |
| `test_basename_null_out_and_zero_size` | function | `tests/test_pdf_export.c:123` | `static void test_basename_null_out_and_zero_size(void **state)` |
| `test_basename_overflow_fails_closed` | function | `tests/test_pdf_export.c:130` | `static void test_basename_overflow_fails_closed(void **state)` |
| `test_basename_rejects_path_separators` | function | `tests/test_pdf_export.c:39` | `static void test_basename_rejects_path_separators(void **state)` |
| `test_basename_trims_edges` | function | `tests/test_pdf_export.c:64` | `static void test_basename_trims_edges(void **state)` |
| `test_build_path_basic` | function | `tests/test_pdf_export.c:139` | `static void test_build_path_basic(void **state)` |
| `test_build_path_empty_title_fallback` | function | `tests/test_pdf_export.c:162` | `static void test_build_path_empty_title_fallback(void **state)` |
| `test_build_path_ext_hostile_title_contained` | function | `tests/test_pdf_export.c:202` | `static void test_build_path_ext_hostile_title_contained(void **state)` |
| `test_build_path_ext_null_ext` | function | `tests/test_pdf_export.c:194` | `static void test_build_path_ext_null_ext(void **state)` |
| `test_build_path_ext_overflow_fails_closed` | function | `tests/test_pdf_export.c:213` | `static void test_build_path_ext_overflow_fails_closed(void **state)` |
| `test_build_path_ext_png` | function | `tests/test_pdf_export.c:186` | `static void test_build_path_ext_png(void **state)` |
| `test_build_path_hostile_title_contained` | function | `tests/test_pdf_export.c:153` | `static void test_build_path_hostile_title_contained(void **state)` |
| `test_build_path_null_args` | function | `tests/test_pdf_export.c:176` | `static void test_build_path_null_args(void **state)` |
| `test_build_path_overflow_fails_closed` | function | `tests/test_pdf_export.c:169` | `static void test_build_path_overflow_fails_closed(void **state)` |
| `test_build_path_trailing_slash` | function | `tests/test_pdf_export.c:146` | `static void test_build_path_trailing_slash(void **state)` |
| `test_paginate_breaks_without_splitting` | function | `tests/test_pdf_export.c:238` | `static void test_paginate_breaks_without_splitting(void **state)` |
| `test_paginate_invalid_args` | function | `tests/test_pdf_export.c:276` | `static void test_paginate_invalid_args(void **state)` |
| `test_paginate_oversized_row_not_split` | function | `tests/test_pdf_export.c:252` | `static void test_paginate_oversized_row_not_split(void **state)` |
| `test_paginate_preserves_gaps` | function | `tests/test_pdf_export.c:264` | `static void test_paginate_preserves_gaps(void **state)` |
| `test_paginate_single_page` | function | `tests/test_pdf_export.c:223` | `static void test_paginate_single_page(void **state)` |
| `main` | function | `tests/test_perf_trace.c:174` | `int main(void)` |
| `test_elapsed_us_normal` | function | `tests/test_perf_trace.c:89` | `static void test_elapsed_us_normal(void **state)` |
| `test_elapsed_us_underflow_guard` | function | `tests/test_perf_trace.c:95` | `static void test_elapsed_us_underflow_guard(void **state)` |
| `test_format_deterministic_and_only_nonempty_stages` | function | `tests/test_perf_trace.c:115` | `static void test_format_deterministic_and_only_nonempty_stages(void **state)` |
| `test_format_null_or_zero_cap` | function | `tests/test_perf_trace.c:152` | `static void test_format_null_or_zero_cap(void **state)` |
| `test_format_truncates_never_overflows` | function | `tests/test_perf_trace.c:138` | `static void test_format_truncates_never_overflows(void **state)` |
| `test_min_max_median` | function | `tests/test_perf_trace.c:42` | `static void test_min_max_median(void **state)` |
| `test_null_safe` | function | `tests/test_perf_trace.c:163` | `static void test_null_safe(void **state)` |
| `test_ring_wraparound_fifo` | function | `tests/test_perf_trace.c:55` | `static void test_ring_wraparound_fifo(void **state)` |
| `test_single_record` | function | `tests/test_perf_trace.c:28` | `static void test_single_record(void **state)` |
| `test_stage_name` | function | `tests/test_perf_trace.c:101` | `static void test_stage_name(void **state)` |
| `test_stage_out_of_range_is_noop` | function | `tests/test_perf_trace.c:72` | `static void test_stage_out_of_range_is_noop(void **state)` |
| `main` | function | `tests/test_popup_link.c:115` | `int main(void)` |
| `test_gone_cap_still_removes` | function | `tests/test_popup_link.c:91` | `static void test_gone_cap_still_removes(void **state)` |
| `test_gone_notifies_both_sides` | function | `tests/test_popup_link.c:67` | `static void test_gone_notifies_both_sides(void **state)` |
| `test_link_rejects` | function | `tests/test_popup_link.c:49` | `static void test_link_rejects(void **state)` |
| `test_route_both_ways` | function | `tests/test_popup_link.c:13` | `static void test_route_both_ways(void **state)` |
| `test_target_admits_shared_rule` | function | `tests/test_popup_link.c:102` | `static void test_target_admits_shared_rule(void **state)` |
| `test_unlinked_routes_fail` | function | `tests/test_popup_link.c:33` | `static void test_unlinked_routes_fail(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_pq_seal.c:1` | `#define _GNU_SOURCE` |
| `main` | function | `tests/test_pq_seal.c:95` | `int main(void)` |
| `test_each_seal_is_fresh` | function | `tests/test_pq_seal.c:31` | `static void test_each_seal_is_fresh(void **state)` |
| `test_export_import_keeps_decapsulation` | function | `tests/test_pq_seal.c:77` | `static void test_export_import_keeps_decapsulation(void **state)` |
| `test_format_errors` | function | `tests/test_pq_seal.c:65` | `static void test_format_errors(void **state)` |
| `test_requires_both_secrets_and_detects_tamper` | function | `tests/test_pq_seal.c:44` | `static void test_requires_both_secrets_and_detects_tamper(void **state)` |
| `test_seal_open_roundtrip` | function | `tests/test_pq_seal.c:12` | `static void test_seal_open_roundtrip(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_prefetch.c:5` | `#define _POSIX_C_SOURCE` |
| `bare_fetch` | function | `tests/test_prefetch.c:354` | `static int bare_fetch(void *ctx, const char *method, const char *url,                       const...` |
| `barrier` | type_alias | `tests/test_prefetch.c:147` | `typedef struct fake_ctx { pthread_barrier_t barrier;` |
| `fake_ctx` | struct | `tests/test_prefetch.c:147` | `` |
| `fake_fetch` | function | `tests/test_prefetch.c:156` | `static int fake_fetch(void *vctx, const char *method, const char *url,                       cons...` |
| `graph_fetch` | function | `tests/test_prefetch.c:341` | `static int graph_fetch(void *ctx, const char *method, const char *url,                        con...` |
| `main` | function | `tests/test_prefetch.c:416` | `int main(void)` |
| `test_find_importmap` | function | `tests/test_prefetch.c:387` | `static void test_find_importmap(void **state)` |
| `test_pool_finish_unconsumed_and_empty` | function | `tests/test_prefetch.c:255` | `static void test_pool_finish_unconsumed_and_empty(void **state)` |
| `test_pool_follows_module_graph` | function | `tests/test_prefetch.c:367` | `static void test_pool_follows_module_graph(void **state)` |
| `test_pool_miss_consume_and_failure` | function | `tests/test_prefetch.c:212` | `static void test_pool_miss_consume_and_failure(void **state)` |
| `test_pool_parallel_fetch_and_take` | function | `tests/test_prefetch.c:174` | `static void test_pool_parallel_fetch_and_take(void **state)` |
| `test_pool_start_page_import_map` | function | `tests/test_prefetch.c:399` | `static void test_pool_start_page_import_map(void **state)` |
| `test_pooled_fetch_adapter` | function | `tests/test_prefetch.c:276` | `static void test_pooled_fetch_adapter(void **state)` |
| `test_scan_basic_stylesheet_and_script` | function | `tests/test_prefetch.c:32` | `static void test_scan_basic_stylesheet_and_script(void **state)` |
| `test_scan_imports_static_only` | function | `tests/test_prefetch.c:319` | `static void test_scan_imports_static_only(void **state)` |
| `test_scan_null_args` | function | `tests/test_prefetch.c:22` | `static void test_scan_null_args(void **state)` |
| `test_scan_ref_cap` | function | `tests/test_prefetch.c:125` | `static void test_scan_ref_cap(void **state)` |
| `test_scan_skips_classic_async_scripts` | function | `tests/test_prefetch.c:52` | `static void test_scan_skips_classic_async_scripts(void **state)` |
| `_POSIX_C_SOURCE` | macro | `tests/test_prefs.c:9` | `#define _POSIX_C_SOURCE` |
| `main` | function | `tests/test_prefs.c:424` | `int main(void)` |
| `test_bookmark_toggle_and_cap` | function | `tests/test_prefs.c:267` | `static void test_bookmark_toggle_and_cap(void **state)` |
| `test_bookmarks_page_escapes` | function | `tests/test_prefs.c:375` | `static void test_bookmarks_page_escapes(void **state)` |
| `test_format_null_args` | function | `tests/test_prefs.c:412` | `static void test_format_null_args(void **state)` |
| `test_history_dedup_and_evict` | function | `tests/test_prefs.c:295` | `static void test_history_dedup_and_evict(void **state)` |
| `test_hostile_title_cleaned` | function | `tests/test_prefs.c:237` | `static void test_hostile_title_cleaned(void **state)` |
| `test_init_defaults` | function | `tests/test_prefs.c:25` | `static void test_init_defaults(void **state)` |
| `test_invalid_urls_rejected` | function | `tests/test_prefs.c:209` | `static void test_invalid_urls_rejected(void **state)` |
| `test_parse_bad_magic` | function | `tests/test_prefs.c:140` | `static void test_parse_bad_magic(void **state)` |
| `test_parse_clamps_out_of_range` | function | `tests/test_prefs.c:187` | `static void test_parse_clamps_out_of_range(void **state)` |
| `test_parse_too_large` | function | `tests/test_prefs.c:156` | `static void test_parse_too_large(void **state)` |
| `test_parse_unknown_and_malformed_skipped` | function | `tests/test_prefs.c:165` | `static void test_parse_unknown_and_malformed_skipped(void **state)` |
| `test_roundtrip` | function | `tests/test_prefs.c:80` | `static void test_roundtrip(void **state)` |
| `test_suggest_priorities` | function | `tests/test_prefs.c:320` | `static void test_suggest_priorities(void **state)` |
| `fresh` | function | `tests/test_pres_hints.c:19` | `static css_style fresh(void)` |
| `get` | function | `tests/test_pres_hints.c:13` | `static const char *get(void *ctx, const char *name, size_t *len)` |
| `kv` | struct | `tests/test_pres_hints.c:11` | `` |
| `main` | function | `tests/test_pres_hints.c:241` | `int main(void)` |
| `test_bgcolor_and_quirks` | function | `tests/test_pres_hints.c:132` | `static void test_bgcolor_and_quirks(void **state)` |
| `test_cell_hints` | function | `tests/test_pres_hints.c:93` | `static void test_cell_hints(void **state)` |
| `test_cellpadding` | function | `tests/test_pres_hints.c:211` | `static void test_cellpadding(void **state)` |
| `test_cellspacing` | function | `tests/test_pres_hints.c:188` | `static void test_cellspacing(void **state)` |
| `test_center_and_block_align` | function | `tests/test_pres_hints.c:106` | `static void test_center_and_block_align(void **state)` |
| `test_css_wins` | function | `tests/test_pres_hints.c:72` | `static void test_css_wins(void **state)` |
| `test_dimension` | function | `tests/test_pres_hints.c:28` | `static void test_dimension(void **state)` |
| `test_fail_closed` | function | `tests/test_pres_hints.c:162` | `static void test_fail_closed(void **state)` |
| `test_nonneg` | function | `tests/test_pres_hints.c:176` | `static void test_nonneg(void **state)` |
| `test_table_width_and_centering` | function | `tests/test_pres_hints.c:49` | `static void test_table_width_and_centering(void **state)` |
| `_GNU_SOURCE` | macro | `tests/test_profile.c:9` | `#define _GNU_SOURCE` |
| `dir` | type_alias | `tests/test_profile.c:27` | `typedef struct fixture { char dir[64];` |
| `file_size` | function | `tests/test_profile.c:64` | `static size_t file_size(const char *path)` |
| `fixture` | struct | `tests/test_profile.c:28` | `` |
| `main` | function | `tests/test_profile.c:278` | `int main(void)` |
| `path_of` | function | `tests/test_profile.c:60` | `static void path_of(const fixture *f, const char *name, char *out, size_t cap)` |
| `setup` | function | `tests/test_profile.c:30` | `static int setup(void **state)` |
| `teardown` | function | `tests/test_profile.c:39` | `static int teardown(void **state)` |
| `test_first_launch_defaults` | function | `tests/test_profile.c:115` | `static void test_first_launch_defaults(void **state)` |
| `test_foreign_key_auth_fails` | function | `tests/test_profile.c:236` | `static void test_foreign_key_auth_fails(void **state)` |
| `test_nothing_readable_on_disk` | function | `tests/test_profile.c:174` | `static void test_nothing_readable_on_disk(void **state)` |
| `test_null_and_not_ready` | function | `tests/test_profile.c:261` | `static void test_null_and_not_ready(void **state)` |
| `test_open_bad_dir` | function | `tests/test_profile.c:103` | `static void test_open_bad_dir(void **state)` |
| `test_open_creates_keyfile` | function | `tests/test_profile.c:72` | `static void test_open_creates_keyfile(void **state)` |
| `test_open_rejects_corrupt_keyfile` | function | `tests/test_profile.c:89` | `static void test_open_rejects_corrupt_keyfile(void **state)` |
| `test_save_load_roundtrip_two_ctx` | function | `tests/test_profile.c:128` | `static void test_save_load_roundtrip_two_ctx(void **state)` |
| `test_tampered_blob_auth_fails` | function | `tests/test_profile.c:204` | `static void test_tampered_blob_auth_fails(void **state)` |
| `caps_images_on` | function | `tests/test_render_doc.c:28` | `static rdp_caps caps_images_on(void)` |
| `first_kind` | function | `tests/test_render_doc.c:35` | `static const rd_block *first_kind(const rd_doc *d, rd_kind k)` |
| `main` | function | `tests/test_render_doc.c:890` | `int main(void)` |
| `test_author_color_gated_by_css` | function | `tests/test_render_doc.c:403` | `static void test_author_color_gated_by_css(void **state)` |
| `test_block_tag_total` | function | `tests/test_render_doc.c:824` | `static void test_block_tag_total(void **state)` |
| `test_build_null_out` | function | `tests/test_render_doc.c:44` | `static void test_build_null_out(void **state)` |
| `test_build_null_view_is_empty` | function | `tests/test_render_doc.c:51` | `static void test_build_null_view_is_empty(void **state)` |
| `test_caret_color_gated_on_input` | function | `tests/test_render_doc.c:537` | `static void test_caret_color_gated_on_input(void **state)` |
| `test_cont_item_carried_by_default` | function | `tests/test_render_doc.c:659` | `static void test_cont_item_carried_by_default(void **state)` |
| `test_container_carried_by_default` | function | `tests/test_render_doc.c:627` | `static void test_container_carried_by_default(void **state)` |
| `test_emphasis_propagates` | function | `tests/test_render_doc.c:94` | `static void test_emphasis_propagates(void **state)` |
| `test_flex_item_carried_by_default` | function | `tests/test_render_doc.c:728` | `static void test_flex_item_carried_by_default(void **state)` |
| `test_flex_wrap_align_row_gap_carried_by_default` | function | `tests/test_render_doc.c:776` | `static void test_flex_wrap_align_row_gap_carried_by_default(void **state)` |
| `test_float_carried_by_default` | function | `tests/test_render_doc.c:692` | `static void test_float_carried_by_default(void **state)` |
| `test_free_null_and_double` | function | `tests/test_render_doc.c:393` | `static void test_free_null_and_double(void **state)` |
| `test_heading_level_of_link` | function | `tests/test_render_doc.c:808` | `static void test_heading_level_of_link(void **state)` |
| `test_heading_paragraph_link` | function | `tests/test_render_doc.c:64` | `static void test_heading_paragraph_link(void **state)` |
| `test_href_sanitised` | function | `tests/test_render_doc.c:353` | `static void test_href_sanitised(void **state)` |
| `test_image_data_url_allowed_no_top` | function | `tests/test_render_doc.c:302` | `static void test_image_data_url_allowed_no_top(void **state)` |
| `test_image_data_url_allowed_remote_top` | function | `tests/test_render_doc.c:284` | `static void test_image_data_url_allowed_remote_top(void **state)` |
| `test_image_data_url_disabled_by_default` | function | `tests/test_render_doc.c:315` | `static void test_image_data_url_disabled_by_default(void **state)` |
| `test_image_data_url_percent_encoded_allowed` | function | `tests/test_render_doc.c:331` | `static void test_image_data_url_percent_encoded_allowed(void **state)` |
| `test_image_label_total` | function | `tests/test_render_doc.c:380` | `static void test_image_label_total(void **state)` |
| `test_image_off_emits_notice_and_blocked` | function | `tests/test_render_doc.c:125` | `static void test_image_off_emits_notice_and_blocked(void **state)` |
| `test_image_on_allows_normal` | function | `tests/test_render_doc.c:188` | `static void test_image_on_allows_normal(void **state)` |
| `test_image_on_blocks_non_https` | function | `tests/test_render_doc.c:249` | `static void test_image_on_blocks_non_https(void **state)` |
| `test_image_on_blocks_tracker` | function | `tests/test_render_doc.c:236` | `static void test_image_on_blocks_tracker(void **state)` |
| `test_image_on_resolves_doc_relative_src` | function | `tests/test_render_doc.c:222` | `static void test_image_on_resolves_doc_relative_src(void **state)` |
| `test_image_on_resolves_relative_src` | function | `tests/test_render_doc.c:206` | `static void test_image_on_resolves_relative_src(void **state)` |
| `test_image_rendering_gated_on_image` | function | `tests/test_render_doc.c:508` | `static void test_image_rendering_gated_on_image(void **state)` |
| `test_input_label_total` | function | `tests/test_render_doc.c:602` | `static void test_input_label_total(void **state)` |
| `test_input_passthrough` | function | `tests/test_render_doc.c:567` | `static void test_input_passthrough(void **state)` |
| `test_kind_name_total` | function | `tests/test_render_doc.c:370` | `static void test_kind_name_total(void **state)` |
| `test_no_images_no_notice` | function | `tests/test_render_doc.c:174` | `static void test_no_images_no_notice(void **state)` |
| `test_node_id_carried_by_default` | function | `tests/test_render_doc.c:860` | `static void test_node_id_carried_by_default(void **state)` |
| `test_node_id_carried_on_input` | function | `tests/test_render_doc.c:875` | `static void test_node_id_carried_on_input(void **state)` |
| `test_text_ext_2026_07_10_batch_gated_by_css` | function | `tests/test_render_doc.c:468` | `static void test_text_ext_2026_07_10_batch_gated_by_css(void **state)` |
| `test_text_overflow_word_break_gated_by_css` | function | `tests/test_render_doc.c:433` | `static void test_text_overflow_word_break_gated_by_css(void **state)` |
| `caps_images_on` | function | `tests/test_render_policy.c:90` | `static rdp_caps caps_images_on(void)` |
| `consulted` | function | `tests/test_render_policy.c:76` | `* is not even consulted (a bogus URL still yields BLOCK_DISABLED). */ assert_int_equal( rdp_image_decision(off...` |
| `main` | function | `tests/test_render_policy.c:243` | `int main(void)` |
| `test_caps_safe_is_all_off` | function | `tests/test_render_policy.c:18` | `static void test_caps_safe_is_all_off(void **state)` |
| `test_caps_zero_value_is_safe` | function | `tests/test_render_policy.c:26` | `static void test_caps_zero_value_is_safe(void **state)` |
| `test_image_allow_cross_site_when_enabled` | function | `tests/test_render_policy.c:108` | `static void test_image_allow_cross_site_when_enabled(void **state)` |
| `test_image_allow_data_url` | function | `tests/test_render_policy.c:164` | `static void test_image_allow_data_url(void **state)` |
| `test_image_allow_same_site` | function | `tests/test_render_policy.c:96` | `static void test_image_allow_same_site(void **state)` |
| `test_image_block_invalid` | function | `tests/test_render_policy.c:142` | `static void test_image_block_invalid(void **state)` |
| `test_image_block_scheme` | function | `tests/test_render_policy.c:134` | `static void test_image_block_scheme(void **state)` |
| `test_image_block_tracker` | function | `tests/test_render_policy.c:119` | `static void test_image_block_tracker(void **state)` |
| `test_image_data_url_disabled_by_default` | function | `tests/test_render_policy.c:183` | `static void test_image_data_url_disabled_by_default(void **state)` |
| `test_image_data_url_malformed_is_invalid` | function | `tests/test_render_policy.c:191` | `static void test_image_data_url_malformed_is_invalid(void **state)` |
| `test_image_disabled_by_default` | function | `tests/test_render_policy.c:72` | `static void test_image_disabled_by_default(void **state)` |
| `test_image_disabled_precedence` | function | `tests/test_render_policy.c:209` | `static void test_image_disabled_precedence(void **state)` |
| `test_images_warning_present` | function | `tests/test_render_policy.c:234` | `static void test_images_warning_present(void **state)` |
| `test_img_reason_total_and_stable` | function | `tests/test_render_policy.c:219` | `static void test_img_reason_total_and_stable(void **state)` |
| `test_tracking_pixel_normal` | function | `tests/test_render_policy.c:52` | `static void test_tracking_pixel_normal(void **state)` |
| `test_tracking_pixel_tiny` | function | `tests/test_render_policy.c:37` | `static void test_tracking_pixel_tiny(void **state)` |
| `test_tracking_pixel_unknown` | function | `tests/test_render_policy.c:62` | `static void test_tracking_pixel_unknown(void **state)` |
| `test_tracking_pixel_zero_area` | function | `tests/test_render_policy.c:45` | `static void test_tracking_pixel_zero_area(void **state)` |
| `main` | function | `tests/test_renderer.c:93` | `int main(void)` |
| `test_render_basic` | function | `tests/test_renderer.c:27` | `static void test_render_basic(void **state)` |
| `test_render_binary_does_not_crash_parent` | function | `tests/test_renderer.c:63` | `static void test_render_binary_does_not_crash_parent(void **state)` |
| `test_render_multiple_independent` | function | `tests/test_renderer.c:74` | `static void test_render_multiple_independent(void **state)` |
| `test_render_null_args` | function | `tests/test_renderer.c:48` | `static void test_render_null_args(void **state)` |
| `test_render_strips_script` | function | `tests/test_renderer.c:39` | `static void test_render_strips_script(void **state)` |
| `test_render_too_large` | function | `tests/test_renderer.c:55` | `static void test_render_too_large(void **state)` |
| `test_result_free_null_and_double` | function | `tests/test_renderer.c:84` | `static void test_result_free_null_and_double(void **state)` |
| `main` | function | `tests/test_request_policy.c:212` | `int main(void)` |
| `test_evaluate_allow_same_site` | function | `tests/test_request_policy.c:106` | `static void test_evaluate_allow_same_site(void **state)` |
| `test_evaluate_block_invalid` | function | `tests/test_request_policy.c:129` | `static void test_evaluate_block_invalid(void **state)` |
| `test_evaluate_block_scheme` | function | `tests/test_request_policy.c:121` | `static void test_evaluate_block_scheme(void **state)` |
| `test_evaluate_block_third_party` | function | `tests/test_request_policy.c:113` | `static void test_evaluate_block_third_party(void **state)` |
| `test_hdr_caps_and_args` | function | `tests/test_request_policy.c:191` | `static void test_hdr_caps_and_args(void **state)` |
| `test_hdr_drops_forbidden_and_identity` | function | `tests/test_request_policy.c:157` | `static void test_hdr_drops_forbidden_and_identity(void **state)` |
| `test_hdr_first_duplicate_wins` | function | `tests/test_request_policy.c:184` | `static void test_hdr_first_duplicate_wins(void **state)` |
| `test_hdr_keeps_application_headers` | function | `tests/test_request_policy.c:142` | `static void test_hdr_keeps_application_headers(void **state)` |
| `test_hdr_rejects_malformed` | function | `tests/test_request_policy.c:171` | `static void test_hdr_rejects_malformed(void **state)` |
| `test_host_of_basic` | function | `tests/test_request_policy.c:19` | `static void test_host_of_basic(void **state)` |
| `test_host_of_invalid` | function | `tests/test_request_policy.c:30` | `static void test_host_of_invalid(void **state)` |
| `test_host_of_overflow` | function | `tests/test_request_policy.c:38` | `static void test_host_of_overflow(void **state)` |
| `test_same_site` | function | `tests/test_request_policy.c:92` | `static void test_same_site(void **state)` |
| `test_site_of` | function | `tests/test_request_policy.c:46` | `static void test_site_of(void **state)` |
| `test_site_of_multi_suffix` | function | `tests/test_request_policy.c:59` | `static void test_site_of_multi_suffix(void **state)` |
| `test_site_of_psl` | function | `tests/test_request_policy.c:71` | `static void test_site_of_psl(void **state)` |
| `main` | function | `tests/test_scroll_req.c:188` | `int main(void)` |
| `test_decode_rejects` | function | `tests/test_scroll_req.c:152` | `static void test_decode_rejects(void **state)` |
| `test_element_blocks` | function | `tests/test_scroll_req.c:37` | `static void test_element_blocks(void **state)` |
| `test_element_nearest` | function | `tests/test_scroll_req.c:53` | `static void test_element_nearest(void **state)` |
| `test_encode_decode_roundtrip` | function | `tests/test_scroll_req.c:125` | `static void test_encode_decode_roundtrip(void **state)` |
| `test_padding_and_margin` | function | `tests/test_scroll_req.c:71` | `static void test_padding_and_margin(void **state)` |
| `test_smooth` | function | `tests/test_scroll_req.c:176` | `static void test_smooth(void **state)` |
| `test_target_rejects` | function | `tests/test_scroll_req.c:100` | `static void test_target_rejects(void **state)` |
| `test_to_and_by_clamped` | function | `tests/test_scroll_req.c:16` | `static void test_to_and_by_clamped(void **state)` |
| `view` | function | `tests/test_scroll_req.c:12` | `static srq_view view(double scroll, double max, double h)` |
| `allowlist` | function | `tests/test_secure_fetch.c:324` | `* allowlist (spec/browser.md 3c). */ assert_int_equal(sf_fallback_policy(SF_ERR_CANCELLED, SF_POLICY_PQ_HYBRID_KE...` |
| `bk_load` | function | `tests/test_secure_fetch.c:345` | `static int bk_load(void *c, const char *from, time_t now, char *out, size_t cap)` |
| `bk_save` | function | `tests/test_secure_fetch.c:339` | `static void bk_save(void *c, const char *from, const char *to, time_t now)` |
| `main` | function | `tests/test_secure_fetch.c:748` | `int main(void)` |
| `test_chain_hybrid_allows_classical` | function | `tests/test_secure_fetch.c:173` | `static void test_chain_hybrid_allows_classical(void **state)` |
| `test_chain_permissive_allows_weak_certs` | function | `tests/test_secure_fetch.c:190` | `static void test_chain_permissive_allows_weak_certs(void **state)` |
| `test_chain_rejects_null` | function | `tests/test_secure_fetch.c:211` | `static void test_chain_rejects_null(void **state)` |
| `test_chain_rejects_sha1_in_any_policy` | function | `tests/test_secure_fetch.c:181` | `static void test_chain_rejects_sha1_in_any_policy(void **state)` |
| `test_chain_rejects_weak_rsa` | function | `tests/test_secure_fetch.c:203` | `static void test_chain_rejects_weak_rsa(void **state)` |
| `test_chain_strict_accepts_pq` | function | `tests/test_secure_fetch.c:165` | `static void test_chain_strict_accepts_pq(void **state)` |
| `test_chain_strict_rejects_classical` | function | `tests/test_secure_fetch.c:156` | `static void test_chain_strict_rejects_classical(void **state)` |
| `test_config_blend_fields_default_null` | function | `tests/test_secure_fetch.c:43` | `static void test_config_blend_fields_default_null(void **state)` |
| `test_cookie_jar_put_and_header` | function | `tests/test_secure_fetch.c:644` | `static void test_cookie_jar_put_and_header(void **state)` |
| `test_cookie_line_matches_pure` | function | `tests/test_secure_fetch.c:608` | `static void test_cookie_line_matches_pure(void **state)` |
| `test_default_groups_offer_p384` | function | `tests/test_secure_fetch.c:37` | `static void test_default_groups_offer_p384(void **state)` |
| `test_enforce_all_good_hybrid` | function | `tests/test_secure_fetch.c:225` | `static void test_enforce_all_good_hybrid(void **state)` |
| `test_enforce_allow_classical_ke` | function | `tests/test_secure_fetch.c:268` | `static void test_enforce_allow_classical_ke(void **state)` |
| `test_enforce_allowlisted_insecure` | function | `tests/test_secure_fetch.c:287` | `static void test_enforce_allowlisted_insecure(void **state)` |
| `test_enforce_checks_group_after_version` | function | `tests/test_secure_fetch.c:240` | `static void test_enforce_checks_group_after_version(void **state)` |
| `test_enforce_checks_version_first` | function | `tests/test_secure_fetch.c:231` | `static void test_enforce_checks_version_first(void **state)` |
| `test_enforce_fails_closed_on_null_chain` | function | `tests/test_secure_fetch.c:248` | `static void test_enforce_fails_closed_on_null_chain(void **state)` |
| `test_enforce_strict_requires_pq_chain` | function | `tests/test_secure_fetch.c:255` | `static void test_enforce_strict_requires_pq_chain(void **state)` |
| `test_fallback_ladder_is_shared_and_ordered` | function | `tests/test_secure_fetch.c:309` | `static void test_fallback_ladder_is_shared_and_ordered(void **state)` |
| `test_get_follow_null_args` | function | `tests/test_secure_fetch.c:564` | `static void test_get_follow_null_args(void **state)` |
| `test_get_null_args` | function | `tests/test_secure_fetch.c:573` | `static void test_get_null_args(void **state)` |
| `test_group_accepts_hybrid` | function | `tests/test_secure_fetch.c:147` | `static void test_group_accepts_hybrid(void **state)` |
| `test_group_rejects_classical` | function | `tests/test_secure_fetch.c:133` | `static void test_group_rejects_classical(void **state)` |
| `test_group_rejects_pure_pq` | function | `tests/test_secure_fetch.c:140` | `static void test_group_rejects_pure_pq(void **state)` |
| `test_header_value_reads_named_header` | function | `tests/test_secure_fetch.c:409` | `static void test_header_value_reads_named_header(void **state)` |
| `test_header_value_rejects_other_empty_and_oversize` | function | `tests/test_secure_fetch.c:420` | `static void test_header_value_rejects_other_empty_and_oversize(void **state)` |
| `test_location_is_case_insensitive_and_trims` | function | `tests/test_secure_fetch.c:441` | `static void test_location_is_case_insensitive_and_trims(void **state)` |
| `test_location_parses_value` | function | `tests/test_secure_fetch.c:433` | `static void test_location_parses_value(void **state)` |
| `test_location_rejects_non_location_and_empty` | function | `tests/test_secure_fetch.c:451` | `static void test_location_rejects_non_location_and_empty(void **state)` |
| `test_location_rejects_overflow` | function | `tests/test_secure_fetch.c:463` | `static void test_location_rejects_overflow(void **state)` |
| `test_post_null_args` | function | `tests/test_secure_fetch.c:582` | `static void test_post_null_args(void **state)` |
| `test_rcache_backing_persists_and_serves_after_ram_loss` | function | `tests/test_secure_fetch.c:352` | `static void test_rcache_backing_persists_and_serves_after_ram_loss(void **state)` |
| `test_rcache_remembers_permanent_redirects` | function | `tests/test_secure_fetch.c:370` | `static void test_rcache_remembers_permanent_redirects(void **state)` |
| `test_redirect_code_recognizes_3xx` | function | `tests/test_secure_fetch.c:389` | `static void test_redirect_code_recognizes_3xx(void **state)` |
| `test_redirect_code_rejects_others` | function | `tests/test_secure_fetch.c:398` | `static void test_redirect_code_rejects_others(void **state)` |
| `test_resolve_absolute_https` | function | `tests/test_secure_fetch.c:472` | `static void test_resolve_absolute_https(void **state)` |
| `test_resolve_absolute_path` | function | `tests/test_secure_fetch.c:506` | `static void test_resolve_absolute_path(void **state)` |
| `test_resolve_null_args` | function | `tests/test_secure_fetch.c:530` | `static void test_resolve_null_args(void **state)` |
| `test_resolve_refuses_dangerous_schemes` | function | `tests/test_secure_fetch.c:487` | `static void test_resolve_refuses_dangerous_schemes(void **state)` |

Next: [SYMBOLS_p20.md](SYMBOLS_p20.md)
