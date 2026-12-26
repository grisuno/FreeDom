#define _DEFAULT_SOURCE
/*
 * TDD suite for freedom CLI (Hito 5 integration).
 *
 * Exercises the built freedom binary from the outside: argument handling,
 * local file rendering, and URL policy rejection. The binary must exist at
 * ./build/freedom before these tests run.
 *
 * Build: make test   ;   ASan: make asan
 */

#define _POSIX_C_SOURCE 200809L

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <setjmp.h>
#include <string.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cmocka.h>

#include "image_decode.h"

#define FREEDOM_BIN "./build/freedom"
#define OUT_FILE    "__freedom_test_out.txt"
#define ERR_FILE    "__freedom_test_err.txt"

static int run_freedom(const char *arg, char *out, size_t out_size, int *exit_status) {
    char cmd[2048];
    const char *a = (arg != NULL) ? arg : "";
    int n = snprintf(cmd, sizeof cmd,
                     "%s --headless %s >" OUT_FILE " 2>" ERR_FILE,
                     FREEDOM_BIN, a);
    if (n < 0 || (size_t)n >= sizeof cmd) return -1;

    int rc = system(cmd);
    if (rc == -1) return -1;
    *exit_status = WEXITSTATUS(rc);

    FILE *f = fopen(OUT_FILE, "r");
    if (f == NULL) return -1;
    size_t got = fread(out, 1, out_size - 1, f);
    out[got] = '\0';
    fclose(f);
    return 0;
}

/* Runs the binary with a raw argument string (no implicit --headless), capturing
 * stdout into OUT_FILE. Used by the --download-pdf tests, which set their own mode. */
static int run_freedom_raw(const char *args, int *exit_status) {
    char cmd[2048];
    int n = snprintf(cmd, sizeof cmd, "%s %s >" OUT_FILE " 2>" ERR_FILE,
                     FREEDOM_BIN, (args != NULL) ? args : "");
    if (n < 0 || (size_t)n >= sizeof cmd) return -1;
    int rc = system(cmd);
    if (rc == -1) return -1;
    *exit_status = WEXITSTATUS(rc);
    return 0;
}

/* True if path exists and its first bytes are the PDF magic "%PDF". */
static int is_pdf_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return 0;
    char magic[5] = {0};
    size_t got = fread(magic, 1, 4, f);
    fclose(f);
    return got == 4 && memcmp(magic, "%PDF", 4) == 0;
}

/* True if path exists and its first bytes are the 8-byte PNG signature. */
static int is_png_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return 0;
    unsigned char magic[8] = {0};
    size_t got = fread(magic, 1, 8, f);
    fclose(f);
    static const unsigned char png_sig[8] = {0x89,'P','N','G',0x0D,0x0A,0x1A,0x0A};
    return got == 8 && memcmp(magic, png_sig, 8) == 0;
}

static void cleanup_files(void) {
    (void)unlink(OUT_FILE);
    (void)unlink(ERR_FILE);
}

/* Reads a whole file into a malloc'd buffer (caller frees). NULL on any failure. */
static uint8_t *read_file_all(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long sz = ftell(f);
    if (sz < 0 || fseek(f, 0, SEEK_SET) != 0) { fclose(f); return NULL; }
    uint8_t *buf = (uint8_t *)malloc((size_t)sz);
    if (buf == NULL) { fclose(f); return NULL; }
    size_t got = fread(buf, 1, (size_t)sz, f);
    fclose(f);
    if (got != (size_t)sz) { free(buf); return NULL; }
    *out_len = (size_t)sz;
    return buf;
}

/* --- argument handling --- */

static void test_help(void **state) {
    (void)state;
    char out[512];
    int rc;
    assert_int_equal(run_freedom("--help", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "usage"));
}

static void test_version(void **state) {
    (void)state;
    char out[512];
    int rc;
    assert_int_equal(run_freedom("--version", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "Freedom "));
    assert_true(strlen(out) > strlen("Freedom \n"));
}

static void test_no_args(void **state) {
    (void)state;
    char out[512];
    int rc;
    assert_int_equal(run_freedom(NULL, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 2);
}

/* --- local file rendering --- */

static void test_local_html(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><title>Freedom Test</title></head>"
        "<body><p>Hello from the sandbox.</p></body></html>";
    const char *path = "__freedom_test_page.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[1024];
    int rc;
    char arg[256];
    assert_true((size_t)snprintf(arg, sizeof arg, "%s", path) < sizeof arg);
    assert_int_equal(run_freedom(arg, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "Freedom Test"));
    assert_non_null(strstr(out, "Hello from the sandbox."));

    unlink(path);
}

/* A trusted (--js=on) headless load lays the page out before its timers fire, so a
 * timer that measures an element sees the geometry the export paints
 * (spec/js_geom.md) -- the declared 300x80 box, not the old all-zero answer. */
static void test_headless_js_measures_real_geometry(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body>"
        "<div id=\"box\" style=\"width:300px;height:80px;background:#8cf\">box</div>"
        "<p id=\"out\">pending</p>"
        "<script>setTimeout(function(){"
        "var r=document.getElementById('box').getBoundingClientRect();"
        "document.getElementById('out').textContent='measured '+r.width+'x'+r.height;"
        "},50);</script></body></html>";
    const char *path = "__freedom_geom.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[2048];
    int rc;
    assert_int_equal(run_freedom("--js=on --author-css __freedom_geom.html", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "measured 300x80"));
    unlink(path);
}

/* A lazy loader that uses ONLY an IntersectionObserver (no timer) still runs headless:
 * the export hands the trusted page its geometry, the observer reveals what is inside the
 * viewport, and the view is re-pulled so the mutation lands in the output
 * (spec/js_observers.md). A target far below the fold stays unrevealed, like Firefox. */
static void test_headless_intersection_observer_reveals_visible_only(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body style=\"margin:0\">"
        "<div id=\"near\" style=\"height:50px\">hidden-near</div>"
        "<div style=\"height:3000px\">spacer</div>"
        "<div id=\"far\" style=\"height:50px\">hidden-far</div>"
        "<script>var io=new IntersectionObserver(function(es){es.forEach(function(e){"
        "if(e.isIntersecting)e.target.textContent='revealed-'+e.target.id;});});"
        "io.observe(document.getElementById('near'));"
        "io.observe(document.getElementById('far'));</script></body></html>";
    const char *path = "__freedom_io.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[4096];
    int rc;
    assert_int_equal(run_freedom("--js=on --author-css __freedom_io.html", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "revealed-near"));
    assert_null(strstr(out, "revealed-far"));
    assert_non_null(strstr(out, "hidden-far"));
    unlink(path);
}

/* A timer that navigates (plan B4a) is followed headless, like a load-time JS
 * navigation: the second local page is rendered. */
static void test_headless_timer_navigation_followed(void **state) {
    (void)state;
    const char *a = "<html><body><p>first</p><script>"
                    "setTimeout(function(){location.href='__freedom_nav_b.html';},20);"
                    "</script></body></html>";
    const char *b = "<html><body><p>second page reached</p></body></html>";
    FILE *f = fopen("__freedom_nav_a.html", "w");
    assert_non_null(f);
    fputs(a, f);
    fclose(f);
    f = fopen("__freedom_nav_b.html", "w");
    assert_non_null(f);
    fputs(b, f);
    fclose(f);
    char out[2048];
    int rc;
    assert_int_equal(run_freedom("--js=on __freedom_nav_a.html", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "second page reached"));
    unlink("__freedom_nav_a.html");
    unlink("__freedom_nav_b.html");
}

static void test_local_form_renders_inputs(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>Form Page</title></head><body>"
        "<form action=\"https://duckduckgo.com/\" method=\"get\">"
        "<input type=\"search\" name=\"q\" placeholder=\"Search the web\">"
        "<input type=\"hidden\" name=\"ia\" value=\"HIDDENMARKER\">"
        "<input type=\"submit\" value=\"Go\"></form></body></html>";
    const char *path = "__freedom_test_form.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[1024];
    int rc;
    assert_int_equal(run_freedom(path, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "Search the web")); /* the editable field placeholder */
    assert_non_null(strstr(out, "[ Go ]"));          /* the submit button */
    assert_null(strstr(out, "HIDDENMARKER"));         /* hidden value is not shown... */
    assert_null(strstr(out, "[hidden"));              /* ...nor is the hidden control */

    unlink(path);
}

static void test_missing_file(void **state) {
    (void)state;
    char out[512];
    int rc;
    assert_int_equal(run_freedom("__freedom_missing_file.html", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 1);
}

/* --- headless PDF export (--download-pdf, visual-review tooling) --- */

static void test_download_pdf_local(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><title>PDF Page</title></head>"
        "<body><h1>Heading</h1><p>Vector text for review.</p></body></html>";
    const char *path = "__freedom_pdf_page.html";
    const char *pdf = "__freedom_out.pdf";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(pdf);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--download-pdf=%s %s", pdf, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_pdf_file(pdf)); /* a real vector PDF, not a stub */

    unlink(path);
    unlink(pdf);
}

/* --download-pdf with no PATH is a usage error (fail closed: never guess a path). */
static void test_download_pdf_requires_path(void **state) {
    (void)state;
    int rc = -1;
    assert_int_equal(run_freedom_raw("--download-pdf examples/sample.html", &rc), 0);
    assert_int_equal(rc, 2);
}

/* --- headless PNG export (--download-png, visual-review tooling) --- */

static void test_download_png_local(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><title>PNG Page</title></head>"
        "<body><h1>Heading</h1><p>Raster text for review.</p></body></html>";
    const char *path = "__freedom_png_page.html";
    const char *png = "__freedom_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png)); /* a real PNG bitmap, not a stub */

    unlink(path);
    unlink(png);
}

/* Every page shipped in examples/ exports: a painter crash on any of them is reachable by a
 * page (examples/float.html segfaulted run_width_in_float on a float founder outside the box
 * table). */
static void test_examples_all_export_png(void **state) {
    (void)state;
    DIR *d = opendir("examples");
    if (d == NULL) skip();
    const char *png = "__freedom_ex.png";
    size_t n = 0;
    for (struct dirent *de; (de = readdir(d)) != NULL;) {
        size_t l = strlen(de->d_name);
        if (l < 6 || strcmp(de->d_name + l - 5, ".html") != 0) continue;
        char args[512];
        assert_true((size_t)snprintf(args, sizeof args, "--download-png=%s examples/%s", png, de->d_name) < sizeof args);
        (void)unlink(png);
        int rc = -1;
        assert_int_equal(run_freedom_raw(args, &rc), 0);
        if (rc != 0 || !is_png_file(png)) fail_msg("examples/%s: exit %d", de->d_name, rc);
        ++n;
    }
    closedir(d);
    unlink(png);
    assert_true(n > 0);
}

/* Leftmost dark pixel of the first dark row at or below y0, scanning a decoded PNG.
 * Returns -1 when no ink is found. Helper for the <pre> indentation test. */
static int png_leftmost_ink(const img_pixels *px, uint32_t y0, uint32_t y1, uint32_t *row) {
    for (uint32_t y = y0; y < y1 && y < px->height; ++y) {
        const uint32_t *line = (const uint32_t *)(px->data + (size_t)y * px->stride);
        for (uint32_t x = 0; x < px->width; ++x) {
            if ((line[x] & 0xFFu) < 0x60u && (line[x] & 0xFF00u) < 0x6000u) {
                if (row) *row = y;
                return (int)x;
            }
        }
    }
    return -1;
}

/* Renders `html` with author CSS through the PNG export into *px (caller frees). */
static void png_of_html(const char *html, img_pixels *px) {
    const char *path = "__freedom_xf.html", *png = "__freedom_xf.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    memset(px, 0, sizeof *px);
    assert_int_equal(img_decode(buf, n, px), IMG_OK);
    unlink(path);
    unlink(png);
}

/* Pixels whose green channel differs by more than an antialiasing step. */
static size_t png_diff_pixels(const img_pixels *a, const img_pixels *b) {
    assert_int_equal(a->width, b->width);
    assert_int_equal(a->height, b->height);
    size_t n = 0;
    for (uint32_t y = 0; y < a->height; ++y) {
        const uint32_t *la = (const uint32_t *)(a->data + (size_t)y * a->stride);
        const uint32_t *lb = (const uint32_t *)(b->data + (size_t)y * b->stride);
        for (uint32_t x = 0; x < a->width; ++x)
            if (abs((int)((la[x] >> 8) & 0xFFu) - (int)((lb[x] >> 8) & 0xFFu)) > 96) ++n;
    }
    return n;
}

/* A transform moves the box and everything inside it (CSS Transforms 1 section 3): a flip inside a
 * flip is upright. The flow painter gave each box only its own, so the text of every flipped
 * wrapper with a flipped child (the scrollbar-on-top trick) was drawn upside down. */
static void test_nested_flips_paint_upright(void **state) {
    (void)state;
#define XF_PAGE(outer, inner) "<!DOCTYPE html><body style=\"margin:0;font:20px sans-serif\">" \
        "<div style=\"" outer "\"><div style=\"" inner "\">Lpqy upright text 7</div></div></body>"
    img_pixels plain, xf;
    png_of_html(XF_PAGE("", ""), &plain);
    static const char *const flipped[] = {
        XF_PAGE("transform:scaleY(-1)", "transform:scaleY(-1)"),
        XF_PAGE("transform:rotate(180deg)", "transform:rotate(180deg)"),
        XF_PAGE("transform:translateX(300px)", "transform:translateX(-300px)"),
        XF_PAGE("transform:translateX(300px)", "margin-left:-300px;background:#fff"),
    };
    for (size_t i = 0; i < sizeof flipped / sizeof flipped[0]; ++i) {
        png_of_html(flipped[i], &xf);
        size_t d = png_diff_pixels(&plain, &xf);
        if (d > 20) fail_msg("case %zu: %zu pixels differ from the untransformed page", i, d);
        img_pixels_free(&xf);
    }
    img_pixels_free(&plain);
#undef XF_PAGE
}

/* The colour of one pixel's green channel in a PNG render. */
static int green_at(const img_pixels *px, uint32_t x, uint32_t y) {
    assert_true(x < px->width && y < px->height);
    return (int)((((const uint32_t *)(px->data + (size_t)y * px->stride))[x] >> 8) & 0xFFu);
}

/* An element's opacity applies once to all it holds (CSS Color 4 section 3.2), whatever paints it: a
 * box in flow, one with its own stacking context, an absolute one, one group inside another. */
static void test_opacity_applies_once(void **state) {
    (void)state;
#define OP_PAGE(css, inner) "<!DOCTYPE html><style>body{margin:0;background:#fff}div{width:100px;height:60px;background:#000}" \
        ".i{width:40px;height:20px;background:#0f0}</style><div style=\"" css "\">" inner "</div>"
    static const struct { const char *html; int box, inside; } cases[] = {
        { OP_PAGE("opacity:.5", "<div class=i></div>"), 128, 255 },
        { OP_PAGE("opacity:.5;position:relative;z-index:1", "<div class=i></div>"), 128, 255 },
        { OP_PAGE("opacity:.5;position:absolute;left:0;top:0", "<div class=i></div>"), 128, 255 },
        { OP_PAGE("opacity:.5;display:flex", "<div class=i></div>"), 128, 255 },
        { OP_PAGE("opacity:.5", "<div class=i style='background:#000;opacity:.5'></div>"), 128, 128 },
        { OP_PAGE("opacity:.5;background:#fff", "<div class=i style='background:#000;opacity:.5'></div>"), 255, 191 },
    };
#undef OP_PAGE
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        img_pixels px;
        png_of_html(cases[i].html, &px);
        int box = green_at(&px, 80, 45), inside = green_at(&px, 20, 10);
        img_pixels_free(&px);
        if (abs(box - cases[i].box) > 3 || abs(inside - cases[i].inside) > 3)
            fail_msg("case %zu: box %d inside %d, wanted %d %d", i, box, inside, cases[i].box, cases[i].inside);
    }
}

static void dump_layout_of(const char *html, const char *path, char *out, size_t cap);

/* Top of layout row k in a --dump-layout output, or -1. */
static double dumped_row_top(const char *dump, int k) {
    char key[24];
    (void)snprintf(key, sizeof key, "  row[%d] top=", k);
    const char *p = strstr(dump, key);
    return (p != NULL) ? strtod(p + strlen(key), NULL) : -1.0;
}

/* A cell's content sits in its row by vertical-align (CSS 2.1 17.5.3): the UA sheet centres an HTML
 * cell, `valign` and CSS override it, a table's height is shared by its rows, and cells written
 * straight in a display:table share one anonymous row. */
static void test_table_cells_align_vertically(void **state) {
    (void)state;
#define VA_HEAD "<!DOCTYPE html><style>body{margin:0;font:14px/20px sans-serif}td{padding:0}" \
                "table{border-spacing:0}.t{display:table;height:90px}.c{display:table-cell}</style>"
    static const struct { const char *html; int row; double top; } cases[] = {
        { VA_HEAD "<table><tr><td>a</td><td>b<br>b<br>b</td></tr></table>", 0, 20.0 },
        { VA_HEAD "<table><tr><td valign=top>a</td><td>b<br>b<br>b</td></tr></table>", 0, 0.0 },
        { VA_HEAD "<table><tr valign=bottom><td>a</td><td>b<br>b<br>b</td></tr></table>", 0, 40.0 },
        { VA_HEAD "<table><tr valign=bottom><td style='vertical-align:top'>a</td><td>b<br>b<br>b</td></tr></table>", 0, 0.0 },
        { VA_HEAD "<table style='height:90px'><tr><td>a</td></tr><tr><td>b</td></tr></table>", 1, 58.0 },
        { VA_HEAD "<div class=t><div class=c>a</div><div class=c style='vertical-align:middle'>b</div></div>", 0, 0.0 },
        { VA_HEAD "<div class=t><div class=c>a</div><div class=c style='vertical-align:middle'>b</div></div>", 1, 35.0 },
    };
    char out[8192];
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        dump_layout_of(cases[i].html, "__freedom_cell_valign.html", out, sizeof out);
        double top = dumped_row_top(out, cases[i].row);
        if (top < cases[i].top - 1.0 || top > cases[i].top + 1.0)
            fail_msg("case %zu: row at %.1f, wanted %.1f\n%s", i, top, cases[i].top, out);
    }
    /* reCAPTCHA's label: inline-blocks that hold one-cell tables stay on one line, each as wide as
     * its cell, instead of the label dropping under the checkbox and being clipped. */
    dump_layout_of(VA_HEAD "<div style='width:206px;height:74px'><div style='display:inline-block'><div class=t>"
                   "<div class=c style='width:52px'>x</div></div></div><div style='display:inline-block'><div class=t>"
                   "<div class=c style='width:152px'>y</div></div></div></div>", "__freedom_cell_valign.html", out, sizeof out);
    assert_non_null(strstr(out, "row[1] top=0.0"));
    assert_non_null(strstr(out, "x_off=52.0 w=152.0"));
#undef VA_HEAD
}

/* white-space:pre keeps leading spaces: the second line of a <pre> must start
 * further right than the first. The painter advanced the pen for the leading
 * spaces BEFORE opening the line, and open_line reset the pen, so the indent was
 * lost (every code sample on animate.css lost its leading characters). */
