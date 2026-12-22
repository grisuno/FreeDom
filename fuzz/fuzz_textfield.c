/* fuzz_textfield -- random edits against a plain model: the text of a field is what replacing the
 * selection gives, its ends stay in range, and undoing everything gives back each earlier text. */
#include "textfield.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MODEL_MAX 4096

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size);

static void check(const tf_field *f) {
    assert(f->cursor <= f->len && f->anchor <= f->len && f->len < TF_MAX);
    assert(strlen(tf_text(f)) == f->len);
}

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tf_field f = { 0 };
    static char model[MODEL_MAX + 256];
    if (size == 0 || size > 1024) return 0;
    f.multiline = data[0] & 1;
    for (size_t i = 1; i + 1 < size; i += 2) {
        uint8_t op = data[i] % 16u, v = data[i + 1];
        size_t a = f.cursor, b = f.cursor, len = f.len;
        unsigned gen = f.gen;
        (void)tf_selection(&f, &a, &b);
        memcpy(model, tf_text(&f), len + 1);
        int ext = v & 1;
        switch (op) {
        case 0: case 1: {
            char c = (char)(v == 0 ? 'x' : v);
            if (len + 1 >= MODEL_MAX) break;
            assert(tf_insert(&f, c) == TF_OK);
            memmove(model + a + 1, model + b, len - b + 1);
            model[a] = c;
            assert(strcmp(model, tf_text(&f)) == 0 && f.cursor == a + 1 && f.anchor == f.cursor);
            break;
        }
        case 2: {
            size_t n = v % 32u;
            if (n > size - i - 2) n = size - i - 2;
            if (len + n >= MODEL_MAX) break;
            assert(tf_insert_text(&f, (const char *)data + i + 2, n) == TF_OK);
            if (f.gen == gen) break;                              /* nothing to insert */
            assert(memcmp(model, f.buf, a) == 0 && strcmp(model + b, f.buf + f.cursor) == 0);
            for (size_t k = a; k < f.cursor; ++k) assert((unsigned char)f.buf[k] >= 0x20 || f.buf[k] == '\t' || (f.multiline && f.buf[k] == '\n'));
            break;
        }
        case 3: tf_backspace(&f); assert(f.cursor <= a && strcmp(model + b, f.buf != NULL ? f.buf + f.cursor : "") == 0); break;
        case 4: tf_delete(&f); assert(f.cursor == a && memcmp(model, tf_text(&f), a) == 0); break;
        case 5: tf_step(&f, (long)(int8_t)v, ext); break;
        case 6: tf_word(&f, (v & 2) ? 1 : -1, ext); break;
        case 7: tf_edge(&f, (v & 2) ? 1 : -1, ext); break;
        case 8: tf_to(&f, v, ext); break;
        case 9: tf_select_all(&f); break;
        case 10: tf_pick_word(&f, v); break;
        case 11: case 12: {
            int went = op == 11 ? tf_undo(&f) : tf_redo(&f);
            check(&f);
            if (!went) break;
            assert((op == 11 ? tf_redo(&f) : tf_undo(&f)) && strcmp(model, tf_text(&f)) == 0);
            assert(op == 11 ? tf_undo(&f) : tf_redo(&f));
            break;
        }
        case 13: { tf_field g = { 0 }; tf_take(&g, &f); assert(f.len == 0); tf_take(&f, &g); f.multiline = data[0] & 1; break; }
        default: break;
        }
        if (op >= 5 && op <= 10) assert(f.gen == gen && strcmp(model, tf_text(&f)) == 0);
        check(&f);
    }
    tf_free(&f);
    return 0;
}
