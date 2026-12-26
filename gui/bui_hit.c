/*
 * bui_hit — hit-testing over the retained layout: text, links, cursors, boxes and frames,
 * plus pointer routing into frames and fragment scrolling (spec/anchor.md).
 */

#define _GNU_SOURCE

#include <limits.h>
#include "bui_shared.h"
#include "hit_stack.h"

static int box_pointer_events_none(const rd_doc *doc, int block_id);
static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,
                               double origin, double left, double scroll);
static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py,
                           double origin, double left, double scroll);
static void scroll_to_url_fragment_inner(browser_window *w);


const rc_layout *hit_layout(cairo_t *cr, browser_window *w, double content_w,
                                   double content_h, rc_layout *own, int *owned) {
    rc_layout *L = layout_for_frame(cr, w, content_w, content_h);
    if (L != NULL) { *owned = 0; return L; }
    layout_doc(cr, w, content_w, own);
    position_doc(cr, w, content_w, content_h, own);
    *owned = 1;
    return own;
}

void hit_layout_done(rc_layout *own, int owned) {
    if (owned) rc_free(own);
}

/* The scroll the last frame was painted at: w->scroll clamped to the page, exactly as
 * paint_structured clamps it, so a hit lands where the pixels are. */
double hit_scroll(const browser_window *w, const rc_layout *L, double content_h) {
    double max_scroll = fmax(0.0, L->total_h - content_h);
    return fmin(fmax(w->scroll, 0.0), max_scroll);
}

/* Text rows of one layout (the page flow or a positioned box's sub-layout) under
 * (px, py), with the same alignment and justification the painter uses. root >= 0 asks only
 * about the fragments inside that box. (wx, wy) already went back through the transforms from box
 * `stop` outwards; each row undoes the rest. */
static int hit_layout_rows(const browser_window *w, const rc_layout *L, double wx, double wy,
                           double origin, double left, double content_w, int root, int stop,
                           hit_frag_fn fn, void *ctx) {
    for (size_t i = 0; i < L->nrow; ++i) {
        const rc_row *r = &L->rows[i];
        if (r->kind != RC_TEXT) continue;
        double px = wx, py = wy;
        if (!flow_unproject(w, L, row_owner_block_id(L, r), stop, left, origin, &px, &py)) continue;
        double ry = origin + r->top;
        if (py < ry || py > ry + r->height || iscroll_misses(&r->view, py - origin)) continue;
        double ax = row_align_offset(L, r, content_w);
        double jgap = row_justify_gap(L, r, content_w);
        double jdx = 0.0;
        for (size_t k = r->first; k < r->first + r->count && k < L->nfrag; ++k) {
            const rc_frag *f = &L->frags[k];
            double fx = left + r->x_off + ax + f->x + jdx;
            cairo_matrix_t fm;
            double qx = px, qy = py;
            int moved = frag_matrix(w, L, r, f, left, origin, &fm);
            if (moved == FLOW_NOT_RENDERED) continue;
            if (moved == FLOW_MOVED && cairo_matrix_invert(&fm) == CAIRO_STATUS_SUCCESS)
                cairo_matrix_transform_point(&fm, &qx, &qy);
            if (qx >= fx && qx <= fx + f->width && qy >= ry && qy <= ry + r->height && !box_pointer_events_none(w->doc, f->block_id)
                && (root < 0 || box_within(w->doc, f->block_id, root)) && fn(ctx, w, f))
                return 1;
            for (size_t j = 0; j < f->len; ++j)
                if (f->text[j] == ' ') jdx += jgap;
        }
    }
    return 0;
}

/* The picture of a replaced row (<img>, <video>, inline <svg>) at its painted rect. */
static int row_picture_rect(const browser_window *w, const rc_row *r, double left, double top,
                            double content_w, double *x, double *y, double *dw, double *dh) {
    double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
    int pending;
    if (r->blk == NULL) return 0;
    if (r->kind == RC_IMAGE)
        return !is_frame_href(r->blk->href)
               && image_row_rect(w, r->blk, left + r->x_off, top, cw, r->flexed, x, y, dw, dh, &pending);
    if (r->kind == RC_VIDEO) {
        video_row_rect(w, r->blk, left + r->x_off, top, cw, x, y, dw, dh);
        return 1;
    }
    *x = left + r->x_off; *y = top; *dw = r->bg_w; *dh = r->height;
    return r->kind == RC_SVG;
}

static int box_paints_surface(const pv_box_def *d) {
    return d->bg_rgb >= 0 || d->grad_n > 0 || d->bg_image_url[0] != '\0';
}

/* Whether laid-out box i of L paints a background under the point (which the pointer then hits). */
static int surface_at(const browser_window *w, const rc_layout *L, size_t i, double wx, double wy,
                      double left, double origin, int stop) {
    const rc_box *b = &L->boxes[i];
    const pv_box_def *d = (b->block_id >= 0) ? rd_box_at(w->doc, (size_t)b->block_id) : NULL;
    if (d == NULL || !box_paints_surface(d) || box_pointer_events_none(w->doc, b->block_id)
        || bt_box_hidden(w->doc->boxes, rd_box_count(w->doc), (size_t)b->block_id)) return 0;
    double px = wx, py = wy;
    if (!flow_unproject(w, L, b->block_id, stop, left, origin, &px, &py)
        || iscroll_misses(&b->view, py - origin)) return 0;
    double x0 = left + b->x, y0 = origin + b->top;
    return px >= x0 && px < x0 + b->w && py >= y0 && py < y0 + b->h;
}

static int own_level(const pv_box_def *d) {
    if (d->position == CSS_POS_UNSET || d->position == CSS_POS_STATIC) return 0;
    int z = (d->z_index == CSS_LEN_UNSET) ? 0 : d->z_index;
    return (z < 0) ? z : (z < INT_MAX ? z + 1 : z);
}

/* Paint level of box id among the boxes beside `other` (CSS 2.1 App E): 0 in flow, above it for a
 * positioned one by its z-index, below it for a negative one. */
static int paint_level(const rd_doc *doc, int id, int other) {
    int level = 0;
    size_t guard = rd_box_count(doc);
    for (; id >= 0 && !box_within(doc, other, id) && guard > 0; --guard) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (own_level(d) != 0) level = own_level(d);
        id = d->parent_id;
    }
    return level;
}

/* The margin box of replaced fragment f of text row r, where its painter puts it. */
static void frag_picture_rect(const rc_layout *L, const rc_row *r, const rc_frag *f, double left, double top,
                              double content_w, double *x, double *y) {
    *x = left + r->x_off + row_align_offset(L, r, content_w) + f->x;
    *y = top + r->ascent - (f->repl_asc > 0.0 ? f->repl_asc : f->repl_h) + f->repl_dy;
}

/* The pictures of one layout under the point, asked after its text: rows of their own and the
 * ones that flow in a line. fn sees them as a fragment of their element. */
static int hit_layout_pictures(const browser_window *w, const rc_layout *L, double wx, double wy,
                               double origin, double left, double content_w, int root, int stop,
                               hit_frag_fn fn, void *ctx) {
    for (size_t i = L->nrow; i > 0; --i) {
        const rc_row *r = &L->rows[i - 1];
        double top = origin + r->top, x, y, dw, dh, px = wx, py = wy;
        if (!flow_unproject(w, L, row_owner_block_id(L, r), stop, left, origin, &px, &py)) continue;
        if (py < top || py > top + r->height || iscroll_misses(&r->view, py - origin)) continue;
        const rd_block *b = NULL;
        if (r->kind != RC_TEXT) {
            if (row_picture_rect(w, r, left, top, content_w, &x, &y, &dw, &dh)
                && px >= x && px <= x + dw && py >= y && py <= y + dh) b = r->blk;
        } else {
            for (size_t k = r->first; k < r->first + r->count && k < L->nfrag && b == NULL; ++k) {
                const rc_frag *f = &L->frags[k];
                if (f->repl == NULL || f->repl->kind == RD_INPUT) continue;
                frag_picture_rect(L, r, f, left, top, content_w, &x, &y);
                if (px >= x && px <= x + f->repl_w && py >= y && py <= y + f->repl_h) b = f->repl;
            }
        }
        if (b == NULL || b->node_id == DOM_NODE_NONE || box_pointer_events_none(w->doc, b->block_id)
            || (root >= 0 && !box_within(w->doc, b->block_id, root))) continue;
        rc_frag pic;
        memset(&pic, 0, sizeof pic);
        pic.node_id = b->node_id;
        pic.block_id = b->block_id;
        pic.repl = b;
        if (fn(ctx, w, &pic)) return 1;
    }
    return 0;
}

