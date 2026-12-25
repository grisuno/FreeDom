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

/* Memory the page asked for and never wrote reads as zeros: a texture, a renderbuffer the page's own masks
 * would have kept from being cleared, and a copy that reaches past the framebuffer. */
static void test_storage_starts_empty(void **state) {
    (void)state;
    gpu_client *g = gpu_client_new(NULL);
    sbuf s;
    glw_reply rp[7];
    begin(&s, 2, 4, 4);
    OP(&s, GLW_CLEAR_COLOR, fb(1), fb(1), fb(1), fb(1)); OP(&s, GLW_CLEAR, 0x4000);
    OP(&s, GLW_COLOR_MASK, 0, 0, 0, 0); OP(&s, GLW_ENABLE, 0x0C11);
    OP(&s, GLW_CREATE_FRAMEBUFFER, 1); OP(&s, GLW_CREATE_RENDERBUFFER, 1); OP(&s, GLW_CREATE_TEXTURE, 1);
    OP(&s, GLW_BIND_RENDERBUFFER, 0x8D41, 1); OP(&s, GLW_RENDERBUFFER_STORAGE, 0x8D41, 0x8058, 64, 64);
    OP(&s, GLW_BIND_TEXTURE, 0x0DE1, 1);
    OP(&s, GLW_COPY_TEX_IMAGE_2D, 0x0DE1, 0, 0x1908, 3, 3, 64, 64);
    OP(&s, GLW_BIND_FRAMEBUFFER, 0x8D40, 1);
    OP(&s, GLW_FRAMEBUFFER_RENDERBUFFER, 0x8D40, 0x8CE0, 0x8D41, 1);
    OP(&s, GLW_CHECK_FRAMEBUFFER, 0x8D40);
    OP(&s, GLW_READ_PIXELS, 0, 0, 64, 64);
    OP(&s, GLW_FRAMEBUFFER_TEXTURE_2D, 0x8D40, 0x8CE0, 0x0DE1, 1, 0);
    OP(&s, GLW_READ_PIXELS, 0, 0, 1, 1);
    OP(&s, GLW_READ_PIXELS, 1, 0, 63, 64);
    OP(&s, GLW_CREATE_TEXTURE, 2); OP(&s, GLW_BIND_TEXTURE, 0x8C1A, 2);
    OP(&s, GLW_TEX_STORAGE_3D, 0x8C1A, 2, 0x8058, 32, 32, 3);
    OP(&s, GLW_FRAMEBUFFER_TEXTURE_LAYER, 0x8D40, 0x8CE0, 2, 1, 2);
    OP(&s, GLW_READ_PIXELS, 0, 0, 16, 16);
    OP(&s, GLW_TEX_STORAGE_3D, 0x8C1A, 1, 0x8058, 32, 32, 3);      /* it is immutable now */
    OP0(&s, GLW_GET_ERROR);
    OP0(&s, GLW_GET_ERROR);
    gpu_status st = run(g, &s, rp, 7);
    if (st == GPU_NO_GPU) { gpu_client_free(g); skip(); }
    assert_int_equal(st, GPU_OK);
    assert_int_equal(rp[0].value, 0x8CD5);
    static const uint8_t white[4] = { 255, 255, 255, 255 };
    for (uint32_t i = 0; i < rp[1].blob_len; ++i) assert_int_equal(rp[1].blob[i], 0);
    assert_memory_equal(rp[2].blob, white, 4);                   /* the one pixel inside the canvas */
    for (uint32_t i = 0; i < rp[3].blob_len; ++i) assert_int_equal(rp[3].blob[i], 0);
    for (uint32_t i = 0; i < rp[4].blob_len; ++i) assert_int_equal(rp[4].blob[i], 0);
    assert_int_equal(rp[5].value, 0x0502);
    assert_int_equal(rp[6].value, 0);
    gpu_client_free(g);
}

/* A vertex shader doubles two numbers into a buffer; the page reads them back. What feedback writes
 * cannot be read, replaced or fed to the same draw while it runs. */
