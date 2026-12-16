/* wire_identity: Firefox 153's ClientHello and HTTP/2 shape (spec/wire_identity.md). */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>
#include "wire_identity.h"

static wid_h2_hdr H(const char *n, const char *v) {
    wid_h2_hdr h = { (const uint8_t *)n, (const uint8_t *)v, strlen(n), strlen(v), 0 };
    return h;
}

static void assert_name(const wid_h2_hdr *h, const char *n) {
    assert_int_equal(h->namelen, strlen(n));
    assert_memory_equal(h->name, n, h->namelen);
}

static void test_settings(void **st) {
    (void)st;
    wid_h2_setting s[8];
    assert_int_equal(wid_h2_settings(s, 8), 4);
    assert_int_equal(s[0].id, 1); assert_int_equal(s[0].value, 65536);
    assert_int_equal(s[1].id, 2); assert_int_equal(s[1].value, 0);
    assert_int_equal(s[2].id, 4); assert_int_equal(s[2].value, 131072);
    assert_int_equal(s[3].id, 5); assert_int_equal(s[3].value, 16384);
    assert_int_equal(wid_h2_settings(s, 3), 0);
    assert_int_equal(wid_h2_settings(NULL, 8), 0);
    assert_int_equal(WID_H2_CONN_WINDOW - 65535, 12517377);
}

static void test_rank(void **st) {
    (void)st;
    assert_int_equal(wid_h2_rank((const uint8_t *)":path", 5), WID_RANK_PATH);
    assert_int_equal(wid_h2_rank((const uint8_t *)"accept", 6), WID_RANK_ACCEPT);
    assert_int_equal(wid_h2_rank((const uint8_t *)"accepted", 8), WID_RANK_OTHER);
    assert_int_equal(wid_h2_rank((const uint8_t *)"accep", 5), WID_RANK_OTHER);
    assert_int_equal(wid_h2_rank((const uint8_t *)"te", 2), WID_RANK_TE);
    assert_int_equal(wid_h2_rank(NULL, 3), WID_RANK_OTHER);
}

/* The Dado-Cuando-Entonces of spec section 6, then a full navigation and a POST. */
static void test_order(void **st) {
    (void)st;
    wid_h2_hdr in[] = { H(":method", "GET"), H(":scheme", "https"), H(":authority", "a.test"),
                        H(":path", "/"), H("user-agent", "UA"), H("accept-encoding", "gzip"),
                        H("accept", "*/*"), H("x-a", "1") };
    wid_h2_hdr out[20];
    size_t n = wid_h2_order(in, 8, out, 16);
    const char *want[] = { ":method", ":path", ":authority", ":scheme", "user-agent", "accept",
                           "accept-encoding", "x-a", "te" };
    assert_int_equal(n, 9);
    for (size_t i = 0; i < n; ++i) assert_name(&out[i], want[i]);
    assert_int_equal(out[8].valuelen, 8);
    assert_memory_equal(out[8].value, "trailers", 8);
    assert_ptr_equal(out[7].value, in[7].value);           /* pointers, not copies */

    wid_h2_hdr post[] = { H(":method", "POST"), H(":path", "/p"), H(":scheme", "https"),
                          H(":authority", "a.test"), H("priority", "u=1"), H("cookie", "c=1"),
                          H("sec-fetch-site", "same-origin"), H("referer", "https://a.test/"),
                          H("origin", "https://a.test"), H("x-b", "2"), H("content-type", "t"),
                          H("te", "gzip"), H("x-c", "3"), H("sec-fetch-mode", "cors"),
                          H("sec-fetch-dest", "empty"), H("accept-language", "en-US"),
                          H("user-agent", "UA") };
    const char *pwant[] = { ":method", ":path", ":authority", ":scheme", "user-agent",
                            "accept-language", "content-type", "x-b", "x-c", "origin", "referer",
                            "cookie", "sec-fetch-dest", "sec-fetch-mode", "sec-fetch-site",
                            "priority", "te" };
    n = wid_h2_order(post, 17, out, 20);
    assert_int_equal(n, 17);                               /* the incoming te is replaced */
    for (size_t i = 0; i < n; ++i) assert_name(&out[i], pwant[i]);
    assert_memory_equal(out[16].value, "trailers", 8);
}

