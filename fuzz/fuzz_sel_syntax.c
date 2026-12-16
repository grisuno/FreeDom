/* sel_syntax (spec/sel_syntax.md) over hostile selector strings. Oracles: reads stay in s[0,n)
 * (the copy is exactly n bytes, ASan catches any overread); an accepted list stays valid with ",*"
 * appended unless it ends inside an open construct, and never survives a leading ",". */
#include "sel_syntax.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size > 4096) return 0;
    char *s = (char *)malloc(size ? size : 1);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    int ok = sx_valid(s, size);
    char *t = (char *)malloc(size + 2);
    if (t != NULL) {
        t[0] = ',';
        memcpy(t + 1, data, size);
        if (sx_valid(t, size + 1)) abort();
        int closed = 1;                       /* no open string/bracket/paren/comment/escape at the end */
        {
            int par = 0, br = 0, q = 0, cm = 0;
            for (size_t i = 0; i < size; i++) {
                char c = s[i];
                if (cm) { if (c == '*' && i + 1 < size && s[i + 1] == '/') { cm = 0; i++; } continue; }
                if (q) { if (c == '\\') { i++; continue; } if (c == q) q = 0; continue; }
                if (c == '\\') { if (i + 1 >= size) closed = 0; i++; continue; }
                if (c == '/' && i + 1 < size && s[i + 1] == '*') { cm = 1; i++; continue; }
                if (c == '"' || c == '\'') q = c;
                else if (c == '(') par++; else if (c == ')') par--;
                else if (c == '[') br++; else if (c == ']') br--;
            }
            if (par > 0 || br > 0 || q || cm) closed = 0;
        }
        if (ok && closed) {
            memcpy(t, data, size);
            t[size] = ',';
            t[size + 1] = '*';
            if (!sx_valid(t, size + 2)) abort();
        }
        free(t);
    }
    free(s);
    return 0;
}
