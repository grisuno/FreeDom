/*
 * TDD suite for render_doc — paint-ready document model.
 *
 * Pure: builds pv_view display lists directly (pv_new/pv_append/pv_append_image)
 * and asserts on the rd_doc that rd_build produces, including the image gate
 * decisions and the tracking-warning notice. No I/O.
 *
 * Build: make test   ;   ASan: make asan
 */

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <setjmp.h>
#include <string.h>
#include <cmocka.h>

#include "box_style.h"
#include "css.h"
#include "flex_layout.h"
#include "page_view.h"
#include "render_doc.h"
#include "render_policy.h"

static const char TOP[] = "https://example.com/";

static rdp_caps caps_images_on(void) {
    rdp_caps c = rdp_caps_safe();
    c.images = true;
    return c;
}

/* First block of a given kind, or NULL. */
static const rd_block *first_kind(const rd_doc *d, rd_kind k) {
    for (size_t i = 0; i < rd_count(d); ++i) {
        if (rd_at(d, i)->kind == k) return rd_at(d, i);
    }
    return NULL;
}

/* --- argument / empty handling --- */

static void test_build_null_out(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, NULL), RD_ERR_NULL_ARG);
    pv_free(v);
}

static void test_build_null_view_is_empty(void **state) {
    (void)state;
    rd_doc *d = NULL;
    assert_int_equal(rd_build(NULL, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_non_null(d);
    assert_int_equal((int)rd_count(d), 0);
    assert_int_equal(d->has_images, 0);
    assert_null(rd_at(d, 0));
    rd_free(d);
}

/* --- structural mapping --- */

static void test_heading_paragraph_link(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 2, 1, "Title", NULL), PV_OK);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "body text", NULL), PV_OK);
    assert_int_equal(pv_append(v, PV_LINK, 0, 0, "click", "https://e.example/x"), PV_OK);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal((int)rd_count(d), 3);

    const rd_block *h = rd_at(d, 0);
    assert_int_equal(h->kind, RD_HEADING);
    assert_int_equal(h->heading_level, 2);
    assert_string_equal(h->text, "Title");

    const rd_block *p = rd_at(d, 1);
    assert_int_equal(p->kind, RD_PARAGRAPH);
    assert_int_equal(p->heading_level, 0);

    const rd_block *l = rd_at(d, 2);
    assert_int_equal(l->kind, RD_LINK);
    assert_string_equal(l->href, "https://e.example/x");

    rd_free(d);
    pv_free(v);
}

/* Inline emphasis flags (bold/italic) carry from the run to the block, on text and
 * link blocks alike, and are independent of caps (structure, not author styling). */
static void test_emphasis_propagates(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "plain", NULL), PV_OK);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "strong", NULL), PV_OK);
    pv_set_emphasis(v, 1, 0);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "slanted", NULL), PV_OK);
    pv_set_emphasis(v, 0, 1);
    assert_int_equal(pv_append(v, PV_LINK, 0, 0, "boldlink", "https://e.example/x"), PV_OK);
    pv_set_emphasis(v, 1, 1);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal((int)rd_count(d), 4);

    assert_int_equal(rd_at(d, 0)->bold, 0);
    assert_int_equal(rd_at(d, 0)->italic, 0);
    assert_int_equal(rd_at(d, 1)->bold, 1);
    assert_int_equal(rd_at(d, 1)->italic, 0);
    assert_int_equal(rd_at(d, 2)->bold, 0);
    assert_int_equal(rd_at(d, 2)->italic, 1);
    assert_int_equal(rd_at(d, 3)->kind, RD_LINK);
    assert_int_equal(rd_at(d, 3)->bold, 1);
    assert_int_equal(rd_at(d, 3)->italic, 1);

    rd_free(d);
    pv_free(v);
}

/* --- images off (default): a notice is prepended and the image is blocked --- */

static void test_image_off_emits_notice_and_blocked(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "intro", NULL), PV_OK);
    assert_int_equal(pv_append_image(v, 0, 1, "Logo", "https://example.com/l.png", 200, 80), PV_OK);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal(d->has_images, 1);

    /* The notice comes first and mentions tracking. */
    const rd_block *notice = rd_at(d, 0);
    assert_int_equal(notice->kind, RD_NOTICE);
    assert_non_null(strstr(notice->text, "track"));

    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_BLOCK_DISABLED);
    assert_string_equal(img->href, "https://example.com/l.png");
    assert_string_equal(img->text, "Logo");

    rd_free(d);
    pv_free(v);
}

