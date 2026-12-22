# API (page 17 of 25)
Previous: [API_p16.md](API_p16.md)

## src/flex_layout.c
Depends on: `include/flex_layout.h`
- `FX_MAX_ITEMS` (function) `src/flex_layout.c:5` `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...`
- `nn` (function) `src/flex_layout.c:20` `static double nn(double v)` -- model (9.7): grow distributes positive free space by grow factor and shrink distributes negative free space by...
- `fx_hypothetical` (function) `src/flex_layout.c:24` `double fx_hypothetical(double basis, double min, double max)`
- `resolve_flexible` (function) `src/flex_layout.c:33` `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)` -- Resolving flexible lengths, CSS Flexbox 9.7 steps 1-5: sizes go to out[i].size.
- `fx_flex_line` (function) `src/flex_layout.c:89` `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,
                ...`
- `fx_grid_columns` (function) `src/flex_layout.c:138` `fx_status fx_grid_columns(double avail, size_t ncols, double gap,
                          doubl...`
- `fx_grid_column_count` (function) `src/flex_layout.c:143` `int fx_grid_column_count(int flow, int cols, int rows, size_t items)`
- `fx_autofill_count` (function) `src/flex_layout.c:154` `size_t fx_autofill_count(double avail, double gap, double minw)`
- `fx_grid_columns_weighted` (function) `src/flex_layout.c:164` `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,
                      ...`
- `fx_grid_columns_minmax` (function) `src/flex_layout.c:198` `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,
                        ...`
- `fx_grid_place_span` (function) `src/flex_layout.c:268` `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,
                      ...`
- `fx_grid_area_hash` (function) `src/flex_layout.c:410` `unsigned fx_grid_area_hash(const char *name)`
- `area_token_is_null_cell` (function) `src/flex_layout.c:434` `static int area_token_is_null_cell(const char *tok, size_t len)` -- 0 is reserved for "no name" (the null cell token), so a name that hashes to * it is nudged; the alternative is a...
- `fx_grid_areas_parse` (function) `src/flex_layout.c:440` `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)`
- `fx_grid_area_rect` (function) `src/flex_layout.c:515` `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,
                            int ...`
- `float_pack_impl` (function) `src/flex_layout.c:557` `static fx_status float_pack_impl(const double *width, const int *side, size_t n,
                ...` -- Shared packer: wrap == 0 is the single-row v1 contract (overflow clamps in place); wrap != 0 starts a new row...
- `fx_float_insets` (function) `src/flex_layout.c:602` `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,
                 ...`
- `fx_float_pack` (function) `src/flex_layout.c:642` `fx_status fx_float_pack(const double *width, const int *side, size_t n,
                        d...`
- `fx_float_pack_wrap` (function) `src/flex_layout.c:647` `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,
                    ...`
- `fx_float_pack_mq` (function) `src/flex_layout.c:664` `fx_status fx_float_pack_mq(const double *width, const int *side,
                           const...`
