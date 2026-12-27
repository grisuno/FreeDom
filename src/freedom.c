/*
 * freedom — Freedom browser entry point (Hito 5+).
 *
 * By default opens the minimal Wayland browser GUI. Use --headless to render a
 * single page to stdout. See spec/freedom.md for the CLI contract and
 * spec/browser.md for the GUI contract.
 */

#define _POSIX_C_SOURCE 200809L
#define _DEFAULT_SOURCE 1   /* expose realpath(3) alongside the POSIX.1-2008 surface */

#include <stdlib.h>
#include <unistd.h>

#include "download.h"
#include "freedom_build.h"
#include "dom_debug.h"
#include "html_parse.h"
#include "csp.h"
#include "csp_match.h"
#include "csp_request.h"
#include "freebug.h"
#include "fb_panes.h"
#include "hostblock.h"
#include "host_conf.h"
#include "webext_store.h"
#include "ext_api.h"
#include "ext_host.h"
#include "identity.h"
#include "js_policy.h"
#include "link_nav.h"
#include "net_realm.h"
#include "perf_trace.h"
#include "prefetch.h"
#include "render_doc.h"
#include "render_policy.h"
#include "request_policy.h"
#include "secure_fetch.h"
#include "resource_gate.h"
#include "tab.h"
#include "gpu_proc.h"
#include "frame_host.h"
#include "webcaps.h"
#include "page_view.h"
#include "media_decoder.h"
#include "tls_impersonate.h"
#include "hls.h"
#include "ui.h"
#include "wl_display.h"
#include "url.h"
#include "webfont.h"
#include "webfont_load.h"
#include "text_shape.h"

#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

#define EXIT_OK     0
#define EXIT_ERROR  1
#define EXIT_USAGE  2

static void print_usage(FILE *fp, const char *prog) {
    fprintf(fp, "usage: %s [--help] [--version] [--headless] [--insecure] <url-or-file>\n", prog);
    fprintf(fp, "  default: open the Wayland browser GUI\n");
    fprintf(fp, "  --headless: render the page to stdout and exit\n");
    fprintf(fp, "  --download-pdf=PATH: headless render to a vector PDF at PATH (implies --headless)\n");
    fprintf(fp, "  --download-png=PATH: headless render to a single PNG image at PATH (implies --headless)\n");
    fprintf(fp, "  --ext-backgrounds=MS: run the installed extensions' backgrounds for MS ms and print their errors\n");
    fprintf(fp, "  --author-css: apply author CSS (colors/sizing/line-height) in the headless render (local only)\n");
    fprintf(fp, "  --as-gui: headless render with the capabilities the GUI derives for the page host (allow.conf/js.conf)\n");
    fprintf(fp, "  --as-host=HOST: --as-gui, with HOST standing in for a local file's host\n");
    fprintf(fp, "  --images: enable image loading in headless render (off by default: Privacy by Default)\n");
    fprintf(fp, "  --user=user:password: HTTP Basic Authentication credentials (headless only)\n");
    fprintf(fp, "  --insecure: skip certificate verification (explicit operator override, headless and GUI)\n");
    fprintf(fp, "  --impersonate: browser-consistent TLS ClientHello for allow+js hosts (opt-in; else PQ-hybrid)\n");
    fprintf(fp, "  --tor[=host:port]: route via a Tor SOCKS5h proxy (default 127.0.0.1:9050); reaches .onion\n");
    fprintf(fp, "  --i2p[=host:port]: route .i2p via an I2P HTTP proxy (default 127.0.0.1:4444)\n");
    fprintf(fp, "  --torify: also route ordinary clearnet through Tor (implies --tor)\n");
    fprintf(fp, "  --js[=off|allowlist|on]: page-JS policy (GUI; headless runs JS when this resolves to 'on')\n");
    fprintf(fp, "  --dump-pane=TAB[:ARG]: headless, print a Freebug panel (html[:selector], css[:selector], script[:n], net[:filter], dom[:selector], storage, profile, throws); implies JS on\n");
    fprintf(fp, "  --dump-console: headless, run the page's JS and print the captured console (Freebug); implies JS on\n");
    fprintf(fp, "  --dump-dom: headless, print the paint-ready render tree (blocks, boxes, containers) to stdout\n");
    fprintf(fp, "  --dump-css: headless, print the resolved CSS property dump (boxes + block properties) to stdout\n");
    fprintf(fp, "  --dump-layout: headless, print the resolved layout (box rects + positioned boxes) to stdout\n");
    fprintf(fp, "  --dump-css-drops: headless, list the author-CSS declarations the parser discarded (property + cause)\n");
  fprintf(fp, "  --dump-timings: headless, print per-stage render timings (fetch/parse/style/script/view/subreq/ipc/rd_build/layout/paint) to stdout\n");
    fprintf(fp, "  --dump-video-url: headless, print the first detected video source URL to stdout (no truncation)\n");
    fprintf(fp, "  --dump-video=PATH: headless download and save video stream from a URL to PATH\n");
    fprintf(fp, "                     ('-' for stdout, pipable to ffplay -i pipe:0)\n");
}

static int is_https_url(const char *s) {
    return strncmp(s, "https://", 8) == 0;
}

static int is_http_url(const char *s) {
    return strncmp(s, "http://", 7) == 0;
}

/* A plain-http overlay URL (an i2p eepsite today): fetched over the network, not a file. */
static int is_overlay_http(const char *s) {
    return is_http_url(s) && nr_realm_allows_http(nr_classify_url(s));
}

static int global_insecure = 0;

/* When non-NULL (set by --download-pdf=PATH), headless mode renders the page to a
 * vector PDF at this path instead of printing to stdout. The path is a trusted
 * local CLI argument, used verbatim. */
static const char *g_pdf_out = NULL;

/* When non-NULL (set by --download-png=PATH), headless mode renders the page to a
 * single full-height PNG bitmap at this path instead of printing to stdout. The
 * path is a trusted local CLI argument, used verbatim. */
static const char *g_png_out = NULL;

/* Set by --author-css: apply author CSS (caps.css) in the headless render, so
 * author styling (colors, text-align, font-size, line-height) is visually
 * reviewable without a Wayland window. Local render only; the network image cap
 * stays off, so this never fetches or phones home. Default off (Privacy by Default). */
static int g_author_css = 0;

/* Set by --images: enable image loading in headless mode (otherwise images are
 * blocked by default: Privacy by Default doctrine). Respects FREEDOM_IMAGES env var. */
static int g_images = 0;

/* Set by --dump-console: after the headless render, print the captured Freebug
 * console (page console.* output + any uncaught script error). Implies running JS. */
static int g_dump_console = 0;
static const char *g_eval_expr = NULL;  /* --eval=EXPR: one Freebug REPL line against the loaded page */
static char g_pane_expr[FBP_EXPR_MAX];  /* --dump-pane=TAB[:ARG]: the Freebug panel expression (fb_panes) */

/* Set by --dump-dom: print the paint-ready render tree (dom_debug) to stdout instead
 * of the page render, the agent-readable instrument for diagnosing layout/paint gaps.
 * Honours --author-css (so the box tree is populated); does NOT imply running JS. */
static int g_dump_dom = 0;

/* Set by --dump-css: print the full CSS property dump (dd_format_css) to stdout after
 * the render, showing per-element resolved CSS. Like --dump-dom, it makes the agent
 * diagnose styling gaps without a Wayland window. Honours --author-css. */
static int g_dump_css = 0;

/* Set by --dump-css-drops: report every author-CSS declaration the parser
 * DISCARDED, grouped by property and by cause. A grep over the parser's dispatch
 * sees property names only; this sees a rejected VALUE on a property that IS
 * implemented, which is the failure mode that has cost the most render fidelity
 * (a leading-dot number, a percentage in a shorthand, a `pt` length). */
static int g_dump_css_drops = 0;

/* Set by --dump-timings (or FREEDOM_PERF=1): measure the headless pipeline with
 * the trusted-side monotonic clock and dump the pure pt_ accumulator to stdout
 * at the end. Opt-in only, never by default (Zero Knowledge: local stdout). */
static int g_dump_timings = 0;
static pt_trace g_timings;
static int g_timings_init = 0;

static uint64_t now_us(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0;
    return (uint64_t)ts.tv_sec * 1000000u + (uint64_t)ts.tv_nsec / 1000u;
}

static void timings_ensure_init(void) {
    if (!g_timings_init) { pt_init(&g_timings); g_timings_init = 1; }
}

static int timings_enabled(void) {
    return g_dump_timings || getenv("FREEDOM_PERF") != NULL;
}

static void timings_dump(void) {
    if (!timings_enabled()) return;
    timings_ensure_init();
    char buf[1024];
    size_t n = pt_format(&g_timings, buf, sizeof buf);
    if (n > 0) fputs(buf, stdout);
}

/* Distinct (property, cause) pairs the drop report lists. The corpus's worst page
 * has ~25; the cap keeps the report readable and the buffer on the stack, and the
 * log's `total` still counts past it so the header never understates the number. */
#define CSS_DROPS_REPORT_MAX 128

/* Set by --dump-layout: print the resolved layout (in-flow boxes + positioned
 * boxes) to stdout. The layout-side counterpart to --dump-dom: --dump-dom shows
 * the render tree (input to layout), --dump-layout shows the geometry the layout
 * engine produced (output). Honours --author-css. */
static int g_dump_layout = 0;

/* Set by --dump-video-url: after headless render, print the first detected
 * video source URL (the PV_VIDEO href) to stdout without truncation, so the
 * user can pipe it to --dump-video or ffmpeg. */
static int g_dump_video_url = 0;

/* When nonzero, the headless render runs the page's inline JS (tab_load_full run_js).
 * Set by --dump-console and by --js resolving to "on". Default off (Secure by Default). */
static int g_headless_js = 0;
static int g_headless_inline = 0;    /* its Content-Security-Policy admits inline handlers (spec/csp.md) */
static char *g_headless_csp = NULL;  /* the policies it came with */
static int g_headless_rpolicy = 0;   /* the document's Referrer Policy (spec/req_meta.md) */

/* HTTP Basic Authentication for headless mode. Set by --user=username:password. */
static char g_auth_user[256] = "";
static char g_auth_pass[256] = "";

/* Tor/I2P routing for headless mode (off by default; opt-in via CLI flags). */
static nr_config global_net = { 0, 0, 0 };

/* When non-NULL (set by --dump-video=PATH), headless mode downloads the video
 * stream from a URL and writes it to the specified path. '-' writes to stdout,
 * suitable for piping to `ffplay -i pipe:0`. */
static const char *g_video_out = NULL;
static char global_tor_addr[64] = "127.0.0.1:9050";
static char global_i2p_addr[64] = "127.0.0.1:4444";

