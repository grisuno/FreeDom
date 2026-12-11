# API (page 14 of 17)
Previous: [API_p13.md](API_p13.md)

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
Depends on: `include/link_nav.h`, `include/page_load.h`, `include/prefetch.h`, `include/url.h`, `include/webfont_load.h`
- `dup_n` (function) `src/page_load.c:21` `static char *dup_n(const char *s, size_t n)`
- `pgl_css_free` (function) `src/page_load.c:30` `void pgl_css_free(pgl_css *c)`
- `css_sink` (function) `src/page_load.c:40` `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` -- c[n] = '\0'; return c; } void pgl_css_free(pgl_css *c) { if (c == NULL) return; for (size_t i = 0; i < c->n; ++i) {...
- `pgl_run` (function) `src/page_load.c:70` `void pgl_run(pgl_load *l)`
- `pgl_fonts_new` (function) `src/page_load.c:108` `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,
      ...`
- `fetch_keep` (function) `src/page_load.c:130` `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- if (css != NULL) { f->css = *css; memset(css, 0, sizeof *css); } f->fetch = fetch; f->fetch_ctx = fetch_ctx...
- `fetch_kept` (function) `src/page_load.c:144` `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` -- static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype) { pgl_fonts *f =...
- `pgl_fonts_run` (function) `src/page_load.c:157` `void pgl_fonts_run(pgl_fonts *f)`
- `pgl_fonts_apply` (function) `src/page_load.c:162` `int pgl_fonts_apply(pgl_fonts *f)`
- `pgl_fonts_url` (function) `src/page_load.c:167` `const char *pgl_fonts_url(const pgl_fonts *f)`
- `pgl_fonts_free` (function) `src/page_load.c:169` `void pgl_fonts_free(pgl_fonts *f)`

## src/page_view.c
Depends on: `include/style_set.h`, `src/page_view_internal.h`
- `round_pct` (function) `src/page_view.c:32` `int round_pct(double pct)` -- Rounds a font-size percent to int, clamped to the same window one declaration gets.
- `cp1252_to_ucs` (function) `src/page_view.c:51` `static unsigned int cp1252_to_ucs(unsigned char c)` -- Unicode scalar for a Windows-1252 byte (only meaningful for c >= 0x80).
- `utf8_encode` (function) `src/page_view.c:65` `static size_t utf8_encode(unsigned int cp, char *out)` -- Encodes a BMP scalar (<= 0xFFFF, which covers all Windows-1252 targets) as * UTF-8 into out (up to 3 bytes); returns...
- `utf8_sanitized_dup` (function) `src/page_view.c:78` `static char *utf8_sanitized_dup(const char *s)`
- `positions` (function) `src/page_view.c:101` `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);`
- `dup_n` (function) `src/page_view.c:112` `char *dup_n(const char *s, size_t n)`
- `run_init_common` (function) `src/page_view.c:126` `static void run_init_common(pv_run *r)` -- Common field initialization shared by all append helpers.
- `pv_ptrmap_slot` (function) `src/page_view.c:248` `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)`
- `pv_ptrmap_get` (function) `src/page_view.c:258` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)`
- `pv_ptrmap_put` (function) `src/page_view.c:266` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)`
- `pv_ptrmap_free` (function) `src/page_view.c:288` `void pv_ptrmap_free(pv_ptrmap *m)`
- `pv_node_map_init` (function) `src/page_view.c:294` `static int pv_node_map_init(pv_node_map *m)`
- `pv_node_map_free` (function) `src/page_view.c:304` `void pv_node_map_free(pv_node_map *m)`
- `pv_node_map_build` (function) `src/page_view.c:356` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,
                             co...` -- Builds a document-order map of all element nodes under root.
- `pv_new` (function) `src/page_view.c:367` `pv_view *pv_new(void)`
- `pv_append` (function) `src/page_view.c:371` `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,
                    c...`
- `pv_append_image` (function) `src/page_view.c:406` `pv_status pv_append_image(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_input` (function) `src/page_view.c:436` `pv_status pv_append_input(pv_view *v, int heading, int block_break,
                          pv_...`
- `pv_append_video` (function) `src/page_view.c:476` `pv_status pv_append_video(pv_view *v, int heading, int block_break,
                          con...`
- `pv_append_svg` (function) `src/page_view.c:512` `pv_status pv_append_svg(pv_view *v, int heading, int block_break,
                        const c...`
- `pv_set_emphasis` (function) `src/page_view.c:541` `void pv_set_emphasis(pv_view *v, int bold, int italic)`
- `pv_set_indent` (function) `src/page_view.c:548` `void pv_set_indent(pv_view *v, int indent)`
- `pv_set_color` (function) `src/page_view.c:553` `void pv_set_color(pv_view *v, int fg_rgb)`
- `pv_set_bgcolor` (function) `src/page_view.c:558` `void pv_set_bgcolor(pv_view *v, int bg_rgb)`
- `pv_set_text_style` (function) `src/page_view.c:563` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,
                ...`
- `pv_set_grad_text` (function) `src/page_view.c:574` `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)`
- `pv_set_text_ext` (function) `src/page_view.c:582` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)`
- `ignored` (function) `src/page_view.c:625` `* source is ignored (fail-visible: never invisible text from half a
     * pattern). A real text-...`
