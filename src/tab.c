/*
 * tab — the tab: a confined renderer worker and the parent that drives it
 * (include/tab.h, spec/tab.md). This unit holds the wire helpers both sides share,
 * the worker entry dispatch and the parent's spawn/lifeline/configuration API. The
 * other tab_* units split from it share src/tab_internal.h.
 */

#define _GNU_SOURCE

#include "file_grant.h"
#include "tab_internal.h"
#include "gpu_proc.h"

static int read_view_raw(int fd, pv_view **out);

_Thread_local tab_iobuf tl_rbuf = { .fd = -1 };
_Thread_local tab_iobuf tl_wbuf = { .fd = -1 };

int tab_wflush(void) {
    int rc = 0;
    if (tl_wbuf.fd >= 0 && tl_wbuf.len > 0) rc = write_full(tl_wbuf.fd, tl_wbuf.buf, tl_wbuf.len);
    tl_wbuf.len = 0;
    return rc;
}

/* The buffered pipe I/O of the tab protocol. Every tab unit calls tab_read_full /
 * tab_write_full by name; only these wrappers reach util.h's raw read_full/write_full.
 * (A macro that renamed the raw calls further down the file used to do this, and
 * turned these wrappers into self-recursion as soon as it was visible above them.) */
int tab_write_full(int fd, const void *buf, size_t n) {
    if (!tl_wbuf.armed || tl_wbuf.fd != fd) return write_full(fd, buf, n);
    if (n > TAB_IOBUF_BYTES) {                       /* big payload: order first, then direct */
        if (tab_wflush() != 0) return -1;
        return write_full(fd, buf, n);
    }
    if (tl_wbuf.len + n > TAB_IOBUF_BYTES && tab_wflush() != 0) return -1;
    memcpy(tl_wbuf.buf + tl_wbuf.len, buf, n);
    tl_wbuf.len += n;
    return 0;
}

int tab_read_full(int fd, void *buf, size_t n) {
    uint8_t *out = (uint8_t *)buf;
    if (tl_rbuf.fd == fd && tl_rbuf.pos < tl_rbuf.len) {
        size_t take = tl_rbuf.len - tl_rbuf.pos;
        if (take > n) take = n;
        memcpy(out, tl_rbuf.buf + tl_rbuf.pos, take);
        tl_rbuf.pos += take;
        out += take;
        n -= take;
        if (n == 0) return 0;
    }
    if (!tl_rbuf.armed || tl_rbuf.fd != fd || n >= TAB_IOBUF_BYTES) return read_full(fd, out, n);
    while (n > 0) {
        ssize_t r = read(fd, tl_rbuf.buf, TAB_IOBUF_BYTES);
        if (r < 0) { if (errno == EINTR) continue; tl_rbuf.pos = tl_rbuf.len = 0; return -1; }
        if (r == 0) { tl_rbuf.pos = tl_rbuf.len = 0; return -1; }
        size_t take = (size_t)r < n ? (size_t)r : n;
        memcpy(out, tl_rbuf.buf, take);
        tl_rbuf.pos = take;
        tl_rbuf.len = (size_t)r;
        out += take;
        n -= take;
    }
    return 0;
}

/* A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile
 * worker cannot hand the painter an unbounded rectangle). */
static int clip_pm_ok(int32_t v) {
    return (v >= -CSS_PCT_MAX && v <= CSS_PCT_MAX) ? (int)v : 0;
}

/* A radial-gradient length off the wire (cg_radial encoding, css_gradient.h). Anything outside it
 * is the caller's default. */
static int rad_len_ok(int32_t v, int dflt) {
    if (v == CG_LEN_UNSET) return v;
    if (v >= 0 && v <= 1000000) return v;
    if (v < 0 && v >= -100001) return v;
    if (v < CG_NEG_PM && v >= CG_NEG_END) return v;
    return dflt;
}

/* --- worker entry dispatch (the re-exec'd image lands here from main) --- */

/* Parses one strictly-decimal, non-negative, sanely-bounded fd. Fail-closed. */
static int parse_worker_fd(const char *s, int *out) {
    if (s == NULL || *s == '\0') return 0;
    long v = 0;
    for (const char *p = s; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') return 0;
        v = v * 10 + (*p - '0');
        if (v > 1048576) return 0; /* far above any real fd; reject as garbage */
    }
    *out = (int)v;
    return 1;
}

int tab_parse_worker_args(int argc, const char *const *argv, int *rfd, int *wfd) {
    if (argc < 4 || argv == NULL || rfd == NULL || wfd == NULL) return 0;
    if (argv[1] == NULL || strcmp(argv[1], "--tab-worker") != 0) return 0;
    int a = -1, b = -1;
    if (!parse_worker_fd(argv[2], &a) || !parse_worker_fd(argv[3], &b)) return 0;
    *rfd = a;
    *wfd = b;
    return 1;
}

void tab_worker_dispatch(int argc, char **argv) {
    int rfd = -1, wfd = -1;
    if (!tab_parse_worker_args(argc, (const char *const *)argv, &rfd, &wfd))
        return; /* not a worker invocation: the caller's main() proceeds normally */
    tab_worker_run(rfd, wfd); /* confines, serves the request loop */
    _exit(0);                 /* never returns to main(): no atexit/LSan under seccomp */
}

/* A write to a dead child must not kill the parent with SIGPIPE. Idempotent;
 * no module-level mutable state of our own (the disposition is process-wide). */
void ignore_sigpipe(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &sa, NULL);
}

void tab_refresh_alive(tab *t) {
    if (t == NULL || t->reaped || t->pid <= 0) return;
    int st;
    pid_t r = waitpid(t->pid, &st, WNOHANG);
    if (r == t->pid) {
        if (getenv("FREEDOM_DEBUG_WORKER") != NULL) {
            if (WIFSIGNALED(st))
                fprintf(stderr, "[worker] killed by signal %d\n", WTERMSIG(st));
            else if (WIFEXITED(st))
                fprintf(stderr, "[worker] exited %d\n", WEXITSTATUS(st));
        }
        t->alive = 0; t->reaped = 1;
    }
    else if (r < 0 && errno == ECHILD) { t->alive = 0; t->reaped = 1; }
    /* r == 0: still running, liveness unchanged. */
}

/* The motion table (spec/motion.md 3): counts, then the three arrays as they are; nothing in them is a
 * pointer, and cmo_table_ok judges every number before anyone reads one. */
static int read_motion(int fd, cmo_table *t) {
    uint32_t h[3];
    if (tab_read_full(fd, h, sizeof h) != 0 || h[0] > CMO_MAX_SPECS || h[1] > CMO_MAX_KF || h[2] > CMO_MAX_NODES) return -1;
    if (h[2] == 0) return h[0] == 0 && h[1] == 0 ? 0 : -1;
    t->spec = (cmo_css *)calloc((size_t)h[0] + 1, sizeof *t->spec);
    t->kf = (cmo_kf *)calloc((size_t)h[1] + 1, sizeof *t->kf);
    t->node = (cmo_node *)calloc(h[2], sizeof *t->node);
    if (t->spec == NULL || t->kf == NULL || t->node == NULL) return -1;
    t->nspec = t->capspec = h[0];
    t->nkf = t->capkf = h[1];
    t->nnode = t->capnode = h[2];
    if ((h[0] && tab_read_full(fd, t->spec, h[0] * sizeof *t->spec) != 0) || (h[1] && tab_read_full(fd, t->kf, h[1] * sizeof *t->kf) != 0)
        || tab_read_full(fd, t->node, h[2] * sizeof *t->node) != 0) return -1;
    return cmo_table_ok(t) ? 0 : -1;
}

/* The link table: [nhref][n][nblank], each href as a field, n (node, index) pairs, nblank indexes. */
static int read_links(int fd, pv_links *l) {
    uint32_t h[3];
    if (tab_read_full(fd, h, sizeof h) != 0 || h[0] > FC_LINKS_MAX || h[1] > FC_LINKS_MAX
        || h[2] > FC_LINKS_MAX) return -1;
    for (uint32_t i = 0; i < h[0]; ++i) {
        char *s = NULL;
        size_t n = 0;
        if (read_field(fd, &s, &n) != 0) return -1;
        int ok = s != NULL && pv_links_href(l, s, n) == (int)i;
        free(s);
        if (!ok) return -1;
    }
    for (uint32_t i = 0; i < h[1]; ++i) {
        int32_t e[2];
        if (tab_read_full(fd, e, sizeof e) != 0 || pv_links_add(l, (dom_node_id)e[0], e[1]) != 0) return -1;
    }
    for (uint32_t i = 0; i < h[2]; ++i) {
        int32_t b;
        if (tab_read_full(fd, &b, sizeof b) != 0 || pv_links_blank_add(l, b) != 0) return -1;
    }
    return 0;
}

static int read_field_max(int fd, char **out, size_t *out_len, size_t max);

/* Read one length-prefixed owned field from the child, capped against
 * amplification. *out is NUL-terminated. */
int read_field(int fd, char **out, size_t *out_len) { return read_field_max(fd, out, out_len, TAB_MAX_INPUT); }