static hb_set *g_hosts = NULL;
static hb_set *g_js_hosts = NULL;
static wxs_store *g_webext = NULL;   /* the user's WebExtensions (spec/webext.md) */
/* Frames of a trusted page, headless: the same frame_host the window drives, so the export shows
 * what the window paints. A message a frame posts to the top document is delivered to the page
 * worker; whatever that produces (further frame ops) goes back to the host. */
typedef struct hl_frames {
    tab      *top;
    fh_host  *host;
} hl_frames;

static void hl_frame_top_msg(void *ctx, const char *data, size_t len) {
    hl_frames *hf = (hl_frames *)ctx;
    if (hf == NULL || hf->top == NULL) return;
    tab_page pg;
    memset(&pg, 0, sizeof pg);
    if (tab_ws_event(hf->top, 0, TAB_WSE_FRAME_MSG, 0, data, len, &pg) == TAB_OK && hf->host != NULL)
        fh_apply_top(hf->host, &pg);
    tab_page_free(&pg);
}

/* --as-gui / --as-host: take the page's capabilities from the GUI's own derivation
 * (wc_derive over allow.conf/js.conf) instead of from the operator's flags. */
static int g_as_gui = 0;
static const char *g_as_host = NULL;   /* host stand-in for a local file */
static wc_caps g_gui_wc;
static int g_op_js = 0, g_op_css = 0, g_op_images = 0;   /* the operator's explicit flags */
/* User opt-in for TLS-impersonation blend: --impersonate or FREEDOM_IMPERSONATE=1.
 * Third gate signal alongside allow.conf AND js.conf. Default 0 = hardened
 * PQ-hybrid fallback (Zero Trust / Zero Knowledge preserved). */
static int g_user_impersonate = 0;

static int user_impersonate_enabled(void) {
    if (g_user_impersonate) return 1;
    const char *e = getenv("FREEDOM_IMPERSONATE");
    return (e != NULL && e[0] != '\0' && !(e[0] == '0' && e[1] == '\0'));
}

/* Reads the whole file into a NUL-terminated buffer. Caller frees with free(). */
static char *read_file(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0) { fclose(f); return NULL; }
    rewind(f);

    if ((size_t)sz == (size_t)-1) { fclose(f); return NULL; }
    char *buf = (char *)malloc((size_t)sz + 1);
    if (buf == NULL) { fclose(f); return NULL; }
    size_t n = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    buf[n] = '\0';
    if (out_len != NULL) *out_len = n;
    return buf;
}

static void headless_load_hosts(void) {
    hcf_dirs dirs;
    hcf_search_dirs_from_env(&dirs);
    g_hosts = hcf_load_filter(&dirs);
    g_js_hosts = hcf_load_allowlist(&dirs, "js.conf");
    if (g_as_gui && g_as_host == NULL) ui_persisted_sites(g_hosts, g_js_hosts);
    g_webext = wxs_load_dirs(&dirs);
    /* The GUI initialises libcurl's shared state (keep-alive connections, session jar) once at
     * startup; --as-gui must fetch the same way or it measures a browser nobody runs. */
    if (g_as_gui) sf_global_init();
}

/* Derives the capabilities the GUI would give `top_url` and publishes them through the
 * headless globals every later stage already reads. The inputs are the GUI's: the host's
 * membership in allow.conf / js.conf, the JS mode from FREEDOM_JS (default allowlist), user
 * toggles off. Explicit --author-css / --images / --js=on still add on top. */
/* The user's persisted identity (spec/identity.md), read only by --as-gui: the same value the GUI
 * sends on the wire and reports through navigator. Defaults when unset. */
static idn_config g_identity;
static char g_identity_ser[IDN_SERIAL_MAX];
static char g_accept_lang[160];

static void apply_identity(sf_config *cfg) {
    cfg->user_agent = (g_identity.user_agent[0] != '\0') ? g_identity.user_agent : NULL;
    cfg->accept_language = (g_identity.languages[0] != '\0') ? g_accept_lang : NULL;
}

static void apply_as_gui(const char *top_url, int flag_js, int flag_css, int flag_images) {
    if (!g_as_gui) return;
    char host[512];
    host[0] = '\0';
    if (top_url == NULL || rp_host_of(top_url, host, sizeof host) != 0) {
        host[0] = '\0';
        if (g_as_host != NULL) snprintf(host, sizeof host, "%s", g_as_host);
    }
    /* --as-gui alone mirrors the window: the persisted profile (JS mode, toggles) is the
     * same source the GUI reads. --as-host stays a deterministic corpus profile. */
    prefs_state pp;
    prefs_init(&pp);
    if (g_as_host == NULL) (void)ui_persisted_prefs(&pp);
    if (g_as_host == NULL) {
        snprintf(g_identity_ser, sizeof g_identity_ser, "%s", pp.identity);
        idn_parse(&g_identity, g_identity_ser);
        (void)idn_accept_language(&g_identity, g_accept_lang, sizeof g_accept_lang);
    }
    const char *js_env = getenv("FREEDOM_JS");
    jsp_mode mode = (js_env != NULL && js_env[0] != '\0') ? jsp_mode_from_str(js_env)
                                                           : (jsp_mode)pp.js_mode;
    if (pp.css != 0) flag_css = 1;
    if (pp.images != 0) flag_images = 1;
    g_gui_wc = wc_derive((wc_input){
        .js_mode       = mode,
        .host_in_js    = host[0] != '\0' && g_js_hosts != NULL && hb_is_allowlisted(g_js_hosts, host),
        .host_in_allow = host[0] != '\0' && g_hosts != NULL && hb_is_allowlisted(g_hosts, host),
        .reader        = 0,
        .user_css      = flag_css,
        .user_images   = flag_images,
    });
    if (flag_js) g_gui_wc.js = true;
    g_headless_js = g_gui_wc.js;
    g_author_css  = g_gui_wc.css;
    g_images      = g_gui_wc.images;
}

/* True if s holds only ASCII spaces/tabs (or is empty). */
static int is_blank_text(const char *s) {
    for (; *s != '\0'; ++s) {
        if (*s != ' ' && *s != '\t') return 0;
    }
    return 1;
}

/* Writes the render document as deterministic, flowing plain text for a terminal
 * and for an AI agent (content as data, never instruction). Inline runs
 * (paragraphs and links) flow onto one line and break on a block boundary;
 * headings get a leading "#"*level marker, images show their gate decision and
 * source, and notices are prefixed with "! ". It is the same rd_doc the GUI
 * paints. */
static void print_doc(const rd_doc *doc) {
    int line_open = 0; /* an inline line is being accumulated */
    for (size_t i = 0; i < rd_count(doc); ++i) {
        const rd_block *b = rd_at(doc, i);
        switch (b->kind) {
            case RD_HEADING: {
                if (line_open) { putchar('\n'); line_open = 0; }
                int level = (b->heading_level >= 1 && b->heading_level <= 6) ? b->heading_level : 1;
                putchar('\n');
                for (int k = 0; k < level; ++k) putchar('#');
                printf(" %s\n", b->text);
                break;
            }
            case RD_IMAGE:
                if (line_open) { putchar('\n'); line_open = 0; }
                {
                    const char *lab = rd_image_label(b->img_decision);
                    const char *fail = (b->img_decision == RDP_IMG_ALLOW && b->img_fail != IMG_FAIL_OK)
                                     ? rd_image_fail_label(b->img_fail) : NULL;
                    printf("\n[%s]", fail ? fail : lab);
                    if (b->text[0] != '\0') printf(" %s", b->text);
                    if (b->href != NULL && b->href[0] != '\0') printf(" <%s>", b->href);
                }
                putchar('\n');
                break;
            case RD_NOTICE:
                if (line_open) { putchar('\n'); line_open = 0; }
                printf("\n! %s\n", b->text);
                break;
            case RD_INPUT: {
                /* A hidden control is not shown to the reader. */
                if (rd_input_invisible(b->input_type)) break;
                if (line_open) { putchar('\n'); line_open = 0; }
                if (b->input_type == PV_IN_SUBMIT || b->input_type == PV_IN_BUTTON) {
                    printf("[ %s ]\n", (b->text[0] != '\0') ? b->text : rd_input_label(b->input_type));
                } else if (b->input_type == PV_IN_PROGRESS || b->input_type == PV_IN_METER) {
                    double val_d = (b->value != NULL) ? atof(b->value) : 0.0;
                    double max_d = 1.0;
                    if (b->input_type == PV_IN_PROGRESS) {
                        if (b->text != NULL) max_d = atof(b->text);
                    } else {
                        double min_d = 0.0;
                        if (b->text != NULL) sscanf(b->text, "%lf,%lf", &min_d, &max_d);
                        if (max_d <= min_d) max_d = min_d + 1.0;
                    }
                    if (max_d <= 0.0) max_d = 1.0;
                    if (val_d < 0.0) val_d = 0.0;
                    if (val_d > max_d) val_d = max_d;
                    int pct = (int)((val_d / max_d) * 100.0);
                    if (pct > 100) pct = 100;
                    int bar_width = 20;
                    int filled = (pct * bar_width) / 100;
                    if (filled > bar_width) filled = bar_width;
                    char bar[21];
                    memset(bar, '=', (size_t)filled);
                    memset(bar + filled, ' ', (size_t)(bar_width - filled));
                    bar[bar_width] = '\0';
                    printf("[%s] %d%%\n", bar, pct);
                } else {
                    /* An editable field: show its current value, then the placeholder. */
                    printf("[%s: %s]", rd_input_label(b->input_type),
                           (b->value != NULL && b->value[0] != '\0') ? b->value
                           : (b->text[0] != '\0' ? b->text : "____"));
                    putchar('\n');
                }
                break;
            }
            case RD_LINK:
            case RD_PARAGRAPH:
            default:
                /* Inter-block whitespace carries no information in plain text. */
                if (is_blank_text(b->text) && (b->block_break || !line_open)) break;
                if (line_open && b->block_break) { printf("\n\n"); line_open = 0; }
                if (b->kind == RD_LINK && b->href != NULL && b->href[0] != '\0') {
                    printf("%s <%s>", b->text, b->href);
                } else {
                    printf("%s", b->text);
                }
                line_open = 1;
                break;
        }
    }
    if (line_open) putchar('\n');
}

/* Prints the captured Freebug console (the developer-visible JS transcript) to
 * stdout, one entry per line, prefixed with its level and (for located errors)
 * its source name:line:col. Deterministic order; an empty buffer prints just the
 * header so "nothing logged" is unambiguous. */
static void print_console(const fb_buffer *log) {
    size_t n = fb_buffer_count(log);
    printf("\n=== Freebug console (%zu) ===\n", n);
    for (size_t i = 0; i < n; ++i) {
        const fb_entry *e = fb_buffer_at(log, i);
        if (e->file != NULL && e->file[0] != '\0')
            printf("[%s] %s:%d:%d  %s\n", fb_level_name(e->level),
                   e->file, e->line, e->col, e->text);
        else
            printf("[%s] %s\n", fb_level_name(e->level), e->text);
    }
    if (log->overflow) printf("[notice] console output was truncated (buffer full)\n");
}

