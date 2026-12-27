/*
 * tab_view_out -- the worker's writer of a derived view (spec/ipc_codec.md), the mirror of
 * tab_view_in: a field added to one is added to the other in the same change.
 */
#define _GNU_SOURCE

#include "tab_internal.h"

static int write_links(int wfd, const pv_links *l) {
    uint32_t h[4] = { (uint32_t)l->nhref, (uint32_t)l->n, (uint32_t)l->nblank, (uint32_t)l->npolicy };
    if (tab_write_full(wfd, h, sizeof h) != 0) return -1;
    for (size_t i = 0; i < l->nhref; ++i)
        if (write_field(wfd, l->href[i]) != 0) return -1;
    for (size_t i = 0; i < l->n; ++i) {
        int32_t e[2] = { (int32_t)l->entry[i].node, l->entry[i].href };
        if (tab_write_full(wfd, e, sizeof e) != 0) return -1;
    }
    for (size_t i = 0; i < l->nblank; ++i)
        if (tab_write_full(wfd, &l->blank[i], sizeof l->blank[i]) != 0) return -1;
    for (size_t i = 0; i < l->npolicy; ++i)
        if (tab_write_full(wfd, &l->policy[i], sizeof l->policy[i]) != 0) return -1;
    return 0;
}

static int write_motion(int wfd, const cmo_table *t) {
    uint32_t h[3] = { t->nnode ? (uint32_t)t->nspec : 0, t->nnode ? (uint32_t)t->nkf : 0, (uint32_t)t->nnode };
    if (tab_write_full(wfd, h, sizeof h) != 0) return -1;
    if (h[2] == 0) return 0;
    if (h[0] && tab_write_full(wfd, t->spec, h[0] * sizeof *t->spec) != 0) return -1;
    if (h[1] && tab_write_full(wfd, t->kf, h[1] * sizeof *t->kf) != 0) return -1;
    return tab_write_full(wfd, t->node, h[2] * sizeof *t->node);
}

static int write_view_raw(int wfd, const pv_view *v);

int write_view(int wfd, const pv_view *v) {
    int saved_armed = tl_wbuf.armed, saved_fd = tl_wbuf.fd;
    tl_wbuf.fd = wfd;
    tl_wbuf.len = 0;
    tl_wbuf.armed = 1;
    int rc = write_view_raw(wfd, v);
    if (tab_wflush() != 0) rc = -1;
    tl_wbuf.armed = saved_armed;
    tl_wbuf.fd = saved_fd;
    return rc;
}

