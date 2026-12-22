/* bui_control -- native form controls: their font, sizes and painting.
 *
 * Trusted side. Layout (bui_flow), painter (bui_paint) and hit-test (bui_nav) read the same
 * geometry from here, so a control never takes clicks where it is not painted. */

#define _GNU_SOURCE   /* M_PI */

#include "bui_shared.h"

/* Width of a painted text-input box: the preferred width clamped to the content. */
double input_box_width(double content_w) {
    return (content_w < UI_INPUT_WIDTH) ? content_w : UI_INPUT_WIDTH;
}

/* An author background or border on the control's OWN box replaces the native
 * chrome (what Firefox does for a styled text field): the box engine already
 * painted that decoration around the row, so the field spans the row's content
 * width. Otherwise the theme's field. */
static int input_author_face(const browser_window *w, const rd_block *b) {
    const pv_box_def *own = (b->own_box_id >= 0)
                          ? rd_box_at(w->doc, (size_t)b->own_box_id) : NULL;
    return !w->force_theme &&
           (b->ctl_bare ||
            (own != NULL &&
             (own->bg_rgb >= 0 || own->grad_n > 0 || own->bord_tw > 0 ||
              own->bord_rw > 0 || own->bord_bw > 0 || own->bord_lw > 0 ||
              own->border_radius > 0)));
}

/* The painted width of a text-like control row (draw_input_row): the hit-test reads
 * the same number, or a styled field only takes clicks on its first 180 px. */
double input_field_width(cairo_t *cr, const browser_window *w, const rd_block *b,
                         double content_w) {
    if (input_author_face(w, b) || cr == NULL) return content_w;
    double fw = field_chars_width(cr, &w->theme, b) + 2.0 * UI_INPUT_PAD;
    return (fw > content_w) ? content_w : fw;
}

/* The content width of a text field: its characters (20 unless size/cols says otherwise) at the
 * font's average advance, plus the slack Firefox keeps for a font of uneven glyphs. */
double field_chars_width(cairo_t *cr, const ui_theme *th, const rd_block *b) {
    double cols = (b->ctl_cols > 0) ? (double)b->ctl_cols : UI_FIELD_COLS;
    control_font(cr, th, b);
    if (b->font_family == CSS_FF_MONO)
        return cols * measure_slice(cr, "0", 1) + (b->input_type == PV_IN_TEXTAREA ? UI_AREA_SCROLL_W : 0.0);
    cairo_matrix_t m;
    cairo_get_font_matrix(cr, &m);
    double avg = (b->font_family == CSS_FF_SERIF) ? UI_FIELD_AVG_SERIF : UI_FIELD_AVG_ADVANCE;
    double adv = floor(avg * m.xx + 0.5);
    if (adv < 1.0) adv = 1.0;
    double pad = (adv > 2.0) ? 2.0 * adv - 4.0 : 0.0;
    return cols * adv + pad + (b->input_type == PV_IN_TEXTAREA ? UI_AREA_SCROLL_W : 0.0);
}

/* The height of a field's text: one line, or the rows of a textarea. line_h is its font's. */
double field_text_height(const rd_block *b, double line_h) {
    if (b->input_type != PV_IN_TEXTAREA) return line_h;
    return line_h * (double)(b->ctl_rows > 0 ? b->ctl_rows : UI_AREA_ROWS);
}

/* The native inset of a text field's content. One with a box of its own has its padding there. */
void control_pad(const browser_window *w, const rd_block *b, double *px, double *py) {
    *px = *py = UI_INPUT_PAD;
    if (!input_author_face(w, b)) return;
    *px = *py = 0.0;
}

/* Walks "value||label||value||label": returns the next label and its length and advances
 * *cursor, or NULL at the end. */
static const char *next_option(const char **cursor, const char **value, size_t *vlen,
                               size_t *llen) {
    const char *opts = *cursor;
    const char *sep = (opts != NULL && *opts != '\0') ? strstr(opts, "||") : NULL;
    if (sep == NULL) return NULL;
    const char *label = sep + 2;
    *value = opts;
    *vlen = (size_t)(sep - opts);
    *llen = strcspn(label, "|");
    const char *end = label + *llen;
    for (int bar = 0; bar < 2 && *end == '|'; ++bar) ++end;
    *cursor = end;
    return label;
}

