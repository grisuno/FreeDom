/*
 * gl_wire -- WebGL command stream codec (spec/webgl.md). Pure: no I/O.
 */
#include "gl_wire.h"

#include <stdlib.h>
#include <string.h>

/* Argument kinds, one char per argument:
 *   i any 32 bits   f float bits   n id 1..MAX   z id 0..MAX   d side 0..MAX_DIM
 *   x attrib index  k uniform kind l mip level   s buffer size o 0/1   r stride 0..255
 *   c components 1..4   q count >= 1   e draw-buffer count 0..8
 *   uppercase: an enumeration set (see in_set). */
typedef enum blob_kind { B_NONE = 0, B_SRC, B_NAME, B_IMG, B_SUBIMG, B_BUF, B_SUB, B_UNI } blob_kind;

typedef struct op_def { const char *args; uint8_t blob; uint8_t query; } op_def;

static const op_def OPS[GLW_OP_COUNT] = {
    [GLW_NOP]                     = { "", B_NONE, 0 },
    [GLW_CREATE_BUFFER]           = { "n", B_NONE, 0 },
    [GLW_DELETE_BUFFER]           = { "n", B_NONE, 0 },
    [GLW_CREATE_SHADER]           = { "nS", B_NONE, 0 },
    [GLW_DELETE_SHADER]           = { "n", B_NONE, 0 },
    [GLW_SHADER_SOURCE]           = { "n", B_SRC, 0 },
    [GLW_COMPILE_SHADER]          = { "n", B_NONE, 0 },
    [GLW_CREATE_PROGRAM]          = { "n", B_NONE, 0 },
    [GLW_DELETE_PROGRAM]          = { "n", B_NONE, 0 },
    [GLW_ATTACH_SHADER]           = { "nn", B_NONE, 0 },
    [GLW_DETACH_SHADER]           = { "nn", B_NONE, 0 },
    [GLW_LINK_PROGRAM]            = { "n", B_NONE, 0 },
    [GLW_USE_PROGRAM]             = { "z", B_NONE, 0 },
    [GLW_BIND_ATTRIB_LOCATION]    = { "nx", B_NAME, 0 },
    [GLW_CREATE_TEXTURE]          = { "n", B_NONE, 0 },
    [GLW_DELETE_TEXTURE]          = { "n", B_NONE, 0 },
    [GLW_BIND_TEXTURE]            = { "Xz", B_NONE, 0 },
    [GLW_ACTIVE_TEXTURE]          = { "A", B_NONE, 0 },
    [GLW_TEX_PARAMETERI]          = { "XPi", B_NONE, 0 },
    [GLW_TEX_IMAGE_2D]            = { "IlFddRY", B_IMG, 0 },
    [GLW_TEX_SUB_IMAGE_2D]        = { "IlddddRY", B_SUBIMG, 0 },
    [GLW_GENERATE_MIPMAP]         = { "X", B_NONE, 0 },
    [GLW_CREATE_FRAMEBUFFER]      = { "n", B_NONE, 0 },
    [GLW_DELETE_FRAMEBUFFER]      = { "n", B_NONE, 0 },
    [GLW_BIND_FRAMEBUFFER]        = { "Gz", B_NONE, 0 },
    [GLW_FRAMEBUFFER_TEXTURE_2D]  = { "GHIzl", B_NONE, 0 },
    [GLW_CREATE_RENDERBUFFER]     = { "n", B_NONE, 0 },
    [GLW_DELETE_RENDERBUFFER]     = { "n", B_NONE, 0 },
    [GLW_BIND_RENDERBUFFER]       = { "Oz", B_NONE, 0 },
    [GLW_RENDERBUFFER_STORAGE]    = { "OQdd", B_NONE, 0 },
    [GLW_FRAMEBUFFER_RENDERBUFFER]= { "GHOz", B_NONE, 0 },
    [GLW_CREATE_VAO]              = { "n", B_NONE, 0 },
    [GLW_DELETE_VAO]              = { "n", B_NONE, 0 },
    [GLW_BIND_VAO]                = { "z", B_NONE, 0 },
    [GLW_BIND_BUFFER]             = { "Tz", B_NONE, 0 },
    [GLW_BUFFER_DATA]             = { "TUs", B_BUF, 0 },
    [GLW_BUFFER_SUB_DATA]         = { "Ti", B_SUB, 0 },
    [GLW_VERTEX_ATTRIB_POINTER]   = { "xcVori", B_NONE, 0 },
    [GLW_VERTEX_ATTRIB_IPOINTER]  = { "xcVri", B_NONE, 0 },
    [GLW_ENABLE_VAA]              = { "x", B_NONE, 0 },
    [GLW_DISABLE_VAA]             = { "x", B_NONE, 0 },
    [GLW_VERTEX_ATTRIB_DIVISOR]   = { "xi", B_NONE, 0 },
    [GLW_VERTEX_ATTRIB4F]         = { "xffff", B_NONE, 0 },
    [GLW_UNIFORM]                 = { "nkqo", B_UNI, 0 },
    [GLW_VIEWPORT]                = { "iidd", B_NONE, 0 },
    [GLW_SCISSOR]                 = { "iidd", B_NONE, 0 },
    [GLW_CLEAR_COLOR]             = { "ffff", B_NONE, 0 },
    [GLW_CLEAR_DEPTH]             = { "f", B_NONE, 0 },
    [GLW_CLEAR_STENCIL]           = { "i", B_NONE, 0 },
    [GLW_CLEAR]                   = { "m", B_NONE, 0 },
    [GLW_ENABLE]                  = { "C", B_NONE, 0 },
    [GLW_DISABLE]                 = { "C", B_NONE, 0 },
    [GLW_BLEND_FUNC]              = { "LL", B_NONE, 0 },
    [GLW_BLEND_FUNC_SEPARATE]     = { "LLLL", B_NONE, 0 },
    [GLW_BLEND_EQUATION]          = { "B", B_NONE, 0 },
    [GLW_BLEND_EQUATION_SEPARATE] = { "BB", B_NONE, 0 },
    [GLW_BLEND_COLOR]             = { "ffff", B_NONE, 0 },
    [GLW_DEPTH_FUNC]              = { "D", B_NONE, 0 },
    [GLW_DEPTH_MASK]              = { "o", B_NONE, 0 },
    [GLW_COLOR_MASK]              = { "oooo", B_NONE, 0 },
    [GLW_CULL_FACE]               = { "K", B_NONE, 0 },
    [GLW_FRONT_FACE]              = { "W", B_NONE, 0 },
    [GLW_LINE_WIDTH]              = { "f", B_NONE, 0 },
    [GLW_POLYGON_OFFSET]          = { "ff", B_NONE, 0 },
    [GLW_STENCIL_FUNC]            = { "Dii", B_NONE, 0 },
    [GLW_STENCIL_OP]              = { "ZZZ", B_NONE, 0 },
    [GLW_STENCIL_MASK]            = { "i", B_NONE, 0 },
    [GLW_DRAW_ARRAYS]             = { "Mii", B_NONE, 0 },
    [GLW_DRAW_ELEMENTS]           = { "MiEi", B_NONE, 0 },
    [GLW_DRAW_ARRAYS_INSTANCED]   = { "Miii", B_NONE, 0 },
    [GLW_DRAW_ELEMENTS_INSTANCED] = { "MiEii", B_NONE, 0 },
    [GLW_DRAW_BUFFERS]            = { "eNNNNNNNN", B_NONE, 0 },
    [GLW_GET_ERROR]               = { "", B_NONE, 1 },
    [GLW_GET_SHADER_PARAM]        = { "nh", B_NONE, 1 },
    [GLW_GET_SHADER_INFO_LOG]     = { "n", B_NONE, 1 },
    [GLW_GET_PROGRAM_PARAM]       = { "np", B_NONE, 1 },
    [GLW_GET_PROGRAM_INFO_LOG]    = { "n", B_NONE, 1 },
    [GLW_GET_ATTRIB_LOCATION]     = { "n", B_NAME, 1 },
    [GLW_GET_UNIFORM_LOCATION]    = { "nn", B_NAME, 1 },
    [GLW_GET_ACTIVE]              = { "noi", B_NONE, 1 },
    [GLW_CHECK_FRAMEBUFFER]       = { "G", B_NONE, 1 },
    [GLW_READ_PIXELS]             = { "iidd", B_NONE, 1 },
    [GLW_PRESENT]                 = { "", B_NONE, 1 },
    [GLW_FINISH]                  = { "", B_NONE, 0 },
};

