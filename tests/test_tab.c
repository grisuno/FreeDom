#define _DEFAULT_SOURCE
/*
 * TDD suite for tab (Hito 5 - long-lived per-tab worker + JS in the child).
 *
 * tab_open forks a Landlock+seccomp-confined child internally; these tests run
 * in the parent and drive the child over the private pipe protocol. The parent
 * surviving hostile/binary input and a killed child is itself the isolation
 * guarantee.
 *
 * RED state until src/tab.c exists: this links and fails on purpose.
 *
 * Build: make test   ;   ASan: make asan
 */

#define _POSIX_C_SOURCE 200809L

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <poll.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <cmocka.h>

#include "css.h"
#include "dbg_core.h"
#include "tab.h"
#include "media_frames.h"
#include "media_pcm.h"
#include "tiny_mp4.h"
#include "anchor.h"
#include "freedom_config.h"
#include "css_import.h"
#include "url.h"
#include "js_geom.h"
#include "web_storage.h"

#define CSS_FONT_PCT (CSS_FONT_ONE / 100)   /* one percent of a font-size */

static const char HTML[] =
    "<!DOCTYPE html><html><head><title>Isolated</title></head>"
    "<body><div id=\"main\" class=\"box\"><p>Hola</p>"
    "<script>steal_cookies()</script>"
    "<p onclick=\"evil()\">mundo</p></div></body></html>";

/* --- a confined worker fixture shared by the binding tests --- */

typedef struct fixture { tab *t; } fixture;

static int setup_loaded(void **state) {
    fixture *f = (fixture *)calloc(1, sizeof *f);
    if (f == NULL) return -1;
    if (tab_open(&f->t) != TAB_OK) return -1;
    tab_page p;
    if (tab_load(f->t, HTML, sizeof HTML - 1, &p) != TAB_OK) return -1;
    tab_page_free(&p);
    *state = f;
    return 0;
}

static int teardown(void **state) {
    fixture *f = (fixture *)*state;
    if (f != NULL) {
        tab_close(f->t);
        free(f);
    }
    return 0;
}

/* Evaluates js and asserts the (non-exception) string result. */
static void expect_eval(tab *t, const char *js, const char *expected) {
    tab_eval_result r;
    assert_int_equal(tab_eval(t, js, strlen(js), &r), TAB_OK);
    assert_int_equal(r.is_exception, 0);
    assert_non_null(r.value);
    assert_string_equal(r.value, expected);
    tab_eval_result_free(&r);
}


/* WebGL (spec/webgl.md): a trusted page draws through the tab's GPU process; the pixels come back
 * by readPixels and by the canvas itself (drawImage of the WebGL canvas into a 2D one). Without
 * WebGL served, or on an untrusted page, getContext('webgl') is null. */
static const char WEBGL_PAGE[] =
    "<canvas id=c width=8 height=8></canvas><script>"
    "var R='none'; var gl=document.getElementById('c').getContext('webgl');"
    "if(gl){ function sh(t,s){ var x=gl.createShader(t); gl.shaderSource(x,s); gl.compileShader(x); return x; }"
    " var p=gl.createProgram(); gl.attachShader(p,sh(gl.VERTEX_SHADER,'attribute vec2 a; void main(){ gl_Position=vec4(a,0.0,1.0); }'));"
    " gl.attachShader(p,sh(gl.FRAGMENT_SHADER,'precision mediump float; uniform vec4 col; void main(){ gl_FragColor=col; }'));"
    " gl.linkProgram(p); var linked=gl.getProgramParameter(p,gl.LINK_STATUS); gl.useProgram(p);"
    " var b=gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER,b); gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,1,-1,-1,1]),gl.STATIC_DRAW);"
    " var a=gl.getAttribLocation(p,'a'); gl.enableVertexAttribArray(a); gl.vertexAttribPointer(a,2,gl.FLOAT,false,0,0);"
    " gl.uniform4f(gl.getUniformLocation(p,'col'),1,0,0,1); gl.clearColor(0,0,1,1); gl.clear(gl.COLOR_BUFFER_BIT); gl.drawArrays(gl.TRIANGLES,0,3);"
    " var px=new Uint8Array(4*64); gl.readPixels(0,0,8,8,gl.RGBA,gl.UNSIGNED_BYTE,px);"
    " R=[linked, gl.getError(), String(gl), gl.getParameter(gl.VENDOR), px[0]>200&&px[2]<60, px[4*63+2]>200&&px[4*63]<60].join(','); }"
    "</script>";

static void test_webgl_draws_through_gpu_process(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_set_webgl(t, 1, NULL), 0);
    assert_int_equal(tab_load_full(t, WEBGL_PAGE, sizeof WEBGL_PAGE - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_eval_result r;
    static const char Q[] = "R";
    assert_int_equal(tab_eval(t, Q, sizeof Q - 1, &r), TAB_OK);
    assert_non_null(r.value);
    if (strncmp(r.value, "true,0,", 7) != 0 && strstr(r.value, "WebGLRenderingContext") != NULL) {
        tab_eval_result_free(&r);   /* no GPU on this host: the context was lost, nothing to check */
        tab_close(t);
        skip();
    }
    assert_string_equal(r.value, "true,0,[object WebGLRenderingContext],Mozilla,true,true");
    tab_eval_result_free(&r);
    /* the canvas shows the frame: drawImage(webglCanvas) into a 2D canvas */
    expect_eval(t, "var d=document.createElement('canvas'); d.width=8; d.height=8; var x=d.getContext('2d');"
                   " x.drawImage(document.getElementById('c'),0,0); var q=x.getImageData(0,0,8,8).data;"
                   " String(q[4*56]>200&&q[4*56+2]<60)+','+String(q[4*7+2]>200&&q[4*7]<60)", "true,true");
    /* WebGL and 2D exclude each other on one canvas */
    expect_eval(t, "String(document.getElementById('c').getContext('2d'))", "null");
    tab_close(t);

    /* untrusted page: no WebGL at all, even with WebGL on */
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_set_webgl(t, 1, NULL), 0);
    assert_int_equal(tab_load_full(t, WEBGL_PAGE, sizeof WEBGL_PAGE - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "R+','+typeof WebGLRenderingContext", "none,undefined");
    tab_close(t);

    /* trusted page, WebGL off (the default) */
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, WEBGL_PAGE, sizeof WEBGL_PAGE - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "R", "none");
    tab_close(t);
}

/* --- lifecycle --- */

static void test_open_close(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_non_null(t);
    assert_true(tab_alive(t));
    assert_true(tab_child_pid(t) > 0);
    tab_close(t);
}

/* A prewarmed worker is consumed by the next tab_open and behaves like any other: it is
 * confined and loads a page. tab_open does not respawn the spare by itself. */
static void test_prewarm_is_consumed_by_open(void **state) {
    (void)state;
    tab_shutdown_spare();
    assert_int_equal(tab_prewarmed(), 0);
    tab_prewarm();
    assert_int_equal(tab_prewarmed(), 1);
    tab_prewarm();                      /* idempotent */
    assert_int_equal(tab_prewarmed(), 1);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_prewarmed(), 0);
    assert_true(tab_alive(t));
    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    assert_string_equal(p.title, "Isolated");
    tab_page_free(&p);
    tab_close(t);
}

/* A spare that dies before it is used must not fail the open: a fresh worker is spawned. */
static void test_prewarm_dead_spare_falls_back(void **state) {
    (void)state;
    tab_shutdown_spare();
    tab_prewarm();
    assert_int_equal(tab_prewarmed(), 1);
    int spare = tab_prewarmed_pid();
    assert_true(spare > 0);
    assert_int_equal(kill((pid_t)spare, SIGKILL), 0);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_true(tab_alive(t));
    tab_close(t);
    assert_int_equal(tab_prewarmed(), 0);
}

static void test_shutdown_spare_is_safe_without_one(void **state) {
    (void)state;
    tab_shutdown_spare();
    tab_shutdown_spare();
    assert_int_equal(tab_prewarmed(), 0);
}

static void test_open_null(void **state) {
    (void)state;
    assert_int_equal(tab_open(NULL), TAB_ERR_NULL_ARG);
}

/* --- load: inert title + text --- */

static void test_load_basic(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "Isolated");
    assert_non_null(p.text);
    assert_non_null(strstr(p.text, "Hola"));
    assert_non_null(strstr(p.text, "mundo"));
    tab_page_free(&p);
    tab_close(t);
}

/* The structured display list must survive the IPC round-trip: a heading and a
 * link with its href arrive intact in p.view. */
static void test_load_returns_view_with_link(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>V</title></head><body>"
        "<h1>Head</h1><p>go <a href=\"https://e.example/x\">here</a></p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_heading = 0, saw_link = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->heading == 1 && strcmp(r->text, "Head") == 0) saw_heading = 1;
        if (r->kind == PV_LINK && strcmp(r->text, "here") == 0
            && r->href != NULL && strcmp(r->href, "https://e.example/x") == 0) saw_link = 1;
    }
    assert_true(saw_heading);
    assert_true(saw_link);

    tab_page_free(&p);
    tab_close(t);
}

/* An <img> must survive the IPC round-trip as a PV_IMAGE run carrying its src,
 * alt text, and declared dimensions (so render_policy can later gate it). */
static void test_load_returns_image_run(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>I</title></head><body>"
        "<img src=\"https://e.example/logo.png\" alt=\"Logo\" width=\"200\" height=\"80\">"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_image = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind == PV_IMAGE && r->src != NULL
            && strcmp(r->src, "https://e.example/logo.png") == 0) {
            assert_string_equal(r->text, "Logo");
            assert_int_equal(r->img_w, 200);
            assert_int_equal(r->img_h, 80);
            saw_image = 1;
        }
    }
    assert_true(saw_image);

    tab_page_free(&p);
    tab_close(t);
}

/* An <img> with NO usable source but something to show (alt / declared box) is a
 * broken image, not an absence (HTML 4.8.3, spec/page_view.md tanda 30): it must
 * cross the IPC as PV_IMAGE with an empty src. The codec used to demote it to
 * PV_TEXT whenever src was empty, so in the real browser the card lost its
 * reserved 200x280 box and the alt flowed as a paragraph (jkanime tiles). */
static void test_load_srcless_image_stays_image(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>I</title></head><body>"
        "<img alt=\"Poster\" width=\"200\" height=\"280\">"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);
    int saw = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "Poster") == 0) {
            assert_int_equal(r->kind, PV_IMAGE);
            assert_non_null(r->src);
            assert_string_equal(r->src, "");
            assert_int_equal(r->img_w, 200);
            assert_int_equal(r->img_h, 280);
            saw = 1;
        }
    }
    assert_true(saw);
    tab_page_free(&p);
    tab_close(t);
}

/* An author color extracted in the confined child must survive the IPC round-trip
 * as the run's fg_rgb (so the parent can apply it once CSS is enabled). */
static void test_load_carries_author_color(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>C</title></head><body>"
        "<p style=\"color:#3366cc\">tinted</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_color = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "tinted") == 0) {
            assert_int_equal(r->fg_rgb, 0x3366cc);
            saw_color = 1;
        }
    }
    assert_true(saw_color);

    tab_page_free(&p);
    tab_close(t);
}

/* Stage 3: the per-item flex values resolved by the worker must survive the IPC
 * round-trip (write_view/read_view), so the GUI's flex layout can honor them. */
static void test_load_carries_flex_item(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title></head><body>"
        "<div style=\"display:flex;flex-direction:column\">"
        "<div style=\"flex:2;order:3\">grow</div>"
        "<div>plain</div></div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_grow = 0, saw_plain = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "grow") == 0) {
            assert_int_equal(r->flex_grow, 200);
            assert_int_equal(r->flex_shrink, 100);
            assert_int_equal(r->flex_basis, 0);
            assert_int_equal(r->flex_order, 3);
            assert_int_equal(r->flex_direction, CSS_FD_COLUMN);
            saw_grow = 1;
        }
        if (strcmp(r->text, "plain") == 0) {
            assert_int_equal(r->flex_grow, -1);
            assert_int_equal(r->flex_shrink, -1);
            assert_int_equal(r->flex_basis, CSS_LEN_UNSET);
            assert_int_equal(r->flex_order, CSS_LEN_UNSET);
            assert_int_equal(r->flex_direction, CSS_FD_COLUMN);
            saw_plain = 1;
        }
    }
    assert_true(saw_grow);
    assert_true(saw_plain);

    tab_page_free(&p);
    tab_close(t);
}

/* Main-axis auto margins of a flex item (Flexbox 8.1) survive the worker round-trip,
 * both on a run (pv_run.flex_mauto) and on a NESTED container's item slot
 * (pv_cont_def.item_mauto) -- a field that does not cross the codec is dead. */
static void test_load_carries_flex_auto_margins(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>M</title></head><body><div style=\"display:flex\">"
        "<a href=\"/a\">Active</a>"
        "<a href=\"/l\" style=\"margin-left:auto\">Login</a>"
        "<div style=\"margin:0 auto;display:flex\"><span>in</span><span>row</span></div>"
        "</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);
    int saw_login = 0, saw_active = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "Login") == 0) {
            assert_int_equal(r->flex_mauto, PV_MAUTO_LEFT);
            saw_login = 1;
        }
        if (strcmp(r->text, "Active") == 0) {
            assert_int_equal(r->flex_mauto, 0);
            saw_active = 1;
        }
    }
    assert_true(saw_login && saw_active);
    int saw_nested = 0;
    for (size_t c = 0; c < pv_cont_count(p.view); ++c) {
        const pv_cont_def *cd = pv_cont_at(p.view, c);
        if (cd->parent_id >= 0) {
            assert_int_equal(cd->item_mauto, PV_MAUTO_LEFT | PV_MAUTO_RIGHT);
            saw_nested = 1;
        }
    }
    assert_true(saw_nested);
    tab_page_free(&p);
    tab_close(t);
}

/* flex-wrap / row-gap / align-items (CONTAINER) + align-self (ITEM) survive the
 * worker round-trip (write_view/read_view serialize the 4 new fields in the same
 * order on both sides). */
static void test_load_carries_flex_wrap_align_row_gap(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title></head><body>"
        "<div style=\"display:flex;flex-wrap:wrap;row-gap:15px;align-items:center\">"
        "<div style=\"align-self:flex-end\">a</div>"
        "<div>b</div></div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_a = 0, saw_b = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "a") == 0) {
            assert_int_equal(r->cont_wrap, CSS_FW_WRAP);
            assert_int_equal(r->cont_row_gap, 15);
            assert_int_equal(r->cont_align_items, CSS_AK_CENTER);
            assert_int_equal(r->flex_align_self, CSS_AK_END);
            saw_a = 1;
        }
        if (strcmp(r->text, "b") == 0) {
            assert_int_equal(r->cont_wrap, CSS_FW_WRAP);
            assert_int_equal(r->cont_row_gap, 15);
            assert_int_equal(r->flex_align_self, CSS_AK_UNSET);
            saw_b = 1;
        }
    }
    assert_true(saw_a);
    assert_true(saw_b);

    tab_page_free(&p);
    tab_close(t);
}

/* webfont.md over IPC: the @font-face match hash survives the worker
 * round-trip (write_view/read_view serialize b[57] on both sides). */
static void test_load_carries_fontface(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title>"
        "<style>@font-face{font-family:'X';src:url(x.woff);}"
        ".a{font-family:'X',serif;}</style></head><body>"
        "<div class=\"a\">faced</div><div>plain</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_faced = 0, saw_plain = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "faced") == 0) {
            assert_true(r->fontface != 0);
            saw_faced = 1;
        }
        if (strcmp(r->text, "plain") == 0) {
            assert_int_equal(r->fontface, 0);
            saw_plain = 1;
        }
    }
    assert_true(saw_faced);
    assert_true(saw_plain);

    tab_page_free(&p);
    tab_close(t);
}

/* float.md over IPC: float_side/float_id/float_clear survive the worker round-trip
 * (write_view/read_view serialize them in the same order on both sides). */
static void test_load_carries_float(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title></head><body>"
        "<div style=\"float:left\">nav</div>"
        "<div style=\"float:right\">side</div>"
        "<div style=\"clear:both\">foot</div>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int nav_id = -2, side_id = -2, saw_foot = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "nav") == 0) {
            assert_int_equal(r->float_side, CSS_FLOAT_LEFT);
            assert_true(r->float_id >= 0);
            nav_id = r->float_id;
        }
        if (strcmp(r->text, "side") == 0) {
            assert_int_equal(r->float_side, CSS_FLOAT_RIGHT);
            side_id = r->float_id;
        }
        if (strcmp(r->text, "foot") == 0) {
            assert_int_equal(r->float_id, -1);
            assert_int_equal(r->float_clear, CSS_CLEAR_BOTH);
            saw_foot = 1;
        }
    }
    assert_true(nav_id >= 0 && side_id >= 0 && nav_id != side_id);
    assert_true(saw_foot);

    tab_page_free(&p);
    tab_close(t);
}

/* visibility/overflow/cursor (box-level) and text-overflow/word-break (run-level)
 * survive the worker round-trip -- write_view/read_view serialize the box-def f[]
 * array and the per-run tail in the same order on both sides. */
static void test_load_carries_visibility_overflow_cursor_and_text_wrap(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>V</title></head><body>"
        "<div style=\"visibility:hidden;overflow-x:hidden;overflow-y:scroll;"
        "cursor:pointer\">solo</div>"
        "<p style=\"text-overflow:ellipsis;white-space:nowrap;word-break:break-all\">wrapme</p>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_solo = 0, saw_wrap = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "solo") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->visibility, CSS_VIS_HIDDEN);
            assert_int_equal(bx->overflow_x, CSS_OF_HIDDEN);
            assert_int_equal(bx->overflow_y, CSS_OF_SCROLL);
            assert_int_equal(bx->cursor, CSS_CUR_POINTER);
            saw_solo = 1;
        }
        if (strcmp(r->text, "wrapme") == 0) {
            assert_int_equal(r->text_overflow, CSS_TO_ELLIPSIS);
            assert_int_equal(r->word_break, CSS_WB_BREAK);
            saw_wrap = 1;
        }
    }
    assert_true(saw_solo);
    assert_true(saw_wrap);

    tab_page_free(&p);
    tab_close(t);
}

/* Container-item identity over IPC: inline fragments of the same direct child
 * share one cont_item ordinal, the next child differs, and the inter-block source
 * whitespace emits no run at all (no blank lines cross the wire). */
static void test_load_carries_cont_item(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>I</title></head><body>"
        "<div style=\"display:grid;grid-template-columns:1fr\">\n"
        "<p>lead <a href=\"https://e.example/f\">free</a> tail</p>\n"
        "<p>second</p>\n"
        "</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int item_lead = -2, item_free = -3, item_tail = -4, item_second = -5;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "lead ") == 0) item_lead = r->cont_item;
        if (strcmp(r->text, "free") == 0) item_free = r->cont_item;
        if (strcmp(r->text, " tail") == 0) item_tail = r->cont_item;
        if (strcmp(r->text, "second") == 0) item_second = r->cont_item;
        int blank = 1;
        for (const char *c = r->text; *c != '\0'; ++c)
            if (*c != ' ') { blank = 0; break; }
        assert_false(blank);   /* inter-block whitespace never crosses the wire */
    }
    assert_true(item_lead >= 0);
    assert_int_equal(item_lead, item_free);
    assert_int_equal(item_lead, item_tail);
    assert_true(item_second >= 0);
    assert_int_not_equal(item_second, item_lead);

    tab_page_free(&p);
    tab_close(t);
}

/* Stage 0 keystone: the document-order element id assigned by the child must
 * survive the IPC round-trip, so the parent can map a painted block back to the
 * worker's live DOM node. */
static void test_load_carries_node_id(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>N</title></head><body>"
        "<p id=\"first\">alpha</p>"
        "<p id=\"second\">beta</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    dom_node_id id_alpha = DOM_NODE_NONE, id_beta = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "alpha") == 0) {
            assert_int_not_equal(r->node_id, DOM_NODE_NONE);
            id_alpha = r->node_id;
        }
        if (r->text != NULL && strcmp(r->text, "beta") == 0) {
            assert_int_not_equal(r->node_id, DOM_NODE_NONE);
            id_beta = r->node_id;
        }
    }
    assert_int_not_equal(id_alpha, DOM_NODE_NONE);
    assert_int_not_equal(id_beta, DOM_NODE_NONE);
    assert_int_not_equal(id_alpha, id_beta);

    tab_page_free(&p);
    tab_close(t);
}

/* The oof_subtree flag crosses the worker IPC (write_view/read_view mirror):
 * an out-of-flow run arrives flagged, an in-flow one does not. */
/* The worker accounts for each phase of the last load (spec/perf_trace.md). */
static void test_load_reports_its_phases(void **state) {
    (void)state;
    static const char H[] =
        "<style>p{color:red}</style><p>x<script>var t=Date.now();for(var i=0;i<3e5;i++)t+=i;</script>";
    uint64_t us[TAB_PH_N] = { 1, 1, 1, 1 };
    tab_last_phases(NULL, us);
    assert_int_equal(us[TAB_PH_PARSE] + us[TAB_PH_SCRIPT], 0);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, NULL, 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_last_phases(t, us);
    for (int i = 0; i < TAB_PH_N; ++i) assert_true(us[i] >= 1 && us[i] <= 60u * 1000000u);
    assert_true(us[TAB_PH_SCRIPT] > us[TAB_PH_STYLE]);
    tab_close(t);
}

static void test_load_carries_oof_flag(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>O</title></head><body>"
        "<div style='position:relative'>"
        "<span>plain</span>"
        "<span style='position:absolute'>over</span>"
        "</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int seen_plain = 0, seen_over = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "plain") == 0) {
            assert_int_equal(r->oof_subtree, 0);
            seen_plain = 1;
        }
        if (r->text != NULL && strcmp(r->text, "over") == 0) {
            assert_int_equal(r->oof_subtree, 1);
            seen_over = 1;
        }
    }
    assert_int_equal(seen_plain, 1);
    assert_int_equal(seen_over, 1);

    tab_page_free(&p);
    tab_close(t);
}

/* Stage 4 dispatcher: a click on a node with a JS handler mutates the DOM, and the
 * new view is returned over IPC with the mutation reflected. */
static void test_click_runs_handler_and_returns_view(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>C</title></head><body>"
        "<p id=\"target\">before</p>"
        "<script>document.getElementById('target').onclick = function(e){"
        "  document.getElementById('target').textContent = 'after';"
        "};</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.view);

    dom_node_id target_id = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "before") == 0) {
            target_id = r->node_id;
        }
    }
    assert_int_not_equal(target_id, DOM_NODE_NONE);
    tab_page_free(&p);

    tab_page p2;
    assert_int_equal(tab_click(t, target_id, &p2), TAB_OK);
    assert_non_null(p2.view);

    int saw_after = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text != NULL && strcmp(r->text, "after") == 0) saw_after = 1;
    }
    assert_true(saw_after);

    tab_page_free(&p2);
    tab_close(t);
}

static void test_event_ipc_via_tab_eval(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>E</title></head><body>"
        "<p id=\"status\">waiting</p>"
        "<input id=\"inp\" type=\"text\">"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.view);
    tab_page_free(&p);

    /* Get the input's DOM node_id from JS. */
    tab_eval_result er;
    const char *hjs = "document.getElementById('inp')._h";
    int er_st = tab_eval(t, hjs, strlen(hjs), &er);
    assert_int_equal(er_st, TAB_OK);
    assert_int_equal(er.is_exception, 0);
    dom_node_id h = (dom_node_id)strtoull(er.value, NULL, 10);
    assert_int_not_equal(h, DOM_NODE_NONE);
    tab_eval_result_free(&er);

    /* Register a keydown handler via tab_eval. */
    const char *register_js =
        "var i=document.getElementById('inp');"
        "i.addEventListener('keydown',function(e){"
        "  document.getElementById('status').textContent = e.key||'none';"
        "}); i._h;";
    assert_int_equal(tab_eval(t, register_js, strlen(register_js), &er), TAB_OK);
    assert_int_equal(er.is_exception, 0);
    dom_node_id h2 = (dom_node_id)strtoull(er.value, NULL, 10);
    assert_int_equal(h2, h);
    tab_eval_result_free(&er);

    /* Dispatch a keydown event on the input's DOM handle. */
    tab_page p2;
    tab_status st = tab_dispatch_event(t, h, "keydown", "Enter", 13, NULL, &p2);
    assert_int_equal(st, TAB_OK);
    assert_non_null(p2.view);

    /* Verify handler ran: status.textContent should now be "Enter". */
    int saw = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text && strcmp(r->text, "Enter") == 0) { saw = 1; break; }
    }
    assert_true(saw);
    tab_page_free(&p2);
    tab_close(t);
}

/* Dispatches a mouse event (mouseover) via tab_dispatch_mouse and verifies the
 * handler fires and mutates the DOM. Covers the IPC round-trip. */
static void test_mouse_ipc_round_trip(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>M</title></head><body>"
        "<p id=\"status\">waiting</p>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.view);
    tab_page_free(&p);

    /* Register a mouseover handler via tab_eval. */
    tab_eval_result er;
    const char *register_js =
        "var p=document.getElementById('status');"
        "p.addEventListener('mouseover',function(e){"
        "  p.textContent = 'over';"
        "}); p._h;";
    assert_int_equal(tab_eval(t, register_js, strlen(register_js), &er), TAB_OK);
    assert_int_equal(er.is_exception, 0);
    dom_node_id h = (dom_node_id)strtoull(er.value, NULL, 10);
    assert_int_not_equal(h, DOM_NODE_NONE);
    tab_eval_result_free(&er);

    /* Dispatch a mouseover event on the paragraph. */
    tab_page p2;
    tab_status st = tab_dispatch_mouse(t, h, "mouseover", 42, 73, 0, &p2);
    assert_int_equal(st, TAB_OK);
    assert_non_null(p2.view);

    /* Verify handler ran: status.textContent should now be "over". */
    int saw = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text && strcmp(r->text, "over") == 0) { saw = 1; break; }
    }
    assert_true(saw);
    tab_page_free(&p2);
    tab_close(t);
}

/* Dispatches a focus event via tab_dispatch_event (OP_EVENT path) and verifies
 * the handler fires and mutates the DOM. Covers focus/blur/scroll via IPC. */
static void test_focus_ipc_round_trip(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title></head><body>"
        "<input id=\"inp\" type=\"text\">"
        "<p id=\"status\">waiting</p>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.view);
    tab_page_free(&p);

    /* Register a focus handler on the input via tab_eval. */
    tab_eval_result er;
    const char *register_js =
        "var i=document.getElementById('inp');"
        "i.addEventListener('focus',function(e){"
        "  document.getElementById('status').textContent = 'focused';"
        "}); i._h;";
    assert_int_equal(tab_eval(t, register_js, strlen(register_js), &er), TAB_OK);
    assert_int_equal(er.is_exception, 0);
    dom_node_id h = (dom_node_id)strtoull(er.value, NULL, 10);
    assert_int_not_equal(h, DOM_NODE_NONE);
    tab_eval_result_free(&er);

    /* Dispatch a focus event via tab_dispatch_event. */
    tab_page p2;
    tab_status st = tab_dispatch_event(t, h, "focus", NULL, 0, NULL, &p2);
    assert_int_equal(st, TAB_OK);
    assert_non_null(p2.view);

    int saw = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text && strcmp(r->text, "focused") == 0) { saw = 1; break; }
    }
    assert_true(saw);
    tab_page_free(&p2);
    tab_close(t);
}

/* Real async timers (2026-07-11): a setTimeout with a delay does NOT fire on the
 * load pump; the load response reports the smallest pending delay; tab_tick
 * advances the virtual clock, fires it, and the refreshed view shows the
 * mutation. Intervals re-arm (next_timer_ms stays set). */
/* --- lazy ticks (spec/tab.md "Tick sin cambios") --- */

static int view_has_text(const pv_view *v, const char *want) {
    for (size_t i = 0; v != NULL && i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, want) == 0) return 1;
    }
    return 0;
}

#define LAZY_PAGE(body_script) \
    "<html><head><title>T</title></head><body><p id=\"t\">waiting</p>" \
    "<script>" body_script "</script></body></html>"

/* An event that mutated nothing carries no view either (spec/tab.md, tanda 117). */
static void test_lazy_event_without_mutation_sends_no_view(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    static const char H[] = "<p id=a>x</p><script>document.getElementById('a').addEventListener("
        "'click',function(){ this.textContent='clicked'; });</script>";
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    dom_node_id a = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->node_id != DOM_NODE_NONE) a = pv_at(p.view, i)->node_id;
    assert_true(a != DOM_NODE_NONE);
    tab_page_free(&p);
    assert_int_equal(tab_dispatch_mouse(t, a, "mouseover", 1, 1, 0, &p), TAB_OK);
    assert_int_equal(p.unchanged, 1);
    assert_null(p.view);
    tab_page_free(&p);
    assert_int_equal(tab_dispatch_event(t, a, "keydown", "a", 65, NULL, &p), TAB_OK);
    assert_int_equal(p.unchanged, 1);
    tab_page_free(&p);
    assert_int_equal(tab_click(t, a, &p), TAB_OK);
    assert_int_equal(p.unchanged, 0);
    assert_non_null(strstr(p.text, "clicked"));
    tab_page_free(&p);
    tab_close(t);
}

/* A form's submit listener runs and can cancel it (the form was looked up by an upper-case tag). */
static void test_submit_event_reaches_the_form(void **state) {
    (void)state;
    static const char H[] = "<form action='/x'><p><input name=q></p></form><p id=o>no</p><script>"
        "document.forms[0].addEventListener('submit',function(e){ e.preventDefault();"
        " document.getElementById('o').textContent='submitted'; });</script>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    dom_node_id q = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT) q = pv_at(p.view, i)->node_id;
    assert_true(q != DOM_NODE_NONE);
    tab_page_free(&p);
    int prevented = 0;
    assert_int_equal(tab_submit(t, q, &prevented), TAB_OK);
    assert_int_equal(prevented, 1);
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_non_null(strstr(p.text, "submitted"));
    tab_page_free(&p);
    tab_close(t);
}

/* A submit handler that talks to the network (every modern login) is answered like any other event's:
 * the worker used to die on it and the window then sent the form itself, password in the URL. */
static int submit_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                        int *st, char **ob, size_t *ol, char **oct) {
    (void)method; (void)url; (void)body; (void)bl;
    ++*(int *)ctx;
    *st = 200; *ob = strdup("ok"); *ol = 2; *oct = strdup("text/plain");
    return 0;
}

static void test_submit_handler_may_use_the_network(void **state) {
    (void)state;
    static const char H[] = "<form action='/x'><p><input name=q></p></form><p id=o>no</p><script>"
        "document.forms[0].addEventListener('submit',function(e){ e.preventDefault();"
        " var x=new XMLHttpRequest(); x.open('POST','/login',false); x.send('a=1');"
        " document.getElementById('o').textContent='answer '+x.responseText; });</script>";
    tab *t = NULL;
    tab_page p;
    int calls = 0;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_fetcher(t, submit_fetch, &calls);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    dom_node_id q = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT) q = pv_at(p.view, i)->node_id;
    tab_page_free(&p);
    int prevented = 0;
    assert_int_equal(tab_submit(t, q, &prevented), TAB_OK);
    assert_int_equal(prevented, 1);
    assert_int_equal(calls, 1);
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_non_null(strstr(p.text, "answer ok"));
    tab_page_free(&p);
    tab_close(t);
}

/* XHR open() and new Request() parse their URL against the document's base URL (XHR 3.5 step 7,
 * Fetch 5.4): the parent resolves what it gets against the TOP page, so a relative URL from a
 * cross-origin iframe went to the wrong site (reCAPTCHA's anchor POSTed /recaptcha/.../reload to
 * reddit.com and got 405: every reCAPTCHA login failed). */
static char g_seen_url[256];
static int url_seen_fetch(void *ctx, const char *method, const char *url, const char *body, size_t bl,
                          int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)bl;
    snprintf(g_seen_url, sizeof g_seen_url, "%s", url != NULL ? url : "");
    *st = 200; *ob = strdup("ok"); *ol = 2; *oct = strdup("text/plain");
    return 0;
}

static void test_xhr_and_request_resolve_against_document(void **state) {
    (void)state;
    static const char H[] = "<p id=o>-</p><script>"
        "var x=new XMLHttpRequest(); x.open('POST','/recaptcha/reload?k=1',false); x.send(new Uint8Array([1,0,2]));"
        "document.getElementById('o').textContent=x.responseURL+' '+new Request('sub/r?a=1').url;</script>";
    tab *t = NULL;
    tab_page p;
    g_seen_url[0] = '\0';
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_fetcher(t, url_seen_fetch, NULL);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://www.google.test/recaptcha/anchor?x", 1, 0, 0, &p),
                     TAB_OK);
    assert_string_equal(g_seen_url, "https://www.google.test/recaptcha/reload?k=1");
    assert_non_null(strstr(p.text, "https://www.google.test/recaptcha/reload?k=1 "
                                   "https://www.google.test/recaptcha/sub/r?a=1"));
    tab_page_free(&p);
    tab_close(t);
}

/* What a captcha or an OAuth page ends with: form.submit() on a POST form. The data set is the DOM's
 * (a display:none textarea counts), and Enter in a field clicks the form's button first. */
static void test_post_form_is_sent_from_the_dom(void **state) {
    (void)state;
    static const char H[] = "<form id=f method=post action='/verify?x=1'><p><input name=q value='a b'>"
        "<textarea name=g-recaptcha-response style='display:none'></textarea>"
        "<input type=checkbox name=no><input type=checkbox name=yes checked>"
        "<input type=submit name=go value=Go onclick='1'></form><p id=o>-</p><script>"
        "var f=document.getElementById('f'); f.querySelector('textarea').value='tok\xc3\xa9&1';"
        "f.querySelector('[name=go]').addEventListener('click',function(){ document.getElementById('o').textContent='clicked'; });"
        "f.addEventListener('submit',function(e){ document.getElementById('o').textContent+=' '+e.submitter.name; });"
        "</script>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/d/", 1, 0, 0, &p), TAB_OK);
    dom_node_id q = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT && q == DOM_NODE_NONE) q = pv_at(p.view, i)->node_id;
    tab_page_free(&p);
    int prevented = 0;
    assert_int_equal(tab_submit(t, q, &prevented), TAB_OK);
    assert_int_equal(prevented, 1);                         /* the page sends it, not the window */
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_non_null(strstr(p.text, "clicked go"));
    assert_int_equal(p.nws, 1);
    assert_int_equal(p.ws[0].kind, TAB_WS_FORM_POST);
    assert_string_equal(p.ws[0].data,
        "/verify?x=1\nq=a+b&g-recaptcha-response=tok%C3%A9%261&yes=on&go=Go");
    tab_page_free(&p);
    tab_eval_result e;
    assert_int_equal(tab_eval(t, "f.submit()", 10, &e), TAB_OK);   /* no events, no submitter */
    tab_eval_result_free(&e);
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 1);
    assert_string_equal(p.ws[0].data, "/verify?x=1\nq=a+b&g-recaptcha-response=tok%C3%A9%261&yes=on");
    tab_page_free(&p);
    tab_close(t);
}

/* A listener that never returns is interrupted like any over-budget script; the worker lives. */
static void test_endless_listener_is_interrupted(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    static const char H[] = "<p id=a>x</p><script>document.getElementById('a').addEventListener("
        "'mouseover',function(){ for(;;){} });</script>";
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    dom_node_id a = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->node_id != DOM_NODE_NONE) a = pv_at(p.view, i)->node_id;
    tab_page_free(&p);
    alarm(30);                         /* the bug is a hang: fail, do not wait forever */
    assert_int_equal(tab_dispatch_mouse(t, a, "mouseover", 1, 1, 0, &p), TAB_OK);
    alarm(0);
    tab_page_free(&p);
    assert_true(tab_alive(t));
    tab_close(t);
}

/* A worker that is computing when its parent is SIGKILLed dies with it (it never reads the EOF).
 * The forking THREAD ending first must not kill it: frames and loads open workers from threads. */
static void *open_in_thread(void *out) { (void)tab_open((tab **)out); return NULL; }

