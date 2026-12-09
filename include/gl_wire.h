#ifndef FREEDOM_GL_WIRE_H
#define FREEDOM_GL_WIRE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * gl_wire -- the WebGL command stream between the confined worker, the parent and the GPU
 * process (spec/webgl.md). Pure: no I/O, no allocation in the decoder. Every reader of a stream
 * (parent and GPU process alike) decodes it with glw_next, which accepts only records the op
 * table describes: exact arity, enumerations from closed lists, ids in range, blobs of the size
 * the op implies. Anything else rejects the whole stream.
 */

#include <stddef.h>
#include <stdint.h>

#define GLW_MAX_STREAM   (96u * 1024u * 1024u) /* one flush, all records */
#define GLW_MAX_ARGS     12u
#define GLW_MAX_OBJECTS  4096u                 /* ids per object kind: 1..GLW_MAX_OBJECTS */
#define GLW_MAX_DIM      4096u                 /* texture / renderbuffer / canvas side */
#define GLW_MAX_SHADER   (1024u * 1024u)
#define GLW_MAX_NAME     256u                  /* attribute / uniform name (WebGL 1: 256) */
#define GLW_MAX_BUFFER   (64u * 1024u * 1024u)
#define GLW_MAX_ATTRIBS  16u
#define GLW_MAX_UNITS    32u
#define GLW_MAX_UNIFORM  (64u * 1024u)         /* bytes of one uniform upload */
#define GLW_MAX_DRAW     (1u << 25)            /* vertices x instances of one draw (anti-DoS) */
#define GLW_MAX_REPLY    (GLW_MAX_DIM * GLW_MAX_DIM * 4u)

typedef enum glw_status {
    GLW_OK = 0,
    GLW_ERR_TRUNC,
    GLW_ERR_OP,
    GLW_ERR_ARITY,
    GLW_ERR_BLOB,
    GLW_ERR_ENUM,
    GLW_ERR_ID,
    GLW_ERR_SIZE,
    GLW_ERR_NULL
} glw_status;

