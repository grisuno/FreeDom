/*
 * bookmark_page (bkp_) -- layout of the bookmarks manager and of the star panel.
 * Contract: spec/bookmarks.md 4 and 5.
 */

#include "bookmark_page.h"

#include <math.h>
#include <string.h>

#define PAD_PAGE  32.0
#define CTL_H     34.0
#define CTL_GAP   8.0
#define CTL_PAD   14.0
#define ICON_W    32.0
#define SIDE_PAD  10.0
#define SEARCH_Y  20.0
#define COLUMN_W  860.0
#define CARD_PAD  14.0
#define STAR_PAD  16.0
#define STAR_GAP  6.0
#define MARGIN    8.0
#define MAX_SIZE  1.0e7

typedef struct builder {
    stp_measure m;
    void       *ctx;
    stp_layout *o;
    double      x, w, y, scroll;      /* the column; y in the document */
    double      fx;                   /* where the next control of a line goes */
} builder;

static double sane(double v) { return (isfinite(v) && v >= 1.0) ? (v < MAX_SIZE ? v : MAX_SIZE) : 1.0; }

static stp_item *add(builder *b, stp_kind k, bkp_act act, bm_id arg, double x, double w, double h, const char *label) {
    if (b->o->n >= STP_MAX_ITEMS) return NULL;
    stp_item *it = &b->o->it[b->o->n++];
    memset(it, 0, sizeof *it);
    it->kind = k;
    it->act = (int)act;
    it->arg = (int)arg;
    it->r = (stp_rect){ x, b->y - b->scroll, w, h };
    it->text_w = w;
    it->label = label;
    return it;
}

static void icon(stp_item *it, stp_icon i, int on) { if (it != NULL) { it->icon = i; it->on = on; } }

static void text(builder *b, stp_kind k, stp_font f, const char *s) {
    double h = 0.0;
    size_t len;
    for (const char *p = s; p != NULL && *p != '\0'; h += stp_line_h(f)) p += stp_wrap(p, b->w, f, b->m, b->ctx, &len);
    if (h <= 0.0) return;
    (void)add(b, k, BKP_ACT_NONE, 0, b->x, b->w, h, s);
    b->y += h;
}

/* Controls of one line, left to right, wrapping when it is full. */
static void line_open(builder *b) { b->fx = b->x; }

static stp_item *put(builder *b, stp_kind k, bkp_act act, bm_id arg, double w, const char *label) {
    if (w > b->w) w = b->w;
    if (b->fx > b->x && b->fx + w > b->x + b->w + 0.5) { b->fx = b->x; b->y += CTL_H + CTL_GAP; }
    stp_item *it = add(b, k, act, arg, b->fx, w, CTL_H, label);
    b->fx += w + CTL_GAP;
    return it;
}

static stp_item *button(builder *b, bkp_act act, bm_id arg, const char *label) {
    return put(b, STP_K_BUTTON, act, arg, b->m(b->ctx, label, strlen(label), STP_FONT_BODY) + 2.0 * CTL_PAD, label);
}

static void line_close(builder *b) { b->y += CTL_H + CTL_GAP; }

static void primary(stp_item *it) { if (it != NULL) it->on = 1; }

static const char *name_of(const bm_tree *t, bm_id id) {
    bm_info x;
    if (id == BM_ROOT || bm_get(t, id, &x) != 0) return "Bookmarks";
    return x.title[0] != '\0' ? x.title : x.folder ? "(unnamed folder)" : x.url;
}

static int is_folder(const bm_tree *t, bm_id id) {
    bm_info x;
    return bm_get(t, id, &x) == 0 && x.folder;
}

/* --- manager --- */

static void field(builder *b, bkp_field f, const char *label) {
    text(b, STP_K_TEXT, STP_FONT_BODY, label);
    (void)add(b, STP_K_FIELD, BKP_ACT_FIELD, (bm_id)f, b->x, b->w, CTL_H, NULL);
    b->y += CTL_H + 10.0;
}

