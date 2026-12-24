/*
 * bui_files -- <input type=file> in the window (spec/js_blob.md): opens the file panel for a control,
 * keeps what the user picked, gives it to the page that asked, paints it and submits it for a page
 * without script. Only a press of the user opens the panel, whatever a page's worker says.
 */
#define _GNU_SOURCE
#include "bui_shared.h"

#include <sys/random.h>

#include "form.h"
#include "page_view.h"

#define FILES_EMPTY  "No file selected."
#define FILES_EMPTYS "No files selected."
#define FILES_BROWSE "Browse\xE2\x80\xA6"
#define FILES_GAP    4.0              /* between the button and the label */
#define FILES_LABEL_EM 12.0           /* the label's least width */
#define FILES_BTN_PX 5.0              /* the button's border and inline padding */

void files_forget(ui_input_state *st) {
    for (size_t i = 0; i < st->nfiles; ++i) free(st->files[i]);
    free(st->files);
    free(st->file_label);
    st->files = NULL;
    st->file_label = NULL;
    st->nfiles = 0;
}

void files_move(ui_input_state *to, ui_input_state *from) {
    files_forget(to);
    to->files = from->files;
    to->nfiles = from->nfiles;
    to->file_label = from->file_label;
    from->files = NULL;
    from->file_label = NULL;
    from->nfiles = 0;
}

static ui_input_state *state_of(browser_window *w, dom_node_id node, const rd_block *b) {
    for (size_t i = 0; i < w->input_count; ++i) {
        const rd_block *k = w->inputs[i].blk;
        if (k == NULL || k->input_type != PV_IN_FILE) continue;
        if (b != NULL ? k == b : (node != DOM_NODE_NONE && k->node_id == node)) return &w->inputs[i];
    }
    return NULL;
}

static void keep(ui_input_state *st, char **paths, size_t n) {
    char l[FPK_LABEL_MAX];
    files_forget(st);
    st->files = (char **)calloc(n, sizeof *st->files);
    for (size_t i = 0; st->files != NULL && i < n; ++i)
        if ((st->files[st->nfiles] = strdup(paths[i])) != NULL) st->nfiles++;
    if (n == 1) (void)fpk_label(strrchr(paths[0], '/') + 1, l, sizeof l);
    else snprintf(l, sizeof l, "%zu files selected.", n);
    st->file_label = strdup(l);
}

/* The panel ended for a control of the page (or of a frame): the page hears about it. */
static void page_picked(browser_window *w, const picker_for *who, char **paths, size_t n) {
    int mine = who->uid == w->live.uid;
    if (who->doc != w->live.doc_gen) return;                      /* another document by now */
    tab *t = mine ? w->live.tab_worker : fh_window_tab(w->live.frames, who->uid);
    if (t == NULL) return;
    ui_input_state *st = mine ? state_of(w, (dom_node_id)who->node, NULL) : NULL;
    if (n > 0 && st != NULL) keep(st, paths, n);
    size_t cap = n * (FPK_LABEL_MAX + 256u) + 1, len = 0;
    char *m = (char *)malloc(cap);
    if (m == NULL) return;
    m[0] = '\0';
    for (size_t i = 0; i < n; ++i) len += tab_grant_file(t, paths[i], m + len, cap - len);
    if (n == 0 || len > 0) win_enqueue(w, WIN_ACT_EVENT, who->uid, TAB_WSE_FILES, who->node, m, len);
    free(m);
}

/* The same for a page without script: the window is the only one that knows. */
static void window_picked(browser_window *w, const picker_for *who, char **paths, size_t n) {
    if (n == 0 || who->doc != w->live.doc_gen || who->uid != w->live.uid) return;
    if (who->node >= 0 && (size_t)who->node < w->input_count && w->inputs[who->node].blk != NULL
        && w->inputs[who->node].blk->input_type == PV_IN_FILE) keep(&w->inputs[who->node], paths, n);
}

static void open_panel(browser_window *w, int many, const char *accept, picker_done done, uint32_t uid, int node) {
    picker_for who = { uid, w->live.doc_gen, node };
    picker_open(w, many ? "Choose files" : "Choose a file", many ? "Choose" : "Choose", accept, many, done, &who);
}

void files_press(browser_window *w, const rd_block *b) {
    ui_input_state *st = state_of(w, DOM_NODE_NONE, b);
    if (st == NULL || b->ctl_lock == 2) return;
    if (page_trusted(w) && w->caps.js && w->live.tab_worker != NULL) return;     /* its click decides (TAB_WS_FILES) */
    open_panel(w, b->checked == 1, b->text, window_picked, w->live.uid, (int)(st - w->inputs));
}

void files_from_page(browser_window *w, uint32_t uid, const tab_page *page) {
    const tab_ws_op *ask = NULL;
    for (size_t i = 0; i < page->nws; ++i) {
        const tab_ws_op *op = &page->ws[i];
        if (op->kind != TAB_WS_FILES || op->len == 0 || strlen(op->data) != op->len) continue;
        if (op->data[0] == '?') { ask = op; continue; }
        ui_input_state *st = (op->data[0] == '=' && uid == w->live.uid) ? state_of(w, (dom_node_id)op->id, NULL) : NULL;
        if (st == NULL) continue;
        char l[FPK_LABEL_MAX];
        files_forget(st);
        if (fpk_label(op->data + 1, l, sizeof l) > 0) st->file_label = strdup(l);
        redraw(w);
    }
    if (ask == NULL || picker_shown(w) || w->activation_ms == 0 || now_ms() - w->activation_ms > UI_ACTIVATION_MS) return;
    const char *nl = strchr(ask->data, '\n');
    if (nl != ask->data + 2) return;
    w->activation_ms = 0;                                         /* one press opens one panel */
    open_panel(w, ask->data[1] == '1', nl + 1, page_picked, uid, ask->id);
}

