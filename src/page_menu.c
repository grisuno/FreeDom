/* page_menu (pm_) -- the right-click menu. spec/page_menu.md. */
#include "page_menu.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define PM_QUOTE 32u    /* bytes of the selection the search row shows */

typedef struct build { pm_row *v; size_t n, cap; double h, max_h; int line; } build;

static double height_of(pm_action a, double row_h) { return a == PM_SEPARATOR ? PM_SEP_H : row_h; }

/* A row, after the line that was waiting for it. NULL when it does not fit. */
static pm_row *add(build *b, pm_action a, const char *label, const char *keys, int enabled) {
    int line = b->line && b->n > 0;
    double h = PM_ROW_MIN_H + (line ? PM_SEP_H : 0.0);
    if (b->n + (size_t)line >= b->cap || b->h + h > b->max_h) return NULL;
    b->h += h;
    b->line = 0;
    if (line) b->v[b->n++] = (pm_row){ .action = PM_SEPARATOR, .keys = "" };
    pm_row *r = &b->v[b->n++];
    *r = (pm_row){ .action = a, .keys = keys, .enabled = enabled };
    (void)snprintf(r->label, sizeof r->label, "%s", label);
    return r;
}

/* s as one line of at most PM_QUOTE bytes, cut between characters. */
static void quote(const char *s, char *out, size_t cap) {
    size_t n = 0;
    while (*s == ' ' || *s == '\n' || *s == '\t') ++s;
    for (; s[n] != '\0' && n < PM_QUOTE; ++n) out[n] = (unsigned char)s[n] < 0x20 ? ' ' : s[n];
    int cut = s[n] != '\0';
    while (cut && n > 0 && ((unsigned char)s[n] & 0xC0u) == 0x80u) --n;
    (void)snprintf(out + n, cap - n, "%s", cut ? "\xE2\x80\xA6" : "");
}

static void add_extension(build *b, const pm_ext *x) {
    size_t top = 0;
    for (size_t i = 0; i < x->n; ++i) top += x->rows[i].depth == 0 && x->rows[i].type != XU_SEPARATOR;
    int in = top > 1;
    b->line = 1;
    if (x->n == 0 || (in && add(b, PM_HEADING, x->name != NULL ? x->name : "Extension", "", 0) == NULL)) return;
    for (size_t i = 0; i < x->n; ++i) {
        const xu_row *s = &x->rows[i];
        if (s->type == XU_SEPARATOR) { b->line = 1; continue; }
        pm_row *r = add(b, s->group ? PM_HEADING : PM_EXTENSION, s->label, "", s->enabled && !s->group);
        if (r == NULL) return;
        r->depth = s->depth + in;
        r->checked = s->checked;
        r->ext = x->ext;
        memcpy(r->id, s->id, sizeof r->id);
        r->id[sizeof r->id - 1] = '\0';
    }
}

