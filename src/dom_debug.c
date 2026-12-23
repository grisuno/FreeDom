/*
 * dom_debug — see include/dom_debug.h and spec/dom_debug.md.
 *
 * Pure formatter: walks an inert rd_doc and writes a deterministic, line-oriented
 * dump into a caller buffer with a bounded cursor that never overruns. No I/O, no
 * allocation. The only hostile bytes touched (block text/href) are emitted through a
 * truncating, control-byte-escaping field writer so one block stays one line.
 */

#include "dom_debug.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

#include "box_style.h"   /* bx_display */
#include "css.h"         /* css_align, css_border_style */
#include "flex_layout.h" /* fx_justify */
#include "page_view.h"   /* PV_LEN_UNSET, pv_box_def */

/* Bounded write cursor: `pos` bytes are committed to `out` (always leaving room for
 * the terminating NUL); `need` counts every byte that WOULD be written so the caller
 * gets snprintf semantics even when truncated. */
typedef struct dd_cursor {
    char  *out;
    size_t cap;
    size_t pos;
    size_t need;
} dd_cursor;

static void dd_putc(dd_cursor *c, char ch) {
    if (c->out != NULL && c->cap != 0 && c->pos + 1 < c->cap) c->out[c->pos++] = ch;
    c->need++;
}

static void dd_emit(dd_cursor *c, const char *s, size_t len) {
    for (size_t i = 0; i < len; ++i) dd_putc(c, s[i]);
}

static void dd_puts(dd_cursor *c, const char *s) {
    if (s == NULL) return;
    while (*s) dd_putc(c, *s++);
}

/* Formats short fixed fields (ints, hex colours, fixed tokens) only; the variable
 * hostile fields go through dd_field. Keeps `need` exact even on the impossible
 * overflow of the local buffer. */
static void dd_printf(dd_cursor *c, const char *fmt, ...) {
    char tmp[256];
    va_list ap;
    va_start(ap, fmt);
    int k = vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    if (k <= 0) return;
    size_t kn = (size_t)k;
    if (kn < sizeof tmp) {
        dd_emit(c, tmp, kn);
    } else {
        dd_emit(c, tmp, sizeof tmp - 1);
        c->need += kn - (sizeof tmp - 1);
    }
}

/* Emits a hostile, NUL-terminated string truncated to DD_FIELD_MAX bytes, with
 * control bytes (< 0x20 or 0x7f) rendered as '.', so the dump stays one line per
 * block and cannot be smeared by a malicious document. A trailing ellipsis marks
 * truncation. */
static void dd_field(dd_cursor *c, const char *s) {
    if (s == NULL) return;
    size_t i = 0;
    for (; s[i] != '\0' && i < DD_FIELD_MAX; ++i) {
        unsigned char ch = (unsigned char)s[i];
        dd_putc(c, (ch < 0x20 || ch == 0x7f) ? '.' : (char)ch);
    }
    if (s[i] != '\0') dd_puts(c, "\xE2\x80\xA6"); /* ... (UTF-8 horizontal ellipsis) */
}

/* A border/outline width or radius that is unset (PV_LEN_UNSET) or negative reads as
 * 0 ("no border"); otherwise the value. */
static int dd_w(int v) { return (v == PV_LEN_UNSET || v < 0) ? 0 : v; }

/* "#rrggbb" for a packed colour, "-" when unset (-1). */
static void dd_color(dd_cursor *c, int rgb) {
    if (rgb < 0) dd_puts(c, "-");
    else dd_printf(c, "#%06x", rgb & 0xffffff);
}

static const char *dd_display_name(int d) {
    switch (d) {
        case BX_DISPLAY_FLEX: return "flex";
        case BX_DISPLAY_GRID: return "grid";
        default:              return "block";
    }
}