static void test_pre_leading_spaces_indent_ink(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body style=\"margin:0;background:#fff\">"
        "<pre style=\"margin:0;color:#000;font:16px monospace\">x\n        y</pre>"
        "</body></html>";
    const char *path = "__freedom_pre_indent.html";
    const char *png = "__freedom_pre_indent.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    uint32_t r1 = 0, r2 = 0;
    int x1 = png_leftmost_ink(&px, 0, px.height, &r1);
    assert_true(x1 >= 0);
    uint32_t y = r1;
    while (y < px.height && png_leftmost_ink(&px, y, y + 1, NULL) >= 0) ++y;
    int x2 = png_leftmost_ink(&px, y, px.height, &r2);
    assert_true(x2 >= 0);
    assert_true(x2 >= x1 + 40); /* 8 monospace columns of indent */
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* An <svg> inside a <button> (UA text-align:center) is an item of the button's anonymous
 * row: the layout already placed it in the shrink-wrapped box, so the painter must not
 * centre it again against the whole page. GitLab's hamburger icon sat at x=500 while its
 * button face stayed at the right edge. */
static void test_download_png_svg_in_button_stays_in_its_box(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><style>.x{padding:0}</style></head>"
        "<body style=\"margin:0;background:#fff\"><button class=\"x\">"
        "<svg width=\"16\" height=\"16\" viewBox=\"0 0 16 16\" fill=\"#000\">"
        "<path d=\"M0 3h16v2H0zM0 7h16v2H0zM0 11h16v2H0z\"/></svg></button></body></html>";
    const char *path = "__freedom_svg_btn.html";
    const char *png = "__freedom_svg_btn.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    int x = png_leftmost_ink(&px, 0, px.height, NULL);
    assert_true(x >= 0);
    assert_true(x < 60);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* overflow:hidden clips at the PADDING box (CSS Overflow 3 2.2): an absolutely positioned overlay
 * with left:0;top:0;width:100% inside a padded `overflow:hidden` section reaches the section's own
 * edge, not just its content box (the GitLab "mask" panels, tanda 61). */
static void test_download_png_overflow_clips_at_padding_box(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;background:#fff}"
        ".s{position:relative;overflow:hidden;padding:60px 50px;background:#fff}"
        ".m{position:absolute;left:0;top:0;width:100%;height:80px;background:#00ff00}"
        ".c{position:relative;z-index:1;height:40px;background:#fff}"
        "</style></head><body><div class=\"s\"><div class=\"m\"></div><div class=\"c\"></div></div>"
        "<div style=\"height:900px\"></div></body></html>";
    const char *path = "__freedom_ovpad.html";
    const char *png = "__freedom_ovpad.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    /* y=10 is inside the 60px top padding: the overlay is visible there, from x=0 to the right edge */
    const uint32_t *line = (const uint32_t *)(px.data + (size_t)10 * px.stride);
    assert_int_equal(line[5] & 0xFFFFFFu, 0x00ff00u);
    assert_int_equal(line[px.width - 5] & 0xFFFFFFu, 0x00ff00u);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* background-clip:content-box|padding-box limits where the background paints (CSS Backgrounds 3 3.7):
 * a padded box with content-box shows NO colour in its padding, padding-box none under its border.
 * (GitLab's "pixel mask" band is exactly this, tanda 61.) */
static void test_download_png_background_clip_content_and_padding_box(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;background:#fff}"
        ".a{padding:50px 0;background:#00ff00;background-clip:content-box}"
        ".b{margin-top:20px;border:10px solid #000;padding:30px 0;background:#ff0000;background-clip:padding-box}"
        ".i{height:40px}</style></head><body>"
        "<div class=\"a\"><div class=\"i\"></div></div><div class=\"b\"><div class=\"i\"></div></div>"
        "<div style=\"height:900px\"></div></body></html>";
    const char *path = "__freedom_bgclip.html";
    const char *png = "__freedom_bgclip.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
#define PIXEL(yy, xx) (((const uint32_t *)(px.data + (size_t)(yy) * px.stride))[xx] & 0xFFFFFFu)
    assert_int_equal(PIXEL(20, 100), 0xffffffu);      /* .a padding: not painted (content-box) */
    assert_int_equal(PIXEL(70, 100), 0x00ff00u);      /* .a content area */
    assert_int_equal(PIXEL(120, 100), 0xffffffu);     /* .a bottom padding */
    /* .b: .a is 140px tall, +20px margin: the 10px border spans y=160..169, then the padding area */
    assert_int_equal(PIXEL(165, 100), 0x000000u);     /* border: padding-box paint stops at its inner edge */
    assert_int_equal(PIXEL(180, 100), 0xff0000u);     /* padding area IS painted for padding-box */
#undef PIXEL
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* A negative-z generated box paints inside its OWN stacking context, just above that
 * context's background -- not under the whole page. `section{clip-path:inset(0)}` forms a
 * context (CSS Masking 1 3), so the red ::before at z-index:-2 shows over the section's navy
 * background (the GitHub hero glow, tanda 53). */
static void test_download_png_negz_paints_above_owner_background(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;background:#000}"
        "section{clip-path:inset(0);background:#000240;position:relative;height:120px}"
        ".h{position:relative;height:100px;margin:10px}"
        ".h:before{content:\"\";position:absolute;top:0;left:0;width:100%;height:100%;"
        "z-index:-2;background:#f00}"
        "</style></head><body><section><div class=\"h\"><p>x</p></div></section>"
        "<div style=\"height:900px\"></div></body></html>";
    const char *path = "__freedom_negz.html";
    const char *png = "__freedom_negz.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fwrite(html, 1, strlen(html), f);
    fclose(f);
    char args[512];
    snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    const uint32_t *line = (const uint32_t *)(px.data + (size_t)90 * px.stride);
    uint32_t c = line[500];
    assert_true(((c >> 16) & 0xFFu) > 0xC0u);   /* red shows over the navy section */
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* Renders `html` with author CSS to a PNG and returns the leftmost bright pixel
 * inside the dark (#333) box that spans x=300, over the middle half of its rows.
 * -1 when no such box or no text. Helper for the nested-box padding test. */
static int render_leftmost_text_in_dark_box(const char *html, int *box_top) {
    const char *path = "__freedom_nest_pad.html";
    const char *png = "__freedom_nest_pad.png";
    FILE *f = fopen(path, "w");
    if (f == NULL) return -1;
    fwrite(html, 1, strlen(html), f);
    fclose(f);
    (void)unlink(png);
    char args[512];
    snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path);
    int rc = -1;
    int out = -1;
    if (run_freedom_raw(args, &rc) == 0 && rc == 0) {
        FILE *pf = fopen(png, "rb");
        static unsigned char buf[1 << 20];
        size_t n = pf ? fread(buf, 1, sizeof buf, pf) : 0;
        if (pf) fclose(pf);
        img_pixels px = {0};
        if (n > 0 && img_decode(buf, n, &px) == IMG_OK && px.width > 600) {
            uint32_t y0 = px.height, y1 = 0;
            for (uint32_t y = 0; y < px.height; ++y) {
                const uint32_t *line = (const uint32_t *)(px.data + (size_t)y * px.stride);
                uint32_t c = line[300];
                if ((c & 0xFFu) < 0x50u && ((c >> 8) & 0xFFu) < 0x50u && ((c >> 16) & 0xFFu) < 0x50u) {
                    if (y < y0) y0 = y;
                    y1 = y;
                }
            }
            if (box_top != NULL) *box_top = (y1 > y0) ? (int)y0 : -1;
            if (y1 > y0) {
                uint32_t span = y1 - y0;
                for (uint32_t y = y0 + span / 4; y <= y1 - span / 4; ++y) {
                    const uint32_t *line = (const uint32_t *)(px.data + (size_t)y * px.stride);
                    for (uint32_t x = 1; x < 598; ++x) {
                        uint32_t c = line[x];
                        if ((c & 0xFFu) > 0xC0u && ((c >> 8) & 0xFFu) > 0xC0u) {
                            if (out < 0 || (int)x < out) out = (int)x;
                            break;
                        }
                    }
                }
            }
            img_pixels_free(&px);
        }
    }
    unlink(path);
    unlink(png);
    return out;
}

/* A padded block nested in a grid item, after a sibling paragraph, keeps its
 * padding: the item path overwrote the rows' x_off (dropping the inset of the
 * boxes opened inside the item), and an item whose runs are NOT all inside one
 * box adopted that box as its own root, so it opened over the paragraph. */
static void test_grid_item_nested_box_keeps_padding(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><style>"
        "body{margin:0;font:16px sans-serif}"
        ".c{display:grid;grid-template-columns:600px 300px}"
        ".b{background:#333;color:#fff;padding:18px;margin-top:20px}"
        "p{margin:0}"
        "</style></head><body><div class=\"c\"><article><p>Hello</p>"
        "<div class=\"b\">box text here</div></article><aside>side</aside></div>"
        "</body></html>";
    int top = -1;
    int x = render_leftmost_text_in_dark_box(html, &top);
    assert_true(x >= 17);   /* the 18px padding, not the box edge */
    assert_true(x <= 24);
    assert_true(top >= 40); /* below the paragraph + its 20px margin, not over it */
}

/* A `width:fit-content; margin:0 auto` grid of fixed tracks is as wide as its tracks
 * (CSS Sizing 3 max-content of a grid = the sum of its track sizes) and is centred.
 * The shrink measurement saw only the widest text line (a 291px box clipped to a
 * quarter of its own tabs) and the auto margins did not centre an intrinsic width. */
static void test_fit_content_grid_is_track_wide_and_centered(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><style>"
        "body{margin:0;background:#fff}"
        ".g{display:grid;grid-template-columns:repeat(4,100px);width:fit-content;"
        "margin:0 auto;overflow:clip}"
        ".c{height:30px;background:#000}"
        "</style></head><body><div class=\"g\"><div class=\"c\"></div><div class=\"c\"></div>"
        "<div class=\"c\"></div><div class=\"c\"></div></div></body></html>";
    const char *path = "__freedom_fitgrid.html";
    const char *png = "__freedom_fitgrid.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fwrite(html, 1, strlen(html), f);
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    const uint32_t *line = (const uint32_t *)(px.data + (size_t)15 * px.stride);
    int first = -1, last = -1;
    for (uint32_t x = 0; x < px.width; ++x) {
        if ((line[x] & 0xFFu) < 0x40u) { if (first < 0) first = (int)x; last = (int)x; }
    }
    /* 4 x 100px centred in a 1000px page: [300, 700). */
    assert_true(first >= 298 && first <= 302);
    assert_true(last >= 697 && last <= 701);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* CSS 2.1 10.8.1: the space a `line-height` adds beyond the glyphs (the leading) is
 * split in two, half above and half below, so text sits in the MIDDLE of its line
 * box. Freedom kept the baseline at the line top and left all the leading below, so
 * every page with `line-height:1.5` painted its text half a leading too high. */
static void test_line_height_leading_is_split_above_and_below(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body style=\"margin:0;background:#fff;font:20px sans-serif\">"
        "<p style=\"margin:0;line-height:100px;color:#000\">HHHH</p></body></html>";
    const char *path = "__freedom_leading.html";
    const char *png = "__freedom_leading.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fwrite(html, 1, strlen(html), f);
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
                < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    FILE *pf = fopen(png, "rb");
    assert_non_null(pf);
    static unsigned char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf, pf);
    fclose(pf);
    img_pixels px = {0};
    assert_int_equal(img_decode(buf, n, &px), IMG_OK);
    int top = -1, bot = -1;
    for (uint32_t y = 0; y < px.height; ++y) {
        const uint32_t *line = (const uint32_t *)(px.data + (size_t)y * px.stride);
        for (uint32_t x = 0; x < 200; ++x)
            if ((line[x] & 0xFFu) < 0x80u) { if (top < 0) top = (int)y; bot = (int)y; break; }
    }
    /* A 100px line box: the glyphs' vertical middle sits near its middle (y=50). */
    assert_true(top >= 0);
    int mid = (top + bot) / 2;
    assert_true(mid >= 40 && mid <= 60);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* Renders `html` with author CSS to a PNG and decodes it into `out` (caller frees
 * with img_pixels_free). Returns 0 on success. */
static int render_html_pixels(const char *html, img_pixels *out) {
    const char *path = "__freedom_render_px.html";
    const char *png = "__freedom_render_px.png";
    FILE *f = fopen(path, "w");
    if (f == NULL) return -1;
    fwrite(html, 1, strlen(html), f);
    fclose(f);
    (void)unlink(png);
    char args[512];
    snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path);
    int rc = -1;
    int ok = -1;
    if (run_freedom_raw(args, &rc) == 0 && rc == 0) {
        FILE *pf = fopen(png, "rb");
        static unsigned char buf[1 << 21];
        size_t n = pf ? fread(buf, 1, sizeof buf, pf) : 0;
        if (pf) fclose(pf);
        *out = (img_pixels){0};
        if (n > 0 && img_decode(buf, n, out) == IMG_OK) ok = 0;
    }
    unlink(path);
    unlink(png);
    return ok;
}

/* Number of pixels in row y whose 0xRRGGBB satisfies the test colour (exact match on
 * the three channels), ignoring alpha. */
static int count_color_in_row(const img_pixels *px, uint32_t y, uint32_t rgb) {
    if (y >= px->height) return 0;
    const uint32_t *line = (const uint32_t *)(px->data + (size_t)y * px->stride);
    int n = 0;
    for (uint32_t x = 0; x < px->width; ++x)
        if ((line[x] & 0xFFFFFFu) == rgb) ++n;
    return n;
}

/* Horizontal padding, border and margin apply to an INLINE element (CSS 2.1 10.3.1):
 * `display:inline` boxes were never registered, so a link with `padding:0 30px`
 * painted glued to its neighbours. The ink of "A" and "C" must end up further apart
 * than the three glyphs alone span. */
static void test_inline_horizontal_padding_spaces_neighbours(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body style=\"margin:0;background:#fff;font:20px sans-serif;"
        "color:#000\"><p style=\"margin:0\">A<a style=\"padding:0 30px;color:#000;"
        "text-decoration:none\">B</a>C</p></body></html>";
    img_pixels px;
    assert_int_equal(render_html_pixels(html, &px), 0);
    int first = -1, last = -1;
    for (uint32_t y = 0; y < px.height && y < 60; ++y) {
        const uint32_t *line = (const uint32_t *)(px.data + (size_t)y * px.stride);
        for (uint32_t x = 0; x < px.width; ++x)
            if ((line[x] & 0xFFu) < 0x80u) {
                if (first < 0 || (int)x < first) first = (int)x;
                if ((int)x > last) last = (int)x;
            }
    }
    img_pixels_free(&px);
    assert_true(first >= 0);
    assert_true(last - first >= 85);    /* 3 glyphs (~40px) + 2 x 30px padding */
}

/* A decorated inline element paints its background, border and padding around its
 * own text: `padding:4px 20px` on a blue span covers more than the glyph. */
static void test_inline_box_paints_padding_around_text(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><body style=\"margin:0;background:#fff;font:20px sans-serif\">"
        "<p style=\"margin:0;color:#000\">x <span style=\"background:#0000ff;color:#fff;"
        "padding:4px 20px\">I</span> y</p></body></html>";
    img_pixels px;
    assert_int_equal(render_html_pixels(html, &px), 0);
    int widest = 0;
    for (uint32_t y = 0; y < px.height && y < 60; ++y) {
        int c = count_color_in_row(&px, y, 0x0000FFu);
        if (c > widest) widest = c;
    }
    img_pixels_free(&px);
    assert_true(widest >= 40);   /* 2 x 20px padding around a narrow glyph */
    assert_true(widest <= 80);   /* the span's box, not a full-width band */
}

/* --download-png --images decodes the page's local images through the confined worker
 * and paints the real bitmap instead of the "image (allowed)" placeholder. Exercises
 * the headless image pipeline end-to-end (render_doc_images -> load_images -> local
 * disk read -> worker decode -> Cairo surface -> free_images); under `make asan` the
 * asan-instrumented freedom subprocess turns any leak/UAF in that path into a failure
 * here. The declared 120x80 clears the tracking-pixel gate so the image is ALLOWed and
 * actually decoded; the visual-review PNG confirms the pixels (see CLAUDE.md). */
static void test_download_png_images_local(void **state) {
    (void)state;
    /* A known-good 120x80 RGB PNG fixture that decodes in the worker (a 1x1 does not:
     * it would be blocked as a tracking pixel before the decode is even reached). */
    static const unsigned char pic[] = {
        0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,
        0x00,0x00,0x00,0x78,0x00,0x00,0x00,0x50,0x08,0x02,0x00,0x00,0x00,0x5d,0xf9,0x26,
        0xde,0x00,0x00,0x00,0xfb,0x49,0x44,0x41,0x54,0x78,0x9c,0xed,0xdd,0xb1,0x0d,0xc2,
        0x30,0x14,0x40,0x41,0x82,0x98,0x03,0xd6,0x60,0xb4,0x30,0x01,0xab,0x65,0x0d,0x36,
        0xa1,0xa5,0x21,0x09,0x42,0xbc,0x48,0xe4,0xae,0x75,0x63,0x3d,0x7d,0xd9,0x4a,0xe3,
        0x0c,0xe7,0x71,0x3a,0xf0,0x7b,0xc7,0xad,0x37,0xb0,0x17,0x42,0x47,0x84,0x8e,0x08,
        0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,0x8e,
        0x08,0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0xa7,0xf9,0xe5,
        0xc7,0xfd,0xda,0xec,0xe3,0x3f,0x5c,0x6e,0x6f,0x3f,0xb3,0x4d,0x74,0x44,0xe8,0x88,
        0xd0,0x91,0x85,0x33,0xfa,0xd5,0xcc,0x01,0xb4,0x67,0x2b,0xaf,0x31,0x13,0x1d,0x11,
        0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,0x8e,0x08,0x1d,
        0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,0x8e,0x08,
        0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,0x8e,
        0x08,0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,
        0x8e,0x08,0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,
        0x84,0x8e,0x08,0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,
        0x47,0x84,0x8e,0x08,0x1d,0x11,0x3a,0x22,0x74,0x44,0xe8,0xc8,0x07,0x8f,0x57,0x79,
        0x6c,0xf0,0x1b,0x26,0x3a,0x22,0x74,0x44,0xe8,0xc8,0xe0,0xf7,0x20,0x0d,0x13,0x1d,
        0x11,0x3a,0x22,0x74,0x44,0xe8,0x88,0xd0,0x11,0xa1,0x23,0x42,0x47,0x84,0x8e,0x3c,
        0x01,0x99,0x9b,0x0b,0x01,0x03,0x3e,0x2c,0x36,0x00,0x00,0x00,0x00,0x49,0x45,0x4e,
        0x44,0xae,0x42,0x60,0x82,
    };
    const char *img = "__freedom_test_pic.png";
    const char *html_path = "__freedom_img_page.html";
    const char *png = "__freedom_img_out.png";

    FILE *fi = fopen(img, "wb");
    assert_non_null(fi);
    assert_int_equal(fwrite(pic, 1, sizeof pic, fi), sizeof pic);
    fclose(fi);

    const char *html =
        "<html><head><title>Img Page</title></head><body>"
        "<h1>Heading</h1>"
        "<img src=\"__freedom_test_pic.png\" alt=\"fixture\" width=\"120\" height=\"80\">"
        "</body></html>";
    FILE *fh = fopen(html_path, "w");
    assert_non_null(fh);
    assert_int_equal(fwrite(html, 1, strlen(html), fh), strlen(html));
    fclose(fh);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--images --download-png=%s %s",
                 png, html_path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png)); /* real bitmap, image decoded (not a placeholder-only render) */

    unlink(img);
    unlink(html_path);
    unlink(png);
}

/* --download-png with no PATH is a usage error (fail closed: never guess a path). */
static void test_download_png_requires_path(void **state) {
    (void)state;
    int rc = -1;
    assert_int_equal(run_freedom_raw("--download-png examples/sample.html", &rc), 0);
    assert_int_equal(rc, 2);
}

/* Regression for the M1.1-adjacent paint-order fix in write_doc_png/paint_structured
 * (gui/browser_ui.c, paint_positioned_one): CSS 2.1 Appendix E puts a negative
 * z-index stacking context in a paint-order layer that precedes in-flow content,
 * so it must paint BEHIND, not on top of, an overlapping in-flow box. Before the
 * fix, Stage 2's two passes both ran after the in-flow paint, so #front (in-flow,
 * blue, no explicit position) never covered #behind (position:absolute; z-index:-1;
 * red) even though #behind is meant to sit underneath it -- the sampled pixel came
 * back pure red. Decodes the exported PNG (via image_decode, the project's own PNG
 * decoder) and asserts the overlap pixel is blue, not red. */
static void test_download_png_negative_zindex_paints_behind_inflow(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        "#behind{position:absolute;top:0;left:0;background:#ff0000;z-index:-1;}"
        "#front{background:#0000ff;}"
        "</style></head><body>"
        "<div id=\"behind\">X</div><div id=\"front\">Y</div>"
        "</body></html>";
    const char *path = "__freedom_negz_page.html";
    const char *png = "__freedom_negz_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* (200, 16): well inside both boxes' shared row, far from either single-glyph
     * label so font rendering differences can't flip the sampled colour. */
    assert_true(px.width > 500 && px.height > 12);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[16 * (px.stride / 4) + 200];
    uint8_t a = (uint8_t)(pixel >> 24), r = (uint8_t)(pixel >> 16),
            g = (uint8_t)(pixel >> 8),  b = (uint8_t)pixel;
    (void)a; (void)g;
    assert_true(b > 200);  /* the in-flow blue box, painted last, wins the pixel */
    assert_true(r < 50);   /* not the red negative-z box underneath */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* A non-invertible transform (`scaleX(0)`, the empty state of every progress bar)
 * means the element is not rendered (CSS Transforms 1 section 6) -- and nothing
 * else changes. Handing that matrix to Cairo puts the context into a sticky
 * error state and silently dropped every later paint: ipinfo.io lost all its
 * text. A blue box painted AFTER the degenerate one must still reach the PNG. */
/* An overflow:hidden table cell clips its rows to ITS padding box: the deferred row pass
 * handed the clip (left, top) as (top, left), so on any page with a body margin the clip
 * slid 8px left and 8px down -- Hacker News' rank numbers vanished and every title lost
 * its top (`.title{overflow:hidden}`). The glyphs' top rows must paint. */
static void test_download_png_overflow_cell_clip_not_shifted(void **state) {
    (void)state;
    /* The Hacker News story row: rank cell, vote cell with a sized block, title cell, all
     * in a nested table inside the 85% page table. */
    const char *html =
        "<!DOCTYPE html><html><head><style>body{background:#fff}"
        ".title{color:#000;font-size:20px;overflow:hidden}"
        ".votearrow{width:10px;height:10px;margin:3px 2px 6px;background:#999}</style></head><body>"
        "<table border=\"0\" cellpadding=\"0\" cellspacing=\"0\" width=\"85%\" bgcolor=\"#f6f6ef\">"
        "<tr><td><table border=\"0\" cellpadding=\"0\" cellspacing=\"0\">"
        "<tr><td align=\"right\" valign=\"top\" class=\"title\"><span>1.</span></td>"
        "<td valign=\"top\"><center><a href=\"x\"><div class=\"votearrow\"></div></a></center></td>"
        "<td class=\"title\"><a href=\"y\">MMMM</a></td></tr>"
        "<tr><td colspan=\"2\"></td><td>sub</td></tr>"
        "</table></td></tr></table></body></html>";
    const char *path = "__freedom_ovcell_page.html";
    const char *png = "__freedom_ovcell_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);
    assert_true(px.width > 100 && px.height >= 32);
    /* The title link's last glyph ends at x ~112; the shifted clip cut it at ~106. */
    int right = -1;
    for (int y = 8; y < 30; ++y)
        for (int x = 0; x < 300 && x < (int)px.width; ++x) {
            uint32_t p = ((const uint32_t *)(const void *)px.data)[y * (px.stride / 4) + x];
            uint8_t r = (uint8_t)(p >> 16), b = (uint8_t)p;
            if (r < 120 && b > 150 && x > right) right = x;
        }
    assert_true(right >= 110);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

static void test_download_png_degenerate_transform_paints_rest(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0;background:#fff}"
        ".bar{position:relative;height:10px;background:#f00;transform:scaleX(0)}"
        ".bar2{height:10px;background:#f00;opacity:.5;transform:scale(0,1)}"
        "#after{height:40px;background:#0000ff}"
        "</style></head><body><div class=\"bar\"></div><div class=\"bar2\"></div>"
        "<svg width=\"10\" height=\"0.5\" style=\"display:block\"><rect width=\"5\" height=\"5\" "
        "fill=\"#f00\" transform=\"scale(0)\"/></svg>"
        "<div id=\"after\"></div></body></html>";
    const char *path = "__freedom_degen_page.html";
    const char *png = "__freedom_degen_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);
    assert_true(px.width > 500 && px.height > 40);
    /* y=35: inside #after (20..60), x=300. */
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[35 * (px.stride / 4) + 300];
    uint8_t r = (uint8_t)(pixel >> 16), b = (uint8_t)pixel;
    assert_true(b > 200);
    assert_true(r < 50);
    /* y=5: the scaled-to-nothing bar paints nothing (white page shows). */
    pixel = ((const uint32_t *)(const void *)px.data)[5 * (px.stride / 4) + 300];
    assert_true((uint8_t)(pixel >> 8) > 200);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* An absolutely positioned box with overflow:hidden clips its OWN content (CSS
 * Overflow 3 2.2). The visually-hidden idiom (`.sr-only{position:absolute;width:1px;
 * height:1px;overflow:hidden}`, on nearly every modern site) painted its whole label
 * over the page -- lobste.rs' "Lobsters" over its logo. A dark label is placed in a
 * 1x1 hidden box on a white page: no ink may reach the area it would cover. */
static void test_download_png_positioned_overflow_clips_own_content(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0;background:#fff;color:#000}"
        ".sr{position:absolute;top:0;left:0;width:1px;height:1px;overflow:hidden;"
        "white-space:nowrap;font-size:32px}"
        "</style></head><body><span class=\"sr\">WWWWWWWWWWWW</span>"
        "<div style=\"height:200px\"></div></body></html>";
    const char *path = "__freedom_srclip_page.html";
    const char *png = "__freedom_srclip_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);
    assert_true(px.width > 300 && px.height > 40);
    int dark = 0;
    for (int y = 2; y < 40; ++y)
        for (int x = 4; x < 300; ++x) {
            uint32_t pix = ((const uint32_t *)(const void *)px.data)[y * (px.stride / 4) + x];
            if (((pix >> 16) & 0xff) < 128) ++dark;
        }
    assert_int_equal(dark, 0);
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
}

/* Regression for M1.1 increment 3 (real group opacity): a positioned box with
 * opacity:0.5 must be composited as ONE unit (decoration + content blended
 * together, then the whole result faded) via an offscreen Cairo group
 * (cairo_push_group/pop_group_to_source/paint_with_alpha in paint_positioned_one,
 * gui/browser_ui.c), not each piece faded independently. Over a plain white page,
 * a solid #0000ff box at opacity 0.5 must sample as the exact alpha blend
 * (127,127,255) -- not full-strength blue (opacity ignored, a plumbing bug) and
 * not some other blend (double-composited or wrong alpha). */
static void test_download_png_group_opacity_blends_with_background(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        /* Explicit width: `width:auto` on an out-of-flow box shrink-wraps to its
         * content (CSS 2.2 §10.3.7), so the sample point below would fall outside
         * the box. This test is about the opacity BLEND, not about auto-sizing. */
        "#box{position:absolute;top:0;left:0;width:800px;background:#0000ff;opacity:0.5;}"
        "</style></head><body>"
        "<div id=\"box\">X</div>"
        "<p>filler text to give the page a nonzero height for the export</p>"
        "</body></html>";
    const char *path = "__freedom_opacity_page.html";
    const char *png = "__freedom_opacity_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* (200, 12): inside the box's row, far from the single-glyph "X" label. */
    assert_true(px.width > 500 && px.height > 12);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[12 * (px.stride / 4) + 200];
    uint8_t r = (uint8_t)(pixel >> 16), g = (uint8_t)(pixel >> 8), b = (uint8_t)pixel;
    /* 0.5*(0,0,255) + 0.5*(255,255,255 white page) = (127.5,127.5,255). Allow +-2
     * for rounding, not full-strength blue (opacity ignored) or anything darker
     * (double-blended / wrong alpha). */
    assert_true(r >= 125 && r <= 130);
    assert_true(g >= 125 && g <= 130);
    assert_true(b >= 253);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* An out-of-flow box with `width: auto` SHRINK-WRAPS to its content (CSS 2.2
 * §10.3.7) instead of filling its containing block, and a `position:relative`
 * wrapper that holds only out-of-flow children still generates its own box (so it
 * paints and acts as their containing block).
 *
 * Both used to be wrong together: the wrapper registered no box at all (its only
 * children were out of flow, so nothing in the flow referenced it), which left the
 * absolutes resolving against a degenerate 0x0 containing block; and auto width fell
 * back to the FULL content width, so a right-anchored badge was placed at
 * cb_right - full_width, i.e. far off the left edge of the page. Verified against
 * Firefox: the badge sits at the wrapper's right edge, and the area to its left is
 * the wrapper's own background. */
static void test_download_png_absolute_shrinks_and_anchors_right(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        "#rel{position:relative;height:80px;background:#00ff00;}"
        "#badge{position:absolute;top:10px;right:0;background:#0000ff;}"
        "</style></head><body>"
        "<div id=\"rel\"><div id=\"badge\">B</div></div>"
        "<p>filler text to give the page a nonzero height for the export</p>"
        "</body></html>";
    const char *path = "__freedom_abs_shrink_page.html";
    const char *png = "__freedom_abs_shrink_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(px.width > 600 && px.height > 60);
    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;

    /* Scan the whole wrapper for the badge rather than hardcoding pixels (the export
     * adds a page margin and the badge is only as wide as one glyph). Record the
     * horizontal extent of the blue badge and confirm the wrapper's green paints. */
    size_t blue_min = px.width, blue_max = 0, green_seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r <= 8 && g <= 8 && b >= 200) {          /* badge blue */
                if (x < blue_min) blue_min = x;
                if (x > blue_max) blue_max = x;
            } else if (r <= 8 && g >= 200 && b <= 8) {   /* wrapper green */
                ++green_seen;
            }
        }
    }
    /* The wrapper generated its own box and painted: a wrapper holding only
     * out-of-flow children used to register no box at all and stayed blank. */
    assert_true(green_seen > 1000);
    /* The badge painted somewhere. */
    assert_true(blue_max >= blue_min);
    /* SHRINK-WRAPPED: one glyph plus padding, nowhere near the full page width.
     * Auto width used to fall back to the whole content width. */
    assert_true((blue_max - blue_min) < px.width / 5);
    /* RIGHT-ANCHORED: sits in the right fifth of the page. With the old full-width
     * fallback, x = cb_right - full_width put it off the LEFT edge instead. */
    assert_true(blue_min > (px.width * 4) / 5);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Renders `html` to a PNG and returns the horizontal extent of its dark ink, or
 * -1. The ink extent is the direct measure of "how wide did this line come out",
 * which is what a whitespace bug moves. */
static double ink_width(const char *html) {
    const char *path = "__freedom_ws_page.html";
    const char *png = "__freedom_ws_out.png";
    FILE *f = fopen(path, "w");
    if (f == NULL) return -1.0;
    if (fwrite(html, 1, strlen(html), f) != strlen(html)) { fclose(f); return -1.0; }
    fclose(f);
    (void)unlink(png);

    char args[512];
    if ((size_t)snprintf(args, sizeof args, "--author-css --download-png=%s %s", png, path)
        >= sizeof args) { unlink(path); return -1.0; }
    int rc = -1;
    if (run_freedom_raw(args, &rc) != 0 || rc != 0) { unlink(path); return -1.0; }

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    if (bytes == NULL) { unlink(path); unlink(png); return -1.0; }
    img_pixels px;
    int ok = (img_decode(bytes, len, &px) == IMG_OK);
    free(bytes);
    if (!ok) { unlink(path); unlink(png); return -1.0; }

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t min_x = px.width, max_x = 0;
    int any = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r < 128 && g < 128 && b < 128) {   /* glyph ink on the white page */
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                any = 1;
            }
        }
    }
    img_pixels_free(&px);
    unlink(path);
    unlink(png);
    if (!any) return -1.0;
    return (double)(max_x - min_x);
}

/* An absolute font-size must land at exactly that many pixels, which means a 32px
 * declaration measures twice as wide as a 16px one on the same glyphs. */
static void test_absolute_font_size_lands_exact(void **state) {
    (void)state;
    const char *small =
        "<html><head><style>body{margin:0;padding:0}p{font-size:16px}</style></head>"
        "<body><p>Hamburgefonstiv</p></body></html>";
    const char *big =
        "<html><head><style>body{margin:0;padding:0}p{font-size:32px}</style></head>"
        "<body><p>Hamburgefonstiv</p></body></html>";
    double w_small = ink_width(small);
    double w_big = ink_width(big);
    assert_true(w_small > 0.0 && w_big > 0.0);
    double ratio = w_big / w_small;
    assert_true(ratio > 1.9 && ratio < 2.1);
}

/* An <h1> with an author font-size takes THAT size, not the size multiplied by the
 * user-agent heading scale (the doubled-heading bug). h1{font-size:16px} must
 * measure like a 16px paragraph, not like a 32px one. */
static void test_author_font_size_on_heading_replaces_ua_scale(void **state) {
    (void)state;
    const char *heading =
        "<html><head><style>body{margin:0;padding:0}h1{font-size:16px}"
        "</style></head><body><h1>Hamburgefonstiv</h1></body></html>";
    /* Bold, because a heading IS bold in the user-agent sheet -- this test is about
     * size only. */
    const char *para =
        "<html><head><style>body{margin:0;padding:0}p{font-size:16px;font-weight:bold}"
        "</style></head><body><p>Hamburgefonstiv</p></body></html>";
    double w_h = ink_width(heading);
    double w_p = ink_width(para);
    assert_true(w_h > 0.0 && w_p > 0.0);
    assert_true(w_h < w_p + 3.0 && w_h > w_p - 3.0);
}

/* CSS `color` INHERITS: the user-agent sheet gives a heading no colour of its own,
 * so a document that sets none must paint its headings in the same ink as its body.
 * The theme used to hand headings a navy accent, which made every unstyled page
 * two-coloured where Firefox paints one. spec/box_style.md "Metricas UA del tema". */
static void test_heading_colour_matches_body_text(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0}</style></head>"
        "<body><h1>Heading</h1><p>Paragraph</p></body></html>";
    const char *path = "__freedom_hcol_page.html";
    const char *png = "__freedom_hcol_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* Every dark pixel on the page must be neutral ink: no blue-dominant glyph.
     * A navy heading shows up as b - r well above zero. */
    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    int blue_ink = 0, dark_seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            int r = (int)(uint8_t)(p >> 16), g = (int)(uint8_t)(p >> 8), b = (int)(uint8_t)p;
            if (r < 120 && g < 120 && b < 160) {
                ++dark_seen;
                /* The old theme heading was (15,20,51): b - r = 36. Body ink is
                 * neutral grey, where b - r is 0. */
                if (b - r > 20) ++blue_ink;
            }
        }
    }
    img_pixels_free(&px);
    assert_true(dark_seen > 100);      /* the page did paint text */
    assert_int_equal(blue_ink, 0);     /* none of it tinted */

    unlink(path);
    unlink(png);
}

