/*
 * TDD suite for secure_fetch (Hito 1).
 *
 * RED state: there is no src/secure_fetch.c yet, so this links and fails on
 * purpose. Implementing the module to satisfy these assertions is the next step.
 *
 * Build: make test   (requires libcmocka-dev)
 * ASan:  make asan
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <cmocka.h>

#include "secure_fetch.h"

#include <pthread.h>
#include <poll.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <openssl/ssl.h>
#include <openssl/evp.h>
#include <openssl/x509.h>

/* --- sf_config_default --- */

static void test_config_default_is_secure(void **state) {
    (void)state;
    sf_config c = sf_config_default();
    assert_int_equal(c.policy, SF_POLICY_PQ_HYBRID_KE);
    assert_int_equal((int)c.timeout_ms, (int)SF_DEFAULT_TIMEOUT_MS);
    assert_int_equal((unsigned long)c.max_body_bytes, (unsigned long)SF_DEFAULT_MAX_BODY);
    assert_non_null(c.kex_groups);
    assert_string_equal(c.kex_groups, SF_DEFAULT_KEX_GROUPS);
    assert_null(c.user_agent); /* NULL => resolved to the default at request time */
}

/* Some servers (justpaste.it, 2026 Let's Encrypt P-384 chain) accept only secp384r1: without it
 * in the offer the handshake dies with an opaque alert instead of reaching the policy check. */
static void test_default_groups_offer_p384(void **state) {
    (void)state;
    assert_non_null(strstr(SF_DEFAULT_KEX_GROUPS, "secp384r1"));
    assert_int_equal(strncmp(SF_DEFAULT_KEX_GROUPS, "X25519MLKEM768", 14), 0);
}

static void test_config_blend_fields_default_null(void **state) {
    (void)state;
    sf_config c = sf_config_default();
    assert_null(c.referrer_url);
    assert_int_equal(c.dest, RQM_DOCUMENT);
    assert_null(c.nav_from);
    assert_int_equal(c.share_referrer, 0);
    assert_null(c.progress_ctx);
    assert_null(c.progress_cb);
    assert_null(c.cancel_ctx);
    assert_null(c.cancel_cb);
    assert_null(c.phase_cb);
    assert_null(c.phase_ctx);
}

/* --- sf_user_agent_or_default --- */

static void test_user_agent_default_when_unset(void **state) {
    (void)state;
    assert_string_equal(sf_user_agent_or_default(NULL), SF_DEFAULT_USER_AGENT);
    assert_string_equal(sf_user_agent_or_default(""), SF_DEFAULT_USER_AGENT);
}

static void test_user_agent_uses_override(void **state) {
    (void)state;
    const char *ua = "Mozilla/5.0 (X11; Linux x86_64; rv:153.0) Gecko/20100101 Firefox/153.0";
    assert_string_equal(sf_user_agent_or_default(ua), ua);
}

/* A header value that could split the request (CR/LF/control) is never sent: both resolvers
 * fall back to the normalized default (fail-closed), whoever built the string. */
static void test_header_resolvers_refuse_injection(void **state) {
    (void)state;
    assert_string_equal(sf_user_agent_or_default("evil\r\nX-Injected: 1"), SF_DEFAULT_USER_AGENT);
    assert_string_equal(sf_user_agent_or_default("bad\x01ua"), SF_DEFAULT_USER_AGENT);
    assert_string_equal(sf_accept_language_or_default(NULL), FP_ACCEPT_LANGUAGE_HEADER);
    assert_string_equal(sf_accept_language_or_default(""), FP_ACCEPT_LANGUAGE_HEADER);
    assert_string_equal(sf_accept_language_or_default("es-AR,es;q=0.9"), "es-AR,es;q=0.9");
    assert_string_equal(sf_accept_language_or_default("es\r\nX: 1"), FP_ACCEPT_LANGUAGE_HEADER);
    assert_null(sf_config_default().accept_language);
}

/* --- sf_validate_url --- */

static void test_url_rejects_null(void **state) {
    (void)state;
    assert_int_equal(sf_validate_url(NULL), SF_ERR_INVALID_URL);
}

static void test_url_rejects_plain_http(void **state) {
    (void)state;
    assert_int_equal(sf_validate_url("http://example.com"), SF_ERR_INVALID_URL);
}

