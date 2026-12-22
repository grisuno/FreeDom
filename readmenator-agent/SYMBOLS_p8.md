# Symbols (page 8 of 33)
Previous: [SYMBOLS_p7.md](SYMBOLS_p7.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `ek_reset` | function | `include/exact_key.h:27` | `void ek_reset(ek_key *k);` |
| `ek_swap` | function | `include/exact_key.h:37` | `void ek_swap(ek_key *a, ek_key *b);` |
| `FREEDOM_EXT_ACTION_H` | macro | `include/ext_action.h:6` | `#define FREEDOM_EXT_ACTION_H` |
| `XC_BADGE_MAX` | macro | `include/ext_action.h:16` | `#define XC_BADGE_MAX` |
| `XC_ICON_MAX` | macro | `include/ext_action.h:14` | `#define XC_ICON_MAX` |
| `XC_ICON_PX` | macro | `include/ext_action.h:13` | `#define XC_ICON_PX` |
| `XC_MAX_TABS` | macro | `include/ext_action.h:17` | `#define XC_MAX_TABS` |
| `XC_TITLE_MAX` | macro | `include/ext_action.h:15` | `#define XC_TITLE_MAX` |
| `xc_action` | type_alias | `include/ext_action.h:18` | `typedef struct xc_action xc_action;` |
| `xc_call` | function | `include/ext_action.h:43` | `int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);` |
| `xc_call_tab` | function | `include/ext_action.h:39` | `uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);` |
| `xc_free` | function | `include/ext_action.h:36` | `void xc_free(xc_action *a);` |
| `xc_new` | function | `include/ext_action.h:35` | `xc_action *xc_new(const jsl_doc *d, int root);` |
| `xc_tab_load` | function | `include/ext_action.h:49` | `void xc_tab_load(xc_action *a, uint32_t tab);` |
| `xc_tab_reset` | function | `include/ext_action.h:53` | `int xc_tab_reset(xc_action *a, uint32_t tab, int gone);` |
| `xc_view` | struct | `include/ext_action.h:22` | `` |
| `xc_view_of` | function | `include/ext_action.h:46` | `void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);` |
| `FREEDOM_EXT_API_H` | macro | `include/ext_api.h:8` | `#define FREEDOM_EXT_API_H` |
| `NULL` | function | `include/ext_api.h:155` | `* NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */ char *xa_menu_clicked(xa_state *s...` |
| `XA_CALLER_BG` | macro | `include/ext_api.h:99` | `#define XA_CALLER_BG` |
| `XA_MAX_AREA` | macro | `include/ext_api.h:17` | `#define XA_MAX_AREA` |
| `XA_MAX_CALL` | macro | `include/ext_api.h:22` | `#define XA_MAX_CALL` |
| `XA_MAX_EXTS` | macro | `include/ext_api.h:16` | `#define XA_MAX_EXTS` |
| `XA_MAX_FILES` | macro | `include/ext_api.h:24` | `#define XA_MAX_FILES` |
| `XA_MAX_FRAMES` | macro | `include/ext_api.h:83` | `#define XA_MAX_FRAMES` |
| `XA_MAX_INJECT` | macro | `include/ext_api.h:25` | `#define XA_MAX_INJECT` |
| `XA_MAX_KEYS` | macro | `include/ext_api.h:18` | `#define XA_MAX_KEYS` |
| `XA_MAX_REGEX_RULES` | macro | `include/ext_api.h:21` | `#define XA_MAX_REGEX_RULES` |
| `XA_MAX_RULES` | macro | `include/ext_api.h:20` | `#define XA_MAX_RULES` |
| `XA_MAX_SCRIPTS` | macro | `include/ext_api.h:19` | `#define XA_MAX_SCRIPTS` |
| `XA_MAX_TABS` | macro | `include/ext_api.h:84` | `#define XA_MAX_TABS` |
| `XA_MAX_TARGETS` | macro | `include/ext_api.h:23` | `#define XA_MAX_TARGETS` |
| `XA_VERSION_MAX` | macro | `include/ext_api.h:82` | `#define XA_VERSION_MAX` |
| `id` | type_alias | `include/ext_api.h:69` | `typedef struct xa_frame { uint32_t id;` |
| `id` | type_alias | `include/ext_api.h:70` | `typedef struct xa_tab { uint32_t id;` |
| `res` | function | `include/ext_api.h:104` | `* the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is * not a call...` |
| `rules` | function | `include/ext_api.h:125` | `* and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */ /* The persistent...` |
| `xa_action_clicked` | function | `include/ext_api.h:149` | `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);` |
| `xa_action_view` | function | `include/ext_api.h:145` | `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);` |
| `xa_add_ext` | function | `include/ext_api.h:90` | `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);` |
| `xa_call` | function | `include/ext_api.h:94` | `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);` |
| `xa_frame` | struct | `include/ext_api.h:69` | `` |
| `xa_free` | function | `include/ext_api.h:87` | `void xa_free(xa_state *s);` |
| `xa_grant_active_tab` | function | `include/ext_api.h:162` | `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);` |
| `xa_inject_message` | function | `include/ext_api.h:117` | `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta, size_t...` |
| `xa_may_inject` | function | `include/ext_api.h:112` | `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);` |
| `xa_menu_rows` | function | `include/ext_api.h:152` | `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);` |
| `xa_net_state` | function | `include/ext_api.h:164` | `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);` |
| `xa_new` | function | `include/ext_api.h:86` | `xa_state *xa_new(void);` |
| `xa_result` | struct | `include/ext_api.h:29` | `` |
| `xa_result_free` | function | `include/ext_api.h:95` | `void xa_result_free(xa_result *r);` |
| `xa_scripts_manifest` | function | `include/ext_api.h:122` | `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_set_caller` | function | `include/ext_api.h:100` | `void xa_set_caller(xa_state *s, uint32_t tab);` |
| `xa_set_tabs` | function | `include/ext_api.h:138` | `int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);` |
| `xa_state` | type_alias | `include/ext_api.h:26` | `typedef struct xa_state xa_state;` |
| `xa_storage_restore` | function | `include/ext_api.h:134` | `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);` |
| `xa_tab` | struct | `include/ext_api.h:70` | `` |
| `xa_tab_events` | function | `include/ext_api.h:142` | `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_tab_op` | enum | `include/ext_api.h:64` | `` |
| `FREEDOM_EXT_BUF_H` | macro | `include/ext_buf.h:6` | `#define FREEDOM_EXT_BUF_H` |
| `XB_MAX` | macro | `include/ext_buf.h:12` | `#define XB_MAX` |
| `xb` | struct | `include/ext_buf.h:14` | `` |
| `xb_put` | function | `include/ext_buf.h:16` | `static inline void xb_put(xb *b, const char *s, size_t l)` |
| `xb_puts` | function | `include/ext_buf.h:32` | `static inline void xb_puts(xb *b, const char *s)` |
| `xb_str` | function | `include/ext_buf.h:35` | `static inline void xb_str(xb *b, const char *s, size_t l)` |
| `FREEDOM_EXT_HOST_H` | macro | `include/ext_host.h:2` | `#define FREEDOM_EXT_HOST_H` |
| `XH_GATE_INIT` | macro | `include/ext_host.h:77` | `#define XH_GATE_INIT` |
| `XH_MAX_INBOX` | macro | `include/ext_host.h:19` | `#define XH_MAX_INBOX` |
| `XH_MAX_OUTBOX` | macro | `include/ext_host.h:20` | `#define XH_MAX_OUTBOX` |
| `ext` | type_alias | `include/ext_host.h:26` | `typedef struct xh_out { uint16_t ext;` |
| `mu` | type_alias | `include/ext_host.h:70` | `typedef struct xh_gate { pthread_mutex_t mu;` |
| `xh_gate` | struct | `include/ext_host.h:70` | `` |
| `xh_gate_set` | function | `include/ext_host.h:78` | `void xh_gate_set(xh_gate *t, xh_group *g);` |
| `xh_group` | type_alias | `include/ext_host.h:21` | `typedef struct xh_group xh_group;` |
| `xh_group_fd` | function | `include/ext_host.h:48` | `int xh_group_fd(const xh_group *g);` |
| `xh_group_free` | function | `include/ext_host.h:83` | `void xh_group_free(xh_group *g);` |
| `xh_group_has` | function | `include/ext_host.h:51` | `int xh_group_has(const xh_group *g, uint16_t ext);` |
| `xh_group_post` | function | `include/ext_host.h:55` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` |
| `xh_group_start` | function | `include/ext_host.h:45` | `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);` |
| `xh_group_take` | function | `include/ext_host.h:58` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` |
| `xh_net` | struct | `include/ext_host.h:35` | `` |
| `xh_out` | struct | `include/ext_host.h:26` | `` |
| `FREEDOM_EXT_INJECT_H` | macro | `include/ext_inject.h:2` | `#define FREEDOM_EXT_INJECT_H` |
| `XJ_BG` | macro | `include/ext_inject.h:18` | `#define XJ_BG` |
| `XJ_MAX_BYTES` | macro | `include/ext_inject.h:16` | `#define XJ_MAX_BYTES` |
| `XJ_MAX_ID` | macro | `include/ext_inject.h:17` | `#define XJ_MAX_ID` |
| `XJ_MAX_OPEN` | macro | `include/ext_inject.h:14` | `#define XJ_MAX_OPEN` |
| `XJ_MAX_TARGETS` | macro | `include/ext_inject.h:15` | `#define XJ_MAX_TARGETS` |
| `caller` | type_alias | `include/ext_inject.h:24` | `typedef struct xj_done { uint32_t caller;` |
| `id` | function | `include/ext_inject.h:35` | `* Returns its id (> 0), or 0 when the table is full, OOM or an argument is invalid. */ uint64_t xj_open(xj_table *t...` |
| `xj_answer` | function | `include/ext_inject.h:44` | `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen, xj_done *out);` |
| `xj_bg_gone` | function | `include/ext_inject.h:51` | `void xj_bg_gone(xj_table *t, uint16_t ext);` |
| `xj_done` | struct | `include/ext_inject.h:24` | `` |
| `xj_done_free` | function | `include/ext_inject.h:54` | `void xj_done_free(xj_done *d);` |
| `xj_free` | function | `include/ext_inject.h:32` | `void xj_free(xj_table *t);` |
| `xj_gone` | function | `include/ext_inject.h:48` | `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap);` |
| `xj_live` | function | `include/ext_inject.h:53` | `size_t xj_live(const xj_table *t);` |
| `xj_new` | function | `include/ext_inject.h:31` | `xj_table *xj_new(void);` |
| `xj_parse` | function | `include/ext_inject.h:40` | `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen);` |
| `xj_table` | type_alias | `include/ext_inject.h:19` | `typedef struct xj_table xj_table;` |
| `FREEDOM_EXT_INSTALL_H` | macro | `include/ext_install.h:2` | `#define FREEDOM_EXT_INSTALL_H` |
| `XI_FILE_MAX` | macro | `include/ext_install.h:21` | `#define XI_FILE_MAX` |
| `XI_ID_MAX` | macro | `include/ext_install.h:18` | `#define XI_ID_MAX` |
| `XI_NAME_MAX` | macro | `include/ext_install.h:19` | `#define XI_NAME_MAX` |
| `XI_PERMS_MAX` | macro | `include/ext_install.h:22` | `#define XI_PERMS_MAX` |
| `XI_STEM_MAX` | macro | `include/ext_install.h:17` | `#define XI_STEM_MAX` |
| `XI_VER_MAX` | macro | `include/ext_install.h:20` | `#define XI_VER_MAX` |
| `id` | type_alias | `include/ext_install.h:32` | `typedef struct xi_info { char id[XI_ID_MAX];` |
| `xi_info` | struct | `include/ext_install.h:33` | `` |
| `xi_offer` | function | `include/ext_install.h:44` | `int xi_offer(const char *url, const char *content_type);` |
| `xi_status` | enum | `include/ext_install.h:24` | `` |
| `xi_status_text` | function | `include/ext_install.h:50` | `const char *xi_status_text(xi_status st);` |
| `FREEDOM_EXT_MENU_H` | macro | `include/ext_menu.h:6` | `#define FREEDOM_EXT_MENU_H` |
| `XU_ID_MAX` | macro | `include/ext_menu.h:16` | `#define XU_ID_MAX` |
| `XU_LABEL_MAX` | macro | `include/ext_menu.h:17` | `#define XU_LABEL_MAX` |
| `XU_MAX_DEPTH` | macro | `include/ext_menu.h:14` | `#define XU_MAX_DEPTH` |
| `XU_MAX_ITEMS` | macro | `include/ext_menu.h:12` | `#define XU_MAX_ITEMS` |
| `XU_MAX_PATTERNS` | macro | `include/ext_menu.h:13` | `#define XU_MAX_PATTERNS` |
| `XU_TITLE_MAX` | macro | `include/ext_menu.h:15` | `#define XU_TITLE_MAX` |
| `label` | type_alias | `include/ext_menu.h:34` | `typedef struct xu_row { char label[XU_LABEL_MAX];` |
| `on` | type_alias | `include/ext_menu.h:30` | `typedef struct xu_ctx { unsigned on;` |
| `xu_clear` | function | `include/ext_menu.h:45` | `void xu_clear(xu_menu *m);` |
| `xu_click` | function | `include/ext_menu.h:57` | `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);` |
| `xu_create` | function | `include/ext_menu.h:48` | `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);` |
| `xu_ctx` | struct | `include/ext_menu.h:30` | `` |
| `xu_dump` | function | `include/ext_menu.h:60` | `char *xu_dump(const xu_menu *m);` |
| `xu_free` | function | `include/ext_menu.h:44` | `void xu_free(xu_menu *m);` |
| `xu_menu` | type_alias | `include/ext_menu.h:26` | `typedef struct xu_menu xu_menu;` |
| `xu_new` | function | `include/ext_menu.h:43` | `xu_menu *xu_new(void);` |
| `xu_remove` | function | `include/ext_menu.h:50` | `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);` |
| `xu_restore` | function | `include/ext_menu.h:61` | `xu_menu *xu_restore(const char *json, size_t len);` |
| `xu_row` | struct | `include/ext_menu.h:35` | `` |
| `xu_rows` | function | `include/ext_menu.h:53` | `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);` |
| `xu_type` | enum | `include/ext_menu.h:25` | `` |
| `xu_update` | function | `include/ext_menu.h:49` | `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);` |
| `FREEDOM_EXT_MSG_H` | macro | `include/ext_msg.h:2` | `#define FREEDOM_EXT_MSG_H` |
| `XM_BG_KEY_BASE` | macro | `include/ext_msg.h:21` | `#define XM_BG_KEY_BASE` |
| `XM_BG_UID` | macro | `include/ext_msg.h:18` | `#define XM_BG_UID` |
| `XM_MAX_GONE` | macro | `include/ext_msg.h:20` | `#define XM_MAX_GONE` |
| `XM_MAX_ID` | macro | `include/ext_msg.h:17` | `#define XM_MAX_ID` |
| `XM_MAX_MSG` | macro | `include/ext_msg.h:15` | `#define XM_MAX_MSG` |
| `XM_MAX_PENDING` | macro | `include/ext_msg.h:16` | `#define XM_MAX_PENDING` |
| `XM_MAX_PORTS` | macro | `include/ext_msg.h:19` | `#define XM_MAX_PORTS` |
| `id` | type_alias | `include/ext_msg.h:42` | `typedef struct xm_req { uint64_t id;` |
| `id` | type_alias | `include/ext_msg.h:55` | `typedef struct xm_port { uint64_t id;` |
| `kind` | type_alias | `include/ext_msg.h:24` | `typedef struct xm_parsed { char kind;` |
| `out` | function | `include/ext_msg.h:82` | `* answer is closed and copied to out (up to cap) so the asker can be told, and every port it * held is closed and...` |
| `r` | type_alias | `include/ext_msg.h:62` | `typedef struct xm_router { xm_req r[XM_MAX_PENDING];` |
| `to_bg` | type_alias | `include/ext_msg.h:96` | `typedef struct xm_delivery { int to_bg;` |
| `uid` | type_alias | `include/ext_msg.h:105` | `typedef struct xm_sender { uint32_t uid;` |
| `xm_bg_gone` | function | `include/ext_msg.h:87` | `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap);` |
| `xm_close` | function | `include/ext_msg.h:79` | `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out);` |
| `xm_delivery` | struct | `include/ext_msg.h:96` | `` |
| `xm_delivery_free` | function | `include/ext_msg.h:126` | `void xm_delivery_free(xm_delivery *d);` |
| `xm_format` | function | `include/ext_msg.h:37` | `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap);` |
| `xm_from_bg` | function | `include/ext_msg.h:120` | `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out);` |
| `xm_from_window` | function | `include/ext_msg.h:116` | `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len, xm_delivery *out);` |
| `xm_init` | function | `include/ext_msg.h:69` | `void xm_init(xm_router *x);` |
| `xm_live` | function | `include/ext_msg.h:89` | `size_t xm_live(const xm_router *x);` |
| `xm_notice` | function | `include/ext_msg.h:124` | `int xm_notice(const xm_req *q, xm_delivery *out);` |
| `xm_open` | function | `include/ext_msg.h:73` | `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local, uint16_t ext);` |
| `xm_parse` | function | `include/ext_msg.h:33` | `int xm_parse(const char *d, size_t len, xm_parsed *out);` |
| `xm_parsed` | struct | `include/ext_msg.h:24` | `` |
| `xm_port` | struct | `include/ext_msg.h:55` | `` |
| `xm_ports_live` | function | `include/ext_msg.h:90` | `size_t xm_ports_live(const xm_router *x);` |
| `xm_req` | struct | `include/ext_msg.h:43` | `` |
| `xm_router` | struct | `include/ext_msg.h:63` | `` |
| `xm_sender` | struct | `include/ext_msg.h:105` | `` |
| `FREEDOM_EXT_PERSIST_H` | macro | `include/ext_persist.h:2` | `#define FREEDOM_EXT_PERSIST_H` |
| `XP_DIR` | macro | `include/ext_persist.h:20` | `#define XP_DIR` |
| `XP_MAX_BYTES` | macro | `include/ext_persist.h:22` | `#define XP_MAX_BYTES` |
| `XP_NAME_LEN` | macro | `include/ext_persist.h:21` | `#define XP_NAME_LEN` |
| `xp_file_name` | function | `include/ext_persist.h:33` | `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);` |
| `xp_free` | function | `include/ext_persist.h:43` | `void xp_free(uint8_t *buf, size_t len);` |
| `xp_status` | enum | `include/ext_persist.h:24` | `` |
| `FBC_BASE_MAX` | macro | `include/fb_cmdline.h:17` | `#define FBC_BASE_MAX` |
| `FBC_ENTRY_MAX` | macro | `include/fb_cmdline.h:16` | `#define FBC_ENTRY_MAX` |
| `FBC_HIST_MAX` | macro | `include/fb_cmdline.h:15` | `#define FBC_HIST_MAX` |
| `FBC_LIST_NAMES` | macro | `include/fb_cmdline.h:18` | `#define FBC_LIST_NAMES` |
| `FREEDOM_FB_CMDLINE_H` | macro | `include/fb_cmdline.h:2` | `#define FREEDOM_FB_CMDLINE_H` |
| `fbc_complete_pick` | function | `include/fb_cmdline.h:51` | `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen, char *ins, size_t ins_cap, char *list...` |
| `fbc_complete_split` | function | `include/fb_cmdline.h:42` | `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off);` |
| `fbc_filter` | enum | `include/fb_cmdline.h:54` | `` |
| `fbc_filter_label` | function | `include/fb_cmdline.h:64` | `const char *fbc_filter_label(int filter);` |
| `fbc_filter_next` | function | `include/fb_cmdline.h:63` | `int fbc_filter_next(int filter);` |
| `fbc_filter_passes` | function | `include/fb_cmdline.h:62` | `int fbc_filter_passes(int filter, int level);` |
| `fbc_history` | struct | `include/fb_cmdline.h:20` | `` |
| `fbc_history_free` | function | `include/fb_cmdline.h:28` | `void fbc_history_free(fbc_history *h);` |
| `fbc_history_init` | function | `include/fb_cmdline.h:27` | `void fbc_history_init(fbc_history *h);` |
| `fbc_history_next` | function | `include/fb_cmdline.h:38` | `const char *fbc_history_next(fbc_history *h);` |
| `fbc_history_prev` | function | `include/fb_cmdline.h:35` | `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen);` |
| `fbc_history_push` | function | `include/fb_cmdline.h:31` | `int fbc_history_push(fbc_history *h, const char *text, size_t len);` |
| `fbc_names_expr` | function | `include/fb_cmdline.h:46` | `size_t fbc_names_expr(const char *base, char *out, size_t cap);` |
| `FBP_EXPR_MAX` | macro | `include/fb_panes.h:31` | `#define FBP_EXPR_MAX` |
| `FBP_SELECTOR_MAX` | macro | `include/fb_panes.h:30` | `#define FBP_SELECTOR_MAX` |
| `FREEDOM_FB_PANES_H` | macro | `include/fb_panes.h:2` | `#define FREEDOM_FB_PANES_H` |
| `fbp_expr` | function | `include/fb_panes.h:57` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` |
| `fbp_is_pane` | function | `include/fb_panes.h:49` | `int fbp_is_pane(int tab);` |
| `fbp_js_quote` | function | `include/fb_panes.h:53` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` |
| `fbp_tab` | enum | `include/fb_panes.h:17` | `` |
| `fbp_tab_at` | function | `include/fb_panes.h:46` | `int fbp_tab_at(double x, double cell_w, double pad_cells);` |
| `fbp_tab_from_name` | function | `include/fb_panes.h:37` | `int fbp_tab_from_name(const char *name);` |
| `fbp_tab_label` | function | `include/fb_panes.h:34` | `const char *fbp_tab_label(int tab);` |
| `fbp_tab_span` | function | `include/fb_panes.h:43` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` |
| `fbp_tab_wrap` | function | `include/fb_panes.h:40` | `int fbp_tab_wrap(int tab, int dir);` |
| `FREEDOM_FIND_TEXT_H` | macro | `include/find_text.h:8` | `#define FREEDOM_FIND_TEXT_H` |
| `FT_MATCH_MAX` | macro | `include/find_text.h:18` | `#define FT_MATCH_MAX` |
| `FT_QUERY_MAX` | macro | `include/find_text.h:17` | `#define FT_QUERY_MAX` |
| `end` | type_alias | `include/find_text.h:31` | `typedef struct ft_match { ft_pos start, end;` |
| `exist` | function | `include/find_text.h:42` | `* cap matches exist (truncated may be NULL). */ ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t...` |
| `find_text` | function | `include/find_text.h:2` | `* find_text (ft_) -- find in page over the rendered text (spec/find_text.md). * * Pure: no I/O, no global state...` |
| `ft_compile` | function | `include/find_text.h:39` | `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap);` |
| `ft_fold` | function | `include/find_text.h:35` | `uint32_t ft_fold(uint32_t cp);` |
| `ft_match` | struct | `include/find_text.h:31` | `` |
| `ft_piece` | struct | `include/find_text.h:24` | `` |
| `ft_pos` | struct | `include/find_text.h:30` | `` |
| `ft_span` | struct | `include/find_text.h:32` | `` |
| `ft_spans` | function | `include/find_text.h:48` | `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm, ft_span *out, size_t cap);` |
| `ft_status` | enum | `include/find_text.h:20` | `` |
| `ft_step` | function | `include/find_text.h:53` | `long ft_step(long cur, size_t n, int dir);` |
| `match` | type_alias | `include/find_text.h:32` | `typedef struct ft_span { size_t piece, start, end, match;` |
| `piece` | type_alias | `include/find_text.h:29` | `typedef struct ft_pos { size_t piece;` |
| `written` | function | `include/find_text.h:38` | `* number of code points written (<= cap, <= FT_QUERY_MAX);` |
| `FREEDOM_FLAT_TREE_H` | macro | `include/flat_tree.h:10` | `#define FREEDOM_FLAT_TREE_H` |
| `FT_FLAGS` | macro | `include/flat_tree.h:22` | `#define FT_FLAGS` |
| `FT_MAX_MOVES` | macro | `include/flat_tree.h:17` | `#define FT_MAX_MOVES` |
| `ft_is_top` | function | `include/flat_tree.h:34` | `static inline int ft_is_top(const lxb_dom_node_t *n)` |
| `ft_logical_parent` | function | `include/flat_tree.h:37` | `static inline lxb_dom_node_t *ft_logical_parent(const lxb_dom_node_t *n)` |
| `ft_mark_top` | function | `include/flat_tree.h:29` | `static inline void ft_mark_top(lxb_dom_node_t *n, int on)` |
| `ft_moves` | type_alias | `include/flat_tree.h:43` | `typedef struct ft_moves ft_moves;` |
| `ft_project` | function | `include/flat_tree.h:48` | `ft_moves *ft_project(lxb_dom_node_t *root);` |
| `ft_restore` | function | `include/flat_tree.h:51` | `void ft_restore(ft_moves *m);` |
| `ft_set_sheet_off` | function | `include/flat_tree.h:23` | `static inline void ft_set_sheet_off(lxb_dom_node_t *n, int off)` |
| `ft_sheet_off` | function | `include/flat_tree.h:27` | `static inline int ft_sheet_off(const lxb_dom_node_t *n)` |
| `FREEDOM_FLEX_LAYOUT_H` | macro | `include/flex_layout.h:2` | `#define FREEDOM_FLEX_LAYOUT_H` |
| `FX_AREA_MAX_CELLS` | macro | `include/flex_layout.h:177` | `#define FX_AREA_MAX_CELLS` |
| `FX_AREA_MAX_COLS` | macro | `include/flex_layout.h:176` | `#define FX_AREA_MAX_COLS` |
| `FX_AREA_MAX_ROWS` | macro | `include/flex_layout.h:175` | `#define FX_AREA_MAX_ROWS` |
| `FX_AREA_NAME_MAX` | macro | `include/flex_layout.h:178` | `#define FX_AREA_NAME_MAX` |
| `FX_ERR_NULL_ARG` | function | `include/flex_layout.h:277` | `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);` |
| `FX_FLOAT_MIN_LINE` | macro | `include/flex_layout.h:257` | `#define FX_FLOAT_MIN_LINE` |
| `FX_GL_AUTO` | macro | `include/flex_layout.h:136` | `#define FX_GL_AUTO` |
| `FX_GL_LINE_MAX` | macro | `include/flex_layout.h:139` | `#define FX_GL_LINE_MAX` |
| `FX_GL_SPAN_BASE` | macro | `include/flex_layout.h:137` | `#define FX_GL_SPAN_BASE` |
| `FX_GL_SPAN_MAX` | macro | `include/flex_layout.h:138` | `#define FX_GL_SPAN_MAX` |
| `FX_GRID_COLS_MAX` | macro | `include/flex_layout.h:161` | `#define FX_GRID_COLS_MAX` |
| `FX_MAUTO_BOTTOM` | macro | `include/flex_layout.h:387` | `#define FX_MAUTO_BOTTOM` |
| `FX_MAUTO_TOP` | macro | `include/flex_layout.h:386` | `#define FX_MAUTO_TOP` |
| `FX_MAX_COLUMNS` | macro | `include/flex_layout.h:319` | `#define FX_MAX_COLUMNS` |
| `FX_MAX_ITEMS` | macro | `include/flex_layout.h:28` | `#define FX_MAX_ITEMS` |
| `basis` | type_alias | `include/flex_layout.h:51` | `typedef struct fx_item { double basis;` |
| `bottom` | type_alias | `include/flex_layout.h:263` | `typedef struct fx_float_rect { double top, bottom;` |
| `cols` | type_alias | `include/flex_layout.h:183` | `typedef struct fx_area_map { int rows, cols;` |
| `fx_abspos_static` | function | `include/flex_layout.h:37` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` |
| `fx_area_map` | struct | `include/flex_layout.h:183` | `` |
| `fx_auto_min_size` | function | `include/flex_layout.h:314` | `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` |
| `fx_autofill_count` | function | `include/flex_layout.h:158` | `size_t fx_autofill_count(double avail, double gap, double minw);` |
| `fx_cross_offset` | function | `include/flex_layout.h:403` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` |
| `fx_float_rect` | struct | `include/flex_layout.h:263` | `` |
| `fx_grid_area_hash` | function | `include/flex_layout.h:192` | `unsigned fx_grid_area_hash(const char *name);` |
| `fx_grid_cell` | function | `include/flex_layout.h:91` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` |
| `fx_grid_column_count` | function | `include/flex_layout.h:168` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` |
| `fx_grid_line_parse` | function | `include/flex_layout.h:146` | `int fx_grid_line_parse(const char *v, int *start, int *end);` |
| `fx_grid_line_resolve` | function | `include/flex_layout.h:151` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` |
| `fx_hypothetical` | function | `include/flex_layout.h:62` | `double fx_hypothetical(double basis, double min, double max);` |
| `fx_item` | struct | `include/flex_layout.h:51` | `` |
| `fx_justify` | enum | `include/flex_layout.h:40` | `` |
| `fx_justify_name` | function | `include/flex_layout.h:370` | `const char *fx_justify_name(fx_justify j);` |
| `fx_result` | struct | `include/flex_layout.h:65` | `` |
| `fx_status` | enum | `include/flex_layout.h:70` | `` |
| `height` | function | `include/flex_layout.h:376` | `* used height (h_out);` |
| `it` | function | `include/flex_layout.h:393` | `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...` |
| `number` | function | `include/flex_layout.h:135` | `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...` |
| `offset` | function | `include/flex_layout.h:210` | `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...` |
| `out` | function | `include/flex_layout.h:79` | `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...` |
| `pos` | type_alias | `include/flex_layout.h:65` | `typedef struct fx_result { double pos;` |
| `required` | function | `include/flex_layout.h:223` | `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);` |
| `shrunk` | function | `include/flex_layout.h:110` | `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...` |
| `size` | function | `include/flex_layout.h:77` | `* content size (px);` |
| `space` | function | `include/flex_layout.h:283` | `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...` |
| `stored` | function | `include/flex_layout.h:247` | `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...` |
| `widths` | function | `include/flex_layout.h:233` | `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...` |
| `win` | function | `include/flex_layout.h:401` | `* margins win (both = centre, left only = end);` |
| `F4_MAX_BOXES` | macro | `include/fmp4.h:18` | `#define F4_MAX_BOXES` |
| `F4_MAX_DEPTH` | macro | `include/fmp4.h:17` | `#define F4_MAX_DEPTH` |
| `F4_MAX_DIM` | macro | `include/fmp4.h:19` | `#define F4_MAX_DIM` |
| `F4_MAX_SEGMENT` | macro | `include/fmp4.h:22` | `#define F4_MAX_SEGMENT` |
| `F4_MAX_TIME_US` | macro | `include/fmp4.h:20` | `#define F4_MAX_TIME_US` |
| `F4_MAX_TRACKS` | macro | `include/fmp4.h:16` | `#define F4_MAX_TRACKS` |
| `FREEDOM_FMP4_H` | macro | `include/fmp4.h:2` | `#define FREEDOM_FMP4_H` |
| `default_dur` | type_alias | `include/fmp4.h:23` | `typedef struct f4_track { uint32_t id, timescale, default_dur;` |
| `f4_init` | struct | `include/fmp4.h:30` | `` |
| `f4_kind` | enum | `include/fmp4.h:37` | `` |
| `f4_seg` | struct | `include/fmp4.h:45` | `` |
| `f4_track` | struct | `include/fmp4.h:24` | `` |
| `len` | type_alias | `include/fmp4.h:44` | `typedef struct f4_seg { size_t len;` |
| `t` | type_alias | `include/fmp4.h:29` | `typedef struct f4_init { f4_track t[F4_MAX_TRACKS];` |
| `FM_BODY_MAX` | macro | `include/form.h:30` | `#define FM_BODY_MAX` |
| `FM_CONTENT_TYPE_URLENCODED` | variable | `include/form.h:68` | `extern const char FM_CONTENT_TYPE_URLENCODED[];` |
| `FM_MAX_FIELDS` | macro | `include/form.h:31` | `#define FM_MAX_FIELDS` |
| `FM_URL_MAX` | macro | `include/form.h:29` | `#define FM_URL_MAX` |
| `FREEDOM_FORM_H` | macro | `include/form.h:2` | `#define FREEDOM_FORM_H` |
| `fm_block_reason` | enum | `include/form.h:45` | `` |
| `fm_field` | struct | `include/form.h:37` | `` |
| `fm_kind` | enum | `include/form.h:39` | `` |
| `fm_method` | enum | `include/form.h:33` | `` |
| `fm_plan` | struct | `include/form.h:52` | `` |
| `fm_status` | enum | `include/form.h:61` | `` |
| `kind` | type_alias | `include/form.h:51` | `typedef struct fm_plan { fm_kind kind;` |
| `FBK_MAX_DEPTH` | macro | `include/frame_broker.h:17` | `#define FBK_MAX_DEPTH` |
| `FBK_MAX_FRAMES` | macro | `include/frame_broker.h:16` | `#define FBK_MAX_FRAMES` |
| `FBK_MAX_MSG` | macro | `include/frame_broker.h:18` | `#define FBK_MAX_MSG` |
| `FBK_MAX_SERIAL` | macro | `include/frame_broker.h:22` | `#define FBK_MAX_SERIAL` |
| `FBK_NAME_MAX` | macro | `include/frame_broker.h:21` | `#define FBK_NAME_MAX` |
| `FBK_ORIGIN_MAX` | macro | `include/frame_broker.h:19` | `#define FBK_ORIGIN_MAX` |
| `FBK_URL_MAX` | macro | `include/frame_broker.h:20` | `#define FBK_URL_MAX` |
| `FREEDOM_FRAME_BROKER_H` | macro | `include/frame_broker.h:2` | `#define FREEDOM_FRAME_BROKER_H` |
| `f` | type_alias | `include/frame_broker.h:40` | `typedef struct fbk_table { fbk_frame f[FBK_MAX_FRAMES];` |
| `fbk_add` | function | `include/frame_broker.h:52` | `int fbk_add(fbk_table *t, int parent, const char *url, int *out_id);` |
| `fbk_frame` | struct | `include/frame_broker.h:33` | `` |
| `fbk_init` | function | `include/frame_broker.h:48` | `int fbk_init(fbk_table *t, const char *top_url);` |
| `fbk_origin` | function | `include/frame_broker.h:65` | `const char *fbk_origin(const fbk_table *t, int id);` |
| `fbk_origin_of` | function | `include/frame_broker.h:45` | `int fbk_origin_of(const char *url, char *out, size_t cap);` |
| `fbk_rel` | enum | `include/frame_broker.h:24` | `` |
| `fbk_remove` | function | `include/frame_broker.h:58` | `void fbk_remove(fbk_table *t, int id);` |
| `fbk_set_url` | function | `include/frame_broker.h:55` | `int fbk_set_url(fbk_table *t, int id, const char *url);` |
| `fbk_table` | struct | `include/frame_broker.h:41` | `` |
| `fbk_verdict` | enum | `include/frame_broker.h:26` | `` |
| `it` | function | `include/frame_broker.h:61` | `* addresses any other live frame of the tree by it (parent.frames[name]). */ int fbk_serial(const fbk_table *t, int id);` |
| `to` | function | `include/frame_broker.h:69` | `* to (default port, path and query do not matter). An opaque receiver ("null") matches only "*". NULL => 0. Shared *...` |
| `used` | type_alias | `include/frame_broker.h:32` | `typedef struct fbk_frame { int used;` |
| `FREEDOM_FRAME_CLOCK_H` | macro | `include/frame_clock.h:2` | `#define FREEDOM_FRAME_CLOCK_H` |
| `active` | type_alias | `include/frame_clock.h:14` | `typedef struct fc_clock { int active;` |
| `fc_clock` | struct | `include/frame_clock.h:15` | `` |
| `fc_init` | function | `include/frame_clock.h:20` | `void fc_init(fc_clock *c);` |
| `fc_interval_ms` | function | `include/frame_clock.h:23` | `int fc_interval_ms(const fc_clock *c);` |
| `fc_needs_tick` | function | `include/frame_clock.h:22` | `int fc_needs_tick(const fc_clock *c);` |
| `fc_set_active` | function | `include/frame_clock.h:21` | `void fc_set_active(fc_clock *c, int active);` |
| `FH_MAX_DEPTH` | macro | `include/frame_host.h:20` | `#define FH_MAX_DEPTH` |
| `FH_POLL_MS` | macro | `include/frame_host.h:21` | `#define FH_POLL_MS` |
| `FREEDOM_FRAME_HOST_H` | macro | `include/frame_host.h:2` | `#define FREEDOM_FRAME_HOST_H` |
| `fb_buffer` | struct | `include/frame_host.h:145` | `` |
| `fh_apply_top` | function | `include/frame_host.h:66` | `void fh_apply_top(fh_host *h, const tab_page *page);` |
| `fh_console` | function | `include/frame_host.h:146` | `const struct fb_buffer *fh_console(const fh_host *h);` |
| `fh_count` | function | `include/frame_host.h:78` | `int fh_count(const fh_host *h);` |
| `fh_engine_at` | function | `include/frame_host.h:58` | `void *fh_engine_at(const fh_host *h, int i);` |
| `fh_frame_engine` | function | `include/frame_host.h:57` | `void *fh_frame_engine(const fh_host *h, const char *url);` |
| `fh_frame_uid` | function | `include/frame_host.h:105` | `uint32_t fh_frame_uid(const fh_host *h, const char *url);` |
| `fh_frame_video` | function | `include/frame_host.h:91` | `const char *fh_frame_video(const fh_host *h, const char *url);` |
| `fh_frame_view` | function | `include/frame_host.h:88` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` |
| `fh_free` | function | `include/frame_host.h:62` | `void fh_free(fh_host *h);` |
| `fh_generation` | function | `include/frame_host.h:140` | `unsigned fh_generation(const fh_host *h);` |
| `fh_host` | type_alias | `include/frame_host.h:22` | `typedef struct fh_host fh_host;` |
| `fh_new` | function | `include/frame_host.h:31` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` |
| `fh_set_async` | function | `include/frame_host.h:37` | `void fh_set_async(fh_host *h, int on);` |
| `fh_set_extensions` | function | `include/frame_host.h:46` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s);` |
| `fh_set_geometry` | function | `include/frame_host.h:75` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` |
| `fh_set_media_decoder` | function | `include/frame_host.h:41` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn);` |
| `fh_set_media_engine` | function | `include/frame_host.h:53` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);` |
| `fh_set_port_hook` | function | `include/frame_host.h:137` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` |
| `fh_set_window_hooks` | function | `include/frame_host.h:102` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);` |
| `fh_tick` | function | `include/frame_host.h:70` | `int fh_tick(fh_host *h, int elapsed_ms);` |
| `fh_window_click` | function | `include/frame_host.h:111` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` |
| `fh_window_click_at` | function | `include/frame_host.h:113` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` |
| `fh_window_event` | function | `include/frame_host.h:128` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` |
| `fh_window_key` | function | `include/frame_host.h:124` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` |
| `fh_window_mouse` | function | `include/frame_host.h:118` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` |
| `fh_window_uids` | function | `include/frame_host.h:82` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` |
| `fh_window_url` | function | `include/frame_host.h:108` | `const char *fh_window_url(const fh_host *h, uint32_t uid);` |
| `it` | function | `include/frame_host.h:85` | `* confined worker last built it (NULL when no live frame has that URL);` |
| `written` | function | `include/frame_host.h:132` | `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...` |
| `wxs_store` | struct | `include/frame_host.h:45` | `` |
| `FB_MAX_ENTRIES` | macro | `include/freebug.h:56` | `#define FB_MAX_ENTRIES` |
| `FB_MAX_ENTRY_BYTES` | macro | `include/freebug.h:57` | `#define FB_MAX_ENTRY_BYTES` |
| `FB_MAX_FILE_BYTES` | macro | `include/freebug.h:62` | `#define FB_MAX_FILE_BYTES` |
| `FB_MAX_TOTAL_BYTES` | macro | `include/freebug.h:58` | `#define FB_MAX_TOTAL_BYTES` |
| `FREEDOM_FREEBUG_H` | macro | `include/freebug.h:2` | `#define FREEDOM_FREEBUG_H` |
| `copied` | function | `include/freebug.h:75` | `* copied (truncated to FB_MAX_FILE_BYTES);` |
| `fb_buffer` | struct | `include/freebug.h:46` | `` |
| `fb_buffer_at` | function | `include/freebug.h:92` | `const fb_entry *fb_buffer_at(const fb_buffer *b, size_t i);` |
| `fb_buffer_count` | function | `include/freebug.h:89` | `size_t fb_buffer_count(const fb_buffer *b);` |
| `fb_buffer_free` | function | `include/freebug.h:86` | `void fb_buffer_free(fb_buffer *b);` |
| `fb_buffer_init` | function | `include/freebug.h:65` | `void fb_buffer_init(fb_buffer *b);` |
| `fb_buffer_push_loc` | function | `include/freebug.h:78` | `int fb_buffer_push_loc(fb_buffer *b, int level, const char *text, size_t len, const char *file, int line, int col);` |
| `fb_buffer_reset` | function | `include/freebug.h:83` | `void fb_buffer_reset(fb_buffer *b);` |
| `fb_entry` | struct | `include/freebug.h:36` | `` |
| `fb_level` | enum | `include/freebug.h:24` | `` |
| `fb_level_name` | function | `include/freebug.h:96` | `const char *fb_level_name(int level);` |
| `level` | type_alias | `include/freebug.h:36` | `typedef struct fb_entry { int level;` |
| `truncated` | function | `include/freebug.h:69` | `* A message longer than FB_MAX_ENTRY_BYTES is stored truncated (not dropped). A * dropped push raises b->overflow...` |
| `FC_ANCHOR_HOLD_MS` | macro | `include/freedom_config.h:50` | `#define FC_ANCHOR_HOLD_MS` |
| `FC_CANVAS_MAX_LIVE` | macro | `include/freedom_config.h:184` | `#define FC_CANVAS_MAX_LIVE` |
| `FC_CANVAS_MAX_PIXELS` | macro | `include/freedom_config.h:182` | `#define FC_CANVAS_MAX_PIXELS` |
| `FC_CANVAS_TOTAL_BYTES` | macro | `include/freedom_config.h:183` | `#define FC_CANVAS_TOTAL_BYTES` |
| `FC_CANVAS_VIEW_BYTES` | macro | `include/freedom_config.h:187` | `#define FC_CANVAS_VIEW_BYTES` |
| `FC_CLIPBOARD_MAX` | macro | `include/freedom_config.h:189` | `#define FC_CLIPBOARD_MAX` |
| `FC_EXT_POPUP_MAX_H` | macro | `include/freedom_config.h:202` | `#define FC_EXT_POPUP_MAX_H` |
| `FC_EXT_POPUP_MIN_H` | macro | `include/freedom_config.h:201` | `#define FC_EXT_POPUP_MIN_H` |
| `FC_EXT_POPUP_MIN_W` | macro | `include/freedom_config.h:203` | `#define FC_EXT_POPUP_MIN_W` |
| `FC_EXT_POPUP_W` | macro | `include/freedom_config.h:200` | `#define FC_EXT_POPUP_W` |
| `FC_EXT_STORAGE_SAVE_MS` | macro | `include/freedom_config.h:194` | `#define FC_EXT_STORAGE_SAVE_MS` |
| `FC_FLEX_MEASURE_W` | macro | `include/freedom_config.h:88` | `#define FC_FLEX_MEASURE_W` |
| `FC_FLEX_MIN_MEASURE_W` | macro | `include/freedom_config.h:94` | `#define FC_FLEX_MIN_MEASURE_W` |
| `FC_FONT_CHAIN_MAX` | macro | `include/freedom_config.h:99` | `#define FC_FONT_CHAIN_MAX` |
| `FC_FONT_FALLBACK_PX` | macro | `include/freedom_config.h:109` | `#define FC_FONT_FALLBACK_PX` |
| `FC_FRAME_IMG_MEMO_BYTES` | macro | `include/freedom_config.h:190` | `#define FC_FRAME_IMG_MEMO_BYTES` |
| `FC_FRAME_IMG_MEMO_ENTRIES` | macro | `include/freedom_config.h:188` | `#define FC_FRAME_IMG_MEMO_ENTRIES` |
| `FC_GUI_STALL_LOG_MS` | macro | `include/freedom_config.h:35` | `#define FC_GUI_STALL_LOG_MS` |
| `FC_HEADLESS_VIEW_H` | macro | `include/freedom_config.h:57` | `#define FC_HEADLESS_VIEW_H` |
| `FC_HOVER_VIEW_MS` | macro | `include/freedom_config.h:161` | `#define FC_HOVER_VIEW_MS` |
| `FC_IMG_THREADS` | macro | `include/freedom_config.h:37` | `#define FC_IMG_THREADS` |
| `FC_JS_FRAGMENT_DEPTH` | macro | `include/freedom_config.h:53` | `#define FC_JS_FRAGMENT_DEPTH` |
| `FC_JS_IMAGE_BYTES` | macro | `include/freedom_config.h:191` | `#define FC_JS_IMAGE_BYTES` |
| `FC_KEY_RESPONSE_MS` | macro | `include/freedom_config.h:40` | `#define FC_KEY_RESPONSE_MS` |
| `FC_LAZY_IMAGE_MARGIN_PX` | macro | `include/freedom_config.h:142` | `#define FC_LAZY_IMAGE_MARGIN_PX` |
| `FC_LINKS_MAX` | macro | `include/freedom_config.h:185` | `#define FC_LINKS_MAX` |
| `FC_LINK_HREF_MAX` | macro | `include/freedom_config.h:186` | `#define FC_LINK_HREF_MAX` |
| `FC_MASK_CACHE_BYTES` | macro | `include/freedom_config.h:138` | `#define FC_MASK_CACHE_BYTES` |
| `FC_MASK_CACHE_ENTRIES` | macro | `include/freedom_config.h:139` | `#define FC_MASK_CACHE_ENTRIES` |
| `FC_MAX_AUTHOR_CSS_BYTES` | macro | `include/freedom_config.h:121` | `#define FC_MAX_AUTHOR_CSS_BYTES` |
| `FC_MAX_BOXES` | macro | `include/freedom_config.h:104` | `#define FC_MAX_BOXES` |
| `FC_MONO_DEFAULT_PX` | macro | `include/freedom_config.h:26` | `#define FC_MONO_DEFAULT_PX` |
| `FC_NET_LOAD_SETTLE_MS` | macro | `include/freedom_config.h:155` | `#define FC_NET_LOAD_SETTLE_MS` |
| `FC_NET_POLL_MS` | macro | `include/freedom_config.h:156` | `#define FC_NET_POLL_MS` |
| `FC_NET_TICK_SETTLE_MS` | macro | `include/freedom_config.h:159` | `#define FC_NET_TICK_SETTLE_MS` |
| `FC_PNG_MARGIN` | macro | `include/freedom_config.h:77` | `#define FC_PNG_MARGIN` |
| `FC_PNG_MAX_H` | macro | `include/freedom_config.h:82` | `#define FC_PNG_MAX_H` |
| `FC_PNG_PAGE_W` | macro | `include/freedom_config.h:20` | `#define FC_PNG_PAGE_W` |
| `FC_PREVIEW_HOLD_MS` | macro | `include/freedom_config.h:44` | `#define FC_PREVIEW_HOLD_MS` |
| `FC_PREVIEW_SCRIPT_BYTES` | macro | `include/freedom_config.h:43` | `#define FC_PREVIEW_SCRIPT_BYTES` |
| `FC_SHC_MAX_QUERIES` | macro | `include/freedom_config.h:133` | `#define FC_SHC_MAX_QUERIES` |
| `FC_SHC_MAX_TEXT_BYTES` | macro | `include/freedom_config.h:127` | `#define FC_SHC_MAX_TEXT_BYTES` |
| `FC_SMOOTH_SCROLL_ANCHOR_MS` | macro | `include/freedom_config.h:47` | `#define FC_SMOOTH_SCROLL_ANCHOR_MS` |
| `FC_SMOOTH_SCROLL_FRAME_MS` | macro | `include/freedom_config.h:32` | `#define FC_SMOOTH_SCROLL_FRAME_MS` |
| `FC_SMOOTH_SCROLL_MS` | macro | `include/freedom_config.h:31` | `#define FC_SMOOTH_SCROLL_MS` |
| `FC_TABLE_TRACK_MAX_PX` | macro | `include/freedom_config.h:165` | `#define FC_TABLE_TRACK_MAX_PX` |
| `FC_TAB_OP_NET_BUDGET_MS` | macro | `include/freedom_config.h:148` | `#define FC_TAB_OP_NET_BUDGET_MS` |
| `FC_TRUSTED_JS_BUDGET_MS` | macro | `include/freedom_config.h:63` | `#define FC_TRUSTED_JS_BUDGET_MS` |
| `FC_TRUSTED_JS_HEAP_BYTES` | macro | `include/freedom_config.h:178` | `#define FC_TRUSTED_JS_HEAP_BYTES` |
| `FC_TRUSTED_TASK_BUDGET_MS` | macro | `include/freedom_config.h:69` | `#define FC_TRUSTED_TASK_BUDGET_MS` |
| `FC_UI_FONT_SIZE` | macro | `include/freedom_config.h:113` | `#define FC_UI_FONT_SIZE` |
| `FC_WASM_HEAP_BYTES` | macro | `include/freedom_config.h:179` | `#define FC_WASM_HEAP_BYTES` |
| `FC_WASM_INSN_PER_CALL` | macro | `include/freedom_config.h:171` | `#define FC_WASM_INSN_PER_CALL` |
| `FC_WASM_MAX_IMPORTS` | macro | `include/freedom_config.h:172` | `#define FC_WASM_MAX_IMPORTS` |
| `FC_WASM_MAX_MODULE_BYTES` | macro | `include/freedom_config.h:168` | `#define FC_WASM_MAX_MODULE_BYTES` |
| `FC_WASM_MAX_PAGES` | macro | `include/freedom_config.h:169` | `#define FC_WASM_MAX_PAGES` |
| `FC_WASM_STACK_BYTES` | macro | `include/freedom_config.h:170` | `#define FC_WASM_STACK_BYTES` |
| `FC_WEBEXT_TASK_BUDGET_MS` | macro | `include/freedom_config.h:73` | `#define FC_WEBEXT_TASK_BUDGET_MS` |
| `FC_WEBREQUEST_TIMEOUT_MS` | macro | `include/freedom_config.h:197` | `#define FC_WEBREQUEST_TIMEOUT_MS` |
| `FC_WEBREQUEST_WINDOW_MS` | macro | `include/freedom_config.h:198` | `#define FC_WEBREQUEST_WINDOW_MS` |
| `FC_WORKER_DATA_BYTES` | macro | `include/freedom_config.h:175` | `#define FC_WORKER_DATA_BYTES` |
| `FREEDOM_CONFIG_H` | macro | `include/freedom_config.h:14` | `#define FREEDOM_CONFIG_H` |
| `FREEDOM_GL_WIRE_H` | macro | `include/gl_wire.h:2` | `#define FREEDOM_GL_WIRE_H` |
| `GLW_FLAG_ALPHA` | macro | `include/gl_wire.h:144` | `#define GLW_FLAG_ALPHA` |
| `GLW_FLAG_DEPTH` | macro | `include/gl_wire.h:145` | `#define GLW_FLAG_DEPTH` |
| `GLW_FLAG_STENCIL` | macro | `include/gl_wire.h:146` | `#define GLW_FLAG_STENCIL` |
| `GLW_FLAG_WEBGL2` | macro | `include/gl_wire.h:143` | `#define GLW_FLAG_WEBGL2` |
| `GLW_HDR_BYTES` | macro | `include/gl_wire.h:142` | `#define GLW_HDR_BYTES` |
| `GLW_MAX_ARGS` | macro | `include/gl_wire.h:20` | `#define GLW_MAX_ARGS` |
| `GLW_MAX_ATTRIBS` | macro | `include/gl_wire.h:26` | `#define GLW_MAX_ATTRIBS` |
| `GLW_MAX_BUFFER` | macro | `include/gl_wire.h:25` | `#define GLW_MAX_BUFFER` |
| `GLW_MAX_CONTEXTS` | macro | `include/gl_wire.h:147` | `#define GLW_MAX_CONTEXTS` |
| `GLW_MAX_DIM` | macro | `include/gl_wire.h:22` | `#define GLW_MAX_DIM` |
| `GLW_MAX_DRAW` | macro | `include/gl_wire.h:29` | `#define GLW_MAX_DRAW` |
| `GLW_MAX_NAME` | macro | `include/gl_wire.h:24` | `#define GLW_MAX_NAME` |
| `GLW_MAX_OBJECTS` | macro | `include/gl_wire.h:21` | `#define GLW_MAX_OBJECTS` |
| `GLW_MAX_REPLY` | macro | `include/gl_wire.h:30` | `#define GLW_MAX_REPLY` |
| `GLW_MAX_SHADER` | macro | `include/gl_wire.h:23` | `#define GLW_MAX_SHADER` |
| `GLW_MAX_STREAM` | macro | `include/gl_wire.h:19` | `#define GLW_MAX_STREAM` |
| `GLW_MAX_UNIFORM` | macro | `include/gl_wire.h:28` | `#define GLW_MAX_UNIFORM` |
| `GLW_MAX_UNITS` | macro | `include/gl_wire.h:27` | `#define GLW_MAX_UNITS` |
| `flags` | type_alias | `include/gl_wire.h:148` | `typedef struct glw_hdr { uint32_t ctx, w, h, flags;` |
| `glw_cmd` | struct | `include/gl_wire.h:133` | `` |
| `glw_hdr` | struct | `include/gl_wire.h:149` | `` |
| `glw_image_bytes` | function | `include/gl_wire.h:171` | `size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);` |
| `glw_is_query` | function | `include/gl_wire.h:177` | `int glw_is_query(uint16_t op);` |
| `glw_next` | function | `include/gl_wire.h:158` | `int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);` |
| `glw_op` | enum | `include/gl_wire.h:44` | `` |
| `glw_reply` | struct | `include/gl_wire.h:180` | `` |
| `glw_reply_next` | function | `include/gl_wire.h:181` | `int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);` |
| `glw_status` | enum | `include/gl_wire.h:32` | `` |
| `glw_ukind` | enum | `include/gl_wire.h:125` | `` |
| `glw_uniform_comps` | function | `include/gl_wire.h:174` | `uint32_t glw_uniform_comps(uint32_t kind);` |
| `glw_write_hdr` | function | `include/gl_wire.h:154` | `void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);` |
| `op` | type_alias | `include/gl_wire.h:132` | `typedef struct glw_cmd { uint16_t op;` |
| `seq` | type_alias | `include/gl_wire.h:180` | `typedef struct glw_reply { uint32_t seq;` |
| `FREEDOM_GPU_PROC_H` | macro | `include/gpu_proc.h:2` | `#define FREEDOM_GPU_PROC_H` |
| `GPU_DEADLINE_MS` | macro | `include/gpu_proc.h:32` | `#define GPU_DEADLINE_MS` |
| `gpu_client` | type_alias | `include/gpu_proc.h:33` | `typedef struct gpu_client gpu_client;` |
| `gpu_client_free` | function | `include/gpu_proc.h:46` | `void gpu_client_free(gpu_client *g);` |
| `gpu_client_new` | function | `include/gpu_proc.h:38` | `gpu_client *gpu_client_new(const char *exe);` |
| `gpu_client_reset` | function | `include/gpu_proc.h:45` | `void gpu_client_reset(gpu_client *g);` |
| `gpu_exec` | type_alias | `include/gpu_proc.h:52` | `typedef struct gpu_exec gpu_exec;` |

Next: [SYMBOLS_p9.md](SYMBOLS_p9.md)