/* A live-frame run is painted from the frame's own document: with images on it is allowed WITHOUT
 * being resolved against the page (it is never fetched), with images off it stays blocked. */
static void test_frame_scheme_is_never_fetched_and_gated_by_images(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 1, "", PV_FRAME_SCHEME "https://e.example/f", 300, 150), PV_OK);
    rd_doc *d = NULL;
    rdp_caps on = rdp_caps_safe();
    on.images = 1;
    assert_int_equal(rd_build(v, on, TOP, &d), RD_OK);
    const rd_block *b = first_kind(d, RD_IMAGE);
    assert_non_null(b);
    assert_int_equal(b->img_decision, RDP_IMG_ALLOW);
    assert_string_equal(b->href, PV_FRAME_SCHEME "https://e.example/f");
    rd_free(d);
    d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    b = first_kind(d, RD_IMAGE);
    assert_non_null(b);
    assert_int_equal(b->img_decision, RDP_IMG_BLOCK_DISABLED);
    rd_free(d);
    pv_free(v);
}

static void test_no_images_no_notice(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "just text", NULL), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal(d->has_images, 0);
    assert_null(first_kind(d, RD_NOTICE));
    rd_free(d);
    pv_free(v);
}

/* --- images on: per-image decision, no notice --- */

static void test_image_on_allows_normal(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "https://example.com/photo.jpg", 640, 480), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    assert_null(first_kind(d, RD_NOTICE)); /* enabled: no off-by-default warning */
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    rd_free(d);
    pv_free(v);
}

/* A relative src ("/logo.png") is not an invalid URL: it resolves against the
 * top-level document. The decision must allow it and the stored href must be the
 * resolved absolute https URL the fetch will use. (Regression: relative images such
 * as the Google logo were wrongly blocked as "invalid URL".) */
static void test_image_on_resolves_relative_src(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "Logo", "/images/logo.png", 272, 92), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    assert_string_equal(img->href, "https://example.com/images/logo.png");
    rd_free(d);
    pv_free(v);
}

/* A document-relative src ("logo.png", no leading slash) resolves against the
 * page's directory, too. */
static void test_image_on_resolves_doc_relative_src(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "pic.png", 100, 100), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    assert_string_equal(img->href, "https://example.com/pic.png");
    rd_free(d);
    pv_free(v);
}

static void test_image_on_blocks_tracker(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "https://t.example/p.gif", 1, 1), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_BLOCK_TRACKER);
    rd_free(d);
    pv_free(v);
}

static void test_image_on_blocks_non_https(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "http://example.com/a.png", 64, 64), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_BLOCK_SCHEME);
    rd_free(d);
    pv_free(v);
}

/* A local file has no https top-level URL: image decisions fail closed once the
 * capability is enabled (disabled still wins when off). */
static void test_image_on_local_top_fails_closed(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "https://example.com/a.png", 64, 64), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), NULL, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_BLOCK_INVALID);
    rd_free(d);
    pv_free(v);
}

/* --- data: URI images: inline bytes never resolved, never require a network top --- */

static const char PNG_DATA_URI[] =
    "data:image/png;base64,"
    "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAIAAACQd1PeAAAADElEQVR4nGP4z8AAAAMBAQDJ/pLv"
    "AAAAAElFTkSuQmCC";

static void test_image_data_url_allowed_remote_top(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "px", PNG_DATA_URI, 1, 1), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    /* Never resolved/rewritten -- the data: URI is passed through verbatim. */
    assert_string_equal(img->href, PNG_DATA_URI);
    rd_free(d);
    pv_free(v);
}

/* No top-level URL at all (e.g. a bare fragment): a data: URI needs none, unlike a
 * relative https src, which fails closed without a base (test_image_on_local_top_
 * fails_closed above). */
static void test_image_data_url_allowed_no_top(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "px", PNG_DATA_URI, 1, 1), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), NULL, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    rd_free(d);
    pv_free(v);
}

static void test_image_data_url_disabled_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "px", PNG_DATA_URI, 1, 1), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_BLOCK_DISABLED);
    rd_free(d);
    pv_free(v);
}

/* A percent-encoded (non-base64) data: URI is a valid image since tanda 83 (the
 * worker decodes it, spec/svg_raster.md); a data: URI with no comma still fails
 * closed as invalid rather than silently falling through to the https path. */
