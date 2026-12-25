/* libFuzzer harness for the webfont lookahead scanner (spec/webfont.md). The
 * scanned CSS is hostile remote content read on the TRUSTED side: arbitrary
 * bytes must never crash/leak/UB, the ref cap must hold, and no I/O may ever
 * happen. */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "webfont.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    wf_list l;
    size_t kn = 0;
    (void)wf_weights_used((const char *)data, size);
    char *only = wf_only_faces((const char *)data, size, &kn);
    if (wf_scan((const char *)data, size, &l) == 0) {
        wf_list k;
        if (only != NULL && wf_scan(only, kn, &k) == 0) {      /* the same faces, from less text */
            if (k.count != l.count) __builtin_trap();
            wf_list_free(&k);
        }
        if (l.count > WF_MAX_REFS) __builtin_trap();
        for (size_t i = 0; i < l.count; ++i) {
            if (l.refs[i].family[WF_FAMILY_MAX - 1] != '\0') __builtin_trap();
            if (l.refs[i].url[WF_URL_MAX - 1] != '\0') __builtin_trap();
            if (l.refs[i].format[WF_FORMAT_MAX - 1] != '\0') __builtin_trap();
        }
        wf_list_free(&l);
    }
    free(only);
    /* What is told once is never told again, and it scans to the faces the input had. */
    static wf_seen seen;
    char *out = NULL, *again = NULL;
    memset(&seen, 0, sizeof seen);
    size_t n = wf_new_faces((const char *)data, size, &seen, &out);
    if (n >= WF_NEW_MAX_BYTES || seen.n > WF_SEEN_MAX || (n > 0) != (out != NULL)) __builtin_trap();
    if (out != NULL && out[n] != '\0') __builtin_trap();
    if (n > 0 && wf_new_faces(out, n, &seen, &again) != 0 && seen.n < WF_SEEN_MAX) __builtin_trap();
    free(out);
    free(again);
    return 0;
}