/* What one layout draws under the point: its text, else its pictures. */
static int hit_layout_content(const browser_window *w, const rc_layout *L, double px, double py,
                              double origin, double left, double content_w, int root, int stop,
                              hit_frag_fn fn, void *ctx) {
    return hit_layout_rows(w, L, px, py, origin, left, content_w, root, stop, fn, ctx)
        || hit_layout_pictures(w, L, px, py, origin, left, content_w, root, stop, fn, ctx);
}

/* The boxes of a positioned box's own layout do the same: a card in a transparent full-page wrapper
 * hides the page's backdrop picture (login.live.com, discord.com), so a press on an empty field of
 * it never reaches the picture. */
static int sublayout_occludes(const browser_window *w, const rc_layout *L, double wx, double wy,
                              double left, double origin, int stop) {
    for (size_t i = 0; i < L->nbox; ++i)
        if (surface_at(w, L, i, wx, wy, left, origin, stop)) return 1;
    return 0;
}

/* A positioned box under the pointer that paints a background hides what lies under it
 * from the pointer too (a fixed header over the scrolled text). */
static int positioned_occludes(const browser_window *w, const bt_positioned *pb,
                               double px, double py, double left, double origin) {
    const pv_box_def *d = rd_box_at(w->doc, pb->box_index);
    if (d == NULL || box_pointer_events_none(w->doc, (int)pb->box_index)) return 0;
    if (!box_paints_surface(d)) return 0;
    double x0 = left + pb->x, y0 = origin + pb->y;
    return px >= x0 && px <= x0 + pb->w && py >= y0 && py <= y0 + pb->h;
}

/* The text fragment under (px, py) in paint order, topmost first: positioned boxes with
 * z >= 0 (their sub-layouts, a pinned fixed box where it is on screen), then the flow.
 * Returns 1 when fn accepted a fragment, 0 when none did or an opaque positioned box
 * covers the point. `scroll` is the clamped scroll the frame was painted at. */
static int walk_frags(const browser_window *w, const rc_layout *L, double px, double py,
                      double origin, double left, double content_w, double scroll,
                      hit_frag_fn fn, void *ctx) {
    size_t nbox = rd_box_count(w->doc);
    size_t behind = behind_count(w, L);        /* these paint under the flow */
    for (size_t i = L->npositioned; i > behind; --i) {
        const bt_positioned *pb = &L->positioned[i - 1];
        if (pb->box_index >= nbox || bt_box_hidden(w->doc->boxes, nbox, pb->box_index))
            continue;
        double o = origin + pinned_dy_at(w, (int)pb->box_index, scroll);
        double qx = px, qy = py;      /* the point where this box is laid out, before its transforms */
        if (!positioned_unproject(w, L, pb, left, o, &qx, &qy)) continue;
        const rc_oof_sub *sub = (L->oof_sub != NULL && pb->box_index < L->noof_sub
                                 && L->oof_sub[pb->box_index].L != NULL)
                                ? &L->oof_sub[pb->box_index] : NULL;
        if (sub != NULL && hit_layout_content(w, sub->L, qx, qy, o + sub->dy, left + sub->dx,
                                           sub->w, -1, (int)pb->box_index, fn, ctx))
            return 1;
        if (sub != NULL && sublayout_occludes(w, sub->L, qx, qy, left + sub->dx, o + sub->dy, (int)pb->box_index))
            return 0;
        if (!positioned_occludes(w, pb, qx, qy, left, o)) continue;
        /* A position:relative box keeps its text in the flow: its own background is under it. */
        return sub == NULL && hit_layout_content(w, L, qx, qy, origin, left, content_w,
                                              (int)pb->box_index, (int)pb->box_index, fn, ctx);
    }
    return hit_layout_content(w, L, px, py, origin, left, content_w, -1, -1, fn, ctx);
}

static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py,
                           double origin, double left, double scroll);

/* A point over a painted layout, in the window. */
typedef struct {
    const rc_layout *L;
    double           px, py, origin, left, scroll;
} hit_spot;

/* Whether the spot is outside box `id` as it is painted: through its transforms and those around it, and
 * without the corners its border-radius cuts off (spec/box_hit.md «La forma pintada»). */
static int shape_misses(const browser_window *w, const hit_spot *at, int id) {
    const pv_box_def *d = rd_box_at(w->doc, (size_t)id);
    rc_box b;
    if (d == NULL || !ov_box_bounds(w->doc, at->L, id, &b)) return 0;
    double x = at->px, y = at->py, o = at->origin + pinned_dy_at(w, id, at->scroll);
    if (!flow_unproject(w, at->L, id, -1, at->left, o, &x, &y)) return 1;
    const int px[4] = { d->border_radius, d->border_radius_tr, d->border_radius_br, d->border_radius_bl };
    const int pm[4] = { d->radius_tl_pct, d->radius_tr_pct, d->radius_br_pct, d->radius_bl_pct };
    double r[4];
    for (int k = 0; k < 4; ++k) r[k] = box_edge_px(px[k]) + pm[k] / 1000.0 * fmin(b.w, b.h);
    x -= at->left + b.x;
    y -= o + b.top;
    return !hs_holds(b.w, b.h, r, x, y) || !csh_text_holds(d->clip_shape, b.w, b.h, x, y);
}

/* Whether an ancestor's overflow or clip-path cuts the content of box `id` off at the spot. */
static int clipped_away(const browser_window *w, const hit_spot *at, int id) {
    int chain[OV_MAX_DEPTH], n = ov_collect_chain(w->doc, id, chain, OV_MAX_DEPTH);
    for (int k = 0; k < n; ++k)
        if (chain[k] != id && shape_misses(w, at, chain[k])) return 1;
    size_t left = rd_box_count(w->doc);
    const pv_box_def *d = rd_box_at(w->doc, (size_t)id);
    for (int up = d != NULL ? d->parent_id : -1; up >= 0 && left > 0; --left) {
        if ((d = rd_box_at(w->doc, (size_t)up)) == NULL) break;
        if (d->clip_shape[0] != '\0' && shape_misses(w, at, up)) return 1;
        up = d->parent_id;
    }
    return 0;
}

typedef struct {
    hit_frag_fn fn;
    void       *ctx;
    int         top;    /* the innermost box under the point, -1 none */
    hit_spot    at;
} pic_guard;

/* A picture under a box that paints over it is not what the point hits: a card on a full-page
 * backdrop (login.live.com). Equal levels paint in tree order. */
static int guard_picture(void *ctx, const browser_window *w, const rc_frag *f) {
    const pic_guard *g = (const pic_guard *)ctx;
    if (f->block_id >= 0 && clipped_away(w, &g->at, (int)f->block_id)) return 0;
    if (f->repl != NULL && f->len == 0 && g->top >= 0) {
        int pic = (f->repl->own_box_id >= 0) ? (int)f->repl->own_box_id : (int)f->repl->block_id;
        int paints = 0;
        size_t guard = rd_box_count(w->doc);
        for (int c = g->top; pic >= 0 && c >= 0 && !paints && !box_within(w->doc, pic, c) && guard > 0; --guard) {
            const pv_box_def *d = rd_box_at(w->doc, (size_t)c);
            if (d == NULL) break;
            paints = box_paints_surface(d);
            c = d->parent_id;
        }
        if (paints) {
            int pl = paint_level(w->doc, pic, g->top), cl = paint_level(w->doc, g->top, pic);
            if (cl > pl || (cl == pl && g->top > pic)) return 0;
        }
    }
    return g->fn(g->ctx, w, f);
}