static const char *dd_justify_name(int j) {
    switch (j) {
        case FX_JUSTIFY_END:           return "end";
        case FX_JUSTIFY_CENTER:        return "center";
        case FX_JUSTIFY_SPACE_BETWEEN: return "space-between";
        case FX_JUSTIFY_SPACE_AROUND:  return "space-around";
        case FX_JUSTIFY_SPACE_EVENLY:  return "space-evenly";
        case FX_JUSTIFY_START:
        default:                       return "start";
    }
}

static const char *dd_align_name(int a) {
    switch (a) {
        case CSS_ALIGN_LEFT:    return "left";
        case CSS_ALIGN_CENTER:  return "center";
        case CSS_ALIGN_RIGHT:   return "right";
        case CSS_ALIGN_JUSTIFY: return "justify";
        default:                return "unset";
    }
}

static const char *dd_position_name(int p) {
    switch (p) {
        case CSS_POS_STATIC:   return "static";
        case CSS_POS_RELATIVE: return "relative";
        case CSS_POS_ABSOLUTE: return "absolute";
        case CSS_POS_FIXED:    return "fixed";
        case CSS_POS_STICKY:   return "sticky";
        default:               return "static";
    }
}

static const char *dd_visibility_name(int v) {
    switch (v) {
        case CSS_VIS_HIDDEN:   return "hidden";
        case CSS_VIS_COLLAPSE: return "collapse";
        default:                return "visible";
    }
}

static const char *dd_mix_blend_name(int m) {
    switch (m) {
        case CSS_MB_MULTIPLY:    return "multiply";
        case CSS_MB_SCREEN:      return "screen";
        case CSS_MB_OVERLAY:     return "overlay";
        case CSS_MB_DARKEN:      return "darken";
        case CSS_MB_LIGHTEN:     return "lighten";
        case CSS_MB_COLOR_DODGE: return "color-dodge";
        case CSS_MB_COLOR_BURN:  return "color-burn";
        case CSS_MB_DIFFERENCE:  return "difference";
        case CSS_MB_EXCLUSION:   return "exclusion";
        case CSS_MB_HUE:         return "hue";
        case CSS_MB_SATURATION:  return "saturation";
        case CSS_MB_COLOR:       return "color";
        case CSS_MB_LUMINOSITY:  return "luminosity";
        case CSS_MB_PLUS_LIGHTER: return "plus-lighter";
        default:                  return "normal";
    }
}

static const char *dd_overflow_name(int o) {
    switch (o) {
        case CSS_OF_HIDDEN: return "hidden";
        case CSS_OF_SCROLL: return "scroll";
        case CSS_OF_AUTO:   return "auto";
        default:             return "visible";
    }
}

static const char *dd_cursor_name(int c) {
    switch (c) {
        case CSS_CUR_POINTER:     return "pointer";
        case CSS_CUR_DEFAULT:     return "default";
        case CSS_CUR_TEXT:        return "text";
        case CSS_CUR_MOVE:        return "move";
        case CSS_CUR_NOT_ALLOWED: return "not-allowed";
        case CSS_CUR_HELP:        return "help";
        case CSS_CUR_WAIT:        return "wait";
        case CSS_CUR_CROSSHAIR:   return "crosshair";
        case CSS_CUR_GRAB:        return "grab";
        case CSS_CUR_ZOOM_IN:     return "zoom-in";
        case CSS_CUR_NONE:        return "none";
        case CSS_CUR_EW_RESIZE:   return "ew-resize";
        case CSS_CUR_NS_RESIZE:   return "ns-resize";
        case CSS_CUR_NESW_RESIZE: return "nesw-resize";
        case CSS_CUR_NWSE_RESIZE: return "nwse-resize";
        case CSS_CUR_COL_RESIZE:  return "col-resize";
        case CSS_CUR_ROW_RESIZE:  return "row-resize";
        case CSS_CUR_ALL_SCROLL:  return "all-scroll";
        case CSS_CUR_CELL:        return "cell";
        case CSS_CUR_COPY:        return "copy";
        case CSS_CUR_ALIAS:       return "alias";
        case CSS_CUR_CONTEXT_MENU: return "context-menu";
        case CSS_CUR_PROGRESS:    return "progress";
        case CSS_CUR_NO_DROP:     return "no-drop";
        case CSS_CUR_VERTICAL_TEXT: return "vertical-text";
        case CSS_CUR_ZOOM_OUT:    return "zoom-out";
        case CSS_CUR_GRABBING:    return "grabbing";
        default:                   return "auto";
    }
}

