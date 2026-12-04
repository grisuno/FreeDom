/*
 * tab — implementation: a long-lived, sandboxed per-tab worker process.
 *
 * Evolved from the one-shot renderer. tab_open forks a child that confines
 * itself once (Landlock no-FS, best-effort; seccomp-bpf, mandatory/fail-closed)
 * before touching any content, then serves a request loop over two pipes. Inside
 * the confinement the child parses hostile HTML (html_parse), builds the inert
 * DOM (dom), and runs untrusted JS (js_sandbox) bound to that DOM plus the
 * normalized anti-fp environment (js_dom + js_env). The parent never parses or
 * executes the hostile bytes; it drives the child and survives a child crash,
 * reporting TAB_ERR_DEAD instead of dying with it.
 */

#define _GNU_SOURCE

#include "tab.h"
#include "media_frames.h"
#include "anchor.h"
#include "scroll_req.h"
#include "css_chain.h"
#include "css_gradient.h"
#include "flex_layout.h"

#include "anti_fp.h"
#include "box_tree.h"
#include "css.h"
#include "css_computed.h"
#include "sheet_cache.h"
#include "css_import.h"
#include "data_url.h"
#include "dom.h"
#include "freebug.h"
#include "freedom_config.h"
#include "html_parse.h"
#include "image_decode.h"
#include "svg_raster.h"
#include "js_canvas.h"
#include "js_media.h"
#include "js_dom.h"
#include "js_trusted.h"
#include "js_wasm.h"
#include "wamr_glue.h"
#include "identity.h"
#include "js_env.h"
#include "js_native.h"
#include "js_sandbox.h"
#include "link_nav.h"
#include "os_sandbox.h"
#include "page_view.h"
#include "request_policy.h"
#include "secure_fetch.h"
#include "url.h"
#include "web_storage.h"
#include "import_map.h"
#include "subreq_batch.h"
#include "util.h"

/*
 * Batched pipe I/O for the view codec. write_view/read_view move one int32 block and one
 * length-prefixed string at a time: ~46 000 read(2) and as many write(2) calls for a single
 * Wikipedia page, each a context switch for 4-64 bytes. Inside those two functions the traffic
 * goes through a per-THREAD 64 KiB buffer instead (no state is shared: the async tick thread
 * and the caller each have their own). The byte stream is unchanged. Writes are flushed before
 * write_view returns. A read buffer may hold the bytes that follow the view in the same reply:
 * they stay in it and the next read on that fd consumes them first, so no byte is ever lost; the
 * protocol is request/response lockstep, so nothing beyond the reply can be in the pipe.
 */
#define TAB_IOBUF_BYTES (64u * 1024u)
typedef struct tab_iobuf {
    int     fd;           /* -1 = idle */
    size_t  pos, len;     /* read: next byte / valid bytes; write: len = pending bytes */
    int     armed;        /* read: refill from the pipe; write: collect instead of write(2) */
    uint8_t buf[TAB_IOBUF_BYTES];
} tab_iobuf;
static _Thread_local tab_iobuf tl_rbuf = { .fd = -1 };
static _Thread_local tab_iobuf tl_wbuf = { .fd = -1 };

static int tab_wflush(void) {
    int rc = 0;
    if (tl_wbuf.fd >= 0 && tl_wbuf.len > 0) rc = write_full(tl_wbuf.fd, tl_wbuf.buf, tl_wbuf.len);
    tl_wbuf.len = 0;
    return rc;
}

static int tab_write_full(int fd, const void *buf, size_t n) {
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

static int tab_read_full(int fd, void *buf, size_t n) {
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
#define write_full(fd, buf, n) tab_write_full((fd), (buf), (n))
#define read_full(fd, buf, n)  tab_read_full((fd), (buf), (n))

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <poll.h>
#include <pthread.h>
#include <sys/eventfd.h>
#include <unistd.h>
#include <linux/close_range.h>
#include <sys/random.h>
#include <sys/wait.h>

/* Defined parent-side below; the re-exec'd worker restores SIGPIPE handling with it. */
static void ignore_sigpipe(void);

/* Fixed, normalized output size; fp_bucket_screen snaps it the same for all. */
#define TAB_SCREEN_W 1920
#define TAB_SCREEN_H 1080

/* IPC wire block widths. Single source of truth for write_view/read_view.
 * Change requires same-diff in both functions; _Static_assert below enforces. */
#define TAB_WIRE_HEAD_N 6
#define TAB_WIRE_A_N 40
#define TAB_WIRE_B_N 70
#define TAB_WIRE_BOX_F_N 279
#define TAB_WIRE_GRID_N (PV_GRID_TRACKS + 1)

/* A clip-edge percentage off the wire: per-mille, bounded like CSS_PCT_MAX (a hostile
 * worker cannot hand the painter an unbounded rectangle). */
static int clip_pm_ok(int32_t v) {
    return (v >= -CSS_PCT_MAX && v <= CSS_PCT_MAX) ? (int)v : 0;
}

/* A radial-gradient length off the wire (cg_radial encoding): per-mille 0..1e6, or
 * -(px)-1 with px <= 100000, or CG_LEN_UNSET. Anything else is the caller's default. */
static int rad_len_ok(int32_t v, int dflt) {
    if (v == CG_LEN_UNSET) return v;
    if (v >= 0 && v <= 1000000) return v;
    if (v < 0 && v >= -100001) return v;
    return dflt;
}

/* Anti-amplification cap on the number of display-list runs the parent will
 * accept from the (possibly exploited) child. Plenty for any real page. */
#define TAB_MAX_RUNS ((size_t)(2u * 1024u * 1024u))
/* Upper bound on the container table coming off the wire. Mirrors page_view's own
 * PV_MAX_CONTAINERS: the worker can never register more than that, so a larger
 * count is a corrupt or hostile stream and the whole view is rejected. */
#define PV_MAX_CONTAINERS_WIRE ((size_t)PV_MAX_CONTAINERS)

/* Cap on the page URL carried by OP_LOAD (URLs are small; defensive vs a desync). */
#define TAB_MAX_URL ((size_t)(64u * 1024u))

/* Request opcodes (parent -> child). */
enum { OP_LOAD = 1, OP_EVAL = 2, OP_QUIT = 3, OP_DECODE_IMAGE = 4, OP_CLICK = 5,
       OP_TICK = 6, OP_SUBMIT = 7, OP_EVENT = 8, OP_MOUSE = 9,
       OP_DECODE_IMAGE_DATA = 10, OP_GEOM = 11, OP_POPSTATE = 12, OP_WS_EVENT = 13,
       /* OP_TICK whose reply may omit the view when the document is untouched (spec/tab.md). */
       OP_LAZY = 14, OP_ANCHOR = 15 };

/* The ok word of a view reply: 0 failed, 1 a full view follows, 2 unchanged (lazy tick). */
enum { VIEW_REPLY_FAIL = 0, VIEW_REPLY_FULL = 1, VIEW_REPLY_UNCHANGED = 2 };

/* A WebSocket message pushed to the page (OP_WS_EVENT) is bounded like the
 * connection's own per-message cap. */
#define TAB_MAX_WS_MSG ((size_t)(1u * 1024u * 1024u))

/* A localStorage snapshot on the wire: the quota plus the per-pair framing of a
 * store of WST_MAX_KEYS pairs (spec/web_storage.md). */
#define TAB_MAX_STORAGE (WST_QUOTA + 8u * (size_t)WST_MAX_KEYS + 4u)

/* History ops one response may carry (2 x JD_HIST_MAX: every push can be followed
 * by a coalesced replace) and the bytes of their serialised form. */
#define TAB_MAX_HIST_OPS   (2u * JD_HIST_MAX)
#define TAB_MAX_HIST_BYTES (TAB_MAX_HIST_OPS * (URL_MAX_LEN + 3u))
/* window.open targets one response may carry (the shim records at most 4). */
#define TAB_FRAME_OPENER_BIT 0x40u   /* OP_LOAD frame byte: the load has a live opener */
#define TAB_MAX_OPEN_BYTES (TAB_MAX_OPENS * (URL_MAX_LEN + 8u))

/* OP_GEOM payload bound in int32 words: a full js_geom table. */
#define TAB_MAX_GEOM_WORDS (JG_HEADER_N + 1u + (size_t)JG_MAX_RECTS * JG_RECT_N)

/* OP_LOAD response tags (child -> parent). While running the page's scripts the child
 * may issue zero or more TAG_SUBREQ subresource requests (XMLHttpRequest/fetch), which
 * the trusted parent fetches under full network policy; the final TAG_RESULT precedes
 * the page result. Only OP_LOAD carries tags (XHR is active only during page load). */
enum { TAG_SUBREQ = 1, TAG_RESULT = 2,
       /* Deferred subrequests (spec/subreq_async.md): TAG_SUBREQ_ASYNC carries the TAG_SUBREQ
        * fields but the worker does not wait for the reply; TAG_NETWAIT asks the parent for the
        * replies of every deferred request issued so far, in issue order. */
       TAG_SUBREQ_ASYNC = 3, TAG_NETWAIT = 4,
       /* [size_t len][media bytes] -> mf wire of decoded frames (spec/media_frames.md) */
       TAG_MEDIA = 5, TAG_PREVIEW = 6 };   /* [title_len][title][view]: before the scripts run */

#define TAB_MAX_ASYNC_PENDING SQB_MAX_JOBS            /* deferred requests outstanding */
#define TAB_MAX_NET_ROUNDS    32                      /* drain rounds per operation */
#define TAB_ASYNC_THREADS     6                       /* overlapping fetches (Firefox per-host limit) */
#define TAB_MAX_BATCH_BYTES   ((size_t)(64u * 1024u * 1024u)) /* reply bytes one batch may hand the worker */

/* Per-page subresource caps (anti-DoS): a hostile script cannot drive unbounded fetches
 * or amplification through the parent. */
#define TAB_MAX_SUBREQ        128
#define TAB_MAX_SUBRESOURCE   ((size_t)(16u * 1024u * 1024u))  /* matches SF_DEFAULT_MAX_BODY; modern app bundles (e.g. youtube main) exceed 8 MiB */
#define TAB_MAX_JS_JOBS       4096   /* pending-job pump bound (promise microtasks) */

/* Handshake bytes (child -> parent) after the confinement attempt. */
enum { TAB_READY = 0x55, TAB_NO_CONFINE = 0xAA };

_Static_assert(TAB_WIRE_GRID_N == 9, "PV_GRID_TRACKS drift");
_Static_assert(FC_MAX_BOXES == BT_MAX_POSITIONED, "box cap coupling");


/* =========================== child side ============================== */

typedef struct child_state {
    hp_document    *doc;
    dom_index      *idx;
    js_context     *js;
    int             repl_api;  /* Freebug command-line API installed for this page */
    jd_opaque       jd_op;  /* per-context binding state; lives with child_state */
    jd_click_state *click;  /* owned by child_state, freed on reset */
    uint64_t        session_key;
    fb_buffer       log; /* console capture (Freebug); persists across loads/evals */
    int32_t         click_x, click_y; /* OP_CLICK viewport point (0 unless the page is trusted) */
    int             rfd;        /* worker read fd  (parent -> child): for subresource replies */
    int             wfd;        /* worker write fd (child -> parent): for subresource requests */
    int             net_active; /* 1 only during a page-load script window (XHR allowed) */
    int             subreq_used;/* subresource requests issued this load (capped) */
    int             async_pending; /* deferred requests whose reply has not been read yet */
    int             last_run_js;       /* render params from the last OP_LOAD */
    int             last_reader;
    int             last_prefers_dark;
    int             last_viewport_w;   /* @media render width (0 => normalized default) */
    int             frame_id;          /* 0 = top document, 1..15 = iframe document (frame_broker id) */
    int             has_opener;        /* a script-opened window: window.opener exists (spec/popup_link.md) */
    char           *extern_css;        /* fetched <link rel=stylesheet> bodies (Hito 27); */
    size_t          extern_css_len;    /* kept so click/re-derive restyles without refetch */
    pv_view        *preserved_view;    /* pre-script DOM snapshot (fallback when jQuery */
                                        /* corrupts the tree on mutation re-derive) */
    int             last_net;          /* last OP_LOAD had net granted (trusted host) */
    char            frame_names[TAB_MAX_FRAME_NAMES + 8];  /* "null\nn\n\n" + named windows (frame_broker 11) */
    char            identity[IDN_SERIAL_MAX]; /* the user's identity override (idn_serialize), "" = none */
    char           *page_url;          /* the loaded page's URL: base of module specifiers */
    im_map         *imap;              /* the page's first <script type=importmap>, or NULL */
    jg_table        geom;              /* laid-out geometry installed into js (OP_GEOM) */
    /* dom_mutation_count when the last view was derived from this page, and whether there
     * is one: a lazy tick whose tree still has that count sends no view (spec/tab.md). */
    uint64_t        view_gen;
    int             view_gen_ok;
    int      preview;          /* this load's parent wants the pre-script view (OP_LOAD) */
    int      op_lazy;          /* this operation may answer "unchanged" (OP_LAZY) */
    int             static_rederive; /* one mutation reply may rebuild a no-JS page (:target) */
    /* Query containers of the last derived view and the widths it evaluated with
     * (spec/css_mq.md). cq_gen/cq_rederives bound the re-derivations a geometry
     * table may trigger per DOM generation. */
    pv_cq_src       cq;
    uint64_t        cq_gen;
    int             cq_rederives;
    shc_cache      *sheets;            /* the page's parsed sheet, reused while its CSS text
                                        * is unchanged (spec/sheet_cache.md); lazily created */
    pv_computed    *computed;          /* retained cascade behind getComputedStyle (trusted) */
    uint64_t        computed_sig;      /* css_signature the cascade snapshot was taken at */
    /* A JS context with the page-independent shims already installed over a blank document,
     * built while the worker was idle (child_prepare_js) so the ~13 ms of shim compilation is
     * not on the load's critical path. Own opaque: the live page's cs->jd_op must not be touched. */
    js_context     *prep_js;
    hp_document    *prep_doc;
    dom_index      *prep_idx;
    jd_opaque       prep_op;
    char   prelude[32768];  /* FREEDOM_JS_PRELUDE text, read before seccomp */
    size_t prelude_len;
} child_state;

static int write_opens(int wfd, child_state *cs);
static int write_ws(int wfd, child_state *cs);
static int write_storage(int wfd, child_state *cs);
static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture);
static void child_attach_canvases(js_context *js, pv_view *v);
static void tab_async_sync(tab *t);
static void tab_async_join(tab *t);

/* The worker's sheet cache, created on first use. NULL on OOM: every consumer then
 * parses afresh, exactly as without a cache. */
/* Re-derivations one DOM generation may spend on container widths that moved. */
#define TAB_CQ_REDERIVE_MAX 2

/* pv_cq_src.width: the element's laid-out border-box width from the last geometry
 * table the parent sent, or -1 (no table: an untrusted page never gets one). */
static int child_cq_width(void *ctx, dom_node_id node) {
    const child_state *cs = (const child_state *)ctx;
    const jg_rect *r = jg_find(&cs->geom, node);
    return (r != NULL && r->w >= 0) ? (int)r->w : -1;
}

/* pv_node_ids.id_of: the live DOM handle of an element, so every id the view carries
 * (clicks, events, geometry) names the SAME node the page's JS holds, whatever the
 * scripts inserted before it (spec/page_view.md "Los ids de la vista..."). */
static dom_node_id child_node_id(void *ctx, const void *native) {
    child_state *cs = (child_state *)ctx;
    return (cs->idx != NULL) ? dom_handle_of_native(cs->idx, native) : DOM_NODE_NONE;
}

static pv_cq_src *child_cq(child_state *cs) {
    cs->cq.width = child_cq_width;
    cs->cq.ctx = cs;
    return &cs->cq;
}

/* A new geometry table arrived: when a query container of the view the parent holds
 * now measures differently from the width that view was derived with, the view is
 * stale (its @container rules were gated on the old width) and the next tick
 * re-derives it. Bounded per DOM generation so a container whose width follows its
 * content can never oscillate forever. */
static void child_cq_geometry_changed(child_state *cs) {
    if (!cs->view_gen_ok || cs->cq.n == 0) return;
    if (cs->cq_gen != cs->view_gen) { cs->cq_gen = cs->view_gen; cs->cq_rederives = 0; }
    if (cs->cq_rederives >= TAB_CQ_REDERIVE_MAX) return;
    for (size_t i = 0; i < cs->cq.n && i < PV_CQ_MAX; ++i) {
        int bw = child_cq_width(cs, cs->cq.node[i]);
        int w = (bw < 0) ? -1 : (bw > cs->cq.edges[i] ? bw - cs->cq.edges[i] : 0);
        if (w != cs->cq.used[i]) {
            cs->view_gen_ok = 0;
            ++cs->cq_rederives;
            return;
        }
    }
}

static shc_cache *child_sheets(child_state *cs) {
    if (cs->sheets == NULL) cs->sheets = shc_new(0);
    return cs->sheets;
}

static void child_reset_page(child_state *cs) {
    pv_computed_free(cs->computed);
    cs->computed = NULL;
    if (cs->js != NULL) { js_context_free(cs->js); cs->js = NULL; }
    cs->repl_api = 0;
    if (cs->click != NULL) { jd_click_state_free(cs->click); cs->click = NULL; }
    if (cs->idx != NULL) { dom_free(cs->idx); cs->idx = NULL; }
    if (cs->doc != NULL) { hp_document_free(cs->doc); cs->doc = NULL; }
    free(cs->extern_css);
    cs->extern_css = NULL;
    cs->extern_css_len = 0;
    pv_free(cs->preserved_view);
    cs->preserved_view = NULL;
    cs->view_gen_ok = 0;
    cs->cq.n = 0;
    jg_free(&cs->geom);   /* after js: the context held the only pointer to it */
    free(cs->page_url);
    cs->page_url = NULL;
    im_free(cs->imap);
    cs->imap = NULL;
}

static uint64_t sig_mix(uint64_t h, const char *s, size_t n) {
    for (size_t i = 0; i < n; ++i) h = (h ^ (uint8_t)s[i]) * 1099511628211ULL;
    return (h ^ 0xff) * 1099511628211ULL;
}

/* What the retained cascade depends on: every <style> text plus the attributes of
 * <html>/<body> (class/data-* theme palettes are scoped by them). Cheap, and unchanged
 * by the style/class writes of a script that merely reads computed values back. */
static uint64_t computed_signature(const dom_index *idx) {
    uint64_t h = 1469598103934665603ULL;
    dom_node_id ids_stack[256];
    dom_node_id *ids = ids_stack;
    dom_node_id *ids_heap = NULL;
    size_t n = dom_get_by_tag(idx, "style", ids, 256);
    if (n > 256) {
        /* A design system keeps one <style> per component: a cap here would let a late rewrite of
         * the 257th stylesheet go unseen and serve a stale cascade. */
        if (n <= SIZE_MAX / sizeof *ids_heap) ids_heap = (dom_node_id *)calloc(n, sizeof *ids_heap);
        if (ids_heap != NULL) { ids = ids_heap; n = dom_get_by_tag(idx, "style", ids, n); }
        else n = 256;
    }
    for (size_t i = 0; i < n; ++i) {
        size_t len = 0;
        const char *t = dom_text_content(idx, ids[i], &len);
        if (t != NULL) h = sig_mix(h, t, len);
    }
    free(ids_heap);
    static const char *const roots[2] = { "html", "body" };
    for (int r = 0; r < 2; ++r) {
        dom_node_id id;
        if (dom_get_by_tag(idx, roots[r], &id, 1) == 0) continue;
        const char *names[32];
        size_t lens[32];
        size_t na = dom_attribute_names(idx, id, names, lens, 32);
        if (na > 32) na = 32;
        for (size_t k = 0; k < na; ++k) {
            char nm[64];
            if (lens[k] >= sizeof nm) continue;
            memcpy(nm, names[k], lens[k]);
            nm[lens[k]] = '\0';
            const char *v = dom_get_attribute(idx, id, nm, NULL);
            h = sig_mix(h, nm, lens[k]);
            if (v != NULL) h = sig_mix(h, v, strlen(v));
        }
    }
    return h;
}

/* Element h's style from the page's CURRENT cascade (spec/js_computed_style.md). The
 * retained sheet is a snapshot, so it is rebuilt when its inputs changed (a script added a
 * <style>, flipped a root theme class). 0 on success, -1 when any piece is missing. */
static int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                                double *font_px, int *inherited) {
    if (cs->doc == NULL || cs->idx == NULL) return -1;
    uint64_t sig = computed_signature(cs->idx);
    if (cs->computed == NULL || sig != cs->computed_sig) {
        pv_computed_free(cs->computed);
        cs->computed = pv_computed_new_cached(cs->doc, cs->last_prefers_dark, cs->extern_css,
                                              cs->extern_css_len, cs->last_viewport_w,
                                              child_sheets(cs));
        cs->computed_sig = sig;
    }
    const void *native = dom_native_node(cs->idx, h);
    if (cs->computed == NULL || native == NULL
        || pv_computed_get(cs->computed, native, st, font_px, inherited) != 0) return -1;
    return 0;
}

/* jd_computed_fn: the computed value of `prop` for element h from the page's CURRENT
 * cascade (spec/js_computed_style.md). The retained sheet is a snapshot, so it is
 * rebuilt when its inputs changed (a script added a <style>, flipped a root theme class).
 * prop == NULL lists the supported names. Fail closed: any missing piece yields "". */
static int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap) {
    child_state *cs = (child_state *)ctx;
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (prop == NULL) {
        size_t n = 0;
        for (size_t i = 0; i < ccm_property_count(); ++i) {
            const char *name = ccm_property_name(i);
            size_t nl = strlen(name);
            size_t need = nl + (n != 0 ? 1 : 0);
            if (n + need + 1 > cap) break;
            if (n != 0) out[n++] = '\n';
            memcpy(out + n, name, nl);
            n += nl;
            out[n] = '\0';
        }
        return (int)n;
    }
    css_style st;
    double font_px = 0.0;
    int inherited = -1;
    if (child_computed_style(cs, h, &st, &font_px, &inherited) != 0) return 0;
    /* HTML 15.3.1: `[hidden]{display:none}` is a UA rule -- an author display wins over it,
     * exactly as the renderer applies it (page_view in_hidden_subtree). */
    if (st.display == CSS_DISP_UNSET && dom_get_attribute(cs->idx, h, "hidden", NULL) != NULL)
        st.display = CSS_DISP_NONE;
    size_t tl = 0;
    const char *tag = dom_tag_name(cs->idx, h, &tl);
    char tagbuf[32];
    if (tag != NULL && tl < sizeof tagbuf) { memcpy(tagbuf, tag, tl); tagbuf[tl] = '\0'; }
    else tagbuf[0] = '\0';
    for (char *c = tagbuf; *c != '\0'; ++c) if (*c >= 'A' && *c <= 'Z') *c = (char)(*c + 32);
    ccm_input in = { &st, font_px, inherited, tagbuf[0] != '\0' ? tagbuf : NULL };
    return (int)ccm_get(&in, prop, out, cap);
}

/* jd_fetch_fn: the confined worker has NO network (CLONE_NEWNET + seccomp). An XHR/fetch
 * from page script is proxied to the TRUSTED parent over the existing pipes: write a
 * TAG_SUBREQ frame, block for the parent's reply. The parent re-applies the FULL network
 * policy (host blocklist/tracker filter, realm routing, TLS-PQ) before fetching, so a
 * compromised worker still cannot reach a blocked host. Refused/over-budget/IO-error =>
 * non-zero (XHR completes with status 0). Only callable inside a page-load script window
 * (net_active) so it never desyncs the OP_EVAL/OP_DECODE_IMAGE response paths. */
typedef struct net_reply {
    int32_t status;
    int32_t ms;                  /* parent-measured wall time of the fetch */
    char   *body;  size_t body_len;
    char   *ctype;
    char   *hdrs;
} net_reply;

static void net_reply_free(net_reply *r) { free(r->body); free(r->ctype); free(r->hdrs); memset(r, 0, sizeof *r); }

/* Writes one subrequest frame under `tag`; validates like every other worker-side limit. */
static int child_write_subreq(child_state *cs, uint8_t tag, const char *method, const char *url,
                              const char *body, size_t body_len, const char *req_headers) {
    if (cs == NULL || !cs->net_active) return -1;
    if (cs->subreq_used >= TAB_MAX_SUBREQ) return -1;
    size_t mlen = (method != NULL) ? strlen(method) : 0;
    size_t ulen = (url != NULL) ? strlen(url) : 0;
    if (ulen == 0 || ulen > TAB_MAX_URL || mlen > 16 || body_len > TAB_MAX_SUBRESOURCE)
        return -1;
    size_t hlen = (req_headers != NULL) ? strlen(req_headers) : 0;
    if (hlen > RP_HDR_MAX_BYTES) hlen = 0;      /* over the cap: the page's headers are dropped */
    cs->subreq_used++;
    if (write_full(cs->wfd, &tag, 1) != 0
     || write_full(cs->wfd, &mlen, sizeof mlen) != 0
     || (mlen != 0 && write_full(cs->wfd, method, mlen) != 0)
     || write_full(cs->wfd, &ulen, sizeof ulen) != 0
     || write_full(cs->wfd, url, ulen) != 0
     || write_full(cs->wfd, &body_len, sizeof body_len) != 0
     || (body_len != 0 && write_full(cs->wfd, body, body_len) != 0)
     || write_full(cs->wfd, &hlen, sizeof hlen) != 0
     || (hlen != 0 && write_full(cs->wfd, req_headers, hlen) != 0))
        return -1;
    return 0;
}

/* Reads one reply [status][body][ctype][headers][ms] (the format tab_write_reply produces). */
static int child_read_reply(child_state *cs, net_reply *out) {
    memset(out, 0, sizeof *out);
    size_t rlen = 0, clen = 0, xlen = 0;
    if (read_full(cs->rfd, &out->status, sizeof out->status) != 0
     || read_full(cs->rfd, &rlen, sizeof rlen) != 0
     || rlen > TAB_MAX_SUBRESOURCE || rlen == (size_t)-1)
        return -1;
    out->body = (char *)malloc(rlen + 1);
    if (out->body == NULL) return -1;
    if (rlen != 0 && read_full(cs->rfd, out->body, rlen) != 0) { net_reply_free(out); return -1; }
    out->body[rlen] = '\0';
    out->body_len = rlen;
    if (read_full(cs->rfd, &clen, sizeof clen) != 0 || clen > 256 || clen == (size_t)-1) { net_reply_free(out); return -1; }
    out->ctype = (char *)malloc(clen + 1);
    if (out->ctype == NULL) { net_reply_free(out); return -1; }
    if (clen != 0 && read_full(cs->rfd, out->ctype, clen) != 0) { net_reply_free(out); return -1; }
    out->ctype[clen] = '\0';
    if (read_full(cs->rfd, &xlen, sizeof xlen) != 0 || xlen > SF_RESPONSE_HEADERS_MAX || xlen == (size_t)-1) {
        net_reply_free(out); return -1;
    }
    out->hdrs = (char *)malloc(xlen + 1);
    if (out->hdrs == NULL) { net_reply_free(out); return -1; }
    if (xlen != 0 && read_full(cs->rfd, out->hdrs, xlen) != 0) { net_reply_free(out); return -1; }
    out->hdrs[xlen] = '\0';
    if (read_full(cs->rfd, &out->ms, sizeof out->ms) != 0) { net_reply_free(out); return -1; }
    return 0;
}

static int child_fetch(void *vctx, const char *method, const char *url,
                       const char *body, size_t body_len, const char *req_headers,
                       int *out_status, char **out_body, size_t *out_body_len,
                       char **out_ctype, char **out_headers) {
    child_state *cs = (child_state *)vctx;
    *out_status = 0; *out_body = NULL; *out_body_len = 0; *out_ctype = NULL;
    if (out_headers != NULL) *out_headers = NULL;
    if (child_write_subreq(cs, TAG_SUBREQ, method, url, body, body_len, req_headers) != 0) return -1;
    net_reply r;
    if (child_read_reply(cs, &r) != 0) return -1;
    *out_status = (int)r.status; *out_body = r.body; *out_body_len = r.body_len; *out_ctype = r.ctype;
    if (out_headers != NULL) *out_headers = r.hdrs; else free(r.hdrs);
    return 0;
}

static int fd_read_io(void *c, void *buf, size_t n) { return read_full(*(int *)c, buf, n); }
static int fd_write_io(void *c, void *buf, size_t n) { return write_full(*(int *)c, buf, n); }

/* jm_frames_fn: the media bytes go to the trusted parent, which decodes them in the isolated
 * decoder process; the reply is validated frame by frame (mf_read). Same window and quota as a
 * subrequest. */
static int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out) {
    child_state *cs = (child_state *)vctx;
    mf_init(out);
    if (cs == NULL || !cs->net_active || cs->subreq_used >= TAB_MAX_SUBREQ
        || bytes == NULL || len == 0 || len > MF_MAX_INPUT) return -1;
    cs->subreq_used++;
    uint8_t tag = TAG_MEDIA;
    if (write_full(cs->wfd, &tag, 1) != 0 || write_full(cs->wfd, &len, sizeof len) != 0
        || write_full(cs->wfd, bytes, len) != 0)
        return -1;
    return mf_read(fd_read_io, &cs->rfd, out);
}

/* Deferred request (jd_fetch_async_fn): the frame goes out, the reply is read by child_net_drain. */
static int child_fetch_async(void *vctx, const char *method, const char *url,
                             const char *body, size_t body_len, const char *req_headers) {
    child_state *cs = (child_state *)vctx;
    if (cs == NULL || cs->async_pending >= TAB_MAX_ASYNC_PENDING) return -1;
    if (child_write_subreq(cs, TAG_SUBREQ_ASYNC, method, url, body, body_len, req_headers) != 0) return -1;
    cs->async_pending++;
    return 0;
}

/* Asks the parent for the deferred replies and hands each to its callback (issue order); the
 * callbacks may queue more, so it repeats (bounded). Called with the network window open, before
 * the view is derived: whatever the callbacks changed is part of this operation's result. All
 * replies are READ first, then delivered: JS never writes a frame while the parent is still
 * writing replies (no pipe deadlock). */
/* Delivers the deferred replies that arrive within settle_ms (all rounds share it; 0 = only
 * what is already finished). What is still in flight stays pending for a later tick. */
