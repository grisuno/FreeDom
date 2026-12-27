# Subsystem: src (page 14 of 22)
Previous: [KB_src_p13.md](KB_src_p13.md)

## src/mse_store.c
- Doc: free_init_slot: if (s == NULL) return; for (uint32_t i = 0; i < s->ninit; ++i)...
- Layer: data_access
- Language: c
- Symbols:
  - `mst_open` (function, line 9) `void mst_open(mst_store *s, size_t max_bytes)`
  - `mst_close` (function, line 15) `void mst_close(mst_store *s)`
  - `copy` (function, line 23) `static uint8_t *copy(const uint8_t *d, size_t len)`
  - `free_init_slot` (function, line 30) `static long free_init_slot(const mst_store *s)`
  - `mst_set_init` (function, line 40) `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)`
  - `drop` (function, line 55) `static void drop(mst_store *s, size_t from, size_t to)`
  - `lower` (function, line 63) `static size_t lower(const mst_store *s, int64_t t)`
  - `mst_add` (function, line 72) `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,
           ...`
  - `mst_set_file` (function, line 98) `mst_status mst_set_file(mst_store *s, int64_t end_us, const uint8_t *d, size_t len)`
  - `mst_remove` (function, line 114) `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)`
  - `mst_find` (function, line 121) `long mst_find(const mst_store *s, int64_t t_us)`
  - `mst_ranges` (function, line 130) `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)`
- Depends on: `include/mse_store.h`

## src/mse_wire.c
- Layer: utility
- Language: c
- Symbols:
  - `time_ok` (function, line 9) `static int time_ok(int64_t t)`
  - `mw_req_ok` (function, line 11) `int mw_req_ok(const mw_req *q)`
  - `head` (function, line 34) `static int head(mw_io io, void *ctx, mw_req *q)`
  - `mw_write_req` (function, line 39) `int mw_write_req(mw_io w, void *ctx, const mw_req *q)`
  - `mw_read_req` (function, line 46) `int mw_read_req(mw_io r, void *ctx, mw_req *q)`
  - `rep_ok` (function, line 58) `static int rep_ok(const mw_rep *p)`
  - `rep_head` (function, line 64) `static int rep_head(mw_io io, void *ctx, mw_rep *p)`
  - `mw_write_rep` (function, line 69) `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)`
  - `mw_read_rep` (function, line 76) `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)`
  - `MOVE` (macro, line 32) `#define MOVE(io, ctx, f)`
- Depends on: `include/mse_wire.h`

## src/msg_port.c
- Layer: utility
- Language: c
- Symbols:
  - `mp_init` (function, line 9) `void mp_init(mp_table *t)`
  - `find` (function, line 13) `static mp_chan *find(mp_table *t, uint64_t gid)`
  - `ok_ref` (function, line 19) `static int ok_ref(uint64_t gid, int side)`
  - `mp_transfer` (function, line 23) `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)`
  - `mp_route` (function, line 39) `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)`
  - `mp_close` (function, line 47) `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)`
  - `mp_gone` (function, line 53) `void mp_gone(mp_table *t, uint32_t uid)`
  - `mp_parse` (function, line 60) `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)`
- Depends on: `include/msg_port.h`

## src/nav_token.c
- Doc: nav_token -- per-tab navigation identity shared with fetch threads. spec/nav_token.md
- Layer: utility
- Language: c
- Symbols:
  - `nt_token` (struct, line 7)
  - `nt_new` (function, line 18) `nt_token *nt_new(void)`
  - `nt_ref` (function, line 31) `nt_token *nt_ref(nt_token *t)`
  - `nt_unref` (function, line 36) `void nt_unref(nt_token **tp)`
  - `nt_cancel` (function, line 43) `void nt_cancel(nt_token *t)`
  - `nt_cancelled` (function, line 47) `int nt_cancelled(const nt_token *t)`
  - `nt_set_foreground` (function, line 52) `void nt_set_foreground(nt_token *t, int on)`
  - `nt_foreground` (function, line 56) `int nt_foreground(const nt_token *t)`
  - `nt_set_progress` (function, line 61) `void nt_set_progress(nt_token *t, int phase, int64_t now, int64_t total)`
  - `nt_progress` (function, line 68) `int nt_progress(const nt_token *ct, int64_t *now, int64_t *total)`
  - `nt_id` (function, line 76) `uint64_t nt_id(const nt_token *t)`
  - `nt_route` (function, line 78) `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,
    ...`
- Depends on: `include/nav_token.h`