static int read_field_max(int fd, char **out, size_t *out_len, size_t max) {
    size_t n = 0;
    if (tab_read_full(fd, &n, sizeof n) != 0) return -1;
    if (n > max) return -1;
    if (n == (size_t)-1) return -1;
    char *buf = (char *)malloc(n + 1);
    if (buf == NULL) return -1;
    if (n != 0 && tab_read_full(fd, buf, n) != 0) { free(buf); return -1; }
    buf[n] = '\0';
    *out = buf;
    *out_len = n;
    return 0;
}
int read_view(int fd, pv_view **out) {
    if (tl_rbuf.fd != fd) { tl_rbuf.fd = fd; tl_rbuf.pos = tl_rbuf.len = 0; }
    tl_rbuf.armed = 1;
    int rc = read_view_raw(fd, out);
    tl_rbuf.armed = 0;      /* leftover bytes stay for the next reader of this fd */
    if (rc != 0) tl_rbuf.pos = tl_rbuf.len = 0;
    return rc;
}
static int read_view_raw(int fd, pv_view **out) {
    *out = NULL;
    size_t n = 0;
    if (tab_read_full(fd, &n, sizeof n) != 0) return -1;
    if (n > TAB_MAX_RUNS) return -1;

    pv_view *v = pv_new();
    if (v == NULL) return -1;

    for (size_t i = 0; i < n; ++i) {
        int32_t head[6];
        if (tab_read_full(fd, head, sizeof head) != 0) { pv_free(v); return -1; }
        int32_t kind = head[0], heading = head[1], bold = head[2],
                italic = head[3], indent = head[4], brk = head[5];
        char *text = NULL, *href = NULL, *src = NULL, *poster = NULL, *name = NULL, *value = NULL;
        size_t tl = 0, hl = 0, sl = 0, pl = 0, nl = 0, vl = 0;
        if (read_field(fd, &text, &tl) != 0) { pv_free(v); return -1; }
        if (read_field(fd, &href, &hl) != 0) { free(text); pv_free(v); return -1; }
        if (read_field(fd, &src, &sl) != 0) { free(text); free(href); pv_free(v); return -1; }
        if (read_field(fd, &poster, &pl) != 0) { free(text); free(href); free(src); pv_free(v); return -1; }

        /* Block A + grid array + block B: contiguous fixed-width scalars, same order
         * write_view emits them. Reading each block in one shot (not field by field)
         * makes a wire desync structurally hard -- the arrays list the fields once,
         * exactly like the box-def f[] array below. */
        int32_t a[TAB_WIRE_A_N], gtw[PV_GRID_TRACKS + 1], b[TAB_WIRE_B_N];
        if (tab_read_full(fd, a, sizeof a) != 0
         || tab_read_full(fd, gtw, sizeof gtw) != 0
         || tab_read_full(fd, b, sizeof b) != 0) {
            free(text); free(href); free(src); free(poster); pv_free(v); return -1;
        }
        int32_t img_w = a[0], img_h = a[1], fg = a[2], bg = a[3], talign = a[4],
                fscale = a[5], lscale = a[6], deco = a[7], ffam = a[8], ttrans = a[9],
                lspc = a[10], wspc = a[11], shdx = a[12], shdy = a[13], shcol = a[14],
                opac = a[15], valgn = a[16], tindent = a[17], wspace = a[18],
                toverflow = a[19], wbreak = a[20], tdeco_color = a[21], tdeco_style = a[22],
                tdeco_thick = a[23], ttsize = a[24], tdir = a[25], tfvar = a[26],
                tlpos = a[27], tirend = a[28], tcaret = a[29], tobject_fit = a[30],
                cid = a[31], cdisp = a[32], cgap = a[33], cjust = a[34], ccols = a[35], crows = a[36],
                rvis = a[37], robjpos = a[38], tul_off = a[39];
        int32_t fgrow = b[0], fshrink = b[1], fbasis = b[2], forder = b[3], fdir = b[4],
                citem = b[5], cwrap = b[6], crgap = b[7], calign = b[8], fself = b[9],
                flside = b[10], flid = b[11], flclear = b[12], bl = b[13], br = b[14],
                bw = b[15], bcenter = b[16], bmt = b[17], bmb = b[18], bwpct = b[19],
                blkid = b[20], nodeid = b[21], itype = b[22], fid = b[23], method = b[24],
                ckd = b[25], fabs_flag = b[34],
                flml = b[44], flmlpct = b[45], flmr = b[46], flmrpct = b[47],
                floid = b[48], floside = b[49], floml = b[50], flomlpct = b[51],
                flomr = b[52], flomrpct = b[53];
        char *opts = NULL;
        size_t ol = 0;
        if (read_field(fd, &opts, &ol) != 0) {
            free(text); free(href); free(src); free(poster); pv_free(v); return -1;
        }
        if (read_field(fd, &name, &nl) != 0) { free(text); free(href); free(src); free(poster); free(opts); pv_free(v); return -1; }
        if (read_field(fd, &value, &vl) != 0) {
            free(text); free(href); free(src); free(poster); free(name); free(opts); pv_free(v); return -1;
        }
        char *fontl = NULL;
        size_t fll = 0;
        if (read_field(fd, &fontl, &fll) != 0) {
            free(text); free(href); free(src); free(poster); free(name); free(value);
            free(opts); pv_free(v); return -1;
        }

        pv_status st;
        if (kind == PV_INPUT) {
            st = pv_append_input(v, heading, brk, (pv_input_type)itype, text,
                                 (nl > 0) ? name : NULL, (vl > 0) ? value : NULL,
                                 (hl > 0) ? href : NULL, (int)fid, (int)method);
        } else if (kind == PV_IMAGE) {
            /* An EMPTY src is a broken image (HTML 4.8.3), not text: page_view emits
             * it for an <img> with alt or a declared box and no usable source, and
             * every downstream decision blocks the "" without a fetch. Demoting it
             * here lost the reserved box in the real browser while the page_view
             * tests (which never cross the pipe) stayed green. */
            st = pv_append_image(v, heading, brk, text, (src != NULL) ? src : "",
                                 img_w, img_h);
        } else if (kind == PV_VIDEO && sl > 0) {
            st = pv_append_video(v, heading, brk, text, src,
                                 (pl > 0) ? poster : NULL, img_w, img_h);
        } else if (kind == PV_SVG) {
            /* Inline SVG markup rides the text field. Without this branch the run
             * degraded to PV_TEXT and the page painted its own <svg> source as
             * prose -- the recurring "a new kind that does not cross the pipe is a
             * silently dead feature" trap. */
            st = pv_append_svg(v, heading, brk, (text != NULL) ? text : "", img_w, img_h);
        } else {
            pv_kind k = (kind == PV_LINK && hl > 0) ? PV_LINK : PV_TEXT;
            st = pv_append(v, k, heading, brk, text, (hl > 0) ? href : NULL);
        }
        free(text);
        free(href);
        free(src);
        free(poster);
        free(name);
        free(value);
        if (st != PV_OK) { free(opts); free(fontl); pv_free(v); return -1; }
        /* Input-specific: checked and select options from the wire. */
        if (kind == PV_INPUT) {
            pv_set_input_checked(v, (int)ckd);
            /* Hostile worker: only the three representable shapes survive. */
            int32_t ph = b[58];
            pv_set_input_extent(v, (int)b[72], (int)b[73]);
            pv_set_input_placeholder(v, (ph == PV_PH_HIDDEN || (ph >= 0 && ph <= 0xffffff))
                                        ? (int)ph : PV_PH_THEME);
            if (ol > 0 && opts != NULL)
                pv_set_input_select_opts(v, opts);
        }
        if (kind == PV_IMAGE || kind == PV_VIDEO) {
            v->runs[v->count - 1].img_h_css = (b[60] & 1) != 0;
            v->runs[v->count - 1].img_inline = (b[60] & 2) != 0;
            v->runs[v->count - 1].img_lazy = (b[60] & 4) != 0;
            v->runs[v->count - 1].img_strut = (b[60] & 8) != 0;
        }
        free(opts);
        if (kind == PV_TEXT || kind == PV_LINK) {
            pv_run *mr = &v->runs[v->count - 1];
            int ok = b[74] > 0 && mr->text != NULL && (size_t)b[74] <= strlen(mr->text);
            mr->marker_len = ok ? (int)b[74] : 0;
            if (b[77] > 0 && b[77] <= CSS_FONT_ONE * 64) {
                mr->strut_fs = (int)b[77];
                mr->strut_lh = (b[78] > 0 && b[78] <= CSS_LINE_ABS_BASE + CSS_LINE_ABS_MAX_PX) ? (int)b[78] : 0;
                mr->strut_family = (b[79] >= 0 && b[79] <= CSS_FF_FANTASY) ? (int)b[79] : PV_STRUT_OWN_FONT;
                mr->strut_face = (unsigned)b[80];
            }
            mr->clear_before = (b[76] >= 0 && b[76] <= CSS_CLEAR_BOTH) ? (int)b[76] : 0;
            mr->marker_rgb = (b[75] >= 0 && b[75] <= 0xffffff) ? (int)b[75] : -1;
        }
        /* The text extensions ride every run kind (an input's caret_color and an
         * image's image_rendering would vanish inside the old non-input branch). */
        {
            pv_text_ext e;
            pv_text_ext_reset(&e);
            e.font_family = (int)ffam; e.text_transform = (int)ttrans;
            e.letter_spacing = (int)lspc; e.word_spacing = (int)wspc;
            e.shadow_dx = (int)shdx; e.shadow_dy = (int)shdy; e.shadow_color = (int)shcol;
            e.opacity = (int)opac; e.valign = (int)valgn; e.text_indent = (int)tindent;
            e.white_space = (int)wspace;
            e.text_overflow = (int)toverflow; e.word_break = (int)wbreak;
            e.visibility = (int)rvis;
            e.text_decoration_color = (int)tdeco_color;
            e.text_decoration_style = (int)tdeco_style;
            e.text_decoration_thickness = (int)tdeco_thick;
            e.text_underline_offset = (int)tul_off;
            e.tab_size = (int)ttsize; e.direction = (int)tdir;
            e.font_variant = (int)tfvar; e.list_style_pos = (int)tlpos;
            e.image_rendering = (int)tirend; e.caret_color = (int)tcaret;
            e.object_fit = (int)tobject_fit;
            /* A hostile worker's packed position is range-checked like every
             * other field it sends: out of range means "not declared". */
            e.object_pos = (CSS_OBJPOS_X(robjpos) >= 0 && CSS_OBJPOS_X(robjpos) <= 1000 &&
                            CSS_OBJPOS_Y(robjpos) >= 0 && CSS_OBJPOS_Y(robjpos) <= 1000)
                           ? (int)robjpos : 0;
            e.fontface = (unsigned)b[57];
            /* A hostile worker's offset is bounded like the context walk's own. */
            if (b[70] >= -PV_RAISE_MAX && b[70] <= PV_RAISE_MAX) e.rel_dx = (int)b[70];
            if (b[71] >= -PV_RAISE_MAX && b[71] <= PV_RAISE_MAX) e.rel_dy = (int)b[71];
            e.text_balance = (b[59] & 1) ? 1 : 0;
            e.user_select = (b[59] & 16) ? CSS_US_NONE : CSS_US_UNSET;
            /* A hostile worker's list is bounded like the cascade's own (anything
             * longer is not something css_style could have produced): fail closed
             * to the generic bucket. */
            if (fll > 0 && fll < sizeof e.font_list && fontl != NULL)
                memcpy(e.font_list, fontl, fll + 1);
            pv_set_text_ext(v, &e);
            v->runs[v->count - 1].ctl_bare = (b[59] & 2) ? 1 : 0;
            v->runs[v->count - 1].bg_inline = (b[59] & 4) ? 1 : 0;
            v->runs[v->count - 1].ctl_dark = (b[59] & 8) ? 1 : 0;
            v->runs[v->count - 1].ctl_lock = (int)((b[59] >> 5) & 3);
            free(fontl);
            fontl = NULL;
            /* gradient text, 2026-07-19: already resolved at build time, so it
             * travels verbatim (block B tail) and lands via the direct setter. */
            {
                int gtc[4] = { (int)b[29], (int)b[30], (int)b[31], (int)b[32] };
                pv_set_grad_text(v, (int)b[27], (int)b[28], gtc);
            }
        }
        /* A control carries its own text style too (its author font and colour). */
        pv_set_emphasis(v, (int)bold, (int)italic);
        pv_set_color(v, (int)fg);
        pv_set_text_style(v, (int)talign, (int)fscale, (int)fabs_flag, (int)lscale, (int)deco);
        if (kind != PV_INPUT) {
            pv_set_indent(v, (int)indent);
            pv_set_bgcolor(v, (int)bg);
            pv_set_container(v, (int)cid, (int)cdisp, (int)cgap, (int)cjust, (int)ccols,
                             (int)cwrap, (int)crgap, (int)calign);
            pv_set_grid_rows(v, (int)crows);
            pv_set_cont_box(v, (int)b[33]);
            {
                int gw[PV_GRID_TRACKS];
                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) gw[gk] = (int)gtw[gk];
                pv_set_grid(v, gw, PV_GRID_TRACKS, (int)gtw[PV_GRID_TRACKS]);
                pv_set_row_span(v, (int)b[26]);
                /* Resolved named-grid cell, 2026-08-14. */
                pv_set_grid_area(v, (int)b[40], (int)b[41]);
            }
            pv_set_flex(v, (int)fgrow, (int)fshrink, (int)fbasis, (int)forder, (int)fdir,
                       (int)fself);
            pv_set_flex_mauto(v, (int)b[54]);
            pv_set_cont_item(v, (int)citem);
            pv_set_float(v, (int)flside, (int)flid, (int)flclear,
                         (int)flml, (int)flmlpct, (int)flmr, (int)flmrpct,
                         (int)floid, (int)floside,
                         (int)floml, (int)flomlpct, (int)flomr, (int)flomrpct);
            pv_set_float_w(v, (int)b[61], (int)b[62], (b[63] >= -1) ? (int)b[63] : -1,
                           (int)b[67], (int)b[68], (b[69] >= -1) ? (int)b[69] : -1);
            pv_set_box(v, (int)bl, (int)br, (int)bw, (int)bcenter, (int)bmt, (int)bmb);
            /* Both halves of the box placement travel together, and are combined
             * only at layout (bx_lp_px): setting one without the other would make
             * the pair disagree about the same property. */
            pv_set_box_pct(v, (int)bwpct, (int)b[36], (int)b[37],
                           (int)b[38], (int)b[39]);
            pv_set_box_maxw(v, (int)b[55], (int)b[56]);
        } else {
            /* An input skips the text-presentation restore above (its value/label
             * handling owns those slots), but its flex/grid container membership must
             * still ride the wire: a <select>/<input> inside a flex column is one of
             * that column's items. Dropping it left cont_id -1, which BREAKS the
             * container's maximal run in the layout loop and stacked the flex row into
             * a narrow column (jkanime's player). Mirrors the emission side, where a
             * control now carries the same annotation as text runs. */
            pv_set_container(v, (int)cid, (int)cdisp, (int)cgap, (int)cjust, (int)ccols,
                             (int)cwrap, (int)crgap, (int)calign);
            pv_set_grid_rows(v, (int)crows);
            pv_set_cont_box(v, (int)b[33]);
            {
                int gw[PV_GRID_TRACKS];
                for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) gw[gk] = (int)gtw[gk];
                pv_set_grid(v, gw, PV_GRID_TRACKS, (int)gtw[PV_GRID_TRACKS]);
                pv_set_row_span(v, (int)b[26]);
                /* Resolved named-grid cell, 2026-08-14. */
                pv_set_grid_area(v, (int)b[40], (int)b[41]);
            }
            pv_set_flex(v, (int)fgrow, (int)fshrink, (int)fbasis, (int)forder, (int)fdir,
                       (int)fself);
            pv_set_flex_mauto(v, (int)b[54]);
            pv_set_cont_item(v, (int)citem);
            pv_set_float(v, (int)flside, (int)flid, (int)flclear,
                         (int)flml, (int)flmlpct, (int)flmr, (int)flmrpct,
                         (int)floid, (int)floside,
                         (int)floml, (int)flomlpct, (int)flomr, (int)flomrpct);
            pv_set_float_w(v, (int)b[61], (int)b[62], (b[63] >= -1) ? (int)b[63] : -1,
                           (int)b[67], (int)b[68], (b[69] >= -1) ? (int)b[69] : -1);
        }
        /* block_id/node_id ride EVERY run kind: an input's own box (position:
         * absolute, opacity:0 -- the checkbox-hack pattern) travelled on the
         * wire but was dropped inside the non-input branch, so form controls
         * never reached the positioned/box pipeline (the P5 known limitation). */
        pv_set_block_id(v, (int)blkid);
        pv_set_node_id(v, (dom_node_id)nodeid);
        /* ua_tag rides here, in the shared tail, for the same reason block_id does:
         * it is structure and belongs to EVERY run kind, replaced ones included. */
        pv_set_ua_tag(v, (int)b[35]);
        /* The replaced element's own box, in the shared tail for the same reason:
         * it is structure. Only the replaced kinds ever have one (-1 otherwise). */
        pv_set_own_box(v, (int)b[42]);
        /* Out-of-flow subtree membership, in the shared tail: structure for
         * every run kind. */
        pv_set_oof(v, (int)b[43]);
        pv_set_br_line(v, (int)b[64]);
        pv_set_block_node(v, (dom_node_id)(uint32_t)b[65]);
        pv_set_justify_self(v, (int)b[66]);
    }

    /* Box engine (Step D): the box tree, same order/shape as write_view. Bounded by
     * TAB_MAX_RUNS against a hostile child inflating the count. 2026-07-10 batch
     * adds 4 author vertical-dim fields at the end (h/min_h/max_h/min_w). */
    size_t nb = 0;
    if (tab_read_full(fd, &nb, sizeof nb) != 0) { pv_free(v); return -1; }
    if (nb > TAB_MAX_RUNS) { pv_free(v); return -1; }
    for (size_t bi = 0; bi < nb; ++bi) {
        int32_t f[TAB_WIRE_BOX_F_N];
        if (tab_read_full(fd, f, sizeof f) != 0) { pv_free(v); return -1; }
        pv_box_def bd = {
            .parent_id = f[0], .box_sizing = f[1],
            .pad_t = f[2], .pad_r = f[3], .pad_b = f[4], .pad_l = f[5],
            .bord_tw = f[6], .bord_rw = f[7], .bord_bw = f[8], .bord_lw = f[9],
            .bord_ts = f[10], .bord_rs = f[11], .bord_bs = f[12], .bord_ls = f[13],
            .bord_tc = f[14], .bord_rc = f[15], .bord_bc = f[16], .bord_lc = f[17],
            .border_radius = f[18],
            .bsh_dx = f[19], .bsh_dy = f[20], .bsh_blur = f[21], .bsh_spread = f[22],
            .bsh_color = f[23], .bsh_inset = f[24],
            .outline_w = f[25], .outline_style = f[26], .outline_color = f[27],
            .box_l = f[28], .box_r = f[29], .box_w = f[30], .box_center = f[31],
            .bg_rgb = f[32],
            .position = f[33],
            .inset_top = f[34], .inset_right = f[35],
            .inset_bottom = f[36], .inset_left = f[37],
            .z_index = f[38],
            .visibility = f[39],
            .overflow_x = f[40], .overflow_y = f[41],
            .cursor = f[42],
            .outline_offset = f[43],
            .aspect_num = f[44], .aspect_den = f[45],
            /* 2026-07-10 batch (4 appended fields). */
            .box_h = f[46], .box_min_h = f[47], .box_max_h = f[48], .box_min_w = f[49],
            /* 2026-07-10 wiring batch: pointer-events. */
            .pointer_events = f[50],
            /* Hito 32: symbolic per-mille width cap. */
            .box_w_pct = f[51],
            /* linear-gradient background (2026-07-11). */
            .grad_n = f[52], .grad_angle = f[53],
            .grad_c0 = f[54], .grad_c1 = f[55], .grad_c2 = f[56], .grad_c3 = f[57],
            /* box-level opacity, M1.1 increment 3. */
            .opacity = f[58],
            /* mix-blend-mode / isolation, M1.1 increment 4. */
            .mix_blend = f[59], .isolation = f[60],
            /* transform translate offsets, M1.2. */
            .transform_tx = f[61], .transform_ty = f[62],
            /* transform scale/rotate, M1.2b. */
            .transform_sx = f[63], .transform_sy = f[64], .transform_rotate = f[65],
            /* background-image size/repeat, 2026-07-16. */
            .bg_size = f[66], .bg_repeat = f[67],
            /* spec/motion.md 3 */
            .animated = f[68], .motion_key = f[69],
            /* filter, Phase R3 */
            .filter_blur = f[70], .filter_grayscale = f[71],
            /* background-position, R5a */
            .bg_pos_x = f[72], .bg_pos_y = f[73],
            /* radial gradient flag, R5c */
            .bg_grad_radial = f[74],
            .filter_brightness = f[79], .filter_contrast = f[80],
            .filter_sepia = f[81], .filter_invert = f[82],
            .filter_saturate = f[83], .filter_hue_rotate = f[84],
            /* M1.2c: skew + transform-origin */
            .transform_skx = f[85], .transform_sky = f[86],
            .transform_ox = f[87], .transform_oy = f[88],
            /* backdrop-filter blur, 2026-07-19 */
            .backdrop_blur = f[89],
            /* background alpha percent, 2026-07-19 */
            .bg_alpha = f[90],
            /* filter: drop-shadow, 2026-07-19 */
            .filter_drop_dx = f[91], .filter_drop_dy = f[92],
            .filter_drop_blur = f[93], .filter_drop_color = f[94],
            /* clip: rect() (P3) + explicit-height flag (Stage 2c), 2026-07-30 */
            .clip_top = f[95], .clip_right = f[96],
            .clip_bottom = f[97], .clip_left = f[98],
            .box_h_set = f[99],
            /* css display, 2026-07-30 */
            .display = f[100],
            /* <length-percentage> halves, 2026-08-12 */
            .box_l_pct = f[101], .box_r_pct = f[102],
            .box_min_w_pct = f[103],
            .pad_t_pct = f[104], .pad_r_pct = f[105],
            .pad_b_pct = f[106], .pad_l_pct = f[107],
            .inset_top_pct = f[108], .inset_right_pct = f[109],
            .inset_bottom_pct = f[110], .inset_left_pct = f[111],
            /* Multi-column container params, 2026-08-12. */
            .col_count = f[112], .col_width = f[113], .col_gap = f[114],
            .col_fill = f[115], .col_span = f[116],
            .col_rule_w = f[117], .col_rule_style = f[118],
            .col_rule_color = f[119],
            /* border-radius corners + percentage halves, 2026-08-12. */
            .border_radius_tr = f[120], .border_radius_br = f[121],
            .border_radius_bl = f[122],
            .radius_tl_pct = f[123], .radius_tr_pct = f[124],
            .radius_br_pct = f[125], .radius_bl_pct = f[126],
            /* translate() percentage halves, 2026-08-12. */
            .transform_tx_pct = f[127], .transform_ty_pct = f[128],
            /* line-clamp, 2026-08-12. */
            .line_clamp = f[129],
            /* The box's own vertical margins + UA identity, 2026-08-14. */
            .box_mt = f[130], .box_mb = f[131],
            .box_mt_pct = f[132], .box_mb_pct = f[133],
            .ua_tag = f[134], .font_px = f[135],
            /* background-position percentage halves + background-size pair. */
            .bg_pos_x_pct = f[136], .bg_pos_y_pct = f[137],
            .bg_size_w = f[138], .bg_size_h = f[139],
            .bg_size_w_pct = f[140], .bg_size_h_pct = f[141],
            .node_id = (dom_node_id)(uint32_t)f[142],
            .box_mw = f[143], .box_mw_pct = f[144],
            .box_min_w_set = (f[145] != 0),
            .line_align = (f[146] >= 0 && f[146] <= 8) ? f[146] : 0,
            .box_w_intrinsic = (f[147] == PV_W_MIN_CONTENT) ? PV_W_MIN_CONTENT : (f[147] != 0),
            .col_grow = (f[148] > 0 && f[148] <= CSS_LEN_MAX) ? f[148] : 0,
            .col_mauto = f[149] & (PV_MAUTO_TOP | PV_MAUTO_BOTTOM),
            .bsh_n = (f[150] >= 0 && f[150] <= PV_BSHADOW_LAYERS) ? f[150] : 0,
            .box_h_pct = (f[169] >= 0 && f[169] <= 100000) ? f[169] : 0,
            /* radial geometry from the confined worker: every field re-validated */
            .bg_rad_size = (f[170] >= 0 && f[170] <= 16 + 4) ? f[170] : 0,
            .bg_rad_cx = rad_len_ok(f[171], 500),
            .bg_rad_cy = rad_len_ok(f[172], 500),
            .bg_rad_rx = rad_len_ok(f[173], CG_LEN_UNSET),
            .bg_rad_ry = rad_len_ok(f[174], CG_LEN_UNSET),
            .canvas_bg = (f[175] == 1) ? 1 : 0,
            /* mask from the confined worker: counts and enums clamped, the layer words are
             * decoded defensively by cm_decode_layer */
            .mask_n = (f[176] >= 0 && f[176] <= 2) ? f[176] : 0,
            .mask_comp = (f[177] >= 0 && f[177] <= 3) ? f[177] : 0,
            .mask_clip = (f[178] >= 0 && f[178] <= 15) ? f[178] : 0,
            .mask_w = { f[179], f[180], f[181], f[182], f[183], f[184] },
            .mask_ref1 = (f[185] >= 0 && f[185] <= 1024) ? f[185] : 0,
            /* a percentage of the border box, saturated like every other per-mille half */
            .clip_top_pm = clip_pm_ok(f[186]), .clip_right_pm = clip_pm_ok(f[187]),
            .clip_bottom_pm = clip_pm_ok(f[188]), .clip_left_pm = clip_pm_ok(f[189]),
            .bg_clip = (f[190] == CSS_BGC_PADDING_BOX || f[190] == CSS_BGC_CONTENT_BOX) ? f[190] : 0,
        };
        /* mask image geometry from the confined worker: the enums are clamped here, the
         * lengths are bounded by bx_background_layer exactly like the background's. */
        for (int k = 0; k < PV_MASK_GEO_N; ++k) bd.mask_geo[k] = f[191 + k];
        bd.oof_inline = (f[201] != 0);
        bd.vcenter = (f[202] != 0);
        bd.box_min_h_set = (f[205] != 0);
        bd.box_max_h_zero = (f[206] != 0);
        bd.legend = (f[207] >= 1 && f[207] <= PV_CAPTION_BOTTOM) ? f[207] : 0;
        bd.valign = ((f[208] >= 0 && f[208] <= CSS_VA_BOTTOM) || PV_VALIGN_IS_LEN(f[208])) ? f[208] : 0;
        bd.ua_flow = f[209] & PV_UA_FLOW_ALL;
        bd.clear = (f[204] >= CSS_CLEAR_LEFT && f[204] <= CSS_CLEAR_BOTH) ? f[204] : 0;
        bd.holds_floats = (f[203] == 2 || f[203] == 3) ? f[203] : (f[203] != 0);
        if (bd.mask_geo[CSS_MG_REPEAT] < CSS_BGR_UNSET || bd.mask_geo[CSS_MG_REPEAT] > CSS_BGR_ROUND)
            bd.mask_geo[CSS_MG_REPEAT] = CSS_BGR_UNSET;
        if (bd.mask_geo[CSS_MG_SIZE] < 0 || bd.mask_geo[CSS_MG_SIZE] > CSS_BGS_CONTAIN)
            bd.mask_geo[CSS_MG_SIZE] = 0;
        for (int k = 0; k < (PV_BSHADOW_LAYERS - 1) * 6; ++k)
            bd.bsh_x[k / 6][k % 6] = f[151 + k];
        for (int k = 0; k < CSS_GRAD_STOPS_MAX; ++k)
            bd.bg_grad_pos[k] = (k < 4) ? f[75 + k] : -1;
        /* background-image url() text, 2026-07-16: length-prefixed like the run
         * string fields. Bounded against PV_BG_URL_MAX like every fixed box
         * buffer -- a hostile/corrupted stream that claims a longer string fails
         * closed instead of being silently truncated into a wrong URL. */
        char *bgurl = NULL;
        size_t bgurl_len = 0;
        if (read_field(fd, &bgurl, &bgurl_len) != 0) { pv_free(v); return -1; }
        if (bgurl_len >= PV_BG_URL_MAX) { free(bgurl); pv_free(v); return -1; }
        memcpy(bd.bg_image_url, bgurl, bgurl_len + 1);
        free(bgurl);
        /* R5b: second background-image layer. */
        char *bgurl2 = NULL;
        size_t bgurl2_len = 0;
        if (read_field(fd, &bgurl2, &bgurl2_len) != 0) { pv_free(v); return -1; }
        if (bgurl2_len >= PV_BG_URL_MAX) { free(bgurl2); pv_free(v); return -1; }
        memcpy(bd.bg_image_url2, bgurl2, bgurl2_len + 1);
        free(bgurl2);
        char *mkurl = NULL;
        size_t mkurl_len = 0;
        if (read_field(fd, &mkurl, &mkurl_len) != 0) { pv_free(v); return -1; }
        if (mkurl_len >= PV_BG_URL_MAX) { free(mkurl); pv_free(v); return -1; }
        memcpy(bd.mask_url, mkurl, mkurl_len + 1);
        free(mkurl);
        /* R8: ::before/::after generated content text. */
        char *cstr = NULL;
        size_t cstr_len = 0;
        if (read_field(fd, &cstr, &cstr_len) != 0) { pv_free(v); return -1; }
        if (cstr_len >= sizeof bd.content_str) { free(cstr); pv_free(v); return -1; }
        memcpy(bd.content_str, cstr, cstr_len + 1);
        free(cstr);
        char *cbefore = NULL;
        size_t cbefore_len = 0;
        if (read_field(fd, &cbefore, &cbefore_len) != 0) { pv_free(v); return -1; }
        if (cbefore_len >= sizeof bd.content_before_str) { free(cbefore); pv_free(v); return -1; }
        memcpy(bd.content_before_str, cbefore, cbefore_len + 1);
        free(cbefore);
        char *cafter = NULL;
        size_t cafter_len = 0;
        if (read_field(fd, &cafter, &cafter_len) != 0) { pv_free(v); return -1; }
        if (cafter_len >= sizeof bd.content_after_str) { free(cafter); pv_free(v); return -1; }
        memcpy(bd.content_after_str, cafter, cafter_len + 1);
        free(cafter);
        if (pv_add_box_def(v, &bd) != PV_OK) { pv_free(v); return -1; }
    }

    /* Container table, mirroring write_view's emission exactly. */
    {
        size_t nc = 0;
        if (tab_read_full(fd, &nc, sizeof nc) != 0) { pv_free(v); return -1; }
        if (nc > PV_MAX_CONTAINERS_WIRE) { pv_free(v); return -1; }
        for (size_t ci = 0; ci < nc; ++ci) {
            int32_t cf[34 + 3 * PV_GRID_TRACKS];
            if (tab_read_full(fd, cf, sizeof cf) != 0) { pv_free(v); return -1; }
            pv_cont_def cd;
            memset(&cd, 0, sizeof cd);
            size_t k = 0;
            cd.parent_id     = cf[k++];
            cd.parent_item   = cf[k++];
            cd.display       = cf[k++];
            cd.gap           = cf[k++];
            cd.justify       = cf[k++];
            cd.cols          = cf[k++];
            cd.rows          = cf[k++];
            cd.direction     = cf[k++];
            cd.wrap          = cf[k++];
            cd.row_gap       = cf[k++];
            cd.align_items   = cf[k++];
            cd.align_content = cf[k++];
            cd.justify_items = cf[k++];
            cd.grid_flow     = cf[k++];
            cd.box_id        = cf[k++];
            cd.anon_row      = cf[k++];
            cd.is_table      = cf[k++];
            if (cd.is_table < 0 || cd.is_table > PV_TABLE_FIXED) cd.is_table = PV_TABLE_AUTO;
            cd.box_own       = (cf[k++] != 0) ? 1 : 0;
            cd.is_item       = (cf[k++] != 0) ? 1 : 0;
            cd.item_grow       = cf[k++];
            cd.item_shrink     = cf[k++];
            cd.item_basis      = cf[k++];
            cd.item_order      = cf[k++];
            cd.item_align_self = cf[k++];
            cd.item_mauto      = cf[k++] & (PV_MAUTO_LEFT | PV_MAUTO_RIGHT |
                                           PV_MAUTO_TOP | PV_MAUTO_BOTTOM);
            /* Grid placement from a hostile worker: a start outside [-1, FX_MAX_ITEMS)
             * degrades to auto, a span outside [0, FX_GL_SPAN_MAX] to one track. */
            cd.item_col_start  = cf[k++];
            cd.item_col_span   = cf[k++];
            cd.item_row_start  = cf[k++];
            cd.item_row_span   = cf[k++];
            if (cd.item_col_start < -1 || cd.item_col_start >= (int)FX_MAX_ITEMS) cd.item_col_start = -1;
            if (cd.item_row_start < -1 || cd.item_row_start >= (int)FX_MAX_ITEMS) cd.item_row_start = -1;
            if (cd.item_col_span < 0 || cd.item_col_span > FX_GL_SPAN_MAX) cd.item_col_span = 0;
            if (cd.item_row_span < 0 || cd.item_row_span > FX_GL_SPAN_MAX) cd.item_row_span = 0;
            cd.node_id = (dom_node_id)(uint32_t)cf[k++];
            cd.item_justify_self = cf[k++];
            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cd.col_w[gk] = cf[k++];
            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cd.row_h[gk] = cf[k++];
            /* A hostile minimum is a length like any other: clamped, never trusted. */
            for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) {
                int m = cf[k++];
                cd.col_min[gk] = (m < 0) ? 0 : (m > CSS_TMIN_MAX) ? CSS_LEN_MAX : m;
            }
            cd.auto_col = cf[k++];
            cd.auto_col_min = cf[k++];
            cd.outer_box = cf[k++];
            if (cd.outer_box < 0 || cd.outer_box > INT32_MAX / 2) cd.outer_box = 0;   /* the reader checks it against the boxes */
            if (cd.auto_col_min < 0 || cd.auto_col_min > CSS_TMIN_MAX) cd.auto_col_min = 0;
            /* A hostile worker cannot make the parent chain point outside the
             * table: an out-of-range parent degrades the container to top level
             * (flat layout, exactly today's behaviour) instead of indexing wild. */
            if (cd.parent_id < 0 || (size_t)cd.parent_id >= nc || (size_t)cd.parent_id == ci) {
                cd.parent_id = -1;
                cd.parent_item = -1;
            }
            if (pv_add_cont_def(v, &cd) != PV_OK) { pv_free(v); return -1; }
        }
    }

    /* CSS 2.1 §14.2: canvas background + root <html> layout properties, written
     * by write_view after the box tree. On EOF or mismatch, use defaults (no
     * canvas bg, no html constraints). Bounded against hostile worker. */
    {
        int32_t view_hdr[11];
        ssize_t rv = tab_read_full(fd, view_hdr, sizeof view_hdr);
        if (rv == 0) {
            v->canvas_bg      = view_hdr[0];
            v->html_max_width  = view_hdr[1];
            v->html_margin_top = (view_hdr[2] >= -1 && view_hdr[2] <= SRQ_MAX_COORD) ? view_hdr[2] : 0;
            v->html_center     = view_hdr[3];
            /* Root insets: a hostile worker gets at most the UA margin per side
             * (anything else is not something pv_root_insets produces). */
            for (int k = 0; k < 4; ++k) {
                int32_t m = view_hdr[4 + k];
                v->root_m[k] = (m == PV_UA_BODY_MARGIN) ? PV_UA_BODY_MARGIN : 0;
            }
            v->scroll_smooth = (view_hdr[8] == 1) ? 1 : 0;
            /* scroll-padding: non-negative and bounded like a script record. */
            for (int k = 0; k < 2; ++k) {
                int32_t pd = view_hdr[9 + k];
                int ok = (pd >= 0 && pd <= SRQ_MAX_COORD);
                if (k == 0) v->scroll_pad_top = ok ? pd : 0;
                else v->scroll_pad_bottom = ok ? pd : 0;
            }
        }
    }
    /* Long data: images: the reference is computed here from the content, never taken from the worker. */
    {
        uint32_t nd = 0;
        if (tab_read_full(fd, &nd, sizeof nd) != 0 || nd > DR_MAX_ENTRIES) { pv_free(v); return -1; }
        for (uint32_t i = 0; i < nd; ++i) {
            char *url = NULL;
            size_t ulen = 0;
            if (read_field(fd, &url, &ulen) != 0) { pv_free(v); return -1; }
            const char *key = dr_add(&v->data, url, ulen);
            free(url);
            if (key == NULL) { pv_free(v); return -1; }
        }
    }
    /* Canvas pixels: every size re-validated by pv_canvas_add; anything malformed fails the read. */
    {
        uint32_t nc = 0;
        if (tab_read_full(fd, &nc, sizeof nc) != 0 || nc > FC_CANVAS_MAX_LIVE) { pv_free(v); return -1; }
        for (uint32_t i = 0; i < nc; ++i) {
            int32_t hdr[3];
            if (tab_read_full(fd, hdr, sizeof hdr) != 0 || hdr[1] <= 0 || hdr[2] <= 0
                || (uint64_t)hdr[1] * (uint64_t)hdr[2] > (uint64_t)FC_CANVAS_MAX_PIXELS
                || (uint64_t)hdr[1] * (uint64_t)hdr[2] * 4u > (uint64_t)FC_CANVAS_VIEW_BYTES) {
                pv_free(v);
                return -1;
            }
            size_t bytes = (size_t)hdr[1] * (size_t)hdr[2] * 4u;
            uint8_t *buf = (uint8_t *)malloc(bytes);
            int bad = (buf == NULL || tab_read_full(fd, buf, bytes) != 0
                       || pv_canvas_add(v, hdr[0], (uint32_t)hdr[1], (uint32_t)hdr[2], buf) != PV_OK);
            free(buf);
            if (bad) { pv_free(v); return -1; }
        }
    }

    if (read_links(fd, &v->links) != 0 || read_motion(fd, &v->motion) != 0) { pv_free(v); return -1; }

    *out = v;
    return 0;
}