- `fx_grid_cell` (function) `src/flex_layout.c:696` `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)`
- `fx_auto_margins` (function) `src/flex_layout.c:708` `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,
                ...` -- } void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col) { if (row == NULL || col == NULL) return...
- `fx_auto_min_size` (function) `src/flex_layout.c:731` `double fx_auto_min_size(double min_content, double basis, double author_min,
                    ...`
- `fx_multicol_used` (function) `src/flex_layout.c:748` `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,
               ...`
- `fx_multicol_balance` (function) `src/flex_layout.c:785` `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,
                        ...`
- `fx_justify_name` (function) `src/flex_layout.c:816` `const char *fx_justify_name(fx_justify j)`
- `fx_column_place` (function) `src/flex_layout.c:829` `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,
            ...`
- `fx_column_place_m` (function) `src/flex_layout.c:836` `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,
              ...`
- `fx_cross_offset` (function) `src/flex_layout.c:897` `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)`
- `gl_ws` (function) `src/flex_layout.c:909` `static int gl_ws(char c)` -- } double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r) { double room = avail - w; if...
- `gl_lower` (function) `src/flex_layout.c:913` `static int gl_lower(char c)`
- `gl_kw` (function) `src/flex_layout.c:916` `static int gl_kw(const char *p, const char *end, const char *kw)` -- if (mauto_r) return 0.0; if (align == 1) return room / 2.0; if (align == 2) return room; return 0.0; } /* ASCII...
- `gl_int` (function) `src/flex_layout.c:926` `static int gl_int(const char *p, const char *end, long cap, long *out)` -- A CSS <integer> (optional sign, digits only) filling exactly [p, end).
- `gl_side_range` (function) `src/flex_layout.c:941` `static int gl_side_range(const char *p, const char *end, int *out)` -- int neg = 0; if (p < end && (*p == '+' || *p == '-')) { neg = (*p == '-'); ++p; } if (p >= end) return 0; long v =...
- `fx_grid_line_side` (function) `src/flex_layout.c:964` `int fx_grid_line_side(const char *s, int *out)`
- `fx_grid_line_parse` (function) `src/flex_layout.c:972` `int fx_grid_line_parse(const char *v, int *start, int *end)`
- `gl_is_span` (function) `src/flex_layout.c:989` `static int gl_is_span(int v)`
- `gl_is_line` (function) `src/flex_layout.c:990` `static int gl_is_line(int v)`
- `fx_grid_line_resolve` (function) `src/flex_layout.c:992` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
- `fx_col_free_split` (function) `src/flex_layout.c:1034` `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
- `fx_abspos_static` (function) `src/flex_layout.c:1064` `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
              ...` -- Flexbox 4.1 static position (see the header). css_align_kw and css_flex_direction values are taken by number so this...

## src/fmp4.c
Depends on: `include/fmp4.h`
- `be32` (function) `src/fmp4.c:19` `static uint32_t be32(const uint8_t *p)`
- `be64` (function) `src/fmp4.c:22` `static uint64_t be64(const uint8_t *p)`
- `flags24` (function) `src/fmp4.c:23` `static uint32_t flags24(const uint8_t *p)`
- `box_at` (function) `src/fmp4.c:29` `static int box_at(const uint8_t *p, size_t n, box *b)` -- The box at the front of p[0..n): 1 complete, 0 needs more bytes, -1 impossible.
- `is` (function) `src/fmp4.c:46` `static int is(const box *b, const char *t)`
- `to_us` (function) `src/fmp4.c:49` `static int to_us(int64_t v, uint32_t timescale, int64_t *out)` -- if (n < 16) return 0; size = be64(p + 8); hdr = 16; } if (size < hdr || size > F4_MAX_SEGMENT) return -1;   /* size...
- `mvhd` (function) `src/fmp4.c:59` `static void mvhd(walk *wk, const box *b)`
- `mehd` (function) `src/fmp4.c:69` `static void mehd(walk *wk, const box *b)`
- `tkhd` (function) `src/fmp4.c:77` `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)`
- `mdhd` (function) `src/fmp4.c:85` `static void mdhd(f4_track *t, const box *b)`
- `elst` (function) `src/fmp4.c:92` `static void elst(f4_track *t, const box *b)` -- const uint8_t *p = b->body; if (b->body_len < 4) return; size_t id_at = p[0] == 1 ?
- `track_by_id` (function) `src/fmp4.c:102` `static f4_track *track_by_id(f4_init *in, uint32_t id)`
- `moov_walk` (function) `src/fmp4.c:108` `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...` -- if (b->body_len < 8) return; size_t entry = p[0] == 1 ?
- `add_ok` (function) `src/fmp4.c:151` `static int add_ok(int64_t a, int64_t b, int64_t *out)`
- `trun` (function) `src/fmp4.c:157` `static int trun(span *s, const box *b, uint32_t dflt)`
- `traf` (function) `src/fmp4.c:194` `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)`
- `media` (function) `src/fmp4.c:231` `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)`
- `f4_next` (function) `src/fmp4.c:244` `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)`

## src/form.c
Depends on: `include/form.h`
- `put_char` (function) `src/form.c:17` `static int put_char(char *out, size_t outsz, size_t *pos, char c)` -- No I/O, no global state.
- `enc_component` (function) `src/form.c:25` `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` -- Encodes one component per the WHATWG application/x-www-form-urlencoded byte * serialiser.
- `fm_encode` (function) `src/form.c:43` `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
- `copy_fit` (function) `src/form.c:66` `static int copy_fit(char *dst, size_t dstsz, const char *src)` -- if (fields[i].name == NULL) continue; /* a nameless control is not submitted if (!first && put_char(out, outsz...
- `clean_action` (function) `src/form.c:75` `static int clean_action(const char *action, char *out, size_t outsz)` -- Removes TAB/LF/CR and trims leading/trailing ASCII spaces (WHATWG cleaning of a * URL-bearing attribute).
- `strip_query` (function) `src/form.c:93` `static void strip_query(char *url)` -- if (c == '\t' || c == '\n' || c == '\r') continue; if (o + 1 >= outsz) return -1; out[o++] = c; } out[o] = '\0'...
- `resolve_target` (function) `src/form.c:101` `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...` -- Resolves the cleaned action into a validated absolute https URL R, or returns a * block reason.
- `fm_build` (function) `src/form.c:120` `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`

## src/frame_broker.c
Depends on: `include/frame_broker.h`
- `lc` (function) `src/frame_broker.c:9` `static char lc(char c)`
- `host_char_ok` (function) `src/frame_broker.c:11` `static int host_char_ok(char c)`
- `fbk_origin_of` (function) `src/frame_broker.c:15` `int fbk_origin_of(const char *url, char *out, size_t cap)`
- `fbk_init` (function) `src/frame_broker.c:54` `int fbk_init(fbk_table *t, const char *top_url)`
- `live` (function) `src/frame_broker.c:63` `static int live(const fbk_table *t, int id)`
- `fbk_add` (function) `src/frame_broker.c:67` `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)`
- `fbk_set_url` (function) `src/frame_broker.c:87` `int fbk_set_url(fbk_table *t, int id, const char *url)`
- `fbk_remove` (function) `src/frame_broker.c:92` `void fbk_remove(fbk_table *t, int id)`
- `fbk_serial` (function) `src/frame_broker.c:104` `int fbk_serial(const fbk_table *t, int id)`
- `fbk_origin` (function) `src/frame_broker.c:108` `const char *fbk_origin(const fbk_table *t, int id)`
- `fbk_target_admits` (function) `src/frame_broker.c:112` `int fbk_target_admits(const char *target, const char *snd, const char *recv)`
- `fbk_route` (function) `src/frame_broker.c:122` `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,
                     ...`

## src/frame_clock.c
Depends on: `include/frame_clock.h`
- `fc_set_active` (function) `src/frame_clock.c:16` `void fc_set_active(fc_clock *c, int active)`
- `fc_needs_tick` (function) `src/frame_clock.c:21` `int fc_needs_tick(const fc_clock *c)`
- `fc_interval_ms` (function) `src/frame_clock.c:26` `int fc_interval_ms(const fc_clock *c)`

## src/frame_host.c
Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`, `include/req_meta.h`, `include/video_scan.h`, `include/webext_store.h`
- `thread` (function) `src/frame_host.c:22` `* thread (fh_set_async);`
- `frame_result` (function) `src/frame_host.c:107` `static void frame_result(fh_host *h, int id, tab_page *pg)`
- `settle_frame` (function) `src/frame_host.c:124` `static void settle_frame(fh_host *h, int id)` -- Claims a frame's in-flight async tick before another operation uses its worker: the worker pipe * is one channel and...
- `fh_new` (function) `src/frame_host.c:135` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
- `fh_set_extensions` (function) `src/frame_host.c:148` `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
- `fh_set_media_decoder` (function) `src/frame_host.c:152` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
- `fh_set_media_engine` (function) `src/frame_host.c:156` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
- `slot_close_engine` (function) `src/frame_host.c:163` `static void slot_close_engine(fh_host *h, fh_slot *sl)` -- if (h != NULL) h->wx = s; } void fh_set_media_decoder(fh_host *h, tab_media_fn fn) { if (h != NULL) h->media = fn; }...
- `slot_release_view` (function) `src/frame_host.c:168` `static void slot_release_view(fh_slot *sl)`
- `job_destroy` (function) `src/frame_host.c:182` `static void job_destroy(fh_job *j)`
- `job_run` (function) `src/frame_host.c:195` `static void job_run(fh_job *j)` -- static void job_destroy(fh_job *j) { if (j == NULL) return; if (j->engine != NULL) j->engine_close(j->engine); if...
- `job_main` (function) `src/frame_host.c:234` `static void *job_main(void *arg)`
- `job_abandon` (function) `src/frame_host.c:246` `static void job_abandon(fh_job *j)` -- } static void *job_main(void *arg) { fh_job *j = (fh_job *)arg; job_run(j); pthread_mutex_lock(&j->mu); j->done = 1...
- `reap` (function) `src/frame_host.c:258` `static void reap(fh_host *h)` -- /* Owner thread: forget a job; a running one finishes and frees itself. static void job_abandon(fh_job *j) { if (j...
- `fh_free` (function) `src/frame_host.c:278` `void fh_free(fh_host *h)`
- `fh_count` (function) `src/frame_host.c:294` `int fh_count(const fh_host *h)`
- `fh_window_uids` (function) `src/frame_host.c:301` `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)`
- `deliver_to` (function) `src/frame_host.c:309` `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
- `integrate` (function) `src/frame_host.c:325` `static void integrate(fh_host *h, fh_job *j)` -- Installs a finished load into slot `id` and processes the ops of its load.
- `frame_names` (function) `src/frame_host.c:360` `static char *frame_names(const fh_host *h, int id)` -- if (h->slot[id].url == NULL || fbk_set_url(&h->tbl, id, h->slot[id].url) != 0) { fbk_remove(&h->tbl, id)...
- `names_changed` (function) `src/frame_host.c:387` `static void names_changed(fh_host *h)` -- if (best < 0) break; last = fbk_serial(&h->tbl, best); for (int top = 0; top < 2; ++top) { if (h->tbl.f[best].parent...
- `sync_names` (function) `src/frame_host.c:391` `static void sync_names(fh_host *h, int id)`
- `collect_jobs` (function) `src/frame_host.c:441` `static int collect_jobs(fh_host *h)` -- j->engine_close = h->engine_close; j->fetch_ctx = h->fetch_ctx; j->id = id; j->names = frame_names(h, id); if...
- `fh_set_async` (function) `src/frame_host.c:457` `void fh_set_async(fh_host *h, int on)`
- `find_child` (function) `src/frame_host.c:461` `static int find_child(const fh_host *h, int parent, int token)`
- `token_seen_by` (function) `src/frame_host.c:469` `static int token_seen_by(const fh_host *h, int dest, int from)` -- Token a receiving frame knows `from` by: from's own token when it is a direct child, otherwise * that of the...
- `uid_of` (function) `src/frame_host.c:475` `static uint32_t uid_of(const fh_host *h, int id)`
- `post_op` (function) `src/frame_host.c:496` `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
- `apply_ops` (function) `src/frame_host.c:554` `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
- `fh_apply_top` (function) `src/frame_host.c:585` `void fh_apply_top(fh_host *h, const tab_page *page)`
- `tick_frame` (function) `src/frame_host.c:593` `static int tick_frame(fh_host *h, int i, int elapsed_ms)` -- One frame's timers.
- `fh_set_geometry` (function) `src/frame_host.c:629` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
- `fh_tick` (function) `src/frame_host.c:652` `int fh_tick(fh_host *h, int elapsed_ms)`
- `fh_generation` (function) `src/frame_host.c:672` `unsigned fh_generation(const fh_host *h)`
- `fh_console` (function) `src/frame_host.c:674` `const fb_buffer *fh_console(const fh_host *h)`
- `fh_frame_view` (function) `src/frame_host.c:676` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
- `fh_engine_at` (function) `src/frame_host.c:690` `void *fh_engine_at(const fh_host *h, int i)`
- `fh_frame_engine` (function) `src/frame_host.c:694` `void *fh_frame_engine(const fh_host *h, const char *url)`
- `fh_frame_video` (function) `src/frame_host.c:702` `const char *fh_frame_video(const fh_host *h, const char *url)`
- `fh_set_window_hooks` (function) `src/frame_host.c:714` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
- `slot_of_uid` (function) `src/frame_host.c:721` `static int slot_of_uid(const fh_host *h, uint32_t uid)`
- `fh_frame_uid` (function) `src/frame_host.c:728` `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
- `fh_window_url` (function) `src/frame_host.c:736` `const char *fh_window_url(const fh_host *h, uint32_t uid)`
- `fh_window_click` (function) `src/frame_host.c:741` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
- `fh_window_click_at` (function) `src/frame_host.c:745` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
- `fh_window_mouse` (function) `src/frame_host.c:758` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
- `fh_window_key` (function) `src/frame_host.c:772` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
- `fh_set_port_hook` (function) `src/frame_host.c:787` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
- `fh_window_event` (function) `src/frame_host.c:794` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`

## src/freebug.c
Depends on: `include/freebug.h`
- `whole` (function) `src/freebug.c:5` `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);`
- `fb_buffer_init` (function) `src/freebug.c:15` `void fb_buffer_init(fb_buffer *b)`
- `fb_buffer_push` (function) `src/freebug.c:19` `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)`
- `fb_buffer_push_loc` (function) `src/freebug.c:23` `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,
                   ...`
- `fb_buffer_reset` (function) `src/freebug.c:78` `void fb_buffer_reset(fb_buffer *b)`
- `fb_buffer_free` (function) `src/freebug.c:91` `void fb_buffer_free(fb_buffer *b)`
- `fb_buffer_count` (function) `src/freebug.c:101` `size_t fb_buffer_count(const fb_buffer *b)`
- `fb_buffer_at` (function) `src/freebug.c:105` `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)`
- `fb_level_name` (function) `src/freebug.c:110` `const char *fb_level_name(int level)`

## src/freedom.c
Depends on: `include/dom_debug.h`, `include/download.h`, `include/ext_api.h`, `include/ext_host.h`, `include/fb_panes.h`, `include/frame_host.h`, `include/freebug.h`, `include/gpu_proc.h`, `include/hls.h`, `include/host_conf.h`, `include/hostblock.h`, `include/html_parse.h`, `include/identity.h`, `include/js_policy.h`, `include/link_nav.h`, `include/media_decoder.h`, `include/net_realm.h`, `include/page_view.h`, `include/perf_trace.h`, `include/prefetch.h`, `include/render_doc.h`, `include/render_policy.h`, `include/request_policy.h`, `include/secure_fetch.h`, `include/tab.h`, `include/text_shape.h`, `include/tls_impersonate.h`, `include/ui.h`, `include/url.h`, `include/webcaps.h`, `include/webext_store.h`, `include/webfont.h`, `include/webfont_load.h`, `include/wl_display.h`
- `print_usage` (function) `src/freedom.c:61` `static void print_usage(FILE *fp, const char *prog)`
- `is_https_url` (function) `src/freedom.c:91` `static int is_https_url(const char *s)`
- `is_http_url` (function) `src/freedom.c:95` `static int is_http_url(const char *s)`
- `is_overlay_http` (function) `src/freedom.c:100` `static int is_overlay_http(const char *s)` -- fprintf(fp, "  --dump-video-url: headless, print the first detected video source URL to stdout (no truncation)\n")...
- `now_us` (function) `src/freedom.c:156` `static uint64_t now_us(void)`
- `timings_ensure_init` (function) `src/freedom.c:162` `static void timings_ensure_init(void)`
- `timings_enabled` (function) `src/freedom.c:166` `static int timings_enabled(void)`
- `timings_dump` (function) `src/freedom.c:170` `static void timings_dump(void)`
- `hl_frame_top_msg` (function) `src/freedom.c:224` `static void hl_frame_top_msg(void *ctx, const char *data, size_t len)`
- `user_impersonate_enabled` (function) `src/freedom.c:245` `static int user_impersonate_enabled(void)`
- `read_file` (function) `src/freedom.c:252` `static char *read_file(const char *path, size_t *out_len)` -- User opt-in for TLS-impersonation blend: --impersonate or FREEDOM_IMPERSONATE=1.
- `headless_load_hosts` (function) `src/freedom.c:270` `static void headless_load_hosts(void)`
- `apply_identity` (function) `src/freedom.c:291` `static void apply_identity(sf_config *cfg)`
- `apply_as_gui` (function) `src/freedom.c:296` `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)`
- `is_blank_text` (function) `src/freedom.c:334` `static int is_blank_text(const char *s)` -- .js_mode       = mode, .host_in_js    = host[0] != '\0' && g_js_hosts != NULL && hb_is_allowlisted(g_js_hosts...
- `print_doc` (function) `src/freedom.c:347` `static void print_doc(const rd_doc *doc)` -- Writes the render document as deterministic, flowing plain text for a terminal and for an AI agent (content as data...
- `print_console` (function) `src/freedom.c:436` `static void print_console(const fb_buffer *log)` -- Prints the captured Freebug console (the developer-visible JS transcript) to stdout, one entry per line, prefixed...
- `print_dom` (function) `src/freedom.c:453` `static void print_dom(const rd_doc *doc)` -- Prints the paint-ready render tree (dom_debug) to stdout.
- `print_dom_css` (function) `src/freedom.c:468` `static void print_dom_css(const rd_doc *doc)` -- Prints the CSS property inspector (dd_format_css) to stdout.
- `headless_hop_ends` (function) `src/freedom.c:485` `static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, lon...`
- `gets` (function) `src/freedom.c:503` `* gate a click gets (https-only, no downgrade, no foreign scheme), so relative * subresources work. Realm-routed...`
- `headless_fetch_hop` (function) `src/freedom.c:507` `static int headless_fetch_hop(void *ctx, const char *method, const char *url,
                   ...` -- tab_fetch_fn for the headless renderer: a policy-checked subresource fetch for page XHR/fetch and external <script...
- `headless_fetch` (function) `src/freedom.c:622` `static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_...`
- `foldback_cookies` (function) `src/freedom.c:633` `static void foldback_cookies(const char *url, const char *jar)` -- Folds a page's document.cookie jar ("a=1; b=2") back into the ephemeral network * jar, one pair at a time, so JS-set...
- `print_css_drops` (function) `src/freedom.c:657` `static void print_css_drops(const char *html, size_t len)` -- Prints the author-CSS drop report for `html`, sorted by occurrence count.
- `hl_font_stash_free` (function) `src/freedom.c:702` `static void hl_font_stash_free(hl_font_stash *s)`
- `hl_css_sink` (function) `src/freedom.c:715` `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...` -- tab_css_sink_fn for headless: retains served 2xx CSS bodies (serial and pool paths alike) with an absolute https...
- `hl_font_fetch` (function) `src/freedom.c:752` `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...` -- wf_fetch_fn around the headless policy gate (font bytes download like any * other subresource of this page). data...
- `render_page` (function) `src/freedom.c:788` `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
- `pool` (function) `src/freedom.c:864` `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
- `first` (function) `src/freedom.c:878` `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
- `only` (function) `src/freedom.c:950` `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
- `sf_reason` (function) `src/freedom.c:1076` `static const char *sf_reason(sf_status ss)`
- `fetch_and_render_one` (function) `src/freedom.c:1098` `static int fetch_and_render_one(const char *url, char **out_nav)` -- Fetches one url with secure_fetch and renders the result.
- `BLOCKED` (function) `src/freedom.c:1141` `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
- `elsewhere` (function) `src/freedom.c:1193` `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
- `parent` (function) `src/freedom.c:1219` `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
- `run_headless` (function) `src/freedom.c:1261` `static int run_headless(const char *target)`
- `video_fetch_with_fallback` (function) `src/freedom.c:1298` `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...` -- Fetches a URL with TLS fallbacks (PQ-hybrid -> classical KE -> allowlisted insecure), same chain as...
- `run_dump_video` (function) `src/freedom.c:1409` `static int run_dump_video(const char *url)` -- -dump-video handler: fetches a video URL and writes the stream to a file * or stdout.
- `run_ext_backgrounds` (function) `src/freedom.c:1430` `static int run_ext_backgrounds(long ms)` -- -ext-backgrounds=MS: runs the user's extension backgrounds for MS milliseconds and reports what * they printed...
- `main` (function) `src/freedom.c:1477` `int main(int argc, char **argv)`

## src/gl_wire.c
Depends on: `include/gl_wire.h`
- `any_of` (function) `src/gl_wire.c:105` `static int any_of(uint32_t v, const uint32_t *set, size_t n)`
- `in_set` (function) `src/gl_wire.c:112` `static int in_set(char k, uint32_t v)`
- `feedback` (function) `src/gl_wire.c:115` `* transform feedback (out of scope) */ case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);`
- `arg_ok` (function) `src/gl_wire.c:155` `static glw_status arg_ok(char k, uint32_t v)`
- `rd32` (function) `src/gl_wire.c:174` `static uint32_t rd32(const uint8_t *p)`
- `wr32` (function) `src/gl_wire.c:177` `static void wr32(uint8_t *p, uint32_t v)`
- `glw_image_bytes` (function) `src/gl_wire.c:181` `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type)`
- `glw_uniform_comps` (function) `src/gl_wire.c:206` `uint32_t glw_uniform_comps(uint32_t kind)`
- `glw_is_query` (function) `src/gl_wire.c:211` `int glw_is_query(uint16_t op)`
- `has_nul` (function) `src/gl_wire.c:213` `static int has_nul(const uint8_t *b, uint32_t n)`
- `blob_ok` (function) `src/gl_wire.c:219` `static glw_status blob_ok(const glw_cmd *c)` -- uint32_t glw_uniform_comps(uint32_t kind) { static const uint8_t C[GLW_UKIND_COUNT] = { 1, 2, 3, 4, 1, 2, 3, 4, 4...
- `glw_next` (function) `src/gl_wire.c:245` `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out)`
- `glw_read_hdr` (function) `src/gl_wire.c:280` `glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out)`
- `glw_write_hdr` (function) `src/gl_wire.c:291` `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h)`
- `glw_check` (function) `src/gl_wire.c:295` `glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries)`
- `grow` (function) `src/gl_wire.c:311` `static int grow(uint8_t **buf, size_t *cap, size_t need)`
- `glw_append` (function) `src/gl_wire.c:322` `glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                     ...`
- `glw_reply_next` (function) `src/gl_wire.c:343` `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out)`
- `glw_reply_append` (function) `src/gl_wire.c:359` `glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,...`

## src/gpu_exec.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`
- `process` (function) `src/gpu_exec.c:3` `* the GPU process (or in-process in its test). Page ids are never GL names: each context maps * them through its own...`
- `has_ext` (function) `src/gpu_exec.c:49` `static int has_ext(const char *list, const char *name)`
- `gpu_exec_open` (function) `src/gpu_exec.c:57` `gpu_exec *gpu_exec_open(void)`
- `ctx_free` (function) `src/gpu_exec.c:76` `static void ctx_free(gpu_exec *x, gctx *c)`
- `gpu_exec_close` (function) `src/gpu_exec.c:88` `void gpu_exec_close(gpu_exec *x)`
- `canvas_storage` (function) `src/gpu_exec.c:96` `static int canvas_storage(gctx *c, uint32_t w, uint32_t h)` -- } eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); if (c->live) eglDestroyContext(x->dpy...
- `ctx_get` (function) `src/gpu_exec.c:123` `static gctx *ctx_get(gpu_exec *x, const glw_hdr *h)`
- `raise_err` (function) `src/gpu_exec.c:154` `static void raise_err(gctx *c, GLenum e)`
- `obj` (function) `src/gpu_exec.c:157` `static GLuint obj(gctx *c, int k, uint32_t id)` -- return c; } if (!eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c->egl)) return NULL; if (c->w != (h->w ?...
- `fbits` (function) `src/gpu_exec.c:163` `static float fbits(uint32_t v)`
- `reply` (function) `src/gpu_exec.c:165` `static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uin...`
- `attribs_backed` (function) `src/gpu_exec.c:182` `static int attribs_backed(gctx *c)`
- `elements_backed` (function) `src/gpu_exec.c:193` `static int elements_backed(gctx *c)`
- `do_uniform` (function) `src/gpu_exec.c:200` `static void do_uniform(gctx *c, const glw_cmd *m)`
- `name_of` (function) `src/gpu_exec.c:233` `static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1])` -- case GLW_U4I: glUniform4iv(u->loc, n, i); break; case GLW_UM2: glUniformMatrix2fv(u->loc, n, tr, f); break; case...
- `read_rgba` (function) `src/gpu_exec.c:239` `static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out)` -- case GLW_U3UI: glUniform3uiv(u->loc, n, ui); break; case GLW_U4UI: glUniform4uiv(u->loc, n, ui); break; default...
- `present` (function) `src/gpu_exec.c:252` `static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq)`
- `fbo_target_bind` (function) `src/gpu_exec.c:275` `static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id)`
- `take_error` (function) `src/gpu_exec.c:286` `static GLenum take_error(gctx *c)` -- return rc; } static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id) { GLuint n = id ? obj(c, K_FBO...
- `gpu_exec_run` (function) `src/gpu_exec.c:293` `int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap)`

## src/gpu_proc.c
Depends on: `include/gl_wire.h`, `include/gpu_proc.h`, `include/os_sandbox.h`
- `wr_all` (function) `src/gpu_proc.c:24` `static int wr_all(int fd, const void *b, size_t n)`
- `rd_all` (function) `src/gpu_proc.c:35` `static int rd_all(int fd, void *b, size_t n)`
- `confine` (function) `src/gpu_proc.c:52` `static int confine(void)` -- Confinement before the driver loads.
- `denylist` (function) `src/gpu_proc.c:55` `* seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */ (void)os_no_dump();`
- `gpu_proc_main` (function) `src/gpu_proc.c:75` `void gpu_proc_main(int in_fd, int out_fd)`
- `gpu_client_new` (function) `src/gpu_proc.c:115` `gpu_client *gpu_client_new(const char *exe)`
- `gpu_client_reset` (function) `src/gpu_proc.c:128` `void gpu_client_reset(gpu_client *g)`
- `gpu_client_free` (function) `src/gpu_proc.c:140` `void gpu_client_free(gpu_client *g)`
- `spawn` (function) `src/gpu_proc.c:147` `static int spawn(gpu_client *g)`
- `now_ms` (function) `src/gpu_proc.c:173` `static int64_t now_ms(void)`
- `rd_deadline` (function) `src/gpu_proc.c:180` `static int rd_deadline(int fd, void *b, size_t n, int64_t deadline)` -- close(b[1]); g->pid = p; g->to = a[1]; g->from = b[0]; return 0; } static int64_t now_ms(void) { struct timespec t...
- `gpu_client_exec` (function) `src/gpu_proc.c:198` `gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                    ...`

## src/grid_tracks.c
Depends on: `include/css.h`, `include/grid_tracks.h`
- `track_of` (function) `src/grid_tracks.c:15` `static gtk_track track_of(gtk_mode mode, double avail, const int *track, const int *minv,
       ...`
- `track_reads` (function) `src/grid_tracks.c:47` `static unsigned track_reads(gtk_mode mode, gtk_track t)` -- } else if (t == CSS_TRACK_MAX_CONTENT) { r.lo = r.hi = SK_MAX; } else if (t > 0 && t <= CSS_LEN_MAX) { r.lo = r.hi =...
- `gtk_needs` (function) `src/grid_tracks.c:55` `unsigned gtk_needs(gtk_mode mode, const int *track, const int *minv, size_t ntrack, size_t ncols,...`
- `min_ask` (function) `src/grid_tracks.c:64` `static double min_ask(const gtk_item *it, size_kind lo)` -- if (t.lo == SK_MAX || t.hi == SK_MAX || t.hi == SK_AUTO) need |= 2u; if (t.hi == SK_FR && mode == GTK_MAX_CONTENT)...
- `span_of` (function) `src/grid_tracks.c:70` `static size_t span_of(const gtk_item *it, size_t ncols)`
- `spanning_item` (function) `src/grid_tracks.c:77` `static void spanning_item(const gtk_track *t, const gtk_item *it, size_t sp, double gap,
        ...` -- An item across several tracks (11.5 steps 3 and 4): what its tracks do not already hold goes to the * intrinsic...
- `fr_size` (function) `src/grid_tracks.c:109` `static double fr_size(const gtk_track *t, const double *base, size_t n, double space)` -- if (limit[i] < base[i]) limit[i] = base[i]; } } if (nhi != 0) return;                        /* a flexible track...
- `grow_to_limits` (function) `src/grid_tracks.c:127` `static void grow_to_limits(double *base, const double *limit, size_t n, double free_px)`
- `gtk_columns` (function) `src/grid_tracks.c:143` `double gtk_columns(gtk_mode mode, double avail, size_t ncols, double gap,
                   cons...`

## src/group_index.c
Depends on: `include/group_index.h`
- `key_ok` (function) `src/group_index.c:6` `static int key_ok(int k, size_t nkeys)`
- `gi_build` (function) `src/group_index.c:10` `size_t gi_build(const int *keys, size_t n, size_t nkeys, size_t *offs, size_t *items)`

## src/header_ops.c
Depends on: `include/header_ops.h`
- `low` (function) `src/header_ops.c:7` `static char low(char c)`
- `same` (function) `src/header_ops.c:9` `static int same(const char *a, size_t n, const char *b, size_t m)`
- `in_list` (function) `src/header_ops.c:15` `static int in_list(const char *const *l, size_t n, const char *name, size_t len)`
- `name_ok` (function) `src/header_ops.c:22` `static int name_ok(const char *s, size_t n)`
- `ho_allowed` (function) `src/header_ops.c:32` `int ho_allowed(ho_side side, char op, const char *name, size_t len)`
- `ho_add` (function) `src/header_ops.c:44` `int ho_add(char *block, size_t cap, ho_side side, char op, const char *name, size_t nl,
         ...`
- `ho_next` (function) `src/header_ops.c:67` `int ho_next(const char **p, ho_op *out)`
- `ho_removes` (function) `src/header_ops.c:83` `int ho_removes(const char *block, const char *name)`
- `ho_merge` (function) `src/header_ops.c:89` `void ho_merge(char *dst, size_t cap, const char *src, int same_ext)`
- `line_at` (function) `src/header_ops.c:110` `static const char *line_at(const char *s, size_t *name_len)` -- while ((same_ext || q < before) && ho_next(&q, &d)) { if (!same(d.name, d.name_len, s.name, s.name_len)) continue...
- `ho_apply` (function) `src/header_ops.c:118` `char *ho_apply(const char *lines, const char *block)`
- `ho_value` (function) `src/header_ops.c:158` `long ho_value(const char *lines, const char *name, char *out, size_t cap)`

## src/hit_stack.c
Depends on: `include/hit_stack.h`
- `is_layer` (function) `src/hit_stack.c:14` `static int is_layer(const hs_elem *e)`
- `chain_of` (function) `src/hit_stack.c:18` `static void chain_of(const hs_elem *e, size_t i, hs_chain *c)` -- The keys of e[i], outermost first.
- `key_cmp` (function) `src/hit_stack.c:42` `static int key_cmp(const hs_key *a, const hs_key *b)`
- `over` (function) `src/hit_stack.c:49` `static int over(const hs_chain *a, const hs_chain *b)` -- const hs_elem *l = &e[up[j]]; int z = l->has_z ? l->z : 0; c->k[c->n++] = (hs_key){ z < 0 ?
- `inside` (function) `src/hit_stack.c:57` `static int inside(const hs_elem *e, double px, double py)`
- `targetable` (function) `src/hit_stack.c:62` `static int targetable(const hs_elem *e, size_t i, double px, double py)`
- `hs_pick` (function) `src/hit_stack.c:75` `size_t hs_pick(const hs_elem *e, size_t n, double px, double py, dom_node_id *out, size_t cap)`

## src/hls.c
Depends on: `include/hls.h`, `include/request_policy.h`
- `last_char` (function) `src/hls.c:43` `static const char *last_char(const char *s, size_t n, int c)` -- Finds the last occurrence of character `c` in `s` (length `n`). * Returns NULL if not found.
- `name` (function) `src/hls.c:51` `* attr is the attribute name (e.g. "BANDWIDTH=");`
- `parse_attr_long` (function) `src/hls.c:53` `static int parse_attr_long(const char *attrs, const char *end,
                           const c...` -- Extracts a named attribute value from an #EXT-X-STREAM-INF attribute string. attr is the attribute name (e.g....
- `parse_attr_resolution` (function) `src/hls.c:67` `static void parse_attr_resolution(const char *attrs, const char *end,
                           ...` -- static int parse_attr_long(const char *attrs, const char *end, const char *attr, long *val) { size_t alen =...
- `hls_parse` (function) `src/hls.c:85` `hls_status hls_parse(const char *text, size_t len, hls_playlist **out)`
- `hls_select_variant` (function) `src/hls.c:215` `size_t hls_select_variant(const hls_playlist *pl, int max_w, int max_h)`
- `hls_resolve_url` (function) `src/hls.c:236` `size_t hls_resolve_url(const char *base_url, const char *segment_url,
                       char...`
- `hls_playlist_free` (function) `src/hls.c:266` `void hls_playlist_free(hls_playlist *pl)`
- `ts_sync_at` (function) `src/hls.c:281` `static int ts_sync_at(const unsigned char *b, size_t len, size_t off)` -- if (pl == NULL) return; for (size_t i = 0; i < pl->count; ++i) free(pl->segments[i].url); free(pl->segments); for...
- `hls_segment_payload` (function) `src/hls.c:290` `long hls_segment_payload(long http_code, const unsigned char *body, size_t len)`
- `https_authority` (function) `src/hls.c:309` `static int https_authority(const char *url, const char **a, size_t *alen)` -- The authority of an https URL ("host[:port]") as [*a, *a + *alen); 0 when the URL is not * https, has userinfo, or...
- `host_parts` (function) `src/hls.c:321` `static int host_parts(const char *a, size_t alen, char host[HLS_HOST_MAX], char site[HLS_HOST_MAX...` -- Lowercased host (no port), its parent (everything after the first label) and its * registrable domain; 0 when the...
- `authority_seen_before` (function) `src/hls.c:338` `static int authority_seen_before(const hls_playlist *pl, size_t i, const char *a, size_t alen)` -- size_t hl = colon != NULL ?
- `hls_mirror_url` (function) `src/hls.c:348` `size_t hls_mirror_url(const hls_playlist *pl, const char *seg_abs, size_t k,
                    ...`

## src/host_conf.c
Depends on: `include/host_conf.h`
- `add_dir` (function) `src/host_conf.c:15` `static void add_dir(hcf_dirs *out, const char *path)`
- `hcf_shipped_dir` (function) `src/host_conf.c:25` `int hcf_shipped_dir(const char *exe, char *out, size_t cap)`
- `hcf_search_dirs` (function) `src/host_conf.c:41` `void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out)`
- `hcf_search_dirs_from_env` (function) `src/host_conf.c:54` `void hcf_search_dirs_from_env(hcf_dirs *out)`
- `read_conf` (function) `src/host_conf.c:63` `static char *read_conf(const char *dir, const char *name)` -- } char shipped[HCF_PATH_MAX]; if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0) add_dir(out, shipped); } void...
- `load_into` (function) `src/host_conf.c:84` `static void load_into(hb_set *s, const char *dir, const char *name, hb_list list)`
- `hcf_load_filter` (function) `src/host_conf.c:91` `hb_set *hcf_load_filter(const hcf_dirs *dirs)`
- `hcf_load_allowlist` (function) `src/host_conf.c:102` `hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname)`

## src/hostblock.c
Depends on: `include/hostblock.h`, `include/util.h`
- `table_probe` (function) `src/hostblock.c:39` `static size_t table_probe(const hb_table *t, const char *key, size_t klen)` -- Finds the slot for key (length klen) in t, which must have a free slot.
- `table_grow` (function) `src/hostblock.c:50` `static int table_grow(hb_table *t, size_t newcap)` -- Finds the slot for key (length klen) in t, which must have a free slot.
- `table_insert` (function) `src/hostblock.c:72` `static int table_insert(hb_table *t, const char *key, size_t klen)` -- Inserts key (length klen) into t, deduping.
- `table_contains` (function) `src/hostblock.c:93` `static int table_contains(const hb_table *t, const char *key)`
- `listed` (function) `src/hostblock.c:100` `static int listed(const hb_set *s, hb_list list, const char *key)` -- memcpy(copy, key, klen); copy[klen] = '\0'; t->slots[i] = copy; t->count++; return 0; } static int...
- `table_free` (function) `src/hostblock.c:104` `static void table_free(hb_table *t)`
- `lower` (function) `src/hostblock.c:113` `static char lower(char c)`
- `is_ip_token` (function) `src/hostblock.c:119` `static int is_ip_token(const char *s, size_t n)` -- A token made only of digits, '.' and ':' is an IP literal (v4 or v6), not a * domain.
- `is_domain_char` (function) `src/hostblock.c:128` `static int is_domain_char(char c)` -- A token made only of digits, '.' and ':' is an IP literal (v4 or v6), not a * domain.
- `hb_new` (function) `src/hostblock.c:150` `hb_set *hb_new(void)`
- `hb_free` (function) `src/hostblock.c:155` `void hb_free(hb_set *s)`
- `hb_load` (function) `src/hostblock.c:164` `hb_status hb_load(hb_set *s, const char *text, hb_list list)`
- `hb_check` (function) `src/hostblock.c:203` `hb_decision hb_check(const hb_set *s, const char *host)`
- `hb_check_subresource` (function) `src/hostblock.c:228` `hb_decision hb_check_subresource(const hb_set *s, const char *host, int page_trusted)`
- `hb_is_allowlisted` (function) `src/hostblock.c:233` `int hb_is_allowlisted(const hb_set *s, const char *host)`
- `hb_each` (function) `src/hostblock.c:253` `void hb_each(const hb_set *s, hb_list list, hb_visit fn, void *ctx)`
- `hb_lists` (function) `src/hostblock.c:261` `int hb_lists(const hb_set *s, hb_list list, const char *host)`
- `count_one` (function) `src/hostblock.c:268` `static int count_one(void *ctx, const char *domain)`
- `hb_count` (function) `src/hostblock.c:274` `size_t hb_count(const hb_set *s, hb_list list)`

## src/hostedit.c
Depends on: `include/hostedit.h`
- `he_lower` (function) `src/hostedit.c:12` `static char he_lower(char c)`
- `is_label_char` (function) `src/hostedit.c:16` `static int is_label_char(char c)`
- `valid_host` (function) `src/hostedit.c:22` `static int valid_host(const char *host, size_t n)` -- #include "hostedit.h" #include <string.h> static char he_lower(char c) { return (c >= 'A' && c <= 'Z') ?
- `he_make_line` (function) `src/hostedit.c:41` `he_status he_make_line(const char *host, char *out, size_t cap)`
- `is_ip_token` (function) `src/hostedit.c:67` `static int is_ip_token(const char *ts, const char *te)` -- True if the token looks like an IPv4 dotted-quad / contains only digits and dots * (matches hostblock's is_ip_token...
- `he_scan` (function) `src/hostedit.c:80` `static int he_scan(const char *text, int (*fn)(const char *, size_t, void *), void *ctx)` -- Visits each domain token (non-comment, non-IP) of a hosts-format text in document order, calling fn(ts, tl, ctx).
- `has_host_cb` (function) `src/hostedit.c:106` `static int has_host_cb(const char *ts, size_t tl, void *ctx)`
- `he_text_has_host` (function) `src/hostedit.c:110` `int he_text_has_host(const char *text, const char *host)`
- `emit` (function) `src/hostedit.c:116` `static int emit(char *out, size_t cap, size_t *n, const char *s, size_t l)` -- } return 0; } static int has_host_cb(const char *ts, size_t tl, void *ctx) { return token_eq_host(ts, ts + tl...
- `is_blank` (function) `src/hostedit.c:124` `static int is_blank(char c)`
- `he_rewrite` (function) `src/hostedit.c:126` `he_status he_rewrite(const char *text, const char *host, he_edit op, char *out, size_t cap)`
- `contains_ci` (function) `src/hostedit.c:170` `static int contains_ci(const char *hs, size_t hl, const char *needle)` -- n = start; out[n] = '\0'; } else if (emit(out, cap, &n, p + from, end - from) != 0) { return HE_ERR_RANGE; } p +=...
- `starts_with_ci` (function) `src/hostedit.c:183` `static int starts_with_ci(const char *hs, size_t hl, const char *pfx)`
- `suggest_cb` (function) `src/hostedit.c:199` `static int suggest_cb(const char *ts, size_t tl, void *vctx)`
- `he_suggest` (function) `src/hostedit.c:219` `int he_suggest(const char *text, const char *query,
               char results[][HE_MAX_HOST + 1...`
- `he_cdn_kind` (function) `src/hostedit.c:228` `he_cdn_kind_t he_cdn_kind(const char *url)`

## src/html_parse.c
Depends on: `include/dom.h`, `include/html_parse.h`, `include/util.h`
- `dup_bytes` (function) `src/html_parse.c:27` `static char *dup_bytes(const lxb_char_t *src, size_t len)`
- `node_next` (function) `src/html_parse.c:37` `static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root)` -- }; /* --- helpers --- static char *dup_bytes(const lxb_char_t *src, size_t len) { if (len == (size_t)-1) return...
- `attr_is_event_handler` (function) `src/html_parse.c:47` `static int attr_is_event_handler(const lxb_dom_attr_t *attr)`
- `node_is_script` (function) `src/html_parse.c:54` `static int node_is_script(const lxb_dom_node_t *node)`
- `strip_scripts` (function) `src/html_parse.c:60` `static void strip_scripts(lxb_html_document_t *document)`
- `type_is` (function) `src/html_parse.c:100` `static int type_is(const lxb_char_t *t, size_t len, const char *word)` -- HTML "the script element": type="module" (ASCII case-insensitive, whitespace * stripped) is an ES module; nothing...
- `type_is_module` (function) `src/html_parse.c:117` `static int type_is_module(const lxb_char_t *t, size_t len)`
- `type_is_javascript` (function) `src/html_parse.c:124` `static int type_is_javascript(const lxb_char_t *t, size_t len)` -- HTML "JavaScript MIME type essence match": the type's essence (parameters dropped, as Gecko does) is one of the...
- `script_classify` (function) `src/html_parse.c:139` `static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t *...`
- `hp_extract_script_list` (function) `src/html_parse.c:180` `hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count)` -- Collects each executable <script> as its own entry, in document order: inline source for classic inline scripts, the...
- `lxb_dom_element_has_attribute` (function) `src/html_parse.c:251` `&& lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);`
- `hp_free_scripts` (function) `src/html_parse.c:259` `void hp_free_scripts(hp_script *scripts, size_t count)`
- `attr_has_token_ci` (function) `src/html_parse.c:272` `static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle)` -- Whitespace-separated token test over a length-delimited attribute value, ASCII case-insensitive: rel="preload...
- `link_is_stylesheet` (function) `src/html_parse.c:293` `static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
     ...` -- A stylesheet <link>: rel token "stylesheet" and not "alternate"; a non-empty href.
- `hp_extract_stylesheets` (function) `src/html_parse.c:312` `hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count)`
- `hp_free_stylesheets` (function) `src/html_parse.c:341` `void hp_free_stylesheets(hp_stylesheet *sheets, size_t count)`
- `strip_event_handlers` (function) `src/html_parse.c:347` `static void strip_event_handlers(lxb_html_document_t *document)`
- `hp_config_default` (function) `src/html_parse.c:370` `hp_config hp_config_default(void)`
- `hp_validate_input` (function) `src/html_parse.c:379` `hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg)`
- `hp_parse` (function) `src/html_parse.c:389` `hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out)`
- `hp_element_count` (function) `src/html_parse.c:425` `size_t hp_element_count(const hp_document *doc)`
- `hp_script_count` (function) `src/html_parse.c:435` `size_t hp_script_count(const hp_document *doc)`
- `hp_event_handler_count` (function) `src/html_parse.c:445` `size_t hp_event_handler_count(const hp_document *doc)`
- `hp_extract_text` (function) `src/html_parse.c:461` `char *hp_extract_text(const hp_document *doc, size_t *out_len)`
- `hp_get_title` (function) `src/html_parse.c:480` `char *hp_get_title(const hp_document *doc, size_t *out_len)`
- `hp_free` (function) `src/html_parse.c:495` `void hp_free(char *buf)`
- `hp_document_free` (function) `src/html_parse.c:499` `void hp_document_free(hp_document *doc)`
- `hp_document_root` (function) `src/html_parse.c:505` `const void *hp_document_root(const hp_document *doc)`
- `hp_line_of` (function) `src/html_parse.c:510` `size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from)`

## src/http_cache.c
Depends on: `include/disk_store.h`, `include/http_cache.h`, `include/pq_seal.h`
- `days_in_month` (function) `src/http_cache.c:39` `static int days_in_month(int y, int m)`
- `days_from_civil` (function) `src/http_cache.c:46` `static long days_from_civil(int y, int m, int d)` -- #define HC_MAGIC      "FHC1\n" #define HC_NAME_HEX   64u #define HC_EVICT_EVERY 16u #define HC_MAX_AGE_CAP 31536000L...
- `hc_parse_http_date` (function) `src/http_cache.c:55` `time_t hc_parse_http_date(const char *s)`
- `cc_find` (function) `src/http_cache.c:74` `static int cc_find(const char *cc, const char *name, const char **val)` -- char mon[4] = ""; if (sscanf(c + 1, " %d %3s %d %d:%d:%d GMT", &d, mon, &y, &hh, &mm, &ss) != 6) return (time_t)-1...
- `cc_max_age` (function) `src/http_cache.c:92` `static int cc_max_age(const char *cc, long *out)` -- while (*p == ',' || *p == ' ' || *p == '\t') ++p; const char *e = p; while (*e != '\0' && *e != ',' && *e != '=' &&...
- `hc_storable` (function) `src/http_cache.c:107` `int hc_storable(long http_code, const hc_meta *m, size_t body_len)`
- `hc_lifetime` (function) `src/http_cache.c:115` `long hc_lifetime(const hc_meta *m)`
- `hc_classify` (function) `src/http_cache.c:136` `hc_class hc_classify(const hc_meta *m, time_t now)`
- `hex_of` (function) `src/http_cache.c:155` `static void hex_of(const uint8_t *b, size_t n, char *out)`
- `entry_path` (function) `src/http_cache.c:162` `static int entry_path(const hc_store *s, char kind, const char *partition, const char *url,
     ...` -- uint8_t    wrap[LS_KEY_LEN]; uint8_t    name_key[LS_KEY_LEN]; pqs_keys  *keys; unsigned   puts; pthread_mutex_t...
- `remove_entries` (function) `src/http_cache.c:180` `static void remove_entries(const char *dir)`
- `write_atomic` (function) `src/http_cache.c:192` `static int write_atomic(const char *path, const uint8_t *data, size_t len)`
- `read_file` (function) `src/http_cache.c:208` `static uint8_t *read_file(const char *path, size_t max, size_t *len)`
- `hc_open` (function) `src/http_cache.c:230` `hc_status hc_open(hc_store **out, const char *dir, const uint8_t wrap[LS_KEY_LEN])`
- `hc_close` (function) `src/http_cache.c:279` `void hc_close(hc_store *s)`
- `hc_body_free` (function) `src/http_cache.c:287` `void hc_body_free(uint8_t *body, size_t len)`
- `has_nl` (function) `src/http_cache.c:293` `static int has_nl(const char *s)`
- `meta_ok` (function) `src/http_cache.c:295` `static int meta_ok(const hc_meta *m)`
- `store_entry` (function) `src/http_cache.c:302` `static hc_status store_entry(hc_store *s, const char *path, const hc_meta *m,
                   ...` -- if (body == NULL) return; OPENSSL_cleanse(body, len); free(body); } static int has_nl(const char *s) { return...
- `load_entry` (function) `src/http_cache.c:327` `static hc_status load_entry(hc_store *s, const char *path, hc_meta *m, uint8_t **body,
          ...` -- memcpy(pt, head, (size_t)hn); if (body_len != 0) memcpy(pt + hn, body, body_len); uint8_t *blob = NULL; size_t bl =...
- `get_locked` (function) `src/http_cache.c:385` `static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta,
 ...`
- `evict` (function) `src/http_cache.c:396` `static void evict(hc_store *s)` -- return rc; } static hc_status get_locked(hc_store *s, const char *partition, const char *url, hc_meta *meta, uint8_t...
- `put_locked` (function) `src/http_cache.c:434` `static hc_status put_locked(hc_store *s, const char *partition, const char *url, const hc_meta *m...`
- `redirect_put_locked` (function) `src/http_cache.c:446` `static hc_status redirect_put_locked(hc_store *s, const char *from, const char *to, time_t now)`
- `redirect_get_locked` (function) `src/http_cache.c:459` `static hc_status redirect_get_locked(hc_store *s, const char *from, time_t now, char *out, size_t...`
- `hc_clear` (function) `src/http_cache.c:473` `void hc_clear(hc_store *s)`
- `hc_get` (function) `src/http_cache.c:480` `hc_status hc_get(hc_store *s, const char *partition, const char *url, hc_meta *meta,
            ...`
- `hc_put` (function) `src/http_cache.c:489` `hc_status hc_put(hc_store *s, const char *partition, const char *url, const hc_meta *meta,
      ...`
- `hc_redirect_put` (function) `src/http_cache.c:498` `hc_status hc_redirect_put(hc_store *s, const char *from, const char *to, time_t now)`
- `hc_redirect_get` (function) `src/http_cache.c:506` `hc_status hc_redirect_get(hc_store *s, const char *from, time_t now, char *out, size_t cap)`


Next: [API_p18.md](API_p18.md)