static void test_busy_worker_dies_with_its_parent(void **state) {
    (void)state;
    int pp[2];
    assert_int_equal(pipe(pp), 0);
    pid_t mid = fork();
    assert_true(mid >= 0);
    if (mid == 0) {
        tab *t = NULL;
        tab_page p;
        pthread_t th;
        static const char H[] = "<p>x</p><script>document.addEventListener('mouseover',"
            "function(){ var e=Date.now; for(;;){} });</script>";
        if (pthread_create(&th, NULL, open_in_thread, &t) != 0 || pthread_join(th, NULL) != 0
            || t == NULL || tab_load_ex(t, H, sizeof H - 1, 1, &p) != TAB_OK) _exit(1);
        tab_set_net_allowed(t, 1);
        pid_t w = tab_child_pid(t);
        if (write(pp[1], &w, sizeof w) != (ssize_t)sizeof w) _exit(1);
        static const char SPIN[] = "for(;;){}";
        for (;;) {                                 /* each round is budgeted; keep it busy */
            tab_eval_result r;
            (void)tab_eval(t, SPIN, sizeof SPIN - 1, &r);
            tab_eval_result_free(&r);
        }
    }
    close(pp[1]);
    pid_t w = 0;
    assert_int_equal(read(pp[0], &w, sizeof w), (ssize_t)sizeof w);
    close(pp[0]);
    usleep(200 * 1000);
    assert_int_equal(kill(w, 0), 0);               /* outlived the thread that opened it */
    assert_int_equal(kill(mid, SIGKILL), 0);
    int st;
    (void)waitpid(mid, &st, 0);
    int gone = 0;
    for (int i = 0; i < 50 && !gone; ++i) {        /* well under one JS budget */
        char path[64], stat[256] = "";
        snprintf(path, sizeof path, "/proc/%d/stat", (int)w);
        FILE *f = fopen(path, "r");
        if (f == NULL || fgets(stat, sizeof stat, f) == NULL || strstr(stat, ") Z") != NULL) gone = 1;
        if (f != NULL) fclose(f);
        if (!gone) usleep(10 * 1000);
    }
    assert_true(gone);
}

/* Default (lazy off): a tick that changed nothing still carries the whole view. */
static void test_tick_default_always_carries_view(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE("var n=0; setInterval(function(){ n++; }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int step = p.next_timer_ms;        /* the interval as the worker schedules it (clamped) */
    assert_true(step > 0);
    tab_page_free(&p);
    tab_page p2;
    assert_int_equal(tab_tick(t, step, &p2), TAB_OK);
    assert_int_equal(p2.unchanged, 0);
    assert_true(view_has_text(p2.view, "waiting"));
    tab_page_free(&p2);
    tab_close(t);
}

/* Lazy on: a timer that touches no DOM yields no view -- but everything else of the reply
 * (console, next timer) still arrives. */
static void test_lazy_tick_without_mutation_sends_no_view(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE("var n=0; setInterval(function(){ n++; console.log('beat '+n); }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_int_equal(p.unchanged, 0);
    assert_non_null(p.view);
    int step = p.next_timer_ms;
    assert_true(step > 0);
    for (int i = 1; i <= 3; ++i) {
        tab_page q;
        assert_int_equal(tab_tick(t, step, &q), TAB_OK);
        assert_int_equal(q.unchanged, 1);
        assert_null(q.view);
        assert_true(q.next_timer_ms > 0);
        step = q.next_timer_ms;        /* an interval re-arms at the clamped period */
        assert_true(fb_buffer_count(&q.console) >= (size_t)i);   /* the console still crosses */
        /* The caller keeps what it had: tab_page_keep_view carries it into the new page. */
        tab_page_keep_view(&p, &q);
        assert_true(view_has_text(q.view, "waiting"));
        assert_non_null(q.title);
        assert_null(p.view);
        tab_page_free(&p);
        p = q;
    }
    tab_page_free(&p);
    tab_close(t);
}

/* Lazy on: a mutation -- text, attribute, title -- always brings the fresh view. */
static void test_lazy_tick_with_mutation_sends_view(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE(
        "var n=0; setInterval(function(){ n++;"
        " if(n===2) document.getElementById('t').textContent='ticked';"
        " if(n===4) document.title='T4'; }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int step = p.next_timer_ms;        /* the interval as the worker schedules it (clamped) */
    assert_true(step > 0);
    tab_page_free(&p);
    tab_page q;
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 1);
    tab_page_free(&q);
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 0);
    assert_true(view_has_text(q.view, "ticked"));
    tab_page_free(&q);
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 1);
    tab_page_free(&q);
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 0);
    assert_string_equal(q.title, "T4");
    tab_page_free(&q);
    tab_close(t);
}

/* A mutation made by an operation that returns no view (the REPL) is not lost: the next tick
 * sees the tree moved since the last view and sends it. */
static void test_lazy_tick_after_viewless_mutation_sends_view(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE("var n=0; setInterval(function(){ n++; }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int step = p.next_timer_ms;        /* the interval as the worker schedules it (clamped) */
    assert_true(step > 0);
    tab_page_free(&p);
    expect_eval(t, "document.getElementById('t').textContent='from-repl'; 1", "1");
    tab_page q;
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 0);
    assert_true(view_has_text(q.view, "from-repl"));
    tab_page_free(&q);
    tab_close(t);
}

/* A background tick whose result was DISCARDED took a fresh view to the grave: the parent
 * must not accept "unchanged" from the next tick, or the caller keeps a stale page forever. */
static void test_lazy_tick_after_discarded_result_sends_view(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE(
        "var n=0; setInterval(function(){ n++;"
        " if(n===1) document.getElementById('t').textContent='ticked'; }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int step = p.next_timer_ms;        /* the interval as the worker schedules it (clamped) */
    assert_true(step > 0);
    tab_page_free(&p);
    assert_int_equal(tab_tick_async(t, step), TAB_OK);   /* carries "ticked"; never collected */
    tab_page q;
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);     /* discards it, then ticks again */
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 0);
    assert_true(view_has_text(q.view, "ticked"));
    tab_page_free(&q);
    /* ...and from here on the parent is in sync again. */
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    if (q.next_timer_ms > 0) step = q.next_timer_ms;
    assert_int_equal(q.unchanged, 1);
    tab_page_free(&q);
    tab_close(t);
}

static void test_tick_fires_delayed_timer(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body>"
        "<p id=\"t\">waiting</p>"
        "<script>setTimeout(function(){"
        "  document.getElementById('t').textContent = 'ticked';"
        "}, 100);</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.view);
    /* the delayed timer did not fire on the pump and is reported pending */
    int saw_wait = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "waiting") == 0) saw_wait = 1;
    }
    assert_true(saw_wait);
    assert_int_equal(p.next_timer_ms, 100);
    tab_page_free(&p);

    tab_page p2;
    assert_int_equal(tab_tick(t, 100, &p2), TAB_OK);
    assert_non_null(p2.view);
    int saw_ticked = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text != NULL && strcmp(r->text, "ticked") == 0) saw_ticked = 1;
    }
    assert_true(saw_ticked);
    assert_int_equal(p2.next_timer_ms, -1);   /* nothing pending anymore */
    tab_page_free(&p2);
    tab_close(t);
}

static void test_tick_interval_rearms(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>I</title></head><body>"
        "<p id=\"n\">0</p>"
        "<script>var c=0; setInterval(function(){"
        "  c++; document.getElementById('n').textContent = String(c);"
        "}, 50);</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_int_equal(p.next_timer_ms, 50);
    tab_page_free(&p);

    tab_page p2;
    assert_int_equal(tab_tick(t, 50, &p2), TAB_OK);
    int saw_one = 0;
    for (size_t i = 0; i < pv_count(p2.view); ++i) {
        const pv_run *r = pv_at(p2.view, i);
        if (r->text != NULL && strcmp(r->text, "1") == 0) saw_one = 1;
    }
    assert_true(saw_one);
    assert_int_equal(p2.next_timer_ms, 50);   /* the interval re-armed */
    tab_page_free(&p2);
    tab_close(t);
}

/* Box-engine identity + decoration resolved in the confined child must survive the
 * IPC round-trip (write_view/read_view symmetry for the new fields). */
static void test_load_carries_box_decoration(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>B</title></head><body>"
        "<div style=\"border:2px solid #ff0000;padding:7px;"
        "box-sizing:border-box\">boxed</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text != NULL && strcmp(r->text, "boxed") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->bord_tw, 2);
            assert_int_equal(bx->bord_tc, 0xff0000);
            assert_int_equal(bx->pad_t, 7);
            assert_int_equal(bx->pad_l, 7);
            assert_int_equal(bx->box_sizing, CSS_BOXS_BORDER);
            saw = 1;
        }
    }
    assert_true(saw);

    tab_page_free(&p);
    tab_close(t);
}

/* The box TREE (Step D) — the box-definition list with its parent links — must
 * survive the IPC round-trip: a nested box parsed in the confined child arrives with
 * its decoration on the box def and its parent_id pointing at the outer box. */
static void test_load_carries_box_tree(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body>"
        "<div style=\"border:2px solid #ff0000;padding:8px\">"
        "<p>before</p>"
        "<div style=\"border:1px solid #0000ff\"><p>inner</p></div>"
        "<p>after</p>"
        "</div><input style=\"font:24px monospace;color:#00f;text-align:center;"
        "border:1px solid red\" placeholder=\"ctl\"></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    const pv_run *before = NULL, *inner = NULL;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->text == NULL) continue;
        if (strcmp(r->text, "before") == 0) before = r;
        else if (strcmp(r->text, "inner") == 0) inner = r;
    }
    assert_non_null(before);
    assert_non_null(inner);
    assert_true(before->block_id >= 0);
    assert_int_not_equal(before->block_id, inner->block_id);
    assert_true(pv_box_count(p.view) >= 2);
    const pv_box_def *outer = pv_box_at(p.view, (size_t)before->block_id);
    const pv_box_def *inb = pv_box_at(p.view, (size_t)inner->block_id);
    assert_non_null(outer);
    assert_non_null(inb);
    assert_int_equal(outer->parent_id, -1);
    assert_int_equal(inb->parent_id, before->block_id);
    assert_int_equal(outer->bord_tw, 2);
    assert_int_equal(inb->bord_tw, 1);

    /* A control's own text style and its centring cross the codec too. */
    const pv_run *ctl = NULL;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT) ctl = pv_at(p.view, i);
    assert_non_null(ctl);
    assert_int_equal(ctl->font_scale, 150 * CSS_FONT_PCT);
    assert_int_equal(ctl->fg_rgb, 0x0000ff);
    assert_int_equal(ctl->text_align, CSS_ALIGN_CENTER);
    assert_true(ctl->block_id >= 0);
    assert_int_equal(pv_box_at(p.view, (size_t)ctl->block_id)->vcenter, 1);

    tab_page_free(&p);
    tab_close(t);
}

/* A form control parsed in the confined child must survive the IPC round-trip as a
 * PV_INPUT run carrying its type, name, value, the form action (on href) and the
 * form method (so the parent can paint and submit it). */
static void test_load_carries_form_control(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>F</title></head><body>"
        "<form action=\"https://s.example/q\" method=\"post\">"
        "<input type=\"text\" name=\"query\" value=\"seed\">"
        "<input type=\"submit\" value=\"Find\"></form></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_text = 0, saw_submit = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind != PV_INPUT) continue;
        if (r->name != NULL && strcmp(r->name, "query") == 0) {
            assert_int_equal(r->input_type, PV_IN_TEXT);
            assert_string_equal(r->value, "seed");
            assert_string_equal(r->href, "https://s.example/q");
            assert_int_equal(r->form_method, PV_METHOD_POST);
            assert_true(r->form_id >= 0);
            saw_text = 1;
        }
        if (r->input_type == PV_IN_SUBMIT && r->text != NULL
            && strcmp(r->text, "Find") == 0) {
            saw_submit = 1;
        }
    }
    assert_true(saw_text);
    assert_true(saw_submit);

    tab_page_free(&p);
    tab_close(t);
}

/* Stage 2d + P5 regression: (a) a form control's own box (the checkbox-hack
 * pattern: position:absolute; opacity:0) must reach the parent -- the run codec
 * used to drop block_id/node_id for PV_INPUT runs inside the non-input branch,
 * so the control never entered the positioned pipeline and painted in flow; and
 * (b) the box-def clip:rect() fields must survive the wire -- they were set by
 * page_view but never serialized, so the read side got 0/0/0/0 (a VALID rect,
 * not the unset sentinel) and clipped every positioned box to nothing. */
static void test_load_carries_input_box_and_clip(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>C</title><style>"
        ".dd { position: relative; }"
        ".cb { position: absolute; top: 0; left: 0; opacity: 0; }"
        ".clip { position: absolute; clip: rect(1px, 2px, 3px, 4px); }"
        "</style></head><body>"
        "<div class=\"dd\"><input type=\"checkbox\" class=\"cb\">"
        "<div class=\"clip\">clipped</div></div>"
        "<p>after</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_input = 0, saw_clip = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind == PV_INPUT) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->position, CSS_POS_ABSOLUTE);
            assert_int_equal(bx->opacity, 0);
            saw_input = 1;
        }
        if (r->text != NULL && strcmp(r->text, "clipped") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->clip_top, 1);
            assert_int_equal(bx->clip_right, 2);
            assert_int_equal(bx->clip_bottom, 3);
            assert_int_equal(bx->clip_left, 4);
            saw_clip = 1;
        }
    }
    assert_true(saw_input);
    assert_true(saw_clip);

    tab_page_free(&p);
    tab_close(t);
}

static void test_load_strips_script(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    assert_null(strstr(p.text, "steal_cookies")); /* script body never inert text */
    tab_page_free(&p);
    tab_close(t);
}

/* Live JS (Hito 20b): with run_js, the page's inline script executes in the worker
 * and its DOM mutations (document.title, textContent) appear in the returned page. */
static void test_load_ex_runs_script_and_mutates(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>Old</title></head><body>"
        "<p id=\"out\">before</p>"
        "<script>document.title='New';"
        "document.getElementById('out').textContent='after';</script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    /* title mutated by the script */
    assert_non_null(p.title);
    assert_string_equal(p.title, "New");
    /* textContent mutation visible in the rendered view */
    int saw_after = 0, saw_before = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const char *txt = pv_at(p.view, i)->text;
        if (txt != NULL && strcmp(txt, "after") == 0) saw_after = 1;
        if (txt != NULL && strcmp(txt, "before") == 0) saw_before = 1;
    }
    assert_true(saw_after);
    assert_false(saw_before);
    tab_page_free(&p);
    tab_close(t);
}

static const pv_run *view_find_text(const pv_view *v, const char *needle);

/* The pre-script view is rebuilt lazily from the page source, and only when the scripts shrank
 * the DOM by 2+ elements (a corrupted or emptied tree). Given a script that removes three
 * paragraphs, When loaded with run_js, Then the pre-script text is still shown (the old eager
 * snapshot behaviour); and a script that only edits text keeps the post-script view. */
static void test_load_ex_prescript_view_rebuilt_when_dom_shrinks(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><div id=\"w\"><p>alpha</p><p>bravo</p><p>charlie</p></div>"
        "<script>var w=document.getElementById('w');"
        "while(w.firstChild){w.removeChild(w.firstChild);}</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "alpha"));
    assert_non_null(view_find_text(p.view, "charlie"));
    tab_page_free(&p);
    tab_close(t);
}

/* Given a page with a <noscript> fallback and a script, When loaded with
 * run_js, Then the fallback text is absent from the view. Regression lock:
 * the pre-script preserve snapshot was built with js_enabled=0, inflating
 * its block count with the fallback so the fuller-view heuristic picked it
 * even with JS on. */
static void test_load_ex_noscript_hidden_with_js(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p>hello</p>"
        "<noscript>enable-js-fallback</noscript>"
        "<script>void 0;</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int saw_fallback = 0, saw_hello = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const char *txt = pv_at(p.view, i)->text;
        if (txt != NULL && strstr(txt, "enable-js-fallback") != NULL) saw_fallback = 1;
        if (txt != NULL && strstr(txt, "hello") != NULL) saw_hello = 1;
    }
    assert_false(saw_fallback);
    assert_true(saw_hello);
    tab_page_free(&p);
    tab_close(t);
}

/* HTMLMediaElement facade: a <video> element wrapper exposes canPlayType /
 * play (Promise) / attribute-reflected muted, and new Audio() constructs a
 * media-capable element -- without throwing and without any network. */
static void test_load_ex_media_element_facade(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<video id=\"v\" muted><source src=\"a.webm\" type=\"video/webm\">"
        "<source src=\"a.mp4\" type=\"video/mp4\"></video>"
        "<script>var v=document.getElementById('v');"
        "var au=new Audio('b.mp3');"
        "document.title=[v.canPlayType('video/mp4'),"
        "v.canPlayType('application/vnd.apple.mpegurl')||'none',"
        "v.canPlayType('audio/flac')||'none',"
        "typeof v.play().then,v.muted,au.tagName].join('|');"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "maybe|none|maybe|function|true|AUDIO");
    tab_page_free(&p);
    tab_close(t);
}

/* The session's jar is the parent's (spec/cookie.md): the worker asks it for every write and for the
 * first read after anything that may have changed it. */
static char g_jar[256], g_jar_url[128];
static int g_jar_asked;
static char *test_jar(const char *url, const char *top, const char *set) {
    assert_true(top == NULL || strcmp(top, "https://top.example") == 0);
    ++g_jar_asked;
    snprintf(g_jar_url, sizeof g_jar_url, "%s", url);
    if (set != NULL) {
        size_t n = strlen(g_jar);
        snprintf(g_jar + n, sizeof g_jar - n, "%s%.*s", n ? "; " : "", (int)strcspn(set, ";"), set);
    }
    return strdup(g_jar);
}

static void test_cookies_go_through_the_parent(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><p id=b>x</p><script>"
        "for(var i=0;i<50;i++) document.cookie; document.title=document.cookie; document.cookie='newpref=42; path=/';"
        "document.getElementById('b').onclick=function(){ document.cookie='token=late'; document.title=document.cookie; };"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_set_cookie_jar(t, test_jar, "https://top.example");
    snprintf(g_jar, sizeof g_jar, "sid=abc");
    g_jar_asked = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://trusted.example/a", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "sid=abc");
    assert_string_equal(g_jar, "sid=abc; newpref=42");
    assert_string_equal(g_jar_url, "https://trusted.example/a");
    assert_int_equal(g_jar_asked, 2);                       /* one read for the fifty, one write */
    dom_node_id btn = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->text != NULL && strstr(pv_at(p.view, i)->text, "x") != NULL) btn = pv_at(p.view, i)->node_id;
    tab_page_free(&p);
    /* a write long after the load -- what a login does -- reaches the jar too */
    snprintf(g_jar, sizeof g_jar, "csrf=2");
    assert_int_equal(tab_click(t, btn, &p), TAB_OK);
    assert_string_equal(g_jar, "csrf=2; token=late");
    tab_page_free(&p);
    tab_close(t);
}

/* indexedDB (memory only) exists for a trusted host and is undefined for any other. */
static void test_indexeddb_only_for_trusted_host(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><script>document.title=typeof indexedDB+','+typeof IDBKeyRange;</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://untrusted.example/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "undefined,undefined");
    tab_page_free(&p);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://trusted.example/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "object,function");
    tab_page_free(&p);
    tab_close(t);
}

/* The user's identity override (spec/identity.md) crosses to the worker: navigator carries it for
 * any host, but only a trusted host learns the fixed place; the rest are refused, as when a user says no. */
static void test_identity_override_reaches_worker(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><script>"
        "var id=navigator.userAgent+'|'+navigator.language+'|';"
        "navigator.geolocation.getCurrentPosition(function(p){ document.title=id+p.coords.latitude+','+p.coords.accuracy; },"
        " function(e){ document.title=id+'refused '+e.code; });"
        "</script></body></html>";
    static const char ID[] = "ua=Mozilla/5.0 Mine|lang=es-AR,en|geo=-34.600000,-58.380000,30.0";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_identity(t, ID);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://untrusted.example/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "Mozilla/5.0 Mine|es-AR|refused 1");        /* untrusted: every request is refused */
    tab_page_free(&p);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://trusted.example/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "Mozilla/5.0 Mine|es-AR|-34.6,30");         /* trusted + fixed place */
    tab_page_free(&p);
    tab_set_identity(t, "ua=bad\x01ctl|lang=zz");                             /* unreadable field: default UA */
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://trusted.example/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(strstr(p.title, "Firefox"));
    assert_non_null(strstr(p.title, "|zz|refused 1"));                       /* the valid field survives */
    tab_page_free(&p);
    tab_close(t);
}

/* Untrusted host (net off): the cookie jar stays disabled -- document.cookie is '' even
 * if the parent were to seed it, and nothing is dumped back (Zero Knowledge default). */
static void test_load_no_session_cookies_when_untrusted(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>document.title='['+document.cookie+']';document.cookie='x=1';</script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);                 /* untrusted */
    tab_set_cookie_jar(t, test_jar, NULL);           /* never asked */
    g_jar_asked = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://untrusted.example/",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "[]");        /* document.cookie is empty */
    assert_int_equal(g_jar_asked, 0);
    tab_page_free(&p);
    tab_close(t);
}

/* Live JS construction (Hito 20c): a script builds a node and an onload handler
 * mutates it; both must be reflected in the worker's returned view. */
static void test_load_ex_builds_dom_and_fires_onload(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><div id=\"root\"></div>"
        "<script>"
        "var s=document.createElement('p'); s.textContent='created';"
        "document.getElementById('root').appendChild(s);"
        "window.onload=function(){ var q=document.createElement('p');"
        "q.textContent='onloaded'; document.getElementById('root').appendChild(q); };"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int saw_created = 0, saw_onloaded = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const char *txt = pv_at(p.view, i)->text;
        if (txt != NULL && strcmp(txt, "created") == 0) saw_created = 1;
        if (txt != NULL && strcmp(txt, "onloaded") == 0) saw_onloaded = 1;
    }
    assert_true(saw_created);   /* createElement+appendChild rendered */
    assert_true(saw_onloaded);  /* onload handler ran (synthetic pump) */
    tab_page_free(&p);
    tab_close(t);
}

/* innerHTML (Hito 20d): a script replaces a container's markup; the parsed content
 * renders, and ephemeral storage / empty cookie do not break the script. */
static void test_load_ex_inner_html_renders(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><div id=\"slot\">old</div>"
        "<script>localStorage.setItem('x','1');"
        "if(document.cookie===''){"
        "document.getElementById('slot').innerHTML='<b>NEWHTML</b>';}"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int saw_new = 0, saw_old = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const char *txt = pv_at(p.view, i)->text;
        if (txt != NULL && strcmp(txt, "NEWHTML") == 0) saw_new = 1;
        if (txt != NULL && strcmp(txt, "old") == 0) saw_old = 1;
    }
    assert_true(saw_new);
    assert_false(saw_old);
    tab_page_free(&p);
    tab_close(t);
}

/* With JS off (the default tab_load), the same script does NOT run: title and text
 * are unchanged (Secure by Default). */
static void test_load_without_js_does_not_run_script(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>Old</title></head><body>"
        "<p id=\"out\">before</p>"
        "<script>document.title='New';"
        "document.getElementById('out').textContent='after';</script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "Old");
    int saw_before = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const char *txt = pv_at(p.view, i)->text;
        if (txt != NULL && strcmp(txt, "before") == 0) saw_before = 1;
    }
    assert_true(saw_before);
    tab_page_free(&p);
    tab_close(t);
}

/* Finds a console entry at the given level whose text contains needle. */
static const fb_entry *console_find(const fb_buffer *log, int level, const char *needle) {
    for (size_t i = 0; i < fb_buffer_count(log); ++i) {
        const fb_entry *e = fb_buffer_at(log, i);
        if (e != NULL && e->level == level && strstr(e->text, needle) != NULL) return e;
    }
    return NULL;
}

/* Freebug (FB-1): with run_js, the page's console.* output and any uncaught script
 * error are captured and delivered to the parent in tab_page.console. */
static void test_load_captures_console_and_error(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>console.log('hi', 42); console.warn('careful'); nope_fn();</script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);

    /* console.log args space-joined, captured as FB_LOG. */
    assert_non_null(console_find(&p.console, FB_LOG, "hi 42"));
    /* console.warn captured as FB_WARN. */
    assert_non_null(console_find(&p.console, FB_WARN, "careful"));
    /* The ReferenceError from nope_fn() surfaced as an FB_ERROR entry. */
    assert_non_null(console_find(&p.console, FB_ERROR, "nope_fn"));

    tab_page_free(&p);
    tab_close(t);
}

/* Per-script isolation (browser semantics): an uncaught error in the FIRST inline
 * <script> must NOT abort later scripts. Before this, all scripts were concatenated
 * into one eval, so the first throw killed every following script -- the root cause
 * of "loads nothing" on script-heavy pages (e.g. google.com). The first script's
 * error is still surfaced to the console; the second script still mutates the title. */
static void test_load_isolates_script_errors(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>Old</title></head><body>"
        "<script>throws_undefined_fn();</script>"            /* script #1: throws */
        "<script>document.title='SECOND_RAN';"               /* script #2: must run */
        "console.log('second ok');</script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);

    /* Script #1's error was isolated and reported... */
    assert_non_null(console_find(&p.console, FB_ERROR, "throws_undefined_fn"));
    /* ...and script #2 still executed (title mutated + log emitted). */
    assert_non_null(p.title);
    assert_string_equal(p.title, "SECOND_RAN");
    assert_non_null(console_find(&p.console, FB_LOG, "second ok"));

    tab_page_free(&p);
    tab_close(t);
}

/* FB error locations (Hito 24): an uncaught error reports the inline script name
 * ("inline #N") plus the line and column of its throw site, carried across the IPC
 * pipe into tab_page.console. The 2nd inline script throws on its 2nd line so a
 * non-trivial line number is asserted. */
static void test_load_error_carries_location(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>var ok=1;</script>"                       /* inline #1: clean */
        "<script>var a=2;\nnull.boom;</script>"             /* inline #2: throws on line 2 */
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);

    const fb_entry *e = console_find(&p.console, FB_ERROR, "TypeError");
    assert_non_null(e);
    assert_non_null(e->file);
    assert_string_equal(e->file, "inline #2");
    assert_int_equal(e->line, 2);
    assert_true(e->col > 0);

    tab_page_free(&p);
    tab_close(t);
}

/* Element-wrapper completeness (Hito 24): the exact google.com startup idioms that
 * previously threw -- dataset.X, hasAttribute, removeAttribute, src.substring -- now
 * run clean end-to-end through the worker. Title is set only if all four succeed. */
static void test_load_element_wrapper_idioms(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>old</title></head><body>"
        "<img id=\"m\" src=\"x.png\" data-ved=\"v1\">"
        "<script>"
        "var b=document.getElementById('m');"
        "var ved=b.dataset.ved;"                            /* was: 'ved' of undefined */
        "var has=b.hasAttribute('data-ved');"               /* was: not a function */
        "b.removeAttribute('id');"                          /* was: not a function */
        "var pre=b.src.substring(0,1);"                     /* was: 'substring' of undefined */
        "if(ved==='v1'&&has===true&&pre==='x') document.title='ALL_OK';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);

    /* No error captured, and every idiom worked (title only set when all pass). */
    assert_null(console_find(&p.console, FB_ERROR, "TypeError"));
    assert_non_null(p.title);
    assert_string_equal(p.title, "ALL_OK");

    tab_page_free(&p);
    tab_close(t);
}

/* document.fonts stub: a feature-detecting script that calls document.fonts.load()/
 * .check() must not throw (this exact call -- document.fonts.load -- is what produced
 * google.com's "cannot read property 'load' of undefined"). The stub is benign. */
static void test_load_document_fonts_stub(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>document.fonts.load('10pt X').catch(function(){});"
        "document.title = document.fonts.check('10pt X') ? 'FONTS_OK' : 'FONTS_BAD';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    /* No uncaught error, and the script ran to completion. */
    assert_int_equal((int)fb_buffer_count(&p.console), 0);
    assert_non_null(p.title);
    assert_string_equal(p.title, "FONTS_OK");
    tab_page_free(&p);
    tab_close(t);
}

/* Freebug (FB-1): a no-JS load runs no scripts, so the console is empty. */
static void test_load_without_js_has_empty_console(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>console.log('should not run');</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_int_equal((int)fb_buffer_count(&p.console), 0);
    tab_page_free(&p);
    tab_close(t);
}

/* Freebug (FB-1): the REPL (tab_eval) returns the value AND the console output the
 * evaluation produced, each eval reporting only its own transcript. */
static void test_eval_captures_console_output(void **state) {
    (void)state;
    static const char H[] = "<html><body><p>x</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    tab_page_free(&p);

    tab_eval_result r;
    assert_int_equal(tab_eval(t, "console.log('repl', 2+2); 7", 27, &r), TAB_OK);
    assert_int_equal(r.is_exception, 0);
    assert_string_equal(r.value, "7");
    assert_int_equal((int)fb_buffer_count(&r.console), 1);
    assert_int_equal(fb_buffer_at(&r.console, 0)->level, FB_LOG);
    assert_string_equal(fb_buffer_at(&r.console, 0)->text, "repl 4");
    tab_eval_result_free(&r);

    /* A second eval reports only ITS own console, not the first eval's. */
    assert_int_equal(tab_eval(t, "1+1", 3, &r), TAB_OK);
    assert_string_equal(r.value, "2");
    assert_int_equal((int)fb_buffer_count(&r.console), 0);
    tab_eval_result_free(&r);

    tab_close(t);
}

/* Real location (Hito 20e): the page URL passed to tab_load_full backs a real
 * location object the page's JS can read (no scripts need run for the read). */
static void test_load_full_location_is_real(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><p>x</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1,
                                   "https://example.com:8443/a/b?q=1#h",
                                   0, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "location.hostname", "example.com");
    expect_eval(t, "location.port", "8443");
    expect_eval(t, "location.pathname", "/a/b");
    expect_eval(t, "location.protocol", "https:");
    tab_close(t);
}

/* JS navigation (Hito 20e): an allowlisted inline script setting location.href is
 * reported as a gated nav_url (resolved against the page URL by the trusted parent). */
static void test_js_navigation_absolute(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>location.href='https://example.org/landing';</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://example.com/",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(p.nav_url);
    assert_string_equal(p.nav_url, "https://example.org/landing");
    assert_int_equal(p.nav_replace, 0);
    tab_page_free(&p);
    tab_close(t);
}

static void test_js_navigation_relative_resolved(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body>"
        "<script>location.replace('/c');</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://example.com/a/b",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(p.nav_url);
    assert_string_equal(p.nav_url, "https://example.com/c"); /* resolved by parent */
    assert_int_equal(p.nav_replace, 1);                      /* location.replace */
    tab_page_free(&p);
    tab_close(t);
}

/* <meta http-equiv=refresh>: where a page that has just loaded goes, or "" (spec/js_dom.md 7e.2). */
static void refresh_goes(const char *head, const char *want) {
    char h[768];
    snprintf(h, sizeof h, "<html><head>%s</head><body>x<script>1</script></body></html>", head);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, h, strlen(h), "https://example.com/a/b", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.nav_url != NULL ? p.nav_url : "", want);
    if (want[0] != '\0') assert_int_equal(p.nav_replace, 1);
    tab_page_free(&p);
    tab_close(t);
}

static void test_meta_refresh(void **state) {
    (void)state;
#define REFRESH(c) "<meta http-equiv=\"Refresh\" content=\"" c "\">"
    refresh_goes(REFRESH("0;url=/c"), "https://example.com/c");
    refresh_goes(REFRESH("0; URL = '/c?x=1' junk"), "https://example.com/c?x=1");
    refresh_goes(REFRESH(" 0 https://example.org/d"), "https://example.org/d");
    refresh_goes(REFRESH(".5,c"), "https://example.com/a/c");
    refresh_goes("<base href='https://example.org/z/'>" REFRESH("0;url=c"), "https://example.org/z/c");
    refresh_goes(REFRESH("nothing") REFRESH("0;url=/first") REFRESH("0;url=/second"), "https://example.com/first");
    refresh_goes(REFRESH("30;url=/later"), "");
    refresh_goes(REFRESH("0x;url=/c"), "");
    refresh_goes(REFRESH("0;url=javascript:location='/js'"), "");
    refresh_goes(REFRESH("0;url=http://example.com/plain"), "");
    refresh_goes("<noscript>" REFRESH("0;url=/noscript") "</noscript>", "");
    refresh_goes("<meta name=refresh content='0;url=/c'>", "");
#undef REFRESH
}

/* Fail-closed gate: the parent rejects a downgrade / foreign-scheme nav (a fragment is
 * reported as a same-document fragment, spec/anchor.md 3b),
 * so a hostile or compromised worker cannot drive the browser off-policy. */
static void test_js_navigation_unsafe_is_blocked(void **state) {
    (void)state;
    static const char DOWNGRADE[] =
        "<html><body><script>location.href='http://evil.test/';</script></body></html>";
    static const char FOREIGN[] =
        "<html><body><script>location.href='javascript:alert(1)';</script></body></html>";
    static const char FRAGMENT[] =
        "<html><body><script>location.href='#section';</script></body></html>";
    const char *cases[] = { DOWNGRADE, FOREIGN, FRAGMENT };
    for (size_t i = 0; i < 3; ++i) {
        tab *t = NULL;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_page p;
        assert_int_equal(tab_load_full(t, cases[i], strlen(cases[i]),
                                       "https://example.com/", 1, 0, 0, &p), TAB_OK);
        if (i < 2) {
            assert_true(p.nav_url == NULL || p.nav_url[0] == '\0'); /* no navigation */
            assert_null(p.nav_fragment);
        } else {   /* spec/anchor.md 3b: THIS document's fragment, never another load */
            assert_non_null(p.nav_fragment);
            assert_string_equal(p.nav_fragment, "section");
            assert_true(p.nav_url == NULL
                        || strcmp(p.nav_url, "https://example.com/#section") == 0);
        }
        tab_page_free(&p);
        tab_close(t);
    }
}

/* With JS off the navigating script never runs: no nav request (Secure by Default). */
static void test_no_js_no_navigation(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><script>location.href='https://example.org/';</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://example.com/",
                                   0, 0, 0, &p), TAB_OK);
    assert_true(p.nav_url == NULL || p.nav_url[0] == '\0');
    tab_page_free(&p);
    tab_close(t);
}

static void test_load_null_and_too_large(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(NULL, HTML, 4, &p), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_load(t, HTML, 4, NULL), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_load(t, NULL, 4, &p), TAB_ERR_NULL_ARG);
    /* Length cap checked in the parent before any IPC; child stays alive. */
    assert_int_equal(tab_load(t, "x", TAB_MAX_INPUT + 1, &p), TAB_ERR_TOO_LARGE);
    assert_true(tab_alive(t));
    tab_close(t);
}

/* --- eval: sees the DOM bound in the child --- */

/* The Freebug command-line API lives in the REPL worker only: the page's own scripts ran
 * without it (a hostile or curious page cannot probe for it), and the REPL gets it. */
static void test_repl_gets_command_line_api(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "typeof $$ + ',' + typeof inspect", "function,function");
    expect_eval(f->t, "$$('p').length", "2");
    expect_eval(f->t, "inspect($('#main')).tag + ',' + keys({a:1}).join()", "div,a");
}

static void test_eval_sees_dom(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "__dom.nodeCount() > 0", "true");
    expect_eval(f->t, "__dom.getElementById('main') !== null", "true");
    expect_eval(f->t, "__dom.tagName(__dom.getElementById('main'))", "div");
    expect_eval(f->t, "__dom.getAttribute(__dom.getElementById('main'),'class')", "box");
}

/* The confined worker derives its engine stack cap from the process stack BEFORE seccomp (getrlimit
 * is not allowed afterwards), so real recursion depth is in the thousands and runaway recursion is
 * still a catchable RangeError -- not the ~180 frames of the old fixed 256 KiB, nor a SIGSYS kill. */
