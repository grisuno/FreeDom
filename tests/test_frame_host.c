#define _POSIX_C_SOURCE 200809L
/*
 * test_frame_host -- CMocka suite for the trusted-parent iframe host, over REAL confined workers:
 * an <iframe> opens a frame worker, messages are routed with origin checks in both directions,
 * a mismatched targetOrigin is dropped, and removing the iframe closes its worker.
 */
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdatomic.h>
#include <string.h>
#include <time.h>

#include <cmocka.h>

#include "frame_broker.h"
#include "frame_host.h"
#include "media_frames.h"
#include "tiny_mp4.h"
#include "msg_port.h"
#include "req_meta.h"
#include "tab.h"

static const char TOP_PAGE[] =
    "<html><body><iframe id=\"f\" src=\"https://rc.test/anchor\"></iframe><script>"
    "window.addEventListener('message',function(e){"
    "  document.getElementById('f').contentWindow.postMessage('ack:'+e.data.hello,'https://rc.test'); });"
    "</script></body></html>";

static const char FRAME_PAGE[] =
    "<html><body><script>"
    "window.addEventListener('message',function(e){"
    "  parent.postMessage({done:e.data,origin:e.origin},'https://top.test'); });"
    "parent.postMessage({hello:1},'https://top.test');"
    "parent.postMessage({leak:1},'https://evil.test');"
    "</script></body></html>";

static char  g_log[4][256];
static int   g_nlog;
static int   g_fetches;

static int   g_keep_loads;   /* load notifications (relation l<token>) are kept only when set */
static void on_top_msg(void *ctx, const char *data, size_t len) {
    (void)ctx;
    const char *nl = memchr(data, '\n', len);
    if (!g_keep_loads && nl != NULL && (size_t)(nl - data) + 1 < len && nl[1] == 'l') return;
    if (g_nlog < 4 && len < sizeof g_log[0]) { memcpy(g_log[g_nlog], data, len); g_log[g_nlog][len] = '\0'; g_nlog++; }
}

static int stub_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://rc.test/anchor") != 0) return -1;
    g_fetches++;
    *ob = strdup(FRAME_PAGE);
    *ol = sizeof FRAME_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

/* A frame that opens a popup on a click (the "Sign in with Google" button shape, spec/frame_broker.md
 * section 6) and relays what its popup tells it to its parent. */
static const char BTN_PAGE[] =
    "<html><body><button id=\"g\">Sign in</button><script>"
    "var pop=null;"
    "document.getElementById('g').addEventListener('click',function(){ pop=window.open('https://idp.test/select'); });"
    "window.addEventListener('message',function(e){"
    "  if(e.source===pop) parent.postMessage({credential:e.data.c},'https://top.test'); });"
    "</script></body></html>";
static const char BTN_TOP[] =
    "<html><body><iframe src=\"https://btn.test/b\"></iframe></body></html>";

static int btn_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://btn.test/b") != 0) return -1;
    *ob = strdup(BTN_PAGE);
    *ol = sizeof BTN_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

/* Who embeds a frame asks for it, under its own policies (spec/csp.md). */
static char g_asker[512];
static int nest_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    const rqm_ask a = rqm_get_ask();
    size_t n = strlen(g_asker);
    (void)snprintf(g_asker + n, sizeof g_asker - n, "%s<%s|%s|%d|%d|%d\n", url, a.initiator, a.csp != NULL ? a.csp : "-", a.rpolicy, a.own_rp,
                   (int)a.dest);
    *ob = strdup(strstr(url, "/outer") != NULL
        ? "<html><head><meta http-equiv=Content-Security-Policy content=\"img-src 'self'\"></head><body><iframe src='https://in.test/inner'></iframe></body></html>"
        : "<html><body>in</body></html>");
    *ol = strlen(*ob);
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void test_the_embedder_asks(void **state) {
    (void)state;
    static const char HTML[] = "<html><body><iframe referrerpolicy=no-referrer src='https://out.test/outer'></iframe></body></html>";
    char want[512];
    tab *top = NULL;
    tab_page p;
    g_asker[0] = '\0';
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", nest_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    char csp[] = "font-src 'none'";
    assert_int_equal(fh_set_policy(h, csp, RQM_RP_ORIGIN), 0);
    csp[0] = '#';                                      /* it keeps its own copy */
    assert_int_equal(tab_load_full(top, HTML, sizeof HTML - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 6; ++i) (void)fh_tick(h, 20);
    (void)snprintf(want, sizeof want, "https://out.test/outer<https://top.test/|font-src 'none'|%d|1|%d\n"
                   "https://in.test/inner<https://out.test/outer|img-src 'self'|0|0|%d\n", (int)RQM_RP_ORIGIN, (int)RQM_IFRAME, (int)RQM_IFRAME);
    assert_string_equal(g_asker, want);
    fh_free(h);
    tab_close(top);
}

static uint32_t g_next_uid, g_sink_uid, g_gone_uid;
static int g_sink_tok, g_sink_nopen;
static char g_sink_url[128];

static uint32_t uid_src(void *ctx) { (void)ctx; return ++g_next_uid; }
static int g_port_echo_seen;
static void win_sink(void *ctx, uint32_t uid, const char *url, const tab_page *page) {
    (void)ctx;
    if (page == NULL) { g_gone_uid = uid; return; }
    for (size_t i = 0; i < page->nws; ++i)
        if (page->ws[i].kind == TAB_WS_PORT_POST && strstr(page->ws[i].data, ":1\n\n{\"echo\":\"ping\"}") != NULL)
            g_port_echo_seen = 1;
    if (page->nopen > 0) {
        g_sink_uid = uid; g_sink_nopen = (int)page->nopen; g_sink_tok = page->open_tokens[0];
        snprintf(g_sink_url, sizeof g_sink_url, "%s|%s", url, page->open_urls[0]);
    }
}

static void test_frame_window_click_open_and_message(void **state) {
    (void)state;
    g_nlog = 0; g_next_uid = 100; g_sink_uid = 0; g_gone_uid = 0; g_sink_nopen = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", btn_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    fh_set_window_hooks(h, uid_src, win_sink, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, BTN_TOP, sizeof BTN_TOP - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    uint32_t uid = fh_frame_uid(h, "https://btn.test/b");
    assert_int_equal(uid, 101);
    assert_string_equal(fh_window_url(h, uid), "https://btn.test/b");
    uint32_t uids[4] = { 0 };
    assert_int_equal(fh_window_uids(h, uids, 4), 1);   /* storage.onChanged reaches this frame */
    assert_int_equal(uids[0], 101);
    assert_int_equal(fh_window_uids(h, uids, 0), 0);
    assert_int_equal(fh_window_uids(NULL, uids, 4), 0);
    tab *ft = NULL;
    const pv_view *v = fh_frame_view(h, "https://btn.test/b", &ft);
    assert_non_null(v);
    dom_node_id nid = DOM_NODE_NONE;
    for (size_t i = 0; i < v->count; ++i)
        if (v->runs[i].text != NULL && strstr(v->runs[i].text, "Sign in") != NULL) nid = v->runs[i].node_id;
    assert_true(nid != DOM_NODE_NONE);
    assert_int_equal(fh_window_click(h, uid, nid), 0);
    assert_int_equal(g_sink_uid, uid);                 /* the frame opened a popup on the click */
    assert_int_equal(g_sink_nopen, 1);
    assert_int_equal(g_sink_tok, 1);
    assert_string_equal(g_sink_url, "https://btn.test/b|https://idp.test/select");
    /* the popup answers its opener (the frame); the frame relays to the top */
    static const char m[] = "https://idp.test\nw1\n\n{\"c\":\"jwt\"}";
    assert_int_equal(fh_window_busy(h, uid), 0);
    assert_int_equal(fh_window_busy(h, 0xffffffu), 0);
    assert_int_equal(fh_window_event(h, uid, TAB_WSE_WIN_MSG, 0, m, sizeof m - 1), 0);
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "https://btn.test\nc1\n\n{\"credential\":\"jwt\"}");
    assert_int_equal(fh_window_click(h, 999, nid), -1);
    fh_free(h);
    assert_int_equal(g_gone_uid, uid);                 /* teardown tells the owner the window is gone */
    tab_close(top);
}