/* A heading is bold in the user-agent sheet, but the author can turn that OFF.
 * block_style forced bold for every RD_HEADING and only OR-ed the author value in,
 * so `h1{font-weight:normal}` was unrepresentable. */
static void test_author_can_unbold_a_heading(void **state) {
    (void)state;
    const char *bold =
        "<html><head><style>body{margin:0;padding:0}h1{font-size:16px}</style></head>"
        "<body><h1>Hamburgefonstiv</h1></body></html>";
    const char *normal =
        "<html><head><style>body{margin:0;padding:0}h1{font-size:16px;font-weight:normal}"
        "</style></head><body><h1>Hamburgefonstiv</h1></body></html>";
    double w_bold = ink_width(bold);
    double w_normal = ink_width(normal);
    assert_true(w_bold > 0.0 && w_normal > 0.0);
    /* Bold text is wider than the same glyphs at the same size. */
    assert_true(w_bold > w_normal + 2.0);
}

/* CSS 2.2 section 9.7: position:absolute|fixed computes display to block, so an
 * absolutely positioned <span> is a block box and gets a box entry -- without one
 * there is nothing for the positioned pass to place and right/bottom did nothing.
 * spec/page_view.md "position:absolute|fixed y float vuelven al elemento de bloque". */
static void test_absolute_span_honours_right_bottom(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0}"
        ".wrap{position:relative;height:200px;background:#eeeeff}"
        ".tag{position:absolute;right:10px;bottom:10px;background:#00ff00;padding:4px}"
        "</style></head><body>"
        "<div class=\"wrap\"><span class=\"tag\">corner</span></div>"
        "</body></html>";
    const char *path = "__freedom_absspan_page.html";
    const char *png = "__freedom_absspan_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t gx_min = px.width, gx_max = 0, gy_min = px.height, gy_max = 0;
    int seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r <= 8 && g >= 200 && b <= 8) {
                if (x < gx_min) gx_min = x;
                if (x > gx_max) gx_max = x;
                if (y < gy_min) gy_min = y;
                if (y > gy_max) gy_max = y;
                seen = 1;
            }
        }
    }
    /* px must stay LIVE for these: img_pixels_free zeroes the struct, so reading
     * px.width afterwards compares against 0 and every bound trivially fails. */
    assert_true(seen);
    /* Shrink-wrapped, not full width. */
    assert_true((gx_max - gx_min) < px.width / 3);
    /* Anchored to the RIGHT edge of the wrapper, not the left origin. */
    assert_true(gx_min > (px.width * 2) / 3);
    /* Anchored to the BOTTOM of the 200px wrapper, not its top. */
    assert_true(gy_min > 100);
    assert_true(gy_max > gy_min);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Nested flex/grid containers lay out as ONE container, not two stacked rows.
 * A `header{display:flex}` holding a flex `<nav><ul>` is the navbar of nearly every
 * modern site; grouping runs by the INNERMOST container split it in half and stacked
 * the halves, with the inner items' boxes drawn at the wrong size.
 * spec/page_view.md "Contenedores flex/grid ANIDADOS". */
static void test_download_png_nested_flex_lays_out_on_one_row(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0}"
        "header{display:flex;justify-content:space-between;padding:10px;background:#eeeeee}"
        "nav ul{display:flex;gap:10px;list-style:none;margin:0;padding:0}"
        ".logo{background:#00ff00}"
        "li{background:#0000ff;color:#ffffff}"
        "</style></head><body>"
        "<header><div class=\"logo\">LOGO</div>"
        "<nav><ul><li>One</li><li>Two</li></ul></nav></header>"
        "</body></html>";
    const char *path = "__freedom_nestflex_page.html";
    const char *png = "__freedom_nestflex_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    /* Vertical extent of the green logo and of the blue nav items. */
    size_t gy_min = px.height, gy_max = 0, by_min = px.height, by_max = 0;
    size_t bx_min = px.width, bx_max = 0, gx_max = 0;
    int g_seen = 0, b_seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), gg = (uint8_t)(p >> 8), bb = (uint8_t)p;
            if (r <= 8 && gg >= 200 && bb <= 8) {
                if (y < gy_min) gy_min = y;
                if (y > gy_max) gy_max = y;
                if (x > gx_max) gx_max = x;
                g_seen = 1;
            } else if (r <= 8 && gg <= 8 && bb >= 200) {
                if (y < by_min) by_min = y;
                if (y > by_max) by_max = y;
                if (x < bx_min) bx_min = x;
                if (x > bx_max) bx_max = x;
                b_seen = 1;
            }
        }
    }
    assert_true(g_seen);
    assert_true(b_seen);
    /* SAME ROW: the nav items overlap the logo vertically. Stacked rows (the bug)
     * put the blue strictly below the green with no overlap at all. */
    assert_true(by_min <= gy_max);
    assert_true(gy_min <= by_max);
    /* The nav sits to the RIGHT of the logo (space-between), not under it. */
    assert_true(bx_min > gx_max);
    /* Both nav items are on that row and shrink-wrapped, not one full-width bar. */
    assert_true((bx_max - bx_min) < px.width / 2);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* display:inline-block flows INSIDE the line it sits in (a badge, a pill, a chip in
 * the middle of a sentence). Registering a box used to open a BLOCK box, which
 * flushed the line: the sentence broke into three, with the badge alone on a
 * full-width row. spec/page_view.md "Cajas de nivel inline". */
static void test_download_png_inline_block_flows_in_line(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;font-size:16px}"
        ".badge{display:inline-block;background:#0000ff;color:#ffffff;padding:2px 8px}"
        "</style></head><body>"
        "<p>Before <span class=\"badge\">TAG</span> after</p>"
        "</body></html>";
    const char *path = "__freedom_iblkflow_page.html";
    const char *png = "__freedom_iblkflow_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t bx_min = px.width, bx_max = 0, by_min = px.height, by_max = 0;
    size_t ink_min = px.width, ink_max = 0;
    int b_seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r <= 8 && g <= 8 && b >= 200) {          /* the badge's blue box */
                if (x < bx_min) bx_min = x;
                if (x > bx_max) bx_max = x;
                if (y < by_min) by_min = y;
                if (y > by_max) by_max = y;
                b_seen = 1;
            } else if (r < 128 && g < 128 && b < 128) {  /* black body text */
                if (x < ink_min) ink_min = x;
                if (x > ink_max) ink_max = x;
            }
        }
    }
    assert_true(b_seen);
    /* ONE line: the whole page is about as tall as a single line box. Three stacked
     * rows (the bug) made it several times taller. */
    assert_true(px.height < 60);
    /* The badge shrink-wraps to "TAG" plus its padding -- nowhere near full width. */
    assert_true((bx_max - bx_min) < px.width / 3);
    /* Text sits on BOTH sides of it: "Before" starts left of the badge and "after"
     * ends right of it, which is only possible if all three share the line. */
    assert_true(ink_min < bx_min);
    assert_true(ink_max > bx_max);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* CSS whitespace collapsing does NOT invent a space where the source had none.
 * The word flow used to insert one before every non-line-opening word, so
 * `<strong>bold</strong>,` painted as `bold ,` -- a comma detached from its word
 * on every page that uses inline emphasis, links or <code>.
 * spec/page_view.md "Colapso de espacio en el borde entre runs". */
static void test_inline_run_boundary_does_not_invent_space(void **state) {
    (void)state;
    const char *tight =
        "<html><head><style>body{margin:0;padding:0;font-size:16px}</style></head>"
        "<body><p><strong>bold</strong>,<em>italic</em>,<code>code</code></p></body></html>";
    const char *spaced =
        "<html><head><style>body{margin:0;padding:0;font-size:16px}</style></head>"
        "<body><p><strong>bold</strong> , <em>italic</em> , <code>code</code></p></body></html>";

    double w_tight = ink_width(tight);
    double w_spaced = ink_width(spaced);
    assert_true(w_tight > 0.0);
    assert_true(w_spaced > 0.0);

    /* The source with explicit spaces must come out WIDER: four separator spaces
     * against none. With the bug both rows measured identically. */
    assert_true(w_spaced > w_tight + 4.0);
}

/* The collapse still happens: a run of several spaces between two runs paints ONE
 * space, so it must measure the same as a single space. */
static void test_inline_run_boundary_collapses_runs_of_space(void **state) {
    (void)state;
    const char *one =
        "<html><head><style>body{margin:0;padding:0;font-size:16px}</style></head>"
        "<body><p><strong>bold</strong> <em>italic</em></p></body></html>";
    const char *many =
        "<html><head><style>body{margin:0;padding:0;font-size:16px}</style></head>"
        "<body><p><strong>bold</strong>     <em>italic</em></p></body></html>";

    double w_one = ink_width(one);
    double w_many = ink_width(many);
    assert_true(w_one > 0.0);
    assert_true(w_many > 0.0);
    assert_true(w_many < w_one + 1.0 && w_many > w_one - 1.0);
}

/* Consecutive atomic inlines share one line (CSS 2.1 §9.2.2, spec/box_engine.md
 * tanda 42): three adjacent inline SVGs used to take one row each because the
 * line only formed ahead of TEXT. The red ink must span >100px wide inside a
 * <60px tall band (one 30px row); stacked it would span ~90px tall. */
static void test_download_png_inline_replaced_share_row(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0;}</style></head><body>"
        "<svg width=\"40\" height=\"30\"><rect width=\"40\" height=\"30\" fill=\"#ff0000\"/></svg>"
        "<svg width=\"40\" height=\"30\"><rect width=\"40\" height=\"30\" fill=\"#ff0000\"/></svg>"
        "<svg width=\"40\" height=\"30\"><rect width=\"40\" height=\"30\" fill=\"#ff0000\"/></svg>"
        "</body></html>";
    const char *path = "__freedom_imgrow_page.html";
    const char *png = "__freedom_imgrow_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t min_x = px.width, max_x = 0, min_y = px.height, max_y = 0, n = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r >= 200 && g <= 80 && b <= 80) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                if (y < min_y) min_y = y;
                if (y > max_y) max_y = y;
                ++n;
            }
        }
    }
    assert_true(n > 100);                 /* the three rects painted */
    assert_true(max_x > 100);             /* third rect reached (one row) */
    assert_true(max_y - min_y < 60);      /* one 30px band, not three rows */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* An unsizable replaced element mid-line must not swap row order (spec/box_engine.md
 * tanda 42): text, then a broken image, then text. The open text line flushes
 * first, so the red row paints strictly above the blue row; emitting the broken
 * row under the unflushed line overlaps them instead. */
static void test_download_png_broken_image_keeps_row_order(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0;}#a{color:#ff0000;}#b{color:#0000ff;}</style></head><body>"
        "<p><span id=\"a\">ab</span><img src=\"https://invalid.invalid/x.png\" alt=\"\"><span id=\"b\">cd</span></p>"
        "</body></html>";
    const char *path = "__freedom_imgorder_page.html";
    const char *png = "__freedom_imgorder_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t red_max_y = 0, blue_min_y = px.height;
    int nred = 0, nblue = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r >= 200 && g <= 80 && b <= 80) { if (y > red_max_y) red_max_y = y; ++nred; }
            if (b >= 200 && r <= 80 && g <= 80) { if (y < blue_min_y) blue_min_y = y; ++nblue; }
        }
    }
    assert_true(nred > 5 && nblue > 5);
    assert_true(red_max_y < blue_min_y);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* A % width on a replaced element IS its width (CSS 2.1 §10.3.2, spec/box_engine.md
 * tanda 42): a 20x20 data: image with width:50% in a 1000px viewport paints
 * 500x500, not its 20px natural size. */
static void test_download_png_replaced_pct_width(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0;}img{width:50%;}</style></head><body>"
        "<img src=\"data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABQAAAAUCAIAAAAC64paAAAAG0lEQVR4nGP8z0A+YKJA76jmUc2jmkc1U0EzACKcASc1hNCeAAAAAElFTkSuQmCC\" alt=\"\">"
        "</body></html>";
    const char *path = "__freedom_imgpct_page.html";
    const char *png = "__freedom_imgpct_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --images --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t min_x = px.width, max_x = 0, n = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r >= 200 && g <= 80 && b <= 80) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                ++n;
            }
        }
    }
    assert_true(n > 1000);                /* a big red square painted */
    assert_true(max_x - min_x > 400);     /* 50% of 1000, not 20px natural */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* @font-face end to end (spec/webfont.md b3b): two data: faces from real host
 * files (Bold as 'X', Regular as 'Y') shape the same string differently. Both
 * go through the webfont path, so no host fallback can conspire to equalise
 * them: with the hook broken both fall back to one sans and the widths match.
 * The bold row must come out strictly wider (DejaVu Bold advances exceed
 * Regular by several percent on a long mixed string). Needs --js=on (the
 * headless trust signal for fetching/registering faces). */
static char *wf_test_b64(const unsigned char *in, size_t n) {
    static const char tab[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t o = ((n + 2) / 3) * 4;
    char *s = (char *)malloc(o + 1);
    if (s == NULL) return NULL;
    size_t w = 0;
    for (size_t i = 0; i < n; i += 3) {
        unsigned a = in[i];
        unsigned b = (i + 1 < n) ? in[i + 1] : 0;
        unsigned c = (i + 2 < n) ? in[i + 2] : 0;
        unsigned v = (a << 16) | (b << 8) | c;
        s[w++] = tab[(v >> 18) & 63];
        s[w++] = tab[(v >> 12) & 63];
        s[w++] = (i + 1 < n) ? tab[(v >> 6) & 63] : '=';
        s[w++] = (i + 2 < n) ? tab[v & 63] : '=';
    }
    s[w] = '\0';
    return s;
}

static uint8_t *wf_test_host_font(const char *name, size_t *out_n) {
    static const char *dirs[] = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans%s-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans%s.ttf",
    };
    for (size_t i = 0; i < sizeof dirs / sizeof *dirs; ++i) {
        char path[256];
        if ((size_t)snprintf(path, sizeof path, dirs[i], name) >= sizeof path)
            continue;
        size_t len = 0;
        uint8_t *b = read_file_all(path, &len);
        if (b != NULL && len > 0 && len <= (1u << 20)) {
            *out_n = len;
            return b;
        }
        free(b);
    }
    return NULL;
}

static void test_download_png_webfont_shapes(void **state) {
    (void)state;
    size_t nb = 0, nr = 0;
    uint8_t *bold = wf_test_host_font("-Bold", &nb);
    uint8_t *reg = wf_test_host_font("", &nr);
    if (bold == NULL || reg == NULL) {
        free(bold);
        free(reg);
        return;   /* no host fonts: nothing to register, still green */
    }
    char *b64b = wf_test_b64(bold, nb);
    char *b64r = wf_test_b64(reg, nr);
    free(bold);
    free(reg);
    if (b64b == NULL || b64r == NULL) {
        free(b64b);
        free(b64r);
        return;
    }
    /* Single line per paragraph: at 28px the pangram is ~850px in bold,
     * fitting the 1000px canvas unwrapped, so each band's ink width IS its
     * face's advance (a wrapped line would measure the canvas, not the font). */
    const char *text =
        "Pack my box with five dozen liquor jugs 0123456789";
    size_t hlen = strlen(b64b) + strlen(b64r) + strlen(text) * 2 + 1024;
    char *html = (char *)malloc(hlen);
    if (html == NULL) {
        free(b64b);
        free(b64r);
        return;
    }
    snprintf(html, hlen,
             "<html><head><style>"
             "body{margin:0;padding:0;font-size:28px;}"
             "@font-face{font-family:'X';src:url(data:font/ttf;base64,%s);}"
             "@font-face{font-family:'Y';src:url(data:font/ttf;base64,%s);}"
             ".a{font-family:'X';}.b{font-family:'Y';}"
             "</style></head><body><p class=\"a\">%s</p><p class=\"b\">%s</p></body></html>",
             b64b, b64r, text, text);
    free(b64b);
    free(b64r);
    const char *path = "__freedom_wf_page.html";
    const char *png = "__freedom_wf_out.png";
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        free(html);
        return;
    }
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    free(html);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --js=on --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* Ink width of the upper (bold-face) band vs the lower (regular) band:
     * split at the widest empty horizontal gap. */
    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t split = px.height;
    {
        size_t best_gap = 0, best_y = 0, cur = 0;
        for (size_t y = 0; y < px.height; ++y) {
            int ink = 0;
            for (size_t x = 0; x < px.width; ++x) {
                uint32_t p = rowpx[y * stride + x];
                uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), bb = (uint8_t)p;
                if ((int)r + g + bb < 380) { ink = 1; break; }
            }
            if (!ink) {
                ++cur;
                if (cur > best_gap) { best_gap = cur; best_y = y; }
            } else {
                cur = 0;
            }
        }
        if (best_gap > 0) split = best_y;
    }
    double wa = 0.0, wb = 0.0;
    for (size_t y = 0; y < px.height; ++y) {
        size_t min_x = px.width, max_x = 0;
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), bb = (uint8_t)p;
            if ((int)r + g + bb < 380) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
            }
        }
        if (max_x > min_x) {
            double w = (double)(max_x - min_x);
            if (y < split && w > wa) wa = w;
            if (y >= split && w > wb) wb = w;
        }
    }
    assert_true(wa > 0.0 && wb > 0.0);
    /* Bold advances exceed regular on this string by several percent. */
    assert_true(wa > wb * 1.02);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* CSS 2.1 §10.8 line-box regression (Wikipedia headings): the line takes the MAX
 * leading of its fragments. A trailing `line-height:0` run (the vector skin's
 * `.mw-editsection` after every section heading) is what collapses the heading
 * line and the next paragraph painted through the glyphs. The red paragraph must start
 * strictly below the lowest dark heading pixel. */
static void test_download_png_line_height_zero_does_not_shrink_line(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        ".big{font-size:2em;}"
        ".ed{line-height:0;font-size:0.8em;}"
        ".after{color:#ff0000;}"
        "</style></head><body>"
        "<div><span class=\"big\">Heading glyphs</span>"
        "<span class=\"ed\">[edit]</span></div>"
        "<p class=\"after\">paragraph below the heading</p>"
        "</body></html>";
    const char *path = "__freedom_lh0_page.html";
    const char *png = "__freedom_lh0_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t dark_max_y = 0, red_min_y = px.height;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r >= 200 && g <= 80 && b <= 80) {          /* paragraph red */
                if (y < red_min_y) red_min_y = y;
            } else if (r < 150 && g < 150 && b < 200 &&
                       (int)r + g + b < 380 && r <= (int)g + 40) {
                /* heading ink; r<=g+40 excludes the paragraph's red antialias */
                if (y > dark_max_y) dark_max_y = y;
            }
        }
    }
    assert_true(dark_max_y > 0);          /* the heading painted */
    assert_true(red_min_y < px.height);   /* the paragraph painted */
    /* The paragraph starts BELOW the heading's lowest glyph pixel. */
    assert_true(red_min_y > dark_max_y);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Regression for M1.1 increment 4 (in-flow box group opacity): an IN-FLOW
 * (non-positioned) box with opacity must fade as ONE coherent unit -- its own
 * decoration (background) AND its text row's cascaded background-color together
 * -- not just the box decoration alone. A decoration-only group produces a
 * visible artifact: the row's own bg_rgb fill (paint_content_row, a separate
 * draw call that cascades the same author background-color) paints solid and
 * un-faded on top of an otherwise-correctly-faded box, which looks WORSE than no
 * fix at all. Exercises paint_box_and_direct_rows + row_owner_block_id (which
 * also fixed row-to-box lookup for plain text rows, previously only correct for
 * RC_IMAGE rows) in gui/browser_ui.c. */
