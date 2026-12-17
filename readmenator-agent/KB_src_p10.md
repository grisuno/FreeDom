# Subsystem: src (page 10 of 15)
Previous: [KB_src_p9.md](KB_src_p9.md)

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
  - `os_decoder_soft_denies` (function, line 63) `int os_decoder_soft_denies(long syscall_nr)`
  - `os_policy_allows` (function, line 69) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 76) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 82) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 92) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 110) `os_status os_cap_memory(size_t bytes)`
  - `excluded` (function, line 129) `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
  - `os_isolate_namespaces` (function, line 134) `os_status os_isolate_namespaces(void)`
  - `os_policy_allows` (function, line 146) `int os_policy_allows(long syscall_nr)`
  - `os_policy_size` (function, line 147) `size_t os_policy_size(void)`
  - `os_prot_allowed` (function, line 148) `int os_prot_allowed(long syscall_nr, unsigned long prot)`
  - `os_no_dump` (function, line 151) `os_status os_no_dump(void)`
  - `os_cap_memory` (function, line 152) `os_status os_cap_memory(size_t bytes)`
  - `os_harden` (function, line 154) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 155) `os_status os_harden_decoder(void)`
  - `os_namespace_flags` (function, line 157) `int os_namespace_flags(void)`
  - `os_isolate_namespaces` (function, line 158) `os_status os_isolate_namespaces(void)`
  - `os_helper_denies` (function, line 159) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 160) `os_status os_helper_harden(void)`
  - `harden_filter` (function, line 189) `static os_status harden_filter(os_violation action, int soft_open)`
  - `os_harden` (function, line 269) `os_status os_harden(os_violation action)`
  - `os_harden_decoder` (function, line 271) `os_status os_harden_decoder(void)`
  - `os_helper_denies` (function, line 291) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 297) `os_status os_helper_harden(void)`
  - `os_helper_denies` (function, line 329) `int os_helper_denies(long syscall_nr)`
  - `os_helper_harden` (function, line 330) `os_status os_helper_harden(void)`
  - `os_harden_decoder` (function, line 336) `os_status os_harden_decoder(void)`
  - `ll_create_ruleset` (function, line 354) `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
  - `ll_add_rule` (function, line 359) `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
  - `ll_restrict_self` (function, line 364) `static long ll_restrict_self(int fd, uint32_t flags)`
  - `ll_handled` (function, line 380) `static uint64_t ll_handled(int abi)`
  - `ll_read_access` (function, line 394) `static uint64_t ll_read_access(uint64_t handled)`
  - `ll_file_access` (function, line 400) `static uint64_t ll_file_access(uint64_t handled)`
  - `os_landlock_abi` (function, line 411) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 417) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `os_landlock_abi` (function, line 460) `int os_landlock_abi(void)`
  - `os_landlock_restrict` (function, line 461) `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
  - `number` (function, line 201) `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
  - `headroom` (function, line 256) `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
  - `fields` (function, line 429) `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
  - `_GNU_SOURCE` (macro, line 13) `#define _GNU_SOURCE`
  - `OS_ALLOWED_N` (macro, line 51) `#define OS_ALLOWED_N`
  - `OS_SOFT_OPEN_N` (macro, line 61) `#define OS_SOFT_OPEN_N`
  - `__has_feature` (macro, line 103) `#define __has_feature(x)`
  - `OS_UNDER_ASAN` (macro, line 106) `#define OS_UNDER_ASAN`
  - `OS_SECCOMP_ARCH` (macro, line 184) `#  define OS_SECCOMP_ARCH`
  - `OS_SECCOMP_ARCH` (macro, line 186) `#  define OS_SECCOMP_ARCH`
  - `OS_HELPER_DENIED_N` (macro, line 289) `#define OS_HELPER_DENIED_N`
  - `LL_FS_BASE` (macro, line 369) `#define LL_FS_BASE`
- Depends on: `include/os_sandbox.h`

