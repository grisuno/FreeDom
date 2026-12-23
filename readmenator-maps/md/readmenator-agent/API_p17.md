# API (page 17 of 26)
Previous: [API_p16.md](API_p16.md)

## src/ext_host.c
Depends on: `include/data_url.h`, `include/ext_host.h`, `include/js_ext.h`, `include/tab.h`, `include/webext.h`, `include/webext_store.h`
- `now_ms` (function) `src/ext_host.c:85` `static uint64_t now_ms(void)`
- `emit_locked` (function) `src/ext_host.c:92` `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)` -- int             efd; xh_host        *h[WX_MAX_EXTS]; size_t          n; xh_out          out[XH_MAX_OUTBOX]; size_t...
- `wait_of` (function) `src/ext_host.c:110` `static xh_wait *wait_of(xh_group *g, uint64_t id, uint16_t ext)` -- if (len == (size_t)-1 || (c = (char *)malloc(len + 1)) == NULL) return; memcpy(c, data, len); c[len] = '\0'; }...
- `piece_add` (function) `src/ext_host.c:117` `static int piece_add(xh_wait *w, const char *b64, size_t n)` -- o->len = (c != NULL) ? len : 0; uint64_t one = 1; ssize_t w = write(g->efd, &one, sizeof one); (void)w; } /* The...
- `web_request_locked` (function) `src/ext_host.c:134` `static int web_request_locked(xh_group *g, uint16_t ext, const char *d, size_t len)` -- A webRequest message of ext's background (under g->mu): a listener, or the answer to the one * question with that id...
- `package_path` (function) `src/ext_host.c:191` `static int package_path(const char *doc, const char *ref, char *out, size_t cap)` -- The package path ref names in the document at doc (both without the origin): dot segments resolved * (RFC 3986...
- `group_stopping` (function) `src/ext_host.c:219` `static int group_stopping(void *g)`
- `serve_background` (function) `src/ext_host.c:230` `static int serve_background(void *ctx, const char *method, const char *url, const char *body, siz...` -- The background's only window on anything outside it.
- `host_main` (function) `src/ext_host.c:256` `static void *host_main(void *arg)`
- `xh_group_start` (function) `src/ext_host.c:343` `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose)`
- `xh_group_fd` (function) `src/ext_host.c:395` `int xh_group_fd(const xh_group *g)`
- `host_of` (function) `src/ext_host.c:397` `static xh_host *host_of(const xh_group *g, uint16_t ext)`
- `xh_group_has` (function) `src/ext_host.c:403` `int xh_group_has(const xh_group *g, uint16_t ext)`
- `post_locked` (function) `src/ext_host.c:412` `static int post_locked(xh_host *h, const char *data, size_t len)`
- `xh_group_post` (function) `src/ext_host.c:423` `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)`
- `wait_answer` (function) `src/ext_host.c:433` `static int wait_answer(xh_group *g, uint64_t dl)` -- pthread_cond_broadcast(&h->g->cv); return 0; } int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t...
- `answered_locked` (function) `src/ext_host.c:441` `static wr_verdict answered_locked(xh_host *h, xh_wait *w, uint64_t dl)` -- int rc = post_locked(h, data, len); pthread_mutex_unlock(&g->mu); return rc; } /* Waits on g->acv until dl...
- `filter_none` (function) `src/ext_host.c:456` `static void filter_none(xh_host *h, uint64_t id)` -- xh_group *g = h->g; w->next = g->waits; g->waits = w; int late = 0; while (!w->done && !h->dead && !g->stop &&...
- `ask_locked` (function) `src/ext_host.c:463` `static wr_verdict ask_locked(xh_host *h, wr_event ev, const wr_request *r, unsigned wait_ms, char...` -- if (w->done) return w->v; if (h->dead || g->stop) return WR_PASS; fprintf(stderr, "freedom: extension background %s...
- `filter_locked` (function) `src/ext_host.c:482` `static int filter_locked(xh_host *h, const wr_request *r, unsigned wait_ms, uint8_t **body, size_...` -- if (!wait_answer(g, dl)) return WR_PASS; int block = 0; size_t n = 0; xh_wait w = { .id = ++g->ask, .ext = h->ext...
- `xh_filter_body` (function) `src/ext_host.c:503` `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **b...`
- `xh_web_request` (function) `src/ext_host.c:515` `wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...`
- `xh_gate_set` (function) `src/ext_host.c:544` `void xh_gate_set(xh_gate *t, xh_group *g)`
- `gate_in` (function) `src/ext_host.c:561` `static xh_group *gate_in(xh_gate *t)` -- t->g = NULL; if (old != NULL && t->users > 0) {   /* its askers pass; its hosts end when it is freed...
- `gate_out` (function) `src/ext_host.c:569` `static void gate_out(xh_gate *t)`
- `xh_gate_request` (function) `src/ext_host.c:575` `wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...`
- `xh_gate_filter` (function) `src/ext_host.c:586` `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **bo...`
- `xh_group_take` (function) `src/ext_host.c:594` `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)`
- `xh_group_free` (function) `src/ext_host.c:609` `void xh_group_free(xh_group *g)`

## src/ext_inject.c
Depends on: `include/ext_inject.h`, `include/json_lite.h`
- `xj_new` (function) `src/ext_inject.c:34` `xj_table *xj_new(void)`
- `slot_clear` (function) `src/ext_inject.c:36` `static void slot_clear(xj_slot *s)`
- `xj_free` (function) `src/ext_inject.c:41` `void xj_free(xj_table *t)`
- `xj_done_free` (function) `src/ext_inject.c:47` `void xj_done_free(xj_done *d)`
- `xj_live` (function) `src/ext_inject.c:53` `size_t xj_live(const xj_table *t)`
- `xj_open` (function) `src/ext_inject.c:59` `uint64_t xj_open(xj_table *t, uint32_t caller, uint16_t ext, uint64_t call, const uint32_t *uids,...`
- `xj_parse` (function) `src/ext_inject.c:79` `int xj_parse(const char *d, size_t len, uint64_t *id, const char **body, size_t *blen)`
- `finish` (function) `src/ext_inject.c:95` `static int finish(xj_slot *s, xj_done *out)` -- Builds the caller's answer when nobody is awaited any more.
- `json_ok` (function) `src/ext_inject.c:133` `static int json_ok(const char *j, size_t n, int must_string)`
- `put_text` (function) `src/ext_inject.c:140` `static int put_text(xj_target *t, int st, const char *j, size_t n)`
- `xj_answer` (function) `src/ext_inject.c:149` `int xj_answer(xj_table *t, uint64_t id, uint32_t uid, uint16_t ext, const char *body, size_t blen...`
- `xj_gone` (function) `src/ext_inject.c:172` `size_t xj_gone(xj_table *t, uint32_t uid, uint64_t id, xj_done *out, size_t cap)`
- `xj_bg_gone` (function) `src/ext_inject.c:187` `void xj_bg_gone(xj_table *t, uint16_t ext)`

## src/ext_install.c
Depends on: `include/ext_install.h`, `include/json_lite.h`, `include/webext.h`, `include/zip_read.h`
- `ieq_n` (function) `src/ext_install.c:19` `static int ieq_n(const char *a, const char *b, size_t n)`
- `essence_is` (function) `src/ext_install.c:26` `static int essence_is(const char *ct, const char *want)` -- #include "json_lite.h" #include "webext.h" #include "zip_read.h" static int lower(int c) { return (c >= 'A' && c <=...
- `xi_offer` (function) `src/ext_install.c:33` `int xi_offer(const char *url, const char *content_type)`
- `stem_char` (function) `src/ext_install.c:43` `static int stem_char(unsigned char c)`
- `xi_stem` (function) `src/ext_install.c:50` `int xi_stem(const char *src, char *out, size_t cap)` -- src as a file stem: outside the alphabet becomes '_', no leading '.', bounded. * 0 when nothing usable is left.
- `copy_clean` (function) `src/ext_install.c:69` `static void copy_clean(char *dst, size_t cap, const char *src)` -- while ((p[1] & 0xC0) == 0x80) ++p; out[n++] = '_'; continue; } out[n++] = stem_char(*p) ?
- `perms_has` (function) `src/ext_install.c:82` `static int perms_has(const char *out, const char *s, size_t len)` -- /* Copies text without control characters, cut on a UTF-8 boundary. static void copy_clean(char *dst, size_t cap...
- `perms_add` (function) `src/ext_install.c:94` `static int perms_add(char *out, size_t cap, size_t *n, const char *s, size_t len)` -- Appends one permission (printable ASCII only) to out, ", "-separated, once; when it would not * fit, ends the text...
- `perms_array` (function) `src/ext_install.c:115` `static int perms_array(const jsl_doc *d, int arr, char *out, size_t cap, size_t *n)` -- memcpy(out + k, "...", 4); n = k + 3; return 0; } if (*n) { out[(*n)++] = ','; out[(*n)++] = ' '; } for (size_t i =...
- `perms_of` (function) `src/ext_install.c:126` `static void perms_of(const jsl_doc *d, char *out, size_t cap)` -- } /* Adds the strings of array arr.
- `messages_of` (function) `src/ext_install.c:140` `static char *messages_of(const zr_archive *z, const jsl_doc *d, size_t *len)` -- static void perms_of(const jsl_doc *d, char *out, size_t cap) { static const char *const keys[] = { "permissions"...
- `xi_status_text` (function) `src/ext_install.c:163` `const char *xi_status_text(xi_status st)`
- `xi_check` (function) `src/ext_install.c:175` `xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)`

## src/ext_menu.c
Depends on: `include/ext_buf.h`, `include/ext_menu.h`, `include/webext.h`
- `dup_n` (function) `src/ext_menu.c:32` `static char *dup_n(const char *s, size_t n)`
- `list_free` (function) `src/ext_menu.c:39` `static void list_free(xu_list *l)`
- `item_free` (function) `src/ext_menu.c:45` `static void item_free(xu_item *t)`
- `xu_new` (function) `src/ext_menu.c:54` `xu_menu *xu_new(void)`
- `xu_clear` (function) `src/ext_menu.c:56` `void xu_clear(xu_menu *m)`
- `xu_free` (function) `src/ext_menu.c:62` `void xu_free(xu_menu *m)`
- `find` (function) `src/ext_menu.c:69` `static size_t find(const xu_menu *m, const char *id)`
- `id_of` (function) `src/ext_menu.c:76` `static char *id_of(const jsl_doc *d, int node)` -- void xu_free(xu_menu *m) { if (m == NULL) return; xu_clear(m); free(m->v); free(m); } static size_t find(const...
- `patterns` (function) `src/ext_menu.c:86` `static int patterns(const jsl_doc *d, int node, xu_list *out)`
- `given` (function) `src/ext_menu.c:101` `static int given(const jsl_doc *d, int node)`
- `truth` (function) `src/ext_menu.c:105` `static int truth(const jsl_doc *d, int node, int *out)`
- `fill` (function) `src/ext_menu.c:114` `static const char *fill(const xu_menu *m, xu_item *t, const jsl_doc *d, int props)` -- static int given(const jsl_doc *d, int node) { return node >= 0 && jsl_type_of(d, node) != JSL_NULL; } static int...
- `same_parent` (function) `src/ext_menu.c:168` `static int same_parent(const xu_item *a, const xu_item *b)`
- `uncheck_group` (function) `src/ext_menu.c:174` `static void uncheck_group(xu_menu *m, size_t at)` -- if (bad != NULL) { free(p); return bad; } free(t->parent); t->parent = p; } if (t->type != XU_SEPARATOR && (t->title...
- `xu_create` (function) `src/ext_menu.c:183` `int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why)`
- `copy_list` (function) `src/ext_menu.c:202` `static int copy_list(const xu_list *a, xu_list *b)`
- `xu_update` (function) `src/ext_menu.c:210` `int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why)`
- `xu_remove` (function) `src/ext_menu.c:231` `int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why)`
- `any_match` (function) `src/ext_menu.c:258` `static int any_match(const xu_list *l, const char *url)`
- `shows` (function) `src/ext_menu.c:265` `static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth)`
- `label_of` (function) `src/ext_menu.c:279` `static void label_of(const char *title, const char *sel, char *out, size_t cap)` -- static int shows(const xu_menu *m, const xu_item *t, const xu_ctx *c, unsigned depth) { unsigned on = c->on; if ((on...
- `add_level` (function) `src/ext_menu.c:299` `static void add_level(walk *w, const char *parent, unsigned depth)`
- `xu_rows` (function) `src/ext_menu.c:323` `size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap)`
- `put_text` (function) `src/ext_menu.c:330` `static void put_text(xb *b, const char *key, const char *s)`
- `is_group` (function) `src/ext_menu.c:338` `static int is_group(const xu_menu *m, const xu_item *t, const xu_ctx *c)`
- `xu_click` (function) `src/ext_menu.c:346` `char *xu_click(xu_menu *m, const char *id, const xu_ctx *c)`
- `put_list` (function) `src/ext_menu.c:376` `static void put_list(xb *b, const char *key, const xu_list *l)`
- `depth_of` (function) `src/ext_menu.c:388` `static size_t depth_of(const xu_menu *m, const xu_item *t)`
- `dump_item` (function) `src/ext_menu.c:394` `static void dump_item(xb *b, const xu_item *t)`
- `xu_dump` (function) `src/ext_menu.c:416` `char *xu_dump(const xu_menu *m)`
- `xu_restore` (function) `src/ext_menu.c:428` `xu_menu *xu_restore(const char *json, size_t len)`

## src/ext_msg.c
Depends on: `include/ext_msg.h`
- `kind_ok` (function) `src/ext_msg.c:11` `static int kind_ok(char k)`
- `xm_parse` (function) `src/ext_msg.c:13` `int xm_parse(const char *d, size_t len, xm_parsed *out)`
- `xm_format` (function) `src/ext_msg.c:36` `size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap)`
- `xm_init` (function) `src/ext_msg.c:47` `void xm_init(xm_router *x)`
- `xm_open` (function) `src/ext_msg.c:51` `uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,
  ...`
- `xm_close` (function) `src/ext_msg.c:72` `int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out)`
- `drop_where` (function) `src/ext_msg.c:85` `static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap)`
- `xm_gone` (function) `src/ext_msg.c:107` `size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap)`
- `xm_bg_gone` (function) `src/ext_msg.c:112` `size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap)`
- `xm_ports_live` (function) `src/ext_msg.c:116` `size_t xm_ports_live(const xm_router *x)`
- `port_of_window` (function) `src/ext_msg.c:123` `static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local)`
- `port_of_bg` (function) `src/ext_msg.c:129` `static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key)`
- `free_port` (function) `src/ext_msg.c:135` `static xm_port *free_port(xm_router *x)`
- `tab_prefix` (function) `src/ext_msg.c:141` `static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest)` -- } static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key) { for (size_t i = 0; i < XM_MAX_PORTS; ++i)...
- `xm_live` (function) `src/ext_msg.c:150` `size_t xm_live(const xm_router *x)`
- `deliver` (function) `src/ext_msg.c:159` `static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n,
...`
- `json_str` (function) `src/ext_msg.c:178` `static size_t json_str(const char *s, char *out, size_t cap)` -- char *p = (char *)malloc(need); if (p == NULL) return 0; int h = snprintf(p, 32, "%c\t%llu\t", kind, (unsigned long...
- `sender_json` (function) `src/ext_msg.c:199` `static size_t sender_json(const xm_sender *s, char *out, size_t cap)` -- if (*u == '"' || *u == '\\') { out[k++] = '\\'; out[k++] = (char)*u; } else if (*u < 0x20 || *u == 0x7f) { out[k++]...
- `xm_from_window` (function) `src/ext_msg.c:212` `int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
   ...`
- `xm_from_bg` (function) `src/ext_msg.c:255` `int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out)`
- `xm_notice` (function) `src/ext_msg.c:297` `int xm_notice(const xm_req *q, xm_delivery *out)`
- `xm_delivery_free` (function) `src/ext_msg.c:306` `void xm_delivery_free(xm_delivery *d)`

## src/ext_persist.c
Depends on: `include/disk_store.h`, `include/ext_persist.h`
- `xp_file_name` (function) `src/ext_persist.c:16` `int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1])`
- `path_of` (function) `src/ext_persist.c:33` `static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_...`
- `xp_load` (function) `src/ext_persist.c:43` `xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
- `xp_save` (function) `src/ext_persist.c:59` `xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
   ...`
- `xp_free` (function) `src/ext_persist.c:66` `void xp_free(uint8_t *buf, size_t len)`

## src/ext_prompt.c
Depends on: `include/ext_prompt.h`, `include/utf8_step.h`
- `put` (function) `src/ext_prompt.c:55` `static size_t put(char *out, size_t cap, const char *s, size_t n)`
- `bidi_mark` (function) `src/ext_prompt.c:67` `static int bidi_mark(const unsigned char *p, size_t left)` -- static const char ALL_SITES[] = SITE_DATA "all websites"; static size_t put(char *out, size_t cap, const char *s...
- `whole_char` (function) `src/ext_prompt.c:76` `static size_t whole_char(const char *s, size_t left)` -- Bytes of the well-formed character at s[0..left), 0 when there is none: a broken sequence left in * place could join...
- `clean` (function) `src/ext_prompt.c:86` `static void clean(const char *s, char *out, size_t cap)` -- Bytes of the well-formed character at s[0..left), 0 when there is none: a broken sequence left in * place could join...
- `host_byte` (function) `src/ext_prompt.c:106` `static int host_byte(unsigned char c)`
- `host_text` (function) `src/ext_prompt.c:111` `static size_t host_text(const char *p, size_t n, char *out, size_t cap)` -- break; } memcpy(out + n, p, k); n += k; i += k; } out[n] = '\0'; } static int host_byte(unsigned char c) { return (c...
- `xpr_permission_text` (function) `src/ext_prompt.c:131` `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)`
- `line` (function) `src/ext_prompt.c:151` `static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent)`
- `fit` (function) `src/ext_prompt.c:166` `static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w)` -- double h = f == XPR_FONT_TITLE ?
- `text` (function) `src/ext_prompt.c:184` `static int text(build *b, xpr_font f, const char *s, int bullet)` -- while (i + k < n && u8_cont(s[i + k])) ++k; i += k; if (!(b->measure(b->ctx, s, i, f) <= w)) break; chars = i; if (i...
- `must` (function) `src/ext_prompt.c:206` `static int must(build *b, const char *s)` -- if (r == NULL) { b = was; b->o->n_rows = rows; return 0; } r->bullet = bullet && first; s += k; n -= k; while (n > 0...
- `permissions` (function) `src/ext_prompt.c:216` `static int permissions(build *b, const char *perms)` -- return 1; } /* A row that has to be there: it takes the place of the last one when no more fit. static int...
- `clampd` (function) `src/ext_prompt.c:275` `static double clampd(double v, double lo, double hi)`
- `button` (function) `src/ext_prompt.c:280` `static void button(xpr_panel *o, xpr_act a, const char *label, int primary)`
- `xpr_build` (function) `src/ext_prompt.c:284` `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,
        ...`
- `inside` (function) `src/ext_prompt.c:352` `static int inside(chl_rect r, double x, double y)`
- `xpr_hit` (function) `src/ext_prompt.c:356` `int xpr_hit(const xpr_panel *p, double x, double y)`
- `xpr_armed` (function) `src/ext_prompt.c:363` `int xpr_armed(uint64_t shown_ms, uint64_t now_ms)`

## src/fb_cmdline.c
Depends on: `include/fb_cmdline.h`, `include/fb_panes.h`, `include/freebug.h`
- `dup_n` (function) `src/fb_cmdline.c:10` `static char *dup_n(const char *s, size_t n)`
- `fbc_history_init` (function) `src/fb_cmdline.c:19` `void fbc_history_init(fbc_history *h)`
- `fbc_history_free` (function) `src/fb_cmdline.c:23` `void fbc_history_free(fbc_history *h)`
- `fbc_history_push` (function) `src/fb_cmdline.c:32` `int fbc_history_push(fbc_history *h, const char *text, size_t len)`
- `fbc_history_prev` (function) `src/fb_cmdline.c:53` `const char *fbc_history_prev(fbc_history *h, const char *cur, size_t curlen)`
- `fbc_history_next` (function) `src/fb_cmdline.c:63` `const char *fbc_history_next(fbc_history *h)`
- `path_char` (function) `src/fb_cmdline.c:70` `static int path_char(char c)`
- `fbc_complete_split` (function) `src/fb_cmdline.c:74` `long fbc_complete_split(const char *text, size_t n, char *base, size_t cap, size_t *prefix_off)`
- `fbc_names_expr` (function) `src/fb_cmdline.c:95` `size_t fbc_names_expr(const char *base, char *out, size_t cap)`
- `fbc_complete_pick` (function) `src/fb_cmdline.c:118` `size_t fbc_complete_pick(const char *names, const char *prefix, size_t plen,
                    ...`
- `fbc_filter_passes` (function) `src/fb_cmdline.c:159` `int fbc_filter_passes(int filter, int level)`
- `fbc_filter_next` (function) `src/fb_cmdline.c:168` `int fbc_filter_next(int filter)`
- `fbc_filter_label` (function) `src/fb_cmdline.c:173` `const char *fbc_filter_label(int filter)`

## src/fb_panes.c
Depends on: `include/fb_panes.h`
- `tab_ok` (function) `src/fb_panes.c:110` `static int tab_ok(int tab)`
- `fbp_tab_label` (function) `src/fb_panes.c:112` `const char *fbp_tab_label(int tab)`
- `ieq` (function) `src/fb_panes.c:114` `static int ieq(const char *a, const char *b)`
- `fbp_tab_from_name` (function) `src/fb_panes.c:123` `int fbp_tab_from_name(const char *name)`
- `fbp_tab_wrap` (function) `src/fb_panes.c:130` `int fbp_tab_wrap(int tab, int dir)`
- `fbp_tab_span` (function) `src/fb_panes.c:136` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
- `fbp_tab_at` (function) `src/fb_panes.c:145` `int fbp_tab_at(double px, double cell_w, double pad_cells)`
- `fbp_is_pane` (function) `src/fb_panes.c:155` `int fbp_is_pane(int tab)`
- `fbp_js_quote` (function) `src/fb_panes.c:157` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
- `fbp_expr` (function) `src/fb_panes.c:186` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`

## src/find_text.c
Depends on: `include/find_text.h`
- `ft_fold` (function) `src/find_text.c:13` `uint32_t ft_fold(uint32_t cp)`
- `is_ws` (function) `src/find_text.c:33` `static int is_ws(uint32_t cp)`
- `decode` (function) `src/find_text.c:40` `static size_t decode(const unsigned char *s, size_t n, uint32_t *cp)` -- if (cp >= 0x391u && cp <= 0x3A9u && cp != 0x3A2u) return cp + 0x20u; if (cp == 0x3C2u) return 0x3C3u...
- `ft_compile` (function) `src/find_text.c:59` `size_t ft_compile(const char *q, size_t qlen, uint32_t *out, size_t cap)`
- `piece_len` (function) `src/find_text.c:78` `static size_t piece_len(const ft_piece *p)`
- `settle` (function) `src/find_text.c:81` `static int settle(const ft_piece *p, size_t n, ft_pos *pos)` -- if (is_ws(cp)) { pending_space = (n > 0); continue; } if (pending_space) { if (n + 1 >= cap) break; out[n++] = ' '...
- `peek` (function) `src/find_text.c:92` `static uint32_t peek(const ft_piece *p, ft_pos pos, size_t *adv)` -- static size_t piece_len(const ft_piece *p) { return p->text != NULL ? p->len : 0; } /* Moves pos onto a readable byte.
- `match_at` (function) `src/find_text.c:100` `static int match_at(const ft_piece *p, size_t n, ft_pos s, const uint32_t *q, size_t qn,
        ...` -- if (pos->piece < n && p[pos->piece].gap_before) gap = 1; } return pos->piece < n ? gap : -1; } /* Reads the code...
- `ft_search` (function) `src/find_text.c:127` `ft_status ft_search(const ft_piece *pieces, size_t n, const uint32_t *q, size_t qn,
             ...`
- `ft_spans` (function) `src/find_text.c:158` `size_t ft_spans(const ft_piece *pieces, size_t n, const ft_match *m, size_t nm,
                f...`
- `ft_step` (function) `src/find_text.c:180` `long ft_step(long cur, size_t n, int dir)`

## src/flat_tree.c
Depends on: `include/flat_tree.h`
- `walk_next` (function) `src/flat_tree.c:20` `static lxb_dom_node_t *walk_next(lxb_dom_node_t *n, const lxb_dom_node_t *root, int descend)`
- `grow` (function) `src/flat_tree.c:26` `static int grow(void **p, size_t *cap, size_t need, size_t item)`
- `move_node` (function) `src/flat_tree.c:37` `static int move_node(ft_moves *r, lxb_dom_node_t *n, lxb_dom_node_t *to)` -- return (n == NULL || n == root) ?
- `is_slot` (function) `src/flat_tree.c:45` `static int is_slot(const lxb_dom_node_t *n)`
- `attr_of` (function) `src/flat_tree.c:49` `static const char *attr_of(lxb_dom_node_t *n, const char *name, size_t nl, size_t *len)`
- `slot_named` (function) `src/flat_tree.c:60` `static lxb_dom_node_t *slot_named(const ft_moves *r, size_t s0, const char *name, size_t nl)` -- The first slot of host's shadow tree with that name, in tree order.
- `collect_slots` (function) `src/flat_tree.c:69` `static int collect_slots(ft_moves *r, lxb_dom_node_t *host)`
- `project_host` (function) `src/flat_tree.c:84` `static int project_host(ft_moves *r, lxb_dom_node_t *host)`
- `ft_project` (function) `src/flat_tree.c:109` `ft_moves *ft_project(lxb_dom_node_t *root)`
- `ft_restore` (function) `src/flat_tree.c:124` `void ft_restore(ft_moves *r)`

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
Depends on: `include/frame_broker.h`, `include/frame_host.h`, `include/freebug.h`, `include/link_nav.h`, `include/req_meta.h`, `include/url.h`, `include/video_scan.h`, `include/webext_store.h`
- `thread` (function) `src/frame_host.c:24` `* thread (fh_set_async);`
- `frame_wants` (function) `src/frame_host.c:104` `static void frame_wants(fh_slot *sl, const char *target, const char *body, size_t bl)` -- void         *win_ctx; fb_buffer     console; /* every frame's console, append-only (spec section 7) fh_port_fn...
- `frame_result` (function) `src/frame_host.c:135` `static void frame_result(fh_host *h, int id, tab_page *pg)`
- `settle_frame` (function) `src/frame_host.c:153` `static void settle_frame(fh_host *h, int id)` -- Claims a frame's in-flight async tick before another operation uses its worker: the worker pipe * is one channel and...
- `fh_new` (function) `src/frame_host.c:164` `fh_host *fh_new(const char *top_url, tab_fetch_fn fetch, void *fetch_ctx,
                fh_top_...`
- `fh_set_extensions` (function) `src/frame_host.c:177` `void fh_set_extensions(fh_host *h, const struct wxs_store *s)`
- `fh_set_cookie_jar` (function) `src/frame_host.c:181` `void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn)`
- `fh_set_media_decoder` (function) `src/frame_host.c:183` `void fh_set_media_decoder(fh_host *h, tab_media_fn fn)`
- `fh_set_media_engine` (function) `src/frame_host.c:187` `void fh_set_media_engine(fh_host *h, fh_engine_open open, fh_engine_close close)`
- `slot_close_engine` (function) `src/frame_host.c:194` `static void slot_close_engine(fh_host *h, fh_slot *sl)` -- void fh_set_cookie_jar(fh_host *h, tab_cookie_fn fn) { if (h != NULL) h->cookie = fn; } void...
- `slot_release_view` (function) `src/frame_host.c:199` `static void slot_release_view(fh_slot *sl)`
- `job_destroy` (function) `src/frame_host.c:216` `static void job_destroy(fh_job *j)`
- `job_run` (function) `src/frame_host.c:231` `static void job_run(fh_job *j)` -- if (j == NULL) return; if (j->engine != NULL) j->engine_close(j->engine); if (j->t != NULL) tab_close(j->t)...
- `job_main` (function) `src/frame_host.c:277` `static void *job_main(void *arg)`
- `job_abandon` (function) `src/frame_host.c:289` `static void job_abandon(fh_job *j)` -- } static void *job_main(void *arg) { fh_job *j = (fh_job *)arg; job_run(j); pthread_mutex_lock(&j->mu); j->done = 1...
- `reap` (function) `src/frame_host.c:301` `static void reap(fh_host *h)` -- /* Owner thread: forget a job; a running one finishes and frees itself. static void job_abandon(fh_job *j) { if (j...
- `fh_free` (function) `src/frame_host.c:321` `void fh_free(fh_host *h)`
- `fh_count` (function) `src/frame_host.c:337` `int fh_count(const fh_host *h)`
- `fh_window_uids` (function) `src/frame_host.c:344` `size_t fh_window_uids(const fh_host *h, uint32_t *out, size_t cap)`
- `deliver_to` (function) `src/frame_host.c:352` `static void deliver_to(fh_host *h, int dest, const char *msg, size_t ml);`
- `frame_leaves` (function) `src/frame_host.c:367` `static void frame_leaves(fh_host *h, int id)` -- HTML 7.3.1: the <iframe> element fires `load` once its document finished loading, also when the load failed (an...
- `integrate` (function) `src/frame_host.c:381` `static void integrate(fh_host *h, fh_job *j)` -- Installs a finished load into slot `id` and processes the ops of its load.
- `frame_names` (function) `src/frame_host.c:422` `static char *frame_names(const fh_host *h, int id)` -- if (h->slot[id].url == NULL || fbk_set_url(&h->tbl, id, h->slot[id].url) != 0) { fbk_remove(&h->tbl, id)...
- `names_changed` (function) `src/frame_host.c:449` `static void names_changed(fh_host *h)` -- if (best < 0) break; last = fbk_serial(&h->tbl, best); for (int top = 0; top < 2; ++top) { if (h->tbl.f[best].parent...
- `sync_names` (function) `src/frame_host.c:453` `static void sync_names(fh_host *h, int id)`
- `collect_jobs` (function) `src/frame_host.c:509` `static int collect_jobs(fh_host *h)` -- j->engine_close = h->engine_close; j->fetch_ctx = h->fetch_ctx; j->id = id; j->names = frame_names(h, id); if...
- `fh_set_async` (function) `src/frame_host.c:525` `void fh_set_async(fh_host *h, int on)`
- `find_child` (function) `src/frame_host.c:529` `static int find_child(const fh_host *h, int parent, int token)`
- `token_seen_by` (function) `src/frame_host.c:537` `static int token_seen_by(const fh_host *h, int dest, int from)` -- Token a receiving frame knows `from` by: from's own token when it is a direct child, otherwise * that of the...
- `uid_of` (function) `src/frame_host.c:543` `static uint32_t uid_of(const fh_host *h, int id)`
- `post_op` (function) `src/frame_host.c:564` `static void post_op(fh_host *h, int from, const tab_ws_op *op)`
- `apply_ops` (function) `src/frame_host.c:622` `static void apply_ops(fh_host *h, int from, const tab_ws_op *ops, size_t n)`
- `fh_apply_top` (function) `src/frame_host.c:660` `void fh_apply_top(fh_host *h, const tab_page *page)`
- `tick_frame` (function) `src/frame_host.c:668` `static int tick_frame(fh_host *h, int i, int elapsed_ms)` -- One frame's timers.
- `fh_set_geometry` (function) `src/frame_host.c:704` `int fh_set_geometry(fh_host *h, const char *url, const jg_table *g)`
- `start_nav` (function) `src/frame_host.c:729` `static int start_nav(fh_host *h, int i)` -- Starts the navigation frame i asked for, once its worker is free.
- `fh_tick` (function) `src/frame_host.c:741` `int fh_tick(fh_host *h, int elapsed_ms)`
- `fh_generation` (function) `src/frame_host.c:762` `unsigned fh_generation(const fh_host *h)`
- `fh_console` (function) `src/frame_host.c:764` `const fb_buffer *fh_console(const fh_host *h)`
- `fh_frame_view` (function) `src/frame_host.c:766` `const pv_view *fh_frame_view(const fh_host *h, const char *url, tab **t_out)`
- `fh_engine_at` (function) `src/frame_host.c:780` `void *fh_engine_at(const fh_host *h, int i)`
- `fh_frame_engine` (function) `src/frame_host.c:784` `void *fh_frame_engine(const fh_host *h, const char *url)`
- `fh_frame_video` (function) `src/frame_host.c:792` `const char *fh_frame_video(const fh_host *h, const char *url)`
- `fh_set_window_hooks` (function) `src/frame_host.c:804` `void fh_set_window_hooks(fh_host *h, fh_uid_fn uid, fh_win_fn sink, void *ctx)`
- `slot_of_uid` (function) `src/frame_host.c:811` `static int slot_of_uid(const fh_host *h, uint32_t uid)`
- `fh_frame_uid` (function) `src/frame_host.c:818` `uint32_t fh_frame_uid(const fh_host *h, const char *url)`
- `fh_window_url` (function) `src/frame_host.c:826` `const char *fh_window_url(const fh_host *h, uint32_t uid)`
- `fh_window_click` (function) `src/frame_host.c:831` `int fh_window_click(fh_host *h, uint32_t uid, dom_node_id node)`
- `fh_window_click_at` (function) `src/frame_host.c:835` `int fh_window_click_at(fh_host *h, uint32_t uid, dom_node_id node, int client_x, int client_y)`
- `fh_window_mouse` (function) `src/frame_host.c:848` `int fh_window_mouse(fh_host *h, uint32_t uid, dom_node_id node, const char *types,
              ...`
- `fh_window_key` (function) `src/frame_host.c:862` `int fh_window_key(fh_host *h, uint32_t uid, const char *key, int key_code, const char *text)`
- `fh_set_port_hook` (function) `src/frame_host.c:877` `void fh_set_port_hook(fh_host *h, fh_port_fn fn, void *ctx, uint32_t top_uid)`
- `fh_window_busy` (function) `src/frame_host.c:884` `int fh_window_busy(fh_host *h, uint32_t uid)`
- `fh_window_event` (function) `src/frame_host.c:889` `int fh_window_event(fh_host *h, uint32_t uid, int kind, int id, const char *data, size_t len)`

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
- `print_css_drops` (function) `src/freedom.c:640` `static void print_css_drops(const char *html, size_t len)` -- Prints the author-CSS drop report for `html`, sorted by occurrence count.
- `hl_font_stash_free` (function) `src/freedom.c:685` `static void hl_font_stash_free(hl_font_stash *s)`
- `hl_css_sink` (function) `src/freedom.c:698` `static void hl_css_sink(void *vctx, const char *url,
                        const char *body, si...` -- tab_css_sink_fn for headless: retains served 2xx CSS bodies (serial and pool paths alike) with an absolute https...
- `hl_font_fetch` (function) `src/freedom.c:736` `static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, c...` -- wf_fetch_fn around the headless policy gate (font bytes download like any * other subresource of this page). data...
- `render_page` (function) `src/freedom.c:772` `static int render_page(const char *html, size_t len, const char *top_url,
                       ...`
- `pool` (function) `src/freedom.c:842` `* the pool (unconsumed results freed, in-flight fetches joined). */ tab_set_fetcher(t, headless_fetch, (void...`
- `first` (function) `src/freedom.c:856` `* always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_...`
- `only` (function) `src/freedom.c:923` `* styling for the local render only (no network). --images enables image loading * AND rendering, including remote...`
- `sf_reason` (function) `src/freedom.c:1049` `static const char *sf_reason(sf_status ss)`
- `fetch_and_render_one` (function) `src/freedom.c:1071` `static int fetch_and_render_one(const char *url, char **out_nav)` -- Fetches one url with secure_fetch and renders the result.
- `BLOCKED` (function) `src/freedom.c:1114` `* is BLOCKED (fail closed), never leaked over the clearnet. */ nr_route route = nr_route_for(url, global_net);`
- `elsewhere` (function) `src/freedom.c:1166` `* page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability inter...`
- `parent` (function) `src/freedom.c:1192` `* gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remo...`
- `run_headless` (function) `src/freedom.c:1234` `static int run_headless(const char *target)`
- `video_fetch_with_fallback` (function) `src/freedom.c:1271` `static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                     ...` -- Fetches a URL with TLS fallbacks (PQ-hybrid -> classical KE -> allowlisted insecure), same chain as...
- `run_dump_video` (function) `src/freedom.c:1382` `static int run_dump_video(const char *url)` -- -dump-video handler: fetches a video URL and writes the stream to a file * or stdout.
- `run_ext_backgrounds` (function) `src/freedom.c:1403` `static int run_ext_backgrounds(long ms)` -- -ext-backgrounds=MS: runs the user's extension backgrounds for MS milliseconds and reports what * they printed...
- `main` (function) `src/freedom.c:1450` `int main(int argc, char **argv)`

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


Next: [API_p18.md](API_p18.md)