static void test_download_png_inflow_opacity_blends_box_and_row_together(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;background:#00ff00;}"
        "#box{background:#0000ff;opacity:0.5;padding:10px;}"
        "</style></head><body>"
        "<div id=\"box\">inflow box text should also be readable</div>"
        "</body></html>";
    const char *path = "__freedom_inflow_opacity_page.html";
    const char *png = "__freedom_inflow_opacity_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* Sample two rows: y=5 is inside the top padding (box decoration only, no text
     * row behind it), y=20 is inside the text row itself. Both must show the SAME
     * blend -- 0.5*(0,0,255 blue) + 0.5*(0,255,0 green) = (0,127.5,127.5) -- proving
     * the row's background fill is no longer a separate, un-faded solid patch.
     *
     * The offsets deliberately sit well inside a 10px padding + one line box. They
     * used to be y=30/y=45, which silently depended on a line box being 27.6px tall;
     * once `line-height: normal` became the font's natural 23px (spec/box_style.md
     * 4c) the box ended at y=43 and the second sample fell off it entirely. */
    assert_true(px.width > 500 && px.height >= 40);
    for (int y = 5; y <= 20; y += 15) {
        uint32_t pixel = ((const uint32_t *)(const void *)px.data)[y * (px.stride / 4) + 500];
        uint8_t r = (uint8_t)(pixel >> 16), g = (uint8_t)(pixel >> 8), b = (uint8_t)pixel;
        assert_true(r <= 2);                    /* no red channel in blue+green */
        assert_true(g >= 125 && g <= 130);
        assert_true(b >= 125 && b <= 130);
    }
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Regression for M1.1 increment 4 (mix-blend-mode wiring): a box with
 * mix-blend-mode:multiply must composite through the matching Cairo operator
 * (CAIRO_OPERATOR_MULTIPLY), not the default OVER -- multiply(orange #ff8800,
 * blue #0000ff) is component-wise (255*0, 136*0, 0*255)/255 = pure black,
 * visibly different from either input color or an OVER blend (which would show
 * opaque blue). Exercises box_forms_stacking_context/bui_blend_operator in
 * gui/browser_ui.c and the mix_blend field through pv_box_def -> tab.c IPC ->
 * box_tree.c cx_style (M1.1 increment 4 CSS wiring). */
static void test_download_png_mix_blend_multiply_uses_cairo_operator(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        /* Explicit widths: an out-of-flow box with `width:auto` shrink-wraps to its
         * content, which would put the sample point outside both boxes. This test is
         * about the multiply BLEND, not about auto-sizing. */
        "#behind{position:absolute;top:0;left:0;width:940px;background:#ff8800;}"
        "#front{position:absolute;top:0;left:0;width:940px;background:#0000ff;"
        "mix-blend-mode:multiply;}"
        "</style></head><body>"
        "<div id=\"behind\">AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA</div>"
        "<div id=\"front\">BBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB</div>"
        "<p>filler text to give the page a nonzero height for the export</p>"
        "</body></html>";
    const char *path = "__freedom_blend_page.html";
    const char *png = "__freedom_blend_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(px.width > 900 && px.height > 12);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[6 * (px.stride / 4) + 876];
    uint8_t r = (uint8_t)(pixel >> 16), g = (uint8_t)(pixel >> 8), b = (uint8_t)pixel;
    /* multiply(orange, blue) = black. Allow a little slack for antialiasing. */
    assert_true(r <= 10);
    assert_true(g <= 10);
    assert_true(b <= 10);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Regression for M1.2 (CSS transform: translate, paint-only): a box with
 * transform:translate(200px,0) must paint at its OFFSET position, not its
 * original layout position -- the pixel at the untranslated spot must be empty
 * (page background) and the pixel at the translated spot must be the box's
 * colour. Exercises box_transform_offset in gui/browser_ui.c and the
 * css.c expand_transform parser -> pv_box_def.transform_tx/ty -> worker IPC ->
 * painter chain (M1.2 CSS wiring). Also exercises the css_has_boxdeco fix: this
 * box has NO other box-triggering property (no padding/border/position) besides
 * transform, so without that fix it would never get a pv_box_def entry at all
 * and the translate would silently never apply. */
static void test_download_png_transform_translate_moves_paint_position(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        "#box{background:#0000ff;transform:translate(200px,0);}"
        "</style></head><body>"
        "<div id=\"box\">XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX</div>"
        "</body></html>";
    const char *path = "__freedom_transform_page.html";
    const char *png = "__freedom_transform_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* Scan the whole image for the blue box rather than sampling fixed pixels: the
     * row's height follows the user-agent font size, so a hardcoded y silently
     * drifts onto glyph antialiasing the moment that metric changes. */
    assert_true(px.width > 900);
    const uint32_t *rowpx = (const uint32_t *)(const void *)px.data;
    const size_t stride = px.stride / 4;
    size_t blue_min = px.width, blue_max = 0;
    int blue_seen = 0;
    for (size_t y = 0; y < px.height; ++y) {
        for (size_t x = 0; x < px.width; ++x) {
            uint32_t p = rowpx[y * stride + x];
            uint8_t r = (uint8_t)(p >> 16), g = (uint8_t)(p >> 8), b = (uint8_t)p;
            if (r <= 5 && g <= 5 && b >= 250) {
                if (x < blue_min) blue_min = x;
                if (x > blue_max) blue_max = x;
                blue_seen = 1;
            }
        }
    }
    assert_true(blue_seen);
    /* translate(200px,0) moved the box's LEFT edge away from the page origin. */
    assert_true(blue_min >= 190);
    assert_true(blue_max > blue_min);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Regression for M1.2b (CSS transform: rotate, real Cairo affine paint): a wide,
 * short in-flow box rotated 90deg around its own center must paint as a NARROW,
 * TALL bar -- not merely shifted like translate. Geometry was measured empirically
 * against an unrotated control render of the identical markup (a 50-char-wide box
 * at x:[24,975] y:[24,49], center ~(500,37)): (100,35) sits inside the ORIGINAL
 * footprint but outside the 90deg-rotated one (must go from blue to white), while
 * (499,5) sits outside the original footprint but inside the rotated one (must go
 * from white to blue). A pure additive tx/ty offset (or no transform at all) could
 * not produce this shape change, only a real affine matrix can. Exercises
 * box_transform_matrix + parse_rotate_deg (css.c expand_transform). */
static void test_download_png_transform_rotate_changes_paint_shape(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        "#box{background:#0000ff;transform:rotate(90deg);}"
        "</style></head><body>"
        "<div id=\"box\">XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX</div>"
        "</body></html>";
    const char *path = "__freedom_rotate_page.html";
    const char *png = "__freedom_rotate_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(px.width > 900 && px.height > 12);
    const uint32_t *pix = (const uint32_t *)(const void *)px.data;
    size_t stride32 = px.stride / 4;
    uint32_t was_inside = pix[10 * stride32 + 100]; /* inside ORIGINAL box only */
    uint32_t now_inside = pix[10 * stride32 + 500]; /* inside ROTATED box only */
    uint8_t wr = (uint8_t)(was_inside >> 16), wg = (uint8_t)(was_inside >> 8),
            wb = (uint8_t)was_inside;
    uint8_t nr = (uint8_t)(now_inside >> 16), ng = (uint8_t)(now_inside >> 8),
            nb = (uint8_t)now_inside;
    assert_true(wr >= 250 && wg >= 250 && wb >= 250);  /* original footprint: now blank */
    assert_true(nr <= 5 && ng <= 5 && nb >= 250);      /* rotated footprint: now blue */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Regression for M1.2b (CSS transform: scale, real Cairo affine paint): a box
 * scaled 1.5x around its own center must GROW along both edges symmetrically --
 * not just repaint at the same size. Geometry measured empirically against an
 * unscaled control render of the identical markup (box y:[24,49] at x=500,
 * center y~36.5): y=20 (just above the original top edge) and y=52 (just below
 * the original bottom edge) are both background in the control but both must
 * turn blue once scaled 1.5x (half-height 12.5 -> 18.75, covering [17.75,55.25]).
 * y=36 (well inside both) stays blue as a sanity check that scaling didn't just
 * move the box off of it. Exercises box_transform_matrix + parse_scale_pct. */
static void test_download_png_transform_scale_grows_around_center(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;font-family:sans-serif;}"   /* the box height is a sans line */
        "#box{background:#0000ff;transform:scale(1.5);}"
        "</style></head><body>"
        "<div id=\"box\">XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX</div>"
        "</body></html>";
    const char *path = "__freedom_scale_page.html";
    const char *png = "__freedom_scale_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(px.width > 900 && px.height > 12);
    const uint32_t *pix = (const uint32_t *)(const void *)px.data;
    size_t stride32 = px.stride / 4;
    uint32_t above = pix[1 * stride32 + 500];  /* inside original, inside scaled */
    uint32_t below = pix[20 * stride32 + 500]; /* inside scaled, near bottom */
    uint32_t middle = pix[10 * stride32 + 500]; /* still inside: sanity check */
    uint8_t ar = (uint8_t)(above >> 16), ag = (uint8_t)(above >> 8), ab = (uint8_t)above;
    uint8_t br = (uint8_t)(below >> 16), bg = (uint8_t)(below >> 8), bb = (uint8_t)below;
    uint8_t mr = (uint8_t)(middle >> 16), mg = (uint8_t)(middle >> 8), mb = (uint8_t)middle;
    assert_true(ar <= 5 && ag <= 5 && ab >= 250);
    assert_true(br <= 5 && bg <= 5 && bb >= 250);
    assert_true(mr <= 5 && mg <= 5 && mb >= 250);
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* --- headless console (Freebug --dump-console) --- */

/* --dump-console runs the page's JS and prints console.* output + uncaught errors. */
static void test_dump_console_shows_output_and_error(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>JS</title></head><body><p>x</p>"
        "<script>console.log('LOGMARK', 1+1); console.warn('WARNMARK');"
        "boomUndefined();</script></body></html>";
    const char *path = "__freedom_console.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "--dump-console %s", path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);

    char out[4096];
    FILE *o = fopen(OUT_FILE, "r");
    assert_non_null(o);
    size_t got = fread(out, 1, sizeof out - 1, o);
    out[got] = '\0';
    fclose(o);

    assert_non_null(strstr(out, "Freebug console"));
    assert_non_null(strstr(out, "[log] "));
    assert_non_null(strstr(out, "LOGMARK 2"));              /* console.log + computed arg */
    assert_non_null(strstr(out, "[warn] "));
    assert_non_null(strstr(out, "WARNMARK"));                /* console.warn */
    assert_non_null(strstr(out, "[error] "));               /* uncaught ReferenceError */
    assert_non_null(strstr(out, "boomUndefined"));           /* error names the missing fn */

    unlink(path);
}

/* Plain headless (no --dump-console) does not run JS and prints no console section. */
static void test_no_dump_console_without_flag(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>JS</title></head><body><p>x</p>"
        "<script>console.log('SHOULD_NOT_APPEAR');</script></body></html>";
    const char *path = "__freedom_noconsole.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[2048];
    int rc;
    assert_int_equal(run_freedom(path, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_null(strstr(out, "Freebug console"));
    assert_null(strstr(out, "SHOULD_NOT_APPEAR"));

    unlink(path);
}

/* --- headless render-tree dump (--dump-dom, layout-debugging tooling) --- */

/* --dump-dom prints the agent-readable render tree (header + per-block lines) instead
 * of the normal text render, and does not run JS. */
static void test_dump_dom_prints_render_tree(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>Tree</title></head><body>"
        "<h1>Head</h1><p>para</p>"
        "<a href=\"https://e.example/z\">lnk</a></body></html>";
    const char *path = "__freedom_dumpdom.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[4096];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args, "--dump-dom %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "=== Freedom render tree ==="));
    assert_non_null(strstr(out, "blocks:"));
    assert_non_null(strstr(out, "<h1>"));         /* heading tag */
    assert_non_null(strstr(out, "<a>"));          /* link tag */
    assert_non_null(strstr(out, "https://e.example/z")); /* link href surfaced */

    unlink(path);
}

/* --- headless layout dump (--dump-layout, Stage 2 positioning) --- */

/* --dump-layout prints the resolved box geometry (in-flow boxes + out-of-flow
 * positioned boxes). This guards the Stage 2 GUI-integration regression where
 * skipping an absolute/fixed block called close_all_boxes, fragmenting the parent
 * relative wrapper into N zero-height pieces (one per absolute child): nbox
 * ballooned (body + wrapper re-opened per child) and the LAST wrapper piece
 * became the containing block, pushing the absolute children to the page bottom.
 * After the fix the wrapper stays open across its absolute children, so nbox is
 * small (body + wrapper = 2) and the z=1 box anchors near the wrapper top. */
static void test_dump_layout_no_wrapper_fragmentation(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body { margin: 0; padding: 16px; }"
        ".wrap { position: relative; max-width: 600px; margin: 0 auto; padding: 8px; }"
        ".b { position: absolute; width: 160px; }"
        "</style></head><body>"
        "<div class=\"wrap\">"
        "<p>In-flow content that gives the wrapper height.</p>"
        "<div class=\"b\" style=\"top:40px;left:40px;z-index:1\">blue</div>"
        "<p>More in-flow content to separate the absolutes.</p>"
        "<div class=\"b\" style=\"top:80px;left:80px;z-index:10\">green</div>"
        "<p>Even more in-flow content here.</p>"
        "<div class=\"b\" style=\"top:120px;left:120px;z-index:5\">orange</div>"
        "</div></body></html>";
    const char *path = "__freedom_dumplayout.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "=== Freedom layout ==="));

    /* nbox from the header line. Bug: 8 (body+wrapper fragmented per absolute
     * child). Fix: 2 (body + wrapper, each opened once). */
    char *nb = strstr(out, "nbox=");
    assert_non_null(nb);
    size_t nbox = 999;
    assert_int_equal(sscanf(nb, "nbox=%zu", &nbox), 1);
    assert_true(nbox <= 3);

    /* The z=1 absolute box anchors near the wrapper top (wrapper at ~16px +
     * inset 40 = ~56), not at the last fragmented piece (was ~152). */
    double y_z1 = -1.0;
    char *p = out;
    while ((p = strstr(p, "pos[")) != NULL) {
        size_t idx = 0, box = 0;
        int z = 0;
        double x = 0, y = 0;
        if (sscanf(p, "pos[%zu] box=%zu z=%d x=%lf y=%lf",
                   &idx, &box, &z, &x, &y) >= 5) {
            if (z == 1) { y_z1 = y; break; }
        }
        p += 4;
    }
    assert_true(y_z1 >= 0.0);
    assert_true(y_z1 < 100.0);

    unlink(path);
}


/* Stage 2f (spec/box_engine.md): an out-of-flow subtree is laid out by the real
 * engine. A `position:fixed; inset:0` flex column stretches to the headless
 * viewport (1000x768, both insets declared on each axis) and centres its 280px
 * meter on both axes; the meter's 6px track -- a decorated EMPTY descendant the
 * old approximation dropped -- is a box of the sub-layout. */
/* Flexbox 4.1: an absolute box that is the FIRST child of a flex container and has no top/left
 * sits where the container's sole item would (uBlock Origin Lite's slider knob). It used to be
 * noted before the container opened: at the page origin. Firefox: x=91.5 (92), y=75. */
static void test_dump_layout_abspos_static_in_flex(void **state) {
    (void)state;
    const char *html =
        "<!doctype html><html><head><style>body{margin:0}.top{height:48px}"
        ".s{display:flex;align-items:center;justify-content:center;height:60px;position:relative;"
        "width:243px;margin:12px 0}.b{height:30px;position:absolute;width:60px;background:#25b}"
        "</style></head><body><div class=top></div><div class=s><div class=b></div><span>x</span></div>"
        "</body></html>";
    const char *path = "__freedom_absflex.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "pos[0] box=1 z=0 x=91.5 y=75.0 w=60.0 h=30.0"));
    remove(path);
}

/* CSS 2.1 9.5: a float moves neither the line it is met on nor the margins around it. A second
 * float pushed under the first by `clear` leaves the text beside the first (Wikipedia: an infobox
 * and the picture under it), and a float between two paragraphs leaves their margins collapsed.
 * Tops measured in Firefox. */
static void test_float_leaves_the_flow_where_it_was(void **state) {
    (void)state;
#define FF_HEAD "<!DOCTYPE html><style>body{margin:0;font:16px/20px sans-serif}" \
                "div{float:right;clear:right;width:300px;height:400px;background:#ddd}</style><p>before</p>"
    static const struct { const char *html; int row; double top; } cases[] = {
        { FF_HEAD "<div>one</div><p>text</p>", 1, 52.0 },
        { FF_HEAD "<div>one</div><p>text</p>", 2, 52.0 },
        { FF_HEAD "<div>one</div><div>two</div><p>text</p><p>more</p>", 2, 452.0 },
        { FF_HEAD "<div>one</div><div>two</div><p>text</p><p>more</p>", 3, 52.0 },
        { FF_HEAD "<div>one</div><div>two</div><p>text</p><p>more</p>", 4, 88.0 },
        { FF_HEAD "<div>one</div><div>two</div><p style='clear:both'>text</p>", 3, 852.0 },
    };
#undef FF_HEAD
    char out[8192];
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        dump_layout_of(cases[i].html, "__freedom_ffloat.html", out, sizeof out);
        double top = dumped_row_top(out, cases[i].row);
        if (top != cases[i].top) fprintf(stderr, "case %zu: %.1f, want %.1f\n", i, top, cases[i].top);
        assert_true(top == cases[i].top);
    }
}

/* A space between two `nowrap` items keeps its opportunity to break although it collapses
 * into the space that ends the item before it; inside an item nothing breaks, and what
 * does not fit goes down whole. */
static void test_nowrap_items_break_at_the_space_between_them(void **state) {
    (void)state;
#define NW_HEAD "<!DOCTYPE html><style>body{margin:0;font:16px/20px monospace;width:100px}" \
                "li,ul{display:inline;margin:0;padding:0;white-space:nowrap}ul{white-space:normal}" \
                ".d li::after{content:' - '}</style>"
    static const struct { const char *html; int rows; } cases[] = {
        { NW_HEAD "<ul class=d><li><a>aaa</a></li> <li><a>bbb</a></li> <li><a>ccc</a></li></ul>", 3 },
        { NW_HEAD "<ul class=d><li>aaa</li><li>bbb</li><li>ccc</li></ul>", 1 },
        { NW_HEAD "<ul><li>aaa</li> <li>bbb ccc ddd</li></ul>", 2 },
        { NW_HEAD "<ul><li>aaa bbb ccc ddd eee</li></ul>", 1 },
    };
#undef NW_HEAD
    char out[8192];
    for (size_t i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        dump_layout_of(cases[i].html, "__freedom_nowrap.html", out, sizeof out);
        int rows = 0;
        for (const char *p = out; (p = strstr(p, "row[")) != NULL; ++p) ++rows;
        if (rows != cases[i].rows) fprintf(stderr, "case %zu: %d rows, want %d\n", i, rows, cases[i].rows);
        assert_int_equal(rows, cases[i].rows);
    }
}

/* A notification dot (`::after`, absolute) after an icon is not content of its flex item:
 * the item, and everything before it in the row, stays where it was without the dot. */
static void test_flex_item_width_ignores_its_absolute_dot(void **state) {
    (void)state;
#define DOT_PAGE(css) "<!DOCTYPE html><style>body{margin:0;font:14px/20px sans-serif}" \
        "ul{display:flex;justify-content:flex-end;list-style:none;margin:0;padding:0}" \
        ".b{display:inline-flex;min-width:32px;min-height:32px;position:relative}" \
        ".i{display:block;width:20px;height:20px;background:#222}.dot{position:relative}" \
        ".b span+span{display:block;position:absolute;width:1px;height:1px;margin:-1px;overflow:hidden}" css \
        "</style><div style='display:flex;justify-content:flex-end'><ul><li>One</li><li class=dot><a class=b><span class=i></span>\n<span>Save</span>\n</a>\n</li></ul>"
    char plain[8192], dotted[8192];
    dump_layout_of(DOT_PAGE(""), "__freedom_dot.html", plain, sizeof plain);
    dump_layout_of(DOT_PAGE(".dot::after{content:'';display:block;position:absolute;width:12px;"
                            "height:12px;top:-6px;left:-6px;background:#36c}"),
                   "__freedom_dot.html", dotted, sizeof dotted);
#undef DOT_PAGE
    const char *a = strstr(plain, "row[0]"), *b = strstr(dotted, "row[0]");
    assert_non_null(a);
    assert_non_null(b);
    assert_int_equal(strncmp(a, b, strcspn(a, "\n")), 0);
}

/* slashdot's bar: a float holding an inline-block row whose second item opens with white
 * space and then nests another inline-block row. The float's max-content must spend that
 * nested row as a row (all its links' padding), or the last item wraps under the bar; and
 * the label's `position:relative; left:-5px` arrow moves only its paint, never the width. */
static void test_dump_layout_float_nested_inline_block_row(void **state) {
    (void)state;
    const char *html =
        "<!doctype html><html><head><style>body{margin:0;font:14px sans-serif}"
        "ul{margin:0;padding:0;list-style:none}.f{float:left;line-height:40px}"
        ".s{display:inline-block}.s li,.in li{display:inline-block;margin-left:-4px}"
        "li>a{padding:0 15px}.in{padding-left:10px}"
        ".lab i{position:relative;top:1px;left:-5px}.lab i:before{content:'>';display:inline-block;width:1em;margin:0 .2em}"
        "</style></head><body><div class=f><ul class=s>\n"
        "<li><a href=#>Stories</a></li>\n"
        "<li>\n <ul class=in><li class=lab>Firehose <i></i></li> <li><a href=#>All</a></li> <li><a href=#>Popular</a></li></ul>\n</li>\n"
        "<li><a href=#>Polls</a></li>\n<li><a href=#>Software</a></li>\n"
        "</ul></div></body></html>";
    const char *path = "__freedom_floatnest.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[16384];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* Every row of the bar sits on its first line (top=0): none wrapped below it. */
    for (const char *p = strstr(out, "row["); p != NULL; p = strstr(p + 1, "row[")) {
        const char *t = strstr(p, "top=");
        assert_non_null(t);
        assert_true(strncmp(t, "top=0.0 ", 8) == 0);
    }
    remove(path);
}

static void test_dump_layout_oof_subtree_real_layout(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>*{margin:0;padding:0}"
        ".o{position:fixed;inset:0;display:flex;flex-direction:column;"
        "justify-content:center;align-items:center;background:#eee}"
        ".m{width:280px}.t{height:6px;background:#ccc}"
        "</style></head><body><div class=\"o\"><div class=\"m\">"
        "<div class=\"t\"></div><div>Verifying</div></div></div></body></html>";
    const char *path = "__freedom_oofsub.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    char *p = strstr(out, "pos[0]");
    assert_non_null(p);
    double x = -1, y = -1, w = 0, h = 0;
    assert_int_equal(sscanf(strstr(p, " x="), " x=%lf y=%lf w=%lf h=%lf", &x, &y, &w, &h), 4);
    assert_true(x == 0.0 && y == 0.0 && w == 1000.0 && h == 1080.0);
    /* The 6px track: centred horizontally (x 360) and vertically (mid-viewport). */
    int track = 0;
    for (char *q = strstr(out, "sub box"); q != NULL; q = strstr(q + 1, "sub box")) {
        int bid; double bx, by, bw, bh;
        if (sscanf(q, "sub box bid=%d x=%lf top=%lf w=%lf h=%lf", &bid, &bx, &by, &bw, &bh) == 5
            && bh == 6.0 && bw == 280.0 && bx == 360.0 && by > 456.0 && by < 624.0)
            track = 1;
    }
    assert_true(track);
    unlink(path);
}


/* The scroll extent is the page's scrollable overflow, not the height of its root box:
 * `html, body { height: 100% }` (Vector on Wikipedia, most app shells) ends the body box at
 * the viewport height while its content overflows it visibly. The window sized its
 * scrollbar from the flow height alone, so such a page stopped scrolling at 1080px and
 * read as truncated, while the PNG export (which already measured every box) was whole. */
static void test_dump_layout_total_h_covers_overflowing_content(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "html, body { height: 100%; margin: 0; }"
        ".tall { height: 4000px; background: #ccc; }"
        "</style></head><body><div class=\"tall\">tall</div><p>after</p></body></html>";
    const char *path = "__freedom_scroll_extent.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    char *th = strstr(out, "total_h=");
    assert_non_null(th);
    double total = 0.0;
    assert_int_equal(sscanf(th, "total_h=%lf", &total), 1);
    assert_true(total >= 4000.0);
    unlink(path);
}

/* Runs --author-css --dump-layout over html and returns the output in out. */
static void dump_layout_of(const char *html, const char *path, char *out, size_t cap) {
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, cap, &rc), 0);
    assert_int_equal(rc, 0);
    unlink(path);
}

/* A <table> nested in a flex item sits inside the boxes between the item's root and
 * the table (a bordered, padded card): a synthesised table grid stamps no container
 * box, so the nested path never opened them for it and the table started on the
 * item's edge (x = 500 here) instead of inside the card (500 + 16 + 1 + 16). */
static void test_dump_layout_nested_table_inside_item_box(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}.row{display:flex}.col{width:50%}"
        ".box{border:1px solid #888;padding:16px;margin:0 16px}</style></head><body>"
        "<div class=\"row\"><div class=\"col\"><div class=\"box\"><p>Left</p></div></div>"
        "<div class=\"col\"><div class=\"box\"><p>Intro</p>"
        "<table><tr><td>a one</td><td>b two</td></tr>"
        "<tr><td>d four</td><td>e five</td></tr></table></div></div></div></body></html>";
    char out[8192];
    dump_layout_of(html, "__freedom_nested_table.html", out, sizeof out);
    int right_rows = 0;
    for (char *p = strstr(out, "row["); p != NULL; p = strstr(p + 1, "row[")) {
        double top = 0, h = 0, x = 0;
        if (sscanf(strchr(p, ' '), " top=%lf h=%lf x_off=%lf", &top, &h, &x) != 3) continue;
        if (x < 400.0) continue;
        ++right_rows;
        assert_true(x >= 533.0);
    }
    assert_true(right_rows >= 3);
}

