#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <poll.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <cmocka.h>

#include "ext_api.h"
#include "ext_host.h"
#include "req_meta.h"
#include "tab.h"

static void wfile(const char *dir, const char *name, const char *text) {
    char p[256];
    snprintf(p, sizeof p, "%s/%s", dir, name);
    FILE *f = fopen(p, "w");
    assert_non_null(f);
    fputs(text, f);
    fclose(f);
}

static char *new_ext(const char *root, const char *id, const char *perms, const char *bg, char d[256]) {
    char m[1024];
    snprintf(d, 256, "%s/%s", root, id);
    assert_int_equal(mkdir(d, 0700), 0);
    snprintf(m, sizeof m, "{\"manifest_version\":2,\"name\":\"%s\",\"version\":\"1\",\"applications\":{\"gecko\":"
             "{\"id\":\"%s@t\"}},\"permissions\":[%s],\"background\":{%s}}", id, id, perms, bg);
    wfile(d, "manifest.json", m);
    return d;
}

#define BLOCK "\"webRequest\",\"webRequestBlocking\",\"<all_urls>\""

static wr_verdict ask(xh_group *g, const char *url, char *to, size_t cap, uint16_t *ext) {
    wr_request r = { .url = url, .initiator = "https://page.test/", .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = 1 };
    return xh_web_request(g, WR_BEFORE_REQUEST, &r, 20000, ext, to, cap);
}

typedef struct job { xh_group *g; const char *url; wr_verdict v; } job;
static void *ask_thread(void *a) {
    job *j = (job *)a;
    char to[64];
    j->v = ask(j->g, j->url, to, sizeof to, NULL);
    return NULL;
}

/* A background.page (classic script + module) that blocks, redirects, answers late, throws. */
static void test_blocking_background_page(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256];
    assert_non_null(mkdtemp(root));
    new_ext(root, "a", BLOCK, "\"page\":\"bg.html\"", d);
    wfile(d, "bg.html", "<!doctype html><script src=\"c.js\"></script><script type=\"module\" src=\"m.js\"></script>");
    wfile(d, "c.js", "self.shared=typeof browser;");
    wfile(d, "dep.js", "export const host='ads.test';");
    wfile(d, "m.js",
          "import {host} from './dep.js';"
          "browser.webRequest.onBeforeRequest.addListener(function(q){"
          "if(q.url.includes('boom'))throw new Error('x');"
          "if(q.url.includes('late'))return new Promise(function(r){setTimeout(function(){r({cancel:true});},40);});"
          "if(q.url.includes('to'))return Promise.resolve({redirectUrl:'https://b.test/?'+q.type+q.tabId+shared});"
          "if(q.url.includes('no'))return {};"
          "return {cancel:true};},{urls:['*://*.'+host+'/*'],types:['script']},['blocking']);");
    new_ext(root, "b", "\"webRequest\",\"<all_urls>\"", "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js", "browser.webRequest.onBeforeRequest.addListener(function(){return {cancel:true};},{urls:['<all_urls>']},['blocking']);");
    wxs_store *s = wxs_load_root(root);
    assert_int_equal(wxs_count(s), 2);
    xh_group *g = xh_group_start(s, NULL, 0);
    assert_non_null(g);
    char to[128];
    uint16_t ext = 99;
    /* asked while the background still starts: it waits instead of slipping through */
    assert_int_equal(ask(g, "https://x.ads.test/a.js", to, sizeof to, &ext), WR_CANCEL);
    assert_string_equal(wxs_ext_id(s, ext), "a@t");
    assert_int_equal(ask(g, "https://ok.test/a.js", to, sizeof to, &ext), WR_PASS);
    assert_int_equal(ask(g, "https://x.ads.test/no", to, sizeof to, &ext), WR_PASS);
    assert_int_equal(ask(g, "https://x.ads.test/boom", to, sizeof to, &ext), WR_PASS);
    assert_int_equal(ask(g, "https://x.ads.test/late", to, sizeof to, &ext), WR_CANCEL);
    assert_int_equal(ask(g, "https://x.ads.test/to", to, sizeof to, &ext), WR_REDIRECT);
    assert_string_equal(to, "https://b.test/?script1object");
    pthread_t th[8];
    job j[8];
    for (int i = 0; i < 8; ++i) {
        j[i] = (job){ g, (i & 1) ? "https://x.ads.test/late" : "https://x.ads.test/no", WR_REDIRECT };
        assert_int_equal(pthread_create(&th[i], NULL, ask_thread, &j[i]), 0);
    }
    for (int i = 0; i < 8; ++i) {
        pthread_join(th[i], NULL);
        assert_int_equal(j[i].v, (i & 1) ? WR_CANCEL : WR_PASS);
    }
    /* a live background that never answers: cancelled at the deadline, and still asked after */
    wr_request r = { .url = "https://x.ads.test/late", .initiator = NULL, .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = 1 };
    assert_int_equal(xh_web_request(g, WR_BEFORE_REQUEST, &r, 1, &ext, to, sizeof to), WR_CANCEL);
    assert_int_equal(ask(g, "https://x.ads.test/no", to, sizeof to, &ext), WR_PASS);
    xh_group_free(g);
    wxs_free(s);
}

