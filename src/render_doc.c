/*
 * render_doc — implementation: pure, I/O-free transform from an inert page_view
 * display list (plus render capabilities) into a flat, paint-ready block list.
 *
 * No network, no backend types, no global state. Every string copied into the
 * document is normalised to valid UTF-8 so the presentation layer (cairo, which
 * rejects invalid UTF-8) can never be poisoned by a hostile or legacy-encoded
 * page. Image blocks carry the render_policy decision; the tracking warning is
 * prepended whenever the page declares images while the capability is off.
 */

#include "req_meta.h"
#include "render_doc.h"

#include "box_style.h"
#include "css.h"
#include "data_url.h"
#include "url.h"
#include "util.h"

#include <stdlib.h>
#include <string.h>

/* UTF-8 sanitisation, kept local so render_doc stays self-contained (matching
 * the convention in browser.c and page_view.c). Output is never longer than the
 * input. */


static char *utf8_sanitized_dup(const char *s) {
    if (s == NULL) return NULL;
    size_t n = strlen(s);
    if (n == (size_t)-1) return NULL;
    char *d = (char *)malloc(n + 1);
    if (d == NULL) return NULL;
    size_t i = 0, o = 0;
    while (i < n) {
        unsigned char c = (unsigned char)s[i];
        size_t L = utf8_seq_len(c);
        int ok = (L >= 1 && i + L <= n);
        for (size_t k = 1; ok && k < L; ++k) {
            if (((unsigned char)s[i + k] & 0xC0) != 0x80) ok = 0;
        }
        if (ok && L == 3 && c == 0xE0 && (unsigned char)s[i + 1] < 0xA0) ok = 0;
        if (ok && L == 3 && c == 0xED && (unsigned char)s[i + 1] > 0x9F) ok = 0;
        if (ok && L == 4 && c == 0xF0 && (unsigned char)s[i + 1] < 0x90) ok = 0;
        if (ok && L == 4 && c == 0xF4 && (unsigned char)s[i + 1] > 0x8F) ok = 0;
        if (ok) {
            for (size_t k = 0; k < L; ++k) d[o++] = s[i + k];
            i += L;
        } else {
            d[o++] = '?';
            i += 1;
        }
    }
    d[o] = '\0';
    return d;
}

/* Appends one block, taking owned copies of text (required) and href (optional).
 * Returns 0 on success, -1 on allocation failure (the doc is left consistent). */
static int rd_push(rd_doc *d, rd_kind kind, int heading_level, int block_break,
                   const char *text, const char *href, rdp_img_decision dec,
                   int fg_rgb, int bg_rgb) {
    if (d->count == d->cap) {
        size_t ncap = d->cap ? d->cap * 2 : 16;
        rd_block *grown = (rd_block *)realloc(d->blocks, ncap * sizeof *grown);
        if (grown == NULL) return -1;
        d->blocks = grown;
        d->cap = ncap;
    }

    char *t = utf8_sanitized_dup(text != NULL ? text : "");
    if (t == NULL) return -1;
    char *h = NULL;
    if (href != NULL) {
        h = utf8_sanitized_dup(href);
        if (h == NULL) { free(t); return -1; }
    }

    rd_block *b = &d->blocks[d->count++];
    b->kind = kind;
    b->heading_level = heading_level;
    b->bold = 0;
    b->italic = 0;
    b->indent = 0;
    b->block_break = block_break;
    b->text = t;
    b->href = h;
    b->img_decision = dec;
    b->poster_src = NULL;
    b->video_w = -1;
    b->video_h = -1;
    b->fg_rgb = fg_rgb;
    b->bg_rgb = bg_rgb;
    b->text_align = 0;
    b->font_scale = 0;
    b->font_abs = 0;
    b->line_scale = 0;
    b->text_decoration = -1;
    b->text_decoration_color = -1;
    b->text_decoration_style = 0;
    b->text_decoration_thickness = -1;
    b->text_underline_offset = CSS_LEN_UNSET;
    b->font_family = 0;
    b->fontface = 0u;
    b->font_list = NULL;
    b->text_transform = 0;
    b->letter_spacing = PV_LEN_UNSET;
    b->word_spacing = PV_LEN_UNSET;
    b->rel_dx = 0; b->rel_dy = 0;
    b->shadow_dx = 0;
    b->shadow_dy = 0;
    b->shadow_color = -1;
    b->opacity = -1;
    b->valign = 0;
    b->text_indent = PV_LEN_UNSET;
    b->white_space = 0;
    b->text_balance = 0;
    b->unselectable = 0;
    /* 2026-07-10 batch (text-ext): tab_size, direction, font_variant, list_style_pos.
     * All gated by caps.css downstream like the rest of the text extensions. */
    b->tab_size = 0;
    b->direction = 0;
    b->font_variant = 0;
    b->list_style_pos = 0;
    b->marker_len = 0;
    b->marker_rgb = -1;
    b->text_overflow = 0;
    b->word_break = 0;
    b->visibility = 0;
    /* 2026-07-10 wiring batch (image-rendering on RD_IMAGE, caret-color on
     * RD_INPUT), gated by caps.css downstream like the rest. */
    b->image_rendering = 0;
    b->caret_color = -1;
    b->object_fit = 0;
    b->object_pos = 0;
    b->grad_text_n = 0;
    b->grad_text_angle = 0;
    for (int gt = 0; gt < 4; ++gt) b->grad_text_c[gt] = -1;
    b->cont_id = -1;
    b->cont_display = 0;
    b->cont_gap = 0;
    b->cont_justify = 0;
    b->cont_cols = 0;
    b->cont_box_id = -1;
    for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) b->cont_col_w[gk] = 0;
    b->grid_span = 0;
    b->row_span = 0;
    b->grid_row_start = -1;
    b->grid_col_start = -1;
    b->flex_grow = -1;
    b->flex_shrink = -1;
    b->flex_basis = CSS_LEN_UNSET;
    b->flex_order = CSS_LEN_UNSET;
    b->flex_direction = 0;
    b->cont_item = -1;
    b->cont_wrap = 0;
    b->cont_row_gap = -1;
    b->cont_align_items = 0;
    b->flex_align_self = 0;
    b->flex_mauto = 0;
    b->float_side = 0;
    b->float_id = -1;
    b->float_clear = 0;
    b->clear_before = 0;
    b->strut_fs = 0; b->strut_lh = 0; b->strut_family = PV_STRUT_OWN_FONT; b->strut_face = 0u;
    b->float_ml = 0;
    b->float_ml_pct = 0;
    b->float_mr = 0;
    b->float_mr_pct = 0;
    b->float_w = 0;
    b->float_w_pct = 0;
    b->float_box = -1;
    b->float_ow = 0;
    b->float_ow_pct = 0;
    b->float_obox = -1;
    b->float_oid = -1;
    b->float_oside = 0;
    b->float_oml = 0;
    b->float_oml_pct = 0;
    b->float_omr = 0;
    b->float_omr_pct = 0;
    b->box_l = 0;
    b->box_r = 0;
    b->box_w = 0;
    b->box_center = 0;
    b->box_mt = PV_LEN_UNSET;
    b->box_mb = PV_LEN_UNSET;
    b->box_w_pct = 0;
    b->media = 0;
    b->img_h_css = 0;
    b->img_inline = 0;
    b->img_lazy = 0;
    b->img_rp = 0;
    b->img_strut = 0;
    b->box_mw = 0;
    b->box_mw_pct = 0;
    b->box_l_pct = 0;
    b->box_r_pct = 0;
    b->box_mt_pct = 0;
    b->box_mb_pct = 0;
    b->ua_tag = BX_UA_NONE;
    b->node_id = DOM_NODE_NONE;
    b->oof = 0;
    b->br_line = 0;
    b->block_node = DOM_NODE_NONE;
    b->justify_self = CSS_AK_UNSET;
    b->block_id = -1;
    b->own_box_id = -1;
    b->input_type = 0;
    b->name = NULL;
    b->value = NULL;
    b->form_id = -1;
    b->form_method = 0;
    b->checked = -1;
    b->select_opts = NULL;
    b->ph_color = PV_PH_THEME;
    b->ctl_cols = 0; b->ctl_rows = 0;
    b->ctl_bare = 0;
    b->ctl_dark = 0;
    b->ctl_lock = 0;
    b->bg_inline = 0;
    return 0;
}