static int any_of(uint32_t v, const uint32_t *set, size_t n) {
    for (size_t i = 0; i < n; ++i) if (set[i] == v) return 1;
    return 0;
}
#define ANY(v, ...) any_of((v), (const uint32_t[]){ __VA_ARGS__ }, \
                           sizeof((const uint32_t[]){ __VA_ARGS__ }) / sizeof(uint32_t))

static int in_set(char k, uint32_t v) {
    switch (k) {
    /* buffer targets: no PIXEL_PACK/UNPACK (a blob pointer would become an offset) and no
     * transform feedback (out of scope) */
    case 'T': return ANY(v, 0x8892, 0x8893, 0x8F36, 0x8F37, 0x8A11);
    case 'U': return ANY(v, 0x88E0, 0x88E1, 0x88E2, 0x88E4, 0x88E5, 0x88E6, 0x88E8, 0x88E9, 0x88EA);
    case 'S': return ANY(v, 0x8B30, 0x8B31);
    case 'X': return ANY(v, 0x0DE1, 0x8513);
    case 'I': return v == 0x0DE1 || (v >= 0x8515 && v <= 0x851A);
    case 'P': return ANY(v, 0x2800, 0x2801, 0x2802, 0x2803, 0x8072, 0x813A, 0x813B, 0x813C, 0x813D,
                         0x884C, 0x884D);
    case 'F': return ANY(v, 0x1906, 0x1907, 0x1908, 0x1909, 0x190A, 0x1903, 0x8227, 0x1902, 0x84F9,
                         0x8058, 0x8051, 0x8229, 0x822B, 0x881A, 0x8814, 0x822E, 0x8230, 0x822D,
                         0x822F, 0x8815, 0x881B, 0x81A5, 0x81A6, 0x88F0, 0x8CAC, 0x8C43, 0x8C41,
                         0x8D62, 0x8056, 0x8057, 0x8C3A, 0x8C3D);
    case 'R': return ANY(v, 0x1906, 0x1907, 0x1908, 0x1909, 0x190A, 0x1903, 0x8227, 0x1902, 0x84F9);
    case 'Y': return ANY(v, 0x1401, 0x1403, 0x1405, 0x1406, 0x140B, 0x8D61, 0x8363, 0x8033, 0x8034,
                         0x84FA);
    case 'A': return v >= 0x84C0 && v < 0x84C0 + GLW_MAX_UNITS;
    case 'G': return ANY(v, 0x8D40, 0x8CA8, 0x8CA9);
    case 'H': return (v >= 0x8CE0 && v <= 0x8CE7) || ANY(v, 0x8D00, 0x8D20, 0x821A);
    case 'O': return v == 0x8D41;
    case 'Q': return ANY(v, 0x8056, 0x8D62, 0x8057, 0x81A5, 0x8D48, 0x84F9, 0x88F0, 0x8058, 0x81A6,
                         0x8CAC, 0x8051, 0x8229, 0x822B, 0x8C43);
    case 'V': return ANY(v, 0x1400, 0x1401, 0x1402, 0x1403, 0x1404, 0x1405, 0x1406, 0x140B);
    case 'M': return v <= 6;
    case 'E': return ANY(v, 0x1401, 0x1403, 0x1405);
    case 'C': return ANY(v, 0x0BE2, 0x0B44, 0x0B71, 0x0BD0, 0x8037, 0x809E, 0x80A0, 0x0C11, 0x0B90,
                         0x8C89);
    case 'L': return v <= 1 || (v >= 0x0300 && v <= 0x0308) || (v >= 0x8001 && v <= 0x8004);
    case 'B': return ANY(v, 0x8006, 0x800A, 0x800B, 0x8007, 0x8008);
    case 'D': return v >= 0x0200 && v <= 0x0207;
    case 'K': return ANY(v, 0x0404, 0x0405, 0x0408);
    case 'W': return ANY(v, 0x0900, 0x0901);
    case 'Z': return ANY(v, 0x1E00, 0, 0x1E01, 0x1E02, 0x1E03, 0x150A, 0x8507, 0x8508);
    case 'N': return v == 0 || v == 0x0405 || (v >= 0x8CE0 && v <= 0x8CE7);
    case 'h': return ANY(v, 0x8B4F, 0x8B80, 0x8B81);
    case 'p': return ANY(v, 0x8B80, 0x8B82, 0x8B83, 0x8B85, 0x8B89, 0x8B86);
    case 'm': return v != 0 && (v & ~(uint32_t)(0x4000 | 0x0100 | 0x0400)) == 0;
    default:  return 0;
    }
}