/* Reads the console section written by write_console into out (a zero-initialised
 * fb_buffer). Bounds the entry count and each length against amplification from a
 * hostile child, mirroring the buffer's own caps. */
int read_console(int fd, fb_buffer *out) {
    int32_t n = 0;
    if (tab_read_full(fd, &n, sizeof n) != 0) return -1;
    if (n < 0 || (size_t)n > FB_MAX_ENTRIES) return -1;
    for (int32_t i = 0; i < n; ++i) {
        int32_t level = 0, line = 0, col = 0;
        size_t  flen = 0, elen = 0;
        if (tab_read_full(fd, &level, sizeof level) != 0
         || tab_read_full(fd, &line, sizeof line) != 0
         || tab_read_full(fd, &col, sizeof col) != 0
         || tab_read_full(fd, &flen, sizeof flen) != 0) return -1;
        if (flen > FB_MAX_FILE_BYTES) return -1;
        if (flen == (size_t)-1) return -1;
        char *file = NULL;
        if (flen != 0) {
            file = (char *)malloc(flen + 1);
            if (file == NULL) return -1;
            if (tab_read_full(fd, file, flen) != 0) { free(file); return -1; }
            file[flen] = '\0';
        }
        if (tab_read_full(fd, &elen, sizeof elen) != 0) { free(file); return -1; }
        if (elen > FB_MAX_ENTRY_BYTES) { free(file); return -1; }
        char *txt = NULL;
        if (elen != 0) {
            txt = (char *)malloc(elen);
            if (txt == NULL) { free(file); return -1; }
            if (tab_read_full(fd, txt, elen) != 0) { free(txt); free(file); return -1; }
        }
        (void)fb_buffer_push_loc(out, level, (txt != NULL) ? txt : "", elen,
                                 file, line, col);
        free(txt);
        free(file);
    }
    return 0;
}

