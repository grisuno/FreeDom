# Freedom — pure C11, security-hardened by default.
# Targets: all (build src), test (cmocka suites), itest (network closure of Hito 1),
#          asan (suites under ASan+UBSan), fuzz / fuzz-js (libFuzzer), clean.

CC        ?= cc
STD        = -std=c11
WARN       = -Wall -Wextra -Werror -Wshadow -Wpointer-arith -Wvla -Wwrite-strings
# -fvisibility=hidden: the freedom binary exports NO public API, so keep all our
# symbols out of .dynsym. This is both hardening (minimal dynamic symbol surface)
# and a correctness guard: without it an executable symbol PREEMPTS the same-named
# symbol in a linked library process-wide. Concretely, hostblock uses the hb_ prefix
# and HarfBuzz (linked since Hito 25) exports a public hb_free; the executable's
# hb_free would interpose HarfBuzz's internal allocator and crash it. Hiding our
# symbols resolves this and any future project/library name clash at the source.
HARDEN     = -fstack-protector-strong -fstack-clash-protection -fcf-protection=full \
             -D_FORTIFY_SOURCE=3 -fPIE -fvisibility=hidden
OPT        = -O2
LDHARDEN   = -pie -Wl,-z,relro,-z,now,-z,noexecstack

LEXBOR_CFLAGS := $(shell pkg-config --cflags lexbor 2>/dev/null)
LEXBOR_LIBS   := $(shell pkg-config --libs lexbor 2>/dev/null || echo -llexbor)
CMOCKA_CFLAGS := $(shell pkg-config --cflags cmocka 2>/dev/null)
CMOCKA_LIBS   := $(shell pkg-config --libs cmocka 2>/dev/null || echo -lcmocka)

# image_decode (PNG + JPEG): libpng comes in transitively via Cairo; libjpeg-turbo
# is linked explicitly (-ljpeg) only where image_decode.o is. Decoding hostile bytes
# runs inside the confined worker (seccomp + Landlock); see spec/image_decode.md.
PNG_CFLAGS    := $(shell pkg-config --cflags libpng 2>/dev/null)
PNG_LIBS      := $(shell pkg-config --libs libpng 2>/dev/null || echo -lpng16)
JPEG_CFLAGS   := $(shell pkg-config --cflags libjpeg 2>/dev/null)
JPEG_LIBS     := $(shell pkg-config --libs libjpeg 2>/dev/null || echo -ljpeg)
WEBP_CFLAGS   := $(shell pkg-config --cflags libwebp 2>/dev/null)
WEBP_LIBS     := $(shell pkg-config --libs libwebp 2>/dev/null || echo -lwebp)
IMG_CFLAGS    := $(PNG_CFLAGS) $(JPEG_CFLAGS) $(WEBP_CFLAGS)
# zlib: libpng already loads it; zip_read (spec/webext.md section 8) inflates extension packages with it.
ZLIB_LIBS     := $(shell pkg-config --libs zlib 2>/dev/null || echo -lz)
IMG_LIBS      := $(PNG_LIBS) $(JPEG_LIBS) $(WEBP_LIBS) $(ZLIB_LIBS)

# Media decoder (Fase 1): FFmpeg for demuxing + decoding H.264/H.265 from
# MPEG-TS segments. Linked into the main binary and called via re-exec as
# --media-decoder. Used only for video playback, never by the page worker.
AV_CFLAGS   := $(shell pkg-config --cflags libavformat libavcodec libavutil libswscale 2>/dev/null)
AV_LIBS     := $(shell pkg-config --libs libavformat libavcodec libavutil libswscale 2>/dev/null || echo -lavformat -lavcodec -lavutil -lswscale)

# UI (Hito 4+): Wayland + Cairo + xkbcommon for the browser GUI. fontconfig is
# linked explicitly so the GUI can call FcFini() at shutdown (clean leak exit).
WL_CFLAGS   := $(shell pkg-config --cflags wayland-client wayland-cursor cairo fontconfig xkbcommon 2>/dev/null)
WL_LIBS     := $(shell pkg-config --libs wayland-client wayland-cursor cairo fontconfig xkbcommon 2>/dev/null || echo -lwayland-client -lwayland-cursor -lcairo -lfontconfig -lxkbcommon)
# text_shape (Hito 25): HarfBuzz shaping for the trusted-side painter. Cairo (with
# its FreeType backend, cairo-ft.h) + HarfBuzz + FreeType + fontconfig. Owner-
# authorized dependency: it shapes hostile UTF-8 (fuzzed) with LOCAL fonts only,
# runs on the trusted side, and never enters the confined worker. See spec/text_shape.md.
TSH_CFLAGS  := $(shell pkg-config --cflags cairo harfbuzz freetype2 fontconfig 2>/dev/null)
TSH_LIBS    := $(shell pkg-config --libs cairo harfbuzz freetype2 fontconfig 2>/dev/null || echo -lcairo -lharfbuzz -lfreetype -lfontconfig)

WL_SCANNER  := wayland-scanner
WL_PROTODIR := $(shell pkg-config --variable=pkgdatadir wayland-protocols 2>/dev/null)
XDG_XML     := $(WL_PROTODIR)/stable/xdg-shell/xdg-shell.xml
DECO_XML    := $(WL_PROTODIR)/unstable/xdg-decoration/xdg-decoration-unstable-v1.xml

CFLAGS    ?= $(STD) $(WARN) $(HARDEN) $(OPT) -Iinclude $(LEXBOR_CFLAGS)
LDFLAGS   ?= $(LDHARDEN)

# Per-module link dependencies.
SF_LIBS    = -l:libcurl.so.4 -lssl -lcrypto -lpthread
# css.o needs libm since M1.2c (matrix() QR decomposition: hypot/atan2/atan);
# css.o links alongside lexbor in every HP_LIBS consumer.
HP_LIBS    = $(LEXBOR_LIBS) -lm
GPU_LIBS   = $(shell pkg-config --libs egl glesv2)
# The tab worker carries the WebGL recorder and the parent its GPU process client (spec/webgl.md);
# both link with everything else that links a tab.
JS_LIBS    = -lm -lpthread -lcrypto $(GPU_LIBS) $(ZLIB_LIBS)
LS_LIBS    = -lcrypto

SRC_DIR    = src
TEST_DIR   = tests
FUZZ_DIR   = fuzz
GUI_DIR    = gui
BUILD_DIR  = build
# Each object records the headers it read, so a changed struct rebuilds every unit that shares it.
DEPFLAGS   = -MMD -MP -MF $@.d

# Vendored QuickJS-ng core (third_party/quickjs). Built with relaxed flags and
# isolated from the project's hardened build; quickjs-ng needs _GNU_SOURCE. The
# I/O surface (quickjs-libc) is deliberately not vendored. See its VERSION.md.
QJS_DIR    = third_party/quickjs
QJS_SRC   := $(QJS_DIR)/quickjs.c $(QJS_DIR)/libregexp.c $(QJS_DIR)/libunicode.c $(QJS_DIR)/dtoa.c
QJS_OBJ   := $(patsubst $(QJS_DIR)/%.c,$(BUILD_DIR)/qjs_%.o,$(QJS_SRC))
QJS_OPT   ?= -O2
QJS_SAN   ?=
QJS_CFLAGS = $(STD) $(QJS_OPT) -D_GNU_SOURCE -w -I$(QJS_DIR) $(QJS_SAN)

# WebAssembly: WAMR (Bytecode Alliance, Apache-2.0 WITH LLVM-exception), vendored at the tag in
# third_party/wamr/VERSION. Owner decision 2026-11-30: a mature runtime, never a home-made one.
# Classic interpreter ONLY: no JIT/AOT (W^X: the worker's seccomp forbids PROT_EXEC anyway), no
# WASI/libc (no host I/O), no threads/shared memory, software bounds checks (no signal handler, no
# 8 GiB reservation), no GS-base write (arch_prctl is not in the worker's allowlist), no wakeup
# signals. Runs only inside the confined worker (spec/js_wasm.md).
WAMR_DIR   = third_party/wamr
WAMR_SRC  := $(addprefix $(WAMR_DIR)/,\
  shared/platform/linux/platform_init.c shared/platform/common/posix/posix_malloc.c \
  shared/platform/common/posix/posix_memmap.c shared/platform/common/posix/posix_thread.c \
  shared/platform/common/posix/posix_time.c shared/platform/common/posix/posix_sleep.c \
  shared/platform/common/posix/posix_blocking_op.c \
  shared/mem-alloc/ems/ems_alloc.c shared/mem-alloc/ems/ems_gc.c shared/mem-alloc/ems/ems_hmu.c \
  shared/mem-alloc/ems/ems_kfc.c shared/mem-alloc/mem_alloc.c \
  shared/utils/bh_assert.c shared/utils/bh_bitmap.c shared/utils/bh_common.c shared/utils/bh_hashmap.c \
  shared/utils/bh_leb128.c shared/utils/bh_list.c shared/utils/bh_log.c shared/utils/bh_queue.c \
  shared/utils/bh_vector.c shared/utils/runtime_timer.c \
  iwasm/common/wasm_application.c iwasm/common/wasm_blocking_op.c iwasm/common/wasm_c_api.c \
  iwasm/common/wasm_exec_env.c iwasm/common/wasm_loader_common.c iwasm/common/wasm_memory.c \
  iwasm/common/wasm_native.c iwasm/common/wasm_runtime_common.c iwasm/common/wasm_shared_memory.c \
  iwasm/interpreter/wasm_interp_classic.c iwasm/interpreter/wasm_loader.c iwasm/interpreter/wasm_runtime.c)
WAMR_OBJ  := $(addprefix $(BUILD_DIR)/wamr_,$(notdir $(WAMR_SRC:.c=.o))) $(BUILD_DIR)/wamr_invokeNative_em64.o
WAMR_DEFS  = -DBH_PLATFORM_LINUX -DBUILD_TARGET_X86_64 -DNDEBUG -D_GNU_SOURCE \
  -DBH_MALLOC=wasm_runtime_malloc -DBH_FREE=wasm_runtime_free \
  -DWASM_ENABLE_INTERP=1 -DWASM_ENABLE_FAST_INTERP=0 -DWASM_ENABLE_AOT=0 -DWASM_ENABLE_JIT=0 \
  -DWASM_ENABLE_FAST_JIT=0 -DWASM_ENABLE_LIBC_BUILTIN=0 -DWASM_ENABLE_LIBC_WASI=0 \
  -DWASM_ENABLE_MULTI_MODULE=0 -DWASM_ENABLE_SHARED_MEMORY=0 -DWASM_ENABLE_THREAD_MGR=0 \
  -DWASM_ENABLE_LIB_PTHREAD=0 -DWASM_ENABLE_BULK_MEMORY=1 -DWASM_ENABLE_REF_TYPES=1 \
  -DWASM_ENABLE_SIMD=0 -DWASM_ENABLE_TAIL_CALL=1 -DWASM_ENABLE_MINI_LOADER=0 \
  -DWASM_ENABLE_EXTENDED_CONST_EXPR=0 -DWASM_ENABLE_AOT_INTRINSICS=0 -DWASM_ENABLE_QUICK_AOT_ENTRY=0 \
  -DWASM_ENABLE_SHRUNK_MEMORY=1 -DWASM_HAVE_MREMAP=1 -DWASM_GLOBAL_HEAP_SIZE=10485760 \
  -DWASM_DISABLE_HW_BOUND_CHECK=1 -DWASM_DISABLE_STACK_HW_BOUND_CHECK=1 \
  -DWASM_DISABLE_WRITE_GS_BASE=1 -DWASM_DISABLE_WAKEUP_BLOCKING_OP=1 -DWASM_ENABLE_INSTRUCTION_METERING=1 \
  -DWASM_ENABLE_DUMP_CALL_STACK=0 -DWASM_ENABLE_MEMORY_PROFILING=0 -DWASM_ENABLE_PERF_PROFILING=0
WAMR_INC   = -I$(WAMR_DIR) -I$(WAMR_DIR)/iwasm/include -I$(WAMR_DIR)/iwasm/common \
  -I$(WAMR_DIR)/iwasm/interpreter -I$(WAMR_DIR)/shared/include -I$(WAMR_DIR)/shared/utils \
  -I$(WAMR_DIR)/shared/mem-alloc -I$(WAMR_DIR)/shared/platform/include -I$(WAMR_DIR)/shared/platform/linux
WAMR_CFLAGS = -std=gnu99 $(QJS_OPT) -w -fPIE -fvisibility=hidden -fstack-protector-strong \
  -fstack-clash-protection -fcf-protection=full $(WAMR_DEFS) $(WAMR_INC) $(QJS_SAN) \
  $(if $(QJS_SAN),-fno-sanitize=alignment)
# (WAMR's interpreter frames are packed: misaligned but in-bounds accesses, benign on x86-64; UBSan's
#  alignment check is off for WAMR only, every other check stays on. Found by fuzz-wasm.)
vpath %.c $(sort $(dir $(WAMR_SRC)))
# Everything that links the tab worker links WebAssembly with it (js_wasm calls into WAMR only
# through wamr_glue, which is compiled with WAMR's own configuration).
WA_OBJ     = $(BUILD_DIR)/web_audio.o $(BUILD_DIR)/wa_param.o $(BUILD_DIR)/wa_nodes.o $(BUILD_DIR)/wa_conv.o $(BUILD_DIR)/wa_dsp.o
WASM_LINK  = $(BUILD_DIR)/js_wasm.o $(BUILD_DIR)/wamr_glue.o $(BUILD_DIR)/libwamr.a $(BUILD_DIR)/js_canvas.o $(BUILD_DIR)/canvas_text_wire.o $(BUILD_DIR)/canvas2d.o $(BUILD_DIR)/js_media.o $(BUILD_DIR)/js_link.o $(BUILD_DIR)/link_sheets.o $(WA_OBJ) $(BUILD_DIR)/js_webaudio.o $(BUILD_DIR)/js_mse.o $(BUILD_DIR)/mp4_remux.o $(BUILD_DIR)/fmp4.o $(BUILD_DIR)/mse_wire.o $(BUILD_DIR)/media_probe.o $(BUILD_DIR)/media_probe_audio.o $(BUILD_DIR)/media_frames.o $(BUILD_DIR)/media_pcm.o $(BUILD_DIR)/js_webgl.o $(BUILD_DIR)/gl_wire.o $(BUILD_DIR)/gpu_proc.o $(BUILD_DIR)/gpu_exec.o