/* The author font of a run (size, family bucket, @font-face, named list). The caller has
 * already checked caps.css. Returns 0, or -1 on allocation failure. */
static int rd_copy_font(rd_block *lb, const pv_run *r) {
    lb->font_scale = (r->font_scale > 0) ? r->font_scale : 0;
    lb->font_abs = (r->font_scale > 0) ? r->font_abs : 0;
    lb->font_family = r->font_family;
    lb->strut_fs = r->strut_fs;
    lb->strut_lh = r->strut_lh;
    lb->strut_family = r->strut_family;
    lb->strut_face = r->strut_face;
    lb->fontface = r->fontface;
    if (r->font_list == NULL || lb->font_list != NULL) return 0;
    lb->font_list = utf8_sanitized_dup(r->font_list);
    return (lb->font_list != NULL) ? 0 : -1;
}

/* Where a run sits in its flex/grid containers and floats: page structure, the same for text and for
 * replaced runs, never gated by caps.css. */
static void copy_structure(rd_block *lb, const pv_run *r) {
    lb->cont_id = r->cont_id;
    lb->cont_display = r->cont_display;
    lb->cont_gap = r->cont_gap;
    lb->cont_justify = r->cont_justify;
    lb->cont_cols = r->cont_cols;
    lb->cont_rows = r->cont_rows;
    lb->cont_box_id = r->cont_box_id;
    for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
        lb->cont_col_w[gk] = r->cont_col_w[gk];
    lb->grid_span = r->grid_span;
    lb->row_span = r->row_span;
    lb->grid_row_start = r->grid_row_start;
    lb->grid_col_start = r->grid_col_start;
    /* Stage 3: flex per-item values are layout structure like cont_*, so they
     * are carried regardless of caps.css. */
    lb->flex_grow = r->flex_grow;
    lb->flex_shrink = r->flex_shrink;
    lb->flex_basis = r->flex_basis;
    lb->flex_order = r->flex_order;
    lb->flex_direction = r->flex_direction;
    lb->cont_item = r->cont_item;
    lb->cont_wrap = r->cont_wrap;
    lb->cont_row_gap = r->cont_row_gap;
    lb->cont_align_items = r->cont_align_items;
    lb->flex_align_self = r->flex_align_self;
    lb->flex_mauto = r->flex_mauto;
    /* Float layout is structure like cont_*, carried regardless of caps.css. */
    lb->float_side = r->float_side;
    lb->float_id = r->float_id;
    lb->float_clear = r->float_clear;
    lb->clear_before = r->clear_before;
    /* Founder margins likewise: structure, never gated. */
    lb->float_ml = r->float_ml;
    lb->float_ml_pct = r->float_ml_pct;
    lb->float_mr = r->float_mr;
    lb->float_mr_pct = r->float_mr_pct;
    lb->float_w = r->float_w;
    lb->float_w_pct = r->float_w_pct;
    lb->float_box = r->float_box;
    lb->float_ow = r->float_ow;
    lb->float_ow_pct = r->float_ow_pct;
    lb->float_obox = r->float_obox;
    /* Outermost founder likewise: structure, never gated. */
    lb->float_oid = r->float_oid;
    lb->float_oside = r->float_oside;
    lb->float_oml = r->float_oml;
    lb->float_oml_pct = r->float_oml_pct;
    lb->float_omr = r->float_omr;
    lb->float_omr_pct = r->float_omr_pct;
    lb->justify_self = r->justify_self;
}

/* Appends an RD_INPUT block, copying text (placeholder/label), the form action
 * (href), and the control name/value. Returns 0, or -1 on allocation failure. */
static int rd_push_input(rd_doc *d, int block_break, const pv_run *r) {
    if (rd_push(d, RD_INPUT, 0, block_break, r->text, r->href, RDP_IMG_ALLOW, -1, -1) != 0)
        return -1;
    rd_block *b = &d->blocks[d->count - 1];
    b->input_type = r->input_type;
    b->form_id = r->form_id;
    b->form_method = r->form_method;
    if (r->name != NULL) {
        b->name = utf8_sanitized_dup(r->name);
        if (b->name == NULL) return -1;
    }
    if (r->value != NULL) {
        b->value = utf8_sanitized_dup(r->value);
        if (b->value == NULL) return -1;
    }
    b->checked = r->checked;
    /* Structure, like a text run's: the handle the GUI sends the control's events to. */
    b->node_id = r->node_id;
    b->own_box_id = r->own_box_id;   /* the control's own decoration (native-chrome test) */
    if (r->select_opts != NULL) {
        b->select_opts = utf8_sanitized_dup(r->select_opts);
        if (b->select_opts == NULL) return -1;
    }
    return 0;
}