/* A closed <select> is as wide as its widest option plus the arrow. */
double select_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double content_w) {
    control_font(cr, th, b);
    double widest = 0.0;
    const char *cur = b->select_opts, *val, *lbl;
    size_t vl, ll;
    while ((lbl = next_option(&cur, &val, &vl, &ll)) != NULL) {
        double lw = measure_slice(cr, lbl, ll);
        if (lw > widest) widest = lw;
    }
    double bw = widest + (b->own_box_id >= 0 ? UI_SELECT_BOX_ARROW_W : UI_SELECT_PAD_L + UI_SELECT_ARROW_W);
    return (bw > content_w) ? content_w : bw;
}

/* Selects the font a native control's text is drawn in: the UA control font unless the
 * author's cascade reached the control (render_doc carries it only under caps.css). Layout,
 * painter and hit-test all measure through here. */
void control_font(cairo_t *cr, const ui_theme *th, const rd_block *b) {
    /* body_font carries the page zoom. */
    double size = UI_CONTROL_FONT * th->body_font / UI_FONT_SIZE;
    if (b->font_scale > 0)
        size = (b->font_abs ? th->body_font : size) * (double)b->font_scale / CSS_FONT_ONE;
    content_font_ex(cr, size, b->bold, b->italic, b->font_family, b->fontface,
                    tsh_local_handle(b->font_list));
}

/* A button's label is what page_view resolved from the markup (HTML 4.10.5.1.18-21), never
 * an engine string: an empty value="" stays empty, as in Firefox. */
static const char *button_label(const rd_block *b) {
    return (b->text != NULL) ? b->text : "";
}

/* Width of a painted button: its label plus horizontal padding, clamped. */
double button_box_width(cairo_t *cr, const ui_theme *th, const rd_block *b,
                               double content_w) {
    control_font(cr, th, b);
    const char *label = button_label(b);
    double bw = measure_slice(cr, label, strlen(label));
    if (b->own_box_id < 0) bw += 2.0 * UI_BUTTON_HPAD;   /* else its box carries the padding */
    return (bw > content_w) ? content_w : bw;
}

/* The box of an author-styled control: an inline-block atom of its line, like the native one
 * (HTML Rendering 15.5), or -1 when the control has no such box. */
int control_atom_box(const rd_doc *doc, const rd_block *b) {
    if (b->kind != RD_INPUT || b->own_box_id < 0 || b->own_box_id != b->block_id ||
        rd_input_invisible(b->input_type))
        return -1;
    const pv_box_def *d = rd_box_at(doc, (size_t)b->own_box_id);
    return (d != NULL && d->display == CSS_DISP_INLINE_BLOCK) ? b->own_box_id : -1;
}

/* The max-content width of a control's content: what a line, a shrink-to-fit box and a flex
 * item reserve for it. */
double control_content_width(cairo_t *cr, const browser_window *w, const rd_block *b, double avail_w) {
    const ui_theme *th = &w->theme;
    switch (b->input_type) {
        case PV_IN_SUBMIT: case PV_IN_BUTTON:
            return button_box_width(cr, th, b, avail_w);
        case PV_IN_CHECKBOX: case PV_IN_RADIO:
            control_font(cr, th, b);
            return UI_TICK_SIZE + ((b->text != NULL && b->text[0] != '\0')
                           ? 4.0 + measure_slice(cr, b->text, strlen(b->text)) : 0.0);
        case PV_IN_SELECT:
            return select_box_width(cr, th, b, avail_w);
        case PV_IN_TEXT: case PV_IN_PASSWORD: case PV_IN_TEXTAREA: {
            double fw = field_chars_width(cr, th, b) +
                        (input_author_face(w, b) ? 0.0 : 2.0 * UI_INPUT_PAD);
            return (fw > avail_w) ? avail_w : fw;
        }
        default:
            return input_box_width(avail_w);
    }
}