/* A background that hangs costs the page one full wait, not one per request, and gets its time back
 * once it answers (spec/web_request.md section 2: the budget). */
static double secs(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}

static void test_hung_background_costs_one_wait(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], to[128];
    assert_non_null(mkdtemp(root));
    new_ext(root, "a", BLOCK, "\"scripts\":[\"a.js\"]", d);
    wfile(d, "a.js", "browser.webRequest.onBeforeRequest.addListener(function(q){if(q.url.includes('hang'))"
                     "return new Promise(function(){});if(q.url.includes('slow'))return new Promise(function(r){"
                     "setTimeout(function(){r({});},600);});return {};},{urls:['<all_urls>']},['blocking']);");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 0);
    assert_non_null(g);
    assert_int_equal(ask(g, "https://x.test/ok", to, sizeof to, NULL), WR_PASS);
    wr_request r = { .url = "https://x.test/hang", .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = 1 };
    assert_int_equal(xh_web_request(g, WR_BEFORE_REQUEST, &r, 1500, NULL, to, sizeof to), WR_CANCEL);
    double t0 = secs();
    for (int i = 0; i < 4; ++i)
        assert_int_equal(xh_web_request(g, WR_BEFORE_REQUEST, &r, 1500, NULL, to, sizeof to), WR_CANCEL);
    assert_true(secs() - t0 < 3.0);
    assert_int_equal(ask(g, "https://x.test/ok", to, sizeof to, NULL), WR_PASS);     /* answered: trusted with time again */
    assert_int_equal(ask(g, "https://x.test/slow", to, sizeof to, NULL), WR_PASS);
    xh_group_free(g);
    wxs_free(s);
}

/* Every background script is a script of its own: its "use strict" rules it alone, a throw in one does
 * not stop the next, and what they declare is shared (HTML's classic scripts). */
static void test_background_scripts_are_separate(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], to[128];
    assert_non_null(mkdtemp(root));
    new_ext(root, "a", BLOCK, "\"scripts\":[\"a.js\",\"b.js\",\"c.js\"]", d);
    wfile(d, "a.js", "\"use strict\";var strict=(function(){return this===undefined;})();");
    wfile(d, "b.js", "function sloppy(){return this===window;} let kept=1; throw new Error('b');");
    wfile(d, "c.js", "browser.webRequest.onBeforeRequest.addListener(function(){return {redirectUrl:'https://r.test/?'+"
                     "[strict,window.strict,sloppy(),kept,chrome===browser].join()};},{urls:['<all_urls>']},['blocking']);");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 0);
    assert_non_null(g);
    assert_int_equal(ask(g, "https://x.test/", to, sizeof to, NULL), WR_REDIRECT);
    assert_string_equal(to, "https://r.test/?true,true,true,1,true");
    xh_group_free(g);
    wxs_free(s);
}

