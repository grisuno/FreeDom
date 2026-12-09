/* fuzz_gl_wire -- hostile WebGL command streams (spec/webgl.md). Oracle: a stream glw_check
 * accepts decodes record by record, and re-encoding every record with glw_append reproduces the
 * input byte for byte (nothing the decoder accepted is lost or invented); every blob lies inside
 * the input. Replies: the reply decoder never reads out of bounds. */
#include "gl_wire.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    uint32_t q = 0;
    if (glw_check(data, size, &q) == GLW_OK) {
        uint8_t *b = (uint8_t *)malloc(GLW_HDR_BYTES);
        if (b == NULL) return 0;
        memcpy(b, data, GLW_HDR_BYTES);
        size_t n = GLW_HDR_BYTES, cap = GLW_HDR_BYTES, pos = GLW_HDR_BYTES;
        glw_cmd c;
        uint32_t seen = 0;
        int r;
        while ((r = glw_next(data, size, &pos, &c)) == 1) {
            if (c.blob_len && (c.blob < data || c.blob + c.blob_len > data + size)) abort();
            if (glw_is_query(c.op)) ++seen;
            if (glw_append(&b, &n, &cap, c.op, c.a, c.nargs, c.blob, c.blob_len) != GLW_OK) abort();
        }
        if (r != 0 || seen != q || n != size || memcmp(b, data, size) != 0) abort();
        free(b);
    }
    size_t pos = 0;
    glw_reply rp;
    while (glw_reply_next(data, size, &pos, &rp) == 1)
        if (rp.blob_len && (rp.blob < data || rp.blob + rp.blob_len > data + size)) abort();
    return 0;
}
