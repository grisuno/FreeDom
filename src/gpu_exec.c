/*
 * gpu_exec -- runs validated WebGL command streams on the driver (spec/webgl.md). Lives only in
 * the GPU process (or in-process in its test). Page ids are never GL names: each context maps
 * them through its own tables, so a page can only reach objects it created in that context.
 *
 * WebGL rules enforced here because GLES would otherwise read client memory:
 *   - vertexAttribPointer with no ARRAY_BUFFER bound is INVALID_OPERATION (GLES: client pointer);
 *   - a draw with an enabled attribute that has no buffer is INVALID_OPERATION;
 *   - drawElements with no ELEMENT_ARRAY_BUFFER bound is INVALID_OPERATION;
 *   - unpack/pack alignment are pinned to 1 and the stream has no pixelStore: every pixel blob is
 *     exactly the tight size gl_wire checked.
 * Out-of-range reads inside buffers are left to robust buffer access (required at context
 * creation; without it there is no executor).
 */
#define _POSIX_C_SOURCE 200809L

#include "gpu_proc.h"
#include "gl_wire.h"

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>

#include <stdlib.h>
#include <string.h>

enum { K_BUF, K_SHD, K_PRG, K_TEX, K_FBO, K_RBO, K_VAO, K_COUNT };

typedef struct ulocation { GLint loc; uint32_t prog; } ulocation;

typedef struct gctx {
    int live;
    EGLContext egl;
    uint32_t w, h, flags;
    GLuint fbo, color, depth;
    GLuint names[K_COUNT][GLW_MAX_OBJECTS + 1];
    ulocation ulocs[GLW_MAX_OBJECTS + 1];
    uint32_t cur_prog;
    uint32_t bound_fbo;   /* page id bound to FRAMEBUFFER/DRAW (0 = canvas) */
    uint32_t bound_read;  /* page id bound to READ_FRAMEBUFFER */
    GLenum err;           /* WebGL error raised by this executor, reported before glGetError */
} gctx;

struct gpu_exec {
    EGLDisplay dpy;
    gctx *ctx[GLW_MAX_CONTEXTS];
};

static int has_ext(const char *list, const char *name) {
    if (list == NULL) return 0;
    size_t n = strlen(name);
    for (const char *p = list; (p = strstr(p, name)) != NULL; p += n)
        if ((p == list || p[-1] == ' ') && (p[n] == ' ' || p[n] == '\0')) return 1;
    return 0;
}

gpu_exec *gpu_exec_open(void) {
    PFNEGLGETPLATFORMDISPLAYEXTPROC gpd =
        (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
    if (gpd == NULL) return NULL;
    EGLDisplay d = gpd(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL);
    EGLint ma = 0, mi = 0;
    if (d == EGL_NO_DISPLAY || !eglInitialize(d, &ma, &mi)) return NULL;
    const char *ext = eglQueryString(d, EGL_EXTENSIONS);
    if (!has_ext(ext, "EGL_EXT_create_context_robustness") || !has_ext(ext, "EGL_KHR_no_config_context")
        || !has_ext(ext, "EGL_KHR_surfaceless_context") || !eglBindAPI(EGL_OPENGL_ES_API)) {
        eglTerminate(d);
        return NULL;
    }
    gpu_exec *x = (gpu_exec *)calloc(1, sizeof *x);
    if (x == NULL) { eglTerminate(d); return NULL; }
    x->dpy = d;
    return x;
}

static void ctx_free(gpu_exec *x, gctx *c) {
    if (c == NULL) return;
    if (c->live && eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c->egl)) {
        if (c->fbo) glDeleteFramebuffers(1, &c->fbo);
        if (c->color) glDeleteRenderbuffers(1, &c->color);
        if (c->depth) glDeleteRenderbuffers(1, &c->depth);
    }
    eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (c->live) eglDestroyContext(x->dpy, c->egl);
    free(c);
}

void gpu_exec_close(gpu_exec *x) {
    if (x == NULL) return;
    for (uint32_t i = 0; i < GLW_MAX_CONTEXTS; ++i) ctx_free(x, x->ctx[i]);
    eglTerminate(x->dpy);
    free(x);
}