static void test_image_data_url_percent_encoded_allowed(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 0, "", "data:image/svg+xml,<svg/>", 64, 64),
                     PV_OK);
    assert_int_equal(pv_append_image(v, 0, 1, "", "data:image/svg+xml", 64, 64), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, caps_images_on(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->img_decision, RDP_IMG_ALLOW);
    int saw_invalid = 0;
    for (size_t i = 0; i < d->count; ++i)
        if (d->blocks[i].kind == RD_IMAGE && d->blocks[i].img_decision == RDP_IMG_BLOCK_INVALID)
            saw_invalid = 1;
    assert_true(saw_invalid);
    rd_free(d);
    pv_free(v);
}

/* --- UTF-8 safety: an invalid href byte is sanitised in the document --- */

static void test_href_sanitised(void **state) {
    (void)state;
    pv_view *v = pv_new();
    /* pv_append stores the href verbatim; render_doc must make it paint-safe. */
    const char bad[] = { 'h', 't', 't', 'p', 's', ':', '/', '/', 'e', '/', (char)0xFF, '\0' };
    assert_int_equal(pv_append(v, PV_LINK, 0, 0, "x", bad), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *l = first_kind(d, RD_LINK);
    assert_non_null(l);
    assert_string_equal(l->href, "https://e/?");
    rd_free(d);
    pv_free(v);
}

/* --- label / name strings are total --- */

static void test_kind_name_total(void **state) {
    (void)state;
    const rd_kind all[] = { RD_HEADING, RD_PARAGRAPH, RD_LINK, RD_IMAGE, RD_NOTICE };
    for (size_t i = 0; i < sizeof all / sizeof all[0]; ++i) {
        assert_non_null(rd_kind_name(all[i]));
        assert_true(strlen(rd_kind_name(all[i])) > 0);
    }
    assert_non_null(rd_kind_name((rd_kind)999));
}

static void test_image_label_total(void **state) {
    (void)state;
    const rdp_img_decision all[] = {
        RDP_IMG_ALLOW, RDP_IMG_BLOCK_DISABLED, RDP_IMG_BLOCK_INVALID,
        RDP_IMG_BLOCK_SCHEME, RDP_IMG_BLOCK_TRACKER,
    };
    for (size_t i = 0; i < sizeof all / sizeof all[0]; ++i) {
        assert_non_null(rd_image_label(all[i]));
        assert_true(strlen(rd_image_label(all[i])) > 0);
    }
    assert_non_null(rd_image_label((rdp_img_decision)999));
}

static void test_free_null_and_double(void **state) {
    (void)state;
    rd_free(NULL);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(NULL, rdp_caps_safe(), TOP, &d), RD_OK);
    rd_free(d);
}

/* Author colors are presentation gated by caps.css (Privacy by Default off): the
 * run's fg_rgb is dropped to -1 unless author CSS is enabled. */
static void test_author_color_gated_by_css(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "colored", NULL), PV_OK);
    pv_set_color(v, 0x3366cc);
    pv_set_bgcolor(v, 0xeeddcc);

    /* CSS off (default): both author colors suppressed. */
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->fg_rgb, -1);
    assert_int_equal(p->bg_rgb, -1);
    rd_free(d);

    /* CSS on: both colors carried through. */
    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->fg_rgb, 0x3366cc);
    assert_int_equal(p->bg_rgb, 0xeeddcc);
    rd_free(d);

    pv_free(v);
}

/* With author CSS off, preformatted text keeps its white space and code its monospace; the author's
 * nowrap and any other family stay behind the gate. */
static void test_code_keeps_its_shape_without_css(void **state) {
    (void)state;
    static const struct { int ws, ff, want_ws, want_ff; } C[] = {
        { CSS_WS_PRE, CSS_FF_MONO, CSS_WS_PRE, CSS_FF_MONO }, { CSS_WS_PRE_WRAP, CSS_FF_SERIF, CSS_WS_PRE_WRAP, 0 },
        { CSS_WS_NOWRAP, CSS_FF_UNSET, 0, 0 },
    };
    for (size_t i = 0; i < sizeof C / sizeof C[0]; ++i) {
        pv_view *v = pv_new();
        assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "x", NULL), PV_OK);
        pv_text_ext te;
        pv_text_ext_reset(&te);
        te.white_space = C[i].ws;
        te.font_family = C[i].ff;
        pv_set_text_ext(v, &te);
        rd_doc *d = NULL;
        assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
        const rd_block *p = first_kind(d, RD_PARAGRAPH);
        assert_int_equal(p->white_space, C[i].want_ws);
        assert_int_equal(p->font_family, C[i].want_ff);
        rd_free(d);
        pv_free(v);
    }
}