static void child_net_drain(child_state *cs, int settle_ms) {
    if (cs == NULL || cs->js == NULL || !cs->net_active) return;
    struct timespec d0;
    clock_gettime(CLOCK_MONOTONIC, &d0);
    for (int round = 0; cs->async_pending > 0 && round < TAB_MAX_NET_ROUNDS; ++round) {
        struct timespec dn;
        clock_gettime(CLOCK_MONOTONIC, &dn);
        long spent = (long)((dn.tv_sec - d0.tv_sec) * 1000L + (dn.tv_nsec - d0.tv_nsec) / 1000000L);
        uint32_t wait_ms = (settle_ms > spent) ? (uint32_t)(settle_ms - spent) : 0u;
        uint8_t tag = TAG_NETWAIT;
        uint32_t k32 = 0;
        if (write_full(cs->wfd, &tag, 1) != 0 || write_full(cs->wfd, &wait_ms, sizeof wait_ms) != 0
            || read_full(cs->rfd, &k32, sizeof k32) != 0) { cs->async_pending = 0; return; }
        if (k32 > (uint32_t)cs->async_pending) { cs->async_pending = 0; return; }   /* desync: fail closed */
        int n = (int)k32;
        int queued = cs->async_pending;
        cs->async_pending -= n;
        if (n == 0) return;                        /* nothing ready: never spin */
        net_reply *rep = (net_reply *)calloc((size_t)n, sizeof *rep);
        uint32_t *pos = (uint32_t *)calloc((size_t)n, sizeof *pos);
        if (rep == NULL || pos == NULL) { free(rep); free(pos); cs->async_pending = 0; return; }
        int got = 0;
        for (; got < n; ++got) {
            /* pos indexes the queue as it stands once the earlier replies left it. */
            if (read_full(cs->rfd, &pos[got], sizeof pos[got]) != 0
                || pos[got] >= (uint32_t)(queued - got)) break;
            if (child_read_reply(cs, &rep[got]) != 0) break;
        }
        for (int i = 0; i < got; ++i) {
            (void)jd_net_deliver(cs->js, (int)pos[i], rep[i].status != 0 ? 0 : -1, (int)rep[i].status,
                                 rep[i].body, rep[i].body_len, rep[i].ctype, rep[i].hdrs, (int)rep[i].ms);
            net_reply_free(&rep[i]);
        }
        free(rep);
        free(pos);
        if (got < n) { cs->async_pending = 0; return; }   /* pipe broken / desync: fail closed */
        (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    }
}

/* Hands a parser-inserted <script async src> to the page's dynamic-script loader (js_dom_ext
 * __startParserAsync). The src travels as a JS string literal: every byte outside [A-Za-z0-9] is
 * escaped (\xHH below 0x80, %HH above, which is what a URL means by it), so no src can close the
 * literal. 0 = handed over; -1 = not available (the caller fetches it the blocking way). */
static int child_start_parser_async(child_state *cs, const char *src) {
    if (cs->js == NULL || src == NULL) return -1;
    size_t n = strlen(src);
    if (n > URL_MAX_LEN) return -1;
    static const char pre[] = "typeof __startParserAsync==='function'?(__startParserAsync(\"";
    static const char post[] = "\"),1):0";
    size_t cap = sizeof pre + n * 4 + sizeof post + 1;
    char *code = (char *)malloc(cap);
    if (code == NULL) return -1;
    size_t w = 0;
    memcpy(code, pre, sizeof pre - 1);
    w = sizeof pre - 1;
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)src[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) {
            code[w++] = (char)c;
        } else if (c < 0x80) {
            code[w++] = '\\'; code[w++] = 'x'; code[w++] = hex[c >> 4]; code[w++] = hex[c & 15];
        } else {
            code[w++] = '%'; code[w++] = hex[c >> 4]; code[w++] = hex[c & 15];
        }
    }
    memcpy(code + w, post, sizeof post - 1);
    w += sizeof post - 1;
    js_result r;
    memset(&r, 0, sizeof r);
    int ok = js_eval(cs->js, code, w, &r) == JS_OK && r.value != NULL && strcmp(r.value, "1") == 0;
    js_result_free(&r);
    free(code);
    if (ok) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    return ok ? 0 : -1;
}

/* FREEDOM_JS_PROFILE=1: wall time of each worker load phase, on the worker's stderr. */
static double prof_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1.0e6;
}
static int prof_on(void) {
    static int on = -1;
    if (on < 0) on = (getenv("FREEDOM_JS_PROFILE") != NULL);
    return on;
}
static void prof_lap(const char *what, double *t0) {
    if (!prof_on()) return;
    double t = prof_now_ms();
    fprintf(stderr, "tab-profile %-14s %7.1f ms\n", what, t - *t0);
    *t0 = t;
}

/* Parse + index + fresh JS context bound to the page and the anti-fp env. When
 * run_js, inline <script>s are kept (not stripped) so child_handle_load can execute
 * them; event-handler attributes (on*) are stripped regardless. page_url (may be
 * NULL/empty) backs the page JS's real `location.*`; navigation capture is armed
 * regardless of run_js (a no-JS load simply never records a request). */
/* Installs the page-independent part of the JS environment into a spare context, once, before
 * the worker's first request. Any failure just leaves no prepared context and child_load builds
 * one the ordinary way. */
static void child_prepare_js(child_state *cs) {
    if (cs->prep_js != NULL) return;
    static const char blank[] = "<html><head></head><body></body></html>";
    hp_config cfg = hp_config_default();
    cfg.strip_scripts = 1;
    hp_document *d = NULL;
    dom_index *ix = NULL;
    js_context *js = NULL;
    if (hp_parse(blank, sizeof blank - 1, &cfg, &d) != HP_OK) return;
    if (dom_build(d, &ix) != DOM_OK) { hp_document_free(d); return; }
    if (js_context_new(NULL, &js) != JS_OK) { dom_free(ix); hp_document_free(d); return; }
    if (jd_install(js, ix, &cs->prep_op) != JD_OK) {
        js_context_free(js); dom_free(ix); hp_document_free(d);
        return;
    }
    /* The bulk of the seal is page-independent: pay for it here, off the load path. The
     * load seals again, which then only covers what the per-page installs added. */
    (void)jn_seal(js);
    cs->prep_js = js;
    cs->prep_doc = d;
    cs->prep_idx = ix;
}

static int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      int net_allowed, const char *page_url) {
    child_reset_page(cs);
    cs->subreq_used = 0;
    cs->async_pending = 0;          /* the parent discards its batch at OP_LOAD */
    double pt = prof_now_ms();

    hp_config cfg = hp_config_default();
    cfg.strip_scripts = run_js ? 0 : 1; /* keep scripts only when JS will run */
    cfg.scripting = run_js ? 1 : 0;     /* scripts run => <noscript> is text, never styles */

    hp_document *doc = NULL;
    if (hp_parse(html, len, &cfg, &doc) != HP_OK) return -1;
    prof_lap("html-parse", &pt);

    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return -1; }
    prof_lap("dom-index", &pt);

    js_context *js = NULL;
    int adopted = 0;
    if (cs->prep_js != NULL) {
        /* The shims are already installed (child_prepare_js): move the context onto this page. */
        js = cs->prep_js;
        if (jd_rebind(js, idx, &cs->prep_op, &cs->jd_op) == JD_OK) {
            adopted = 1;
            dom_free(cs->prep_idx);
            hp_document_free(cs->prep_doc);
            cs->prep_js = NULL; cs->prep_idx = NULL; cs->prep_doc = NULL;
        } else {
            js = NULL;       /* unusable: drop it and build the ordinary way */
            js_context_free(cs->prep_js);
            dom_free(cs->prep_idx);
            hp_document_free(cs->prep_doc);
            cs->prep_js = NULL; cs->prep_idx = NULL; cs->prep_doc = NULL;
        }
    }
    if (js == NULL && js_context_new(NULL, &js) != JS_OK) {
        dom_free(idx); hp_document_free(doc); return -1;
    }
    prof_lap("js-context-new", &pt);
    /* Per-origin canvas/audio readback key: combine the per-worker session secret
     * with the page's registrable domain (eTLD+1) so two sites rendered by the same
     * worker get unlinkable poisoning. A URL with no host (file://, empty) yields no
     * registrable domain -> NULL -> a stable per-session namespace key. */
    char rb_host[256], rb_site[256];
    const char *rb_origin = NULL;
    if (page_url != NULL
     && rp_host_of(page_url, rb_host, sizeof rb_host) == 0
     && rp_site_of(rb_host, rb_site, sizeof rb_site) == 0) {
        rb_origin = rb_site;
    }
    cs->click = jd_click_state_new();
    if (cs->click == NULL) {
        js_context_free(js); dom_free(idx); hp_document_free(doc); return -1;
    }
    uint64_t readback_key = fp_origin_key(cs->session_key, rb_origin);
    idn_config idn_cfg;
    idn_parse(&idn_cfg, cs->identity);              /* an unreadable line is the default identity */
    if ((!adopted && jd_install(js, idx, &cs->jd_op) != JD_OK)
     || jd_install_events(js, cs->click) != JD_OK
     || je_install_identity_trusted(js, TAB_SCREEN_W, TAB_SCREEN_H, idn_cfg.user_agent, idn_cfg.languages,
                                    net_allowed && run_js) != JE_OK
     || je_install_canvas(js, (net_allowed && run_js) ? JE_READBACK_EXACT : readback_key) != JE_OK) {
        js_context_free(js); jd_click_state_free(cs->click); cs->click = NULL;
        dom_free(idx); hp_document_free(doc); return -1;
    }
    prof_lap("js-install", &pt);   /* ~13 ms: the document/modern/url/ext shims are compiled per page */
    /* Capturing console for Freebug: a fresh page starts with an empty transcript;
     * the buffer (stable child_state member) is wired into the new context's runtime
     * opaque. Installed regardless of run_js so the REPL works on any page. */
    fb_buffer_reset(&cs->log);
    (void)jd_install_console(js, &cs->log);
    /* Install a real `location` over the page URL (https, or a local file:// page with an
     * opaque origin); any other URL still gets href + navigation capture (parts == NULL). */
    if (page_url != NULL && page_url[0] != '\0') {
        url_parts parts;
        int have = (url_split_location(page_url, &parts) == URL_OK);
        (void)jd_set_location(js, page_url, have ? &parts : NULL);
    }
    /* Network APIs (XMLHttpRequest/fetch) are installed ONLY when the trusted parent
     * granted net access for this host (allow.conf AND js.conf). Otherwise they stay
     * undefined (Same-Origin-by-construction holds). child_fetch still refuses unless
     * net_active is set during the script window, so install is safe regardless. */
    if (run_js && net_allowed) {
        (void)jd_install_xhr_ex(js, child_fetch, cs, child_fetch_async, cs);
        js_devtools_enable(js);   /* trusted page: record, so Freebug's Profile / Throws tabs have data */
    }
    /* indexedDB lives in page memory and only for a trusted host (like localStorage in RAM). */
    if (run_js && net_allowed) (void)jd_install_indexeddb(js);
    /* navigator.geolocation: only a trusted host, only when the user fixed a place. */
    if (run_js && net_allowed && idn_cfg.geo_mode == IDN_GEO_FIXED)
        (void)jd_install_geolocation(js, idn_cfg.geo_lat, idn_cfg.geo_lon, idn_cfg.geo_accuracy_m);

    prof_lap("js-net-install", &pt);
    /* A page whose scripts will run is sealed later, after the trusted runtime is enabled
     * (child_handle_load); one that runs none is sealed here, for the REPL. */
    if (!run_js) (void)jn_seal(js);

    cs->doc = doc; cs->idx = idx; cs->js = js;
    return 0;
}

/* Writes one length-prefixed string field (the write mirror of read_field): a size_t
 * length then the bytes, with NULL/empty encoded as length 0. */
static int write_field(int fd, const char *s) {
    size_t len = (s != NULL) ? strlen(s) : 0;
    if (write_full(fd, &len, sizeof len) != 0) return -1;
    if (len != 0 && write_full(fd, s, len) != 0) return -1;
    return 0;
}

/* Serialises the display list:
 *   [count]( kind,heading,bold,italic,indent,break, text, href, src, img_w,img_h, fg_rgb,bg_rgb,
 *            text_align,font_scale,font_abs,line_scale,text_decoration,
 *            font_family,text_transform,letter_spacing,word_spacing,
 *            shadow_dx,shadow_dy,shadow_color,opacity,valign,text_indent,white_space,
 *            text_overflow,word_break,visibility,
 *            cont_id,cont_display,cont_gap,cont_justify,cont_cols,cont_rows,
 *            cont_col_w[PV_GRID_TRACKS],grid_span,
 *            flex_grow,flex_shrink,flex_basis,flex_order,flex_direction,cont_item,
 *            cont_wrap,cont_row_gap,cont_align_items,flex_align_self,
 *            (block B tail: ...,float_omr_pct,flex_mauto),
 *            float_side,float_id,float_clear,
 *            float_ml,float_ml_pct,float_mr,float_mr_pct,
 *            float_oid,float_oside,float_oml,float_oml_pct,float_omr,float_omr_pct,
  *            box_l,box_r,box_w,box_center,box_mt,box_mb,box_w_pct,
 *            block_id,ua_tag,
 *            input_type,form_id,form_method, name, value )*
 * then the box-definition tree (Step D): [nbox]( the 213 box int32 fields, then the
 * background-image url() string, length-prefixed like the run strings above )*.
 * block_id on a run says which box it belongs to; boxes[block_id] carries the
 * decoration + parent.
 * with each string length-prefixed (a length of 0 means absent). The fixed-width
 * fields travel for every run so a hostile child cannot desync the stream by
 * varying the per-run layout; non-image runs carry an empty src and -1 dimensions,
 * a run without an author color carries fg_rgb == -1, and non-input runs carry an
 * empty name/value, form_id == -1 and form_method == 0.
 *
 * The scalar fields are marshalled as bulk int32 blocks (head[6], block A[36], the
 * grid array, block B[26]) exactly like the box-def f[] array, NOT one write_full per
 * field: the block literal lists each field once, so read_view mirrors it by index and
 * a desync becomes structurally hard. Adding a field is one entry in the write block +
 * one in the read extraction, like the box def. NO tags/versioning: the worker is the
 * SAME binary as the parent (/proc/self/exe --tab-worker), so write_view and read_view
 * are always the same build -- there is no version skew to tolerate. */
static int write_view_raw(int wfd, const pv_view *v);
static int write_view(int wfd, const pv_view *v) {
    int saved_armed = tl_wbuf.armed, saved_fd = tl_wbuf.fd;
    tl_wbuf.fd = wfd;
    tl_wbuf.len = 0;
    tl_wbuf.armed = 1;
    int rc = write_view_raw(wfd, v);
    if (tab_wflush() != 0) rc = -1;
    tl_wbuf.armed = saved_armed;
    tl_wbuf.fd = saved_fd;
    return rc;
}
static int write_view_raw(int wfd, const pv_view *v) {
    size_t n = pv_count(v);
    if (write_full(wfd, &n, sizeof n) != 0) return -1;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(v, i);
        int32_t head[6] = {
            (int32_t)r->kind, (int32_t)r->heading, (int32_t)r->bold,
            (int32_t)r->italic, (int32_t)r->indent, (int32_t)r->block_break,
        };
        /* Block A: fixed-width scalars between the head strings and the grid array
         * (image dims, colors, the whole text-presentation set, container params). */
        int32_t a[TAB_WIRE_A_N] = {
            (int32_t)r->img_w, (int32_t)r->img_h, (int32_t)r->fg_rgb, (int32_t)r->bg_rgb,
            (int32_t)r->text_align, (int32_t)r->font_scale, (int32_t)r->line_scale,
            (int32_t)r->text_decoration, (int32_t)r->font_family, (int32_t)r->text_transform,
            (int32_t)r->letter_spacing, (int32_t)r->word_spacing,
            (int32_t)r->shadow_dx, (int32_t)r->shadow_dy, (int32_t)r->shadow_color,
            (int32_t)r->opacity, (int32_t)r->valign, (int32_t)r->text_indent,
            (int32_t)r->white_space, (int32_t)r->text_overflow, (int32_t)r->word_break,
            (int32_t)r->text_decoration_color, (int32_t)r->text_decoration_style,
            (int32_t)r->text_decoration_thickness,
            (int32_t)r->tab_size, (int32_t)r->direction, (int32_t)r->font_variant,
            (int32_t)r->list_style_pos, (int32_t)r->image_rendering, (int32_t)r->caret_color,
            (int32_t)r->object_fit,
            (int32_t)r->cont_id, (int32_t)r->cont_display, (int32_t)r->cont_gap,
            (int32_t)r->cont_justify, (int32_t)r->cont_cols, (int32_t)r->cont_rows,
            /* inherited visibility (appended; read_view mirrors this) */
            (int32_t)r->visibility,
            (int32_t)r->object_pos,
            (int32_t)r->text_underline_offset,
        };
        int32_t gtw[PV_GRID_TRACKS + 1];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
            gtw[gk] = (int32_t)r->cont_col_w[gk];
        gtw[PV_GRID_TRACKS] = (int32_t)r->grid_span;
        /* Block B: fixed-width scalars after the grid array (flex item, float, author
         * box model, block/node id, form control). */
        int32_t b[TAB_WIRE_B_N] = {
            (int32_t)r->flex_grow, (int32_t)r->flex_shrink, (int32_t)r->flex_basis,
            (int32_t)r->flex_order, (int32_t)r->flex_direction, (int32_t)r->cont_item,
            (int32_t)r->cont_wrap, (int32_t)r->cont_row_gap, (int32_t)r->cont_align_items,
            (int32_t)r->flex_align_self,
            (int32_t)r->float_side, (int32_t)r->float_id, (int32_t)r->float_clear,
            (int32_t)r->box_l, (int32_t)r->box_r, (int32_t)r->box_w, (int32_t)r->box_center,
            (int32_t)r->box_mt, (int32_t)r->box_mb, (int32_t)r->box_w_pct,
            (int32_t)r->block_id, (int32_t)r->node_id,
            (int32_t)r->input_type, (int32_t)r->form_id, (int32_t)r->form_method,
            (int32_t)r->checked,
            (int32_t)r->row_span,
            /* gradient text, 2026-07-19 (appended; read_view mirrors this) */
            (int32_t)r->grad_text_n, (int32_t)r->grad_text_angle,
            (int32_t)r->grad_text_c[0], (int32_t)r->grad_text_c[1],
            (int32_t)r->grad_text_c[2], (int32_t)r->grad_text_c[3],
            /* the box enclosing this run's flex/grid container (appended) */
            (int32_t)r->cont_box_id,
            /* font-size absolute flag, 2026-07-31 (appended; read_view mirrors this).
             * Without it an author `font-size:40px` on an <h1> reached the painter as
             * a bare 250% and got multiplied by the UA heading scale -> 80px. */
            (int32_t)r->font_abs,
            /* user-agent box identity of the source block, 2026-08-10 (appended;
             * read_view mirrors this). Without it the painter cannot tell a <div>
             * from a <p> and gives both a paragraph's 1em margins. */
            (int32_t)r->ua_tag,
            /* <length-percentage> halves of the run's box placement,
             * 2026-08-12 (appended; read_view mirrors this). */
            (int32_t)r->box_l_pct, (int32_t)r->box_r_pct,
            (int32_t)r->box_mt_pct, (int32_t)r->box_mb_pct,
            /* Resolved named-grid cell, 2026-08-14 (appended; read_view mirrors
             * this). -1/-1 = auto-placed. */
            (int32_t)r->grid_row_start, (int32_t)r->grid_col_start,
            /* The replaced element's OWN box, 2026-08-15 (appended; read_view
             * mirrors this). Distinct from block_id -- see pv_run.own_box_id. An
             * unavailable <img> reads its declared width and aspect-ratio from it,
             * which is what keeps a blocked thumbnail the size its author reserved
             * instead of collapsing to a text-height bar. */
            (int32_t)r->own_box_id,
            /* Out-of-flow subtree membership (appended; read_view mirrors
             * this). See pv_run.oof_subtree. */
            (int32_t)r->oof_subtree,
            /* The float founder's own horizontal margins, 2026-09-07 (appended;
             * read_view mirrors this). See pv_run.float_ml. Without them the
             * band packer sizes border boxes and a negative-margin pull-up
             * (the holy-grail rail) wraps below instead of beside. */
            (int32_t)r->float_ml, (int32_t)r->float_ml_pct,
            (int32_t)r->float_mr, (int32_t)r->float_mr_pct,
            /* The OUTERMOST float founder, 2026-09-07 (appended; read_view
             * mirrors this). See pv_run.float_oid. Without it the painter
             * cannot see that an inner float lives inside a pulled outer
             * column, so the rail lays out below the articles instead of
             * beside them. */
            (int32_t)r->float_oid, (int32_t)r->float_oside,
            (int32_t)r->float_oml, (int32_t)r->float_oml_pct,
            (int32_t)r->float_omr, (int32_t)r->float_omr_pct,
            /* Main-axis auto margins of the flex item, 2026-09-29 (appended;
             * read_view mirrors this). See pv_run.flex_mauto. */
            (int32_t)r->flex_mauto,
            /* max-width as its own <length-percentage>, tanda 40 (appended;
             * read_view mirrors this). See pv_run.box_mw. */
            (int32_t)r->box_mw, (int32_t)r->box_mw_pct,
            /* Author @font-face match, spec/webfont.md (appended; read_view
             * mirrors this). See pv_run.fontface. A wf_name_hash, 0 = none;
             * bits ride the int32 channel untouched. */
            (int32_t)r->fontface,
            /* ::placeholder color of a text control, tanda 43 (appended;
             * read_view mirrors this). See pv_run.ph_color. */
            (int32_t)r->ph_color,
            /* text-wrap-style: balance, tanda 43 (appended). */
            /* bit 0 = text_balance; bit 1 = ctl_bare (the control's frame was cleared);
             * bit 2 = bg_inline (the background is an inline element's). */
            (int32_t)(r->text_balance | (r->ctl_bare << 1) | ((r->bg_inline & 1) << 2)),
            /* the image's height is its CSS px height, tanda 43 (appended). */
            (int32_t)(r->img_h_css | (r->img_inline << 1) | (r->img_lazy << 2)),
            /* the float founder's own width halves, tanda 44 (appended). */
            (int32_t)r->float_w, (int32_t)r->float_w_pct, (int32_t)r->float_box,
            /* the empty line a <br> leaves, br-line tanda (appended). */
            (int32_t)r->br_line,
            /* the run's block element, br-line tanda (appended). */
            (int32_t)r->block_node,
            /* the item's justify-self (appended). */
            (int32_t)r->justify_self,
            /* the OUTERMOST float founder's own width halves (appended). */
            (int32_t)r->float_ow, (int32_t)r->float_ow_pct, (int32_t)r->float_obox,
        };
        /* Wire order (unchanged): head, text|href|src|poster, A, grid, B,
         * select_opts|name|value. */
        if (write_full(wfd, head, sizeof head) != 0
         || write_field(wfd, r->text) != 0
         || write_field(wfd, r->href) != 0
         || write_field(wfd, r->src) != 0
         || write_field(wfd, r->poster_src) != 0
         || write_full(wfd, a, sizeof a) != 0
         || write_full(wfd, gtw, sizeof gtw) != 0
         || write_full(wfd, b, sizeof b) != 0
         || write_field(wfd, r->select_opts) != 0
         || write_field(wfd, r->name) != 0
         || write_field(wfd, r->value) != 0
         || write_field(wfd, r->font_list) != 0)
            return -1;
    }

    /* Box engine (Step D): the box TREE, after the run array. [nbox] then per box the
     * fixed-width fields in the SAME order read_view reconstructs them (the desync
     * gotcha). block_id is per-run above; here boxes[block_id] gives the decoration
     * + parent link. 2026-07-10 batch: 4 author-vertical-dimension fields appended
     * (height/min_h/max_h/min_w) -- the painter uses them in open_box. */
    size_t nb = pv_box_count(v);
    if (write_full(wfd, &nb, sizeof nb) != 0) return -1;
    for (size_t bi = 0; bi < nb; ++bi) {
        const pv_box_def *bd = pv_box_at(v, bi);
        int32_t f[TAB_WIRE_BOX_F_N] = {
            (int32_t)bd->parent_id, (int32_t)bd->box_sizing,
            (int32_t)bd->pad_t, (int32_t)bd->pad_r, (int32_t)bd->pad_b, (int32_t)bd->pad_l,
            (int32_t)bd->bord_tw, (int32_t)bd->bord_rw, (int32_t)bd->bord_bw, (int32_t)bd->bord_lw,
            (int32_t)bd->bord_ts, (int32_t)bd->bord_rs, (int32_t)bd->bord_bs, (int32_t)bd->bord_ls,
            (int32_t)bd->bord_tc, (int32_t)bd->bord_rc, (int32_t)bd->bord_bc, (int32_t)bd->bord_lc,
            (int32_t)bd->border_radius,
            (int32_t)bd->bsh_dx, (int32_t)bd->bsh_dy, (int32_t)bd->bsh_blur,
            (int32_t)bd->bsh_spread, (int32_t)bd->bsh_color, (int32_t)bd->bsh_inset,
            (int32_t)bd->outline_w, (int32_t)bd->outline_style, (int32_t)bd->outline_color,
            (int32_t)bd->box_l, (int32_t)bd->box_r, (int32_t)bd->box_w, (int32_t)bd->box_center,
            (int32_t)bd->bg_rgb,
            /* positioning (appended; read_view reads these at the same indices) */
            (int32_t)bd->position,
            (int32_t)bd->inset_top, (int32_t)bd->inset_right,
            (int32_t)bd->inset_bottom, (int32_t)bd->inset_left,
            (int32_t)bd->z_index,
            /* visibility / overflow / cursor (appended; read_view mirrors this) */
            (int32_t)bd->visibility,
            (int32_t)bd->overflow_x, (int32_t)bd->overflow_y,
            (int32_t)bd->cursor,
            /* outline-offset + aspect-ratio (appended; read_view mirrors this) */
            (int32_t)bd->outline_offset,
            (int32_t)bd->aspect_num, (int32_t)bd->aspect_den,
            /* 2026-07-10 author vertical dimensions (appended; read_view mirrors this) */
            (int32_t)bd->box_h, (int32_t)bd->box_min_h, (int32_t)bd->box_max_h,
            (int32_t)bd->box_min_w,
            /* 2026-07-10 wiring batch: pointer-events (appended; read_view mirrors this) */
            (int32_t)bd->pointer_events,
            /* Hito 32: symbolic per-mille width cap (appended; read_view mirrors this) */
            (int32_t)bd->box_w_pct,
            /* linear-gradient background (2026-07-11; read_view mirrors this) */
            (int32_t)bd->grad_n, (int32_t)bd->grad_angle,
            (int32_t)bd->grad_c0, (int32_t)bd->grad_c1,
            (int32_t)bd->grad_c2, (int32_t)bd->grad_c3,
            /* box-level opacity, M1.1 increment 3 (appended; read_view mirrors this) */
            (int32_t)bd->opacity,
            /* mix-blend-mode / isolation, M1.1 increment 4 (appended; read_view mirrors) */
            (int32_t)bd->mix_blend, (int32_t)bd->isolation,
            /* transform translate offsets, M1.2 (appended; read_view mirrors this) */
            (int32_t)bd->transform_tx, (int32_t)bd->transform_ty,
            /* transform scale/rotate, M1.2b (appended; read_view mirrors this) */
            (int32_t)bd->transform_sx, (int32_t)bd->transform_sy,
            (int32_t)bd->transform_rotate,
            /* background-image size/repeat, 2026-07-16 (appended; read_view mirrors) */
            (int32_t)bd->bg_size, (int32_t)bd->bg_repeat,
            /* animation-duration, Phase R1 (appended; read_view mirrors this) */
            (int32_t)bd->anim_duration_ms,
            /* filter, Phase R3 */
            (int32_t)bd->filter_blur, (int32_t)bd->filter_grayscale,
            /* background-position, R5a */
            (int32_t)bd->bg_pos_x, (int32_t)bd->bg_pos_y,
            /* radial gradient flag, R5c */
            (int32_t)bd->bg_grad_radial,
            /* gradient stop positions, R5d */
            (int32_t)bd->bg_grad_pos[0], (int32_t)bd->bg_grad_pos[1],
            (int32_t)bd->bg_grad_pos[2], (int32_t)bd->bg_grad_pos[3],
            /* animation iterations/timing, Phase R1b */
            (int32_t)bd->anim_iterations, (int32_t)bd->anim_timing,
            /* Phase R4: animation direction, fill-mode, delay */
            (int32_t)bd->anim_direction, (int32_t)bd->anim_fill_mode,
            (int32_t)bd->anim_delay_ms,
            /* Phase R1c: resolved @keyframes data */
            (int32_t)bd->anim_nkf,
            (int32_t)bd->anim_kf_pct[0], (int32_t)bd->anim_kf_pct[1],
            (int32_t)bd->anim_kf_pct[2], (int32_t)bd->anim_kf_pct[3],
            (int32_t)bd->anim_kf_pct[4], (int32_t)bd->anim_kf_pct[5],
            (int32_t)bd->anim_kf_pct[6], (int32_t)bd->anim_kf_pct[7],
            (int32_t)bd->anim_kf_val[0], (int32_t)bd->anim_kf_val[1],
            (int32_t)bd->anim_kf_val[2], (int32_t)bd->anim_kf_val[3],
            (int32_t)bd->anim_kf_val[4], (int32_t)bd->anim_kf_val[5],
            (int32_t)bd->anim_kf_val[6], (int32_t)bd->anim_kf_val[7],
            /* Phase R1d: transform keyframe values */
            (int32_t)bd->anim_kf_tx[0],  (int32_t)bd->anim_kf_tx[1],
            (int32_t)bd->anim_kf_tx[2],  (int32_t)bd->anim_kf_tx[3],
            (int32_t)bd->anim_kf_tx[4],  (int32_t)bd->anim_kf_tx[5],
            (int32_t)bd->anim_kf_tx[6],  (int32_t)bd->anim_kf_tx[7],
            (int32_t)bd->anim_kf_ty[0],  (int32_t)bd->anim_kf_ty[1],
            (int32_t)bd->anim_kf_ty[2],  (int32_t)bd->anim_kf_ty[3],
            (int32_t)bd->anim_kf_ty[4],  (int32_t)bd->anim_kf_ty[5],
            (int32_t)bd->anim_kf_ty[6],  (int32_t)bd->anim_kf_ty[7],
            (int32_t)bd->anim_kf_sx[0],  (int32_t)bd->anim_kf_sx[1],
            (int32_t)bd->anim_kf_sx[2],  (int32_t)bd->anim_kf_sx[3],
            (int32_t)bd->anim_kf_sx[4],  (int32_t)bd->anim_kf_sx[5],
            (int32_t)bd->anim_kf_sx[6],  (int32_t)bd->anim_kf_sx[7],
            (int32_t)bd->anim_kf_sy[0],  (int32_t)bd->anim_kf_sy[1],
            (int32_t)bd->anim_kf_sy[2],  (int32_t)bd->anim_kf_sy[3],
            (int32_t)bd->anim_kf_sy[4],  (int32_t)bd->anim_kf_sy[5],
            (int32_t)bd->anim_kf_sy[6],  (int32_t)bd->anim_kf_sy[7],
            (int32_t)bd->anim_kf_rot[0], (int32_t)bd->anim_kf_rot[1],
            (int32_t)bd->anim_kf_rot[2], (int32_t)bd->anim_kf_rot[3],
            (int32_t)bd->anim_kf_rot[4], (int32_t)bd->anim_kf_rot[5],
            (int32_t)bd->anim_kf_rot[6], (int32_t)bd->anim_kf_rot[7],
            /* Phase R1e: background/foreground color keyframes */
            (int32_t)bd->anim_kf_bg[0],  (int32_t)bd->anim_kf_bg[1],
            (int32_t)bd->anim_kf_bg[2],  (int32_t)bd->anim_kf_bg[3],
            (int32_t)bd->anim_kf_bg[4],  (int32_t)bd->anim_kf_bg[5],
            (int32_t)bd->anim_kf_bg[6],  (int32_t)bd->anim_kf_bg[7],
            (int32_t)bd->anim_kf_fg[0],  (int32_t)bd->anim_kf_fg[1],
            (int32_t)bd->anim_kf_fg[2],  (int32_t)bd->anim_kf_fg[3],
            (int32_t)bd->anim_kf_fg[4],  (int32_t)bd->anim_kf_fg[5],
            (int32_t)bd->anim_kf_fg[6],  (int32_t)bd->anim_kf_fg[7],
            /* Phase R3b: expanded filter functions */
            (int32_t)bd->filter_brightness, (int32_t)bd->filter_contrast,
            (int32_t)bd->filter_sepia, (int32_t)bd->filter_invert,
            (int32_t)bd->filter_saturate, (int32_t)bd->filter_hue_rotate,
            /* M1.2c: skew + transform-origin (appended; read_view mirrors this) */
            (int32_t)bd->transform_skx, (int32_t)bd->transform_sky,
            (int32_t)bd->transform_ox, (int32_t)bd->transform_oy,
            /* backdrop-filter blur, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->backdrop_blur,
            /* background alpha percent, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->bg_alpha,
            /* filter: drop-shadow, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->filter_drop_dx, (int32_t)bd->filter_drop_dy,
            (int32_t)bd->filter_drop_blur, (int32_t)bd->filter_drop_color,
            /* clip: rect() (P3) + explicit-height flag (Stage 2c), 2026-07-30.
             * These were set by page_view but never crossed the pipe: the read
             * side zero-filled them, and clip 0/0/0/0 (a VALID rect, not the
             * PV_LEN_UNSET sentinel) clipped every positioned box to nothing. */
            (int32_t)bd->clip_top, (int32_t)bd->clip_right,
            (int32_t)bd->clip_bottom, (int32_t)bd->clip_left,
            (int32_t)bd->box_h_set,
            /* css display, 2026-07-30 (appended; read_view mirrors). An
             * inline-level box shrink-wraps instead of filling its line. */
            (int32_t)bd->display,
            /* <length-percentage> halves, 2026-08-12 (appended; read_view
             * mirrors). A percentage cannot be resolved before layout, so it
             * crosses the pipe symbolically beside its px twin. */
            (int32_t)bd->box_l_pct, (int32_t)bd->box_r_pct,
            (int32_t)bd->box_min_w_pct,
            (int32_t)bd->pad_t_pct, (int32_t)bd->pad_r_pct,
            (int32_t)bd->pad_b_pct, (int32_t)bd->pad_l_pct,
            (int32_t)bd->inset_top_pct, (int32_t)bd->inset_right_pct,
            (int32_t)bd->inset_bottom_pct, (int32_t)bd->inset_left_pct,
            /* Multi-column container params, 2026-08-12 (appended; read_view
             * mirrors this). */
            (int32_t)bd->col_count, (int32_t)bd->col_width, (int32_t)bd->col_gap,
            (int32_t)bd->col_fill, (int32_t)bd->col_span,
            (int32_t)bd->col_rule_w, (int32_t)bd->col_rule_style,
            (int32_t)bd->col_rule_color,
            /* border-radius corners + their percentage halves, 2026-08-12
             * (appended; read_view mirrors this). */
            (int32_t)bd->border_radius_tr, (int32_t)bd->border_radius_br,
            (int32_t)bd->border_radius_bl,
            (int32_t)bd->radius_tl_pct, (int32_t)bd->radius_tr_pct,
            (int32_t)bd->radius_br_pct, (int32_t)bd->radius_bl_pct,
            /* translate() percentage halves, 2026-08-12. */
            (int32_t)bd->transform_tx_pct, (int32_t)bd->transform_ty_pct,
            /* line-clamp, 2026-08-12. */
            (int32_t)bd->line_clamp,
            /* The box's OWN vertical margins + the UA identity to fall back on,
             * 2026-08-14 (appended; read_view mirrors this). Without them the
             * painter has no margin to collapse against its neighbour and a
             * text-less decorated block loses its vertical spacing entirely. */
            (int32_t)bd->box_mt, (int32_t)bd->box_mb,
            (int32_t)bd->box_mt_pct, (int32_t)bd->box_mb_pct,
            (int32_t)bd->ua_tag, (int32_t)bd->font_px,
            /* background-position percentage halves + background-size's explicit
             * component pair, 2026-08-16 (appended; read_view mirrors this). */
            (int32_t)bd->bg_pos_x_pct, (int32_t)bd->bg_pos_y_pct,
            (int32_t)bd->bg_size_w, (int32_t)bd->bg_size_h,
            (int32_t)bd->bg_size_w_pct, (int32_t)bd->bg_size_h_pct,
            (int32_t)bd->node_id,
            /* max-width as its own <length-percentage>, tanda 40 (appended). */
            (int32_t)bd->box_mw, (int32_t)bd->box_mw_pct,
            /* explicit min-width (incl. 0), 2026-10-15 (read_view mirrors). */
            (int32_t)bd->box_min_w_set,
            /* the line's text-align for an inline-level box, tanda 43. */
            (int32_t)bd->line_align,
            (int32_t)bd->box_w_intrinsic,
            /* flex-column free-space share (read_view mirrors). */
            (int32_t)bd->col_grow, (int32_t)bd->col_mauto,
            /* box-shadow layer count + layers 2..4 (read_view mirrors). */
            (int32_t)bd->bsh_n,
            (int32_t)bd->bsh_x[0][0], (int32_t)bd->bsh_x[0][1], (int32_t)bd->bsh_x[0][2],
            (int32_t)bd->bsh_x[0][3], (int32_t)bd->bsh_x[0][4], (int32_t)bd->bsh_x[0][5],
            (int32_t)bd->bsh_x[1][0], (int32_t)bd->bsh_x[1][1], (int32_t)bd->bsh_x[1][2],
            (int32_t)bd->bsh_x[1][3], (int32_t)bd->bsh_x[1][4], (int32_t)bd->bsh_x[1][5],
            (int32_t)bd->bsh_x[2][0], (int32_t)bd->bsh_x[2][1], (int32_t)bd->bsh_x[2][2],
            (int32_t)bd->bsh_x[2][3], (int32_t)bd->bsh_x[2][4], (int32_t)bd->bsh_x[2][5],
            /* unresolved height percentage of an absolute box (read_view mirrors). */
            (int32_t)bd->box_h_pct,
            /* radial-gradient geometry, 2026-10-20 */
            (int32_t)bd->bg_rad_size, (int32_t)bd->bg_rad_cx, (int32_t)bd->bg_rad_cy,
            (int32_t)bd->bg_rad_rx, (int32_t)bd->bg_rad_ry,
            (int32_t)bd->canvas_bg,
            /* mask, 2026-10-20 */
            (int32_t)bd->mask_n, (int32_t)bd->mask_comp, (int32_t)bd->mask_clip,
            (int32_t)bd->mask_w[0], (int32_t)bd->mask_w[1], (int32_t)bd->mask_w[2],
            (int32_t)bd->mask_w[3], (int32_t)bd->mask_w[4], (int32_t)bd->mask_w[5],
            (int32_t)bd->mask_ref1,
            /* clip-path: inset() per-mille halves of the clip edges, 2026-10-21 */
            (int32_t)bd->clip_top_pm, (int32_t)bd->clip_right_pm,
            (int32_t)bd->clip_bottom_pm, (int32_t)bd->clip_left_pm,
            /* background-clip padding-box/content-box, 2026-10-24 (appended; read_view mirrors) */
            (int32_t)bd->bg_clip,
            /* mask-image url() layer geometry, tanda 83 (CSS_MG_* order) */
            (int32_t)bd->mask_geo[0], (int32_t)bd->mask_geo[1], (int32_t)bd->mask_geo[2],
            (int32_t)bd->mask_geo[3], (int32_t)bd->mask_geo[4], (int32_t)bd->mask_geo[5],
            (int32_t)bd->mask_geo[6], (int32_t)bd->mask_geo[7], (int32_t)bd->mask_geo[8],
            (int32_t)bd->mask_geo[9],
            /* static position of an inline-level out-of-flow box, tanda 108 */
            (int32_t)bd->oof_inline,
        };
        if (write_full(wfd, f, sizeof f) != 0) return -1;
        /* background-image url() text, 2026-07-16: length-prefixed like the run
         * string fields above (bg_image_url is bounded PV_BG_URL_MAX but travels
         * as a normal string field, not padded raw bytes -- read_view bounds it
         * the same way read_field already bounds every other string here). */
        if (write_field(wfd, bd->bg_image_url) != 0) return -1;
        if (write_field(wfd, bd->bg_image_url2) != 0) return -1;
        if (write_field(wfd, bd->mask_url) != 0) return -1;
        /* R8: ::before/::after generated content text. */
        if (write_field(wfd, bd->content_str) != 0) return -1;
        if (write_field(wfd, bd->content_before_str) != 0) return -1;
        if (write_field(wfd, bd->content_after_str) != 0) return -1;
        /* Phase R4: @keyframes animation name (forward compat, requires the
         * @keyframes engine to be useful). */
        if (write_field(wfd, bd->anim_name) != 0) return -1;
    }

    /* Container table (2026-07-31), after the box tree: [ncont] then per container
     * its fixed-width fields, same order read_view reconstructs them. A run's
     * cont_id indexes this array; parent_id/parent_item make a nested container one
     * item of its parent. Without this the whole nesting feature would be invisible
     * on the far side -- the recurring "a field that does not cross the codec is a
     * dead feature" trap. */
    size_t nc = pv_cont_count(v);
    if (write_full(wfd, &nc, sizeof nc) != 0) return -1;
    for (size_t ci = 0; ci < nc; ++ci) {
        const pv_cont_def *cd = pv_cont_at(v, ci);
        int32_t cf[30 + 3 * PV_GRID_TRACKS];
        size_t k = 0;
        cf[k++] = (int32_t)cd->parent_id;
        cf[k++] = (int32_t)cd->parent_item;
        cf[k++] = (int32_t)cd->display;
        cf[k++] = (int32_t)cd->gap;
        cf[k++] = (int32_t)cd->justify;
        cf[k++] = (int32_t)cd->cols;
        cf[k++] = (int32_t)cd->rows;
        cf[k++] = (int32_t)cd->direction;
        cf[k++] = (int32_t)cd->wrap;
        cf[k++] = (int32_t)cd->row_gap;
        cf[k++] = (int32_t)cd->align_items;
        cf[k++] = (int32_t)cd->align_content;
        cf[k++] = (int32_t)cd->justify_items;
        cf[k++] = (int32_t)cd->grid_flow;
        cf[k++] = (int32_t)cd->box_id;
        cf[k++] = (int32_t)cd->anon_row;
        cf[k++] = (int32_t)cd->is_table;
        cf[k++] = (int32_t)cd->box_own;
        /* item flex props of a nested container (2026-08-01; read_view mirrors). */
        cf[k++] = (int32_t)cd->item_grow;
        cf[k++] = (int32_t)cd->item_shrink;
        cf[k++] = (int32_t)cd->item_basis;
        cf[k++] = (int32_t)cd->item_order;
        cf[k++] = (int32_t)cd->item_align_self;
        cf[k++] = (int32_t)cd->item_mauto;
        cf[k++] = (int32_t)cd->item_col_start;
        cf[k++] = (int32_t)cd->item_col_span;
        cf[k++] = (int32_t)cd->item_row_start;
        cf[k++] = (int32_t)cd->item_row_span;
        cf[k++] = (int32_t)cd->node_id;
        cf[k++] = (int32_t)cd->item_justify_self;
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_w[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->row_h[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_min[gk];
        if (write_full(wfd, cf, sizeof cf) != 0) return -1;
    }
    /* CSS 2.1 §14.2: canvas background + root <html> layout properties. These
     * are pv_view-level fields (not per-run or per-box). Written after the box
     * tree; read_view reads them in the same order. */
    {
        int32_t view_hdr[11] = {
            (int32_t)v->canvas_bg, (int32_t)v->html_max_width,
            (int32_t)v->html_margin_top, (int32_t)v->html_center,
            (int32_t)v->root_m[0], (int32_t)v->root_m[1],
            (int32_t)v->root_m[2], (int32_t)v->root_m[3],
            (int32_t)v->scroll_smooth,
            (int32_t)v->scroll_pad_top, (int32_t)v->scroll_pad_bottom,
        };
        if (write_full(wfd, view_hdr, sizeof view_hdr) != 0) return -1;
    }
    /* Scripted canvas pixels (spec/js_canvas.md 4): count, then per canvas node/w/h + bytes. */
    {
        uint32_t ncanv = (uint32_t)pv_canvas_count(v);
        if (write_full(wfd, &ncanv, sizeof ncanv) != 0) return -1;
        for (uint32_t i = 0; i < ncanv; ++i) {
            const pv_canvas *c = pv_canvas_at(v, i);
            int32_t hdr[3] = { c->node, (int32_t)c->w, (int32_t)c->h };
            if (write_full(wfd, hdr, sizeof hdr) != 0
                || write_full(wfd, c->data, (size_t)c->stride * c->h) != 0) return -1;
        }
    }
    return 0;
}

/* Console section (Freebug): [n:int32] then per entry
 * [level:int32][line:int32][col:int32][flen:size_t][file][elen:size_t][text].
 * n is bounded by FB_MAX_ENTRIES, elen by FB_MAX_ENTRY_BYTES and flen by
 * FB_MAX_FILE_BYTES (the buffer enforces all), so a hostile worker cannot amplify
 * the stream. file is the source name of an error's throw site (developer aid). */
static int write_console(int wfd, const fb_buffer *log) {
    int32_t n = (int32_t)fb_buffer_count(log);
    if (write_full(wfd, &n, sizeof n) != 0) return -1;
    for (int32_t i = 0; i < n; ++i) {
        const fb_entry *e = fb_buffer_at(log, (size_t)i);
        int32_t level = e->level;
        int32_t line  = e->line;
        int32_t col   = e->col;
        size_t  flen  = (e->file != NULL) ? strlen(e->file) : 0;
        size_t  elen  = e->len;
        if (flen > FB_MAX_FILE_BYTES) flen = FB_MAX_FILE_BYTES;
        if (write_full(wfd, &level, sizeof level) != 0
         || write_full(wfd, &line, sizeof line) != 0
         || write_full(wfd, &col, sizeof col) != 0
         || write_full(wfd, &flen, sizeof flen) != 0
         || (flen != 0 && write_full(wfd, e->file, flen) != 0)
         || write_full(wfd, &elen, sizeof elen) != 0
         || (elen != 0 && write_full(wfd, e->text, elen) != 0))
            return -1;
    }
    return 0;
}

/* Response: [ok:int32][title_len][title][text_len][text][view][navreq_len][navreq][nav_replace:int32][console].
 * navreq is the RAW (unresolved) navigation the page's JS requested; the parent gates it
 * with ln_resolve. On any failure the page is reset and ok==0 is reported (no partial state). */
/* Milliseconds of `budget_ms` still left since `start` (CLOCK_MONOTONIC), 0 if spent.
 * Used to share one page-wide JS budget across the inline scripts run individually. */
static uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms) {
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    int64_t elapsed = (int64_t)(now.tv_sec - start->tv_sec) * 1000
                    + (now.tv_nsec - start->tv_nsec) / 1000000;
    if (elapsed < 0) elapsed = 0;
    if ((uint64_t)elapsed >= budget_ms) return 0;
    return budget_ms - (uint64_t)elapsed;
}

