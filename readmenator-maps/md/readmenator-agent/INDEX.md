# Index (page 1 of 2)
Pages: [INDEX.md](INDEX.md), [INDEX_p2.md](INDEX_p2.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `app.py` | Author: Gris Iscomeback Email: grisun0[at]proton[dot]me Creation Date: 06/18/2026 License: GPL... | root | 3 | 0 |
| `docker-entrypoint.sh` | - | root | 0 | 0 |
| `docker_run.sh` | Thin wrapper. | root | 0 | 0 |
| `fuzz.sh` | Thin wrapper. | root | 0 | 0 |
| `fuzz/fuzz_anchor.c` | Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a | fuzz | 3 | 0 |
| `fuzz/fuzz_app_menu.c` | libFuzzer harness for app_menu (spec/app_menu.md): hostile geometry (window sizes, | fuzz | 3 | 0 |
| `fuzz/fuzz_box_blur.c` | libFuzzer harness for box_blur (spec/box_blur.md): a hostile mask, size, stride and sigma | fuzz | 2 | 0 |
| `fuzz/fuzz_box_hit.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_box_tree.c` | Hostile box trees (any parent graph, cycles included) through the positioned paint | fuzz | 3 | 0 |
| `fuzz/fuzz_browser.c` | pos: define SNAP_MAX 512 | fuzz | 9 | 0 |
| `fuzz/fuzz_canvas2d.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_chrome_layout.c` | libFuzzer harness for chrome_layout (spec/chrome_layout.md): a hostile URL (a page | fuzz | 3 | 0 |
| `fuzz/fuzz_css.c` | fuzz_root_match: Root matcher for the attribute-scoped custom-property path: a fixed <html... | fuzz | 2 | 0 |
| `fuzz/fuzz_css_counter.c` | libFuzzer harness for css_counter (spec/css_counter.md): hostile `content` and counter | fuzz | 1 | 0 |
| `fuzz/fuzz_css_import.c` | fuzz_css_import -- hostile stylesheet text through the @import prelude reader | fuzz | 4 | 0 |
| `fuzz/fuzz_css_nest.c` | libFuzzer harness for css_nest (spec/css_nest.md): hostile nested stylesheets. | fuzz | 1 | 0 |
| `fuzz/fuzz_data_url.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_dnr.c` | ref_glob: #include <stddef.h> #include <stdint.h> #include <stdlib.h> #include <string.h>... | fuzz | 4 | 0 |
| `fuzz/fuzz_dnr_regex.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_doc_title.c` | Fuzzer for doc_title (spec/doc_title.md): the title is always valid UTF-8, bounded by | fuzz | 1 | 0 |
| `fuzz/fuzz_dom.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_dom_debug.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_download.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_exact_key.c` | libFuzzer harness for exact_key (spec/exact_key.md). | fuzz | 1 | 0 |
| `fuzz/fuzz_ext_api.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_ext_msg.c` | pshadow: #include "ext_msg.h" typedef struct { uint64_t id, local; uint32_t from, to; uint16_t... | fuzz | 8 | 0 |
| `fuzz/fuzz_fb_cmdline.c` | LLVMFuzzerTestOneInput: include <stdint.h> include <stdlib.h> include <string.h> include... | fuzz | 1 | 0 |
| `fuzz/fuzz_find_text.c` | libFuzzer harness for find_text (spec/find_text.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_fmp4.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_frame_broker.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_freebug.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_gl_wire.c` | fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_gpu_exec.c` | fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams | fuzz | 5 | 0 |
| `fuzz/fuzz_grid_minmax.c` | libFuzzer harness for fx_grid_columns_minmax (spec/grid_minmax.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_group_index.c` | libFuzzer harness for group_index (spec/group_index.md): random keys (including out-of-range... | fuzz | 1 | 0 |
| `fuzz/fuzz_hls.c` | libFuzzer harness for hls (spec/hls.md): hostile playlist text, hostile | fuzz | 1 | 0 |
| `fuzz/fuzz_html_parse.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_identity.c` | libFuzzer harness for identity (spec/identity.md) and he_cdn_kind (spec/hostedit.md): | fuzz | 1 | 0 |
| `fuzz/fuzz_image_decode.c` | poke_and_free: Touch every claimed pixel corner so the sanitizer flags an out-of-bounds extent... | fuzz | 2 | 0 |
| `fuzz/fuzz_img_memo.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_import_map.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_input_queue.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_js_dom.c` | - | fuzz | 3 | 0 |
| `fuzz/fuzz_js_geom.c` | fz_parent_of: trigger UB, and a decoded table must re-encode to a table that decodes again. | fuzz | 3 | 0 |
| `fuzz/fuzz_js_sandbox.c` | fz_mod: Module host for the fuzzer: every "./" specifier resolves, and "./self.js" loads the... | fuzz | 5 | 0 |
| `fuzz/fuzz_json_lite.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_link_preview.c` | Fuzzer for link_preview (spec/link_preview.md): input = base NUL href. | fuzz | 1 | 0 |
| `fuzz/fuzz_mask_cache.c` | libFuzzer harness for mask_cache (spec/mask_cache.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_media_convert.c` | fuzz_media_convert -- one converter across frames of hostile geometry and pixel format | fuzz | 3 | 0 |
| `fuzz/fuzz_media_frames.c` | - | fuzz | 5 | 0 |
| `fuzz/fuzz_media_probe.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_mse_wire.c` | - | fuzz | 4 | 0 |
| `fuzz/fuzz_msg_port.c` | fuzz_msg_port -- random transfer/route/close/gone against a naive model, plus mp_parse. | fuzz | 2 | 0 |
| `fuzz/fuzz_nav_token.c` | libFuzzer harness for nav_token (spec/nav_token.md): a byte program of new / ref | fuzz | 2 | 0 |
| `fuzz/fuzz_net_guard.c` | libFuzzer harness for net_guard (spec/net_guard.md): hostile host and address text. | fuzz | 2 | 0 |
| `fuzz/fuzz_page_view.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_pdf_export.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_popup_link.c` | fuzz_popup_link -- random link/route/gone sequences against a naive model (spec/popup_link.md). | fuzz | 2 | 0 |
| `fuzz/fuzz_prefetch.c` | libFuzzer harness for the prefetch lookahead scanner (Hito 29). | fuzz | 1 | 0 |
| `fuzz/fuzz_prefs.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_req_meta.c` | Request metadata (spec/req_meta.md) over two hostile URLs. | fuzz | 2 | 0 |
| `fuzz/fuzz_request_headers.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_scroll_req.c` | fuzz_scroll_req -- spec/scroll_req.md: a hostile wire record either decodes to an | fuzz | 1 | 0 |
| `fuzz/fuzz_sel_syntax.c` | sel_syntax (spec/sel_syntax.md) over hostile selector strings. | fuzz | 1 | 0 |
| `fuzz/fuzz_settings_page.c` | libFuzzer harness for settings_page + about_page (spec/settings_page.md, | fuzz | 3 | 0 |
| `fuzz/fuzz_site_panel.c` | libFuzzer harness for site_panel (spec/site_panel.md): a hostile URL and KE-group text | fuzz | 4 | 0 |
| `fuzz/fuzz_smooth_scroll.c` | libFuzzer harness for smooth_scroll (spec/smooth_scroll.md): drives random sequences of | fuzz | 2 | 0 |
| `fuzz/fuzz_style_set.c` | libFuzzer: sts_keep_mask over hostile texts (spec/style_set.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_svg_render.c` | - | fuzz | 1 | 0 |
| `fuzz/fuzz_table_layout.c` | libFuzzer harness for table_layout and pres_hints (spec/table_layout.md, spec/pres_hints.md). | fuzz | 3 | 0 |
| `fuzz/fuzz_text_case.c` | libFuzzer harness for text_case (spec/text_case.md): case mapping and the | fuzz | 1 | 0 |
| `fuzz/fuzz_text_shape.c` | - | fuzz | 4 | 0 |
| `fuzz/fuzz_tls_impersonate.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_url.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_url_whatwg.c` | Hostile URLs and setter values. | fuzz | 2 | 0 |
| `fuzz/fuzz_video_controls.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_wasm.c` | fuzz_wasm -- hostile bytes into WAMR's loader, then instantiate and run every nullary export... | fuzz | 1 | 0 |
| `fuzz/fuzz_web_storage.c` | - | fuzz | 0 | 0 |
| `fuzz/fuzz_webcrypto.c` | webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page hands to | fuzz | 4 | 0 |
| `fuzz/fuzz_webext.c` | ref_glob: 1 match pattern + URL (the fragment never changes the verdict), 2 glob vs a recursive... | fuzz | 3 | 0 |
| `fuzz/fuzz_webfont.c` | libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). | fuzz | 1 | 0 |
| `fuzz/fuzz_webfont_register.c` | - | fuzz | 2 | 0 |
| `fuzz/fuzz_wire_identity.c` | wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies. | fuzz | 2 | 0 |
| `fuzz/fuzz_zip_read.c` | - | fuzz | 0 | 0 |
| `gui/browser_ui.c` | now_ms: seat/registry wiring and the public API (include/ui.h). | gui | 48 | 0 |
| `gui/browser_ui_internal.h` | bui_chrome_view: ui_theme ui_theme_for(int mode);          /* maps a ui_theme_mode to a palette... | gui | 28 | 5 |
| `gui/bui_bfc.c` | reroot_run: One run of the view: the founder's float is gone (it is the root), and a run whose... | gui | 19 | 0 |
| `gui/bui_border.c` | bui_border -- the four borders of a box (CSS Backgrounds 3 section 5). | gui | 9 | 0 |
| `gui/bui_boxes.c` | rc_box_context: Content rect (left, width) the current run/box is laid out in: the innermost... | gui | 32 | 0 |
| `gui/bui_chrome.c` | tab_path: void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) {... | gui | 71 | 0 |
| `gui/bui_clamp.c` | bui_clamp -- line-clamp (CSS Overflow 4 "line-clamp"): a block keeps its first N line boxes | gui | 3 | 0 |
| `gui/bui_container.c` | block_is_oof: True iff the block lives inside an out-of-flow (absolute/fixed) subtree: Stage 2... | gui | 19 | 0 |
| `gui/bui_control.c` | bui_control -- native form controls: their font, sizes and painting. | gui | 20 | 0 |
| `gui/bui_defer.c` | block_in_table_caption: True when a block sits inside a `display: table-caption` box. | gui | 13 | 0 |
| `gui/bui_docflow.c` | defer_root_of: An in-flow positioned subtree that follows an out-of-flow box in the tree paints... | gui | 13 | 0 |
| `gui/bui_events.c` | ensure_download_dir: Builds ~/Downloads/freedom into out and creates both levels (best effort... | gui | 38 | 0 |
| `gui/bui_export.c` | write_doc_pdf: Writes the window's current laid-out document to a vector PDF at `path`... | gui | 35 | 0 |
| `gui/bui_ext.c` | storage_restore: storage.local/sync of ext i from its sealed file (spec/ext_background.md 4b). | gui | 13 | 0 |
| `gui/bui_fetch.c` | fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was... | gui | 50 | 0 |
| `gui/bui_flow.c` | ibx_advance: Advances the pen by the inter-word space `adv` before a word. | gui | 25 | 0 |
| `gui/bui_frame.c` | geom_add_layout: The rows and boxes of one layout (the page's or an out-of-flow subtree's own)... | gui | 29 | 0 |
| `gui/bui_freebug.c` | fbw_split_y: bui_freebug — Freebug, the developer console in its own Wayland window... | gui | 37 | 0 |
| `gui/bui_grow.c` | A nested flex container is laid out before the line it sits on has a height. | gui | 5 | 0 |
| `gui/bui_hit.c` | hit_scroll: The scroll the last frame was painted at: w->scroll clamped to the page, exactly as... | gui | 43 | 0 |
| `gui/bui_items.c` | run_is_content: Whether a run is real content, as opposed to the empty or whitespace-only... | gui | 52 | 0 |
| `gui/bui_keys.c` | mime_is_text: bui_keys — clipboard (wl_data_device), keyboard input through xkbcommon and the... | gui | 48 | 0 |
| `gui/bui_layout.h` | rc_box: One painted block box (Hito 23b-8 Step C): a border-box rectangle in layout space with... | gui | 86 | 1 |
| `gui/bui_load.c` | build_file_origin: Builds a "file:///<canonical absolute path>" origin from a local path (or... | gui | 68 | 0 |
| `gui/bui_mask_img.c` | bui_mask_img -- paints a mask-image: url() layer into a mask surface. | gui | 1 | 0 |
| `gui/bui_media.c` | v_read: EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error. | gui | 20 | 0 |
| `gui/bui_menu.c` | - | gui | 12 | 0 |
| `gui/bui_minsize.c` | Min-content sizes of flex items and the automatic minimum they give (CSS Sizing 3 section 5... | gui | 7 | 0 |
| `gui/bui_mse.c` | mse_for_tab: The player hub of a document about to load; the tab holds its own reference. | gui | 14 | 0 |
| `gui/bui_nav.c` | do_load_as: Resolves a clicked link's raw href against the current page location through the... | gui | 49 | 0 |
| `gui/bui_oof.c` | box_path_of: Box path root..block_id via the box-def parent_id chain (root first), written into... | gui | 30 | 0 |
| `gui/bui_paint.c` | row_align_offset: Horizontal shift a row's text gets from author text-align (center/right): the... | gui | 39 | 0 |
| `gui/bui_popup.c` | action_ext: gui_net_ctx      net;      /* package-only fetcher context: top = the popup's own... | gui | 18 | 0 |
| `gui/bui_replaced.c` | repl_ascent: The part of an inline picture h px tall (margin box) above the baseline: all of it... | gui | 11 | 0 |
| `gui/bui_settings.c` | hosts_refresh: } typedef struct host_pick { const char *want; const char **v; size_t n, cap; }... | gui | 64 | 0 |
| `gui/bui_shared.h` | repl_fx: void fip_clear_hits(browser_window *w); void fip_sync(browser_window *w, const... | gui | 484 | 34 |
| `gui/bui_stack.c` | ov_box_bounds: Fills *out (x/top/w/h only) with the UNION of every rc_box fragment carrying... | gui | 48 | 0 |
| `gui/bui_tabs.c` | load_settings_page: bui_tabs — navigation entry (do_load), the tab strip state and the frame... | gui | 29 | 0 |
| `gui/bui_text.c` | rc_float_bottom: bui_text — text primitives of the content layout: fonts, shaped slices... | gui | 33 | 0 |
| `gui/bui_theme.c` | ui_theme_default: bui_theme — presentation palettes for the Wayland/Cairo GUI. | gui | 6 | 0 |
| `gui/bui_valign.c` | Freedom - vertical-align inside one line box (CSS 2.1 10.8.1, spec/page_view.md). | gui | 8 | 0 |
| `gui/bui_window.h` | ui_input_state: Live editable state for one form text control, aliasing a block of the current... | gui | 78 | 1 |
| `gui/freedom_view.c` | - | gui | 2 | 0 |
| `gui/ui_render.c` | sanitize_utf8_inplace: Rewrites s in place to well-formed UTF-8, replacing any byte that is not... | gui | 29 | 0 |
| `include/about_page.h` | ab_query_len: Classifies url (case-insensitive name). | include | 4 | 5 |
| `include/anchor.h` | anc_collect: Writes target and its element subtree in preorder (*nsub handles), then the... | include | 9 | 6 |
| `include/anti_fp.h` | fp_accept_language_header: #define FP_USER_AGENT \ "Mozilla/5.0 (X11; Linux x86_64; rv:153.0)... | include | 30 | 8 |
| `include/app_menu.h` | am_count: const char *shortcut;   /* "" when none int         checkable;  /* draws a check mark... | include | 25 | 5 |
| `include/audio_sink.h` | aus_play: #define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs catch-up... | include | 8 | 3 |
| `include/block_flow.h` | block_flow (bf_) -- vertical margin collapsing for block-level boxes. | include | 4 | 3 |
| `include/box_blur.h` | Gaussian blur of an 8-bit alpha mask by three box passes per axis (spec/box_blur.md). | include | 5 | 4 |
| `include/box_hit.h` | h: box_hit -- which element a point targets when no text fragment is under it (spec/box_hit.md). | include | 3 | 4 |
| `include/box_style.h` | bx_edges: anything longer fails closed instead of truncating into a wrong match. #define... | include | 32 | 12 |
| `include/box_tree.h` | bt_positioned: Stage 2: one positioned box in the final paint order. | include | 37 | 6 |
| `include/browser.h` | browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link"). msg is... | include | 28 | 4 |
| `include/cached_fetch.h` | cf_set_store: Cache-aware GET. | include | 4 | 3 |
| `include/canvas2d.h` | c2d_save: Setting width/height: cleared to transparent and the context state reset (also for the... | include | 52 | 4 |
| `include/chrome_layout.h` | chl_set_actions: Places n extension action buttons (at most CHL_MAX_ACTIONS) left of the menu... | include | 47 | 4 |
| `include/compositor.h` | cx_style: A box's resolved style, in the SAME value-spaces as css.h: position uses css_position... | include | 11 | 4 |
| `include/css.h` | css_style: A resolved presentation. | include | 169 | 45 |
| `include/css_atrule.h` | car_ops: The questions @supports asks the caller's own engine. prop is lowercased and * both... | include | 11 | 3 |
| `include/css_box.h` | cb_interp_len_px: #ifdef __cplusplus #error "Freedom is pure C (C11). | include | 29 | 5 |
| `include/css_chain.h` | cch_state: The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover... | include | 17 | 5 |
| `include/css_color.h` | cc_pack: Packs a color into a non-negative 0x00RRGGBB integer (suitable for transport * and for... | include | 7 | 15 |
| `include/css_computed.h` | ccm_get: Writes the computed value of the kebab-case property `prop` into out (cap bytes, NUL... | include | 7 | 4 |
| `include/css_counter.h` | cnt_hash: FNV-1a over `len` bytes of an identifier, ASCII case preserved (identifiers are *... | include | 20 | 4 |
| `include/css_decl.h` | The sheet's two string pools -- background url()s, and the ::before/::after | include | 15 | 12 |
| `include/css_gradient.h` | The first url(...) token of val, unquoted and trimmed, into out. | include | 14 | 6 |
| `include/css_import.h` | ci_scan: Reads the leading @import rules of css[0,len) into out (at most cap). | include | 17 | 7 |
| `include/css_index.h` | cix_build: Builds the index over sels[0,n) into *idx, overwriting it (a built index must be *... | include | 8 | 3 |
| `include/css_length.h` | cl_ctx: The state a <length> is measured against. | include | 22 | 9 |
| `include/css_mask.h` | CSS Masking 1, alpha gradients only (spec/css_mask.md). | include | 10 | 4 |
| `include/css_mq.h` | cmq_container: @container condition s[0,len) (optionally led by a container name) is SURELY true... | include | 12 | 5 |
| `include/css_nest.h` | cn_has_nesting: 1 iff some style rule's block holds a nested block (a rule or a conditional... | include | 7 | 4 |
| `include/css_select.h` | css_attr_match: Sub-selector for :not()/:is()/:where(): simple compounds with only *... | include | 48 | 16 |
| `include/css_text.h` | - | include | 17 | 3 |
| `include/css_values.h` | Single owner of CSS value interpretation for colors and backgrounds. | include | 9 | 8 |
| `include/css_vars.h` | cvr_table: Zero-initialise ({0}) before first use. | include | 19 | 5 |
| `include/data_url.h` | du_is_data_url: 16 MiB of encoded text (~12 MiB decoded) -- generous for any real inline icon/... | include | 7 | 14 |
| `include/disk_store.h` | ds_free: Reads and decrypts path. | include | 3 | 5 |
| `include/dnr.h` | dnr_finish: Adds one rule-resource file (a JSON array of rules) of extension ext (0-based, the... | include | 17 | 4 |
| `include/dnr_regex.h` | drx_search: #define DRX_MAX_REPEAT  1000u   /* n and m of {n,m}, as RE2 typedef enum drx_status... | include | 10 | 5 |
| `include/doc_title.h` | doc_title -- the <title> of a received document that has not been laid out yet | include | 3 | 4 |
| `include/dom.h` | dom_place: Where dom_move_children places the moved nodes (insertAdjacent* needs all four: *... | include | 41 | 26 |
| `include/dom_debug.h` | dd_format: Formats doc into out[0..cap) as a NUL-terminated, line-oriented dump (see the spec... | include | 4 | 5 |
| `include/download.h` | dl_should_download: 1 if the response should be saved (attachment, or a non-renderable media... | include | 9 | 4 |
| `include/exact_key.h` | exact_key (ek_) -- a cache key built by OBSERVING every input of what is cached, compared | include | 9 | 4 |
| `include/ext_api.h` | xa_tab: tabs.reload/update/create/remove and runtime.openOptionsPage (spec/ext_pages.md 8): what... | include | 30 | 6 |
| `include/ext_host.h` | xh_out: A message a background produced; data == NULL means that background is gone (crashed or... | include | 12 | 3 |
| `include/ext_msg.h` | xm_parsed: #endif #include <stddef.h> #include <stdint.h> #define XM_MAX_MSG      (1u << 20)... | include | 33 | 5 |
| `include/ext_persist.h` | xp_file_name: #define XP_DIR        "extdata" #define XP_NAME_LEN   64u                       /*... | include | 7 | 3 |
| `include/fb_cmdline.h` | fbc_history_push: #define FBC_BASE_MAX   256    /* bytes of a completion base path #define... | include | 18 | 5 |
| `include/fb_panes.h` | fbp_tab_label: FBP_CSS, FBP_SCRIPT, FBP_NET, FBP_PROFILE,   /* where the JS time went (sampling... | include | 12 | 6 |
| `include/find_text.h` | ft_piece: One laid-out text piece. gap_before = 1: white space separates it from the previous *... | include | 18 | 4 |
| `include/flat_tree.h` | ft_mark_top: lxb_dom_node_t.user of an ELEMENT or text: bit 0 = the node is a direct child of... | include | 8 | 4 |
| `include/flex_layout.h` | fx_item: void fx_abspos_static(int justify, int align, int direction, double cw, double ch... | include | 49 | 14 |
| `include/fmp4.h` | default_dur: fmp4 -- cuts an ISO BMFF byte stream (Media Source Extensions) into initialization... | include | 14 | 4 |
| `include/form.h` | fm_field: One named control. value == NULL is treated as the empty value; name == NULL is *... | include | 12 | 3 |
| `include/frame_broker.h` | fbk_origin_of: Serialized origin ("https://host[:port]", lowercase) or "null" for... | include | 22 | 8 |
| `include/frame_clock.h` | active: frame_clock (fc_) — pure animation frame scheduler. | include | 7 | 3 |
| `include/frame_host.h` | wxs_store: The user's WebExtensions (spec/webext.md): each frame document gets the content... | include | 34 | 4 |
| `include/freebug.h` | fb_entry: One captured console message. text and file are owned by the buffer (NUL-terminated).... | include | 18 | 15 |
| `include/freedom_config.h` | - | include | 60 | 16 |
| `include/gl_wire.h` | glw_reply: or GLW_ERR_SIZE on allocation failure. | include | 34 | 10 |
| `include/gpu_proc.h` | gpu_status: Parent side: gpu_client spawns the process lazily (fork + exec of this binary with... | include | 12 | 7 |
| `include/grid_tracks.h` | Column track sizing by content (CSS Grid 1 sections 11.3 to 11.8). | include | 6 | 1 |
| `include/group_index.h` | gi_build: Groups item i under keys[i] when 0 <= keys[i] < nkeys (other keys are left out). | include | 3 | 4 |
| `include/hls.h` | hls_segment: or variant info. | include | 11 | 6 |
| `include/host_conf.h` | hcf_shipped_dir: Pure. | include | 10 | 5 |
| `include/hostblock.h` | hb_new: } hb_list; typedef enum hb_decision { HB_ALLOW = 0,  /* the host may be contacted... | include | 12 | 5 |
| `include/hostedit.h` | he_edit: Rewrites a hosts-format text without any mention of host (nor of "!host"), then appends... | include | 8 | 4 |
| `include/html_parse.h` | hp_script: One executable <script>. | include | 26 | 28 |
| `include/http_cache.h` | hc_parse_http_date: } hc_class; typedef struct hc_meta { char   final_url[HC_URL_MAX]; char... | include | 19 | 3 |
| `include/identity.h` | idn_defaults: typedef struct idn_config { char   user_agent[IDN_UA_MAX];  /* "" = FP_USER_AGENT... | include | 22 | 6 |
| `include/image_decode.h` | img_pixels: A decoded bitmap that owns its pixel buffer. | include | 14 | 8 |
| `include/image_loader.h` | il_result: #ifdef __cplusplus #error "Freedom is pure C (C11). | include | 10 | 3 |
| `include/img_memo.h` | imc_new: img_memo -- a bounded LRU of decoded images by URL, reused across repaints of one page... | include | 10 | 4 |
| `include/import_map.h` | im_resolve: Resolves specifier as imported from base (the importing module's URL). | include | 10 | 5 |
| `include/input_queue.h` | iq_push: } iq_item; typedef struct iq_queue { iq_item *v;             /* IQ_MAX slots, allocated... | include | 22 | 4 |
| `include/interp.h` | ip_ease: Compute eased t for normalized t ∈ [0,1]. | include | 22 | 4 |
| `include/js_adopt.h` | jad_install: document or on a shadow root. | include | 5 | 3 |
| `include/js_canvas.h` | jc_take_dirty: Installs the 2D context for every scripted page; with load_images != 0 (a trusted... | include | 3 | 2 |
| `include/js_crypto.h` | js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md). | include | 2 | 2 |
| `include/js_cssom.h` | js_cssom -- CSSStyleDeclaration objects shaped like Firefox's (spec/js_cssom.md). | include | 2 | 2 |
| `include/js_cssrule.h` | jcu_install: js_cssrule -- the CSSOM rule tree behind every sheet script can read... | include | 2 | 2 |
| `include/js_doc_all.h` | js_doc_all -- document.all, the one [[IsHTMLDDA]] object of the platform (spec/js_doc_all.md). | include | 2 | 2 |
| `include/js_dom.h` | jd_iframe_track: Tracks iframes already processed by jd_process_iframes, to avoid re-fetching... | include | 26 | 23 |
| `include/js_env.h` | - | include | 4 | 4 |
| `include/js_event_model.h` | js_event_model -- the DOM event interfaces (spec/js_event_model.md). | include | 2 | 2 |
| `include/js_event_target.h` | - | include | 2 | 2 |
| `include/js_ext.h` | jx_port_new: #define JX_MAX_PENDING 8192u   /* messages waiting in the worker (uBOL validates... | include | 20 | 4 |
| `include/js_geom.h` | jg_init: int32_t     x, y, w, h;       /* document coordinates, px int32_t     flags... | include | 22 | 11 |
| `include/js_idl.h` | js_idl -- what the platform's interfaces declare, over the host's own objects (spec/js_idl.md). | include | 3 | 3 |
| `include/js_inner_text.h` | js_inner_text -- HTMLElement.innerText as rendered (HTML 3.2.7, spec/js_inner_text.md). | include | 2 | 2 |
| `include/js_intl.h` | ji_install: Installs `Intl` and the Number/BigInt/Date toLocale* methods that delegate to it. *... | include | 2 | 3 |
| `include/js_link.h` | jl_start: Starts the request of link id on element h. dest is "style" or "script"; a data: url... | include | 4 | 2 |
| `include/js_location.h` | jd_take_history: Drains the history operations page JS performed since the last call: an owned... | include | 9 | 1 |
| `include/js_media.h` | - | include | 2 | 2 |
| `include/js_mse.h` | jme_state: js_mse -- MediaSource / SourceBuffer for a trusted page (spec/mse.md): the appended... | include | 5 | 2 |
| `include/js_named.h` | jnm_install: js_named -- named access on the Window object (HTML 7.2.2.3, spec/js_named.md). | include | 2 | 2 |
| `include/js_native.h` | - | include | 2 | 7 |
| `include/js_policy.h` | jsp_trusted: Trusted-host doctrine (Hito 28): a host the user declared trustworthy TWICE -- its... | include | 7 | 5 |
| `include/js_range.h` | js_range -- Range, StaticRange and Selection (DOM Standard 5, spec/js_range.md). | include | 2 | 2 |
| `include/js_reflect.h` | jrf_install: js_reflect -- the DOM surface every browser has and pages call unguarded... | include | 3 | 6 |
| `include/js_sandbox.h` | js_limits: Per-evaluation resource limits. | include | 38 | 41 |
| `include/js_trusted.h` | jt_take_opens: Drains the recorded window.open targets as "token\turl\n" lines (token 0 =... | include | 17 | 4 |
| `include/js_url.h` | js_url -- the page-visible URL and URLSearchParams classes (spec/url_whatwg.md). | include | 2 | 2 |
| `include/js_wasm.h` | - | include | 2 | 2 |
| `include/js_webauthn.h` | js_webauthn -- WebAuthn as Firefox on Linux answers with no authenticator (spec/js_webauthn.md). | include | 2 | 3 |
| `include/js_webgl.h` | - | include | 1 | 2 |
| `include/json_lite.h` | jsl_parse: Parses one JSON value (surrounding whitespace allowed, nothing else). | include | 22 | 9 |
| `include/lazy_load.h` | - | include | 1 | 2 |
| `include/link_nav.h` | ln_block_reason: Why a reference was blocked, for a precise user-facing notice and for *... | include | 11 | 9 |
| `include/link_preview.h` | - | include | 6 | 4 |
| `include/link_sheets.h` | lks_item: #include <stddef.h> #include <stdint.h> #define LKS_MAX 256u            /* links... | include | 15 | 4 |
| `include/local_store.h` | ls_free: Passphrase variant: generates a random salt, derives the key with Argon2id, * and... | include | 11 | 9 |
| `include/mask_cache.h` | mask_cache (mkc_) -- 8-bit alpha masks retained across frames (spec/mask_cache.md). | include | 11 | 4 |
| `include/media_convert.h` | mcv_video_bytes: Bytes `dst` must hold for mcv_video: aligned rows plus a tail libswscale may... | include | 8 | 4 |
| `include/media_decoder.h` | md_cmd: Communicates with the parent over two pipes: out_fd: decoder → parent (frames, stream... | include | 12 | 7 |
| `include/media_frames.h` | mf_frame: media_frames -- bounded decoded video frames for drawImage(video) on trusted pages... | include | 20 | 9 |
| `include/media_probe.h` | - | include | 9 | 4 |
| `include/mse_player.h` | msp_new: page. | include | 13 | 2 |
| `include/mse_store.h` | mst_remove: Copies a media segment in. | include | 20 | 4 |
| `include/mse_wire.h` | mw_req_ok: #define MW_F_SEEKING 8u typedef struct mw_rep { int32_t   status;             /* 0... | include | 22 | 6 |
| `include/msg_port.h` | mp_transfer: End `side` of channel gid moves from window `from` to window `to` (registers a new... | include | 16 | 5 |
| `include/nav_token.h` | nt_token: include <stdint.h> | include | 11 | 4 |
| `include/net_guard.h` | ng_request: #ifndef __STDC_VERSION__ #error "net_guard requires C11" #endif #ifdef __cplusplus... | include | 9 | 4 |
| `include/net_realm.h` | nr_realm_allows_http: 1 iff plain http:// is acceptable for this realm. | include | 10 | 4 |
| `include/os_sandbox.h` | os_violation: See spec/os_sandbox.md for the full contract.  typedef enum os_status { OS_OK = 0... | include | 15 | 6 |
| `include/page_load.h` | pgl_css: Contract: spec/page_load.md. | include | 12 | 3 |
| `include/page_view.h` | Separates the sheets that precede the document's <style> text (extension, <link>, @import) from... | include | 146 | 19 |
| `include/pdf_export.h` | pe_paginate: Deterministic pagination: lays the rows (document-space tops + heights, in order)... | include | 10 | 5 |
| `include/perf_trace.h` | pt_init: #define PT_MAX_SAMPLES 256 typedef struct pt_stage_stats { uint64_t... | include | 17 | 3 |
| `include/popup_link.h` | pl_note: #define PL_MAX_LINKS 32 #define PL_MAX_TOKEN 65535 #define PL_REL_MAX   8      /*... | include | 16 | 4 |
| `include/pq_seal.h` | pqs_buf_free: DER of the PRIVATE key: secret, the caller seals it before it touches disk. *der... | include | 8 | 3 |
| `include/prefetch.h` | pf_ref: One scanned reference. url is the RAW attribute value (the policy-gated fetcher *... | include | 28 | 6 |
| `include/prefs.h` | prefs_init: Safe defaults (a virgin session: everything private/off, zoom 100%, *... | include | 18 | 7 |
| `include/pres_hints.h` | pres_hints (ph_) -- HTML presentational attributes as zero-specificity style. | include | 10 | 4 |
| `include/profile.h` | profile_close: Loads and decrypts prefs.bin over an out ALREADY initialised (prefs_init). | include | 9 | 3 |
| `include/psl_data.h` | - | include | 7 | 1 |
| `include/render_doc.h` | rd_block: One paint-ready block in document order. text is owned, NUL-terminated and valid... | include | 29 | 7 |
| `include/render_policy.h` | rdp_caps: Render capabilities for a page. | include | 9 | 9 |
| `include/renderer.h` | rd_result_free: Renders untrusted HTML out-of-process and returns an inert title + text. html ==... | include | 7 | 2 |
| `include/req_meta.h` | req_meta -- the request headers that say what a request is for and who asks (spec/req_meta.md). | include | 18 | 10 |
| `include/request_policy.h` | rp_headers_have: 1 when the sanitized block `lines` carries a header called `name`... | include | 11 | 12 |
| `include/scroll_req.h` | srq_encode: Writes r as SRQ_WIRE_N int32: kind, behavior, block, y, margin_top, margin_bottom... | include | 14 | 6 |
| `include/secure_fetch.h` | sf_chain_info: Minimal view of the verified certificate chain, used by sf_check_chain_policy. *... | include | 50 | 8 |
| `include/sel_syntax.h` | sel_syntax (sx_) -- is a selectors string well formed? | include | 3 | 4 |
| `include/settings_page.h` | stp_item: STP_K_HOST,             /* a host row (text only) STP_K_REMOVE,           /* the cross... | include | 35 | 4 |
| `include/sha2.h` | sha_digest_len: sha2 -- one-shot SHA-1 / SHA-256 / SHA-384 / SHA-512 (FIPS 180-4), pure and... | include | 6 | 3 |
| `include/sheet_cache.h` | shc_key: Every input of the parse. | include | 13 | 6 |
| `include/shm_slots.h` | ss_committed: Chooses the slot to paint into: the current one if free, else the other free one. | include | 7 | 2 |
| `include/smooth_scroll.h` | from: smooth_scroll (sms_) -- pure arithmetic of the page's animated scroll: a cubic ease-out... | include | 9 | 4 |
| `include/style_set.h` | Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER | include | 2 | 4 |
| `include/subreq_batch.h` | sqb_res: #include <stddef.h> #define SQB_MAX_JOBS 64 typedef struct sqb_req { const char... | include | 17 | 3 |
| `include/svg_paint.h` | svp_draw: Paints `img` into the rect [x, y, w, h] of `cr`, scaled uniformly and centred... | include | 4 | 3 |
| `include/svg_raster.h` | sr_sniff: 1 when the first element of the document (after BOM, whitespace, the XML *... | include | 6 | 5 |
| `include/svg_render.h` | sv_shape: One paintable shape, already resolved: presentation attributes inherited from the <g>... | include | 32 | 7 |
| `include/tab.h` | tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState... | include | 81 | 13 |
| `include/table_layout.h` | table_layout (tl_) -- used column widths of a table (automatic table layout). | include | 8 | 4 |
| `include/text_case.h` | Case mapping for text-transform and synthesized small caps (spec/text_case.md). | include | 8 | 4 |
| `include/text_shape.h` | tsh_font: Font selector: a css_font_family bucket (CSS_FF_*) plus weight/slant flags. | include | 25 | 8 |
| `include/textfield.h` | tf_init: typedef struct tf_field { char   buf[TF_CAP]; /* content, always NUL-terminated at... | include | 15 | 3 |
| `include/tls_impersonate.h` | ti_req: Request: parent -> helper. | include | 23 | 5 |
| `include/ui.h` | ui_line: A laid-out line is a contiguous slice [offset, offset+len) of the source * text (no... | include | 20 | 6 |
| `include/url.h` | url_parts: Components of a validated absolute https URL, sliced for a JS location object. | include | 20 | 26 |
| `include/url_whatwg.h` | uw_url: #include <stddef.h> #define UW_MAX_LEN ((size_t)32 * 1024 * 1024) typedef enum uw_status... | include | 9 | 4 |
| `include/utf8_step.h` | u8_prev: utf8_step (u8_) -- one caret step over UTF-8 text: every editable line of the browser... | include | 4 | 4 |
| `include/util.h` | — shared pure helpers (no I/O except where noted). | include | 6 | 11 |
| `include/video_controls.h` | vcl_layout: Lays out the bar inside the video rect (x,y,w,h). | include | 23 | 5 |
| `include/video_pick.h` | Which video a click plays (spec/video_pick.md). | include | 5 | 3 |
| `include/video_scan.h` | First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page | include | 3 | 4 |
| `include/wamr_glue.h` | wg_engine_new: WAMR's engine over a BUDGETED allocator: at most budget bytes live (anti-DoS: a... | include | 10 | 4 |
| `include/web_storage.h` | wst_new: web_storage — in-MEMORY localStorage for trusted hosts (owner decision: nothing... | include | 13 | 10 |
| `include/webcaps.h` | wc_caps: Full capability table for one page. | include | 8 | 4 |
| `include/webcrypto.h` | webcrypto (wcr_) -- the primitives behind crypto.subtle (spec/webcrypto.md), over bytes. | include | 26 | 5 |
| `include/webext.h` | wx_cscript: } wx_status; /* WX_RUN_BG: a background script (spec/ext_background.md), run in the... | include | 38 | 10 |
| `include/webext_store.h` | wxs_load_root: Loads every extension under root (a directory whose subdirectories are... | include | 32 | 7 |
| `include/webfont.h` | wf_name_hash: FNV-1a (32-bit) over s[0,n), lowercased per byte, for author family names. | include | 18 | 14 |
| `include/webfont_load.h` | wf_sheet: One collected stylesheet: text plus the URL it was fetched from (the * resolution base... | include | 8 | 5 |
| `include/wire_identity.h` | The connection says what the User-Agent says (spec/wire_identity.md): Firefox 153's TLS | include | 27 | 5 |
| `include/wire_tls.h` | OpenSSL glue of spec/wire_identity.md section 2.1: shapes an SSL_CTX into Firefox 153's ClientHello. | include | 3 | 2 |
| `include/wl_display.h` | wd_pick: Choose the lowest-numbered "wayland-N" (N = digits only) from names[0..n). | include | 6 | 3 |
| `include/wl_guard.h` | wlg_start: wl_guard -- keeps the Wayland connection drained while the GUI thread is busy. | include | 5 | 3 |
| `include/ws_hub.h` | wh_new: #define WH_MAX 8   /* == JD_WS_MAX: sockets per page /* Event kinds delivered to the... | include | 15 | 3 |
| `include/xfer_loop.h` | - | include | 1 | 3 |
| `include/zip_read.h` | zr_open: Parses the central directory of the ZIP in data (borrowed: it must outlive the... | include | 12 | 4 |
| `include/zoom.h` | zm_clamp: stops (50..300) so Ctrl + / Ctrl - land on predictable values, like a mainstream browser. | include | 10 | 5 |
| `install.sh` | Exit immediately if a command exits with a non-zero status, | root | 0 | 0 |
| `run_freedom.sh` | Thin wrapper over the Makefile (single source of truth). | root | 0 | 0 |
| `src/about_page.c` | match_ci: Length of the case-insensitive match of the literal lit at s, or 0 when s does not *... | src | 6 | 0 |
| `src/anchor.c` | — the indicated part of a document and where it sits (spec/anchor.md). | src | 11 | 0 |
| `src/anti_fp.c` | - | src | 23 | 0 |
| `src/app_menu.c` | - | src | 10 | 0 |
| `src/audio_sink.c` | exec_player: SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST have released... | src | 8 | 0 |
| `src/block_flow.c` | block_flow (bf_) -- vertical margin collapsing. | src | 4 | 0 |
| `src/box_blur.c` | box_recip: floor((sum + bw/2) / bw) without a division: m = floor(2^32 / bw) + 1 makes (n * m)... | src | 9 | 0 |
| `src/box_hit.c` | inside: box_hit -- the element under the pointer when no text is (spec/box_hit.md). | src | 5 | 0 |
| `src/box_style.c` | tag_row: One row of the user-agent sheet. | src | 51 | 0 |
| `src/box_tree.c` | layout_block: Block container: stack non-none children vertically, collapsing each child's top *... | src | 39 | 0 |
| `src/browser.c` | clear_status: #include <stdlib.h> #include <math.h> #include <string.h> static void... | src | 52 | 0 |
| `src/cached_fetch.c` | trace: fetcher, and so the same policy, as an uncached request.  #define _POSIX_C_SOURCE 200809L... | src | 14 | 0 |
| `src/canvas2d.c` | singular: Degenerate (draws nothing): not invertible, or scaling past C2D_MAX_SCALE, where one... | src | 80 | 0 |
| `src/chrome_layout.c` | chrome_layout -- browser chrome geometry + identity badge. spec/chrome_layout.md | src | 24 | 0 |
| `src/compositor.c` | eff_z: Not a stacking context: a positioned box with z:auto still paints in the *... | src | 10 | 0 |
| `src/css.c` | parse_num: Parses a leading non-negative number (digits + optional fraction). | src | 108 | 0 |
| `src/css_atrule.c` | keyword_at: Scratch size for one declaration or selector handed to the caller. | src | 12 | 0 |
| `src/css_box.c` | calc_val: bare0: the token was a unitless 0. | src | 58 | 0 |
| `src/css_cascade.c` | cq_container_box: The element's nearest query container's content box for container query units... | src | 20 | 0 |
| `src/css_chain.c` | cch_node: One element's selector inputs (tag/id/classes) plus its css_element view, with *... | src | 40 | 0 |
| `src/css_color.c` | normalize: Trims surrounding ASCII spaces and lowercases into out (CC_TOKEN_MAX bytes). *... | src | 36 | 0 |
| `src/css_computed.c` | put_lp: if (alpha_pct == 0) return putf(out, cap, "rgba(%d, %d, %d, 0)", r, g, b); if (alpha_pct... | src | 54 | 0 |
| `src/css_counter.c` | valid_name: A <custom-ident> usable as a counter name: identifier syntax, not a CSS-wide *... | src | 35 | 0 |
| `src/css_dispatch.c` | is_inert_prop: Properties that are valid CSS but change nothing in a static, non-interactive... | src | 15 | 0 |
| `src/css_expand.c` | interp_time_ms: Parses a CSS time: "2s" → 2000, "500ms" → 500, "0s" → 0. * Returns -1 on... | src | 41 | 0 |
| `src/css_expand_fx.c` | box_shadow_layer: One box-shadow layer: up to four lengths in order dx, dy, blur, spread, an... | src | 41 | 0 |
| `src/css_gradient.c` | find_gradient_call: Locates a gradient function call `fn` (e.g. "linear-gradient(") in v... | src | 33 | 0 |
| `src/css_import.c` | css_import -- @import prelude reader (spec/css_import.md). | src | 19 | 0 |
| `src/css_index.c` | css_index -- see include/css_index.h and spec/css_index.md. | src | 13 | 0 |
| `src/css_internal.h` | css_cq: @container conditions (spec/css_mq.md): a rule inside one is kept and gated per element.... | src | 198 | 6 |
| `src/css_length.c` | cl_unit_eq: ASCII case-insensitive compare of a possibly-unterminated unit slice against a... | src | 25 | 0 |
| `src/css_mask.c` | A layer token can be a whole url(...) (a data: SVG icon is routinely 400-900 bytes): the token... | src | 12 | 0 |
| `src/css_mq.c` | read_word: static int is_space(char c) { return c == ' ' \|\| c == '\t' \|\| c == '\n' \|\| c == '\r'... | src | 41 | 0 |
| `src/css_nest.c` | cn_item: One item of a block body: a declaration [a,b) (open == 0) or a nested block with *... | src | 26 | 0 |
| `src/css_rebase.c` | rem_ident_ch: True for a character that continues a CSS identifier, so a `rem` glued to one is *... | src | 27 | 0 |
| `src/css_select.c` | csel_hex_val: CSS Syntax 4.3.7 escape consumption (moved from css.c; shared by quoted content... | src | 64 | 0 |
| `src/css_text.c` | --- text-presentation extensions (Hito 23b-6) --- | src | 17 | 0 |
| `src/css_values.c` | light_dark_arg: light-dark(<light>, <dark>) (CSS Color 5 section 6) at v: copies the LIGHT... | src | 18 | 0 |
| `src/css_vars.c` | find_slot: Index into t->slot where name lives, or the empty slot where it would go. * Requires... | src | 18 | 0 |
| `src/data_url.c` | b64_val: 0-63 for a base64 alphabet character, -1 otherwise. | src | 11 | 0 |
| `src/disk_store.c` | fsync_dir: Best-effort fsync of the directory holding path, for crash durability of the * rename. | src | 6 | 0 |
| `src/dnr.c` | Within one priority: allow = allowAllRequests > block > upgradeScheme > redirect. | src | 58 | 0 |
| `src/dnr_regex.c` | perl_class: return (int)r->nn++; } static int new_class(parser *ps) { drx *r = ps->r; if (r->nc... | src | 50 | 0 |
| `src/doc_title.c` | doc_title -- the <title> of a received document that has not been laid out yet. | src | 12 | 0 |
| `src/dom.c` | top_slot: Shadow content mirrored under a host (flat_tree.h) is another tree: a host's text and... | src | 98 | 0 |
| `src/dom_debug.c` | dd_cursor: Bounded write cursor: `pos` bytes are committed to `out` (always leaving room for the... | src | 24 | 0 |
| `src/download.c` | lc: download — pure helpers for "save this resource to disk". | src | 12 | 0 |
| `src/exact_key.c` | - | src | 6 | 0 |
| `src/ext_api.c` | sl_from: char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1... | src | 77 | 0 |
| `src/ext_host.c` | emit_locked: int             efd; xh_host        *h[WX_MAX_EXTS]; size_t          n; xh_out... | src | 14 | 0 |
| `src/ext_msg.c` | tab_prefix: } static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key) { for (size_t... | src | 23 | 0 |
| `src/ext_persist.c` | - | src | 5 | 0 |
| `src/fb_cmdline.c` | - | src | 13 | 0 |
| `src/fb_panes.c` | - | src | 10 | 0 |
| `src/find_text.c` | find_text (ft_) -- find in page over the rendered text. spec/find_text.md. | src | 12 | 0 |
| `src/flat_tree.c` | move_node: return (n == NULL \|\| n == root) ? | src | 12 | 0 |
| `src/flex_layout.c` | nn: model (9.7): grow distributes positive free space by grow factor and shrink distributes... | src | 42 | 0 |
| `src/fmp4.c` | span: } if (is(&b, "tkhd")) tkhd(t, &b, w, h); else if (is(&b, "mdhd")) mdhd(t, &b); else if... | src | 33 | 0 |
| `src/form.c` | put_char: No I/O, no global state. | src | 8 | 0 |
| `src/frame_broker.c` | - | src | 12 | 0 |
| `src/frame_clock.c` | - | src | 4 | 0 |
| `src/frame_host.c` | fh_job: One frame load: fetch + confined worker + its first load. | src | 55 | 0 |
| `src/freebug.c` | - | src | 9 | 0 |
| `src/freedom.c` | hl_frames: Frames of a trusted page, headless: the same frame_host the window drives, so the... | src | 51 | 0 |
| `src/gl_wire.c` | blob_kind: Argument kinds, one char per argument: i any 32 bits   f float bits   n id 1..MAX   z... | src | 22 | 0 |
| `src/gpu_exec.c` | canvas_storage: } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if... | src | 28 | 0 |
| `src/gpu_proc.c` | confine: Confinement before the driver loads. | src | 14 | 0 |
| `src/grid_tracks.c` | track_reads: } else if (t == CSS_TRACK_MAX_CONTENT) { r.lo = r.hi = SK_MAX; } else if (t > 0 &&... | src | 14 | 0 |
| `src/group_index.c` | group_index (gi_) -- spec/group_index.md. | src | 2 | 0 |
| `src/hls.c` | last_char: Finds the last occurrence of character `c` in `s` (length `n`). * Returns NULL if not... | src | 20 | 0 |
| `src/host_conf.c` | read_conf: } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0)... | src | 14 | 0 |
| `src/hostblock.c` | table_probe: Finds the slot for key (length klen) in t, which must have a free slot. | src | 23 | 0 |
| `src/hostedit.c` | valid_host: #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c... | src | 17 | 0 |
| `src/html_parse.c` | node_next: }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if... | src | 31 | 0 |
| `src/http_cache.c` | days_from_civil: #define HC_MAGIC      "FHC1\n" #define HC_NAME_HEX   64u #define HC_EVICT_EVERY... | src | 38 | 0 |
| `src/identity.c` | tag_valid: size_t n = strlen(ua); if (n >= IDN_UA_MAX) return -1; int printable = 0; for (size_t... | src | 23 | 0 |
| `src/image_decode.c` | jpeg_err_ctx: libjpeg error manager that longjmps instead of calling exit(), so a hostile JPEG *... | src | 27 | 0 |
| `src/image_loader.c` | destroy: if (free_ctx != NULL) free_ctx(fetch_ctx); return NULL; }... | src | 12 | 0 |
| `src/img_memo.c` | - | src | 13 | 0 |
| `src/import_map.c` | str: A JSON string into an owned UTF-8 buffer (escapes decoded; a lone surrogate or a * raw... | src | 22 | 0 |
| `src/input_queue.c` | is_motion: it->submit_node = -1; } void iq_item_free(iq_item *it) { if (it == NULL) return... | src | 14 | 0 |
| `src/interp.c` | solve_bezier_t: } static double sample_bezier_dx(double t, double cx1, double cx2) { return 3.0... | src | 19 | 0 |
| `src/js_adopt.c` | - | src | 2 | 0 |
| `src/js_canvas.c` | canvas_alloc: return cv; } static double arg_num(JSContext *ctx, int argc, JSValueConst *argv... | src | 43 | 0 |
| `src/js_crypto.c` | js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md). | src | 22 | 0 |
| `src/js_css_props.inc` | Generated by tools/css_props.py from a Firefox 153 dump (make css-props). | src | 4 | 1 |
| `src/js_cssom.c` | jcso_ua_display: "  var gcs=function getComputedStyle(el){ var pseudo=arguments[1];\n" "... | src | 4 | 0 |
| `src/js_cssrule.c` | - | src | 1 | 0 |
| `src/js_custom_elements.c` | - | src | 1 | 0 |
| `src/js_custom_elements.h` | Private to js_dom.c: installs Custom Elements v1 (spec/js_custom_elements.md) on top of the... | src | 2 | 2 |
| `src/js_doc_all.c` | - | src | 2 | 0 |
| `src/js_dom.c` | jd_handle: Coerces a JS argument to a node handle. | src | 74 | 0 |
| `src/js_dom_ext.c` | - | src | 14 | 0 |
| `src/js_dom_ext.h` | Private to js_dom.c / js_dom_ext.c: installs the DOM Standard extras (tree | src | 2 | 2 |
| `src/js_dom_internal.h` | Private to the js_dom family (js_dom.c, js_fetch.c, js_events.c, js_embed.c): the context... | src | 4 | 4 |
| `src/js_embed.c` | try_create_iframe_from_script: Scans an inline script body for `video[N]` or `video_data`... | src | 5 | 0 |
| `src/js_env.c` | m_perf_now: performance.now: coarsened elapsed since the origin bound at install time, so * it... | src | 34 | 0 |
| `src/js_event_model.c` | - | src | 1 | 0 |
| `src/js_event_target.c` | EventTarget: "    a.push({f:f,c:c,once:!!(o&&typeof o==='object'&&o.once),gone:false}); }\n" "... | src | 3 | 0 |
| `src/js_events.c` | jd_eval_default_action: Runs one engine event-dispatch expression and maps its result to the C... | src | 15 | 0 |
| `src/js_ext.c` | jx_channel: void jx_port_set_seq(jx_port *p, int32_t seq) { if (p != NULL && seq >= 0 && seq <... | src | 14 | 0 |
| `src/js_fetch.c` | jd_pack_ptr: Carry the host fetch fn + its ctx as a function's closure data, each split into... | src | 12 | 0 |
| `src/js_geom.c` | unite: Grows the rect at *x..*h to contain bx..bh; returns 1 if it changed. | src | 27 | 0 |
| `src/js_idl.c` | - | src | 2 | 0 |
| `src/js_idl_len.inc` | Generated by tools/idl_lengths.py from Firefox 153 (make idl-lengths). | src | 0 | 1 |
| `src/js_idl_parent.inc` | Generated by tools/idl_parents.py from Firefox 153 (make idl-parents). | src | 0 | 1 |
| `src/js_inner_text.c` | - | src | 1 | 0 |
| `src/js_intl.c` | - | src | 1 | 0 |
| `src/js_link.c` | jl_hook: js_link -- see include/js_link.h and spec/link_sheets.md.  #include "js_link.h"... | src | 8 | 0 |
| `src/js_location.c` | jd_lp_set: Defines a string property on the __locParts data object from a (ptr,len) span. * The... | src | 9 | 0 |
| `src/js_location_internal.h` | Private to js_dom.c / js_location.c: the dom.histTarget native lives with the | src | 2 | 2 |
| `src/js_media.c` | jm_hook: The hook rides as the native function's own data (never reachable from page script): a... | src | 5 | 0 |
| `src/js_mse.c` | state_of: if (s != NULL) { s->fn = fn; s->ctx = ctx; } return s; } static void... | src | 19 | 0 |
| `src/js_named.c` | - | src | 2 | 0 |
| `src/js_native.c` | jn_css_ok: __cssOk(decl): 1 when the cascade keeps `decl` ("prop: value") whole. | src | 6 | 0 |
| `src/js_native_internal.h` | js_context: One engine value the host keeps for the lifetime of a context, out of the page's... | src | 3 | 30 |
| `src/js_policy.c` | eq_ci: js_policy — implementation: pure per-host JavaScript policy decision. | src | 6 | 0 |
| `src/js_range.c` | - | src | 1 | 0 |
| `src/js_reflect.c` | - | src | 3 | 0 |
| `src/js_sandbox.c` | js_mem_state: We enforce the heap cap ourselves (not via JS_SetMemoryLimit, whose check runs... | src | 69 | 0 |
| `src/js_trusted.c` | ws_payload: } void jt_ws_ops_free(jt_ws_op *ops, size_t n) { if (ops == NULL) return; for... | src | 20 | 0 |
| `src/js_url.c` | parts: "    toJSON(){ return V(this)[HREF]; }\n" "    static canParse(url,base=undefined){... | src | 6 | 0 |
| `src/js_wasm.c` | name_js: } } static JSValue to_js(JSContext *ctx, const wasm_val_t *v) { switch (v->kind) { case... | src | 31 | 0 |
| `src/js_webauthn.c` | - | src | 1 | 0 |
| `src/js_webgl.c` | n_create: for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) free(st->s[i].b); free(st); } static... | src | 11 | 0 |
| `src/js_webgl_consts.h` | WebGL constants (generated once from the GLES 2/3 headers plus the WebGL-only names). | src | 1 | 1 |
| `src/json_lite.c` | parse_string: for (int k = 0; k < 4; ++k) { char c = p->s[p->i + (size_t)k]; v <<= 4; if (c >=... | src | 34 | 0 |
| `src/link_nav.c` | clean_href: Removes tab/newline/CR anywhere and trims leading/trailing spaces, in place * into out. | src | 10 | 0 |
| `src/link_preview.c` | link_preview -- the status-strip description of a hovered link (spec/link_preview.md). | src | 7 | 0 |
| `src/link_sheets.c` | has_token: struct lks_set { lks_entry e[LKS_MAX]; size_t    n; uint32_t  next_id; }; static char... | src | 18 | 0 |
| `src/local_store.c` | - | src | 31 | 0 |
| `src/mask_cache.c` | One retained mask. tick orders recency (larger = more recent); buf NULL = free slot. | src | 14 | 0 |
| `src/media_convert.c` | media_convert -- decoded AVFrame to wire bytes. | src | 10 | 0 |
| `src/media_decoder.c` | send_error: #include <signal.h> #include <stdint.h> #include <stdio.h> #include <stdlib.h>... | src | 26 | 0 |
| `src/media_frames.c` | - | src | 8 | 0 |
| `src/media_frames_run.c` | rd_until: #include <string.h> #include <sys/wait.h> #include <time.h> #include <unistd.h>... | src | 6 | 0 |
| `src/media_probe.c` | mp4_walk: typedef struct walk { int boxes; mpr_info *out; int have_meta; } walk; static void... | src | 15 | 0 |
| `src/mse_player.c` | data_end: Where playback from pos must stop for lack of data: the nearest end of a buffered range. | src | 51 | 0 |
| `src/mse_store.c` | free_init_slot: if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i)... | src | 11 | 0 |
| `src/mse_wire.c` | - | src | 10 | 0 |
| `src/msg_port.c` | - | src | 8 | 0 |
| `src/nav_token.c` | nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md | src | 10 | 0 |
| `src/net_guard.c` | net_guard -- see include/net_guard.h and spec/net_guard.md. | src | 14 | 0 |
| `src/net_realm.c` | ends_with_realm: True if the lowercased host (length n) ends with ".suffix" AND has at least one... | src | 10 | 0 |
| `src/os_sandbox.c` | os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks... | src | 49 | 0 |
| `src/page_load.c` | css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for... | src | 16 | 0 |
| `src/page_view.c` | round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one... | src | 117 | 0 |
| `src/page_view_internal.h` | pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box... | src | 207 | 8 |
| `src/pdf_export.c` | - | src | 4 | 0 |
| `src/perf_trace.c` | - | src | 12 | 0 |
| `src/popup_link.c` | - | src | 8 | 0 |
| `src/pq_seal.c` | derive_key: pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out) { if (der ==... | src | 11 | 0 |
| `src/prefetch.c` | ci_starts: static int is_ws(char c) { return c == ' ' \|\| c == '\t' \|\| c == '\n' \|\| c == '\r' \|\|... | src | 30 | 0 |
| `src/prefs.c` | url_valid: A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is... | src | 26 | 0 |
| `src/pres_hints.c` | pres_hints (ph_) -- see include/pres_hints.h and spec/pres_hints.md. | src | 14 | 0 |
| `src/profile.c` | keyfile_create: #include <unistd.h> #include <openssl/crypto.h> #include <openssl/rand.h>... | src | 9 | 0 |
| `src/pv_canvas.c` | - | src | 6 | 0 |
| `src/pv_container.c` | node_next: pv_container — author flex/grid containers as structure: the builder helpers, the... | src | 51 | 0 |
| `src/pv_inline.c` | is_bold_tag: Tags the user-agent sheet renders bold. | src | 43 | 0 |
| `src/pv_links.c` | - | src | 5 | 0 |
| `src/pv_live.c` | oof_line: The line state of the flow while an out-of-flow region is walked: the region takes no... | src | 21 | 0 |
| `src/pv_media.c` | srcset_slot_width: Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns the... | src | 18 | 0 |
| `src/pv_style.c` | ua_face: if (cs->margin_bottom != CSS_LEN_UNSET) h -= (double)cs->margin_bottom; return (h >... | src | 48 | 0 |
| `src/pv_svg_markup.c` | svm_escaped: while (nc < o->n + n + 1) nc *= 2; char *g = (char *)realloc(o->b, nc); if (g ==... | src | 12 | 0 |
| `src/render_doc.c` | rd_push: Appends one block, taking owned copies of text (required) and href (optional). *... | src | 25 | 0 |
| `src/render_policy.c` | - | src | 5 | 0 |
| `src/renderer.c` | - | src | 6 | 0 |
| `src/req_meta.c` | req_meta -- see include/req_meta.h and spec/req_meta.md. | src | 30 | 0 |
| `src/request_policy.c` | public_suffix_labels: Number of labels of the public suffix (eTLD) of a lowercased host... | src | 17 | 0 |
| `src/scroll_req.c` | element_scroll: The element's scroll for one block alignment inside the optimal viewing region *... | src | 8 | 0 |
| `src/secure_fetch.c` | tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a... | src | 91 | 0 |
| `src/sel_syntax.c` | sel_syntax (sx_) -- is a selectors string well formed? | src | 20 | 0 |
| `src/settings_page.c` | flow: match(b, text); b->y += h; } static void shortcut(builder *b, const char *keys, const char... | src | 54 | 0 |
| `src/sha2.c` | pad_tail: Pads the tail of a message into at most two blocks of `bs` bytes with a... | src | 15 | 0 |
| `src/sheet_cache.c` | sheet_cache -- see include/sheet_cache.h and spec/sheet_cache.md. | src | 17 | 0 |
| `src/smooth_scroll.c` | smooth_scroll (sms_) -- spec/smooth_scroll.md. | src | 6 | 0 |
| `src/style_set.c` | has_layer: #include <stdlib.h> #include <string.h> static uint64_t fnv1a(const char *s, size_t... | src | 4 | 0 |
| `src/subreq_batch.c` | subreq_batch -- see include/subreq_batch.h and spec/subreq_async.md. | src | 20 | 0 |
| `src/svg_paint.c` | svg_paint — Cairo back end for the shapes svg_render extracted. | src | 11 | 0 |

Next: [INDEX_p2.md](INDEX_p2.md)
