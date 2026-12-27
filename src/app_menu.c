/*
 * app_menu (am_) -- the application (hamburger) menu: rows, geometry, hit-test.
 * Contract: spec/app_menu.md.
 */

#include "app_menu.h"

#include <math.h>
#include <stddef.h>

static const am_item AM_ITEMS[] = {
    { AM_NEW_TAB,       "New tab",               "Ctrl+T",       0 },
    { AM_REOPEN_TAB,    "Reopen closed tab",     "Ctrl+Shift+T", 0 },
    { AM_SEPARATOR,     "",                      "",             0 },
    { AM_OPEN_FILE,     "Open file\xe2\x80\xa6",             "Ctrl+O",       0 },
    { AM_BOOKMARK_PAGE, "Bookmark this page",    "Ctrl+B",       1 },
    { AM_BOOKMARKS,     "Bookmarks and history", "Ctrl+Shift+O", 0 },
    { AM_SEPARATOR,     "",                      "",             0 },
    { AM_ZOOM,          "Zoom",                  "",             0 },
    { AM_SEPARATOR,     "",                      "",             0 },
    { AM_FIND,          "Find in page\xe2\x80\xa6",          "Ctrl+F",       0 },
    { AM_READER,        "Distraction-free view", "Ctrl+D",       1 },
    { AM_SAVE_PDF,      "Save page as PDF\xe2\x80\xa6",      "Ctrl+P",       0 },
    { AM_SAVE_PNG,      "Save page as PNG\xe2\x80\xa6",      "Ctrl+Shift+P", 0 },
    { AM_SEPARATOR,     "",                      "",             0 },
    { AM_SITE_INFO,     "Site information",      "",             0 },
    { AM_FREEBUG,       "Freebug console",       "F12",          1 },
    { AM_SEPARATOR,     "",                      "",             0 },
    { AM_EXTENSIONS,    "Extensions",            "",             0 },
    { AM_SETTINGS,      "Settings",              "",             0 },
    { AM_LOCK,          "Lock Freedom",          "Ctrl+Shift+L", 0 },
    { AM_QUIT,          "Quit",                  "Ctrl+Q",       0 },
};

#define AM_N ((int)(sizeof AM_ITEMS / sizeof AM_ITEMS[0]))
_Static_assert(sizeof AM_ITEMS / sizeof AM_ITEMS[0] <= AM_MAX_ROWS, "AM_MAX_ROWS too small");

int am_count(void) { return AM_N; }

const am_item *am_item_at(int row) {
    return (row >= 0 && row < AM_N) ? &AM_ITEMS[row] : NULL;
}

int am_row_of(am_action a) {
    for (int i = 0; i < AM_N; ++i)
        if (AM_ITEMS[i].action == a) return i;
    return -1;
}

static double finite_or_zero(double v) { return isfinite(v) ? v : 0.0; }

static double natural_h(am_action a) {
    if (a == AM_SEPARATOR) return AM_SEP_H;
    if (a == AM_ZOOM) return AM_ZOOM_H;
    return AM_ROW_H;
}

void am_compute(double right, double top, double max_h, am_layout *out) {
    if (out == NULL) return;
    right = finite_or_zero(right);
    top = finite_or_zero(top);
    max_h = finite_or_zero(max_h);

    double sep_total = 0.0, rows_total = 0.0;
    for (int i = 0; i < AM_N; ++i) {
        double h = natural_h(AM_ITEMS[i].action);
        if (AM_ITEMS[i].action == AM_SEPARATOR) sep_total += h; else rows_total += h;
    }
    /* Compress action rows (never separators) proportionally when the window is short,
     * down to AM_ROW_MIN_H; the panel then grows past max_h rather than overlap rows. */
    double scale = 1.0;
    double avail = max_h - 2.0 * AM_PAD - sep_total;
    if (rows_total > 0.0 && avail < rows_total) {
        scale = avail / rows_total;
        if (!(scale > 0.0)) scale = 0.0;
    }

    out->n = AM_N;
    out->panel.w = AM_PANEL_W;
    out->panel.x = right - AM_PANEL_W;
    out->panel.y = top + AM_GAP_Y;
    double x = out->panel.x + AM_PAD, w = AM_PANEL_W - 2.0 * AM_PAD;
    double y = out->panel.y + AM_PAD;
    for (int i = 0; i < AM_N; ++i) {
        am_action a = AM_ITEMS[i].action;
        double h = natural_h(a);
        if (a != AM_SEPARATOR) {
            h *= scale;
            if (h < AM_ROW_MIN_H) h = AM_ROW_MIN_H;
        }
        out->row[i] = (am_rect){ x, y, w, h };
        y += h;
    }
    out->panel.h = y + AM_PAD - out->panel.y;

    int zr = am_row_of(AM_ZOOM);
    am_rect z = out->row[zr];
    double bh = z.h - 8.0;
    if (bh < 0.0) bh = 0.0;
    double by = z.y + (z.h - bh) / 2.0;
    double in_x = z.x + z.w - AM_ZOOM_BTN_W;
    double reset_x = in_x - AM_ZOOM_LABEL_W;
    double out_x = reset_x - AM_ZOOM_BTN_W;
    out->zoom_in    = (am_rect){ in_x,    by, AM_ZOOM_BTN_W,   bh };
    out->zoom_reset = (am_rect){ reset_x, by, AM_ZOOM_LABEL_W, bh };
    out->zoom_out   = (am_rect){ out_x,   by, AM_ZOOM_BTN_W,   bh };
}

static int inside(am_rect r, double x, double y) {
    return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h;
}

int am_hit(const am_layout *l, double x, double y, am_part *part) {
    if (part != NULL) *part = AM_PART_NONE;
    if (l == NULL || !isfinite(x) || !isfinite(y) || !inside(l->panel, x, y)) return -1;
    int n = (l->n < AM_N) ? l->n : AM_N;
    for (int i = 0; i < n; ++i) {
        if (y < l->row[i].y || y >= l->row[i].y + l->row[i].h) continue;
        am_action a = AM_ITEMS[i].action;
        if (part != NULL) {
            if (a == AM_ZOOM) {
                if (inside(l->zoom_out, x, y))        *part = AM_PART_ZOOM_OUT;
                else if (inside(l->zoom_reset, x, y)) *part = AM_PART_ZOOM_RESET;
                else if (inside(l->zoom_in, x, y))    *part = AM_PART_ZOOM_IN;
            } else if (a != AM_SEPARATOR && x >= l->row[i].x && x < l->row[i].x + l->row[i].w) {
                *part = AM_PART_ROW;
            }
        }
        return i;
    }
    return -1;   /* the panel padding: inside, but on no row */
}

int am_step(int row, int dir) {
    int d = (dir < 0) ? -1 : 1;
    int r = (row < 0 || row >= AM_N) ? (d > 0 ? -1 : AM_N) : row;
    for (int k = 0; k < AM_N; ++k) {
        r += d;
        if (r < 0) r = AM_N - 1;
        if (r >= AM_N) r = 0;
        if (AM_ITEMS[r].action != AM_SEPARATOR) return r;
    }
    return -1;
}