static void test_order_bounds(void **st) {
    (void)st;
    wid_h2_hdr in[2] = { H(":method", "GET"), H(":path", "/") };
    wid_h2_hdr out[4];
    assert_int_equal(wid_h2_order(in, 2, out, 2), 0);      /* no room for te */
    assert_int_equal(wid_h2_order(in, 2, out, 3), 3);
    assert_int_equal(wid_h2_order(NULL, 2, out, 4), 0);
    assert_int_equal(wid_h2_order(in, 2, NULL, 4), 0);
    assert_int_equal(wid_h2_order(in, WID_H2_MAX_HDRS + 1, out, (size_t)-1), 0);
    assert_int_equal(wid_h2_order(in, (size_t)-1, out, (size_t)-1), 0);
    assert_int_equal(wid_h2_order(NULL, 0, out, 1), 1);    /* te alone */
}

static void test_rsl(void **st) {
    (void)st;
    unsigned f = 7;
    const uint8_t ok[2] = { 0x40, 0x01 }, small[2] = { 0x02, 0x00 }, min[2] = { 0x02, 0x01 };
    const uint8_t big[2] = { 0x40, 0x02 };
    assert_int_equal(wid_rsl_parse(ok, 2, &f), 1);
    assert_int_equal(f, 16384);
    assert_int_equal(wid_rsl_parse(min, 2, &f), 1);
    assert_int_equal(f, 512);
    f = 7;
    assert_int_equal(wid_rsl_parse(small, 2, &f), 0);
    assert_int_equal(wid_rsl_parse(big, 2, &f), 0);
    assert_int_equal(wid_rsl_parse(ok, 1, &f), 0);
    assert_int_equal(wid_rsl_parse(ok, 3, &f), 0);
    assert_int_equal(wid_rsl_parse(NULL, 2, &f), 0);
    assert_int_equal(wid_rsl_parse(ok, 2, NULL), 0);
    assert_int_equal(f, 7);
}

static void test_ech(void **st) {
    (void)st;
    uint8_t rnd[WID_ECH_RANDOM], out[WID_ECH_LEN + 4];
    for (size_t i = 0; i < sizeof rnd; ++i) rnd[i] = (uint8_t)(i * 7u + 1u);
    assert_int_equal(wid_ech_grease(rnd, sizeof rnd, out, sizeof out), WID_ECH_LEN);
    const uint8_t head[] = { 0x00, 0x00, 0x01, 0x00, 0x01 };
    assert_memory_equal(out, head, sizeof head);           /* outer, HKDF-SHA256, AES-128-GCM */
    assert_int_equal(out[5], rnd[0]);                      /* config_id */
    assert_int_equal(out[6], 0); assert_int_equal(out[7], WID_ECH_ENC);
    assert_memory_equal(out + 8, rnd + 1, WID_ECH_ENC);
    size_t p = 8 + WID_ECH_ENC;
    assert_int_equal((out[p] << 8) | out[p + 1], WID_ECH_PAYLOAD);
    assert_memory_equal(out + p + 2, rnd + 1 + WID_ECH_ENC, WID_ECH_PAYLOAD);
    assert_int_equal(wid_ech_grease(rnd, sizeof rnd - 1, out, sizeof out), 0);
    assert_int_equal(wid_ech_grease(rnd, sizeof rnd, out, WID_ECH_LEN - 1), 0);
    assert_int_equal(wid_ech_grease(NULL, sizeof rnd, out, sizeof out), 0);
    assert_int_equal(wid_ech_grease(rnd, sizeof rnd, NULL, sizeof out), 0);
}

static void test_profile(void **st) {
    (void)st;
    /* The PQ hybrid leads and carries a key share: imitating Firefox costs no PQ. */
    assert_int_equal(strncmp(WID_GROUPS, "*X25519MLKEM768:", 16), 0);
    assert_null(strstr(WID_SIGALGS, "mldsa"));
    assert_int_equal(wid_dc_body[0], 0);
    assert_int_equal(wid_dc_body[1], WID_DC_LEN - 2);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_settings), cmocka_unit_test(test_rank), cmocka_unit_test(test_order),
        cmocka_unit_test(test_order_bounds), cmocka_unit_test(test_rsl), cmocka_unit_test(test_ech),
        cmocka_unit_test(test_profile),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
