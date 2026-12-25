/* fuzz_gpu_exec -- the GPU process's executor against hostile, well-formed WebGL streams
 * (spec/webgl.md). A compromised worker can send any stream glw_check accepts; the executor must
 * then run it on the real driver without crashing, hanging or reading client memory, and answer
 * exactly one reply per query, in order. One executor lives across inputs so GL state (objects,
 * bindings, programs) accumulates as it would over a page's life. Canvas sizes are clamped to keep
 * each run fast; the seed (a full lit triangle) is written by LLVMFuzzerInitialize. */
#include "gl_wire.h"
#include "gpu_proc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

static gpu_exec *g_x;

static void add(uint8_t **b, size_t *n, size_t *cap, uint16_t op, const uint32_t *a, uint16_t na,
                const void *blob, uint32_t bl) {
    if (glw_append(b, n, cap, op, a, na, (const uint8_t *)blob, bl) != GLW_OK) abort();
}

static void write_seed(const char *dir, int feedback) {
    char path[256];
    snprintf(path, sizeof path, "%s/%s", dir, feedback ? "feedback" : "triangle");
    struct stat sb;
    if (stat(path, &sb) == 0) return;
    (void)mkdir(dir, 0700);
    static const char VS[] = "attribute vec2 p; void main(){ gl_Position=vec4(p,0.0,1.0); }";
    static const char FS[] = "precision mediump float; uniform vec4 col; void main(){ gl_FragColor=col; }";
    float tri[6] = { -1, -1, 1, -1, -1, 1 }, red[4] = { 1, 0, 0, 1 };
    size_t cap = 64, n = GLW_HDR_BYTES;
    uint8_t *b = (uint8_t *)malloc(cap);
    if (b == NULL) abort();
    glw_hdr h = { 0, 8, 8, GLW_FLAG_ALPHA | GLW_FLAG_DEPTH };
    glw_write_hdr(b, &h);
#define A(...) (const uint32_t[]){ __VA_ARGS__ }, (uint16_t)(sizeof (const uint32_t[]){ __VA_ARGS__ } / 4)
    add(&b, &n, &cap, GLW_CREATE_SHADER, A(1, 0x8B31), NULL, 0);
    add(&b, &n, &cap, GLW_SHADER_SOURCE, A(1), VS, sizeof VS - 1);
    add(&b, &n, &cap, GLW_COMPILE_SHADER, A(1), NULL, 0);
    add(&b, &n, &cap, GLW_CREATE_SHADER, A(2, 0x8B30), NULL, 0);
    add(&b, &n, &cap, GLW_SHADER_SOURCE, A(2), FS, sizeof FS - 1);
    add(&b, &n, &cap, GLW_COMPILE_SHADER, A(2), NULL, 0);
    add(&b, &n, &cap, GLW_CREATE_PROGRAM, A(1), NULL, 0);
    add(&b, &n, &cap, GLW_ATTACH_SHADER, A(1, 1), NULL, 0);
    add(&b, &n, &cap, GLW_ATTACH_SHADER, A(1, 2), NULL, 0);
    add(&b, &n, &cap, GLW_BIND_ATTRIB_LOCATION, A(1, 0), "p", 1);
    if (feedback) add(&b, &n, &cap, GLW_TFB_VARYINGS, A(1, 0x8C8C, 1), "gl_Position", sizeof "gl_Position");
    add(&b, &n, &cap, GLW_LINK_PROGRAM, A(1), NULL, 0);
    add(&b, &n, &cap, GLW_USE_PROGRAM, A(1), NULL, 0);
    add(&b, &n, &cap, GLW_GET_UNIFORM_LOCATION, A(1, 7), "col", 3);
    add(&b, &n, &cap, GLW_CREATE_BUFFER, A(1), NULL, 0);
    add(&b, &n, &cap, GLW_BIND_BUFFER, A(0x8892, 1), NULL, 0);
    add(&b, &n, &cap, GLW_BUFFER_DATA, A(0x8892, 0x88E4, sizeof tri), tri, sizeof tri);
    add(&b, &n, &cap, GLW_VERTEX_ATTRIB_POINTER, A(0, 2, 0x1406, 0, 0, 0), NULL, 0);
    add(&b, &n, &cap, GLW_ENABLE_VAA, A(0), NULL, 0);
    add(&b, &n, &cap, GLW_UNIFORM, A(7, GLW_U4F, 1, 0), red, sizeof red);
    if (feedback) {
        add(&b, &n, &cap, GLW_CREATE_BUFFER, A(2), NULL, 0);
        add(&b, &n, &cap, GLW_CREATE_TFB, A(1), NULL, 0);
        add(&b, &n, &cap, GLW_BIND_TFB, A(1), NULL, 0);
        add(&b, &n, &cap, GLW_BIND_BUFFER_BASE, A(0x8C8E, 0, 2), NULL, 0);
        add(&b, &n, &cap, GLW_BUFFER_DATA, A(0x8C8E, 0x88E9, 48), NULL, 0);
        add(&b, &n, &cap, GLW_CREATE_QUERY, A(1), NULL, 0);
        add(&b, &n, &cap, GLW_BEGIN_QUERY, A(0x8C88, 1), NULL, 0);
        add(&b, &n, &cap, GLW_BEGIN_TFB, A(4), NULL, 0);
    }
    add(&b, &n, &cap, GLW_DRAW_ARRAYS, A(4, 0, 3), NULL, 0);
    if (feedback) {
        add(&b, &n, &cap, GLW_PAUSE_TFB, NULL, 0, NULL, 0);
        add(&b, &n, &cap, GLW_RESUME_TFB, NULL, 0, NULL, 0);
        add(&b, &n, &cap, GLW_END_TFB, NULL, 0, NULL, 0);
        add(&b, &n, &cap, GLW_END_QUERY, A(0x8C88), NULL, 0);
        add(&b, &n, &cap, GLW_GET_QUERY_RESULT, A(1), NULL, 0);
        add(&b, &n, &cap, GLW_GET_BUFFER_SUB_DATA, A(0x8C8E, 0, 48), NULL, 0);
        add(&b, &n, &cap, GLW_GET_TFB_VARYING, A(1, 0), NULL, 0);
    }
    add(&b, &n, &cap, GLW_GET_ERROR, NULL, 0, NULL, 0);
    add(&b, &n, &cap, GLW_READ_PIXELS, A(0, 0, 8, 8), NULL, 0);
    add(&b, &n, &cap, GLW_PRESENT, NULL, 0, NULL, 0);
#undef A
    FILE *f = fopen(path, "wb");
    if (f != NULL) { (void)fwrite(b, 1, n, f); fclose(f); }
    free(b);
}

