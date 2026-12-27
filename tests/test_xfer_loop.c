/* test_xfer_loop -- spec/xfer_loop.md: many threads, one pool of connections. */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <cmocka.h>

#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "xfer_loop.h"

#define THREADS  12
#define REQUESTS 40

/* A keep-alive HTTP/1.1 server: answers each request with its own path. */
static int g_port;
static atomic_int g_conns, g_open;

static void *serve_conn(void *arg) {
    int fd = (int)(intptr_t)arg;
    char buf[4096];
    size_t n = 0;
    for (;;) {
        ssize_t r = read(fd, buf + n, sizeof buf - 1 - n);
        if (r <= 0) break;
        n += (size_t)r;
        buf[n] = '\0';
        char *end = strstr(buf, "\r\n\r\n");
        if (end == NULL) continue;
        char path[128] = "", out[512];
        (void)sscanf(buf, "GET %127s", path);
        int m = snprintf(out, sizeof out, "HTTP/1.1 200 OK\r\nContent-Length: %zu\r\n\r\n%s",
                         strlen(path), path);
        if (write(fd, out, (size_t)m) != m) break;
        n = 0;
    }
    close(fd);
    atomic_fetch_sub(&g_open, 1);
    return NULL;
}

static void *accept_main(void *arg) {
    int ls = (int)(intptr_t)arg;
    for (;;) {
        int fd = accept(ls, NULL, NULL);
        if (fd < 0) return NULL;
        atomic_fetch_add(&g_conns, 1);
        atomic_fetch_add(&g_open, 1);
        pthread_t th;
        if (pthread_create(&th, NULL, serve_conn, (void *)(intptr_t)fd) == 0) pthread_detach(th);
    }
}

static int setup(void **state) {
    (void)state;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    int ls = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a;
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    socklen_t l = sizeof a;
    if (ls < 0 || bind(ls, (struct sockaddr *)&a, sizeof a) != 0 || listen(ls, 64) != 0
        || getsockname(ls, (struct sockaddr *)&a, &l) != 0) return -1;
    g_port = ntohs(a.sin_port);
    pthread_t th;
    return pthread_create(&th, NULL, accept_main, (void *)(intptr_t)ls);
}

typedef struct sink { char b[256]; size_t n; int refuse; } sink;

static size_t on_body(char *p, size_t s, size_t n, void *ud) {
    sink *k = (sink *)ud;
    if (k->refuse || k->n + s * n >= sizeof k->b) return 0;
    memcpy(k->b + k->n, p, s * n);
    k->n += s * n;
    k->b[k->n] = '\0';
    return s * n;
}

static const char *g_site;

static CURLcode get(int port, const char *path, sink *k, long *code) {
    char url[256];
    snprintf(url, sizeof url, "http://127.0.0.1:%d%s", port, path);
    CURL *h = curl_easy_init();
    curl_easy_setopt(h, CURLOPT_URL, url);
    curl_easy_setopt(h, CURLOPT_WRITEFUNCTION, on_body);
    curl_easy_setopt(h, CURLOPT_WRITEDATA, k);
    CURLcode rc = xl_run(h, g_site);
    *code = 0;
    curl_easy_getinfo(h, CURLINFO_RESPONSE_CODE, code);
    curl_easy_cleanup(h);
    return rc;
}

static void *client_main(void *arg) {
    int id = (int)(intptr_t)arg, bad = 0;
    for (int i = 0; i < REQUESTS; ++i) {
        char path[64];
        long code;
        sink k = { .n = 0 };
        snprintf(path, sizeof path, "/t%d/r%d", id, i);
        if (get(g_port, path, &k, &code) != CURLE_OK || code != 200 || strcmp(k.b, path) != 0) ++bad;
    }
    return (void *)(intptr_t)bad;
}

static void test_concurrent_callers_share_connections(void **state) {
    (void)state;
    pthread_t th[THREADS];
    for (int i = 0; i < THREADS; ++i)
        assert_int_equal(pthread_create(&th[i], NULL, client_main, (void *)(intptr_t)i), 0);
    intptr_t bad = 0;
    for (int i = 0; i < THREADS; ++i) {
        void *r = NULL;
        pthread_join(th[i], &r);
        bad += (intptr_t)r;
    }
    assert_int_equal(bad, 0);
    assert_true(atomic_load(&g_conns) <= THREADS);   /* kept alive across threads */
}

static void test_errors_reach_the_caller(void **state) {
    (void)state;
    long code;
    sink k = { .refuse = 1 };
    assert_int_equal(get(g_port, "/x", &k, &code), CURLE_WRITE_ERROR);
    sink ok = { .n = 0 };
    assert_int_equal(get(1, "/x", &ok, &code), CURLE_COULDNT_CONNECT);
    assert_int_equal(get(g_port, "/after", &ok, &code), CURLE_OK);
    assert_string_equal(ok.b, "/after");
    assert_int_equal(xl_run(NULL, ""), CURLE_BAD_FUNCTION_ARGUMENT);
}

/* A connection never serves two sites, and the sites left behind keep none open. */
static void test_each_site_has_its_connections(void **state) {
    (void)state;
    static const char *const order[] = { "a.test", "b.test", "a.test", "b.test", "a.test" };
    int from = atomic_load(&g_conns);
    long code;
    for (size_t i = 0; i < sizeof order / sizeof order[0]; ++i) {
        sink k = { .n = 0 };
        g_site = order[i];
        assert_int_equal(get(g_port, "/s", &k, &code), CURLE_OK);
        assert_int_equal(atomic_load(&g_conns) - from, i == 0 ? 1 : 2);
    }
    char name[32];
    for (int i = 0; i < 100; ++i) {
        sink k = { .n = 0 };
        snprintf(name, sizeof name, "s%d.test", i);
        g_site = name;
        assert_int_equal(get(g_port, "/s", &k, &code), CURLE_OK);
    }
    g_site = NULL;
    for (int i = 0; i < 100 && atomic_load(&g_open) > 16; ++i) usleep(20000);
    assert_true(atomic_load(&g_open) <= 16);
}

static void test_forget_closes_what_is_idle(void **state) {
    (void)state;
    long code;
    sink k = { .n = 0 }, again = { .n = 0 };
    assert_int_equal(get(g_port, "/f", &k, &code), CURLE_OK);
    assert_true(atomic_load(&g_open) > 0);
    xl_forget();
    for (int i = 0; i < 100 && atomic_load(&g_open) != 0; ++i) usleep(20000);
    assert_int_equal(atomic_load(&g_open), 0);
    assert_int_equal(get(g_port, "/f", &again, &code), CURLE_OK);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_concurrent_callers_share_connections),
        cmocka_unit_test(test_errors_reach_the_caller),
        cmocka_unit_test(test_each_site_has_its_connections),
        cmocka_unit_test(test_forget_closes_what_is_idle),
    };
    return cmocka_run_group_tests(tests, setup, NULL);
}