/* Two listeners of one extension and another extension edit the headers of one request. */
static void test_header_events(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], to[128], ops[HO_BLOCK_MAX];
    assert_non_null(mkdtemp(root));
    new_ext(root, "a", BLOCK, "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js",
          "var W=browser.webRequest,F={urls:['<all_urls>']};"
          "W.onBeforeSendHeaders.addListener(function(q){if(q.url.includes('stop'))return{cancel:true};"
          "return{requestHeaders:q.requestHeaders.filter(function(h){return h.name.toLowerCase()!=='cookie';})};},F,['blocking','requestHeaders']);"
          "W.onBeforeSendHeaders.addListener(function(q){q.requestHeaders.push({name:'DNT',value:String(q.requestHeaders.length)});"
          "return Promise.resolve({requestHeaders:q.requestHeaders});},F,['blocking','requestHeaders']);"
          "W.onHeadersReceived.addListener(function(q){if(q.responseHeaders!==undefined)return{cancel:true};"
          "return q.statusCode===302?{redirectUrl:'https://b.test/'}:{responseHeaders:[]};},F,['blocking']);");
    new_ext(root, "b", BLOCK, "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js", "browser.webRequest.onBeforeSendHeaders.addListener(function(q){"
                      "return{requestHeaders:q.requestHeaders.concat([{name:'X-B',value:'1'},{name:'dnt',value:'9'}])};},"
                      "{urls:['<all_urls>']},['blocking','requestHeaders']);");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 0);
    assert_non_null(g);
    (void)ask(g, "https://x.test/", to, sizeof to, NULL);        /* both have loaded once this returns */
    wr_request r = { .url = "https://x.test/", .dest = RQM_IMAGE, .tab = 1, .now_ms = 1.0, .id = 3,
                     .headers = "Accept: a\nCookie: s=1\n", .ops = ops, .ops_cap = sizeof ops };
    assert_int_equal(xh_web_request(g, WR_BEFORE_HEADERS, &r, 20000, NULL, to, sizeof to), WR_PASS);
    assert_string_equal(ops, "-cookie\n=dnt: 1\n=x-b: 1\n");     /* the first extension to touch a header keeps it */
    r.url = "https://x.test/stop";
    assert_int_equal(xh_web_request(g, WR_BEFORE_HEADERS, &r, 20000, NULL, to, sizeof to), WR_CANCEL);
    r.status = 200;
    assert_int_equal(xh_web_request(g, WR_HEADERS_RECEIVED, &r, 20000, NULL, to, sizeof to), WR_PASS);
    assert_string_equal(ops, "");                /* a list from a listener that never asked for one */
    r.status = 302;
    assert_int_equal(xh_web_request(g, WR_HEADERS_RECEIVED, &r, 20000, NULL, to, sizeof to), WR_REDIRECT);
    assert_string_equal(to, "https://b.test/");
    xh_group_free(g);
    wxs_free(s);
}

/* What the page gets of body for url, after the filters. NULL: the request failed. */
static char *filtered(xh_group *g, const char *url, const char *body, unsigned wait) {
    static uint64_t id = 100;
    char to[64];
    wr_request r = { .url = url, .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = ++id };
    assert_int_equal(xh_web_request(g, WR_BEFORE_REQUEST, &r, 20000, NULL, to, sizeof to), WR_PASS);
    size_t n = strlen(body);
    uint8_t *b = (uint8_t *)strdup(body);
    if (xh_filter_body(g, &r, wait, NULL, &b, &n) != 0) { free(b); return NULL; }
    assert_int_equal(strlen((char *)b), n);
    return (char *)b;
}

static void got(xh_group *g, const char *url, const char *body, const char *want) {
    char *b = filtered(g, url, body, 20000);
    assert_non_null(b);
    assert_string_equal(b, want);
    free(b);
}

