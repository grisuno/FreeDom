/* textfield -- see include/textfield.h and spec/textfield.md. */
#include "textfield.h"

#include "utf8_step.h"

#include <stdlib.h>
#include <string.h>

typedef struct snap { char *s; size_t len, cursor, anchor; } snap;

/* A stack of the states to go back to, oldest first. */
typedef struct stack { snap v[TF_UNDO_MAX]; size_t n, bytes; } stack;

typedef enum edit_kind { ED_NONE = 0, ED_TYPE, ED_ERASE, ED_OTHER } edit_kind;

struct tf_history {
    stack     undo, redo;
    edit_kind last;        /* what the newest step was made by */
    size_t    at;          /* where that left the caret: a run goes on only from there */
};

/* Zeros the compiler may not leave out. */
static void wipe(char *p, size_t n) {
    for (volatile char *v = p; n > 0; --n) *v++ = 0;
}

static void stack_drop_oldest(stack *k) {
    if (k->n == 0) return;
    k->bytes -= k->v[0].len;
    free(k->v[0].s);
    memmove(k->v, k->v + 1, --k->n * sizeof k->v[0]);
}

static void stack_clear(stack *k) { while (k->n > 0) { free(k->v[--k->n].s); } k->bytes = 0; }

static void stack_push(stack *k, const tf_field *f) {
    snap s = { (char *)malloc(f->len + 1), f->len, f->cursor, f->anchor };   /* len < TF_MAX */
    if (s.s == NULL) { stack_clear(k); return; }        /* a history with a hole would lie */
    memcpy(s.s, tf_text(f), f->len + 1);
    while (k->n > 0 && (k->n == TF_UNDO_MAX || k->bytes + s.len > TF_MAX)) stack_drop_oldest(k);
    k->v[k->n++] = s;
    k->bytes += s.len;
}

static void history_free(struct tf_history *h) {
    if (h == NULL) return;
    stack_clear(&h->undo);
    stack_clear(&h->redo);
    free(h);
}

/* Before a change: the present becomes a step, unless the change goes on with a run. */
static void remember(tf_field *f, edit_kind kind) {
    if (f->secret) return;
    if (f->hist == NULL && (f->hist = (struct tf_history *)calloc(1, sizeof *f->hist)) == NULL) return;
    struct tf_history *h = f->hist;
    int run = kind != ED_OTHER && kind == h->last && h->at == f->cursor && f->anchor == f->cursor;
    if (!run) stack_push(&h->undo, f);
    stack_clear(&h->redo);
    h->last = kind;
}

static void changed(tf_field *f) {
    ++f->gen;
    if (f->hist != NULL) f->hist->at = f->cursor;
}

void tf_init(tf_field *f) { if (f != NULL) memset(f, 0, sizeof *f); }

void tf_free(tf_field *f) {
    if (f == NULL) return;
    if (f->secret && f->buf != NULL) wipe(f->buf, f->cap);
    free(f->buf);
    history_free(f->hist);
    memset(f, 0, sizeof *f);
}

void tf_take(tf_field *dst, tf_field *src) {
    if (dst == NULL || src == NULL || dst == src) return;
    unsigned gen = dst->gen + src->gen + 1u;
    int multiline = dst->multiline;
    tf_free(dst);
    *dst = *src;
    dst->gen = gen;
    dst->multiline = multiline;
    memset(src, 0, sizeof *src);
}

static int reserve(tf_field *f, size_t len) {
    if (len >= TF_MAX) return -1;
    if (len < f->cap) return 0;
    if (f->secret && (len > TF_SECRET_MAX || f->cap != 0)) return -1;      /* its text never moves */
    size_t cap = f->secret ? TF_SECRET_MAX + 1u : f->cap == 0 ? 64u : f->cap;
    while (cap <= len) cap *= 2u;                         /* < 2 * TF_MAX */
    char *b = (char *)realloc(f->buf, cap);
    if (b == NULL) return -1;
    f->buf = b;
    f->cap = cap;
    return 0;
}