## src/net_guard.c
- Doc: net_guard -- see include/net_guard.h and spec/net_guard.md.
- Layer: utility
- Language: c
- Symbols:
  - `ng_v4_is_private` (function, line 12) `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])`
  - `ng_seg` (function, line 29) `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)`
  - `ng_v6_is_private` (function, line 33) `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])`
  - `ng_addr_is_private` (function, line 63) `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)`
  - `ng_parse` (function, line 71) `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])`
  - `ng_text_is_private` (function, line 84) `int ng_text_is_private(const char *ip_text)`
  - `ng_host_is_ip` (function, line 91) `int ng_host_is_ip(const char *host)`
  - `ng_ci_eq` (function, line 97) `static int ng_ci_eq(const char *a, const char *b, size_t n)`
  - `ng_host_is_local` (function, line 107) `int ng_host_is_local(const char *host)`
  - `ng_decide` (function, line 121) `ng_verdict ng_decide(const ng_request *r, int peer_private)`
  - `decides` (function, line 40) `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 || s[5] ==...`
  - `NG_V4_LEN` (macro, line 8) `#define NG_V4_LEN`
  - `NG_V6_LEN` (macro, line 9) `#define NG_V6_LEN`
  - `NG_TEXT_MAX` (macro, line 10) `#define NG_TEXT_MAX`
- Depends on: `include/net_guard.h`

## src/net_realm.c
- Doc: ends_with_realm: True if the lowercased host (length n) ends with ".suffix" AND has at least one...
- Layer: utility
- Language: c
- Symbols:
  - `lower` (function, line 17) `static char lower(char c)`
  - `ends_with_realm` (function, line 23) `static int ends_with_realm(const char *host, size_t n, const char *suffix)`
  - `nr_classify_host` (function, line 34) `nr_realm nr_classify_host(const char *host)`
  - `host_of` (function, line 52) `static int host_of(const char *url, char *out, size_t out_size)`
  - `nr_classify_url` (function, line 68) `nr_realm nr_classify_url(const char *url)`
  - `nr_route_for` (function, line 74) `nr_route nr_route_for(const char *url, nr_config cfg)`
  - `nr_realm_allows_http` (function, line 88) `int nr_realm_allows_http(nr_realm r)`
  - `nr_realm_name` (function, line 94) `const char *nr_realm_name(nr_realm r)`
  - `nr_route_name` (function, line 103) `const char *nr_route_name(nr_route r)`
  - `NR_MAX_HOST` (macro, line 15) `#define NR_MAX_HOST`
- Depends on: `include/net_realm.h`

## src/os_sandbox.c
- Doc: os_prot_allowed: W^X mirror: mmap/mprotect keep their membership but lose any request that asks...
- Layer: utility
- Language: c
- Symbols:
  - `x86_64` (function, line 8) `*
 * The filter rejects any architecture other than x86_64 (ABI-confusion
 * defence), allows the...`
  - `os_decoder_soft_denies` (function, line 78) `int os_decoder_soft_denies(long syscall_nr)`
  - `os_policy_allows` (function, line 84) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 91) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 97) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 107) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 125) `os_status os_cap_memory(size_t bytes)`
  - `excluded` (function, line 144) `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
  - `os_isolate_namespaces` (function, line 149) `os_status os_isolate_namespaces(void)`
  - `os_policy_allows` (function, line 161) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 162) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 163) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 166) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 167) `os_status os_cap_memory(size_t bytes)`
  - `os_harden` (function, line 169) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 170) `os_status os_harden_decoder(void)`
  - `os_namespace_flags` (function, line 172) `int os_namespace_flags(void)`
  - `os_isolate_namespaces` (function, line 173) `os_status os_isolate_namespaces(void)`
  - `os_helper_denies` (function, line 174) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 175) `os_status os_helper_harden(void)`
  - `harden_filter` (function, line 204) `static os_status harden_filter(os_violation action, int soft_open)`
  - `os_harden` (function, line 284) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 286) `os_status os_harden_decoder(void)`
  - `os_helper_denies` (function, line 306) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 312) `os_status os_helper_harden(void)`
  - `os_helper_denies` (function, line 344) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 345) `os_status os_helper_harden(void)`
  - `os_harden_decoder` (function, line 351) `os_status os_harden_decoder(void)`
  - `ll_create_ruleset` (function, line 369) `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
  - `ll_add_rule` (function, line 374) `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
  - `ll_restrict_self` (function, line 379) `static long ll_restrict_self(int fd, uint32_t flags)`
  - `ll_handled` (function, line 395) `static uint64_t ll_handled(int abi)`
  - `ll_read_access` (function, line 409) `static uint64_t ll_read_access(uint64_t handled)`
  - `ll_file_access` (function, line 415) `static uint64_t ll_file_access(uint64_t handled)`
  - `os_landlock_abi` (function, line 426) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 432) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_landlock_abi` (function, line 475) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 476) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_is_helper_image` (function, line 486) `int os_is_helper_image(void)`
  - `os_is_helper_image` (function, line 495) `int os_is_helper_image(void)`
  - `number` (function, line 216) `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
  - `headroom` (function, line 271) `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
  - `fields` (function, line 444) `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OS_ALLOWED_N` (macro, line 66) `#define OS_ALLOWED_N`
  - `OS_SOFT_OPEN_N` (macro, line 76) `#define OS_SOFT_OPEN_N`
  - `__has_feature` (macro, line 118) `#define __has_feature(x)`
  - `OS_UNDER_ASAN` (macro, line 121) `#define OS_UNDER_ASAN`
  - `OS_SECCOMP_ARCH` (macro, line 199) `#  define OS_SECCOMP_ARCH`
  - `OS_SECCOMP_ARCH` (macro, line 201) `#  define OS_SECCOMP_ARCH`
  - `OS_HELPER_DENIED_N` (macro, line 304) `#define OS_HELPER_DENIED_N`
  - `LL_FS_BASE` (macro, line 384) `#define LL_FS_BASE`