/* The outer width a styled control takes in its line. */
double control_atom_width(cairo_t *cr, const browser_window *w, const rd_block *b,
                          double avail_w) {
    const pv_box_def *d = rd_box_at(w->doc, (size_t)b->own_box_id);
    double edge = box_pad_px(d->pad_l, d->pad_l_pct, avail_w) + box_edge_px(d->bord_lw) +
                  box_pad_px(d->pad_r, d->pad_r_pct, avail_w) + box_edge_px(d->bord_rw);
    double decl = bx_lp_px(d->box_w > 0 ? d->box_w : 0, d->box_w_pct, avail_w);
    if (decl > 0.0) return decl + (d->box_sizing == CSS_BOXS_BORDER ? 0.0 : edge);
    return control_content_width(cr, w, b, avail_w) + edge;
}

/* A checkbox or radio of UI_TICK_SIZE at (x, y), the native theme of Firefox: a white face with a
 * one-pixel border; checked, the accent fills the box under a white mark, or rings the dot. */
static void paint_tick(cairo_t *cr, const ui_theme *th, int radio, int checked, int focused,
                       double x, double y) {
    const double side = UI_TICK_SIZE, mid = side / 2.0, edge = 1.0;
    ui_rgb accent = th->link;
    ui_rgb rim = (checked || focused) ? accent : th->input_border;
    cairo_new_path(cr);
    if (radio) {
        cairo_arc(cr, x + mid, y + mid, mid, 0, 2 * M_PI);
        set_rgb(cr, rim);
        cairo_fill(cr);
        cairo_arc(cr, x + mid, y + mid, mid - (checked ? 2.0 * edge : edge), 0, 2 * M_PI);
        set_rgb(cr, th->input_bg);
        cairo_fill(cr);
        if (!checked) return;
        cairo_arc(cr, x + mid, y + mid, mid * 0.5, 0, 2 * M_PI);
        set_rgb(cr, accent);
        cairo_fill(cr);
        return;
    }
    bui_round_rect(cr, x, y, side, side, 2.0);
    set_rgb(cr, rim);
    cairo_fill(cr);
    if (!checked) {
        bui_round_rect(cr, x + edge, y + edge, side - 2.0 * edge, side - 2.0 * edge, edge);
        set_rgb(cr, th->input_bg);
        cairo_fill(cr);
        return;
    }
    set_rgb(cr, th->input_bg);
    cairo_set_line_width(cr, 2.0);
    cairo_move_to(cr, x + side * 0.22, y + side * 0.52);
    cairo_line_to(cr, x + side * 0.42, y + side * 0.72);
    cairo_line_to(cr, x + side * 0.78, y + side * 0.28);
    cairo_stroke(cr);
}

/* Firefox's UA face for a non-native button -- the same values PV_UA_CSS gives <button> --
 * unless the user forced the theme. */
static void paint_button_face(cairo_t *cr, const browser_window *w, double x, double y,
                              double bw, double bh) {
    if (w->force_theme) {
        set_rgb(cr, w->theme.button_bg);
        cairo_rectangle(cr, x, y, bw, bh);
        cairo_fill(cr);
        return;
    }
    const ui_rgb face = { 0xe9 / 255.0, 0xe9 / 255.0, 0xed / 255.0 };
    const ui_rgb edge = { 0x8f / 255.0, 0x8f / 255.0, 0x9d / 255.0 };
    const double rc4[4] = { 4.0, 4.0, 4.0, 4.0 };
    box_path4(cr, x + 0.5, y + 0.5, bw - 1.0, bh - 1.0, rc4);
    set_rgb(cr, face);
    cairo_fill_preserve(cr);
    set_rgb(cr, edge);
    cairo_set_line_width(cr, 1.0);
    cairo_stroke(cr);
}

/* How many bytes of `t` one line of a textarea holds: up to a newline, or the last space (or
 * whole character) that fits in maxw. At least one character, so the caller always advances. */
static size_t area_line_len(cairo_t *cr, const char *t, double maxw) {
    size_t n = strcspn(t, "\n"), fit = 0, brk = 0;
    if (n == 0 || measure_slice(cr, t, n) <= maxw) return n;
    while (fit < n) {
        size_t next = fit + 1;
        while (next < n && ((unsigned char)t[next] & 0xC0u) == 0x80u) ++next;
        if (fit > 0 && measure_slice(cr, t, next) > maxw) break;
        fit = next;
        if (t[fit - 1] == ' ') brk = fit;
    }
    return (brk > 0) ? brk : fit;
}

