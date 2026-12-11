# Symbols (page 15 of 23)
Previous: [SYMBOLS_p14.md](SYMBOLS_p14.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `forms_add` | function | `src/pv_media.c:320` | `int forms_add(form_table *ft, const lxb_dom_node_t *node)` |
| `forms_free` | function | `src/pv_media.c:292` | `void forms_free(form_table *ft)` |
| `present` | function | `src/pv_media.c:15` | `* when no width descriptors are present (density-only or bare URLs). */ void srcset_best_url(cons...` |
| `srcset_slot_width` | function | `src/pv_media.c:110` | `int srcset_slot_width(const lxb_char_t *sizes, size_t slen,                               int vie...` |
| `string` | function | `src/pv_media.c:220` | `* Returns a heap string (caller frees) or NULL when neither carries a class —  * NULL simply mean...` |
| `under_unrendered` | function | `src/pv_media.c:356` | `static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el)` |
| `_POSIX_C_SOURCE` | macro | `src/pv_style.c:6` | `#define _POSIX_C_SOURCE` |
| `box_reg_id_ex` | function | `src/pv_style.c:608` | `int box_reg_id_ex(pv_box_reg *r, const lxb_dom_node_t *node, const css_style *cs,                ...` |
| `builder` | function | `src/pv_style.c:753` | `* unresolvable in this flat builder (no containing width in hand). box-sizing:border-box  * (the ...` |
| `cached_element_style` | function | `src/pv_style.c:509` | `css_style cached_element_style(lxb_dom_element_t *el, const css_sheet *sheet,                    ...` |
| `cached_element_style_ref` | function | `src/pv_style.c:408` | `const css_style *cached_element_style_ref(lxb_dom_element_t *el, const css_sheet *sheet,         ...` |
| `cached_pseudo_style` | function | `src/pv_style.c:675` | `css_style cached_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet,                     ...` |
| `css_replaced_h_fixed` | function | `src/pv_style.c:735` | `int css_replaced_h_fixed(lxb_dom_element_t *el, const css_sheet *sheet,                          ...` |
| `css_to_fx_justify` | function | `src/pv_style.c:782` | `int css_to_fx_justify(css_justify j)` |
| `css_width_declared` | function | `src/pv_style.c:592` | `static int css_width_declared(const css_style *cs)` |
| `inherited_text_color` | function | `src/pv_style.c:571` | `int inherited_text_color(const lxb_dom_node_t *node, const css_sheet *sheet,                     ...` |
| `is_inline_container_style` | function | `src/pv_style.c:584` | `int is_inline_container_style(const css_style *cs)` |
| `none` | function | `src/pv_style.c:613` | `* inherited when it declares none (every hamburger bar and divider drawn as * a coloured empty box). A box cannot...` |
| `parent_is_author_container` | function | `src/pv_style.c:599` | `int parent_is_author_container(const lxb_dom_node_t *node, const css_sheet *sheet,               ...` |
| `pseudo_inline_box` | function | `src/pv_style.c:19` | `int pseudo_inline_box(const css_style *ps)` |
| `pseudo_is_block` | function | `src/pv_style.c:36` | `int pseudo_is_block(const css_style *ps)` |
| `pseudo_is_oof` | function | `src/pv_style.c:11` | `int pseudo_is_oof(const css_style *ps)` |
| `pseudo_key` | function | `src/pv_style.c:42` | `const void *pseudo_key(const lxb_dom_node_t *el, int which)` |
| `pv_apply_pres_hints` | function | `src/pv_style.c:308` | `static void pv_apply_pres_hints(lxb_dom_element_t *el, css_style *cs)` |
| `pv_cache_find` | function | `src/pv_style.c:132` | `static long pv_cache_find(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cache_put` | function | `src/pv_style.c:152` | `static void pv_cache_put(pv_style_cache *cache, const lxb_dom_node_t *node,                      ...` |
| `pv_cache_reindex` | function | `src/pv_style.c:54` | `static void pv_cache_reindex(pv_style_cache *c)` |
| `pv_cached_font_px` | function | `src/pv_style.c:147` | `double pv_cached_font_px(const pv_style_cache *cache, const lxb_dom_node_t *node)` |
| `pv_cell_table` | function | `src/pv_style.c:292` | `static lxb_dom_element_t *pv_cell_table(lxb_dom_element_t *el)` |
| `pv_cq_push` | function | `src/pv_style.c:225` | `static const cmq_container *pv_cq_push(pv_style_cache *cache, const lxb_dom_node_t *node,        ...` |
| `pv_hint_attr` | function | `src/pv_style.c:271` | `static const char *pv_hint_attr(void *ctx, const char *name, size_t *len)` |
| `pv_parent_element` | function | `src/pv_style.c:264` | `lxb_dom_element_t *pv_parent_element(lxb_dom_element_t *el)` |
| `pv_ptr_hash` | function | `src/pv_style.c:46` | `static size_t pv_ptr_hash(const void *p)` |
| `pv_style_cache_free` | function | `src/pv_style.c:86` | `void pv_style_cache_free(pv_style_cache *c)` |
| `pv_style_cache_init` | function | `src/pv_style.c:64` | `int pv_style_cache_init(pv_style_cache *c)` |
| `pv_style_cache_reserve` | function | `src/pv_style.c:107` | `void pv_style_cache_reserve(pv_style_cache *c, size_t n)` |
| `pv_var_push` | function | `src/pv_style.c:202` | `static const cvr_chain *pv_var_push(pv_style_cache *cache, cvr_table *own,                       ...` |
| `size` | function | `src/pv_style.c:713` | `* viewBox natural size (~100px) instead of the CSS 40px, blowing up flex rows. */ void apply_css_...` |
| `subtree_is_oof` | function | `src/pv_style.c:693` | `int subtree_is_oof(const lxb_dom_node_t *el, const css_sheet *sheet,                           pv...` |
| `pv_svg_markup` | function | `src/pv_svg_markup.c:117` | `char *pv_svg_markup(const lxb_dom_node_t *n, const css_sheet *sheet, pv_style_cache *cache,      ...` |
| `svm_buf` | struct | `src/pv_svg_markup.c:16` | `` |
| `svm_escaped` | function | `src/pv_svg_markup.c:41` | `static void svm_escaped(svm_buf *o, const lxb_char_t *s, size_t n, int attr)` |
| `svm_node` | function | `src/pv_svg_markup.c:69` | `static void svm_node(svm_buf *o, const lxb_dom_node_t *n, int root, int depth,                   ...` |
| `svm_paint` | function | `src/pv_svg_markup.c:60` | `static void svm_paint(svm_buf *o, const char *name, int v)` |
| `svm_put` | function | `src/pv_svg_markup.c:22` | `static void svm_put(svm_buf *o, const char *s, size_t n)` |
| `svm_puts` | function | `src/pv_svg_markup.c:38` | `static void svm_puts(svm_buf *o, const char *s)` |
| `place` | function | `src/render_doc.c:243` | `* judges it under the exact same policy an <img> already goes through: a data: * URI is judged in place (never...` |
| `rd_at` | function | `src/render_doc.c:793` | `const rd_block *rd_at(const rd_doc *d, size_t i)` |
| `rd_block_heading_level` | function | `src/render_doc.c:830` | `int rd_block_heading_level(const rd_block *b)` |
| `rd_block_tag` | function | `src/render_doc.c:841` | `const char *rd_block_tag(const rd_block *b)` |
| `rd_box_at` | function | `src/render_doc.c:802` | `const pv_box_def *rd_box_at(const rd_doc *d, size_t i)` |
| `rd_box_count` | function | `src/render_doc.c:798` | `size_t rd_box_count(const rd_doc *d)` |
| `rd_build` | function | `src/render_doc.c:299` | `rd_status rd_build(const pv_view *view, rdp_caps caps,                    const char *top_level_u...` |
| `rd_canvas_find` | function | `src/render_doc.c:784` | `const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href)` |
| `rd_cont_at` | function | `src/render_doc.c:811` | `const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i)` |
| `rd_cont_count` | function | `src/render_doc.c:807` | `size_t rd_cont_count(const rd_doc *d)` |
| `rd_count` | function | `src/render_doc.c:789` | `size_t rd_count(const rd_doc *d)` |
| `rd_free` | function | `src/render_doc.c:766` | `void rd_free(rd_doc *d)` |
| `rd_image_fail_label` | function | `src/render_doc.c:907` | `const char *rd_image_fail_label(img_fail_reason reason)` |
| `rd_image_label` | function | `src/render_doc.c:896` | `const char *rd_image_label(rdp_img_decision d)` |
| `rd_input_invisible` | function | `src/render_doc.c:892` | `int rd_input_invisible(int input_type)` |
| `rd_input_label` | function | `src/render_doc.c:872` | `const char *rd_input_label(int input_type)` |
| `rd_kind_name` | function | `src/render_doc.c:816` | `const char *rd_kind_name(rd_kind k)` |
| `rd_push` | function | `src/render_doc.c:60` | `static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,                  ...` |
| `rd_push_input` | function | `src/render_doc.c:215` | `static int rd_push_input(rd_doc *d, int block_break, const pv_run *r)` |
| `resolve_image_decision` | function | `src/render_doc.c:253` | `static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,         ...` |
| `too` | function | `src/render_doc.c:287` | `* that would not fit is cleared too (never truncated-and-fetched). */ static void gate_box_image_...` |
| `unset` | function | `src/render_doc.c:728` | `* background paints as if unset (no border/box-shadow-style * "broken image" placeholder) -- it is decoration, not...` |
| `utf8_sanitized_dup` | function | `src/render_doc.c:28` | `static char *utf8_sanitized_dup(const char *s)` |
| `rdp_caps_safe` | function | `src/render_policy.c:17` | `rdp_caps rdp_caps_safe(void)` |
| `rdp_image_decision` | function | `src/render_policy.c:28` | `rdp_img_decision rdp_image_decision(rdp_caps caps,                                     const char...` |
| `rdp_images_warning` | function | `src/render_policy.c:71` | `const char *rdp_images_warning(void)` |
| `rdp_img_reason` | function | `src/render_policy.c:60` | `const char *rdp_img_reason(rdp_img_decision d)` |
| `rdp_is_tracking_pixel` | function | `src/render_policy.c:22` | `int rdp_is_tracking_pixel(int w, int h)` |
| `_POSIX_C_SOURCE` | macro | `src/renderer.c:7` | `#define _POSIX_C_SOURCE` |
| `child_render` | function | `src/renderer.c:25` | `static void child_render(int wfd, const char *html, size_t len)` |
| `rd_render_html` | function | `src/renderer.c:70` | `rd_status rd_render_html(const char *html, size_t len, rd_result *out)` |
| `rd_result_free` | function | `src/renderer.c:120` | `void rd_result_free(rd_result *out)` |
| `read_field` | function | `src/renderer.c:53` | `static int read_field(int fd, char **out, size_t *out_len)` |
| `write_full` | function | `src/renderer.c:40` | `&& write_full(wfd, &tl, sizeof tl) == 0 && (tl == 0 \|\| write_full(wfd, title, tl) == 0) && write_full(wfd, &xl...` |
| `RP_MAX_HOST` | macro | `src/request_policy.c:17` | `#define RP_MAX_HOST` |
| `RP_MAX_LABELS` | macro | `src/request_policy.c:18` | `#define RP_MAX_LABELS` |
| `ci_starts_with` | function | `src/request_policy.c:26` | `static int ci_starts_with(const char *s, const char *prefix)` |
| `hdr_forbidden` | function | `src/request_policy.c:184` | `static int hdr_forbidden(const char *n, size_t len)` |
| `hdr_lower` | function | `src/request_policy.c:162` | `static int hdr_lower(int c)` |
| `hdr_name_has_prefix` | function | `src/request_policy.c:171` | `static int hdr_name_has_prefix(const char *a, size_t alen, const char *lit)` |
| `hdr_name_ieq` | function | `src/request_policy.c:164` | `static int hdr_name_ieq(const char *a, size_t alen, const char *lit)` |
| `hdr_token_char` | function | `src/request_policy.c:178` | `static int hdr_token_char(unsigned char c)` |
| `lower` | function | `src/request_policy.c:22` | `static char lower(char c)` |
| `psl_cmp` | function | `src/request_policy.c:36` | `static int psl_cmp(const void *key, const void *elem)` |
| `psl_in` | function | `src/request_policy.c:40` | `static int psl_in(const char *const *arr, size_t n, const char *key)` |
| `public_suffix_labels` | function | `src/request_policy.c:48` | `static size_t public_suffix_labels(const char *host, const size_t *off, size_t n)` |
| `rp_evaluate` | function | `src/request_policy.c:143` | `rp_decision rp_evaluate(const char *top_level_url, const char *request_url)` |
| `rp_host_of` | function | `src/request_policy.c:76` | `int rp_host_of(const char *url, char *out, size_t out_size)` |
| `rp_same_site` | function | `src/request_policy.c:134` | `int rp_same_site(const char *top_level_url, const char *request_url)` |
| `rp_sanitize_request_headers` | function | `src/request_policy.c:197` | `int rp_sanitize_request_headers(const char *raw, char *out, size_t cap)` |
| `rp_site_of` | function | `src/request_policy.c:102` | `int rp_site_of(const char *host, char *out, size_t out_size)` |
| `clamp_coord` | function | `src/scroll_req.c:10` | `static int32_t clamp_coord(double v)` |
| `clamp_count` | function | `src/scroll_req.c:17` | `static int32_t clamp_count(size_t n)` |
| `coord_ok` | function | `src/scroll_req.c:33` | `static int coord_ok(int32_t v)` |
| `element_scroll` | function | `src/scroll_req.c:60` | `static double element_scroll(int block, double cur, double h, double pt, double pb,              ...` |
| `srq_decode` | function | `src/scroll_req.c:37` | `int srq_decode(const int32_t in[SRQ_WIRE_N], size_t max_handles, srq_req *out)` |
| `srq_encode` | function | `src/scroll_req.c:21` | `void srq_encode(const srq_req *r, int32_t out[SRQ_WIRE_N])` |
| `srq_smooth` | function | `src/scroll_req.c:110` | `int srq_smooth(const srq_req *r, int root_smooth)` |
| `srq_target` | function | `src/scroll_req.c:80` | `int srq_target(const srq_req *r, const srq_view *v, double el_top, double el_bottom,             ...` |
| `SF_GUARD_HOST_MAX` | macro | `src/secure_fetch.c:535` | `#define SF_GUARD_HOST_MAX` |
| `SF_RCACHE_SLOTS` | macro | `src/secure_fetch.c:1310` | `#define SF_RCACHE_SLOTS` |
| `SF_RCACHE_TTL_S` | macro | `src/secure_fetch.c:1311` | `#define SF_RCACHE_TTL_S` |
| `_POSIX_C_SOURCE` | macro | `src/secure_fetch.c:12` | `#define _POSIX_C_SOURCE` |
| `add_header` | function | `src/secure_fetch.c:931` | `static int add_header(struct curl_slist **h, const char *line)` |
| `body_sink` | struct | `src/secure_fetch.c:512` | `` |
| `ci_index` | function | `src/secure_fetch.c:61` | `static long ci_index(const char *haystack, const char *needle)` |
| `ci_starts_with` | function | `src/secure_fetch.c:49` | `static int ci_starts_with(const char *haystack, const char *prefix)` |
| `copy_bounded` | function | `src/secure_fetch.c:567` | `static void copy_bounded(char *dst, size_t dstsz, const char *src)` |
| `copy_checked` | function | `src/secure_fetch.c:361` | `static int copy_checked(char *dst, size_t dstsz, const char *src)` |
| `database` | function | `src/secure_fetch.c:582` | `* NID in the OBJ database (OBJ_sn2nid returns 0 on OpenSSL 3.6), so the * NID path below reports every PQ-hybrid...` |
| `fetch_ctx` | struct | `src/secure_fetch.c:537` | `` |
| `get_negotiated_group_name` | function | `src/secure_fetch.c:578` | `static const char *get_negotiated_group_name(SSL *ssl)` |
| `group` | function | `src/secure_fetch.c:596` | `* group (for both TLS 1.2 ECDHE and TLS 1.3). */ nid = SSL_get_shared_group(ssl, 0);` |
| `header_cb` | function | `src/secure_fetch.c:647` | `static size_t header_cb(char *buffer, size_t size, size_t nitems, void *userdata)` |
| `header_value_clean` | function | `src/secure_fetch.c:267` | `static int header_value_clean(const char *s)` |
| `inspect_chain` | function | `src/secure_fetch.c:746` | `static int inspect_chain(SSL *ssl, sf_chain_info *info, char *sigbuf, size_t sigbuf_len)` |
| `module` | function | `src/secure_fetch.c:435` | `* pure url module (DRY);` |
| `name_is_pq_sig` | function | `src/secure_fetch.c:736` | `static int name_is_pq_sig(int pknid)` |
| `progress` | function | `src/secure_fetch.c:521` | `* transfer is in progress (via CURLINFO_TLS_SSL_PTR);` |
| `rcache_put_ram` | function | `src/secure_fetch.c:1343` | `static int rcache_put_ram(const char *from, const char *to, time_t now)` |
| `redirect` | function | `src/secure_fetch.c:1027` | `* redirect (CURLOPT_UNRESTRICTED_AUTH is 0), so credentials never leak to a      * different orig...` |
| `refused` | function | `src/secure_fetch.c:804` | `* a private peer is then refused (fail closed). */ static void sf_guard_init(fetch_ctx *ctx, cons...` |
| `sf_accept_language_or_default` | function | `src/secure_fetch.c:277` | `const char *sf_accept_language_or_default(const char *lang)` |
| `sf_attempt_get` | function | `src/secure_fetch.c:1668` | `static sf_status sf_attempt_get(const char *url, const sf_config *cfg, sf_response *out,         ...` |
| `sf_attempt_post` | function | `src/secure_fetch.c:1674` | `static sf_status sf_attempt_post(const char *url, const sf_config *cfg, sf_response *out,        ...` |
| `sf_check_chain_policy` | function | `src/secure_fetch.c:320` | `sf_status sf_check_chain_policy(const sf_chain_info *chain, sf_policy policy)` |
| `sf_check_group_is_pq` | function | `src/secure_fetch.c:311` | `sf_status sf_check_group_is_pq(const char *negotiated_group)` |
| `sf_check_tls_version` | function | `src/secure_fetch.c:306` | `sf_status sf_check_tls_version(const char *negotiated_version)` |
| `sf_ci_prefix` | function | `src/secure_fetch.c:442` | `static int sf_ci_prefix(const char *s, const char *p)` |
| `sf_config_default` | function | `src/secure_fetch.c:238` | `sf_config sf_config_default(void)` |
| `sf_cookie_header_for` | function | `src/secure_fetch.c:188` | `size_t sf_cookie_header_for(const char *url, char *out, size_t outsz)` |
| `sf_cookie_line_matches` | function | `src/secure_fetch.c:118` | `int sf_cookie_line_matches(const char *line, const char *host, const char *path,                 ...` |
| `sf_cookie_put` | function | `src/secure_fetch.c:217` | `void sf_cookie_put(const char *url, const char *namevalue)` |
| `sf_document_url` | function | `src/secure_fetch.c:377` | `int sf_document_url(const char *requested, const char *final_url, char *out, size_t cap)` |
| `sf_downgrade_of` | function | `src/secure_fetch.c:1659` | `static int sf_downgrade_of(sf_policy p)` |
| `sf_enforce_policy` | function | `src/secure_fetch.c:330` | `sf_status sf_enforce_policy(const char *tls_version, const char *group,                          ...` |
| `sf_fallback_policy` | function | `src/secure_fetch.c:1638` | `int sf_fallback_policy(sf_status failed, sf_policy tried, int allowlisted, sf_policy *next)` |
| `sf_get` | function | `src/secure_fetch.c:1290` | `sf_status sf_get(const char *url, const sf_config *cfg, sf_response *out)` |
| `sf_get_follow` | function | `src/secure_fetch.c:1401` | `sf_status sf_get_follow(const char *url, const sf_config *cfg, sf_response *out,                 ...` |
| `sf_get_follow_navigable` | function | `src/secure_fetch.c:1701` | `sf_status sf_get_follow_navigable(const char *url, sf_config *cfg, sf_response *out,             ...` |
| `sf_global_init` | function | `src/secure_fetch.c:90` | `void sf_global_init(void)` |
| `sf_guard_opensocket` | function | `src/secure_fetch.c:831` | `static curl_socket_t sf_guard_opensocket(void *clientp, curlsocktype purpose,                    ...` |
| `sf_guard_prereq` | function | `src/secure_fetch.c:858` | `static int sf_guard_prereq(void *clientp, char *conn_primary_ip, char *conn_local_ip,            ...` |
| `sf_header_value` | function | `src/secure_fetch.c:390` | `int sf_header_value(const char *header_line, const char *name, char *out, size_t outsz)` |
| `sf_impersonate_kex_groups` | function | `src/secure_fetch.c:281` | `const char *sf_impersonate_kex_groups(void)` |
| `sf_impersonate_tls13_ciphers` | function | `src/secure_fetch.c:282` | `const char *sf_impersonate_tls13_ciphers(void)` |
| `sf_is_redirect_code` | function | `src/secure_fetch.c:370` | `int sf_is_redirect_code(long http_code)` |
| `sf_may_resend` | function | `src/secure_fetch.c:1634` | `int sf_may_resend(int idempotent, int request_sent)` |
| `sf_navigable` | function | `src/secure_fetch.c:1679` | `static sf_status sf_navigable(sf_attempt_fn attempt, int idempotent, const char *url,            ...` |
| `sf_parse_location_header` | function | `src/secure_fetch.c:412` | `sf_status sf_parse_location_header(const char *header_line, char *out, size_t outsz)` |
| `sf_perform` | function | `src/secure_fetch.c:1119` | `static sf_status sf_perform(const char *url, const sf_config *cfg, sf_response *out,             ...` |
| `sf_post` | function | `src/secure_fetch.c:1294` | `sf_status sf_post(const char *url, const sf_config *cfg,                   const void *body, size...` |
| `sf_post_navigable` | function | `src/secure_fetch.c:1706` | `sf_status sf_post_navigable(const char *url, sf_config *cfg, const void *body,                   ...` |
| `sf_rcache_clear` | function | `src/secure_fetch.c:1324` | `void sf_rcache_clear(void)` |
| `sf_rcache_entry` | struct | `src/secure_fetch.c:1313` | `` |
| `sf_rcache_get` | function | `src/secure_fetch.c:1372` | `int sf_rcache_get(const char *from, time_t now, char *out, size_t cap)` |
| `sf_rcache_put` | function | `src/secure_fetch.c:1362` | `int sf_rcache_put(const char *from, const char *to, time_t now)` |
| `sf_rcache_set_backing` | function | `src/secure_fetch.c:1335` | `void sf_rcache_set_backing(sf_rcache_load_fn load, sf_rcache_save_fn save, void *ctx)` |
| `sf_resolve_redirect` | function | `src/secure_fetch.c:430` | `sf_status sf_resolve_redirect(const char *base_url, const char *location,                        ...` |
| `sf_response_free` | function | `src/secure_fetch.c:482` | `void sf_response_free(sf_response *resp)` |
| `sf_setup_handle` | function | `src/secure_fetch.c:945` | `static sf_status sf_setup_handle(CURL *curl, const char *url, const sf_config *local,            ...` |
| `sf_share_lock` | function | `src/secure_fetch.c:77` | `static void sf_share_lock(CURL *handle, curl_lock_data data,                           curl_lock_...` |
| `sf_share_unlock` | function | `src/secure_fetch.c:83` | `static void sf_share_unlock(CURL *handle, curl_lock_data data, void *userptr)` |
| `sf_url_host_path` | function | `src/secure_fetch.c:173` | `static int sf_url_host_path(const char *url, char *host, size_t hostsz,                          ...` |
| `sf_url_is_http` | function | `src/secure_fetch.c:294` | `static int sf_url_is_http(const char *url)` |
| `sf_user_agent_or_default` | function | `src/secure_fetch.c:273` | `const char *sf_user_agent_or_default(const char *ua)` |
| `sf_validate_url` | function | `src/secure_fetch.c:286` | `sf_status sf_validate_url(const char *url)` |
| `sf_ws` | struct | `src/secure_fetch.c:1487` | `` |
| `sf_ws_close` | function | `src/secure_fetch.c:1623` | `void sf_ws_close(sf_ws *ws)` |
| `sf_ws_fd` | function | `src/secure_fetch.c:1616` | `int sf_ws_fd(const sf_ws *ws)` |
| `sf_ws_open` | function | `src/secure_fetch.c:1515` | `sf_status sf_ws_open(const char *url, const sf_config *cfg, sf_ws **out)` |
| `sf_ws_recv` | function | `src/secure_fetch.c:1594` | `sf_status sf_ws_recv(sf_ws *ws, void *buf, size_t cap, size_t *got, int *flags, size_t *left)` |
| `sf_ws_send` | function | `src/secure_fetch.c:1571` | `sf_status sf_ws_send(sf_ws *ws, const void *data, size_t len, int binary)` |
| `sf_ws_url_check` | function | `src/secure_fetch.c:1494` | `sf_status sf_ws_url_check(const char *url)` |
| `sink` | type_alias | `src/secure_fetch.c:536` | `typedef struct fetch_ctx { body_sink sink;` |
| `this` | function | `src/secure_fetch.c:628` | `* We must NOT hardcode this (e.g., to "X25519"), as it breaks the checks. * PQ for groups that are not X25519 and...` |
| `tls_capture` | struct | `src/secure_fetch.c:525` | `` |
| `tls_capture_from_ssl` | function | `src/secure_fetch.c:621` | `static void tls_capture_from_ssl(tls_capture *cap, SSL *ssl)` |
| `tls_capture_try` | function | `src/secure_fetch.c:611` | `static void tls_capture_try(tls_capture *cap)` |
| `write_cb` | function | `src/secure_fetch.c:704` | `static size_t write_cb(char *ptr, size_t size, size_t nmemb, void *userdata)` |
| `ws_free` | function | `src/secure_fetch.c:1506` | `static void ws_free(sf_ws *ws)` |
| `ws_ssl_ctx_cb` | function | `src/secure_fetch.c:1480` | `static CURLcode ws_ssl_ctx_cb(CURL *curl, void *sslctx, void *userdata)` |
| `ws_ssl_info_cb` | function | `src/secure_fetch.c:1473` | `static void ws_ssl_info_cb(const SSL *ssl, int where, int ret)` |
| `STP_KEY_MAX` | macro | `src/settings_page.c:495` | `#define STP_KEY_MAX` |
| `STP_NBOX` | macro | `src/settings_page.c:473` | `#define STP_NBOX` |
| `STP_OK` | macro | `src/settings_page.c:199` | `#define STP_OK` |
| `STP_VAL_MAX` | macro | `src/settings_page.c:496` | `#define STP_VAL_MAX` |
| `box_field` | function | `src/settings_page.c:475` | `static int *box_field(stp_changes *c, unsigned bit)` |
| `checkbox` | function | `src/settings_page.c:209` | `static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub)` |
| `decode` | function | `src/settings_page.c:439` | `static int decode(const char *s, size_t n, char *out, size_t cap)` |
| `hexval` | function | `src/settings_page.c:430` | `static int hexval(char c)` |
| `is_identity_key` | function | `src/settings_page.c:487` | `static int is_identity_key(const char *k)` |
| `is_lower_hex` | function | `src/settings_page.c:98` | `static int is_lower_hex(char c)` |
| `open_form` | function | `src/settings_page.c:202` | `static void open_form(stp_buf *o, const stp_state *s, const char *marker)` |
| `open_section` | function | `src/settings_page.c:224` | `static void open_section(stp_buf *o, const stp_state *s, stp_cat c)` |
| `put` | function | `src/settings_page.c:24` | `static void put(stp_buf *o, const char *s)` |
| `put_esc` | function | `src/settings_page.c:44` | `static void put_esc(stp_buf *o, const char *s)` |
| `putf` | function | `src/settings_page.c:33` | `static void putf(stp_buf *o, const char *fmt, ...)` |
| `radio` | function | `src/settings_page.c:216` | `static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,    ...` |
| `section_about` | function | `src/settings_page.c:362` | `static void section_about(stp_buf *o, const stp_state *s)` |
| `section_general` | function | `src/settings_page.c:230` | `static void section_general(stp_buf *o, const stp_state *s)` |
| `section_identity` | function | `src/settings_page.c:325` | `static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `section_network` | function | `src/settings_page.c:306` | `static void section_network(stp_buf *o, const stp_state *s)` |
| `section_privacy` | function | `src/settings_page.c:255` | `static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id)` |
| `stp_box` | struct | `src/settings_page.c:458` | `` |
| `stp_buf` | struct | `src/settings_page.c:18` | `` |
| `stp_cat_from_name` | function | `src/settings_page.c:85` | `stp_cat stp_cat_from_name(const char *name, size_t n)` |
| `stp_cat_info` | struct | `src/settings_page.c:60` | `` |
| `stp_cat_name` | function | `src/settings_page.c:92` | `const char *stp_cat_name(stp_cat c)` |
| `stp_parse` | function | `src/settings_page.c:498` | `void stp_parse(const char *query, const char *token, stp_changes *out)` |
| `stp_render` | function | `src/settings_page.c:389` | `size_t stp_render(const stp_state *s, char *out, size_t cap)` |
| `stp_token_from_bytes` | function | `src/settings_page.c:114` | `void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1])` |
| `stp_token_ok` | function | `src/settings_page.c:107` | `int stp_token_ok(const char *a, const char *b)` |
| `text_field` | function | `src/settings_page.c:319` | `static void text_field(stp_buf *o, const char *label, const char *name, const char *value)` |
| `token_shape` | function | `src/settings_page.c:100` | `static int token_shape(const char *t)` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:155` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:30` | `` |
| `shc_css` | function | `src/sheet_cache.c:107` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_dup` | function | `src/sheet_cache.c:72` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:101` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:117` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:136` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:89` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:39` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:47` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:67` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:96` | `void shc_release(shc_sheet *s)` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:81` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:111` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `sms_active` | function | `src/smooth_scroll.c:64` | `int sms_active(const sms_state *s)` |
| `sms_goal` | function | `src/smooth_scroll.c:59` | `double sms_goal(const sms_state *s)` |
| `sms_init` | function | `src/smooth_scroll.c:7` | `void sms_init(sms_state *s, double pos)` |
| `sms_jump` | function | `src/smooth_scroll.c:15` | `void sms_jump(sms_state *s, double pos)` |
| `sms_retarget` | function | `src/smooth_scroll.c:21` | `void sms_retarget(sms_state *s, double target, double now_ms, double dur_ms)` |
| `sms_sample` | function | `src/smooth_scroll.c:35` | `double sms_sample(sms_state *s, double now_ms)` |
| `fnv1a` | function | `src/style_set.c:7` | `static uint64_t fnv1a(const char *s, size_t n)` |
| `has_layer` | function | `src/style_set.c:18` | `static int has_layer(const char *s, size_t n)` |
| `lower_ascii` | function | `src/style_set.c:13` | `static int lower_ascii(int c)` |
| `sts_keep_mask` | function | `src/style_set.c:30` | `size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep)` |
| `_GNU_SOURCE` | macro | `src/subreq_batch.c:2` | `#define _GNU_SOURCE` |
| `all_done_locked` | function | `src/subreq_batch.c:164` | `static int all_done_locked(const sqb *b)` |
| `batch_destroy` | function | `src/subreq_batch.c:58` | `static void batch_destroy(sqb *b)` |
| `dup_n` | function | `src/subreq_batch.c:37` | `static char *dup_n(const char *s, size_t n)` |
| `job_free` | function | `src/subreq_batch.c:51` | `static void job_free(sqb_job *j)` |
| `job_main` | function | `src/subreq_batch.c:65` | `static void *job_main(void *arg)` |
| `res_clear` | function | `src/subreq_batch.c:46` | `static void res_clear(sqb_res *r)` |
| `sqb` | struct | `src/subreq_batch.c:23` | `` |
| `sqb_abandon` | function | `src/subreq_batch.c:224` | `void sqb_abandon(sqb *b)` |
| `sqb_count` | function | `src/subreq_batch.c:154` | `size_t sqb_count(const sqb *b)` |
| `sqb_free` | function | `src/subreq_batch.c:247` | `void sqb_free(sqb *b)` |
| `sqb_job` | struct | `src/subreq_batch.c:11` | `` |
| `sqb_new` | function | `src/subreq_batch.c:97` | `sqb *sqb_new(int max_threads, sqb_run_fn run, void *ctx)` |
| `sqb_new_owned` | function | `src/subreq_batch.c:101` | `sqb *sqb_new_owned(int max_threads, sqb_run_fn run, void *ctx, void (*free_ctx)(void *))` |
| `sqb_remove` | function | `src/subreq_batch.c:191` | `void sqb_remove(sqb *b, const size_t *idx, size_t k)` |
| `sqb_reset` | function | `src/subreq_batch.c:217` | `void sqb_reset(sqb *b)` |
| `sqb_result` | function | `src/subreq_batch.c:213` | `const sqb_res *sqb_result(const sqb *b, size_t i)` |
| `sqb_submit` | function | `src/subreq_batch.c:127` | `int sqb_submit(sqb *b, int refused, const sqb_req *req)` |
| `sqb_wait_all` | function | `src/subreq_batch.c:156` | `void sqb_wait_all(sqb *b)` |
| `sqb_wait_ready` | function | `src/subreq_batch.c:169` | `size_t sqb_wait_ready(sqb *b, long wait_ms, size_t *idx, size_t cap)` |
| `svp_alpha` | function | `src/svg_paint.c:31` | `static double svp_alpha(int opacity, int paint_opacity)` |
| `svp_draw` | function | `src/svg_paint.c:139` | `void svp_draw(cairo_t *cr, const sv_image *img,               double x, double y, double w, doubl...` |
| `svp_draw_ex` | function | `src/svg_paint.c:144` | `void svp_draw_ex(cairo_t *cr, const sv_image *img,                  double x, double y, double w,...` |
| `svp_draw_text` | function | `src/svg_paint.c:126` | `static void svp_draw_text(cairo_t *cr, const sv_shape *sh, int current_rgb)` |
| `svp_rect_path` | function | `src/svg_paint.c:38` | `static void svp_rect_path(cairo_t *cr, const sv_shape *sh)` |
| `svp_shape_path` | function | `src/svg_paint.c:73` | `static void svp_shape_path(cairo_t *cr, const sv_image *img, const sv_shape *sh)` |
| `sr_rasterize` | function | `src/svg_raster.c:50` | `img_status sr_rasterize(const uint8_t *bytes, size_t len, img_pixels *out)` |
| `sr_skip_past` | function | `src/svg_raster.c:18` | `static size_t sr_skip_past(const uint8_t *b, size_t i, size_t n, const char *end)` |
| `sr_sniff` | function | `src/svg_raster.c:25` | `int sr_sniff(const uint8_t *bytes, size_t len)` |
| `sr_ws` | function | `src/svg_raster.c:14` | `static int sr_ws(uint8_t c)` |
| `SV_MAX_ATTRS` | macro | `src/svg_render.c:98` | `#define SV_MAX_ATTRS` |
| `SV_MAX_RULES` | macro | `src/svg_render.c:316` | `#define SV_MAX_RULES` |
| `id` | function | `src/svg_render.c:312` | `* one optional class and one optional id (comma lists split);` |
| `point` | function | `src/svg_render.c:732` | `* current point (SVG 8.3.6). */ int had = (prev == 'C' \|\| prev == 'c' \|\| prev == 'S' \|\| prev == 's');` |
| `r` | type_alias | `src/svg_render.c:325` | `typedef struct sv_sheet { sv_rule r[SV_MAX_RULES];` |
| `stroke` | type_alias | `src/svg_render.c:153` | `typedef struct sv_ctx { int fill, stroke;` |
| `sv_apply_decls` | function | `src/svg_render.c:452` | `static void sv_apply_decls(sv_ctx *ctx, const char *st, size_t sl)` |
| `sv_apply_prop` | function | `src/svg_render.c:266` | `static void sv_apply_prop(sv_ctx *ctx, const char *nm, size_t nl,                           const...` |
| `sv_arc_to_cubics` | function | `src/svg_render.c:564` | `static int sv_arc_to_cubics(sv_image *im, sv_shape *sh,                             double x0, do...` |
| `sv_attr` | struct | `src/svg_render.c:93` | `` |
| `sv_attr_get` | function | `src/svg_render.c:101` | `static const char *sv_attr_get(const sv_attr *at, size_t nat, const char *name, size_t *len)` |
| `sv_attr_num` | function | `src/svg_render.c:110` | `static double sv_attr_num(const sv_attr *at, size_t nat, const char *name, double dflt)` |
| `sv_collect_text` | function | `src/svg_render.c:901` | `static void sv_collect_text(const char *s, size_t n, size_t *i, char *dst, size_t cap)` |
| `sv_ctx` | struct | `src/svg_render.c:153` | `` |
| `sv_ctx_from_attrs` | function | `src/svg_render.c:464` | `static void sv_ctx_from_attrs(sv_ctx *ctx, const sv_attr *at, size_t nat,                        ...` |
| `sv_fit` | function | `src/svg_render.c:919` | `void sv_fit(const sv_image *img, double dw, double dh,             double *scale, double *off_x, ...` |
| `sv_flag` | function | `src/svg_render.c:642` | `static int sv_flag(const char *s, size_t n, size_t *i, double *out)` |
| `sv_has_token` | function | `src/svg_render.c:421` | `static int sv_has_token(const char *l, size_t ln, const char *t, size_t tl)` |
| `sv_ident_ch` | function | `src/svg_render.c:331` | `static int sv_ident_ch(char c)` |
| `sv_is_digit` | function | `src/svg_render.c:27` | `static int sv_is_digit(char c)` |
| `sv_is_dropped_element` | function | `src/svg_render.c:811` | `static int sv_is_dropped_element(const char *name, size_t n)` |
| `sv_is_space` | function | `src/svg_render.c:23` | `static int sv_is_space(char c)` |
| `sv_lower` | function | `src/svg_render.c:29` | `static char sv_lower(char c)` |
| `sv_mat_identity` | function | `src/svg_render.c:163` | `static void sv_mat_identity(double *m)` |
| `sv_mat_mul` | function | `src/svg_render.c:168` | `static void sv_mat_mul(const double *a, const double *b, double *out)` |
| `sv_new_seg` | function | `src/svg_render.c:528` | `static sv_seg *sv_new_seg(sv_image *im, sv_shape *sh)` |
| `sv_new_shape` | function | `src/svg_render.c:489` | `static sv_shape *sv_new_shape(sv_image *im, int kind, const sv_ctx *ctx)` |
| `sv_parse` | function | `src/svg_render.c:939` | `sv_status sv_parse(const char *markup, size_t len, sv_image *out)` |
| `sv_parse_ex` | function | `src/svg_render.c:943` | `sv_status sv_parse_ex(const char *markup, size_t len, sv_image *out, int root_fill)` |
| `sv_parse_path` | function | `src/svg_render.c:653` | `static void sv_parse_path(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_points` | function | `src/svg_render.c:508` | `static void sv_parse_points(sv_image *im, sv_shape *sh, const char *s, size_t n)` |
| `sv_parse_transform` | function | `src/svg_render.c:181` | `static void sv_parse_transform(const char *s, size_t n, double *m)` |
| `sv_rule` | struct | `src/svg_render.c:318` | `` |
| `sv_rule_matches` | function | `src/svg_render.c:432` | `static int sv_rule_matches(const sv_rule *r, const char *name, size_t nl,                        ...` |
| `sv_rule_selector` | function | `src/svg_render.c:337` | `static int sv_rule_selector(const char *s, size_t n, sv_rule *r)` |
| `sv_scan_attrs` | function | `src/svg_render.c:823` | `static void sv_scan_attrs(const char *s, size_t n, size_t *i,                           sv_attr *...` |
| `sv_seg_cubic` | function | `src/svg_render.c:550` | `static int sv_seg_cubic(sv_image *im, sv_shape *sh,                         double x1, double y1,...` |
| `sv_seg_line` | function | `src/svg_render.c:543` | `static int sv_seg_line(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_seg_move` | function | `src/svg_render.c:536` | `static int sv_seg_move(sv_image *im, sv_shape *sh, double x, double y)` |
| `sv_sep` | function | `src/svg_render.c:84` | `static void sv_sep(const char *s, size_t n, size_t *i)` |
| `sv_sheet` | struct | `src/svg_render.c:326` | `` |
| `sv_sheet_collect` | function | `src/svg_render.c:404` | `static void sv_sheet_collect(sv_sheet *sh, const char *m, size_t n)` |
| `sv_sheet_parse` | function | `src/svg_render.c:361` | `static void sv_sheet_parse(sv_sheet *sh, const char *s, size_t n)` |
| `sv_skip_subtree` | function | `src/svg_render.c:869` | `static void sv_skip_subtree(const char *s, size_t n, size_t *i, const char *name, size_t nlen)` |
| `sv_span_eq` | function | `src/svg_render.c:34` | `static int sv_span_eq(const char *s, size_t n, const char *lit)` |
| `sv_style_next` | function | `src/svg_render.c:240` | `static int sv_style_next(const char *s, size_t n, size_t *i,                          const char ...` |
| `_GNU_SOURCE` | macro | `src/tab.c:8` | `#define _GNU_SOURCE` |
| `adopt_worker` | function | `src/tab.c:911` | `static tab_status adopt_worker(const tab_spawned *sp, tab **out)` |
| `clip_pm_ok` | function | `src/tab.c:69` | `static int clip_pm_ok(int32_t v)` |
| `column` | function | `src/tab.c:364` | `* a narrow column (jkanime's player). Mirrors the emission side, where a * control now carries the same annotation...` |
| `exec_worker_child` | function | `src/tab.c:844` | `static void exec_worker_child(int rfd, int wfd)` |
| `fn` | function | `src/tab.c:1189` | `&& fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);` |
| `ignore_sigpipe` | function | `src/tab.c:117` | `void ignore_sigpipe(void)` |
| `io_failure` | function | `src/tab.c:801` | `tab_status io_failure(tab *t)` |
| `layout` | function | `src/tab.c:353` | `* only at layout (bx_lp_px): setting one without the other would make * the pair disagree about the same property....` |
| `lifeline_forked` | function | `src/tab.c:811` | `static void lifeline_forked(void)` |
| `lifeline_hold` | function | `src/tab.c:829` | `static void lifeline_hold(void)` |
| `lifeline_open` | function | `src/tab.c:815` | `static void lifeline_open(void)` |
| `parse_worker_fd` | function | `src/tab.c:85` | `static int parse_worker_fd(const char *s, int *out)` |
| `rad_len_ok` | function | `src/tab.c:75` | `static int rad_len_ok(int32_t v, int dflt)` |
| `read_console` | function | `src/tab.c:746` | `int read_console(int fd, fb_buffer *out)` |
| `read_field` | function | `src/tab.c:143` | `int read_field(int fd, char **out, size_t *out_len)` |
| `read_view` | function | `src/tab.c:156` | `int read_view(int fd, pv_view **out)` |
| `read_view_raw` | function | `src/tab.c:164` | `static int read_view_raw(int fd, pv_view **out)` |
| `reap_spawned` | function | `src/tab.c:902` | `static void reap_spawned(const tab_spawned *sp, int kill_it)` |
| `send_request` | function | `src/tab.c:791` | `tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len)` |
| `spawn_worker` | function | `src/tab.c:871` | `static tab_status spawn_worker(tab_spawned *sp)` |
| `tab_batch_fill` | function | `src/tab.c:1268` | `int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,      ...` |
| `tab_fetch_one` | function | `src/tab.c:1197` | `int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen,    ...` |
| `tab_inflight_request_headers` | function | `src/tab.c:1147` | `const char *tab_inflight_request_headers(void)` |
| `tab_last_subreq_stats` | function | `src/tab.c:1069` | `void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us)` |
| `tab_net_fn_free` | function | `src/tab.c:1261` | `void tab_net_fn_free(void *p)` |
| `tab_note_css_served` | function | `src/tab.c:1220` | `static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,  ...` |
| `tab_op_budget_us` | function | `src/tab.c:1216` | `int64_t tab_op_budget_us(const tab *t)` |
| `tab_open` | function | `src/tab.c:962` | `tab_status tab_open(tab **out)` |
| `tab_page_keep_view` | function | `src/tab.c:1053` | `void tab_page_keep_view(tab_page *prev, tab_page *next)` |
| `tab_parse_worker_args` | function | `src/tab.c:97` | `int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd)` |
| `tab_prewarm` | function | `src/tab.c:933` | `void tab_prewarm(void)` |
| `tab_prewarmed` | function | `src/tab.c:939` | `int tab_prewarmed(void)` |
| `tab_prewarmed_pid` | function | `src/tab.c:946` | `int tab_prewarmed_pid(void)` |
| `tab_read_full` | function | `src/tab.c:41` | `int tab_read_full(int fd, void *buf, size_t n)` |
| `tab_read_subreq_fields` | function | `src/tab.c:1205` | `int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,         ...` |
| `tab_refresh_alive` | function | `src/tab.c:124` | `void tab_refresh_alive(tab *t)` |
| `tab_report_final_url` | function | `src/tab.c:1136` | `void tab_report_final_url(const char *url)` |
| `tab_report_response_headers` | function | `src/tab.c:1122` | `void tab_report_response_headers(const char *lines)` |
| `tab_retire_batch` | function | `src/tab.c:1014` | `void tab_retire_batch(tab *t)` |
| `tab_serve_subreq` | function | `src/tab.c:1236` | `int tab_serve_subreq(tab *t, int net_granted, int css_granted)` |
| `tab_set_async_fetcher` | function | `src/tab.c:1025` | `void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *))` |
| `tab_set_cookies` | function | `src/tab.c:1102` | `void tab_set_cookies(tab *t, const char *cookies)` |
| `tab_set_css_allowed` | function | `src/tab.c:1064` | `void tab_set_css_allowed(tab *t, int allowed)` |
| `tab_set_css_sink` | function | `src/tab.c:1033` | `void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx)` |
| `tab_set_fetcher` | function | `src/tab.c:1008` | `void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx)` |
| `tab_set_frame_id` | function | `src/tab.c:1086` | `void tab_set_frame_id(tab *t, int id)` |
| `tab_set_frame_names` | function | `src/tab.c:1091` | `void tab_set_frame_names(tab *t, const char *names)` |
| `tab_set_has_opener` | function | `src/tab.c:1082` | `void tab_set_has_opener(tab *t, int on)` |
| `tab_set_identity` | function | `src/tab.c:1074` | `void tab_set_identity(tab *t, const char *serialized)` |
| `tab_set_lazy_ticks` | function | `src/tab.c:1048` | `void tab_set_lazy_ticks(tab *t, int on)` |
| `tab_set_media_decoder` | function | `src/tab.c:1004` | `void tab_set_media_decoder(tab *t, tab_media_fn fn)` |
| `tab_set_net_allowed` | function | `src/tab.c:1043` | `void tab_set_net_allowed(tab *t, int allowed)` |
| `tab_set_op_net_budget_ms` | function | `src/tab.c:1039` | `void tab_set_op_net_budget_ms(tab *t, int ms)` |
| `tab_set_viewport_w` | function | `src/tab.c:1097` | `void tab_set_viewport_w(tab *t, int px)` |
| `tab_set_webgl` | function | `src/tab.c:985` | `int tab_set_webgl(tab *t, int on, const char *exe)` |
| `tab_shutdown_spare` | function | `src/tab.c:953` | `void tab_shutdown_spare(void)` |
| `tab_subreq_permitted` | function | `src/tab.c:1108` | `int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method)` |
| `tab_take_final_url` | function | `src/tab.c:1141` | `char *tab_take_final_url(void)` |
| `tab_wflush` | function | `src/tab.c:18` | `int tab_wflush(void)` |
| `tab_worker_dispatch` | function | `src/tab.c:107` | `void tab_worker_dispatch(int argc, char **argv)` |
| `tab_write_full` | function | `src/tab.c:29` | `int tab_write_full(int fd, const void *buf, size_t n)` |
| `tab_write_reply` | function | `src/tab.c:1153` | `int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,                  ...` |
| `tests` | function | `src/tab.c:239` | `* here lost the reserved box in the real browser while the page_view * tests (which never cross the pipe) stayed...` |
| `write_op` | function | `src/tab.c:784` | `int write_op(tab *t, uint8_t op)` |
| `FB_MAX_FILE_BYTES` | function | `src/tab_child.c:1023` | `* FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify  * the stream. ...` |
| `_GNU_SOURCE` | macro | `src/tab_child.c:6` | `#define _GNU_SOURCE` |
| `budget_remaining_ms` | function | `src/tab_child.c:1053` | `uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms)` |
| `buffer` | function | `src/tab_child.c:519` | `* the buffer (stable child_state member) is wired into the new context's runtime * opaque. Installed regardless of...` |
| `child_computed_style` | function | `src/tab_child.c:134` | `int child_computed_style(child_state *cs, dom_node_id h, css_style *st,                          ...` |
| `child_cq` | function | `src/tab_child.c:30` | `pv_cq_src *child_cq(child_state *cs)` |
| `child_cq_width` | function | `src/tab_child.c:16` | `static int child_cq_width(void *ctx, dom_node_id node)` |
| `child_fetch` | function | `src/tab_child.c:247` | `int child_fetch(void *vctx, const char *method, const char *url,                        const cha...` |
| `child_fetch_async` | function | `src/tab_child.c:307` | `static int child_fetch_async(void *vctx, const char *method, const char *url,                    ...` |
| `child_load` | function | `src/tab_child.c:450` | `int child_load(child_state *cs, const char *html, size_t len, int run_js,                       i...` |
| `child_media_frames` | function | `src/tab_child.c:268` | `int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out)` |
| `child_net_drain` | function | `src/tab_child.c:323` | `void child_net_drain(child_state *cs, int settle_ms)` |
| `child_read_reply` | function | `src/tab_child.c:219` | `static int child_read_reply(child_state *cs, net_reply *out)` |
| `child_reset_page` | function | `src/tab_child.c:61` | `void child_reset_page(child_state *cs)` |
| `child_sheets` | function | `src/tab_child.c:56` | `shc_cache *child_sheets(child_state *cs)` |
| `child_start_parser_async` | function | `src/tab_child.c:367` | `int child_start_parser_async(child_state *cs, const char *src)` |
| `child_write_subreq` | function | `src/tab_child.c:194` | `static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url, ...` |
| `computed_signature` | function | `src/tab_child.c:91` | `static uint64_t computed_signature(dom_index *idx)` |
| `ctype_is_css` | function | `src/tab_child.c:1076` | `int ctype_is_css(const char *ctype)` |
| `ctype_is_javascript` | function | `src/tab_child.c:1067` | `int ctype_is_javascript(const char *ctype)` |
| `fd_read_io` | function | `src/tab_child.c:262` | `static int fd_read_io(void *c, void *buf, size_t n)` |
| `fd_write_io` | function | `src/tab_child.c:263` | `int fd_write_io(void *c, void *buf, size_t n)` |
| `log_external_skip` | function | `src/tab_child.c:1084` | `void log_external_skip(fb_buffer *log, const char *kind, const char *why,                        ...` |
| `net_reply_free` | function | `src/tab_child.c:191` | `static void net_reply_free(net_reply *r)` |
| `prof_lap` | function | `src/tab_child.c:412` | `void prof_lap(const char *what, double *t0)` |
| `prof_now_ms` | function | `src/tab_child.c:402` | `double prof_now_ms(void)` |
| `prof_on` | function | `src/tab_child.c:407` | `int prof_on(void)` |
| `run` | function | `src/tab_child.c:1097` | `* already contains a PV_VIDEO run (avoids duplicates on repeated injection).  * Call after every ...` |
| `run_js` | function | `src/tab_child.c:423` | `* regardless of run_js (a no-JS load simply never records a request). */ /* Installs the page-ind...` |
| `sig_mix` | function | `src/tab_child.c:83` | `static uint64_t sig_mix(uint64_t h, const char *s, size_t n)` |
| `write_field` | function | `src/tab_child.c:556` | `static int write_field(int fd, const char *s)` |
| `write_view` | function | `src/tab_child.c:562` | `int write_view(int wfd, const pv_view *v)` |
| `write_view_raw` | function | `src/tab_child.c:573` | `static int write_view_raw(int wfd, const pv_view *v)` |
| `EPIPE` | function | `src/tab_child_ev.c:525` | `* surfaces as EPIPE (graceful loop exit), not a signal. */ ignore_sigpipe();` |
| `_GNU_SOURCE` | macro | `src/tab_child_ev.c:6` | `#define _GNU_SOURCE` |
| `child_attach_canvases` | function | `src/tab_child_ev.c:443` | `void child_attach_canvases(js_context *js, pv_view *v)` |
| `child_handle_click` | function | `src/tab_child_ev.c:208` | `static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_handle_decode_image` | function | `src/tab_child_ev.c:456` | `static void child_handle_decode_image(int wfd, const char *bytes, size_t len)` |
| `child_handle_decode_image_data` | function | `src/tab_child_ev.c:483` | `static void child_handle_decode_image_data(int wfd, const char *url, size_t len)` |
| `child_handle_eval` | function | `src/tab_child_ev.c:401` | `static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len)` |
| `child_handle_event` | function | `src/tab_child_ev.c:256` | `static void child_handle_event(int wfd, child_state *cs)` |
| `child_handle_geom` | function | `src/tab_child_ev.c:341` | `static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n)` |
| `child_handle_mouse` | function | `src/tab_child_ev.c:302` | `static void child_handle_mouse(int wfd, child_state *cs)` |
| `child_handle_mutation` | function | `src/tab_child_ev.c:71` | `static void child_handle_mutation(int wfd, child_state *cs, int is_tick,                         ...` |
| `child_handle_mutation_ex` | function | `src/tab_child_ev.c:88` | `static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,                      ...` |
| `child_handle_submit` | function | `src/tab_child_ev.c:368` | `static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id)` |
| `child_next_timer_ms` | function | `src/tab_child_ev.c:60` | `int32_t child_next_timer_ms(child_state *cs)` |
| `child_reply_after_event` | function | `src/tab_child_ev.c:81` | `static void child_reply_after_event(int wfd, child_state *cs, int default_action)` |
| `depth` | function | `src/tab_child_ev.c:556` | `* defense in depth (seccomp already excludes open/socket/exec);` |
| `gen_session_key` | function | `src/tab_child_ev.c:503` | `static uint64_t gen_session_key(void)` |
| `geom_parent` | function | `src/tab_child_ev.c:333` | `static dom_node_id geom_parent(void *ctx, dom_node_id n)` |
| `here` | function | `src/tab_child_ev.c:129` | `* here (click, message, socket, popstate) resolved settles now, not at a timer tick that a * page without timers...` |
| `navigation` | function | `src/tab_child_ev.c:214` | `* the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written  * befo...` |
| `tab_worker_run` | function | `src/tab_child_ev.c:523` | `void tab_worker_run(int rfd, int wfd)` |
| `tab_write_full` | function | `src/tab_child_ev.c:188` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `tzset` | function | `src/tab_child_ev.c:541` | `* tzset() caches it while syscalls are still unrestricted. */ setenv("TZ", "UTC0", 1);` |
| `write_opens` | function | `src/tab_child_ev.c:48` | `int write_opens(int wfd, child_state *cs)` |
| `write_storage` | function | `src/tab_child_ev.c:34` | `int write_storage(int wfd, child_state *cs)` |
| `write_ws` | function | `src/tab_child_ev.c:17` | `int write_ws(int wfd, child_state *cs)` |
| `WHERE` | function | `src/tab_child_js.c:729` | `* the console still says WHERE (a module's URL, "inline #n", a src). */ if (es != JS_OK && r.is_exception && r.value...` |
| `_GNU_SOURCE` | macro | `src/tab_child_js.c:6` | `#define _GNU_SOURCE` |
| `buffer` | function | `src/tab_child_js.c:607` | `* longer than any URL buffer (reddit ships one > 8 KiB). Its name is * the URL when it fits, else a per-script...` |
| `child_handle_load` | function | `src/tab_child_js.c:418` | `void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,                   ...` |
| `child_prescript_view` | function | `src/tab_child_js.c:364` | `static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,              ...` |
| `child_send_preview` | function | `src/tab_child_js.c:396` | `static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n)` |
| `content` | function | `src/tab_child_js.c:807` | `* content (same-origin fetches through the trusted parent), scan for * video URLs (.m3u8), and create <video>...` |
| `css_text_emit` | function | `src/tab_child_js.c:168` | `static int css_text_emit(void *ctx, const char *s, size_t n)` |
| `css_text_put` | function | `src/tab_child_js.c:151` | `static int css_text_put(css_text *t, const char *s, size_t n)` |
| `css_text_wrap` | function | `src/tab_child_js.c:204` | `static int css_text_wrap(css_text *t, const ci_import *cond)` |
| `does` | function | `src/tab_child_js.c:516` | `* native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */ (void)jc_install(cs->js, net);` |
| `libraries` | function | `src/tab_child_js.c:540` | `* load heavier libraries (jQuery, Bootstrap, etc.) that need more time. * Untrusted hosts get the default budget...` |
| `once` | function | `src/tab_child_js.c:863` | `* ensures the preserved view gets the video only once (initial load). */ inject_video_into_view(cs, &view);` |
| `page` | function | `src/tab_child_js.c:815` | `* threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */ js_set_time_budget(cs->js...` |
| `sheet_expand` | function | `src/tab_child_js.c:233` | `static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,        ...` |
| `sheets` | function | `src/tab_child_js.c:300` | `* sheets (their own text is read from the DOM by page_view). Every failure is  * fail-open for th...` |
| `swap` | function | `src/tab_child_js.c:872` | `* display:none hiding an element via class swap (CSS, not      * DOM removal). */     if (ok && v...` |
| `tab_mod_fetch` | function | `src/tab_child_js.c:59` | `static char *tab_mod_fetch(void *host, const char *url, size_t *len)` |
| `tab_mod_resolve` | function | `src/tab_child_js.c:29` | `static int tab_mod_resolve(void *host, const char *base, const char *spec,                       ...` |
| `tab_url_resolve` | function | `src/tab_child_js.c:20` | `static int tab_url_resolve(void *ctx, const char *base, const char *ref,                         ...` |
| `tab_write_full` | function | `src/tab_child_js.c:893` | `&& tab_write_full(wfd, &xl, sizeof xl) == 0 && (xl == 0 \|\| tab_write_full(wfd, text, xl) == 0) && write_view(wfd...` |
| `write_history` | function | `src/tab_child_js.c:81` | `int write_history(int wfd, child_state *cs)` |
| `write_scroll` | function | `src/tab_child_js.c:112` | `int write_scroll(int wfd, child_state *cs)` |
| `FREEDOM_TAB_INTERNAL_H` | macro | `src/tab_internal.h:7` | `#define FREEDOM_TAB_INTERNAL_H` |
| `PV_MAX_CONTAINERS_WIRE` | macro | `src/tab_internal.h:105` | `#define PV_MAX_CONTAINERS_WIRE` |
| `TAB_ASYNC_THREADS` | macro | `src/tab_internal.h:154` | `#define TAB_ASYNC_THREADS` |
| `TAB_CANCEL_POLL_MS` | macro | `src/tab_internal.h:345` | `#define TAB_CANCEL_POLL_MS` |
| `TAB_CQ_REDERIVE_MAX` | macro | `src/tab_internal.h:235` | `#define TAB_CQ_REDERIVE_MAX` |
| `TAB_FRAME_OPENER_BIT` | macro | `src/tab_internal.h:133` | `#define TAB_FRAME_OPENER_BIT` |
| `TAB_IOBUF_BYTES` | macro | `src/tab_internal.h:62` | `#define TAB_IOBUF_BYTES` |
| `TAB_MAX_ASYNC_PENDING` | macro | `src/tab_internal.h:152` | `#define TAB_MAX_ASYNC_PENDING` |

Next: [SYMBOLS_p16.md](SYMBOLS_p16.md)