static void test_worker_deep_recursion_and_runaway(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "var fr=function(n){return n?1+fr(n-1):0}; fr(2000)", "2000");
    expect_eval(f->t, "var gr=function(){return gr()+1}; try{ gr(); 'no' }catch(e){ e instanceof InternalError && e.message==='too much recursion' ? 'caught' : 'other' }",
                "caught");
    expect_eval(f->t, "1+1", "2");   /* the worker is still alive and answering */
}

/* --- eval: sees the normalized anti-fp environment --- */

static void test_eval_sees_env(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "navigator.language", "en-US");
    expect_eval(f->t, "navigator.userAgent.indexOf('Firefox') >= 0", "true");
    expect_eval(f->t, "screen.width === 1920 && screen.height === 1080", "true");
    expect_eval(f->t, "Date.now() % 100", "0");
    expect_eval(f->t, "typeof __fpCanvas.readback", "function");
    /* the seam is not a page-visible name: `canvas`/`audio` are free globals, as in Firefox
     * (get.webgl.org's `canvas = getElementById(...)` silently kept the host object) */
    expect_eval(f->t, "typeof canvas + ',' + typeof audio + ',' + Object.keys(window).indexOf('__fpCanvas')",
                "undefined,undefined,-1");
    expect_eval(f->t, "canvas = 5; audio = 6; canvas + audio", "11");
}

/* SOP/CORS confidentiality (gap audit #2): the JS sandbox exposes NO way to make a
 * network request or open a cross-origin browsing context, so it can never READ
 * cross-origin data -- the canonical CORS threat (reading a cross-origin response)
 * is structurally absent, on top of the worker having no network at all (CLONE_NEWNET
 * + seccomp blocks socket/connect). document.cookie is present but empty (Zero
 * Knowledge), so there is nothing to exfiltrate even via the page's own loads. If a
 * future change adds a fetch-like API, this test fires and forces same-origin/CORS
 * enforcement to be added alongside it. */
static void test_eval_no_network_or_cross_origin_api(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "typeof fetch", "undefined");
    expect_eval(f->t, "typeof XMLHttpRequest", "undefined");
    expect_eval(f->t, "typeof WebSocket", "undefined");
    expect_eval(f->t, "typeof EventSource", "undefined");
    expect_eval(f->t, "typeof navigator.sendBeacon", "undefined");
    expect_eval(f->t, "typeof importScripts", "undefined");
    expect_eval(f->t, "typeof Image", "undefined");
    expect_eval(f->t, "typeof postMessage", "undefined");
    expect_eval(f->t, "typeof open", "undefined");          /* no window.open / new window */
    expect_eval(f->t, "typeof document.cookie", "string");  /* present but... */
    expect_eval(f->t, "document.cookie", "");               /* ...empty: nothing to steal */
}

/* --- XMLHttpRequest / fetch: parent-gated network (allow.conf AND js.conf) --- */

/* Stub parent fetcher: returns a fixed 200/"PONG" body, but REFUSES any "blocked.example"
 * host -- standing in for the real parent's hostblock/realm/TLS policy. */
static int stub_fetch(void *ctx, const char *method, const char *url,
                      const char *body, size_t body_len,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (url == NULL || strstr(url, "blocked.example") != NULL) return -1; /* policy refusal */
    *ob = strdup("PONG"); *ol = 4;
    *oct = strdup("text/plain");
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    *st = 200;
    return 0;
}

/* Slow stub: counts how many fetches run AT THE SAME TIME (the parent must serve async
 * XHRs in parallel) and answers with the URL it was asked for. */
static pthread_mutex_t g_conc_lock = PTHREAD_MUTEX_INITIALIZER;
static int g_conc_now, g_conc_max;
static int slow_fetch(void *ctx, const char *method, const char *url,
                      const char *body, size_t body_len,
                      int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    pthread_mutex_lock(&g_conc_lock);
    if (++g_conc_now > g_conc_max) g_conc_max = g_conc_now;
    pthread_mutex_unlock(&g_conc_lock);
    usleep(150 * 1000);
    pthread_mutex_lock(&g_conc_lock);
    --g_conc_now;
    pthread_mutex_unlock(&g_conc_lock);
    char buf[128];
    int n = snprintf(buf, sizeof buf, "R:%s", url);
    *ob = strdup(buf); *ol = (size_t)n; *oct = strdup("text/plain"); *st = 200;
    return (*ob != NULL && *oct != NULL) ? 0 : -1;
}

/* Four ASYNC XHRs plus one fetch(): they overlap in the parent (>= 3 at once), every callback
 * fires with its own body in issue order, and a SYNC XHR keeps answering inline. */
static void test_async_subrequests_run_in_parallel(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, slow_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title></title></head><body><script>"
        "var out=[];"
        "for(var i=0;i<4;i++){ (function(i){ var x=new XMLHttpRequest(); x.open('GET','https://api.test/'+i);"
        "  x.onload=function(){ out.push(x.responseText); document.title=out.join('|'); }; x.send(); })(i); }"
        "fetch('https://api.test/f').then(function(r){return r.text();}).then(function(t){ out.push(t); document.title=out.join('|'); });"
        "var s=new XMLHttpRequest(); s.open('GET','https://api.test/sync',false); s.send(); window.syncText=s.responseText;"
        "</script></body></html>";
    g_conc_now = g_conc_max = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "R:https://api.test/0|R:https://api.test/1|R:https://api.test/2|"
                                 "R:https://api.test/3|R:https://api.test/f");
    assert_true(g_conc_max >= 3);
    tab_page_free(&p);
    expect_eval(t, "window.syncText", "R:https://api.test/sync");
    /* Network panel: the parent's own wall time per request (the page's clock is normalized, so
     * only the parent can measure it) and the headers, readable through net(). */
    expect_eval(t, "var n=net(), a=n.filter(function(e){return e.ms>=0;});"
                   "[n.length, a.length, a.every(function(e){return e.ms>=100&&e.ms<5000;}),"
                   "typeof n[0].reqHeaders, typeof n[0].respHeaders].join()", "6,5,true,string,string");
    tab_close(t);
}


/* "Entrega con plazo" (spec/subreq_async.md): one request to a dead host (3 s here) does not
 * hold the first view back past FC_NET_LOAD_SETTLE_MS nor the requests issued after it: both fast
 * replies land at load (completion order, as in a browser), the slow one on a later tick, and the
 * worker keeps asking for ticks until it does. */
static int dead_host_fetch(void *ctx, const char *method, const char *url,
                           const char *body, size_t body_len,
                           int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (strstr(url, "dead") != NULL) usleep(3000 * 1000);
    *ob = strdup(strstr(url, "dead") != NULL ? "D" : "F"); *ol = 1;
    *oct = strdup("text/plain"); *st = 200;
    return (*ob != NULL && *oct != NULL) ? 0 : -1;
}

static void test_slow_async_request_does_not_hold_first_view(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, dead_host_fetch, NULL);
    tab_set_async_fetcher(t, dead_host_fetch, NULL, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>-</title></head><body><script>"
        "var out=[]; function go(u){ var x=new XMLHttpRequest(); x.open('GET',u);"
        "  x.onload=function(){ out.push(x.responseText); document.title=out.join(''); }; x.send(); }"
        "go('https://api.test/fast'); go('https://ads.test/dead'); go('https://api.test/fast2');"
        "</script></body></html>";
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    clock_gettime(CLOCK_MONOTONIC, &b);
    long ms = (long)((b.tv_sec - a.tv_sec) * 1000L + (b.tv_nsec - a.tv_nsec) / 1000000L);
    assert_true(ms < FC_NET_LOAD_SETTLE_MS + 1000);
    assert_string_equal(p.title, "FF");                /* fast2 does not wait behind the dead one */
    assert_true(p.next_timer_ms >= 0 && p.next_timer_ms <= FC_NET_POLL_MS);
    int rounds = 0;
    while (rounds++ < 100) {
        usleep((useconds_t)p.next_timer_ms * 1000u);
        tab_page q;
        assert_int_equal(tab_tick(t, p.next_timer_ms, &q), TAB_OK);
        tab_page_keep_view(&p, &q);
        tab_page_free(&p);
        p = q;
        if (p.title != NULL && strcmp(p.title, "FFD") == 0) break;
    }
    assert_non_null(p.title);
    assert_string_equal(p.title, "FFD");
    assert_true(p.next_timer_ms < 0);                  /* nothing pending: ticks stop */
    tab_page_free(&p);
    tab_close(t);
}


/* Dynamic <script src> (js_dom_ext): the fetch is async. A script from a dead host does not
 * hold the page's first view nor the scripts after it; async=false scripts keep insertion order
 * even when the first one is the slower. */
static int script_host_fetch(void *ctx, const char *method, const char *url,
                             const char *body, size_t body_len,
                             int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    char js[128];
    if (strstr(url, "dead") != NULL) usleep(3000 * 1000);
    if (strstr(url, "slow") != NULL) usleep(300 * 1000);
    const char *name = strrchr(url, '/');
    int n = snprintf(js, sizeof js, "out.push('%s');document.title=out.join('');", name != NULL ? name + 1 : "?");
    *ob = strdup(js); *ol = (size_t)n;
    *oct = strdup("application/javascript"); *st = 200;
    return (*ob != NULL && *oct != NULL) ? 0 : -1;
}

static void test_dynamic_script_from_dead_host_does_not_block(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, script_host_fetch, NULL);
    tab_set_async_fetcher(t, script_host_fetch, NULL, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>-</title></head><body><script>"
        "var out=[]; function add(u,ord){ var s=document.createElement('script'); if(ord) s.async=false;"
        "  s.src=u; document.head.appendChild(s); }"
        "add('https://ads.test/dead',0); add('https://cdn.test/slowA',1); add('https://cdn.test/B',1);"
        "</script></body></html>";
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://cdn.test/", 1, 0, 0, &p), TAB_OK);
    clock_gettime(CLOCK_MONOTONIC, &b);
    long ms = (long)((b.tv_sec - a.tv_sec) * 1000L + (b.tv_nsec - a.tv_nsec) / 1000000L);
    assert_true(ms < 2500);
    assert_non_null(p.title);
    assert_string_equal(p.title, "slowAB");            /* ordered pair ran, in order, at load */
    int rounds = 0;
    while (rounds++ < 100 && p.next_timer_ms >= 0) {
        usleep((useconds_t)p.next_timer_ms * 1000u);
        tab_page q;
        assert_int_equal(tab_tick(t, p.next_timer_ms, &q), TAB_OK);
        tab_page_keep_view(&p, &q);
        tab_page_free(&p);
        p = q;
        if (p.title != NULL && strcmp(p.title, "slowABdead") == 0) break;
    }
    assert_string_equal(p.title, "slowABdead");        /* the late one still runs when it lands */
    tab_page_free(&p);
    tab_close(t);
}


/* A parser-inserted <script async src> from a dead host blocks neither the scripts after it nor
 * the first view, and still runs (and fires `load` on its element) when it lands. */
static void test_parser_async_script_does_not_block(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, script_host_fetch, NULL);
    tab_set_async_fetcher(t, script_host_fetch, NULL, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>-</title><script>var out=[];</script>"
        "<script async src=\"https://ads.test/dead\" id=\"ad\"></script>"
        "<script>document.getElementById('ad').addEventListener('load',function(){ out.push('L'); document.title=out.join(''); });</script>"
        "<script src=\"https://cdn.test/B\"></script></head><body></body></html>";
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://cdn.test/", 1, 0, 0, &p), TAB_OK);
    clock_gettime(CLOCK_MONOTONIC, &b);
    long ms = (long)((b.tv_sec - a.tv_sec) * 1000L + (b.tv_nsec - a.tv_nsec) / 1000000L);
    assert_true(ms < 2500);
    assert_non_null(p.title);
    assert_string_equal(p.title, "B");
    int rounds = 0;
    while (rounds++ < 100 && p.next_timer_ms >= 0) {
        usleep((useconds_t)p.next_timer_ms * 1000u);
        tab_page q;
        assert_int_equal(tab_tick(t, p.next_timer_ms, &q), TAB_OK);
        tab_page_keep_view(&p, &q);
        tab_page_free(&p);
        p = q;
        if (p.title != NULL && strcmp(p.title, "BdeadL") == 0) break;
    }
    assert_string_equal(p.title, "BdeadL");
    tab_page_free(&p);
    tab_close(t);
}


/* Without a stable fetcher (headless, frames) every drain waits for every reply, as before:
 * the export is deterministic and nothing outlives the load's fetcher. */
static void test_without_async_fetcher_load_waits_for_all(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, dead_host_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>-</title></head><body><script>"
        "var out=[]; function go(u){ var x=new XMLHttpRequest(); x.open('GET',u);"
        "  x.onload=function(){ out.push(x.responseText); document.title=out.join(''); }; x.send(); }"
        "go('https://ads.test/dead'); go('https://api.test/fast');"
        "</script></body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_int_equal((int)strlen(p.title), 2);         /* both landed before the first view */
    tab_page_free(&p);
    tab_close(t);
}

/* Closing a tab never waits for a hung deferred request; the context the request may still
 * use is freed exactly once, after it ends (spec/subreq_async.md, "Fetcher estable y abandono"). */
static int g_netctx_freed;
static void netctx_free(void *c) { (void)c; g_netctx_freed++; }

static void test_close_abandons_hung_request(void **state) {
    (void)state;
    g_netctx_freed = 0;
    static int ctxmark;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, dead_host_fetch, NULL);
    tab_set_async_fetcher(t, dead_host_fetch, &ctxmark, netctx_free);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>-</title></head><body><script>"
        "var x=new XMLHttpRequest(); x.open('GET','https://ads.test/dead'); x.send();"
        "</script></body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    tab_close(t);
    clock_gettime(CLOCK_MONOTONIC, &b);
    long ms = (long)((b.tv_sec - a.tv_sec) * 1000L + (b.tv_nsec - a.tv_nsec) / 1000000L);
    assert_true(ms < 1000);
    assert_int_equal(g_netctx_freed, 0);
    for (int i = 0; i < 400 && g_netctx_freed == 0; ++i) usleep(10 * 1000);
    assert_int_equal(g_netctx_freed, 1);
    /* a tab that never issued a deferred request frees its context at close */
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_async_fetcher(t, dead_host_fetch, &ctxmark, netctx_free);
    tab_close(t);
    assert_int_equal(g_netctx_freed, 2);
}

#define XHR_PAGE(URL) \
    "<!DOCTYPE html><html><head><title>x</title></head><body><script>" \
    "var x=new XMLHttpRequest();x.open('GET','" URL "');" \
    "x.onloadend=function(){document.title=x.status+':'+x.responseText;};x.send();</script></body></html>"

/* With net allowed (host in allow.conf AND js.conf) the page's XHR reaches the parent
 * fetcher and the response is visible to script. */
static void test_xhr_works_when_net_allowed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = XHR_PAGE("https://api.test/d");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "200:PONG");  /* the XHR body reached the script */
    tab_page_free(&p);
    expect_eval(t, "typeof XMLHttpRequest", "function");
    expect_eval(t, "typeof fetch", "function");
    /* the rest of the trusted runtime, on the REAL navigator: nothing is an own property
     * (spec/js_native.md) -- sendBeacon and every identity field sit on Navigator.prototype */
    expect_eval(t, "typeof navigator.sendBeacon", "function");
    expect_eval(t, "typeof Worker", "function");
    expect_eval(t, "Object.getOwnPropertyNames(navigator).length+','+('sendBeacon' in Navigator.prototype)"
                   "+','+(navigator instanceof Navigator)", "0,true,true");
    /* ...and the worker sealed the surface before the page ran. */
    expect_eval(t, "/\\[native code\\]/.test(''+fetch)+','+String(window)", "true,[object Window]");
    tab_close(t);
}

/* Default (net not allowed): XHR/fetch stay undefined -- Same-Origin-by-construction holds
 * for every site not in BOTH lists. The script's `new XMLHttpRequest` throws, so the title
 * is never reassigned. */
static void test_xhr_undefined_when_net_not_allowed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_fetch, NULL);
    /* net_allowed left at its default (0) */
    static const char H[] = XHR_PAGE("https://api.test/d");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "x");          /* script threw: title unchanged */
    tab_page_free(&p);
    expect_eval(t, "typeof XMLHttpRequest", "undefined");
    expect_eval(t, "typeof fetch", "undefined");
    expect_eval(t, "typeof Worker", "undefined");
    tab_close(t);
}

/* Even with net allowed, the trusted parent refuses a blocked host: the XHR completes with
 * status 0 and an empty body (fail-closed). Proves the gate is the PARENT's, not the page's. */
static void test_xhr_blocked_host_refused_by_parent(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = XHR_PAGE("https://blocked.example/track");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "0:");         /* refused: status 0, empty body */
    tab_page_free(&p);
    tab_close(t);
}

/* --- external <script src> (Hito 24 EXT): parent-gated fetch + document order --- */

/* Stub parent fetcher for external scripts: serves JS bodies by URL with a proper
 * JavaScript Content-Type; refuses "blocked.example" (standing in for the parent's
 * policy) and serves one URL with a NON-JS Content-Type (type-confusion guard). */
static int stub_script_fetch(void *ctx, const char *method, const char *url,
                             const char *body, size_t body_len,
                             int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)body; (void)body_len;
    if (url == NULL || strstr(url, "blocked.example") != NULL) return -1;
    if (method == NULL || strcmp(method, "GET") != 0) return -1;
    const char *js = NULL, *ct = "text/javascript; charset=UTF-8";
    if (strstr(url, "set-title.js") != NULL) {
        js = "document.title='EXT-RAN';";
    } else if (strstr(url, "mid.js") != NULL) {
        js = "mark+='B';";
    } else if (strstr(url, "html-not-js") != NULL) {
        js = "document.title='EVIL';";
        ct = "text/html";                       /* wrong type: must NOT execute */
    } else {
        return -1;
    }
    *ob = strdup(js); *ol = strlen(js);
    *oct = strdup(ct);
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    *st = 200;
    return 0;
}

#define EXT_PAGE(SRC) \
    "<!DOCTYPE html><html><head><title>x</title></head><body>" \
    "<script src='" SRC "'></script></body></html>"

/* With net granted (allow.conf AND js.conf) an external script's bytes come from the
 * trusted parent and execute: its DOM mutation is visible in the page result. */
static void test_external_script_executes_when_net_allowed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_script_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = EXT_PAGE("https://cdn.test/set-title.js");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "EXT-RAN");
    tab_page_free(&p);
    tab_close(t);
}

/* External scripts execute IN DOCUMENT ORDER interleaved with inline ones: a later
 * inline script sees the external script's effects (exactly as a browser). */
static void test_external_script_document_order(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_script_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>x</title></head><body>"
        "<script>var mark='A';</script>"
        "<script src='https://cdn.test/mid.js'></script>"
        "<script>document.title=mark+'C';</script>"
        "</body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "ABC");
    tab_page_free(&p);
    tab_close(t);
}

/* A relative address leaves the worker absolute, against the document base (HTML 2.4.3): its own page, not
 * the tab's -- the parent of an iframe only knows the tab's -- or its first <base href>. */
static int stub_base_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                           int *st, char **ob, size_t *ol, char **oct) {
    (void)method; (void)body; (void)body_len;
    char *seen = (char *)ctx;
    size_t n = strlen(seen);
    snprintf(seen + n, 1024 - n, "%s ", url);
    int css = strstr(url, ".css") != NULL;
    *ob = strdup(css ? "p{color:red}" : "1;");
    *oct = strdup(css ? "text/css" : "text/javascript");
    *ol = strlen(*ob);
    *st = 200;
    return 0;
}

static void test_relative_addresses_use_the_document_base(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    char seen[1024] = "";
    tab_set_fetcher(t, stub_base_fetch, seen);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    static const char PLAIN[] = "<!DOCTYPE html><title>x</title><script src='a.js'></script><p>t";
    static const char BASE[] = "<!DOCTYPE html><title>x</title><base target=_top><base href='/lib/'><base href='/no/'>"
        "<link rel=stylesheet href='s.css'><script src='a.js'></script><p><a href='go'>link</a>"
        "<a href='https://o.test/z'>abs</a><a href='javascript:1'>js</a><img src='i.png' width=9 height=9>"
        "<form action='send'><input name=q></form>";
    tab_page p;
    assert_int_equal(tab_load_full(t, PLAIN, sizeof PLAIN - 1, "https://site.test/dir/page.html", 1, 0, 1, &p), TAB_OK);
    tab_page_free(&p);
    assert_string_equal(seen, "https://site.test/dir/a.js ");
    seen[0] = '\0';
    assert_int_equal(tab_load_full(t, BASE, sizeof BASE - 1, "https://site.test/dir/page.html", 1, 0, 1, &p), TAB_OK);
    assert_non_null(strstr(seen, "https://site.test/lib/a.js "));
    assert_non_null(strstr(seen, "https://site.test/lib/s.css "));
    assert_null(strstr(seen, "/dir/"));
    int ok = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind == PV_LINK && strcmp(r->text, "link") == 0) ok += strcmp(r->href, "https://site.test/lib/go") == 0;
        if (r->kind == PV_LINK && strcmp(r->text, "abs") == 0) ok += strcmp(r->href, "https://o.test/z") == 0;
        if (r->kind == PV_IMAGE) ok += strcmp(r->src, "https://site.test/lib/i.png") == 0;
        if (r->kind == PV_INPUT) ok += strcmp(r->href, "https://site.test/lib/send") == 0;
    }
    assert_int_equal(ok, 4);
    tab_page_free(&p);
    tab_close(t);
}

/* Without the network grant an external script is SKIPPED (never fetched, never run):
 * the page still loads and a Freebug warn entry records the skip. The "external src
 * never runs" doctrine still holds for every host not in BOTH lists. */
static void test_external_script_skipped_without_net(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_script_fetch, NULL);
    /* net_allowed left at its default (0) */
    static const char H[] = EXT_PAGE("https://cdn.test/set-title.js");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "x");          /* external script never ran */
    int warned = 0;
    for (size_t i = 0; i < fb_buffer_count(&p.console); i++) {
        const fb_entry *e = fb_buffer_at(&p.console, i);
        if (e != NULL && e->level == FB_WARN && strstr(e->text, "external script") != NULL)
            warned = 1;
    }
    assert_int_not_equal(warned, 0);
    tab_page_free(&p);
    tab_close(t);
}

/* A response that is not JavaScript (e.g. an HTML error page) is NOT executed
 * (type-confusion guard, fail closed); the page still loads. */
static void test_external_script_bad_ctype_not_executed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_script_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = EXT_PAGE("https://cdn.test/html-not-js");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "x");          /* body refused: never evaluated */
    tab_page_free(&p);
    tab_close(t);
}

/* Even with net granted, the trusted parent's refusal (blocked host) means the script
 * never runs -- the gate is the PARENT's policy, not the page's. */
static void test_external_script_blocked_host_refused(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_script_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = EXT_PAGE("https://blocked.example/x.js");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "x");
    tab_page_free(&p);
    tab_close(t);
}

/* --- external stylesheets (Hito 27): parent-gated, worker never touches a socket --- */

/* Observed subresource calls, reset per test: proves "no grant => zero fetches". */
static int g_css_fetch_calls;

/* Stub parent fetcher for stylesheets: serves CSS bodies by URL with a text/css
 * Content-Type; refuses "blocked.example" (standing in for the parent's policy) and
 * serves one URL with a NON-CSS Content-Type (type-confusion guard). */
static int stub_css_fetch(void *ctx, const char *method, const char *url,
                          const char *body, size_t body_len,
                          int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)body; (void)body_len;
    g_css_fetch_calls++;
    if (url == NULL || strstr(url, "blocked.example") != NULL) return -1;
    if (method == NULL || strcmp(method, "GET") != 0) return -1;
    const char *css = "p{text-align:center}", *ct = "text/css";
    if (strstr(url, "html-not-css") != NULL) ct = "text/html"; /* must NOT parse */
    else if (strstr(url, "center.css") == NULL) return -1;
    *ob = strdup(css); *ol = strlen(css);
    *oct = strdup(ct);
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    *st = 200;
    return 0;
}

#define CSS_PAGE(HREF) \
    "<!DOCTYPE html><html><head><title>x</title>" \
    "<link rel='stylesheet' href='" HREF "'></head>" \
    "<body><p>styled</p></body></html>"

static const pv_run *view_find_text(const pv_view *v, const char *needle) {
    if (v == NULL) return NULL;
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strstr(r->text, needle) != NULL) return r;
    }
    return NULL;
}

/* With the css grant, the <link rel=stylesheet> bytes come from the trusted parent
 * and feed the author-CSS cascade -- no JS required (run_js == 0). */
static void test_external_css_applied_when_allowed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    g_css_fetch_calls = 0;
    static const char H[] = CSS_PAGE("https://cdn.test/center.css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    assert_int_equal(r->text_align, CSS_ALIGN_CENTER);
    assert_int_equal(g_css_fetch_calls, 1);
    tab_page_free(&p);
    tab_close(t);
}

/* The window's real height reaches a trusted page only; any other sees the normalized 1080. */
static void test_real_viewport_height_is_for_trusted_pages(void **state) {
    (void)state;
    static const char H[] = "<body><p>x</p><script>document.title='h'+innerHeight</script></body>";
    for (int net = 0; net < 2; ++net) {
        tab *t = NULL;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_fetcher(t, stub_css_fetch, NULL);
        tab_set_net_allowed(t, net);
        tab_set_viewport(t, 1012, 640);
        tab_page p;
        assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
        tab_page_free(&p);
        expect_eval(t, "document.title", net ? "h640" : "h1080");
        tab_close(t);
    }
}

/* CSSOM over a <link>: the page reads and edits a sheet of its own origin; another origin's stays
 * closed (spec/js_cssrule.md). */
static void test_link_sheet_rules(void **state) {
    (void)state;
    static const char H[] =
        "<link rel=stylesheet href='https://site.test/center.css'><link rel=stylesheet href='https://cdn.test/center.css'>"
        "<body><p>styled</p><script>var l=document.querySelectorAll('link'),r=l[0].sheet.cssRules,o=[r.length,r[0].cssText,r[0]===l[0].sheet.cssRules[0]];"
        "try{l[1].sheet.cssRules;o.push('open')}catch(e){o.push(e.name)}"
        "l[1].disabled=true;l[1].remove();l[0].sheet.insertRule('p{text-align:right}',1);r[0].selectorText='b';"
        "o.push(r.length,l[0].sheet===document.styleSheets[0]);document.title=o.join('|')</script></body>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    assert_int_equal(r->text_align, CSS_ALIGN_RIGHT);
    tab_page_free(&p);
    expect_eval(t, "document.title", "1|p { text-align: center; }|true|SecurityError|2|true");
    tab_close(t);
}

/* Freebug's CSS panel edits a sheet of any origin, and the page is laid out with the change; the page's own
 * script still cannot read it (spec/fb_panes.md). */
static void test_freebug_edits_a_foreign_sheet(void **state) {
    (void)state;
    static const char H[] = "<link rel=stylesheet href='https://cdn.test/center.css'><body><p>styled</p></body>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(view_find_text(p.view, "styled")->text_align, CSS_ALIGN_CENTER);
    tab_page_free(&p);
    expect_eval(t, "var R=rules(document.querySelector('p')); cssLines([R[0],R[0].declarations[0]]); R[0].source", "center.css");
    expect_eval(t, "cssEdit(1,'text-align: right',0)", "");
    expect_eval(t, "getComputedStyle(document.querySelector('p')).textAlign", "right");
    expect_eval(t, "try{document.styleSheets[0].cssRules.length}catch(e){e.name}", "SecurityError");
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_int_equal(view_find_text(p.view, "styled")->text_align, CSS_ALIGN_RIGHT);
    tab_page_free(&p);
    tab_close(t);
}

/* The debugger across the pipe (spec/debugger.md). */
typedef struct stops { const char *cmd[8]; int n; char saw[8][4096]; int hold; _Atomic int in; } stops;

static char *on_stopped(void *vs, tab *t, const char *state, size_t n) {
    stops *s = (stops *)vs;
    assert_true(s->n < 8);
    size_t k = n < sizeof s->saw[0] - 1 ? n : sizeof s->saw[0] - 1;
    memcpy(s->saw[s->n], state, k);
    s->saw[s->n][k] = '\0';
    const char *c = s->cmd[s->n++];
    s->in = 1;
    while (s->hold && !tab_debug_must_go(t)) usleep(1000);
    return c != NULL ? strdup(c) : NULL;
}

static void on_poked(void *vs) { (void)vs; }

static void test_debugger_stops_a_page(void **state) {
    (void)state;
    static const char H[] = "<body><p id=o>none</p>\n<script>\nvar a = 1;\nfunction f(x){\n  a += x;\n  return a; }\nf(4);\n"
                            "setTimeout(function(){\n document.title = 'late'; }, 5);\n</script>";
    static stops s;
    memset(&s, 0, sizeof s);
    s.cmd[0] = "ex + 100";
    tab *t = NULL;
    tab_page p;
    tab_eval_result r;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_debugger(t, on_stopped, on_poked, &s);
    static const char B[] = "5\thttps://site.test/\n";
    assert_int_equal(tab_set_breaks(t, B, sizeof B - 1), TAB_OK);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    if (s.n != 2) {                      /* what the page's scripts are called */
        assert_int_equal(tab_eval(t, "sources()[0].name + ' ' + sources()[0].line", 43, &r), TAB_OK);
        fail_msg("%d stops; %s", s.n, r.value);
    }
    assert_non_null(strstr(s.saw[0], ">     5|   a += x;"));
    assert_non_null(strstr(s.saw[0], "  x = 4\n"));
    assert_non_null(strstr(s.saw[1], "  104\n"));
    expect_eval(t, "a", "5");
    expect_eval(t, "sources().length+' '+(sources(0).indexOf('var a')>=0)", "1 true");
    /* A script stopped in the background goes on when the window needs its worker. */
    static const char C[] = "9\thttps://site.test/\n";
    assert_int_equal(tab_set_breaks(t, C, sizeof C - 1), TAB_OK);
    s.hold = 1;
    s.in = 0;
    assert_int_equal(tab_tick_async(t, 50), TAB_OK);
    assert_int_equal(tab_set_breaks(t, B, sizeof B - 1), TAB_ERR_BUSY);
    for (int i = 0; i < 4000 && !s.in; ++i) usleep(1000);
    assert_int_equal(s.in, 1);
    expect_eval(t, "document.title", "late");
    assert_int_equal(tab_set_breaks(t, B, (size_t)DBG_TEXT_MAX + 1), TAB_ERR_TOO_LARGE);
    tab_close(t);
    /* Without it, nothing stops and nothing is kept. */
    assert_int_equal(tab_open(&t), TAB_OK);
    static const char D[] = "<script>debugger; document.title='x'</script>";
    assert_int_equal(tab_load_full(t, D, sizeof D - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "x");
    tab_page_free(&p);
    expect_eval(t, "typeof sources", "undefined");
    tab_close(t);
}

/* An extension's page is of its package's origin: its own sheets open, another package's do not. */
static void test_link_sheet_rules_in_extension_page(void **state) {
    (void)state;
    static const char H[] =
        "<link rel=stylesheet href='/center.css'><link rel=stylesheet href='moz-extension://other/center.css'><body><p>x</p>"
        "<script>document.title=[].map.call(document.querySelectorAll('link'),function(l){"
        "try{return l.sheet.cssRules.length}catch(e){return e.name}}).join('|')</script></body>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_css_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "moz-extension://mine/popup/index.html", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "document.title", "1|SecurityError");
    tab_close(t);
}

/* A data: stylesheet (Facebook's login page) is decoded in the worker: no request leaves it, and a
 * media type that is not CSS is still refused. */
static void test_data_url_stylesheet(void **state) {
    (void)state;
    static const char *const page[] = {
        CSS_PAGE("data:text/css; charset=utf-8;base64,cHt0ZXh0LWFsaWduOmNlbnRlcn0="),
        CSS_PAGE("data:text/css,p%7Btext-align:center%7D"),
        CSS_PAGE("data:text/html,p%7Btext-align:center%7D"),
    };
    for (int i = 0; i < 3; ++i) {
        tab *t = NULL;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_fetcher(t, stub_css_fetch, NULL);
        tab_set_css_allowed(t, 1);
        g_css_fetch_calls = 0;
        tab_page p;
        assert_int_equal(tab_load_full(t, page[i], strlen(page[i]), "https://site.test/", 0, 0, 0, &p), TAB_OK);
        const pv_run *r = view_find_text(p.view, "styled");
        assert_non_null(r);
        assert_int_equal(r->text_align == CSS_ALIGN_CENTER, i < 2);
        assert_int_equal(g_css_fetch_calls, 0);
        tab_page_free(&p);
        tab_close(t);
    }
}

/* --- @import (spec/css_import.md): imported sheets ride the same parent-gated fetch --- */

static int g_imp_calls;
static char g_imp_urls[16][128];

static int stub_import_fetch(void *ctx, const char *method, const char *url,
                             const char *body, size_t body_len,
                             int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)body; (void)body_len;
    if (url == NULL || method == NULL || strcmp(method, "GET") != 0) return -1;
    if (g_imp_calls < 16) snprintf(g_imp_urls[g_imp_calls], sizeof g_imp_urls[0], "%s", url);
    g_imp_calls++;
    const char *css = NULL;
    if (strcmp(url, "https://site.test/css/main.css") == 0)
        css = "@charset \"utf-8\";\n@import \"imp/center.css\";\np{color:#123456}";
    else if (strcmp(url, "https://site.test/css/imp/center.css") == 0)
        css = "p{text-align:center}";
    else if (strcmp(url, "https://site.test/css/gated.css") == 0)
        css = "@import url(right.css) (prefers-color-scheme: dark);";
    else if (strcmp(url, "https://site.test/css/right.css") == 0)
        css = "p{text-align:right}";
    else if (strcmp(url, "https://site.test/css/loop.css") == 0)
        css = "@import \"loop.css\"; p{text-align:center}";
    else if (strcmp(url, "https://site.test/css/leak.css") == 0)
        css = "@import \"evil.css\" (prefers-color-scheme: dark);";
    else if (strcmp(url, "https://site.test/css/evil.css") == 0)
        css = "} p{text-align:right} @media x {";        /* tries to escape the gate */
    else if (strcmp(url, "https://site.test/css/bg.css") == 0)
        css = "@import \"imp/bgi.css\"; p{text-align:center;background-image:url(../img/a.png)}";
    else if (strcmp(url, "https://site.test/css/imp/bgi.css") == 0)
        css = "b{display:block;background-image:url('dot.png')}";
    if (css == NULL) return -1;
    *ob = strdup(css); *ol = strlen(css);
    *oct = strdup("text/css");
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    *st = 200;
    return 0;
}

static int import_align(const char *html, int prefers_dark) {
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_import_fetch, NULL);
    tab_set_css_allowed(t, 1);
    g_imp_calls = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, html, strlen(html), "https://site.test/page.html",
                                   0, 0, prefers_dark, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    int a = (int)r->text_align;
    tab_page_free(&p);
    tab_close(t);
    return a;
}

/* A <link> sheet's @import resolves against the SHEET's URL and is fetched through
 * the parent; the imported rules apply. */
static void test_import_resolved_against_sheet(void **state) {
    (void)state;
    assert_int_equal(import_align(CSS_PAGE("css/main.css"), 0), CSS_ALIGN_CENTER);
    assert_int_equal(g_imp_calls, 2);
    assert_string_equal(g_imp_urls[1], "https://site.test/css/imp/center.css");
}

/* The import's media condition gates its rules exactly like an @media block. */
static void test_import_media_gated(void **state) {
    (void)state;
    assert_int_not_equal(import_align(CSS_PAGE("css/gated.css"), 0), CSS_ALIGN_RIGHT);
    assert_int_equal(import_align(CSS_PAGE("css/gated.css"), 1), CSS_ALIGN_RIGHT);
}

/* A self-import terminates at CI_MAX_DEPTH; the sheet still applies. */
static void test_import_cycle_bounded(void **state) {
    (void)state;
    assert_int_equal(import_align(CSS_PAGE("css/loop.css"), 0), CSS_ALIGN_CENTER);
    assert_true(g_imp_calls <= 1 + CI_MAX_DEPTH);
}