/* Writes the opcode of an operation answered with a view, after OP_LAZY while the last
 * view-carrying reply reached its caller: the worker may then omit an unchanged view. */
int write_op(tab *t, uint8_t op) {
    uint8_t b[2] = { OP_LAZY, op };
    t->lazy_asked = (t->lazy_ticks && t->lazy_ok);
    return tab_write_full(t->req_fd, t->lazy_asked ? b : b + 1, t->lazy_asked ? 2 : 1);
}

/* Sends [op][len][payload]; classifies a transport failure as dead vs io. */
tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len) {
    if (tab_write_full(t->req_fd, &op, 1) != 0
     || tab_write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && tab_write_full(t->req_fd, payload, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return TAB_OK;
}

tab_status io_failure(tab *t) {
    tab_refresh_alive(t);
    return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
}

/* The lifeline (spec/tab.md, tanda 117): a pipe whose only write end is this process's, so the
 * kernel closes it when the process dies, however it dies. */
static pthread_mutex_t g_life_mu = PTHREAD_MUTEX_INITIALIZER;
static int g_life_r = -1, g_life_w = -1, g_life_atfork;
/* A child that forked without exec (the media decoder) must not keep the line alive. */
static void lifeline_forked(void) {
    if (g_life_w >= 0) close(g_life_w);
    g_life_w = -1;
}
static void lifeline_open(void) {
    pthread_mutex_lock(&g_life_mu);
    if (!g_life_atfork) g_life_atfork = (pthread_atfork(NULL, NULL, lifeline_forked) == 0);
    int p[2];
    if (g_life_w < 0 && pipe2(p, O_CLOEXEC) == 0) {
        if (g_life_r >= 0) close(g_life_r);
        g_life_r = p[0];
        g_life_w = p[1];             /* stays open for the process's life */
    }
    pthread_mutex_unlock(&g_life_mu);
}

/* Child, before exec: SIGKILL me when the lifeline's writer is gone. Reopened because O_ASYNC and
 * its owner belong to the open file DESCRIPTION, which every worker would otherwise share. */
static void lifeline_hold(void) {
    char path[32];
    int n = snprintf(path, sizeof path, "/proc/self/fd/%d", g_life_r);
    if (g_life_r < 0 || n < 0 || (size_t)n >= sizeof path) return;
    int fd = open(path, O_RDONLY | O_NONBLOCK);      /* not CLOEXEC: it must survive the exec */
    if (fd < 0) return;
    if (fcntl(fd, F_SETSIG, SIGKILL) != 0 || fcntl(fd, F_SETOWN, getpid()) != 0
        || fcntl(fd, F_SETFL, O_RDONLY | O_NONBLOCK | O_ASYNC) != 0) { close(fd); return; }
    struct pollfd pf = { fd, POLLIN, 0 };            /* the parent died before it was armed */
    if (poll(&pf, 1, 0) > 0 && (pf.revents & POLLHUP)) _exit(0);
}

/* Child half of the fork: re-exec a fresh worker image so it inherits NONE of the
 * parent's address space (no other tabs' content from tab_slots[], fresh ASLR) and
 * none of its descriptors except the two pipe ends. Never returns on success. */
static void exec_worker_child(int rfd, int wfd) {
    /* Mark every descriptor >= 3 close-on-exec, then clear it on just the two pipe
     * ends the worker keeps: the re-exec'd image sees no Wayland socket, no fetch
     * pipe, no other parent fd. (stdio 0..2 stay open for diagnostics.) */
    close_range(3, ~0U, CLOSE_RANGE_CLOEXEC);
    int rf = fcntl(rfd, F_GETFD); if (rf >= 0) fcntl(rfd, F_SETFD, rf & ~FD_CLOEXEC);
    int wf = fcntl(wfd, F_GETFD); if (wf >= 0) fcntl(wfd, F_SETFD, wf & ~FD_CLOEXEC);

    lifeline_hold();

    char rbuf[16], wbuf[16];
    int rn = snprintf(rbuf, sizeof rbuf, "%d", rfd);
    int wn = snprintf(wbuf, sizeof wbuf, "%d", wfd);
    if (rn < 0 || (size_t)rn >= sizeof rbuf) rbuf[0] = '\0';
    if (wn < 0 || (size_t)wn >= sizeof wbuf) wbuf[0] = '\0';
    char *const av[] = { (char *)"freedom", (char *)"--tab-worker", rbuf, wbuf, NULL };
    execv("/proc/self/exe", av);
    /* exec failed: the caller _exit()s without a handshake, so the parent's read
     * sees EOF and returns TAB_ERR_CONFINE (fail closed). */
}

static pthread_mutex_t g_spare_mu = PTHREAD_MUTEX_INITIALIZER;
static tab_spawned g_spare;
static int g_have_spare;

/* Forks and execs one confined worker WITHOUT waiting for its handshake. The parent's pipe ends
 * are close-on-exec so no other child inherits a way to talk to (or keep alive) this worker. */
static tab_status spawn_worker(tab_spawned *sp) {
    int req[2], resp[2];
    if (pipe2(req, O_CLOEXEC) != 0) return TAB_ERR_SPAWN;
    if (pipe2(resp, O_CLOEXEC) != 0) {
        close(req[0]); close(req[1]);
        return TAB_ERR_SPAWN;
    }

    ignore_sigpipe();
    lifeline_open();

    pid_t pid = fork();
    if (pid < 0) {
        close(req[0]); close(req[1]); close(resp[0]); close(resp[1]);
        return TAB_ERR_SPAWN;
    }
    if (pid == 0) {
        close(req[1]); close(resp[0]);
        exec_worker_child(req[0], resp[1]);
        _exit(127); /* exec failed -> fail closed (no handshake -> TAB_ERR_CONFINE) */
    }

    /* Parent: keep the request-write and response-read ends only. */
    close(req[0]);
    close(resp[1]);
    sp->req_w = req[1];
    sp->resp_r = resp[0];
    sp->pid = pid;
    return TAB_OK;
}

static void reap_spawned(const tab_spawned *sp, int kill_it) {
    close(sp->req_w);
    close(sp->resp_r);
    if (kill_it) kill(sp->pid, SIGKILL);
    int st;
    while (waitpid(sp->pid, &st, 0) < 0 && errno == EINTR) { /* retry */ }
}

/* Confirms the child confined itself before trusting it with content, then wraps it. */
static tab_status adopt_worker(const tab_spawned *sp, tab **out) {
    uint8_t hs = 0;
    if (tab_read_full(sp->resp_r, &hs, 1) != 0 || hs != TAB_READY) {
        reap_spawned(sp, 0);
        return TAB_ERR_CONFINE;
    }

    tab *t = (tab *)calloc(1, sizeof *t);
    if (t == NULL) {
        reap_spawned(sp, 1);
        return TAB_ERR_OOM;
    }
    t->pid = sp->pid;
    t->req_fd = sp->req_w;
    t->resp_fd = sp->resp_r;
    t->alive = 1;
    t->reaped = 0;
    t->job_efd = -1;
    *out = t;
    return TAB_OK;
}

void tab_prewarm(void) {
    pthread_mutex_lock(&g_spare_mu);
    if (!g_have_spare && spawn_worker(&g_spare) == TAB_OK) g_have_spare = 1;
    pthread_mutex_unlock(&g_spare_mu);
}

int tab_prewarmed(void) {
    pthread_mutex_lock(&g_spare_mu);
    int r = g_have_spare;
    pthread_mutex_unlock(&g_spare_mu);
    return r;
}

int tab_prewarmed_pid(void) {
    pthread_mutex_lock(&g_spare_mu);
    int r = g_have_spare ? (int)g_spare.pid : 0;
    pthread_mutex_unlock(&g_spare_mu);
    return r;
}

void tab_shutdown_spare(void) {
    pthread_mutex_lock(&g_spare_mu);
    if (g_have_spare) {
        reap_spawned(&g_spare, 1);
        g_have_spare = 0;
    }
    pthread_mutex_unlock(&g_spare_mu);
}

tab_status tab_open(tab **out) {
    if (out == NULL) return TAB_ERR_NULL_ARG;
    *out = NULL;

    tab_spawned sp;
    int have = 0;
    pthread_mutex_lock(&g_spare_mu);
    if (g_have_spare) {
        sp = g_spare;
        g_have_spare = 0;
        have = 1;
    }
    pthread_mutex_unlock(&g_spare_mu);

    if (have) {
        if (adopt_worker(&sp, out) == TAB_OK) return TAB_OK;
        /* The spare died before it was used: fall through to a fresh worker. */
    }
    tab_status st = spawn_worker(&sp);
    if (st != TAB_OK) return st;
    return adopt_worker(&sp, out);
}

void tab_set_live_frames(tab *t, int on) { if (t != NULL) t->live_frames = on != 0; }

int tab_set_webgl(tab *t, int on, const char *exe) {
    if (t == NULL) return -1;
    if ((on != 0) == t->webgl && ((exe == NULL && t->gpu_exe == NULL)
                                  || (exe != NULL && t->gpu_exe != NULL && strcmp(exe, t->gpu_exe) == 0)))
        return 0;   /* unchanged: keep the running GPU process */
    char *e = NULL;
    if (exe != NULL) {
        size_t n = strlen(exe);
        if (n == (size_t)-1 || (e = (char *)malloc(n + 1)) == NULL) return -1;
        memcpy(e, exe, n + 1);
    }
    free(t->gpu_exe);
    t->gpu_exe = e;
    gpu_client_free(t->gpu);
    t->gpu = NULL;
    t->webgl = on != 0;
    return 0;
}

void tab_set_text(tab *t, tab_text_fn fn) {
    if (t != NULL) t->text = fn;
}

void tab_set_media_decoder(tab *t, tab_media_fn fn) {
    if (t != NULL) t->media_dec = fn;
}

void tab_set_mse(tab *t, tab_mse_fn fn, void *ctx, void (*free_ctx)(void *)) {
    if (t == NULL) { if (free_ctx != NULL) free_ctx(ctx); return; }
    if (t->mse_free != NULL) t->mse_free(t->mse_ctx);
    t->mse = fn;
    t->mse_ctx = ctx;
    t->mse_free = free_ctx;
}

void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx) {
    if (t == NULL) return;
    t->fetcher = fn;
    t->fetcher_ctx = ctx;
}

void tab_retire_batch(tab *t) {
    if (t->batch != NULL) {
        if (!t->batch_stable) sqb_reset(t->batch);   /* runs through t: join before free */
        sqb_free(t->batch);                          /* a stable one is abandoned, never waited */
        t->batch = NULL;
        t->batch_stable = 0;
    }
    if (t->async_fetcher_free != NULL) t->async_fetcher_free(t->async_fetcher_ctx);
    t->async_fetcher_free = NULL;
}

void tab_set_async_fetcher(tab *t, tab_fetch_fn fn, void *ctx, void (*free_ctx)(void *)) {
    if (t == NULL) { if (free_ctx != NULL) free_ctx(ctx); return; }
    tab_retire_batch(t);
    t->async_fetcher = fn;
    t->async_fetcher_ctx = ctx;
    t->async_fetcher_free = free_ctx;
}

void tab_set_css_sink(tab *t, tab_css_sink_fn fn, void *ctx) {
    if (t == NULL) return;
    t->css_sink = fn;
    t->css_sink_ctx = ctx;
}

void tab_set_op_net_budget_ms(tab *t, int ms) {
    if (t != NULL) t->op_budget_ms = ms > 0 ? ms : 0;
}

void tab_set_net_allowed(tab *t, int allowed) {
    if (t == NULL) return;
    t->net_allowed = allowed ? 1 : 0;
}

void tab_set_lazy_ticks(tab *t, int on) {
    if (t == NULL) return;
    t->lazy_ticks = on ? 1 : 0;
}

void tab_page_keep_view(tab_page *prev, tab_page *next) {
    if (prev == NULL || next == NULL || !next->unchanged) return;
    free(next->title); free(next->text); pv_free(next->view);
    next->title = prev->title; next->title_len = prev->title_len;
    next->text  = prev->text;  next->text_len  = prev->text_len;
    next->view  = prev->view;
    prev->title = NULL; prev->title_len = 0;
    prev->text  = NULL; prev->text_len  = 0;
    prev->view  = NULL;
}

void tab_set_css_allowed(tab *t, int allowed) {
    if (t == NULL) return;
    t->css_allowed = allowed ? 1 : 0;
}

void tab_last_subreq_stats(const tab *t, size_t *count, uint64_t *total_us) {
    if (count != NULL) *count = (t != NULL) ? t->subreq_n : 0;
    if (total_us != NULL) *total_us = (t != NULL) ? t->subreq_us : 0;
}

void tab_set_identity(tab *t, const char *serialized) {
    if (t == NULL) return;
    size_t n = (serialized != NULL) ? strlen(serialized) : 0;
    if (n >= sizeof t->identity) n = 0;               /* too long: no override, never truncated */
    if (n != 0) memcpy(t->identity, serialized, n);
    t->identity[n] = '\0';
}

void tab_set_has_opener(tab *t, int on) {
    if (t != NULL) t->has_opener = (on != 0);
}

void tab_set_frame_id(tab *t, int id) {
    if (t == NULL) return;
    t->frame_id = (id > 0 && id <= 15) ? id : 0;
}

void tab_set_frame_names(tab *t, const char *names) {
    if (t == NULL) return;
    free(t->frame_names);
    t->frame_names = (names != NULL && strlen(names) <= TAB_MAX_FRAME_NAMES) ? strdup(names) : NULL;
}

void tab_set_viewport_w(tab *t, int px) {
    if (t == NULL) return;
    t->viewport_w = (px > 0) ? px : 0;   /* 0 => the worker uses the normalized default */
}

void tab_set_viewport(tab *t, int w, int h) {
    tab_set_viewport_w(t, PV_VIEWPORT(w, h));
}

void tab_set_extensions(tab *t, const uint8_t *bundle, size_t len) {
    if (t == NULL) return;
    free(t->ext_in);
    t->ext_in = NULL;
    t->ext_in_len = 0;
    if (bundle == NULL || len == 0 || len > WX_MAX_BUNDLE) return;
    if ((t->ext_in = (uint8_t *)malloc(len)) == NULL) return;
    memcpy(t->ext_in, bundle, len);
    t->ext_in_len = len;
}

void tab_set_cookie_jar(tab *t, tab_cookie_fn fn) { if (t != NULL) t->cookie = fn; }

int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method) {
    if (method == NULL || method[0] == '\0') return 0; /* malformed: fail closed */
    if (net_allowed) return 1;
    if (css_allowed && strcmp(method, "GET") == 0) return 1;
    return 0;
}

