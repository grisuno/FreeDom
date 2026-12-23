# API (page 21 of 26)
Previous: [API_p20.md](API_p20.md)

## src/net_realm.c
Depends on: `include/net_realm.h`
- `lower` (function) `src/net_realm.c:17` `static char lower(char c)`
- `ends_with_realm` (function) `src/net_realm.c:23` `static int ends_with_realm(const char *host, size_t n, const char *suffix)` -- True if the lowercased host (length n) ends with ".suffix" AND has at least one * non-empty label before the dot....
- `nr_classify_host` (function) `src/net_realm.c:34` `nr_realm nr_classify_host(const char *host)`
- `host_of` (function) `src/net_realm.c:52` `static int host_of(const char *url, char *out, size_t out_size)` -- Extracts the host of scheme://host[:port][/...] into out (lowercased not required * here; nr_classify_host lowercases).
- `nr_classify_url` (function) `src/net_realm.c:68` `nr_realm nr_classify_url(const char *url)`
- `nr_route_for` (function) `src/net_realm.c:74` `nr_route nr_route_for(const char *url, nr_config cfg)`
- `nr_realm_allows_http` (function) `src/net_realm.c:88` `int nr_realm_allows_http(nr_realm r)`
- `nr_realm_name` (function) `src/net_realm.c:94` `const char *nr_realm_name(nr_realm r)`
- `nr_route_name` (function) `src/net_realm.c:103` `const char *nr_route_name(nr_route r)`

