/* test_gpu_proc -- the confined GPU process runs a real WebGL stream (spec/webgl.md). Skips when
 * the host has no usable driver (GPU_NO_GPU), which is itself the fail-closed answer. */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "gl_wire.h"
#include "gpu_proc.h"

typedef struct sbuf { uint8_t *b; size_t n, cap; } sbuf;

static void begin(sbuf *s, uint32_t ctx, uint32_t w, uint32_t h) {
    glw_hdr H = { ctx, w, h, GLW_FLAG_ALPHA };
    s->cap = 256; s->b = malloc(s->cap); assert_non_null(s->b);
    glw_write_hdr(s->b, &H); s->n = GLW_HDR_BYTES;
}
#define OP(s, op, ...) do { uint32_t a_[] = { __VA_ARGS__ }; \
    assert_int_equal(glw_append(&(s)->b, &(s)->n, &(s)->cap, op, a_, sizeof a_ / 4, NULL, 0), GLW_OK); } while (0)
#define OPB(s, op, blob, bl, ...) do { uint32_t a_[] = { __VA_ARGS__ }; \
    assert_int_equal(glw_append(&(s)->b, &(s)->n, &(s)->cap, op, a_, sizeof a_ / 4, blob, bl), GLW_OK); } while (0)
#define OP0(s, op) assert_int_equal(glw_append(&(s)->b, &(s)->n, &(s)->cap, op, NULL, 0, NULL, 0), GLW_OK)

static uint32_t fb(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }

static gpu_status run(gpu_client *g, sbuf *s, glw_reply *out, size_t nout) {
    uint8_t *r = NULL; size_t rl = 0;
    gpu_status st = gpu_client_exec(g, s->b, s->n, &r, &rl);
    free(s->b);
    s->b = NULL;
    if (st == GPU_OK) {
        static uint8_t *keep[8]; static int ki;
        free(keep[ki & 7]); keep[ki++ & 7] = r;   /* replies point into r: keep it for the test */
        size_t pos = 0;
        for (size_t i = 0; i < nout; ++i) assert_int_equal(glw_reply_next(r, rl, &pos, &out[i]), 1);
    }
    return st;
}

static void test_triangle_pixels(void **state) {
    (void)state;
    gpu_client *g = gpu_client_new(NULL);
    assert_non_null(g);
    static const char VS[] = "attribute vec2 p; void main(){ gl_Position=vec4(p,0.0,1.0); }";
    static const char FS[] = "precision mediump float; uniform vec4 col; void main(){ gl_FragColor=col; }";
    float tri[6] = { -1, -1, 3, -1, -1, 3 };   /* covers the whole canvas... */
    float half[6] = { -1, -1, 0, -1, -1, 0 };  /* ...and this one only the lower-left corner */
    float red[4] = { 1, 0, 0, 1 };
    sbuf s;
    begin(&s, 0, 8, 8);
    OP(&s, GLW_CREATE_SHADER, 1, 0x8B31); OPB(&s, GLW_SHADER_SOURCE, VS, sizeof VS - 1, 1); OP(&s, GLW_COMPILE_SHADER, 1);
    OP(&s, GLW_CREATE_SHADER, 2, 0x8B30); OPB(&s, GLW_SHADER_SOURCE, FS, sizeof FS - 1, 2); OP(&s, GLW_COMPILE_SHADER, 2);
    OP(&s, GLW_CREATE_PROGRAM, 1); OP(&s, GLW_ATTACH_SHADER, 1, 1); OP(&s, GLW_ATTACH_SHADER, 1, 2);
    OPB(&s, GLW_BIND_ATTRIB_LOCATION, "p", 1, 1, 0);
    OP(&s, GLW_LINK_PROGRAM, 1);
    OP(&s, GLW_GET_PROGRAM_PARAM, 1, 0x8B82);                 /* LINK_STATUS */
    OP(&s, GLW_USE_PROGRAM, 1);
    OPB(&s, GLW_GET_UNIFORM_LOCATION, "col", 3, 1, 7);
    OP(&s, GLW_CREATE_BUFFER, 1); OP(&s, GLW_BIND_BUFFER, 0x8892, 1);
    OPB(&s, GLW_BUFFER_DATA, half, sizeof half, 0x8892, 0x88E4, sizeof half);
    OP(&s, GLW_VERTEX_ATTRIB_POINTER, 0, 2, 0x1406, 0, 0, 0); OP(&s, GLW_ENABLE_VAA, 0);
    OP(&s, GLW_CLEAR_COLOR, fb(0), fb(0), fb(1), fb(1)); OP(&s, GLW_CLEAR, 0x4000);
    OPB(&s, GLW_UNIFORM, red, sizeof red, 7, GLW_U4F, 1, 0);
    OP(&s, GLW_DRAW_ARRAYS, 4, 0, 3);
    OP0(&s, GLW_GET_ERROR);
    OP0(&s, GLW_PRESENT);
    glw_reply rp[4];
    gpu_status st = run(g, &s, rp, 4);
    if (st == GPU_NO_GPU) { gpu_client_free(g); skip(); }
    assert_int_equal(st, GPU_OK);
    assert_int_equal(rp[0].value, 1);      /* linked */
    assert_int_equal(rp[1].value, 1);      /* uniform exists */
    assert_int_equal(rp[2].value, 0);      /* no error */
    assert_int_equal(rp[3].blob_len, 8 * 8 * 4);
    const uint8_t *px = rp[3].blob;        /* top row first */
    const uint8_t *tl = px, *bl = px + (7 * 8 + 0) * 4;
    assert_int_equal(tl[0], 0);   assert_int_equal(tl[2], 255);   /* top-left: the clear (blue) */
    assert_int_equal(bl[0], 255); assert_int_equal(bl[2], 0);     /* bottom-left: the triangle */
    assert_int_equal(bl[3], 255);

    /* the same context persists between calls: redraw full-canvas, read back via readPixels */
    begin(&s, 0, 8, 8);
    OPB(&s, GLW_BUFFER_DATA, tri, sizeof tri, 0x8892, 0x88E4, sizeof tri);
    OP(&s, GLW_DRAW_ARRAYS, 4, 0, 3);
    OP(&s, GLW_READ_PIXELS, 7, 7, 1, 1);
    assert_int_equal(run(g, &s, rp, 1), GPU_OK);
    assert_int_equal(rp[0].blob_len, 4);
    assert_int_equal(rp[0].blob[0], 255);
    gpu_client_free(g);
}

