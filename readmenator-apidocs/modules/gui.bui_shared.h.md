# `gui/bui_shared.h`

> Source: [gui/bui_shared.h:1](../../gui/bui_shared.h#L1) | language `h` | coverage 7.2% | [API index](../index.md)

## Contents

- **Structs:** [`repl_fx`](#repl_fx)
- **Functions:** [`now_ms`](#now_ms), [`apply_theme`](#apply_theme), [`apply_zoom`](#apply_zoom), [`ensure_buffer`](#ensure_buffer), [`read_file`](#read_file), [`read_file_bounded`](#read_file_bounded), [`build_file_origin`](#build_file_origin), [`build_host_filter`](#build_host_filter), [`build_js_filter`](#build_js_filter), [`build_impersonate_optin`](#build_impersonate_optin), [`freedom_write_dir`](#freedom_write_dir), [`aa_commit`](#aa_commit), [`add_current_host_to_list`](#add_current_host_to_list), [`host_list_edit`](#host_list_edit), [`http_cache_enable`](#http_cache_enable), [`settings_open`](#settings_open), [`settings_free`](#settings_free), [`settings_shown`](#settings_shown), [`settings_paint`](#settings_paint), [`settings_press`](#settings_press), [`settings_hover`](#settings_hover), [`settings_key`](#settings_key), [`settings_focus_search`](#settings_focus_search), [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`load_favorites`](#load_favorites), [`omni_refresh`](#omni_refresh), [`profile_sync`](#profile_sync), [`remember_visit`](#remember_visit), [`bookmark_star_state`](#bookmark_star_state), [`bookmark_toggle_current`](#bookmark_toggle_current), [`init_net_config`](#init_net_config), [`is_https_url`](#is_https_url), [`is_overlay_http_url`](#is_overlay_http_url), [`host_from_url`](#host_from_url), [`toggle_fullscreen`](#toggle_fullscreen), [`input_is_editable`](#input_is_editable), [`free_images`](#free_images), [`find_image`](#find_image), [`free_bg_images`](#free_bg_images), [`find_bg_image`](#find_bg_image), [`repl_edges_x`](#repl_edges_x), [`repl_edges_y`](#repl_edges_y), [`set_packed_rgba`](#set_packed_rgba), [`paint_replaced_frame`](#paint_replaced_frame), [`image_display_size`](#image_display_size), [`image_is_alt_text`](#image_is_alt_text), [`image_alt_flows`](#image_alt_flows), [`placeholder_display_size`](#placeholder_display_size), [`rebuild_inputs`](#rebuild_inputs), [`refresh_inputs`](#refresh_inputs), [`find_input_state`](#find_input_state), [`set_doc`](#set_doc), [`clear_doc`](#clear_doc), [`load_requests_reset`](#load_requests_reset), [`set_cache`](#set_cache), [`img_css_w`](#img_css_w), [`img_css_h`](#img_css_h), [`surface_from_pixels`](#surface_from_pixels), [`apply_auth`](#apply_auth), [`page_policy_host`](#page_policy_host), [`page_host_allowlisted`](#page_host_allowlisted), [`apply_operator_override`](#apply_operator_override), [`net_ctx_lock`](#net_ctx_lock), [`net_ctx_unlock`](#net_ctx_unlock), [`gui_subresource_fetch`](#gui_subresource_fetch), [`gui_net_ctx_free`](#gui_net_ctx_free), [`gui_net_ctx_new`](#gui_net_ctx_new), [`gui_net_ctx_retire`](#gui_net_ctx_retire), [`gui_async_fetch`](#gui_async_fetch), [`gui_image_fetch`](#gui_image_fetch), [`gui_image_fetch_bg`](#gui_image_fetch_bg), [`prepare_fetch`](#prepare_fetch), [`fetch_job_free`](#fetch_job_free), [`nav_supersede`](#nav_supersede), [`fetch_launch`](#fetch_launch), [`memo_surface_free`](#memo_surface_free), [`is_frame_href`](#is_frame_href), [`is_canvas_href`](#is_canvas_href), [`fill_canvas_slot`](#fill_canvas_slot), [`image_ask`](#image_ask), [`load_images`](#load_images), [`load_bg_images`](#load_bg_images), [`page_js_host_allowlisted`](#page_js_host_allowlisted), [`compute_page_js`](#compute_page_js), [`page_trusted`](#page_trusted), [`seed_session_cookies`](#seed_session_cookies), [`gui_seed_extensions`](#gui_seed_extensions), [`seed_local_storage`](#seed_local_storage), [`collect_local_storage`](#collect_local_storage), [`live_release`](#live_release), [`close_page_worker`](#close_page_worker), [`drop_repl_worker`](#drop_repl_worker), [`gui_viewport_w`](#gui_viewport_w), [`gui_viewport_h`](#gui_viewport_h), [`schedule_js_tick`](#schedule_js_tick), [`fonts_drop`](#fonts_drop), [`fonts_sync`](#fonts_sync), [`page_leave`](#page_leave), [`show_images`](#show_images), [`render_apply`](#render_apply), [`render_current_ex`](#render_current_ex), [`load_launch`](#load_launch), [`render_current`](#render_current), [`show_busy`](#show_busy), [`show_fetch_error`](#show_fetch_error), [`identity_commit`](#identity_commit), [`identity_load`](#identity_load), [`do_load`](#do_load), [`tab_save`](#tab_save), [`tab_restore`](#tab_restore), [`tab_ctx_release`](#tab_ctx_release), [`tab_switch`](#tab_switch), [`tab_new`](#tab_new), [`uitab_close`](#uitab_close), [`tab_move`](#tab_move), [`tab_drag_motion`](#tab_drag_motion), [`tab_title`](#tab_title), [`toolbar_top`](#toolbar_top), [`content_geometry`](#content_geometry), [`page_gutter`](#page_gutter), [`content_margin_x`](#content_margin_x), [`content_width`](#content_width), [`html_center_offset`](#html_center_offset), [`scrollbar_metrics`](#scrollbar_metrics), [`scrollbar_drag_to`](#scrollbar_drag_to), [`draw_scrollbar`](#draw_scrollbar), [`resize_edge_at`](#resize_edge_at), [`hot_actionable`](#hot_actionable), [`rc_float_clear`](#rc_float_clear), [`rc_box_is_open`](#rc_box_is_open), [`rc_float_clear_side`](#rc_float_clear_side), [`line_limit`](#line_limit), [`rc_free`](#rc_free), [`snap_to_device`](#snap_to_device), [`print_layout`](#print_layout), [`rc_add_box`](#rc_add_box), [`rc_add_frag`](#rc_add_frag), [`drop_rows_past`](#drop_rows_past), [`clamp_lines`](#clamp_lines), [`rc_add_row`](#rc_add_row), [`content_font_ex`](#content_font_ex), [`content_font`](#content_font), [`set_rgb_alpha`](#set_rgb_alpha), [`utf8_clen`](#utf8_clen), [`measure_slice`](#measure_slice), [`draw_slice`](#draw_slice), [`frag_styled`](#frag_styled), [`styled_advance`](#styled_advance), [`styled_draw`](#styled_draw), [`block_style`](#block_style), [`block_margins`](#block_margins), [`leave_inline_box`](#leave_inline_box), [`flush_line`](#flush_line), [`open_line_height`](#open_line_height), [`open_line`](#open_line), [`flow_emit_frag`](#flow_emit_frag), [`flow_smallcaps_word`](#flow_smallcaps_word), [`svg_intrinsic_size`](#svg_intrinsic_size), [`svg_pct_height`](#svg_pct_height), [`replaced_is_inline_level`](#replaced_is_inline_level), [`line_mate_box`](#line_mate_box), [`replaced_opens_inline_line`](#replaced_opens_inline_line), [`place_inline_replaced`](#place_inline_replaced), [`shift_relative_images`](#shift_relative_images), [`emit_replaced_row`](#emit_replaced_row), [`block_text_style`](#block_text_style), [`flow_text_block`](#flow_text_block), [`flow_nested_block`](#flow_nested_block), [`css_align_to_bt`](#css_align_to_bt), [`box_edge_px`](#box_edge_px), [`box_pad_px`](#box_pad_px), [`rc_box_copy_decoration`](#rc_box_copy_decoration), [`nested_wrap_outer`](#nested_wrap_outer), [`container_box_of`](#container_box_of), [`empty_atom_outer_w`](#empty_atom_outer_w), [`measure_cell_w`](#measure_cell_w), [`measure_item_w_ex`](#measure_item_w_ex), [`measure_item_w_at`](#measure_item_w_at), [`balanced_wrap_width`](#balanced_wrap_width), [`item_inner_inset`](#item_inner_inset), [`item_inner_inset_max`](#item_inner_inset_max), [`measure_item_content_w`](#measure_item_content_w), [`run_cap_in_box`](#run_cap_in_box), [`run_width_cap`](#run_width_cap), [`def_width_cap`](#def_width_cap), [`def_declared_width`](#def_declared_width), [`cont_gap_px`](#cont_gap_px), [`item_least_w`](#item_least_w), [`item_declared_basis`](#item_declared_basis), [`nested_cont_basis`](#nested_cont_basis), [`flex_item_basis`](#flex_item_basis), [`flex_item_min_main`](#flex_item_min_main), [`box_declared_content_w`](#box_declared_content_w), [`item_segment_end`](#item_segment_end), [`cont_next_item`](#cont_next_item), [`empty_atom_continues_line`](#empty_atom_continues_line), [`close_top_box`](#close_top_box), [`grow_record`](#grow_record), [`grow_container`](#grow_container), [`icon_atom_box`](#icon_atom_box), [`text_atom_continues_line`](#text_atom_continues_line), [`item_at_level`](#item_at_level), [`child_cont_at_level`](#child_cont_at_level), [`cont_in_view`](#cont_in_view), [`root_cont_of`](#root_cont_of), [`collapse_into_parent`](#collapse_into_parent), [`box_under`](#box_under), [`box_inside_item`](#box_inside_item), [`root_cont_in`](#root_cont_in), [`item_order_at`](#item_order_at), [`block_leaves_flow`](#block_leaves_flow), [`item_segments_basis`](#item_segments_basis), [`table_solve`](#table_solve), [`layout_container`](#layout_container), [`box_line_visible`](#box_line_visible), [`close_all_boxes`](#close_all_boxes), [`rc_box_context`](#rc_box_context), [`box_path_has`](#box_path_has), [`deepest_open_on_path`](#deepest_open_on_path), [`float_in_pulled_column`](#float_in_pulled_column), [`float_item_stop`](#float_item_stop), [`float_founder_box`](#float_founder_box), [`defer_key_block`](#defer_key_block), [`defer_split`](#defer_split), [`float_group_pref_w`](#float_group_pref_w), [`float_founder_edges`](#float_founder_edges), [`run_width_in_float`](#run_width_in_float), [`defer_flush`](#defer_flush), [`blank_gap_run`](#blank_gap_run), [`float_gap_end`](#float_gap_end), [`layout_bfc`](#layout_bfc), [`one`](#one), [`place_line_atom`](#place_line_atom), [`atom_edges`](#atom_edges), [`atom_outer_width`](#atom_outer_width), [`holds`](#holds), [`nested_stop`](#nested_stop), [`box_shrink_width`](#box_shrink_width), [`reconcile_boxes_below`](#reconcile_boxes_below), [`reconcile_nested_run`](#reconcile_nested_run), [`reconcile_boxes`](#reconcile_boxes), [`oof_static_note`](#oof_static_note), [`flex_container_of`](#flex_container_of), [`oof_static_shift`](#oof_static_shift), [`oof_static_xy`](#oof_static_xy), [`band_common_box`](#band_common_box), [`band_shared_box`](#band_shared_box), [`runs_share_float`](#runs_share_float), [`layout_float_band`](#layout_float_band), [`layout_doc`](#layout_doc), [`position_doc`](#position_doc), [`defer_root_of`](#defer_root_of), [`defer_wants`](#defer_wants), [`input_box_width`](#input_box_width), [`input_field_width`](#input_field_width), [`field_chars_width`](#field_chars_width), [`field_text_height`](#field_text_height), [`select_box_width`](#select_box_width), [`control_content_width`](#control_content_width), [`control_atom_box`](#control_atom_box), [`control_atom_width`](#control_atom_width), [`control_pad`](#control_pad), [`control_font`](#control_font), [`button_box_width`](#button_box_width), [`draw_input_row`](#draw_input_row), [`blit_image_box`](#blit_image_box), [`image_row_rect`](#image_row_rect), [`paint_image_row`](#paint_image_row), [`video_stop`](#video_stop), [`video_read_frame`](#video_read_frame), [`video_play`](#video_play), [`video_seek_to`](#video_seek_to), [`video_position_s`](#video_position_s), [`video_toggle_pause`](#video_toggle_pause), [`mse_for_tab`](#mse_for_tab), [`mse_for_frame`](#mse_for_frame), [`mse_close_frame`](#mse_close_frame), [`video_display_size`](#video_display_size), [`video_row_rect`](#video_row_rect), [`paint_mse_frame`](#paint_mse_frame), [`mse_timeout`](#mse_timeout), [`mse_step`](#mse_step), [`blit_video_frame`](#blit_video_frame), [`paint_video_row`](#paint_video_row), [`row_line_slack`](#row_line_slack), [`row_align_offset`](#row_align_offset), [`align_inline_boxes`](#align_inline_boxes), [`row_justify_gap`](#row_justify_gap), [`box_path4`](#box_path4), [`box_path`](#box_path), [`box_ink_reach`](#box_ink_reach), [`bui_linear_grad`](#bui_linear_grad), [`border_default_color`](#border_default_color), [`paint_box_borders`](#paint_box_borders), [`paint_box_decoration`](#paint_box_decoration), [`fip_clear_hits`](#fip_clear_hits), [`fip_sync`](#fip_sync), [`fip_reveal`](#fip_reveal), [`paint_content_row`](#paint_content_row), [`paint_content_row_ex`](#paint_content_row_ex), [`ov_box_clips`](#ov_box_clips), [`box_is_transformed`](#box_is_transformed), [`box_transform_matrix`](#box_transform_matrix), [`repl_fx_begin`](#repl_fx_begin), [`repl_fx_end`](#repl_fx_end), [`width`](#width), [`repl_row_shift`](#repl_row_shift), [`valign_note_frag`](#valign_note_frag), [`valign_extend_line`](#valign_extend_line), [`valign_place_line`](#valign_place_line), [`valign_in_atom`](#valign_in_atom), [`valign_feed_parent`](#valign_feed_parent), [`valign_raise_atom`](#valign_raise_atom), [`valign_ibox_offset`](#valign_ibox_offset), [`valign_offset_line`](#valign_offset_line), [`valign_ibox_raise`](#valign_ibox_raise), [`repl_ascent`](#repl_ascent), [`paint_svg_box`](#paint_svg_box), [`ov_collect_chain`](#ov_collect_chain), [`row_owner_block_id`](#row_owner_block_id), [`ov_reconcile`](#ov_reconcile), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`flow_row_transparent`](#flow_row_transparent), [`flow_group_open`](#flow_group_open), [`flow_group_open_self`](#flow_group_open_self), [`flow_group_close`](#flow_group_close), [`bui_pop_group_composite`](#bui_pop_group_composite), [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`negz_owner_box`](#negz_owner_box), [`pinned_dy_at`](#pinned_dy_at), [`positioned_matrix`](#positioned_matrix), [`positioned_unproject`](#positioned_unproject), [`box_within`](#box_within), [`paint_oof_sub`](#paint_oof_sub), [`paint_positioned_one`](#paint_positioned_one), [`paint_owned_negz`](#paint_owned_negz), [`paint_nested_children`](#paint_nested_children), [`geom_from_layout`](#geom_from_layout), [`paint_canvas_background`](#paint_canvas_background), [`paint_positioned_layer`](#paint_positioned_layer), [`gui_prof_now_ms`](#gui_prof_now_ms), [`gui_prof_log`](#gui_prof_log), [`layout_for_frame`](#layout_for_frame), [`layout_cache_free`](#layout_cache_free), [`paint_structured`](#paint_structured), [`export_pdf`](#export_pdf), [`png_content_box`](#png_content_box), [`live_frame_view`](#live_frame_view), [`fill_frame_slot`](#fill_frame_slot), [`refresh_canvas_slots`](#refresh_canvas_slots), [`images_land`](#images_land), [`refresh_frame_images`](#refresh_frame_images), [`frame_view_size`](#frame_view_size), [`blit_frame_box`](#blit_frame_box), [`repaint_frames_of`](#repaint_frames_of), [`export_png`](#export_png), [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point), [`cursor_at_point`](#cursor_at_point), [`submit_proxy_for_box`](#submit_proxy_for_box), [`frames_after_input`](#frames_after_input), [`frame_press`](#frame_press), [`frame_capture_move`](#frame_capture_move), [`frame_hover`](#frame_hover), [`frame_capture_release`](#frame_capture_release), [`scroll_apply_request`](#scroll_apply_request), [`url_fragment`](#url_fragment), [`scroll_to_url_fragment`](#scroll_to_url_fragment), [`frag_hold_check`](#frag_hold_check), [`navigate_fragment_ex`](#navigate_fragment_ex), [`navigate_fragment`](#navigate_fragment), [`js_same_doc_fragment`](#js_same_doc_fragment), [`open_internal`](#open_internal), [`open_link_background`](#open_link_background), [`set_page_url`](#set_page_url), [`gui_ws_emit`](#gui_ws_emit), [`frames_drain`](#frames_drain), [`ws_apply_ops`](#ws_apply_ops), [`apply_history_ops`](#apply_history_ops), [`history_step`](#history_step), [`tab_index_of_uid`](#tab_index_of_uid), [`win_enqueue`](#win_enqueue), [`win_background_ticks`](#win_background_ticks), [`win_drain`](#win_drain), [`ext_bg_start`](#ext_bg_start), [`ext_bg_stop`](#ext_bg_stop), [`ext_storage_flush`](#ext_storage_flush), [`ext_route_page`](#ext_route_page), [`ext_from_bg`](#ext_from_bg), [`ext_action_count`](#ext_action_count), [`ext_grant_active`](#ext_grant_active), [`ext_action_name`](#ext_action_name), [`ext_panel_action`](#ext_panel_action), [`ext_panel_open`](#ext_panel_open), [`ext_panel_close`](#ext_panel_close), [`ext_panel_owns`](#ext_panel_owns), [`ext_panel_event`](#ext_panel_event), [`ext_panel_timeout`](#ext_panel_timeout), [`ext_panel_step`](#ext_panel_step), [`ext_panel_press`](#ext_panel_press), [`ext_panel_paint`](#ext_panel_paint), [`ext_view_surface`](#ext_view_surface), [`ext_window_gone`](#ext_window_gone), [`ext_page_index`](#ext_page_index), [`apply_click_result`](#apply_click_result), [`focus_follow_page`](#focus_follow_page), [`input_pump`](#input_pump), [`input_post`](#input_post), [`key_wait_step`](#key_wait_step), [`on_tab_async`](#on_tab_async), [`settle_page`](#settle_page), [`dispatch_click`](#dispatch_click), [`input_in_layout`](#input_in_layout), [`input_at_point`](#input_at_point), [`do_submit_post`](#do_submit_post), [`do_load_as`](#do_load_as), [`save_current_page`](#save_current_page), [`preview_drop`](#preview_drop), [`preview_step`](#preview_step), [`deliver_fetch_result`](#deliver_fetch_result), [`drain_fetch_results`](#drain_fetch_results), [`click_control`](#click_control), [`toggle_choice`](#toggle_choice), [`submit_form`](#submit_form), [`submit_form_now`](#submit_form_now), [`toggle_reader`](#toggle_reader), [`reopen_closed_tab`](#reopen_closed_tab), [`open_site_panel`](#open_site_panel), [`menu_activate`](#menu_activate), [`site_panel_now`](#site_panel_now), [`site_panel_act`](#site_panel_act), [`chrome_view_fill`](#chrome_view_fill), [`redraw`](#redraw), [`update_hover`](#update_hover), [`con_count`](#con_count), [`con_at`](#con_at), [`con_overflow`](#con_overflow), [`freebug_redraw`](#freebug_redraw), [`freebug_show`](#freebug_show), [`freebug_toggle`](#freebug_toggle), [`freebug_destroy`](#freebug_destroy), [`freebug_owns_surface`](#freebug_owns_surface), [`freebug_is_open`](#freebug_is_open), [`freebug_panes_invalidate`](#freebug_panes_invalidate), [`freebug_handle_key`](#freebug_handle_key), [`freebug_pointer_button`](#freebug_pointer_button), [`freebug_pointer_motion`](#freebug_pointer_motion), [`freebug_pointer_axis`](#freebug_pointer_axis), [`stop_loading`](#stop_loading), [`load_current`](#load_current), [`go_omnibox`](#go_omnibox), [`scroll_line_px`](#scroll_line_px), [`scroll_max`](#scroll_max), [`scroll_goal`](#scroll_goal), [`scroll_animate_to_ms`](#scroll_animate_to_ms), [`scroll_animate_to`](#scroll_animate_to), [`freebug_copy_console`](#freebug_copy_console), [`dispatch_js_event`](#dispatch_js_event), [`dispatch_mouse_event`](#dispatch_mouse_event), [`held`](#held), [`fip_open_bar`](#fip_open_bar), [`fip_close_bar`](#fip_close_bar), [`fip_click`](#fip_click), [`page_key_default`](#page_key_default), [`key_repeat_fire`](#key_repeat_fire)
- **Variables:** [`fb_buffer_listener`](#fb_buffer_listener), [`g_operator_insecure`](#g_operator_insecure), [`g_net_closed`](#g_net_closed), [`FLOW_ELLIPSIS`](#flow_ellipsis), [`bui_mask_cache_key`](#bui_mask_cache_key), [`wm_base_listener`](#wm_base_listener), [`xdg_surface_listener`](#xdg_surface_listener), [`toplevel_listener`](#toplevel_listener), [`deco_listener`](#deco_listener), [`data_device_listener`](#data_device_listener), [`keyboard_listener`](#keyboard_listener)

## Structs

<a id="repl_fx"></a>

### `repl_fx`

`struct` `const` | [gui/bui_shared.h:492](../../gui/bui_shared.h#L492)

```c
typedef struct repl_fx { const pv_box_def *def; rc_box box; } repl_fx;
```

An open compositing group of a replaced element (bui_replaced.c); def NULL = none was needed.

---

## Functions

<a id="now_ms"></a>

### `now_ms`

`function` | [gui/bui_shared.h:11](../../gui/bui_shared.h#L11)

```c
uint64_t now_ms(void);
```

**Returns:** `uint64_t`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`redraw`](gui.bui_events.c.md#redraw), [`reopen_closed_tab`](gui.bui_events.c.md#reopen_closed_tab), [`save_current_page`](gui.bui_events.c.md#save_current_page), [`submit_form_now`](gui.bui_events.c.md#submit_form_now), [`toggle_reader`](gui.bui_events.c.md#toggle_reader), [`blit_frame_box`](gui.bui_export.c.md#blit_frame_box), [`export_pdf`](gui.bui_export.c.md#export_pdf), [`export_png`](gui.bui_export.c.md#export_png), [`fill_frame_slot`](gui.bui_export.c.md#fill_frame_slot), [`schedule_js_tick`](gui.bui_fetch.c.md#schedule_js_tick) and 23 more

---

<a id="apply_theme"></a>

### `apply_theme`

`function` | [gui/bui_shared.h:12](../../gui/bui_shared.h#L12)

```c
void apply_theme(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`toggle_reader`](gui.bui_events.c.md#toggle_reader)

---

<a id="apply_zoom"></a>

### `apply_zoom`

`function` | [gui/bui_shared.h:13](../../gui/bui_shared.h#L13)

```c
void apply_zoom(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="ensure_buffer"></a>

### `ensure_buffer`

`function` | [gui/bui_shared.h:15](../../gui/bui_shared.h#L15)

```c
int ensure_buffer(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="read_file"></a>

### `read_file`

`function` | [gui/bui_shared.h:16](../../gui/bui_shared.h#L16)

```c
char *read_file(const char *path, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`_GNU_SOURCE`](gui.bui_load.c.md#_gnu_source), [`load_favorites`](gui.bui_load.c.md#load_favorites), [`arrives`](gui.bui_tabs.c.md#arrives), [`_POSIX_C_SOURCE`](gui.freedom_view.c.md#_posix_c_source), [`main`](gui.freedom_view.c.md#main), [`parent`](src.freedom.c.md#parent)

---

<a id="read_file_bounded"></a>

### `read_file_bounded`

`function` | [gui/bui_shared.h:17](../../gui/bui_shared.h#L17)

```c
uint8_t *read_file_bounded(const char *path, size_t cap, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `cap` | `size_t` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `uint8_t *`

*Called by:* [`gui_image_fetch_bg`](gui.bui_load.c.md#gui_image_fetch_bg)

---

<a id="build_file_origin"></a>

### `build_file_origin`

`function` | [gui/bui_shared.h:18](../../gui/bui_shared.h#L18)

```c
int build_file_origin(const char *path_or_url, char *out, size_t outsz);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path_or_url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="build_host_filter"></a>

### `build_host_filter`

`function` | [gui/bui_shared.h:19](../../gui/bui_shared.h#L19)

```c
hb_set *build_host_filter(void);
```

**Returns:** `hb_set *`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="build_js_filter"></a>

### `build_js_filter`

`function` | [gui/bui_shared.h:20](../../gui/bui_shared.h#L20)

```c
hb_set *build_js_filter(void);
```

**Returns:** `hb_set *`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="build_impersonate_optin"></a>

### `build_impersonate_optin`

`function` | [gui/bui_shared.h:21](../../gui/bui_shared.h#L21)

```c
int build_impersonate_optin(void);
```

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="freedom_write_dir"></a>

### `freedom_write_dir`

`function` | [gui/bui_shared.h:22](../../gui/bui_shared.h#L22)

```c
int freedom_write_dir(char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`http_cache_enable`](gui.browser_ui.c.md#http_cache_enable), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs)

---

<a id="aa_commit"></a>

### `aa_commit`

`function` | [gui/bui_shared.h:23](../../gui/bui_shared.h#L23)

```c
void aa_commit(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="add_current_host_to_list"></a>

### `add_current_host_to_list`

`function` | [gui/bui_shared.h:24](../../gui/bui_shared.h#L24)

```c
int add_current_host_to_list(browser_window *w, int sel);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_act`](gui.bui_events.c.md#site_panel_act)

---

<a id="host_list_edit"></a>

### `host_list_edit`

`function` | [gui/bui_shared.h:25](../../gui/bui_shared.h#L25)

```c
int host_list_edit(browser_window *w, int sel, const char *host, int add);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `add` | `int` |  |  |

**Returns:** `int`

---

<a id="http_cache_enable"></a>

### `http_cache_enable`

`function` | [gui/bui_shared.h:26](../../gui/bui_shared.h#L26)

```c
void http_cache_enable(browser_window *w, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `on` | `int` |  |  |

---

<a id="settings_open"></a>

### `settings_open`

`function` | [gui/bui_shared.h:29](../../gui/bui_shared.h#L29)

```c
int settings_open(browser_window *w, const char *query);
```

bui_settings.c: the native settings panel (spec/settings_page.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `query` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`_GNU_SOURCE`](gui.bui_tabs.c.md#_gnu_source)

---

<a id="settings_free"></a>

### `settings_free`

`function` | [gui/bui_shared.h:30](../../gui/bui_shared.h#L30)

```c
void settings_free(browser_window *w);
```

query names the category; 0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="settings_shown"></a>

### `settings_shown`

`function` | [gui/bui_shared.h:31](../../gui/bui_shared.h#L31)

```c
int settings_shown(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="settings_paint"></a>

### `settings_paint`

`function` | [gui/bui_shared.h:32](../../gui/bui_shared.h#L32)

```c
void settings_paint(cairo_t *cr, browser_window *w, double top, double h);
```

this tab shows it

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

---

<a id="settings_press"></a>

### `settings_press`

`function` | [gui/bui_shared.h:33](../../gui/bui_shared.h#L33)

```c
void settings_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="settings_hover"></a>

### `settings_hover`

`function` | [gui/bui_shared.h:34](../../gui/bui_shared.h#L34)

```c
int settings_hover(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="settings_key"></a>

### `settings_key`

`function` | [gui/bui_shared.h:35](../../gui/bui_shared.h#L35)

```c
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
```

returns the css_cursor

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

---

<a id="settings_focus_search"></a>

### `settings_focus_search`

`function` | [gui/bui_shared.h:36](../../gui/bui_shared.h#L36)

```c
void settings_focus_search(browser_window *w);
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="settings_field"></a>

### `settings_field`

`function` | [gui/bui_shared.h:37](../../gui/bui_shared.h#L37)

```c
tf_field *settings_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

---

<a id="settings_field_changed"></a>

### `settings_field_changed`

`function` | [gui/bui_shared.h:38](../../gui/bui_shared.h#L38)

```c
void settings_field_changed(browser_window *w);
```

the field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="load_favorites"></a>

### `load_favorites`

`function` | [gui/bui_shared.h:40](../../gui/bui_shared.h#L40)

```c
void load_favorites(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="omni_refresh"></a>

### `omni_refresh`

`function` | [gui/bui_shared.h:41](../../gui/bui_shared.h#L41)

```c
void omni_refresh(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="profile_sync"></a>

### `profile_sync`

`function` | [gui/bui_shared.h:42](../../gui/bui_shared.h#L42)

```c
void profile_sync(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`apply_zoom`](gui.browser_ui.c.md#apply_zoom), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`toggle_reader`](gui.bui_events.c.md#toggle_reader)

---

<a id="remember_visit"></a>

### `remember_visit`

`function` | [gui/bui_shared.h:43](../../gui/bui_shared.h#L43)

```c
void remember_visit(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="bookmark_star_state"></a>

### `bookmark_star_state`

`function` | [gui/bui_shared.h:44](../../gui/bui_shared.h#L44)

```c
int bookmark_star_state(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`chrome_hot_at`](gui.bui_tabs.c.md#chrome_hot_at)

---

<a id="bookmark_toggle_current"></a>

### `bookmark_toggle_current`

`function` | [gui/bui_shared.h:45](../../gui/bui_shared.h#L45)

```c
void bookmark_toggle_current(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="init_net_config"></a>

### `init_net_config`

`function` | [gui/bui_shared.h:46](../../gui/bui_shared.h#L46)

```c
void init_net_config(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="is_https_url"></a>

### `is_https_url`

`function` | [gui/bui_shared.h:47](../../gui/bui_shared.h#L47)

```c
int is_https_url(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="is_overlay_http_url"></a>

### `is_overlay_http_url`

`function` | [gui/bui_shared.h:48](../../gui/bui_shared.h#L48)

```c
int is_overlay_http_url(const char *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="host_from_url"></a>

### `host_from_url`

`function` | [gui/bui_shared.h:49](../../gui/bui_shared.h#L49)

```c
int host_from_url(const char *url, char *out, size_t outsz);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |
| `out` | `char *` |  |  |
| `outsz` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`show_fetch_error`](gui.bui_fetch.c.md#show_fetch_error)

---

<a id="toggle_fullscreen"></a>

### `toggle_fullscreen`

`function` | [gui/bui_shared.h:50](../../gui/bui_shared.h#L50)

```c
void toggle_fullscreen(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="input_is_editable"></a>

### `input_is_editable`

`function` | [gui/bui_shared.h:51](../../gui/bui_shared.h#L51)

```c
int input_is_editable(int input_type);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `int`

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now), [`focus_follow_page`](gui.bui_nav.c.md#focus_follow_page)

---

<a id="free_images"></a>

### `free_images`

`function` | [gui/bui_shared.h:52](../../gui/bui_shared.h#L52)

```c
void free_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ext_view_surface`](gui.bui_export.c.md#ext_view_surface), [`origin`](gui.bui_export.c.md#origin)

---

<a id="find_image"></a>

### `find_image`

`function` `const` | [gui/bui_shared.h:53](../../gui/bui_shared.h#L53)

```c
const ui_image *find_image(const browser_window *w, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `ui_image *`

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box), [`frame_view_size`](gui.bui_export.c.md#frame_view_size), [`refresh_canvas_slots`](gui.bui_export.c.md#refresh_canvas_slots), [`repaint_frames_of`](gui.bui_export.c.md#repaint_frames_of), [`image_display_size`](gui.bui_load.c.md#image_display_size), [`paint_video_row`](gui.bui_media.c.md#paint_video_row), [`video_display_size`](gui.bui_mse.c.md#video_display_size)

---

<a id="free_bg_images"></a>

### `free_bg_images`

`function` | [gui/bui_shared.h:54](../../gui/bui_shared.h#L54)

```c
void free_bg_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ext_view_surface`](gui.bui_export.c.md#ext_view_surface), [`origin`](gui.bui_export.c.md#origin), [`clear_doc`](gui.bui_load.c.md#clear_doc)

---

<a id="find_bg_image"></a>

### `find_bg_image`

`function` `const` | [gui/bui_shared.h:55](../../gui/bui_shared.h#L55)

```c
const ui_bg_image *find_bg_image(const browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `ui_bg_image *`

*Called by:* [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_box_decoration_grouped`](gui.bui_stack.c.md#paint_box_decoration_grouped), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="repl_edges_x"></a>

### `repl_edges_x`

`function` | [gui/bui_shared.h:57](../../gui/bui_shared.h#L57)

```c
double repl_edges_x(const repl_edges *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `repl_edges *` |  |  |

**Returns:** `double`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`row`](gui.bui_items.c.md#row), [`video_row_rect`](gui.bui_mse.c.md#video_row_rect)

---

<a id="repl_edges_y"></a>

### `repl_edges_y`

`function` | [gui/bui_shared.h:58](../../gui/bui_shared.h#L58)

```c
double repl_edges_y(const repl_edges *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `repl_edges *` |  |  |

**Returns:** `double`

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="set_packed_rgba"></a>

### `set_packed_rgba`

`function` | [gui/bui_shared.h:59](../../gui/bui_shared.h#L59)

```c
void set_packed_rgba(cairo_t *cr, int col);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `col` | `int` |  |  |

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders)

---

<a id="paint_replaced_frame"></a>

### `paint_replaced_frame`

`function` | [gui/bui_shared.h:60](../../gui/bui_shared.h#L60)

```c
void paint_replaced_frame(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double y, double cw, double ch);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `e` | `repl_edges *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `cw` | `double` |  |  |
| `ch` | `double` |  |  |

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`paint_svg_box`](gui.bui_replaced.c.md#paint_svg_box)

---

<a id="image_display_size"></a>

### `image_display_size`

`function` | [gui/bui_shared.h:63](../../gui/bui_shared.h#L63)

```c
int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`row`](gui.bui_items.c.md#row), [`box`](gui.bui_stack.c.md#box)

---

<a id="image_is_alt_text"></a>

### `image_is_alt_text`

`function` | [gui/bui_shared.h:65](../../gui/bui_shared.h#L65)

```c
int image_is_alt_text(const rd_block *blk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `blk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`placeholder_display_size`](gui.bui_load.c.md#placeholder_display_size)

---

<a id="image_alt_flows"></a>

### `image_alt_flows`

`function` | [gui/bui_shared.h:66](../../gui/bui_shared.h#L66)

```c
int image_alt_flows(const browser_window *w, const rd_block *blk, double box_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="placeholder_display_size"></a>

### `placeholder_display_size`

`function` | [gui/bui_shared.h:67](../../gui/bui_shared.h#L67)

```c
int placeholder_display_size(const rd_doc *doc, const rd_block *blk, double box_w, double *dw, double *dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`row`](gui.bui_items.c.md#row)

---

<a id="rebuild_inputs"></a>

### `rebuild_inputs`

`function` | [gui/bui_shared.h:69](../../gui/bui_shared.h#L69)

```c
void rebuild_inputs(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="refresh_inputs"></a>

### `refresh_inputs`

`function` | [gui/bui_shared.h:70](../../gui/bui_shared.h#L70)

```c
void refresh_inputs(browser_window *w, const rd_doc *old_doc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `old_doc` | `rd_doc *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="find_input_state"></a>

### `find_input_state`

`function` | [gui/bui_shared.h:71](../../gui/bui_shared.h#L71)

```c
ui_input_state *find_input_state(browser_window *w, const rd_block *blk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |

**Returns:** `ui_input_state *`

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now), [`toggle_choice`](gui.bui_events.c.md#toggle_choice)

---

<a id="set_doc"></a>

### `set_doc`

`function` | [gui/bui_shared.h:72](../../gui/bui_shared.h#L72)

```c
void set_doc(browser_window *w, rd_doc *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `d` | `rd_doc *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result), [`tab_restore`](gui.bui_tabs.c.md#tab_restore)

---

<a id="clear_doc"></a>

### `clear_doc`

`function` | [gui/bui_shared.h:73](../../gui/bui_shared.h#L73)

```c
void clear_doc(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`render_current_ex`](gui.bui_fetch.c.md#render_current_ex), [`show_fetch_error`](gui.bui_fetch.c.md#show_fetch_error), [`GET`](gui.bui_nav.c.md#get), [`_GNU_SOURCE`](gui.bui_tabs.c.md#_gnu_source), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="load_requests_reset"></a>

### `load_requests_reset`

`function` | [gui/bui_shared.h:74](../../gui/bui_shared.h#L74)

```c
void load_requests_reset(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="set_cache"></a>

### `set_cache`

`function` | [gui/bui_shared.h:75](../../gui/bui_shared.h#L75)

```c
void set_cache(browser_window *w, char *html, size_t len, const char *top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `top` | `char *` |  |  |

*Called by:* [`show_fetch_error`](gui.bui_fetch.c.md#show_fetch_error), [`GET`](gui.bui_nav.c.md#get), [`_GNU_SOURCE`](gui.bui_tabs.c.md#_gnu_source), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="img_css_w"></a>

### `img_css_w`

`function` | [gui/bui_shared.h:76](../../gui/bui_shared.h#L76)

```c
uint32_t img_css_w(const tab_image *img);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `uint32_t`

---

<a id="img_css_h"></a>

### `img_css_h`

`function` | [gui/bui_shared.h:77](../../gui/bui_shared.h#L77)

```c
uint32_t img_css_h(const tab_image *img);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `uint32_t`

---

<a id="surface_from_pixels"></a>

### `surface_from_pixels`

`function` | [gui/bui_shared.h:78](../../gui/bui_shared.h#L78)

```c
cairo_surface_t *surface_from_pixels(const tab_image *img);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `img` | `tab_image *` |  |  |

**Returns:** `cairo_surface_t *`

*Called by:* [`images_land`](gui.bui_export.c.md#images_land)

---

<a id="apply_auth"></a>

### `apply_auth`

`function` | [gui/bui_shared.h:80](../../gui/bui_shared.h#L80)

```c
void apply_auth(const browser_window *w, const char *url, sf_config *cfg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |

*Called by:* [`prepare_fetch`](gui.bui_load.c.md#prepare_fetch)

---

<a id="page_policy_host"></a>

### `page_policy_host`

`function` | [gui/bui_shared.h:88](../../gui/bui_shared.h#L88)

```c
int page_policy_host(const browser_window *w, char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`page_js_host_allowlisted`](gui.bui_fetch.c.md#page_js_host_allowlisted), [`page_host_allowlisted`](gui.bui_load.c.md#page_host_allowlisted)

---

<a id="page_host_allowlisted"></a>

### `page_host_allowlisted`

`function` | [gui/bui_shared.h:89](../../gui/bui_shared.h#L89)

```c
int page_host_allowlisted(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now), [`wc_derive`](gui.bui_fetch.c.md#wc_derive)

---

<a id="apply_operator_override"></a>

### `apply_operator_override`

`function` | [gui/bui_shared.h:91](../../gui/bui_shared.h#L91)

```c
void apply_operator_override(sf_config *cfg);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cfg` | `sf_config *` |  |  |

---

<a id="net_ctx_lock"></a>

### `net_ctx_lock`

`function` | [gui/bui_shared.h:93](../../gui/bui_shared.h#L93)

```c
void net_ctx_lock(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="net_ctx_unlock"></a>

### `net_ctx_unlock`

`function` | [gui/bui_shared.h:94](../../gui/bui_shared.h#L94)

```c
void net_ctx_unlock(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="gui_subresource_fetch"></a>

### `gui_subresource_fetch`

`function` | [gui/bui_shared.h:95](../../gui/bui_shared.h#L95)

```c
int gui_subresource_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_body_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="gui_net_ctx_free"></a>

### `gui_net_ctx_free`

`function` | [gui/bui_shared.h:99](../../gui/bui_shared.h#L99)

```c
void gui_net_ctx_free(void *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

---

<a id="gui_net_ctx_new"></a>

### `gui_net_ctx_new`

`function` | [gui/bui_shared.h:100](../../gui/bui_shared.h#L100)

```c
gui_net_ctx *gui_net_ctx_new(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `gui_net_ctx *`

---

<a id="gui_net_ctx_retire"></a>

### `gui_net_ctx_retire`

`function` | [gui/bui_shared.h:101](../../gui/bui_shared.h#L101)

```c
void gui_net_ctx_retire(gui_net_ctx *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `gui_net_ctx *` |  |  |

---

<a id="gui_async_fetch"></a>

### `gui_async_fetch`

`function` | [gui/bui_shared.h:102](../../gui/bui_shared.h#L102)

```c
int gui_async_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_body_len, char **out_ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_body_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="gui_image_fetch"></a>

### `gui_image_fetch`

`function` | [gui/bui_shared.h:106](../../gui/bui_shared.h#L106)

```c
int gui_image_fetch(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_len, char **out_ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="gui_image_fetch_bg"></a>

### `gui_image_fetch_bg`

`function` | [gui/bui_shared.h:110](../../gui/bui_shared.h#L110)

```c
int gui_image_fetch_bg(void *vctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out_len, char **out_ctype);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out_len` | `size_t *` |  |  |
| `out_ctype` | `char **` |  |  |

**Returns:** `int`

---

<a id="prepare_fetch"></a>

### `prepare_fetch`

`function` | [gui/bui_shared.h:114](../../gui/bui_shared.h#L114)

```c
int prepare_fetch(browser_window *w, const char *url, sf_config *cfg, fetch_prep *pr);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `pr` | `fetch_prep *` |  |  |

**Returns:** `int`

*Called by:* [`GET`](gui.bui_nav.c.md#get), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="fetch_job_free"></a>

### `fetch_job_free`

`function` | [gui/bui_shared.h:116](../../gui/bui_shared.h#L116)

```c
void fetch_job_free(fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `fetch_job *` |  |  |

*Called by:* [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results), [`preview_drop`](gui.bui_events.c.md#preview_drop), [`preview_step`](gui.bui_events.c.md#preview_step), [`tab_ctx_release`](gui.bui_tabs.c.md#tab_ctx_release)

---

<a id="nav_supersede"></a>

### `nav_supersede`

`function` | [gui/bui_shared.h:117](../../gui/bui_shared.h#L117)

```c
void nav_supersede(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`stop_loading`](gui.browser_ui.c.md#stop_loading), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`GET`](gui.bui_nav.c.md#get), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="fetch_launch"></a>

### `fetch_launch`

`function` | [gui/bui_shared.h:118](../../gui/bui_shared.h#L118)

```c
int fetch_launch(browser_window *w, const char *url, const sf_config *cfg, int allowlisted, int is_post, const void *body, size_t body_len, const char *content_type);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `cfg` | `sf_config *` |  |  |
| `allowlisted` | `int` |  |  |
| `is_post` | `int` |  |  |
| `body` | `void *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`GET`](gui.bui_nav.c.md#get), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="memo_surface_free"></a>

### `memo_surface_free`

`function` | [gui/bui_shared.h:121](../../gui/bui_shared.h#L121)

```c
void memo_surface_free(void *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `void *` |  |  |

---

<a id="is_frame_href"></a>

### `is_frame_href`

`function` | [gui/bui_shared.h:122](../../gui/bui_shared.h#L122)

```c
int is_frame_href(const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box), [`live_frame_view`](gui.bui_export.c.md#live_frame_view), [`repaint_frames_of`](gui.bui_export.c.md#repaint_frames_of), [`video_at_point`](gui.bui_hit.c.md#video_at_point)

---

<a id="is_canvas_href"></a>

### `is_canvas_href`

`function` | [gui/bui_shared.h:123](../../gui/bui_shared.h#L123)

```c
int is_canvas_href(const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`refresh_canvas_slots`](gui.bui_export.c.md#refresh_canvas_slots)

---

<a id="fill_canvas_slot"></a>

### `fill_canvas_slot`

`function` | [gui/bui_shared.h:124](../../gui/bui_shared.h#L124)

```c
void fill_canvas_slot(const rd_doc *doc, const rd_block *b, ui_image *slot);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `slot` | `ui_image *` |  |  |

*Called by:* [`refresh_canvas_slots`](gui.bui_export.c.md#refresh_canvas_slots)

---

<a id="image_ask"></a>

### `image_ask`

`function` | [gui/bui_shared.h:125](../../gui/bui_shared.h#L125)

```c
void image_ask(browser_window *w, const char *href, int *state);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |
| `state` | `int *` |  |  |

*Called by:* [`once`](gui.bui_frame.c.md#once)

---

<a id="load_images"></a>

### `load_images`

`function` | [gui/bui_shared.h:126](../../gui/bui_shared.h#L126)

```c
void load_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int defer);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `defer` | `int` |  |  |

*Called by:* [`ext_view_surface`](gui.bui_export.c.md#ext_view_surface), [`origin`](gui.bui_export.c.md#origin)

---

<a id="load_bg_images"></a>

### `load_bg_images`

`function` | [gui/bui_shared.h:128](../../gui/bui_shared.h#L128)

```c
void load_bg_images(browser_window *w, tab *t, tab_fetch_fn img_fetch, void *fetch_ctx, int lazy);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |
| `lazy` | `int` |  |  |

*Called by:* [`ext_view_surface`](gui.bui_export.c.md#ext_view_surface), [`origin`](gui.bui_export.c.md#origin), [`show_images`](gui.bui_fetch.c.md#show_images), [`string`](gui.bui_fetch.c.md#string)

---

<a id="page_js_host_allowlisted"></a>

### `page_js_host_allowlisted`

`function` | [gui/bui_shared.h:130](../../gui/bui_shared.h#L130)

```c
int page_js_host_allowlisted(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now)

---

<a id="compute_page_js"></a>

### `compute_page_js`

`function` | [gui/bui_shared.h:131](../../gui/bui_shared.h#L131)

```c
int compute_page_js(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="page_trusted"></a>

### `page_trusted`

`function` | [gui/bui_shared.h:132](../../gui/bui_shared.h#L132)

```c
int page_trusted(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now), [`fetch_launch`](gui.bui_fetch.c.md#fetch_launch), [`gui_net_ctx_new`](gui.bui_load.c.md#gui_net_ctx_new), [`gui_subresource_fetch`](gui.bui_load.c.md#gui_subresource_fetch), [`video_play`](gui.bui_media.c.md#video_play), [`ws_apply_ops`](gui.bui_nav.c.md#ws_apply_ops)

---

<a id="seed_session_cookies"></a>

### `seed_session_cookies`

`function` | [gui/bui_shared.h:134](../../gui/bui_shared.h#L134)

```c
void seed_session_cookies(tab *t, int trusted, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |
| `trusted` | `int` |  |  |
| `url` | `char *` |  |  |

---

<a id="gui_seed_extensions"></a>

### `gui_seed_extensions`

`function` | [gui/bui_shared.h:136](../../gui/bui_shared.h#L136)

```c
void gui_seed_extensions(browser_window *w, tab *t, const char *url);
```

The user's WebExtension content scripts for a top document at url (spec/webext.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`ext_panel_open`](gui.bui_popup.c.md#ext_panel_open)

---

<a id="seed_local_storage"></a>

### `seed_local_storage`

`function` | [gui/bui_shared.h:137](../../gui/bui_shared.h#L137)

```c
void seed_local_storage(browser_window *w, tab *t, int trusted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `trusted` | `int` |  |  |

---

<a id="collect_local_storage"></a>

### `collect_local_storage`

`function` | [gui/bui_shared.h:138](../../gui/bui_shared.h#L138)

```c
void collect_local_storage(browser_window *w, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="live_release"></a>

### `live_release`

`function` | [gui/bui_shared.h:139](../../gui/bui_shared.h#L139)

```c
void live_release(page_live *l);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `l` | `page_live *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`tab_ctx_release`](gui.bui_tabs.c.md#tab_ctx_release), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="close_page_worker"></a>

### `close_page_worker`

`function` | [gui/bui_shared.h:140](../../gui/bui_shared.h#L140)

```c
void close_page_worker(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="drop_repl_worker"></a>

### `drop_repl_worker`

`function` | [gui/bui_shared.h:141](../../gui/bui_shared.h#L141)

```c
void drop_repl_worker(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="gui_viewport_w"></a>

### `gui_viewport_w`

`function` | [gui/bui_shared.h:142](../../gui/bui_shared.h#L142)

```c
int gui_viewport_w(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="gui_viewport_h"></a>

### `gui_viewport_h`

`function` | [gui/bui_shared.h:143](../../gui/bui_shared.h#L143)

```c
int gui_viewport_h(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="schedule_js_tick"></a>

### `schedule_js_tick`

`function` | [gui/bui_shared.h:144](../../gui/bui_shared.h#L144)

```c
void schedule_js_tick(browser_window *w, int next_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `next_ms` | `int` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="fonts_drop"></a>

### `fonts_drop`

`function` | [gui/bui_shared.h:145](../../gui/bui_shared.h#L145)

```c
void fonts_drop(pgl_fonts *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="fonts_sync"></a>

### `fonts_sync`

`function` | [gui/bui_shared.h:146](../../gui/bui_shared.h#L146)

```c
void fonts_sync(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="page_leave"></a>

### `page_leave`

`function` | [gui/bui_shared.h:147](../../gui/bui_shared.h#L147)

```c
void page_leave(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="show_images"></a>

### `show_images`

`function` | [gui/bui_shared.h:148](../../gui/bui_shared.h#L148)

```c
void show_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="render_apply"></a>

### `render_apply`

`function` | [gui/bui_shared.h:149](../../gui/bui_shared.h#L149)

```c
void render_apply(browser_window *w, gui_load *g, int allow_js_nav, int keep);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `g` | `gui_load *` |  |  |
| `allow_js_nav` | `int` |  |  |
| `keep` | `int` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`render_current_ex`](gui.bui_fetch.c.md#render_current_ex)

---

<a id="render_current_ex"></a>

### `render_current_ex`

`function` | [gui/bui_shared.h:150](../../gui/bui_shared.h#L150)

```c
void render_current_ex(browser_window *w, int allow_js_nav);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `allow_js_nav` | `int` |  |  |

*Called by:* [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="load_launch"></a>

### `load_launch`

`function` | [gui/bui_shared.h:151](../../gui/bui_shared.h#L151)

```c
int load_launch(browser_window *w, fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`render_current`](gui.bui_fetch.c.md#render_current)

---

<a id="render_current"></a>

### `render_current`

`function` | [gui/bui_shared.h:152](../../gui/bui_shared.h#L152)

```c
void render_current(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`toggle_reader`](gui.bui_events.c.md#toggle_reader), [`add_current_host_to_list`](gui.bui_load.c.md#add_current_host_to_list), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="show_busy"></a>

### `show_busy`

`function` | [gui/bui_shared.h:153](../../gui/bui_shared.h#L153)

```c
void show_busy(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`GET`](gui.bui_nav.c.md#get), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="show_fetch_error"></a>

### `show_fetch_error`

`function` | [gui/bui_shared.h:154](../../gui/bui_shared.h#L154)

```c
void show_fetch_error(browser_window *w, const char *url, sf_status ss, int allowlisted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `ss` | `sf_status` |  |  |
| `allowlisted` | `int` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="identity_commit"></a>

### `identity_commit`

`function` | [gui/bui_shared.h:156](../../gui/bui_shared.h#L156)

```c
void identity_commit(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="identity_load"></a>

### `identity_load`

`function` | [gui/bui_shared.h:157](../../gui/bui_shared.h#L157)

```c
void identity_load(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="do_load"></a>

### `do_load`

`function` | [gui/bui_shared.h:158](../../gui/bui_shared.h#L158)

```c
void do_load(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`load_current`](gui.browser_ui.c.md#load_current), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`do_load_as`](gui.bui_nav.c.md#do_load_as), [`reference`](gui.bui_nav.c.md#reference), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="tab_save"></a>

### `tab_save`

`function` | [gui/bui_shared.h:159](../../gui/bui_shared.h#L159)

```c
void tab_save(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="tab_restore"></a>

### `tab_restore`

`function` | [gui/bui_shared.h:160](../../gui/bui_shared.h#L160)

```c
void tab_restore(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="tab_ctx_release"></a>

### `tab_ctx_release`

`function` | [gui/bui_shared.h:161](../../gui/bui_shared.h#L161)

```c
void tab_ctx_release(tab_ctx *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `tab_ctx *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="tab_switch"></a>

### `tab_switch`

`function` | [gui/bui_shared.h:162](../../gui/bui_shared.h#L162)

```c
void tab_switch(browser_window *w, int idx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `idx` | `int` |  |  |

*Called by:* [`open_link_background`](gui.bui_nav.c.md#open_link_background), [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="tab_new"></a>

### `tab_new`

`function` | [gui/bui_shared.h:163](../../gui/bui_shared.h#L163)

```c
void tab_new(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate), [`reopen_closed_tab`](gui.bui_events.c.md#reopen_closed_tab), [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="uitab_close"></a>

### `uitab_close`

`function` | [gui/bui_shared.h:164](../../gui/bui_shared.h#L164)

```c
void uitab_close(browser_window *w, int idx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `idx` | `int` |  |  |

*Called by:* [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="tab_move"></a>

### `tab_move`

`function` | [gui/bui_shared.h:166](../../gui/bui_shared.h#L166)

```c
void tab_move(browser_window *w, int from, int to);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `from` | `int` |  |  |
| `to` | `int` |  |  |

*Called by:* [`open_link_background`](gui.bui_nav.c.md#open_link_background)

---

<a id="tab_drag_motion"></a>

### `tab_drag_motion`

`function` | [gui/bui_shared.h:167](../../gui/bui_shared.h#L167)

```c
void tab_drag_motion(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="tab_title"></a>

### `tab_title`

`function` `const` | [gui/bui_shared.h:168](../../gui/bui_shared.h#L168)

```c
const char *tab_title(const browser_window *w, int i, char *buf, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `i` | `int` |  |  |
| `buf` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill)

---

<a id="toolbar_top"></a>

### `toolbar_top`

`function` | [gui/bui_shared.h:169](../../gui/bui_shared.h#L169)

```c
double toolbar_top(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="content_geometry"></a>

### `content_geometry`

`function` | [gui/bui_shared.h:170](../../gui/bui_shared.h#L170)

```c
void content_geometry(const browser_window *w, double *top, double *height);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `top` | `double *` |  |  |
| `height` | `double *` |  |  |

*Called by:* [`scroll_max`](gui.browser_ui.c.md#scroll_max), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`input_at_point`](gui.bui_nav.c.md#input_at_point), [`settings_hover`](gui.bui_settings.c.md#settings_hover), [`settings_press`](gui.bui_settings.c.md#settings_press)

---

<a id="page_gutter"></a>

### `page_gutter`

`function` | [gui/bui_shared.h:171](../../gui/bui_shared.h#L171)

```c
double page_gutter(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`input_at_point`](gui.bui_nav.c.md#input_at_point), [`fip_reveal`](gui.bui_paint.c.md#fip_reveal), [`content_geometry`](gui.bui_tabs.c.md#content_geometry)

---

<a id="content_margin_x"></a>

### `content_margin_x`

`function` | [gui/bui_shared.h:172](../../gui/bui_shared.h#L172)

```c
double content_margin_x(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="content_width"></a>

### `content_width`

`function` | [gui/bui_shared.h:173](../../gui/bui_shared.h#L173)

```c
double content_width(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="html_center_offset"></a>

### `html_center_offset`

`function` | [gui/bui_shared.h:174](../../gui/bui_shared.h#L174)

```c
double html_center_offset(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="scrollbar_metrics"></a>

### `scrollbar_metrics`

`function` | [gui/bui_shared.h:175](../../gui/bui_shared.h#L175)

```c
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y, double *thumb_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `track_x` | `double *` |  |  |
| `track_y` | `double *` |  |  |
| `track_h` | `double *` |  |  |
| `thumb_y` | `double *` |  |  |
| `thumb_h` | `double *` |  |  |

**Returns:** `int`

---

<a id="scrollbar_drag_to"></a>

### `scrollbar_drag_to`

`function` | [gui/bui_shared.h:177](../../gui/bui_shared.h#L177)

```c
void scrollbar_drag_to(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="draw_scrollbar"></a>

### `draw_scrollbar`

`function` | [gui/bui_shared.h:178](../../gui/bui_shared.h#L178)

```c
void draw_scrollbar(cairo_t *cr, const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="resize_edge_at"></a>

### `resize_edge_at`

`function` | [gui/bui_shared.h:179](../../gui/bui_shared.h#L179)

```c
uint32_t resize_edge_at(const browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `uint32_t`

---

<a id="hot_actionable"></a>

### `hot_actionable`

`function` | [gui/bui_shared.h:181](../../gui/bui_shared.h#L181)

```c
int hot_actionable(const browser_window *w, ui_hot hot);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `hot` | `ui_hot` |  |  |

**Returns:** `int`

*Called by:* [`element`](gui.browser_ui.c.md#element)

---

<a id="rc_float_clear"></a>

### `rc_float_clear`

`function` | [gui/bui_shared.h:183](../../gui/bui_shared.h#L183)

```c
void rc_float_clear(rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box), [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="rc_box_is_open"></a>

### `rc_box_is_open`

`function` | [gui/bui_shared.h:184](../../gui/bui_shared.h#L184)

```c
int rc_box_is_open(const rc_state *s, int block_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `block_id` | `int` |  |  |

**Returns:** `int`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom)

---

<a id="rc_float_clear_side"></a>

### `rc_float_clear_side`

`function` | [gui/bui_shared.h:188](../../gui/bui_shared.h#L188)

```c
int rc_float_clear_side(rc_state *s, int clear, double margin);
```

`clear` (css_clear) of an element whose collapsed top margin is [`margin`](gui.bui_docflow.c.md#margin): forgets the floats it clears and puts cur_top where the margin ends at their bottom, if that is lower (CSS 2.1 9.5.2).

1 when the clearance moved it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `clear` | `int` |  |  |
| `margin` | `double` |  |  |

**Returns:** `int`

*Called by:* [`children`](gui.bui_boxes.c.md#children), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="line_limit"></a>

### `line_limit`

`function` | [gui/bui_shared.h:189](../../gui/bui_shared.h#L189)

```c
double line_limit(const rc_state *s, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="rc_free"></a>

### `rc_free`

`function` | [gui/bui_shared.h:190](../../gui/bui_shared.h#L190)

```c
void rc_free(rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

*Called by:* [`layout_bfc`](gui.bui_bfc.c.md#layout_bfc), [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_cache_free`](gui.bui_frame.c.md#layout_cache_free), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`hit_layout_done`](gui.bui_hit.c.md#hit_layout_done)

---

<a id="snap_to_device"></a>

### `snap_to_device`

`function` | [gui/bui_shared.h:191](../../gui/bui_shared.h#L191)

```c
void snap_to_device(cairo_t *cr, double *x, double *y, double *w, double *h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `w` | `double *` |  |  |
| `h` | `double *` |  |  |

---

<a id="print_layout"></a>

### `print_layout`

`function` | [gui/bui_shared.h:192](../../gui/bui_shared.h#L192)

```c
void print_layout(FILE *fp, const rd_doc *doc, const rc_layout *Lp, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fp` | `FILE *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `Lp` | `rc_layout *` |  |  |
| `content_w` | `double` |  |  |

---

<a id="rc_add_box"></a>

### `rc_add_box`

`function` | [gui/bui_shared.h:193](../../gui/bui_shared.h#L193)

```c
rc_box *rc_add_box(rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_box *`

*Called by:* [`children`](gui.bui_boxes.c.md#children), [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="rc_add_frag"></a>

### `rc_add_frag`

`function` | [gui/bui_shared.h:194](../../gui/bui_shared.h#L194)

```c
rc_frag *rc_add_frag(rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_frag *`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`stack`](gui.bui_clamp.c.md#stack), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="drop_rows_past"></a>

### `drop_rows_past`

`function` | [gui/bui_shared.h:197](../../gui/bui_shared.h#L197)

```c
void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);
```

Keeps the first `lines` rows of a block whose content is rows [row0, nrow) and boxes [box0, nbox), ending the last one with an ellipsis before x = right.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `row0` | `size_t` |  |  |
| `box0` | `size_t` |  |  |
| `bottom` | `double` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box)

---

<a id="clamp_lines"></a>

### `clamp_lines`

`function` | [gui/bui_shared.h:198](../../gui/bui_shared.h#L198)

```c
void clamp_lines(rc_layout *L, rc_state *s, size_t row0, size_t box0, int lines, double right);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `row0` | `size_t` |  |  |
| `box0` | `size_t` |  |  |
| `lines` | `int` |  |  |
| `right` | `double` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box), [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="rc_add_row"></a>

### `rc_add_row`

`function` | [gui/bui_shared.h:199](../../gui/bui_shared.h#L199)

```c
rc_row *rc_add_row(rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `rc_row *`

---

<a id="content_font_ex"></a>

### `content_font_ex`

`function` | [gui/bui_shared.h:200](../../gui/bui_shared.h#L200)

```c
void content_font_ex(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh, int local);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `family` | `int` |  |  |
| `wfh` | `unsigned` |  |  |
| `local` | `int` |  |  |

*Called by:* [`control_font`](gui.bui_control.c.md#control_font), [`flow_text_block`](gui.bui_flow.c.md#flow_text_block), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="content_font"></a>

### `content_font`

`function` | [gui/bui_shared.h:202](../../gui/bui_shared.h#L202)

```c
void content_font(cairo_t *cr, double size, int bold, int italic, int family, unsigned wfh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `family` | `int` |  |  |
| `wfh` | `unsigned` |  |  |

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration), [`box`](gui.bui_stack.c.md#box)

---

<a id="set_rgb_alpha"></a>

### `set_rgb_alpha`

`function` | [gui/bui_shared.h:204](../../gui/bui_shared.h#L204)

```c
void set_rgb_alpha(cairo_t *cr, ui_rgb c, int opacity);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `c` | `ui_rgb` |  |  |
| `opacity` | `int` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="utf8_clen"></a>

### `utf8_clen`

`function` | [gui/bui_shared.h:205](../../gui/bui_shared.h#L205)

```c
size_t utf8_clen(const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`stack`](gui.bui_clamp.c.md#stack)

---

<a id="measure_slice"></a>

### `measure_slice`

`function` | [gui/bui_shared.h:206](../../gui/bui_shared.h#L206)

```c
double measure_slice(cairo_t *cr, const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

**Returns:** `double`

*Called by:* [`button_box_width`](gui.bui_control.c.md#button_box_width), [`control_content_width`](gui.bui_control.c.md#control_content_width), [`field_chars_width`](gui.bui_control.c.md#field_chars_width), [`select_box_width`](gui.bui_control.c.md#select_box_width), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`styled_advance`](gui.bui_text.c.md#styled_advance), [`styled_draw`](gui.bui_text.c.md#styled_draw)

---

<a id="draw_slice"></a>

### `draw_slice`

`function` | [gui/bui_shared.h:207](../../gui/bui_shared.h#L207)

```c
void draw_slice(cairo_t *cr, double x, double baseline, const char *s, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `baseline` | `double` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="frag_styled"></a>

### `frag_styled`

`function` | [gui/bui_shared.h:208](../../gui/bui_shared.h#L208)

```c
int frag_styled(const rc_frag *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `rc_frag *` |  |  |

**Returns:** `int`

---

<a id="styled_advance"></a>

### `styled_advance`

`function` | [gui/bui_shared.h:209](../../gui/bui_shared.h#L209)

```c
double styled_advance(cairo_t *cr, const rc_frag *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `f` | `rc_frag *` |  |  |

**Returns:** `double`

*Called by:* [`stack`](gui.bui_clamp.c.md#stack)

---

<a id="styled_draw"></a>

### `styled_draw`

`function` | [gui/bui_shared.h:210](../../gui/bui_shared.h#L210)

```c
void styled_draw(cairo_t *cr, double x, double baseline, const rc_frag *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `baseline` | `double` |  |  |
| `f` | `rc_frag *` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="block_style"></a>

### `block_style`

`function` | [gui/bui_shared.h:211](../../gui/bui_shared.h#L211)

```c
void block_style(const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb *color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `size` | `double *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `underline` | `int *` |  |  |
| `color` | `ui_rgb *` |  |  |

*Called by:* [`block_text_style`](gui.bui_flow.c.md#block_text_style)

---

<a id="block_margins"></a>

### `block_margins`

`function` | [gui/bui_shared.h:213](../../gui/bui_shared.h#L213)

```c
void block_margins(const ui_theme *th, const rd_block *b, double cb_w, double *top_px, double *bottom_px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `cb_w` | `double` |  |  |
| `top_px` | `double *` |  |  |
| `bottom_px` | `double *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="leave_inline_box"></a>

### `leave_inline_box`

`function` | [gui/bui_shared.h:215](../../gui/bui_shared.h#L215)

```c
void leave_inline_box(rc_layout *L, rc_state *s, const rd_doc *doc, int block_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="flush_line"></a>

### `flush_line`

`function` | [gui/bui_shared.h:216](../../gui/bui_shared.h#L216)

```c
void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`children`](gui.bui_boxes.c.md#children), [`close_top_box`](gui.bui_boxes.c.md#close_top_box), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`layout_container`](gui.bui_container.c.md#layout_container), [`flow_text_block`](gui.bui_flow.c.md#flow_text_block), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="open_line_height"></a>

### `open_line_height`

`function` | [gui/bui_shared.h:217](../../gui/bui_shared.h#L217)

```c
double open_line_height(const rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

**Returns:** `double`

---

<a id="open_line"></a>

### `open_line`

`function` | [gui/bui_shared.h:218](../../gui/bui_shared.h#L218)

```c
void open_line(rc_layout *L, rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`flow_text_block`](gui.bui_flow.c.md#flow_text_block), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="flow_emit_frag"></a>

### `flow_emit_frag`

`function` | [gui/bui_shared.h:219](../../gui/bui_shared.h#L219)

```c
void flow_emit_frag(rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *text, size_t len, double width, double size, int bold, int italic, int underline, int strike, int overline, ui_rgb color, const char *href, dom_node_id node_id, int block_id, const rc_ext *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `width` | `double` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `underline` | `int` |  |  |
| `strike` | `int` |  |  |
| `overline` | `int` |  |  |
| `color` | `ui_rgb` |  |  |
| `href` | `char *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `block_id` | `int` |  |  |
| `x` | `rc_ext *` |  |  |

*Called by:* [`flow_text_block`](gui.bui_flow.c.md#flow_text_block)

---

<a id="flow_smallcaps_word"></a>

### `flow_smallcaps_word`

`function` | [gui/bui_shared.h:224](../../gui/bui_shared.h#L224)

```c
double flow_smallcaps_word(cairo_t *cr, rc_layout *L, rc_state *s, cairo_font_extents_t *fe, const char *w, size_t wl, double size, int bold, int italic, int underline, int strike, int overline, ui_rgb color, const char *href, dom_node_id node_id, int block_id, const rc_ext *x)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `w` | `char *` |  |  |
| `wl` | `size_t` |  |  |
| `size` | `double` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `underline` | `int` |  |  |
| `strike` | `int` |  |  |
| `overline` | `int` |  |  |
| `color` | `ui_rgb` |  |  |
| `href` | `char *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `block_id` | `int` |  |  |
| `x` | `rc_ext *` |  |  |

**Returns:** `double`

---

<a id="svg_intrinsic_size"></a>

### `svg_intrinsic_size`

`function` | [gui/bui_shared.h:231](../../gui/bui_shared.h#L231)

```c
void svg_intrinsic_size(const rd_block *b, double *out_w, double *out_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `out_w` | `double *` |  |  |
| `out_h` | `double *` |  |  |

*Called by:* [`row`](gui.bui_items.c.md#row)

---

<a id="svg_pct_height"></a>

### `svg_pct_height`

`function` | [gui/bui_shared.h:232](../../gui/bui_shared.h#L232)

```c
int svg_pct_height(const rd_doc *doc, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

---

<a id="replaced_is_inline_level"></a>

### `replaced_is_inline_level`

`function` | [gui/bui_shared.h:233](../../gui/bui_shared.h#L233)

```c
int replaced_is_inline_level(const rc_state *s, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="line_mate_box"></a>

### `line_mate_box`

`function` | [gui/bui_shared.h:234](../../gui/bui_shared.h#L234)

```c
int line_mate_box(const rd_doc *doc, const rd_block *b, size_t mate, int *align);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `mate` | `size_t` |  |  |
| `align` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="replaced_opens_inline_line"></a>

### `replaced_opens_inline_line`

`function` | [gui/bui_shared.h:235](../../gui/bui_shared.h#L235)

```c
size_t replaced_opens_inline_line(const rd_doc *doc, size_t i, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`reconcile_nested_run`](gui.bui_boxes.c.md#reconcile_nested_run), [`inlines`](gui.bui_flow.c.md#inlines), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="place_inline_replaced"></a>

### `place_inline_replaced`

`function` | [gui/bui_shared.h:236](../../gui/bui_shared.h#L236)

```c
int place_inline_replaced(cairo_t *cr, rc_layout *L, rc_state *s, const ui_theme *th, const browser_window *w, const rd_block *b, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="shift_relative_images"></a>

### `shift_relative_images`

`function` | [gui/bui_shared.h:239](../../gui/bui_shared.h#L239)

```c
void shift_relative_images(rc_layout *L, const rd_doc *doc, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="emit_replaced_row"></a>

### `emit_replaced_row`

`function` | [gui/bui_shared.h:240](../../gui/bui_shared.h#L240)

```c
int emit_replaced_row(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double content_w, const rd_doc *doc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="block_text_style"></a>

### `block_text_style`

`function` | [gui/bui_shared.h:243](../../gui/bui_shared.h#L243)

```c
void block_text_style(const browser_window *w, const ui_theme *th, const rd_block *b, double *size, int *bold, int *italic, int *underline, ui_rgb *color);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `size` | `double *` |  |  |
| `bold` | `int *` |  |  |
| `italic` | `int *` |  |  |
| `underline` | `int *` |  |  |
| `color` | `ui_rgb *` |  |  |

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="flow_text_block"></a>

### `flow_text_block`

`function` | [gui/bui_shared.h:246](../../gui/bui_shared.h#L246)

```c
void flow_text_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_block *b, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="flow_nested_block"></a>

### `flow_nested_block`

`function` | [gui/bui_shared.h:249](../../gui/bui_shared.h#L249)

```c
void flow_nested_block(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, size_t i, size_t end, double width);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `width` | `double` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="css_align_to_bt"></a>

### `css_align_to_bt`

`function` | [gui/bui_shared.h:252](../../gui/bui_shared.h#L252)

```c
int css_align_to_bt(int align_kw);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `align_kw` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`itself`](gui.bui_items.c.md#itself)

---

<a id="box_edge_px"></a>

### `box_edge_px`

`function` | [gui/bui_shared.h:253](../../gui/bui_shared.h#L253)

```c
double box_edge_px(int wpx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wpx` | `int` |  |  |

**Returns:** `double`

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`atom_edges`](gui.bui_boxes.c.md#atom_edges), [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`control_atom_width`](gui.bui_control.c.md#control_atom_width), [`float_founder_edges`](gui.bui_defer.c.md#float_founder_edges), [`approximation`](gui.bui_docflow.c.md#approximation), [`svg_pct_height`](gui.bui_flow.c.md#svg_pct_height), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration), [`replaced_edges`](gui.bui_replaced.c.md#replaced_edges) and 2 more

---

<a id="box_pad_px"></a>

### `box_pad_px`

`function` | [gui/bui_shared.h:254](../../gui/bui_shared.h#L254)

```c
double box_pad_px(int px_val, int pct_pm, double cb_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `px_val` | `int` |  |  |
| `pct_pm` | `int` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`atom_edges`](gui.bui_boxes.c.md#atom_edges), [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`control_atom_width`](gui.bui_control.c.md#control_atom_width), [`float_founder_edges`](gui.bui_defer.c.md#float_founder_edges), [`approximation`](gui.bui_docflow.c.md#approximation), [`box_declared_content_w`](gui.bui_items.c.md#box_declared_content_w), [`empty_atom_outer_w`](gui.bui_items.c.md#empty_atom_outer_w), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration) and 2 more

---

<a id="rc_box_copy_decoration"></a>

### `rc_box_copy_decoration`

`function` | [gui/bui_shared.h:255](../../gui/bui_shared.h#L255)

```c
void rc_box_copy_decoration(rc_box *bx, const pv_box_def *def);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bx` | `rc_box *` |  |  |
| `def` | `pv_box_def *` |  |  |

*Called by:* [`children`](gui.bui_boxes.c.md#children), [`layout_container`](gui.bui_container.c.md#layout_container), [`area`](gui.bui_text.c.md#area)

---

<a id="nested_wrap_outer"></a>

### `nested_wrap_outer`

`function` | [gui/bui_shared.h:256](../../gui/bui_shared.h#L256)

```c
double nested_wrap_outer(const rd_doc *doc, int child_cid, int item_box, int outer_box, double inner);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `child_cid` | `int` |  |  |
| `item_box` | `int` |  |  |
| `outer_box` | `int` |  |  |
| `inner` | `double` |  |  |

**Returns:** `double`

*Called by:* [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width)

---

<a id="container_box_of"></a>

### `container_box_of`

`function` | [gui/bui_shared.h:261](../../gui/bui_shared.h#L261)

```c
int container_box_of(const rd_doc *doc, size_t start, size_t end, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="empty_atom_outer_w"></a>

### `empty_atom_outer_w`

`function` | [gui/bui_shared.h:262](../../gui/bui_shared.h#L262)

```c
double empty_atom_outer_w(const rd_doc *doc, const rd_block *bk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |

**Returns:** `double`

*Called by:* [`yet`](gui.bui_oof.c.md#yet)

---

<a id="measure_cell_w"></a>

### `measure_cell_w`

`function` | [gui/bui_shared.h:263](../../gui/bui_shared.h#L263)

```c
double measure_cell_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int cell);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `measure_w` | `double` |  |  |
| `cell` | `int` |  |  |

**Returns:** `double`

*Called by:* [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="measure_item_w_ex"></a>

### `measure_item_w_ex`

`function` | [gui/bui_shared.h:265](../../gui/bui_shared.h#L265)

```c
double measure_item_w_ex(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int inline_root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `measure_w` | `double` |  |  |
| `inline_root` | `int` |  |  |

**Returns:** `double`

---

<a id="measure_item_w_at"></a>

### `measure_item_w_at`

`function` | [gui/bui_shared.h:268](../../gui/bui_shared.h#L268)

```c
double measure_item_w_at(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `measure_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="balanced_wrap_width"></a>

### `balanced_wrap_width`

`function` | [gui/bui_shared.h:271](../../gui/bui_shared.h#L271)

```c
double balanced_wrap_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_block *b, double W);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `W` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="item_inner_inset"></a>

### `item_inner_inset`

`function` | [gui/bui_shared.h:273](../../gui/bui_shared.h#L273)

```c
double item_inner_inset(const rd_doc *doc, size_t b0, size_t b1, int root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

---

<a id="item_inner_inset_max"></a>

### `item_inner_inset_max`

`function` | [gui/bui_shared.h:274](../../gui/bui_shared.h#L274)

```c
double item_inner_inset_max(const rd_doc *doc, size_t b0, size_t b1, int root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

---

<a id="measure_item_content_w"></a>

### `measure_item_content_w`

`function` | [gui/bui_shared.h:275](../../gui/bui_shared.h#L275)

```c
double measure_item_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="run_cap_in_box"></a>

### `run_cap_in_box`

`function` | [gui/bui_shared.h:280](../../gui/bui_shared.h#L280)

```c
double run_cap_in_box(const rc_state *s, const rd_doc *doc, const rd_block *b, double avail_w);
```

run_width_cap for a run flowing in the innermost open box: 0 (no cap) when that box is the run's own element, which already took the percentage.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="run_width_cap"></a>

### `run_width_cap`

`function` | [gui/bui_shared.h:281](../../gui/bui_shared.h#L281)

```c
double run_width_cap(const rd_block *b, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="def_width_cap"></a>

### `def_width_cap`

`function` | [gui/bui_shared.h:282](../../gui/bui_shared.h#L282)

```c
double def_width_cap(const pv_box_def *d, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`children`](gui.bui_boxes.c.md#children)

---

<a id="def_declared_width"></a>

### `def_declared_width`

`function` | [gui/bui_shared.h:283](../../gui/bui_shared.h#L283)

```c
double def_declared_width(const pv_box_def *d, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`atom_outer_width`](gui.bui_boxes.c.md#atom_outer_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="cont_gap_px"></a>

### `cont_gap_px`

`function` | [gui/bui_shared.h:284](../../gui/bui_shared.h#L284)

```c
double cont_gap_px(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def *cd, size_t first_run);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `first_run` | `size_t` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="item_least_w"></a>

### `item_least_w`

`function` | [gui/bui_shared.h:286](../../gui/bui_shared.h#L286)

```c
double item_least_w(const item_sides *sd);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sd` | `item_sides *` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="item_declared_basis"></a>

### `item_declared_basis`

`function` | [gui/bui_shared.h:287](../../gui/bui_shared.h#L287)

```c
double item_declared_basis(const rd_doc *doc, const item_sides *sd, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main)

---

<a id="nested_cont_basis"></a>

### `nested_cont_basis`

`function` | [gui/bui_shared.h:289](../../gui/bui_shared.h#L289)

```c
double nested_cont_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, double content_w, int depth, int cyclic);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |
| `cyclic` | `int` |  |  |

**Returns:** `double`

*Called by:* [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width), [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="flex_item_basis"></a>

### `flex_item_basis`

`function` | [gui/bui_shared.h:293](../../gui/bui_shared.h#L293)

```c
double flex_item_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, const item_sides *sd, double content_w, int row_axis);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `row_axis` | `int` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="flex_item_min_main"></a>

### `flex_item_min_main`

`function` | [gui/bui_shared.h:297](../../gui/bui_shared.h#L297)

```c
double flex_item_min_main(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, const item_sides *sd, double content_w, int cid, int cont_box);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `cid` | `int` |  |  |
| `cont_box` | `int` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="box_declared_content_w"></a>

### `box_declared_content_w`

`function` | [gui/bui_shared.h:301](../../gui/bui_shared.h#L301)

```c
double box_declared_content_w(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `double`

---

<a id="item_segment_end"></a>

### `item_segment_end`

`function` | [gui/bui_shared.h:302](../../gui/bui_shared.h#L302)

```c
size_t item_segment_end(const rd_doc *doc, size_t k, size_t end, int cid, int *seg_cont);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `seg_cont` | `int *` |  |  |

**Returns:** `size_t`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="cont_next_item"></a>

### `cont_next_item`

`function` | [gui/bui_shared.h:303](../../gui/bui_shared.h#L303)

```c
int cont_next_item(const rd_doc *doc, int cid, size_t end, size_t *k, size_t *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |
| `end` | `size_t` |  |  |
| `k` | `size_t *` |  |  |
| `e` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="empty_atom_continues_line"></a>

### `empty_atom_continues_line`

`function` | [gui/bui_shared.h:304](../../gui/bui_shared.h#L304)

```c
int empty_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `box_id` | `int` |  |  |

**Returns:** `int`

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="close_top_box"></a>

### `close_top_box`

`function` | [gui/bui_shared.h:305](../../gui/bui_shared.h#L305)

```c
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="grow_record"></a>

### `grow_record`

`function` | [gui/bui_shared.h:306](../../gui/bui_shared.h#L306)

```c
void grow_record(rc_layout *L, const rc_grow_cont *c, const rc_grow_item *items);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `c` | `rc_grow_cont *` |  |  |
| `items` | `rc_grow_item *` |  |  |

---

<a id="grow_container"></a>

### `grow_container`

`function` | [gui/bui_shared.h:309](../../gui/bui_shared.h#L309)

```c
int grow_container(rc_layout *L, int cont_id, double extra, unsigned depth);
```

Spends `extra` px of new cross space inside the recorded flex container [`cont_id`](gui.bui_layout.h.md#cont_id) (its own box already grew).

0 = no such container.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `cont_id` | `int` |  |  |
| `extra` | `double` |  |  |
| `depth` | `unsigned` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="icon_atom_box"></a>

### `icon_atom_box`

`function` | [gui/bui_shared.h:310](../../gui/bui_shared.h#L310)

```c
int icon_atom_box(const rd_doc *doc, size_t run_i, size_t mate);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `mate` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`reconcile_nested_run`](gui.bui_boxes.c.md#reconcile_nested_run), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="text_atom_continues_line"></a>

### `text_atom_continues_line`

`function` | [gui/bui_shared.h:311](../../gui/bui_shared.h#L311)

```c
int text_atom_continues_line(const rd_doc *doc, size_t run_i, int box_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `box_id` | `int` |  |  |

**Returns:** `int`

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="item_at_level"></a>

### `item_at_level`

`function` | [gui/bui_shared.h:312](../../gui/bui_shared.h#L312)

```c
int item_at_level(const rd_doc *doc, const rd_block *bk, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`cont_next_item`](gui.bui_container.c.md#cont_next_item), [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="child_cont_at_level"></a>

### `child_cont_at_level`

`function` | [gui/bui_shared.h:313](../../gui/bui_shared.h#L313)

```c
int child_cont_at_level(const rd_doc *doc, const rd_block *bk, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve)

---

<a id="cont_in_view"></a>

### `cont_in_view`

`function` | [gui/bui_shared.h:314](../../gui/bui_shared.h#L314)

```c
int cont_in_view(const rd_doc *doc, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="root_cont_of"></a>

### `root_cont_of`

`function` | [gui/bui_shared.h:315](../../gui/bui_shared.h#L315)

```c
int root_cont_of(const rd_doc *doc, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="collapse_into_parent"></a>

### `collapse_into_parent`

`function` | [gui/bui_shared.h:316](../../gui/bui_shared.h#L316)

```c
int collapse_into_parent(rc_layout *L, rc_state *s, double mt);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `mt` | `double` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="box_under"></a>

### `box_under`

`function` | [gui/bui_shared.h:317](../../gui/bui_shared.h#L317)

```c
int box_under(const rd_doc *doc, int child, int anc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `child` | `int` |  |  |
| `anc` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="box_inside_item"></a>

### `box_inside_item`

`function` | [gui/bui_shared.h:319](../../gui/bui_shared.h#L319)

```c
int box_inside_item(const rd_doc *doc, int bid, int cbox);
```

Box `bid` lies strictly below the box `cbox` a container lays its items out in.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bid` | `int` |  |  |
| `cbox` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="root_cont_in"></a>

### `root_cont_in`

`function` | [gui/bui_shared.h:320](../../gui/bui_shared.h#L320)

```c
int root_cont_in(const rd_doc *doc, int cid, int float_box);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cid` | `int` |  |  |
| `float_box` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="item_order_at"></a>

### `item_order_at`

`function` | [gui/bui_shared.h:321](../../gui/bui_shared.h#L321)

```c
int item_order_at(const rd_doc *doc, size_t b0, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="block_leaves_flow"></a>

### `block_leaves_flow`

`function` | [gui/bui_shared.h:322](../../gui/bui_shared.h#L322)

```c
int block_leaves_flow(const rd_doc *doc, const rd_block *bk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`float_founder_box`](gui.bui_bfc.c.md#float_founder_box), [`float_gap_end`](gui.bui_bfc.c.md#float_gap_end), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`cont_next_item`](gui.bui_container.c.md#cont_next_item), [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`defer_split`](gui.bui_defer.c.md#defer_split), [`inlines`](gui.bui_flow.c.md#inlines), [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis), [`text_atom_continues_line`](gui.bui_items.c.md#text_atom_continues_line), [`them`](gui.bui_items.c.md#them), [`layout_doc`](gui.bui_oof.c.md#layout_doc) and 2 more

---

<a id="item_segments_basis"></a>

### `item_segments_basis`

`function` | [gui/bui_shared.h:323](../../gui/bui_shared.h#L323)

```c
double item_segments_basis(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int item_box, int outer_box, double content_w, int depth, int cyclic)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `item_box` | `int` |  |  |
| `outer_box` | `int` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |
| `cyclic` | `int` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis)

---

<a id="table_solve"></a>

### `table_solve`

`function` | [gui/bui_shared.h:327](../../gui/bui_shared.h#L327)

```c
double table_solve(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int item_cbox, double avail, double table_w, double *out, double *min_out, double *max_out, int depth)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `item_cbox` | `int` |  |  |
| `avail` | `double` |  |  |
| `table_w` | `double` |  |  |
| `out` | `double *` |  |  |
| `min_out` | `double *` |  |  |
| `max_out` | `double *` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Called by:* [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis)

---

<a id="layout_container"></a>

### `layout_container`

`function` | [gui/bui_shared.h:331](../../gui/bui_shared.h#L331)

```c
void layout_container(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double origin_x, double content_w, const rd_doc *doc, size_t start, size_t end, int cid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `origin_x` | `double` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `cid` | `int` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="box_line_visible"></a>

### `box_line_visible`

`function` | [gui/bui_shared.h:335](../../gui/bui_shared.h#L335)

```c
int box_line_visible(int style);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `style` | `int` |  |  |

**Returns:** `int`

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration)

---

<a id="close_all_boxes"></a>

### `close_all_boxes`

`function` | [gui/bui_shared.h:336](../../gui/bui_shared.h#L336)

```c
void close_all_boxes(rc_layout *L, rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="rc_box_context"></a>

### `rc_box_context`

`function` | [gui/bui_shared.h:337](../../gui/bui_shared.h#L337)

```c
void rc_box_context(const rc_state *s, double content_w, double *ctx_left, double *ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `content_w` | `double` |  |  |
| `ctx_left` | `double *` |  |  |
| `ctx_w` | `double *` |  |  |

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`emit_replaced_row`](gui.bui_flow.c.md#emit_replaced_row), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`oof_static_xy`](gui.bui_oof.c.md#oof_static_xy)

---

<a id="box_path_has"></a>

### `box_path_has`

`function` | [gui/bui_shared.h:339](../../gui/bui_shared.h#L339)

```c
int box_path_has(const rd_doc *doc, int block_id, int want);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `want` | `int` |  |  |

**Returns:** `int`

*Called by:* [`float_founder_box`](gui.bui_bfc.c.md#float_founder_box), [`float_gap_end`](gui.bui_bfc.c.md#float_gap_end), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`icon_atom_box`](gui.bui_items.c.md#icon_atom_box), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`leave_inline_box`](gui.bui_text.c.md#leave_inline_box)

---

<a id="deepest_open_on_path"></a>

### `deepest_open_on_path`

`function` | [gui/bui_shared.h:340](../../gui/bui_shared.h#L340)

```c
int deepest_open_on_path(const rc_state *outer, const rd_doc *doc, int block_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `outer` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |

**Returns:** `int`

*Called by:* [`columns`](gui.bui_boxes.c.md#columns), [`nested_stop`](gui.bui_boxes.c.md#nested_stop), [`reconcile_boxes`](gui.bui_boxes.c.md#reconcile_boxes), [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="float_in_pulled_column"></a>

### `float_in_pulled_column`

`function` | [gui/bui_shared.h:341](../../gui/bui_shared.h#L341)

```c
int float_in_pulled_column(const rd_block *bk, int founder_key);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bk` | `rd_block *` |  |  |
| `founder_key` | `int` |  |  |

**Returns:** `int`

*Called by:* [`float_item_stop`](gui.bui_boxes.c.md#float_item_stop), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_item_stop"></a>

### `float_item_stop`

`function` | [gui/bui_shared.h:342](../../gui/bui_shared.h#L342)

```c
int float_item_stop(const rd_doc *doc, const rd_block *bk, int founder_key, int base_stop);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |
| `founder_key` | `int` |  |  |
| `base_stop` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_founder_box"></a>

### `float_founder_box`

`function` | [gui/bui_shared.h:344](../../gui/bui_shared.h#L344)

```c
int float_founder_box(const rd_doc *doc, size_t start, size_t end, int key);
```

The box of float `key` when [start, end) is its subtree, else -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `key` | `int` |  |  |

**Returns:** `int`

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="defer_key_block"></a>

### `defer_key_block`

`function` | [gui/bui_shared.h:346](../../gui/bui_shared.h#L346)

```c
int defer_key_block(const rd_block *bk);
```

Deferred float columns (bui_defer.c), shared with the band layout of bui_oof.c.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="defer_split"></a>

### `defer_split`

`function` | [gui/bui_shared.h:347](../../gui/bui_shared.h#L347)

```c
int defer_split(rc_defer *d, const rd_doc *doc, size_t start, size_t end, const int *outer, int nouter);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rc_defer *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `outer` | `int *` |  |  |
| `nouter` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="float_group_pref_w"></a>

### `float_group_pref_w`

`function` | [gui/bui_shared.h:348](../../gui/bui_shared.h#L348)

```c
double float_group_pref_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t g0, size_t g1, double ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `g0` | `size_t` |  |  |
| `g1` | `size_t` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_founder_edges"></a>

### `float_founder_edges`

`function` | [gui/bui_shared.h:349](../../gui/bui_shared.h#L349)

```c
double float_founder_edges(const rd_doc *doc, int float_box, double ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `float_box` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="run_width_in_float"></a>

### `run_width_in_float`

`function` | [gui/bui_shared.h:350](../../gui/bui_shared.h#L350)

```c
int run_width_in_float(const rd_doc *doc, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="defer_flush"></a>

### `defer_flush`

`function` | [gui/bui_shared.h:351](../../gui/bui_shared.h#L351)

```c
void defer_flush(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, rc_defer *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `d` | `rc_defer *` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="blank_gap_run"></a>

### `blank_gap_run`

`function` | [gui/bui_shared.h:354](../../gui/bui_shared.h#L354)

```c
int blank_gap_run(const rd_block *b);
```

A run of collapsible white space outside any float: between two floats, or where a line would start, it makes no box (CSS 2.1 9.2.2.1, 16.6.1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_gap_end"></a>

### `float_gap_end`

`function` | [gui/bui_shared.h:356](../../gui/bui_shared.h#L356)

```c
size_t float_gap_end(const rd_doc *doc, size_t k);
```

One past the gap runs that start at k when another float of the same block follows them, else k.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="layout_bfc"></a>

### `layout_bfc`

`function` | [gui/bui_shared.h:361](../../gui/bui_shared.h#L361)

```c
double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end, int key, int fbx, double col_w, double top, int valign);
```

Lays runs [start, end), the subtree of box fbx (a float of group `key`, or an inline-block whose runs all have it), out as a block formatting context col_w wide at column-local `top` and merges it into L. valign: the css_valign of an inline-block, -1 for a float.

Its height, margins included, or -1 (nothing emitted) on allocation failure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `key` | `int` |  |  |
| `fbx` | `int` |  |  |
| `col_w` | `double` |  |  |
| `top` | `double` |  |  |
| `valign` | `int` |  |  |

**Returns:** `double`

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="one"></a>

### `one`

`function` | [gui/bui_shared.h:365](../../gui/bui_shared.h#L365)

```c
* not one (the one-line atoms of reconcile_boxes_below are cheaper and stay there). */ size_t flow_line_atom(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `there` | `the one-line atoms of reconcile_boxes_below are cheaper and stay` |  |  |

**Returns:** `* not`

---

<a id="place_line_atom"></a>

### `place_line_atom`

`function` | [gui/bui_shared.h:369](../../gui/bui_shared.h#L369)

```c
void place_line_atom(rc_layout *L, const rc_ibox *ib, double x, double baseline_y, int host_row);
```

Moves such an atom from 0,0 to its place on the line that closes as row host_row (1-based).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `ib` | `rc_ibox *` |  |  |
| `x` | `double` |  |  |
| `baseline_y` | `double` |  |  |
| `host_row` | `int` |  |  |

*Called by:* [`area`](gui.bui_text.c.md#area)

---

<a id="atom_edges"></a>

### `atom_edges`

`function` | [gui/bui_shared.h:371](../../gui/bui_shared.h#L371)

```c
double atom_edges(const pv_box_def *d, double cb_w);
```

Horizontal padding + border of a box in a line cb_w wide, and its whole border-box width.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom)

---

<a id="atom_outer_width"></a>

### `atom_outer_width`

`function` | [gui/bui_shared.h:372](../../gui/bui_shared.h#L372)

```c
double atom_outer_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t run_i, int box_id, double cb_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `run_i` | `size_t` |  |  |
| `box_id` | `int` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom)

---

<a id="holds"></a>

### `holds`

`function` | [gui/bui_shared.h:375](../../gui/bui_shared.h#L375)

```c
* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* beside what the line already`

---

<a id="nested_stop"></a>

### `nested_stop`

`function` | [gui/bui_shared.h:378](../../gui/bui_shared.h#L378)

```c
int nested_stop(const rc_state *outer, const rd_doc *doc, int block_id, int stop_at);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `outer` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `stop_at` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="box_shrink_width"></a>

### `box_shrink_width`

`function` | [gui/bui_shared.h:379](../../gui/bui_shared.h#L379)

```c
double box_shrink_width(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t start, int box_id);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `box_id` | `int` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom)

---

<a id="reconcile_boxes_below"></a>

### `reconcile_boxes_below`

`function` | [gui/bui_shared.h:382](../../gui/bui_shared.h#L382)

```c
void reconcile_boxes_below(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, int block_id, size_t run_i, int stop_at);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |
| `block_id` | `int` |  |  |
| `run_i` | `size_t` |  |  |
| `stop_at` | `int` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="reconcile_nested_run"></a>

### `reconcile_nested_run`

`function` | [gui/bui_shared.h:386](../../gui/bui_shared.h#L386)

```c
void reconcile_nested_run(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, size_t k, size_t end, int stop_at);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |
| `k` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `stop_at` | `int` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="reconcile_boxes"></a>

### `reconcile_boxes`

`function` | [gui/bui_shared.h:389](../../gui/bui_shared.h#L389)

```c
void reconcile_boxes(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, double content_w, int block_id, size_t run_i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `content_w` | `double` |  |  |
| `block_id` | `int` |  |  |
| `run_i` | `size_t` |  |  |

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="oof_static_note"></a>

### `oof_static_note`

`function` | [gui/bui_shared.h:394](../../gui/bui_shared.h#L394)

```c
void oof_static_note(rc_layout *L, size_t bid, double x, double y);
```

Records the static position of out-of-flow box `bid` (the first one wins).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `size_t` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="flex_container_of"></a>

### `flex_container_of`

`function` `const` | [gui/bui_shared.h:397](../../gui/bui_shared.h#L397)

```c
const pv_cont_def *flex_container_of(const rd_doc *doc, int box);
```

The flex container whose own box is [`box`](src.fmp4.c.md#box), or NULL.

An absolute child of one takes its static position as the container's sole item (Flexbox 4.1), placed by docflow once the box is known.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |

**Returns:** `pv_cont_def *`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="oof_static_shift"></a>

### `oof_static_shift`

`function` | [gui/bui_shared.h:399](../../gui/bui_shared.h#L399)

```c
void oof_static_shift(rc_layout *L, size_t from, double dx, double dy);
```

Moves every static position recorded since the log held [`from`](include.smooth_scroll.h.md#from) entries.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `from` | `size_t` |  |  |
| `dx` | `double` |  |  |
| `dy` | `double` |  |  |

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush)

---

<a id="oof_static_xy"></a>

### `oof_static_xy`

`function` | [gui/bui_shared.h:400](../../gui/bui_shared.h#L400)

```c
void oof_static_xy(const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x, double *y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `root` | `pv_box_def *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="band_common_box"></a>

### `band_common_box`

`function` | [gui/bui_shared.h:402](../../gui/bui_shared.h#L402)

```c
int band_common_box(const rd_doc *doc, size_t start, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis)

---

<a id="band_shared_box"></a>

### `band_shared_box`

`function` | [gui/bui_shared.h:403](../../gui/bui_shared.h#L403)

```c
int band_shared_box(const rd_doc *doc, const rc_state *s, size_t start, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `s` | `rc_state *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="runs_share_float"></a>

### `runs_share_float`

`function` | [gui/bui_shared.h:405](../../gui/bui_shared.h#L405)

```c
int runs_share_float(const rd_doc *doc, size_t i, size_t j, int fid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `j` | `size_t` |  |  |
| `fid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`yet`](gui.bui_oof.c.md#yet)

---

<a id="layout_float_band"></a>

### `layout_float_band`

`function` | [gui/bui_shared.h:406](../../gui/bui_shared.h#L406)

```c
void layout_float_band(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t start, size_t end, int band_box, int founder_key, int fml, int fmlpct, int fmr, int fmrpct)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `content_w` | `double` |  |  |
| `doc` | `rd_doc *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |
| `band_box` | `int` |  |  |
| `founder_key` | `int` |  |  |
| `fml` | `int` |  |  |
| `fmlpct` | `int` |  |  |
| `fmr` | `int` |  |  |
| `fmrpct` | `int` |  |  |

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush)

---

<a id="layout_doc"></a>

### `layout_doc`

`function` | [gui/bui_shared.h:411](../../gui/bui_shared.h#L411)

```c
void layout_doc(cairo_t *cr, const browser_window *w, double content_w, rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`layout_bfc`](gui.bui_bfc.c.md#layout_bfc), [`approximation`](gui.bui_docflow.c.md#approximation), [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`hit_layout`](gui.bui_hit.c.md#hit_layout)

---

<a id="position_doc"></a>

### `position_doc`

`function` | [gui/bui_shared.h:413](../../gui/bui_shared.h#L413)

```c
void position_doc(cairo_t *cr, const browser_window *w, double content_w, double vp_h, rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `vp_h` | `double` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`hit_layout`](gui.bui_hit.c.md#hit_layout)

---

<a id="defer_root_of"></a>

### `defer_root_of`

`function` | [gui/bui_shared.h:415](../../gui/bui_shared.h#L415)

```c
int defer_root_of(const rc_layout *L, int bid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`paint_positioned_layer`](gui.bui_frame.c.md#paint_positioned_layer)

---

<a id="defer_wants"></a>

### `defer_wants`

`function` | [gui/bui_shared.h:416](../../gui/bui_shared.h#L416)

```c
int defer_wants(const rc_layout *L, int bid, int only_root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `only_root` | `int` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="input_box_width"></a>

### `input_box_width`

`function` | [gui/bui_shared.h:417](../../gui/bui_shared.h#L417)

```c
double input_box_width(double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="input_field_width"></a>

### `input_field_width`

`function` | [gui/bui_shared.h:418](../../gui/bui_shared.h#L418)

```c
double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="field_chars_width"></a>

### `field_chars_width`

`function` | [gui/bui_shared.h:419](../../gui/bui_shared.h#L419)

```c
double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `double`

---

<a id="field_text_height"></a>

### `field_text_height`

`function` | [gui/bui_shared.h:420](../../gui/bui_shared.h#L420)

```c
double field_text_height(const rd_block *b, double line_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `line_h` | `double` |  |  |

**Returns:** `double`

---

<a id="select_box_width"></a>

### `select_box_width`

`function` | [gui/bui_shared.h:421](../../gui/bui_shared.h#L421)

```c
double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="control_content_width"></a>

### `control_content_width`

`function` | [gui/bui_shared.h:422](../../gui/bui_shared.h#L422)

```c
double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`row`](gui.bui_items.c.md#row)

---

<a id="control_atom_box"></a>

### `control_atom_box`

`function` | [gui/bui_shared.h:423](../../gui/bui_shared.h#L423)

```c
int control_atom_box(const rd_doc *doc, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="control_atom_width"></a>

### `control_atom_width`

`function` | [gui/bui_shared.h:424](../../gui/bui_shared.h#L424)

```c
double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="control_pad"></a>

### `control_pad`

`function` | [gui/bui_shared.h:425](../../gui/bui_shared.h#L425)

```c
void control_pad(const browser_window *w, const rd_block *b, double *px, double *py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`box`](gui.bui_stack.c.md#box)

---

<a id="control_font"></a>

### `control_font`

`function` | [gui/bui_shared.h:426](../../gui/bui_shared.h#L426)

```c
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`box`](gui.bui_stack.c.md#box)

---

<a id="button_box_width"></a>

### `button_box_width`

`function` | [gui/bui_shared.h:427](../../gui/bui_shared.h#L427)

```c
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="draw_input_row"></a>

### `draw_input_row`

`function` | [gui/bui_shared.h:429](../../gui/bui_shared.h#L429)

```c
void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b, double left, double content_w, double ry, double ascent, double height);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `content_w` | `double` |  |  |
| `ry` | `double` |  |  |
| `ascent` | `double` |  |  |
| `height` | `double` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`box`](gui.bui_stack.c.md#box)

---

<a id="blit_image_box"></a>

### `blit_image_box`

`function` | [gui/bui_shared.h:432](../../gui/bui_shared.h#L432)

```c
void blit_image_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double dw, double dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

---

<a id="image_row_rect"></a>

### `image_row_rect`

`function` | [gui/bui_shared.h:434](../../gui/bui_shared.h#L434)

```c
int image_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, int flexed, double *x, double *y, double *dw, double *dh, int *pending);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `flexed` | `int` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |
| `pending` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="paint_image_row"></a>

### `paint_image_row`

`function` | [gui/bui_shared.h:436](../../gui/bui_shared.h#L436)

```c
void paint_image_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w, double row_h, int flexed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `row_h` | `double` |  |  |
| `flexed` | `int` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`box`](gui.bui_stack.c.md#box)

---

<a id="video_stop"></a>

### `video_stop`

`function` | [gui/bui_shared.h:438](../../gui/bui_shared.h#L438)

```c
void video_stop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="video_read_frame"></a>

### `video_read_frame`

`function` | [gui/bui_shared.h:439](../../gui/bui_shared.h#L439)

```c
int video_read_frame(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="video_play"></a>

### `video_play`

`function` | [gui/bui_shared.h:440](../../gui/bui_shared.h#L440)

```c
int video_play(browser_window *w, const char *m3u8_url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `m3u8_url` | `char *` |  |  |

**Returns:** `int`

---

<a id="video_seek_to"></a>

### `video_seek_to`

`function` | [gui/bui_shared.h:441](../../gui/bui_shared.h#L441)

```c
void video_seek_to(browser_window *w, double t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `double` |  |  |

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="video_position_s"></a>

### `video_position_s`

`function` | [gui/bui_shared.h:442](../../gui/bui_shared.h#L442)

```c
double video_position_s(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="video_toggle_pause"></a>

### `video_toggle_pause`

`function` | [gui/bui_shared.h:443](../../gui/bui_shared.h#L443)

```c
void video_toggle_pause(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="mse_for_tab"></a>

### `mse_for_tab`

`function` | [gui/bui_shared.h:444](../../gui/bui_shared.h#L444)

```c
msp_hub *mse_for_tab(tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `msp_hub *`

---

<a id="mse_for_frame"></a>

### `mse_for_frame`

`function` | [gui/bui_shared.h:445](../../gui/bui_shared.h#L445)

```c
void *mse_for_frame(tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `t` | `tab *` |  |  |

**Returns:** `void *`

---

<a id="mse_close_frame"></a>

### `mse_close_frame`

`function` | [gui/bui_shared.h:446](../../gui/bui_shared.h#L446)

```c
void mse_close_frame(void *engine);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `engine` | `void *` |  |  |

---

<a id="video_display_size"></a>

### `video_display_size`

`function` | [gui/bui_shared.h:447](../../gui/bui_shared.h#L447)

```c
void video_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `box_w` | `double` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

*Called by:* [`row`](gui.bui_items.c.md#row), [`box`](gui.bui_stack.c.md#box)

---

<a id="video_row_rect"></a>

### `video_row_rect`

`function` | [gui/bui_shared.h:449](../../gui/bui_shared.h#L449)

```c
void video_row_rect(const browser_window *w, const rd_block *blk, double left, double ry, double content_w, double *x, double *y, double *dw, double *dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `dw` | `double *` |  |  |
| `dh` | `double *` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="paint_mse_frame"></a>

### `paint_mse_frame`

`function` | [gui/bui_shared.h:451](../../gui/bui_shared.h#L451)

```c
int paint_mse_frame(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `wd` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

*Called by:* [`paint_video_row`](gui.bui_media.c.md#paint_video_row)

---

<a id="mse_timeout"></a>

### `mse_timeout`

`function` | [gui/bui_shared.h:453](../../gui/bui_shared.h#L453)

```c
int mse_timeout(browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="mse_step"></a>

### `mse_step`

`function` | [gui/bui_shared.h:454](../../gui/bui_shared.h#L454)

```c
void mse_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="blit_video_frame"></a>

### `blit_video_frame`

`function` | [gui/bui_shared.h:455](../../gui/bui_shared.h#L455)

```c
int blit_video_frame(cairo_t *cr, browser_window *w, double x, double y, double wd, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `wd` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="paint_video_row"></a>

### `paint_video_row`

`function` | [gui/bui_shared.h:457](../../gui/bui_shared.h#L457)

```c
void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk, double left, double ry, double content_w, double row_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `row_h` | `double` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`box`](gui.bui_stack.c.md#box)

---

<a id="row_line_slack"></a>

### `row_line_slack`

`function` | [gui/bui_shared.h:459](../../gui/bui_shared.h#L459)

```c
double row_line_slack(const rc_layout *L, const rc_row *r, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`row_align_offset`](gui.bui_paint.c.md#row_align_offset)

---

<a id="row_align_offset"></a>

### `row_align_offset`

`function` | [gui/bui_shared.h:460](../../gui/bui_shared.h#L460)

```c
double row_align_offset(const rc_layout *L, const rc_row *r, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

---

<a id="align_inline_boxes"></a>

### `align_inline_boxes`

`function` | [gui/bui_shared.h:461](../../gui/bui_shared.h#L461)

```c
void align_inline_boxes(rc_layout *L, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `content_w` | `double` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="row_justify_gap"></a>

### `row_justify_gap`

`function` | [gui/bui_shared.h:462](../../gui/bui_shared.h#L462)

```c
double row_justify_gap(const rc_layout *L, const rc_row *r, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="box_path4"></a>

### `box_path4`

`function` | [gui/bui_shared.h:463](../../gui/bui_shared.h#L463)

```c
void box_path4(cairo_t *cr, double x, double y, double w, double h, const double *rc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `rc` | `double *` |  |  |

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`box_path`](gui.bui_paint.c.md#box_path), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration), [`upstream`](gui.bui_paint.c.md#upstream)

---

<a id="box_path"></a>

### `box_path`

`function` | [gui/bui_shared.h:465](../../gui/bui_shared.h#L465)

```c
void box_path(cairo_t *cr, double x, double y, double w, double h, double r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `r` | `double` |  |  |

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`bui_paint_backdrop_blur`](gui.bui_stack.c.md#bui_paint_backdrop_blur)

---

<a id="box_ink_reach"></a>

### `box_ink_reach`

`function` | [gui/bui_shared.h:466](../../gui/bui_shared.h#L466)

```c
double box_ink_reach(const rc_box *bx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bx` | `rc_box *` |  |  |

**Returns:** `double`

*Called by:* [`paint_nested_children`](gui.bui_stack.c.md#paint_nested_children)

---

<a id="bui_linear_grad"></a>

### `bui_linear_grad`

`function` | [gui/bui_shared.h:468](../../gui/bui_shared.h#L468)

```c
cairo_pattern_t *bui_linear_grad(double x, double y, double w, double h, int angle_deg, const int *cols, const int *pos1000, int nst, double alpha);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `angle_deg` | `int` |  |  |
| `cols` | `int *` |  |  |
| `pos1000` | `int *` |  |  |
| `nst` | `int` |  |  |
| `alpha` | `double` |  |  |

**Returns:** `cairo_pattern_t *`

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`text`](gui.bui_paint.c.md#text)

---

<a id="border_default_color"></a>

### `border_default_color`

`function` | [gui/bui_shared.h:472](../../gui/bui_shared.h#L472)

```c
int border_default_color(const ui_theme *th);
```

The colour of a border or outline the author gave none and no ancestor gave a [`color`](include.css.h.md#color).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `th` | `ui_theme *` |  |  |

**Returns:** `int`

*Called by:* [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration)

---

<a id="paint_box_borders"></a>

### `paint_box_borders`

`function` | [gui/bui_shared.h:473](../../gui/bui_shared.h#L473)

```c
void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h, double rad, const double radius_c[4], const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `bx` | `rc_box *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `w` | `double` |  |  |
| `h` | `double` |  |  |
| `rad` | `double` |  |  |
| `radius_c` | `double [4]` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration)

---

<a id="paint_box_decoration"></a>

### `paint_box_decoration`

`function` | [gui/bui_shared.h:475](../../gui/bui_shared.h#L475)

```c
void paint_box_decoration(cairo_t *cr, const rc_box *bx, double ox, double oy, const ui_bg_image *bgimg, const ui_bg_image *bgimg2, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |
| `bgimg` | `ui_bg_image *` |  |  |
| `bgimg2` | `ui_bg_image *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_box_decoration_grouped`](gui.bui_stack.c.md#paint_box_decoration_grouped), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="fip_clear_hits"></a>

### `fip_clear_hits`

`function` | [gui/bui_shared.h:478](../../gui/bui_shared.h#L478)

```c
void fip_clear_hits(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`layout_cache_free`](gui.bui_frame.c.md#layout_cache_free), [`fip_close_bar`](gui.bui_keys.c.md#fip_close_bar)

---

<a id="fip_sync"></a>

### `fip_sync`

`function` | [gui/bui_shared.h:479](../../gui/bui_shared.h#L479)

```c
void fip_sync(browser_window *w, const rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="fip_reveal"></a>

### `fip_reveal`

`function` | [gui/bui_shared.h:480](../../gui/bui_shared.h#L480)

```c
void fip_reveal(browser_window *w, double content_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `content_h` | `double` |  |  |

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="paint_content_row"></a>

### `paint_content_row`

`function` | [gui/bui_shared.h:481](../../gui/bui_shared.h#L481)

```c
void paint_content_row(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry, double content_w, double band_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `band_w` | `double` |  |  |

*Called by:* [`box`](gui.bui_stack.c.md#box), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="paint_content_row_ex"></a>

### `paint_content_row_ex`

`function` | [gui/bui_shared.h:484](../../gui/bui_shared.h#L484)

```c
void paint_content_row_ex(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_row *r, double left, double ry, double content_w, double band_w, int mode);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `left` | `double` |  |  |
| `ry` | `double` |  |  |
| `content_w` | `double` |  |  |
| `band_w` | `double` |  |  |
| `mode` | `int` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="ov_box_clips"></a>

### `ov_box_clips`

`function` | [gui/bui_shared.h:487](../../gui/bui_shared.h#L487)

```c
int ov_box_clips(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="box_is_transformed"></a>

### `box_is_transformed`

`function` | [gui/bui_shared.h:488](../../gui/bui_shared.h#L488)

```c
int box_is_transformed(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

---

<a id="box_transform_matrix"></a>

### `box_transform_matrix`

`function` | [gui/bui_shared.h:489](../../gui/bui_shared.h#L489)

```c
int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h, cairo_matrix_t *m, int64_t elapsed_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |
| `box_x` | `double` |  |  |
| `box_y` | `double` |  |  |
| `box_w` | `double` |  |  |
| `box_h` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |
| `elapsed_ms` | `int64_t` |  |  |

**Returns:** `int`

*Called by:* [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin)

---

<a id="repl_fx_begin"></a>

### `repl_fx_begin`

`function` | [gui/bui_shared.h:493](../../gui/bui_shared.h#L493)

```c
int repl_fx_begin(cairo_t *cr, browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double cw, double ch, repl_fx *fx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `e` | `repl_edges *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `cw` | `double` |  |  |
| `ch` | `double` |  |  |
| `fx` | `repl_fx *` |  |  |

**Returns:** `int`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="repl_fx_end"></a>

### `repl_fx_end`

`function` | [gui/bui_shared.h:495](../../gui/bui_shared.h#L495)

```c
void repl_fx_end(cairo_t *cr, browser_window *w, const repl_fx *fx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `fx` | `repl_fx *` |  |  |

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="width"></a>

### `width`

`function` | [gui/bui_shared.h:497](../../gui/bui_shared.h#L497)

```c
* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already the used width a flex container gave it. */ double repl_avail(const rd_doc *doc, con
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |
| `honoured` | `box-sizing` |  |  |

**Returns:** `* percentage`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="repl_row_shift"></a>

### `repl_row_shift`

`function` | [gui/bui_shared.h:500](../../gui/bui_shared.h#L500)

```c
double repl_row_shift(const rd_doc *doc, const rd_block *b, double slack);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `slack` | `double` |  |  |

**Returns:** `double`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row)

---

<a id="valign_note_frag"></a>

### `valign_note_frag`

`function` | [gui/bui_shared.h:501](../../gui/bui_shared.h#L501)

```c
void valign_note_frag(rc_state *s, rc_frag *f, const cairo_font_extents_t *fe, double half_gap, double size, const rc_ext *x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `f` | `rc_frag *` |  |  |
| `fe` | `cairo_font_extents_t *` |  |  |
| `half_gap` | `double` |  |  |
| `size` | `double` |  |  |
| `x` | `rc_ext *` |  |  |

*Called by:* [`flow_emit_frag`](gui.bui_text.c.md#flow_emit_frag)

---

<a id="valign_extend_line"></a>

### `valign_extend_line`

`function` | [gui/bui_shared.h:503](../../gui/bui_shared.h#L503)

```c
void valign_extend_line(const rc_state *s, double *h, double *baseline_off);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `h` | `double *` |  |  |
| `baseline_off` | `double *` |  |  |

*Called by:* [`flush_line`](gui.bui_text.c.md#flush_line)

---

<a id="valign_place_line"></a>

### `valign_place_line`

`function` | [gui/bui_shared.h:504](../../gui/bui_shared.h#L504)

```c
void valign_place_line(rc_layout *L, const rc_state *s, double h, double baseline_off);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `h` | `double` |  |  |
| `baseline_off` | `double` |  |  |

*Called by:* [`flush_line`](gui.bui_text.c.md#flush_line)

---

<a id="valign_in_atom"></a>

### `valign_in_atom`

`function` | [gui/bui_shared.h:505](../../gui/bui_shared.h#L505)

```c
int valign_in_atom(const rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `int`

*Called by:* [`flow_text_block`](gui.bui_flow.c.md#flow_text_block)

---

<a id="valign_feed_parent"></a>

### `valign_feed_parent`

`function` | [gui/bui_shared.h:506](../../gui/bui_shared.h#L506)

```c
int valign_feed_parent(rc_state *s, const rc_ibox *ib);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |

**Returns:** `int`

---

<a id="valign_raise_atom"></a>

### `valign_raise_atom`

`function` | [gui/bui_shared.h:507](../../gui/bui_shared.h#L507)

```c
void valign_raise_atom(const rc_state *s, rc_ibox *ib);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |

---

<a id="valign_ibox_offset"></a>

### `valign_ibox_offset`

`function` | [gui/bui_shared.h:508](../../gui/bui_shared.h#L508)

```c
void valign_ibox_offset(const rc_state *s, const rc_ibox *ib, double *x, double *y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |

*Called by:* [`area`](gui.bui_text.c.md#area)

---

<a id="valign_offset_line"></a>

### `valign_offset_line`

`function` | [gui/bui_shared.h:509](../../gui/bui_shared.h#L509)

```c
void valign_offset_line(rc_layout *L, const rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |

*Called by:* [`flush_line`](gui.bui_text.c.md#flush_line)

---

<a id="valign_ibox_raise"></a>

### `valign_ibox_raise`

`function` | [gui/bui_shared.h:510](../../gui/bui_shared.h#L510)

```c
double valign_ibox_raise(const rc_state *s, const rc_ibox *ib);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `ib` | `rc_ibox *` |  |  |

**Returns:** `double`

*Called by:* [`area`](gui.bui_text.c.md#area)

---

<a id="repl_ascent"></a>

### `repl_ascent`

`function` | [gui/bui_shared.h:511](../../gui/bui_shared.h#L511)

```c
double repl_ascent(const rd_block *b, double h, double font_px);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `h` | `double` |  |  |
| `font_px` | `double` |  |  |

**Returns:** `double`

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="paint_svg_box"></a>

### `paint_svg_box`

`function` | [gui/bui_shared.h:512](../../gui/bui_shared.h#L512)

```c
void paint_svg_box(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double ow, double oh, double cb_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `ow` | `double` |  |  |
| `oh` | `double` |  |  |
| `cb_w` | `double` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="ov_collect_chain"></a>

### `ov_collect_chain`

`function` | [gui/bui_shared.h:514](../../gui/bui_shared.h#L514)

```c
int ov_collect_chain(const rd_doc *doc, int block_id, int *out, int cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `out` | `int *` |  |  |
| `cap` | `int` |  |  |

**Returns:** `int`

---

<a id="row_owner_block_id"></a>

### `row_owner_block_id`

`function` | [gui/bui_shared.h:515](../../gui/bui_shared.h#L515)

```c
int row_owner_block_id(const rc_layout *L, const rc_row *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`fragment`](gui.bui_stack.c.md#fragment), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="ov_reconcile"></a>

### `ov_reconcile`

`function` | [gui/bui_shared.h:516](../../gui/bui_shared.h#L516)

```c
void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const rd_doc *doc, int block_id, const rc_layout *L, double origin, double left);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `L` | `rc_layout *` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="box_forms_stacking_context"></a>

### `box_forms_stacking_context`

`function` | [gui/bui_shared.h:519](../../gui/bui_shared.h#L519)

```c
int box_forms_stacking_context(const pv_box_def *def);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin)

---

<a id="bui_paint_backdrop_blur"></a>

### `bui_paint_backdrop_blur`

`function` | [gui/bui_shared.h:520](../../gui/bui_shared.h#L520)

```c
void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `bx` | `double` |  |  |
| `by` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

*Called by:* [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin)

---

<a id="flow_row_transparent"></a>

### `flow_row_transparent`

`function` | [gui/bui_shared.h:523](../../gui/bui_shared.h#L523)

```c
int flow_row_transparent(const browser_window *w, int box, int stop);
```

Opacity of the boxes around a flat-painted box or row (bui_stack.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="flow_group_open"></a>

### `flow_group_open`

`function` | [gui/bui_shared.h:524](../../gui/bui_shared.h#L524)

```c
int flow_group_open(cairo_t *cr, const browser_window *w, int box, int stop, double *alpha);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |
| `alpha` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="flow_group_open_self"></a>

### `flow_group_open_self`

`function` | [gui/bui_shared.h:525](../../gui/bui_shared.h#L525)

```c
int flow_group_open_self(cairo_t *cr, const pv_box_def *def, const browser_window *w, double *alpha);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `w` | `browser_window *` |  |  |
| `alpha` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="flow_group_close"></a>

### `flow_group_close`

`function` | [gui/bui_shared.h:526](../../gui/bui_shared.h#L526)

```c
void flow_group_close(cairo_t *cr, double alpha);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `alpha` | `double` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_shared.h:527](../../gui/bui_shared.h#L527)

```c
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, uint64_t elapsed_ms, const rc_box *mbx, double mox, double moy, const bui_mask_ctx *mc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `elapsed_ms` | `uint64_t` |  |  |
| `mbx` | `rc_box *` |  |  |
| `mox` | `double` |  |  |
| `moy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Called by:* [`repl_fx_end`](gui.bui_replaced.c.md#repl_fx_end)

---

<a id="paint_box_decoration_grouped"></a>

### `paint_box_decoration_grouped`

`function` | [gui/bui_shared.h:530](../../gui/bui_shared.h#L530)

```c
void paint_box_decoration_grouped(cairo_t *cr, browser_window *w, const rc_box *bx, double ox, double oy);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |

---

<a id="paint_box_and_direct_rows"></a>

### `paint_box_and_direct_rows`

`function` | [gui/bui_shared.h:532](../../gui/bui_shared.h#L532)

```c
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left, double origin, double content_w, double page_w, double content_top, double content_h, char *row_done)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bx` | `rc_box *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_w` | `double` |  |  |
| `page_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `row_done` | `char *` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="negz_owner_box"></a>

### `negz_owner_box`

`function` | [gui/bui_shared.h:537](../../gui/bui_shared.h#L537)

```c
int negz_owner_box(const browser_window *w, const rc_layout *L, const bt_positioned *pb);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `pb` | `bt_positioned *` |  |  |

**Returns:** `int`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`paint_owned_negz`](gui.bui_stack.c.md#paint_owned_negz), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="pinned_dy_at"></a>

### `pinned_dy_at`

`function` | [gui/bui_shared.h:538](../../gui/bui_shared.h#L538)

```c
double pinned_dy_at(const browser_window *w, int box_index, double pin);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `box_index` | `int` |  |  |
| `pin` | `double` |  |  |

**Returns:** `double`

---

<a id="positioned_matrix"></a>

### `positioned_matrix`

`function` | [gui/bui_shared.h:540](../../gui/bui_shared.h#L540)

```c
int positioned_matrix(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double origin, cairo_matrix_t *m, int *any);
```

The painter's transform of positioned box pb, layout space -> window; *any = 0 when identity.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |
| `any` | `int *` |  |  |

**Returns:** `int`

---

<a id="positioned_unproject"></a>

### `positioned_unproject`

`function` | [gui/bui_shared.h:544](../../gui/bui_shared.h#L544)

```c
int positioned_unproject(const browser_window *w, const rc_layout *L, const bt_positioned *pb, double left, double origin, double *px, double *py);
```

(*px, *py) mapped into positioned box pb's untransformed layout space, through the transforms the painter applies to it; 0 when it renders nothing.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

**Returns:** `int`

---

<a id="box_within"></a>

### `box_within`

`function` | [gui/bui_shared.h:546](../../gui/bui_shared.h#L546)

```c
int box_within(const rd_doc *doc, int box, int root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |
| `root` | `int` |  |  |

**Returns:** `int`

---

<a id="paint_oof_sub"></a>

### `paint_oof_sub`

`function` | [gui/bui_shared.h:547](../../gui/bui_shared.h#L547)

```c
void paint_oof_sub(cairo_t *cr, browser_window *w, const rc_oof_sub *sub, int anchor, double left, double origin, double page_w, double content_top, double content_h, int only_root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `sub` | `rc_oof_sub *` |  |  |
| `anchor` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `page_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `only_root` | `int` |  |  |

---

<a id="paint_positioned_one"></a>

### `paint_positioned_one`

`function` | [gui/bui_shared.h:550](../../gui/bui_shared.h#L550)

```c
void paint_positioned_one(cairo_t *cr, browser_window *w, const ui_theme *th, const bt_positioned *pb, double left, double origin, double content_top, double content_h, double page_w, int *clip_stack, int *clip_depth, const rc_layout *L)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `pb` | `bt_positioned *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `page_w` | `double` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="paint_owned_negz"></a>

### `paint_owned_negz`

`function` | [gui/bui_shared.h:554](../../gui/bui_shared.h#L554)

```c
void paint_owned_negz(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_top, double content_h, double page_w, int owner);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `page_w` | `double` |  |  |
| `owner` | `int` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="paint_nested_children"></a>

### `paint_nested_children`

`function` | [gui/bui_shared.h:557](../../gui/bui_shared.h#L557)

```c
void paint_nested_children(cairo_t *cr, browser_window *w, const rc_layout *L, int parent_id, double left, double origin, double content_w, double content_top, double content_h, char *box_done, char *row_done)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `parent_id` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_w` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `box_done` | `char *` |  |  |
| `row_done` | `char *` |  |  |

---

<a id="geom_from_layout"></a>

### `geom_from_layout`

`function` | [gui/bui_shared.h:562](../../gui/bui_shared.h#L562)

```c
void geom_from_layout(const browser_window *w, const rc_layout *L, double left, double top0, double content_w, double pin, jg_table *g);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `top0` | `double` |  |  |
| `content_w` | `double` |  |  |
| `pin` | `double` |  |  |
| `g` | `jg_table *` |  |  |

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth)

---

<a id="paint_canvas_background"></a>

### `paint_canvas_background`

`function` | [gui/bui_shared.h:564](../../gui/bui_shared.h#L564)

```c
void paint_canvas_background(cairo_t *cr, rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="paint_positioned_layer"></a>

### `paint_positioned_layer`

`function` | [gui/bui_shared.h:565](../../gui/bui_shared.h#L565)

```c
void paint_positioned_layer(cairo_t *cr, browser_window *w, const ui_theme *th, rc_layout *L, double left, double origin, double content_top, double content_h, double view_w, defer_paint_fn paint_deferred, void *dctx)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |
| `view_w` | `double` |  |  |
| `paint_deferred` | `defer_paint_fn` |  |  |
| `dctx` | `void *` |  |  |

---

<a id="gui_prof_now_ms"></a>

### `gui_prof_now_ms`

`function` | [gui/bui_shared.h:569](../../gui/bui_shared.h#L569)

```c
double gui_prof_now_ms(void);
```

**Returns:** `double`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`update_hover`](gui.browser_ui.c.md#update_hover), [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="gui_prof_log"></a>

### `gui_prof_log`

`function` | [gui/bui_shared.h:570](../../gui/bui_shared.h#L570)

```c
void gui_prof_log(const char *what, double ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `what` | `char *` |  |  |
| `ms` | `double` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`update_hover`](gui.browser_ui.c.md#update_hover), [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="layout_for_frame"></a>

### `layout_for_frame`

`function` | [gui/bui_shared.h:571](../../gui/bui_shared.h#L571)

```c
rc_layout *layout_for_frame(cairo_t *cr, browser_window *w, double content_w, double content_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `content_h` | `double` |  |  |

**Returns:** `rc_layout *`

*Called by:* [`hit_layout`](gui.bui_hit.c.md#hit_layout)

---

<a id="layout_cache_free"></a>

### `layout_cache_free`

`function` | [gui/bui_shared.h:573](../../gui/bui_shared.h#L573)

```c
void layout_cache_free(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="paint_structured"></a>

### `paint_structured`

`function` | [gui/bui_shared.h:574](../../gui/bui_shared.h#L574)

```c
void paint_structured(cairo_t *cr, browser_window *w, double content_top, double content_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_top` | `double` |  |  |
| `content_h` | `double` |  |  |

---

<a id="export_pdf"></a>

### `export_pdf`

`function` | [gui/bui_shared.h:576](../../gui/bui_shared.h#L576)

```c
void export_pdf(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="png_content_box"></a>

### `png_content_box`

`function` | [gui/bui_shared.h:577](../../gui/bui_shared.h#L577)

```c
void png_content_box(const browser_window *w, double page_w, double png_margin, double *left, double *content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page_w` | `double` |  |  |
| `png_margin` | `double` |  |  |
| `left` | `double *` |  |  |
| `content_w` | `double *` |  |  |

*Called by:* [`frame_node_at`](gui.bui_hit.c.md#frame_node_at)

---

<a id="live_frame_view"></a>

### `live_frame_view`

`function` `const` | [gui/bui_shared.h:579](../../gui/bui_shared.h#L579)

```c
const pv_view *live_frame_view(const browser_window *w, const char *href, tab **ft, char abs[URL_MAX_LEN + 1]);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |
| `ft` | `tab **` |  |  |
| `URL_MAX_LEN` | `char abs[ + 1]` |  |  |

**Returns:** `pv_view *`

*Called by:* [`video_at_point`](gui.bui_hit.c.md#video_at_point)

---

<a id="fill_frame_slot"></a>

### `fill_frame_slot`

`function` | [gui/bui_shared.h:581](../../gui/bui_shared.h#L581)

```c
void fill_frame_slot(browser_window *w, const rd_block *b, ui_image *slot, tab_fetch_fn img_fetch, void *fetch_ctx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `slot` | `ui_image *` |  |  |
| `img_fetch` | `tab_fetch_fn` |  |  |
| `fetch_ctx` | `void *` |  |  |

*Called by:* [`load_images`](gui.bui_fetch.c.md#load_images)

---

<a id="refresh_canvas_slots"></a>

### `refresh_canvas_slots`

`function` | [gui/bui_shared.h:583](../../gui/bui_shared.h#L583)

```c
void refresh_canvas_slots(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="images_land"></a>

### `images_land`

`function` | [gui/bui_shared.h:584](../../gui/bui_shared.h#L584)

```c
void images_land(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="refresh_frame_images"></a>

### `refresh_frame_images`

`function` | [gui/bui_shared.h:585](../../gui/bui_shared.h#L585)

```c
void refresh_frame_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`frames_after_input`](gui.bui_hit.c.md#frames_after_input)

---

<a id="frame_view_size"></a>

### `frame_view_size`

`function` | [gui/bui_shared.h:586](../../gui/bui_shared.h#L586)

```c
void frame_view_size(const browser_window *w, const rd_block *b, int *bw, int *bh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `bw` | `int *` |  |  |
| `bh` | `int *` |  |  |

---

<a id="blit_frame_box"></a>

### `blit_frame_box`

`function` | [gui/bui_shared.h:587](../../gui/bui_shared.h#L587)

```c
void blit_frame_box(cairo_t *cr, browser_window *w, const ui_image *im, double dw, double dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `im` | `ui_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box)

---

<a id="repaint_frames_of"></a>

### `repaint_frames_of`

`function` | [gui/bui_shared.h:588](../../gui/bui_shared.h#L588)

```c
void repaint_frames_of(browser_window *w, const void *engine);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `engine` | `void *` |  |  |

*Called by:* [`mse_step`](gui.bui_mse.c.md#mse_step)

---

<a id="export_png"></a>

### `export_png`

`function` | [gui/bui_shared.h:589](../../gui/bui_shared.h#L589)

```c
void export_png(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="hit_layout"></a>

### `hit_layout`

`function` `const` | [gui/bui_shared.h:590](../../gui/bui_shared.h#L590)

```c
const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w, double content_h, rc_layout *own, int *owned);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `content_w` | `double` |  |  |
| `content_h` | `double` |  |  |
| `own` | `rc_layout *` |  |  |
| `owned` | `int *` |  |  |

**Returns:** `rc_layout *`

*Called by:* [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="hit_layout_done"></a>

### `hit_layout_done`

`function` | [gui/bui_shared.h:592](../../gui/bui_shared.h#L592)

```c
void hit_layout_done(rc_layout *own, int owned);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `own` | `rc_layout *` |  |  |
| `owned` | `int` |  |  |

*Called by:* [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="hit_scroll"></a>

### `hit_scroll`

`function` | [gui/bui_shared.h:593](../../gui/bui_shared.h#L593)

```c
double hit_scroll(const browser_window *w, const rc_layout *L, double content_h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `content_h` | `double` |  |  |

**Returns:** `double`

*Called by:* [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="link_at_point"></a>

### `link_at_point`

`function` `const` | [gui/bui_shared.h:594](../../gui/bui_shared.h#L594)

```c
const char *link_at_point(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `char *`

---

<a id="video_at_point"></a>

### `video_at_point`

`function` `const` | [gui/bui_shared.h:595](../../gui/bui_shared.h#L595)

```c
const char *video_at_point(browser_window *w, double px, double py, const char **host_out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `host_out` | `char **` |  |  |

**Returns:** `char *`

---

<a id="cursor_at_point"></a>

### `cursor_at_point`

`function` | [gui/bui_shared.h:597](../../gui/bui_shared.h#L597)

```c
int cursor_at_point(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="submit_proxy_for_box"></a>

### `submit_proxy_for_box`

`function` `const` | [gui/bui_shared.h:599](../../gui/bui_shared.h#L599)

```c
const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `rd_block *`

*Called by:* [`Firefox`](gui.bui_hit.c.md#firefox)

---

<a id="frames_after_input"></a>

### `frames_after_input`

`function` | [gui/bui_shared.h:602](../../gui/bui_shared.h#L602)

```c
void frames_after_input(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="frame_press"></a>

### `frame_press`

`function` | [gui/bui_shared.h:603](../../gui/bui_shared.h#L603)

```c
int frame_press(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="frame_capture_move"></a>

### `frame_capture_move`

`function` | [gui/bui_shared.h:604](../../gui/bui_shared.h#L604)

```c
int frame_capture_move(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="frame_hover"></a>

### `frame_hover`

`function` | [gui/bui_shared.h:605](../../gui/bui_shared.h#L605)

```c
void frame_hover(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

---

<a id="frame_capture_release"></a>

### `frame_capture_release`

`function` | [gui/bui_shared.h:606](../../gui/bui_shared.h#L606)

```c
int frame_capture_release(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="scroll_apply_request"></a>

### `scroll_apply_request`

`function` | [gui/bui_shared.h:607](../../gui/bui_shared.h#L607)

```c
int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h, int allow_anim);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `r` | `srq_req *` |  |  |
| `h` | `dom_node_id *` |  |  |
| `allow_anim` | `int` |  |  |

**Returns:** `int`

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`started`](gui.bui_hit.c.md#started), [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="url_fragment"></a>

### `url_fragment`

`function` `const` | [gui/bui_shared.h:609](../../gui/bui_shared.h#L609)

```c
const char *url_fragment(const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `url` | `char *` |  |  |

**Returns:** `char *`

---

<a id="scroll_to_url_fragment"></a>

### `scroll_to_url_fragment`

`function` | [gui/bui_shared.h:610](../../gui/bui_shared.h#L610)

```c
void scroll_to_url_fragment(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`redraw`](gui.bui_events.c.md#redraw), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="frag_hold_check"></a>

### `frag_hold_check`

`function` | [gui/bui_shared.h:611](../../gui/bui_shared.h#L611)

```c
void frag_hold_check(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="navigate_fragment_ex"></a>

### `navigate_fragment_ex`

`function` | [gui/bui_shared.h:612](../../gui/bui_shared.h#L612)

```c
void navigate_fragment_ex(browser_window *w, const char *fragment, int replace);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `fragment` | `char *` |  |  |
| `replace` | `int` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="navigate_fragment"></a>

### `navigate_fragment`

`function` | [gui/bui_shared.h:613](../../gui/bui_shared.h#L613)

```c
void navigate_fragment(browser_window *w, const char *fragment);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `fragment` | `char *` |  |  |

---

<a id="js_same_doc_fragment"></a>

### `js_same_doc_fragment`

`function` `const` | [gui/bui_shared.h:614](../../gui/bui_shared.h#L614)

```c
const char *js_same_doc_fragment(browser_window *w, const tab_page *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `tab_page *` |  |  |

**Returns:** `char *`

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="open_internal"></a>

### `open_internal`

`function` | [gui/bui_shared.h:615](../../gui/bui_shared.h#L615)

```c
void open_internal(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`menu_activate`](gui.bui_events.c.md#menu_activate), [`reference`](gui.bui_nav.c.md#reference)

---

<a id="open_link_background"></a>

### `open_link_background`

`function` | [gui/bui_shared.h:616](../../gui/bui_shared.h#L616)

```c
void open_link_background(browser_window *w, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |

---

<a id="set_page_url"></a>

### `set_page_url`

`function` | [gui/bui_shared.h:617](../../gui/bui_shared.h#L617)

```c
void set_page_url(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`navigate_fragment_ex`](gui.bui_hit.c.md#navigate_fragment_ex)

---

<a id="gui_ws_emit"></a>

### `gui_ws_emit`

`function` | [gui/bui_shared.h:618](../../gui/bui_shared.h#L618)

```c
void gui_ws_emit(void *ctx, int id, int kind, int code, const char *data, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `id` | `int` |  |  |
| `kind` | `int` |  |  |
| `code` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

---

<a id="frames_drain"></a>

### `frames_drain`

`function` | [gui/bui_shared.h:619](../../gui/bui_shared.h#L619)

```c
void frames_drain(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`frames_after_input`](gui.bui_hit.c.md#frames_after_input)

---

<a id="ws_apply_ops"></a>

### `ws_apply_ops`

`function` | [gui/bui_shared.h:620](../../gui/bui_shared.h#L620)

```c
void ws_apply_ops(browser_window *w, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="apply_history_ops"></a>

### `apply_history_ops`

`function` | [gui/bui_shared.h:621](../../gui/bui_shared.h#L621)

```c
void apply_history_ops(browser_window *w, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="history_step"></a>

### `history_step`

`function` | [gui/bui_shared.h:622](../../gui/bui_shared.h#L622)

```c
void history_step(browser_window *w, int steps);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `steps` | `int` |  |  |

---

<a id="tab_index_of_uid"></a>

### `tab_index_of_uid`

`function` | [gui/bui_shared.h:624](../../gui/bui_shared.h#L624)

```c
int tab_index_of_uid(const browser_window *w, uint32_t uid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

*Called by:* [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="win_enqueue"></a>

### `win_enqueue`

`function` | [gui/bui_shared.h:625](../../gui/bui_shared.h#L625)

```c
void win_enqueue(browser_window *w, int act, uint32_t dest, int kind, int id, const char *data, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `act` | `int` |  |  |
| `dest` | `uint32_t` |  |  |
| `kind` | `int` |  |  |
| `id` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Called by:* [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="win_background_ticks"></a>

### `win_background_ticks`

`function` | [gui/bui_shared.h:627](../../gui/bui_shared.h#L627)

```c
int win_background_ticks(browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="win_drain"></a>

### `win_drain`

`function` | [gui/bui_shared.h:628](../../gui/bui_shared.h#L628)

```c
void win_drain(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_bg_start"></a>

### `ext_bg_start`

`function` | [gui/bui_shared.h:630](../../gui/bui_shared.h#L630)

```c
void ext_bg_start(browser_window *w);
```

WebExtension backgrounds and runtime messaging (gui/bui_ext.c, spec/ext_background.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_bg_stop"></a>

### `ext_bg_stop`

`function` | [gui/bui_shared.h:631](../../gui/bui_shared.h#L631)

```c
void ext_bg_stop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_storage_flush"></a>

### `ext_storage_flush`

`function` | [gui/bui_shared.h:634](../../gui/bui_shared.h#L634)

```c
int ext_storage_flush(browser_window *w, uint64_t now, int force);
```

Saves the extensions' changed storage.local/sync, sealed (spec/ext_background.md 4b): at most once per FC_EXT_STORAGE_SAVE_MS unless force.

Returns ms until the next save is due, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |
| `force` | `int` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_route_page"></a>

### `ext_route_page`

`function` | [gui/bui_shared.h:635](../../gui/bui_shared.h#L635)

```c
void ext_route_page(browser_window *w, uint32_t uid, uint32_t tab_uid, const char *url, const char *tab_url, int frame_id, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `tab_uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `tab_url` | `char *` |  |  |
| `frame_id` | `int` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="ext_from_bg"></a>

### `ext_from_bg`

`function` | [gui/bui_shared.h:637](../../gui/bui_shared.h#L637)

```c
void ext_from_bg(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_action_count"></a>

### `ext_action_count`

`function` | [gui/bui_shared.h:640](../../gui/bui_shared.h#L640)

```c
int ext_action_count(const browser_window *w);
```

Extension action buttons and their popup panel (gui/bui_popup.c, spec/ext_pages.md 7).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_of`](gui.bui_tabs.c.md#chrome_of)

---

<a id="ext_grant_active"></a>

### `ext_grant_active`

`function` | [gui/bui_shared.h:642](../../gui/bui_shared.h#L642)

```c
void ext_grant_active(browser_window *w, size_t ext);
```

The user invoked ext's action on the page in front: activeTab for that tab (bui_ext.c).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

*Called by:* [`ext_panel_open`](gui.bui_popup.c.md#ext_panel_open)

---

<a id="ext_action_name"></a>

### `ext_action_name`

`function` `const` | [gui/bui_shared.h:643](../../gui/bui_shared.h#L643)

```c
const char *ext_action_name(const browser_window *w, int k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `char *`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill)

---

<a id="ext_panel_action"></a>

### `ext_panel_action`

`function` | [gui/bui_shared.h:644](../../gui/bui_shared.h#L644)

```c
int ext_panel_action(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill)

---

<a id="ext_panel_open"></a>

### `ext_panel_open`

`function` | [gui/bui_shared.h:645](../../gui/bui_shared.h#L645)

```c
void ext_panel_open(browser_window *w, int action);
```

slot of the open popup, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `action` | `int` |  |  |

---

<a id="ext_panel_close"></a>

### `ext_panel_close`

`function` | [gui/bui_shared.h:646](../../gui/bui_shared.h#L646)

```c
void ext_panel_close(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`win_drain`](gui.bui_nav.c.md#win_drain), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="ext_panel_owns"></a>

### `ext_panel_owns`

`function` | [gui/bui_shared.h:647](../../gui/bui_shared.h#L647)

```c
int ext_panel_owns(const browser_window *w, uint32_t uid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

**Returns:** `int`

*Called by:* [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="ext_panel_event"></a>

### `ext_panel_event`

`function` | [gui/bui_shared.h:648](../../gui/bui_shared.h#L648)

```c
void ext_panel_event(browser_window *w, int kind, int id, const char *data, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `kind` | `int` |  |  |
| `id` | `int` |  |  |
| `data` | `char *` |  |  |
| `len` | `size_t` |  |  |

*Called by:* [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="ext_panel_timeout"></a>

### `ext_panel_timeout`

`function` | [gui/bui_shared.h:649](../../gui/bui_shared.h#L649)

```c
int ext_panel_timeout(const browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_panel_step"></a>

### `ext_panel_step`

`function` | [gui/bui_shared.h:650](../../gui/bui_shared.h#L650)

```c
void ext_panel_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_panel_press"></a>

### `ext_panel_press`

`function` | [gui/bui_shared.h:651](../../gui/bui_shared.h#L651)

```c
int ext_panel_press(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="ext_panel_paint"></a>

### `ext_panel_paint`

`function` | [gui/bui_shared.h:652](../../gui/bui_shared.h#L652)

```c
void ext_panel_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="ext_view_surface"></a>

### `ext_view_surface`

`function` | [gui/bui_shared.h:654](../../gui/bui_shared.h#L654)

```c
cairo_surface_t *ext_view_surface(const pv_view *view, tab *t, const char *url, tab_fetch_fn fetch, void *ctx, int bw, int max_h, long *out_h);
```

A view painted at bw wide (height = content, at most max_h); images via fetch.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view` | `pv_view *` |  |  |
| `t` | `tab *` |  |  |
| `url` | `char *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |
| `bw` | `int` |  |  |
| `max_h` | `int` |  |  |
| `out_h` | `long *` |  |  |

**Returns:** `cairo_surface_t *`

---

<a id="ext_window_gone"></a>

### `ext_window_gone`

`function` | [gui/bui_shared.h:658](../../gui/bui_shared.h#L658)

```c
void ext_window_gone(browser_window *w, uint32_t uid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

*Called by:* [`close_page_worker`](gui.bui_fetch.c.md#close_page_worker), [`win_drain`](gui.bui_nav.c.md#win_drain), [`ext_panel_close`](gui.bui_popup.c.md#ext_panel_close), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="ext_page_index"></a>

### `ext_page_index`

`function` | [gui/bui_shared.h:660](../../gui/bui_shared.h#L660)

```c
size_t ext_page_index(const browser_window *w, const char *url);
```

The installed extension whose own page url is (spec/ext_pages.md), or (size_t)-1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `size_t`

---

<a id="apply_click_result"></a>

### `apply_click_result`

`function` | [gui/bui_shared.h:661](../../gui/bui_shared.h#L661)

```c
int apply_click_result(browser_window *w, tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

**Returns:** `int`

*Called by:* [`started`](gui.bui_hit.c.md#started)

---

<a id="focus_follow_page"></a>

### `focus_follow_page`

`function` | [gui/bui_shared.h:662](../../gui/bui_shared.h#L662)

```c
void focus_follow_page(browser_window *w, dom_node_id node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |

---

<a id="input_pump"></a>

### `input_pump`

`function` | [gui/bui_shared.h:663](../../gui/bui_shared.h#L663)

```c
void input_pump(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`dispatch_mouse_release`](gui.bui_keys.c.md#dispatch_mouse_release)

---

<a id="input_post"></a>

### `input_post`

`function` | [gui/bui_shared.h:664](../../gui/bui_shared.h#L664)

```c
void input_post(browser_window *w, iq_item *it);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `it` | `iq_item *` |  |  |

*Called by:* [`dispatch_js_event`](gui.bui_keys.c.md#dispatch_js_event)

---

<a id="key_wait_step"></a>

### `key_wait_step`

`function` | [gui/bui_shared.h:665](../../gui/bui_shared.h#L665)

```c
int key_wait_step(browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="on_tab_async"></a>

### `on_tab_async`

`function` | [gui/bui_shared.h:666](../../gui/bui_shared.h#L666)

```c
void on_tab_async(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="settle_page"></a>

### `settle_page`

`function` | [gui/bui_shared.h:667](../../gui/bui_shared.h#L667)

```c
void settle_page(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`started`](gui.bui_hit.c.md#started)

---

<a id="dispatch_click"></a>

### `dispatch_click`

`function` | [gui/bui_shared.h:668](../../gui/bui_shared.h#L668)

```c
void dispatch_click(browser_window *w, double px, double py, int submit_node);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `submit_node` | `int` |  |  |

---

<a id="input_in_layout"></a>

### `input_in_layout`

`function` `const` | [gui/bui_shared.h:669](../../gui/bui_shared.h#L669)

```c
const rd_block *input_in_layout(cairo_t *cr, const browser_window *w, const rc_layout *Lp, double px, double py, double origin, double left, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `Lp` | `rc_layout *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `rd_block *`

*Called by:* [`frame_node_at`](gui.bui_hit.c.md#frame_node_at), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="input_at_point"></a>

### `input_at_point`

`function` `const` | [gui/bui_shared.h:672](../../gui/bui_shared.h#L672)

```c
const rd_block *input_at_point(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `rd_block *`

---

<a id="do_submit_post"></a>

### `do_submit_post`

`function` | [gui/bui_shared.h:673](../../gui/bui_shared.h#L673)

```c
void do_submit_post(browser_window *w, const char *url, const char *body, size_t body_len, const char *content_type, nav_cause why);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `content_type` | `char *` |  |  |
| `why` | `nav_cause` |  |  |

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now), [`GET`](gui.bui_nav.c.md#get)

---

<a id="do_load_as"></a>

### `do_load_as`

`function` | [gui/bui_shared.h:675](../../gui/bui_shared.h#L675)

```c
void do_load_as(browser_window *w, const char *url, nav_cause why);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `why` | `nav_cause` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`submit_form_now`](gui.bui_events.c.md#submit_form_now)

---

<a id="save_current_page"></a>

### `save_current_page`

`function` | [gui/bui_shared.h:676](../../gui/bui_shared.h#L676)

```c
void save_current_page(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="preview_drop"></a>

### `preview_drop`

`function` | [gui/bui_shared.h:677](../../gui/bui_shared.h#L677)

```c
void preview_drop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="preview_step"></a>

### `preview_step`

`function` | [gui/bui_shared.h:678](../../gui/bui_shared.h#L678)

```c
int preview_step(browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="deliver_fetch_result"></a>

### `deliver_fetch_result`

`function` | [gui/bui_shared.h:679](../../gui/bui_shared.h#L679)

```c
void deliver_fetch_result(browser_window *w, fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

---

<a id="drain_fetch_results"></a>

### `drain_fetch_results`

`function` | [gui/bui_shared.h:680](../../gui/bui_shared.h#L680)

```c
void drain_fetch_results(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="click_control"></a>

### `click_control`

`function` | [gui/bui_shared.h:681](../../gui/bui_shared.h#L681)

```c
void click_control(browser_window *w, const rd_block *ctl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ctl` | `rd_block *` |  |  |

---

<a id="toggle_choice"></a>

### `toggle_choice`

`function` | [gui/bui_shared.h:682](../../gui/bui_shared.h#L682)

```c
void toggle_choice(browser_window *w, const rd_block *ctl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ctl` | `rd_block *` |  |  |

---

<a id="submit_form"></a>

### `submit_form`

`function` | [gui/bui_shared.h:683](../../gui/bui_shared.h#L683)

```c
void submit_form(browser_window *w, const rd_block *rep);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |

---

<a id="submit_form_now"></a>

### `submit_form_now`

`function` | [gui/bui_shared.h:684](../../gui/bui_shared.h#L684)

```c
void submit_form_now(browser_window *w, const rd_block *rep);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |

---

<a id="toggle_reader"></a>

### `toggle_reader`

`function` | [gui/bui_shared.h:685](../../gui/bui_shared.h#L685)

```c
void toggle_reader(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="reopen_closed_tab"></a>

### `reopen_closed_tab`

`function` | [gui/bui_shared.h:686](../../gui/bui_shared.h#L686)

```c
void reopen_closed_tab(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="open_site_panel"></a>

### `open_site_panel`

`function` | [gui/bui_shared.h:687](../../gui/bui_shared.h#L687)

```c
void open_site_panel(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="menu_activate"></a>

### `menu_activate`

`function` | [gui/bui_shared.h:688](../../gui/bui_shared.h#L688)

```c
void menu_activate(browser_window *w, int row, am_part part);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `row` | `int` |  |  |
| `part` | `am_part` |  |  |

---

<a id="site_panel_now"></a>

### `site_panel_now`

`function` | [gui/bui_shared.h:689](../../gui/bui_shared.h#L689)

```c
int site_panel_now(const browser_window *w, sp_panel *p, sp_geom *g);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `sp_panel *` |  |  |
| `g` | `sp_geom *` |  |  |

**Returns:** `int`

---

<a id="site_panel_act"></a>

### `site_panel_act`

`function` | [gui/bui_shared.h:690](../../gui/bui_shared.h#L690)

```c
void site_panel_act(browser_window *w, sp_action a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `a` | `sp_action` |  |  |

---

<a id="chrome_view_fill"></a>

### `chrome_view_fill`

`function` | [gui/bui_shared.h:691](../../gui/bui_shared.h#L691)

```c
void chrome_view_fill(browser_window *w, const chl_layout *l, const char **titles, int *loading, bui_chrome_view *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `l` | `chl_layout *` |  |  |
| `titles` | `char **` |  |  |
| `loading` | `int *` |  |  |
| `v` | `bui_chrome_view *` |  |  |

---

<a id="redraw"></a>

### `redraw`

`function` | [gui/bui_shared.h:693](../../gui/bui_shared.h#L693)

```c
void redraw(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`apply_zoom`](gui.browser_ui.c.md#apply_zoom), [`cost`](gui.browser_ui.c.md#cost), [`scroll_animate_to_ms`](gui.browser_ui.c.md#scroll_animate_to_ms), [`stop_loading`](gui.browser_ui.c.md#stop_loading), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`export_pdf`](gui.bui_export.c.md#export_pdf), [`export_png`](gui.bui_export.c.md#export_png), [`images_land`](gui.bui_export.c.md#images_land), [`refresh_frame_images`](gui.bui_export.c.md#refresh_frame_images), [`show_busy`](gui.bui_fetch.c.md#show_busy), [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth) and 22 more

---

<a id="update_hover"></a>

### `update_hover`

`function` | [gui/bui_shared.h:698](../../gui/bui_shared.h#L698)

```c
void update_hover(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="con_count"></a>

### `con_count`

`function` | [gui/bui_shared.h:699](../../gui/bui_shared.h#L699)

```c
size_t con_count(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `size_t`

*Called by:* [`freebug_copy_console`](gui.bui_keys.c.md#freebug_copy_console)

---

<a id="con_at"></a>

### `con_at`

`function` `const` | [gui/bui_shared.h:700](../../gui/bui_shared.h#L700)

```c
const fb_entry *con_at(const browser_window *w, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `fb_entry *`

*Called by:* [`freebug_copy_console`](gui.bui_keys.c.md#freebug_copy_console)

---

<a id="con_overflow"></a>

### `con_overflow`

`function` | [gui/bui_shared.h:701](../../gui/bui_shared.h#L701)

```c
int con_overflow(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`freebug_copy_console`](gui.bui_keys.c.md#freebug_copy_console)

---

<a id="freebug_redraw"></a>

### `freebug_redraw`

`function` | [gui/bui_shared.h:702](../../gui/bui_shared.h#L702)

```c
void freebug_redraw(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`refresh_frame_images`](gui.bui_export.c.md#refresh_frame_images), [`drop_repl_worker`](gui.bui_fetch.c.md#drop_repl_worker), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="freebug_show"></a>

### `freebug_show`

`function` | [gui/bui_shared.h:703](../../gui/bui_shared.h#L703)

```c
void freebug_show(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="freebug_toggle"></a>

### `freebug_toggle`

`function` | [gui/bui_shared.h:704](../../gui/bui_shared.h#L704)

```c
void freebug_toggle(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="freebug_destroy"></a>

### `freebug_destroy`

`function` | [gui/bui_shared.h:705](../../gui/bui_shared.h#L705)

```c
void freebug_destroy(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="freebug_owns_surface"></a>

### `freebug_owns_surface`

`function` | [gui/bui_shared.h:706](../../gui/bui_shared.h#L706)

```c
int freebug_owns_surface(const browser_window *w, const struct wl_surface *sf);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sf` | `struct wl_surface *` |  |  |

**Returns:** `int`

---

<a id="freebug_is_open"></a>

### `freebug_is_open`

`function` | [gui/bui_shared.h:707](../../gui/bui_shared.h#L707)

```c
int freebug_is_open(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="freebug_panes_invalidate"></a>

### `freebug_panes_invalidate`

`function` | [gui/bui_shared.h:708](../../gui/bui_shared.h#L708)

```c
void freebug_panes_invalidate(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`drop_repl_worker`](gui.bui_fetch.c.md#drop_repl_worker), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="freebug_handle_key"></a>

### `freebug_handle_key`

`function` | [gui/bui_shared.h:709](../../gui/bui_shared.h#L709)

```c
void freebug_handle_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

---

<a id="freebug_pointer_button"></a>

### `freebug_pointer_button`

`function` | [gui/bui_shared.h:711](../../gui/bui_shared.h#L711)

```c
void freebug_pointer_button(browser_window *w, uint32_t serial, uint32_t button, uint32_t state);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `serial` | `uint32_t` |  |  |
| `button` | `uint32_t` |  |  |
| `state` | `uint32_t` |  |  |

---

<a id="freebug_pointer_motion"></a>

### `freebug_pointer_motion`

`function` | [gui/bui_shared.h:713](../../gui/bui_shared.h#L713)

```c
void freebug_pointer_motion(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_pointer_axis"></a>

### `freebug_pointer_axis`

`function` | [gui/bui_shared.h:714](../../gui/bui_shared.h#L714)

```c
void freebug_pointer_axis(browser_window *w, wl_fixed_t value);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `value` | `wl_fixed_t` |  |  |

---

<a id="stop_loading"></a>

### `stop_loading`

`function` | [gui/bui_shared.h:715](../../gui/bui_shared.h#L715)

```c
int stop_loading(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="load_current"></a>

### `load_current`

`function` | [gui/bui_shared.h:716](../../gui/bui_shared.h#L716)

```c
void load_current(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`site_panel_act`](gui.bui_events.c.md#site_panel_act), [`history_step`](gui.bui_nav.c.md#history_step)

---

<a id="go_omnibox"></a>

### `go_omnibox`

`function` | [gui/bui_shared.h:717](../../gui/bui_shared.h#L717)

```c
void go_omnibox(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="scroll_line_px"></a>

### `scroll_line_px`

`function` | [gui/bui_shared.h:718](../../gui/bui_shared.h#L718)

```c
double scroll_line_px(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="scroll_max"></a>

### `scroll_max`

`function` | [gui/bui_shared.h:719](../../gui/bui_shared.h#L719)

```c
double scroll_max(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`frag_hold_check`](gui.bui_hit.c.md#frag_hold_check)

---

<a id="scroll_goal"></a>

### `scroll_goal`

`function` | [gui/bui_shared.h:720](../../gui/bui_shared.h#L720)

```c
double scroll_goal(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="scroll_animate_to_ms"></a>

### `scroll_animate_to_ms`

`function` | [gui/bui_shared.h:721](../../gui/bui_shared.h#L721)

```c
void scroll_animate_to_ms(browser_window *w, double target, double dur_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `target` | `double` |  |  |
| `dur_ms` | `double` |  |  |

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth)

---

<a id="scroll_animate_to"></a>

### `scroll_animate_to`

`function` | [gui/bui_shared.h:722](../../gui/bui_shared.h#L722)

```c
void scroll_animate_to(browser_window *w, double target);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `target` | `double` |  |  |

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="freebug_copy_console"></a>

### `freebug_copy_console`

`function` | [gui/bui_shared.h:724](../../gui/bui_shared.h#L724)

```c
void freebug_copy_console(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key), [`freebug_pointer_button`](gui.bui_freebug.c.md#freebug_pointer_button)

---

<a id="dispatch_js_event"></a>

### `dispatch_js_event`

`function` | [gui/bui_shared.h:725](../../gui/bui_shared.h#L725)

```c
void dispatch_js_event(browser_window *w, dom_node_id node_id, const char *event_type, const char *key, int key_code, const char *value);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `value` | `char *` |  |  |

---

<a id="dispatch_mouse_event"></a>

### `dispatch_mouse_event`

`function` | [gui/bui_shared.h:728](../../gui/bui_shared.h#L728)

```c
void dispatch_mouse_event(browser_window *w, dom_node_id node_id, const char *event_type, int client_x, int client_y, int button);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node_id` | `dom_node_id` |  |  |
| `event_type` | `char *` |  |  |
| `client_x` | `int` |  |  |
| `client_y` | `int` |  |  |
| `button` | `int` |  |  |

---

<a id="held"></a>

### `held`

`function` | [gui/bui_shared.h:732](../../gui/bui_shared.h#L732)

```c
* press held (spec/input_queue.md "Pulsación"). */ void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `Pulsación` | `spec/input_queue.md " "` |  |  |

**Returns:** `* press`

---

<a id="fip_open_bar"></a>

### `fip_open_bar`

`function` | [gui/bui_shared.h:734](../../gui/bui_shared.h#L734)

```c
void fip_open_bar(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="fip_close_bar"></a>

### `fip_close_bar`

`function` | [gui/bui_shared.h:735](../../gui/bui_shared.h#L735)

```c
void fip_close_bar(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`tab_switch`](gui.bui_tabs.c.md#tab_switch), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="fip_click"></a>

### `fip_click`

`function` | [gui/bui_shared.h:736](../../gui/bui_shared.h#L736)

```c
int fip_click(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="page_key_default"></a>

### `page_key_default`

`function` | [gui/bui_shared.h:738](../../gui/bui_shared.h#L738)

```c
void page_key_default(browser_window *w, xkb_keysym_t sym);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

*Called by:* [`key_wait_step`](gui.bui_nav.c.md#key_wait_step)

---

<a id="key_repeat_fire"></a>

### `key_repeat_fire`

`function` | [gui/bui_shared.h:739](../../gui/bui_shared.h#L739)

```c
void key_repeat_fire(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

## Variables

<a id="fb_buffer_listener"></a>

### `fb_buffer_listener`

`variable` `const` `extern` | [gui/bui_shared.h:14](../../gui/bui_shared.h#L14)

```c
extern const struct wl_buffer_listener fb_buffer_listener;
```

---

<a id="g_operator_insecure"></a>

### `g_operator_insecure`

`variable` `extern` | [gui/bui_shared.h:90](../../gui/bui_shared.h#L90)

```c
extern int g_operator_insecure;
```

---

<a id="g_net_closed"></a>

### `g_net_closed`

`variable` `extern` | [gui/bui_shared.h:92](../../gui/bui_shared.h#L92)

```c
extern int g_net_closed;
```

---

<a id="flow_ellipsis"></a>

### `FLOW_ELLIPSIS`

`variable` `const` `extern` | [gui/bui_shared.h:230](../../gui/bui_shared.h#L230)

```c
extern const char FLOW_ELLIPSIS[4];
```

---

<a id="bui_mask_cache_key"></a>

### `bui_mask_cache_key`

`variable` `const` `extern` | [gui/bui_shared.h:467](../../gui/bui_shared.h#L467)

```c
extern const cairo_user_data_key_t bui_mask_cache_key;
```

---

<a id="wm_base_listener"></a>

### `wm_base_listener`

`variable` `const` `extern` | [gui/bui_shared.h:694](../../gui/bui_shared.h#L694)

```c
extern const struct xdg_wm_base_listener wm_base_listener;
```

---

<a id="xdg_surface_listener"></a>

### `xdg_surface_listener`

`variable` `const` `extern` | [gui/bui_shared.h:695](../../gui/bui_shared.h#L695)

```c
extern const struct xdg_surface_listener xdg_surface_listener;
```

---

<a id="toplevel_listener"></a>

### `toplevel_listener`

`variable` `const` `extern` | [gui/bui_shared.h:696](../../gui/bui_shared.h#L696)

```c
extern const struct xdg_toplevel_listener toplevel_listener;
```

---

<a id="deco_listener"></a>

### `deco_listener`

`variable` `const` `extern` | [gui/bui_shared.h:697](../../gui/bui_shared.h#L697)

```c
extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;
```

---

<a id="data_device_listener"></a>

### `data_device_listener`

`variable` `const` `extern` | [gui/bui_shared.h:723](../../gui/bui_shared.h#L723)

```c
extern const struct wl_data_device_listener data_device_listener;
```

---

<a id="keyboard_listener"></a>

### `keyboard_listener`

`variable` `const` `extern` | [gui/bui_shared.h:740](../../gui/bui_shared.h#L740)

```c
extern const struct wl_keyboard_listener keyboard_listener;
```

---