/* An imported text with a stray '}' cannot close the media wrapper and leak its
 * rules past the gate: it is dropped. */
static void test_import_unbalanced_dropped(void **state) {
    (void)state;
    assert_int_not_equal(import_align(CSS_PAGE("css/leak.css"), 1), CSS_ALIGN_RIGHT);
    assert_int_not_equal(import_align(CSS_PAGE("css/leak.css"), 0), CSS_ALIGN_RIGHT);
}

/* An inline <style> @import resolves against the page and applies. */
static void test_import_from_inline_style(void **state) {
    (void)state;
    static const char H[] =
        "<!DOCTYPE html><html><head><title>x</title>"
        "<style>@import \"css/imp/center.css\"; b{color:red}</style></head>"
        "<body><p>styled</p></body></html>";
    assert_int_equal(import_align(H, 0), CSS_ALIGN_CENTER);
    assert_int_equal(g_imp_calls, 1);
}

static int view_has_bg(const pv_view *v, const char *url) {
    for (size_t i = 0; i < pv_box_count(v); ++i)
        if (strcmp(pv_box_at(v, i)->bg_image_url, url) == 0) return 1;
    return 0;
}

/* A relative url() resolves against the sheet that holds it, <link> or @import
 * (CSS Values 4 4.5.1), never against the page. */
static void test_sheet_url_resolved_against_sheet(void **state) {
    (void)state;
    static const char H[] =
        "<!DOCTYPE html><html><head><link rel=stylesheet href=\"css/bg.css\"></head>"
        "<body><p>styled <b>x</b></p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_import_fetch, NULL);
    tab_set_css_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/page.html",
                                   0, 0, 0, &p), TAB_OK);
    assert_true(view_has_bg(p.view, "https://site.test/img/a.png"));
    assert_true(view_has_bg(p.view, "https://site.test/css/imp/dot.png"));
    tab_page_free(&p);
    tab_close(t);
}

/* No css grant => no import is fetched either. */
static void test_import_needs_css_grant(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_import_fetch, NULL);
    g_imp_calls = 0;
    static const char H[] = "<!DOCTYPE html><html><head><style>@import \"css/imp/center.css\";"
                            "</style></head><body><p>styled</p></body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(g_imp_calls, 0);
    tab_close(t);
}

/* Served-stylesheet sink (spec/webfont.md b3b): the parent observes each served
 * 2xx CSS body -- the @font-face pass input. Fires for the stylesheet, never
 * for a non-CSS body served on the same path. */
typedef struct sink_cap { int n; char url[256]; char head[32]; } sink_cap;

static void sink_capture(void *ctx, const char *url,
                         const char *body, size_t len,
                         const char *ctype) {
    sink_cap *c = (sink_cap *)ctx;
    (void)ctype;   /* tab_serve_subreq only calls us for 2xx CSS bodies */
    if (c->n != 0) return;   /* keep the first */
    c->n = 1;
    if (url != NULL) snprintf(c->url, sizeof c->url, "%s", url);
    if (body != NULL && len != 0) {
        size_t k = (len < sizeof c->head - 1) ? len : sizeof c->head - 1;
        memcpy(c->head, body, k);
        c->head[k] = '\0';
    }
}

static void test_css_sink_observes_served_stylesheet(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    sink_cap c;
    memset(&c, 0, sizeof c);
    tab_set_css_sink(t, sink_capture, &c);
    static const char H[] = CSS_PAGE("https://cdn.test/center.css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(c.n, 1);
    assert_string_equal(c.url, "https://cdn.test/center.css");
    assert_string_equal(c.head, "p{text-align:center}");
    /* Clearing the sink silences it while the load itself is unchanged. */
    tab_set_css_sink(t, NULL, NULL);
    memset(&c, 0, sizeof c);
    tab_page p2;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p2), TAB_OK);
    tab_page_free(&p2);
    assert_int_equal(c.n, 0);
    tab_close(t);
}

static void test_css_sink_ignores_non_css_body(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    /* html-not-css serves 200/text/html: parsed nowhere, observed nowhere. */
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    sink_cap c;
    memset(&c, 0, sizeof c);
    tab_set_css_sink(t, sink_capture, &c);
    static const char H[] = CSS_PAGE("https://cdn.test/html-not-css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(c.n, 0);
    tab_close(t);
}

/* Default (no grant): zero subresource requests and no external styling --
 * Privacy by Default holds, byte-identical to the pre-Hito-27 view. */
static void test_external_css_skipped_without_grant(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    g_css_fetch_calls = 0;
    static const char H[] = CSS_PAGE("https://cdn.test/center.css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    assert_int_equal(r->text_align, CSS_ALIGN_UNSET);
    assert_int_equal(g_css_fetch_calls, 0);
    tab_page_free(&p);
    tab_close(t);
}

/* A non-CSS Content-Type (an HTML 404 page, a script) is never parsed as a sheet
 * (anti type-confusion, fail closed); the load continues unstyled. */
static void test_external_css_bad_ctype_not_parsed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    static const char H[] = CSS_PAGE("https://cdn.test/html-not-css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    assert_int_equal(r->text_align, CSS_ALIGN_UNSET);
    tab_page_free(&p);
    tab_close(t);
}

/* The parent's policy refusal (blocked host) degrades to "no sheet", never a
 * failed load: presentation is fail-open like hostblock, the page stays usable. */
static void test_external_css_blocked_host_refused(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    static const char H[] = CSS_PAGE("https://blocked.example/e.css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    assert_int_equal(r->text_align, CSS_ALIGN_UNSET);
    tab_page_free(&p);
    tab_close(t);
}

/* The fetched sheet PERSISTS in the worker: a click re-derives the view (OP_CLICK)
 * and the styling survives without a re-fetch. */
/* Delegated click through the real confined worker (spec/js_dom.md 7d): the only
 * listener is on document (the React/jQuery-delegation shape); a click on text
 * inside the button must bubble to it, and its DOM mutation must come back in the
 * re-derived view. Before 7d the click never left the target node. */
static void test_click_bubbles_to_delegated_document_listener(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>D</title></head><body>"
        "<button id=\"b\"><span>press</span></button><p id=\"out\">idle</p>"
        "<script>document.addEventListener('click', function(e){"
        "  var b = e.target.closest('button');"
        "  if (b && e.currentTarget === document && e.eventPhase === 3)"
        "    document.getElementById('out').textContent = 'delegated';"
        "});</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "press");
    assert_non_null(r);
    dom_node_id nid = r->node_id;
    tab_page_free(&p);

    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "delegated"));
    tab_page_free(&c);
    tab_close(t);
}

/* The box's generating element crosses the IPC codec (spec/js_geom.md): without
 * it the parent cannot attribute a laid-out box to a node. */
static void test_boxdef_node_id_crosses_codec(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><div style=\"border:1px solid red\">boxed</div></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "boxed");
    assert_non_null(r);
    assert_true(r->block_id >= 0);
    const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
    assert_non_null(bx);
    assert_int_equal(bx->node_id, r->node_id);
    tab_page_free(&p);
    tab_close(t);
}

/* Geometry through the real worker (spec/js_geom.md). The parent sends the
 * table only for a trusted load (net granted: allow.conf AND js.conf); page JS
 * then measures real rects. */
static const char GEOM_PAGE[] =
    "<html><body><div id=\"w\"><p id=\"a\">alpha</p></div>"
    "<script>window.__measure=function(){"
    "  var r=document.getElementById('a').getBoundingClientRect(),"
    "      w=document.getElementById('w').getBoundingClientRect();"
    "  return [r.top,r.height,w.width,innerWidth,scrollY].join(',');"
    "};</script></body></html>";

static int geom_load_and_measure(int net, char *out, size_t outsz) {
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, net);
    tab_page p;
    assert_int_equal(tab_load_ex(t, GEOM_PAGE, sizeof GEOM_PAGE - 1, 1, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "alpha");
    assert_non_null(r);
    jg_table g;
    jg_init(&g);
    g.scroll_y = 30; g.view_w = 1000; g.view_h = 700; g.doc_w = 1000; g.doc_h = 2000;
    assert_int_equal(jg_add(&g, r->node_id, 8, 130, 400, 24), 0);
    assert_int_equal(jg_finish(&g), 0);
    tab_page_free(&p);
    int rc = (int)tab_set_geometry(t, &g);
    jg_free(&g);
    tab_eval_result e;
    assert_int_equal(tab_eval(t, "__measure()", 11, &e), TAB_OK);
    assert_non_null(e.value);
    snprintf(out, outsz, "%s", e.value);
    tab_eval_result_free(&e);
    tab_close(t);
    return rc;
}

/* spec/js_geom.md 11: a load script that measures gets a layout of the page as it stands. */
static int stub_layout(void *ctx, const pv_view *v, jg_table *out) {
    ++*(int *)ctx;
    const pv_run *r = view_find_text(v, "alpha");
    if (r == NULL) return -1;
    out->view_w = out->doc_w = 1000; out->view_h = 700; out->doc_h = 2000;
    return jg_add_box(out, r->node_id, 8, 10, view_find_text(v, "wide") != NULL ? 300 : 160, 24, 0) != 0 || jg_finish(out) != 0;
}

static void test_load_script_measures(void **state) {
    (void)state;
    static const char H[] = "<html><body><p id=a>alpha</p><p id=b>narrow</p><script>"
        "var o=[a.offsetWidth,a.offsetWidth];b.textContent='wide';"
        "for(var t=Date.now(),i=0;i<4e5&&a.offsetWidth===160;i++);o.push(a.offsetWidth);window.__o=o.join()</script>";
    for (int net = 0; net < 2; ++net) {
        tab *t = NULL;
        int asked = 0;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_net_allowed(t, net);
        tab_set_layout(t, stub_layout, &asked);
        tab_page p;
        assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
        tab_page_free(&p);
        expect_eval(t, "__o", net ? "160,160,300" : "0,0,0");
        assert_int_equal(asked, net ? 2 : 0);
        tab_close(t);
    }
}

/* spec/hit_stack.md: elementsFromPoint over the installed geometry and the page's cascade. */
static void test_elements_from_point(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=a>alpha</p><p id=b style='position:relative;z-index:2'>beta</p><p id=c>gamma</p>"
        "<p id=d style='pointer-events:none'>delta</p><script>"
        "function ids(x,y){return document.elementsFromPoint(x,y).map(function(e){return e.id||e.tagName}).join('>')}"
        "window.__m=function(){return [ids(20,20),document.elementFromPoint(20,20).id,ids(20,90),ids(500,500),"
        "document.elementFromPoint(-1,5),document.elementFromPoint(20,700),document.elementsFromPoint(9e9,1).length].join('|')}</script>";
    for (int net = 0; net < 2; ++net) {
        tab *t = NULL;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_net_allowed(t, net);
        tab_set_viewport(t, 1000, 700);
        tab_page p;
        assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
        if (net) expect_eval(t, "ids(20,20)", "BODY>HTML");       /* before any layout */
        jg_table g;
        jg_init(&g);
        g.scroll_y = 100; g.view_w = 1000; g.view_h = 700; g.doc_w = 1000; g.doc_h = 2000;
        static const char *const w[] = { "alpha", "beta", "gamma", "delta" };
        for (int i = 0; i < 4; ++i)
            assert_int_equal(jg_add_box(&g, view_find_text(p.view, w[i])->node_id, 10, i < 3 ? 110 : 180, 400, 40, 0), 0);
        assert_int_equal(jg_finish(&g), 0);
        tab_page_free(&p);
        (void)tab_set_geometry(t, &g);
        jg_free(&g);
        if (net) expect_eval(t, "__m()", "b>c>a>BODY>HTML|b|BODY>HTML|HTML|||0");
        else expect_eval(t, "String(document.elementFromPoint(20,20))", "null");
        tab_close(t);
    }
}

/* A data: image longer than any style buffer reaches the parent beside the view, from a sheet and from
 * a style="" (spec/data_refs.md); one image named twice travels once. */
static void test_long_data_image_crosses_codec(void **state) {
    (void)state;
    char pad[3001], h[8192];
    memset(pad, 'x', sizeof pad - 1);
    pad[sizeof pad - 1] = '\0';
    int n = snprintf(h, sizeof h, "<html><head><style>:root{--i:url(\"data:image/svg+xml,%s\")}.a{background:var(--i)}"
                     ".b{background-image:var(--i)}</style></head><body><div class=a>a</div><div class=b>b</div>"
                     "<div style='background:url(data:image/png,%s)'>c</div></body></html>", pad, pad);
    assert_true(n > 6000 && (size_t)n < sizeof h);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, h, (size_t)n, &p), TAB_OK);
    assert_int_equal(p.view->data.n, 2);
    int seen = 0;
    for (size_t i = 0; i < pv_box_count(p.view); ++i) {
        const char *u = pv_box_at(p.view, i)->bg_image_url;
        if (u[0] == '\0') continue;
        const char *d = dr_find(&p.view->data, u);
        assert_non_null(d);
        assert_int_equal(strlen(d), (seen < 2 ? 19u : 15u) + 3000u);
        ++seen;
    }
    assert_int_equal(seen, 3);
    tab_page_free(&p);
    tab_close(t);
}

static void test_control_lock_crosses_codec(void **state) {
    (void)state;
    static const char H[] = "<html><body><input value=a><input value=b readonly><input value=c disabled></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    int k = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT) assert_int_equal(pv_at(p.view, i)->ctl_lock, k++);
    assert_int_equal(k, 3);
    tab_page_free(&p);
    tab_close(t);
}

/* What the page asked to put on the clipboard, or NULL (spec/js_clipboard.md). */
static const char *clip_op(const tab_page *p) {
    const char *t = NULL;
    for (size_t i = 0; i < p->nws; ++i)
        if (p->ws[i].kind == TAB_WS_CLIPBOARD) { assert_null(t); t = p->ws[i].data; }
    return t;
}

/* The nodes the parser inserts after a script has registered its observer reach it, before the next
 * script runs (spec/js_mutation.md): appleid.apple.com reads its settings that way. */
/* HTML 8.4 (spec/js_doc_write.md): login.live.com shows its body with a sheet it writes. */
static void test_document_write(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><script>var log=[];document.write(unescape('%3C%73')+'tyle id=ws>p{color:red}</style>');"
        "log.push(document.getElementById('ws').parentNode.nodeName);document.write('<i id=hb>1</i>')</script></head>"
        "<body><p id=a>a</p><script id=s1>document.write('<b id=b1>');document.write('x</b>');"
        "log.push(document.getElementById('b1').textContent);"
        "document.write('<scr'+'ipt>log.push(\"in\");document.write(\"<u id=u>\"+(document.currentScript!==null)+\"</u>\")</scr'+'ipt><em id=e></em>');"
        "log.push(document.getElementById('u').nextSibling.id);document.write('<div id=open>left')</script>"
        "<script>log.push(document.getElementById('open').textContent,document.currentScript.textContent.length>9)</script><q id=q></q>"
        "<script>document.addEventListener('DOMContentLoaded',function(){log.push('ready')})</script></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "log.join()", "HEAD,x,in,e,left,true,ready");
    expect_eval(t, "[].map.call(document.body.children,function(n){return n.id||n.nodeName}).join()",
                "hb,a,s1,b1,SCRIPT,u,e,open,SCRIPT,q,SCRIPT");
    expect_eval(t, "document.open()===document&&(document.write('<title>n</title><body class=k><p id=z>new</p>'),"
                   "document.close(),document.body.className+document.body.innerHTML)", "k<p id=\"z\">new</p>");
    tab_close(t);
}

static void test_observer_hears_the_parser(void **state) {
    (void)state;
    static const char H[] =
        "<html><head></head><body><p id=before>x</p><script>var log=[],at=[];"
        "new MutationObserver(function(l){l.forEach(function(r){var n=r.addedNodes[0];"
        "if(n)log.push((n.id||n.nodeName)+'<'+(r.target.id||r.target.nodeName))})}).observe(document.body,{childList:true,subtree:true});"
        "var own=document.createElement('i');own.id='own';document.getElementById('before').appendChild(own);"
        "document.currentScript.remove()</script><script type='application/json' class=cfg>{\"a\":7}</script>"
        "<div id=d><b id=b>t</b>tail</div><script id=s2>at.push(log.length);var seen=log.join(' ')</script><u id=u></u>"
        "</body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "seen", "own<before SCRIPT<BODY #text<SCRIPT d<BODY b<d #text<b #text<d s2<BODY #text<s2");
    expect_eval(t, "log.slice(at[0]).join(' ')", "u<BODY");
    tab_close(t);
}

static const tab_ws_op *addon_op(const tab_page *p) {
    for (size_t i = 0; i < p->nws; ++i) if (p->ws[i].kind == TAB_WS_ADDONS) return &p->ws[i];
    return NULL;
}

/* The add-ons site, and no other, asks the browser for an extension and hears how it went. */
static void test_addon_manager_is_of_the_add_ons_site(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p>x</p><script>var out='',m=navigator.mozAddonManager;"
        "if(m){m.getAddonByID('a@b').then(function(a){out+=a.name+' '+a.version+' '+a.isEnabled+' '});"
        "m.addEventListener('onInstalled',function(e){out+=e.id+' '})}</script></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://addons.mozilla.org/en-US/", 1, 0, 0, &p), TAB_OK);
    const tab_ws_op *op = addon_op(&p);
    assert_non_null(op);
    assert_string_equal(op->data, "get\na@b");
    int id = op->id;
    tab_page_free(&p);
    static const char A[] = "addon\na@b\n1.2\n1\nMy add-on", B[] = "changed\nonInstalled\nz@z";
    assert_int_equal(tab_ws_event(t, id, TAB_WSE_ADDONS, 0, A, sizeof A - 1, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_ADDONS, 0, B, sizeof B - 1, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "out", "My add-on 1.2 true z@z ");
    static const char *const OTHER[] = { "https://a.test/", "https://addons.mozilla.org.a.test/", "http://addons.mozilla.org/" };
    for (size_t i = 0; i < sizeof OTHER / sizeof *OTHER; ++i) {
        assert_int_equal(tab_load_full(t, H, sizeof H - 1, OTHER[i], 1, 0, 0, &p), TAB_OK);
        assert_null(addon_op(&p));
        tab_page_free(&p);
        expect_eval(t, "'mozAddonManager' in navigator", "false");
    }
    tab_close(t);
}

static void test_page_copies_on_a_gesture(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><button id=b>go</button><p id=p>some words</p><textarea id=t>field text</textarea><script>"
        "var out='',mode='';function $(i){return document.getElementById(i)}"
        "function say(p){p.then(function(){out+='ok ';},function(e){out+=e.name+' ';})}"
        "function run(){ if(mode==='w') say(navigator.clipboard.writeText('h\u00e9llo'));"
        " if(mode==='i') say(navigator.clipboard.write([new ClipboardItem({'text/plain':new Blob(['item'],{type:'text/plain'})})]));"
        " if(mode==='c'||mode==='x') out+=document.execCommand(mode==='c'?'copy':'cut')+' '; }"
        "$('b').addEventListener('click',run);</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    dom_node_id b = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->text != NULL && strstr(pv_at(p.view, i)->text, "go") != NULL) b = pv_at(p.view, i)->node_id;
    assert_true(b != DOM_NODE_NONE);
    tab_page_free(&p);
    /* No gesture yet. */
    expect_eval(t, "mode='w';run();mode='c';run();out", "false ");
    assert_int_equal(tab_tick(t, 0, &p), TAB_OK);
    assert_null(clip_op(&p));
    tab_page_free(&p);
    expect_eval(t, "out", "false NotAllowedError ");
    static const struct { const char *set, *want, *out; } k[] = {
        { "mode='w'", "h\xc3\xa9llo", "ok " },
        { "mode='c'", NULL, "false " },
        { "$('t').focus();$('t').setSelectionRange(0,5);1", "field", "true " },
        { "$('t').blur();getSelection().selectAllChildren($('p'));1", "some words", "true " },
        { "document.addEventListener('copy',function(e){e.clipboardData.setData('text/plain','mine');e.preventDefault()},{once:true});1",
          "mine", "true " },
        { "mode='x';$('t').focus();$('t').setSelectionRange(0,6);1", "field ", "true " },
        { "mode='i'", "item", "ok " },
    };
    for (size_t i = 0; i < sizeof k / sizeof k[0]; ++i) {
        tab_eval_result e;
        assert_int_equal(tab_eval(t, k[i].set, strlen(k[i].set), &e), TAB_OK);
        tab_eval_result_free(&e);
        assert_int_equal(tab_eval(t, "out='';1", 8, &e), TAB_OK);
        tab_eval_result_free(&e);
        tab_page c, n;
        assert_int_equal(tab_click(t, b, &c), TAB_OK);
        assert_int_equal(tab_tick(t, 16, &n), TAB_OK);   /* a Blob is read a task later */
        const char *got = clip_op(&c) != NULL ? clip_op(&c) : clip_op(&n);
        if (k[i].want == NULL) assert_null(got);
        else { assert_non_null(got); assert_string_equal(got, k[i].want); }
        tab_page_free(&c);
        tab_page_free(&n);
        expect_eval(t, "out", k[i].out);
    }
    expect_eval(t, "$('t').value", "text");
    tab_close(t);
}

/* A frame is loaded before anyone knows its box, and a window changes size under its page: vh and @media follow the
 * box once it is laid out (spec/frame_broker.md 9, spec/tab.md "Cambio de tamaño"). */
static void test_frame_viewport_is_its_box(void **state) {
    (void)state;
    static const char H[] = "<html><head><style>#a{margin:0;height:25vh;color:#111}@media (max-width:600px){#a{color:#0000ff}}"
                            "</style></head><body><p id=a>alpha</p></body></html>";
    static const char Q[] = "(function(){var s=getComputedStyle(document.getElementById('a'));return s.height+' '+s.color})()";
    for (int frame = 0; frame < 2; ++frame) {
        tab *t = NULL;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_net_allowed(t, 1);
        if (frame) tab_set_frame_id(t, 1);
        tab_page p;
        assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
        assert_int_equal(view_find_text(p.view, "alpha")->fg_rgb, 0x111111);
        tab_page_free(&p);
        jg_table g;
        jg_init(&g);
        g.view_w = 500; g.view_h = 200; g.doc_w = 500; g.doc_h = 200;
        assert_int_equal(jg_finish(&g), 0);
        assert_int_equal(tab_set_geometry(t, &g), TAB_OK);
        jg_free(&g);
        assert_int_equal(tab_tick(t, 16, &p), TAB_OK);
        assert_int_equal(p.view != NULL && view_find_text(p.view, "alpha")->fg_rgb == 0x0000ff, 1);
        tab_page_free(&p);
        expect_eval(t, Q, "50px rgb(0, 0, 255)");
        tab_close(t);
    }
}

/* spec/page_view.md "Los ids de la vista son handles del DOM vivo": a script inserts an
 * element BEFORE two buttons. The id the view gives each button must still be the node
 * the page's JS holds: a click on "second" reaches second (it used to reach its
 * neighbour, the ordinal having shifted by one), and geometry sent for "second" is what
 * second measures. */
static const char LIVE_ID_PAGE[] =
    "<html><body><button id=\"b1\">first</button><button id=\"b2\">second</button>"
    "<script>window.__hit='';"
    "document.getElementById('b1').addEventListener('click',function(){__hit+='1';});"
    "document.getElementById('b2').addEventListener('click',function(){__hit+='2';});"
    "var n=document.createElement('p');n.textContent='inserted';"
    "document.body.insertBefore(n,document.getElementById('b1'));"
    "window.__w=function(){return document.getElementById('b2').getBoundingClientRect().width+"
    "','+document.getElementById('b1').getBoundingClientRect().width;};"
    "</script></body></html>";

static void test_view_ids_survive_script_insertion(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, LIVE_ID_PAGE, sizeof LIVE_ID_PAGE - 1, 1, &p), TAB_OK);
    const pv_run *second = view_find_text(p.view, "second");
    const pv_run *first = view_find_text(p.view, "first");
    assert_non_null(second);
    assert_non_null(first);
    dom_node_id sid = second->node_id, fid = first->node_id;
    assert_true(sid != fid);
    tab_page_free(&p);
    jg_table g;
    jg_init(&g);
    g.view_w = 1000; g.view_h = 700; g.doc_w = 1000; g.doc_h = 700;
    assert_int_equal(jg_add(&g, sid, 10, 10, 222, 20), 0);
    assert_int_equal(jg_add(&g, fid, 10, 40, 111, 20), 0);
    assert_int_equal(jg_finish(&g), 0);
    assert_int_equal(tab_set_geometry(t, &g), TAB_OK);
    jg_free(&g);
    tab_eval_result e;
    assert_int_equal(tab_eval(t, "__w()", 5, &e), TAB_OK);
    assert_non_null(e.value);
    assert_string_equal(e.value, "222,111");
    tab_eval_result_free(&e);
    tab_page c;
    assert_int_equal(tab_click(t, sid, &c), TAB_OK);
    tab_page_free(&c);
    assert_int_equal(tab_eval(t, "__hit", 5, &e), TAB_OK);
    assert_non_null(e.value);
    assert_string_equal(e.value, "2");
    tab_eval_result_free(&e);
    tab_close(t);
}

static void test_geometry_reaches_trusted_page(void **state) {
    (void)state;
    char v[128];
    assert_int_equal(geom_load_and_measure(1, v, sizeof v), TAB_OK);
    /* top = 130 - 30 scroll; the boxless wrapper is as wide as its containing block. */
    assert_string_equal(v, "100,24,984,1000,30");
}

static void test_geometry_never_reaches_untrusted_page(void **state) {
    (void)state;
    char v[128];
    assert_int_equal(geom_load_and_measure(0, v, sizeof v), TAB_OK);
    assert_string_equal(v, "0,0,0,1920,0");
}

/* getComputedStyle reads the cascade, not just the inline style (spec/js_computed_style.md),
 * and only for a trusted host: an untrusted page keeps the inline-only object. */
static const char CS_PAGE[] =
    "<html><head><style>.box{display:flex;margin-left:12px;color:#336699}"
    "#a{width:240px;font-weight:700} .hide #a{display:none}</style></head>"
    "<body><div class=\"box\" id=\"b\"><p id=\"a\" style=\"opacity:.5\">hi</p></div></body></html>";

static void cs_eval(tab *t, const char *js, char *out, size_t outsz) {
    tab_eval_result e;
    assert_int_equal(tab_eval(t, js, strlen(js), &e), TAB_OK);
    assert_non_null(e.value);
    snprintf(out, outsz, "%s", e.value);
    tab_eval_result_free(&e);
}

static void cs_open(tab **t, int net) {
    assert_int_equal(tab_open(t), TAB_OK);
    tab_set_net_allowed(*t, net);
    tab_page p;
    assert_int_equal(tab_load_ex(*t, CS_PAGE, sizeof CS_PAGE - 1, 1, &p), TAB_OK);
    tab_page_free(&p);
}

static void test_computed_style_reads_the_cascade_for_trusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    cs_open(&t, 1);
    char v[160];
    cs_eval(t, "var cs=getComputedStyle(document.getElementById('b'));"
               "cs.display+'|'+cs.marginLeft+'|'+cs.color", v, sizeof v);
    assert_string_equal(v, "flex|12px|rgb(51, 102, 153)");
    /* inherited color, declared width, bold, inline opacity, camelCase and getPropertyValue */
    cs_eval(t, "var c2=getComputedStyle(document.getElementById('a'));"
               "c2.color+'|'+c2.width+'|'+c2.fontWeight+'|'+c2.opacity+'|'+c2.getPropertyValue('font-weight')",
            v, sizeof v);
    assert_string_equal(v, "rgb(51, 102, 153)|240px|700|0.5|700");
    cs_eval(t, "var c3=getComputedStyle(document.getElementById('a'));"
               "(c3.length>=40)+'|'+(typeof c3.item(0))+'|'+(c3.getPropertyValue('nope')==='')", v, sizeof v);
    assert_string_equal(v, "true|string|true");
    /* custom properties: declared, inherited, substituted, absent (CSS Variables 1 2.2) */
    cs_eval(t, "var s0=document.createElement('style'); s0.textContent=':root{--r:4px}#b{--x: red ;--y:calc(var(--r) * 2)}';"
               "document.head.appendChild(s0); var c4=getComputedStyle(document.getElementById('a'));"
               "['--r','--x','--y','--z'].map(function(k){return c4.getPropertyValue(k)}).join('|')", v, sizeof v);
    assert_string_equal(v, "4px|red|calc(4px * 2)|");
    tab_close(t);
}

static void test_computed_style_follows_dom_mutation(void **state) {
    (void)state;
    tab *t = NULL;
    cs_open(&t, 1);
    char v[160];
    cs_eval(t, "getComputedStyle(document.getElementById('a')).display", v, sizeof v);
    assert_string_equal(v, "block");
    /* [hidden] is the UA's display:none when the author set no display (HTML 15.3.1) */
    cs_eval(t, "var q=document.getElementById('a'); q.setAttribute('hidden','');"
               "var r=getComputedStyle(q).display; q.removeAttribute('hidden');"
               "var b=document.getElementById('b'); b.setAttribute('hidden','');"
               "r+'|'+getComputedStyle(b).display", v, sizeof v);
    assert_string_equal(v, "none|flex");   /* the author's display:flex wins over the UA rule */
    cs_eval(t, "document.getElementById('b').removeAttribute('hidden'); 1", v, sizeof v);
    assert_string_equal(v, "1");
    cs_eval(t, "document.getElementById('b').className='box hide';"
               "getComputedStyle(document.getElementById('a')).display", v, sizeof v);
    assert_string_equal(v, "none");
    /* a <style> a script inserts later joins the cascade (the retained sheet is rebuilt) */
    cs_eval(t, "document.getElementById('b').className='box';"
               "var st=document.createElement('style'); st.textContent='#a{display:inline-flex;width:99px}';"
               "document.head.appendChild(st);"
               "getComputedStyle(document.getElementById('b').appendChild(document.createElement('p'))).display+"
               "'|'+getComputedStyle(document.getElementById('a')).display", v, sizeof v);
    assert_string_equal(v, "block|flex");   /* a flex item is blockified */
    tab_close(t);
}

static void test_computed_style_is_inline_only_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    cs_open(&t, 0);
    char v[160];
    cs_eval(t, "var cs=getComputedStyle(document.getElementById('b'));"
               "'['+cs.display+']['+cs.color+']'+(typeof cs.opacity)", v, sizeof v);
    /* No cascade: what is not declared inline is the UA display and Firefox's initial value,
     * constants that say nothing about the page or the user (spec/js_cssom.md). */
    assert_string_equal(v, "[block][rgb(0, 0, 0)]string");
    cs_eval(t, "getComputedStyle(document.getElementById('a')).opacity", v, sizeof v);
    assert_string_equal(v, ".5");   /* the inline declaration verbatim: no cascade */
    tab_close(t);
}

/* The Network panel: every request the page's XHR/fetch sent through the parent is logged
 * (method, url, status, size) and readable in the REPL via net(). */
static void test_repl_net_lists_page_requests(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_fetch, NULL);
    tab_set_net_allowed(t, 1);
    static const char H[] = XHR_PAGE("https://api.test/d");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://api.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "var n=net(); n.length+'|'+n[0].method+'|'+n[0].status+'|'+n[0].url+'|'+n[0].size",
                "1|GET|200|https://api.test/d|4");
    expect_eval(t, "net('nomatch').length", "0");
    expect_eval(t, "typeof __netLog", "undefined");
    tab_close(t);
}

/* The REPL's Elements / CSS panels as commands: tree(), styles(), box(). They sit on the
 * real getComputedStyle, so a trusted page shows cascade values; they exist only in the
 * REPL worker. */
static void test_repl_panels_tree_styles_box(void **state) {
    (void)state;
    tab *t = NULL;
    cs_open(&t, 1);
    char v[400];
    cs_eval(t, "tree(document.getElementById('b'))", v, sizeof v);
    assert_string_equal(v, "<div#b.box>\n  <p#a>");
    cs_eval(t, "var st=styles(document.getElementById('a')); st.display+'|'+st.color+'|'+st.width+'|'+('margin-top' in st)",
            v, sizeof v);
    assert_string_equal(v, "block|rgb(51, 102, 153)|240px|false");   /* only non-initial values */
    cs_eval(t, "var bx=box(document.getElementById('b')); bx.margin.left+'|'+bx.padding.top+'|'+bx.border.top",
            v, sizeof v);
    assert_string_equal(v, "12|0|0");
    cs_eval(t, "typeof tree+typeof styles+typeof box", v, sizeof v);
    assert_string_equal(v, "functionfunctionfunction");
    tab_close(t);
}

/* JS navigation AFTER load (plan B4a): a click handler, a timer or a key handler
 * that sets location must navigate, gated by the parent exactly like a load-time
 * one. Before, every post-load response carried an empty navigation. */
static void load_js_page(tab **out_t, const char *html, tab_page *p) {
    assert_int_equal(tab_open(out_t), TAB_OK);
    assert_int_equal(tab_load_full(*out_t, html, strlen(html), "https://site.test/dir/",
                                   1, 0, 0, p), TAB_OK);
}

static void test_click_handler_navigation_reaches_parent(void **state) {
    (void)state;
    const char *H =
        "<html><body><button id=\"b\">go</button><script>"
        "document.getElementById('b').addEventListener('click',function(){"
        "  location.href='/next?x=1'; });</script></body></html>";
    tab *t = NULL;
    tab_page p;
    load_js_page(&t, H, &p);
    assert_null(p.nav_url);
    dom_node_id nid = view_find_text(p.view, "go")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_non_null(c.nav_url);
    assert_string_equal(c.nav_url, "https://site.test/next?x=1");
    assert_int_equal(c.nav_replace, 0);
    tab_page_free(&c);
    tab_close(t);
}

static void test_timer_navigation_reaches_parent(void **state) {
    (void)state;
    const char *H =
        "<html><body><p>wait</p><script>"
        "setTimeout(function(){ location.replace('https://other.test/x'); }, 30);"
        "</script></body></html>";
    tab *t = NULL;
    tab_page p;
    load_js_page(&t, H, &p);
    assert_null(p.nav_url);
    assert_true(p.next_timer_ms >= 0);
    int ms = p.next_timer_ms;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_tick(t, ms, &c), TAB_OK);
    assert_non_null(c.nav_url);
    assert_string_equal(c.nav_url, "https://other.test/x");
    assert_int_equal(c.nav_replace, 1);
    tab_page_free(&c);
    tab_close(t);
}

static void test_event_navigation_is_policy_gated(void **state) {
    (void)state;
    const char *H =
        "<html><body><input id=\"q\" value=\"v\"><p>x</p><script>"
        "document.getElementById('q').addEventListener('keydown',function(e){"
        "  location.href = (e.key==='Enter') ? 'https://ok.test/' : 'javascript:alert(1)'; });"
        "</script></body></html>";
    tab *t = NULL;
    tab_page p;
    load_js_page(&t, H, &p);
    /* The input's node: the element the view reports for the text control. */
    dom_node_id nid = DOM_NODE_NONE;
    for (size_t i = 0; i < pv_count(p.view); ++i)
        if (pv_at(p.view, i)->kind == PV_INPUT) nid = pv_at(p.view, i)->node_id;
    assert_int_not_equal(nid, DOM_NODE_NONE);
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_dispatch_event(t, nid, "keydown", "a", 65, NULL, &c), TAB_OK);
    assert_null(c.nav_url);                     /* javascript: never navigates */
    tab_page_free(&c);
    assert_int_equal(tab_dispatch_event(t, nid, "keydown", "Enter", 13, NULL, &c), TAB_OK);
    assert_non_null(c.nav_url);
    assert_string_equal(c.nav_url, "https://ok.test/");
    tab_page_free(&c);
    tab_close(t);
}