static int hit_text_frags(const browser_window *w, const rc_layout *L, double px, double py,
                          double origin, double left, double content_w, double scroll,
                          hit_frag_fn fn, void *ctx) {
    pic_guard g = { fn, ctx, box_rect_at(w, L, px, py, origin, left, scroll).box, { L, px, py, origin, left, scroll } };
    return walk_frags(w, L, px, py, origin, left, content_w, scroll, guard_picture, &g);
}

static int hit_href(void *ctx, const browser_window *w, const rc_frag *f) {
    const char *href = (f->href != NULL) ? f->href : rd_link_of(w->doc, f->node_id);
    if (href == NULL) return 0;
    *(const char **)ctx = href;
    return 1;
}

const char *link_at_point(browser_window *w, double px, double py) {
    if (w->doc == NULL || w->cairo_surface == NULL) return NULL;

    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return NULL;

    double left = content_left(w);
    double content_w = content_width(w);

    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *Lp = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);

    double scroll = hit_scroll(w, Lp, content_h);
    double origin = content_top + page_gutter(w) - scroll;

    const char *hit = NULL;
    (void)hit_text_frags(w, Lp, px, py, origin, left, content_w, scroll, hit_href, &hit);
    /* The padding of a link's box, or a box stretched over it (a card's ::after). */
    if (hit == NULL) hit = rd_link_of(w->doc, box_node_at(w, Lp, px, py, origin, left, scroll));

    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    return hit;
}

static int hit_image(void *ctx, const browser_window *w, const rc_frag *f) {
    (void)w;
    if (f->repl != NULL && f->repl->kind == RD_IMAGE) *(const rd_block **)ctx = f->repl;
    return 1;
}

const rd_block *image_at_point(browser_window *w, double px, double py) {
    if (w->doc == NULL || w->cairo_surface == NULL) return NULL;
    double top, h, cw = content_width(w);
    content_geometry(w, &top, &h);
    if (py < top || py > top + h) return NULL;
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout own;
    int owned = 0;
    const rc_layout *L = hit_layout(cr, w, cw, h, &own, &owned);
    double scroll = hit_scroll(w, L, h);
    const rd_block *hit = NULL;
    (void)hit_text_frags(w, L, px, py, top + page_gutter(w) - scroll, content_left(w), cw, scroll, hit_image, &hit);
    hit_layout_done(&own, owned);
    cairo_destroy(cr);
    return hit;
}

/* Returns the video source URL when the point (px, py) falls on an RC_VIDEO row,
 * or NULL. The caller should call video_play with the returned URL. The returned
 * string aliases the currently rendered document (w->doc), valid until the doc
 * is rebuilt or freed. */
/* First <video> of the top document (the iframe scan appends the player's stream there), or
 * NULL: the fallback for a frame box whose own document has no video (spec/video_pick.md). */
static const char *doc_first_video(const rd_doc *doc) {
    size_t n = rd_count(doc);
    for (size_t i = 0; i < n; ++i) {
        const rd_block *b = rd_at(doc, i);
        if (b != NULL && b->kind == RD_VIDEO && vpk_playable(b->href))
            return b->href;
    }
    return NULL;
}

/* The stream the window's own player opens for this element, or NULL: while the page plays it itself
 * the click is the page's (spec/video_pick.md). */
static const char *own_player_url(browser_window *w, const rd_block *b) {
    return vpk_playable(b->href) && !msp_get_state(w->live.mse, (int)b->node_id).known ? b->href : NULL;
}

/* The video a click at (px,py) plays, or NULL: a <video> row under the cursor, or a live
 * frame box (an embedded player) whose frame -- else the top document -- carries a video.
 * *host_out is the frame block's href the playback paints in (NULL for a <video> row); both
 * alias w->doc / the frame host and stay valid until the next rebuild or frame tick. */
const char *video_at_point(browser_window *w, double px, double py,
                                  const char **host_out) {
    *host_out = NULL;
    if (w->doc == NULL || w->cairo_surface == NULL) return NULL;

    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return NULL;

    double left = content_left(w);
    double content_w = content_width(w);

    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *Lp = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);

    double scroll = hit_scroll(w, Lp, content_h);
    double origin = content_top + page_gutter(w) - scroll;

    const char *hit = NULL;
    for (size_t i = 0; i < Lp->nrow && hit == NULL; ++i) {
        const rc_row *r = &Lp->rows[i];
        double ry = origin + r->top;
        if (py < ry || py > ry + r->height) continue;
        if (r->kind == RC_TEXT) {             /* one in the line of its text */
            double ax = row_align_offset(Lp, r, content_w);
            for (size_t k = r->first; k < r->first + r->count && k < Lp->nfrag && hit == NULL; ++k) {
                const rc_frag *f = &Lp->frags[k];
                double x = left + r->x_off + ax + f->x;
                if (f->repl == NULL || f->repl->kind != RD_VIDEO || px < x || px > x + f->repl_w) continue;
                hit = own_player_url(w, f->repl);
            }
            continue;
        }
        if (r->blk == NULL) continue;
        if (r->kind == RC_VIDEO) {
            /* Only on the picture itself: a button beside it is the page's. */
            double cw = (r->bg_w > 0.0) ? r->bg_w : content_w, vx, vy, vw, vh;
            video_row_rect(w, r->blk, left + r->x_off, ry, cw, &vx, &vy, &vw, &vh);
            if (px < vx || px > vx + vw || py < vy || py > vy + vh) continue;
            hit = own_player_url(w, r->blk);
        } else if (r->kind == RC_IMAGE && is_frame_href(r->blk->href)) {
            double x0 = left + r->x_off;
            double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
            if (px < x0 || px > x0 + cw) continue;
            char abs[URL_MAX_LEN + 1];
            const pv_view *fv = live_frame_view(w, r->blk->href, NULL, abs);
            hit = vpk_for_frame(fv, fv != NULL ? fh_frame_video(w->live.frames, abs) : NULL,
                                doc_first_video(w->doc));
            if (hit != NULL) *host_out = r->blk->href;
        }
    }

    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    return hit;
}

/* First non-unset author `cursor` on block_id's box or an ancestor (nearest wins,
 * like the rest of the box-decoration fields), or CSS_CUR_UNSET if none set the
 * property or block_id < 0. Bounded by the box-def parent chain (RC_BOX_STACK_MAX,
 * same cap as every other box-path walk here). */
static int resolve_box_cursor(const rd_doc *doc, int block_id) {
    for (int id = block_id, n = 0; id >= 0 && n < RC_BOX_STACK_MAX; ++n) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (d->cursor != CSS_CUR_UNSET) return d->cursor;
        id = d->parent_id;
    }
    return CSS_CUR_UNSET;
}

/* True when author `pointer-events: none` removes block_id's content from
 * hit-testing (2026-07-10): the nearest box in the parent chain that sets the
 * property wins, exactly like resolve_box_cursor. The box tree only exists with
 * caps.css, so the default render hit-tests everything (byte-identical). */
static int box_pointer_events_none(const rd_doc *doc, int block_id) {
    for (int id = block_id, n = 0; id >= 0 && n < RC_BOX_STACK_MAX; ++n) {
        const pv_box_def *d = rd_box_at(doc, (size_t)id);
        if (d == NULL) break;
        if (d->pointer_events != CSS_PE_UNSET) return d->pointer_events == CSS_PE_NONE;
        id = d->parent_id;
    }
    return 0;
}

/* Returns the resolved author `cursor` (css_cursor) at (px, py), or CSS_CUR_UNSET
 * when outside content / no box sets one. Unlike link_at_point this tests EVERY
 * fragment (not just linked ones): cursor:pointer commonly styles a non-link
 * clickable element (a JS-driven button/div). A separate layout+hit-test walk from
 * link_at_point/node_at_point (matching this file's existing per-purpose hit-test
 * style); update_hover calls all it needs once per pointer-motion event. */