static glw_status arg_ok(char k, uint32_t v) {
    switch (k) {
    case 'i': case 'f': return GLW_OK;
    case 'n': return (v >= 1 && v <= GLW_MAX_OBJECTS) ? GLW_OK : GLW_ERR_ID;
    case 'z': return v <= GLW_MAX_OBJECTS ? GLW_OK : GLW_ERR_ID;
    case 'd': return v <= GLW_MAX_DIM ? GLW_OK : GLW_ERR_SIZE;
    case 'x': return v < GLW_MAX_ATTRIBS ? GLW_OK : GLW_ERR_ENUM;
    case 'k': return v < GLW_UKIND_COUNT ? GLW_OK : GLW_ERR_ENUM;
    case 'l': return v <= 12 ? GLW_OK : GLW_ERR_SIZE;
    case 's': return v <= GLW_MAX_BUFFER ? GLW_OK : GLW_ERR_SIZE;
    case 'o': return v <= 1 ? GLW_OK : GLW_ERR_ENUM;
    case 'r': return v <= 255 ? GLW_OK : GLW_ERR_ENUM;
    case 'c': return (v >= 1 && v <= 4) ? GLW_OK : GLW_ERR_ENUM;
    case 'q': return (v >= 1 && v <= GLW_MAX_UNIFORM) ? GLW_OK : GLW_ERR_SIZE;
    case 'e': return v <= 8 ? GLW_OK : GLW_ERR_SIZE;
    default:  return in_set(k, v) ? GLW_OK : GLW_ERR_ENUM;
    }
}