/* A pulled-up float (negative margin) is never above the block that came before its container
 * (CSS 2.1 9.5.1): a bar of declared height holding only a float has a bottom and no text. */
static void test_dump_layout_pulled_float_stays_below_closed_bar(void **state) {
    (void)state;
    const char *html =
        "<!doctype html><html><head><style>body{margin:0}.bar{height:77px;background:#456}"
        ".nav{float:right;padding-right:20px}"
        "#side{float:left;width:321px;margin-left:-321px}#side p{float:left;margin:0}</style></head><body>"
        "<p>Lead</p><div><div class=bar><nav class=nav></nav></div></div>"
        "<section><div><aside id=side><section><div><p>P</p></div></section></aside></div></section>"
        "</body></html>";
    char out[8192];
    dump_layout_of(html, "__freedom_pulled_float.html", out, sizeof out);
    double top = -1.0;
    for (char *p = strstr(out, "row["); p != NULL; p = strstr(p + 1, "row[")) {
        double t = 0, h = 0, x = 0;
        if (sscanf(strchr(p, ' '), " top=%lf h=%lf x_off=%lf", &t, &h, &x) == 3 && x > 600.0) top = t;
    }
    assert_true(top >= 132.0);   /* 16 + 23 + 16 above the bar, 77 of it */
}

/* An out-of-flow block after the last float of a bar belongs to what follows, not to the float
 * band: counted in it, the band lost its common box and the bar's background was opened once per
 * column, a part of the width each. */
static void test_dump_layout_oof_after_float_bar_keeps_its_box(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}.bar{height:30px;background:#789}"
        ".l{float:left}.r{float:right}.main{float:left;width:60%}.pic{position:absolute;right:0}"
        "</style></head><body><p>Lead</p>"
        "<div class=bar><div class=l>One</div><div class=r>Two</div></div>"
        "<div><div class=main><span class=pic>Pic</span><div class=l>Title</div></div></div></body></html>";
    char out[8192];
    dump_layout_of(html, "__freedom_oof_bar.html", out, sizeof out);
    int whole = 0, part = 0;
    for (char *p = strstr(out, "box["); p != NULL; p = strstr(p + 1, "box[")) {
        double x = 0, t = 0, w = 0, h = 0;
        int bid = 0;
        if (sscanf(strchr(p, ' '), " bid=%d x=%lf top=%lf w=%lf h=%lf", &bid, &x, &t, &w, &h) != 5) continue;
        if (h != 30.0) continue;
        if (w >= 999.0) ++whole; else ++part;
    }
    assert_int_equal(whole, 1);
    assert_int_equal(part, 0);
}

/* A table's bound is the box its cells share, never the box of the author flex
 * container around it: with `.wrap{display:flex;margin:..}` owning a box, the table
 * took THAT box as its bound and every cell re-opened the column and the padded card
 * in between -- one copy of the wrapper per cell (Wikipedia's sister projects). */
static void test_dump_layout_table_cells_do_not_reopen_wrappers(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}.wrap{display:flex;margin:0 -8px}"
        ".col{margin:0 8px}.box{padding:16px}"
        /* undecorated cells (no UA 1px padding): only wrapper boxes are counted */
        "td{padding:0}</style></head><body>"
        "<div class=\"wrap\"><div class=\"col\"><div class=\"box\"><p>Left</p></div></div>"
        "<div class=\"col\"><div class=\"box\"><p>Intro</p>"
        "<table><tr><td>a one</td><td>b two</td><td>c three</td></tr>"
        "<tr><td>d four</td><td>e five</td><td>f six</td></tr></table>"
        "</div></div></div></body></html>";
    char out[8192];
    dump_layout_of(html, "__freedom_table_wrappers.html", out, sizeof out);
    char *nb = strstr(out, "nbox=");
    assert_non_null(nb);
    size_t nbox = 999;
    assert_int_equal(sscanf(nb, "nbox=%zu", &nbox), 1);
    assert_true(nbox <= 6);
}


/* A heading's bottom margin before a flex container that has no box of its own, inside a
 * `max-width; margin:auto` wrapper, is the gap between them (CSS 2.1 8.3.1): it was dropped
 * (gitlab "Ship faster. Stay in control.": the cards touched the title). */
static void test_dump_layout_margin_before_container_in_wrapper(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}h2{margin:0 0 72px;font-size:30px}"
        ".f{display:flex;margin:0;padding:0;list-style:none}.f li{height:80px;flex:1}"
        ".w{max-width:600px;margin:0 auto}</style></head><body><div class=\"w\">"
        "<h2>Title</h2><ul class=\"f\"><li>a</li></ul></div></body></html>";
    const char *path = "__freedom_mgcont.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    char *p = strstr(out, "row[1]");
    assert_non_null(p);
    double top = -1;
    assert_int_equal(sscanf(p, "row[1] top=%lf", &top), 1);
    assert_true(top >= 113.9);   /* h2 bottom (42) + 72px margin, not the 42 it sat at */
    unlink(path);
}

/* Holy-grail rail whose first content is a float: `.rail{float:left;margin-left:-320px;
 * overflow:hidden}` beside a full-width float main column. The rail's rows sit at the right
 * (x 667), not stacked under the stories, and its overflow box reaches its nested float so
 * the clip does not hide it (slashdot with JS on, tanda 53). */
static void test_dump_layout_rail_with_nested_float_sits_beside(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;background:#ccc}"
        ".c{width:974px;margin:0 auto;background:#fff}"
        ".m,.r{float:left}.m{width:100%}.mc{margin-right:320px}"
        ".r{width:320px;margin-left:-320px;overflow:hidden;position:relative}"
        "article{height:300px;background:#cde}"
        "</style></head><body><div class=\"c\"><div class=\"m\"><div class=\"mc\">"
        "<article>one</article><article>two</article></div></div>"
        "<aside class=\"r\"><h2 style=\"float:left;width:100%\">Deals</h2><p>ad</p></aside>"
        "</div></body></html>";
    const char *path = "__freedom_rail.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    int beside = 0;
    for (char *q = strstr(out, "row["); q != NULL; q = strstr(q + 1, "row[")) {
        double top, h, xo, w;
        if (sscanf(q, "row[%*d] top=%lf h=%lf x_off=%lf w=%lf", &top, &h, &xo, &w) == 4
            && xo == 667.0 && w == 320.0 && top < 200.0)
            beside = 1;
    }
    assert_true(beside);
    /* the white page panel is still a box spanning the page */
    assert_non_null(strstr(out, "w=974.0"));
    unlink(path);
}

/* Runs --dump-layout over an inline HTML page written to `path` (tanda 84 helper). */
static void nav_layout_of(const char *html, const char *path, char *out, size_t cap) {
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-layout %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, cap, &rc), 0);
    unlink(path);
}

#define NAV_CSS "body{margin:0;font:14px sans-serif}.nav{margin:0;padding:0;list-style:none}" \
                ".nav>li{float:left}.nav>li>a{display:block;padding:15px 12px}"

/* Tanda 84: a `li{float:left}` with no decoration of its own is still a box, and its
 * shrink-to-fit width holds the padded `a{display:block}` inside it. Red: each label was
 * squeezed by exactly that padding (Home 16px, FAQ 2.8px of text room). */
static void test_dump_layout_float_items_hold_inner_padding(void **state) {
    (void)state;
    char out[8192];
    nav_layout_of("<html><head><style>" NAV_CSS "</style></head><body><ul class=\"nav\">"
              "<li><a href=\"/\">Home</a></li><li><a href=\"/f\">FAQ</a></li>"
              "<li><a href=\"/a\">Apps</a></li></ul><p style=\"clear:both\">x</p></body></html>",
              "__freedom_fnav.html", out, sizeof out);
    int n = 0;
    for (char *q = strstr(out, "row["); q != NULL; q = strstr(q + 1, "row[")) {
        double top, h, xo, w;
        if (sscanf(q, "row[%*d] top=%lf h=%lf x_off=%lf w=%lf", &top, &h, &xo, &w) == 4
            && top == 15.0) {
            assert_true(w > 20.0);   /* the label's own text width, never minus the padding */
            ++n;
        }
    }
    assert_int_equal(n, 3);
}

/* Tanda 84: an outer `ul{float:right}` holding only floats shrinks to them (CSS 2.1
 * 10.3.5) and sits on the right, beside a `ul{float:left}`, BELOW the paragraph before
 * them (9.5.1 rule 5). Red: both outer floats spanned the band and stacked, pulled up
 * beside the paragraph. */
static void test_dump_layout_nested_float_navs_share_a_line(void **state) {
    (void)state;
    char out[8192];
    nav_layout_of("<html><head><style>" NAV_CSS ".r{float:right}.l{float:left}</style></head><body>"
              "<div>x</div><ul class=\"nav r\"><li><a>Home</a></li><li><a>FAQ Long</a></li></ul>"
              "<ul class=\"nav l\"><li><a>One</a></li><li><a>Two</a></li></ul>"
              "<p style=\"clear:both\">y</p></body></html>",
              "__freedom_fnav2.html", out, sizeof out);
    int right = 0, left = 0;
    for (char *q = strstr(out, "row["); q != NULL; q = strstr(q + 1, "row[")) {
        double top, h, xo, w;
        if (sscanf(q, "row[%*d] top=%lf h=%lf x_off=%lf w=%lf", &top, &h, &xo, &w) != 4) continue;
        if (top < 25.0 || top > 45.0) continue;   /* the nav line, below the 21px paragraph */
        if (xo > 800.0) ++right;
        if (xo < 100.0) ++left;
    }
    assert_int_equal(right, 2);
    assert_int_equal(left, 2);
}

/* Tanda 84: the same navbar inside a `position:fixed` header. Red: blank source text
 * between the two lists became runs inside the out-of-flow subtree and split the band,
 * so the header stacked the lists 145px tall instead of one 52px bar. */
static void test_dump_layout_fixed_header_float_navs(void **state) {
    (void)state;
    char out[8192];
    nav_layout_of("<html><head><style>" NAV_CSS ".h{position:fixed;top:0;left:0;right:0;"
              "border-bottom:1px solid #ccc}.c{width:900px;margin:0 auto}.r{float:right}"
              ".l{float:left}</style></head><body><div class=\"h\"><div class=\"c\">\n"
              "<ul class=\"nav r\"><li><a>Lang</a></li><li><a>Follow on X</a></li></ul>\n"
              "<ul class=\"nav l\"><li><a>Home</a></li><li><a>FAQ</a></li></ul>\n"
              "</div></div><p style=\"margin-top:80px\">z</p></body></html>",
              "__freedom_fnav3.html", out, sizeof out);
    char *hdr = strstr(out, "sub box bid=");
    assert_non_null(hdr);
    double hx, ht, hw, hh;
    assert_int_equal(sscanf(hdr, "sub box bid=%*d x=%lf top=%lf w=%lf h=%lf", &hx, &ht, &hw, &hh), 4);
    assert_true(hh < 60.0);
    int far_right = 0;
    for (char *q = hdr; q != NULL; q = strstr(q + 1, "sub box bid=")) {
        double x, t, w, h;
        if (sscanf(q, "sub box bid=%*d x=%lf top=%lf w=%lf h=%lf", &x, &t, &w, &h) == 4
            && x > 700.0 && t == 0.0)
            far_right = 1;
    }
    assert_true(far_right);
}

/* Tanda 84: an empty sized inline-block (an icon) is an atom of the float's line, so it
 * counts in the float's shrink-to-fit width. Red: "Follow on X" wrapped, its float sized
 * without the 21px icon. */
static void test_dump_layout_float_counts_icon_atom(void **state) {
    (void)state;
    char out[8192];
    nav_layout_of("<html><head><style>" NAV_CSS ".nav{float:right}.i{display:inline-block;"
              "width:21px;height:17px;background:#c33}</style></head><body><ul class=\"nav\">"
              "<li><a><i class=\"i\"></i> Follow on X</a></li></ul>"
              "<p style=\"clear:both\">z</p></body></html>",
              "__freedom_fnav4.html", out, sizeof out);
    int nav_rows = 0;
    for (char *q = strstr(out, "row["); q != NULL; q = strstr(q + 1, "row[")) {
        double top, h, xo, w;
        if (sscanf(q, "row[%*d] top=%lf h=%lf x_off=%lf w=%lf", &top, &h, &xo, &w) == 4
            && top < 50.0)
            ++nav_rows;
    }
    assert_int_equal(nav_rows, 1);
}

/* A flex item with no box of its own whose children are SIBLING boxes keeps both:
 * the first child is not "the item's box" (tanda 40). */
static void test_dump_layout_flex_item_sibling_boxes(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0}"
        ".d{display:flex}.a{width:36px;height:36px;background:#111}"
        ".x{flex:1 1 auto}.t{height:20px;background:#222}.u{height:20px;background:#333}"
        "</style></head><body><div class=\"d\"><div class=\"a\"></div>"
        "<div class=\"x\"><div class=\"t\"></div><div class=\"u\"></div></div></div>"
        "<p>z</p></body></html>";
    const char *path = "__freedom_flexsib.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_flexsib.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* Two 20px bars stacked beside the 36px square: tops 0 and 20. */
    int saw0 = 0, saw20 = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && h == 20.0 && x >= 36.0) {
            if (top == 0.0) saw0 = 1;
            if (top == 20.0) saw20 = 1;
        }
    }
    assert_true(saw0);
    assert_true(saw20);
    unlink(path);
}


/* A flex row with `width:100%` inside a centred flex COLUMN, next to an absolutely
 * positioned sibling (a collapsed mobile menu): the absolute run must not veto the
 * "the nested container IS the item" answer, or the row loses its declared width and
 * shrinks to the menu's text -- every site header (GitHub, GitLab) collapsed to a
 * 110px cluster in the middle of the page instead of spanning it. */
static void test_dump_layout_oof_sibling_keeps_row_width(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0}"
        ".bar{display:flex;flex-direction:column;align-items:center;padding:0 24px;position:relative}"
        ".row{display:flex;justify-content:space-between;width:100%}"
        ".b{border:1px solid #888;padding:4px 8px}"
        ".menu{position:absolute;left:0;top:0;width:900px;padding-top:68px;display:flex;flex-direction:column}"
        ".mi{display:flex;padding:12px;background:#000}"
        "</style></head><body><div class=\"bar\"><div class=\"row\">"
        "<div><button>=</button></div><a class=\"b\" href=\"/l\">Sign in</a></div>"
        "<div class=\"menu\"><div class=\"mi\"><a href=\"/m\">Menu item</a></div></div></div><p>z</p></body></html>";
    const char *path = "__freedom_oofrow.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_oofrow.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int saw_row = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && x == 24.0 && w == 952.0) saw_row = 1;
    }
    assert_true(saw_row);
    unlink(path);
}

/* --as-host: the headless render takes its capabilities from the SAME derivation as the
 * GUI (wc_derive over allow.conf/js.conf loaded by host_conf), so a host on allow.conf gets
 * author CSS (presentation-trust) and an unlisted one does not. */
static void test_as_host_uses_the_gui_derivation(void **state) {
    (void)state;
    char dir[64] = "/tmp/freedom_asgui_XXXXXX";
    assert_non_null(mkdtemp(dir));
    char conf[128];
    snprintf(conf, sizeof conf, "%s/allow.conf", dir);
    FILE *cf = fopen(conf, "w");
    assert_non_null(cf);
    fputs("listed.example\n", cf);
    fclose(cf);
    assert_int_equal(setenv("FREEDOM_HOSTS_DIR", dir, 1), 0);

    const char *html = "<html><head><style>p{color:#ff0000}</style></head>"
                       "<body><p>hello</p></body></html>";
    const char *path = "__freedom_asgui.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fputs(html, f);
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--as-host=listed.example --dump-dom __freedom_asgui.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "fg=#ff0000"));
    assert_int_equal(run_freedom("--as-host=other.example --dump-dom __freedom_asgui.html",
                                 out, sizeof out, &rc), 0);
    assert_null(strstr(out, "fg=#ff0000"));
    unsetenv("FREEDOM_HOSTS_DIR");
    unlink(path);
    unlink(conf);
    rmdir(dir);
}

/* Every `width:auto` float shrinks to its own content (CSS 2.1 10.3.5), not only a LONE
 * one: two free floats used to split the band evenly, so a left nav next to an (empty)
 * right float got a sliver and its inline-block children collapsed to 1px -- slashdot's
 * whole header. Firefox gives the left float 82px here (12 icon + 40 link + 30 padding). */
static void test_dump_layout_two_auto_floats_shrink_to_fit(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0;font:13px/1.5 Arial,sans-serif}"
        ".wrap{height:40px;background:#066}.p{float:left;padding:0 15px}"
        ".p>ul,.p .btn{display:inline-block}.p .btn{background:#b7590b}"
        ".p ul{margin:0;padding:0;list-style:none}"
        ".sd{display:inline-block;width:12px;height:12px}"
        ".r{float:right;padding-right:20px}</style></head><body><div class=\"wrap\">"
        "<nav class=\"p\"><ul><li><a href=\"/s\"><i class=\"sd\"></i> </a></li></ul>"
        "<a href=\"/sub\" class=\"btn\">Submit</a></nav>"
        "<nav class=\"u\"><div><nav class=\"r\"></nav></div></nav></div><p>after</p></body></html>";
    const char *path = "__freedom_twofloats.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fputs(html, f);
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_twofloats.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* The left float's border box: 12 + ~40 + 30 padding, far from the 31px sliver. */
    int saw_wide = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && x == 0.0 && w > 75.0 && w < 90.0) saw_wide = 1;
    }
    assert_true(saw_wide);
    unlink(path);
}

/* A float nested in a float with a background (slashdot's .nav-user > .nav-social) makes the
 * band a DEFERRED column per founder. The left float's column width was read off the first
 * run that carried a width -- the 12px icon inside it -- instead of shrinking to its content
 * (the founder declares none), so the whole nav was laid out 12px wide. */
static void test_dump_layout_deferred_float_column_shrinks_to_content(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0;font:13px/1.5 Arial,sans-serif}"
        ".wrap{height:40px;background:#066}.p{float:left;padding:0 15px}"
        ".p>ul,.p .btn{display:inline-block}.p .btn{background:#b7590b}"
        ".p ul{margin:0;padding:0;list-style:none}"
        ".sd{display:inline-block;width:12px;height:12px}"
        ".u{float:right;background:#c60}.r{float:right;padding-right:20px}"
        "</style></head><body><div class=\"wrap\">"
        "<nav class=\"p\"><ul><li><a href=\"/s\"><i class=\"sd\"></i> </a></li></ul>"
        "<a href=\"/sub\" class=\"btn\">Submit</a></nav>"
        "<nav class=\"u\"><div><nav class=\"r\"></nav></div></nav></div><p>after</p></body></html>";
    const char *path = "__freedom_deferfloat.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fputs(html, f);
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_deferfloat.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int saw_wide = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && x == 0.0 && w > 75.0 && w < 90.0) saw_wide = 1;
    }
    assert_true(saw_wide);
    unlink(path);
}

/* The page-level boxes around a float band (body, container, wrapper) must keep the PAGE's
 * width: the deferred-column path used to reopen them at the float's own width (70% -> every
 * ancestor 700px wide, the wrapper's declared height lost), so a header bar painted as a
 * sliver. Here the nested float's founder sits in the SAME band, so nothing is pulled up. */
static void test_dump_layout_float_band_keeps_wrapper_width(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0;font:13px/1.5 Arial,sans-serif;"
        "padding:12px 1em 0}.container{margin:auto;max-width:100%;width:100%}"
        ".wrap{height:40px;background:#066;position:relative;line-height:40px}"
        ".p{float:left;padding:0 15px;width:70%}.u{float:right;width:25%}"
        ".u ul{margin:0;padding:0;list-style:none}.u li{display:inline-block}"
        ".r{float:right;padding-right:20px}</style></head><body><div class=\"container\">"
        "<div class=\"wrap\"><nav class=\"p\">Stories</nav><nav class=\"u\"><div><ul>"
        "<li><a href=\"/l\">Login</a></li></ul><nav class=\"r\"></nav></div></nav></div></div>"
        "<p>after</p></body></html>";
    const char *path = "__freedom_floatwrap.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    fputs(html, f);
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_floatwrap.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int saw_wrap = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && x == 13.0 && w == 974.0 && h == 40.0) saw_wrap = 1;
    }
    assert_true(saw_wrap);
    unlink(path);
}

/* An undecorated flex <div> (a navbar dropdown wrapper) holding a PADDED flex <div>
 * with an overlay link: the padded box must open exactly ONCE. The enclosing list
 * item used to adopt it as its own root as well, applying its padding twice (the
 * trigger drawn 7px right and 10px down of where it belongs). The overlay's
 * `height:100%` resolves against the padded box's height (CSS 2.1 10.5). */
static void test_dump_layout_nested_padded_item_opens_once(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>*{box-sizing:border-box;margin:0}"
        "ul{display:flex;list-style:none;padding:0;height:38px;align-items:flex-start}"
        ".dd{display:flex;align-items:center}"
        ".t{display:flex;align-items:center;max-height:38px;padding:10px 4px 10px 7px;"
        "font-size:14px;position:relative}"
        ".ab{position:absolute;top:0;left:0;width:100%;height:100%}"
        "</style></head><body><ul><li><div class=\"dd\"><div class=\"t\">"
        "<div>Discover</div><a class=\"ab\"></a></div></div></li></ul>"
        "<div style=\"height:900px\"></div></body></html>";
    const char *path = "__freedom_nestpad.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_nestpad.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int padded = 0, last = -1;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && h == 38.0 && top < 40.0 && w < 200.0) {
            assert_int_not_equal(bid, last);                 /* the same box never twice in a row */
            last = bid;
            ++padded;
        }
    }
    assert_int_equal(padded, 2);                             /* the padded item, and the <li> around it */
    /* The overlay fills the padded box: 38px, not the 18px of its content. */
    char *p = strstr(out, "pos[0]");
    assert_non_null(p);
    double x = -1, y = -1, w = 0, h = 0;
    assert_int_equal(sscanf(strstr(p, " x="), " x=%lf y=%lf w=%lf h=%lf", &x, &y, &w, &h), 4);
    assert_true(h == 38.0);
    unlink(path);
}

/* Two side-by-side floats with percentage widths (`width:70%` / `width:30%`): the
 * declared width sizes the COLUMN once. Resolving it again inside the column made the
 * boxes 49% and 9% wide. */
static void test_dump_layout_float_pct_widths_resolve_once(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;font:14px sans-serif}"
        "nav.a{float:left;width:70%;min-height:40px;background:#9cf}"
        "nav.b{float:right;width:30%;height:40px;background:#fc9}"
        "</style></head><body><nav class=\"a\">one two three</nav><nav class=\"b\">B</nav>"
        "<div style=\"clear:both;height:900px\"></div></body></html>";
    const char *path = "__freedom_floatpct.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_floatpct.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int a = 0, b = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6) {
            if (x == 0.0 && w == 700.0) a = 1;
            if (x == 700.0 && w == 300.0) b = 1;
        }
    }
    assert_true(a);
    assert_true(b);
    unlink(path);
}

/* --- slashdot/github render regressions (live-site measured, tanda 51) --- */

/* Writes `html`, lays it out headless and returns the --dump-layout text in `out`. */
static void layout_of(const char *html, const char *path, char *out, size_t cap) {
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args, "--author-css --dump-layout %s", path) < sizeof args);
    int rc;
    assert_int_equal(run_freedom(args, out, cap, &rc), 0);
    assert_int_equal(rc, 0);
    unlink(path);
}