static int hit_cursor(void *ctx, const browser_window *w, const rc_frag *f) {
    *(int *)ctx = resolve_box_cursor(w->doc, f->block_id);
    return 1;
}

int cursor_at_point(browser_window *w, double px, double py) {
    if (w->doc == NULL || w->cairo_surface == NULL) return CSS_CUR_UNSET;

    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return CSS_CUR_UNSET;

    double left = content_left(w);
    double content_w = content_width(w);

    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *Lp = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);

    double scroll = hit_scroll(w, Lp, content_h);
    double origin = content_top + page_gutter(w) - scroll;

    int cur = CSS_CUR_UNSET;
    (void)hit_text_frags(w, Lp, px, py, origin, left, content_w, scroll, hit_cursor, &cur);
    if (cur == CSS_CUR_UNSET) {
        for (size_t bi = Lp->nbox; bi > 0 && cur == CSS_CUR_UNSET; --bi) {
            const rc_box *bx = &Lp->boxes[bi - 1];
            double bx0 = left + bx->x;
            double by0 = origin + bx->top;
            if (px >= bx0 && px <= bx0 + bx->w && py >= by0 && py <= by0 + bx->h
                && !box_pointer_events_none(w->doc, bx->block_id)) {
                cur = resolve_box_cursor(w->doc, bx->block_id);
            }
        }
    }

    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    return cur;
}

dom_node_id node_at_point(browser_window *w, double px, double py) {
    return frag_at_point(w, px, py, NULL);
}

/* The submit proxy (PV_IN_SUBMIT_BOX) of the <button> whose box contains box
 * `bid`, or NULL: walks the box parent chain (bounded by the box count, cycle-
 * safe) and matches each box's element against the proxies' element ids. A click
 * anywhere on a button's content therefore submits its form, exactly as a click
 * on its face does in Firefox (spec/page_view.md, tanda 40). */
const rd_block *submit_proxy_for_box(const rd_doc *doc, int bid) {
    size_t nbox = rd_box_count(doc);
    for (size_t steps = 0; bid >= 0 && (size_t)bid < nbox && steps <= nbox; ++steps) {
        const pv_box_def *bd = rd_box_at(doc, (size_t)bid);
        if (bd == NULL) return NULL;
        if (bd->node_id != DOM_NODE_NONE) {
            for (size_t i = 0; i < rd_count(doc); ++i) {
                const rd_block *b = rd_at(doc, i);
                if (b->kind == RD_INPUT && b->input_type == PV_IN_SUBMIT_BOX
                    && b->node_id == bd->node_id)
                    return b;
            }
        }
        bid = bd->parent_id;
    }
    return NULL;
}

static int hit_node(void *ctx, const browser_window *w, const rc_frag *f) {
    (void)w;
    if (f->node_id == DOM_NODE_NONE) return 0;
    frag_hit *h = (frag_hit *)ctx;
    h->node = f->node_id;
    h->block_id = f->block_id;
    return 1;
}

/* What a pointer event at (px, py) is about: an element, or the page itself where nothing is laid out --
 * the worker, which has the tree, names the element of that point (spec/box_hit.md «El punto vacío»). */
dom_node_id event_node_at(browser_window *w, double px, double py) {
    double top, h;
    content_geometry(w, &top, &h);
    if (w->doc == NULL || py < top || py >= top + h || px < 0 || px >= w->width) return DOM_NODE_NONE;
    dom_node_id n = node_at_point(w, px, py);
    return n != DOM_NODE_NONE ? n : DOM_NODE_PAGE;
}

dom_node_id frag_at_point(browser_window *w, double px, double py,
                                 int *out_block_id) {
    if (out_block_id != NULL) *out_block_id = -1;
    if (w->doc == NULL || w->cairo_surface == NULL) return DOM_NODE_NONE;

    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return DOM_NODE_NONE;

    double left = content_left(w);
    double content_w = content_width(w);

    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *Lp = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);

    double scroll = hit_scroll(w, Lp, content_h);
    double origin = content_top + page_gutter(w) - scroll;

    frag_hit fh = { DOM_NODE_NONE, -1 };
    (void)hit_text_frags(w, Lp, px, py, origin, left, content_w, scroll, hit_node, &fh);
    dom_node_id hit = fh.node;
    if (hit == DOM_NODE_NONE) {                  /* no text there: a button is pressed on its padding too */
        bh_rect at = box_rect_at(w, Lp, px, py, origin, left, scroll);
        hit = at.node;
        fh.block_id = at.box;
    }
    if (out_block_id != NULL) *out_block_id = fh.block_id;

    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    return hit;
}

/* Collects the placed boxes of one layout (flow boxes, then positioned ones with their own
 * sub-layouts) as bh_rects in the point's coordinates. Returns the new count. */
/* r's bounding box after matrix m (an axis-aligned rect stays one under translate/scale). */
static bh_rect rect_through(bh_rect r, const cairo_matrix_t *m) {
    double xs[4] = { r.x, r.x + r.w, r.x, r.x + r.w }, ys[4] = { r.y, r.y, r.y + r.h, r.y + r.h };
    double x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    for (int k = 0; k < 4; ++k) {
        cairo_matrix_transform_point(m, &xs[k], &ys[k]);
        if (k == 0 || xs[k] < x0) x0 = xs[k];
        if (k == 0 || ys[k] < y0) y0 = ys[k];
        if (k == 0 || xs[k] > x1) x1 = xs[k];
        if (k == 0 || ys[k] > y1) y1 = ys[k];
    }
    r.x = x0; r.y = y0; r.w = x1 - x0; r.h = y1 - y0;
    return r;
}

/* xf: the transform the painter puts on the whole of L (the sub-layout of positioned box `anchor`, -1
 * for the page), or NULL; a flow box adds those between it and the anchor. Each positioned box carries its own full transform (positioned_matrix). */
static size_t box_rects(const browser_window *w, const rc_layout *L, double origin, double left,
                        double scroll, int layer, int anchor, const cairo_matrix_t *xf, bh_rect *r, size_t n, size_t cap) {
    size_t nbox = rd_box_count(w->doc);
    for (size_t i = 0; i < L->nbox && n < cap; ++i) {
        int bid = L->boxes[i].block_id;
        if (bid < 0 || (size_t)bid >= nbox || bt_box_hidden(w->doc->boxes, nbox, (size_t)bid)
            || box_pointer_events_none(w->doc, bid)) continue;
        const pv_box_def *bd = rd_box_at(w->doc, (size_t)bid);
        if (bd == NULL) continue;
        r[n] = (bh_rect){ left + L->boxes[i].x, origin + L->boxes[i].top, L->boxes[i].w,
                          L->boxes[i].h, bd->node_id, layer, bid };
        const rc_view *view = &L->boxes[i].view;
        if (view->on) {
            double t = fmax(r[n].y, origin + view->top), b = fmin(r[n].y + r[n].h, origin + view->bottom);
            if (b <= t) continue;
            r[n].y = t;
            r[n].h = b - t;
        }
        cairo_matrix_t fm;
        int fmoved = flow_matrix(w, L, bid, anchor, left, origin, &fm);
        if (fmoved == FLOW_NOT_RENDERED) continue;
        if (fmoved == FLOW_MOVED) r[n] = rect_through(r[n], &fm);
        if (xf != NULL) r[n] = rect_through(r[n], xf);
        ++n;
    }
    size_t behind = behind_count(w, L);
    for (size_t i = 0; i < L->npositioned && n < cap; ++i) {
        const bt_positioned *pb = &L->positioned[i];
        if (pb->box_index >= nbox || bt_box_hidden(w->doc->boxes, nbox, pb->box_index)) continue;
        const pv_box_def *bd = rd_box_at(w->doc, pb->box_index);
        double o = origin + pinned_dy_at(w, (int)pb->box_index, scroll);
        int pl = i < behind ? -1 : 1;
        cairo_matrix_t pm;
        int moved = 0;
        if (!positioned_matrix(w, L, pb, left, o, &pm, &moved)) continue;   /* renders nothing */
        if (bd != NULL && !box_pointer_events_none(w->doc, (int)pb->box_index)) {
            r[n] = (bh_rect){ left + pb->x, o + pb->y, pb->w, pb->h, bd->node_id, pl, (int)pb->box_index };
            if (moved) r[n] = rect_through(r[n], &pm);
            ++n;
        }
        const rc_oof_sub *sub = (L->oof_sub != NULL && pb->box_index < L->noof_sub)
                                ? &L->oof_sub[pb->box_index] : NULL;
        if (sub != NULL && sub->L != NULL && sub->L != L)
            n = box_rects(w, sub->L, o + sub->dy, left + sub->dx, 0.0, pl, (int)pb->box_index, moved ? &pm : NULL, r, n, cap);
    }
    return n;
}

