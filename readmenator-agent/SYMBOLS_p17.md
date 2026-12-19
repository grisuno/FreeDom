# Symbols (page 17 of 28)
Previous: [SYMBOLS_p16.md](SYMBOLS_p16.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `queue_pic` | function | `src/mse_player.c:280` | `static void queue_pic(track *k, pic c)` |
| `queue_pic` | function | `src/mse_player.c:312` | `queue_pic(k, (pic)` |
| `raw_pos` | function | `src/mse_player.c:83` | `static int64_t raw_pos(const player *p, uint64_t t)` |
| `read_msg` | function | `src/mse_player.c:299` | `static int read_msg(track *k)` |
| `reader_main` | function | `src/mse_player.c:338` | `static void *reader_main(void *arg)` |
| `run` | function | `src/mse_player.c:92` | `static void run(player *p, int on, uint64_t t)` |
| `scale_pcm` | function | `src/mse_player.c:237` | `static void scale_pcm(uint8_t *b, size_t len, int volume)` |
| `seek` | function | `src/mse_player.c:396` | `static void seek(player *p, int64_t us)` |
| `serve` | function | `src/mse_player.c:436` | `static void serve(msp_hub *h, const mw_req *q, mw_rep *rep)` |
| `set_pos` | function | `src/mse_player.c:90` | `static void set_pos(player *p, int64_t us, uint64_t t)` |
| `show` | function | `src/mse_player.c:130` | `static void show(player *p, track *k)` |
| `step` | function | `src/mse_player.c:140` | `static void step(player *p, uint64_t t)` |
| `stop_locked` | function | `src/mse_player.c:593` | `static void stop_locked(msp_hub *h)` |
| `store` | function | `src/mse_player.c:428` | `static int store(player *p, track *k, const mw_req *q)` |
| `track` | struct | `src/mse_player.c:34` | `` |
| `track_down` | function | `src/mse_player.c:350` | `static void track_down(track *k)` |
| `track_up` | function | `src/mse_player.c:372` | `static void track_up(track *k, int64_t from_us)` |
| `tracks_ready` | function | `src/mse_player.c:122` | `static int tracks_ready(const player *p)` |
| `wait_ms` | function | `src/mse_player.c:171` | `static void wait_ms(msp_hub *h, int ms)` |
| `copy` | function | `src/mse_store.c:23` | `static uint8_t *copy(const uint8_t *d, size_t len)` |
| `drop` | function | `src/mse_store.c:55` | `static void drop(mst_store *s, size_t from, size_t to)` |
| `free_init_slot` | function | `src/mse_store.c:30` | `static long free_init_slot(const mst_store *s)` |
| `lower` | function | `src/mse_store.c:63` | `static size_t lower(const mst_store *s, int64_t t)` |
| `mst_add` | function | `src/mse_store.c:72` | `mst_status mst_add(mst_store *s, int64_t start_us, int64_t end_us, int64_t offset_us,            ...` |
| `mst_close` | function | `src/mse_store.c:15` | `void mst_close(mst_store *s)` |
| `mst_find` | function | `src/mse_store.c:105` | `long mst_find(const mst_store *s, int64_t t_us)` |
| `mst_open` | function | `src/mse_store.c:9` | `void mst_open(mst_store *s, size_t max_bytes)` |
| `mst_ranges` | function | `src/mse_store.c:114` | `size_t mst_ranges(const mst_store *s, mst_range *out, size_t max)` |
| `mst_remove` | function | `src/mse_store.c:98` | `void mst_remove(mst_store *s, int64_t a_us, int64_t b_us)` |
| `mst_set_init` | function | `src/mse_store.c:40` | `mst_status mst_set_init(mst_store *s, const uint8_t *d, size_t len)` |
| `MOVE` | macro | `src/mse_wire.c:29` | `#define MOVE(io, ctx, f)` |
| `head` | function | `src/mse_wire.c:31` | `static int head(mw_io io, void *ctx, mw_req *q)` |
| `mw_read_rep` | function | `src/mse_wire.c:73` | `int mw_read_rep(mw_io r, void *ctx, mw_rep *p)` |
| `mw_read_req` | function | `src/mse_wire.c:43` | `int mw_read_req(mw_io r, void *ctx, mw_req *q)` |
| `mw_req_ok` | function | `src/mse_wire.c:11` | `int mw_req_ok(const mw_req *q)` |
| `mw_write_rep` | function | `src/mse_wire.c:66` | `int mw_write_rep(mw_io w, void *ctx, const mw_rep *p)` |
| `mw_write_req` | function | `src/mse_wire.c:36` | `int mw_write_req(mw_io w, void *ctx, const mw_req *q)` |
| `rep_head` | function | `src/mse_wire.c:61` | `static int rep_head(mw_io io, void *ctx, mw_rep *p)` |
| `rep_ok` | function | `src/mse_wire.c:55` | `static int rep_ok(const mw_rep *p)` |
| `time_ok` | function | `src/mse_wire.c:9` | `static int time_ok(int64_t t)` |
| `find` | function | `src/msg_port.c:13` | `static mp_chan *find(mp_table *t, uint64_t gid)` |
| `mp_close` | function | `src/msg_port.c:47` | `void mp_close(mp_table *t, uint32_t from, uint64_t gid, int side)` |
| `mp_gone` | function | `src/msg_port.c:53` | `void mp_gone(mp_table *t, uint32_t uid)` |
| `mp_init` | function | `src/msg_port.c:9` | `void mp_init(mp_table *t)` |
| `mp_parse` | function | `src/msg_port.c:60` | `int mp_parse(const char *s, size_t n, mp_ref *out, size_t cap)` |
| `mp_route` | function | `src/msg_port.c:39` | `int mp_route(const mp_table *t, uint32_t from, uint64_t gid, int side, uint32_t *dest)` |
| `mp_transfer` | function | `src/msg_port.c:23` | `int mp_transfer(mp_table *t, uint32_t from, uint32_t to, uint64_t gid, int side)` |
| `ok_ref` | function | `src/msg_port.c:19` | `static int ok_ref(uint64_t gid, int side)` |
| `nt_cancel` | function | `src/nav_token.c:38` | `void nt_cancel(nt_token *t)` |
| `nt_cancelled` | function | `src/nav_token.c:42` | `int nt_cancelled(const nt_token *t)` |
| `nt_foreground` | function | `src/nav_token.c:51` | `int nt_foreground(const nt_token *t)` |
| `nt_id` | function | `src/nav_token.c:56` | `uint64_t nt_id(const nt_token *t)` |
| `nt_new` | function | `src/nav_token.c:16` | `nt_token *nt_new(void)` |
| `nt_ref` | function | `src/nav_token.c:26` | `nt_token *nt_ref(nt_token *t)` |
| `nt_route` | function | `src/nav_token.c:58` | `nt_route_kind nt_route(const nt_token *job, const nt_token *active, nt_token *const *parked,     ...` |
| `nt_set_foreground` | function | `src/nav_token.c:47` | `void nt_set_foreground(nt_token *t, int on)` |
| `nt_token` | struct | `src/nav_token.c:7` | `` |
| `nt_unref` | function | `src/nav_token.c:31` | `void nt_unref(nt_token **tp)` |
| `NG_TEXT_MAX` | macro | `src/net_guard.c:10` | `#define NG_TEXT_MAX` |
| `NG_V4_LEN` | macro | `src/net_guard.c:8` | `#define NG_V4_LEN` |
| `NG_V6_LEN` | macro | `src/net_guard.c:9` | `#define NG_V6_LEN` |
| `decides` | function | `src/net_guard.c:40` | `* IPv4 decides (:: and ::1 embed 0.0.0.0 and 0.0.0.1, both in 0/8). */ if (head_zero && (s[5] == 0 \|\| s[5] ==...` |
| `ng_addr_is_private` | function | `src/net_guard.c:63` | `int ng_addr_is_private(int family, const unsigned char *addr, size_t len)` |
| `ng_ci_eq` | function | `src/net_guard.c:97` | `static int ng_ci_eq(const char *a, const char *b, size_t n)` |
| `ng_decide` | function | `src/net_guard.c:121` | `ng_verdict ng_decide(const ng_request *r, int peer_private)` |
| `ng_host_is_ip` | function | `src/net_guard.c:91` | `int ng_host_is_ip(const char *host)` |
| `ng_host_is_local` | function | `src/net_guard.c:107` | `int ng_host_is_local(const char *host)` |
| `ng_parse` | function | `src/net_guard.c:71` | `static int ng_parse(const char *text, int *family, unsigned char out[NG_V6_LEN])` |
| `ng_seg` | function | `src/net_guard.c:29` | `static unsigned ng_seg(const unsigned char a[NG_V6_LEN], int i)` |
| `ng_text_is_private` | function | `src/net_guard.c:84` | `int ng_text_is_private(const char *ip_text)` |
| `ng_v4_is_private` | function | `src/net_guard.c:12` | `static int ng_v4_is_private(const unsigned char o[NG_V4_LEN])` |
| `ng_v6_is_private` | function | `src/net_guard.c:33` | `static int ng_v6_is_private(const unsigned char a[NG_V6_LEN])` |
| `NR_MAX_HOST` | macro | `src/net_realm.c:15` | `#define NR_MAX_HOST` |
| `ends_with_realm` | function | `src/net_realm.c:23` | `static int ends_with_realm(const char *host, size_t n, const char *suffix)` |
| `host_of` | function | `src/net_realm.c:52` | `static int host_of(const char *url, char *out, size_t out_size)` |
| `lower` | function | `src/net_realm.c:17` | `static char lower(char c)` |
| `nr_classify_host` | function | `src/net_realm.c:34` | `nr_realm nr_classify_host(const char *host)` |
| `nr_classify_url` | function | `src/net_realm.c:68` | `nr_realm nr_classify_url(const char *url)` |
| `nr_realm_allows_http` | function | `src/net_realm.c:88` | `int nr_realm_allows_http(nr_realm r)` |
| `nr_realm_name` | function | `src/net_realm.c:94` | `const char *nr_realm_name(nr_realm r)` |
| `nr_route_for` | function | `src/net_realm.c:74` | `nr_route nr_route_for(const char *url, nr_config cfg)` |
| `nr_route_name` | function | `src/net_realm.c:103` | `const char *nr_route_name(nr_route r)` |
| `LL_FS_BASE` | macro | `src/os_sandbox.c:369` | `#define LL_FS_BASE` |
| `OS_ALLOWED_N` | macro | `src/os_sandbox.c:51` | `#define OS_ALLOWED_N` |
| `OS_HELPER_DENIED_N` | macro | `src/os_sandbox.c:289` | `#define OS_HELPER_DENIED_N` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:184` | `#  define OS_SECCOMP_ARCH` |
| `OS_SECCOMP_ARCH` | macro | `src/os_sandbox.c:186` | `#  define OS_SECCOMP_ARCH` |
| `OS_SOFT_OPEN_N` | macro | `src/os_sandbox.c:61` | `#define OS_SOFT_OPEN_N` |
| `OS_UNDER_ASAN` | macro | `src/os_sandbox.c:106` | `#define OS_UNDER_ASAN` |
| `_GNU_SOURCE` | macro | `src/os_sandbox.c:13` | `#define _GNU_SOURCE` |
| `__has_feature` | macro | `src/os_sandbox.c:103` | `#define __has_feature(x)` |
| `excluded` | function | `src/os_sandbox.c:129` | `* intentionally excluded (they need /proc remounting and a post-unshare fork). */ int os_namespac...` |
| `fields` | function | `src/os_sandbox.c:429` | `* long as the unknown trailing fields (net/scoped) are zero, which they are. */ int rfd =...` |
| `harden_filter` | function | `src/os_sandbox.c:189` | `static os_status harden_filter(os_violation action, int soft_open)` |
| `headroom` | function | `src/os_sandbox.c:256` | `* wide headroom (room for ~125 allowed syscalls). */ prog[at_mmap].jt = (unsigned char)(prot_check - (at_mmap + 1));` |
| `ll_add_rule` | function | `src/os_sandbox.c:359` | `static long ll_add_rule(int fd, enum landlock_rule_type type,                         const void ...` |
| `ll_create_ruleset` | function | `src/os_sandbox.c:354` | `static long ll_create_ruleset(const struct landlock_ruleset_attr *attr,                          ...` |
| `ll_file_access` | function | `src/os_sandbox.c:400` | `static uint64_t ll_file_access(uint64_t handled)` |
| `ll_handled` | function | `src/os_sandbox.c:380` | `static uint64_t ll_handled(int abi)` |
| `ll_read_access` | function | `src/os_sandbox.c:394` | `static uint64_t ll_read_access(uint64_t handled)` |
| `ll_restrict_self` | function | `src/os_sandbox.c:364` | `static long ll_restrict_self(int fd, uint32_t flags)` |
| `number` | function | `src/os_sandbox.c:201` | `* number (x32/i386 on x86_64, AArch32 on aarch64). */ prog[n++] = (struct sock_filter)BPF_STMT(BPF_LD \| BPF_W \|...` |
| `os_cap_memory` | function | `src/os_sandbox.c:110` | `os_status os_cap_memory(size_t bytes)` |
| `os_cap_memory` | function | `src/os_sandbox.c:152` | `os_status os_cap_memory(size_t bytes)` |
| `os_decoder_soft_denies` | function | `src/os_sandbox.c:63` | `int os_decoder_soft_denies(long syscall_nr)` |
| `os_harden` | function | `src/os_sandbox.c:154` | `os_status os_harden(os_violation action)` |
| `os_harden` | function | `src/os_sandbox.c:269` | `os_status os_harden(os_violation action)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:155` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:271` | `os_status os_harden_decoder(void)` |
| `os_harden_decoder` | function | `src/os_sandbox.c:336` | `os_status os_harden_decoder(void)` |
| `os_helper_denies` | function | `src/os_sandbox.c:159` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:291` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_denies` | function | `src/os_sandbox.c:329` | `int os_helper_denies(long syscall_nr)` |
| `os_helper_harden` | function | `src/os_sandbox.c:160` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:297` | `os_status os_helper_harden(void)` |
| `os_helper_harden` | function | `src/os_sandbox.c:330` | `os_status os_helper_harden(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:134` | `os_status os_isolate_namespaces(void)` |
| `os_isolate_namespaces` | function | `src/os_sandbox.c:158` | `os_status os_isolate_namespaces(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:411` | `int os_landlock_abi(void)` |
| `os_landlock_abi` | function | `src/os_sandbox.c:460` | `int os_landlock_abi(void)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:417` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_landlock_restrict` | function | `src/os_sandbox.c:461` | `os_status os_landlock_restrict(const os_fs_rule *rules, size_t n)` |
| `os_namespace_flags` | function | `src/os_sandbox.c:157` | `int os_namespace_flags(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:92` | `os_status os_no_dump(void)` |
| `os_no_dump` | function | `src/os_sandbox.c:151` | `os_status os_no_dump(void)` |
| `os_policy_allows` | function | `src/os_sandbox.c:69` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_allows` | function | `src/os_sandbox.c:146` | `int os_policy_allows(long syscall_nr)` |
| `os_policy_size` | function | `src/os_sandbox.c:76` | `size_t os_policy_size(void)` |
| `os_policy_size` | function | `src/os_sandbox.c:147` | `size_t os_policy_size(void)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:82` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `os_prot_allowed` | function | `src/os_sandbox.c:148` | `int os_prot_allowed(long syscall_nr, unsigned long prot)` |
| `PGL_CSS_MAX_BYTES` | macro | `src/page_load.c:18` | `#define PGL_CSS_MAX_BYTES` |
| `PGL_CSS_MAX_SHEETS` | macro | `src/page_load.c:17` | `#define PGL_CSS_MAX_SHEETS` |
| `PGL_FONTS_MAX` | macro | `src/page_load.c:19` | `#define PGL_FONTS_MAX` |
| `_GNU_SOURCE` | macro | `src/page_load.c:4` | `#define _GNU_SOURCE` |
| `css_sink` | function | `src/page_load.c:40` | `static void css_sink(void *ctx, const char *url, const char *body, size_t len, const char *ctype)` |
| `dup_n` | function | `src/page_load.c:21` | `static char *dup_n(const char *s, size_t n)` |
| `fetch_keep` | function | `src/page_load.c:130` | `static int fetch_keep(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `fetch_kept` | function | `src/page_load.c:144` | `static int fetch_kept(void *ctx, const char *url, int *st, char **body, size_t *len, char **ctype)` |
| `pgl_css_free` | function | `src/page_load.c:30` | `void pgl_css_free(pgl_css *c)` |
| `pgl_fonts` | struct | `src/page_load.c:96` | `` |
| `pgl_fonts_apply` | function | `src/page_load.c:162` | `int pgl_fonts_apply(pgl_fonts *f)` |
| `pgl_fonts_free` | function | `src/page_load.c:169` | `void pgl_fonts_free(pgl_fonts *f)` |
| `pgl_fonts_new` | function | `src/page_load.c:108` | `pgl_fonts *pgl_fonts_new(pgl_css *css, const char *html, size_t html_len, const char *url,       ...` |
| `pgl_fonts_run` | function | `src/page_load.c:157` | `void pgl_fonts_run(pgl_fonts *f)` |
| `pgl_fonts_url` | function | `src/page_load.c:167` | `const char *pgl_fonts_url(const pgl_fonts *f)` |
| `pgl_run` | function | `src/page_load.c:70` | `void pgl_run(pgl_load *l)` |
| `_POSIX_C_SOURCE` | macro | `src/page_view.c:7` | `#define _POSIX_C_SOURCE` |
| `adopted_tail` | function | `src/page_view.c:1663` | `static const char *adopted_tail(const char *ext, size_t len, size_t *head_len, size_t *tail_len)` |
| `annotate_replaced_run` | function | `src/page_view.c:1566` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg,                                   p...` |
| `append_after` | function | `src/page_view.c:1678` | `static void append_after(char **text, size_t *len, const char *tail, size_t tl)` |
| `append_hidden_controls` | function | `src/page_view.c:1848` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet,       ...` |
| `append_style_sheet` | function | `src/page_view.c:1379` | `static int append_style_sheet(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `append_style_text` | function | `src/page_view.c:1348` | `static int append_style_text(const lxb_dom_node_t *n, char **buf, size_t *len, size_t *cap)` |
| `bg_from_inline` | function | `src/page_view.c:1820` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block,                         ...` |
| `cell_has_nested_table` | function | `src/page_view.c:1142` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr)` |
| `cell_is_grid_item` | function | `src/page_view.c:1273` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base,                    ...` |
| `cell_is_rich` | function | `src/page_view.c:1240` | `static int cell_is_rich(const lxb_dom_node_t *cell)` |
| `cell_kind` | function | `src/page_view.c:1264` | `static unsigned cell_kind(pv_flow_reg *fr, const lxb_dom_node_t *cell)` |
| `cell_span_attr` | function | `src/page_view.c:1166` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len,                ...` |
| `collect_page_css` | function | `src/page_view.c:1690` | `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css,                             ...` |
| `collect_style_text` | function | `src/page_view.c:1418` | `static char *collect_style_text(lxb_dom_node_t *root, size_t *outlen)` |
| `cp1252_to_ucs` | function | `src/page_view.c:53` | `static unsigned int cp1252_to_ucs(unsigned char c)` |
| `dup_n` | function | `src/page_view.c:114` | `char *dup_n(const char *s, size_t n)` |
| `ignored` | function | `src/page_view.c:642` | `* source is ignored (fail-visible: never invisible text from half a      * pattern). A real text-...` |
| `in_boilerplate_subtree` | function | `src/page_view.c:1501` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_closed_details_subtree` | function | `src/page_view.c:1516` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base)` |
| `in_collected_cell` | function | `src/page_view.c:1283` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `in_hidden_subtree` | function | `src/page_view.c:1470` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base,                       ...` |
| `inherit_text` | function | `src/page_view.c:1928` | `static void inherit_text(css_style *st, const css_style *up)` |
| `li_ordinal` | function | `src/page_view.c:977` | `static int li_ordinal(const lxb_dom_node_t *li)` |
| `list_marker` | function | `src/page_view.c:1028` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style,                         c...` |
| `nearest_table` | function | `src/page_view.c:1071` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base,         ...` |
| `next_skip` | function | `src/page_view.c:1156` | `static lxb_dom_node_t *next_skip(lxb_dom_node_t *n, const lxb_dom_node_t *root)` |
| `node_table_role` | function | `src/page_view.c:1053` | `bx_table_role node_table_role(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `parent_is_table_internal` | function | `src/page_view.c:1110` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr)` |
| `positions` | function | `src/page_view.c:103` | `* positions (cp == 0) keep the legacy '?' fallback. */ unsigned int cp = cp1252_to_ucs(c);` |
| `pv_add_box_def` | function | `src/page_view.c:921` | `pv_status pv_add_box_def(pv_view *v, const pv_box_def *d)` |
| `pv_add_cont_def` | function | `src/page_view.c:899` | `pv_status pv_add_cont_def(pv_view *v, const pv_cont_def *d)` |
| `pv_append` | function | `src/page_view.c:376` | `pv_status pv_append(pv_view *v, pv_kind kind, int heading, int block_break,                     c...` |
| `pv_append_image` | function | `src/page_view.c:411` | `pv_status pv_append_image(pv_view *v, int heading, int block_break,                           con...` |
| `pv_append_input` | function | `src/page_view.c:441` | `pv_status pv_append_input(pv_view *v, int heading, int block_break,                           pv_...` |
| `pv_append_svg` | function | `src/page_view.c:517` | `pv_status pv_append_svg(pv_view *v, int heading, int block_break,                         const c...` |
| `pv_append_video` | function | `src/page_view.c:481` | `pv_status pv_append_video(pv_view *v, int heading, int block_break,                           con...` |
| `pv_at` | function | `src/page_view.c:958` | `const pv_run *pv_at(const pv_view *v, size_t i)` |
| `pv_box_at` | function | `src/page_view.c:967` | `const pv_box_def *pv_box_at(const pv_view *v, size_t i)` |
| `pv_box_count` | function | `src/page_view.c:963` | `size_t pv_box_count(const pv_view *v)` |
| `pv_build` | function | `src/page_view.c:1536` | `pv_status pv_build(const hp_document *doc, pv_view **out)` |
| `pv_build_cached` | function | `src/page_view.c:1831` | `pv_status pv_build_cached(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_build_cq` | function | `src/page_view.c:1838` | `pv_status pv_build_cq(const hp_document *doc, int js_enabled, int reader,                       i...` |
| `pv_build_ex` | function | `src/page_view.c:1540` | `pv_status pv_build_ex(const hp_document *doc, int js_enabled, pv_view **out)` |
| `pv_build_full` | function | `src/page_view.c:1544` | `pv_status pv_build_full(const hp_document *doc, int js_enabled, int reader,                      ...` |
| `pv_build_styled` | function | `src/page_view.c:1810` | `pv_status pv_build_styled(const hp_document *doc, int js_enabled, int reader,                    ...` |
| `pv_cnt_attr` | function | `src/page_view.c:1723` | `static const char *pv_cnt_attr(void *ctx, const char *name)` |
| `pv_cnt_enter` | function | `src/page_view.c:1747` | `static int pv_cnt_enter(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_exit` | function | `src/page_view.c:1773` | `static void pv_cnt_exit(cnt_state *st, lxb_dom_node_t *n, int depth, const css_sheet *sheet,     ...` |
| `pv_cnt_resolve_field` | function | `src/page_view.c:1736` | `static void pv_cnt_resolve_field(const cnt_state *st, lxb_dom_element_t *el, char *field)` |
| `pv_computed_free` | function | `src/page_view.c:1974` | `void pv_computed_free(pv_computed *pc)` |
| `pv_computed_get` | function | `src/page_view.c:1941` | `int pv_computed_get(pv_computed *pc, const void *native_el, css_style *st,                     do...` |
| `pv_computed_new` | function | `src/page_view.c:1908` | `pv_computed *pv_computed_new(const hp_document *doc, int prefers_dark, const char *extern_css,   ...` |
| `pv_computed_new_cached` | function | `src/page_view.c:1913` | `pv_computed *pv_computed_new_cached(const hp_document *doc, int prefers_dark,                    ...` |
| `pv_cont_at` | function | `src/page_view.c:916` | `const pv_cont_def *pv_cont_at(const pv_view *v, size_t i)` |
| `pv_cont_count` | function | `src/page_view.c:912` | `size_t pv_cont_count(const pv_view *v)` |
| `pv_count` | function | `src/page_view.c:954` | `size_t pv_count(const pv_view *v)` |
| `pv_counters_pass` | function | `src/page_view.c:1786` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache)` |
| `pv_css_drops` | function | `src/page_view.c:1878` | `pv_status pv_css_drops(const hp_document *doc, int prefers_dark,                        const cha...` |
| `pv_free` | function | `src/page_view.c:934` | `void pv_free(pv_view *v)` |
| `pv_new` | function | `src/page_view.c:372` | `pv_view *pv_new(void)` |
| `pv_node_map_build` | function | `src/page_view.c:361` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root,                              co...` |
| `pv_node_map_free` | function | `src/page_view.c:309` | `void pv_node_map_free(pv_node_map *m)` |
| `pv_node_map_init` | function | `src/page_view.c:299` | `static int pv_node_map_init(pv_node_map *m)` |
| `pv_placeholder_color` | function | `src/page_view.c:883` | `int pv_placeholder_color(const css_style *ph)` |
| `pv_ptrmap_free` | function | `src/page_view.c:293` | `void pv_ptrmap_free(pv_ptrmap *m)` |
| `pv_ptrmap_get` | function | `src/page_view.c:263` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out)` |
| `pv_ptrmap_put` | function | `src/page_view.c:271` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v)` |
| `pv_ptrmap_slot` | function | `src/page_view.c:253` | `static size_t pv_ptrmap_slot(const pv_ptrmap *m, const void *k)` |
| `pv_root_insets` | function | `src/page_view.c:1651` | `void pv_root_insets(const css_style *body, int out[4])` |
| `pv_set_bgcolor` | function | `src/page_view.c:563` | `void pv_set_bgcolor(pv_view *v, int bg_rgb)` |
| `pv_set_block_id` | function | `src/page_view.c:798` | `void pv_set_block_id(pv_view *v, int block_id)` |
| `pv_set_block_node` | function | `src/page_view.c:827` | `void pv_set_block_node(pv_view *v, dom_node_id id)` |
| `pv_set_box` | function | `src/page_view.c:757` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w,                 int box_center, int ...` |
| `pv_set_box_maxw` | function | `src/page_view.c:780` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct)` |
| `pv_set_box_pct` | function | `src/page_view.c:769` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct,                     ...` |
| `pv_set_br_line` | function | `src/page_view.c:832` | `void pv_set_br_line(pv_view *v, int br_line)` |
| `pv_set_color` | function | `src/page_view.c:558` | `void pv_set_color(pv_view *v, int fg_rgb)` |
| `pv_set_cont_box` | function | `src/page_view.c:697` | `void pv_set_cont_box(pv_view *v, int cont_box_id)` |
| `pv_set_cont_item` | function | `src/page_view.c:719` | `void pv_set_cont_item(pv_view *v, int cont_item)` |
| `pv_set_container` | function | `src/page_view.c:657` | `void pv_set_container(pv_view *v, int cont_id, int cont_display,                       int cont_g...` |
| `pv_set_emphasis` | function | `src/page_view.c:546` | `void pv_set_emphasis(pv_view *v, int bold, int italic)` |
| `pv_set_flex` | function | `src/page_view.c:701` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis,                  int...` |
| `pv_set_flex_mauto` | function | `src/page_view.c:713` | `void pv_set_flex_mauto(pv_view *v, int mauto)` |
| `pv_set_float` | function | `src/page_view.c:735` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear,                 int ...` |
| `pv_set_float_w` | function | `src/page_view.c:724` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box,                     ...` |
| `pv_set_grad_text` | function | `src/page_view.c:579` | `void pv_set_grad_text(pv_view *v, int n, int angle, const int *c4)` |
| `pv_set_grid` | function | `src/page_view.c:683` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span)` |
| `pv_set_grid_area` | function | `src/page_view.c:676` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start)` |
| `pv_set_grid_rows` | function | `src/page_view.c:693` | `void pv_set_grid_rows(pv_view *v, int grid_rows)` |
| `pv_set_indent` | function | `src/page_view.c:553` | `void pv_set_indent(pv_view *v, int indent)` |
| `pv_set_input_checked` | function | `src/page_view.c:837` | `void pv_set_input_checked(pv_view *v, int checked)` |
| `pv_set_input_extent` | function | `src/page_view.c:842` | `void pv_set_input_extent(pv_view *v, int cols, int rows)` |
| `pv_set_input_placeholder` | function | `src/page_view.c:849` | `void pv_set_input_placeholder(pv_view *v, int ph_color)` |
| `pv_set_input_select_opts` | function | `src/page_view.c:891` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts)` |
| `pv_set_justify_self` | function | `src/page_view.c:822` | `void pv_set_justify_self(pv_view *v, int justify_self)` |
| `pv_set_node_id` | function | `src/page_view.c:793` | `void pv_set_node_id(pv_view *v, dom_node_id node_id)` |
| `pv_set_oof` | function | `src/page_view.c:817` | `void pv_set_oof(pv_view *v, int oof)` |
| `pv_set_own_box` | function | `src/page_view.c:803` | `void pv_set_own_box(pv_view *v, int box_id)` |
| `pv_set_replaced_valign` | function | `src/page_view.c:808` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs)` |
| `pv_set_row_span` | function | `src/page_view.c:672` | `void pv_set_row_span(pv_view *v, int row_span)` |
| `pv_set_text_ext` | function | `src/page_view.c:597` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e)` |
| `pv_set_text_style` | function | `src/page_view.c:568` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs,                 ...` |
| `pv_set_ua_tag` | function | `src/page_view.c:787` | `void pv_set_ua_tag(pv_view *v, int ua_tag)` |
| `pv_settle_weights` | function | `src/page_view.c:587` | `void pv_settle_weights(pv_view *v)` |
| `pv_svg_append_root_attrs` | function | `src/page_view.c:854` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs,                ...` |
| `roman_marker` | function | `src/page_view.c:1003` | `static void roman_marker(int n, int upper, char *out, size_t cap)` |
| `round_font` | function | `src/page_view.c:34` | `int round_font(double units)` |
| `run_init_common` | function | `src/page_view.c:128` | `static void run_init_common(pv_run *r)` |
| `style_media` | function | `src/page_view.c:1371` | `static const char *style_media(const lxb_dom_node_t *n, size_t *len)` |
| `style_single_text` | function | `src/page_view.c:1334` | `static const char *style_single_text(const lxb_dom_node_t *n, size_t *len)` |
| `table_columns` | function | `src/page_view.c:1299` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_columns_scan` | function | `src/page_view.c:1308` | `static int table_columns_scan(const lxb_dom_node_t *table, const pv_flow_reg *fr)` |
| `table_next_row` | function | `src/page_view.c:1179` | `static const lxb_dom_node_t *table_next_row(const lxb_dom_node_t *table,                         ...` |
| `utf8_encode` | function | `src/page_view.c:67` | `static size_t utf8_encode(unsigned int cp, char *out)` |
| `utf8_sanitized_dup` | function | `src/page_view.c:80` | `static char *utf8_sanitized_dup(const char *s)` |
| `FREEDOM_PAGE_VIEW_INTERNAL_H` | macro | `src/page_view_internal.h:7` | `#define FREEDOM_PAGE_VIEW_INTERNAL_H` |
| `PV_ATOM_SPACE_MAX` | macro | `src/page_view_internal.h:216` | `#define PV_ATOM_SPACE_MAX` |
| `PV_CELL_NESTED` | macro | `src/page_view_internal.h:461` | `#define PV_CELL_NESTED` |
| `PV_CELL_RICH` | macro | `src/page_view_internal.h:462` | `#define PV_CELL_RICH` |
| `PV_COLOR_TOKEN_MAX` | macro | `src/page_view_internal.h:95` | `#define PV_COLOR_TOKEN_MAX` |
| `PV_CQ_NODES_MAX` | macro | `src/page_view_internal.h:368` | `#define PV_CQ_NODES_MAX` |
| `PV_FONT_CHAIN_MAX` | macro | `src/page_view_internal.h:67` | `#define PV_FONT_CHAIN_MAX` |
| `PV_FONT_REL_MAX` | macro | `src/page_view_internal.h:61` | `#define PV_FONT_REL_MAX` |
| `PV_FONT_REL_MIN` | macro | `src/page_view_internal.h:60` | `#define PV_FONT_REL_MIN` |
| `PV_FRAME_URL_MAX` | macro | `src/page_view_internal.h:417` | `#define PV_FRAME_URL_MAX` |
| `PV_MAX_BOXES` | macro | `src/page_view_internal.h:111` | `#define PV_MAX_BOXES` |
| `PV_MAX_DIM` | macro | `src/page_view_internal.h:55` | `#define PV_MAX_DIM` |
| `PV_MAX_GRID_COLS` | macro | `src/page_view_internal.h:103` | `#define PV_MAX_GRID_COLS` |
| `PV_MAX_INLINE_ROW_ITEMS` | macro | `src/page_view_internal.h:403` | `#define PV_MAX_INLINE_ROW_ITEMS` |
| `PV_MAX_STYLE_BYTES` | macro | `src/page_view_internal.h:467` | `#define PV_MAX_STYLE_BYTES` |
| `PV_NODE_MAP_INIT_CAP` | macro | `src/page_view_internal.h:83` | `#define PV_NODE_MAP_INIT_CAP` |
| `PV_STYLE_RESERVE_MAX` | macro | `src/page_view_internal.h:372` | `#define PV_STYLE_RESERVE_MAX` |
| `PV_STYLE_RETIRE_MAX` | macro | `src/page_view_internal.h:324` | `#define PV_STYLE_RETIRE_MAX` |
| `PV_SVG_MARKUP_DEPTH` | macro | `src/page_view_internal.h:699` | `#define PV_SVG_MARKUP_DEPTH` |
| `PV_TEXTLESS_DEPTH_MAX` | macro | `src/page_view_internal.h:407` | `#define PV_TEXTLESS_DEPTH_MAX` |
| `PV_UA_BUTTON_EDGE` | macro | `src/page_view_internal.h:626` | `#define PV_UA_BUTTON_EDGE` |
| `PV_UA_BUTTON_FACE` | macro | `src/page_view_internal.h:625` | `#define PV_UA_BUTTON_FACE` |
| `PV_UA_BUTTON_RADIUS` | macro | `src/page_view_internal.h:627` | `#define PV_UA_BUTTON_RADIUS` |
| `PV_UA_FIELD_RADIUS` | macro | `src/page_view_internal.h:628` | `#define PV_UA_FIELD_RADIUS` |
| `acquire_page_sheet` | function | `src/page_view_internal.h:717` | `shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, int prefers_dark, int...` |
| `address` | function | `src/page_view_internal.h:114` | `* registry accepts must be one the solver can address (include/box_tree.h). */ _Static_assert(PV_MAX_BOXES <=...` |
| `annotate_flow_run` | function | `src/page_view_internal.h:599` | `void annotate_flow_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, const pv_cont_info *cont, const...` |
| `annotate_replaced_run` | function | `src/page_view_internal.h:755` | `void annotate_replaced_run(pv_view *v, pv_container_reg *reg, pv_item_track *items, pv_cont_info *cont, const...` |
| `append_hidden_controls` | function | `src/page_view_internal.h:766` | `int append_hidden_controls(pv_view *v, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache *cache...` |
| `apply_css_replaced_size` | function | `src/page_view_internal.h:651` | `void apply_css_replaced_size(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, int *iw, int *ih);` |
| `attr_dup` | function | `src/page_view_internal.h:721` | `char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen);` |
| `bg_from_inline` | function | `src/page_view_internal.h:764` | `int bg_from_inline(const lxb_dom_node_t *p, const lxb_dom_node_t *block, const css_sheet *sheet, pv_style_cache *cache);` |
| `box_reg_free` | function | `src/page_view_internal.h:606` | `void box_reg_free(pv_box_reg *r);` |
| `box_reg_has` | function | `src/page_view_internal.h:605` | `int box_reg_has(const pv_box_reg *r, const lxb_dom_node_t *node);` |
| `box_reg_id` | function | `src/page_view_internal.h:607` | `int box_reg_id(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px);` |
| `box_reg_id_ex` | function | `src/page_view_internal.h:645` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs, double font_px, const css_sheet...` |
| `cached_element_style_ref` | function | `src/page_view_internal.h:632` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `cap` | function | `src/page_view_internal.h:675` | `* depth cap (the caller then keeps n's own run). */ int has_flow_content(const lxb_dom_node_t *n, const...` |
| `causes_block_break` | function | `src/page_view_internal.h:574` | `int causes_block_break(lxb_tag_id_t t, css_display display);` |
| `cell_has_nested_table` | function | `src/page_view_internal.h:740` | `int cell_has_nested_table(const lxb_dom_node_t *cell, const pv_flow_reg *fr);` |
| `cell_is_grid_item` | function | `src/page_view_internal.h:745` | `int cell_is_grid_item(const lxb_dom_node_t *cell, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `cell_span_attr` | function | `src/page_view_internal.h:741` | `int cell_span_attr(const lxb_dom_node_t *cell, const char *name, size_t name_len, long max);` |
| `chain` | type_alias | `src/page_view_internal.h:297` | `typedef struct pv_var_node { cvr_chain chain;` |
| `child` | function | `src/page_view_internal.h:122` | `* child (NULL = anonymous item: text directly inside the container);` |
| `col_free_share` | function | `src/page_view_internal.h:663` | `int col_free_share(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache, int...` |
| `collapse_ws` | function | `src/page_view_internal.h:702` | `char *collapse_ws(const char *s, size_t n);` |
| `collect_page_css` | function | `src/page_view_internal.h:761` | `char *collect_page_css(lxb_dom_node_t *root, const char *extern_css, size_t extern_len, size_t *outlen);` |
| `collect_root_scope` | function | `src/page_view_internal.h:716` | `char *collect_root_scope(lxb_dom_node_t *root);` |
| `collect_text` | function | `src/page_view_internal.h:725` | `char *collect_text(const lxb_dom_node_t *el);` |
| `cols` | type_alias | `src/page_view_internal.h:124` | `typedef struct pv_cont_info { int id, display, gap, justify, cols;` |
| `cont_reg_free` | function | `src/page_view_internal.h:593` | `void cont_reg_free(pv_container_reg *reg);` |
| `cont_reg_init` | function | `src/page_view_internal.h:592` | `int cont_reg_init(pv_container_reg *reg, size_t cap);` |
| `container_id` | function | `src/page_view_internal.h:594` | `int container_id(pv_container_reg *reg, const lxb_dom_node_t *node);` |
| `control_chars` | function | `src/page_view_internal.h:727` | `int control_chars(lxb_dom_element_t *el, const char *name);` |
| `css_has_boxdeco` | function | `src/page_view_internal.h:591` | `int css_has_boxdeco(const css_style *cs);` |
| `css_has_hbox` | function | `src/page_view_internal.h:586` | `int css_has_hbox(const css_style *cs);` |
| `css_hbox_resolve` | function | `src/page_view_internal.h:588` | `void css_hbox_resolve(const css_style *cs, pv_box_info *out);` |
| `css_inline_boxdeco` | function | `src/page_view_internal.h:667` | `int css_inline_boxdeco(const css_style *cs);` |
| `css_replaced_h_fixed` | function | `src/page_view_internal.h:653` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `css_to_fx_justify` | function | `src/page_view_internal.h:659` | `int css_to_fx_justify(css_justify j);` |
| `describe_control` | function | `src/page_view_internal.h:728` | `int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag, const lxb_dom_node_t *node, pv_input_type *out_type...` |
| `dup_n` | function | `src/page_view_internal.h:492` | `char *dup_n(const char *s, size_t n);` |
| `element_is_content_leaf` | function | `src/page_view_internal.h:682` | `int element_is_content_leaf(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `find_body` | function | `src/page_view_internal.h:712` | `lxb_dom_node_t *find_body(lxb_dom_node_t *root);` |
| `flex_column_flows_as_block` | function | `src/page_view_internal.h:661` | `int flex_column_flows_as_block(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache...` |
| `font_color_attr` | function | `src/page_view_internal.h:582` | `int font_color_attr(lxb_dom_element_t *el);` |
| `form_for` | function | `src/page_view_internal.h:723` | `int form_for(const form_table *ft, const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `form_rec` | struct | `src/page_view_internal.h:430` | `` |
| `form_table` | struct | `src/page_view_internal.h:436` | `` |
| `forms_add` | function | `src/page_view_internal.h:722` | `int forms_add(form_table *ft, const lxb_dom_node_t *node);` |
| `forms_free` | function | `src/page_view_internal.h:720` | `void forms_free(form_table *ft);` |
| `generates_box_style` | function | `src/page_view_internal.h:573` | `int generates_box_style(lxb_tag_id_t t, const css_style *cs);` |
| `heading_level` | function | `src/page_view_internal.h:578` | `int heading_level(lxb_tag_id_t t);` |
| `id` | function | `src/page_view_internal.h:146` | `* group id (-1 = the nearest IS the outermost: single-level float, the * painter's old path);` |
| `ignored` | function | `src/page_view_internal.h:94` | `* color and is ignored (fail closed). */ #define PV_COLOR_TOKEN_MAX 64u /* --- author flex/grid container layout...` |
| `in_boilerplate_subtree` | function | `src/page_view_internal.h:753` | `int in_boilerplate_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_closed_details_subtree` | function | `src/page_view_internal.h:754` | `int in_closed_details_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base);` |
| `in_collected_cell` | function | `src/page_view_internal.h:747` | `int in_collected_cell(const lxb_dom_node_t *n, const lxb_dom_node_t *base, pv_flow_reg *fr);` |
| `in_hidden_subtree` | function | `src/page_view_internal.h:750` | `int in_hidden_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `in_skipped_subtree` | function | `src/page_view_internal.h:580` | `int in_skipped_subtree(const lxb_dom_node_t *n, const lxb_dom_node_t *base, int js_enabled);` |
| `inherited_text_color` | function | `src/page_view_internal.h:640` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_block_like` | function | `src/page_view_internal.h:570` | `int is_block_like(lxb_tag_id_t t, css_display display);` |
| `is_block_like_style` | function | `src/page_view_internal.h:572` | `int is_block_like_style(lxb_tag_id_t t, const css_style *cs);` |
| `is_block_tag` | function | `src/page_view_internal.h:569` | `int is_block_tag(lxb_tag_id_t t);` |
| `is_inline_container_style` | function | `src/page_view_internal.h:642` | `int is_inline_container_style(const css_style *cs);` |
| `is_layout_container` | function | `src/page_view_internal.h:665` | `int is_layout_container(const lxb_dom_node_t *el, const css_style *cs, const css_sheet *sheet, pv_style_cache *cache);` |
| `is_out_of_flow` | function | `src/page_view_internal.h:571` | `int is_out_of_flow(const css_style *cs);` |
| `it` | function | `src/page_view_internal.h:315` | `* that stretch to it (Flexbox 9.8 rule 1);` |
| `item_ordinal` | function | `src/page_view_internal.h:583` | `int item_ordinal(pv_item_track *tr, int cid, const lxb_dom_node_t *item);` |
| `li_is_list_item` | function | `src/page_view_internal.h:668` | `int li_is_list_item(const lxb_dom_node_t *li, const css_sheet *sheet, pv_style_cache *cache);` |
| `link_cont_chain` | function | `src/page_view_internal.h:595` | `void link_cont_chain(pv_container_reg *reg, pv_item_track *tr, const pv_cont_info *cont);` |
| `link_table_cont` | function | `src/page_view_internal.h:597` | `void link_table_cont(pv_container_reg *reg, pv_item_track *tr, int cid, const pv_cont_info *cont);` |
| `list_marker` | function | `src/page_view_internal.h:732` | `void list_marker(int ordered, const lxb_dom_node_t *li, int list_style, char *out, size_t cap);` |
| `mb` | type_alias | `src/page_view_internal.h:221` | `typedef struct pv_box_info { int l, r, w, center, mt, mb;` |
| `media_has_source` | function | `src/page_view_internal.h:681` | `int media_has_source(const lxb_dom_node_t *n);` |
| `mono_generic_size` | function | `src/page_view_internal.h:660` | `void mono_generic_size(const pv_text_ext *ext, int *font_scale);` |
| `nearest_ancestor_content_width` | function | `src/page_view_internal.h:655` | `int nearest_ancestor_content_width(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet...` |
| `nearest_row` | function | `src/page_view_internal.h:737` | `const lxb_dom_node_t *nearest_row(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `nearest_table` | function | `src/page_view_internal.h:735` | `const lxb_dom_node_t *nearest_table(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const pv_flow_reg *fr);` |
| `node_next` | function | `src/page_view_internal.h:566` | `lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root);` |
| `node_tag` | function | `src/page_view_internal.h:579` | `lxb_tag_id_t node_tag(const lxb_dom_node_t *n);` |
| `out` | function | `src/page_view_internal.h:697` | `* attributes and display:none descendants left out (src/pv_svg_markup.c). NULL past * SV_MAX_INPUT /...` |
| `parent_is_author_container` | function | `src/page_view_internal.h:643` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet, pv_style_cache *cache);` |
| `parent_is_table_internal` | function | `src/page_view_internal.h:739` | `int parent_is_table_internal(const lxb_dom_node_t *n, const pv_flow_reg *fr);` |
| `parse_dim` | function | `src/page_view_internal.h:704` | `int parse_dim(const lxb_char_t *s, size_t len);` |
| `pre_ancestor` | function | `src/page_view_internal.h:575` | `int pre_ancestor(const lxb_dom_node_t *n);` |
| `pseudo_box_reg` | function | `src/page_view_internal.h:609` | `int pseudo_box_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double font_px);` |
| `pseudo_generates_box` | function | `src/page_view_internal.h:614` | `int pseudo_generates_box(const css_style *ps);` |
| `pseudo_inline_box` | function | `src/page_view_internal.h:616` | `int pseudo_inline_box(const css_style *ps);` |
| `pseudo_inline_reg` | function | `src/page_view_internal.h:612` | `int pseudo_inline_reg(pv_box_reg *r, const lxb_dom_node_t *el, int which, const css_style *ps, int parent, double...` |
| `pseudo_is_block` | function | `src/page_view_internal.h:619` | `int pseudo_is_block(const css_style *ps);` |
| `pseudo_is_oof` | function | `src/page_view_internal.h:615` | `int pseudo_is_oof(const css_style *ps);` |
| `pseudo_key` | function | `src/page_view_internal.h:620` | `const void *pseudo_key(const lxb_dom_node_t *el, int which);` |
| `pseudo_text_style` | function | `src/page_view_internal.h:617` | `void pseudo_text_style(const css_style *ps, int ctx_color, int ctx_bold, int ctx_italic, int *color, int *bold, int...` |
| `pv_after_pending` | struct | `src/page_view_internal.h:257` | `` |
| `pv_box_info` | struct | `src/page_view_internal.h:221` | `` |
| `pv_box_reg` | struct | `src/page_view_internal.h:276` | `` |
| `pv_cached_font_px` | function | `src/page_view_internal.h:629` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node);` |
| `pv_cnt_attr_ctx` | struct | `src/page_view_internal.h:477` | `` |
| `pv_computed` | struct | `src/page_view_internal.h:484` | `` |
| `pv_cont_info` | struct | `src/page_view_internal.h:124` | `` |
| `pv_container_reg` | struct | `src/page_view_internal.h:238` | `` |
| `pv_control_frame_cleared` | function | `src/page_view_internal.h:589` | `int pv_control_frame_cleared(const css_style *cs);` |
| `pv_counters_pass` | function | `src/page_view_internal.h:763` | `void pv_counters_pass(lxb_dom_node_t *root, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_deep_text_oof_before` | function | `src/page_view_internal.h:670` | `int pv_deep_text_oof_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_def_h` | struct | `src/page_view_internal.h:306` | `` |
| `pv_element_has_before` | function | `src/page_view_internal.h:672` | `int pv_element_has_before(lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:409` | `` |
| `pv_flow_reg` | struct | `src/page_view_internal.h:447` | `` |
| `pv_frame_marked` | function | `src/page_view_internal.h:703` | `int pv_frame_marked(const lxb_dom_node_t *n);` |
| `pv_free` | function | `src/page_view_internal.h:565` | `void pv_free(pv_view *v);` |
| `pv_inherited_color` | function | `src/page_view_internal.h:634` | `int pv_inherited_color(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `pv_item_track` | struct | `src/page_view_internal.h:207` | `` |
| `pv_link_table` | function | `src/page_view_internal.h:568` | `void pv_link_table(pv_view *v, lxb_dom_node_t *root, const pv_box_reg *boxes, const pv_node_map *ids);` |
| `pv_mauto_of` | function | `src/page_view_internal.h:587` | `int pv_mauto_of(const css_style *cs);` |
| `pv_new` | function | `src/page_view_internal.h:500` | `pv_view *pv_new(void);` |
| `pv_node_map` | struct | `src/page_view_internal.h:85` | `` |
| `pv_node_map_build` | function | `src/page_view_internal.h:498` | `int pv_node_map_build(pv_node_map *m, const lxb_dom_node_t *root, const pv_node_ids *ids);` |
| `pv_node_map_free` | function | `src/page_view_internal.h:496` | `void pv_node_map_free(pv_node_map *m);` |
| `pv_parent_element` | function | `src/page_view_internal.h:630` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el);` |
| `pv_placeholder_color` | function | `src/page_view_internal.h:561` | `int pv_placeholder_color(const css_style *ph);` |
| `pv_ptrmap` | struct | `src/page_view_internal.h:77` | `` |
| `pv_ptrmap_free` | function | `src/page_view_internal.h:495` | `void pv_ptrmap_free(pv_ptrmap *m);` |
| `pv_ptrmap_get` | function | `src/page_view_internal.h:493` | `int pv_ptrmap_get(const pv_ptrmap *m, const void *k, int *out);` |
| `pv_ptrmap_put` | function | `src/page_view_internal.h:494` | `void pv_ptrmap_put(pv_ptrmap *m, const void *k, int v);` |
| `pv_root_els` | struct | `src/page_view_internal.h:421` | `` |
| `pv_root_insets` | function | `src/page_view_internal.h:760` | `void pv_root_insets(const css_style *body, int out[4]);` |
| `pv_set_bgcolor` | function | `src/page_view_internal.h:517` | `void pv_set_bgcolor(pv_view *v, int bg_rgb);` |
| `pv_set_block_id` | function | `src/page_view_internal.h:549` | `void pv_set_block_id(pv_view *v, int block_id);` |
| `pv_set_block_node` | function | `src/page_view_internal.h:555` | `void pv_set_block_node(pv_view *v, dom_node_id id);` |
| `pv_set_box` | function | `src/page_view_internal.h:542` | `void pv_set_box(pv_view *v, int box_l, int box_r, int box_w, int box_center, int box_mt, int box_mb);` |
| `pv_set_box_maxw` | function | `src/page_view_internal.h:546` | `void pv_set_box_maxw(pv_view *v, int box_mw, int box_mw_pct);` |
| `pv_set_box_pct` | function | `src/page_view_internal.h:544` | `void pv_set_box_pct(pv_view *v, int box_w_pct, int box_l_pct, int box_r_pct, int box_mt_pct, int box_mb_pct);` |
| `pv_set_br_line` | function | `src/page_view_internal.h:556` | `void pv_set_br_line(pv_view *v, int br_line);` |
| `pv_set_color` | function | `src/page_view_internal.h:516` | `void pv_set_color(pv_view *v, int fg_rgb);` |
| `pv_set_cont_box` | function | `src/page_view_internal.h:530` | `void pv_set_cont_box(pv_view *v, int cont_box_id);` |
| `pv_set_cont_item` | function | `src/page_view_internal.h:534` | `void pv_set_cont_item(pv_view *v, int cont_item);` |
| `pv_set_container` | function | `src/page_view_internal.h:523` | `void pv_set_container(pv_view *v, int cont_id, int cont_display, int cont_gap, int cont_justify, int cont_cols, int...` |
| `pv_set_emphasis` | function | `src/page_view_internal.h:514` | `void pv_set_emphasis(pv_view *v, int bold, int italic);` |
| `pv_set_flex` | function | `src/page_view_internal.h:531` | `void pv_set_flex(pv_view *v, int flex_grow, int flex_shrink, int flex_basis, int flex_order, int flex_direction, int...` |
| `pv_set_flex_mauto` | function | `src/page_view_internal.h:533` | `void pv_set_flex_mauto(pv_view *v, int mauto);` |
| `pv_set_float` | function | `src/page_view_internal.h:537` | `void pv_set_float(pv_view *v, int float_side, int float_id, int float_clear, int float_ml, int float_ml_pct, int...` |
| `pv_set_float_w` | function | `src/page_view_internal.h:535` | `void pv_set_float_w(pv_view *v, int float_w, int float_w_pct, int float_box, int float_ow, int float_ow_pct, int...` |
| `pv_set_grid` | function | `src/page_view_internal.h:528` | `void pv_set_grid(pv_view *v, const int *col_w, int n, int col_span);` |
| `pv_set_grid_area` | function | `src/page_view_internal.h:527` | `void pv_set_grid_area(pv_view *v, int row_start, int col_start);` |
| `pv_set_grid_rows` | function | `src/page_view_internal.h:529` | `void pv_set_grid_rows(pv_view *v, int grid_rows);` |
| `pv_set_indent` | function | `src/page_view_internal.h:515` | `void pv_set_indent(pv_view *v, int indent);` |
| `pv_set_input_checked` | function | `src/page_view_internal.h:557` | `void pv_set_input_checked(pv_view *v, int checked);` |
| `pv_set_input_placeholder` | function | `src/page_view_internal.h:558` | `void pv_set_input_placeholder(pv_view *v, int ph_color);` |
| `pv_set_input_select_opts` | function | `src/page_view_internal.h:562` | `void pv_set_input_select_opts(pv_view *v, const char *select_opts);` |
| `pv_set_justify_self` | function | `src/page_view_internal.h:554` | `void pv_set_justify_self(pv_view *v, int justify_self);` |
| `pv_set_node_id` | function | `src/page_view_internal.h:548` | `void pv_set_node_id(pv_view *v, dom_node_id node_id);` |
| `pv_set_oof` | function | `src/page_view_internal.h:551` | `void pv_set_oof(pv_view *v, int oof);` |
| `pv_set_own_box` | function | `src/page_view_internal.h:550` | `void pv_set_own_box(pv_view *v, int box_id);` |
| `pv_set_replaced_valign` | function | `src/page_view_internal.h:553` | `void pv_set_replaced_valign(pv_view *v, const css_style *cs);` |
| `pv_set_row_span` | function | `src/page_view_internal.h:526` | `void pv_set_row_span(pv_view *v, int row_span);` |
| `pv_set_text_ext` | function | `src/page_view_internal.h:520` | `void pv_set_text_ext(pv_view *v, const pv_text_ext *e);` |
| `pv_set_text_style` | function | `src/page_view_internal.h:518` | `void pv_set_text_style(pv_view *v, int text_align, int font_scale, int font_abs, int line_scale, int text_decoration);` |
| `pv_set_ua_tag` | function | `src/page_view_internal.h:547` | `void pv_set_ua_tag(pv_view *v, int ua_tag);` |
| `pv_settle_weights` | function | `src/page_view_internal.h:522` | `void pv_settle_weights(pv_view *v);` |
| `pv_style_cache` | struct | `src/page_view_internal.h:326` | `` |
| `pv_style_cache_free` | function | `src/page_view_internal.h:622` | `void pv_style_cache_free(pv_style_cache *c);` |
| `pv_style_cache_init` | function | `src/page_view_internal.h:621` | `int pv_style_cache_init(pv_style_cache *c);` |
| `pv_style_cache_reserve` | function | `src/page_view_internal.h:623` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n);` |
| `pv_svg_append_root_attrs` | function | `src/page_view_internal.h:559` | `char *pv_svg_append_root_attrs(const char *markup, size_t len, const char *attrs, size_t *out_len);` |
| `pv_table_spacing` | function | `src/page_view_internal.h:631` | `int pv_table_spacing(const css_style *cs);` |
| `pv_text_ext_merge` | function | `src/page_view_internal.h:585` | `void pv_text_ext_merge(pv_text_ext *e, const css_style *cs);` |
| `pv_text_ext_reset` | function | `src/page_view_internal.h:584` | `void pv_text_ext_reset(pv_text_ext *e);` |
| `pv_var_node` | struct | `src/page_view_internal.h:297` | `` |
| `resolve_context` | function | `src/page_view_internal.h:684` | `void resolve_context(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, const char **href...` |
| `root_els_match` | function | `src/page_view_internal.h:715` | `int root_els_match(void *ctx, const css_sel *sel);` |
| `root_style_dup` | function | `src/page_view_internal.h:714` | `char *root_style_dup(const pv_root_els *roots);` |
| `round_font` | function | `src/page_view_internal.h:491` | `int round_font(double units);` |
| `srcset_best_url` | function | `src/page_view_internal.h:705` | `void srcset_best_url(const lxb_char_t *srcset, size_t len, int slot_width, const char **out, size_t *out_len);` |
| `srcset_first_url` | function | `src/page_view_internal.h:710` | `void srcset_first_url(const lxb_char_t *srcset, size_t len, const char **out, size_t *out_len);` |
| `srcset_slot_width` | function | `src/page_view_internal.h:708` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen, int viewport_w);` |
| `subtree_has_own_text` | function | `src/page_view_internal.h:678` | `int subtree_has_own_text(const lxb_dom_node_t *n, const lxb_dom_node_t *base, const css_sheet *sheet, pv_style_cache...` |
| `subtree_is_oof` | function | `src/page_view_internal.h:649` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet, pv_style_cache *cache);` |
| `svg_css_paint_attrs` | function | `src/page_view_internal.h:638` | `void svg_css_paint_attrs(lxb_dom_element_t *el, const css_sheet *sheet, pv_style_cache *cache, char *out, size_t cap);` |
| `table_cell_pos` | function | `src/page_view_internal.h:743` | `int table_cell_pos(pv_flow_reg *fr, const lxb_dom_node_t *table, const lxb_dom_node_t *cell, int *row, int *col);` |
| `table_columns` | function | `src/page_view_internal.h:749` | `int table_columns(const lxb_dom_node_t *table, const pv_flow_reg *fr);` |
| `text_node_is_blank` | function | `src/page_view_internal.h:576` | `int text_node_is_blank(const lxb_dom_node_t *c);` |
| `them` | function | `src/page_view_internal.h:211` | `* them (PV_BR_ATOM_SPACE);` |
| `ua_field_background` | function | `src/page_view_internal.h:590` | `void ua_field_background(pv_box_def *d, int frame_cleared, int ua_color);` |
| `pe_build_path` | function | `src/pdf_export.c:91` | `pe_status pe_build_path(const char *dir, const char *title, char *out, size_t outsz)` |
| `pe_build_path_ext` | function | `src/pdf_export.c:66` | `pe_status pe_build_path_ext(const char *dir, const char *title, const char *ext,                 ...` |
| `pe_paginate` | function | `src/pdf_export.c:95` | `size_t pe_paginate(const double *tops, const double *heights, size_t n,                    double...` |
| `pe_safe_basename` | function | `src/pdf_export.c:25` | `pe_status pe_safe_basename(const char *title, char *out, size_t outsz)` |
| `PT_LINE_CAP` | macro | `src/perf_trace.c:107` | `#define PT_LINE_CAP` |
| `cmp_u64` | function | `src/perf_trace.c:71` | `static int cmp_u64(const void *a, const void *b)` |
| `pt_count` | function | `src/perf_trace.c:35` | `size_t pt_count(const pt_trace *t, pt_stage stage)` |
| `pt_elapsed_us` | function | `src/perf_trace.c:21` | `uint64_t pt_elapsed_us(uint64_t start_us, uint64_t end_us)` |
| `pt_format` | function | `src/perf_trace.c:109` | `size_t pt_format(const pt_trace *t, char *buf, size_t cap)` |
| `pt_init` | function | `src/perf_trace.c:16` | `void pt_init(pt_trace *t)` |
| `pt_last_us` | function | `src/perf_trace.c:40` | `uint64_t pt_last_us(const pt_trace *t, pt_stage stage)` |
| `pt_max_us` | function | `src/perf_trace.c:60` | `uint64_t pt_max_us(const pt_trace *t, pt_stage stage)` |
| `pt_median_us` | function | `src/perf_trace.c:79` | `uint64_t pt_median_us(const pt_trace *t, pt_stage stage)` |
| `pt_min_us` | function | `src/perf_trace.c:49` | `uint64_t pt_min_us(const pt_trace *t, pt_stage stage)` |
| `pt_record` | function | `src/perf_trace.c:26` | `void pt_record(pt_trace *t, pt_stage stage, uint64_t elapsed_us)` |
| `pt_stage_name` | function | `src/perf_trace.c:89` | `const char *pt_stage_name(pt_stage stage)` |
| `find_popup` | function | `src/popup_link.c:14` | `static const pl_link_entry *find_popup(const pl_table *t, uint32_t popup)` |
| `find_token` | function | `src/popup_link.c:21` | `static const pl_link_entry *find_token(const pl_table *t, uint32_t opener, int token)` |
| `pl_gone` | function | `src/popup_link.c:65` | `size_t pl_gone(pl_table *t, uint32_t uid, pl_note *out, size_t cap)` |
| `pl_init` | function | `src/popup_link.c:10` | `void pl_init(pl_table *t)` |
| `pl_link` | function | `src/popup_link.c:28` | `int pl_link(pl_table *t, uint32_t opener_uid, uint32_t popup_uid, int token)` |
| `pl_opener_of` | function | `src/popup_link.c:42` | `int pl_opener_of(const pl_table *t, uint32_t popup_uid, uint32_t *opener_uid, int *token)` |
| `pl_popup_of` | function | `src/popup_link.c:50` | `uint32_t pl_popup_of(const pl_table *t, uint32_t opener_uid, int token)` |
| `pl_route` | function | `src/popup_link.c:55` | `int pl_route(const pl_table *t, uint32_t from_uid, int id, uint32_t *dest_uid, char *rel, size_t ...` |
| `PQS_SS_LEN` | macro | `src/pq_seal.c:17` | `#define PQS_SS_LEN` |
| `derive_key` | function | `src/pq_seal.c:81` | `static int derive_key(const uint8_t ss[PQS_SS_LEN], const uint8_t wrap[LS_KEY_LEN],              ...` |

Next: [SYMBOLS_p18.md](SYMBOLS_p18.md)