- Depends on: `include/os_sandbox.h`

## src/page_load.c
- Doc: font_probe: static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len...
- Layer: presentation
- Language: c
- Symbols:
  - `pgl_fonts` (struct, line 114)
  - `font_probe` (struct, line 179)
  - `dup_n` (function, line 23) `static char *dup_n(const char *s, size_t n)`
  - `pgl_css_free` (function, line 32) `void pgl_css_free(pgl_css *c)`
  - `css_keep` (function, line 42) `static int css_keep(pgl_css *c, const char *abs, const char *body, size_t len)`
  - `css_sink` (function, line 68) `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)`
  - `pgl_run` (function, line 88) `void pgl_run(pgl_load *l)`
  - `pgl_fonts_new` (function, line 126) `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
  - `fetch_keep` (function, line 150) `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_kept` (function, line 165) `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_probe` (function, line 180) `static int fetch_probe(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `pgl_fonts_more` (function, line 187) `pgl_fonts *pgl_fonts_more(const pgl_fonts *prev, const char *css, size_t len, const char *url,
  ...`
  - `pgl_fonts_run` (function, line 214) `void pgl_fonts_run(pgl_fonts *f)`
  - `pgl_fonts_apply` (function, line 219) `int pgl_fonts_apply(pgl_fonts *f)`
  - `pgl_fonts_url` (function, line 224) `const char *pgl_fonts_url(const pgl_fonts *f)`
  - `pgl_fonts_free` (function, line 226) `void pgl_fonts_free(pgl_fonts *f)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `PGL_CSS_MAX_SHEETS` (macro, line 19) `#define PGL_CSS_MAX_SHEETS`
  - `PGL_CSS_MAX_BYTES` (macro, line 20) `#define PGL_CSS_MAX_BYTES`
  - `PGL_FONTS_MAX` (macro, line 21) `#define PGL_FONTS_MAX`
- Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`

## src/page_menu.c
- Doc: page_menu (pm_) -- the right-click menu. spec/page_menu.md.
- Layer: presentation
- Language: c
- Symbols:
  - `build` (struct, line 10)
  - `height_of` (function, line 12) `static double height_of(pm_action a, double row_h)`
  - `add` (function, line 15) `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)`
  - `quote` (function, line 29) `static void quote(const char *s, char *out, size_t cap)`
  - `add_extension` (function, line 38) `static void add_extension(build *b, const pm_ext *x)`
  - `pm_build` (function, line 57) `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)`
  - `pm_place` (function, line 112) `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double ...`
  - `pm_row_y` (function, line 130) `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)`
  - `pm_takes` (function, line 136) `int pm_takes(const pm_row *r)`
  - `pm_row_at` (function, line 138) `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)`
  - `pm_step` (function, line 149) `int pm_step(const pm_row *rows, size_t n, int from, int dir)`
  - `PM_QUOTE` (macro, line 8) `#define PM_QUOTE`
- Depends on: `include/page_menu.h`