/* The canvas: an FBO with RGBA8 color and (when asked) depth/stencil, cleared to transparent. */
static int canvas_storage(gctx *c, uint32_t w, uint32_t h) {
    if (w == 0) w = 1;
    if (h == 0) h = 1;
    if (c->fbo == 0) glGenFramebuffers(1, &c->fbo);
    if (c->color == 0) glGenRenderbuffers(1, &c->color);
    glBindFramebuffer(GL_FRAMEBUFFER, c->fbo);
    glBindRenderbuffer(GL_RENDERBUFFER, c->color);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA8, (GLsizei)w, (GLsizei)h);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, c->color);
    if (c->flags & (GLW_FLAG_DEPTH | GLW_FLAG_STENCIL)) {
        if (c->depth == 0) glGenRenderbuffers(1, &c->depth);
        glBindRenderbuffer(GL_RENDERBUFFER, c->depth);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, (GLsizei)w, (GLsizei)h);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, c->depth);
    }
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) return -1;
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glClearColor(0, 0, 0, 0);
    glClearDepthf(1.0f);
    glClearStencil(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
    c->w = w;
    c->h = h;
    return 0;
}

static gctx *ctx_get(gpu_exec *x, const glw_hdr *h) {
    gctx *c = x->ctx[h->ctx];
    if (c == NULL) {
        c = (gctx *)calloc(1, sizeof *c);
        if (c == NULL) return NULL;
        EGLint attrs[] = {
            EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 0,
            EGL_CONTEXT_OPENGL_ROBUST_ACCESS_EXT, EGL_TRUE,
            EGL_CONTEXT_OPENGL_RESET_NOTIFICATION_STRATEGY_EXT, EGL_LOSE_CONTEXT_ON_RESET_EXT,
            EGL_NONE
        };
        c->egl = eglCreateContext(x->dpy, EGL_NO_CONFIG_KHR, EGL_NO_CONTEXT, attrs);
        if (c->egl == EGL_NO_CONTEXT) { free(c); return NULL; }
        c->live = 1;
        c->flags = h->flags;
        x->ctx[h->ctx] = c;
        if (!eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c->egl)) return NULL;
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        if (canvas_storage(c, h->w, h->h) != 0) return NULL;
        return c;
    }
    if (!eglMakeCurrent(x->dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c->egl)) return NULL;
    if (c->w != (h->w ? h->w : 1) || c->h != (h->h ? h->h : 1)) {
        if (canvas_storage(c, h->w, h->h) != 0) return NULL;
        GLuint draw = c->bound_fbo ? c->names[K_FBO][c->bound_fbo] : c->fbo;
        glBindFramebuffer(GL_FRAMEBUFFER, draw);
    }
    return c;
}

static void raise_err(gctx *c, GLenum e) { if (c->err == GL_NO_ERROR) c->err = e; }

/* The GL name of page id `id` of kind k; 0 with INVALID_OPERATION when it does not exist. */
static GLuint obj(gctx *c, int k, uint32_t id) {
    GLuint n = id ? c->names[k][id] : 0;
    if (id != 0 && n == 0) raise_err(c, GL_INVALID_OPERATION);
    return n;
}

static float fbits(uint32_t v) { float f; memcpy(&f, &v, sizeof f); return f; }

static int reply(uint8_t **r, size_t *n, size_t *cap, uint32_t seq, int32_t v, const void *b, uint32_t bl) {
    return glw_reply_append(r, n, cap, seq, v, b, bl) == GLW_OK ? 0 : -1;
}

/* Any enabled attribute (index < GLW_MAX_ATTRIBS) whose array has no buffer would make GLES read
 * a client pointer: refuse the draw. */
/* One draw's vertex work, count x instances, within GLW_MAX_DRAW: a single call cannot pin the
 * GPU for the whole deadline (found by fuzz-gpu: 6 M points x many instances). Negative counts
 * pass through to GL, which answers INVALID_VALUE itself. */
static int draw_bounded(gctx *c, uint32_t count, uint32_t inst) {
    if ((int32_t)count <= 0 || (int32_t)inst < 0) return 1;
    uint64_t work = (uint64_t)count * (inst ? inst : 1u);
    if (work <= GLW_MAX_DRAW) return 1;
    raise_err(c, GL_OUT_OF_MEMORY);
    return 0;
}

