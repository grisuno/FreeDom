# Symbols (page 30 of 33)
Previous: [SYMBOLS_p29.md](SYMBOLS_p29.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `test_policy_allows_safe` | function | `tests/test_os_sandbox.c:43` | `static void test_policy_allows_safe(void **state)` |
| `test_policy_denies_dangerous` | function | `tests/test_os_sandbox.c:51` | `static void test_policy_denies_dangerous(void **state)` |
| `test_policy_denies_io_uring` | function | `tests/test_os_sandbox.c:64` | `static void test_policy_denies_io_uring(void **state)` |
| `test_policy_size` | function | `tests/test_os_sandbox.c:71` | `static void test_policy_size(void **state)` |
| `test_prot_allowed_wx` | function | `tests/test_os_sandbox.c:191` | `static void test_prot_allowed_wx(void **state)` |
| `PNG1` | macro | `tests/test_page_load.c:21` | `#define PNG1` |
| `_GNU_SOURCE` | macro | `tests/test_page_load.c:2` | `#define _GNU_SOURCE` |
| `after` | function | `tests/test_page_load.c:96` | `static int after(void *ctx)` |
| `css_fetch` | function | `tests/test_page_load.c:139` | `static int css_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st...` |
| `load_with_preview` | function | `tests/test_page_load.c:192` | `static seen load_with_preview(const char *script_src)` |
| `main` | function | `tests/test_page_load.c:269` | `int main(int argc, char **argv)` |
| `n` | type_alias | `tests/test_page_load.c:136` | `typedef struct seen { int n;` |
| `next` | function | `tests/test_page_load.c:37` | `static il_result *next(int fd)` |
| `no_fetch` | function | `tests/test_page_load.c:29` | `static int no_fetch(void *ctx, const char *m, const char *url, const char *b, size_t bl, int *st,...` |
| `note_free` | function | `tests/test_page_load.c:73` | `static void note_free(void *ctx)` |
| `now_s` | function | `tests/test_page_load.c:23` | `static double now_s(void)` |
| `on_preview` | function | `tests/test_page_load.c:181` | `static void on_preview(void *ctx, char *title, pv_view *v)` |
| `seen` | struct | `tests/test_page_load.c:137` | `` |
| `test_a_load_is_cancelled_while_its_script_runs` | function | `tests/test_page_load.c:98` | `static void test_a_load_is_cancelled_while_its_script_runs(void **state)` |
| `test_a_load_returns_the_page` | function | `tests/test_page_load.c:120` | `static void test_a_load_returns_the_page(void **state)` |
| `test_closing_a_loader_never_waits` | function | `tests/test_page_load.c:75` | `static void test_closing_a_loader_never_waits(void **state)` |
| `test_images_arrive_decoded` | function | `tests/test_page_load.c:45` | `static void test_images_arrive_decoded(void **state)` |
| `test_input_job_and_dispose` | function | `tests/test_page_load.c:230` | `static void test_input_job_and_dispose(void **state)` |
| `test_kept_sheets_carry_their_url` | function | `tests/test_page_load.c:152` | `static void test_kept_sheets_carry_their_url(void **state)` |
| `test_preview_comes_before_the_scripts` | function | `tests/test_page_load.c:217` | `static void test_preview_comes_before_the_scripts(void **state)` |
| `main` | function | `tests/test_page_menu.c:83` | `int main(void)` |
| `show` | function | `tests/test_page_menu.c:13` | `static const char *show(const pm_ctx *c, const pm_ext *x, size_t nx, double h)` |
| `test_extensions` | function | `tests/test_page_menu.c:48` | `static void test_extensions(void **state)` |
| `test_geometry` | function | `tests/test_page_menu.c:66` | `static void test_geometry(void **state)` |
| `test_groups` | function | `tests/test_page_menu.c:25` | `static void test_groups(void **state)` |
| `BOX` | macro | `tests/test_page_view.c:7413` | `#define BOX(t)` |
| `CSS_FONT_PCT` | macro | `tests/test_page_view.c:33` | `#define CSS_FONT_PCT` |
| `ancestor` | function | `tests/test_page_view.c:3382` | `* wrapper to its positioned ancestor (Reddit's Apple sign-in overlay). Read as the width (315 px)...` |
| `applies` | function | `tests/test_page_view.c:6569` | `* <style>: an extern rule applies (presentation and display:none alike);` |
| `box_of_run_with_bg` | function | `tests/test_page_view.c:5248` | `static const pv_box_def *box_of_run_with_bg(const pv_view *v, int bg)` |
| `break` | function | `tests/test_page_view.c:770` | `* block break (from entering <p>);` |
| `collect_elements` | function | `tests/test_page_view.c:6284` | `static void collect_elements(lxb_dom_node_t *n, lxb_dom_element_t **out, size_t *cnt, size_t cap)` |
| `count_empty_lines` | function | `tests/test_page_view.c:4951` | `static int count_empty_lines(const pv_view *v)` |
| `count_inputs` | function | `tests/test_page_view.c:4692` | `static size_t count_inputs(const pv_view *v, int type)` |
| `dropped` | function | `tests/test_page_view.c:436` | `* either flank is dropped (the inter-cell rule above stays). */ static void test_build_table_inli...` |
| `find_image` | function | `tests/test_page_view.c:62` | `static const pv_run *find_image(const pv_view *v, const char *src)` |
| `find_input` | function | `tests/test_page_view.c:4566` | `static const pv_run *find_input(const pv_view *v, const char *name)` |
| `find_link` | function | `tests/test_page_view.c:80` | `static const pv_run *find_link(const pv_view *v, const char *href)` |
| `find_sub` | function | `tests/test_page_view.c:53` | `static const pv_run *find_sub(const pv_view *v, const char *sub)` |
| `find_svg` | function | `tests/test_page_view.c:88` | `static const pv_run *find_svg(const pv_view *v)` |
| `find_text` | function | `tests/test_page_view.c:44` | `static const pv_run *find_text(const pv_view *v, const char *text)` |
| `find_video` | function | `tests/test_page_view.c:71` | `static const pv_run *find_video(const pv_view *v, const char *src)` |
| `float_id` | function | `tests/test_page_view.c:2215` | `* A run inside a float nested in another float reports the inner element as * float_id (unchanged) plus the outer...` |
| `form` | function | `tests/test_page_view.c:4632` | `* invisible PV_IN_SUBMIT_BOX proxy carries the form (spec/page_view.md). */ assert_non_null(find_text(v, "Log in"));` |
| `height` | function | `tests/test_page_view.c:6543` | `* real height (jkanime's donghuas/ovas panes are display:none, yet all their  * thumbnails flowed...` |
| `ids_probe` | struct | `tests/test_page_view.c:1965` | `` |
| `ids_probe_fn` | function | `tests/test_page_view.c:1966` | `static dom_node_id ids_probe_fn(void *ctx, const void *native)` |
| `input_label_of` | function | `tests/test_page_view.c:4716` | `static const char *input_label_of(const pv_view *v, size_t nth)` |
| `it` | function | `tests/test_page_view.c:701` | `* the rest of the row share it (so an overflowing table degrades to one row per * line, not one blob). */...` |
| `line` | function | `tests/test_page_view.c:2684` | `* contiguous item run and dropped every cell onto its own line (Wikipedia's sister  * projects ta...` |
| `main` | function | `tests/test_page_view.c:7535` | `int main(void)` |
| `margin` | function | `tests/test_page_view.c:5378` | `* inline box of its own that carries the margin (CSS 2.1 12.1: the pseudo is a box whose  * style...` |
| `opt_is` | function | `tests/test_page_view.c:7502` | `static int opt_is(const sm_opt *o, const char *value, const char *label, unsigned flags, int index)` |
| `ordinal` | function | `tests/test_page_view.c:2517` | `* cont_item ordinal (they are one flex/grid item and must flow together in one * cell);` |
| `parse` | function | `tests/test_page_view.c:36` | `static hp_document *parse(const char *html)` |
| `reverted` | function | `tests/test_page_view.c:6529` | `* behavior of treating inline display:none as visible when JS is off * was reverted (commit 897f414 regression)...` |
| `run_with_text` | function | `tests/test_page_view.c:5318` | `static const pv_run *run_with_text(const pv_view *v, const char *text)` |
| `scales` | function | `tests/test_page_view.c:6445` | `* value the UA rule scales (tanda 19). */ static void test_build_heading_own_relative_size_replac...` |
| `short` | function | `tests/test_page_view.c:2401` | `* heading came out two thirds short (and its UA margin with it, once it had a box). */ static voi...` |
| `size` | function | `tests/test_page_view.c:839` | `* size (~100px) instead of the CSS 40px, blowing up flex rows (slashdot socials). */ static void ...` |
| `styled` | function | `tests/test_page_view.c:855` | `static pv_view *styled(hp_document *doc, const char *css)` |
| `table` | function | `tests/test_page_view.c:7352` | `* table (the cache replays the root matcher), and must equal the uncached build. */ static void t...` |
| `test_after_box_on_empty_element` | function | `tests/test_page_view.c:5906` | `static void test_after_box_on_empty_element(void **state)` |
| `test_after_content_stays_in_flex_item` | function | `tests/test_page_view.c:5883` | `static void test_after_content_stays_in_flex_item(void **state)` |
| `test_append_copies_fields` | function | `tests/test_page_view.c:107` | `static void test_append_copies_fields(void **state)` |
| `test_append_image_copies_fields` | function | `tests/test_page_view.c:134` | `static void test_append_image_copies_fields(void **state)` |
| `test_append_image_null_args` | function | `tests/test_page_view.c:150` | `static void test_append_image_null_args(void **state)` |
| `test_append_null_args` | function | `tests/test_page_view.c:214` | `static void test_append_null_args(void **state)` |
| `test_append_transcodes_cp1252_quotes` | function | `tests/test_page_view.c:186` | `static void test_append_transcodes_cp1252_quotes(void **state)` |
| `test_append_transcodes_latin1` | function | `tests/test_page_view.c:165` | `static void test_append_transcodes_latin1(void **state)` |
| `test_append_transcodes_word` | function | `tests/test_page_view.c:175` | `static void test_append_transcodes_word(void **state)` |
| `test_append_undefined_cp1252_is_qmark` | function | `tests/test_page_view.c:196` | `static void test_append_undefined_cp1252_is_qmark(void **state)` |
| `test_append_valid_utf8_passthrough` | function | `tests/test_page_view.c:206` | `static void test_append_valid_utf8_passthrough(void **state)` |
| `test_append_video_copies_fields` | function | `tests/test_page_view.c:7140` | `static void test_append_video_copies_fields(void **state)` |
| `test_append_video_no_poster` | function | `tests/test_page_view.c:7159` | `static void test_append_video_no_poster(void **state)` |
| `test_append_video_null_args` | function | `tests/test_page_view.c:7175` | `static void test_append_video_null_args(void **state)` |
| `test_author_list_padding_replaces_ua_indent` | function | `tests/test_page_view.c:6602` | `static void test_author_list_padding_replaces_ua_indent(void **state)` |
| `test_bare_table_cells_share_a_row` | function | `tests/test_page_view.c:3145` | `static void test_bare_table_cells_share_a_row(void **state)` |
| `test_before_box_before_text` | function | `tests/test_page_view.c:5735` | `static void test_before_box_before_text(void **state)` |
| `test_before_box_on_empty_element` | function | `tests/test_page_view.c:5480` | `static void test_before_box_on_empty_element(void **state)` |
| `test_before_box_on_host_with_only_element_children` | function | `tests/test_page_view.c:5499` | `static void test_before_box_on_host_with_only_element_children(void **state)` |
| `test_before_rides_float_and_container` | function | `tests/test_page_view.c:6629` | `static void test_before_rides_float_and_container(void **state)` |
| `test_block_inside_inline_block_in_line` | function | `tests/test_page_view.c:6727` | `static void test_block_inside_inline_block_in_line(void **state)` |
| `test_body_background_propagates_to_canvas` | function | `tests/test_page_view.c:5518` | `static void test_body_background_propagates_to_canvas(void **state)` |
| `test_body_overflow_goes_to_viewport` | function | `tests/test_page_view.c:4813` | `static void test_body_overflow_goes_to_viewport(void **state)` |
| `test_box_defaults_and_setter` | function | `tests/test_page_view.c:3782` | `static void test_box_defaults_and_setter(void **state)` |
| `test_box_min_width_zero_is_declared` | function | `tests/test_page_view.c:5199` | `static void test_box_min_width_zero_is_declared(void **state)` |
| `test_br_continuation_flag` | function | `tests/test_page_view.c:4994` | `static void test_br_continuation_flag(void **state)` |
| `test_br_opening_line_is_empty_line` | function | `tests/test_page_view.c:4963` | `static void test_br_opening_line_is_empty_line(void **state)` |
| `test_build_abs_child_is_not_a_flex_item` | function | `tests/test_page_view.c:3534` | `static void test_build_abs_child_is_not_a_flex_item(void **state)` |
| `test_build_absolute_inside_float_escapes` | function | `tests/test_page_view.c:2364` | `static void test_build_absolute_inside_float_escapes(void **state)` |
| `test_build_anon_inline_block_row_wraps` | function | `tests/test_page_view.c:2036` | `static void test_build_anon_inline_block_row_wraps(void **state)` |
| `test_build_anon_row_word_space_gap` | function | `tests/test_page_view.c:1998` | `static void test_build_anon_row_word_space_gap(void **state)` |
| `test_build_audio_as_video_kind` | function | `tests/test_page_view.c:7269` | `static void test_build_audio_as_video_kind(void **state)` |
| `test_build_author_color` | function | `tests/test_page_view.c:1750` | `static void test_build_author_color(void **state)` |
| `test_build_bgcolor_attr_fallback` | function | `tests/test_page_view.c:649` | `static void test_build_bgcolor_attr_fallback(void **state)` |
| `test_build_block_break_between_paragraphs` | function | `tests/test_page_view.c:738` | `static void test_build_block_break_between_paragraphs(void **state)` |
| `test_build_block_control_keeps_its_size` | function | `tests/test_page_view.c:3169` | `static void test_build_block_control_keeps_its_size(void **state)` |
| `test_build_border_none_has_no_width` | function | `tests/test_page_view.c:972` | `static void test_build_border_none_has_no_width(void **state)` |
| `test_build_box_leaf_inline` | function | `tests/test_page_view.c:3747` | `static void test_build_box_leaf_inline(void **state)` |
| `test_build_box_tree_empty_no_box` | function | `tests/test_page_view.c:4554` | `static void test_build_box_tree_empty_no_box(void **state)` |
| `test_build_box_tree_textless_wrapper` | function | `tests/test_page_view.c:4423` | `static void test_build_box_tree_textless_wrapper(void **state)` |
| `test_build_boxdeco_border_padding` | function | `tests/test_page_view.c:3934` | `static void test_build_boxdeco_border_padding(void **state)` |
| `test_build_boxdeco_defaults_no_box` | function | `tests/test_page_view.c:4329` | `static void test_build_boxdeco_defaults_no_box(void **state)` |
| `test_build_boxdeco_dims_alone_trigger_box` | function | `tests/test_page_view.c:4224` | `static void test_build_boxdeco_dims_alone_trigger_box(void **state)` |
| `test_build_boxdeco_fit_content_height_is_auto` | function | `tests/test_page_view.c:3894` | `static void test_build_boxdeco_fit_content_height_is_auto(void **state)` |
| `test_build_boxdeco_h_margin_alone_creates_box` | function | `tests/test_page_view.c:3813` | `static void test_build_boxdeco_h_margin_alone_creates_box(void **state)` |
| `test_build_boxdeco_h_margin_zero_auto_no_box` | function | `tests/test_page_view.c:3833` | `static void test_build_boxdeco_h_margin_zero_auto_no_box(void **state)` |
| `test_build_boxdeco_min_content_height_is_auto` | function | `tests/test_page_view.c:3916` | `static void test_build_boxdeco_min_content_height_is_auto(void **state)` |
| `test_build_boxdeco_shadow_outline` | function | `tests/test_page_view.c:4122` | `static void test_build_boxdeco_shadow_outline(void **state)` |
| `test_build_boxdeco_shared_id_within_block` | function | `tests/test_page_view.c:4361` | `static void test_build_boxdeco_shared_id_within_block(void **state)` |
| `test_build_boxdeco_sibling_blocks_distinct_ids` | function | `tests/test_page_view.c:4343` | `static void test_build_boxdeco_sibling_blocks_distinct_ids(void **state)` |
| `test_build_boxdeco_visibility_overflow_cursor` | function | `tests/test_page_view.c:4145` | `static void test_build_boxdeco_visibility_overflow_cursor(void **state)` |
| `test_build_boxdef_carries_node_id` | function | `tests/test_page_view.c:3857` | `static void test_build_boxdef_carries_node_id(void **state)` |
| `test_build_caret_color_inherited` | function | `tests/test_page_view.c:7116` | `static void test_build_caret_color_inherited(void **state)` |
| `test_build_closed_dialog_hidden` | function | `tests/test_page_view.c:2636` | `static void test_build_closed_dialog_hidden(void **state)` |
| `test_build_combinator_selectors` | function | `tests/test_page_view.c:1882` | `static void test_build_combinator_selectors(void **state)` |
| `test_build_component_custom_props` | function | `tests/test_page_view.c:6478` | `static void test_build_component_custom_props(void **state)` |
| `test_build_cont_item_identity` | function | `tests/test_page_view.c:2519` | `static void test_build_cont_item_identity(void **state)` |
| `test_build_container_registry_holds_a_real_page` | function | `tests/test_page_view.c:3232` | `static void test_build_container_registry_holds_a_real_page(void **state)` |
| `test_build_content_visibility_hidden_folds` | function | `tests/test_page_view.c:7071` | `static void test_build_content_visibility_hidden_folds(void **state)` |
| `test_build_control_without_form` | function | `tests/test_page_view.c:5979` | `static void test_build_control_without_form(void **state)` |
| `test_build_css_bold_and_inline_wins` | function | `tests/test_page_view.c:6422` | `static void test_build_css_bold_and_inline_wins(void **state)` |
| `test_build_current_color_background_has_initial` | function | `tests/test_page_view.c:3095` | `static void test_build_current_color_background_has_initial(void **state)` |
| `test_build_cursor_alone_triggers_box` | function | `tests/test_page_view.c:4169` | `static void test_build_cursor_alone_triggers_box(void **state)` |
| `test_build_display_inherit_contents` | function | `tests/test_page_view.c:2585` | `static void test_build_display_inherit_contents(void **state)` |
| `test_build_display_none_hidden` | function | `tests/test_page_view.c:6517` | `static void test_build_display_none_hidden(void **state)` |
| `test_build_empty_box_gets_run_and_box` | function | `tests/test_page_view.c:4008` | `static void test_build_empty_box_gets_run_and_box(void **state)` |
| `test_build_empty_document` | function | `tests/test_page_view.c:1714` | `static void test_build_empty_document(void **state)` |
| `test_build_empty_flex_grow_spacer` | function | `tests/test_page_view.c:1532` | `static void test_build_empty_flex_grow_spacer(void **state)` |
| `test_build_flex_anchor_is_its_own_block` | function | `tests/test_page_view.c:2425` | `static void test_build_flex_anchor_is_its_own_block(void **state)` |
| `test_build_flex_container` | function | `tests/test_page_view.c:1920` | `static void test_build_flex_container(void **state)` |
| `test_build_flex_container_from_sheet` | function | `tests/test_page_view.c:3635` | `static void test_build_flex_container_from_sheet(void **state)` |
| `test_build_flex_item_values` | function | `tests/test_page_view.c:2108` | `static void test_build_flex_item_values(void **state)` |
| `test_build_flex_whitespace_not_item` | function | `tests/test_page_view.c:2441` | `static void test_build_flex_whitespace_not_item(void **state)` |
| `test_build_flex_wrap_align_row_gap` | function | `tests/test_page_view.c:2067` | `static void test_build_flex_wrap_align_row_gap(void **state)` |
| `test_build_float_ignored_in_flex_item` | function | `tests/test_page_view.c:2997` | `static void test_build_float_ignored_in_flex_item(void **state)` |
| `test_build_float_outermost_founder` | function | `tests/test_page_view.c:2218` | `static void test_build_float_outermost_founder(void **state)` |
| `test_build_float_threading` | function | `tests/test_page_view.c:2172` | `static void test_build_float_threading(void **state)` |
| `test_build_float_widthless_stays_unset` | function | `tests/test_page_view.c:1476` | `static void test_build_float_widthless_stays_unset(void **state)` |
| `test_build_flow_table_row_is_one_block` | function | `tests/test_page_view.c:4082` | `static void test_build_flow_table_row_is_one_block(void **state)` |
| `test_build_font_family_one_property` | function | `tests/test_page_view.c:2613` | `static void test_build_font_family_one_property(void **state)` |
| `test_build_font_list_inherits` | function | `tests/test_page_view.c:3464` | `static void test_build_font_list_inherits(void **state)` |
| `test_build_fontface_hash` | function | `tests/test_page_view.c:2854` | `static void test_build_fontface_hash(void **state)` |
| `test_build_form_post_and_hidden` | function | `tests/test_page_view.c:4609` | `static void test_build_form_post_and_hidden(void **state)` |
| `test_build_frame_with_only_oof_content_keeps_box` | function | `tests/test_page_view.c:4451` | `static void test_build_frame_with_only_oof_content_keeps_box(void **state)` |
| `test_build_generic_mono_default_size` | function | `tests/test_page_view.c:1314` | `static void test_build_generic_mono_default_size(void **state)` |
| `test_build_grid_autofill_marker` | function | `tests/test_page_view.c:2834` | `static void test_build_grid_autofill_marker(void **state)` |
| `test_build_grid_columns_from_sheet` | function | `tests/test_page_view.c:3657` | `static void test_build_grid_columns_from_sheet(void **state)` |
| `test_build_grid_container` | function | `tests/test_page_view.c:2814` | `static void test_build_grid_container(void **state)` |
| `test_build_hbox_container_width_never_seeds_items` | function | `tests/test_page_view.c:2335` | `static void test_build_hbox_container_width_never_seeds_items(void **state)` |
| `test_build_hbox_margin_above_container_merges` | function | `tests/test_page_view.c:2315` | `static void test_build_hbox_margin_above_container_merges(void **state)` |
| `test_build_heading_level` | function | `tests/test_page_view.c:253` | `static void test_build_heading_level(void **state)` |
| `test_build_holds_floats_flag` | function | `tests/test_page_view.c:1215` | `static void test_build_holds_floats_flag(void **state)` |
| `test_build_iframe_display_none_hidden` | function | `tests/test_page_view.c:7336` | `static void test_build_iframe_display_none_hidden(void **state)` |
| `test_build_iframe_emits_navigable_link` | function | `tests/test_page_view.c:7283` | `static void test_build_iframe_emits_navigable_link(void **state)` |
| `test_build_iframe_without_src_ignored` | function | `tests/test_page_view.c:7323` | `static void test_build_iframe_without_src_ignored(void **state)` |
| `test_build_image_auto_size_keeps_attr` | function | `tests/test_page_view.c:1512` | `static void test_build_image_auto_size_keeps_attr(void **state)` |
| `test_build_image_css_size_overrides_attr` | function | `tests/test_page_view.c:1495` | `static void test_build_image_css_size_overrides_attr(void **state)` |
| `test_build_image_in_skipped_subtree_ignored` | function | `tests/test_page_view.c:1550` | `static void test_build_image_in_skipped_subtree_ignored(void **state)` |
| `test_build_image_no_src_and_no_srcset_ignored` | function | `tests/test_page_view.c:1699` | `static void test_build_image_no_src_and_no_srcset_ignored(void **state)` |
| `test_build_image_plain_src_wins_over_srcset` | function | `tests/test_page_view.c:1656` | `static void test_build_image_plain_src_wins_over_srcset(void **state)` |
| `test_build_image_px_and_tracking_dims` | function | `tests/test_page_view.c:814` | `static void test_build_image_px_and_tracking_dims(void **state)` |
| `test_build_image_rendering_inherited` | function | `tests/test_page_view.c:7097` | `static void test_build_image_rendering_inherited(void **state)` |
| `test_build_image_srcset_data_url_not_truncated_at_comma` | function | `tests/test_page_view.c:1684` | `static void test_build_image_srcset_data_url_not_truncated_at_comma(void **state)` |
| `test_build_image_srcset_fallback_when_no_src` | function | `tests/test_page_view.c:1640` | `static void test_build_image_srcset_fallback_when_no_src(void **state)` |
| `test_build_image_srcset_single_no_descriptor` | function | `tests/test_page_view.c:1671` | `static void test_build_image_srcset_single_no_descriptor(void **state)` |
| `test_build_image_unknown_dims` | function | `tests/test_page_view.c:799` | `static void test_build_image_unknown_dims(void **state)` |
| `test_build_image_with_dims` | function | `tests/test_page_view.c:782` | `static void test_build_image_with_dims(void **state)` |
| `test_build_image_without_src_dims_emit_broken` | function | `tests/test_page_view.c:1623` | `static void test_build_image_without_src_dims_emit_broken(void **state)` |
| `test_build_image_without_src_ignored` | function | `tests/test_page_view.c:1592` | `static void test_build_image_without_src_ignored(void **state)` |
| `test_build_img_css_auto_beats_attributes` | function | `tests/test_page_view.c:1268` | `static void test_build_img_css_auto_beats_attributes(void **state)` |
| `test_build_img_loading_lazy_is_recorded` | function | `tests/test_page_view.c:2950` | `static void test_build_img_loading_lazy_is_recorded(void **state)` |
| `test_build_inline_block_row_alignment` | function | `tests/test_page_view.c:2926` | `static void test_build_inline_block_row_alignment(void **state)` |
| `test_build_inline_block_row_ignores_oof_child` | function | `tests/test_page_view.c:3072` | `static void test_build_inline_block_row_ignores_oof_child(void **state)` |
| `test_build_inline_emphasis` | function | `tests/test_page_view.c:270` | `static void test_build_inline_emphasis(void **state)` |
| `test_build_inline_flex_is_inline_level` | function | `tests/test_page_view.c:3196` | `static void test_build_inline_flex_is_inline_level(void **state)` |
| `test_build_inline_link_no_break_within_paragraph` | function | `tests/test_page_view.c:764` | `static void test_build_inline_link_no_break_within_paragraph(void **state)` |
| `test_build_inline_text_shifts` | function | `tests/test_page_view.c:928` | `static void test_build_inline_text_shifts(void **state)` |
| `test_build_inline_whitespace_kept` | function | `tests/test_page_view.c:2497` | `static void test_build_inline_whitespace_kept(void **state)` |
| `test_build_input_bare_chrome` | function | `tests/test_page_view.c:2975` | `static void test_build_input_bare_chrome(void **state)` |
| `test_build_input_keeps_ua_field_background` | function | `tests/test_page_view.c:3017` | `static void test_build_input_keeps_ua_field_background(void **state)` |
| `test_build_input_own_box_and_placeholder` | function | `tests/test_page_view.c:3042` | `static void test_build_input_own_box_and_placeholder(void **state)` |
| `test_build_intrinsic_width_flag` | function | `tests/test_page_view.c:3286` | `static void test_build_intrinsic_width_flag(void **state)` |
| `test_build_line_height_normal_stops_inheritance` | function | `tests/test_page_view.c:954` | `static void test_build_line_height_normal_stops_inheritance(void **state)` |
| `test_build_link_with_href` | function | `tests/test_page_view.c:719` | `static void test_build_link_with_href(void **state)` |
| `test_build_live_iframe_is_a_sized_replaced_run` | function | `tests/test_page_view.c:7303` | `static void test_build_live_iframe_is_a_sized_replaced_run(void **state)` |
| `test_build_live_uses_resolver_ids` | function | `tests/test_page_view.c:1975` | `static void test_build_live_uses_resolver_ids(void **state)` |
| `test_build_lone_float_container_is_row_item` | function | `tests/test_page_view.c:3258` | `static void test_build_lone_float_container_is_row_item(void **state)` |
| `test_build_lone_rich_table_cell_once` | function | `tests/test_page_view.c:3414` | `static void test_build_lone_rich_table_cell_once(void **state)` |
| `test_build_long_class_attribute_keeps_classes` | function | `tests/test_page_view.c:2879` | `static void test_build_long_class_attribute_keeps_classes(void **state)` |
| `test_build_nested_table_not_flattened` | function | `tests/test_page_view.c:670` | `static void test_build_nested_table_not_flattened(void **state)` |
| `test_build_node_id_matches_dom_index` | function | `tests/test_page_view.c:6982` | `static void test_build_node_id_matches_dom_index(void **state)` |
| `test_build_noscript_hidden_when_js_on` | function | `tests/test_page_view.c:1579` | `static void test_build_noscript_hidden_when_js_on(void **state)` |
| `test_build_noscript_shown_when_js_off` | function | `tests/test_page_view.c:1566` | `static void test_build_noscript_shown_when_js_off(void **state)` |
| `test_build_null_args` | function | `tests/test_page_view.c:231` | `static void test_build_null_args(void **state)` |
| `test_build_of_type_on_sibling` | function | `tests/test_page_view.c:6151` | `static void test_build_of_type_on_sibling(void **state)` |
| `test_build_oof_flag_badges_idiom` | function | `tests/test_page_view.c:3615` | `static void test_build_oof_flag_badges_idiom(void **state)` |
| `test_build_oof_flag_via_cascade` | function | `tests/test_page_view.c:3591` | `static void test_build_oof_flag_via_cascade(void **state)` |
| `test_build_oof_image_carries_block_id` | function | `tests/test_page_view.c:2250` | `static void test_build_oof_image_carries_block_id(void **state)` |
| `test_build_ordered_and_nested_list` | function | `tests/test_page_view.c:330` | `static void test_build_ordered_and_nested_list(void **state)` |
| `test_build_pct_height_under_definite_auto_parent` | function | `tests/test_page_view.c:4516` | `static void test_build_pct_height_under_definite_auto_parent(void **state)` |
| `test_build_plain_text` | function | `tests/test_page_view.c:240` | `static void test_build_plain_text(void **state)` |
| `test_build_pointer_events_on_box` | function | `tests/test_page_view.c:7052` | `static void test_build_pointer_events_on_box(void **state)` |
| `test_build_pre_inherited_by_child_blocks` | function | `tests/test_page_view.c:1082` | `static void test_build_pre_inherited_by_child_blocks(void **state)` |
| `test_build_pre_trailing_newline_breaks` | function | `tests/test_page_view.c:1060` | `static void test_build_pre_trailing_newline_breaks(void **state)` |
| `test_build_pseudo_classes_and_siblings` | function | `tests/test_page_view.c:6085` | `static void test_build_pseudo_classes_and_siblings(void **state)` |
| `test_build_quotation_marks` | function | `tests/test_page_view.c:7480` | `static void test_build_quotation_marks(void **state)` |
| `test_build_reader_skips_boilerplate` | function | `tests/test_page_view.c:6938` | `static void test_build_reader_skips_boilerplate(void **state)` |
| `test_build_replaced_vertical_align` | function | `tests/test_page_view.c:889` | `static void test_build_replaced_vertical_align(void **state)` |
| `test_build_root_element_style_inherits` | function | `tests/test_page_view.c:3496` | `static void test_build_root_element_style_inherits(void **state)` |
| `test_build_root_font_size_is_overridable` | function | `tests/test_page_view.c:3514` | `static void test_build_root_font_size_is_overridable(void **state)` |
| `test_build_search_form_get` | function | `tests/test_page_view.c:4576` | `static void test_build_search_form_get(void **state)` |
| `test_build_select_defaults_to_first_option` | function | `tests/test_page_view.c:5962` | `static void test_build_select_defaults_to_first_option(void **state)` |
| `test_build_select_shows_selected_option` | function | `tests/test_page_view.c:5923` | `static void test_build_select_shows_selected_option(void **state)` |
| `test_build_skips_script_and_style` | function | `tests/test_page_view.c:750` | `static void test_build_skips_script_and_style(void **state)` |
| `test_build_sourceless_video_keeps_its_box` | function | `tests/test_page_view.c:4475` | `static void test_build_sourceless_video_keeps_its_box(void **state)` |
| `test_build_space_after_leading_float_img_dropped` | function | `tests/test_page_view.c:1110` | `static void test_build_space_after_leading_float_img_dropped(void **state)` |
| `test_build_style_cache_distinct_siblings` | function | `tests/test_page_view.c:6240` | `static void test_build_style_cache_distinct_siblings(void **state)` |
| `test_build_styled_external_css` | function | `tests/test_page_view.c:6573` | `static void test_build_styled_external_css(void **state)` |
| `test_build_svg_css_stroke_inherited` | function | `tests/test_page_view.c:3360` | `static void test_build_svg_css_stroke_inherited(void **state)` |
| `test_build_svg_descendant_css_paint` | function | `tests/test_page_view.c:3328` | `static void test_build_svg_descendant_css_paint(void **state)` |
| `test_build_svg_fills_border_box_ancestor` | function | `tests/test_page_view.c:1411` | `static void test_build_svg_fills_border_box_ancestor(void **state)` |
| `test_build_svg_no_ancestor_width_unset` | function | `tests/test_page_view.c:1431` | `static void test_build_svg_no_ancestor_width_unset(void **state)` |
| `test_build_svg_own_box` | function | `tests/test_page_view.c:864` | `static void test_build_svg_own_box(void **state)` |
| `test_build_svg_percent_width` | function | `tests/test_page_view.c:1009` | `static void test_build_svg_percent_width(void **state)` |
| `test_build_table_cell_author_styles` | function | `tests/test_page_view.c:6180` | `static void test_build_table_cell_author_styles(void **state)` |
| `test_build_table_cellless_display_table_is_not_nested` | function | `tests/test_page_view.c:2742` | `static void test_build_table_cellless_display_table_is_not_nested(void **state)` |
| `test_build_table_colspan_rowspan` | function | `tests/test_page_view.c:2768` | `static void test_build_table_colspan_rowspan(void **state)` |
| `test_build_table_flattens_cell` | function | `tests/test_page_view.c:462` | `static void test_build_table_flattens_cell(void **state)` |
| `test_build_table_grid` | function | `tests/test_page_view.c:354` | `static void test_build_table_grid(void **state)` |
| `test_build_table_intercell_whitespace_dropped` | function | `tests/test_page_view.c:394` | `static void test_build_table_intercell_whitespace_dropped(void **state)` |
| `test_build_text_align_and_font_size` | function | `tests/test_page_view.c:6352` | `static void test_build_text_align_and_font_size(void **state)` |
| `test_build_text_balance_inherits` | function | `tests/test_page_view.c:3433` | `static void test_build_text_balance_inherits(void **state)` |
| `test_build_text_decoration` | function | `tests/test_page_view.c:6399` | `static void test_build_text_decoration(void **state)` |
| `test_build_text_overflow_and_word_break` | function | `tests/test_page_view.c:4269` | `static void test_build_text_overflow_and_word_break(void **state)` |
| `test_build_textarea_value` | function | `tests/test_page_view.c:4673` | `static void test_build_textarea_value(void **state)` |
| `test_build_two_forms_distinct_groups` | function | `tests/test_page_view.c:5992` | `static void test_build_two_forms_distinct_groups(void **state)` |
| `test_build_ua_mono_and_italic_tags` | function | `tests/test_page_view.c:1028` | `static void test_build_ua_mono_and_italic_tags(void **state)` |
| `test_build_unordered_list` | function | `tests/test_page_view.c:311` | `static void test_build_unordered_list(void **state)` |
| `test_build_user_select` | function | `tests/test_page_view.c:3447` | `static void test_build_user_select(void **state)` |
| `test_build_valign_stays_off_layout_items` | function | `tests/test_page_view.c:907` | `static void test_build_valign_stays_off_layout_items(void **state)` |
| `test_build_video_fallback_suppressed` | function | `tests/test_page_view.c:7243` | `static void test_build_video_fallback_suppressed(void **state)` |
| `test_build_video_source_type_preference` | function | `tests/test_page_view.c:7225` | `static void test_build_video_source_type_preference(void **state)` |
| `test_build_video_uses_source_child` | function | `tests/test_page_view.c:7205` | `static void test_build_video_uses_source_child(void **state)` |
| `test_build_video_with_source` | function | `tests/test_page_view.c:7185` | `static void test_build_video_with_source(void **state)` |
| `test_build_video_without_src_ignored` | function | `tests/test_page_view.c:7258` | `static void test_build_video_without_src_ignored(void **state)` |
| `test_build_zero_padding_is_not_a_box` | function | `tests/test_page_view.c:4065` | `static void test_build_zero_padding_is_not_a_box(void **state)` |
| `test_build_zero_width_is_a_width` | function | `tests/test_page_view.c:989` | `static void test_build_zero_width_is_a_width(void **state)` |
| `test_build_zero_width_takes_min_width` | function | `tests/test_page_view.c:1148` | `static void test_build_zero_width_takes_min_width(void **state)` |
| `test_button_content_flows` | function | `tests/test_page_view.c:4870` | `static void test_button_content_flows(void **state)` |
| `test_button_icon_invents_no_label` | function | `tests/test_page_view.c:4699` | `static void test_button_icon_invents_no_label(void **state)` |
| `test_button_submit_proxy` | function | `tests/test_page_view.c:4884` | `static void test_button_submit_proxy(void **state)` |
| `test_button_ua_face_loses_to_author` | function | `tests/test_page_view.c:4909` | `static void test_button_ua_face_loses_to_author(void **state)` |
| `test_checked_boolean_attribute_is_detected` | function | `tests/test_page_view.c:5295` | `static void test_checked_boolean_attribute_is_detected(void **state)` |
| `test_collect_css_drops_identical_earlier_style` | function | `tests/test_page_view.c:6266` | `static void test_collect_css_drops_identical_earlier_style(void **state)` |
| `test_color_scheme_dark` | function | `tests/test_page_view.c:6012` | `static void test_color_scheme_dark(void **state)` |
| `test_container_defaults` | function | `tests/test_page_view.c:3696` | `static void test_container_defaults(void **state)` |
| `test_control_text_style` | function | `tests/test_page_view.c:4836` | `static void test_control_text_style(void **state)` |
| `test_counters_mediawiki_counter_set_sections` | function | `tests/test_page_view.c:5352` | `static void test_counters_mediawiki_counter_set_sections(void **state)` |
| `test_decoration_stops_at_atoms` | function | `tests/test_page_view.c:4789` | `static void test_decoration_stops_at_atoms(void **state)` |
| `test_empty_oof_button_keeps_blanks_collapsed` | function | `tests/test_page_view.c:3996` | `static void test_empty_oof_button_keeps_blanks_collapsed(void **state)` |
| `test_flex_item_inline_is_blockified` | function | `tests/test_page_view.c:5219` | `static void test_flex_item_inline_is_blockified(void **state)` |
| `test_float_inner_blocks_keep_breaks` | function | `tests/test_page_view.c:5046` | `static void test_float_inner_blocks_keep_breaks(void **state)` |
| `test_float_pct_width_resolves_once` | function | `tests/test_page_view.c:5421` | `static void test_float_pct_width_resolves_once(void **state)` |
| `test_free_null_and_double` | function | `tests/test_page_view.c:222` | `static void test_free_null_and_double(void **state)` |
| `test_gradient_text_runs` | function | `tests/test_page_view.c:1804` | `static void test_gradient_text_runs(void **state)` |
| `test_grid_line_placement_nested_container_item` | function | `tests/test_page_view.c:5111` | `static void test_grid_line_placement_nested_container_item(void **state)` |
| `test_grid_line_placement_plain_item` | function | `tests/test_page_view.c:5086` | `static void test_grid_line_placement_plain_item(void **state)` |
| `test_hidden_attribute_is_display_none` | function | `tests/test_page_view.c:5063` | `static void test_hidden_attribute_is_display_none(void **state)` |
| `test_hidden_controls_and_empty_button` | function | `tests/test_page_view.c:3967` | `static void test_hidden_controls_and_empty_button(void **state)` |
| `test_hidden_input_keeps_block_break` | function | `tests/test_page_view.c:4649` | `static void test_hidden_input_keeps_block_break(void **state)` |
| `test_inline_block_before_text_rides_run_only` | function | `tests/test_page_view.c:5630` | `static void test_inline_block_before_text_rides_run_only(void **state)` |
| `test_inline_level_tag_list_stays_in_line` | function | `tests/test_page_view.c:6660` | `static void test_inline_level_tag_list_stays_in_line(void **state)` |
| `test_inline_pseudo_flows_in_its_line` | function | `tests/test_page_view.c:5805` | `static void test_inline_pseudo_flows_in_its_line(void **state)` |
| `test_input_button_label_from_value_attribute` | function | `tests/test_page_view.c:4728` | `static void test_input_button_label_from_value_attribute(void **state)` |
| `test_link_color_inherit` | function | `tests/test_page_view.c:5265` | `static void test_link_color_inherit(void **state)` |
| `test_lone_table_cell_stays_in_its_flex_item` | function | `tests/test_page_view.c:7432` | `static void test_lone_table_cell_stays_in_its_flex_item(void **state)` |
| `test_marker_only_for_list_item_display` | function | `tests/test_page_view.c:6688` | `static void test_marker_only_for_list_item_display(void **state)` |
| `test_mask_reaches_the_box` | function | `tests/test_page_view.c:5563` | `static void test_mask_reaches_the_box(void **state)` |
| `test_named_area_of_a_nested_container` | function | `tests/test_page_view.c:3117` | `static void test_named_area_of_a_nested_container(void **state)` |
| `test_new_is_empty` | function | `tests/test_page_view.c:98` | `static void test_new_is_empty(void **state)` |
| `test_oof_before_text_not_left_on_host_box` | function | `tests/test_page_view.c:5604` | `static void test_oof_before_text_not_left_on_host_box(void **state)` |
| `test_oof_region_blocks_break` | function | `tests/test_page_view.c:1201` | `static void test_oof_region_blocks_break(void **state)` |
| `test_pct_padding_generates_box` | function | `tests/test_page_view.c:5279` | `static void test_pct_padding_generates_box(void **state)` |
| `test_phrasing_ua_faces` | function | `tests/test_page_view.c:4931` | `static void test_phrasing_ua_faces(void **state)` |
| `test_pseudo_after_on_element_with_children` | function | `tests/test_page_view.c:6803` | `static void test_pseudo_after_on_element_with_children(void **state)` |
| `test_pseudo_after_on_whitespace_only_fires_once` | function | `tests/test_page_view.c:6882` | `static void test_pseudo_after_on_whitespace_only_fires_once(void **state)` |
| `test_pseudo_before_escape_end_to_end` | function | `tests/test_page_view.c:6868` | `static void test_pseudo_before_escape_end_to_end(void **state)` |
| `test_pseudo_before_fires_with_nested_text` | function | `tests/test_page_view.c:6911` | `static void test_pseudo_before_fires_with_nested_text(void **state)` |
| `test_pseudo_before_on_element_with_children` | function | `tests/test_page_view.c:6788` | `static void test_pseudo_before_on_element_with_children(void **state)` |
| `test_pseudo_before_on_empty` | function | `tests/test_page_view.c:6775` | `static void test_pseudo_before_on_empty(void **state)` |
| `test_pseudo_before_on_textless_subtree` | function | `tests/test_page_view.c:6852` | `static void test_pseudo_before_on_textless_subtree(void **state)` |
| `test_pseudo_both_before_and_after` | function | `tests/test_page_view.c:6818` | `static void test_pseudo_both_before_and_after(void **state)` |
| `test_pseudo_content_inherits_color` | function | `tests/test_page_view.c:5863` | `static void test_pseudo_content_inherits_color(void **state)` |
| `test_pseudo_display_none_generates_nothing` | function | `tests/test_page_view.c:5751` | `static void test_pseudo_display_none_generates_nothing(void **state)` |
| `test_pseudo_no_content_no_run` | function | `tests/test_page_view.c:6924` | `static void test_pseudo_no_content_no_run(void **state)` |
| `test_pseudo_of_an_element_only_host` | function | `tests/test_page_view.c:5767` | `static void test_pseudo_of_an_element_only_host(void **state)` |
| `test_pseudo_text_uses_its_own_font_family` | function | `tests/test_page_view.c:5709` | `static void test_pseudo_text_uses_its_own_font_family(void **state)` |
| `test_root_insets` | function | `tests/test_page_view.c:2906` | `static void test_root_insets(void **state)` |
| `test_row_padding_does_not_apply` | function | `tests/test_page_view.c:7466` | `static void test_row_padding_does_not_apply(void **state)` |
| `test_select_options_with_groups` | function | `tests/test_page_view.c:7508` | `static void test_select_options_with_groups(void **state)` |
| `test_set_color_model` | function | `tests/test_page_view.c:1728` | `static void test_set_color_model(void **state)` |
| `test_set_node_id_model` | function | `tests/test_page_view.c:6966` | `static void test_set_node_id_model(void **state)` |
| `test_set_text_style_model` | function | `tests/test_page_view.c:7021` | `static void test_set_text_style_model(void **state)` |
| `test_sized_inline_block_gets_box` | function | `tests/test_page_view.c:5658` | `static void test_sized_inline_block_gets_box(void **state)` |
| `test_style_media_gates` | function | `tests/test_page_view.c:1174` | `static void test_style_media_gates(void **state)` |
| `test_style_path_matches_uncached_chain` | function | `tests/test_page_view.c:6292` | `static void test_style_path_matches_uncached_chain(void **state)` |
| `test_svg_append_root_attrs` | function | `tests/test_page_view.c:3307` | `static void test_svg_append_root_attrs(void **state)` |
| `test_svg_without_viewbox_knows_its_used_size` | function | `tests/test_page_view.c:1361` | `static void test_svg_without_viewbox_knows_its_used_size(void **state)` |
| `test_table_cell_inside_a_td_is_not_of_the_outer_table` | function | `tests/test_page_view.c:7449` | `static void test_table_cell_inside_a_td_is_not_of_the_outer_table(void **state)` |
| `test_tag_emphasis_beats_inherited_weight` | function | `tests/test_page_view.c:4750` | `static void test_tag_emphasis_beats_inherited_weight(void **state)` |
| `test_text_fill_color_runs` | function | `tests/test_page_view.c:1836` | `static void test_text_fill_color_runs(void **state)` |
| `test_viewport_height_reaches_the_cascade` | function | `tests/test_page_view.c:7398` | `static void test_viewport_height_reaches_the_cascade(void **state)` |
| `unset` | function | `tests/test_page_view.c:1391` | `* unset (-1) so the render step derives it from the viewBox aspect. */ static void test_build_svg...` |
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
| `main` | function | `tests/test_popup_link.c:121` | `int main(void)` |
| `matter` | function | `tests/test_popup_link.c:110` | `* query do not matter (reCAPTCHA sends "https://www.google.com:443") */...` |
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
| `main` | function | `tests/test_prefs.c:455` | `int main(void)` |
| `test_bookmark_toggle_and_cap` | function | `tests/test_prefs.c:279` | `static void test_bookmark_toggle_and_cap(void **state)` |
| `test_bookmarks_page_escapes` | function | `tests/test_prefs.c:387` | `static void test_bookmarks_page_escapes(void **state)` |
| `test_format_null_args` | function | `tests/test_prefs.c:424` | `static void test_format_null_args(void **state)` |
| `test_history_dedup_and_evict` | function | `tests/test_prefs.c:307` | `static void test_history_dedup_and_evict(void **state)` |
| `test_hostile_title_cleaned` | function | `tests/test_prefs.c:249` | `static void test_hostile_title_cleaned(void **state)` |
| `test_init_defaults` | function | `tests/test_prefs.c:25` | `static void test_init_defaults(void **state)` |
| `test_invalid_urls_rejected` | function | `tests/test_prefs.c:221` | `static void test_invalid_urls_rejected(void **state)` |
| `test_parse_bad_magic` | function | `tests/test_prefs.c:152` | `static void test_parse_bad_magic(void **state)` |
| `test_parse_clamps_out_of_range` | function | `tests/test_prefs.c:199` | `static void test_parse_clamps_out_of_range(void **state)` |
| `test_parse_too_large` | function | `tests/test_prefs.c:168` | `static void test_parse_too_large(void **state)` |
| `test_parse_unknown_and_malformed_skipped` | function | `tests/test_prefs.c:177` | `static void test_parse_unknown_and_malformed_skipped(void **state)` |
| `test_roundtrip` | function | `tests/test_prefs.c:84` | `static void test_roundtrip(void **state)` |
| `test_search_engine_out_of_range_is_default` | function | `tests/test_prefs.c:436` | `static void test_search_engine_out_of_range_is_default(void **state)` |
| `test_suggest_priorities` | function | `tests/test_prefs.c:332` | `static void test_suggest_priorities(void **state)` |
| `fresh` | function | `tests/test_pres_hints.c:19` | `static css_style fresh(void)` |
| `get` | function | `tests/test_pres_hints.c:13` | `static const char *get(void *ctx, const char *name, size_t *len)` |
| `kv` | struct | `tests/test_pres_hints.c:11` | `` |
| `main` | function | `tests/test_pres_hints.c:276` | `int main(void)` |
| `test_bgcolor_and_quirks` | function | `tests/test_pres_hints.c:132` | `static void test_bgcolor_and_quirks(void **state)` |
| `test_cell_hints` | function | `tests/test_pres_hints.c:93` | `static void test_cell_hints(void **state)` |
| `test_cellpadding` | function | `tests/test_pres_hints.c:235` | `static void test_cellpadding(void **state)` |
| `test_cellspacing` | function | `tests/test_pres_hints.c:188` | `static void test_cellspacing(void **state)` |
| `test_center_and_block_align` | function | `tests/test_pres_hints.c:106` | `static void test_center_and_block_align(void **state)` |
| `test_css_wins` | function | `tests/test_pres_hints.c:72` | `static void test_css_wins(void **state)` |
| `test_dimension` | function | `tests/test_pres_hints.c:28` | `static void test_dimension(void **state)` |
| `test_fail_closed` | function | `tests/test_pres_hints.c:162` | `static void test_fail_closed(void **state)` |
| `test_nonneg` | function | `tests/test_pres_hints.c:176` | `static void test_nonneg(void **state)` |
| `test_table_border` | function | `tests/test_pres_hints.c:211` | `static void test_table_border(void **state)` |
| `test_table_width_and_centering` | function | `tests/test_pres_hints.c:49` | `static void test_table_width_and_centering(void **state)` |
| `test_valign` | function | `tests/test_pres_hints.c:265` | `static void test_valign(void **state)` |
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
| `main` | function | `tests/test_render_doc.c:973` | `int main(void)` |
| `test_author_color_gated_by_css` | function | `tests/test_render_doc.c:403` | `static void test_author_color_gated_by_css(void **state)` |
| `test_block_tag_total` | function | `tests/test_render_doc.c:850` | `static void test_block_tag_total(void **state)` |
| `test_build_null_out` | function | `tests/test_render_doc.c:44` | `static void test_build_null_out(void **state)` |
| `test_build_null_view_is_empty` | function | `tests/test_render_doc.c:51` | `static void test_build_null_view_is_empty(void **state)` |
| `test_caret_color_gated_on_input` | function | `tests/test_render_doc.c:563` | `static void test_caret_color_gated_on_input(void **state)` |
| `test_code_keeps_its_shape_without_css` | function | `tests/test_render_doc.c:434` | `static void test_code_keeps_its_shape_without_css(void **state)` |
| `test_cont_item_carried_by_default` | function | `tests/test_render_doc.c:685` | `static void test_cont_item_carried_by_default(void **state)` |
| `test_container_carried_by_default` | function | `tests/test_render_doc.c:653` | `static void test_container_carried_by_default(void **state)` |
| `test_control_keeps_ua_box_without_author_css` | function | `tests/test_render_doc.c:934` | `static void test_control_keeps_ua_box_without_author_css(void **state)` |
| `test_emphasis_propagates` | function | `tests/test_render_doc.c:94` | `static void test_emphasis_propagates(void **state)` |
| `test_flex_item_carried_by_default` | function | `tests/test_render_doc.c:754` | `static void test_flex_item_carried_by_default(void **state)` |
| `test_flex_wrap_align_row_gap_carried_by_default` | function | `tests/test_render_doc.c:802` | `static void test_flex_wrap_align_row_gap_carried_by_default(void **state)` |
| `test_float_carried_by_default` | function | `tests/test_render_doc.c:718` | `static void test_float_carried_by_default(void **state)` |
| `test_free_null_and_double` | function | `tests/test_render_doc.c:393` | `static void test_free_null_and_double(void **state)` |
| `test_heading_level_of_link` | function | `tests/test_render_doc.c:834` | `static void test_heading_level_of_link(void **state)` |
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
| `test_image_rendering_gated_on_image` | function | `tests/test_render_doc.c:534` | `static void test_image_rendering_gated_on_image(void **state)` |
| `test_input_label_total` | function | `tests/test_render_doc.c:628` | `static void test_input_label_total(void **state)` |
| `test_input_passthrough` | function | `tests/test_render_doc.c:593` | `static void test_input_passthrough(void **state)` |
| `test_kind_name_total` | function | `tests/test_render_doc.c:370` | `static void test_kind_name_total(void **state)` |
| `test_no_images_no_notice` | function | `tests/test_render_doc.c:174` | `static void test_no_images_no_notice(void **state)` |
| `test_node_id_carried_by_default` | function | `tests/test_render_doc.c:886` | `static void test_node_id_carried_by_default(void **state)` |
| `test_node_id_carried_on_input` | function | `tests/test_render_doc.c:901` | `static void test_node_id_carried_on_input(void **state)` |
| `test_text_ext_2026_07_10_batch_gated_by_css` | function | `tests/test_render_doc.c:494` | `static void test_text_ext_2026_07_10_batch_gated_by_css(void **state)` |
| `test_text_overflow_word_break_gated_by_css` | function | `tests/test_render_doc.c:459` | `static void test_text_overflow_word_break_gated_by_css(void **state)` |
| `caps_images_on` | function | `tests/test_render_policy.c:90` | `static rdp_caps caps_images_on(void)` |
| `consulted` | function | `tests/test_render_policy.c:76` | `* is not even consulted (a bogus URL still yields BLOCK_DISABLED). */ assert_int_equal( rdp_image_decision(off...` |
| `main` | function | `tests/test_render_policy.c:243` | `int main(void)` |
| `test_caps_safe_is_all_off` | function | `tests/test_render_policy.c:18` | `static void test_caps_safe_is_all_off(void **state)` |
| `test_caps_zero_value_is_safe` | function | `tests/test_render_policy.c:26` | `static void test_caps_zero_value_is_safe(void **state)` |
| `test_image_allow_cross_site_when_enabled` | function | `tests/test_render_policy.c:108` | `static void test_image_allow_cross_site_when_enabled(void **state)` |
| `test_image_allow_data_url` | function | `tests/test_render_policy.c:164` | `static void test_image_allow_data_url(void **state)` |
| `test_image_allow_same_site` | function | `tests/test_render_policy.c:96` | `static void test_image_allow_same_site(void **state)` |

Next: [SYMBOLS_p31.md](SYMBOLS_p31.md)