## src/page_view.c
- Doc: round_font: Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one...
- Layer: presentation
- Language: c
- Symbols:
  - `round_font` (function, line 34) `int round_font(double units)`
  - `cp1252_to_ucs` (function, line 53) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 67) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `utf8_sanitized_dup` (function, line 80) `static char *utf8_sanitized_dup(const char *s)`
  - `dup_n` (function, line 114) `char *dup_n(const char *s, size_t n)`
  - `run_init_common` (function, line 128) `static void run_init_common(pv_run *r)`
  - `pv_ptrmap_slot` (function, line 178) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
  - `pv_ptrmap_get` (function, line 188) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
  - `pv_ptrmap_put` (function, line 196) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
  - `pv_ptrmap_free` (function, line 218) `void pv_ptrmap_free(pv_ptrmap *m)`
  - `pv_node_map_init` (function, line 224) `static int pv_node_map_init(pv_node_map *m)`
  - `pv_node_map_free` (function, line 234) `void pv_node_map_free(pv_node_map *m)`
  - `pv_node_map_build` (function, line 286) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...`
  - `pv_new` (function, line 297) `pv_view *pv_new(void)`
  - `run_room` (function, line 301) `static int run_room(pv_view *v)`
  - `pv_append` (function, line 311) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
  - `pv_append_image` (function, line 335) `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_input` (function, line 358) `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
  - `pv_append_video` (function, line 392) `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_svg` (function, line 422) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
  - `pv_set_emphasis` (function, line 445) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
  - `pv_set_indent` (function, line 452) `void pv_set_indent(pv_view *v, int indent)`
  - `pv_set_color` (function, line 457) `void pv_set_color(pv_view *v, int fg_rgb)`
  - `pv_set_bgcolor` (function, line 462) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
  - `pv_set_text_style` (function, line 467) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
  - `pv_set_grad_text` (function, line 478) `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
  - `pv_settle_weights` (function, line 486) `void pv_settle_weights(pv_view *v)`
  - `pv_set_text_ext` (function, line 496) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
  - `ignored` (function, line 542) `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
  - `pv_set_container` (function, line 557) `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
  - `pv_set_row_span` (function, line 572) `void pv_set_row_span(pv_view *v, int row_span)`
  - `pv_set_grid_area` (function, line 576) `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
  - `pv_set_grid` (function, line 583) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
  - `pv_set_grid_rows` (function, line 593) `void pv_set_grid_rows(pv_view *v, int grid_rows)`
  - `pv_set_cont_box` (function, line 597) `void pv_set_cont_box(pv_view *v, int cont_box_id)`
  - `pv_set_flex` (function, line 601) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
  - `pv_set_flex_mauto` (function, line 613) `void pv_set_flex_mauto(pv_view *v, int mauto)`
  - `pv_set_cont_item` (function, line 619) `void pv_set_cont_item(pv_view *v, int cont_item)`
  - `pv_set_float_w` (function, line 624) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
  - `pv_set_float` (function, line 635) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
  - `pv_set_box` (function, line 657) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
  - `pv_set_box_pct` (function, line 669) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
  - `pv_set_box_maxw` (function, line 680) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
  - `pv_set_ua_tag` (function, line 687) `void pv_set_ua_tag(pv_view *v, int ua_tag)`
  - `pv_set_node_id` (function, line 693) `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
  - `pv_set_block_id` (function, line 698) `void pv_set_block_id(pv_view *v, int block_id)`
  - `pv_set_own_box` (function, line 703) `void pv_set_own_box(pv_view *v, int box_id)`
  - `pv_set_replaced_valign` (function, line 708) `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
  - `pv_set_oof` (function, line 717) `void pv_set_oof(pv_view *v, int oof)`
  - `pv_set_justify_self` (function, line 722) `void pv_set_justify_self(pv_view *v, int justify_self)`
  - `pv_set_block_node` (function, line 727) `void pv_set_block_node(pv_view *v, dom_node_id id)`
  - `pv_set_br_line` (function, line 732) `void pv_set_br_line(pv_view *v, int br_line)`
  - `pv_set_input_checked` (function, line 737) `void pv_set_input_checked(pv_view *v, int checked)`
  - `pv_set_input_extent` (function, line 742) `void pv_set_input_extent(pv_view *v, int cols, int rows)`
  - `pv_set_input_placeholder` (function, line 749) `void pv_set_input_placeholder(pv_view *v, int ph_color)`
  - `pv_svg_append_root_attrs` (function, line 754) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
  - `pv_placeholder_color` (function, line 783) `int pv_placeholder_color(const css_style *ph)`
  - `pv_set_input_select_opts` (function, line 791) `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
  - `pv_add_cont_def` (function, line 799) `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
  - `pv_cont_count` (function, line 812) `size_t pv_cont_count(const pv_view *v)`
  - `pv_cont_at` (function, line 816) `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
  - `pv_add_box_def` (function, line 821) `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
  - `pv_free` (function, line 834) `void pv_free(pv_view *v)`
  - `pv_count` (function, line 856) `size_t pv_count(const pv_view *v)`
  - `pv_at` (function, line 860) `const pv_run *pv_at(const pv_view *v, size_t i)`
  - `pv_box_count` (function, line 865) `size_t pv_box_count(const pv_view *v)`
  - `pv_box_at` (function, line 869) `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
  - `li_ordinal` (function, line 879) `static int li_ordinal(const lxb_dom_node_t *li)`
  - `roman_marker` (function, line 905) `static void roman_marker(int n, int upper, char *out, size_t cap)`
  - `list_marker` (function, line 930) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...`
  - `node_table_role` (function, line 959) `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `parent_is_table_internal` (function, line 1020) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `cell_has_nested_table` (function, line 1052) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `next_skip` (function, line 1066) `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `cell_span_attr` (function, line 1076) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)`
  - `table_next_row` (function, line 1088) `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...`
  - `table_is_its_row` (function, line 1103) `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `spans_whole_group` (function, line 1108) `static int spans_whole_group(const lxb_dom_node_t *cell)`
  - `table_scan` (function, line 1121) `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,
       ...`
  - `table_cell_slot` (function, line 1160) `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...`
  - `cell_kind` (function, line 1191) `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)`
  - `own_cell_align` (function, line 1204) `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_content_align` (function, line 1220) `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)`
  - `cell_is_walked` (function, line 1236) `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)`
  - `cell_is_grid_item` (function, line 1240) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
  - `in_collected_cell` (function, line 1250) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `table_columns` (function, line 1264) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `style_single_text` (function, line 1275) `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_text` (function, line 1289) `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `style_media` (function, line 1312) `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_sheet` (function, line 1320) `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `collect_style_text` (function, line 1359) `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)`
  - `hides_itself` (function, line 1411) `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...`
  - `in_hidden_subtree` (function, line 1435) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `in_boilerplate_subtree` (function, line 1465) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `in_closed_details_subtree` (function, line 1480) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `pv_build` (function, line 1500) `pv_status pv_build(const hp_document *doc, pv_view **out)`
  - `pv_build_ex` (function, line 1504) `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
  - `pv_build_full` (function, line 1508) `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `annotate_replaced_run` (function, line 1530) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...`
  - `tree_has_q` (function, line 1605) `static int tree_has_q(const lxb_dom_node_t *root)`
  - `pv_root_insets` (function, line 1633) `void pv_root_insets(const css_style *body, int out[4])`
  - `adopted_tail` (function, line 1645) `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)`
  - `append_after` (function, line 1660) `static void append_after(char **text, size_t *len, const char *tail, size_t tl)`
  - `lift_data` (function, line 1674) `static char *lift_data(dr_table *refs, char *text, size_t *len)`
  - `collect_page_css` (function, line 1684) `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
            ...`
  - `pv_build_styled` (function, line 1718) `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `bg_from_inline` (function, line 1728) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...`
  - `pv_build_cached` (function, line 1739) `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `pv_build_cq` (function, line 1746) `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
  - `append_hidden_controls` (function, line 1756) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...`
  - `pv_css_drops` (function, line 1786) `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...`
  - `pv_computed_new` (function, line 1816) `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
  - `pv_computed_new_cached` (function, line 1821) `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
  - `inherit_text` (function, line 1840) `static void inherit_text(css_style *st, const css_style *up)`
  - `computed_cache` (function, line 1855) `static pv_style_cache *computed_cache(pv_computed *pc)`
  - `pv_computed_stamp` (function, line 1865) `void pv_computed_stamp(pv_computed *pc, uint64_t stamp)`
  - `pv_computed_get` (function, line 1871) `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
  - `pv_computed_var` (function, line 1903) `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)`
  - `pv_computed_pseudo` (function, line 1916) `int pv_computed_pseudo(pv_computed *pc, const void *native_el, int which, css_style *st, double *...`
  - `pv_computed_free` (function, line 1933) `void pv_computed_free(pv_computed *pc)`
  - `positions` (function, line 103) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/css_import.h`, `include/flat_tree.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`


Next: [KB_src_p15.md](KB_src_p15.md)