/* filterResponseData in two extensions over one body, and every way a filter ends. */
static void test_filter_body(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], to[64];
    assert_non_null(mkdtemp(root));
    new_ext(root, "a", BLOCK, "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js",
          "var W=browser.webRequest,E=new TextEncoder(),D=new TextDecoder(),seen='';"
          "W.onBeforeRequest.addListener(function(q){var u=q.url;if(!u.includes('/f'))return;var f=W.filterResponseData(q.requestId);"
          "if(u.includes('hang'))return;f.onerror=function(){seen+='E'+f.status;};"
          "f.onstart=function(){seen='s';if(u.includes('disc'))f.disconnect();};"
          "f.ondata=function(e){seen+='d';if(u.includes('half')){f.write(E.encode('h:'));f.disconnect();return;}f.write(E.encode('a('+D.decode(e.data)+')'));};"
          "f.onstop=function(){f.write(E.encode(seen));if(u.includes('late'))setTimeout(function(){f.write(E.encode('!'));f.close();},30);else f.close();};"
          "},{urls:['<all_urls>']},['blocking']);");
    new_ext(root, "b", BLOCK, "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js", "browser.webRequest.onBeforeRequest.addListener(function(q){if(!q.url.includes('two'))return;"
                      "var f=browser.webRequest.filterResponseData(q.requestId);f.ondata=function(e){f.write(e.data);f.write(new Uint8Array([98]));};"
                      "f.onstop=function(){f.close();};},{urls:['<all_urls>']},['blocking']);");
    new_ext(root, "c", "\"webRequest\",\"<all_urls>\"", "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js", "if(browser.webRequest.filterResponseData)browser.nothing.x();");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 0);
    assert_non_null(g);
    (void)ask(g, "https://x.test/", to, sizeof to, NULL);
    got(g, "https://x.test/plain", "body", "body");
    got(g, "https://x.test/f", "body", "a(body)sd");
    got(g, "https://x.test/f", "", "s");
    got(g, "https://x.test/f-late", "q", "a(q)sd!");
    got(g, "https://x.test/f-disc", "body", "body");
    got(g, "https://x.test/f-half", "body", "h:");           /* it had taken the data */
    got(g, "https://x.test/f-two", "z", "a(z)sdb");
    got(g, "https://x.test/two", "z", "zb");
    assert_null(filtered(g, "https://x.test/f-hang", "z", 200));
    got(g, "https://x.test/f", "body", "a(body)sd");         /* and it goes on filtering */
    size_t big = (size_t)7 << 20;                             /* more than one piece each way */
    char *in = (char *)malloc(big + 1);
    assert_non_null(in);
    memset(in, 'k', big);
    in[big] = '\0';
    char *o = filtered(g, "https://x.test/f", in, 20000);
    assert_non_null(o);
    assert_int_equal(strlen(o), big + 5);
    assert_memory_equal(o, "a(kk", 4);
    assert_string_equal(o + big + 1, "k)sd");
    free(in);
    free(o);
    xh_group_free(g);
    wxs_free(s);
}

static void *gate_thread(void *a) {
    char to[64];
    wr_request r = { .url = "https://x.test/hang", .initiator = NULL, .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = 0 };
    wr_verdict *v = (wr_verdict *)((void **)a)[1];
    *v = xh_gate_request((xh_gate *)((void **)a)[0], WR_BEFORE_REQUEST, &r, 20000, NULL, to, sizeof to);
    return NULL;
}

/* Replacing the group while a thread waits in it: the thread is let go, nothing is freed under it. */
static void test_gate_releases_waiters(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], to[64];
    assert_non_null(mkdtemp(root));
    new_ext(root, "h", BLOCK, "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js", "browser.webRequest.onBeforeRequest.addListener(function(q){"
                      "return q.url.includes('hang')?new Promise(function(){}):undefined;},{urls:['<all_urls>']},['blocking']);");
    wxs_store *s = wxs_load_root(root);
    static xh_gate t = XH_GATE_INIT;
    xh_group *g = xh_group_start(s, NULL, 0);
    xh_gate_set(&t, g);
    wr_request r = { .url = "https://x.test/ok", .initiator = NULL, .dest = RQM_SCRIPT, .tab = 1, .now_ms = 1.0, .id = 0 };
    assert_int_equal(xh_gate_request(&t, WR_BEFORE_REQUEST, &r, 20000, NULL, to, sizeof to), WR_PASS);
    assert_true(r.id == 1);
    wr_verdict v = WR_REDIRECT;
    void *arg[2] = { &t, &v };
    pthread_t th;
    assert_int_equal(pthread_create(&th, NULL, gate_thread, arg), 0);
    struct timespec ts = { 0, 200000000L };
    nanosleep(&ts, NULL);
    xh_gate_set(&t, NULL);
    xh_group_free(g);
    pthread_join(th, NULL);
    assert_int_equal(v, WR_PASS);
    assert_int_equal(xh_gate_request(&t, WR_BEFORE_REQUEST, &r, 20000, NULL, to, sizeof to), WR_PASS);
    wxs_free(s);
}