tf_status tf_set(tf_field *f, const char *s) {
    if (f == NULL || s == NULL) return TF_ERR_NULL_ARG;
    size_t n = strlen(s);
    if (reserve(f, n) != 0) return TF_ERR_FULL;
    memmove(f->buf, s, n);
    f->buf[n] = '\0';
    if (f->secret) wipe(f->buf + n, f->cap - n);
    f->len = f->cursor = f->anchor = n;
    history_free(f->hist);
    f->hist = NULL;
    changed(f);
    return TF_OK;
}

void tf_clear(tf_field *f) { (void)tf_set(f, ""); }

int tf_selection(const tf_field *f, size_t *a, size_t *b) {
    if (f == NULL || f->anchor == f->cursor) return 0;
    if (a != NULL) *a = f->anchor < f->cursor ? f->anchor : f->cursor;
    if (b != NULL) *b = f->anchor < f->cursor ? f->cursor : f->anchor;
    return 1;
}

/* Puts n bytes where [from, to) was; the caret goes after them. */
static tf_status splice(tf_field *f, size_t from, size_t to, const char *s, size_t n, edit_kind kind) {
    size_t rest = f->len - (to - from);
    if (n >= TF_MAX || reserve(f, rest + n) != 0) return TF_ERR_FULL;
    if (f->len == 0) f->buf[0] = '\0';
    remember(f, kind);
    memmove(f->buf + from + n, f->buf + to, f->len - to);
    if (n > 0) memcpy(f->buf + from, s, n);
    f->len = rest + n;
    f->buf[f->len] = '\0';
    if (f->secret) wipe(f->buf + f->len, f->cap - f->len);
    f->cursor = f->anchor = from + n;
    changed(f);
    return TF_OK;
}

tf_status tf_insert(tf_field *f, char c) {
    if (f == NULL) return TF_ERR_NULL_ARG;
    size_t a = f->cursor, b = f->cursor;
    (void)tf_selection(f, &a, &b);
    return splice(f, a, b, &c, 1, ED_TYPE);
}

tf_status tf_insert_text(tf_field *f, const char *s, size_t n) {
    if (f == NULL || s == NULL) return TF_ERR_NULL_ARG;
    if (n >= TF_MAX) return TF_ERR_FULL;
    char *t = (char *)malloc(n + 1);
    if (t == NULL) return TF_ERR_FULL;
    size_t k = 0;
    if (!f->multiline) {
        while (n > 0 && (s[0] == '\n' || s[0] == '\r')) { ++s; --n; }
        while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) --n;
    }
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c == '\r' && i + 1 < n && s[i + 1] == '\n') continue;
        if (c == '\r' || c == '\n') t[k++] = f->multiline ? '\n' : ' ';
        else if (c == '\t' || (c >= 0x20 && c != 0x7f)) t[k++] = (char)c;
    }
    size_t a = f->cursor, b = f->cursor;
    (void)tf_selection(f, &a, &b);
    tf_status r = (k == 0) ? TF_OK : splice(f, a, b, t, k, ED_OTHER);
    if (f->secret) wipe(t, n + 1);      /* k <= n, and n only shrank */
    free(t);
    return r;
}

static void erase(tf_field *f, int dir) {
    if (f == NULL) return;
    size_t a = f->cursor, b = f->cursor;
    if (tf_selection(f, &a, &b)) { (void)splice(f, a, b, NULL, 0, ED_OTHER); return; }
    if (dir < 0) a = u8_prev(tf_text(f), a);
    else b = u8_next(tf_text(f), f->len, b);
    if (a != b) (void)splice(f, a, b, NULL, 0, ED_ERASE);
}

void tf_backspace(tf_field *f) { erase(f, -1); }
void tf_delete(tf_field *f) { erase(f, 1); }

static void place(tf_field *f, size_t pos, int extend) {
    f->cursor = pos;
    if (!extend) f->anchor = pos;
}