static void test_url_rejects_dangerous_schemes(void **state) {
    (void)state;
    assert_int_equal(sf_validate_url("file:///etc/passwd"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_validate_url("javascript:alert(1)"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_validate_url("data:text/html,<b>x"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_validate_url("ftp://example.com"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_validate_url("example.com"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_validate_url("https://"), SF_ERR_INVALID_URL);
}

static void test_url_accepts_https(void **state) {
    (void)state;
    assert_int_equal(sf_validate_url("https://example.com/path"), SF_OK);
    assert_int_equal(sf_validate_url("HTTPS://EXAMPLE.COM"), SF_OK);
}

/* --- sf_check_tls_version --- (requirement (a)) */

static void test_tls_rejects_12(void **state) {
    (void)state;
    assert_int_equal(sf_check_tls_version("TLSv1.2"), SF_ERR_TLS_VERSION);
}

static void test_tls_rejects_older_and_garbage(void **state) {
    (void)state;
    assert_int_equal(sf_check_tls_version("TLSv1.1"), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_check_tls_version("TLSv1"), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_check_tls_version("SSLv3"), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_check_tls_version(NULL), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_check_tls_version("nonsense"), SF_ERR_TLS_VERSION);
}

static void test_tls_accepts_13(void **state) {
    (void)state;
    assert_int_equal(sf_check_tls_version("TLSv1.3"), SF_OK);
}

/* --- sf_check_group_is_pq --- */

static void test_group_rejects_classical(void **state) {
    (void)state;
    assert_int_equal(sf_check_group_is_pq("x25519"), SF_ERR_KEM_NOT_PQ);
    assert_int_equal(sf_check_group_is_pq("secp256r1"), SF_ERR_KEM_NOT_PQ);
    assert_int_equal(sf_check_group_is_pq(NULL), SF_ERR_KEM_NOT_PQ);
}

static void test_group_rejects_pure_pq(void **state) {
    (void)state;
    /* Pure PQ has no classical fallback: rejected by design. */
    assert_int_equal(sf_check_group_is_pq("MLKEM768"), SF_ERR_KEM_NOT_PQ);
    assert_int_equal(sf_check_group_is_pq("MLKEM1024"), SF_ERR_KEM_NOT_PQ);
}

static void test_group_accepts_hybrid(void **state) {
    (void)state;
    assert_int_equal(sf_check_group_is_pq("X25519MLKEM768"), SF_OK);
    assert_int_equal(sf_check_group_is_pq("SecP256r1MLKEM768"), SF_OK);
    assert_int_equal(sf_check_group_is_pq("X448MLKEM1024"), SF_OK);
}

/* --- sf_check_chain_policy --- (requirement (b)) */

static void test_chain_strict_rejects_classical(void **state) {
    (void)state;
    sf_chain_info classical = {
        .leaf_sig_alg = "ecdsa-with-SHA256", .rsa_bits = 0, .uses_sha1 = 0, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&classical, SF_POLICY_STRICT_PQ),
                     SF_ERR_CERT_NOT_PQ);
}

static void test_chain_strict_accepts_pq(void **state) {
    (void)state;
    sf_chain_info pq = {
        .leaf_sig_alg = "ML-DSA-65", .rsa_bits = 0, .uses_sha1 = 0, .has_pq_sig = 1
    };
    assert_int_equal(sf_check_chain_policy(&pq, SF_POLICY_STRICT_PQ), SF_OK);
}

static void test_chain_hybrid_allows_classical(void **state) {
    (void)state;
    sf_chain_info classical = {
        .leaf_sig_alg = "rsaEncryption", .rsa_bits = 4096, .uses_sha1 = 0, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&classical, SF_POLICY_PQ_HYBRID_KE), SF_OK);
}

static void test_chain_rejects_sha1_in_any_policy(void **state) {
    (void)state;
    sf_chain_info sha1 = {
        .leaf_sig_alg = "sha1WithRSAEncryption", .rsa_bits = 4096, .uses_sha1 = 1, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&sha1, SF_POLICY_PQ_HYBRID_KE), SF_ERR_WEAK_ALGO);
    assert_int_equal(sf_check_chain_policy(&sha1, SF_POLICY_STRICT_PQ), SF_ERR_WEAK_ALGO);
}

static void test_chain_permissive_allows_weak_certs(void **state) {
    (void)state;
    sf_chain_info weak = {
        .leaf_sig_alg = "rsaEncryption", .rsa_bits = 2048, .uses_sha1 = 0, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&weak, SF_POLICY_PERMISSIVE), SF_OK);

    sf_chain_info sha1 = {
        .leaf_sig_alg = "sha1WithRSAEncryption", .rsa_bits = 4096, .uses_sha1 = 1, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&sha1, SF_POLICY_PERMISSIVE), SF_OK);
}

static void test_chain_rejects_weak_rsa(void **state) {
    (void)state;
    sf_chain_info weak = {
        .leaf_sig_alg = "rsaEncryption", .rsa_bits = 2048, .uses_sha1 = 0, .has_pq_sig = 0
    };
    assert_int_equal(sf_check_chain_policy(&weak, SF_POLICY_PQ_HYBRID_KE), SF_ERR_WEAK_ALGO);
}

static void test_chain_rejects_null(void **state) {
    (void)state;
    assert_int_equal(sf_check_chain_policy(NULL, SF_POLICY_PQ_HYBRID_KE), SF_ERR_NULL_ARG);
}

/* --- sf_enforce_policy --- (the orchestration glue, fail-closed) */

static const sf_chain_info OK_CLASSICAL = {
    .leaf_sig_alg = "ecdsa-with-SHA256", .rsa_bits = 0, .uses_sha1 = 0, .has_pq_sig = 0
};
static const sf_chain_info OK_PQ = {
    .leaf_sig_alg = "ML-DSA-65", .rsa_bits = 0, .uses_sha1 = 0, .has_pq_sig = 1
};

static void test_enforce_all_good_hybrid(void **state) {
    (void)state;
    assert_int_equal(sf_enforce_policy("TLSv1.3", "X25519MLKEM768", &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_OK);
}

static void test_enforce_checks_version_first(void **state) {
    (void)state;
    /* Bad version short-circuits even with a good group and chain. */
    assert_int_equal(sf_enforce_policy("TLSv1.2", "X25519MLKEM768", &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_enforce_policy(NULL, "X25519MLKEM768", &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_TLS_VERSION);
}

static void test_enforce_checks_group_after_version(void **state) {
    (void)state;
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_KEM_NOT_PQ);
    assert_int_equal(sf_enforce_policy("TLSv1.3", NULL, &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_KEM_NOT_PQ);
}

static void test_enforce_fails_closed_on_null_chain(void **state) {
    (void)state;
    /* Version and group good but chain could not be inspected => refuse. */
    assert_int_equal(sf_enforce_policy("TLSv1.3", "X25519MLKEM768", NULL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_INTERNAL);
}

static void test_enforce_strict_requires_pq_chain(void **state) {
    (void)state;
    assert_int_equal(sf_enforce_policy("TLSv1.3", "X25519MLKEM768", &OK_CLASSICAL,
                                       SF_POLICY_STRICT_PQ), SF_ERR_CERT_NOT_PQ);
    assert_int_equal(sf_enforce_policy("TLSv1.3", "X25519MLKEM768", &OK_PQ,
                                       SF_POLICY_STRICT_PQ), SF_OK);
}

/* A weak chain: SHA-1 signature (forbidden in every non-permissive policy). */
static const sf_chain_info WEAK_SHA1 = {
    .leaf_sig_alg = "sha1WithRSAEncryption", .rsa_bits = 4096, .uses_sha1 = 1, .has_pq_sig = 0
};

static void test_enforce_allow_classical_ke(void **state) {
    (void)state;
    /* The navigability fallback accepts a classical KE that strict mode rejects... */
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_PQ_HYBRID_KE), SF_ERR_KEM_NOT_PQ);
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOW_CLASSICAL_KE), SF_OK);
    /* ...but it still enforces TLS 1.3, a non-NULL chain, and the cert checks. */
    assert_int_equal(sf_enforce_policy("TLSv1.2", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOW_CLASSICAL_KE), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", NULL,
                                       SF_POLICY_ALLOW_CLASSICAL_KE), SF_ERR_INTERNAL);
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", &WEAK_SHA1,
                                       SF_POLICY_ALLOW_CLASSICAL_KE), SF_ERR_WEAK_ALGO);
}