/* Whether box `id` is painted as something else than its upright rectangle. */
static int box_is_shaped(const rd_doc *doc, int id) {
    for (int c = id, n = 0; c >= 0 && n < RC_BOX_STACK_MAX; ++n) {
        const pv_box_def *d = rd_box_at(doc, (size_t)c);
        if (d == NULL) return 0;
        if (box_is_transformed(d)) return 1;
        if (c == id && (d->clip_shape[0] != '\0' || box_edge_px(d->border_radius) > 0 || box_edge_px(d->border_radius_tr) > 0 || box_edge_px(d->border_radius_br) > 0
                        || box_edge_px(d->border_radius_bl) > 0 || d->radius_tl_pct > 0 || d->radius_tr_pct > 0 || d->radius_br_pct > 0 || d->radius_bl_pct > 0))
            return 1;
        c = d->parent_id;
    }
    return 0;
}

/* The element whose laid-out box holds the point when no text fragment does (spec/box_hit.md): an
 * empty decorated box (a custom checkbox, a toggle) is a click target in Firefox too. */
static bh_rect box_rect_at(const browser_window *w, const rc_layout *L, double px, double py,
                           double origin, double left, double scroll) {
    bh_rect none = { 0 };
    none.node = DOM_NODE_NONE;
    none.box = -1;
    if (w->doc == NULL || L == NULL) return none;
    bh_rect *r = (bh_rect *)calloc(BOX_HIT_MAX, sizeof *r);
    if (r == NULL) return none;
    size_t n = box_rects(w, L, origin, left, scroll, 0, -1, NULL, r, 0, BOX_HIT_MAX);
    size_t nbox = rd_box_count(w->doc);
    int *parent = (nbox != 0) ? (int *)calloc(nbox * 2, sizeof *parent) : NULL;
    int *level = (parent != NULL) ? parent + nbox : NULL;
    for (size_t i = 0; parent != NULL && i < nbox; ++i) {
        const pv_box_def *bd = rd_box_at(w->doc, i);
        parent[i] = (bd != NULL) ? bd->parent_id : -1;
        level[i] = (bd != NULL) ? own_level(bd) : 0;
    }
    const hit_spot at = { L, px, py, origin, left, scroll };
    for (size_t i = 0; i < n; ++i)
        if (px >= r[i].x && py >= r[i].y && px < r[i].x + r[i].w && py < r[i].y + r[i].h
            && ((box_is_shaped(w->doc, r[i].box) && shape_misses(w, &at, r[i].box)) || clipped_away(w, &at, r[i].box)))
            r[i].node = DOM_NODE_NONE;
    const bh_rect *hit = bh_pick_rect(r, n, px, py, parent, level, (parent != NULL) ? nbox : 0);
    if (hit != NULL) none = *hit;
    free(parent);
    free(r);
    return none;
}

static dom_node_id box_node_at(const browser_window *w, const rc_layout *L, double px, double py,
                               double origin, double left, double scroll) {
    return box_rect_at(w, L, px, py, origin, left, scroll).node;
}

/* Reads the retained layout, the one on screen. */
int box_at_point(browser_window *w, double px, double py) {
    const rc_layout *L = w->lc_layout;
    if (w->doc == NULL || L == NULL) return -1;
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    double scroll = hit_scroll(w, L, content_h);
    return box_rect_at(w, L, px, py, content_top + page_gutter(w) - scroll,
                       content_left(w), scroll).box;
}

void doc_hit_at(cairo_t *cr, const browser_window *w, const rc_layout *L, double x, double y,
                double origin, double left, double content_w, double scroll, doc_hit *out) {
    *out = (doc_hit){ DOM_NODE_NONE, -1, NULL, CSS_CUR_UNSET };
    bh_rect at = box_rect_at(w, L, x, y, origin, left, scroll);
    frag_hit fh = { DOM_NODE_NONE, -1 };
    const rd_block *ctl = input_in_layout(cr, w, L, x, y, origin, left, content_w);
    if (ctl != NULL) out->node = ctl->node_id;   /* a form control: its own node (it takes focus) */
    if (out->node == DOM_NODE_NONE) {
        (void)hit_text_frags(w, L, x, y, origin, left, content_w, scroll, hit_node, &fh);
        out->node = (fh.node != DOM_NODE_NONE) ? fh.node : at.node;
    }
    out->box = at.box;
    (void)hit_text_frags(w, L, x, y, origin, left, content_w, scroll, hit_href, &out->href);
    if (out->href == NULL) out->href = rd_link_of(w->doc, out->node);
    (void)hit_text_frags(w, L, x, y, origin, left, content_w, scroll, hit_cursor, &out->cursor);
    if (out->cursor == CSS_CUR_UNSET && at.box >= 0) out->cursor = resolve_box_cursor(w->doc, at.box);
    if (out->cursor == CSS_CUR_UNSET && ctl != NULL && input_is_editable(ctl->input_type)) out->cursor = CSS_CUR_TEXT;
}

static int frame_in_layout(browser_window *w, const rc_layout *L, double px, double py, double origin, double left,
                           double content_w, double scroll, frame_tgt *out);

/* What lies at (lx, ly) of the bw x bh frame `name`: a node of its document, or the frame inside it
 * that is there, mapped through both boxes. */
static void frame_node_at(const browser_window *w, const pv_view *view, const char *name, int bw, int bh,
                          double lx, double ly, frame_tgt *out) {
    rdp_caps caps = rdp_caps_safe();
    caps.images = true;
    caps.css = true;
    rd_doc *doc = NULL;
    out->node = DOM_NODE_NONE;
    if (rd_build(view, caps, fh_name_url(name), &doc) != RD_OK || rd_count(doc) == 0) { rd_free(doc); return; }
    browser_window fw;
    frame_window_in(&fw, w, doc, name);
    double left = 0.0, content_w = 0.0;
    png_content_box(&fw, (double)bw, 0.0, &left, &content_w);
    cairo_surface_t *meas = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1, 1);
    cairo_t *mcr = cairo_create(meas);
    rc_layout L;
    layout_doc(mcr, &fw, content_w, &L);
    position_doc(mcr, &fw, content_w, (double)bh, &L);
    frame_tgt in;
    if (fw.live.frames != NULL && frame_in_layout(&fw, &L, lx, ly, 0.0, left, content_w, 0.0, &in)) {
        out->uid = in.uid;
        out->node = in.node;
        out->x0 += in.x0 / out->sx;
        out->y0 += in.y0 / out->sy;
        out->sx *= in.sx;
        out->sy *= in.sy;
    } else {
        doc_hit at;
        doc_hit_at(mcr, &fw, &L, lx, ly, 0.0, left, content_w, 0.0, &at);
        out->node = at.node;
    }
    rc_free(&L);
    cairo_destroy(mcr);
    cairo_surface_destroy(meas);
    free(fw.cur_top);
    rd_free(doc);
}

typedef struct frame_rect { double x, y, w, h; } frame_rect;