/* True when some `box[` line matches w (+-0.6) and h (+-0.6) and top in [t0, t1]. */
static int has_box(const char *out, double w, double h, double t0, double t1) {
    for (const char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, bw, bh;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &bw, &bh) != 6)
            continue;
        if (bw > w - 0.6 && bw < w + 0.6 && bh > h - 0.6 && bh < h + 0.6 && top >= t0 && top <= t1)
            return 1;
    }
    return 0;
}

/* True when some `box[` line has x (+-0.6) and w (+-0.6). */
static int has_box_x(const char *out, double x0, double w0) {
    for (const char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, bw, bh;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &bw, &bh) != 6)
            continue;
        if (x > x0 - 0.6 && x < x0 + 0.6 && bw > w0 - 0.6 && bw < w0 + 0.6) return 1;
    }
    return 0;
}

/* True when some `row[` line has x_off within 0.6 of x0. */
static int has_row_x(const char *out, double x0) {
    for (const char *q = strstr(out, "row["); q != NULL; q = strstr(q + 1, "row[")) {
        double top, h, xo;
        size_t i;
        if (sscanf(q, "row[%zu] top=%lf h=%lf x_off=%lf", &i, &top, &h, &xo) != 4) continue;
        if (xo > x0 - 0.6 && xo < x0 + 0.6) return 1;
    }
    return 0;
}

/* True when some `sub box` line (an out-of-flow subtree) has x within 1.5 of x0. */
static int has_sub_x(const char *out, double x0) {
    for (const char *q = strstr(out, "sub box"); q != NULL; q = strstr(q + 1, "sub box")) {
        double x, top, bw, bh;
        int bid;
        if (sscanf(q, "sub box bid=%d x=%lf top=%lf w=%lf h=%lf", &bid, &x, &top, &bw, &bh) != 5) continue;
        if (x > x0 - 1.5 && x < x0 + 1.5) return 1;
    }
    return 0;
}

/* position:relative moves the CONTENT of the box with it (CSS 2.1 9.4.3), not just its
 * background: the text of `left:50px` started at x=0 under a background that moved. */
static void test_dump_layout_relative_offset_moves_content(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;font:14px sans-serif}"
              ".r{position:relative;left:50px;top:10px;background:#9cf;width:200px}"
              "</style></head><body><div style=\"height:20px\">a</div>"
              "<div class=\"r\">relative text</div><div>after</div>"
              "<div style=\"height:800px\"></div></body></html>",
              "__freedom_relmove.html", out, sizeof out);
    assert_true(has_row_x(out, 50.0));
    /* the box keeps its own height (the offset must not shorten it) */
    assert_true(has_box(out, 200.0, 20.0, 30.0, 31.0));
}

/* An inline-level absolutely positioned box has the static position of the inline box it
 * would have been: on the open line, right after the text before it (the story byline of
 * Slashdot sits beside its icon, not below the bar). */
static void test_dump_layout_inline_abs_static_position_on_line(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;font:14px sans-serif}"
              ".d{padding:5px 20px;background:#eee;line-height:20px}"
              ".by{display:inline;position:absolute;height:20px;overflow:hidden;background:#9cf}"
              "</style></head><body><div class=\"d\"><span>Icon</span>"
              "<span class=\"by\">Posted by me</span></div>"
              "<div style=\"height:800px\"></div></body></html>",
              "__freedom_inlineabs.html", out, sizeof out);
    assert_true(has_sub_x(out, 48.7));
}

/* A wrapper that bounds its float (a declared height and a background) keeps its own
 * width and height around a lone `float:right` list; the float sits at the right edge
 * and the content after the wrapper starts where the wrapper ends. */
static void test_dump_layout_bounded_wrapper_around_lone_right_float(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;padding:12px 13px;font:12px sans-serif}"
              ".wrap{height:30px;line-height:28px;background:#004d4d;color:#fff}"
              ".soc{float:right;padding-right:20px}"
              "</style></head><body><div class=\"wrap\"><nav class=\"soc\">Follow us:</nav></div>"
              "<div style=\"height:900px\"></div></body></html>",
              "__freedom_boundwrap.html", out, sizeof out);
    assert_true(has_box(out, 974.0, 30.0, 11.5, 12.5));
    assert_true(has_box(out, 974.0, 900.0, 41.5, 42.5));
    assert_true(has_row_x(out, 987.0 - 20.0 - 55.7) || has_row_x(out, 911.3));
}

/* An empty inline-block icon (`<i class=ico></i>` with a declared size) is an atom of
 * its line: it sits on the baseline beside its label instead of opening a block that
 * flushed the line and stacked the icon above its own text (every nav icon on the web). */
static void test_dump_layout_empty_inline_block_atom_shares_line(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;font:14px sans-serif}"
              ".bar{line-height:40px;height:40px;background:#066}"
              "a{display:block;padding:0 12px}"
              ".ico{width:12px;height:12px;display:inline-block;background:#fa0}"
              "</style></head><body><div class=\"bar\"><a href=\"#\"><i class=\"ico\"></i> "
              "<span>Software</span></a></div><div style=\"height:900px\"></div></body></html>",
              "__freedom_icoatom.html", out, sizeof out);
    assert_true(has_box(out, 12.0, 12.0, 10.0, 17.0));
    assert_false(has_box(out, 12.0, 12.0, 0.0, 1.0));
}

/* aspect-ratio sizes an auto-height frame from its width even when its only child is
 * out of flow (an absolute <video>): 600px wide at 1206/684 is 340px tall, and the
 * absolute child is not adopted as the flex frame's item root (it came out 0 tall). */
static void test_dump_layout_aspect_ratio_frame_with_absolute_child(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0}.f{width:600px}"
              ".v{aspect-ratio:1206/684;width:100%;position:relative;display:flex}"
              ".v i{position:absolute;top:0;left:0;width:100%;height:100%;background:#151a22}"
              "</style></head><body><div class=\"f\"><div class=\"v\"><i></i></div></div>"
              "<div style=\"height:900px\"></div></body></html>",
              "__freedom_aspect.html", out, sizeof out);
    assert_true(has_box(out, 600.0, 340.3, 0.0, 1.0));
    assert_false(has_box(out, 600.0, 0.0, 0.0, 1.0));
}

/* A nested float's `%` width is a share of its containing float, not of the page:
 * `nav{float:right;width:30%}` holding two `width:50%` floats puts 150px boxes inside
 * the 300px column (each used to resolve to 500px and wrap onto its own band). */
static void test_dump_layout_nested_float_pct_is_share_of_outer(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;font:14px sans-serif}"
              ".o{float:right;width:30%;height:40px}"
              ".a{float:left;width:50%;height:40px;background:#9cf}"
              ".b{float:right;width:50%;height:40px;background:#fc9}"
              "</style></head><body><nav class=\"o\"><div class=\"a\">A</div>"
              "<div class=\"b\">B</div></nav><div style=\"clear:both;height:900px\"></div>"
              "</body></html>",
              "__freedom_nestedfloat.html", out, sizeof out);
    /* the right-floated 30% column holds both children: 150px each at x=700 and x=850 */
    assert_true(has_box_x(out, 700.0, 150.0));
    assert_true(has_box_x(out, 850.0, 150.0));
}

/* An inline-block heading with an author `margin:0` keeps it when its child is a
 * block link: the UA heading margin must not fill the gap the author zeroed (a 26px
 * shove on every slashdot nav item). The float's bar starts at its own top. */
static void test_dump_layout_inline_block_heading_keeps_author_margin(void **state) {
    (void)state;
    char out[8192];
    layout_of("<html><head><style>body{margin:0;font:14px sans-serif}"
              ".w{height:40px;margin:12px 13px 0;background:#066}"
              ".p{float:left;width:70%}"
              "h2{margin:0;display:inline-block;height:35px}h2 a{display:block}"
              "</style></head><body><div class=\"w\"><nav class=\"p\"><h2><a href=\"#\">x</a></h2>"
              "<a href=\"#\" style=\"display:inline-block\">y</a></nav></div>"
              "<div style=\"height:900px\"></div></body></html>",
              "__freedom_h2margin.html", out, sizeof out);
    assert_true(has_box(out, 974.0, 40.0, 11.5, 12.5));
    assert_true(has_box(out, 681.8, 35.0, 11.5, 12.5));
}

/* Inline-blocks on one line sit on the line's BASELINE (CSS 2.1 10.8.1): a 35px
 * heading with margin:0 starts 4px down (its text baseline meets the button's), the
 * top-aligned box starts at 0, and the line is as tall as the tallest of them (40),
 * not stretched or offset by the heading's UA margin. */
static void test_dump_layout_inline_block_row_baseline(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;font:14px sans-serif}"
        "h2{display:inline-block;width:167px;height:35px;margin:0;background:#eee;font-size:14px}"
        ".b{display:inline-block;width:80px;height:40px;background:#cde;vertical-align:top}"
        "a.btn{display:inline-block;padding:4px 8px;background:#2a2}"
        "</style></head><body><div><h2>logo</h2><span class=\"b\">top</span>"
        "<a class=\"btn\">Submit</a></div><div style=\"height:900px\"></div></body></html>";
    const char *path = "__freedom_ibrow.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_ibrow.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int heading = 0, tall = 0, after = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6) {
            if (w == 167.0 && h == 35.0 && top > 3.0 && top < 5.0) heading = 1;
            if (w == 80.0 && h == 40.0 && top == 0.0) tall = 1;
            if (w == 1000.0 && h == 900.0 && top > 39.5 && top < 40.5) after = 1;
        }
    }
    assert_true(heading);
    assert_true(tall);
    assert_true(after);
    unlink(path);
}

/* A flex item's vertical margins sit outside its border box (Flexbox 4.2): a
 * 36px avatar with margin-top:12px in a row starts 12px down, and the row is as
 * tall as its margin box (48), not its border box. */
static void test_dump_layout_flex_row_item_vmargin(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0}.d{display:flex}"
        ".av{width:36px;height:36px;margin-top:12px;background:#111}"
        ".t{width:100px;height:20px;background:#222}</style></head><body>"
        "<div class=\"d\"><div class=\"av\"></div><div class=\"t\"></div></div>"
        "<p>z</p></body></html>";
    const char *path = "__freedom_flexvm.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_flexvm.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int saw = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && w == 36.0 && h == 36.0 && top == 12.0)
            saw = 1;
    }
    assert_true(saw);
    unlink(path);
}


/* The sticky footer: a flex column with a min-height floor, the footer pushed to
 * the bottom by its auto top margin and stretched across the column. */
static void test_dump_layout_sticky_footer(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>t</title><style>body{margin:0;min-height:600px}"
        "body{display:flex;flex-direction:column}main{flex-shrink:0}"
        ".ft{margin-top:auto;background:#ddd;height:30px}</style></head>"
        "<body><main><p>content</p></main><footer class=\"ft\">f</footer></body></html>";
    const char *path = "__freedom_sticky.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_sticky.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    int saw = 0;
    for (char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top, &w, &h) == 6
            && h == 30.0 && w == 1000.0 && top == 570.0)
            saw = 1;
    }
    assert_true(saw);
    unlink(path);
}

/* A box-less replaced run (ddg's result favicon, a floated <img> with block_id -1)
 * sits INSIDE whatever is open: reconciling it as "no box" closed <body> at the
 * first image, so the root box (and its background/min-height) ended at 167 px and
 * reopened below as a second fragment. The root box must be ONE box spanning the
 * whole page. */
static void test_dump_layout_root_box_survives_replaced_run(void **state) {
    (void)state;
    static char out[1 << 18];
    int rc;
    assert_int_equal(run_freedom("--author-css --images --dump-layout "
                                 "tests/parity/pages/ddg-results.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    double total = 0.0;
    const char *t = strstr(out, "total_h=");
    assert_non_null(t);
    assert_int_equal(sscanf(t, "total_h=%lf", &total), 1);
    int roots = 0;
    double root_h = 0.0;
    for (char *q = strstr(out, "  box["); q != NULL; q = strstr(q + 1, "  box[")) {
        double x, top, w, h;
        int bid;
        size_t i;
        if (sscanf(q, "  box[%zu] bid=%d x=%lf top=%lf w=%lf h=%lf", &i, &bid, &x, &top,
                   &w, &h) == 6 && bid == 0) {
            ++roots;
            root_h = h;
        }
    }
    assert_int_equal(roots, 1);
    assert_true(root_h >= total - 1.0);
}

/* float.md end-to-end: two floated siblings lay out SIDE BY SIDE (the second column's
 * rows start at a larger x_off than the first), and a wrapping position:relative
 * background panel stays IN FLOW (a box, not pushed to the page bottom by the
 * positioned pass) so it does not leave grey stripes. Guards the full css -> page_view
 * -> IPC -> render_doc -> painter float pipeline. */
static void test_dump_layout_float_two_columns(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "#panel { position:relative; background:#fff; }"
        ".a { float:left; width:200px; }"
        ".b { float:left; width:400px; }"
        "</style></head><body>"
        "<div id=\"panel\">"
        "<div class=\"a\"><p>left column</p></div>"
        "<div class=\"b\"><p>right column</p></div>"
        "<div style=\"clear:both\">footer</div>"
        "</div></body></html>";
    const char *path = "__freedom_float.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_float.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);

    /* Collect the x_off of every row; there must be a left column (small x_off) AND a
     * right column (a distinctly larger x_off) — side by side, not stacked. */
    double min_x = 1e9, max_x = -1.0;
    char *p = out;
    while ((p = strstr(p, "x_off=")) != NULL) {
        double x = -1.0;
        if (sscanf(p, "x_off=%lf", &x) == 1) {
            if (x < min_x) min_x = x;
            if (x > max_x) max_x = x;
        }
        p += 6;
    }
    assert_true(max_x - min_x > 100.0);  /* two columns at clearly different x */

    /* The relative panel is in flow: at least one box, and no positioned box left it
     * at the page bottom (the grey-stripe bug had npositioned pushing it away). */
    /* (Each sized float now has a box of its own too: a declared width is carried
     * by a box, tanda 40 -- so "at least one", not "exactly one".) */
    char *nbp = strstr(out, "nbox=");
    assert_non_null(nbp);
    size_t nbx = 0;
    assert_int_equal(sscanf(nbp, "nbox=%zu", &nbx), 1);
    assert_true(nbx >= 1);
    assert_non_null(strstr(out, "npositioned=0"));

    unlink(path);
}

/* --- nested holy-grail pull-up rail (spec/float.md §7d.6) --- */

/* The box line `box[..] bid=N` of a --dump-layout, or 0. */
static int layout_box(const char *out, int bid, double *x, double *top, double *w) {
    for (const char *p = out; (p = strstr(p, "] bid=")) != NULL; p += 6) {
        int id = -1;
        if (sscanf(p, "] bid=%d x=%lf top=%lf w=%lf", &id, x, top, w) == 4 && id == bid) return 1;
    }
    return 0;
}

static void layout_flags(const char *html, const char *flags, char *out, size_t cap) {
    char cmd[128];
    int rc = -1;
    FILE *f = fopen("__freedom_layout.html", "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    snprintf(cmd, sizeof cmd, "%s --dump-layout __freedom_layout.html", flags);
    assert_int_equal(run_freedom(cmd, out, cap, &rc), 0);
    assert_int_equal(rc, 0);
    unlink("__freedom_layout.html");
}

/* A float that holds floats (a bar of icon floats) beside a sibling float packs as one
 * band: the whole-float path must not consume only the first outer founder and leave the
 * sibling in a new band, which clears the first and drops it below. Red: the right float
 * landed under the 60px bar instead of at its top-right. */
static void test_dump_layout_float_holding_floats_beside_sibling_float(void **state) {
    (void)state;
    char out[16384];
    layout_flags("<html><head><style>body{margin:0}.p{width:400px;height:60px}"
              ".l{float:left;margin:6px 0 6px 6px}.l>i{display:block;float:left;width:48px;height:48px}"
              ".r{float:right;margin:8px 8px 9px 0}.r>i{display:block;width:100px;height:42px}"
              "</style></head><body><div class=\"p\"><div class=\"l\"><i></i><i></i><i></i></div>"
              "<div class=\"r\"><i></i></div></div></body></html>",
              "--author-css", out, sizeof out);
    int right_ok = 0;
    for (const char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        if (sscanf(q, "box[%*u] bid=%*d x=%lf top=%lf w=%lf h=%lf", &x, &top, &w, &h) == 4
            && x == 292.0 && top == 8.0 && w == 100.0 && h == 42.0)
            right_ok = 1;
    }
    assert_true(right_ok);
    assert_non_null(strstr(out, "h=60.0"));
}

/* An empty `width:auto` float (every child display:none) shrinks to 0, never 1px: a
 * 1px floor made a float of an exact 144px row wrap its last sibling to a second row. */
static void test_dump_layout_empty_auto_float_has_zero_width(void **state) {
    (void)state;
    char out[16384];
    layout_flags("<html><head><style>body{margin:0}.c{width:144px}"
              ".a{float:left;width:48px;height:20px}.e{float:left;height:20px}"
              "</style></head><body><div class=\"c\"><div class=\"a\"></div>"
              "<div class=\"a\"></div><div class=\"e\"><span style=\"display:none\">x</span>"
              "</div><div class=\"a\"></div></div></body></html>",
              "--author-css", out, sizeof out);
    int last_ok = 0;
    for (const char *q = strstr(out, "box["); q != NULL; q = strstr(q + 1, "box[")) {
        double x, top, w, h;
        if (sscanf(q, "box[%*u] bid=%*d x=%lf top=%lf w=%lf h=%lf", &x, &top, &w, &h) == 4
            && x == 96.0 && top == 0.0 && w == 48.0 && h == 20.0)
            last_ok = 1;
    }
    assert_true(last_ok);
    assert_non_null(strstr(out, "total_h=20.0"));
}

/* A declared width is not cut to the line it is in, whatever it holds (CSS 2.1 10.3.9): Google's sign-in button. */
static void test_dump_layout_declared_width_around_a_flex_overflows(void **state) {
    (void)state;
    char out[16384];
    layout_flags("<html><head><style>body{margin:0}.p{width:184px}.i{display:inline-block}"
              ".b{width:368px;height:20px}.f{display:flex}</style></head><body><div class=\"p\"><div class=\"i\">"
              "<div class=\"b\"><div class=\"f\"><span>Continue</span></div></div></div></div></body></html>",
              "--author-css", out, sizeof out);
    assert_non_null(strstr(out, "x=0.0 top=0.0 w=368.0 h=20.0"));
}

/* spec/table_layout.md "Ancho declarado": the declared width of a table is a minimum. */
static void test_dump_layout_table_grows_to_its_columns(void **state) {
    (void)state;
    char out[16384];
    double x, top, w;
    layout_flags("<!DOCTYPE html><style>body{margin:0}table{width:100px;border-spacing:0}td{padding:0}"
              "i{display:block;width:250px;height:9px}</style><table style=\"border:1px solid\"><tr><td id=c><i></i></table>",
              "--author-css", out, sizeof out);
    int grown = 0;
    for (int b = 0; b < 4; ++b) if (layout_box(out, b, &x, &top, &w) && w > 251.0 && w < 253.0) grown = 1;
    assert_true(grown);
}

/* spec/float.md 7e: a float that holds a float is still beside the text that follows, clears, and
 * does not end the page's flow. */
static void test_dump_layout_float_table_holding_a_float(void **state) {
    (void)state;
    char out[16384];
    layout_flags("<!DOCTYPE html><style>body{margin:0}table{float:right;clear:right;width:200px;border:1px solid}</style>"
              "<table><tr><td>k<td>v<tr><th colspan=2><span style=\"float:right\">E</span>Sci</table>"
              "<p style=\"margin:0\">Beside it.</p>"
              "<table><tr><td>k<td>v<tr><th colspan=2><span style=\"float:right\">E</span>Sci</table>",
              "--author-css", out, sizeof out);
    int beside = 0, tables = 0;
    double low = 0.0;
    for (const char *p = out; (p = strstr(p, "row[")) != NULL; ++p) {
        double top, h, x;
        if (sscanf(strchr(p, ']'), "] top=%lf h=%lf x_off=%lf", &top, &h, &x) == 3 && x < 1.0 && top < 1.0) beside = 1;
    }
    for (const char *p = out; (p = strstr(p, " w=200.0")) != NULL; ++p) {
        const char *line = p;
        while (line > out && line[-1] != '\n') --line;
        double x, top;
        if (strstr(line, "bid=") == NULL || sscanf(strstr(line, " x="), " x=%lf top=%lf", &x, &top) != 2) continue;
        assert_true(x > 799.0 && x < 801.0);
        assert_true(tables == 0 ? top < 1.0 : top > low + 50.0);
        low = top;
        ++tables;
    }
    assert_true(beside);
    assert_int_equal(tables, 2);
}

/* spec/page_view.md "Controles sin CSS de autor": lists keep the indent that holds their markers. */
static void test_dump_layout_list_indent_without_author_css(void **state) {
    (void)state;
    char out[16384];
    layout_flags("<!DOCTYPE html><ul><li>one</ul><blockquote>q</blockquote><ul style=\"padding:0\"><li>bare</ul>", "", out, sizeof out);
    int in = 0, flush = 0;
    for (const char *p = out; (p = strstr(p, "x_off=")) != NULL; ++p) {
        double x = atof(p + 6);
        if (x > 39.0 && x < 41.0) ++in;
        if (x < 1.0) ++flush;
    }
    assert_int_equal(in, 2);
    assert_int_equal(flush, 1);
}

/* A pulled column spends its founder margin twice unless rows shift by the
 * packed OUTER x: the inner band pack applies every item's margin
 * (border = packed_outer + ml) and the flush used to add the border x on top.
 * The rail (width:320px; margin-left:-320px) landed at x=360 instead of
 * Firefox's x=680. */
static void test_dump_layout_pulled_rail_single_margin(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0}"
        ".main-wrap { float:left; width:100%; }"
        ".main-wrap > .main-content { margin-right:320px; }"
        "article.story { float:left; width:100%; }"
        ".rail-right { float:left; width:320px; margin-left:-320px; }"
        "</style></head><body>"
        "<div class=\"main-wrap\"><div class=\"main-content\">"
        "<article class=\"story\"><h2>Title one</h2>"
        "<div>Body one text with enough words to wrap over three lines.</div>"
        "</article>"
        "<article class=\"story\"><h2>Title two</h2>"
        "<div>Body two text with enough words to wrap over three lines.</div>"
        "</article>"
        "</div></div>"
        "<aside class=\"rail-right\"><h3>Rail</h3>"
        "<div>Rail paragraph one.</div><div>Rail paragraph two.</div></aside>"
        "</body></html>";
    const char *path = "__freedom_pullrail.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[16384];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_pullrail.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);

    /* Rail rows: 320 wide at x=680 (Firefox: left=680 w=320). The double-count
     * bug put them at x=360. Story rows: 680 wide at x=0. */
    int rail_ok = 0, story_ok = 0;
    char *p = out;
    while ((p = strstr(p, "row[")) != NULL) {
        double x = -1.0, w = -1.0;
        char *xp = strstr(p, "x_off=");
        char *wp = (xp != NULL) ? strstr(xp, " w=") : NULL;
        if (xp != NULL && sscanf(xp, "x_off=%lf", &x) == 1 &&
            wp != NULL && sscanf(wp, " w=%lf", &w) == 1) {
            if (w > 319.0 && w < 321.0 && x > 679.0 && x < 681.0) rail_ok = 1;
            if (w > 679.0 && w < 681.0 && x > -0.5 && x < 0.5) story_ok = 1;
        }
        p += 4;
    }
    assert_true(rail_ok);   /* rail text at the border x, margin spent once */
    assert_true(story_ok);  /* stories keep the reserved width */

    unlink(path);
}

/* --- flex row with absolute badges (M2) --- */

/* An absolutely-positioned child is not a flex item (CSS 2.1 9.7): it must
 * not cut the container's maximal run, or every item holding a badge takes
 * its own line (jkanime 4-column card grid rendered 1 per row). */
static void test_dump_layout_flex_badges_share_row(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        ".row{display:flex;flex-wrap:wrap;}"
        ".col{flex:0 0 25%;max-width:25%;position:relative;background:#eef;}"
        ".badge{position:absolute;right:4px;top:4px;background:#f80;}"
        "</style></head><body>"
        "<div class=\"row\">"
        "<div class=\"col\">A<div class=\"badge\">1</div></div>"
        "<div class=\"col\">B<div class=\"badge\">2</div></div>"
        "<div class=\"col\">C<div class=\"badge\">3</div></div>"
        "<div class=\"col\">D<div class=\"badge\">4</div></div>"
        "</div></body></html>";
    const char *path = "__freedom_flexbadge.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_flexbadge.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);

    /* The four items share one flex line: some top value owns >= 4 rows. */
    double tops[64];
    size_t ntops = 0;
    char *p = out;
    while ((p = strstr(p, "row[")) != NULL && ntops < 64) {
        double t = -1.0;
        char *tp = strstr(p, "top=");
        if (tp != NULL && sscanf(tp, "top=%lf", &t) == 1) tops[ntops++] = t;
        p += 4;
    }
    size_t best = 0;
    for (size_t a = 0; a < ntops; ++a) {
        size_t n = 0;
        for (size_t b = 0; b < ntops; ++b)
            if (tops[b] > tops[a] - 0.5 && tops[b] < tops[a] + 0.5) ++n;
        if (n > best) best = n;
    }
    assert_true(best >= 4);  /* one shared row, not one line per item */

    /* The badges are still positioned (out of flow), not dropped. */
    assert_non_null(strstr(out, "npositioned=4"));

    unlink(path);
}

/* --- a flex ROW nested inside a flex COLUMN keeps its own axis --- */

/* The column branch of layout_container flowed every item as plain text, so an
 * item that is itself a flex row (lobste.rs: `#header{flex-direction:column}` >
 * nav > `ul{display:flex}`) stacked its links one per line where Firefox lays
 * them side by side. The column path now recurses into a nested container
 * exactly like the row path does. */
static void test_dump_layout_row_nested_in_column(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0}"
        ".h{display:flex;flex-direction:column}"
        "ul{margin:0;padding:0;list-style:none;display:flex;gap:8px}"
        "</style></head><body>"
        "<div class=\"h\"><nav><ul><li>Active</li><li>Recent</li>"
        "<li>Comments</li></ul></nav></div>"
        "</body></html>";
    const char *path = "__freedom_rowincol.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_rowincol.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);

    /* Three rows share top=0 at increasing x. */
    size_t at0 = 0;
    double last_x = -1.0;
    int increasing = 1;
    char *p = out;
    while ((p = strstr(p, "row[")) != NULL) {
        double t = -1.0, x = -1.0;
        char *tp = strstr(p, "top=");
        char *xp = strstr(p, "x_off=");
        if (tp != NULL && xp != NULL && sscanf(tp, "top=%lf", &t) == 1 &&
            sscanf(xp, "x_off=%lf", &x) == 1 && t < 0.5) {
            ++at0;
            if (x <= last_x) increasing = 0;
            last_x = x;
        }
        p += 4;
    }
    assert_true(at0 >= 3);
    assert_true(increasing);
    unlink(path);
}

/* --- an inline-level box keeps every run of its subtree on the line --- */

/* A margin makes lobste.rs' `ul.tags{display:inline-block;margin-right:.25em}`
 * register a box. Its first run opened it as an INLINE box (off the box stack);
 * the second run of the same box then failed to recognise it as open and reopened
 * it as a BLOCK, flushing the line: two tags on two lines, the domain on a third. */
static void test_dump_layout_inline_box_second_run_stays(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        ".t{display:inline-block;margin-right:4px;padding:0}"
        ".t li{display:inline-block}"
        "</style></head><body><div>Yes <ul class=\"t\"><li>practices</li>"
        "<li>vibecoding</li></ul> blog.org</div></body></html>";
    const char *path = "__freedom_inlbox.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_inlbox.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "nrow=1 "));
    unlink(path);
}

/* --- a flex container INSIDE a float lays out in the float's column --- */

/* lobste.rs' upvoter is `display:flex` inside `div.voters{float:left;width:40px}`.
 * layout_doc sent the run to the container branch before the float band, so the
 * container spanned the page and the story text stacked below instead of wrapping
 * beside the float. When every run of the container lives in one float, the float
 * band (which already recurses into nested containers) owns it. */
static void test_dump_layout_container_inside_float(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        ".v{float:left;width:40px}"
        ".u{display:flex;flex-direction:column;align-items:center}"
        ".d{margin-left:32px}"
        "</style></head><body><div class=\"v\"><a class=\"u\" href=\"/l\">57</a></div>"
        "<div class=\"d\">Bill Gates tries</div></body></html>";
    const char *path = "__freedom_contfloat.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_contfloat.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* Every row starts at top=0: the text wraps beside the float. */
    char *p = out;
    int rows = 0;
    while ((p = strstr(p, "row[")) != NULL) {
        double t = -1.0;
        char *tp = strstr(p, "top=");
        assert_non_null(tp);
        assert_int_equal(sscanf(tp, "top=%lf", &t), 1);
        assert_true(t < 0.5);
        ++rows;
        p += 4;
    }
    assert_true(rows >= 2);
    unlink(path);
}

/* --- a replaced element that OPENS a line shares it with the text after it --- */

/* lobste.rs' byline starts with a 16px avatar <img> followed by " via author":
 * one line in Firefox. R7 only kept an image inline when it arrived between two
 * text runs, so an image that opens its block took a row of its own and the text
 * wrapped below it. */
static void test_dump_layout_line_opening_image_is_inline(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0} .b{margin-left:32px}</style></head><body>"
        "<div>title</div><div class=\"b\"><img src=\"a.png\" width=\"16\" "
        "height=\"16\" alt=\"\"> via author</div></body></html>";
    const char *path = "__freedom_imgline.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --images --dump-layout __freedom_imgline.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "nrow=2 "));
    unlink(path);
}

