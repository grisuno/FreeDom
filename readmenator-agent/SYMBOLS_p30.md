# Symbols (page 30 of 41)
Previous: [SYMBOLS_p29.md](SYMBOLS_p29.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `changed` | function | `src/textfield.c:57` | `static void changed(tf_field *f)` |
| `char_class` | enum | `src/textfield.c:192` | `` |
| `class_of` | function | `src/textfield.c:194` | `static char_class class_of(char ch)` |
| `edit_kind` | enum | `src/textfield.c:14` | `` |
| `erase` | function | `src/textfield.c:161` | `static void erase(tf_field *f, int dir)` |
| `history_free` | function | `src/textfield.c:40` | `static void history_free(struct tf_history *h)` |
| `place` | function | `src/textfield.c:173` | `static void place(tf_field *f, size_t pos, int extend)` |
| `remember` | function | `src/textfield.c:48` | `static void remember(tf_field *f, edit_kind kind)` |
| `reserve` | function | `src/textfield.c:82` | `static int reserve(tf_field *f, size_t len)` |
| `snap` | struct | `src/textfield.c:9` | `` |
| `splice` | function | `src/textfield.c:117` | `static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind k...` |
| `stack` | struct | `src/textfield.c:12` | `` |
| `stack_clear` | function | `src/textfield.c:29` | `static void stack_clear(stack *k)` |
| `stack_drop_oldest` | function | `src/textfield.c:22` | `static void stack_drop_oldest(stack *k)` |
| `stack_push` | function | `src/textfield.c:31` | `static void stack_push(stack *k, const tf_field *f)` |
| `tf_backspace` | function | `src/textfield.c:170` | `void tf_backspace(tf_field *f)` |
| `tf_clear` | function | `src/textfield.c:107` | `void tf_clear(tf_field *f)` |
| `tf_cursor` | function | `src/textfield.c:275` | `size_t tf_cursor(const tf_field *f)` |
| `tf_delete` | function | `src/textfield.c:171` | `void tf_delete(tf_field *f)` |
| `tf_edge` | function | `src/textfield.c:215` | `void tf_edge(tf_field *f, int dir, int extend)` |
| `tf_end` | function | `src/textfield.c:232` | `void tf_end(tf_field *f)` |
| `tf_free` | function | `src/textfield.c:64` | `void tf_free(tf_field *f)` |
| `tf_history` | struct | `src/textfield.c:16` | `` |
| `tf_home` | function | `src/textfield.c:231` | `void tf_home(tf_field *f)` |
| `tf_init` | function | `src/textfield.c:62` | `void tf_init(tf_field *f)` |
| `tf_insert` | function | `src/textfield.c:131` | `tf_status tf_insert(tf_field *f, char c)` |
| `tf_insert_text` | function | `src/textfield.c:138` | `tf_status tf_insert_text(tf_field *f, const char *s, size_t n)` |
| `tf_len` | function | `src/textfield.c:274` | `size_t tf_len(const tf_field *f)` |
| `tf_move` | function | `src/textfield.c:190` | `void tf_move(tf_field *f, long delta)` |
| `tf_pick_word` | function | `src/textfield.c:240` | `void tf_pick_word(tf_field *f, size_t pos)` |
| `tf_redo` | function | `src/textfield.c:271` | `int tf_redo(tf_field *f)` |
| `tf_select_all` | function | `src/textfield.c:234` | `void tf_select_all(tf_field *f)` |
| `tf_selection` | function | `src/textfield.c:109` | `int tf_selection(const tf_field *f, size_t *a, size_t *b)` |
| `tf_set` | function | `src/textfield.c:94` | `tf_status tf_set(tf_field *f, const char *s)` |
| `tf_step` | function | `src/textfield.c:178` | `void tf_step(tf_field *f, long delta, int extend)` |
| `tf_take` | function | `src/textfield.c:71` | `void tf_take(tf_field *dst, tf_field *src)` |
| `tf_text` | function | `src/textfield.c:273` | `const char *tf_text(const tf_field *f)` |
| `tf_to` | function | `src/textfield.c:224` | `void tf_to(tf_field *f, size_t pos, int extend)` |
| `tf_undo` | function | `src/textfield.c:270` | `int tf_undo(tf_field *f)` |
| `tf_word` | function | `src/textfield.c:201` | `void tf_word(tf_field *f, int dir, int extend)` |
| `travel` | function | `src/textfield.c:253` | `static int travel(tf_field *f, stack *from, stack *to)` |
| `v` | type_alias | `src/textfield.c:12` | `typedef struct stack { snap v[TF_UNDO_MAX];` |
| `bounded_len` | function | `src/tls_impersonate.c:25` | `static size_t bounded_len(const char *s, size_t max)` |
| `get_bytes` | function | `src/tls_impersonate.c:89` | `static void get_bytes(ti_rd *r, size_t cap, uint8_t **out, size_t *out_len)` |
| `get_str` | function | `src/tls_impersonate.c:103` | `static char *get_str(ti_rd *r, size_t cap)` |
| `get_u32` | function | `src/tls_impersonate.c:70` | `static uint32_t get_u32(ti_rd *r)` |
| `get_u64` | function | `src/tls_impersonate.c:80` | `static uint64_t get_u64(ti_rd *r)` |
| `get_u8` | function | `src/tls_impersonate.c:65` | `static uint8_t get_u8(ti_rd *r)` |
| `put_blob` | function | `src/tls_impersonate.c:53` | `static void put_blob(ti_wr *w, const uint8_t *b, size_t n)` |
| `put_u32` | function | `src/tls_impersonate.c:40` | `static void put_u32(ti_wr *w, uint32_t v)` |
| `put_u64` | function | `src/tls_impersonate.c:48` | `static void put_u64(ti_wr *w, uint64_t v)` |
| `put_u8` | function | `src/tls_impersonate.c:35` | `static void put_u8(ti_wr *w, uint8_t v)` |
| `ti_decode_req` | function | `src/tls_impersonate.c:140` | `int ti_decode_req(const uint8_t *in, size_t len, ti_req *out)` |
| `ti_decode_resp` | function | `src/tls_impersonate.c:196` | `int ti_decode_resp(const uint8_t *in, size_t len, ti_resp *out)` |
| `ti_encode_req` | function | `src/tls_impersonate.c:122` | `size_t ti_encode_req(const ti_req *r, uint8_t *out, size_t out_cap)` |
| `ti_encode_resp` | function | `src/tls_impersonate.c:177` | `size_t ti_encode_resp(const ti_resp *r, uint8_t *out, size_t out_cap)` |
| `ti_rd` | struct | `src/tls_impersonate.c:63` | `` |
| `ti_req_free` | function | `src/tls_impersonate.c:166` | `void ti_req_free(ti_req *r)` |
| `ti_resp_free` | function | `src/tls_impersonate.c:230` | `void ti_resp_free(ti_resp *r)` |
| `ti_should_impersonate` | function | `src/tls_impersonate.c:18` | `int ti_should_impersonate(int host_in_allowlist, int host_js_enabled,                           i...` |
| `ti_wr` | struct | `src/tls_impersonate.c:33` | `` |
| `valid_profile` | function | `src/tls_impersonate.c:116` | `static int valid_profile(int p)` |
| `layout_push` | function | `src/ui_layout.c:13` | `static int layout_push(ui_layout *lay, size_t offset, size_t len)` |
| `ui_clamp_scroll` | function | `src/ui_layout.c:99` | `size_t ui_clamp_scroll(size_t desired, size_t total_lines, size_t viewport_lines)` |
| `ui_layout_free` | function | `src/ui_layout.c:91` | `void ui_layout_free(ui_layout *lay)` |
| `ui_wrap_text` | function | `src/ui_layout.c:27` | `ui_status ui_wrap_text(const char *text, size_t len, size_t max_cols, ui_layout *out)` |
| `_POSIX_C_SOURCE` | macro | `src/url.c:9` | `#define _POSIX_C_SOURCE` |
| `append_query_encoded` | function | `src/url.c:229` | `static int append_query_encoded(char *out, size_t outsz, const char *src)` |
| `assumed` | function | `src/url.c:254` | `* assumed (the caller already routed whitespace to search). */ static int looks_like_host(const c...` |
| `build_search` | function | `src/url.c:320` | `static url_status build_search(url_search_engine e, const char *query, char *out, size_t outsz)` |
| `cat_checked` | function | `src/url.c:40` | `static int cat_checked(char *out, size_t outsz, const char *src)` |
| `ci_prefix` | function | `src/url.c:20` | `static int ci_prefix(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/url.c:672` | `static url_status copy_bounded(char *out, size_t outsz, const char *a, size_t alen,              ...` |
| `copy_checked` | function | `src/url.c:32` | `static int copy_checked(char *out, size_t outsz, const char *src)` |
| `dir_len` | function | `src/url.c:159` | `static size_t dir_len(const char *base)` |
| `host_equals` | function | `src/url.c:405` | `static int host_equals(const url_parts *p, const char *want)` |
| `is_space` | function | `src/url.c:218` | `static int is_space(int c)` |
| `is_unreserved` | function | `src/url.c:222` | `static int is_unreserved(int c)` |
| `ncat_checked` | function | `src/url.c:49` | `static int ncat_checked(char *out, size_t outsz, const char *src, size_t n)` |
| `out_pop_segment` | function | `src/url.c:102` | `static void out_pop_segment(char *out, size_t *olen)` |
| `query_find_q` | function | `src/url.c:420` | `static const char *query_find_q(const char *search, size_t len, size_t *vlen)` |
| `se_of` | function | `src/url.c:312` | `static const se_row *se_of(url_search_engine e)` |
| `se_row` | struct | `src/url.c:303` | `` |
| `split_tail` | function | `src/url.c:727` | `static void split_tail(const char *rem, url_parts *out)` |
| `url_authority_len` | function | `src/url.c:91` | `size_t url_authority_len(const char *url)` |
| `url_document` | function | `src/url.c:832` | `int url_document(const char *requested, const char *final_url, char *out, size_t cap)` |
| `url_extract_userinfo` | function | `src/url.c:458` | `url_status url_extract_userinfo(const char *url, char *out, size_t outsz,                        ...` |
| `url_file_path` | function | `src/url.c:558` | `const char *url_file_path(const char *s)` |
| `url_has_scheme` | function | `src/url.c:59` | `int url_has_scheme(const char *s)` |
| `url_history_target` | function | `src/url.c:681` | `url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_is_extension` | function | `src/url.c:719` | `int url_is_extension(const char *s)` |
| `url_is_file` | function | `src/url.c:552` | `int url_is_file(const char *s)` |
| `url_is_https` | function | `src/url.c:73` | `int url_is_https(const char *s)` |
| `url_omnibox` | function | `src/url.c:326` | `url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz)` |
| `url_omnibox_engine` | function | `src/url.c:335` | `url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,       ...` |
| `url_remove_dot_segments` | function | `src/url.c:109` | `url_status url_remove_dot_segments(const char *path, char *out, size_t outsz)` |
| `url_resolve_extension` | function | `src/url.c:767` | `url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_file` | function | `src/url.c:562` | `url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_resolve_https` | function | `src/url.c:170` | `url_status url_resolve_https(const char *base, const char *ref,                              char...` |
| `url_resolve_page` | function | `src/url.c:808` | `url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz)` |
| `url_search_endpoint` | function | `src/url.c:316` | `const char *url_search_endpoint(url_search_engine e)` |
| `url_search_engine_host` | function | `src/url.c:318` | `const char *url_search_engine_host(url_search_engine e)` |
| `url_search_engine_name` | function | `src/url.c:317` | `const char *url_search_engine_name(url_search_engine e)` |
| `url_search_rewrite` | function | `src/url.c:438` | `url_status url_search_rewrite(const char *url, char *out, size_t outsz)` |
| `url_search_url` | function | `src/url.c:330` | `url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz)` |
| `url_serialize` | function | `src/url.c:815` | `url_status url_serialize(const char *url, char *out, size_t cap)` |
| `url_split` | function | `src/url.c:611` | `url_status url_split(const char *url, url_parts *out)` |
| `url_split_location` | function | `src/url.c:736` | `url_status url_split_location(const char *url, url_parts *out)` |
| `url_validate_https` | function | `src/url.c:80` | `url_status url_validate_https(const char *url)` |
| `is_click_id` | function | `src/url_clean.c:8` | `static int is_click_id(const char *name, size_t n)` |
| `rewrite` | function | `src/url_clean.c:20` | `static size_t rewrite(const char *url, char *out)` |
| `ucl_strip` | function | `src/url_clean.c:46` | `int ucl_strip(const char *url, char *out, size_t cap)` |
| `LX` | macro | `src/url_whatwg.c:11` | `#define LX(s)` |
| `MARK_N` | macro | `src/url_whatwg.c:43` | `#define MARK_N` |
| `contains` | function | `src/url_whatwg.c:60` | `static int contains(const char *s, size_t n, const char *pat, size_t pn)` |
| `emit` | function | `src/url_whatwg.c:128` | `static int emit(sink *k, const mark *m, uw_span *out)` |
| `enc` | type_alias | `src/url_whatwg.c:44` | `typedef struct mark { char raw[4], enc[10];` |
| `fill` | function | `src/url_whatwg.c:164` | `static uw_status fill(const lxb_url_t *url, const mark *m, uw_url *out)` |
| `has_lone` | function | `src/url_whatwg.c:54` | `static int has_lone(const char *s, size_t n)` |
| `has_tuple_origin` | function | `src/url_whatwg.c:136` | `static int has_tuple_origin(const uw_span *proto)` |
| `is_hex` | function | `src/url_whatwg.c:46` | `static int is_hex(char c)` |
| `lone_percent` | function | `src/url_whatwg.c:50` | `static int lone_percent(const char *s, size_t n, size_t i)` |
| `mark` | struct | `src/url_whatwg.c:44` | `` |
| `mark_pick` | function | `src/url_whatwg.c:67` | `static int mark_pick(mark *m, const char *a, size_t an, const char *b, size_t bn)` |
| `marked` | function | `src/url_whatwg.c:86` | `static char *marked(const mark *m, const char *s, size_t n, size_t *out_n)` |
| `origin_of` | function | `src/url_whatwg.c:143` | `static int origin_of(uw_url *u, int nested)` |
| `parser_close` | function | `src/url_whatwg.c:206` | `static void parser_close(lxb_url_parser_t *p)` |
| `parser_open` | function | `src/url_whatwg.c:200` | `static lxb_url_parser_t *parser_open(void)` |
| `put` | function | `src/url_whatwg.c:16` | `static void put(sink *k, const char *d, size_t n)` |
| `sink` | struct | `src/url_whatwg.c:14` | `` |
| `sink_cb` | function | `src/url_whatwg.c:31` | `static lxb_status_t sink_cb(const lxb_char_t *data, size_t len, void *ctx)` |
| `unmark` | function | `src/url_whatwg.c:100` | `static void unmark(const mark *m, sink *k)` |
| `uw_free` | function | `src/url_whatwg.c:292` | `void uw_free(uw_url *u)` |
| `uw_parse` | function | `src/url_whatwg.c:212` | `uw_status uw_parse(const char *in, size_t in_len, const char *base, size_t base_len, uw_url *out)` |
| `uw_set` | function | `src/url_whatwg.c:241` | `uw_status uw_set(uw_url *u, uw_part part, const char *v, size_t n)` |
| `valid_utf8` | function | `src/url_whatwg.c:113` | `static int valid_utf8(const char *s, size_t n)` |
| `fill_bar` | function | `src/video_controls.c:18` | `static void fill_bar(double x, double y, double w, double bh, vcl_geom *g)` |
| `finite4` | function | `src/video_controls.c:9` | `static int finite4(double a, double b, double c, double d)` |
| `in_rect` | function | `src/video_controls.c:13` | `static int in_rect(const vcl_rect *r, double px, double py)` |
| `place_on` | function | `src/video_controls.c:78` | `static double place_on(const vcl_rect *line, double px)` |
| `take_room` | function | `src/video_controls.c:53` | `static int take_room(vcl_geom *g, double w)` |
| `vcl_add_buttons` | function | `src/video_controls.c:61` | `void vcl_add_buttons(vcl_geom *g, int sound, int full)` |
| `vcl_clamp_frac` | function | `src/video_controls.c:82` | `double vcl_clamp_frac(double f)` |
| `vcl_format_time` | function | `src/video_controls.c:152` | `size_t vcl_format_time(double seconds, char *buf, size_t cap)` |
| `vcl_hit` | function | `src/video_controls.c:87` | `vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,             ...` |
| `vcl_layout` | function | `src/video_controls.c:33` | `int vcl_layout(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_layout_audio` | function | `src/video_controls.c:41` | `int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g)` |
| `vcl_position` | function | `src/video_controls.c:143` | `double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total)` |
| `vcl_seg_duration` | function | `src/video_controls.c:107` | `double vcl_seg_duration(double d)` |
| `vcl_segment_at` | function | `src/video_controls.c:119` | `size_t vcl_segment_at(const hls_playlist *pl, double t, double *start)` |
| `vcl_segment_start` | function | `src/video_controls.c:135` | `double vcl_segment_start(const hls_playlist *pl, size_t idx)` |
| `vcl_total` | function | `src/video_controls.c:112` | `double vcl_total(const hls_playlist *pl)` |
| `vpk_first_video` | function | `src/video_pick.c:15` | `const char *vpk_first_video(const pv_view *v)` |
| `vpk_for_frame` | function | `src/video_pick.c:35` | `const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video)` |
| `vpk_own_player` | function | `src/video_pick.c:26` | `int vpk_own_player(const pv_view *v)` |
| `vsc_document` | function | `src/video_scan.c:11` | `int vsc_document(const char *body, size_t blen, char *out, size_t outsz)` |
| `bound` | function | `src/view_check.c:6` | `static int bound(int id, size_t n)` |
| `box_up` | function | `src/view_check.c:27` | `static int box_up(const pv_view *v, size_t i)` |
| `cont_up` | function | `src/view_check.c:28` | `static int cont_up(const pv_view *v, size_t i)` |
| `forest` | function | `src/view_check.c:9` | `static int forest(const pv_view *v, size_t n, int (*up)(const pv_view *, size_t))` |
| `vck_links` | function | `src/view_check.c:30` | `int vck_links(pv_view *v)` |
| `BIG` | macro | `src/wa_conv.c:11` | `#define BIG` |
| `H` | macro | `src/wa_conv.c:117` | `#define H(i)` |
| `cost` | function | `src/wa_conv.c:39` | `static size_t cost(int ch, size_t head, size_t tail)` |
| `fill` | type_alias | `src/wa_conv.c:12` | `typedef struct stage { size_t b, parts, at, fill;` |
| `gather` | function | `src/wa_conv.c:93` | `static void gather(const stage *g, const float *h, const float *x, float *yr, float *yi)` |
| `nstage` | type_alias | `src/wa_conv.c:20` | `typedef struct wa_conv { int ir_ch, wide, nstage;` |
| `spectrum` | function | `src/wa_conv.c:29` | `static void spectrum(wa_conv *v, const float *src, size_t n, size_t b, const float *tw, float *dst)` |
| `stage` | struct | `src/wa_conv.c:13` | `` |
| `turn` | function | `src/wa_conv.c:105` | `static void turn(wau_ctx *c, wa_conv *v, stage *g)` |
| `wa_conv` | struct | `src/wa_conv.c:21` | `` |
| `wa_conv_free` | function | `src/wa_conv.c:23` | `void wa_conv_free(wa_conv *v)` |
| `wa_conv_run` | function | `src/wa_conv.c:134` | `void wa_conv_run(wau_ctx *c, wa_node *nd)` |
| `wa_ir_ready` | function | `src/wa_conv.c:44` | `int wa_ir_ready(wau_ctx *c, wa_node *nd)` |
| `atan_unit` | function | `src/wa_dsp.c:37` | `static double atan_unit(double t)` |
| `cos_q` | function | `src/wa_dsp.c:17` | `static double cos_q(double r)` |
| `quarter` | function | `src/wa_dsp.c:23` | `static double quarter(double q)` |
| `scale2` | function | `src/wa_dsp.c:58` | `static double scale2(double m, int e)` |
| `sin_q` | function | `src/wa_dsp.c:12` | `static double sin_q(double r)` |
| `wad_atan2` | function | `src/wa_dsp.c:48` | `double wad_atan2(double y, double x)` |
| `wad_biquad` | function | `src/wa_dsp.c:128` | `void wad_biquad(int type, double f, double q, double g, double c[5])` |
| `wad_cos` | function | `src/wa_dsp.c:35` | `double wad_cos(double x)` |
| `wad_exp` | function | `src/wa_dsp.c:94` | `double wad_exp(double x)` |
| `wad_exp2` | function | `src/wa_dsp.c:67` | `double wad_exp2(double x)` |
| `wad_fft` | function | `src/wa_dsp.c:103` | `void wad_fft(float *re, float *im, size_t n, const float *tw, int inverse)` |
| `wad_log2` | function | `src/wa_dsp.c:76` | `double wad_log2(double x)` |
| `wad_pow` | function | `src/wa_dsp.c:93` | `double wad_pow(double a, double b)` |
| `wad_resample` | function | `src/wa_dsp.c:181` | `int wad_resample(const float *in, size_t n, double from, float *out, size_t m, double to)` |
| `wad_resampled` | function | `src/wa_dsp.c:179` | `size_t wad_resampled(size_t n, double from, double to)` |
| `wad_sin` | function | `src/wa_dsp.c:34` | `double wad_sin(double x)` |
| `wad_twiddle` | function | `src/wa_dsp.c:96` | `void wad_twiddle(float *tw, size_t n)` |
| `ANALYSER_BINS` | macro | `src/wa_nodes.c:11` | `#define ANALYSER_BINS` |
| `IIR_MAX` | macro | `src/wa_nodes.c:12` | `#define IIR_MAX` |
| `LOG2_10` | macro | `src/wa_nodes.c:10` | `#define LOG2_10` |
| `P` | macro | `src/wa_nodes.c:342` | `#define P(i)` |
| `azimuth` | function | `src/wa_nodes.c:302` | `static double azimuth(v3 rel, v3 fwd, v3 up)` |
| `build_wave` | function | `src/wa_nodes.c:43` | `static int build_wave(wau_ctx *c, float *t, const float *cosine, const float *sine, size_t n, int...` |
| `coeffs` | function | `src/wa_nodes.c:177` | `static void coeffs(const wau_ctx *c, const wa_node *nd, const float *pv, int i, double k[5])` |
| `cone_gain` | function | `src/wa_nodes.c:328` | `static double cone_gain(const wa_node *nd, v3 orient, v3 to)` |
| `cross` | function | `src/wa_nodes.c:295` | `static v3 cross(v3 a, v3 b)` |
| `curve_db` | function | `src/wa_nodes.c:368` | `static double curve_db(double x, double thr, double knee, double ratio)` |
| `db_to_gain` | function | `src/wa_nodes.c:14` | `static double db_to_gain(double db)` |
| `distance_gain` | function | `src/wa_nodes.c:316` | `static double distance_gain(const wa_node *nd, double d)` |
| `dot` | function | `src/wa_nodes.c:296` | `static double dot(v3 a, v3 b)` |
| `gain_to_db` | function | `src/wa_nodes.c:15` | `static double gain_to_db(double g)` |
| `is_flat` | function | `src/wa_nodes.c:175` | `static int is_flat(const wa_node *nd, unsigned mask)` |
| `pan_sample` | function | `src/wa_nodes.c:279` | `static void pan_sample(const wa_bus *in, float *l, float *r, int i, double pan, int stereo)` |
| `refresh_spectrum` | function | `src/wa_nodes.c:423` | `static int refresh_spectrum(wau_ctx *c, wa_node *nd)` |
| `run_analyser` | function | `src/wa_nodes.c:413` | `static void run_analyser(wa_node *nd)` |
| `run_biquad` | function | `src/wa_nodes.c:185` | `static void run_biquad(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_compressor` | function | `src/wa_nodes.c:375` | `static void run_compressor(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_gain` | function | `src/wa_nodes.c:515` | `static void run_gain(wa_node *nd, const float *g)` |
| `run_iir` | function | `src/wa_nodes.c:224` | `static void run_iir(wa_node *nd)` |
| `run_pan` | function | `src/wa_nodes.c:288` | `static void run_pan(wa_node *nd, const float *pan)` |
| `run_panner` | function | `src/wa_nodes.c:339` | `static void run_panner(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_script` | function | `src/wa_nodes.c:482` | `static void run_script(wa_node *nd)` |
| `run_shaper` | function | `src/wa_nodes.c:467` | `static void run_shaper(wa_node *nd)` |
| `settle` | function | `src/wa_nodes.c:183` | `static double settle(double v)` |
| `unit` | function | `src/wa_nodes.c:297` | `static v3 unit(v3 a)` |
| `v3` | struct | `src/wa_nodes.c:294` | `` |
| `wa_analyser_size` | function | `src/wa_nodes.c:408` | `void wa_analyser_size(wa_node *nd)` |
| `wa_delay_read` | function | `src/wa_nodes.c:151` | `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle)` |
| `wa_delay_write` | function | `src/wa_nodes.c:138` | `void wa_delay_write(wau_ctx *c, wa_node *nd)` |
| `wa_nodes_init` | function | `src/wa_nodes.c:17` | `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x)` |
| `wa_osc` | function | `src/wa_nodes.c:92` | `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b)` |
| `wa_transform` | function | `src/wa_nodes.c:521` | `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv)` |
| `wa_wave_ready` | function | `src/wa_nodes.c:75` | `int wa_wave_ready(wau_ctx *c, wa_node *nd)` |
| `wau_analyse` | function | `src/wa_nodes.c:445` | `int wau_analyse(wau_ctx *c, int id, int what, float *out, size_t n)` |
| `wau_iir` | function | `src/wa_nodes.c:211` | `int wau_iir(wau_ctx *c, int id, const double *ff, int nff, const double *fb, int nfb)` |
| `wau_reduction` | function | `src/wa_nodes.c:401` | `double wau_reduction(const wau_ctx *c, int id)` |
| `wau_response` | function | `src/wa_nodes.c:244` | `int wau_response(const wau_ctx *c, int id, const float *hz, float *mag, float *phase, size_t n)` |
| `wau_script_due` | function | `src/wa_nodes.c:497` | `int wau_script_due(const wau_ctx *c, int id)` |
| `wau_script_swap` | function | `src/wa_nodes.c:502` | `int wau_script_swap(wau_ctx *c, int id, float *in, const float *out)` |
| `wave_of` | function | `src/wa_nodes.c:82` | `static const float *wave_of(wau_ctx *c, const wa_node *nd)` |
| `widen` | function | `src/wa_nodes.c:124` | `static int widen(wau_ctx *c, wa_node *nd, int ch)` |
| `z` | type_alias | `src/wa_nodes.c:293` | `typedef struct v3 { double x, y, z;` |
| `advance` | function | `src/wa_param.c:65` | `static long advance(wa_param *p, long i, double t)` |
| `at_event` | function | `src/wa_param.c:47` | `static double at_event(wa_param *p, long i, double t)` |
| `clamp` | function | `src/wa_param.c:25` | `static double clamp(double v, double lo, double hi)` |
| `end_time` | function | `src/wa_param.c:27` | `static double end_time(const wa_ev *e)` |
| `held` | function | `src/wa_param.c:30` | `static double held(const wa_ev *e, double t)` |
| `insert` | function | `src/wa_param.c:142` | `static int insert(wa_param *p, wa_ev e, int over)` |
| `insert` | function | `src/wa_param.c:234` | `return insert(p, (wa_ev)` |
| `param_of` | function | `src/wa_param.c:136` | `static wa_param *param_of(const wau_ctx *c, int id, int p)` |
| `prune` | function | `src/wa_param.c:75` | `static void prune(wa_param *p, long i)` |
| `wa_param_free` | function | `src/wa_param.c:19` | `void wa_param_free(wa_param *p)` |
| `wa_param_init` | function | `src/wa_param.c:11` | `void wa_param_init(wa_param *p, double v, double lo, double hi)` |
| `wa_param_run` | function | `src/wa_param.c:82` | `void wa_param_run(wau_ctx *c, wa_node *nd, int pi, float *out, int *flat)` |
| `wau_param_cancel` | function | `src/wa_param.c:213` | `int wau_param_cancel(wau_ctx *c, int id, int pi, double t, int hold)` |
| `wau_param_event` | function | `src/wa_param.c:170` | `int wau_param_event(wau_ctx *c, int id, int pi, wau_event ev, double v, double t, double x, const...` |
| `wau_param_get` | function | `src/wa_param.c:201` | `double wau_param_get(const wau_ctx *c, int id, int pi)` |
| `wau_param_krate` | function | `src/wa_param.c:206` | `int wau_param_krate(wau_ctx *c, int id, int pi, int on)` |
| `wau_param_set` | function | `src/wa_param.c:193` | `int wau_param_set(wau_ctx *c, int id, int pi, double v)` |
| `WG_HDR` | macro | `src/wamr_glue.c:65` | `#define WG_HDR` |
| `configuration` | function | `src/wamr_glue.c:3` | `* configuration (WAMR_CFLAGS);` |
| `memcpy` | function | `src/wamr_glue.c:71` | `memcpy(p, &(size_t)` |
| `memcpy` | function | `src/wamr_glue.c:94` | `memcpy(q, &(size_t)` |
| `rt_of` | function | `src/wamr_glue.c:16` | `static wasm_module_inst_t rt_of(struct wasm_instance_t *inst)` |
| `wg_engine_new` | function | `src/wamr_glue.c:99` | `struct wasm_engine_t *wg_engine_new(size_t budget)` |
| `wg_free` | function | `src/wamr_glue.c:76` | `static void wg_free(void *ptr)` |
| `wg_heap_used` | function | `src/wamr_glue.c:109` | `size_t wg_heap_used(void)` |
| `wg_malloc` | function | `src/wamr_glue.c:67` | `static void *wg_malloc(unsigned int size)` |
| `wg_memory` | function | `src/wamr_glue.c:29` | `int wg_memory(struct wasm_instance_t *inst, uint8_t **base, size_t *size)` |
| `wg_memory_grow` | function | `src/wamr_glue.c:42` | `int64_t wg_memory_grow(struct wasm_instance_t *inst, uint32_t delta)` |
| `wg_prime_stack` | function | `src/wamr_glue.c:57` | `void wg_prime_stack(void)` |
| `wg_quiet` | function | `src/wamr_glue.c:53` | `void wg_quiet(void)` |
| `wg_realloc` | function | `src/wamr_glue.c:85` | `static void *wg_realloc(void *ptr, unsigned int size)` |
| `wg_set_budget` | function | `src/wamr_glue.c:20` | `int wg_set_budget(struct wasm_instance_t *inst, int instructions)` |
| `WA_MAX_DEPTH` | macro | `src/web_audio.c:11` | `#define WA_MAX_DEPTH` |
| `add` | function | `src/web_audio.c:55` | `static void add(float *d, const float *s, float k)` |
| `brought` | function | `src/web_audio.c:446` | `static const float *brought(const wau_ctx *c, const wa_conn *k, int *ch)` |
| `inputs` | function | `src/web_audio.c:205` | `static int inputs(const wa_node *nd)` |
| `link_nodes` | function | `src/web_audio.c:210` | `static int link_nodes(wau_ctx *c, wa_conn k, int dst)` |
| `link_nodes` | function | `src/web_audio.c:232` | `return link_nodes(c, (wa_conn)` |
| `node_free` | function | `src/web_audio.c:90` | `static void node_free(wau_ctx *c, wa_node *nd)` |
| `node_params` | function | `src/web_audio.c:125` | `static void node_params(const wau_ctx *c, wa_node *nd, double x)` |
| `outputs` | function | `src/web_audio.c:204` | `static int outputs(const wa_node *nd)` |
| `pull` | function | `src/web_audio.c:437` | `static void pull(wau_ctx *c, wa_node *nd, int params)` |
| `render_buffer` | function | `src/web_audio.c:378` | `static void render_buffer(wau_ctx *c, wa_node *nd, const float *pv)` |
| `render_source` | function | `src/web_audio.c:418` | `static void render_source(wau_ctx *c, wa_node *nd, const float *pv)` |
| `run_merger` | function | `src/web_audio.c:472` | `static void run_merger(wau_ctx *c, wa_node *nd)` |
| `run_node` | function | `src/web_audio.c:481` | `static void run_node(wau_ctx *c, wa_node *nd)` |
| `sample_at` | function | `src/web_audio.c:367` | `static float sample_at(const float *d, size_t n, double pos, double lo, double hi, int loop)` |
| `sum_input` | function | `src/web_audio.c:457` | `static int sum_input(wau_ctx *c, wa_node *nd, int in, wa_bus *to)` |
| `sweep` | function | `src/web_audio.c:519` | `static void sweep(wau_ctx *c)` |
| `wa_buf_drop` | function | `src/web_audio.c:35` | `void wa_buf_drop(wau_ctx *c, wa_buf *b)` |
| `wa_buf_new` | function | `src/web_audio.c:21` | `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate)` |
| `wa_bus_size` | function | `src/web_audio.c:42` | `int wa_bus_size(wa_bus *b, int ch)` |
| `wa_get` | function | `src/web_audio.c:13` | `wa_node *wa_get(const wau_ctx *c, int id)` |
| `wa_hold` | function | `src/web_audio.c:311` | `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n)` |
| `wa_mix` | function | `src/web_audio.c:58` | `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete)` |
| `wa_twiddle` | function | `src/web_audio.c:320` | `const float *wa_twiddle(wau_ctx *c, size_t n)` |
| `wau_connect` | function | `src/web_audio.c:231` | `int wau_connect(wau_ctx *c, int src, int out, int dst, int in)` |
| `wau_connect_param` | function | `src/web_audio.c:234` | `int wau_connect_param(wau_ctx *c, int src, int out, int dst, int param)` |
| `wau_data` | function | `src/web_audio.c:285` | `int wau_data(wau_ctx *c, int id, const float *const *plane, int ch, size_t n, double rate)` |
| `wau_disconnect` | function | `src/web_audio.c:238` | `int wau_disconnect(wau_ctx *c, int src, int out, int dst, int in, int param)` |
| `wau_ended` | function | `src/web_audio.c:361` | `int wau_ended(wau_ctx *c)` |
| `wau_free` | function | `src/web_audio.c:115` | `void wau_free(wau_ctx *c)` |
| `wau_new` | function | `src/web_audio.c:105` | `wau_ctx *wau_new(double rate, int ch)` |
| `wau_node` | function | `src/web_audio.c:159` | `int wau_node(wau_ctx *c, wau_kind k, int n, double x)` |
| `wau_render` | function | `src/web_audio.c:536` | `int wau_render(wau_ctx *c, float *const *out, size_t quanta)` |
| `wau_set` | function | `src/web_audio.c:260` | `int wau_set(wau_ctx *c, int id, wau_key k, double v)` |
| `wau_share` | function | `src/web_audio.c:331` | `int wau_share(wau_ctx *c, int dst, int src)` |
| `wau_start` | function | `src/web_audio.c:343` | `int wau_start(wau_ctx *c, int id, double when, double offset, double duration)` |
| `wau_stop` | function | `src/web_audio.c:354` | `int wau_stop(wau_ctx *c, int id, double when)` |
| `wau_time` | function | `src/web_audio.c:17` | `double wau_time(const wau_ctx *c)` |
| `FREEDOM_WEB_AUDIO_INTERNAL_H` | macro | `src/web_audio_internal.h:2` | `#define FREEDOM_WEB_AUDIO_INTERNAL_H` |
| `Q` | macro | `src/web_audio_internal.h:10` | `#define Q` |
| `WA_BANDS` | macro | `src/web_audio_internal.h:72` | `#define WA_BANDS` |
| `WA_FFT` | macro | `src/web_audio_internal.h:73` | `#define WA_FFT` |
| `WA_WAVE` | macro | `src/web_audio_internal.h:71` | `#define WA_WAVE` |
| `ch` | type_alias | `src/web_audio_internal.h:11` | `typedef struct wa_buf { int refs, ch;` |
| `looped` | type_alias | `src/web_audio_internal.h:26` | `typedef struct wa_node { int used, kind, orphan, busy, looped;` |
| `param` | type_alias | `src/web_audio_internal.h:24` | `typedef struct wa_conn { int src, out, in, param;` |
| `silent` | type_alias | `src/web_audio_internal.h:13` | `typedef struct wa_bus { int ch, cap, silent;` |
| `v0_ok` | type_alias | `src/web_audio_internal.h:14` | `typedef struct wa_ev { int type, v0_ok;` |
| `value` | type_alias | `src/web_audio_internal.h:16` | `typedef struct wa_param { double value;` |
| `wa_analyser_size` | function | `src/web_audio_internal.h:96` | `void wa_analyser_size(wa_node *nd);` |
| `wa_buf` | struct | `src/web_audio_internal.h:12` | `` |
| `wa_buf_drop` | function | `src/web_audio_internal.h:79` | `void wa_buf_drop(wau_ctx *c, wa_buf *b);` |
| `wa_buf_new` | function | `src/web_audio_internal.h:78` | `wa_buf *wa_buf_new(wau_ctx *c, int ch, size_t n, double rate);` |
| `wa_bus` | struct | `src/web_audio_internal.h:13` | `` |
| `wa_bus_size` | function | `src/web_audio_internal.h:76` | `int wa_bus_size(wa_bus *b, int ch);` |
| `wa_conn` | struct | `src/web_audio_internal.h:25` | `` |
| `wa_conv_free` | function | `src/web_audio_internal.h:99` | `void wa_conv_free(struct wa_conv *v);` |
| `wa_conv_run` | function | `src/web_audio_internal.h:100` | `void wa_conv_run(wau_ctx *c, wa_node *nd);` |
| `wa_delay_read` | function | `src/web_audio_internal.h:91` | `void wa_delay_read(wau_ctx *c, wa_node *nd, const float *pv, int in_cycle);` |
| `wa_delay_write` | function | `src/web_audio_internal.h:92` | `void wa_delay_write(wau_ctx *c, wa_node *nd);` |
| `wa_ev` | struct | `src/web_audio_internal.h:15` | `` |
| `wa_get` | function | `src/web_audio_internal.h:75` | `wa_node *wa_get(const wau_ctx *c, int id);` |
| `wa_hold` | function | `src/web_audio_internal.h:81` | `float *wa_hold(wau_ctx *c, wa_node *nd, size_t n);` |
| `wa_ir_ready` | function | `src/web_audio_internal.h:95` | `int wa_ir_ready(wau_ctx *c, wa_node *nd);` |
| `wa_mix` | function | `src/web_audio_internal.h:77` | `void wa_mix(wa_bus *dst, const float *src, int sch, int discrete);` |
| `wa_node` | struct | `src/web_audio_internal.h:27` | `` |
| `wa_nodes_init` | function | `src/web_audio_internal.h:89` | `int wa_nodes_init(wau_ctx *c, wa_node *nd, double x);` |
| `wa_osc` | function | `src/web_audio_internal.h:94` | `void wa_osc(wau_ctx *c, wa_node *nd, const float *hz, const float *cents, int a, int b);` |
| `wa_param` | struct | `src/web_audio_internal.h:16` | `` |
| `wa_param_free` | function | `src/web_audio_internal.h:86` | `void wa_param_free(wa_param *p);` |
| `wa_param_init` | function | `src/web_audio_internal.h:85` | `void wa_param_init(wa_param *p, double v, double lo, double hi);` |
| `wa_param_run` | function | `src/web_audio_internal.h:84` | `void wa_param_run(wau_ctx *c, wa_node *nd, int p, float *out, int *flat);` |
| `wa_transform` | function | `src/web_audio_internal.h:90` | `void wa_transform(wau_ctx *c, wa_node *nd, const float *pv);` |
| `wa_twiddle` | function | `src/web_audio_internal.h:80` | `const float *wa_twiddle(wau_ctx *c, size_t n);` |
| `wa_wave_ready` | function | `src/web_audio_internal.h:93` | `int wa_wave_ready(wau_ctx *c, wa_node *nd);` |
| `wau_ctx` | struct | `src/web_audio_internal.h:60` | `` |
| `_GNU_SOURCE` | macro | `src/web_request.c:4` | `#define _GNU_SOURCE` |
| `add_op` | function | `src/web_request.c:473` | `static int add_op(char *block, size_t cap, ho_side side, char op, const hdr *h)` |
| `any_match` | function | `src/web_request.c:246` | `static int any_match(const wr_list *l, const char *url)` |
| `can_block` | function | `src/web_request.c:20` | `static int can_block(wr_event ev)` |
| `covered` | function | `src/web_request.c:257` | `static int covered(const wr_ext *x, const wr_request *r)` |
| `diff_name` | function | `src/web_request.c:480` | `static int diff_name(const jsl_doc *d, int list, ho_side side, const char *lines, const hdr *h, c...` |
| `ext_clear` | function | `src/web_request.c:113` | `static void ext_clear(wr_ext *x)` |
| `filter_add` | function | `src/web_request.c:218` | `static void filter_add(wr_state *s, uint16_t ext, uint64_t id)` |
| `filter_drop` | function | `src/web_request.c:208` | `static int filter_drop(wr_state *s, uint16_t ext, uint64_t id)` |
| `has` | function | `src/web_request.c:251` | `static int has(const wr_list *l, const char *s)` |
| `hdr` | struct | `src/web_request.c:453` | `` |
| `id` | type_alias | `src/web_request.c:23` | `typedef struct wr_listener { uint64_t id;` |
| `id` | type_alias | `src/web_request.c:39` | `typedef struct wr_filter { uint64_t id;` |
| `ieq` | function | `src/web_request.c:442` | `static int ieq(const char *a, size_t n, const char *b, size_t m)` |
| `list_add` | function | `src/web_request.c:71` | `static int list_add(wr_list *l, const char *s)` |
| `list_free` | function | `src/web_request.c:64` | `static void list_free(wr_list *l)` |
| `list_read` | function | `src/web_request.c:81` | `static int list_read(const jsl_doc *d, int node, wr_list *l, size_t cap)` |
| `listen_to` | function | `src/web_request.c:179` | `static void listen_to(wr_ext *x, uint64_t id, const char *json, size_t len)` |
| `listener_free` | function | `src/web_request.c:91` | `static void listener_free(wr_listener *l)` |
| `listeners_clear` | function | `src/web_request.c:96` | `static void listeners_clear(wr_ext *x)` |
| `matchable` | function | `src/web_request.c:238` | `static const char *matchable(const char *url, char buf[WX_URL_MAX + 1])` |
| `next_line` | function | `src/web_request.c:309` | `static int next_line(const char **p, const char **name, size_t *nl, const char **value, size_t *vl)` |
| `nth_answer` | function | `src/web_request.c:456` | `static int nth_answer(const jsl_doc *d, int list, const char *name, size_t nl, size_t k, hdr *h)` |
| `nth_line` | function | `src/web_request.c:466` | `static int nth_line(const char *lines, const char *name, size_t nl, size_t k, hdr *h)` |
| `out` | struct | `src/web_request.c:277` | `` |
| `perm_block` | type_alias | `src/web_request.c:32` | `typedef struct wr_ext { int perm, perm_block;` |
| `put` | function | `src/web_request.c:279` | `static void put(out *o, const char *s, size_t l)` |
| `put_field` | function | `src/web_request.c:297` | `static void put_field(out *o, const char *key, const char *v, size_t max)` |
| `put_headers` | function | `src/web_request.c:326` | `static void put_headers(out *o, const char *key, const char *lines)` |
| `puts_` | function | `src/web_request.c:294` | `static void puts_(out *o, const char *s)` |
| `split` | function | `src/web_request.c:155` | `static int split(const char *d, size_t len, char k, uint64_t *id, size_t *rest)` |
| `unlisten` | function | `src/web_request.c:169` | `static void unlisten(wr_ext *x, uint64_t id)` |
| `wr_answer` | function | `src/web_request.c:423` | `wr_verdict wr_answer(const char *json, size_t len, char *url, size_t cap)` |
| `wr_answer_headers` | function | `src/web_request.c:501` | `int wr_answer_headers(const char *json, size_t len, ho_side side, const char *lines, char *block,...` |
| `wr_answer_id` | function | `src/web_request.c:413` | `int wr_answer_id(const char *data, size_t len, uint64_t *ask, const char **json, size_t *jlen)` |
| `wr_ext` | struct | `src/web_request.c:33` | `` |
| `wr_ext_gone` | function | `src/web_request.c:105` | `void wr_ext_gone(wr_state *s, uint16_t ext)` |
| `wr_filter` | struct | `src/web_request.c:40` | `` |
| `wr_filter_piece` | function | `src/web_request.c:268` | `int wr_filter_piece(const char *data, size_t len, uint64_t *ask, int *last, const char **b64, siz...` |
| `wr_filter_take` | function | `src/web_request.c:263` | `int wr_filter_take(wr_state *s, uint16_t ext, const wr_request *r)` |
| `wr_free` | function | `src/web_request.c:119` | `void wr_free(wr_state *s)` |
| `wr_list` | struct | `src/web_request.c:22` | `` |
| `wr_listener` | struct | `src/web_request.c:24` | `` |
| `wr_may_block` | function | `src/web_request.c:150` | `int wr_may_block(const wr_state *s, uint16_t ext)` |
| `wr_message` | function | `src/web_request.c:225` | `int wr_message(wr_state *s, uint16_t ext, const char *data, size_t len)` |
| `wr_new` | function | `src/web_request.c:103` | `wr_state *wr_new(void)` |
| `wr_question` | function | `src/web_request.c:351` | `char *wr_question(const wr_state *s, uint16_t ext, wr_event ev, const wr_request *r, uint64_t ask...` |
| `wr_set_ext` | function | `src/web_request.c:125` | `int wr_set_ext(wr_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `wr_state` | struct | `src/web_request.c:42` | `` |
| `wr_type_name` | function | `src/web_request.c:48` | `const char *wr_type_name(int dest)` |
| `check` | function | `src/web_storage.c:66` | `static int check(const char *blob, size_t len, size_t *bytes_out)` |
| `find` | function | `src/web_storage.c:119` | `static wst_origin *find(const wst_db *db, const char *origin)` |
| `get_u32` | function | `src/web_storage.c:26` | `static uint32_t get_u32(const unsigned char *p)` |
| `in_scope` | function | `src/web_storage.c:247` | `static const char *in_scope(const char *key, uint32_t scope)` |
| `key_cmp` | function | `src/web_storage.c:57` | `static int key_cmp(const void *a, const void *b)` |
| `key_ref` | struct | `src/web_storage.c:55` | `` |
| `put_u32` | function | `src/web_storage.c:202` | `static void put_u32(char *b, uint32_t v)` |
| `utf8_ok` | function | `src/web_storage.c:33` | `static int utf8_ok(const unsigned char *s, size_t n)` |
| `wst_copy_scope` | function | `src/web_storage.c:264` | `void wst_copy_scope(wst_db *db, uint32_t from, uint32_t to)` |
| `wst_db` | struct | `src/web_storage.c:21` | `` |
| `wst_decode_check` | function | `src/web_storage.c:102` | `int wst_decode_check(const char *blob, size_t len)` |
| `wst_drop_scope` | function | `src/web_storage.c:254` | `void wst_drop_scope(wst_db *db, uint32_t scope)` |
| `wst_encode` | function | `src/web_storage.c:126` | `int wst_encode(const wst_db *db, const char *origin, char **out, size_t *len)` |
| `wst_foreach` | function | `src/web_storage.c:182` | `int wst_foreach(const char *blob, size_t len,                 void (*fn)(void *ctx, const char *k...` |
| `wst_free` | function | `src/web_storage.c:110` | `void wst_free(wst_db *db)` |
| `wst_new` | function | `src/web_storage.c:106` | `wst_db *wst_new(void)` |
| `wst_origin` | struct | `src/web_storage.c:13` | `` |
| `wst_origin_bytes` | function | `src/web_storage.c:176` | `size_t wst_origin_bytes(const wst_db *db, const char *origin)` |
| `wst_pack` | function | `src/web_storage.c:207` | `int wst_pack(const char *const *keys, const size_t *klens,              const char *const *vals, ...` |
| `wst_replace` | function | `src/web_storage.c:141` | `int wst_replace(wst_db *db, const char *origin, const char *blob, size_t len)` |
| `wst_scoped` | function | `src/web_storage.c:240` | `int wst_scoped(uint32_t scope, const char *origin, char *out, size_t cap)` |
| `CRX_HEAD` | macro | `src/web_store.c:17` | `#define CRX_HEAD` |
| `CRX_ID_BYTES` | macro | `src/web_store.c:18` | `#define CRX_ID_BYTES` |
| `PB_ECDSA` | macro | `src/web_store.c:20` | `#define PB_ECDSA` |
| `PB_RSA` | macro | `src/web_store.c:19` | `#define PB_RSA` |
| `PB_SIGNED` | macro | `src/web_store.c:21` | `#define PB_SIGNED` |
| `crx3` | struct | `src/web_store.c:25` | `` |
| `cws_crx_id` | function | `src/web_store.c:146` | `int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])` |
| `cws_crx_url` | function | `src/web_store.c:63` | `int cws_crx_url(const char *id, char *out, size_t cap)` |
| `cws_crx_verify` | function | `src/web_store.c:179` | `cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1])` |
| `cws_item_id` | function | `src/web_store.c:40` | `int cws_item_id(const char *url, char out[CWS_ID_LEN + 1])` |
| `field` | function | `src/web_store.c:86` | `static int field(span *s, uint64_t *no, span *body)` |
| `id_ok` | function | `src/web_store.c:33` | `static int id_ok(const char *s, size_t n)` |
| `id_text` | function | `src/web_store.c:138` | `static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1])` |
| `parse` | function | `src/web_store.c:110` | `static int parse(const uint8_t *d, size_t len, crx3 *c)` |
| `signed_data` | type_alias | `src/web_store.c:24` | `typedef struct crx3 { span signed_data;` |
| `signs` | function | `src/web_store.c:155` | `static int signs(const crx3 *c, size_t i)` |
| `span` | struct | `src/web_store.c:23` | `` |
| `varint` | function | `src/web_store.c:73` | `static int varint(span *s, uint64_t *v)` |
| `wc_derive` | function | `src/webcaps.c:17` | `wc_caps wc_derive(wc_input in)` |
| `wc_from_flags` | function | `src/webcaps.c:45` | `wc_caps wc_from_flags(bool js, bool css, bool images)` |
| `wc_render_caps` | function | `src/webcaps.c:56` | `rdp_caps wc_render_caps(wc_caps c)` |
| `wc_safe` | function | `src/webcaps.c:12` | `wc_caps wc_safe(void)` |
| `wc_tick_quota` | function | `src/webcaps.c:63` | `int wc_tick_quota(const wc_caps *c)` |
| `aes` | function | `src/webcrypto.c:210` | `static const EVP_CIPHER *aes(size_t klen, const char *mode)` |
| `curve_of` | function | `src/webcrypto.c:77` | `static wcr_curve curve_of(EVP_PKEY *pkey)` |
| `ec_key` | function | `src/webcrypto.c:32` | `static EVP_PKEY *ec_key(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `ec_parts` | function | `src/webcrypto.c:61` | `static int ec_parts(EVP_PKEY *pkey, wcr_curve c, uint8_t *d, uint8_t *q)` |
| `p1363_from_der` | function | `src/webcrypto.c:143` | `static int p1363_from_der(const uint8_t *der, size_t n, size_t sl, uint8_t *sig)` |
| `wcr_aes_cbc` | function | `src/webcrypto.c:260` | `int wcr_aes_cbc(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, const uint8_t *in, s...` |
| `wcr_aes_ctr` | function | `src/webcrypto.c:278` | `int wcr_aes_ctr(const uint8_t *key, size_t klen, const uint8_t *counter, unsigned ctr_bits,      ...` |
| `wcr_aes_gcm` | function | `src/webcrypto.c:219` | `int wcr_aes_gcm(int enc, const uint8_t *key, size_t klen, const uint8_t *iv, size_t ivlen,       ...` |
| `wcr_ec_check` | function | `src/webcrypto.c:97` | `int wcr_ec_check(wcr_curve c, const uint8_t *q, size_t qlen)` |
| `wcr_ec_generate` | function | `src/webcrypto.c:89` | `int wcr_ec_generate(wcr_curve c, uint8_t *d, uint8_t *q)` |
| `wcr_ec_pair_check` | function | `src/webcrypto.c:104` | `int wcr_ec_pair_check(wcr_curve c, const uint8_t *d, const uint8_t *q)` |
| `wcr_ecdh` | function | `src/webcrypto.c:111` | `int wcr_ecdh(wcr_curve c, const uint8_t *d, const uint8_t *peer_q, uint8_t *z)` |
| `wcr_ecdsa_sign` | function | `src/webcrypto.c:154` | `int wcr_ecdsa_sign(wcr_curve c, wcr_hash h, const uint8_t *d, const uint8_t *q,                  ...` |
| `wcr_ecdsa_verify` | function | `src/webcrypto.c:171` | `int wcr_ecdsa_verify(wcr_curve c, wcr_hash h, const uint8_t *q, const uint8_t *msg, size_t n,    ...` |
| `wcr_hash_len` | function | `src/webcrypto.c:24` | `size_t wcr_hash_len(wcr_hash h)` |
| `wcr_hkdf` | function | `src/webcrypto.c:304` | `int wcr_hkdf(wcr_hash h, const uint8_t *ikm, size_t n, const uint8_t *salt, size_t sn,           ...` |
| `wcr_hmac` | function | `src/webcrypto.c:201` | `int wcr_hmac(wcr_hash h, const uint8_t *key, size_t klen, const uint8_t *msg, size_t n, uint8_t *...` |
| `wcr_pbkdf2` | function | `src/webcrypto.c:324` | `int wcr_pbkdf2(wcr_hash h, const uint8_t *pw, size_t pn, const uint8_t *salt, size_t sn,         ...` |
| `wcr_pkcs8_decode` | function | `src/webcrypto.c:378` | `int wcr_pkcs8_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *d, uint8_t *q)` |
| `wcr_pkcs8_encode` | function | `src/webcrypto.c:364` | `int wcr_pkcs8_encode(wcr_curve c, const uint8_t *d, const uint8_t *q, uint8_t *out, size_t cap, s...` |
| `wcr_point_len` | function | `src/webcrypto.c:23` | `size_t wcr_point_len(wcr_curve c)` |
| `wcr_prime` | function | `src/webcrypto.c:396` | `void wcr_prime(void)` |
| `wcr_random` | function | `src/webcrypto.c:26` | `int wcr_random(uint8_t *out, size_t n)` |
| `wcr_scalar_len` | function | `src/webcrypto.c:22` | `size_t wcr_scalar_len(wcr_curve c)` |
| `wcr_spki_decode` | function | `src/webcrypto.c:349` | `int wcr_spki_decode(const uint8_t *der, size_t n, wcr_curve *c, uint8_t *q)` |
| `wcr_spki_encode` | function | `src/webcrypto.c:336` | `int wcr_spki_encode(wcr_curve c, const uint8_t *q, uint8_t *out, size_t cap, size_t *len)` |
| `decode` | function | `src/webcrypto_rsa.c:41` | `static EVP_PKEY *decode(const uint8_t *der, size_t n, int priv)` |
| `encode` | function | `src/webcrypto_rsa.c:20` | `static int encode(EVP_PKEY *k, int priv, wrs_key *out)` |
| `generate` | function | `src/webcrypto_rsa.c:81` | `static EVP_PKEY *generate(unsigned bits, unsigned e)` |
| `key_of` | function | `src/webcrypto_rsa.c:59` | `static EVP_PKEY *key_of(const wrs_key *k, int priv)` |
| `oaep` | function | `src/webcrypto_rsa.c:152` | `static int oaep(int enc, const wrs_key *key, wcr_hash h, const uint8_t *label, size_t ln, const u...` |
| `signature` | function | `src/webcrypto_rsa.c:187` | `static int signature(int make, const wrs_key *key, wrs_scheme s, wcr_hash h, int salt, const uint...` |
| `sound` | function | `src/webcrypto_rsa.c:64` | `static int sound(EVP_PKEY *k, int priv)` |
| `wrs_decrypt` | function | `src/webcrypto_rsa.c:181` | `int wrs_decrypt(const wrs_key *priv, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *...` |
| `wrs_encrypt` | function | `src/webcrypto_rsa.c:176` | `int wrs_encrypt(const wrs_key *pub, wcr_hash h, const uint8_t *label, size_t ln, const uint8_t *i...` |
| `wrs_from_parts` | function | `src/webcrypto_rsa.c:128` | `int wrs_from_parts(const wrs_part *in, size_t count, wrs_key *out)` |
| `wrs_generate` | function | `src/webcrypto_rsa.c:94` | `int wrs_generate(unsigned bits, unsigned e, wrs_key *priv, wrs_key *pub)` |
| `wrs_import` | function | `src/webcrypto_rsa.c:103` | `int wrs_import(const uint8_t *der, size_t n, int priv, wrs_key *out)` |
| `wrs_parts` | function | `src/webcrypto_rsa.c:112` | `int wrs_parts(const wrs_key *k, wrs_part out[WRS_PARTS], size_t *count)` |
| `wrs_prime` | function | `src/webcrypto_rsa.c:229` | `void wrs_prime(void)` |
| `wrs_sign` | function | `src/webcrypto_rsa.c:215` | `int wrs_sign(const wrs_key *priv, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t ...` |
| `wrs_verify` | function | `src/webcrypto_rsa.c:224` | `int wrs_verify(const wrs_key *pub, wrs_scheme s, wcr_hash h, int salt, const uint8_t *msg, size_t...` |
| `SLIT` | macro | `src/webext.c:1027` | `#define SLIT(s, lit)` |
| `SLIT` | function | `src/webext.c:1084` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1108` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1120` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1136` | `SLIT(&s, "(function()` |
| `SLIT` | function | `src/webext.c:1163` | `SLIT(&s, "(function()` |
| `WX_HDR` | macro | `src/webext.c:12` | `#define WX_HDR` |
| `WX_ID_MAX` | macro | `src/webext.c:11` | `#define WX_ID_MAX` |
| `WX_ITEM_HDR` | macro | `src/webext.c:13` | `#define WX_ITEM_HDR` |
| `WX_MAX_PATH_LEN` | macro | `src/webext.c:10` | `#define WX_MAX_PATH_LEN` |
| `WX_MAX_PATTERN_LEN` | macro | `src/webext.c:9` | `#define WX_MAX_PATTERN_LEN` |
| `WX_RUN_INJECTION` | macro | `src/webext.c:701` | `#define WX_RUN_INJECTION` |
| `any_glob` | function | `src/webext.c:184` | `static int any_glob(const wx_list *l, const char *url)` |

Next: [SYMBOLS_p31.md](SYMBOLS_p31.md)
