/* bui_border -- the four borders of a box (CSS Backgrounds 3 section 5).
 *
 * Trusted side. Uniform rounded borders are one stroke; sides that differ (colour, or a side that
 * is missing or transparent) are regions of one ring that meet on the corner diagonals, which is
 * what draws a spinner's open arc and a zero-sized box's triangle. */

#include "bui_shared.h"

int border_default_color(const ui_theme *th) {
    if (th == NULL) return 0x333333;
    return ((int)(th->text.r * 255.0 + 0.5) << 16) | ((int)(th->text.g * 255.0 + 0.5) << 8) |
           (int)(th->text.b * 255.0 + 0.5);
}

/* Every side that has a width is solid and they do not all look the same: fills each side's share
 * of the ring between the outer rounded edge and the inner one (whose corner radii are the outer
 * minus the adjacent widths, 5.2), cut along the line joining the outer and inner corners. Returns
 * 0 when the box is not that case and the straight per-side strokes should paint it. */
static int paint_mitred_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w,
                                double h, double rad, const double radius_c[4], const ui_theme *th) {
    const double bw[4] = { box_edge_px(bx->bord_tw), box_edge_px(bx->bord_rw),
                           box_edge_px(bx->bord_bw), box_edge_px(bx->bord_lw) };
    const int bs[4] = { bx->bord_ts, bx->bord_rs, bx->bord_bs, bx->bord_ls };
    const int bc[4] = { bx->bord_tc, bx->bord_rc, bx->bord_bc, bx->bord_lc };
    int sides = 0, first = -1, differ = 0;
    for (int k = 0; k < 4; ++k) {
        if (bw[k] <= 0.0) continue;
        if (bs[k] != CSS_BST_SOLID) return 0;
        ++sides;
        if (first < 0) first = k;
        else if (bc[k] != bc[first]) differ = 1;
    }
    if (sides == 0 || (!differ && rad <= 0.0)) return 0;
    if (!differ && bc[first] == CC_COLOR_TRANSPARENT) return 1;

    const double bt = bw[0], br = bw[1], bb = bw[2], bl = bw[3];
    const double wa[4] = { bt > bl ? bt : bl, bt > br ? bt : br, bb > br ? bb : br, bb > bl ? bb : bl };
    double inner_rc[4];
    for (int k = 0; k < 4; ++k) {
        double ir = radius_c[k] - wa[k];
        inner_rc[k] = ir > 0.0 ? ir : 0.0;
    }
    double iw = w - bl - br, ih = h - bt - bb;
    /* The corner diagonals, extended inwards until two of them meet. */
    double kx = (bl + br > 0.0) ? w / (bl + br) : INFINITY;
    double ky = (bt + bb > 0.0) ? h / (bt + bb) : INFINITY;
    double k = kx < ky ? kx : ky;
    if (!isfinite(k)) k = 1.0;
    const double ox[4] = { x, x + w, x + w, x }, oy[4] = { y, y, y + h, y + h };
    const double ix[4] = { x + k * bl, x + w - k * br, x + w - k * br, x + k * bl };
    const double iy[4] = { y + k * bt, y + k * bt, y + h - k * bb, y + h - k * bb };

    cairo_save(cr);
    cairo_set_fill_rule(cr, CAIRO_FILL_RULE_EVEN_ODD);
    cairo_new_path(cr);
    box_path4(cr, x, y, w, h, radius_c);
    if (iw > 0.0 && ih > 0.0) box_path4(cr, x + bl, y + bt, iw, ih, inner_rc);
    if (!differ) {
        set_packed_rgba(cr, bc[first] >= 0 ? bc[first] : border_default_color(th));
        cairo_fill(cr);
        cairo_restore(cr);
        return 1;
    }
    cairo_clip(cr);
    cairo_set_fill_rule(cr, CAIRO_FILL_RULE_WINDING);
    for (int s = 0; s < 4; ++s) {
        if (bw[s] <= 0.0 || bc[s] == CC_COLOR_TRANSPARENT) continue;
        int e = (s + 1) % 4;
        set_packed_rgba(cr, bc[s] >= 0 ? bc[s] : border_default_color(th));
        cairo_new_path(cr);
        cairo_move_to(cr, ox[s], oy[s]);
        cairo_line_to(cr, ox[e], oy[e]);
        cairo_line_to(cr, ix[e], iy[e]);
        cairo_line_to(cr, ix[s], iy[s]);
        cairo_close_path(cr);
        cairo_fill(cr);
    }
    cairo_restore(cr);
    return 1;
}

