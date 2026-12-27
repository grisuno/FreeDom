# Subsystem: tests (page 2 of 15)
Previous: [KB_tests.md](KB_tests.md)

## tests/test_canvas_text.c
- Doc: test_canvas_text -- outlines for canvas text (spec/canvas_text.md).
- Layer: testing
- Language: c
- Symbols:
  - `lay` (function, line 14) `static int lay(const char *fam, const char *s, double px, int bold, double ls, cvt_metrics *m, fl...`
  - `test_metrics` (function, line 20) `static void test_metrics(void **state)`
  - `test_edges` (function, line 40) `static void test_edges(void **state)`
  - `test_many_fallbacks` (function, line 57) `static void test_many_fallbacks(void **state)`
  - `test_bidi` (function, line 73) `static void test_bidi(void **state)`
  - `test_check` (function, line 88) `static void test_check(void **state)`
  - `main` (function, line 101) `int main(void)`
- Depends on: `include/canvas_text.h`

## tests/test_cert_log.c
- Doc: cert_log: receipts of public logs, their signatures and Firefox's policy (spec/cert_log.md).
- Layer: testing
- Language: c
- Symbols:
  - `ident` (struct, line 17)
  - `make_ident` (function, line 27) `static ident make_ident(const char *cn, const ident *issuer, long days)`
  - `setup` (function, line 43) `static int setup(void **st)`
  - `teardown` (function, line 61) `static int teardown(void **st)`
  - `receipt` (function, line 69) `static SCT *receipt(int log, X509 *leaf, const ident *issuer, int embedded, long age_s, int leaf_...`
  - `embed` (function, line 73) `static void embed(X509 *leaf, const ident *issuer, STACK_OF(SCT) *l)`
  - `test_embedded_receipts_of_a_real_shape` (function, line 75) `static void test_embedded_receipts_of_a_real_shape(void **st)`
  - `test_receipts_of_the_connection` (function, line 97) `static void test_receipts_of_the_connection(void **st)`
  - `test_receipts_that_do_not_count` (function, line 118) `static void test_receipts_that_do_not_count(void **st)`
  - `test_policy` (function, line 147) `static void test_policy(void **st)`
  - `test_compiled_list` (function, line 175) `static void test_compiled_list(void **st)`
  - `test_days_left` (function, line 194) `static void test_days_left(void **state)`
  - `main` (function, line 205) `int main(void)`
  - `DAY` (macro, line 14) `#define DAY`
  - `NLOGS` (macro, line 15) `#define NLOGS`
  - `P` (macro, line 152) `#define P(life, ...)`
- Depends on: `tests/ct_fixture.h`

## tests/test_cert_status.c
- Doc: cert_status: stapled OCSP responses, judged alone and inside a real handshake (spec/cert_status.md).
- Layer: testing
- Language: c
- Symbols:
  - `ident` (struct, line 20)
  - `served` (struct, line 168)
  - `make_ident` (function, line 25) `static ident make_ident(const char *cn, long serial, const ident *issuer, int is_ca, int must)`
  - `free_ident` (function, line 54) `static void free_ident(ident *id)`
  - `setup` (function, line 56) `static int setup(void **st)`
  - `teardown` (function, line 69) `static int teardown(void **st)`
  - `staple` (function, line 78) `static unsigned char *staple(const ident *about, const ident *signer, int status, long from,
    ...`
  - `judge` (function, line 96) `static cst_verdict judge(const ident *of, const unsigned char *der, size_t n)`
  - `judge_new` (function, line 105) `static cst_verdict judge_new(const ident *about, const ident *signer, int status, long from, long...`
  - `test_judges_signed_answers` (function, line 113) `static void test_judges_signed_answers(void **st)`
  - `test_revocation_does_not_expire_but_good_does` (function, line 120) `static void test_revocation_does_not_expire_but_good_does(void **st)`
  - `test_foreign_or_unsigned_answers_say_nothing` (function, line 128) `static void test_foreign_or_unsigned_answers_say_nothing(void **st)`
  - `test_garbage` (function, line 137) `static void test_garbage(void **st)`
  - `test_policy` (function, line 153) `static void test_policy(void **st)`
  - `serve_staple` (function, line 170) `static int serve_staple(SSL *ssl, void *arg)`
  - `shake` (function, line 179) `static int shake(const ident *srv, served *s, int version, cst_refusal *refused, SSL_CTX *sctx,
 ...`
  - `handshakes` (function, line 219) `static void handshakes(int version)`
  - `test_handshake_tls13` (function, line 237) `static void test_handshake_tls13(void **st)`
  - `test_handshake_tls12` (function, line 238) `static void test_handshake_tls12(void **st)`
  - `test_resumption_is_not_judged_again` (function, line 241) `static void test_resumption_is_not_judged_again(void **st)`
  - `test_unpublished_certificate` (function, line 263) `static void test_unpublished_certificate(void **st)`
  - `test_receipts_survive_a_staple` (function, line 290) `static void test_receipts_survive_a_staple(void **st)`
  - `main` (function, line 325) `int main(void)`
  - `DAY` (macro, line 18) `#define DAY`