static const char *dd_text_overflow_name(int t) {
    return (t == CSS_TO_ELLIPSIS) ? "ellipsis" : "clip";
}

/* A px inset value for the dump: 0 for unset/auto (so the line stays compact). */
static int dd_inset(int v) {
    return (v == PV_LEN_UNSET || v == CSS_LEN_AUTO) ? 0 : v;
}

static const char *dd_object_fit_name(int o) {
    switch (o) {
        case CSS_OFI_FILL:       return "fill";
        case CSS_OFI_CONTAIN:    return "contain";
        case CSS_OFI_COVER:      return "cover";
        case CSS_OFI_NONE:       return "none";
        case CSS_OFI_SCALE_DOWN: return "scale-down";
        default:                 return "unset";
    }
}

static const char *dd_image_rendering_name(int r) {
    switch (r) {
        case CSS_IR_AUTO:         return "auto";
        case CSS_IR_PIXELATED:    return "pixelated";
        case CSS_IR_CRISP_EDGES:  return "crisp-edges";
        default:                  return "unset";
    }
}

static const char *dd_border_style_name(int s) {
    switch (s) {
        case CSS_BST_SOLID:  return "solid";
        case CSS_BST_DASHED: return "dashed";
        case CSS_BST_DOTTED: return "dotted";
        case CSS_BST_DOUBLE: return "double";
        case CSS_BST_GROOVE: return "groove";
        case CSS_BST_RIDGE:  return "ridge";
        case CSS_BST_INSET:  return "inset";
        case CSS_BST_OUTSET: return "outset";
        case CSS_BST_HIDDEN: return "hidden";
        case CSS_BST_NONE:   return "none";
        default:             return "none";
    }
}

/* Number of distinct container groups (cont_id >= 0). Document order means a new id
 * only appears the first time it is seen, so counting first-appearances is exact and
 * O(n^2) over a bounded block list (no allocation). */
static size_t dd_count_containers(const rd_doc *doc) {
    size_t n = rd_count(doc), groups = 0;
    for (size_t i = 0; i < n; ++i) {
        int id = rd_at(doc, i)->cont_id;
        if (id < 0) continue;
        int seen = 0;
        for (size_t j = 0; j < i; ++j) {
            if (rd_at(doc, j)->cont_id == id) { seen = 1; break; }
        }
        if (!seen) groups++;
    }
    return groups;
}

