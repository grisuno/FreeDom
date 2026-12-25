/* test_gl_wire -- CMocka suite for the WebGL command stream codec (spec/webgl.md). */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "gl_wire.h"

typedef struct sbuf { uint8_t *b; size_t n, cap; } sbuf;

static void put(sbuf *s, uint16_t op, const uint32_t *a, uint16_t na, const void *blob, uint32_t bl) {
    assert_int_equal(glw_append(&s->b, &s->n, &s->cap, op, a, na, blob, bl), GLW_OK);
}

static void hdr(sbuf *s, uint32_t ctx, uint32_t w, uint32_t h) {
    glw_hdr H = { ctx, w, h, GLW_FLAG_WEBGL2 | GLW_FLAG_ALPHA };
    uint8_t raw[GLW_HDR_BYTES];
    glw_write_hdr(raw, &H);
    s->cap = 64; s->b = malloc(s->cap); assert_non_null(s->b);
    memcpy(s->b, raw, sizeof raw); s->n = sizeof raw;
}

/* A triangle program round-trips: records decode in order with their args and blobs. */
static void test_roundtrip_triangle(void **state) {
    (void)state;
    sbuf s = { 0 };
    hdr(&s, 0, 300, 150);
    static const char vs[] = "attribute vec2 p; void main(){ gl_Position=vec4(p,0.,1.); }";
    float tri[6] = { 0, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f };
    uint32_t a[4];
    a[0] = 1; a[1] = 0x8B31; put(&s, GLW_CREATE_SHADER, a, 2, NULL, 0);
    a[0] = 1; put(&s, GLW_SHADER_SOURCE, a, 1, vs, (uint32_t)strlen(vs));
    a[0] = 1; put(&s, GLW_CREATE_BUFFER, a, 1, NULL, 0);
    a[0] = 0x8892; a[1] = 1; put(&s, GLW_BIND_BUFFER, a, 2, NULL, 0);
    a[0] = 0x8892; a[1] = 0x88E4; a[2] = sizeof tri; put(&s, GLW_BUFFER_DATA, a, 3, tri, sizeof tri);
    a[0] = 4; a[1] = 0; a[2] = 3; put(&s, GLW_DRAW_ARRAYS, a, 3, NULL, 0);
    put(&s, GLW_PRESENT, NULL, 0, NULL, 0);
    uint32_t q = 99;
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_OK);
    assert_int_equal(q, 1);
    glw_hdr H;
    assert_int_equal(glw_read_hdr(s.b, s.n, &H), GLW_OK);
    assert_int_equal(H.w, 300);
    assert_int_equal(H.h, 150);
    size_t pos = GLW_HDR_BYTES;
    glw_cmd c;
    assert_int_equal(glw_next(s.b, s.n, &pos, &c), 1);
    assert_int_equal(c.op, GLW_CREATE_SHADER);
    assert_int_equal(c.a[1], 0x8B31);
    assert_int_equal(glw_next(s.b, s.n, &pos, &c), 1);
    assert_int_equal(c.blob_len, strlen(vs));
    assert_memory_equal(c.blob, vs, strlen(vs));
    for (int i = 0; i < 4; ++i) assert_int_equal(glw_next(s.b, s.n, &pos, &c), 1);
    assert_int_equal(c.op, GLW_DRAW_ARRAYS);
    assert_int_equal(glw_next(s.b, s.n, &pos, &c), 1);
    assert_int_equal(c.op, GLW_PRESENT);
    assert_int_equal(glw_next(s.b, s.n, &pos, &c), 0);
    free(s.b);
}

/* Every hostile shape is rejected: unknown op, wrong arity, bad enum, id out of range, blob on
 * a blob-less op, a texture blob that is not exactly w*h*bpp, a truncated record. */
