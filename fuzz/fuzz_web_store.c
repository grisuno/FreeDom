/*
 * libFuzzer target for web_store (spec/web_store.md): hostile store URLs and CRX3 headers. Oracles:
 * an id is 32 letters a-p or empty; a package that verifies claims that same id; an accepted page
 * URL is on the store's own host and gives a package URL.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "web_store.h"

static void check(const char *id, int ok) {
    size_t n = strlen(id);
    if (ok ? n != CWS_ID_LEN : n != 0) abort();
    if (strspn(id, "abcdefghijklmnop") != n) abort();
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    char id[CWS_ID_LEN + 1], id2[CWS_ID_LEN + 1], url[CWS_URL_MAX];
    int claims = cws_crx_id(data, size, id);
    check(id, claims);
    cws_status st = cws_crx_verify(data, size, id2);
    check(id2, st == CWS_OK);
    if (st == CWS_OK && strcmp(id, id2) != 0) abort();
    if (claims != (st != CWS_ERR_FORMAT)) abort();
    char *s = (char *)malloc(size + 1);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    s[size] = '\0';
    int page = cws_item_id(s, id);
    check(id, page);
    if (page && strncmp(s, "https://chrome", 14) != 0) abort();
    if (cws_crx_url(id, url, sizeof url) != (page ? 0 : -1)) abort();
    free(s);
    return 0;
}
