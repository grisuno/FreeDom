# `gui/bui_shared.h`

> Source: [gui/bui_shared.h:1](../../gui/bui_shared.h#L1) | language `h` | coverage 24.9% | [API index](../index.md)

## Contents

- **Structs:** [`ext_entry`](#ext_entry), [`panel_ui`](#panel_ui), [`ext_req`](#ext_req), [`ext_hdr_ask`](#ext_hdr_ask), [`grid_cell`](#grid_cell), [`repl_fx`](#repl_fx), [`flow_fade`](#flow_fade), [`doc_hit`](#doc_hit), [`measure_local`](#measure_local), [`picker_for`](#picker_for)
- **Enums:** [`addons_removed`](#addons_removed)
- **Type Aliases:** [`dir`](#dir), [`alpha`](#alpha), [`doc_pane`](#doc_pane)
- **Functions:** [`now_ms`](#now_ms), [`apply_theme`](#apply_theme), [`apply_zoom`](#apply_zoom), [`ensure_buffer`](#ensure_buffer), [`read_file`](#read_file), [`read_file_bounded`](#read_file_bounded), [`build_file_origin`](#build_file_origin), [`sites_start`](#sites_start), [`sites_move`](#sites_move), [`build_impersonate_optin`](#build_impersonate_optin), [`freedom_write_dir`](#freedom_write_dir), [`aa_commit`](#aa_commit), [`add_current_host_to_list`](#add_current_host_to_list), [`host_list_edit`](#host_list_edit), [`http_cache_enable`](#http_cache_enable), [`clipboard_set`](#clipboard_set), [`clipboard_set_image`](#clipboard_set_image), [`save_download`](#save_download), [`image_save_png`](#image_save_png), [`png_encode`](#png_encode), [`clipboard_from_page`](#clipboard_from_page), [`textsel_free`](#textsel_free), [`textsel_clear`](#textsel_clear), [`textsel_all`](#textsel_all), [`textsel_press`](#textsel_press), [`textsel_cancel_press`](#textsel_cancel_press), [`textsel_motion`](#textsel_motion), [`textsel_release`](#textsel_release), [`textsel_step`](#textsel_step), [`textsel_over_text`](#textsel_over_text), [`textsel_sync`](#textsel_sync), [`textsel_text`](#textsel_text), [`textsel_paint_frag`](#textsel_paint_frag), [`addons_list`](#addons_list), [`addons_enable`](#addons_enable), [`addons_offer`](#addons_offer), [`addons_offer_file`](#addons_offer_file), [`addons_from_page`](#addons_from_page), [`addons_deliver`](#addons_deliver), [`addons_press`](#addons_press), [`addons_hover`](#addons_hover), [`addons_escape`](#addons_escape), [`addons_step`](#addons_step), [`addons_arm_wait`](#addons_arm_wait), [`addons_paint`](#addons_paint), [`addons_free`](#addons_free), [`addons_store_state`](#addons_store_state), [`addons_store_click`](#addons_store_click), [`addon_launch`](#addon_launch), [`settings_open`](#settings_open), [`settings_free`](#settings_free), [`settings_exts_changed`](#settings_exts_changed), [`settings_paint`](#settings_paint), [`settings_press`](#settings_press), [`settings_hover`](#settings_hover), [`settings_key`](#settings_key), [`settings_focus_search`](#settings_focus_search), [`settings_field`](#settings_field), [`settings_field_changed`](#settings_field_changed), [`marks_refresh`](#marks_refresh), [`logs_note`](#logs_note), [`bookmarks_forget`](#bookmarks_forget), [`bookmarks_load`](#bookmarks_load), [`bookmarks_free`](#bookmarks_free), [`bookmarks_open`](#bookmarks_open), [`bookmarks_paint`](#bookmarks_paint), [`bookmarks_press`](#bookmarks_press), [`bookmarks_open_background`](#bookmarks_open_background), [`bookmarks_hover`](#bookmarks_hover), [`bookmarks_key`](#bookmarks_key), [`bookmarks_focus_search`](#bookmarks_focus_search), [`bookmarks_field`](#bookmarks_field), [`bookmarks_field_changed`](#bookmarks_field_changed), [`star_shown`](#star_shown), [`star_open`](#star_open), [`star_close`](#star_close), [`star_press`](#star_press), [`star_hover`](#star_hover), [`star_key`](#star_key), [`star_paint`](#star_paint), [`star_field`](#star_field), [`star_field_changed`](#star_field_changed), [`unlock_run`](#unlock_run), [`unlock_paint`](#unlock_paint), [`unlock_press`](#unlock_press), [`unlock_hover`](#unlock_hover), [`unlock_key`](#unlock_key), [`unlock_field`](#unlock_field), [`key_repeat_stop`](#key_repeat_stop), [`lock_now`](#lock_now), [`lock_used`](#lock_used), [`lock_step`](#lock_step), [`panel_measure`](#panel_measure), [`panel_focus`](#panel_focus), [`panel_caret`](#panel_caret), [`panel_point`](#panel_point), [`panel_edit`](#panel_edit), [`panel_reveal`](#panel_reveal), [`panel_items`](#panel_items), [`panel_page`](#panel_page), [`panel_shown`](#panel_shown), [`panel_paint`](#panel_paint), [`panel_press`](#panel_press), [`panel_hover`](#panel_hover), [`panel_key`](#panel_key), [`panel_focus_search`](#panel_focus_search), [`panel_field`](#panel_field), [`panel_field_changed`](#panel_field_changed), [`load_favorites`](#load_favorites), [`omni_refresh`](#omni_refresh), [`profile_sync`](#profile_sync), [`remember_visit`](#remember_visit), [`bookmark_star_state`](#bookmark_star_state), [`page_listable_host`](#page_listable_host), [`site_trusted`](#site_trusted), [`site_trust`](#site_trust), [`host_list_ensure`](#host_list_ensure), [`init_net_config`](#init_net_config), [`is_https_url`](#is_https_url), [`is_overlay_http_url`](#is_overlay_http_url), [`host_from_url`](#host_from_url), [`toggle_fullscreen`](#toggle_fullscreen), [`fullscreen_escape`](#fullscreen_escape), [`fullscreen_from_page`](#fullscreen_from_page), [`fullscreen_configured`](#fullscreen_configured), [`fullscreen_step`](#fullscreen_step), [`viewport_step`](#viewport_step), [`fullscreen_pointer`](#fullscreen_pointer), [`chrome_hidden`](#chrome_hidden), [`input_is_editable`](#input_is_editable), [`free_images`](#free_images), [`find_image`](#find_image), [`free_bg_images`](#free_bg_images), [`find_bg_image`](#find_bg_image), [`repl_edges_x`](#repl_edges_x), [`repl_edges_y`](#repl_edges_y), [`set_packed_rgba`](#set_packed_rgba), [`paint_replaced_frame`](#paint_replaced_frame), [`repl_picture_clip`](#repl_picture_clip), [`image_min_width`](#image_min_width), [`image_display_size`](#image_display_size), [`image_is_alt_text`](#image_is_alt_text), [`image_alt_flows`](#image_alt_flows), [`placeholder_display_size`](#placeholder_display_size), [`rebuild_inputs`](#rebuild_inputs), [`refresh_inputs`](#refresh_inputs), [`find_input_state`](#find_input_state), [`key_sym_to_js_key`](#key_sym_to_js_key), [`key_sym_to_keycode`](#key_sym_to_keycode), [`set_fg_packed`](#set_fg_packed), [`field_state_free`](#field_state_free), [`field_states_free`](#field_states_free), [`field_focused`](#field_focused), [`field_paint`](#field_paint), [`field_paste`](#field_paste), [`field_selected`](#field_selected), [`field_cut`](#field_cut), [`field_select_all`](#field_select_all), [`field_key`](#field_key), [`field_press`](#field_press), [`field_motion`](#field_motion), [`field_release`](#field_release), [`field_wheel`](#field_wheel), [`dispatch_key`](#dispatch_key), [`set_doc`](#set_doc), [`clear_doc`](#clear_doc), [`load_requests_reset`](#load_requests_reset), [`set_cache`](#set_cache), [`img_css_w`](#img_css_w), [`img_css_h`](#img_css_h), [`surface_from_pixels`](#surface_from_pixels), [`apply_auth`](#apply_auth), [`page_policy_host`](#page_policy_host), [`page_host_allowlisted`](#page_host_allowlisted), [`apply_operator_override`](#apply_operator_override), [`net_ctx_lock`](#net_ctx_lock), [`net_ctx_unlock`](#net_ctx_unlock), [`gui_ext_fetch`](#gui_ext_fetch), [`gui_subresource_fetch`](#gui_subresource_fetch), [`gui_net_ctx_free`](#gui_net_ctx_free), [`gui_net_ctx_new`](#gui_net_ctx_new), [`gui_net_ctx_retire`](#gui_net_ctx_retire), [`gui_async_fetch`](#gui_async_fetch), [`gui_image_fetch`](#gui_image_fetch), [`gui_image_fetch_bg`](#gui_image_fetch_bg), [`ext_gate_set`](#ext_gate_set), [`ext_request_done`](#ext_request_done), [`ext_request_headers`](#ext_request_headers), [`storage_forget_note`](#storage_forget_note), [`ext_hop`](#ext_hop), [`net_host_refused`](#net_host_refused), [`ext_request_file`](#ext_request_file), [`prepare_fetch`](#prepare_fetch), [`fetch_job_free`](#fetch_job_free), [`nav_supersede`](#nav_supersede), [`fetch_launch`](#fetch_launch), [`memo_surface_free`](#memo_surface_free), [`is_frame_href`](#is_frame_href), [`is_canvas_href`](#is_canvas_href), [`fill_canvas_slot`](#fill_canvas_slot), [`image_ask`](#image_ask), [`load_images`](#load_images), [`load_bg_images`](#load_bg_images), [`page_js_host_allowlisted`](#page_js_host_allowlisted), [`compute_page_js`](#compute_page_js), [`page_trusted`](#page_trusted), [`gui_seed_extensions`](#gui_seed_extensions), [`seed_page_storage`](#seed_page_storage), [`collect_page_storage`](#collect_page_storage), [`live_release`](#live_release), [`close_page_worker`](#close_page_worker), [`drop_repl_worker`](#drop_repl_worker), [`gui_viewport_w`](#gui_viewport_w), [`gui_viewport_h`](#gui_viewport_h), [`schedule_js_tick`](#schedule_js_tick), [`fonts_drop`](#fonts_drop), [`fonts_from_page`](#fonts_from_page), [`fonts_grow`](#fonts_grow), [`fonts_sync`](#fonts_sync), [`page_leave`](#page_leave), [`show_images`](#show_images), [`render_apply`](#render_apply), [`render_current_ex`](#render_current_ex), [`load_launch`](#load_launch), [`render_current`](#render_current), [`show_busy`](#show_busy), [`show_fetch_error`](#show_fetch_error), [`identity_commit`](#identity_commit), [`identity_load`](#identity_load), [`do_load`](#do_load), [`tab_save`](#tab_save), [`tab_restore`](#tab_restore), [`tabs_sleep`](#tabs_sleep), [`tab_wake`](#tab_wake), [`tab_ctx_release`](#tab_ctx_release), [`tab_switch`](#tab_switch), [`tab_new`](#tab_new), [`tab_new_as`](#tab_new_as), [`uitab_close`](#uitab_close), [`tab_move`](#tab_move), [`tab_drag_motion`](#tab_drag_motion), [`tab_title`](#tab_title), [`toolbar_top`](#toolbar_top), [`content_geometry`](#content_geometry), [`page_gutter`](#page_gutter), [`content_margin_x`](#content_margin_x), [`content_width`](#content_width), [`html_center_offset`](#html_center_offset), [`content_left`](#content_left), [`scrollbar_metrics`](#scrollbar_metrics), [`scrollbar_drag_to`](#scrollbar_drag_to), [`draw_scrollbar`](#draw_scrollbar), [`scrollbar_hot`](#scrollbar_hot), [`resize_edge_at`](#resize_edge_at), [`hot_actionable`](#hot_actionable), [`rc_float_bottom`](#rc_float_bottom), [`rc_float_clear`](#rc_float_clear), [`rc_box_is_open`](#rc_box_is_open), [`caption_note`](#caption_note), [`caption_place`](#caption_place), [`rc_float_band`](#rc_float_band), [`rc_float_next`](#rc_float_next), [`rc_float_clear_side`](#rc_float_clear_side), [`rc_clear_before`](#rc_clear_before), [`root_cap`](#root_cap), [`line_limit`](#line_limit), [`spend_last_margin`](#spend_last_margin), [`rc_free`](#rc_free), [`snap_to_device`](#snap_to_device), [`print_layout`](#print_layout), [`rc_add_box`](#rc_add_box), [`rc_add_frag`](#rc_add_frag), [`drop_rows_past`](#drop_rows_past), [`clamp_lines`](#clamp_lines), [`rc_add_row`](#rc_add_row), [`content_font_ex`](#content_font_ex), [`content_font`](#content_font), [`set_rgb_alpha`](#set_rgb_alpha), [`utf8_clen`](#utf8_clen), [`measure_slice`](#measure_slice), [`draw_slice`](#draw_slice), [`frag_styled`](#frag_styled), [`styled_advance`](#styled_advance), [`styled_draw`](#styled_draw), [`block_style`](#block_style), [`block_margins`](#block_margins), [`break_line`](#break_line), [`end_line_before`](#end_line_before), [`leave_inline_box`](#leave_inline_box), [`line_note_box`](#line_note_box), [`is_picture`](#is_picture), [`strut_extents`](#strut_extents), [`line_note_strut`](#line_note_strut), [`flush_line`](#flush_line), [`open_line_height`](#open_line_height), [`open_line`](#open_line), [`flow_emit_frag`](#flow_emit_frag), [`flow_smallcaps_word`](#flow_smallcaps_word), [`svg_intrinsic_size`](#svg_intrinsic_size), [`svg_pct_height`](#svg_pct_height), [`replaced_is_inline_level`](#replaced_is_inline_level), [`line_mate_box`](#line_mate_box), [`replaced_opens_inline_line`](#replaced_opens_inline_line), [`place_inline_replaced`](#place_inline_replaced), [`shift_relative_images`](#shift_relative_images), [`emit_replaced_row`](#emit_replaced_row), [`block_text_style`](#block_text_style), [`flow_text_block`](#flow_text_block), [`flow_nested_block`](#flow_nested_block), [`css_align_to_bt`](#css_align_to_bt), [`box_edge_px`](#box_edge_px), [`box_pad_px`](#box_pad_px), [`box_min_width`](#box_min_width), [`rc_box_copy_decoration`](#rc_box_copy_decoration), [`nested_wrap_outer`](#nested_wrap_outer), [`container_box_of`](#container_box_of), [`empty_atom_outer_w`](#empty_atom_outer_w), [`measure_cell_w`](#measure_cell_w), [`balanced_wrap_width`](#balanced_wrap_width), [`measure_float_lines_w`](#measure_float_lines_w), [`measure_inner_w`](#measure_inner_w), [`run_cap_in_box`](#run_cap_in_box), [`run_width_cap`](#run_width_cap), [`def_width_cap`](#def_width_cap), [`def_declared_width`](#def_declared_width), [`cont_gap_px`](#cont_gap_px), [`item_least_w`](#item_least_w), [`item_row_base`](#item_row_base), [`item_declared_basis`](#item_declared_basis), [`cont_bound_box`](#cont_bound_box), [`nested_cont_basis`](#nested_cont_basis), [`flex_item_basis`](#flex_item_basis), [`cap_outer_w`](#cap_outer_w), [`item_min_contribution`](#item_min_contribution), [`box_min_content_w`](#box_min_content_w), [`item_max_contribution`](#item_max_contribution), [`grid_item_cell`](#grid_item_cell), [`grid_flow_columns`](#grid_flow_columns), [`grid_solve_columns`](#grid_solve_columns), [`grid_intrinsic_w`](#grid_intrinsic_w), [`flex_item_min_main`](#flex_item_min_main), [`box_declared_content_w`](#box_declared_content_w), [`item_segment_end`](#item_segment_end), [`measure_flow`](#measure_flow), [`cont_next_item`](#cont_next_item), [`empty_atom_continues_line`](#empty_atom_continues_line), [`close_top_box`](#close_top_box), [`grow_record`](#grow_record), [`grow_container`](#grow_container), [`fit_container`](#fit_container), [`icon_atom_box`](#icon_atom_box), [`text_atom_continues_line`](#text_atom_continues_line), [`atom_opens_line`](#atom_opens_line), [`item_at_level`](#item_at_level), [`child_cont_at_level`](#child_cont_at_level), [`item_child_cont`](#item_child_cont), [`cont_in_view`](#cont_in_view), [`root_cont_of`](#root_cont_of), [`collapse_into_parent`](#collapse_into_parent), [`box_under`](#box_under), [`box_inside_item`](#box_inside_item), [`root_cont_in`](#root_cont_in), [`item_order_at`](#item_order_at), [`block_leaves_flow`](#block_leaves_flow), [`item_max_content_outer`](#item_max_content_outer), [`item_segments_basis`](#item_segments_basis), [`table_solve`](#table_solve), [`table_grown_w`](#table_grown_w), [`layout_container`](#layout_container), [`box_line_visible`](#box_line_visible), [`close_all_boxes`](#close_all_boxes), [`rc_box_context`](#rc_box_context), [`box_path_of`](#box_path_of), [`box_path_has`](#box_path_has), [`deepest_open_on_path`](#deepest_open_on_path), [`float_in_pulled_column`](#float_in_pulled_column), [`float_item_stop`](#float_item_stop), [`float_founder_box`](#float_founder_box), [`defer_key_block`](#defer_key_block), [`defer_split`](#defer_split), [`float_group_pref_w`](#float_group_pref_w), [`float_founder_edges`](#float_founder_edges), [`float_declared_w`](#float_declared_w), [`float_content_w`](#float_content_w), [`run_width_in_float`](#run_width_in_float), [`defer_anchor_floor`](#defer_anchor_floor), [`defer_flush`](#defer_flush), [`blank_gap_run`](#blank_gap_run), [`float_gap_end`](#float_gap_end), [`window_view`](#window_view), [`window_view_free`](#window_view_free), [`layout_bfc`](#layout_bfc), [`one`](#one), [`place_line_atom`](#place_line_atom), [`atom_edges`](#atom_edges), [`atom_outer_width`](#atom_outer_width), [`float_place_whole`](#float_place_whole), [`defer_col_shrink_w`](#defer_col_shrink_w), [`holds`](#holds), [`float_band_begin`](#float_band_begin), [`float_band_place`](#float_band_place), [`nested_stop`](#nested_stop), [`box_shrink_width`](#box_shrink_width), [`reconcile_boxes_below`](#reconcile_boxes_below), [`reconcile_nested_run`](#reconcile_nested_run), [`reconcile_boxes`](#reconcile_boxes), [`oof_static_note`](#oof_static_note), [`flex_container_of`](#flex_container_of), [`oof_static_shift`](#oof_static_shift), [`inline_box_is_open`](#inline_box_is_open), [`oof_static_xy`](#oof_static_xy), [`band_common_box`](#band_common_box), [`table_outer_box`](#table_outer_box), [`band_shared_box`](#band_shared_box), [`runs_share_float`](#runs_share_float), [`layout_float_band`](#layout_float_band), [`layout_doc`](#layout_doc), [`position_doc`](#position_doc), [`defer_root_of`](#defer_root_of), [`defer_wants`](#defer_wants), [`input_box_width`](#input_box_width), [`input_field_width`](#input_field_width), [`field_chars_width`](#field_chars_width), [`field_text_height`](#field_text_height), [`select_box_width`](#select_box_width), [`control_content_width`](#control_content_width), [`control_atom_box`](#control_atom_box), [`control_on_line`](#control_on_line), [`control_atom_width`](#control_atom_width), [`control_pad`](#control_pad), [`control_font`](#control_font), [`button_box_width`](#button_box_width), [`draw_input_row`](#draw_input_row), [`bui_draw_picture`](#bui_draw_picture), [`blit_image_box`](#blit_image_box), [`image_row_rect`](#image_row_rect), [`paint_image_row`](#paint_image_row), [`video_stop`](#video_stop), [`video_read_frame`](#video_read_frame), [`video_play`](#video_play), [`video_seek_to`](#video_seek_to), [`video_position_s`](#video_position_s), [`video_toggle_pause`](#video_toggle_pause), [`mse_for_tab`](#mse_for_tab), [`mse_for_frame`](#mse_for_frame), [`mse_close_frame`](#mse_close_frame), [`video_display_size`](#video_display_size), [`video_row_rect`](#video_row_rect), [`paint_mse_frame`](#paint_mse_frame), [`mse_timeout`](#mse_timeout), [`mse_step`](#mse_step), [`paint_media_bar`](#paint_media_bar), [`media_bar_press`](#media_bar_press), [`media_bars_stale`](#media_bars_stale), [`blit_video_frame`](#blit_video_frame), [`place_object`](#place_object), [`paint_video_row`](#paint_video_row), [`row_line_slack`](#row_line_slack), [`row_align_offset`](#row_align_offset), [`align_inline_boxes`](#align_inline_boxes), [`row_justify_gap`](#row_justify_gap), [`box_path4`](#box_path4), [`box_path`](#box_path), [`box_ink_reach`](#box_ink_reach), [`bui_linear_grad`](#bui_linear_grad), [`border_default_color`](#border_default_color), [`paint_box_borders`](#paint_box_borders), [`paint_box_decoration`](#paint_box_decoration), [`fip_clear_hits`](#fip_clear_hits), [`fip_sync`](#fip_sync), [`fip_reveal`](#fip_reveal), [`paint_content_row`](#paint_content_row), [`paint_content_row_ex`](#paint_content_row_ex), [`ov_box_clips`](#ov_box_clips), [`box_is_transformed`](#box_is_transformed), [`box_transform_matrix`](#box_transform_matrix), [`repl_fx_begin`](#repl_fx_begin), [`repl_fx_end`](#repl_fx_end), [`width`](#width), [`repl_avail`](#repl_avail), [`repl_row_shift`](#repl_row_shift), [`valign_note_frag`](#valign_note_frag), [`valign_extend_line`](#valign_extend_line), [`valign_place_line`](#valign_place_line), [`valign_in_atom`](#valign_in_atom), [`valign_feed_parent`](#valign_feed_parent), [`valign_half_ex`](#valign_half_ex), [`valign_raise_atom`](#valign_raise_atom), [`valign_ibox_offset`](#valign_ibox_offset), [`valign_offset_line`](#valign_offset_line), [`valign_ibox_raise`](#valign_ibox_raise), [`repl_ascent`](#repl_ascent), [`paint_svg_box`](#paint_svg_box), [`ov_collect_chain`](#ov_collect_chain), [`iscroll_container`](#iscroll_container), [`iscroll_out_of_view`](#iscroll_out_of_view), [`iscroll_misses`](#iscroll_misses), [`iscroll_apply`](#iscroll_apply), [`iscroll_views`](#iscroll_views), [`page_layout_count`](#page_layout_count), [`page_layout_at`](#page_layout_at), [`sticky_apply`](#sticky_apply), [`iscroll_by`](#iscroll_by), [`iscroll_move`](#iscroll_move), [`iscroll_step`](#iscroll_step), [`iscroll_page`](#iscroll_page), [`iscroll_settle`](#iscroll_settle), [`iscroll_request`](#iscroll_request), [`iscroll_reveal`](#iscroll_reveal), [`iscroll_press`](#iscroll_press), [`iscroll_drag_to`](#iscroll_drag_to), [`iscroll_paint_thumb`](#iscroll_paint_thumb), [`box_at_point`](#box_at_point), [`row_owner_block_id`](#row_owner_block_id), [`ov_reconcile_box`](#ov_reconcile_box), [`ov_reconcile`](#ov_reconcile), [`ov_box_bounds`](#ov_box_bounds), [`flow_matrix`](#flow_matrix), [`flow_unproject`](#flow_unproject), [`frag_matrix`](#frag_matrix), [`cull_band`](#cull_band), [`flow_span_shown`](#flow_span_shown), [`box_forms_stacking_context`](#box_forms_stacking_context), [`bui_paint_backdrop_blur`](#bui_paint_backdrop_blur), [`motion_document`](#motion_document), [`motion_forget`](#motion_forget), [`motion_frame`](#motion_frame), [`motion_background`](#motion_background), [`box_alpha_now`](#box_alpha_now), [`flow_group_open`](#flow_group_open), [`flow_group_open_self`](#flow_group_open_self), [`flow_root_open`](#flow_root_open), [`flow_group_close`](#flow_group_close), [`flow_row_open`](#flow_row_open), [`flow_row_close`](#flow_row_close), [`bui_group_begin`](#bui_group_begin), [`bui_group_end`](#bui_group_end), [`bui_pop_group_composite`](#bui_pop_group_composite), [`paint_box_decoration_grouped`](#paint_box_decoration_grouped), [`paint_box_and_direct_rows`](#paint_box_and_direct_rows), [`behind_count`](#behind_count), [`negz_owner_box`](#negz_owner_box), [`pinned_dy_at`](#pinned_dy_at), [`positioned_matrix`](#positioned_matrix), [`positioned_unproject`](#positioned_unproject), [`frag_in_pass`](#frag_in_pass), [`row_in_pass`](#row_in_pass), [`box_within`](#box_within), [`paint_oof_sub`](#paint_oof_sub), [`paint_positioned_one`](#paint_positioned_one), [`paint_owned_negz`](#paint_owned_negz), [`paint_nested_children`](#paint_nested_children), [`geom_from_layout`](#geom_from_layout), [`paint_canvas_background`](#paint_canvas_background), [`paint_positioned_layer`](#paint_positioned_layer), [`gui_prof_now_ms`](#gui_prof_now_ms), [`gui_prof_log`](#gui_prof_log), [`layout_for_frame`](#layout_for_frame), [`layout_cache_free`](#layout_cache_free), [`paint_structured`](#paint_structured), [`export_pdf`](#export_pdf), [`png_content_box`](#png_content_box), [`live_frame_view`](#live_frame_view), [`fill_frame_slot`](#fill_frame_slot), [`refresh_canvas_slots`](#refresh_canvas_slots), [`images_land`](#images_land), [`refresh_frame_images`](#refresh_frame_images), [`box_on_window`](#box_on_window), [`frame_doc_geometry`](#frame_doc_geometry), [`frame_window_in`](#frame_window_in), [`frame_href_token`](#frame_href_token), [`frame_href_abs`](#frame_href_abs), [`svg_embedded`](#svg_embedded), [`svg_picture_slots`](#svg_picture_slots), [`frame_view_size`](#frame_view_size), [`blit_frame_box`](#blit_frame_box), [`repaint_frames_of`](#repaint_frames_of), [`export_png`](#export_png), [`hit_layout`](#hit_layout), [`hit_layout_done`](#hit_layout_done), [`hit_scroll`](#hit_scroll), [`link_at_point`](#link_at_point), [`video_at_point`](#video_at_point), [`cursor_at_point`](#cursor_at_point), [`submit_proxy_for_box`](#submit_proxy_for_box), [`frames_after_input`](#frames_after_input), [`frame_press`](#frame_press), [`frame_capture_move`](#frame_capture_move), [`frame_hover`](#frame_hover), [`frame_capture_release`](#frame_capture_release), [`scroll_apply_request`](#scroll_apply_request), [`url_fragment`](#url_fragment), [`scroll_to_url_fragment`](#scroll_to_url_fragment), [`frag_hold_check`](#frag_hold_check), [`navigate_fragment_ex`](#navigate_fragment_ex), [`navigate_fragment`](#navigate_fragment), [`js_same_doc_fragment`](#js_same_doc_fragment), [`open_internal`](#open_internal), [`coop_keeps`](#coop_keeps), [`coop_adopt`](#coop_adopt), [`open_link_background`](#open_link_background), [`set_page_url`](#set_page_url), [`gui_ws_emit`](#gui_ws_emit), [`frames_drain`](#frames_drain), [`ws_apply_ops`](#ws_apply_ops), [`apply_history_ops`](#apply_history_ops), [`history_step`](#history_step), [`tab_index_of_uid`](#tab_index_of_uid), [`win_enqueue`](#win_enqueue), [`nav_by`](#nav_by), [`win_background_ticks`](#win_background_ticks), [`win_drain`](#win_drain), [`ext_bg_start`](#ext_bg_start), [`ext_bg_stop`](#ext_bg_stop), [`ext_reload`](#ext_reload), [`ext_storage_flush`](#ext_storage_flush), [`ext_route_page`](#ext_route_page), [`ext_from_bg`](#ext_from_bg), [`ext_tabs_sync`](#ext_tabs_sync), [`ext_action_clicked`](#ext_action_clicked), [`ext_panel_uid`](#ext_panel_uid), [`ext_action_count`](#ext_action_count), [`ext_grant_active`](#ext_grant_active), [`ext_action_name`](#ext_action_name), [`action_ext`](#action_ext), [`ext_action_fill`](#ext_action_fill), [`ext_action_tip`](#ext_action_tip), [`ext_icon_land`](#ext_icon_land), [`ext_icons_free`](#ext_icons_free), [`ext_panel_action`](#ext_panel_action), [`ext_panel_open`](#ext_panel_open), [`ext_panel_close`](#ext_panel_close), [`ext_panel_owns`](#ext_panel_owns), [`ext_panel_event`](#ext_panel_event), [`ext_panel_timeout`](#ext_panel_timeout), [`ext_panel_step`](#ext_panel_step), [`ext_panel_press`](#ext_panel_press), [`ext_panel_paint`](#ext_panel_paint), [`ext_panel_deliver`](#ext_panel_deliver), [`ext_panel_fd`](#ext_panel_fd), [`ext_panel_async`](#ext_panel_async), [`ext_panel_release`](#ext_panel_release), [`ext_panel_motion`](#ext_panel_motion), [`ext_panel_wheel`](#ext_panel_wheel), [`ext_panel_key`](#ext_panel_key), [`ext_panel_editing`](#ext_panel_editing), [`ext_panel_cursor`](#ext_panel_cursor), [`panel_launch`](#panel_launch), [`gui_load_free`](#gui_load_free), [`pane_new`](#pane_new), [`pane_free`](#pane_free), [`pane_set_fonts`](#pane_set_fonts), [`pane_set`](#pane_set), [`pane_ready`](#pane_ready), [`pane_focus`](#pane_focus), [`pane_caret`](#pane_caret), [`pane_height`](#pane_height), [`pane_paint`](#pane_paint), [`pane_hit`](#pane_hit), [`pane_wheel`](#pane_wheel), [`pane_geometry`](#pane_geometry), [`doc_hit_at`](#doc_hit_at), [`paint_doc_layout`](#paint_doc_layout), [`ext_window_gone`](#ext_window_gone), [`ext_inject_drop`](#ext_inject_drop), [`ext_inject_lost`](#ext_inject_lost), [`ext_page_index`](#ext_page_index), [`apply_click_result`](#apply_click_result), [`focus_follow_page`](#focus_follow_page), [`input_pump`](#input_pump), [`input_post`](#input_post), [`key_wait_step`](#key_wait_step), [`on_tab_async`](#on_tab_async), [`settle_page`](#settle_page), [`dispatch_click`](#dispatch_click), [`input_in_layout`](#input_in_layout), [`input_at_point`](#input_at_point), [`do_submit_post`](#do_submit_post), [`do_load_as`](#do_load_as), [`save_current_page`](#save_current_page), [`preview_drop`](#preview_drop), [`preview_step`](#preview_step), [`deliver_fetch_result`](#deliver_fetch_result), [`measure_here`](#measure_here), [`measure_page`](#measure_page), [`measure_frame`](#measure_frame), [`measure_answer`](#measure_answer), [`measure_wanted`](#measure_wanted), [`measure_drop`](#measure_drop), [`drain_fetch_results`](#drain_fetch_results), [`click_control`](#click_control), [`toggle_choice`](#toggle_choice), [`submit_form`](#submit_form), [`submit_form_now`](#submit_form_now), [`toggle_reader`](#toggle_reader), [`reopen_closed_tab`](#reopen_closed_tab), [`open_site_panel`](#open_site_panel), [`menu_activate`](#menu_activate), [`site_panel_now`](#site_panel_now), [`site_panel_act`](#site_panel_act), [`chrome_view_fill`](#chrome_view_fill), [`redraw`](#redraw), [`update_hover`](#update_hover), [`con_count`](#con_count), [`con_at`](#con_at), [`con_overflow`](#con_overflow), [`freebug_redraw`](#freebug_redraw), [`freebug_show`](#freebug_show), [`freebug_toggle`](#freebug_toggle), [`freebug_destroy`](#freebug_destroy), [`freebug_owns_surface`](#freebug_owns_surface), [`freebug_is_open`](#freebug_is_open), [`freebug_panes_invalidate`](#freebug_panes_invalidate), [`freebug_geometry_sent`](#freebug_geometry_sent), [`freebug_idle`](#freebug_idle), [`freebug_touch_page`](#freebug_touch_page), [`debug_fd`](#debug_fd), [`debug_wake`](#debug_wake), [`debug_idle`](#debug_idle), [`debug_reload`](#debug_reload), [`debug_watch`](#debug_watch), [`debug_is_on`](#debug_is_on), [`debug_arm`](#debug_arm), [`debug_on_screen`](#debug_on_screen), [`debug_stopped`](#debug_stopped), [`debug_answer`](#debug_answer), [`debug_key`](#debug_key), [`debug_has_break`](#debug_has_break), [`debug_toggle_break`](#debug_toggle_break), [`freebug_debug_changed`](#freebug_debug_changed), [`freebug_inspect`](#freebug_inspect), [`freebug_peek`](#freebug_peek), [`set_cursor`](#set_cursor), [`inspect_reset`](#inspect_reset), [`inspect_node`](#inspect_node), [`inspect_over`](#inspect_over), [`inspect_pick_mode`](#inspect_pick_mode), [`inspect_motion`](#inspect_motion), [`inspect_press`](#inspect_press), [`inspect_paint`](#inspect_paint), [`freebug_handle_key`](#freebug_handle_key), [`freebug_pointer_button`](#freebug_pointer_button), [`freebug_pointer_motion`](#freebug_pointer_motion), [`freebug_pointer_axis`](#freebug_pointer_axis), [`stop_loading`](#stop_loading), [`load_current`](#load_current), [`go_omnibox`](#go_omnibox), [`scroll_line_px`](#scroll_line_px), [`scroll_max`](#scroll_max), [`scroll_goal`](#scroll_goal), [`scroll_animate_to_ms`](#scroll_animate_to_ms), [`scroll_animate_to`](#scroll_animate_to), [`freebug_copy_console`](#freebug_copy_console), [`dispatch_js_event`](#dispatch_js_event), [`dispatch_mouse_event`](#dispatch_mouse_event), [`held`](#held), [`fip_open_bar`](#fip_open_bar), [`fip_close_bar`](#fip_close_bar), [`fip_click`](#fip_click), [`page_key_default`](#page_key_default), [`key_repeat_fire`](#key_repeat_fire), [`files_forget`](#files_forget), [`files_move`](#files_move), [`files_press`](#files_press), [`files_from_page`](#files_from_page), [`files_form_multipart`](#files_form_multipart), [`files_width`](#files_width), [`files_paint`](#files_paint), [`form_fields`](#form_fields), [`paint_button_face`](#paint_button_face), [`picker_open`](#picker_open), [`picker_cancel`](#picker_cancel), [`picker_free`](#picker_free), [`picker_shown`](#picker_shown), [`picker_press`](#picker_press), [`picker_hover`](#picker_hover), [`picker_wheel`](#picker_wheel), [`picker_key`](#picker_key), [`picker_paint`](#picker_paint), [`open_file_dialog`](#open_file_dialog), [`select_rows`](#select_rows), [`select_open`](#select_open), [`select_open_panel`](#select_open_panel), [`select_close`](#select_close), [`select_open_focused`](#select_open_focused), [`select_press`](#select_press), [`select_release`](#select_release), [`select_motion`](#select_motion), [`select_wheel`](#select_wheel), [`select_key`](#select_key), [`select_paint`](#select_paint), [`ext_panel_select`](#ext_panel_select), [`pane_select`](#pane_select), [`pagemenu_open`](#pagemenu_open), [`pagemenu_release`](#pagemenu_release), [`pagemenu_allowed`](#pagemenu_allowed), [`pagemenu_step`](#pagemenu_step), [`pagemenu_close`](#pagemenu_close), [`pagemenu_shown`](#pagemenu_shown), [`pagemenu_press`](#pagemenu_press), [`pagemenu_motion`](#pagemenu_motion), [`pagemenu_key`](#pagemenu_key), [`pagemenu_paint`](#pagemenu_paint), [`image_at_point`](#image_at_point), [`field_focus`](#field_focus), [`clipboard_copy`](#clipboard_copy), [`clipboard_cut`](#clipboard_cut), [`clipboard_paste`](#clipboard_paste), [`save_url_as`](#save_url_as), [`ext_menu_clicked`](#ext_menu_clicked)
- **Macros:** [`ADDONS_MAX`](#addons_max), [`UI_FADE_REACH`](#ui_fade_reach), [`SVG_EMBEDDED_MAX`](#svg_embedded_max), [`PICKER_MAX_FILES`](#picker_max_files)
- **Variables:** [`fb_buffer_listener`](#fb_buffer_listener), [`g_operator_insecure`](#g_operator_insecure), [`g_net_closed`](#g_net_closed), [`FLOW_ELLIPSIS`](#flow_ellipsis), [`bui_blur_cache_key`](#bui_blur_cache_key), [`wm_base_listener`](#wm_base_listener), [`xdg_surface_listener`](#xdg_surface_listener), [`toplevel_listener`](#toplevel_listener), [`deco_listener`](#deco_listener), [`data_device_listener`](#data_device_listener), [`keyboard_listener`](#keyboard_listener)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class dir
    <<type_alias>> dir
    class ext_entry
    <<struct>> ext_entry
    class addons_removed
    <<enum>> addons_removed
    class panel_ui
    <<struct>> panel_ui
    class ext_req
    <<struct>> ext_req
    class ext_hdr_ask
    <<struct>> ext_hdr_ask
    class grid_cell
    <<struct>> grid_cell
    class grid_cell_row_span
    <<type_alias>> grid_cell_row_span
    class repl_fx
    <<struct>> repl_fx
    class alpha
    <<type_alias>> alpha
    class flow_fade
    <<struct>> flow_fade
    class doc_pane
    <<type_alias>> doc_pane
    class doc_hit
    <<struct>> doc_hit
    class doc_hit_node
    <<type_alias>> doc_hit_node
    class measure_local
    <<struct>> measure_local
    class picker_for
    <<struct>> picker_for
    class picker_for_uid
    <<type_alias>> picker_for_uid
```

## Structs

<a id="ext_entry"></a>

### `ext_entry`

`struct` | [gui/bui_shared.h:54](../../gui/bui_shared.h#L54)

```c
typedef struct ext_entry { char dir[PATH_MAX]; char file[256]; char name[256]; char shown[256]; int on; } ext_entry;
```

void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int  textsel_motion(browser_window *w, double x, double y); /* 1: a selecting press is down int  textsel_release(browser_window *w); int  textsel_step(browser_window *w);                      /* scrolls while dragging outside; ms or -1 int  textsel_over_text(browser_window *w, double x, double y); void textsel_sync(browser_window *w);                      /* before painting a frame const char *textsel_text(browser_window *w, size_t *len);  /* what Ctrl+C copies, or NULL void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh, double gap); /* bui_addons.c: installing and managing extensions (spec/ext_prompt.md). define ADDONS_MAX STP_MAX_EXTS

---

<a id="panel_ui"></a>

### `panel_ui`

`struct` | [gui/bui_shared.h:128](../../gui/bui_shared.h#L128)

```c
typedef struct panel_ui
```

bui_panel.c: what the native panels share.

---

<a id="ext_req"></a>

### `ext_req`

`struct` | [gui/bui_shared.h:265](../../gui/bui_shared.h#L265)

```c
typedef struct ext_req
```

One request as the extensions' webRequest sees it (gui/bui_webreq.c, spec/web_request.md).

The strings are borrowed for each call; id links the events of one request (0: not asked yet).

---

<a id="ext_hdr_ask"></a>

### `ext_hdr_ask`

`struct` | [gui/bui_shared.h:279](../../gui/bui_shared.h#L279)

```c
typedef struct ext_hdr_ask
```

Who asks for a transfer's headers to be judged: the ctx of ext_request_headers. q and a are borrowed.

---

<a id="grid_cell"></a>

### `grid_cell`

`struct` | [gui/bui_shared.h:535](../../gui/bui_shared.h#L535)

```c
typedef struct grid_cell { int col, col_span, row, row_span; } grid_cell;
```

Where a grid item asked to be: 0-based line (-1 = auto) and span, per axis.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`row_span`](#grid_cell-row_span) | type_alias | Where a grid item asked to be: 0-based line (-1 = auto) and span, per axis. |

<a id="grid_cell-row_span"></a>

#### `grid_cell.row_span`

`type_alias` | [gui/bui_shared.h:535](../../gui/bui_shared.h#L535)

```c
typedef struct grid_cell { int col, col_span, row, row_span;
```

Where a grid item asked to be: 0-based line (-1 = auto) and span, per axis.

---

<a id="repl_fx"></a>

### `repl_fx`

`struct` `const` | [gui/bui_shared.h:793](../../gui/bui_shared.h#L793)

```c
typedef struct repl_fx { const pv_box_def *def; rc_box box; int group; } repl_fx;
```

An open compositing group of a replaced element (bui_replaced.c); def NULL = none was needed.

---

<a id="flow_fade"></a>

### `flow_fade`

`struct` | [gui/bui_shared.h:880](../../gui/bui_shared.h#L880)

```c
typedef struct flow_fade { double alpha; int mark; } flow_fade;
```

int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double *px, double *py); int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double origin, cairo_matrix_t *m); void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h); int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double page_w, double y, double h, double ink, double top, double band_h, cairo_matrix_t *m); int box_forms_stacking_context(const pv_box_def *def); void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh); /* Opacity of the boxes around a flat-painted box or row (bui_stack.c). /* bui_fade.c: what is painted takes the opacity of every box around it once. define UI_FADE_REACH 8.0

---

<a id="doc_hit"></a>

### `doc_hit`

`struct` `const` | [gui/bui_shared.h:1080](../../gui/bui_shared.h#L1080)

```c
typedef struct doc_hit { dom_node_id node; int box; const char *href; int cursor; } doc_hit; /* href borrowed */
```

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`node`](#doc_hit-node) | type_alias |  |

<a id="doc_hit-node"></a>

#### `doc_hit.node`

`type_alias` `const` | [gui/bui_shared.h:1080](../../gui/bui_shared.h#L1080)

```c
typedef struct doc_hit { dom_node_id node;
```

---

<a id="measure_local"></a>

### `measure_local`

`struct` `const` | [gui/bui_shared.h:1127](../../gui/bui_shared.h#L1127)

```c
typedef struct measure_local { browser_window *w; const gui_load *load; } measure_local;
```

gui/bui_measure.c: the page as a load script finds it, laid out (spec/js_geom.md 11). measure_page is the load thread's tab_layout_fn over its fetch_job, measure_here the window's own over a measure_local, for a load it runs itself; the other two answer the former.

---

<a id="picker_for"></a>

### `picker_for`

`struct` | [gui/bui_shared.h:1246](../../gui/bui_shared.h#L1246)

```c
typedef struct picker_for { uint32_t uid; uint64_t doc; int node; } picker_for; /* the page control that asked */
```

Told once per panel: the absolute paths chosen (borrowed), n = 0 when it was cancelled.

**Members**

| Member | Kind | Summary |
|---|---|---|
| [`uid`](#picker_for-uid) | type_alias | Told once per panel: the absolute paths chosen (borrowed), n = 0 when it was cancelled. |

<a id="picker_for-uid"></a>

#### `picker_for.uid`

`type_alias` | [gui/bui_shared.h:1246](../../gui/bui_shared.h#L1246)

```c
typedef struct picker_for { uint32_t uid;
```

Told once per panel: the absolute paths chosen (borrowed), n = 0 when it was cancelled.

---

## Enums

<a id="addons_removed"></a>

### `addons_removed`

`enum` | [gui/bui_shared.h:55](../../gui/bui_shared.h#L55)

```c
typedef enum addons_removed { ADDONS_REMOVED = 0, ADDONS_IS_FOLDER, ADDONS_NOT_REMOVED } addons_removed;
```

---

## Type Aliases

<a id="dir"></a>

### `dir`

`type_alias` | [gui/bui_shared.h:54](../../gui/bui_shared.h#L54)

```c
typedef struct ext_entry { char dir[PATH_MAX];
```

void textsel_all(browser_window *w); void textsel_press(browser_window *w, double x, double y, int shift); void textsel_cancel_press(browser_window *w);              /* the page prevented its mousedown int  textsel_motion(browser_window *w, double x, double y); /* 1: a selecting press is down int  textsel_release(browser_window *w); int  textsel_step(browser_window *w);                      /* scrolls while dragging outside; ms or -1 int  textsel_over_text(browser_window *w, double x, double y); void textsel_sync(browser_window *w);                      /* before painting a frame const char *textsel_text(browser_window *w, size_t *len);  /* what Ctrl+C copies, or NULL void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh, double gap); /* bui_addons.c: installing and managing extensions (spec/ext_prompt.md). define ADDONS_MAX STP_MAX_EXTS

---

<a id="alpha"></a>

### `alpha`

`type_alias` | [gui/bui_shared.h:880](../../gui/bui_shared.h#L880)

```c
typedef struct flow_fade { double alpha;
```

int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double *px, double *py); int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double origin, cairo_matrix_t *m); void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h); int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double page_w, double y, double h, double ink, double top, double band_h, cairo_matrix_t *m); int box_forms_stacking_context(const pv_box_def *def); void bui_paint_backdrop_blur(cairo_t *cr, const pv_box_def *def, double bx, double by, double bw, double bh); /* Opacity of the boxes around a flat-painted box or row (bui_stack.c). /* bui_fade.c: what is painted takes the opacity of every box around it once. define UI_FADE_REACH 8.0

---

<a id="doc_pane"></a>

### `doc_pane`

`type_alias` | [gui/bui_shared.h:1079](../../gui/bui_shared.h#L1079)

```c
typedef struct doc_pane doc_pane;
```

A document shown beside the page (gui/bui_pane.c).

---

## Functions

<a id="now_ms"></a>

### `now_ms`

`function` | [gui/bui_shared.h:12](../../gui/bui_shared.h#L12)

```c
uint64_t now_ms(void);
```

**Returns:** `uint64_t`

*Called by:* [`addons_paint`](gui.bui_addons.c.md#addons_paint), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result), [`image_save_png`](gui.bui_events.c.md#image_save_png), [`redraw`](gui.bui_events.c.md#redraw), [`reopen_closed_tab`](gui.bui_events.c.md#reopen_closed_tab), [`save_current_page`](gui.bui_events.c.md#save_current_page), [`save_download`](gui.bui_events.c.md#save_download), [`toggle_reader`](gui.bui_events.c.md#toggle_reader), [`blit_frame_box`](gui.bui_export.c.md#blit_frame_box) and 44 more

---

<a id="apply_theme"></a>

### `apply_theme`

`function` | [gui/bui_shared.h:13](../../gui/bui_shared.h#L13)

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

`function` | [gui/bui_shared.h:14](../../gui/bui_shared.h#L14)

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

`function` | [gui/bui_shared.h:16](../../gui/bui_shared.h#L16)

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

`function` | [gui/bui_shared.h:17](../../gui/bui_shared.h#L17)

```c
char *read_file(const char *path, size_t *out_len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `path` | `char *` |  |  |
| `out_len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`_GNU_SOURCE`](gui.bui_load.c.md#_gnu_source), [`arrives`](gui.bui_tabs.c.md#arrives), [`_POSIX_C_SOURCE`](gui.freedom_view.c.md#_posix_c_source), [`main`](gui.freedom_view.c.md#main), [`parent`](src.freedom.c.md#parent)

---

<a id="read_file_bounded"></a>

### `read_file_bounded`

`function` | [gui/bui_shared.h:18](../../gui/bui_shared.h#L18)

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

*Called by:* [`addons_offer_file`](gui.bui_addons.c.md#addons_offer_file), [`files_form_multipart`](gui.bui_files.c.md#files_form_multipart), [`gui_image_fetch_bg`](gui.bui_load.c.md#gui_image_fetch_bg)

---

<a id="build_file_origin"></a>

### `build_file_origin`

`function` | [gui/bui_shared.h:19](../../gui/bui_shared.h#L19)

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

<a id="sites_start"></a>

### `sites_start`

`function` | [gui/bui_shared.h:20](../../gui/bui_shared.h#L20)

```c
void sites_start(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="sites_move"></a>

### `sites_move`

`function` | [gui/bui_shared.h:21](../../gui/bui_shared.h#L21)

```c
int sites_move(browser_window *w, int seal);
```

the site lists; after the profile is open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `seal` | `int` |  |  |

**Returns:** `int`

---

<a id="build_impersonate_optin"></a>

### `build_impersonate_optin`

`function` | [gui/bui_shared.h:22](../../gui/bui_shared.h#L22)

```c
int build_impersonate_optin(void);
```

files into the profile (1) or back (0): slt_status

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="freedom_write_dir"></a>

### `freedom_write_dir`

`function` | [gui/bui_shared.h:23](../../gui/bui_shared.h#L23)

```c
int freedom_write_dir(char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`http_cache_enable`](gui.browser_ui.c.md#http_cache_enable), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`ui_persisted_prefs`](gui.bui_export.c.md#ui_persisted_prefs), [`ui_persisted_sites`](gui.bui_export.c.md#ui_persisted_sites), [`sites_start`](gui.bui_sites.c.md#sites_start)

---

<a id="aa_commit"></a>

### `aa_commit`

`function` | [gui/bui_shared.h:24](../../gui/bui_shared.h#L24)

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

`function` | [gui/bui_shared.h:25](../../gui/bui_shared.h#L25)

```c
int add_current_host_to_list(browser_window *w, int sel);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |

**Returns:** `int`

---

<a id="host_list_edit"></a>

### `host_list_edit`

`function` | [gui/bui_shared.h:26](../../gui/bui_shared.h#L26)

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

`function` | [gui/bui_shared.h:27](../../gui/bui_shared.h#L27)

```c
void http_cache_enable(browser_window *w, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `on` | `int` |  |  |

---

<a id="clipboard_set"></a>

### `clipboard_set`

`function` | [gui/bui_shared.h:29](../../gui/bui_shared.h#L29)

```c
void clipboard_set(browser_window *w, const char *text);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `text` | `char *` |  |  |

*Called by:* [`field_cut`](gui.bui_field.c.md#field_cut)

---

<a id="clipboard_set_image"></a>

### `clipboard_set_image`

`function` | [gui/bui_shared.h:30](../../gui/bui_shared.h#L30)

```c
void clipboard_set_image(browser_window *w, cairo_surface_t *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `s` | `cairo_surface_t *` |  |  |

---

<a id="save_download"></a>

### `save_download`

`function` | [gui/bui_shared.h:32](../../gui/bui_shared.h#L32)

```c
void save_download(browser_window *w, const char *url, const char *bytes, size_t len, const char *ctype, const char *disp);
```

Writes bytes to ~/Downloads/freedom (0600) under a name made from url and says so.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `bytes` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `ctype` | `char *` |  |  |
| `disp` | `char *` |  |  |

---

<a id="image_save_png"></a>

### `image_save_png`

`function` | [gui/bui_shared.h:33](../../gui/bui_shared.h#L33)

```c
void image_save_png(browser_window *w, cairo_surface_t *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `s` | `cairo_surface_t *` |  |  |

---

<a id="png_encode"></a>

### `png_encode`

`function` | [gui/bui_shared.h:34](../../gui/bui_shared.h#L34)

```c
int png_encode(cairo_surface_t *s, char **out, size_t *len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `cairo_surface_t *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`image_save_png`](gui.bui_events.c.md#image_save_png), [`clipboard_set_image`](gui.bui_keys.c.md#clipboard_set_image)

---

<a id="clipboard_from_page"></a>

### `clipboard_from_page`

`function` | [gui/bui_shared.h:35](../../gui/bui_shared.h#L35)

```c
void clipboard_from_page(browser_window *w, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="textsel_free"></a>

### `textsel_free`

`function` | [gui/bui_shared.h:38](../../gui/bui_shared.h#L38)

```c
void textsel_free(browser_window *w);
```

bui_textsel.c: selecting the page's text (spec/text_select.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clear_doc`](gui.bui_load.c.md#clear_doc)

---

<a id="textsel_clear"></a>

### `textsel_clear`

`function` | [gui/bui_shared.h:39](../../gui/bui_shared.h#L39)

```c
void textsel_clear(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="textsel_all"></a>

### `textsel_all`

`function` | [gui/bui_shared.h:40](../../gui/bui_shared.h#L40)

```c
void textsel_all(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="textsel_press"></a>

### `textsel_press`

`function` | [gui/bui_shared.h:41](../../gui/bui_shared.h#L41)

```c
void textsel_press(browser_window *w, double x, double y, int shift);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `shift` | `int` |  |  |

---

<a id="textsel_cancel_press"></a>

### `textsel_cancel_press`

`function` | [gui/bui_shared.h:42](../../gui/bui_shared.h#L42)

```c
void textsel_cancel_press(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="textsel_motion"></a>

### `textsel_motion`

`function` | [gui/bui_shared.h:43](../../gui/bui_shared.h#L43)

```c
int textsel_motion(browser_window *w, double x, double y);
```

the page prevented its mousedown

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="textsel_release"></a>

### `textsel_release`

`function` | [gui/bui_shared.h:44](../../gui/bui_shared.h#L44)

```c
int textsel_release(browser_window *w);
```

1: a selecting press is down

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="textsel_step"></a>

### `textsel_step`

`function` | [gui/bui_shared.h:45](../../gui/bui_shared.h#L45)

```c
int textsel_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="textsel_over_text"></a>

### `textsel_over_text`

`function` | [gui/bui_shared.h:46](../../gui/bui_shared.h#L46)

```c
int textsel_over_text(browser_window *w, double x, double y);
```

scrolls while dragging outside; ms or -1

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="textsel_sync"></a>

### `textsel_sync`

`function` | [gui/bui_shared.h:47](../../gui/bui_shared.h#L47)

```c
void textsel_sync(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="textsel_text"></a>

### `textsel_text`

`function` `const` | [gui/bui_shared.h:48](../../gui/bui_shared.h#L48)

```c
const char *textsel_text(browser_window *w, size_t *len);
```

before painting a frame

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `char *`

*Called by:* [`clipboard_copy`](gui.bui_keys.c.md#clipboard_copy), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="textsel_paint_frag"></a>

### `textsel_paint_frag`

`function` | [gui/bui_shared.h:49](../../gui/bui_shared.h#L49)

```c
void textsel_paint_frag(cairo_t *cr, const browser_window *w, const rc_frag *f, double fx, double ry, double rh, double gap);
```

what Ctrl+C copies, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `rc_frag *` |  |  |
| `fx` | `double` |  |  |
| `ry` | `double` |  |  |
| `rh` | `double` |  |  |
| `gap` | `double` |  |  |

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="addons_list"></a>

### `addons_list`

`function` | [gui/bui_shared.h:56](../../gui/bui_shared.h#L56)

```c
size_t addons_list(browser_window *w, ext_entry *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `out` | `ext_entry *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="addons_enable"></a>

### `addons_enable`

`function` | [gui/bui_shared.h:57](../../gui/bui_shared.h#L57)

```c
int addons_enable(browser_window *w, const ext_entry *e, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `e` | `ext_entry *` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

---

<a id="addons_offer"></a>

### `addons_offer`

`function` | [gui/bui_shared.h:61](../../gui/bui_shared.h#L61)

```c
int addons_offer(browser_window *w, const char *url, char *bytes, size_t len, const char **why);
```

Takes bytes (malloc'd) and asks the user about the package: 1.

Not one: 0, bytes stay the caller's and *why is a fixed sentence.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `bytes` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="addons_offer_file"></a>

### `addons_offer_file`

`function` | [gui/bui_shared.h:62](../../gui/bui_shared.h#L62)

```c
int addons_offer_file(browser_window *w, const char *path, const char **why);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `path` | `char *` |  |  |
| `why` | `char **` |  |  |

**Returns:** `int`

*Called by:* [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="addons_from_page"></a>

### `addons_from_page`

`function` | [gui/bui_shared.h:63](../../gui/bui_shared.h#L63)

```c
void addons_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);
```

the same, from the disk

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="addons_deliver"></a>

### `addons_deliver`

`function` | [gui/bui_shared.h:64](../../gui/bui_shared.h#L64)

```c
int addons_deliver(browser_window *w, fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Called by:* [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results)

---

<a id="addons_press"></a>

### `addons_press`

`function` | [gui/bui_shared.h:65](../../gui/bui_shared.h#L65)

```c
int addons_press(browser_window *w, double x, double y);
```

1: j was a package it asked for

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="addons_hover"></a>

### `addons_hover`

`function` | [gui/bui_shared.h:66](../../gui/bui_shared.h#L66)

```c
int addons_hover(browser_window *w, double x, double y);
```

1: the press was the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="addons_escape"></a>

### `addons_escape`

`function` | [gui/bui_shared.h:67](../../gui/bui_shared.h#L67)

```c
int addons_escape(browser_window *w);
```

css_cursor, -1 not over the panel

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="addons_step"></a>

### `addons_step`

`function` | [gui/bui_shared.h:68](../../gui/bui_shared.h#L68)

```c
int addons_step(browser_window *w, uint64_t now);
```

1: a panel was open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="addons_arm_wait"></a>

### `addons_arm_wait`

`function` | [gui/bui_shared.h:69](../../gui/bui_shared.h#L69)

```c
int addons_arm_wait(const browser_window *w, uint64_t now);
```

ms until its next step, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="addons_paint"></a>

### `addons_paint`

`function` | [gui/bui_shared.h:70](../../gui/bui_shared.h#L70)

```c
void addons_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="addons_free"></a>

### `addons_free`

`function` | [gui/bui_shared.h:71](../../gui/bui_shared.h#L71)

```c
void addons_free(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="addons_store_state"></a>

### `addons_store_state`

`function` | [gui/bui_shared.h:72](../../gui/bui_shared.h#L72)

```c
int addons_store_state(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`chrome_of`](gui.bui_tabs.c.md#chrome_of)

---

<a id="addons_store_click"></a>

### `addons_store_click`

`function` | [gui/bui_shared.h:73](../../gui/bui_shared.h#L73)

```c
void addons_store_click(browser_window *w);
```

store chip: 0 none, 1 add, 2 remove

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="addon_launch"></a>

### `addon_launch`

`function` | [gui/bui_shared.h:74](../../gui/bui_shared.h#L74)

```c
nt_token *addon_launch(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `nt_token *`

*Called by:* [`addons_store_click`](gui.bui_addons.c.md#addons_store_click)

---

<a id="settings_open"></a>

### `settings_open`

`function` | [gui/bui_shared.h:77](../../gui/bui_shared.h#L77)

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

`function` | [gui/bui_shared.h:78](../../gui/bui_shared.h#L78)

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

<a id="settings_exts_changed"></a>

### `settings_exts_changed`

`function` | [gui/bui_shared.h:79](../../gui/bui_shared.h#L79)

```c
void settings_exts_changed(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`addons_from_page`](gui.bui_addons.c.md#addons_from_page), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click)

---

<a id="settings_paint"></a>

### `settings_paint`

`function` | [gui/bui_shared.h:80](../../gui/bui_shared.h#L80)

```c
void settings_paint(cairo_t *cr, browser_window *w, double top, double h);
```

something was installed, removed or switched

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`panel_paint`](gui.bui_panel.c.md#panel_paint)

---

<a id="settings_press"></a>

### `settings_press`

`function` | [gui/bui_shared.h:81](../../gui/bui_shared.h#L81)

```c
void settings_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`panel_press`](gui.bui_panel.c.md#panel_press)

---

<a id="settings_hover"></a>

### `settings_hover`

`function` | [gui/bui_shared.h:82](../../gui/bui_shared.h#L82)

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

*Called by:* [`panel_hover`](gui.bui_panel.c.md#panel_hover)

---

<a id="settings_key"></a>

### `settings_key`

`function` | [gui/bui_shared.h:83](../../gui/bui_shared.h#L83)

```c
int settings_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

*Called by:* [`panel_key`](gui.bui_panel.c.md#panel_key)

---

<a id="settings_focus_search"></a>

### `settings_focus_search`

`function` | [gui/bui_shared.h:84](../../gui/bui_shared.h#L84)

```c
void settings_focus_search(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`panel_focus_search`](gui.bui_panel.c.md#panel_focus_search)

---

<a id="settings_field"></a>

### `settings_field`

`function` | [gui/bui_shared.h:85](../../gui/bui_shared.h#L85)

```c
tf_field *settings_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`panel_field`](gui.bui_panel.c.md#panel_field)

---

<a id="settings_field_changed"></a>

### `settings_field_changed`

`function` | [gui/bui_shared.h:86](../../gui/bui_shared.h#L86)

```c
void settings_field_changed(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`panel_field_changed`](gui.bui_panel.c.md#panel_field_changed)

---

<a id="marks_refresh"></a>

### `marks_refresh`

`function` | [gui/bui_shared.h:90](../../gui/bui_shared.h#L90)

```c
void marks_refresh(browser_window *w);
```

bui_bookmarks.c: the bookmarks of the profile, their manager and the panel under the star (spec/bookmarks.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="logs_note"></a>

### `logs_note`

`function` `const` | [gui/bui_shared.h:91](../../gui/bui_shared.h#L91)

```c
const char *logs_note(char *out, size_t cap);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `char *`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="bookmarks_forget"></a>

### `bookmarks_forget`

`function` | [gui/bui_shared.h:92](../../gui/bui_shared.h#L92)

```c
int bookmarks_forget(browser_window *w);
```

NULL while the list of certificate logs is recent

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="bookmarks_load"></a>

### `bookmarks_load`

`function` | [gui/bui_shared.h:93](../../gui/bui_shared.h#L93)

```c
void bookmarks_load(browser_window *w);
```

1: they are only on disk now

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`saving`](gui.browser_ui.c.md#saving)

---

<a id="bookmarks_free"></a>

### `bookmarks_free`

`function` | [gui/bui_shared.h:94](../../gui/bui_shared.h#L94)

```c
void bookmarks_free(browser_window *w);
```

once, after the profile

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="bookmarks_open"></a>

### `bookmarks_open`

`function` | [gui/bui_shared.h:95](../../gui/bui_shared.h#L95)

```c
int bookmarks_open(browser_window *w, int history);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `history` | `int` |  |  |

**Returns:** `int`

---

<a id="bookmarks_paint"></a>

### `bookmarks_paint`

`function` | [gui/bui_shared.h:96](../../gui/bui_shared.h#L96)

```c
void bookmarks_paint(cairo_t *cr, browser_window *w, double top, double h);
```

0 ok

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`panel_paint`](gui.bui_panel.c.md#panel_paint)

---

<a id="bookmarks_press"></a>

### `bookmarks_press`

`function` | [gui/bui_shared.h:97](../../gui/bui_shared.h#L97)

```c
void bookmarks_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`panel_press`](gui.bui_panel.c.md#panel_press)

---

<a id="bookmarks_open_background"></a>

### `bookmarks_open_background`

`function` | [gui/bui_shared.h:98](../../gui/bui_shared.h#L98)

```c
int bookmarks_open_background(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="bookmarks_hover"></a>

### `bookmarks_hover`

`function` | [gui/bui_shared.h:99](../../gui/bui_shared.h#L99)

```c
int bookmarks_hover(browser_window *w, double x, double y);
```

1: a link was there

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`panel_hover`](gui.bui_panel.c.md#panel_hover)

---

<a id="bookmarks_key"></a>

### `bookmarks_key`

`function` | [gui/bui_shared.h:100](../../gui/bui_shared.h#L100)

```c
int bookmarks_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

**Returns:** `int`

*Called by:* [`panel_key`](gui.bui_panel.c.md#panel_key)

---

<a id="bookmarks_focus_search"></a>

### `bookmarks_focus_search`

`function` | [gui/bui_shared.h:101](../../gui/bui_shared.h#L101)

```c
void bookmarks_focus_search(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`panel_focus_search`](gui.bui_panel.c.md#panel_focus_search)

---

<a id="bookmarks_field"></a>

### `bookmarks_field`

`function` | [gui/bui_shared.h:102](../../gui/bui_shared.h#L102)

```c
tf_field *bookmarks_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`panel_field`](gui.bui_panel.c.md#panel_field)

---

<a id="bookmarks_field_changed"></a>

### `bookmarks_field_changed`

`function` | [gui/bui_shared.h:103](../../gui/bui_shared.h#L103)

```c
void bookmarks_field_changed(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`panel_field_changed`](gui.bui_panel.c.md#panel_field_changed)

---

<a id="star_shown"></a>

### `star_shown`

`function` | [gui/bui_shared.h:104](../../gui/bui_shared.h#L104)

```c
int star_shown(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_hidden`](gui.bui_fullscreen.c.md#chrome_hidden), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open), [`panel_field`](gui.bui_panel.c.md#panel_field), [`panel_field_changed`](gui.bui_panel.c.md#panel_field_changed)

---

<a id="star_open"></a>

### `star_open`

`function` | [gui/bui_shared.h:105](../../gui/bui_shared.h#L105)

```c
void star_open(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="star_close"></a>

### `star_close`

`function` | [gui/bui_shared.h:106](../../gui/bui_shared.h#L106)

```c
void star_close(browser_window *w);
```

keeps the page and offers its details

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="star_press"></a>

### `star_press`

`function` | [gui/bui_shared.h:107](../../gui/bui_shared.h#L107)

```c
int star_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="star_hover"></a>

### `star_hover`

`function` | [gui/bui_shared.h:108](../../gui/bui_shared.h#L108)

```c
int star_hover(browser_window *w, double x, double y);
```

1: the press was the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="star_key"></a>

### `star_key`

`function` | [gui/bui_shared.h:109](../../gui/bui_shared.h#L109)

```c
int star_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
```

css_cursor, -1 not over the panel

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

<a id="star_paint"></a>

### `star_paint`

`function` | [gui/bui_shared.h:110](../../gui/bui_shared.h#L110)

```c
void star_paint(cairo_t *cr, browser_window *w);
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="star_field"></a>

### `star_field`

`function` | [gui/bui_shared.h:111](../../gui/bui_shared.h#L111)

```c
tf_field *star_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`panel_field`](gui.bui_panel.c.md#panel_field)

---

<a id="star_field_changed"></a>

### `star_field_changed`

`function` | [gui/bui_shared.h:112](../../gui/bui_shared.h#L112)

```c
void star_field_changed(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`panel_field_changed`](gui.bui_panel.c.md#panel_field_changed)

---

<a id="unlock_run"></a>

### `unlock_run`

`function` | [gui/bui_shared.h:116](../../gui/bui_shared.h#L116)

```c
int unlock_run(browser_window *w, const char *dir);
```

bui_unlock.c: the master password, before anything else (spec/profile.md 6). unlock_run returns 1 when w->profile is open, 0 when the user goes on without it or quits (w->running is then 0).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `dir` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="unlock_paint"></a>

### `unlock_paint`

`function` | [gui/bui_shared.h:117](../../gui/bui_shared.h#L117)

```c
void unlock_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="unlock_press"></a>

### `unlock_press`

`function` | [gui/bui_shared.h:118](../../gui/bui_shared.h#L118)

```c
void unlock_press(browser_window *w, uint32_t serial);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `serial` | `uint32_t` |  |  |

---

<a id="unlock_hover"></a>

### `unlock_hover`

`function` | [gui/bui_shared.h:119](../../gui/bui_shared.h#L119)

```c
void unlock_hover(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="unlock_key"></a>

### `unlock_key`

`function` | [gui/bui_shared.h:120](../../gui/bui_shared.h#L120)

```c
void unlock_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |
| `ctrl` | `int` |  |  |

---

<a id="unlock_field"></a>

### `unlock_field`

`function` | [gui/bui_shared.h:121](../../gui/bui_shared.h#L121)

```c
tf_field *unlock_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`panel_field`](gui.bui_panel.c.md#panel_field)

---

<a id="key_repeat_stop"></a>

### `key_repeat_stop`

`function` | [gui/bui_shared.h:122](../../gui/bui_shared.h#L122)

```c
void key_repeat_stop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="lock_now"></a>

### `lock_now`

`function` | [gui/bui_shared.h:123](../../gui/bui_shared.h#L123)

```c
void lock_now(browser_window *w);
```

bui_keys.c

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="lock_used"></a>

### `lock_used`

`function` | [gui/bui_shared.h:124](../../gui/bui_shared.h#L124)

```c
int lock_used(browser_window *w);
```

covers the window; without a master password, offers to set one

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="lock_step"></a>

### `lock_step`

`function` | [gui/bui_shared.h:125](../../gui/bui_shared.h#L125)

```c
int lock_step(browser_window *w);
```

the user did something: 1 = it came too late, and is not to be handled

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="panel_measure"></a>

### `panel_measure`

`function` | [gui/bui_shared.h:134](../../gui/bui_shared.h#L134)

```c
double panel_measure(void *ctx, const char *s, size_t n, stp_font f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `s` | `char *` |  |  |
| `n` | `size_t` |  |  |
| `f` | `stp_font` |  |  |

**Returns:** `double`

---

<a id="panel_focus"></a>

### `panel_focus`

`function` | [gui/bui_shared.h:135](../../gui/bui_shared.h#L135)

```c
void panel_focus(panel_ui *p, int act, int arg, int ring);
```

stp_measure; ctx is the cairo_t

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `panel_ui *` |  |  |
| `act` | `int` |  |  |
| `arg` | `int` |  |  |
| `ring` | `int` |  |  |

*Called by:* [`bookmarks_focus_search`](gui.bui_bookmarks.c.md#bookmarks_focus_search), [`bookmarks_press`](gui.bui_bookmarks.c.md#bookmarks_press), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`star_press`](gui.bui_bookmarks.c.md#star_press), [`settings_focus_search`](gui.bui_settings.c.md#settings_focus_search), [`settings_key`](gui.bui_settings.c.md#settings_key), [`settings_open`](gui.bui_settings.c.md#settings_open), [`settings_press`](gui.bui_settings.c.md#settings_press), [`unlock_key`](gui.bui_unlock.c.md#unlock_key)

---

<a id="panel_caret"></a>

### `panel_caret`

`function` | [gui/bui_shared.h:136](../../gui/bui_shared.h#L136)

```c
void panel_caret(browser_window *w, panel_ui *p, const stp_item *it, double x);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `it` | `stp_item *` |  |  |
| `x` | `double` |  |  |

*Called by:* [`bookmarks_press`](gui.bui_bookmarks.c.md#bookmarks_press), [`star_press`](gui.bui_bookmarks.c.md#star_press), [`settings_press`](gui.bui_settings.c.md#settings_press), [`unlock_press`](gui.bui_unlock.c.md#unlock_press)

---

<a id="panel_point"></a>

### `panel_point`

`function` | [gui/bui_shared.h:137](../../gui/bui_shared.h#L137)

```c
int panel_point(browser_window *w, panel_ui *p, const stp_item *it);
```

a press on a field

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `it` | `stp_item *` |  |  |

**Returns:** `int`

*Called by:* [`bookmarks_hover`](gui.bui_bookmarks.c.md#bookmarks_hover), [`star_hover`](gui.bui_bookmarks.c.md#star_hover), [`settings_hover`](gui.bui_settings.c.md#settings_hover), [`unlock_hover`](gui.bui_unlock.c.md#unlock_hover)

---

<a id="panel_edit"></a>

### `panel_edit`

`function` | [gui/bui_shared.h:138](../../gui/bui_shared.h#L138)

```c
int panel_edit(tf_field *f, xkb_keysym_t sym, const char *utf8, int n);
```

it may be NULL; returns the css_cursor

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tf_field *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

*Called by:* [`bookmarks_key`](gui.bui_bookmarks.c.md#bookmarks_key), [`star_key`](gui.bui_bookmarks.c.md#star_key), [`settings_key`](gui.bui_settings.c.md#settings_key), [`unlock_key`](gui.bui_unlock.c.md#unlock_key)

---

<a id="panel_reveal"></a>

### `panel_reveal`

`function` | [gui/bui_shared.h:139](../../gui/bui_shared.h#L139)

```c
void panel_reveal(browser_window *w, const panel_ui *p, const stp_layout *l);
```

0 not a key of a field, 1 caret, 2 text

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |

*Called by:* [`bookmarks_key`](gui.bui_bookmarks.c.md#bookmarks_key), [`settings_key`](gui.bui_settings.c.md#settings_key)

---

<a id="panel_items"></a>

### `panel_items`

`function` | [gui/bui_shared.h:140](../../gui/bui_shared.h#L140)

```c
void panel_items(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l);
```

scrolls to the focus

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |

*Called by:* [`star_paint`](gui.bui_bookmarks.c.md#star_paint), [`unlock_paint`](gui.bui_unlock.c.md#unlock_paint)

---

<a id="panel_page"></a>

### `panel_page`

`function` | [gui/bui_shared.h:141](../../gui/bui_shared.h#L141)

```c
void panel_page(cairo_t *cr, const browser_window *w, const panel_ui *p, const stp_layout *l, double top, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `p` | `panel_ui *` |  |  |
| `l` | `stp_layout *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

*Called by:* [`bookmarks_paint`](gui.bui_bookmarks.c.md#bookmarks_paint), [`settings_paint`](gui.bui_settings.c.md#settings_paint)

---

<a id="panel_shown"></a>

### `panel_shown`

`function` | [gui/bui_shared.h:143](../../gui/bui_shared.h#L143)

```c
int panel_shown(const browser_window *w);
```

The panel of the tab on screen; panel_field also answers for the star panel.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`inspect_pick_mode`](gui.bui_inspect.c.md#inspect_pick_mode), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="panel_paint"></a>

### `panel_paint`

`function` | [gui/bui_shared.h:144](../../gui/bui_shared.h#L144)

```c
void panel_paint(cairo_t *cr, browser_window *w, double top, double h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

---

<a id="panel_press"></a>

### `panel_press`

`function` | [gui/bui_shared.h:145](../../gui/bui_shared.h#L145)

```c
void panel_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="panel_hover"></a>

### `panel_hover`

`function` | [gui/bui_shared.h:146](../../gui/bui_shared.h#L146)

```c
int panel_hover(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="panel_key"></a>

### `panel_key`

`function` | [gui/bui_shared.h:147](../../gui/bui_shared.h#L147)

```c
int panel_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl);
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

<a id="panel_focus_search"></a>

### `panel_focus_search`

`function` | [gui/bui_shared.h:148](../../gui/bui_shared.h#L148)

```c
void panel_focus_search(browser_window *w);
```

1 = used

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="panel_field"></a>

### `panel_field`

`function` | [gui/bui_shared.h:149](../../gui/bui_shared.h#L149)

```c
tf_field *panel_field(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `tf_field *`

*Called by:* [`field_key`](gui.bui_field.c.md#field_key), [`clipboard_copy`](gui.bui_keys.c.md#clipboard_copy), [`clipboard_cut`](gui.bui_keys.c.md#clipboard_cut)

---

<a id="panel_field_changed"></a>

### `panel_field_changed`

`function` | [gui/bui_shared.h:150](../../gui/bui_shared.h#L150)

```c
void panel_field_changed(browser_window *w);
```

the field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="load_favorites"></a>

### `load_favorites`

`function` | [gui/bui_shared.h:152](../../gui/bui_shared.h#L152)

```c
void load_favorites(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="omni_refresh"></a>

### `omni_refresh`

`function` | [gui/bui_shared.h:153](../../gui/bui_shared.h#L153)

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

`function` | [gui/bui_shared.h:154](../../gui/bui_shared.h#L154)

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

`function` | [gui/bui_shared.h:155](../../gui/bui_shared.h#L155)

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

`function` | [gui/bui_shared.h:156](../../gui/bui_shared.h#L156)

```c
int bookmark_star_state(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open), [`chrome_hot_at`](gui.bui_tabs.c.md#chrome_hot_at)

---

<a id="page_listable_host"></a>

### `page_listable_host`

`function` | [gui/bui_shared.h:158](../../gui/bui_shared.h#L158)

```c
int page_listable_host(const browser_window *w, char *host, size_t cap);
```

The host of the page when the site lists accept it; 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_act`](gui.bui_events.c.md#site_panel_act), [`site_panel_now`](gui.bui_events.c.md#site_panel_now)

---

<a id="site_trusted"></a>

### `site_trusted`

`function` | [gui/bui_shared.h:159](../../gui/bui_shared.h#L159)

```c
int site_trusted(const browser_window *w, const char *host);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now)

---

<a id="site_trust"></a>

### `site_trust`

`function` | [gui/bui_shared.h:162](../../gui/bui_shared.h#L162)

```c
int site_trust(browser_window *w, const char *host, int on);
```

Puts host on both lists, or takes it off both, and says so in the status line.

Both or neither: 0 and nothing changed when a list cannot be written.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `host` | `char *` |  |  |
| `on` | `int` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_act`](gui.bui_events.c.md#site_panel_act)

---

<a id="host_list_ensure"></a>

### `host_list_ensure`

`function` | [gui/bui_shared.h:163](../../gui/bui_shared.h#L163)

```c
int host_list_ensure(browser_window *w, int sel, const char *host, int *added);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sel` | `int` |  |  |
| `host` | `char *` |  |  |
| `added` | `int *` |  |  |

**Returns:** `int`

---

<a id="init_net_config"></a>

### `init_net_config`

`function` | [gui/bui_shared.h:164](../../gui/bui_shared.h#L164)

```c
void init_net_config(browser_window *w);
```

0: it is on the list

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="is_https_url"></a>

### `is_https_url`

`function` | [gui/bui_shared.h:165](../../gui/bui_shared.h#L165)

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

`function` | [gui/bui_shared.h:166](../../gui/bui_shared.h#L166)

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

`function` | [gui/bui_shared.h:167](../../gui/bui_shared.h#L167)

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

`function` | [gui/bui_shared.h:169](../../gui/bui_shared.h#L169)

```c
void toggle_fullscreen(browser_window *w, int video);
```

bui_fullscreen.c (spec/fullscreen.md)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `video` | `int` |  |  |

---

<a id="fullscreen_escape"></a>

### `fullscreen_escape`

`function` | [gui/bui_shared.h:170](../../gui/bui_shared.h#L170)

```c
int fullscreen_escape(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="fullscreen_from_page"></a>

### `fullscreen_from_page`

`function` | [gui/bui_shared.h:171](../../gui/bui_shared.h#L171)

```c
void fullscreen_from_page(browser_window *w, uint32_t uid, const char *url, const tab_page *page);
```

1: Esc was for the window

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `url` | `char *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="fullscreen_configured"></a>

### `fullscreen_configured`

`function` | [gui/bui_shared.h:172](../../gui/bui_shared.h#L172)

```c
void fullscreen_configured(browser_window *w, int width, int height, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `width` | `int` |  |  |
| `height` | `int` |  |  |
| `on` | `int` |  |  |

---

<a id="fullscreen_step"></a>

### `fullscreen_step`

`function` | [gui/bui_shared.h:173](../../gui/bui_shared.h#L173)

```c
int fullscreen_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="viewport_step"></a>

### `viewport_step`

`function` | [gui/bui_shared.h:174](../../gui/bui_shared.h#L174)

```c
int viewport_step(browser_window *w);
```

ms until it wants to run again, -1 = no

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="fullscreen_pointer"></a>

### `fullscreen_pointer`

`function` | [gui/bui_shared.h:175](../../gui/bui_shared.h#L175)

```c
void fullscreen_pointer(browser_window *w);
```

tells the page its window's size; same answer

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="chrome_hidden"></a>

### `chrome_hidden`

`function` | [gui/bui_shared.h:176](../../gui/bui_shared.h#L176)

```c
int chrome_hidden(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_of`](gui.bui_tabs.c.md#chrome_of), [`toolbar_top`](gui.bui_tabs.c.md#toolbar_top)

---

<a id="input_is_editable"></a>

### `input_is_editable`

`function` | [gui/bui_shared.h:177](../../gui/bui_shared.h#L177)

```c
int input_is_editable(int input_type);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `input_type` | `int` |  |  |

**Returns:** `int`

*Called by:* [`form_fields`](gui.bui_events.c.md#form_fields), [`field_focused`](gui.bui_field.c.md#field_focused), [`doc_hit_at`](gui.bui_hit.c.md#doc_hit_at), [`focus_follow_page`](gui.bui_nav.c.md#focus_follow_page), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="free_images"></a>

### `free_images`

`function` | [gui/bui_shared.h:178](../../gui/bui_shared.h#L178)

```c
void free_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`origin`](gui.bui_export.c.md#origin)

---

<a id="find_image"></a>

### `find_image`

`function` `const` | [gui/bui_shared.h:179](../../gui/bui_shared.h#L179)

```c
const ui_image *find_image(const browser_window *w, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |

**Returns:** `ui_image *`

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box), [`frame_view_size`](gui.bui_export.c.md#frame_view_size), [`refresh_canvas_slots`](gui.bui_export.c.md#refresh_canvas_slots), [`repaint_frames_of`](gui.bui_export.c.md#repaint_frames_of), [`image_display_size`](gui.bui_load.c.md#image_display_size), [`paint_video_row`](gui.bui_media.c.md#paint_video_row), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`video_display_size`](gui.bui_mse.c.md#video_display_size), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="free_bg_images"></a>

### `free_bg_images`

`function` | [gui/bui_shared.h:180](../../gui/bui_shared.h#L180)

```c
void free_bg_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`origin`](gui.bui_export.c.md#origin), [`clear_doc`](gui.bui_load.c.md#clear_doc)

---

<a id="find_bg_image"></a>

### `find_bg_image`

`function` `const` | [gui/bui_shared.h:181](../../gui/bui_shared.h#L181)

```c
const ui_bg_image *find_bg_image(const browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

**Returns:** `ui_bg_image *`

*Called by:* [`limits`](gui.bui_stack.c.md#limits), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="repl_edges_x"></a>

### `repl_edges_x`

`function` | [gui/bui_shared.h:183](../../gui/bui_shared.h#L183)

```c
double repl_edges_x(const repl_edges *e);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `e` | `repl_edges *` |  |  |

**Returns:** `double`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`row`](gui.bui_items.c.md#row), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`video_row_rect`](gui.bui_mse.c.md#video_row_rect)

---

<a id="repl_edges_y"></a>

### `repl_edges_y`

`function` | [gui/bui_shared.h:184](../../gui/bui_shared.h#L184)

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

`function` | [gui/bui_shared.h:185](../../gui/bui_shared.h#L185)

```c
void set_packed_rgba(cairo_t *cr, int col);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `col` | `int` |  |  |

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`files_paint`](gui.bui_files.c.md#files_paint)

---

<a id="paint_replaced_frame"></a>

### `paint_replaced_frame`

`function` | [gui/bui_shared.h:186](../../gui/bui_shared.h#L186)

```c
void paint_replaced_frame(cairo_t *cr, const browser_window *w, const rd_block *b, const repl_edges *e, double x, double y, double cw, double ch);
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

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`paint_svg_box`](gui.bui_replaced.c.md#paint_svg_box)

---

<a id="repl_picture_clip"></a>

### `repl_picture_clip`

`function` | [gui/bui_shared.h:188](../../gui/bui_shared.h#L188)

```c
void repl_picture_clip(cairo_t *cr, const rd_doc *doc, const rd_block *b, const repl_edges *e, double x, double y, double cw, double ch);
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

<a id="image_min_width"></a>

### `image_min_width`

`function` | [gui/bui_shared.h:190](../../gui/bui_shared.h#L190)

```c
double image_min_width(const rd_doc *doc, const rd_block *blk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `blk` | `rd_block *` |  |  |

**Returns:** `double`

*Called by:* [`row`](gui.bui_items.c.md#row)

---

<a id="image_display_size"></a>

### `image_display_size`

`function` | [gui/bui_shared.h:191](../../gui/bui_shared.h#L191)

```c
int image_display_size(const browser_window *w, const rd_block *blk, double box_w, double *dw, double *dh);
```

its own min-width in px, 0 none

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

`function` | [gui/bui_shared.h:193](../../gui/bui_shared.h#L193)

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

`function` | [gui/bui_shared.h:194](../../gui/bui_shared.h#L194)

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

`function` | [gui/bui_shared.h:195](../../gui/bui_shared.h#L195)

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

`function` | [gui/bui_shared.h:197](../../gui/bui_shared.h#L197)

```c
void rebuild_inputs(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`pane_set`](gui.bui_pane.c.md#pane_set)

---

<a id="refresh_inputs"></a>

### `refresh_inputs`

`function` | [gui/bui_shared.h:198](../../gui/bui_shared.h#L198)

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

`function` | [gui/bui_shared.h:199](../../gui/bui_shared.h#L199)

```c
ui_input_state *find_input_state(browser_window *w, const rd_block *blk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `blk` | `rd_block *` |  |  |

**Returns:** `ui_input_state *`

*Called by:* [`form_fields`](gui.bui_events.c.md#form_fields), [`toggle_choice`](gui.bui_events.c.md#toggle_choice), [`field_paint`](gui.bui_field.c.md#field_paint), [`field_wheel`](gui.bui_field.c.md#field_wheel)

---

<a id="key_sym_to_js_key"></a>

### `key_sym_to_js_key`

`function` `const` | [gui/bui_shared.h:200](../../gui/bui_shared.h#L200)

```c
const char *key_sym_to_js_key(xkb_keysym_t sym);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `char *`

*Called by:* [`field_key`](gui.bui_field.c.md#field_key)

---

<a id="key_sym_to_keycode"></a>

### `key_sym_to_keycode`

`function` | [gui/bui_shared.h:201](../../gui/bui_shared.h#L201)

```c
int key_sym_to_keycode(xkb_keysym_t sym);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

*Called by:* [`field_key`](gui.bui_field.c.md#field_key)

---

<a id="set_fg_packed"></a>

### `set_fg_packed`

`function` | [gui/bui_shared.h:203](../../gui/bui_shared.h#L203)

```c
void set_fg_packed(cairo_t *cr, int fg);
```

bui_field (spec/textfield.md 4)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `fg` | `int` |  |  |

---

<a id="field_state_free"></a>

### `field_state_free`

`function` | [gui/bui_shared.h:204](../../gui/bui_shared.h#L204)

```c
void field_state_free(ui_input_state *st);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |

---

<a id="field_states_free"></a>

### `field_states_free`

`function` | [gui/bui_shared.h:205](../../gui/bui_shared.h#L205)

```c
void field_states_free(ui_input_state *st, size_t n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |
| `n` | `size_t` |  |  |

*Called by:* [`refresh_inputs`](gui.bui_load.c.md#refresh_inputs), [`tab_ctx_release`](gui.bui_tabs.c.md#tab_ctx_release)

---

<a id="field_focused"></a>

### `field_focused`

`function` | [gui/bui_shared.h:206](../../gui/bui_shared.h#L206)

```c
ui_input_state *field_focused(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `ui_input_state *`

*Called by:* [`clipboard_copy`](gui.bui_keys.c.md#clipboard_copy)

---

<a id="field_paint"></a>

### `field_paint`

`function` | [gui/bui_shared.h:207](../../gui/bui_shared.h#L207)

```c
void field_paint(cairo_t *cr, browser_window *w, const rd_block *b, int focused, int author_face, field_box f);
```

the text field that has the keyboard, or NULL

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `focused` | `int` |  |  |
| `author_face` | `int` |  |  |
| `f` | `field_box` |  |  |

---

<a id="field_paste"></a>

### `field_paste`

`function` | [gui/bui_shared.h:208](../../gui/bui_shared.h#L208)

```c
int field_paste(browser_window *w, const char *text, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

---

<a id="field_selected"></a>

### `field_selected`

`function` | [gui/bui_shared.h:209](../../gui/bui_shared.h#L209)

```c
char *field_selected(const browser_window *w);
```

1: a field took it

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `char *`

*Called by:* [`clipboard_copy`](gui.bui_keys.c.md#clipboard_copy), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="field_cut"></a>

### `field_cut`

`function` | [gui/bui_shared.h:210](../../gui/bui_shared.h#L210)

```c
void field_cut(browser_window *w);
```

malloc'd, NULL without a selection

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clipboard_cut`](gui.bui_keys.c.md#clipboard_cut)

---

<a id="field_select_all"></a>

### `field_select_all`

`function` | [gui/bui_shared.h:211](../../gui/bui_shared.h#L211)

```c
void field_select_all(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="field_key"></a>

### `field_key`

`function` | [gui/bui_shared.h:212](../../gui/bui_shared.h#L212)

```c
int field_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);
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

**Returns:** `int`

---

<a id="field_press"></a>

### `field_press`

`function` | [gui/bui_shared.h:213](../../gui/bui_shared.h#L213)

```c
void field_press(browser_window *w, double x, double y, int shift);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `shift` | `int` |  |  |

---

<a id="field_motion"></a>

### `field_motion`

`function` | [gui/bui_shared.h:214](../../gui/bui_shared.h#L214)

```c
int field_motion(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="field_release"></a>

### `field_release`

`function` | [gui/bui_shared.h:215](../../gui/bui_shared.h#L215)

```c
void field_release(browser_window *w);
```

1 while a press selects

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="field_wheel"></a>

### `field_wheel`

`function` | [gui/bui_shared.h:216](../../gui/bui_shared.h#L216)

```c
int field_wheel(browser_window *w, double x, double y, double dy);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `dy` | `double` |  |  |

**Returns:** `int`

---

<a id="dispatch_key"></a>

### `dispatch_key`

`function` | [gui/bui_shared.h:217](../../gui/bui_shared.h#L217)

```c
void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text);
```

1: the field scrolled

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `nid` | `dom_node_id` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `text` | `char *` |  |  |

---

<a id="set_doc"></a>

### `set_doc`

`function` | [gui/bui_shared.h:218](../../gui/bui_shared.h#L218)

```c
void set_doc(browser_window *w, rd_doc *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `d` | `rd_doc *` |  |  |

*Called by:* [`apply_click_result`](gui.bui_nav.c.md#apply_click_result), [`pane_set`](gui.bui_pane.c.md#pane_set), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`tab_restore`](gui.bui_tabs.c.md#tab_restore)

---

<a id="clear_doc"></a>

### `clear_doc`

`function` | [gui/bui_shared.h:219](../../gui/bui_shared.h#L219)

```c
void clear_doc(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`render_current_ex`](gui.bui_fetch.c.md#render_current_ex), [`show_fetch_error`](gui.bui_fetch.c.md#show_fetch_error), [`GET`](gui.bui_nav.c.md#get), [`pane_free`](gui.bui_pane.c.md#pane_free), [`pane_set`](gui.bui_pane.c.md#pane_set), [`_GNU_SOURCE`](gui.bui_tabs.c.md#_gnu_source), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="load_requests_reset"></a>

### `load_requests_reset`

`function` | [gui/bui_shared.h:220](../../gui/bui_shared.h#L220)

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

`function` | [gui/bui_shared.h:221](../../gui/bui_shared.h#L221)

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

`function` | [gui/bui_shared.h:222](../../gui/bui_shared.h#L222)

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

`function` | [gui/bui_shared.h:223](../../gui/bui_shared.h#L223)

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

`function` | [gui/bui_shared.h:224](../../gui/bui_shared.h#L224)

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

`function` | [gui/bui_shared.h:226](../../gui/bui_shared.h#L226)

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

`function` | [gui/bui_shared.h:234](../../gui/bui_shared.h#L234)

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

`function` | [gui/bui_shared.h:235](../../gui/bui_shared.h#L235)

```c
int page_host_allowlisted(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`wc_derive`](gui.bui_fetch.c.md#wc_derive)

---

<a id="apply_operator_override"></a>

### `apply_operator_override`

`function` | [gui/bui_shared.h:237](../../gui/bui_shared.h#L237)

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

`function` | [gui/bui_shared.h:239](../../gui/bui_shared.h#L239)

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

`function` | [gui/bui_shared.h:240](../../gui/bui_shared.h#L240)

```c
void net_ctx_unlock(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="gui_ext_fetch"></a>

### `gui_ext_fetch`

`function` | [gui/bui_shared.h:241](../../gui/bui_shared.h#L241)

```c
int gui_ext_fetch(void *vw, const char *page, int (*stop)(void *), void *stop_ctx, const char *method, const char *url, const char *body, size_t body_len, int *out_status, char **out_body, size_t *out
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `vw` | `void *` |  |  |
| `page` | `char *` |  |  |
| `void` | `int (*stop)( *)` |  |  |
| `stop_ctx` | `void *` |  |  |
| `method` | `char *` |  |  |
| `url` | `char *` |  |  |
| `body` | `char *` |  |  |
| `body_len` | `size_t` |  |  |
| `out_status` | `int *` |  |  |
| `out_body` | `char **` |  |  |
| `out` | `size_t *` |  |  |

**Returns:** `int`

---

<a id="gui_subresource_fetch"></a>

### `gui_subresource_fetch`

`function` | [gui/bui_shared.h:244](../../gui/bui_shared.h#L244)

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

`function` | [gui/bui_shared.h:248](../../gui/bui_shared.h#L248)

```c
void gui_net_ctx_free(void *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `void *` |  |  |

*Called by:* [`fetch_job_free`](gui.bui_fetch.c.md#fetch_job_free)

---

<a id="gui_net_ctx_new"></a>

### `gui_net_ctx_new`

`function` | [gui/bui_shared.h:249](../../gui/bui_shared.h#L249)

```c
gui_net_ctx *gui_net_ctx_new(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `gui_net_ctx *`

*Called by:* [`fonts_grow`](gui.bui_fetch.c.md#fonts_grow), [`panel_launch`](gui.bui_fetch.c.md#panel_launch)

---

<a id="gui_net_ctx_retire"></a>

### `gui_net_ctx_retire`

`function` | [gui/bui_shared.h:250](../../gui/bui_shared.h#L250)

```c
void gui_net_ctx_retire(gui_net_ctx *c);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `c` | `gui_net_ctx *` |  |  |

*Called by:* [`gui_load_free`](gui.bui_fetch.c.md#gui_load_free)

---

<a id="gui_async_fetch"></a>

### `gui_async_fetch`

`function` | [gui/bui_shared.h:251](../../gui/bui_shared.h#L251)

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

`function` | [gui/bui_shared.h:255](../../gui/bui_shared.h#L255)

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

`function` | [gui/bui_shared.h:259](../../gui/bui_shared.h#L259)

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

<a id="ext_gate_set"></a>

### `ext_gate_set`

`function` | [gui/bui_shared.h:273](../../gui/bui_shared.h#L273)

```c
void ext_gate_set(xh_group *g);
```

The current backgrounds (NULL none); returns when no network thread is inside the previous ones.

On the window's thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `xh_group *` |  |  |

*Called by:* [`ext_bg_start`](gui.bui_ext.c.md#ext_bg_start), [`ext_bg_stop`](gui.bui_ext.c.md#ext_bg_stop)

---

<a id="ext_request_done"></a>

### `ext_request_done`

`function` | [gui/bui_shared.h:277](../../gui/bui_shared.h#L277)

```c
void ext_request_done(ext_req *q, int status);
```

Tells them how it ended: the HTTP status, or 0 when it failed.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `q` | `ext_req *` |  |  |
| `status` | `int` |  |  |

*Called by:* [`SUB_REDIRECT`](gui.bui_load.c.md#sub_redirect)

---

<a id="ext_request_headers"></a>

### `ext_request_headers`

`function` | [gui/bui_shared.h:299](../../gui/bui_shared.h#L299)

```c
size_t ext_request_headers(void *ctx, const char *url, const char *method, const char *lines, char *out, size_t cap);
```

sf_config.hdr_cb: modifyHeaders rules, then onBeforeSendHeaders.

On the transfer's thread, each hop.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `url` | `char *` |  |  |
| `method` | `char *` |  |  |
| `lines` | `char *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `size_t`

---

<a id="storage_forget_note"></a>

### `storage_forget_note`

`function` | [gui/bui_shared.h:303](../../gui/bui_shared.h#L303)

```c
void storage_forget_note(char **list, const char *url, const char *headers);
```

Adds the origin of url to *list (owned, one a line) when headers empty its storage (spec/cookie.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char **` |  |  |
| `url` | `char *` |  |  |
| `headers` | `char *` |  |  |

---

<a id="ext_hop"></a>

### `ext_hop`

`function` | [gui/bui_shared.h:304](../../gui/bui_shared.h#L304)

```c
int ext_hop(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `from` | `char *` |  |  |
| `to` | `char *` |  |  |
| `method` | `char *` |  |  |
| `code` | `long` |  |  |
| `headers` | `char *` |  |  |

**Returns:** `int`

---

<a id="net_host_refused"></a>

### `net_host_refused`

`function` | [gui/bui_shared.h:306](../../gui/bui_shared.h#L306)

```c
int net_host_refused(browser_window *w, const int *alive, const char *url, int page_trusted);
```

1 when the user's block list refuses url (see ext_hdr_ask), or the asker is gone.

Any thread.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `alive` | `int *` |  |  |
| `url` | `char *` |  |  |
| `page_trusted` | `int` |  |  |

**Returns:** `int`

*Called by:* [`ext_hop`](gui.bui_webreq.c.md#ext_hop)

---

<a id="ext_request_file"></a>

### `ext_request_file`

`function` | [gui/bui_shared.h:311](../../gui/bui_shared.h#L311)

```c
char *ext_request_file(const wxs_store *wx, uint16_t ext, const char *url, size_t *len, const char **mime);
```

The file of ext's OWN package a redirect names, malloc'd; NULL for any other address.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wx` | `wxs_store *` |  |  |
| `ext` | `uint16_t` |  |  |
| `url` | `char *` |  |  |
| `len` | `size_t *` |  |  |
| `mime` | `char **` |  |  |

**Returns:** `char *`

*Called by:* [`SUB_REDIRECT`](gui.bui_load.c.md#sub_redirect)

---

<a id="prepare_fetch"></a>

### `prepare_fetch`

`function` | [gui/bui_shared.h:313](../../gui/bui_shared.h#L313)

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

*Called by:* [`addon_launch`](gui.bui_fetch.c.md#addon_launch), [`save_url_as`](gui.bui_fetch.c.md#save_url_as), [`GET`](gui.bui_nav.c.md#get), [`arrives`](gui.bui_tabs.c.md#arrives)

---

<a id="fetch_job_free"></a>

### `fetch_job_free`

`function` | [gui/bui_shared.h:315](../../gui/bui_shared.h#L315)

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

`function` | [gui/bui_shared.h:316](../../gui/bui_shared.h#L316)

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

`function` | [gui/bui_shared.h:317](../../gui/bui_shared.h#L317)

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

`function` | [gui/bui_shared.h:320](../../gui/bui_shared.h#L320)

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

`function` | [gui/bui_shared.h:321](../../gui/bui_shared.h#L321)

```c
int is_frame_href(const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box), [`frame_href_abs`](gui.bui_export.c.md#frame_href_abs), [`frame_href_token`](gui.bui_export.c.md#frame_href_token), [`repaint_frames_of`](gui.bui_export.c.md#repaint_frames_of), [`video_at_point`](gui.bui_hit.c.md#video_at_point)

---

<a id="is_canvas_href"></a>

### `is_canvas_href`

`function` | [gui/bui_shared.h:322](../../gui/bui_shared.h#L322)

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

`function` | [gui/bui_shared.h:323](../../gui/bui_shared.h#L323)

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

`function` | [gui/bui_shared.h:324](../../gui/bui_shared.h#L324)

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

`function` | [gui/bui_shared.h:325](../../gui/bui_shared.h#L325)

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

*Called by:* [`origin`](gui.bui_export.c.md#origin), [`pane_set`](gui.bui_pane.c.md#pane_set)

---

<a id="load_bg_images"></a>

### `load_bg_images`

`function` | [gui/bui_shared.h:327](../../gui/bui_shared.h#L327)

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

*Called by:* [`origin`](gui.bui_export.c.md#origin), [`pane_set`](gui.bui_pane.c.md#pane_set)

---

<a id="page_js_host_allowlisted"></a>

### `page_js_host_allowlisted`

`function` | [gui/bui_shared.h:329](../../gui/bui_shared.h#L329)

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

`function` | [gui/bui_shared.h:330](../../gui/bui_shared.h#L330)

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

`function` | [gui/bui_shared.h:331](../../gui/bui_shared.h#L331)

```c
int page_trusted(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`site_panel_now`](gui.bui_events.c.md#site_panel_now), [`fonts_from_page`](gui.bui_fetch.c.md#fonts_from_page), [`files_press`](gui.bui_files.c.md#files_press), [`gui_net_ctx_new`](gui.bui_load.c.md#gui_net_ctx_new), [`paint_video_row`](gui.bui_media.c.md#paint_video_row), [`video_play`](gui.bui_media.c.md#video_play), [`paint_media_bar`](gui.bui_mse.c.md#paint_media_bar), [`ws_apply_ops`](gui.bui_nav.c.md#ws_apply_ops)

---

<a id="gui_seed_extensions"></a>

### `gui_seed_extensions`

`function` | [gui/bui_shared.h:334](../../gui/bui_shared.h#L334)

```c
void gui_seed_extensions(browser_window *w, tab *t, const char *url, int popup);
```

The user's WebExtension content scripts for a top document at url (spec/webext.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `url` | `char *` |  |  |
| `popup` | `int` |  |  |

---

<a id="seed_page_storage"></a>

### `seed_page_storage`

`function` | [gui/bui_shared.h:335](../../gui/bui_shared.h#L335)

```c
void seed_page_storage(browser_window *w, tab *t, int trusted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |
| `trusted` | `int` |  |  |

---

<a id="collect_page_storage"></a>

### `collect_page_storage`

`function` | [gui/bui_shared.h:336](../../gui/bui_shared.h#L336)

```c
void collect_page_storage(browser_window *w, const tab_page *page);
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

`function` | [gui/bui_shared.h:337](../../gui/bui_shared.h#L337)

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

`function` | [gui/bui_shared.h:338](../../gui/bui_shared.h#L338)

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

`function` | [gui/bui_shared.h:339](../../gui/bui_shared.h#L339)

```c
void drop_repl_worker(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="gui_viewport_w"></a>

### `gui_viewport_w`

`function` | [gui/bui_shared.h:340](../../gui/bui_shared.h#L340)

```c
int gui_viewport_w(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`fullscreen_step`](gui.bui_fullscreen.c.md#fullscreen_step), [`viewport_step`](gui.bui_fullscreen.c.md#viewport_step)

---

<a id="gui_viewport_h"></a>

### `gui_viewport_h`

`function` | [gui/bui_shared.h:341](../../gui/bui_shared.h#L341)

```c
int gui_viewport_h(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`fullscreen_step`](gui.bui_fullscreen.c.md#fullscreen_step), [`viewport_step`](gui.bui_fullscreen.c.md#viewport_step)

---

<a id="schedule_js_tick"></a>

### `schedule_js_tick`

`function` | [gui/bui_shared.h:342](../../gui/bui_shared.h#L342)

```c
void schedule_js_tick(browser_window *w, int next_ms);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `next_ms` | `int` |  |  |

*Called by:* [`viewport_step`](gui.bui_fullscreen.c.md#viewport_step), [`apply_click_result`](gui.bui_nav.c.md#apply_click_result)

---

<a id="fonts_drop"></a>

### `fonts_drop`

`function` | [gui/bui_shared.h:343](../../gui/bui_shared.h#L343)

```c
void fonts_drop(pgl_fonts *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `pgl_fonts *` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="fonts_from_page"></a>

### `fonts_from_page`

`function` | [gui/bui_shared.h:344](../../gui/bui_shared.h#L344)

```c
void fonts_from_page(browser_window *w, const tab_page *page);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="fonts_grow"></a>

### `fonts_grow`

`function` | [gui/bui_shared.h:345](../../gui/bui_shared.h#L345)

```c
void fonts_grow(browser_window *w);
```

TAB_WS_FACES of the page on screen

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`deliver_fetch_result`](gui.bui_events.c.md#deliver_fetch_result)

---

<a id="fonts_sync"></a>

### `fonts_sync`

`function` | [gui/bui_shared.h:346](../../gui/bui_shared.h#L346)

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

`function` | [gui/bui_shared.h:347](../../gui/bui_shared.h#L347)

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

`function` | [gui/bui_shared.h:348](../../gui/bui_shared.h#L348)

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

`function` | [gui/bui_shared.h:349](../../gui/bui_shared.h#L349)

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

`function` | [gui/bui_shared.h:350](../../gui/bui_shared.h#L350)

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

`function` | [gui/bui_shared.h:351](../../gui/bui_shared.h#L351)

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

`function` | [gui/bui_shared.h:352](../../gui/bui_shared.h#L352)

```c
void render_current(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`toggle_reader`](gui.bui_events.c.md#toggle_reader), [`add_current_host_to_list`](gui.bui_sites.c.md#add_current_host_to_list)

---

<a id="show_busy"></a>

### `show_busy`

`function` | [gui/bui_shared.h:353](../../gui/bui_shared.h#L353)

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

`function` | [gui/bui_shared.h:354](../../gui/bui_shared.h#L354)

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

`function` | [gui/bui_shared.h:356](../../gui/bui_shared.h#L356)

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

`function` | [gui/bui_shared.h:357](../../gui/bui_shared.h#L357)

```c
void identity_load(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="do_load"></a>

### `do_load`

`function` | [gui/bui_shared.h:358](../../gui/bui_shared.h#L358)

```c
void do_load(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`load_current`](gui.browser_ui.c.md#load_current), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`do_load_as`](gui.bui_nav.c.md#do_load_as), [`reference`](gui.bui_nav.c.md#reference), [`arrives`](gui.bui_tabs.c.md#arrives), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`tab_wake`](gui.bui_tabs.c.md#tab_wake)

---

<a id="tab_save"></a>

### `tab_save`

`function` | [gui/bui_shared.h:359](../../gui/bui_shared.h#L359)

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

`function` | [gui/bui_shared.h:360](../../gui/bui_shared.h#L360)

```c
void tab_restore(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="tabs_sleep"></a>

### `tabs_sleep`

`function` | [gui/bui_shared.h:361](../../gui/bui_shared.h#L361)

```c
void tabs_sleep(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="tab_wake"></a>

### `tab_wake`

`function` | [gui/bui_shared.h:362](../../gui/bui_shared.h#L362)

```c
void tab_wake(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`lock_step`](gui.bui_unlock.c.md#lock_step)

---

<a id="tab_ctx_release"></a>

### `tab_ctx_release`

`function` | [gui/bui_shared.h:363](../../gui/bui_shared.h#L363)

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

`function` | [gui/bui_shared.h:364](../../gui/bui_shared.h#L364)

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

`function` | [gui/bui_shared.h:365](../../gui/bui_shared.h#L365)

```c
void tab_new(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate), [`reopen_closed_tab`](gui.bui_events.c.md#reopen_closed_tab)

---

<a id="tab_new_as"></a>

### `tab_new_as`

`function` | [gui/bui_shared.h:367](../../gui/bui_shared.h#L367)

```c
void tab_new_as(browser_window *w, const char *url, uint32_t uid);
```

tab_new with the window id promised for it (0: the next one).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `uid` | `uint32_t` |  |  |

*Called by:* [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="uitab_close"></a>

### `uitab_close`

`function` | [gui/bui_shared.h:368](../../gui/bui_shared.h#L368)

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

`function` | [gui/bui_shared.h:370](../../gui/bui_shared.h#L370)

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

`function` | [gui/bui_shared.h:371](../../gui/bui_shared.h#L371)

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

`function` `const` | [gui/bui_shared.h:372](../../gui/bui_shared.h#L372)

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

`function` | [gui/bui_shared.h:373](../../gui/bui_shared.h#L373)

```c
double toolbar_top(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`inspect_motion`](gui.bui_inspect.c.md#inspect_motion), [`inspect_press`](gui.bui_inspect.c.md#inspect_press), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open), [`pagemenu_release`](gui.bui_pagemenu.c.md#pagemenu_release), [`picker_paint`](gui.bui_picker.c.md#picker_paint)

---

<a id="content_geometry"></a>

### `content_geometry`

`function` | [gui/bui_shared.h:374](../../gui/bui_shared.h#L374)

```c
void content_geometry(const browser_window *w, double *top, double *height);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `top` | `double *` |  |  |
| `height` | `double *` |  |  |

*Called by:* [`scroll_max`](gui.browser_ui.c.md#scroll_max), [`bookmarks_hover`](gui.bui_bookmarks.c.md#bookmarks_hover), [`bookmarks_open_background`](gui.bui_bookmarks.c.md#bookmarks_open_background), [`bookmarks_press`](gui.bui_bookmarks.c.md#bookmarks_press), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`box_at_point`](gui.bui_hit.c.md#box_at_point), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`event_node_at`](gui.bui_hit.c.md#event_node_at), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`image_at_point`](gui.bui_hit.c.md#image_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point) and 7 more

---

<a id="page_gutter"></a>

### `page_gutter`

`function` | [gui/bui_shared.h:375](../../gui/bui_shared.h#L375)

```c
double page_gutter(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`position_doc`](gui.bui_docflow.c.md#position_doc), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`box_at_point`](gui.bui_hit.c.md#box_at_point), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`image_at_point`](gui.bui_hit.c.md#image_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`iscroll_reveal`](gui.bui_iscroll.c.md#iscroll_reveal) and 3 more

---

<a id="content_margin_x"></a>

### `content_margin_x`

`function` | [gui/bui_shared.h:376](../../gui/bui_shared.h#L376)

```c
double content_margin_x(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="content_width"></a>

### `content_width`

`function` | [gui/bui_shared.h:377](../../gui/bui_shared.h#L377)

```c
double content_width(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`image_at_point`](gui.bui_hit.c.md#image_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="html_center_offset"></a>

### `html_center_offset`

`function` | [gui/bui_shared.h:378](../../gui/bui_shared.h#L378)

```c
double html_center_offset(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

---

<a id="content_left"></a>

### `content_left`

`function` | [gui/bui_shared.h:379](../../gui/bui_shared.h#L379)

```c
double content_left(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`box_at_point`](gui.bui_hit.c.md#box_at_point), [`cursor_at_point`](gui.bui_hit.c.md#cursor_at_point), [`frag_at_point`](gui.bui_hit.c.md#frag_at_point), [`image_at_point`](gui.bui_hit.c.md#image_at_point), [`link_at_point`](gui.bui_hit.c.md#link_at_point), [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="scrollbar_metrics"></a>

### `scrollbar_metrics`

`function` | [gui/bui_shared.h:380](../../gui/bui_shared.h#L380)

```c
int scrollbar_metrics(const browser_window *w, double *track_x, double *track_y, double *track_h, double *thumb_y, double *thumb_h);
```

where the painted content starts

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

`function` | [gui/bui_shared.h:382](../../gui/bui_shared.h#L382)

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

`function` | [gui/bui_shared.h:383](../../gui/bui_shared.h#L383)

```c
void draw_scrollbar(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="scrollbar_hot"></a>

### `scrollbar_hot`

`function` | [gui/bui_shared.h:384](../../gui/bui_shared.h#L384)

```c
int scrollbar_hot(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="resize_edge_at"></a>

### `resize_edge_at`

`function` | [gui/bui_shared.h:385](../../gui/bui_shared.h#L385)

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

`function` | [gui/bui_shared.h:387](../../gui/bui_shared.h#L387)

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

<a id="rc_float_bottom"></a>

### `rc_float_bottom`

`function` | [gui/bui_shared.h:389](../../gui/bui_shared.h#L389)

```c
double rc_float_bottom(const rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `double`

*Called by:* [`float_band_place`](gui.bui_oof.c.md#float_band_place)

---

<a id="rc_float_clear"></a>

### `rc_float_clear`

`function` | [gui/bui_shared.h:390](../../gui/bui_shared.h#L390)

```c
void rc_float_clear(rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box), [`layout_container`](gui.bui_container.c.md#layout_container), [`float_band_begin`](gui.bui_oof.c.md#float_band_begin), [`float_band_place`](gui.bui_oof.c.md#float_band_place), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="rc_box_is_open"></a>

### `rc_box_is_open`

`function` | [gui/bui_shared.h:391](../../gui/bui_shared.h#L391)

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

<a id="caption_note"></a>

### `caption_note`

`function` | [gui/bui_shared.h:395](../../gui/bui_shared.h#L395)

```c
void caption_note(const rc_layout *L, rc_state *s, const rc_open_box *cap, double bottom);
```

[`clear`](src.shims.perf.js.md#clear) (css_clear) of an element whose collapsed top margin is [`margin`](gui.bui_docflow.c.md#margin): forgets the floats it clears and puts cur_top where the margin ends at their bottom, if that is lower (CSS 2.1 9.5.2).

1 when the clearance moved it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `cap` | `rc_open_box *` |  |  |
| `bottom` | `double` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box)

---

<a id="caption_place"></a>

### `caption_place`

`function` | [gui/bui_shared.h:396](../../gui/bui_shared.h#L396)

```c
void caption_place(rc_layout *L, const rc_open_box *tbl);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `tbl` | `rc_open_box *` |  |  |

*Called by:* [`close_top_box`](gui.bui_boxes.c.md#close_top_box)

---

<a id="rc_float_band"></a>

### `rc_float_band`

`function` | [gui/bui_shared.h:397](../../gui/bui_shared.h#L397)

```c
void rc_float_band(const rc_state *s, double y, double h, double ctx_left, double avail, double *l, double *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `y` | `double` |  |  |
| `h` | `double` |  |  |
| `ctx_left` | `double` |  |  |
| `avail` | `double` |  |  |
| `l` | `double *` |  |  |
| `r` | `double *` |  |  |

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="rc_float_next"></a>

### `rc_float_next`

`function` | [gui/bui_shared.h:399](../../gui/bui_shared.h#L399)

```c
double rc_float_next(const rc_state *s, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `y` | `double` |  |  |

**Returns:** `double`

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`children`](gui.bui_boxes.c.md#children)

---

<a id="rc_float_clear_side"></a>

### `rc_float_clear_side`

`function` | [gui/bui_shared.h:400](../../gui/bui_shared.h#L400)

```c
int rc_float_clear_side(rc_state *s, int clear, double margin);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `clear` | `int` |  |  |
| `margin` | `double` |  |  |

**Returns:** `int`

*Called by:* [`children`](gui.bui_boxes.c.md#children), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="rc_clear_before"></a>

### `rc_clear_before`

`function` | [gui/bui_shared.h:401](../../gui/bui_shared.h#L401)

```c
void rc_clear_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b, int stop_at);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `stop_at` | `int` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="root_cap"></a>

### `root_cap`

`function` | [gui/bui_shared.h:404](../../gui/bui_shared.h#L404)

```c
double root_cap(const rd_doc *doc);
```

The content width html{max-width} leaves its body: the cap is the root box's, the body's margins are inside it.

Only meaningful with doc->html_max_width > 0.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |

**Returns:** `double`

---

<a id="line_limit"></a>

### `line_limit`

`function` | [gui/bui_shared.h:405](../../gui/bui_shared.h#L405)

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

<a id="spend_last_margin"></a>

### `spend_last_margin`

`function` | [gui/bui_shared.h:406](../../gui/bui_shared.h#L406)

```c
void spend_last_margin(rc_state *s, double top);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `top` | `double` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="rc_free"></a>

### `rc_free`

`function` | [gui/bui_shared.h:407](../../gui/bui_shared.h#L407)

```c
void rc_free(rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

*Called by:* [`layout_bfc`](gui.bui_bfc.c.md#layout_bfc), [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_cache_free`](gui.bui_frame.c.md#layout_cache_free), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`hit_layout_done`](gui.bui_hit.c.md#hit_layout_done)

---

<a id="snap_to_device"></a>

### `snap_to_device`

`function` | [gui/bui_shared.h:408](../../gui/bui_shared.h#L408)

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

`function` | [gui/bui_shared.h:409](../../gui/bui_shared.h#L409)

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

`function` | [gui/bui_shared.h:410](../../gui/bui_shared.h#L410)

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

`function` | [gui/bui_shared.h:411](../../gui/bui_shared.h#L411)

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

`function` | [gui/bui_shared.h:414](../../gui/bui_shared.h#L414)

```c
void drop_rows_past(rc_layout *L, size_t row0, size_t box0, double bottom);
```

Keeps the first [`lines`](include.req_meta.h.md#lines) rows of a block whose content is rows [row0, nrow) and boxes [box0, nbox), ending the last one with an ellipsis before x = right.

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

`function` | [gui/bui_shared.h:415](../../gui/bui_shared.h#L415)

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

`function` | [gui/bui_shared.h:416](../../gui/bui_shared.h#L416)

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

`function` | [gui/bui_shared.h:417](../../gui/bui_shared.h#L417)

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

*Called by:* [`control_font`](gui.bui_control.c.md#control_font), [`flow_text_block`](gui.bui_flow.c.md#flow_text_block), [`strut_extents`](gui.bui_flow.c.md#strut_extents), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="content_font"></a>

### `content_font`

`function` | [gui/bui_shared.h:419](../../gui/bui_shared.h#L419)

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

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`pagemenu_paint`](gui.bui_pagemenu.c.md#pagemenu_paint), [`select_paint`](gui.bui_select.c.md#select_paint), [`box`](gui.bui_stack.c.md#box)

---

<a id="set_rgb_alpha"></a>

### `set_rgb_alpha`

`function` | [gui/bui_shared.h:421](../../gui/bui_shared.h#L421)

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

`function` | [gui/bui_shared.h:422](../../gui/bui_shared.h#L422)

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

`function` | [gui/bui_shared.h:423](../../gui/bui_shared.h#L423)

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

*Called by:* [`button_box_width`](gui.bui_control.c.md#button_box_width), [`control_content_width`](gui.bui_control.c.md#control_content_width), [`field_chars_width`](gui.bui_control.c.md#field_chars_width), [`select_box_width`](gui.bui_control.c.md#select_box_width), [`files_paint`](gui.bui_files.c.md#files_paint), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`pagemenu_paint`](gui.bui_pagemenu.c.md#pagemenu_paint), [`styled_advance`](gui.bui_text.c.md#styled_advance), [`styled_draw`](gui.bui_text.c.md#styled_draw)

---

<a id="draw_slice"></a>

### `draw_slice`

`function` | [gui/bui_shared.h:424](../../gui/bui_shared.h#L424)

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

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`files_paint`](gui.bui_files.c.md#files_paint), [`pagemenu_paint`](gui.bui_pagemenu.c.md#pagemenu_paint), [`select_paint`](gui.bui_select.c.md#select_paint)

---

<a id="frag_styled"></a>

### `frag_styled`

`function` | [gui/bui_shared.h:425](../../gui/bui_shared.h#L425)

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

`function` | [gui/bui_shared.h:426](../../gui/bui_shared.h#L426)

```c
double styled_advance(cairo_t *cr, const rc_frag *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `f` | `rc_frag *` |  |  |

**Returns:** `double`

*Called by:* [`stack`](gui.bui_clamp.c.md#stack), [`textsel_paint_frag`](gui.bui_textsel.c.md#textsel_paint_frag)

---

<a id="styled_draw"></a>

### `styled_draw`

`function` | [gui/bui_shared.h:427](../../gui/bui_shared.h#L427)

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

`function` | [gui/bui_shared.h:428](../../gui/bui_shared.h#L428)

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

`function` | [gui/bui_shared.h:430](../../gui/bui_shared.h#L430)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`float_band_place`](gui.bui_oof.c.md#float_band_place), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`several`](gui.bui_oof.c.md#several)

---

<a id="break_line"></a>

### `break_line`

`function` | [gui/bui_shared.h:433](../../gui/bui_shared.h#L433)

```c
void break_line(rc_layout *L, rc_state *s, const ui_theme *th);
```

flush_line at a soft wrap: the inline boxes still open go on in the line it opens.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="end_line_before"></a>

### `end_line_before`

`function` | [gui/bui_shared.h:436](../../gui/bui_shared.h#L436)

```c
void end_line_before(rc_layout *L, rc_state *s, const ui_theme *th, const rd_doc *doc, const rd_block *b);
```

Ends the open line where run b, which carries a break, begins: after a <br> an inline box that holds both sides continues on the next line.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="leave_inline_box"></a>

### `leave_inline_box`

`function` | [gui/bui_shared.h:437](../../gui/bui_shared.h#L437)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`chain`](gui.bui_oof.c.md#chain), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="line_note_box"></a>

### `line_note_box`

`function` | [gui/bui_shared.h:438](../../gui/bui_shared.h#L438)

```c
void line_note_box(rc_state *s, double asc, double desc, double lead);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `asc` | `double` |  |  |
| `desc` | `double` |  |  |
| `lead` | `double` |  |  |

*Called by:* [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="is_picture"></a>

### `is_picture`

`function` | [gui/bui_shared.h:442](../../gui/bui_shared.h#L442)

```c
int is_picture(const rd_block *b);
```

An <img>, <svg>, <video> or <audio>.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`icon_atom_box`](gui.bui_items.c.md#icon_atom_box), [`text_atom_continues_line`](gui.bui_items.c.md#text_atom_continues_line)

---

<a id="strut_extents"></a>

### `strut_extents`

`function` | [gui/bui_shared.h:443](../../gui/bui_shared.h#L443)

```c
int strut_extents(cairo_t *cr, const ui_theme *th, const rd_block *b, double *up, double *down);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `up` | `double *` |  |  |
| `down` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="line_note_strut"></a>

### `line_note_strut`

`function` | [gui/bui_shared.h:445](../../gui/bui_shared.h#L445)

```c
void line_note_strut(cairo_t *cr, rc_state *s, const ui_theme *th, const rd_block *b);
```

The strut of the line an EMPTY inline-block (b, its placeholder run) stands on: its block's font.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="flush_line"></a>

### `flush_line`

`function` | [gui/bui_shared.h:446](../../gui/bui_shared.h#L446)

```c
void flush_line(rc_layout *L, rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`children`](gui.bui_boxes.c.md#children), [`close_top_box`](gui.bui_boxes.c.md#close_top_box), [`reconcile_nested_run`](gui.bui_boxes.c.md#reconcile_nested_run), [`layout_container`](gui.bui_container.c.md#layout_container), [`flow_text_block`](gui.bui_flow.c.md#flow_text_block), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="open_line_height"></a>

### `open_line_height`

`function` | [gui/bui_shared.h:447](../../gui/bui_shared.h#L447)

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

`function` | [gui/bui_shared.h:448](../../gui/bui_shared.h#L448)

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

`function` | [gui/bui_shared.h:449](../../gui/bui_shared.h#L449)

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

`function` | [gui/bui_shared.h:454](../../gui/bui_shared.h#L454)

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

`function` | [gui/bui_shared.h:461](../../gui/bui_shared.h#L461)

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

`function` | [gui/bui_shared.h:462](../../gui/bui_shared.h#L462)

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

`function` | [gui/bui_shared.h:463](../../gui/bui_shared.h#L463)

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

`function` | [gui/bui_shared.h:464](../../gui/bui_shared.h#L464)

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

`function` | [gui/bui_shared.h:465](../../gui/bui_shared.h#L465)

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

`function` | [gui/bui_shared.h:466](../../gui/bui_shared.h#L466)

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

`function` | [gui/bui_shared.h:469](../../gui/bui_shared.h#L469)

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

`function` | [gui/bui_shared.h:470](../../gui/bui_shared.h#L470)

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

`function` | [gui/bui_shared.h:473](../../gui/bui_shared.h#L473)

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

`function` | [gui/bui_shared.h:476](../../gui/bui_shared.h#L476)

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

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="flow_nested_block"></a>

### `flow_nested_block`

`function` | [gui/bui_shared.h:479](../../gui/bui_shared.h#L479)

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

`function` | [gui/bui_shared.h:482](../../gui/bui_shared.h#L482)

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

`function` | [gui/bui_shared.h:483](../../gui/bui_shared.h#L483)

```c
double box_edge_px(int wpx);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `wpx` | `int` |  |  |

**Returns:** `double`

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`atom_edges`](gui.bui_boxes.c.md#atom_edges), [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`table_grown_w`](gui.bui_container.c.md#table_grown_w), [`control_atom_width`](gui.bui_control.c.md#control_atom_width), [`float_founder_edges`](gui.bui_defer.c.md#float_founder_edges), [`approximation`](gui.bui_docflow.c.md#approximation), [`svg_pct_height`](gui.bui_flow.c.md#svg_pct_height), [`iscroll_drag_to`](gui.bui_iscroll.c.md#iscroll_drag_to), [`iscroll_reveal`](gui.bui_iscroll.c.md#iscroll_reveal) and 5 more

---

<a id="box_pad_px"></a>

### `box_pad_px`

`function` | [gui/bui_shared.h:484](../../gui/bui_shared.h#L484)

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

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`atom_edges`](gui.bui_boxes.c.md#atom_edges), [`box_shrink_width`](gui.bui_boxes.c.md#box_shrink_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`table_grown_w`](gui.bui_container.c.md#table_grown_w), [`control_atom_width`](gui.bui_control.c.md#control_atom_width), [`float_founder_edges`](gui.bui_defer.c.md#float_founder_edges), [`approximation`](gui.bui_docflow.c.md#approximation), [`box_declared_content_w`](gui.bui_items.c.md#box_declared_content_w), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration) and 2 more

---

<a id="box_min_width"></a>

### `box_min_width`

`function` | [gui/bui_shared.h:485](../../gui/bui_shared.h#L485)

```c
double box_min_width(const pv_box_def *d, double cb_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `cb_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`atom_outer_width`](gui.bui_boxes.c.md#atom_outer_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`approximation`](gui.bui_docflow.c.md#approximation), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="rc_box_copy_decoration"></a>

### `rc_box_copy_decoration`

`function` | [gui/bui_shared.h:486](../../gui/bui_shared.h#L486)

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

`function` | [gui/bui_shared.h:487](../../gui/bui_shared.h#L487)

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

`function` | [gui/bui_shared.h:492](../../gui/bui_shared.h#L492)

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

`function` | [gui/bui_shared.h:493](../../gui/bui_shared.h#L493)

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

`function` | [gui/bui_shared.h:494](../../gui/bui_shared.h#L494)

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

<a id="balanced_wrap_width"></a>

### `balanced_wrap_width`

`function` | [gui/bui_shared.h:496](../../gui/bui_shared.h#L496)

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

<a id="measure_float_lines_w"></a>

### `measure_float_lines_w`

`function` | [gui/bui_shared.h:500](../../gui/bui_shared.h#L500)

```c
double measure_float_lines_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int root);
```

The widest line of runs [b0, b1) flowed at measure_w, with the sides of every box between them and `root` (-1: their container's box), whose own sides the caller adds.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `double`

*Called by:* [`measure_inner_w`](gui.bui_items.c.md#measure_inner_w)

---

<a id="measure_inner_w"></a>

### `measure_inner_w`

`function` | [gui/bui_shared.h:502](../../gui/bui_shared.h#L502)

```c
double measure_inner_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, double measure_w, int root);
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
| `root` | `int` |  |  |

**Returns:** `double`

*Called by:* [`item_max_content_outer`](gui.bui_minsize.c.md#item_max_content_outer), [`measure_float_lines_w`](gui.bui_minsize.c.md#measure_float_lines_w)

---

<a id="run_cap_in_box"></a>

### `run_cap_in_box`

`function` | [gui/bui_shared.h:506](../../gui/bui_shared.h#L506)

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

`function` | [gui/bui_shared.h:507](../../gui/bui_shared.h#L507)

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

`function` | [gui/bui_shared.h:508](../../gui/bui_shared.h#L508)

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

`function` | [gui/bui_shared.h:509](../../gui/bui_shared.h#L509)

```c
double def_declared_width(const pv_box_def *d, double avail_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |
| `avail_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`atom_outer_width`](gui.bui_boxes.c.md#atom_outer_width), [`children`](gui.bui_boxes.c.md#children), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`table_grown_w`](gui.bui_container.c.md#table_grown_w), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="cont_gap_px"></a>

### `cont_gap_px`

`function` | [gui/bui_shared.h:510](../../gui/bui_shared.h#L510)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`grid_intrinsic_w`](gui.bui_minsize.c.md#grid_intrinsic_w)

---

<a id="item_least_w"></a>

### `item_least_w`

`function` | [gui/bui_shared.h:512](../../gui/bui_shared.h#L512)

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

<a id="item_row_base"></a>

### `item_row_base`

`function` | [gui/bui_shared.h:513](../../gui/bui_shared.h#L513)

```c
double item_row_base(const rd_doc *doc, const item_sides *sd, double content_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="item_declared_basis"></a>

### `item_declared_basis`

`function` | [gui/bui_shared.h:514](../../gui/bui_shared.h#L514)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns), [`item_min_contribution`](gui.bui_minsize.c.md#item_min_contribution)

---

<a id="cont_bound_box"></a>

### `cont_bound_box`

`function` | [gui/bui_shared.h:516](../../gui/bui_shared.h#L516)

```c
int cont_bound_box(const rd_doc *doc, const pv_cont_def *cd, size_t b0, size_t b1);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |

**Returns:** `int`

---

<a id="nested_cont_basis"></a>

### `nested_cont_basis`

`function` | [gui/bui_shared.h:517](../../gui/bui_shared.h#L517)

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

`function` | [gui/bui_shared.h:521](../../gui/bui_shared.h#L521)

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

<a id="cap_outer_w"></a>

### `cap_outer_w`

`function` | [gui/bui_shared.h:525](../../gui/bui_shared.h#L525)

```c
double cap_outer_w(double v, const pv_box_def *d, double edges, double margins);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `double` |  |  |
| `d` | `pv_box_def *` |  |  |
| `edges` | `double` |  |  |
| `margins` | `double` |  |  |

**Returns:** `double`

*Called by:* [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`item_min_contribution`](gui.bui_minsize.c.md#item_min_contribution)

---

<a id="item_min_contribution"></a>

### `item_min_contribution`

`function` | [gui/bui_shared.h:526](../../gui/bui_shared.h#L526)

```c
double item_min_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, double content_w, int depth);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `e` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

---

<a id="box_min_content_w"></a>

### `box_min_content_w`

`function` | [gui/bui_shared.h:529](../../gui/bui_shared.h#L529)

```c
double box_min_content_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int box, double content_w);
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
| `box` | `int` |  |  |
| `content_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`table_solve`](gui.bui_container.c.md#table_solve), [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="item_max_contribution"></a>

### `item_max_contribution`

`function` | [gui/bui_shared.h:531](../../gui/bui_shared.h#L531)

```c
double item_max_contribution(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, double content_w, int depth);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `e` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns)

---

<a id="grid_item_cell"></a>

### `grid_item_cell`

`function` | [gui/bui_shared.h:536](../../gui/bui_shared.h#L536)

```c
void grid_item_cell(const rd_doc *doc, size_t b0, int cid, grid_cell *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `out` | `grid_cell *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="grid_flow_columns"></a>

### `grid_flow_columns`

`function` | [gui/bui_shared.h:539](../../gui/bui_shared.h#L539)

```c
void grid_flow_columns(const pv_cont_def *cd, grid_cell *cell, size_t n);
```

grid-auto-flow: column over explicit rows: auto-placed items of one cell fill each column top to bottom.

Any placed or spanning item leaves the cells as they are.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cd` | `pv_cont_def *` |  |  |
| `cell` | `grid_cell *` |  |  |
| `n` | `size_t` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="grid_solve_columns"></a>

### `grid_solve_columns`

`function` | [gui/bui_shared.h:542](../../gui/bui_shared.h#L542)

```c
double grid_solve_columns(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const pv_cont_def *cd, int cid, int bound, const size_t *b0, const size_t *b1, const grid_cell *cell, size_t n, size_t ncols, double gap, double avail, int mode, int depth, double *col_x, double *col_w)
```

Column widths and left edges of grid cd over its items [b0[i], b1[i]), sized by content (spec/grid_tracks.md); `mode` is a gtk_mode.

Returns their sum with gaps, < 0 = unsolved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `b0` | `size_t *` |  |  |
| `b1` | `size_t *` |  |  |
| `cell` | `grid_cell *` |  |  |
| `n` | `size_t` |  |  |
| `ncols` | `size_t` |  |  |
| `gap` | `double` |  |  |
| `avail` | `double` |  |  |
| `mode` | `int` |  |  |
| `depth` | `int` |  |  |
| `col_x` | `double *` |  |  |
| `col_w` | `double *` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="grid_intrinsic_w"></a>

### `grid_intrinsic_w`

`function` | [gui/bui_shared.h:547](../../gui/bui_shared.h#L547)

```c
double grid_intrinsic_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t b0, size_t b1, int cid, int bound, double content_w, int mode, int depth);
```

The grid's own min-content or max-content width, or < 0 when it cannot be solved.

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
| `bound` | `int` |  |  |
| `content_w` | `double` |  |  |
| `mode` | `int` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

*Called by:* [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis)

---

<a id="flex_item_min_main"></a>

### `flex_item_min_main`

`function` | [gui/bui_shared.h:550](../../gui/bui_shared.h#L550)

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

`function` | [gui/bui_shared.h:554](../../gui/bui_shared.h#L554)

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

`function` | [gui/bui_shared.h:555](../../gui/bui_shared.h#L555)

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

<a id="measure_flow"></a>

### `measure_flow`

`function` | [gui/bui_shared.h:556](../../gui/bui_shared.h#L556)

```c
int measure_flow(const rd_doc *doc, size_t b0, size_t b1, int root);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `root` | `int` |  |  |

**Returns:** `int`

---

<a id="cont_next_item"></a>

### `cont_next_item`

`function` | [gui/bui_shared.h:557](../../gui/bui_shared.h#L557)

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

*Called by:* [`grid_intrinsic_w`](gui.bui_minsize.c.md#grid_intrinsic_w)

---

<a id="empty_atom_continues_line"></a>

### `empty_atom_continues_line`

`function` | [gui/bui_shared.h:558](../../gui/bui_shared.h#L558)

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

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`atom_opens_line`](gui.bui_items.c.md#atom_opens_line)

---

<a id="close_top_box"></a>

### `close_top_box`

`function` | [gui/bui_shared.h:559](../../gui/bui_shared.h#L559)

```c
void close_top_box(rc_layout *L, rc_state *s, const ui_theme *th);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `th` | `ui_theme *` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`rc_clear_before`](gui.bui_text.c.md#rc_clear_before)

---

<a id="grow_record"></a>

### `grow_record`

`function` | [gui/bui_shared.h:560](../../gui/bui_shared.h#L560)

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

`function` | [gui/bui_shared.h:563](../../gui/bui_shared.h#L563)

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

<a id="fit_container"></a>

### `fit_container`

`function` | [gui/bui_shared.h:568](../../gui/bui_shared.h#L568)

```c
double fit_container(rc_layout *L, int cont_id, double H, unsigned depth);
```

Container cont_id has a definite content height H: its column's items grow and shrink into it (Flexbox 9.7), its single row is as tall as it (9.4 step 8), and so down through the containers that are items.

An item left shorter than its content scrolls when it is a scroll container. Returns the height the content takes; H for a container with no record.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `cont_id` | `int` |  |  |
| `H` | `double` |  |  |
| `depth` | `unsigned` |  |  |

**Returns:** `double`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="icon_atom_box"></a>

### `icon_atom_box`

`function` | [gui/bui_shared.h:569](../../gui/bui_shared.h#L569)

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

`function` | [gui/bui_shared.h:570](../../gui/bui_shared.h#L570)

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

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="atom_opens_line"></a>

### `atom_opens_line`

`function` | [gui/bui_shared.h:571](../../gui/bui_shared.h#L571)

```c
int atom_opens_line(const rd_doc *doc, size_t i);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="item_at_level"></a>

### `item_at_level`

`function` | [gui/bui_shared.h:572](../../gui/bui_shared.h#L572)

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

*Called by:* [`cont_next_item`](gui.bui_container.c.md#cont_next_item), [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve), [`grid_intrinsic_w`](gui.bui_minsize.c.md#grid_intrinsic_w)

---

<a id="child_cont_at_level"></a>

### `child_cont_at_level`

`function` | [gui/bui_shared.h:573](../../gui/bui_shared.h#L573)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`table_solve`](gui.bui_container.c.md#table_solve), [`grid_item_cell`](gui.bui_minsize.c.md#grid_item_cell)

---

<a id="item_child_cont"></a>

### `item_child_cont`

`function` | [gui/bui_shared.h:576](../../gui/bui_shared.h#L576)

```c
int item_child_cont(const rd_doc *doc, size_t b0, size_t b1, int cid);
```

The nested container an item [b0,b1) of cid holds: the first of its runs that sits in one (white space before a nested `<ul>` is a run of the item too), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b0` | `size_t` |  |  |
| `b1` | `size_t` |  |  |
| `cid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`item_max_content_outer`](gui.bui_minsize.c.md#item_max_content_outer)

---

<a id="cont_in_view"></a>

### `cont_in_view`

`function` | [gui/bui_shared.h:577](../../gui/bui_shared.h#L577)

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

`function` | [gui/bui_shared.h:578](../../gui/bui_shared.h#L578)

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

`function` | [gui/bui_shared.h:579](../../gui/bui_shared.h#L579)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`emit_replaced_row`](gui.bui_flow.c.md#emit_replaced_row), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="box_under"></a>

### `box_under`

`function` | [gui/bui_shared.h:580](../../gui/bui_shared.h#L580)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`oof_static_xy`](gui.bui_oof.c.md#oof_static_xy)

---

<a id="box_inside_item"></a>

### `box_inside_item`

`function` | [gui/bui_shared.h:582](../../gui/bui_shared.h#L582)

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

`function` | [gui/bui_shared.h:583](../../gui/bui_shared.h#L583)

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

`function` | [gui/bui_shared.h:584](../../gui/bui_shared.h#L584)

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

`function` | [gui/bui_shared.h:585](../../gui/bui_shared.h#L585)

```c
int block_leaves_flow(const rd_doc *doc, const rd_block *bk);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`float_founder_box`](gui.bui_bfc.c.md#float_founder_box), [`float_gap_end`](gui.bui_bfc.c.md#float_gap_end), [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`cont_next_item`](gui.bui_container.c.md#cont_next_item), [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_col_shrink_w`](gui.bui_defer.c.md#defer_col_shrink_w), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`defer_split`](gui.bui_defer.c.md#defer_split), [`item_child_cont`](gui.bui_items.c.md#item_child_cont), [`nested_cont_basis`](gui.bui_items.c.md#nested_cont_basis), [`table`](gui.bui_items.c.md#table) and 6 more

---

<a id="item_max_content_outer"></a>

### `item_max_content_outer`

`function` | [gui/bui_shared.h:586](../../gui/bui_shared.h#L586)

```c
double item_max_content_outer(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, size_t k, size_t e, int cid, int bound, const item_sides *sd, double content_w, int depth);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `k` | `size_t` |  |  |
| `e` | `size_t` |  |  |
| `cid` | `int` |  |  |
| `bound` | `int` |  |  |
| `sd` | `item_sides *` |  |  |
| `content_w` | `double` |  |  |
| `depth` | `int` |  |  |

**Returns:** `double`

---

<a id="item_segments_basis"></a>

### `item_segments_basis`

`function` | [gui/bui_shared.h:589](../../gui/bui_shared.h#L589)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`item_max_content_outer`](gui.bui_minsize.c.md#item_max_content_outer)

---

<a id="table_solve"></a>

### `table_solve`

`function` | [gui/bui_shared.h:593](../../gui/bui_shared.h#L593)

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

<a id="table_grown_w"></a>

### `table_grown_w`

`function` | [gui/bui_shared.h:599](../../gui/bui_shared.h#L599)

```c
double table_grown_w(cairo_t *cr, const browser_window *w, const ui_theme *th, rc_layout *L, const rd_doc *doc, int box, double ctx_w);
```

The content width of table box `box` when its columns need more than the width it declares (CSS 2.1 17.5.2: the declared width is a minimum), 0 when they do not or it is no table.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `L` | `rc_layout *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `box` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="layout_container"></a>

### `layout_container`

`function` | [gui/bui_shared.h:601](../../gui/bui_shared.h#L601)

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

`function` | [gui/bui_shared.h:605](../../gui/bui_shared.h#L605)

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

`function` | [gui/bui_shared.h:606](../../gui/bui_shared.h#L606)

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

`function` | [gui/bui_shared.h:607](../../gui/bui_shared.h#L607)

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

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`layout_container`](gui.bui_container.c.md#layout_container), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`emit_replaced_row`](gui.bui_flow.c.md#emit_replaced_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band), [`oof_static_xy`](gui.bui_oof.c.md#oof_static_xy)

---

<a id="box_path_of"></a>

### `box_path_of`

`function` | [gui/bui_shared.h:609](../../gui/bui_shared.h#L609)

```c
int box_path_of(const rd_doc *doc, int block_id, int *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `block_id` | `int` |  |  |
| `out` | `int *` |  |  |

**Returns:** `int`

*Called by:* [`reconcile_boxes_below`](gui.bui_boxes.c.md#reconcile_boxes_below)

---

<a id="box_path_has"></a>

### `box_path_has`

`function` | [gui/bui_shared.h:610](../../gui/bui_shared.h#L610)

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

*Called by:* [`float_founder_box`](gui.bui_bfc.c.md#float_founder_box), [`float_gap_end`](gui.bui_bfc.c.md#float_gap_end), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`layout_container`](gui.bui_container.c.md#layout_container), [`row`](gui.bui_container.c.md#row), [`icon_atom_box`](gui.bui_items.c.md#icon_atom_box), [`layout_doc`](gui.bui_oof.c.md#layout_doc), [`leave_inline_box`](gui.bui_text.c.md#leave_inline_box), [`rc_clear_before`](gui.bui_text.c.md#rc_clear_before)

---

<a id="deepest_open_on_path"></a>

### `deepest_open_on_path`

`function` | [gui/bui_shared.h:611](../../gui/bui_shared.h#L611)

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

`function` | [gui/bui_shared.h:612](../../gui/bui_shared.h#L612)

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

`function` | [gui/bui_shared.h:613](../../gui/bui_shared.h#L613)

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

`function` | [gui/bui_shared.h:615](../../gui/bui_shared.h#L615)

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

`function` | [gui/bui_shared.h:617](../../gui/bui_shared.h#L617)

```c
int defer_key_block(const rd_block *bk);
```

Deferred float columns (bui_defer.c), shared with the band layout of bui_oof.c.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `bk` | `rd_block *` |  |  |

**Returns:** `int`

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="defer_split"></a>

### `defer_split`

`function` | [gui/bui_shared.h:618](../../gui/bui_shared.h#L618)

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

`function` | [gui/bui_shared.h:619](../../gui/bui_shared.h#L619)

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

*Called by:* [`defer_col_shrink_w`](gui.bui_defer.c.md#defer_col_shrink_w), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_founder_edges"></a>

### `float_founder_edges`

`function` | [gui/bui_shared.h:620](../../gui/bui_shared.h#L620)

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

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`measure_float_lines_w`](gui.bui_minsize.c.md#measure_float_lines_w), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_declared_w"></a>

### `float_declared_w`

`function` | [gui/bui_shared.h:621](../../gui/bui_shared.h#L621)

```c
double float_declared_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `fbox` | `int` |  |  |
| `px` | `int` |  |  |
| `pct` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`defer_col_shrink_w`](gui.bui_defer.c.md#defer_col_shrink_w), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`float_content_w`](gui.bui_defer.c.md#float_content_w), [`measure_float_lines_w`](gui.bui_minsize.c.md#measure_float_lines_w), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="float_content_w"></a>

### `float_content_w`

`function` | [gui/bui_shared.h:622](../../gui/bui_shared.h#L622)

```c
double float_content_w(const rd_doc *doc, int fbox, int px, int pct, double ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `fbox` | `int` |  |  |
| `px` | `int` |  |  |
| `pct` | `int` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="run_width_in_float"></a>

### `run_width_in_float`

`function` | [gui/bui_shared.h:623](../../gui/bui_shared.h#L623)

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

<a id="defer_anchor_floor"></a>

### `defer_anchor_floor`

`function` | [gui/bui_shared.h:624](../../gui/bui_shared.h#L624)

```c
void defer_anchor_floor(rc_defer *d, const rc_layout *L, const rc_state *s, const rd_doc *doc, int shared);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `rc_defer *` |  |  |
| `L` | `rc_layout *` |  |  |
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `shared` | `int` |  |  |

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="defer_flush"></a>

### `defer_flush`

`function` | [gui/bui_shared.h:625](../../gui/bui_shared.h#L625)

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

`function` | [gui/bui_shared.h:628](../../gui/bui_shared.h#L628)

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

`function` | [gui/bui_shared.h:630](../../gui/bui_shared.h#L630)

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

<a id="window_view"></a>

### `window_view`

`function` | [gui/bui_shared.h:637](../../gui/bui_shared.h#L637)

```c
browser_window *window_view(const browser_window *w);
```

A copy of the window for a layout of a part of it.

It holds the profile's key and every address the window does: free it with window_view_free, which wipes it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `browser_window *`

*Called by:* [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="window_view_free"></a>

### `window_view_free`

`function` | [gui/bui_shared.h:638](../../gui/bui_shared.h#L638)

```c
void window_view_free(browser_window *v);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `browser_window *` |  |  |

*Called by:* [`approximation`](gui.bui_docflow.c.md#approximation)

---

<a id="layout_bfc"></a>

### `layout_bfc`

`function` | [gui/bui_shared.h:639](../../gui/bui_shared.h#L639)

```c
double layout_bfc(cairo_t *cr, const browser_window *w, rc_layout *L, const rd_doc *doc, size_t start, size_t end, int key, int fbx, double col_w, double top, int valign);
```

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

`function` | [gui/bui_shared.h:643](../../gui/bui_shared.h#L643)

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

`function` | [gui/bui_shared.h:647](../../gui/bui_shared.h#L647)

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

`function` | [gui/bui_shared.h:649](../../gui/bui_shared.h#L649)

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

`function` | [gui/bui_shared.h:650](../../gui/bui_shared.h#L650)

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

<a id="float_place_whole"></a>

### `float_place_whole`

`function` | [gui/bui_shared.h:655](../../gui/bui_shared.h#L655)

```c
size_t float_place_whole(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t i, size_t j);
```

Places the float that starts at run i and holds floats of its own (an infobox, a panel of columns) by the float rules of CSS 2.1 9.5.1, its content laid out as one formatting context, and leaves the flow where it was.

One past its runs, or i when this is not such a float or part of it is elsewhere in the page.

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
| `i` | `size_t` |  |  |
| `j` | `size_t` |  |  |

**Returns:** `size_t`

*Called by:* [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="defer_col_shrink_w"></a>

### `defer_col_shrink_w`

`function` | [gui/bui_shared.h:657](../../gui/bui_shared.h#L657)

```c
double defer_col_shrink_w(cairo_t *cr, const browser_window *w, const ui_theme *th, const rd_doc *doc, const rc_defer_col *dc, double ctx_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `th` | `ui_theme *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `dc` | `rc_defer_col *` |  |  |
| `ctx_w` | `double` |  |  |

**Returns:** `double`

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole)

---

<a id="holds"></a>

### `holds`

`function` | [gui/bui_shared.h:660](../../gui/bui_shared.h#L660)

```c
* beside what the line already holds (CSS 2.1 9.5.1). 0 with nothing changed when it does not. */ int float_beside_line(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |

**Returns:** `* beside what the line already`

*Called by:* [`bm_search`](src.bookmarks.c.md#bm_search)

---

<a id="float_band_begin"></a>

### `float_band_begin`

`function` | [gui/bui_shared.h:663](../../gui/bui_shared.h#L663)

```c
int float_band_begin(rc_state *s, const rd_doc *doc, size_t i, size_t j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `j` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="float_band_place"></a>

### `float_band_place`

`function` | [gui/bui_shared.h:664](../../gui/bui_shared.h#L664)

```c
void float_band_place(cairo_t *cr, const browser_window *w, rc_layout *L, rc_state *s, const ui_theme *th, double content_w, const rd_doc *doc, size_t i, size_t j, int band_box, int under);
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
| `i` | `size_t` |  |  |
| `j` | `size_t` |  |  |
| `band_box` | `int` |  |  |
| `under` | `int` |  |  |

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="nested_stop"></a>

### `nested_stop`

`function` | [gui/bui_shared.h:666](../../gui/bui_shared.h#L666)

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

`function` | [gui/bui_shared.h:667](../../gui/bui_shared.h#L667)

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

`function` | [gui/bui_shared.h:670](../../gui/bui_shared.h#L670)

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

`function` | [gui/bui_shared.h:674](../../gui/bui_shared.h#L674)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="reconcile_boxes"></a>

### `reconcile_boxes`

`function` | [gui/bui_shared.h:677](../../gui/bui_shared.h#L677)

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

*Called by:* [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`flow_line_atom`](gui.bui_bfc.c.md#flow_line_atom), [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="oof_static_note"></a>

### `oof_static_note`

`function` | [gui/bui_shared.h:682](../../gui/bui_shared.h#L682)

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

`function` `const` | [gui/bui_shared.h:685](../../gui/bui_shared.h#L685)

```c
const pv_cont_def *flex_container_of(const rd_doc *doc, int box);
```

The flex container whose own box is `box`, or NULL.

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

`function` | [gui/bui_shared.h:687](../../gui/bui_shared.h#L687)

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

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`float_place_whole`](gui.bui_bfc.c.md#float_place_whole), [`defer_flush`](gui.bui_defer.c.md#defer_flush)

---

<a id="inline_box_is_open"></a>

### `inline_box_is_open`

`function` | [gui/bui_shared.h:688](../../gui/bui_shared.h#L688)

```c
int inline_box_is_open(const rc_state *s, int bid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="oof_static_xy"></a>

### `oof_static_xy`

`function` | [gui/bui_shared.h:689](../../gui/bui_shared.h#L689)

```c
void oof_static_xy(const rd_doc *doc, const rc_state *s, const ui_theme *th, double content_w, const pv_box_def *root, double *x, double *y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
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

`function` | [gui/bui_shared.h:691](../../gui/bui_shared.h#L691)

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

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush)

---

<a id="table_outer_box"></a>

### `table_outer_box`

`function` | [gui/bui_shared.h:692](../../gui/bui_shared.h#L692)

```c
int table_outer_box(const rd_doc *doc, const pv_cont_def *cd, size_t start, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `cd` | `pv_cont_def *` |  |  |
| `start` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`cont_bound_box`](gui.bui_items.c.md#cont_bound_box)

---

<a id="band_shared_box"></a>

### `band_shared_box`

`function` | [gui/bui_shared.h:693](../../gui/bui_shared.h#L693)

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

*Called by:* [`layout_container`](gui.bui_container.c.md#layout_container), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="runs_share_float"></a>

### `runs_share_float`

`function` | [gui/bui_shared.h:695](../../gui/bui_shared.h#L695)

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

`function` | [gui/bui_shared.h:696](../../gui/bui_shared.h#L696)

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

*Called by:* [`float_beside_line`](gui.bui_bfc.c.md#float_beside_line), [`defer_flush`](gui.bui_defer.c.md#defer_flush)

---

<a id="layout_doc"></a>

### `layout_doc`

`function` | [gui/bui_shared.h:701](../../gui/bui_shared.h#L701)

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

*Called by:* [`layout_bfc`](gui.bui_bfc.c.md#layout_bfc), [`approximation`](gui.bui_docflow.c.md#approximation), [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`hit_layout`](gui.bui_hit.c.md#hit_layout)

---

<a id="position_doc"></a>

### `position_doc`

`function` | [gui/bui_shared.h:703](../../gui/bui_shared.h#L703)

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

*Called by:* [`ui_dump_layout`](gui.bui_export.c.md#ui_dump_layout), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`hit_layout`](gui.bui_hit.c.md#hit_layout)

---

<a id="defer_root_of"></a>

### `defer_root_of`

`function` | [gui/bui_shared.h:705](../../gui/bui_shared.h#L705)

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

`function` | [gui/bui_shared.h:706](../../gui/bui_shared.h#L706)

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

*Called by:* [`first`](gui.bui_export.c.md#first), [`frag_in_pass`](gui.bui_stack.c.md#frag_in_pass)

---

<a id="input_box_width"></a>

### `input_box_width`

`function` | [gui/bui_shared.h:707](../../gui/bui_shared.h#L707)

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

`function` | [gui/bui_shared.h:708](../../gui/bui_shared.h#L708)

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

`function` | [gui/bui_shared.h:709](../../gui/bui_shared.h#L709)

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

`function` | [gui/bui_shared.h:710](../../gui/bui_shared.h#L710)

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

`function` | [gui/bui_shared.h:711](../../gui/bui_shared.h#L711)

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

`function` | [gui/bui_shared.h:712](../../gui/bui_shared.h#L712)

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

`function` | [gui/bui_shared.h:713](../../gui/bui_shared.h#L713)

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

<a id="control_on_line"></a>

### `control_on_line`

`function` | [gui/bui_shared.h:714](../../gui/bui_shared.h#L714)

```c
int control_on_line(const rc_state *s, const rd_doc *doc, size_t i, size_t end);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `i` | `size_t` |  |  |
| `end` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`reconcile_nested_run`](gui.bui_boxes.c.md#reconcile_nested_run)

---

<a id="control_atom_width"></a>

### `control_atom_width`

`function` | [gui/bui_shared.h:715](../../gui/bui_shared.h#L715)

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

*Called by:* [`reconcile_nested_run`](gui.bui_boxes.c.md#reconcile_nested_run), [`layout_doc`](gui.bui_oof.c.md#layout_doc)

---

<a id="control_pad"></a>

### `control_pad`

`function` | [gui/bui_shared.h:716](../../gui/bui_shared.h#L716)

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

`function` | [gui/bui_shared.h:717](../../gui/bui_shared.h#L717)

```c
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |

*Called by:* [`files_paint`](gui.bui_files.c.md#files_paint), [`files_width`](gui.bui_files.c.md#files_width), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced), [`box`](gui.bui_stack.c.md#box)

---

<a id="button_box_width"></a>

### `button_box_width`

`function` | [gui/bui_shared.h:718](../../gui/bui_shared.h#L718)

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

`function` | [gui/bui_shared.h:720](../../gui/bui_shared.h#L720)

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

<a id="bui_draw_picture"></a>

### `bui_draw_picture`

`function` | [gui/bui_shared.h:725](../../gui/bui_shared.h#L725)

```c
void bui_draw_picture(cairo_t *cr, cairo_surface_t *img, double nat_w, double nat_h, const cairo_matrix_t *box, double dw, double dh, int nearest);
```

Paints a picture of nat_w x nat_h under the current matrix, inside the clip already set: the box of dw x dh whose matrix was `box`.

On screen the resampled pixels are retained (spec/scaled_picture.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `img` | `cairo_surface_t *` |  |  |
| `nat_w` | `double` |  |  |
| `nat_h` | `double` |  |  |
| `box` | `cairo_matrix_t *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |
| `nearest` | `int` |  |  |

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box)

---

<a id="blit_image_box"></a>

### `blit_image_box`

`function` | [gui/bui_shared.h:727](../../gui/bui_shared.h#L727)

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

`function` | [gui/bui_shared.h:729](../../gui/bui_shared.h#L729)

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

`function` | [gui/bui_shared.h:731](../../gui/bui_shared.h#L731)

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

`function` | [gui/bui_shared.h:733](../../gui/bui_shared.h#L733)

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

`function` | [gui/bui_shared.h:734](../../gui/bui_shared.h#L734)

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

`function` | [gui/bui_shared.h:737](../../gui/bui_shared.h#L737)

```c
int video_play(browser_window *w, const char *m3u8_url, const char *self, const char *csp, int scripted);
```

self and csp: the document that holds the video and its policies (NULL: none); scripted: its script named the address, not a <video>.

1: they refuse it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `m3u8_url` | `char *` |  |  |
| `self` | `char *` |  |  |
| `csp` | `char *` |  |  |
| `scripted` | `int` |  |  |

**Returns:** `int`

---

<a id="video_seek_to"></a>

### `video_seek_to`

`function` | [gui/bui_shared.h:738](../../gui/bui_shared.h#L738)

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

`function` | [gui/bui_shared.h:739](../../gui/bui_shared.h#L739)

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

`function` | [gui/bui_shared.h:740](../../gui/bui_shared.h#L740)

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

`function` | [gui/bui_shared.h:741](../../gui/bui_shared.h#L741)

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

`function` | [gui/bui_shared.h:742](../../gui/bui_shared.h#L742)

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

`function` | [gui/bui_shared.h:743](../../gui/bui_shared.h#L743)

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

`function` | [gui/bui_shared.h:744](../../gui/bui_shared.h#L744)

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

`function` | [gui/bui_shared.h:746](../../gui/bui_shared.h#L746)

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

*Called by:* [`video_at_point`](gui.bui_hit.c.md#video_at_point), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="paint_mse_frame"></a>

### `paint_mse_frame`

`function` | [gui/bui_shared.h:748](../../gui/bui_shared.h#L748)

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

`function` | [gui/bui_shared.h:750](../../gui/bui_shared.h#L750)

```c
int mse_timeout(browser_window *w, uint64_t now);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`lock_step`](gui.bui_unlock.c.md#lock_step)

---

<a id="mse_step"></a>

### `mse_step`

`function` | [gui/bui_shared.h:751](../../gui/bui_shared.h#L751)

```c
void mse_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="paint_media_bar"></a>

### `paint_media_bar`

`function` | [gui/bui_shared.h:752](../../gui/bui_shared.h#L752)

```c
void paint_media_bar(cairo_t *cr, browser_window *w, const rd_block *blk, double x, double y, double wd, double h);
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

*Called by:* [`paint_video_row`](gui.bui_media.c.md#paint_video_row)

---

<a id="media_bar_press"></a>

### `media_bar_press`

`function` | [gui/bui_shared.h:753](../../gui/bui_shared.h#L753)

```c
int media_bar_press(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="media_bars_stale"></a>

### `media_bars_stale`

`function` | [gui/bui_shared.h:754](../../gui/bui_shared.h#L754)

```c
int media_bars_stale(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="blit_video_frame"></a>

### `blit_video_frame`

`function` | [gui/bui_shared.h:755](../../gui/bui_shared.h#L755)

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

<a id="place_object"></a>

### `place_object`

`function` | [gui/bui_shared.h:757](../../gui/bui_shared.h#L757)

```c
void place_object(cairo_t *cr, const rd_block *blk, int unset, double nw, double nh, double dw, double dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `blk` | `rd_block *` |  |  |
| `unset` | `int` |  |  |
| `nw` | `double` |  |  |
| `nh` | `double` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Called by:* [`paint_video_row`](gui.bui_media.c.md#paint_video_row), [`paint_mse_frame`](gui.bui_mse.c.md#paint_mse_frame)

---

<a id="paint_video_row"></a>

### `paint_video_row`

`function` | [gui/bui_shared.h:758](../../gui/bui_shared.h#L758)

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

`function` | [gui/bui_shared.h:760](../../gui/bui_shared.h#L760)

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

`function` | [gui/bui_shared.h:761](../../gui/bui_shared.h#L761)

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

*Called by:* [`video_at_point`](gui.bui_hit.c.md#video_at_point)

---

<a id="align_inline_boxes"></a>

### `align_inline_boxes`

`function` | [gui/bui_shared.h:762](../../gui/bui_shared.h#L762)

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

`function` | [gui/bui_shared.h:763](../../gui/bui_shared.h#L763)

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

`function` | [gui/bui_shared.h:764](../../gui/bui_shared.h#L764)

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

*Called by:* [`paint_box_borders`](gui.bui_border.c.md#paint_box_borders), [`paint_button_face`](gui.bui_control.c.md#paint_button_face), [`box_path`](gui.bui_paint.c.md#box_path), [`paint_box_decoration`](gui.bui_paint.c.md#paint_box_decoration), [`upstream`](gui.bui_paint.c.md#upstream)

---

<a id="box_path"></a>

### `box_path`

`function` | [gui/bui_shared.h:766](../../gui/bui_shared.h#L766)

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

`function` | [gui/bui_shared.h:767](../../gui/bui_shared.h#L767)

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

`function` | [gui/bui_shared.h:769](../../gui/bui_shared.h#L769)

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

`function` | [gui/bui_shared.h:773](../../gui/bui_shared.h#L773)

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

`function` | [gui/bui_shared.h:774](../../gui/bui_shared.h#L774)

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

`function` | [gui/bui_shared.h:776](../../gui/bui_shared.h#L776)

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

*Called by:* [`limits`](gui.bui_stack.c.md#limits), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="fip_clear_hits"></a>

### `fip_clear_hits`

`function` | [gui/bui_shared.h:779](../../gui/bui_shared.h#L779)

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

`function` | [gui/bui_shared.h:780](../../gui/bui_shared.h#L780)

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

`function` | [gui/bui_shared.h:781](../../gui/bui_shared.h#L781)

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

`function` | [gui/bui_shared.h:782](../../gui/bui_shared.h#L782)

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

*Called by:* [`box`](gui.bui_stack.c.md#box), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="paint_content_row_ex"></a>

### `paint_content_row_ex`

`function` | [gui/bui_shared.h:785](../../gui/bui_shared.h#L785)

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

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="ov_box_clips"></a>

### `ov_box_clips`

`function` | [gui/bui_shared.h:788](../../gui/bui_shared.h#L788)

```c
int ov_box_clips(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`defer_flush`](gui.bui_defer.c.md#defer_flush), [`flex_item_min_main`](gui.bui_minsize.c.md#flex_item_min_main), [`grid_solve_columns`](gui.bui_minsize.c.md#grid_solve_columns), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="box_is_transformed"></a>

### `box_is_transformed`

`function` | [gui/bui_shared.h:789](../../gui/bui_shared.h#L789)

```c
int box_is_transformed(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`page`](gui.bui_docflow.c.md#page)

---

<a id="box_transform_matrix"></a>

### `box_transform_matrix`

`function` | [gui/bui_shared.h:790](../../gui/bui_shared.h#L790)

```c
int box_transform_matrix(const pv_box_def *def, double box_x, double box_y, double box_w, double box_h, cairo_matrix_t *m);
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

**Returns:** `int`

*Called by:* [`page`](gui.bui_docflow.c.md#page), [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin)

---

<a id="repl_fx_begin"></a>

### `repl_fx_begin`

`function` | [gui/bui_shared.h:794](../../gui/bui_shared.h#L794)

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

`function` | [gui/bui_shared.h:796](../../gui/bui_shared.h#L796)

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

`function` | [gui/bui_shared.h:798](../../gui/bui_shared.h#L798)

```c
* percentage width of it is its content width (CSS 2.1 10.3.2, box-sizing honoured). flexed: content_w is * already the used width a flex container gave it. */ int repl_is_oof_root(const rd_doc *doc,
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `CSS` |  |  |  |
| `honoured` | `box-sizing` |  |  |

**Returns:** `* percentage`

*Called by:* [`layout_float_band`](gui.bui_oof.c.md#layout_float_band)

---

<a id="repl_avail"></a>

### `repl_avail`

`function` | [gui/bui_shared.h:801](../../gui/bui_shared.h#L801)

```c
double repl_avail(const rd_doc *doc, const rd_block *b, const repl_edges *e, double content_w, int flexed);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `b` | `rd_block *` |  |  |
| `e` | `repl_edges *` |  |  |
| `content_w` | `double` |  |  |
| `flexed` | `int` |  |  |

**Returns:** `double`

*Called by:* [`paint_image_row`](gui.bui_docflow.c.md#paint_image_row), [`place_inline_replaced`](gui.bui_flow.c.md#place_inline_replaced)

---

<a id="repl_row_shift"></a>

### `repl_row_shift`

`function` | [gui/bui_shared.h:802](../../gui/bui_shared.h#L802)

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

`function` | [gui/bui_shared.h:803](../../gui/bui_shared.h#L803)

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

`function` | [gui/bui_shared.h:805](../../gui/bui_shared.h#L805)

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

`function` | [gui/bui_shared.h:806](../../gui/bui_shared.h#L806)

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

`function` | [gui/bui_shared.h:807](../../gui/bui_shared.h#L807)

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

`function` | [gui/bui_shared.h:808](../../gui/bui_shared.h#L808)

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

<a id="valign_half_ex"></a>

### `valign_half_ex`

`function` | [gui/bui_shared.h:809](../../gui/bui_shared.h#L809)

```c
double valign_half_ex(const rc_state *s);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `rc_state *` |  |  |

**Returns:** `double`

---

<a id="valign_raise_atom"></a>

### `valign_raise_atom`

`function` | [gui/bui_shared.h:810](../../gui/bui_shared.h#L810)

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

`function` | [gui/bui_shared.h:811](../../gui/bui_shared.h#L811)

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

`function` | [gui/bui_shared.h:812](../../gui/bui_shared.h#L812)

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

`function` | [gui/bui_shared.h:813](../../gui/bui_shared.h#L813)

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

`function` | [gui/bui_shared.h:814](../../gui/bui_shared.h#L814)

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

`function` | [gui/bui_shared.h:815](../../gui/bui_shared.h#L815)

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

`function` | [gui/bui_shared.h:817](../../gui/bui_shared.h#L817)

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

*Called by:* [`iscroll_reveal`](gui.bui_iscroll.c.md#iscroll_reveal)

---

<a id="iscroll_container"></a>

### `iscroll_container`

`function` | [gui/bui_shared.h:818](../../gui/bui_shared.h#L818)

```c
int iscroll_container(const pv_box_def *d);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `d` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`children`](gui.bui_boxes.c.md#children), [`layout_container`](gui.bui_container.c.md#layout_container)

---

<a id="iscroll_out_of_view"></a>

### `iscroll_out_of_view`

`function` | [gui/bui_shared.h:820](../../gui/bui_shared.h#L820)

```c
int iscroll_out_of_view(const rc_view *v, double top, double h);
```

Nothing of [top, top + h) is in sight / y is out of sight.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `rc_view *` |  |  |
| `top` | `double` |  |  |
| `h` | `double` |  |  |

**Returns:** `int`

*Called by:* [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="iscroll_misses"></a>

### `iscroll_misses`

`function` | [gui/bui_shared.h:821](../../gui/bui_shared.h#L821)

```c
int iscroll_misses(const rc_view *v, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `v` | `rc_view *` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="iscroll_apply"></a>

### `iscroll_apply`

`function` | [gui/bui_shared.h:824](../../gui/bui_shared.h#L824)

```c
int iscroll_apply(const browser_window *w, rc_layout *L, int fresh);
```

Moves what each scroll container of the laid-out page holds to its offset; 1 when something moved. fresh: the layout was just made.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `fresh` | `int` |  |  |

**Returns:** `int`

*Called by:* [`position_doc`](gui.bui_docflow.c.md#position_doc), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`pane_wheel`](gui.bui_pane.c.md#pane_wheel)

---

<a id="iscroll_views"></a>

### `iscroll_views`

`function` | [gui/bui_shared.h:826](../../gui/bui_shared.h#L826)

```c
void iscroll_views(const browser_window *w, rc_layout *L);
```

What each container leaves in sight, again: something else moved the finished layout.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`sticky_apply`](gui.bui_sticky.c.md#sticky_apply)

---

<a id="page_layout_count"></a>

### `page_layout_count`

`function` | [gui/bui_shared.h:828](../../gui/bui_shared.h#L828)

```c
size_t page_layout_count(const rc_layout *L);
```

Every layout of a page: its own (i = 0, *anchor = -1) and those of its out-of-flow boxes, *dy down.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |

**Returns:** `size_t`

*Called by:* [`sticky_apply`](gui.bui_sticky.c.md#sticky_apply)

---

<a id="page_layout_at"></a>

### `page_layout_at`

`function` | [gui/bui_shared.h:829](../../gui/bui_shared.h#L829)

```c
rc_layout *page_layout_at(rc_layout *L, size_t i, int *anchor, double *dy);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `i` | `size_t` |  |  |
| `anchor` | `int *` |  |  |
| `dy` | `double *` |  |  |

**Returns:** `rc_layout *`

*Called by:* [`sticky_apply`](gui.bui_sticky.c.md#sticky_apply)

---

<a id="sticky_apply"></a>

### `sticky_apply`

`function` | [gui/bui_shared.h:832](../../gui/bui_shared.h#L832)

```c
int sticky_apply(const browser_window *w, rc_layout *L, double view_top, double view_h);
```

Moves the sticky boxes to where a window showing [view_top, view_top + view_h) of the page keeps them; 1 when something moved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `view_top` | `double` |  |  |
| `view_h` | `double` |  |  |

**Returns:** `int`

*Called by:* [`position_doc`](gui.bui_docflow.c.md#position_doc), [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`pane_wheel`](gui.bui_pane.c.md#pane_wheel)

---

<a id="iscroll_by"></a>

### `iscroll_by`

`function` | [gui/bui_shared.h:834](../../gui/bui_shared.h#L834)

```c
int iscroll_by(browser_window *w, double px, double py, double delta, int animate);
```

Scrolls the innermost container under the point that can still move by delta: 0 = none, the page's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `delta` | `double` |  |  |
| `animate` | `int` |  |  |

**Returns:** `int`

---

<a id="iscroll_move"></a>

### `iscroll_move`

`function` | [gui/bui_shared.h:836](../../gui/bui_shared.h#L836)

```c
int iscroll_move(browser_window *w, rc_layout *L, int bid, double delta);
```

The same at once, for box bid of a layout that is not the window's: only the offset is set.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Called by:* [`pane_wheel`](gui.bui_pane.c.md#pane_wheel)

---

<a id="iscroll_step"></a>

### `iscroll_step`

`function` | [gui/bui_shared.h:837](../../gui/bui_shared.h#L837)

```c
void iscroll_step(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="iscroll_page"></a>

### `iscroll_page`

`function` | [gui/bui_shared.h:839](../../gui/bui_shared.h#L839)

```c
void iscroll_page(browser_window *w);
```

Forgets the offsets of the previous document.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame)

---

<a id="iscroll_settle"></a>

### `iscroll_settle`

`function` | [gui/bui_shared.h:841](../../gui/bui_shared.h#L841)

```c
void iscroll_settle(browser_window *w, const rc_layout *L);
```

What the content left of an offset asked for: the page never keeps one past its end.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`layout_for_frame`](gui.bui_frame.c.md#layout_for_frame)

---

<a id="iscroll_request"></a>

### `iscroll_request`

`function` | [gui/bui_shared.h:843](../../gui/bui_shared.h#L843)

```c
void iscroll_request(browser_window *w, const dom_node_id *pairs, size_t n);
```

n (node, offset) pairs a script asked for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `pairs` | `dom_node_id *` |  |  |
| `n` | `size_t` |  |  |

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth)

---

<a id="iscroll_reveal"></a>

### `iscroll_reveal`

`function` | [gui/bui_shared.h:846](../../gui/bui_shared.h#L846)

```c
int iscroll_reveal(browser_window *w, rc_layout *L, const srq_req *r, const dom_node_id *h, double *top, double *bottom);
```

Brings [*top, *bottom] of the element the request names into view inside every container around it, and moves both to where that leaves it.

1 when a container moved.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `srq_req *` |  |  |
| `h` | `dom_node_id *` |  |  |
| `top` | `double *` |  |  |
| `bottom` | `double *` |  |  |

**Returns:** `int`

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth)

---

<a id="iscroll_press"></a>

### `iscroll_press`

`function` | [gui/bui_shared.h:849](../../gui/bui_shared.h#L849)

```c
int iscroll_press(browser_window *w);
```

A press on that thumb takes hold of it (1); the pointer then carries it until released.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="iscroll_drag_to"></a>

### `iscroll_drag_to`

`function` | [gui/bui_shared.h:850](../../gui/bui_shared.h#L850)

```c
void iscroll_drag_to(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="iscroll_paint_thumb"></a>

### `iscroll_paint_thumb`

`function` | [gui/bui_shared.h:851](../../gui/bui_shared.h#L851)

```c
void iscroll_paint_thumb(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="box_at_point"></a>

### `box_at_point`

`function` | [gui/bui_shared.h:853](../../gui/bui_shared.h#L853)

```c
int box_at_point(browser_window *w, double px, double py);
```

The innermost box under the point (pv_box_def index), or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

*Called by:* [`iscroll_by`](gui.bui_iscroll.c.md#iscroll_by)

---

<a id="row_owner_block_id"></a>

### `row_owner_block_id`

`function` | [gui/bui_shared.h:854](../../gui/bui_shared.h#L854)

```c
int row_owner_block_id(const rc_layout *L, const rc_row *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex), [`fragment`](gui.bui_stack.c.md#fragment), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub), [`sticky_apply`](gui.bui_sticky.c.md#sticky_apply), [`frag_matrix`](gui.bui_xform.c.md#frag_matrix)

---

<a id="ov_reconcile_box"></a>

### `ov_reconcile_box`

`function` | [gui/bui_shared.h:856](../../gui/bui_shared.h#L856)

```c
void ov_reconcile_box(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop, const rc_layout *L, double origin, double left);
```

The same for the decoration of box block_id: its own clip-path counts, its overflow does not.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `w` | `browser_window *` |  |  |
| `block_id` | `int` |  |  |
| `stop` | `int` |  |  |
| `L` | `rc_layout *` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="ov_reconcile"></a>

### `ov_reconcile`

`function` | [gui/bui_shared.h:858](../../gui/bui_shared.h#L858)

```c
void ov_reconcile(cairo_t *cr, int *clip_stack, int *clip_depth, const browser_window *w, int block_id, int stop, const rc_layout *L, double origin, double left);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `clip_stack` | `int *` |  |  |
| `clip_depth` | `int *` |  |  |
| `w` | `browser_window *` |  |  |
| `block_id` | `int` |  |  |
| `stop` | `int` |  |  |
| `L` | `rc_layout *` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="ov_box_bounds"></a>

### `ov_box_bounds`

`function` | [gui/bui_shared.h:861](../../gui/bui_shared.h#L861)

```c
int ov_box_bounds(const rd_doc *doc, const rc_layout *L, int bid, rc_box *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `L` | `rc_layout *` |  |  |
| `bid` | `int` |  |  |
| `out` | `rc_box *` |  |  |

**Returns:** `int`

*Called by:* [`flow_matrix`](gui.bui_xform.c.md#flow_matrix)

---

<a id="flow_matrix"></a>

### `flow_matrix`

`function` | [gui/bui_shared.h:864](../../gui/bui_shared.h#L864)

```c
int flow_matrix(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, cairo_matrix_t *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Called by:* [`page`](gui.bui_docflow.c.md#page), [`first`](gui.bui_export.c.md#first), [`geom_from_layout`](gui.bui_frame.c.md#geom_from_layout), [`bui_pop_group_composite`](gui.bui_stack.c.md#bui_pop_group_composite), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="flow_unproject"></a>

### `flow_unproject`

`function` | [gui/bui_shared.h:866](../../gui/bui_shared.h#L866)

```c
int flow_unproject(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double *px, double *py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `px` | `double *` |  |  |
| `py` | `double *` |  |  |

**Returns:** `int`

---

<a id="frag_matrix"></a>

### `frag_matrix`

`function` | [gui/bui_shared.h:868](../../gui/bui_shared.h#L868)

```c
int frag_matrix(const browser_window *w, const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double origin, cairo_matrix_t *m);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |
| `f` | `rc_frag *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="cull_band"></a>

### `cull_band`

`function` | [gui/bui_shared.h:870](../../gui/bui_shared.h#L870)

```c
void cull_band(const cairo_matrix_t *m, double left, double page_w, double *y, double *h);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `m` | `cairo_matrix_t *` |  |  |
| `left` | `double` |  |  |
| `page_w` | `double` |  |  |
| `y` | `double *` |  |  |
| `h` | `double *` |  |  |

*Called by:* [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="flow_span_shown"></a>

### `flow_span_shown`

`function` | [gui/bui_shared.h:871](../../gui/bui_shared.h#L871)

```c
int flow_span_shown(const browser_window *w, const rc_layout *L, int id, int stop, double left, double origin, double page_w, double y, double h, double ink, double top, double band_h, cairo_matrix_t *m)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `id` | `int` |  |  |
| `stop` | `int` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `page_w` | `double` |  |  |
| `y` | `double` |  |  |
| `h` | `double` |  |  |
| `ink` | `double` |  |  |
| `top` | `double` |  |  |
| `band_h` | `double` |  |  |
| `m` | `cairo_matrix_t *` |  |  |

**Returns:** `int`

*Called by:* [`paint_nested_children`](gui.bui_stack.c.md#paint_nested_children), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="box_forms_stacking_context"></a>

### `box_forms_stacking_context`

`function` | [gui/bui_shared.h:874](../../gui/bui_shared.h#L874)

```c
int box_forms_stacking_context(const pv_box_def *def);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |

**Returns:** `int`

*Called by:* [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin)

---

<a id="bui_paint_backdrop_blur"></a>

### `bui_paint_backdrop_blur`

`function` | [gui/bui_shared.h:875](../../gui/bui_shared.h#L875)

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

<a id="motion_document"></a>

### `motion_document`

`function` | [gui/bui_shared.h:882](../../gui/bui_shared.h#L882)

```c
void motion_document(browser_window *w);
```

gui/bui_motion.c (spec/motion.md 4): the clock of CSS animations and transitions.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`set_doc`](gui.bui_load.c.md#set_doc)

---

<a id="motion_forget"></a>

### `motion_forget`

`function` | [gui/bui_shared.h:883](../../gui/bui_shared.h#L883)

```c
void motion_forget(browser_window *w);
```

w->doc has just changed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clear_doc`](gui.bui_load.c.md#clear_doc)

---

<a id="motion_frame"></a>

### `motion_frame`

`function` | [gui/bui_shared.h:884](../../gui/bui_shared.h#L884)

```c
int motion_frame(browser_window *w);
```

the next document is another page

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="motion_background"></a>

### `motion_background`

`function` | [gui/bui_shared.h:885](../../gui/bui_shared.h#L885)

```c
void motion_background(const pv_box_def *def, rc_box *bx);
```

what this frame shows; 1 while something moves

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |
| `bx` | `rc_box *` |  |  |

*Called by:* [`limits`](gui.bui_stack.c.md#limits), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows)

---

<a id="box_alpha_now"></a>

### `box_alpha_now`

`function` | [gui/bui_shared.h:886](../../gui/bui_shared.h#L886)

```c
double box_alpha_now(const pv_box_def *def);
```

bx with the background def shows now

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `def` | `pv_box_def *` |  |  |

**Returns:** `double`

*Called by:* [`bui_pop_group_composite`](gui.bui_stack.c.md#bui_pop_group_composite)

---

<a id="flow_group_open"></a>

### `flow_group_open`

`function` | [gui/bui_shared.h:887](../../gui/bui_shared.h#L887)

```c
int flow_group_open(cairo_t *cr, browser_window *w, int box, int stop, flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="flow_group_open_self"></a>

### `flow_group_open_self`

`function` | [gui/bui_shared.h:888](../../gui/bui_shared.h#L888)

```c
int flow_group_open_self(cairo_t *cr, browser_window *w, int box, flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `box` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

---

<a id="flow_root_open"></a>

### `flow_root_open`

`function` | [gui/bui_shared.h:889](../../gui/bui_shared.h#L889)

```c
int flow_root_open(cairo_t *cr, browser_window *w, int root, flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `root` | `int` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="flow_group_close"></a>

### `flow_group_close`

`function` | [gui/bui_shared.h:890](../../gui/bui_shared.h#L890)

```c
void flow_group_close(cairo_t *cr, browser_window *w, const flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `flow_fade *` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="flow_row_open"></a>

### `flow_row_open`

`function` | [gui/bui_shared.h:891](../../gui/bui_shared.h#L891)

```c
int flow_row_open(cairo_t *cr, browser_window *w, const rc_row *r, int box, int stop, double ry, flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `r` | `rc_row *` |  |  |
| `box` | `int` |  |  |
| `stop` | `int` |  |  |
| `ry` | `double` |  |  |
| `f` | `flow_fade *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="flow_row_close"></a>

### `flow_row_close`

`function` | [gui/bui_shared.h:892](../../gui/bui_shared.h#L892)

```c
void flow_row_close(cairo_t *cr, browser_window *w, const flow_fade *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `f` | `flow_fade *` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first), [`paint_oof_sub`](gui.bui_stack.c.md#paint_oof_sub)

---

<a id="bui_group_begin"></a>

### `bui_group_begin`

`function` | [gui/bui_shared.h:893](../../gui/bui_shared.h#L893)

```c
int bui_group_begin(cairo_t *cr, browser_window *w, int bid);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `bid` | `int` |  |  |

**Returns:** `int`

*Called by:* [`repl_fx_begin`](gui.bui_replaced.c.md#repl_fx_begin), [`limits`](gui.bui_stack.c.md#limits), [`paint_box_and_direct_rows`](gui.bui_stack.c.md#paint_box_and_direct_rows), [`paint_nested_children`](gui.bui_stack.c.md#paint_nested_children)

---

<a id="bui_group_end"></a>

### `bui_group_end`

`function` | [gui/bui_shared.h:894](../../gui/bui_shared.h#L894)

```c
void bui_group_end(cairo_t *cr, browser_window *w, int open, const rc_box *bx, double ox, double oy, const bui_mask_ctx *mc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `open` | `int` |  |  |
| `bx` | `rc_box *` |  |  |
| `ox` | `double` |  |  |
| `oy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Called by:* [`repl_fx_end`](gui.bui_replaced.c.md#repl_fx_end)

---

<a id="bui_pop_group_composite"></a>

### `bui_pop_group_composite`

`function` | [gui/bui_shared.h:896](../../gui/bui_shared.h#L896)

```c
void bui_pop_group_composite(cairo_t *cr, const pv_box_def *def, const rc_box *mbx, double mox, double moy, const bui_mask_ctx *mc);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `def` | `pv_box_def *` |  |  |
| `mbx` | `rc_box *` |  |  |
| `mox` | `double` |  |  |
| `moy` | `double` |  |  |
| `mc` | `bui_mask_ctx *` |  |  |

*Called by:* [`bui_group_end`](gui.bui_fade.c.md#bui_group_end)

---

<a id="paint_box_decoration_grouped"></a>

### `paint_box_decoration_grouped`

`function` | [gui/bui_shared.h:899](../../gui/bui_shared.h#L899)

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

*Called by:* [`limits`](gui.bui_stack.c.md#limits)

---

<a id="paint_box_and_direct_rows"></a>

### `paint_box_and_direct_rows`

`function` | [gui/bui_shared.h:901](../../gui/bui_shared.h#L901)

```c
void paint_box_and_direct_rows(cairo_t *cr, browser_window *w, const rc_layout *L, const rc_box *bx, double left, double origin, double content_w, double page_w, double content_top, double content_h, int stop, char *row_done)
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
| `stop` | `int` |  |  |
| `row_done` | `char *` |  |  |

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="behind_count"></a>

### `behind_count`

`function` | [gui/bui_shared.h:907](../../gui/bui_shared.h#L907)

```c
size_t behind_count(const browser_window *w, const rc_layout *L);
```

Positioned boxes painted before the flow (bt_behind_count): the first ones of the list.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |

**Returns:** `size_t`

*Called by:* [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout), [`paint_positioned_layer`](gui.bui_frame.c.md#paint_positioned_layer), [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="negz_owner_box"></a>

### `negz_owner_box`

`function` | [gui/bui_shared.h:908](../../gui/bui_shared.h#L908)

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

*Called by:* [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout), [`paint_structured`](gui.bui_frame.c.md#paint_structured), [`paint_owned_negz`](gui.bui_stack.c.md#paint_owned_negz), [`paint_positioned_one`](gui.bui_stack.c.md#paint_positioned_one)

---

<a id="pinned_dy_at"></a>

### `pinned_dy_at`

`function` | [gui/bui_shared.h:909](../../gui/bui_shared.h#L909)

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

`function` | [gui/bui_shared.h:911](../../gui/bui_shared.h#L911)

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

*Called by:* [`geom_from_layout`](gui.bui_frame.c.md#geom_from_layout)

---

<a id="positioned_unproject"></a>

### `positioned_unproject`

`function` | [gui/bui_shared.h:915](../../gui/bui_shared.h#L915)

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

<a id="frag_in_pass"></a>

### `frag_in_pass`

`function` | [gui/bui_shared.h:918](../../gui/bui_shared.h#L918)

```c
int frag_in_pass(const browser_window *w, const rc_layout *L, const rc_frag *f);
```

Whether fragment f (any of line r) belongs to the pass that is painting L (browser_window.frag_pass).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `f` | `rc_frag *` |  |  |

**Returns:** `int`

*Called by:* [`paint_content_row_ex`](gui.bui_paint.c.md#paint_content_row_ex)

---

<a id="row_in_pass"></a>

### `row_in_pass`

`function` | [gui/bui_shared.h:919](../../gui/bui_shared.h#L919)

```c
int row_in_pass(const browser_window *w, const rc_layout *L, const rc_row *r);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `r` | `rc_row *` |  |  |

**Returns:** `int`

*Called by:* [`first`](gui.bui_export.c.md#first)

---

<a id="box_within"></a>

### `box_within`

`function` | [gui/bui_shared.h:920](../../gui/bui_shared.h#L920)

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

*Called by:* [`frag_matrix`](gui.bui_xform.c.md#frag_matrix)

---

<a id="paint_oof_sub"></a>

### `paint_oof_sub`

`function` | [gui/bui_shared.h:921](../../gui/bui_shared.h#L921)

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

`function` | [gui/bui_shared.h:924](../../gui/bui_shared.h#L924)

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

*Called by:* [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout), [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="paint_owned_negz"></a>

### `paint_owned_negz`

`function` | [gui/bui_shared.h:928](../../gui/bui_shared.h#L928)

```c
void paint_owned_negz(cairo_t *cr, browser_window *w, const rc_layout *L, double left, double origin, double content_top, double content_h, double page_w, int owner);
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

---

<a id="paint_nested_children"></a>

### `paint_nested_children`

`function` | [gui/bui_shared.h:931](../../gui/bui_shared.h#L931)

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

`function` | [gui/bui_shared.h:936](../../gui/bui_shared.h#L936)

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

*Called by:* [`SRQ_SMOOTH`](gui.bui_hit.c.md#srq_smooth), [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`pane_geometry`](gui.bui_pane.c.md#pane_geometry)

---

<a id="paint_canvas_background"></a>

### `paint_canvas_background`

`function` | [gui/bui_shared.h:938](../../gui/bui_shared.h#L938)

```c
void paint_canvas_background(cairo_t *cr, rc_layout *L);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `L` | `rc_layout *` |  |  |

*Called by:* [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout), [`paint_structured`](gui.bui_frame.c.md#paint_structured)

---

<a id="paint_positioned_layer"></a>

### `paint_positioned_layer`

`function` | [gui/bui_shared.h:939](../../gui/bui_shared.h#L939)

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

*Called by:* [`paint_doc_layout`](gui.bui_export.c.md#paint_doc_layout)

---

<a id="gui_prof_now_ms"></a>

### `gui_prof_now_ms`

`function` | [gui/bui_shared.h:943](../../gui/bui_shared.h#L943)

```c
double gui_prof_now_ms(void);
```

**Returns:** `double`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`update_hover`](gui.browser_ui.c.md#update_hover), [`redraw`](gui.bui_events.c.md#redraw)

---

<a id="gui_prof_log"></a>

### `gui_prof_log`

`function` | [gui/bui_shared.h:944](../../gui/bui_shared.h#L944)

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

`function` | [gui/bui_shared.h:945](../../gui/bui_shared.h#L945)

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

`function` | [gui/bui_shared.h:947](../../gui/bui_shared.h#L947)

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

`function` | [gui/bui_shared.h:948](../../gui/bui_shared.h#L948)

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

`function` | [gui/bui_shared.h:950](../../gui/bui_shared.h#L950)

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

`function` | [gui/bui_shared.h:951](../../gui/bui_shared.h#L951)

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

---

<a id="live_frame_view"></a>

### `live_frame_view`

`function` `const` | [gui/bui_shared.h:953](../../gui/bui_shared.h#L953)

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

`function` | [gui/bui_shared.h:955](../../gui/bui_shared.h#L955)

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

`function` | [gui/bui_shared.h:957](../../gui/bui_shared.h#L957)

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

`function` | [gui/bui_shared.h:958](../../gui/bui_shared.h#L958)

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

`function` | [gui/bui_shared.h:959](../../gui/bui_shared.h#L959)

```c
void refresh_frame_images(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`frames_after_input`](gui.bui_hit.c.md#frames_after_input)

---

<a id="box_on_window"></a>

### `box_on_window`

`function` | [gui/bui_shared.h:961](../../gui/bui_shared.h#L961)

```c
int box_on_window(browser_window *w, dom_node_id node, double *x, double *y, double *bw, double *bh);
```

bui_inspect.c: where node is on the window; 0 when the layout has no box for it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `bw` | `double *` |  |  |
| `bh` | `double *` |  |  |

**Returns:** `int`

---

<a id="frame_doc_geometry"></a>

### `frame_doc_geometry`

`function` | [gui/bui_shared.h:963](../../gui/bui_shared.h#L963)

```c
int frame_doc_geometry(rd_doc *doc, int bw, int bh, jg_table *out);
```

The geometry of a frame document laid out in a bw x bh box, as its painter would.

0 / -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `doc` | `rd_doc *` |  |  |
| `bw` | `int` |  |  |
| `bh` | `int` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

---

<a id="frame_window_in"></a>

### `frame_window_in`

`function` | [gui/bui_shared.h:966](../../gui/bui_shared.h#L966)

```c
void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name);
```

fw = the private window of the frame `name` of outer's page, able to reach the frames inside it.

The caller frees fw->cur_top.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `fw` | `browser_window *` |  |  |
| `outer` | `browser_window *` |  |  |
| `doc` | `rd_doc *` |  |  |
| `name` | `char *` |  |  |

---

<a id="frame_href_token"></a>

### `frame_href_token`

`function` | [gui/bui_shared.h:968](../../gui/bui_shared.h#L968)

```c
int frame_href_token(const char *href);
```

The token in a freedom-frame: href, 0 = none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `href` | `char *` |  |  |

**Returns:** `int`

---

<a id="frame_href_abs"></a>

### `frame_href_abs`

`function` | [gui/bui_shared.h:970](../../gui/bui_shared.h#L970)

```c
int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]);
```

The name (fh_name_url) of the frame a freedom-frame: block shows.

0 when href is not one or this page has no frames.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |
| `URL_MAX_LEN` | `char abs[ + 1]` |  |  |

**Returns:** `int`

---

<a id="svg_embedded"></a>

### `svg_embedded`

`function` | [gui/bui_shared.h:973](../../gui/bui_shared.h#L973)

```c
int svg_embedded(const rd_block *b, char *url[SVG_EMBEDDED_MAX]);
```

fw = the private window of the frame `name` of outer's page, able to reach the frames inside it. * The caller frees fw->cur_top. void frame_window_in(browser_window *fw, const browser_window *outer, rd_doc *doc, const char *name); /* The token in a freedom-frame: href, 0 = none. int frame_href_token(const char *href); /* The name (fh_name_url) of the frame a freedom-frame: block shows.

0 when href is not one or this page has no frames. int frame_href_abs(const browser_window *w, const char *href, char abs[URL_MAX_LEN + 1]); /* bui_replaced.c: the data: pictures an inline <svg> embeds, when images are allowed; the caller frees each. define SVG_EMBEDDED_MAX 16

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `b` | `rd_block *` |  |  |
| `SVG_EMBEDDED_MAX` | `char *url[ ]` |  |  |

**Returns:** `int`

*Called by:* [`svg_picture_slots`](gui.bui_export.c.md#svg_picture_slots)

---

<a id="svg_picture_slots"></a>

### `svg_picture_slots`

`function` | [gui/bui_shared.h:975](../../gui/bui_shared.h#L975)

```c
void svg_picture_slots(browser_window *w);
```

bui_export.c: a waiting slot for each of those pictures the page has none for.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`load_bg_images`](gui.bui_fetch.c.md#load_bg_images)

---

<a id="frame_view_size"></a>

### `frame_view_size`

`function` | [gui/bui_shared.h:976](../../gui/bui_shared.h#L976)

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

`function` | [gui/bui_shared.h:977](../../gui/bui_shared.h#L977)

```c
void blit_frame_box(cairo_t *cr, browser_window *w, const rd_block *b, const ui_image *im, double dw, double dh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `im` | `ui_image *` |  |  |
| `dw` | `double` |  |  |
| `dh` | `double` |  |  |

*Called by:* [`blit_image_box`](gui.bui_docflow.c.md#blit_image_box)

---

<a id="repaint_frames_of"></a>

### `repaint_frames_of`

`function` | [gui/bui_shared.h:978](../../gui/bui_shared.h#L978)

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

`function` | [gui/bui_shared.h:979](../../gui/bui_shared.h#L979)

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

`function` `const` | [gui/bui_shared.h:980](../../gui/bui_shared.h#L980)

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

*Called by:* [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="hit_layout_done"></a>

### `hit_layout_done`

`function` | [gui/bui_shared.h:982](../../gui/bui_shared.h#L982)

```c
void hit_layout_done(rc_layout *own, int owned);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `own` | `rc_layout *` |  |  |
| `owned` | `int` |  |  |

*Called by:* [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="hit_scroll"></a>

### `hit_scroll`

`function` | [gui/bui_shared.h:983](../../gui/bui_shared.h#L983)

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

*Called by:* [`box_on_window`](gui.bui_inspect.c.md#box_on_window), [`input_at_point`](gui.bui_nav.c.md#input_at_point), [`pane_wheel`](gui.bui_pane.c.md#pane_wheel)

---

<a id="link_at_point"></a>

### `link_at_point`

`function` `const` | [gui/bui_shared.h:984](../../gui/bui_shared.h#L984)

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

*Called by:* [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="video_at_point"></a>

### `video_at_point`

`function` `const` | [gui/bui_shared.h:985](../../gui/bui_shared.h#L985)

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

`function` | [gui/bui_shared.h:987](../../gui/bui_shared.h#L987)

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

`function` `const` | [gui/bui_shared.h:990](../../gui/bui_shared.h#L990)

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

`function` | [gui/bui_shared.h:993](../../gui/bui_shared.h#L993)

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

`function` | [gui/bui_shared.h:994](../../gui/bui_shared.h#L994)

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

`function` | [gui/bui_shared.h:995](../../gui/bui_shared.h#L995)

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

`function` | [gui/bui_shared.h:996](../../gui/bui_shared.h#L996)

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

`function` | [gui/bui_shared.h:997](../../gui/bui_shared.h#L997)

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

`function` | [gui/bui_shared.h:998](../../gui/bui_shared.h#L998)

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

`function` `const` | [gui/bui_shared.h:1000](../../gui/bui_shared.h#L1000)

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

`function` | [gui/bui_shared.h:1001](../../gui/bui_shared.h#L1001)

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

`function` | [gui/bui_shared.h:1002](../../gui/bui_shared.h#L1002)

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

`function` | [gui/bui_shared.h:1003](../../gui/bui_shared.h#L1003)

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

`function` | [gui/bui_shared.h:1004](../../gui/bui_shared.h#L1004)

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

`function` `const` | [gui/bui_shared.h:1005](../../gui/bui_shared.h#L1005)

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

`function` | [gui/bui_shared.h:1006](../../gui/bui_shared.h#L1006)

```c
void open_internal(browser_window *w, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

*Called by:* [`go_omnibox`](gui.browser_ui.c.md#go_omnibox), [`menu_activate`](gui.bui_events.c.md#menu_activate), [`reference`](gui.bui_nav.c.md#reference), [`lock_now`](gui.bui_unlock.c.md#lock_now)

---

<a id="coop_keeps"></a>

### `coop_keeps`

`function` | [gui/bui_shared.h:1009](../../gui/bui_shared.h#L1009)

```c
int coop_keeps(const browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);
```

Cross-Origin-Opener-Policy (spec/resource_gate.md): whether the tab on screen stays linked to the other windows when the document at url, with this policy, replaces its own; and the document taking its place.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `via` | `rsg_coop_hops *` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `url` | `char *` |  |  |

**Returns:** `int`

---

<a id="coop_adopt"></a>

### `coop_adopt`

`function` | [gui/bui_shared.h:1010](../../gui/bui_shared.h#L1010)

```c
void coop_adopt(browser_window *w, const rsg_coop_hops *via, rsg_coop_policy next, const char *url);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `via` | `rsg_coop_hops *` |  |  |
| `next` | `rsg_coop_policy` |  |  |
| `url` | `char *` |  |  |

---

<a id="open_link_background"></a>

### `open_link_background`

`function` | [gui/bui_shared.h:1011](../../gui/bui_shared.h#L1011)

```c
void open_link_background(browser_window *w, const char *href);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `href` | `char *` |  |  |

*Called by:* [`bookmarks_open_background`](gui.bui_bookmarks.c.md#bookmarks_open_background)

---

<a id="set_page_url"></a>

### `set_page_url`

`function` | [gui/bui_shared.h:1012](../../gui/bui_shared.h#L1012)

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

`function` | [gui/bui_shared.h:1013](../../gui/bui_shared.h#L1013)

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

`function` | [gui/bui_shared.h:1014](../../gui/bui_shared.h#L1014)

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

`function` | [gui/bui_shared.h:1015](../../gui/bui_shared.h#L1015)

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

`function` | [gui/bui_shared.h:1016](../../gui/bui_shared.h#L1016)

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

`function` | [gui/bui_shared.h:1017](../../gui/bui_shared.h#L1017)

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

`function` | [gui/bui_shared.h:1019](../../gui/bui_shared.h#L1019)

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

`function` | [gui/bui_shared.h:1020](../../gui/bui_shared.h#L1020)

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

*Called by:* [`fullscreen_from_page`](gui.bui_fullscreen.c.md#fullscreen_from_page), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="nav_by"></a>

### `nav_by`

`function` | [gui/bui_shared.h:1023](../../gui/bui_shared.h#L1023)

```c
* from is borrowed until nav_by(w, NULL, 0). */ void nav_by(browser_window *w, const char *from, int trusted);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `0` |  |  |  |

**Returns:** `* from is borrowed until`

---

<a id="win_background_ticks"></a>

### `win_background_ticks`

`function` | [gui/bui_shared.h:1025](../../gui/bui_shared.h#L1025)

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

`function` | [gui/bui_shared.h:1026](../../gui/bui_shared.h#L1026)

```c
int win_drain(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_bg_start"></a>

### `ext_bg_start`

`function` | [gui/bui_shared.h:1028](../../gui/bui_shared.h#L1028)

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

`function` | [gui/bui_shared.h:1029](../../gui/bui_shared.h#L1029)

```c
void ext_bg_stop(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_reload"></a>

### `ext_reload`

`function` | [gui/bui_shared.h:1031](../../gui/bui_shared.h#L1031)

```c
int ext_reload(browser_window *w);
```

Re-reads the installed extensions and restarts their workers; 0, or -1 on OOM.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`addons_enable`](gui.bui_addons.c.md#addons_enable), [`addons_remove`](gui.bui_addons.c.md#addons_remove)

---

<a id="ext_storage_flush"></a>

### `ext_storage_flush`

`function` | [gui/bui_shared.h:1034](../../gui/bui_shared.h#L1034)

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

`function` | [gui/bui_shared.h:1035](../../gui/bui_shared.h#L1035)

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

`function` | [gui/bui_shared.h:1037](../../gui/bui_shared.h#L1037)

```c
void ext_from_bg(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_tabs_sync"></a>

### `ext_tabs_sync`

`function` | [gui/bui_shared.h:1038](../../gui/bui_shared.h#L1038)

```c
void ext_tabs_sync(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_action_clicked"></a>

### `ext_action_clicked`

`function` | [gui/bui_shared.h:1039](../../gui/bui_shared.h#L1039)

```c
void ext_action_clicked(browser_window *w, size_t ext);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

*Called by:* [`ext_panel_open`](gui.bui_popup.c.md#ext_panel_open)

---

<a id="ext_panel_uid"></a>

### `ext_panel_uid`

`function` | [gui/bui_shared.h:1040](../../gui/bui_shared.h#L1040)

```c
uint32_t ext_panel_uid(const browser_window *w, size_t ext);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |

**Returns:** `uint32_t`

---

<a id="ext_action_count"></a>

### `ext_action_count`

`function` | [gui/bui_shared.h:1043](../../gui/bui_shared.h#L1043)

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

`function` | [gui/bui_shared.h:1045](../../gui/bui_shared.h#L1045)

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

`function` `const` | [gui/bui_shared.h:1046](../../gui/bui_shared.h#L1046)

```c
const char *ext_action_name(const browser_window *w, int k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `char *`

*Called by:* [`ext_action_fill`](gui.bui_action.c.md#ext_action_fill)

---

<a id="action_ext"></a>

### `action_ext`

`function` | [gui/bui_shared.h:1047](../../gui/bui_shared.h#L1047)

```c
size_t action_ext(const browser_window *w, int k);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |

**Returns:** `size_t`

*Called by:* [`ext_action_fill`](gui.bui_action.c.md#ext_action_fill), [`ext_action_tip`](gui.bui_action.c.md#ext_action_tip)

---

<a id="ext_action_fill"></a>

### `ext_action_fill`

`function` | [gui/bui_shared.h:1049](../../gui/bui_shared.h#L1049)

```c
void ext_action_fill(browser_window *w, int k, bui_chrome_view *v);
```

The button of toolbar slot k for the tab in front, into v (gui/bui_action.c, spec/ext_action.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `k` | `int` |  |  |
| `v` | `bui_chrome_view *` |  |  |

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill)

---

<a id="ext_action_tip"></a>

### `ext_action_tip`

`function` | [gui/bui_shared.h:1051](../../gui/bui_shared.h#L1051)

```c
int ext_action_tip(browser_window *w, lp_preview *p);
```

The title of the button under the pointer; 0 when there is none.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `p` | `lp_preview *` |  |  |

**Returns:** `int`

---

<a id="ext_icon_land"></a>

### `ext_icon_land`

`function` | [gui/bui_shared.h:1053](../../gui/bui_shared.h#L1053)

```c
int ext_icon_land(browser_window *w, const il_result *r, cairo_surface_t *surf);
```

A decoded icon (images_land): 1 when it was one of them.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `r` | `il_result *` |  |  |
| `surf` | `cairo_surface_t *` |  |  |

**Returns:** `int`

*Called by:* [`images_land`](gui.bui_export.c.md#images_land)

---

<a id="ext_icons_free"></a>

### `ext_icons_free`

`function` | [gui/bui_shared.h:1054](../../gui/bui_shared.h#L1054)

```c
void ext_icons_free(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ext_bg_stop`](gui.bui_ext.c.md#ext_bg_stop)

---

<a id="ext_panel_action"></a>

### `ext_panel_action`

`function` | [gui/bui_shared.h:1055](../../gui/bui_shared.h#L1055)

```c
int ext_panel_action(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`chrome_view_fill`](gui.bui_events.c.md#chrome_view_fill), [`field_key`](gui.bui_field.c.md#field_key), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="ext_panel_open"></a>

### `ext_panel_open`

`function` | [gui/bui_shared.h:1056](../../gui/bui_shared.h#L1056)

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

`function` | [gui/bui_shared.h:1057](../../gui/bui_shared.h#L1057)

```c
void ext_panel_close(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`star_open`](gui.bui_bookmarks.c.md#star_open), [`win_drain`](gui.bui_nav.c.md#win_drain), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="ext_panel_owns"></a>

### `ext_panel_owns`

`function` | [gui/bui_shared.h:1058](../../gui/bui_shared.h#L1058)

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

`function` | [gui/bui_shared.h:1059](../../gui/bui_shared.h#L1059)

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

`function` | [gui/bui_shared.h:1060](../../gui/bui_shared.h#L1060)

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

`function` | [gui/bui_shared.h:1061](../../gui/bui_shared.h#L1061)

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

`function` | [gui/bui_shared.h:1062](../../gui/bui_shared.h#L1062)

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

`function` | [gui/bui_shared.h:1063](../../gui/bui_shared.h#L1063)

```c
void ext_panel_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="ext_panel_deliver"></a>

### `ext_panel_deliver`

`function` | [gui/bui_shared.h:1064](../../gui/bui_shared.h#L1064)

```c
int ext_panel_deliver(browser_window *w, fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Called by:* [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results)

---

<a id="ext_panel_fd"></a>

### `ext_panel_fd`

`function` | [gui/bui_shared.h:1065](../../gui/bui_shared.h#L1065)

```c
int ext_panel_fd(const browser_window *w);
```

1: j was a popup's load

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_panel_async"></a>

### `ext_panel_async`

`function` | [gui/bui_shared.h:1066](../../gui/bui_shared.h#L1066)

```c
void ext_panel_async(browser_window *w);
```

its worker's completion fd, -1 none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="ext_panel_release"></a>

### `ext_panel_release`

`function` | [gui/bui_shared.h:1068](../../gui/bui_shared.h#L1068)

```c
int ext_panel_release(browser_window *w, double px, double py);
```

Input over the open popup; 1 when it was the popup's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="ext_panel_motion"></a>

### `ext_panel_motion`

`function` | [gui/bui_shared.h:1069](../../gui/bui_shared.h#L1069)

```c
int ext_panel_motion(browser_window *w, double px, double py);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `int`

---

<a id="ext_panel_wheel"></a>

### `ext_panel_wheel`

`function` | [gui/bui_shared.h:1070](../../gui/bui_shared.h#L1070)

```c
int ext_panel_wheel(browser_window *w, double px, double py, double delta);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

---

<a id="ext_panel_key"></a>

### `ext_panel_key`

`function` | [gui/bui_shared.h:1071](../../gui/bui_shared.h#L1071)

```c
int ext_panel_key(browser_window *w, const char *key, int key_code, const char *text);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `key` | `char *` |  |  |
| `key_code` | `int` |  |  |
| `text` | `char *` |  |  |

**Returns:** `int`

---

<a id="ext_panel_editing"></a>

### `ext_panel_editing`

`function` | [gui/bui_shared.h:1072](../../gui/bui_shared.h#L1072)

```c
int ext_panel_editing(const browser_window *w);
```

text NULL: released

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="ext_panel_cursor"></a>

### `ext_panel_cursor`

`function` | [gui/bui_shared.h:1073](../../gui/bui_shared.h#L1073)

```c
int ext_panel_cursor(const browser_window *w);
```

an element of it holds the focus

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="panel_launch"></a>

### `panel_launch`

`function` | [gui/bui_shared.h:1075](../../gui/bui_shared.h#L1075)

```c
int panel_launch(browser_window *w, nt_token *nav, const char *url, char *html, size_t len, int vw, int vh);
```

Loads an extension page beside the page on screen (bui_fetch.c); takes html.

0, or -1.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `nav` | `nt_token *` |  |  |
| `url` | `char *` |  |  |
| `html` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `vw` | `int` |  |  |
| `vh` | `int` |  |  |

**Returns:** `int`

---

<a id="gui_load_free"></a>

### `gui_load_free`

`function` | [gui/bui_shared.h:1076](../../gui/bui_shared.h#L1076)

```c
void gui_load_free(gui_load *g);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `g` | `gui_load *` |  |  |

---

<a id="pane_new"></a>

### `pane_new`

`function` | [gui/bui_shared.h:1081](../../gui/bui_shared.h#L1081)

```c
doc_pane *pane_new(int view_w, int view_h);
```

href borrowed

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `view_w` | `int` |  |  |
| `view_h` | `int` |  |  |

**Returns:** `doc_pane *`

---

<a id="pane_free"></a>

### `pane_free`

`function` | [gui/bui_shared.h:1082](../../gui/bui_shared.h#L1082)

```c
void pane_free(doc_pane *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

---

<a id="pane_set_fonts"></a>

### `pane_set_fonts`

`function` | [gui/bui_shared.h:1083](../../gui/bui_shared.h#L1083)

```c
void pane_set_fonts(doc_pane *p, pgl_fonts *f);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `f` | `pgl_fonts *` |  |  |

*Called by:* [`ext_panel_deliver`](gui.bui_popup.c.md#ext_panel_deliver)

---

<a id="pane_set"></a>

### `pane_set`

`function` | [gui/bui_shared.h:1084](../../gui/bui_shared.h#L1084)

```c
int pane_set(doc_pane *p, const pv_view *view, const char *url, tab *t, tab_fetch_fn fetch, void *ctx, dom_node_id focus);
```

takes f (NULL ok)

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `view` | `pv_view *` |  |  |
| `url` | `char *` |  |  |
| `t` | `tab *` |  |  |
| `fetch` | `tab_fetch_fn` |  |  |
| `ctx` | `void *` |  |  |
| `focus` | `dom_node_id` |  |  |

**Returns:** `int`

---

<a id="pane_ready"></a>

### `pane_ready`

`function` | [gui/bui_shared.h:1086](../../gui/bui_shared.h#L1086)

```c
int pane_ready(const doc_pane *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `int`

*Called by:* [`ext_panel_key`](gui.bui_popup.c.md#ext_panel_key), [`ext_panel_motion`](gui.bui_popup.c.md#ext_panel_motion), [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press), [`ext_panel_release`](gui.bui_popup.c.md#ext_panel_release), [`ext_panel_wheel`](gui.bui_popup.c.md#ext_panel_wheel)

---

<a id="pane_focus"></a>

### `pane_focus`

`function` | [gui/bui_shared.h:1087](../../gui/bui_shared.h#L1087)

```c
void pane_focus(doc_pane *p, dom_node_id focus);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `focus` | `dom_node_id` |  |  |

---

<a id="pane_caret"></a>

### `pane_caret`

`function` | [gui/bui_shared.h:1089](../../gui/bui_shared.h#L1089)

```c
void pane_caret(doc_pane *p, int delta, int edge);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `delta` | `int` |  |  |
| `edge` | `int` |  |  |

*Called by:* [`ext_panel_key`](gui.bui_popup.c.md#ext_panel_key)

---

<a id="pane_height"></a>

### `pane_height`

`function` | [gui/bui_shared.h:1090](../../gui/bui_shared.h#L1090)

```c
int pane_height(const doc_pane *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `int`

---

<a id="pane_paint"></a>

### `pane_paint`

`function` | [gui/bui_shared.h:1091](../../gui/bui_shared.h#L1091)

```c
cairo_surface_t *pane_paint(doc_pane *p);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |

**Returns:** `cairo_surface_t *`

---

<a id="pane_hit"></a>

### `pane_hit`

`function` | [gui/bui_shared.h:1092](../../gui/bui_shared.h#L1092)

```c
void pane_hit(doc_pane *p, double x, double y, doc_hit *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `out` | `doc_hit *` |  |  |

*Called by:* [`ext_panel_motion`](gui.bui_popup.c.md#ext_panel_motion), [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press), [`ext_panel_release`](gui.bui_popup.c.md#ext_panel_release)

---

<a id="pane_wheel"></a>

### `pane_wheel`

`function` | [gui/bui_shared.h:1093](../../gui/bui_shared.h#L1093)

```c
int pane_wheel(doc_pane *p, double x, double y, double delta);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

*Called by:* [`ext_panel_wheel`](gui.bui_popup.c.md#ext_panel_wheel)

---

<a id="pane_geometry"></a>

### `pane_geometry`

`function` | [gui/bui_shared.h:1094](../../gui/bui_shared.h#L1094)

```c
void pane_geometry(const doc_pane *p, jg_table *g);
```

1 = something moved

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `g` | `jg_table *` |  |  |

---

<a id="doc_hit_at"></a>

### `doc_hit_at`

`function` | [gui/bui_shared.h:1095](../../gui/bui_shared.h#L1095)

```c
void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y, double origin, double left, double content_w, double scroll, doc_hit *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `origin` | `double` |  |  |
| `left` | `double` |  |  |
| `content_w` | `double` |  |  |
| `scroll` | `double` |  |  |
| `out` | `doc_hit *` |  |  |

*Called by:* [`pane_hit`](gui.bui_pane.c.md#pane_hit)

---

<a id="paint_doc_layout"></a>

### `paint_doc_layout`

`function` | [gui/bui_shared.h:1097](../../gui/bui_shared.h#L1097)

```c
void paint_doc_layout(cairo_t *cr, browser_window *w, rc_layout *L, double left, double origin, double content_w, double page_w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `L` | `rc_layout *` |  |  |
| `left` | `double` |  |  |
| `origin` | `double` |  |  |
| `content_w` | `double` |  |  |
| `page_w` | `double` |  |  |

*Called by:* [`pane_paint`](gui.bui_pane.c.md#pane_paint)

---

<a id="ext_window_gone"></a>

### `ext_window_gone`

`function` | [gui/bui_shared.h:1100](../../gui/bui_shared.h#L1100)

```c
void ext_window_gone(browser_window *w, uint32_t uid);
```

The node under (lx, ly) of a view laid out at bw x bh (the frame/panel hit-test).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |

*Called by:* [`close_page_worker`](gui.bui_fetch.c.md#close_page_worker), [`win_drain`](gui.bui_nav.c.md#win_drain), [`ext_panel_close`](gui.bui_popup.c.md#ext_panel_close), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="ext_inject_drop"></a>

### `ext_inject_drop`

`function` | [gui/bui_shared.h:1101](../../gui/bui_shared.h#L1101)

```c
int ext_inject_drop(browser_window *w, uint32_t uid, int ext, const char *d, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `ext` | `int` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`win_drain`](gui.bui_nav.c.md#win_drain)

---

<a id="ext_inject_lost"></a>

### `ext_inject_lost`

`function` | [gui/bui_shared.h:1102](../../gui/bui_shared.h#L1102)

```c
void ext_inject_lost(browser_window *w, uint32_t uid, const char *d, size_t len);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `d` | `char *` |  |  |
| `len` | `size_t` |  |  |

---

<a id="ext_page_index"></a>

### `ext_page_index`

`function` | [gui/bui_shared.h:1104](../../gui/bui_shared.h#L1104)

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

*Called by:* [`EXT_INITIATOR`](gui.bui_load.c.md#ext_initiator)

---

<a id="apply_click_result"></a>

### `apply_click_result`

`function` | [gui/bui_shared.h:1105](../../gui/bui_shared.h#L1105)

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

`function` | [gui/bui_shared.h:1106](../../gui/bui_shared.h#L1106)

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

`function` | [gui/bui_shared.h:1107](../../gui/bui_shared.h#L1107)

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

`function` | [gui/bui_shared.h:1108](../../gui/bui_shared.h#L1108)

```c
void input_post(browser_window *w, iq_item *it);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `it` | `iq_item *` |  |  |

*Called by:* [`dispatch_js_event`](gui.bui_keys.c.md#dispatch_js_event), [`dispatch_key`](gui.bui_keys.c.md#dispatch_key), [`media_bar_press`](gui.bui_mse.c.md#media_bar_press)

---

<a id="key_wait_step"></a>

### `key_wait_step`

`function` | [gui/bui_shared.h:1109](../../gui/bui_shared.h#L1109)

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

`function` | [gui/bui_shared.h:1110](../../gui/bui_shared.h#L1110)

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

`function` | [gui/bui_shared.h:1111](../../gui/bui_shared.h#L1111)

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

`function` | [gui/bui_shared.h:1112](../../gui/bui_shared.h#L1112)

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

`function` `const` | [gui/bui_shared.h:1113](../../gui/bui_shared.h#L1113)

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

*Called by:* [`doc_hit_at`](gui.bui_hit.c.md#doc_hit_at), [`input_at_point`](gui.bui_nav.c.md#input_at_point)

---

<a id="input_at_point"></a>

### `input_at_point`

`function` `const` | [gui/bui_shared.h:1116](../../gui/bui_shared.h#L1116)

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

*Called by:* [`field_wheel`](gui.bui_field.c.md#field_wheel), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="do_submit_post"></a>

### `do_submit_post`

`function` | [gui/bui_shared.h:1117](../../gui/bui_shared.h#L1117)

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

`function` | [gui/bui_shared.h:1119](../../gui/bui_shared.h#L1119)

```c
void do_load_as(browser_window *w, const char *url, nav_cause why);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |
| `why` | `nav_cause` |  |  |

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now)

---

<a id="save_current_page"></a>

### `save_current_page`

`function` | [gui/bui_shared.h:1120](../../gui/bui_shared.h#L1120)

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

`function` | [gui/bui_shared.h:1121](../../gui/bui_shared.h#L1121)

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

`function` | [gui/bui_shared.h:1122](../../gui/bui_shared.h#L1122)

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

`function` | [gui/bui_shared.h:1123](../../gui/bui_shared.h#L1123)

```c
void deliver_fetch_result(browser_window *w, fetch_job *j);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `j` | `fetch_job *` |  |  |

---

<a id="measure_here"></a>

### `measure_here`

`function` | [gui/bui_shared.h:1128](../../gui/bui_shared.h#L1128)

```c
int measure_here(void *ctx, const pv_view *view, jg_table *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

---

<a id="measure_page"></a>

### `measure_page`

`function` | [gui/bui_shared.h:1129](../../gui/bui_shared.h#L1129)

```c
int measure_page(void *ctx, const pv_view *view, jg_table *out);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

---

<a id="measure_frame"></a>

### `measure_frame`

`function` | [gui/bui_shared.h:1131](../../gui/bui_shared.h#L1131)

```c
int measure_frame(void *ctx, const char *src, const pv_view *view, jg_table *out);
```

fh_layout_fn: a frame's document in the box the page gives it. ctx is the write end of the window's fetch pipe.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `ctx` | `void *` |  |  |
| `src` | `char *` |  |  |
| `view` | `pv_view *` |  |  |
| `out` | `jg_table *` |  |  |

**Returns:** `int`

---

<a id="measure_answer"></a>

### `measure_answer`

`function` | [gui/bui_shared.h:1132](../../gui/bui_shared.h#L1132)

```c
void measure_answer(browser_window *w, struct layout_ask *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `a` | `struct layout_ask *` |  |  |

*Called by:* [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results)

---

<a id="measure_wanted"></a>

### `measure_wanted`

`function` | [gui/bui_shared.h:1134](../../gui/bui_shared.h#L1134)

```c
int measure_wanted(const fetch_job *j);
```

0 when the navigation j measures for is over.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `j` | `fetch_job *` |  |  |

**Returns:** `int`

*Called by:* [`drain_fetch_results`](gui.bui_events.c.md#drain_fetch_results)

---

<a id="measure_drop"></a>

### `measure_drop`

`function` | [gui/bui_shared.h:1135](../../gui/bui_shared.h#L1135)

```c
void measure_drop(struct layout_ask *a);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `a` | `struct layout_ask *` |  |  |

*Called by:* [`fetch_job_free`](gui.bui_fetch.c.md#fetch_job_free)

---

<a id="drain_fetch_results"></a>

### `drain_fetch_results`

`function` | [gui/bui_shared.h:1136](../../gui/bui_shared.h#L1136)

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

`function` | [gui/bui_shared.h:1137](../../gui/bui_shared.h#L1137)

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

`function` | [gui/bui_shared.h:1138](../../gui/bui_shared.h#L1138)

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

`function` | [gui/bui_shared.h:1139](../../gui/bui_shared.h#L1139)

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

`function` | [gui/bui_shared.h:1140](../../gui/bui_shared.h#L1140)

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

`function` | [gui/bui_shared.h:1141](../../gui/bui_shared.h#L1141)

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

`function` | [gui/bui_shared.h:1142](../../gui/bui_shared.h#L1142)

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

`function` | [gui/bui_shared.h:1143](../../gui/bui_shared.h#L1143)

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

`function` | [gui/bui_shared.h:1144](../../gui/bui_shared.h#L1144)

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

`function` | [gui/bui_shared.h:1145](../../gui/bui_shared.h#L1145)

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

`function` | [gui/bui_shared.h:1146](../../gui/bui_shared.h#L1146)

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

`function` | [gui/bui_shared.h:1147](../../gui/bui_shared.h#L1147)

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

`function` | [gui/bui_shared.h:1149](../../gui/bui_shared.h#L1149)

```c
void redraw(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`apply_zoom`](gui.browser_ui.c.md#apply_zoom), [`cost`](gui.browser_ui.c.md#cost), [`scroll_animate_to_ms`](gui.browser_ui.c.md#scroll_animate_to_ms), [`stop_loading`](gui.browser_ui.c.md#stop_loading), [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`addons_hover`](gui.bui_addons.c.md#addons_hover), [`addons_press`](gui.bui_addons.c.md#addons_press), [`addons_step`](gui.bui_addons.c.md#addons_step), [`addons_store_click`](gui.bui_addons.c.md#addons_store_click), [`bookmarks_focus_search`](gui.bui_bookmarks.c.md#bookmarks_focus_search), [`bookmarks_open_background`](gui.bui_bookmarks.c.md#bookmarks_open_background), [`star_field_changed`](gui.bui_bookmarks.c.md#star_field_changed) and 71 more

---

<a id="update_hover"></a>

### `update_hover`

`function` | [gui/bui_shared.h:1154](../../gui/bui_shared.h#L1154)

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

`function` | [gui/bui_shared.h:1155](../../gui/bui_shared.h#L1155)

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

`function` `const` | [gui/bui_shared.h:1156](../../gui/bui_shared.h#L1156)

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

`function` | [gui/bui_shared.h:1157](../../gui/bui_shared.h#L1157)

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

`function` | [gui/bui_shared.h:1158](../../gui/bui_shared.h#L1158)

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

`function` | [gui/bui_shared.h:1159](../../gui/bui_shared.h#L1159)

```c
void freebug_show(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`inspect_pick_mode`](gui.bui_inspect.c.md#inspect_pick_mode)

---

<a id="freebug_toggle"></a>

### `freebug_toggle`

`function` | [gui/bui_shared.h:1160](../../gui/bui_shared.h#L1160)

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

`function` | [gui/bui_shared.h:1161](../../gui/bui_shared.h#L1161)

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

`function` | [gui/bui_shared.h:1162](../../gui/bui_shared.h#L1162)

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

`function` | [gui/bui_shared.h:1163](../../gui/bui_shared.h#L1163)

```c
int freebug_is_open(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`inspect_paint`](gui.bui_inspect.c.md#inspect_paint)

---

<a id="freebug_panes_invalidate"></a>

### `freebug_panes_invalidate`

`function` | [gui/bui_shared.h:1164](../../gui/bui_shared.h#L1164)

```c
void freebug_panes_invalidate(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`drop_repl_worker`](gui.bui_fetch.c.md#drop_repl_worker), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="freebug_geometry_sent"></a>

### `freebug_geometry_sent`

`function` | [gui/bui_shared.h:1165](../../gui/bui_shared.h#L1165)

```c
void freebug_geometry_sent(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="freebug_idle"></a>

### `freebug_idle`

`function` | [gui/bui_shared.h:1166](../../gui/bui_shared.h#L1166)

```c
void freebug_idle(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="freebug_touch_page"></a>

### `freebug_touch_page`

`function` | [gui/bui_shared.h:1167](../../gui/bui_shared.h#L1167)

```c
void freebug_touch_page(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="debug_fd"></a>

### `debug_fd`

`function` | [gui/bui_shared.h:1169](../../gui/bui_shared.h#L1169)

```c
int debug_fd(const browser_window *w);
```

The debugger (bui_debug.c, spec/debugger.md).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="debug_wake"></a>

### `debug_wake`

`function` | [gui/bui_shared.h:1170](../../gui/bui_shared.h#L1170)

```c
void debug_wake(browser_window *w);
```

poll it, then debug_wake; -1 = none

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="debug_idle"></a>

### `debug_idle`

`function` | [gui/bui_shared.h:1171](../../gui/bui_shared.h#L1171)

```c
void debug_idle(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="debug_reload"></a>

### `debug_reload`

`function` | [gui/bui_shared.h:1172](../../gui/bui_shared.h#L1172)

```c
void debug_reload(browser_window *w);
```

once per turn of the loop

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key)

---

<a id="debug_watch"></a>

### `debug_watch`

`function` | [gui/bui_shared.h:1173](../../gui/bui_shared.h#L1173)

```c
void debug_watch(browser_window *w, int open);
```

the page again, stoppable from its first script

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `open` | `int` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`freebug_show`](gui.bui_freebug.c.md#freebug_show)

---

<a id="debug_is_on"></a>

### `debug_is_on`

`function` | [gui/bui_shared.h:1174](../../gui/bui_shared.h#L1174)

```c
int debug_is_on(const browser_window *w);
```

Freebug opened or closed: with it closed nothing stops

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="debug_arm"></a>

### `debug_arm`

`function` | [gui/bui_shared.h:1175](../../gui/bui_shared.h#L1175)

```c
void debug_arm(browser_window *w, tab *t);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |

*Called by:* [`render_current_ex`](gui.bui_fetch.c.md#render_current_ex)

---

<a id="debug_on_screen"></a>

### `debug_on_screen`

`function` | [gui/bui_shared.h:1176](../../gui/bui_shared.h#L1176)

```c
void debug_on_screen(browser_window *w, const tab *t);
```

before t loads

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `t` | `tab *` |  |  |

*Called by:* [`tab_restore`](gui.bui_tabs.c.md#tab_restore), [`tab_save`](gui.bui_tabs.c.md#tab_save)

---

<a id="debug_stopped"></a>

### `debug_stopped`

`function` `const` | [gui/bui_shared.h:1177](../../gui/bui_shared.h#L1177)

```c
const char *debug_stopped(const browser_window *w);
```

only this page stops; any other goes on

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `char *`

*Called by:* [`freebug_debug_changed`](gui.bui_freebug.c.md#freebug_debug_changed)

---

<a id="debug_answer"></a>

### `debug_answer`

`function` | [gui/bui_shared.h:1178](../../gui/bui_shared.h#L1178)

```c
void debug_answer(browser_window *w, int cmd, const char *text, size_t n);
```

what a stopped script shows, NULL = none is

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `cmd` | `int` |  |  |
| `text` | `char *` |  |  |
| `n` | `size_t` |  |  |

---

<a id="debug_key"></a>

### `debug_key`

`function` | [gui/bui_shared.h:1179](../../gui/bui_shared.h#L1179)

```c
int debug_key(browser_window *w, xkb_keysym_t sym, int shift);
```

DBG_CMD_*

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

*Called by:* [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key)

---

<a id="debug_has_break"></a>

### `debug_has_break`

`function` | [gui/bui_shared.h:1180](../../gui/bui_shared.h#L1180)

```c
int debug_has_break(const browser_window *w, const char *file, size_t flen, int line);
```

1 = it was one of its keys

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

---

<a id="debug_toggle_break"></a>

### `debug_toggle_break`

`function` | [gui/bui_shared.h:1181](../../gui/bui_shared.h#L1181)

```c
int debug_toggle_break(browser_window *w, const char *file, size_t flen, int line);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `file` | `char *` |  |  |
| `flen` | `size_t` |  |  |
| `line` | `int` |  |  |

**Returns:** `int`

---

<a id="freebug_debug_changed"></a>

### `freebug_debug_changed`

`function` | [gui/bui_shared.h:1182](../../gui/bui_shared.h#L1182)

```c
void freebug_debug_changed(browser_window *w, int was_stopped);
```

0, or -1: refused

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `was_stopped` | `int` |  |  |

*Called by:* [`debug_wake`](gui.bui_debug.c.md#debug_wake)

---

<a id="freebug_inspect"></a>

### `freebug_inspect`

`function` | [gui/bui_shared.h:1184](../../gui/bui_shared.h#L1184)

```c
void freebug_inspect(browser_window *w, dom_node_id node, double x, double y);
```

Opens the HTML panel on the element of a page handle and outlines it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

*Called by:* [`inspect_press`](gui.bui_inspect.c.md#inspect_press)

---

<a id="freebug_peek"></a>

### `freebug_peek`

`function` | [gui/bui_shared.h:1186](../../gui/bui_shared.h#L1186)

```c
int freebug_peek(browser_window *w, dom_node_id node, double x, double y);
```

The element at (x, y) without picking it.

0 = done.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

*Called by:* [`inspect_motion`](gui.bui_inspect.c.md#inspect_motion)

---

<a id="set_cursor"></a>

### `set_cursor`

`function` | [gui/bui_shared.h:1189](../../gui/bui_shared.h#L1189)

```c
void set_cursor(browser_window *w, int kind);
```

The picked element on the page (bui_inspect.c). motion/press: 1 = the pointer was the picker's.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `kind` | `int` |  |  |

*Called by:* [`inspect_motion`](gui.bui_inspect.c.md#inspect_motion), [`inspect_pick_mode`](gui.bui_inspect.c.md#inspect_pick_mode), [`unlock_hover`](gui.bui_unlock.c.md#unlock_hover)

---

<a id="inspect_reset"></a>

### `inspect_reset`

`function` | [gui/bui_shared.h:1190](../../gui/bui_shared.h#L1190)

```c
void inspect_reset(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`freebug_panes_invalidate`](gui.bui_freebug.c.md#freebug_panes_invalidate), [`INSP_FONT`](gui.bui_inspect.c.md#insp_font)

---

<a id="inspect_node"></a>

### `inspect_node`

`function` | [gui/bui_shared.h:1191](../../gui/bui_shared.h#L1191)

```c
void inspect_node(browser_window *w, dom_node_id node, const int box[4], const char *label);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `box` | `int [4]` |  |  |
| `label` | `char *` |  |  |

---

<a id="inspect_over"></a>

### `inspect_over`

`function` | [gui/bui_shared.h:1192](../../gui/bui_shared.h#L1192)

```c
void inspect_over(browser_window *w, dom_node_id node, const int box[4], const char *label);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `box` | `int [4]` |  |  |
| `label` | `char *` |  |  |

---

<a id="inspect_pick_mode"></a>

### `inspect_pick_mode`

`function` | [gui/bui_shared.h:1193](../../gui/bui_shared.h#L1193)

```c
void inspect_pick_mode(browser_window *w, int on);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `on` | `int` |  |  |

*Called by:* [`freebug_handle_key`](gui.bui_freebug.c.md#freebug_handle_key), [`freebug_pointer_button`](gui.bui_freebug.c.md#freebug_pointer_button)

---

<a id="inspect_motion"></a>

### `inspect_motion`

`function` | [gui/bui_shared.h:1194](../../gui/bui_shared.h#L1194)

```c
int inspect_motion(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="inspect_press"></a>

### `inspect_press`

`function` | [gui/bui_shared.h:1195](../../gui/bui_shared.h#L1195)

```c
int inspect_press(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="inspect_paint"></a>

### `inspect_paint`

`function` | [gui/bui_shared.h:1196](../../gui/bui_shared.h#L1196)

```c
void inspect_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="freebug_handle_key"></a>

### `freebug_handle_key`

`function` | [gui/bui_shared.h:1197](../../gui/bui_shared.h#L1197)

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

`function` | [gui/bui_shared.h:1199](../../gui/bui_shared.h#L1199)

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

`function` | [gui/bui_shared.h:1201](../../gui/bui_shared.h#L1201)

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

`function` | [gui/bui_shared.h:1202](../../gui/bui_shared.h#L1202)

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

`function` | [gui/bui_shared.h:1203](../../gui/bui_shared.h#L1203)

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

`function` | [gui/bui_shared.h:1204](../../gui/bui_shared.h#L1204)

```c
void load_current(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`debug_reload`](gui.bui_debug.c.md#debug_reload), [`site_panel_act`](gui.bui_events.c.md#site_panel_act), [`history_step`](gui.bui_nav.c.md#history_step)

---

<a id="go_omnibox"></a>

### `go_omnibox`

`function` | [gui/bui_shared.h:1205](../../gui/bui_shared.h#L1205)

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

`function` | [gui/bui_shared.h:1206](../../gui/bui_shared.h#L1206)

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

`function` | [gui/bui_shared.h:1207](../../gui/bui_shared.h#L1207)

```c
double scroll_max(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `double`

*Called by:* [`frag_hold_check`](gui.bui_hit.c.md#frag_hold_check), [`textsel_step`](gui.bui_textsel.c.md#textsel_step)

---

<a id="scroll_goal"></a>

### `scroll_goal`

`function` | [gui/bui_shared.h:1208](../../gui/bui_shared.h#L1208)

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

`function` | [gui/bui_shared.h:1209](../../gui/bui_shared.h#L1209)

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

`function` | [gui/bui_shared.h:1210](../../gui/bui_shared.h#L1210)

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

`function` | [gui/bui_shared.h:1212](../../gui/bui_shared.h#L1212)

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

`function` | [gui/bui_shared.h:1213](../../gui/bui_shared.h#L1213)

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

*Called by:* [`field_focus`](gui.bui_pagemenu.c.md#field_focus)

---

<a id="dispatch_mouse_event"></a>

### `dispatch_mouse_event`

`function` | [gui/bui_shared.h:1216](../../gui/bui_shared.h#L1216)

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

`function` | [gui/bui_shared.h:1220](../../gui/bui_shared.h#L1220)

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

`function` | [gui/bui_shared.h:1222](../../gui/bui_shared.h#L1222)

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

`function` | [gui/bui_shared.h:1223](../../gui/bui_shared.h#L1223)

```c
void fip_close_bar(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`star_open`](gui.bui_bookmarks.c.md#star_open), [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`tab_switch`](gui.bui_tabs.c.md#tab_switch), [`uitab_close`](gui.bui_tabs.c.md#uitab_close)

---

<a id="fip_click"></a>

### `fip_click`

`function` | [gui/bui_shared.h:1224](../../gui/bui_shared.h#L1224)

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

`function` | [gui/bui_shared.h:1226](../../gui/bui_shared.h#L1226)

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

`function` | [gui/bui_shared.h:1227](../../gui/bui_shared.h#L1227)

```c
void key_repeat_fire(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser), [`unlock_run`](gui.bui_unlock.c.md#unlock_run)

---

<a id="files_forget"></a>

### `files_forget`

`function` | [gui/bui_shared.h:1231](../../gui/bui_shared.h#L1231)

```c
void files_forget(ui_input_state *st);
```

--- <input type=file> (bui_files.c, spec/js_blob.md) ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `st` | `ui_input_state *` |  |  |

*Called by:* [`field_state_free`](gui.bui_field.c.md#field_state_free)

---

<a id="files_move"></a>

### `files_move`

`function` | [gui/bui_shared.h:1232](../../gui/bui_shared.h#L1232)

```c
void files_move(ui_input_state *to, ui_input_state *from);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `to` | `ui_input_state *` |  |  |
| `from` | `ui_input_state *` |  |  |

*Called by:* [`refresh_inputs`](gui.bui_load.c.md#refresh_inputs)

---

<a id="files_press"></a>

### `files_press`

`function` | [gui/bui_shared.h:1233](../../gui/bui_shared.h#L1233)

```c
void files_press(browser_window *w, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |

---

<a id="files_from_page"></a>

### `files_from_page`

`function` | [gui/bui_shared.h:1234](../../gui/bui_shared.h#L1234)

```c
void files_from_page(browser_window *w, uint32_t uid, const tab_page *page);
```

the user pressed the control

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `uid` | `uint32_t` |  |  |
| `page` | `tab_page *` |  |  |

---

<a id="files_form_multipart"></a>

### `files_form_multipart`

`function` | [gui/bui_shared.h:1235](../../gui/bui_shared.h#L1235)

```c
int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len);
```

TAB_WS_FILES of a window on screen

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |
| `out` | `char **` |  |  |
| `len` | `size_t *` |  |  |

**Returns:** `int`

*Called by:* [`submit_form_now`](gui.bui_events.c.md#submit_form_now)

---

<a id="files_width"></a>

### `files_width`

`function` | [gui/bui_shared.h:1236](../../gui/bui_shared.h#L1236)

```c
double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail);
```

owned body; -1 a file did not read or fit

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `th` | `ui_theme *` |  |  |
| `b` | `rd_block *` |  |  |
| `avail` | `double` |  |  |

**Returns:** `double`

*Called by:* [`control_content_width`](gui.bui_control.c.md#control_content_width), [`input_field_width`](gui.bui_control.c.md#input_field_width)

---

<a id="files_paint"></a>

### `files_paint`

`function` | [gui/bui_shared.h:1237](../../gui/bui_shared.h#L1237)

```c
void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width, double baseline, double height);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `width` | `double` |  |  |
| `baseline` | `double` |  |  |
| `height` | `double` |  |  |

---

<a id="form_fields"></a>

### `form_fields`

`function` | [gui/bui_shared.h:1240](../../gui/bui_shared.h#L1240)

```c
size_t form_fields(browser_window *w, const rd_block *rep, fm_field *fields, char **picked, const rd_block **from);
```

The named, successful controls of rep's form: at most UI_FORM_FIELDS_MAX. picked[i]: owned value or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `rep` | `rd_block *` |  |  |
| `fields` | `fm_field *` |  |  |
| `picked` | `char **` |  |  |
| `from` | `rd_block **` |  |  |

**Returns:** `size_t`

*Called by:* [`files_form_multipart`](gui.bui_files.c.md#files_form_multipart)

---

<a id="paint_button_face"></a>

### `paint_button_face`

`function` | [gui/bui_shared.h:1241](../../gui/bui_shared.h#L1241)

```c
void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y, double bw, double bh);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

*Called by:* [`files_paint`](gui.bui_files.c.md#files_paint)

---

<a id="picker_open"></a>

### `picker_open`

`function` | [gui/bui_shared.h:1248](../../gui/bui_shared.h#L1248)

```c
void picker_open(browser_window *w, const char *title, const char *ok, const char *accept, int multi, picker_done done, const picker_for *who);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `title` | `char *` |  |  |
| `ok` | `char *` |  |  |
| `accept` | `char *` |  |  |
| `multi` | `int` |  |  |
| `done` | `picker_done` |  |  |
| `who` | `picker_for *` |  |  |

---

<a id="picker_cancel"></a>

### `picker_cancel`

`function` | [gui/bui_shared.h:1250](../../gui/bui_shared.h#L1250)

```c
void picker_cancel(browser_window *w);
```

who NULL: the window itself

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`tab_new_as`](gui.bui_tabs.c.md#tab_new_as), [`tab_switch`](gui.bui_tabs.c.md#tab_switch)

---

<a id="picker_free"></a>

### `picker_free`

`function` | [gui/bui_shared.h:1251](../../gui/bui_shared.h#L1251)

```c
void picker_free(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="picker_shown"></a>

### `picker_shown`

`function` | [gui/bui_shared.h:1252](../../gui/bui_shared.h#L1252)

```c
int picker_shown(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

*Called by:* [`files_from_page`](gui.bui_files.c.md#files_from_page)

---

<a id="picker_press"></a>

### `picker_press`

`function` | [gui/bui_shared.h:1253](../../gui/bui_shared.h#L1253)

```c
int picker_press(browser_window *w, double x, double y, int ctrl, int shift);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `ctrl` | `int` |  |  |
| `shift` | `int` |  |  |

**Returns:** `int`

---

<a id="picker_hover"></a>

### `picker_hover`

`function` | [gui/bui_shared.h:1254](../../gui/bui_shared.h#L1254)

```c
int picker_hover(browser_window *w, double x, double y);
```

1: the panel's

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="picker_wheel"></a>

### `picker_wheel`

`function` | [gui/bui_shared.h:1255](../../gui/bui_shared.h#L1255)

```c
int picker_wheel(browser_window *w, double delta);
```

css_cursor, -1 none open

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

---

<a id="picker_key"></a>

### `picker_key`

`function` | [gui/bui_shared.h:1256](../../gui/bui_shared.h#L1256)

```c
int picker_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl, int shift);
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

**Returns:** `int`

---

<a id="picker_paint"></a>

### `picker_paint`

`function` | [gui/bui_shared.h:1257](../../gui/bui_shared.h#L1257)

```c
void picker_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="open_file_dialog"></a>

### `open_file_dialog`

`function` | [gui/bui_shared.h:1258](../../gui/bui_shared.h#L1258)

```c
void open_file_dialog(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`menu_activate`](gui.bui_events.c.md#menu_activate)

---

<a id="select_rows"></a>

### `select_rows`

`function` | [gui/bui_shared.h:1262](../../gui/bui_shared.h#L1262)

```c
size_t select_rows(const char *opts, sm_opt **out);
```

The visible rows of an options string; *out is the caller's to free.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `opts` | `char *` |  |  |
| `out` | `sm_opt **` |  |  |

**Returns:** `size_t`

*Called by:* [`select_box_width`](gui.bui_control.c.md#select_box_width)

---

<a id="select_open"></a>

### `select_open`

`function` | [gui/bui_shared.h:1263](../../gui/bui_shared.h#L1263)

```c
void select_open(browser_window *w, const rd_block *b);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |

---

<a id="select_open_panel"></a>

### `select_open_panel`

`function` | [gui/bui_shared.h:1264](../../gui/bui_shared.h#L1264)

```c
void select_open_panel(browser_window *w, const rd_block *b, double x, double y, double bw, double bh);
```

a control of the page

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `b` | `rd_block *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `bw` | `double` |  |  |
| `bh` | `double` |  |  |

*Called by:* [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press)

---

<a id="select_close"></a>

### `select_close`

`function` | [gui/bui_shared.h:1265](../../gui/bui_shared.h#L1265)

```c
void select_close(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clear_doc`](gui.bui_load.c.md#clear_doc), [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open), [`picker_open`](gui.bui_picker.c.md#picker_open), [`ext_panel_close`](gui.bui_popup.c.md#ext_panel_close)

---

<a id="select_open_focused"></a>

### `select_open_focused`

`function` | [gui/bui_shared.h:1267](../../gui/bui_shared.h#L1267)

```c
int select_open_focused(browser_window *w, xkb_keysym_t sym);
```

Space, Enter or a vertical arrow on the page's focused select opens it: 1 when it did.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

*Called by:* [`page_key_default`](gui.bui_keys.c.md#page_key_default)

---

<a id="select_press"></a>

### `select_press`

`function` | [gui/bui_shared.h:1269](../../gui/bui_shared.h#L1269)

```c
int select_press(browser_window *w, double x, double y);
```

Each returns 1 when the open list took the event.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="select_release"></a>

### `select_release`

`function` | [gui/bui_shared.h:1270](../../gui/bui_shared.h#L1270)

```c
int select_release(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="select_motion"></a>

### `select_motion`

`function` | [gui/bui_shared.h:1271](../../gui/bui_shared.h#L1271)

```c
int select_motion(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="select_wheel"></a>

### `select_wheel`

`function` | [gui/bui_shared.h:1272](../../gui/bui_shared.h#L1272)

```c
int select_wheel(browser_window *w, double delta);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `delta` | `double` |  |  |

**Returns:** `int`

---

<a id="select_key"></a>

### `select_key`

`function` | [gui/bui_shared.h:1273](../../gui/bui_shared.h#L1273)

```c
int select_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |
| `utf8` | `char *` |  |  |
| `n` | `int` |  |  |

**Returns:** `int`

---

<a id="select_paint"></a>

### `select_paint`

`function` | [gui/bui_shared.h:1274](../../gui/bui_shared.h#L1274)

```c
void select_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="ext_panel_select"></a>

### `ext_panel_select`

`function` | [gui/bui_shared.h:1276](../../gui/bui_shared.h#L1276)

```c
void ext_panel_select(browser_window *w, dom_node_id node, int option);
```

The popup's page hears that option of its select node was picked.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `node` | `dom_node_id` |  |  |
| `option` | `int` |  |  |

---

<a id="pane_select"></a>

### `pane_select`

`function` `const` | [gui/bui_shared.h:1278](../../gui/bui_shared.h#L1278)

```c
const rd_block *pane_select(const doc_pane *p, dom_node_id node, double *x, double *y, double *bw, double *bh);
```

The select node of a pane, or NULL, and its rectangle in the pane.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `p` | `doc_pane *` |  |  |
| `node` | `dom_node_id` |  |  |
| `x` | `double *` |  |  |
| `y` | `double *` |  |  |
| `bw` | `double *` |  |  |
| `bh` | `double *` |  |  |

**Returns:** `rd_block *`

*Called by:* [`ext_panel_press`](gui.bui_popup.c.md#ext_panel_press)

---

<a id="pagemenu_open"></a>

### `pagemenu_open`

`function` | [gui/bui_shared.h:1281](../../gui/bui_shared.h#L1281)

```c
void pagemenu_open(browser_window *w, double x, double y, int force);
```

--- The right-click menu (bui_pagemenu.c, spec/page_menu.md) ---

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |
| `force` | `int` |  |  |

---

<a id="pagemenu_release"></a>

### `pagemenu_release`

`function` | [gui/bui_shared.h:1282](../../gui/bui_shared.h#L1282)

```c
void pagemenu_release(browser_window *w, double x, double y);
```

the right button went down

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

---

<a id="pagemenu_allowed"></a>

### `pagemenu_allowed`

`function` | [gui/bui_shared.h:1283](../../gui/bui_shared.h#L1283)

```c
void pagemenu_allowed(browser_window *w, int prevented);
```

...and up

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `prevented` | `int` |  |  |

---

<a id="pagemenu_step"></a>

### `pagemenu_step`

`function` | [gui/bui_shared.h:1284](../../gui/bui_shared.h#L1284)

```c
int pagemenu_step(browser_window *w, uint64_t now);
```

the page answered its contextmenu

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `now` | `uint64_t` |  |  |

**Returns:** `int`

*Called by:* [`ui_run_browser`](gui.browser_ui.c.md#ui_run_browser)

---

<a id="pagemenu_close"></a>

### `pagemenu_close`

`function` | [gui/bui_shared.h:1285](../../gui/bui_shared.h#L1285)

```c
void pagemenu_close(browser_window *w);
```

ms until an unanswered one opens, or -1

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`clear_doc`](gui.bui_load.c.md#clear_doc)

---

<a id="pagemenu_shown"></a>

### `pagemenu_shown`

`function` | [gui/bui_shared.h:1286](../../gui/bui_shared.h#L1286)

```c
int pagemenu_shown(const browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

**Returns:** `int`

---

<a id="pagemenu_press"></a>

### `pagemenu_press`

`function` | [gui/bui_shared.h:1288](../../gui/bui_shared.h#L1288)

```c
int pagemenu_press(browser_window *w, double x, double y);
```

Each returns 1 when the open menu took the event.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="pagemenu_motion"></a>

### `pagemenu_motion`

`function` | [gui/bui_shared.h:1289](../../gui/bui_shared.h#L1289)

```c
int pagemenu_motion(browser_window *w, double x, double y);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `x` | `double` |  |  |
| `y` | `double` |  |  |

**Returns:** `int`

---

<a id="pagemenu_key"></a>

### `pagemenu_key`

`function` | [gui/bui_shared.h:1290](../../gui/bui_shared.h#L1290)

```c
int pagemenu_key(browser_window *w, xkb_keysym_t sym);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `sym` | `xkb_keysym_t` |  |  |

**Returns:** `int`

---

<a id="pagemenu_paint"></a>

### `pagemenu_paint`

`function` | [gui/bui_shared.h:1291](../../gui/bui_shared.h#L1291)

```c
void pagemenu_paint(cairo_t *cr, browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `w` | `browser_window *` |  |  |

---

<a id="image_at_point"></a>

### `image_at_point`

`function` `const` | [gui/bui_shared.h:1293](../../gui/bui_shared.h#L1293)

```c
const rd_block *image_at_point(browser_window *w, double px, double py);
```

The picture painted at a point, or NULL.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `px` | `double` |  |  |
| `py` | `double` |  |  |

**Returns:** `rd_block *`

*Called by:* [`pagemenu_open`](gui.bui_pagemenu.c.md#pagemenu_open)

---

<a id="field_focus"></a>

### `field_focus`

`function` | [gui/bui_shared.h:1295](../../gui/bui_shared.h#L1295)

```c
void field_focus(browser_window *w, const rd_block *ctl, dom_node_id was);
```

Puts the keyboard in a text control of the page; was: the node that had it.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ctl` | `rd_block *` |  |  |
| `was` | `dom_node_id` |  |  |

---

<a id="clipboard_copy"></a>

### `clipboard_copy`

`function` | [gui/bui_shared.h:1296](../../gui/bui_shared.h#L1296)

```c
void clipboard_copy(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="clipboard_cut"></a>

### `clipboard_cut`

`function` | [gui/bui_shared.h:1297](../../gui/bui_shared.h#L1297)

```c
void clipboard_cut(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

---

<a id="clipboard_paste"></a>

### `clipboard_paste`

`function` | [gui/bui_shared.h:1298](../../gui/bui_shared.h#L1298)

```c
void clipboard_paste(browser_window *w);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |

*Called by:* [`unlock_key`](gui.bui_unlock.c.md#unlock_key)

---

<a id="save_url_as"></a>

### `save_url_as`

`function` | [gui/bui_shared.h:1300](../../gui/bui_shared.h#L1300)

```c
void save_url_as(browser_window *w, const char *url);
```

Downloads url for the user, from this page: its own request, the load in flight is not touched.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `url` | `char *` |  |  |

---

<a id="ext_menu_clicked"></a>

### `ext_menu_clicked`

`function` | [gui/bui_shared.h:1304](../../gui/bui_shared.h#L1304)

```c
void ext_menu_clicked(browser_window *w, size_t ext, const char *id, const xu_ctx *c);
```

The user chose an item an extension put in the menu.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `w` | `browser_window *` |  |  |
| `ext` | `size_t` |  |  |
| `id` | `char *` |  |  |
| `c` | `xu_ctx *` |  |  |

---

## Macros

<a id="addons_max"></a>

### `ADDONS_MAX`

`macro` | [gui/bui_shared.h:53](../../gui/bui_shared.h#L53)

```c
#define ADDONS_MAX
```

bui_addons.c: installing and managing extensions (spec/ext_prompt.md).

---

<a id="ui_fade_reach"></a>

### `UI_FADE_REACH`

`macro` | [gui/bui_shared.h:879](../../gui/bui_shared.h#L879)

```c
#define UI_FADE_REACH
```

bui_fade.c: what is painted takes the opacity of every box around it once.

---

<a id="svg_embedded_max"></a>

### `SVG_EMBEDDED_MAX`

`macro` | [gui/bui_shared.h:972](../../gui/bui_shared.h#L972)

```c
#define SVG_EMBEDDED_MAX
```

bui_replaced.c: the data: pictures an inline <svg> embeds, when images are allowed; the caller frees each.

---

<a id="picker_max_files"></a>

### `PICKER_MAX_FILES`

`macro` | [gui/bui_shared.h:1244](../../gui/bui_shared.h#L1244)

```c
#define PICKER_MAX_FILES
```

--- The file panel (bui_picker.c, spec/file_picker.md) ---

---

## Variables

<a id="fb_buffer_listener"></a>

### `fb_buffer_listener`

`variable` `const` `extern` | [gui/bui_shared.h:15](../../gui/bui_shared.h#L15)

```c
extern const struct wl_buffer_listener fb_buffer_listener;
```

---

<a id="g_operator_insecure"></a>

### `g_operator_insecure`

`variable` `extern` | [gui/bui_shared.h:236](../../gui/bui_shared.h#L236)

```c
extern int g_operator_insecure;
```

---

<a id="g_net_closed"></a>

### `g_net_closed`

`variable` `extern` | [gui/bui_shared.h:238](../../gui/bui_shared.h#L238)

```c
extern int g_net_closed;
```

---

<a id="flow_ellipsis"></a>

### `FLOW_ELLIPSIS`

`variable` `const` `extern` | [gui/bui_shared.h:460](../../gui/bui_shared.h#L460)

```c
extern const char FLOW_ELLIPSIS[4];
```

---

<a id="bui_blur_cache_key"></a>

### `bui_blur_cache_key`

`variable` `const` `extern` | [gui/bui_shared.h:768](../../gui/bui_shared.h#L768)

```c
extern const cairo_user_data_key_t bui_mask_cache_key, bui_blur_cache_key;
```

---

<a id="wm_base_listener"></a>

### `wm_base_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1150](../../gui/bui_shared.h#L1150)

```c
extern const struct xdg_wm_base_listener wm_base_listener;
```

---

<a id="xdg_surface_listener"></a>

### `xdg_surface_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1151](../../gui/bui_shared.h#L1151)

```c
extern const struct xdg_surface_listener xdg_surface_listener;
```

---

<a id="toplevel_listener"></a>

### `toplevel_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1152](../../gui/bui_shared.h#L1152)

```c
extern const struct xdg_toplevel_listener toplevel_listener;
```

---

<a id="deco_listener"></a>

### `deco_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1153](../../gui/bui_shared.h#L1153)

```c
extern const struct zxdg_toplevel_decoration_v1_listener deco_listener;
```

---

<a id="data_device_listener"></a>

### `data_device_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1211](../../gui/bui_shared.h#L1211)

```c
extern const struct wl_data_device_listener data_device_listener;
```

---

<a id="keyboard_listener"></a>

### `keyboard_listener`

`variable` `const` `extern` | [gui/bui_shared.h:1228](../../gui/bui_shared.h#L1228)

```c
extern const struct wl_keyboard_listener keyboard_listener;
```

---
