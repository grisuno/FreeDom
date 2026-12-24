# Symbols (page 18 of 36)
Previous: [SYMBOLS_p17.md](SYMBOLS_p17.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `storage` | function | `src/ext_api.c:421` | `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` |
| `tab_arg` | function | `src/ext_api.c:1028` | `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)` |
| `tab_of` | function | `src/ext_api.c:82` | `static const xa_tabrec *tab_of(const xa_tabrec *v, size_t n, uint32_t id)` |
| `tab_passes` | function | `src/ext_api.c:1001` | `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)` |
| `tab_same` | function | `src/ext_api.c:1175` | `static int tab_same(const xa_tabrec *a, const xa_tab *b)` |
| `tab_url` | function | `src/ext_api.c:1040` | `static int tab_url(const char *u, size_t n, char **out)` |
| `tab_visible` | function | `src/ext_api.c:974` | `static int tab_visible(const xa_ext *x, const xa_tabrec *t)` |
| `tabs` | function | `src/ext_api.c:1093` | `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...` |
| `tabs_free` | function | `src/ext_api.c:87` | `static void tabs_free(xa_tablist *l)` |
| `version_ok` | function | `src/ext_api.c:196` | `static int version_ok(const char *v, size_t n)` |
| `wanted` | function | `src/ext_api.c:817` | `static int wanted(const jsl_doc *d, int filter, const char *id)` |
| `web_navigation` | function | `src/ext_api.c:1374` | `static int web_navigation(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d,...` |
| `xa_action_clicked` | function | `src/ext_api.c:1345` | `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len)` |
| `xa_action_view` | function | `src/ext_api.c:1464` | `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out)` |
| `xa_add_ext` | function | `src/ext_api.c:204` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)` |
| `xa_area` | struct | `src/ext_api.c:20` | `` |
| `xa_call` | function | `src/ext_api.c:1503` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)` |
| `xa_cs` | struct | `src/ext_api.c:23` | `` |
| `xa_ext` | struct | `src/ext_api.c:39` | `` |
| `xa_framerec` | struct | `src/ext_api.c:58` | `` |
| `xa_free` | function | `src/ext_api.c:181` | `void xa_free(xa_state *s)` |
| `xa_grant_active_tab` | function | `src/ext_api.c:1398` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)` |
| `xa_inject_message` | function | `src/ext_api.c:1591` | `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char...` |
| `xa_kv` | struct | `src/ext_api.c:19` | `` |
| `xa_may_inject` | function | `src/ext_api.c:845` | `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid)` |
| `xa_menu_clicked` | function | `src/ext_api.c:1482` | `char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, i...` |
| `xa_menu_rows` | function | `src/ext_api.c:1478` | `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap)` |
| `xa_net_state` | function | `src/ext_api.c:1634` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...` |
| `xa_new` | function | `src/ext_api.c:179` | `xa_state *xa_new(void)` |
| `xa_result_free` | function | `src/ext_api.c:1610` | `void xa_result_free(xa_result *r)` |
| `xa_rule` | struct | `src/ext_api.c:36` | `` |
| `xa_rules` | struct | `src/ext_api.c:37` | `` |
| `xa_scripts_manifest` | function | `src/ext_api.c:1621` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_set_caller` | function | `src/ext_api.c:1418` | `void xa_set_caller(xa_state *s, uint32_t tab)` |
| `xa_set_next_tab` | function | `src/ext_api.c:1414` | `void xa_set_next_tab(xa_state *s, uint32_t id)` |
| `xa_set_tabs` | function | `src/ext_api.c:1186` | `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)` |
| `xa_sl` | struct | `src/ext_api.c:21` | `` |
| `xa_state` | struct | `src/ext_api.c:70` | `` |
| `xa_storage_dump` | function | `src/ext_api.c:1681` | `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_storage_restore` | function | `src/ext_api.c:1721` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)` |
| `xa_tab_events` | function | `src/ext_api.c:1312` | `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len)` |
| `xa_tablist` | struct | `src/ext_api.c:68` | `` |
| `xa_tabrec` | struct | `src/ext_api.c:59` | `` |
| `xa_wire` | function | `src/ext_api.c:1546` | `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,    ...` |
| `_GNU_SOURCE` | macro | `src/ext_host.c:6` | `#define _GNU_SOURCE` |
| `answered_locked` | function | `src/ext_host.c:441` | `static wr_verdict answered_locked(xh_host *h, xh_wait *w, uint64_t dl)` |
| `ask_locked` | function | `src/ext_host.c:463` | `static wr_verdict ask_locked(xh_host *h, wr_event ev, const wr_request *r, unsigned wait_ms, char...` |
| `emit_locked` | function | `src/ext_host.c:92` | `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `filter_locked` | function | `src/ext_host.c:482` | `static int filter_locked(xh_host *h, const wr_request *r, unsigned wait_ms, uint8_t **body, size_...` |
| `filter_none` | function | `src/ext_host.c:456` | `static void filter_none(xh_host *h, uint64_t id)` |
| `gate_in` | function | `src/ext_host.c:561` | `static xh_group *gate_in(xh_gate *t)` |
| `gate_out` | function | `src/ext_host.c:569` | `static void gate_out(xh_gate *t)` |
| `group_stopping` | function | `src/ext_host.c:219` | `static int group_stopping(void *g)` |
| `host_main` | function | `src/ext_host.c:256` | `static void *host_main(void *arg)` |
| `host_of` | function | `src/ext_host.c:397` | `static xh_host *host_of(const xh_group *g, uint16_t ext)` |
| `id` | type_alias | `src/ext_host.c:52` | `typedef struct xh_wait { uint64_t id;` |
| `now_ms` | function | `src/ext_host.c:85` | `static uint64_t now_ms(void)` |
| `package_path` | function | `src/ext_host.c:191` | `static int package_path(const char *doc, const char *ref, char *out, size_t cap)` |
| `piece_add` | function | `src/ext_host.c:117` | `static int piece_add(xh_wait *w, const char *b64, size_t n)` |
| `post_locked` | function | `src/ext_host.c:412` | `static int post_locked(xh_host *h, const char *data, size_t len)` |
| `serve_background` | function | `src/ext_host.c:230` | `static int serve_background(void *ctx, const char *method, const char *url, const char *body, siz...` |
| `wait_answer` | function | `src/ext_host.c:433` | `static int wait_answer(xh_group *g, uint64_t dl)` |
| `wait_of` | function | `src/ext_host.c:110` | `static xh_wait *wait_of(xh_group *g, uint64_t id, uint16_t ext)` |
| `web_request_locked` | function | `src/ext_host.c:134` | `static int web_request_locked(xh_group *g, uint16_t ext, const char *d, size_t len)` |
| `xh_filter_body` | function | `src/ext_host.c:503` | `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **b...` |
| `xh_gate_filter` | function | `src/ext_host.c:586` | `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **bo...` |
| `xh_gate_request` | function | `src/ext_host.c:575` | `wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...` |
| `xh_gate_set` | function | `src/ext_host.c:544` | `void xh_gate_set(xh_gate *t, xh_group *g)` |
| `xh_group` | struct | `src/ext_host.c:68` | `` |
| `xh_group_fd` | function | `src/ext_host.c:395` | `int xh_group_fd(const xh_group *g)` |
| `xh_group_free` | function | `src/ext_host.c:609` | `void xh_group_free(xh_group *g)` |
| `xh_group_has` | function | `src/ext_host.c:403` | `int xh_group_has(const xh_group *g, uint16_t ext)` |
| `xh_group_post` | function | `src/ext_host.c:423` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)` |
| `xh_group_start` | function | `src/ext_host.c:343` | `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose)` |
| `xh_group_take` | function | `src/ext_host.c:594` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)` |
| `xh_host` | struct | `src/ext_host.c:31` | `` |
| `xh_msg` | struct | `src/ext_host.c:29` | `` |
| `xh_wait` | struct | `src/ext_host.c:52` | `` |
| `xh_web_request` | function | `src/ext_host.c:515` | `wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...` |
| `call` | type_alias | `src/ext_inject.c:20` | `typedef struct xj_slot { uint64_t id, call;` |
| `finish` | function | `src/ext_inject.c:95` | `static int finish(xj_slot *s, xj_done *out)` |
| `frame` | type_alias | `src/ext_inject.c:13` | `typedef struct xj_target { uint32_t uid, frame;` |
| `json_ok` | function | `src/ext_inject.c:133` | `static int json_ok(const char *j, size_t n, int must_string)` |
| `put_text` | function | `src/ext_inject.c:140` | `static int put_text(xj_target *t, int st, const char *j, size_t n)` |
| `slot_clear` | function | `src/ext_inject.c:36` | `static void slot_clear(xj_slot *s)` |
| `xj_answer` | function | `src/ext_inject.c:149` | `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen...` |
| `xj_bg_gone` | function | `src/ext_inject.c:187` | `void xj_bg_gone(xj_table *t, uint16_t ext)` |
| `xj_done_free` | function | `src/ext_inject.c:47` | `void xj_done_free(xj_done *d)` |
| `xj_free` | function | `src/ext_inject.c:41` | `void xj_free(xj_table *t)` |
| `xj_gone` | function | `src/ext_inject.c:172` | `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap)` |
| `xj_live` | function | `src/ext_inject.c:53` | `size_t xj_live(const xj_table *t)` |
| `xj_new` | function | `src/ext_inject.c:34` | `xj_table *xj_new(void)` |
| `xj_open` | function | `src/ext_inject.c:59` | `uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids,...` |
| `xj_parse` | function | `src/ext_inject.c:79` | `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen)` |
| `xj_slot` | struct | `src/ext_inject.c:21` | `` |
| `xj_table` | struct | `src/ext_inject.c:29` | `` |
| `xj_target` | struct | `src/ext_inject.c:14` | `` |
| `_POSIX_C_SOURCE` | macro | `src/ext_install.c:7` | `#define _POSIX_C_SOURCE` |
| `copy_clean` | function | `src/ext_install.c:69` | `static void copy_clean(char *dst, size_t cap, const char *src)` |
| `essence_is` | function | `src/ext_install.c:26` | `static int essence_is(const char *ct, const char *want)` |
| `ieq_n` | function | `src/ext_install.c:19` | `static int ieq_n(const char *a, const char *b, size_t n)` |
| `messages_of` | function | `src/ext_install.c:140` | `static char *messages_of(const zr_archive *z, const jsl_doc *d, size_t *len)` |
| `perms_add` | function | `src/ext_install.c:94` | `static int perms_add(char *out, size_t cap, size_t *n, const char *s, size_t len)` |
| `perms_array` | function | `src/ext_install.c:115` | `static int perms_array(const jsl_doc *d, int arr, char *out, size_t cap, size_t *n)` |
| `perms_has` | function | `src/ext_install.c:82` | `static int perms_has(const char *out, const char *s, size_t len)` |
| `perms_of` | function | `src/ext_install.c:126` | `static void perms_of(const jsl_doc *d, char *out, size_t cap)` |
| `stem_char` | function | `src/ext_install.c:43` | `static int stem_char(unsigned char c)` |
| `xi_check` | function | `src/ext_install.c:175` | `xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)` |
| `xi_offer` | function | `src/ext_install.c:33` | `int xi_offer(const char *url, const char *content_type)` |
| `xi_status_text` | function | `src/ext_install.c:163` | `const char *xi_status_text(xi_status st)` |
| `xi_stem` | function | `src/ext_install.c:50` | `int xi_stem(const char *src, char *out, size_t cap)` |
| `add_level` | function | `src/ext_menu.c:299` | `static void add_level(walk *w, const char *parent, unsigned depth)` |
| `any_match` | function | `src/ext_menu.c:258` | `static int any_match(const xu_list *l, const char *url)` |
| `copy_list` | function | `src/ext_menu.c:202` | `static int copy_list(const xu_list *a, xu_list *b)` |
| `depth_of` | function | `src/ext_menu.c:388` | `static size_t depth_of(const xu_menu *m, const xu_item *t)` |
| `dump_item` | function | `src/ext_menu.c:394` | `static void dump_item(xb *b, const xu_item *t)` |
| `dup_n` | function | `src/ext_menu.c:32` | `static char *dup_n(const char *s, size_t n)` |
| `fill` | function | `src/ext_menu.c:114` | `static const char *fill(const xu_menu *m, xu_item *t, const jsl_doc *d, int props)` |
| `find` | function | `src/ext_menu.c:69` | `static size_t find(const xu_menu *m, const char *id)` |
| `given` | function | `src/ext_menu.c:101` | `static int given(const jsl_doc *d, int node)` |
| `id_of` | function | `src/ext_menu.c:76` | `static char *id_of(const jsl_doc *d, int node)` |
| `is_group` | function | `src/ext_menu.c:338` | `static int is_group(const xu_menu *m, const xu_item *t, const xu_ctx *c)` |
| `item_free` | function | `src/ext_menu.c:45` | `static void item_free(xu_item *t)` |
| `label_of` | function | `src/ext_menu.c:279` | `static void label_of(const char *title, const char *sel, char *out, size_t cap)` |
| `list_free` | function | `src/ext_menu.c:39` | `static void list_free(xu_list *l)` |
| `patterns` | function | `src/ext_menu.c:86` | `static int patterns(const jsl_doc *d, int node, xu_list *out)` |
| `put_list` | function | `src/ext_menu.c:376` | `static void put_list(xb *b, const char *key, const xu_list *l)` |
| `put_text` | function | `src/ext_menu.c:330` | `static void put_text(xb *b, const char *key, const char *s)` |
| `same_parent` | function | `src/ext_menu.c:168` | `static int same_parent(const xu_item *a, const xu_item *b)` |
| `shows` | function | `src/ext_menu.c:265` | `static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth)` |
| `truth` | function | `src/ext_menu.c:105` | `static int truth(const jsl_doc *d, int node, int *out)` |
| `uncheck_group` | function | `src/ext_menu.c:174` | `static void uncheck_group(xu_menu *m, size_t at)` |
| `walk` | struct | `src/ext_menu.c:297` | `` |
| `xu_clear` | function | `src/ext_menu.c:56` | `void xu_clear(xu_menu *m)` |
| `xu_click` | function | `src/ext_menu.c:346` | `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c)` |
| `xu_create` | function | `src/ext_menu.c:183` | `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why)` |
| `xu_dump` | function | `src/ext_menu.c:416` | `char *xu_dump(const xu_menu *m)` |
| `xu_free` | function | `src/ext_menu.c:62` | `void xu_free(xu_menu *m)` |
| `xu_item` | struct | `src/ext_menu.c:12` | `` |
| `xu_list` | struct | `src/ext_menu.c:10` | `` |
| `xu_menu` | struct | `src/ext_menu.c:21` | `` |
| `xu_new` | function | `src/ext_menu.c:54` | `xu_menu *xu_new(void)` |
| `xu_remove` | function | `src/ext_menu.c:231` | `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why)` |
| `xu_restore` | function | `src/ext_menu.c:428` | `xu_menu *xu_restore(const char *json, size_t len)` |
| `xu_rows` | function | `src/ext_menu.c:323` | `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap)` |
| `xu_update` | function | `src/ext_menu.c:210` | `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why)` |
| `XM_URL_JSON` | macro | `src/ext_msg.c:196` | `#define XM_URL_JSON` |
| `deliver` | function | `src/ext_msg.c:159` | `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n, ...` |
| `drop_where` | function | `src/ext_msg.c:85` | `static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap)` |
| `free_port` | function | `src/ext_msg.c:135` | `static xm_port *free_port(xm_router *x)` |
| `json_str` | function | `src/ext_msg.c:178` | `static size_t json_str(const char *s, char *out, size_t cap)` |
| `kind_ok` | function | `src/ext_msg.c:11` | `static int kind_ok(char k)` |
| `port_of_bg` | function | `src/ext_msg.c:129` | `static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key)` |
| `port_of_window` | function | `src/ext_msg.c:123` | `static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local)` |
| `sender_json` | function | `src/ext_msg.c:199` | `static size_t sender_json(const xm_sender *s, char *out, size_t cap)` |
| `tab_prefix` | function | `src/ext_msg.c:141` | `static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest)` |
| `xm_bg_gone` | function | `src/ext_msg.c:112` | `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)` |
| `xm_close` | function | `src/ext_msg.c:72` | `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)` |
| `xm_delivery_free` | function | `src/ext_msg.c:306` | `void xm_delivery_free(xm_delivery *d)` |
| `xm_format` | function | `src/ext_msg.c:36` | `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)` |
| `xm_from_bg` | function | `src/ext_msg.c:255` | `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)` |
| `xm_from_window` | function | `src/ext_msg.c:212` | `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,    ...` |
| `xm_gone` | function | `src/ext_msg.c:107` | `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)` |
| `xm_init` | function | `src/ext_msg.c:47` | `void xm_init(xm_router *x)` |
| `xm_live` | function | `src/ext_msg.c:150` | `size_t xm_live(const xm_router *x)` |
| `xm_notice` | function | `src/ext_msg.c:297` | `int xm_notice(const xm_req *q, xm_delivery *out)` |
| `xm_open` | function | `src/ext_msg.c:51` | `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,   ...` |
| `xm_parse` | function | `src/ext_msg.c:13` | `int xm_parse(const char *d, size_t len, xm_parsed *out)` |
| `xm_ports_live` | function | `src/ext_msg.c:116` | `size_t xm_ports_live(const xm_router *x)` |
| `path_of` | function | `src/ext_persist.c:33` | `static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_...` |
| `xp_file_name` | function | `src/ext_persist.c:16` | `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])` |
| `xp_free` | function | `src/ext_persist.c:66` | `void xp_free(uint8_t *buf, size_t len)` |
| `xp_load` | function | `src/ext_persist.c:43` | `xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,    ...` |
| `xp_save` | function | `src/ext_persist.c:59` | `xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,    ...` |
| `BAR_H` | macro | `src/ext_prompt.c:20` | `#define BAR_H` |
| `BTN_GAP` | macro | `src/ext_prompt.c:19` | `#define BTN_GAP` |
| `BTN_H` | macro | `src/ext_prompt.c:17` | `#define BTN_H` |
| `BTN_W` | macro | `src/ext_prompt.c:18` | `#define BTN_W` |
| `BULLET_W` | macro | `src/ext_prompt.c:16` | `#define BULLET_W` |
| `GAP` | macro | `src/ext_prompt.c:12` | `#define GAP` |
| `LINE_H` | macro | `src/ext_prompt.c:14` | `#define LINE_H` |
| `MARGIN` | macro | `src/ext_prompt.c:11` | `#define MARGIN` |
| `MAX_PERMS` | macro | `src/ext_prompt.c:22` | `#define MAX_PERMS` |
| `MAX_SIZE` | macro | `src/ext_prompt.c:21` | `#define MAX_SIZE` |
| `PAD` | macro | `src/ext_prompt.c:10` | `#define PAD` |
| `ROW_GAP` | macro | `src/ext_prompt.c:15` | `#define ROW_GAP` |
| `SITE_DATA` | macro | `src/ext_prompt.c:52` | `#define SITE_DATA` |
| `TITLE_H` | macro | `src/ext_prompt.c:13` | `#define TITLE_H` |
| `bidi_mark` | function | `src/ext_prompt.c:67` | `static int bidi_mark(const unsigned char *p, size_t left)` |
| `build` | struct | `src/ext_prompt.c:144` | `` |
| `button` | function | `src/ext_prompt.c:280` | `static void button(xpr_panel *o, xpr_act a, const char *label, int primary)` |
| `clampd` | function | `src/ext_prompt.c:275` | `static double clampd(double v, double lo, double hi)` |
| `clean` | function | `src/ext_prompt.c:86` | `static void clean(const char *s, char *out, size_t cap)` |
| `fit` | function | `src/ext_prompt.c:166` | `static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w)` |
| `host_byte` | function | `src/ext_prompt.c:106` | `static int host_byte(unsigned char c)` |
| `host_text` | function | `src/ext_prompt.c:111` | `static size_t host_text(const char *p, size_t n, char *out, size_t cap)` |
| `inside` | function | `src/ext_prompt.c:352` | `static int inside(chl_rect r, double x, double y)` |
| `line` | function | `src/ext_prompt.c:151` | `static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent)` |
| `must` | function | `src/ext_prompt.c:206` | `static int must(build *b, const char *s)` |
| `permissions` | function | `src/ext_prompt.c:216` | `static int permissions(build *b, const char *perms)` |
| `put` | function | `src/ext_prompt.c:55` | `static size_t put(char *out, size_t cap, const char *s, size_t n)` |
| `text` | function | `src/ext_prompt.c:184` | `static int text(build *b, xpr_font f, const char *s, int bullet)` |
| `whole_char` | function | `src/ext_prompt.c:76` | `static size_t whole_char(const char *s, size_t left)` |
| `xpr_armed` | function | `src/ext_prompt.c:363` | `int xpr_armed(uint64_t shown_ms, uint64_t now_ms)` |
| `xpr_build` | function | `src/ext_prompt.c:284` | `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,         ...` |
| `xpr_hit` | function | `src/ext_prompt.c:356` | `int xpr_hit(const xpr_panel *p, double x, double y)` |
| `xpr_permission_text` | function | `src/ext_prompt.c:131` | `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)` |
| `dup_n` | function | `src/fb_cmdline.c:10` | `static char *dup_n(const char *s, size_t n)` |
| `fbc_complete_pick` | function | `src/fb_cmdline.c:118` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,                     ...` |
| `fbc_complete_split` | function | `src/fb_cmdline.c:74` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)` |
| `fbc_filter_label` | function | `src/fb_cmdline.c:173` | `const char *fbc_filter_label(int filter)` |
| `fbc_filter_next` | function | `src/fb_cmdline.c:168` | `int fbc_filter_next(int filter)` |
| `fbc_filter_passes` | function | `src/fb_cmdline.c:159` | `int fbc_filter_passes(int filter, int level)` |
| `fbc_history_free` | function | `src/fb_cmdline.c:23` | `void fbc_history_free(fbc_history *h)` |
| `fbc_history_init` | function | `src/fb_cmdline.c:19` | `void fbc_history_init(fbc_history *h)` |
| `fbc_history_next` | function | `src/fb_cmdline.c:63` | `const char *fbc_history_next(fbc_history *h)` |
| `fbc_history_prev` | function | `src/fb_cmdline.c:53` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)` |
| `fbc_history_push` | function | `src/fb_cmdline.c:32` | `int fbc_history_push(fbc_history *h, const char *text, size_t len)` |
| `fbc_names_expr` | function | `src/fb_cmdline.c:95` | `size_t fbc_names_expr(const char *base, char *out, size_t cap)` |
| `path_char` | function | `src/fb_cmdline.c:70` | `static int path_char(char c)` |
| `fbp_expr` | function | `src/fb_panes.c:186` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)` |
| `fbp_is_pane` | function | `src/fb_panes.c:155` | `int fbp_is_pane(int tab)` |
| `fbp_js_quote` | function | `src/fb_panes.c:157` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)` |
| `fbp_tab_at` | function | `src/fb_panes.c:145` | `int fbp_tab_at(double px, double cell_w, double pad_cells)` |
| `fbp_tab_from_name` | function | `src/fb_panes.c:123` | `int fbp_tab_from_name(const char *name)` |
| `fbp_tab_label` | function | `src/fb_panes.c:112` | `const char *fbp_tab_label(int tab)` |
| `fbp_tab_span` | function | `src/fb_panes.c:136` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)` |
| `fbp_tab_wrap` | function | `src/fb_panes.c:130` | `int fbp_tab_wrap(int tab, int dir)` |
| `ieq` | function | `src/fb_panes.c:114` | `static int ieq(const char *a, const char *b)` |
| `tab_ok` | function | `src/fb_panes.c:110` | `static int tab_ok(int tab)` |
| `_GNU_SOURCE` | macro | `src/file_grant.c:2` | `#define _GNU_SOURCE` |
| `clear_locked` | function | `src/file_grant.c:40` | `static void clear_locked(fg_set *s)` |
| `fg_add` | function | `src/file_grant.c:89` | `size_t fg_add(fg_set *s, const char *path, char *out, size_t cap)` |
| `fg_clear` | function | `src/file_grant.c:47` | `void fg_clear(fg_set *s)` |
| `fg_file` | struct | `src/file_grant.c:19` | `` |
| `fg_free` | function | `src/file_grant.c:54` | `void fg_free(fg_set *s)` |
| `fg_new` | function | `src/file_grant.c:34` | `fg_set *fg_new(void)` |
| `fg_read` | function | `src/file_grant.c:124` | `int fg_read(fg_set *s, const char *url, char **out, size_t *len)` |
| `fg_set` | struct | `src/file_grant.c:28` | `` |
| `new_token` | function | `src/file_grant.c:61` | `static int new_token(char out[FG_TOKEN_HEX + 1])` |
| `number` | function | `src/file_grant.c:110` | `static int number(const char **p, char end, uint64_t *v)` |
| `push` | function | `src/file_grant.c:76` | `static int push(fg_set *s, const fg_file *f)` |
| `token` | type_alias | `src/file_grant.c:18` | `typedef struct fg_file { char token[FG_TOKEN_HEX + 1];` |
| `BTN_H` | macro | `src/file_picker.c:23` | `#define BTN_H` |
| `BTN_W` | macro | `src/file_picker.c:22` | `#define BTN_W` |
| `FOOT_H` | macro | `src/file_picker.c:21` | `#define FOOT_H` |
| `GAP` | macro | `src/file_picker.c:20` | `#define GAP` |
| `MARGIN` | macro | `src/file_picker.c:15` | `#define MARGIN` |
| `MIN_ROWS` | macro | `src/file_picker.c:25` | `#define MIN_ROWS` |
| `MIN_W` | macro | `src/file_picker.c:24` | `#define MIN_W` |
| `PAD` | macro | `src/file_picker.c:16` | `#define PAD` |
| `PANEL_H` | macro | `src/file_picker.c:14` | `#define PANEL_H` |
| `PANEL_W` | macro | `src/file_picker.c:13` | `#define PANEL_W` |
| `PATH_H` | macro | `src/file_picker.c:18` | `#define PATH_H` |
| `PLACES_W` | macro | `src/file_picker.c:19` | `#define PLACES_W` |
| `TITLE_H` | macro | `src/file_picker.c:17` | `#define TITLE_H` |
| `blank` | function | `src/file_picker.c:61` | `static int blank(char c)` |
| `decode` | function | `src/file_picker.c:147` | `static long decode(const char *s, size_t n)` |
| `digit` | function | `src/file_picker.c:91` | `static int digit(char c)` |
| `fpk_accepts` | function | `src/file_picker.c:75` | `int fpk_accepts(const char *accept, const char *name)` |
| `fpk_build` | function | `src/file_picker.c:195` | `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l)` |
| `fpk_cmp` | function | `src/file_picker.c:114` | `int fpk_cmp(const fpk_entry *a, const fpk_entry *b)` |
| `fpk_hit` | function | `src/file_picker.c:225` | `fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index)` |
| `fpk_join` | function | `src/file_picker.c:120` | `int fpk_join(const char *dir, const char *name, char *out, size_t cap)` |
| `fpk_label` | function | `src/file_picker.c:162` | `size_t fpk_label(const char *name, char *out, size_t cap)` |
| `fpk_mime` | function | `src/file_picker.c:36` | `const char *fpk_mime(const char *name)` |
| `fpk_parent` | function | `src/file_picker.c:132` | `int fpk_parent(const char *path, char *out, size_t cap)` |
| `fpk_scroll` | function | `src/file_picker.c:245` | `size_t fpk_scroll(const fpk_layout *l, size_t first, long row)` |
| `fpk_size_text` | function | `src/file_picker.c:183` | `void fpk_size_text(uint64_t bytes, char *out, size_t cap)` |
| `fpk_type` | function | `src/file_picker.c:256` | `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len)` |
| `in_rect` | function | `src/file_picker.c:221` | `static int in_rect(const chl_rect *r, double x, double y)` |
| `low` | function | `src/file_picker.c:92` | `static int low(char c)` |
| `natural` | function | `src/file_picker.c:94` | `static int natural(const char *a, const char *b)` |
| `token_ok` | function | `src/file_picker.c:63` | `static int token_ok(const char *t, size_t n, const char *name)` |
| `unshowable` | function | `src/file_picker.c:157` | `static int unshowable(long c)` |
| `FT_INVALID` | macro | `src/find_text.c:4` | `#define FT_INVALID` |
| `decode` | function | `src/find_text.c:40` | `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` |
| `ft_compile` | function | `src/find_text.c:59` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)` |
| `ft_fold` | function | `src/find_text.c:13` | `uint32_t ft_fold(uint32_t cp)` |
| `ft_search` | function | `src/find_text.c:127` | `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,              ...` |
| `ft_spans` | function | `src/find_text.c:158` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,                 f...` |
| `ft_step` | function | `src/find_text.c:180` | `long ft_step(long cur, size_t n, int dir)` |
| `is_ws` | function | `src/find_text.c:33` | `static int is_ws(uint32_t cp)` |
| `match_at` | function | `src/find_text.c:100` | `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,         ...` |
| `peek` | function | `src/find_text.c:92` | `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` |
| `piece_len` | function | `src/find_text.c:78` | `static size_t piece_len(const ft_piece *p)` |
| `settle` | function | `src/find_text.c:81` | `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` |
| `attr_of` | function | `src/flat_tree.c:49` | `static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len)` |
| `collect_slots` | function | `src/flat_tree.c:69` | `static int collect_slots(ft_moves *r, lxb_dom_node_t *host)` |
| `ft_move` | struct | `src/flat_tree.c:9` | `` |
| `ft_moves` | struct | `src/flat_tree.c:13` | `` |
| `ft_project` | function | `src/flat_tree.c:109` | `ft_moves *ft_project(lxb_dom_node_t *root)` |
| `ft_restore` | function | `src/flat_tree.c:124` | `void ft_restore(ft_moves *r)` |
| `grow` | function | `src/flat_tree.c:26` | `static int grow(void **p, size_t *cap, size_t need, size_t item)` |
| `is_slot` | function | `src/flat_tree.c:45` | `static int is_slot(const lxb_dom_node_t *n)` |
| `move_node` | function | `src/flat_tree.c:37` | `static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to)` |
| `project_host` | function | `src/flat_tree.c:84` | `static int project_host(ft_moves *r, lxb_dom_node_t *host)` |
| `slot_named` | function | `src/flat_tree.c:60` | `static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl)` |
| `walk_next` | function | `src/flat_tree.c:20` | `static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend)` |
| `FX_EPS` | macro | `src/flex_layout.c:17` | `#define FX_EPS` |
| `FX_MAX_ITEMS` | function | `src/flex_layout.c:5` | `* bounded by FX_MAX_ITEMS (no VLAs). The flex algorithm follows the CSS single-line * model (9.7): grow distributes...` |
| `area_token_is_null_cell` | function | `src/flex_layout.c:434` | `static int area_token_is_null_cell(const char *tok, size_t len)` |
| `float_pack_impl` | function | `src/flex_layout.c:557` | `static fx_status float_pack_impl(const double *width, const int *side, size_t n,                 ...` |
| `fx_abspos_static` | function | `src/flex_layout.c:1064` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,               ...` |
| `fx_auto_margins` | function | `src/flex_layout.c:708` | `fx_status fx_auto_margins(fx_result *res, size_t n, const unsigned char *auto_l,                 ...` |
| `fx_auto_min_size` | function | `src/flex_layout.c:731` | `double fx_auto_min_size(double min_content, double basis, double author_min,                     ...` |
| `fx_autofill_count` | function | `src/flex_layout.c:154` | `size_t fx_autofill_count(double avail, double gap, double minw)` |
| `fx_col_free_split` | function | `src/flex_layout.c:1034` | `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,         ...` |
| `fx_column_place` | function | `src/flex_layout.c:829` | `fx_status fx_column_place(const double *h, const double *grow, size_t n, double gap,             ...` |
| `fx_column_place_m` | function | `src/flex_layout.c:836` | `fx_status fx_column_place_m(const double *h, const double *grow, const int *mauto,               ...` |
| `fx_cross_offset` | function | `src/flex_layout.c:897` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r)` |
| `fx_flex_line` | function | `src/flex_layout.c:89` | `fx_status fx_flex_line(const fx_item *items, size_t n, double avail, double gap,                 ...` |
| `fx_float_insets` | function | `src/flex_layout.c:602` | `fx_status fx_float_insets(const fx_float_rect *r, size_t n, double y, double h,                  ...` |
| `fx_float_pack` | function | `src/flex_layout.c:642` | `fx_status fx_float_pack(const double *width, const int *side, size_t n,                         d...` |
| `fx_float_pack_mq` | function | `src/flex_layout.c:664` | `fx_status fx_float_pack_mq(const double *width, const int *side,                            const...` |
| `fx_float_pack_wrap` | function | `src/flex_layout.c:647` | `fx_status fx_float_pack_wrap(const double *width, const int *side, size_t n,                     ...` |
| `fx_grid_area_hash` | function | `src/flex_layout.c:410` | `unsigned fx_grid_area_hash(const char *name)` |
| `fx_grid_area_rect` | function | `src/flex_layout.c:515` | `fx_status fx_grid_area_rect(const fx_area_map *m, unsigned name,                             int ...` |
| `fx_grid_areas_parse` | function | `src/flex_layout.c:440` | `fx_status fx_grid_areas_parse(const char *tmpl, fx_area_map *out)` |
| `fx_grid_cell` | function | `src/flex_layout.c:696` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col)` |
| `fx_grid_column_count` | function | `src/flex_layout.c:143` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items)` |
| `fx_grid_columns` | function | `src/flex_layout.c:138` | `fx_status fx_grid_columns(double avail, size_t ncols, double gap,                           doubl...` |
| `fx_grid_columns_minmax` | function | `src/flex_layout.c:198` | `fx_status fx_grid_columns_minmax(double avail, size_t ncols, double gap,                         ...` |
| `fx_grid_columns_weighted` | function | `src/flex_layout.c:164` | `fx_status fx_grid_columns_weighted(double avail, size_t ncols, double gap,                       ...` |
| `fx_grid_line_parse` | function | `src/flex_layout.c:972` | `int fx_grid_line_parse(const char *v, int *start, int *end)` |
| `fx_grid_line_resolve` | function | `src/flex_layout.c:992` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)` |
| `fx_grid_line_side` | function | `src/flex_layout.c:964` | `int fx_grid_line_side(const char *s, int *out)` |
| `fx_grid_place_span` | function | `src/flex_layout.c:268` | `fx_status fx_grid_place_span(size_t nitems, size_t ncols, const int *span,                       ...` |
| `fx_hypothetical` | function | `src/flex_layout.c:24` | `double fx_hypothetical(double basis, double min, double max)` |
| `fx_justify_name` | function | `src/flex_layout.c:816` | `const char *fx_justify_name(fx_justify j)` |
| `fx_multicol_balance` | function | `src/flex_layout.c:785` | `fx_status fx_multicol_balance(const double *heights, size_t n, int ncol,                         ...` |
| `fx_multicol_used` | function | `src/flex_layout.c:748` | `fx_status fx_multicol_used(double avail_w, int column_count, double column_width,                ...` |
| `gl_int` | function | `src/flex_layout.c:926` | `static int gl_int(const char *p, const char *end, long cap, long *out)` |
| `gl_is_line` | function | `src/flex_layout.c:990` | `static int gl_is_line(int v)` |
| `gl_is_span` | function | `src/flex_layout.c:989` | `static int gl_is_span(int v)` |
| `gl_kw` | function | `src/flex_layout.c:916` | `static int gl_kw(const char *p, const char *end, const char *kw)` |
| `gl_lower` | function | `src/flex_layout.c:913` | `static int gl_lower(char c)` |
| `gl_side_range` | function | `src/flex_layout.c:941` | `static int gl_side_range(const char *p, const char *end, int *out)` |
| `gl_ws` | function | `src/flex_layout.c:909` | `static int gl_ws(char c)` |
| `nn` | function | `src/flex_layout.c:20` | `static double nn(double v)` |
| `resolve_flexible` | function | `src/flex_layout.c:33` | `static void resolve_flexible(const fx_item *items, size_t n, double inner, fx_result *out)` |
| `TFHD_BASE_OFFSET` | macro | `src/fmp4.c:15` | `#define TFHD_BASE_OFFSET` |
| `TFHD_DESC_INDEX` | macro | `src/fmp4.c:16` | `#define TFHD_DESC_INDEX` |
| `TFHD_DURATION` | macro | `src/fmp4.c:17` | `#define TFHD_DURATION` |
| `TRUN_CTS` | macro | `src/fmp4.c:14` | `#define TRUN_CTS` |
| `TRUN_DATA_OFFSET` | macro | `src/fmp4.c:9` | `#define TRUN_DATA_OFFSET` |
| `TRUN_DURATION` | macro | `src/fmp4.c:11` | `#define TRUN_DURATION` |
| `TRUN_FIRST_FLAGS` | macro | `src/fmp4.c:10` | `#define TRUN_FIRST_FLAGS` |
| `TRUN_FLAGS` | macro | `src/fmp4.c:13` | `#define TRUN_FLAGS` |
| `TRUN_SIZE` | macro | `src/fmp4.c:12` | `#define TRUN_SIZE` |
| `US_PER_S` | macro | `src/fmp4.c:8` | `#define US_PER_S` |
| `add_ok` | function | `src/fmp4.c:151` | `static int add_ok(int64_t a, int64_t b, int64_t *out)` |
| `be32` | function | `src/fmp4.c:19` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/fmp4.c:22` | `static uint64_t be64(const uint8_t *p)` |
| `box` | struct | `src/fmp4.c:25` | `` |
| `box_at` | function | `src/fmp4.c:29` | `static int box_at(const uint8_t *p, size_t n, box *b)` |
| `boxes` | type_alias | `src/fmp4.c:56` | `typedef struct walk { int boxes;` |
| `elst` | function | `src/fmp4.c:92` | `static void elst(f4_track *t, const box *b)` |
| `f4_next` | function | `src/fmp4.c:244` | `f4_kind f4_next(const uint8_t *d, size_t n, f4_init *init, f4_seg *seg)` |
| `flags24` | function | `src/fmp4.c:23` | `static uint32_t flags24(const uint8_t *p)` |
| `hi` | type_alias | `src/fmp4.c:149` | `typedef struct span { int64_t dts, lo, hi;` |
| `is` | function | `src/fmp4.c:46` | `static int is(const box *b, const char *t)` |
| `mdhd` | function | `src/fmp4.c:85` | `static void mdhd(f4_track *t, const box *b)` |
| `media` | function | `src/fmp4.c:231` | `static f4_kind media(const box *moof, f4_init *in, f4_seg *seg)` |
| `mehd` | function | `src/fmp4.c:69` | `static void mehd(walk *wk, const box *b)` |
| `moov_walk` | function | `src/fmp4.c:108` | `static void moov_walk(walk *wk, const uint8_t *p, size_t n, int depth, f4_track *t, uint32_t *w, ...` |
| `mvhd` | function | `src/fmp4.c:59` | `static void mvhd(walk *wk, const box *b)` |
| `span` | struct | `src/fmp4.c:149` | `` |
| `tkhd` | function | `src/fmp4.c:77` | `static void tkhd(f4_track *t, const box *b, uint32_t *w, uint32_t *h)` |
| `to_us` | function | `src/fmp4.c:49` | `static int to_us(int64_t v, uint32_t timescale, int64_t *out)` |
| `track_by_id` | function | `src/fmp4.c:102` | `static f4_track *track_by_id(f4_init *in, uint32_t id)` |
| `traf` | function | `src/fmp4.c:194` | `static int traf(const uint8_t *p, size_t n, f4_init *in, f4_seg *seg, int *any)` |
| `trun` | function | `src/fmp4.c:157` | `static int trun(span *s, const box *b, uint32_t dflt)` |
| `walk` | struct | `src/fmp4.c:57` | `` |
| `boundary_len` | function | `src/form.c:231` | `static int boundary_len(const char *s, size_t n)` |
| `clean_action` | function | `src/form.c:77` | `static int clean_action(const char *action, char *out, size_t outsz)` |
| `copy_fit` | function | `src/form.c:68` | `static int copy_fit(char *dst, size_t dstsz, const char *src)` |
| `enc_component` | function | `src/form.c:27` | `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` |
| `fm_build` | function | `src/form.c:122` | `fm_status fm_build(const char *base, const char *action, fm_method method,                    con...` |
| `fm_encode` | function | `src/form.c:45` | `fm_status fm_encode(const fm_field *fields, size_t n,                     char *out, size_t outsz...` |
| `fm_multipart` | function | `src/form.c:244` | `fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *...` |
| `fm_multipart_type` | function | `src/form.c:280` | `fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)` |
| `mp_buf` | struct | `src/form.c:198` | `` |
| `mp_put` | function | `src/form.c:200` | `static void mp_put(mp_buf *b, const char *s, size_t n)` |
| `mp_str` | function | `src/form.c:215` | `static void mp_str(mp_buf *b, const char *s)` |
| `mp_text` | function | `src/form.c:218` | `static void mp_text(mp_buf *b, const char *s, int quoted)` |
| `mp_type` | function | `src/form.c:238` | `static const char *mp_type(const char *t)` |
| `put_char` | function | `src/form.c:19` | `static int put_char(char *out, size_t outsz, size_t *pos, char c)` |
| `resolve_target` | function | `src/form.c:103` | `static fm_block_reason resolve_target(const char *base, const char *act,                         ...` |
| `strip_query` | function | `src/form.c:95` | `static void strip_query(char *url)` |
| `fbk_add` | function | `src/frame_broker.c:67` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id)` |
| `fbk_init` | function | `src/frame_broker.c:54` | `int fbk_init(fbk_table *t, const char *top_url)` |
| `fbk_origin` | function | `src/frame_broker.c:108` | `const char *fbk_origin(const fbk_table *t, int id)` |
| `fbk_origin_of` | function | `src/frame_broker.c:15` | `int fbk_origin_of(const char *url, char *out, size_t cap)` |
| `fbk_remove` | function | `src/frame_broker.c:92` | `void fbk_remove(fbk_table *t, int id)` |
| `fbk_route` | function | `src/frame_broker.c:122` | `fbk_verdict fbk_route(const fbk_table *t, int from, fbk_rel rel, int child,                      ...` |
| `fbk_serial` | function | `src/frame_broker.c:104` | `int fbk_serial(const fbk_table *t, int id)` |
| `fbk_set_url` | function | `src/frame_broker.c:87` | `int fbk_set_url(fbk_table *t, int id, const char *url)` |
| `fbk_target_admits` | function | `src/frame_broker.c:112` | `int fbk_target_admits(const char *target, const char *snd, const char *recv)` |
| `host_char_ok` | function | `src/frame_broker.c:11` | `static int host_char_ok(char c)` |
| `lc` | function | `src/frame_broker.c:9` | `static char lc(char c)` |
| `live` | function | `src/frame_broker.c:63` | `static int live(const fbk_table *t, int id)` |
| `FC_DEFAULT_INTERVAL_MS` | macro | `src/frame_clock.c:8` | `#define FC_DEFAULT_INTERVAL_MS` |
| `fc_interval_ms` | function | `src/frame_clock.c:26` | `int fc_interval_ms(const fc_clock *c)` |
| `fc_needs_tick` | function | `src/frame_clock.c:21` | `int fc_needs_tick(const fc_clock *c)` |
| `fc_set_active` | function | `src/frame_clock.c:16` | `void fc_set_active(fc_clock *c, int active)` |
| `FH_MAX_NAVS` | macro | `src/frame_host.c:101` | `#define FH_MAX_NAVS` |
| `FH_SERIAL_BASE` | macro | `src/frame_host.c:99` | `#define FH_SERIAL_BASE` |
| `_POSIX_C_SOURCE` | macro | `src/frame_host.c:1` | `#define _POSIX_C_SOURCE` |
| `apply_ops` | function | `src/frame_host.c:630` | `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)` |
| `collect_jobs` | function | `src/frame_host.c:517` | `static int collect_jobs(fh_host *h)` |
| `deliver_to` | function | `src/frame_host.c:359` | `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);` |
| `fh_apply_top` | function | `src/frame_host.c:668` | `void fh_apply_top(fh_host *h, const tab_page *page)` |
| `fh_console` | function | `src/frame_host.c:772` | `const fb_buffer *fh_console(const fh_host *h)` |
| `fh_count` | function | `src/frame_host.c:344` | `int fh_count(const fh_host *h)` |
| `fh_engine_at` | function | `src/frame_host.c:788` | `void *fh_engine_at(const fh_host *h, int i)` |
| `fh_frame_engine` | function | `src/frame_host.c:792` | `void *fh_frame_engine(const fh_host *h, const char *url)` |
| `fh_frame_uid` | function | `src/frame_host.c:826` | `uint32_t fh_frame_uid(const fh_host *h, const char *url)` |
| `fh_frame_video` | function | `src/frame_host.c:800` | `const char *fh_frame_video(const fh_host *h, const char *url)` |
| `fh_frame_view` | function | `src/frame_host.c:774` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)` |
| `fh_free` | function | `src/frame_host.c:328` | `void fh_free(fh_host *h)` |
| `fh_generation` | function | `src/frame_host.c:770` | `unsigned fh_generation(const fh_host *h)` |
| `fh_host` | struct | `src/frame_host.c:74` | `` |
| `fh_job` | struct | `src/frame_host.c:26` | `` |
| `fh_new` | function | `src/frame_host.c:166` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,                 fh_top_...` |
| `fh_set_async` | function | `src/frame_host.c:533` | `void fh_set_async(fh_host *h, int on)` |
| `fh_set_cookie_jar` | function | `src/frame_host.c:183` | `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)` |
| `fh_set_extensions` | function | `src/frame_host.c:179` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s)` |
| `fh_set_geometry` | function | `src/frame_host.c:712` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)` |
| `fh_set_media_decoder` | function | `src/frame_host.c:189` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)` |
| `fh_set_media_engine` | function | `src/frame_host.c:193` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)` |
| `fh_set_port_hook` | function | `src/frame_host.c:890` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)` |
| `fh_set_text` | function | `src/frame_host.c:185` | `void fh_set_text(fh_host *h, tab_text_fn fn)` |
| `fh_set_window_hooks` | function | `src/frame_host.c:812` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)` |
| `fh_slot` | struct | `src/frame_host.c:51` | `` |
| `fh_tick` | function | `src/frame_host.c:749` | `int fh_tick(fh_host *h, int elapsed_ms)` |
| `fh_window_busy` | function | `src/frame_host.c:897` | `int fh_window_busy(fh_host *h, uint32_t uid)` |
| `fh_window_click` | function | `src/frame_host.c:844` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)` |
| `fh_window_click_at` | function | `src/frame_host.c:848` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)` |
| `fh_window_event` | function | `src/frame_host.c:902` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)` |
| `fh_window_key` | function | `src/frame_host.c:875` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)` |
| `fh_window_mouse` | function | `src/frame_host.c:861` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,               ...` |
| `fh_window_tab` | function | `src/frame_host.c:839` | `tab *fh_window_tab(const fh_host *h, uint32_t uid)` |
| `fh_window_uids` | function | `src/frame_host.c:351` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)` |
| `fh_window_url` | function | `src/frame_host.c:834` | `const char *fh_window_url(const fh_host *h, uint32_t uid)` |
| `find_child` | function | `src/frame_host.c:537` | `static int find_child(const fh_host *h, int parent, int token)` |
| `frame_leaves` | function | `src/frame_host.c:374` | `static void frame_leaves(fh_host *h, int id)` |
| `frame_names` | function | `src/frame_host.c:429` | `static char *frame_names(const fh_host *h, int id)` |
| `frame_result` | function | `src/frame_host.c:137` | `static void frame_result(fh_host *h, int id, tab_page *pg)` |
| `frame_wants` | function | `src/frame_host.c:106` | `static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl)` |
| `integrate` | function | `src/frame_host.c:388` | `static void integrate(fh_host *h, fh_job *j)` |
| `job_abandon` | function | `src/frame_host.c:296` | `static void job_abandon(fh_job *j)` |
| `job_destroy` | function | `src/frame_host.c:222` | `static void job_destroy(fh_job *j)` |
| `job_main` | function | `src/frame_host.c:284` | `static void *job_main(void *arg)` |
| `job_run` | function | `src/frame_host.c:237` | `static void job_run(fh_job *j)` |
| `mu` | type_alias | `src/frame_host.c:26` | `typedef struct fh_job { pthread_mutex_t mu;` |
| `names_changed` | function | `src/frame_host.c:456` | `static void names_changed(fh_host *h)` |
| `post_op` | function | `src/frame_host.c:572` | `static void post_op(fh_host *h, int from, const tab_ws_op *op)` |
| `reap` | function | `src/frame_host.c:308` | `static void reap(fh_host *h)` |
| `settle_frame` | function | `src/frame_host.c:155` | `static void settle_frame(fh_host *h, int id)` |
| `slot_close_engine` | function | `src/frame_host.c:200` | `static void slot_close_engine(fh_host *h, fh_slot *sl)` |
| `slot_of_uid` | function | `src/frame_host.c:819` | `static int slot_of_uid(const fh_host *h, uint32_t uid)` |
| `slot_release_view` | function | `src/frame_host.c:205` | `static void slot_release_view(fh_slot *sl)` |
| `start_nav` | function | `src/frame_host.c:737` | `static int start_nav(fh_host *h, int i)` |
| `sync_names` | function | `src/frame_host.c:460` | `static void sync_names(fh_host *h, int id)` |
| `thread` | function | `src/frame_host.c:24` | `* thread (fh_set_async);` |
| `tick_frame` | function | `src/frame_host.c:676` | `static int tick_frame(fh_host *h, int i, int elapsed_ms)` |
| `token_seen_by` | function | `src/frame_host.c:545` | `static int token_seen_by(const fh_host *h, int dest, int from)` |
| `uid_of` | function | `src/frame_host.c:551` | `static uint32_t uid_of(const fh_host *h, int id)` |
| `fb_buffer_at` | function | `src/freebug.c:105` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i)` |
| `fb_buffer_count` | function | `src/freebug.c:101` | `size_t fb_buffer_count(const fb_buffer *b)` |
| `fb_buffer_free` | function | `src/freebug.c:91` | `void fb_buffer_free(fb_buffer *b)` |
| `fb_buffer_init` | function | `src/freebug.c:15` | `void fb_buffer_init(fb_buffer *b)` |
| `fb_buffer_push` | function | `src/freebug.c:19` | `int fb_buffer_push(fb_buffer *b, int level, const char *text, size_t len)` |
| `fb_buffer_push_loc` | function | `src/freebug.c:23` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len,                    ...` |
| `fb_buffer_reset` | function | `src/freebug.c:78` | `void fb_buffer_reset(fb_buffer *b)` |
| `fb_level_name` | function | `src/freebug.c:110` | `const char *fb_level_name(int level)` |
| `whole` | function | `src/freebug.c:5` | `* FB_MAX_TOTAL_BYTES is dropped whole (overflow flag raised, prior entries kept);` |
| `BLOCKED` | function | `src/freedom.c:1114` | `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);` |
| `CSS_DROPS_REPORT_MAX` | macro | `src/freedom.c:181` | `#define CSS_DROPS_REPORT_MAX` |
| `EXIT_ERROR` | macro | `src/freedom.c:58` | `#define EXIT_ERROR` |
| `EXIT_OK` | macro | `src/freedom.c:57` | `#define EXIT_OK` |
| `EXIT_USAGE` | macro | `src/freedom.c:59` | `#define EXIT_USAGE` |
| `HL_FONT_MAX_BYTES` | macro | `src/freedom.c:675` | `#define HL_FONT_MAX_BYTES` |
| `HL_FONT_MAX_SHEETS` | macro | `src/freedom.c:674` | `#define HL_FONT_MAX_SHEETS` |
| `HL_JS_NAV_MAX` | macro | `src/freedom.c:1067` | `#define HL_JS_NAV_MAX` |
| `_DEFAULT_SOURCE` | macro | `src/freedom.c:10` | `#define _DEFAULT_SOURCE` |
| `_POSIX_C_SOURCE` | macro | `src/freedom.c:9` | `#define _POSIX_C_SOURCE` |
| `apply_as_gui` | function | `src/freedom.c:296` | `static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images)` |
| `apply_identity` | function | `src/freedom.c:291` | `static void apply_identity(sf_config *cfg)` |
| `elsewhere` | function | `src/freedom.c:1166` | `* page whose script immediately forwards elsewhere (e.g. a search engine's  * JS-capability inter...` |
| `fetch_and_render_one` | function | `src/freedom.c:1071` | `static int fetch_and_render_one(const char *url, char **out_nav)` |
| `first` | function | `src/freedom.c:856` | `* always cleared first (fetch_and_render may paint several pages per      * process). A NULL top_...` |

Next: [SYMBOLS_p19.md](SYMBOLS_p19.md)