/* Resolves raw_src (possibly relative, or a data: URI) against top_level_url and
 * judges it under the exact same policy an <img> already goes through: a data:
 * URI is judged in place (never resolved, never touches the network either way);
 * a file:// page confines a relative source to its own document subtree (no
 * escaping "../", no absolute/foreign-scheme read); everything else resolves as
 * https and is judged by rdp_image_decision (caps.images, tracker heuristics,
 * scheme/host checks). resolved must be at least URL_MAX_LEN+1 bytes; *out_url
 * is set to either raw_src or resolved. Shared by the PV_IMAGE run case and the
 * box background-image case below (2026-07-16) so the two can never drift into
 * different gates for what is, from a network-trust standpoint, the identical
 * operation -- a CSS `background-image: url(...)` is not a lesser-trusted or
 * differently-trusted fetch than an `<img src>`. */
static rdp_img_decision resolve_image_decision(rdp_caps caps, const char *top_level_url,
                                                const char *raw_src, int w, int h,
                                                char *resolved, size_t resolved_cap,
                                                const char **out_url) {
    *out_url = raw_src;
    /* A live frame is painted from its own document, never fetched: no resolution, no tracker
     * heuristic, and with images off it stays blocked like any other replaced element. */
    if (raw_src != NULL && strncmp(raw_src, PV_FRAME_SCHEME, sizeof PV_FRAME_SCHEME - 1) == 0)
        return caps.images ? RDP_IMG_ALLOW : RDP_IMG_BLOCK_DISABLED;
    /* A scripted canvas is pixels the page drew in the worker, carried by the view: nothing to
     * fetch, so no image policy applies (spec/js_canvas.md 4). */
    if (pv_canvas_src_node(raw_src) >= 0) return RDP_IMG_ALLOW;
    if (raw_src != NULL && du_is_data_url(raw_src))
        return rdp_image_decision(caps, top_level_url, raw_src, w, h);
    if (top_level_url != NULL && url_is_file(top_level_url)) {
        if (!caps.images) return RDP_IMG_BLOCK_DISABLED;
        if (raw_src != NULL &&
            url_resolve_file(top_level_url, raw_src, resolved, resolved_cap) == URL_OK) {
            *out_url = resolved;
            return rdp_is_tracking_pixel(w, h) ? RDP_IMG_BLOCK_TRACKER : RDP_IMG_ALLOW;
        }
        return RDP_IMG_BLOCK_SCHEME;
    }
    if (top_level_url != NULL && raw_src != NULL
        && url_resolve_page(top_level_url, raw_src, resolved, resolved_cap) == URL_OK)
        *out_url = resolved;
    /* An extension's own page shows what its package holds: no network, so nothing to track. The
     * parent serves it, and only from that page's own package (spec/ext_pages.md). */
    if (url_is_extension(top_level_url) && url_is_extension(*out_url))
        return caps.images ? RDP_IMG_ALLOW : RDP_IMG_BLOCK_DISABLED;
    return rdp_image_decision(caps, top_level_url, *out_url, w, h);
}

/* Resolves a box's raw author-CSS image URL (background-image layer or mask-image) in
 * place against the page origin and gates it under the EXACT policy of an <img>
 * (resolve_image_decision: caps.images, tracker heuristics, file:// confinement,
 * scheme checks). Anything short of RDP_IMG_ALLOW clears the field, so the GUI never
 * sees a URL for a blocked image and structurally cannot fetch it; a resolved URL
 * that would not fit is cleared too (never truncated-and-fetched). */
static void gate_box_image_url(rdp_caps caps, const char *top_level_url, const rd_doc *d, char *url, size_t cap) {
    if (url[0] == '\0') return;
    if (dr_is_ref(url)) {      /* judged by what it names, which stays beside the document */
        const char *data = dr_find(d->canv != NULL ? &d->canv->data : NULL, url);
        if (data == NULL || rdp_image_decision(caps, top_level_url, data, -1, -1) != RDP_IMG_ALLOW) url[0] = '\0';
        return;
    }
    char resolved[URL_MAX_LEN + 1] = "";
    const char *img_url = NULL;
    rdp_img_decision dec = resolve_image_decision(caps, top_level_url, url, -1, -1,
                                                  resolved, sizeof resolved, &img_url);
    size_t ulen = (dec == RDP_IMG_ALLOW && img_url != NULL) ? strlen(img_url) : cap;
    if (ulen >= cap) { url[0] = '\0'; return; }
    memmove(url, img_url, ulen + 1);
}

/* Keeps box i of the view as the user agent alone draws it. */
static void ua_box_keep(pv_input_type type, const pv_view *view, size_t i, int *map, pv_box_def *def, size_t *made) {
    pv_ua_control_def(type, pv_box_at(view, i)->node_id, &def[*made]);
    map[i] = (int)(*made)++;
}

/* The controls of a page rendered without author CSS (spec/page_view.md "Controles sin CSS de
 * autor"): each keeps the box of the user agent's own sheet, so a field, a list and a button stay
 * atoms of their line. The author's boxes do not exist here; every index of the view's box table a
 * block still carries is turned into that control's box, or none. */