/* An author text colour with its alpha (the 7-bit transparency in the top byte, as the
 * text painter reads it): `color: transparent` on a field must paint nothing, never
 * the opaque black of its RGB half -- Brave Search hides its search box's text that way
 * and draws a mirror of it on top. */
static void set_fg_packed(cairo_t *cr, int fg) {
    ui_rgb c = rgb_from_packed(fg & 0xffffff);
    double a = 1.0 - (double)((fg >> 24) & 0x7f) / 127.0;
    cairo_set_source_rgba(cr, c.r, c.g, c.b, a);
}

/* The text of a textarea, or its placeholder: wrapped lines from the top, with the caret. */
static void draw_area_text(cairo_t *cr, const browser_window *w, const rd_block *b, int author_face,
                           int focused, size_t cursor, const char *val, double x, double y,
                           double maxw, double bottom) {
    const ui_theme *th = &w->theme;
    int use_ph = (val[0] == '\0' && b->text != NULL);
    const char *t = use_ph ? b->text : val;
    int themed = w->force_theme;
    if (use_ph && b->ph_color >= 0 && !themed) set_rgb(cr, rgb_from_packed(b->ph_color));
    else if (use_ph) set_rgb(cr, th->input_placeholder);
    else if ((b->fg_rgb > 0 || (author_face && b->fg_rgb == 0)) && !themed) set_fg_packed(cr, b->fg_rgb);
    else set_rgb(cr, th->input_text);
    cairo_font_extents_t fe;
    cairo_font_extents(cr, &fe);
    size_t off = 0;
    int caret = focused;
    for (; y - fe.ascent < bottom; y += fe.height) {
        size_t n = area_line_len(cr, t + off, maxw);
        int hard = (t[off + n] == '\n'), last = (t[off + n] == '\0');
        if (n > 0 && !(use_ph && b->ph_color == PV_PH_HIDDEN)) draw_slice(cr, x, y, t + off, n);
        if (caret && (last || cursor < off + n || (hard && cursor == off + n))) {
            size_t c = (use_ph || cursor < off) ? 0 : (cursor - off > n) ? n : cursor - off;
            cairo_save(cr);
            set_rgb(cr, (b->caret_color >= 0 && !themed) ? rgb_from_packed(b->caret_color) : th->caret);
            cairo_rectangle(cr, x + measure_slice(cr, t + off, c), y - fe.ascent, 1.5, fe.height);
            cairo_fill(cr);
            cairo_restore(cr);
            caret = 0;
        }
        if (last) break;
        off += n + (hard ? 1 : 0);
    }
}

/* Paints one form control row: a filled button, or a bordered editable text box
 * with its value (masked for passwords), placeholder, and caret when focused. */