/* The sanitized request headers of the subrequest the fetcher is serving right now. Thread-local
 * and set only around the fetcher call in tab_serve_subreq (the same thread), so it is the
 * in-flight request's context, not shared state. */
static _Thread_local const char *g_inflight_headers = NULL;
static _Thread_local char *g_inflight_resp = NULL;   /* response headers the fetcher reported */
static _Thread_local int g_inflight_active = 0;

void tab_report_response_headers(const char *lines) {
    if (!g_inflight_active || lines == NULL) return;
    size_t n = strlen(lines);
    if (n > SF_RESPONSE_HEADERS_MAX) n = SF_RESPONSE_HEADERS_MAX;
    char *copy = (char *)malloc(n + 1);
    if (copy == NULL) return;
    memcpy(copy, lines, n);
    copy[n] = '\0';
    free(g_inflight_resp);
    g_inflight_resp = copy;
}

static _Thread_local char *g_final_url = NULL;

void tab_report_final_url(const char *url) {
    free(g_final_url);
    g_final_url = (url != NULL) ? strdup(url) : NULL;
}

char *tab_take_final_url(void) {
    char *u = g_final_url;
    g_final_url = NULL;
    return u;
}

const char *tab_inflight_request_headers(void) {
    return (g_inflight_headers != NULL && g_inflight_headers[0] != '\0') ? g_inflight_headers : NULL;
}