static void test_rejects_hostile_records(void **state) {
    (void)state;
    uint32_t a[8] = { 0 };
    sbuf s = { 0 };
    uint32_t q;
    /* append refuses what the decoder would refuse structurally */
    hdr(&s, 0, 1, 1);
    assert_int_equal(glw_append(&s.b, &s.n, &s.cap, GLW_OP_COUNT, a, 0, NULL, 0), GLW_ERR_OP);
    assert_int_equal(glw_append(&s.b, &s.n, &s.cap, GLW_CLEAR, a, 2, NULL, 0), GLW_ERR_ARITY);
    assert_int_equal(glw_append(&s.b, &s.n, &s.cap, GLW_CLEAR, a, 1, "x", 1), GLW_ERR_BLOB);
    assert_int_equal(s.n, GLW_HDR_BYTES);
    /* enum: bindBuffer to PIXEL_UNPACK_BUFFER (would turn a blob pointer into an offset) */
    a[0] = 0x88EC; a[1] = 1; put(&s, GLW_BIND_BUFFER, a, 2, NULL, 0);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_ENUM);
    free(s.b);
    /* id 0 is not a creatable object; GLW_MAX_OBJECTS+1 is out of range */
    hdr(&s, 0, 1, 1);
    a[0] = 0; put(&s, GLW_CREATE_BUFFER, a, 1, NULL, 0);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_ID);
    free(s.b);
    hdr(&s, 0, 1, 1);
    a[0] = GLW_MAX_OBJECTS + 1; put(&s, GLW_CREATE_TEXTURE, a, 1, NULL, 0);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_ID);
    free(s.b);
    /* texImage2D RGBA/UNSIGNED_BYTE 2x2 needs exactly 16 bytes (else the driver reads past) */
    uint8_t px[17] = { 0 };
    hdr(&s, 0, 1, 1);
    a[0] = 0x0DE1; a[1] = 0; a[2] = 0x1908; a[3] = 2; a[4] = 2; a[5] = 0x1908; a[6] = 0x1401;
    put(&s, GLW_TEX_IMAGE_2D, a, 7, px, 15);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_BLOB);
    free(s.b);
    hdr(&s, 0, 1, 1);
    put(&s, GLW_TEX_IMAGE_2D, a, 7, px, 16);
    put(&s, GLW_TEX_IMAGE_2D, a, 7, NULL, 0);     /* null pixels: allocate only */
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_OK);
    /* a truncated stream */
    assert_int_equal(glw_check(s.b, s.n - 1, &q), GLW_ERR_TRUNC);
    free(s.b);
    /* texture side over the cap */
    hdr(&s, 0, 1, 1);
    a[3] = GLW_MAX_DIM + 1; a[4] = 1;
    put(&s, GLW_TEX_IMAGE_2D, a, 7, NULL, 0);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_SIZE);
    free(s.b);
    /* bufferData: blob must be empty or exactly `size` */
    hdr(&s, 0, 1, 1);
    a[0] = 0x8892; a[1] = 0x88E4; a[2] = 8;
    put(&s, GLW_BUFFER_DATA, a, 3, px, 4);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_BLOB);
    free(s.b);
    /* uniform: matrix4 x2 = 128 bytes, nothing else */
    hdr(&s, 0, 1, 1);
    float m[32] = { 0 };
    a[0] = 1; a[1] = GLW_UM4; a[2] = 2; a[3] = 0;
    put(&s, GLW_UNIFORM, a, 4, m, 128);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_OK);
    put(&s, GLW_UNIFORM, a, 4, m, 124);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_BLOB);
    free(s.b);
    /* shader source with a NUL is refused */
    hdr(&s, 0, 1, 1);
    a[0] = 1; put(&s, GLW_SHADER_SOURCE, a, 1, "a\0b", 3);
    assert_int_equal(glw_check(s.b, s.n, &q), GLW_ERR_BLOB);
    free(s.b);
    /* header: canvas over the cap, context id over the cap */
    uint8_t raw[GLW_HDR_BYTES];
    glw_hdr H = { 0, GLW_MAX_DIM + 1, 1, 0 };
    glw_hdr out;
    glw_write_hdr(raw, &H);
    assert_int_equal(glw_read_hdr(raw, sizeof raw, &out), GLW_ERR_SIZE);
    H.w = 1; H.ctx = GLW_MAX_CONTEXTS;
    glw_write_hdr(raw, &H);
    assert_int_equal(glw_read_hdr(raw, sizeof raw, &out), GLW_ERR_SIZE);
    assert_int_equal(glw_read_hdr(raw, 3, &out), GLW_ERR_TRUNC);
}

