/* Subresource Integrity inside the worker (spec/sri.md). */
#define _GNU_SOURCE
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmocka.h>

#include "sha2.h"
#include "tab.h"

#define CSS "p{color:#00ff00}"
#define BAD "sha256-AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA="

/* The name of the script is what it logs; the last byte of bin.js is not UTF-8. */
static const char *body_of(const char *url) {
    return strstr(url, ".css") != NULL ? CSS : strstr(url, "bin.js") != NULL ? "log('bin')//\xff"
         : strstr(url, "mod.js") != NULL ? "log('mod');export const v=1;" : strstr(url, "data") != NULL ? "data" : "log('x')";
}

static int fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len, int *st, char **ob, size_t *ol,
                 char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (url == NULL || (*ob = strdup(body_of(url))) == NULL) return -1;
    *ol = strlen(*ob);
    *oct = strdup(strstr(url, ".js") != NULL ? "text/javascript" : strstr(url, ".css") != NULL ? "text/css" : "text/plain");
    *st = 200;
    return 0;
}

static const char *good(const char *url) {
    static const char L[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    static char out[80];
    uint8_t d[33] = { 0 };
    assert_int_equal(sha_digest(SHA_256, body_of(url), strlen(body_of(url)), d), 0);
    size_t o = (size_t)snprintf(out, sizeof out, "sha256-");
    for (size_t i = 0; i < 33; i += 3) {
        const unsigned v = (unsigned)d[i] << 16 | (unsigned)d[i + 1] << 8 | d[i + 2];
        out[o++] = L[v >> 18]; out[o++] = L[v >> 12 & 63]; out[o++] = L[v >> 6 & 63]; out[o++] = L[v & 63];
    }
    out[o - 1] = '=';
    out[o] = '\0';
    return out;
}

static void check(const char *js, tab *t, const char *want) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    assert_non_null(r.value);
    if (strcmp(r.value, want) != 0) print_message("%s\n", js);
    assert_string_equal(r.value, want);
    tab_eval_result_free(&r);
}

/* fmt: %1$s = the right hash of url, %2$s = a wrong one. */
static tab *load(const char *url, const char *fmt) {
    char h[2048];
    tab *t = NULL;
    tab_page p;
    size_t n = (size_t)snprintf(h, sizeof h, "<html><head><script>window.L=[];function log(s){L.push(s)}"
                                "function add(o,tag){var s=document.createElement(tag||'script');for(var k in o)s[k]=o[k];s.onload=function(){log('load')};"
                                "s.onerror=function(){log('error')};document.head.appendChild(s)}</script>");
    assert_true(n < sizeof h);
    const char *good_hash = good(url);
    for (const char *q = fmt; *q != '\0';) {
        const char *sub = NULL;
        size_t consume = 1;
        if (strncmp(q, "%1$s", 4) == 0) {
            sub = good_hash;
            consume = 4;
        } else if (strncmp(q, "%2$s", 4) == 0) {
            sub = BAD;
            consume = 4;
        }
        size_t len = sub != NULL ? strlen(sub) : 1;
        assert_true(n + len < sizeof h);
        if (sub != NULL)
            memcpy(h + n, sub, len);
        else
            h[n] = *q;
        n += len;
        q += consume;
    }
    h[n] = '\0';
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    assert_int_equal(tab_load_full(t, h, strlen(h), "https://a.test/d/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 12; ++i) {
        assert_int_equal(tab_tick(t, 20, &p), TAB_OK);
        tab_page_free(&p);
    }
    return t;
}

static void expect(const char *url, const char *fmt, const char *want) {
    tab *t = load(url, fmt);
    check("L.join()", t, want);
    tab_close(t);
}

#define END "</head><body><p>a</p></body></html>"

static void test_document_scripts(void **state) {
    (void)state;
    expect("x.js", "<script src=/x.js integrity='%1$s'></script><script src=/x.js integrity='%2$s'></script>" END, "x");
    expect("x.js", "<script defer src=/x.js integrity='%2$s'></script><script async src=/x.js integrity='%2$s'></script>" END, "");
    expect("x.js", "<script async src=/x.js integrity='%1$s'></script>" END, "x");
    expect("bin.js", "<script src=/bin.js integrity='%1$s'></script>" END, "bin");
    expect("bin.js", "<script async src=/bin.js integrity='%1$s'></script>" END, "bin");
}

static void test_modules(void **state) {
    (void)state;
    expect("mod.js", "<script type=module src=/mod.js integrity='%2$s'></script>" END, "");
    expect("mod.js", "<script type=module src=/mod.js integrity='%1$s'></script>" END, "mod");
    expect("mod.js", "<script>add({type:'module',src:'/mod.js',integrity:'%2$s'})</script>" END, "error");
    expect("mod.js", "<script>add({type:'module',src:'/mod.js',integrity:'%1$s'})</script>" END, "mod,load");
}

static void test_inserted_scripts(void **state) {
    (void)state;
    expect("x.js", "<script>add({src:'/x.js',integrity:'%1$s'})</script>" END, "x,load");
    expect("x.js", "<script>add({src:'/x.js',integrity:'%2$s'})</script>" END, "error");
}

static void test_sheets(void **state) {
    (void)state;
    static const char COLOR[] = "getComputedStyle(document.querySelector('p')).color";
    tab *t = load("x.css", "<link rel=stylesheet href=/x.css integrity='%1$s'>" END);
    check(COLOR, t, "rgb(0, 255, 0)");
    tab_close(t);
    t = load("x.css", "<link rel=stylesheet href=/x.css integrity='%2$s'>" END);
    check(COLOR, t, "rgb(0, 0, 0)");
    tab_close(t);
    t = load("x.css", "<script>add({rel:'stylesheet',href:'/x.css',integrity:'%2$s'},'link')</script>" END);
    check("L.join()+" "getComputedStyle(document.querySelector('p')).color", t, "errorrgb(0, 0, 0)");
    tab_close(t);
    t = load("x.css", "<script>add({rel:'stylesheet',href:'/x.css',integrity:'%1$s'},'link')</script>" END);
    check("L.join()+" "getComputedStyle(document.querySelector('p')).color", t, "loadrgb(0, 255, 0)");
    tab_close(t);
}

static void test_fetch(void **state) {
    (void)state;
    expect("data", "<script>fetch('/data',{integrity:'%1$s'}).then(function(r){return r.text()}).then(log)</script>" END, "data");
    expect("data", "<script>fetch('/data',{integrity:'%2$s'}).then(log,function(e){log(e.name)})</script>" END, "TypeError");
}

int main(int argc, char **argv) {
    tab_worker_dispatch(argc, argv);
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_document_scripts), cmocka_unit_test(test_modules), cmocka_unit_test(test_inserted_scripts),
        cmocka_unit_test(test_sheets), cmocka_unit_test(test_fetch),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