SOURCES   := $(wildcard $(SRC_DIR)/*.c)
OBJECTS   := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Public Suffix List: vendored .dat -> generated sorted C table (no libpsl).
# request_policy links against psl_data.o. The table is rebuilt from the .dat.
PSL_DAT    = third_party/psl/public_suffix_list.dat
PSL_OBJ    = $(BUILD_DIR)/psl_data.o

# Host scripts (src/shims, plain JavaScript) -> generated C table. The kit comes first.
JWB_JS     = $(addprefix $(SRC_DIR)/shims/,kit.js storage.js clone.js motion.js waapi.js top_layer.js fullscreen.js perf.js svg_dom.js svg_attrs.js tracks.js xpath.js platform.js \
               streams.js url_pattern.js event_source.js scheduler.js dom_more.js members.js font_face.js inline_handler.js worker.js web_audio.js refresh.js)
JWB_OBJ    = $(BUILD_DIR)/js_web.o $(BUILD_DIR)/js_web_data.o
TEST_BINS := $(BUILD_DIR)/test_idle_lock $(BUILD_DIR)/test_site_lists $(BUILD_DIR)/test_cert_log $(BUILD_DIR)/test_cert_status $(BUILD_DIR)/test_resource_gate $(BUILD_DIR)/test_url_clean $(BUILD_DIR)/test_frame_policy $(BUILD_DIR)/test_tab_sri $(BUILD_DIR)/test_sri $(BUILD_DIR)/test_csp $(BUILD_DIR)/test_csp_match $(BUILD_DIR)/test_csp_request $(BUILD_DIR)/test_tab_csp $(BUILD_DIR)/test_subreq_batch $(BUILD_DIR)/test_secure_fetch $(BUILD_DIR)/test_html_parse \
             $(BUILD_DIR)/test_js_sandbox $(BUILD_DIR)/test_dom \
             $(BUILD_DIR)/test_js_dom $(BUILD_DIR)/test_os_sandbox \
             $(BUILD_DIR)/test_ui $(BUILD_DIR)/test_request_policy $(BUILD_DIR)/test_request_flow \
             $(BUILD_DIR)/test_anti_fp $(BUILD_DIR)/test_renderer \
             $(BUILD_DIR)/test_js_env $(BUILD_DIR)/test_js_native $(BUILD_DIR)/test_js_intl $(BUILD_DIR)/test_local_store \
             $(BUILD_DIR)/test_disk_store $(BUILD_DIR)/test_pq_seal $(BUILD_DIR)/test_http_cache $(BUILD_DIR)/test_cached_fetch $(BUILD_DIR)/test_wl_guard $(BUILD_DIR)/test_shm_slots $(BUILD_DIR)/test_tab \
             $(BUILD_DIR)/test_browser $(BUILD_DIR)/test_freedom $(BUILD_DIR)/test_flow_details \
             $(BUILD_DIR)/test_page_view $(BUILD_DIR)/test_render_policy \
             $(BUILD_DIR)/test_render_doc $(BUILD_DIR)/test_url \
             $(BUILD_DIR)/test_link_nav $(BUILD_DIR)/test_css_color \
             $(BUILD_DIR)/test_textfield $(BUILD_DIR)/test_form \
             $(BUILD_DIR)/test_image_decode $(BUILD_DIR)/test_box_style \
             $(BUILD_DIR)/test_flex_layout $(BUILD_DIR)/test_box_tree \
             $(BUILD_DIR)/test_hostblock $(BUILD_DIR)/test_frame_broker $(BUILD_DIR)/test_js_wasm $(BUILD_DIR)/test_popup_link $(BUILD_DIR)/test_box_hit $(BUILD_DIR)/test_hit_stack $(BUILD_DIR)/test_clip_shape $(BUILD_DIR)/test_canvas2d $(BUILD_DIR)/test_img_memo $(BUILD_DIR)/test_input_queue $(BUILD_DIR)/test_page_load $(BUILD_DIR)/test_media_probe $(BUILD_DIR)/test_media_frames $(BUILD_DIR)/test_web_audio $(BUILD_DIR)/test_msg_port $(BUILD_DIR)/test_gl_wire $(BUILD_DIR)/test_gpu_proc $(BUILD_DIR)/test_sha2 $(BUILD_DIR)/test_frame_host $(BUILD_DIR)/test_host_conf $(BUILD_DIR)/test_net_realm \
             $(BUILD_DIR)/test_pdf_export $(BUILD_DIR)/test_js_policy \
             $(BUILD_DIR)/test_zoom $(BUILD_DIR)/test_identity $(BUILD_DIR)/test_download $(BUILD_DIR)/test_wl_display \
             $(BUILD_DIR)/test_webcaps $(BUILD_DIR)/test_compositor \
             $(BUILD_DIR)/test_css $(BUILD_DIR)/test_css_drops \
             $(BUILD_DIR)/test_freebug $(BUILD_DIR)/test_fb_panes $(BUILD_DIR)/test_dbg_core $(BUILD_DIR)/test_js_debug $(BUILD_DIR)/test_js_navigation $(BUILD_DIR)/test_js_members $(BUILD_DIR)/test_fullscreen $(BUILD_DIR)/test_fb_cmdline \
             $(BUILD_DIR)/test_text_shape $(BUILD_DIR)/test_hostedit \
             $(BUILD_DIR)/test_dom_debug $(BUILD_DIR)/test_prefetch \
             $(BUILD_DIR)/test_prefs $(BUILD_DIR)/test_profile $(BUILD_DIR)/test_bookmarks $(BUILD_DIR)/test_bookmark_io $(BUILD_DIR)/test_bookmark_page \
             $(BUILD_DIR)/test_tls_impersonate \
              $(BUILD_DIR)/test_hls $(BUILD_DIR)/test_data_url \
              $(BUILD_DIR)/test_css_motion $(BUILD_DIR)/test_motion $(BUILD_DIR)/test_frame_clock \
              $(BUILD_DIR)/test_media_decoder $(BUILD_DIR)/test_media_convert $(BUILD_DIR)/test_js_event_target $(BUILD_DIR)/test_link_sheets $(BUILD_DIR)/test_mse $(BUILD_DIR)/test_mp4_remux $(BUILD_DIR)/test_xfer_loop $(BUILD_DIR)/test_js_reflect $(BUILD_DIR)/test_url_whatwg $(BUILD_DIR)/test_text_codec $(BUILD_DIR)/test_svg_render $(BUILD_DIR)/test_svg_raster \
             $(BUILD_DIR)/test_perf_trace $(BUILD_DIR)/test_css_length \
               $(BUILD_DIR)/test_block_flow $(BUILD_DIR)/test_table_layout $(BUILD_DIR)/test_grid_tracks $(BUILD_DIR)/test_pres_hints $(BUILD_DIR)/test_css_import $(BUILD_DIR)/test_data_refs $(BUILD_DIR)/test_css_values $(BUILD_DIR)/test_css_gradient $(BUILD_DIR)/test_css_mask $(BUILD_DIR)/test_css_box $(BUILD_DIR)/test_css_text \
               $(BUILD_DIR)/test_css_vars $(BUILD_DIR)/test_css_atrule $(BUILD_DIR)/test_css_mq \
               $(BUILD_DIR)/test_js_geom $(BUILD_DIR)/test_ws_hub \
               $(BUILD_DIR)/test_web_storage $(BUILD_DIR)/test_import_map \
               $(BUILD_DIR)/test_js_web $(BUILD_DIR)/test_canvas_text $(BUILD_DIR)/test_json_lite $(BUILD_DIR)/test_webext $(BUILD_DIR)/test_zip_read $(BUILD_DIR)/test_ext_install $(BUILD_DIR)/test_web_store $(BUILD_DIR)/test_dnr $(BUILD_DIR)/test_dnr_regex $(BUILD_DIR)/test_ext_msg $(BUILD_DIR)/test_ext_inject $(BUILD_DIR)/test_web_request $(BUILD_DIR)/test_ext_host $(BUILD_DIR)/test_js_adopt $(BUILD_DIR)/test_js_blob $(BUILD_DIR)/test_ext_api $(BUILD_DIR)/test_ext_menu $(BUILD_DIR)/test_ext_action $(BUILD_DIR)/test_ext_persist \
               $(BUILD_DIR)/test_webfont $(BUILD_DIR)/test_webfont_load \
               $(BUILD_DIR)/test_css_index $(BUILD_DIR)/test_box_blur \
               $(BUILD_DIR)/test_text_case $(BUILD_DIR)/test_line_break $(BUILD_DIR)/test_border_collapse $(BUILD_DIR)/test_css_computed \
               $(BUILD_DIR)/test_css_counter $(BUILD_DIR)/test_css_nest $(BUILD_DIR)/test_sheet_cache \
               $(BUILD_DIR)/test_net_guard $(BUILD_DIR)/test_req_meta $(BUILD_DIR)/test_wire_identity $(BUILD_DIR)/test_webcrypto $(BUILD_DIR)/test_sel_syntax $(BUILD_DIR)/test_chrome_layout $(BUILD_DIR)/test_site_panel $(BUILD_DIR)/test_link_preview $(BUILD_DIR)/test_doc_title $(BUILD_DIR)/test_smooth_scroll $(BUILD_DIR)/test_inner_scroll $(BUILD_DIR)/test_group_index $(BUILD_DIR)/test_nav_token $(BUILD_DIR)/test_load_status $(BUILD_DIR)/test_ext_prompt $(BUILD_DIR)/test_ext_pin $(BUILD_DIR)/test_view_wire \
               $(BUILD_DIR)/test_mask_cache $(BUILD_DIR)/test_blur_cache $(BUILD_DIR)/test_scaled_picture $(BUILD_DIR)/test_cookie $(BUILD_DIR)/test_exact_key \
               $(BUILD_DIR)/test_find_text $(BUILD_DIR)/test_text_select $(BUILD_DIR)/test_style_set $(BUILD_DIR)/test_anchor $(BUILD_DIR)/test_scroll_req $(BUILD_DIR)/test_video_pick $(BUILD_DIR)/test_video_controls \
               $(BUILD_DIR)/test_about_page $(BUILD_DIR)/test_app_menu $(BUILD_DIR)/test_select_menu $(BUILD_DIR)/test_file_picker $(BUILD_DIR)/test_file_grant $(BUILD_DIR)/test_page_menu $(BUILD_DIR)/test_settings_page

.PHONY: fuzz-slt cert-logs fuzz-clg fuzz-cst fuzz-ck fuzz-bio api-gaps fuzz-frp fuzz-sri fuzz-ucl fuzz-rsg fuzz-dbg fuzz-wau fuzz-csp gconsole hitparity fuzz-csh fuzz-cvt fuzz-mo fuzz-fpk fuzz-bbc fuzz-tcd fuzz-cws fuzz-xpr emoji-table fuzz-dr fuzz-tf line-breaks fuzz-bcl fuzz-lbk fuzz-hs fuzz-xi css-props fuzz-sx fuzz-wcr idl-parents idl-lengths fuzz-wid fuzz-f4 fuzz-mrx fuzz-mw fuzz-rqm fuzz-uw fuzz-mcv gstall fuzz-sts fuzz-iq fuzz-isc fuzz-bh fuzz-wasm fuzz-mp fuzz-pl fuzz-stp fuzz-am fuzz-sm css-sweep fuzz-gmm fuzz-gln fuzz-gtk fuzz-cnest asan-run readme-shot gscroll ghover fuzz-anc fuzz-srq fuzz-gi fuzz-ss fuzz-dt fuzz-bt fuzz-vcl fuzz-hls fuzz-nt fuzz-sp fuzz-lp fuzz-br fuzz-ft fuzz-txs fuzz-xu fuzz-xc fuzz-bb fuzz-mkc fuzz-ek fuzz-chl fuzz-ci fuzz-jsl fuzz-wx fuzz-zr fuzz-xm fuzz-xj fuzz-wr fuzz-drx fuzz-xa fuzz-dnr fuzz-idn fuzz-cnt fuzz-tl fuzz-ng parity-refresh parity-age parity-snapshot all install test itest asan fuzz fuzz-svg fuzz-js fuzz-jsdom fuzz-geom fuzz-rqh fuzz-wst fuzz-fbk fuzz-fbc fuzz-imap fuzz-img fuzz-pv fuzz-pe fuzz-dl fuzz-css fuzz-url fuzz-fb fuzz-tsh fuzz-tc fuzz-dd fuzz-dom fuzz-pf fuzz-prefs fuzz-ti fuzz-du fuzz-wf fuzz-afl \
        deps run deb docker view clean \
        parity parity-update layout-diff layout-update geom bench wpt wpt-update drops drops-update

all: $(BUILD_DIR)/freedom

# What the running program says it is (--version, Settings > About): the tag, the commits after it,
# "+changes" for a modified tree, and the commit's date. Rewritten only when it differs.
BUILD_ID  := $(shell git describe --tags --always --dirty=+changes 2>/dev/null || echo unknown)
BUILD_DAY := $(shell git log -1 --format=%cs 2>/dev/null)
$(BUILD_DIR)/freedom_build.c: FORCE | $(BUILD_DIR)
	@printf '#include "freedom_build.h"\nconst char freedom_build[] = "%s";\n' \
	  '$(BUILD_ID)$(if $(BUILD_DAY), ($(BUILD_DAY)))' > $@.new
	@cmp -s $@.new $@ && rm -f $@.new || mv -f $@.new $@
$(BUILD_DIR)/freedom_build.o: $(BUILD_DIR)/freedom_build.c
	$(CC) $(CFLAGS) -c $< -o $@
.PHONY: FORCE
FORCE:

# tab is split by contract into units sharing src/tab_internal.h.
TAB_UNITS = csp_match csp_request resource_gate frame_policy sri js_csp tab_child_csp dbg_core js_debug js_navigation webfont addon_api js_addons js_clipboard js_cookie js_named tab tab_wire tab_view_in tab_view_out view_check tab_child tab_child_base hit_stack tab_child_point tab_child_css tab_child_js tab_child_motion tab_child_box tab_child_layout tab_child_ev tab_parent
# WebExtensions (spec/webext.md): the worker decodes the bundle, both trusted sides load the store.
WX_OBJ = $(BUILD_DIR)/ext_install.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o $(BUILD_DIR)/webext_store.o $(BUILD_DIR)/zip_read.o $(BUILD_DIR)/dnr.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/dnr_regex.o $(BUILD_DIR)/dnr_redirect.o $(BUILD_DIR)/js_ext.o $(BUILD_DIR)/ext_msg.o $(BUILD_DIR)/ext_inject.o $(BUILD_DIR)/ext_host.o $(BUILD_DIR)/ext_api.o $(BUILD_DIR)/ext_action.o $(BUILD_DIR)/ext_menu.o $(BUILD_DIR)/web_request.o
TAB_OBJ = $(patsubst %,$(BUILD_DIR)/%.o,$(TAB_UNITS)) $(WX_OBJ)
TAB_SRC = $(patsubst %,$(SRC_DIR)/%.c,$(TAB_UNITS))

# css is split by contract into units sharing src/css_internal.h.
CSS_UNITS = clip_shape css css_motion motion css_keyframes css_expand css_expand_fx css_number css_transform css_dispatch css_rebase css_cascade css_bg_layers
CSS_OBJ = $(patsubst %,$(BUILD_DIR)/%.o,$(CSS_UNITS))
CSS_SRC = $(patsubst %,$(SRC_DIR)/%.c,$(CSS_UNITS))

# page_view is split by contract into units sharing src/page_view_internal.h; style_set is the
# pure module only page_view calls (spec/style_set.md), so it rides with the units, and so does
# css_import, whose media gate and brace repair wrap a <style media>.
PV_UNITS = page_view data_refs select_menu pv_container pv_style pv_inline pv_media pv_generated pv_live pv_svg_markup pv_collapse pv_cols pv_counters pv_clear pv_strut border_collapse style_set css_import flat_tree
PV_OBJ = $(patsubst %,$(BUILD_DIR)/%.o,$(PV_UNITS))
PV_SRC = $(patsubst %,$(SRC_DIR)/%.c,$(PV_UNITS))

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@

# Public Suffix List table generation (build tool + generated source).
$(BUILD_DIR)/gen_psl: tools/gen_psl.c | $(BUILD_DIR)
	$(CC) $(STD) -O2 -o $@ $<

$(BUILD_DIR)/psl_data.c: $(BUILD_DIR)/gen_psl $(PSL_DAT) | $(BUILD_DIR)
	$(BUILD_DIR)/gen_psl $(PSL_DAT) > $@

$(PSL_OBJ): $(BUILD_DIR)/psl_data.c include/psl_data.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/request_policy.o: $(SRC_DIR)/request_policy.c include/psl_data.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@

# image_decode pulls in <png.h> and <jpeglib.h>; their include dirs are added explicitly.
$(BUILD_DIR)/image_decode.o: $(SRC_DIR)/image_decode.c include/image_decode.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(IMG_CFLAGS) -c $< $(DEPFLAGS) -o $@

# text_shape pulls in <cairo-ft.h>, <hb.h>, <hb-ft.h>, FreeType and fontconfig;
# their include dirs are added explicitly. Trusted-side painter helper only.
$(BUILD_DIR)/text_shape.o: $(SRC_DIR)/text_shape.c include/text_shape.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TSH_CFLAGS) -c $< $(DEPFLAGS) -o $@

# svg_paint / svg_raster draw validated SVG geometry with Cairo (spec/svg_raster.md):
# svg_paint on the trusted side for inline <svg>, svg_raster inside the confined
# worker for SVG served as an image (in-memory surface, no text, no files).
CAIRO_CFLAGS := $(shell pkg-config --cflags cairo 2>/dev/null)
CAIRO_LIBS   := $(shell pkg-config --libs cairo 2>/dev/null || echo -lcairo)
SVG_IMG_OBJ  := $(BUILD_DIR)/svg_raster.o $(BUILD_DIR)/svg_paint.o $(BUILD_DIR)/svg_render.o $(BUILD_DIR)/css_length.o
$(BUILD_DIR)/svg_paint.o: $(SRC_DIR)/svg_paint.c include/svg_paint.h include/svg_render.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CAIRO_CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/svg_raster.o: $(SRC_DIR)/svg_raster.c include/svg_raster.h include/svg_paint.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CAIRO_CFLAGS) $(IMG_CFLAGS) -c $< $(DEPFLAGS) -o $@

# media_decoder pulls in FFmpeg headers (libavformat, libavcodec, libavutil, libswscale).
$(BUILD_DIR)/media_convert.o: $(SRC_DIR)/media_convert.c include/media_convert.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(AV_CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/test_media_convert: $(TEST_DIR)/test_media_convert.c $(BUILD_DIR)/media_convert.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(AV_CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(AV_LIBS) -lm $(CMOCKA_LIBS)
$(BUILD_DIR)/media_decoder.o: $(SRC_DIR)/media_decoder.c include/media_decoder.h include/media_convert.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(AV_CFLAGS) -c $< $(DEPFLAGS) -o $@

# js_sandbox / js_dom include the vendored quickjs.h: keep our code under the
# hardened flags, but pull the header via -isystem so its warnings do not trip
# -Werror.
$(BUILD_DIR)/js_sandbox.o: $(SRC_DIR)/js_sandbox.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_dom.o: $(SRC_DIR)/js_dom.c $(SRC_DIR)/sel_syntax.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_trusted.o: $(SRC_DIR)/js_trusted.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_ext.o: $(SRC_DIR)/js_ext.c include/js_ext.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_location.o: $(SRC_DIR)/js_location.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/url_whatwg.o: $(SRC_DIR)/url_whatwg.c include/url_whatwg.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/test_url_whatwg: $(TEST_DIR)/test_url_whatwg.c $(BUILD_DIR)/url_whatwg.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)
$(BUILD_DIR)/js_idl.o: $(SRC_DIR)/js_idl.c include/js_idl.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_doc_write.o: $(SRC_DIR)/js_doc_write.c include/js_doc_write.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_event_target.o: $(SRC_DIR)/js_event_target.c include/js_event_target.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_event_model.o: $(SRC_DIR)/js_event_model.c include/js_event_model.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_collection.o: $(SRC_DIR)/js_collection.c include/js_collection.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_doc_all.o: $(SRC_DIR)/js_doc_all.c include/js_doc_all.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/text_codec.o: $(SRC_DIR)/text_codec.c include/text_codec.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/test_text_codec: $(TEST_DIR)/test_text_codec.c $(BUILD_DIR)/text_codec.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)
$(BUILD_DIR)/js_text.o: $(SRC_DIR)/js_text.c include/js_text.h include/text_codec.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_url.o: $(SRC_DIR)/js_url.c include/js_url.h include/url_whatwg.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_inner_text.o: $(SRC_DIR)/js_inner_text.c include/js_inner_text.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_cssrule.o: $(SRC_DIR)/js_cssrule.c include/js_cssrule.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_console.o: $(SRC_DIR)/js_console.c include/js_console.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_dynscript.o: $(SRC_DIR)/js_dynscript.c include/js_dynscript.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_adopt.o: $(SRC_DIR)/js_adopt.c $(SRC_DIR)/js_doc_write.c include/js_adopt.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_reflect.o: $(SRC_DIR)/js_reflect.c include/js_reflect.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_dom_ext.o: $(SRC_DIR)/js_dom_ext.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_repl.o: $(SRC_DIR)/js_repl.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_navigation.o: $(SRC_DIR)/js_navigation.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_debug.o: $(SRC_DIR)/js_debug.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/gen_shims: tools/gen_shims.c | $(BUILD_DIR)
	$(CC) $(STD) $(WARN) -O2 $< -o $@

$(BUILD_DIR)/js_web_data.c: $(BUILD_DIR)/gen_shims $(JWB_JS) | $(BUILD_DIR)
	$(BUILD_DIR)/gen_shims $(JWB_JS) > $@

$(BUILD_DIR)/js_web_data.o: $(BUILD_DIR)/js_web_data.c include/js_web_data.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_web.o: $(SRC_DIR)/js_web.c include/js_web.h include/js_web_data.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_blob.o: $(SRC_DIR)/js_blob.c include/js_blob.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_named.o: $(SRC_DIR)/js_named.c include/js_named.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_cookie.o: $(SRC_DIR)/js_cookie.c include/js_cookie.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_csp.o: $(SRC_DIR)/js_csp.c include/js_csp.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_clipboard.o: $(SRC_DIR)/js_clipboard.c include/js_clipboard.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_addons.o: $(SRC_DIR)/js_addons.c include/js_addons.h include/addon_api.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_range.o: $(SRC_DIR)/js_range.c include/js_range.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_intl.o: $(SRC_DIR)/js_intl.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/text_shape.o: $(SRC_DIR)/emoji_pres.inc
$(BUILD_DIR)/js_native.o: $(SRC_DIR)/js_native.c $(SRC_DIR)/js_idl_len.inc $(SRC_DIR)/js_idl_parent.inc | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# CSSOM declarations over Firefox's property tables (spec/js_cssom.md, make css-props).
$(BUILD_DIR)/js_cssom.o: $(SRC_DIR)/js_cssom.c $(SRC_DIR)/js_css_props.inc | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# WebAuthn without an authenticator (spec/js_webauthn.md).
$(BUILD_DIR)/js_webauthn.o: $(SRC_DIR)/js_webauthn.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_custom_elements.o: $(SRC_DIR)/js_custom_elements.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_fetch.o: $(SRC_DIR)/js_fetch.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_events.o: $(SRC_DIR)/js_events.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_embed.o: $(SRC_DIR)/js_embed.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_env.o: $(SRC_DIR)/js_env.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_crypto.o: $(SRC_DIR)/js_crypto.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# Vendored QuickJS core objects (relaxed flags; sanitizer added under `asan`).
$(BUILD_DIR)/qjs_%.o: $(QJS_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(QJS_CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/wamr_%.o: %.c | $(BUILD_DIR)
	$(CC) $(WAMR_CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/wamr_invokeNative_em64.o: $(WAMR_DIR)/iwasm/common/arch/invokeNative_em64.s | $(BUILD_DIR)
	$(CC) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/wamr_glue.o: $(SRC_DIR)/wamr_glue.c | $(BUILD_DIR)
	$(CC) $(WAMR_CFLAGS) -Iinclude -c $< $(DEPFLAGS) -o $@

# <video>/<audio> loading bridge (spec/media_probe.md).
$(BUILD_DIR)/js_media.o: $(SRC_DIR)/js_media.c include/js_media.h include/media_probe.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_link.o: $(SRC_DIR)/js_link.c include/js_link.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# MediaSource bridge (spec/mse.md).
$(BUILD_DIR)/js_webaudio.o: $(SRC_DIR)/js_webaudio.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/js_mse.o: $(SRC_DIR)/js_mse.c include/js_mse.h include/fmp4.h include/mp4_remux.h include/mse_wire.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# Canvas 2D + script images bridge (spec/js_canvas.md).
$(BUILD_DIR)/js_webgl.o: $(SRC_DIR)/js_webgl.c $(SRC_DIR)/js_webgl_consts.h include/js_webgl.h include/gl_wire.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/canvas_text.o: $(SRC_DIR)/canvas_text.c include/canvas_text.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TSH_CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/canvas_text_wire.o: $(SRC_DIR)/canvas_text_wire.c include/canvas_text.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_canvas.o: $(SRC_DIR)/js_canvas.c include/js_canvas.h include/canvas2d.h include/freedom_config.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/js_wasm.o: $(SRC_DIR)/js_wasm.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -isystem $(WAMR_DIR)/iwasm/include -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/libwamr.a: $(WAMR_OBJ)
	rm -f $@ && ar rcs $@ $^

prefix  ?= /usr/local
bindir  ?= $(prefix)/bin
# The shipped host lists live next to the binary (hcf_shipped_dir: PREFIX/bin -> PREFIX/share/freedom).
pkgdatadir ?= $(prefix)/share/freedom
SHIPPED_LISTS := config/allow.conf config/block.conf config/js.conf

install: all
	@echo "[*] Installing binary and assets..."
	install -d $(DESTDIR)$(bindir)
	install -m 0755 build/freedom $(DESTDIR)$(bindir)/
	install -d $(DESTDIR)$(pkgdatadir)
	install -m 0644 $(SHIPPED_LISTS) $(DESTDIR)$(pkgdatadir)/
	@echo "[+] Installation successful."

# Until the corresponding src/*.c exists, a test fails to link on purpose:
# that is the RED state of TDD.
# A suite that goes wrong ends inside its own cgroup, not with the desktop: capped tasks and memory where
# systemd offers a user scope, a plain run elsewhere (CI containers).
CAGE := $(shell systemd-run --user --scope -q true 2>/dev/null && echo systemd-run --user --scope -q -p TasksMax=512 -p MemoryMax=8G -p MemorySwapMax=0)

test: $(TEST_BINS)
	@set -e; for t in $(TEST_BINS); do echo "== run $$t =="; $(CAGE) $$t; done

$(BUILD_DIR)/test_secure_fetch: $(TEST_DIR)/test_secure_fetch.c $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(SF_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_request_flow: $(TEST_DIR)/test_request_flow.c $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(SF_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_html_parse: $(TEST_DIR)/test_html_parse.c $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_sandbox: $(TEST_DIR)/test_js_sandbox.c $(BUILD_DIR)/js_sandbox.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_dom: $(TEST_DIR)/test_dom.c $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_page_view: $(TEST_DIR)/test_page_view.c $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/svg_render.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/dom.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_dom: $(TEST_DIR)/test_js_dom.c $(BUILD_DIR)/fb_panes.o $(BUILD_DIR)/fb_cmdline.o $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/js_cookie.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_sandbox.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(BUILD_DIR)/freebug.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_os_sandbox: $(TEST_DIR)/test_os_sandbox.c $(BUILD_DIR)/os_sandbox.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure UI core only; the Wayland/Cairo orchestrator is built by `make view`.
$(BUILD_DIR)/test_ui: $(TEST_DIR)/test_ui.c $(BUILD_DIR)/ui_layout.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_request_policy: $(TEST_DIR)/test_request_policy.c $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_anti_fp: $(TEST_DIR)/test_anti_fp.c $(BUILD_DIR)/anti_fp.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# render_policy reuses rp_evaluate, so it links request_policy.o + the PSL table.
$(BUILD_DIR)/test_render_policy: $(TEST_DIR)/test_render_policy.c $(BUILD_DIR)/render_policy.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/data_url.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# render_doc builds the paint-ready model from a page_view + render_policy gate,
# so it links page_view/html_parse (lexbor) plus the render/request policy chain.
$(BUILD_DIR)/test_render_doc: $(TEST_DIR)/test_render_doc.c $(BUILD_DIR)/render_doc.o \
                              $(BUILD_DIR)/render_policy.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/data_url.o \
                              $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o \
                              $(BUILD_DIR)/css_color.o \
                              $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o \
                              $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

# dom_debug formats an rd_doc into an agent-readable dump, so it links the same
# render_doc chain plus dom_debug.o; the test builds rd_doc through rd_build.
$(BUILD_DIR)/test_dom_debug: $(TEST_DIR)/test_dom_debug.c $(BUILD_DIR)/dom_debug.o \
                             $(BUILD_DIR)/render_doc.o \
                             $(BUILD_DIR)/render_policy.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/data_url.o \
                             $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o \
                             $(BUILD_DIR)/css_color.o \
                             $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o \
                             $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

# Pure URL operations: validation + RFC 3986 reference resolution. No I/O deps.
$(BUILD_DIR)/test_url: $(TEST_DIR)/test_url.c $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure per-host JavaScript policy decision. No I/O deps.
$(BUILD_DIR)/test_js_policy: $(TEST_DIR)/test_js_policy.c $(BUILD_DIR)/js_policy.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure unified per-page capability model (M0.1). Reuses js_policy's predicates;
# constructs rdp_caps by literal (no render_policy symbol). No I/O deps.
$(BUILD_DIR)/test_webcaps: $(TEST_DIR)/test_webcaps.c $(BUILD_DIR)/webcaps.o $(BUILD_DIR)/js_policy.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure CSS stacking-context + paint-order logic (M1.1, compositor foundation). Uses
# only css.h enum constants (no css.o), no I/O deps. See spec/compositor.md.
$(BUILD_DIR)/test_compositor: $(TEST_DIR)/test_compositor.c $(BUILD_DIR)/compositor.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Pure inline-SVG parser (spec/svg_render.md): hostile markup in, bounded geometry
# out. No I/O, no Cairo -- the Cairo half lives in svg_paint.c on the trusted side.
$(BUILD_DIR)/test_svg_raster: $(TEST_DIR)/test_svg_raster.c $(SVG_IMG_OBJ) $(BUILD_DIR)/image_decode.o $(BUILD_DIR)/data_url.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $(CAIRO_CFLAGS) $^ -o $@ $(LDFLAGS) $(IMG_LIBS) $(CAIRO_LIBS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_svg_render: $(TEST_DIR)/test_svg_render.c $(BUILD_DIR)/svg_render.o $(BUILD_DIR)/css_color.o $(BUILD_DIR)/css_length.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Pure TLS-impersonation surface (Hito TLS): the triple opt-in gate + the
# parent<->helper IPC codec. No I/O deps; the BoringSSL handshake lives in the
# separate freedom-tls-helper worker (Fase 1), not here. See spec/tls_impersonate.md.
$(BUILD_DIR)/test_tls_impersonate: $(TEST_DIR)/test_tls_impersonate.c $(BUILD_DIR)/tls_impersonate.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure data: URL parsing + base64 decoding (RFC 2397/4648). No I/O deps. See
# spec/data_url.md.
$(BUILD_DIR)/test_data_url: $(TEST_DIR)/test_data_url.c $(BUILD_DIR)/data_url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure HLS playlist parser (no I/O). Fuzzed separately.
$(BUILD_DIR)/test_hls: $(TEST_DIR)/test_hls.c $(BUILD_DIR)/hls.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure video pacing brain (md_pacer, static inline in the header): links no
# FFmpeg. The decoder process itself is exercised end-to-end via the GUI.
$(BUILD_DIR)/test_media_decoder: $(TEST_DIR)/test_media_decoder.c include/media_decoder.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $(TEST_DIR)/test_media_decoder.c -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# CSS animations and transitions: the data, and what they show at a time (spec/motion.md).
$(BUILD_DIR)/test_css_motion: $(TEST_DIR)/test_css_motion.c $(BUILD_DIR)/css_motion.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_motion: $(TEST_DIR)/test_motion.c $(BUILD_DIR)/motion.o $(BUILD_DIR)/css_motion.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

# Pure animation frame scheduler (Phase R1a).
$(BUILD_DIR)/test_frame_clock: $(TEST_DIR)/test_frame_clock.c $(BUILD_DIR)/frame_clock.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure per-stage render timing accumulator (Phase R0).
$(BUILD_DIR)/test_perf_trace: $(TEST_DIR)/test_perf_trace.c $(BUILD_DIR)/perf_trace.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Trusted-side lookahead scanner + parallel subresource pool (Hito 29). The
# scanner is pure; the pool uses pthreads with a fake fetcher in the test.
$(BUILD_DIR)/test_prefetch: $(TEST_DIR)/test_prefetch.c $(BUILD_DIR)/prefetch.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o $(BUILD_DIR)/import_map.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lpthread $(CMOCKA_LIBS)

# Pure user-profile model (Hito 10): preferences + bookmarks + history and the
# versioned fail-closed text codec. Links zoom.o (zm_clamp owns the ladder bounds).
$(BUILD_DIR)/test_prefs: $(TEST_DIR)/test_prefs.c $(BUILD_DIR)/prefs.o $(BUILD_DIR)/idle_lock.o $(BUILD_DIR)/zoom.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

# Bookmarks: the tree, and the files of other browsers (spec/bookmarks.md). Pure.
$(BUILD_DIR)/test_bookmarks: $(TEST_DIR)/test_bookmarks.c $(BUILD_DIR)/bookmarks.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_bookmark_io: $(TEST_DIR)/test_bookmark_io.c $(BUILD_DIR)/bookmark_io.o $(BUILD_DIR)/bookmarks.o \
                               $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# The bookmarks manager and the star panel: layout (spec/bookmarks.md 4, 5). Pure.
$(BUILD_DIR)/test_bookmark_page: $(TEST_DIR)/test_bookmark_page.c $(BUILD_DIR)/bookmark_page.o $(BUILD_DIR)/bookmarks.o \
                                 $(BUILD_DIR)/settings_page.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Encrypted persistence orchestrator (Hito 10): per-device key (Argon2id) over
# disk_store/local_store; exercised on a real temporary directory.
$(BUILD_DIR)/test_profile: $(TEST_DIR)/test_profile.c $(BUILD_DIR)/profile.o \
                           $(BUILD_DIR)/prefs.o $(BUILD_DIR)/idle_lock.o $(BUILD_DIR)/zoom.o \
                           $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

# Clicked-link navigation policy: reuses the pure url module, no I/O deps.
$(BUILD_DIR)/test_link_nav: $(TEST_DIR)/test_link_nav.c $(BUILD_DIR)/link_nav.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure CSS color token parser. No I/O deps.
$(BUILD_DIR)/test_css_color: $(TEST_DIR)/test_css_color.c $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Canonical CSS <length> resolver (CSS Values 4 sections 5-6). Pure, no deps:
# it is the one place a unit becomes px, so every other module links it.
$(BUILD_DIR)/test_css_length: $(TEST_DIR)/test_css_length.c $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Vertical margin collapsing (CSS 2.1 8.3.1). Pure arithmetic, no deps but libm.
$(BUILD_DIR)/test_box_blur: $(TEST_DIR)/test_box_blur.c $(BUILD_DIR)/box_blur.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Soft wrap opportunities (spec/line_break.md). Pure; tests/data/line_breaks.txt is Firefox's answer.
$(BUILD_DIR)/test_line_break: $(TEST_DIR)/test_line_break.c $(BUILD_DIR)/line_break.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Collapsing border model (spec/border_collapse.md). Pure.
$(BUILD_DIR)/test_border_collapse: $(TEST_DIR)/test_border_collapse.c $(BUILD_DIR)/border_collapse.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

line-breaks:
	python3 tools/ffbreaks.py > $(TEST_DIR)/data/line_breaks.txt

# Case mapping + synthesized small caps (spec/text_case.md). Pure, no deps.
$(BUILD_DIR)/test_text_case: $(TEST_DIR)/test_text_case.c $(BUILD_DIR)/text_case.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# CSS Nesting by desugaring (spec/css_nest.md). Pure, no deps.
$(BUILD_DIR)/test_css_nest: $(TEST_DIR)/test_css_nest.c $(BUILD_DIR)/css_nest.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# CSS counters (spec/css_counter.md). Pure, no deps.
$(BUILD_DIR)/test_css_counter: $(TEST_DIR)/test_css_counter.c $(BUILD_DIR)/css_counter.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_block_flow: $(TEST_DIR)/test_block_flow.c $(BUILD_DIR)/block_flow.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_table_layout: $(TEST_DIR)/test_table_layout.c $(BUILD_DIR)/table_layout.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_grid_tracks: $(TEST_DIR)/test_grid_tracks.c $(BUILD_DIR)/grid_tracks.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_pres_hints: $(TEST_DIR)/test_pres_hints.c $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Long url(data:image/...) values held beside the sheet text (spec/data_refs.md). Pure, no deps.
$(BUILD_DIR)/test_data_refs: $(TEST_DIR)/test_data_refs.c $(BUILD_DIR)/data_refs.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS) -lcmocka

# @import prelude reader (spec/css_import.md). Pure, no deps.
$(BUILD_DIR)/test_css_import: $(TEST_DIR)/test_css_import.c $(BUILD_DIR)/css_import.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_geom: $(TEST_DIR)/test_js_geom.c $(BUILD_DIR)/js_geom.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_web_storage: $(TEST_DIR)/test_web_storage.c $(BUILD_DIR)/web_storage.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_json_lite: $(TEST_DIR)/test_json_lite.c $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_dnr_regex: $(TEST_DIR)/test_dnr_regex.c $(BUILD_DIR)/dnr_regex.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_dnr: $(TEST_DIR)/test_dnr.c $(BUILD_DIR)/dnr.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/dnr_regex.o $(BUILD_DIR)/dnr_redirect.o $(BUILD_DIR)/json_lite.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

# The toolbar button of an extension (spec/ext_action.md). Pure.
XC_OBJ = $(BUILD_DIR)/ext_action.o $(BUILD_DIR)/data_url.o $(BUILD_DIR)/css_color.o
$(BUILD_DIR)/test_ext_action: $(TEST_DIR)/test_ext_action.c $(XC_OBJ) $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o $(BUILD_DIR)/css_atrule.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# The context menu items of an extension (spec/ext_menu.md). Pure.
$(BUILD_DIR)/test_ext_menu: $(TEST_DIR)/test_ext_menu.c $(BUILD_DIR)/ext_menu.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o $(BUILD_DIR)/css_atrule.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_ext_api: $(TEST_DIR)/test_ext_api.c $(BUILD_DIR)/ext_api.o $(XC_OBJ) $(BUILD_DIR)/ext_menu.o $(BUILD_DIR)/dnr_regex.o $(BUILD_DIR)/dnr_redirect.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_ext_persist: $(TEST_DIR)/test_ext_persist.c $(BUILD_DIR)/ext_persist.o $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_web_request: $(TEST_DIR)/test_web_request.c $(BUILD_DIR)/web_request.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_ext_msg: $(TEST_DIR)/test_ext_msg.c $(BUILD_DIR)/ext_msg.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_ext_inject: $(TEST_DIR)/test_ext_inject.c $(BUILD_DIR)/ext_inject.o $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_zip_read: $(TEST_DIR)/test_zip_read.c $(BUILD_DIR)/zip_read.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(ZLIB_LIBS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_ext_install: $(TEST_DIR)/test_ext_install.c $(BUILD_DIR)/ext_install.o $(BUILD_DIR)/zip_read.o $(BUILD_DIR)/webext.o $(BUILD_DIR)/json_lite.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(ZLIB_LIBS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_web_store: $(TEST_DIR)/test_web_store.c $(BUILD_DIR)/web_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lcrypto $(CMOCKA_LIBS)

$(BUILD_DIR)/test_import_map: $(TEST_DIR)/test_import_map.c $(BUILD_DIR)/import_map.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure @font-face lookahead scanner (spec/webfont.md). No I/O deps; hostile CSS
# in, bounded refs out. See also fuzz-wf.
$(BUILD_DIR)/test_webfont: $(TEST_DIR)/test_webfont.c $(BUILD_DIR)/webfont.o $(BUILD_DIR)/data_url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# @font-face fetch-and-register pass (spec/webfont.md b3). Links the URL/data-URL
# helpers and the shaping registry; the fetcher stays a caller-owned callback.
$(BUILD_DIR)/webfont_load.o: $(SRC_DIR)/webfont_load.c include/webfont_load.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TSH_CFLAGS) -c $< $(DEPFLAGS) -o $@

$(BUILD_DIR)/test_webfont_load: $(TEST_DIR)/test_webfont_load.c $(BUILD_DIR)/webfont_load.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/webfont.o $(BUILD_DIR)/url.o $(BUILD_DIR)/data_url.o $(BUILD_DIR)/text_shape.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TSH_CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(TSH_LIBS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_ws_hub: $(TEST_DIR)/test_ws_hub.c $(BUILD_DIR)/ws_hub.o $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(SF_LIBS) $(CMOCKA_LIBS)

# Pure author-CSS parser + simple cascade. Reuses css_color for color tokens.
# No I/O deps; hostile content (never phones home: url()/@-rules dropped).
$(BUILD_DIR)/test_css: $(TEST_DIR)/test_css.c $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# The connection says what the User-Agent says (spec/wire_identity.md). Pure.
$(BUILD_DIR)/test_wire_identity: $(TEST_DIR)/test_wire_identity.c $(BUILD_DIR)/wire_identity.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Is a selectors string well formed (spec/sel_syntax.md). Pure.
$(BUILD_DIR)/test_sel_syntax: $(TEST_DIR)/test_sel_syntax.c $(BUILD_DIR)/sel_syntax.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# What each request says about itself (spec/req_meta.md). Pure.
# WebCrypto primitives (spec/webcrypto.md). OpenSSL libcrypto only.
$(BUILD_DIR)/test_webcrypto: $(TEST_DIR)/test_webcrypto.c $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lcrypto $(CMOCKA_LIBS)

$(BUILD_DIR)/test_req_meta: $(TEST_DIR)/test_req_meta.c $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Inline handlers under a Content-Security-Policy (spec/csp.md). Pure, no deps.
$(BUILD_DIR)/test_csp: $(TEST_DIR)/test_csp.c $(BUILD_DIR)/csp.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_csp_match: $(TEST_DIR)/test_csp_match.c $(BUILD_DIR)/csp_match.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/sha2.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Whether the asker's policies admit a request and where it is redirected (spec/csp.md). Pure.
$(BUILD_DIR)/test_csp_request: $(TEST_DIR)/test_csp_request.c $(BUILD_DIR)/csp_request.o $(BUILD_DIR)/csp_match.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/psl_data.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# What a server says about its own resource (spec/resource_gate.md). Pure.
$(BUILD_DIR)/test_resource_gate: $(TEST_DIR)/test_resource_gate.c $(BUILD_DIR)/resource_gate.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# An address without click identifiers (spec/url_clean.md). Pure.
$(BUILD_DIR)/test_url_clean: $(TEST_DIR)/test_url_clean.c $(BUILD_DIR)/url_clean.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Who may embed a document and what a sandboxed frame keeps (spec/frame_policy.md). Pure.
$(BUILD_DIR)/test_frame_policy: $(TEST_DIR)/test_frame_policy.c $(BUILD_DIR)/frame_policy.o $(BUILD_DIR)/csp_match.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/sha2.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Stapled OCSP responses (spec/cert_status.md): OpenSSL only, no network.
$(BUILD_DIR)/test_cert_status: $(TEST_DIR)/test_cert_status.c $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lssl -lcrypto $(CMOCKA_LIBS)

# Receipts of public logs (spec/cert_log.md): OpenSSL only, no network.
$(BUILD_DIR)/test_cert_log: $(TEST_DIR)/test_cert_log.c $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lcrypto $(CMOCKA_LIBS)

# Renews the compiled list: make cert-logs LOGS=<CTKnownLogs.h> [ROOTS=<dir of .crt>].
ROOTS ?= /usr/share/ca-certificates/mozilla
cert-logs:
	@test -f "$(LOGS)" || { echo "usage: make cert-logs LOGS=<CTKnownLogs.h> [ROOTS=<dir>]"; exit 2; }
	python3 tools/cert_logs.py "$(LOGS)" "$(ROOTS)" > $(SRC_DIR)/cert_log_known.c.new
	mv $(SRC_DIR)/cert_log_known.c.new $(SRC_DIR)/cert_log_known.c

# Subresource Integrity (spec/sri.md). Pure.
$(BUILD_DIR)/test_sri: $(TEST_DIR)/test_sri.c $(BUILD_DIR)/sri.o $(BUILD_DIR)/sha2.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Private-network guard (spec/net_guard.md). Pure, no deps.
$(BUILD_DIR)/test_net_guard: $(TEST_DIR)/test_net_guard.c $(BUILD_DIR)/net_guard.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Shadow-mask cache (spec/mask_cache.md): hostile key sequences (geometry comes from page
# CSS) against a byte/entry budget; a shadow model checks every hit returns what was put.
fuzz-mkc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_mask_cache.c $(SRC_DIR)/mask_cache.c \
	  -o $(BUILD_DIR)/fuzz_mask_cache
	./$(BUILD_DIR)/fuzz_mask_cache -max_total_time=30 -rss_limit_mb=2048

# Gaussian mask blur (spec/box_blur.md): hostile mask/size/stride/sigma, differential
# against the pre-tanda-95 implementation (byte for byte), never past w in a row.
fuzz-bb: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_box_blur.c $(SRC_DIR)/box_blur.c -lm \
	  -o $(BUILD_DIR)/fuzz_box_blur
	./$(BUILD_DIR)/fuzz_box_blur -max_total_time=30 -rss_limit_mb=2048

# Exact frame key (spec/exact_key.md): equality must be exactly memcmp of the two byte
# streams, whatever the chunking -- a false hit would paint a stale layout.
fuzz-ek: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_exact_key.c $(SRC_DIR)/exact_key.c \
	  -o $(BUILD_DIR)/fuzz_exact_key
	./$(BUILD_DIR)/fuzz_exact_key -max_total_time=30 -rss_limit_mb=2048

# Browser chrome geometry + identity badge (spec/chrome_layout.md). Pure, no deps.
# Exact cache key built by observation (spec/exact_key.md). Pure, no deps.
$(BUILD_DIR)/test_exact_key: $(TEST_DIR)/test_exact_key.c $(BUILD_DIR)/exact_key.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Blurred-mask retention across frames (spec/mask_cache.md). Pure, no deps but libm.
$(BUILD_DIR)/test_mask_cache: $(TEST_DIR)/test_mask_cache.c $(BUILD_DIR)/mask_cache.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Session cookies (spec/cookie.md): document.cookie writes, the jar's lines, matching. Pure.
$(BUILD_DIR)/test_cookie: $(TEST_DIR)/test_cookie.c $(BUILD_DIR)/cookie.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Blurred ARGB rectangles across frames (spec/blur_cache.md).
$(BUILD_DIR)/test_scaled_picture: $(TEST_DIR)/test_scaled_picture.c $(GUI_DIR)/bui_scaled.c | $(BUILD_DIR) $(BUILD_DIR)/xdg-shell-client-protocol.h $(BUILD_DIR)/xdg-decoration-client-protocol.h
	$(CC) $(CFLAGS) -I$(BUILD_DIR) -I$(GUI_DIR) $(AV_CFLAGS) $(WL_CFLAGS) $(TSH_CFLAGS) $(CMOCKA_CFLAGS) $(filter %.c,$^) -o $@ $(LDFLAGS) $(WL_LIBS) -lm $(CMOCKA_LIBS)

$(BUILD_DIR)/test_blur_cache: $(TEST_DIR)/test_blur_cache.c $(BUILD_DIR)/blur_cache.o $(BUILD_DIR)/box_blur.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Which video a click plays (spec/video_pick.md). Pure.
$(BUILD_DIR)/test_video_pick: $(TEST_DIR)/test_video_pick.c $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/video_pick.o $(BUILD_DIR)/video_scan.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/dom.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

# Indicated part of a document: #fragment -> element -> offset (spec/anchor.md). Pure.
$(BUILD_DIR)/test_anchor: $(TEST_DIR)/test_anchor.c $(BUILD_DIR)/anchor.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS) -lm

# Which <style> texts reach the cascade (spec/style_set.md). Pure, no deps.
$(BUILD_DIR)/test_style_set: $(TEST_DIR)/test_style_set.c $(BUILD_DIR)/style_set.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Find in page over the rendered text (spec/find_text.md). Pure, no deps.
$(BUILD_DIR)/test_find_text: $(TEST_DIR)/test_find_text.c $(BUILD_DIR)/find_text.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Selecting and copying the text of a page (spec/text_select.md). Pure, no deps.
$(BUILD_DIR)/test_text_select: $(TEST_DIR)/test_text_select.c $(BUILD_DIR)/text_select.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Internal browser pages by name (spec/about_page.md). Pure, no deps.
$(BUILD_DIR)/test_about_page: $(TEST_DIR)/test_about_page.c $(BUILD_DIR)/about_page.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Application (hamburger) menu model + geometry (spec/app_menu.md). Pure.
$(BUILD_DIR)/test_page_menu: $(TEST_DIR)/test_page_menu.c $(BUILD_DIR)/page_menu.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_select_menu: $(TEST_DIR)/test_select_menu.c $(BUILD_DIR)/select_menu.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Picking files of the disk (spec/file_picker.md). Pure.
$(BUILD_DIR)/test_file_grant: $(TEST_DIR)/test_file_grant.c $(BUILD_DIR)/file_grant.o $(BUILD_DIR)/file_picker.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm -lpthread

$(BUILD_DIR)/test_file_picker: $(TEST_DIR)/test_file_picker.c $(BUILD_DIR)/file_picker.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_app_menu: $(TEST_DIR)/test_app_menu.c $(BUILD_DIR)/app_menu.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Native settings panel: model, geometry, hit-test (spec/settings_page.md). Pure.
$(BUILD_DIR)/test_settings_page: $(TEST_DIR)/test_settings_page.c $(BUILD_DIR)/settings_page.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_chrome_layout: $(TEST_DIR)/test_chrome_layout.c $(BUILD_DIR)/chrome_layout.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Browser player bar geometry + time math (spec/video_controls.md). Pure.
$(BUILD_DIR)/test_video_controls: $(TEST_DIR)/test_video_controls.c $(BUILD_DIR)/video_controls.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Per-tab navigation identity shared with the fetch threads (spec/nav_token.md).
$(BUILD_DIR)/test_nav_token: $(TEST_DIR)/test_nav_token.c $(BUILD_DIR)/nav_token.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lpthread

# Loading bar and status line (spec/load_status.md). Pure, no deps.
$(BUILD_DIR)/test_load_status: $(TEST_DIR)/test_load_status.c $(BUILD_DIR)/load_status.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

$(BUILD_DIR)/test_ext_pin: $(TEST_DIR)/test_ext_pin.c $(BUILD_DIR)/ext_pin.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# The install panel and what addons.mozilla.org may ask (spec/ext_prompt.md). Pure, no deps.
$(BUILD_DIR)/test_ext_prompt: $(TEST_DIR)/test_ext_prompt.c $(BUILD_DIR)/ext_prompt.o $(BUILD_DIR)/addon_api.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Title of a parked (not yet laid out) document (spec/doc_title.md). Pure, no deps.
$(BUILD_DIR)/test_doc_title: $(TEST_DIR)/test_doc_title.c $(BUILD_DIR)/doc_title.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Script scroll requests + scroll-margin/padding (spec/scroll_req.md). Pure, no deps.
$(BUILD_DIR)/test_scroll_req: $(TEST_DIR)/test_scroll_req.c $(BUILD_DIR)/scroll_req.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Animated page scroll arithmetic (spec/smooth_scroll.md). Pure, no deps.
$(BUILD_DIR)/test_smooth_scroll: $(TEST_DIR)/test_smooth_scroll.c $(BUILD_DIR)/smooth_scroll.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Offsets of the scroll containers inside a page (spec/inner_scroll.md). Pure, no deps.
$(BUILD_DIR)/test_inner_scroll: $(TEST_DIR)/test_inner_scroll.c $(BUILD_DIR)/inner_scroll.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Stable per-key grouping for the deferred paint passes (spec/group_index.md). Pure.
$(BUILD_DIR)/test_group_index: $(TEST_DIR)/test_group_index.c $(BUILD_DIR)/group_index.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Status-strip preview of the link under the pointer (spec/link_preview.md). Pure.
$(BUILD_DIR)/test_link_preview: $(TEST_DIR)/test_link_preview.c $(BUILD_DIR)/link_preview.o $(BUILD_DIR)/link_nav.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Site identity panel opened from the badge (spec/site_panel.md). Pure, no deps.
$(BUILD_DIR)/test_site_panel: $(TEST_DIR)/test_site_panel.c $(BUILD_DIR)/site_panel.o $(BUILD_DIR)/chrome_layout.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Parsed-stylesheet cache (spec/sheet_cache.md).
$(BUILD_DIR)/test_sheet_cache: $(TEST_DIR)/test_sheet_cache.c $(BUILD_DIR)/sheet_cache.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Parser drop log: what the CSS parser discards, by property AND by cause.
$(BUILD_DIR)/test_css_drops: $(TEST_DIR)/test_css_drops.c $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# CSS value interpreters extracted from css.c. Pure, no I/O.
$(BUILD_DIR)/test_css_values: $(TEST_DIR)/test_css_values.c $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# getComputedStyle serialization (spec/js_computed_style.md). Pure, no I/O.
$(BUILD_DIR)/test_css_computed: $(TEST_DIR)/test_css_computed.c $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Media Queries 4 evaluation (spec/css_mq.md). Pure, no I/O.
$(BUILD_DIR)/test_css_mq: $(TEST_DIR)/test_css_mq.c $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# @supports evaluation + @layer ranks (spec/css_atrule.md). Pure, no I/O.
$(BUILD_DIR)/test_css_atrule: $(TEST_DIR)/test_css_atrule.c $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Cascade rule index (spec/css_index.md). Pure, no I/O.
$(BUILD_DIR)/test_css_index: $(TEST_DIR)/test_css_index.c $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Custom-property table + var() substitution extracted from css.c. Pure, no I/O.
$(BUILD_DIR)/test_css_vars: $(TEST_DIR)/test_css_vars.c $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# CSS gradient/background-image expansion extracted from css.c. Pure, no I/O.
$(BUILD_DIR)/test_css_gradient: $(TEST_DIR)/test_css_gradient.c $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# CSS length/box/grid values extracted from css.c. Pure, no I/O.
$(BUILD_DIR)/test_css_box: $(TEST_DIR)/test_css_box.c $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# CSS text-presentation values extracted from css.c. Pure, no I/O.
$(BUILD_DIR)/test_css_text: $(TEST_DIR)/test_css_text.c $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Pure user-agent box model (per-tag margins/padding + display). No I/O deps.
$(BUILD_DIR)/test_box_style: $(TEST_DIR)/test_box_style.c $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure flexbox/grid geometry solver. No I/O deps.
$(BUILD_DIR)/test_flex_layout: $(TEST_DIR)/test_flex_layout.c $(BUILD_DIR)/flex_layout.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure recursive block/flex/grid box-tree layout. Composes flex_layout. No I/O deps.
$(BUILD_DIR)/test_box_tree: $(TEST_DIR)/test_box_tree.c $(BUILD_DIR)/box_tree.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/compositor.o $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Pure /etc/hosts-format host filter (blocklist + allowlist). No I/O deps.
$(BUILD_DIR)/test_subreq_batch: $(TEST_DIR)/test_subreq_batch.c $(BUILD_DIR)/subreq_batch.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/psl_data.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lpthread $(CMOCKA_LIBS)

$(BUILD_DIR)/test_hostblock: $(TEST_DIR)/test_hostblock.c $(BUILD_DIR)/hostblock.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure SHA-1/256/384/512 (crypto.subtle.digest in the worker). No deps.
$(BUILD_DIR)/test_sha2: $(TEST_DIR)/test_sha2.c $(BUILD_DIR)/sha2.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure iframe tree + postMessage router (trusted parent). No I/O deps.
$(BUILD_DIR)/test_frame_broker: $(TEST_DIR)/test_frame_broker.c $(BUILD_DIR)/frame_broker.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Media container metadata without decoding (spec/media_probe.md). Pure.
$(BUILD_DIR)/test_media_probe: $(TEST_DIR)/test_media_probe.c $(BUILD_DIR)/media_probe.o $(BUILD_DIR)/media_probe_audio.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

# Video frames for drawImage(video) (spec/media_frames.md): pure wire + the isolated decoder.
$(BUILD_DIR)/media_frames_run.o: $(SRC_DIR)/media_frames_run.c include/media_frames.h include/media_decoder.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(AV_CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/test_media_frames: $(TEST_DIR)/test_media_frames.c $(BUILD_DIR)/media_frames.o $(BUILD_DIR)/media_pcm.o $(BUILD_DIR)/media_frames_run.o $(BUILD_DIR)/media_decoder.o $(BUILD_DIR)/media_convert.o $(BUILD_DIR)/os_sandbox.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(AV_CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(AV_LIBS) $(CMOCKA_LIBS)

# Web Audio engine (spec/web_audio.md). Pure.
$(BUILD_DIR)/test_web_audio: $(TEST_DIR)/test_web_audio.c $(WA_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) -lm

# Pending input events of a page (spec/input_queue.md). Pure.
$(BUILD_DIR)/test_input_queue: $(TEST_DIR)/test_input_queue.c $(BUILD_DIR)/input_queue.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(INC) $^ -o $@ $(LDFLAGS) -lcmocka

# Decoded images reused across a page's repaints (spec/img_memo.md). Pure.
$(BUILD_DIR)/test_img_memo: $(TEST_DIR)/test_img_memo.c $(BUILD_DIR)/img_memo.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# 2D canvas engine over Cairo (spec/canvas2d.md). No I/O; colors through the cascade's parser.
C2D_DEPS := $(BUILD_DIR)/canvas2d.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o
$(BUILD_DIR)/canvas2d.o: $(SRC_DIR)/canvas2d.c include/canvas2d.h include/freedom_config.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CAIRO_CFLAGS) -c $< $(DEPFLAGS) -o $@
$(BUILD_DIR)/test_canvas2d: $(TEST_DIR)/test_canvas2d.c $(C2D_DEPS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $(CAIRO_CFLAGS) $^ -o $@ $(LDFLAGS) $(CAIRO_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)

# Element under the pointer when no text is (spec/box_hit.md). Pure.
$(BUILD_DIR)/test_box_hit: $(TEST_DIR)/test_box_hit.c $(BUILD_DIR)/box_hit.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

# Basic shapes of clip-path (spec/clip_shape.md). Pure; calc() through the cascade's evaluator.
CSH_DEPS := $(sort $(BUILD_DIR)/clip_shape.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o)
$(BUILD_DIR)/test_clip_shape: $(TEST_DIR)/test_clip_shape.c $(CSH_DEPS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) -lm $(CMOCKA_LIBS)

# Elements under a point, topmost first (spec/hit_stack.md). Pure.
$(BUILD_DIR)/test_hit_stack: $(TEST_DIR)/test_hit_stack.c $(BUILD_DIR)/hit_stack.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lm $(CMOCKA_LIBS)

# Pure opener/popup registry (spec/popup_link.md). Shares the targetOrigin rule with frame_broker.
$(BUILD_DIR)/test_popup_link: $(TEST_DIR)/test_popup_link.c $(BUILD_DIR)/popup_link.o $(BUILD_DIR)/frame_broker.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure cross-window MessagePort registry (spec/msg_port.md).
$(BUILD_DIR)/test_msg_port: $(TEST_DIR)/test_msg_port.c $(BUILD_DIR)/msg_port.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_gl_wire: $(TEST_DIR)/test_gl_wire.c $(BUILD_DIR)/gl_wire.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_gpu_proc: $(TEST_DIR)/test_gpu_proc.c $(BUILD_DIR)/gpu_proc.o $(BUILD_DIR)/gpu_exec.o $(BUILD_DIR)/gl_wire.o $(BUILD_DIR)/os_sandbox.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(GPU_LIBS) $(CMOCKA_LIBS)

# When an unused window locks itself (spec/profile.md 7).
$(BUILD_DIR)/test_idle_lock: $(TEST_DIR)/test_idle_lock.c $(BUILD_DIR)/idle_lock.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Where the user's site lists live (spec/site_lists.md).
$(BUILD_DIR)/test_site_lists: $(TEST_DIR)/test_site_lists.c $(BUILD_DIR)/site_lists.o $(BUILD_DIR)/hostblock.o \
                              $(BUILD_DIR)/hostedit.o $(BUILD_DIR)/profile.o $(BUILD_DIR)/prefs.o $(BUILD_DIR)/idle_lock.o $(BUILD_DIR)/zoom.o \
                              $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -lcrypto $(CMOCKA_LIBS)

# The single host-list loader (block.conf / allow.conf / js.conf search path).
$(BUILD_DIR)/test_host_conf: $(TEST_DIR)/test_host_conf.c $(BUILD_DIR)/host_conf.o $(BUILD_DIR)/hostblock.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# CSS mask parsing (alpha gradients). Pure.
$(BUILD_DIR)/test_css_mask: $(TEST_DIR)/test_css_mask.c $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS) $(LEXBOR_LIBS) -lm

# Pure realm classifier + router (Tor/I2P/clearnet). No I/O deps.
$(BUILD_DIR)/test_net_realm: $(TEST_DIR)/test_net_realm.c $(BUILD_DIR)/net_realm.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure host-list line builder (block/allow/js.conf editing from the UI). No I/O deps.
$(BUILD_DIR)/test_hostedit: $(TEST_DIR)/test_hostedit.c $(BUILD_DIR)/hostedit.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# PNG + JPEG decode (runs inside the confined worker). Links libpng + libjpeg.
$(BUILD_DIR)/test_image_decode: $(TEST_DIR)/test_image_decode.c $(BUILD_DIR)/image_decode.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(IMG_CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(IMG_LIBS) $(CMOCKA_LIBS)

# Pure editable text-field primitive (UA field + form inputs). No I/O deps.
$(BUILD_DIR)/test_textfield: $(TEST_DIR)/test_textfield.c $(BUILD_DIR)/textfield.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure form-submission builder. Reuses the url module (resolution/validation).
$(BUILD_DIR)/test_form: $(TEST_DIR)/test_form.c $(BUILD_DIR)/form.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure PDF-export helpers (hostile-title -> safe filename + pagination). No I/O deps.
$(BUILD_DIR)/test_pdf_export: $(TEST_DIR)/test_pdf_export.c $(BUILD_DIR)/pdf_export.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure Wayland socket picker (WAYLAND_DISPLAY discovery).
$(BUILD_DIR)/test_wl_display: $(TEST_DIR)/test_wl_display.c $(BUILD_DIR)/wl_display.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure page-zoom arithmetic (clamp + ladder stepping + scale). No I/O deps.
$(BUILD_DIR)/test_zoom: $(TEST_DIR)/test_zoom.c $(BUILD_DIR)/zoom.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# User identity settings (spec/identity.md): validation, codec, about:config page. anti_fp supplies the default.
$(BUILD_DIR)/test_identity: $(TEST_DIR)/test_identity.c $(BUILD_DIR)/identity.o $(BUILD_DIR)/anti_fp.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure bounded console-log buffer for the Freebug devtools. Fail-closed caps. No I/O deps.
$(BUILD_DIR)/test_freebug: $(TEST_DIR)/test_freebug.c $(BUILD_DIR)/freebug.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure tab model + panel expressions of the Freebug devtools window. No I/O deps.
$(BUILD_DIR)/test_fb_panes: $(TEST_DIR)/test_fb_panes.c $(BUILD_DIR)/fb_panes.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# Pure Freebug command line: REPL history, property completion, console filter. No I/O deps.
$(BUILD_DIR)/test_fb_cmdline: $(TEST_DIR)/test_fb_cmdline.c $(BUILD_DIR)/fb_cmdline.o $(BUILD_DIR)/fb_panes.o $(BUILD_DIR)/freebug.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# HarfBuzz text shaper (trusted-side painter helper). Shaped text is hostile;
# fonts are local. Links cairo + harfbuzz + freetype + fontconfig.
$(BUILD_DIR)/test_text_shape: $(TEST_DIR)/test_text_shape.c $(BUILD_DIR)/text_shape.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(TSH_CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(TSH_LIBS) $(CMOCKA_LIBS) -lm

# Pure download helpers (render-vs-save + hostile-input -> safe filename). Reuses
# pe_safe_basename (pdf_export) as the single sanitizer. No I/O deps.
$(BUILD_DIR)/test_download: $(TEST_DIR)/test_download.c $(BUILD_DIR)/download.o $(BUILD_DIR)/pdf_export.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_renderer: $(TEST_DIR)/test_renderer.c $(BUILD_DIR)/renderer.o $(BUILD_DIR)/os_sandbox.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_env: $(TEST_DIR)/test_js_env.c $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_sandbox.o $(BUILD_DIR)/anti_fp.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(BUILD_DIR)/freebug.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_intl: $(TEST_DIR)/test_js_intl.c $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_sandbox.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_native: $(TEST_DIR)/test_js_native.c $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_sandbox.o $(BUILD_DIR)/anti_fp.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(BUILD_DIR)/freebug.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)
$(BUILD_DIR)/test_xfer_loop: $(TEST_DIR)/test_xfer_loop.c $(BUILD_DIR)/xfer_loop.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) -l:libcurl.so.4 -lpthread $(CMOCKA_LIBS)

$(BUILD_DIR)/test_mse: $(TEST_DIR)/test_mse.c $(BUILD_DIR)/fmp4.o $(BUILD_DIR)/mse_store.o $(BUILD_DIR)/mse_wire.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_mp4_remux: $(TEST_DIR)/test_mp4_remux.c $(BUILD_DIR)/mp4_remux.o $(BUILD_DIR)/fmp4.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_link_sheets: $(TEST_DIR)/test_link_sheets.c $(BUILD_DIR)/link_sheets.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_event_target: $(TEST_DIR)/test_js_event_target.c $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_sandbox.o $(BUILD_DIR)/anti_fp.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(BUILD_DIR)/freebug.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_reflect: $(TEST_DIR)/test_js_reflect.c $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_sandbox.o $(BUILD_DIR)/anti_fp.o $(BUILD_DIR)/dom.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o $(BUILD_DIR)/url.o $(BUILD_DIR)/freebug.o $(BUILD_DIR)/css_chain.o $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) -isystem $(QJS_DIR) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_local_store: $(TEST_DIR)/test_local_store.c $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_http_cache: $(TEST_DIR)/test_http_cache.c $(BUILD_DIR)/http_cache.o $(BUILD_DIR)/pq_seal.o \
                              $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_cached_fetch: $(TEST_DIR)/test_cached_fetch.c $(BUILD_DIR)/cached_fetch.o $(BUILD_DIR)/http_cache.o \
                                $(BUILD_DIR)/pq_seal.o $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o \
                                $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(SF_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_wl_guard: $(TEST_DIR)/test_wl_guard.c $(BUILD_DIR)/wl_guard.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $(WL_CFLAGS) $^ -o $@ $(LDFLAGS) $(WL_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_shm_slots: $(TEST_DIR)/test_shm_slots.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_pq_seal: $(TEST_DIR)/test_pq_seal.c $(BUILD_DIR)/pq_seal.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_disk_store: $(TEST_DIR)/test_disk_store.c $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/local_store.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(LS_LIBS) $(CMOCKA_LIBS)

# Everything a tab worker links: the hostile-content pipeline that runs inside the confined child.
TAB_OBJS = $(TAB_OBJ) $(BUILD_DIR)/input_queue.o $(WASM_LINK) $(BUILD_DIR)/anchor.o $(BUILD_DIR)/scroll_req.o $(BUILD_DIR)/subreq_batch.o $(BUILD_DIR)/file_grant.o $(BUILD_DIR)/file_picker.o $(BUILD_DIR)/identity.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o \
                       $(BUILD_DIR)/os_sandbox.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o \
                       $(BUILD_DIR)/dom.o $(BUILD_DIR)/js_sandbox.o \
                       $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o \
                       $(BUILD_DIR)/anti_fp.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o \
                       $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o \
                       $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o \
                       $(BUILD_DIR)/image_decode.o $(BUILD_DIR)/data_url.o $(SVG_IMG_OBJ) \
                       $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) \
                       $(BUILD_DIR)/url.o $(BUILD_DIR)/link_nav.o \
                       $(BUILD_DIR)/freebug.o \
                       $(QJS_OBJ)

# Long-lived per-tab worker: links the whole hostile-content pipeline that runs
# inside the confined child (parse + DOM + JS sandbox + bindings) plus os_sandbox.
$(BUILD_DIR)/test_tab: $(TEST_DIR)/test_tab.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

# The view codec over the corpus and against a hostile worker (spec/ipc_codec.md).
$(BUILD_DIR)/test_view_wire: $(TEST_DIR)/test_view_wire.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_blob: $(TEST_DIR)/test_js_blob.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_canvas_text: $(TEST_DIR)/test_canvas_text.c $(BUILD_DIR)/canvas_text.o $(BUILD_DIR)/canvas_text_wire.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(TSH_LIBS) $(CMOCKA_LIBS) -lm -lpthread

$(BUILD_DIR)/test_js_web: $(TEST_DIR)/test_js_web.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_dbg_core: $(TEST_DIR)/test_dbg_core.c $(BUILD_DIR)/dbg_core.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_debug: $(TEST_DIR)/test_js_debug.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_navigation: $(TEST_DIR)/test_js_navigation.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_members: $(TEST_DIR)/test_js_members.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_fullscreen: $(TEST_DIR)/test_fullscreen.c $(BUILD_DIR)/chrome_layout.o $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_tab_sri: $(TEST_DIR)/test_tab_sri.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_tab_csp: $(TEST_DIR)/test_tab_csp.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_js_adopt: $(TEST_DIR)/test_js_adopt.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_webext: $(TEST_DIR)/test_webext.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

$(BUILD_DIR)/test_ext_host: $(TEST_DIR)/test_ext_host.c $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

# Page loads, images and input off the window's thread (spec/page_load.md).
$(BUILD_DIR)/test_page_load: $(TEST_DIR)/test_page_load.c $(BUILD_DIR)/page_load.o $(BUILD_DIR)/image_loader.o \
                       $(BUILD_DIR)/prefetch.o $(BUILD_DIR)/webfont_load.o $(BUILD_DIR)/text_shape.o \
                       $(TAB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(TSH_LIBS) $(CMOCKA_LIBS)

# WebAssembly in the confined worker (spec/js_wasm.md): real sandboxed tab workers.
$(BUILD_DIR)/test_js_wasm: $(TEST_DIR)/test_js_wasm.c $(TAB_OBJ) $(BUILD_DIR)/input_queue.o $(WASM_LINK) $(BUILD_DIR)/anchor.o $(BUILD_DIR)/scroll_req.o $(BUILD_DIR)/subreq_batch.o $(BUILD_DIR)/file_grant.o $(BUILD_DIR)/file_picker.o $(BUILD_DIR)/identity.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o \
                       $(BUILD_DIR)/os_sandbox.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o \
                       $(BUILD_DIR)/dom.o $(BUILD_DIR)/js_sandbox.o \
                       $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o \
                       $(BUILD_DIR)/anti_fp.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o \
                       $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o \
                       $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o \
                       $(BUILD_DIR)/image_decode.o $(BUILD_DIR)/data_url.o $(SVG_IMG_OBJ) \
                       $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) \
                       $(BUILD_DIR)/url.o $(BUILD_DIR)/link_nav.o \
                       $(BUILD_DIR)/freebug.o \
                       $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

# Trusted-parent iframe host over real confined workers.
$(BUILD_DIR)/test_frame_host: $(TEST_DIR)/test_frame_host.c $(WASM_LINK) $(BUILD_DIR)/frame_host.o $(BUILD_DIR)/frame_broker.o $(BUILD_DIR)/msg_port.o $(TAB_OBJ) $(BUILD_DIR)/input_queue.o $(BUILD_DIR)/anchor.o $(BUILD_DIR)/scroll_req.o $(BUILD_DIR)/subreq_batch.o $(BUILD_DIR)/file_grant.o $(BUILD_DIR)/file_picker.o $(BUILD_DIR)/identity.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o \
                       $(BUILD_DIR)/os_sandbox.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o \
                       $(BUILD_DIR)/dom.o $(BUILD_DIR)/js_sandbox.o \
                       $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o \
                       $(BUILD_DIR)/anti_fp.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o \
                       $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o $(BUILD_DIR)/css_color.o \
                       $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o \
                       $(BUILD_DIR)/image_decode.o $(BUILD_DIR)/data_url.o $(SVG_IMG_OBJ) \
                       $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(PSL_OBJ) \
                       $(BUILD_DIR)/url.o $(BUILD_DIR)/link_nav.o \
                       $(BUILD_DIR)/freebug.o \
                       $(QJS_OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(CAIRO_LIBS) $(CMOCKA_LIBS)

# Freedom browser (Hito 5+): GUI by default, --headless for terminal output.
# Links the full secure tab pipeline plus the Wayland/Cairo/xkbcommon UI.
FREEDOM_UI_OBJ = $(BUILD_DIR)/browser.o $(BUILD_DIR)/about_page.o $(BUILD_DIR)/ui_layout.o
FREEDOM_GUI_OBJ = $(GUI_DIR)/browser_ui.c \
                  $(GUI_DIR)/bui_theme.c \
                  $(GUI_DIR)/bui_mask_img.c \
                  $(GUI_DIR)/bui_chrome.c \
                  $(GUI_DIR)/bui_menu.c \
                  $(GUI_DIR)/bui_load.c \
                  $(GUI_DIR)/bui_fetch.c \
                  $(GUI_DIR)/bui_tabs.c \
                  $(GUI_DIR)/bui_text.c \
                  $(GUI_DIR)/bui_flow.c \
                  $(GUI_DIR)/bui_items.c \
                  $(GUI_DIR)/bui_container.c \
                  $(GUI_DIR)/bui_boxes.c \
                  $(GUI_DIR)/bui_oof.c \
                  $(GUI_DIR)/bui_docflow.c \
                  $(GUI_DIR)/bui_bfc.c \
                  $(GUI_DIR)/bui_grow.c \
                  $(GUI_DIR)/bui_defer.c \
                  $(GUI_DIR)/bui_control.c \
                  $(GUI_DIR)/bui_field.c \
                  $(GUI_DIR)/bui_clamp.c \
                  $(GUI_DIR)/bui_caption.c \
                  $(GUI_DIR)/bui_minsize.c \
                  $(GUI_DIR)/bui_border.c \
                  $(GUI_DIR)/bui_media.c \
                  $(GUI_DIR)/bui_mse.c \
                  $(GUI_DIR)/bui_replaced.c \
                  $(GUI_DIR)/bui_valign.c \
                  $(GUI_DIR)/bui_paint.c \
                  $(GUI_DIR)/bui_stack.c \
                  $(GUI_DIR)/bui_xform.c \
                  $(GUI_DIR)/bui_fade.c $(GUI_DIR)/bui_scaled.c $(GUI_DIR)/bui_inspect.c \
                  $(GUI_DIR)/bui_motion.c \
                  $(GUI_DIR)/bui_iscroll.c \
                  $(GUI_DIR)/bui_sticky.c \
                  $(GUI_DIR)/bui_frame.c \
                  $(GUI_DIR)/bui_export.c \
                  $(GUI_DIR)/bui_hit.c \
                  $(GUI_DIR)/bui_nav.c \
                  $(GUI_DIR)/bui_events.c \
                  $(GUI_DIR)/bui_freebug.c $(GUI_DIR)/bui_debug.c \
                  $(GUI_DIR)/bui_keys.c \
                  $(GUI_DIR)/bui_ext.c \
                  $(GUI_DIR)/bui_popup.c $(GUI_DIR)/bui_measure.c $(GUI_DIR)/bui_action.c $(GUI_DIR)/bui_select.c $(GUI_DIR)/bui_picker.c $(GUI_DIR)/bui_unlock.c $(GUI_DIR)/bui_sites.c $(GUI_DIR)/bui_files.c $(GUI_DIR)/bui_fullscreen.c $(GUI_DIR)/bui_pagemenu.c $(GUI_DIR)/bui_textsel.c \
                  $(GUI_DIR)/bui_pane.c \
                  $(GUI_DIR)/bui_webreq.c \
                  $(GUI_DIR)/bui_settings.c $(GUI_DIR)/bui_panel.c $(GUI_DIR)/bui_bookmarks.c $(GUI_DIR)/bui_addons.c \
                  $(BUILD_DIR)/xdg-shell-protocol.c \
                  $(BUILD_DIR)/xdg-decoration-protocol.c

$(BUILD_DIR)/freedom: $(SRC_DIR)/freedom.c $(TAB_OBJ) $(BUILD_DIR)/input_queue.o $(WASM_LINK) $(BUILD_DIR)/anchor.o $(BUILD_DIR)/scroll_req.o $(BUILD_DIR)/subreq_batch.o $(BUILD_DIR)/file_grant.o $(BUILD_DIR)/file_picker.o $(BUILD_DIR)/identity.o $(BUILD_DIR)/css_computed.o $(BUILD_DIR)/css_computed_more.o \
                      $(BUILD_DIR)/os_sandbox.o $(BUILD_DIR)/html_parse.o $(BUILD_DIR)/csp.o \
                      $(BUILD_DIR)/dom.o $(BUILD_DIR)/js_sandbox.o \
                      $(BUILD_DIR)/js_dom.o $(BUILD_DIR)/js_named.o $(BUILD_DIR)/sel_syntax.o $(BUILD_DIR)/js_cssom.o $(BUILD_DIR)/js_webauthn.o $(BUILD_DIR)/js_dom_ext.o $(BUILD_DIR)/js_repl.o $(BUILD_DIR)/js_reflect.o $(BUILD_DIR)/js_url.o $(BUILD_DIR)/js_text.o $(BUILD_DIR)/text_codec.o $(BUILD_DIR)/js_inner_text.o $(BUILD_DIR)/js_range.o $(BUILD_DIR)/js_adopt.o $(BUILD_DIR)/js_console.o $(BUILD_DIR)/js_dynscript.o $(BUILD_DIR)/sri.o $(BUILD_DIR)/js_blob.o $(JWB_OBJ) $(BUILD_DIR)/js_doc_write.o $(BUILD_DIR)/js_cssrule.o $(BUILD_DIR)/js_collection.o $(BUILD_DIR)/js_doc_all.o $(BUILD_DIR)/js_event_model.o $(BUILD_DIR)/js_event_target.o $(BUILD_DIR)/js_idl.o $(BUILD_DIR)/url_whatwg.o $(BUILD_DIR)/js_custom_elements.o $(BUILD_DIR)/js_native.o $(BUILD_DIR)/js_intl.o $(BUILD_DIR)/js_fetch.o $(BUILD_DIR)/js_events.o $(BUILD_DIR)/js_embed.o $(BUILD_DIR)/video_scan.o $(BUILD_DIR)/js_location.o $(BUILD_DIR)/js_trusted.o $(BUILD_DIR)/js_geom.o $(BUILD_DIR)/web_storage.o $(BUILD_DIR)/import_map.o $(BUILD_DIR)/js_env.o $(BUILD_DIR)/js_crypto.o $(BUILD_DIR)/webcrypto.o $(BUILD_DIR)/webcrypto_rsa.o $(BUILD_DIR)/sha2.o \
                      $(BUILD_DIR)/anti_fp.o $(PV_OBJ) $(BUILD_DIR)/pv_canvas.o $(BUILD_DIR)/pv_links.o $(BUILD_DIR)/pres_hints.o $(BUILD_DIR)/sheet_cache.o $(BUILD_DIR)/css_chain.o $(QJS_OBJ) \
                      $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/page_menu.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/chrome_layout.o $(BUILD_DIR)/text_select.o $(BUILD_DIR)/about_page.o $(BUILD_DIR)/app_menu.o $(BUILD_DIR)/settings_page.o $(BUILD_DIR)/site_panel.o $(BUILD_DIR)/link_preview.o $(BUILD_DIR)/doc_title.o $(BUILD_DIR)/smooth_scroll.o $(BUILD_DIR)/inner_scroll.o $(BUILD_DIR)/group_index.o $(BUILD_DIR)/nav_token.o $(BUILD_DIR)/load_status.o $(BUILD_DIR)/ext_prompt.o $(BUILD_DIR)/ext_pin.o $(BUILD_DIR)/web_store.o $(BUILD_DIR)/find_text.o $(BUILD_DIR)/video_pick.o $(BUILD_DIR)/video_controls.o $(BUILD_DIR)/ws_hub.o $(BUILD_DIR)/frame_host.o $(BUILD_DIR)/frame_broker.o $(BUILD_DIR)/popup_link.o $(BUILD_DIR)/box_hit.o $(BUILD_DIR)/img_memo.o $(BUILD_DIR)/page_load.o $(BUILD_DIR)/image_loader.o $(BUILD_DIR)/media_frames_run.o $(BUILD_DIR)/canvas_text.o $(BUILD_DIR)/msg_port.o $(BUILD_DIR)/url.o \
                      $(BUILD_DIR)/link_nav.o $(BUILD_DIR)/css_color.o \
                      $(CSS_OBJ) $(BUILD_DIR)/css_text.o $(BUILD_DIR)/css_box.o $(BUILD_DIR)/css_gradient.o $(BUILD_DIR)/css_mask.o $(BUILD_DIR)/css_values.o $(BUILD_DIR)/css_vars.o $(BUILD_DIR)/css_atrule.o $(BUILD_DIR)/css_mq.o $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/css_length.o $(BUILD_DIR)/css_counter.o $(BUILD_DIR)/css_nest.o $(BUILD_DIR)/css_select.o $(BUILD_DIR)/css_has.o $(BUILD_DIR)/css_index.o \
                      $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o \
                      $(BUILD_DIR)/render_doc.o $(BUILD_DIR)/render_policy.o \
                      $(BUILD_DIR)/box_style.o $(BUILD_DIR)/block_flow.o $(BUILD_DIR)/table_layout.o $(BUILD_DIR)/grid_tracks.o $(BUILD_DIR)/box_tree.o \
                      $(BUILD_DIR)/flex_layout.o $(BUILD_DIR)/hostblock.o $(BUILD_DIR)/host_conf.o \
                      $(BUILD_DIR)/hostedit.o $(BUILD_DIR)/site_lists.o $(BUILD_DIR)/idle_lock.o \
                      $(BUILD_DIR)/net_realm.o \
                      $(BUILD_DIR)/textfield.o $(BUILD_DIR)/form.o \
                      $(BUILD_DIR)/js_policy.o $(BUILD_DIR)/webcaps.o \
                       $(BUILD_DIR)/compositor.o $(BUILD_DIR)/box_blur.o $(BUILD_DIR)/blur_cache.o $(BUILD_DIR)/mask_cache.o $(BUILD_DIR)/exact_key.o $(BUILD_DIR)/text_case.o $(BUILD_DIR)/line_break.o \
                       $(BUILD_DIR)/frame_clock.o \
                       $(BUILD_DIR)/image_decode.o $(BUILD_DIR)/data_url.o $(BUILD_DIR)/pdf_export.o \
                      $(BUILD_DIR)/zoom.o $(BUILD_DIR)/download.o $(BUILD_DIR)/wl_display.o \
                      $(BUILD_DIR)/freebug.o $(BUILD_DIR)/fb_panes.o $(BUILD_DIR)/fb_cmdline.o $(BUILD_DIR)/text_shape.o \
                       $(BUILD_DIR)/webfont_load.o \
                       $(BUILD_DIR)/freedom_build.o $(BUILD_DIR)/dom_debug.o $(BUILD_DIR)/prefetch.o \
                       $(BUILD_DIR)/perf_trace.o \
                       $(BUILD_DIR)/prefs.o $(BUILD_DIR)/profile.o $(BUILD_DIR)/bookmarks.o $(BUILD_DIR)/bookmark_io.o $(BUILD_DIR)/bookmark_page.o \
                      $(BUILD_DIR)/disk_store.o $(BUILD_DIR)/ext_persist.o $(BUILD_DIR)/local_store.o \
                       $(BUILD_DIR)/cached_fetch.o $(BUILD_DIR)/http_cache.o $(BUILD_DIR)/pq_seal.o \
                       $(BUILD_DIR)/wl_guard.o \
                       $(BUILD_DIR)/tls_impersonate.o \
                       $(BUILD_DIR)/hls.o \
                       $(BUILD_DIR)/media_decoder.o $(BUILD_DIR)/media_convert.o \
                       $(BUILD_DIR)/mse_player.o $(BUILD_DIR)/mse_store.o $(BUILD_DIR)/audio_sink.o \
                       $(BUILD_DIR)/svg_raster.o $(BUILD_DIR)/svg_paint.o $(BUILD_DIR)/svg_render.o \
                       $(PSL_OBJ) $(FREEDOM_UI_OBJ) $(FREEDOM_GUI_OBJ) \
                       | $(BUILD_DIR) \
                       $(BUILD_DIR)/xdg-shell-client-protocol.h \
                       $(BUILD_DIR)/xdg-decoration-client-protocol.h
	$(CC) $(CFLAGS) -I$(BUILD_DIR) $(AV_CFLAGS) $(WL_CFLAGS) $(TSH_CFLAGS) $^ -o $@ $(LDFLAGS) $(AV_LIBS) $(SF_LIBS) $(JS_LIBS) $(HP_LIBS) $(IMG_LIBS) $(WL_LIBS) $(TSH_LIBS)

$(BUILD_DIR)/test_browser: $(TEST_DIR)/test_browser.c $(BUILD_DIR)/browser.o $(BUILD_DIR)/about_page.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CMOCKA_CFLAGS) $^ -o $@ $(LDFLAGS) $(CMOCKA_LIBS)

# image_decode.o is linked in (not just the freedom binary dependency) so the
# --download-png pixel-order regression tests can decode the exported PNG and
# assert on actual pixel colours, not just "a PNG file was written".
$(BUILD_DIR)/test_flow_details: $(TEST_DIR)/test_flow_details.c $(BUILD_DIR)/freedom | $(BUILD_DIR)
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS) -lcmocka

$(BUILD_DIR)/test_freedom: $(TEST_DIR)/test_freedom.c $(BUILD_DIR)/freedom $(BUILD_DIR)/image_decode.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(IMG_CFLAGS) $(CMOCKA_CFLAGS) $< $(BUILD_DIR)/image_decode.o -o $@ $(LDFLAGS) $(IMG_LIBS) $(CMOCKA_LIBS)

# Network-dependent closure of Hito 1: a live GET against an endpoint that
# negotiates the hybrid PQ key exchange (X25519MLKEM768). Not part of `make test`
# because it requires outbound network; run explicitly with `make itest`.
itest: $(BUILD_DIR)/itest_secure_fetch
	@echo "== run $< (network-dependent) =="; $<

$(BUILD_DIR)/itest_secure_fetch: $(TEST_DIR)/itest_secure_fetch.c $(BUILD_DIR)/secure_fetch.o $(BUILD_DIR)/cookie_jar.o $(BUILD_DIR)/url_clean.o $(BUILD_DIR)/cookie.o $(BUILD_DIR)/header_ops.o $(BUILD_DIR)/wire_tls.o $(BUILD_DIR)/cert_status.o $(BUILD_DIR)/cert_log.o $(BUILD_DIR)/cert_log_known.o $(BUILD_DIR)/wire_h2.o $(BUILD_DIR)/wire_identity.o $(BUILD_DIR)/xfer_loop.o $(BUILD_DIR)/net_guard.o $(BUILD_DIR)/request_policy.o $(BUILD_DIR)/req_meta.o $(BUILD_DIR)/psl_data.o $(BUILD_DIR)/url.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS) $(SF_LIBS)

# Same suites under AddressSanitizer + UBSan (FORTIFY/PIE relaxed for the sanitizers).
# The vendored QuickJS objects are rebuilt with the sanitizer too (QJS_OPT/QJS_SAN).
# -fvisibility=hidden kept here too (asan drops HARDEN): the asan build of `freedom`
# (pulled in by test_freedom's --download-pdf E2E) links HarfBuzz, so it needs the
# same symbol hiding to avoid the hb_free preemption crash. See HARDEN above.
# `clean` runs to completion BEFORE anything compiles: as a prerequisite it raced the object
# rules under -j and deleted build/ mid-compile. The sanitized build is a sub-make.
# The whole browser under ASan+UBSan, in its own build directory (the hardened build stays usable):
# a live site exercises paths no suite reaches. Run it with
#   ASAN_OPTIONS=detect_leaks=0:color=never python3 tools/guishot.py --bin build-asan/freedom --log L URL
.PHONY: asan-browser
asan-browser:
	mkdir -p build-asan
	$(MAKE) BUILD_DIR=build-asan QJS_OPT='-O1 -g' \
	  QJS_SAN='-fsanitize=address,undefined -fno-omit-frame-pointer' \
	  CFLAGS='$(STD) $(WARN) -g -O1 -Iinclude $(LEXBOR_CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -fvisibility=hidden' \
	  LDFLAGS='-fsanitize=address,undefined' build-asan/freedom

asan:
	$(MAKE) clean
	$(MAKE) asan-run

asan-run: CFLAGS  := $(STD) $(WARN) -g -O1 -Iinclude $(LEXBOR_CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer -fvisibility=hidden
asan-run: LDFLAGS := -fsanitize=address,undefined
asan-run: QJS_OPT := -O1 -g
asan-run: QJS_SAN := -fsanitize=address,undefined -fno-omit-frame-pointer
# test_js_wasm: WAMR checks native stack depth by comparing a local's address with the thread's stack
# boundary; ASan's fake stack moves locals to the heap, so that suite runs without it (every other ASan
# check stays on). color=never: isatty's ioctl is not in the worker's seccomp allowlist.
asan-run: $(TEST_BINS)
	@set -e; for t in $(TEST_BINS); do \
	  echo "== ASan $$t =="; \
	  case $$t in *test_js_wasm) ao=detect_stack_use_after_return=0:color=never ;; *) ao= ;; esac; \
	  ASAN_OPTIONS=$$ao LSAN_OPTIONS=suppressions=tests/asan.supp:detect_leaks=1 $(CAGE) $$t; \
	done

# Coverage-guided fuzzing of the HTML parser (clang + libFuzzer).
fuzz: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_html_parse.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(SRC_DIR)/css_import.c -o $(BUILD_DIR)/fuzz_html_parse $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_html_parse -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the JS sandbox (clang + libFuzzer). Arbitrary bytes
# as untrusted script must never crash/leak/UB the host.
fuzz-js: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -isystem $(QJS_DIR) -D_GNU_SOURCE \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_js_sandbox.c $(SRC_DIR)/js_sandbox.c $(QJS_SRC) \
	  -o $(BUILD_DIR)/fuzz_js_sandbox $(JS_LIBS)
	./$(BUILD_DIR)/fuzz_js_sandbox -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of import_map: hostile import map JSON + specifiers.
fuzz-imap: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_import_map.c $(SRC_DIR)/import_map.c -o $(BUILD_DIR)/fuzz_import_map
	./$(BUILD_DIR)/fuzz_import_map -max_total_time=60 -rss_limit_mb=2048

# The debugger's breakpoints as text, its stepper and the source panel (spec/debugger.md).
fuzz-dbg: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_dbg_core.c $(SRC_DIR)/dbg_core.c $(SRC_DIR)/fb_panes.c -o $(BUILD_DIR)/fuzz_dbg_core
	./$(BUILD_DIR)/fuzz_dbg_core -max_total_time=60 -rss_limit_mb=2048

# Coverage-guided fuzzing of fb_cmdline: hostile property-name lists from the page, completion
# paths, history entries (spec/fb_cmdline.md).
fuzz-fbc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_fb_cmdline.c $(SRC_DIR)/fb_cmdline.c $(SRC_DIR)/fb_panes.c -o $(BUILD_DIR)/fuzz_fb_cmdline
	./$(BUILD_DIR)/fuzz_fb_cmdline -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of web_storage: hostile worker localStorage snapshots.
fuzz-wasm: | $(BUILD_DIR)
	clang -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-sanitize=alignment -fno-omit-frame-pointer -w \
	  $(WAMR_DEFS) $(WAMR_INC) -std=gnu99 $(FUZZ_DIR)/fuzz_wasm.c $(SRC_DIR)/wamr_glue.c $(WAMR_SRC) \
	  $(WAMR_DIR)/iwasm/common/arch/invokeNative_em64.s -lm -lpthread -o $(BUILD_DIR)/fuzz_wasm
	mkdir -p $(BUILD_DIR)/corpus_wasm && cp -n $(FUZZ_DIR)/corpus_wasm/* $(BUILD_DIR)/corpus_wasm/ && ./$(BUILD_DIR)/fuzz_wasm $(BUILD_DIR)/corpus_wasm -max_total_time=$${FUZZ_SECS:-120} -rss_limit_mb=4096 -timeout=20

# WebGL command stream (spec/webgl.md): every accepted stream re-encodes to the same bytes.
fuzz-glw: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_gl_wire.c $(SRC_DIR)/gl_wire.c -o $(BUILD_DIR)/fuzz_gl_wire
	./$(BUILD_DIR)/fuzz_gl_wire -max_total_time=60 -rss_limit_mb=2048

# The GPU executor on the real driver (spec/webgl.md); seed written on first run.
fuzz-gpu: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_gpu_exec.c $(SRC_DIR)/gpu_exec.c $(SRC_DIR)/gl_wire.c -o $(BUILD_DIR)/fuzz_gpu_exec $(GPU_LIBS)
	mkdir -p $(BUILD_DIR)/corpus_gpu
	ASAN_OPTIONS=detect_leaks=0 ./$(BUILD_DIR)/fuzz_gpu_exec $(BUILD_DIR)/corpus_gpu -max_total_time=300 -rss_limit_mb=4096 -timeout=10

fuzz-mp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_msg_port.c $(SRC_DIR)/msg_port.c -o $(BUILD_DIR)/fuzz_msg_port
	./$(BUILD_DIR)/fuzz_msg_port -max_total_time=60 -rss_limit_mb=2048

# Pending input events (spec/input_queue.md): nothing but motion is merged, order and bytes hold.
# make css-props FF=css-dump.txt: regenerates src/js_css_props.inc (spec/js_cssom.md) from a dump
# of Firefox's computed longhands and CSSStyleProperties accessors (see tools/css_props.py).
css-props:
	@test -n "$(FF)" || { echo "usage: make css-props FF=firefox-css-dump.txt"; exit 2; }
	python3 -I tools/css_props.py $(FF) src/js_css_props.inc

# make idl-parents FF=ff-chains.txt: regenerates src/js_idl_parent.inc (spec/js_native.md
# "Herencia de interfaces") from a dump of Firefox's interface chains (see tools/idl_parents.py).
idl-parents:
	@test -n "$(FF)" || { echo "usage: make idl-parents FF=firefox-chains.txt"; exit 2; }
	python3 -I tools/idl_parents.py $(FF) src/js_idl_parent.inc

# make emoji-table: regenerates src/emoji_pres.inc (spec/text_shape.md 8b) from node's Unicode data
emoji-table:
	node tools/emoji_table.js > $(SRC_DIR)/emoji_pres.inc

# make idl-lengths FF=ff.txt FR=fr.txt: regenerates src/js_idl_len.inc (spec/js_native.md "Tanda 127")
# from two dumps of tools/idl_dump.js -- one from Firefox, one from Freedom's real window.
idl-lengths:
	@test -n "$(FF)" -a -n "$(FR)" || { echo "usage: make idl-lengths FF=firefox.txt FR=freedom.txt"; exit 2; }
	python3 tools/idl_lengths.py $(FF) $(FR) $(SRC_DIR)/js_idl_len.inc

# Wire identity (spec/wire_identity.md): HTTP/2 header order + TLS extension bodies. Pure.
fuzz-wid: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_wire_identity.c $(SRC_DIR)/wire_identity.c -o $(BUILD_DIR)/fuzz_wire_identity
	./$(BUILD_DIR)/fuzz_wire_identity -max_total_time=60 -rss_limit_mb=2048

fuzz-sx: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_sel_syntax.c $(SRC_DIR)/sel_syntax.c -o $(BUILD_DIR)/fuzz_sel_syntax
	./$(BUILD_DIR)/fuzz_sel_syntax -max_total_time=60 -rss_limit_mb=2048

fuzz-wcr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_webcrypto.c $(SRC_DIR)/webcrypto.c $(SRC_DIR)/webcrypto_rsa.c -lcrypto -o $(BUILD_DIR)/fuzz_webcrypto
	./$(BUILD_DIR)/fuzz_webcrypto -max_total_time=60 -rss_limit_mb=2048

fuzz-iq: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_input_queue.c $(SRC_DIR)/input_queue.c -o $(BUILD_DIR)/fuzz_input_queue
	./$(BUILD_DIR)/fuzz_input_queue -max_total_time=30 -rss_limit_mb=2048

fuzz-pl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_popup_link.c $(SRC_DIR)/popup_link.c $(SRC_DIR)/frame_broker.c -o $(BUILD_DIR)/fuzz_popup_link
	./$(BUILD_DIR)/fuzz_popup_link -max_total_time=60 -rss_limit_mb=2048

fuzz-fbk: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_frame_broker.c $(SRC_DIR)/frame_broker.c -o $(BUILD_DIR)/fuzz_frame_broker
	./$(BUILD_DIR)/fuzz_frame_broker -max_total_time=60 -rss_limit_mb=2048

fuzz-wst: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_web_storage.c $(SRC_DIR)/web_storage.c -o $(BUILD_DIR)/fuzz_web_storage
	./$(BUILD_DIR)/fuzz_web_storage -max_total_time=60 -rss_limit_mb=2048

# Coverage-guided fuzzing of the page-supplied XHR/fetch request header filter
# (rp_sanitize_request_headers, spec/request_headers.md): well-formed, capped, no forbidden or
# identity header, no CR/LF injection, idempotent.
fuzz-rqh: $(PSL_OBJ) | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_request_headers.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(PSL_OBJ) -o $(BUILD_DIR)/fuzz_request_headers
	./$(BUILD_DIR)/fuzz_request_headers -max_total_time=45 -rss_limit_mb=2048

# Coverage-guided fuzzing of js_geom: decode/aggregate/encode of the layout
# geometry table with hostile words and a possibly cyclic parent function.
fuzz-bcl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_border_collapse.c $(SRC_DIR)/border_collapse.c -o $(BUILD_DIR)/fuzz_border_collapse
	./$(BUILD_DIR)/fuzz_border_collapse -max_total_time=60 -rss_limit_mb=2048

fuzz-lbk: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_line_break.c $(SRC_DIR)/line_break.c -o $(BUILD_DIR)/fuzz_line_break
	./$(BUILD_DIR)/fuzz_line_break -max_total_time=60 -rss_limit_mb=2048

fuzz-gtk: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_grid_tracks.c $(SRC_DIR)/grid_tracks.c -o $(BUILD_DIR)/fuzz_grid_tracks -lm
	./$(BUILD_DIR)/fuzz_grid_tracks -max_total_time=60 -rss_limit_mb=2048

# Names of grid lines (spec/grid_areas.md section 7).
fuzz-gln: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_grid_names.c $(SRC_DIR)/flex_layout.c -o $(BUILD_DIR)/fuzz_grid_names -lm
	./$(BUILD_DIR)/fuzz_grid_names -max_total_time=60 -rss_limit_mb=2048

fuzz-gmm: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_grid_minmax.c $(SRC_DIR)/flex_layout.c -o $(BUILD_DIR)/fuzz_grid_minmax -lm
	./$(BUILD_DIR)/fuzz_grid_minmax -max_total_time=60 -rss_limit_mb=2048

# What a page appends to a SourceBuffer (container cutter + segment store), and the TAG_MSE codec
# the parent reads from the confined worker (spec/mse.md).
fuzz-f4: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_fmp4.c $(SRC_DIR)/fmp4.c $(SRC_DIR)/mse_store.c -o $(BUILD_DIR)/fuzz_fmp4
	@mkdir -p $(FUZZ_DIR)/corpus_f4
	./$(BUILD_DIR)/fuzz_fmp4 -max_total_time=60 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_f4

# mp4_remux (spec/mp4_remux.md): what it writes must be a stream fmp4 reads whole.
fuzz-mrx: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_mp4_remux.c $(SRC_DIR)/mp4_remux.c $(SRC_DIR)/fmp4.c -o $(BUILD_DIR)/fuzz_mp4_remux
	@mkdir -p $(FUZZ_DIR)/corpus_mrx
	./$(BUILD_DIR)/fuzz_mp4_remux -max_total_time=60 -rss_limit_mb=2048 -timeout=10 $(FUZZ_DIR)/corpus_mrx

fuzz-mw: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_mse_wire.c $(SRC_DIR)/mse_wire.c -o $(BUILD_DIR)/fuzz_mse_wire
	./$(BUILD_DIR)/fuzz_mse_wire -max_total_time=60 -rss_limit_mb=2048

fuzz-geom: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_js_geom.c $(SRC_DIR)/js_geom.c -o $(BUILD_DIR)/fuzz_js_geom -lm
	./$(BUILD_DIR)/fuzz_js_geom -max_total_time=60 -rss_limit_mb=2048

# Coverage-guided fuzzing of js_dom event dispatch: hostile page script registering
# listeners/handler props and dispatching events, then every engine event kind on
# every node (spec/js_dom.md 7d).
fuzz-jsdom: | $(BUILD_DIR)
	clang $(STD) -g -O2 -Iinclude $(LEXBOR_CFLAGS) -isystem $(QJS_DIR) -D_GNU_SOURCE \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_js_dom.c $(SRC_DIR)/js_dom.c $(SRC_DIR)/js_named.c $(SRC_DIR)/sel_syntax.c $(SRC_DIR)/js_cssom.c $(SRC_DIR)/js_webauthn.c $(SRC_DIR)/css_computed.c $(SRC_DIR)/css_computed_more.c $(SRC_DIR)/js_dom_ext.c $(SRC_DIR)/js_repl.c $(SRC_DIR)/js_adopt.c $(SRC_DIR)/js_console.c $(SRC_DIR)/js_dynscript.c $(SRC_DIR)/sri.c $(SRC_DIR)/sha2.c $(SRC_DIR)/js_blob.c $(SRC_DIR)/js_web.c $(BUILD_DIR)/js_web_data.c $(SRC_DIR)/js_doc_write.c $(SRC_DIR)/js_cssrule.c $(SRC_DIR)/js_reflect.c $(SRC_DIR)/js_url.c $(SRC_DIR)/js_text.c $(SRC_DIR)/text_codec.c $(SRC_DIR)/js_inner_text.c $(SRC_DIR)/js_range.c $(SRC_DIR)/js_collection.c $(SRC_DIR)/js_doc_all.c $(SRC_DIR)/js_event_model.c $(SRC_DIR)/js_event_target.c $(SRC_DIR)/js_idl.c $(SRC_DIR)/url_whatwg.c $(SRC_DIR)/js_custom_elements.c $(SRC_DIR)/js_native.c $(SRC_DIR)/js_intl.c $(SRC_DIR)/js_fetch.c $(SRC_DIR)/js_events.c $(SRC_DIR)/js_embed.c $(SRC_DIR)/video_scan.c $(SRC_DIR)/js_location.c $(SRC_DIR)/js_trusted.c $(SRC_DIR)/js_geom.c $(SRC_DIR)/web_storage.c $(SRC_DIR)/import_map.c $(SRC_DIR)/js_sandbox.c $(SRC_DIR)/dom.c \
	  $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(SRC_DIR)/url.c $(SRC_DIR)/freebug.c $(SRC_DIR)/css_chain.c \
	  $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c \
	  $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c \
	  $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c $(QJS_SRC) \
	  -o $(BUILD_DIR)/fuzz_js_dom $(HP_LIBS) $(JS_LIBS)
	mkdir -p $(BUILD_DIR)/corpus_jsdom
	./$(BUILD_DIR)/fuzz_js_dom -max_total_time=$(or $(FUZZ_TIME),60) -max_len=600 -len_control=0 -detect_leaks=0 \
	  -rss_limit_mb=4096 -timeout=20 $(BUILD_DIR)/corpus_jsdom $(FUZZ_DIR)/seeds/jsdom

# Coverage-guided fuzzing of the PNG decoder (clang + libFuzzer). Hostile image
# bytes through sniff + dimensions + decode + free must never crash/leak/UB.
fuzz-img: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(IMG_CFLAGS) $(CAIRO_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_image_decode.c $(SRC_DIR)/image_decode.c \
	  $(SRC_DIR)/svg_raster.c $(SRC_DIR)/data_url.c $(SRC_DIR)/svg_paint.c $(SRC_DIR)/svg_render.c $(SRC_DIR)/css_color.c $(SRC_DIR)/css_length.c \
	  -o $(BUILD_DIR)/fuzz_image_decode $(IMG_LIBS) $(CAIRO_LIBS) -lm
	./$(BUILD_DIR)/fuzz_image_decode -max_total_time=30 -rss_limit_mb=2048

# The parent's reader of a view against a hostile worker (spec/ipc_codec.md); seeds are real views.
VW_SRC = $(SRC_DIR)/render_doc.c $(SRC_DIR)/render_policy.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(SRC_DIR)/data_url.c $(PV_SRC) $(SRC_DIR)/pv_canvas.c $(SRC_DIR)/pv_links.c $(SRC_DIR)/pres_hints.c $(SRC_DIR)/sheet_cache.c $(SRC_DIR)/css_chain.c $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c $(SRC_DIR)/box_style.c $(SRC_DIR)/block_flow.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(SRC_DIR)/url.c $(SRC_DIR)/tab_wire.c $(SRC_DIR)/tab_view_in.c $(SRC_DIR)/tab_view_out.c $(SRC_DIR)/view_check.c
fuzz-vw: $(BUILD_DIR)/test_view_wire | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_view_wire.c $(sort $(VW_SRC)) $(PSL_OBJ) -o $(BUILD_DIR)/fuzz_view_wire $(HP_LIBS)
	@mkdir -p $(FUZZ_DIR)/corpus_vw $(BUILD_DIR)/seeds_vw
	FREEDOM_WIRE_SEEDS=$(BUILD_DIR)/seeds_vw ./$(BUILD_DIR)/test_view_wire >/dev/null 2>&1
	./$(BUILD_DIR)/fuzz_view_wire -max_total_time=$(or $(FUZZ_SECS),60) -rss_limit_mb=4096 -timeout=10 -max_len=65536 $(FUZZ_DIR)/corpus_vw $(BUILD_DIR)/seeds_vw

# Coverage-guided fuzzing of the display-list builder (clang + libFuzzer). Arbitrary
# bytes -> DOM -> pv_build must never crash/leak/UB: covers the UTF-8/Windows-1252
# transcoder, inline emphasis, list markers and the table-to-grid cell collection.
fuzz-pv: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
  $(FUZZ_DIR)/fuzz_page_view.c $(PV_SRC) $(SRC_DIR)/pv_canvas.c $(SRC_DIR)/pv_links.c $(SRC_DIR)/pres_hints.c $(SRC_DIR)/sheet_cache.c $(SRC_DIR)/css_chain.c $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c \
  $(SRC_DIR)/css_color.c \
  $(SRC_DIR)/box_style.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(SRC_DIR)/req_meta.c $(SRC_DIR)/request_policy.c $(BUILD_DIR)/psl_data.c \
  -o $(BUILD_DIR)/fuzz_page_view $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_page_view -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/in

fuzz-dom: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
  $(FUZZ_DIR)/fuzz_dom.c $(SRC_DIR)/dom.c $(SRC_DIR)/css_chain.c $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c \
  $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c \
  -o $(BUILD_DIR)/fuzz_dom $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_dom -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the PDF-export filename sanitizer (clang + libFuzzer).
# The page title is hostile remote content: arbitrary bytes -> pe_safe_basename /
# pe_build_path must never crash/leak/UB nor escape the output directory.
fuzz-pe: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_pdf_export.c $(SRC_DIR)/pdf_export.c \
	  -o $(BUILD_DIR)/fuzz_pdf_export
	./$(BUILD_DIR)/fuzz_pdf_export -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the download filename derivation (clang + libFuzzer).
# The URL and Content-Disposition are hostile; the derived name must never escape
# the download directory. Reuses pe_safe_basename (pdf_export.c).
fuzz-dl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_download.c $(SRC_DIR)/download.c $(SRC_DIR)/pdf_export.c \
	  -o $(BUILD_DIR)/fuzz_download
	./$(BUILD_DIR)/fuzz_download -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the author-CSS parser + cascade (clang + libFuzzer).
# A <style> block is hostile remote content: arbitrary bytes -> css_parse /
# css_resolve must never crash/leak/UB, never fetch (url()/@-rules dropped), and
# stay bounded. Reuses css_color for color tokens.
fuzz-css: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
  $(FUZZ_DIR)/fuzz_css.c $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c \
  -o $(BUILD_DIR)/fuzz_css $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_css -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/seeds/css

# Coverage-guided fuzzing of dom_debug (render-tree dump). Arbitrary bytes -> DOM ->
# pv_build -> rd_build (caps.css on) -> dd_format must never crash/leak/UB nor write
# past the caller's cap; the measure pass and the bounded pass must agree.
fuzz-dd: $(PSL_OBJ) | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_dom_debug.c $(SRC_DIR)/dom_debug.c $(SRC_DIR)/render_doc.c \
  $(SRC_DIR)/render_policy.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(SRC_DIR)/data_url.c $(PV_SRC) $(SRC_DIR)/pv_canvas.c $(SRC_DIR)/pv_links.c $(SRC_DIR)/pres_hints.c $(SRC_DIR)/sheet_cache.c $(SRC_DIR)/css_chain.c \
  $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c $(SRC_DIR)/box_style.c \
  $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(SRC_DIR)/url.c $(PSL_OBJ) \
	  -o $(BUILD_DIR)/fuzz_dom_debug $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_dom_debug -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/in

# Coverage-guided fuzzing of url_split (JS `location.*` read side) + the JS-navigation
# gate (ln_resolve). The page URL and the JS-requested target are hostile input:
# arbitrary bytes must never crash/leak/UB, every url_split span must stay in-bounds,
# and ln_resolve must never yield a non-https / non-local NAVIGATE target.
fuzz-url: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_url.c $(SRC_DIR)/url.c $(SRC_DIR)/link_nav.c \
	  -o $(BUILD_DIR)/fuzz_url
	./$(BUILD_DIR)/fuzz_url -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of data_url (clang + libFuzzer). A data: image src is
# hostile remote content: du_base64_payload's slicing and du_base64_decode's
# transform (the latter runs inside the confined worker, OP_DECODE_IMAGE_B64) must
# never crash/leak/UB, and every payload span must stay within the input.
# Coverage-guided fuzzing of svg_render (clang + libFuzzer). Inline <svg> markup is
# hostile remote content parsed on the TRUSTED side (like author CSS), so the pure
# parser is the whole security surface: it must never crash/leak/UB, never exceed a
# pool, and never hand the Cairo painter a span outside the pool it indexes.
fuzz-svg: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_svg_render.c $(SRC_DIR)/svg_render.c $(SRC_DIR)/css_color.c $(SRC_DIR)/css_length.c \
	  -o $(BUILD_DIR)/fuzz_svg_render -lm
	./$(BUILD_DIR)/fuzz_svg_render -max_total_time=30 -rss_limit_mb=2048

fuzz-du: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_data_url.c $(SRC_DIR)/data_url.c \
	  -o $(BUILD_DIR)/fuzz_data_url
	./$(BUILD_DIR)/fuzz_data_url -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the webfont lookahead scanner (clang + libFuzzer).
# Hostile CSS through wf_scan must never crash/leak/UB, must stay within
# WF_MAX_REFS with NUL-terminated fields, and must never perform I/O.
# data_url.c rides along: data: font URLs decode at scan time.
fuzz-wf: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_webfont.c $(SRC_DIR)/webfont.c $(SRC_DIR)/data_url.c \
	  -o $(BUILD_DIR)/fuzz_webfont
	./$(BUILD_DIR)/fuzz_webfont -max_total_time=60 -rss_limit_mb=2048

# Coverage-guided fuzzing of the prefetch lookahead scanner (clang + libFuzzer).
# The scanned HTML is hostile remote content read on the TRUSTED side: arbitrary
# bytes through pf_scan must never crash/leak/UB, must stay within PF_MAX_REFS
# and must never perform I/O.
fuzz-pf: $(BUILD_DIR)/psl_data.c | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_prefetch.c $(SRC_DIR)/prefetch.c $(SRC_DIR)/url.c $(SRC_DIR)/import_map.c $(SRC_DIR)/req_meta.c \
	  $(SRC_DIR)/request_policy.c $(BUILD_DIR)/psl_data.c \
	  -o $(BUILD_DIR)/fuzz_prefetch -lpthread
	./$(BUILD_DIR)/fuzz_prefetch -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the prefs codec (clang + libFuzzer). Bookmark titles
# were born in hostile remote pages and round-trip through parse/format and the
# generated bookmarks page: arbitrary bytes must never crash/leak/UB, the caps
# must hold, and every parsed state must re-serialize.
fuzz-prefs: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_prefs.c $(SRC_DIR)/prefs.c $(SRC_DIR)/idle_lock.c $(SRC_DIR)/zoom.c \
	  -o $(BUILD_DIR)/fuzz_prefs -lcrypto
	./$(BUILD_DIR)/fuzz_prefs -max_total_time=30 -rss_limit_mb=2048

# Bookmark files of other browsers, their codec and the tree under random edits (spec/bookmarks.md).
fuzz-bio: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_bookmark_io.c $(SRC_DIR)/bookmark_io.c $(SRC_DIR)/bookmarks.c $(SRC_DIR)/json_lite.c \
	  $(SRC_DIR)/bookmark_page.c $(SRC_DIR)/settings_page.c -o $(BUILD_DIR)/fuzz_bookmark_io -lm
	./$(BUILD_DIR)/fuzz_bookmark_io -dict=$(FUZZ_DIR)/bookmark_io.dict -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the console-log buffer (clang + libFuzzer). Hostile
# console output (arbitrary bytes, huge lines, unbounded volume) through push must
# never crash/leak/UB and must keep the count/per-entry/total caps fail-closed.
fuzz-fb: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_freebug.c $(SRC_DIR)/freebug.c \
	  -o $(BUILD_DIR)/fuzz_freebug
	./$(BUILD_DIR)/fuzz_freebug -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the TLS-impersonation IPC codec (clang + libFuzzer).
# A hostile helper (or a corrupt socketpair frame) is arbitrary bytes: ti_decode_req
# / ti_decode_resp must never crash/leak/UB, must keep every TI_MAX_* cap fail-closed
# and must never over-read the frame.
fuzz-ti: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_tls_impersonate.c $(SRC_DIR)/tls_impersonate.c \
	  -o $(BUILD_DIR)/fuzz_tls_impersonate
	./$(BUILD_DIR)/fuzz_tls_impersonate -max_total_time=30 -rss_limit_mb=2048

# Coverage-guided fuzzing of the HarfBuzz shaper (clang + libFuzzer). The shaped
# TEXT is hostile remote content: arbitrary bytes through tsh_shape must never
# crash/leak/UB, must keep the glyph cap fail-closed and must never write OOB.
# Fonts are local; fontconfig's one-time leaks are suppressed (tests/asan.supp).
fuzz-tsh: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(TSH_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_text_shape.c $(SRC_DIR)/text_shape.c \
	  -o $(BUILD_DIR)/fuzz_text_shape $(TSH_LIBS)
	LSAN_OPTIONS=suppressions=tests/asan.supp \
	  ./$(BUILD_DIR)/fuzz_text_shape -max_total_time=30 -rss_limit_mb=2048

# The webfont registry (spec/webfont.md, woff2 slice): a font file is hostile remote
# content parsed on the TRUSTED side. WOFF/WOFF2 containers and variable faces go
# through tsh_webfont_register, the weight/optical-size instancing and a shape. The
# seeds are the test fixtures behind the one selector byte the harness consumes.
fuzz-wfr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(TSH_CFLAGS) \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_webfont_register.c $(SRC_DIR)/text_shape.c \
	  -o $(BUILD_DIR)/fuzz_webfont_register $(TSH_LIBS)
	mkdir -p $(BUILD_DIR)/corpus-wfr
	for f in $(TEST_DIR)/fonts/*.woff*; do \
	  { printf '\000'; cat $$f; } > $(BUILD_DIR)/corpus-wfr/$$(basename $$f); done
	LSAN_OPTIONS=suppressions=tests/asan.supp \
	  ./$(BUILD_DIR)/fuzz_webfont_register -max_total_time=60 -max_len=8192 \
	  -rss_limit_mb=2048 $(BUILD_DIR)/corpus-wfr

# Identity config + CDN kind classifier (spec/identity.md): hostile queries / lines / URLs.
fuzz-idn: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_identity.c $(SRC_DIR)/identity.c $(SRC_DIR)/anti_fp.c $(SRC_DIR)/hostedit.c \
	  -o $(BUILD_DIR)/fuzz_identity -lm
	./$(BUILD_DIR)/fuzz_identity -max_total_time=30 -rss_limit_mb=2048

# CSS Nesting (spec/css_nest.md): hostile nested stylesheets; the output must stay within
# its bound and, flattened again, have no nesting left.
fuzz-cnest: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_css_nest.c $(SRC_DIR)/css_nest.c \
	  -o $(BUILD_DIR)/fuzz_css_nest
	./$(BUILD_DIR)/fuzz_css_nest -max_total_time=$(if $(T),$(T),60) -rss_limit_mb=2048

# CSS counters (spec/css_counter.md): hostile content / counter lists.
fuzz-tl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_table_layout.c $(SRC_DIR)/table_layout.c $(SRC_DIR)/pres_hints.c \
	  $(SRC_DIR)/css_color.c -lm \
	  -o $(BUILD_DIR)/fuzz_table_layout
	./$(BUILD_DIR)/fuzz_table_layout -max_total_time=30 -rss_limit_mb=2048

# Long data: URLs lifted out of a sheet (spec/data_refs.md): the oracle is a second pass.
fuzz-dr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_data_refs.c $(SRC_DIR)/data_refs.c -o $(BUILD_DIR)/fuzz_data_refs
	./$(BUILD_DIR)/fuzz_data_refs -max_total_time=30 -rss_limit_mb=2048

# @import prelude reader (spec/css_import.md): hostile sheet text; the oracle checks that
# no condition can smuggle a brace into the wrapper that gates an imported sheet.
fuzz-ci: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_css_import.c $(SRC_DIR)/css_import.c \
	  -o $(BUILD_DIR)/fuzz_css_import
	./$(BUILD_DIR)/fuzz_css_import -max_total_time=30 -rss_limit_mb=2048

fuzz-jsl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_json_lite.c $(SRC_DIR)/json_lite.c \
	  -o $(BUILD_DIR)/fuzz_json_lite -lm
	./$(BUILD_DIR)/fuzz_json_lite -max_total_time=30 -rss_limit_mb=2048

fuzz-wx: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_webext.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c \
	  -o $(BUILD_DIR)/fuzz_webext -lm
	@mkdir -p $(FUZZ_DIR)/corpus_wx
	./$(BUILD_DIR)/fuzz_webext -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_wx

fuzz-dnr: $(BUILD_DIR)/psl_data.c | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_dnr.c $(SRC_DIR)/dnr.c $(SRC_DIR)/header_ops.c $(SRC_DIR)/dnr_regex.c $(SRC_DIR)/dnr_redirect.c $(SRC_DIR)/json_lite.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(BUILD_DIR)/psl_data.c \
	  -o $(BUILD_DIR)/fuzz_dnr -lm
	@mkdir -p $(FUZZ_DIR)/corpus_dnr
	./$(BUILD_DIR)/fuzz_dnr -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_dnr

fuzz-wr: $(BUILD_DIR)/psl_data.c | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_web_request.c $(SRC_DIR)/web_request.c $(SRC_DIR)/header_ops.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c \
	  $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(BUILD_DIR)/psl_data.c $(SRC_DIR)/url.c -o $(BUILD_DIR)/fuzz_web_request -lm
	mkdir -p $(FUZZ_DIR)/corpus_wr
	@mkdir -p $(FUZZ_DIR)/corpus_wr
	./$(BUILD_DIR)/fuzz_web_request -max_total_time=30 $(FUZZ_DIR)/corpus_wr

fuzz-xj: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_inject.c $(SRC_DIR)/ext_inject.c $(SRC_DIR)/json_lite.c -o $(BUILD_DIR)/fuzz_ext_inject -lm
	mkdir -p $(FUZZ_DIR)/corpus_xj
	@mkdir -p $(FUZZ_DIR)/corpus_xj
	./$(BUILD_DIR)/fuzz_ext_inject -max_total_time=30 $(FUZZ_DIR)/corpus_xj

fuzz-xm: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_msg.c $(SRC_DIR)/ext_msg.c -o $(BUILD_DIR)/fuzz_ext_msg
	mkdir -p $(FUZZ_DIR)/corpus_xm
	@mkdir -p $(FUZZ_DIR)/corpus_xm
	./$(BUILD_DIR)/fuzz_ext_msg -max_total_time=30 $(FUZZ_DIR)/corpus_xm

fuzz-drx: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_dnr_regex.c $(SRC_DIR)/dnr_regex.c -o $(BUILD_DIR)/fuzz_dnr_regex
	mkdir -p $(FUZZ_DIR)/corpus_drx
	@mkdir -p $(FUZZ_DIR)/corpus_drx
	./$(BUILD_DIR)/fuzz_dnr_regex -max_total_time=30 -max_len=256 $(FUZZ_DIR)/corpus_drx

fuzz-xa: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_api.c $(SRC_DIR)/ext_api.c $(SRC_DIR)/ext_action.c $(SRC_DIR)/data_url.c $(SRC_DIR)/css_color.c $(SRC_DIR)/ext_menu.c $(SRC_DIR)/dnr_regex.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c $(SRC_DIR)/css_atrule.c \
	  -o $(BUILD_DIR)/fuzz_ext_api -lm
	mkdir -p $(FUZZ_DIR)/corpus_xa
	@mkdir -p $(FUZZ_DIR)/corpus_xa
	./$(BUILD_DIR)/fuzz_ext_api -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_xa

fuzz-tf: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_textfield.c $(SRC_DIR)/textfield.c -o $(BUILD_DIR)/fuzz_textfield
	./$(BUILD_DIR)/fuzz_textfield -max_total_time=30 -rss_limit_mb=2048

# Context menu items (spec/ext_menu.md): hostile calls; the tree, the image and the rows hold.
fuzz-xu: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_menu.c $(SRC_DIR)/ext_menu.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c $(SRC_DIR)/css_atrule.c \
	  -o $(BUILD_DIR)/fuzz_ext_menu -lm
	./$(BUILD_DIR)/fuzz_ext_menu -max_total_time=30 -rss_limit_mb=2048

# The toolbar button (spec/ext_action.md): hostile manifests and calls.
fuzz-xc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_action.c $(SRC_DIR)/ext_action.c $(SRC_DIR)/data_url.c $(SRC_DIR)/css_color.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c $(SRC_DIR)/css_atrule.c \
	  -o $(BUILD_DIR)/fuzz_ext_action -lm
	@mkdir -p $(FUZZ_DIR)/corpus_xc
	./$(BUILD_DIR)/fuzz_ext_action -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_xc

fuzz-xi: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_install.c $(SRC_DIR)/ext_install.c $(SRC_DIR)/zip_read.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c \
	  -o $(BUILD_DIR)/fuzz_ext_install -lz -lm
	mkdir -p $(FUZZ_DIR)/corpus_xi $(FUZZ_DIR)/corpus_zr
	@mkdir -p $(FUZZ_DIR)/corpus_zr
	./$(BUILD_DIR)/fuzz_ext_install -max_total_time=$(or $(FUZZ_SECS),30) -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_xi $(FUZZ_DIR)/corpus_zr

# The Chrome Web Store (spec/web_store.md): hostile page URLs and CRX3 headers.
fuzz-cws: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_web_store.c $(SRC_DIR)/web_store.c -o $(BUILD_DIR)/fuzz_web_store -lcrypto
	mkdir -p $(FUZZ_DIR)/corpus_cws
	./$(BUILD_DIR)/fuzz_web_store -max_total_time=$(or $(FUZZ_SECS),30) -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_cws

fuzz-zr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_zip_read.c $(SRC_DIR)/zip_read.c $(SRC_DIR)/webext.c $(SRC_DIR)/json_lite.c \
	  -o $(BUILD_DIR)/fuzz_zip_read -lz -lm
	@mkdir -p $(FUZZ_DIR)/corpus_zr
	./$(BUILD_DIR)/fuzz_zip_read -max_total_time=30 -rss_limit_mb=2048 $(FUZZ_DIR)/corpus_zr

fuzz-cnt: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_css_counter.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c \
	  -o $(BUILD_DIR)/fuzz_css_counter
	./$(BUILD_DIR)/fuzz_css_counter -max_total_time=30 -rss_limit_mb=2048

# HLS (spec/hls.md): hostile playlists, segment bodies and URLs; payload offsets in
# range, mirrors stay https on the segment's own site with its path intact.
fuzz-hls: $(PSL_OBJ) | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_hls.c $(SRC_DIR)/hls.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/req_meta.c $(PSL_OBJ) \
	  -o $(BUILD_DIR)/fuzz_hls
	./$(BUILD_DIR)/fuzz_hls -max_total_time=30 -rss_limit_mb=2048

# Positioned paint order (spec/compositor.md "Anidado"): hostile box trees, cycles
# included; a permutation, every box after its out-of-flow stacking contexts.
fuzz-bt: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_box_tree.c $(SRC_DIR)/box_tree.c $(SRC_DIR)/compositor.c $(SRC_DIR)/box_style.c \
	  $(SRC_DIR)/flex_layout.c $(SRC_DIR)/block_flow.c -lm -o $(BUILD_DIR)/fuzz_box_tree
	./$(BUILD_DIR)/fuzz_box_tree -max_total_time=30 -rss_limit_mb=2048

# Player bar (spec/video_controls.md): hostile playlist durations, rects, pointers and
# PTS; every output finite and in range.
fuzz-vcl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_video_controls.c $(SRC_DIR)/video_controls.c -lm \
	  -o $(BUILD_DIR)/fuzz_video_controls
	./$(BUILD_DIR)/fuzz_video_controls -max_total_time=30 -rss_limit_mb=2048

# Video pick (spec/video_pick.md) is pure selection over views already fuzzed by
# fuzz-pv; covered by its unit suite.

# Browser history (spec/browser.md 3c): hostile navigate/back/forward/pushState/
# commit/abort sequences; Stop must restore exactly the committed history.
fuzz-br: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_browser.c $(SRC_DIR)/browser.c $(SRC_DIR)/about_page.c $(SRC_DIR)/url.c \
	  -o $(BUILD_DIR)/fuzz_browser
	./$(BUILD_DIR)/fuzz_browser -max_total_time=30 -rss_limit_mb=2048

# <style> dedupe (spec/style_set.md): hostile texts; the mask must equal a naive quadratic oracle.
fuzz-sts: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_style_set.c $(SRC_DIR)/style_set.c \
	  -o $(BUILD_DIR)/fuzz_style_set
	./$(BUILD_DIR)/fuzz_style_set -max_total_time=30 -rss_limit_mb=2048

# Text selection (spec/text_select.md): hostile runs, ends and pieces; what is copied is checked
# against a second, byte-by-byte writer and a rebase must read the same text.
fuzz-txs: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_text_select.c $(SRC_DIR)/text_select.c \
	  -o $(BUILD_DIR)/fuzz_text_select
	./$(BUILD_DIR)/fuzz_text_select -max_total_time=30 -rss_limit_mb=2048

# Find in page (spec/find_text.md): hostile UTF-8 pieces x hostile query; the
# matches must stay inside their pieces and spans must tile them.
fuzz-ft: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_find_text.c $(SRC_DIR)/find_text.c \
	  -o $(BUILD_DIR)/fuzz_find_text
	./$(BUILD_DIR)/fuzz_find_text -max_total_time=30 -rss_limit_mb=2048

# Per-tab navigation tokens (spec/nav_token.md): random ref/unref/cancel/route sequences over a
# small pool must never leak, double free or route a result to a tab that does not own it.
fuzz-nt: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_nav_token.c $(SRC_DIR)/nav_token.c -o $(BUILD_DIR)/fuzz_nav_token
	./$(BUILD_DIR)/fuzz_nav_token -max_total_time=30 -rss_limit_mb=2048

# Group index (spec/group_index.md): every CSR grouping equals a naive reference (stable,
# complete, keys out of range excluded), for random keys and key counts.
fuzz-gi: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_group_index.c $(SRC_DIR)/group_index.c -o $(BUILD_DIR)/fuzz_group_index
	./$(BUILD_DIR)/fuzz_group_index -max_total_time=30 -rss_limit_mb=2048

# Inner scroll containers (spec/inner_scroll.md): offsets in range, table against a shadow list.
fuzz-isc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_inner_scroll.c $(SRC_DIR)/inner_scroll.c -o $(BUILD_DIR)/fuzz_inner_scroll -lm
	./$(BUILD_DIR)/fuzz_inner_scroll -max_total_time=30 -rss_limit_mb=2048

# Smooth scroll (spec/smooth_scroll.md): position always finite, between from and to,
# monotone within an animation, continuous across retargets, exact at the end.
fuzz-ss: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_smooth_scroll.c $(SRC_DIR)/smooth_scroll.c -o $(BUILD_DIR)/fuzz_smooth_scroll -lm
	./$(BUILD_DIR)/fuzz_smooth_scroll -max_total_time=30 -rss_limit_mb=2048

# Parked-document title (spec/doc_title.md): output always valid bounded UTF-8 with no
# controls or bidi overrides, never read past len.
# Script scroll requests (spec/scroll_req.md): a hostile record either decodes to a
# fully in-range request or is refused; srq_target is always finite and in [0, max].
fuzz-srq: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_scroll_req.c $(SRC_DIR)/scroll_req.c -o $(BUILD_DIR)/fuzz_scroll_req -lm
	./$(BUILD_DIR)/fuzz_scroll_req -max_total_time=$(or $(FUZZ_SECS),60) -rss_limit_mb=2048

# Indicated part (spec/anchor.md): hostile document x hostile fragment, plus the
# file:// location split. FUZZ_SECS overrides the 60 s budget.
fuzz-anc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_anchor.c $(SRC_DIR)/anchor.c $(SRC_DIR)/js_geom.c $(SRC_DIR)/url.c $(SRC_DIR)/dom.c $(SRC_DIR)/css_chain.c $(CSS_SRC) $(SRC_DIR)/css_text.c $(SRC_DIR)/css_box.c $(SRC_DIR)/css_gradient.c $(SRC_DIR)/css_mask.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_vars.c $(SRC_DIR)/css_atrule.c $(SRC_DIR)/css_mq.c $(SRC_DIR)/flex_layout.c $(SRC_DIR)/css_length.c $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c \
	  $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c \
	  -o $(BUILD_DIR)/fuzz_anchor $(HP_LIBS)
	mkdir -p $(BUILD_DIR)/corpus_anc
	./$(BUILD_DIR)/fuzz_anchor -max_total_time=$(or $(FUZZ_SECS),60) -rss_limit_mb=2048 $(BUILD_DIR)/corpus_anc

fuzz-dt: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_doc_title.c $(SRC_DIR)/doc_title.c -o $(BUILD_DIR)/fuzz_doc_title
	mkdir -p $(BUILD_DIR)/corpus_dt
	./$(BUILD_DIR)/fuzz_doc_title -max_total_time=30 -rss_limit_mb=2048 $(BUILD_DIR)/corpus_dt $(FUZZ_DIR)/seeds/dt

# Box hit-test (spec/box_hit.md): the pick is always a containing box of minimal area (oracle).
fuzz-bh: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_box_hit.c $(SRC_DIR)/box_hit.c -o $(BUILD_DIR)/fuzz_box_hit
	./$(BUILD_DIR)/fuzz_box_hit -max_total_time=60 -rss_limit_mb=2048

# elementsFromPoint (spec/hit_stack.md): every containing target, no duplicate, child over parent.
fuzz-hs: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_hit_stack.c $(SRC_DIR)/hit_stack.c -o $(BUILD_DIR)/fuzz_hit_stack
	./$(BUILD_DIR)/fuzz_hit_stack -max_total_time=60 -rss_limit_mb=2048

# clip-path shapes (spec/clip_shape.md): hostile text; every point held is inside the shape's own bounds.
fuzz-csh: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_clip_shape.c $(patsubst $(BUILD_DIR)/%.o,$(SRC_DIR)/%.c,$(CSH_DEPS)) $(HP_LIBS) -lm -o $(BUILD_DIR)/fuzz_clip_shape
	./$(BUILD_DIR)/fuzz_clip_shape -max_total_time=60 -rss_limit_mb=2048

# hit parity: real clicks and elementFromPoint in the real window against Firefox (spec/hit_parity.md).
hitparity: $(BUILD_DIR)/freedom
	python3 tools/hitparity.py $(if $(V),-v) $(if $(PAGES),$(PAGES),$(wildcard tests/hit/pages/*.html))

# Canvas 2D (spec/canvas2d.md): hostile op sequences; put/get readback oracle.
fuzz-c2d: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(CAIRO_CFLAGS) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_canvas2d.c $(SRC_DIR)/canvas2d.c $(SRC_DIR)/css_values.c $(SRC_DIR)/css_length.c \
	  $(SRC_DIR)/css_counter.c $(SRC_DIR)/css_nest.c $(SRC_DIR)/css_select.c $(SRC_DIR)/css_has.c $(SRC_DIR)/css_index.c $(SRC_DIR)/css_color.c \
	  -o $(BUILD_DIR)/fuzz_canvas2d $(CAIRO_LIBS) $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_canvas2d -max_total_time=120 -rss_limit_mb=2048 -timeout=5

# Media container metadata (spec/media_probe.md): bounded results, no over-read.
fuzz-mpr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_media_probe.c $(SRC_DIR)/media_probe.c $(SRC_DIR)/media_probe_audio.c -o $(BUILD_DIR)/fuzz_media_probe -lm
	@mkdir -p fuzz/corpus_mpr
	./$(BUILD_DIR)/fuzz_media_probe -max_total_time=120 -rss_limit_mb=2048 fuzz/corpus_mpr

# Video frame wire (spec/media_frames.md): hostile replies never pass mf_read.
fuzz-mf: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_media_frames.c $(SRC_DIR)/media_frames.c $(SRC_DIR)/media_pcm.c -o $(BUILD_DIR)/fuzz_media_frames
	@mkdir -p fuzz/corpus_mf
	./$(BUILD_DIR)/fuzz_media_frames -max_total_time=120 -rss_limit_mb=2048 fuzz/corpus_mf

# Decoded frame to wire bytes (spec/media_convert.md): canary oracle (libswscale is not instrumented).
# Request metadata (spec/req_meta.md): Referer/Origin/site over hostile URLs (oracle).
# Web Audio engine (spec/web_audio.md): any sequence of calls a page can make.
fuzz-wau: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -I$(SRC_DIR) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_web_audio.c $(SRC_DIR)/web_audio.c $(SRC_DIR)/wa_param.c $(SRC_DIR)/wa_nodes.c $(SRC_DIR)/wa_conv.c \
	  $(SRC_DIR)/wa_dsp.c -lm -o $(BUILD_DIR)/fuzz_web_audio
	mkdir -p $(BUILD_DIR)/corpus_wau
	./$(BUILD_DIR)/fuzz_web_audio -max_total_time=60 -max_len=2048 -rss_limit_mb=4096 $(BUILD_DIR)/corpus_wau

fuzz-csp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_csp.c $(SRC_DIR)/csp.c -o $(BUILD_DIR)/fuzz_csp
	mkdir -p $(BUILD_DIR)/corpus_csp
	./$(BUILD_DIR)/fuzz_csp -max_total_time=60 -max_len=512 -dict=$(FUZZ_DIR)/csp.dict $(BUILD_DIR)/corpus_csp

fuzz-frp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_frame_policy.c $(SRC_DIR)/frame_policy.c $(SRC_DIR)/csp_match.c $(SRC_DIR)/sri.c $(SRC_DIR)/sha2.c -o $(BUILD_DIR)/fuzz_frame_policy
	mkdir -p $(BUILD_DIR)/corpus_frp
	./$(BUILD_DIR)/fuzz_frame_policy -max_total_time=60 -max_len=512 -rss_limit_mb=2048 -dict=$(FUZZ_DIR)/csp.dict $(BUILD_DIR)/corpus_frp

fuzz-rsg: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_resource_gate.c $(SRC_DIR)/resource_gate.c $(SRC_DIR)/cookie.c $(SRC_DIR)/req_meta.c $(SRC_DIR)/request_policy.c $(BUILD_DIR)/psl_data.c $(SRC_DIR)/url.c -o $(BUILD_DIR)/fuzz_resource_gate
	./$(BUILD_DIR)/fuzz_resource_gate -max_total_time=60 -max_len=512 -rss_limit_mb=2048 -dict=$(FUZZ_DIR)/resource_gate.dict

fuzz-ucl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_url_clean.c $(SRC_DIR)/url_clean.c -o $(BUILD_DIR)/fuzz_url_clean
	./$(BUILD_DIR)/fuzz_url_clean -max_total_time=60 -max_len=256 -rss_limit_mb=2048 -dict=$(FUZZ_DIR)/url_clean.dict

fuzz-sri: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_sri.c $(SRC_DIR)/sri.c $(SRC_DIR)/sha2.c -o $(BUILD_DIR)/fuzz_sri
	./$(BUILD_DIR)/fuzz_sri -max_total_time=60 -max_len=512 -rss_limit_mb=2048

fuzz-rqm: $(BUILD_DIR)/psl_data.c | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_req_meta.c $(SRC_DIR)/req_meta.c $(SRC_DIR)/csp_request.c $(SRC_DIR)/csp_match.c $(SRC_DIR)/sri.c $(SRC_DIR)/sha2.c $(SRC_DIR)/request_policy.c $(SRC_DIR)/url.c \
	  $(BUILD_DIR)/psl_data.c -o $(BUILD_DIR)/fuzz_req_meta
	mkdir -p $(BUILD_DIR)/corpus_rqm
	./$(BUILD_DIR)/fuzz_req_meta -max_total_time=60 -rss_limit_mb=2048 $(BUILD_DIR)/corpus_rqm $(FUZZ_DIR)/seeds/rqm

fuzz-bbc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_blur_cache.c $(SRC_DIR)/blur_cache.c $(SRC_DIR)/box_blur.c -o $(BUILD_DIR)/fuzz_blur_cache -lm
	./$(BUILD_DIR)/fuzz_blur_cache -max_total_time=60 -rss_limit_mb=2048

fuzz-tcd: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_text_codec.c $(SRC_DIR)/text_codec.c -o $(BUILD_DIR)/fuzz_text_codec
	./$(BUILD_DIR)/fuzz_text_codec -max_total_time=60 -rss_limit_mb=2048

fuzz-uw: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(LEXBOR_CFLAGS) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_url_whatwg.c $(SRC_DIR)/url_whatwg.c -o $(BUILD_DIR)/fuzz_url_whatwg $(HP_LIBS)
	./$(BUILD_DIR)/fuzz_url_whatwg -max_total_time=60 -rss_limit_mb=2048

fuzz-mcv: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude $(AV_CFLAGS) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_media_convert.c $(SRC_DIR)/media_convert.c -o $(BUILD_DIR)/fuzz_media_convert $(AV_LIBS) -lm
	./$(BUILD_DIR)/fuzz_media_convert -max_total_time=60 -rss_limit_mb=2048

# Decoded-image memo (spec/img_memo.md): bounds and single free.
fuzz-imc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_img_memo.c $(SRC_DIR)/img_memo.c -o $(BUILD_DIR)/fuzz_img_memo
	./$(BUILD_DIR)/fuzz_img_memo -max_total_time=60 -rss_limit_mb=2048

# Link preview (spec/link_preview.md): no hostile byte reaches the status strip unescaped,
# the text stays bounded, and the preview agrees with the click (ln_resolve).
fuzz-lp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_link_preview.c $(SRC_DIR)/link_preview.c $(SRC_DIR)/link_nav.c $(SRC_DIR)/url.c \
	  -o $(BUILD_DIR)/fuzz_link_preview
	./$(BUILD_DIR)/fuzz_link_preview -max_total_time=30 -rss_limit_mb=2048

# Install panel, add-on requests and loading state (spec/ext_prompt.md, spec/load_status.md): rows and
# buttons inside the panel, nothing dropped without saying so, no control byte or bidi mark shown.
fuzz-xpr: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_ext_prompt.c $(SRC_DIR)/ext_prompt.c $(SRC_DIR)/addon_api.c $(SRC_DIR)/load_status.c $(SRC_DIR)/ext_pin.c \
	  -o $(BUILD_DIR)/fuzz_ext_prompt -lm
	./$(BUILD_DIR)/fuzz_ext_prompt -max_total_time=30 -rss_limit_mb=2048

# A stapled OCSP answer (spec/cert_status.md).
fuzz-cst: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_cert_status.c $(SRC_DIR)/cert_status.c $(SRC_DIR)/cert_log.c $(SRC_DIR)/cert_log_known.c \
	  -o $(BUILD_DIR)/fuzz_cert_status -lssl -lcrypto
	./$(BUILD_DIR)/fuzz_cert_status -max_total_time=60 -rss_limit_mb=2048 -max_len=2048

# The sealed site lists (spec/site_lists.md): any bytes parse whole or not at all, and round-trip.
fuzz-slt: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_site_lists.c $(SRC_DIR)/site_lists.c $(SRC_DIR)/hostblock.c $(SRC_DIR)/hostedit.c \
	  $(SRC_DIR)/profile.c $(SRC_DIR)/prefs.c $(SRC_DIR)/idle_lock.c $(SRC_DIR)/zoom.c $(SRC_DIR)/disk_store.c $(SRC_DIR)/local_store.c \
	  -o $(BUILD_DIR)/fuzz_site_lists -lcrypto -lm
	./$(BUILD_DIR)/fuzz_site_lists -max_total_time=45 -rss_limit_mb=2048

# Receipts of public logs (spec/cert_log.md): hostile receipts inside a certificate.
fuzz-clg: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_cert_log.c $(SRC_DIR)/cert_log.c $(SRC_DIR)/cert_log_known.c -o $(BUILD_DIR)/fuzz_cert_log -lcrypto
	./$(BUILD_DIR)/fuzz_cert_log -max_total_time=60 -rss_limit_mb=2048 -max_len=2048

# Cookies (spec/cookie.md): hostile Set-Cookie, document.cookie and jar lines.
fuzz-ck: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_cookie.c $(SRC_DIR)/cookie.c $(SRC_DIR)/request_policy.c $(BUILD_DIR)/psl_data.c $(SRC_DIR)/url.c \
	  -o $(BUILD_DIR)/fuzz_cookie -lm
	./$(BUILD_DIR)/fuzz_cookie -max_total_time=30 -rss_limit_mb=2048 -max_len=600

# Site identity panel (spec/site_panel.md): hostile URL/group text never reaches the painter
# unsanitized, the panel never claims post-quantum without a PQ identity, geometry stays finite.
fuzz-sp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_site_panel.c $(SRC_DIR)/site_panel.c $(SRC_DIR)/chrome_layout.c \
	  -o $(BUILD_DIR)/fuzz_site_panel -lm
	./$(BUILD_DIR)/fuzz_site_panel -max_total_time=30 -rss_limit_mb=2048

# about:preferences layout, hit test and focus order, and internal page names (spec/settings_page.md,
# spec/about_page.md): hostile text, width, scroll and pointer.
fuzz-stp: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_settings_page.c $(SRC_DIR)/settings_page.c $(SRC_DIR)/about_page.c \
	  -o $(BUILD_DIR)/fuzz_settings_page -lm
	./$(BUILD_DIR)/fuzz_settings_page -max_total_time=30 -rss_limit_mb=2048

# Application menu geometry (spec/app_menu.md): hostile window sizes and pointers.
fuzz-sm: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_select_menu.c $(SRC_DIR)/select_menu.c \
	  -o $(BUILD_DIR)/fuzz_select_menu -lm
	./$(BUILD_DIR)/fuzz_select_menu -max_total_time=30 -rss_limit_mb=2048

# Text of a canvas (spec/canvas_text.md 5).
fuzz-cvt: | $(BUILD_DIR)
	clang $(STD) -D_GNU_SOURCE -g -O1 -Iinclude $(TSH_CFLAGS) -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_canvas_text.c $(SRC_DIR)/canvas_text.c $(SRC_DIR)/canvas_text_wire.c \
	  -o $(BUILD_DIR)/fuzz_canvas_text $(TSH_LIBS) -lm -lpthread
	LSAN_OPTIONS=suppressions=tests/asan.supp ./$(BUILD_DIR)/fuzz_canvas_text -max_total_time=30 -rss_limit_mb=2048

# CSS animations and transitions (spec/motion.md 6).
fuzz-mo: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_motion.c $(SRC_DIR)/motion.c $(SRC_DIR)/css_motion.c \
	  -o $(BUILD_DIR)/fuzz_motion -lm
	./$(BUILD_DIR)/fuzz_motion -max_total_time=30 -rss_limit_mb=2048

fuzz-fpk: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_file_picker.c $(SRC_DIR)/file_picker.c \
	  -o $(BUILD_DIR)/fuzz_file_picker -lm
	./$(BUILD_DIR)/fuzz_file_picker -max_total_time=30 -rss_limit_mb=2048

fuzz-am: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_app_menu.c $(SRC_DIR)/app_menu.c \
	  -o $(BUILD_DIR)/fuzz_app_menu -lm
	./$(BUILD_DIR)/fuzz_app_menu -max_total_time=30 -rss_limit_mb=2048

# Browser chrome geometry + identity badge (spec/chrome_layout.md): hostile URL and
# geometry. The only green badge (PQ) needs known transport, https, no downgrade.
fuzz-chl: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_chrome_layout.c $(SRC_DIR)/chrome_layout.c \
	  -o $(BUILD_DIR)/fuzz_chrome_layout
	./$(BUILD_DIR)/fuzz_chrome_layout -max_total_time=30 -rss_limit_mb=2048

# Private-network guard (spec/net_guard.md): hostile host / address text, with libc's
# inet_pton as a differential oracle. A public page must never reach a private peer.
fuzz-ng: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_net_guard.c $(SRC_DIR)/net_guard.c \
	  -o $(BUILD_DIR)/fuzz_net_guard
	./$(BUILD_DIR)/fuzz_net_guard -max_total_time=30 -rss_limit_mb=2048

# Case mapping + small-caps split (spec/text_case.md): runs on page text in the
# painter. Must preserve length and cover the text, never crash/UB.
fuzz-tc: | $(BUILD_DIR)
	clang $(STD) -g -O1 -Iinclude \
	  -fsanitize=fuzzer,address,undefined -fno-omit-frame-pointer \
	  $(FUZZ_DIR)/fuzz_text_case.c $(SRC_DIR)/text_case.c \
	  -o $(BUILD_DIR)/fuzz_text_case
	./$(BUILD_DIR)/fuzz_text_case -max_total_time=30 -rss_limit_mb=2048

# ====================================================================== #
#  Developer / packaging targets centralised from the old *.sh scripts.  #
#  Single source of truth: these reuse the canonical source/object lists #
#  defined above, so a new module added to the build is picked up here    #
#  automatically. The standalone scripts (fuzz.sh, build_deb.sh, ...) now #
#  delegate to these targets instead of carrying a hand-maintained copy   #
#  of the build (which is how fuzz.sh silently went stale).               #
# ====================================================================== #

# System build dependencies + a source build of Lexbor (Debian/Ubuntu). Centralises
# the dependency half of install.sh. NOTE: install.sh's source-mutating `sed`
# patches (OpenSSL<3.3 / CI host workarounds) are deliberately NOT here -- a build
# target must never rewrite tracked sources. Run them only on the hosts that need
# them, from install.sh.
deps:
	sudo apt-get update -y
	sudo apt-get install -y build-essential cmake libcairo2-dev libwayland-dev \
	  wayland-protocols libxkbcommon-dev libcurl4-openssl-dev libssl-dev fontconfig \
	  libfreetype6-dev libharfbuzz-dev libcmocka-dev libpng-dev libwayland-bin git
	@if [ ! -d /usr/local/include/lexbor ]; then \
	  echo "[*] building Lexbor from source..."; \
	  d=$$(mktemp -d); git clone --depth 1 https://github.com/lexbor/lexbor.git $$d/lexbor; \
	  cmake -S $$d/lexbor -B $$d/lexbor -DLEXBOR_BUILD_SEPARATELY=OFF; \
	  $(MAKE) -C $$d/lexbor -j$$(nproc); sudo $(MAKE) -C $$d/lexbor install; sudo ldconfig; \
	  rm -rf $$d; \
	else echo "[+] Lexbor already installed"; fi

# Run the GUI browser, optionally on a URL: `make run URL=https://example.com`.
# Centralises run_freedom.sh (minus its nested-weston launch, which is only for a
# headless CI box; in a real Wayland session the binary runs directly).
run: $(BUILD_DIR)/freedom
	./$(BUILD_DIR)/freedom $(URL)

# Run inside an X11 session (KDE/X11, etc.): the browser stays a pure Wayland client
# (never an X11 one, CLAUDE.md §4) inside a nested weston drawn as one X11 window.
# kiosk-shell fills that window with the browser; pixman avoids NVIDIA GBM issues.
# Caveat: the nested window is still an X11 client, so other X11 apps on the same
# display can observe its input -- for full isolation use a Wayland session.
# `make run-x11 [URL=...] [X11_W=1400 X11_H=900]`.
X11_W ?= 1400
X11_H ?= 900
X11_SOCK := freedom-x11-$(shell echo $$PPID)
run-x11: $(BUILD_DIR)/freedom
	@[ -n "$$DISPLAY" ] || { echo "run-x11: DISPLAY is not set"; exit 1; }
	@command -v weston >/dev/null || { echo "run-x11: install weston (sudo apt install weston)"; exit 1; }
	@weston --backend=x11-backend.so --renderer=pixman --shell=kiosk-shell.so \
	  --width=$(X11_W) --height=$(X11_H) --socket=$(X11_SOCK) --no-config >/dev/null 2>&1 & \
	wp=$$!; trap 'kill $$wp 2>/dev/null' EXIT INT TERM; \
	for i in $$(seq 100); do [ -S "$$XDG_RUNTIME_DIR/$(X11_SOCK)" ] && break; sleep 0.05; done; \
	[ -S "$$XDG_RUNTIME_DIR/$(X11_SOCK)" ] || { echo "run-x11: weston did not start"; exit 1; }; \
	WAYLAND_DISPLAY=$(X11_SOCK) ./$(BUILD_DIR)/freedom $(URL)

# AFL++ coverage-guided fuzzing of the full headless pipeline. Replaces fuzz.sh,
# whose hand-copied object list drifted out of date: this rebuilds the canonical
# `freedom` target with the AFL compiler, so the source list can never diverge.
# Requires afl++ (`sudo apt install afl++`).
#
# CLASSIC instrumentation (not the default LLVM-PCGUARD): PCGUARD emits sancov
# trace-pc-guard module constructors in comdat sections that the GNU bfd linker
# discards while .init_array still references them ("defined in discarded section"),
# which only ld.lld/ld.gold resolve cleanly -- neither ships on a stock Debian/Kali
# host here. CLASSIC uses afl's own edge trampolines, so the link succeeds with the
# default linker. The target-specific vars below are inherited by the freedom
# prerequisite's recipe (same mechanism as the CC override).
fuzz-afl: CC := afl-clang-fast
fuzz-afl: export AFL_LLVM_INSTRUMENT := CLASSIC
fuzz-afl: clean $(BUILD_DIR)/freedom
	mkdir -p $(FUZZ_DIR)/in $(FUZZ_DIR)/out
	[ -e $(FUZZ_DIR)/in/seed.html ] || echo '<html><body><p>seed</p></body></html>' > $(FUZZ_DIR)/in/seed.html
	afl-fuzz -i $(FUZZ_DIR)/in -o $(FUZZ_DIR)/out -- ./$(BUILD_DIR)/freedom --headless 	$(CC) $(CFLAGS) -isystem $(QJS_DIR) -c $< $(DEPFLAGS) -o $@

# Build the Debian .deb, then restore build/ ownership: debuild runs under
# fakeroot/sudo and leaves build/ root-owned, which then blocks an ordinary `make`.
# Centralises build_deb.sh.
deb:
	rm -fr debian/*.ex debian/*.EX debian/freedom.doc-base*
	$(MAKE) clean
	chmod +x debian/rules
	# Output .changes, .buildinfo and .deb to build/ instead of ../
	# (avoids root-owned artifacts left by a previous fakeroot build).
	debuild -us -uc -b -d \
	  --changes-file=build/freedom_0.0.3-1_amd64.changes \
	  --buildinfo-file=build/freedom_0.0.3-1_amd64.buildinfo
	@echo "[*] restoring build/ ownership after the fakeroot build"
	-sudo chown -R $$(id -u):$$(id -g) $(BUILD_DIR)
	@echo "[+] package built: build/freedom_0.0.3-1_amd64.deb"

# Build and run the Zero-Trust Docker image (Xvfb+weston+noVNC on :8080). Centralises
# docker_run.sh; the in-container entrypoint stays in docker-entrypoint.sh (it is the
# image's ENTRYPOINT, run inside the container, not a host build command).
docker:
	sudo docker build -t freedom-browser .
	sudo docker run -it --rm --name freedom-test -p 8080:8080 \
	  --cap-drop=ALL --security-opt no-new-privileges:true --memory=2g freedom-browser

# --- UI demo (Hito 4): Wayland + Cairo. Visual test, not part of `make test`. ---
# Generated xdg-shell glue (relaxed flags: generated code is not ours to harden).
$(BUILD_DIR)/xdg-shell-client-protocol.h: $(XDG_XML) | $(BUILD_DIR)
	$(WL_SCANNER) client-header $< $@

$(BUILD_DIR)/xdg-shell-protocol.c: $(XDG_XML) | $(BUILD_DIR)
	$(WL_SCANNER) private-code $< $@

$(BUILD_DIR)/xdg-decoration-client-protocol.h: $(DECO_XML) | $(BUILD_DIR)
	$(WL_SCANNER) client-header $< $@

$(BUILD_DIR)/xdg-decoration-protocol.c: $(DECO_XML) | $(BUILD_DIR)
	$(WL_SCANNER) private-code $< $@

# View flags: hardened + warnings, but not -Werror (generated headers/code). Our
# gui/*.c is still expected to be warning-clean.
VIEW_CFLAGS = $(STD) -Wall -Wextra $(HARDEN) $(OPT) -Iinclude -I$(BUILD_DIR) \
              $(WL_CFLAGS) $(LEXBOR_CFLAGS)

view: $(BUILD_DIR)/freedom-view
	@echo "Built $<. On a Wayland session run:  $< <file.html>"

$(BUILD_DIR)/freedom-view: $(GUI_DIR)/freedom_view.c $(GUI_DIR)/ui_render.c \
                           $(SRC_DIR)/ui_layout.c $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c \
                           $(BUILD_DIR)/xdg-shell-protocol.c \
                           $(BUILD_DIR)/xdg-shell-client-protocol.h \
                           $(BUILD_DIR)/xdg-decoration-protocol.c \
                           $(BUILD_DIR)/xdg-decoration-client-protocol.h | $(BUILD_DIR)
	$(CC) $(VIEW_CFLAGS) \
	  $(GUI_DIR)/freedom_view.c $(GUI_DIR)/ui_render.c $(SRC_DIR)/ui_layout.c \
	  $(SRC_DIR)/html_parse.c $(SRC_DIR)/csp.c $(BUILD_DIR)/xdg-shell-protocol.c \
	  $(BUILD_DIR)/xdg-decoration-protocol.c \
	  -o $@ $(LDHARDEN) $(WL_LIBS) $(HP_LIBS)

# ---------------------------------------------------------------------------
# Render parity harness (spec/parity.md)
#
# `make parity`      measures structural divergence from Firefox over a corpus of
#                    real, self-contained pages. Lower is better; 0 = identical.
# `make parity-update` freezes the current numbers as the baseline.
# `make layout-diff` proves a change is byte-identical by default, by diffing
#                    --dump-layout over every examples/ page against a frozen
#                    baseline. Zero diff is the gate every layout change must pass.
# `make layout-update` re-freezes that baseline (only with a justified diff).
#
# The corpus is checked in with every stylesheet inlined, so measuring NEVER
# touches the network: the numbers are reproducible and nothing phones home.
# Parity is measured through the GUI's OWN capability derivation (--as-host over the
# corpus allow.conf, tests/parity/hosts): a host on allow.conf gets author CSS + images, which
# is exactly what the doctrine turns on for a trusted host. One source of truth -- the
# harness no longer hand-picks flags the browser would not pick; the browser's DEFAULTS stay
# Privacy by Default.
#
# Two Firefox headless traps, both of which fail SILENTLY with exit status 0 and
# no output file, so neither is detectable without checking for the PNG itself:
#   - --screenshot must be given an ABSOLUTE path (hence $(CURDIR)/...).
#   - a profile directory shared with a still-running instance makes the new
#     process attach to the old one and skip the shot, so each page gets a fresh
#     -profile plus --no-remote.
# ---------------------------------------------------------------------------
PARITY_DIR   := tests/parity
PARITY_BIN   ?= ./$(BUILD_DIR)/freedom
# Freedom as the GUI would render a trusted (allow.conf) host, with the corpus lists.
FREEDOM_AS_TRUSTED = FREEDOM_JS=off FREEDOM_HOSTS_DIR=$(CURDIR)/$(PARITY_DIR)/hosts $(PARITY_BIN) --as-host=corpus.test
# `make parity PAGES="slashdot site-github"` scores just those pages (name without the
# directory or .html), for the measure-fix-measure loop on one page.
PARITY_PAGES := $(if $(PAGES),$(addprefix $(PARITY_DIR)/pages/,$(addsuffix .html,$(PAGES))),$(sort $(wildcard $(PARITY_DIR)/pages/*.html)))
PARITY_OUT   := $(BUILD_DIR)/parity
LAYOUT_PAGES := $(sort $(wildcard examples/*.html))
LAYOUT_OUT   := $(BUILD_DIR)/layout
# Both sides render the full page at the same width, and each reports its own
# natural height -- that height difference is the single highest-signal number the
# harness produces, so it must NOT be constrained. Passing --window-size a WIDTH
# ONLY is what makes Firefox emit a full-page shot; adding a height instead clamps
# it to that viewport and makes the ratio 1.0 by construction, measuring nothing.
# 1000px matches Freedom's --download-png canvas.
#
# Firefox's width-only full-page screenshot is still unreliable for very tall pages
# (it truncated the jkanime corpus page at ~2400px of a real 2680px). So H_FF -- the
# reference height that drives h_ratio -- comes from Firefox's real
# document.scrollHeight, probed per page by tools/ffgeom.py height-probe/height (a
# JS-enabled profile: the probe itself is JS, the page's own scripts are stripped).
# pngdiff receives it as its 4th argument; on probe failure it falls back to the
# screenshot height, which is the small-corpus behaviour and unchanged.
PARITY_WIDTH := 1000
# The window HEIGHT is part of the document, not window dressing: Freedom resolves
# vh against the normalized 1080 desktop (anti-fp doctrine), so a Firefox window of
# the default ~768 made every `height:100vh` page (old.reddit, exploit.in) score the
# policy instead of the layout -- the same trap as running Firefox with JS on.
# `firefox --screenshot` cannot take it (a height clamps the bitmap to the viewport),
# so the profile screenshot goes through tools/ffshot.py: geckodriver with an exact
# 1000x1080 viewport and a full-page capture, the same vh as Freedom's.
PARITY_VIEW_H := 1080
PARITY_WINDOW := $(PARITY_WIDTH),$(PARITY_VIEW_H)

$(BUILD_DIR)/pngdiff: tools/pngdiff.c | $(BUILD_DIR)
	$(CC) $(STD) -Wall -Wextra -Werror $(OPT) -o $@ $< $(PNG_CFLAGS) $(PNG_LIBS) -lm

# `make parity` -- score every corpus page against Firefox. The score is the render
# engine's objective function, so what it MEASURES has to be the same document on both
# sides.
#
# Firefox runs with JAVASCRIPT DISABLED, because Freedom renders with JS off by default
# (Privacy by Default) and a scripted page is otherwise not one document but two. The
# measured case that forced this: Wikipedia's navboxes carry `class="mw-collapsed"` and
# `<html class="client-nojs">`, and MediaWiki's script swaps that to `client-js`, at
# which point the stylesheet's `.client-js .mw-collapsed tr:not(:first-child)
# {display:none}` folds ~3200px of browser-timeline lists away. Firefox ran that script
# and Freedom did not, so the h_ratio was reading a policy difference as a layout bug --
# and "fixing" it would have meant making the engine wrong.
#
# It also runs with NO NETWORK (a dead proxy, which leaves file:// and data: intact),
# for the same reason: Freedom blocks third-party subresources by default, so a
# reference that fetches a CDN is again grading policy rather than layout. Measured
# on jkanime, this also CORRECTED the roadmap: its gap had been written off as "the
# images Firefox loads and we block", but Firefox renders it 2398px offline against
# 2680px online -- the images were worth 282px of a ~7000px difference, and the rest
# is a real engine gap in the tile grid.
#
# `make geom` deliberately does NOT do either: its probe IS a script, and it measures
# one selector's rects rather than a whole-page bitmap.
parity: $(BUILD_DIR)/freedom $(BUILD_DIR)/pngdiff
	@command -v firefox >/dev/null 2>&1 || { \
	  echo "parity: firefox not found -- the reference renderer is required"; exit 1; }
	@mkdir -p $(PARITY_OUT)/ffprof
	@printf '%-18s %7s %7s %8s %8s %8s %8s\n' PAGE H_FD H_FF RATIO COL_MAE ROW_MAE SCORE
	@printf -- '---------------------------------------------------------------------\n'
	@: > $(PARITY_OUT)/current.tsv
	@for f in $(PARITY_PAGES); do \
	  name=$$(basename $$f .html); \
	  h=$$($(FREEDOM_AS_TRUSTED) \
	        --download-png=$(PARITY_OUT)/$$name.fd.png "$$f" 2>/dev/null \
	      | sed -n 's/^Saved PNG (\([0-9]*\) px).*/\1/p'); \
	  if [ -z "$$h" ]; then echo "$$name: freedom produced no PNG"; continue; fi; \
	  rm -f $(PARITY_OUT)/$$name.ff.png; \
	  python3 tools/ffshot.py "$$f" "$(CURDIR)/$(PARITY_OUT)/$$name.ff.png" \
	          $(PARITY_WIDTH) $(PARITY_VIEW_H) 2>/dev/null; \
	  if [ ! -f $(PARITY_OUT)/$$name.ff.png ]; then \
	    echo "$$name: firefox produced no screenshot"; continue; fi; \
	  ff_real=$$(python3 -c 'import struct,sys;print(struct.unpack(">I",open(sys.argv[1],"rb").read(24)[20:24])[0])' \
	        $(PARITY_OUT)/$$name.ff.png 2>/dev/null); \
	  if [ -n "$$ff_real" ] && [ "$$ff_real" -le $(PARITY_VIEW_H) ] 2>/dev/null; then \
	    ff_real=$$( { python3 tools/ffgeom.py height-probe "$$f" $(PARITY_OUT)/$$name.h.html \
	        && rm -rf $(PARITY_OUT)/hprof && mkdir -p $(PARITY_OUT)/hprof \
	        && firefox --headless --no-remote -profile "$(CURDIR)/$(PARITY_OUT)/hprof" \
	             --screenshot "$(CURDIR)/$(PARITY_OUT)/$$name.h.png" \
	             --window-size=$(PARITY_WINDOW) \
	             "file://$$(readlink -f $(PARITY_OUT)/$$name.h.html)" >/dev/null 2>&1 \
	        && python3 tools/ffgeom.py height $(PARITY_OUT)/$$name.h.png; } 2>/dev/null ); \
	  fi; \
	  if [ -n "$$ff_real" ] && [ "$$ff_real" -gt 0 ] 2>/dev/null; then \
	    row=$$(./$(BUILD_DIR)/pngdiff $(PARITY_OUT)/$$name.fd.png \
	                                  $(PARITY_OUT)/$$name.ff.png "$$ff_real") || continue; \
	  else \
	    row=$$(./$(BUILD_DIR)/pngdiff $(PARITY_OUT)/$$name.fd.png \
	                                  $(PARITY_OUT)/$$name.ff.png) || continue; \
	  fi; \
	  printf '%-18s %7s %7s %8s %8s %8s %8s\n' $$name $$row; \
	  printf '%s\t%s\n' "$$name" "$$(echo "$$row" | cut -f6)" >> $(PARITY_OUT)/current.tsv; \
	done
	@printf -- '---------------------------------------------------------------------\n'
	@awk -F'\t' '{s+=$$2} END {printf "%-18s %49.2f\n", "TOTAL", s}' \
	     $(PARITY_OUT)/current.tsv
	@if [ -f $(PARITY_DIR)/baseline.tsv ]; then \
	  echo ""; echo "vs baseline (negative = improvement):"; \
	  awk -F'\t' 'NR==FNR {b[$$1]=$$2; next} \
	    { d=$$2-(($$1 in b)?b[$$1]:$$2); t+=d; \
	      printf "  %-18s %+8.2f%s\n", $$1, d, ($$1 in b)?"":"  (new)" } \
	    END {printf "  %-18s %+8.2f\n", "TOTAL", t}' \
	    $(PARITY_DIR)/baseline.tsv $(PARITY_OUT)/current.tsv; \
	else echo ""; echo "(no baseline yet -- run 'make parity-update' to freeze one)"; fi

# `make geom PAGE=path/to.html [SEL=selector]` -- print the geometry Firefox resolves
# for a page beside the geometry Freedom resolves for it, so a layout difference is
# read as two columns of numbers instead of guessed from two screenshots. This is the
# loop every parity batch actually runs: isolate the case in a small page, measure BOTH
# engines, then change code.
#
# Firefox has no geometry dump, so the page is COPIED (never modified in place) with a
# probe script appended that replaces the body with the getBoundingClientRect() of every
# element matching SEL (default: every element carrying a class). The shot is then plain
# text -- the numbers ARE the page. Freedom's side is --dump-layout, which already prints
# rects. Everything runs against file:// on a throwaway profile: no network, no state
# left behind. The two Firefox traps documented on the parity target apply here too
# (absolute --screenshot path, fresh -profile + --no-remote).
GEOM_OUT := $(BUILD_DIR)/geom
GEOM_SEL ?= [class]

geom: $(BUILD_DIR)/freedom
	@test -n "$(PAGE)" || { echo "usage: make geom PAGE=file.html [SEL=selector]"; exit 1; }
	@command -v firefox >/dev/null 2>&1 || { \
	  echo "geom: firefox not found -- the reference renderer is required"; exit 1; }
	@mkdir -p $(GEOM_OUT)
	@sel='$(if $(SEL),$(SEL),$(GEOM_SEL))'; \
	 awk -v sel="$$sel" '\
	   /<\/body>/ && !done { \
	     printf "<script>window.addEventListener(\"load\",function(){var o=[];document.querySelectorAll(\"%s\").forEach(function(e,i){var r=e.getBoundingClientRect();o.push(i+\" \"+e.tagName.toLowerCase()+\".\"+e.className+\" top=\"+Math.round(r.top)+\" left=\"+Math.round(r.left)+\" w=\"+Math.round(r.width)+\" h=\"+Math.round(r.height));});document.documentElement.style.background=\"#fff\";document.body.innerHTML=\"<pre style=\\\"font:11px monospace;color:#000\\\">\"+o.join(\"\\n\")+\"</pre>\";});</script>\n", sel; \
	     done = 1 } \
	   { print }' "$(PAGE)" > $(GEOM_OUT)/probe.html
	@rm -rf $(GEOM_OUT)/prof; mkdir -p $(GEOM_OUT)/prof
	@firefox --headless --no-remote -profile "$(CURDIR)/$(GEOM_OUT)/prof" \
	         --screenshot "$(CURDIR)/$(GEOM_OUT)/firefox.png" \
	         --window-size=$(PARITY_WIDTH) \
	         "file://$$(readlink -f $(GEOM_OUT)/probe.html)" >/dev/null 2>&1
	@echo "FIREFOX geometry rendered to $(GEOM_OUT)/firefox.png (read it as an image)"
	@echo ""
	@echo "=== FREEDOM ==="
	@$(FREEDOM_AS_TRUSTED) --dump-layout "$(PAGE)" 2>/dev/null

# `make gconsole URLS="https://a/ https://b/"`: the console errors of Freedom's window that Firefox does not have.
gconsole: $(BUILD_DIR)/freedom
	@test -n "$(URLS)" || { echo 'usage: make gconsole URLS="https://site/ ..."'; exit 1; }
	@python3 tools/gconsole.py $(URLS)

# `make parity-snapshot URL=https://site/ NAME=site` -- freeze a live page into
# tests/parity/pages/NAME.html (tools/snapshot.py): same-site stylesheets and their
# @import chain are inlined (an @import media condition becomes @media), scripts are
# dropped. Both engines then render the SAME offline document, like every page here.
parity-snapshot:
	@test -n "$(URL)" -a -n "$(NAME)" || { echo "usage: make parity-snapshot URL=... NAME=..."; exit 1; }
	@python3 tools/snapshot.py "$(URL)" $(PARITY_DIR)/pages/$(NAME).html
	@echo "Froze $(URL) -> $(PARITY_DIR)/pages/$(NAME).html"

# make fbench PAGES="a b" [FROM=y ROWS=n]: refresh the Freedom/Firefox PNG pair of the
# named pages (make parity) and write a side-by-side crop plus a divergence report
# (tools/fbench.py) -- the loop for fixing one page: measure, SEE, change, repeat.
fbench:
	@$(MAKE) --no-print-directory parity PAGES="$(PAGES)" | sed -n '/^PAGE/,/^TOTAL/p'
	@python3 tools/fbench.py --from $(if $(FROM),$(FROM),0) --rows $(if $(ROWS),$(ROWS),1100) $(if $(NOTIME),--no-time) $(PAGES)

# make gscroll [PAGES="a b"] [NOTCHES=n]: what ONE frame costs in the real window while the user
# scrolls (tools/guiscroll.py: nested weston, xdotool wheel, FREEDOM_JS_PROFILE phases). Prints
# frames, median/p90 frame ms and median layout ms per page. Set FREEDOM_LAYOUT_CACHE_CHECK=1
# and FREEDOM_MASK_CACHE_CHECK=1 to run the differential oracles of the frame caches as well.
GSCROLL_PAGES ?= site-github site-eswikipedia wikipedia hackernews huggingface jkanime
gscroll: $(BUILD_DIR)/freedom
	@python3 tools/guiscroll.py --notches $(if $(NOTCHES),$(NOTCHES),20) \
	  $(addprefix $(PARITY_DIR)/pages/,$(addsuffix .html,$(if $(PAGES),$(PAGES),$(GSCROLL_PAGES))))

# make gstall [URLS="https://a https://b"]: how long the REAL window stops answering while a live
# page loads and while the user moves, scrolls, clicks and types (tools/guistall.py). A main-loop
# turn over FC_GUI_STALL_LOG_MS is a stall: the number that says whether the browser feels slow.
GSTALL_URLS ?= https://github.com https://en.wikipedia.org/wiki/Free_software https://jkanime.net https://news.ycombinator.com
gstall: $(BUILD_DIR)/freedom
	@python3 tools/guistall.py $(if $(PHASES),--phases) $(if $(URLS),$(URLS),$(GSTALL_URLS))

# make css-sweep [SITES="a.org b.com"]: loads every trusted site LIVE (config/allow.conf, or
# SITES) exactly as the window would (--as-gui) and lists each stylesheet/@import the engine
# DROPPED, with its reason. The offline corpus inlines every sheet, so it can never see a
# <link> lost on the way in (tanda 107 dropped slashdot.org's and w3.org's main CSS unseen).
# Any line it prints is a page rendering without part of its CSS.
css-sweep: $(BUILD_DIR)/freedom
	@sites='$(SITES)'; [ -n "$$sites" ] || sites=$$(grep -vE '^#|^$$|onion|i2p|localhost|example|^[0-9]' config/allow.conf); \
	 for s in $$sites; do \
	   timeout 60 ./$(BUILD_DIR)/freedom --as-gui --dump-console "https://$$s/" 2>&1 \
	     | grep -iE '(stylesheet|@import).*dropped' | sed "s|^|$$s: |" & \
	 done; wait; echo "css-sweep: done"

# make ghover [PAGES="a b"] [NOTCHES=n]: what moving the pointer over the page costs in the real
# window (same harness as gscroll; column 5 = median "hover" hit-test ms per pointer move).
ghover: $(BUILD_DIR)/freedom
	@python3 tools/guiscroll.py --hover --notches $(if $(NOTCHES),$(NOTCHES),40) \
	  $(addprefix $(PARITY_DIR)/pages/,$(addsuffix .html,$(if $(PAGES),$(PAGES),$(GSCROLL_PAGES))))

# make readme-shot [SHOT_URLS="a b"]: the README picture of the REAL window (tools/guishot.py:
# nested weston, the first URL in front, the others as background tabs) -> docs/img/freedom-ui.png.
# Throwaway profile; a page shown with its author CSS must be in config/allow.conf + js.conf.
SHOT_URLS ?= https://lobste.rs https://news.ycombinator.com https://en.wikipedia.org/wiki/Free_software https://github.com
readme-shot: $(BUILD_DIR)/freedom
	@python3 tools/guishot.py --out docs/img/freedom-ui.png $(SHOT_URLS)

# Freeze the render-to-idle numbers of the last `make fbench` as the baseline later runs diff against.
timing-update:
	@test -f build/bench/timing.tsv || { echo "run 'make fbench' first"; exit 1; }
	@cut -f1,2 build/bench/timing.tsv > $(PARITY_DIR)/timing-baseline.tsv
	@echo "Froze render-time baseline in $(PARITY_DIR)/timing-baseline.tsv"

# One source of truth for the pages the README shows: tests/parity/live.tsv names each
# one's live URL. `make parity-refresh` re-freezes them all (network), so the README
# images are never a stale picture of a site that has since changed (the Aug snapshot of
# Slashdot predated its redesign and looked far better than the site the GUI loads).
# `make parity-age` reports every stamped snapshot older than SNAP_MAX_DAYS.
SNAP_MAX_DAYS ?= 30
parity-refresh:
	@while IFS=$$'\t' read -r name url; do \
	  [ -n "$$name" ] || continue; \
	  python3 tools/snapshot.py "$$url" $(PARITY_DIR)/pages/$$name.html && echo "refreshed $$name <- $$url"; \
	done < $(PARITY_DIR)/live.tsv

parity-age:
	@python3 tools/snapshot_age.py $(PARITY_DIR)/pages $(SNAP_MAX_DAYS)

# The gate and the published score (spec/parity.md "Published score"). parity-ab builds BASE (a commit, default
# HEAD~1) in a scratch worktree and scores both on this machine: fonts and Firefox are the same on the two sides,
# so nothing but the change can move a page. parity-gate compares the last run against the frozen baseline.
.PHONY: parity-gate parity-publish parity-ab
PARITY_BASE_TSV ?= $(PARITY_DIR)/baseline.tsv
parity-gate:
	@python3 tools/parity_report.py gate $(PARITY_BASE_TSV) $(PARITY_OUT)/current.tsv

parity-publish:
	@python3 tools/parity_report.py publish $(PARITY_OUT)/current.tsv docs/PARITY.md "$$(sed -n 's/.*"version": *"\([^"]*\)".*/\1/p' version.json)"

BASE ?= HEAD~1
PARITY_AB := $(BUILD_DIR)/parity-base
parity-ab: $(BUILD_DIR)/freedom $(BUILD_DIR)/pngdiff
	@test -d $(PARITY_AB) || git worktree add --detach -f $(PARITY_AB) $(BASE) >/dev/null
	@git -C $(PARITY_AB) checkout -q --detach $$(git rev-parse $(BASE))
	$(MAKE) -C $(PARITY_AB) build/freedom
	@cp $(PARITY_AB)/build/freedom $(BUILD_DIR)/freedom-base
	@$(MAKE) --no-print-directory parity > $(BUILD_DIR)/parity-now.txt
	@cp $(PARITY_OUT)/current.tsv $(BUILD_DIR)/parity-now.tsv
	@$(MAKE) --no-print-directory parity PARITY_BIN=./$(BUILD_DIR)/freedom-base PARITY_OUT=$(BUILD_DIR)/parity-was > $(BUILD_DIR)/parity-was.txt
	@python3 tools/parity_report.py gate $(BUILD_DIR)/parity-was/current.tsv $(BUILD_DIR)/parity-now.tsv

parity-update: parity
	@cp $(PARITY_OUT)/current.tsv $(PARITY_DIR)/baseline.tsv
	@echo "Froze parity baseline in $(PARITY_DIR)/baseline.tsv"

# ---------------------------------------------------------------------------
# WPT static-reftest harness (tests/wpt/README.md)
#
# `make wpt`        scores every vendored WPT test Freedom-vs-Firefox with the
#                   same no-JS, no-network discipline as `make parity`, reusing
#                   build/pngdiff. PASS = score <= 5.0. Fails on NEW divergence
#                   (a score more than 1.0 above expected.tsv, or no expectation).
# `make wpt-update` freezes the current scores as expected.tsv.
#
# Two viewport rules make short pages comparable (most WPT tests are shorter
# than any viewport, where a height ratio only measures the window, not the
# document -- the same floor `make parity` probes dodge with filler, which a
# pristine vendored test cannot carry):
#   - Firefox screenshots at --window-size=1000,H_FD, so both bitmaps share one
#     canvas and pngdiff's column/row profiles compare ink, not window dressing.
#   - pngdiff runs WITHOUT its 4th (scrollHeight) argument, so h_ratio is 1.0
#     by construction and the score is pure profile divergence; H_FD vs FF_REAL
#     ride along as info columns so a below-the-fold shortfall stays visible.
#
# This is benchmark axis #2 beside parity: parity measures REAL pages (the
# objective function), wpt measures SPEC corners (the conformance backlog).
# A high score here is a measured TODO, not a release gate.
# ---------------------------------------------------------------------------
WPT_DIR    := tests/wpt
# (one % per pattern: make rejects two, so every ref suffix is listed.)
WPT_TESTS  := $(sort $(filter-out %-ref.html %-ref.xht %-ref.tentative.html ref-%.html ref-%.xht,$(wildcard $(WPT_DIR)/*/*.html $(WPT_DIR)/*/*.xht)))
WPT_OUT    := $(BUILD_DIR)/wpt
WPT_PASS   := 5.0
WPT_TOL    := 1.0

wpt: $(BUILD_DIR)/freedom $(BUILD_DIR)/pngdiff
	@command -v firefox >/dev/null 2>&1 || { \
	  echo "wpt: firefox not found -- the reference renderer is required"; exit 1; }
	@mkdir -p $(WPT_OUT)/ffprof
	@printf '%-42s %7s %7s %8s %8s %6s\n' TEST H_FD FF_REAL COL_MAE ROW_MAE SCORE
	@printf -- '--------------------------------------------------------------------------------\n'
	@: > $(WPT_OUT)/current.tsv
	@pass=0; total=0; \
	for f in $(WPT_TESTS); do \
	  rel=$${f#$(WPT_DIR)/}; \
	  name=$$(echo "$$rel" | tr '/' '_' | sed 's/\.[^.]*$$//'); \
	  h=$$($(FREEDOM_AS_TRUSTED) \
	        --download-png=$(WPT_OUT)/$$name.fd.png "$$f" 2>/dev/null \
	      | sed -n 's/^Saved PNG (\([0-9]*\) px).*/\1/p'); \
	  if [ -z "$$h" ] || [ ! -f $(WPT_OUT)/$$name.fd.png ]; then \
	    echo "$$rel: freedom produced no PNG"; continue; fi; \
	  if [ "$$h" -lt 1 ] 2>/dev/null; then wh=768; \
	  elif [ "$$h" -gt 30000 ] 2>/dev/null; then wh=30000; else wh=$$h; fi; \
	  rm -f $(WPT_OUT)/$$name.ff.png; \
	  rm -rf $(WPT_OUT)/ffprof; mkdir -p $(WPT_OUT)/ffprof; \
	  printf '%s\n' 'user_pref("javascript.enabled", false);' \
	                'user_pref("network.proxy.type", 1);' \
	                'user_pref("network.proxy.http", "127.0.0.1");' \
	                'user_pref("network.proxy.http_port", 1);' \
	                'user_pref("network.proxy.ssl", "127.0.0.1");' \
	                'user_pref("network.proxy.ssl_port", 1);' \
	                'user_pref("network.proxy.allow_hijacking_localhost", true);' \
	    > $(WPT_OUT)/ffprof/user.js; \
	  firefox --headless --no-remote -profile "$(CURDIR)/$(WPT_OUT)/ffprof" \
	          --screenshot "$(CURDIR)/$(WPT_OUT)/$$name.ff.png" \
	          --window-size=1000,$$wh \
	          "file://$$(readlink -f $$f)" >/dev/null 2>&1; \
	  if [ ! -f $(WPT_OUT)/$$name.ff.png ]; then \
	    echo "$$rel: firefox produced no screenshot"; continue; fi; \
	  ff_real=$$( { python3 tools/ffgeom.py height-probe "$$f" $(WPT_OUT)/$$name.h.html \
	        && rm -rf $(WPT_OUT)/hprof && mkdir -p $(WPT_OUT)/hprof \
	        && firefox --headless --no-remote -profile "$(CURDIR)/$(WPT_OUT)/hprof" \
	             --screenshot "$(CURDIR)/$(WPT_OUT)/$$name.h.png" \
	             --window-size=$(PARITY_WIDTH) \
	             "file://$$(readlink -f $(WPT_OUT)/$$name.h.html)" >/dev/null 2>&1 \
	        && python3 tools/ffgeom.py height $(WPT_OUT)/$$name.h.png; } 2>/dev/null ); \
	  [ -z "$$ff_real" ] && ff_real=0; \
	  row=$$(./$(BUILD_DIR)/pngdiff $(WPT_OUT)/$$name.fd.png \
	                                $(WPT_OUT)/$$name.ff.png) || continue; \
	  score=$$(echo "$$row" | cut -f6); \
	  col=$$(echo "$$row" | cut -f4); \
	  rowm=$$(echo "$$row" | cut -f5); \
	  printf '%s\t%s\n' "$$rel" "$$score" >> $(WPT_OUT)/current.tsv; \
	  total=$$((total+1)); \
	  if awk "BEGIN {exit !(($$score) <= $(WPT_PASS))}"; then \
	    pass=$$((pass+1)); fi; \
	  printf '%-42s %7s %7s %8s %8s %6s\n' "$$rel" "$$h" "$$ff_real" "$$col" "$$rowm" "$$score"; \
	done; \
	echo "--------------------------------------------------------------------------------"; \
	echo "wpt: $$pass/$$total PASS (score <= $(WPT_PASS))"
	@if [ -f $(WPT_DIR)/expected.tsv ]; then \
	  echo ""; echo "vs expected (tolerance +$(WPT_TOL); only regressions fail):"; \
	  awk -F'\t' -v tol="$(WPT_TOL)" \
	    'NR==FNR {b[$$1]=$$2; next} \
	     { if (!($$1 in b)) { printf "  NEW(no expectation): %s %s\n", $$1, $$2; f++ } \
	       else if ($$2+0 > b[$$1]+0+tol) { printf "  REGRESSED: %s %s (expected %s)\n", $$1, $$2, b[$$1]; f++ } } \
	     END { if (f+0 > 0) { printf "wpt: FAIL -- %d new divergence(s)\n", f; exit 1 } \
	           else print "wpt: OK -- no new divergence" }' \
	    $(WPT_DIR)/expected.tsv $(WPT_OUT)/current.tsv; \
	else echo ""; echo "(no expected.tsv yet -- run 'make wpt-update' to freeze one)"; fi

# Re-freezing is what you do AFTER reviewing the divergences, so it must not stop
# at them: depending on `wpt` (which fails on a divergence) meant the copy never ran.
wpt-update:
	-@$(MAKE) --no-print-directory wpt
	@cp $(WPT_OUT)/current.tsv $(WPT_DIR)/expected.tsv
	@echo "Froze WPT expectations in $(WPT_DIR)/expected.tsv"

# Split a monolithic C file by contract (tools/csplit.py documents PLAN and the proof of
# equivalence the split still owes: -Werror build, make test, identical PNG/layout output).
csplit:
	@test -n "$(SRC)" -a -n "$(HDR)" -a -n "$(PLAN)" || { echo "usage: make csplit SRC=src/x.c HDR=src/x_internal.h PLAN=plan.json"; exit 1; }
	@python3 -I tools/csplit.py $(SRC) $(HDR) $(PLAN)

layout-diff: $(BUILD_DIR)/freedom
	@mkdir -p $(LAYOUT_OUT)
	@fail=0; miss=0; \
	for f in $(LAYOUT_PAGES); do \
	  name=$$(basename $$f .html); \
	  ./$(BUILD_DIR)/freedom --dump-layout --author-css "$$f" \
	      > $(LAYOUT_OUT)/$$name.txt 2>/dev/null; \
	  if [ -f $(PARITY_DIR)/layout/$$name.txt ]; then \
	    diff -u $(PARITY_DIR)/layout/$$name.txt $(LAYOUT_OUT)/$$name.txt \
	      || fail=1; \
	  else miss=$$((miss+1)); fi; \
	done; \
	if [ $$miss -gt 0 ]; then \
	  echo "layout-diff: $$miss page(s) have no baseline -- run 'make layout-update'"; fi; \
	if [ $$fail -ne 0 ]; then \
	  echo "layout-diff: FAIL -- default layout changed (justify it, or fix it)"; exit 1; \
	fi; \
	echo "layout-diff: OK -- default layout byte-identical across $(words $(LAYOUT_PAGES)) pages"

layout-update: $(BUILD_DIR)/freedom
	@mkdir -p $(PARITY_DIR)/layout
	@for f in $(LAYOUT_PAGES); do \
	  name=$$(basename $$f .html); \
	  ./$(BUILD_DIR)/freedom --dump-layout --author-css "$$f" \
	      > $(PARITY_DIR)/layout/$$name.txt 2>/dev/null; \
	done
	@echo "Froze layout baseline for $(words $(LAYOUT_PAGES)) pages in $(PARITY_DIR)/layout/"

# `make drops` -- fail the build on NEW parser discards. `--dump-css-drops`
# (spec/css_drops.md) reports every author-CSS declaration the parser threw
# away; a new `bad-value` on a corpus page is the expensive class of render
# bug (the property exists, the declaration is lost anyway), so it is a gate,
# not a report. Frozen baselines live in tests/parity/drops/.
DROPS_OUT   := $(BUILD_DIR)/drops

drops: $(BUILD_DIR)/freedom
	@mkdir -p $(DROPS_OUT)
	@fail=0; miss=0; \
	for f in $(PARITY_PAGES); do \
	  name=$$(basename $$f .html); \
	  ./$(BUILD_DIR)/freedom --dump-css-drops "$$f" \
	      > $(DROPS_OUT)/$$name.txt 2>/dev/null; \
	  if [ -f $(PARITY_DIR)/drops/$$name.txt ]; then \
	    diff -u $(PARITY_DIR)/drops/$$name.txt $(DROPS_OUT)/$$name.txt \
	      || fail=1; \
	  else miss=$$((miss+1)); fi; \
	done; \
	if [ $$miss -gt 0 ]; then \
	  echo "drops: $$miss page(s) have no baseline -- run 'make drops-update'"; fi; \
	if [ $$fail -ne 0 ]; then \
	  echo "drops: FAIL -- parser discards changed (justify it, or fix it)"; exit 1; \
	fi; \
	echo "drops: OK -- parser discards unchanged across $(words $(PARITY_PAGES)) pages"

drops-update: $(BUILD_DIR)/freedom
	@mkdir -p $(PARITY_DIR)/drops
	@for f in $(PARITY_PAGES); do \
	  name=$$(basename $$f .html); \
	  ./$(BUILD_DIR)/freedom --dump-css-drops "$$f" \
	      > $(PARITY_DIR)/drops/$$name.txt 2>/dev/null; \
	done
	@echo "Froze drops baseline for $(words $(PARITY_PAGES)) pages in $(PARITY_DIR)/drops/"

# `make drift` -- IPC wire drift lock (spec/ipc_codec.md). Fails build when
# write_view/read_view array widths differ from TAB_WIRE_* constants.
drift:
	@grep -q "TAB_WIRE_HEAD_N 6" $(TAB_SRC) src/tab_internal.h || (echo "drift: HEAD const missing"; exit 1)
	@grep -q "TAB_WIRE_A_N 40" $(TAB_SRC) src/tab_internal.h || (echo "drift: A const missing"; exit 1)
	@grep -q "TAB_WIRE_B_N 81" $(TAB_SRC) src/tab_internal.h || (echo "drift: B const missing"; exit 1)
	@grep -q "TAB_WIRE_BOX_F_N 230" $(TAB_SRC) src/tab_internal.h || (echo "drift: BOX const missing"; exit 1)
	@grep -q "int32_t head\[TAB_WIRE_HEAD_N\]\|int32_t head\[6\]" $(TAB_SRC) src/tab_internal.h || (echo "drift: head array drift"; exit 1)
	@grep -q "int32_t a\[TAB_WIRE_A_N\]\|int32_t a\[40\]" $(TAB_SRC) src/tab_internal.h || (echo "drift: A array drift"; exit 1)
	@grep -q "int32_t b\[TAB_WIRE_B_N\]\|int32_t b\[70\]" $(TAB_SRC) src/tab_internal.h || (echo "drift: B array drift"; exit 1)
	@grep -q "int32_t f\[TAB_WIRE_BOX_F_N\]\|int32_t f\[263\]" $(TAB_SRC) src/tab_internal.h || (echo "drift: box array drift"; exit 1)
	@e=$$(sed -n 's/.* \([0-9]\{10\}\)LL$$/\1/p' $(SRC_DIR)/cert_log_known.c); d=$$(( (e - $$(date +%s)) / 86400 )); test $$d -gt 45 || echo "drift: WARNING the certificate log list expires in $$d days: make cert-logs LOGS=... before the next release"
	@python3 tools/wirecheck.py || (echo "drift: box wire slots"; exit 1)
	@grep -q "FC_UI_FONT_SIZE\|FC_FONT_FALLBACK_PX" include/freedom_config.h || (echo "drift: FC font const missing"; exit 1)
	@! grep -rn "cairo_set_font_size.*16\.0" gui/ --include="*.c" | grep -v FC_ || (echo "drift: raw 16.0 literal in gui"; exit 1)
	@test -f include/css_values.h -a -f include/css_gradient.h -a -f include/css_box.h -a -f include/css_text.h -a -f include/css_decl.h || (echo "drift: css split header missing"; exit 1)
	@! grep -n "^static int grad_direction\|^static int parse_gradient_args\|^static int conic_prelude\|^static int find_radial_gradient" $(CSS_SRC) || (echo "drift: gradient impl leaked back into css.c"; exit 1)
	@! grep -n "family_of\|liststyle_kw" $(CSS_SRC) || (echo "drift: text impl leaked back into css.c"; exit 1)
	@grep -q "^int cb_emit_len(" src/css_box.c || (echo "drift: cb_emit_len not owned by css_box.c"; exit 1)
	@grep -q "^int ct_expand_shadow(" src/css_text.c || (echo "drift: ct_expand_shadow not owned by css_text.c"; exit 1)
	@grep -q "^int cg_expand_background(" src/css_gradient.c || (echo "drift: cg_expand_background not owned by css_gradient.c"; exit 1)
	@grep -q "^int cv_parse_color(" src/css_values.c || (echo "drift: cv_parse_color not owned by css_values.c"; exit 1)
	@for t in $$(grep -lE 'tab_open|tab_prewarm|media_decoder_spawn|fh_new|xh_start' $(TEST_DIR)/*.c); do \
	  grep -qE 'tab_worker_dispatch\(argc|--media-decoder' $$t || { echo "drift: $$t starts workers and its main() never dispatches them (fork bomb)"; exit 1; }; done
	@echo "drift: OK -- wire widths and FC font single-source hold"

# `make api-gaps` -- the page platform against Firefox's, in both real windows (tools/apigaps.py).
api-gaps: $(BUILD_DIR)/freedom
	@python3 tools/apigaps.py $(URL)

# `make bench` -- per-stage render timings over the local bench corpus
# (tests/bench/*.html, never the network). Uses --dump-timings (the pt_
# accumulator wired in freedom.c) with --author-css, writing PNGs to
# build/bench. Deterministic and offline; compare before/after a change.
BENCH_PAGES := $(sort $(wildcard tests/bench/*.html))
BENCH_OUT   := $(BUILD_DIR)/bench
bench: $(BUILD_DIR)/freedom
	@mkdir -p $(BENCH_OUT)
	@for f in $(BENCH_PAGES); do \
	  name=$$(basename $$f .html); \
	  echo "== $$name =="; \
	  ./$(BUILD_DIR)/freedom --author-css --dump-timings \
	    --download-png=$(BENCH_OUT)/$$name.png "$$f" 2>/dev/null; \
	done

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

-include $(wildcard $(BUILD_DIR)/*.o.d)

clean:
	rm -rf $(BUILD_DIR)

# ---------------------------------------------------------------------------
# Release hygiene (docs/RELEASING.md)
#
# `make release-source MSG="..."` commits the source alone. The deployer then commits what it regenerates, so a
#                    reviewer can read one without the other and its changelog has subjects to list.
# `make release-docs`  what deploynator runs as its docs step.
# `make signing-setup KEY=path/to/key.pub`  signs this repository's commits and tags with an SSH key.
# `make signing-check` fails when HEAD or the last tag carries no good signature.
GENERATED_PATHS := readmenator-agent readmenator-apidocs readmenator-diagrams readmenator-graphrag readmenator-maps \
                   readmenator-rules readmenator-wiki readmenator.mp4 KNOWLEDGE_BASE.md CHANGELOG.md docs/RELEASES.md
.PHONY: changelog release-source release-docs signing-setup signing-check
changelog:
	@python3 tools/changelog.py > docs/RELEASES.md
	@python3 tools/changelog.py --last > CHANGELOG.md
	@echo "wrote CHANGELOG.md and docs/RELEASES.md"

release-docs:
	readmenator . --rebuild
	@$(MAKE) --no-print-directory changelog

release-source:
	@test -n "$(MSG)" || { echo 'usage: make release-source MSG="type: what changed"'; exit 1; }
	git add -A -- . $(foreach p,$(GENERATED_PATHS),':(exclude)$(p)')
	git commit -m "$(MSG)"

signing-setup:
	@test -f "$(KEY)" || { echo "usage: make signing-setup KEY=path/to/key.pub (ssh-keygen -t ed25519 makes one)"; exit 1; }
	git config gpg.format ssh
	git config user.signingkey "$(KEY)"
	git config commit.gpgsign true
	git config tag.gpgsign true
	@d=$$(git rev-parse --absolute-git-dir); \
	  printf '%s %s\n' "$$(git config user.email)" "$$(cut -d' ' -f1,2 "$(KEY)")" > "$$d/allowed_signers"; \
	  git config gpg.ssh.allowedSignersFile "$$d/allowed_signers"

signing-check:
	@git verify-commit HEAD 2>/dev/null || { echo "signing: HEAD is not signed by a known key"; exit 1; }
	@git verify-tag "$$(git describe --tags --abbrev=0)" 2>/dev/null || { echo "signing: the last tag is not signed by a known key"; exit 1; }
	@echo "signing: HEAD and the last tag are signed"