- `pv_set_container` (function) `src/page_view.c:640` `void pv_set_container(pv_view *v, int cont_id, int cont_display,
                      int cont_g...`
- `pv_set_row_span` (function) `src/page_view.c:655` `void pv_set_row_span(pv_view *v, int row_span)`
- `pv_set_grid_area` (function) `src/page_view.c:659` `void pv_set_grid_area(pv_view *v, int row_start, int col_start)`
- `pv_set_grid` (function) `src/page_view.c:666` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)`
- `pv_set_grid_rows` (function) `src/page_view.c:676` `void pv_set_grid_rows(pv_view *v, int grid_rows)`
- `pv_set_cont_box` (function) `src/page_view.c:680` `void pv_set_cont_box(pv_view *v, int cont_box_id)`
- `pv_set_flex` (function) `src/page_view.c:684` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,
                 int...`
- `pv_set_flex_mauto` (function) `src/page_view.c:696` `void pv_set_flex_mauto(pv_view *v, int mauto)`
- `pv_set_cont_item` (function) `src/page_view.c:702` `void pv_set_cont_item(pv_view *v, int cont_item)`
- `pv_set_float_w` (function) `src/page_view.c:707` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,
                    ...`
- `pv_set_float` (function) `src/page_view.c:718` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,
                int ...`
- `pv_set_box` (function) `src/page_view.c:740` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,
                int box_center, int ...`
- `pv_set_box_pct` (function) `src/page_view.c:752` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,
                    ...`
- `pv_set_box_maxw` (function) `src/page_view.c:763` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)`
- `pv_set_ua_tag` (function) `src/page_view.c:770` `void pv_set_ua_tag(pv_view *v, int ua_tag)`
- `pv_set_node_id` (function) `src/page_view.c:776` `void pv_set_node_id(pv_view *v, dom_node_id node_id)`
- `pv_set_block_id` (function) `src/page_view.c:781` `void pv_set_block_id(pv_view *v, int block_id)`
- `pv_set_own_box` (function) `src/page_view.c:786` `void pv_set_own_box(pv_view *v, int box_id)`
- `pv_set_oof` (function) `src/page_view.c:791` `void pv_set_oof(pv_view *v, int oof)`
- `pv_set_justify_self` (function) `src/page_view.c:796` `void pv_set_justify_self(pv_view *v, int justify_self)`
- `pv_set_block_node` (function) `src/page_view.c:801` `void pv_set_block_node(pv_view *v, dom_node_id id)`
- `pv_set_br_line` (function) `src/page_view.c:806` `void pv_set_br_line(pv_view *v, int br_line)`
- `pv_set_input_checked` (function) `src/page_view.c:811` `void pv_set_input_checked(pv_view *v, int checked)`
- `pv_set_input_placeholder` (function) `src/page_view.c:816` `void pv_set_input_placeholder(pv_view *v, int ph_color)`
- `pv_svg_append_root_attrs` (function) `src/page_view.c:821` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,
               ...`