/* history API through the real worker (spec/js_dom.md 7e). */
static void test_history_ops_reach_parent_and_popstate_returns(void **state) {
    (void)state;
    const char *H =
        "<html><body><button id=\"b\">tab2</button><p id=\"o\">start</p><script>"
        "history.pushState({v:1},'','/app/one');"
        "window.addEventListener('popstate',function(e){"
        "  document.getElementById('o').textContent='popped '+location.pathname+' '+JSON.stringify(e.state); });"
        "document.getElementById('b').addEventListener('click',function(){"
        "  history.replaceState({v:2},'','/app/two'); history.back(); });"
        "</script></body></html>";
    tab *t = NULL;
    tab_page p;
    load_js_page(&t, H, &p);
    assert_int_equal(p.nhist, 1);
    assert_int_equal(p.hist[0].replace, 0);
    assert_string_equal(p.hist[0].url, "https://site.test/app/one");
    assert_int_equal(p.hist_go, 0);
    dom_node_id nid = view_find_text(p.view, "tab2")->node_id;
    tab_page_free(&p);

    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_int_equal(c.nhist, 1);
    assert_int_equal(c.hist[0].replace, 1);
    assert_string_equal(c.hist[0].url, "https://site.test/app/two");
    assert_int_equal(c.hist_go, -1);
    tab_page_free(&c);

    /* The parent went Back within the same document: entry 0 is the load URL. */
    assert_int_equal(tab_popstate(t, 0, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "popped /dir/ null"));
    assert_int_equal(c.nhist, 0);
    tab_page_free(&c);
    assert_int_equal(tab_popstate(t, 1, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "popped /app/two {\"v\":2}"));
    tab_page_free(&c);
    tab_close(t);
}

/* window.open for a trusted host (spec/popup_link.md): a WindowProxy on a user gesture, gated like
 * a navigation; outside a gesture the proxy is refused (its token comes back in open_dropped). */
static const char OPEN_PAGE[] =
    "<html><body><button id=\"b\">pop</button><p id=\"o\">idle</p><script>"
    "var r0w = (typeof open==='function') ? open('/at-load') : 'none';"
    "var r0 = String(r0w);"
    "setTimeout(function(){ open('/from-timer'); }, 10);"
    "document.getElementById('b').addEventListener('click',function(){"
    "  var w = window.open('/popup?x=1','_blank');"
    "  window.open('javascript:alert(1)');"
    "  var n = window.open('/np','_blank','noopener');"
    "  window.open('/nr','_blank','noreferrer');"
    "  document.getElementById('o').textContent = 'ret ' + String(w) + ' ' + r0 + ' ' + String(n)"
    "    + ' ' + w.closed + ' ' + typeof w.postMessage; });"
    "</script></body></html>";

static void open_page(int net, tab **t, tab_page *p) {
    assert_int_equal(tab_open(t), TAB_OK);
    tab_set_net_allowed(*t, net);
    assert_int_equal(tab_load_full(*t, OPEN_PAGE, sizeof OPEN_PAGE - 1,
                                   "https://site.test/dir/", 1, 0, 0, p), TAB_OK);
}

/* spec/req_meta.md: a script's click on a noreferrer link of this window. */
static void test_a_quiet_link_clicked_by_a_script(void **state) {
    (void)state;
    static const char LINKS[] = "<body><a id=q rel='x NoReferrer' href=/q>q</a><a id=p referrerpolicy=no-referrer href=/p>p</a><a id=n href=/n>n</a></body>";
    static const struct { const char *js, *url; int quiet, replace; } W[] = {
        { "document.getElementById('q').click()", "https://site.test/q", 1, 0 },
        { "document.getElementById('n').click()", "https://site.test/n", 0, 0 },
        { "document.getElementById('p').click()", "https://site.test/p", 1, 0 },
        { "document.getElementById('q').click();location.replace('/r')", "https://site.test/r", 0, 1 },
    };
    for (size_t i = 0; i < sizeof W / sizeof *W; ++i) {
        char html[1024];
        tab *t = NULL;
        tab_page p;
        assert_int_equal(tab_open(&t), TAB_OK);
        tab_set_net_allowed(t, 1);
        int n = snprintf(html, sizeof html, "%s<script>%s</script>", LINKS, W[i].js);
        assert_int_equal(tab_load_full(t, html, (size_t)n, "https://site.test/", 1, 0, 0, &p), TAB_OK);
        assert_string_equal(p.nav_url, W[i].url);
        assert_int_equal(p.nav_quiet, W[i].quiet);
        assert_int_equal(p.nav_replace, W[i].replace);
        tab_page_free(&p);
        tab_close(t);
    }
}

static void test_window_open_on_gesture_for_trusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    open_page(1, &t, &p);
    assert_int_equal(p.nopen, 0);                       /* no gesture at load */
    assert_int_equal(p.ndropped, 1);                    /* ... so its proxy is refused */
    assert_int_equal(p.open_dropped[0], 1);
    int ms = p.next_timer_ms;
    dom_node_id nid = view_find_text(p.view, "pop")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_ws_event(t, 1, TAB_WSE_WIN_CLOSED, 0, NULL, 0, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "String(r0w.closed)", "true");
    assert_int_equal(tab_tick(t, ms, &c), TAB_OK);
    assert_int_equal(c.nopen, 0);                       /* no gesture in a timer */
    tab_page_free(&c);
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_int_equal(c.nopen, 3);                       /* javascript: dropped */
    assert_string_equal(c.open_urls[2], "https://site.test/nr");
    assert_int_equal(c.open_tokens[2], -1);             /* noreferrer: no proxy, no Referer */
    assert_string_equal(c.open_urls[0], "https://site.test/popup?x=1");
    assert_int_equal(c.open_tokens[0], 3);
    assert_string_equal(c.open_urls[1], "https://site.test/np");
    assert_int_equal(c.open_tokens[1], 0);              /* noopener: no proxy */
    assert_non_null(view_find_text(c.view, "ret [object Window] [object Window] null false function"));
    tab_page_free(&c);
    tab_close(t);
}

/* With scripting enabled <noscript> is raw text (HTML 13.2.6.4.4): its <style> must not apply.
 * accounts.google.com ships <noscript><style>body{opacity:0}</style></noscript> -- applying it
 * blanked the whole sign-in page. With JS off the fallback (and its style) still applies. */
static const char NOSCRIPT_STYLE_PAGE[] =
    "<html><head><noscript><style>p.t{display:none}</style></noscript></head>"
    "<body><p class=\"t\">visible-text</p><noscript><p>fallback-text</p></noscript>"
    "<script>var x=1;</script></body></html>";

static void test_noscript_style_ignored_when_js_runs(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_full(t, NOSCRIPT_STYLE_PAGE, sizeof NOSCRIPT_STYLE_PAGE - 1,
                                   "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "visible-text"));
    assert_null(view_find_text(p.view, "fallback-text"));
    tab_page_free(&p);
    assert_int_equal(tab_load_full(t, NOSCRIPT_STYLE_PAGE, sizeof NOSCRIPT_STYLE_PAGE - 1,
                                   "https://site.test/", 0, 0, 0, &p), TAB_OK);
    assert_null(view_find_text(p.view, "visible-text"));   /* JS off: the fallback CSS applies */
    assert_non_null(view_find_text(p.view, "fallback-text"));
    tab_page_free(&p);
    tab_close(t);
}

/* A mouse or keyboard DOM event fires ITS type only: hovering a button or typing into a field
 * never clicks it (both paths used to re-derive through the click path and fire a click). */
static const char NOCLICK_PAGE[] =
    "<html><body><button id=\"b\">btn</button><p id=\"o\">c0</p><script>"
    "var n=0, seen=[]; var b=document.getElementById('b');"
    "b.addEventListener('click',function(){ n++; document.getElementById('o').textContent='c'+n; });"
    "['mouseover','mousedown','mouseup','keydown'].forEach(function(t){"
    "  b.addEventListener(t,function(e){ seen.push(e.type); if(t==='keydown') e.preventDefault(); }); });"
    "</script></body></html>";

static void test_mouse_and_key_events_do_not_click(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_full(t, NOCLICK_PAGE, sizeof NOCLICK_PAGE - 1,
                                   "https://site.test/", 1, 0, 0, &p), TAB_OK);
    dom_node_id nid = view_find_text(p.view, "btn")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_dispatch_mouse(t, nid, "mouseover", 1, 1, 0, &c), TAB_OK);
    tab_page_free(&c);
    assert_int_equal(tab_dispatch_mouse(t, nid, "mousedown", 1, 1, 0, &c), TAB_OK);
    tab_page_free(&c);
    assert_int_equal(tab_dispatch_mouse(t, nid, "mouseup", 1, 1, 0, &c), TAB_OK);
    tab_page_free(&c);
    assert_int_equal(tab_dispatch_event(t, nid, "keydown", "a", 65, NULL, &c), TAB_OK);
    assert_int_equal(c.default_prevented, 1);   /* the keydown's own preventDefault */
    tab_page_free(&c);
    expect_eval(t, "String(n)+' '+seen.join(',')", "0 mouseover,mousedown,mouseup,keydown");
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "String(n)", "1");
    tab_close(t);
}

/* A host click is a MouseEvent (UI Events 3.4): its interface, detail 1, which 1, view, and -- for
 * a trusted page only, like all geometry -- the real client point (hCaptcha's checkbox reads it). */
static const char CLICKEV_PAGE[] =
    "<html><body><button id=\"b\">btn</button><script>var got='';"
    "document.getElementById('b').addEventListener('click',function(e){"
    "  got=[e.constructor.name, e instanceof MouseEvent, e.detail, e.which, e.button, e.clientX, e.clientY,"
    "       e.pageX, e.view===window, e.isTrusted].join(' '); });"
    "</script></body></html>";

static void click_event_case(int net, const char *want) {
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, net);
    assert_int_equal(tab_load_full(t, CLICKEV_PAGE, sizeof CLICKEV_PAGE - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    dom_node_id nid = view_find_text(p.view, "btn")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click_at(t, nid, 12, 34, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "got", want);
    tab_close(t);
}

static void test_host_click_is_a_mouse_event(void **state) {
    (void)state;
    click_event_case(1, "PointerEvent true 1 1 0 12 34 12 true true");
    click_event_case(0, "PointerEvent true 1 1 0 0 0 0 true true");
}

/* A drag from the host: one dispatch fires the pointer event and its compatibility mouse event,
 * with `buttons` kept by the worker across down/move/up (spec/js_dom.md 7d). */
static void test_pointer_drag_sequence(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=\"k\">knob</p><script>var log=[];"
        "['pointerdown','mousedown','pointermove','mousemove','pointerup','mouseup'].forEach(function(t){"
        " document.addEventListener(t,function(e){ log.push(t+':'+e.buttons+':'+e.constructor.name+':'+e.clientX"
        "  +(t.indexOf('pointer')===0?':'+e.pointerId+':'+e.pointerType:'')); }); });"
        "</script></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    dom_node_id nid = view_find_text(p.view, "knob")->node_id;
    tab_page_free(&p);
    tab_page q;
    assert_int_equal(tab_dispatch_mouse(t, nid, "pointerdown,mousedown", 5, 6, 0, &q), TAB_OK);
    tab_page_free(&q);
    assert_int_equal(tab_dispatch_mouse(t, nid, "pointermove,mousemove", 9, 6, 0, &q), TAB_OK);
    tab_page_free(&q);
    assert_int_equal(tab_dispatch_mouse(t, nid, "pointerup,mouseup", 12, 6, 0, &q), TAB_OK);
    tab_page_free(&q);
    expect_eval(t, "log.join(' ')",
                "pointerdown:1:PointerEvent:5:0:mouse mousedown:1:MouseEvent:5 "
                "pointermove:1:PointerEvent:9:0:mouse mousemove:1:MouseEvent:9 "
                "pointerup:0:PointerEvent:12:0:mouse mouseup:0:MouseEvent:12");
    tab_close(t);
}

/* Keyboard for a frame (spec/js_dom.md 7d): a press focuses the nearest focusable element, keys
 * go to document.activeElement as keydown/keypress/keyup, and an uncancelled key edits a text
 * control (its default action) with an `input` event. */
static void test_host_keys_reach_focused_control(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=\"lbl\">name</p><input id=\"i\" value=\"\"><script>var log=[];"
        "var i=document.getElementById('i');"
        "i.addEventListener('focus',function(){ log.push('focus'); });"
        "i.addEventListener('keydown',function(e){ log.push('kd:'+e.key+':'+e.constructor.name); if(e.key==='x') e.preventDefault(); });"
        "i.addEventListener('input',function(e){ log.push('in:'+i.value); });"
        "document.addEventListener('keyup',function(e){ log.push('ku:'+e.key); });"
        "</script></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "String(document.activeElement===document.body)", "true");
    tab_eval_result r;
    static const char hq[] = "String(document.getElementById('i')._h)";
    assert_int_equal(tab_eval(t, hq, sizeof hq - 1, &r), TAB_OK);
    dom_node_id nid = (dom_node_id)strtol(r.value, NULL, 10);
    tab_eval_result_free(&r);
    tab_page q;
    assert_int_equal(tab_dispatch_mouse(t, nid, "pointerdown,mousedown", 2, 2, 0, &q), TAB_OK);
    tab_page_free(&q);
    expect_eval(t, "String(document.activeElement===i)", "true");
    const char *keys[] = { "h", "x", "i", "Backspace", "!" };
    for (size_t k = 0; k < sizeof keys / sizeof keys[0]; ++k) {
        const char *txt = strlen(keys[k]) == 1 ? keys[k] : "";
        assert_int_equal(tab_dispatch_event(t, DOM_NODE_NONE, "hostkey", keys[k], 0, txt, &q), TAB_OK);
        tab_page_free(&q);
        assert_int_equal(tab_dispatch_event(t, DOM_NODE_NONE, "hostkeyup", keys[k], 0, "", &q), TAB_OK);
        tab_page_free(&q);
    }
    expect_eval(t, "i.value", "h!");
    expect_eval(t, "log.join(' ')",
                "focus kd:h:KeyboardEvent in:h ku:h kd:x:KeyboardEvent ku:x kd:i:KeyboardEvent in:hi ku:i "
                "kd:Backspace:KeyboardEvent in:h ku:Backspace kd:!:KeyboardEvent in:h! ku:!");
    /* the reply says the key was consumed by an editable (2), cancelled (1) or not (0), so the
     * window knows whether Space/arrows still scroll */
    assert_int_equal(tab_dispatch_event(t, DOM_NODE_NONE, "hostkey", "y", 0, "y", &q), TAB_OK);
    assert_int_equal(q.default_prevented, 2);
    tab_page_free(&q);
    assert_int_equal(tab_dispatch_event(t, DOM_NODE_NONE, "hostkey", "x", 0, "x", &q), TAB_OK);
    assert_int_equal(q.default_prevented, 1);
    tab_page_free(&q);
    assert_int_equal(q.focus_node, nid);
    expect_eval(t, "i.blur(); 'ok'", "ok");
    assert_int_equal(tab_dispatch_event(t, DOM_NODE_NONE, "hostkey", "z", 0, "z", &q), TAB_OK);
    assert_int_equal(q.default_prevented, 0);
    assert_int_equal(q.focus_node, DOM_NODE_NONE);
    tab_page_free(&q);
    expect_eval(t, "i.value", "h!y");
    /* focus() / blur() are real; a press on a non-focusable element blurs */
    expect_eval(t, "i.blur(); String(document.activeElement===document.body)", "true");
    expect_eval(t, "i.focus(); String(document.activeElement===i)", "true");
    tab_close(t);
}

/* Named access on the Window object (spec/js_named.md). */
static void test_window_named_elements(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    static const char H[] = "<p id=x>X</p><p id=y>Y</p><p id=name>N</p><p id=w>W</p><script>var y=1;</script>";
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "[x.textContent, window.x===x, 'x' in window, y, typeof name, typeof nada, w.id].join()",
                "X,true,true,1,string,undefined,w");
    expect_eval(t, "(function(){ try{ nada; }catch(e){ return e.name; } })()", "ReferenceError");
    expect_eval(t, "x.remove(); typeof x", "undefined");
    expect_eval(t, "w=5; w+','+document.getElementById('w').id", "5,w");
    tab_close(t);
}

/* autofocus (HTML 6.6.7): once loaded, the first focusable candidate takes the focus, with its
 * event, unless the page already focused something; with or without page script. */
static void test_autofocus_takes_focus_on_load(void **state) {
    (void)state;
    static const struct { const char *html; int js; const char *want; } C[] = {
        { "<input id=a><input type=hidden autofocus><textarea id=b autofocus></textarea><input id=c autofocus>"
          "<script>var n=0;b.onfocus=function(){n++}</script>", 1, "b1" },
        { "<input id=a autofocus><input id=b><script>b.focus();var n=0</script>", 1, "b0" },
        { "<input id=a><script>var n=0</script>", 1, "none0" },
        { "<input id=a><input id=b autofocus>", 0, NULL },
    };
    for (size_t i = 0; i < sizeof C / sizeof C[0]; ++i) {
        tab *t = NULL;
        tab_page p;
        assert_int_equal(tab_open(&t), TAB_OK);
        assert_int_equal(tab_load_full(t, C[i].html, strlen(C[i].html), "https://site.test/", C[i].js, 0, 0, &p), TAB_OK);
        if (i == 2) assert_int_equal(p.focus_node, DOM_NODE_NONE);
        else assert_int_not_equal(p.focus_node, DOM_NODE_NONE);
        tab_page_free(&p);
        if (C[i].want != NULL) expect_eval(t, "(document.activeElement.id||'none')+n", C[i].want);
        tab_close(t);
    }
}

/* An iframe with no src, about:blank or srcdoc is same-origin: its contentWindow has a location
 * (HTML 7.3.1). BotGuard reads f.contentWindow.location.href and failed on undefined, so Google's
 * sign-in RPC carried no attestation. */
static void test_blank_iframe_window_has_location(void **state) {
    (void)state;
    static const char H[] = "<html><body><p>x</p></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/x", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "var f=document.createElement('iframe'); String(f.contentWindow)", "null");
    expect_eval(t, "document.body.appendChild(f); f.contentWindow.location.href", "about:blank");
    expect_eval(t, "var g=document.createElement('iframe'); g.src='about:blank'; document.body.appendChild(g);"
                   " g.contentWindow.location.href+'|'+(g.contentWindow.document?'doc':'nodoc')", "about:blank|doc");
    /* a blank frame's window is a whole Window (BotGuard runs O.eval(...) on it): eval, the
     * builtins and timers are there, its own document and location stay its own */
    expect_eval(t, "var bw=g.contentWindow; [bw.eval('1+1'), typeof bw.Array, typeof bw.setTimeout, typeof bw.JSON.parse,"
                   " bw.document===g.contentDocument, bw.location.href, bw.window===bw, bw.self===bw].join('|')",
                   "2|function|function|function|true|about:blank|true|true");
    /* ...and it is its OWN realm (HTML 7.3.1, ECMA-262 9.3): its builtins are not ours, what its
     * eval creates belongs to it, and the page's globals reach it through the window. In one
     * shared realm `bw.Array===Array` was true: a frame that is not a frame. */
    expect_eval(t, "[bw.Array===Array, bw.Object===Object, bw.eval('[]') instanceof Array,"
                   " bw.eval('[]') instanceof bw.Array, Array.isArray(bw.eval('[]')), bw.Function('return 1')() ,"
                   " bw.eval('typeof navigator+typeof document+(window===self)+(document===parent.document?1:0)'),"
                   " bw.eval('typeof Error.prototype.stack'), Object.getPrototypeOf(bw.eval('({})'))===bw.Object.prototype,"
                   " bw.eval('(function(){ try{ null.x }catch(e){ return e instanceof TypeError } })()'),"
                   " typeof bw.SharedArrayBuffer].join('|')",
                   "false|false|false|true|true|1|objectobjecttrue0|string|true|true|undefined");
    expect_eval(t, "bw.eval('var leak=5'); String(typeof leak)+'|'+bw.leak", "undefined|5");
    /* a blank frame fires `load` in a task once it is in the document (HTML 7.3.1) */
    expect_eval(t, "var lz=0; var b=document.createElement('iframe'); b.onload=function(){ lz++; };"
                   " document.body.appendChild(b); String(lz)", "0");
    { tab_page q; assert_int_equal(tab_tick(t, 10, &q), TAB_OK); tab_page_free(&q); }
    { tab_page q; assert_int_equal(tab_tick(t, 10, &q), TAB_OK); tab_page_free(&q); }
    expect_eval(t, "String(lz)", "1");
    /* a live frame: same origin reads its URL; another origin throws SecurityError (Firefox) */
    expect_eval(t, "var s=document.createElement('iframe'); s.src='https://site.test/inner'; document.body.appendChild(s);"
                   " s.contentWindow.location.href", "https://site.test/inner");
    /* same-origin: a whole Window synchronously (Google's BotGuard runs win.eval(code) on /_/bscframe) */
    expect_eval(t, "var sw=s.contentWindow; [sw.eval('2*3'), typeof sw.Array, typeof sw.postMessage, sw===s.contentWindow,"
                   " sw.location.pathname, typeof sw.document].join('|')", "6|function|function|true|/inner|object");
    expect_eval(t, "[sw.Array===Array, sw.eval('[]') instanceof sw.Array, sw.eval('location.pathname'), sw.eval('top===parent')].join('|')",
                   "false|true|/inner|true");
    expect_eval(t, "var c=document.createElement('iframe'); c.src='https://other.test/x'; document.body.appendChild(c);"
                   " (function(){ try{ return c.contentWindow.location.href; }catch(e){ return e.name; } })()+'|'+typeof c.contentWindow.eval", "SecurityError|undefined");
    expect_eval(t, "var d=document.createElement('iframe'); d.srcdoc='<p id=q>hola</p>'; document.body.appendChild(d);"
                   " [d.contentWindow.location.href, d.contentDocument.getElementById('q').textContent, d.contentWindow.eval('1+1')].join('|')",
                "about:srcdoc|hola|2");
    expect_eval(t, "var e=document.createElement('iframe'); e.setAttribute('sandbox','allow-scripts'); e.srcdoc='<p>x</p>'; document.body.appendChild(e);"
                   " (function(){ try{ return e.contentWindow.location.href; }catch(x){ return x.name; } })()+'|'+e.contentDocument", "SecurityError|null");
    tab_close(t);
}

/* An iframe inside a shadow root is a frame like any other: it is started and a blank one fires
 * load. Page queries stop at the shadow boundary; the frame scan must not. */
static void test_iframe_in_shadow_root_is_started(void **state) {
    (void)state;
    static const char H[] = "<html><body><div id=h></div></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/x", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "var sr=document.getElementById('h').attachShadow({mode:'open'}), lz=0;"
                   " var a=document.createElement('iframe'); a.src='https://site.test/inner'; sr.appendChild(a);"
                   " var b=document.createElement('iframe'); b.onload=function(){ lz++; }; sr.appendChild(b);"
                   " String(document.querySelectorAll('iframe').length)", "0");
    { tab_page q; assert_int_equal(tab_tick(t, 10, &q), TAB_OK); tab_page_free(&q); }
    { tab_page q; assert_int_equal(tab_tick(t, 10, &q), TAB_OK); tab_page_free(&q); }
    expect_eval(t, "(a.getAttribute('data-fzf')!==null)+'|'+lz", "true|1");
    tab_close(t);
}

/* Headers (Fetch 5.2): iterable in sorted name order with combined values; Google's sign-in reads
 * response headers through entries() and failed with "not a function". */
static void test_headers_iterate_like_fetch(void **state) {
    (void)state;
    static const char H[] = "<html><body><p>h</p></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t,
        "var h=new Headers([['X-B','2'],['x-a','1']]); h.append('x-b','3');"
        "var o=[]; for(var e of h.entries()) o.push(e[0]+'='+e[1]);"
        "[o.join('&'), Array.from(h.keys()).join(','), Array.from(h.values()).join('|'),"
        " h.get('X-B'), Array.from(h).length, typeof h[Symbol.iterator]].join(' ')",
        "x-a=1&x-b=2, 3 x-a,x-b 1|2, 3 2, 3 2 function");
    tab_close(t);
}

/* After the load, a trusted page's task (timer, handler) gets a Firefox-like slow-script budget, not
 * the untrusted 1 s: hCaptcha's proof-of-work runs ~1-3 s in a timer and was interrupted. */
static const char LONGTASK_PAGE[] =
    "<html><body><script>var done='no';"
    "setTimeout(function(){ var t=Date.now(); while(Date.now()-t<1300){} done='yes'; }, 5);"
    "</script></body></html>";

static void long_task_case(int net, const char *want) {
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, net);
    assert_int_equal(tab_load_full(t, LONGTASK_PAGE, sizeof LONGTASK_PAGE - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_tick(t, 10, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "done", want);
    tab_close(t);
}

/* --- canvas 2D + script images (spec/canvas2d.md, spec/js_canvas.md) --- */

/* 3x2 opaque blue PNG. */
static const unsigned char BLUE_PNG[] = {
    0x89,0x50,0x4e,0x47,0x0d,0x0a,0x1a,0x0a,0x00,0x00,0x00,0x0d,0x49,0x48,0x44,0x52,0x00,0x00,0x00,0x03,
    0x00,0x00,0x00,0x02,0x08,0x06,0x00,0x00,0x00,0x9d,0x74,0x66,0x1a,0x00,0x00,0x00,0x10,0x49,0x44,0x41,
    0x54,0x78,0x9c,0x63,0x60,0x60,0xf8,0xff,0x1f,0x81,0x91,0x38,0x00,0x8f,0x8a,0x0b,0xf5,0xd7,0xcb,0x9a,
    0x72,0x00,0x00,0x00,0x00,0x49,0x45,0x4e,0x44,0xae,0x42,0x60,0x82 };

static int g_img_fetches;
static int image_fetch(void *ctx, const char *method, const char *url,
                       const char *body, size_t body_len,
                       int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (url == NULL) return -1;
    g_img_fetches++;
    if (strstr(url, "/blue.png") != NULL) {
        *ob = (char *)malloc(sizeof BLUE_PNG);
        if (*ob == NULL) return -1;
        memcpy(*ob, BLUE_PNG, sizeof BLUE_PNG);
        *ol = sizeof BLUE_PNG;
        *oct = strdup("image/png");
    } else {
        *ob = strdup("not an image");
        *ol = 12;
        *oct = strdup("text/plain");
    }
    *st = 200;
    return 0;
}

/* The canvas element of a view, as the painter sees it. */
static const pv_run *view_canvas_run(const pv_view *v) {
    for (size_t i = 0; v != NULL && i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->kind == PV_IMAGE && r->src != NULL && strncmp(r->src, PV_CANVAS_SCHEME, sizeof PV_CANVAS_SCHEME - 1) == 0)
            return r;
    }
    return NULL;
}

static void test_canvas_draws_and_reaches_view(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body><canvas id=\"c\" width=\"4\" height=\"3\">fallback text</canvas><script>"
        "var c=document.getElementById('c'), x=c.getContext('2d');"
        "x.fillStyle='rgb(255,0,0)'; x.fillRect(0,0,4,3);"
        "x.fillStyle='nonsense';"
        "document.title=[x.fillStyle, x.getImageData(1,1,1,1).data.join(','),"
        "  x instanceof CanvasRenderingContext2D, c.getContext('2d')===x, x.canvas===c,"
        "  typeof x.arc, Object.getOwnPropertyNames(x).length].join('|');"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);   /* trusted: readback is exact (untrusted pages read poisoned bytes) */
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "#ff0000|255,0,0,255|true|true|true|function|0");
    /* the canvas is a replaced element: its fallback is not painted, its pixels travel */
    assert_false(view_has_text(p.view, "fallback text"));
    const pv_run *cr = view_canvas_run(p.view);
    assert_non_null(cr);
    assert_int_equal(cr->img_w, 4);
    assert_int_equal(cr->img_h, 3);
    const pv_canvas *cv = pv_canvas_find(p.view, (int32_t)strtol(cr->src + sizeof PV_CANVAS_SCHEME - 1, NULL, 10));
    assert_non_null(cv);
    assert_int_equal(cv->w, 4);
    assert_int_equal(cv->h, 3);
    uint32_t px0;
    memcpy(&px0, cv->data + cv->stride + 4, 4);
    assert_int_equal(px0, 0xFFFF0000u);
    tab_page_free(&p);
    /* width= clears the canvas and resets the state */
    expect_eval(t, "c.width=4; [x.getImageData(1,1,1,1).data[3], x.fillStyle].join(',')", "0,#000000");
    tab_close(t);
}

static void test_canvas_draw_in_timer_is_not_unchanged(void **state) {
    (void)state;
    static const char H[] = LAZY_PAGE(
        "var cv=document.createElement('canvas'); cv.width=2; cv.height=2; document.body.appendChild(cv);"
        "var g=cv.getContext('2d');"
        "setTimeout(function(){ g.fillStyle='#00ff00'; g.fillRect(0,0,2,2); }, 10);");
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_lazy_ticks(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    int step = p.next_timer_ms;
    assert_true(step > 0);
    tab_page_free(&p);
    tab_page q;
    assert_int_equal(tab_tick(t, step, &q), TAB_OK);
    assert_int_equal(q.unchanged, 0);   /* only pixels changed, and they must reach the window */
    const pv_run *cr = view_canvas_run(q.view);
    assert_non_null(cr);
    const pv_canvas *cv = pv_canvas_find(q.view, (int32_t)strtol(cr->src + sizeof PV_CANVAS_SCHEME - 1, NULL, 10));
    assert_non_null(cv);
    uint32_t px0;
    memcpy(&px0, cv->data, 4);
    assert_int_equal(px0, 0xFF00FF00u);
    tab_page_free(&q);
    tab_close(t);
}

/* Settles the page's pending work (async fetches, load events) a few ticks at a time. */
static void settle_title(tab *t, const char *want) {
    for (int i = 0; i < 40; ++i) {
        tab_page q;
        assert_int_equal(tab_tick(t, 20, &q), TAB_OK);
        int done = q.title != NULL && strcmp(q.title, want) == 0;
        tab_page_free(&q);
        if (done) return;
    }
    expect_eval(t, "document.title", want);
}

static void test_script_image_loads_and_draws(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body><script>"
        "var i=new Image(); i.crossOrigin='anonymous';"
        "i.onload=function(){ var c=document.createElement('canvas'); c.width=3; c.height=2;"
        "  var x=c.getContext('2d'); x.drawImage(i,0,0);"
        "  document.title='L'+i.naturalWidth+'x'+i.naturalHeight+':'+i.complete+':'+i.width+':'+x.getImageData(2,1,1,1).data.join(','); };"
        "i.onerror=function(){ document.title='E'; };"
        "i.src='https://img.test/blue.png';"
        "var b=document.createElement('img'); b.addEventListener('error',function(){ document.body.setAttribute('data-bad','1'); });"
        "b.src='https://img.test/text.txt';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, image_fetch, NULL);
    tab_set_net_allowed(t, 1);
    g_img_fetches = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    settle_title(t, "L3x2:true:3:0,0,255,255");
    expect_eval(t, "document.body.getAttribute('data-bad')", "1");
    assert_int_equal(g_img_fetches, 2);
    /* a data: image decodes in the worker, with no fetch at all */
    static const char D[] =
        "var d=new Image(); d.onload=function(){ document.title='D'+d.naturalWidth; };"
        "d.src='data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAMAAAACCAYAAACddGYaAAAAEElEQVR4nGNgYPj/H4GROACPigv118uacgAAAABJRU5ErkJggg=='; 'ok'";
    expect_eval(t, D, "ok");
    settle_title(t, "D3");
    assert_int_equal(g_img_fetches, 2);
    tab_close(t);
}

static void test_script_image_fetches_nothing_untrusted(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body><script>"
        "var i=document.createElement('img'); i.src='https://img.test/blue.png';"
        "document.title=String(i.complete)+':'+i.naturalWidth+':'+i.width;"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, image_fetch, NULL);
    g_img_fetches = 0;
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "true:0:0");
    tab_page_free(&p);
    assert_int_equal(g_img_fetches, 0);
    tab_close(t);
}

static void test_trusted_task_budget_after_load(void **state) {
    (void)state;
    long_task_case(1, "yes");
    long_task_case(0, "no");
}

/* Cross-window messaging (spec/popup_link.md 3): the opener posts through the proxy, receives
 * the popup's messages with event.source === that proxy, and sees closed after WIN_CLOSED. */
static const char OPENER_PAGE[] =
    "<html><body><button id=\"b\">login</button><p id=\"o\">idle</p><script>"
    "var pop=null;"
    "window.addEventListener('message',function(e){"
    "  document.getElementById('o').textContent='got '+e.data.token+' '+e.origin+' '+(e.source===pop);"
    "  pop.postMessage({ack:1},'https://idp.test'); pop.close(); });"
    "document.getElementById('b').addEventListener('click',function(){"
    "  pop = window.open('https://idp.test/auth','auth','width=500,height=600'); });"
    "</script></body></html>";

static void test_window_proxy_messages_and_close(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, OPENER_PAGE, sizeof OPENER_PAGE - 1,
                                   "https://app.test/", 1, 0, 0, &p), TAB_OK);
    dom_node_id nid = view_find_text(p.view, "login")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_int_equal(c.nopen, 1);
    assert_int_equal(c.open_tokens[0], 1);
    tab_page_free(&c);
    static const char msg[] = "https://idp.test\nw1\n\n{\"token\":\"abc\"}";
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_WIN_MSG, 0, msg, sizeof msg - 1, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "got abc https://idp.test true"));
    int post = 0, close = 0;
    for (size_t i = 0; i < c.nws; ++i) {
        if (c.ws[i].kind == TAB_WS_WIN_POST && c.ws[i].id == 1
            && strcmp(c.ws[i].data, "https://idp.test\n\n{\"ack\":1}") == 0) post = 1;
        if (c.ws[i].kind == TAB_WS_WIN_CLOSE && c.ws[i].id == 1) close = 1;
    }
    assert_true(post && close);
    tab_page_free(&c);
    assert_int_equal(tab_ws_event(t, 1, TAB_WSE_WIN_CLOSED, 0, NULL, 0, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "String(pop.closed)", "true");
    tab_close(t);
}

/* HTML 8.1.7.3: a microtask checkpoint follows every callback. A promise a message handler resolves
 * settles in the same delivery -- the page has no timer that would otherwise drain it (hCaptcha's
 * checkbox waits on exactly this). */
static const char MICRO_PAGE[] =
    "<html><body><p id=\"o\">idle</p><script>"
    "window.addEventListener('message',function(e){"
    "  Promise.resolve(e.data).then(function(v){ document.getElementById('o').textContent='settled '+v; }); });"
    "</script></body></html>";

static void test_message_handler_microtasks_settle_in_delivery(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, MICRO_PAGE, sizeof MICRO_PAGE - 1, "https://app.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    static const char msg[] = "https://idp.test\nw1\n\n\"hi\"";
    tab_page c;
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_WIN_MSG, 0, msg, sizeof msg - 1, &c), TAB_OK);
    assert_non_null(c.view);
    assert_non_null(view_find_text(c.view, "settled hi"));
    tab_page_free(&c);
    tab_close(t);
}

/* The popup side: window.opener exists only for a load flagged with an opener; it posts with
 * id 0, window.close() records a self-close, and WIN_CLOSED(0) makes opener null. */
static const char POPUP_PAGE[] =
    "<html><body><p id=\"o\">x</p><script>"
    "document.getElementById('o').textContent = 'op ' + (window.opener ? 'yes' : 'no');"
    "if (window.opener) { window.opener.postMessage({token:'t1'}, 'https://app.test'); window.close(); }"
    "</script></body></html>";

/* A blank iframe's window has a location (Google's sign-in probes contentWindow.location.href). */
static const char BLANK_FRAME_PAGE[] =
    "<html><body><p id=\"o\">x</p><script>"
    "var f=document.createElement('iframe'); document.body.appendChild(f);"
    "document.getElementById('o').textContent='loc '+f.contentWindow.location.href;"
    "</script></body></html>";