static void dd_box_line(dd_cursor *c, size_t id, const pv_box_def *b) {
    dd_printf(c, "  #%zu parent=%d disp=%d place(l=%d r=%d w=%d center=%d) bg=",
              id, b->parent_id, b->display,
              b->box_l, b->box_r, b->box_w, b->box_center);
    if (b->box_w_pct) dd_printf(c, " w%%=%d", b->box_w_pct);
    if (b->box_mw) dd_printf(c, " mw=%d", b->box_mw);
    if (b->box_mw_pct) dd_printf(c, " mw%%=%d", b->box_mw_pct);
    dd_color(c, b->bg_rgb);
    dd_printf(c, " pad(%d/%d/%d/%d) bord(%d/%d/%d/%d %s/%s/%s/%s) radius=%d shadow=%d outline=%d",
              dd_w(b->pad_t), dd_w(b->pad_r), dd_w(b->pad_b), dd_w(b->pad_l),
              dd_w(b->bord_tw), dd_w(b->bord_rw), dd_w(b->bord_bw), dd_w(b->bord_lw),
              dd_border_style_name(b->bord_ts),
              dd_border_style_name(b->bord_rs),
              dd_border_style_name(b->bord_bs),
              dd_border_style_name(b->bord_ls),
              dd_w(b->border_radius),
              (b->bsh_color >= 0) ? 1 : 0, dd_w(b->outline_w));
    /* Positioning, only when a real (non-static) position is set, so the common case
     * stays compact. The painter honors relative; absolute/fixed/sticky are carried
     * but deferred (box engine). */
    if (b->position == CSS_POS_RELATIVE || b->position == CSS_POS_ABSOLUTE ||
        b->position == CSS_POS_FIXED || b->position == CSS_POS_STICKY) {
        dd_printf(c, " pos=%s inset(t=%d r=%d b=%d l=%d)", dd_position_name(b->position),
                  dd_inset(b->inset_top), dd_inset(b->inset_right),
                  dd_inset(b->inset_bottom), dd_inset(b->inset_left));
        if (b->z_index != PV_LEN_UNSET) dd_printf(c, " z=%d", b->z_index);
    }
    /* visibility/overflow/cursor: printed only when set, so the common case stays
     * compact. visibility is painted (skip-draw, space reserved); overflow is
     * resolved-not-yet-painted (see spec/css.md); cursor drives hover. */
    if (b->visibility != CSS_VIS_UNSET)
        dd_printf(c, " visibility=%s", dd_visibility_name(b->visibility));
    if (b->overflow_x != CSS_OF_UNSET || b->overflow_y != CSS_OF_UNSET)
        dd_printf(c, " overflow=%s/%s", dd_overflow_name(b->overflow_x),
                  dd_overflow_name(b->overflow_y));
    if (b->cursor != CSS_CUR_UNSET) dd_printf(c, " cursor=%s", dd_cursor_name(b->cursor));
    /* Box-level opacity (M1.1 increment 3, group compositing trigger): printed only
     * when set, like the other stacking-context signals above. */
    if (b->opacity >= 0) dd_printf(c, " opacity=%d", b->opacity);
    /* mix-blend-mode / isolation (M1.1 increment 4): printed only when set, same
     * pattern as the other stacking-context signals above. */
    if (b->mix_blend > CSS_MB_NORMAL)
        dd_printf(c, " mix-blend=%s", dd_mix_blend_name(b->mix_blend));
    if (b->mask_n > 0)
        dd_printf(c, " mask=%d%s", b->mask_n, b->mask_ref1 > 0 ? "(inherited)" : "");
    if (b->isolation == CSS_ISO_ISOLATE) dd_puts(c, " isolate");
    /* transform (M1.2 translate; M1.2b scale/rotate): printed only when set. */
    if (b->transform_tx != PV_LEN_UNSET || b->transform_ty != PV_LEN_UNSET)
        dd_printf(c, " translate(%d,%d)",
                  b->transform_tx == PV_LEN_UNSET ? 0 : b->transform_tx,
                  b->transform_ty == PV_LEN_UNSET ? 0 : b->transform_ty);
    /* Printed as raw percent-of-identity integers (100 = scale(1)), matching
     * how this dump prints opacity as a raw 0..100 int rather than 0.xx. */
    if (b->transform_sx != PV_LEN_UNSET || b->transform_sy != PV_LEN_UNSET)
        dd_printf(c, " scale(%d%%,%d%%)",
                  b->transform_sx == PV_LEN_UNSET ? 100 : b->transform_sx,
                  b->transform_sy == PV_LEN_UNSET ? 100 : b->transform_sy);
    if (b->transform_rotate != PV_LEN_UNSET)
        dd_printf(c, " rotate(%ddeg)", b->transform_rotate);
    dd_putc(c, '\n');
}

