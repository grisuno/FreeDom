/*
 * The view codec (spec/ipc_codec.md) over real pages: what the worker derived is what the parent
 * reads, member by member. A field set in the worker that never reaches the pipe fails here, on
 * the first page that uses it. With FREEDOM_WIRE_SEEDS=<dir> it leaves the small views as seeds
 * of `make fuzz-vw`.
 */
#define _GNU_SOURCE
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include "../src/tab_internal.h"
#include "view_check.h"

#define SEED_MAX (64u * 1024u)

typedef struct part { size_t off, len; const char *name; } part;
#define PART(t, m) { offsetof(t, m), sizeof(((t *)0)->m), #m }

static const part RUN_STR[] = { PART(pv_run, text), PART(pv_run, href), PART(pv_run, src), PART(pv_run, poster_src),
                                PART(pv_run, name), PART(pv_run, value), PART(pv_run, select_opts), PART(pv_run, font_list) };
/* What a byte comparison leaves out: the pointers and the padding before one of them. */
static const part RUN_SKIP[] = { PART(pv_run, text), PART(pv_run, href), PART(pv_run, src), PART(pv_run, poster_src),
                                 PART(pv_run, name), PART(pv_run, value), PART(pv_run, select_opts), PART(pv_run, font_list),
                                 { offsetof(pv_run, input_type) + sizeof(int), offsetof(pv_run, name) - offsetof(pv_run, input_type) - sizeof(int), "" } };

/* The texts a box carries in place: what follows their NUL means nothing. */
static const part BOX_TEXT[] = { PART(pv_box_def, bg_image_url), PART(pv_box_def, bg_image_url2), PART(pv_box_def, mask_url),
                                 PART(pv_box_def, content_str), PART(pv_box_def, content_before_str), PART(pv_box_def, content_after_str) };
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

static char *slurp(const char *path, size_t *n) {
    FILE *f = fopen(path, "rb");
    char *b = NULL;
    *n = 0;
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) == 0) {
        long l = ftell(f);
        rewind(f);
        if (l > 0 && (b = malloc((size_t)l + 1)) != NULL) *n = fread(b, 1, (size_t)l, f);
    }
    fclose(f);
    if (b != NULL) b[*n] = '\0';
    return b;
}

static pv_view *derive(const char *path) {
    size_t n = 0;
    char *h = slurp(path, &n);
    hp_document *d = NULL;
    pv_view *v = NULL;
    if (h != NULL && hp_parse(h, n, NULL, &d) == HP_OK)
        (void)pv_build_styled(d, 0, 0, 0, NULL, 0, 1000, &v);
    hp_document_free(d);
    free(h);
    return v;
}

/* Everything v holds on the wire, in a file at its start. */
static int wired(const pv_view *v) {
    int fd = memfd_create("view", MFD_CLOEXEC);
    assert_true(fd >= 0);
    assert_int_equal(write_view(fd, v), 0);
    assert_int_equal(lseek(fd, 0, SEEK_SET), 0);
    return fd;
}

static int covered(const part *p, size_t np, size_t at) {
    for (size_t i = 0; i < np; ++i)
        if (at >= p[i].off && at < p[i].off + p[i].len) return 1;
    return 0;
}

/* The first int of the two records that differs, outside skip. Reported by offset: `pahole` or the
 * struct says which member it is. */
static int same(const char *page, const char *what, size_t i, const void *a, const void *b, size_t size, const part *skip, size_t ns) {
    const uint8_t *x = a, *y = b;
    int bad = 0;
    for (size_t at = 0; at + sizeof(int) <= size; at += sizeof(int)) {
        int p, q;
        memcpy(&p, x + at, sizeof p);
        memcpy(&q, y + at, sizeof q);
        if (p == q || covered(skip, ns, at)) continue;
        print_error("%s: %s %zu, byte %zu: %d in the worker, %d in the parent\n", page, what, i, at, p, q);
        bad = 1;
    }
    return !bad;
}

static const char *str_at(const void *rec, const part *p) {
    const char *s;
    memcpy(&s, (const char *)rec + p->off, sizeof s);
    return s != NULL ? s : "";
}

static int compare(const char *page, const pv_view *a, const pv_view *b) {
    int ok = 1;
    assert_int_equal(a->count, b->count);
    assert_int_equal(a->nbox, b->nbox);
    assert_int_equal(a->ncont, b->ncont);
    for (size_t i = 0; i < a->count && ok; ++i) {
        ok &= same(page, "run", i, &a->runs[i], &b->runs[i], sizeof a->runs[0], RUN_SKIP, COUNT(RUN_SKIP));
        for (size_t k = 0; k < COUNT(RUN_STR); ++k)
            if (strcmp(str_at(&a->runs[i], &RUN_STR[k]), str_at(&b->runs[i], &RUN_STR[k])) != 0) {
                print_error("%s: run %zu: %s differs\n", page, i, RUN_STR[k].name);
                ok = 0;
            }
    }
    for (size_t i = 0; i < a->nbox && ok; ++i) {
        const char *x = (const char *)&a->boxes[i], *y = (const char *)&b->boxes[i];
        ok &= same(page, "box", i, x, y, sizeof a->boxes[0], BOX_TEXT, COUNT(BOX_TEXT));
        for (size_t k = 0; k < COUNT(BOX_TEXT); ++k)
            if (strcmp(x + BOX_TEXT[k].off, y + BOX_TEXT[k].off) != 0) {
                print_error("%s: box %zu: %s differs\n", page, i, BOX_TEXT[k].name);
                ok = 0;
            }
    }
    for (size_t i = 0; i < a->ncont && ok; ++i) ok &= same(page, "container", i, &a->conts[i], &b->conts[i], sizeof a->conts[0], NULL, 0);
    ok &= a->canvas_bg == b->canvas_bg && a->html_max_width == b->html_max_width && a->html_margin_top == b->html_margin_top &&
          a->html_center == b->html_center && memcmp(a->root_m, b->root_m, sizeof a->root_m) == 0 &&
          a->scroll_smooth == b->scroll_smooth && a->scroll_pad_top == b->scroll_pad_top &&
          a->scroll_pad_bottom == b->scroll_pad_bottom && a->data.n == b->data.n && a->links.n == b->links.n &&
          a->links.nhref == b->links.nhref && a->links.nblank == b->links.nblank && a->links.npolicy == b->links.npolicy;
    return ok;
}