/* --- a new float band closes the open line where it IS --- */

/* Starting the next float band cleared the previous float context -- moving the pen
 * below the float -- while the last line beside that float was still open, so the
 * line was committed at the float's bottom: every lobste.rs byline sat 25px low. */
static void test_dump_layout_band_flushes_line_before_clear(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        ".v{float:left;width:40px;height:100px} .d{margin-left:48px}"
        "</style></head><body>"
        "<div class=\"v\">1</div><div class=\"d\">first<br>second</div>"
        "<div class=\"v\">2</div><div class=\"d\">third</div></body></html>";
    const char *path = "__freedom_bandflush.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_bandflush.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* "second" is the second text line beside the 100px float: some row sits
     * strictly between the first line and the float bottom. */
    int inside = 0;
    char *p = out;
    while ((p = strstr(p, "row[")) != NULL) {
        double t = -1.0, x = -1.0;
        char *tp = strstr(p, "top=");
        char *xp = strstr(p, "x_off=");
        if (tp && xp && sscanf(tp, "top=%lf", &t) == 1 && sscanf(xp, "x_off=%lf", &x) == 1
            && x > 40.0 && t > 10.0 && t < 90.0)
            inside = 1;
        p += 4;
    }
    assert_true(inside);
    unlink(path);
}

/* --- margin-left:auto pushes a flex item to the end of the line --- */

/* Flexbox 8.1, end to end (page_view -> codec -> box_tree): lobste.rs' nav pushes
 * "Login" to the right edge with `.push-right{margin-left:auto}`. */
static void test_dump_layout_flex_auto_margin_push_right(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        "ul{display:flex;margin:0;padding:0;list-style:none;gap:8px}"
        ".r{margin-left:auto}"
        "</style></head><body><ul><li>Active</li><li>Recent</li>"
        "<li class=\"r\">Login</li></ul></body></html>";
    const char *path = "__freedom_mauto.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_mauto.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* The last item's right edge sits at the page's right edge (1000). */
    double maxr = 0.0;
    char *p = out;
    while ((p = strstr(p, "row[")) != NULL) {
        double x = 0.0, wd = 0.0;
        char *xp = strstr(p, "x_off=");
        char *wp = strstr(p, " w=");
        char *nl = strchr(p, '\n');
        if (xp && wp && nl && wp < nl && sscanf(xp, "x_off=%lf", &x) == 1 &&
            sscanf(wp, " w=%lf", &wd) == 1 && x + wd > maxr)
            maxr = x + wd;
        p += 4;
    }
    assert_true(maxr > 990.0);
    unlink(path);
}

/* A negative main-axis margin on a flex item widens the free space (Flexbox 9.7: the outer
 * size is size + margins). GitHub's hero row (`.visual{width:65%;margin-right:-10%}` beside a
 * `flex:1` text column) gave the text 281 px where Firefox gives 368: the margin was clamped
 * to 0, so every negative-margin item took space it does not take. */
static void test_dump_layout_flex_item_negative_margin_widens_sibling(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        ".c{display:flex;width:1000px}"
        ".t{flex:1;background:#111}"
        ".v{width:50%;margin-right:-10%;background:#222}"
        "</style></head><body><div class=\"c\"><div class=\"t\">text</div>"
        "<div class=\"v\">visual</div></div></body></html>";
    const char *path = "__freedom_negmargin.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_negmargin.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* visual = 50% of 1000 = 500; text = 1000 - (500 - 100) = 600. */
    assert_non_null(strstr(out, "w=600.0"));
    assert_non_null(strstr(out, "w=500.0"));
    unlink(path);
}

/* A flex item whose ONLY content is a nested flex container is still the WRAPPER: its declared
 * width, margins and padding are the wrapper's, not the nested container's. GitHub's hero
 * (`.visual{width:65%;margin-right:-10%}` > `.frame{display:flex;width:120%}`) took the frame's
 * box as the item, so the `flex:1` text beside it got 155 px where Firefox gives 368. */
static void test_dump_layout_flex_item_is_wrapper_around_nested_container(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0}"
        ".c{display:flex;width:1000px;padding:0 64px;box-sizing:border-box;gap:24px}"
        ".t{flex:1;background:#111}"
        ".v{width:65%;margin-right:-10%;background:#222}"
        ".f{width:120%;display:flex;position:relative;padding:8px;background:#333}"
        "</style></head><body><div class=\"c\"><div class=\"t\">text</div>"
        "<div class=\"v\"><div class=\"f\"><p>frame</p></div></div></div></body></html>";
    const char *path = "__freedom_nested_item.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_nested_item.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* wrapper = 65% of the 872 px content box = 566.8; text = 872 - 24 - 566.8 + 87.2 = 368.4 */
    assert_non_null(strstr(out, "w=368."));
    assert_non_null(strstr(out, "w=566."));
    unlink(path);
}

/* --- nested column max-content is the max, not the sum (box_engine.md) --- */

/* A one-item flex row holding a `flex-direction:column` card (blocked thumbnail
 * alt + title + badge) must size the card to its widest item (CSS Sizing 3
 * 5.1-5.2), not to the sum of all three: the sum capped to the row made every
 * jkanime card full-width (jkanime-tile probe 9.02, card 998px vs Firefox 660).
 * Row-direction nesting keeps the sum (locked by flex_badges_share_row). */
static void test_dump_layout_nested_column_takes_max(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0}"
        ".row{display:flex;flex-wrap:wrap;}"
        ".card{position:relative;display:flex;flex-direction:column;"
        "background:#fff;border:1px solid #ddd;}"
        ".card-body{flex:1 1 auto;min-height:1px;padding:1.25rem;"
        "display:flex;flex-direction:column;}"
        ".card-title{margin-bottom:.75rem;font-size:16px;}"
        "</style></head><body>"
        "<div class=\"row\">"
        "<div class=\"card\"><div class=\"card-body\">"
        "<img alt=\"Shingeki no Kyojin The Final Season Part 2\" width=\"200\" height=\"280\">"
        "<div class=\"card-title\">Shingeki no Kyojin The Final Season Part 2 "
        "Shingeki no Kyojin The Final Season Part 2</div>"
        "<span>TV - 24 min</span>"
        "</div></div></div></body></html>";
    const char *path = "__freedom_nestedcol.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_nestedcol.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);

    /* Every measured row width (the card's content rows carry an explicit w=)
     * stays under 800: the max item is the ~637px title, never the ~1015 sum. */
    int measured = 0;
    char *p = out;
    while ((p = strstr(p, " w=")) != NULL) {
        double w = 0.0;
        if (sscanf(p, " w=%lf", &w) == 1 && w > 1.0) {
            ++measured;
            assert_true(w < 800.0);
        }
        p += 3;
    }
    assert_true(measured > 0);

    unlink(path);
}

/* --- network policy --- */

static void test_rejects_http_url(void **state) {
    (void)state;
    char out[512];
    int rc;
    assert_int_equal(run_freedom("http://example.com", out, sizeof out, &rc), 0);
    assert_int_equal(rc, 1);
}

/* Phase R1: animation-duration triggers the animation pipeline and exports
 * as PNG without crash. The box with animation forms a stacking context and the
 * anim_duration flows through the full pipeline (CSS → page_view → IPC → paint). */
static void test_download_png_animation_renders(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        ".box{width:100px;height:60px;background:#00cc44;animation-duration:1s;}"
        "</style></head><body>"
        "<div class=\"box\">Anim</div>"
        "</body></html>";
    const char *path = "__freedom_anim_page.html";
    const char *png  = "__freedom_anim_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    /* Decode and verify the box area has non-white content (the pipeline
     * didn't silently drop the animated box). */
    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(px.width > 50 && px.height > 30);
    /* Sample a pixel inside the box (border area of the animated div). */
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[40 * (px.stride / 4) + 20];
    uint8_t g = (uint8_t)(pixel >> 8);
    /* The background is #00cc44 = green. Even with animation opacity modulation
     * (0→100), the box should contribute non-white color to the PNG. */
    assert_true(g > 50);   /* area is not all white — pipeline is wired */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* CSS 2.1 §14.2: the root <html> element's background-color propagates to the
 * canvas. A page with `html{background-color:#000900}` must paint the entire
 * content area dark green, not just text-run backgrounds. This test verifies
 * that a pixel in a "blank" area (far from any text row) is the dark green color
 * and not white (the old behaviour where only text rows got background fills). */
static void test_download_png_canvas_background_from_html(void **state) {
    (void)state;
    const char *html =
        "<html style=\"background-color:#000900;color:#18d818;\">"
        "<head><title>Canvas BG</title></head>"
        "<body style=\"margin:0;padding:0;\">"
        "<p style=\"margin:0;\">X</p>"
        "</body></html>";
    const char *path = "__freedom_canvas_bg.html";
    const char *png  = "__freedom_canvas_bg_out.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    /* Sample a pixel at (5, 5): near the top-left corner, well above the "X" text
     * row, in the blank canvas area. It must be dark green #000900 (R≈0, G≈9, B≈0),
     * not white (255,255,255) which would mean the canvas background was ignored. */
    assert_true(px.width > 5 && px.height > 5);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[5 * (px.stride / 4) + 5];
    uint8_t r = (uint8_t)(pixel >> 16), g = (uint8_t)(pixel >> 8), b = (uint8_t)pixel;
    (void)r; (void)b;
    assert_true(g >= 5 && g <= 15);   /* about 9, allow ±6 for rounding */
    assert_true(r < 30);               /* no red component — pure greenish-black */
    assert_true(b < 30);               /* no blue component */
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* Samples one pixel of a PNG exported from `html`. Writes the markup to a temp
 * file, runs the headless export with `extra` flags, decodes the result and hands
 * the (x, y) pixel back as r/g/b. Every Firefox-parity pixel test below shares it,
 * so they cannot drift on how the page is exported or how a pixel is read. */
static void sample_png_pixel(const char *html, const char *extra, const char *tag,
                             int x, int y, uint8_t *r, uint8_t *g, uint8_t *b) {
    char path[128], png[128];
    assert_true((size_t)snprintf(path, sizeof path, "__freedom_%s.html", tag) < sizeof path);
    assert_true((size_t)snprintf(png, sizeof png, "__freedom_%s_out.png", tag) < sizeof png);
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);

    char args[512];
    assert_true((size_t)snprintf(args, sizeof args, "%s --download-png=%s %s",
                                 extra, png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    assert_true(is_png_file(png));

    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);

    assert_true(x >= 0 && y >= 0);
    assert_true(px.width > (uint32_t)x && px.height > (uint32_t)y);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[(size_t)y * (px.stride / 4) + (size_t)x];
    *r = (uint8_t)(pixel >> 16); *g = (uint8_t)(pixel >> 8); *b = (uint8_t)pixel;
    img_pixels_free(&px);

    unlink(path);
    unlink(png);
}

/* A line closed because an inline <code> wrapped to the NEXT line keeps the background its
 * own fragments share (none): the <code>'s colour used to become a band across the whole
 * previous line (animate.style, every docs page with inline code). */
static void test_png_wrapped_inline_bg_no_band(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;width:390px;font:16px sans-serif;background:#fff}"
        "code{background:#ff0000}</style></head><body>"
        "<p style=\"margin:0\">After installing Animate.css, add the class "
        "<code>animate__animated</code> to an element</p></body></html>";
    uint8_t r = 0, g = 0, b = 0;
    sample_png_pixel(html, "--author-css", "wrapband", 385, 10, &r, &g, &b);
    assert_true(r > 200 && g > 200 && b > 200);   /* end of line 1: page white, not red */
}

/* A mask moves with the transform of the box that declares it and of those around it, `em` in the
 * transform is the element's own, and a descendant sees the same moved mask (= Firefox). */
static void test_png_mask_moves_with_transform(void **state) {
    (void)state;
    static const char HEAD[] = "<!DOCTYPE html><style>body{margin:0;background:#fff;font:30px sans-serif}"
        ".m{width:40px;height:40px;background:#f00;mask:linear-gradient(#000,#000)}</style>";
    static const struct { const char *body; int x, y, red; } T[] = {
        { "<div class=m style='transform:translateY(1em)'></div>", 20, 65, 1 },
        { "<div class=m style='transform:translateY(1em)'></div>", 20, 25, 0 },
        { "<div class=m style='position:absolute;transform:translate(60px,0)'></div>", 95, 20, 1 },
        { "<div style='transform:translateX(60px)'><div class=m></div></div>", 95, 20, 1 },
        { "<div class=m style='transform:translateX(60px);background:none'><div style='background:#f00;"
          "width:40px;height:20px'></div></div>", 95, 10, 1 },
    };
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        char html[1024];
        assert_true((size_t)snprintf(html, sizeof html, "%s%s", HEAD, T[i].body) < sizeof html);
        uint8_t r = 0, g = 0, b = 0;
        sample_png_pixel(html, "--author-css", "maskmove", T[i].x, T[i].y, &r, &g, &b);
        if ((r > 200 && g < 60 && b < 60) != T[i].red) fail_msg("case %zu: %u %u %u", i, r, g, b);
    }
}

/* An inline-block WITH TEXT that opens a line stays on it when the line goes on (a badge
 * before its label): one line, so the green block below starts right under it. It used to
 * be laid out as a block and the label dropped to a second line. */
static void test_png_leading_inline_block_shares_line(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;font:16px sans-serif;background:#fff}"
        ".b{display:inline-block;padding:0 4px;background:#0000ff;color:#fff}"
        ".g{height:20px;background:#00ff00}</style></head><body>"
        "<div><span class=\"b\">972</span> likes</div><div class=\"g\"></div></body></html>";
    uint8_t r = 0, g = 0, b = 0;
    sample_png_pixel(html, "--author-css", "leadib", 300, 30, &r, &g, &b);
    assert_true(r < 60 && g > 200 && b < 60);   /* y=30 is already the green block */
}

/* A floating label inside a z-index:1 card centred by an out-of-flow wrapper paints in the card's
 * stacking context, over its background: it was painted before the card, which covered it. */
static void test_png_label_paints_over_its_card(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;background:#fff}.o{position:absolute;left:0;top:0;width:300px;height:200px}"
        ".c{position:relative;z-index:1;background:#eee;height:100px}"
        "span{position:absolute;left:20px;top:20px;width:40px;height:20px;background:#ff0000}</style></head>"
        "<body><div class=\"o\"><div class=\"c\">a<span></span></div></div></body></html>";
    uint8_t r = 0, g = 0, b = 0;
    sample_png_pixel(html, "--author-css", "cardlabel", 40, 30, &r, &g, &b);
    assert_true(r > 200 && g < 60 && b < 60);
}

/* Firefox parity: a text row inside a box whose background is a GRADIENT (or an
 * image) must not repaint an OUTER ancestor's flat background behind its glyphs.
 *
 * The flat render model gives each row the nearest ancestor background so a
 * block's colour shows behind its text. A gradient sets no flat colour, so the
 * walk used to sail past the gradient box and pick up <body>'s colour -- painting
 * an opaque band of the PAGE background on top of the gradient the box had just
 * drawn. Every gradient hero on the modern web lost its text band to it. */
static void test_download_png_gradient_box_text_keeps_gradient(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;background:#ff0000;}"
        ".hero{padding:40px;background:linear-gradient(#0000ff,#0000ff);}"
        ".hero h1{color:#ffffff;margin:0;}"
        "</style></head><body>"
        "<div class=\"hero\"><h1>Build faster</h1></div>"
        "</body></html>";
    uint8_t r = 0, g = 0, b = 0;
    /* (900, 85): inside the hero box, on the heading's row band, far to the right
     * of the glyphs -- so only a background can own the pixel. */
    sample_png_pixel(html, "--author-css", "gradrow", 900, 85, &r, &g, &b);
    assert_true(b > 200);   /* the hero's gradient */
    assert_true(r < 60);    /* not the page's red background repainted on top */
}

/* Firefox parity: a flex container's own background is ONE band across the
 * container, not one rectangle per item.
 *
 * A `display:flex; justify-content:space-between` header whose items carry no box
 * of their own left both items pointing at the CONTAINER's box as their "item root
 * box", so the painter drew the header's dark background twice -- once behind each
 * item, with the page showing through the gap between them. */
static void test_download_png_flex_container_paints_one_band(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;}"
        "header{display:flex;justify-content:space-between;padding:20px;background:#0000ff;}"
        "</style></head><body>"
        "<header><strong>Acme</strong><nav>Docs</nav></header>"
        "</body></html>";
    uint8_t r = 0, g = 0, b = 0;
    /* (500, 25): the middle of the header band, between the two items. */
    sample_png_pixel(html, "--author-css", "flexband", 500, 25, &r, &g, &b);
    assert_true(b > 200);            /* the container's band reaches the middle */
    assert_true(r < 60 && g < 60);   /* not the white page showing through */
}

/* Firefox parity: `display:inline-block` shrink-wraps to its content and is placed
 * by the parent's text-align, instead of opening a full-width block box.
 *
 * A centred call-to-action button used to paint as a full-page-width bar. */
static void test_download_png_inline_block_shrinks_and_centers(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        "body{margin:0;padding:0;text-align:center;}"
        ".btn{display:inline-block;padding:12px 28px;background:#0000ff;color:#ffffff;}"
        "</style></head><body>"
        "<div><a class=\"btn\" href=\"#\">Get started</a></div>"
        "</body></html>";
    uint8_t r = 0, g = 0, b = 0;
    /* (980, 45): the far right of the button's row, vertically at its middle. A
     * shrink-wrapped button never reaches it; a full-width block box would paint
     * it blue. */
    sample_png_pixel(html, "--author-css", "iblockw", 980, 45, &r, &g, &b);
    assert_true(!(b > 200 && r < 60 && g < 60));   /* not the button's blue */
    /* ... and the button itself is centred, so the middle of the row IS blue. */
    uint8_t r2 = 0, g2 = 0, b2 = 0;
    sample_png_pixel(html, "--author-css", "iblockc", 500, 45, &r2, &g2, &b2);
    assert_true(b2 > 200);
    assert_true(r2 < 60 && g2 < 60);
}

/* Inline <svg> paints its geometry (spec/svg_render.md). Three things at once:
 * the shape reaches the screen through the whole pipeline (page_view run -> IPC
 * codec -> render_doc block -> Cairo painter), it is NOT gated by the images
 * capability (an inline SVG names no resource, so there is no fetch to gate), and
 * its markup never leaks into the page as prose. */
static void test_download_png_inline_svg_paints_shapes(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0}</style></head><body>"
        "<svg width=\"200\" height=\"100\" viewBox=\"0 0 200 100\">"
        "<rect x=\"0\" y=\"0\" width=\"200\" height=\"100\" fill=\"#0000ff\"/>"
        "</svg></body></html>";
    uint8_t r = 0, g = 0, b = 0;
    /* (100, 60): inside the rect. No --images flag: inline SVG must paint anyway. */
    sample_png_pixel(html, "--author-css", "svgrect", 100, 60, &r, &g, &b);
    assert_true(b > 200);
    assert_true(r < 60 && g < 60);
}

/* A <path> with a fill reaches the painter, and an element that could name a
 * resource is dropped instead: the same page carries an <image> pointing at a
 * remote URL, which must contribute nothing. */
static void test_download_png_inline_svg_path_and_drops_image(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>body{margin:0;padding:0}</style></head><body>"
        "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\">"
        "<image href=\"https://tracker.example/p.png\" x=\"0\" y=\"0\" width=\"200\" height=\"200\"/>"
        "<path d=\"M 0 0 L 200 0 L 200 200 L 0 200 Z\" fill=\"#00ff00\"/>"
        "</svg></body></html>";
    uint8_t r = 0, g = 0, b = 0;
    sample_png_pixel(html, "--author-css", "svgpath", 100, 100, &r, &g, &b);
    assert_true(g > 200);
    assert_true(r < 60 && b < 60);
}

/* --dump-timings prints the pure pt_ accumulator (Fase 0): one line per
 * measured stage, enum order. Fail-closed: without the flag no stage= line. */