/* The entry being edited: its card takes the place of its row. */
static void edit_card(builder *b, const bkp_state *s, const bm_info *x) {
    double cx = b->x, cw = b->w, top = b->y;
    int at = b->o->n;
    (void)add(b, STP_K_CARD, BKP_ACT_NONE, 0, cx, cw, 0.0, NULL);
    b->x += CARD_PAD;
    b->w -= 2.0 * CARD_PAD;
    b->y += CARD_PAD;
    field(b, BKP_F_TITLE, "Name");
    if (!x->folder) field(b, BKP_F_URL, "Address");
    line_open(b);
    primary(button(b, BKP_ACT_SAVE, 0, "Save"));
    (void)button(b, BKP_ACT_CANCEL, 0, "Cancel");
    (void)button(b, BKP_ACT_MOVE, 0, "Move\xE2\x80\xA6");
    if (bm_prev(s->t, s->editing) != BM_NONE) (void)button(b, BKP_ACT_UP, 0, "Up");
    if (bm_next(s->t, s->editing) != BM_NONE) (void)button(b, BKP_ACT_DOWN, 0, "Down");
    (void)button(b, BKP_ACT_REMOVE, s->editing, "Delete");
    b->y += CTL_H + CARD_PAD;
    b->x = cx;
    b->w = cw;
    if (at < b->o->n) b->o->it[at].r.h = b->y - top;
    b->y += CTL_GAP;
}

static int on_screen(const builder *b, double h) {
    return b->y + BKP_ROW_H > b->scroll && b->y < b->scroll + h;
}

static void mark_row(builder *b, const bkp_state *s, bm_id id, double h) {
    int shown = on_screen(b, h);
    bm_info x;
    if ((!shown && id != s->editing) || bm_get(s->t, id, &x) != 0) { b->y += BKP_ROW_H; return; }
    if (id == s->editing) { edit_card(b, s, &x); return; }
    double tools = s->moving == BM_NONE ? 2.0 * ICON_W : 0.0;
    stp_item *it = add(b, STP_K_ROW, x.folder ? BKP_ACT_FOLDER : BKP_ACT_OPEN, id, b->x, b->w - tools, BKP_ROW_H, name_of(s->t, id));
    icon(it, x.folder ? STP_ICON_FOLDER : STP_ICON_PAGE, id == s->moving);
    if (it != NULL && x.title[0] != '\0') it->sub = x.url;
    if (tools > 0.0) {
        icon(add(b, STP_K_ICON, BKP_ACT_EDIT, id, b->x + b->w - tools, ICON_W, BKP_ROW_H, "Edit"), STP_ICON_EDIT, 0);
        (void)add(b, STP_K_REMOVE, BKP_ACT_REMOVE, id, b->x + b->w - ICON_W, ICON_W, BKP_ROW_H, "Delete");
    }
    b->y += BKP_ROW_H;
}

/* The folders above the shown one, each a step back. */
static void crumbs(builder *b, const bkp_state *s, bm_id folder) {
    bm_id up[BM_MAX_DEPTH + 1];
    size_t n = 0;
    bm_info x;
    for (bm_id i = folder; i != BM_ROOT && n < BM_MAX_DEPTH + 1 && bm_get(s->t, i, &x) == 0; i = x.parent) up[n++] = x.parent;
    line_open(b);
    while (n-- > 0) {
        const char *name = name_of(s->t, up[n]);
        double w = b->m(b->ctx, name, strlen(name), STP_FONT_BODY) + 2.0 * CTL_PAD;
        (void)put(b, STP_K_SEGMENT, BKP_ACT_FOLDER, up[n], w < 200.0 ? w : 200.0, name);
    }
    line_close(b);
}

