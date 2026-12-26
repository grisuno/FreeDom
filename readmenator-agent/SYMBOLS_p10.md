# Symbols (page 10 of 41)
Previous: [SYMBOLS_p9.md](SYMBOLS_p9.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `xa_tab` | struct | `include/ext_api.h:72` | `` |
| `xa_tab_events` | function | `include/ext_api.h:147` | `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);` |
| `xa_tab_op` | enum | `include/ext_api.h:65` | `` |
| `FREEDOM_EXT_BUF_H` | macro | `include/ext_buf.h:6` | `#define FREEDOM_EXT_BUF_H` |
| `XB_MAX` | macro | `include/ext_buf.h:12` | `#define XB_MAX` |
| `xb` | struct | `include/ext_buf.h:14` | `` |
| `xb_put` | function | `include/ext_buf.h:16` | `static inline void xb_put(xb *b, const char *s, size_t l)` |
| `xb_puts` | function | `include/ext_buf.h:32` | `static inline void xb_puts(xb *b, const char *s)` |
| `xb_str` | function | `include/ext_buf.h:35` | `static inline void xb_str(xb *b, const char *s, size_t l)` |
| `FREEDOM_EXT_HOST_H` | macro | `include/ext_host.h:2` | `#define FREEDOM_EXT_HOST_H` |
| `XH_GATE_INIT` | macro | `include/ext_host.h:84` | `#define XH_GATE_INIT` |
| `XH_MAX_FILTER` | macro | `include/ext_host.h:22` | `#define XH_MAX_FILTER` |
| `XH_MAX_INBOX` | macro | `include/ext_host.h:19` | `#define XH_MAX_INBOX` |
| `XH_MAX_OUTBOX` | macro | `include/ext_host.h:20` | `#define XH_MAX_OUTBOX` |
| `ext` | type_alias | `include/ext_host.h:28` | `typedef struct xh_out { uint16_t ext;` |
| `mu` | type_alias | `include/ext_host.h:77` | `typedef struct xh_gate { pthread_mutex_t mu;` |
| `xh_filter_body` | function | `include/ext_host.h:72` | `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` |
| `xh_gate` | struct | `include/ext_host.h:77` | `` |
| `xh_gate_filter` | function | `include/ext_host.h:89` | `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **body, size_t *len);` |
| `xh_gate_set` | function | `include/ext_host.h:85` | `void xh_gate_set(xh_gate *t, xh_group *g);` |
| `xh_group` | type_alias | `include/ext_host.h:23` | `typedef struct xh_group xh_group;` |
| `xh_group_fd` | function | `include/ext_host.h:50` | `int xh_group_fd(const xh_group *g);` |
| `xh_group_free` | function | `include/ext_host.h:92` | `void xh_group_free(xh_group *g);` |
| `xh_group_has` | function | `include/ext_host.h:53` | `int xh_group_has(const xh_group *g, uint16_t ext);` |
| `xh_group_post` | function | `include/ext_host.h:57` | `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len);` |
| `xh_group_start` | function | `include/ext_host.h:47` | `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose);` |
| `xh_group_take` | function | `include/ext_host.h:60` | `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap);` |
| `xh_net` | struct | `include/ext_host.h:37` | `` |
| `xh_out` | struct | `include/ext_host.h:28` | `` |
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
| `xi_offer` | function | `include/ext_install.h:46` | `int xi_offer(const char *url, const char *content_type);` |
| `xi_status` | enum | `include/ext_install.h:24` | `` |
| `xi_status_text` | function | `include/ext_install.h:56` | `const char *xi_status_text(xi_status st);` |
| `xi_stem` | function | `include/ext_install.h:53` | `int xi_stem(const char *id, char *out, size_t cap);` |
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
| `FREEDOM_EXT_PIN_H` | macro | `include/ext_pin.h:2` | `#define FREEDOM_EXT_PIN_H` |
| `XPN_FROM_MAX` | macro | `include/ext_pin.h:19` | `#define XPN_FROM_MAX` |
| `XPN_HEX` | macro | `include/ext_pin.h:20` | `#define XPN_HEX` |
| `XPN_ID_MAX` | macro | `include/ext_pin.h:17` | `#define XPN_ID_MAX` |
| `XPN_MAX` | macro | `include/ext_pin.h:16` | `#define XPN_MAX` |
| `XPN_SAY_MAX` | macro | `include/ext_pin.h:22` | `#define XPN_SAY_MAX` |
| `XPN_TEXT_MAX` | macro | `include/ext_pin.h:21` | `#define XPN_TEXT_MAX` |
| `XPN_VER_MAX` | macro | `include/ext_pin.h:18` | `#define XPN_VER_MAX` |
| `id` | type_alias | `include/ext_pin.h:23` | `typedef struct xpn_rec { char id[XPN_ID_MAX];` |
| `v` | type_alias | `include/ext_pin.h:30` | `typedef struct xpn_list { xpn_rec v[XPN_MAX];` |
| `xpn_drop` | function | `include/ext_pin.h:57` | `void xpn_drop(xpn_list *l, const char *id);` |
| `xpn_find` | function | `include/ext_pin.h:55` | `const xpn_rec *xpn_find(const xpn_list *l, const char *id);` |
| `xpn_judge` | function | `include/ext_pin.h:50` | `unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, const char *next_perms);` |
| `xpn_list` | struct | `include/ext_pin.h:31` | `` |
| `xpn_put` | function | `include/ext_pin.h:56` | `int xpn_put(xpn_list *l, const xpn_rec *r);` |
| `xpn_read` | function | `include/ext_pin.h:62` | `int xpn_read(const char *s, size_t n, xpn_list *l);` |
| `xpn_rec` | struct | `include/ext_pin.h:24` | `` |
| `xpn_say` | function | `include/ext_pin.h:53` | `size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX]);` |
| `xpn_version_cmp` | function | `include/ext_pin.h:46` | `int xpn_version_cmp(const char *a, const char *b);` |
| `xpn_write` | function | `include/ext_pin.h:60` | `size_t xpn_write(const xpn_list *l, char *out, size_t cap);` |
| `FREEDOM_EXT_PROMPT_H` | macro | `include/ext_prompt.h:2` | `#define FREEDOM_EXT_PROMPT_H` |
| `XPR_ARM_MS` | macro | `include/ext_prompt.h:23` | `#define XPR_ARM_MS` |
| `XPR_MAX_ROWS` | macro | `include/ext_prompt.h:19` | `#define XPR_MAX_ROWS` |
| `XPR_NAME_MAX` | macro | `include/ext_prompt.h:21` | `#define XPR_NAME_MAX` |
| `XPR_ROW_MAX` | macro | `include/ext_prompt.h:20` | `#define XPR_ROW_MAX` |
| `XPR_WIDTH` | macro | `include/ext_prompt.h:22` | `#define XPR_WIDTH` |
| `act` | type_alias | `include/ext_prompt.h:50` | `typedef struct xpr_button { xpr_act act;` |
| `panel` | type_alias | `include/ext_prompt.h:52` | `typedef struct xpr_panel { chl_rect panel;` |
| `stage` | type_alias | `include/ext_prompt.h:30` | `typedef struct xpr_in { xpr_stage stage;` |
| `text` | type_alias | `include/ext_prompt.h:43` | `typedef struct xpr_row { char text[XPR_ROW_MAX];` |
| `xpr_act` | enum | `include/ext_prompt.h:27` | `` |
| `xpr_armed` | function | `include/ext_prompt.h:76` | `int xpr_armed(uint64_t shown_ms, uint64_t now_ms);` |
| `xpr_build` | function | `include/ext_prompt.h:70` | `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top, xpr_measure measure, void...` |
| `xpr_button` | struct | `include/ext_prompt.h:51` | `` |
| `xpr_font` | enum | `include/ext_prompt.h:29` | `` |
| `xpr_hit` | function | `include/ext_prompt.h:73` | `int xpr_hit(const xpr_panel *p, double x, double y);` |
| `xpr_in` | struct | `include/ext_prompt.h:31` | `` |
| `xpr_panel` | struct | `include/ext_prompt.h:53` | `` |
| `xpr_permission_text` | function | `include/ext_prompt.h:80` | `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap);` |
| `xpr_row` | struct | `include/ext_prompt.h:44` | `` |
| `xpr_stage` | enum | `include/ext_prompt.h:25` | `` |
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
| `FBP_COORD_MAX` | macro | `include/fb_panes.h:96` | `#define FBP_COORD_MAX` |
| `FBP_CSS_MARK_COLS` | macro | `include/fb_panes.h:64` | `#define FBP_CSS_MARK_COLS` |
| `FBP_EDIT_EXPR_MAX` | macro | `include/fb_panes.h:66` | `#define FBP_EDIT_EXPR_MAX` |
| `FBP_EDIT_MAX` | macro | `include/fb_panes.h:65` | `#define FBP_EDIT_MAX` |
| `FBP_EXPR_MAX` | macro | `include/fb_panes.h:31` | `#define FBP_EXPR_MAX` |
| `FBP_PICKED` | macro | `include/fb_panes.h:81` | `#define FBP_PICKED` |
| `FBP_SELECTOR_MAX` | macro | `include/fb_panes.h:30` | `#define FBP_SELECTOR_MAX` |
| `FREEDOM_FB_PANES_H` | macro | `include/fb_panes.h:2` | `#define FREEDOM_FB_PANES_H` |
| `document` | function | `include/fb_panes.h:94` | `* document (px, each within +-FBP_COORD_MAX) and its label without brackets or controls, cut to cap at a *...` |
| `fbp_css_edit_expr` | function | `include/fb_panes.h:70` | `size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap);` |
| `fbp_css_kind` | enum | `include/fb_panes.h:61` | `` |
| `fbp_expr` | function | `include/fb_panes.h:57` | `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap);` |
| `fbp_is_pane` | function | `include/fb_panes.h:49` | `int fbp_is_pane(int tab);` |
| `fbp_js_quote` | function | `include/fb_panes.h:53` | `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap);` |
| `fbp_pick` | enum | `include/fb_panes.h:83` | `` |
| `fbp_pick_expr` | function | `include/fb_panes.h:91` | `size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap);` |
| `fbp_src_code` | function | `include/fb_panes.h:76` | `long fbp_src_code(const char *pane, long line);` |
| `fbp_src_line` | function | `include/fb_panes.h:74` | `int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len);` |
| `fbp_src_pick` | function | `include/fb_panes.h:78` | `int fbp_src_pick(const char *pane, long line);` |
| `fbp_tab` | enum | `include/fb_panes.h:17` | `` |
| `fbp_tab_at` | function | `include/fb_panes.h:46` | `int fbp_tab_at(double x, double cell_w, double pad_cells);` |
| `fbp_tab_from_name` | function | `include/fb_panes.h:37` | `int fbp_tab_from_name(const char *name);` |
| `fbp_tab_label` | function | `include/fb_panes.h:34` | `const char *fbp_tab_label(int tab);` |
| `fbp_tab_span` | function | `include/fb_panes.h:43` | `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w);` |
| `fbp_tab_wrap` | function | `include/fb_panes.h:40` | `int fbp_tab_wrap(int tab, int dir);` |
| `FG_MAX_FILES` | macro | `include/file_grant.h:18` | `#define FG_MAX_FILES` |
| `FG_MAX_PIECE` | macro | `include/file_grant.h:19` | `#define FG_MAX_PIECE` |
| `FG_SCHEME` | macro | `include/file_grant.h:16` | `#define FG_SCHEME` |
| `FG_TOKEN_HEX` | macro | `include/file_grant.h:17` | `#define FG_TOKEN_HEX` |
| `FREEDOM_FILE_GRANT_H` | macro | `include/file_grant.h:2` | `#define FREEDOM_FILE_GRANT_H` |
| `fg_clear` | function | `include/file_grant.h:26` | `void fg_clear(fg_set *s);` |
| `fg_free` | function | `include/file_grant.h:24` | `void fg_free(fg_set *s);` |
| `fg_new` | function | `include/file_grant.h:23` | `fg_set *fg_new(void);` |
| `fg_read` | function | `include/file_grant.h:34` | `int fg_read(fg_set *s, const char *url, char **out, size_t *len);` |
| `fg_set` | type_alias | `include/file_grant.h:20` | `typedef struct fg_set fg_set;` |
| `out` | function | `include/file_grant.h:29` | `* at out (NUL-terminated). Returns its length, 0 when it was not granted. */ size_t fg_add(fg_set *s, const char...` |
| `FPK_LABEL_MAX` | macro | `include/file_picker.h:20` | `#define FPK_LABEL_MAX` |
| `FPK_ROW_H` | macro | `include/file_picker.h:19` | `#define FPK_ROW_H` |
| `FREEDOM_FILE_PICKER_H` | macro | `include/file_picker.h:2` | `#define FREEDOM_FILE_PICKER_H` |
| `fpk_accepts` | function | `include/file_picker.h:41` | `int fpk_accepts(const char *accept, const char *name);` |
| `fpk_build` | function | `include/file_picker.h:62` | `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l);` |
| `fpk_cmp` | function | `include/file_picker.h:47` | `int fpk_cmp(const fpk_entry *a, const fpk_entry *b);` |
| `fpk_entry` | struct | `include/file_picker.h:22` | `` |
| `fpk_join` | function | `include/file_picker.h:50` | `int fpk_join(const char *dir, const char *name, char *out, size_t cap);` |
| `fpk_label` | function | `include/file_picker.h:56` | `size_t fpk_label(const char *name, char *out, size_t cap);` |
| `fpk_layout` | struct | `include/file_picker.h:33` | `` |
| `fpk_mime` | function | `include/file_picker.h:44` | `const char *fpk_mime(const char *name);` |
| `fpk_parent` | function | `include/file_picker.h:53` | `int fpk_parent(const char *path, char *out, size_t cap);` |
| `fpk_part` | enum | `include/file_picker.h:29` | `` |
| `fpk_scroll` | function | `include/file_picker.h:68` | `size_t fpk_scroll(const fpk_layout *l, size_t first, long row);` |
| `fpk_size_text` | function | `include/file_picker.h:59` | `void fpk_size_text(uint64_t bytes, char *out, size_t cap);` |
| `fpk_type` | function | `include/file_picker.h:71` | `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len);` |
| `open` | type_alias | `include/file_picker.h:32` | `typedef struct fpk_layout { chl_rect panel, title, up, path, places, list, all, cancel, open;` |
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
| `FX_AREA_MAX_CELLS` | macro | `include/flex_layout.h:181` | `#define FX_AREA_MAX_CELLS` |
| `FX_AREA_MAX_COLS` | macro | `include/flex_layout.h:180` | `#define FX_AREA_MAX_COLS` |
| `FX_AREA_MAX_ROWS` | macro | `include/flex_layout.h:179` | `#define FX_AREA_MAX_ROWS` |
| `FX_AREA_NAME_MAX` | macro | `include/flex_layout.h:182` | `#define FX_AREA_NAME_MAX` |
| `FX_ERR_NULL_ARG` | function | `include/flex_layout.h:306` | `* Returns FX_ERR_NULL_ARG (a required pointer NULL with n > 0), FX_ERR_RANGE * (negative h/avail, or n > FX_MAX_ITEMS);` |
| `FX_FLOAT_MIN_LINE` | macro | `include/flex_layout.h:286` | `#define FX_FLOAT_MIN_LINE` |
| `FX_GL_AUTO` | macro | `include/flex_layout.h:136` | `#define FX_GL_AUTO` |
| `FX_GL_LINE_MAX` | macro | `include/flex_layout.h:139` | `#define FX_GL_LINE_MAX` |
| `FX_GL_NAME_BASE` | macro | `include/flex_layout.h:142` | `#define FX_GL_NAME_BASE` |
| `FX_GL_NAME_MASK` | macro | `include/flex_layout.h:143` | `#define FX_GL_NAME_MASK` |
| `FX_GL_SPAN_BASE` | macro | `include/flex_layout.h:137` | `#define FX_GL_SPAN_BASE` |
| `FX_GL_SPAN_MAX` | macro | `include/flex_layout.h:138` | `#define FX_GL_SPAN_MAX` |
| `FX_GRID_COLS_MAX` | macro | `include/flex_layout.h:165` | `#define FX_GRID_COLS_MAX` |
| `FX_LINE_NAMES_MAX` | macro | `include/flex_layout.h:211` | `#define FX_LINE_NAMES_MAX` |
| `FX_MAUTO_BOTTOM` | macro | `include/flex_layout.h:416` | `#define FX_MAUTO_BOTTOM` |
| `FX_MAUTO_TOP` | macro | `include/flex_layout.h:415` | `#define FX_MAUTO_TOP` |
| `FX_MAX_COLUMNS` | macro | `include/flex_layout.h:348` | `#define FX_MAX_COLUMNS` |
| `FX_MAX_ITEMS` | macro | `include/flex_layout.h:28` | `#define FX_MAX_ITEMS` |
| `basis` | type_alias | `include/flex_layout.h:51` | `typedef struct fx_item { double basis;` |
| `bottom` | type_alias | `include/flex_layout.h:292` | `typedef struct fx_float_rect { double top, bottom;` |
| `cols` | type_alias | `include/flex_layout.h:187` | `typedef struct fx_area_map { int rows, cols;` |
| `empty` | function | `include/flex_layout.h:221` | `* table empty (no names: the side falls to auto), never half a table. */ void fx_line_names_parse(const char...` |
| `fx_abspos_static` | function | `include/flex_layout.h:37` | `void fx_abspos_static(int justify, int align, int direction, double cw, double ch, double w, double h, double *dx...` |
| `fx_area_map` | struct | `include/flex_layout.h:187` | `` |
| `fx_auto_min_size` | function | `include/flex_layout.h:343` | `double fx_auto_min_size(double min_content, double basis, double author_min, int scroll_container);` |
| `fx_autofill_count` | function | `include/flex_layout.h:162` | `size_t fx_autofill_count(double avail, double gap, double minw);` |
| `fx_cross_offset` | function | `include/flex_layout.h:432` | `double fx_cross_offset(double avail, double w, int align, int mauto_l, int mauto_r);` |
| `fx_float_rect` | struct | `include/flex_layout.h:292` | `` |
| `fx_grid_area_hash` | function | `include/flex_layout.h:196` | `unsigned fx_grid_area_hash(const char *name);` |
| `fx_grid_area_side` | function | `include/flex_layout.h:226` | `void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end);` |
| `fx_grid_cell` | function | `include/flex_layout.h:91` | `void fx_grid_cell(size_t index, size_t ncols, size_t *row, size_t *col);` |
| `fx_grid_column_count` | function | `include/flex_layout.h:172` | `int fx_grid_column_count(int flow, int cols, int rows, size_t items);` |
| `fx_grid_line_parse` | function | `include/flex_layout.h:150` | `int fx_grid_line_parse(const char *v, int *start, int *end);` |
| `fx_grid_line_resolve` | function | `include/flex_layout.h:155` | `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span);` |
| `fx_grid_names_resolve` | function | `include/flex_layout.h:231` | `void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col, int ntracks, int *start...` |
| `fx_hypothetical` | function | `include/flex_layout.h:62` | `double fx_hypothetical(double basis, double min, double max);` |
| `fx_item` | struct | `include/flex_layout.h:51` | `` |
| `fx_justify` | enum | `include/flex_layout.h:40` | `` |
| `fx_justify_name` | function | `include/flex_layout.h:399` | `const char *fx_justify_name(fx_justify j);` |
| `fx_line_names` | struct | `include/flex_layout.h:213` | `` |
| `fx_result` | struct | `include/flex_layout.h:65` | `` |
| `fx_status` | enum | `include/flex_layout.h:70` | `` |
| `height` | function | `include/flex_layout.h:405` | `* used height (h_out);` |
| `it` | function | `include/flex_layout.h:422` | `* children that claim it (spec/flex_layout.md, tanda 44): proportionally to * grow[i] (x100) when any grows, else...` |
| `n` | type_alias | `include/flex_layout.h:212` | `typedef struct fx_line_names { int n;` |
| `number` | function | `include/flex_layout.h:135` | `* line number (negative counts from the end). */ #define FX_GL_AUTO 0 #define FX_GL_SPAN_BASE (1 << 20) #define...` |
| `offset` | function | `include/flex_layout.h:239` | `* offset (from the content start, clamped to >= 0) to out_x[n]. The band does NOT wrap * (v1): an item that would...` |
| `out` | function | `include/flex_layout.h:79` | `* fx_result to out (caller-owned). n == 0 is a no-op (out may be NULL). */ fx_status fx_flex_line(const fx_item...` |
| `pos` | type_alias | `include/flex_layout.h:65` | `typedef struct fx_result { double pos;` |
| `required` | function | `include/flex_layout.h:252` | `* out_row is required (NULL with n > 0 yields FX_ERR_NULL_ARG);` |
| `shrunk` | function | `include/flex_layout.h:110` | `* shrunk (the grid overflows). minv NULL = all zero. Same errors otherwise. */ fx_status...` |
| `size` | function | `include/flex_layout.h:77` | `* content size (px);` |
| `space` | function | `include/flex_layout.h:312` | `* line order: positive free space (avail - sizes - gaps) is split equally among every * auto margin...` |
| `stored` | function | `include/flex_layout.h:276` | `* stored (a % width travels as per-mille: half a per-mille of its basis). An item * still fits a row when the...` |
| `widths` | function | `include/flex_layout.h:262` | `* the OUTER widths (width + ml + mr, clamped >= 0, so a negative margin narrows * the slot and a positive one widens...` |
| `win` | function | `include/flex_layout.h:430` | `* margins win (both = centre, left only = end);` |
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
| `FM_BOUNDARY_MAX` | macro | `include/form.h:77` | `#define FM_BOUNDARY_MAX` |
| `FM_CONTENT_TYPE_URLENCODED` | variable | `include/form.h:88` | `extern const char FM_CONTENT_TYPE_URLENCODED[];` |
| `FM_MAX_FIELDS` | macro | `include/form.h:31` | `#define FM_MAX_FIELDS` |
| `FM_MULTIPART_MAX` | macro | `include/form.h:76` | `#define FM_MULTIPART_MAX` |
| `FM_URL_MAX` | macro | `include/form.h:29` | `#define FM_URL_MAX` |
| `FREEDOM_FORM_H` | macro | `include/form.h:2` | `#define FREEDOM_FORM_H` |
| `fm_block_reason` | enum | `include/form.h:45` | `` |
| `fm_field` | struct | `include/form.h:37` | `` |
| `fm_kind` | enum | `include/form.h:39` | `` |
| `fm_method` | enum | `include/form.h:33` | `` |
| `fm_part` | struct | `include/form.h:69` | `` |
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
| `fb_buffer` | struct | `include/frame_host.h:168` | `` |
| `fh_apply_top` | function | `include/frame_host.h:83` | `void fh_apply_top(fh_host *h, const tab_page *page);` |
| `fh_console` | function | `include/frame_host.h:169` | `const struct fb_buffer *fh_console(const fh_host *h);` |
| `fh_count` | function | `include/frame_host.h:95` | `int fh_count(const fh_host *h);` |
| `fh_engine_at` | function | `include/frame_host.h:75` | `void *fh_engine_at(const fh_host *h, int i);` |
| `fh_frame_engine` | function | `include/frame_host.h:74` | `void *fh_frame_engine(const fh_host *h, const char *url);` |
| `fh_frame_uid` | function | `include/frame_host.h:122` | `uint32_t fh_frame_uid(const fh_host *h, const char *url);` |
| `fh_frame_video` | function | `include/frame_host.h:108` | `const char *fh_frame_video(const fh_host *h, const char *url);` |
| `fh_frame_view` | function | `include/frame_host.h:105` | `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out);` |
| `fh_free` | function | `include/frame_host.h:79` | `void fh_free(fh_host *h);` |
| `fh_generation` | function | `include/frame_host.h:163` | `unsigned fh_generation(const fh_host *h);` |
| `fh_host` | type_alias | `include/frame_host.h:22` | `typedef struct fh_host fh_host;` |
| `fh_name_url` | function | `include/frame_host.h:63` | `const char *fh_name_url(const char *name);` |
| `fh_new` | function | `include/frame_host.h:31` | `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx, fh_top_msg_fn top_msg, void *top_ctx);` |
| `fh_set_async` | function | `include/frame_host.h:37` | `void fh_set_async(fh_host *h, int on);` |
| `fh_set_cookie_jar` | function | `include/frame_host.h:40` | `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn);` |
| `fh_set_extensions` | function | `include/frame_host.h:57` | `void fh_set_extensions(fh_host *h, const struct wxs_store *s);` |
| `fh_set_geometry` | function | `include/frame_host.h:92` | `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g);` |
| `fh_set_layout` | function | `include/frame_host.h:51` | `void fh_set_layout(fh_host *h, fh_layout_fn fn, void *ctx);` |
| `fh_set_media_decoder` | function | `include/frame_host.h:52` | `void fh_set_media_decoder(fh_host *h, tab_media_fn fn, tab_pcm_fn pcm);` |
| `fh_set_media_engine` | function | `include/frame_host.h:70` | `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close);` |
| `fh_set_port_hook` | function | `include/frame_host.h:160` | `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid);` |
| `fh_set_text` | function | `include/frame_host.h:45` | `void fh_set_text(fh_host *h, tab_text_fn fn);` |
| `fh_set_window_hooks` | function | `include/frame_host.h:119` | `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx);` |
| `fh_tick` | function | `include/frame_host.h:87` | `int fh_tick(fh_host *h, int elapsed_ms);` |
| `fh_window_busy` | function | `include/frame_host.h:151` | `int fh_window_busy(fh_host *h, uint32_t uid);` |
| `fh_window_click` | function | `include/frame_host.h:131` | `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node);` |
| `fh_window_click_at` | function | `include/frame_host.h:133` | `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y);` |
| `fh_window_event` | function | `include/frame_host.h:148` | `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len);` |
| `fh_window_key` | function | `include/frame_host.h:144` | `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text);` |
| `fh_window_mouse` | function | `include/frame_host.h:138` | `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types, int client_x, int client_y, int...` |
| `fh_window_tab` | function | `include/frame_host.h:128` | `tab *fh_window_tab(const fh_host *h, uint32_t uid);` |
| `fh_window_uids` | function | `include/frame_host.h:99` | `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap);` |
| `fh_window_url` | function | `include/frame_host.h:125` | `const char *fh_window_url(const fh_host *h, uint32_t uid);` |
| `it` | function | `include/frame_host.h:102` | `* confined worker last built it (NULL when no live frame has that URL);` |
| `written` | function | `include/frame_host.h:155` | `* Returns the length written (0 = none). Without a hook every transferred port is dropped. */ typedef size_t...` |
| `wxs_store` | struct | `include/frame_host.h:56` | `` |
| `FREEDOM_FRAME_POLICY_H` | macro | `include/frame_policy.h:2` | `#define FREEDOM_FRAME_POLICY_H` |
| `frp_embed_ok` | function | `include/frame_policy.h:22` | `int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n);` |
| `frp_sandbox` | function | `include/frame_policy.h:25` | `unsigned frp_sandbox(const char *tokens, size_t n);` |
| `frp_sandbox_csp` | function | `include/frame_policy.h:28` | `unsigned frp_sandbox_csp(const char *csp);` |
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
| `FREEDOM_BUILD_H` | macro | `include/freedom_build.h:3` | `#define FREEDOM_BUILD_H` |
| `freedom_build` | variable | `include/freedom_build.h:8` | `extern const char freedom_build[];` |
| `FC_ANCHOR_HOLD_MS` | macro | `include/freedom_config.h:56` | `#define FC_ANCHOR_HOLD_MS` |
| `FC_BLUR_CACHE_BYTES` | macro | `include/freedom_config.h:152` | `#define FC_BLUR_CACHE_BYTES` |
| `FC_BLUR_CACHE_ENTRIES` | macro | `include/freedom_config.h:153` | `#define FC_BLUR_CACHE_ENTRIES` |
| `FC_CANVAS_MAX_LIVE` | macro | `include/freedom_config.h:198` | `#define FC_CANVAS_MAX_LIVE` |
| `FC_CANVAS_MAX_PIXELS` | macro | `include/freedom_config.h:196` | `#define FC_CANVAS_MAX_PIXELS` |
| `FC_CANVAS_TOTAL_BYTES` | macro | `include/freedom_config.h:197` | `#define FC_CANVAS_TOTAL_BYTES` |
| `FC_CANVAS_VIEW_BYTES` | macro | `include/freedom_config.h:201` | `#define FC_CANVAS_VIEW_BYTES` |
| `FC_CLIPBOARD_MAX` | macro | `include/freedom_config.h:204` | `#define FC_CLIPBOARD_MAX` |
| `FC_EXT_POPUP_MAX_H` | macro | `include/freedom_config.h:218` | `#define FC_EXT_POPUP_MAX_H` |
| `FC_EXT_POPUP_MIN_H` | macro | `include/freedom_config.h:217` | `#define FC_EXT_POPUP_MIN_H` |
| `FC_EXT_POPUP_MIN_W` | macro | `include/freedom_config.h:219` | `#define FC_EXT_POPUP_MIN_W` |
| `FC_EXT_POPUP_W` | macro | `include/freedom_config.h:216` | `#define FC_EXT_POPUP_W` |
| `FC_EXT_STORAGE_SAVE_MS` | macro | `include/freedom_config.h:209` | `#define FC_EXT_STORAGE_SAVE_MS` |
| `FC_FLEX_MEASURE_W` | macro | `include/freedom_config.h:94` | `#define FC_FLEX_MEASURE_W` |
| `FC_FLEX_MIN_MEASURE_W` | macro | `include/freedom_config.h:100` | `#define FC_FLEX_MIN_MEASURE_W` |
| `FC_FONT_CHAIN_MAX` | macro | `include/freedom_config.h:105` | `#define FC_FONT_CHAIN_MAX` |
| `FC_FONT_FALLBACK_PX` | macro | `include/freedom_config.h:115` | `#define FC_FONT_FALLBACK_PX` |
| `FC_FRAME_IMG_MEMO_BYTES` | macro | `include/freedom_config.h:205` | `#define FC_FRAME_IMG_MEMO_BYTES` |
| `FC_FRAME_IMG_MEMO_ENTRIES` | macro | `include/freedom_config.h:202` | `#define FC_FRAME_IMG_MEMO_ENTRIES` |
| `FC_GUI_STALL_LOG_MS` | macro | `include/freedom_config.h:37` | `#define FC_GUI_STALL_LOG_MS` |
| `FC_HEADLESS_VIEW_H` | macro | `include/freedom_config.h:63` | `#define FC_HEADLESS_VIEW_H` |
| `FC_HOVER_VIEW_MS` | macro | `include/freedom_config.h:175` | `#define FC_HOVER_VIEW_MS` |
| `FC_IMAGE_PNG_MAX` | macro | `include/freedom_config.h:203` | `#define FC_IMAGE_PNG_MAX` |
| `FC_IMG_THREADS` | macro | `include/freedom_config.h:39` | `#define FC_IMG_THREADS` |
| `FC_JS_FRAGMENT_DEPTH` | macro | `include/freedom_config.h:59` | `#define FC_JS_FRAGMENT_DEPTH` |
| `FC_JS_IMAGE_BYTES` | macro | `include/freedom_config.h:206` | `#define FC_JS_IMAGE_BYTES` |
| `FC_KEY_RESPONSE_MS` | macro | `include/freedom_config.h:42` | `#define FC_KEY_RESPONSE_MS` |
| `FC_LAYOUT_SPACING` | macro | `include/freedom_config.h:50` | `#define FC_LAYOUT_SPACING` |
| `FC_LAYOUT_WAIT_MS` | macro | `include/freedom_config.h:49` | `#define FC_LAYOUT_WAIT_MS` |
| `FC_LAZY_IMAGE_MARGIN_PX` | macro | `include/freedom_config.h:156` | `#define FC_LAZY_IMAGE_MARGIN_PX` |
| `FC_LINKS_MAX` | macro | `include/freedom_config.h:199` | `#define FC_LINKS_MAX` |
| `FC_LINK_HREF_MAX` | macro | `include/freedom_config.h:200` | `#define FC_LINK_HREF_MAX` |
| `FC_MASK_CACHE_BYTES` | macro | `include/freedom_config.h:144` | `#define FC_MASK_CACHE_BYTES` |
| `FC_MASK_CACHE_ENTRIES` | macro | `include/freedom_config.h:145` | `#define FC_MASK_CACHE_ENTRIES` |
| `FC_MAX_AUTHOR_CSS_BYTES` | macro | `include/freedom_config.h:127` | `#define FC_MAX_AUTHOR_CSS_BYTES` |
| `FC_MAX_BOXES` | macro | `include/freedom_config.h:110` | `#define FC_MAX_BOXES` |
| `FC_MONO_DEFAULT_PX` | macro | `include/freedom_config.h:26` | `#define FC_MONO_DEFAULT_PX` |
| `FC_MOTION_GEOM_MS` | macro | `include/freedom_config.h:34` | `#define FC_MOTION_GEOM_MS` |
| `FC_NET_LOAD_SETTLE_MS` | macro | `include/freedom_config.h:169` | `#define FC_NET_LOAD_SETTLE_MS` |
| `FC_NET_POLL_MS` | macro | `include/freedom_config.h:170` | `#define FC_NET_POLL_MS` |
| `FC_NET_TICK_SETTLE_MS` | macro | `include/freedom_config.h:173` | `#define FC_NET_TICK_SETTLE_MS` |
| `FC_PNG_MARGIN` | macro | `include/freedom_config.h:83` | `#define FC_PNG_MARGIN` |
| `FC_PNG_MAX_H` | macro | `include/freedom_config.h:88` | `#define FC_PNG_MAX_H` |
| `FC_PNG_PAGE_W` | macro | `include/freedom_config.h:20` | `#define FC_PNG_PAGE_W` |
| `FC_PREVIEW_HOLD_MS` | macro | `include/freedom_config.h:46` | `#define FC_PREVIEW_HOLD_MS` |
| `FC_PREVIEW_SCRIPT_BYTES` | macro | `include/freedom_config.h:45` | `#define FC_PREVIEW_SCRIPT_BYTES` |
| `FC_SCALED_MAX_PIXELS` | macro | `include/freedom_config.h:149` | `#define FC_SCALED_MAX_PIXELS` |
| `FC_SHC_MAX_QUERIES` | macro | `include/freedom_config.h:139` | `#define FC_SHC_MAX_QUERIES` |
| `FC_SHC_MAX_TEXT_BYTES` | macro | `include/freedom_config.h:133` | `#define FC_SHC_MAX_TEXT_BYTES` |
| `FC_SMOOTH_SCROLL_ANCHOR_MS` | macro | `include/freedom_config.h:53` | `#define FC_SMOOTH_SCROLL_ANCHOR_MS` |

Next: [SYMBOLS_p11.md](SYMBOLS_p11.md)
