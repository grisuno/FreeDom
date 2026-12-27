/*
 * tab_internal — types and functions the tab units share. Internal to src/:
 * the public contract is include/tab.h.
 */

#ifndef FREEDOM_TAB_INTERNAL_H
#define FREEDOM_TAB_INTERNAL_H


#include "motion.h"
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
#include "webfont.h"
#include "css_import.h"
#include "data_url.h"
#include "dom.h"
#include "freebug.h"
#include "freedom_config.h"
#include "html_parse.h"
#include "link_sheets.h"
#include "image_decode.h"
#include "svg_raster.h"
#include "js_canvas.h"
#include "js_addons.h"
#include "cookie.h"
#include "csp_match.h"
#include "csp_request.h"
#include "js_clipboard.h"
#include "js_cookie.h"
#include "js_media.h"
#include "js_mse.h"
#include "js_webaudio.h"
#include "js_dom.h"
#include "dbg_core.h"
#include "js_debug.h"
#include "js_trusted.h"
#include "js_wasm.h"
#include "js_web.h"
#include "wamr_glue.h"
#include "identity.h"
#include "js_env.h"
#include "js_named.h"
#include "js_navigation.h"
#include "js_native.h"
#include "js_reflect.h"
#include "js_sandbox.h"
#include "link_nav.h"
#include "os_sandbox.h"
#include "page_view.h"
#include "request_policy.h"
#include "secure_fetch.h"
#include "url.h"
#include "web_storage.h"
#include "webext.h"
#include "js_ext.h"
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

/* Fixed, normalized output size; fp_bucket_screen snaps it the same for all. */
#define TAB_SCREEN_W 1920
#define TAB_SCREEN_H 1080

/* IPC wire block widths. Single source of truth for write_view/read_view.
 * Change requires same-diff in both functions; _Static_assert below enforces. */
#define TAB_WIRE_HEAD_N 6
#define TAB_WIRE_A_N 40
#define TAB_WIRE_B_N 81
#define TAB_WIRE_BOX_F_N 230
#define TAB_WIRE_GRID_N (PV_GRID_TRACKS + 1)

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
       OP_LAZY = 14, OP_ANCHOR = 15,
       OP_DEBUG = 16,    /* [on:1][len][breakpoints], no reply: spec/debugger.md */
       OP_RESIZE = 17 }; /* [viewport:int32], no reply; the next tick carries the view (spec/tab.md) */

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
#define TAB_NET_FRAMES_BIT   0x04u   /* OP_LOAD net byte: the parent runs the iframes */
#define TAB_NET_INLINE_BIT   0x08u   /* OP_LOAD net byte: inline event handlers may run (spec/csp.md) */
#define TAB_NET_WEBGL_BIT    0x02u   /* OP_LOAD net byte: WebGL is served (spec/webgl.md) */
#define TAB_MAX_OPEN_BYTES (TAB_MAX_OPENS * (URL_MAX_LEN + 8u))

/* OP_GEOM payload bound in int32 words: a full js_geom table. */
#define TAB_MAX_GEOM_WORDS (JG_HEADER_N + 1u + (size_t)JG_MAX_RECTS * (JG_RECT_N + JG_MOVED_N))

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
       TAG_MEDIA = 5, TAG_PREVIEW = 6, TAG_GL = 7,
       TAG_MSE = 8,
       TAG_COOKIE = 9,
       TAG_POLICY = 14,   /* [len][policies]: the document's <meta> ones (spec/csp.md) */
       TAG_PAUSE = 13,    /* [len][state] -> [len][command], blocks until the user decides (spec/debugger.md) */
       TAG_PCM = 12,      /* [len][media bytes] -> mpc_set (spec/web_audio.md) */
       TAG_LAYOUT = 11,   /* [view] -> [words:size_t][int32 x words] (0 = refused), spec/js_geom.md 11 */
       TAG_TEXT = 10 };   /* [cvt_req][family][text] -> [ok:4][cvt_metrics][path] (spec/canvas_text.md) */   /* [set?:1][len][assignment] -> [len][document.cookie] (spec/cookie.md) */   /* mw_req -> mw_rep (spec/mse.md) */   /* TAG_GL: [len][gl_wire stream] -> [status][len][replies] */   /* [title_len][title][view]: before the scripts run */