/* text_overflow/word_break are presentation, gated by caps.css like nowrap. */
static void test_text_overflow_word_break_gated_by_css(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "clipped", NULL), PV_OK);
    pv_text_ext te;
    pv_text_ext_reset(&te);
    te.white_space = CSS_WS_NOWRAP;
    te.text_overflow = CSS_TO_ELLIPSIS;
    te.word_break = CSS_WB_BREAK;
    pv_set_text_ext(v, &te);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->text_overflow, 0);
    assert_int_equal(p->word_break, 0);
    rd_free(d);

    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->text_overflow, CSS_TO_ELLIPSIS);
    assert_int_equal(p->word_break, CSS_WB_BREAK);
    rd_free(d);

    pv_free(v);
}

/* 2026-07-10 batch: tab_size / direction / font_variant / list_style_pos travel
 * the same caps.css gate as the other text extensions (off by default; carried
 * to rd_block only when the user opts in via caps.css). Defaults: tab_size 0,
 * direction 0, font_variant 0, list_style_pos 0. */
static void test_text_ext_2026_07_10_batch_gated_by_css(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "smallcaps", NULL), PV_OK);
    pv_text_ext te;
    pv_text_ext_reset(&te);
    te.tab_size = 4;
    te.direction = CSS_DIR_RTL;
    te.font_variant = CSS_FV_SMALL_CAPS;
    te.list_style_pos = CSS_LP_INSIDE;
    pv_set_text_ext(v, &te);

    /* CSS off: every field is reset to the no-effect default. */
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->tab_size, 0);
    assert_int_equal(p->direction, 0);
    assert_int_equal(p->font_variant, 0);
    assert_int_equal(p->list_style_pos, 0);
    rd_free(d);

    /* CSS on: every field is carried. */
    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->tab_size, 4);
    assert_int_equal(p->direction, CSS_DIR_RTL);
    assert_int_equal(p->font_variant, CSS_FV_SMALL_CAPS);
    assert_int_equal(p->list_style_pos, CSS_LP_INSIDE);
    rd_free(d);

    pv_free(v);
}

/* 2026-07-10 wiring batch: image_rendering reaches RD_IMAGE only with caps.css
 * (presentation; it also needs caps.images to matter, but the gate is css). */
static void test_image_rendering_gated_on_image(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 1, "px",
                                     "https://example.com/p.png", 64, 64), PV_OK);
    pv_text_ext e;
    pv_text_ext_reset(&e);
    e.image_rendering = CSS_IR_PIXELATED;
    pv_set_text_ext(v, &e);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->image_rendering, 0);
    rd_free(d);

    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    img = first_kind(d, RD_IMAGE);
    assert_non_null(img);
    assert_int_equal(img->image_rendering, CSS_IR_PIXELATED);
    rd_free(d);

    pv_free(v);
}

/* 2026-07-10 wiring batch: caret_color reaches RD_INPUT only with caps.css. */
static void test_caret_color_gated_on_input(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_input(v, 0, 1, PV_IN_TEXT, "Search...",
                                     "q", "seed", "/search", 0, PV_METHOD_GET), PV_OK);
    pv_text_ext e;
    pv_text_ext_reset(&e);
    e.caret_color = 0x112233;
    pv_set_text_ext(v, &e);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *in = first_kind(d, RD_INPUT);
    assert_non_null(in);
    assert_int_equal(in->caret_color, -1);
    rd_free(d);

    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    in = first_kind(d, RD_INPUT);
    assert_non_null(in);
    assert_int_equal(in->caret_color, 0x112233);
    rd_free(d);

    pv_free(v);
}

/* --- form controls --- */

static void test_input_passthrough(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_input(v, 0, 1, PV_IN_TEXT, "Search...",
                                     "q", "seed", "/search", 0, PV_METHOD_GET), PV_OK);
    assert_int_equal(pv_append_input(v, 0, 0, PV_IN_SUBMIT, "Go",
                                     NULL, "Go", "/search", 0, PV_METHOD_GET), PV_OK);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);

    const rd_block *in = first_kind(d, RD_INPUT);
    assert_non_null(in);
    assert_int_equal(in->input_type, PV_IN_TEXT);
    assert_string_equal(in->text, "Search...");
    assert_string_equal(in->name, "q");
    assert_string_equal(in->value, "seed");
    assert_string_equal(in->href, "/search"); /* form action */
    assert_int_equal(in->form_id, 0);
    assert_int_equal(in->form_method, PV_METHOD_GET);

    /* The submit button is a second RD_INPUT in the same group. */
    int submits = 0;
    for (size_t i = 0; i < rd_count(d); ++i) {
        const rd_block *b = rd_at(d, i);
        if (b->kind == RD_INPUT && b->input_type == PV_IN_SUBMIT) {
            assert_int_equal(b->form_id, 0);
            submits++;
        }
    }
    assert_int_equal(submits, 1);

    rd_free(d);
    pv_free(v);
}