static void test_image_bytes(void **state) {
    (void)state;
    assert_int_equal(glw_image_bytes(3, 2, 0x1908, 0x1401), 24);  /* RGBA ubyte */
    assert_int_equal(glw_image_bytes(3, 2, 0x1907, 0x1401), 18);  /* RGB ubyte, tight */
    assert_int_equal(glw_image_bytes(3, 2, 0x1908, 0x1406), 96);  /* RGBA float */
    assert_int_equal(glw_image_bytes(3, 2, 0x1907, 0x8363), 12);  /* RGB 565 */
    assert_int_equal(glw_image_bytes(1, 1, 0x1908, 0x8363), 0);   /* RGBA 565: no such pair */
    assert_int_equal(glw_image_bytes(0xFFFFFFFFu, 0xFFFFFFFFu, 0x1908, 0x1406), 0);
    assert_int_equal(glw_uniform_comps(GLW_UM3), 9);
    assert_int_equal(glw_uniform_comps(GLW_UKIND_COUNT), 0);
}

static void test_replies(void **state) {
    (void)state;
    uint8_t *b = NULL;
    size_t n = 0, cap = 0, pos = 0;
    assert_int_equal(glw_reply_append(&b, &n, &cap, 0, 1, NULL, 0), GLW_OK);
    assert_int_equal(glw_reply_append(&b, &n, &cap, 1, -1, "log", 3), GLW_OK);
    glw_reply r;
    assert_int_equal(glw_reply_next(b, n, &pos, &r), 1);
    assert_int_equal(r.value, 1);
    assert_int_equal(glw_reply_next(b, n, &pos, &r), 1);
    assert_int_equal(r.seq, 1);
    assert_int_equal(r.value, -1);
    assert_memory_equal(r.blob, "log", 3);
    assert_int_equal(glw_reply_next(b, n, &pos, &r), 0);
    pos = 0;
    assert_true(glw_reply_next(b, n - 1, &pos, &r) >= 0);   /* first record intact */
    assert_true(glw_reply_next(b, n - 1, &pos, &r) < 0);    /* second truncated */
    free(b);
}

static glw_status one(uint16_t op, const uint32_t *a, uint16_t na, const void *blob, uint32_t bl) {
    sbuf s = { 0 };
    uint32_t q = 0;
    hdr(&s, 0, 1, 1);
    put(&s, op, a, na, blob, bl);
    glw_status r = glw_check(s.b, s.n, &q);
    free(s.b);
    return r;
}

/* The WebGL 2 records: a volume's bytes, the closed list of sized formats, what one call may ask for. */
static void test_webgl2_records(void **state) {
    (void)state;
    static const uint8_t px[64] = { 0 };
    uint32_t f = 0, t = 0;
    assert_int_equal(glw_volume_bytes(2, 2, 2, 0x1908, 0x1401), 32);
    assert_int_equal(glw_volume_bytes(2, 2, 0, 0x1908, 0x1401), 0);
    assert_int_equal(glw_volume_bytes(4096, 4096, 5, 0x1903, 0x1401), 0);          /* past GLW_MAX_TEXELS */
    assert_int_equal(glw_image_bytes(3, 1, 0x8D99, 0x1405), 48);                   /* RGBA_INTEGER uint */
    assert_int_equal(glw_image_bytes(1, 1, 0x1907, 0x8368), 0);                    /* RGB with 2_10_10_10 */
    assert_int_equal(glw_sized_format(0x8236, &f, &t), 1);                         /* R32UI */
    assert_int_equal(f, 0x8D94);
    assert_int_equal(t, 0x1405);
    assert_int_equal(glw_sized_format(0x1908, NULL, NULL), 0);
    assert_int_equal(glw_uniform_comps(GLW_UM3X4), 12);

    uint32_t img[8] = { 0x806F, 0, 0x8058, 2, 2, 2, 0x1908, 0x1401 };
    assert_int_equal(one(GLW_TEX_IMAGE_3D, img, 8, px, 32), GLW_OK);
    assert_int_equal(one(GLW_TEX_IMAGE_3D, img, 8, NULL, 0), GLW_OK);
    assert_int_equal(one(GLW_TEX_IMAGE_3D, img, 8, px, 31), GLW_ERR_BLOB);
    img[0] = 0x0DE1;
    assert_int_equal(one(GLW_TEX_IMAGE_3D, img, 8, px, 32), GLW_ERR_ENUM);
    img[0] = 0x8C1A; img[3] = img[4] = 4096; img[5] = 2048;
    assert_int_equal(one(GLW_TEX_IMAGE_3D, img, 8, NULL, 0), GLW_ERR_SIZE);
    uint32_t sub[10] = { 0x806F, 0, 0, 0, 0, 2, 2, 2, 0x1908, 0x1401 };
    assert_int_equal(one(GLW_TEX_SUB_IMAGE_3D, sub, 10, px, 32), GLW_OK);
    assert_int_equal(one(GLW_TEX_SUB_IMAGE_3D, sub, 10, NULL, 0), GLW_ERR_BLOB);
    uint32_t st[6] = { 0x8C1A, 1, 0x8058, 4096, 4096, 2048 };
    assert_int_equal(one(GLW_TEX_STORAGE_3D, st, 6, NULL, 0), GLW_ERR_SIZE);
    uint32_t base[5] = { 0x0DE1, 1, 0x1908, 4, 4 };                                /* not a sized format */
    assert_int_equal(one(GLW_TEX_STORAGE_2D, base, 5, NULL, 0), GLW_ERR_ENUM);
    uint32_t ms[5] = { 0x8D41, GLW_MAX_SAMPLES + 1, 0x8058, 4, 4 };
    assert_int_equal(one(GLW_RENDERBUFFER_STORAGE_MS, ms, 5, NULL, 0), GLW_ERR_SIZE);
    uint32_t ub[3] = { 0x8892, 0, 1 };                                             /* only uniform buffers */
    assert_int_equal(one(GLW_BIND_BUFFER_BASE, ub, 3, NULL, 0), GLW_ERR_ENUM);
    ub[0] = 0x8A11; ub[1] = GLW_MAX_BINDINGS;
    assert_int_equal(one(GLW_BIND_BUFFER_BASE, ub, 3, NULL, 0), GLW_ERR_SIZE);
}