#define TAB_MAX_ASYNC_PENDING SQB_MAX_JOBS            /* deferred requests outstanding */
#define TAB_MAX_NET_ROUNDS    32                      /* drain rounds per operation */
#define TAB_ASYNC_THREADS     6                       /* overlapping fetches (Firefox per-host limit) */
#define TAB_MAX_BATCH_BYTES   ((size_t)(64u * 1024u * 1024u)) /* reply bytes one batch may hand the worker */

/* Per-page subresource caps (anti-DoS): a hostile script cannot drive unbounded fetches
 * or amplification through the parent. */
#define TAB_MAX_SUBREQ        1024   /* an application ships its bundle in hundreds of files (discord.com: 311 scripts) */
#define TAB_MAX_UPLOAD        ((size_t)(64u * 1024u * 1024u) + 65536u)   /* a request body: FM_MULTIPART_MAX and its action */
#define TAB_MAX_SUBRESOURCE   ((size_t)(16u * 1024u * 1024u))  /* matches SF_DEFAULT_MAX_BODY; modern app bundles (e.g. youtube main) exceed 8 MiB */
#define TAB_MAX_JS_JOBS       4096   /* pending-job pump bound (promise microtasks) */

/* Handshake bytes (child -> parent) after the confinement attempt. */
enum { TAB_READY = 0x55, TAB_NO_CONFINE = 0xAA };

_Static_assert(TAB_WIRE_GRID_N == 9, "PV_GRID_TRACKS drift");
_Static_assert(FC_MAX_BOXES == BT_MAX_POSITIONED, "box cap coupling");


/* =========================== child side ============================== */

/* Cap on the accumulated external stylesheet text (same order as page_view's
 * PV_MAX_STYLE_BYTES): a sheet that would overflow it is dropped WHOLE (fail
 * closed, never truncated mid-rule). */
#define TAB_MAX_EXTERN_CSS FC_MAX_AUTHOR_CSS_BYTES
#define TAB_MAX_USER_CSS ((size_t)4u << 20)   /* extensions' user-origin CSS per page */

/* A growable CSS text bounded by TAB_MAX_EXTERN_CSS (a protocol-level cap, so a
 * realloc'd buffer is enough). put fails WHOLE when the text would not fit. */
typedef struct css_text {
    char  *p;
    size_t n;
    size_t cap;                 /* bytes allocated at p (grows geometrically) */
} css_text;