static void test_input_label_total(void **state) {
    (void)state;
    /* Every type has a stable label; an unknown value falls back to "field". */
    assert_string_equal(rd_input_label(PV_IN_TEXT), "text");
    assert_string_equal(rd_input_label(PV_IN_PASSWORD), "password");
    assert_string_equal(rd_input_label(PV_IN_SUBMIT), "submit");
    assert_string_equal(rd_input_label(PV_IN_HIDDEN), "hidden");
    assert_string_equal(rd_input_label(9999), "field");
    assert_string_equal(rd_kind_name(RD_INPUT), "input");
    assert_string_equal(rd_input_label(PV_IN_SUBMIT_BOX), "submit");
}

/* A control with no face is never laid out: a hidden field, and the proxy of a
 * submit <button> whose face is its own content box (spec/page_view.md). */
static void test_input_invisible(void **state) {
    (void)state;
    assert_true(rd_input_invisible(PV_IN_HIDDEN));
    assert_true(rd_input_invisible(PV_IN_SUBMIT_BOX));
    assert_false(rd_input_invisible(PV_IN_SUBMIT));
    assert_false(rd_input_invisible(PV_IN_TEXT));
    assert_false(rd_input_invisible(PV_IN_BUTTON));
}

/* The author flex/grid container annotation is structure, not styling: it is
 * carried regardless of caps.css (layout applies by default), with its params. */
static void test_container_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "item", NULL), PV_OK);
    pv_set_container(v, 0, BX_DISPLAY_FLEX, 12, FX_JUSTIFY_CENTER, 0, 0, -1, 0);

    /* CSS off: the container layout is still carried (decoupled from author CSS). */
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->cont_id, 0);
    assert_int_equal(p->cont_display, BX_DISPLAY_FLEX);
    assert_int_equal(p->cont_gap, 12);
    assert_int_equal(p->cont_justify, FX_JUSTIFY_CENTER);
    rd_free(d);

    /* CSS on: identical container layout (only author colors differ, tested above). */
    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->cont_id, 0);
    assert_int_equal(p->cont_display, BX_DISPLAY_FLEX);
    assert_int_equal(p->cont_gap, 12);
    assert_int_equal(p->cont_justify, FX_JUSTIFY_CENTER);
    rd_free(d);
    pv_free(v);
}

/* cont_item is structure like cont_*: carried with caps.css off, default -1. */
static void test_cont_item_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "frag", NULL), PV_OK);
    pv_set_container(v, 3, BX_DISPLAY_GRID, 0, FX_JUSTIFY_START, 1, 0, -1, 0);
    pv_set_cont_item(v, 7);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "bare", NULL), PV_OK);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    int saw_frag = 0, saw_bare = 0;
    for (size_t i = 0; i < rd_count(d); ++i) {
        const rd_block *b = rd_at(d, i);
        if (b->text == NULL) continue;
        if (strcmp(b->text, "frag") == 0) {
            assert_int_equal(b->cont_item, 7);
            saw_frag = 1;
        }
        if (strcmp(b->text, "bare") == 0) {
            assert_int_equal(b->cont_item, -1);
            saw_bare = 1;
        }
    }
    assert_true(saw_frag);
    assert_true(saw_bare);
    rd_free(d);
    pv_free(v);
}

/* Stage 3: the per-item flex values are structure like cont_* — carried with and
 * without caps.css — and a run without them keeps the unset sentinels. */
/* float.md: float_side/float_id/float_clear are layout structure, carried regardless of
 * caps.css; a run that never got pv_set_float keeps the unset defaults. */