static int attribs_backed(gctx *c) {
    for (GLuint i = 0; i < GLW_MAX_ATTRIBS; ++i) {
        GLint en = 0, buf = 0;
        glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &en);
        if (!en) continue;
        glGetVertexAttribiv(i, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &buf);
        if (buf == 0) { raise_err(c, GL_INVALID_OPERATION); return 0; }
    }
    return 1;
}

static int elements_backed(gctx *c) {
    GLint eb = 0;
    glGetIntegerv(GL_ELEMENT_ARRAY_BUFFER_BINDING, &eb);
    if (eb == 0) { raise_err(c, GL_INVALID_OPERATION); return 0; }
    return 1;
}

static void do_uniform(gctx *c, const glw_cmd *m) {
    const ulocation *u = &c->ulocs[m->a[0]];
    if (u->prog == 0 || u->prog != c->cur_prog) { raise_err(c, GL_INVALID_OPERATION); return; }
    void *v = malloc(m->blob_len ? m->blob_len : 1);   /* aligned copy of the blob */
    if (v == NULL) { raise_err(c, GL_OUT_OF_MEMORY); return; }
    if (m->blob_len) memcpy(v, m->blob, m->blob_len);
    GLsizei n = (GLsizei)m->a[2];
    GLboolean tr = m->a[3] ? GL_TRUE : GL_FALSE;
    const GLfloat *f = (const GLfloat *)v;
    const GLint *i = (const GLint *)v;
    const GLuint *ui = (const GLuint *)v;
    switch (m->a[1]) {
    case GLW_U1F: glUniform1fv(u->loc, n, f); break;
    case GLW_U2F: glUniform2fv(u->loc, n, f); break;
    case GLW_U3F: glUniform3fv(u->loc, n, f); break;
    case GLW_U4F: glUniform4fv(u->loc, n, f); break;
    case GLW_U1I: glUniform1iv(u->loc, n, i); break;
    case GLW_U2I: glUniform2iv(u->loc, n, i); break;
    case GLW_U3I: glUniform3iv(u->loc, n, i); break;
    case GLW_U4I: glUniform4iv(u->loc, n, i); break;
    case GLW_UM2: glUniformMatrix2fv(u->loc, n, tr, f); break;
    case GLW_UM3: glUniformMatrix3fv(u->loc, n, tr, f); break;
    case GLW_UM4: glUniformMatrix4fv(u->loc, n, tr, f); break;
    case GLW_U1UI: glUniform1uiv(u->loc, n, ui); break;
    case GLW_U2UI: glUniform2uiv(u->loc, n, ui); break;
    case GLW_U3UI: glUniform3uiv(u->loc, n, ui); break;
    case GLW_U4UI: glUniform4uiv(u->loc, n, ui); break;
    default: break;
    }
    free(v);
}

/* NUL-terminated copy of a name blob (gl_wire guarantees 1..GLW_MAX_NAME bytes, no NUL). */
static void name_of(const glw_cmd *m, char out[GLW_MAX_NAME + 1]) {
    memcpy(out, m->blob, m->blob_len);
    out[m->blob_len] = '\0';
}

/* Reads the canvas (or the bound read framebuffer) as RGBA rows. */
static int read_rgba(gctx *c, GLint x0, GLint y0, uint32_t w, uint32_t h, int canvas, uint8_t **out) {
    size_t n = (size_t)w * h * 4u;
    uint8_t *px = (uint8_t *)calloc(n ? n : 1, 1);
    if (px == NULL) return -1;
    GLint prev = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &prev);
    if (canvas) glBindFramebuffer(GL_READ_FRAMEBUFFER, c->fbo);
    if (w && h) glReadPixels(x0, y0, (GLsizei)w, (GLsizei)h, GL_RGBA, GL_UNSIGNED_BYTE, px);
    if (canvas) glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)prev);
    *out = px;
    return 0;
}