/* Firefox's storage.local keeps what structured clone keeps: uBlock Origin stores its compiled
 * engine as Maps and typed arrays, and reads {} as "never saved". */
static void test_storage_structured_clone(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256];
    assert_non_null(mkdtemp(root));
    new_ext(root, "s", "\"storage\"", "\"scripts\":[\"bg.js\"]", d);
    wfile(d, "bg.js",
          "(async function(){var u=new Uint32Array([1,4294967295]),b=new Uint8Array(70000).map(function(x,i){return i*7;});"
          "await browser.storage.local.set({m:new Map([['a',u],[2,new Set(['x'])]]),d:new Date(5),b:b,n:12n,"
          "o:{'$fxc':'Map',v:1},p:{q:[1,null,'z']},v:new DataView(new Uint8Array([9,8]).buffer,1),u:undefined});"
          "var g=await browser.storage.local.get(null),m=g.m;"
          "var ok=[m instanceof Map,m.get('a') instanceof Uint32Array&&m.get('a')[1]===4294967295,m.get(2).has('x'),"
          "g.d instanceof Date&&+g.d===5,g.b.length===70000&&g.b.every(function(x,i){return x===(i*7&255);}),g.n===12n,"
          "g.o.$fxc==='Map'&&g.o.v===1,JSON.stringify(g.p)==='{\"q\":[1,null,\"z\"]}',g.v.getUint8(0)===8,!('u' in g)];"
          "browser.runtime.sendMessage(ok.join(','));})().catch(function(e){browser.runtime.sendMessage(String(e));});");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 1);
    assert_non_null(g);
    xa_state *xa = xa_new();
    size_t ml = 0;
    const char *mj = wxs_manifest_json(s, 0, &ml);
    assert_int_equal(xa_add_ext(xa, 0, mj, ml), 0);
    char got[256] = "";
    for (int i = 0; i < 100 && got[0] == '\0'; ++i) {
        struct pollfd p = { xh_group_fd(g), POLLIN, 0 };
        (void)poll(&p, 1, 100);
        xh_out o[8];
        size_t n = xh_group_take(g, o, 8);
        for (size_t k = 0; k < n; ++k) {
            char *rep = NULL;
            size_t rl = 0;
            xa_result f;
            if (o[k].data != NULL && xa_wire(xa, 0, o[k].data, o[k].len, &rep, &rl, &f)) {
                if (rep != NULL) assert_int_equal(xh_group_post(g, 0, rep, rl), 0);
                free(rep);
                xa_result_free(&f);
            } else if (o[k].data != NULL && o[k].data[0] == 'm') {
                snprintf(got, sizeof got, "%s", strrchr(o[k].data, '\t') + 1);
            }
            free(o[k].data);
        }
    }
    assert_string_equal(got, "\"true,true,true,true,true,true,true,true,true,true\"");
    xh_group_free(g);
    xa_free(xa);
    wxs_free(s);
}

/* The parent's tab list reaches the background as events; its page's scripts resolve against the
 * page's own directory; what an extension tests for before asking exists. */
