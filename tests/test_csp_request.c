/* Contract: spec/csp.md, "Lo que la política aplica". */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "csp_request.h"

static int ok(const char *csp, rqm_dest d, const char *nonce, int inserted, const char *url, int hop) {
    rqm_ask a = { .dest = d, .initiator = "https://a.test/dir/p", .csp = csp, .inserted = inserted };
    strcpy(a.nonce, nonce);
    return cspr_admits(&a, url, hop);
}
#define SELF "https://a.test/x"
#define OTHER "https://b.test/x"

static void test_each_destination_has_its_directive(void **state) {
    (void)state;
    static const struct { rqm_dest d; const char *directive; } row[] = {
        { RQM_IFRAME, "frame-src" }, { RQM_STYLE, "style-src" }, { RQM_SCRIPT, "script-src" }, { RQM_MODULE, "script-src" },
        { RQM_IMAGE, "img-src" }, { RQM_FONT, "font-src" }, { RQM_MEDIA, "media-src" }, { RQM_WORKER, "worker-src" },
        { RQM_FETCH, "connect-src" }, { RQM_XHR, "connect-src" }, { RQM_BEACON, "connect-src" }, { RQM_WEBSOCKET, "connect-src" },
    };
    for (size_t i = 0; i < sizeof row / sizeof *row; ++i) {
        char p[64] = "";
        strcat(strcat(p, row[i].directive), " 'self'");
        for (int hop = 0; hop < 2; ++hop) {
            assert_true(ok(p, row[i].d, "", 0, SELF, hop));
            assert_false(ok(p, row[i].d, "", 0, OTHER, hop));
            assert_false(ok("default-src 'self'", row[i].d, "", 0, OTHER, hop));
            assert_true(ok(NULL, row[i].d, "", 0, OTHER, hop));
        }
    }
    assert_true(ok("default-src 'none'", RQM_DOCUMENT, "", 0, OTHER, 1));   /* the tab goes where it likes */
}

static void test_a_redirect(void **state) {
    (void)state;
    assert_false(ok("script-src https://a.test/ok/", RQM_SCRIPT, "", 0, SELF, 0));
    assert_true(ok("script-src https://a.test/ok/", RQM_SCRIPT, "", 0, SELF, 1));       /* the path no longer counts */
    assert_true(ok("script-src 'nonce-n1'", RQM_SCRIPT, "n1", 0, OTHER, 1));
    assert_false(ok("script-src 'nonce-n1'", RQM_SCRIPT, "n2", 0, OTHER, 1));
    assert_false(ok("script-src 'nonce-n1', script-src 'self'", RQM_SCRIPT, "n1", 0, OTHER, 1));
    assert_true(ok("script-src 'strict-dynamic' 'nonce-z'", RQM_SCRIPT, "", 1, OTHER, 1));
    assert_false(ok("script-src 'strict-dynamic' 'nonce-z'", RQM_SCRIPT, "", 0, OTHER, 1));
    assert_true(ok("script-src 'strict-dynamic' 'nonce-z'", RQM_MODULE, "", 0, OTHER, 1));
    assert_false(ok("img-src 'nonce-n1'", RQM_IMAGE, "n1", 1, OTHER, 0));
}

/* Whoever asks, the policies speak of the page they came with. */
static void test_self_is_the_page_of_the_policy(void **state) {
    (void)state;
    rqm_ask a = { .dest = RQM_IFRAME, .initiator = "https://b.test/", .csp = "frame-src 'self'" };
    assert_true(cspr_admits(&a, "https://b.test/x", 0));
    a.csp_self = "https://a.test/";
    assert_false(cspr_admits(&a, "https://b.test/x", 0));
    assert_true(cspr_admits(&a, "https://a.test/x", 0));
}

int main(void) {
    const struct CMUnitTest t[] = { cmocka_unit_test(test_each_destination_has_its_directive), cmocka_unit_test(test_a_redirect),
        cmocka_unit_test(test_self_is_the_page_of_the_policy) };
    return cmocka_run_group_tests(t, NULL, NULL);
}
