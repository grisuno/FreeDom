/* csp: no crash; a policy added to a list never turns a refusal into a grant, and one that forbids
 * scripts always refuses. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "csp.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    static const char OPEN[] = ",img-src *", SHUT[] = ",script-src 'none'";
    if (size > 65536) return 0;
    char *b = (char *)malloc(size + sizeof SHUT);
    if (b == NULL) return 0;
    if (size > 0) memcpy(b, data, size);
    int alone = csp_inline_attr_ok(b, size);
    memcpy(b + size, OPEN, sizeof OPEN);
    if (csp_inline_attr_ok(b, size + sizeof OPEN - 1) != alone) abort();
    memcpy(b + size, SHUT, sizeof SHUT);
    if (csp_inline_attr_ok(b, size + sizeof SHUT - 1)) abort();
    b[size] = '\0';
    (void)csp_headers_inline_attr_ok(b);
    free(b);
    return 0;
}
