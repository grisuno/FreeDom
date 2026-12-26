/*
 * libFuzzer harness for cookie (spec/cookie.md): a server's Set-Cookie, a page's document.cookie and a jar
 * line are hostile. What is taken survives its jar line, and a script never makes an HttpOnly cookie.
 *
 * Build & run: make fuzz-ck
 */
#include "cookie.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static void check(const char *set, int response) {
    ck_cookie c, back;
    char line[CK_MAX_LINE];
    int rc = response ? ck_from_response(set, "a.b.test", "/x/y", 1000, &c) : ck_from_script(set, "a.b.test", "/x/y", 1000, &c);
    if (rc != 0) return;
    if (!response && c.http_only) abort();
    if (c.same_site < CK_SS_NONE || c.same_site > CK_SS_STRICT) abort();
    if (ck_line(&c, line, sizeof line) == 0) return;
    if (strpbrk(line, "\r\n") != NULL || ck_parse_line(line, &back) != 0 || !ck_same(&c, &back) || back.http_only != c.http_only) abort();
    const char *v[1] = { line };
    char *doc = ck_document(v, 1, "a.b.test", "/x/y", 1000, 0);
    if (doc != NULL && c.http_only && doc[0] != '\0') abort();
    free(doc);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char *s = (char *)malloc(size + 1);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    s[size] = '\0';
    check(s, 0);
    check(s, 1);
    ck_cookie c;
    (void)ck_parse_line(s, &c);
    (void)ck_clears(s);
    free(s);
    return 0;
}
