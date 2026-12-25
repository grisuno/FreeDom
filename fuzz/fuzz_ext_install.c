/*
 * libFuzzer target for ext_install (spec/ext_install.md). Oracle: an accepted package names
 * a file in the closed alphabet (never a path), a name without control characters and
 * printable permissions; a rejected one leaves the result zeroed. xi_offer is exercised on
 * the same bytes as a URL and a Content-Type.
 */

#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "ext_install.h"
#include "utf8_step.h"

static int stem_char(unsigned char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
           c == '.' || c == '_' || c == '@' || c == '-';
}

static int all_zero(const void *p, size_t n) {
    const unsigned char *b = (const unsigned char *)p;
    for (size_t i = 0; i < n; ++i)
        if (b[i] != 0) return 0;
    return 1;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    xi_info in;
    xi_status st = xi_check(data, size, &in);
    if (st != XI_OK) {
        if (!all_zero(&in, sizeof in)) abort();
    } else {
        size_t fl = strnlen(in.file, sizeof in.file);
        if (fl < 5 || fl >= sizeof in.file || in.file[0] == '.') abort();
        if (strcmp(in.file + fl - 4, ".xpi") != 0 && strcmp(in.file + fl - 4, ".crx") != 0) abort();
        for (size_t i = 0; i + 4 < fl; ++i)
            if (!stem_char((unsigned char)in.file[i])) abort();
        if (strnlen(in.name, sizeof in.name) >= sizeof in.name) abort();
        for (size_t i = 0, l = strlen(in.name), k; i < l; i += k) {
            uint32_t cp = 0;
            k = u8_decode(in.name + i, l - i, &cp);
            if (k == 0 || u8_is_hidden(cp)) abort();
        }
        if (strnlen(in.perms, sizeof in.perms) >= sizeof in.perms) abort();
        for (const unsigned char *p = (const unsigned char *)in.perms; *p; ++p)
            if (*p < 0x20 || *p >= 0x7f) abort();
        if (in.manifest_version != 2 && in.manifest_version != 3) abort();
    }
    char *s = (char *)malloc(size + 1);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    s[size] = '\0';
    (void)xi_offer(s, s);
    (void)xi_offer(NULL, s);
    (void)xi_offer(s, NULL);
    free(s);
    return 0;
}