/* Content-Type gate for an external script's response (anti type-confusion, fail
 * closed for real content types): accept a missing/empty type -- classic-script
 * behaviour -- or one containing "javascript"/"ecmascript"; refuse anything else,
 * so an HTML error page or a JSON body is never evaluated as script. */
static int ctype_is_javascript(const char *ctype) {
    if (ctype == NULL || ctype[0] == '\0') return 1;
    return strcasestr(ctype, "javascript") != NULL
        || strcasestr(ctype, "ecmascript") != NULL;
}

/* Content-Type gate for an external stylesheet (Hito 27), same shape as the script
 * gate: a missing/empty type is accepted, anything else must mention "css" -- an
 * HTML 404 page or a script body is never parsed as a sheet. */
static int ctype_is_css(const char *ctype) {
    if (ctype == NULL || ctype[0] == '\0') return 1;
    return strcasestr(ctype, "css") != NULL;
}

/* Freebug note about an external subresource (script/stylesheet) that was not
 * used (skipped or refused). The raw hostile src is bounded by the message
 * buffer; freebug caps the entry. */
static void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                              const char *src) {
    char msg[512];
    int m = snprintf(msg, sizeof msg, "external %s %s: %s", kind, why, src);
    if (m < 0) return;
    size_t ml = ((size_t)m < sizeof msg) ? (size_t)m : sizeof msg - 1;
    (void)fb_buffer_push(log, FB_WARN, msg, ml);
}

/* Cap on the accumulated external stylesheet text (same order as page_view's
 * PV_MAX_STYLE_BYTES): a sheet that would overflow it is dropped WHOLE (fail
 * closed, never truncated mid-rule). */
#define TAB_MAX_EXTERN_CSS FC_MAX_AUTHOR_CSS_BYTES

/* Injects PV_VIDEO runs from DOM-index video elements directly into the view,
 * bypassing the Lexbor tree walk which may miss them due to jQuery corruption
 * of sibling/child pointers. Scans cs->idx for <video> elements with non-empty
 * src, connected to the document, and appends the first one found via pv_append_video. Skips if the view
 * already contains a PV_VIDEO run (avoids duplicates on repeated injection).
 * Call after every pv_build_styled so video survives both the initial load and
 * timer ticks. */
static void inject_video_into_view(child_state *cs, pv_view **vp) {
    if (cs == NULL || cs->idx == NULL || vp == NULL || *vp == NULL) return;
    /* Skip if the view already has a video run (already injected). */
    size_t nviews = pv_count(*vp);
    for (size_t i = 0; i < nviews; i++) {
        const pv_run *r = pv_at(*vp, i);
        if (r != NULL && r->kind == PV_VIDEO) return;
    }
    if (dom_get_by_tag(cs->idx, "video", NULL, 0) == 0) return;
    size_t nvids = dom_get_by_tag(cs->idx, "video", NULL, 0);
    dom_node_id *vids = (dom_node_id *)calloc(nvids, sizeof(dom_node_id));
    if (vids == NULL) return;
    size_t filled = dom_get_by_tag(cs->idx, "video", vids, nvids);
    for (size_t i = 0; i < filled; i++) {
        size_t sl = 0;
        /* A media element outside the document has no box (script-made, never inserted). */
        if (!dom_is_connected(cs->idx, vids[i])) continue;
        const char *src = dom_get_attribute(cs->idx, vids[i], "src", &sl);
        if (src != NULL && sl > 0) {
            pv_append_video(*vp, 0, 1, NULL, src, NULL, -1, -1);
            break;
        }
    }
    free(vids);
}

/* A data: script/module (spec/data_url.md 2b): decoded locally -- it opens no
 * network, so it runs for any JS page -- and only when its type is JavaScript.
 * Returns the owned source (length in *len) or NULL. */
static char *data_script(const char *url, size_t *len) {
    char mime[128];
    uint8_t *bytes = NULL;
    size_t n = 0;
    *len = 0;
    if (du_decode(url, mime, sizeof mime, &bytes, &n) != DU_OK) return NULL;
    if (!ctype_is_javascript(mime)) { free(bytes); return NULL; }
    *len = n;
    return (char *)bytes;
}

/* --- ES module host (plan B6, spec/js_sandbox.md 7b) --- */

/* Resolves a module specifier against the importing module's URL. Relative
 * ("./", "../", "/") and absolute specifiers resolve like any subresource URL (https,
 * or a local file confined to its document's directory); a bare specifier needs an
 * import map, which is not supported: it fails (TypeError in the page). */
/* Plain URL resolution of ref against base (https, or a local file confined to its
 * document's directory): the resolver both the module loader and the import map use. */
static int tab_url_resolve(void *ctx, const char *base, const char *ref,
                           char *out, size_t outsz) {
    (void)ctx;
    if (base == NULL || ref == NULL) return -1;
    if (url_is_https(base)) return url_resolve_https(base, ref, out, outsz) == URL_OK ? 0 : -1;
    if (url_is_file(base)) return url_resolve_file(base, ref, out, outsz) == URL_OK ? 0 : -1;
    return -1;
}

static int tab_mod_resolve(void *host, const char *base, const char *spec,
                           char *out, size_t outsz) {
    child_state *cs = (child_state *)host;
    if (base == NULL || spec == NULL) return -1;
    /* A classic script's "base" is its display name ("inline #1", a file), not a URL: its base
     * URL is the document's (HTML 8.1.3.8), so a dynamic import() resolves against the page. A
     * base that IS a URL (a module, a data: URL) is left alone. */
    if (!url_has_scheme(base) && cs != NULL && cs->page_url != NULL) base = cs->page_url;
    /* A data: importer has no hierarchical base (RFC 2397): relative specifiers cannot join
     * against it, but an absolute one needs no base -- the document stands in for it. */
    if (du_is_data_url(base) && url_has_scheme(spec) && cs != NULL && cs->page_url != NULL)
        base = cs->page_url;
    if (du_is_data_url(spec)) {                    /* a data: module is its own URL */
        size_t n = strlen(spec);
        if (n >= outsz) return -1;
        memcpy(out, spec, n + 1);
        return 0;
    }
    /* The page's import map maps bare specifiers (spec/import_map.md); without one a
     * bare specifier fails, as in any browser. */
    if (cs != NULL && cs->imap != NULL)
        return im_resolve(cs->imap, base, spec, tab_url_resolve, NULL, out, outsz);
    int rel = (spec[0] == '/' || strncmp(spec, "./", 2) == 0 || strncmp(spec, "../", 3) == 0);
    if (!rel && !url_has_scheme(spec)) return -1;
    return tab_url_resolve(NULL, base, spec, out, outsz);
}

/* Loads a module's source through the trusted parent (TAG_SUBREQ: the full network
 * policy applies), only inside a TRUSTED load's network window, and only when it is
 * served as JavaScript. Anything else fails the import, never the page. */
static char *tab_mod_fetch(void *host, const char *url, size_t *len) {
    child_state *cs = (child_state *)host;
    *len = 0;
    if (du_is_data_url(url)) return data_script(url, len);   /* no network involved */
    if (!cs->last_net || !cs->net_active) return NULL;
    int st = 0;
    char *body = NULL, *ctype = NULL;
    size_t blen = 0;
    int fr = child_fetch(cs, "GET", url, NULL, 0, NULL, &st, &body, &blen, &ctype, NULL);
    if (fr != 0 || st < 200 || st >= 300 || !ctype_is_javascript(ctype)) {
        log_external_skip(&cs->log, "module", fr != 0 ? "blocked or failed" : "refused", url);
        free(body);
        free(ctype);
        return NULL;
    }
    free(ctype);
    *len = blen;
    return body;
}

/* Writes the history block of a response: [len][ops "K url\n"...][go:int32]
 * (spec/js_dom.md 7e). Empty when JS is absent. */
static int write_history(int wfd, child_state *cs) {
    int go = 0;
    char *ops = (cs->js != NULL) ? jd_take_history(cs->js, &go) : NULL;
    size_t n = (ops != NULL) ? strlen(ops) : 0;
    if (n > TAB_MAX_HIST_BYTES) n = 0;      /* cannot happen (bounded ops): fail closed */
    int32_t g = (int32_t)go;
    int rc = (write_full(wfd, &n, sizeof n) == 0
           && (n == 0 || write_full(wfd, ops, n) == 0)
           && write_full(wfd, &g, sizeof g) == 0) ? 0 : -1;
    free(ops);
    return rc;
}

/* The target's computed scroll-margin-top/bottom in px (spec/scroll_req.md 3), 0 when the
 * cascade cannot answer (fail-safe: no margin is the CSS initial value). */
static void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom) {
    *top = 0.0;
    *bottom = 0.0;
    css_style st;
    double font_px = 0.0;
    int inherited = -1;
    if (child_computed_style(cs, h, &st, &font_px, &inherited) != 0) return;
    if (st.scroll_margin_top != CSS_LEN_UNSET && st.scroll_margin_top != CSS_LEN_AUTO)
        *top = (double)st.scroll_margin_top;
    if (st.scroll_margin_bottom != CSS_LEN_UNSET && st.scroll_margin_bottom != CSS_LEN_AUTO)
        *bottom = (double)st.scroll_margin_bottom;
}

/* The page's pending scroll request (spec/scroll_req.md): [SRQ_WIRE_N x int32] then, for
 * SRQ_ELEMENT, the target's anc_collect handles. The JS values are page data: anything out
 * of range is dropped here, and the parent re-checks the record anyway (srq_decode). */
static int write_scroll(int wfd, child_state *cs) {
    double q[JD_SCROLL_N];
    srq_req r;
    memset(&r, 0, sizeof r);
    int32_t *hv = NULL;
    if (cs->js != NULL && jd_take_scroll(cs->js, q) && isfinite(q[0])) {
        int kind = (int)q[0];
        int beh = (isfinite(q[2]) && q[2] >= SRQ_AUTO && q[2] <= SRQ_SMOOTH) ? (int)q[2] : SRQ_AUTO;
        int blk = (isfinite(q[3]) && q[3] >= SRQ_START && q[3] <= SRQ_NEAREST) ? (int)q[3] : SRQ_START;
        if ((kind == SRQ_TO || kind == SRQ_BY) && !isnan(q[1])) {
            r.kind = kind;
            r.behavior = beh;
            r.y = q[1];
        } else if (kind == SRQ_ELEMENT && cs->idx != NULL && isfinite(q[4])
                   && q[4] > 0.0 && q[4] <= (double)INT32_MAX) {
            dom_node_id target = (dom_node_id)q[4];
            _Static_assert(sizeof(dom_node_id) == sizeof(int32_t), "handles travel as int32");
            hv = (int32_t *)calloc(ANC_MAX_HANDLES, sizeof *hv);
            size_t n = 0, nsub = 0;
            if (hv != NULL && dom_is_connected(cs->idx, target))
                n = anc_collect(cs->idx, target, (dom_node_id *)hv, ANC_MAX_HANDLES, &nsub);
            if (n > 0) {
                r.kind = SRQ_ELEMENT;
                r.behavior = beh;
                r.block = blk;
                r.n = n;
                r.nsub = nsub;
                child_scroll_margins(cs, target, &r.margin_top, &r.margin_bottom);
            }
        }
    }
    int32_t rec[SRQ_WIRE_N];
    srq_encode(&r, rec);
    int rc = (write_full(wfd, rec, sizeof rec) == 0
              && (r.n == 0 || write_full(wfd, hv, r.n * sizeof *hv) == 0)) ? 0 : -1;
    free(hv);
    return rc;
}

/* A growable CSS text bounded by TAB_MAX_EXTERN_CSS (a protocol-level cap, so a
 * realloc'd buffer is enough). put fails WHOLE when the text would not fit. */
typedef struct css_text {
    char  *p;
    size_t n;
    size_t cap;                 /* bytes allocated at p (grows geometrically) */
} css_text;

static int css_text_put(css_text *t, const char *s, size_t n) {
    if (n == 0) return 0;
    if (n > TAB_MAX_EXTERN_CSS || t->n > TAB_MAX_EXTERN_CSS - n) return -1;
    if (t->n + n + 1 > t->cap) {
        size_t want = (t->cap < 4096) ? 4096 : t->cap * 2;
        if (want < t->n + n + 1) want = t->n + n + 1;
        char *g = (char *)realloc(t->p, want);
        if (g == NULL) return -1;
        t->p = g;
        t->cap = want;
    }
    memcpy(t->p + t->n, s, n);
    t->n += n;
    t->p[t->n] = '\0';
    return 0;
}

static int css_text_emit(void *ctx, const char *s, size_t n) {
    return css_text_put((css_text *)ctx, s, n);
}

/* GETs one stylesheet through the trusted parent (TAG_SUBREQ: the full network
 * policy applies) and accepts it only as a 2xx CSS body. Returns the owned body or
 * NULL (logged). */
static char *child_get_sheet(child_state *cs, const char *kind, const char *url, size_t *len) {
    int st = 0;
    char *body = NULL, *ctype = NULL;
    size_t blen = 0;
    *len = 0;
    int fr = child_fetch(cs, "GET", url, NULL, 0, NULL, &st, &body, &blen, &ctype, NULL);
    if (fr != 0 || st < 200 || st >= 300 || !ctype_is_css(ctype)) {
        char why[96];
        int why_r;
        if (fr != 0)
            why_r = snprintf(why, sizeof why, "blocked or failed");
        else
            why_r = snprintf(why, sizeof why, "refused (status %d, type %s)",
                             st, (ctype != NULL && ctype[0] != '\0') ? ctype : "none");
        if (why_r < 0 || (size_t)why_r >= sizeof why) why[sizeof why - 1] = '\0';
        log_external_skip(&cs->log, kind, why, url);
        free(body);
        free(ctype);
        return NULL;
    }
    free(ctype);
    *len = blen;
    return body;
}

/* Replaces t with "<open>t\n<close>" for cond's layer/supports/media wrapper.
 * A stray '}' or an open comment would close the wrapper early and leak rules
 * past their gate: strays are repaired first, an unterminated comment or string fails.
 * Returns 0, or -1. */
static int css_text_wrap(css_text *t, const ci_import *cond) {
    char open[3 * CI_COND_MAX + 64], close[8];
    if (ci_wrap(cond, open, sizeof open, close, sizeof close) != 0) return -1;
    if (open[0] == '\0') return 0;
    /* An author's stray '}' or unclosed block is repaired the way the parser recovers
     * (ci_repair_braces), never allowed to close the wrapper; only an unterminated
     * comment or string still drops the sheet. */
    size_t missing = 0;
    if (t->p != NULL && ci_repair_braces(t->p, t->n, &missing) != 0) return -1;
    for (; missing > 0; --missing)
        if (css_text_put(t, "}", 1) != 0) return -1;
    if (!ci_balanced(t->p != NULL ? t->p : "", t->n)) return -1;
    css_text w = { NULL, 0, 0 };
    if (css_text_put(&w, open, strlen(open)) != 0 || css_text_put(&w, t->p, t->n) != 0
        || css_text_put(&w, "\n", 1) != 0 || css_text_put(&w, close, strlen(close)) != 0) {
        free(w.p);
        return -1;
    }
    free(t->p);
    *t = w;
    return 0;
}

/* Writes into out the sheet's @import tree (spec/css_import.md) -- each imported
 * sheet fetched like a <link>, expanded recursively and wrapped in its
 * layer/supports/media condition -- followed by the sheet's own text when
 * with_body. base is the sheet's URL (imports resolve against it). *left bounds the
 * imports followed per load. Returns 0, or -1 when out would overflow (the caller
 * drops the sheet whole). */
static int sheet_expand(child_state *cs, const char *base, const char *body, size_t blen,
                        int depth, int with_body, int *left, css_text *out) {
    ci_import *ims = (blen > 0) ? (ci_import *)calloc(CI_MAX_PER_SHEET, sizeof *ims) : NULL;
    size_t n = (ims != NULL) ? ci_scan(body, blen, ims, CI_MAX_PER_SHEET) : 0;
    int rc = 0;
    for (size_t i = 0; i < n && rc == 0; i++) {
        char url[CI_URL_MAX];
        if (*left <= 0 || depth >= CI_MAX_DEPTH) {
            log_external_skip(&cs->log, "@import", "dropped (import bound)", ims[i].url);
            continue;
        }
        --*left;
        const char *target = ims[i].url;
        if (base != NULL && tab_url_resolve(NULL, base, ims[i].url, url, sizeof url) == 0)
            target = url;
        size_t clen = 0;
        char *cbody = child_get_sheet(cs, "@import", target, &clen);
        if (cbody == NULL) continue;
        css_text sub = { NULL, 0, 0 };
        if (sheet_expand(cs, target, cbody, clen, depth + 1, 1, left, &sub) != 0
            || css_text_wrap(&sub, &ims[i]) != 0) {
            log_external_skip(&cs->log, "@import", "dropped (unbalanced or over budget)", target);
        } else {
            size_t mark = out->n;
            if (css_text_put(out, sub.p, sub.n) != 0 || css_text_put(out, "\n", 1) != 0) {
                out->n = mark;                          /* never a half-written wrapper */
                if (out->p != NULL) out->p[mark] = '\0';
                log_external_skip(&cs->log, "@import", "dropped (over budget)", target);
            }
        }
        free(sub.p);
        free(cbody);
    }
    free(ims);
    /* A relative url() names a file next to the SHEET (CSS Values 4 4.5.1); the
     * sheets are joined into one text and the image gate only knows the page, so
     * the references are made absolute here, against this sheet's own URL. */
    if (with_body) {
        int put = (base != NULL)
            ? ci_rebase_urls(body, blen, base, tab_url_resolve, NULL, css_text_emit, out)
            : css_text_put(out, body, blen);
        if (put != 0) rc = -1;
    }
    return rc;
}

/* Appends one expanded sheet to cs->extern_css, newline-terminated, or drops it
 * whole (fail closed, never truncated mid-rule). */
static void extern_css_append(child_state *cs, const css_text *t, const char *src) {
    if (t->n == 0) return;
    if (t->n > TAB_MAX_EXTERN_CSS || cs->extern_css_len > TAB_MAX_EXTERN_CSS - t->n - 1) {
        log_external_skip(&cs->log, "stylesheet", "dropped (over budget)", src);
        return;
    }
    char *grown = (char *)realloc(cs->extern_css, cs->extern_css_len + t->n + 2);
    if (grown == NULL) return;
    cs->extern_css = grown;
    memcpy(cs->extern_css + cs->extern_css_len, t->p, t->n);
    cs->extern_css_len += t->n;
    cs->extern_css[cs->extern_css_len++] = '\n';
    cs->extern_css[cs->extern_css_len] = '\0';
}