static uint32_t rd32(const uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}
static void wr32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type) {
    uint32_t comps;
    switch (format) {
    case 0x1906: case 0x1909: case 0x1903: case 0x1902: comps = 1; break;
    case 0x190A: case 0x8227: case 0x84F9:              comps = 2; break;
    case 0x1907:                                        comps = 3; break;
    case 0x1908:                                        comps = 4; break;
    default: return 0;
    }
    uint64_t px;
    switch (type) {
    case 0x1401: px = comps; break;
    case 0x1403: case 0x140B: case 0x8D61: px = (uint64_t)comps * 2u; break;
    case 0x1405: case 0x1406: px = (uint64_t)comps * 4u; break;
    case 0x8363: if (format != 0x1907) return 0; px = 2; break;
    case 0x8033: case 0x8034: if (format != 0x1908) return 0; px = 2; break;
    case 0x84FA: if (format != 0x84F9) return 0; px = 4; break;   /* UNSIGNED_INT_24_8 */
    default: return 0;
    }
    if (w > GLW_MAX_DIM || h > GLW_MAX_DIM) return 0;
    uint64_t n = px * w * h;
    if (n > (uint64_t)GLW_MAX_STREAM) return 0;
    return (size_t)n;
}

uint32_t glw_uniform_comps(uint32_t kind) {
    static const uint8_t C[GLW_UKIND_COUNT] = { 1, 2, 3, 4, 1, 2, 3, 4, 4, 9, 16, 1, 2, 3, 4 };
    return kind < GLW_UKIND_COUNT ? C[kind] : 0;
}

int glw_is_query(uint16_t op) { return op < GLW_OP_COUNT && OPS[op].query; }

static int has_nul(const uint8_t *b, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) if (b[i] == 0) return 1;
    return 0;
}