static void test_float_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "col", NULL), PV_OK);
    pv_set_float(v, CSS_FLOAT_LEFT, 3, CSS_CLEAR_BOTH, 0, 0, 0, 0,
                 -1, 0, 0, 0, 0, 0);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "bare", NULL), PV_OK);

    for (int pass = 0; pass < 2; ++pass) {
        rdp_caps caps = rdp_caps_safe();
        caps.css = (pass == 1);   /* structure identical whether author CSS is on or off */
        rd_doc *d = NULL;
        assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
        const rd_block *p = first_kind(d, RD_PARAGRAPH);
        assert_non_null(p);
        assert_int_equal(p->float_side, CSS_FLOAT_LEFT);
        assert_int_equal(p->float_id, 3);
        assert_int_equal(p->float_clear, CSS_CLEAR_BOTH);
        assert_int_equal(p->float_oid, -1);   /* nearest IS outermost: old path */
        assert_int_equal(p->float_oside, 0);
        int saw_bare = 0;
        for (size_t i = 0; i < rd_count(d); ++i) {
            const rd_block *b = rd_at(d, i);
            if (b->text != NULL && strcmp(b->text, "bare") == 0) {
                assert_int_equal(b->float_side, 0);
                assert_int_equal(b->float_id, -1);
                assert_int_equal(b->float_clear, 0);
                saw_bare = 1;
            }
        }
        assert_true(saw_bare);
        rd_free(d);
    }
    pv_free(v);
}

static void test_flex_item_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "item", NULL), PV_OK);
    pv_set_container(v, 0, BX_DISPLAY_FLEX, 0, FX_JUSTIFY_START, 0, 0, -1, 0);
    pv_set_flex(v, 300, 0, 120, -2, CSS_FD_COLUMN, 0);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "bare", NULL), PV_OK);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->flex_grow, 300);
    assert_int_equal(p->flex_shrink, 0);
    assert_int_equal(p->flex_basis, 120);
    assert_int_equal(p->flex_order, -2);
    assert_int_equal(p->flex_direction, CSS_FD_COLUMN);
    /* The second block never got pv_set_flex: unset sentinels survive rd_build. */
    int saw_bare = 0;
    for (size_t i = 0; i < rd_count(d); ++i) {
        const rd_block *b = rd_at(d, i);
        if (b->text != NULL && strcmp(b->text, "bare") == 0) {
            assert_int_equal(b->flex_grow, -1);
            assert_int_equal(b->flex_shrink, -1);
            assert_int_equal(b->flex_basis, CSS_LEN_UNSET);
            assert_int_equal(b->flex_order, CSS_LEN_UNSET);
            assert_int_equal(b->flex_direction, CSS_FD_UNSET);
            saw_bare = 1;
        }
    }
    assert_true(saw_bare);
    rd_free(d);

    /* caps.css on: identical (structure is not gated). */
    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->flex_grow, 300);
    assert_int_equal(p->flex_basis, 120);
    assert_int_equal(p->flex_direction, CSS_FD_COLUMN);
    rd_free(d);
    pv_free(v);
}

/* flex-wrap / row-gap / align-items (CONTAINER) + align-self (ITEM) are structure
 * like the rest of the cont_ and flex_ fields: carried regardless of caps.css. */
static void test_flex_wrap_align_row_gap_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "item", NULL), PV_OK);
    pv_set_container(v, 0, BX_DISPLAY_FLEX, 10, FX_JUSTIFY_START, 0,
                     CSS_FW_WRAP, 25, CSS_AK_CENTER);
    pv_set_flex(v, -1, -1, CSS_LEN_UNSET, CSS_LEN_UNSET, 0, CSS_AK_END);

    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->cont_wrap, CSS_FW_WRAP);
    assert_int_equal(p->cont_row_gap, 25);
    assert_int_equal(p->cont_align_items, CSS_AK_CENTER);
    assert_int_equal(p->flex_align_self, CSS_AK_END);
    rd_free(d);

    /* caps.css on: identical (structure is not gated). */
    rdp_caps caps = rdp_caps_safe();
    caps.css = true;
    assert_int_equal(rd_build(v, caps, TOP, &d), RD_OK);
    p = first_kind(d, RD_PARAGRAPH);
    assert_non_null(p);
    assert_int_equal(p->cont_wrap, CSS_FW_WRAP);
    assert_int_equal(p->cont_row_gap, 25);
    assert_int_equal(p->cont_align_items, CSS_AK_CENTER);
    assert_int_equal(p->flex_align_self, CSS_AK_END);
    rd_free(d);
    pv_free(v);
}