static void dd_block_line(dd_cursor *c, size_t i, const rd_block *b) {
    dd_printf(c, "  #%zu %s", i, rd_kind_name(b->kind));
    const char *tag = rd_block_tag(b);
    dd_printf(c, " <%s>", (tag != NULL) ? tag : "-");

    if (b->block_break) dd_puts(c, " bb");
    if (b->kind == RD_HEADING && b->heading_level > 0) dd_printf(c, " h%d", b->heading_level);
    if (b->bold)   dd_puts(c, " b");
    if (b->italic) dd_puts(c, " i");
    if (b->indent) dd_printf(c, " indent=%d", b->indent);

    if (b->cont_id >= 0) {
        dd_printf(c, " cont=#%d(%s cols=%d gap=%d %s)",
                  b->cont_id, dd_display_name(b->cont_display), b->cont_cols,
                  b->cont_gap, dd_justify_name(b->cont_justify));
        /* Item identity: runs sharing cont/item are fragments of one flex/grid
         * item and flow together in one cell. */
        if (b->cont_item >= 0) dd_printf(c, " item=%d", b->cont_item);
        /* Stage 3 flex per-item: printed only when the author set one, so the
         * default dump stays byte-identical. dir is the container's. */
        if (b->flex_direction != 0) dd_printf(c, " dir=%d", b->flex_direction);
        if (b->flex_grow >= 0)      dd_printf(c, " grow=%d", b->flex_grow);
        if (b->flex_shrink >= 0)    dd_printf(c, " shrink=%d", b->flex_shrink);
        if (b->flex_basis >= 0)     dd_printf(c, " basis=%d", b->flex_basis);
        if (b->flex_order != CSS_LEN_UNSET) dd_printf(c, " order=%d", b->flex_order);
        if (b->flex_mauto != 0)     dd_printf(c, " mauto=%d", b->flex_mauto);
    }
    if (b->block_id >= 0) dd_printf(c, " box=#%d", b->block_id);

    /* Float layout (spec/float.md): printed only when set, so the default dump stays
     * byte-identical. side 2 = left, 3 = right (css_float values). */
    if (b->float_id >= 0)
        dd_printf(c, " float=%s(#%d)", (b->float_side == CSS_FLOAT_RIGHT) ? "right" : "left",
                  b->float_id);
    if (b->float_clear) dd_printf(c, " clear=%d", b->float_clear);
    if (b->clear_before) dd_printf(c, " cleared=%d", b->clear_before);
    /* Founder margins (spec/float.md §7c.1): printed only when nonzero, so the
     * default dump stays byte-identical. Signed: a negative pull-up prints. */
    if (b->float_ml || b->float_ml_pct || b->float_mr || b->float_mr_pct)
        dd_printf(c, " fml=%d/%d fmr=%d/%d", b->float_ml, b->float_ml_pct,
                  b->float_mr, b->float_mr_pct);
    /* Outermost founder (spec/float.md §7d.1): printed only when set, so the
     * default dump stays byte-identical. */
    if (b->float_oid >= 0)
        dd_printf(c, " foid=#%d%s", b->float_oid,
                  (b->float_oside == CSS_FLOAT_RIGHT) ? "R" : "L");

    if (b->text_align)    dd_printf(c, " align=%s", dd_align_name(b->text_align));
    if (b->font_scale)    dd_printf(c, " fscale=%g", (double)b->font_scale * 100.0 / CSS_FONT_ONE);
    if (b->line_scale)    dd_printf(c, " lscale=%d", b->line_scale);
    if (b->fg_rgb >= 0)   { dd_puts(c, " fg="); dd_color(c, b->fg_rgb); }
    if (b->bg_rgb >= 0)   { dd_puts(c, " bg="); dd_color(c, b->bg_rgb); }
    if (b->box_w)         dd_printf(c, " w=%d", b->box_w);
    if (b->box_w_pct)     dd_printf(c, " w%%=%d", b->box_w_pct);
    if (b->box_mw)        dd_printf(c, " mw=%d", b->box_mw);
    if (b->box_mw_pct)    dd_printf(c, " mw%%=%d", b->box_mw_pct);
    if (b->box_l || b->box_r) dd_printf(c, " ins(l=%d r=%d)", b->box_l, b->box_r);
    if (b->box_center)    dd_puts(c, " center");

    /* text-overflow/word-break: printed only when set (inherited run properties,
     * like white-space), so the common case stays byte-identical/compact. */
    if (b->text_overflow) dd_printf(c, " text-overflow=%s", dd_text_overflow_name(b->text_overflow));
    if (b->word_break == CSS_WB_BREAK)      dd_puts(c, " word-break=break");
    else if (b->word_break == CSS_WB_BREAK_WORD) dd_puts(c, " word-break=break-word");
    else if (b->word_break == CSS_WB_ANYWHERE) dd_puts(c, " word-break=anywhere");

    if (b->kind == RD_INPUT) dd_printf(c, " in=%d ck=%d", (int)b->input_type, (int)b->checked);
    if (b->kind == RD_IMAGE) {
        if (b->object_fit)      dd_printf(c, " of=%s", dd_object_fit_name(b->object_fit));
        if (b->image_rendering) dd_printf(c, " ir=%s", dd_image_rendering_name(b->image_rendering));
    }

    if (b->href != NULL && b->href[0] != '\0') { dd_puts(c, " href="); dd_field(c, b->href); }

    dd_puts(c, " \"");
    dd_field(c, b->text);
    dd_puts(c, "\"\n");
}