/* Writes one reply [status:int32][body_len][body][ctype_len][ctype][hdr_len][hdrs][ms:int32] on req_fd
 * (the worker reads it from child_read_reply). A failed request is the all-zero reply. */
int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                           const char *rctype, const char *rhdrs, int ms) {
    if (!ok) { status = 0; rlen = 0; }                       /* refused/failed: fail-closed */
    if (rlen > TAB_MAX_SUBRESOURCE) { rlen = 0; status = 0; } /* defensive cap */
    size_t clen = (ok && rctype != NULL) ? strlen(rctype) : 0;
    if (clen > 256) clen = 256;
    int32_t st32 = (int32_t)status;
    int wok = (tab_write_full(t->req_fd, &st32, sizeof st32) == 0
            && tab_write_full(t->req_fd, &rlen, sizeof rlen) == 0
            && (rlen == 0 || tab_write_full(t->req_fd, rbody, rlen) == 0)
            && tab_write_full(t->req_fd, &clen, sizeof clen) == 0
            && (clen == 0 || tab_write_full(t->req_fd, rctype, clen) == 0));
    size_t xlen = (ok && rhdrs != NULL) ? strlen(rhdrs) : 0;
    if (xlen > SF_RESPONSE_HEADERS_MAX) xlen = 0;
    int32_t ms32 = (int32_t)(ms < 0 ? 0 : ms);
    return (wok && tab_write_full(t->req_fd, &xlen, sizeof xlen) == 0
               && (xlen == 0 || tab_write_full(t->req_fd, rhdrs, xlen) == 0)
               && tab_write_full(t->req_fd, &ms32, sizeof ms32) == 0) ? 0 : -1;
}