/* The allowlist override: the user's sovereign per-host escape hatch for sites below
 * Freedom's elevated standard. Tolerates TLS 1.2, a classical KE, and weak-but-valid
 * leaf primitives; still authenticates the chain (non-NULL) and refuses below 1.2. */
static void test_enforce_allowlisted_insecure(void **state) {
    (void)state;
    /* A TLS 1.2, classical-KE host with a fine cert (e.g. Hacker News) now passes... */
    assert_int_equal(sf_enforce_policy("TLSv1.2", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_OK);
    /* ...as does plain TLS 1.3, and a weak/SHA-1 leaf (override = permissive chain). */
    assert_int_equal(sf_enforce_policy("TLSv1.3", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_OK);
    assert_int_equal(sf_enforce_policy("TLSv1.2", "x25519", &WEAK_SHA1,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_OK);
    /* But authenticity is never waived: a non-inspectable chain still fails closed,
     * and anything below TLS 1.2 is still refused. */
    assert_int_equal(sf_enforce_policy("TLSv1.2", "x25519", NULL,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_ERR_INTERNAL);
    assert_int_equal(sf_enforce_policy("TLSv1.1", "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_ERR_TLS_VERSION);
    assert_int_equal(sf_enforce_policy(NULL, "x25519", &OK_CLASSICAL,
                                       SF_POLICY_ALLOWLISTED_INSECURE), SF_ERR_TLS_VERSION);
}

/* --- sf_is_redirect_code --- */

static void test_fallback_ladder_is_shared_and_ordered(void **state) {
    (void)state;
    sf_policy n = SF_POLICY_PQ_HYBRID_KE;
    /* non-PQ server: classical KE first, for every host */
    assert_int_equal(sf_fallback_policy(SF_ERR_KEM_NOT_PQ, SF_POLICY_PQ_HYBRID_KE, 0, &n), 1);
    assert_int_equal(n, SF_POLICY_ALLOW_CLASSICAL_KE);
    /* classical failed too: only an allowlisted host climbs to the sovereignty rung */
    assert_int_equal(sf_fallback_policy(SF_ERR_KEM_NOT_PQ, SF_POLICY_ALLOW_CLASSICAL_KE, 0, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_KEM_NOT_PQ, SF_POLICY_ALLOW_CLASSICAL_KE, 1, &n), 1);
    assert_int_equal(n, SF_POLICY_ALLOWLISTED_INSECURE);
    /* top of the ladder is final; a non-allowlisted hard failure is fail-closed */
    assert_int_equal(sf_fallback_policy(SF_ERR_KEM_NOT_PQ, SF_POLICY_ALLOWLISTED_INSECURE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_TOO_MANY_REDIRECTS, SF_POLICY_PQ_HYBRID_KE, 0, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_KEM_NOT_PQ, SF_POLICY_PQ_HYBRID_KE, 0, NULL), 0);
    /* Stop is the user's decision, not a crypto failure: never retried, not even on the
     * allowlist (spec/browser.md 3c). */
    assert_int_equal(sf_fallback_policy(SF_ERR_CANCELLED, SF_POLICY_PQ_HYBRID_KE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_CANCELLED, SF_POLICY_ALLOW_CLASSICAL_KE, 1, &n), 0);
    /* A host never reached over TCP has no crypto to relax (spec 6septies); a handshake
     * that stalled after TCP connected is exactly what the ladder exists for. */
    assert_int_equal(sf_fallback_policy(SF_ERR_UNREACHABLE, SF_POLICY_PQ_HYBRID_KE, 1, &n), 0);
    /* Revoked is authenticity: the allowlist does not relax it. */
    assert_int_equal(sf_fallback_policy(SF_ERR_CERT_REVOKED, SF_POLICY_PQ_HYBRID_KE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_CERT_UNPROVEN, SF_POLICY_PQ_HYBRID_KE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_CERT_HIDDEN, SF_POLICY_PQ_HYBRID_KE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_UNREACHABLE, SF_POLICY_ALLOW_CLASSICAL_KE, 1, &n), 0);
    assert_int_equal(sf_fallback_policy(SF_ERR_NETWORK, SF_POLICY_PQ_HYBRID_KE, 1, &n), 1);
    assert_int_equal(n, SF_POLICY_ALLOWLISTED_INSECURE);
}

/* A persistent backing remembers permanent redirects across sessions: `save` hears every put,
 * and a RAM miss falls through to `load` (then the answer is cached in RAM). */
static char bk_from[256], bk_to[256];
static int bk_saves;
static void bk_save(void *c, const char *from, const char *to, time_t now) {
    (void)c; (void)now;
    snprintf(bk_from, sizeof bk_from, "%s", from);
    snprintf(bk_to, sizeof bk_to, "%s", to);
    bk_saves++;
}
static int bk_load(void *c, const char *from, time_t now, char *out, size_t cap) {
    (void)c; (void)now;
    if (strcmp(from, bk_from) != 0 || strlen(bk_to) >= cap) return 0;
    memcpy(out, bk_to, strlen(bk_to) + 1);
    return 1;
}

static void test_rcache_backing_persists_and_serves_after_ram_loss(void **state) {
    (void)state;
    char out[256];
    bk_from[0] = bk_to[0] = '\0'; bk_saves = 0;
    sf_rcache_clear();
    sf_rcache_set_backing(bk_load, bk_save, NULL);
    assert_int_equal(sf_rcache_put("https://old.test/", "https://new.test/home", 1000), 0);
    assert_int_equal(bk_saves, 1);
    assert_string_equal(bk_to, "https://new.test/home");
    sf_rcache_clear();                                   /* a new session: RAM is empty */
    assert_int_equal(sf_rcache_get("https://old.test/", 1100, out, sizeof out), 1);
    assert_string_equal(out, "https://new.test/home");
    sf_rcache_set_backing(NULL, NULL, NULL);             /* now answered from RAM alone */
    assert_int_equal(sf_rcache_get("https://old.test/", 1200, out, sizeof out), 1);
    assert_int_equal(sf_rcache_get("https://unknown.test/", 1200, out, sizeof out), 0);
    sf_rcache_clear();
}

static void test_rcache_remembers_permanent_redirects(void **state) {
    (void)state;
    char out[256];
    sf_rcache_clear();
    assert_int_equal(sf_rcache_get("https://a.test/", 1000, out, sizeof out), 0);
    assert_int_equal(sf_rcache_put("https://a.test/", "https://b.test/x", 1000), 0);
    assert_int_equal(sf_rcache_get("https://a.test/", 1500, out, sizeof out), 1);
    assert_string_equal(out, "https://b.test/x");
    /* expires after a day, and a clock that went backwards is a miss */
    assert_int_equal(sf_rcache_get("https://a.test/", 1000 + 24 * 3600 + 1, out, sizeof out), 0);
    assert_int_equal(sf_rcache_put("https://a.test/", "https://c.test/", 5000), 0);
    assert_int_equal(sf_rcache_get("https://a.test/", 4000, out, sizeof out), 0);
    /* a self-redirect and a too-small buffer are never served */
    assert_int_equal(sf_rcache_put("https://s.test/", "https://s.test/", 1), -1);
    assert_int_equal(sf_rcache_put("https://t.test/", "https://u.test/long", 1), 0);
    assert_int_equal(sf_rcache_get("https://t.test/", 2, out, 4), 0);
    sf_rcache_clear();
}

static void test_redirect_code_recognizes_3xx(void **state) {
    (void)state;
    assert_true(sf_is_redirect_code(301));
    assert_true(sf_is_redirect_code(302));
    assert_true(sf_is_redirect_code(303));
    assert_true(sf_is_redirect_code(307));
    assert_true(sf_is_redirect_code(308));
}

static void test_redirect_code_rejects_others(void **state) {
    (void)state;
    assert_false(sf_is_redirect_code(200));
    assert_false(sf_is_redirect_code(204));
    assert_false(sf_is_redirect_code(304)); /* Not Modified is not a redirect target */
    assert_false(sf_is_redirect_code(404));
    assert_false(sf_is_redirect_code(0));
}

/* --- sf_header_value (cache validators) --- */

static void test_header_value_reads_named_header(void **state) {
    (void)state;
    char out[64];
    assert_int_equal(sf_header_value("ETag: \"abc\"\r\n", "etag", out, sizeof out), 1);
    assert_string_equal(out, "\"abc\"");
    assert_int_equal(sf_header_value("CACHE-CONTROL:   max-age=60 \r\n", "Cache-Control", out, sizeof out), 1);
    assert_string_equal(out, "max-age=60");
    assert_int_equal(sf_header_value("Last-Modified: Wed, 21 Oct 2015 07:28:00 GMT\n", "last-modified", out, sizeof out), 1);
    assert_string_equal(out, "Wed, 21 Oct 2015 07:28:00 GMT");
}

static void test_header_value_rejects_other_empty_and_oversize(void **state) {
    (void)state;
    char out[8];
    assert_int_equal(sf_header_value("Etag2: x\r\n", "etag", out, sizeof out), 0);
    assert_int_equal(sf_header_value("Content-Type: x\r\n", "etag", out, sizeof out), 0);
    assert_int_equal(sf_header_value("ETag:   \r\n", "etag", out, sizeof out), 0);
    assert_int_equal(sf_header_value("ETag: 0123456789\r\n", "etag", out, sizeof out), 0);
    assert_int_equal(sf_header_value("ETag", "etag", out, sizeof out), 0);
    assert_int_equal(sf_header_value(NULL, "etag", out, sizeof out), 0);
}

/* --- sf_parse_location_header --- */

static void test_location_parses_value(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_parse_location_header("Location: https://www.google.com/\r\n",
                                              out, sizeof out), SF_OK);
    assert_string_equal(out, "https://www.google.com/");
}

static void test_location_is_case_insensitive_and_trims(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_parse_location_header("LOCATION:   https://x.example/p  \r\n",
                                              out, sizeof out), SF_OK);
    assert_string_equal(out, "https://x.example/p");
    assert_int_equal(sf_parse_location_header("location: /next\n", out, sizeof out), SF_OK);
    assert_string_equal(out, "/next");
}

static void test_location_rejects_non_location_and_empty(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_parse_location_header("Content-Type: text/html\r\n",
                                              out, sizeof out), SF_ERR_INVALID_URL);
    assert_int_equal(sf_parse_location_header("Location:\r\n", out, sizeof out),
                     SF_ERR_INVALID_URL);
    assert_int_equal(sf_parse_location_header("Location:    \r\n", out, sizeof out),
                     SF_ERR_INVALID_URL);
    assert_int_equal(sf_parse_location_header(NULL, out, sizeof out), SF_ERR_INVALID_URL);
}

static void test_location_rejects_overflow(void **state) {
    (void)state;
    char small[8];
    assert_int_equal(sf_parse_location_header("Location: https://toolong.example/\r\n",
                                              small, sizeof small), SF_ERR_INVALID_URL);
}

/* --- sf_document_url: a redirected document belongs to where it came from --- */

static void test_document_url_after_redirect(void **state) {
    (void)state;
    char o[SF_MAX_URL];
    assert_int_equal(sf_document_url("https://a.com/x", "https://a.com/x", o, sizeof o), 0);
    assert_string_equal(o, "https://a.com/x");
    assert_int_equal(sf_document_url("https://a.com/x#frag", "https://a.com/x", o, sizeof o), 0);
    assert_string_equal(o, "https://a.com/x#frag");
    assert_int_equal(sf_document_url("https://trusted.com/out?u=1", "https://evil.com/", o, sizeof o), 1);
    assert_string_equal(o, "https://evil.com/");
    /* the requested fragment survives a redirect that has none (Fetch 4.4 step "location URL") */
    assert_int_equal(sf_document_url("https://a.com/x#f", "https://b.com/y", o, sizeof o), 1);
    assert_string_equal(o, "https://b.com/y#f");
    assert_int_equal(sf_document_url("https://a.com/x#f", "https://b.com/y#g", o, sizeof o), 1);
    assert_string_equal(o, "https://b.com/y#g");
    /* unknown or too long: never the wrong origin */
    assert_int_equal(sf_document_url("https://a.com/x", NULL, o, sizeof o), -1);
    assert_int_equal(sf_document_url("https://a.com/x", "https://b.com/yyyyyy", o, 10), -1);
}

/* --- sf_resolve_redirect --- */

static void test_resolve_absolute_https(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://google.com/", "https://www.google.com/",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://www.google.com/");
}

static void test_resolve_refuses_http_downgrade(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://secure.example/", "http://secure.example/",
                                         out, sizeof out), SF_ERR_INVALID_URL);
}

static void test_resolve_refuses_dangerous_schemes(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://x.example/", "javascript:alert(1)",
                                         out, sizeof out), SF_ERR_INVALID_URL);
    assert_int_equal(sf_resolve_redirect("https://x.example/", "data:text/html,x",
                                         out, sizeof out), SF_ERR_INVALID_URL);
    assert_int_equal(sf_resolve_redirect("https://x.example/", "ftp://x.example/",
                                         out, sizeof out), SF_ERR_INVALID_URL);
}