static int ua_controls(rd_doc *d, const pv_view *view) {
    size_t n = pv_count(view), nb = pv_box_count(view), made = 0;
    if (nb == 0) return 0;
    int *map = (int *)malloc(nb * sizeof *map);
    pv_box_def *def = (pv_box_def *)calloc(nb, sizeof *def);
    if (map == NULL || def == NULL) { free(map); free(def); return -1; }
    for (size_t i = 0; i < nb; ++i) map[i] = -1;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(view, i);
        if (r->kind != PV_INPUT) continue;
        size_t bi = (r->own_box_id >= 0) ? (size_t)r->own_box_id : nb;
        /* The proxy of a <button> has no box of its own: the button's is found by its element. */
        if (r->input_type == PV_IN_SUBMIT_BOX && r->node_id != DOM_NODE_NONE)
            for (bi = 0; bi < nb && pv_box_at(view, bi)->node_id != r->node_id;) ++bi;
        if (bi < nb && map[bi] < 0) ua_box_keep((pv_input_type)r->input_type, view, bi, map, def, &made);
    }
    for (size_t i = 0; i < nb; ++i)        /* a <button> outside any form has no run of its own */
        if (map[i] < 0 && pv_box_at(view, i)->vcenter) ua_box_keep(PV_IN_SUBMIT_BOX, view, i, map, def, &made);
    for (size_t i = 0; i < nb; ++i) {      /* a list keeps its indent, or its markers fall off the page */
        const pv_box_def *u = pv_box_at(view, i);
        if (map[i] >= 0 || u->ua_flow == 0) continue;
        pv_ua_flow_def(u->ua_flow, u->node_id, &def[made]);
        map[i] = (int)made++;
    }
    /* A <button> in a <p>: the paragraph's margins are the paragraph's box's, not the label's. */
    for (size_t i = 0; i < nb; ++i) {
        if (map[i] < 0 || !def[map[i]].vcenter) continue;
        int up = pv_box_at(view, i)->parent_id;
        while (up >= 0 && (size_t)up < nb && pv_box_at(view, (size_t)up)->display == CSS_DISP_INLINE) up = pv_box_at(view, (size_t)up)->parent_id;
        if (up < 0 || (size_t)up >= nb || map[up] >= 0) continue;
        const pv_box_def *u = pv_box_at(view, (size_t)up);
        const bx_box ua = bx_block_ua_box(0, 0, (bx_ua_tag)u->ua_tag);
        if (ua.margin.top <= 0.0 && ua.margin.bottom <= 0.0) continue;
        ua_box_keep(PV_IN_HIDDEN, view, (size_t)up, map, def, &made);
        def[map[up]].ua_tag = u->ua_tag;
        def[map[up]].font_px = u->font_px;
    }
    /* A float holding a control is laid out in its founder's box: that one stays too, bare. */
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(view, i);
        if (r->block_id < 0 || (size_t)r->block_id >= nb || map[r->block_id] < 0) continue;
        const int founder[2] = { r->float_id >= 0 ? r->float_box : -1, r->float_oid >= 0 ? r->float_obox : -1 };
        for (int k = 0; k < 2; ++k)
            if (founder[k] >= 0 && (size_t)founder[k] < nb && map[founder[k]] < 0)
                ua_box_keep(PV_IN_HIDDEN, view, (size_t)founder[k], map, def, &made);
    }
    /* Every other box is its nearest kept ancestor's content (a button's label, however deep). */
    int *kept = (int *)malloc(nb * sizeof *kept);
    if (kept == NULL) { free(map); free(def); return -1; }
    memcpy(kept, map, nb * sizeof *kept);
    for (size_t i = 0; i < nb; ++i) {
        int up = pv_box_at(view, i)->parent_id;
        for (size_t hop = 0; up >= 0 && (size_t)up < nb && kept[up] < 0 && hop < nb; ++hop) up = pv_box_at(view, (size_t)up)->parent_id;
        int above = (up >= 0 && (size_t)up < nb) ? kept[up] : -1;
        if (kept[i] < 0) map[i] = above;
        else def[kept[i]].parent_id = above;
    }
    free(kept);
#define UA_BOX(id) ((id) >= 0 && (size_t)(id) < nb ? map[id] : -1)
    for (size_t i = 0; i < d->count; ++i) {
        rd_block *b = &d->blocks[i];
        b->cont_box_id = UA_BOX(b->cont_box_id);
        b->float_box = UA_BOX(b->float_box);
        b->float_obox = UA_BOX(b->float_obox);
        b->own_box_id = -1;
    }
    for (size_t i = 0; i < d->ncont; ++i) {
        d->conts[i].box_id = UA_BOX(d->conts[i].box_id);
        d->conts[i].outer_box = 0;               /* the box it named may be gone: ask the runs */
    }
    /* A notice block at the head has no run of its own. */
    size_t skip = d->count - n;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(view, i);
        rd_block *b = &d->blocks[skip + i];
        b->block_id = UA_BOX(r->block_id);
        int face = b->block_id >= 0 && def[b->block_id].display == CSS_DISP_INLINE_BLOCK;
        if (face) {
            b->fg_rgb = RD_UA_CONTROL_INK;                      /* its face is light in every theme */
            b->box_mt = b->box_mb = 0;
        }
        if (r->kind == PV_INPUT) {
            b->own_box_id = UA_BOX(r->own_box_id);
            b->ctl_cols = r->ctl_cols;                          /* size, cols, rows: markup, not style */
            b->ctl_rows = r->ctl_rows;
        } else if (face && (b->kind == RD_PARAGRAPH || b->kind == RD_LINK)) {
            b->font_scale = RD_UA_CONTROL_FONT;
            b->font_abs = 1;
        }
    }
#undef UA_BOX
    free(map);
    if (made == 0) { free(def); return 0; }
    d->boxes = def;
    d->nbox = made;
    d->boxcap = nb;
    return 0;
}