static int present(gctx *c, uint8_t **r, size_t *rn, size_t *rcap, uint32_t seq) {
    uint8_t *px = NULL;
    if (read_rgba(c, 0, 0, c->w, c->h, 1, &px) != 0) return -1;
    size_t row = (size_t)c->w * 4u;
    uint8_t *tmp = (uint8_t *)malloc(row ? row : 1);
    if (tmp == NULL) { free(px); return -1; }
    for (uint32_t y = 0; y < c->h / 2; ++y) {   /* GL rows are bottom first */
        uint8_t *a = px + (size_t)y * row, *b = px + (size_t)(c->h - 1 - y) * row;
        memcpy(tmp, a, row); memcpy(a, b, row); memcpy(b, tmp, row);
    }
    free(tmp);
    size_t n = row * c->h;
    for (size_t i = 0; i < n; i += 4) {
        if (!(c->flags & GLW_FLAG_ALPHA)) { px[i + 3] = 255; continue; }
        unsigned a = px[i + 3];   /* premultiplied drawing buffer -> straight RGBA for the canvas */
        if (a != 0 && a != 255)
            for (int k = 0; k < 3; ++k) { unsigned v = (px[i + k] * 255u + a / 2u) / a; px[i + k] = (uint8_t)(v > 255 ? 255 : v); }
    }
    int rc = reply(r, rn, rcap, seq, (int32_t)c->w, px, (uint32_t)n);
    free(px);
    return rc;
}

static GLenum fbo_target_bind(gctx *c, uint32_t target, uint32_t id) {
    GLuint n = id ? obj(c, K_FBO, id) : c->fbo;
    if (id && n == 0) return 0;
    glBindFramebuffer((GLenum)target, n);
    if (target == GL_FRAMEBUFFER) { c->bound_fbo = id; c->bound_read = id; }
    else if (target == GL_DRAW_FRAMEBUFFER) c->bound_fbo = id;
    else c->bound_read = id;
    return 1;
}

/* A WebGL error raised before GL saw the call wins; else GL's own. */
static GLenum take_error(gctx *c) {
    GLenum e = c->err;
    c->err = GL_NO_ERROR;
    if (e != GL_NO_ERROR) return e;
    return glGetError();
}

