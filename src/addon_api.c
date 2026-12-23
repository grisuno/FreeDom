/* addon_api -- see include/addon_api.h and spec/ext_prompt.md. */
#include "addon_api.h"

#include <string.h>

#define MAX_FIELDS 3

int aap_origin_ok(const char *url) {
    const size_t n = sizeof AAP_ORIGIN - 1;
    if (url == NULL || strncmp(url, AAP_ORIGIN, n) != 0) return 0;
    return url[n] == '/' || url[n] == '\0' || url[n] == '?' || url[n] == '#';
}

static int copy_field(char *out, size_t cap, const char *s, size_t n) {
    if (n == 0 || n >= cap) return -1;
    memcpy(out, s, n);
    out[n] = '\0';
    return 0;
}

static int hash_field(char out[AAP_HASH_HEX + 1], const char *s, size_t n) {
    if (n == 0) return 0;
    if (n != 7 + AAP_HASH_HEX || memcmp(s, "sha256:", 7) != 0) return -1;
    for (size_t i = 0; i < AAP_HASH_HEX; ++i) {
        char c = s[7 + i];
        if (c >= 'A' && c <= 'F') c = (char)(c - 'A' + 'a');
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return -1;
        out[i] = c;
    }
    out[AAP_HASH_HEX] = '\0';
    return 0;
}

int aap_parse(const char *data, size_t len, aap_req *out) {
    if (out == NULL) return -1;
    memset(out, 0, sizeof *out);
    if (data == NULL || len == 0) return -1;
    const char *f[MAX_FIELDS];
    size_t n[MAX_FIELDS], k = 0, from = 0;
    for (size_t i = 0; i <= len; ++i) {
        if (i < len && data[i] != '\n') {
            if ((unsigned char)data[i] < 0x20 || (unsigned char)data[i] == 0x7f) return -1;
            continue;
        }
        if (k == MAX_FIELDS) return -1;
        f[k] = data + from;
        n[k++] = i - from;
        from = i + 1;
    }
    aap_req r;
    memset(&r, 0, sizeof r);
    int ok = -1;
    if (k == 2 && n[0] == 3 && memcmp(f[0], "get", 3) == 0) {
        r.verb = AAP_GET;
        ok = copy_field(r.id, sizeof r.id, f[1], n[1]);
    } else if (k == 2 && n[0] == 9 && memcmp(f[0], "uninstall", 9) == 0) {
        r.verb = AAP_UNINSTALL;
        ok = copy_field(r.id, sizeof r.id, f[1], n[1]);
    } else if (k == 3 && n[0] == 6 && memcmp(f[0], "enable", 6) == 0) {
        r.verb = AAP_ENABLE;
        r.on = n[2] == 1 && f[2][0] == '1';
        ok = n[2] == 1 && (f[2][0] == '0' || f[2][0] == '1') ? copy_field(r.id, sizeof r.id, f[1], n[1]) : -1;
    } else if (k == 3 && n[0] == 7 && memcmp(f[0], "install", 7) == 0) {
        r.verb = AAP_INSTALL;
        ok = copy_field(r.url, sizeof r.url, f[1], n[1]);
        if (ok == 0 && (!aap_origin_ok(r.url) || r.url[sizeof AAP_ORIGIN - 1] != '/')) ok = -1;
        if (ok == 0) ok = hash_field(r.sha256, f[2], n[2]);
    }
    if (ok == 0) *out = r;
    return ok;
}