rd_status rd_build(const pv_view *view, rdp_caps caps,
                   const char *top_level_url, rd_doc **out) {
    if (out == NULL) return RD_ERR_NULL_ARG;
    *out = NULL;

    rd_doc *d = (rd_doc *)calloc(1, sizeof *d);
    if (d == NULL) return RD_ERR_OOM;

    d->canvas_bg = (view != NULL && caps.css) ? view->canvas_bg : -1;
    d->html_max_width = (view != NULL) ? view->html_max_width : -1;
    d->html_margin_top = (view != NULL) ? view->html_margin_top : 0;
    /* Without author CSS the body has no box of its own to hold a margin it declared. */
    for (int k = 0; k < 4; ++k) d->root_m[k] = !caps.css ? PV_UA_BODY_MARGIN : (view != NULL) ? view->root_m[k] : 0;
    d->html_center = (view != NULL) ? view->html_center : 0;
    d->scroll_smooth = (view != NULL) ? view->scroll_smooth : 0;
    d->scroll_pad_top = (view != NULL) ? (double)view->scroll_pad_top : 0.0;
    d->scroll_pad_bottom = (view != NULL) ? (double)view->scroll_pad_bottom : 0.0;
    d->author_css = caps.css ? 1 : 0;
    if (pv_canvas_count(view) > 0 || (view != NULL && (view->links.n > 0 || view->links.nblank > 0 || view->links.npolicy > 0 || view->data.n > 0 || view->motion.nnode > 0))) {
        d->canv = pv_new();
        if (d->canv != NULL) (void)pv_links_copy(&d->canv->links, &view->links);
        if (d->canv != NULL) (void)cmo_table_copy(&d->canv->motion, &view->motion);
        for (size_t i = 0; d->canv != NULL && i < view->data.n; ++i)
            (void)dr_add(&d->canv->data, view->data.v[i].url, view->data.v[i].len);
        for (size_t i = 0; d->canv != NULL && i < pv_canvas_count(view); ++i) {
            const pv_canvas *c = pv_canvas_at(view, i);
            (void)pv_canvas_add(d->canv, c->node, c->w, c->h, c->data);
        }
    }

    size_t n = pv_count(view);
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(view, i);
        if (r->kind != PV_IMAGE) continue;
        /* A frame and a canvas are boxes of the page itself: nothing remote to warn about. */
        if (r->href != NULL && (strncmp(r->href, PV_FRAME_SCHEME, sizeof PV_FRAME_SCHEME - 1) == 0 ||
                                pv_canvas_src_node(r->href) >= 0)) continue;
        d->has_images = 1;
        break;
    }
    /* A CSS background-image counts too, but only when author CSS itself would be
     * honored (caps.css off means no box decoration renders at all, so there is
     * nothing to warn about from a background-image specifically). */
    if (!d->has_images && caps.css) {
        size_t nb0 = pv_box_count(view);
        for (size_t i = 0; i < nb0; ++i) {
            const pv_box_def *bx = pv_box_at(view, i);
            if (bx != NULL && (bx->bg_image_url[0] != '\0' || bx->bg_image_url2[0] != '\0' ||
                               bx->mask_url[0] != '\0'))
            { d->has_images = 1; break; }
        }
    }

    /* The user is always told when a page wants to load images while the
     * capability is off (the default). */
    if (d->has_images && !caps.images) {
        if (rd_push(d, RD_NOTICE, 0, 1, rdp_images_warning(), NULL, RDP_IMG_ALLOW, -1, -1) != 0) {
            rd_free(d);
            return RD_ERR_OOM;
        }
    }

    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(view, i);
        /* Author colors are presentation: applied only when author CSS is enabled
         * (Privacy/Secure by Default off). Inline text color reveals nothing to the
         * network, so it is safe to honor once the user opts in. */
        int fg = (caps.css && r->fg_rgb >= 0) ? r->fg_rgb : -1;
        int bg = (caps.css && r->bg_rgb >= 0) ? r->bg_rgb : -1;
        int rc;
        switch (r->kind) {
            case PV_VIDEO: {
                /* Resolve the video src against the page URL (same as images). The
                 * video is not fetched here -- the orchestrator decides playback. */
                char resolved[URL_MAX_LEN + 1] = "";
                const char *vid_url = r->src;
                if (top_level_url != NULL && r->src != NULL
                    && url_resolve_page(top_level_url, r->src, resolved,
                                         sizeof resolved) == URL_OK) {
                    vid_url = resolved;
                }
                const char *poster_url = r->poster_src;
                char presolved[URL_MAX_LEN + 1] = "";
                if (top_level_url != NULL && r->poster_src != NULL
                    && url_resolve_page(top_level_url, r->poster_src, presolved,
                                         sizeof presolved) == URL_OK) {
                    poster_url = presolved;
                }
                rc = rd_push(d, RD_VIDEO, 0, r->block_break, r->text,
                             vid_url, RDP_IMG_ALLOW, -1, -1);
                if (rc == 0 && d->count > 0) {
                    rd_block *vb = &d->blocks[d->count - 1];
                    vb->video_w = r->img_w;
                    vb->video_h = r->img_h;
                    vb->img_h_css = r->img_h_css;
                    vb->media = r->media;
                    if (poster_url != NULL) {
                        vb->poster_src = utf8_sanitized_dup(poster_url);
                        if (vb->poster_src == NULL) {
                            rd_free(d); return RD_ERR_OOM;
                        }
                    }
                }
                break;
            }
            case PV_IMAGE: {
                /* Resolve a (possibly relative) image src against the page URL before
                 * judging it: a relative "/logo.png" is NOT an invalid URL, it resolves
                 * against the top-level document. The policy decision and the later
                 * fetch must both act on the real absolute URL, or every relative image
                 * (the common case) would be blocked as "invalid URL". */
                char resolved[URL_MAX_LEN + 1] = "";
                const char *img_url;
                rdp_img_decision dec = resolve_image_decision(caps, top_level_url, r->src,
                                                               r->img_w, r->img_h,
                                                               resolved, sizeof resolved,
                                                               &img_url);
                rc = rd_push(d, RD_IMAGE, 0, r->block_break, r->text, img_url, dec, fg, -1);
                if (rc == 0 && d->count > 0) {
                    /* The DECLARED <img width height> ride the block: a browser
                     * lays an image out at the size the markup asked for, not at
                     * whatever the decoded bitmap happens to be (a 1024px logo
                     * tagged width="180" must paint 180 wide, as Firefox does). */
                    rd_block *ib = &d->blocks[d->count - 1];
                    ib->video_w = r->img_w;
                    ib->video_h = r->img_h;
                    ib->img_h_css = r->img_h_css;
                    ib->img_inline = r->img_inline;
                    ib->img_lazy = r->img_lazy;
                    ib->img_rp = pv_links_policy(&view->links, 1, r->src);
                    d->own_rp |= ib->img_rp != 0;
                }
                break;
            }
            case PV_SVG: {
                /* Inline SVG is CONTENT, not a resource: the markup travels as-is
                 * and svg_render parses it at paint time under fixed bounds. There
                 * is no URL to resolve and no fetch to gate, so unlike PV_IMAGE it
                 * carries no image decision and no caps.images check
                 * (spec/svg_render.md §1). */
                rc = rd_push(d, RD_SVG, 0, r->block_break, r->text, NULL,
                             caps.images ? RDP_IMG_ALLOW : RDP_IMG_BLOCK_DISABLED, fg, bg);   /* of its embedded pictures */
                if (rc == 0 && d->count > 0) {
                    rd_block *sb = &d->blocks[d->count - 1];
                    sb->video_w = r->img_w;
                    sb->video_h = r->img_h;
                }
                break;
            }
            case PV_INPUT:
                rc = rd_push_input(d, r->block_break, r);
                if (rc == 0) d->blocks[d->count - 1].ctl_lock = r->ctl_lock;
                /* ::placeholder is author presentation: caps.css-gated. */
                if (rc == 0 && caps.css) {
                    d->blocks[d->count - 1].ph_color = r->ph_color;
                    d->blocks[d->count - 1].ctl_cols = r->ctl_cols;
                    d->blocks[d->count - 1].ctl_rows = r->ctl_rows;
                    d->blocks[d->count - 1].ctl_bare = r->ctl_bare;
                    d->blocks[d->count - 1].ctl_dark = r->ctl_dark;
                    d->blocks[d->count - 1].bold = r->bold;
                    d->blocks[d->count - 1].italic = r->italic;
                    d->blocks[d->count - 1].fg_rgb = r->fg_rgb;
                    d->blocks[d->count - 1].text_align = r->text_align;
                    rc = rd_copy_font(&d->blocks[d->count - 1], r);
                }
                break;
            case PV_LINK:
                rc = rd_push(d, RD_LINK, r->heading, r->block_break, r->text, r->href,
                             RDP_IMG_ALLOW, fg, bg);
                break;
            case PV_TEXT:
            default:
                rc = rd_push(d, r->heading > 0 ? RD_HEADING : RD_PARAGRAPH,
                             r->heading, r->block_break, r->text, NULL, RDP_IMG_ALLOW, fg, bg);
                break;
        }
        if (rc != 0) { rd_free(d); return RD_ERR_OOM; }

        /* 2026-07-10 wiring batch: image-rendering rides RD_IMAGE (the painter
         * picks the scaling filter) and caret-color rides RD_INPUT (the painter
         * tints the focused caret). Presentation, so caps.css-gated like the
         * text extensions. */
        if (caps.css && d->count > 0) {
            rd_block *nb = &d->blocks[d->count - 1];
            nb->bg_inline = (bg >= 0) ? r->bg_inline : 0;
            if (r->kind == PV_IMAGE) nb->image_rendering = r->image_rendering;
            if (r->kind == PV_IMAGE || r->kind == PV_VIDEO) { nb->object_fit = r->object_fit; nb->object_pos = r->object_pos; }
            /* The element's own width % (used width, CSS 2.1 §10.3.2 -- not a
             * cap, so only this half travels, never box_w). Without it a
             * responsive `img{width:50%}` keeps its intrinsic size. */
            if (r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG) nb->box_w_pct = r->box_w_pct;
            /* An unavailable image shows its alt as text: it needs the font size,
             * family and decoration of its context like any text run. */
            if (r->kind == PV_IMAGE) {
                nb->box_mw_pct = r->box_mw_pct;      /* a percentage cap: compressible (Sizing 3 5.2.2) */
                nb->font_scale = (r->font_scale > 0) ? r->font_scale : 0;
                nb->font_abs = (r->font_scale > 0) ? r->font_abs : 0;
                nb->text_decoration = r->text_decoration;
                nb->bold = r->bold;
                nb->italic = r->italic;
            }
            /* A replaced element is placed by the inherited text-align, like the
             * inline box it is (a centred logo used to be pinned to the left). */
            if (r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG) nb->text_align = r->text_align;
            if (r->kind == PV_INPUT) nb->caret_color = r->caret_color;
            if (r->kind == PV_INPUT) nb->block_id = r->block_id;
            /* The replaced element's OWN box, which is a different question from
             * block_id ("which box does this run belong to", the input to box
             * reconciliation). Overloading block_id for both answers reshuffled the
             * box structure of every page with inline icons -- measured on slashdot,
             * where the story headings began overlapping the body text. The own box
             * is read for SIZING only: it is where a replaced element's declared
             * width and aspect-ratio live, and without it an unavailable <img>
             * collapsed to a text-height bar and let its `alt` reflow the page. */
            if (r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG)
                nb->own_box_id = r->own_box_id;
            if (r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG) { nb->valign = r->valign; nb->img_strut = r->img_strut; }
            if (nb->img_strut) {     /* the line it stands on is as tall as its block's font makes it */
                nb->font_scale = (r->font_scale > 0) ? r->font_scale : 0;
                nb->font_abs = (r->font_scale > 0) ? r->font_abs : 0;
                nb->line_scale = (r->line_scale > 0) ? r->line_scale : 0;
                nb->font_family = r->font_family;
                nb->fontface = r->fontface;
            }
        }

        /* The element of a replaced run (<img>, <canvas>, inline <svg>) is structure like a text
         * run's: page JS geometry (clientWidth of a canvas) and events find it by this handle. */
        if ((r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG) && d->count > 0)
            d->blocks[d->count - 1].node_id = r->node_id;

        /* Author flex/grid container layout is structure, not author styling: it
         * reveals nothing to the network (no fetch, no fingerprint), so the box
         * model and column layout apply by default, decoupled from caps.css (which
         * still gates author *colors* above). Carried on text/link blocks (the
         * flex content this engine groups). */
        if ((r->kind == PV_TEXT || r->kind == PV_LINK) && d->count > 0) {
            rd_block *lb = &d->blocks[d->count - 1];
            lb->bold = r->bold;
            lb->italic = r->italic;
            lb->indent = r->indent;
            lb->marker_len = r->marker_len;
            lb->marker_rgb = r->marker_rgb;
            /* Author text-align/font-size are presentation, gated by caps.css like
             * the colors above (they reveal nothing to the network, but Privacy by
             * Default keeps author styling off until the user opts in). */
            lb->text_align = caps.css ? r->text_align : 0;
            if (caps.css && rd_copy_font(lb, r) != 0) { rd_free(d); return RD_ERR_OOM; }
            /* Which white space is content, and that code is monospaced, are structure (the UA sheet
             * itself says both of <pre>): without them code loses its indentation. nowrap only makes sense with the author's
             * overflow and ellipsis, so it goes with them. */
            if (caps.css || r->white_space != CSS_WS_NOWRAP) lb->white_space = r->white_space;
            if (r->font_family == CSS_FF_MONO) lb->font_family = CSS_FF_MONO;
            lb->line_scale = (caps.css && r->line_scale > 0) ? r->line_scale : 0;
            lb->img_strut = r->img_strut;
            lb->text_decoration = caps.css ? r->text_decoration : -1;
            /* Author text-decoration sub-properties: same caps.css gate as above. */
            if (caps.css) {
                lb->text_decoration_color = r->text_decoration_color;
                lb->text_decoration_style = r->text_decoration_style;
                lb->text_decoration_thickness = r->text_decoration_thickness;
                lb->text_underline_offset = r->text_underline_offset;
            }
            /* Author text-presentation extensions: same caps.css gate as above. When
             * off they keep their no-effect defaults (set by rd_push). */
            if (caps.css) {
                lb->text_transform = r->text_transform;
                lb->letter_spacing = r->letter_spacing;
                lb->word_spacing = r->word_spacing;
                lb->rel_dx = r->rel_dx; lb->rel_dy = r->rel_dy;
                lb->shadow_dx = r->shadow_dx;
                lb->shadow_dy = r->shadow_dy;
                lb->shadow_color = r->shadow_color;
                lb->opacity = r->opacity;
                lb->valign = r->valign;
                lb->text_indent = r->text_indent;
                lb->text_balance = r->text_balance;
                lb->unselectable = r->unselectable;
                /* 2026-07-10 text-extension batch. */
                lb->tab_size = r->tab_size;
                lb->direction = r->direction;
                lb->font_variant = r->font_variant;
                lb->list_style_pos = r->list_style_pos;
                lb->text_overflow = r->text_overflow;
                lb->word_break = r->word_break;
                lb->visibility = r->visibility;
                /* Gradient text (2026-07-19): pure author presentation, same
                 * gate as fg_rgb -- with caps.css off the glyphs keep the
                 * theme color. */
                lb->grad_text_n = r->grad_text_n;
                lb->grad_text_angle = r->grad_text_angle;
                for (int gt = 0; gt < 4; ++gt) lb->grad_text_c[gt] = r->grad_text_c[gt];
            }
            copy_structure(lb, r);
            /* Author box model is presentation (it can shrink content to
             * unreadability), so it is gated by caps.css like the colors above. */
            if (caps.css) {
                lb->box_l = r->box_l;
                lb->box_r = r->box_r;
                lb->box_w = r->box_w;
                lb->box_center = r->box_center;
                lb->box_mt = r->box_mt;
                lb->box_mb = r->box_mb;
                lb->box_w_pct = r->box_w_pct;
                lb->box_mw = r->box_mw;
                lb->box_mw_pct = r->box_mw_pct;
                lb->box_l_pct = r->box_l_pct;
                lb->box_r_pct = r->box_r_pct;
                lb->box_mt_pct = r->box_mt_pct;
                lb->box_mb_pct = r->box_mb_pct;
            }
            /* Keystone (Stage 0): node_id is structure (the source DOM element), not
             * author presentation, so it is carried regardless of caps.css. This is the
             * stable handle the GUI uses to dispatch clicks to the worker's live DOM. */
            lb->node_id = r->node_id;
            /* Out-of-flow subtree membership is structure (like node_id), never
             * gated: without it the presentation layer cannot tell an overlay
             * run from flow content. */
            lb->oof = r->oof_subtree;
            lb->br_line = r->br_line;
            lb->block_node = r->block_node;
            /* ua_tag rides OUTSIDE the caps.css gate above on purpose: box_mt/box_mb are
             * the AUTHOR's margins (presentation, gated), ua_tag is which user-agent
             * margin applies when the author sets none -- the UA sheet, i.e. structure.
             * Gating it would put the phantom <p> gap back on every default render. */
            lb->ua_tag = r->ua_tag;
            /* Box engine (Hito 23b-8 Step D): unlike cont_id (flex/grid is page
             * structure, always applied), block_id exists only to GROUP runs into the
             * author box they belong to -- which is presentation. So it is gated by
             * caps.css together with the box-def tree (copied below): with author
             * styling off there is no box, blocks are not grouped, and the layout is
             * byte-identical. The decoration itself lives on rd_doc.boxes, not here. */
            if (caps.css) lb->block_id = r->block_id;
        }

        /* Flex/grid container membership + float are STRUCTURE (no network, no
         * fingerprint) and belong to REPLACED runs too. The text-presentation block
         * above is TEXT/LINK-only, so an <input>/<select>/<img>/inline <svg>
         * inside a flex column lost its cont_id (-1) -- which BREAKS the container's
         * maximal run in the layout loop and stacked the flex row into a narrow
         * column (jkanime's player). Copy just the structural fields the flex/grid
         * engine reads; presentation stays with the kind-specific handling above. */
        if ((r->kind == PV_INPUT || r->kind == PV_IMAGE || r->kind == PV_VIDEO || r->kind == PV_SVG)
            && d->count > 0) {
            rd_block *lb = &d->blocks[d->count - 1];
            copy_structure(lb, r);
            /* The OOF-subtree image/video anchor (spec/float.md §7d): gated
             * by caps.css like every other block_id — without author boxes
             * there is nothing to anchor to, so the default render is
             * byte-identical and only the author-CSS render pulls up. */
            if (caps.css) lb->block_id = r->block_id;
            lb->ua_tag = r->ua_tag;
        }
    }

    /* Box engine (Step D): copy the box tree, gated by caps.css. Without author CSS
     * there are no boxes to draw, so the list is empty and blocks are not grouped ->
     * default render byte-identical (block_id was likewise gated above). */
    if (caps.css) {
        size_t nb = pv_box_count(view);
        if (nb > 0) {
            d->boxes = (pv_box_def *)calloc(nb, sizeof *d->boxes);
            if (d->boxes == NULL) { rd_free(d); return RD_ERR_OOM; }
            for (size_t i = 0; i < nb; ++i) {
                const pv_box_def *src = pv_box_at(view, i);
                d->boxes[i] = *src;
                /* background-image: url(...) (2026-07-16): resolve the raw,
                 * possibly-relative author-CSS url() against the page origin and
                 * gate it under the EXACT same policy as an <img> (see
                 * resolve_image_decision above) -- caps.images, tracker
                 * heuristics, file:// subtree confinement, scheme checks all
                 * apply identically. Anything short of RDP_IMG_ALLOW clears the
                 * field: the GUI never even sees a URL for a blocked/disabled
                 * background, so it structurally cannot fetch it. A blocked
                 * background paints as if unset (no border/box-shadow-style
                 * "broken image" placeholder) -- it is decoration, not content
                 * with alt text, matching real-browser behaviour. */
                gate_box_image_url(caps, top_level_url, d, d->boxes[i].bg_image_url,
                                   sizeof d->boxes[i].bg_image_url);
                /* R5b: the second background-image layer. */
                gate_box_image_url(caps, top_level_url, d, d->boxes[i].bg_image_url2,
                                   sizeof d->boxes[i].bg_image_url2);
                /* mask-image: url() (tanda 83): an image like any other, same gate. */
                gate_box_image_url(caps, top_level_url, d, d->boxes[i].mask_url,
                                   sizeof d->boxes[i].mask_url);
            }
            d->nbox = nb;
            d->boxcap = nb;
        }
    }

    /* Container table: STRUCTURE, so unlike the box tree it is NOT gated by
     * caps.css -- layout (flex/grid, including nesting) applies always; only author
     * colours are gated. Gating it would have collapsed every nested navbar the
     * moment the user turned author styling off. */
    {
        size_t nc = pv_cont_count(view);
        if (nc > 0) {
            d->conts = (pv_cont_def *)calloc(nc, sizeof *d->conts);
            if (d->conts == NULL) { rd_free(d); return RD_ERR_OOM; }
            for (size_t i = 0; i < nc; ++i) {
                const pv_cont_def *src = pv_cont_at(view, i);
                if (src != NULL) d->conts[i] = *src;
            }
            d->ncont = nc;
        }
    }

    if (!caps.css && ua_controls(d, view) != 0) { rd_free(d); return RD_ERR_OOM; }

    *out = d;
    return RD_OK;
}