typedef struct child_state {
    hp_document    *doc;
    dom_index      *idx;
    js_context     *js;
    struct mo_state *motion;   /* what moves on the page, for its events (tab_child_motion.c) */
    int             dbg_on;    /* OP_DEBUG: the next page can be stopped */
    char           *dbg_breaks;
    struct js_debug *dbg;
    int             repl_api;  /* Freebug command-line API installed for this page */
    jd_opaque       jd_op;  /* per-context binding state; lives with child_state */
    jd_click_state *click;  /* owned by child_state, freed on reset */
    uint64_t        session_key;
    fb_buffer       log; /* console capture (Freebug); persists across loads/evals */
    int32_t         click_x, click_y; /* OP_CLICK viewport point (0 unless the page is trusted) */
    int             rfd;        /* worker read fd  (parent -> child): for subresource replies */
    int             wfd;        /* worker write fd (child -> parent): for subresource requests */
    int             net_active; /* 1 only during a page-load script window (XHR allowed) */
    uint64_t        phase_us[TAB_PH_N];   /* the current load's (tab_last_phases) */
    int             subreq_used;/* subresource requests issued this load (capped) */
    char           *cookie;       /* document.cookie as last answered; NULL = ask again */
    int             async_pending; /* deferred requests whose reply has not been read yet */
    int             last_run_js;       /* render params from the last OP_LOAD */
    int             last_reader;
    int             last_prefers_dark;
    int             last_viewport_w;   /* @media render width (0 => normalized default) */
    int             frame_id;          /* 0 = top document, 1..15 = iframe document (frame_broker id) */
    int             has_opener;        /* a script-opened window: window.opener exists (spec/popup_link.md) */
    char           *extern_css;        /* fetched <link rel=stylesheet> bodies (Hito 27); */
    size_t          extern_css_len;    /* kept so click/re-derive restyles without refetch */
    lks_set        *links;             /* the page's <link> elements (spec/link_sheets.md) */
    css_text        inline_imports;    /* @import trees of the document's inline <style>s */
    uint64_t        links_gen;         /* dom_mutation_count links was last scanned at */
    pv_view        *preserved_view;    /* pre-script DOM snapshot (fallback when jQuery */
                                        /* corrupts the tree on mutation re-derive) */
    int             last_net;          /* last OP_LOAD had net granted (trusted host) */
    int             live_frames;       /* last OP_LOAD said the parent runs the iframes */
    jme_state      *mse;               /* SourceBuffer parsers of the page (spec/mse.md) */
    jau_state      *audio;             /* Web Audio contexts of the page (spec/web_audio.md) */
    char           *csp;               /* the page's policies, header and <meta>; NULL = none (spec/csp.md) */
    int             who_rp;            /* its own referrerpolicy (rqm_rpolicy), 0 = the document's */
    cspm_asker      csp_who;           /* the element behind the subrequest going out */
    uint8_t        *style_seen;        /* per dom handle: 0 not judged, 1 the policies admit this <style>, 2 they do not */
    size_t          style_seen_n;
    int             style_told;        /* the console heard of a refused style attribute */
    uint64_t        style_gen;         /* dom_mutation_count they were last looked at */
    int             inline_on;         /* last OP_LOAD admitted inline handlers (only with net) */
    int             webgl;             /* last OP_LOAD offered WebGL (only with net) */
    char            frame_names[TAB_MAX_FRAME_NAMES + 8];  /* "null\nn\n\n" + named windows (frame_broker 11) */
    char            identity[IDN_SERIAL_MAX]; /* the user's identity override (idn_serialize), "" = none */
    char           *page_url;          /* the loaded page's URL */
    char           *base_url;          /* its <base href> made absolute; NULL = page_url is the base */
    uint64_t        base_gen;          /* 1 + the tree generation base_url was read at; 0 = never */
    im_map         *imap;              /* the page's first <script type=importmap>, or NULL */
    jg_table        geom;              /* laid-out geometry installed into js (OP_GEOM) */
    int             lay_open;          /* load scripts are running: they may ask for a layout */
    uint64_t        lay_gen;           /* dom_mutation_count of the last one */
    double          lay_next_ms;       /* no other before this */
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
    cch_state       state_drawn;   /* the dynamic state the last derived view was resolved with */
    int             hover_left;    /* the pointer left a node and no `over` followed yet */
    double          view_ms;       /* what deriving the last view took */
    int             cq_rederives;
    shc_cache      *sheets;            /* the page's parsed sheet, reused while its CSS text
                                        * is unchanged (spec/sheet_cache.md); lazily created */
    pv_computed    *computed;          /* retained cascade behind getComputedStyle (trusted) */
    uint64_t        computed_sig;      /* css_signature the cascade snapshot was taken at */
    uint64_t computed_gen;   /* dom_mutation_count computed_sig was taken at */
    /* The last element asked: a script reads many properties of one element, each a whole
     * cascade of its ancestors. Good for one operation and one DOM generation. */
    struct {
        int         ok, inherited, item;
        dom_node_id node;
        uint64_t    gen;
        unsigned    state;
        double      font_px;
        css_style   st;
    } computed_last;
    /* A JS context with the page-independent shims already installed over a blank document,
     * built while the worker was idle (child_prepare_js) so the ~13 ms of shim compilation is
     * not on the load's critical path. Own opaque: the live page's cs->jd_op must not be touched. */
    js_context     *prep_js;
    hp_document    *prep_doc;
    dom_index      *prep_idx;
    jd_opaque       prep_op;
    char   prelude[32768];  /* FREEDOM_JS_PRELUDE text, read before seccomp */
    uint8_t *ext;           /* this load's WebExtension bundle as received (spec/webext.md) */
    size_t   ext_len;
    char    *ext_css;       /* its content-script sheets, first of the external CSS */
    size_t   ext_css_len;
    wf_seen *faces;        /* the @font-face blocks the parent knows, NULL until one is met */
    unsigned long faces_parse;  /* the parse they were last looked for in */
    char    *adopted_css;   /* the page's adopted sheets, composed after its own (spec/js_adopt.md) */
    size_t   adopted_len;
    uint64_t ext_given;     /* extensions (bit = index) this page's load was given */
    char    *user_css;      /* extensions' insertCSS({origin:'USER'}) for this page (spec/js_adopt.md 6) */
    size_t   user_len;
    jx_port *xport;         /* the extensions' messaging channel (spec/ext_background.md); dies with js */
    int32_t  xseq;          /* its last id, carried to the next document's port */
    size_t prelude_len;
} child_state;

/* The worker's sheet cache, created on first use. NULL on OOM: every consumer then
 * parses afresh, exactly as without a cache. */