static void test_background_hears_tabs(void **state) {
    (void)state;
    char root[64] = "/tmp/freedom-xh-XXXXXX", d[256], sub[300];
    assert_non_null(mkdtemp(root));
    new_ext(root, "t", "\"tabs\",\"webNavigation\",\"notifications\",\"privacy\",\"webRequest\"", "\"page\":\"bg/index.html\"", d);
    snprintf(sub, sizeof sub, "%s/bg", d);
    assert_int_equal(mkdir(sub, 0700), 0);
    wfile(sub, "index.html", "<script src=\"../lib.js\"></script><script src=\"./x/../index.js\" defer></script>");
    wfile(d, "lib.js", "self.log=[lib()];function lib(){return typeof browser.notifications.create+browser.runtime.PlatformOs.ANDROID"
          "+browser.webRequest.OnBeforeSendHeadersOptions.hasOwnProperty('EXTRA_HEADERS')+typeof browser.cookies;}");
    wfile(sub, "index.js",
          "browser.runtime.onInstalled.addListener(function(d){log.push(d.reason);});browser.runtime.onStartup.addListener(function(){log.push('up');});"
          "browser.tabs.onUpdated.addListener(function(id,c,t){log.push(id+(c.status||c.title)+(t.url||''));});"
          "browser.webNavigation.onCommitted.addListener(function(q){log.push('nav'+q.frameId+q.url+(q.timeStamp>0));});"
          "browser.webNavigation.onCompleted.addListener(function(){browser.privacy.network.networkPredictionEnabled.get({}).then(function(v){"
          "browser.runtime.sendMessage(log.join(' ')+' '+v.value);});});");
    wxs_store *s = wxs_load_root(root);
    xh_group *g = xh_group_start(s, NULL, 1);
    assert_non_null(g);
    xa_state *xa = xa_new();
    size_t ml = 0, n = 0;
    const char *mj = wxs_manifest_json(s, 0, &ml);
    assert_int_equal(xa_add_ext(xa, 0, mj, ml), 0);
    xa_tab t = { .id = 7, .active = 1, .url = "about:blank", .title = "" };
    assert_int_equal(xa_set_tabs(xa, &t, 1), 1);
    t.doc = 1;
    t.url = "https://a.test/";
    assert_int_equal(xa_set_tabs(xa, &t, 1), 1);
    for (int i = 0, answered = 0; i < 100 && !answered; ++i) {      /* the background asks if it is new */
        struct pollfd p = { xh_group_fd(g), POLLIN, 0 };
        (void)poll(&p, 1, 100);
        xh_out o[8];
        size_t k = xh_group_take(g, o, 8);
        for (size_t j = 0; j < k; ++j) {
            char *rep = NULL;
            size_t rl = 0;
            xa_result f;
            xa_set_caller(xa, XA_CALLER_BG);
            if (o[j].data != NULL && xa_wire(xa, 0, o[j].data, o[j].len, &rep, &rl, &f) == 1) {
                assert_int_equal(xh_group_post(g, 0, rep, rl), 0);
                answered = 1;
                free(rep);
                xa_result_free(&f);
            }
            free(o[j].data);
        }
    }
    char *m = xa_tab_events(xa, 0, &n);
    assert_non_null(m);
    assert_int_equal(xh_group_post(g, 0, m, n), 0);
    free(m);
    char got[256] = "";
    for (int i = 0; i < 100 && got[0] == '\0'; ++i) {
        struct pollfd p = { xh_group_fd(g), POLLIN, 0 };
        (void)poll(&p, 1, 100);
        xh_out o[8];
        size_t k = xh_group_take(g, o, 8);
        for (size_t j = 0; j < k; ++j) {
            if (o[j].data != NULL && o[j].data[0] == 'm') snprintf(got, sizeof got, "%s", strrchr(o[j].data, '\t') + 1);
            free(o[j].data);
        }
    }
    assert_string_equal(got, "\"functionandroidfalseundefined install nav0https://a.test/true 7loadinghttps://a.test/ 7completehttps://a.test/ false\"");
    xh_group_free(g);
    xa_free(xa);
    wxs_free(s);
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_blocking_background_page),
        cmocka_unit_test(test_background_scripts_are_separate),
        cmocka_unit_test(test_hung_background_costs_one_wait),
        cmocka_unit_test(test_header_events),
        cmocka_unit_test(test_filter_body),
        cmocka_unit_test(test_gate_releases_waiters),
        cmocka_unit_test(test_storage_structured_clone),
        cmocka_unit_test(test_background_hears_tabs),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