/* Prints the paint-ready render tree (dom_debug) to stdout. Two-pass: measure, then
 * allocate exactly and format. The dump is bounded by the document; dd_format never
 * overruns and allocates nothing itself. */
static void print_dom(const rd_doc *doc) {
    size_t need = dd_format(doc, NULL, 0);
    if (need == (size_t)-1) { fprintf(stderr, "freedom: error measuring render tree\n"); return; }
    char *buf = (char *)malloc(need + 1);
    if (buf == NULL) {
        fprintf(stderr, "freedom: out of memory while dumping the render tree\n");
        return;
    }
    dd_format(doc, buf, need + 1);
    fputs(buf, stdout);
    free(buf);
}

/* Prints the CSS property inspector (dd_format_css) to stdout. Same contract as
 * print_dom: two-pass measure-then-allocate. */
static void print_dom_css(const rd_doc *doc) {
    size_t need = dd_format_css(doc, NULL, 0);
    if (need == (size_t)-1) { fprintf(stderr, "freedom: error measuring CSS inspector\n"); return; }
    char *buf = (char *)malloc(need + 1);
    if (buf == NULL) {
        fprintf(stderr, "freedom: out of memory while dumping CSS inspector\n");
        return;
    }
    dd_format_css(doc, buf, need + 1);
    fputs(buf, stdout);
    free(buf);
}

/* sf_config.hop_cb without a window: a redirect to a blocked host, or one an extension's rules stop or
 * send elsewhere, is not followed. */
typedef struct headless_hop { const wxs_hdr_ask *a; int page_trusted; /* -1: a document */ const rqm_ask *ask; } headless_hop;

static int headless_hop_ends(void *ctx, const char *from, const char *to, const char *method, long code, const char *headers) {
    const headless_hop *h = (const headless_hop *)ctx;
    char host[512], away[SF_MAX_URL];
    (void)code; (void)headers;
    int no = (h->ask != NULL && !cspr_admits(h->ask, to, 1))
          || rp_host_of(to, host, sizeof host) != 0
          || (g_hosts != NULL && h->page_trusted >= 0 && hb_check_subresource(g_hosts, host, h->page_trusted) == HB_BLOCK)
          || wxs_net_route(h->a->s, to, h->a->initiator, h->a->dest, method, away, sizeof away).verdict != DNR_PASS;
    if (no && getenv("FREEDOM_TRACE_FETCH") != NULL) fprintf(stderr, "fetch[headless] %s -> redirect refused: %s\n", from, to);
    return no;
}

/* Loads html into a fresh tab and prints the structured render of the page.
 * top_url is the page's https origin (for per-image policy decisions) or NULL for
 * a local file. Runs the page's JS when g_headless_js (so --dump-console can show
 * console output/errors). Returns EXIT_OK or EXIT_ERROR; on error no partial output. */
/* tab_fetch_fn for the headless renderer: a policy-checked subresource fetch for page
 * XHR/fetch and external <script src>. ctx is the page's top URL (or NULL for a local
 * file): the RAW url from the worker is resolved against it with ln_resolve, the same
 * gate a click gets (https-only, no downgrade, no foreign scheme), so relative
 * subresources work. Realm-routed (fail-closed); no per-host allowlist here (headless
 * is operator-driven -- enabling --js is the trust signal). The confined worker never
 * touches a socket; this runs in the trusted parent. */
static int headless_fetch_hop(void *ctx, const char *method, const char *url,
                              const char *body, size_t body_len,
                              int *st, char **ob, size_t *ol, char **oct, int hops) {
    const char *base = (const char *)ctx;
    ln_result ln;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (url == NULL) return -1;
    if (base != NULL) {
        if (ln_resolve(base, url, &ln) != LN_OK
            || ln.action != LN_NAVIGATE || ln.kind != LN_TARGET_HTTPS) return -1;
        url = ln.target;
    } else if (strncmp(url, "https://", 8) != 0) {
        return -1; /* no base to resolve against: absolute https only */
    }

    rqm_ask ask = rqm_get_ask(), judged = ask;
    if (ask.initiator == NULL) {                          /* the page itself */
        judged.initiator = base;
        judged.csp = g_headless_csp;
    }
    if (!cspr_admits(&judged, url, 0)) return PF_REFUSED;
    /* The extensions' declarativeNetRequest rules (spec/dnr.md), as in the window. */
    {
        char to[SF_MAX_URL];
        dnr_result dr = wxs_net_route(g_webext, url, ask.initiator != NULL ? ask.initiator : base,
                                      (int)ask.dest, method, to, sizeof to);
        if (dr.verdict != DNR_PASS && getenv("FREEDOM_TRACE_FETCH") != NULL)
            fprintf(stderr, "fetch[headless] %s -> %s by extension rule %d\n", url,
                    dr.verdict == DNR_BLOCK ? "blocked" : "redirected", dr.rule_id);
        if (dr.verdict == DNR_BLOCK) return -1;
        if (dr.verdict == DNR_REDIRECT_URL)      /* a new request, judged from the start */
            return (hops > 0 && strncmp(to, "https://", 8) == 0)
                 ? headless_fetch_hop(ctx, method, to, body, body_len, st, ob, ol, oct, hops - 1) : -1;
        if (dr.verdict == DNR_REDIRECT) {
            size_t n = 0;
            const char *b = wxs_redirect_body(g_webext, dr.ext, dr.path, &n);
            char *rb = b ? (char *)malloc(n + 1) : NULL;
            if (rb == NULL) return -1;
            memcpy(rb, b, n);
            rb[n] = '\0';
            *st = 200; *ob = rb; *ol = n; *oct = strdup(wxs_mime_of(dr.path));
            return 0;
        }
    }
    sf_config cfg = sf_config_default();
    cfg.extra_headers = tab_inflight_request_headers();   /* the page's own XHR/fetch headers */
    cfg.dest = ask.dest;
    cfg.referrer_url = (ask.initiator != NULL) ? ask.initiator : base;
    cfg.opaque = ask.initiator != NULL && ask.opaque;
    cfg.apart = ask.initiator != NULL && ask.apart;
    cfg.top_url = base;
    cfg.share_referrer = g_headless_js;   /* --js=on is this mode's trust signal */
    cfg.referrer_policy = rqm_ask_rpolicy(&ask, ask.initiator == NULL ? g_headless_rpolicy : ask.rpolicy);
    apply_identity(&cfg);
    int page_trusted = 0;
    if (g_hosts != NULL) {
        char host[512];
        if (rp_host_of(url, host, sizeof host) == 0) {
            /* same gate as the GUI fetcher: a trusted page (allow.conf AND js.conf host) is
             * not stopped by the blocklist for its third parties (owner decision 2026-10-26). */
            char ph0[512];
            if (base != NULL && g_js_hosts != NULL && rp_host_of(base, ph0, sizeof ph0) == 0)
                page_trusted = hb_is_allowlisted(g_hosts, ph0) && hb_is_allowlisted(g_js_hosts, ph0);
            if (hb_check_subresource(g_hosts, host, page_trusted) == HB_BLOCK) return -1;
            int allowed = hb_is_allowlisted(g_hosts, host);
            /* An allowlisted host, or any subresource of an operator-trusted (--js=on)
             * page -- its CDN, modules, API -- gets the allowlist's relaxed strength;
             * the certificate is verified either way. */
            /* Double trust + user flag: allow.conf AND JS-on AND --impersonate.
             * Default 0 = hardened PQ-hybrid fallback (Zero Trust). */
            cfg.impersonate = ti_should_impersonate(
                allowed, g_headless_js, user_impersonate_enabled());
        }
    }
    if (global_insecure) { cfg.policy = SF_POLICY_PERMISSIVE; cfg.insecure = 1; }
    if (g_auth_user[0] != '\0') { cfg.username = g_auth_user; cfg.password = g_auth_pass; }
    nr_route route = nr_route_for(url, global_net);
    if (route == NR_ROUTE_BLOCKED) return -1;
    if (route == NR_ROUTE_TOR)      { cfg.proxy_type = SF_PROXY_SOCKS5H; cfg.proxy_address = global_tor_addr; }
    else if (route == NR_ROUTE_I2P) { cfg.proxy_type = SF_PROXY_HTTP;    cfg.proxy_address = global_i2p_addr; }

    sf_response resp;
    memset(&resp, 0, sizeof resp);
    int host_allowed = 0;
    {
        char h2[512];
        if (g_hosts != NULL && rp_host_of(url, h2, sizeof h2) == 0)
            host_allowed = hb_is_allowlisted(g_hosts, h2);
    }
    int page_allowed = 0;
    {
        char ph[512];
        if (g_hosts != NULL && base != NULL && rp_host_of(base, ph, sizeof ph) == 0)
            page_allowed = hb_is_allowlisted(g_hosts, ph);
    }
    int relaxed = host_allowed || page_allowed || g_headless_js;
    wxs_hdr_ask hq = { g_webext, cfg.referrer_url, (int)ask.dest };
    headless_hop hh = { &hq, page_trusted, &judged };
    cfg.hop_cb = headless_hop_ends;
    cfg.hop_ctx = &hh;
    if (g_webext != NULL) { cfg.hdr_cb = wxs_request_headers; cfg.hdr_ctx = &hq; }
    uint64_t t_req0 = now_us();
    sf_status s = sf_request_navigable(url, &cfg, method, body, body_len, &resp, NULL, relaxed);
    if (getenv("FREEDOM_TRACE_FETCH") != NULL)
        fprintf(stderr, "fetch[headless] %s -> %s (sf_status=%d, %.1f ms)\n", url,
                s == SF_OK ? "ok" : "FAIL", (int)s, (double)(now_us() - t_req0) / 1000.0);
    if (s != SF_OK) { sf_response_free(&resp); return -1; }

    if (!rsg_admits(cfg.dest, cfg.referrer_url, resp.final_url != NULL ? resp.final_url : url, resp.content_type, resp.headers)
        || resp.body_len == (size_t)-1) { sf_response_free(&resp); return -1; }
    char *rb = (char *)malloc(resp.body_len + 1);
    if (rb == NULL) { sf_response_free(&resp); return -1; }
    if (resp.body_len != 0) memcpy(rb, resp.body, resp.body_len);
    rb[resp.body_len] = '\0';
    *st = (int)resp.http_code; *ob = rb; *ol = resp.body_len;
    *oct = (resp.content_type != NULL) ? strdup(resp.content_type) : NULL;
    char *eh = wxs_response_headers(&hq, resp.final_url, method, resp.headers);
    tab_report_response_headers(eh != NULL ? eh : resp.headers);   /* what the page's XHR/fetch may read */
    tab_report_final_url(resp.final_url);
    free(eh);
    sf_response_free(&resp);
    return 0;
}