int LLVMFuzzerInitialize(int *argc, char ***argv) {
    (void)argc; (void)argv;
    const char *dir = getenv("GPU_FUZZ_CORPUS");
    for (int k = 0; k < 2; ++k) write_seed(dir != NULL ? dir : "build/corpus_gpu", k);
    g_x = gpu_exec_open();
    if (g_x == NULL) fprintf(stderr, "fuzz_gpu_exec: no GPU on this host; inputs only checked\n");
    return 0;
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    uint32_t q = 0;
    if (size < GLW_HDR_BYTES || size > (1u << 20) || glw_check(data, size, &q) != GLW_OK) return 0;
    uint8_t *s = (uint8_t *)malloc(size);
    if (s == NULL) return 0;
    memcpy(s, data, size);
    glw_hdr h;
    if (glw_read_hdr(s, size, &h) != GLW_OK) { free(s); return 0; }
    h.w = h.w % 64u + 1u;   /* keep each run small; the size path itself is covered by gl_wire */
    h.h = h.h % 64u + 1u;
    h.ctx %= 4u;
    glw_write_hdr(s, &h);
    if (g_x != NULL) {
        uint8_t *r = NULL;
        size_t rn = 0, rc = 0;
        if (gpu_exec_run(g_x, s, size, &r, &rn, &rc) == 0) {
            size_t pos = 0;
            glw_reply rp;
            uint32_t got = 0;
            int64_t last = -1;
            int k;
            while ((k = (rn == 0 ? 0 : glw_reply_next(r, rn, &pos, &rp))) == 1) {
                if ((int64_t)rp.seq <= last) { fprintf(stderr, "oracle: seq %u after %lld\n", rp.seq, (long long)last); abort(); }
                last = rp.seq;
                ++got;
            }
            if (k != 0 || got != q) {
                fprintf(stderr, "oracle: k=%d got=%u queries=%u reply_bytes=%zu\n", k, got, q, rn);
                abort();
            }
        }
        free(r);
    }
    free(s);
    return 0;
}
