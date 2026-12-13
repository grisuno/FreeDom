#ifndef FREEDOM_VIDEO_SCAN_H
#define FREEDOM_VIDEO_SCAN_H

#ifdef __cplusplus
#error "freedom is pure C11"
#endif

#include <stddef.h>

#define VSC_URL_MAX 2048

/* First `.m3u8` (else `.mp4`) URL written in a document's bytes, scripts included: a player page
 * names its stream long before its script builds a <video>. 1 and out (NUL-terminated), 0 when
 * there is none or it does not fit. */
int vsc_document(const char *body, size_t blen, char *out, size_t outsz);

#endif /* FREEDOM_VIDEO_SCAN_H */