size_t dd_format(const rd_doc *doc, char *out, size_t cap) {
    dd_cursor c = { out, cap, 0, 0 };

    size_t nblocks = rd_count(doc);
    size_t nboxes  = rd_box_count(doc);
    size_t nconts  = (doc != NULL) ? dd_count_containers(doc) : 0;
    int    imgs    = (doc != NULL) ? (doc->has_images ? 1 : 0) : 0;

    dd_puts(&c, "=== Freedom render tree ===\n");
    dd_printf(&c, "blocks: %zu  boxes: %zu  containers: %zu  has_images: %d\n",
              nblocks, nboxes, nconts, imgs);

    if (nboxes > 0) {
        dd_puts(&c, "[boxes]\n");
        for (size_t i = 0; i < nboxes; ++i) {
            const pv_box_def *b = rd_box_at(doc, i);
            if (b != NULL) dd_box_line(&c, i, b);
        }
    }

    dd_puts(&c, "[blocks]\n");
    for (size_t i = 0; i < nblocks; ++i) {
        const rd_block *b = rd_at(doc, i);
        if (b != NULL) dd_block_line(&c, i, b);
    }

    /* Always NUL-terminate when there is room for it. */
    if (out != NULL && cap != 0) out[(c.pos < cap) ? c.pos : cap - 1] = '\0';
    return c.need;
}