static int headless_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                          int *st, char **ob, size_t *ol, char **oct) {
    return headless_fetch_hop(ctx, method, url, body, body_len, st, ob, ol, oct, WR_MAX_REDIRECTS);
}

/* out_nav (may be NULL): receives an owned copy of the JS-requested navigation
 * target, if any. The tab layer already resolved and policy-gated it against the
 * page's real URL (ln_resolve); the caller still drives it through the normal
 * fetch path, re-applying the full network policy. */


/* Prints the author-CSS drop report for `html`, sorted by occurrence count. The
 * document is re-parsed here on the TRUSTED side rather than plumbed out of the
 * worker: the report is a developer diagnostic about the page's stylesheet text,
 * not a render product, and keeping it out of the IPC codec means it cannot change
 * what the confined renderer does. External <link> sheets are not included -- the
 * worker fetches those -- so the report covers the document's own <style> blocks,
 * which is what a local probe page is made of. */
static void print_css_drops(const char *html, size_t len) {
    hp_document *hdoc = NULL;
    hp_config cfg = hp_config_default();
    if (hp_parse(html, len, &cfg, &hdoc) != HP_OK || hdoc == NULL) {
        printf("CSS drops: (document could not be parsed)\n");
        return;
    }
    css_drop items[CSS_DROPS_REPORT_MAX];
    memset(items, 0, sizeof items);
    css_drop_log log = { items, CSS_DROPS_REPORT_MAX, 0, 0 };
    (void)pv_css_drops(hdoc, 0, NULL, 0, ui_render_viewport_w(), &log);
    hp_document_free(hdoc);

    printf("CSS drops: %zu declaration(s) dropped, %zu distinct\n", log.total, log.n);
    if (log.n == 0) return;
    /* Selection sort by count: the listing is capped at CSS_DROPS_REPORT_MAX, so
     * this is a fixed, tiny bound -- not a data-dependent cost. */
    for (size_t i = 0; i < log.n; ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < log.n; ++j)
            if (items[j].count > items[best].count) best = j;
        if (best != i) { css_drop t = items[i]; items[i] = items[best]; items[best] = t; }
    }
    printf("  %5s  %-13s %-28s %s\n", "count", "cause", "property", "first value");
    for (size_t i = 0; i < log.n; ++i) {
        printf("  %5d  %-13s %-28s %s\n", items[i].count,
               items[i].cause == CSS_DROP_UNKNOWN_PROP ? "unknown-prop" : "bad-value",
               items[i].prop, items[i].val);
    }
}

/* @font-face stash for one headless render (spec/webfont.md b3b): the served
 * extern sheets retained via the tab css sink, freed right after the font
 * pass. Same 16-sheet / 2 MiB bounds as the GUI stash (anti-DoS). */
#define HL_FONT_MAX_SHEETS 16
#define HL_FONT_MAX_BYTES  ((size_t)(2u * 1024u * 1024u))

typedef struct {
    const char *top_url;   /* resolution base, NULL for a local file */
    char       *url[HL_FONT_MAX_SHEETS];
    char       *text[HL_FONT_MAX_SHEETS];
    size_t      len[HL_FONT_MAX_SHEETS];
    size_t      n, bytes;
    unsigned    weights;
} hl_font_stash;

static void hl_font_stash_free(hl_font_stash *s) {
    if (s == NULL) return;
    for (size_t i = 0; i < s->n; ++i) {
        free(s->url[i]);
        free(s->text[i]);
    }
    s->n = 0;
    s->bytes = 0;
}

/* tab_css_sink_fn for headless: retains served 2xx CSS bodies (serial and pool
 * paths alike) with an absolute https sheet URL, or "" when unresolvable (only
 * absolute/data: font URLs stay usable). Over the caps the sheet is dropped. */
static void hl_css_sink(void *vctx, const char *url,
                        const char *body, size_t len,
                        const char *ctype) {
    hl_font_stash *s = (hl_font_stash *)vctx;
    (void)ctype;   /* tab_serve_subreq only calls us for 2xx CSS bodies */
    if (s == NULL || url == NULL || body == NULL || len == 0) return;
    s->weights |= wf_weights_used(body, len);
    if (!wf_declares_face(body, len)) return;
    if (s->n >= HL_FONT_MAX_SHEETS) return;
    if (len > HL_FONT_MAX_BYTES - s->bytes) return;

    char abs[URL_MAX_LEN];
    abs[0] = '\0';
    if (strncmp(url, "https://", 8) == 0) {
        size_t ul = strlen(url);
        if (ul >= sizeof abs) return;
        memcpy(abs, url, ul + 1);
    } else if (strncmp(url, "data:", 5) != 0 && s->top_url != NULL) {
        ln_result ln;
        if (ln_resolve(s->top_url, url, &ln) != LN_OK
            || ln.action != LN_NAVIGATE || ln.kind != LN_TARGET_HTTPS) return;
        size_t tl = strlen(ln.target);
        if (tl >= sizeof abs) return;
        memcpy(abs, ln.target, tl + 1);
    }
    char *ucopy = strdup(abs);
    char *bcopy = (char *)malloc(len + 1);
    if (ucopy == NULL || bcopy == NULL) { free(ucopy); free(bcopy); return; }
    memcpy(bcopy, body, len);
    bcopy[len] = '\0';
    s->url[s->n] = ucopy;
    s->text[s->n] = bcopy;
    s->len[s->n] = len;
    s->n++;
    s->bytes += len;
}

/* wf_fetch_fn around the headless policy gate (font bytes download like any
 * other subresource of this page). data: faces never reach here. */
static int hl_font_fetch(void *vctx, const char *url,
                         int *out_status, char **out_body, size_t *out_len,
                         char **out_ctype) {
    hl_font_stash *s = (hl_font_stash *)vctx;
    const char *top = (s != NULL) ? s->top_url : NULL;
    return headless_fetch((void *)(uintptr_t)top, "GET", url, NULL, 0,
                          out_status, out_body, out_len, out_ctype);
}

typedef struct hl_layout { wc_caps wc; const char *top_url; } hl_layout;

/* tab_layout_fn: the page as a load script finds it, laid out as the export would be. */
static int hl_measure(void *ctx, const pv_view *view, jg_table *out) {
    const hl_layout *h = (const hl_layout *)ctx;
    rd_doc *doc = NULL;
    int ok = rd_build(view, wc_render_caps(h->wc), h->top_url, &doc) == RD_OK && ui_page_geometry(doc, out) == UI_OK;
    rd_free(doc);
    return ok ? 0 : -1;
}

/* Lays the page out as the export will paint it and hands that geometry to a trusted page's JS
 * (spec/js_geom.md). Returns 1 when the worker accepted it. A browser lays out between timers, so
 * the tick loop calls it again: a widget that builds its UI from a timer (TinyMCE) measures real
 * boxes, not the zeros of the first pass. */
static int hl_publish_geometry(tab *t, const tab_page *page, wc_caps wc, const char *top_url) {
    rd_doc *gdoc = NULL;
    int sent = 0;
    if (page->view == NULL) return 0;
    if (rd_build(page->view, wc_render_caps(wc), top_url, &gdoc) == RD_OK) {
        jg_table geom;
        jg_init(&geom);
        if (ui_page_geometry(gdoc, &geom) == UI_OK)
            sent = (tab_set_geometry(t, &geom) == TAB_OK);
        jg_free(&geom);
        rd_free(gdoc);
    }
    return sent;
}

/* The page that shows a document which is not markup, or NULL when it is parsed as it came. A local
 * file has no type (ctype NULL): its path says. Caller frees. */
static char *shown_page(const char *body, size_t len, const char *ctype, const char *path, const char *title, size_t *n) {
    char *image = dl_image_page(body, len, ctype, path, n);
    if (image != NULL) return image;
    return (ctype != NULL ? dl_is_text(ctype) : dl_is_text_path(path)) ? dl_text_page(body, len, title, n) : NULL;
}