static void marks(builder *b, const bkp_state *s, bm_id folder, int searching, double h) {
    text(b, STP_K_H1, STP_FONT_H1, searching ? "Search results" : name_of(s->t, folder));
    b->y += CTL_GAP;
    if (!searching && folder != BM_ROOT) crumbs(b, s, folder);
    line_open(b);
    if (s->moving != BM_NONE) {
        text(b, STP_K_TEXT, STP_FONT_BODY, "Open the folder where it goes, then choose \"Move here\". Moving:");
        text(b, STP_K_HINT, STP_FONT_SMALL, name_of(s->t, s->moving));
        b->y += CTL_GAP;
        line_open(b);
        if (!searching) primary(button(b, BKP_ACT_MOVE_HERE, folder, "Move here"));
        (void)button(b, BKP_ACT_CANCEL, 0, "Cancel");
    } else if (s->importing) {
        text(b, STP_K_TEXT, STP_FONT_BODY, "Import bookmarks into this folder from:");
        b->y += CTL_GAP;
        line_open(b);
        for (size_t i = 0; s->sources != NULL && i < s->n_sources; ++i) (void)button(b, BKP_ACT_SOURCE, (bm_id)i, s->sources[i]);
        (void)button(b, BKP_ACT_FILE, 0, "A file\xE2\x80\xA6");
        (void)button(b, BKP_ACT_CANCEL, 0, "Cancel");
        line_close(b);
        text(b, STP_K_HINT, STP_FONT_SMALL,
             "A file can be the HTML that every browser exports, a Firefox backup (.json, .jsonlz4) or the Bookmarks file "
             "of Chrome, Brave, Edge, Vivaldi or Opera. What you already have is not repeated.");
        b->y -= CTL_H;
    } else {
        if (!searching) (void)button(b, BKP_ACT_NEW_FOLDER, folder, "New folder");
        (void)button(b, BKP_ACT_IMPORT, 0, "Import\xE2\x80\xA6");
        (void)button(b, BKP_ACT_EXPORT, 0, "Export");
        if (!searching && bm_next(s->t, bm_first(s->t, folder)) != BM_NONE) (void)button(b, BKP_ACT_SORT, folder, "Sort by name");
        if (s->can_undo) (void)button(b, BKP_ACT_UNDO, 0, "Undo");
    }
    line_close(b);
    text(b, STP_K_HINT, STP_FONT_SMALL, s->note);
    b->y += CTL_GAP;
    if (searching) {
        for (size_t i = 0; s->hits != NULL && i < s->n_hits; ++i) mark_row(b, s, s->hits[i], h);
        if (s->n_hits == 0) text(b, STP_K_TEXT, STP_FONT_BODY, "No bookmark matches your search.");
        return;
    }
    for (bm_id i = bm_first(s->t, folder); i != BM_NONE; i = bm_next(s->t, i)) mark_row(b, s, i, h);
    if (bm_first(s->t, folder) == BM_NONE)
        text(b, STP_K_TEXT, STP_FONT_BODY, "Nothing here yet. Press the star in the address bar, or Ctrl+B, to keep a page.");
}

static void history(builder *b, const bkp_state *s, int searching, double h) {
    text(b, STP_K_H1, STP_FONT_H1, "History");
    b->y += CTL_GAP;
    if (s->n_hist > 0 && !searching) {
        line_open(b);
        (void)button(b, BKP_ACT_FORGET_ALL, 0, "Clear history");
        line_close(b);
    }
    text(b, STP_K_HINT, STP_FONT_SMALL, s->note);
    for (size_t i = 0; s->hist != NULL && i < s->n_hist; ++i, b->y += BKP_ROW_H) {
        if (!on_screen(b, h)) continue;
        icon(add(b, STP_K_ROW, BKP_ACT_VISIT, (bm_id)i, b->x, b->w - ICON_W, BKP_ROW_H, s->hist[i]), STP_ICON_CLOCK, 0);
        (void)add(b, STP_K_REMOVE, BKP_ACT_FORGET, (bm_id)i, b->x + b->w - ICON_W, ICON_W, BKP_ROW_H, "Forget");
    }
    if (s->n_hist == 0)
        text(b, STP_K_TEXT, STP_FONT_BODY, searching ? "No visited page matches your search." : "No history recorded.");
}