static void test_blank_frame_has_location(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, BLANK_FRAME_PAGE, sizeof BLANK_FRAME_PAGE - 1,
                                   "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "loc about:blank"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_popup_has_opener_only_when_flagged(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, POPUP_PAGE, sizeof POPUP_PAGE - 1,
                                   "https://idp.test/cb", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "op no"));
    tab_page_free(&p);
    tab_set_has_opener(t, 1);
    assert_int_equal(tab_load_full(t, POPUP_PAGE, sizeof POPUP_PAGE - 1,
                                   "https://idp.test/cb", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "op yes"));
    int post = 0, close = 0;
    for (size_t i = 0; i < p.nws; ++i) {
        if (p.ws[i].kind == TAB_WS_WIN_POST && p.ws[i].id == 0
            && strcmp(p.ws[i].data, "https://app.test\n\n{\"token\":\"t1\"}") == 0) post = 1;
        if (p.ws[i].kind == TAB_WS_WIN_CLOSE && p.ws[i].id == 0) close = 1;
    }
    assert_true(post && close);
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_WIN_CLOSED, 0, NULL, 0, &c), TAB_OK);
    tab_page_free(&c);
    expect_eval(t, "String(window.opener)", "null");
    tab_close(t);
}

static void test_window_open_absent_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    open_page(0, &t, &p);
    dom_node_id nid = view_find_text(p.view, "pop")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_int_equal(c.nopen, 0);
    tab_page_free(&c);
    tab_eval_result e;
    assert_int_equal(tab_eval(t, "typeof open", 11, &e), TAB_OK);
    assert_string_equal(e.value, "undefined");
    tab_eval_result_free(&e);
    tab_close(t);
}

/* document.domain (read-only) and window.postMessage to ITSELF for a trusted host: GitHub
 * reads the former at boot, reddit's scheduler uses the latter as a macrotask. No channel to
 * another window exists, so an untrusted page keeps both absent. */
static const char SELFMSG_PAGE[] =
    "<html><body><p id=\"d\">none</p><p id=\"o\">none</p><script>"
    "document.getElementById('d').textContent='dom:'+document.domain;"
    "window.addEventListener('message',function(e){"
    "  document.getElementById('o').textContent='msg:'+e.data.k+':'+e.origin+':'+(e.source===window);});"
    "window.postMessage({k:7},'*');"
    "</script></body></html>";

static void test_self_postmessage_and_document_domain_trusted(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, SELFMSG_PAGE, sizeof SELFMSG_PAGE - 1,
                                   "https://site.test/x", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "dom:site.test"));
    int ms = p.next_timer_ms;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_tick(t, ms, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "msg:7:https://site.test:true"));
    tab_page_free(&c);
    tab_close(t);
}

/* A prototype accessor reached with a receiver that has no own member of that name must fail
 * like a browser ("Illegal invocation"), not re-enter itself until the stack is gone (OSM's
 * jQuery code threw RangeError from the delegating setter). */
static void test_prototype_accessor_without_own_member_does_not_recurse(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, "<html><body>x</body></html>", 27,
                                   "https://site.test/x", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    static const char JS[] =
        "var o=Object.create(HTMLElement.prototype), r=[];"
        "['title','hidden','innerText'].forEach(function(n){"
        "  try{ o[n]='v'; r.push('ok'); }catch(e){ r.push(e.name); } });"
        "r.join(',')";
    tab_eval_result e;
    assert_int_equal(tab_eval(t, JS, sizeof JS - 1, &e), TAB_OK);
    assert_non_null(e.value);
    assert_null(strstr(e.value, "RangeError"));
    tab_eval_result_free(&e);
    tab_close(t);
}

static void test_postmessage_absent_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);
    tab_page p;
    assert_int_equal(tab_load_full(t, "<html><body>x</body></html>", 27,
                                   "https://site.test/x", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_eval_result e;
    assert_int_equal(tab_eval(t, "typeof postMessage", 18, &e), TAB_OK);
    assert_string_equal(e.value, "undefined");
    tab_eval_result_free(&e);
    tab_close(t);
}

/* WebSocket through the real worker (spec/js_dom.md 7f): the page records ops, the
 * parent would own the socket, and pushes events back with OP_WS_EVENT. */
static const char WS_PAGE[] =
    "<html><body><p id=\"o\">idle</p><script>"
    "var s = (typeof WebSocket==='function') ? new WebSocket('/live') : null;"
    "if (s) { s.onopen=function(){ s.send('hi'); document.getElementById('o').textContent='opened'; };"
    "  s.onmessage=function(e){ document.getElementById('o').textContent='got '+e.data; }; }"
    "</script></body></html>";

static void test_websocket_ops_and_events_cross_the_worker(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, WS_PAGE, sizeof WS_PAGE - 1, "https://site.test/dir/",
                                   1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 1);
    assert_int_equal(p.ws[0].kind, TAB_WS_OPEN);
    assert_string_equal(p.ws[0].data, "wss://site.test/live");
    int id = p.ws[0].id;
    tab_page_free(&p);

    tab_page c;
    assert_int_equal(tab_ws_event(t, id, TAB_WSE_OPEN, 0, NULL, 0, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "opened"));
    assert_int_equal(c.nws, 1);
    assert_int_equal(c.ws[0].kind, TAB_WS_SEND_TEXT);
    assert_string_equal(c.ws[0].data, "hi");
    tab_page_free(&c);
    assert_int_equal(tab_ws_event(t, id, TAB_WSE_TEXT, 0, "pong", 4, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "got pong"));
    tab_page_free(&c);
    tab_close(t);
}

static void test_websocket_absent_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);
    tab_page p;
    assert_int_equal(tab_load_full(t, WS_PAGE, sizeof WS_PAGE - 1, "https://site.test/dir/",
                                   1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 0);
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_ws_event(t, 1, TAB_WSE_TEXT, 0, "x", 1, &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "idle"));
    tab_page_free(&c);
    tab_close(t);
}

/* Iframes through the real worker (spec/frame_broker.md): the top document surfaces its <iframe>
 * as a FRAME_OPEN op; a document loaded as frame 3 posts to its parent; the routed reply arrives
 * as FRAME_MSG and reaches the page's message listener. Untrusted hosts get none of it. */
static const char FRAME_TOP_PAGE[] =
    "<html><body><p id=\"o\">idle</p><iframe src=\"/anchor\"></iframe><script>"
    "window.addEventListener('message',function(e){"
    "  document.getElementById('o').textContent='top got '+e.data.v+' from '+e.origin; });"
    "</script></body></html>";

static const char FRAME_CHILD_PAGE[] =
    "<html><body><p id=\"o\">child</p><script>"
    "window.addEventListener('message',function(e){"
    "  document.getElementById('o').textContent='child got '+e.data; });"
    "parent.postMessage({v:7},'https://top.test');"
    "</script></body></html>";

static void test_frames_cross_the_worker(void **state) {
    (void)state;
    tab *top = NULL, *kid = NULL;
    assert_int_equal(tab_open(&top), TAB_OK);
    assert_int_equal(tab_open(&kid), TAB_OK);
    tab_set_net_allowed(top, 1);
    tab_set_net_allowed(kid, 1);
    tab_page p;
    assert_int_equal(tab_load_full(top, FRAME_TOP_PAGE, sizeof FRAME_TOP_PAGE - 1,
                                   "https://top.test/", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 1);
    assert_int_equal(p.ws[0].kind, TAB_WS_FRAME_OPEN);
    assert_string_equal(p.ws[0].data, "https://top.test/anchor");
    tab_page_free(&p);

    tab_set_frame_id(kid, 3);
    assert_int_equal(tab_load_full(kid, FRAME_CHILD_PAGE, sizeof FRAME_CHILD_PAGE - 1,
                                   "https://top.test/anchor", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 1);
    assert_int_equal(p.ws[0].kind, TAB_WS_FRAME_POST);
    assert_int_equal(p.ws[0].id, -1);
    assert_string_equal(p.ws[0].data, "https://top.test\n\n{\"v\":7}");
    tab_page_free(&p);

    const char *m = "https://top.test\nc1\n\n{\"v\":7}";
    tab_page c;
    assert_int_equal(tab_ws_event(top, 0, TAB_WSE_FRAME_MSG, 0, m, strlen(m), &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "top got 7 from https://top.test"));
    tab_page_free(&c);
    const char *r = "https://top.test\np\n\n\"hi\"";
    assert_int_equal(tab_ws_event(kid, 0, TAB_WSE_FRAME_MSG, 0, r, strlen(r), &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "child got hi"));
    tab_page_free(&c);
    tab_close(top);
    tab_close(kid);
}

static void test_frames_absent_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);
    tab_page p;
    assert_int_equal(tab_load_full(t, FRAME_TOP_PAGE, sizeof FRAME_TOP_PAGE - 1,
                                   "https://top.test/", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.nws, 0);
    tab_page_free(&p);
    const char *m = "https://top.test\nc1\n\n{\"v\":7}";
    tab_page c;
    assert_int_equal(tab_ws_event(t, 0, TAB_WSE_FRAME_MSG, 0, m, strlen(m), &c), TAB_OK);
    assert_non_null(view_find_text(c.view, "idle"));
    tab_page_free(&c);
    tab_close(t);
}

/* In-memory localStorage through the real worker (spec/web_storage.md). */
static const char LS_PAGE[] =
    "<html><body><p id=\"o\">x</p><button id=\"b\">save</button><script>"
    "document.getElementById('o').textContent = 'seed=' + localStorage.getItem('a');"
    "localStorage.setItem('b','2');"
    "if (sessionStorage.getItem('a')) sessionStorage.setItem('state','abc');"
    "document.getElementById('b').addEventListener('click',function(){ localStorage.setItem('c','3'); });"
    "</script></body></html>";

static void ls_load(int net, tab **t, tab_page *p) {
    const char *k[] = { "a" }, *v[] = { "1" };
    size_t kl[] = { 1 }, vl[] = { 1 };
    char *seed = NULL;
    size_t sl = 0;
    assert_int_equal(wst_pack(k, kl, v, vl, 1, &seed, &sl), 0);
    assert_int_equal(tab_open(t), TAB_OK);
    tab_set_net_allowed(*t, net);
    tab_set_storage(*t, WST_LOCAL, seed, sl);
    tab_set_storage(*t, WST_SESSION, seed, sl);
    free(seed);
    assert_int_equal(tab_load_full(*t, LS_PAGE, sizeof LS_PAGE - 1, "https://site.test/",
                                   1, 0, 0, p), TAB_OK);
}

static void test_local_storage_seeded_and_collected_for_trusted(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    ls_load(1, &t, &p);
    assert_non_null(view_find_text(p.view, "seed=1"));
    assert_non_null(p.storage[WST_LOCAL].blob);
    wst_db *db = wst_new();
    assert_int_equal(wst_replace(db, "https://site.test", p.storage[WST_LOCAL].blob, p.storage[WST_LOCAL].len), 0);
    assert_int_equal(wst_origin_bytes(db, "https://site.test"), 4);   /* a=1, b=2 */
    assert_int_equal(wst_replace(db, "7 https://site.test", p.storage[WST_SESSION].blob, p.storage[WST_SESSION].len), 0);
    assert_int_equal(wst_origin_bytes(db, "7 https://site.test"), 2 + 8);   /* a=1, state=abc */
    dom_node_id nid = view_find_text(p.view, "save")->node_id;
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    assert_non_null(c.storage[WST_LOCAL].blob);
    assert_null(c.storage[WST_SESSION].blob);                        /* unchanged */
    assert_int_equal(wst_replace(db, "https://site.test", c.storage[WST_LOCAL].blob, c.storage[WST_LOCAL].len), 0);
    assert_int_equal(wst_origin_bytes(db, "https://site.test"), 6);
    tab_page_free(&c);
    wst_free(db);
    tab_close(t);
}

static void test_local_storage_never_seeded_for_untrusted(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    ls_load(0, &t, &p);
    assert_non_null(view_find_text(p.view, "seed=null"));
    assert_null(p.storage[WST_LOCAL].blob);
    assert_null(p.storage[WST_SESSION].blob);
    tab_page_free(&p);
    tab_close(t);
}

/* ES modules through the real worker (plan B6, spec/js_sandbox.md 7b). */
static int stub_module_fetch(void *ctx, const char *method, const char *url,
                             const char *body, size_t body_len,
                             int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    const char *src = NULL;
    if (strcmp(url, "https://site.test/app/m.js") == 0)
        src = "import { word } from './dep.js';"
              "document.getElementById('o').textContent = word + ' ' + import.meta.url;";
    else if (strcmp(url, "https://site.test/app/dep.js") == 0)
        src = "export const word = 'module-ok';";
    else if (strcmp(url, "https://site.test/main.mjs") == 0)
        src = "document.getElementById('o').textContent = 'relative-src-ok';";
    else if (strcmp(url, "https://site.test/data.txt") == 0) {
        *ob = strdup("payload"); *ol = 7; *oct = strdup("text/plain"); *st = 200;
        return (*ob != NULL && *oct != NULL) ? 0 : -1;
    }
    else if (strcmp(url, "https://site.test/lazy.js") == 0)
        src = "document.getElementById('o').textContent = 'lazy-script-ran';";
    else if (strcmp(url, "https://site.test/app/abs.js") == 0)
        src = "export const word = 'abs-import-ok';";
    else if (strcmp(url, "https://site.test/app/mapped.js") == 0)
        src = "import { word } from 'dep';"
              "document.getElementById('o').textContent = 'mapped ' + word;";
    if (src == NULL) return -1;
    *ob = strdup(src);
    *ol = strlen(src);
    *oct = strdup("text/javascript");
    if (*ob == NULL || *oct == NULL) { free(*ob); free(*oct); return -1; }
    *st = 200;
    return 0;
}

static const char MODULE_PAGE[] =
    "<html><body><p id=\"o\">none</p>"
    "<script type=\"module\" src=\"/app/m.js\"></script>"
    "<script nomodule>document.getElementById('o').textContent='legacy';</script>"
    "</body></html>";

static const pv_run *module_page(int net, tab **t, tab_page *p, const char *needle) {
    assert_int_equal(tab_open(t), TAB_OK);
    tab_set_fetcher(*t, stub_module_fetch, NULL);
    tab_set_net_allowed(*t, net);
    assert_int_equal(tab_load_full(*t, MODULE_PAGE, sizeof MODULE_PAGE - 1,
                                   "https://site.test/index.html", 1, 0, 0, p), TAB_OK);
    return view_find_text(p->view, needle);
}

static void test_module_scripts_run_for_trusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_non_null(module_page(1, &t, &p, "module-ok https://site.test/app/m.js"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_nomodule_fallback_for_untrusted_host(void **state) {
    (void)state;
    tab *t = NULL;
    tab_page p;
    assert_non_null(module_page(0, &t, &p, "legacy"));
    tab_page_free(&p);
    tab_close(t);
}

/* A dynamic import() from a CLASSIC script resolves against the document URL (the script's
 * base URL), not the script's display name ("inline #1"): `import('/main.mjs')` on a trusted
 * page loads https://site.test/main.mjs. It used to throw "Failed to resolve module specifier",
 * which silently broke every lazy-loaded chunk (reddit, github). */
static void test_dynamic_import_from_classic_script_uses_document_base(void **state) {
    (void)state;
    static const char page[] =
        "<html><body><p id=\"o\">none</p>"
        "<script>import('/main.mjs');</script></body></html>";
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_module_fetch, NULL);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, page, sizeof page - 1, "https://site.test/index.html",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "relative-src-ok"));
    tab_page_free(&p);
    tab_close(t);
}

/* The network window is open for the worker's LATER turns too (timers, events), not only the load:
 * AJAX, a lazily inserted <script src> and a dynamic import() fired from a timer all reach the
 * parent's gated fetcher. Before, every one of them failed with status 0 once the load ended. */
static const pv_run *tick_page(const char *html, size_t len, tab **t, tab_page *p2,
                               const char *needle) {
    tab_page p;
    assert_int_equal(tab_open(t), TAB_OK);
    tab_set_fetcher(*t, stub_module_fetch, NULL);
    tab_set_net_allowed(*t, 1);
    assert_int_equal(tab_load_full(*t, html, len, "https://site.test/index.html", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    assert_int_equal(tab_tick(*t, 100, p2), TAB_OK);
    return view_find_text(p2->view, needle);
}

static void test_ajax_after_load_reaches_the_gated_fetcher(void **state) {
    (void)state;
    static const char page[] =
        "<html><body><p id=\"o\">none</p><script>setTimeout(function(){"
        "var x=new XMLHttpRequest(); x.open('GET','https://site.test/data.txt',false); x.send();"
        "document.getElementById('o').textContent='ajax:'+x.status+':'+x.responseText;},10);</script></body></html>";
    tab *t = NULL; tab_page p2;
    assert_non_null(tick_page(page, sizeof page - 1, &t, &p2, "ajax:200:payload"));
    tab_page_free(&p2); tab_close(t);
}

static void test_lazy_script_src_and_import_after_load(void **state) {
    (void)state;
    static const char page[] =
        "<html><body><p id=\"o\">none</p><script>setTimeout(function(){"
        "var s=document.createElement('script'); s.src='/lazy.js'; document.head.appendChild(s);},10);"
        "</script></body></html>";
    tab *t = NULL; tab_page p2;
    assert_non_null(tick_page(page, sizeof page - 1, &t, &p2, "lazy-script-ran"));
    tab_page_free(&p2); tab_close(t);
    static const char page2[] =
        "<html><body><p id=\"o\">none</p><script>setTimeout(function(){"
        "import('/main.mjs');},10);</script></body></html>";
    assert_non_null(tick_page(page2, sizeof page2 - 1, &t, &p2, "relative-src-ok"));
    tab_page_free(&p2); tab_close(t);
}

/* After the load, network time per worker operation is bounded: a slow server cannot hold the
 * window for the sum of every request a script issues -- once the budget is spent the rest fail
 * fast with status 0. */
static int slow_calls;
static int stub_slow_fetch(void *ctx, const char *method, const char *url, const char *body,
                           size_t body_len, int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)body_len;
    slow_calls++;
    usleep(150 * 1000);
    *ob = strdup("slow"); *ol = 4; *oct = strdup("text/plain"); *st = 200;
    return (*ob != NULL && *oct != NULL) ? 0 : -1;
}

static void test_post_load_network_time_is_bounded_per_operation(void **state) {
    (void)state;
    static const char page[] =
        "<html><body><p id=\"o\">none</p><script>setTimeout(function(){"
        "var ok=0; for(var i=0;i<12;i++){ var x=new XMLHttpRequest(); x.open('GET','https://site.test/s'+i,false);"
        "x.send(); if(x.status===200) ok++; }"
        "document.getElementById('o').textContent='ok='+ok;},10);</script></body></html>";
    tab *t = NULL; tab_page p, p2;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_slow_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_op_net_budget_ms(t, 400);
    slow_calls = 0;
    assert_int_equal(tab_load_full(t, page, sizeof page - 1, "https://site.test/index.html", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    int before = slow_calls;
    assert_int_equal(tab_tick(t, 100, &p2), TAB_OK);
    int served = slow_calls - before;
    assert_true(served >= 2 && served <= 4);       /* 400 ms budget / 150 ms each, never all 12 */
    assert_non_null(view_find_text(p2.view, served == 3 ? "ok=3" : served == 2 ? "ok=2" : "ok="));
    tab_page_free(&p2); tab_close(t);
}

/* A deferred request costs the operation that starts it nothing, so an operation that spent its network
 * time waiting for others still gets it: refusing it failed the page's fetch for good. */
static void test_spent_operation_still_starts_deferred_requests(void **state) {
    (void)state;
    static const char page[] =
        "<html><head><title>-</title></head><body><script>setTimeout(function(){"
        "for(var i=0;i<4;i++){ var x=new XMLHttpRequest(); x.open('GET','https://site.test/s'+i,false); x.send(); }"
        "var y=new XMLHttpRequest(); y.open('GET','https://site.test/late');"
        "y.onloadend=function(){ document.title=x.status+':'+y.status; }; y.send(); },10);</script></body></html>";
    tab *t = NULL; tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_slow_fetch, NULL);
    tab_set_async_fetcher(t, stub_slow_fetch, NULL, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_op_net_budget_ms(t, 200);
    assert_int_equal(tab_load_full(t, page, sizeof page - 1, "https://site.test/index.html", 1, 0, 0, &p), TAB_OK);
    char title[32] = "-";
    for (int i = 0; i < 40 && title[0] == '-'; ++i) {
        tab_page_free(&p);
        usleep(50 * 1000);
        assert_int_equal(tab_tick(t, 50, &p), TAB_OK);
        if (p.title != NULL) snprintf(title, sizeof title, "%s", p.title);
    }
    assert_string_equal(title, "0:200");
    tab_page_free(&p);
    tab_close(t);
}

/* A tick can run in the background (spec/tab.md async ticks): tab_tick_async returns at once, the
 * result arrives through an eventfd, and any OTHER worker call first waits for the job in flight
 * (the pipe is single-channel) and discards its stale view. This is what keeps the window alive
 * while a slow server answers a script's XHR. */
static const char SLOW_PAGE[] =
    "<html><body><p id=\"o\">none</p><script>setTimeout(function(){"
    "var ok=0; for(var i=0;i<3;i++){ var x=new XMLHttpRequest(); x.open('GET','https://site.test/s'+i,false);"
    "x.send(); if(x.status===200) ok++; }"
    "document.getElementById('o').textContent='ok='+ok;},10);</script></body></html>";

static tab *slow_tab(void) {
    tab *t = NULL; tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_slow_fetch, NULL);
    tab_set_net_allowed(t, 1);
    slow_calls = 0;
    assert_int_equal(tab_load_full(t, SLOW_PAGE, sizeof SLOW_PAGE - 1, "https://site.test/index.html", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    return t;
}

static long ms_since(const struct timespec *a) {
    struct timespec b;
    clock_gettime(CLOCK_MONOTONIC, &b);
    return (b.tv_sec - a->tv_sec) * 1000 + (b.tv_nsec - a->tv_nsec) / 1000000;
}

static void test_async_tick_returns_at_once_and_delivers_through_eventfd(void **state) {
    (void)state;
    tab *t = slow_tab();
    int fd = tab_async_fd(t);
    assert_true(fd >= 0);
    struct timespec t0;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    assert_int_equal(tab_tick_async(t, 100), TAB_OK);
    assert_true(ms_since(&t0) < 100);                    /* the 3 x 150 ms of network is not waited */
    assert_true(tab_async_busy(t));
    assert_int_equal(tab_tick_async(t, 100), TAB_ERR_BUSY);   /* one job at a time */
    struct pollfd pf = { fd, POLLIN, 0 };
    assert_int_equal(poll(&pf, 1, 4000), 1);             /* the completion event */
    tab_page p;
    tab_status st = TAB_ERR_IO;
    int was_tick = 0;
    assert_int_equal(tab_async_finish(t, &p, &st, &was_tick), TAB_OK);
    assert_int_equal(st, TAB_OK);
    assert_int_equal(was_tick, 1);
    assert_non_null(view_find_text(p.view, "ok=3"));
    tab_page_free(&p);
    assert_false(tab_async_busy(t));
    tab_close(t);
}

static void test_other_worker_calls_wait_for_the_job_and_discard_its_view(void **state) {
    (void)state;
    tab *t = slow_tab();
    assert_int_equal(tab_tick_async(t, 100), TAB_OK);
    tab_eval_result r;
    static const char js[] = "document.getElementById('o').textContent";
    assert_int_equal(tab_eval(t, js, sizeof js - 1, &r), TAB_OK);   /* waited for the tick first */
    assert_non_null(r.value);
    assert_string_equal(r.value, "ok=3");
    tab_eval_result_free(&r);
    tab_page p;
    tab_status st;
    assert_int_equal(tab_async_finish(t, &p, &st, NULL), TAB_ERR_NULL_ARG);   /* stale view discarded */
    tab_close(t);
}

/* <video> of a trusted page really loads (spec/media_probe.md): metadata from the container, the
 * HTML event sequence, autoplay advancing on timers to `ended`. */
static int media_fetch(void *ctx, const char *method, const char *url,
                       const char *body, size_t body_len,
                       int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)body; (void)body_len;
    if (url == NULL) return -1;
    if (strstr(url, "/clip.mp4") != NULL) {
        *ob = (char *)malloc(TINY_MP4_len);
        if (*ob == NULL) return -1;
        memcpy(*ob, TINY_MP4, TINY_MP4_len);
        *ol = TINY_MP4_len;
        *oct = strdup("video/mp4");
    } else {
        *ob = strdup("<html>404</html>");
        *ol = 16;
        *oct = strdup("text/html");
    }
    *st = 200;
    return 0;
}

static void test_video_loads_metadata_and_plays(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body><script>var log=[];"
        "var v=document.createElement('video'); v.muted=true; v.autoplay=true; document.body.appendChild(v);"
        "['loadstart','durationchange','loadedmetadata','loadeddata','canplay','canplaythrough','play','playing','pause','ended','error']"
        ".forEach(function(t){ v.addEventListener(t,function(){ log.push(t); }); });"
        "v.addEventListener('loadedmetadata',function(){ document.title=[v.duration,v.videoWidth,v.videoHeight,v.readyState].join(','); });"
        "v.src='https://cdn.test/clip.mp4';"
        "var b=document.createElement('video'); b.addEventListener('error',function(){ document.body.setAttribute('data-err',String(b.error&&b.error.code)); });"
        "b.src='https://cdn.test/page.html';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, media_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    settle_title(t, "2,64,48,1");   /* readyState is HAVE_METADATA at loadedmetadata */
    expect_eval(t, "document.body.getAttribute('data-err')", "4");
    /* autoplay runs on the page's timers to the end of the 2 s clip */
    for (int i = 0; i < 40; ++i) {
        tab_page q;
        assert_int_equal(tab_tick(t, 250, &q), TAB_OK);
        tab_page_free(&q);
    }
    expect_eval(t, "log.join(' ')+'|'+v.ended+'|'+v.paused+'|'+v.currentTime",
                "loadstart durationchange loadedmetadata loadeddata canplay canplaythrough play playing pause ended|true|true|2");
    tab_close(t);
}

/* One worker serves many loads. Native class ids are per JS runtime: an untrusted page registers
 * the canvas classes, a later trusted page registers WebAssembly's; both must keep their own
 * class (a shared number gave a wasm Module the canvas image finalizer: worker crash). */
static void test_native_classes_survive_mixed_loads(void **state) {
    (void)state;
    static const char U[] =
        "<html><head><title>t</title></head><body><script>"
        "var c=document.createElement('canvas'); var x=c.getContext('2d'); x.fillRect(0,0,4,4);"
        "document.title='u'+(x instanceof CanvasRenderingContext2D);</script></body></html>";
    static const char T[] =
        "<html><head><title>t</title></head><body><script>"
        "var m=new WebAssembly.Module(new Uint8Array([0,97,115,109,1,0,0,0]));"
        "var i=new WebAssembly.Instance(m,{});"
        "var c=document.createElement('canvas'); c.width=4; c.height=4; var x=c.getContext('2d');"
        "x.fillStyle='#0f0'; x.fillRect(0,0,4,4); var d=x.getImageData(1,1,1,1).data;"
        "var v=document.createElement('video');"
        "document.title='t'+d[1]+(m instanceof WebAssembly.Module)+(i instanceof WebAssembly.Instance);</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    for (int round = 0; round < 3; ++round) {
        tab_set_net_allowed(t, 0);
        assert_int_equal(tab_load_full(t, U, sizeof U - 1, "https://u.test/", 1, 0, 0, &p), TAB_OK);
        assert_string_equal(p.title, "utrue");
        tab_page_free(&p);
        tab_set_net_allowed(t, 1);
        assert_int_equal(tab_load_full(t, T, sizeof T - 1, "https://t.test/", 1, 0, 0, &p), TAB_OK);
        assert_string_equal(p.title, "t255truetrue");
        tab_page_free(&p);
    }
    tab_close(t);
}

/* A <video> script made but never inserted is not rendered (a media element outside the document
 * has no box): drawing it into a canvas used to leave a phantom player row under the page. An
 * inserted one still is. */
static void test_detached_video_has_no_row(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><p>x</p><script>"
        "var v=document.createElement('video'); v.src='https://cdn.test/clip.mp4';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, media_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    for (size_t i = 0; i < pv_count(p.view); ++i) assert_int_not_equal(pv_at(p.view, i)->kind, PV_VIDEO);
    tab_page_free(&p);
    tab_eval_result er;
    assert_int_equal(tab_eval(t, "document.body.appendChild(v); 1", 30, &er), TAB_OK);
    tab_eval_result_free(&er);
    assert_int_equal(tab_tick(t, 16, &p), TAB_OK);
    int seen = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) seen |= pv_at(p.view, i)->kind == PV_VIDEO;
    assert_true(seen);
    tab_page_free(&p);
    tab_close(t);
}

/* requestAnimationFrame runs once per frame (HTML 8.10: the rendering update, ~16 ms), never as a
 * 0 ms timer: a page looping on rAF made the window tick at once with ~0 ms elapsed, so the virtual
 * clock never advanced and a setInterval(250) beside it never fired (a playing <video> froze). */
static void test_raf_is_frame_paced(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><script>var n=0, f=0;"
        "setInterval(function(){ n++; },250);"
        "function loop(){ f++; requestAnimationFrame(loop); } requestAnimationFrame(loop);"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.next_timer_ms, 16);
    tab_page_free(&p);
    for (int i = 0; i < 64; ++i) {            /* one second of frames */
        assert_int_equal(tab_tick(t, 16, &p), TAB_OK);
        assert_true(p.next_timer_ms > 0);
        tab_page_free(&p);
    }
    expect_eval(t, "(n>=4&&n<=5)+'|'+(f>=60&&f<=66)", "true|true");
    tab_close(t);
}

/* The rAF callback receives the frame's DOMHighResTimeStamp (HTML 8.10), on the same clock as
 * performance.now(): a stamp that is always 0 told a bot detector the frames were fake. */
static void test_raf_timestamp_is_frame_time(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>t</title></head><body><script>var ts=[], pn=[];"
        "function loop(x){ ts.push(x); pn.push(performance.now()); if(ts.length<5) requestAnimationFrame(loop); }"
        "requestAnimationFrame(loop);"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);                /* trusted page: the 1 ms clock */
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 8; ++i) {
        struct timespec fr = { 0, 20 * 1000 * 1000 };
        nanosleep(&fr, NULL);                 /* real frames take real time */
        assert_int_equal(tab_tick(t, 16, &p), TAB_OK);
        tab_page_free(&p);
    }
    /* Positive, rising, never ahead of the clock the callback reads. */
    expect_eval(t, "ts.length>=4 && ts.every(function(x,i){ return typeof x==='number' && x>0 && x<=pn[i]"
                   " && (i===0||x>ts[i-1]); })", "true");
    expect_eval(t, "var q=null; requestIdleCallback(function(d){ q=d.timeRemaining(); }); 0", "0");
    assert_int_equal(tab_tick(t, 16, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "q>0 && q<=50", "true");
    tab_close(t);
}

/* drawImage(video) paints the frame at currentTime (spec/media_frames.md). The decoder is a fake
 * here (the real one is tests/test_media_frames.c): red until 1 s, blue after. */
static int fake_media(const uint8_t *b, size_t n, mf_set *out) {
    mf_init(out);
    if (b == NULL || n != TINY_MP4_len) return -1;
    for (int i = 0; i < 2; ++i) {
        uint8_t *px = (uint8_t *)malloc(8 * 6 * 4);
        if (px == NULL) return -1;
        for (int k = 0; k < 8 * 6; ++k) {
            uint32_t c = i == 0 ? 0xFFFF0000u : 0xFF0000FFu;
            memcpy(px + k * 4, &c, 4);
        }
        if (mf_push(out, (int64_t)i * 1000000, 8, 6, px) != 0) { free(px); return -1; }
    }
    return 0;
}

/* A plain <video src=clip.mp4> plays through the page's media engine (spec/mp4_remux.md): the worker
 * hands it init and media segments, the end of the stream and the play order. */
typedef struct engine_log { char ops[256]; int64_t from, to; int playing, refuse; } engine_log;

static void fake_engine(void *ctx, const mw_req *q, mw_rep *rep) {
    static const char L[] = "?OCADIMRPUSEL.WHF";
    engine_log *e = (engine_log *)ctx;
    size_t n = strlen(e->ops);
    memset(rep, 0, sizeof *rep);
    if (q->op != MW_STATUS && q->op != MW_LEVEL && n + 2 < sizeof e->ops && (n == 0 || e->ops[n - 1] != L[q->op])) {
        e->ops[n] = L[q->op];
        e->ops[n + 1] = '\0';
    }
    if (e->refuse && q->op == MW_ADD_SB) { rep->status = -1; return; }
    if (q->op == MW_MEDIA) { if (e->to == 0) e->from = q->a; if (q->b > e->to) e->to = q->b; }
    if (q->op == MW_FILE) e->to = q->a;
    if (q->op == MW_PLAY) e->playing = 1;
    if (q->op == MW_PAUSE) e->playing = 0;
    rep->flags = e->playing ? MW_F_PLAYING : 0;
    if (e->to > 0) { rep->n = 1; rep->r[0].start_us = e->from; rep->r[0].end_us = e->to; }
}

static int wav_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                     int *st, char **out, size_t *out_len, char **oct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)body_len;
    enum { N = 44 + 16000 };                                    /* one second, 8 kHz mono S16 */
    static const uint8_t H[44] = "RIFF\xa4\x3e\0\0WAVEfmt \x10\0\0\0\x01\0\x01\0\x40\x1f\0\0\x80\x3e\0\0\x02\0\x10\0data\x80\x3e\0";
    uint8_t *w = (uint8_t *)calloc(1, N);
    if (w == NULL) return -1;
    memcpy(w, H, sizeof H);
    *out = (char *)w;
    *out_len = N;
    *st = 200;
    *oct = strdup("audio/wav");
    return 0;
}

/* Any other container goes to the engine whole, to the track that needs it (spec/mse.md). */
static void test_audio_file_goes_whole_to_the_engine(void **state) {
    (void)state;
    static const char H[] = "<html><head><title>T</title></head><body><audio id=v muted autoplay src='https://cdn.test/a.wav'></audio></body></html>";
    engine_log e = { 0 };
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, wav_fetch, NULL);
    tab_set_mse(t, fake_engine, &e, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 6; ++i) { assert_int_equal(tab_tick(t, 100, &p), TAB_OK); tab_page_free(&p); }
    assert_string_equal(e.ops, "OPAFE");
    assert_int_equal(e.to, 1000000);
    expect_eval(t, "[v.readyState,v.paused,v.duration,v.buffered.end(0)].join()", "4,false,1,1");
    tab_close(t);
}

static void engine_case(const char *attrs, int refuse, const char *ops, const char *state_js) {
    char h[512];
    int hn = snprintf(h, sizeof h, "<html><head><title>T</title></head><body>"
                      "<video id=v %s src='https://cdn.test/clip.mp4'></video></body></html>", attrs);
    assert_true(hn > 0 && (size_t)hn < sizeof h);
    engine_log e = { .refuse = refuse };
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, media_fetch, NULL);
    tab_set_mse(t, fake_engine, &e, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, h, (size_t)hn, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 6; ++i) {
        assert_int_equal(tab_tick(t, 100, &p), TAB_OK);
        tab_page_free(&p);
    }
    assert_string_equal(e.ops, ops);
    expect_eval(t, "[v.readyState,v.paused,v.duration,v.videoWidth].join()", state_js);
    expect_eval(t, "String(v.buffered)+(v.buffered instanceof TimeRanges)+v.played.length", "[object TimeRanges]true0");
    if (ops[0] != '\0' && !refuse) { assert_int_equal(e.from, 0); assert_int_equal(e.to, 2000000); }
    tab_close(t);
}

/* Web Audio (spec/web_audio.md): silent until the user acts, then PCM, then the player is let go. */
typedef struct pcm_log { int pcm, hush, loud; size_t frames; int64_t rate; } pcm_log;

static void pcm_engine(void *ctx, const mw_req *q, mw_rep *rep) {
    pcm_log *l = (pcm_log *)ctx;
    memset(rep, 0, sizeof *rep);
    if (q->op == MW_HUSH) l->hush++;
    if (q->op != MW_PCM) return;
    l->pcm++;
    l->rate = q->a;
    l->frames += q->len / 4;
    for (uint32_t i = 0; i + 1 < q->len; i += 2) l->loud |= q->bytes[i] | q->bytes[i + 1];
}