static void test_transform_feedback(void **state) {
    (void)state;
    static const char VS[] = "#version 300 es\nin float a; out float b; void main(){ b=a*2.0; gl_Position=vec4(0.0,0.0,0.0,1.0); gl_PointSize=1.0; }";
    static const char FS[] = "#version 300 es\nprecision mediump float; out vec4 o; void main(){ o=vec4(1.0); }";
    static const float in[2] = { 3, 5 };
    gpu_client *g = gpu_client_new(NULL);
    assert_non_null(g);
    sbuf s;
    glw_reply rp[8];
    begin(&s, 2, 4, 4);
    OP(&s, GLW_CREATE_SHADER, 1, 0x8B31); OPB(&s, GLW_SHADER_SOURCE, VS, sizeof VS - 1, 1); OP(&s, GLW_COMPILE_SHADER, 1);
    OP(&s, GLW_CREATE_SHADER, 2, 0x8B30); OPB(&s, GLW_SHADER_SOURCE, FS, sizeof FS - 1, 2); OP(&s, GLW_COMPILE_SHADER, 2);
    OP(&s, GLW_CREATE_PROGRAM, 1); OP(&s, GLW_ATTACH_SHADER, 1, 1); OP(&s, GLW_ATTACH_SHADER, 1, 2);
    OPB(&s, GLW_BIND_ATTRIB_LOCATION, "a", 1, 1, 0);
    OPB(&s, GLW_TFB_VARYINGS, "b", 2, 1, 0x8C8C, 1);
    OP(&s, GLW_LINK_PROGRAM, 1); OP(&s, GLW_USE_PROGRAM, 1);
    OP(&s, GLW_GET_TFB_VARYING, 1, 0);
    OP(&s, GLW_CREATE_BUFFER, 1); OP(&s, GLW_BIND_BUFFER, 0x8892, 1);
    OPB(&s, GLW_BUFFER_DATA, in, sizeof in, 0x8892, 0x88E4, sizeof in);
    OP(&s, GLW_VERTEX_ATTRIB_POINTER, 0, 1, 0x1406, 0, 0, 0); OP(&s, GLW_ENABLE_VAA, 0);
    OP(&s, GLW_CREATE_BUFFER, 2); OP(&s, GLW_CREATE_TFB, 1); OP(&s, GLW_BIND_TFB, 1);
    OP(&s, GLW_BIND_BUFFER_BASE, 0x8C8E, 0, 2);
    OP(&s, GLW_BUFFER_DATA, 0x8C8E, 0x88E9, 8);
    OP(&s, GLW_CREATE_QUERY, 1); OP(&s, GLW_BEGIN_QUERY, 0x8C88, 1);
    OP(&s, GLW_BEGIN_TFB, 0);
    OP(&s, GLW_DRAW_ARRAYS, 0, 0, 2);
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_BUFFER_DATA, 0x8C8E, 0x88E9, 4);        /* the buffer being written */
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_GET_BUFFER_SUB_DATA, 0x8C8E, 0, 8);
    OP0(&s, GLW_GET_ERROR);
    OP0(&s, GLW_END_TFB); OP(&s, GLW_END_QUERY, 0x8C88);
    OP(&s, GLW_GET_QUERY_RESULT, 1);
    OP(&s, GLW_GET_BUFFER_SUB_DATA, 0x8C8E, 0, 8);
    OP(&s, GLW_GET_BUFFER_SUB_DATA, 0x8C8E, 4, 8);     /* past its end */
    gpu_status st = run(g, &s, rp, 8);
    if (st == GPU_NO_GPU) { gpu_client_free(g); skip(); }
    assert_int_equal(st, GPU_OK);
    assert_int_equal(rp[0].value, 1);
    assert_int_equal(rp[0].blob_len, 5);
    assert_int_equal(rp[0].blob[4], 'b');
    assert_int_equal(rp[1].value, 0);
    assert_int_equal(rp[2].value, 0x0502);
    assert_int_equal(rp[3].blob_len, 0);
    assert_int_equal(rp[4].value, 0x0502);
    assert_int_equal(rp[5].value, 2);
    assert_int_equal(rp[6].blob_len, 8);
    float out[2];
    memcpy(out, rp[6].blob, sizeof out);
    assert_true(out[0] == 6.0f && out[1] == 10.0f);
    assert_int_equal(rp[7].value, -1);
    /* the source of the draw is also where feedback writes */
    begin(&s, 2, 4, 4);
    OP0(&s, GLW_GET_ERROR);
    OP(&s, GLW_BIND_BUFFER_BASE, 0x8C8E, 0, 1);
    OP(&s, GLW_BEGIN_TFB, 0);
    OP(&s, GLW_DRAW_ARRAYS, 0, 0, 2);
    OP0(&s, GLW_GET_ERROR);
    OP0(&s, GLW_END_TFB);
    assert_int_equal(run(g, &s, rp, 2), GPU_OK);
    assert_int_equal(rp[0].value, 0x0501);
    assert_int_equal(rp[1].value, 0x0502);
    gpu_client_free(g);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_transform_feedback),
        cmocka_unit_test(test_triangle_pixels),
        cmocka_unit_test(test_client_memory_paths_refused),
        cmocka_unit_test(test_draw_work_bounded),
        cmocka_unit_test(test_storage_starts_empty),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