- Depends on: `include/cert_status.h`, `tests/ct_fixture.h`

## tests/test_chrome_layout.c
- Doc: Suite for chrome_layout (spec/chrome_layout.md).
- Layer: testing
- Language: c
- Symbols:
  - `overlaps` (function, line 11) `static int overlaps(chl_rect a, chl_rect b)`
  - `cx` (function, line 16) `static double cx(chl_rect r)`
  - `cy` (function, line 17) `static double cy(chl_rect r)`
  - `test_rejects_bad_input` (function, line 19) `static void test_rejects_bad_input(void **state)`
  - `test_csd_single_tab` (function, line 31) `static void test_csd_single_tab(void **state)`
  - `test_ssd_has_no_window_buttons` (function, line 48) `static void test_ssd_has_no_window_buttons(void **state)`
  - `test_many_tabs_keep_minimum_and_drag` (function, line 58) `static void test_many_tabs_keep_minimum_and_drag(void **state)`
  - `test_close_buttons` (function, line 78) `static void test_close_buttons(void **state)`
  - `test_toolbar_hits` (function, line 100) `static void test_toolbar_hits(void **state)`
  - `test_bookmark_star` (function, line 126) `static void test_bookmark_star(void **state)`
  - `test_tab_fallback_title` (function, line 149) `static void test_tab_fallback_title(void **state)`
  - `test_tiny_and_hostile_widths` (function, line 170) `static void test_tiny_and_hostile_widths(void **state)`
  - `test_identity_table` (function, line 189) `static void test_identity_table(void **state)`
  - `test_identity_labels` (function, line 219) `static void test_identity_labels(void **state)`
  - `test_findbar` (function, line 229) `static void test_findbar(void **state)`
  - `test_hidden_tab_indicators` (function, line 270) `static void test_hidden_tab_indicators(void **state)`
  - `test_tab_drop_index` (function, line 308) `static void test_tab_drop_index(void **state)`
  - `test_tab_for_digit` (function, line 329) `static void test_tab_for_digit(void **state)`
  - `test_move_index` (function, line 342) `static void test_move_index(void **state)`
  - `test_action_buttons` (function, line 360) `static void test_action_buttons(void **state)`
  - `test_offer_chip` (function, line 389) `static void test_offer_chip(void **state)`
  - `main` (function, line 406) `int main(void)`
- Depends on: `include/chrome_layout.h`

## tests/test_clip_shape.c
- Doc: clip_shape (spec/clip_shape.md).
- Layer: testing
- Language: c
- Symbols:
  - `in` (function, line 12) `static int in(const char *t, double w, double h, double x, double y)`
  - `parses` (function, line 13) `static int parses(const char *t)`
  - `test_polygon` (function, line 15) `static void test_polygon(void **st)`
  - `test_fill_rule` (function, line 25) `static void test_fill_rule(void **st)`
  - `test_circle_and_ellipse` (function, line 35) `static void test_circle_and_ellipse(void **st)`
  - `test_inset` (function, line 50) `static void test_inset(void **st)`
  - `test_rejects` (function, line 72) `static void test_rejects(void **st)`
  - `test_bounds` (function, line 86) `static void test_bounds(void **st)`
  - `main` (function, line 95) `int main(void)`
- Depends on: `include/clip_shape.h`

## tests/test_compositor.c
- Doc: test_sort_matches_zindex_only_ordering: The positioned subset the painter already orders by...
- Layer: testing
- Language: c
- Symbols:
  - `test_sc_opacity` (function, line 27) `static void test_sc_opacity(void **state)`
  - `test_sc_mix_blend` (function, line 36) `static void test_sc_mix_blend(void **state)`
  - `test_sc_isolation` (function, line 44) `static void test_sc_isolation(void **state)`
  - `test_sc_transform` (function, line 52) `static void test_sc_transform(void **state)`
  - `test_sc_positioned_z` (function, line 59) `static void test_sc_positioned_z(void **state)`
  - `test_sc_fixed_sticky_always` (function, line 71) `static void test_sc_fixed_sticky_always(void **state)`
  - `test_sc_static_none` (function, line 78) `static void test_sc_static_none(void **state)`
  - `test_layer_negative_z` (function, line 87) `static void test_layer_negative_z(void **state)`
  - `test_layer_positive_z` (function, line 94) `static void test_layer_positive_z(void **state)`
  - `test_layer_zero_z_context` (function, line 101) `static void test_layer_zero_z_context(void **state)`
  - `test_layer_zero_z_positioned_auto` (function, line 110) `static void test_layer_zero_z_positioned_auto(void **state)`
  - `test_layer_float` (function, line 117) `static void test_layer_float(void **state)`
  - `test_layer_inline_and_block` (function, line 124) `static void test_layer_inline_and_block(void **state)`
  - `mk` (function, line 134) `static cx_item mk(cx_layer layer, int z, int z_auto, size_t doc, size_t ref)`
  - `test_compare_layer_then_z_then_doc` (function, line 140) `static void test_compare_layer_then_z_then_doc(void **state)`
  - `test_sort_full_paint_order` (function, line 161) `static void test_sort_full_paint_order(void **state)`
  - `test_sort_z_within_layer` (function, line 178) `static void test_sort_z_within_layer(void **state)`
  - `test_sort_stability` (function, line 194) `static void test_sort_stability(void **state)`
  - `test_sort_noop_guards` (function, line 208) `static void test_sort_noop_guards(void **state)`
  - `test_sort_matches_zindex_only_ordering` (function, line 219) `static void test_sort_matches_zindex_only_ordering(void **state)`
  - `test_ink_reach` (function, line 233) `static void test_ink_reach(void **state)`
  - `test_span_visible` (function, line 252) `static void test_span_visible(void **state)`
  - `test_sort_large_matches_insertion` (function, line 267) `static void test_sort_large_matches_insertion(void **state)`
  - `main` (function, line 297) `int main(void)`