typedef enum glw_op {
    GLW_NOP = 0,
    /* objects: arg0 = id */
    GLW_CREATE_BUFFER, GLW_DELETE_BUFFER,
    GLW_CREATE_SHADER,            /* id, type */
    GLW_DELETE_SHADER,
    GLW_SHADER_SOURCE,            /* id + blob(source) */
    GLW_COMPILE_SHADER,
    GLW_CREATE_PROGRAM, GLW_DELETE_PROGRAM,
    GLW_ATTACH_SHADER,            /* program, shader */
    GLW_DETACH_SHADER,
    GLW_LINK_PROGRAM,
    GLW_USE_PROGRAM,              /* program (0 = none) */
    GLW_BIND_ATTRIB_LOCATION,     /* program, index + blob(name) */
    GLW_CREATE_TEXTURE, GLW_DELETE_TEXTURE,
    GLW_BIND_TEXTURE,             /* target, id */
    GLW_ACTIVE_TEXTURE,           /* unit enum */
    GLW_TEX_PARAMETERI,           /* target, pname, value */
    GLW_TEX_IMAGE_2D,             /* target, level, ifmt, w, h, fmt, type + blob(tight rows or empty) */
    GLW_TEX_SUB_IMAGE_2D,         /* target, level, x, y, w, h, fmt, type + blob(tight rows) */
    GLW_GENERATE_MIPMAP,          /* target */
    GLW_CREATE_FRAMEBUFFER, GLW_DELETE_FRAMEBUFFER,
    GLW_BIND_FRAMEBUFFER,         /* target, id (0 = the canvas) */
    GLW_FRAMEBUFFER_TEXTURE_2D,   /* target, attachment, textarget, texture, level */
    GLW_CREATE_RENDERBUFFER, GLW_DELETE_RENDERBUFFER,
    GLW_BIND_RENDERBUFFER,        /* target, id */
    GLW_RENDERBUFFER_STORAGE,     /* target, format, w, h */
    GLW_FRAMEBUFFER_RENDERBUFFER, /* target, attachment, rbtarget, renderbuffer */
    GLW_CREATE_VAO, GLW_DELETE_VAO,
    GLW_BIND_VAO,                 /* id (0 = default) */
    GLW_BIND_BUFFER,              /* target, id */
    GLW_BUFFER_DATA,              /* target, usage, size + blob(size bytes or empty) */
    GLW_BUFFER_SUB_DATA,          /* target, offset + blob */
    GLW_VERTEX_ATTRIB_POINTER,    /* index, size, type, normalized, stride, offset */
    GLW_VERTEX_ATTRIB_IPOINTER,   /* index, size, type, stride, offset */
    GLW_ENABLE_VAA, GLW_DISABLE_VAA, /* index */
    GLW_VERTEX_ATTRIB_DIVISOR,    /* index, divisor */
    GLW_VERTEX_ATTRIB4F,          /* index, x, y, z, w (float bits) */
    GLW_UNIFORM,                  /* location, kind, count, transpose + blob(count * comps * 4) */
    GLW_VIEWPORT,                 /* x, y, w, h */
    GLW_SCISSOR,                  /* x, y, w, h */
    GLW_CLEAR_COLOR,              /* r, g, b, a (float bits) */
    GLW_CLEAR_DEPTH,              /* d (float bits) */
    GLW_CLEAR_STENCIL,            /* s */
    GLW_CLEAR,                    /* mask */
    GLW_ENABLE, GLW_DISABLE,      /* cap */
    GLW_BLEND_FUNC,               /* src, dst */
    GLW_BLEND_FUNC_SEPARATE,      /* srcRGB, dstRGB, srcA, dstA */
    GLW_BLEND_EQUATION,           /* mode */
    GLW_BLEND_EQUATION_SEPARATE,  /* modeRGB, modeA */
    GLW_BLEND_COLOR,              /* r, g, b, a (float bits) */
    GLW_DEPTH_FUNC, GLW_DEPTH_MASK,
    GLW_COLOR_MASK,               /* r, g, b, a (0/1) */
    GLW_CULL_FACE, GLW_FRONT_FACE,
    GLW_LINE_WIDTH,               /* w (float bits) */
    GLW_POLYGON_OFFSET,           /* factor, units (float bits) */
    GLW_STENCIL_FUNC,             /* func, ref, mask */
    GLW_STENCIL_OP,               /* fail, zfail, zpass */
    GLW_STENCIL_MASK,             /* mask */
    GLW_DRAW_ARRAYS,              /* mode, first, count */
    GLW_DRAW_ELEMENTS,            /* mode, count, type, offset */
    GLW_DRAW_ARRAYS_INSTANCED,    /* mode, first, count, instances */
    GLW_DRAW_ELEMENTS_INSTANCED,  /* mode, count, type, offset, instances */
    GLW_DRAW_BUFFERS,             /* n, b0..b7 (n <= 8) */
    /* queries: each produces one reply record, in order */
    GLW_GET_ERROR,
    GLW_GET_SHADER_PARAM,         /* shader, pname */
    GLW_GET_SHADER_INFO_LOG,      /* shader -> blob */
    GLW_GET_PROGRAM_PARAM,        /* program, pname */
    GLW_GET_PROGRAM_INFO_LOG,     /* program -> blob */
    GLW_GET_ATTRIB_LOCATION,      /* program + blob(name) -> value */
    GLW_GET_UNIFORM_LOCATION,     /* program, location id + blob(name) -> 1 if it exists */
    GLW_GET_ACTIVE,               /* program, which (0 attrib / 1 uniform), index -> size, blob(u32 type + name) */
    GLW_CHECK_FRAMEBUFFER,        /* target -> status */
    GLW_READ_PIXELS,              /* x, y, w, h -> blob(w*h*4 RGBA, bottom row first) */
    GLW_PRESENT,                  /* -> blob(canvas w*h*4 RGBA, top row first) */
    GLW_FINISH,
    GLW_OP_COUNT
} glw_op;