/* Re-derivations one DOM generation may spend on container widths that moved. */
#define TAB_CQ_REDERIVE_MAX 2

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



/* =========================== parent side ============================= */

struct tab {
    struct fg_set *files;   /* what the user let this document read (spec/js_blob.md), lazily made */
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
    /* Debugger (spec/debugger.md). dbg_go: whoever waits for a stopped script needs it to go on. */
    tab_pause_fn   dbg_pause;
    tab_poke_fn    dbg_poke;
    void          *dbg_ctx;
    _Atomic int    dbg_go;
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
    uint64_t       phase_us[TAB_PH_N];   /* tab_last_phases */
    int            last_net_granted; /* the current page was loaded with net granted */
    uint64_t       ext_mask;         /* extensions (bit = index) this load was given: only they may speak */
    uint64_t       ext_injected;     /* ...and those the parent injected into it since (spec/ext_inject.md) */
    tab_stored     storage_in[WST_AREAS];   /* storage seeds for the next load (owned) */
    uint8_t       *ext_in;        /* WebExtension bundle for the next load only (owned, spec/webext.md) */
    size_t         ext_in_len;
    char          *page_url;      /* current page URL (owned): base that gates JS navigation */
    int            header_rpolicy;  /* the header half of it, for the next load */
    int            apart;         /* a stranger's page stands between it and the address bar */
    int            opaque;        /* sandboxed out of its origin: its requests are nobody's */
    int            page_rpolicy;  /* its Referrer Policy (rqm_rpolicy, spec/req_meta.md) */
    tab_cookie_fn  cookie;       /* the jar behind document.cookie (trusted loads) */
    char          *cookie_top;   /* the page of the tab a frame is in, NULL = this is it */
    sqb           *batch;        /* deferred subrequests in flight (spec/subreq_async.md), lazily made */
    size_t         batch_bytes;  /* reply bytes already handed to the worker from this batch */
    tab_fetch_fn   fetcher;
    tab_text_fn    text;           /* canvas text (spec/canvas_text.md) */
    tab_layout_fn  layout;         /* measures the page for a load script (spec/js_geom.md 11) */
    void          *layout_ctx;
    tab_pcm_fn     pcm_dec;        /* decodeAudioData (spec/web_audio.md) */
    tab_media_fn   media_dec;      /* video frames for drawImage(video) (spec/media_frames.md) */
    int            live_frames;    /* the caller runs the iframes (tab_set_live_frames) */
    char          *csp;             /* the document's policies, NULL = none (spec/csp.md) */
    char          *page_csp;        /* csp plus the document's own <meta> ones, NULL = it has none */
    int            inline_handlers; /* the document's policy admits inline handlers (spec/csp.md) */
    int            webgl;          /* WebGL served for trusted loads (spec/webgl.md) */
    char          *gpu_exe;        /* binary run with --gpu-process; NULL = fork only (tests) */
    tab_mse_fn     mse;            /* MediaSource playback (spec/mse.md), NULL = none */
    void          *mse_ctx;
    void         (*mse_free)(void *);
    struct gpu_client *gpu;        /* this tab's GPU process, lazily spawned, reset per load */
    void          *fetcher_ctx;
    tab_css_sink_fn css_sink;    /* served-stylesheet observer, NULL = none */
    void          *css_sink_ctx;
};

/* An idle worker waiting for the next tab_open (spec/tab.md "Worker de repuesto"). */
typedef struct {
    int req_w;    /* parent's write end of the worker's request pipe */
    int resp_r;   /* parent's read end of its response pipe */
    pid_t pid;
} tab_spawned;

/* The fetch of one deferred request, on a batch thread. The thread-local in-flight state of
 * tab_fetch_one is per thread, so overlapping requests never see each other's headers. */
/* The stable fetcher a batch owns (tab_set_async_fetcher): its requests may outlive the tab. */
typedef struct tab_net_fn { tab_fetch_fn fn; void *ctx; void (*free_ctx)(void *); } tab_net_fn;

/* Waits for the worker's next frame while the load may still be wanted; -1 = cancelled. */
#define TAB_CANCEL_POLL_MS 100

/* --- functions and data one unit provides to another --- */