static int write_view_raw(int wfd, const pv_view *v) {
    size_t n = pv_count(v);
    if (tab_write_full(wfd, &n, sizeof n) != 0) return -1;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(v, i);
        int32_t head[6] = {
            (int32_t)r->kind, (int32_t)r->heading, (int32_t)r->bold,
            (int32_t)r->italic, (int32_t)r->indent, (int32_t)r->block_break,
        };
        /* Block A: fixed-width scalars between the head strings and the grid array
         * (image dims, colors, the whole text-presentation set, container params). */
        int32_t a[TAB_WIRE_A_N] = {
            (int32_t)r->img_w, (int32_t)r->img_h, (int32_t)r->fg_rgb, (int32_t)r->bg_rgb,
            (int32_t)r->text_align, (int32_t)r->font_scale, (int32_t)r->line_scale,
            (int32_t)r->text_decoration, (int32_t)r->font_family, (int32_t)r->text_transform,
            (int32_t)r->letter_spacing, (int32_t)r->word_spacing,
            (int32_t)r->shadow_dx, (int32_t)r->shadow_dy, (int32_t)r->shadow_color,
            (int32_t)r->opacity, (int32_t)r->valign, (int32_t)r->text_indent,
            (int32_t)r->white_space, (int32_t)r->text_overflow, (int32_t)r->word_break,
            (int32_t)r->text_decoration_color, (int32_t)r->text_decoration_style,
            (int32_t)r->text_decoration_thickness,
            (int32_t)r->tab_size, (int32_t)r->direction, (int32_t)r->font_variant,
            (int32_t)r->list_style_pos, (int32_t)r->image_rendering, (int32_t)r->caret_color,
            (int32_t)r->object_fit,
            (int32_t)r->cont_id, (int32_t)r->cont_display, (int32_t)r->cont_gap,
            (int32_t)r->cont_justify, (int32_t)r->cont_cols, (int32_t)r->cont_rows,
            /* inherited visibility (appended; read_view mirrors this) */
            (int32_t)r->visibility,
            (int32_t)r->object_pos,
            (int32_t)r->text_underline_offset,
        };
        int32_t gtw[PV_GRID_TRACKS + 1];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk)
            gtw[gk] = (int32_t)r->cont_col_w[gk];
        gtw[PV_GRID_TRACKS] = (int32_t)r->grid_span;
        /* Block B: fixed-width scalars after the grid array (flex item, float, author
         * box model, block/node id, form control). */
        int32_t b[TAB_WIRE_B_N] = {
            (int32_t)r->flex_grow, (int32_t)r->flex_shrink, (int32_t)r->flex_basis,
            (int32_t)r->flex_order, (int32_t)r->flex_direction, (int32_t)r->cont_item,
            (int32_t)r->cont_wrap, (int32_t)r->cont_row_gap, (int32_t)r->cont_align_items,
            (int32_t)r->flex_align_self,
            (int32_t)r->float_side, (int32_t)r->float_id, (int32_t)r->float_clear,
            (int32_t)r->box_l, (int32_t)r->box_r, (int32_t)r->box_w, (int32_t)r->box_center,
            (int32_t)r->box_mt, (int32_t)r->box_mb, (int32_t)r->box_w_pct,
            (int32_t)r->block_id, (int32_t)r->node_id,
            (int32_t)r->input_type, (int32_t)r->form_id, (int32_t)r->form_method,
            (int32_t)r->checked,
            (int32_t)r->row_span,
            /* gradient text, 2026-07-19 (appended; read_view mirrors this) */
            (int32_t)r->grad_text_n, (int32_t)r->grad_text_angle,
            (int32_t)r->grad_text_c[0], (int32_t)r->grad_text_c[1],
            (int32_t)r->grad_text_c[2], (int32_t)r->grad_text_c[3],
            /* the box enclosing this run's flex/grid container (appended) */
            (int32_t)r->cont_box_id,
            /* font-size absolute flag, 2026-07-31 (appended; read_view mirrors this).
             * Without it an author `font-size:40px` on an <h1> reached the painter as
             * a bare 250% and got multiplied by the UA heading scale -> 80px. */
            (int32_t)r->font_abs,
            /* user-agent box identity of the source block, 2026-08-10 (appended;
             * read_view mirrors this). Without it the painter cannot tell a <div>
             * from a <p> and gives both a paragraph's 1em margins. */
            (int32_t)r->ua_tag,
            /* <length-percentage> halves of the run's box placement,
             * 2026-08-12 (appended; read_view mirrors this). */
            (int32_t)r->box_l_pct, (int32_t)r->box_r_pct,
            (int32_t)r->box_mt_pct, (int32_t)r->box_mb_pct,
            /* Resolved named-grid cell, 2026-08-14 (appended; read_view mirrors
             * this). -1/-1 = auto-placed. */
            (int32_t)r->grid_row_start, (int32_t)r->grid_col_start,
            /* The replaced element's OWN box, 2026-08-15 (appended; read_view
             * mirrors this). Distinct from block_id -- see pv_run.own_box_id. An
             * unavailable <img> reads its declared width and aspect-ratio from it,
             * which is what keeps a blocked thumbnail the size its author reserved
             * instead of collapsing to a text-height bar. */
            (int32_t)r->own_box_id,
            /* Out-of-flow subtree membership (appended; read_view mirrors
             * this). See pv_run.oof_subtree. */
            (int32_t)r->oof_subtree,
            /* The float founder's own horizontal margins, 2026-09-07 (appended;
             * read_view mirrors this). See pv_run.float_ml. Without them the
             * band packer sizes border boxes and a negative-margin pull-up
             * (the holy-grail rail) wraps below instead of beside. */
            (int32_t)r->float_ml, (int32_t)r->float_ml_pct,
            (int32_t)r->float_mr, (int32_t)r->float_mr_pct,
            /* The OUTERMOST float founder, 2026-09-07 (appended; read_view
             * mirrors this). See pv_run.float_oid. Without it the painter
             * cannot see that an inner float lives inside a pulled outer
             * column, so the rail lays out below the articles instead of
             * beside them. */
            (int32_t)r->float_oid, (int32_t)r->float_oside,
            (int32_t)r->float_oml, (int32_t)r->float_oml_pct,
            (int32_t)r->float_omr, (int32_t)r->float_omr_pct,
            /* Main-axis auto margins of the flex item, 2026-09-29 (appended;
             * read_view mirrors this). See pv_run.flex_mauto. */
            (int32_t)r->flex_mauto,
            /* max-width as its own <length-percentage>, tanda 40 (appended;
             * read_view mirrors this). See pv_run.box_mw. */
            (int32_t)r->box_mw, (int32_t)r->box_mw_pct,
            /* Author @font-face match, spec/webfont.md (appended; read_view
             * mirrors this). See pv_run.fontface. A wf_name_hash, 0 = none;
             * bits ride the int32 channel untouched. */
            (int32_t)r->fontface,
            /* ::placeholder color of a text control, tanda 43 (appended;
             * read_view mirrors this). See pv_run.ph_color. */
            (int32_t)r->ph_color,
            /* text-wrap-style: balance, tanda 43 (appended). */
            /* bit 0 = text_balance; bit 1 = ctl_bare (the control's frame was cleared);
             * bit 2 = bg_inline (the background is an inline element's); bit 3 = ctl_dark;
             * bit 4 = unselectable; bits 5-6 = ctl_lock. */
            (int32_t)(r->text_balance | (r->ctl_bare << 1) | ((r->bg_inline & 1) << 2) | (r->ctl_dark << 3) | (r->unselectable << 4) | ((r->ctl_lock & 3) << 5)),
            /* the image's height is its CSS px height, tanda 43 (appended). */
            (int32_t)(r->img_h_css | (r->img_inline << 1) | (r->img_lazy << 2) | (r->img_strut << 3) | ((r->media & 3) << 5)),
            /* the float founder's own width halves, tanda 44 (appended). */
            (int32_t)r->float_w, (int32_t)r->float_w_pct, (int32_t)r->float_box,
            /* the empty line a <br> leaves, br-line tanda (appended). */
            (int32_t)r->br_line,
            /* the run's block element, br-line tanda (appended). */
            (int32_t)r->block_node,
            /* the item's justify-self (appended). */
            (int32_t)r->justify_self,
            /* the OUTERMOST float founder's own width halves (appended). */
            (int32_t)r->float_ow, (int32_t)r->float_ow_pct, (int32_t)r->float_obox,
            /* position:relative of the inline elements around the text (appended). */
            (int32_t)r->rel_dx, (int32_t)r->rel_dy,
            /* a text field's size in characters and lines (appended). */
            (int32_t)r->ctl_cols, (int32_t)r->ctl_rows,
            /* the hanging list marker (appended). */
            (int32_t)r->marker_len, (int32_t)r->marker_rgb,
            /* pv_run.clear_before (appended; read_view mirrors this). */
            (int32_t)r->clear_before,
            (int32_t)r->strut_fs, (int32_t)r->strut_lh, (int32_t)r->strut_family, (int32_t)r->strut_face
        };
        /* Wire order (unchanged): head, text|href|src|poster, A, grid, B,
         * select_opts|name|value. */
        if (tab_write_full(wfd, head, sizeof head) != 0
         || write_field(wfd, r->text) != 0
         || write_field(wfd, r->href) != 0
         || write_field(wfd, r->src) != 0
         || write_field(wfd, r->poster_src) != 0
         || tab_write_full(wfd, a, sizeof a) != 0
         || tab_write_full(wfd, gtw, sizeof gtw) != 0
         || tab_write_full(wfd, b, sizeof b) != 0
         || write_field(wfd, r->select_opts) != 0
         || write_field(wfd, r->name) != 0
         || write_field(wfd, r->value) != 0
         || write_field(wfd, r->font_list) != 0)
            return -1;
    }

    /* Box engine (Step D): the box TREE, after the run array. [nbox] then per box the
     * fixed-width fields in the SAME order read_view reconstructs them (the desync
     * gotcha). block_id is per-run above; here boxes[block_id] gives the decoration
     * + parent link. 2026-07-10 batch: 4 author-vertical-dimension fields appended
     * (height/min_h/max_h/min_w) -- the painter uses them in open_box. */
    size_t nb = pv_box_count(v);
    if (tab_write_full(wfd, &nb, sizeof nb) != 0) return -1;
    for (size_t bi = 0; bi < nb; ++bi) {
        const pv_box_def *bd = pv_box_at(v, bi);
        int32_t f[TAB_WIRE_BOX_F_N] = {
            (int32_t)bd->parent_id, (int32_t)bd->box_sizing,
            (int32_t)bd->pad_t, (int32_t)bd->pad_r, (int32_t)bd->pad_b, (int32_t)bd->pad_l,
            (int32_t)bd->bord_tw, (int32_t)bd->bord_rw, (int32_t)bd->bord_bw, (int32_t)bd->bord_lw,
            (int32_t)bd->bord_ts, (int32_t)bd->bord_rs, (int32_t)bd->bord_bs, (int32_t)bd->bord_ls,
            (int32_t)bd->bord_tc, (int32_t)bd->bord_rc, (int32_t)bd->bord_bc, (int32_t)bd->bord_lc,
            (int32_t)bd->border_radius,
            (int32_t)bd->bsh_dx, (int32_t)bd->bsh_dy, (int32_t)bd->bsh_blur,
            (int32_t)bd->bsh_spread, (int32_t)bd->bsh_color, (int32_t)bd->bsh_inset,
            (int32_t)bd->outline_w, (int32_t)bd->outline_style, (int32_t)bd->outline_color,
            (int32_t)bd->box_l, (int32_t)bd->box_r, (int32_t)bd->box_w, (int32_t)bd->box_center,
            (int32_t)bd->bg_rgb,
            /* positioning (appended; read_view reads these at the same indices) */
            (int32_t)bd->position,
            (int32_t)bd->inset_top, (int32_t)bd->inset_right,
            (int32_t)bd->inset_bottom, (int32_t)bd->inset_left,
            (int32_t)bd->z_index,
            /* visibility / overflow / cursor (appended; read_view mirrors this) */
            (int32_t)bd->visibility,
            (int32_t)bd->overflow_x, (int32_t)bd->overflow_y,
            (int32_t)bd->cursor,
            /* outline-offset + aspect-ratio (appended; read_view mirrors this) */
            (int32_t)bd->outline_offset,
            (int32_t)bd->aspect_num, (int32_t)bd->aspect_den,
            /* 2026-07-10 author vertical dimensions (appended; read_view mirrors this) */
            (int32_t)bd->box_h, (int32_t)bd->box_min_h, (int32_t)bd->box_max_h,
            (int32_t)bd->box_min_w,
            /* 2026-07-10 wiring batch: pointer-events (appended; read_view mirrors this) */
            (int32_t)bd->pointer_events,
            /* Hito 32: symbolic per-mille width cap (appended; read_view mirrors this) */
            (int32_t)bd->box_w_pct,
            /* linear-gradient background (2026-07-11; read_view mirrors this) */
            (int32_t)bd->grad_n, (int32_t)bd->grad_angle,
            (int32_t)bd->grad_c0, (int32_t)bd->grad_c1,
            (int32_t)bd->grad_c2, (int32_t)bd->grad_c3,
            /* box-level opacity, M1.1 increment 3 (appended; read_view mirrors this) */
            (int32_t)bd->opacity,
            /* mix-blend-mode / isolation, M1.1 increment 4 (appended; read_view mirrors) */
            (int32_t)bd->mix_blend, (int32_t)bd->isolation,
            /* transform translate offsets, M1.2 (appended; read_view mirrors this) */
            (int32_t)bd->transform_tx, (int32_t)bd->transform_ty,
            /* transform scale/rotate, M1.2b (appended; read_view mirrors this) */
            (int32_t)bd->transform_sx, (int32_t)bd->transform_sy,
            (int32_t)bd->transform_rotate,
            /* background-image size/repeat, 2026-07-16 (appended; read_view mirrors) */
            (int32_t)bd->bg_size, (int32_t)bd->bg_repeat,
            /* spec/motion.md 3 */
            (int32_t)bd->animated, (int32_t)bd->motion_key,
            /* filter, Phase R3 */
            (int32_t)bd->filter_blur, (int32_t)bd->filter_grayscale,
            /* background-position, R5a */
            (int32_t)bd->bg_pos_x, (int32_t)bd->bg_pos_y,
            /* radial gradient flag, R5c */
            (int32_t)bd->bg_grad_radial,
            /* gradient stop positions, R5d */
            (int32_t)bd->bg_grad_pos[0], (int32_t)bd->bg_grad_pos[1],
            (int32_t)bd->bg_grad_pos[2], (int32_t)bd->bg_grad_pos[3],
            /* Phase R3b: expanded filter functions */
            (int32_t)bd->filter_brightness, (int32_t)bd->filter_contrast,
            (int32_t)bd->filter_sepia, (int32_t)bd->filter_invert,
            (int32_t)bd->filter_saturate, (int32_t)bd->filter_hue_rotate,
            /* M1.2c: skew + transform-origin (appended; read_view mirrors this) */
            (int32_t)bd->transform_skx, (int32_t)bd->transform_sky,
            (int32_t)bd->transform_ox, (int32_t)bd->transform_oy,
            /* backdrop-filter blur, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->backdrop_blur,
            /* background alpha percent, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->bg_alpha,
            /* filter: drop-shadow, 2026-07-19 (appended; read_view mirrors) */
            (int32_t)bd->filter_drop_dx, (int32_t)bd->filter_drop_dy,
            (int32_t)bd->filter_drop_blur, (int32_t)bd->filter_drop_color,
            /* clip: rect() (P3) + explicit-height flag (Stage 2c), 2026-07-30.
             * These were set by page_view but never crossed the pipe: the read
             * side zero-filled them, and clip 0/0/0/0 (a VALID rect, not the
             * PV_LEN_UNSET sentinel) clipped every positioned box to nothing. */
            (int32_t)bd->clip_top, (int32_t)bd->clip_right,
            (int32_t)bd->clip_bottom, (int32_t)bd->clip_left,
            (int32_t)bd->box_h_set,
            /* css display, 2026-07-30 (appended; read_view mirrors). An
             * inline-level box shrink-wraps instead of filling its line. */
            (int32_t)bd->display,
            /* <length-percentage> halves, 2026-08-12 (appended; read_view
             * mirrors). A percentage cannot be resolved before layout, so it
             * crosses the pipe symbolically beside its px twin. */
            (int32_t)bd->box_l_pct, (int32_t)bd->box_r_pct,
            (int32_t)bd->box_min_w_pct,
            (int32_t)bd->pad_t_pct, (int32_t)bd->pad_r_pct,
            (int32_t)bd->pad_b_pct, (int32_t)bd->pad_l_pct,
            (int32_t)bd->inset_top_pct, (int32_t)bd->inset_right_pct,
            (int32_t)bd->inset_bottom_pct, (int32_t)bd->inset_left_pct,
            /* Multi-column container params, 2026-08-12 (appended; read_view
             * mirrors this). */
            (int32_t)bd->col_count, (int32_t)bd->col_width, (int32_t)bd->col_gap,
            (int32_t)bd->col_fill, (int32_t)bd->col_span,
            (int32_t)bd->col_rule_w, (int32_t)bd->col_rule_style,
            (int32_t)bd->col_rule_color,
            /* border-radius corners + their percentage halves, 2026-08-12
             * (appended; read_view mirrors this). */
            (int32_t)bd->border_radius_tr, (int32_t)bd->border_radius_br,
            (int32_t)bd->border_radius_bl,
            (int32_t)bd->radius_tl_pct, (int32_t)bd->radius_tr_pct,
            (int32_t)bd->radius_br_pct, (int32_t)bd->radius_bl_pct,
            /* translate() percentage halves, 2026-08-12. */
            (int32_t)bd->transform_tx_pct, (int32_t)bd->transform_ty_pct,
            /* line-clamp, 2026-08-12. */
            (int32_t)bd->line_clamp,
            /* The box's OWN vertical margins + the UA identity to fall back on,
             * 2026-08-14 (appended; read_view mirrors this). Without them the
             * painter has no margin to collapse against its neighbour and a
             * text-less decorated block loses its vertical spacing entirely. */
            (int32_t)bd->box_mt, (int32_t)bd->box_mb,
            (int32_t)bd->box_mt_pct, (int32_t)bd->box_mb_pct,
            (int32_t)bd->ua_tag, (int32_t)bd->font_px,
            /* background-position percentage halves + background-size's explicit
             * component pair, 2026-08-16 (appended; read_view mirrors this). */
            (int32_t)bd->bg_pos_x_pct, (int32_t)bd->bg_pos_y_pct,
            (int32_t)bd->bg_size_w, (int32_t)bd->bg_size_h,
            (int32_t)bd->bg_size_w_pct, (int32_t)bd->bg_size_h_pct,
            (int32_t)bd->node_id,
            /* max-width as its own <length-percentage>, tanda 40 (appended). */
            (int32_t)bd->box_mw, (int32_t)bd->box_mw_pct,
            /* explicit min-width (incl. 0), 2026-10-15 (read_view mirrors). */
            (int32_t)bd->box_min_w_set,
            /* the line's text-align for an inline-level box, tanda 43. */
            (int32_t)bd->line_align,
            (int32_t)bd->box_w_intrinsic,
            /* flex-column free-space share (read_view mirrors). */
            (int32_t)bd->col_grow, (int32_t)bd->col_mauto,
            /* box-shadow layer count + layers 2..4 (read_view mirrors). */
            (int32_t)bd->bsh_n,
            (int32_t)bd->bsh_x[0][0], (int32_t)bd->bsh_x[0][1], (int32_t)bd->bsh_x[0][2],
            (int32_t)bd->bsh_x[0][3], (int32_t)bd->bsh_x[0][4], (int32_t)bd->bsh_x[0][5],
            (int32_t)bd->bsh_x[1][0], (int32_t)bd->bsh_x[1][1], (int32_t)bd->bsh_x[1][2],
            (int32_t)bd->bsh_x[1][3], (int32_t)bd->bsh_x[1][4], (int32_t)bd->bsh_x[1][5],
            (int32_t)bd->bsh_x[2][0], (int32_t)bd->bsh_x[2][1], (int32_t)bd->bsh_x[2][2],
            (int32_t)bd->bsh_x[2][3], (int32_t)bd->bsh_x[2][4], (int32_t)bd->bsh_x[2][5],
            /* unresolved height percentage of an absolute box (read_view mirrors). */
            (int32_t)bd->box_h_pct,
            /* radial-gradient geometry, 2026-10-20 */
            (int32_t)bd->bg_rad_size, (int32_t)bd->bg_rad_cx, (int32_t)bd->bg_rad_cy,
            (int32_t)bd->bg_rad_rx, (int32_t)bd->bg_rad_ry,
            (int32_t)bd->canvas_bg,
            /* mask, 2026-10-20 */
            (int32_t)bd->mask_n, (int32_t)bd->mask_comp, (int32_t)bd->mask_clip,
            (int32_t)bd->mask_w[0], (int32_t)bd->mask_w[1], (int32_t)bd->mask_w[2],
            (int32_t)bd->mask_w[3], (int32_t)bd->mask_w[4], (int32_t)bd->mask_w[5],
            (int32_t)bd->mask_ref1,
            /* clip-path: inset() per-mille halves of the clip edges, 2026-10-21 */
            (int32_t)bd->clip_top_pm, (int32_t)bd->clip_right_pm,
            (int32_t)bd->clip_bottom_pm, (int32_t)bd->clip_left_pm,
            /* background-clip padding-box/content-box, 2026-10-24 (appended; read_view mirrors) */
            (int32_t)bd->bg_clip,
            /* mask-image url() layer geometry, tanda 83 (CSS_MG_* order) */
            (int32_t)bd->mask_geo[0], (int32_t)bd->mask_geo[1], (int32_t)bd->mask_geo[2],
            (int32_t)bd->mask_geo[3], (int32_t)bd->mask_geo[4], (int32_t)bd->mask_geo[5],
            (int32_t)bd->mask_geo[6], (int32_t)bd->mask_geo[7], (int32_t)bd->mask_geo[8],
            (int32_t)bd->mask_geo[9],
            /* static position of an inline-level out-of-flow box, tanda 108 */
            (int32_t)bd->oof_inline,
            /* a <button> centres its contents vertically, tanda 125 */
            (int32_t)bd->vcenter,
            /* the box reaches below its floats, tanda 126 */
            (int32_t)bd->holds_floats,
            (int32_t)bd->clear, (int32_t)bd->box_min_h_set,
            (int32_t)bd->box_max_h_zero, (int32_t)bd->legend, (int32_t)bd->valign,
            (int32_t)bd->ua_flow, (int32_t)bd->box_min_h_pct,
            /* the second background layer, tanda 160 (CSS_MG_* order) */
            (int32_t)bd->bg2_geo[0], (int32_t)bd->bg2_geo[1], (int32_t)bd->bg2_geo[2],
            (int32_t)bd->bg2_geo[3], (int32_t)bd->bg2_geo[4], (int32_t)bd->bg2_geo[5],
            (int32_t)bd->bg2_geo[6], (int32_t)bd->bg2_geo[7], (int32_t)bd->bg2_geo[8],
            (int32_t)bd->bg2_geo[9],
            (int32_t)bd->oof_mauto,
            (int32_t)bd->grad_more[0], (int32_t)bd->grad_more[1], (int32_t)bd->grad_more[2], (int32_t)bd->grad_more[3],
            (int32_t)bd->bg_grad_pos[4], (int32_t)bd->bg_grad_pos[5], (int32_t)bd->bg_grad_pos[6], (int32_t)bd->bg_grad_pos[7],
        };
        if (tab_write_full(wfd, f, sizeof f) != 0) return -1;
        /* background-image url() text, 2026-07-16: length-prefixed like the run
         * string fields above (bg_image_url is bounded PV_BG_URL_MAX but travels
         * as a normal string field, not padded raw bytes -- read_view bounds it
         * the same way read_field already bounds every other string here). */
        if (write_field(wfd, bd->bg_image_url) != 0) return -1;
        if (write_field(wfd, bd->bg_image_url2) != 0) return -1;
        if (write_field(wfd, bd->mask_url) != 0) return -1;
        if (write_field(wfd, bd->clip_shape) != 0) return -1;
        /* R8: ::before/::after generated content text. */
        if (write_field(wfd, bd->content_str) != 0) return -1;
        if (write_field(wfd, bd->content_before_str) != 0) return -1;
        if (write_field(wfd, bd->content_after_str) != 0) return -1;
    }

    /* Container table (2026-07-31), after the box tree: [ncont] then per container
     * its fixed-width fields, same order read_view reconstructs them. A run's
     * cont_id indexes this array; parent_id/parent_item make a nested container one
     * item of its parent. Without this the whole nesting feature would be invisible
     * on the far side -- the recurring "a field that does not cross the codec is a
     * dead feature" trap. */
    size_t nc = pv_cont_count(v);
    if (tab_write_full(wfd, &nc, sizeof nc) != 0) return -1;
    for (size_t ci = 0; ci < nc; ++ci) {
        const pv_cont_def *cd = pv_cont_at(v, ci);
        int32_t cf[34 + 3 * PV_GRID_TRACKS];
        size_t k = 0;
        cf[k++] = (int32_t)cd->parent_id;
        cf[k++] = (int32_t)cd->parent_item;
        cf[k++] = (int32_t)cd->display;
        cf[k++] = (int32_t)cd->gap;
        cf[k++] = (int32_t)cd->justify;
        cf[k++] = (int32_t)cd->cols;
        cf[k++] = (int32_t)cd->rows;
        cf[k++] = (int32_t)cd->direction;
        cf[k++] = (int32_t)cd->wrap;
        cf[k++] = (int32_t)cd->row_gap;
        cf[k++] = (int32_t)cd->align_items;
        cf[k++] = (int32_t)cd->align_content;
        cf[k++] = (int32_t)cd->justify_items;
        cf[k++] = (int32_t)cd->grid_flow;
        cf[k++] = (int32_t)cd->box_id;
        cf[k++] = (int32_t)cd->anon_row;
        cf[k++] = (int32_t)cd->is_table;
        cf[k++] = (int32_t)cd->box_own;
        cf[k++] = (int32_t)cd->is_item;
        /* item flex props of a nested container (2026-08-01; read_view mirrors). */
        cf[k++] = (int32_t)cd->item_grow;
        cf[k++] = (int32_t)cd->item_shrink;
        cf[k++] = (int32_t)cd->item_basis;
        cf[k++] = (int32_t)cd->item_order;
        cf[k++] = (int32_t)cd->item_align_self;
        cf[k++] = (int32_t)cd->item_mauto;
        cf[k++] = (int32_t)cd->item_col_start;
        cf[k++] = (int32_t)cd->item_col_span;
        cf[k++] = (int32_t)cd->item_row_start;
        cf[k++] = (int32_t)cd->item_row_span;
        cf[k++] = (int32_t)cd->node_id;
        cf[k++] = (int32_t)cd->item_justify_self;
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_w[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->row_h[gk];
        for (int gk = 0; gk < PV_GRID_TRACKS; ++gk) cf[k++] = (int32_t)cd->col_min[gk];
        cf[k++] = (int32_t)cd->auto_col;
        cf[k++] = (int32_t)cd->auto_col_min;
        cf[k++] = (int32_t)cd->outer_box;
        if (tab_write_full(wfd, cf, sizeof cf) != 0) return -1;
    }
    /* CSS 2.1 §14.2: canvas background + root <html> layout properties. These
     * are pv_view-level fields (not per-run or per-box). Written after the box
     * tree; read_view reads them in the same order. */
    {
        int32_t view_hdr[11] = {
            (int32_t)v->canvas_bg, (int32_t)v->html_max_width,
            (int32_t)v->html_margin_top, (int32_t)v->html_center,
            (int32_t)v->root_m[0], (int32_t)v->root_m[1],
            (int32_t)v->root_m[2], (int32_t)v->root_m[3],
            (int32_t)v->scroll_smooth,
            (int32_t)v->scroll_pad_top, (int32_t)v->scroll_pad_bottom,
        };
        if (tab_write_full(wfd, view_hdr, sizeof view_hdr) != 0) return -1;
    }
    /* The long data: images its boxes name (spec/data_refs.md): count, then each content. */
    {
        uint32_t nd = (uint32_t)v->data.n;
        if (tab_write_full(wfd, &nd, sizeof nd) != 0) return -1;
        for (uint32_t i = 0; i < nd; ++i)
            if (write_field(wfd, v->data.v[i].url) != 0) return -1;
    }
    /* Scripted canvas pixels (spec/js_canvas.md 4): count, then per canvas node/w/h + bytes. */
    {
        uint32_t ncanv = (uint32_t)pv_canvas_count(v);
        if (tab_write_full(wfd, &ncanv, sizeof ncanv) != 0) return -1;
        for (uint32_t i = 0; i < ncanv; ++i) {
            const pv_canvas *c = pv_canvas_at(v, i);
            int32_t hdr[3] = { c->node, (int32_t)c->w, (int32_t)c->h };
            if (tab_write_full(wfd, hdr, sizeof hdr) != 0
                || tab_write_full(wfd, c->data, (size_t)c->stride * c->h) != 0) return -1;
        }
    }
    return write_links(wfd, &v->links) == 0 ? write_motion(wfd, &v->motion) : -1;
}