static int render_page(const char *html, size_t len, const char *top_url,
                       char **out_nav) {
    tab *t = NULL;
    tab_status ts = tab_open(&t);
    if (ts != TAB_OK) {
        fprintf(stderr, "freedom: failed to open tab worker (status %d)\n", (int)ts);
        return EXIT_ERROR;
    }
    /* The timer pump below ticks up to HL_TICK_MAX times: a tick that left the document
     * untouched sends no view, and the page keeps the one it has (tab_page_keep_view). */
    tab_set_lazy_ticks(t, 1);

    /* Unified capability model (webcaps): headless does not gate by host -- the
     * operator's --js=on / --author-css / --images ARE the trust signal. --js=on
     * grants page-JS network (XHR/fetch + external <script src>) + session cookies;
     * --author-css also authorizes external <link rel=stylesheet> fetches (GET-only
     * at the parent gate; spec/freedom.md §6). The page URL is the resolution base. */
    apply_as_gui(top_url, g_op_js, g_op_css, g_op_images);
    wc_caps wc = g_as_gui ? g_gui_wc
                          : wc_from_flags(g_headless_js, g_author_css,
                                          g_images || getenv("FREEDOM_IMAGES") != NULL);
    if (dl_is_image_page(html, len)) wc.images = true;
    wc.ext_styles = wxs_styles(g_webext, top_url, 0);   /* the user's styles: presentation only */
    tab_set_net_allowed(t, wc.net);
    tab_set_inline_handlers(t, g_headless_inline);
    tab_set_referrer_policy(t, g_headless_rpolicy);
    if (tab_set_csp(t, g_headless_csp) != 0) wc.net = 0;
    (void)tab_set_webgl(t, 1, "/proc/self/exe");   /* served only on allow∩js loads (spec/webgl.md) */
    tab_set_identity(t, g_identity_ser);
    tab_set_css_allowed(t, wc.css);
    {
        size_t wl = 0;
        uint8_t *wb = wxs_bundle_for(g_webext, top_url, 0, &wl);
        tab_set_extensions(t, wb, wl);
        free(wb);
    }

    /* Hito 29 (lookahead prefetch): pre-scan the HTML and download the external
     * stylesheets/scripts the worker will request in parallel, through the same
     * policy-gated headless_fetch. A miss falls back to the serial path. */
    pf_pool subpool;
    pf_gated_fetch gated = { headless_fetch, (void *)(uintptr_t)top_url, NULL };
    if (pf_pool_start_page(&subpool, html, len, top_url, wc.css, wc.net, headless_fetch,
                           (void *)(uintptr_t)top_url) == 0)
        gated.pool = &subpool;
    tab_set_fetcher(t, pf_pooled_fetch, &gated);
    /* @font-face stash (spec/webfont.md b3b): fresh per render; the sink
     * observes every served CSS body (serial and pool paths alike). */
    hl_font_stash fstash;
    memset(&fstash, 0, sizeof fstash);
    fstash.top_url = top_url;
    if (g_headless_js) tab_set_css_sink(t, hl_css_sink, &fstash);

    tab_set_cookie_jar(t, wc.cookies ? sf_document_cookie : NULL, NULL);

    tab_page page;
    memset(&page, 0, sizeof page);
    /* @media width queries evaluate against the fixed headless canvas width, the same
     * width ui_render_png/ui_dump_layout paint at (so responsive pages pick the paint
     * breakpoint, not a normalized-desktop one that then paints narrower). */
    tab_set_viewport_w(t, ui_render_viewport_w());
    timings_ensure_init();
    uint64_t ipc_t0 = now_us();
    hl_layout lay = { wc, top_url };
    tab_set_layout(t, hl_measure, &lay);
    tab_set_live_frames(t, wc.net);              /* hframes runs them below */
    ts = tab_load_full(t, html, len, top_url, wc.js, 0, 0, &page);
    tab_set_layout(t, NULL, NULL);
    if (tab_csp(t) != NULL) {            /* with what the document itself says: its images are asked for below */
        char *own = strdup(tab_csp(t));
        if (own == NULL) wc.images = false;
        else { free(g_headless_csp); g_headless_csp = own; }
    }
    if (timings_enabled()) {
        static const pt_stage stage_of[TAB_PH_N] = { PT_PARSE, PT_STYLE, PT_SCRIPT, PT_VIEW };
        uint64_t left = pt_elapsed_us(ipc_t0, now_us()), waited = 0, us[TAB_PH_N];
        tab_last_subreq_stats(t, NULL, &waited);
        tab_last_phases(t, us);
        us[TAB_PH_SCRIPT] = pt_elapsed_us(waited, us[TAB_PH_SCRIPT]);   /* the wait has its own line */
        for (int i = 0; i < TAB_PH_N; ++i) {
            pt_record(&g_timings, stage_of[i], us[i]);
            left = pt_elapsed_us(us[i], left);
        }
        pt_record(&g_timings, PT_SUBREQ, waited);
        pt_record(&g_timings, PT_IPC, pt_elapsed_us(waited, left));
    }

    /* The prefetch window ends with the load: rebind the direct fetcher and drop
     * the pool (unconsumed results freed, in-flight fetches joined). */
    tab_set_fetcher(t, headless_fetch, (void *)(uintptr_t)top_url);
    if (gated.pool != NULL) pf_pool_finish(&subpool);

    if (ts != TAB_OK) {
        fprintf(stderr, "freedom: failed to load page (status %d)\n", (int)ts);
        tab_close(t);
        hl_font_stash_free(&fstash);
        return EXIT_ERROR;
    }

    /* Author webfonts (spec/webfont.md b3b): with --js=on (the headless trust
     * signal) register the page's faces from the stashed extern sheets + the
     * inline HTML, before layout/paint. The registry is per render, so it is
     * always cleared first (fetch_and_render may paint several pages per
     * process). A NULL top_url (local file) still loads data: faces. */
    if (g_headless_js) {
        tsh_webfont_clear();
        wf_sheet sheets[HL_FONT_MAX_SHEETS];
        for (size_t i = 0; i < fstash.n; ++i) {
            sheets[i].text = fstash.text[i];
            sheets[i].len = fstash.len[i];
            sheets[i].url = fstash.url[i];
        }
        (void)wf_load_document(hl_font_fetch, &fstash, top_url,
                               sheets, fstash.n, html, len, fstash.weights);
    }
    hl_font_stash_free(&fstash);

    /* A trusted page's <iframe>s: one confined worker per frame, painted into their boxes. */
    hl_frames hframes = { t, NULL };
    if (wc.net && top_url != NULL) {
        hframes.host = fh_new(top_url, headless_fetch, (void *)(uintptr_t)top_url,
                              hl_frame_top_msg, &hframes);
        if (hframes.host != NULL && fh_set_policy(hframes.host, g_headless_csp, g_headless_rpolicy) == 0) fh_apply_top(hframes.host, &page);
    }

    /* Real async timers (2026-07-11): pump up to HL_TICK_MAX virtual ticks so a
     * page that renders via setTimeout/setInterval shows its final state in the
     * export. Each tick advances the worker's virtual clock straight to the next
     * pending timer; the shared per-page JS budget still bounds total work. */
    /* A browser lays the page out before its timers fire: hand a trusted (--js=on)
     * page its real geometry now, so a timer/rAF that measures an element sees what
     * the export will paint (spec/js_geom.md). tab_set_geometry sends nothing for an
     * untrusted load. */
    if (wc.net && page.view != NULL) {
        int geom_sent = hl_publish_geometry(t, &page, wc, top_url);
        /* Observer callbacks (lazy loaders) fire on that geometry and may mutate the DOM
         * with no timer pending: pull the refreshed view without advancing the clock. */
        if (geom_sent && page.nav_url == NULL) {
            tab_page refreshed;
            if (tab_tick(t, 0, &refreshed) == TAB_OK) {
                tab_page_keep_view(&page, &refreshed);
                tab_page_free(&page);
                page = refreshed;
            }
        }
    }
    enum { HL_TICK_MAX = 240, HL_GEOM_REPUBLISH_MAX = 16 };
    /* A JS navigation (at load or from a timer) ends the pumping: the page is
     * leaving, and the caller follows page.nav_url through the full policy. */
    for (int tick = 0; tick < HL_TICK_MAX && page.next_timer_ms >= 0 && page.nav_url == NULL;
         ++tick) {
        tab_page ticked;
        /* Re-lay out before the timer fires (bounded: each pass builds the whole document). */
        if (wc.net && tick < HL_GEOM_REPUBLISH_MAX) (void)hl_publish_geometry(t, &page, wc, top_url);
        if (tab_tick(t, page.next_timer_ms, &ticked) != TAB_OK) break;
        tab_page_keep_view(&page, &ticked);
        tab_page_free(&page);
        page = ticked;
        if (hframes.host != NULL) fh_apply_top(hframes.host, &page);
    }

    /* In stdout mode the title leads the output; in PDF mode it is carried inside
     * the document, so stdout stays a single confirmation line. */
    if (g_pdf_out == NULL && g_png_out == NULL && page.title != NULL && page.title_len > 0) {
        printf("%s\n", page.title);
    }

    /* Images stay off by default (Privacy by Default); render_doc prepends the
     * tracking warning when the page declares images. --author-css opts into author
     * styling for the local render only (no network). --images enables image loading
     * AND rendering, including remote fetches (so --download-png --images actually
     * shows images in the bitmap). */
    rdp_caps caps = wc_render_caps(wc);
    rd_doc *doc = NULL;
    uint64_t rd_t0 = now_us();
    rd_status rs = rd_build(page.view, caps, top_url, &doc);
    pt_record(&g_timings, PT_RD_BUILD, pt_elapsed_us(rd_t0, now_us()));
    int out_rc = (rs == RD_OK) ? EXIT_OK : EXIT_ERROR;

    /* With --images the export DECODES the page's allowed images through the still-open
     * confined worker (the same load_images the window uses), so the bitmap shows the
     * real images instead of "image (allowed)" placeholders; without it (Privacy by
     * Default) the plain export draws placeholders. Remote bytes go through the same
     * policy-applying headless_fetch as the page; local file:// images are read from
     * disk. The fetcher ctx is the page origin, exactly like the page/subresource fetch. */
    tab_fetch_fn img_fetch = caps.images ? headless_fetch : NULL;
    void *img_ctx = (void *)(uintptr_t)top_url;

    if (g_pdf_out != NULL) {
        /* Headless vector-PDF export for visual review: write the SAME display list
         * the GUI would paint, to a PDF, without a Wayland window. */
        if (rs == RD_OK && rd_count(doc) > 0) {
            long pages = 0;
            uint64_t paint_t0 = now_us();
            ui_status ur = caps.images
                ? ui_render_pdf_images(doc, t, top_url, img_fetch, img_ctx, g_pdf_out, &pages)
                : ui_render_pdf(doc, g_pdf_out, &pages);
            pt_record(&g_timings, PT_PAINT, pt_elapsed_us(paint_t0, now_us()));
            if (ur != UI_OK) {
                fprintf(stderr, "freedom: could not write PDF to '%s'\n", g_pdf_out);
                out_rc = EXIT_ERROR;
            } else {
                printf("Saved PDF (%ld page%s): %s\n",
                       pages, pages == 1 ? "" : "s", g_pdf_out);
            }
        } else {
            fprintf(stderr, "freedom: nothing to render to PDF for this page\n");
            out_rc = EXIT_ERROR;
        }
    } else if (g_png_out != NULL) {
        /* Headless raster-PNG export for visual review: a single full-height bitmap
         * of the SAME display list the GUI would paint, no Wayland window. */
        if (rs == RD_OK && rd_count(doc) > 0) {
            long img_h = 0;
            uint64_t paint_t0 = now_us();
            double layout_ms = 0.0;
            ui_status ur = (caps.images || timings_enabled())   /* no image is allowed in doc without caps.images */
                ? ui_render_png_frames(doc, t, top_url, img_fetch, img_ctx, hframes.host,
                                       g_png_out, &img_h, &layout_ms)
                : ui_render_png(doc, g_png_out, &img_h);
            pt_record(&g_timings, PT_LAYOUT, (uint64_t)(layout_ms * 1000.0));
            pt_record(&g_timings, PT_PAINT, pt_elapsed_us(paint_t0 + (uint64_t)(layout_ms * 1000.0), now_us()));
            if (ur != UI_OK) {
                fprintf(stderr, "freedom: could not write PNG to '%s'\n", g_png_out);
                out_rc = EXIT_ERROR;
            } else if (img_h <= 0) {       /* a page of nothing but undrawn boxes: no file was written */
                fprintf(stderr, "freedom: nothing to render to PNG for this page\n");
                out_rc = EXIT_ERROR;
            } else {
                printf("Saved PNG (%ld px): %s\n", img_h, g_png_out);
            }
        } else {
            fprintf(stderr, "freedom: nothing to render to PNG for this page\n");
            out_rc = EXIT_ERROR;
        }
    } else if (rs == RD_OK && rd_count(doc) > 0 && !g_dump_dom && !g_dump_layout && !g_dump_css && !g_dump_css_drops) {
        print_doc(doc);
    } else if (!g_dump_dom && !g_dump_layout && !g_dump_css && !g_dump_css_drops && page.text != NULL && page.text_len > 0) {
        printf("\n%s\n", page.text); /* fallback if the display list is empty */
    }

    /* --dump-dom: the agent-readable render tree, printed after any render output
     * (so --dump-dom alone prints just the tree; combined with --download-png it
     * writes the PNG and prints the tree, both MCP-visible). */
    if (g_dump_dom && rs == RD_OK) print_dom(doc);
    /* --dump-layout: the resolved geometry (in-flow boxes + positioned boxes),
     * the layout-side counterpart to --dump-dom. Combined with --download-png it
     * gives both the bitmap and the numbers behind it. */
    if (g_dump_layout && rs == RD_OK) ui_dump_layout(doc);
    /* --dump-css: the resolved CSS property inspector, showing per-element CSS
     * properties as seen by the box engine and painter. */
    if (g_dump_css && rs == RD_OK) print_dom_css(doc);
    /* --dump-css-drops: what the parser threw away, which is the other half of
     * --dump-css. --dump-css shows the properties that survived; this shows the
     * declarations that never made it, split by whether the property is missing or
     * its value grammar is too narrow. */
    if (g_dump_css_drops) print_css_drops(html, len);
    /* --dump-video-url: print the first PV_VIDEO source URL to stdout without
     * truncation, so the user can pipe it to --dump-video or ffmpeg. Looks at
     * the raw pv_view (display list) before rd_free. */
    if (g_dump_video_url && page.view != NULL) {
        size_t nv = pv_count(page.view);
        for (size_t i = 0; i < nv; i++) {
            const pv_run *r = pv_at(page.view, i);
            if (r != NULL && r->kind == PV_VIDEO && r->src != NULL && r->src[0] != '\0') {
                printf("%s\n", r->src);
                break;
            }
        }
    }
    rd_free(doc);
    fh_free(hframes.host);
    hframes.host = NULL;

    /* --eval: one REPL line (command-line API included) against the page worker, the same
     * path as the Freebug window; the value prints to stdout, its console output to stderr. */
    if (g_eval_expr != NULL) {
        tab_eval_result er;
        if (tab_eval(t, g_eval_expr, strlen(g_eval_expr), &er) == TAB_OK) {
            if (er.value != NULL) printf("%s\n", er.value);
            print_console(&er.console);
            tab_eval_result_free(&er);
        }
    }

    /* Developer console (Freebug): show what the page's JS logged and any error. */
    if (g_dump_console) print_console(&page.console);

    timings_dump();

    if (out_nav != NULL) {
        *out_nav = (page.nav_url != NULL && page.nav_url[0] != '\0')
                 ? strdup(page.nav_url) : NULL;
    }

    tab_page_free(&page);
    tab_close(t);
    return out_rc;
}