size_t pm_build(const pm_ctx *c, const pm_ext *x, size_t nx, double max_h, pm_row *out, size_t cap) {
    if (c == NULL || out == NULL || cap == 0) return 0;
    const char *sel = c->selection != NULL && c->selection[0] != '\0' ? c->selection : NULL;
    double last = PM_ROW_MIN_H + PM_SEP_H;      /* kept for the row after the extensions */
    build b = { .v = out, .cap = cap, .h = 2.0 * PM_PAD, .max_h = max_h };
    if (c->link && !c->action) {
        add(&b, PM_OPEN_LINK, "Open Link in New Tab", "", 1);
        if (c->link_fetchable) add(&b, PM_SAVE_LINK, "Save Link As\xE2\x80\xA6", "", 1);
        add(&b, PM_COPY_LINK, "Copy Link", "", 1);
    }
    b.line = 1;
    if ((c->image || c->image_pixels) && !c->action) {
        if (c->image_fetchable) add(&b, PM_OPEN_IMAGE, "Open Image in New Tab", "", 1);
        if (c->image_fetchable || c->image_pixels) add(&b, PM_SAVE_IMAGE, "Save Image As\xE2\x80\xA6", "", 1);
        if (c->image_pixels) add(&b, PM_COPY_PIXELS, "Copy Image", "", 1);
        if (c->image) add(&b, PM_COPY_IMAGE, "Copy Image Link", "", 1);
    }
    b.line = 1;
    if (c->editable && !c->action) {
        if (c->can_cut) add(&b, PM_CUT, "Cut", "Ctrl+X", 1);
        add(&b, PM_COPY, "Copy", "Ctrl+C", c->can_copy);
        add(&b, PM_PASTE, "Paste", "Ctrl+V", 1);
        if (c->can_select_all) add(&b, PM_SELECT_ALL, "Select All", "Ctrl+A", 1);
    } else if (sel != NULL && !c->action) {
        add(&b, PM_COPY, "Copy", "Ctrl+C", 1);
        if (c->engine != NULL) {
            char q[PM_QUOTE + 8], l[XU_LABEL_MAX];
            quote(sel, q, sizeof q);
            (void)snprintf(l, sizeof l, "Search %.40s for \xE2\x80\x9C%s\xE2\x80\x9D", c->engine, q);
            add(&b, PM_SEARCH, l, "", 1);
        }
    }
    int page = !c->link && !c->image && !c->image_pixels && !c->editable && !c->action && sel == NULL;
    if (page) {
        add(&b, PM_BACK, "Back", "Alt+Left", c->can_back);
        add(&b, PM_FORWARD, "Forward", "Alt+Right", c->can_forward);
        add(&b, PM_RELOAD, "Reload", "Ctrl+R", 1);
        if (c->bookmarkable) add(&b, PM_BOOKMARK, c->bookmarked ? "Remove Bookmark" : "Bookmark Page", "Ctrl+B", 1);
        b.line = 1;
        add(&b, PM_SAVE_PAGE, "Save Page As\xE2\x80\xA6", "Ctrl+S", 1);
        add(&b, PM_SAVE_PDF, "Save Page as PDF", "Ctrl+P", 1);
        add(&b, PM_SELECT_ALL, "Select All", "Ctrl+A", 1);
    }
    b.max_h -= last;
    if (b.cap >= 2) b.cap -= 2;
    for (size_t i = 0; x != NULL && i < nx; ++i) add_extension(&b, &x[i]);
    b.max_h += last;
    b.cap = cap;
    b.line = 1;
    if (c->action) add(&b, PM_MANAGE_EXTENSIONS, "Manage Extensions", "", 1);
    else if (c->element) add(&b, PM_INSPECT, "Inspect Element", "Ctrl+Shift+C", 1);
    else if (!c->editable) add(&b, PM_CONSOLE, "Developer Console", "F12", 1);
    return b.n;
}

void pm_place(double px, double py, double w, const pm_row *rows, size_t n,
              double bx, double by, double bw, double bh, pm_box *out) {
    double seps = 0.0, full = 0.0;
    for (size_t i = 0; i < n; ++i) {
        if (rows[i].action == PM_SEPARATOR) seps += PM_SEP_H;
        else full += 1.0;
    }
    double row_h = full > 0.0 ? floor((bh - seps - 2.0 * PM_PAD) / full) : PM_ROW_H;
    row_h = fmin(PM_ROW_H, fmax(PM_ROW_MIN_H, row_h));
    out->row_h = row_h;
    out->w = fmin(w, bw);
    out->h = full * row_h + seps + 2.0 * PM_PAD;
    out->x = px + out->w <= bx + bw ? px : px - out->w;
    out->y = py + out->h <= by + bh ? py : py - out->h;
    out->x = fmax(bx, fmin(out->x, bx + bw - out->w));
    out->y = fmax(by, fmin(out->y, by + bh - out->h));
}

double pm_row_y(const pm_box *b, const pm_row *rows, size_t n, size_t i) {
    double y = b->y + PM_PAD;
    for (size_t k = 0; k < i && k < n; ++k) y += height_of(rows[k].action, b->row_h);
    return y;
}

int pm_takes(const pm_row *r) { return r->enabled && r->action != PM_SEPARATOR && r->action != PM_HEADING; }

int pm_row_at(const pm_box *b, const pm_row *rows, size_t n, double x, double y) {
    if (!(x >= b->x && x < b->x + b->w)) return -1;
    double top = b->y + PM_PAD;
    for (size_t i = 0; i < n; ++i) {
        double h = height_of(rows[i].action, b->row_h);
        if (y >= top && y < top + h) return pm_takes(&rows[i]) ? (int)i : -1;
        top += h;
    }
    return -1;
}

int pm_step(const pm_row *rows, size_t n, int from, int dir) {
    if (n == 0 || n > PM_MAX_ROWS) return -1;
    int c = (int)n, at = from >= 0 && from < c ? from : dir > 0 ? c - 1 : 0;
    for (int k = 0; k < c; ++k) {
        at = (at + (dir > 0 ? 1 : c - 1)) % c;
        if (pm_takes(&rows[at])) return at;
    }
    return -1;
}