/* Fetches the page's <link rel=stylesheet> sheets through the trusted parent
 * (TAG_SUBREQ; the confined worker never touches a socket) and accumulates the
 * accepted bodies into cs->extern_css, newline-separated, in document order, each
 * preceded by its @import tree; then the @import trees of the inline <style>
 * sheets (their own text is read from the DOM by page_view). Every failure is
 * fail-open for the PAGE (the sheet is skipped with a Freebug warn and the load
 * continues) and fail-closed for the SHEET (status non-2xx, non-CSS Content-Type
 * or over-budget bodies are never parsed). Caller opens the net window
 * (cs->net_active). */
static void child_fetch_stylesheets(child_state *cs) {
    size_t nlinks = 0;
    int left = CI_MAX_PER_PAGE;
    hp_stylesheet *links = hp_extract_stylesheets(cs->doc, &nlinks);
    for (size_t i = 0; i < nlinks; i++) {
        const char *raw = links[i].href;
        /* <link media> is a media query list: wrapped like an @import so the
         * parser's own gate decides with the render width (spec/css_import.md). */
        ci_import cond;
        memset(&cond, 0, sizeof cond);
        int lm = ci_link_media(links[i].media,
                               links[i].media != NULL ? strlen(links[i].media) : 0,
                               cond.media, sizeof cond.media);
        if (lm == CI_LM_SKIP) {
            log_external_skip(&cs->log, "stylesheet", "dropped (media not wrappable)", raw);
            continue;
        }
        char abs[CI_URL_MAX];
        const char *base = raw;
        if (cs->page_url != NULL
            && tab_url_resolve(NULL, cs->page_url, raw, abs, sizeof abs) == 0)
            base = abs;
        size_t blen = 0;
        char *body = child_get_sheet(cs, "stylesheet", base, &blen);
        if (body == NULL) continue;
        css_text t = { NULL, 0, 0 };
        if (blen > 0 && sheet_expand(cs, base, body, blen, 0, 1, &left, &t) == 0
            && (lm != CI_LM_WRAP || css_text_wrap(&t, &cond) == 0))
            extern_css_append(cs, &t, raw);
        else if (blen > 0)
            log_external_skip(&cs->log, "stylesheet", "dropped (over budget or unbalanced)", raw);
        free(t.p);
        free(body);
    }
    hp_free_stylesheets(links, nlinks);

    size_t nst = (cs->idx != NULL) ? dom_get_by_tag(cs->idx, "style", NULL, 0) : 0;
    dom_node_id *st = (nst > 0) ? (dom_node_id *)calloc(nst, sizeof *st) : NULL;
    if (st != NULL) nst = dom_get_by_tag(cs->idx, "style", st, nst); else nst = 0;
    for (size_t i = 0; i < nst && left > 0; i++) {
        size_t tl = 0;
        const char *txt = dom_text_content(cs->idx, st[i], &tl);
        if (txt == NULL || tl == 0) continue;
        css_text t = { NULL, 0, 0 };
        if (sheet_expand(cs, cs->page_url, txt, tl, 0, 0, &left, &t) == 0)
            extern_css_append(cs, &t, "inline <style> @import");
        free(t.p);
    }
    free(st);
}

static int32_t child_next_timer_ms(child_state *cs);

/*
 * The pre-script view, rebuilt on demand. It used to be built eagerly before every script run
 * (a full second cascade, ~55 ms on Wikipedia and far more on a design-system page) only to be
 * thrown away unless the scripts shrank the DOM. It is now rebuilt from the page SOURCE, after
 * the fact, and only when the DOM lost elements: a fresh parse plus the same native video
 * extraction is exactly the pre-script tree, and node ids are document-order so the view agrees
 * with the live index. Returns NULL on any failure (the caller keeps the post-script view).
 */
static pv_view *child_prescript_view(child_state *cs, const char *html, size_t len,
                                     const char *page_url, int run_js, int reader,
                                     int prefers_dark) {
    hp_config cfg = hp_config_default();
    cfg.strip_scripts = run_js ? 0 : 1;
    cfg.scripting = run_js ? 1 : 0;
    hp_document *doc = NULL;
    if (hp_parse(html, len, &cfg, &doc) != HP_OK) return NULL;
    dom_index *idx = NULL;
    if (dom_build(doc, &idx) != DOM_OK) { hp_document_free(doc); return NULL; }
    size_t nscripts = 0;
    hp_script *scripts = hp_extract_script_list(doc, &nscripts);
    if (nscripts > 0) {
        const char **texts = (const char **)calloc(nscripts, sizeof(char *));
        size_t *lens = (size_t *)calloc(nscripts, sizeof(size_t));
        if (texts != NULL && lens != NULL) {
            for (size_t i = 0; i < nscripts; i++) { texts[i] = scripts[i].text; lens[i] = scripts[i].len; }
            (void)jd_video_from_scripts(idx, texts, lens, nscripts, page_url);
        }
        free(texts);
        free(lens);
    }
    hp_free_scripts(scripts, nscripts);
    pv_view *view = NULL;
    if (pv_build_cq(doc, run_js, reader, prefers_dark, cs->extern_css, cs->extern_css_len,
                        cs->last_viewport_w, child_sheets(cs), child_cq(cs), &view) != PV_OK) view = NULL;
    dom_free(idx);
    hp_document_free(doc);
    return view;
}

/* TAG_PREVIEW: what the page looks like before its scripts, when running them may take long. */
static void child_send_preview(int wfd, child_state *cs, const hp_script *scripts, size_t n) {
    size_t bytes = 0;
    int slow = 0;
    for (size_t i = 0; i < n && !slow; ++i) {
        bytes += scripts[i].len;
        slow = scripts[i].src != NULL || bytes >= FC_PREVIEW_SCRIPT_BYTES;
    }
    if (!cs->preview || !slow) return;
    pv_view *v = NULL;
    if (pv_build_live(cs->doc, cs->last_run_js, cs->last_reader, cs->last_prefers_dark,
                      cs->extern_css, cs->extern_css_len, cs->last_viewport_w, child_sheets(cs),
                      child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &v) != PV_OK) return;
    size_t tl = 0;
    char *title = hp_get_title(cs->doc, &tl);
    if (title == NULL) tl = 0;
    uint8_t tag = TAG_PREVIEW;
    (void)(write_full(wfd, &tag, 1) == 0 && write_full(wfd, &tl, sizeof tl) == 0
           && (tl == 0 || write_full(wfd, title, tl) == 0) && write_view(wfd, v) == 0);
    hp_free(title);
    pv_free(v);
}

static void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                              int run_js, int net, int reader, int prefers_dark,
                              int css, int viewport_w, const char *page_url,
                              const char *cookies, const char *storage, size_t storage_len) {
    double ph0 = prof_now_ms(), ph = ph0;
    cs->last_run_js = run_js;
    cs->last_net = net;
    cs->last_reader = reader;
    cs->last_prefers_dark = prefers_dark;
    cs->last_viewport_w = viewport_w;

    char  *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    char navbuf[LN_MAX_TARGET];
    navbuf[0] = '\0';
    int32_t nav_replace = 0;
    int ok = (child_load(cs, html, len, run_js, net, page_url) == 0);
    prof_lap("child-load", &ph);
    free(cs->page_url);
    cs->page_url = (page_url != NULL && page_url[0] != '\0') ? strdup(page_url) : NULL;
    if (ok && run_js) js_set_module_host(cs->js, tab_mod_resolve, tab_mod_fetch, cs);
    /* Enable + seed document.cookie ONLY for a trusted host (net => allow.conf AND
     * js.conf). Untrusted stays a no-op jar (Zero Knowledge). The cookie bytes are a
     * JS string value, never interpolated into source. */
    if (ok && net && cookies != NULL)       /* an empty seed still ENABLES the jar */
        (void)jd_set_cookies(cs->js, cookies);
    /* In-memory localStorage (spec/web_storage.md): trusted host only, seeded from
     * the parent's store for this origin before any script runs. */
    if (ok && net && run_js) (void)jt_enable_storage(cs->js, storage, storage_len);
    if (ok && css) {
        /* External stylesheets (Hito 27) come before the scripts, as a browser
         * fetches them. Independent of run_js: author CSS needs no JS. The parent
         * gates each frame on ITS OWN css grant (GET only), so this window adds
         * nothing a compromised worker could not already request. */
        cs->net_active = 1;
        child_fetch_stylesheets(cs);
        cs->net_active = 0;
        prof_lap("stylesheets", &ph);
    }
    /* Extract inline scripts BEFORE the preserve_view snapshot, so the native
     * video data scanner can read their text and create <iframe> elements in the
     * Lexbor tree while it is still uncorrupted by jQuery's DOM support tests.
     * The iframes are captured by the preserve_view snapshot, survive the jQuery
     * corruption fallback, and are later fetched by jd_process_iframes(). */
    size_t nscripts = 0;
    hp_script *scripts = NULL;
    if (ok) {
        scripts = hp_extract_script_list(cs->doc, &nscripts);
        prof_lap("script-list", &ph);
        /* Native (non-JS) extraction of video data from inline scripts: scan for
         * `video[N]='<iframe src=...>'` or `video_data='<iframe src=...>'` and
         * create <iframe> elements in the DOM. This runs BEFORE JS execution, so
         * the iframes are already in the Lexbor tree when the preserve_view
         * snapshot is taken. The JS shim (jd_inject_video_shim) remains as a
         * fallback for pages whose video data is populated by executed scripts. */
        if (nscripts > 0 && cs->idx != NULL) {
            const char **texts = (const char **)calloc(nscripts, sizeof(char *));
            size_t *lens = (size_t *)calloc(nscripts, sizeof(size_t));
            if (texts != NULL && lens != NULL) {
                for (size_t i = 0; i < nscripts; i++) {
                    texts[i] = scripts[i].text;
                    lens[i] = scripts[i].len;
                }
                (void)jd_video_from_scripts(cs->idx, texts, lens, nscripts, page_url);
            }
            free(texts);
            free(lens);
        }
    }
    /* Pre-script DOM snapshot: build the view BEFORE scripts run, for a
     * fallback when the post-script view is smaller (jQuery's DOM support
     * tests can corrupt Lexbor's sibling pointers). The snapshot wins when
     * it has more blocks -- and now includes the <iframe> elements created
     * by the native video extractor above, so video blocks survive the
     * fallback. */
    prof_lap(run_js ? "video-scan[js]" : "video-scan[nojs]", &ph);
    /* Only scripts can corrupt the DOM, so the fallback exists only when some will run. It is NOT
     * built here: the element count is the cheap tripwire (a sibling-pointer corruption or a
     * removal makes the traversal see fewer elements), and the view is rebuilt from the source
     * only if the count dropped (child_prescript_view). */
    size_t pre_elems = (ok && run_js && nscripts > 0) ? hp_element_count(cs->doc) : 0;
    if (ok && run_js) {
        /* window.open exists only for a trusted host (plan B4c); installed before the
         * scripts so feature detection sees it. */
        if (net) { if (viewport_w > 0) (void)jt_viewport_hint(cs->js, viewport_w);
                     (void)jt_enable_open(cs->js); prof_lap("en-open", &ph);
                     (void)jt_enable_ws(cs->js); prof_lap("en-ws", &ph);
                     (void)jt_enable_frames(cs->js, cs->frame_id);
                     if (cs->frame_names[0] != '\0')
                         (void)jt_ws_event(cs->js, 0, JT_WSE_FRAME_MSG, 0, cs->frame_names, strlen(cs->frame_names));
                     prof_lap("en-frames", &ph);
                     (void)jt_enable_windows(cs->js, cs->frame_id == 0 && cs->has_opener);
                     (void)jw_install(cs->js); prof_lap("en-wasm", &ph);
                     (void)jt_enable_worker(cs->js); prof_lap("en-worker", &ph);
                     (void)jt_enable_observers(cs->js); prof_lap("en-observers", &ph);
                     (void)jd_set_computed(cs->js, child_computed, cs); }
        /* Last install step, before any page script: the host surface describes itself as a
         * native browser does (spec/js_native.md). Best effort -- an unsealed page still runs. */
        (void)jc_install(cs->js, net);   /* 2D canvas; script images on a trusted page */
        if (net) (void)jm_install(cs->js, child_media_frames, cs);   /* <video>/<audio> that load (spec/media_probe.md) */
        prof_lap("en-canvas", &ph);
        (void)jn_seal(cs->js);
        prof_lap("js-seal", &ph);
        child_send_preview(wfd, cs, scripts, nscripts);
        prof_lap("preview", &ph);
        /* Open the network window: XHR/fetch (if installed) may now reach the parent.
         * Closed again before deriving the view so a later REPL eval cannot use it. */
        cs->net_active = 1;
        /* Execute the page's inline scripts in the sandboxed context, THEN derive
         * the view, so DOM mutations (document.title / textContent) are reflected.
         * Each <script> is run as its own program, exactly as a browser does: an
         * uncaught error in one is surfaced to the Freebug console but does NOT abort
         * the others (concatenating them would let the first failure kill them all --
         * the root cause of "loads nothing" on script-heavy pages). A single page-wide
         * wall-clock budget is shared across every script and the synthetic load/timer
         * pump, so isolating scripts never multiplies the cap. The DOM bridge is
         * read-mostly (safe mutators), so a script cannot corrupt the tree. */
        /* scripts/nscripts extracted above; reuse the same arrays */
        /* Trusted hosts (allow.conf AND js.conf) get a larger JS budget: they
         * load heavier libraries (jQuery, Bootstrap, etc.) that need more time.
         * Untrusted hosts get the default budget (1s) to limit abuse. */
        prof_lap("js-enable", &ph);
        uint64_t total_budget = net ? FC_TRUSTED_JS_BUDGET_MS : JS_DEFAULT_TIME_BUDGET;
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        /* R7: three-pass execution — sync first, async second, deferred last.
         * Each pass shares the same page-wide budget. When both async and defer
         * are present, async wins per HTML spec (handled during extraction). */
        /* The first <script type=importmap> governs every module specifier of the page
         * (spec/import_map.md); it is data, never executed. */
        for (size_t i = 0; i < nscripts && cs->imap == NULL; i++)
            if (scripts[i].importmap && scripts[i].text != NULL && cs->page_url != NULL)
                cs->imap = im_parse(scripts[i].text, scripts[i].len, cs->page_url,
                                    tab_url_resolve, NULL);
        /* FREEDOM_JS_PRELUDE=file.js (read before the worker confined itself, see child main): a
         * debugging prelude evaluated before any page script, so a real site can be instrumented
         * (wrap fetch, trace events) without a local copy that would change its origin. */
        if (cs->prelude_len > 0) {
            js_result pr;
            memset(&pr, 0, sizeof pr);
            (void)js_eval_named(cs->js, cs->prelude, cs->prelude_len, "<prelude>", &pr);
            js_result_free(&pr);
        }
        for (int pass = 0; pass < 3; ++pass) {
        for (size_t i = 0; i < nscripts; i++) {
            if (pass == 0 && (scripts[i].defer || scripts[i].async)) continue; /* first pass: sync only */
            if (pass == 1 && !scripts[i].async) continue;  /* second pass: async only */
            if (pass == 2 && !scripts[i].defer) continue;   /* third pass: deferred only */
            uint64_t rem = budget_remaining_ms(&t0, total_budget);
            if (rem == 0) break; /* page JS budget spent; stop running scripts */
            js_set_time_budget(cs->js, rem);
            const char *code = scripts[i].text;
            size_t code_len  = scripts[i].len;
            char  *ext_body  = NULL;
            /* Module policy by trust (plan B6): a host that can load modules (net)
             * skips the nomodule fallbacks, as a module-capable browser does; one that
             * cannot skips EXTERNAL modules and runs the author's nomodule fallback. */
            if (scripts[i].importmap) continue;          /* data, parsed above */
            if (scripts[i].nomodule && net) continue;
            int is_data = (scripts[i].src != NULL && du_is_data_url(scripts[i].src));
            if (scripts[i].module && scripts[i].src != NULL && !net && !is_data) {
                log_external_skip(&cs->log, "module",
                    "skipped (host not granted network)", scripts[i].src);
                continue;
            }
            /* Name each script so an uncaught error in it reports a meaningful
             * "file": inline ones by document position, external ones by src. A
             * module is named by its absolute URL: that is its import.meta.url and
             * the base its own imports resolve against. */
            char sname[URL_MAX_LEN];
            if (scripts[i].module) {
                if (scripts[i].src != NULL) {
                    /* A script's src is a URL (relative paths included), never a module
                     * specifier: "main.mjs" is fine and the import map does not apply. */
                    int named;
                    if (is_data) {
                        /* The body comes from the attribute itself: a data: module may be
                         * longer than any URL buffer (reddit ships one > 8 KiB). Its name is
                         * the URL when it fits, else a per-script synthetic data: name. */
                        int r = snprintf(sname, sizeof sname, "%s", scripts[i].src);
                        if (r < 0 || (size_t)r >= sizeof sname)
                            snprintf(sname, sizeof sname, "data:text/javascript,/*module-%zu*/", i);
                        ext_body = data_script(scripts[i].src, &code_len);
                        named = 1;
                    } else {
                        named = cs->page_url != NULL
                             && tab_url_resolve(NULL, cs->page_url, scripts[i].src, sname, sizeof sname) == 0;
                        if (named) ext_body = tab_mod_fetch(cs, sname, &code_len);
                    }
                    if (!named || ext_body == NULL) {
                        log_external_skip(&cs->log, "module", "unresolvable or refused",
                                          scripts[i].src);
                        continue;
                    }
                    code = ext_body;
                } else {
                    int sn_r = snprintf(sname, sizeof sname, "%s",
                                        cs->page_url != NULL ? cs->page_url : "inline module");
                    if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
                }
            } else if (scripts[i].src != NULL) {
                /* External <script src> (Hito 24 EXT): runs ONLY for a doubly-trusted
                 * host (allow.conf AND js.conf => net). The confined worker has no
                 * socket; the bytes come from the TRUSTED parent via the same
                 * TAG_SUBREQ channel as XHR, under the full network policy. Every
                 * failure below is fail-closed: the script simply does not run and
                 * the load continues. */
                if (is_data) {
                    ext_body = data_script(scripts[i].src, &code_len);
                    if (ext_body == NULL) {
                        log_external_skip(&cs->log, "script", "data: URL not JavaScript or malformed",
                                          "data:");
                        continue;
                    }
                    code = ext_body;
                    int sn_r = snprintf(sname, sizeof sname, "inline data: #%zu", i + 1);
                    if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
                    goto run_script;
                }
                if (!net) {
                    log_external_skip(&cs->log, "script",
                        "skipped (host not granted network)", scripts[i].src);
                    continue;
                }
                /* <script async src>: never blocks the scripts after it (HTML 4.12.1). It goes
                 * through the dynamic-script loader -- the same gated deferred fetch as XHR --
                 * and runs when it lands, before `load` if it lands within the plazo. */
                if (pass == 1 && cs->net_active && child_start_parser_async(cs, scripts[i].src) == 0)
                    continue;
                int st = 0;
                size_t blen = 0;
                char *ctype = NULL;
                int fr = child_fetch(cs, "GET", scripts[i].src, NULL, 0, NULL,
                                     &st, &ext_body, &blen, &ctype, NULL);
                if (fr != 0 || st < 200 || st >= 300 || !ctype_is_javascript(ctype)) {
                    char why[96];
                    int why_r;
                    if (fr != 0)
                        why_r = snprintf(why, sizeof why, "blocked or failed");
                    else
                        why_r = snprintf(why, sizeof why, "refused (status %d, type %s)",
                                         st, (ctype != NULL && ctype[0] != '\0') ? ctype : "none");
                    if (why_r < 0 || (size_t)why_r >= sizeof why) why[sizeof why - 1] = '\0';
                    log_external_skip(&cs->log, "script", why, scripts[i].src);
                    free(ext_body);
                    free(ctype);
                    continue;
                }
                free(ctype);
                code = ext_body;
                code_len = blen;
                int sn_r = snprintf(sname, sizeof sname, "%s", scripts[i].src);
                if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
            } else {
                int sn_r = snprintf(sname, sizeof sname, "inline #%zu", i + 1);
                if (sn_r < 0 || (size_t)sn_r >= sizeof sname) sname[sizeof sname - 1] = '\0';
            }
        run_script:
            /* HTML: document.currentScript is null while a MODULE runs. */
            if (scripts[i].module) js_set_current_script(cs->js, NULL, NULL);
            else js_set_current_script(cs->js, scripts[i].src != NULL ? scripts[i].src : "",
                                       scripts[i].type);
            js_result r;
            memset(&r, 0, sizeof r);
            struct timespec pt0, pt1;
            if (getenv("FREEDOM_JS_PROFILE") != NULL) {   /* selector counters on (idempotent) */
                const char *pm = getenv("FREEDOM_JS_PROFILE");
                if (pm[0] == '2') js_profile_enable(cs->js);
                if (pm[0] == '3') js_throws_enable(cs->js);
                static const char on[] = "if(!__selProf)__selProf=Object.create(null);0";
                js_result pr0;
                memset(&pr0, 0, sizeof pr0);
                (void)js_eval(cs->js, on, sizeof on - 1, &pr0);
                js_result_free(&pr0);
            }
            clock_gettime(CLOCK_MONOTONIC, &pt0);
            js_status es = scripts[i].module
                ? js_eval_module(cs->js, code, code_len, sname, &r)
                : js_eval_named(cs->js, code, code_len, sname, &r);
            clock_gettime(CLOCK_MONOTONIC, &pt1);
            /* FREEDOM_JS_PROFILE=1: wall time of each script's evaluation (module graphs
             * count their evaluation, not their fetch) into the Freebug console. */
            if (getenv("FREEDOM_JS_PROFILE") != NULL) {
                long ms = (long)((pt1.tv_sec - pt0.tv_sec) * 1000 + (pt1.tv_nsec - pt0.tv_nsec) / 1000000);
                char pl[320];
                int pn = snprintf(pl, sizeof pl, "js-profile %ld ms %zu B %s", ms, code_len, sname);
                if (pn > 0 && (size_t)pn < sizeof pl) fb_buffer_push(&cs->log, FB_INFO, pl, (size_t)pn);
            }
            /* A native throw carries no stack location: name the script that ran, so
             * the console still says WHERE (a module's URL, "inline #n", a src). */
            if (es != JS_OK && r.is_exception && r.value != NULL)
                fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                                   r.file != NULL ? r.file : sname, r.line, r.col);
            else if (es != JS_OK && !r.is_exception) {
                /* A script the engine REFUSED (over the source cap, out of memory) never ran:
                 * say so, or the page just silently never starts (a 10 MB bundle did). */
                char why[320];
                int wn = snprintf(why, sizeof why, "script not run (%s, %zu bytes): %s",
                                  es == JS_ERR_TOO_LARGE ? "over the source limit"
                                  : es == JS_ERR_OOM ? "out of memory" : "engine refused it",
                                  code_len, sname);
                if (wn > 0 && (size_t)wn < sizeof why) fb_buffer_push(&cs->log, FB_ERROR, why, (size_t)wn);
            }
            js_result_free(&r);
            js_set_current_script(cs->js, NULL, NULL);
            free(ext_body);
            /* Drain promise microtasks queued by this script (e.g. fetch().then),
             * so continuations run before the next script / view derivation. */
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
            /* Custom elements: upgrade what this script defined, run the lifecycle. */
            jd_flush_custom_elements(cs->js);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        }
        } /* pass loop: sync first, then deferred */
        hp_free_scripts(scripts, nscripts);
        prof_lap("js-run", &ph);
        /* Async scripts (and the page's own early XHR) that land within the plazo run before
         * DOMContentLoaded/load, as they mostly would in a browser; both drains share it. */
        struct timespec settle0;
        clock_gettime(CLOCK_MONOTONIC, &settle0);
        child_net_drain(cs, FC_NET_LOAD_SETTLE_MS);
        /* Fire synthetic DOMContentLoaded/load handlers + flush queued timers once
         * (bounded; not a real event loop), so onload-wrapped code runs -- under the
         * same remaining page budget. */
        uint64_t rem = budget_remaining_ms(&t0, total_budget);
        if (rem > 0) {
            js_set_time_budget(cs->js, rem);
            static const char fire[] = "if(typeof __fireDeferred==='function')__fireDeferred();";
            js_result fr;
            memset(&fr, 0, sizeof fr);
            (void)js_eval(cs->js, fire, sizeof fire - 1, &fr);
            js_result_free(&fr);
            (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS); /* drain deferred promise jobs */
        }
        /* Deferred XHR/fetch: the parent ran them in parallel; settle what arrives in time
         * before the first view, the rest lands on later ticks. */
        {
            struct timespec settle1;
            clock_gettime(CLOCK_MONOTONIC, &settle1);
            long used = (long)((settle1.tv_sec - settle0.tv_sec) * 1000L
                               + (settle1.tv_nsec - settle0.tv_nsec) / 1000000L);
            child_net_drain(cs, used < FC_NET_LOAD_SETTLE_MS ? (int)(FC_NET_LOAD_SETTLE_MS - used) : 0);
        }
        /* Inject the video shim if the page defines `video[]` / `video_data`
         * (e.g. jkanime.net whose video_min.js is 404). It creates <iframe>
         * elements from the array, which the next step fetches and scans. */
        if (cs->js != NULL && getenv("FREEDOM_JS_PROFILE") != NULL) {
            char hot[16384];
            if (js_profile_report(cs->js, hot, sizeof hot, 14) > 0)
                fb_buffer_push(&cs->log, FB_INFO, hot, strlen(hot));
            if (js_throws_report(cs->js, hot, sizeof hot, 20) > 0)
                fb_buffer_push(&cs->log, FB_INFO, hot, strlen(hot));
            static const char rep[] = "typeof __selReport==='function'?__selReport():''";
            js_result pr;
            memset(&pr, 0, sizeof pr);
            js_set_time_budget(cs->js, 2000);   /* the page may have spent the whole budget */
            if (js_eval(cs->js, rep, sizeof rep - 1, &pr) == JS_OK && pr.value != NULL && pr.value_len > 0)
                fb_buffer_push(&cs->log, FB_INFO, pr.value, pr.value_len);
            js_result_free(&pr);
        }
        prof_lap("js-fire-drain", &ph);
        if (cs->js != NULL)
            jd_inject_video_shim(cs->js);
        prof_lap("video-shim", &ph);
        /* Process any <iframe src=...> elements created by the page's scripts
         * (including via innerHTML= or the video shim above). Fetch the iframe
         * content (same-origin fetches through the trusted parent), scan for
         * video URLs (.m3u8), and create <video> elements in the DOM for any
         * found. */
        if (cs->idx != NULL)
            jd_process_iframes(cs->js, cs->idx, child_fetch, cs);
        /* Close the network window: no XHR/fetch outside the load script phase. */
        cs->net_active = 0;
        /* Every later task (timer, handler, REPL) gets its own budget: Firefox's slow-script
         * threshold for a trusted page (its ticks run off the window's thread), 1 s otherwise. */
        js_set_time_budget(cs->js, cs->last_net ? (uint64_t)FC_TRUSTED_TASK_BUDGET_MS : JS_DEFAULT_TIME_BUDGET);
        /* Capture any navigation the script requested (location.href=/assign/replace/
         * reload). Raw and unresolved: the parent gates it (Zero Trust). */
        int rep = 0;
        (void)jd_take_nav_request(cs->js, navbuf, sizeof navbuf, &rep);
        nav_replace = rep ? 1 : 0;
    } else if (scripts != NULL) {
        /* Scripts were extracted for native video extraction but not executed
         * (run_js == 0). Free them explicitly since hp_free_scripts is inside
         * the run_js branch above. */
        hp_free_scripts(scripts, nscripts);
    }
    if (ok) {
        if (cs->js != NULL) jd_flush_custom_elements(cs->js);
        prof_lap("scripts", &ph);
        title = hp_get_title(cs->doc, &tl);
        text  = hp_extract_text(cs->doc, &xl);
        prof_lap("extract-text", &ph);
        double pt2 = prof_now_ms();
        uint64_t gen_at_build = dom_mutation_count(cs->idx);
        int pv_ok = !(title == NULL || text == NULL
            || pv_build_live(cs->doc, run_js, reader, prefers_dark,
                               cs->extern_css, cs->extern_css_len,
                               cs->last_viewport_w, child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &view) != PV_OK);
        if (pv_ok) { cs->view_gen = gen_at_build; cs->view_gen_ok = 1;
                     if (cs->js != NULL) (void)jc_take_dirty(cs->js);
                     child_attach_canvases(cs->js, view); }
        prof_lap("pv-build-styled", &pt2);
        if (!pv_ok) {
            ok = 0;
            child_reset_page(cs);
        } else {
            /* Preserve pre-script DOM: keep the snapshot for the initial load
             * AND for mutation fallback (jQuery's support tests corrupt the tree).
             * Ownership goes to cs->preserved_view; the initial write below uses
             * whichever view is fuller without transferring ownership. */
            if (pre_elems > 0 && hp_element_count(cs->doc) + 1 < pre_elems) {
                pv_free(cs->preserved_view);
                cs->preserved_view = child_prescript_view(cs, html, len, page_url, run_js,
                                                          reader, prefers_dark);
            }
        }
    }
    /* Decide which view to write. The preserved view (pre-script snapshot)
     * carries all page text; when jQuery corrupts Lexbor, the post-script
     * view has fewer blocks. We inject video into both views so whichever
     * wins carries the .m3u8 block. The duplicate guard in inject_video_into_view
     * ensures the preserved view gets the video only once (initial load). */
    inject_video_into_view(cs, &view);
    inject_video_into_view(cs, &cs->preserved_view);

    pv_view *write_which = view;
    /* Prefer the post-script view for rendering. The preserved
     * snapshot is a fallback only when the post-script view lost
     * >= 2 blocks (severe DOM corruption, e.g. jQuery sibling
     * pointer breakage). A diff of exactly 1 is almost always a
     * display:none hiding an element via class swap (CSS, not
     * DOM removal). */
    if (ok && view != NULL && cs->preserved_view != NULL
        && pv_count(cs->preserved_view) > pv_count(view) + 1) {
        write_which = cs->preserved_view;
    }

    /* Dump the page's cookie jar so the parent can fold JS-set session cookies back
     * into its network jar (empty when the jar was disabled -- untrusted host). */
    char ckdump[4096];
    size_t cklen = (size_t)jd_get_cookies(cs->js, ckdump, sizeof ckdump);

    /* TAG_RESULT marks the end of any subresource frames: the page result follows. */
    uint8_t rtag = TAG_RESULT;
    int32_t k = ok ? 1 : 0;
    int32_t next_ms = child_next_timer_ms(cs);
    prof_lap("scripts+pv+misc", &ph);
    if (write_full(wfd, &rtag, 1) == 0 && write_full(wfd, &k, sizeof k) == 0 && ok) {
        size_t nlen = strlen(navbuf);
        (void)(write_full(wfd, &tl, sizeof tl) == 0
            && (tl == 0 || write_full(wfd, title, tl) == 0)
            && write_full(wfd, &xl, sizeof xl) == 0
            && (xl == 0 || write_full(wfd, text, xl) == 0)
            && write_view(wfd, write_which) == 0
            && write_full(wfd, &nlen, sizeof nlen) == 0
            && (nlen == 0 || write_full(wfd, navbuf, nlen) == 0)
            && write_full(wfd, &nav_replace, sizeof nav_replace) == 0
            && write_history(wfd, cs) == 0
            && write_opens(wfd, cs) == 0
            && write_ws(wfd, cs) == 0
            && write_storage(wfd, cs) == 0
            && write_console(wfd, &cs->log) == 0
            && write_full(wfd, &next_ms, sizeof next_ms) == 0
            && write_full(wfd, &cklen, sizeof cklen) == 0
            && (cklen == 0 || write_full(wfd, ckdump, cklen) == 0)
            && write_scroll(wfd, cs) == 0);
    }
    prof_lap("write-response", &ph);
    if (prof_on()) fprintf(stderr, "tab-profile %-14s %7.1f ms\n", "WORKER-TOTAL", prof_now_ms() - ph0);
    hp_free(title);
    hp_free(text);
    pv_free(view);
}

/* Writes the WebSocket block of a response: [n:int32] then per op
 * [kind:int32][id:int32][len][bytes] (spec/js_dom.md 7f). Empty without JS. */