static void test_dump_timings_prints_stages(void **state) {
    (void)state;
    const char *html =
        "<html><head><title>T</title></head><body><p>hi</p></body></html>";
    const char *path = "__freedom_dumptimings.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);

    char out[8192];
    int rc;
    char args[256];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --dump-timings %s", path) < sizeof args);
    assert_int_equal(run_freedom(args, out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "stage=ipc"));
    assert_non_null(strstr(out, "stage=rd_build"));

    unlink(path);
}

/* --- suite --- */


/* A shrink-to-fit item whose content is a nested container (github's tab pill):
 * (1) the container's enclosing box is not the item's own box, (2) a width:100%
 * wrapper inside is cyclic and measures as auto, (3) min-width floors it. Firefox:
 * a 3 x 104px pill centred, not a full-width bar. */
static void test_dump_layout_shrink_pill_nested_container(void **state) {
    (void)state;
    const char *html =
        "<html><head><style>"
        ".w{display:flex;flex-direction:column;align-items:center}"
        ".c{display:flex;border:1px solid #000}.t{width:100%;padding:8px}"
        ".b{min-width:104px;padding:8px 16px}"
        "</style></head><body><div class=\"w\"><div class=\"c\"><div class=\"t\">"
        "<button class=\"b\">Code</button><button class=\"b\">Plan</button>"
        "<button class=\"b\">Collab</button></div></div></div></body></html>";
    const char *path = "__freedom_pill.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_pill.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* The pill's box (the widest) is about 3*104 + 2*8 + 2, centred. */
    double maxw = 0.0, x_at = -1.0;
    for (char *p = out; (p = strstr(p, "box[")) != NULL; p += 4) {
        double x = 0.0, wv = 0.0;
        char *xp = strstr(p, " x="), *wp = strstr(p, " w=");
        if (xp && wp && sscanf(xp, " x=%lf", &x) == 1 && sscanf(wp, " w=%lf", &wv) == 1 && wv > maxw) {
            maxw = wv; x_at = x;
        }
    }
    assert_true(maxw > 320.0 && maxw < 340.0);
    assert_true(x_at > 300.0);
    unlink(path);
}


/* A native form control is an inline-block atom of its line (HTML Rendering 15.5):
 * "Name: <input> more" is ONE line, as in Firefox, not three stacked rows. */
static void test_dump_layout_inline_input_shares_line(void **state) {
    (void)state;
    const char *html = "<html><body><p>Name: <input placeholder=\"x\"> and more text.</p>"
                       "</body></html>";
    const char *path = "__freedom_inlinput.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_inlinput.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "nrow=1 "));
    unlink(path);
}

/* An inline <svg> followed by text inside a flex item is an atom of the item's
 * line (CSS 2.1 9.2.2), and the item's max-content width counts it: two items,
 * one line each. Before tanda 45 the icon took a row and the text another. */
static void test_dump_layout_flex_item_inline_svg_shares_line(void **state) {
    (void)state;
    const char *html = "<html><body><ul style=\"display:flex;list-style:none\">"
                       "<li><a href=\"#\" style=\"display:block\"><svg viewBox=\"0 0 24 24\" "
                       "style=\"width:30px;height:30px\"><circle cx=\"12\" cy=\"12\" r=\"8\"/>"
                       "</svg> join one</a></li><li>use two</li></ul></body></html>";
    const char *path = "__freedom_itemsvg.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_itemsvg.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "nrow=2 "));
    unlink(path);
}

/* An out-of-flow run inside a flex item takes no width in the container's max-content
 * measurement. A nav link carrying a visually-hidden "1 of 9" label (position:absolute,
 * 1px) added its text to the nested container's basis, so the menu measured ~150px too
 * wide and squeezed its neighbour: "Log in" wrapped onto two lines. Four rows (three
 * links + one label) means nothing wrapped. */
static void test_dump_layout_oof_label_does_not_widen_nested_container(void **state) {
    (void)state;
    const char *html =
        "<!DOCTYPE html><html><head><style>"
        "*{box-sizing:border-box}body{margin:0;font:16px sans-serif}"
        ".w{display:flex;justify-content:space-between;width:210px}"
        ".m{display:block;margin:0 auto}"
        "ul{margin:0;padding:0;list-style:none;display:flex;flex-flow:wrap}"
        ".l{display:flex;padding:0 4px;text-decoration:none}"
        ".sr{position:absolute;width:1px;height:1px;overflow:hidden;white-space:nowrap}"
        ".b{padding:0 4px}"
        "</style></head><body><div class=\"w\"><div class=\"m\"><ul>"
        "<li><a class=\"l\" href=\"#\">One<span class=\"sr\">1 of 9 hidden</span></a></li>"
        "<li><a class=\"l\" href=\"#\">Two<span class=\"sr\">2 of 9 hidden</span></a></li>"
        "<li><a class=\"l\" href=\"#\">Six<span class=\"sr\">3 of 9 hidden</span></a></li>"
        "</ul></div><div class=\"b\">Log in</div></div></body></html>";
    const char *path = "__freedom_oflabel.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[16384];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_oflabel.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    const char *nr = strstr(out, "nrow=");
    assert_non_null(nr);
    int rows = atoi(nr + 5);
    assert_int_equal(rows, 4);
    unlink(path);
}

/* A <br> that begins a line leaves an empty line box (CSS 2.1 9.4.2): block,
 * empty line, text = three rows. */
static void test_dump_layout_br_after_block_is_a_line(void **state) {
    (void)state;
    const char *html = "<html><body><div><div>a</div><br>b</div></body></html>";
    const char *path = "__freedom_brline.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_brline.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "nrow=3 "));
    unlink(path);
}

/* A flex item is a formatting context: the margins of the blocks inside it
 * collapse between themselves and stay inside it; the container takes none of
 * them. Firefox: a at 17, b at 56, the item 96 tall, c at 112. */
static void test_dump_layout_flex_item_contains_block_margins(void **state) {
    (void)state;
    const char *html = "<html><body style=\"margin:0\"><div style=\"display:flex\">"
                       "<div style=\"border:1px solid\"><p>a</p><p>b</p></div></div>"
                       "<p>c</p></body></html>";
    const char *path = "__freedom_itemmargins.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_itemmargins.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "row[0] top=17.0 "));
    assert_non_null(strstr(out, "row[1] top=56.0 "));
    assert_non_null(strstr(out, "row[2] top=112.0 "));
    assert_non_null(strstr(out, "h=96.0"));
    unlink(path);
}

/* A single-line flex container with a definite height centres its item in it
 * (Flexbox 9.4 step 15), and the content after it starts below that height --
 * also when the container sits inside a wrapping item with more content. */
static void test_dump_layout_flex_definite_height_centres_item(void **state) {
    (void)state;
    const char *html = "<html><body style=\"margin:0\"><div style=\"display:flex;flex-wrap:wrap\">"
                       "<div style=\"width:100%\"><div style=\"display:flex;align-items:center;"
                       "height:300px;background:#eee\"><div>L</div></div><div>after</div>"
                       "</div></div></body></html>";
    const char *path = "__freedom_flexcenter.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_flexcenter.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    /* 16px text: a 23px line centred in 300 -> 138.5; "after" at 300. */
    assert_non_null(strstr(out, "row[0] top=138.5 "));
    assert_non_null(strstr(out, "row[1] top=300.0 "));
    unlink(path);
}

/* A text colour's alpha blends the glyphs with what is under them (CSS Color 4
 * 5.1): rgba(255,0,0,.4) over white paints (255,153,153), not opaque red. */
static void test_download_png_text_color_alpha_blends(void **state) {
    (void)state;
    const char *html = "<html><body style=\"margin:0\"><p style=\"margin:0;font-size:80px;"
                       "line-height:1;color:rgba(255,0,0,.4)\">\xE2\x96\x88\xE2\x96\x88</p>"
                       "<p>filler</p></body></html>";
    const char *path = "__freedom_textalpha.html";
    const char *png = "__freedom_textalpha.png";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    (void)unlink(png);
    char args[512];
    assert_true((size_t)snprintf(args, sizeof args,
                 "--author-css --download-png=%s %s", png, path) < sizeof args);
    int rc = -1;
    assert_int_equal(run_freedom_raw(args, &rc), 0);
    assert_int_equal(rc, 0);
    size_t len = 0;
    uint8_t *bytes = read_file_all(png, &len);
    assert_non_null(bytes);
    img_pixels px;
    assert_int_equal(img_decode(bytes, len, &px), IMG_OK);
    free(bytes);
    assert_true(px.width > 60 && px.height > 50);
    uint32_t pixel = ((const uint32_t *)(const void *)px.data)[40 * (px.stride / 4) + 30];
    uint8_t r = (uint8_t)(pixel >> 16), g = (uint8_t)(pixel >> 8), b = (uint8_t)pixel;
    assert_true(r >= 250);
    assert_true(g >= 145 && g <= 160);
    assert_true(b >= 145 && b <= 160);
    img_pixels_free(&px);
    unlink(png);
    unlink(path);
}

/* A UA margin is in em of the block's COMPUTED font-size: `p{margin:1em 0}` on
 * 30px text is 30px (Firefox: the second paragraph 70px below the first). */
static void test_dump_layout_ua_margin_scales_with_font_size(void **state) {
    (void)state;
    const char *html = "<!doctype html><html><body style=\"margin:0;font-size:30px;line-height:40px\">"
                       "<p>a</p><p>b</p></body></html>";
    const char *path = "__freedom_uaem.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_uaem.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "row[0] top=30.0 "));
    assert_non_null(strstr(out, "row[1] top=100.0 "));
    unlink(path);
}

/* justify-self / justify-items place a grid item in its area at its content
 * width (Firefox: "center" 48px at x 176 in a 400px column). */
static void test_dump_layout_grid_justify_self(void **state) {
    (void)state;
    const char *html = "<html><head><style>body{margin:0;font:16px sans-serif}"
                       ".g{display:grid;grid-template-columns:400px 400px}"
                       ".g div{background:#9cf}.c{justify-self:center}"
                       ".h{display:grid;grid-template-columns:400px;justify-items:end}"
                       ".h div{background:#fc9}</style></head><body>"
                       "<div class=\"g\"><div class=\"c\">center</div><div>stretch</div></div>"
                       "<div class=\"h\"><div>end</div></div></body></html>";
    const char *path = "__freedom_jself.html";
    FILE *f = fopen(path, "w");
    assert_non_null(f);
    assert_int_equal(fwrite(html, 1, strlen(html), f), strlen(html));
    fclose(f);
    char out[8192];
    int rc;
    assert_int_equal(run_freedom("--author-css --dump-layout __freedom_jself.html",
                                 out, sizeof out, &rc), 0);
    assert_int_equal(rc, 0);
    assert_non_null(strstr(out, "x=176.0 top=0.0 w=48.0"));
    assert_non_null(strstr(out, "x=400.0 top=0.0 w=400.0"));
    assert_non_null(strstr(out, "x=371.2 top=23.0 w=28.8"));
    unlink(path);
}

/* CSS Text 3 5.5: the breaks of `overflow-wrap: break-word` do not count in the min-content width, so a
 * table column keeps its longest word (Wikipedia's navbox headers stood one letter per line); those of
 * `anywhere` do, unless the text does not wrap at all. */
static void test_table_column_keeps_its_longest_word(void **state) {
    (void)state;
#define WB_PAGE(css) "<!DOCTYPE html><style>body{margin:0}table{border-spacing:0;width:100%}td{width:100%}" \
        "th{width:1%;" css "}</style><table><tr><th>Proprietary</th><td>one</td></tr></table>"
    static const struct { const char *html; int one_line; } T[] = {
        { WB_PAGE(""), 1 }, { WB_PAGE("overflow-wrap:break-word"), 1 },
        { WB_PAGE("overflow-wrap:anywhere"), 0 }, { WB_PAGE("overflow-wrap:anywhere;white-space:nowrap"), 1 },
    };
#undef WB_PAGE
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        char out[8192];
        dump_layout_of(T[i].html, "__freedom_wrapmin.html", out, sizeof out);
        int rows = 0;
        for (const char *p = out; (p = strstr(p, "row[")) != NULL; ++p) ++rows;
        if ((rows == 2) != T[i].one_line) fail_msg("case %zu: %d rows", i, rows);
    }
}

/* The panes of an application: an item that is a scroll container ends up shorter than its content
 * where its container has a definite height, in a row, a column, a column in a row, under a
 * max-height and in a grid (Flexbox 4.5 and 9.7, Grid 6.6). */
static void test_scrolling_pane_takes_what_is_left(void **state) {
    (void)state;
#define PANE "<div class=p><div style='height:900px;background:#eee'>x</div></div>"
#define BAR "<div class=b>bar</div>"
#define SHELL(css, body) "<!DOCTYPE html><style>body{margin:0}.b{height:40px;background:#cde;flex:none}" \
        ".p{background:#ffe;overflow:auto}" css "</style>" body
    static const struct { const char *html; const char *box; } T[] = {
        { SHELL(".c{display:flex;flex-direction:column;height:300px}.p{flex:1}", "<div class=c>" BAR PANE BAR "</div>"),
          "top=40.0 w=1000.0 h=220.0" },
        { SHELL(".c{display:flex;height:300px}.p{flex:1}", "<div class=c>" PANE "</div>"), "top=0.0 w=1000.0 h=300.0" },
        { SHELL(".r{display:flex;height:300px}.c{flex:1;display:flex;flex-direction:column}.p{flex:1}",
                "<div class=r><div class=c>" BAR PANE BAR "</div></div>"), "top=40.0 w=1000.0 h=220.0" },
        { SHELL(".c{display:flex;flex-direction:column;max-height:200px}", "<div class=c>" BAR PANE BAR "</div>"),
          "top=40.0 w=1000.0 h=120.0" },
        { SHELL(".c{display:grid;grid-template-rows:auto 1fr auto;height:300px}", "<div class=c>" BAR PANE BAR "</div>"),
          "top=40.0 w=1000.0 h=220.0" },
        { SHELL(".c{display:grid;height:300px}", "<div class=c>" PANE "</div>"), "top=0.0 w=1000.0 h=300.0" },
    };
#undef SHELL
#undef BAR
#undef PANE
    for (size_t i = 0; i < sizeof T / sizeof *T; ++i) {
        char out[8192];
        dump_layout_of(T[i].html, "__freedom_pane.html", out, sizeof out);
        if (strstr(out, T[i].box) == NULL) fail_msg("case %zu: no box %s in\n%s", i, T[i].box, out);
        if (strstr(out, "total_h=900") != NULL) fail_msg("case %zu: the page grew", i);
    }
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_scrolling_pane_takes_what_is_left),
        cmocka_unit_test(test_table_column_keeps_its_longest_word),
        cmocka_unit_test(test_dump_layout_grid_justify_self),
        cmocka_unit_test(test_dump_layout_rail_with_nested_float_sits_beside),
        cmocka_unit_test(test_float_leaves_the_flow_where_it_was),
        cmocka_unit_test(test_nowrap_items_break_at_the_space_between_them),
        cmocka_unit_test(test_flex_item_width_ignores_its_absolute_dot),
        cmocka_unit_test(test_dump_layout_float_items_hold_inner_padding),
        cmocka_unit_test(test_dump_layout_nested_float_navs_share_a_line),
        cmocka_unit_test(test_dump_layout_fixed_header_float_navs),
        cmocka_unit_test(test_dump_layout_float_counts_icon_atom),
        cmocka_unit_test(test_download_png_negz_paints_above_owner_background),
        cmocka_unit_test(test_dump_layout_ua_margin_scales_with_font_size),
        cmocka_unit_test(test_download_png_text_color_alpha_blends),
        cmocka_unit_test(test_dump_layout_flex_item_contains_block_margins),
        cmocka_unit_test(test_dump_layout_flex_definite_height_centres_item),
        cmocka_unit_test(test_dump_layout_flex_item_inline_svg_shares_line),
        cmocka_unit_test(test_dump_layout_br_after_block_is_a_line),
        cmocka_unit_test(test_dump_layout_inline_input_shares_line),
        cmocka_unit_test(test_dump_layout_oof_label_does_not_widen_nested_container),
        cmocka_unit_test(test_dump_layout_shrink_pill_nested_container),
        cmocka_unit_test(test_help),
        cmocka_unit_test(test_version),
        cmocka_unit_test(test_no_args),
        cmocka_unit_test(test_local_html),
        cmocka_unit_test(test_examples_all_export_png),
        cmocka_unit_test(test_nested_flips_paint_upright),
        cmocka_unit_test(test_opacity_applies_once),
        cmocka_unit_test(test_table_cells_align_vertically),
        cmocka_unit_test(test_headless_js_measures_real_geometry),
        cmocka_unit_test(test_headless_intersection_observer_reveals_visible_only),
        cmocka_unit_test(test_download_png_svg_in_button_stays_in_its_box),
        cmocka_unit_test(test_download_png_overflow_clips_at_padding_box),
        cmocka_unit_test(test_download_png_background_clip_content_and_padding_box),
        cmocka_unit_test(test_png_wrapped_inline_bg_no_band),
        cmocka_unit_test(test_png_mask_moves_with_transform),
        cmocka_unit_test(test_png_leading_inline_block_shares_line),
        cmocka_unit_test(test_png_label_paints_over_its_card),
        cmocka_unit_test(test_headless_timer_navigation_followed),
        cmocka_unit_test(test_local_form_renders_inputs),
        cmocka_unit_test(test_missing_file),
        cmocka_unit_test(test_download_pdf_local),
        cmocka_unit_test(test_download_pdf_requires_path),
        cmocka_unit_test(test_download_png_local),
        cmocka_unit_test(test_pre_leading_spaces_indent_ink),
        cmocka_unit_test(test_grid_item_nested_box_keeps_padding),
        cmocka_unit_test(test_fit_content_grid_is_track_wide_and_centered),
        cmocka_unit_test(test_line_height_leading_is_split_above_and_below),
        cmocka_unit_test(test_inline_horizontal_padding_spaces_neighbours),
        cmocka_unit_test(test_inline_box_paints_padding_around_text),
        cmocka_unit_test(test_download_png_images_local),
        cmocka_unit_test(test_download_png_negative_zindex_paints_behind_inflow),
        cmocka_unit_test(test_download_png_group_opacity_blends_with_background),
        cmocka_unit_test(test_download_png_absolute_shrinks_and_anchors_right),
        cmocka_unit_test(test_download_png_inflow_opacity_blends_box_and_row_together),
        cmocka_unit_test(test_download_png_line_height_zero_does_not_shrink_line),
        cmocka_unit_test(test_absolute_font_size_lands_exact),
        cmocka_unit_test(test_absolute_span_honours_right_bottom),
        cmocka_unit_test(test_download_png_nested_flex_lays_out_on_one_row),
        cmocka_unit_test(test_download_png_inline_block_flows_in_line),
        cmocka_unit_test(test_heading_colour_matches_body_text),
        cmocka_unit_test(test_author_can_unbold_a_heading),
        cmocka_unit_test(test_author_font_size_on_heading_replaces_ua_scale),
        cmocka_unit_test(test_inline_run_boundary_does_not_invent_space),
        cmocka_unit_test(test_inline_run_boundary_collapses_runs_of_space),
        cmocka_unit_test(test_download_png_inline_replaced_share_row),
        cmocka_unit_test(test_download_png_replaced_pct_width),
        cmocka_unit_test(test_download_png_broken_image_keeps_row_order),
        cmocka_unit_test(test_download_png_webfont_shapes),
        cmocka_unit_test(test_download_png_mix_blend_multiply_uses_cairo_operator),
        cmocka_unit_test(test_download_png_transform_translate_moves_paint_position),
        cmocka_unit_test(test_download_png_transform_rotate_changes_paint_shape),
        cmocka_unit_test(test_download_png_transform_scale_grows_around_center),
        cmocka_unit_test(test_download_png_animation_renders),
        cmocka_unit_test(test_download_png_canvas_background_from_html),
        cmocka_unit_test(test_download_png_gradient_box_text_keeps_gradient),
        cmocka_unit_test(test_download_png_flex_container_paints_one_band),
        cmocka_unit_test(test_download_png_inline_block_shrinks_and_centers),
        cmocka_unit_test(test_download_png_inline_svg_paints_shapes),
        cmocka_unit_test(test_download_png_inline_svg_path_and_drops_image),
        cmocka_unit_test(test_download_png_requires_path),
        cmocka_unit_test(test_dump_console_shows_output_and_error),
        cmocka_unit_test(test_no_dump_console_without_flag),
        cmocka_unit_test(test_dump_dom_prints_render_tree),
        cmocka_unit_test(test_dump_timings_prints_stages),
        cmocka_unit_test(test_dump_layout_no_wrapper_fragmentation),
        cmocka_unit_test(test_dump_layout_abspos_static_in_flex),
        cmocka_unit_test(test_dump_layout_float_nested_inline_block_row),
        cmocka_unit_test(test_dump_layout_oof_subtree_real_layout),
        cmocka_unit_test(test_dump_layout_flex_item_sibling_boxes),
        cmocka_unit_test(test_dump_layout_flex_row_item_vmargin),
        cmocka_unit_test(test_dump_layout_oof_sibling_keeps_row_width),
        cmocka_unit_test(test_as_host_uses_the_gui_derivation),
        cmocka_unit_test(test_dump_layout_two_auto_floats_shrink_to_fit),
        cmocka_unit_test(test_dump_layout_deferred_float_column_shrinks_to_content),
        cmocka_unit_test(test_dump_layout_float_band_keeps_wrapper_width),
        cmocka_unit_test(test_dump_layout_sticky_footer),
        cmocka_unit_test(test_dump_layout_nested_padded_item_opens_once),
        cmocka_unit_test(test_dump_layout_float_pct_widths_resolve_once),
        cmocka_unit_test(test_dump_layout_inline_block_row_baseline),
        cmocka_unit_test(test_dump_layout_empty_inline_block_atom_shares_line),
        cmocka_unit_test(test_dump_layout_relative_offset_moves_content),
        cmocka_unit_test(test_dump_layout_inline_abs_static_position_on_line),
        cmocka_unit_test(test_dump_layout_bounded_wrapper_around_lone_right_float),
        cmocka_unit_test(test_dump_layout_aspect_ratio_frame_with_absolute_child),
        cmocka_unit_test(test_dump_layout_nested_float_pct_is_share_of_outer),
        cmocka_unit_test(test_dump_layout_inline_block_heading_keeps_author_margin),
        cmocka_unit_test(test_dump_layout_root_box_survives_replaced_run),
        cmocka_unit_test(test_dump_layout_float_two_columns),
        cmocka_unit_test(test_dump_layout_float_holding_floats_beside_sibling_float),
        cmocka_unit_test(test_dump_layout_empty_auto_float_has_zero_width),
        cmocka_unit_test(test_dump_layout_declared_width_around_a_flex_overflows),
        cmocka_unit_test(test_dump_layout_pulled_rail_single_margin),
        cmocka_unit_test(test_dump_layout_table_grows_to_its_columns),
        cmocka_unit_test(test_dump_layout_float_table_holding_a_float),
        cmocka_unit_test(test_dump_layout_list_indent_without_author_css),
        cmocka_unit_test(test_dump_layout_flex_badges_share_row),
        cmocka_unit_test(test_dump_layout_row_nested_in_column),
        cmocka_unit_test(test_dump_layout_flex_auto_margin_push_right),
        cmocka_unit_test(test_dump_layout_flex_item_negative_margin_widens_sibling),
        cmocka_unit_test(test_dump_layout_flex_item_is_wrapper_around_nested_container),
        cmocka_unit_test(test_download_png_positioned_overflow_clips_own_content),
        cmocka_unit_test(test_dump_layout_band_flushes_line_before_clear),
        cmocka_unit_test(test_dump_layout_line_opening_image_is_inline),
        cmocka_unit_test(test_dump_layout_container_inside_float),
        cmocka_unit_test(test_dump_layout_margin_before_container_in_wrapper),
        cmocka_unit_test(test_dump_layout_inline_box_second_run_stays),
        cmocka_unit_test(test_dump_layout_nested_column_takes_max),
        cmocka_unit_test(test_dump_layout_total_h_covers_overflowing_content),
        cmocka_unit_test(test_dump_layout_nested_table_inside_item_box),
        cmocka_unit_test(test_dump_layout_pulled_float_stays_below_closed_bar),
        cmocka_unit_test(test_dump_layout_oof_after_float_bar_keeps_its_box),
        cmocka_unit_test(test_dump_layout_table_cells_do_not_reopen_wrappers),
        cmocka_unit_test(test_download_png_degenerate_transform_paints_rest),
        cmocka_unit_test(test_download_png_overflow_cell_clip_not_shifted),
        cmocka_unit_test(test_rejects_http_url),
    };
    int rc = cmocka_run_group_tests(tests, NULL, NULL);
    cleanup_files();
    return rc;
}