static int px_inside(const frame_rect *r, double px, double py) {
    return r->w >= 1.0 && r->h >= 1.0 && px >= r->x && px <= r->x + r->w && py >= r->y && py <= r->y + r->h;
}

/* The <iframe> row r draws under (px, py), as a row of its own or in its line, and its content box. */
static const rd_block *frame_in_row(const browser_window *w, const rc_layout *L, const rc_row *r, double px, double py,
                                    double top, double left, double content_w, frame_rect *at) {
    if (r->kind == RC_IMAGE && r->blk != NULL && is_frame_href(r->blk->href)) {
        double cw = (r->bg_w > 0.0) ? r->bg_w : content_w;
        int pending = 0;
        return image_row_rect(w, r->blk, left + r->x_off, top, cw, r->flexed, &at->x, &at->y, &at->w, &at->h, &pending)
               && px_inside(at, px, py) ? r->blk : NULL;
    }
    for (size_t k = r->first; r->kind == RC_TEXT && k < r->first + r->count && k < L->nfrag; ++k) {
        const rc_frag *f = &L->frags[k];
        if (f->repl == NULL || f->repl->kind != RD_IMAGE || !is_frame_href(f->repl->href)) continue;
        repl_edges ed = replaced_edges(w->doc, f->repl, 0.0);
        frag_picture_rect(L, r, f, left, top, content_w, &at->x, &at->y);
        at->x += ed.ml + ed.bl + ed.pl;
        at->y += ed.mt + ed.bt + ed.pt;
        at->w = f->repl_w - repl_edges_x(&ed);
        at->h = f->repl_h - repl_edges_y(&ed);
        if (px_inside(at, px, py)) return f->repl;
    }
    return NULL;
}

/* The frame row of layout L under (px, py), placed at (left, origin) with width content_w. */
static int frame_row_hit(browser_window *w, const rc_layout *L, double px, double py,
                         double origin, double left, double content_w, frame_tgt *out) {
    for (size_t i = 0; i < L->nrow; ++i) {
        frame_rect at;
        const rd_block *b = frame_in_row(w, L, &L->rows[i], px, py, origin + L->rows[i].top, left, content_w, &at);
        if (b == NULL) continue;
        char abs[URL_MAX_LEN + 1];
        const pv_view *v = live_frame_view(w, b->href, NULL, abs);
        if (v == NULL) continue;
        out->uid = fh_frame_uid(w->live.frames, abs);
        out->box = (int)b->block_id;
        int bw = 0, bh = 0;
        frame_view_size(w, b, &bw, &bh);
        if (w->frame_path[0] != '\0') {   /* drawn at its box (blit_frame_box) */
            bw = (int)lround(fmin(at.w, FRAME_BOX_MAX));
            bh = (int)lround(fmin(at.h, FRAME_BOX_MAX));
        }
        out->x0 = at.x;
        out->y0 = at.y;
        out->sx = (double)bw / at.w;
        out->sy = (double)bh / at.h;
        frame_node_at(w, v, abs, bw, bh, (px - at.x) * out->sx, (py - at.y) * out->sy, out);
        return 1;
    }
    return 0;
}

/* Whether the frame in box `fbox` paints above box `occ` that covers it: their order inside the
 * stacking context they share is decided by the z-index of the frame's ancestor that is occ's
 * sibling (a `position:relative; z-index:1` wrapper above a `z-index:0` backdrop, hCaptcha). */
static int frame_box_above(const rd_doc *doc, int fbox, int occ) {
    size_t nbox = rd_box_count(doc);
    if (fbox < 0 || occ < 0 || (size_t)fbox >= nbox || (size_t)occ >= nbox) return 0;
    int root = doc->boxes[occ].parent_id;
    int a = fbox;
    for (size_t guard = 0; guard < nbox && a >= 0; ++guard) {
        int p = doc->boxes[a].parent_id;
        if (p == root) break;
        a = p;
    }
    if (a < 0 || a == occ || doc->boxes[a].parent_id != root) return 0;
    const pv_box_def *ab = &doc->boxes[a], *ob = &doc->boxes[occ];
    if (ab->position == CSS_POS_UNSET || ab->position == CSS_POS_STATIC || ab->z_index == CSS_LEN_UNSET)
        return 0;
    int oz = (ob->z_index == CSS_LEN_UNSET) ? 0 : ob->z_index;
    /* Equal levels paint in tree order (CSS 2.1 App E): siblings' box ids follow the document
     * (reCAPTCHA's backdrop and its frame wrapper both say z-index:2000000000). */
    return ab->z_index > oz || (ab->z_index == oz && a > occ);
}

/* Same walk as hit_text_frags: the positioned layer top-down (an absolutely positioned
 * challenge overlay is an iframe there), an occluding box stops it, then the flow. */
static int frame_in_layout(browser_window *w, const rc_layout *L, double px, double py, double origin, double left,
                           double content_w, double scroll, frame_tgt *out) {
    memset(out, 0, sizeof *out);
    out->node = DOM_NODE_NONE;
    int found = 0, occluder = -1;
    size_t nbox = rd_box_count(w->doc);
    size_t behind = behind_count(w, L);
    for (size_t i = L->npositioned; i > behind && !found; --i) {
        const bt_positioned *pb = &L->positioned[i - 1];
        if (pb->box_index >= nbox || bt_box_hidden(w->doc->boxes, nbox, pb->box_index)) continue;
        double o = origin + pinned_dy_at(w, (int)pb->box_index, scroll);
        double qx = px, qy = py;
        if (!positioned_unproject(w, L, pb, left, o, &qx, &qy)) continue;
        const rc_oof_sub *sub = (L->oof_sub != NULL && pb->box_index < L->noof_sub
                                 && L->oof_sub[pb->box_index].L != NULL)
                                ? &L->oof_sub[pb->box_index] : NULL;
        if (sub != NULL) found = frame_row_hit(w, sub->L, qx, qy, o + sub->dy, left + sub->dx, sub->w, out);
        if (!found && occluder < 0 && positioned_occludes(w, pb, qx, qy, left, o))
            occluder = (int)pb->box_index;
    }
    if (found && occluder >= 0 && !frame_box_above(w->doc, out->box, occluder)) found = 0;
    if (!found && occluder < 0) found = frame_row_hit(w, L, px, py, origin, left, content_w, out);
    return found;
}

static int frame_target_at(browser_window *w, double px, double py, frame_tgt *out) {
    memset(out, 0, sizeof *out);
    out->node = DOM_NODE_NONE;
    if (w->live.frames == NULL || w->doc == NULL || w->cairo_surface == NULL) return 0;
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    if (py < content_top || py > content_top + content_h) return 0;
    double left = content_left(w);
    double content_w = content_width(w);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int Lowned = 0;
    const rc_layout *L = hit_layout(cr, w, content_w, content_h, &Lown, &Lowned);
    double scroll = hit_scroll(w, L, content_h);
    double origin = content_top + page_gutter(w) - scroll;
    int found = frame_in_layout(w, L, px, py, origin, left, content_w, scroll, out);
    hit_layout_done(&Lown, Lowned);
    cairo_destroy(cr);
    return found;
}

/* After a worker call into a frame: its timers may be armed (hCaptcha: setTimeout(send, 1)), its
 * posts are queued, its view changed. */