static void seed(const char *page, int fd) {
    const char *dir = getenv("FREEDOM_WIRE_SEEDS");
    off_t n = lseek(fd, 0, SEEK_END);
    char path[1024];
    static uint8_t b[SEED_MAX];
    if (dir == NULL || n <= 0 || n > (off_t)sizeof b || pread(fd, b, (size_t)n, 0) != n) return;
    snprintf(path, sizeof path, "%s/%s.view", dir, page);
    FILE *f = fopen(path, "wb");
    if (f != NULL) { (void)fwrite(b, 1, (size_t)n, f); fclose(f); }
}

static int round_trip(const char *dir) {
    DIR *d = opendir(dir);
    int pages = 0, bad = 0;
    assert_non_null(d);
    for (struct dirent *e; (e = readdir(d)) != NULL;) {
        char path[512];
        size_t l = strlen(e->d_name);
        if (l < 6 || strcmp(e->d_name + l - 5, ".html") != 0) continue;
        snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        pv_view *v = derive(path), *back = NULL;
        if (v == NULL) continue;
        ++pages;
        int fd = wired(v);
        if (read_view(fd, &back) != 0 || !compare(e->d_name, v, back)) { print_error("%s does not cross\n", e->d_name); ++bad; }
        seed(e->d_name, fd);
        close(fd);
        pv_free(v);
        pv_free(back);
    }
    closedir(d);
    assert_true(pages > 10);
    return bad;
}

static void test_corpus_crosses_whole(void **s) { (void)s; assert_int_equal(round_trip("tests/parity/pages"), 0); }
static void test_examples_cross_whole(void **s) { (void)s; assert_int_equal(round_trip("examples"), 0); }

/* A worker that was taken over. */
static void test_links_are_settled(void **s) {
    (void)s;
    pv_view *v = derive("tests/parity/pages/pct-box.html"), *back = NULL;
    assert_non_null(v);
    assert_true(v->nbox > 2);
    v->boxes[1].parent_id = 9999;
    v->runs[0].block_id = INT32_MAX;
    v->runs[0].own_box_id = -7;
    int fd = wired(v);
    assert_int_equal(read_view(fd, &back), 0);
    close(fd);
    assert_int_equal(back->boxes[1].parent_id, -1);
    assert_int_equal(back->runs[0].block_id, -1);
    assert_int_equal(back->runs[0].own_box_id, -1);
    pv_free(back);
    v->boxes[0].parent_id = 1;                      /* 0 -> 1 -> 0: walking up never ended */
    v->boxes[1].parent_id = 0;
    fd = wired(v);
    assert_int_equal(read_view(fd, &back), -1);
    assert_null(back);
    close(fd);
    v->boxes[0].parent_id = -1;
    v->boxes[1].parent_id = 1;
    assert_int_equal(vck_links(v), -1);
    pv_free(v);
}

static void test_a_cut_stream_is_no_view(void **s) {
    (void)s;
    pv_view *v = derive("tests/parity/pages/pct-box.html"), *back = NULL;
    int fd = wired(v);
    off_t n = lseek(fd, 0, SEEK_END);
    for (off_t cut = n - 1; cut > 0; cut -= 1 + n / 60) {
        assert_int_equal(ftruncate(fd, cut), 0);
        assert_int_equal(lseek(fd, 0, SEEK_SET), 0);
        assert_int_equal(read_view(fd, &back), -1);
        assert_null(back);
    }
    close(fd);
    pv_free(v);
}

/* A link with a NUL inside would come back shorter than it was sent. */
static void test_a_link_with_a_nul_is_no_view(void **s) {
    (void)s;
    pv_view *v = derive("tests/parity/pages/pct-box.html"), *back = NULL;
    static const char HREF[] = "https://nul.example/x";
    assert_true(pv_links_href(&v->links, HREF, sizeof HREF - 1) >= 0);
    int fd = wired(v);
    size_t n = (size_t)lseek(fd, 0, SEEK_END);
    char *b = malloc(n);
    assert_non_null(b);
    assert_int_equal(pread(fd, b, n, 0), (ssize_t)n);
    char *at = memmem(b, n, HREF, sizeof HREF - 1);
    assert_non_null(at);
    assert_int_equal(pwrite(fd, "", 1, at - b + 8), 1);
    free(b);
    assert_int_equal(lseek(fd, 0, SEEK_SET), 0);
    assert_int_equal(read_view(fd, &back), -1);
    assert_null(back);
    close(fd);
    pv_free(v);
}

int main(void) {
    const struct CMUnitTest t[] = {
        cmocka_unit_test(test_corpus_crosses_whole), cmocka_unit_test(test_examples_cross_whole),
        cmocka_unit_test(test_links_are_settled), cmocka_unit_test(test_a_cut_stream_is_no_view),
        cmocka_unit_test(test_a_link_with_a_nul_is_no_view),
    };
    return cmocka_run_group_tests(t, NULL, NULL);
}