static int fake_pcm(const uint8_t *bytes, size_t len, struct mpc_set *out) {
    static const int16_t two[4] = { 16384, -16384, 0, 8192 };
    return len == 3 && bytes[0] == 7 ? mpc_push(out, 44100, 2, (const uint8_t *)two, sizeof two) : -1;
}

static void test_web_audio_waits_for_the_user_and_sounds(void **state) {
    (void)state;
    static const char H[] = "<html><head><title>T</title></head><body><button id=b>x</button><script>"
        "var a=new AudioContext(), o=a.createOscillator(), got=[]; o.connect(a.destination); o.start(); o.stop(0.05);"
        "o.onended=function(){ got.push('ended'); }; a.resume().then(function(){ got.push('resumed'); });"
        "a.decodeAudioData(new Uint8Array([7,7,7]).buffer).then(function(b){ got.push([b.numberOfChannels,b.length,b.getChannelData(0)[0],b.getChannelData(1)[1]].join('/')); });"
        "a.decodeAudioData(new ArrayBuffer(9)).catch(function(e){ got.push(e.name); });"
        "</script></body></html>";
    pcm_log l = { 0 };
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_mse(t, pcm_engine, &l, NULL);
    tab_set_media_decoder(t, NULL, fake_pcm);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 4; ++i) { assert_int_equal(tab_tick(t, 50, &p), TAB_OK); tab_page_free(&p); }
    expect_eval(t, "a.state+got.join()", "suspended2/2/0.5/0.25,EncodingError");
    assert_int_equal(l.pcm, 0);
    expect_eval(t, "document.body.dispatchEvent(new MouseEvent('click',{bubbles:true})); a.state", "suspended");
    tab_eval_result er;
    static const char ID[] = "document.getElementById('b')._h";
    assert_int_equal(tab_eval(t, ID, sizeof ID - 1, &er), TAB_OK);
    dom_node_id b = (dom_node_id)strtoul(er.value, NULL, 10);
    tab_eval_result_free(&er);
    assert_int_equal(tab_click(t, b, &p), TAB_OK);
    tab_page_free(&p);
    for (int i = 0; i < 40; ++i) { assert_int_equal(tab_tick(t, 100, &p), TAB_OK); tab_page_free(&p); usleep(5000); }
    expect_eval(t, "a.state+got.slice(2).join()", "runningresumed,ended");
    assert_true(l.pcm > 0 && l.loud != 0 && l.rate == 44100 && l.frames >= 2205);
    expect_eval(t, "a.close(); a.state", "closed");
    assert_int_equal(l.hush, 1);
    tab_close(t);

    /* A page that is not trusted has none of it. */
    assert_int_equal(tab_open(&t), TAB_OK);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "typeof AudioContext+typeof OfflineAudioContext+typeof __waN", "undefinedundefinedundefined");
    tab_close(t);
}

static void test_video_file_plays_through_engine(void **state) {
    (void)state;
    engine_case("autoplay muted", 0, "OPAIME", "4,false,2,64");
    engine_case("preload=metadata muted", 0, "OAIME", "4,true,2,64");
    engine_case("preload=none", 0, "", "0,true,NaN,0");
    engine_case("autoplay muted", 1, "OPAC", "4,false,2,64");       /* refused: events and clock only */
}

static int inline_fetch(void *ctx, const char *method, const char *url, const char *body, size_t body_len,
                        int *st, char **ob, size_t *ol, char **oct) {
    (void)ctx; (void)method; (void)url; (void)body; (void)body_len;
    *ob = strdup("var ran=1;");
    *ol = 10;
    *oct = strdup("text/javascript");
    *st = 200;
    return 0;
}

/* on<type>="..." attributes run on a trusted page whose policy admits them (spec/csp.md, spec/js_dom.md). */
static const char INLINE_PAGE[] =
    "<html><head>%s<title>T</title><script>var log=[]; var name='win'; function go(x){ log.push(x); }</script>"
    "<script src='https://cdn.test/mod.js' onload='go(\"script\")'></script></head>"
    "<body onload='go(\"load\"+(this===window))'>"
    "<form id=f name=ff><input id=i name=q value=5 onclick='go(value+\":\"+q.id+\":\"+characterSet.length+\":\"+event.type+(this===i)); return false'></form>"
    "<b id=bad onclick='}); go(\"escaped\"); ({'>x</b><p id=p onclick='go(1)'>y</p>"
    "</body></html>";

static tab *inline_tab(const char *head, int on) {
    char h[2048];
    int n = snprintf(h, sizeof h, INLINE_PAGE, head);
    assert_true(n > 0 && (size_t)n < sizeof h);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, inline_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_set_inline_handlers(t, on);
    tab_page p;
    assert_int_equal(tab_load_full(t, h, (size_t)n, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    return t;
}

static void test_inline_handlers(void **state) {
    (void)state;
    tab *t = inline_tab("", 1);
    expect_eval(t, "log.join()", "script,loadtrue");
    expect_eval(t, "[typeof f.q,typeof f.elements.q,i.form===f,f.q===i].join()", "object,object,true,true");
    expect_eval(t, "log=[]; var e=new MouseEvent('click',{bubbles:true,cancelable:true}); i.dispatchEvent(e); log.join()+e.defaultPrevented",
                "5:i:5:clicktruetrue");                                   /* element, form, document, then the page */
    expect_eval(t, "log=[]; bad.click(); String(bad.onclick)+log.length", "null0");
    expect_eval(t, "log=[]; p.addEventListener('click',function(){ go(2); }); p.click(); p.setAttribute('onclick','go(3)'); p.click();"
                   "p.onclick=null; p.click(); p.removeAttribute('onclick'); p.click(); log.join()", "1,2,3,2,2,2");
    expect_eval(t, "typeof i.onclick+i.onclick.name+/go\\(value/.test(i.onclick)", "functiononclicktrue");
    expect_eval(t, "log=[]; f.onclick=function(){ return false; }; var e=new MouseEvent('click',{bubbles:true,cancelable:true}); p.dispatchEvent(e);"
                   "var e2=new MouseEvent('click',{bubbles:true,cancelable:true}); f.dispatchEvent(e2); ''+e.defaultPrevented+e2.defaultPrevented", "falsetrue");
    tab_close(t);
    /* refused by the response, or by the document's own <meta> */
    t = inline_tab("", 0);
    expect_eval(t, "p.click(); p.setAttribute('onclick','go(3)'); p.click(); log.join()", "");
    tab_close(t);
    t = inline_tab("<meta http-equiv='Content-Security-Policy' content=\"script-src 'self' 'nonce-a'\">", 1);
    expect_eval(t, "p.click(); typeof log+p.hasAttribute('onclick')", "undefinedfalse");   /* nor do its scripts: they have no nonce */
    tab_close(t);
}

/* document.<name>, form.<field> and a window name (HTML 3.1.7, 4.10.3, 7.2.2.3); the platform's members win. */
static void test_named_access(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body>"
        "<form name=login action='/go'><input name=user value=ann><input id=pw value=x><input name=action value=evil>"
        "<input type=radio name=r value=1><input type=radio name=r value=2 checked></form><img name=pic src='data:,'>"
        "<script>document.title=[document.login.user.value,document.login.pw.id,typeof document.login.submit,"
        "document.login.r.length,document.login.r.value,document.pic.tagName,login.user.name,'user' in document.login,"
        "document.login.nada,document.login.action].join();</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    assert_string_equal(p.title, "ann,pw,function,2,2,IMG,user,true,,https://a.test/go");
    tab_page_free(&p);
    expect_eval(t, "var i=document.createElement('input'); i.name='late'; document.login.appendChild(i); [document.login.late===i,typeof late,"
                   "Object.getPrototypeOf(document)===HTMLDocument.prototype,Object.prototype.toString.call(document.login),"
                   "document.login===document.forms[0],document.login.name='z',typeof document.login,typeof document.z].join()",
                "true,undefined,true,[object HTMLFormElement],true,z,undefined,object");
    expect_eval(t, "document.foo=3; document.z.bar=4; ''+document.foo+document.z.bar+Object.keys(document.z).join()", "34bar");
    tab_close(t);
}

static void test_video_frames_draw_into_canvas(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>T</title></head><body><script>"
        "var v=document.createElement('video'), c=document.createElement('canvas'); c.width=8; c.height=6;"
        "var x=c.getContext('2d');"
        "function px(){ x.clearRect(0,0,8,6); x.drawImage(v,0,0,8,6); var d=x.getImageData(4,3,1,1).data; return d[0]+','+d[2]+','+d[3]; }"
        "v.addEventListener('loadeddata',function(){ document.title='at0='+px(); });"
        "v.src='https://cdn.test/clip.mp4';"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, media_fetch, NULL);
    tab_set_media_decoder(t, fake_media, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    settle_title(t, "at0=255,0,255");
    expect_eval(t, "v.currentTime=1.5; px()", "0,255,255");
    expect_eval(t, "v.currentTime=0.2; px()", "255,0,255");
    tab_close(t);
    /* without a decoder in the parent (or on an untrusted host) nothing is drawn, as before */
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, media_fetch, NULL);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    settle_title(t, "at0=0,0,0");
    tab_close(t);
}

/* Decoding an image does not change the page: a tick in flight is waited for and KEPT, so the
 * caller still collects it (its posts, opens, console). Discarding it lost a frame's
 * postMessage whenever the painter decoded the frame's images (hCaptcha "challenge-ready"). */
static void test_image_decode_keeps_the_job_in_flight(void **state) {
    (void)state;
    tab *t = slow_tab();
    assert_int_equal(tab_tick_async(t, 100), TAB_OK);
    tab_image img;
    assert_int_equal(tab_decode_image(t, BLUE_PNG, sizeof BLUE_PNG, &img), TAB_OK);
    assert_int_equal(img.width, 3);
    tab_image_free(&img);
    tab_page p;
    tab_status st = TAB_ERR_IO;
    int was_tick = 0;
    assert_int_equal(tab_async_finish(t, &p, &st, &was_tick), TAB_OK);
    assert_int_equal(st, TAB_OK);
    assert_int_equal(was_tick, 1);
    assert_non_null(view_find_text(p.view, "ok=3"));
    tab_page_free(&p);
    tab_close(t);
}

/* A bare specifier resolves through the page's import map (spec/import_map.md). */
static void test_import_map_resolves_bare_specifier(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><script type=\"importmap\">"
        "{\"imports\":{\"dep\":\"./app/dep.js\"}}</script></head>"
        "<body><p id=\"o\">none</p>"
        "<script type=\"module\" src=\"/app/mapped.js\"></script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_module_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/index.html",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "mapped module-ok"));
    tab_page_free(&p);
    tab_close(t);
}

/* data: scripts run locally, without network, for any JS page (spec/data_url.md 2b);
 * a non-JavaScript data: type is refused. */
static void test_data_url_classic_script_runs_without_network(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=\"o\">none</p>"
        "<script src=\"data:text/html,document.getElementById('o').textContent%3D'html'\"></script>"
        "<script src=\"data:text/javascript,document.getElementById('o').textContent%3D'data-ok'\"></script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/index.html",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "data-ok"));
    tab_page_free(&p);
    tab_close(t);
}

/* A data: module longer than a URL buffer runs whole (reddit ships one > 8 KiB): its
 * body comes from the attribute, never from a size-capped copy of its URL. */
static void test_long_data_module_runs_whole(void **state) {
    (void)state;
    static const char PRE[] =
        "<html><body><p id=\"d\">none</p><script type=\"module\" src=\"data:text/javascript,/*";
    static const char POST[] = "*/document.getElementById('d').textContent='big-module';\"></script></body></html>";
    size_t pad = URL_MAX_LEN + 1024;
    size_t n = sizeof PRE - 1 + pad + sizeof POST - 1;
    char *h = (char *)malloc(n + 1);
    assert_non_null(h);
    memcpy(h, PRE, sizeof PRE - 1);
    memset(h + sizeof PRE - 1, 'a', pad);
    memcpy(h + sizeof PRE - 1 + pad, POST, sizeof POST);
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 0);
    tab_page p;
    assert_int_equal(tab_load_full(t, h, n, "https://site.test/index.html", 1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "big-module"));
    tab_page_free(&p);
    tab_close(t);
    free(h);
}

/* A data: module, and a module src that is a plain relative URL ("main.mjs" is a
 * URL here, not a bare specifier -- even with an import map on the page). */
static void test_module_src_is_a_url_and_data_modules_run(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><script type=\"importmap\">{\"imports\":{}}</script></head>"
        "<body><p id=\"o\">none</p><p id=\"d\">none</p>"
        "<script type=\"module\" src=\"main.mjs\"></script>"
        "<script type=\"module\" src=\"data:text/javascript;base64,"
        "ZG9jdW1lbnQuZ2V0RWxlbWVudEJ5SWQoJ2QnKS50ZXh0Q29udGVudD0nZGF0YS1tb2R1bGUnOw==\"></script>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_module_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/index.html",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "relative-src-ok"));
    assert_non_null(view_find_text(p.view, "data-module"));
    tab_page_free(&p);
    tab_close(t);
}

/* A data: module that imports an ABSOLUTE https URL (reddit's inline modules do): the
 * importer's base is not a URL the resolver can join against, but an absolute specifier needs
 * no base -- it must load, not throw "Failed to resolve module specifier". */
static void test_data_module_imports_absolute_https(void **state) {
    (void)state;
    /* import { word } from 'https://site.test/app/abs.js';
     * document.getElementById('o').textContent = word; */
    static const char H[] =
        "<html><body><p id=\"o\">none</p>"
        "<script type=\"module\" src=\"data:text/javascript,"
        "import%20%7B%20word%20%7D%20from%20'https%3A%2F%2Fsite.test%2Fapp%2Fabs.js'%3B"
        "document.getElementById('o').textContent%3Dword%3B\"></script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_module_fetch, NULL);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/index.html",
                                   1, 0, 0, &p), TAB_OK);
    assert_non_null(view_find_text(p.view, "abs-import-ok"));
    tab_page_free(&p);
    tab_close(t);
}

static void test_external_css_survives_click_rederive(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_fetcher(t, stub_css_fetch, NULL);
    tab_set_css_allowed(t, 1);
    g_css_fetch_calls = 0;
    static const char H[] = CSS_PAGE("https://cdn.test/center.css");
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 0, 0, 0, &p), TAB_OK);
    const pv_run *r = view_find_text(p.view, "styled");
    assert_non_null(r);
    dom_node_id nid = r->node_id;
    tab_page_free(&p);

    tab_page c;
    assert_int_equal(tab_click(t, nid, &c), TAB_OK);
    const pv_run *rc = view_find_text(c.view, "styled");
    assert_non_null(rc);
    assert_int_equal(rc->text_align, CSS_ALIGN_CENTER); /* no re-fetch needed */
    assert_int_equal(g_css_fetch_calls, 1);             /* still just the load's fetch */
    tab_page_free(&c);
    tab_close(t);
}

/* Pure parent-side subresource gate (Zero Trust: the parent decides from ITS flags,
 * never the worker's): net grants any well-formed method, css-only grants exactly
 * "GET", nothing granted (or a malformed method) is refused. */
static void test_subreq_permitted_pure(void **state) {
    (void)state;
    assert_true(tab_subreq_permitted(1, 0, "GET"));
    assert_true(tab_subreq_permitted(1, 0, "POST"));
    assert_true(tab_subreq_permitted(1, 1, "POST"));
    assert_true(tab_subreq_permitted(0, 1, "GET"));
    assert_false(tab_subreq_permitted(0, 1, "POST"));
    assert_false(tab_subreq_permitted(0, 1, "get"));  /* exact token only: fail closed */
    assert_false(tab_subreq_permitted(0, 1, "GET "));
    assert_false(tab_subreq_permitted(0, 0, "GET"));
    assert_false(tab_subreq_permitted(0, 0, "POST"));
    assert_false(tab_subreq_permitted(1, 1, NULL));   /* malformed: always refused */
    assert_false(tab_subreq_permitted(1, 1, ""));
    assert_false(tab_subreq_permitted(0, 1, NULL));
}

/* --- Date/timezone: normalized to UTC inside the worker (anti-fp + no openat) --- */

/* Page JS calling Date.getTimezoneOffset() must (a) not kill the worker -- with TZ
 * unset, glibc's lazy localtime_r openat()s /etc/localtime, which seccomp rightly
 * kills -- and (b) always see UTC (offset 0): the host timezone is a fingerprinting
 * vector no page may read (Zero Knowledge). Google's real JS hit exactly this. */
static void test_js_date_timezone_is_utc_and_survives(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    static const char H[] =
        "<!DOCTYPE html><html><head><title>x</title></head><body>"
        "<script>document.title = 'tz:' + new Date(0).getTimezoneOffset()"
        " + ':' + new Date(1e12).getTimezoneOffset();</script>"
        "</body></html>";
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://site.test/", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.title);
    assert_string_equal(p.title, "tz:0:0");    /* UTC, and the worker lived to say so */
    tab_page_free(&p);
    assert_int_not_equal(tab_alive(t), 0);
    tab_close(t);
}

/* --- eval: a JS exception is TAB_OK with is_exception set, not a worker error --- */

static void test_eval_exception(void **state) {
    fixture *f = (fixture *)*state;
    tab_eval_result r;
    assert_int_equal(tab_eval(f->t, "throw new Error('boom')", 23, &r), TAB_OK);
    assert_int_not_equal(r.is_exception, 0);
    assert_non_null(r.value);
    assert_non_null(strstr(r.value, "boom"));
    tab_eval_result_free(&r);
}

/* --- eval: state persists across calls within the same worker --- */

static void test_eval_persistent_state(void **state) {
    fixture *f = (fixture *)*state;
    expect_eval(f->t, "globalThis.counter = 41", "41");
    expect_eval(f->t, "++globalThis.counter", "42");
    expect_eval(f->t, "globalThis.counter", "42");
}

/* --- a second load replaces the page; eval sees the new DOM --- */

static void test_reload_replaces_page(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);

    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    tab_page_free(&p);
    expect_eval(t, "__dom.getElementById('main') !== null", "true");

    static const char HTML2[] =
        "<!DOCTYPE html><html><head><title>Second</title></head>"
        "<body><span id=\"other\">x</span></body></html>";
    assert_int_equal(tab_load(t, HTML2, sizeof HTML2 - 1, &p), TAB_OK);
    assert_string_equal(p.title, "Second");
    tab_page_free(&p);
    expect_eval(t, "__dom.getElementById('other') !== null", "true");
    expect_eval(t, "__dom.getElementById('main') === null", "true"); /* old node gone */

    tab_close(t);
}

/* --- eval before any load is a worker error, not a crash --- */

static void test_eval_without_load(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_eval_result r;
    assert_int_equal(tab_eval(t, "1+1", 3, &r), TAB_ERR_SCRIPT);
    assert_true(tab_alive(t));
    tab_close(t);
}

/* --- the parent must survive arbitrary/binary input: isolation in action --- */

static void test_binary_does_not_crash_parent(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    uint8_t junk[1024];
    for (size_t i = 0; i < sizeof junk; ++i) junk[i] = (uint8_t)(i * 37 + 11);
    tab_page p;
    tab_status s = tab_load(t, (const char *)junk, sizeof junk, &p);
    assert_true(s == TAB_OK || s == TAB_ERR_RENDER || s == TAB_ERR_DEAD);
    tab_page_free(&p);
    tab_close(t);
}

/* --- killing the child: the parent survives, reports TAB_ERR_DEAD --- */

static void test_child_death_survived(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    tab_page_free(&p);

    pid_t pid = tab_child_pid(t);
    assert_true(pid > 0);
    assert_int_equal(kill(pid, SIGKILL), 0);

    /* Give the kernel a moment to deliver the signal and reap-on-read. */
    struct timespec ts = { 0, 50 * 1000 * 1000 };
    nanosleep(&ts, NULL);

    tab_eval_result r;
    tab_status s = tab_eval(t, "1+1", 3, &r);
    assert_int_equal(s, TAB_ERR_DEAD); /* parent did not die with the child */
    tab_eval_result_free(&r);
    assert_false(tab_alive(t));
    tab_close(t);
}

/* --- releasers are NULL-safe and idempotent --- */

static void test_free_null_and_double(void **state) {
    (void)state;
    tab_close(NULL);
    tab_page_free(NULL);
    tab_eval_result_free(NULL);

    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, HTML, sizeof HTML - 1, &p), TAB_OK);
    tab_page_free(&p);
    tab_page_free(&p); /* idempotent */

    tab_eval_result r;
    assert_int_equal(tab_eval(t, "1+1", 3, &r), TAB_OK);
    tab_eval_result_free(&r);
    tab_eval_result_free(&r); /* idempotent */
    tab_close(t);
}

/* --- image decode runs inside the confined worker --- */

/* The same 2x2 RGBA PNG used by test_image_decode (see that file for the pixel
 * map). Decoding it here proves libpng works under the worker's seccomp allowlist. */
static const uint8_t PNG_2x2[] = {
    0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d,
    0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02,
    0x08, 0x06, 0x00, 0x00, 0x00, 0x72, 0xb6, 0x0d, 0x24, 0x00, 0x00, 0x00,
    0x13, 0x49, 0x44, 0x41, 0x54, 0x78, 0xda, 0x63, 0xf8, 0xcf, 0xc0, 0xf0,
    0x1f, 0x0c, 0x81, 0x34, 0x08, 0x34, 0x00, 0x00, 0x49, 0x49, 0x09, 0x78,
    0x9c, 0x51, 0x17, 0x92, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4e, 0x44,
    0xae, 0x42, 0x60, 0x82
};

static void test_decode_image_in_sandbox(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);

    tab_image img;
    assert_int_equal(tab_decode_image(t, PNG_2x2, sizeof PNG_2x2, &img), TAB_OK);
    assert_non_null(img.data);
    assert_int_equal(img.width, 2);
    assert_int_equal(img.height, 2);
    assert_int_equal(img.stride, 2u * 4u);
    assert_int_equal(img.data_len, 2u * 4u * 2u);
    /* (0,0) is premultiplied ARGB32 red opaque: B,G,R,A = 0,0,255,255. */
    assert_int_equal(img.data[0], 0x00);
    assert_int_equal(img.data[1], 0x00);
    assert_int_equal(img.data[2], 0xff);
    assert_int_equal(img.data[3], 0xff);
    tab_image_free(&img);
    tab_image_free(&img); /* idempotent */
    tab_close(t);
}

static void test_decode_image_rejects_junk(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);

    const uint8_t junk[32] = {0};
    tab_image img;
    /* Transport succeeds; the worker simply could not decode -> data == NULL. */
    assert_int_equal(tab_decode_image(t, junk, sizeof junk, &img), TAB_OK);
    assert_null(img.data);
    assert_int_equal(img.width, 0);
    tab_image_free(&img);
    tab_close(t);
}

static void test_decode_image_null_args(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_image img;
    assert_int_equal(tab_decode_image(t, NULL, 4, &img), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_decode_image(NULL, PNG_2x2, sizeof PNG_2x2, &img), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_decode_image(t, PNG_2x2, sizeof PNG_2x2, NULL), TAB_ERR_NULL_ARG);
    tab_image_free(NULL);
    tab_close(t);
}

/* A real 1x1 PNG, base64-encoded as a data: URI (same bytes as test_data_url's
 * end-to-end fixture). */
static const char PNG_DATA_URL[] =
    "data:image/png;base64,"
    "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAIAAACQd1PeAAAADElEQVR4nGP4z8AAAAMBAQDJ/pLv"
    "AAAAAElFTkSuQmCC";

static void test_decode_image_data_url_in_sandbox(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);

    tab_image img;
    assert_int_equal(tab_decode_image_data_url(t, PNG_DATA_URL, &img), TAB_OK);
    assert_non_null(img.data);
    assert_int_equal(img.width, 1);
    assert_int_equal(img.height, 1);
    tab_image_free(&img);
    tab_close(t);
}

/* Malformed/unsupported data: URIs and garbage-but-valid-base64 payloads behave
 * like an undecodable image (TAB_OK, data == NULL), never a transport error --
 * exactly tab_decode_image's existing contract for junk bytes. */
static void test_decode_image_data_url_rejects_malformed(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);

    tab_image img;
    assert_int_equal(tab_decode_image_data_url(t, "https://example.com/a.png", &img), TAB_OK);
    assert_null(img.data);
    tab_image_free(&img);

    assert_int_equal(
        tab_decode_image_data_url(t, "data:image/svg+xml,<svg/>", &img), TAB_OK);
    assert_null(img.data);
    tab_image_free(&img);

    /* Valid base64, but the decoded bytes are not a real image: the worker's
     * format decode rejects them, same as test_decode_image_rejects_junk. */
    assert_int_equal(
        tab_decode_image_data_url(t, "data:image/png;base64,QUFBQQ==", &img), TAB_OK);
    assert_null(img.data);
    tab_image_free(&img);

    tab_close(t);
}

/* SVG served as an image is rasterized INSIDE the confined worker (seccomp +
 * Landlock + namespaces): Cairo on an in-memory surface must not trip the filter
 * (spec/svg_raster.md). Both the raw-bytes path and a percent-encoded data: URI. */
static void test_decode_svg_image_in_sandbox(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    static const char SVG[] = "<?xml version=\"1.0\"?><svg xmlns=\"http://www.w3.org/2000/svg\" "
                              "width=\"8\" height=\"4\"><rect width=\"8\" height=\"4\" fill=\"#00ff00\"/>"
                              "<text x=\"1\" y=\"3\">x</text></svg>";
    tab_image img;
    assert_int_equal(tab_decode_image(t, (const uint8_t *)SVG, sizeof SVG - 1, &img), TAB_OK);
    assert_non_null(img.data);
    /* A small SVG comes back oversampled: 8x4 CSS px at density 4 (spec/svg_raster.md). */
    assert_int_equal(img.scale, 4);
    assert_int_equal(img.width, 32);
    assert_int_equal(img.height, 16);
    assert_int_equal(img.data[1], 0xff);     /* B,G,R,A: green */
    assert_int_equal(img.data[3], 0xff);
    tab_image_free(&img);
    assert_int_equal(tab_alive(t), 1);

    assert_int_equal(tab_decode_image_data_url(t,
        "data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='6' height='6'%3E"
        "%3Ccircle cx='3' cy='3' r='3' fill='red'/%3E%3C/svg%3E", &img), TAB_OK);
    assert_non_null(img.data);
    assert_int_equal(img.width / img.scale, 6);
    tab_image_free(&img);
    tab_close(t);
}

static void test_decode_image_data_url_null_args(void **state) {
    (void)state;
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_image img;
    assert_int_equal(tab_decode_image_data_url(t, NULL, &img), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_decode_image_data_url(NULL, PNG_DATA_URL, &img), TAB_ERR_NULL_ARG);
    assert_int_equal(tab_decode_image_data_url(t, PNG_DATA_URL, NULL), TAB_ERR_NULL_ARG);
    tab_close(t);
}

/* --- pure: worker-handoff argument validation (the exec security surface) --- */

static void test_worker_args_valid(void **state) {
    (void)state;
    const char *argv[] = { "freedom", "--tab-worker", "3", "4", NULL };
    int rfd = -1, wfd = -1;
    assert_true(tab_parse_worker_args(4, argv, &rfd, &wfd));
    assert_int_equal(rfd, 3);
    assert_int_equal(wfd, 4);
}

static void test_worker_args_not_worker(void **state) {
    (void)state;
    const char *argv[] = { "freedom", "https://example.com", NULL };
    int rfd = -1, wfd = -1;
    assert_false(tab_parse_worker_args(2, argv, &rfd, &wfd));
}

static void test_worker_args_malformed(void **state) {
    (void)state;
    int rfd = 0, wfd = 0;
    const char *missing[]  = { "freedom", "--tab-worker", "3", NULL };            /* too few */
    const char *nonnum[]   = { "freedom", "--tab-worker", "3", "x4", NULL };      /* not a number */
    const char *negative[] = { "freedom", "--tab-worker", "-3", "4", NULL };      /* leading '-' */
    const char *huge[]     = { "freedom", "--tab-worker", "3", "99999999", NULL };/* absurd fd */
    const char *empty[]    = { "freedom", "--tab-worker", "", "4", NULL };        /* empty token */
    assert_false(tab_parse_worker_args(3, missing, &rfd, &wfd));
    assert_false(tab_parse_worker_args(4, nonnum, &rfd, &wfd));
    assert_false(tab_parse_worker_args(4, negative, &rfd, &wfd));
    assert_false(tab_parse_worker_args(4, huge, &rfd, &wfd));
    assert_false(tab_parse_worker_args(4, empty, &rfd, &wfd));
}

static void test_worker_args_null_safe(void **state) {
    (void)state;
    int rfd = 0, wfd = 0;
    const char *argv[] = { "freedom", "--tab-worker", "3", "4", NULL };
    assert_false(tab_parse_worker_args(4, NULL, &rfd, &wfd));
    assert_false(tab_parse_worker_args(4, argv, NULL, &wfd));
    assert_false(tab_parse_worker_args(4, argv, &rfd, NULL));
    assert_false(tab_parse_worker_args(0, argv, &rfd, &wfd));
}

/* M0.2 codec golden: one load packs a broad spread of run + box fields across BOTH
 * fixed-width run blocks (block A: image/color/text-presentation/container; block B:
 * flex/box-model/input) and the box-def array, with distinctive numeric values. A wire
 * desync in write_view/read_view (a swapped or dropped field) surfaces here as a value
 * read into the wrong slot. Locks the bulk-array refactor: it passes identically before
 * and after, because the wire bytes are unchanged. */
static void test_load_view_codec_full_roundtrip(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><title>C</title></head><body>"
        "<p style=\"color:#112233;background-color:#445566;font-size:150%;"
        "line-height:1.8;text-indent:13px;tab-size:4;opacity:0.5;"
        "margin-left:11px;max-width:222px\">alpha</p>"
        /* A run whose background rides the RUN (no box-registering property, so
         * page_view leaves the colour on the run itself). The <p> above declares
         * opacity, which registers a box -- and a box paints its own background,
         * so its runs carry none. */
        "<p><span style=\"background-color:#778899\">bgrun</span></p>"
        "<img src=\"https://e.example/i.png\" width=\"40\" height=\"20\" alt=\"pic\">"
        "<div style=\"display:grid;grid-template-columns:100px minmax(240px, 1fr)\">"
        "<span style=\"grid-column:span 2\">grid</span></div>"
        "<div style=\"display:flex\"><span style=\"flex:2 0 auto\">flexi</span></div>"
        "<div style=\"border-radius:8px;position:relative;z-index:5;height:77px;"
        "opacity:0.5;mix-blend-mode:multiply;isolation:isolate;"
        "transform:translate(12px,-7px)\">boxy</div>"
        "<div style=\"transform:scale(1.5,0.5)\">scaley</div>"
        "<div style=\"transform:rotate(-30deg)\">rotey</div>"
        "<div style=\"transform:skew(20deg,5deg); transform-origin: top left\">skewy</div>"
        "<div style=\"backdrop-filter: blur(6px)\">glassy</div>"
        "<div style=\"background-image:url(hero.png);background-size:cover;"
        "background-repeat:repeat-x\">bgbox</div>"
        "<div style=\"transition:opacity 1500ms\">anibox</div>"
        "<form method=\"post\"><input type=\"checkbox\" checked=\"checked\"></form>"
        "</body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_non_null(p.view);

    int saw_alpha = 0, saw_pic = 0, saw_grid = 0, saw_flexi = 0, saw_boxy = 0, saw_input = 0;
    int saw_scaley = 0, saw_rotey = 0, saw_bgbox = 0, saw_anibox = 0, saw_skewy = 0,
        saw_glassy = 0, saw_bgrun = 0;
    for (size_t i = 0; i < pv_count(p.view); ++i) {
        const pv_run *r = pv_at(p.view, i);
        if (r->kind == PV_IMAGE) {
            assert_int_equal(r->img_w, 40);
            assert_int_equal(r->img_h, 20);
            saw_pic = 1;
            continue;
        }
        if (r->kind == PV_INPUT) {
            assert_int_equal(r->input_type, PV_IN_CHECKBOX);
            assert_int_equal(r->checked, 1);
            assert_int_equal(r->form_method, PV_METHOD_POST);
            assert_true(r->form_id >= 0);
            saw_input = 1;
            continue;
        }
        if (r->text == NULL) continue;
        if (strcmp(r->text, "bgrun") == 0) {
            assert_int_equal(r->bg_rgb, 0x778899);
            saw_bgrun = 1;
        } else if (strcmp(r->text, "alpha") == 0) {
            assert_int_equal(r->fg_rgb, 0x112233);
            /* The background travels on this run's BOX (opacity registered one);
             * the run carries no band of its own. */
            assert_true(r->block_id >= 0);
            assert_int_equal(pv_box_at(p.view, (size_t)r->block_id)->bg_rgb, 0x445566);
            assert_int_equal(r->font_scale, 150 * CSS_FONT_PCT);
            assert_int_equal(r->line_scale, 180);
            assert_int_equal(r->text_indent, 13);
            assert_int_equal(r->tab_size, 4);
            assert_int_equal(r->opacity, 50);
            assert_int_equal(r->box_l, 11);
            /* max-width travels as its OWN value (tanda 40), not folded into box_w. */
            assert_int_equal(r->box_w, 0);
            assert_int_equal(r->box_mw, 222);
            assert_int_not_equal(r->node_id, DOM_NODE_NONE);
            saw_alpha = 1;
        } else if (strcmp(r->text, "grid") == 0) {
            assert_int_equal(r->cont_cols, 2);
            assert_int_equal(r->cont_col_w[0], 100);   /* 100px fixed track */
            /* The minmax() minimum crosses the codec on the container def. */
            assert_true(r->cont_id >= 0);
            const pv_cont_def *gcd = pv_cont_at(p.view, (size_t)r->cont_id);
            assert_non_null(gcd);
            assert_int_equal(gcd->col_min[0], 0);
            assert_int_equal(gcd->col_min[1], 241);
            assert_int_equal(r->grid_span, 2);
            saw_grid = 1;
        } else if (strcmp(r->text, "flexi") == 0) {
            assert_int_equal(r->flex_grow, 200);       /* flex:2 -> grow x100 */
            saw_flexi = 1;
        } else if (strcmp(r->text, "boxy") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->border_radius, 8);
            assert_int_equal(bx->position, CSS_POS_RELATIVE);
            assert_int_equal(bx->z_index, 5);
            assert_int_equal(bx->box_h, 77);
            assert_int_equal(bx->opacity, 50);
            assert_int_equal(bx->mix_blend, CSS_MB_MULTIPLY);
            assert_int_equal(bx->isolation, CSS_ISO_ISOLATE);
            assert_int_equal(bx->transform_tx, 12);
            assert_int_equal(bx->transform_ty, -7);
            saw_boxy = 1;
        } else if (strcmp(r->text, "scaley") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->transform_sx, 150);
            assert_int_equal(bx->transform_sy, 50);
            saw_scaley = 1;
        } else if (strcmp(r->text, "rotey") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->transform_rotate, -30);
            saw_rotey = 1;
        } else if (strcmp(r->text, "skewy") == 0) {
            /* M1.2c: skew + transform-origin survive the worker IPC round-trip. */
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->transform_skx, 20);
            assert_int_equal(bx->transform_sky, 5);
            assert_int_equal(bx->transform_ox, 0);
            assert_int_equal(bx->transform_oy, 0);
            saw_skewy = 1;
        } else if (strcmp(r->text, "glassy") == 0) {
            /* backdrop-filter blur survives the worker IPC round-trip. */
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_int_equal(bx->backdrop_blur, 6);
            saw_glassy = 1;
        } else if (strcmp(r->text, "bgbox") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_string_equal(bx->bg_image_url, "hero.png");
            assert_int_equal(bx->bg_size, CSS_BGS_COVER);
            assert_int_equal(bx->bg_repeat, CSS_BGR_REPEAT_X);
            saw_bgbox = 1;
        } else if (strcmp(r->text, "anibox") == 0) {
            assert_true(r->block_id >= 0);
            const pv_box_def *bx = pv_box_at(p.view, (size_t)r->block_id);
            assert_non_null(bx);
            assert_true(bx->animated & CMO_G_OPACITY);
            const cmo_table *mt = &p.view->motion;
            assert_int_equal(mt->nnode, 1);
            assert_int_equal(mt->node[0].node, bx->motion_key);
            assert_int_equal(mt->spec[mt->node[0].spec].tdur[0], 1500);
            saw_anibox = 1;
        }
    }
    assert_true(saw_alpha && saw_pic && saw_grid && saw_flexi && saw_boxy && saw_input &&
                saw_scaley && saw_rotey && saw_bgbox && saw_anibox && saw_skewy && saw_glassy &&
                saw_bgrun);

    tab_page_free(&p);
    tab_close(t);
}