/* The one place a subrequest reaches the fetcher, on the calling thread: the sanitized request
 * headers are published (thread-local) for the call and the response headers the fetcher reports
 * are captured into *out_hdrs (malloc'd). The worker is untrusted: its header block is re-filtered
 * here. Returns 1 when the fetch succeeded. */
int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url,
                          const char *body, size_t blen, const char *rawh, int *status,
                          char **rbody, size_t *rlen, char **rctype, char **out_hdrs) {
    char hdrs[RP_HDR_MAX_BYTES + 1];
    hdrs[0] = '\0';
    if (rawh != NULL && strlen(rawh) <= RP_HDR_MAX_BYTES)
        (void)rp_sanitize_request_headers(rawh, hdrs, sizeof hdrs);
    g_inflight_headers = hdrs;
    free(g_inflight_resp);
    g_inflight_resp = NULL;
    g_inflight_active = 1;
    rqm_ask outer = rqm_set_ask(ask);
    int ok = (fn != NULL && url != NULL && url[0] != '\0'
              && fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);
    (void)rqm_set_ask(outer);
    g_inflight_headers = NULL;
    g_inflight_active = 0;
    *out_hdrs = g_inflight_resp;      /* ownership moves to the caller */
    g_inflight_resp = NULL;
    return ok;
}