## src/page_load.c
- Doc: css_sink: c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for...
- Layer: presentation
- Language: c
- Symbols:
  - `pgl_fonts` (struct, line 96)
  - `dup_n` (function, line 21) `static char *dup_n(const char *s, size_t n)`
  - `pgl_css_free` (function, line 30) `void pgl_css_free(pgl_css *c)`
  - `css_sink` (function, line 40) `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)`
  - `pgl_run` (function, line 70) `void pgl_run(pgl_load *l)`
  - `pgl_fonts_new` (function, line 108) `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
  - `fetch_keep` (function, line 130) `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `fetch_kept` (function, line 144) `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)`
  - `pgl_fonts_run` (function, line 157) `void pgl_fonts_run(pgl_fonts *f)`
  - `pgl_fonts_apply` (function, line 162) `int pgl_fonts_apply(pgl_fonts *f)`
  - `pgl_fonts_url` (function, line 167) `const char *pgl_fonts_url(const pgl_fonts *f)`
  - `pgl_fonts_free` (function, line 169) `void pgl_fonts_free(pgl_fonts *f)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `PGL_CSS_MAX_SHEETS` (macro, line 17) `#define PGL_CSS_MAX_SHEETS`
  - `PGL_CSS_MAX_BYTES` (macro, line 18) `#define PGL_CSS_MAX_BYTES`
  - `PGL_FONTS_MAX` (macro, line 19) `#define PGL_FONTS_MAX`
- Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`

## src/page_view.c
- Doc: round_pct: Rounds a font-size percent to int, clamped to the same window one declaration gets.
- Layer: presentation
- Language: c
- Symbols:
  - `round_pct` (function, line 32) `int round_pct(double pct)`
  - `cp1252_to_ucs` (function, line 51) `static unsigned int cp1252_to_ucs(unsigned char c)`
  - `utf8_encode` (function, line 65) `static size_t utf8_encode(unsigned int cp, char *out)`
  - `utf8_sanitized_dup` (function, line 78) `static char *utf8_sanitized_dup(const char *s)`
  - `dup_n` (function, line 112) `char *dup_n(const char *s, size_t n)`
  - `run_init_common` (function, line 126) `static void run_init_common(pv_run *r)`
  - `pv_ptrmap_slot` (function, line 250) `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
  - `pv_ptrmap_get` (function, line 260) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
  - `pv_ptrmap_put` (function, line 268) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
  - `pv_ptrmap_free` (function, line 290) `void pv_ptrmap_free(pv_ptrmap *m)`
  - `pv_node_map_init` (function, line 296) `static int pv_node_map_init(pv_node_map *m)`
  - `pv_node_map_free` (function, line 306) `void pv_node_map_free(pv_node_map *m)`
  - `pv_node_map_build` (function, line 358) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...`
  - `pv_new` (function, line 369) `pv_view *pv_new(void)`
  - `pv_append` (function, line 373) `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
  - `pv_append_image` (function, line 408) `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_input` (function, line 438) `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
  - `pv_append_video` (function, line 478) `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
  - `pv_append_svg` (function, line 514) `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
  - `pv_set_emphasis` (function, line 543) `void pv_set_emphasis(pv_view *v, int bold, int italic)`
  - `pv_set_indent` (function, line 550) `void pv_set_indent(pv_view *v, int indent)`
  - `pv_set_color` (function, line 555) `void pv_set_color(pv_view *v, int fg_rgb)`
  - `pv_set_bgcolor` (function, line 560) `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
  - `pv_set_text_style` (function, line 565) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
  - `pv_set_grad_text` (function, line 576) `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
  - `pv_set_text_ext` (function, line 584) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
  - `ignored` (function, line 628) `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
  - `pv_set_container` (function, line 643) `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
  - `pv_set_row_span` (function, line 658) `void pv_set_row_span(pv_view *v, int row_span)`
  - `pv_set_grid_area` (function, line 662) `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
  - `pv_set_grid` (function, line 669) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
  - `pv_set_grid_rows` (function, line 679) `void pv_set_grid_rows(pv_view *v, int grid_rows)`
  - `pv_set_cont_box` (function, line 683) `void pv_set_cont_box(pv_view *v, int cont_box_id)`
  - `pv_set_flex` (function, line 687) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
  - `pv_set_flex_mauto` (function, line 699) `void pv_set_flex_mauto(pv_view *v, int mauto)`
  - `pv_set_cont_item` (function, line 705) `void pv_set_cont_item(pv_view *v, int cont_item)`
  - `pv_set_float_w` (function, line 710) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
  - `pv_set_float` (function, line 721) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
  - `pv_set_box` (function, line 743) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
  - `pv_set_box_pct` (function, line 755) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
  - `pv_set_box_maxw` (function, line 766) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
  - `pv_set_ua_tag` (function, line 773) `void pv_set_ua_tag(pv_view *v, int ua_tag)`
  - `pv_set_node_id` (function, line 779) `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
  - `pv_set_block_id` (function, line 784) `void pv_set_block_id(pv_view *v, int block_id)`
  - `pv_set_own_box` (function, line 789) `void pv_set_own_box(pv_view *v, int box_id)`
  - `pv_set_replaced_valign` (function, line 794) `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
  - `pv_set_oof` (function, line 803) `void pv_set_oof(pv_view *v, int oof)`
  - `pv_set_justify_self` (function, line 808) `void pv_set_justify_self(pv_view *v, int justify_self)`
  - `pv_set_block_node` (function, line 813) `void pv_set_block_node(pv_view *v, dom_node_id id)`
  - `pv_set_br_line` (function, line 818) `void pv_set_br_line(pv_view *v, int br_line)`
  - `pv_set_input_checked` (function, line 823) `void pv_set_input_checked(pv_view *v, int checked)`
  - `pv_set_input_extent` (function, line 828) `void pv_set_input_extent(pv_view *v, int cols, int rows)`
  - `pv_set_input_placeholder` (function, line 835) `void pv_set_input_placeholder(pv_view *v, int ph_color)`
  - `pv_svg_append_root_attrs` (function, line 840) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
  - `pv_placeholder_color` (function, line 869) `int pv_placeholder_color(const css_style *ph)`
  - `pv_set_input_select_opts` (function, line 877) `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
  - `pv_add_cont_def` (function, line 885) `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
  - `pv_cont_count` (function, line 898) `size_t pv_cont_count(const pv_view *v)`
  - `pv_cont_at` (function, line 902) `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
  - `pv_add_box_def` (function, line 907) `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
  - `pv_free` (function, line 920) `void pv_free(pv_view *v)`
  - `pv_count` (function, line 939) `size_t pv_count(const pv_view *v)`
  - `pv_at` (function, line 943) `const pv_run *pv_at(const pv_view *v, size_t i)`
  - `pv_box_count` (function, line 948) `size_t pv_box_count(const pv_view *v)`
  - `pv_box_at` (function, line 952) `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
  - `li_ordinal` (function, line 962) `static int li_ordinal(const lxb_dom_node_t *li)`
  - `roman_marker` (function, line 988) `static void roman_marker(int n, int upper, char *out, size_t cap)`
  - `list_marker` (function, line 1013) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...`
  - `node_table_role` (function, line 1038) `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `nearest_table` (function, line 1056) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
        ...`
  - `parent_is_table_internal` (function, line 1095) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)`
  - `cell_has_nested_table` (function, line 1127) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)`
  - `next_skip` (function, line 1141) `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)`
  - `cell_span_attr` (function, line 1151) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
               ...`
  - `table_next_row` (function, line 1164) `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...`
  - `cell_is_rich` (function, line 1225) `static int cell_is_rich(const lxb_dom_node_t *cell)`
  - `cell_kind` (function, line 1249) `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)`
  - `cell_is_grid_item` (function, line 1258) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
  - `in_collected_cell` (function, line 1268) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `table_columns` (function, line 1284) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `table_columns_scan` (function, line 1293) `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
  - `style_single_text` (function, line 1319) `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)`
  - `append_style_text` (function, line 1333) `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)`
  - `collect_style_text` (function, line 1361) `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)`
  - `in_hidden_subtree` (function, line 1411) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...`
  - `in_boilerplate_subtree` (function, line 1442) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `in_closed_details_subtree` (function, line 1457) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)`
  - `pv_build` (function, line 1477) `pv_status pv_build(const hp_document *doc, pv_view **out)`
  - `pv_build_ex` (function, line 1481) `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
  - `pv_build_full` (function, line 1485) `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
  - `annotate_replaced_run` (function, line 1507) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...`
  - `pv_root_insets` (function, line 1591) `void pv_root_insets(const css_style *body, int out[4])`
  - `adopted_tail` (function, line 1603) `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)`
  - `append_after` (function, line 1618) `static void append_after(char **text, size_t *len, const char *tail, size_t tl)`
  - `collect_page_css` (function, line 1630) `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,
                            ...`
  - `pv_cnt_attr` (function, line 1663) `static const char *pv_cnt_attr(void *ctx, const char *name)`
  - `pv_cnt_resolve_field` (function, line 1676) `static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field)`
  - `pv_cnt_enter` (function, line 1687) `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_cnt_exit` (function, line 1713) `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...`
  - `pv_counters_pass` (function, line 1726) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`
  - `pv_build_styled` (function, line 1750) `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `bg_from_inline` (function, line 1760) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...`
  - `pv_build_cached` (function, line 1771) `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
  - `pv_build_cq` (function, line 1778) `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
  - `append_hidden_controls` (function, line 1788) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...`
  - `pv_css_drops` (function, line 1818) `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...`
  - `pv_computed_new` (function, line 1848) `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
  - `pv_computed_new_cached` (function, line 1853) `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
  - `pv_computed_get` (function, line 1867) `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
  - `pv_computed_free` (function, line 1889) `void pv_computed_free(pv_computed *pc)`
  - `positions` (function, line 101) `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
  - `_POSIX_C_SOURCE` (macro, line 7) `#define _POSIX_C_SOURCE`