extern _Thread_local tab_iobuf tl_rbuf;
extern _Thread_local tab_iobuf tl_wbuf;
int tab_wflush(void);
int tab_write_full(int fd, const void *buf, size_t n);
int tab_read_full(int fd, void *buf, size_t n);
dom_node_id child_node_id(void *ctx, const void *native);
pv_cq_src *child_cq(child_state *cs);
void child_cq_geometry_changed(child_state *cs);
shc_cache *child_sheets(child_state *cs);
/* A view was just derived with the current dynamic state, taking ms. */
void child_state_drawn(child_state *cs, double ms);
/* The dynamic state moved since, in a way the page's rules can show. */
int child_state_stale(child_state *cs);
/* A mouse operation's effect on :hover/:active. last: the pointer left the page (no over follows). */
void child_pointer_state(child_state *cs, const char *events, dom_node_id node, int last);
void child_reset_page(child_state *cs);
int child_computed_style(child_state *cs, dom_node_id h, css_style *st,
                                double *font_px, int *inherited, int *item);
int child_elements_at(void *ctx, double x, double y, dom_node_id *out, size_t cap);   /* jd_point_fn */
int child_computed(void *ctx, dom_node_id h, const char *prop, char *out, size_t cap);
int child_rect(void *ctx, dom_node_id h, jg_rect *out, int client[2]);
/* tab_child_layout.c: a table from the parent becomes the page's geometry (0 = refused), and a load
 * script about to measure gets one (jd_layout_fn). */
int child_install_geometry(child_state *cs, const int32_t *words, size_t n);
void child_layout(void *ctx);
/* tab_child_base.c: the document base URL (HTML 2.4.3), and what leaves the worker made absolute with it.
 * child_abs returns url itself when it has a scheme or does not resolve. */
#define BASE_SCAN_MAX 8
const char *child_base(child_state *cs);
void child_base_forget(child_state *cs);
/* tab_child_csp.c: adds the document's <meta> policies to cs->csp (-1: no memory), gives the page's script its own share,
 * and judges a script of the source and a subrequest. */
int child_csp_metas(child_state *cs);
int child_csp_install(child_state *cs);
/* What the policies refuse of the document's own style: a <style> stops counting, now or when a script writes it; a
 * style="" of the source goes away. Without memory the page keeps none of it (-1). */
int child_csp_styles(child_state *cs);
int child_csp_style_attrs(child_state *cs);
int child_csp_script_ok(child_state *cs, const hp_script *s);
int child_csp_request_ok(child_state *cs, const char *url, const rqm_ask *ask);
const char *child_abs(child_state *cs, const char *url, char *out, size_t cap);
int child_write_view(int wfd, child_state *cs, pv_view *v);
int child_fetch(void *vctx, const char *method, const char *url,
                       const char *body, size_t body_len, const char *req_headers,
                       int *out_status, char **out_body, size_t *out_body_len,
                       char **out_ctype, char **out_headers);
const char *child_cookie(void *vctx, const char *set);
void child_cookie_forget(child_state *cs);
int fd_write_io(void *c, void *buf, size_t n);
int child_text(void *vctx, const cvt_req *q, const char *family, const char *text, cvt_metrics *m, float **path);
int child_media_frames(void *vctx, const uint8_t *bytes, size_t len, mf_set *out);
int child_mse(void *vctx, const mw_req *q, mw_rep *rep);
int child_media_pcm(void *vctx, const uint8_t *bytes, size_t len, mpc_set *out);
int child_gl_exec(void *vctx, const uint8_t *stream, size_t len, uint8_t **reply, size_t *rlen);
void child_net_drain(child_state *cs, int settle_ms);
int child_start_parser_async(child_state *cs, const char *src, const char *integrity);
/* Whether bytes that arrived are the ones integrity names (spec/sri.md); a refusal is logged. */
int child_sri_ok(child_state *cs, const char *integrity, const char *body, size_t len, const char *url);
double prof_now_ms(void);
uint64_t child_now_us(void);
/* The view just derived starts or stops animations: their events (spec/motion.md 5). */
void child_motion(child_state *cs, const pv_view *v);
void child_motion_free(child_state *cs);
int prof_on(void);
void prof_lap(const char *what, double *t0);
void child_prepare_js(child_state *cs);
int child_load(child_state *cs, const char *html, size_t len, int run_js,
                      int net_allowed, const char *page_url);
int write_view(int wfd, const pv_view *v);
int write_console(int wfd, const fb_buffer *log);
uint64_t budget_remaining_ms(const struct timespec *start, uint64_t budget_ms);
int ctype_is_javascript(const char *ctype);
int ctype_is_css(const char *ctype);
/* Plain URL resolution of ref against base (https, or a local file confined to its document's
 * directory). ctx is unused: the signature is the module loader's and the import map's. 0 or -1. */