static const char *sf_reason(sf_status ss) {
    switch (ss) {
        case SF_ERR_TLS_VERSION:  return "TLS version below 1.3";
        case SF_ERR_KEM_NOT_PQ:   return "key exchange is not PQ-hybrid";
        case SF_ERR_WEAK_ALGO:    return "weak certificate/key algorithm (RSA < 3072 / SHA-1)";
        case SF_ERR_CERT_INVALID: return "certificate validation failed";
        case SF_ERR_HANDSHAKE:    return "no secure connection both sides accept";
        case SF_ERR_CERT_REVOKED: return "certificate revoked by its authority";
        case SF_ERR_CERT_UNPROVEN: return "certificate without the proof of validity it requires";
        case SF_ERR_CERT_HIDDEN: return "certificate missing from the public logs";
        case SF_ERR_CERT_NOT_PQ:  return "strict PQ signature missing";
        case SF_ERR_NETWORK:      return "network error";
        case SF_ERR_UNREACHABLE:  return "host unreachable";
        case SF_ERR_TOO_MANY_REDIRECTS: return "too many redirects";
        case SF_ERR_PRIVATE_NET:  return "private network address refused";
        case SF_ERR_CANCELLED:    return "cancelled";
        default:                  return "fetch error";
    }
}

/* Anti-loop cap on JS-requested navigations followed headless (mirrors the GUI's
 * JS_NAV_MAX): a hostile page cannot chain the renderer through endless hops. */
#define HL_JS_NAV_MAX 10

/* Fetches one url with secure_fetch and renders the result. The response body is
 * consumed directly; no extra copy is made. out_nav as in render_page. */
static int fetch_and_render_one(const char *url, char **out_nav) {
    sf_response resp;
    memset(&resp, 0, sizeof resp);
    if (out_nav != NULL) *out_nav = NULL;

    /* Mirror the GUI: a search-engine SPA whose results are built only by client-side
     * JavaScript we cannot fully run (DuckDuckGo's "duckduckgo.com/?q=...") is
     * transparently redirected to its no-JS server-rendered endpoint (see
     * url_search_rewrite). The rewritten URL becomes the fetch AND the render base. */
    char search_rw[URL_MAX_LEN + 1];
    if (url_search_rewrite(url, search_rw, sizeof search_rw) == URL_OK) url = search_rw;
    apply_as_gui(url, g_op_js, g_op_css, g_op_images);

    sf_config cfg = sf_config_default();
    apply_identity(&cfg);
    if (g_hosts != NULL) {
        char host[512];
        if (rp_host_of(url, host, sizeof host) == 0) {
            int allowed = hb_is_allowlisted(g_hosts, host);
            if (allowed) cfg.policy = SF_POLICY_ALLOWLISTED_INSECURE;
            cfg.impersonate = ti_should_impersonate(
                allowed, g_headless_js, user_impersonate_enabled());
        }
    }
    if (global_insecure) { cfg.policy = SF_POLICY_PERMISSIVE; cfg.insecure = 1; }
    if (g_auth_user[0] != '\0') { cfg.username = g_auth_user; cfg.password = g_auth_pass; }

    /* An extension's main_frame rule (spec/dnr.md), as in the window's prepare_fetch. */
    char ext_to[SF_MAX_URL];
    dnr_result dr = wxs_net_route(g_webext, url, NULL, RQM_DOCUMENT, "GET", ext_to, sizeof ext_to);
    if (dr.verdict == DNR_REDIRECT_URL && out_nav != NULL && strncmp(ext_to, "https://", 8) == 0
        && (*out_nav = strdup(ext_to)) != NULL) {
        sf_response_free(&resp);
        return EXIT_OK;
    }
    if (dr.verdict != DNR_PASS) {
        const char *who = wxs_name(g_webext, (size_t)dr.ext);
        fprintf(stderr, "freedom: '%s' blocked by the extension '%s' (rule %d)\n", url, who ? who : "?", dr.rule_id);
        sf_response_free(&resp);
        return EXIT_ERROR;
    }

    /* Socket-level anonymity routing. A .onion/.i2p target whose proxy is not enabled
     * is BLOCKED (fail closed), never leaked over the clearnet. */
    nr_route route = nr_route_for(url, global_net);
    if (route == NR_ROUTE_BLOCKED) {
        fprintf(stderr, "freedom: '%s' is a %s address but its proxy is not enabled "
                "(use --tor/--i2p). Refusing to leak it over clearnet.\n",
                url, nr_realm_name(nr_classify_url(url)));
        sf_response_free(&resp);
        return EXIT_ERROR;
    }
    if (route == NR_ROUTE_TOR) { cfg.proxy_type = SF_PROXY_SOCKS5H; cfg.proxy_address = global_tor_addr; }
    else if (route == NR_ROUTE_I2P) { cfg.proxy_type = SF_PROXY_HTTP; cfg.proxy_address = global_i2p_addr; }
    if (route == NR_ROUTE_TOR || route == NR_ROUTE_I2P)
        cfg.allow_overlay_http = nr_realm_allows_http(nr_classify_url(url));

    /* Follow redirects (e.g. google.com -> www.google.com), re-validating the
     * full policy on every hop. */
    timings_ensure_init();
    uint64_t fetch_t0 = now_us();
    wxs_hdr_ask hq = { g_webext, NULL, RQM_DOCUMENT };
    headless_hop hh = { &hq, -1, NULL };
    cfg.hop_cb = headless_hop_ends;
    cfg.hop_ctx = &hh;
    if (g_webext != NULL) { cfg.hdr_cb = wxs_request_headers; cfg.hdr_ctx = &hq; }
    sf_status ss = sf_get_follow(url, &cfg, &resp, SF_DEFAULT_MAX_REDIRECTS);
    pt_record(&g_timings, PT_FETCH, pt_elapsed_us(fetch_t0, now_us()));
    if (ss != SF_OK) {
        fprintf(stderr, "freedom: fetch failed for '%s' (status %d: %s)\n",
                url, (int)ss, sf_reason(ss));
        sf_response_free(&resp);
        return EXIT_ERROR;
    }

    char doc_url[SF_MAX_URL];        /* a redirected document is the destination's, not url's */
    if (sf_document_url(url, resp.final_url, doc_url, sizeof doc_url) < 0) {
        sf_response_free(&resp);
        return EXIT_ERROR;
    }
    g_headless_rpolicy = (int)rqm_rp_document(rqm_rp_from_headers(resp.headers), (const char *)resp.body, resp.body_len);
    g_headless_inline = csp_headers_inline_attr_ok(resp.headers);
    int no_mem = 0;
    free(g_headless_csp);
    g_headless_csp = cspm_from_headers(resp.headers, &no_mem);
    if (no_mem) { sf_response_free(&resp); return EXIT_ERROR; }
    size_t shown_len = 0;
    char *shown = shown_page((const char *)resp.body, resp.body_len, resp.content_type != NULL ? resp.content_type : "",
                             NULL, doc_url, &shown_len);
    int rc = shown != NULL ? render_page(shown, shown_len, doc_url, out_nav)
           : dl_is_text(resp.content_type) ? EXIT_ERROR
           : render_page((const char *)resp.body, resp.body_len, doc_url, out_nav);
    free(shown);
    sf_response_free(&resp);
    return rc;
}

/* Fetches and renders url, then follows any JS-requested navigation (location.href=
 * / assign / replace) the same way the GUI does: each hop re-enters the normal fetch
 * path, so the FULL policy re-applies, with a hard anti-loop cap. Without this, a
 * page whose script immediately forwards elsewhere (e.g. a search engine's
 * JS-capability interstitial) renders as an empty husk instead of its destination. */
static int fetch_and_render(const char *url) {
    char *cur = NULL;
    int rc = EXIT_ERROR;
    for (int hop = 0; hop <= HL_JS_NAV_MAX; ++hop) {
        char *nav = NULL;
        rc = fetch_and_render_one((cur != NULL) ? cur : url, g_headless_js ? &nav : NULL);
        free(cur);
        cur = NULL;
        if (nav == NULL) break;
        if (hop == HL_JS_NAV_MAX) { free(nav); break; } /* cap reached: keep last render */
        fprintf(stderr, "freedom: following JS navigation to '%s'\n", nav);
        cur = nav;
    }
    free(cur);
    return rc;
}

/* Renders a local file with a file:// origin (its realpath) exactly like the GUI
 * (build_file_origin): render_doc then resolves relative image src against it,
 * confined to the document's directory (url_resolve_file -- no "../" escape, no
 * remote/foreign scheme), so `--images` on a local page shows its local images
 * instead of "invalid URL" placeholders. If realpath fails, top stays NULL (image
 * decisions fail closed). A JS navigation the page requests -- at load, or from a
 * timer the headless pump fires -- is followed like fetch_and_render does: already
 * gated by the parent (ln_resolve: a local target stays under the document's
 * directory, a remote one must be https), bounded by HL_JS_NAV_MAX hops. */