/* CSS inspector: dumps every element with its full CSS property set. */
size_t dd_format_css(const rd_doc *doc, char *out, size_t cap) {
    dd_cursor c = { out, cap, 0, 0 };
    size_t nboxes = (doc != NULL) ? rd_box_count(doc) : 0;

    dd_puts(&c, "=== Freedom CSS Inspector ===\n");
    dd_printf(&c, "boxes: %zu\n\n", nboxes);

    if (nboxes == 0) {
        dd_puts(&c, "(no boxes — author CSS is off or page has no block elements)\n");
        if (out != NULL && cap != 0) out[(c.pos < cap) ? c.pos : cap - 1] = '\0';
        return c.need;
    }

    /* Per-box CSS summary */
    for (size_t i = 0; i < nboxes; ++i) {
        const pv_box_def *b = rd_box_at(doc, i);
        if (b == NULL) continue;

        dd_printf(&c, "--- box #%zu (parent=%d) ---\n", i, b->parent_id);
        dd_printf(&c, "  layout: l=%d r=%d w=%d center=%d\n",
                  b->box_l, b->box_r, b->box_w, b->box_center);
        if (b->bg_rgb >= 0) {
            dd_puts(&c, "  background: ");
            dd_color(&c, b->bg_rgb);
            dd_putc(&c, '\n');
        }
        dd_printf(&c, "  padding: t=%d r=%d b=%d l=%d\n",
                  dd_w(b->pad_t), dd_w(b->pad_r), dd_w(b->pad_b), dd_w(b->pad_l));
        dd_printf(&c, "  border: w=(%d,%d,%d,%d) style=(%s/%s/%s/%s) color=(#%06x,#%06x,#%06x,#%06x) radius=%d\n",
                  dd_w(b->bord_tw), dd_w(b->bord_rw), dd_w(b->bord_bw), dd_w(b->bord_lw),
                  dd_border_style_name(b->bord_ts),
                  dd_border_style_name(b->bord_rs),
                  dd_border_style_name(b->bord_bs),
                  dd_border_style_name(b->bord_ls),
                  (unsigned)(b->bord_tc >= 0 ? b->bord_tc : 0),
                  (unsigned)(b->bord_rc >= 0 ? b->bord_rc : 0),
                  (unsigned)(b->bord_bc >= 0 ? b->bord_bc : 0),
                  (unsigned)(b->bord_lc >= 0 ? b->bord_lc : 0),
                  dd_w(b->border_radius));
        if (b->bsh_color >= 0)
            dd_printf(&c, "  box-shadow: dx=%d dy=%d blur=%d spread=%d color=#%06x%s\n",
                      b->bsh_dx, b->bsh_dy, b->bsh_blur, b->bsh_spread,
                      (unsigned)b->bsh_color, b->bsh_inset ? " inset" : "");
        if (b->outline_w > 0)
            dd_printf(&c, "  outline: w=%d style=%s color=#%06x\n",
                      dd_w(b->outline_w), dd_border_style_name(b->outline_style),
                      (unsigned)(b->outline_color >= 0 ? b->outline_color : 0));
        if (b->outline_offset != 0 && b->outline_offset != PV_LEN_UNSET)
            dd_printf(&c, "  outline-offset: %d\n", b->outline_offset);
        if (b->position > 0)
            dd_printf(&c, "  position: %s inset(t=%d r=%d b=%d l=%d) z=%d\n",
                      dd_position_name(b->position),
                      dd_inset(b->inset_top), dd_inset(b->inset_right),
                      dd_inset(b->inset_bottom), dd_inset(b->inset_left),
                      (b->z_index != PV_LEN_UNSET) ? b->z_index : 0);
        if (b->visibility != CSS_VIS_UNSET)
            dd_printf(&c, "  visibility: %s\n", dd_visibility_name(b->visibility));
        if (b->overflow_x != CSS_OF_UNSET || b->overflow_y != CSS_OF_UNSET)
            dd_printf(&c, "  overflow: %s / %s\n",
                      dd_overflow_name(b->overflow_x), dd_overflow_name(b->overflow_y));
        if (b->cursor != CSS_CUR_UNSET)
            dd_printf(&c, "  cursor: %s\n", dd_cursor_name(b->cursor));
        if (b->aspect_num > 0 && b->aspect_den > 0) {
            double ratio = (double)b->aspect_num / (double)b->aspect_den;
            dd_printf(&c, "  aspect-ratio: %.2f (%d/%d)\n", ratio, b->aspect_num, b->aspect_den);
        }
        dd_putc(&c, '\n');
    }

    /* Also dump each block's text-level CSS */
    size_t nblocks = (doc != NULL) ? rd_count(doc) : 0;
    if (nblocks > 0) {
        dd_puts(&c, "--- Block CSS ---\n");
        for (size_t i = 0; i < nblocks; ++i) {
            const rd_block *blk = rd_at(doc, i);
            if (blk == NULL) continue;
            dd_printf(&c, "  block #%zu <%s>", i, rd_block_tag(blk) ? rd_block_tag(blk) : "?");
            if (blk->fg_rgb >= 0) { dd_puts(&c, " color="); dd_color(&c, blk->fg_rgb); }
            if (blk->bg_rgb >= 0) { dd_puts(&c, " bg="); dd_color(&c, blk->bg_rgb); }
            if (blk->font_scale)   dd_printf(&c, " font-size=%g%%", (double)blk->font_scale * 100.0 / CSS_FONT_ONE);
            if (blk->line_scale)   dd_printf(&c, " line-height=%d%%", blk->line_scale);
            if (blk->bold)         dd_puts(&c, " bold");
            if (blk->italic)       dd_puts(&c, " italic");
            if (blk->text_align)   dd_printf(&c, " text-align=%s", dd_align_name(blk->text_align));
            if (blk->text_decoration != -1) {
                dd_puts(&c, " text-decoration:");
                if (blk->text_decoration & CSS_DECO_UNDERLINE)    dd_puts(&c, " underline");
                if (blk->text_decoration & CSS_DECO_LINE_THROUGH) dd_puts(&c, " line-through");
                if (blk->text_decoration & CSS_DECO_OVERLINE)     dd_puts(&c, " overline");
                if (blk->text_decoration == 0)                    dd_puts(&c, " none");
            }
            if (blk->font_family)  dd_printf(&c, " font-family=%d", blk->font_family);
            if (blk->text_transform) dd_printf(&c, " text-transform=%d", blk->text_transform);
            if (blk->letter_spacing != PV_LEN_UNSET) dd_printf(&c, " letter-spacing=%g", (double)blk->letter_spacing / CSS_SPACING_ONE);
            if (blk->word_spacing != PV_LEN_UNSET)  dd_printf(&c, " word-spacing=%g", (double)blk->word_spacing / CSS_SPACING_ONE);
            if (blk->shadow_color >= 0) dd_printf(&c, " text-shadow=(%d,%d) #%06x",
                                                   blk->shadow_dx, blk->shadow_dy,
                                                   (unsigned)blk->shadow_color);
            if (blk->opacity >= 0)   dd_printf(&c, " opacity=%d%%", blk->opacity);
            if (blk->valign)         dd_printf(&c, " valign=%d", blk->valign);
            if (blk->text_indent != PV_LEN_UNSET) dd_printf(&c, " text-indent=%d", blk->text_indent);
            if (blk->white_space)    dd_printf(&c, " white-space=%d", blk->white_space);
            if (blk->text_overflow)  dd_printf(&c, " text-overflow=%s", dd_text_overflow_name(blk->text_overflow));
            if (blk->word_break == CSS_WB_BREAK)      dd_puts(&c, " word-break=break");
            else if (blk->word_break == CSS_WB_BREAK_WORD) dd_puts(&c, " word-break=break-word");
            else if (blk->word_break == CSS_WB_ANYWHERE) dd_puts(&c, " word-break=anywhere");
            if (blk->text_decoration_color >= 0)
                dd_printf(&c, " text-decoration-color=#%06x", (unsigned)blk->text_decoration_color);
            if (blk->text_decoration_style)
                dd_printf(&c, " text-decoration-style=%d", blk->text_decoration_style);
            if (blk->text_decoration_thickness >= 0)
                dd_printf(&c, " text-decoration-thickness=%dpx", blk->text_decoration_thickness);
            if (blk->box_w)          dd_printf(&c, " width=%d", blk->box_w);
            if (blk->box_center)     dd_puts(&c, " margin=auto");
            if (blk->kind == RD_IMAGE) {
                if (blk->object_fit)      dd_printf(&c, " object-fit=%s", dd_object_fit_name(blk->object_fit));
                if (blk->image_rendering) dd_printf(&c, " image-rendering=%s", dd_image_rendering_name(blk->image_rendering));
            }
            dd_putc(&c, '\n');
        }
    }

    if (out != NULL && cap != 0) out[(c.pos < cap) ? c.pos : cap - 1] = '\0';
    return c.need;
}