void paint_box_borders(cairo_t *cr, const rc_box *bx, double x, double y, double w, double h,
                       double rad, const double radius_c[4], const ui_theme *th) {
    /* The four borders. With a radius and UNIFORM sides (same width, colour and a
     * visible style on all four) the ring is one rounded stroke centred on the
     * half-width inset; otherwise each side is a filled rect of its width along its
     * edge (square corners). A colour
     * the view left unresolved is currentColor with no author colour: the page's text colour.
     *
     * Non-solid styles: DASHED/DOTTED use Cairo's cairo_set_dash; DOUBLE paints
     * two parallel strokes separated by a gap; GROOVE/RIDGE/INSET/OUTSET adjust
     * colour lightness per side to simulate a 3D bevel (light top/left, dark
     * right/bottom for OUTSET/RIDGE; the reverse for INSET/GROOVE). The groove/
     * ridge/inset/outset variants are approximations (no real lighting or bevel
     * geometry), but convey the intended visual direction. */
    double bt = box_edge_px(bx->bord_tw), br = box_edge_px(bx->bord_rw);
    double bb = box_edge_px(bx->bord_bw), bl = box_edge_px(bx->bord_lw);
    const double bw[4] = { bt, br, bb, bl };
    const int    bs[4] = { bx->bord_ts, bx->bord_rs, bx->bord_bs, bx->bord_ls };
    const int    bc[4] = { bx->bord_tc, bx->bord_rc, bx->bord_bc, bx->bord_lc };
    int uniform = rad > 0.0 && bt > 0.0 && bt == br && bt == bb && bt == bl &&
                  box_line_visible(bs[0]) && bs[0] == bs[1] && bs[0] == bs[2] &&
                  bs[0] == bs[3] && bc[0] == bc[1] && bc[0] == bc[2] && bc[0] == bc[3];
    /* A `transparent` border keeps its width (layout already took it) and paints
     * nothing; folding the sentinel into the default grey drew a frame the author
     * had explicitly made invisible (`border:1px solid rgba(0,0,0,0)`). */
    if (uniform && bc[0] == CC_COLOR_TRANSPARENT) return;
    if (!uniform && paint_mitred_borders(cr, bx, x, y, w, h, rad, radius_c, th)) return;
    if (uniform) {
        int style = bs[0];
        int col = bc[0] >= 0 ? bc[0] : border_default_color(th);
        set_packed_rgba(cr, col);
        cairo_set_line_width(cr, bt);
        if (style == CSS_BST_DASHED) {
            double on = 4.0 * bt, off = 2.0 * bt;
            cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
        } else if (style == CSS_BST_DOTTED) {
            cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
            cairo_set_dash(cr, (double[]){ 0.0, bt * 2.0 }, 2, 0.0);
        } else if (style == CSS_BST_DOUBLE) {
            double third = bt / 3.0;
            cairo_set_line_width(cr, third);
            double inner_rad_outer = rad - bt / 2.0 + third / 2.0;
            double inner_rad_inner = rad - bt / 2.0 - third / 2.0;
            box_path(cr, x + bt / 2.0 - third / 2.0, y + bt / 2.0 - third / 2.0,
                     w - bt + third, h - bt + third,
                     inner_rad_outer > 0.0 ? inner_rad_outer : 0.0);
            cairo_stroke(cr);
            set_packed_rgba(cr, col);
            cairo_set_line_width(cr, third);
            box_path(cr, x + bt / 2.0 + third / 2.0, y + bt / 2.0 + third / 2.0,
                     w - bt - third, h - bt - third,
                     inner_rad_inner > 0.0 ? inner_rad_inner : 0.0);
            cairo_stroke(cr);
            return;
        } else {
            cairo_set_dash(cr, NULL, 0, 0.0);
        }
        /* The ring follows each corner's OWN radius, inset by half the line width: with
         * `border-radius:24px 24px 0 0` the bottom corners stay square. One shared radius
         * rounded all four whenever a border was present. */
        double ring_rc[4];
        for (int rk = 0; rk < 4; ++rk) {
            double ir = radius_c[rk] - bt / 2.0;
            ring_rc[rk] = ir > 0.0 ? ir : 0.0;
        }
        box_path4(cr, x + bt / 2.0, y + bt / 2.0, w - bt, h - bt, ring_rc);
        cairo_stroke(cr);
        cairo_set_dash(cr, NULL, 0, 0.0);
        cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    } else {
        for (int k = 0; k < 4; ++k) {
            double side_w = bw[k];
            if (side_w <= 0.0 || !box_line_visible(bs[k])) continue;
            if (bc[k] == CC_COLOR_TRANSPARENT) continue;
            int style = bs[k];
            int col = bc[k] >= 0 ? bc[k] : border_default_color(th);
            double x1, y1, x2, y2;
            if      (k == 0) { x1 = x; y1 = y + side_w / 2.0; x2 = x + w; y2 = y1; }
            else if (k == 1) { x1 = x + w - side_w / 2.0; y1 = y; x2 = x1; y2 = y + h; }
            else if (k == 2) { x1 = x; y1 = y + h - side_w / 2.0; x2 = x + w; y2 = y1; }
            else             { x1 = x + side_w / 2.0; y1 = y; x2 = x1; y2 = y + h; }
            if (style == CSS_BST_DASHED) {
                double on = 4.0 * side_w, off = 2.0 * side_w;
                cairo_set_dash(cr, (double[]){ on, off }, 2, 0.0);
            } else if (style == CSS_BST_DOTTED) {
                cairo_set_line_cap(cr, CAIRO_LINE_CAP_ROUND);
                cairo_set_dash(cr, (double[]){ 0.0, side_w * 2.0 }, 2, 0.0);
            } else if (style == CSS_BST_DOUBLE) {
                double third = side_w / 3.0;
                set_packed_rgba(cr, col);
                cairo_set_line_width(cr, third);
                if (k == 0 || k == 2) {
                    double dy = (k == 0) ? -third : third;
                    cairo_move_to(cr, x1, y1 + dy); cairo_line_to(cr, x2, y2 + dy); cairo_stroke(cr);
                    cairo_move_to(cr, x1, y1 - dy); cairo_line_to(cr, x2, y2 - dy); cairo_stroke(cr);
                } else {
                    double dx = (k == 1) ? -third : third;
                    cairo_move_to(cr, x1 + dx, y1); cairo_line_to(cr, x2 + dx, y2); cairo_stroke(cr);
                    cairo_move_to(cr, x1 - dx, y1); cairo_line_to(cr, x2 - dx, y2); cairo_stroke(cr);
                }
                continue;
            } else {
                cairo_set_dash(cr, NULL, 0, 0.0);
            }
            cairo_set_line_width(cr, side_w);
            /* GROOVE/RIDGE/INSET/OUTSET: adjust lightness per side based
             * on the 3D bevel convention (light top/left, dark right/bottom). */
            int is_3d = (style == CSS_BST_GROOVE || style == CSS_BST_RIDGE ||
                         style == CSS_BST_INSET || style == CSS_BST_OUTSET);
            if (is_3d) {
                int rev = (style == CSS_BST_INSET || style == CSS_BST_GROOVE);
                int is_lt = (k == 0 || k == 3);
                ui_rgb c = rgb_from_packed(col);
                double f = (is_lt == !rev) ? 0.6 : 1.4;
                double nr = c.r * f;
                double ng = c.g * f;
                double nb = c.b * f;
                if (nr > 1.0) nr = 1.0;
                if (ng > 1.0) ng = 1.0;
                if (nb > 1.0) nb = 1.0;
                set_rgb(cr, (ui_rgb){ nr, ng, nb });
            } else {
                set_packed_rgba(cr, col);
            }
            cairo_move_to(cr, x1, y1); cairo_line_to(cr, x2, y2); cairo_stroke(cr);
        }
        cairo_set_dash(cr, NULL, 0, 0.0);
        cairo_set_line_cap(cr, CAIRO_LINE_CAP_BUTT);
    }
}