static void test_heading_level_of_link(void **state) {
    (void)state;
    rd_block b;
    memset(&b, 0, sizeof b);
    assert_int_equal(rd_block_heading_level(NULL), 0);
    b.kind = RD_HEADING; b.heading_level = 3;
    assert_int_equal(rd_block_heading_level(&b), 3);
    b.heading_level = 0;  assert_int_equal(rd_block_heading_level(&b), 1);
    b.heading_level = 99; assert_int_equal(rd_block_heading_level(&b), 6);
    b.kind = RD_LINK; b.heading_level = 2;
    assert_int_equal(rd_block_heading_level(&b), 2);
    b.heading_level = 0;  assert_int_equal(rd_block_heading_level(&b), 0);
    b.kind = RD_PARAGRAPH; b.heading_level = 2;
    assert_int_equal(rd_block_heading_level(&b), 0);
}

static void test_block_tag_total(void **state) {
    (void)state;
    rd_block b;

    memset(&b, 0, sizeof b);
    b.kind = RD_HEADING;
    const char *want[6] = { "h1", "h2", "h3", "h4", "h5", "h6" };
    for (int lvl = 1; lvl <= 6; ++lvl) {
        b.heading_level = lvl;
        assert_string_equal(rd_block_tag(&b), want[lvl - 1]);
    }
    /* out-of-range heading levels clamp into h1..h6 */
    b.heading_level = 0;  assert_string_equal(rd_block_tag(&b), "h1");
    b.heading_level = 99; assert_string_equal(rd_block_tag(&b), "h6");

    memset(&b, 0, sizeof b);
    b.kind = RD_PARAGRAPH; assert_string_equal(rd_block_tag(&b), "p");
    b.kind = RD_LINK;      assert_string_equal(rd_block_tag(&b), "a");
    b.kind = RD_IMAGE;     assert_string_equal(rd_block_tag(&b), "img");

    memset(&b, 0, sizeof b);
    b.kind = RD_INPUT;
    b.input_type = PV_IN_TEXT;     assert_string_equal(rd_block_tag(&b), "input");
    b.input_type = PV_IN_TEXTAREA; assert_string_equal(rd_block_tag(&b), "textarea");
    b.input_type = PV_IN_SUBMIT;   assert_string_equal(rd_block_tag(&b), "button");
    b.input_type = PV_IN_BUTTON;   assert_string_equal(rd_block_tag(&b), "button");

    /* the user-agent notice has no HTML tag; a NULL block is NULL too */
    memset(&b, 0, sizeof b);
    b.kind = RD_NOTICE;
    assert_null(rd_block_tag(&b));
    assert_null(rd_block_tag(NULL));
}

/* Stage 0 keystone: node_id is structure, so it is copied regardless of the
 * caps.css gate (unlike block_id, which exists only when author styling is on). */
static void test_node_id_carried_by_default(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "hello", NULL), PV_OK);
    pv_set_node_id(v, 42);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal(rd_count(d), 1);
    assert_int_equal(rd_at(d, 0)->node_id, 42);
    rd_free(d);
    pv_free(v);
}

/* A form control is an element too: its node_id is the handle the GUI sends its
 * focus/input/change events to. Without it every listener on an <input> was deaf. */
static void test_node_id_carried_on_input(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_input(v, 0, 1, PV_IN_TEXT, "Find", "q", "", NULL, -1,
                                     PV_METHOD_GET), PV_OK);
    pv_set_node_id(v, 77);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *in = first_kind(d, RD_INPUT);
    assert_non_null(in);
    assert_int_equal(in->node_id, 77);
    rd_free(d);
    pv_free(v);
}

/* A replaced element (<img>, <canvas>) is an element too: page JS reads its geometry by this
 * handle (a WebGL canvas's clientWidth was 0 in the window, and get.webgl.org drew nothing). */
static void test_node_id_carried_on_image(void **state) {
    (void)state;
    pv_view *v = pv_new();
    assert_int_equal(pv_append_image(v, 0, 1, "Logo", "https://example.com/l.png", 200, 80), PV_OK);
    pv_set_node_id(v, 91);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    const rd_block *im = first_kind(d, RD_IMAGE);
    assert_non_null(im);
    assert_int_equal(im->node_id, 91);
    rd_free(d);
    pv_free(v);
}

/* Without author CSS a control still has the user agent's box, so it stays in its line; nothing of
 * the author's (here a red 40px padding, and a decorated wrapper) comes with it. */