int tab_url_resolve(void *ctx, const char *base, const char *ref, char *out, size_t outsz);
void child_fetch_stylesheets(child_state *cs);
int child_links_install(child_state *cs);
void child_links_sync(child_state *cs);
void child_links_free(child_state *cs);

/* Rebuilds the external CSS with the extensions' sheets FIRST (spec/webext.md section 6), for a
 * load whose author sheets are not fetched (with them, every links compose includes it). */
void child_ext_css_compose(child_state *cs);
/* Flushes custom elements and shadow scoping, then takes the page's adopted sheets: a change
 * recomposes the sheet text and marks the page for repaint. Call before deriving a view. */
void child_js_flush(child_state *cs);
/* An extension's user-origin CSS from the parent ("e\t0\t{"css":2,...}"): kept for this page and
 * composed. Returns 1 when data was such a message (taken or refused), 0 otherwise. */
void child_user_css(child_state *cs, const char *code, size_t n, int remove);

/* Decodes this load's bundle and keeps its sheets in cs->ext_css. Returns the items (pointing
 * into cs->ext; caller frees the array) or NULL, with *n their count. */
wx_item *child_ext_decode(child_state *cs, size_t *n);
void child_debug_attach(child_state *cs);          /* OP_DEBUG said so: this page can be stopped */

/* Runs the extensions' content scripts of phase at (spec/webext.md section 6). */
void child_ext_run(child_state *cs, const wx_item *it, size_t n, wx_run_at at);
/* One "i" message of the parent (spec/ext_inject.md): the grant to run ext here, and the injection. */
void child_ext_inject(child_state *cs, uint16_t ext, const char *data, size_t len);
void log_external_skip(fb_buffer *log, const char *kind, const char *why,
                              const char *src);
void inject_video_into_view(child_state *cs, pv_view **vp);
char *data_script(const char *url, size_t *len);
int write_history(int wfd, child_state *cs);
void child_scroll_margins(child_state *cs, dom_node_id h, double *top, double *bottom);
int write_scroll(int wfd, child_state *cs);
void child_handle_load(int wfd, child_state *cs, const char *html, size_t len,
                              int run_js, int net, int reader, int prefers_dark,
                              int css, int viewport_w, const char *page_url,
                              const tab_stored *storage);
int write_ws(int wfd, child_state *cs);
int write_storage(int wfd, child_state *cs);
int write_opens(int wfd, child_state *cs);
int32_t child_next_timer_ms(child_state *cs);
void child_attach_canvases(js_context *js, pv_view *v);
void tab_worker_run(int rfd, int wfd);
void ignore_sigpipe(void);
void tab_refresh_alive(tab *t);
int read_field(int fd, char **out, size_t *out_len);
int read_field_max(int fd, char **out, size_t *out_len, size_t max);
int write_field(int fd, const char *s);   /* its mirror; NULL travels as "" */
int read_view(int fd, pv_view **out);
int read_console(int fd, fb_buffer *out);
int write_op(tab *t, uint8_t op);
tab_status send_request(tab *t, uint8_t op, const char *payload, size_t len);
tab_status io_failure(tab *t);
void tab_retire_batch(tab *t);
int tab_subreq_permitted(int net_allowed, int css_allowed, const char *method);
int tab_write_reply(tab *t, int ok, int status, const char *rbody, size_t rlen,
                           const char *rctype, const char *rhdrs, int ms);
int tab_fetch_with(tab_fetch_fn fn, void *fctx, rqm_ask ask, const char *method, const char *url,
                          const char *body, size_t blen, const char *rawh, int *status,
                          char **rbody, size_t *rlen, char **rctype, char **out_hdrs);
int tab_fetch_one(tab *t, rqm_ask ask, const char *method, const char *url, const char *body, size_t blen,
                         const char *rawh, int *status, char **rbody, size_t *rlen,
                         char **rctype, char **out_hdrs);
int tab_read_subreq_fields(tab *t, char **method, char **url, char **body, size_t *blen,
                                  char **rawh, size_t *hlen);
int64_t tab_op_budget_us(const tab *t);
int tab_serve_subreq(tab *t, int net_granted, int css_granted);
void tab_net_fn_free(void *p);
int tab_batch_fill(int ok, int status, char *rbody, size_t rlen, char *rctype, char *rhdrs,
                          sqb_res *out);

#endif /* FREEDOM_TAB_INTERNAL_H */