static int write_ws(int wfd, child_state *cs) {
    jt_ws_op ops[JT_WS_MAX_OPS];
    size_t n = (cs->js != NULL) ? jt_take_ws(cs->js, ops, JT_WS_MAX_OPS) : 0;
    int32_t cnt = (int32_t)n;
    int rc = (write_full(wfd, &cnt, sizeof cnt) == 0) ? 0 : -1;
    for (size_t i = 0; i < n && rc == 0; ++i) {
        int32_t k = (int32_t)ops[i].kind, id = (int32_t)ops[i].id;
        size_t len = ops[i].len;
        rc = (write_full(wfd, &k, sizeof k) == 0 && write_full(wfd, &id, sizeof id) == 0
              && write_full(wfd, &len, sizeof len) == 0
              && (len == 0 || write_full(wfd, ops[i].data, len) == 0)) ? 0 : -1;
    }
    jt_ws_ops_free(ops, n);
    return rc;
}

/* Writes the localStorage block of a response: [dirty:int32][len][snapshot]. */
static int write_storage(int wfd, child_state *cs) {
    char *blob = NULL;
    size_t len = 0;
    int32_t dirty = (cs->js != NULL && jt_take_storage(cs->js, &blob, &len)) ? 1 : 0;
    if (dirty && len > TAB_MAX_STORAGE) { dirty = 0; len = 0; }
    if (!dirty) len = 0;
    int rc = (write_full(wfd, &dirty, sizeof dirty) == 0
           && write_full(wfd, &len, sizeof len) == 0
           && (len == 0 || write_full(wfd, blob, len) == 0)) ? 0 : -1;
    free(blob);
    return rc;
}

/* Writes the window.open block of a response: [len][targets "url\n"...]. */
static int write_opens(int wfd, child_state *cs) {
    char *o = (cs->js != NULL) ? jt_take_opens(cs->js) : NULL;
    size_t n = (o != NULL) ? strlen(o) : 0;
    if (n > TAB_MAX_OPEN_BYTES) n = 0;
    int rc = (write_full(wfd, &n, sizeof n) == 0
           && (n == 0 || write_full(wfd, o, n) == 0)) ? 0 : -1;
    free(o);
    return rc;
}

/* Smallest pending JS timer delay (__nextTimerMs), or -1 when JS is absent, the
 * eval fails, or nothing is pending. Does NOT touch the console transcript. */
static int32_t child_next_timer_ms(child_state *cs) {
    if (cs->js == NULL) return -1;
    static const char q[] = "typeof __nextTimerMs==='function'?__nextTimerMs():-1";
    js_result r;
    if (js_eval(cs->js, q, sizeof q - 1, &r) != JS_OK) return -1;
    int32_t ms = (r.value != NULL) ? (int32_t)atoi(r.value) : -1;
    js_result_free(&r);
    /* Replies still in flight need a tick to land (spec/subreq_async.md). */
    if (cs->async_pending > 0 && (ms < 0 || ms > FC_NET_POLL_MS)) ms = FC_NET_POLL_MS;
    return (ms >= 0) ? ms : -1;
}

/* Fire click handlers for node_id (OP_CLICK) or advance the virtual timer clock
 * (OP_TICK), then re-derive the view so the parent can repaint mutations caused
 * by the handlers. Response format matches the tail of OP_LOAD: [ok:int32]
 * [title_len][title][text_len][text][view][nav_len][nav][nav_replace][console]
 * [next_timer_ms:int32]. A navigation the handlers/timers requested travels raw. */
static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                                     dom_node_id node_id, int32_t elapsed_ms,
                                     int32_t prevented_in);
static void child_handle_mutation(int wfd, child_state *cs, int is_tick,
                                  dom_node_id node_id, int32_t elapsed_ms) {
    child_handle_mutation_ex(wfd, cs, is_tick, node_id, elapsed_ms, 0);
}

/* The reply of an operation that already fired ITS OWN event (OP_EVENT / OP_MOUSE): re-derive
 * only. Going through the click path fired a click on the node after every hover, press and
 * keystroke. default_action is the event's own (0 = a listener called preventDefault()). */
/* default_action: 0 cancelled, nonzero proceeds; 2 (a host key) = taken by a focused text control,
 * reported as default_prevented 2 (tab.h). */
static void child_reply_after_event(int wfd, child_state *cs, int default_action) {
    child_handle_mutation_ex(wfd, cs, 0, DOM_NODE_NONE, 0,
                             default_action == 0 ? 1 : (default_action == 2 ? 2 : 0));
}

/* cs->op_lazy (the parent said OP_LAZY): when the tree still has the mutation count the last derived
 * view was built at, the reply says VIEW_REPLY_UNCHANGED and omits title, text and view. */
static void child_handle_mutation_ex(int wfd, child_state *cs, int is_tick,
                                     dom_node_id node_id, int32_t elapsed_ms,
                                     int32_t prevented_in) {
    char  *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    int ok = 0;
    int unchanged = 0;
    int32_t default_prevented = (prevented_in == 2) ? 2 : (prevented_in ? 1 : 0);
    uint64_t gen0 = dom_mutation_count(cs->idx);
    double tp0 = prof_now_ms();
    if (cs->js == NULL && cs->static_rederive && cs->doc != NULL && cs->idx != NULL) {
        /* No script to run: only the cascade moved (spec/anchor.md 3c, :target). */
        title = hp_get_title(cs->doc, &tl);
        text  = hp_extract_text(cs->doc, &xl);
        if (title != NULL && text != NULL
            && pv_build_live(cs->doc, cs->last_run_js, cs->last_reader, cs->last_prefers_dark,
                             cs->extern_css, cs->extern_css_len, cs->last_viewport_w,
                             child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs },
                             &view) == PV_OK)
            ok = 1;
    } else if (cs->js != NULL && cs->doc != NULL && cs->idx != NULL) {
        if (is_tick) {
            char tick[64];
            int n = snprintf(tick, sizeof tick, "__tickTimers(%d)",
                             (int)(elapsed_ms >= 0 ? elapsed_ms : 0));
            js_result r;
            memset(&r, 0, sizeof r);
            if (n > 0 && (size_t)n < sizeof tick
                && js_eval(cs->js, tick, (size_t)n, &r) == JS_OK) {
                if (r.is_exception && r.value != NULL)
                    fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                                       r.file, r.line, r.col);
                js_result_free(&r);
                (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
            }
        } else if (jd_fire_click_at(cs->js, node_id, cs->click_x, cs->click_y) == 0
                   && node_id != DOM_NODE_NONE) {
            default_prevented = 1;   /* a handler called preventDefault(): no link follow */
        }
        /* Microtask checkpoint after the callback (HTML 8.1.7.3): whatever the event that brought us
         * here (click, message, socket, popstate) resolved settles now, not at a timer tick that a
         * page without timers never gets. */
        if (!is_tick && cs->js != NULL) (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
        child_net_drain(cs, FC_NET_TICK_SETTLE_MS);
        if (cs->js != NULL) jd_flush_custom_elements(cs->js);
        if (cs->js != NULL && jc_take_dirty(cs->js)) dom_note_repaint(cs->idx);  /* canvas pixels */
        uint64_t gen_now = dom_mutation_count(cs->idx);
        if (cs->op_lazy && cs->view_gen_ok && gen_now == cs->view_gen) {
            unchanged = 1;                 /* the view the parent holds is still the page */
            ok = 1;
        } else {
            title = hp_get_title(cs->doc, &tl);
            text  = hp_extract_text(cs->doc, &xl);
            if (title != NULL && text != NULL
                && pv_build_live(cs->doc, cs->last_run_js, cs->last_reader,
                                   cs->last_prefers_dark, cs->extern_css,
                                   cs->extern_css_len, cs->last_viewport_w, child_sheets(cs), child_cq(cs), &(pv_node_ids){ child_node_id, cs }, &view) == PV_OK) {
                ok = 1;
                cs->view_gen = gen_now;
                cs->view_gen_ok = 1;
                child_attach_canvases(cs->js, view);
            } else {
                cs->view_gen_ok = 0;
            }
        }
    }

    if (prof_on())
        fprintf(stderr, "tab-profile %s mutated=%d skipped=%d %7.1f ms\n", is_tick ? "tick" : "click",
                dom_mutation_count(cs->idx) != gen0, unchanged, prof_now_ms() - tp0);

    if (!unchanged) inject_video_into_view(cs, &view);

    uint8_t rtag = TAG_RESULT;
    int32_t k = !ok ? VIEW_REPLY_FAIL : (unchanged ? VIEW_REPLY_UNCHANGED : VIEW_REPLY_FULL);
    /* Mutation may corrupt the DOM (jQuery's support tests break Lexbor
     * siblings). Fall back to the preserved pre-script view when the
     * rebuilt view lost >= 2 blocks (severe DOM corruption). A diff of
     * exactly 1 is almost always a display:none hiding an element via
     * class swap (CSS, not DOM removal). */
    pv_view *write_which = view;
    if (ok && view != NULL && cs->preserved_view != NULL
        && pv_count(cs->preserved_view) > pv_count(view) + 1) {
        write_which = cs->preserved_view;
    }
    /* A handler or timer may have navigated (location.href=/assign/replace): raw and
     * unresolved, the parent gates it exactly like a load-time request. */
    char navbuf[LN_MAX_TARGET];
    int rep = 0;
    navbuf[0] = '\0';
    if (ok && cs->js != NULL)
        (void)jd_take_nav_request(cs->js, navbuf, sizeof navbuf, &rep);
    size_t navlen = strlen(navbuf);
    int32_t nav_replace = rep ? 1 : 0;
    int32_t next_ms = child_next_timer_ms(cs);
    if (write_full(wfd, &rtag, 1) == 0 && write_full(wfd, &k, sizeof k) == 0 && ok) {
        (void)((unchanged
                || (write_full(wfd, &tl, sizeof tl) == 0
                    && (tl == 0 || write_full(wfd, title, tl) == 0)
                    && write_full(wfd, &xl, sizeof xl) == 0
                    && (xl == 0 || write_full(wfd, text, xl) == 0)
                    && write_view(wfd, write_which) == 0))
            && write_full(wfd, &navlen, sizeof navlen) == 0
            && (navlen == 0 || write_full(wfd, navbuf, navlen) == 0)
            && write_full(wfd, &nav_replace, sizeof nav_replace) == 0
            && write_full(wfd, &default_prevented, sizeof default_prevented) == 0
            && write_history(wfd, cs) == 0
            && write_opens(wfd, cs) == 0
            && write_ws(wfd, cs) == 0
            && write_storage(wfd, cs) == 0
            && write_console(wfd, &cs->log) == 0
            && write_full(wfd, &next_ms, sizeof next_ms) == 0
            && write_scroll(wfd, cs) == 0);
    }
    hp_free(title);
    hp_free(text);
    pv_free(view);
}

static void child_handle_click(int wfd, child_state *cs, dom_node_id node_id) {
    child_handle_mutation(wfd, cs, 0, node_id, 0);
}

/* OP_ANCHOR reply: [TAG_RESULT][kind][n][nsub][margin_top][margin_bottom][n x handle][has_view], then -- only when
 * has_view -- a full mutation reply. The target is resolved BEFORE the page hears about
 * the navigation (HTML 7.4.6.4: scroll, then queue hashchange), and the header is written
 * before any handler runs, so a handler's subrequest cannot interleave with it. */