/* GLES would read client memory where WebGL forbids it: refused with INVALID_OPERATION and the
 * process keeps serving. */
static void test_client_memory_paths_refused(void **state) {
    (void)state;
    gpu_client *g = gpu_client_new(NULL);
    sbuf s;
    glw_reply rp[3];
    begin(&s, 1, 4, 4);
    OP(&s, GLW_BIND_BUFFER, 0x8892, 0);
    OP(&s, GLW_VERTEX_ATTRIB_POINTER, 0, 2, 0x1406, 0, 0, 64);   /* no buffer: a pointer in GLES */
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_ENABLE_VAA, 3);                                   /* enabled, never backed */
    OP(&s, GLW_DRAW_ARRAYS, 4, 0, 3);
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_DRAW_ELEMENTS, 4, 3, 0x1403, 0);                  /* no element buffer */
    OP0(&s, GLW_GET_ERROR);
    gpu_status st = run(g, &s, rp, 3);
    if (st == GPU_NO_GPU) { gpu_client_free(g); skip(); }
    assert_int_equal(st, GPU_OK);
    assert_int_equal(rp[0].value, 0x0502);
    assert_int_equal(rp[1].value, 0x0502);
    assert_int_equal(rp[2].value, 0x0502);
    /* an id the page never created */
    begin(&s, 1, 4, 4);
    OP(&s, GLW_USE_PROGRAM, 99);
    OP0(&s, GLW_GET_ERROR);
    assert_int_equal(run(g, &s, rp, 1), GPU_OK);
    assert_int_equal(rp[0].value, 0x0502);
    /* a malformed stream never reaches the process */
    uint8_t junk[GLW_HDR_BYTES + 3] = { 0 };
    uint8_t *r = NULL; size_t rl = 0;
    assert_int_equal(gpu_client_exec(g, junk, sizeof junk, &r, &rl), GPU_BAD_STREAM);
    gpu_client_free(g);
}


/* One draw cannot pin the GPU: count x instances past GLW_MAX_DRAW is refused (OUT_OF_MEMORY). */
static void test_draw_work_bounded(void **state) {
    (void)state;
    gpu_client *g = gpu_client_new(NULL);
    assert_non_null(g);
    sbuf s;
    begin(&s, 0, 4, 4);
    OP(&s, GLW_DRAW_ARRAYS_INSTANCED, 0, 0, 1u << 13, (GLW_MAX_DRAW >> 13) + 1u);
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_DRAW_ARRAYS, 0, 0, GLW_MAX_DRAW + 1u);
    OP0(&s, GLW_GET_ERROR);
    glw_reply rp[2];
    gpu_status st = run(g, &s, rp, 2);
    if (st == GPU_NO_GPU) { gpu_client_free(g); skip(); }
    assert_int_equal(st, GPU_OK);
    assert_int_equal(rp[0].value, 0x0505);
    assert_int_equal(rp[1].value, 0x0505);
    gpu_client_free(g);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_triangle_pixels),
        cmocka_unit_test(test_client_memory_paths_refused),
        cmocka_unit_test(test_draw_work_bounded),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