/* Blob rule of a decoded record (args already range-checked). */
static glw_status blob_ok(const glw_cmd *c) {
    uint32_t n = c->blob_len;
    switch ((blob_kind)OPS[c->op].blob) {
    case B_NONE: return n == 0 ? GLW_OK : GLW_ERR_BLOB;
    case B_SRC:  return (n <= GLW_MAX_SHADER && !has_nul(c->blob, n)) ? GLW_OK : GLW_ERR_BLOB;
    case B_NAME: return (n >= 1 && n <= GLW_MAX_NAME && !has_nul(c->blob, n)) ? GLW_OK : GLW_ERR_BLOB;
    case B_IMG: {
        size_t want = glw_image_bytes(c->a[3], c->a[4], c->a[5], c->a[6]);
        if (want == 0 && (c->a[3] != 0 && c->a[4] != 0)) return GLW_ERR_ENUM;
        return (n == 0 || n == want) ? GLW_OK : GLW_ERR_BLOB;
    }
    case B_SUBIMG: {
        size_t want = glw_image_bytes(c->a[4], c->a[5], c->a[6], c->a[7]);
        if (want == 0 && (c->a[4] != 0 && c->a[5] != 0)) return GLW_ERR_ENUM;
        return n == want ? GLW_OK : GLW_ERR_BLOB;
    }
    case B_BUF:  return (n == 0 || n == c->a[2]) ? GLW_OK : GLW_ERR_BLOB;
    case B_SUB:  return (n >= 1 && n <= GLW_MAX_BUFFER) ? GLW_OK : GLW_ERR_BLOB;
    case B_UNI: {
        uint64_t want = (uint64_t)c->a[2] * glw_uniform_comps(c->a[1]) * 4u;
        return (want <= GLW_MAX_UNIFORM && n == want) ? GLW_OK : GLW_ERR_BLOB;
    }
    }
    return GLW_ERR_BLOB;
}

int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out) {
    if (buf == NULL || pos == NULL || out == NULL) return -(int)GLW_ERR_NULL;
    size_t p = *pos;
    if (p == len) return 0;
    if (p > len || len - p < 4) return -(int)GLW_ERR_TRUNC;
    uint16_t op = (uint16_t)(buf[p] | buf[p + 1] << 8), na = (uint16_t)(buf[p + 2] | buf[p + 3] << 8);
    p += 4;
    if (op >= GLW_OP_COUNT || OPS[op].args == NULL) return -(int)GLW_ERR_OP;
    const char *ak = OPS[op].args;
    if (na != strlen(ak) || na > GLW_MAX_ARGS) return -(int)GLW_ERR_ARITY;
    if ((len - p) / 4 < (size_t)na + 1) return -(int)GLW_ERR_TRUNC;
    memset(out, 0, sizeof *out);
    out->op = op;
    out->nargs = na;
    for (uint16_t i = 0; i < na; ++i, p += 4) {
        out->a[i] = rd32(buf + p);
        glw_status s = arg_ok(ak[i], out->a[i]);
        if (s != GLW_OK) return -(int)s;
    }
    uint32_t bl = rd32(buf + p);
    p += 4;
    if (bl > len - p) return -(int)GLW_ERR_TRUNC;
    out->blob_len = bl;
    out->blob = bl ? buf + p : NULL;
    p += bl;
    if (op == GLW_DRAW_BUFFERS) {
        for (uint32_t i = out->a[0]; i < 8; ++i)
            if (out->a[1 + i] != 0) return -(int)GLW_ERR_ENUM;   /* unused slots are NONE */
    }
    glw_status s = blob_ok(out);
    if (s != GLW_OK) return -(int)s;
    *pos = p;
    return 1;
}

glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out) {
    if (buf == NULL || out == NULL) return GLW_ERR_NULL;
    if (len < GLW_HDR_BYTES) return GLW_ERR_TRUNC;
    glw_hdr h = { rd32(buf), rd32(buf + 4), rd32(buf + 8), rd32(buf + 12) };
    if (h.ctx >= GLW_MAX_CONTEXTS || h.w > GLW_MAX_DIM || h.h > GLW_MAX_DIM
        || (h.flags & ~(uint32_t)(GLW_FLAG_WEBGL2 | GLW_FLAG_ALPHA | GLW_FLAG_DEPTH | GLW_FLAG_STENCIL)) != 0)
        return GLW_ERR_SIZE;
    *out = h;
    return GLW_OK;
}