- Depends on: `include/compositor.h`, `include/css.h`

## tests/test_cookie.c
- Layer: testing
- Language: c
- Symbols:
  - `line_of` (function, line 13) `static const char *line_of(const char *set, const char *host, const char *path)`
  - `test_script_writes` (function, line 20) `static void test_script_writes(void **state)`
  - `test_script_refusals` (function, line 32) `static void test_script_refusals(void **state)`
  - `test_long_values` (function, line 46) `static void test_long_values(void **state)`
  - `test_dates` (function, line 60) `static void test_dates(void **state)`
  - `test_matching` (function, line 75) `static void test_matching(void **state)`
  - `test_http_only_is_not_a_scripts` (function, line 94) `static void test_http_only_is_not_a_scripts(void **state)`
  - `test_document` (function, line 104) `static void test_document(void **state)`
  - `test_clear_site_data` (function, line 119) `static void test_clear_site_data(void **state)`
  - `main` (function, line 129) `int main(void)`
  - `NOW` (macro, line 11) `#define NOW`
  - `D` (macro, line 62) `#define D(s)`
- Depends on: `include/cookie.h`

## tests/test_csp.c
- Doc: Contract: spec/csp.md.
- Layer: testing
- Language: c
- Symbols:
  - `ok` (function, line 11) `static int ok(const char *s)`
  - `test_directive_choice` (function, line 13) `static void test_directive_choice(void **state)`
  - `test_what_cancels_unsafe_inline` (function, line 28) `static void test_what_cancels_unsafe_inline(void **state)`
  - `test_every_policy_must_admit` (function, line 36) `static void test_every_policy_must_admit(void **state)`
  - `test_headers` (function, line 42) `static void test_headers(void **state)`
  - `main` (function, line 52) `int main(void)`
- Depends on: `include/csp.h`

## tests/test_csp_match.c
- Doc: Contract: spec/csp.md, "Qué se carga y qué corre".
- Layer: testing
- Language: c
- Symbols:
  - `url` (function, line 14) `static int url(const char *l, cspm_kind k, const char *u)`
  - `test_no_policy_admits` (function, line 16) `static void test_no_policy_admits(void **state)`
  - `test_fallback_chain` (function, line 25) `static void test_fallback_chain(void **state)`
  - `test_sources` (function, line 38) `static void test_sources(void **state)`
  - `test_nonce_and_strict_dynamic` (function, line 71) `static void test_nonce_and_strict_dynamic(void **state)`
  - `test_worker_strict_dynamic` (function, line 83) `static void test_worker_strict_dynamic(void **state)`
  - `test_inline` (function, line 96) `static void test_inline(void **state)`
  - `test_eval` (function, line 118) `static void test_eval(void **state)`
  - `test_headers` (function, line 128) `static void test_headers(void **state)`
  - `test_style_attribute` (function, line 153) `static void test_style_attribute(void **state)`
  - `main` (function, line 165) `int main(void)`
  - `PAGE` (macro, line 12) `#define PAGE`
  - `S` (macro, line 40) `#define S(src, u)`
  - `I` (macro, line 99) `#define I(p, w)`
  - `A` (macro, line 155) `#define A(l)`
- Depends on: `include/csp_match.h`

## tests/test_csp_request.c
- Doc: Contract: spec/csp.md, "Lo que la política aplica".
- Layer: testing
- Language: c
- Symbols:
  - `ok` (function, line 12) `static int ok(const char *csp, rqm_dest d, const char *nonce, int inserted, const char *url, int ...`
  - `test_each_destination_has_its_directive` (function, line 20) `static void test_each_destination_has_its_directive(void **state)`
  - `test_a_redirect` (function, line 40) `static void test_a_redirect(void **state)`
  - `test_self_is_the_page_of_the_policy` (function, line 54) `static void test_self_is_the_page_of_the_policy(void **state)`
  - `main` (function, line 63) `int main(void)`
  - `SELF` (macro, line 17) `#define SELF`
  - `OTHER` (macro, line 18) `#define OTHER`
- Depends on: `include/csp_request.h`


Next: [KB_tests_p3.md](KB_tests_p3.md)
