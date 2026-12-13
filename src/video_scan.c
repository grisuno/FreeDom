/*
 * video_scan -- the stream a document names (spec/video_pick.md). Pure.
 */
#include "video_scan.h"

#include <string.h>

/* Scans a body buffer for `.m3u8` (HLS) or `.mp4` (progressive) video URLs.
 * Writes the first found URL into `out` (bounded by `outsz`). Prefers .m3u8
 * over .mp4. Returns 1 if found, 0 otherwise. */
int vsc_document(const char *body, size_t blen, char *out, size_t outsz) {
    if (body == NULL || blen == 0 || out == NULL || outsz == 0) return 0;
    out[0] = '\0';
    const char *end = body + blen;
    static const char *exts[] = {".m3u8", ".mp4"};
    static const size_t extlens[] = {5, 4};
    for (int ei = 0; ei < 2; ei++) {
        const char *marker = exts[ei];
        size_t mlen = extlens[ei];
        for (const char *p = body; p + mlen <= end; ++p) {
            if (memcmp(p, marker, mlen) == 0) {
                const char *url_start = p;
                while (url_start > body && url_start[-1] != '\'' && url_start[-1] != '"'
                       && url_start[-1] != ' ' && url_start[-1] != '>' && url_start[-1] != '<'
                       && url_start[-1] != ')' && url_start[-1] != '}' && url_start[-1] != ']'
                       && url_start[-1] != ';' && url_start[-1] != ',' && url_start[-1] != '\n'
                       && url_start[-1] != '\r' && url_start[-1] != '\t')
                    --url_start;
                const char *url_end = p + mlen;
                while (url_end < end && *url_end != '\'' && *url_end != '"'
                       && *url_end != ' ' && *url_end != '>' && *url_end != '<'
                       && *url_end != ')' && *url_end != '}' && *url_end != ']'
                       && *url_end != ';' && *url_end != ',' && *url_end != '\n'
                       && *url_end != '\r' && *url_end != '\t')
                    ++url_end;
                size_t ulen = (size_t)(url_end - url_start);
                if (ulen > 0 && ulen + 1 <= outsz) {
                    memcpy(out, url_start, ulen);
                    out[ulen] = '\0';
                    return 1;
                }
            }
        }
    }
    return 0;
}