static void test_control_keeps_ua_box_without_author_css(void **state) {
    (void)state;
    pv_view *v = pv_new();
    pv_box_def wrap, own, label;
    pv_ua_control_def(PV_IN_TEXT, 5, &wrap);
    pv_ua_control_def(PV_IN_SELECT, 7, &own);
    pv_ua_control_def(PV_IN_TEXT, 8, &label);
    own.parent_id = 0;
    own.bg_rgb = 0xff0000;
    own.pad_l = 40;
    label.parent_id = 1;
    assert_int_equal(pv_add_box_def(v, &wrap), PV_OK);
    assert_int_equal(pv_add_box_def(v, &own), PV_OK);
    assert_int_equal(pv_add_box_def(v, &label), PV_OK);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 1, "Pick", NULL), PV_OK);
    pv_set_block_id(v, 0);
    assert_int_equal(pv_append_input(v, 0, 0, PV_IN_SELECT, "", "q", "", NULL, -1, PV_METHOD_GET), PV_OK);
    pv_set_node_id(v, 7);
    pv_set_block_id(v, 1);
    pv_set_own_box(v, 1);
    assert_int_equal(pv_append(v, PV_TEXT, 0, 0, "deep", NULL), PV_OK);
    pv_set_block_id(v, 2);
    rd_doc *d = NULL;
    assert_int_equal(rd_build(v, rdp_caps_safe(), TOP, &d), RD_OK);
    assert_int_equal(rd_box_count(d), 1);
    const pv_box_def *b = rd_box_at(d, 0);
    assert_int_equal(b->parent_id, -1);
    assert_int_equal(b->node_id, 7);
    assert_int_equal(b->display, CSS_DISP_INLINE_BLOCK);
    assert_int_equal(b->pad_l, 5);
    assert_int_equal(b->bg_rgb, 0xe9e9ed);
    assert_int_equal(rd_at(d, 0)->block_id, -1);
    assert_int_equal(rd_at(d, 1)->block_id, 0);
    assert_int_equal(rd_at(d, 1)->own_box_id, 0);
    assert_int_equal(rd_at(d, 2)->block_id, 0);
    rd_free(d);
    pv_free(v);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_control_keeps_ua_box_without_author_css),
        cmocka_unit_test(test_node_id_carried_on_input),
        cmocka_unit_test(test_node_id_carried_on_image),
        cmocka_unit_test(test_build_null_out),
        cmocka_unit_test(test_frame_scheme_is_never_fetched_and_gated_by_images),
        cmocka_unit_test(test_container_carried_by_default),
        cmocka_unit_test(test_cont_item_carried_by_default),
        cmocka_unit_test(test_flex_item_carried_by_default),
        cmocka_unit_test(test_flex_wrap_align_row_gap_carried_by_default),
        cmocka_unit_test(test_float_carried_by_default),
        cmocka_unit_test(test_block_tag_total),
        cmocka_unit_test(test_build_null_view_is_empty),
        cmocka_unit_test(test_heading_paragraph_link),
        cmocka_unit_test(test_emphasis_propagates),
        cmocka_unit_test(test_image_off_emits_notice_and_blocked),
        cmocka_unit_test(test_no_images_no_notice),
        cmocka_unit_test(test_image_on_allows_normal),
        cmocka_unit_test(test_image_on_resolves_relative_src),
        cmocka_unit_test(test_image_on_resolves_doc_relative_src),
        cmocka_unit_test(test_image_on_blocks_tracker),
        cmocka_unit_test(test_image_on_blocks_non_https),
        cmocka_unit_test(test_image_on_local_top_fails_closed),
        cmocka_unit_test(test_image_data_url_allowed_remote_top),
        cmocka_unit_test(test_image_data_url_allowed_no_top),
        cmocka_unit_test(test_image_data_url_disabled_by_default),
        cmocka_unit_test(test_image_data_url_percent_encoded_allowed),
        cmocka_unit_test(test_href_sanitised),
        cmocka_unit_test(test_kind_name_total),
        cmocka_unit_test(test_image_label_total),
        cmocka_unit_test(test_author_color_gated_by_css),
        cmocka_unit_test(test_code_keeps_its_shape_without_css),
        cmocka_unit_test(test_text_overflow_word_break_gated_by_css),
        cmocka_unit_test(test_text_ext_2026_07_10_batch_gated_by_css),
        cmocka_unit_test(test_image_rendering_gated_on_image),
        cmocka_unit_test(test_caret_color_gated_on_input),
        cmocka_unit_test(test_input_passthrough),
        cmocka_unit_test(test_input_label_total),
        cmocka_unit_test(test_input_invisible),
        cmocka_unit_test(test_node_id_carried_by_default),
        cmocka_unit_test(test_heading_level_of_link),
        cmocka_unit_test(test_free_null_and_double),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