void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h) {
    wr32(out, h->ctx); wr32(out + 4, h->w); wr32(out + 8, h->h); wr32(out + 12, h->flags);
}

glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries) {
    if (buf == NULL) return GLW_ERR_NULL;
    if (len > GLW_MAX_STREAM) return GLW_ERR_SIZE;
    glw_hdr h;
    glw_status s = glw_read_hdr(buf, len, &h);
    if (s != GLW_OK) return s;
    size_t pos = GLW_HDR_BYTES;
    uint32_t q = 0;
    glw_cmd c;
    int r;
    while ((r = glw_next(buf, len, &pos, &c)) == 1) if (OPS[c.op].query) ++q;
    if (r < 0) return (glw_status)(-r);
    if (queries != NULL) *queries = q;
    return GLW_OK;
}

static int grow(uint8_t **buf, size_t *cap, size_t need) {
    if (need <= *cap) return 0;
    size_t nc = *cap ? *cap : 256;
    while (nc < need) { if (nc > SIZE_MAX / 2) return -1; nc *= 2; }
    uint8_t *nb = (uint8_t *)realloc(*buf, nc);
    if (nb == NULL) return -1;
    *buf = nb;
    *cap = nc;
    return 0;
}

glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                      const uint32_t *args, uint16_t nargs, const void *blob, uint32_t blob_len) {
    if (buf == NULL || len == NULL || cap == NULL || (nargs && args == NULL) || (blob_len && blob == NULL))
        return GLW_ERR_NULL;
    if (op >= GLW_OP_COUNT || OPS[op].args == NULL) return GLW_ERR_OP;
    if (nargs != strlen(OPS[op].args)) return GLW_ERR_ARITY;
    if (OPS[op].blob == B_NONE && blob_len != 0) return GLW_ERR_BLOB;
    size_t rec = 4u + 4u * (size_t)nargs + 4u + (size_t)blob_len;
    if (*len > GLW_MAX_STREAM || rec > GLW_MAX_STREAM - *len) return GLW_ERR_SIZE;
    if (grow(buf, cap, *len + rec) != 0) return GLW_ERR_SIZE;
    uint8_t *p = *buf + *len;
    p[0] = (uint8_t)op; p[1] = (uint8_t)(op >> 8); p[2] = (uint8_t)nargs; p[3] = (uint8_t)(nargs >> 8);
    p += 4;
    for (uint16_t i = 0; i < nargs; ++i, p += 4) wr32(p, args[i]);
    wr32(p, blob_len);
    p += 4;
    if (blob_len) memcpy(p, blob, blob_len);
    *len += rec;
    return GLW_OK;
}

int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out) {
    if (buf == NULL || pos == NULL || out == NULL) return -(int)GLW_ERR_NULL;
    size_t p = *pos;
    if (p == len) return 0;
    if (p > len || len - p < 12) return -(int)GLW_ERR_TRUNC;
    out->seq = rd32(buf + p);
    out->value = (int32_t)rd32(buf + p + 4);
    uint32_t bl = rd32(buf + p + 8);
    p += 12;
    if (bl > len - p || bl > GLW_MAX_REPLY) return -(int)GLW_ERR_TRUNC;
    out->blob_len = bl;
    out->blob = bl ? buf + p : NULL;
    *pos = p + bl;
    return 1;
}

glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,
                            const void *blob, uint32_t blob_len) {
    if (buf == NULL || len == NULL || cap == NULL || (blob_len && blob == NULL)) return GLW_ERR_NULL;
    if (blob_len > GLW_MAX_REPLY) return GLW_ERR_SIZE;
    size_t rec = 12u + blob_len;
    if (*len > SIZE_MAX - rec || grow(buf, cap, *len + rec) != 0) return GLW_ERR_SIZE;
    uint8_t *p = *buf + *len;
    wr32(p, seq); wr32(p + 4, (uint32_t)value); wr32(p + 8, blob_len);
    if (blob_len) memcpy(p + 12, blob, blob_len);
    *len += rec;
    return GLW_OK;
}
