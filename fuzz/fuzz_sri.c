/* sri: no crash; a matching sha512 beside anything weaker admits, and a broken sha512 beside anything weaker refuses. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "sri.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    static const char GOOD[] = " sha512-+uuYUxxe7oWIShQrWEmMn/fixz/rxDP4qcAZddXLDM3nN8/tpk1ZC2jXQk6N+mXE65jwfzNVUJL/qjA3y9KbuQ==", BROKEN[] = " sha512-AAAA";
    if (size > 8192) return 0;
    char *b = (char *)calloc(size + sizeof GOOD + sizeof BROKEN, 1);
    if (b == NULL) return 0;
    if (size > 0) memcpy(b, data, size);
    (void)sri_hash_ok(b, size, data, size);
    const size_t n = strlen(b);
    const int names512 = strstr(b, "512-") != NULL;
    (void)sri_ok(b, "alert(1)", 8);
    memcpy(b + n, GOOD, sizeof GOOD);
    if (!sri_ok(b, "alert(1)", 8)) abort();
    if (sri_ok(b, "alert(2)", 8)) abort();
    memcpy(b + n, BROKEN, sizeof BROKEN);
    if (!names512 && sri_ok(b, "alert(1)", 8)) abort();
    free(b);
    return 0;
}