void rd_free(rd_doc *d) {
    if (d == NULL) return;
    for (size_t i = 0; i < d->count; ++i) {
        free(d->blocks[i].text);
        free(d->blocks[i].href);
        free(d->blocks[i].poster_src);
        free(d->blocks[i].name);
        free(d->blocks[i].value);
        free(d->blocks[i].select_opts);
        free(d->blocks[i].font_list);
    }
    free(d->blocks);
    free(d->boxes);
    free(d->conts);
    pv_free(d->canv);
    free(d);
}

const char *rd_image_url(const rd_doc *d, const char *url) {
    return dr_is_ref(url) ? dr_find(d != NULL && d->canv != NULL ? &d->canv->data : NULL, url) : url;
}

int rd_image_rpolicy(const rd_doc *d, const char *url) {
    int rp = 0;
    for (size_t i = 0; d != NULL && d->own_rp && url != NULL && i < d->count; ++i) {
        const rd_block *b = &d->blocks[i];
        if (b->kind != RD_IMAGE || b->img_rp == 0 || b->href == NULL || strcmp(b->href, url) != 0) continue;
        if (rp == 0 || b->img_rp == RQM_RP_NO_REFERRER) rp = b->img_rp;
    }
    return rp;
}

const pv_canvas *rd_canvas_find(const rd_doc *d, const char *href) {
    int32_t node = pv_canvas_src_node(href);
    return (d != NULL && node >= 0) ? pv_canvas_find(d->canv, node) : NULL;
}