- Depends on: `include/style_set.h`, `src/page_view_internal.h`

## src/page_view_internal.h
- Doc: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box...
- Layer: presentation
- Language: h
- Symbols:
  - `pv_ptrmap` (struct, line 79)
  - `pv_node_map` (struct, line 87)
  - `pv_cont_info` (struct, line 126)
  - `pv_item_track` (struct, line 209)
  - `pv_box_info` (struct, line 223)
  - `pv_container_reg` (struct, line 240)
  - `pv_after_pending` (struct, line 259)
  - `pv_box_reg` (struct, line 278)
  - `pv_var_node` (struct, line 299)
  - `pv_style_cache` (struct, line 328)
  - `pv_flow_reg` (struct, line 411)
  - `pv_root_els` (struct, line 423)
  - `form_rec` (struct, line 432)
  - `form_table` (struct, line 438)
  - `pv_flow_reg` (struct, line 449)
  - `pv_computed` (struct, line 486)
  - `pv_def_h` (struct, line 308)
  - `pv_cnt_attr_ctx` (struct, line 479)
  - `cols` (type_alias, line 126) `typedef struct pv_cont_info { int id, display, gap, justify, cols;`
  - `mb` (type_alias, line 223) `typedef struct pv_box_info { int l, r, w, center, mt, mb;`
  - `chain` (type_alias, line 299) `typedef struct pv_var_node { cvr_chain chain;`
  - `ignored` (function, line 96) `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
  - `address` (function, line 116) `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
  - `child` (function, line 124) `* child (NULL = anonymous item: text directly inside the container);`
  - `id` (function, line 148) `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
  - `them` (function, line 213) `* them (PV_BR_ATOM_SPACE);`
  - `it` (function, line 317) `* that stretch to it (Flexbox 9.8 rule 1);`
  - `round_pct` (function, line 493) `int round_pct(double pct);`
  - `dup_n` (function, line 494) `char *dup_n(const char *s, size_t n);`
  - `pv_ptrmap_get` (function, line 495) `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
  - `pv_ptrmap_put` (function, line 496) `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
  - `pv_ptrmap_free` (function, line 497) `void pv_ptrmap_free(pv_ptrmap *m);`
  - `pv_node_map_free` (function, line 498) `void pv_node_map_free(pv_node_map *m);`
  - `pv_node_map_build` (function, line 500) `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
  - `pv_new` (function, line 502) `pv_view *pv_new(void);`
  - `pv_set_emphasis` (function, line 516) `void pv_set_emphasis(pv_view *v, int bold, int italic);`
  - `pv_set_indent` (function, line 517) `void pv_set_indent(pv_view *v, int indent);`
  - `pv_set_color` (function, line 518) `void pv_set_color(pv_view *v, int fg_rgb);`
  - `pv_set_bgcolor` (function, line 519) `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
  - `pv_set_text_style` (function, line 520) `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
  - `pv_set_text_ext` (function, line 522) `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
  - `pv_set_container` (function, line 523) `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
  - `pv_set_row_span` (function, line 526) `void pv_set_row_span(pv_view *v, int row_span);`
  - `pv_set_grid_area` (function, line 527) `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
  - `pv_set_grid` (function, line 528) `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
  - `pv_set_grid_rows` (function, line 529) `void pv_set_grid_rows(pv_view *v, int grid_rows);`
  - `pv_set_cont_box` (function, line 530) `void pv_set_cont_box(pv_view *v, int cont_box_id);`
  - `pv_set_flex` (function, line 531) `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
  - `pv_set_flex_mauto` (function, line 533) `void pv_set_flex_mauto(pv_view *v, int mauto);`
  - `pv_set_cont_item` (function, line 534) `void pv_set_cont_item(pv_view *v, int cont_item);`
  - `pv_set_float_w` (function, line 535) `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
  - `pv_set_float` (function, line 537) `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
  - `pv_set_box` (function, line 542) `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
  - `pv_set_box_pct` (function, line 544) `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
  - `pv_set_box_maxw` (function, line 546) `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
  - `pv_set_ua_tag` (function, line 547) `void pv_set_ua_tag(pv_view *v, int ua_tag);`
  - `pv_set_node_id` (function, line 548) `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
  - `pv_set_block_id` (function, line 549) `void pv_set_block_id(pv_view *v, int block_id);`
  - `pv_set_own_box` (function, line 550) `void pv_set_own_box(pv_view *v, int box_id);`
  - `pv_set_oof` (function, line 551) `void pv_set_oof(pv_view *v, int oof);`
  - `pv_set_replaced_valign` (function, line 553) `void pv_set_replaced_valign(pv_view *v, const css_style *cs);`
  - `pv_set_justify_self` (function, line 554) `void pv_set_justify_self(pv_view *v, int justify_self);`
  - `pv_set_block_node` (function, line 555) `void pv_set_block_node(pv_view *v, dom_node_id id);`
  - `pv_set_br_line` (function, line 556) `void pv_set_br_line(pv_view *v, int br_line);`
  - `pv_set_input_checked` (function, line 557) `void pv_set_input_checked(pv_view *v, int checked);`
  - `pv_set_input_placeholder` (function, line 558) `void pv_set_input_placeholder(pv_view *v, int ph_color);`
  - `pv_svg_append_root_attrs` (function, line 559) `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
  - `pv_placeholder_color` (function, line 561) `int pv_placeholder_color(const css_style *ph);`
  - `pv_set_input_select_opts` (function, line 562) `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
  - `pv_free` (function, line 565) `void pv_free(pv_view *v);`
  - `node_next` (function, line 566) `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
  - `is_block_tag` (function, line 567) `int is_block_tag(lxb_tag_id_t t);`
  - `is_block_like` (function, line 568) `int is_block_like(lxb_tag_id_t t, css_display display);`
  - `is_out_of_flow` (function, line 569) `int is_out_of_flow(const css_style *cs);`
  - `is_block_like_style` (function, line 570) `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
  - `generates_box_style` (function, line 571) `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
  - `causes_block_break` (function, line 572) `int causes_block_break(lxb_tag_id_t t, css_display display);`
  - `pre_ancestor` (function, line 573) `int pre_ancestor(const lxb_dom_node_t *n);`
  - `text_node_is_blank` (function, line 574) `int text_node_is_blank(const lxb_dom_node_t *c);`
  - `heading_level` (function, line 576) `int heading_level(lxb_tag_id_t t);`
  - `node_tag` (function, line 577) `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
  - `in_skipped_subtree` (function, line 578) `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
  - `font_color_attr` (function, line 580) `int font_color_attr(lxb_dom_element_t *el);`
  - `item_ordinal` (function, line 581) `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
  - `pv_text_ext_reset` (function, line 582) `void pv_text_ext_reset(pv_text_ext *e);`
  - `pv_text_ext_merge` (function, line 583) `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
  - `css_has_hbox` (function, line 584) `int css_has_hbox(const css_style *cs);`
  - `pv_mauto_of` (function, line 585) `int pv_mauto_of(const css_style *cs);`
  - `css_hbox_resolve` (function, line 586) `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
  - `pv_control_frame_cleared` (function, line 587) `int pv_control_frame_cleared(const css_style *cs);`
  - `ua_field_background` (function, line 588) `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
  - `css_has_boxdeco` (function, line 589) `int css_has_boxdeco(const css_style *cs);`
  - `cont_reg_init` (function, line 590) `int cont_reg_init(pv_container_reg *reg, size_t cap);`
  - `cont_reg_free` (function, line 591) `void cont_reg_free(pv_container_reg *reg);`
  - `container_id` (function, line 592) `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
  - `link_cont_chain` (function, line 593) `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
  - `link_table_cont` (function, line 595) `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
  - `annotate_flow_run` (function, line 597) `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
  - `box_reg_has` (function, line 603) `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);`
  - `box_reg_free` (function, line 604) `void box_reg_free(pv_box_reg *r);`
  - `box_reg_id` (function, line 605) `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
  - `pseudo_box_reg` (function, line 607) `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
  - `pseudo_inline_reg` (function, line 610) `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...`
  - `pseudo_generates_box` (function, line 612) `int pseudo_generates_box(const css_style *ps);`
  - `pseudo_is_oof` (function, line 613) `int pseudo_is_oof(const css_style *ps);`
  - `pseudo_inline_box` (function, line 614) `int pseudo_inline_box(const css_style *ps);`
  - `pseudo_text_style` (function, line 615) `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
  - `pseudo_is_block` (function, line 617) `int pseudo_is_block(const css_style *ps);`
  - `pseudo_key` (function, line 618) `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
  - `pv_style_cache_init` (function, line 619) `int pv_style_cache_init(pv_style_cache *c);`
  - `pv_style_cache_free` (function, line 620) `void pv_style_cache_free(pv_style_cache *c);`
  - `pv_style_cache_reserve` (function, line 621) `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
  - `pv_cached_font_px` (function, line 626) `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);`
  - `pv_parent_element` (function, line 627) `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
  - `pv_table_spacing` (function, line 628) `int pv_table_spacing(const css_style *cs);`
  - `cached_element_style_ref` (function, line 629) `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_inherited_color` (function, line 631) `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `svg_css_paint_attrs` (function, line 635) `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
  - `inherited_text_color` (function, line 637) `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `is_inline_container_style` (function, line 639) `int is_inline_container_style(const css_style *cs);`
  - `parent_is_author_container` (function, line 640) `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
  - `box_reg_id_ex` (function, line 642) `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
  - `subtree_is_oof` (function, line 646) `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `apply_css_replaced_size` (function, line 648) `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
  - `css_replaced_h_fixed` (function, line 650) `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
  - `nearest_ancestor_content_width` (function, line 652) `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
  - `css_to_fx_justify` (function, line 656) `int css_to_fx_justify(css_justify j);`
  - `mono_generic_size` (function, line 657) `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
  - `col_free_share` (function, line 658) `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
  - `is_layout_container` (function, line 660) `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
  - `css_inline_boxdeco` (function, line 662) `int css_inline_boxdeco(const css_style *cs);`
  - `li_is_list_item` (function, line 663) `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_deep_text_oof_before` (function, line 665) `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `pv_element_has_before` (function, line 667) `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `subtree_has_own_text` (function, line 669) `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `media_has_source` (function, line 672) `int media_has_source(const lxb_dom_node_t *n);`
  - `element_is_content_leaf` (function, line 673) `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
  - `resolve_context` (function, line 675) `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
  - `out` (function, line 688) `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
  - `collapse_ws` (function, line 693) `char *collapse_ws(const char *s, size_t n);`
  - `pv_frame_marked` (function, line 694) `int pv_frame_marked(const lxb_dom_node_t *n);`
  - `parse_dim` (function, line 695) `int parse_dim(const lxb_char_t *s, size_t len);`
  - `srcset_best_url` (function, line 696) `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
  - `srcset_slot_width` (function, line 699) `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
  - `srcset_first_url` (function, line 701) `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
  - `find_body` (function, line 703) `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
  - `root_style_dup` (function, line 705) `char *root_style_dup(const pv_root_els *roots);`
  - `root_els_match` (function, line 706) `int root_els_match(void *ctx, const css_sel *sel);`
  - `collect_root_scope` (function, line 707) `char *collect_root_scope(lxb_dom_node_t *root);`
  - `acquire_page_sheet` (function, line 708) `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int...`
  - `forms_free` (function, line 711) `void forms_free(form_table *ft);`
  - `attr_dup` (function, line 712) `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
  - `forms_add` (function, line 713) `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
  - `form_for` (function, line 714) `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `collect_text` (function, line 716) `char *collect_text(const lxb_dom_node_t *el);`
  - `control_chars` (function, line 718) `int control_chars(lxb_dom_element_t *el, const char *name);`
  - `describe_control` (function, line 719) `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
  - `list_marker` (function, line 723) `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
  - `nearest_table` (function, line 726) `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `nearest_row` (function, line 728) `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
  - `parent_is_table_internal` (function, line 730) `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
  - `cell_has_nested_table` (function, line 731) `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
  - `cell_span_attr` (function, line 732) `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);`
  - `table_cell_pos` (function, line 734) `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);`
  - `cell_is_grid_item` (function, line 736) `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `in_collected_cell` (function, line 738) `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
  - `table_columns` (function, line 740) `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
  - `in_hidden_subtree` (function, line 741) `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
  - `in_boilerplate_subtree` (function, line 744) `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `in_closed_details_subtree` (function, line 745) `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
  - `annotate_replaced_run` (function, line 746) `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
  - `pv_root_insets` (function, line 751) `void pv_root_insets(const css_style *body, int out[4]);`
  - `collect_page_css` (function, line 752) `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
  - `pv_counters_pass` (function, line 754) `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
  - `bg_from_inline` (function, line 755) `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
  - `append_hidden_controls` (function, line 757) `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`
  - `FREEDOM_PAGE_VIEW_INTERNAL_H` (macro, line 7) `#define FREEDOM_PAGE_VIEW_INTERNAL_H`
  - `PV_MAX_DIM` (macro, line 55) `#define PV_MAX_DIM`
  - `PV_FONT_REL_MIN` (macro, line 60) `#define PV_FONT_REL_MIN`
  - `PV_FONT_REL_MAX` (macro, line 61) `#define PV_FONT_REL_MAX`
  - `PV_FONT_CHAIN_MAX` (macro, line 67) `#define PV_FONT_CHAIN_MAX`
  - `PV_FONT_PCT_MIN` (macro, line 68) `#define PV_FONT_PCT_MIN`
  - `PV_FONT_PCT_MAX` (macro, line 69) `#define PV_FONT_PCT_MAX`
  - `PV_NODE_MAP_INIT_CAP` (macro, line 85) `#define PV_NODE_MAP_INIT_CAP`
  - `PV_COLOR_TOKEN_MAX` (macro, line 97) `#define PV_COLOR_TOKEN_MAX`
  - `PV_MAX_GRID_COLS` (macro, line 105) `#define PV_MAX_GRID_COLS`
  - `PV_MAX_BOXES` (macro, line 113) `#define PV_MAX_BOXES`
  - `PV_ATOM_SPACE_MAX` (macro, line 218) `#define PV_ATOM_SPACE_MAX`
  - `PV_STYLE_RETIRE_MAX` (macro, line 326) `#define PV_STYLE_RETIRE_MAX`
  - `PV_CQ_NODES_MAX` (macro, line 370) `#define PV_CQ_NODES_MAX`
  - `PV_STYLE_RESERVE_MAX` (macro, line 374) `#define PV_STYLE_RESERVE_MAX`
  - `PV_MAX_INLINE_ROW_ITEMS` (macro, line 405) `#define PV_MAX_INLINE_ROW_ITEMS`
  - `PV_TEXTLESS_DEPTH_MAX` (macro, line 409) `#define PV_TEXTLESS_DEPTH_MAX`
  - `PV_FRAME_URL_MAX` (macro, line 419) `#define PV_FRAME_URL_MAX`
  - `PV_CELL_NESTED` (macro, line 463) `#define PV_CELL_NESTED`
  - `PV_CELL_RICH` (macro, line 464) `#define PV_CELL_RICH`
  - `PV_MAX_STYLE_BYTES` (macro, line 469) `#define PV_MAX_STYLE_BYTES`
  - `PV_UA_BUTTON_FACE` (macro, line 623) `#define PV_UA_BUTTON_FACE`
  - `PV_UA_BUTTON_EDGE` (macro, line 624) `#define PV_UA_BUTTON_EDGE`
  - `PV_UA_BUTTON_RADIUS` (macro, line 625) `#define PV_UA_BUTTON_RADIUS`
  - `PV_SVG_MARKUP_DEPTH` (macro, line 690) `#define PV_SVG_MARKUP_DEPTH`
- Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
- Imported by: `src/page_view.c`, `src/pv_container.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`

## src/pdf_export.c
- Layer: utility
- Language: c
- Symbols:
  - `pe_safe_basename` (function, line 25) `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)`
  - `pe_build_path_ext` (function, line 66) `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,
                ...`
  - `pe_build_path` (function, line 91) `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)`
  - `pe_paginate` (function, line 95) `size_t pe_paginate(const double *tops, const double *heights, size_t n,
                   double...`
- Depends on: `include/pdf_export.h`

## src/perf_trace.c
- Layer: utility
- Language: c
- Symbols:
  - `pt_init` (function, line 16) `void pt_init(pt_trace *t)`
  - `pt_elapsed_us` (function, line 21) `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)`
  - `pt_record` (function, line 26) `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)`
  - `pt_count` (function, line 35) `size_t pt_count(const pt_trace *t, pt_stage stage)`
  - `pt_last_us` (function, line 40) `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)`
  - `pt_min_us` (function, line 49) `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)`
  - `pt_max_us` (function, line 60) `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)`
  - `cmp_u64` (function, line 71) `static int cmp_u64(const void *a, const void *b)`
  - `pt_median_us` (function, line 79) `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)`
  - `pt_stage_name` (function, line 89) `const char *pt_stage_name(pt_stage stage)`
  - `pt_format` (function, line 109) `size_t pt_format(const pt_trace *t, char *buf, size_t cap)`
  - `PT_LINE_CAP` (macro, line 107) `#define PT_LINE_CAP`
- Depends on: `include/perf_trace.h`


Next: [KB_src_p11.md](KB_src_p11.md)