void draw_input_row(cairo_t *cr, browser_window *w, const rd_block *b,
                           double left, double content_w, double ry,
                           double ascent, double height) {
    const ui_theme *th = &w->theme;
    int focused = (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count
                   && w->inputs[w->focused_input].blk == b);
    /* Author opacity on the box that wraps this input: 0 = hidden. */
    if (b->block_id >= 0) {
        const pv_box_def *def = rd_box_at(w->doc, (size_t)b->block_id);
        if (def != NULL && def->opacity == 0) return;
    }

    if (b->input_type == PV_IN_SUBMIT || b->input_type == PV_IN_BUTTON) {
        const char *label = button_label(b);
        double bw = button_box_width(cr, th, b, content_w);
        int styled = input_author_face(w, b);
        double tw = measure_slice(cr, label, strlen(label));
        if (styled) bw = content_w;
        if (!styled) paint_button_face(cr, w, left, ry, bw, height);
        cairo_save(cr);
        cairo_rectangle(cr, left, ry, bw, height);
        cairo_clip(cr);
        if (w->force_theme) set_rgb(cr, th->button_text);
        else if (b->fg_rgb >= 0) set_fg_packed(cr, b->fg_rgb);
        else set_rgb(cr, (ui_rgb){ 0.0, 0.0, 0.0 });
        control_font(cr, th, b);
        double bpx, bpy;
        control_pad(w, b, &bpx, &bpy);
        double lead = (bw > tw) ? (bw - tw) / 2.0 : 0.0;   /* a button centres its label */
        draw_slice(cr, left + lead, ry + ascent + bpy, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_CHECKBOX || b->input_type == PV_IN_RADIO) {
        /* Checkbox: square box; Radio: circle. Both 14×14 px, UX clickable. */
        double bx = left, by = ry + (height - UI_TICK_SIZE) * 0.5;
        int is_checked = (b->checked >= 1) ? 1 : 0;
        for (size_t ci = 0; ci < w->input_count; ++ci)       /* the live state wins over the markup */
            if (w->inputs[ci].blk == b) { is_checked = w->inputs[ci].checked; break; }
        paint_tick(cr, th, b->input_type == PV_IN_RADIO, is_checked, focused, bx, by);
        /* Label after the widget */
        if (b->text != NULL && b->text[0] != '\0') {
            set_rgb(cr, th->input_text);
            control_font(cr, th, b);
            draw_slice(cr, bx + 18.0, ry + ascent + UI_INPUT_PAD, b->text, strlen(b->text));
        }
        return;
    }

    if (b->input_type == PV_IN_SELECT) {
        double bw = input_author_face(w, b) ? content_w
                                            : select_box_width(cr, th, b, content_w);
        if (!input_author_face(w, b)) paint_button_face(cr, w, left, ry, bw, height);
        char selbuf[128];
        const char *shown = selbuf;
        selbuf[0] = '\0';
        const char *cur = b->select_opts, *oval, *lbl;
        const char *needle = (b->value != NULL) ? b->value : "";
        size_t vl, ll;
        while ((lbl = next_option(&cur, &oval, &vl, &ll)) != NULL) {
            if (vl != strlen(needle) || memcmp(oval, needle, vl) != 0) continue;
            size_t cp = (ll < sizeof selbuf - 1) ? ll : sizeof selbuf - 1;
            memcpy(selbuf, lbl, cp);
            selbuf[cp] = '\0';
            break;
        }
        if (selbuf[0] == '\0' && b->value != NULL && b->value[0] != '\0')
            shown = b->value;
        if (shown[0] == '\0' && b->text != NULL) shown = b->text;
        if (w->force_theme) set_rgb(cr, th->button_text);
        else if (b->fg_rgb >= 0) set_fg_packed(cr, b->fg_rgb);
        else set_rgb(cr, (ui_rgb){ 0.0, 0.0, 0.0 });
        control_font(cr, th, b);
        cairo_save(cr);
        double ppx, ppy;
        control_pad(w, b, &ppx, &ppy);
        int boxed = input_author_face(w, b);
        double arrow_w = boxed ? UI_SELECT_BOX_ARROW_W : UI_SELECT_ARROW_W;
        double lx = left + (boxed ? ppx : UI_SELECT_PAD_L);
        cairo_rectangle(cr, left, ry, bw - arrow_w, height);
        cairo_clip(cr);
        draw_slice(cr, lx, ry + ascent + ppy, shown, strlen(shown));
        cairo_restore(cr);
        /* The arrow: a chevron in the text colour. */
        double ax = left + bw - UI_SELECT_CHEVRON_W - (boxed ? 1.0 : 7.0), ay = ry + height * 0.5;
        cairo_move_to(cr, ax, ay - 2.0);
        cairo_line_to(cr, ax + 4.0, ay + 2.0);
        cairo_line_to(cr, ax + UI_SELECT_CHEVRON_W, ay - 2.0);
        cairo_set_line_width(cr, 1.5);
        cairo_stroke(cr);
        return;
    }

    if (b->input_type == PV_IN_PROGRESS || b->input_type == PV_IN_METER) {
        double bar_w = input_box_width(content_w);
        if (bar_w < 20.0) bar_w = 20.0;
        double bar_h = height - 4.0;
        if (bar_h < 4.0) bar_h = 4.0;
        double bar_x = left;
        double bar_y = ry + (height - bar_h) * 0.5;

        /* Parse value and max (the same fields used by the text-input fallthrough) */
        double val_d = 0.0, max_d = 1.0;
        if (b->value != NULL) val_d = atof(b->value);
        if (b->input_type == PV_IN_PROGRESS) {
            if (b->text != NULL && b->text[0] != '\0') max_d = atof(b->text);
        } else {
            /* meter: text holds "min,max,low,high,optimum" */
            double min_d = 0.0, low_d = 0.0, high_d = 0.0, opt_d = 0.0;
            if (b->text != NULL && b->text[0] != '\0') {
                int nf = sscanf(b->text, "%lf,%lf,%lf,%lf,%lf",
                                &min_d, &max_d, &low_d, &high_d, &opt_d);
                (void)nf;
            }
            if (max_d <= min_d) max_d = min_d + 1.0;
            if (val_d < min_d) val_d = min_d;
            if (val_d > max_d) val_d = max_d;
            double span = max_d - min_d;
            double ratio = (span > 0.0) ? (val_d - min_d) / span : 0.0;

            /* Background track */
            set_rgb(cr, th->input_bg);
            cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
            cairo_fill(cr);

            /* Determine color band: green (good), yellow (warn), red (danger)
             * using low/high as the "good" range and optimum for coloring. */
            ui_rgb fill_col = { 0.4, 0.8, 0.3 }; /* green default */
            int has_low = (low_d > min_d && low_d <= max_d);
            int has_high = (high_d >= min_d && high_d < max_d);
            double good_low = has_low ? low_d : min_d;
            double good_high = has_high ? high_d : max_d;

            if (val_d < good_low) {
                /* Below the low threshold: yellow if optimum is high, red otherwise */
                fill_col = (opt_d >= good_high) ? (ui_rgb){0.9, 0.7, 0.1} : (ui_rgb){0.9, 0.3, 0.2};
            } else if (val_d > good_high) {
                /* Above the high threshold: yellow if optimum is low, red otherwise */
                fill_col = (opt_d <= good_low) ? (ui_rgb){0.9, 0.7, 0.1} : (ui_rgb){0.9, 0.3, 0.2};
            }

            double fill_w = ratio * bar_w;
            if (fill_w > 0.0) {
                cairo_set_source_rgb(cr, fill_col.r, fill_col.g, fill_col.b);
                cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
                cairo_fill(cr);
            }

            /* Thin border */
            set_rgb(cr, th->input_border);
            cairo_set_line_width(cr, 1.0);
            cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
            cairo_stroke(cr);

            /* Label: value/max */
            char label[64];
            cairo_save(cr);
            control_font(cr, th, b);
            cairo_font_extents_t fe;
            cairo_font_extents(cr, &fe);
            int nw = snprintf(label, sizeof label, "%.*g/%.*g",
                              (val_d == (int)val_d) ? 0 : 2, val_d,
                              (max_d == (int)max_d) ? 0 : 2, max_d);
            (void)nw;
            set_rgb(cr, th->input_text);
            double lx = bar_x + 4.0;
            double ly = bar_y + (bar_h - fe.height) * 0.5 + fe.ascent;
            draw_slice(cr, lx, ly, label, strlen(label));
            cairo_restore(cr);
            return;
        }

        if (max_d <= 0.0) max_d = 1.0;
        if (val_d < 0.0) val_d = 0.0;
        if (val_d > max_d) val_d = max_d;
        double ratio = val_d / max_d;

        /* Background track (unfilled portion) */
        set_rgb(cr, th->input_bg);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_fill(cr);

        /* Filled portion */
        if (ratio > 0.0) {
            double fill_w = ratio * bar_w;
            if (fill_w < 1.0 && ratio > 0.0) fill_w = 1.0;
            set_rgb(cr, th->link);
            cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
            cairo_fill(cr);
        }

        /* Thin border */
        set_rgb(cr, th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_stroke(cr);

        /* Label: value / max */
        char label[64];
        cairo_save(cr);
        control_font(cr, th, b);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        int nw = snprintf(label, sizeof label, "%.*g / %.*g",
                          (val_d == (int)val_d) ? 0 : 2, val_d,
                          (max_d == (int)max_d) ? 0 : 2, max_d);
        (void)nw;
        set_rgb(cr, th->input_text);
        double lx = bar_x + 4.0;
        double ly = bar_y + (bar_h - fe.height) * 0.5 + fe.ascent;
        draw_slice(cr, lx, ly, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_RANGE) {
        double bar_w = input_box_width(content_w);
        if (bar_w < 40.0) bar_w = 40.0;
        double bar_h = 6.0;
        double thumb_r = 8.0;
        double bar_x = left;
        double bar_y = ry + (height - bar_h) * 0.5;

        double val_d = 0.0, min_d = 0.0, max_d = 100.0;
        if (b->value != NULL) val_d = atof(b->value);
        if (b->text != NULL && b->text[0] != '\0') {
            double tmin = 0.0, tmax = 100.0;
            int nf = sscanf(b->text, "%lf,%lf", &tmin, &tmax);
            if (nf >= 1) min_d = tmin;
            if (nf >= 2) max_d = tmax;
        }
        if (max_d <= min_d) max_d = min_d + 1.0;
        if (val_d < min_d) val_d = min_d;
        if (val_d > max_d) val_d = max_d;
        double ratio = (max_d > min_d) ? (val_d - min_d) / (max_d - min_d) : 0.0;

        /* Track background */
        set_rgb(cr, th->input_bg);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_fill(cr);

        /* Track fill (highlighted portion up to value) */
        if (ratio > 0.0) {
            double fill_w = ratio * bar_w;
            if (fill_w < 1.0) fill_w = 1.0;
            set_rgb(cr, th->link);
            cairo_rectangle(cr, bar_x, bar_y, fill_w, bar_h);
            cairo_fill(cr);
        }

        /* Track border */
        set_rgb(cr, th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_rectangle(cr, bar_x, bar_y, bar_w, bar_h);
        cairo_stroke(cr);

        /* Thumb (circle) at the value position */
        double thumb_cx = bar_x + ratio * bar_w;
        double thumb_cy = bar_y + bar_h / 2.0;
        set_rgb(cr, th->button_bg);
        cairo_arc(cr, thumb_cx, thumb_cy, thumb_r, 0.0, 2.0 * M_PI);
        cairo_fill(cr);
        set_rgb(cr, th->text);
        cairo_set_line_width(cr, 1.5);
        cairo_arc(cr, thumb_cx, thumb_cy, thumb_r, 0.0, 2.0 * M_PI);
        cairo_stroke(cr);

        /* Value label */
        char label[32];
        cairo_save(cr);
        content_font(cr, UI_CONTROL_FONT - 2.0, 0, 0, CSS_FF_UNSET, 0);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        int nw = snprintf(label, sizeof label, "%.*g",
                          (val_d == (int)val_d) ? 0 : 2, val_d);
        (void)nw;
        set_rgb(cr, th->input_text);
        double lx = bar_x + bar_w + 8.0;
        double ly = ry + (height - fe.height) * 0.5 + fe.ascent;
        draw_slice(cr, lx, ly, label, strlen(label));
        cairo_restore(cr);
        return;
    }

    if (b->input_type == PV_IN_LEGEND) {
        const char *legend = (b->text != NULL && b->text[0] != '\0') ? b->text
                           : (b->value != NULL ? b->value : "");
        if (legend[0] == '\0') return;
        cairo_save(cr);
        content_font(cr, UI_CONTROL_FONT, 1, 0, CSS_FF_UNSET, 0); /* bold */
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        double lx = left + 4.0;
        double ly = ry + ascent - 1.0;
        /* White background behind the legend text so it covers the border line */
        double tw = measure_slice(cr, legend, strlen(legend));
        set_rgb(cr, th->content_bg);
        cairo_rectangle(cr, lx - 2.0, ly - fe.ascent, tw + 4.0, fe.height);
        cairo_fill(cr);
        set_rgb(cr, th->text);
        draw_slice(cr, lx, ly, legend, strlen(legend));
        cairo_restore(cr);
        return;
    }

    int author_face = input_author_face(w, b);
    double bw = input_field_width(cr, w, b, content_w);
    if (!author_face) {
        set_rgb(cr, focused ? th->input_bg_focused : th->input_bg);
        static const double corner[4] = { UI_FIELD_RADIUS, UI_FIELD_RADIUS, UI_FIELD_RADIUS, UI_FIELD_RADIUS };
        box_path4(cr, left + 0.5, ry + 0.5, bw - 1.0, height - 1.0, corner);
        cairo_fill_preserve(cr);
        set_rgb(cr, focused ? th->link : th->input_border);
        cairo_set_line_width(cr, 1.0);
        cairo_stroke(cr);
    }

    ui_input_state *st = find_input_state(w, b);
    const char *val = (st != NULL) ? tf_text(&st->field) : (b->value != NULL ? b->value : "");

    control_font(cr, th, b);
    cairo_save(cr);
    /* A styled field's text starts at its content edge: the native 2 px inset would clip
     * its first glyph. */
    double inset = author_face ? 0.0 : 2.0;
    cairo_rectangle(cr, left + inset, ry + 1.0, bw - 2.0 * inset, height - 2.0);
    cairo_clip(cr);
    double ppx, ppy;
    control_pad(w, b, &ppx, &ppy);
    double tx = left + ppx;
    double ty = ry + ascent + ppy;

    /* A password is shown as a run of '*' (one per value byte). */
    char maskbuf[TF_CAP];
    const char *shown = val;
    if (b->input_type == PV_IN_PASSWORD) {
        size_t vl = strlen(val);
        if (vl >= sizeof maskbuf) vl = sizeof maskbuf - 1;
        memset(maskbuf, '*', vl);
        maskbuf[vl] = '\0';
        shown = maskbuf;
    }

    if (b->input_type == PV_IN_TEXTAREA) {
        draw_area_text(cr, w, b, author_face, focused, (focused && st != NULL) ? tf_cursor(&st->field) : 0,
                       shown, tx, ty, bw - 2.0 * ppx, ry + height);
        cairo_restore(cr);
        return;
    }

    /* text-align places the value (or the placeholder) while it fits its field. */
    int use_ph = (shown[0] == '\0' && b->text != NULL && b->text[0] != '\0');
    const char *line = use_ph ? b->text : shown;
    double slack = bw - 2.0 * ppx - measure_slice(cr, line, strlen(line));
    if (slack > 0.0 && b->text_align == CSS_ALIGN_CENTER)     tx += slack / 2.0;
    else if (slack > 0.0 && b->text_align == CSS_ALIGN_RIGHT) tx += slack;

    if (use_ph) {
        /* ::placeholder: hidden (opacity 0 / transparent), the author's color, or
         * the theme's (rd_block.ph_color, caps.css-gated upstream). */
        if (b->ph_color != PV_PH_HIDDEN || w->force_theme) {
            if (b->ph_color >= 0 && !w->force_theme)
                set_rgb(cr, rgb_from_packed(b->ph_color));
            else if (author_face && b->fg_rgb >= 0)   /* Firefox: currentcolor at 54 % */
                set_rgb_alpha(cr, rgb_from_packed(b->fg_rgb), UI_PLACEHOLDER_OPACITY);
            else
                set_rgb(cr, th->input_placeholder);
            draw_slice(cr, tx, ty, b->text, strlen(b->text));
        }
    } else {
        /* Black is the UA's own colour: on a native field it stays the theme's. */
        if ((b->fg_rgb > 0 || (author_face && b->fg_rgb == 0)) && !w->force_theme) set_fg_packed(cr, b->fg_rgb);
        else set_rgb(cr, th->input_text);
        draw_slice(cr, tx, ty, shown, strlen(shown));
    }

    if (focused && st != NULL) {
        size_t cur = tf_cursor(&st->field);
        size_t slen = strlen(shown);
        if (cur > slen) cur = slen;
        double cx = tx + measure_slice(cr, shown, cur);
        cairo_font_extents_t fe;
        cairo_font_extents(cr, &fe);
        /* caret-color (2026-07-10): the author tint, already caps.css-gated by
         * rd_build (-1 = auto/off -> theme caret). */
        if (b->caret_color >= 0 && !w->force_theme)
            set_rgb(cr, rgb_from_packed(b->caret_color));
        else
            set_rgb(cr, th->caret);
        cairo_rectangle(cr, cx, ty - fe.ascent, 1.5, fe.height);
        cairo_fill(cr);
    }
    cairo_restore(cr);
}