void frames_after_input(browser_window *w) {
    uint64_t soon = now_ms() + 16;
    if (w->live.frames_due_ms == 0 || w->live.frames_due_ms > soon) w->live.frames_due_ms = soon;
    frames_drain(w);
    refresh_frame_images(w);
    redraw(w);
}
int frame_press(browser_window *w, double px, double py) {
    /* A frame whose video the window plays (an embedded player, spec/video_pick.md) keeps the
     * click-to-play path of dispatch_click (tanda 99). */
    const char *vhost = NULL;
    if (!w->video_active && video_at_point(w, px, py, &vhost) != NULL) return 0;
    frame_tgt ft;
    if (!frame_target_at(w, px, py, &ft)) { w->live.fkey_uid = 0; return 0; }
    if (ft.uid == 0 || ft.node == DOM_NODE_NONE) return 1;
    w->live.fkey_uid = ft.uid;    /* the frame takes the keyboard, the page's control loses it */
    w->live.js_edit_focus = 0;
    w->focused_input = -1;
    w->live.fcap.active = 1;
    w->activation_ms = now_ms();
    w->live.fcap.moved = 0;
    w->live.fcap.uid = ft.uid;
    w->live.fcap.node = ft.node;
    w->live.fcap.x0 = ft.x0; w->live.fcap.y0 = ft.y0;
    w->live.fcap.sx = ft.sx; w->live.fcap.sy = ft.sy;
    w->live.fcap.px = px; w->live.fcap.py = py;
    (void)fh_window_mouse(w->live.frames, ft.uid, ft.node, "pointerdown,mousedown",
                          (int)lround((px - ft.x0) * ft.sx), (int)lround((py - ft.y0) * ft.sy), 0);
    frames_after_input(w);
    return 1;
}

/* A move while a frame holds the pointer: frame-local, to the pressed node (it bubbles to the
 * document and window listeners a drag uses), also when the pointer has left the box. */
int frame_capture_move(browser_window *w, double px, double py) {
    if (!w->live.fcap.active || w->live.frames == NULL) return 0;
    if (fabs(px - w->live.fcap.px) > 3.0 || fabs(py - w->live.fcap.py) > 3.0) w->live.fcap.moved = 1;
    (void)fh_window_mouse(w->live.frames, w->live.fcap.uid, w->live.fcap.node, "pointermove,mousemove",
                          (int)lround((px - w->live.fcap.x0) * w->live.fcap.sx),
                          (int)lround((py - w->live.fcap.y0) * w->live.fcap.sy), 0);
    frames_after_input(w);
    return 1;
}

/* The pointer over a frame without a press (spec/frame_broker.md 9): pointerover/mouseover and
 * pointerout/mouseout when the node under it changes, pointermove/mousemove while it moves, all
 * frame-local -- the same events the top document gets. Throttled to one worker call per 30 ms:
 * each one re-lays out the frame for its hit-test. */
void frame_hover(browser_window *w, double px, double py) {
    if (w->live.frames == NULL || !w->caps.js || fh_count(w->live.frames) == 0) return;
    uint64_t now = now_ms();
    if (now - w->live.fhov.last_ms < 30) return;
    w->live.fhov.last_ms = now;
    frame_tgt ft;
    int on = frame_target_at(w, px, py, &ft) && ft.uid != 0 && ft.node != DOM_NODE_NONE;
    int lx = on ? (int)lround((px - ft.x0) * ft.sx) : 0, ly = on ? (int)lround((py - ft.y0) * ft.sy) : 0;
    int sent = 0;
    int changed = !on || ft.uid != w->live.fhov.uid || ft.node != w->live.fhov.node;
    if (w->live.fhov.uid != 0 && changed) {
        (void)fh_window_mouse(w->live.frames, w->live.fhov.uid, w->live.fhov.node,
                              "pointerout,mouseout", lx, ly, 0);
        sent = 1;
    }
    if (on) {
        (void)fh_window_mouse(w->live.frames, ft.uid, ft.node,
                              changed ? "pointerover,mouseover,pointermove,mousemove" : "pointermove,mousemove",
                              lx, ly, 0);
        sent = 1;
    }
    w->live.fhov.uid = on ? ft.uid : 0;
    w->live.fhov.node = on ? ft.node : DOM_NODE_NONE;
    if (sent) frames_after_input(w);
}

/* The release ends the capture: pointerup/mouseup, then a click when the pointer did not travel
 * (a drag is not a click). */
int frame_capture_release(browser_window *w, double px, double py) {
    if (!w->live.fcap.active) return 0;
    w->live.fcap.active = 0;
    w->activation_ms = now_ms();
    if (w->live.frames == NULL) return 1;
    int lx = (int)lround((px - w->live.fcap.x0) * w->live.fcap.sx);
    int ly = (int)lround((py - w->live.fcap.y0) * w->live.fcap.sy);
    (void)fh_window_mouse(w->live.frames, w->live.fcap.uid, w->live.fcap.node, "pointerup,mouseup", lx, ly, 0);
    if (!w->live.fcap.moved)
        (void)fh_window_click_at(w->live.frames, w->live.fcap.uid, w->live.fcap.node, lx, ly);
    frames_after_input(w);
    return 1;
}

/* Applies a validated scroll request against the retained layout (spec/scroll_req.md):
 * window.scrollTo/scrollBy, scrollIntoView, and an anchor's target (block start). The
 * root's scroll-padding and the target's scroll-margin shape where it lands; allow_anim
 * lets SRQ_SMOOTH (or SRQ_AUTO under root scroll-behavior: smooth) animate. Returns 1 when
 * the page moved or started moving. */
int scroll_apply_request(browser_window *w, const srq_req *r, const dom_node_id *h,
                                int allow_anim) {
    if (r != NULL && r->kind != SRQ_ELEMENT) iscroll_request(w, h, r->n / 2);
    if (r == NULL || r->kind == SRQ_NONE || w->doc == NULL || w->cairo_surface == NULL) return 0;
    double content_top, content_h;
    content_geometry(w, &content_top, &content_h);
    double content_w = content_width(w);
    cairo_t *cr = cairo_create(w->cairo_surface);
    rc_layout Lown;
    int owned = 0;
    const rc_layout *L = hit_layout(cr, w, content_w, content_h, &Lown, &owned);
    double top = 0.0, bottom = 0.0;
    int located = 1;
    if (r->kind == SRQ_ELEMENT) {
        jg_table g;
        jg_init(&g);
        geom_from_layout(w, L, content_left(w), page_gutter(w), content_w,
                         hit_scroll(w, L, content_h), &g);
        located = (h != NULL && anc_target_box(&g, h, r->n, r->nsub, &top, &bottom) == 0);
        jg_free(&g);
        if (located && !owned && iscroll_reveal(w, w->lc_layout, r, h, &top, &bottom)) redraw(w);
    }
    /* A scroll already in flight is where the page is going: scrollBy adds to its goal. */
    srq_view v = {
        .scroll = sms_active(&w->sscroll) ? sms_goal(&w->sscroll) : w->scroll,
        .max_scroll = fmax(0.0, L->total_h - content_h),
        .view_h = content_h,
        .pad_top = w->doc->scroll_pad_top,
        .pad_bottom = w->doc->scroll_pad_bottom,
    };
    hit_layout_done(&Lown, owned);
    cairo_destroy(cr);
    double target = 0.0;
    if (!located || srq_target(r, &v, top, bottom, &target) != 0) return 0;
    if (allow_anim && srq_smooth(r, w->doc->scroll_smooth)) {
        scroll_animate_to_ms(w, target, FC_SMOOTH_SCROLL_ANCHOR_MS);
        return 1;
    }
    sms_jump(&w->sscroll, target);
    w->scroll = target;
    redraw(w);
    return 1;
}

/* Scrolls to the indicated part of the document for fragment (spec/anchor.md): the worker
 * resolves it against the live DOM, the retained layout locates it. push_url (or NULL) is
 * the same-document URL the caller just pushed, so a JS page records it and hears
 * hashchange. animate honors the root's scroll-behavior. The reply's view (hashchange
 * handlers, :target) is applied FIRST so the target is located on the restyled layout; a
 * scroll the handlers themselves requested comes after the anchor's and wins, and a
 * fragment navigation they started (the hash set again) supersedes this one. */