## src/os_sandbox.c
Depends on: `include/os_sandbox.h`
- `os_decoder_soft_denies` (function) `src/os_sandbox.c:63` `int os_decoder_soft_denies(long syscall_nr)`
- `os_policy_allows` (function) `src/os_sandbox.c:69` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:76` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:82` `int os_prot_allowed(long syscall_nr, unsigned long prot)` -- W^X mirror: mmap/mprotect keep their membership but lose any request that asks * for executable memory.
- `os_no_dump` (function) `src/os_sandbox.c:92` `os_status os_no_dump(void)` -- Anti-dump defense in depth: undumpable + no core file, so neither a crash nor a foreign ptrace can exfiltrate worker...
- `os_cap_memory` (function) `src/os_sandbox.c:110` `os_status os_cap_memory(size_t bytes)` -- under a pre-existing lower hard cap, so its failure is non-fatal. struct rlimit rl = { .rlim_cur = 0, .rlim_max = 0...
- `excluded` (function) `src/os_sandbox.c:129` `* intentionally excluded (they need /proc remounting and a post-unshare fork). */
int os_namespac...`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:134` `os_status os_isolate_namespaces(void)`
- `os_policy_allows` (function) `src/os_sandbox.c:146` `int os_policy_allows(long syscall_nr)`
- `os_policy_size` (function) `src/os_sandbox.c:147` `size_t os_policy_size(void)`
- `os_prot_allowed` (function) `src/os_sandbox.c:148` `int os_prot_allowed(long syscall_nr, unsigned long prot)`
- `os_no_dump` (function) `src/os_sandbox.c:151` `os_status os_no_dump(void)`
- `os_cap_memory` (function) `src/os_sandbox.c:152` `os_status os_cap_memory(size_t bytes)`
- `os_harden` (function) `src/os_sandbox.c:154` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:155` `os_status os_harden_decoder(void)`
- `os_namespace_flags` (function) `src/os_sandbox.c:157` `int os_namespace_flags(void)`
- `os_isolate_namespaces` (function) `src/os_sandbox.c:158` `os_status os_isolate_namespaces(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:159` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:160` `os_status os_helper_harden(void)`
- `harden_filter` (function) `src/os_sandbox.c:189` `static os_status harden_filter(os_violation action, int soft_open)`
- `number` (function) `src/os_sandbox.c:201` `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD | BPF_W |...`
- `headroom` (function) `src/os_sandbox.c:256` `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));`
- `os_harden` (function) `src/os_sandbox.c:269` `os_status os_harden(os_violation action)`
- `os_harden_decoder` (function) `src/os_sandbox.c:271` `os_status os_harden_decoder(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:291` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:297` `os_status os_helper_harden(void)`
- `os_helper_denies` (function) `src/os_sandbox.c:329` `int os_helper_denies(long syscall_nr)`
- `os_helper_harden` (function) `src/os_sandbox.c:330` `os_status os_helper_harden(void)`
- `os_harden_decoder` (function) `src/os_sandbox.c:336` `os_status os_harden_decoder(void)`
- `ll_create_ruleset` (function) `src/os_sandbox.c:354` `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,
                         ...`
- `ll_add_rule` (function) `src/os_sandbox.c:359` `static long ll_add_rule(int fd, enum landlock_rule_type type,
                        const void ...`
- `ll_restrict_self` (function) `src/os_sandbox.c:364` `static long ll_restrict_self(int fd, uint32_t flags)`
- `ll_handled` (function) `src/os_sandbox.c:380` `static uint64_t ll_handled(int abi)` -- The set of FS rights the ruleset handles, masked to what this ABI supports so * landlock_create_ruleset does not...
- `ll_read_access` (function) `src/os_sandbox.c:394` `static uint64_t ll_read_access(uint64_t handled)`
- `ll_file_access` (function) `src/os_sandbox.c:400` `static uint64_t ll_file_access(uint64_t handled)`
- `os_landlock_abi` (function) `src/os_sandbox.c:411` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:417` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`
- `fields` (function) `src/os_sandbox.c:429` `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...`
- `os_landlock_abi` (function) `src/os_sandbox.c:460` `int os_landlock_abi(void)`
- `os_landlock_restrict` (function) `src/os_sandbox.c:461` `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)`

## src/page_load.c
Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont.h`, `include/webfont_load.h`
- `dup_n` (function) `src/page_load.c:22` `static char *dup_n(const char *s, size_t n)`
- `pgl_css_free` (function) `src/page_load.c:31` `void pgl_css_free(pgl_css *c)`
- `css_sink` (function) `src/page_load.c:41` `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` -- c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for (size_t i = 0; i < c->n; ++i) {...
- `pgl_run` (function) `src/page_load.c:76` `void pgl_run(pgl_load *l)`
- `pgl_fonts_new` (function) `src/page_load.c:114` `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
- `fetch_keep` (function) `src/page_load.c:136` `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- if (css != NULL) { f->css = *css; memset(css, 0, sizeof *css); } f->fetch = fetch; f->fetch_ctx = fetch_ctx...
- `fetch_kept` (function) `src/page_load.c:150` `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) { pgl_fonts *f =...
- `pgl_fonts_run` (function) `src/page_load.c:163` `void pgl_fonts_run(pgl_fonts *f)`
- `pgl_fonts_apply` (function) `src/page_load.c:168` `int pgl_fonts_apply(pgl_fonts *f)`
- `pgl_fonts_url` (function) `src/page_load.c:173` `const char *pgl_fonts_url(const pgl_fonts *f)`
- `pgl_fonts_free` (function) `src/page_load.c:175` `void pgl_fonts_free(pgl_fonts *f)`

## src/page_menu.c
Depends on: `include/page_menu.h`
- `height_of` (function) `src/page_menu.c:12` `static double height_of(pm_action a, double row_h)`
- `add` (function) `src/page_menu.c:15` `static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled)` -- /* page_menu (pm_) -- the right-click menu. spec/page_menu.md. #include "page_menu.h" #include <math.h> #include...
- `quote` (function) `src/page_menu.c:29` `static void quote(const char *s, char *out, size_t cap)` -- static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled) { int line = b->line &&...
- `add_extension` (function) `src/page_menu.c:38` `static void add_extension(build *b, const pm_ext *x)`
- `pm_build` (function) `src/page_menu.c:57` `size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap)`
- `pm_place` (function) `src/page_menu.c:112` `void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double ...`
- `pm_row_y` (function) `src/page_menu.c:130` `double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i)`
- `pm_takes` (function) `src/page_menu.c:136` `int pm_takes(const pm_row *r)`
- `pm_row_at` (function) `src/page_menu.c:138` `int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y)`
- `pm_step` (function) `src/page_menu.c:149` `int pm_step(const pm_row *rows, size_t n, int from, int dir)`

## src/page_view.c
Depends on: `include/css_import.h`, `include/flat_tree.h`, `include/style_set.h`, `include/webfont.h`, `src/page_view_internal.h`
- `round_font` (function) `src/page_view.c:34` `int round_font(double units)` -- Rounds a font-size share (CSS_FONT_ONE units) to int, clamped to the same window one declaration gets.
- `cp1252_to_ucs` (function) `src/page_view.c:53` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/page_view.c:67` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF, which covers all Windows-1252 targets) as * UTF-8 into out (up to 3 bytes); returns...
- `utf8_sanitized_dup` (function) `src/page_view.c:80` `static char *utf8_sanitized_dup(const char *s)`
- `positions` (function) `src/page_view.c:103` `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
- `dup_n` (function) `src/page_view.c:114` `char *dup_n(const char *s, size_t n)`
- `run_init_common` (function) `src/page_view.c:128` `static void run_init_common(pv_run *r)` -- Common field initialization shared by all append helpers.
- `pv_ptrmap_slot` (function) `src/page_view.c:261` `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
- `pv_ptrmap_get` (function) `src/page_view.c:271` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
- `pv_ptrmap_put` (function) `src/page_view.c:279` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
- `pv_ptrmap_free` (function) `src/page_view.c:301` `void pv_ptrmap_free(pv_ptrmap *m)`
- `pv_node_map_init` (function) `src/page_view.c:307` `static int pv_node_map_init(pv_node_map *m)`
- `pv_node_map_free` (function) `src/page_view.c:317` `void pv_node_map_free(pv_node_map *m)`
- `pv_node_map_build` (function) `src/page_view.c:369` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...` -- Builds a document-order map of all element nodes under root.
- `pv_new` (function) `src/page_view.c:380` `pv_view *pv_new(void)`
- `pv_append` (function) `src/page_view.c:384` `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
- `pv_append_image` (function) `src/page_view.c:420` `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_input` (function) `src/page_view.c:450` `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
- `pv_append_video` (function) `src/page_view.c:490` `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_svg` (function) `src/page_view.c:526` `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
- `pv_set_emphasis` (function) `src/page_view.c:555` `void pv_set_emphasis(pv_view *v, int bold, int italic)`
- `pv_set_indent` (function) `src/page_view.c:562` `void pv_set_indent(pv_view *v, int indent)`
- `pv_set_color` (function) `src/page_view.c:567` `void pv_set_color(pv_view *v, int fg_rgb)`
- `pv_set_bgcolor` (function) `src/page_view.c:572` `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
- `pv_set_text_style` (function) `src/page_view.c:577` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
- `pv_set_grad_text` (function) `src/page_view.c:588` `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
- `pv_settle_weights` (function) `src/page_view.c:596` `void pv_settle_weights(pv_view *v)`
- `pv_set_text_ext` (function) `src/page_view.c:606` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
- `ignored` (function) `src/page_view.c:652` `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
- `pv_set_container` (function) `src/page_view.c:667` `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
- `pv_set_row_span` (function) `src/page_view.c:682` `void pv_set_row_span(pv_view *v, int row_span)`
- `pv_set_grid_area` (function) `src/page_view.c:686` `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
- `pv_set_grid` (function) `src/page_view.c:693` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
- `pv_set_grid_rows` (function) `src/page_view.c:703` `void pv_set_grid_rows(pv_view *v, int grid_rows)`
- `pv_set_cont_box` (function) `src/page_view.c:707` `void pv_set_cont_box(pv_view *v, int cont_box_id)`
- `pv_set_flex` (function) `src/page_view.c:711` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
- `pv_set_flex_mauto` (function) `src/page_view.c:723` `void pv_set_flex_mauto(pv_view *v, int mauto)`
- `pv_set_cont_item` (function) `src/page_view.c:729` `void pv_set_cont_item(pv_view *v, int cont_item)`
- `pv_set_float_w` (function) `src/page_view.c:734` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
- `pv_set_float` (function) `src/page_view.c:745` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
- `pv_set_box` (function) `src/page_view.c:767` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
- `pv_set_box_pct` (function) `src/page_view.c:779` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
- `pv_set_box_maxw` (function) `src/page_view.c:790` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
- `pv_set_ua_tag` (function) `src/page_view.c:797` `void pv_set_ua_tag(pv_view *v, int ua_tag)`
- `pv_set_node_id` (function) `src/page_view.c:803` `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
- `pv_set_block_id` (function) `src/page_view.c:808` `void pv_set_block_id(pv_view *v, int block_id)`
- `pv_set_own_box` (function) `src/page_view.c:813` `void pv_set_own_box(pv_view *v, int box_id)`
- `pv_set_replaced_valign` (function) `src/page_view.c:818` `void pv_set_replaced_valign(pv_view *v, const css_style *cs)`
- `pv_set_oof` (function) `src/page_view.c:827` `void pv_set_oof(pv_view *v, int oof)`
- `pv_set_justify_self` (function) `src/page_view.c:832` `void pv_set_justify_self(pv_view *v, int justify_self)`
- `pv_set_block_node` (function) `src/page_view.c:837` `void pv_set_block_node(pv_view *v, dom_node_id id)`
- `pv_set_br_line` (function) `src/page_view.c:842` `void pv_set_br_line(pv_view *v, int br_line)`
- `pv_set_input_checked` (function) `src/page_view.c:847` `void pv_set_input_checked(pv_view *v, int checked)`
- `pv_set_input_extent` (function) `src/page_view.c:852` `void pv_set_input_extent(pv_view *v, int cols, int rows)`
- `pv_set_input_placeholder` (function) `src/page_view.c:859` `void pv_set_input_placeholder(pv_view *v, int ph_color)`
- `pv_svg_append_root_attrs` (function) `src/page_view.c:864` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
- `pv_placeholder_color` (function) `src/page_view.c:893` `int pv_placeholder_color(const css_style *ph)`
- `pv_set_input_select_opts` (function) `src/page_view.c:901` `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
- `pv_add_cont_def` (function) `src/page_view.c:909` `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
- `pv_cont_count` (function) `src/page_view.c:922` `size_t pv_cont_count(const pv_view *v)`
- `pv_cont_at` (function) `src/page_view.c:926` `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
- `pv_add_box_def` (function) `src/page_view.c:931` `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
- `pv_free` (function) `src/page_view.c:944` `void pv_free(pv_view *v)`
- `pv_count` (function) `src/page_view.c:965` `size_t pv_count(const pv_view *v)`
- `pv_at` (function) `src/page_view.c:969` `const pv_run *pv_at(const pv_view *v, size_t i)`
- `pv_box_count` (function) `src/page_view.c:974` `size_t pv_box_count(const pv_view *v)`
- `pv_box_at` (function) `src/page_view.c:978` `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
- `li_ordinal` (function) `src/page_view.c:988` `static int li_ordinal(const lxb_dom_node_t *li)` -- 1-based position of an <li> among its <li> siblings (an <ol> counter, basic: the `start`/`value` attributes are out...
- `roman_marker` (function) `src/page_view.c:1014` `static void roman_marker(int n, int upper, char *out, size_t cap)` -- int k = 0; if (n < 1) n = 1; while (n > 0 && k < (int)sizeof buf) { int r = (n - 1) % 26; buf[k++] = (char)((upper ?...
- `list_marker` (function) `src/page_view.c:1039` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...` -- Builds the list marker for the first run of an <li>.
- `node_table_role` (function) `src/page_view.c:1068` `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- The table role of an element: its computed `display` when that names one, else the role the HTML user-agent sheet...
- `parent_is_table_internal` (function) `src/page_view.c:1129` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- Nonzero when n's DIRECT parent is table structure that is not a cell -- a table, a row group, a row or a column group.
- `cell_has_nested_table` (function) `src/page_view.c:1161` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` -- Nonzero if cell has a descendant table box: it is then a structural CONTAINER, not a leaf cell.
- `next_skip` (function) `src/page_view.c:1175` `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `cell_span_attr` (function) `src/page_view.c:1185` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max)` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `table_next_row` (function) `src/page_view.c:1197` `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...` -- The row after `from` among the rows of `table` in document order (from == NULL: the * first), skipping nested...
- `table_is_its_row` (function) `src/page_view.c:1212` `static int table_is_its_row(const lxb_dom_node_t *table, const pv_flow_reg *fr)` -- Cells written straight inside a table that has no row at all share ONE anonymous row (CSS 2.1 * 17.2.1), which the...
- `spans_whole_group` (function) `src/page_view.c:1217` `static int spans_whole_group(const lxb_dom_node_t *cell)` -- Cells written straight inside a table that has no row at all share ONE anonymous row (CSS 2.1 * 17.2.1), which the...
- `table_scan` (function) `src/page_view.c:1230` `static int table_scan(const lxb_dom_node_t *table, pv_ptrmap *pos, const pv_flow_reg *fr,
       ...` -- The slots of a table's cells (HTML 4.9.12): each takes the first column free in its row, past the cells beside it...
- `table_cell_slot` (function) `src/page_view.c:1269` `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_...` -- pv_ptrmap_put(pos, k, row * PV_MAX_GRID_COLS + at); if (down > 1) pv_ptrmap_put(pos, (const char *)k + 1, down); }...
- `cell_kind` (function) `src/page_view.c:1300` `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` -- Nonzero when flattening the cell to one text run would lose something: any element in it may carry a * style of its...
- `own_cell_align` (function) `src/page_view.c:1313` `static int own_cell_align(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache)` -- The vertical-align a table element settles for the cells inside it: its author style, else its * `valign` attribute...
- `cell_content_align` (function) `src/page_view.c:1329` `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache)` -- Where a cell's content sits when its row is taller (CSS 2.1 17.5.3), as a css_align_kw.
- `cell_is_walked` (function) `src/page_view.c:1345` `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr)` -- A cell whose content is walked (rich or holding a nested table) rather than collected into one run: *...
- `cell_is_grid_item` (function) `src/page_view.c:1349` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
- `in_collected_cell` (function) `src/page_view.c:1359` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell: its text was already emitted as one...
- `table_columns` (function) `src/page_view.c:1373` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` -- int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr) { for (const...
- `style_single_text` (function) `src/page_view.c:1384` `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` -- The single text child of <style> n (its whole sheet), or NULL when it has none or several: * only a one-piece sheet...
- `append_style_text` (function) `src/page_view.c:1398` `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` -- static const char *style_single_text(const lxb_dom_node_t *n, size_t *len) { const char *one = NULL; len = 0; for...
- `style_media` (function) `src/page_view.c:1421` `static const char *style_media(const lxb_dom_node_t *n, size_t *len)`
- `append_style_sheet` (function) `src/page_view.c:1429` `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` -- append_style_text honouring <style media> (HTML 4.2.6): the sheet goes inside "@media <list> {}" so the parser's own...
- `collect_style_text` (function) `src/page_view.c:1468` `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` -- Concatenates the text of every <style> element in the document (head included) into one owned, NUL-terminated...
- `hides_itself` (function) `src/page_view.c:1520` `static int hides_itself(const lxb_dom_node_t *p, const css_sheet *sheet, pv_style_cache *style_ca...` -- Nonzero if n or any ancestor up to base has display:none (from the <style> sheet or its inline style=). display:none...
- `in_hidden_subtree` (function) `src/page_view.c:1538` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- The verdict is the element's own or its parent's, so it is kept per element: the walk stops at * the first ancestor...
- `in_boilerplate_subtree` (function) `src/page_view.c:1568` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/ <footer>/<aside>).
- `in_closed_details_subtree` (function) `src/page_view.c:1583` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is inside a <details> without an `open` attribute and n is NOT inside its...
- `pv_build` (function) `src/page_view.c:1603` `pv_status pv_build(const hp_document *doc, pv_view **out)`
- `pv_build_ex` (function) `src/page_view.c:1607` `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
- `pv_build_full` (function) `src/page_view.c:1611` `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `annotate_replaced_run` (function) `src/page_view.c:1633` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...` -- Attaches the layout membership a replaced run needs to take part in its surroundings: flex/grid container identity...
- `tree_has_q` (function) `src/page_view.c:1708` `static int tree_has_q(const lxb_dom_node_t *root)`
- `pv_root_insets` (function) `src/page_view.c:1736` `void pv_root_insets(const css_style *body, int out[4])`
- `adopted_tail` (function) `src/page_view.c:1748` `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` -- The adopted tail of extern_css: the text after its LAST PV_ADOPTED_MARK (only the page writes on * either side, so a...
- `append_after` (function) `src/page_view.c:1763` `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` -- static const char mark[] = PV_ADOPTED_MARK; const size_t ml = sizeof mark - 1; head_len = len; tail_len = 0; for...
- `lift_data` (function) `src/page_view.c:1777` `static char *lift_data(dr_table *refs, char *text, size_t *len)` -- text (owned) with its long data: images named by references kept in refs (spec/data_refs.md); refs == * NULL drops...
- `collect_page_css` (function) `src/page_view.c:1787` `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css,
            ...` -- text (owned) with its long data: images named by references kept in refs (spec/data_refs.md); refs == * NULL drops...
- `pv_build_styled` (function) `src/page_view.c:1821` `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `bg_from_inline` (function) `src/page_view.c:1831` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...` -- True when the background a text run takes (resolve_context: the nearest ancestor's) is an INLINE element's: some...
- `pv_build_cached` (function) `src/page_view.c:1842` `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `pv_build_cq` (function) `src/page_view.c:1849` `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
- `append_hidden_controls` (function) `src/page_view.c:1859` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...` -- display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a CSRF token in a hidden <div>...
- `pv_css_drops` (function) `src/page_view.c:1889` `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...` -- Diagnostic counterpart to pv_build_styled: same document, same collected CSS text, same @media/root-scope context...
- `pv_computed_new` (function) `src/page_view.c:1919` `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
- `pv_computed_new_cached` (function) `src/page_view.c:1924` `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
- `inherit_text` (function) `src/page_view.c:1943` `static void inherit_text(css_style *st, const css_style *up)` -- if (root == NULL) return NULL; pv_computed *pc = (pv_computed *)calloc(1, sizeof *pc); if (pc == NULL) return NULL...
- `pv_computed_get` (function) `src/page_view.c:1956` `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
- `pv_computed_var` (function) `src/page_view.c:1991` `int pv_computed_var(pv_computed *pc, const void *native_el, const char *name, char *out, size_t cap)`
- `pv_computed_free` (function) `src/page_view.c:2005` `void pv_computed_free(pv_computed *pc)`

## src/page_view_internal.h
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
Imported by: `src/page_view.c`, `src/pv_clear.c`, `src/pv_collapse.c`, `src/pv_cols.c`, `src/pv_container.c`, `src/pv_counters.c`, `src/pv_generated.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_strut.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`
- `ignored` (function) `src/page_view_internal.h:94` `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
- `address` (function) `src/page_view_internal.h:115` `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
- `child` (function) `src/page_view_internal.h:123` `* child (NULL = anonymous item: text directly inside the container);`
- `id` (function) `src/page_view_internal.h:147` `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
- `them` (function) `src/page_view_internal.h:212` `* them (PV_BR_ATOM_SPACE);`
- `it` (function) `src/page_view_internal.h:321` `* that stretch to it (Flexbox 9.8 rule 1);`
- `round_font` (function) `src/page_view_internal.h:503` `int round_font(double units);`
- `dup_n` (function) `src/page_view_internal.h:504` `char *dup_n(const char *s, size_t n);`
- `pv_ptrmap_get` (function) `src/page_view_internal.h:505` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
- `pv_ptrmap_put` (function) `src/page_view_internal.h:506` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
- `pv_ptrmap_free` (function) `src/page_view_internal.h:507` `void pv_ptrmap_free(pv_ptrmap *m);`
- `pv_node_map_free` (function) `src/page_view_internal.h:508` `void pv_node_map_free(pv_node_map *m);`
- `pv_clear_pass` (function) `src/page_view_internal.h:511` `int pv_clear_pass(pv_view *v, const pv_node_map *map);` -- const css_sheet *sheet; int prefers_dark, page_scheme;   /* pv_scheme_init }; /* --- functions and data one unit...
- `pv_node_map_build` (function) `src/page_view_internal.h:512` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
- `pv_new` (function) `src/page_view_internal.h:514` `pv_view *pv_new(void);`
- `pv_set_emphasis` (function) `src/page_view_internal.h:528` `void pv_set_emphasis(pv_view *v, int bold, int italic);`
- `pv_set_indent` (function) `src/page_view_internal.h:529` `void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `src/page_view_internal.h:530` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `src/page_view_internal.h:531` `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
- `pv_set_text_style` (function) `src/page_view_internal.h:532` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
- `pv_set_text_ext` (function) `src/page_view_internal.h:534` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_settle_weights` (function) `src/page_view_internal.h:536` `void pv_settle_weights(pv_view *v);` -- const char *action, int form_id, int method); pv_status pv_append_video(pv_view *v, int heading, int block_break...
- `pv_set_container` (function) `src/page_view_internal.h:537` `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
- `pv_set_row_span` (function) `src/page_view_internal.h:540` `void pv_set_row_span(pv_view *v, int row_span);`
- `pv_set_grid_area` (function) `src/page_view_internal.h:541` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
- `pv_set_grid` (function) `src/page_view_internal.h:542` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_grid_rows` (function) `src/page_view_internal.h:543` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_cont_box` (function) `src/page_view_internal.h:544` `void pv_set_cont_box(pv_view *v, int cont_box_id);`
- `pv_set_flex` (function) `src/page_view_internal.h:545` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
- `pv_set_flex_mauto` (function) `src/page_view_internal.h:547` `void pv_set_flex_mauto(pv_view *v, int mauto);`
- `pv_set_cont_item` (function) `src/page_view_internal.h:548` `void pv_set_cont_item(pv_view *v, int cont_item);`
- `pv_set_float_w` (function) `src/page_view_internal.h:549` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
- `pv_set_float` (function) `src/page_view_internal.h:551` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `src/page_view_internal.h:556` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
- `pv_set_box_pct` (function) `src/page_view_internal.h:558` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
- `pv_set_box_maxw` (function) `src/page_view_internal.h:560` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
- `pv_set_ua_tag` (function) `src/page_view_internal.h:561` `void pv_set_ua_tag(pv_view *v, int ua_tag);`
- `pv_set_node_id` (function) `src/page_view_internal.h:562` `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
- `pv_set_block_id` (function) `src/page_view_internal.h:563` `void pv_set_block_id(pv_view *v, int block_id);`
- `pv_set_own_box` (function) `src/page_view_internal.h:564` `void pv_set_own_box(pv_view *v, int box_id);`
- `pv_set_oof` (function) `src/page_view_internal.h:565` `void pv_set_oof(pv_view *v, int oof);`
- `pv_set_replaced_valign` (function) `src/page_view_internal.h:567` `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` -- int float_oid, int float_oside, int float_oml, int float_oml_pct, int float_omr, int float_omr_pct); void...
- `pv_set_justify_self` (function) `src/page_view_internal.h:568` `void pv_set_justify_self(pv_view *v, int justify_self);`
- `pv_set_block_node` (function) `src/page_view_internal.h:569` `void pv_set_block_node(pv_view *v, dom_node_id id);`
- `pv_set_br_line` (function) `src/page_view_internal.h:570` `void pv_set_br_line(pv_view *v, int br_line);`
- `pv_set_input_checked` (function) `src/page_view_internal.h:571` `void pv_set_input_checked(pv_view *v, int checked);`
- `pv_set_input_placeholder` (function) `src/page_view_internal.h:572` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `src/page_view_internal.h:573` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
- `pv_placeholder_color` (function) `src/page_view_internal.h:575` `int pv_placeholder_color(const css_style *ph);`
- `pv_set_input_select_opts` (function) `src/page_view_internal.h:576` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
- `pv_free` (function) `src/page_view_internal.h:579` `void pv_free(pv_view *v);`
- `node_next` (function) `src/page_view_internal.h:580` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
- `pv_link_table` (function) `src/page_view_internal.h:582` `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);` -- void pv_set_justify_self(pv_view *v, int justify_self); void pv_set_block_node(pv_view *v, dom_node_id id); void...
- `is_block_tag` (function) `src/page_view_internal.h:583` `int is_block_tag(lxb_tag_id_t t);`
- `is_block_like` (function) `src/page_view_internal.h:584` `int is_block_like(lxb_tag_id_t t, css_display display);`
- `is_out_of_flow` (function) `src/page_view_internal.h:585` `int is_out_of_flow(const css_style *cs);`
- `gap_clear_of` (function) `src/page_view_internal.h:588` `int gap_clear_of(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` -- size_t *out_len); int pv_placeholder_color(const css_style *ph); void pv_set_input_select_opts(pv_view *v, const...
- `pv_clear_gap_leave` (function) `src/page_view_internal.h:598` `void pv_clear_gap_leave(pv_clear_gap *g, pv_view *v, const lxb_dom_node_t *n);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `pv_clear_gap_enter` (function) `src/page_view_internal.h:600` `void pv_clear_gap_enter(pv_clear_gap *g, const pv_view *v, const lxb_dom_node_t *n, int clear);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `is_block_like_style` (function) `src/page_view_internal.h:601` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
- `generates_box_style` (function) `src/page_view_internal.h:602` `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
- `is_mono_tag` (function) `src/page_view_internal.h:603` `int is_mono_tag(lxb_tag_id_t t);`
- `causes_block_break` (function) `src/page_view_internal.h:604` `int causes_block_break(lxb_tag_id_t t, css_display display);` -- Empty elements that clear floats between two runs (src/pv_clear.c): `el` is the one the walk is * in, `owed` what...
- `pre_ancestor` (function) `src/page_view_internal.h:605` `int pre_ancestor(const lxb_dom_node_t *n);`
- `text_node_is_blank` (function) `src/page_view_internal.h:606` `int text_node_is_blank(const lxb_dom_node_t *c);`
- `heading_level` (function) `src/page_view_internal.h:608` `int heading_level(lxb_tag_id_t t);`
- `node_tag` (function) `src/page_view_internal.h:609` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
- `in_skipped_subtree` (function) `src/page_view_internal.h:610` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
- `font_color_attr` (function) `src/page_view_internal.h:612` `int font_color_attr(lxb_dom_element_t *el);`
- `item_ordinal` (function) `src/page_view_internal.h:613` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
- `pv_text_ext_reset` (function) `src/page_view_internal.h:614` `void pv_text_ext_reset(pv_text_ext *e);`
- `pv_text_ext_merge` (function) `src/page_view_internal.h:615` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
- `css_has_hbox` (function) `src/page_view_internal.h:616` `int css_has_hbox(const css_style *cs);`
- `pv_mauto_of` (function) `src/page_view_internal.h:617` `int pv_mauto_of(const css_style *cs);`
- `css_hbox_resolve` (function) `src/page_view_internal.h:618` `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
- `pv_control_frame_cleared` (function) `src/page_view_internal.h:619` `int pv_control_frame_cleared(const css_style *cs);`
- `boxdef_from_style` (function) `src/page_view_internal.h:620` `void boxdef_from_style(pv_box_def *d, const css_style *cs);`
- `ua_field_background` (function) `src/page_view_internal.h:621` `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);`
- `css_has_boxdeco` (function) `src/page_view_internal.h:622` `int css_has_boxdeco(const css_style *cs);`
- `cont_reg_init` (function) `src/page_view_internal.h:623` `int cont_reg_init(pv_container_reg *reg, size_t cap);`
- `cont_reg_free` (function) `src/page_view_internal.h:624` `void cont_reg_free(pv_container_reg *reg);`
- `container_id` (function) `src/page_view_internal.h:625` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
- `link_cont_chain` (function) `src/page_view_internal.h:626` `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
- `link_table_cont` (function) `src/page_view_internal.h:628` `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
- `annotate_flow_run` (function) `src/page_view_internal.h:630` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
- `box_reg_has` (function) `src/page_view_internal.h:636` `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` -- int css_has_boxdeco(const css_style *cs); int cont_reg_init(pv_container_reg *reg, size_t cap); void...
- `box_reg_free` (function) `src/page_view_internal.h:637` `void box_reg_free(pv_box_reg *r);`
- `box_reg_id` (function) `src/page_view_internal.h:638` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
- `pseudo_box_reg` (function) `src/page_view_internal.h:640` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
- `pseudo_inline_reg` (function) `src/page_view_internal.h:643` `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` -- const pv_cont_info *cont); void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const...
- `pseudo_generates_box` (function) `src/page_view_internal.h:645` `int pseudo_generates_box(const css_style *ps);`
- `pseudo_is_oof` (function) `src/page_view_internal.h:646` `int pseudo_is_oof(const css_style *ps);`
- `pseudo_inline_box` (function) `src/page_view_internal.h:647` `int pseudo_inline_box(const css_style *ps);`
- `pseudo_text_ext` (function) `src/page_view_internal.h:651` `void pseudo_text_ext(pv_text_ext *e, const css_style *ps);` -- The generated text's font: the pseudo's own `font-family` (bucket, @font-face and list together, like...
- `pseudo_text_style` (function) `src/page_view_internal.h:652` `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
- `pseudo_is_block` (function) `src/page_view_internal.h:654` `int pseudo_is_block(const css_style *ps);`
- `pseudo_key` (function) `src/page_view_internal.h:655` `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
- `clears_floats` (function) `src/page_view_internal.h:656` `int clears_floats(const css_style *cs);`
- `oof_line_step` (function) `src/page_view_internal.h:658` `int oof_line_step(oof_line *o, int oof, int *pending_break, const lxb_dom_node_t **prev_block);` -- The generated text's font: the pseudo's own `font-family` (bucket, @font-face and list together, like...
- `within` (function) `src/page_view_internal.h:683` `* within (NULL = anywhere), emits the ::after nobody else did. */ pv_status pv_gen_leave(pv_gen *g, const...`
- `pv_style_cache_init` (function) `src/page_view_internal.h:685` `int pv_style_cache_init(pv_style_cache *c);`
- `pv_style_cache_free` (function) `src/page_view_internal.h:686` `void pv_style_cache_free(pv_style_cache *c);`
- `pv_style_cache_reserve` (function) `src/page_view_internal.h:687` `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
- `pv_scheme_init` (function) `src/page_view_internal.h:701` `void pv_scheme_init(pv_style_cache *cache, lxb_dom_node_t *root, int prefers_dark);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_cached_font_px` (function) `src/page_view_internal.h:705` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_cached_line_scale` (function) `src/page_view_internal.h:706` `int pv_cached_line_scale(const pv_style_cache *cache, const lxb_dom_node_t *node);`
- `pv_set_strut` (function) `src/page_view_internal.h:708` `void pv_set_strut(pv_view *v, const lxb_dom_node_t *text, const css_sheet *sheet, pv_style_cache *cache);` -- What PV_UA_CSS writes for ButtonText/FieldText and LinkText: colours no author would, turned into * the used...
- `pv_parent_element` (function) `src/page_view_internal.h:709` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
- `pv_table_spacing` (function) `src/page_view_internal.h:710` `int pv_table_spacing(const css_style *cs);`
- `cached_element_style_ref` (function) `src/page_view_internal.h:711` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_inherited_color` (function) `src/page_view_internal.h:713` `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `svg_css_paint_attrs` (function) `src/page_view_internal.h:717` `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
- `inherited_text_color` (function) `src/page_view_internal.h:719` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `is_inline_container_style` (function) `src/page_view_internal.h:721` `int is_inline_container_style(const css_style *cs);`
- `pv_generates_items` (function) `src/page_view_internal.h:722` `int pv_generates_items(const css_style *cs);`
- `parent_is_author_container` (function) `src/page_view_internal.h:723` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` -- lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el); int pv_table_spacing(const css_style *cs); const...
- `box_reg_id_ex` (function) `src/page_view_internal.h:725` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
- `subtree_is_oof` (function) `src/page_view_internal.h:729` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `apply_css_replaced_size` (function) `src/page_view_internal.h:731` `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
- `css_replaced_h_fixed` (function) `src/page_view_internal.h:733` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `nearest_ancestor_content_width` (function) `src/page_view_internal.h:735` `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
- `nearest_ancestor_definite_height` (function) `src/page_view_internal.h:740` `int nearest_ancestor_definite_height(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` -- double font_px, const css_sheet *sheet, pv_style_cache *cache); css_style cached_pseudo_style(lxb_dom_element_t *el...
- `parse_pct_attr` (function) `src/page_view_internal.h:743` `int parse_pct_attr(const lxb_char_t *s, size_t len);` -- int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache); void...
- `css_to_fx_justify` (function) `src/page_view_internal.h:744` `int css_to_fx_justify(css_justify j);`
- `mono_generic_size` (function) `src/page_view_internal.h:745` `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
- `flex_column_flows_as_block` (function) `src/page_view_internal.h:746` `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...`
- `col_free_share` (function) `src/page_view_internal.h:748` `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
- `is_layout_item` (function) `src/page_view_internal.h:750` `int is_layout_item(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `is_layout_container` (function) `src/page_view_internal.h:751` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
- `css_inline_boxdeco` (function) `src/page_view_internal.h:753` `int css_inline_boxdeco(const css_style *cs);`
- `li_is_list_item` (function) `src/page_view_internal.h:754` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_deep_text_oof_before` (function) `src/page_view_internal.h:756` `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_element_has_before` (function) `src/page_view_internal.h:758` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `cap` (function) `src/page_view_internal.h:761` `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...`
- `subtree_has_own_text` (function) `src/page_view_internal.h:764` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `media_has_source` (function) `src/page_view_internal.h:767` `int media_has_source(const lxb_dom_node_t *n);`
- `element_is_content_leaf` (function) `src/page_view_internal.h:768` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `resolve_context` (function) `src/page_view_internal.h:770` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
- `out` (function) `src/page_view_internal.h:783` `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
- `collapse_ws` (function) `src/page_view_internal.h:788` `char *collapse_ws(const char *s, size_t n);`
- `pv_frame_marked` (function) `src/page_view_internal.h:789` `int pv_frame_marked(const lxb_dom_node_t *n);`
- `parse_dim` (function) `src/page_view_internal.h:790` `int parse_dim(const lxb_char_t *s, size_t len);`
- `srcset_best_url` (function) `src/page_view_internal.h:791` `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
- `srcset_slot_width` (function) `src/page_view_internal.h:794` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
- `srcset_first_url` (function) `src/page_view_internal.h:796` `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
- `find_body` (function) `src/page_view_internal.h:798` `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
- `root_style_dup` (function) `src/page_view_internal.h:800` `char *root_style_dup(const pv_root_els *roots);`
- `root_els_match` (function) `src/page_view_internal.h:801` `int root_els_match(void *ctx, const css_sel *sel);`
- `collect_root_scope` (function) `src/page_view_internal.h:802` `char *collect_root_scope(lxb_dom_node_t *root);`
- `acquire_page_sheet` (function) `src/page_view_internal.h:803` `shc_sheet *acquire_page_sheet(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int...`
- `forms_free` (function) `src/page_view_internal.h:806` `void forms_free(form_table *ft);`
- `attr_dup` (function) `src/page_view_internal.h:807` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
- `forms_add` (function) `src/page_view_internal.h:808` `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
- `form_for` (function) `src/page_view_internal.h:809` `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `collect_text` (function) `src/page_view_internal.h:811` `char *collect_text(const lxb_dom_node_t *el);`
- `control_lock` (function) `src/page_view_internal.h:813` `int control_lock(lxb_dom_element_t *el);`
- `control_chars` (function) `src/page_view_internal.h:814` `int control_chars(lxb_dom_element_t *el, const char *name);`
- `describe_control` (function) `src/page_view_internal.h:815` `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
- `list_marker` (function) `src/page_view_internal.h:819` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
- `nearest_table` (function) `src/page_view_internal.h:822` `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `nearest_row` (function) `src/page_view_internal.h:824` `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `parent_is_table_internal` (function) `src/page_view_internal.h:826` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
- `cell_has_nested_table` (function) `src/page_view_internal.h:827` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
- `cell_span_attr` (function) `src/page_view_internal.h:828` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, int max);`
- `table_cell_slot` (function) `src/page_view_internal.h:830` `int table_cell_slot(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, pv_slot *out);` -- const lxb_dom_node_t *node, pv_input_type *out_type, char **out_label, char **out_name, char **out_value, int...
- `cell_content_align` (function) `src/page_view_internal.h:831` `int cell_content_align(const lxb_dom_node_t *cell, const css_sheet *sheet, pv_style_cache *cache);`
- `cell_is_walked` (function) `src/page_view_internal.h:832` `int cell_is_walked(const lxb_dom_node_t *cell, pv_flow_reg *fr);`
- `cell_is_grid_item` (function) `src/page_view_internal.h:833` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `in_collected_cell` (function) `src/page_view_internal.h:835` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `table_columns` (function) `src/page_view_internal.h:837` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
- `in_hidden_subtree` (function) `src/page_view_internal.h:838` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `in_boilerplate_subtree` (function) `src/page_view_internal.h:841` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `in_closed_details_subtree` (function) `src/page_view_internal.h:842` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `annotate_replaced_run` (function) `src/page_view_internal.h:843` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
- `pv_root_insets` (function) `src/page_view_internal.h:848` `void pv_root_insets(const css_style *body, int out[4]);`
- `pv_cached_vars` (function) `src/page_view_internal.h:850` `const cvr_chain *pv_cached_vars(const pv_style_cache *c, const lxb_dom_node_t *n);` -- pv_flow_reg *fr); int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr); int in_hidden_subtree(const...
- `pv_lift_style` (function) `src/page_view_internal.h:852` `char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen);` -- int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...
- `pv_keep_data` (function) `src/page_view_internal.h:854` `void pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d);` -- int js_enabled); int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base); int...
- `collect_page_css` (function) `src/page_view_internal.h:855` `char *collect_page_css(dr_table *refs, lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
- `pv_counters_pass` (function) `src/page_view_internal.h:857` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_cached_style` (function) `src/page_view_internal.h:863` `css_style *pv_cached_style(pv_style_cache *cache, const lxb_dom_node_t *node);` -- /* The custom properties in scope on a cached element. const cvr_chain *pv_cached_vars(const pv_style_cache *c...
- `pv_col_widths` (function) `src/page_view_internal.h:866` `void pv_col_widths(lxb_dom_element_t *table, const css_sheet *sheet, pv_style_cache *cache);` -- char *pv_lift_style(void *refs, const char *style, size_t len, size_t *outlen); /* The view takes from refs what the...
- `pv_collapse_pass` (function) `src/page_view_internal.h:868` `void pv_collapse_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` -- void  pv_keep_data(pv_view *v, const dr_table *refs, const pv_box_def *d); char *collect_page_css(dr_table *refs...
- `bg_from_inline` (function) `src/page_view_internal.h:869` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
- `append_hidden_controls` (function) `src/page_view_internal.h:871` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`

## src/pdf_export.c
Depends on: `include/pdf_export.h`
- `pe_safe_basename` (function) `src/pdf_export.c:25` `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)`
- `pe_build_path_ext` (function) `src/pdf_export.c:66` `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,
                ...`
- `pe_build_path` (function) `src/pdf_export.c:91` `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)`
- `pe_paginate` (function) `src/pdf_export.c:95` `size_t pe_paginate(const double *tops, const double *heights, size_t n,
                   double...`

## src/perf_trace.c
Depends on: `include/perf_trace.h`
- `pt_init` (function) `src/perf_trace.c:16` `void pt_init(pt_trace *t)`
- `pt_elapsed_us` (function) `src/perf_trace.c:21` `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)`
- `pt_record` (function) `src/perf_trace.c:26` `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)`
- `pt_count` (function) `src/perf_trace.c:35` `size_t pt_count(const pt_trace *t, pt_stage stage)`
- `pt_last_us` (function) `src/perf_trace.c:40` `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)`
- `pt_min_us` (function) `src/perf_trace.c:49` `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)`
- `pt_max_us` (function) `src/perf_trace.c:60` `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)`
- `cmp_u64` (function) `src/perf_trace.c:71` `static int cmp_u64(const void *a, const void *b)`
- `pt_median_us` (function) `src/perf_trace.c:79` `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)`
- `pt_stage_name` (function) `src/perf_trace.c:89` `const char *pt_stage_name(pt_stage stage)`
- `pt_format` (function) `src/perf_trace.c:109` `size_t pt_format(const pt_trace *t, char *buf, size_t cap)`

## src/popup_link.c
Depends on: `include/popup_link.h`
- `pl_init` (function) `src/popup_link.c:10` `void pl_init(pl_table *t)`
- `find_popup` (function) `src/popup_link.c:14` `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)`
- `find_token` (function) `src/popup_link.c:21` `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)`
- `pl_link` (function) `src/popup_link.c:28` `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)`
- `pl_opener_of` (function) `src/popup_link.c:42` `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)`
- `pl_popup_of` (function) `src/popup_link.c:50` `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)`
- `pl_route` (function) `src/popup_link.c:55` `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...`
- `pl_gone` (function) `src/popup_link.c:65` `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)`

## src/pq_seal.c
Depends on: `include/pq_seal.h`
- `pqs_buf_free` (function) `src/pq_seal.c:23` `void pqs_buf_free(uint8_t *buf, size_t len)`
- `pqs_free` (function) `src/pq_seal.c:29` `void pqs_free(pqs_keys *k)`
- `keys_wrap` (function) `src/pq_seal.c:35` `static pqs_keys *keys_wrap(EVP_PKEY *pkey)`
- `pqs_generate` (function) `src/pq_seal.c:42` `pqs_status pqs_generate(pqs_keys **out)`
- `pqs_export` (function) `src/pq_seal.c:55` `pqs_status pqs_export(const pqs_keys *k, uint8_t **der, size_t *len)`
- `pqs_import` (function) `src/pq_seal.c:68` `pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out)`
- `derive_key` (function) `src/pq_seal.c:81` `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],
             ...` -- pqs_status pqs_import(const uint8_t *der, size_t len, pqs_keys **out) { if (der == NULL || out == NULL) return...
- `pqs_seal` (function) `src/pq_seal.c:106` `pqs_status pqs_seal(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`
- `pqs_open` (function) `src/pq_seal.c:147` `pqs_status pqs_open(const pqs_keys *k, const uint8_t wrap[LS_KEY_LEN],
                    const ...`


Next: [API_p22.md](API_p22.md)
