# Index (page 2 of 2)
Previous: [INDEX.md](INDEX.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `tests/test_image_decode.c` | test_png_16bit_is_srgb: A 16-bit PNG with no gamma chunk is sRGB like any other (PNG 13.13)... | tests | 38 | 0 |
| `tests/test_img_memo.c` | - | tests | 6 | 0 |
| `tests/test_import_map.c` | tres: Test URL resolver: absolute https passes, "/x" is origin-relative, "./x" and "../x" * are... | tests | 8 | 0 |
| `tests/test_input_queue.c` | test_input_queue -- spec/input_queue.md | tests | 11 | 0 |
| `tests/test_interp.c` | assert_float_equal: ip_ease_fn fns_0to0[] = { { .kind = IP_EASE_LINEAR }, { .kind = IP_EASE_EASE... | tests | 37 | 0 |
| `tests/test_js_dom.c` | fake_net: HTMLAnchorElement URL decomposition (HTML 4.6.3): YouTube routes on a.pathname and... | tests | 310 | 0 |
| `tests/test_js_env.c` | test_install_identity_override: The user's identity override (spec/identity.md) reaches... | tests | 32 | 0 |
| `tests/test_js_geom.c` | test_same_node_unions: assert_int_equal(jg_add(&t, 2, 0, 0, 5, 5), 0)... | tests | 11 | 0 |
| `tests/test_js_intl.c` | - | tests | 15 | 0 |
| `tests/test_js_native.c` | test_gecko_errors: The engine reports errors the way the claimed browser's engine (SpiderMonkey)... | tests | 42 | 0 |
| `tests/test_js_policy.c` | test_trusted_requires_both_signals: Hito 28: a host is TRUSTED (full author CSS + images, on top... | tests | 5 | 0 |
| `tests/test_js_reflect.c` | test_js_reflect -- spec/js_reflect.md: each row is one page expression and the answer Firefox... | tests | 21 | 0 |
| `tests/test_js_sandbox.c` | test_limits_default_heap_holds_real_bundles: A real site bundle (YouTube: ~1.2 MB of minified... | tests | 50 | 0 |
| `tests/test_js_wasm.c` | test_standalone_memory: new WebAssembly.Memory(descriptor) (JS API 5.2): a standalone memory... | tests | 17 | 0 |
| `tests/test_link_nav.c` | test_resolve_long_bundle_target: Modern bundle URLs exceed the old 4096 target cap (google's xjs... | tests | 22 | 0 |
| `tests/test_link_preview.c` | Suite for link_preview (spec/link_preview.md). | tests | 13 | 0 |
| `tests/test_local_store.c` | - | tests | 18 | 0 |
| `tests/test_mask_cache.c` | - | tests | 10 | 0 |
| `tests/test_media_convert.c` | test_media_convert -- spec/media_convert.md. | tests | 12 | 0 |
| `tests/test_media_decoder.c` | test_pacer_paces_by_pts_delta: #include "media_decoder.h" /* First frame anchors the epoch and... | tests | 6 | 0 |
| `tests/test_media_frames.c` | test_media_frames -- spec/media_frames.md. | tests | 14 | 0 |
| `tests/test_media_probe.c` | make_mp4: #include <cmocka.h> #include "media_probe.h" static size_t put32(uint8_t *p, uint32_t... | tests | 9 | 0 |
| `tests/test_msg_port.c` | test_msg_port -- CMocka suite for the pure cross-window MessagePort registry (spec/msg_port.md). | tests | 6 | 0 |
| `tests/test_nav_token.c` | Suite for nav_token (spec/nav_token.md). | tests | 7 | 0 |
| `tests/test_net_guard.c` | Suite for net_guard (spec/net_guard.md). | tests | 10 | 0 |
| `tests/test_net_realm.c` | test_classify_host_lookalikes: static void test_classify_host_i2p(void **state) { (void)state... | tests | 13 | 0 |
| `tests/test_os_sandbox.c` | test_policy_denies_io_uring: io_uring is a seccomp-bypass primitive (its IORING_OP_* operations... | tests | 24 | 0 |
| `tests/test_page_load.c` | test_page_load -- page_load, image_loader and the tab's non-waiting calls (spec/page_load.md) | tests | 18 | 0 |
| `tests/test_page_view.c` | ids_probe: spec/page_view.md "Los ids de la vista son handles del DOM vivo": with a resolver the... | tests | 256 | 0 |
| `tests/test_pdf_export.c` | - | tests | 30 | 0 |
| `tests/test_perf_trace.c` | - | tests | 12 | 0 |
| `tests/test_popup_link.c` | test_popup_link -- CMocka suite for the pure opener/popup registry (spec/popup_link.md). | tests | 8 | 0 |
| `tests/test_pq_seal.c` | test_requires_both_secrets_and_detects_tamper: static void test_each_seal_is_fresh(void **state)... | tests | 7 | 0 |
| `tests/test_prefetch.c` | Tests for prefetch (Hito 29): pure lookahead scanner + parallel download pool. | tests | 19 | 0 |
| `tests/test_prefs.c` | - | tests | 15 | 0 |
| `tests/test_pres_hints.c` | test_pres_hints -- HTML presentational attributes (spec/pres_hints.md). | tests | 14 | 0 |
| `tests/test_profile.c` | dir: include "prefs.h" include "profile.h" | tests | 17 | 0 |
| `tests/test_render_doc.c` | first_kind: #include "flex_layout.h" #include "page_view.h" #include "render_doc.h" #include... | tests | 38 | 0 |
| `tests/test_render_policy.c` | test_image_allow_data_url: A data: URI embeds its bytes inline: no socket opens, so it skips the... | tests | 21 | 0 |
| `tests/test_renderer.c` | test_render_binary_does_not_crash_parent: (void)state; rd_result r... | tests | 8 | 0 |
| `tests/test_req_meta.c` | req_meta: what each request says about itself (spec/req_meta.md), against Firefox 153. | tests | 6 | 0 |
| `tests/test_request_policy.c` | test_site_of_psl: } static void test_site_of_multi_suffix(void **state) { (void)state; char... | tests | 17 | 0 |
| `tests/test_scroll_req.c` | test_scroll_req -- spec/scroll_req.md (tanda 104). | tests | 10 | 0 |
| `tests/test_secure_fetch.c` | drop_srv: A loopback TLS server that takes each request and drops the connection without... | tests | 64 | 0 |
| `tests/test_settings_page.c` | Suite for settings_page (spec/settings_page.md). | tests | 12 | 0 |
| `tests/test_sha2.c` | test_sha2 -- CMocka suite for the pure SHA-1/256/384/512 (FIPS 180-4 vectors). | tests | 7 | 0 |
| `tests/test_sheet_cache.c` | Suite for sheet_cache (spec/sheet_cache.md). | tests | 22 | 0 |
| `tests/test_shm_slots.c` | - | tests | 4 | 0 |
| `tests/test_site_panel.c` | Suite for site_panel (spec/site_panel.md). | tests | 13 | 0 |
| `tests/test_smooth_scroll.c` | Tests for smooth_scroll (spec/smooth_scroll.md). | tests | 7 | 0 |
| `tests/test_style_set.c` | test_earlier_duplicate_dropped: #include <stdint.h> #include <stdlib.h> #include <string.h>... | tests | 6 | 0 |
| `tests/test_subreq_batch.c` | subreq_batch (spec/subreq_async.md): parallelism, issue order, refusals, reuse. | tests | 13 | 0 |
| `tests/test_svg_raster.c` | tests/test_svg_raster.c -- CMocka suite for SVG-as-image rasterization (sr_). spec/svg_raster.md... | tests | 10 | 0 |
| `tests/test_svg_render.c` | tests/test_svg_render.c — CMocka suite for the pure inline-SVG parser (sv_). | tests | 19 | 0 |
| `tests/test_tab.c` | sink_cap: Served-stylesheet sink (spec/webfont.md b3b): the parent observes each served 2xx CSS... | tests | 232 | 0 |
| `tests/test_table_layout.c` | test_table_layout -- automatic table layout (spec/table_layout.md). | tests | 14 | 0 |
| `tests/test_text_case.c` | - | tests | 4 | 0 |
| `tests/test_text_shape.c` | inked_pixels: Given a Private Use Area code point that no installed face covers (an icon font... | tests | 30 | 0 |
| `tests/test_textfield.c` | - | tests | 8 | 0 |
| `tests/test_tls_impersonate.c` | - | tests | 11 | 0 |
| `tests/test_ui.c` | assert_line: Build: make test   ;   ASan: make asan  #include <stdarg.h> #include <stddef.h>... | tests | 13 | 0 |
| `tests/test_url.c` | test_validate_long_bundle_url: Modern bundle URLs exceed 2048 bytes (google.com's xjs script URL... | tests | 50 | 0 |
| `tests/test_url_whatwg.c` | test_url_whatwg -- spec/url_whatwg.md. | tests | 5 | 0 |
| `tests/test_video_controls.c` | - | tests | 8 | 0 |
| `tests/test_video_pick.c` | - | tests | 9 | 0 |
| `tests/test_web_storage.c` | - | tests | 9 | 0 |
| `tests/test_webcaps.c` | mk: projection, and the headless operator-flag path.  #include <setjmp.h> #include <stdarg.h>... | tests | 13 | 0 |
| `tests/test_webfont.c` | - | tests | 13 | 0 |
| `tests/test_webfont_load.c` | test_b64: if (b == NULL) { fclose(f); return NULL; } if (fread(b, 1, (size_t)sz, f) !=... | tests | 16 | 0 |
| `tests/test_wl_display.c` | test_wl_display — CMocka suite for the pure Wayland socket picker. | tests | 5 | 0 |
| `tests/test_wl_guard.c` | test_guard_starts_idles_and_stops_promptly: The helper starts on a live display, tolerates an... | tests | 5 | 0 |
| `tests/test_ws_hub.c` | wait_notify: #include <string.h> #include <cmocka.h> #include "ws_hub.h" typedef struct rec {... | tests | 13 | 0 |
| `tests/test_zoom.c` | - | tests | 11 | 0 |
| `tests/tiny_mp4.h` | 64x48, 2 s H.264 test clip (ffmpeg testsrc, faststart): the <video> load tests... | tests | 0 | 3 |
| `tests/tiny_ts.h` | 32x32, 10 frames H.264 in MPEG-TS (ffmpeg testsrc): carries an SDT, whose service name makes... | tests | 0 | 1 |
| `tools/csplit.py` | Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith).... | tools | 5 | 0 |
| `tools/fbench.py` | fbench -- turn the PNG pairs `make parity` leaves behind into something you can act on. | tools | 11 | 0 |
| `tools/ffgeom.py` | ffgeom -- Firefox geometry as TEXT, no image reading. | tools | 12 | 0 |
| `tools/ffq.py` | ffq -- ask Firefox what it computed, as TEXT. | tools | 1 | 0 |
| `tools/ffshot.py` | ffshot -- full-page Firefox screenshot at a FIXED viewport, for `make parity`/`make wpt`. | tools | 1 | 0 |
| `tools/fftime.py` | fftime -- Firefox's time from "navigate" to "painted and idle", for `make fbench`. | tools | 1 | 0 |
| `tools/gen_psl.c` | sort_unique: v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap *... | tools | 8 | 0 |
| `tools/guiscroll.py` | guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime... | tools | 4 | 0 |
| `tools/guishot.py` | guishot -- a picture of the REAL Freedom window for the README. | tools | 2 | 0 |
| `tools/guistall.py` | guistall -- how long the REAL Freedom window stops answering while the user interacts.... | tools | 5 | 0 |
| `tools/guitime.py` | guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". | tools | 3 | 3 |
| `tools/mutate.py` | mutate -- compile-time mutation testing for the CMocka suites. | tools | 6 | 0 |
| `tools/pngdiff.c` | pd_reader_open: Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so *... | tools | 14 | 0 |
| `tools/pngprof.py` | pngprof -- structural ink-profile dump for page screenshots. | tools | 4 | 0 |
| `tools/prune.py` | prune -- cut a corpus page down to ONE subtree, keeping its whole ancestor chain. | tools | 1 | 0 |
| `tools/snapshot.py` | Freeze a live page into one self-contained HTML file for `make parity`. | tools | 6 | 0 |
| `tools/snapshot_age.py` | Report parity snapshots older than N days (stamped by tools/snapshot.py). | tools | 1 | 0 |