/* Uniform kinds (GLW_UNIFORM arg1). */
typedef enum glw_ukind {
    GLW_U1F = 0, GLW_U2F, GLW_U3F, GLW_U4F,
    GLW_U1I, GLW_U2I, GLW_U3I, GLW_U4I,
    GLW_UM2, GLW_UM3, GLW_UM4,
    GLW_U1UI, GLW_U2UI, GLW_U3UI, GLW_U4UI,
    GLW_UKIND_COUNT
} glw_ukind;

typedef struct glw_cmd {
    uint16_t op;
    uint16_t nargs;
    uint32_t a[GLW_MAX_ARGS];
    const uint8_t *blob;   /* points into the stream; NULL when blob_len == 0 */
    uint32_t blob_len;
} glw_cmd;

/* Stream header of one flush: [u32 ctx][u32 canvas_w][u32 canvas_h][u32 flags] then records. */
#define GLW_HDR_BYTES 16u
#define GLW_FLAG_WEBGL2 1u
#define GLW_FLAG_ALPHA  2u
#define GLW_FLAG_DEPTH  4u
#define GLW_FLAG_STENCIL 8u
#define GLW_MAX_CONTEXTS 16u

typedef struct glw_hdr { uint32_t ctx, w, h, flags; } glw_hdr;

/* Reads the header. GLW_ERR_SIZE: ctx >= GLW_MAX_CONTEXTS, w or h > GLW_MAX_DIM, unknown flags. */
glw_status glw_read_hdr(const uint8_t *buf, size_t len, glw_hdr *out);
/* Writes the header into 16 bytes. */
void glw_write_hdr(uint8_t out[GLW_HDR_BYTES], const glw_hdr *h);

/* Decodes the record at *pos into *out and advances *pos. 1 = a record, 0 = end of stream,
 * negative = -(glw_status) (the stream is invalid; stop). */
int glw_next(const uint8_t *buf, size_t len, size_t *pos, glw_cmd *out);

/* Validates a whole stream (header + every record). GLW_OK or the first error. *queries gets
 * the number of reply records the GPU process must produce. */
glw_status glw_check(const uint8_t *buf, size_t len, uint32_t *queries);

/* Appends a record to a growing buffer (*buf, *len, *cap; realloc'd). Returns GLW_OK, or
 * GLW_ERR_ARITY/BLOB/SIZE/NULL when the record would not pass glw_next (nothing appended),
 * or GLW_ERR_SIZE on allocation failure. Enumerations are checked by the decoder only. */
glw_status glw_append(uint8_t **buf, size_t *len, size_t *cap, uint16_t op,
                      const uint32_t *args, uint16_t nargs, const void *blob, uint32_t blob_len);

/* Bytes of a tightly packed w x h image of (format, type); 0 for an unknown pair or overflow. */
size_t glw_image_bytes(uint32_t w, uint32_t h, uint32_t format, uint32_t type);

/* Components of a uniform kind (matrices: 4/9/16), 0 if unknown. */
uint32_t glw_uniform_comps(uint32_t kind);

/* Nonzero for the ops that produce a reply record. */
int glw_is_query(uint16_t op);

/* --- replies: [u32 seq][i32 value][u32 blob_len][blob] --- */
typedef struct glw_reply { uint32_t seq; int32_t value; const uint8_t *blob; uint32_t blob_len; } glw_reply;
int glw_reply_next(const uint8_t *buf, size_t len, size_t *pos, glw_reply *out);
glw_status glw_reply_append(uint8_t **buf, size_t *len, size_t *cap, uint32_t seq, int32_t value,
                            const void *blob, uint32_t blob_len);

#endif /* FREEDOM_GL_WIRE_H */