const char *rd_link_of(const rd_doc *d, dom_node_id node) {
    return (d != NULL && d->canv != NULL) ? pv_links_find(&d->canv->links, node) : NULL;
}

int rd_link_blank(const rd_doc *d, const char *href) {
    return (d != NULL && d->canv != NULL) ? pv_links_is_blank(&d->canv->links, href) : 0;
}

int rd_link_rpolicy(const rd_doc *d, const char *href) {
    return (d != NULL && d->canv != NULL) ? pv_links_policy(&d->canv->links, 0, href) : 0;
}

size_t rd_count(const rd_doc *d) {
    return (d != NULL) ? d->count : 0;
}

const rd_block *rd_at(const rd_doc *d, size_t i) {
    if (d == NULL || i >= d->count) return NULL;
    return &d->blocks[i];
}

size_t rd_box_count(const rd_doc *d) {
    return (d != NULL) ? d->nbox : 0;
}

const pv_box_def *rd_box_at(const rd_doc *d, size_t i) {
    if (d == NULL || i >= d->nbox) return NULL;
    return &d->boxes[i];
}

const cmo_table *rd_motion(const rd_doc *d) {
    return d != NULL && d->canv != NULL && d->canv->motion.nnode > 0 ? &d->canv->motion : NULL;
}