- `pv_placeholder_color` (function) `src/page_view.c:850` `int pv_placeholder_color(const css_style *ph)`
- `pv_set_input_select_opts` (function) `src/page_view.c:858` `void pv_set_input_select_opts(pv_view *v, const char *select_opts)`
- `pv_add_cont_def` (function) `src/page_view.c:866` `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)`
- `pv_cont_count` (function) `src/page_view.c:879` `size_t pv_cont_count(const pv_view *v)`
- `pv_cont_at` (function) `src/page_view.c:883` `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)`
- `pv_add_box_def` (function) `src/page_view.c:888` `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)`
- `pv_free` (function) `src/page_view.c:901` `void pv_free(pv_view *v)`
- `pv_count` (function) `src/page_view.c:920` `size_t pv_count(const pv_view *v)`
- `pv_at` (function) `src/page_view.c:924` `const pv_run *pv_at(const pv_view *v, size_t i)`
- `pv_box_count` (function) `src/page_view.c:929` `size_t pv_box_count(const pv_view *v)`
- `pv_box_at` (function) `src/page_view.c:933` `const pv_box_def *pv_box_at(const pv_view *v, size_t i)`
- `li_ordinal` (function) `src/page_view.c:943` `static int li_ordinal(const lxb_dom_node_t *li)` -- 1-based position of an <li> among its <li> siblings (an <ol> counter, basic: the `start`/`value` attributes are out...
- `roman_marker` (function) `src/page_view.c:969` `static void roman_marker(int n, int upper, char *out, size_t cap)` -- int k = 0; if (n < 1) n = 1; while (n > 0 && k < (int)sizeof buf) { int r = (n - 1) % 26; buf[k++] = (char)((upper ?...
- `list_marker` (function) `src/page_view.c:994` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,
                        c...` -- Builds the list marker for the first run of an <li>.
- `node_table_role` (function) `src/page_view.c:1019` `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- The table role of an element: its computed `display` when that names one, else the role the HTML user-agent sheet...
- `nearest_table` (function) `src/page_view.c:1037` `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
        ...` -- const lxb_char_t *nm = lxb_dom_element_local_name(el, &nl); char tag[BX_TAG_NAME_MAX]; const char *tagp = NULL; if...
- `parent_is_table_internal` (function) `src/page_view.c:1076` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` -- Nonzero when n's DIRECT parent is table structure that is not a cell -- a table, a row group, a row or a column group.
- `cell_has_nested_table` (function) `src/page_view.c:1108` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` -- Nonzero if cell has a descendant table box: it is then a structural CONTAINER, not a leaf cell.
- `next_skip` (function) `src/page_view.c:1122` `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `cell_span_attr` (function) `src/page_view.c:1132` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,
               ...` -- Pre-order successor that does NOT descend into n's children (used to skip an * already-decided subtree during the...
- `table_next_row` (function) `src/page_view.c:1145` `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,
                        ...` -- The row after `from` among the rows of `table` in document order (from == NULL: the * first), skipping nested...
- `cell_is_rich` (function) `src/page_view.c:1206` `static int cell_is_rich(const lxb_dom_node_t *cell)` -- Nonzero when flattening the cell to one text run would lose structure: it holds a line break, a replaced element or...
- `cell_kind` (function) `src/page_view.c:1230` `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` -- break; } if (is_block_tag(t)) return 1; if (t == LXB_TAG_A) { size_t hl = 0; const lxb_char_t *h =...
- `cell_is_grid_item` (function) `src/page_view.c:1239` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,
                   ...`
- `in_collected_cell` (function) `src/page_view.c:1249` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- Nonzero if n's NEAREST <td>/<th> ancestor (up to base) is a COLLECTED leaf cell: its text was already emitted as one...
- `table_columns` (function) `src/page_view.c:1265` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` -- Memoised per table: every run of every rich cell asks, and the scan is the whole table.
- `table_columns_scan` (function) `src/page_view.c:1274` `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)`
- `style_single_text` (function) `src/page_view.c:1300` `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` -- The single text child of <style> n (its whole sheet), or NULL when it has none or several: * only a one-piece sheet...
- `append_style_text` (function) `src/page_view.c:1314` `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` -- static const char *style_single_text(const lxb_dom_node_t *n, size_t *len) { const char *one = NULL; len = 0; for...
- `collect_style_text` (function) `src/page_view.c:1342` `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` -- Concatenates the text of every <style> element in the document (head included) into one owned, NUL-terminated...
- `in_hidden_subtree` (function) `src/page_view.c:1392` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,
                      ...` -- Nonzero if n or any ancestor up to base has display:none (from the <style> sheet or its inline style=). display:none...
- `in_boilerplate_subtree` (function) `src/page_view.c:1423` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is page boilerplate (<nav>/<header>/ <footer>/<aside>).
- `in_closed_details_subtree` (function) `src/page_view.c:1438` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` -- Nonzero if n or any ancestor up to base is inside a <details> without an `open` attribute and n is NOT inside its...
- `pv_build` (function) `src/page_view.c:1458` `pv_status pv_build(const hp_document *doc, pv_view **out)`
- `pv_build_ex` (function) `src/page_view.c:1462` `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)`
- `pv_build_full` (function) `src/page_view.c:1466` `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,
                     ...`
- `annotate_replaced_run` (function) `src/page_view.c:1488` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,
                                  p...` -- Attaches the layout membership a replaced run needs to take part in its surroundings: flex/grid container identity...
- `pv_root_insets` (function) `src/page_view.c:1563` `void pv_root_insets(const css_style *body, int out[4])`
- `collect_page_css` (function) `src/page_view.c:1573` `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,
                            ...`
- `pv_cnt_attr` (function) `src/page_view.c:1602` `static const char *pv_cnt_attr(void *ctx, const char *name)`
- `pv_cnt_resolve_field` (function) `src/page_view.c:1615` `static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field)` -- static const char *pv_cnt_attr(void *ctx, const char *name) { pv_cnt_attr_ctx *c = (pv_cnt_attr_ctx *)ctx; size_t vl...
- `pv_cnt_enter` (function) `src/page_view.c:1626` `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- Element entry: its own counter operations, then its ::before's, then the resolution of the generated text.
- `pv_cnt_exit` (function) `src/page_view.c:1652` `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,
    ...` -- Re-read the entry: asking for the pseudo style may have grown (and retired) * the block the first pointer pointed...
- `pv_counters_pass` (function) `src/page_view.c:1665` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)`
- `pv_build_styled` (function) `src/page_view.c:1689` `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `bg_from_inline` (function) `src/page_view.c:1699` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,
                        ...` -- True when the background a text run takes (resolve_context: the nearest ancestor's) is an INLINE element's: some...
- `pv_build_cached` (function) `src/page_view.c:1710` `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,
                   ...`
- `pv_build_cq` (function) `src/page_view.c:1717` `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,
                      i...`
- `append_hidden_controls` (function) `src/page_view.c:1727` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,
      ...` -- display:none keeps a control out of the page, not out of its form (HTML 4.10.21.4): a CSRF token in a hidden <div>...
- `pv_css_drops` (function) `src/page_view.c:1757` `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,
                       const cha...` -- Diagnostic counterpart to pv_build_styled: same document, same collected CSS text, same @media/root-scope context...
- `pv_computed_new` (function) `src/page_view.c:1784` `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,
  ...`
- `pv_computed_new_cached` (function) `src/page_view.c:1789` `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,
                   ...`
- `pv_computed_get` (function) `src/page_view.c:1803` `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,
                    do...`
- `pv_computed_free` (function) `src/page_view.c:1825` `void pv_computed_free(pv_computed *pc)`

## src/page_view_internal.h
Depends on: `include/box_style.h`, `include/box_tree.h`, `include/css.h`, `include/css_chain.h`, `include/css_color.h`, `include/css_decl.h`, `include/css_length.h`, `include/css_vars.h`, `include/dom.h`, `include/flex_layout.h`, `include/freedom_config.h`, `include/html_parse.h`, `include/page_view.h`, `include/pres_hints.h`, `include/sheet_cache.h`, `include/svg_render.h`, `include/util.h`
Imported by: `src/page_view.c`, `src/pv_container.c`, `src/pv_inline.c`, `src/pv_live.c`, `src/pv_media.c`, `src/pv_style.c`, `src/pv_svg_markup.c`, `tests/test_page_view.c`
- `ignored` (function) `src/page_view_internal.h:96` `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...`
- `address` (function) `src/page_view_internal.h:116` `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...`
- `child` (function) `src/page_view_internal.h:124` `* child (NULL = anonymous item: text directly inside the container);`
- `id` (function) `src/page_view_internal.h:148` `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);`
- `them` (function) `src/page_view_internal.h:213` `* them (PV_BR_ATOM_SPACE);`
- `round_pct` (function) `src/page_view_internal.h:488` `int round_pct(double pct);`
- `dup_n` (function) `src/page_view_internal.h:489` `char *dup_n(const char *s, size_t n);`
- `pv_ptrmap_get` (function) `src/page_view_internal.h:490` `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);`
- `pv_ptrmap_put` (function) `src/page_view_internal.h:491` `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);`
- `pv_ptrmap_free` (function) `src/page_view_internal.h:492` `void pv_ptrmap_free(pv_ptrmap *m);`
- `pv_node_map_free` (function) `src/page_view_internal.h:493` `void pv_node_map_free(pv_node_map *m);`
- `pv_node_map_build` (function) `src/page_view_internal.h:495` `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);`
- `pv_new` (function) `src/page_view_internal.h:497` `pv_view *pv_new(void);`
- `pv_set_emphasis` (function) `src/page_view_internal.h:511` `void pv_set_emphasis(pv_view *v, int bold, int italic);`
- `pv_set_indent` (function) `src/page_view_internal.h:512` `void pv_set_indent(pv_view *v, int indent);`
- `pv_set_color` (function) `src/page_view_internal.h:513` `void pv_set_color(pv_view *v, int fg_rgb);`
- `pv_set_bgcolor` (function) `src/page_view_internal.h:514` `void pv_set_bgcolor(pv_view *v, int bg_rgb);`
- `pv_set_text_style` (function) `src/page_view_internal.h:515` `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);`
- `pv_set_text_ext` (function) `src/page_view_internal.h:517` `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);`
- `pv_set_container` (function) `src/page_view_internal.h:518` `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...`
- `pv_set_row_span` (function) `src/page_view_internal.h:521` `void pv_set_row_span(pv_view *v, int row_span);`
- `pv_set_grid_area` (function) `src/page_view_internal.h:522` `void pv_set_grid_area(pv_view *v, int row_start, int col_start);`
- `pv_set_grid` (function) `src/page_view_internal.h:523` `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);`
- `pv_set_grid_rows` (function) `src/page_view_internal.h:524` `void pv_set_grid_rows(pv_view *v, int grid_rows);`
- `pv_set_cont_box` (function) `src/page_view_internal.h:525` `void pv_set_cont_box(pv_view *v, int cont_box_id);`
- `pv_set_flex` (function) `src/page_view_internal.h:526` `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...`
- `pv_set_flex_mauto` (function) `src/page_view_internal.h:528` `void pv_set_flex_mauto(pv_view *v, int mauto);`
- `pv_set_cont_item` (function) `src/page_view_internal.h:529` `void pv_set_cont_item(pv_view *v, int cont_item);`
- `pv_set_float_w` (function) `src/page_view_internal.h:530` `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...`
- `pv_set_float` (function) `src/page_view_internal.h:532` `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...`
- `pv_set_box` (function) `src/page_view_internal.h:537` `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);`
- `pv_set_box_pct` (function) `src/page_view_internal.h:539` `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);`
- `pv_set_box_maxw` (function) `src/page_view_internal.h:541` `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);`
- `pv_set_ua_tag` (function) `src/page_view_internal.h:542` `void pv_set_ua_tag(pv_view *v, int ua_tag);`
- `pv_set_node_id` (function) `src/page_view_internal.h:543` `void pv_set_node_id(pv_view *v, dom_node_id node_id);`
- `pv_set_block_id` (function) `src/page_view_internal.h:544` `void pv_set_block_id(pv_view *v, int block_id);`
- `pv_set_own_box` (function) `src/page_view_internal.h:545` `void pv_set_own_box(pv_view *v, int box_id);`
- `pv_set_oof` (function) `src/page_view_internal.h:546` `void pv_set_oof(pv_view *v, int oof);`
- `pv_set_justify_self` (function) `src/page_view_internal.h:547` `void pv_set_justify_self(pv_view *v, int justify_self);`
- `pv_set_block_node` (function) `src/page_view_internal.h:548` `void pv_set_block_node(pv_view *v, dom_node_id id);`
- `pv_set_br_line` (function) `src/page_view_internal.h:549` `void pv_set_br_line(pv_view *v, int br_line);`
- `pv_set_input_checked` (function) `src/page_view_internal.h:550` `void pv_set_input_checked(pv_view *v, int checked);`
- `pv_set_input_placeholder` (function) `src/page_view_internal.h:551` `void pv_set_input_placeholder(pv_view *v, int ph_color);`
- `pv_svg_append_root_attrs` (function) `src/page_view_internal.h:552` `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);`
- `pv_placeholder_color` (function) `src/page_view_internal.h:554` `int pv_placeholder_color(const css_style *ph);`
- `pv_set_input_select_opts` (function) `src/page_view_internal.h:555` `void pv_set_input_select_opts(pv_view *v, const char *select_opts);`
- `pv_free` (function) `src/page_view_internal.h:558` `void pv_free(pv_view *v);`
- `node_next` (function) `src/page_view_internal.h:559` `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);`
- `is_block_tag` (function) `src/page_view_internal.h:560` `int is_block_tag(lxb_tag_id_t t);`
- `is_block_like` (function) `src/page_view_internal.h:561` `int is_block_like(lxb_tag_id_t t, css_display display);`
- `is_out_of_flow` (function) `src/page_view_internal.h:562` `int is_out_of_flow(const css_style *cs);`
- `is_block_like_style` (function) `src/page_view_internal.h:563` `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);`
- `generates_box_style` (function) `src/page_view_internal.h:564` `int generates_box_style(lxb_tag_id_t t, const css_style *cs);`
- `causes_block_break` (function) `src/page_view_internal.h:565` `int causes_block_break(lxb_tag_id_t t, css_display display);`
- `pre_ancestor` (function) `src/page_view_internal.h:566` `int pre_ancestor(const lxb_dom_node_t *n);`
- `text_node_is_blank` (function) `src/page_view_internal.h:567` `int text_node_is_blank(const lxb_dom_node_t *c);`
- `heading_level` (function) `src/page_view_internal.h:569` `int heading_level(lxb_tag_id_t t);`
- `node_tag` (function) `src/page_view_internal.h:570` `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);`
- `in_skipped_subtree` (function) `src/page_view_internal.h:571` `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);`
- `font_color_attr` (function) `src/page_view_internal.h:573` `int font_color_attr(lxb_dom_element_t *el);`
- `item_ordinal` (function) `src/page_view_internal.h:574` `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);`
- `pv_text_ext_reset` (function) `src/page_view_internal.h:575` `void pv_text_ext_reset(pv_text_ext *e);`
- `pv_text_ext_merge` (function) `src/page_view_internal.h:576` `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);`
- `css_has_hbox` (function) `src/page_view_internal.h:577` `int css_has_hbox(const css_style *cs);`
- `pv_mauto_of` (function) `src/page_view_internal.h:578` `int pv_mauto_of(const css_style *cs);`
- `css_hbox_resolve` (function) `src/page_view_internal.h:579` `void css_hbox_resolve(const css_style *cs, pv_box_info *out);`
- `pv_control_frame_cleared` (function) `src/page_view_internal.h:580` `int pv_control_frame_cleared(const css_style *cs);`
- `ua_field_background` (function) `src/page_view_internal.h:581` `void ua_field_background(pv_box_def *d, int frame_cleared);`
- `css_has_boxdeco` (function) `src/page_view_internal.h:582` `int css_has_boxdeco(const css_style *cs);`
- `cont_reg_init` (function) `src/page_view_internal.h:583` `int cont_reg_init(pv_container_reg *reg, size_t cap);`
- `cont_reg_free` (function) `src/page_view_internal.h:584` `void cont_reg_free(pv_container_reg *reg);`
- `container_id` (function) `src/page_view_internal.h:585` `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);`
- `link_cont_chain` (function) `src/page_view_internal.h:586` `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);`
- `link_table_cont` (function) `src/page_view_internal.h:588` `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);`
- `annotate_flow_run` (function) `src/page_view_internal.h:590` `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...`
- `box_reg_free` (function) `src/page_view_internal.h:595` `void box_reg_free(pv_box_reg *r);`
- `box_reg_id` (function) `src/page_view_internal.h:596` `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);`
- `pseudo_box_reg` (function) `src/page_view_internal.h:598` `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);`
- `pseudo_generates_box` (function) `src/page_view_internal.h:600` `int pseudo_generates_box(const css_style *ps);`
- `pseudo_is_oof` (function) `src/page_view_internal.h:601` `int pseudo_is_oof(const css_style *ps);`
- `pseudo_inline_box` (function) `src/page_view_internal.h:602` `int pseudo_inline_box(const css_style *ps);`
- `pseudo_text_style` (function) `src/page_view_internal.h:603` `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...`
- `pseudo_is_block` (function) `src/page_view_internal.h:605` `int pseudo_is_block(const css_style *ps);`
- `pseudo_key` (function) `src/page_view_internal.h:606` `const void *pseudo_key(const lxb_dom_node_t *el, int which);`
- `pv_style_cache_init` (function) `src/page_view_internal.h:607` `int pv_style_cache_init(pv_style_cache *c);`
- `pv_style_cache_free` (function) `src/page_view_internal.h:608` `void pv_style_cache_free(pv_style_cache *c);`
- `pv_style_cache_reserve` (function) `src/page_view_internal.h:609` `void pv_style_cache_reserve(pv_style_cache *c, size_t n);`
- `pv_cached_font_px` (function) `src/page_view_internal.h:610` `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);`
- `pv_parent_element` (function) `src/page_view_internal.h:611` `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);`
- `pv_table_spacing` (function) `src/page_view_internal.h:612` `int pv_table_spacing(const css_style *cs);`
- `cached_element_style_ref` (function) `src/page_view_internal.h:613` `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_inherited_color` (function) `src/page_view_internal.h:615` `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `svg_css_paint_attrs` (function) `src/page_view_internal.h:619` `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);`
- `inherited_text_color` (function) `src/page_view_internal.h:621` `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `is_inline_container_style` (function) `src/page_view_internal.h:623` `int is_inline_container_style(const css_style *cs);`
- `parent_is_author_container` (function) `src/page_view_internal.h:624` `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);`
- `box_reg_id_ex` (function) `src/page_view_internal.h:626` `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...`
- `subtree_is_oof` (function) `src/page_view_internal.h:630` `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `apply_css_replaced_size` (function) `src/page_view_internal.h:632` `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);`
- `css_replaced_h_fixed` (function) `src/page_view_internal.h:634` `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);`
- `nearest_ancestor_content_width` (function) `src/page_view_internal.h:636` `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...`
- `css_to_fx_justify` (function) `src/page_view_internal.h:640` `int css_to_fx_justify(css_justify j);`
- `mono_generic_size` (function) `src/page_view_internal.h:641` `void mono_generic_size(const pv_text_ext *ext, int *font_scale);`
- `col_free_share` (function) `src/page_view_internal.h:642` `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...`
- `is_layout_container` (function) `src/page_view_internal.h:644` `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);`
- `css_inline_boxdeco` (function) `src/page_view_internal.h:646` `int css_inline_boxdeco(const css_style *cs);`
- `li_is_list_item` (function) `src/page_view_internal.h:647` `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_deep_text_oof_before` (function) `src/page_view_internal.h:649` `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `pv_element_has_before` (function) `src/page_view_internal.h:651` `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `subtree_has_own_text` (function) `src/page_view_internal.h:653` `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `media_has_source` (function) `src/page_view_internal.h:656` `int media_has_source(const lxb_dom_node_t *n);`
- `element_is_content_leaf` (function) `src/page_view_internal.h:657` `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);`
- `resolve_context` (function) `src/page_view_internal.h:659` `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...`
- `out` (function) `src/page_view_internal.h:672` `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...`
- `collapse_ws` (function) `src/page_view_internal.h:677` `char *collapse_ws(const char *s, size_t n);`
- `pv_frame_marked` (function) `src/page_view_internal.h:678` `int pv_frame_marked(const lxb_dom_node_t *n);`
- `parse_dim` (function) `src/page_view_internal.h:679` `int parse_dim(const lxb_char_t *s, size_t len);`
- `srcset_best_url` (function) `src/page_view_internal.h:680` `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);`
- `srcset_slot_width` (function) `src/page_view_internal.h:683` `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);`
- `srcset_first_url` (function) `src/page_view_internal.h:685` `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);`
- `find_body` (function) `src/page_view_internal.h:687` `lxb_dom_node_t *find_body(lxb_dom_node_t *root);`
- `root_els_match` (function) `src/page_view_internal.h:689` `int root_els_match(void *ctx, const css_sel *sel);`
- `collect_root_scope` (function) `src/page_view_internal.h:690` `char *collect_root_scope(lxb_dom_node_t *root);`
- `acquire_page_sheet` (function) `src/page_view_internal.h:691` `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int...`
- `forms_free` (function) `src/page_view_internal.h:694` `void forms_free(form_table *ft);`
- `attr_dup` (function) `src/page_view_internal.h:695` `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);`
- `forms_add` (function) `src/page_view_internal.h:696` `int forms_add(form_table *ft, const lxb_dom_node_t *node);`
- `form_for` (function) `src/page_view_internal.h:697` `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `collect_text` (function) `src/page_view_internal.h:699` `char *collect_text(const lxb_dom_node_t *el);`
- `describe_control` (function) `src/page_view_internal.h:701` `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...`
- `list_marker` (function) `src/page_view_internal.h:705` `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);`
- `nearest_table` (function) `src/page_view_internal.h:708` `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `nearest_row` (function) `src/page_view_internal.h:710` `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);`
- `parent_is_table_internal` (function) `src/page_view_internal.h:712` `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);`
- `cell_has_nested_table` (function) `src/page_view_internal.h:713` `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);`
- `cell_span_attr` (function) `src/page_view_internal.h:714` `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);`
- `table_cell_pos` (function) `src/page_view_internal.h:716` `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);`
- `cell_is_grid_item` (function) `src/page_view_internal.h:718` `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `in_collected_cell` (function) `src/page_view_internal.h:720` `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);`
- `table_columns` (function) `src/page_view_internal.h:722` `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);`
- `in_hidden_subtree` (function) `src/page_view_internal.h:723` `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...`
- `in_boilerplate_subtree` (function) `src/page_view_internal.h:726` `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `in_closed_details_subtree` (function) `src/page_view_internal.h:727` `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);`
- `annotate_replaced_run` (function) `src/page_view_internal.h:728` `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...`
- `pv_root_insets` (function) `src/page_view_internal.h:733` `void pv_root_insets(const css_style *body, int out[4]);`
- `collect_page_css` (function) `src/page_view_internal.h:734` `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);`
- `pv_counters_pass` (function) `src/page_view_internal.h:736` `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);`
- `bg_from_inline` (function) `src/page_view_internal.h:737` `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);`
- `append_hidden_controls` (function) `src/page_view_internal.h:739` `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...`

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