static void test_resolve_scheme_relative(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://a.example/x", "//b.example/y",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://b.example/y");
}

static void test_resolve_absolute_path(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://google.com/a/b", "/search?q=1",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://google.com/search?q=1");
    /* origin-only base + absolute path */
    assert_int_equal(sf_resolve_redirect("https://google.com", "/foo",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://google.com/foo");
}

static void test_resolve_relative_path(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect("https://h.example/a/b", "foo",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://h.example/a/foo");
    /* relative against an origin-only base resolves to /foo */
    assert_int_equal(sf_resolve_redirect("https://h.example", "foo",
                                         out, sizeof out), SF_OK);
    assert_string_equal(out, "https://h.example/foo");
}

static void test_resolve_null_args(void **state) {
    (void)state;
    char out[256];
    assert_int_equal(sf_resolve_redirect(NULL, "/x", out, sizeof out), SF_ERR_NULL_ARG);
    assert_int_equal(sf_resolve_redirect("https://h/", NULL, out, sizeof out), SF_ERR_NULL_ARG);
    assert_int_equal(sf_resolve_redirect("https://h/", "/x", NULL, sizeof out), SF_ERR_NULL_ARG);
    assert_int_equal(sf_resolve_redirect("https://h/", "/x", out, 0), SF_ERR_NULL_ARG);
}

/* --- memory safety --- (requirement (c)) */

static void test_response_free_on_zeroed(void **state) {
    (void)state;
    sf_response r;
    memset(&r, 0, sizeof r);
    sf_response_free(&r); /* must not crash on all-NULL members */
    sf_response_free(&r); /* idempotent: second call also safe */
    sf_response_free(NULL); /* NULL is a no-op */
}

static void test_response_free_releases_location(void **state) {
    (void)state;
    /* A populated location must be freed by sf_response_free (ASan catches leaks). */
    sf_response r;
    memset(&r, 0, sizeof r);
    const char *u = "https://www.google.com/";
    size_t n = strlen(u) + 1;
    r.location = malloc(n);
    assert_non_null(r.location);
    memcpy(r.location, u, n);
    sf_response_free(&r);
    assert_null(r.location);
}

static void test_get_follow_null_args(void **state) {
    (void)state;
    sf_config cfg = sf_config_default();
    sf_response out;
    memset(&out, 0, sizeof out);
    assert_int_equal(sf_get_follow(NULL, &cfg, &out, 5), SF_ERR_NULL_ARG);
    assert_int_equal(sf_get_follow("https://example.com", &cfg, NULL, 5), SF_ERR_NULL_ARG);
}

static void test_get_null_args(void **state) {
    (void)state;
    sf_config cfg = sf_config_default();
    sf_response out;
    memset(&out, 0, sizeof out);
    assert_int_equal(sf_get(NULL, &cfg, &out), SF_ERR_NULL_ARG);
    assert_int_equal(sf_get("https://example.com", &cfg, NULL), SF_ERR_NULL_ARG);
}

static void test_post_null_args(void **state) {
    (void)state;
    sf_config cfg = sf_config_default();
    sf_response out;
    memset(&out, 0, sizeof out);
    assert_int_equal(sf_post(NULL, &cfg, "a=b", 3, NULL, &out), SF_ERR_NULL_ARG);
    assert_int_equal(sf_post("https://example.com", &cfg, "a=b", 3, NULL, NULL), SF_ERR_NULL_ARG);
    /* A NULL body with a non-zero length is rejected before any network use. */
    assert_int_equal(sf_post("https://example.com", &cfg, NULL, 5, NULL, &out), SF_ERR_NULL_ARG);
}

/* The URL scheme is validated before any socket is opened, so a downgrade is
 * rejected without network (Secure by Default: an insecure POST is unrepresentable). */
static void test_post_rejects_non_https(void **state) {
    (void)state;
    sf_config cfg = sf_config_default();
    sf_response out;
    memset(&out, 0, sizeof out);
    assert_int_equal(sf_post("http://example.com/login", &cfg, "a=b", 3, NULL, &out),
                     SF_ERR_INVALID_URL);
    assert_int_equal(sf_post("javascript:alert(1)", &cfg, "", 0, NULL, &out),
                     SF_ERR_INVALID_URL);
}

/* --- session cookie jar (document.cookie bridge for trusted hosts) --- */

/* document.cookie over the session's jar (spec/cookie.md). */
static void doc_is(const char *url, const char *set, const char *want) {
    char *s = sf_document_cookie(url, NULL, set);
    assert_non_null(s);
    assert_string_equal(s, want);
    free(s);
}

static void test_document_cookie_over_the_jar(void **state) {
    (void)state;
    sf_global_init();
    const char *u = "https://www.google.com/";
    assert_int_equal(sf_cookie_store("www.google.com\tFALSE\t/\tTRUE\t0\tsid\tserver"), 0);
    assert_int_equal(sf_cookie_store("#HttpOnly_www.google.com\tFALSE\t/\tTRUE\t0\tsecret\ts"), 0);
    doc_is(u, NULL, "sid=server");
    doc_is(u, "sid=page; path=/", "sid=page");             /* one cookie, not a second copy */
    char sent[256];
    assert_true(sf_cookie_sent_for(u, NULL, sent, sizeof sent) > 0);
    assert_null(strstr(sent, "server"));
    assert_non_null(strstr(sent, "secret=s"));
    doc_is(u, "secret=mine; path=/", "sid=page");          /* an HttpOnly cookie is not a script's */
    doc_is(u, "secret=; path=/; max-age=0", "sid=page");
    assert_true(sf_cookie_sent_for(u, NULL, sent, sizeof sent) > 0);
    assert_non_null(strstr(sent, "secret=s"));
    doc_is(u, "sid=; expires=Thu, 01 Jan 1970 00:00:00 GMT; path=/", "");
    doc_is("https://example.com/", NULL, "");
    doc_is(u, "wide=1; domain=google.com; path=/", "wide=1");
    doc_is("https://mail.google.com/x", NULL, "wide=1");
    char big[3100];
    memset(big, 'j', sizeof big - 1);
    memcpy(big, "jwt=", 4);
    big[sizeof big - 1] = '\0';
    char *s = sf_document_cookie("https://jwt.test/", NULL, big);
    assert_string_equal(s, big);
    free(s);
    assert_null(sf_document_cookie("about:blank", NULL, "a=1"));
}

/* More sites than jars: the one used longest ago is forgotten, the rest stay. */
static void test_jars_are_bounded(void **state) {
    (void)state;
    char line[96], url[64], got[32];
    for (int i = 0; i < 700; ++i) {
        snprintf(line, sizeof line, "s%d.test\tFALSE\t/\tTRUE\t0\tk\t%d", i, i);
        assert_int_equal(sf_cookie_store(line), 0);
    }
    assert_true(sf_cookie_sent_for("https://s699.test/", NULL, got, sizeof got) > 0);
    assert_string_equal(got, "k=699");
    assert_true(sf_cookie_sent_for("https://s300.test/", NULL, got, sizeof got) > 0);
    snprintf(url, sizeof url, "https://s%d.test/", 0);
    assert_int_equal(sf_cookie_sent_for(url, NULL, got, sizeof got), 0);
}

/* --- WebSocket (spec/secure_fetch.md 6quater) --- */

static void test_ws_url_check(void **state) {
    (void)state;
    assert_int_equal(sf_ws_url_check("wss://chat.example.com/socket?x=1"), SF_OK);
    assert_int_equal(sf_ws_url_check("WSS://chat.example.com/"), SF_OK);
    assert_int_equal(sf_ws_url_check("ws://chat.example.com/"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_ws_url_check("https://chat.example.com/"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_ws_url_check("wss://"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_ws_url_check("wss:/x"), SF_ERR_INVALID_URL);
    assert_int_equal(sf_ws_url_check(""), SF_ERR_INVALID_URL);
    assert_int_equal(sf_ws_url_check(NULL), SF_ERR_NULL_ARG);
}

static void test_ws_open_rejects_before_any_io(void **state) {
    (void)state;
    sf_ws *ws = (sf_ws *)(uintptr_t)1;
    assert_int_equal(sf_ws_open("ws://plain.example/", NULL, &ws), SF_ERR_INVALID_URL);
    assert_null(ws);
    assert_int_equal(sf_ws_open(NULL, NULL, &ws), SF_ERR_NULL_ARG);
    assert_int_equal(sf_ws_open("wss://a.example/", NULL, NULL), SF_ERR_NULL_ARG);
    assert_int_equal(sf_ws_send(NULL, "x", 1, 0), SF_ERR_NULL_ARG);
    size_t got = 7;
    int flags = 0;
    char buf[4];
    assert_int_equal(sf_ws_recv(NULL, buf, sizeof buf, &got, &flags, NULL), SF_ERR_NULL_ARG);
    assert_int_equal(sf_ws_fd(NULL), -1);
    sf_ws_close(NULL);
}

/* spec/net_guard.md, wired in sf_setup_handle. Nothing here leaves the machine: the
 * refusals happen before a socket exists, and the permitted cases hit a closed
 * loopback port (connection refused => SF_ERR_UNREACHABLE), which proves the guard let
 * them through to the transport. */
static void test_private_network_guard_judges_by_initiator(void **state) {
    (void)state;
    static const char LOOP[] = "https://127.0.0.1:9/x";
    sf_global_init();
    sf_config cfg = sf_config_default();
    cfg.timeout_ms = 3000;
    sf_response out;

    /* The user's own navigation may go anywhere. */
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_UNREACHABLE);
    sf_response_free(&out);

    /* A public page may not reach a private address on the user's behalf. */
    cfg.referrer_url = "https://news.example/article";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_PRIVATE_NET);
    assert_int_equal(out.status, SF_ERR_PRIVATE_NET);
    sf_response_free(&out);
    assert_int_equal(sf_post(LOOP, &cfg, "a=b", 3, NULL, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);

    /* ...nor through a name that merely resolves to one, nor IPv6 loopback. */
    assert_int_equal(sf_get("https://localhost:9/x", &cfg, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);
    assert_int_equal(sf_get("https://[::1]:9/x", &cfg, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);

    /* An initiator that cannot be read is not trusted to be local. */
    cfg.referrer_url = "not a url";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);

    /* Local and same-host initiators are the same zone. */
    cfg.referrer_url = "https://localhost/app";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_UNREACHABLE);
    sf_response_free(&out);
    cfg.referrer_url = "https://127.0.0.1:9/index";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_UNREACHABLE);
    sf_response_free(&out);
    /* Two different literals are not one site, whatever their trailing labels. */
    cfg.referrer_url = "https://8.8.0.1/";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);

    /* A redirect hop is remote content even when the user started the navigation. */
    cfg.referrer_url = NULL;
    cfg.redirect_from = "https://evil.example/go";
    assert_int_equal(sf_get(LOOP, &cfg, &out), SF_ERR_PRIVATE_NET);
    sf_response_free(&out);

    /* No policy level retries a private-network refusal. */
    sf_policy next = SF_POLICY_PQ_HYBRID_KE;
    assert_int_equal(sf_fallback_policy(SF_ERR_PRIVATE_NET, SF_POLICY_PQ_HYBRID_KE, 1, &next), 0);
}

/* --- a POST that already left is never sent again (spec/secure_fetch.md 6octies) --- */

/* A loopback TLS server that takes each request and drops the connection without answering:
 * the transfer fails AFTER the request was written, the case the ladder must not retry. */
typedef struct {
    int      lfd;
    SSL_CTX *ctx;
    int      posts;      /* requests seen that were POSTs */
} drop_srv;

static SSL_CTX *drop_ctx(void) {
    SSL_CTX *c = SSL_CTX_new(TLS_server_method());
    EVP_PKEY *k = EVP_EC_gen("P-256");
    X509 *x = X509_new();
    if (c == NULL || k == NULL || x == NULL) return NULL;
    ASN1_INTEGER_set(X509_get_serialNumber(x), 1);
    X509_gmtime_adj(X509_getm_notBefore(x), 0);
    X509_gmtime_adj(X509_getm_notAfter(x), 3600);
    X509_set_pubkey(x, k);
    X509_NAME_add_entry_by_txt(X509_get_subject_name(x), "CN", MBSTRING_ASC,
                               (const unsigned char *)"localhost", -1, -1, 0);
    X509_set_issuer_name(x, X509_get_subject_name(x));
    X509_sign(x, k, EVP_sha256());
    SSL_CTX_use_certificate(c, x);
    SSL_CTX_use_PrivateKey(c, k);
    X509_free(x);
    EVP_PKEY_free(k);
    return c;
}

static void *drop_run(void *arg) {
    drop_srv *d = (drop_srv *)arg;
    for (;;) {
        struct pollfd p = { d->lfd, POLLIN, 0 };
        if (poll(&p, 1, 4000) <= 0) break;          /* no further attempt: done */
        int fd = accept(d->lfd, NULL, NULL);
        if (fd < 0) break;
        SSL *s = SSL_new(d->ctx);
        SSL_set_fd(s, fd);
        if (SSL_accept(s) == 1) {
            char buf[4096];
            int n = SSL_read(s, buf, (int)sizeof buf - 1);
            if (n > 0) { buf[n] = '\0'; if (strncmp(buf, "POST ", 5) == 0) d->posts++; }
        }
        SSL_free(s);                                 /* no response, no close_notify */
        close(fd);
    }
    return NULL;
}

static void test_post_sent_is_not_retried_by_the_ladder(void **state) {
    (void)state;
    sf_global_init();
    drop_srv d = { -1, drop_ctx(), 0 };
    assert_non_null(d.ctx);
    d.lfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t al = sizeof a;
    assert_int_equal(bind(d.lfd, (struct sockaddr *)&a, sizeof a), 0);
    assert_int_equal(listen(d.lfd, 4), 0);
    assert_int_equal(getsockname(d.lfd, (struct sockaddr *)&a, &al), 0);
    pthread_t th;
    assert_int_equal(pthread_create(&th, NULL, drop_run, &d), 0);

    char url[64];
    snprintf(url, sizeof url, "https://localhost:%u/sorry/index", (unsigned)ntohs(a.sin_port));
    sf_config cfg = sf_config_default();
    cfg.insecure = 1;            /* self-signed loopback: the failure under test is the transport's */
    cfg.timeout_ms = 3000;
    sf_response out;
    memset(&out, 0, sizeof out);
    int dg = 0;
    sf_status s = sf_post_navigable(url, &cfg, "tok=1", 5, NULL, &out, &dg, 1 /* allowlisted */);
    sf_response_free(&out);
    pthread_join(th, NULL);
    close(d.lfd);
    SSL_CTX_free(d.ctx);
    assert_int_not_equal(s, SF_OK);
    assert_int_equal(d.posts, 1);   /* a token is single-use: the server sees the POST once */

    /* The pure rule behind it: an idempotent request may be resent, a sent POST may not. */
    assert_int_equal(sf_may_resend(1, 1), 1);
    assert_int_equal(sf_may_resend(0, 0), 1);
    assert_int_equal(sf_may_resend(0, 1), 0);
}

/* What failed is what is said: encryption nobody agrees on is not a bad certificate. */
static sf_status refused_as(int max_version, int allowlisted) {
    sf_global_init();
    drop_srv d = { -1, drop_ctx(), 0 };
    assert_non_null(d.ctx);
    SSL_CTX_set_security_level(d.ctx, 0);
    SSL_CTX_set_min_proto_version(d.ctx, 0);
    SSL_CTX_set_max_proto_version(d.ctx, max_version);
    d.lfd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t al = sizeof a;
    assert_int_equal(bind(d.lfd, (struct sockaddr *)&a, sizeof a), 0);
    assert_int_equal(listen(d.lfd, 4), 0);
    assert_int_equal(getsockname(d.lfd, (struct sockaddr *)&a, &al), 0);
    pthread_t th;
    assert_int_equal(pthread_create(&th, NULL, drop_run, &d), 0);
    char url[64];
    snprintf(url, sizeof url, "https://localhost:%u/", (unsigned)ntohs(a.sin_port));
    sf_config cfg = sf_config_default();
    cfg.timeout_ms = 3000;
    if (allowlisted) cfg.policy = SF_POLICY_ALLOWLISTED_INSECURE;
    sf_response out;
    memset(&out, 0, sizeof out);
    sf_status s = sf_get(url, &cfg, &out);
    sf_response_free(&out);
    pthread_join(th, NULL);
    close(d.lfd);
    SSL_CTX_free(d.ctx);
    return s;
}

static void test_broken_encryption_is_not_a_bad_certificate(void **state) {
    (void)state;
    assert_int_equal(refused_as(TLS1_1_VERSION, 0), SF_ERR_HANDSHAKE);
    assert_int_equal(refused_as(TLS1_1_VERSION, 1), SF_ERR_HANDSHAKE);
    assert_int_equal(refused_as(TLS1_3_VERSION, 0), SF_ERR_CERT_INVALID);   /* self-signed */
    assert_int_equal(refused_as(TLS1_3_VERSION, 1), SF_ERR_CERT_INVALID);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_config_default_is_secure),
        cmocka_unit_test(test_broken_encryption_is_not_a_bad_certificate),
        cmocka_unit_test(test_post_sent_is_not_retried_by_the_ladder),
        cmocka_unit_test(test_default_groups_offer_p384),
        cmocka_unit_test(test_config_blend_fields_default_null),
        cmocka_unit_test(test_user_agent_default_when_unset),
        cmocka_unit_test(test_user_agent_uses_override),
        cmocka_unit_test(test_header_resolvers_refuse_injection),
        cmocka_unit_test(test_url_rejects_null),
        cmocka_unit_test(test_url_rejects_plain_http),
        cmocka_unit_test(test_url_rejects_dangerous_schemes),
        cmocka_unit_test(test_url_accepts_https),
        cmocka_unit_test(test_tls_rejects_12),
        cmocka_unit_test(test_tls_rejects_older_and_garbage),
        cmocka_unit_test(test_tls_accepts_13),
        cmocka_unit_test(test_group_rejects_classical),
        cmocka_unit_test(test_group_rejects_pure_pq),
        cmocka_unit_test(test_group_accepts_hybrid),
        cmocka_unit_test(test_chain_strict_rejects_classical),
        cmocka_unit_test(test_chain_strict_accepts_pq),
        cmocka_unit_test(test_chain_hybrid_allows_classical),
        cmocka_unit_test(test_chain_rejects_sha1_in_any_policy),
        cmocka_unit_test(test_chain_permissive_allows_weak_certs),
        cmocka_unit_test(test_chain_rejects_weak_rsa),
        cmocka_unit_test(test_chain_rejects_null),
        cmocka_unit_test(test_enforce_all_good_hybrid),
        cmocka_unit_test(test_enforce_checks_version_first),
        cmocka_unit_test(test_enforce_checks_group_after_version),
        cmocka_unit_test(test_enforce_fails_closed_on_null_chain),
        cmocka_unit_test(test_enforce_strict_requires_pq_chain),
        cmocka_unit_test(test_enforce_allow_classical_ke),
        cmocka_unit_test(test_enforce_allowlisted_insecure),
        cmocka_unit_test(test_redirect_code_recognizes_3xx),
        cmocka_unit_test(test_redirect_code_rejects_others),
        cmocka_unit_test(test_header_value_reads_named_header),
        cmocka_unit_test(test_header_value_rejects_other_empty_and_oversize),
        cmocka_unit_test(test_location_parses_value),
        cmocka_unit_test(test_location_is_case_insensitive_and_trims),
        cmocka_unit_test(test_location_rejects_non_location_and_empty),
        cmocka_unit_test(test_location_rejects_overflow),
        cmocka_unit_test(test_document_url_after_redirect),
        cmocka_unit_test(test_resolve_absolute_https),
        cmocka_unit_test(test_resolve_refuses_http_downgrade),
        cmocka_unit_test(test_resolve_refuses_dangerous_schemes),
        cmocka_unit_test(test_resolve_scheme_relative),
        cmocka_unit_test(test_resolve_absolute_path),
        cmocka_unit_test(test_resolve_relative_path),
        cmocka_unit_test(test_resolve_null_args),
        cmocka_unit_test(test_response_free_on_zeroed),
        cmocka_unit_test(test_response_free_releases_location),
        cmocka_unit_test(test_get_null_args),
        cmocka_unit_test(test_get_follow_null_args),
        cmocka_unit_test(test_post_null_args),
        cmocka_unit_test(test_post_rejects_non_https),
        cmocka_unit_test(test_document_cookie_over_the_jar),
        cmocka_unit_test(test_jars_are_bounded),
        cmocka_unit_test(test_ws_url_check),
        cmocka_unit_test(test_fallback_ladder_is_shared_and_ordered),
        cmocka_unit_test(test_rcache_remembers_permanent_redirects),
        cmocka_unit_test(test_rcache_backing_persists_and_serves_after_ram_loss),
        cmocka_unit_test(test_ws_open_rejects_before_any_io),
        cmocka_unit_test(test_private_network_guard_judges_by_initiator),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