void rd_motion_show(rd_doc *d, const mo_state *s) {
    if (rd_motion(d) == NULL) return;
    for (size_t i = 0; i < d->nbox; ++i)
        d->boxes[i].mo = mo_get(s, d->boxes[i].motion_key);
}

size_t rd_cont_count(const rd_doc *d) {
    return (d != NULL) ? d->ncont : 0;
}

const pv_cont_def *rd_cont_at(const rd_doc *d, size_t i) {
    if (d == NULL || i >= d->ncont) return NULL;
    return &d->conts[i];
}

const char *rd_kind_name(rd_kind k) {
    switch (k) {
        case RD_HEADING:   return "heading";
        case RD_PARAGRAPH: return "paragraph";
        case RD_LINK:      return "link";
        case RD_IMAGE:     return "image";
        case RD_NOTICE:    return "notice";
        case RD_INPUT:     return "input";
        case RD_VIDEO:     return "video";
        case RD_SVG:       return "svg";
    }
    return "block";
}

int rd_block_heading_level(const rd_block *b) {
    if (b == NULL) return 0;
    int lvl = b->heading_level;
    if (b->kind == RD_HEADING) {
        if (lvl < 1) lvl = 1;
    } else if (b->kind != RD_LINK || lvl < 1) {
        return 0;
    }
    return lvl > 6 ? 6 : lvl;
}

const char *rd_block_tag(const rd_block *b) {
    if (b == NULL) return NULL;
    switch (b->kind) {
        case RD_HEADING: {
            int lvl = b->heading_level;
            if (lvl < 1) lvl = 1;
            if (lvl > 6) lvl = 6;
            static const char *const H[6] = { "h1", "h2", "h3", "h4", "h5", "h6" };
            return H[lvl - 1];
        }
        case RD_PARAGRAPH: return "p";
        case RD_LINK:      return "a";
        case RD_IMAGE:     return "img";
        case RD_VIDEO:     return "video";
        case RD_SVG:       return "svg";
        case RD_INPUT:
            switch (b->input_type) {
                case PV_IN_TEXTAREA: return "textarea";
                case PV_IN_SUBMIT:
                case PV_IN_BUTTON:   return "button";
                case PV_IN_SELECT:   return "select";
                case PV_IN_PROGRESS: return "progress";
                case PV_IN_METER:    return "meter";
                default:             return "input";
            }
        case RD_NOTICE:    return NULL;
    }
    return NULL;
}

const char *rd_input_label(int input_type) {
    switch (input_type) {
        case PV_IN_TEXT:     return "text";
        case PV_IN_PASSWORD: return "password";
        case PV_IN_TEXTAREA: return "textarea";
        case PV_IN_HIDDEN:   return "hidden";
        case PV_IN_SUBMIT:   return "submit";
        case PV_IN_BUTTON:   return "button";
        case PV_IN_CHECKBOX: return "checkbox";
        case PV_IN_RADIO:    return "radio";
        case PV_IN_RANGE:    return "range";
        case PV_IN_COLOR:    return "color";
        case PV_IN_FILE:     return "file";
        case PV_IN_SELECT:   return "select";
        case PV_IN_PROGRESS: return "progress";
        case PV_IN_METER:    return "meter";
        case PV_IN_SUBMIT_BOX: return "submit";
    }
    return "field";
}

int rd_input_invisible(int input_type) {
    return input_type == PV_IN_HIDDEN || input_type == PV_IN_SUBMIT_BOX;
}

const char *rd_image_label(rdp_img_decision d) {
    switch (d) {
        case RDP_IMG_ALLOW:          return "image (allowed)";
        case RDP_IMG_BLOCK_DISABLED: return "image blocked: images disabled";
        case RDP_IMG_BLOCK_INVALID:  return "image blocked: invalid URL";
        case RDP_IMG_BLOCK_SCHEME:   return "image blocked: non-https";
        case RDP_IMG_BLOCK_TRACKER:  return "image blocked: tracking pixel";
    }
    return "image";
}

const char *rd_image_fail_label(img_fail_reason reason) {
    switch (reason) {
        case IMG_FAIL_FETCH:      return "image (TLS/network error)";
        case IMG_FAIL_DECODE:     return "image (unsupported format)";
        case IMG_FAIL_LOCAL_READ: return "image (file not found)";
        case IMG_FAIL_SURFACE:    return "image (out of memory)";
        case IMG_FAIL_OK:         return NULL;
        default: return NULL;
    }
}