## src/prefetch.c
Depends on: `include/import_map.h`, `include/prefetch.h`, `include/url.h`
- `is_ws` (function) `src/prefetch.c:26` `static int is_ws(char c)`
- `is_name_char` (function) `src/prefetch.c:30` `static int is_name_char(char c)`
- `lower` (function) `src/prefetch.c:35` `static int lower(int c)`
- `ci_starts` (function) `src/prefetch.c:40` `static int ci_starts(const char *p, const char *end, const char *kw)` -- static int is_ws(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f'; } static int...
- `ci_find` (function) `src/prefetch.c:49` `static const char *ci_find(const char *p, const char *end, const char *kw)` -- static int lower(int c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; } /* Case-insensitive: [p,end) starts...
- `ci_eq_span` (function) `src/prefetch.c:58` `static int ci_eq_span(const char *s, size_t n, const char *kw)`
- `emit` (function) `src/prefetch.c:120` `static void emit(pf_list *out, pf_kind kind, const char *val, size_t vlen)`
- `pf_scan` (function) `src/prefetch.c:133` `int pf_scan(const char *html, size_t len, pf_list *out)`
- `pf_list_free` (function) `src/prefetch.c:202` `void pf_list_free(pf_list *l)`
- `js_ident_ch` (function) `src/prefetch.c:213` `static int js_ident_ch(char c)`
- `js_skip_ws` (function) `src/prefetch.c:218` `static size_t js_skip_ws(const char *s, size_t i, size_t n)`
- `js_skip_string` (function) `src/prefetch.c:225` `static size_t js_skip_string(const char *s, size_t i, size_t n)` -- /* --- ES module graph (spec/prefetch.md section 8) --- static int js_ident_ch(char c) { return (c >= 'a' && c <=...
- `js_take_spec` (function) `src/prefetch.c:232` `static void js_take_spec(const char *s, size_t i, size_t n,
                         char (*out)[...` -- static size_t js_skip_ws(const char *s, size_t i, size_t n) { while (i < n && (s[i] == ' ' || s[i] == '\t' || s[i]...
- `pf_scan_imports` (function) `src/prefetch.c:247` `size_t pf_scan_imports(const char *js, size_t len, char (*out)[PF_SPEC_MAX], size_t cap)`
- `pf_pool_add` (function) `src/prefetch.c:294` `int pf_pool_add(pf_pool *p, const char *url)`
- `pf_is_js` (function) `src/prefetch.c:317` `static int pf_is_js(const char *url, const char *ctype)`
- `pf_url_cb` (function) `src/prefetch.c:325` `static int pf_url_cb(void *ctx, const char *base, const char *ref, char *out, size_t outsz)`
- `pf_url_shaped` (function) `src/prefetch.c:330` `static int pf_url_shaped(const char *sp)`
- `pf_follow_imports` (function) `src/prefetch.c:339` `static void pf_follow_imports(pf_pool *p, const char *base, const char *body, size_t len)` -- Queues the static imports of a fetched module body, resolved the way the module loader resolves them: through the...
- `pf_worker` (function) `src/prefetch.c:355` `static void *pf_worker(void *arg)`
- `pf_pool_start` (function) `src/prefetch.c:393` `int pf_pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                  pf_fetch_f...`
- `pool_start` (function) `src/prefetch.c:400` `static int pool_start(pf_pool *p, const char *const *urls, size_t nurls,
                      pf...` -- map (owned on success) is set BEFORE the threads start: they read it after a * fetch, unlocked, and it never changes...
- `pf_pool_take` (function) `src/prefetch.c:450` `int pf_pool_take(pf_pool *p, const char *url, int *rc, int *status,
                 char **body,...`
- `pf_find_importmap` (function) `src/prefetch.c:489` `int pf_find_importmap(const char *html, size_t len, size_t *start, size_t *n)`
- `pf_pool_start_page` (function) `src/prefetch.c:510` `int pf_pool_start_page(pf_pool *p, const char *html, size_t len, const char *page_url,
          ...`
- `pf_pool_finish` (function) `src/prefetch.c:546` `void pf_pool_finish(pf_pool *p)`
- `pf_pooled_fetch` (function) `src/prefetch.c:567` `int pf_pooled_fetch(void *vctx, const char *method, const char *url,
                    const ch...`

## src/prefs.c
Depends on: `include/prefs.h`, `include/zoom.h`
- `url_valid` (function) `src/prefs.c:26` `static int url_valid(const char *url)` -- A representable URL: 1..PREFS_MAX_URL-1 bytes, no control bytes, no DEL. * Space is allowed (local paths may carry...
- `title_clean` (function) `src/prefs.c:39` `static char *title_clean(const char *src)` -- Copies src into a fresh buffer, mapping control bytes/DEL to ' ' and truncating to PREFS_MAX_TITLE bytes on a UTF-8...
- `prefs_init` (function) `src/prefs.c:66` `void prefs_init(prefs_state *p)`
- `prefs_free` (function) `src/prefs.c:74` `void prefs_free(prefs_state *p)`
- `bookmark_push` (function) `src/prefs.c:91` `static prefs_status bookmark_push(prefs_state *p, const char *url, const char *title)` -- Appends a cleaned bookmark.
- `history_push_back` (function) `src/prefs.c:109` `static prefs_status history_push_back(prefs_state *p, const char *url)` -- Appends a history entry at the BACK preserving document order (parser path; * the API path inserts at the front).
- `prefs_bookmark_index` (function) `src/prefs.c:125` `int prefs_bookmark_index(const prefs_state *p, const char *url)`
- `prefs_bookmark_toggle` (function) `src/prefs.c:132` `prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                             ...`
- `prefs_history_add` (function) `src/prefs.c:152` `prefs_status prefs_history_add(prefs_state *p, const char *url)`
- `prefs_format` (function) `src/prefs.c:183` `prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len)`
- `apply_kv` (function) `src/prefs.c:231` `static void apply_kv(prefs_state *out, const char *key, long val)` -- } for (size_t i = 0; i < p->history_len; ++i) { size_t space = cap - n; if (space == 0) break; int r = snprintf(buf...
- `prefs_parse` (function) `src/prefs.c:247` `prefs_status prefs_parse(const char *text, size_t len, prefs_state *out)`
- `ci_eq` (function) `src/prefs.c:313` `static int ci_eq(char a, char b)`
- `ci_starts` (function) `src/prefs.c:319` `static int ci_starts(const char *s, const char *q)`
- `ci_contains` (function) `src/prefs.c:327` `static int ci_contains(const char *s, const char *q)`
- `url_prefix_match` (function) `src/prefs.c:336` `static int url_prefix_match(const char *url, const char *q)` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `sugg_push` (function) `src/prefs.c:348` `static void sugg_push(char *out, size_t row_len, int max_rows, int *n,
                      cons...` -- Prefix match as the user types it: the raw URL, past the scheme, and past a * leading "www." ("wiki" hits...
- `prefs_suggest` (function) `src/prefs.c:357` `int prefs_suggest(const prefs_state *p, const char *query,
                  char *out, size_t ro...`
- `sb_put` (function) `src/prefs.c:382` `static void sb_put(sbuf *b, const char *s, size_t n)`
- `sb_str` (function) `src/prefs.c:397` `static void sb_str(sbuf *b, const char *s)`
- `sb_esc` (function) `src/prefs.c:400` `static void sb_esc(sbuf *b, const char *s)` -- while (nc < b->len + n + 1) nc *= 2; char *nd = (char *)realloc(b->data, nc); if (nd == NULL) { b->oom = 1; return...
- `sb_link_item` (function) `src/prefs.c:413` `static void sb_link_item(sbuf *b, const char *url, const char *label)`
- `prefs_bookmarks_page` (function) `src/prefs.c:421` `prefs_status prefs_bookmarks_page(const prefs_state *p, char **out, size_t *out_len)`

## src/pres_hints.c
Depends on: `include/css_color.h`, `include/pres_hints.h`
- `ph_is_space` (function) `src/pres_hints.c:10` `static int ph_is_space(char c)`
- `ph_parse_dimension` (function) `src/pres_hints.c:14` `int ph_parse_dimension(const char *s, size_t len, int *px, int *per_mille)`
- `ph_ci_eq` (function) `src/pres_hints.c:42` `static int ph_ci_eq(const char *s, size_t len, const char *word)`
- `ph_align` (function) `src/pres_hints.c:53` `static css_align ph_align(ph_attr_fn get, void *ctx)`
- `ph_width` (function) `src/pres_hints.c:64` `static void ph_width(ph_attr_fn get, void *ctx, css_style *cs)`
- `ph_is_heading` (function) `src/pres_hints.c:76` `static int ph_is_heading(const char *tag)`
- `ph_bgcolor` (function) `src/pres_hints.c:81` `static void ph_bgcolor(ph_attr_fn get, void *ctx, css_style *cs)` -- const char *v = get(ctx, "width", &len); int px = 0, pm = 0; switch (ph_parse_dimension(v, len, &px, &pm)) { case 1...
- `ph_apply` (function) `src/pres_hints.c:93` `void ph_apply(const char *tag, ph_attr_fn get, void *ctx, unsigned flags, css_style *cs)`
- `ph_parse_nonneg` (function) `src/pres_hints.c:140` `int ph_parse_nonneg(const char *s, size_t len, int *out)`
- `ph_table_cellpadding` (function) `src/pres_hints.c:156` `int ph_table_cellpadding(ph_attr_fn get, void *ctx)`
- `ph_cell_padding` (function) `src/pres_hints.c:164` `void ph_cell_padding(int cellpad, css_style *cs)`


Next: [API_p15.md](API_p15.md)