static void child_handle_anchor(int wfd, child_state *cs, const char *frag, const char *push_url,
                                int replace) {
    dom_node_id target = DOM_NODE_NONE;
    int32_t kind = (cs->idx != NULL) ? (int32_t)anc_resolve(cs->idx, frag, &target) : ANC_NONE;
    dom_node_id *h = (kind == ANC_ELEMENT)
                   ? (dom_node_id *)calloc(ANC_MAX_HANDLES, sizeof *h) : NULL;
    size_t n = 0, nsub = 0;
    if (h != NULL) n = anc_collect(cs->idx, target, h, ANC_MAX_HANDLES, &nsub);
    /* :target (spec/anchor.md 3c): the document's indicated element, compared by pointer. */
    int target_moved = 0;
    if (cs->doc != NULL && cs->idx != NULL) {
        const void *nat = (kind == ANC_ELEMENT) ? dom_native_node(cs->idx, target) : NULL;
        target_moved = cch_set_target((lxb_dom_node_t *)hp_document_root(cs->doc),
                                      (lxb_dom_element_t *)nat);
    }
    int pushed = (push_url[0] != '\0' && cs->js != NULL);
    int32_t has_view = ((pushed || target_moved) && cs->doc != NULL && cs->idx != NULL) ? 1 : 0;
    double mt = 0.0, mb = 0.0;
    if (n > 0) child_scroll_margins(cs, target, &mt, &mb);
    srq_req mr = { .margin_top = mt, .margin_bottom = mb };
    int32_t mrec[SRQ_WIRE_N];
    srq_encode(&mr, mrec);   /* the same clamp as a script request */
    uint8_t rtag = TAG_RESULT;
    int32_t hdr[5] = { kind, (int32_t)n, (int32_t)nsub, mrec[4], mrec[5] };
    int sent = write_full(wfd, &rtag, 1) == 0 && write_full(wfd, hdr, sizeof hdr) == 0;
    for (size_t i = 0; sent && i < n; ++i) {
        int32_t v = (int32_t)h[i];
        sent = write_full(wfd, &v, sizeof v) == 0;
    }
    free(h);
    if (!sent || write_full(wfd, &has_view, sizeof has_view) != 0 || !has_view) return;
    if (pushed) {
        (void)jd_frag_push(cs->js, push_url, replace);
        (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    }
    cs->static_rederive = 1;
    child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
    cs->static_rederive = 0;
}

/* Handles a generic DOM event (OP_EVENT). Reads: node_id:int32, event_type_len:size_t,
 * event_type, key_len:size_t, key, key_code:int32, value_len:size_t, value.
 * Fires JS handlers via jd_fire_event, re-derives the view. */
/* read_field reads a size-prefixed field from fd; defined below. */
static int read_field(int fd, char **out, size_t *out_len);

static void child_handle_event(int wfd, child_state *cs) {
    if (cs->js == NULL || cs->idx == NULL || cs->doc == NULL) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t nid;
    if (read_full(cs->rfd, &nid, sizeof nid) != 0) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t tlen = 0;
    char *etype = NULL;
    if (read_field(cs->rfd, &etype, &tlen) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t klen = 0;
    char *key = NULL;
    if (read_field(cs->rfd, &key, &klen) != 0) {
        free(etype); free(key);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t key_code = 0;
    if (read_full(cs->rfd, &key_code, sizeof key_code) != 0) {
        free(etype); free(key);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t vlen = 0;
    char *value = NULL;
    if (read_field(cs->rfd, &value, &vlen) != 0) {
        free(etype); free(key); free(value);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }

    int da = jd_fire_event(cs->js, (dom_node_id)nid, etype, key, (int)key_code, value);
    free(etype); free(key); free(value);
    child_reply_after_event(wfd, cs, da);
}

/* Handles a mouse DOM event (OP_MOUSE). Reads: node_id:int32,
 * event_type_len:size_t, event_type, client_x:int32, client_y:int32,
 * button:int32. Fires JS handlers via jd_fire_mouse_event, re-derives the view. */
static void child_handle_mouse(int wfd, child_state *cs) {
    if (cs->js == NULL || cs->idx == NULL || cs->doc == NULL) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t nid;
    if (read_full(cs->rfd, &nid, sizeof nid) != 0) {
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    size_t tlen = 0;
    char *etype = NULL;
    if (read_field(cs->rfd, &etype, &tlen) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    int32_t cx = 0, cy = 0, btn = -1;
    if (read_full(cs->rfd, &cx, sizeof cx) != 0
     || read_full(cs->rfd, &cy, sizeof cy) != 0
     || read_full(cs->rfd, &btn, sizeof btn) != 0) {
        free(etype);
        child_handle_mutation(wfd, cs, 0, DOM_NODE_NONE, 0);
        return;
    }
    if (!cs->last_net) cx = cy = 0;   /* the pointer point is geometry (spec/js_geom.md) */
    int da = jd_fire_mouse_event(cs->js, (dom_node_id)nid, etype, (int)cx, (int)cy, (int)btn);
    free(etype);
    child_reply_after_event(wfd, cs, da);
}

static dom_node_id geom_parent(void *ctx, dom_node_id n) {
    return dom_parent((const dom_index *)ctx, n);
}

/* OP_GEOM (spec/js_geom.md): installs the parent's laid-out geometry into the page's
 * JS, aggregated into ancestors over this worker's own DOM. Accepted only when the
 * current page was loaded with net granted -- the same trust bit the parent gates
 * on, re-checked here (fail closed). Reply: [TAG_RESULT][accepted:int32]. */
static void child_handle_geom(int wfd, child_state *cs, const int32_t *words, size_t n) {
    int32_t accepted = 0;
    if (cs->last_net && cs->js != NULL && cs->idx != NULL) {
        jg_table tmp;
        jg_init(&tmp);
        if (jg_decode(words, n, &tmp) == 0) {
            /* A full table past JG_MAX_RECTS still holds every rect it fit. */
            (void)jg_aggregate(&tmp, geom_parent, cs->idx);
            (void)jd_set_geometry(cs->js, NULL);
            jg_free(&cs->geom);
            cs->geom = tmp;
            accepted = (jd_set_geometry(cs->js, &cs->geom) == JD_OK) ? 1 : 0;
            /* Observers and 'scroll' listeners see the new layout/scroll right away. */
            if (accepted) (void)jt_geometry_changed(cs->js);
            child_cq_geometry_changed(cs);
        } else {
            jg_free(&tmp);
        }
    }
    uint8_t rtag = TAG_RESULT;
    (void)(write_full(wfd, &rtag, 1) == 0 && write_full(wfd, &accepted, sizeof accepted) == 0);
}

/* Fires a submit event on the form enclosing node_id. Walks up the DOM to find
 * the <form> element, dispatches the event, and reports whether preventDefault
 * was called. Response: [TAG_RESULT][ok:int32][prevented:int32]. No view
 * re-derivation — the submission is the default action, not a repaint. */
static void child_handle_submit(int wfd, child_state *cs, dom_node_id node_id) {
    int prevented = 1; /* fail-closed: if anything goes wrong, submission proceeds */
    int ok = 0;
    if (cs->js != NULL && cs->idx != NULL && node_id != DOM_NODE_NONE) {
        /* Walk up the DOM to find the form. */
        dom_node_id form_id = DOM_NODE_NONE;
        dom_node_id cur = node_id;
        while (cur != DOM_NODE_NONE) {
            size_t tlen = 0;
            const char *tag = dom_tag_name(cs->idx, cur, &tlen);
            if (tag != NULL && tlen == 4 && strncasecmp(tag, "form", 4) == 0) {
                form_id = cur;
                break;
            }
            cur = dom_parent(cs->idx, cur);
        }
        if (form_id != DOM_NODE_NONE) {
            prevented = jd_fire_submit_from(cs->js, form_id, node_id);
            ok = 1;
        }
    }

    uint8_t rtag = TAG_RESULT;
    int32_t k = ok ? 1 : 0;
    int32_t p = prevented ? 1 : 0;
    (void)(write_full(wfd, &rtag, 1) == 0
        && write_full(wfd, &k, sizeof k) == 0
        && write_full(wfd, &p, sizeof p) == 0);
}

/* Response: [ok:int32][is_exception:int32][value_len][value]. ok==0 means a
 * worker-level failure (no page loaded); a JS-level error is ok==1 with the
 * exception flag set. */
static void child_handle_eval(int wfd, child_state *cs, const char *js, size_t len) {
    if (cs->js == NULL) {
        int32_t k = 0;
        (void)write_full(wfd, &k, sizeof k);
        return;
    }

    /* Fresh transcript: this eval reports only its own console output. */
    fb_buffer_reset(&cs->log);

    /* The Freebug command-line API belongs to the REPL, never to the page's own scripts. */
    if (!cs->repl_api) {
        (void)jd_set_repl_css(cs->js, cs->extern_css, cs->extern_css_len);
        (void)js_devtools_expose(cs->js);   /* the report natives exist only now, for the REPL shim to take */
        (void)jd_install_repl_api(cs->js);
        cs->repl_api = 1;
    }

    js_result r;
    js_status s = js_eval_named(cs->js, js, len, "<repl>", &r);
    if (s != JS_OK && r.is_exception && r.value != NULL)
        fb_buffer_push_loc(&cs->log, FB_ERROR, r.value, r.value_len,
                           r.file, r.line, r.col);
    (void)js_pump_jobs(cs->js, TAB_MAX_JS_JOBS);
    int32_t  ok = 1;
    int32_t  is_exc = (s != JS_OK) ? 1 : 0;
    const char *val = (r.value != NULL) ? r.value : "";
    size_t   vlen = (r.value != NULL) ? r.value_len : 0;

    if (write_full(wfd, &ok, sizeof ok) == 0) {
        (void)(write_full(wfd, &is_exc, sizeof is_exc) == 0
            && write_full(wfd, &vlen, sizeof vlen) == 0
            && (vlen == 0 || write_full(wfd, val, vlen) == 0)
            && write_console(wfd, &cs->log) == 0);
    }
    js_result_free(&r);
}

/* Response: [ok:int32] then, when ok, [w:u32][h:u32][stride:u32][len:size_t][data].
 * Decoding hostile image bytes happens here, inside the confinement; ok==0 means
 * the bytes were not a decodable PNG/JPEG (no partial pixels are sent). */
/* Attaches the pixels of every scripted canvas the view emitted (spec/js_canvas.md 4). */
static void child_attach_canvases(js_context *js, pv_view *v) {
    if (js == NULL || v == NULL) return;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind != PV_IMAGE) continue;
        int32_t node = pv_canvas_src_node(r->src);
        if (node < 0 || pv_canvas_find(v, node) != NULL) continue;
        uint32_t w = 0, h = 0;
        const uint8_t *px = jc_canvas_pixels(js, node, &w, &h);
        if (px != NULL) (void)pv_canvas_add(v, node, w, h, px);
    }
}

static void child_handle_decode_image(int wfd, const char *bytes, size_t len) {
    img_pixels px;
    memset(&px, 0, sizeof px);
    int ok = (img_decode((const uint8_t *)bytes, len, &px) == IMG_OK);
    /* An SVG document served as an image (spec/svg_raster.md): rasterized here,
     * inside the same confinement, with no text and no URL form to follow. */
    if (!ok && sr_sniff((const uint8_t *)bytes, len))
        ok = (sr_rasterize((const uint8_t *)bytes, len, &px) == IMG_OK);
    int32_t k = ok ? 1 : 0;
    if (write_full(wfd, &k, sizeof k) == 0 && ok) {
        uint32_t w = px.width, h = px.height, stride = px.stride;
        uint32_t scale = (px.scale >= 1u) ? px.scale : 1u;
        size_t dlen = (size_t)stride * (size_t)h;
        (void)(write_full(wfd, &w, sizeof w) == 0
            && write_full(wfd, &h, sizeof h) == 0
            && write_full(wfd, &stride, sizeof stride) == 0
            && write_full(wfd, &scale, sizeof scale) == 0
            && write_full(wfd, &dlen, sizeof dlen) == 0
            && (dlen == 0 || write_full(wfd, px.data, dlen) == 0));
    }
    img_pixels_free(&px);
}

/* data: URI images: the parent only checked the URI's shape (du_shape_ok, no
 * interpretation); decoding the hostile payload -- base64 or percent-encoded --
 * happens here, confined, same as the image-format decode it feeds into. A
 * malformed payload answers exactly like an undecodable image: ok=0. */
static void child_handle_decode_image_data(int wfd, const char *url, size_t len) {
    char *z = (len == (size_t)-1) ? NULL : (char *)malloc(len + 1);
    uint8_t *raw = NULL;
    size_t raw_len = 0;
    char mime[64];
    if (z != NULL) {
        memcpy(z, url, len);
        z[len] = '\0';
    }
    if (z == NULL || du_decode(z, mime, sizeof mime, &raw, &raw_len) != DU_OK) {
        free(z);
        int32_t k = 0;
        (void)write_full(wfd, &k, sizeof k);
        return;
    }
    free(z);
    child_handle_decode_image(wfd, (const char *)raw, raw_len);
    free(raw);
}

static uint64_t gen_session_key(void) {
    uint64_t k = 0;
    uint8_t *p = (uint8_t *)&k;
    size_t got = 0;
    while (got < sizeof k) {
        ssize_t r = getrandom(p + got, sizeof k - got, 0);
        if (r < 0) { if (errno == EINTR) continue; break; }
        got += (size_t)r;
    }
    if (got < sizeof k) { /* fallback: still distinct per process start */
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        k ^= ((uint64_t)ts.tv_sec << 20) ^ (uint64_t)ts.tv_nsec
           ^ ((uint64_t)getpid() << 1);
    }
    return k;
}

/* The confined request loop. Runs in the re-exec'd worker image (see
 * tab_worker_dispatch). Never returns to the caller (always _exit). */
static void tab_worker_run(int rfd, int wfd) {
    /* The exec reset SIGPIPE to default; restore SIG_IGN so a write to a dead parent
     * surfaces as EPIPE (graceful loop exit), not a signal. */
    ignore_sigpipe();

    child_state cs;
    memset(&cs, 0, sizeof cs);
    cs.session_key = gen_session_key();
    cs.rfd = rfd; cs.wfd = wfd;  /* child_fetch proxies subresource requests over these */

    /* Normalize the timezone to UTC before confinement, for two independent
     * reasons. Anti-fingerprinting (Zero Knowledge): the host timezone is a
     * fingerprinting vector, and QuickJS's Date reads it via localtime_r -- every
     * page's JS must see the same UTC clock. Sandbox correctness: with TZ unset,
     * glibc's first localtime_r lazily openat()s /etc/localtime, and openat is
     * (rightly) not on the seccomp allowlist -- page JS calling
     * Date.getTimezoneOffset() got the worker SIGSYS-killed. "UTC0" is a pure
     * POSIX TZ spec glibc parses without touching the filesystem; the eager
     * tzset() caches it while syscalls are still unrestricted. */
    setenv("TZ", "UTC0", 1);
    tzset();
    js_prime_stack_limit();   /* getrlimit is not allowed once seccomp is on */
    wg_prime_stack();         /* nor is WAMR's /proc/self/maps + getrlimit probe (spec/js_wasm.md) */
    {   /* operator debugging prelude: open() is not allowed once seccomp is on either */
        const char *pre = getenv("FREEDOM_JS_PRELUDE");
        FILE *pf = (pre != NULL && pre[0] != '\0') ? fopen(pre, "rb") : NULL;
        if (pf != NULL) {
            cs.prelude_len = fread(cs.prelude, 1, sizeof cs.prelude - 1, pf);
            fclose(pf);
        }
    }

    /* Confine before any content. Namespace isolation and Landlock are best-effort
     * defense in depth (seccomp already excludes open/socket/exec); seccomp is
     * mandatory: if it cannot be installed, report not-confined and exit (fail
     * closed). Namespaces go first: unshare(CLONE_NEWUSER) needs a single-threaded
     * context, which this freshly exec'd image is, and detaching the network/IPC/UTS
     * stacks means even a seccomp bypass finds no network to reach. */
    os_isolate_namespaces();
    os_no_dump();
    os_landlock_restrict(NULL, 0);
    uint8_t hs = (os_harden(OS_VIOLATION_KILL) == OS_OK) ? TAB_READY : TAB_NO_CONFINE;
    if (write_full(wfd, &hs, 1) != 0 || hs != TAB_READY) {
        _exit(hs == TAB_READY ? 0 : 70);
    }

    /* A spare worker (tab_prewarm) waits here for its page: spend that idle time installing the
     * page-independent JS shims. Not repeated between requests -- poll(2) is not on the seccomp
     * allowlist and a prepare in front of a pending click would only add latency. */
    child_prepare_js(&cs);
    int lazy_next = 0;
    for (;;) {
        uint8_t op;
        if (read_full(rfd, &op, 1) != 0) break; /* EOF / error => quit */
        if (op == OP_QUIT) break;
        if (op == OP_LAZY) {             /* prefix: the parent holds the last view (spec/tab.md) */
            lazy_next = 1;
            continue;
        }
        cs.op_lazy = lazy_next && op != OP_ANCHOR;   /* :target moves the cascade, not the tree */
        lazy_next = 0;
        js_task_begin(cs.js);
        if (op != OP_LOAD && op != OP_EVAL && op != OP_DECODE_IMAGE &&
            op != OP_DECODE_IMAGE_DATA &&
            op != OP_CLICK && op != OP_TICK && op != OP_SUBMIT &&
            op != OP_EVENT && op != OP_MOUSE && op != OP_GEOM && op != OP_POPSTATE &&
            op != OP_WS_EVENT && op != OP_ANCHOR)
            break; /* desync */

        /* The network window follows the operation, not just the load: a timer, a click or an
         * observer callback of a TRUSTED page may issue XHR/fetch/import()/script src, each a
         * TAG_SUBREQ the parent serves (tab_await_result) under the full policy. Every other
         * op (eval, decode) keeps it closed. Fresh budget per operation. */
        cs.net_active = (cs.last_net && cs.js != NULL
                         && (op == OP_SUBMIT || op == OP_CLICK || op == OP_TICK || op == OP_EVENT
                             || op == OP_MOUSE
                             || op == OP_GEOM || op == OP_POPSTATE || op == OP_WS_EVENT
                             || op == OP_ANCHOR)) ? 1 : 0;
        if (cs.net_active) cs.subreq_used = 0;

        /* OP_WS_EVENT: [id][kind][code][len][bytes] -- an event of a WebSocket the
         * parent owns. Delivered only to a page loaded trusted (fail closed). */
        if (op == OP_WS_EVENT) {
            int32_t wid = 0, wkind = 0, wcode = 0;
            size_t wlen = 0;
            if (read_full(rfd, &wid, sizeof wid) != 0 || read_full(rfd, &wkind, sizeof wkind) != 0
             || read_full(rfd, &wcode, sizeof wcode) != 0
             || read_full(rfd, &wlen, sizeof wlen) != 0) break;
            if (wlen > TAB_MAX_WS_MSG) break;
            char *wdata = (char *)malloc(wlen + 1);
            if (wdata == NULL) break;
            if (wlen != 0 && read_full(rfd, wdata, wlen) != 0) { free(wdata); break; }
            wdata[wlen] = '\0';
            if (cs.last_net && cs.js != NULL)
                (void)jt_ws_event(cs.js, (int)wid, (int)wkind, (int)wcode, wdata, wlen);
            free(wdata);
            child_handle_mutation(wfd, &cs, 0, DOM_NODE_NONE, 0);
            continue;
        }

        /* OP_ANCHOR: [flen:size_t][fragment][ulen:size_t][push url][replace:1] (spec/anchor.md). */
        if (op == OP_ANCHOR) {
            char frag[ANC_MAX_FRAGMENT], purl[LN_MAX_TARGET];
            size_t flen = 0, ulen = 0;
            if (read_full(rfd, &flen, sizeof flen) != 0 || flen >= sizeof frag) break;
            if (flen != 0 && read_full(rfd, frag, flen) != 0) break;
            frag[flen] = '\0';
            if (read_full(rfd, &ulen, sizeof ulen) != 0 || ulen >= sizeof purl) break;
            if (ulen != 0 && read_full(rfd, purl, ulen) != 0) break;
            purl[ulen] = '\0';
            uint8_t rflag = 0;
            if (read_full(rfd, &rflag, 1) != 0 || rflag > 1) break;
            child_handle_anchor(wfd, &cs, frag, purl, rflag);
            continue;
        }

        /* OP_POPSTATE: [index:int32] -- the parent went Back/Forward within the
         * same document; move the page's history and re-derive like a click. */
        if (op == OP_POPSTATE) {
            int32_t idx = -1;
            if (read_full(rfd, &idx, sizeof idx) != 0) break;
            if (cs.js != NULL) (void)jd_pop_state(cs.js, (int)idx);
            child_handle_mutation(wfd, &cs, 0, DOM_NODE_NONE, 0);
            continue;
        }

        /* OP_GEOM: [words:size_t][int32 x words], bounded by a full js_geom table. */
        if (op == OP_GEOM) {
            size_t words = 0;
            if (read_full(rfd, &words, sizeof words) != 0) break;
            if (words == 0 || words > TAB_MAX_GEOM_WORDS) break;
            int32_t *gw = (int32_t *)calloc(words, sizeof *gw);
            if (gw == NULL) break;
            if (read_full(rfd, gw, words * sizeof *gw) != 0) { free(gw); break; }
            child_handle_geom(wfd, &cs, gw, words);
            free(gw);
            continue;
        }

        /* OP_CLICK: [node][client x][client y]. The point is geometry: only a trusted page sees it
         * (spec/js_geom.md); every other page gets 0, 0. */
        if (op == OP_CLICK) {
            int32_t nid = (int32_t)DOM_NODE_NONE, cx = 0, cy = 0;
            if (read_full(rfd, &nid, sizeof nid) != 0 || read_full(rfd, &cx, sizeof cx) != 0
             || read_full(rfd, &cy, sizeof cy) != 0) break;
            cs.click_x = cs.last_net ? cx : 0;
            cs.click_y = cs.last_net ? cy : 0;
            child_handle_click(wfd, &cs, (dom_node_id)nid);
            cs.click_x = cs.click_y = 0;
            continue;
        }

        /* OP_TICK is a short command: the elapsed virtual ms to advance. */
        if (op == OP_TICK) {
            int32_t elapsed = 0;
            if (read_full(rfd, &elapsed, sizeof elapsed) != 0) break;
            child_handle_mutation(wfd, &cs, 1, DOM_NODE_NONE, elapsed);
            continue;
        }

        /* OP_SUBMIT is a short command: the element's node_id. */
        if (op == OP_SUBMIT) {
            int32_t nid = (int32_t)DOM_NODE_NONE;
            if (read_full(rfd, &nid, sizeof nid) != 0) break;
            child_handle_submit(wfd, &cs, (dom_node_id)nid);
            continue;
        }

        /* OP_EVENT dispatches a generic DOM event. Reads: node_id, event_type (size+str),
         * key (size+str), key_code, value (size+str). */
        if (op == OP_EVENT) {
            child_handle_event(wfd, &cs);
            continue;
        }

        /* OP_MOUSE dispatches a mouse DOM event. Reads: node_id, event_type (size+str),
         * client_x:int32, client_y:int32, button:int32. */
        if (op == OP_MOUSE) {
            child_handle_mouse(wfd, &cs);
            continue;
        }

        /* OP_LOAD carries five leading flag bytes: run_js (JS policy), net (XHR/fetch
         * allowed: host in allow.conf AND js.conf), reader (distraction-free), dark
         * (prefers-color-scheme) and css (external stylesheet fetch, Hito 27), then
         * the page URL (for the real location), before length+payload. */
        uint8_t run_js = 0, net = 0, reader = 0, dark = 0, css = 0, fid = 0;
        int32_t vpw = 0;
        char *url = NULL, *cookies = NULL, *storage = NULL;
        size_t storage_len = 0;
        if (op == OP_LOAD) {
            if (read_full(rfd, &run_js, 1) != 0
             || read_full(rfd, &net, 1) != 0
             || read_full(rfd, &reader, 1) != 0
             || read_full(rfd, &dark, 1) != 0
             || read_full(rfd, &css, 1) != 0
             || read_full(rfd, &fid, 1) != 0
             || (fid & (uint8_t)~(TAB_FRAME_OPENER_BIT | 0x0fu)) != 0
             || run_js > 3 || read_full(rfd, &vpw, sizeof vpw) != 0) break;
            cs.preview = run_js >> 1;
            run_js &= 1u;
            cs.frame_id = fid & 0x0f;
            cs.has_opener = (fid & TAB_FRAME_OPENER_BIT) != 0;
            size_t ulen = 0;
            if (read_full(rfd, &ulen, sizeof ulen) != 0) break;
            if (ulen > TAB_MAX_URL) break; /* defensive: URLs are small */
            if (ulen == (size_t)-1) break;
            url = (char *)malloc(ulen + 1);
            if (url == NULL) break;
            if (ulen != 0 && read_full(rfd, url, ulen) != 0) { free(url); break; }
            url[ulen] = '\0';
            size_t cklen = 0;
            if (read_full(rfd, &cklen, sizeof cklen) != 0) { free(url); break; }
            if (cklen > TAB_MAX_URL * 8) { free(url); break; } /* defensive cap */
            if (cklen == (size_t)-1) { free(url); break; }
            cookies = (char *)malloc(cklen + 1);
            if (cookies == NULL) { free(url); break; }
            if (cklen != 0 && read_full(rfd, cookies, cklen) != 0) { free(cookies); free(url); break; }
            cookies[cklen] = '\0';
            if (read_full(rfd, &storage_len, sizeof storage_len) != 0) { free(cookies); free(url); break; }
            if (storage_len > TAB_MAX_STORAGE) { free(cookies); free(url); break; }
            if (storage_len != 0) {
                storage = (char *)malloc(storage_len);
                if (storage == NULL) { free(cookies); free(url); break; }
                if (read_full(rfd, storage, storage_len) != 0) {
                    free(storage); free(cookies); free(url); break;
                }
            }
            size_t idlen = 0;
            if (read_full(rfd, &idlen, sizeof idlen) != 0 || idlen >= sizeof cs.identity) {
                free(storage); free(cookies); free(url); break;
            }
            if (idlen != 0 && read_full(rfd, cs.identity, idlen) != 0) {
                free(storage); free(cookies); free(url); break;
            }
            cs.identity[idlen] = '\0';
            size_t fnlen = 0;
            if (read_full(rfd, &fnlen, sizeof fnlen) != 0 || fnlen > TAB_MAX_FRAME_NAMES) {
                free(storage); free(cookies); free(url); break;
            }
            static const char FN_HEAD[] = "null\nn\n\n";   /* the same message a later change arrives in */
            cs.frame_names[0] = '\0';
            if (fnlen != 0) {
                memcpy(cs.frame_names, FN_HEAD, sizeof FN_HEAD - 1);
                if (read_full(rfd, cs.frame_names + sizeof FN_HEAD - 1, fnlen) != 0) {
                    free(storage); free(cookies); free(url); break;
                }
                cs.frame_names[sizeof FN_HEAD - 1 + fnlen] = '\0';
            }
        }

        size_t len = 0;
        if (read_full(rfd, &len, sizeof len) != 0) { free(url); break; }
        if (len > TAB_MAX_INPUT) { free(url); break; } /* parent enforces; defensive */
        if (len == (size_t)-1) { free(url); break; }

        char *buf = (char *)malloc(len + 1);
        if (buf == NULL) { free(url); break; }
        if (len != 0 && read_full(rfd, buf, len) != 0) { free(buf); free(url); break; }
        buf[len] = '\0';

        if (op == OP_LOAD)                   child_handle_load(wfd, &cs, buf, len, run_js, net, reader, dark, css, (int)vpw, url, cookies, storage, storage_len);
        else if (op == OP_EVAL)              child_handle_eval(wfd, &cs, buf, len);
        else if (op == OP_DECODE_IMAGE)      child_handle_decode_image(wfd, buf, len);
        else /* OP_DECODE_IMAGE_DATA */      child_handle_decode_image_data(wfd, buf, len);
        free(buf);
        free(url);
        free(cookies);
        free(storage);
    }

    child_reset_page(&cs);
    shc_free(cs.sheets);
    cs.sheets = NULL;
    fb_buffer_free(&cs.log);
    _exit(0);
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

/* =========================== parent side ============================= */

struct tab {
    pid_t pid;
    int   req_fd;   /* parent writes requests here */
    int   resp_fd;  /* parent reads responses here */
    int   alive;
    int   reaped;   /* the child has been waited on; do not kill/wait again */
    /* Subresource (XHR/fetch) support: net_allowed gates whether the worker may issue
     * subresource requests this load (set per page: host in allow.conf AND js.conf);
     * css_allowed grants GET-only stylesheet fetches (Hito 27, the author-styles
     * opt-in); fetcher does the policy-checked fetch in the trusted parent. */
    int            net_allowed;
    int            css_allowed;
    int            in_op;           /* serving a post-load operation (tab_await_result) */
    /* background job (tab_tick_async / tab_geometry_async) */
    pthread_t      job_th;
    int            job_running;     /* the thread exists and is not yet joined */
    int            job_ready;       /* joined; result waits for tab_async_finish */
    int            job_is_tick;
    /* Lazy ticks (spec/tab.md): the opt-in, and whether the last view-carrying reply reached
     * the caller -- cleared by a load, a failed read and a discarded background result. */
    int            lazy_ticks;
    int            lazy_ok;
    int          (*cancel)(void *);  /* tab_set_cancel */
    void          *cancel_ctx;
    tab_preview_fn preview;          /* tab_set_preview */
    void          *preview_ctx;
    iq_item        job_in;           /* the input event a job delivers (job_kind JOB_INPUT) */
    int            lazy_asked;       /* the operation in flight may answer "unchanged" */
    int            job_elapsed;
    int32_t       *job_words;       /* geometry job: encoded table (owned until done) */
    size_t         job_nwords;
    tab_page       job_page;
    tab_status     job_st;
    int            job_efd;         /* completion eventfd (lazily created), -1 = none */
    int            in_async;        /* the serving thread is the job (no css sink) */
    int            op_budget_ms;    /* its network time budget (0 = default) */
    tab_fetch_fn   async_fetcher;   /* stable fetcher for deferred requests (may outlive the tab) */
    void          *async_fetcher_ctx;
    void         (*async_fetcher_free)(void *); /* non-NULL while the TAB (not a batch) owns ctx */
    int            batch_stable;    /* t->batch runs on the stable fetcher (abandonable) */
    int64_t        op_net_us;       /* network time spent in the current operation */
    int            viewport_w;    /* @media render width for the next load (0 => default) */
    int            frame_id;      /* iframe id for the next load (0 => top document) */
    int            has_opener;    /* next loads are a script-opened window (spec/popup_link.md) */
    char          *frame_names;   /* named windows the next iframe load can reach (owned) */
    char           identity[IDN_SERIAL_MAX]; /* idn_serialize text sent with every load ("" = default) */
    size_t         subreq_n;      /* subresources served during the last load */
    uint64_t       subreq_us;     /* wall time spent serving them (microseconds) */
    int            last_net_granted; /* the current page was loaded with net granted */
    char          *storage_in;    /* localStorage seed for the next load (owned) */
    size_t         storage_in_len;
    char          *page_url;      /* current page URL (owned): base that gates JS navigation */
    char          *cookies_in;   /* seeds document.cookie for the next load (owned) */
    sqb           *batch;        /* deferred subrequests in flight (spec/subreq_async.md), lazily made */
    size_t         batch_bytes;  /* reply bytes already handed to the worker from this batch */
    tab_fetch_fn   fetcher;
    tab_media_fn   media_dec;      /* video frames for drawImage(video) (spec/media_frames.md) */
    void          *fetcher_ctx;
    tab_css_sink_fn css_sink;    /* served-stylesheet observer, NULL = none */
    void          *css_sink_ctx;
};

/* A write to a dead child must not kill the parent with SIGPIPE. Idempotent;
 * no module-level mutable state of our own (the disposition is process-wide). */
static void ignore_sigpipe(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &sa, NULL);
}

static void tab_refresh_alive(tab *t) {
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

/* Read one length-prefixed owned field from the child, capped against
 * amplification. *out is NUL-terminated. */
static int read_field(int fd, char **out, size_t *out_len) {
    size_t n = 0;
    if (read_full(fd, &n, sizeof n) != 0) return -1;
    if (n > TAB_MAX_INPUT) return -1;
    if (n == (size_t)-1) return -1;
    char *buf = (char *)malloc(n + 1);
    if (buf == NULL) return -1;
    if (n != 0 && read_full(fd, buf, n) != 0) { free(buf); return -1; }
    buf[n] = '\0';
    *out = buf;
    *out_len = n;
    return 0;
}

/* Reads a display list serialised by write_view into a fresh pv_view. The run
 * count and each field are capped against amplification from a hostile child. */
static int read_view_raw(int fd, pv_view **out);
static int read_view(int fd, pv_view **out) {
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
    if (read_full(fd, &n, sizeof n) != 0) return -1;
    if (n > TAB_MAX_RUNS) return -1;

    pv_view *v = pv_new();
    if (v == NULL) return -1;

    for (size_t i = 0; i < n; ++i) {
        int32_t head[6];
        if (read_full(fd, head, sizeof head) != 0) { pv_free(v); return -1; }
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
        if (read_full(fd, a, sizeof a) != 0
         || read_full(fd, gtw, sizeof gtw) != 0
         || read_full(fd, b, sizeof b) != 0) {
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
            pv_set_input_placeholder(v, (ph == PV_PH_HIDDEN || (ph >= 0 && ph <= 0xffffff))
                                        ? (int)ph : PV_PH_THEME);
            if (ol > 0 && opts != NULL)
                pv_set_input_select_opts(v, opts);
        }
        if (kind == PV_IMAGE) {
            v->runs[v->count - 1].img_h_css = (b[60] & 1) != 0;
            v->runs[v->count - 1].img_inline = (b[60] & 2) != 0;
            v->runs[v->count - 1].img_lazy = (b[60] & 4) != 0;
        }
        free(opts);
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
            e.text_balance = (b[59] & 1) ? 1 : 0;
            /* A hostile worker's list is bounded like the cascade's own (anything
             * longer is not something css_style could have produced): fail closed
             * to the generic bucket. */
            if (fll > 0 && fll < sizeof e.font_list && fontl != NULL)
                memcpy(e.font_list, fontl, fll + 1);
            pv_set_text_ext(v, &e);
            v->runs[v->count - 1].ctl_bare = (b[59] & 2) ? 1 : 0;
            v->runs[v->count - 1].bg_inline = (b[59] & 4) ? 1 : 0;
            free(fontl);
            fontl = NULL;
            /* gradient text, 2026-07-19: already resolved at build time, so it
             * travels verbatim (block B tail) and lands via the direct setter. */
            {
                int gtc[4] = { (int)b[29], (int)b[30], (int)b[31], (int)b[32] };
                pv_set_grad_text(v, (int)b[27], (int)b[28], gtc);
            }
        }
        if (kind != PV_INPUT) {
            pv_set_emphasis(v, (int)bold, (int)italic);
            pv_set_indent(v, (int)indent);
            pv_set_color(v, (int)fg);
            pv_set_bgcolor(v, (int)bg);
            pv_set_text_style(v, (int)talign, (int)fscale, (int)fabs_flag, (int)lscale,
                              (int)deco);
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
    if (read_full(fd, &nb, sizeof nb) != 0) { pv_free(v); return -1; }
    if (nb > TAB_MAX_RUNS) { pv_free(v); return -1; }
    for (size_t bi = 0; bi < nb; ++bi) {
        int32_t f[TAB_WIRE_BOX_F_N];
        if (read_full(fd, f, sizeof f) != 0) { pv_free(v); return -1; }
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
            /* animation-duration, Phase R1. */
            .anim_duration_ms = f[68],
            /* filter, Phase R3 */
            .filter_blur = f[69], .filter_grayscale = f[70],
            /* background-position, R5a */
            .bg_pos_x = f[71], .bg_pos_y = f[72],
            /* radial gradient flag, R5c */
            .bg_grad_radial = f[73],
            /* animation iterations/timing, Phase R1b */
            .anim_iterations = f[78], .anim_timing = f[79],
            /* Phase R4: animation direction, fill-mode, delay */
            .anim_direction = f[80], .anim_fill_mode = f[81],
            .anim_delay_ms = f[82],
            /* Phase R1c: resolved @keyframes data */
            .anim_nkf = f[83],
            .anim_kf_pct = { f[84], f[85], f[86], f[87], f[88], f[89], f[90], f[91] },
            .anim_kf_val = { f[92], f[93], f[94], f[95], f[96], f[97], f[98], f[99] },
            /* Phase R1d: transform keyframe values */
            .anim_kf_tx = { f[100], f[101], f[102], f[103], f[104], f[105], f[106], f[107] },
            .anim_kf_ty = { f[108], f[109], f[110], f[111], f[112], f[113], f[114], f[115] },
            .anim_kf_sx = { f[116], f[117], f[118], f[119], f[120], f[121], f[122], f[123] },
            .anim_kf_sy = { f[124], f[125], f[126], f[127], f[128], f[129], f[130], f[131] },
            .anim_kf_rot = { f[132], f[133], f[134], f[135], f[136], f[137], f[138], f[139] },
            /* Phase R1e: background/foreground color keyframes */
            .anim_kf_bg = { f[140], f[141], f[142], f[143], f[144], f[145], f[146], f[147] },
            .anim_kf_fg = { f[148], f[149], f[150], f[151], f[152], f[153], f[154], f[155] },
            /* Phase R3b: expanded filter functions */
            .filter_brightness = f[156], .filter_contrast = f[157],
            .filter_sepia = f[158], .filter_invert = f[159],
            .filter_saturate = f[160], .filter_hue_rotate = f[161],
            /* M1.2c: skew + transform-origin */
            .transform_skx = f[162], .transform_sky = f[163],
            .transform_ox = f[164], .transform_oy = f[165],
            /* backdrop-filter blur, 2026-07-19 */
            .backdrop_blur = f[166],
            /* background alpha percent, 2026-07-19 */
            .bg_alpha = f[167],
            /* filter: drop-shadow, 2026-07-19 */
            .filter_drop_dx = f[168], .filter_drop_dy = f[169],
            .filter_drop_blur = f[170], .filter_drop_color = f[171],
            /* clip: rect() (P3) + explicit-height flag (Stage 2c), 2026-07-30 */
            .clip_top = f[172], .clip_right = f[173],
            .clip_bottom = f[174], .clip_left = f[175],
            .box_h_set = f[176],
            /* css display, 2026-07-30 */
            .display = f[177],
            /* <length-percentage> halves, 2026-08-12 */
            .box_l_pct = f[178], .box_r_pct = f[179],
            .box_min_w_pct = f[180],
            .pad_t_pct = f[181], .pad_r_pct = f[182],
            .pad_b_pct = f[183], .pad_l_pct = f[184],
            .inset_top_pct = f[185], .inset_right_pct = f[186],
            .inset_bottom_pct = f[187], .inset_left_pct = f[188],
            /* Multi-column container params, 2026-08-12. */
            .col_count = f[189], .col_width = f[190], .col_gap = f[191],
            .col_fill = f[192], .col_span = f[193],
            .col_rule_w = f[194], .col_rule_style = f[195],
            .col_rule_color = f[196],
            /* border-radius corners + percentage halves, 2026-08-12. */
            .border_radius_tr = f[197], .border_radius_br = f[198],
            .border_radius_bl = f[199],
            .radius_tl_pct = f[200], .radius_tr_pct = f[201],
            .radius_br_pct = f[202], .radius_bl_pct = f[203],
            /* translate() percentage halves, 2026-08-12. */
            .transform_tx_pct = f[204], .transform_ty_pct = f[205],
            /* line-clamp, 2026-08-12. */
            .line_clamp = f[206],
            /* The box's own vertical margins + UA identity, 2026-08-14. */
            .box_mt = f[207], .box_mb = f[208],
            .box_mt_pct = f[209], .box_mb_pct = f[210],
            .ua_tag = f[211], .font_px = f[212],
            /* background-position percentage halves + background-size pair. */
            .bg_pos_x_pct = f[213], .bg_pos_y_pct = f[214],
            .bg_size_w = f[215], .bg_size_h = f[216],
            .bg_size_w_pct = f[217], .bg_size_h_pct = f[218],
            .node_id = (dom_node_id)(uint32_t)f[219],
            .box_mw = f[220], .box_mw_pct = f[221],
            .box_min_w_set = (f[222] != 0),
            .line_align = (f[223] >= 0 && f[223] <= 8) ? f[223] : 0,
            .box_w_intrinsic = (f[224] != 0),
            .col_grow = (f[225] > 0 && f[225] <= CSS_LEN_MAX) ? f[225] : 0,
            .col_mauto = f[226] & (PV_MAUTO_TOP | PV_MAUTO_BOTTOM),
            .bsh_n = (f[227] >= 0 && f[227] <= PV_BSHADOW_LAYERS) ? f[227] : 0,
            .box_h_pct = (f[246] >= 0 && f[246] <= 100000) ? f[246] : 0,
            /* radial geometry from the confined worker: every field re-validated */
            .bg_rad_size = (f[247] >= 0 && f[247] <= 16 + 4) ? f[247] : 0,
            .bg_rad_cx = rad_len_ok(f[248], 500),
            .bg_rad_cy = rad_len_ok(f[249], 500),
            .bg_rad_rx = rad_len_ok(f[250], CG_LEN_UNSET),
            .bg_rad_ry = rad_len_ok(f[251], CG_LEN_UNSET),
            .canvas_bg = (f[252] == 1) ? 1 : 0,
            /* mask from the confined worker: counts and enums clamped, the layer words are
             * decoded defensively by cm_decode_layer */
            .mask_n = (f[253] >= 0 && f[253] <= 2) ? f[253] : 0,
            .mask_comp = (f[254] >= 0 && f[254] <= 3) ? f[254] : 0,
            .mask_clip = (f[255] >= 0 && f[255] <= 15) ? f[255] : 0,
            .mask_w = { f[256], f[257], f[258], f[259], f[260], f[261] },
            .mask_ref1 = (f[262] >= 0 && f[262] <= 1024) ? f[262] : 0,
            /* a percentage of the border box, saturated like every other per-mille half */
            .clip_top_pm = clip_pm_ok(f[263]), .clip_right_pm = clip_pm_ok(f[264]),
            .clip_bottom_pm = clip_pm_ok(f[265]), .clip_left_pm = clip_pm_ok(f[266]),
            .bg_clip = (f[267] == CSS_BGC_PADDING_BOX || f[267] == CSS_BGC_CONTENT_BOX) ? f[267] : 0,
        };
        /* mask image geometry from the confined worker: the enums are clamped here, the
         * lengths are bounded by bx_background_layer exactly like the background's. */
        for (int k = 0; k < PV_MASK_GEO_N; ++k) bd.mask_geo[k] = f[268 + k];
        bd.oof_inline = (f[278] != 0);
        if (bd.mask_geo[CSS_MG_REPEAT] < CSS_BGR_UNSET || bd.mask_geo[CSS_MG_REPEAT] > CSS_BGR_ROUND)
            bd.mask_geo[CSS_MG_REPEAT] = CSS_BGR_UNSET;
        if (bd.mask_geo[CSS_MG_SIZE] < 0 || bd.mask_geo[CSS_MG_SIZE] > CSS_BGS_CONTAIN)
            bd.mask_geo[CSS_MG_SIZE] = 0;
        for (int k = 0; k < (PV_BSHADOW_LAYERS - 1) * 6; ++k)
            bd.bsh_x[k / 6][k % 6] = f[228 + k];
        for (int k = 0; k < CSS_GRAD_STOPS_MAX; ++k)
            bd.bg_grad_pos[k] = (k < 4) ? f[74 + k] : -1;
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
        /* Phase R4: @keyframes animation name. */
        char *aname = NULL;
        size_t aname_len = 0;
        if (read_field(fd, &aname, &aname_len) != 0) { pv_free(v); return -1; }
        if (aname_len >= sizeof bd.anim_name) { free(aname); pv_free(v); return -1; }
        memcpy(bd.anim_name, aname, aname_len + 1);
        free(aname);
        if (pv_add_box_def(v, &bd) != PV_OK) { pv_free(v); return -1; }
    }

    /* Container table, mirroring write_view's emission exactly. */
    {
        size_t nc = 0;
        if (read_full(fd, &nc, sizeof nc) != 0) { pv_free(v); return -1; }
        if (nc > PV_MAX_CONTAINERS_WIRE) { pv_free(v); return -1; }
        for (size_t ci = 0; ci < nc; ++ci) {
            int32_t cf[30 + 3 * PV_GRID_TRACKS];
            if (read_full(fd, cf, sizeof cf) != 0) { pv_free(v); return -1; }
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
            cd.box_own       = (cf[k++] != 0) ? 1 : 0;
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
                cd.col_min[gk] = (m < 0) ? 0 : (m > CSS_LEN_MAX) ? CSS_LEN_MAX : m;
            }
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
        ssize_t rv = read_full(fd, view_hdr, sizeof view_hdr);
        if (rv == 0) {
            v->canvas_bg      = view_hdr[0];
            v->html_max_width  = view_hdr[1];
            v->html_margin_top = view_hdr[2];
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
    /* Canvas pixels: every size re-validated by pv_canvas_add; anything malformed fails the read. */
    {
        uint32_t nc = 0;
        if (read_full(fd, &nc, sizeof nc) != 0 || nc > FC_CANVAS_MAX_LIVE) { pv_free(v); return -1; }
        for (uint32_t i = 0; i < nc; ++i) {
            int32_t hdr[3];
            if (read_full(fd, hdr, sizeof hdr) != 0 || hdr[1] <= 0 || hdr[2] <= 0
                || (uint64_t)hdr[1] * (uint64_t)hdr[2] > (uint64_t)FC_CANVAS_MAX_PIXELS
                || (uint64_t)hdr[1] * (uint64_t)hdr[2] * 4u > (uint64_t)FC_CANVAS_VIEW_BYTES) {
                pv_free(v);
                return -1;
            }
            size_t bytes = (size_t)hdr[1] * (size_t)hdr[2] * 4u;
            uint8_t *buf = (uint8_t *)malloc(bytes);
            int bad = (buf == NULL || read_full(fd, buf, bytes) != 0
                       || pv_canvas_add(v, hdr[0], (uint32_t)hdr[1], (uint32_t)hdr[2], buf) != PV_OK);
            free(buf);
            if (bad) { pv_free(v); return -1; }
        }
    }

    *out = v;
    return 0;
}

/* Reads the console section written by write_console into out (a zero-initialised
 * fb_buffer). Bounds the entry count and each length against amplification from a
 * hostile child, mirroring the buffer's own caps. */
static int read_console(int fd, fb_buffer *out) {
    int32_t n = 0;
    if (read_full(fd, &n, sizeof n) != 0) return -1;
    if (n < 0 || (size_t)n > FB_MAX_ENTRIES) return -1;
    for (int32_t i = 0; i < n; ++i) {
        int32_t level = 0, line = 0, col = 0;
        size_t  flen = 0, elen = 0;
        if (read_full(fd, &level, sizeof level) != 0
         || read_full(fd, &line, sizeof line) != 0
         || read_full(fd, &col, sizeof col) != 0
         || read_full(fd, &flen, sizeof flen) != 0) return -1;
        if (flen > FB_MAX_FILE_BYTES) return -1;
        if (flen == (size_t)-1) return -1;
        char *file = NULL;
        if (flen != 0) {
            file = (char *)malloc(flen + 1);
            if (file == NULL) return -1;
            if (read_full(fd, file, flen) != 0) { free(file); return -1; }
            file[flen] = '\0';
        }
        if (read_full(fd, &elen, sizeof elen) != 0) { free(file); return -1; }
        if (elen > FB_MAX_ENTRY_BYTES) { free(file); return -1; }
        char *txt = NULL;
        if (elen != 0) {
            txt = (char *)malloc(elen);
            if (txt == NULL) { free(file); return -1; }
            if (read_full(fd, txt, elen) != 0) { free(txt); free(file); return -1; }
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
static int write_op(tab *t, uint8_t op) {
    uint8_t b[2] = { OP_LAZY, op };
    t->lazy_asked = (t->lazy_ticks && t->lazy_ok);
    return write_full(t->req_fd, t->lazy_asked ? b : b + 1, t->lazy_asked ? 2 : 1);
}

/* Sends [op][len][payload]; classifies a transport failure as dead vs io. */
static tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len) {
    if (write_full(t->req_fd, &op, 1) != 0
     || write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && write_full(t->req_fd, payload, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return TAB_OK;
}

static tab_status io_failure(tab *t) {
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

/* An idle worker waiting for the next tab_open (spec/tab.md "Worker de repuesto"). */
typedef struct {
    int req_w;    /* parent's write end of the worker's request pipe */
    int resp_r;   /* parent's read end of its response pipe */
    pid_t pid;
} tab_spawned;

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
    if (read_full(sp->resp_r, &hs, 1) != 0 || hs != TAB_READY) {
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

void tab_set_media_decoder(tab *t, tab_media_fn fn) {
    if (t != NULL) t->media_dec = fn;
}

void tab_set_fetcher(tab *t, tab_fetch_fn fn, void *ctx) {
    if (t == NULL) return;
    t->fetcher = fn;
    t->fetcher_ctx = ctx;
}

static void tab_retire_batch(tab *t) {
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

void tab_set_cookies(tab *t, const char *cookies) {
    if (t == NULL) return;
    free(t->cookies_in);
    t->cookies_in = (cookies != NULL && cookies[0] != '\0') ? strdup(cookies) : NULL;
}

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
static int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                           const char *rctype, const char *rhdrs, int ms) {
    if (!ok) { status = 0; rlen = 0; }                       /* refused/failed: fail-closed */
    if (rlen > TAB_MAX_SUBRESOURCE) { rlen = 0; status = 0; } /* defensive cap */
    size_t clen = (ok && rctype != NULL) ? strlen(rctype) : 0;
    if (clen > 256) clen = 256;
    int32_t st32 = (int32_t)status;
    int wok = (write_full(t->req_fd, &st32, sizeof st32) == 0
            && write_full(t->req_fd, &rlen, sizeof rlen) == 0
            && (rlen == 0 || write_full(t->req_fd, rbody, rlen) == 0)
            && write_full(t->req_fd, &clen, sizeof clen) == 0
            && (clen == 0 || write_full(t->req_fd, rctype, clen) == 0));
    size_t xlen = (ok && rhdrs != NULL) ? strlen(rhdrs) : 0;
    if (xlen > SF_RESPONSE_HEADERS_MAX) xlen = 0;
    int32_t ms32 = (int32_t)(ms < 0 ? 0 : ms);
    return (wok && write_full(t->req_fd, &xlen, sizeof xlen) == 0
               && (xlen == 0 || write_full(t->req_fd, rhdrs, xlen) == 0)
               && write_full(t->req_fd, &ms32, sizeof ms32) == 0) ? 0 : -1;
}

/* The one place a subrequest reaches the fetcher, on the calling thread: the sanitized request
 * headers are published (thread-local) for the call and the response headers the fetcher reports
 * are captured into *out_hdrs (malloc'd). The worker is untrusted: its header block is re-filtered
 * here. Returns 1 when the fetch succeeded. */
static int tab_fetch_with(tab_fetch_fn fn, void *fctx, const char *method, const char *url,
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
    int ok = (fn != NULL && url != NULL && url[0] != '\0'
              && fn(fctx, method, url, body, blen, status, rbody, rlen, rctype) == 0);
    g_inflight_headers = NULL;
    g_inflight_active = 0;
    *out_hdrs = g_inflight_resp;      /* ownership moves to the caller */
    g_inflight_resp = NULL;
    return ok;
}

static int tab_fetch_one(tab *t, const char *method, const char *url, const char *body, size_t blen,
                         const char *rawh, int *status, char **rbody, size_t *rlen,
                         char **rctype, char **out_hdrs) {
    return tab_fetch_with(t->fetcher, t->fetcher_ctx, method, url, body, blen, rawh,
                          status, rbody, rlen, rctype, out_hdrs);
}

/* Reads the fields of one subrequest frame. */
static int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
                                  char **rawh, size_t *hlen) {
    size_t mlen = 0, ulen = 0;
    *method = *url = *body = *rawh = NULL;
    if (read_field(t->resp_fd, method, &mlen) != 0) return -1;
    if (read_field(t->resp_fd, url, &ulen) != 0) { free(*method); return -1; }
    if (read_field(t->resp_fd, body, blen) != 0) { free(*method); free(*url); return -1; }
    if (read_field(t->resp_fd, rawh, hlen) != 0) { free(*method); free(*url); free(*body); return -1; }
    return 0;
}

static int64_t tab_op_budget_us(const tab *t) {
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
static int tab_serve_subreq(tab *t, int net_granted, int css_granted) {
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
    if (!over && tab_subreq_permitted(net_granted, css_granted, method))
        ok = tab_fetch_one(t, method, url, body, blen, hlen <= RP_HDR_MAX_BYTES ? rawh : NULL,
                           &status, &rbody, &rlen, &rctype, &rhdrs);
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000
                                + (f1.tv_nsec - f0.tv_nsec) / 1000;
    tab_note_css_served(t, ok, status, url, rbody, rlen, rctype);
    int wr = tab_write_reply(t, ok, status, rbody, rlen, rctype, rhdrs,
                             (int)((f1.tv_sec - f0.tv_sec) * 1000L + (f1.tv_nsec - f0.tv_nsec) / 1000000L));
    free(method); free(url); free(body); free(rawh); free(rbody); free(rctype); free(rhdrs);
    return wr;
}

/* The fetch of one deferred request, on a batch thread. The thread-local in-flight state of
 * tab_fetch_one is per thread, so overlapping requests never see each other's headers. */
/* The stable fetcher a batch owns (tab_set_async_fetcher): its requests may outlive the tab. */
typedef struct tab_net_fn { tab_fetch_fn fn; void *ctx; void (*free_ctx)(void *); } tab_net_fn;

static void tab_net_fn_free(void *p) {
    tab_net_fn *nf = (tab_net_fn *)p;
    if (nf == NULL) return;
    if (nf->free_ctx != NULL) nf->free_ctx(nf->ctx);
    free(nf);
}

static int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
                          sqb_res *out) {
    out->ok = ok; out->status = status;
    out->body = rbody; out->body_len = rlen; out->ctype = rctype; out->resp_headers = rhdrs;
    if (!ok) { free(rbody); free(rctype); free(rhdrs); memset(out, 0, sizeof *out); }
    return ok ? 0 : -1;
}

static int tab_batch_run_stable(void *vn, const sqb_req *rq, sqb_res *out) {
    const tab_net_fn *nf = (const tab_net_fn *)vn;
    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = tab_fetch_with(nf->fn, nf->ctx, rq->method, rq->url, rq->body, rq->body_len,
                            rq->headers, &status, &rbody, &rlen, &rctype, &rhdrs);
    return tab_batch_fill(ok, status, rbody, rlen, rctype, rhdrs, out);
}

static int tab_batch_run(void *vt, const sqb_req *rq, sqb_res *out) {
    tab *t = (tab *)vt;
    int status = 0; char *rbody = NULL; size_t rlen = 0; char *rctype = NULL, *rhdrs = NULL;
    int ok = tab_fetch_one(t, rq->method, rq->url, rq->body, rq->body_len, rq->headers,
                           &status, &rbody, &rlen, &rctype, &rhdrs);
    return tab_batch_fill(ok, status, rbody, rlen, rctype, rhdrs, out);
}

/* The batch, created on first use: with a stable fetcher it owns a copy of the pair and its
 * requests may be abandoned; without one it runs through the tab and is always joined. */
static sqb *tab_batch(tab *t) {
    if (t->batch != NULL) return t->batch;
    if (t->async_fetcher != NULL) {
        tab_net_fn *nf = (tab_net_fn *)calloc(1, sizeof *nf);
        if (nf == NULL) return NULL;
        nf->fn = t->async_fetcher;
        nf->ctx = t->async_fetcher_ctx;
        nf->free_ctx = t->async_fetcher_free;
        t->batch = sqb_new_owned(TAB_ASYNC_THREADS, tab_batch_run_stable, nf, tab_net_fn_free);
        if (t->batch == NULL) { free(nf); return NULL; }
        t->batch_stable = 1;
        t->async_fetcher_free = NULL;        /* the batch owns ctx now */
    } else {
        t->batch = sqb_new(TAB_ASYNC_THREADS, tab_batch_run, t);
        t->batch_stable = 0;
    }
    return t->batch;
}

/* TAG_SUBREQ_ASYNC: reads and gates the frame like tab_serve_subreq, then starts the fetch on a
 * batch thread and goes back to reading frames; the reply is written at TAG_NETWAIT. A frame the
 * batch cannot take is queued as a refusal when it can, and otherwise ends the load (the worker
 * counts replies, so silently dropping one would desync the protocol). */
static int tab_submit_async(tab *t, int net_granted, int css_granted) {
    size_t blen = 0, hlen = 0;
    char *method, *url, *body, *rawh;
    if (tab_read_subreq_fields(t, &method, &url, &body, &blen, &rawh, &hlen) != 0) return -1;
    (void)tab_batch(t);
    int rc = -1;
    if (t->batch != NULL) {
        int over = t->in_op && t->op_net_us >= tab_op_budget_us(t);
        int refused = over || !tab_subreq_permitted(net_granted, css_granted, method)
                      || t->fetcher == NULL || url[0] == '\0' || hlen > RP_HDR_MAX_BYTES;
        char hdrs[RP_HDR_MAX_BYTES + 1];
        hdrs[0] = '\0';
        if (!refused && rawh != NULL) (void)rp_sanitize_request_headers(rawh, hdrs, sizeof hdrs);
        sqb_req rq = { method, url, body, blen, hdrs };
        rc = sqb_submit(t->batch, refused, &rq);
    }
    free(method); free(url); free(body); free(rawh);
    return rc;
}

/* TAG_NETWAIT [wait_ms:uint32]: waits up to wait_ms (everything, without a stable fetcher) and writes [k:uint32] plus, per
 * FINISHED request, [pos:uint32] + its reply; the rest keeps running (spec/subreq_async.md,
 * "Entrega con plazo"). The operation's network time is the wall
 * time of the wait, not the sum of the requests. */
static int tab_serve_netwait(tab *t) {
    int rc = 0;
    uint32_t wait_ms = 0;
    if (read_full(t->resp_fd, &wait_ms, sizeof wait_ms) != 0) return -1;
    long wait = (long)(wait_ms > (uint32_t)SF_DEFAULT_TIMEOUT_MS ? (uint32_t)SF_DEFAULT_TIMEOUT_MS : wait_ms);
    struct timespec f0, f1;
    size_t idx[SQB_MAX_JOBS];
    clock_gettime(CLOCK_MONOTONIC, &f0);
    /* Without a stable fetcher nothing may outlive the load's fetcher: wait for everything. */
    if (!t->batch_stable) sqb_wait_all(t->batch);
    size_t n = sqb_wait_ready(t->batch, t->batch_stable ? wait : 0, idx, SQB_MAX_JOBS);
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000
                                + (f1.tv_nsec - f0.tv_nsec) / 1000;
    uint32_t k32 = (uint32_t)n;
    if (write_full(t->req_fd, &k32, sizeof k32) != 0) return -1;
    for (size_t i = 0; i < n && rc == 0; ++i) {
        uint32_t pos = (uint32_t)(idx[i] - i);   /* its index once the earlier ones left */
        if (write_full(t->req_fd, &pos, sizeof pos) != 0) return -1;
        const sqb_res *r = sqb_result(t->batch, idx[i]);
        int ok = r->ok;
        if (ok && t->batch_bytes + r->body_len > TAB_MAX_BATCH_BYTES) ok = 0;   /* anti-amplification */
        if (ok) t->batch_bytes += r->body_len;
        rc = tab_write_reply(t, ok, r->status, r->body, r->body_len, r->ctype, r->resp_headers, r->elapsed_ms);
    }
    sqb_remove(t->batch, idx, n);
    return rc;
}

/* TAG_MEDIA: decodes the worker's media bytes only on a load the parent granted network to and
 * with a decoder installed; otherwise answers zero frames (the protocol stays in step). */
static int tab_serve_media(tab *t, int net_granted) {
    size_t len = 0;
    if (read_full(t->resp_fd, &len, sizeof len) != 0 || len == 0 || len > MF_MAX_INPUT) return -1;
    uint8_t *b = (uint8_t *)malloc(len);
    if (b == NULL || read_full(t->resp_fd, b, len) != 0) { free(b); return -1; }
    mf_set fr;
    mf_init(&fr);
    int over = t->in_op && t->op_net_us >= tab_op_budget_us(t);
    struct timespec f0, f1;
    clock_gettime(CLOCK_MONOTONIC, &f0);
    if (net_granted && !over && t->media_dec != NULL && t->media_dec(b, len, &fr) != 0) mf_free(&fr);
    clock_gettime(CLOCK_MONOTONIC, &f1);
    if (t->in_op) t->op_net_us += (int64_t)(f1.tv_sec - f0.tv_sec) * 1000000 + (f1.tv_nsec - f0.tv_nsec) / 1000;
    free(b);
    int rc = mf_write(fd_write_io, &t->req_fd, &fr);
    mf_free(&fr);
    return rc;
}

static int tab_take_preview(tab *t) {
    char *title = NULL;
    size_t tl = 0;
    pv_view *v = NULL;
    if (read_field(t->resp_fd, &title, &tl) != 0 || read_view(t->resp_fd, &v) != 0) {
        free(title);
        return -1;
    }
    if (t->preview != NULL) t->preview(t->preview_ctx, title, v);
    else { free(title); pv_free(v); }
    return 0;
}

/* Serves the frame kinds the worker may send while it runs: 1 = served, 0 = not a subrequest
 * tag, -1 = pipe/protocol error. */
static int tab_serve_tag(tab *t, uint8_t tag, int net_granted, int css_granted) {
    if (tag == TAG_SUBREQ)       return tab_serve_subreq(t, net_granted, css_granted) == 0 ? 1 : -1;
    if (tag == TAG_SUBREQ_ASYNC) return tab_submit_async(t, net_granted, css_granted) == 0 ? 1 : -1;
    if (tag == TAG_NETWAIT)      return tab_serve_netwait(t) == 0 ? 1 : -1;
    if (tag == TAG_PREVIEW)      return tab_take_preview(t) == 0 ? 1 : -1;
    if (tag == TAG_MEDIA)        return tab_serve_media(t, net_granted) == 0 ? 1 : -1;
    return 0;
}

/* A new load abandons whatever the previous page left in flight. */
static void tab_batch_discard(tab *t) {
    if (t->batch != NULL) {
        if (t->batch_stable) sqb_abandon(t->batch);   /* a hung request never holds the next load */
        else sqb_reset(t->batch);                     /* it runs through this tab: join it */
    }
    t->batch_bytes = 0;
}

static void hist_ops_free(tab_hist_op *ops, size_t n) {
    if (ops == NULL) return;
    for (size_t i = 0; i < n; ++i) free(ops[i].url);
    free(ops);
}

/* Parses the worker's "K url\n" history lines into owned ops, keeping only those
 * whose kind is P/R and whose URL is the same-origin target of itself against the
 * page URL (url_history_target: the parent's own re-check, Zero Trust -- a
 * compromised worker cannot spoof another origin into the URL bar). Bounded by
 * TAB_MAX_HIST_OPS. Returns 0, or -1 on OOM. */
static int parse_hist_ops(const char *page_url, const char *s, size_t n,
                          tab_hist_op **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    if (s == NULL || n == 0 || page_url == NULL) return 0;
    tab_hist_op *ops = (tab_hist_op *)calloc(TAB_MAX_HIST_OPS, sizeof *ops);
    if (ops == NULL) return -1;
    size_t k = 0;
    char chk[URL_MAX_LEN];
    for (size_t i = 0; i < n && k < TAB_MAX_HIST_OPS; ) {
        size_t e = i;
        while (e < n && s[e] != '\n') ++e;
        size_t len = e - i;
        if (len >= 3 && (s[i] == 'P' || s[i] == 'R') && s[i + 1] == ' '
            && len - 2 < sizeof chk) {
            memcpy(chk, s + i + 2, len - 2);
            chk[len - 2] = '\0';
            char tgt[URL_MAX_LEN];
            if (url_history_target(page_url, chk, tgt, sizeof tgt) == URL_OK
                && strcmp(tgt, chk) == 0) {
                ops[k].replace = (s[i] == 'R');
                ops[k].url = strdup(chk);
                if (ops[k].url == NULL) { hist_ops_free(ops, k); return -1; }
                ++k;
            }
        }
        i = e + 1;
    }
    if (k == 0) { free(ops); return 0; }
    *out = ops;
    *nout = k;
    return 0;
}

/* Reads the history block of a response (see write_history). The ops are owned by
 * the caller (hist_ops_free on a later failure, else moved into the tab_page). */
static tab_status read_history(tab *t, const char *page_url, tab_hist_op **hist,
                               size_t *nhist, int *go) {
    char *ops = NULL;
    size_t n = 0;
    int32_t g = 0;
    *hist = NULL; *nhist = 0; *go = 0;
    if (read_field(t->resp_fd, &ops, &n) != 0) return io_failure(t);
    if (read_full(t->resp_fd, &g, sizeof g) != 0) { free(ops); return io_failure(t); }
    if (n > TAB_MAX_HIST_BYTES) { free(ops); return io_failure(t); }
    int rc = parse_hist_ops(page_url, ops, n, hist, nhist);
    free(ops);
    if (rc != 0) return TAB_ERR_OOM;
    *go = (int)g;
    return TAB_OK;
}

/* HTML 6.4.2 activation-triggering input events: only these let a page open a
 * window. A timer, a load, a focus or a mouse move never do. */
static int is_activation_event(const char *type) {
    static const char *const k[] = { "click", "keydown", "mousedown", "mouseup",
                                     "pointerdown", "pointerup", "touchend" };
    if (type == NULL) return 0;
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i)
        if (strcmp(type, k[i]) == 0) return 1;
    return 0;
}

static void open_urls_free(char **u, size_t n) {
    if (u == NULL) return;
    for (size_t i = 0; i < n; ++i) free(u[i]);
    free(u);
}

static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
                         char **frag_out);

/* Reads the window.open block (see write_opens): "token\turl" lines. Targets survive only when
 * the operation was a user gesture, each gated exactly like a JS navigation; "" is about:blank
 * (spec/popup_link.md). Outside a gesture (or when the gate refuses the target) the WindowProxy
 * token lands in dropped[], so the caller can tell the page its window is closed. A token
 * outside 0..65535 or a line without one drops the line. */
static tab_status read_opens(tab *t, const char *page_url, int gesture,
                             char ***urls, int *tokens, size_t *nurl,
                             int *dropped, size_t *ndropped) {
    *urls = NULL;
    *nurl = 0;
    *ndropped = 0;
    char *o = NULL;
    size_t n = 0;
    if (read_field(t->resp_fd, &o, &n) != 0) return io_failure(t);
    if (n > TAB_MAX_OPEN_BYTES) { free(o); return io_failure(t); }
    if (n == 0) { free(o); return TAB_OK; }
    char **out = (char **)calloc(TAB_MAX_OPENS, sizeof *out);
    if (out == NULL) { free(o); return TAB_ERR_OOM; }
    size_t k = 0;
    for (size_t i = 0; i < n && k < TAB_MAX_OPENS && *ndropped < TAB_MAX_OPENS; ) {
        size_t e = i;
        while (e < n && o[e] != '\n') ++e;
        if (e < n) o[e] = '\0';   /* read_field already NUL-terminates o[n] */
        long tok = -1;
        size_t u = i;
        if (u < e && o[u] >= '0' && o[u] <= '9') {
            tok = 0;
            while (u < e && o[u] >= '0' && o[u] <= '9' && tok <= 65535) tok = tok * 10 + (o[u++] - '0');
        }
        if (tok >= 0 && tok <= 65535 && u < e && o[u] == '\t') {
            ++u;
            char *g = NULL;
            if (gesture) {
                int oom = 0;
                char *gfrag = NULL;
                g = (e > u) ? gate_js_nav(page_url, o + u, e - u, &oom, &gfrag) : strdup("");
                free(gfrag);
                if (oom || (e == u && g == NULL)) { open_urls_free(out, k); free(o); return TAB_ERR_OOM; }
            }
            if (g != NULL) { tokens[k] = (int)tok; out[k++] = g; }
            else if (tok > 0) dropped[(*ndropped)++] = (int)tok;
        }
        i = e + 1;
    }
    free(o);
    if (k == 0) { free(out); return TAB_OK; }
    *urls = out;
    *nurl = k;
    return TAB_OK;
}

static void ws_ops_free(tab_ws_op *ops, size_t n) {
    if (ops == NULL) return;
    for (size_t i = 0; i < n; ++i) free(ops[i].data);
    free(ops);
}

/* Reads the WebSocket block (see write_ws), bounded by JT_WS_MAX_OPS ops and
 * JT_WS_MAX_BYTES of payload. Kept only for a load the parent granted net (trusted);
 * otherwise read and discarded -- a compromised worker cannot open a socket. */
static tab_status read_ws(tab *t, tab_ws_op **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    int32_t cnt = 0;
    if (read_full(t->resp_fd, &cnt, sizeof cnt) != 0) return io_failure(t);
    if (cnt < 0 || (size_t)cnt > JT_WS_MAX_OPS) return io_failure(t);
    if (cnt == 0) return TAB_OK;
    tab_ws_op *ops = (tab_ws_op *)calloc((size_t)cnt, sizeof *ops);
    if (ops == NULL) return TAB_ERR_OOM;
    size_t bytes = 0, k = 0;
    for (int32_t i = 0; i < cnt; ++i) {
        int32_t kind = 0, id = 0;
        size_t len = 0;
        if (read_full(t->resp_fd, &kind, sizeof kind) != 0
         || read_full(t->resp_fd, &id, sizeof id) != 0
         || read_full(t->resp_fd, &len, sizeof len) != 0
         || len > JT_WS_MAX_BYTES - bytes) {
            ws_ops_free(ops, k);
            return io_failure(t);
        }
        char *d = (char *)malloc(len + 1);
        if (d == NULL) { ws_ops_free(ops, k); return TAB_ERR_OOM; }
        if (len != 0 && read_full(t->resp_fd, d, len) != 0) {
            free(d); ws_ops_free(ops, k);
            return io_failure(t);
        }
        d[len] = '\0';
        bytes += len;
        if (kind < TAB_WS_OPEN || kind > TAB_WS_FORM_POST || !t->last_net_granted) {
            free(d);
            continue;
        }
        ops[k].kind = kind; ops[k].id = id; ops[k].data = d; ops[k].len = len;
        ++k;
    }
    if (k == 0) { free(ops); return TAB_OK; }
    *out = ops;
    *nout = k;
    return TAB_OK;
}

/* Reads the localStorage block (see write_storage). The snapshot is kept only for a
 * trusted load and only when it passes wst_decode_check (the worker is hostile). */
static tab_status read_storage(tab *t, char **out, size_t *nout) {
    *out = NULL;
    *nout = 0;
    int32_t dirty = 0;
    size_t len = 0;
    if (read_full(t->resp_fd, &dirty, sizeof dirty) != 0
     || read_full(t->resp_fd, &len, sizeof len) != 0) return io_failure(t);
    if (len > TAB_MAX_STORAGE) return io_failure(t);
    if (len == 0) return TAB_OK;
    char *b = (char *)malloc(len);
    if (b == NULL) return TAB_ERR_OOM;
    if (read_full(t->resp_fd, b, len) != 0) { free(b); return io_failure(t); }
    if (!dirty || !t->last_net_granted || wst_decode_check(b, len) != 0) {
        free(b);
        return TAB_OK;
    }
    *out = b;
    *nout = len;
    return TAB_OK;
}

/* Reads the scroll block of a response (see write_scroll) into out->scroll /
 * out->scroll_handles. Every field is range-checked (srq_decode): a bad record is a desync,
 * the worker is treated as compromised. */
static tab_status read_scroll(tab *t, tab_page *out) {
    int32_t rec[SRQ_WIRE_N];
    srq_req r;
    if (read_full(t->resp_fd, rec, sizeof rec) != 0) return io_failure(t);
    if (srq_decode(rec, ANC_MAX_HANDLES, &r) != 0) return io_failure(t);
    dom_node_id *h = NULL;
    if (r.n != 0) {
        int32_t *hv = (int32_t *)calloc(r.n, sizeof *hv);
        h = (dom_node_id *)calloc(r.n, sizeof *h);
        if (hv == NULL || h == NULL || read_full(t->resp_fd, hv, r.n * sizeof *hv) != 0) {
            free(hv); free(h);
            return io_failure(t);   /* the reply cannot be drained: resync by death */
        }
        for (size_t i = 0; i < r.n; ++i) h[i] = (dom_node_id)hv[i];
        free(hv);
    }
    out->scroll = r;
    out->scroll_handles = h;
    return TAB_OK;
}

/* Gates a raw JS navigation request against the page URL in the trusted parent
 * (Zero Trust: a compromised worker cannot drive the browser off-policy): ln_resolve
 * allows only https / a local file under a local base; a downgrade, a foreign scheme
 * or a same-document fragment yields no navigation. Returns an owned target, NULL
 * for none; *oom is set when the copy failed. */
static char *gate_js_nav(const char *page_url, const char *navreq, size_t nlen, int *oom,
                         char **frag_out) {
    *oom = 0;
    *frag_out = NULL;
    if (nlen == 0 || page_url == NULL || navreq == NULL) return NULL;
    ln_result ln;
    if (ln_resolve(page_url, navreq, &ln) != LN_OK) return NULL;
    int has_frag = (memchr(navreq, '#', nlen) != NULL);
    if (ln.action != LN_NAVIGATE && !(ln.action == LN_SAME_DOCUMENT && has_frag)) return NULL;
    if (has_frag) {   /* spec/anchor.md 3b: the fragment is data for the caller */
        *frag_out = strdup(ln.fragment);
        if (*frag_out == NULL) { *oom = 1; return NULL; }
    }
    if (ln.action != LN_NAVIGATE) return NULL;
    char buf[LN_MAX_TARGET + LN_MAX_FRAGMENT + 1];
    int n = has_frag ? snprintf(buf, sizeof buf, "%s#%s", ln.target, ln.fragment)
                     : snprintf(buf, sizeof buf, "%s", ln.target);
    char *nav = (n >= 0 && (size_t)n < sizeof buf) ? strdup(buf) : strdup(ln.target);
    if (nav == NULL) { *oom = 1; free(*frag_out); *frag_out = NULL; }
    return nav;
}

tab_status tab_load(tab *t, const char *html, size_t len, tab_page *out) {
    return tab_load_ex(t, html, len, 0, out); /* JS off by default */
}

void tab_set_preview(tab *t, tab_preview_fn fn, void *ctx) {
    if (t == NULL) return;
    t->preview = fn;
    t->preview_ctx = ctx;
}

void tab_set_cancel(tab *t, int (*cancelled)(void *ctx), void *ctx) {
    if (t == NULL) return;
    t->cancel = cancelled;
    t->cancel_ctx = ctx;
}

/* Waits for the worker's next frame while the load may still be wanted; -1 = cancelled. */
#define TAB_CANCEL_POLL_MS 100
static int wait_reply(tab *t) {
    if (t->cancel == NULL || (tl_rbuf.fd == t->resp_fd && tl_rbuf.pos < tl_rbuf.len)) return 0;
    for (;;) {
        if (t->cancel(t->cancel_ctx)) {
            if (!t->reaped) kill(t->pid, SIGKILL);
            return -1;
        }
        struct pollfd p = { t->resp_fd, POLLIN, 0 };
        if (poll(&p, 1, TAB_CANCEL_POLL_MS) != 0) return 0;   /* a frame, or an error read_full reports */
    }
}

tab_status tab_load_ex(tab *t, const char *html, size_t len, int run_js, tab_page *out) {
    return tab_load_full(t, html, len, NULL, run_js, 0, 0, out);
}

tab_status tab_load_full(tab *t, const char *html, size_t len, const char *page_url,
                         int run_js, int reader, int prefers_dark, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL || html == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;
    size_t ulen = (page_url != NULL) ? strlen(page_url) : 0;
    if (ulen > TAB_MAX_URL) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    tab_batch_discard(t);
    t->lazy_ok = 0;

    /* OP_LOAD framing: [op][run_js:1][net:1][reader:1][dark:1][css:1][frame:1][vpw:4][url_len][url]
     * [ck_len][cookies][st_len][storage][id_len][identity][fn_len][frame names][len][html] (the flags, viewport width, URL and cookie seed
     * precede the payload so the html stays zero-copy). net grants XHR/fetch and is only
     * meaningful with JS on; css grants GET-only external stylesheet fetches (Hito 27);
     * vpw is the @media render width; cookies seed document.cookie for a trusted host. */
    uint8_t op = OP_LOAD, jflag = run_js ? (uint8_t)(t->preview != NULL ? 3 : 1) : 0,   /* bit 1: preview */
            nflag = (run_js && t->net_allowed) ? 1 : 0,
            rflag = reader ? 1 : 0, dflag = prefers_dark ? 1 : 0,
            cflag = t->css_allowed ? 1 : 0,
            fflag = (uint8_t)(((nflag && t->frame_id > 0 && t->frame_id <= 15) ? t->frame_id : 0)
                              | ((nflag && t->has_opener) ? TAB_FRAME_OPENER_BIT : 0));
    int32_t vpw = (int32_t)t->viewport_w;
    const char *ck = (nflag && t->cookies_in != NULL) ? t->cookies_in : "";
    size_t cklen = strlen(ck);
    /* localStorage seed: a trusted load only (the worker also re-checks net). */
    size_t stlen = (nflag && t->storage_in != NULL) ? t->storage_in_len : 0;
    size_t idlen = strlen(t->identity);
    size_t fnlen = (nflag && t->frame_names != NULL) ? strlen(t->frame_names) : 0;
    if (write_full(t->req_fd, &op, 1) != 0
     || write_full(t->req_fd, &jflag, 1) != 0
     || write_full(t->req_fd, &nflag, 1) != 0
     || write_full(t->req_fd, &rflag, 1) != 0
     || write_full(t->req_fd, &dflag, 1) != 0
     || write_full(t->req_fd, &cflag, 1) != 0
     || write_full(t->req_fd, &fflag, 1) != 0
     || write_full(t->req_fd, &vpw, sizeof vpw) != 0
     || write_full(t->req_fd, &ulen, sizeof ulen) != 0
     || (ulen != 0 && write_full(t->req_fd, page_url, ulen) != 0)
     || write_full(t->req_fd, &cklen, sizeof cklen) != 0
     || (cklen != 0 && write_full(t->req_fd, ck, cklen) != 0)
     || write_full(t->req_fd, &stlen, sizeof stlen) != 0
     || (stlen != 0 && write_full(t->req_fd, t->storage_in, stlen) != 0)
     || write_full(t->req_fd, &idlen, sizeof idlen) != 0
     || (idlen != 0 && write_full(t->req_fd, t->identity, idlen) != 0)
     || write_full(t->req_fd, &fnlen, sizeof fnlen) != 0
     || (fnlen != 0 && write_full(t->req_fd, t->frame_names, fnlen) != 0)
     || write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && write_full(t->req_fd, html, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    t->last_net_granted = nflag;
    free(t->page_url);
    t->page_url = (ulen != 0) ? strdup(page_url) : NULL;

    /* While the worker runs the page's scripts it may issue subresource (XHR/fetch)
     * requests, each a TAG_SUBREQ frame the trusted parent services in policy. Loop
     * until TAG_RESULT, which precedes the page result. */
    t->subreq_n = 0;
    t->subreq_us = 0;
    for (;;) {
        uint8_t tag = 0;
        if (wait_reply(t) != 0 || read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) break;
        struct timespec s0, s1;
        clock_gettime(CLOCK_MONOTONIC, &s0);
        if (tab_serve_tag(t, tag, nflag, cflag) != 1) return io_failure(t);   /* desync / pipe error */
        clock_gettime(CLOCK_MONOTONIC, &s1);
        int64_t d = (int64_t)(s1.tv_sec - s0.tv_sec) * 1000000
                  + (s1.tv_nsec - s0.tv_nsec) / 1000;
        if (d > 0) t->subreq_us += (uint64_t)d;
        ++t->subreq_n;
    }

    int32_t ok = 0;
    if (read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_ERR_RENDER;

    char *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    if (read_field(t->resp_fd, &title, &tl) != 0
     || read_field(t->resp_fd, &text, &xl) != 0) {
        free(title); free(text);
        return io_failure(t);
    }
    pv_view *view = NULL;
    if (read_view(t->resp_fd, &view) != 0) {
        free(title); free(text);
        return io_failure(t);
    }
    /* Raw (unresolved) navigation the page's JS requested + its replace flag. */
    char *navreq = NULL;
    size_t nlen = 0;
    int32_t nav_replace = 0;
    if (read_field(t->resp_fd, &navreq, &nlen) != 0
     || read_full(t->resp_fd, &nav_replace, sizeof nav_replace) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        return io_failure(t);
    }
    /* History operations the load scripts performed (spec/js_dom.md 7e). */
    tab_hist_op *hist = NULL;
    size_t nhist = 0;
    int hist_go = 0;
    tab_status hs = read_history(t, page_url, &hist, &nhist, &hist_go);
    if (hs != TAB_OK) { free(title); free(text); free(navreq); pv_free(view); return hs; }
    char **no_opens = NULL;
    size_t no_nopen = 0;
    int no_tokens[TAB_MAX_OPENS];
    hs = read_opens(t, page_url, 0, &no_opens, no_tokens, &no_nopen,
                    out->open_dropped, &out->ndropped);   /* a load is no gesture */
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist);
        return hs;
    }
    tab_ws_op *wsops = NULL;
    size_t nws = 0;
    hs = read_ws(t, &wsops, &nws);
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist);
        return hs;
    }
    char *stor = NULL;
    size_t stor_len = 0;
    hs = read_storage(t, &stor, &stor_len);
    if (hs != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws);
        return hs;
    }
    /* Captured console transcript for Freebug. */
    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    /* Smallest pending JS timer delay (2026-07-11). */
    int32_t next_ms = -1;
    if (read_full(t->resp_fd, &next_ms, sizeof next_ms) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    /* The page's document.cookie jar after the scripts ran (empty for an untrusted
     * host). The caller folds it back into the ephemeral network jar. */
    char *set_cookies = NULL;
    size_t sclen = 0;
    if (read_field(t->resp_fd, &set_cookies, &sclen) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    if (set_cookies != NULL && set_cookies[0] == '\0') { free(set_cookies); set_cookies = NULL; }
    if (read_scroll(t, out) != TAB_OK) {
        free(title); free(text); free(navreq); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); free(stor);
        fb_buffer_free(&console); free(set_cookies);
        return TAB_ERR_IO;
    }

    /* Gate the raw request HERE (trusted parent, Zero Trust): a compromised worker
     * cannot drive the browser off-policy. ln_resolve allows only https / a local
     * file under a local base; a downgrade / foreign scheme / fragment yields no nav. */
    int nav_oom = 0;
    char *nav_frag = NULL;
    char *nav_url = gate_js_nav(page_url, navreq, nlen, &nav_oom, &nav_frag);
    free(navreq);
    if (nav_oom) {
        free(title); free(text); pv_free(view);
        hist_ops_free(hist, nhist); ws_ops_free(wsops, nws); free(stor);
        fb_buffer_free(&console); free(set_cookies);
        free(out->scroll_handles); out->scroll_handles = NULL;
        memset(&out->scroll, 0, sizeof out->scroll);
        return TAB_ERR_OOM;
    }

    out->title = title; out->title_len = tl;
    out->text  = text;  out->text_len  = xl;
    out->view  = view;
    out->nav_url = nav_url;
    out->nav_fragment = nav_frag;
    out->nav_replace = (nav_url != NULL || nav_frag != NULL) ? (nav_replace ? 1 : 0) : 0;
    out->console = console; /* ownership moves to the caller (tab_page_free) */
    out->next_timer_ms = (next_ms >= 0) ? (int)next_ms : -1;
    out->set_cookies = set_cookies; /* ownership moves to the caller */
    out->hist = hist; out->nhist = nhist; out->hist_go = hist_go;
    out->ws = wsops; out->nws = nws;
    out->storage = stor; out->storage_len = stor_len;
    t->lazy_ok = 1;                    /* the caller holds the page's current view */
    return TAB_OK;
}

/* Request/response for the short mutation command OP_TICK (elapsed ms): the worker fires handlers, re-derives
 * the view and answers with the OP_LOAD tail (no navigation) + next_timer_ms. */
static tab_status tab_mutation_request(tab *t, uint8_t op, int32_t arg, tab_page *out) {
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    /* Only while the last view-carrying reply reached the caller may the worker omit one. */
    if (write_op(t, op) != 0
     || write_full(t->req_fd, &arg, sizeof arg) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    return tab_read_view_ex(t, out, 0);
}

tab_status tab_click(tab *t, dom_node_id node_id, tab_page *out) {
    return tab_click_at(t, node_id, 0, 0, out);
}

static tab_status do_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out) {
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    uint8_t op = OP_CLICK;
    int32_t nid = (int32_t)node_id, cx = client_x, cy = client_y;
    if (write_op(t, op) != 0 || write_full(t->req_fd, &nid, sizeof nid) != 0
     || write_full(t->req_fd, &cx, sizeof cx) != 0 || write_full(t->req_fd, &cy, sizeof cy) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, 1);   /* a click is a user gesture */
}

tab_status tab_click_at(tab *t, dom_node_id node_id, int client_x, int client_y, tab_page *out) {
    tab_async_sync(t);
    return do_click_at(t, node_id, client_x, client_y, out);
}

tab_status tab_tick(tab *t, int elapsed_ms, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_mutation_request(t, OP_TICK,
                                (int32_t)(elapsed_ms >= 0 ? elapsed_ms : 0), out);
}

/* Dispatches a submit event on the form enclosing node_id. Simple response:
 * [TAG_RESULT][ok:int32][prevented:int32]. No view re-derivation. */
static tab_status do_submit(tab *t, dom_node_id node_id, int *prevented) {
    if (t == NULL || prevented == NULL) return TAB_ERR_NULL_ARG;
    *prevented = 0;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    uint8_t op = OP_SUBMIT;
    int32_t arg = (int32_t)node_id;
    if (write_full(t->req_fd, &op, 1) != 0
     || write_full(t->req_fd, &arg, sizeof arg) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    for (;;) {          /* the handlers may use the network, like any other event's */
        uint8_t tag = 0;
        if (read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) break;
        if (tab_serve_tag(t, tag, t->last_net_granted, 0) != 1) return io_failure(t);
    }

    int32_t ok = 0, p = 1;
    if (read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (read_full(t->resp_fd, &p, sizeof p) != 0) return io_failure(t);
    *prevented = (ok && !p) ? 1 : 0;
    return TAB_OK;
}

tab_status tab_submit(tab *t, dom_node_id node_id, int *prevented) {
    tab_async_sync(t);
    return do_submit(t, node_id, prevented);
}

/* Sends a generic DOM event to the worker. Wire format:
 * OP_EVENT(1) + node_id:int32 + event_type_len:size_t + event_type +
 * key_len:size_t + key + key_code:int32 + value_len:size_t + value.
 * Returns TAB_OK if the event was dispatched and the worker replied (which
 * includes a re-derived view for repainting). If *out is populated on TAB_OK,
 * it must be released with tab_page_free. */
static tab_status do_dispatch_event(tab *t, dom_node_id node_id,
                              const char *event_type,
                              const char *key, int key_code,
                              const char *value,
                              tab_page *out) {
    if (t == NULL || out == NULL || event_type == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    /* "hostkey" names no node: it goes to the document's focused element (spec/js_dom.md 7d). */
    if (node_id == DOM_NODE_NONE && strcmp(event_type, "hostkey") != 0) return TAB_ERR_NULL_ARG;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    size_t tlen = strlen(event_type);
    size_t klen = (key != NULL) ? strlen(key) : 0;
    size_t vlen = (value != NULL) ? strlen(value) : 0;

    uint8_t op = OP_EVENT;
    int32_t nid = (int32_t)node_id;
    int32_t kc = key_code;
    if (write_op(t, op) != 0
     || write_full(t->req_fd, &nid, sizeof nid) != 0
     || write_full(t->req_fd, &tlen, sizeof tlen) != 0
     || (tlen > 0 && write_full(t->req_fd, event_type, tlen) != 0)
     || write_full(t->req_fd, &klen, sizeof klen) != 0
     || (klen > 0 && write_full(t->req_fd, key, klen) != 0)
     || write_full(t->req_fd, &kc, sizeof kc) != 0
     || write_full(t->req_fd, &vlen, sizeof vlen) != 0
     || (vlen > 0 && write_full(t->req_fd, value, vlen) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }

    /* The worker replies with TAG_RESULT + TAG_VIEW (re-derived page view). */
    return tab_read_view_ex(t, out, is_activation_event(event_type));
}

tab_status tab_dispatch_event(tab *t, dom_node_id node_id,
                              const char *event_type,
                              const char *key, int key_code,
                              const char *value,
                              tab_page *out) {
    tab_async_sync(t);
    return do_dispatch_event(t, node_id, event_type, key, key_code, value, out);
}

/* Sends a mouse DOM event to the worker. Wire format:
 * OP_MOUSE(1) + node_id:int32 + event_type_len:size_t + event_type +
 * client_x:int32 + client_y:int32 + button:int32.
 * Returns TAB_OK if the event was dispatched and the worker replied (which
 * includes a re-derived view for repainting). */
static tab_status do_dispatch_mouse(tab *t, dom_node_id node_id,
                              const char *event_type,
                              int client_x, int client_y, int button,
                              tab_page *out) {
    if (t == NULL || out == NULL || event_type == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (node_id == DOM_NODE_NONE) return TAB_ERR_NULL_ARG;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    size_t tlen = strlen(event_type);
    if (tlen == 0) return TAB_ERR_NULL_ARG;

    uint8_t op = OP_MOUSE;
    int32_t nid = (int32_t)node_id;
    int32_t cx = client_x, cy = client_y, btn = button;
    if (write_op(t, op) != 0
     || write_full(t->req_fd, &nid, sizeof nid) != 0
     || write_full(t->req_fd, &tlen, sizeof tlen) != 0
     || write_full(t->req_fd, event_type, tlen) != 0
     || write_full(t->req_fd, &cx, sizeof cx) != 0
     || write_full(t->req_fd, &cy, sizeof cy) != 0
     || write_full(t->req_fd, &btn, sizeof btn) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, is_activation_event(event_type));
}

tab_status tab_dispatch_mouse(tab *t, dom_node_id node_id,
                              const char *event_type,
                              int client_x, int client_y, int button,
                              tab_page *out) {
    tab_async_sync(t);
    return do_dispatch_mouse(t, node_id, event_type, client_x, client_y, button, out);
}

/* Reads the TAG_RESULT + TAG_VIEW response into *out (titles + view + console).
 * Used by tab_mutation_request, tab_subreq, tab_dispatch_event. */
tab_status tab_read_view(tab *t, tab_page *out) {
    tab_async_sync(t);
    return tab_read_view_ex(t, out, 0);
}

/* Reads response tags until the TAG_RESULT of the current operation, serving the worker's
 * TAG_SUBREQ frames (XHR/fetch/import()/script src) on the way: the same gated fetcher as the
 * load, net grant of the page, never the stylesheet grant. Anything else is a desync. */
static tab_status tab_await_result_inner(tab *t);
static tab_status tab_await_result(tab *t) {
    t->in_op = 1;
    t->op_net_us = 0;
    tab_status rc = tab_await_result_inner(t);
    t->in_op = 0;
    return rc;
}

static tab_status tab_await_result_inner(tab *t) {
    for (;;) {
        uint8_t tag = 0;
        if (read_full(t->resp_fd, &tag, 1) != 0) return io_failure(t);
        if (tag == TAG_RESULT) return TAB_OK;
        if (tab_serve_tag(t, tag, t->last_net_granted, 0) != 1) return io_failure(t);
    }
}

static tab_status tab_read_view_ex(tab *t, tab_page *out, int gesture) {
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    /* Until this reply is read whole, the caller is not known to hold the current view. */
    int could_be_lazy = t->lazy_asked;
    t->lazy_ok = 0;
    t->lazy_asked = 0;
    tab_status aw = tab_await_result(t);
    if (aw != TAB_OK) return aw;

    int32_t ok = 0;
    if (read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (ok == VIEW_REPLY_FAIL) return TAB_ERR_RENDER;
    /* "Unchanged" only answers an operation that followed OP_LAZY; from anything else it is a desync. */
    int unchanged = (ok == VIEW_REPLY_UNCHANGED);
    if (ok != VIEW_REPLY_FULL && !(unchanged && could_be_lazy)) return io_failure(t);

    char *title = NULL, *text = NULL;
    size_t tl = 0, xl = 0;
    pv_view *view = NULL;
    if (!unchanged) {
        if (read_field(t->resp_fd, &title, &tl) != 0
         || read_field(t->resp_fd, &text, &xl) != 0) {
            free(title); free(text);
            return io_failure(t);
        }
        if (read_view(t->resp_fd, &view) != 0) {
            free(title); free(text);
            return io_failure(t);
        }
    }
    char *navreq = NULL;
    size_t nlen = 0;
    int32_t nav_replace = 0, default_prevented = 0;
    if (read_field(t->resp_fd, &navreq, &nlen) != 0
     || read_full(t->resp_fd, &nav_replace, sizeof nav_replace) != 0
     || read_full(t->resp_fd, &default_prevented, sizeof default_prevented) != 0) {
        free(title); free(text); free(navreq); pv_free(view);
        return io_failure(t);
    }
    int nav_oom = 0;
    char *nav_frag = NULL;
    char *nav_url = gate_js_nav(t->page_url, navreq, nlen, &nav_oom, &nav_frag);
    free(navreq);
    if (nav_oom) { free(title); free(text); pv_free(view); return TAB_ERR_OOM; }
    tab_hist_op *hist = NULL;
    size_t nhist = 0;
    int hist_go = 0;
    tab_status hs = read_history(t, t->page_url, &hist, &nhist, &hist_go);
    if (hs != TAB_OK) { free(title); free(text); pv_free(view); free(nav_url); free(nav_frag); return hs; }
    char **opens = NULL;
    size_t nopen = 0;
    int otok[TAB_MAX_OPENS] = {0}, odrop[TAB_MAX_OPENS] = {0};
    size_t ndrop = 0;
    hs = read_opens(t, t->page_url, gesture, &opens, otok, &nopen, odrop, &ndrop);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist);
        return hs;
    }
    tab_ws_op *wsops = NULL;
    size_t nws = 0;
    hs = read_ws(t, &wsops, &nws);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen);
        return hs;
    }
    char *stor = NULL;
    size_t stor_len = 0;
    hs = read_storage(t, &stor, &stor_len);
    if (hs != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        return hs;
    }

    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    int32_t next_ms = -1;
    if (read_full(t->resp_fd, &next_ms, sizeof next_ms) != 0) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        free(stor);
        fb_buffer_free(&console);
        return io_failure(t);
    }
    if (read_scroll(t, out) != TAB_OK) {
        free(title); free(text); pv_free(view); free(nav_url); free(nav_frag);
        hist_ops_free(hist, nhist); open_urls_free(opens, nopen); ws_ops_free(wsops, nws);
        free(stor);
        fb_buffer_free(&console);
        return TAB_ERR_IO;
    }
    out->hist = hist; out->nhist = nhist; out->hist_go = hist_go;
    out->open_urls = opens; out->nopen = nopen;
    memcpy(out->open_tokens, otok, sizeof out->open_tokens);
    memcpy(out->open_dropped, odrop, sizeof out->open_dropped);
    out->ndropped = ndrop;
    out->ws = wsops; out->nws = nws;
    out->storage = stor; out->storage_len = stor_len;

    out->title = title; out->title_len = tl;
    out->text  = text;  out->text_len  = xl;
    out->view  = view;
    out->unchanged = unchanged;
    out->nav_url = nav_url;
    out->nav_fragment = nav_frag;
    out->nav_replace = (nav_url != NULL || nav_frag != NULL) ? (nav_replace ? 1 : 0) : 0;
    out->default_prevented = (default_prevented == 1 || default_prevented == 2) ? default_prevented : 0;
    out->console = console;
    out->next_timer_ms = (next_ms >= 0) ? (int)next_ms : -1;
    t->lazy_ok = 1;                    /* the caller now holds (or kept) the current view */
    return TAB_OK;
}

tab_status tab_eval(tab *t, const char *js, size_t len, tab_eval_result *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL || js == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    tab_status sr = send_request(t, OP_EVAL, js, len);
    if (sr != TAB_OK) return sr;

    int32_t ok = 0;
    if (read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_ERR_SCRIPT; /* no page loaded / worker-level failure */

    int32_t is_exc = 0;
    if (read_full(t->resp_fd, &is_exc, sizeof is_exc) != 0) return io_failure(t);

    char *val = NULL;
    size_t vlen = 0;
    if (read_field(t->resp_fd, &val, &vlen) != 0) return io_failure(t);

    /* Console output produced by this eval (Freebug REPL transcript). */
    fb_buffer console;
    fb_buffer_init(&console);
    if (read_console(t->resp_fd, &console) != 0) {
        free(val); fb_buffer_free(&console);
        return io_failure(t);
    }

    out->value = val;
    out->value_len = vlen;
    out->is_exception = is_exc ? 1 : 0;
    out->console = console; /* ownership moves to the caller (tab_eval_result_free) */
    return TAB_OK;
}

/* Shared by tab_decode_image and tab_decode_image_data_url: sends `bytes` under
 * opcode `op` and parses the [ok][w][h][stride][dlen][pixels] response. *out must
 * already be zeroed by the caller. */
static tab_status tab_decode_image_op(tab *t, uint8_t op, const char *bytes, size_t len,
                                      tab_image *out) {
    if (len > TAB_MAX_INPUT) return TAB_ERR_TOO_LARGE;

    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    tab_status sr = send_request(t, op, bytes, len);
    if (sr != TAB_OK) return sr;

    int32_t ok = 0;
    if (read_full(t->resp_fd, &ok, sizeof ok) != 0) return io_failure(t);
    if (!ok) return TAB_OK; /* not decodable: out stays zeroed, caller shows placeholder */

    uint32_t w = 0, h = 0, stride = 0, scale = 0;
    size_t dlen = 0;
    if (read_full(t->resp_fd, &w, sizeof w) != 0
     || read_full(t->resp_fd, &h, sizeof h) != 0
     || read_full(t->resp_fd, &stride, sizeof stride) != 0
     || read_full(t->resp_fd, &scale, sizeof scale) != 0
     || read_full(t->resp_fd, &dlen, sizeof dlen) != 0) {
        return io_failure(t);
    }
    /* The density is the worker's claim too: bounded, and it must divide the size. */
    if (scale < 1u || scale > IMG_MAX_SCALE || w % scale != 0u || h % scale != 0u)
        return io_failure(t);
    /* Validate the worker's claims against the same anti-DoS bounds the decoder
     * enforces, so a hostile child cannot desync the stream or over-claim memory
     * (dimensions_ok bounds w,h <= IMG_MAX_DIM, so w*4 and stride*h cannot overflow). */
    if (!img_dimensions_ok(w, h) || stride != w * 4u
     || dlen != (size_t)stride * (size_t)h) {
        return io_failure(t);
    }

    uint8_t *data = (uint8_t *)malloc(dlen);
    if (data == NULL) return TAB_ERR_OOM;
    if (read_full(t->resp_fd, data, dlen) != 0) { free(data); return io_failure(t); }

    out->width = w;
    out->height = h;
    out->stride = stride;
    out->data = data;
    out->data_len = dlen;
    out->scale = scale;
    return TAB_OK;
}

tab_status tab_decode_image(tab *t, const uint8_t *bytes, size_t len, tab_image *out) {
    tab_async_join(t);   /* decoding does not change the page: the job's result stays collectable */
    if (t == NULL || out == NULL || (bytes == NULL && len != 0)) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_decode_image_op(t, OP_DECODE_IMAGE, (const char *)bytes, len, out);
}

tab_status tab_decode_image_data_url(tab *t, const char *data_url, tab_image *out) {
    tab_async_join(t);
    if (t == NULL || data_url == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);

    /* The parent only checks the URI's SHAPE (a comma, a bounded body); it never
     * interprets the payload. Decoding it -- base64 or percent-encoded -- and the
     * image format decode both happen inside the confined worker. A malformed
     * data: URI is not a transport error: it behaves like "not decodable"
     * (placeholder), matching tab_decode_image's convention. */
    if (du_shape_ok(data_url) != DU_OK) return TAB_OK;
    return tab_decode_image_op(t, OP_DECODE_IMAGE_DATA, data_url, strlen(data_url), out);
}

int tab_alive(const tab *t) {
    if (t == NULL) return 0;
    tab_refresh_alive((tab *)t);
    return t->alive;
}

pid_t tab_child_pid(const tab *t) {
    return (t != NULL) ? t->pid : -1;
}

void tab_close(tab *t) {
    if (t == NULL) return;
    tab_async_sync(t);                      /* a running job must not outlive its pipes */
    if (t->job_efd > 0) close(t->job_efd);
    if (t->req_fd >= 0) close(t->req_fd);   /* EOF => the child quits its loop */
    if (t->resp_fd >= 0) close(t->resp_fd);
    if (t->pid > 0 && !t->reaped) {
        kill(t->pid, SIGKILL); /* defensive: guarantee prompt teardown */
        int st;
        while (waitpid(t->pid, &st, 0) < 0 && errno == EINTR) { /* retry */ }
    }
    tab_retire_batch(t);
    free(t->frame_names);
    free(t->cookies_in);
    free(t->page_url);
    free(t->storage_in);
    free(t);
}

static void *dispose_main(void *arg) { tab_close((tab *)arg); return NULL; }

void tab_dispose(tab *t) {
    if (t == NULL) return;
    if (t->pid > 0 && !t->reaped) kill(t->pid, SIGKILL);   /* a running job now sees the EOF */
    pthread_t th;
    if (pthread_create(&th, NULL, dispose_main, t) == 0) pthread_detach(th);
    else tab_close(t);
}

void tab_page_free(tab_page *p) {
    if (p == NULL) return;
    free(p->title);
    free(p->text);
    pv_free(p->view);
    free(p->nav_url);
    free(p->nav_fragment);
    free(p->set_cookies);
    hist_ops_free(p->hist, p->nhist);
    p->hist = NULL;
    p->nhist = 0;
    open_urls_free(p->open_urls, p->nopen);
    p->open_urls = NULL;
    p->nopen = 0;
    ws_ops_free(p->ws, p->nws);
    p->ws = NULL;
    p->nws = 0;
    free(p->storage);
    p->storage = NULL;
    p->storage_len = 0;
    free(p->scroll_handles);
    p->scroll_handles = NULL;
    memset(&p->scroll, 0, sizeof p->scroll);
    fb_buffer_free(&p->console);
    p->title = NULL;
    p->text = NULL;
    p->view = NULL;
    p->nav_url = NULL;
    p->nav_fragment = NULL;
    p->nav_replace = 0;
    p->set_cookies = NULL;
    p->nav_replace = 0;
    p->title_len = 0;
    p->text_len = 0;
}

void tab_eval_result_free(tab_eval_result *r) {
    if (r == NULL) return;
    free(r->value);
    fb_buffer_free(&r->console);
    r->value = NULL;
    r->value_len = 0;
    r->is_exception = 0;
}

void tab_image_free(tab_image *img) {
    if (img == NULL) return;
    free(img->data);
    img->data = NULL;
    img->width = 0;
    img->height = 0;
    img->stride = 0;
    img->data_len = 0;
}

/* Writes one encoded geometry table and waits for its acknowledgement (serving any network the
 * observer callbacks it triggers). No job synchronisation: the callers do that. */
static tab_status tab_geometry_send(tab *t, const int32_t *buf, size_t words) {
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    uint8_t op = OP_GEOM;
    int wok = (write_full(t->req_fd, &op, 1) == 0
            && write_full(t->req_fd, &words, sizeof words) == 0
            && write_full(t->req_fd, buf, words * sizeof *buf) == 0);
    if (!wok) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    int32_t accepted = 0;
    tab_status aw = tab_await_result(t);   /* observer callbacks (lazy loaders) may fetch */
    if (aw != TAB_OK) return aw;
    if (read_full(t->resp_fd, &accepted, sizeof accepted) != 0) return io_failure(t);
    return TAB_OK;
}

static int32_t *geometry_encode(const jg_table *g, size_t *words_out) {
    size_t words = jg_wire_len(g);
    if (words == 0 || words > TAB_MAX_GEOM_WORDS) return NULL;
    int32_t *buf = (int32_t *)calloc(words, sizeof *buf);
    if (buf == NULL) return NULL;
    if (jg_encode(g, buf, words) != 0) { free(buf); return NULL; }
    *words_out = words;
    return buf;
}

tab_status tab_set_geometry(tab *t, const jg_table *g) {
    if (t == NULL || g == NULL) return TAB_ERR_NULL_ARG;
    if (!t->last_net_granted) return TAB_OK;   /* untrusted page: never sent */
    tab_async_sync(t);
    size_t words = 0;
    int32_t *buf = geometry_encode(g, &words);
    if (buf == NULL) return TAB_ERR_TOO_LARGE;
    tab_status st = tab_geometry_send(t, buf, words);
    free(buf);
    return st;
}

/* ---- background jobs (tab_tick_async / tab_geometry_async) ---- */

static void job_discard(tab *t) {
    t->lazy_ok = 0;                    /* a fresh view may have died with this result */
    if (t->job_ready) tab_page_free(&t->job_page);
    memset(&t->job_page, 0, sizeof t->job_page);
    free(t->job_words);
    t->job_words = NULL;
    t->job_nwords = 0;
    t->job_ready = 0;
    t->in_async = 0;
}

/* Waits for a running job and DISCARDS its result: any other worker call is about to change
 * the page, so the finished job's view would be stale. */
static void tab_async_sync(tab *t) {
    if (t == NULL) return;
    if (t->job_running) {
        pthread_join(t->job_th, NULL);
        t->job_running = 0;
        t->job_ready = 1;
    }
    if (t->job_ready) job_discard(t);
}

/* Waits for a running job and KEEPS its result for tab_async_finish: for a call that leaves the
 * page as it is (decoding an image), so the job's posts, opens and console are not lost. */
static void tab_async_join(tab *t) {
    if (t != NULL && t->job_running) {
        pthread_join(t->job_th, NULL);
        t->job_running = 0;
        t->job_ready = 1;
    }
}

static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                              tab_page *out);

/* One queued event, on the job's thread. A submit carries no view: its verdict travels alone, and
 * what its handlers did to the page comes with the next tick. */
static tab_status deliver_input(tab *t, const iq_item *in, tab_page *out) {
    dom_node_id node = (dom_node_id)in->node;
    switch (in->kind) {
        case IQ_MOUSE:
            return do_dispatch_mouse(t, node, in->type, in->x, in->y, in->button, out);
        case IQ_EVENT:
            return do_dispatch_event(t, node, in->type, in->key[0] != '\0' ? in->key : NULL,
                                     in->key_code, in->value, out);
        case IQ_CLICK:
            return do_click_at(t, node, in->x, in->y, out);
        case IQ_MESSAGE:
            return do_ws_event(t, in->msg_id, in->msg_kind, in->msg_code, in->value, in->value_len, out);
        case IQ_SUBMIT:
        default:
            return do_submit(t, node, &out->default_prevented);
    }
}

static void *job_main(void *arg) {
    tab *t = (tab *)arg;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    tab_status st;
    if (t->job_is_tick == TAB_JOB_INPUT) {
        st = deliver_input(t, &t->job_in, &pg);
        iq_item_free(&t->job_in);
    } else if (t->job_is_tick) st = tab_mutation_request(t, OP_TICK, (int32_t)(t->job_elapsed >= 0 ? t->job_elapsed : 0), &pg);
    else st = tab_geometry_send(t, t->job_words, t->job_nwords);
    t->job_page = pg;
    t->job_st = st;
    free(t->job_words);
    t->job_words = NULL;
    uint64_t one = 1;
    if (t->job_efd >= 0) (void)!write(t->job_efd, &one, sizeof one);
    return NULL;
}

int tab_async_fd(tab *t) {
    if (t == NULL) return -1;
    if (t->job_efd <= 0) {
        int fd = eventfd(0, EFD_CLOEXEC | EFD_NONBLOCK);
        t->job_efd = fd >= 0 ? fd : -1;
    }
    return t->job_efd;
}

int tab_async_busy(const tab *t) {
    return t != NULL && (t->job_running || t->job_ready);
}

int tab_async_done(const tab *t) {
    if (t == NULL || (!t->job_running && !t->job_ready)) return 0;
    if (t->job_ready) return 1;
    struct pollfd p = { t->job_efd, POLLIN, 0 };   /* the job signals its end before returning */
    return t->job_efd >= 0 && poll(&p, 1, 0) > 0;
}

static tab_status job_start(tab *t) {
    if (tab_async_fd(t) < 0) return TAB_ERR_SPAWN;
    t->in_async = 1;
    if (pthread_create(&t->job_th, NULL, job_main, t) != 0) {
        t->in_async = 0;
        free(t->job_words);
        t->job_words = NULL;
        return TAB_ERR_SPAWN;
    }
    t->job_running = 1;
    return TAB_OK;
}

tab_status tab_tick_async(tab *t, int elapsed_ms) {
    if (t == NULL) return TAB_ERR_NULL_ARG;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    t->job_is_tick = 1;
    t->job_elapsed = elapsed_ms;
    return job_start(t);
}

tab_status tab_input_async(tab *t, iq_item *in) {
    if (t == NULL || in == NULL) return TAB_ERR_NULL_ARG;
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    t->job_is_tick = TAB_JOB_INPUT;
    t->job_in = *in;
    t->job_in.href = NULL;              /* the window's own continuation stays with it */
    in->value = NULL;
    in->value_len = 0;
    tab_status st = job_start(t);
    if (st != TAB_OK) iq_item_free(&t->job_in);
    return st;
}

tab_status tab_geometry_async(tab *t, const jg_table *g) {
    if (t == NULL || g == NULL) return TAB_ERR_NULL_ARG;
    if (!t->last_net_granted) return TAB_OK;   /* untrusted page: never sent */
    if (tab_async_busy(t)) return TAB_ERR_BUSY;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    size_t words = 0;
    int32_t *buf = geometry_encode(g, &words);
    if (buf == NULL) return TAB_ERR_TOO_LARGE;
    t->job_is_tick = 0;
    t->job_words = buf;
    t->job_nwords = words;
    return job_start(t);
}

tab_status tab_async_finish(tab *t, tab_page *out, tab_status *job_status, int *was_tick) {
    if (t == NULL || out == NULL || job_status == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (t->job_running) {
        pthread_join(t->job_th, NULL);
        t->job_running = 0;
        t->job_ready = 1;
    }
    if (t->job_efd >= 0) {                       /* drain the completion counter */
        uint64_t v;
        while (read(t->job_efd, &v, sizeof v) > 0) { /* empty it */ }
    }
    if (!t->job_ready) return TAB_ERR_NULL_ARG;
    *out = t->job_page;
    memset(&t->job_page, 0, sizeof t->job_page);
    *job_status = t->job_st;
    if (was_tick != NULL) *was_tick = t->job_is_tick;
    t->job_ready = 0;
    t->in_async = 0;
    return TAB_OK;
}

tab_status tab_popstate(tab *t, int index, tab_page *out) {
    tab_async_sync(t);
    if (t == NULL || out == NULL) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    return tab_mutation_request(t, OP_POPSTATE, (int32_t)index, out);
}

static tab_status do_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out) {
    if (t == NULL || out == NULL || (data == NULL && len != 0)) return TAB_ERR_NULL_ARG;
    memset(out, 0, sizeof *out);
    if (len > TAB_MAX_WS_MSG) return TAB_ERR_TOO_LARGE;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;
    uint8_t op = OP_WS_EVENT;
    int32_t a[3] = { (int32_t)id, (int32_t)kind, (int32_t)code };
    if (write_op(t, op) != 0
     || write_full(t->req_fd, a, sizeof a) != 0
     || write_full(t->req_fd, &len, sizeof len) != 0
     || (len != 0 && write_full(t->req_fd, data, len) != 0)) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    return tab_read_view_ex(t, out, 0);   /* a socket event is no user gesture */
}

tab_status tab_ws_event(tab *t, int id, int kind, int code, const char *data, size_t len,
                        tab_page *out) {
    tab_async_sync(t);
    return do_ws_event(t, id, kind, code, data, len, out);
}

void tab_set_storage(tab *t, const char *blob, size_t len) {
    if (t == NULL) return;
    free(t->storage_in);
    t->storage_in = NULL;
    t->storage_in_len = 0;
    if (blob == NULL || len == 0 || len > TAB_MAX_STORAGE) return;
    char *c = (char *)malloc(len);
    if (c == NULL) return;
    memcpy(c, blob, len);
    t->storage_in = c;
    t->storage_in_len = len;
}

void tab_anchor_free(tab_anchor *a) {
    if (a == NULL) return;
    free(a->handles);
    memset(a, 0, sizeof *a);
}

tab_status tab_anchor_query(tab *t, const char *fragment, const char *push_url,
                            tab_anchor *out, tab_page *page) {
    return tab_anchor_query_ex(t, fragment, push_url, 0u, out, page);
}

tab_status tab_anchor_query_ex(tab *t, const char *fragment, const char *push_url,
                               unsigned flags, tab_anchor *out, tab_page *page) {
    tab_async_sync(t);
    if (out != NULL) memset(out, 0, sizeof *out);
    if (page != NULL) memset(page, 0, sizeof *page);
    if (t == NULL || fragment == NULL || out == NULL || page == NULL) return TAB_ERR_NULL_ARG;
    size_t flen = strlen(fragment);
    if (flen >= ANC_MAX_FRAGMENT) return TAB_OK;          /* ANC_NONE: never a partial id */
    const char *u = (push_url != NULL) ? push_url : "";
    size_t ulen = strlen(u);
    if (ulen >= LN_MAX_TARGET) return TAB_ERR_TOO_LARGE;
    tab_refresh_alive(t);
    if (!t->alive) return TAB_ERR_DEAD;

    uint8_t op = OP_ANCHOR, rflag = (flags & TAB_ANCHOR_REPLACE) ? 1 : 0;
    if (write_full(t->req_fd, &op, 1) != 0
     || write_full(t->req_fd, &flen, sizeof flen) != 0
     || (flen != 0 && write_full(t->req_fd, fragment, flen) != 0)
     || write_full(t->req_fd, &ulen, sizeof ulen) != 0
     || (ulen != 0 && write_full(t->req_fd, u, ulen) != 0)
     || write_full(t->req_fd, &rflag, 1) != 0) {
        tab_refresh_alive(t);
        return t->alive ? TAB_ERR_IO : TAB_ERR_DEAD;
    }
    tab_status aw = tab_await_result(t);
    if (aw != TAB_OK) return aw;
    int32_t hdr[5];
    if (read_full(t->resp_fd, hdr, sizeof hdr) != 0) return io_failure(t);
    if (hdr[0] < ANC_NONE || hdr[0] > ANC_ELEMENT || hdr[1] < 0
     || (uint32_t)hdr[1] > ANC_MAX_HANDLES || hdr[2] < 0 || hdr[2] > hdr[1]
     || (hdr[0] != ANC_ELEMENT && hdr[1] != 0)
     || hdr[3] < -SRQ_MAX_COORD || hdr[3] > SRQ_MAX_COORD
     || hdr[4] < -SRQ_MAX_COORD || hdr[4] > SRQ_MAX_COORD) return io_failure(t);
    size_t n = (size_t)hdr[1];
    dom_node_id *h = NULL;
    if (n != 0) {
        h = (dom_node_id *)calloc(n, sizeof *h);
        if (h == NULL) return io_failure(t);   /* the reply cannot be drained: resync by death */
        for (size_t i = 0; i < n; ++i) {
            int32_t v = 0;
            if (read_full(t->resp_fd, &v, sizeof v) != 0) { free(h); return io_failure(t); }
            h[i] = (dom_node_id)v;
        }
    }
    int32_t has_view = 0;
    if (read_full(t->resp_fd, &has_view, sizeof has_view) != 0 || (has_view != 0 && has_view != 1)) {
        free(h);
        return io_failure(t);
    }
    out->kind = (int)hdr[0];
    out->handles = h;
    out->n = n;
    out->nsub = (size_t)hdr[2];
    out->margin_top = (double)hdr[3];
    out->margin_bottom = (double)hdr[4];
    if (!has_view) return TAB_OK;
    tab_status st = tab_read_view_ex(t, page, 0);
    if (st != TAB_OK) tab_anchor_free(out);
    return st;
}