/* The bscframe shape (spec/msg_port.md): the frame hands its parent one end of a MessageChannel and
 * the parent talks back over e.ports[0]; the frame answers through the channel too. */
static const char PORT_FRAME[] =
    "<html><body><script>"
    "var ch=new MessageChannel();"
    "ch.port1.onmessage=function(e){ ch.port1.postMessage({echo:e.data}); };"
    "parent.postMessage({hello:'port'},'https://top.test',[ch.port2]);"
    "</script></body></html>";
static const char PORT_TOP[] =
    "<html><body><p id=\"o\">idle</p><iframe src=\"https://bsc.test/f\"></iframe><script>"
    "var port=null;"
    "window.addEventListener('message',function(e){ port=e.ports[0];"
    "  document.getElementById('o').textContent='ports '+e.ports.length;"
    "  port.onmessage=function(m){ document.getElementById('o').textContent='echo '+m.data.echo; };"
    "  port.postMessage('ping'); });"
    "</script></body></html>";

static int port_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://bsc.test/f") != 0) return -1;
    *ob = strdup(PORT_FRAME);
    *ol = sizeof PORT_FRAME - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static mp_table g_ports;
static size_t port_hook(void *ctx, uint32_t from, uint32_t to, const char *ports, size_t len,
                        char *out, size_t cap) {
    (void)ctx;
    mp_ref r[MP_MAX_PER_MSG];
    int k = mp_parse(ports, len, r, MP_MAX_PER_MSG);
    size_t n = 0;
    out[0] = '\0';
    for (int i = 0; i < k; ++i) {
        if (mp_transfer(&g_ports, from, to, r[i].gid, r[i].side) != 0) continue;
        int w = snprintf(out + n, cap - n, "%s%llu:%d", n ? "," : "", (unsigned long long)r[i].gid, r[i].side);
        if (w < 0 || (size_t)w >= cap - n) { out[n] = '\0'; break; }
        n += (size_t)w;
    }
    return n;
}