static void nav(builder *b, stp_layout *out, bkp_act act, bm_id arg, stp_icon i, int on, const char *label) {
    stp_item *it = add(b, STP_K_NAV, act, arg, SIDE_PAD, out->side_w - 2.0 * SIDE_PAD, 36.0, label);
    icon(it, i, on);
    if (it != NULL) it->fixed = 1;
    b->y += 38.0;
}

void bkp_build(const bkp_state *s, double w, double h, double scroll, stp_measure m, void *ctx, stp_layout *out) {
    if (out == NULL) return;
    out->n = 0;
    out->side_w = out->total_h = 0.0;
    if (s == NULL || s->t == NULL || m == NULL) return;
    w = sane(w);
    h = sane(h);
    if (!isfinite(scroll) || scroll < 0.0) scroll = 0.0;
    int narrow = w < STP_COMPACT_W, hist = s->view == BKP_VIEW_HISTORY;
    int searching = !narrow && s->search != NULL && s->search[strspn(s->search, " ")] != '\0';
    bm_id folder = is_folder(s->t, s->folder) ? s->folder : BM_ROOT;
    out->side_w = narrow ? STP_SIDE_NARROW : STP_SIDE_W;

    builder b = { .m = m, .ctx = ctx, .o = out, .y = SEARCH_Y };
    if (!narrow) {
        stp_item *q = add(&b, STP_K_FIELD, BKP_ACT_FIELD, BKP_F_SEARCH, SIDE_PAD + 4.0, out->side_w - 2.0 * (SIDE_PAD + 4.0), CTL_H, NULL);
        if (q != NULL) { q->sub = hist ? "Search history" : "Search bookmarks"; q->fixed = 1; }
        b.y += CTL_H + 14.0;
    }
    int plain = !hist && !searching;
    nav(&b, out, BKP_ACT_VIEW, BKP_VIEW_HISTORY, STP_ICON_CLOCK, hist, narrow ? NULL : "History");
    nav(&b, out, BKP_ACT_FOLDER, BM_ROOT, STP_ICON_STAR, plain && folder == BM_ROOT, narrow ? NULL : "Bookmarks");
    size_t shown = 0;
    for (bm_id i = bm_first(s->t, BM_ROOT); !narrow && i != BM_NONE && shown < BKP_SIDE_FOLDERS && b.y + 36.0 <= h; i = bm_next(s->t, i)) {
        if (!is_folder(s->t, i)) continue;
        nav(&b, out, BKP_ACT_FOLDER, i, STP_ICON_FOLDER, plain && folder == i, name_of(s->t, i));
        ++shown;
    }

    double room = w - out->side_w, pad = narrow ? PAD_PAGE / 2.0 : PAD_PAGE;
    b.w = room - 2.0 * pad;
    if (b.w > COLUMN_W) b.w = COLUMN_W;
    if (b.w < 160.0) b.w = 160.0;
    b.x = out->side_w + pad;
    b.y = PAD_PAGE - 4.0;
    b.scroll = scroll;
    if (hist) history(&b, s, searching, h);
    else marks(&b, s, folder, searching, h);
    out->total_h = b.y + PAD_PAGE;
}

/* --- star panel --- */

/* The folder the bookmark is in, a step up, and the ones inside it. */
static void star_folders(builder *b, const bkp_star *s, bm_id in) {
    bm_info x;
    int n = 0;
    if (in != BM_ROOT && bm_get(s->t, in, &x) == 0) {
        icon(add(b, STP_K_ROW, BKP_ACT_PUT, x.parent, b->x, b->w, BKP_ROW_H, name_of(s->t, x.parent)), STP_ICON_UP, 0);
        b->y += BKP_ROW_H;
    }
    for (bm_id i = bm_first(s->t, in); i != BM_NONE; i = bm_next(s->t, i)) {
        if (!is_folder(s->t, i)) continue;
        if (n++ >= BKP_STAR_FOLDERS) { text(b, STP_K_HINT, STP_FONT_SMALL, "More folders in the bookmarks manager."); break; }
        icon(add(b, STP_K_ROW, BKP_ACT_PUT, i, b->x, b->w, BKP_ROW_H, name_of(s->t, i)), STP_ICON_FOLDER, 0);
        b->y += BKP_ROW_H;
    }
    if (n == 0) text(b, STP_K_HINT, STP_FONT_SMALL, "No folders inside this one.");
    b->y += CTL_GAP;
}