void tf_step(tf_field *f, long delta, int extend) {
    if (f == NULL) return;
    size_t a, b, at = f->cursor;
    if (!extend && delta != 0 && tf_selection(f, &a, &b)) {     /* the first step is to its edge */
        at = delta < 0 ? a : b;
        delta += delta < 0 ? 1 : -1;
    }
    for (; delta < 0 && at > 0; ++delta) at = u8_prev(f->buf, at);
    for (; delta > 0 && at < f->len; --delta) at = u8_next(f->buf, f->len, at);
    place(f, at, extend);
}

void tf_move(tf_field *f, long delta) { tf_step(f, delta, 0); }

typedef enum char_class { CC_SPACE, CC_WORD, CC_MARK } char_class;

static char_class class_of(char ch) {
    unsigned char c = (unsigned char)ch;
    if (c == ' ' || c == '\t' || c == '\n') return CC_SPACE;
    if (c >= 0x80 || c == '_' || (c >= '0' && c <= '9') || ((c | 0x20u) >= 'a' && (c | 0x20u) <= 'z')) return CC_WORD;
    return CC_MARK;
}

void tf_word(tf_field *f, int dir, int extend) {
    if (f == NULL) return;
    const char *s = tf_text(f);
    size_t at = f->cursor;
    if (dir < 0) {
        while (at > 0 && class_of(s[at - 1]) != CC_WORD) --at;
        while (at > 0 && class_of(s[at - 1]) == CC_WORD) --at;
    } else {
        while (at < f->len && class_of(s[at]) != CC_WORD) ++at;
        while (at < f->len && class_of(s[at]) == CC_WORD) ++at;
    }
    place(f, at, extend);
}

void tf_edge(tf_field *f, int dir, int extend) {
    if (f == NULL) return;
    const char *s = tf_text(f);
    size_t at = f->cursor;
    if (dir < 0) while (at > 0 && !(f->multiline && s[at - 1] == '\n')) --at;
    else while (at < f->len && !(f->multiline && s[at] == '\n')) ++at;
    place(f, at, extend);
}

void tf_to(tf_field *f, size_t pos, int extend) {
    if (f == NULL) return;
    if (pos >= f->len) pos = f->len;
    else for (int k = 0; k < 3 && pos > 0 && u8_cont(f->buf[pos]); ++k) --pos;
    place(f, pos, extend);
}

void tf_home(tf_field *f) { tf_to(f, 0, 0); }
void tf_end(tf_field *f) { tf_to(f, tf_len(f), 0); }

void tf_select_all(tf_field *f) {
    if (f == NULL) return;
    f->anchor = 0;
    f->cursor = f->len;
}

void tf_pick_word(tf_field *f, size_t pos) {
    if (f == NULL || f->len == 0) return;
    const char *s = f->buf;
    if (pos >= f->len) pos = f->len - 1;
    char_class c = class_of(s[pos]);
    size_t a = pos, b = pos;
    while (a > 0 && class_of(s[a - 1]) == c && s[a - 1] != '\n') --a;
    while (b < f->len && class_of(s[b]) == c && s[b] != '\n') ++b;
    f->anchor = a;
    f->cursor = b;
}

/* The newest state of `from` becomes the text; the present one goes to `to`. */
static int travel(tf_field *f, stack *from, stack *to) {
    if (from->n == 0) return 0;
    snap s = from->v[from->n - 1];
    if (reserve(f, s.len) != 0) return 0;
    stack_push(to, f);
    --from->n;
    from->bytes -= s.len;
    memcpy(f->buf, s.s, s.len + 1);
    f->len = s.len;
    f->cursor = s.cursor;
    f->anchor = s.anchor;
    free(s.s);
    f->hist->last = ED_NONE;
    changed(f);
    return 1;
}

int tf_undo(tf_field *f) { return f != NULL && f->hist != NULL && travel(f, &f->hist->undo, &f->hist->redo); }
int tf_redo(tf_field *f) { return f != NULL && f->hist != NULL && travel(f, &f->hist->redo, &f->hist->undo); }

const char *tf_text(const tf_field *f) { return (f != NULL && f->buf != NULL) ? f->buf : ""; }
size_t tf_len(const tf_field *f) { return (f != NULL) ? f->len : 0; }
size_t tf_cursor(const tf_field *f) { return (f != NULL) ? f->cursor : 0; }