/* A click handler's preventDefault() reaches the caller, so the GUI does not follow the
 * clicked link (spec/anchor.md: `<a href="#" onclick="...;return false">` buttons). */
static dom_node_id node_of_text(const pv_view *v, const char *text) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, text) == 0) return r->node_id;
    }
    return DOM_NODE_NONE;
}

static void test_click_reports_default_prevented(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><a id=a href=\"#x\">stop</a> <a id=b href=\"#y\">go</a>"
        "<script>document.getElementById('a').addEventListener('click',function(e){"
        "e.preventDefault();});</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_ex(t, H, sizeof H - 1, 1, &p), TAB_OK);
    dom_node_id a = node_of_text(p.view, "stop"), b = node_of_text(p.view, "go");
    tab_page_free(&p);
    assert_int_not_equal(a, DOM_NODE_NONE);
    assert_int_not_equal(b, DOM_NODE_NONE);
    tab_page c;
    assert_int_equal(tab_click(t, a, &c), TAB_OK);
    assert_int_equal(c.default_prevented, 1);
    tab_page_free(&c);
    assert_int_equal(tab_click(t, b, &c), TAB_OK);
    assert_int_equal(c.default_prevented, 0);
    tab_page_free(&c);
    tab_close(t);
}

/* OP_ANCHOR (spec/anchor.md): the worker resolves the fragment against the live DOM and
 * returns the target's subtree handles, also for a page without JS. */
static void test_anchor_query_resolves(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p>intro</p><section id=sec><h2>Title</h2><p>body</p></section>"
        "<a name=empty></a><p>after</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    dom_node_id title = node_of_text(p.view, "Title"), after = node_of_text(p.view, "after");
    tab_page_free(&p);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "sec", NULL, &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_ELEMENT);
    assert_int_equal(a.nsub, 3);                        /* section h2 p */
    assert_true(a.n >= a.nsub);
    int saw_title = 0;
    for (size_t i = 0; i < a.nsub; ++i) saw_title |= (a.handles[i] == title);
    assert_true(saw_title);
    assert_non_null(pg.view);                           /* :target moved (spec 3c) */
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "empty", NULL, &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_ELEMENT);
    assert_int_equal(a.nsub, 1);
    int saw_after = 0;
    for (size_t i = a.nsub; i < a.n; ++i) saw_after |= (a.handles[i] == after);
    assert_true(saw_after);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "", NULL, &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_TOP);
    assert_int_equal(a.n, 0);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "nope", NULL, &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_anchor_free(&a);                                /* idempotent */
    assert_int_equal(tab_anchor_query(NULL, "x", NULL, &a, &pg), TAB_ERR_NULL_ARG);
    tab_close(t);
}

/* With a push URL a JS page records the same-document entry, moves location and
 * dispatches hashchange; the reply carries the re-derived view. */
static void test_anchor_query_push_fires_hashchange(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=out>idle</p><h2 id=s2>S2</h2>"
        "<script>addEventListener('hashchange',function(e){"
        "document.getElementById('out').textContent="
        "location.hash+'|'+history.length+'|'+e.newURL;});</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "s2", "https://a.test/p#s2", &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_ELEMENT);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "#s2|2|https://a.test/p#s2"), DOM_NODE_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    /* Back to the first entry: popstate + hashchange move the page's location back */
    assert_int_equal(tab_popstate(t, 0, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "|2|https://a.test/p"), DOM_NODE_NONE);
    tab_page_free(&pg);
    assert_int_equal(tab_popstate(t, 1, &pg), TAB_OK);
    tab_page_free(&pg);
    /* a cross-origin push is refused by the page's own history (no event) */
    assert_int_equal(tab_anchor_query(t, "s2", "https://evil.test/#s2", &a, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "#s2|2|https://a.test/p#s2"), DOM_NODE_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

/* tanda 104 (spec/anchor.md 3b): location.hash= is a same-document fragment navigation.
 * location moves at once, the request travels absolute and the parent reports the fragment. */
static void test_js_hash_set_is_fragment_nav(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=o>idle</p><h2 id=s2>S2</h2><script>"
        "location.hash='s2';document.getElementById('o').textContent='now'+location.hash;"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.nav_fragment);
    assert_string_equal(p.nav_fragment, "s2");
    assert_null(p.nav_url);                     /* same document: travels as "#s2" */
    assert_int_not_equal(node_of_text(p.view, "now#s2"), DOM_NODE_NONE);
    tab_page_free(&p);
    assert_null(p.nav_fragment);
    tab_close(t);
}

/* href='#x' is LN_SAME_DOCUMENT: no load target, only the fragment. Another document's
 * fragment travels with its load target. The same hash again requests nothing. */
static void test_js_fragment_nav_variants(void **state) {
    (void)state;
    static const char REL[] =
        "<html><body><script>location.href='#sec';</script></body></html>";
    static const char OTHER[] =
        "<html><body><script>location.assign('/other#x');</script></body></html>";
    static const char SAME[] =
        "<html><body><script>location.hash='#a';</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, REL, sizeof REL - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    assert_non_null(p.nav_fragment);
    assert_string_equal(p.nav_fragment, "sec");
    assert_null(p.nav_url);
    tab_page_free(&p);
    assert_int_equal(tab_load_full(t, OTHER, sizeof OTHER - 1, "https://a.test/p", 1, 0, 0, &p),
                     TAB_OK);
    assert_non_null(p.nav_url);
    assert_string_equal(p.nav_url, "https://a.test/other#x");
    assert_non_null(p.nav_fragment);
    assert_string_equal(p.nav_fragment, "x");
    tab_page_free(&p);
    /* a local page: its location is file://, the request still travels as "#x" */
    assert_int_equal(tab_load_full(t, REL, sizeof REL - 1, "file:///tmp/x.html", 1, 0, 0, &p),
                     TAB_OK);
    assert_non_null(p.nav_fragment);
    assert_string_equal(p.nav_fragment, "sec");
    assert_null(p.nav_url);
    tab_page_free(&p);
    assert_int_equal(tab_load_full(t, SAME, sizeof SAME - 1, "https://a.test/p#a", 1, 0, 0, &p),
                     TAB_OK);
    assert_null(p.nav_url);
    assert_null(p.nav_fragment);
    tab_page_free(&p);
    tab_close(t);
}

/* A click handler setting the hash: the parent pushes and asks OP_ANCHOR, the page then
 * hears hashchange with the URL it had BEFORE the (already applied) location change. */
static void test_js_hash_click_hashchange_old_url(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=o>idle</p><button id=b>go</button><h2 id=s2>S2</h2><script>"
        "document.getElementById('b').onclick=function(){location.hash='s2';};"
        "addEventListener('hashchange',function(e){document.getElementById('o').textContent="
        "e.oldURL+'|'+e.newURL+'|'+history.length;});</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    dom_node_id b = node_of_text(p.view, "go");
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, b, &c), TAB_OK);
    assert_non_null(c.nav_fragment);
    assert_string_equal(c.nav_fragment, "s2");
    tab_page_free(&c);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "s2", "#s2", &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_ELEMENT);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "https://a.test/p|https://a.test/p#s2|2"),
                         DOM_NODE_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

/* location.replace('#x') replaces the page's own entry (history.length stays 1). */
static void test_js_hash_replace_keeps_length(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=o>idle</p><button id=b>go</button><h2 id=s2>S2</h2><script>"
        "document.getElementById('b').onclick=function(){location.replace('#s2');};"
        "addEventListener('hashchange',function(e){document.getElementById('o').textContent="
        "'len'+history.length;});</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    dom_node_id b = node_of_text(p.view, "go");
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, b, &c), TAB_OK);
    assert_int_equal(c.nav_replace, 1);
    tab_page_free(&c);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query_ex(t, "s2", "#s2", TAB_ANCHOR_REPLACE, &a, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "len1"), DOM_NODE_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

/* tanda 104 (spec/scroll_req.md): script scroll requests are recorded in the worker and
 * travel validated to the parent with every load/mutation reply. */
static void test_scroll_requests_travel(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><button id=a>a</button><button id=b>b</button><button id=c>c</button>"
        "<button id=d>d</button><button id=e>e</button><h2 id=t>T</h2><div style='display:none'><i id=x>x</i></div><script>"
        "scrollTo(0,40);"
        "var q=function(i){return document.getElementById(i);};"
        "q('a').onclick=function(){ window.scrollTo(0,2000); };"
        "q('b').onclick=function(){ scrollBy({top:-500,behavior:'smooth'}); };"
        "q('c').onclick=function(){ q('t').scrollIntoView({block:'center'}); };"
        "q('d').onclick=function(){ document.documentElement.scrollTop=300; };"
        "q('e').onclick=function(){ scrollTo(0,NaN); scrollTo({left:5}); q('x').scrollIntoView(); };"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    assert_int_equal(p.scroll.kind, SRQ_TO);              /* load-time request */
    assert_true(p.scroll.y == 40.0);
    dom_node_id id[5] = { node_of_text(p.view, "a"), node_of_text(p.view, "b"),
                          node_of_text(p.view, "c"), node_of_text(p.view, "d"),
                          node_of_text(p.view, "e") };
    dom_node_id tt = node_of_text(p.view, "T");
    tab_page_free(&p);
    assert_int_equal(p.scroll.kind, SRQ_NONE);
    tab_page c;
    assert_int_equal(tab_click(t, id[0], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_TO);
    assert_true(c.scroll.y == 2000.0);
    assert_int_equal(c.scroll.behavior, SRQ_AUTO);
    tab_page_free(&c);
    assert_int_equal(tab_click(t, id[1], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_BY);
    assert_true(c.scroll.y == -500.0);
    assert_int_equal(c.scroll.behavior, SRQ_SMOOTH);
    tab_page_free(&c);
    assert_int_equal(tab_click(t, id[2], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_ELEMENT);
    assert_int_equal(c.scroll.block, SRQ_CENTER);
    assert_true(c.scroll.n >= 1 && c.scroll.nsub >= 1);
    assert_non_null(c.scroll_handles);
    int saw = 0;
    for (size_t i = 0; i < c.scroll.nsub; ++i) saw |= (c.scroll_handles[i] == tt);
    assert_true(saw);
    tab_page_free(&c);
    assert_null(c.scroll_handles);
    assert_int_equal(tab_click(t, id[3], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_TO);
    assert_true(c.scroll.y == 300.0);
    tab_page_free(&c);
    assert_int_equal(tab_click(t, id[4], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_NONE);           /* no vertical coordinate; no box */
    tab_page_free(&c);
    /* a request does not repeat: the next operation carries none */
    assert_int_equal(tab_click(t, id[4], &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_NONE);
    tab_page_free(&c);
    tab_close(t);
}

/* A hostile value: Infinity is clamped, a forged handle scrolls nowhere. */
static void test_scroll_request_hostile_values(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><button id=a>a</button><button id=b>b</button><script>"
        "document.getElementById('a').onclick=function(){ scrollTo(0,Infinity); };"
        "document.getElementById('b').onclick=function(){ __scrollIntoView(999999,{block:'end'}); };"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    dom_node_id a = node_of_text(p.view, "a"), b = node_of_text(p.view, "b");
    tab_page_free(&p);
    tab_page c;
    assert_int_equal(tab_click(t, a, &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_TO);
    assert_true(c.scroll.y == (double)SRQ_MAX_COORD);
    tab_page_free(&c);
    assert_int_equal(tab_click(t, b, &c), TAB_OK);
    assert_int_equal(c.scroll.kind, SRQ_NONE);
    tab_page_free(&c);
    tab_close(t);
}

/* spec/scroll_req.md 3: the anchor reply carries the target's scroll-margin and the view
 * the root's scroll-padding, also without JS. */
static void test_anchor_scroll_margin_padding(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><style>html{scroll-padding-top:80px;scroll-padding-bottom:-3px}"
        "h2{scroll-margin-top:1em;scroll-margin-bottom:6px}</style></head>"
        "<body><p>x</p><h2 id=t>T</h2></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_int_equal(p.view->scroll_pad_top, 80);
    assert_int_equal(p.view->scroll_pad_bottom, 0);        /* negative padding is invalid */
    tab_page_free(&p);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "t", NULL, &a, &pg), TAB_OK);
    assert_int_equal(a.kind, ANC_ELEMENT);
    assert_true(a.margin_top == 24.0);                     /* 1em of a 24 px <h2> */
    assert_true(a.margin_bottom == 6.0);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

static int fg_of_text(const pv_view *v, const char *text) {
    for (size_t i = 0; i < pv_count(v); ++i) {
        const pv_run *r = pv_at(v, i);
        if (r->text != NULL && strcmp(r->text, text) == 0) return r->fg_rgb;
    }
    return -2;
}

/* spec/anchor.md 3c: :target follows the indicated element, also without JS; the reply
 * carries a re-derived view only when the target changed. */
static void test_anchor_target_pseudo(void **state) {
    (void)state;
    static const char H[] =
        "<html><head><style>h2{color:#0000ff}:target{color:#ff0000}</style></head>"
        "<body><p>x</p><h2 id=t>T</h2><h2 id=u>U</h2></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load(t, H, sizeof H - 1, &p), TAB_OK);
    assert_int_equal(fg_of_text(p.view, "T"), 0x0000ff);
    tab_page_free(&p);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "t", NULL, &a, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_equal(fg_of_text(pg.view, "T"), 0xff0000);
    assert_int_equal(fg_of_text(pg.view, "U"), 0x0000ff);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "t", NULL, &a, &pg), TAB_OK);
    assert_null(pg.view);                                  /* same target: nothing to redo */
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "u", NULL, &a, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_equal(fg_of_text(pg.view, "T"), 0x0000ff);
    assert_int_equal(fg_of_text(pg.view, "U"), 0xff0000);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    assert_int_equal(tab_anchor_query(t, "", NULL, &a, &pg), TAB_OK);   /* top: no target */
    assert_non_null(pg.view);
    assert_int_equal(fg_of_text(pg.view, "U"), 0x0000ff);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

/* With JS, querySelector(':target') sees it too. */
static void test_anchor_target_js(void **state) {
    (void)state;
    static const char H[] =
        "<html><body><p id=o>idle</p><h2 id=t>T</h2><script>"
        "addEventListener('hashchange',function(){ var e=document.querySelector(':target');"
        "document.getElementById('o').textContent='tg:'+(e?e.id:'none'); });"
        "</script></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_page p;
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/p", 1, 0, 0, &p), TAB_OK);
    tab_page_free(&p);
    tab_anchor a;
    tab_page pg;
    assert_int_equal(tab_anchor_query(t, "t", "#t", &a, &pg), TAB_OK);
    assert_non_null(pg.view);
    assert_int_not_equal(node_of_text(pg.view, "tg:t"), DOM_NODE_NONE);
    tab_anchor_free(&a);
    tab_page_free(&pg);
    tab_close(t);
}

/* :focus, :hover and :active follow the script's focus and the pointer, and the view is derived again
 * only when a rule can tell the difference (spec/css_select.md "Estado dinamico"). */
static void test_dynamic_state_restyles(void **state) {
    (void)state;
    static const char html[] =
        "<html><head><style>#i:focus ~ #l{display:none} .b:hover .m{display:block} .m{display:none}"
        "#k:active{color:red}</style></head><body><input id=i><p id=l>label</p>"
        "<div class=b id=b><span id=s>menu</span><p class=m id=m>open</p></div><p id=k>k</p><p id=z>z</p></body></html>";
    tab *t = NULL;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    tab_page p;
    assert_int_equal(tab_load_ex(t, html, sizeof html - 1, 1, &p), TAB_OK);
    tab_page_free(&p);
    char v[64];
#define SHOWN "var D=function(i){return getComputedStyle(document.getElementById(i)).display};"
    cs_eval(t, SHOWN "document.getElementById('i').focus(); D('l')+'|'+document.querySelectorAll(':focus').length",
            v, sizeof v);
    assert_string_equal(v, "none|1");
    cs_eval(t, SHOWN "document.getElementById('i').blur(); D('l')+'|'+D('m')", v, sizeof v);
    assert_string_equal(v, "block|none");
    cs_eval(t, "document.getElementById('s')._h", v, sizeof v);
    dom_node_id s = (dom_node_id)atoi(v);
    cs_eval(t, "document.getElementById('z')._h", v, sizeof v);
    dom_node_id z = (dom_node_id)atoi(v);
    assert_int_equal(tab_dispatch_mouse(t, s, "mouseover", 1, 1, -1, &p), TAB_OK);
    size_t open_runs = pv_count(p.view);
    tab_page_free(&p);
    cs_eval(t, SHOWN "D('m')", v, sizeof v);
    assert_string_equal(v, "block");
    assert_int_equal(tab_dispatch_mouse(t, s, "mouseout", 1, 1, TAB_POINTER_LEFT_PAGE, &p), TAB_OK);
    assert_true(pv_count(p.view) < open_runs);
    tab_page_free(&p);
    assert_int_equal(tab_dispatch_mouse(t, z, "mouseover", 1, 1, -1, &p), TAB_OK);
    tab_page_free(&p);
    cs_eval(t, SHOWN "D('m')", v, sizeof v);
    assert_string_equal(v, "none");
#undef SHOWN
    tab_close(t);
}

static const tab_ws_op *faces_op(const tab_page *p) {
    for (size_t i = 0; i < p->nws; ++i) if (p->ws[i].kind == TAB_WS_FACES) return &p->ws[i];
    return NULL;
}

/* The faces scripts bring in: a <style>, an adopted sheet, a FontFace given as bytes; each told once
 * and only by a page with the network (spec/webfont.md). */
static void test_script_faces_reach_the_parent(void **state) {
    (void)state;
    static const char H[] = "<html><body><p>x</p></body></html>";
    static const struct { const char *js, *out, *want; } k[] = {
        { "setTimeout(function(){var s=document.createElement('style');s.textContent='@font-face{font-family:one;src:url(one.woff2)}';document.head.append(s)},1);1", "1", "one.woff2" },
        { "setTimeout(function(){var c=new CSSStyleSheet();c.replaceSync('@font-face{font-family:two;src:url(two.woff2)}');document.adoptedStyleSheets=[c]},1);1", "1", "two.woff2" },
        { "var f=new FontFace('three',new Uint8Array([119,79,70,50,0]).buffer);setTimeout(function(){document.fonts.add(f)},1);f.status", "loaded", "data:font/woff2;base64,d09GMgA=" },
    };
    tab *t = NULL;
    tab_page p;
    assert_int_equal(tab_open(&t), TAB_OK);
    tab_set_net_allowed(t, 1);
    assert_int_equal(tab_load_full(t, H, sizeof H - 1, "https://a.test/", 1, 0, 0, &p), TAB_OK);
    assert_null(faces_op(&p));
    tab_page_free(&p);
    for (size_t i = 0; i < sizeof k / sizeof *k; ++i) {
        expect_eval(t, k[i].js, k[i].out);
        int got = 0;
        for (int n = 0; n < 4 && !got; ++n) {
            assert_int_equal(tab_tick(t, 50, &p), TAB_OK);
            for (size_t o = 0; o < p.nws; ++o) {
                if (p.ws[o].kind != TAB_WS_FACES) continue;
                got |= strstr(p.ws[o].data, k[i].want) != NULL;
                if (i > 0) assert_null(strstr(p.ws[o].data, k[i - 1].want));
            }
            tab_page_free(&p);
        }
        if (!got) fail_msg("face %zu", i);
    }
    expect_eval(t, "[document.fonts.size,document.fonts.has(f),document.fonts.check('12px three'),"
                   "Object.prototype.toString.call(document.fonts),f.weight].join()", "1,true,true,[object FontFaceSet],normal");
    expect_eval(t, "new FontFace('x','url(a)}p{color:red').status", "error");
    tab_close(t);
}

int main(int argc, char **argv) {
    /* The worker re-execs /proc/self/exe (this very test binary), so the first thing
     * any tab-linking main() must do is run the worker when invoked as one. */
    tab_worker_dispatch(argc, argv);

    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_worker_args_valid),
        cmocka_unit_test(test_worker_args_not_worker),
        cmocka_unit_test(test_worker_args_malformed),
        cmocka_unit_test(test_worker_args_null_safe),
        cmocka_unit_test(test_open_close),
        cmocka_unit_test(test_open_null),
        cmocka_unit_test(test_load_basic),
        cmocka_unit_test(test_load_returns_view_with_link),
        cmocka_unit_test(test_link_sheet_rules),
        cmocka_unit_test(test_freebug_edits_a_foreign_sheet),
        cmocka_unit_test(test_debugger_stops_a_page),
        cmocka_unit_test(test_link_sheet_rules_in_extension_page),
        cmocka_unit_test(test_load_script_measures),
        cmocka_unit_test(test_elements_from_point),
        cmocka_unit_test(test_load_returns_image_run),
        cmocka_unit_test(test_load_srcless_image_stays_image),
        cmocka_unit_test(test_load_carries_author_color),
        cmocka_unit_test(test_load_carries_flex_item),
        cmocka_unit_test(test_load_carries_flex_auto_margins),
        cmocka_unit_test(test_load_carries_flex_wrap_align_row_gap),
        cmocka_unit_test(test_load_carries_fontface),
        cmocka_unit_test(test_load_carries_float),
        cmocka_unit_test(test_load_carries_visibility_overflow_cursor_and_text_wrap),
        cmocka_unit_test(test_load_carries_cont_item),
        cmocka_unit_test(test_load_carries_node_id),
        cmocka_unit_test(test_load_reports_its_phases),
        cmocka_unit_test(test_load_carries_oof_flag),
        cmocka_unit_test(test_click_runs_handler_and_returns_view),
        cmocka_unit_test(test_click_reports_default_prevented),
        cmocka_unit_test(test_anchor_query_resolves),
        cmocka_unit_test(test_anchor_query_push_fires_hashchange),
        cmocka_unit_test(test_js_hash_set_is_fragment_nav),
        cmocka_unit_test(test_js_fragment_nav_variants),
        cmocka_unit_test(test_js_hash_click_hashchange_old_url),
        cmocka_unit_test(test_js_hash_replace_keeps_length),
        cmocka_unit_test(test_scroll_requests_travel),
        cmocka_unit_test(test_scroll_request_hostile_values),
        cmocka_unit_test(test_anchor_scroll_margin_padding),
        cmocka_unit_test(test_anchor_target_pseudo),
        cmocka_unit_test(test_anchor_target_js),
        cmocka_unit_test(test_event_ipc_via_tab_eval),
        cmocka_unit_test(test_mouse_ipc_round_trip),
        cmocka_unit_test(test_focus_ipc_round_trip),
        cmocka_unit_test(test_tick_fires_delayed_timer),
        cmocka_unit_test(test_tick_default_always_carries_view),
        cmocka_unit_test(test_lazy_event_without_mutation_sends_no_view),
        cmocka_unit_test(test_submit_event_reaches_the_form),
        cmocka_unit_test(test_submit_handler_may_use_the_network),
        cmocka_unit_test(test_xhr_and_request_resolve_against_document),
        cmocka_unit_test(test_post_form_is_sent_from_the_dom),
        cmocka_unit_test(test_endless_listener_is_interrupted),
        cmocka_unit_test(test_busy_worker_dies_with_its_parent),
        cmocka_unit_test(test_lazy_tick_without_mutation_sends_no_view),
        cmocka_unit_test(test_lazy_tick_with_mutation_sends_view),
        cmocka_unit_test(test_lazy_tick_after_viewless_mutation_sends_view),
        cmocka_unit_test(test_lazy_tick_after_discarded_result_sends_view),
        cmocka_unit_test(test_tick_interval_rearms),
        cmocka_unit_test(test_load_carries_box_decoration),
        cmocka_unit_test(test_load_carries_box_tree),
        cmocka_unit_test(test_load_view_codec_full_roundtrip),
        cmocka_unit_test(test_load_carries_form_control),
        cmocka_unit_test(test_load_carries_input_box_and_clip),
        cmocka_unit_test(test_load_strips_script),
        cmocka_unit_test(test_load_ex_runs_script_and_mutates),
        cmocka_unit_test(test_load_ex_noscript_hidden_with_js),
        cmocka_unit_test(test_load_ex_media_element_facade),
        cmocka_unit_test(test_cookies_go_through_the_parent),
        cmocka_unit_test(test_identity_override_reaches_worker),
        cmocka_unit_test(test_indexeddb_only_for_trusted_host),
        cmocka_unit_test(test_load_no_session_cookies_when_untrusted),
        cmocka_unit_test(test_load_ex_builds_dom_and_fires_onload),
        cmocka_unit_test(test_load_ex_inner_html_renders),
        cmocka_unit_test(test_load_without_js_does_not_run_script),
        cmocka_unit_test(test_load_full_location_is_real),
        cmocka_unit_test(test_js_navigation_absolute),
        cmocka_unit_test(test_js_navigation_relative_resolved),
        cmocka_unit_test(test_js_navigation_unsafe_is_blocked),
        cmocka_unit_test(test_meta_refresh),
        cmocka_unit_test(test_no_js_no_navigation),
        cmocka_unit_test(test_load_null_and_too_large),
        cmocka_unit_test_setup_teardown(test_repl_gets_command_line_api, setup_loaded, teardown),
        cmocka_unit_test_setup_teardown(test_eval_sees_dom, setup_loaded, teardown),
        cmocka_unit_test_setup_teardown(test_worker_deep_recursion_and_runaway, setup_loaded, teardown),
        cmocka_unit_test_setup_teardown(test_eval_sees_env, setup_loaded, teardown),
        cmocka_unit_test_setup_teardown(test_eval_no_network_or_cross_origin_api, setup_loaded, teardown),
        cmocka_unit_test(test_async_subrequests_run_in_parallel),
        cmocka_unit_test(test_slow_async_request_does_not_hold_first_view),
        cmocka_unit_test(test_dynamic_script_from_dead_host_does_not_block),
        cmocka_unit_test(test_parser_async_script_does_not_block),
        cmocka_unit_test(test_without_async_fetcher_load_waits_for_all),
        cmocka_unit_test(test_close_abandons_hung_request),
        cmocka_unit_test(test_xhr_works_when_net_allowed),
        cmocka_unit_test(test_xhr_undefined_when_net_not_allowed),
        cmocka_unit_test(test_xhr_blocked_host_refused_by_parent),
        cmocka_unit_test(test_external_script_executes_when_net_allowed),
        cmocka_unit_test(test_external_script_document_order),
        cmocka_unit_test(test_relative_addresses_use_the_document_base),
        cmocka_unit_test(test_external_script_skipped_without_net),
        cmocka_unit_test(test_external_script_bad_ctype_not_executed),
        cmocka_unit_test(test_external_script_blocked_host_refused),
        cmocka_unit_test(test_external_css_applied_when_allowed),
        cmocka_unit_test(test_data_url_stylesheet),
        cmocka_unit_test(test_real_viewport_height_is_for_trusted_pages),
        cmocka_unit_test(test_css_sink_observes_served_stylesheet),
        cmocka_unit_test(test_import_resolved_against_sheet),
        cmocka_unit_test(test_import_media_gated),
        cmocka_unit_test(test_import_cycle_bounded),
        cmocka_unit_test(test_import_unbalanced_dropped),
        cmocka_unit_test(test_import_from_inline_style),
        cmocka_unit_test(test_sheet_url_resolved_against_sheet),
        cmocka_unit_test(test_import_needs_css_grant),
        cmocka_unit_test(test_css_sink_ignores_non_css_body),
        cmocka_unit_test(test_external_css_skipped_without_grant),
        cmocka_unit_test(test_external_css_bad_ctype_not_parsed),
        cmocka_unit_test(test_external_css_blocked_host_refused),
        cmocka_unit_test(test_external_css_survives_click_rederive),
        cmocka_unit_test(test_click_bubbles_to_delegated_document_listener),
        cmocka_unit_test(test_boxdef_node_id_crosses_codec),
        cmocka_unit_test(test_page_copies_on_a_gesture),
        cmocka_unit_test(test_observer_hears_the_parser),
        cmocka_unit_test(test_document_write),
        cmocka_unit_test(test_addon_manager_is_of_the_add_ons_site),
        cmocka_unit_test(test_long_data_image_crosses_codec),
        cmocka_unit_test(test_control_lock_crosses_codec),
        cmocka_unit_test(test_frame_viewport_is_its_box),
        cmocka_unit_test(test_geometry_reaches_trusted_page),
        cmocka_unit_test(test_view_ids_survive_script_insertion),
        cmocka_unit_test(test_geometry_never_reaches_untrusted_page),
        cmocka_unit_test(test_computed_style_reads_the_cascade_for_trusted_host),
        cmocka_unit_test(test_computed_style_follows_dom_mutation),
        cmocka_unit_test(test_dynamic_state_restyles),
        cmocka_unit_test(test_computed_style_is_inline_only_for_untrusted_host),
        cmocka_unit_test(test_repl_panels_tree_styles_box),
        cmocka_unit_test(test_repl_net_lists_page_requests),
        cmocka_unit_test(test_click_handler_navigation_reaches_parent),
        cmocka_unit_test(test_timer_navigation_reaches_parent),
        cmocka_unit_test(test_event_navigation_is_policy_gated),
        cmocka_unit_test(test_history_ops_reach_parent_and_popstate_returns),
        cmocka_unit_test(test_a_quiet_link_clicked_by_a_script),
        cmocka_unit_test(test_window_open_on_gesture_for_trusted_host),
        cmocka_unit_test(test_window_open_absent_for_untrusted_host),
        cmocka_unit_test(test_window_proxy_messages_and_close),
        cmocka_unit_test(test_message_handler_microtasks_settle_in_delivery),
        cmocka_unit_test(test_mouse_and_key_events_do_not_click),
        cmocka_unit_test(test_host_click_is_a_mouse_event),
        cmocka_unit_test(test_pointer_drag_sequence),
        cmocka_unit_test(test_host_keys_reach_focused_control),
        cmocka_unit_test(test_autofocus_takes_focus_on_load),
        cmocka_unit_test(test_window_named_elements),
        cmocka_unit_test(test_headers_iterate_like_fetch),
        cmocka_unit_test(test_blank_iframe_window_has_location),
        cmocka_unit_test(test_iframe_in_shadow_root_is_started),
        cmocka_unit_test(test_webgl_draws_through_gpu_process),
        cmocka_unit_test(test_trusted_task_budget_after_load),
        cmocka_unit_test(test_canvas_draws_and_reaches_view),
        cmocka_unit_test(test_canvas_draw_in_timer_is_not_unchanged),
        cmocka_unit_test(test_script_image_loads_and_draws),
        cmocka_unit_test(test_script_image_fetches_nothing_untrusted),
        cmocka_unit_test(test_image_decode_keeps_the_job_in_flight),
        cmocka_unit_test(test_video_loads_metadata_and_plays),
        cmocka_unit_test(test_video_frames_draw_into_canvas),
        cmocka_unit_test(test_inline_handlers),
        cmocka_unit_test(test_named_access),
        cmocka_unit_test(test_video_file_plays_through_engine),
        cmocka_unit_test(test_audio_file_goes_whole_to_the_engine),
        cmocka_unit_test(test_web_audio_waits_for_the_user_and_sounds),
        cmocka_unit_test(test_native_classes_survive_mixed_loads),
        cmocka_unit_test(test_raf_is_frame_paced),
        cmocka_unit_test(test_raf_timestamp_is_frame_time),
        cmocka_unit_test(test_detached_video_has_no_row),
        cmocka_unit_test(test_noscript_style_ignored_when_js_runs),
        cmocka_unit_test(test_popup_has_opener_only_when_flagged),
        cmocka_unit_test(test_blank_frame_has_location),
        cmocka_unit_test(test_self_postmessage_and_document_domain_trusted),
        cmocka_unit_test(test_postmessage_absent_for_untrusted_host),
        cmocka_unit_test(test_prototype_accessor_without_own_member_does_not_recurse),
        cmocka_unit_test(test_websocket_ops_and_events_cross_the_worker),
        cmocka_unit_test(test_websocket_absent_for_untrusted_host),
        cmocka_unit_test(test_frames_cross_the_worker),
        cmocka_unit_test(test_frames_absent_for_untrusted_host),
        cmocka_unit_test(test_local_storage_seeded_and_collected_for_trusted),
        cmocka_unit_test(test_local_storage_never_seeded_for_untrusted),
        cmocka_unit_test(test_module_scripts_run_for_trusted_host),
        cmocka_unit_test(test_nomodule_fallback_for_untrusted_host),
        cmocka_unit_test(test_data_module_imports_absolute_https),
        cmocka_unit_test(test_dynamic_import_from_classic_script_uses_document_base),
        cmocka_unit_test(test_ajax_after_load_reaches_the_gated_fetcher),
        cmocka_unit_test(test_lazy_script_src_and_import_after_load),
        cmocka_unit_test(test_post_load_network_time_is_bounded_per_operation),
        cmocka_unit_test(test_spent_operation_still_starts_deferred_requests),
        cmocka_unit_test(test_async_tick_returns_at_once_and_delivers_through_eventfd),
        cmocka_unit_test(test_load_ex_prescript_view_rebuilt_when_dom_shrinks),
        cmocka_unit_test(test_other_worker_calls_wait_for_the_job_and_discard_its_view),
        cmocka_unit_test(test_import_map_resolves_bare_specifier),
        cmocka_unit_test(test_data_url_classic_script_runs_without_network),
        cmocka_unit_test(test_module_src_is_a_url_and_data_modules_run),
        cmocka_unit_test(test_long_data_module_runs_whole),
        cmocka_unit_test(test_subreq_permitted_pure),
        cmocka_unit_test(test_js_date_timezone_is_utc_and_survives),
        cmocka_unit_test_setup_teardown(test_eval_exception, setup_loaded, teardown),
        cmocka_unit_test_setup_teardown(test_eval_persistent_state, setup_loaded, teardown),
        cmocka_unit_test(test_reload_replaces_page),
        cmocka_unit_test(test_load_captures_console_and_error),
        cmocka_unit_test(test_load_isolates_script_errors),
        cmocka_unit_test(test_load_error_carries_location),
        cmocka_unit_test(test_load_element_wrapper_idioms),
        cmocka_unit_test(test_load_document_fonts_stub),
        cmocka_unit_test(test_load_without_js_has_empty_console),
        cmocka_unit_test(test_eval_captures_console_output),
        cmocka_unit_test(test_eval_without_load),
        cmocka_unit_test(test_binary_does_not_crash_parent),
        cmocka_unit_test(test_child_death_survived),
        cmocka_unit_test(test_decode_image_in_sandbox),
        cmocka_unit_test(test_decode_image_rejects_junk),
        cmocka_unit_test(test_decode_image_null_args),
        cmocka_unit_test(test_decode_image_data_url_in_sandbox),
        cmocka_unit_test(test_decode_svg_image_in_sandbox),
        cmocka_unit_test(test_decode_image_data_url_rejects_malformed),
        cmocka_unit_test(test_decode_image_data_url_null_args),
        cmocka_unit_test(test_free_null_and_double),
        cmocka_unit_test(test_prewarm_is_consumed_by_open),
        cmocka_unit_test(test_prewarm_dead_spare_falls_back),
        cmocka_unit_test(test_shutdown_spare_is_safe_without_one),
        cmocka_unit_test(test_script_faces_reach_the_parent),
    };
    if (getenv("FREEDOM_TEST_FILTER") != NULL) cmocka_set_test_filter(getenv("FREEDOM_TEST_FILTER"));
    return cmocka_run_group_tests(tests, NULL, NULL);
}