void bkp_star_build(const bkp_star *s, stp_rect anchor, double win_w, double win_h,
                    stp_measure m, void *ctx, stp_rect *box, stp_layout *out) {
    if (box != NULL) *box = (stp_rect){ 0.0, 0.0, 0.0, 0.0 };
    if (out != NULL) { out->n = 0; out->side_w = out->total_h = 0.0; }
    bm_info x;
    if (s == NULL || m == NULL || box == NULL || out == NULL || bm_get(s->t, s->id, &x) != 0 || x.folder) return;
    win_w = sane(win_w);
    win_h = sane(win_h);
    double w = BKP_STAR_W;
    if (w > win_w - 2.0 * MARGIN) w = win_w - 2.0 * MARGIN;
    if (w < 3.0 * STAR_PAD) return;
    double right = isfinite(anchor.x + anchor.w) ? anchor.x + anchor.w : win_w;
    double left = right - w, top = (isfinite(anchor.y + anchor.h) && anchor.y + anchor.h > 0.0) ? anchor.y + anchor.h + STAR_GAP : 0.0;
    if (left > win_w - MARGIN - w) left = win_w - MARGIN - w;
    if (left < MARGIN) left = MARGIN;

    builder b = { .m = m, .ctx = ctx, .o = out, .x = left + STAR_PAD, .w = w - 2.0 * STAR_PAD, .y = top + STAR_PAD };
    text(&b, STP_K_H2, STP_FONT_H2, "Bookmark saved");
    b.y += CTL_GAP;
    (void)add(&b, STP_K_FIELD, BKP_ACT_FIELD, BKP_F_STAR, b.x, b.w, CTL_H, NULL);
    b.y += CTL_H + CTL_GAP;
    stp_item *in = add(&b, STP_K_ROW, BKP_ACT_PICK, 0, b.x, b.w, BKP_ROW_H, name_of(s->t, x.parent));
    icon(in, STP_ICON_FOLDER, s->picking);
    if (in != NULL) in->sub = s->picking ? "Close" : "Change folder";
    b.y += BKP_ROW_H + CTL_GAP / 2.0;
    if (s->picking) star_folders(&b, s, x.parent);
    if (s->host != NULL) {
        static const char WHAT[] = "JavaScript, images, styles and other hosts load on this site. Its certificate is still "
                                   "verified. Turn it on only for a site you rely on.";
        double tw = b.w - 50.0, h = stp_line_h(STP_FONT_BODY) + 14.0;
        size_t len;
        for (const char *p = WHAT; *p != '\0'; h += stp_line_h(STP_FONT_SMALL)) p += stp_wrap(p, tw, STP_FONT_SMALL, m, ctx, &len);
        stp_item *it = add(&b, STP_K_SWITCH, BKP_ACT_TRUST, 0, b.x, b.w, h, "Trust this site");
        if (it != NULL) { it->sub = WHAT; it->on = s->trusted; it->text_w = tw; }
        b.y += h + CTL_GAP;
    }
    line_open(&b);
    primary(button(&b, BKP_ACT_DONE, 0, "Done"));
    (void)button(&b, BKP_ACT_DROP, 0, "Remove");
    (void)button(&b, BKP_ACT_MANAGE, 0, "All bookmarks");
    b.y += CTL_H + STAR_PAD;
    double bottom = b.y < win_h - MARGIN ? b.y : win_h - MARGIN;        /* a short window cuts it */
    *box = (stp_rect){ left, top, w, bottom > top ? bottom - top : 0.0 };
    int n = 0;
    for (int i = 0; i < out->n; ++i)                                    /* only what fits exists */
        if (out->it[i].r.y + out->it[i].r.h <= top + box->h + 0.5) out->it[n++] = out->it[i];
    out->n = n;
}
