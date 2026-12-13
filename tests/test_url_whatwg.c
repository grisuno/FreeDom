/* test_url_whatwg -- spec/url_whatwg.md. Expected values are Firefox's. */
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <string.h>
#include <cmocka.h>

#include "url_whatwg.h"

static uw_status parse(const char *in, const char *base, uw_url *u) {
    return uw_parse(in, strlen(in), base, base != NULL ? strlen(base) : 0, u);
}

static void test_parse(void **state) {
    (void)state;
    static const struct { const char *in, *base, *href, *origin; } R[] = {
        { "HTTPS://EXAMPLE.com:443/a/../b c?q=ñ#f g", NULL, "https://example.com/b%20c?q=%C3%B1#f%20g", "https://example.com" },
        { "/x?y", "https://h.example/d/p?z#w", "https://h.example/x?y", "https://h.example" },
        { "//cdn.test", "https://h.example/", "https://cdn.test/", "https://cdn.test" },
        { "#z", "https://h.example/d?q", "https://h.example/d?q#z", "https://h.example" },
        { "mailto:a@b", NULL, "mailto:a@b", "null" },
        { "https://u:p@h.example:8443/", NULL, "https://u:p@h.example:8443/", "https://h.example:8443" },
        { "blob:https://h.example/uuid", NULL, "blob:https://h.example/uuid", "https://h.example" },
        { "http://0x7f.1/", NULL, "http://127.0.0.1/", "http://127.0.0.1" },
        { "https://ñandú.cl/", NULL, "https://xn--and-6ma2c.cl/", "https://xn--and-6ma2c.cl" },
        { "http://[::1]:80/", NULL, "http://[::1]/", "http://[::1]" },
        { "/a%?q#f", "https://h.example/", "https://h.example/a%?q#f", "https://h.example" },
        { "/%ñ /%zz%41", "https://h.example/", "https://h.example/%%C3%B1%20/%zz%41", "https://h.example" },
        { "  https://h.example\n/a ", NULL, "https://h.example/a", "https://h.example" },
    };
    for (size_t i = 0; i < sizeof R / sizeof R[0]; ++i) {
        uw_url u;
        assert_int_equal(parse(R[i].in, R[i].base, &u), UW_OK);
        assert_string_equal(u.part[UW_HREF].s, R[i].href);
        assert_string_equal(u.part[UW_ORIGIN].s, R[i].origin);
        uw_free(&u);
    }
}

static void test_rejects(void **state) {
    (void)state;
    uw_url u;
    static const char *const BAD[] = { "not a url", "", "https://", "https://a b/", "http://h:99999/", "/rel", "https://h%/", "https://h/\xff" };
    for (size_t i = 0; i < sizeof BAD / sizeof BAD[0]; ++i) {
        assert_int_equal(parse(BAD[i], NULL, &u), UW_ERR_INVALID);
        assert_null(u.part[UW_HREF].s);
    }
    assert_int_equal(parse("x", "not a base", &u), UW_ERR_INVALID);
    assert_int_equal(uw_parse(NULL, 1, NULL, 0, &u), UW_ERR_NULL_ARG);
    uw_free(&u);
    uw_free(NULL);
}

static void test_setters(void **state) {
    (void)state;
    static const struct { uw_part p; const char *v, *href; } S[] = {
        { UW_SEARCH, "a=b c", "https://h.example/p?a=b%20c#f" },
        { UW_SEARCH, "", "https://h.example/p#f" },
        { UW_HASH, "#top", "https://h.example/p#top" },
        { UW_HASH, "", "https://h.example/p" },
        { UW_PATHNAME, "x/y", "https://h.example/x/y" },
        { UW_HOST, "Other.test:8080", "https://other.test:8080/x/y" },
        { UW_PORT, "443", "https://other.test/x/y" },
        { UW_HOSTNAME, "z.test", "https://z.test/x/y" },
        { UW_PROTOCOL, "http", "http://z.test/x/y" },
        { UW_PROTOCOL, "mailto", "http://z.test/x/y" },
        { UW_USERNAME, "u:1", "http://u%3A1@z.test/x/y" },
        { UW_HREF, "https://n.test", "https://n.test/" },
    };
    uw_url u;
    assert_int_equal(parse("https://h.example/p?q=1#f", NULL, &u), UW_OK);
    for (size_t i = 0; i < sizeof S / sizeof S[0]; ++i) {
        assert_int_equal(uw_set(&u, S[i].p, S[i].v, strlen(S[i].v)), UW_OK);
        assert_string_equal(u.part[UW_HREF].s, S[i].href);
    }
    assert_int_equal(uw_set(&u, UW_HREF, "nope", 4), UW_ERR_INVALID);
    assert_int_equal(uw_set(&u, UW_ORIGIN, "x", 1), UW_ERR_INVALID);
    assert_string_equal(u.part[UW_HREF].s, "https://n.test/");
    uw_free(&u);
    uw_free(&u);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_parse), cmocka_unit_test(test_rejects), cmocka_unit_test(test_setters),
    };
    return cmocka_run_group_tests_name("url_whatwg", tests, NULL, NULL);
}