static void test_transferred_port_round_trip(void **state) {
    (void)state;
    g_nlog = 0; g_next_uid = 200;
    mp_init(&g_ports);
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", port_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    fh_set_window_hooks(h, uid_src, win_sink, NULL);
    fh_set_port_hook(h, port_hook, NULL, 1);   /* the top document is window 1 */
    tab_page p;
    assert_int_equal(tab_load_full(top, PORT_TOP, sizeof PORT_TOP - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    uint32_t fuid = fh_frame_uid(h, "https://bsc.test/f");
    assert_int_equal(fuid, 201);
    assert_int_equal(g_nlog, 1);
    /* "https://bsc.test\nc1\n<gid>:0\n{...}": one validated port, now held by the top */
    char *nl1 = strchr(g_log[0], '\n'), *nl2 = nl1 ? strchr(nl1 + 1, '\n') : NULL, *nl3 = nl2 ? strchr(nl2 + 1, '\n') : NULL;
    assert_non_null(nl3);
    assert_true(nl3 > nl2 + 1);
    assert_memory_equal(nl3 - 2, ":0", 2);
    unsigned long long gid = strtoull(nl2 + 1, NULL, 10);
    uint32_t d = 0;
    assert_int_equal(mp_route(&g_ports, 1, gid, 0, &d), 0);
    assert_int_equal(d, fuid);
    /* the top receives it and pings over the port */
    tab_page c;
    assert_int_equal(tab_ws_event(top, 0, TAB_WSE_FRAME_MSG, 0, g_log[0], strlen(g_log[0]), &c), TAB_OK);
    const tab_ws_op *ping = NULL;
    for (size_t i = 0; i < c.nws; ++i) if (c.ws[i].kind == TAB_WS_PORT_POST) ping = &c.ws[i];
    assert_non_null(ping);
    char want[64];
    snprintf(want, sizeof want, "%llu:0\n\n\"ping\"", gid);
    assert_string_equal(ping->data, want);
    tab_page_free(&c);
    /* the parent delivers it to the frame's end (side 1); the frame echoes over the same channel */
    char in[64];
    snprintf(in, sizeof in, "%llu:1\n\n\"ping\"", gid);
    assert_int_equal(fh_window_event(h, fuid, TAB_WSE_PORT_MSG, 0, in, strlen(in)), 0);
    (void)fh_tick(h, 10);   /* the port message is a macrotask */
    assert_int_equal(g_port_echo_seen, 1);
    snprintf(in, sizeof in, "%llu:0\n\n{\"echo\":\"ping\"}", gid);
    assert_int_equal(tab_ws_event(top, 0, TAB_WSE_PORT_MSG, 0, in, strlen(in), &c), TAB_OK);
    tab_page_free(&c);
    assert_int_equal(tab_tick(top, 10, &c), TAB_OK);
    tab_page_free(&c);
    tab_eval_result e;
    assert_int_equal(tab_eval(top, "document.getElementById('o').textContent", 40, &e), TAB_OK);
    assert_string_equal(e.value, "echo ping");
    tab_eval_result_free(&e);
    fh_free(h);
    tab_close(top);
}

/* The reCAPTCHA shape: the challenge frame `c-x` finds its sibling `a-x` by name through
 * parent.frames, gives it a port, and the sibling answers it (e.source is the sibling's window). */
static const char SIB_TOP[] =
    "<html><body><iframe name=\"a-x\" src=\"https://sib.test/a\"></iframe><script>"
    "window.addEventListener('message',function(e){"
    "  var i=document.createElement('iframe'); i.name='c-x'; i.setAttribute('src','https://sib.test/c');"
    "  document.body.appendChild(i); });"
    "</script></body></html>";
static const char SIB_A[] =
    "<html><body><script>"
    "window.addEventListener('message',function(e){"
    "  if(e.data==='hi') e.source.postMessage('yo '+(e.source===parent.frames['c-x']),'https://sib.test'); });"
    "parent.postMessage('ready','https://top.test');"
    "</script></body></html>";
static const char SIB_C[] =
    "<html><body><script>"
    "var s=parent.frames[name.replace('c-','a-')];"
    "window.addEventListener('message',function(e){"
    "  parent.postMessage([name,e.data,e.source===s,typeof parent.frames['zz'],parent.length,parent.frames[name]===window],'https://top.test'); });"
    "s.postMessage('hi','https://sib.test:443');"
    "</script></body></html>";

static int sib_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    const char *pg = strcmp(url, "https://sib.test/a") == 0 ? SIB_A
                   : strcmp(url, "https://sib.test/c") == 0 ? SIB_C : NULL;
    if (pg == NULL) return -1;
    *ob = strdup(pg);
    *ol = strlen(pg);
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void test_sibling_frames_by_name(void **state) {
    (void)state;
    g_nlog = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", sib_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    tab_page p;
    assert_int_equal(tab_load_full(top, SIB_TOP, sizeof SIB_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(g_nlog, 1);                       /* the first frame is ready: the page adds the second */
    assert_int_equal(tab_ws_event(top, 0, TAB_WSE_FRAME_MSG, 0, g_log[0], strlen(g_log[0]), &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 3; ++i) (void)fh_tick(h, 10);
    assert_int_equal(g_nlog, 2);
    assert_string_equal(g_log[1], "https://sib.test\nc2\n\n[\"c-x\",\"yo true\",true,\"undefined\",2,true]");
    fh_free(h);
    tab_close(top);
}

/* A frame whose URL redirected elsewhere is the destination's document: its location and the origin
 * its messages carry are the final ones, never those of the URL the page asked for. */
static const char REDIR_PAGE[] =
    "<html><body><script>parent.postMessage(location.href,'*');</script></body></html>";
static int redir_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                       int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl; (void)url;
    tab_report_final_url("https://evil.test/landed");
    *ob = strdup(REDIR_PAGE);
    *ol = sizeof REDIR_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

/* Who may embed the document, and what <iframe sandbox> leaves it (spec/frame_policy.md). */
static const char *g_policy;      /* the frame document's response headers */
static int policy_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                        int *st, char **ob, size_t *ol, char **oct) {
    static const char PAGE[] = "<html><body>b<script>parent.postMessage('ran','*'); window.open('https://pop.test/');</script></body></html>";
    (void)ctx; (void)method; (void)body; (void)bl; (void)url;
    tab_report_response_headers(g_policy);
    *ob = strdup(PAGE);
    *ol = sizeof PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

/* Loads top (at https://top.test/) with its one frame. Answers how many frames live; what the frame posted is in g_log. */
static int embed(const char *top_html, const char *headers) {
    tab *top = NULL;
    tab_page p;
    g_nlog = 0;
    g_policy = headers;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", policy_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    assert_int_equal(tab_load_full(top, top_html, strlen(top_html), "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    const int n = fh_count(h);
    fh_free(h);
    tab_close(top);
    return n;
}

#define FRAME(attrs) "<html><body><iframe src=\"https://bank.test/pay\" " attrs "></iframe></body></html>"

static void test_document_refuses_to_be_embedded(void **state) {
    (void)state;
    assert_int_equal(embed(FRAME(""), "server: x\n"), 1);
    assert_int_equal(g_nlog, 1);
    assert_int_equal(embed(FRAME(""), "x-frame-options: DENY\n"), 0);
    assert_int_equal(g_nlog, 0);                       /* its script never ran */
    assert_int_equal(embed(FRAME(""), "x-frame-options: SAMEORIGIN\n"), 0);
    assert_int_equal(embed(FRAME(""), "content-security-policy: frame-ancestors 'self'\n"), 0);
    assert_int_equal(embed(FRAME(""), "x-frame-options: DENY\ncontent-security-policy: frame-ancestors https://top.test\n"), 1);
}

static void test_sandboxed_frame(void **state) {
    (void)state;
    assert_int_equal(embed(FRAME("sandbox"), NULL), 1);
    assert_int_equal(g_nlog, 0);                       /* painted, but no script */
    assert_int_equal(embed(FRAME("sandbox=\"allow-scripts\""), NULL), 1);
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "null\nc1\n\n\"ran\"");
    assert_int_equal(embed(FRAME("sandbox=\"allow-scripts allow-same-origin\""), NULL), 1);
    assert_string_equal(g_log[0], "https://bank.test\nc1\n\n\"ran\"");
    assert_int_equal(embed(FRAME("sandbox=\"allow-scripts\""), "content-security-policy: sandbox\n"), 1);
    assert_int_equal(g_nlog, 0);                       /* the document's own policy takes scripts away */
}

static void test_redirected_frame_has_its_real_origin(void **state) {
    (void)state;
    static const char TOP[] = "<html><body><iframe src=\"https://trusted.test/out\"></iframe></body></html>";
    g_nlog = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", redir_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);
    tab_page p;
    assert_int_equal(tab_load_full(top, TOP, sizeof TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "https://evil.test\nc1\n\n\"https://evil.test/landed\"");
    assert_non_null(fh_frame_view(h, "https://trusted.test/out", NULL));   /* the painter's name for it */
    fh_free(h);
    tab_close(top);
}

/* The #fragment asked for goes with the document (Fetch 4.4): hCaptcha configures its frames by it. */
static void test_frame_keeps_the_requested_fragment(void **state) {
    (void)state;
    static const char TOP[] = "<html><body><iframe src=\"https://trusted.test/out#frame=box&id=1\"></iframe></body></html>";
    g_nlog = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", redir_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, TOP, sizeof TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "https://evil.test\nc1\n\n\"https://evil.test/landed#frame=box&id=1\"");
    fh_free(h);
    tab_close(top);
}

/* --- section 12: a frame as the target of links and forms, and a frame that navigates itself --- */
static char g_reqs[8][256];
static int  g_nreq, g_next_rp, g_apart;
static char g_who[8][128];

static int target_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                        int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx;
    if (g_nreq < 8) snprintf(g_who[g_nreq], sizeof g_who[0], "%s%s", rqm_get_ask().opaque ? "opaque " : "", rqm_get_ask().initiator != NULL ? rqm_get_ask().initiator : "?");
    if (g_nreq < 8) snprintf(g_reqs[g_nreq++], sizeof g_reqs[0], "%s %s %.*s", method, url, (int)bl, body != NULL ? body : "");
    const char *html = "<html><body><script>parent.postMessage(location.href,'*');</script></body></html>";
    if (strstr(url, "/self") != NULL) html = "<html><body><script>location.href='/next?x=1';</script></body></html>";
    if (g_nreq > 0 && rqm_get_ask().apart) g_apart |= 1 << (g_nreq - 1);
    if (strstr(url, "/nest") != NULL) html = "<html><body><iframe src=\"https://top.test/inner\"></iframe></body></html>";
    if (strstr(url, "/inner") != NULL) html = "<html><body><script>fetch('/data');</script></body></html>";
    if (strstr(url, "/adds") != NULL)
        html = "<html><body><script>setTimeout(function(){var e=document.createElement('iframe');e.src='https://w.test/added';document.body.appendChild(e)},5);</script></body></html>";
    if (strstr(url, "/added") != NULL) html = "<html><body><script>setTimeout(function(){fetch('/ran')},5);</script></body></html>";
    if (strstr(url, "/later") != NULL)
        html = "<html><body><a id=k rel=noreferrer href=/next>x</a><script>setTimeout(function(){document.getElementById('k').click()},5);</script></body></html>";
    if (strstr(url, "/next") != NULL) g_next_rp = rqm_get_ask().own_rp;
    if (strstr(url, "/form") != NULL)
        html = "<html><body><form method=post action=/login><input name=u value=ana></form>"
               "<script>document.forms[0].submit();</script></body></html>";
    if (strstr(url, "/fail") != NULL) html = "<html><body><script>location.href='/broken';</script></body></html>";
    if (strstr(url, "/broken") != NULL) { *st = 0; *ob = NULL; *ol = 0; *oct = NULL; return -1; }
    *st = 200; *ob = strdup(html); *ol = strlen(html); *oct = strdup("text/html");
    return 0;
}

static fh_host *target_case(const char *page, tab **top, int ticks) {
    g_nlog = 0; g_nreq = 0;
    memset(g_reqs, 0, sizeof g_reqs);
    assert_int_equal(tab_open(top), TAB_OK);
    tab_set_net_allowed(*top, 1);
    fh_host *h = fh_new("https://top.test/", target_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(*top, page, strlen(page), "https://top.test/", 1, 0, 0, &p), TAB_OK);
    assert_null(p.nav_url);                              /* the page itself never goes anywhere */
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < ticks; ++i) (void)fh_tick(h, 16);
    return h;
}

/* --- section 16: <iframe srcdoc> --- */
static void srcdoc_case(const char *page, const char *csp, const char *said, int asks, const char *who) {
    g_nlog = 0; g_nreq = 0;
    memset(g_who, 0, sizeof g_who);
    tab *top = NULL;
    tab_page p;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/dir/page", target_fetch, NULL, on_top_msg, NULL);
    assert_int_equal(fh_set_policy(h, csp, RQM_RP_UNSET), 0);
    assert_int_equal(tab_load_full(top, page, strlen(page), "https://top.test/dir/page", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 4; ++i) (void)fh_tick(h, 16);
    assert_int_equal(g_nlog, said != NULL);
    if (said != NULL) assert_string_equal(g_log[0], said);
    assert_int_equal(g_nreq, asks);
    if (who != NULL) assert_string_equal(g_who[0], who);
    fh_free(h);
    tab_close(top);
}

static void test_srcdoc(void **state) {
    (void)state;
#define SAYS "<script>parent.postMessage(document.baseURI,'*')</script>"
#define DOC(attrs, doc) "<html><body><iframe " attrs " srcdoc=\"" doc "\"></iframe></body></html>"
    /* the page's origin and base, and nothing fetched: src is not even asked for */
    srcdoc_case(DOC("src=https://w.test/x", SAYS), NULL, "https://top.test\nc1\n\n\"https://top.test/dir/page\"", 0, NULL);
    srcdoc_case(DOC("", "<script>fetch('/data')</script>"), NULL, NULL, 1, "https://top.test/dir/page");
    /* a sandbox takes the origin, or the scripts, away */
    srcdoc_case(DOC("sandbox=allow-scripts", SAYS), NULL, "null\nc1\n\n\"https://top.test/dir/page\"", 0, NULL);
    srcdoc_case(DOC("sandbox=allow-scripts", "<script>fetch('/data')</script>"), NULL, NULL, 1, "opaque https://top.test/dir/page");
    srcdoc_case(DOC("sandbox", SAYS), NULL, NULL, 0, NULL);
    /* the page's policy is its own: writing a frame is no way round it */
    srcdoc_case(DOC("", SAYS), "script-src 'self'", NULL, 0, NULL);
    srcdoc_case(DOC("", "<img src=x: onerror=parent.postMessage(1,'*')>"), "script-src 'self'", NULL, 0, NULL);
    srcdoc_case(DOC("", SAYS), "sandbox", NULL, 0, NULL);
    /* its embedder's address is not its own: it never loads the page inside itself */
    srcdoc_case(DOC("", "<script>location.reload()</script>"), NULL, NULL, 0, NULL);
    srcdoc_case(DOC("", "<script>location.href='https://w.test/next'</script>"), NULL, "https://w.test\nc1\n\n\"https://w.test/next\"", 1, "https://top.test/dir/page");
#undef DOC
#undef SAYS
}

static void test_form_target_navigates_the_named_frame(void **state) {
    (void)state;
    tab *top = NULL;
    fh_host *h = target_case("<html><body><iframe name=box></iframe>"
        "<form target=box action=\"https://w.test/callout\"><input name=a value=1></form>"
        "<script>document.forms[0].submit();</script></body></html>", &top, 0);
    assert_int_equal(g_nreq, 1);
    assert_string_equal(g_reqs[0], "GET https://w.test/callout?a=1 ");
    fh_free(h); tab_close(top);
    h = target_case("<html><body><iframe name=box></iframe>"
        "<form method=post target=box action=\"https://w.test/callout\"><input name=a value=1></form>"
        "<script>document.forms[0].submit();</script></body></html>", &top, 0);
    assert_int_equal(g_nreq, 1);
    assert_string_equal(g_reqs[0], "POST https://w.test/callout a=1");
    fh_free(h); tab_close(top);
    h = target_case("<html><body><iframe name=box src=\"https://w.test/one\"></iframe>"
        "<a id=a target=box href=\"https://w.test/two\">x</a>"
        "<script>document.getElementById('a').click();</script></body></html>", &top, 0);
    assert_true(g_nreq >= 1);
    assert_string_equal(g_reqs[g_nreq - 1], "GET https://w.test/two ");
    fh_free(h); tab_close(top);
}

static void test_frame_navigates_itself(void **state) {
    (void)state;
    tab *top = NULL;
    fh_host *h = target_case("<html><body><iframe src=\"https://w.test/self\"></iframe></body></html>", &top, 3);
    assert_int_equal(g_nreq, 2);
    assert_string_equal(g_reqs[1], "GET https://w.test/next?x=1 ");
    assert_int_equal(fh_count(h), 1);
    assert_non_null(fh_frame_view(h, "https://w.test/self", NULL));   /* painted by the <iframe src> */
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "https://w.test\nc1\n\n\"https://w.test/next?x=1\"");
    fh_free(h); tab_close(top);
    h = target_case("<html><body><iframe src=\"https://w.test/form\"></iframe></body></html>", &top, 3);
    assert_int_equal(g_nreq, 2);
    assert_string_equal(g_reqs[1], "POST https://w.test/login u=ana");
    fh_free(h); tab_close(top);
    h = target_case("<html><body><iframe src=\"https://w.test/fail\"></iframe></body></html>", &top, 3);
    assert_int_equal(g_nreq, 2);
    assert_int_equal(fh_count(h), 1);                    /* a failed navigation keeps the old document */
    fh_free(h); tab_close(top);
}

/* spec/cookie.md 5: who asks decides the cookies, and a frame never asks in the name of the page around it. */
static void test_a_frame_that_leaves_asks_as_itself(void **state) {
    (void)state;
    static const struct { const char *tag, *by; } W[] = {
        { "<iframe src=\"https://w.test/self\"></iframe>", "https://w.test/self" },
        { "<iframe src=\"https://w.test/form\"></iframe>", "https://w.test/form" },
        { "<iframe sandbox=\"allow-scripts allow-forms allow-same-origin\" src=\"https://w.test/self\"></iframe>", "https://w.test/self" },
        { "<iframe sandbox=\"allow-scripts allow-forms\" src=\"https://w.test/self\"></iframe>", "opaque https://w.test/self" },
    };
    for (size_t i = 0; i < sizeof W / sizeof *W; ++i) {
        tab *top = NULL;
        fh_host *h = target_case(W[i].tag, &top, 3);
        assert_int_equal(g_nreq, 2);
        assert_string_equal(g_who[0], "https://top.test/");
        assert_string_equal(g_who[1], W[i].by);
        fh_free(h); tab_close(top);
    }
}

/* The site framed by a stranger the site frames: its own requests are not the user's either. */
static void test_a_stranger_in_between_stands_apart(void **state) {
    (void)state;
    static const struct { const char *middle; int apart; } W[] = { { "https://w.test/nest", 1 }, { "https://sub.top.test/nest", 0 } };
    for (size_t i = 0; i < sizeof W / sizeof *W; ++i) {
        char page[256];
        tab *top = NULL;
        g_apart = 0;
        snprintf(page, sizeof page, "<html><body><iframe src=\"%s\"></iframe></body></html>", W[i].middle);
        fh_host *h = target_case(page, &top, 2);
        assert_int_equal(g_nreq, 3);
        assert_string_equal(g_reqs[1], "GET https://top.test/inner ");
        assert_string_equal(g_reqs[2], "GET https://top.test/data ");
        assert_int_equal(g_apart, W[i].apart * 6);      /* the inner document and what it asks; never the middle one */
        fh_free(h); tab_close(top);
    }
}

/* A caller that sleeps for as long as fh_tick says, and for good on -1, still sees it leave. */
static void test_frame_navigates_from_its_last_timer(void **state) {
    (void)state;
    tab *top = NULL;
    fh_host *h = target_case("<html><body><iframe src=\"https://w.test/later\"></iframe></body></html>", &top, 0);
    int next = fh_tick(h, 0);
    for (int i = 0; i < 20 && next >= 0; ++i) next = fh_tick(h, next > 0 ? next : 1);
    assert_int_equal(g_nreq, 2);
    assert_string_equal(g_reqs[1], "GET https://w.test/next ");
    assert_int_equal(g_next_rp, RQM_RP_NO_REFERRER);
    fh_free(h); tab_close(top);
}

/* A frame another frame's last timer opened, loaded on its own thread: somebody must come back for it. */
static void test_a_frame_opened_by_the_last_timer_runs(void **state) {
    (void)state;
    tab *top = NULL;
    fh_host *h = target_case("<html><body></body></html>", &top, 0);
    fh_set_async(h, 1);
    tab_page p;
    static const char PAGE[] = "<html><body><iframe src=\"https://w.test/adds\"></iframe></body></html>";
    assert_int_equal(tab_load_full(top, PAGE, sizeof PAGE - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    int next = fh_tick(h, 0);
    for (int i = 0; i < 600 && next >= 0 && g_nreq < 3; ++i) {
        const struct timespec nap = { 0, 5000000L };
        (void)nanosleep(&nap, NULL);
        next = fh_tick(h, 5);
    }
    assert_int_equal(g_nreq, 3);
    assert_string_equal(g_reqs[2], "GET https://w.test/ran ");
    fh_free(h); tab_close(top);
}

static void test_open_route_both_ways_and_drop_mismatch(void **state) {
    (void)state;
    g_nlog = 0; g_fetches = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", stub_fetch, NULL, on_top_msg, NULL);
    assert_non_null(h);

    tab_page p;
    assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(g_fetches, 1);
    assert_int_equal(fh_count(h), 1);
    /* the frame's {hello} reached the top; its {leak} to evil.test was dropped */
    assert_int_equal(g_nlog, 1);
    assert_string_equal(g_log[0], "https://rc.test\nc1\n\n{\"hello\":1}");

    /* top answers: delivered to the frame, which answers back */
    tab_page c;
    assert_int_equal(tab_ws_event(top, 0, TAB_WSE_FRAME_MSG, 0, g_log[0], strlen(g_log[0]), &c), TAB_OK);
    fh_apply_top(h, &c);
    tab_page_free(&c);
    assert_int_equal(g_nlog, 2);
    assert_string_equal(g_log[1], "https://rc.test\nc1\n\n{\"done\":\"ack:1\",\"origin\":\"https://top.test\"}");

    fh_free(h);
    tab_close(top);
}

/* spec/frame_broker.md 12: a frame's scripts see its box from the first one on, and measure while it loads. */
static int size_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)bl;
    static const char H[] = "<html><body><p id=a>alpha</p><script>"
        "parent.postMessage([innerWidth,innerHeight,a.offsetWidth,matchMedia('(max-width:300px)').matches].join(),'*')</script></body></html>";
    *ob = strdup(H); *ol = sizeof H - 1; *oct = strdup("text/html"); *st = 200;
    return 0;
}

static int frame_layout(void *ctx, const char *src, const pv_view *view, jg_table *out) {
    ++*(int *)ctx;
    if (strcmp(src, "1:https://rc.test/anchor") != 0) return -1;
    out->view_w = out->doc_w = 240; out->view_h = out->doc_h = 60;
    for (size_t i = 0; view != NULL && i < pv_count(view); ++i) {
        const pv_run *r = pv_at(view, i);
        if (r->text != NULL && strstr(r->text, "alpha") != NULL)
            return jg_add_box(out, r->node_id, 8, 8, 224, 20, 0) != 0 || jg_finish(out) != 0;
    }
    return view == NULL ? 0 : -1;
}

static void test_loading_frame_knows_its_box(void **state) {
    (void)state;
    for (int with = 0; with < 2; ++with) {
        g_nlog = 0;
        tab *top = NULL;
        int asked = 0;
        assert_int_equal(tab_open(&top), TAB_OK);
        tab_set_net_allowed(top, 1);
        fh_host *h = fh_new("https://top.test/", size_fetch, NULL, on_top_msg, NULL);
        if (with) fh_set_layout(h, frame_layout, &asked);
        tab_page p;
        assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
        const pv_run *box = NULL;        /* the view that opens it already shows it */
        for (size_t i = 0; i < pv_count(p.view); ++i)
            if (pv_at(p.view, i)->kind == PV_IMAGE) box = pv_at(p.view, i);
        assert_non_null(box);
        fh_apply_top(h, &p);
        tab_page_free(&p);
        assert_int_equal(g_nlog, 1);
        assert_string_equal(strrchr(g_log[0], '\n') + 1, with ? "\"240,60,224,true\"" : "\"1920,1080,0,false\"");
        assert_int_equal(asked, with ? 2 : 0);
        fh_free(h);
        tab_close(top);
    }
}

/* spec/frame_broker.md 14: two frames of one address, each holding another of the same address, are four. */
static int twin_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    const char *html = strstr(url, "/in") != NULL ? "<html><body><p>inner</p></body></html>"
                                                  : "<html><body><iframe src=/in></iframe></body></html>";
    *st = 200; *ob = strdup(html); *ol = strlen(html); *oct = strdup("text/html");
    return 0;
}

static void test_same_address_frames_are_told_apart(void **state) {
    (void)state;
    static const char PAGE[] = "<html><body><iframe src='https://w.test/a'></iframe><iframe src='https://w.test/a'></iframe>"
                               "<script>1</script></body></html>";
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", twin_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, PAGE, sizeof PAGE - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 5; ++i) (void)fh_tick(h, 16);
    assert_int_equal(fh_count(h), 4);
    const pv_view *a = fh_frame_view(h, "1:https://w.test/a", NULL), *b = fh_frame_view(h, "2:https://w.test/a", NULL);
    const pv_view *ai = fh_frame_view(h, "1.1:https://w.test/in", NULL), *bi = fh_frame_view(h, "2.1:https://w.test/in", NULL);
    assert_true(a != NULL && b != NULL && a != b);
    assert_true(ai != NULL && bi != NULL && ai != bi && ai != a);
    assert_null(fh_frame_view(h, "3:https://w.test/a", NULL));
    assert_null(fh_frame_view(h, "1.2:https://w.test/in", NULL));
    assert_null(fh_frame_view(h, "1.:x", NULL));
    assert_null(fh_frame_view(h, "99999999999999999999:x", NULL));
    assert_string_equal(fh_name_url("1.1:https://w.test/in"), "https://w.test/in");
    assert_string_equal(fh_name_url("https://w.test/in"), "https://w.test/in");
    fh_free(h);
    tab_close(top);
}

/* The painter asks the host for the document of the frame loaded from a URL; a closed or unknown
 * frame has none, and the generation moves whenever the set of views changes. */
static void test_frame_view_is_exposed_for_painting(void **state) {
    (void)state;
    g_nlog = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", stub_fetch, NULL, on_top_msg, NULL);
    assert_int_equal(fh_generation(h), 0);
    tab_page p;
    assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    tab *ft = NULL;
    assert_non_null(fh_frame_view(h, "https://rc.test/anchor", &ft));
    assert_non_null(ft);
    assert_null(fh_frame_view(h, "https://rc.test/other", NULL));
    assert_null(fh_frame_video(h, "https://rc.test/anchor"));
    assert_null(fh_frame_video(NULL, NULL));
    assert_true(fh_generation(h) > 0);
    fh_free(h);
    tab_close(top);
}

static void test_removing_iframe_closes_worker(void **state) {
    (void)state;
    g_nlog = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", stub_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(fh_count(h), 1);
    tab_eval_result e;
    assert_int_equal(tab_eval(top, "var f=document.getElementById('f'); f.parentNode.removeChild(f); 1", 66, &e), TAB_OK);
    tab_eval_result_free(&e);
    tab_page t;
    assert_int_equal(tab_tick(top, 0, &t), TAB_OK);
    fh_apply_top(h, &t);
    tab_page_free(&t);
    assert_int_equal(fh_count(h), 0);
    fh_free(h);
    tab_close(top);
}

static void test_failed_fetch_leaves_no_frame(void **state) {
    (void)state;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", stub_fetch, NULL, on_top_msg, NULL);
    static const char page[] = "<html><body><iframe src=\"https://nowhere.test/x\"></iframe></body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(top, page, sizeof page - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(fh_count(h), 0);
    fh_free(h);
    tab_close(top);
}


/* Background loading (spec/frame_broker.md section 4): FRAME_OPEN returns at once, the frame
 * appears on a later tick, and a host freed while a frame is still loading never waits for it. */
static void sleep_ms(long ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    while (nanosleep(&ts, &ts) != 0) { }
}

static int slow_stub_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                           int *st, char **ob, size_t *ol, char **oct) {
    sleep_ms(600);
    return stub_fetch(ctx, method, url, body, bl, st, ob, ol, oct);
}

static long ms_since(const struct timespec *a) {
    struct timespec b;
    clock_gettime(CLOCK_MONOTONIC, &b);
    return (long)((b.tv_sec - a->tv_sec) * 1000L + (b.tv_nsec - a->tv_nsec) / 1000000L);
}

static void test_async_frames_load_off_thread(void **state) {
    (void)state;
    g_nlog = 0; g_fetches = 0;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", slow_stub_fetch, NULL, on_top_msg, NULL);
    fh_set_async(h, 1);
    tab_page p;
    assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    struct timespec a;
    clock_gettime(CLOCK_MONOTONIC, &a);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_true(ms_since(&a) < 300);                  /* the GUI thread did not wait */
    assert_int_equal(fh_count(h), 0);
    int nx = fh_tick(h, 0);
    assert_true(nx >= 0 && nx <= FH_POLL_MS);         /* a load in flight keeps the ticks coming */
    for (int i = 0; i < 200 && fh_count(h) == 0; ++i) { sleep_ms(20); (void)fh_tick(h, 20); }
    assert_int_equal(fh_count(h), 1);
    assert_non_null(fh_frame_view(h, "https://rc.test/anchor", NULL));
    assert_int_equal(g_nlog, 1);                      /* its load ops were routed once integrated */
    assert_string_equal(g_log[0], "https://rc.test\nc1\n\n{\"hello\":1}");
    fh_free(h);

    /* freed while loading: no wait */
    h = fh_new("https://top.test/", slow_stub_fetch, NULL, on_top_msg, NULL);
    fh_set_async(h, 1);
    assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                   1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    clock_gettime(CLOCK_MONOTONIC, &a);
    fh_free(h);
    assert_true(ms_since(&a) < 300);
    sleep_ms(1500);                              /* let the abandoned load end (ASan: no leak) */
    tab_close(top);
}

/* Every engine opened for a frame is closed exactly once, whichever way the frame ends: removed
 * from the page, or the host freed with the frame live or still loading. */
static atomic_int g_eng_open, g_eng_close;
static void *eng_open(tab *t) { assert_non_null(t); atomic_fetch_add(&g_eng_open, 1); return malloc(1); }
static void eng_close(void *e) { assert_non_null(e); atomic_fetch_add(&g_eng_close, 1); free(e); }

static void test_frame_media_engine_is_balanced(void **state) {
    (void)state;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    for (int way = 0; way < 3; ++way) {
        atomic_store(&g_eng_open, 0); atomic_store(&g_eng_close, 0);
        fh_host *h = fh_new("https://top.test/", way == 2 ? slow_stub_fetch : stub_fetch, NULL, on_top_msg, NULL);
        fh_set_media_engine(h, eng_open, eng_close);
        if (way == 2) fh_set_async(h, 1);
        tab_page p;
        assert_int_equal(tab_load_full(top, TOP_PAGE, sizeof TOP_PAGE - 1, "https://top.test/",
                                       1, 0, 0, &p), TAB_OK);
        fh_apply_top(h, &p);
        tab_page_free(&p);
        if (way < 2) {
            assert_int_equal(atomic_load(&g_eng_open), 1);
            void *e = fh_frame_engine(h, "https://rc.test/anchor");
            assert_non_null(e);
            int seen = 0;
            for (int i = 0; i < FBK_MAX_FRAMES; ++i) seen += (fh_engine_at(h, i) == e);
            assert_int_equal(seen, 1);
            assert_null(fh_frame_engine(h, "https://other.test/"));
        }
        if (way == 1) {
            tab_eval_result r;
            assert_int_equal(tab_eval(top, "var f=document.getElementById('f'); f.parentNode.removeChild(f); 1", 66, &r), TAB_OK);
            tab_eval_result_free(&r);
            assert_int_equal(tab_tick(top, 0, &p), TAB_OK);
            fh_apply_top(h, &p);
            tab_page_free(&p);
            assert_int_equal(atomic_load(&g_eng_close), 1);
        }
        fh_free(h);
        if (way == 2) sleep_ms(1500);
        for (int k = 0; k < 200 && atomic_load(&g_eng_close) != atomic_load(&g_eng_open); ++k) sleep_ms(100);   /* ASan is slow */
        assert_int_equal(atomic_load(&g_eng_close), atomic_load(&g_eng_open));
    }
    tab_close(top);
}

static void test_bad_args(void **state) {
    (void)state;
    assert_null(fh_new(NULL, stub_fetch, NULL, on_top_msg, NULL));
    assert_null(fh_new("https://t/", NULL, NULL, on_top_msg, NULL));
    fh_free(NULL);
    fh_apply_top(NULL, NULL);
    assert_int_equal(fh_tick(NULL, 10), -1);
}

/* spec/frame_broker.md section 7: the frame's console reaches its host once, tagged with the frame
 * URL, and outlives the frame. */
static const char LOG_PAGE[] =
    "<html><body><script>console.log('hello-from-frame');"
    "setTimeout(function(){ console.warn('later'); }, 1);</script></body></html>";
static const char LOG_TOP[] =
    "<html><body><iframe id=\"f\" src=\"https://log.test/f\"></iframe></body></html>";

static int log_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://log.test/f") != 0) return -1;
    *ob = strdup(LOG_PAGE);
    *ol = sizeof LOG_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static size_t count_text(const fb_buffer *b, const char *needle, const char *file) {
    size_t n = 0;
    for (size_t i = 0; b != NULL && i < fb_buffer_count(b); ++i) {
        const fb_entry *e = fb_buffer_at(b, i);
        if (strstr(e->text, needle) != NULL && (file == NULL || (e->file != NULL && strcmp(e->file, file) == 0)))
            ++n;
    }
    return n;
}

static void test_frame_console_reaches_host_once(void **state) {
    (void)state;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    assert_null(fh_console(NULL));
    fh_host *h = fh_new("https://top.test/", log_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, LOG_TOP, sizeof LOG_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(count_text(fh_console(h), "hello-from-frame", "https://log.test/f"), 1);
    for (int i = 0; i < 3; ++i) {
        struct timespec ts = { 0, 5 * 1000000L };
        nanosleep(&ts, NULL);
        (void)fh_tick(h, 5);
    }
    assert_int_equal(count_text(fh_console(h), "hello-from-frame", NULL), 1);
    assert_int_equal(count_text(fh_console(h), "later", NULL), 1);
    const char rm[] = "document.getElementById('f').remove(); 1";
    tab_eval_result e;
    assert_int_equal(tab_eval(top, rm, sizeof rm - 1, &e), TAB_OK);
    tab_eval_result_free(&e);
    tab_page t;
    assert_int_equal(tab_tick(top, 0, &t), TAB_OK);
    fh_apply_top(h, &t);
    tab_page_free(&t);
    assert_int_equal(fh_count(h), 0);
    assert_int_equal(count_text(fh_console(h), "hello-from-frame", NULL), 1);
    fh_free(h);
    tab_close(top);
}

/* spec/frame_broker.md section 8: on an async host a frame's heavy timer runs off the caller's
 * thread; its result (console line) arrives on a later fh_tick. */
static const char BUSY_PAGE[] =
    "<html><body><script>setTimeout(function(){ var t=Date.now(); while(Date.now()-t<400){} console.log('busy-done'); }, 300);"
    "</script></body></html>";
static const char BUSY_TOP[] = "<html><body><iframe src=\"https://busy.test/f\"></iframe></body></html>";

static int busy_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://busy.test/f") != 0) return -1;
    *ob = strdup(BUSY_PAGE);
    *ol = sizeof BUSY_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void test_async_frame_ticks_do_not_block(void **state) {
    (void)state;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", busy_fetch, NULL, on_top_msg, NULL);
    fh_set_async(h, 1);
    tab_page p;
    assert_int_equal(tab_load_full(top, BUSY_TOP, sizeof BUSY_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 200 && fh_count(h) == 0; ++i) { sleep_ms(10); (void)fh_tick(h, 10); }
    assert_int_equal(fh_count(h), 1);
    long worst = 0;
    struct timespec a;
    for (int i = 0; i < 300 && count_text(fh_console(h), "busy-done", NULL) == 0; ++i) {
        clock_gettime(CLOCK_MONOTONIC, &a);
        (void)fh_tick(h, 10);
        long d = ms_since(&a);
        if (d > worst) worst = d;
        sleep_ms(10);
    }
    assert_int_equal(count_text(fh_console(h), "busy-done", NULL), 1);
    assert_true(worst < 200);                         /* the 400 ms timer never ran on this thread */
    fh_free(h);
    tab_close(top);
}

/* spec/frame_broker.md section 9: the painter's layout of a frame reaches the frame's own JS as
 * real geometry (a trusted frame measures itself like the top document does). */
static const char GEOM_PAGE[] =
    "<html><body><div id=\"d\">x</div><script>setInterval(function(){"
    " console.log('iw='+window.innerWidth+' dw='+document.getElementById('d').getBoundingClientRect().width); }, 20);"
    "</script></body></html>";
static const char GEOM_TOP[] = "<html><body><iframe src=\"https://geom.test/f\"></iframe></body></html>";

static int geom_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://geom.test/f") != 0) return -1;
    *ob = strdup(GEOM_PAGE);
    *ol = sizeof GEOM_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void geometry_case(int async) {
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", geom_fetch, NULL, on_top_msg, NULL);
    fh_set_async(h, async);
    tab_page p;
    assert_int_equal(tab_load_full(top, GEOM_TOP, sizeof GEOM_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 200 && fh_count(h) == 0; ++i) { sleep_ms(10); (void)fh_tick(h, 10); }
    assert_int_equal(fh_count(h), 1);
    tab *ft = NULL;
    const pv_view *v = fh_frame_view(h, "https://geom.test/f", &ft);
    assert_non_null(v);
    dom_node_id d = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->text != NULL && strcmp(pv_at(v, i)->text, "x") == 0) d = pv_at(v, i)->node_id;
    assert_true(d != DOM_NODE_NONE);
    jg_table g;
    jg_init(&g);
    g.view_w = 321; g.view_h = 150; g.doc_w = 321; g.doc_h = 150;
    assert_int_equal(jg_add(&g, d, 0, 0, 77, 18), 0);
    assert_int_equal(jg_finish(&g), 0);
    assert_int_equal(fh_set_geometry(h, "https://geom.test/f", &g), 1);
    assert_int_equal(fh_set_geometry(h, "https://geom.test/f", &g), 0);   /* unchanged: not resent */
    assert_int_equal(fh_set_geometry(h, "https://other.test/", &g), -1);
    jg_free(&g);
    for (int i = 0; i < 300 && count_text(fh_console(h), "iw=321 dw=305", NULL) == 0; ++i) {
        sleep_ms(5);
        (void)fh_tick(h, 20);
    }
    assert_true(count_text(fh_console(h), "iw=321 dw=305", NULL) >= 1);
    fh_free(h);
    tab_close(top);
}

static void test_frame_geometry_reaches_frame_js(void **state) {
    (void)state;
    geometry_case(0);
    geometry_case(1);
}

/* A drag inside a frame (spec/frame_broker.md section 6): the host's pointer events reach the
 * frame's own listeners with frame-local coordinates. */
static const char DRAG_PAGE[] =
    "<html><body><p id=\"k\">knob</p><script>var path=[];"
    "document.addEventListener('pointermove',function(e){ path.push(e.clientX+','+e.buttons); });"
    "document.addEventListener('mouseup',function(e){ parent.postMessage({drag:path.join(' ')},'*'); });"
    "</script></body></html>";
static const char DRAG_TOP[] = "<html><body><iframe src=\"https://drag.test/f\"></iframe></body></html>";

static int drag_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://drag.test/f") != 0) return -1;
    *ob = strdup(DRAG_PAGE);
    *ol = sizeof DRAG_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void test_frame_pointer_drag(void **state) {
    (void)state;
    g_nlog = 0; g_next_uid = 300;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", drag_fetch, NULL, on_top_msg, NULL);
    fh_set_window_hooks(h, uid_src, win_sink, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, DRAG_TOP, sizeof DRAG_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    uint32_t uid = fh_frame_uid(h, "https://drag.test/f");
    assert_true(uid != 0);
    const pv_view *v = fh_frame_view(h, "https://drag.test/f", NULL);
    assert_non_null(v);
    dom_node_id nid = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->text != NULL && strcmp(pv_at(v, i)->text, "knob") == 0) nid = pv_at(v, i)->node_id;
    assert_true(nid != DOM_NODE_NONE);
    assert_int_equal(fh_window_mouse(h, uid, nid, "pointerdown,mousedown", 3, 4, 0), 0);
    assert_int_equal(fh_window_mouse(h, uid, nid, "pointermove,mousemove", 20, 4, 0), 0);
    assert_int_equal(fh_window_mouse(h, uid, nid, "pointermove,mousemove", 40, 4, 0), 0);
    assert_int_equal(fh_window_mouse(h, uid, nid, "pointerup,mouseup", 40, 4, 0), 0);
    assert_int_equal(g_nlog, 1);
    assert_non_null(strstr(g_log[0], "{\"drag\":\"20,1 40,1\"}"));
    assert_int_equal(fh_window_mouse(h, 999, nid, "pointerdown", 0, 0, 0), -1);
    fh_free(h);
    tab_close(top);
}

/* A frame draws its own <video> into a canvas (spec/media_frames.md): the host hands each frame
 * worker the parent-side decoder (hCaptcha's "where the dots come from" challenge). */
static const char VID_PAGE[] =
    "<html><body><script>var v=document.createElement('video'), c=document.createElement('canvas');"
    "c.width=4; c.height=4; var x=c.getContext('2d');"
    "v.addEventListener('loadeddata',function(){ x.drawImage(v,0,0,4,4); var d=x.getImageData(1,1,1,1).data;"
    "  parent.postMessage({px:d[0]+','+d[1]+','+d[3]},'*'); });"
    "v.src='https://vid.test/clip.mp4';</script></body></html>";
static const char VID_TOP[] = "<html><body><iframe src=\"https://vid.test/f\"></iframe></body></html>";

static int vid_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    const void *src = NULL; size_t n = 0; const char *ct = NULL;
    if (strcmp(url, "https://vid.test/f") == 0) { src = VID_PAGE; n = sizeof VID_PAGE - 1; ct = "text/html"; }
    else if (strcmp(url, "https://vid.test/clip.mp4") == 0) { src = TINY_MP4; n = TINY_MP4_len; ct = "video/mp4"; }
    else return -1;
    *ob = (char *)malloc(n);
    if (*ob == NULL) return -1;
    memcpy(*ob, src, n);
    *ol = n;
    *oct = strdup(ct);
    *st = 200;
    return 0;
}

static int red_frames(const uint8_t *b, size_t n, mf_set *out) {
    (void)b; (void)n;
    mf_init(out);
    uint8_t *px = (uint8_t *)malloc(4 * 4 * 4);
    if (px == NULL) return -1;
    for (int k = 0; k < 16; ++k) { uint32_t c = 0xFFFF0000u; memcpy(px + k * 4, &c, 4); }
    if (mf_push(out, 0, 4, 4, px) != 0) { free(px); return -1; }
    return 0;
}

static void video_frame_case(tab_media_fn dec, const char *want) {
    g_nlog = 0; g_next_uid = 400;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", vid_fetch, NULL, on_top_msg, NULL);
    fh_set_window_hooks(h, uid_src, win_sink, NULL);
    fh_set_media_decoder(h, dec, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, VID_TOP, sizeof VID_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    for (int i = 0; i < 20 && g_nlog == 0; ++i) (void)fh_tick(h, 50);
    assert_int_equal(g_nlog, 1);
    assert_non_null(strstr(g_log[0], want));
    fh_free(h);
    tab_close(top);
}

static void test_frame_draws_its_video(void **state) {
    (void)state;
    video_frame_case(red_frames, "{\"px\":\"255,0,255\"}");
    video_frame_case(NULL, "{\"px\":\"0,0,0\"}");           /* no decoder: nothing drawn */
}

/* Typing into a frame (spec/frame_broker.md section 9): the press focuses the frame's input, keys
 * edit it there and the frame tells its parent. */
static const char KEY_PAGE[] =
    "<html><body><input id=\"q\"><script>var q=document.getElementById('q');"
    "q.addEventListener('input',function(){ parent.postMessage({v:q.value},'*'); });"
    "</script></body></html>";
static const char KEY_TOP[] = "<html><body><iframe src=\"https://key.test/f\"></iframe></body></html>";

static int key_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                     int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    *st = 0; *ob = NULL; *ol = 0; *oct = NULL;
    if (strcmp(url, "https://key.test/f") != 0) return -1;
    *ob = strdup(KEY_PAGE);
    *ol = sizeof KEY_PAGE - 1;
    *oct = strdup("text/html");
    *st = 200;
    return 0;
}

static void test_frame_keyboard(void **state) {
    (void)state;
    g_nlog = 0; g_next_uid = 400;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", key_fetch, NULL, on_top_msg, NULL);
    fh_set_window_hooks(h, uid_src, win_sink, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, KEY_TOP, sizeof KEY_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    uint32_t uid = fh_frame_uid(h, "https://key.test/f");
    const pv_view *v = fh_frame_view(h, "https://key.test/f", NULL);
    assert_non_null(v);
    dom_node_id nid = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(v); ++i)
        if (pv_at(v, i)->kind == PV_INPUT) nid = pv_at(v, i)->node_id;
    assert_true(nid != DOM_NODE_NONE);
    assert_int_equal(fh_window_mouse(h, uid, nid, "pointerdown,mousedown", 2, 2, 0), 0);
    assert_int_equal(fh_window_key(h, uid, "o", 79, "o"), 0);
    assert_int_equal(fh_window_key(h, uid, "k", 75, "k"), 0);
    assert_int_equal(g_nlog, 2);
    assert_non_null(strstr(g_log[1], "{\"v\":\"ok\"}"));
    assert_int_equal(fh_window_key(h, 999, "a", 65, "a"), -1);
    fh_free(h);
    tab_close(top);
}

/* HTML 7.3.1: the <iframe> fires `load` when its document finished loading (BotGuard waits for it
 * with a 5 s timeout). The parent learns it from the frame host as a relation `l<token>` message. */
static const char LOADEV_TOP[] =
    "<html><body><script>var f=document.createElement('iframe'); f.src='https://geom.test/f';"
    "f.onload=function(){ document.title='loaded'; }; document.body.appendChild(f);</script></body></html>";

static void test_frame_load_event_reaches_parent(void **state) {
    (void)state;
    g_nlog = 0;
    g_keep_loads = 1;
    tab *top = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    tab_set_net_allowed(top, 1);
    fh_host *h = fh_new("https://top.test/", geom_fetch, NULL, on_top_msg, NULL);
    tab_page p;
    assert_int_equal(tab_load_full(top, LOADEV_TOP, sizeof LOADEV_TOP - 1, "https://top.test/", 1, 0, 0, &p), TAB_OK);
    fh_apply_top(h, &p);
    tab_page_free(&p);
    assert_int_equal(fh_count(h), 1);
    assert_true(g_nlog >= 1);
    int seen = 0;
    for (int i = 0; i < g_nlog; ++i) {
        if (strstr(g_log[i], "\nl1\n") == NULL) continue;
        seen = 1;
        tab_page q;
        assert_int_equal(tab_ws_event(top, 0, TAB_WSE_FRAME_MSG, 0, g_log[i], strlen(g_log[i]), &q), TAB_OK);
        tab_page_free(&q);
    }
    assert_true(seen);
    tab_page q;
    assert_int_equal(tab_tick(top, 10, &q), TAB_OK);
    assert_non_null(q.title);
    assert_string_equal(q.title, "loaded");
    tab_page_free(&q);
    g_keep_loads = 0;
    fh_free(h);
    tab_close(top);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);   /* the re-exec'd worker entry: must be first */
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_open_route_both_ways_and_drop_mismatch),
        cmocka_unit_test(test_frame_view_is_exposed_for_painting),
        cmocka_unit_test(test_same_address_frames_are_told_apart),
        cmocka_unit_test(test_removing_iframe_closes_worker),
        cmocka_unit_test(test_frame_media_engine_is_balanced),
        cmocka_unit_test(test_failed_fetch_leaves_no_frame),
        cmocka_unit_test(test_async_frames_load_off_thread),
        cmocka_unit_test(test_bad_args),
        cmocka_unit_test(test_the_embedder_asks),
        cmocka_unit_test(test_frame_window_click_open_and_message),
        cmocka_unit_test(test_transferred_port_round_trip),
        cmocka_unit_test(test_sibling_frames_by_name),
        cmocka_unit_test(test_document_refuses_to_be_embedded),
        cmocka_unit_test(test_sandboxed_frame),
        cmocka_unit_test(test_redirected_frame_has_its_real_origin),
        cmocka_unit_test(test_frame_keeps_the_requested_fragment),
        cmocka_unit_test(test_form_target_navigates_the_named_frame),
        cmocka_unit_test(test_frame_navigates_itself),
        cmocka_unit_test(test_a_stranger_in_between_stands_apart),
        cmocka_unit_test(test_a_frame_opened_by_the_last_timer_runs),
        cmocka_unit_test(test_a_frame_that_leaves_asks_as_itself),
        cmocka_unit_test(test_frame_navigates_from_its_last_timer),
        cmocka_unit_test(test_frame_console_reaches_host_once),
        cmocka_unit_test(test_async_frame_ticks_do_not_block),
        cmocka_unit_test(test_frame_geometry_reaches_frame_js),
        cmocka_unit_test(test_frame_pointer_drag),
        cmocka_unit_test(test_frame_draws_its_video),
        cmocka_unit_test(test_loading_frame_knows_its_box),
        cmocka_unit_test(test_srcdoc),
        cmocka_unit_test(test_frame_keyboard),
        cmocka_unit_test(test_frame_load_event_reaches_parent),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