/* --- submission without script --- */

int files_form_multipart(browser_window *w, const rd_block *rep, char **out, size_t *len) {
    fm_part parts[UI_FORM_FIELDS_MAX + PICKER_MAX_FILES];
    char *own[UI_FORM_FIELDS_MAX + PICKER_MAX_FILES], names[1][1] = { "" };
    size_t n = 0, no = 0, total = 0;
    int rc = 0;
    fm_field fields[UI_FORM_FIELDS_MAX];
    char *picked[UI_FORM_FIELDS_MAX] = { NULL };
    const rd_block *from[UI_FORM_FIELDS_MAX];
    size_t nf = form_fields(w, rep, fields, picked, from);
    for (size_t i = 0; i < nf && rc == 0; ++i) {
        const size_t room = sizeof parts / sizeof *parts;
        if (from[i]->input_type != PV_IN_FILE) {
            if (n < room) parts[n++] = (fm_part){ .name = fields[i].name, .value = fields[i].value };
            continue;
        }
        const ui_input_state *st = state_of(w, DOM_NODE_NONE, from[i]);
        if (st == NULL || st->nfiles == 0) {
            if (n < room) parts[n++] = (fm_part){ .name = fields[i].name, .filename = names[0] };
            continue;
        }
        for (size_t k = 0; k < st->nfiles && rc == 0; ++k) {
            size_t fl = 0;
            char *b = no + 1 < room && n < room ? (char *)read_file_bounded(st->files[k], FM_MULTIPART_MAX - total, &fl) : NULL;
            if (b == NULL) { rc = -1; break; }                    /* never a form without a file it says it has */
            own[no++] = b;
            total += fl;
            const char *base = strrchr(st->files[k], '/') + 1;
            parts[n++] = (fm_part){ .name = fields[i].name, .filename = base, .type = fpk_mime(base), .data = b, .len = fl };
        }
    }
    uint8_t r[16];
    char bd[64] = "----geckoformboundary";
    if (rc == 0 && getrandom(r, sizeof r, 0) != (ssize_t)sizeof r) rc = -1;
    for (size_t i = 0, at = strlen(bd); rc == 0 && i < sizeof r; ++i, at += 2) snprintf(bd + at, sizeof bd - at, "%02x", r[i]);
    if (rc == 0 && fm_multipart(parts, n, bd, out, len) != FM_OK) rc = -1;
    for (size_t i = 0; i < no; ++i) free(own[i]);
    for (size_t i = 0; i < nf; ++i) free(picked[i]);
    return rc;
}

/* --- the control --- */

static double button_w(cairo_t *cr) { return measure_slice(cr, FILES_BROWSE, sizeof FILES_BROWSE - 1) + 2.0 * FILES_BTN_PX; }

double files_width(cairo_t *cr, const ui_theme *th, const rd_block *b, double avail) {
    control_font(cr, th, b);
    cairo_matrix_t m;
    cairo_get_font_matrix(cr, &m);
    double wv = button_w(cr) + FILES_GAP + FILES_LABEL_EM * m.xx;
    return wv > avail ? avail : wv;
}

void files_paint(cairo_t *cr, browser_window *w, const rd_block *b, double x, double y, double width,
                 double baseline, double height) {
    const ui_input_state *st = state_of(w, DOM_NODE_NONE, b);
    const char *label = (st != NULL && st->file_label != NULL && st->file_label[0] != '\0') ? st->file_label
                      : b->checked == 1 ? FILES_EMPTYS : FILES_EMPTY;
    control_font(cr, &w->theme, b);
    double bw = button_w(cr);
    cairo_save(cr);
    cairo_rectangle(cr, x, y, width, height);
    cairo_clip(cr);
    paint_button_face(cr, w, x, y, bw, height);
    if (w->force_theme) set_rgb(cr, w->theme.button_text);
    else cairo_set_source_rgba(cr, 0.0, 0.0, 0.0, b->ctl_lock == 2 ? 0.45 : 1.0);
    draw_slice(cr, x + FILES_BTN_PX, baseline, FILES_BROWSE, sizeof FILES_BROWSE - 1);
    double lx = x + bw + FILES_GAP, room = width - bw - FILES_GAP;
    if (b->fg_rgb >= 0 && !w->force_theme) set_packed_rgba(cr, b->fg_rgb);
    else set_rgb(cr, w->theme.text);
    size_t n = strlen(label);
    if (measure_slice(cr, label, n) <= room) {
        draw_slice(cr, lx, baseline, label, n);
    } else {                                                      /* the end stays: it has the extension */
        size_t tail = n > 8 ? n - 8 : 0, head = tail;
        char t[FPK_LABEL_MAX + 8];
        while (tail > 0 && ((unsigned char)label[tail] & 0xC0) == 0x80) --tail;
        do {
            while (head > 0 && ((unsigned char)label[--head] & 0xC0) == 0x80) { }
            snprintf(t, sizeof t, "%.*s\xE2\x80\xA6%s", (int)head, label, label + tail);
        } while (head > 0 && measure_slice(cr, t, strlen(t)) > room);
        draw_slice(cr, lx, baseline, t, strlen(t));
    }
    cairo_restore(cr);
}
