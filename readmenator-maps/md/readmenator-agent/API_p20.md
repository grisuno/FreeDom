# API (page 20 of 32)
Previous: [API_p19.md](API_p19.md)

## src/ext_api.c
Depends on: `include/dnr_regex.h`, `include/ext_api.h`, `include/ext_buf.h`, `include/ext_menu.h`, `include/json_lite.h`, `include/webext.h`
- `dupn` (function) `src/ext_api.c:73` `static char *dupn(const char *s, size_t n)`
- `tab_of` (function) `src/ext_api.c:82` `static const xa_tabrec *tab_of(const xa_tabrec *v, size_t n, uint32_t id)`
- `tabs_free` (function) `src/ext_api.c:87` `static void tabs_free(xa_tablist *l)`
- `sl_free` (function) `src/ext_api.c:99` `static void sl_free(xa_sl *l)`
- `sl_add` (function) `src/ext_api.c:106` `static int sl_add(xa_sl *l, const char *s, size_t n)`
- `sl_has` (function) `src/ext_api.c:115` `static int sl_has(const xa_sl *l, const char *s)`
- `sl_from` (function) `src/ext_api.c:121` `static int sl_from(const jsl_doc *d, int node, xa_sl *l)` -- char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1; l->v = g; if ((l->v[l->n] =...
- `put_sl` (function) `src/ext_api.c:132` `static void put_sl(xb *b, const xa_sl *l)`
- `area_free` (function) `src/ext_api.c:138` `static void area_free(xa_area *a)`
- `cs_free` (function) `src/ext_api.c:144` `static void cs_free(xa_cs *c)`
- `rules_free` (function) `src/ext_api.c:156` `static void rules_free(xa_rules *r)`
- `ext_clear` (function) `src/ext_api.c:163` `static void ext_clear(xa_ext *x)`
- `xa_new` (function) `src/ext_api.c:179` `xa_state *xa_new(void)`
- `xa_free` (function) `src/ext_api.c:181` `void xa_free(xa_state *s)`
- `is_origin` (function) `src/ext_api.c:191` `static int is_origin(const char *p)` -- } xa_state *xa_new(void) { return (xa_state *)calloc(1, sizeof(xa_state)); } void xa_free(xa_state *s) { if (s ==...
- `version_ok` (function) `src/ext_api.c:196` `static int version_ok(const char *v, size_t n)` -- if (s == NULL) return; for (size_t i = 0; i < XA_MAX_EXTS; ++i) ext_clear(&s->e[i]); tabs_free(&s->prev); xa_tablist...
- `xa_add_ext` (function) `src/ext_api.c:204` `int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len)`
- `ok_json` (function) `src/ext_api.c:248` `static void ok_json(xa_result *o, xb *b)`
- `fail` (function) `src/ext_api.c:254` `static int fail(xa_result *o, const char *msg)`
- `answer` (function) `src/ext_api.c:263` `static int answer(xa_result *o, const char *json)`
- `answer_b` (function) `src/ext_api.c:271` `static int answer_b(xa_result *o, xb *b)`
- `area_find` (function) `src/ext_api.c:279` `static long area_find(const xa_area *a, const char *k, size_t kl)`
- `put_kv` (function) `src/ext_api.c:285` `static void put_kv(xb *b, int *first, const char *k, size_t kl, const char *v, size_t vl)`
- `st_get` (function) `src/ext_api.c:293` `static int st_get(xa_area *a, const jsl_doc *d, int arg, xa_result *o)`
- `put_change` (function) `src/ext_api.c:331` `static void put_change(xb *ch, const char *k, size_t kl, const char *ov, size_t ol, const char *n...` -- if (v == NULL) { free(b.p); return -1; } put_kv(&b, &first, k, kl, v, vl); free(v); } } } else { free(b.p); return...
- `st_set` (function) `src/ext_api.c:341` `static int st_set(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
- `area_drop` (function) `src/ext_api.c:390` `static void area_drop(xa_area *a, long i)`
- `st_remove` (function) `src/ext_api.c:398` `static int st_remove(xa_area *a, const jsl_doc *d, int arg, xa_result *o, xb *ch)`
- `st_op` (function) `src/ext_api.c:413` `static int st_op(xa_area *a, const char *what, const jsl_doc *d, int a0, xa_result *o, xb *ch)`
- `storage` (function) `src/ext_api.c:421` `static int storage(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `covers` (function) `src/ext_api.c:465` `static int covers(const xa_sl *origins, const char *want)`
- `permissions` (function) `src/ext_api.c:483` `static int permissions(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `rules_has` (function) `src/ext_api.c:502` `static int rules_has(const xa_rules *r, long id)`
- `rules_get` (function) `src/ext_api.c:507` `static int rules_get(const xa_rules *r, const jsl_doc *d, int filter, xa_result *o)`
- `is_regex_rule` (function) `src/ext_api.c:525` `static int is_regex_rule(const char *json)`
- `rules_update` (function) `src/ext_api.c:528` `static int rules_update(xa_rules *r, const xa_rules *other, const jsl_doc *d, int opt, xa_result *o)` -- for (int c = jsl_first(d, ids); !want && c >= 0; c = jsl_next(d, c)) want = jsl_type_of(d, c) == JSL_NUMBER &&...
- `dnr` (function) `src/ext_api.c:590` `static int dnr(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)`
- `cs_find` (function) `src/ext_api.c:647` `static long cs_find(const xa_ext *x, int ns, const char *id)`
- `sources_from` (function) `src/ext_api.c:654` `static int sources_from(const jsl_doc *d, int a, xa_sl *l, uint32_t *code)` -- if (strcmp(what, "getMatchedRules") == 0) return answer(o, "{\"rulesMatchedInfo\":[]}"); if (strcmp(what...
- `cs_take` (function) `src/ext_api.c:672` `static int cs_take(const jsl_doc *d, int c, xa_cs *cs, const char **why)`
- `put_sources` (function) `src/ext_api.c:716` `static void put_sources(xb *b, const xa_sl *l, uint32_t code, int objs)` -- if (w != NULL) { int main = strcmp(w, "MAIN") == 0, user = strcmp(w, "USER_SCRIPT") == 0; if (!main && (cs->ns ==...
- `put_cs` (function) `src/ext_api.c:728` `static void put_cs(xb *b, const xa_cs *c, int manifest)`
- `cs_register` (function) `src/ext_api.c:759` `static int cs_register(xa_ext *x, const jsl_doc *d, int list, int update, int ns, xa_result *o)` -- if (c->js.n) { xb_puts(b, "\"js\":"); put_sources(b, &c->js, c->js_code, c->ns == XA_NS_USER); any = 1; } if...
- `wanted` (function) `src/ext_api.c:817` `static int wanted(const jsl_doc *d, int filter, const char *id)`
- `may_run` (function) `src/ext_api.c:829` `static int may_run(const xa_ext *x, const xa_tabrec *t, const char *url)` -- May x run code in the document at url of tab t: a host permission covers it, or activeTab was * granted and it is...
- `frame_url` (function) `src/ext_api.c:841` `static const char *frame_url(const xa_tabrec *t, const xa_framerec *f)` -- May x run code in the document at url of tab t: a host permission covers it, or activeTab was * granted and it is...
- `xa_may_inject` (function) `src/ext_api.c:845` `int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid)`
- `add_target` (function) `src/ext_api.c:856` `static void add_target(xa_result *o, uint32_t uid, uint32_t frame)`
- `inject` (function) `src/ext_api.c:866` `static int inject(const xa_state *s, const xa_ext *x, const jsl_doc *d, int det, int css, xa_resu...` -- executeScript / insertCSS / removeCSS: Chrome's InjectionDetails / CSSInjection. "code" is what * the worker built...
- `cs_list` (function) `src/ext_api.c:920` `static int cs_list(const xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)`
- `cs_unregister` (function) `src/ext_api.c:934` `static int cs_unregister(xa_ext *x, const jsl_doc *d, int a0, int ns, xa_result *o)`
- `scripting` (function) `src/ext_api.c:945` `static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, ...`
- `registered` (function) `src/ext_api.c:958` `static int registered(xa_ext *x, const char *what, int ns, const jsl_doc *d, int args, xa_result *o)` -- static int scripting(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o) { int...
- `tab_visible` (function) `src/ext_api.c:974` `static int tab_visible(const xa_ext *x, const xa_tabrec *t)` -- Chrome: a tab's url and title are the extension's to see with "tabs" or a host permission * covering that URL.
- `put_tab` (function) `src/ext_api.c:984` `static void put_tab(xb *b, const xa_ext *x, const xa_tabrec *t)`
- `tab_passes` (function) `src/ext_api.c:1001` `static int tab_passes(const xa_ext *x, const xa_tabrec *t, const jsl_doc *d, int q)` -- xb_puts(b, head); xb_puts(b, t->active ? "\"active\":true,\"highlighted\":true,"...
- `tab_arg` (function) `src/ext_api.c:1028` `static const xa_tabrec *tab_arg(const xa_state *s, const jsl_doc *d, int a)` -- if (u >= 0) { int one = jsl_type_of(d, u) == JSL_STRING, hit = 0; for (int c = one ? u : jsl_first(d, u); c >= 0 &&...
- `tab_url` (function) `src/ext_api.c:1040` `static int tab_url(const char *u, size_t n, char **out)` -- A URL an extension may open in a tab (Chrome's tabs.create/update): an absolute http(s) or extension URL as given...
- `props_url` (function) `src/ext_api.c:1061` `static int props_url(const jsl_doc *d, int props, char **out)` -- size_t p = 0; while (p < n && u[p] != '?' && u[p] != '#') { if (u[p] == ':') return -1;   /* a scheme of its own...
- `put_new_tab` (function) `src/ext_api.c:1072` `static void put_new_tab(xb *b, const xa_state *s, const xa_ext *x, const char *url, int front)` -- The Tab tabs.create resolves with, before the window opened it: right of the active one.
- `tabs` (function) `src/ext_api.c:1093` `static int tabs(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d, int args,...`
- `tab_same` (function) `src/ext_api.c:1175` `static int tab_same(const xa_tabrec *a, const xa_tab *b)`
- `dups` (function) `src/ext_api.c:1184` `static char *dups(const char *t)`
- `xa_set_tabs` (function) `src/ext_api.c:1186` `int xa_set_tabs(xa_state *s, const xa_tab *t, size_t n)`
- `ev_open` (function) `src/ext_api.c:1231` `static void ev_open(evs *e, const char *name)`
- `ev_close` (function) `src/ext_api.c:1236` `static void ev_close(evs *e)`
- `put_nav` (function) `src/ext_api.c:1238` `static void put_nav(xb *b, uint32_t tab, uint32_t frame, const char *url)`
- `ev_nav` (function) `src/ext_api.c:1245` `static void ev_nav(evs *e, const char *name, uint32_t tab, uint32_t frame, const char *url)`
- `ev_updated` (function) `src/ext_api.c:1255` `static void ev_updated(evs *e, const xa_tabrec *t, const char *status, int url, int title)` -- tabs.onUpdated(id, {status, url, title}, tab): an address or title ext may not see is left out, * and with it an...
- `ev_tab` (function) `src/ext_api.c:1270` `static void ev_tab(evs *e, const xa_tabrec *o, const xa_tabrec *t)`
- `xa_tab_events` (function) `src/ext_api.c:1312` `char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_action_clicked` (function) `src/ext_api.c:1345` `char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len)`
- `notify` (function) `src/ext_api.c:1359` `static int notify(const xa_ext *x, const jsl_doc *d, int args, xa_result *o)` -- char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len) { if (len != NULL) *len = 0...
- `web_navigation` (function) `src/ext_api.c:1374` `static int web_navigation(const xa_state *s, const xa_ext *x, const char *what, const jsl_doc *d,...` -- if (!sl_has(&x->perms, "notifications")) return fail(o, "notifications: the permission is missing"); const char *t =...
- `xa_grant_active_tab` (function) `src/ext_api.c:1398` `int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id)`
- `xa_set_next_tab` (function) `src/ext_api.c:1414` `void xa_set_next_tab(xa_state *s, uint32_t id)`
- `xa_set_caller` (function) `src/ext_api.c:1418` `void xa_set_caller(xa_state *s, uint32_t tab)`
- `started` (function) `src/ext_api.c:1423` `static int started(const xa_state *s, xa_ext *x, xa_result *o)` -- x->grant_url = u; x->grant_id = id; return 0; } void xa_set_next_tab(xa_state *s, uint32_t id) { if (s != NULL)...
- `menus` (function) `src/ext_api.c:1437` `static int menus(xa_ext *x, const char *what, const jsl_doc *d, int args, xa_result *o)` -- static int started(const xa_state *s, xa_ext *x, xa_result *o) { if (s->caller != XA_CALLER_BG) return fail(o, "only...
- `action` (function) `src/ext_api.c:1453` `static int action(const xa_state *s, xa_ext *x, const char *what, const jsl_doc *d, int args, xa_...` -- return fail(o, "contextMenus: the permission is missing"); if (x->menu == NULL && (x->menu = xu_new()) == NULL)...
- `xa_action_view` (function) `src/ext_api.c:1464` `void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out)`
- `actions_follow` (function) `src/ext_api.c:1469` `static void actions_follow(xa_state *s, const xa_tabrec *o, const xa_tabrec *t)` -- if (tab != 0 && tab != UINT32_MAX && tab_of(s->tabs, s->ntabs, tab) == NULL) return fail(o, "action: no tab with...
- `xa_menu_rows` (function) `src/ext_api.c:1478` `size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap)`
- `xa_menu_clicked` (function) `src/ext_api.c:1482` `char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, i...`
- `xa_call` (function) `src/ext_api.c:1503` `int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out)`
- `xa_wire` (function) `src/ext_api.c:1546` `int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
   ...`
- `xa_inject_message` (function) `src/ext_api.c:1591` `char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char...`
- `xa_result_free` (function) `src/ext_api.c:1610` `void xa_result_free(xa_result *r)`
- `xa_scripts_manifest` (function) `src/ext_api.c:1621` `char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_net_state` (function) `src/ext_api.c:1634` `int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size...`
- `put_u32` (function) `src/ext_api.c:1672` `static void put_u32(xb *b, size_t v)`
- `get_u32` (function) `src/ext_api.c:1677` `static uint32_t get_u32(const uint8_t *p)`
- `xa_storage_dump` (function) `src/ext_api.c:1681` `uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len)`
- `xa_storage_restore` (function) `src/ext_api.c:1721` `int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len)`

## src/ext_host.c
Depends on: `include/data_url.h`, `include/ext_host.h`, `include/freedom_config.h`, `include/js_ext.h`, `include/tab.h`, `include/webext.h`, `include/webext_store.h`
- `now_ms` (function) `src/ext_host.c:87` `static uint64_t now_ms(void)`
- `emit_locked` (function) `src/ext_host.c:94` `static void emit_locked(xh_group *g, uint16_t ext, const char *data, size_t len)` -- int             efd; xh_host        *h[WX_MAX_EXTS]; size_t          n; xh_out          out[XH_MAX_OUTBOX]; size_t...
- `wait_of` (function) `src/ext_host.c:112` `static xh_wait *wait_of(xh_group *g, uint64_t id, uint16_t ext)` -- if (len == (size_t)-1 || (c = (char *)malloc(len + 1)) == NULL) return; memcpy(c, data, len); c[len] = '\0'; }...
- `piece_add` (function) `src/ext_host.c:119` `static int piece_add(xh_wait *w, const char *b64, size_t n)` -- o->len = (c != NULL) ? len : 0; uint64_t one = 1; ssize_t w = write(g->efd, &one, sizeof one); (void)w; } /* The...
- `web_request_locked` (function) `src/ext_host.c:136` `static int web_request_locked(xh_group *g, uint16_t ext, const char *d, size_t len)` -- A webRequest message of ext's background (under g->mu): a listener, or the answer to the one * question with that id...
- `package_path` (function) `src/ext_host.c:193` `static int package_path(const char *doc, const char *ref, char *out, size_t cap)` -- The package path ref names in the document at doc (both without the origin): dot segments resolved * (RFC 3986...
- `group_stopping` (function) `src/ext_host.c:221` `static int group_stopping(void *g)`
- `serve_background` (function) `src/ext_host.c:232` `static int serve_background(void *ctx, const char *method, const char *url, const char *body, siz...` -- The background's only window on anything outside it.
- `host_main` (function) `src/ext_host.c:258` `static void *host_main(void *arg)`
- `xh_group_start` (function) `src/ext_host.c:345` `xh_group *xh_group_start(const wxs_store *s, const xh_net *net, int verbose)`
- `xh_group_fd` (function) `src/ext_host.c:397` `int xh_group_fd(const xh_group *g)`
- `host_of` (function) `src/ext_host.c:399` `static xh_host *host_of(const xh_group *g, uint16_t ext)`
- `xh_group_has` (function) `src/ext_host.c:405` `int xh_group_has(const xh_group *g, uint16_t ext)`
- `post_locked` (function) `src/ext_host.c:414` `static int post_locked(xh_host *h, const char *data, size_t len)`
- `xh_group_post` (function) `src/ext_host.c:425` `int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t len)`
- `wait_answer` (function) `src/ext_host.c:435` `static int wait_answer(xh_group *g, uint64_t dl)` -- pthread_cond_broadcast(&h->g->cv); return 0; } int xh_group_post(xh_group *g, uint16_t ext, const char *data, size_t...
- `answered_locked` (function) `src/ext_host.c:443` `static wr_verdict answered_locked(xh_host *h, xh_wait *w, uint64_t dl)` -- int rc = post_locked(h, data, len); pthread_mutex_unlock(&g->mu); return rc; } /* Waits on g->acv until dl...
- `filter_none` (function) `src/ext_host.c:460` `static void filter_none(xh_host *h, uint64_t id)` -- g->waits = w; int late = 0; if (h->late && dl > now_ms() + FC_WEBREQUEST_LATE_MS) dl = now_ms() +...
- `ask_locked` (function) `src/ext_host.c:467` `static wr_verdict ask_locked(xh_host *h, wr_event ev, const wr_request *r, unsigned wait_ms, char...` -- if (h->dead || g->stop) return WR_PASS; h->late = 1; fprintf(stderr, "freedom: extension background %s did not...
- `filter_locked` (function) `src/ext_host.c:486` `static int filter_locked(xh_host *h, const wr_request *r, unsigned wait_ms, uint8_t **body, size_...` -- if (!wait_answer(g, dl)) return WR_PASS; int block = 0; size_t n = 0; xh_wait w = { .id = ++g->ask, .ext = h->ext...
- `xh_filter_body` (function) `src/ext_host.c:507` `int xh_filter_body(xh_group *g, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **b...`
- `xh_web_request` (function) `src/ext_host.c:519` `wr_verdict xh_web_request(xh_group *g, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...`
- `xh_gate_set` (function) `src/ext_host.c:548` `void xh_gate_set(xh_gate *t, xh_group *g)`
- `gate_in` (function) `src/ext_host.c:565` `static xh_group *gate_in(xh_gate *t)` -- t->g = NULL; if (old != NULL && t->users > 0) {   /* its askers pass; its hosts end when it is freed...
- `gate_out` (function) `src/ext_host.c:573` `static void gate_out(xh_gate *t)`
- `xh_gate_request` (function) `src/ext_host.c:579` `wr_verdict xh_gate_request(xh_gate *t, wr_event ev, wr_request *r, unsigned wait_ms, uint16_t *ex...`
- `xh_gate_filter` (function) `src/ext_host.c:590` `int xh_gate_filter(xh_gate *t, const wr_request *r, unsigned wait_ms, uint16_t *ext, uint8_t **bo...`
- `xh_group_take` (function) `src/ext_host.c:598` `size_t xh_group_take(xh_group *g, xh_out *out, size_t cap)`
- `xh_group_free` (function) `src/ext_host.c:613` `void xh_group_free(xh_group *g)`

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
Depends on: `include/ext_install.h`, `include/json_lite.h`, `include/utf8_step.h`, `include/webext.h`, `include/zip_read.h`
- `ieq_n` (function) `src/ext_install.c:20` `static int ieq_n(const char *a, const char *b, size_t n)`
- `essence_is` (function) `src/ext_install.c:27` `static int essence_is(const char *ct, const char *want)` -- #include "json_lite.h" #include "utf8_step.h" #include "webext.h" #include "zip_read.h" static int lower(int c) {...
- `xi_offer` (function) `src/ext_install.c:34` `int xi_offer(const char *url, const char *content_type)`
- `stem_char` (function) `src/ext_install.c:44` `static int stem_char(unsigned char c)`
- `xi_stem` (function) `src/ext_install.c:51` `int xi_stem(const char *src, char *out, size_t cap)` -- src as a file stem: outside the alphabet becomes '_', no leading '.', bounded. * 0 when nothing usable is left.
- `perms_has` (function) `src/ext_install.c:70` `static int perms_has(const char *out, const char *s, size_t len)` -- while ((p[1] & 0xC0) == 0x80) ++p; out[n++] = '_'; continue; } out[n++] = stem_char(*p) ?
- `perms_add` (function) `src/ext_install.c:82` `static void perms_add(xi_info *o, size_t *n, const char *s, size_t len)` -- Appends one permission (printable ASCII only) to the list, ", "-separated, once.
- `perms_array` (function) `src/ext_install.c:94` `static void perms_array(const jsl_doc *d, int arr, xi_info *o, size_t *n)`
- `perms_of` (function) `src/ext_install.c:105` `static void perms_of(const jsl_doc *d, xi_info *o)` -- o->perms[*n] = '\0'; } static void perms_array(const jsl_doc *d, int arr, xi_info *o, size_t *n) { if (arr < 0 ||...
- `messages_of` (function) `src/ext_install.c:117` `static char *messages_of(const zr_archive *z, const jsl_doc *d, size_t *len)` -- /* What it asks for.
- `xi_status_text` (function) `src/ext_install.c:140` `const char *xi_status_text(xi_status st)`
- `xi_check` (function) `src/ext_install.c:152` `xi_status xi_check(const uint8_t *data, size_t len, xi_info *out)`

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

## src/ext_pin.c
Depends on: `include/ext_pin.h`
- `part` (function) `src/ext_pin.c:8` `static size_t part(const char **p, const char **digits)` -- /* ext_pin -- see include/ext_pin.h and spec/ext_install.md. #include "ext_pin.h" #include <stdio.h> #include...
- `xpn_version_cmp` (function) `src/ext_pin.c:20` `int xpn_version_cmp(const char *a, const char *b)`
- `token` (function) `src/ext_pin.c:33` `static size_t token(const char **p, const char **t)`
- `asks_more` (function) `src/ext_pin.c:42` `static int asks_more(const char *had, const char *next)`
- `xpn_judge` (function) `src/ext_pin.c:53` `unsigned xpn_judge(const xpn_rec *had, const xpn_rec *next, int proven, const char *had_perms, co...`
- `put` (function) `src/ext_pin.c:65` `static void put(char *out, size_t *n, const char *s)`
- `xpn_say` (function) `src/ext_pin.c:73` `size_t xpn_say(unsigned flags, const xpn_rec *had, const xpn_rec *next, char out[XPN_SAY_MAX])`
- `index_of` (function) `src/ext_pin.c:93` `static size_t index_of(const xpn_list *l, const char *id)`
- `xpn_find` (function) `src/ext_pin.c:99` `const xpn_rec *xpn_find(const xpn_list *l, const char *id)`
- `xpn_drop` (function) `src/ext_pin.c:105` `void xpn_drop(xpn_list *l, const char *id)`
- `plain` (function) `src/ext_pin.c:113` `static int plain(const char *s, size_t cap)`
- `is_hex` (function) `src/ext_pin.c:120` `static int is_hex(const char *s)`
- `storable` (function) `src/ext_pin.c:126` `static int storable(const xpn_rec *r)`
- `xpn_put` (function) `src/ext_pin.c:131` `int xpn_put(xpn_list *l, const xpn_rec *r)`
- `xpn_write` (function) `src/ext_pin.c:142` `size_t xpn_write(const xpn_list *l, char *out, size_t cap)`
- `field` (function) `src/ext_pin.c:155` `static int field(const char **p, const char *end, char stop, char *out, size_t cap)`
- `xpn_read` (function) `src/ext_pin.c:164` `int xpn_read(const char *s, size_t n, xpn_list *l)`

## src/ext_prompt.c
Depends on: `include/ext_prompt.h`, `include/utf8_step.h`
- `put` (function) `src/ext_prompt.c:55` `static size_t put(char *out, size_t cap, const char *s, size_t n)`
- `clean` (function) `src/ext_prompt.c:67` `static void clean(const char *s, char *out, size_t cap)` -- static const char ALL_SITES[] = SITE_DATA "all websites"; static size_t put(char *out, size_t cap, const char *s...
- `host_byte` (function) `src/ext_prompt.c:73` `static int host_byte(unsigned char c)`
- `host_text` (function) `src/ext_prompt.c:78` `static size_t host_text(const char *p, size_t n, char *out, size_t cap)` -- } /* s as a label, with "..." when it does not fit. static void clean(const char *s, char *out, size_t cap) { int...
- `xpr_permission_text` (function) `src/ext_prompt.c:98` `size_t xpr_permission_text(const char *p, size_t n, char *out, size_t cap)`
- `line` (function) `src/ext_prompt.c:118` `static xpr_row *line(build *b, xpr_font f, const char *s, size_t n, double indent)`
- `fit` (function) `src/ext_prompt.c:133` `static size_t fit(const build *b, xpr_font f, const char *s, size_t n, double w)` -- double h = f == XPR_FONT_TITLE ?
- `text` (function) `src/ext_prompt.c:151` `static int text(build *b, xpr_font f, const char *s, int bullet)` -- while (i + k < n && u8_cont(s[i + k])) ++k; i += k; if (!(b->measure(b->ctx, s, i, f) <= w)) break; chars = i; if (i...
- `must` (function) `src/ext_prompt.c:173` `static int must(build *b, const char *s)` -- if (r == NULL) { b = was; b->o->n_rows = rows; return 0; } r->bullet = bullet && first; s += k; n -= k; while (n > 0...
- `more_row` (function) `src/ext_prompt.c:182` `static int more_row(build *b, size_t n)`
- `permissions` (function) `src/ext_prompt.c:189` `static int permissions(build *b, const char *perms, size_t left_out)` -- if (b->o->n_rows == 0) return 0; xpr_row *r = &b->o->rows[b->o->n_rows - 1]; (void)put(r->text, sizeof r->text, s...
- `clampd` (function) `src/ext_prompt.c:240` `static double clampd(double v, double lo, double hi)`
- `button` (function) `src/ext_prompt.c:245` `static void button(xpr_panel *o, xpr_act a, const char *label, int primary)`
- `xpr_build` (function) `src/ext_prompt.c:249` `int xpr_build(const xpr_in *in, double win_w, double win_h, double anchor_x, double top,
        ...`
- `inside` (function) `src/ext_prompt.c:323` `static int inside(chl_rect r, double x, double y)`
- `xpr_hit` (function) `src/ext_prompt.c:327` `int xpr_hit(const xpr_panel *p, double x, double y)`
- `xpr_armed` (function) `src/ext_prompt.c:334` `int xpr_armed(uint64_t shown_ms, uint64_t now_ms)`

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
- `tab_ok` (function) `src/fb_panes.c:124` `static int tab_ok(int tab)`
- `fbp_tab_label` (function) `src/fb_panes.c:126` `const char *fbp_tab_label(int tab)`
- `ieq` (function) `src/fb_panes.c:128` `static int ieq(const char *a, const char *b)`
- `fbp_tab_from_name` (function) `src/fb_panes.c:137` `int fbp_tab_from_name(const char *name)`
- `fbp_tab_wrap` (function) `src/fb_panes.c:144` `int fbp_tab_wrap(int tab, int dir)`
- `fbp_tab_span` (function) `src/fb_panes.c:150` `void fbp_tab_span(int tab, double cell_w, double pad_cells, double *x, double *w)`
- `fbp_tab_at` (function) `src/fb_panes.c:159` `int fbp_tab_at(double px, double cell_w, double pad_cells)`
- `fbp_is_pane` (function) `src/fb_panes.c:169` `int fbp_is_pane(int tab)`
- `quote` (function) `src/fb_panes.c:171` `static size_t quote(const char *s, size_t n, size_t max, char *out, size_t cap)`
- `fbp_js_quote` (function) `src/fb_panes.c:200` `size_t fbp_js_quote(const char *s, size_t n, char *out, size_t cap)`
- `fbp_css_line` (function) `src/fb_panes.c:204` `fbp_css_kind fbp_css_line(const char *pane, long line, size_t *at, size_t *len)`
- `fbp_css_edit_expr` (function) `src/fb_panes.c:223` `size_t fbp_css_edit_expr(long line, const char *text, size_t n, int toggle, char *out, size_t cap)`
- `fbp_expr` (function) `src/fb_panes.c:234` `size_t fbp_expr(int tab, const char *sel, size_t n, char *out, size_t cap)`
- `fbp_pick_expr` (function) `src/fb_panes.c:255` `size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap)`
- `read_int` (function) `src/fb_panes.c:269` `static int read_int(const char **s, long max, int neg_ok, char end, long *out)` -- size_t fbp_pick_expr(fbp_pick what, long n, int x, int y, char *out, size_t cap) { if (out == NULL || cap == 0 || n...
- `fbp_pick_reply` (function) `src/fb_panes.c:285` `int fbp_pick_reply(const char *s, long *node, int box[4], char *label, size_t cap)`
- `pane_line` (function) `src/fb_panes.c:305` `static const char *pane_line(const char *pane, long line, size_t *n)` -- box[k] = (int)v; } size_t i = *s == '<', n = 0; for (; s[i] != '\0' && n + 1 < cap; ++i) { unsigned char c =...
- `digits` (function) `src/fb_panes.c:317` `static int digits(const char *p, size_t n, size_t *i)` -- /* pane's line `line`, or NULL past the end. static const char *pane_line(const char *pane, long line, size_t *n) {...
- `fbp_src_line` (function) `src/fb_panes.c:326` `int fbp_src_line(const char *pane, long line, size_t *name_at, size_t *name_len)`
- `fbp_src_code` (function) `src/fb_panes.c:352` `long fbp_src_code(const char *pane, long line)`
- `fbp_src_pick` (function) `src/fb_panes.c:361` `int fbp_src_pick(const char *pane, long line)`

## src/file_grant.c
Depends on: `include/file_grant.h`, `include/file_picker.h`
- `fg_new` (function) `src/file_grant.c:34` `fg_set *fg_new(void)`
- `clear_locked` (function) `src/file_grant.c:40` `static void clear_locked(fg_set *s)`
- `fg_clear` (function) `src/file_grant.c:47` `void fg_clear(fg_set *s)`
- `fg_free` (function) `src/file_grant.c:54` `void fg_free(fg_set *s)`
- `new_token` (function) `src/file_grant.c:61` `static int new_token(char out[FG_TOKEN_HEX + 1])`
- `push` (function) `src/file_grant.c:76` `static int push(fg_set *s, const fg_file *f)`
- `fg_add` (function) `src/file_grant.c:89` `size_t fg_add(fg_set *s, const char *path, char *out, size_t cap)`
- `number` (function) `src/file_grant.c:110` `static int number(const char **p, char end, uint64_t *v)` -- /* The page learns the name and nothing of where the file is. if (fpk_label(base + 1, name, sizeof name) == 0)...
- `fg_read` (function) `src/file_grant.c:124` `int fg_read(fg_set *s, const char *url, char **out, size_t *len)`

## src/file_picker.c
Depends on: `include/file_picker.h`, `include/utf8_step.h`
- `fpk_mime` (function) `src/file_picker.c:36` `const char *fpk_mime(const char *name)`
- `blank` (function) `src/file_picker.c:61` `static int blank(char c)`
- `token_ok` (function) `src/file_picker.c:63` `static int token_ok(const char *t, size_t n, const char *name)`
- `fpk_accepts` (function) `src/file_picker.c:75` `int fpk_accepts(const char *accept, const char *name)`
- `digit` (function) `src/file_picker.c:91` `static int digit(char c)`
- `low` (function) `src/file_picker.c:92` `static int low(char c)`
- `natural` (function) `src/file_picker.c:94` `static int natural(const char *a, const char *b)`
- `fpk_cmp` (function) `src/file_picker.c:114` `int fpk_cmp(const fpk_entry *a, const fpk_entry *b)`
- `fpk_join` (function) `src/file_picker.c:120` `int fpk_join(const char *dir, const char *name, char *out, size_t cap)`
- `fpk_parent` (function) `src/file_picker.c:132` `int fpk_parent(const char *path, char *out, size_t cap)`
- `fpk_label` (function) `src/file_picker.c:146` `size_t fpk_label(const char *name, char *out, size_t cap)`
- `fpk_size_text` (function) `src/file_picker.c:167` `void fpk_size_text(uint64_t bytes, char *out, size_t cap)`
- `fpk_build` (function) `src/file_picker.c:179` `int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l)`
- `in_rect` (function) `src/file_picker.c:205` `static int in_rect(const chl_rect *r, double x, double y)`
- `fpk_hit` (function) `src/file_picker.c:209` `fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index)`
- `fpk_scroll` (function) `src/file_picker.c:229` `size_t fpk_scroll(const fpk_layout *l, size_t first, long row)`
- `fpk_type` (function) `src/file_picker.c:240` `long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len)`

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
- `gl_hash` (function) `src/flex_layout.c:945` `static unsigned gl_hash(unsigned h, const char *p, const char *end)` -- The low 30 bits of the FNV-1a fx_grid_area_hash runs.
- `gl_ident` (function) `src/flex_layout.c:955` `static int gl_ident(const char *p, const char *end)` -- A <custom-ident> filling [p, end) that may name a line: not span, auto or a CSS-wide * keyword.
- `gl_side_range` (function) `src/flex_layout.c:971` `static int gl_side_range(const char *p, const char *end, int *out)` -- "revert-layer", "default" }; if (p >= end || (*p >= '0' && *p <= '9')) return 0; if (*p == '-' && (p + 1 == end ||...
- `fx_grid_line_side` (function) `src/flex_layout.c:998` `int fx_grid_line_side(const char *s, int *out)`
- `fx_grid_line_parse` (function) `src/flex_layout.c:1006` `int fx_grid_line_parse(const char *v, int *start, int *end)`
- `gl_is_span` (function) `src/flex_layout.c:1024` `static int gl_is_span(int v)`
- `gl_is_line` (function) `src/flex_layout.c:1025` `static int gl_is_line(int v)`
- `names_walk` (function) `src/flex_layout.c:1028` `static int names_walk(const char *p, const char *end, int depth, int *line, fx_line_names *o)` -- } else { if (strchr(slash + 1, '/') != NULL) return 0; if (!gl_side_range(v, slash, &s) || !gl_side_range(slash + 1...
- `fx_line_names_parse` (function) `src/flex_layout.c:1077` `void fx_line_names_parse(const char *tracks, fx_line_names *out)`
- `names_find` (function) `src/flex_layout.c:1085` `static int names_find(const fx_line_names *l, unsigned h)`
- `gl_suffix` (function) `src/flex_layout.c:1091` `static unsigned gl_suffix(unsigned h, int is_end)`
- `fx_grid_area_side` (function) `src/flex_layout.c:1096` `void fx_grid_area_side(const fx_line_names *names, unsigned area, int *start, int *end)`
- `area_line` (function) `src/flex_layout.c:1106` `static int area_line(const fx_area_map *m, int col, unsigned h, int is_end, int implied)` -- The line an area gives the name h: its own edge (h names the area), or the edge the * implied `<area>-start` /...
- `name_line` (function) `src/flex_layout.c:1126` `static int name_line(const fx_line_names *l, const fx_area_map *m, int col, int ntracks,
        ...`
- `fx_grid_names_resolve` (function) `src/flex_layout.c:1140` `void fx_grid_names_resolve(const fx_line_names *names, const fx_area_map *areas, int col,
       ...`
- `fx_grid_line_resolve` (function) `src/flex_layout.c:1147` `void fx_grid_line_resolve(int start, int end, int ntracks, int *pos0, int *span)`
- `fx_col_free_split` (function) `src/flex_layout.c:1189` `fx_status fx_col_free_split(double free_px, const int *grow, const int *mauto, size_t n,
        ...`
- `fx_abspos_static` (function) `src/flex_layout.c:1219` `void fx_abspos_static(int justify, int align, int direction, double cw, double ch,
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
- `put_char` (function) `src/form.c:19` `static int put_char(char *out, size_t outsz, size_t *pos, char c)` -- (application/x-www-form-urlencoded) and resolved through the canonical url module, never executed.
- `enc_component` (function) `src/form.c:27` `static int enc_component(const char *s, char *out, size_t outsz, size_t *pos)` -- Encodes one component per the WHATWG application/x-www-form-urlencoded byte * serialiser.
- `fm_encode` (function) `src/form.c:45` `fm_status fm_encode(const fm_field *fields, size_t n,
                    char *out, size_t outsz...`
- `copy_fit` (function) `src/form.c:68` `static int copy_fit(char *dst, size_t dstsz, const char *src)` -- if (fields[i].name == NULL) continue; /* a nameless control is not submitted if (!first && put_char(out, outsz...
- `clean_action` (function) `src/form.c:77` `static int clean_action(const char *action, char *out, size_t outsz)` -- Removes TAB/LF/CR and trims leading/trailing ASCII spaces (WHATWG cleaning of a * URL-bearing attribute).
- `strip_query` (function) `src/form.c:95` `static void strip_query(char *url)` -- if (c == '\t' || c == '\n' || c == '\r') continue; if (o + 1 >= outsz) return -1; out[o++] = c; } out[o] = '\0'...
- `resolve_target` (function) `src/form.c:103` `static fm_block_reason resolve_target(const char *base, const char *act,
                        ...` -- Resolves the cleaned action into a validated absolute https URL R, or returns a * block reason.
- `fm_build` (function) `src/form.c:122` `fm_status fm_build(const char *base, const char *action, fm_method method,
                   con...`
- `mp_put` (function) `src/form.c:200` `static void mp_put(mp_buf *b, const char *s, size_t n)`
- `mp_str` (function) `src/form.c:215` `static void mp_str(mp_buf *b, const char *s)`
- `mp_text` (function) `src/form.c:218` `static void mp_text(mp_buf *b, const char *s, int quoted)` -- size_t c = b->cap == 0 ?
- `boundary_len` (function) `src/form.c:231` `static int boundary_len(const char *s, size_t n)`
- `mp_type` (function) `src/form.c:238` `static const char *mp_type(const char *t)` -- mp_str(b, "%22"); } else { mp_put(b, s, 1); } } } static int boundary_len(const char *s, size_t n) { size_t i = 0...
- `fm_multipart` (function) `src/form.c:244` `fm_status fm_multipart(const fm_part *parts, size_t n, const char *boundary, char **out, size_t *...`
- `fm_multipart_type` (function) `src/form.c:280` `fm_status fm_multipart_type(const char *body, size_t len, char *out, size_t cap)`


Next: [API_p21.md](API_p21.md)