int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen,
                         const char *rawh, int *status, char **rbody, size_t *rlen,
                         char **rctype, char **out_hdrs) {
    return tab_fetch_with(t->fetcher, t->fetcher_ctx, ask, method, url, body, blen, rawh,
                          status, rbody, rlen, rctype, out_hdrs);
}

/* Reads the fields of one subrequest frame. */
int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
                                  char **rawh, size_t *hlen) {
    size_t mlen = 0, ulen = 0;
    *method = *url = *body = *rawh = NULL;
    if (read_field(t->resp_fd, method, &mlen) != 0) return -1;
    if (read_field(t->resp_fd, url, &ulen) != 0) { free(*method); return -1; }
    if (read_field_max(t->resp_fd, body, blen, TAB_MAX_UPLOAD) != 0) { free(*method); free(*url); return -1; }
    if (read_field(t->resp_fd, rawh, hlen) != 0) { free(*method); free(*url); free(*body); return -1; }
    return 0;
}

int64_t tab_op_budget_us(const tab *t) {
    return (int64_t)(t->op_budget_ms > 0 ? t->op_budget_ms : FC_TAB_OP_NET_BUDGET_MS) * 1000;
}

static void tab_note_css_served(tab *t, int ok, int status, const char *url, const char *rbody,
                                size_t rlen, const char *rctype) {
    /* Served-stylesheet observer (spec/webfont.md b3b): only 2xx CSS bodies, only while a sink is
     * installed; the sink copies what it keeps. The worker protocol is untouched. */
    if (ok && status >= 200 && status < 300 && rlen > 0 && rbody != NULL
        && t->css_sink != NULL && !t->in_async && ctype_is_css(rctype))
        t->css_sink(t->css_sink_ctx, url, rbody, rlen, rctype);
}

/* Handles one TAG_SUBREQ frame on the response pipe: reads the worker's subresource
 * request, gates it on the grants the PARENT decided for this load (Zero Trust: a
 * compromised worker forging frames gets a refusal, never a fetch -- net grants any
 * method, css-only grants exactly GET), then runs the policy-checked fetcher (or
 * refuses), and writes the reply. A refused frame is still consumed and answered (status 0),
 * so the protocol never desyncs. Returns 0 on success, -1 on a pipe/protocol error (caller
 * aborts the load). Bytes are capped (anti-amplification). */
int tab_serve_subreq(tab *t, int net_granted, int css_granted) {
    size_t blen = 0, hlen = 0;
    char *method, *url, *body, *rawh;
    if (tab_read_subreq_fields(t, &method, &url, &body, &blen, &rawh, &hlen) != 0) return -1;

    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = 0;
    /* After the load the fetch blocks the GUI thread: once an operation has spent its network
     * budget, its remaining requests are refused (answered, so the protocol stays in step). */
    int over = t->in_op && t->op_net_us >= tab_op_budget_us(t);
    struct timespec f0, f1;
    clock_gettime(CLOCK_MONOTONIC, &f0);
    if (strncmp(url, FG_SCHEME, sizeof FG_SCHEME - 1) == 0) {      /* a file the user picked: no request */
        ok = net_granted && fg_read(t->files, url, &rbody, &rlen) == 0;
        status = ok ? 200 : 0;
    } else if (!over && tab_subreq_permitted(net_granted, css_granted, method)) {
        rqm_ask ask = { RQM_FETCH, t->page_url, t->page_rpolicy };
        const char *lines = rqm_take_dest(hlen <= RP_HDR_MAX_BYTES ? rawh : NULL, &ask.dest);
        ok = tab_fetch_one(t, ask, method, url, body, blen, lines,
                           &status, &rbody, &rlen, &rctype, &rhdrs);
    }
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000
                                + (f1.tv_nsec - f0.tv_nsec) / 1000;
    tab_note_css_served(t, ok, status, url, rbody, rlen, rctype);
    int wr = tab_write_reply(t, ok, status, rbody, rlen, rctype, rhdrs,
                             (int)((f1.tv_sec - f0.tv_sec) * 1000L + (f1.tv_nsec - f0.tv_nsec) / 1000000L));
    free(method); free(url); free(body); free(rawh); free(rbody); free(rctype); free(rhdrs);
    return wr;
}

void tab_net_fn_free(void *p) {
    tab_net_fn *nf = (tab_net_fn *)p;
    if (nf == NULL) return;
    if (nf->free_ctx != NULL) nf->free_ctx(nf->ctx);
    free(nf);
}

int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
                          sqb_res *out) {
    out->ok = ok; out->status = status;
    out->body = rbody; out->body_len = rlen; out->ctype = rctype; out->resp_headers = rhdrs;
    if (!ok) { free(rbody); free(rctype); free(rhdrs); memset(out, 0, sizeof *out); }
    return ok ? 0 : -1;
}