static int render_local(const char *target, int hop) {
    size_t len = 0;
    timings_ensure_init();
    uint64_t fetch_t0 = now_us();
    char *html = read_file(target, &len);
    if (html != NULL) {
        size_t n = 0;
        char *page = shown_page(html, len, NULL, target, target, &n);
        if (page != NULL) { free(html); html = page; len = n; }
    }
    pt_record(&g_timings, PT_FETCH, pt_elapsed_us(fetch_t0, now_us()));
    if (html == NULL) {
        fprintf(stderr, "freedom: cannot read '%s'\n", target);
        return EXIT_ERROR;
    }
    char abs[PATH_MAX];
    char origin[PATH_MAX + 8];
    const char *top = NULL;
    if (realpath(target, abs) != NULL) {
        int on = snprintf(origin, sizeof origin, "file://%s", abs);
        if (on > 0 && (size_t)on < sizeof origin) top = origin;
    }
    char *nav = NULL;
    g_headless_inline = 1;   /* a file has no response headers; its <meta> still counts */
    int rc = render_page(html, len, top, g_headless_js ? &nav : NULL);
    free(html);
    if (nav == NULL) return rc;
    if (hop >= HL_JS_NAV_MAX) { free(nav); return rc; }   /* cap: keep last render */
    fprintf(stderr, "freedom: following JS navigation to '%s'\n", nav);
    if (strncmp(nav, "file:", 5) == 0) {
        /* ln_resolve's local target: "file:/abs" (also accept "file:///abs"). */
        const char *path = nav + 5;
        if (strncmp(path, "//", 2) == 0) path += 2;
        rc = render_local(path, hop + 1);
    } else {
        rc = fetch_and_render(nav);
    }
    free(nav);
    return rc;
}

static int run_headless(const char *target) {
    headless_load_hosts();
    if (is_https_url(target) || is_overlay_http(target)) {
        return fetch_and_render(target);
    }
    return render_local(target, 0);
}

/* Builds the TLS + proxy config for a headless fetch against `url`, same gate
 * as the GUI thread uses for video fetches (fetch_follow_navigable in browser_ui).
 * Returns 0 on success, -1 if the host is in a blocked realm. */
static int build_fetch_config(const char *url, sf_config *cfg,
                               int *allowlisted) {
    *cfg = sf_config_default();
    apply_identity(cfg);
    *allowlisted = 0;
    if (url == NULL) return -1;
    char host[512];
    if (rp_host_of(url, host, sizeof host) != 0) return 0;
    if (g_hosts != NULL)
        *allowlisted = hb_is_allowlisted(g_hosts, host);
    if (global_insecure) { cfg->policy = SF_POLICY_PERMISSIVE; cfg->insecure = 1; }
    nr_route route = nr_route_for(url, global_net);
    if (route == NR_ROUTE_BLOCKED) return -1;
    if (route == NR_ROUTE_TOR) {
        cfg->proxy_type = SF_PROXY_SOCKS5H; cfg->proxy_address = global_tor_addr;
    } else if (route == NR_ROUTE_I2P) {
        cfg->proxy_type = SF_PROXY_HTTP;    cfg->proxy_address = global_i2p_addr;
    }
    cfg->impersonate = ti_should_impersonate(
        *allowlisted, 0, 0);
    return 0;
}

/* Fetches a URL with TLS fallbacks (PQ-hybrid -> classical KE -> allowlisted
 * insecure), same chain as fetch_follow_navigable in the GUI. Returns SF_OK
 * on success with resp populated. */
static sf_status video_fetch_with_fallback(const char *url, sf_config *cfg,
                                            int allowlisted, sf_response *resp) {
    return sf_get_follow_navigable(url, cfg, resp, NULL, allowlisted);
}

/* Fetches a video URL and writes the raw stream to `out_fp`. For HLS (.m3u8),
 * parses the playlist and concatenates all MPEG-TS segments into one stream.
 * For progressive files (MP4/WebM), writes the response body as-is.
 * Returns EXIT_OK on success, EXIT_ERROR on failure. */
static int dump_video_stream(const char *url, FILE *out_fp) {
    sf_config cfg;
    int allowlisted = 0;
    if (build_fetch_config(url, &cfg, &allowlisted) != 0) {
        fprintf(stderr, "freedom: video realm blocked\n");
        return EXIT_ERROR;
    }

    sf_response resp;
    memset(&resp, 0, sizeof resp);
    sf_status s = video_fetch_with_fallback(url, &cfg, allowlisted, &resp);
    if (s != SF_OK || resp.http_code != 200 || resp.body == NULL) {
        fprintf(stderr, "freedom: video fetch failed (status %d, http %d)\n",
                (int)s, (int)resp.http_code);
        sf_response_free(&resp);
        return EXIT_ERROR;
    }

    hls_playlist *pl = NULL;
    int is_hls = (hls_parse((const char *)resp.body, resp.body_len, &pl) == HLS_OK);

    if (is_hls && pl->count > 0) {
        if (pl->is_variant && pl->nvariants > 0) {
            size_t vi = hls_select_variant(pl, 1920, 1080);
            if (vi == (size_t)-1) {
                hls_playlist_free(pl); sf_response_free(&resp);
                return EXIT_ERROR;
            }
            char var_url[4096];
            size_t vn = hls_resolve_url(url, pl->variants[vi].url,
                                         var_url, sizeof var_url);
            hls_playlist_free(pl); sf_response_free(&resp);
            if (vn == 0) return EXIT_ERROR;
            return dump_video_stream(var_url, out_fp);
        }

        char base_url[4096];
        size_t blen = strlen(url);
        if (blen >= sizeof base_url) blen = sizeof base_url - 1;
        memcpy(base_url, url, blen);
        base_url[blen] = '\0';
        /* Cap segments to avoid infinite download on a full episode.
         * User can adjust by running --dump-video directly on the m3u8
         * with --insecure if they want the whole thing. */
        size_t nsegs = pl->count;
        enum { DV_MAX_SEGMENTS = 8 };
        if (nsegs > DV_MAX_SEGMENTS) nsegs = DV_MAX_SEGMENTS;
        size_t segs = 0;
        for (size_t i = 0; i < nsegs; i++) {
            char abs_url[4096];
            size_t n = hls_resolve_url(base_url, pl->segments[i].url,
                                        abs_url, sizeof abs_url);
            if (n == 0) continue;

            sf_response sresp;
            memset(&sresp, 0, sizeof sresp);
            s = video_fetch_with_fallback(abs_url, &cfg, allowlisted, &sresp);
            if (s != SF_OK || sresp.body == NULL) {
                sf_response_free(&sresp);
                fprintf(stderr, "freedom: segment %zu fetch failed\n", i);
                continue;
            }
            if (fwrite(sresp.body, 1, sresp.body_len, out_fp) != sresp.body_len) {
                sf_response_free(&sresp);
                hls_playlist_free(pl);
                sf_response_free(&resp);
                return EXIT_ERROR;
            }
            sf_response_free(&sresp);
            segs++;
        }
        hls_playlist_free(pl);
        sf_response_free(&resp);
        fprintf(stderr, "freedom: wrote %zu segments\n", segs);
        return (segs > 0) ? EXIT_OK : EXIT_ERROR;
    }

    hls_playlist_free(pl);
    size_t wrote = fwrite(resp.body, 1, resp.body_len, out_fp);
    sf_response_free(&resp);
    if (wrote != resp.body_len) {
        fprintf(stderr, "freedom: write error\n");
        return EXIT_ERROR;
    }
    fprintf(stderr, "freedom: wrote %zu bytes (progressive)\n", wrote);
    return EXIT_OK;
}

/* --dump-video handler: fetches a video URL and writes the stream to a file
 * or stdout. */
static int run_dump_video(const char *url) {
    if (url == NULL) { fprintf(stderr, "freedom: no URL given for --dump-video\n"); return EXIT_ERROR; }
    headless_load_hosts();
    FILE *out = stdout;
    int close_out = 0;
    if (g_video_out != NULL && strcmp(g_video_out, "-") != 0) {
        out = fopen(g_video_out, "wb");
        if (out == NULL) {
            fprintf(stderr, "freedom: cannot open '%s' for writing\n", g_video_out);
            return EXIT_ERROR;
        }
        close_out = 1;
    }
    int rc = dump_video_stream(url, out);
    fflush(out);
    if (close_out) fclose(out);
    return rc;
}

/* --ext-backgrounds=MS: runs the user's extension backgrounds for MS milliseconds and reports what
 * they printed (diagnosis; spec/ext_background.md). Messages they send have no page to go to. */
static int run_ext_backgrounds(long ms) {
    headless_load_hosts();
    xh_group *g = xh_group_start(g_webext, NULL, 1);
    if (g == NULL) { fprintf(stderr, "freedom: no extension has a background\n"); wxs_free(g_webext); return EXIT_OK; }
    xa_state *api = xa_new();
    for (size_t i = 0; api != NULL && i < wxs_count(g_webext) && i < XA_MAX_EXTS; ++i) {
        size_t ml = 0;
        const char *mj = wxs_manifest_json(g_webext, i, &ml);
        if (mj != NULL) (void)xa_add_ext(api, (uint16_t)i, mj, ml);
    }
    struct timespec t0, tn;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (;;) {
        clock_gettime(CLOCK_MONOTONIC, &tn);
        long el = (long)((tn.tv_sec - t0.tv_sec) * 1000L + (tn.tv_nsec - t0.tv_nsec) / 1000000L);
        if (el >= ms) break;
        struct pollfd pf = { xh_group_fd(g), POLLIN, 0 };
        if (poll(&pf, 1, (int)(ms - el)) <= 0) continue;
        xh_out out[64];
        size_t n = xh_group_take(g, out, 64);
        for (size_t i = 0; i < n; ++i) {
            char *rep = NULL;
            size_t rl = 0;
            xa_result f;
            if (out[i].data == NULL) fprintf(stderr, "freedom: extension %u: background ended\n", (unsigned)out[i].ext);
            else if (xa_wire(api, out[i].ext, out[i].data, out[i].len, &rep, &rl, &f) == 1) {
                fprintf(stderr, "freedom: extension %u calls: %.160s -> %.120s\n", (unsigned)out[i].ext, out[i].data, rep ? rep : "(dropped)");
                if (f.scripts_changed || f.rulesets_changed)
                    fprintf(stderr, "freedom: extension %u %s%s: %s, %zu network rules\n", (unsigned)out[i].ext,
                            f.scripts_changed ? "registered scripts" : "", f.rulesets_changed ? " network rules" : "",
                            wxs_apply_api(g_webext, api, out[i].ext, &f) == 0 ? "applied" : "NOT applied",
                            wxs_net_rule_count(g_webext));
                if (f.changes != NULL) (void)xh_group_post(g, out[i].ext, f.changes, f.changes_len);
                if (f.n_targets > 0) fprintf(stderr, "freedom: extension %u injects %zu file(s) (no windows here)\n", (unsigned)out[i].ext, f.n_files);
                if (rep != NULL) (void)xh_group_post(g, out[i].ext, rep, rl);
                free(rep);
                xa_result_free(&f);
            } else fprintf(stderr, "freedom: extension %u says: %.200s\n", (unsigned)out[i].ext, out[i].data);
            free(out[i].data);
        }
    }
    xh_group_free(g);
    xa_free(api);
    wxs_free(g_webext);
    return EXIT_OK;
}