int gpu_exec_run(gpu_exec *x, const uint8_t *s, size_t len, uint8_t **r, size_t *rn, size_t *rcap) {
    if (x == NULL || s == NULL || r == NULL || rn == NULL || rcap == NULL) return -1;
    glw_hdr h;
    if (glw_read_hdr(s, len, &h) != GLW_OK) return -1;
    gctx *c = ctx_get(x, &h);
    if (c == NULL) return -1;
    size_t pos = GLW_HDR_BYTES;
    uint32_t seq = 0;
    glw_cmd m;
    int k;
    char name[GLW_MAX_NAME + 1];
    while ((k = glw_next(s, len, &pos, &m)) == 1) {
        const uint32_t *a = m.a;
        switch (m.op) {
        case GLW_NOP: case GLW_FINISH: break;
#define CREATE(KIND, GEN) do { if (c->names[KIND][a[0]]) { raise_err(c, GL_INVALID_OPERATION); break; } \
                               GLuint nm = 0; GEN; c->names[KIND][a[0]] = nm; } while (0)
#define DELETE(KIND, DEL) do { GLuint nm = c->names[KIND][a[0]]; if (nm) { DEL; c->names[KIND][a[0]] = 0; } } while (0)
        case GLW_CREATE_BUFFER: CREATE(K_BUF, glGenBuffers(1, &nm)); break;
        case GLW_DELETE_BUFFER: DELETE(K_BUF, glDeleteBuffers(1, &nm)); break;
        case GLW_CREATE_SHADER: CREATE(K_SHD, nm = glCreateShader((GLenum)a[1])); break;
        case GLW_DELETE_SHADER: DELETE(K_SHD, glDeleteShader(nm)); break;
        case GLW_CREATE_PROGRAM: CREATE(K_PRG, nm = glCreateProgram()); break;
        case GLW_DELETE_PROGRAM:
            DELETE(K_PRG, glDeleteProgram(nm));
            for (uint32_t i = 1; i <= GLW_MAX_OBJECTS; ++i) if (c->ulocs[i].prog == a[0]) c->ulocs[i].prog = 0;
            if (c->cur_prog == a[0]) c->cur_prog = 0;
            break;
        case GLW_CREATE_TEXTURE: CREATE(K_TEX, glGenTextures(1, &nm)); break;
        case GLW_DELETE_TEXTURE: DELETE(K_TEX, glDeleteTextures(1, &nm)); break;
        case GLW_CREATE_FRAMEBUFFER: CREATE(K_FBO, glGenFramebuffers(1, &nm)); break;
        case GLW_DELETE_FRAMEBUFFER:
            DELETE(K_FBO, glDeleteFramebuffers(1, &nm));
            if (c->bound_fbo == a[0] || c->bound_read == a[0]) { glBindFramebuffer(GL_FRAMEBUFFER, c->fbo); c->bound_fbo = c->bound_read = 0; }
            break;
        case GLW_CREATE_RENDERBUFFER: CREATE(K_RBO, glGenRenderbuffers(1, &nm)); break;
        case GLW_DELETE_RENDERBUFFER: DELETE(K_RBO, glDeleteRenderbuffers(1, &nm)); break;
        case GLW_CREATE_VAO: CREATE(K_VAO, glGenVertexArrays(1, &nm)); break;
        case GLW_DELETE_VAO: DELETE(K_VAO, glDeleteVertexArrays(1, &nm)); break;
#undef CREATE
#undef DELETE
        case GLW_SHADER_SOURCE: {
            GLuint n = obj(c, K_SHD, a[0]);
            if (!n) break;
            const GLchar *src = (const GLchar *)(m.blob ? (const char *)m.blob : "");
            GLint l = (GLint)m.blob_len;
            glShaderSource(n, 1, &src, &l);
            break;
        }
        case GLW_COMPILE_SHADER: { GLuint n = obj(c, K_SHD, a[0]); if (n) glCompileShader(n); break; }
        case GLW_ATTACH_SHADER: case GLW_DETACH_SHADER: {
            GLuint p = obj(c, K_PRG, a[0]), sh = obj(c, K_SHD, a[1]);
            if (!p || !sh) break;
            if (m.op == GLW_ATTACH_SHADER) glAttachShader(p, sh); else glDetachShader(p, sh);
            break;
        }
        case GLW_LINK_PROGRAM: {
            GLuint p = obj(c, K_PRG, a[0]);
            if (!p) break;
            glLinkProgram(p);
            for (uint32_t i = 1; i <= GLW_MAX_OBJECTS; ++i) if (c->ulocs[i].prog == a[0]) c->ulocs[i].prog = 0;
            break;
        }
        case GLW_USE_PROGRAM: {
            GLuint p = obj(c, K_PRG, a[0]);
            if (a[0] && !p) break;
            glUseProgram(p);
            if (glGetError() == GL_NO_ERROR) c->cur_prog = a[0]; else raise_err(c, GL_INVALID_OPERATION);
            break;
        }
        case GLW_BIND_ATTRIB_LOCATION: {
            GLuint p = obj(c, K_PRG, a[0]);
            if (!p) break;
            name_of(&m, name);
            glBindAttribLocation(p, a[1], name);
            break;
        }
        case GLW_BIND_TEXTURE: { GLuint t = obj(c, K_TEX, a[1]); if (!a[1] || t) glBindTexture((GLenum)a[0], t); break; }
        case GLW_ACTIVE_TEXTURE: glActiveTexture((GLenum)a[0]); break;
        case GLW_TEX_PARAMETERI: glTexParameteri((GLenum)a[0], (GLenum)a[1], (GLint)a[2]); break;
        case GLW_TEX_IMAGE_2D:
            glTexImage2D((GLenum)a[0], (GLint)a[1], (GLint)a[2], (GLsizei)a[3], (GLsizei)a[4], 0,
                         (GLenum)a[5], (GLenum)a[6], m.blob);
            break;
        case GLW_TEX_SUB_IMAGE_2D:
            if (m.blob == NULL) break;   /* zero-size update */
            glTexSubImage2D((GLenum)a[0], (GLint)a[1], (GLint)a[2], (GLint)a[3], (GLsizei)a[4], (GLsizei)a[5],
                            (GLenum)a[6], (GLenum)a[7], m.blob);
            break;
        case GLW_GENERATE_MIPMAP: glGenerateMipmap((GLenum)a[0]); break;
        case GLW_BIND_FRAMEBUFFER: (void)fbo_target_bind(c, a[0], a[1]); break;
        case GLW_FRAMEBUFFER_TEXTURE_2D: {
            if (c->bound_fbo == 0 && a[0] != GL_READ_FRAMEBUFFER) { raise_err(c, GL_INVALID_OPERATION); break; }
            GLuint t = obj(c, K_TEX, a[3]);
            if (a[3] && !t) break;
            glFramebufferTexture2D((GLenum)a[0], (GLenum)a[1], (GLenum)a[2], t, (GLint)a[4]);
            break;
        }
        case GLW_BIND_RENDERBUFFER: { GLuint b = obj(c, K_RBO, a[1]); if (!a[1] || b) glBindRenderbuffer((GLenum)a[0], b); break; }
        case GLW_RENDERBUFFER_STORAGE: {
            GLint cur = 0;
            glGetIntegerv(GL_RENDERBUFFER_BINDING, &cur);
            if (cur == 0 || (GLuint)cur == c->color || (GLuint)cur == c->depth) { raise_err(c, GL_INVALID_OPERATION); break; }
            GLenum f = (GLenum)a[1] == 0x84F9 ? GL_DEPTH24_STENCIL8 : (GLenum)a[1];   /* WebGL 1 DEPTH_STENCIL */
            glRenderbufferStorage((GLenum)a[0], f, (GLsizei)a[2], (GLsizei)a[3]);
            break;
        }
        case GLW_FRAMEBUFFER_RENDERBUFFER: {
            if (c->bound_fbo == 0 && a[0] != GL_READ_FRAMEBUFFER) { raise_err(c, GL_INVALID_OPERATION); break; }
            GLuint b = obj(c, K_RBO, a[3]);
            if (a[3] && !b) break;
            glFramebufferRenderbuffer((GLenum)a[0], (GLenum)a[1], (GLenum)a[2], b);
            break;
        }
        case GLW_BIND_VAO: { GLuint v = obj(c, K_VAO, a[0]); if (!a[0] || v) glBindVertexArray(v); break; }
        case GLW_BIND_BUFFER: { GLuint b = obj(c, K_BUF, a[1]); if (!a[1] || b) glBindBuffer((GLenum)a[0], b); break; }
        case GLW_BUFFER_DATA: {
            void *zero = NULL;
            const void *src = m.blob;
            if (src == NULL && a[2] != 0) { zero = calloc(a[2], 1); if (zero == NULL) { raise_err(c, GL_OUT_OF_MEMORY); break; } src = zero; }
            glBufferData((GLenum)a[0], (GLsizeiptr)a[2], src, (GLenum)a[1]);
            free(zero);
            break;
        }
        case GLW_BUFFER_SUB_DATA: glBufferSubData((GLenum)a[0], (GLintptr)a[1], (GLsizeiptr)m.blob_len, m.blob); break;
        case GLW_VERTEX_ATTRIB_POINTER: case GLW_VERTEX_ATTRIB_IPOINTER: {
            GLint ab = 0;
            glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &ab);
            if (ab == 0) { raise_err(c, GL_INVALID_OPERATION); break; }
            if (m.op == GLW_VERTEX_ATTRIB_POINTER)
                glVertexAttribPointer(a[0], (GLint)a[1], (GLenum)a[2], a[3] ? GL_TRUE : GL_FALSE, (GLsizei)a[4],
                                      (const void *)(uintptr_t)a[5]);
            else
                glVertexAttribIPointer(a[0], (GLint)a[1], (GLenum)a[2], (GLsizei)a[3], (const void *)(uintptr_t)a[4]);
            break;
        }
        case GLW_ENABLE_VAA: glEnableVertexAttribArray(a[0]); break;
        case GLW_DISABLE_VAA: glDisableVertexAttribArray(a[0]); break;
        case GLW_VERTEX_ATTRIB_DIVISOR: glVertexAttribDivisor(a[0], a[1]); break;
        case GLW_VERTEX_ATTRIB4F: glVertexAttrib4f(a[0], fbits(a[1]), fbits(a[2]), fbits(a[3]), fbits(a[4])); break;
        case GLW_UNIFORM: do_uniform(c, &m); break;
        case GLW_VIEWPORT: glViewport((GLint)a[0], (GLint)a[1], (GLsizei)a[2], (GLsizei)a[3]); break;
        case GLW_SCISSOR: glScissor((GLint)a[0], (GLint)a[1], (GLsizei)a[2], (GLsizei)a[3]); break;
        case GLW_CLEAR_COLOR: glClearColor(fbits(a[0]), fbits(a[1]), fbits(a[2]), fbits(a[3])); break;
        case GLW_CLEAR_DEPTH: glClearDepthf(fbits(a[0])); break;
        case GLW_CLEAR_STENCIL: glClearStencil((GLint)a[0]); break;
        case GLW_CLEAR: glClear(a[0]); break;
        case GLW_ENABLE: glEnable((GLenum)a[0]); break;
        case GLW_DISABLE: glDisable((GLenum)a[0]); break;
        case GLW_BLEND_FUNC: glBlendFunc((GLenum)a[0], (GLenum)a[1]); break;
        case GLW_BLEND_FUNC_SEPARATE: glBlendFuncSeparate((GLenum)a[0], (GLenum)a[1], (GLenum)a[2], (GLenum)a[3]); break;
        case GLW_BLEND_EQUATION: glBlendEquation((GLenum)a[0]); break;
        case GLW_BLEND_EQUATION_SEPARATE: glBlendEquationSeparate((GLenum)a[0], (GLenum)a[1]); break;
        case GLW_BLEND_COLOR: glBlendColor(fbits(a[0]), fbits(a[1]), fbits(a[2]), fbits(a[3])); break;
        case GLW_DEPTH_FUNC: glDepthFunc((GLenum)a[0]); break;
        case GLW_DEPTH_MASK: glDepthMask(a[0] ? GL_TRUE : GL_FALSE); break;
        case GLW_COLOR_MASK: glColorMask(a[0] != 0, a[1] != 0, a[2] != 0, a[3] != 0); break;
        case GLW_CULL_FACE: glCullFace((GLenum)a[0]); break;
        case GLW_FRONT_FACE: glFrontFace((GLenum)a[0]); break;
        case GLW_LINE_WIDTH: glLineWidth(fbits(a[0])); break;
        case GLW_POLYGON_OFFSET: glPolygonOffset(fbits(a[0]), fbits(a[1])); break;
        case GLW_STENCIL_FUNC: glStencilFunc((GLenum)a[0], (GLint)a[1], a[2]); break;
        case GLW_STENCIL_OP: glStencilOp((GLenum)a[0], (GLenum)a[1], (GLenum)a[2]); break;
        case GLW_STENCIL_MASK: glStencilMask(a[0]); break;
        case GLW_DRAW_ARRAYS:
            if (draw_bounded(c, a[2], 1) && attribs_backed(c)) glDrawArrays((GLenum)a[0], (GLint)a[1], (GLsizei)a[2]);
            break;
        case GLW_DRAW_ELEMENTS:
            if (draw_bounded(c, a[1], 1) && attribs_backed(c) && elements_backed(c))
                glDrawElements((GLenum)a[0], (GLsizei)a[1], (GLenum)a[2], (const void *)(uintptr_t)a[3]);
            break;
        case GLW_DRAW_ARRAYS_INSTANCED:
            if (draw_bounded(c, a[2], a[3]) && attribs_backed(c)) glDrawArraysInstanced((GLenum)a[0], (GLint)a[1], (GLsizei)a[2], (GLsizei)a[3]);
            break;
        case GLW_DRAW_ELEMENTS_INSTANCED:
            if (draw_bounded(c, a[1], a[4]) && attribs_backed(c) && elements_backed(c))
                glDrawElementsInstanced((GLenum)a[0], (GLsizei)a[1], (GLenum)a[2], (const void *)(uintptr_t)a[3],
                                        (GLsizei)a[4]);
            break;
        case GLW_DRAW_BUFFERS: {
            GLenum b[8];
            for (uint32_t i = 0; i < a[0]; ++i) b[i] = (GLenum)a[1 + i];
            if (c->bound_fbo == 0) {   /* the canvas: BACK maps to our color attachment */
                if (a[0] != 1 || (b[0] != GL_BACK && b[0] != GL_NONE)) { raise_err(c, GL_INVALID_OPERATION); break; }
                b[0] = b[0] == GL_BACK ? GL_COLOR_ATTACHMENT0 : GL_NONE;
            }
            glDrawBuffers((GLsizei)a[0], b);
            break;
        }
        /* --- queries --- */
        case GLW_GET_ERROR:
            if (reply(r, rn, rcap, seq++, (int32_t)take_error(c), NULL, 0) != 0) return -1;
            break;
        case GLW_GET_SHADER_PARAM: case GLW_GET_PROGRAM_PARAM: {
            int sh = m.op == GLW_GET_SHADER_PARAM;
            GLuint n = obj(c, sh ? K_SHD : K_PRG, a[0]);
            GLint v = 0;
            if (n) { if (sh) glGetShaderiv(n, (GLenum)a[1], &v); else glGetProgramiv(n, (GLenum)a[1], &v); }
            if (reply(r, rn, rcap, seq++, n ? (int32_t)v : -1, NULL, 0) != 0) return -1;
            break;
        }
        case GLW_GET_SHADER_INFO_LOG: case GLW_GET_PROGRAM_INFO_LOG: {
            int sh = m.op == GLW_GET_SHADER_INFO_LOG;
            GLuint n = obj(c, sh ? K_SHD : K_PRG, a[0]);
            char log[8192];
            GLsizei got = 0;
            if (n) { if (sh) glGetShaderInfoLog(n, sizeof log, &got, log); else glGetProgramInfoLog(n, sizeof log, &got, log); }
            if (got < 0) got = 0;
            if ((size_t)got >= sizeof log) got = (GLsizei)(sizeof log - 1);
            if (reply(r, rn, rcap, seq++, n ? 0 : -1, log, (uint32_t)got) != 0) return -1;
            break;
        }
        case GLW_GET_ATTRIB_LOCATION: {
            GLuint p = obj(c, K_PRG, a[0]);
            GLint loc = -1;
            if (p) { name_of(&m, name); loc = glGetAttribLocation(p, name); }
            if (reply(r, rn, rcap, seq++, loc, NULL, 0) != 0) return -1;
            break;
        }
        case GLW_GET_UNIFORM_LOCATION: {
            GLuint p = obj(c, K_PRG, a[0]);
            GLint loc = -1;
            if (p) { name_of(&m, name); loc = glGetUniformLocation(p, name); }
            if (loc >= 0) { c->ulocs[a[1]].loc = loc; c->ulocs[a[1]].prog = a[0]; }
            else c->ulocs[a[1]].prog = 0;
            if (reply(r, rn, rcap, seq++, loc >= 0 ? 1 : 0, NULL, 0) != 0) return -1;
            break;
        }
        case GLW_GET_ACTIVE: {
            GLuint p = obj(c, K_PRG, a[0]);
            GLint count = 0, size = 0;
            GLenum type = 0;
            GLsizei nl = 0;
            uint8_t out[4 + GLW_MAX_NAME];
            if (p) glGetProgramiv(p, a[1] ? GL_ACTIVE_UNIFORMS : GL_ACTIVE_ATTRIBUTES, &count);
            if (p && a[2] < (uint32_t)count) {
                char *nm = (char *)out + 4;
                if (a[1]) glGetActiveUniform(p, a[2], GLW_MAX_NAME, &nl, &size, &type, nm);
                else glGetActiveAttrib(p, a[2], GLW_MAX_NAME, &nl, &size, &type, nm);
                if (nl < 0) nl = 0;
                if (nl > (GLsizei)GLW_MAX_NAME - 1) nl = GLW_MAX_NAME - 1;
            } else if (p) raise_err(c, GL_INVALID_VALUE);
            memcpy(out, &type, 4);
            if (reply(r, rn, rcap, seq++, size > 0 ? size : -1, out, size > 0 ? 4u + (uint32_t)nl : 0) != 0) return -1;
            break;
        }
        case GLW_CHECK_FRAMEBUFFER:
            if (reply(r, rn, rcap, seq++, (int32_t)glCheckFramebufferStatus((GLenum)a[0]), NULL, 0) != 0) return -1;
            break;
        case GLW_READ_PIXELS: {
            uint8_t *px = NULL;
            int canvas = c->bound_read == 0;
            if (read_rgba(c, (GLint)a[0], (GLint)a[1], a[2], a[3], canvas, &px) != 0) return -1;
            int rc = reply(r, rn, rcap, seq++, 0, px, a[2] * a[3] * 4u);
            free(px);
            if (rc != 0) return -1;
            break;
        }
        case GLW_PRESENT:
            if (present(c, r, rn, rcap, seq++) != 0) return -1;
            break;
        default: break;
        }
    }
    glFlush();
    return k == 0 ? 0 : -1;
}