static void test_feedback_and_query_records(void **state) {
    (void)state;
    uint32_t v[3] = { 1, 0x8C8C, 2 };
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, "a\0bc", 5), GLW_OK);              /* the literal's NUL closes it */
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, "a\0bc", 4), GLW_ERR_BLOB);        /* the last name is open */
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, "a\0", 2), GLW_ERR_BLOB);          /* fewer names than said */
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, "\0a", 3), GLW_ERR_BLOB);          /* an empty name */
    v[2] = 1;
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, "a\0bc", 5), GLW_ERR_BLOB);        /* more */
    v[2] = 0;
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, NULL, 0), GLW_OK);
    v[2] = GLW_MAX_VARYINGS + 1;
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, NULL, 0), GLW_ERR_SIZE);
    char big[GLW_MAX_NAME + 2];
    memset(big, 'x', sizeof big);
    big[GLW_MAX_NAME + 1] = 0;
    v[2] = 1;
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, big, sizeof big), GLW_ERR_BLOB);
    assert_int_equal(one(GLW_TFB_VARYINGS, v, 3, big + 1, sizeof big - 1), GLW_OK);
    uint32_t q[2] = { 0x88BF, 1 };                                                 /* TIME_ELAPSED: a GPU clock */
    assert_int_equal(one(GLW_BEGIN_QUERY, q, 2, NULL, 0), GLW_ERR_ENUM);
    q[0] = 0x8C2F;
    assert_int_equal(one(GLW_BEGIN_QUERY, q, 2, NULL, 0), GLW_OK);
    uint32_t mode = 5;                                                             /* strips are not captured */
    assert_int_equal(one(GLW_BEGIN_TFB, &mode, 1, NULL, 0), GLW_ERR_ENUM);
    uint32_t rd[3] = { 0x8C8E, 0, GLW_MAX_BUFFER + 1 };
    assert_int_equal(one(GLW_GET_BUFFER_SUB_DATA, rd, 3, NULL, 0), GLW_ERR_SIZE);
    rd[2] = 16;
    assert_int_equal(one(GLW_GET_BUFFER_SUB_DATA, rd, 3, NULL, 0), GLW_OK);
    assert_true(glw_is_query(GLW_GET_BUFFER_SUB_DATA) && glw_is_query(GLW_GET_QUERY_RESULT) && !glw_is_query(GLW_BEGIN_QUERY));
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_roundtrip_triangle),
        cmocka_unit_test(test_rejects_hostile_records),
        cmocka_unit_test(test_image_bytes),
        cmocka_unit_test(test_replies),
        cmocka_unit_test(test_webgl2_records),
        cmocka_unit_test(test_feedback_and_query_records),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