static void scroll_to_fragment_ex(browser_window *w, const char *fragment, const char *push_url,
                                  unsigned flags, int animate) {
    if (w->live.tab_worker == NULL || w->doc == NULL || w->cairo_surface == NULL) return;
    tab_anchor a;
    tab_page page;
    settle_page(w);
    if (tab_anchor_query_ex(w->live.tab_worker, fragment, push_url, flags, &a, &page) != TAB_OK) return;
    srq_req later = page.scroll;
    dom_node_id *later_h = page.scroll_handles;
    page.scroll_handles = NULL;
    page.scroll = (srq_req){ .kind = SRQ_NONE };
    unsigned serial = w->frag_nav_serial;
    int navigated = (page.view != NULL || page.nav_url != NULL || page.nav_fragment != NULL)
                  ? apply_click_result(w, &page) : 0;
    tab_page_free(&page);
    int moved = 0;
    if (!navigated && serial == w->frag_nav_serial) {
        if (a.kind == ANC_TOP) {
            srq_req top = { .kind = SRQ_TO, .y = 0.0 };
            moved = scroll_apply_request(w, &top, NULL, animate);
        } else if (a.kind == ANC_ELEMENT) {
            srq_req el = { .kind = SRQ_ELEMENT, .block = SRQ_START, .n = a.n, .nsub = a.nsub,
                           .margin_top = a.margin_top, .margin_bottom = a.margin_bottom };
            moved = scroll_apply_request(w, &el, a.handles, animate);
        }
        if (scroll_apply_request(w, &later, later_h, 1)) moved = 1;
    }
    free(later_h);
    tab_anchor_free(&a);
    if (!moved && !navigated) redraw(w);
}

static void scroll_to_fragment(browser_window *w, const char *fragment, const char *push_url,
                               int animate) {
    scroll_to_fragment_ex(w, fragment, push_url, 0u, animate);
}

/* The fragment of url (after the first '#', bounded), or NULL when it has none. */
const char *url_fragment(const char *url) {
    const char *h = (url != NULL) ? strchr(url, '#') : NULL;
    return (h != NULL && strlen(h + 1) < ANC_MAX_FRAGMENT) ? h + 1 : NULL;
}

/* A loaded document whose URL carries a fragment opens at its indicated part
 * (HTML 7.4.6.4), instantly: the page has not been seen yet. A scroll the load scripts
 * requested comes after it (it ran later than the parser saw the fragment's target). */
void scroll_to_url_fragment(browser_window *w) {
    scroll_to_url_fragment_inner(w);
    if (w->frag_pending || (w->load_scroll.kind == SRQ_NONE && w->load_scroll_h == NULL)) return;
    srq_req r = w->load_scroll;
    dom_node_id *h = w->load_scroll_h;
    w->load_scroll.kind = SRQ_NONE;
    w->load_scroll_h = NULL;
    if (scroll_apply_request(w, &r, h, 0)) w->frag_hold[0] = '\0';
    free(h);
}

static void scroll_to_url_fragment_inner(browser_window *w) {
    w->frag_pending = 0;
    w->frag_hold[0] = '\0';
    if (!w->configured || w->cairo_surface == NULL) { w->frag_pending = 1; return; }
    if (w->load_js_frag_set) {   /* a load script set the hash: it wins, as a replace */
        char f[ANC_MAX_FRAGMENT];
        snprintf(f, sizeof f, "%s", w->load_js_frag);
        w->load_js_frag_set = 0;
        navigate_fragment_ex(w, f, 1);
        return;
    }
    w->restore_hold = -1.0;
    if (w->restore_pending) {   /* Back/Forward: the entry's own scroll beats its fragment */
        w->restore_pending = 0;
        if (w->restore_scroll > 0.0) {
            double mx = scroll_max(w);
            double sc = (w->restore_scroll < mx) ? w->restore_scroll : mx;
            sms_jump(&w->sscroll, sc);
            w->scroll = sc;
            w->restore_hold = w->restore_scroll;
            w->frag_hold_scroll = w->scroll;
            w->frag_hold_h = w->content_total_h;
            w->frag_hold_until = now_ms() + FC_ANCHOR_HOLD_MS;
            redraw(w);
            return;
        }
    }
    const char *f = url_fragment(browser_current_url(&w->bs));
    if (f == NULL || f[0] == '\0') return;
    scroll_to_fragment(w, f, NULL, 0);
    snprintf(w->frag_hold, sizeof w->frag_hold, "%s", f);
    w->frag_hold_scroll = w->scroll;
    w->frag_hold_h = w->content_total_h;
    w->frag_hold_until = now_ms() + FC_ANCHOR_HOLD_MS;
}

/* Called after every frame: re-applies a held fragment when the document height moved
 * under it, drops the hold once the user scrolled or the window expired. */
void frag_hold_check(browser_window *w) {
    if (w->frag_hold[0] == '\0' && w->restore_hold < 0.0) return;
    if (now_ms() > w->frag_hold_until || fabs(w->scroll - w->frag_hold_scroll) > 0.5) {
        w->frag_hold[0] = '\0';
        w->restore_hold = -1.0;
        return;
    }
    if (w->content_total_h == w->frag_hold_h) return;
    w->frag_hold_h = w->content_total_h;          /* set first: the repaint below re-enters */
    if (w->restore_hold >= 0.0) {                 /* a restored scroll: the page grew under it */
        double mx = scroll_max(w);
        double sc = (w->restore_hold < mx) ? w->restore_hold : mx;
        sms_jump(&w->sscroll, sc);
        w->scroll = sc;
        w->frag_hold_scroll = w->scroll;
        redraw(w);
        return;
    }
    scroll_to_fragment(w, w->frag_hold, NULL, 0);
    w->frag_hold_scroll = w->scroll;
}

/* Same-document fragment navigation (spec/anchor.md 3): the entry being left keeps its
 * scroll, a new entry is pushed unless the URL is the current one, and the page scrolls. */
void navigate_fragment_ex(browser_window *w, const char *fragment, int replace) {
    w->frag_hold[0] = '\0';   /* the user (or the page) chose where to go */
    w->frag_nav_serial++;
    const char *cur = browser_current_url(&w->bs);
    if (cur == NULL) return;
    char url[LN_MAX_TARGET];
    size_t base = strcspn(cur, "#");
    int n = snprintf(url, sizeof url, "%.*s#%s", (int)base, cur, fragment);
    if (n < 0 || (size_t)n >= sizeof url) return;
    /* The page hears the fragment RELATIVE to its own location: a local page's location is
     * file://, while its history entry is the plain path. */
    char hash[ANC_MAX_FRAGMENT + 2];
    const char *push = NULL;
    if (strcmp(url, cur) != 0) {
        if (!replace) browser_set_entry_scroll(&w->bs, w->scroll);
        browser_status st = replace ? browser_replace_state(&w->bs, url)
                                    : browser_push_state(&w->bs, url);
        if (st == BROWSER_OK) {
            set_page_url(w, url);
            snprintf(hash, sizeof hash, "#%s", fragment);
            push = hash;
        }
    }
    scroll_to_fragment_ex(w, fragment, push, replace ? TAB_ANCHOR_REPLACE : 0u, 1);
}

void navigate_fragment(browser_window *w, const char *fragment) {
    navigate_fragment_ex(w, fragment, 0);
}

/* The fragment of a script's navigation when it is THIS document's (spec/anchor.md 3b): a
 * bare reference ('#x', nav_url NULL), or a target whose URL without fragment is the
 * current entry's or the page's own. NULL otherwise (another document: a real load). */
const char *js_same_doc_fragment(browser_window *w, const tab_page *p) {
    if (p == NULL || p->nav_fragment == NULL) return NULL;
    if (p->nav_url == NULL || p->nav_url[0] == '\0') return p->nav_fragment;
    /* A local page's entry is its plain path while its location is file://: compare paths. */
    const char *nu = p->nav_url;
    if (strncmp(nu, "file://", 7) == 0) nu += 7;
    size_t nb = strcspn(nu, "#");
    const char *bases[2] = { browser_current_url(&w->bs), w->cur_top };
    for (int i = 0; i < 2; ++i) {
        const char *b = bases[i];
        if (b != NULL && strncmp(b, "file://", 7) == 0) b += 7;
        if (b != NULL && strcspn(b, "#") == nb && strncmp(b, nu, nb) == 0)
            return p->nav_fragment;
    }
    return NULL;
}