int main(int argc, char **argv) {
    /* A per-tab worker is spawned by re-exec'ing this binary (tab.c fork+exec) so it
     * inherits none of the GUI's memory. When invoked as --tab-worker, run the confined
     * worker loop and never return. Similarly, --media-decoder starts the decoder helper
     * (a separate process, sandboxed, that decodes H.264/H.265 TS segments via FFmpeg). */
    if (argc >= 4 && strcmp(argv[1], "--media-decoder") == 0) {
        int out_fd = (int)strtol(argv[2], NULL, 10);
        int cmd_fd = (int)strtol(argv[3], NULL, 10);
        if (out_fd > 0 && cmd_fd > 0)
            media_decoder_run(out_fd, cmd_fd);
        _exit(1);
    }
    if (argc >= 2 && strcmp(argv[1], "--gpu-process") == 0) {
        gpu_proc_main(0, 1);   /* confines itself before loading the driver (spec/webgl.md) */
        _exit(0);
    }
    tab_worker_dispatch(argc, argv);

    int headless = 0;
    int js_on = 0; /* the --js flag resolved to "on" (headless then runs JS) */
    const char *target = NULL;

    for (int i = 1; i < argc; ++i) {
        const char *arg = argv[i];
        if (strcmp(arg, "--help") == 0 || strcmp(arg, "-h") == 0) {
            print_usage(stdout, argv[0]);
            return EXIT_OK;
        }
        if (strcmp(arg, "--version") == 0 || strcmp(arg, "-V") == 0) {
            printf("Freedom %s\n", freedom_build);
            return EXIT_OK;
        }
        if (strcmp(arg, "--headless") == 0 || strcmp(arg, "-H") == 0) {
            headless = 1;
        } else if (strncmp(arg, "--download-pdf=", 15) == 0) {
            /* Bare "--download-pdf" (no =PATH) falls through to the unknown-option
             * branch below -> usage error: never guess an output path. */
            const char *path = arg + 15;
            if (path[0] == '\0') {
                fprintf(stderr, "freedom: --download-pdf requires a non-empty PATH\n");
                print_usage(stderr, argv[0]);
                return EXIT_USAGE;
            }
            g_pdf_out = path;
            headless = 1; /* PDF export is a headless operation (no window) */
        } else if (strncmp(arg, "--ext-backgrounds=", 18) == 0) {
            char *end = NULL;
            long ms = strtol(arg + 18, &end, 10);
            if (end == arg + 18 || *end != '\0' || ms <= 0 || ms > 600000) {
                fprintf(stderr, "freedom: --ext-backgrounds needs a duration in ms (1..600000)\n");
                return EXIT_USAGE;
            }
            return run_ext_backgrounds(ms);
        } else if (strncmp(arg, "--download-png=", 15) == 0) {
            /* Bare "--download-png" (no =PATH) falls through to the unknown-option
             * branch below -> usage error: never guess an output path. */
            const char *path = arg + 15;
            if (path[0] == '\0') {
                fprintf(stderr, "freedom: --download-png requires a non-empty PATH\n");
                print_usage(stderr, argv[0]);
                return EXIT_USAGE;
            }
            g_png_out = path;
            headless = 1; /* PNG export is a headless operation (no window) */
        } else if (strcmp(arg, "--as-gui") == 0) {
            g_as_gui = 1;
        } else if (strncmp(arg, "--as-host=", 10) == 0 && arg[10] != '\0') {
            g_as_gui = 1;
            g_as_host = arg + 10;
        } else if (strcmp(arg, "--author-css") == 0) {
            g_author_css = 1; /* author CSS in the headless render + external sheet fetch */
        } else if (strcmp(arg, "--images") == 0) {
            g_images = 1; /* image loading in the headless render */
        } else if (strncmp(arg, "--user=", 7) == 0) {
            const char *val = arg + 7;
            const char *colon = strchr(val, ':');
            if (colon == NULL || colon == val || *(colon + 1) == '\0') {
                fprintf(stderr, "freedom: --user requires 'username:password'\n");
                return EXIT_USAGE;
            }
            size_t ulen = (size_t)(colon - val);
            if (ulen >= sizeof g_auth_user) ulen = sizeof g_auth_user - 1;
            memcpy(g_auth_user, val, ulen);
            g_auth_user[ulen] = '\0';
            snprintf(g_auth_pass, sizeof g_auth_pass, "%s", colon + 1);
        } else if (strcmp(arg, "--insecure") == 0 || strcmp(arg, "-I") == 0) {
            global_insecure = 1;
        } else if (strcmp(arg, "--impersonate") == 0) {
            g_user_impersonate = 1;
        } else if (strcmp(arg, "--tor") == 0) {
            global_net.tor_enabled = 1;
        } else if (strncmp(arg, "--tor=", 6) == 0) {
            global_net.tor_enabled = 1;
            snprintf(global_tor_addr, sizeof global_tor_addr, "%s", arg + 6);
        } else if (strcmp(arg, "--i2p") == 0) {
            global_net.i2p_enabled = 1;
        } else if (strncmp(arg, "--i2p=", 6) == 0) {
            global_net.i2p_enabled = 1;
            snprintf(global_i2p_addr, sizeof global_i2p_addr, "%s", arg + 6);
        } else if (strcmp(arg, "--torify") == 0) {
            global_net.tor_enabled = 1;
            global_net.torify_clearnet = 1;
        } else if (strcmp(arg, "--js") == 0) {
            setenv("FREEDOM_JS", "on", 1);            /* GUI reads FREEDOM_JS */
            js_on = 1;                                 /* headless: run JS too */
        } else if (strncmp(arg, "--js=", 5) == 0) {
            setenv("FREEDOM_JS", arg + 5, 1);          /* off|allowlist|on */
            js_on = (jsp_mode_from_str(arg + 5) == JSP_ON); /* headless runs JS only on 'on' */
        } else if (strncmp(arg, "--eval=", 7) == 0 && arg[7] != '\0') {
            g_eval_expr = arg + 7;
            js_on = 1;         /* the REPL needs the page's JS context */
            headless = 1;
        } else if (strncmp(arg, "--dump-pane=", 12) == 0) {
            /* TAB[:ARG], ARG = selector / script number / URL filter. The expression is the
             * one the Freebug window runs (fb_panes), so the two can never disagree. */
            const char *spec = arg + 12;
            const char *colon = strchr(spec, ':');
            char name[16];
            size_t nl = colon != NULL ? (size_t)(colon - spec) : strlen(spec);
            if (nl == 0 || nl >= sizeof name) { fprintf(stderr, "--dump-pane: unknown tab\n"); return 2; }
            memcpy(name, spec, nl);
            name[nl] = '\0';
            int ptab = fbp_tab_from_name(name);
            const char *targ = colon != NULL ? colon + 1 : "";
            if (!fbp_is_pane(ptab) ||
                fbp_expr(ptab, targ, strlen(targ), g_pane_expr, sizeof g_pane_expr) == 0) {
                fprintf(stderr, "--dump-pane: expected html|css|script|net[:argument] (argument <= %d bytes)\n",
                        FBP_SELECTOR_MAX);
                return 2;
            }
            g_eval_expr = g_pane_expr;
            js_on = 1;
            headless = 1;
        } else if (strcmp(arg, "--dump-console") == 0) {
            g_dump_console = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-dom") == 0) {
            g_dump_dom = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-css") == 0) {
            g_dump_css = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-css-drops") == 0) {
            g_dump_css_drops = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-timings") == 0) {
            g_dump_timings = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-layout") == 0) {
            g_dump_layout = 1;
            headless = 1;      /* it is a headless diagnostic (no window) */
        } else if (strcmp(arg, "--dump-video-url") == 0) {
            g_dump_video_url = 1;
            headless = 1;
        } else if (strncmp(arg, "--dump-video=", 13) == 0) {
            const char *path = arg + 13;
            if (path[0] == '\0') {
                fprintf(stderr, "freedom: --dump-video requires a non-empty PATH (use '-' for stdout)\n");
                print_usage(stderr, argv[0]);
                return EXIT_USAGE;
            }
            g_video_out = path;
            headless = 1;
        } else if (arg[0] == '-') {
            fprintf(stderr, "freedom: unknown option '%s'\n", arg);
            print_usage(stderr, argv[0]);
            return EXIT_USAGE;
        } else {
            target = arg;
        }
    }

    /* --dump-console always runs JS (a console dump with JS off is pointless), so it
     * forces JS on regardless of any --js flag's order; otherwise headless runs JS
     * only when --js resolved to "on". */
    g_headless_js = g_dump_console || js_on;
    g_op_js = g_headless_js;
    g_op_css = g_author_css;
    g_op_images = g_images || getenv("FREEDOM_IMAGES") != NULL;

    if (g_video_out != NULL) {
        if (target == NULL) {
            fprintf(stderr, "freedom: --dump-video requires a URL argument\n");
            return EXIT_USAGE;
        }
        return run_dump_video(target);
    }

    if (headless) {
        if (target == NULL) {
            print_usage(stderr, argv[0]);
            return EXIT_USAGE;
        }
        return run_headless(target);
    }

    /* GUI mode: optional start URL/file. */
    (void)wd_resolve_env();
    if (global_insecure) {
        fprintf(stderr, "freedom: --insecure: certificate verification is OFF for this session\n");
        ui_set_operator_insecure(1);
    }
    ui_status ust = ui_run_browser(target);
    if (ust == UI_ERR_DISPLAY)
        fprintf(stderr, "freedom: cannot connect to a Wayland display (WAYLAND_DISPLAY=%s, "
                        "XDG_RUNTIME_DIR=%s); start a compositor or export WAYLAND_DISPLAY\n",
                getenv("WAYLAND_DISPLAY") ? getenv("WAYLAND_DISPLAY") : "(unset)",
                getenv("XDG_RUNTIME_DIR") ? getenv("XDG_RUNTIME_DIR") : "(unset)");
    else if (ust != UI_OK)
        fprintf(stderr, "freedom: GUI failed to start (status %d)\n", (int)ust);
    return (ust == UI_OK) ? EXIT_OK : EXIT_ERROR;
}
