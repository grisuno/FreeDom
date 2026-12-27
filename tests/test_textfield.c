/*
 * test_textfield — CMocka suite for the pure editable text-field primitive.
 *
 * Covers init/clear/set, insert at the cursor, backspace/delete edges, cursor
 * movement with saturation, home/end, the NULL-safe accessors, and the
 * fail-closed FULL edges (set too long, insert into a full buffer leave the field
 * intact).
 */

#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <cmocka.h>

#include "textfield.h"

static void test_init_and_accessors(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    assert_int_equal(tf_len(&f), 0);
    assert_int_equal(tf_cursor(&f), 0);
    assert_string_equal(tf_text(&f), "");
}

static void test_null_safe(void **state) {
    (void)state;
    /* void ops are no-ops, status ops report NULL, readers return neutral. */
    tf_init(NULL);
    tf_clear(NULL);
    tf_backspace(NULL);
    tf_delete(NULL);
    tf_move(NULL, 3);
    tf_home(NULL);
    tf_end(NULL);
    assert_int_equal(tf_insert(NULL, 'x'), TF_ERR_NULL_ARG);
    assert_int_equal(tf_set(NULL, "hi"), TF_ERR_NULL_ARG);
    assert_string_equal(tf_text(NULL), "");
    assert_int_equal(tf_len(NULL), 0);
    assert_int_equal(tf_cursor(NULL), 0);
}

static void test_set(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    assert_int_equal(tf_set(&f, "Freedom/0.1"), TF_OK);
    assert_string_equal(tf_text(&f), "Freedom/0.1");
    assert_int_equal(tf_len(&f), 11);
    assert_int_equal(tf_cursor(&f), 11); /* cursor at end */
    assert_int_equal(tf_set(&f, NULL), TF_ERR_NULL_ARG);
    assert_int_equal(tf_set(&f, ""), TF_OK);
    assert_int_equal(tf_len(&f), 0);
    tf_free(&f);
}

static void test_insert_sequence(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    const char *s = "abc";
    for (const char *p = s; *p; ++p) assert_int_equal(tf_insert(&f, *p), TF_OK);
    assert_string_equal(tf_text(&f), "abc");
    assert_int_equal(tf_cursor(&f), 3);

    /* Insert in the middle: move cursor back two, insert 'X' -> "aXbc". */
    tf_move(&f, -2);
    assert_int_equal(tf_cursor(&f), 1);
    assert_int_equal(tf_insert(&f, 'X'), TF_OK);
    assert_string_equal(tf_text(&f), "aXbc");
    assert_int_equal(tf_cursor(&f), 2);
    tf_free(&f);
}

static void test_backspace_delete(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    assert_int_equal(tf_set(&f, "hello"), TF_OK);

    tf_backspace(&f); /* remove 'o' */
    assert_string_equal(tf_text(&f), "hell");
    assert_int_equal(tf_cursor(&f), 4);

    tf_home(&f);
    tf_delete(&f); /* remove leading 'h' */
    assert_string_equal(tf_text(&f), "ell");
    assert_int_equal(tf_cursor(&f), 0);

    /* Edges: backspace at start, delete at end are no-ops. */
    tf_backspace(&f);
    assert_string_equal(tf_text(&f), "ell");
    tf_end(&f);
    tf_delete(&f);
    assert_string_equal(tf_text(&f), "ell");
    assert_int_equal(tf_cursor(&f), 3);
    tf_free(&f);
}

static void test_move_saturates(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    assert_int_equal(tf_set(&f, "ab"), TF_OK);
    tf_move(&f, -100);
    assert_int_equal(tf_cursor(&f), 0);
    tf_move(&f, 100);
    assert_int_equal(tf_cursor(&f), 2);
    tf_move(&f, -1);
    assert_int_equal(tf_cursor(&f), 1);
    tf_free(&f);
}

static void test_full_fails_closed(void **state) {
    (void)state;
    tf_field f = { 0 };
    char *big = (char *)malloc(TF_MAX + 1);
    assert_non_null(big);
    memset(big, 'z', TF_MAX);
    big[TF_MAX] = '\0';
    assert_int_equal(tf_set(&f, "seed"), TF_OK);
    assert_int_equal(tf_set(&f, big), TF_ERR_FULL);
    assert_int_equal(tf_insert_text(&f, big, TF_MAX), TF_ERR_FULL);
    assert_string_equal(tf_text(&f), "seed");
    big[TF_MAX - 1] = '\0';
    assert_int_equal(tf_set(&f, big), TF_OK);
    assert_int_equal(tf_insert(&f, 'b'), TF_ERR_FULL);
    assert_int_equal(tf_len(&f), TF_MAX - 1);
    free(big);
    tf_free(&f);
    tf_free(&f);
}

/* The field as "text" with | at the caret and [ ] around the selection. */
static const char *show(const tf_field *f) {
    static char out[128];
    size_t a = 0, b = 0, k = 0;
    int sel = tf_selection(f, &a, &b);
    for (size_t i = 0; i <= tf_len(f) && k + 4 < sizeof out; ++i) {
        if (sel && i == b) out[k++] = ']';
        if (i == tf_cursor(f)) out[k++] = '|';
        if (sel && i == a) out[k++] = '[';
        if (i < tf_len(f)) out[k++] = tf_text(f)[i];
    }
    out[k] = '\0';
    return out;
}

static void test_selection(void **state) {
    (void)state;
    tf_field f = { 0 };
    assert_int_equal(tf_set(&f, "one two, three"), TF_OK);
    tf_word(&f, -1, 0);
    assert_string_equal(show(&f), "one two, |three");
    tf_word(&f, -1, 1);
    assert_string_equal(show(&f), "one |[two, ]three");
    tf_move(&f, 1);                                       /* collapses to the side it moves to */
    assert_string_equal(show(&f), "one two, |three");
    tf_step(&f, -2, 1);
    tf_move(&f, -1);
    assert_string_equal(show(&f), "one two|, three");
    tf_word(&f, 1, 0);
    assert_string_equal(show(&f), "one two, three|");
    tf_pick_word(&f, 5);
    assert_string_equal(show(&f), "one [two]|, three");
    assert_int_equal(tf_insert(&f, 'X'), TF_OK);
    assert_string_equal(show(&f), "one X|, three");
    tf_select_all(&f);
    assert_string_equal(show(&f), "[one X, three]|");
    tf_backspace(&f);
    assert_string_equal(show(&f), "|");
    assert_int_equal(tf_set(&f, "a\xC3\xB1o b"), TF_OK);
    tf_pick_word(&f, 2);                                  /* inside a character */
    tf_delete(&f);
    assert_string_equal(show(&f), "| b");
    tf_to(&f, 99, 1);
    assert_string_equal(show(&f), "[ b]|");
    tf_free(&f);
}

static void test_lines(void **state) {
    (void)state;
    tf_field f = { 0 };
    assert_int_equal(tf_insert_text(&f, "\r\na\r\nb\x01\tc\n\n", 10), TF_OK);
    assert_string_equal(tf_text(&f), "a b\tc");
    tf_clear(&f);
    f.multiline = 1;
    assert_int_equal(tf_insert_text(&f, "ab\r\ncd\ref", 9), TF_OK);
    assert_string_equal(tf_text(&f), "ab\ncd\nef");
    tf_to(&f, 4, 0);
    tf_edge(&f, -1, 0);
    assert_int_equal(tf_cursor(&f), 3);
    tf_edge(&f, 1, 1);
    assert_string_equal(show(&f), "ab\n[cd]|\nef");
    f.multiline = 0;
    tf_edge(&f, -1, 0);
    assert_int_equal(tf_cursor(&f), 0);
    tf_free(&f);
}

static void test_undo(void **state) {
    (void)state;
    tf_field f = { 0 }, g = { 0 };
    for (const char *p = "abc"; *p != '\0'; ++p) assert_int_equal(tf_insert(&f, *p), TF_OK);
    assert_int_equal(tf_insert_text(&f, " pasted", 7), TF_OK);
    tf_backspace(&f);
    tf_backspace(&f);
    unsigned gen = f.gen;
    assert_true(tf_undo(&f));
    assert_true(f.gen != gen);
    assert_string_equal(show(&f), "abc pasted|");
    assert_true(tf_undo(&f));
    assert_string_equal(show(&f), "abc|");
    assert_true(tf_undo(&f));                             /* a typed run is one step */
    assert_string_equal(show(&f), "|");
    assert_false(tf_undo(&f));
    assert_true(tf_redo(&f));
    assert_true(tf_redo(&f));
    assert_string_equal(show(&f), "abc pasted|");
    tf_step(&f, -3, 1);
    assert_int_equal(tf_insert(&f, 'X'), TF_OK);
    assert_false(tf_redo(&f));
    assert_true(tf_undo(&f));
    assert_string_equal(show(&f), "abc pas|[ted]");
    tf_take(&g, &f);                                      /* moves everything, history included */
    assert_int_equal(tf_len(&f), 0);
    assert_true(tf_undo(&g));
    assert_string_equal(show(&g), "abc|");
    assert_int_equal(tf_set(&g, "new"), TF_OK);
    assert_false(tf_undo(&g));
    for (int i = 0; i < 4 * (int)TF_UNDO_MAX; ++i) assert_int_equal(tf_insert_text(&g, "x", 1), TF_OK);
    size_t n = 0;
    while (tf_undo(&g)) ++n;
    assert_int_equal(n, TF_UNDO_MAX);
    tf_free(&g);
    tf_free(&f);
}

/* A caret step and a deletion cover one whole character: half an "n with tilde" is not text. */
static void test_steps_whole_characters(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    assert_int_equal(tf_set(&f, "a\xC3\xB1\xE2\x82\xAC\xF0\x9F\x98\x80"), TF_OK);   /* a, n-tilde, euro, emoji */
    tf_backspace(&f);
    assert_string_equal(tf_text(&f), "a\xC3\xB1\xE2\x82\xAC");
    tf_move(&f, -1);
    assert_int_equal(tf_cursor(&f), 3);
    tf_move(&f, -1);
    assert_int_equal(tf_cursor(&f), 1);
    tf_move(&f, 2);
    assert_int_equal(tf_cursor(&f), 6);
    tf_move(&f, -2);
    tf_delete(&f);
    assert_string_equal(tf_text(&f), "a\xE2\x82\xAC");
    assert_int_equal(tf_set(&f, "\x80\x80\x80\x80\x80\x80"), TF_OK);   /* malformed: still progresses */
    for (int i = 0; i < 6; ++i) tf_backspace(&f);
    assert_int_equal(tf_len(&f), 0);
    tf_free(&f);
}

/* A secret field never moves its text, keeps no steps, and leaves zeros behind. */
static void test_secret(void **state) {
    (void)state;
    tf_field f;
    tf_init(&f);
    f.secret = 1;
    for (const char *p = "hunter2!"; *p != '\0'; ++p) assert_int_equal(tf_insert(&f, *p), TF_OK);
    const char *at = tf_text(&f);
    assert_false(tf_undo(&f));
    tf_backspace(&f);
    assert_string_equal(tf_text(&f), "hunter2");
    assert_int_equal(at[8], 0);
    assert_int_equal(at[7], 0);
    char big[TF_SECRET_MAX + 1];
    memset(big, 'x', sizeof big);
    assert_int_equal(tf_insert_text(&f, big, sizeof big), TF_ERR_FULL);
    assert_string_equal(tf_text(&f), "hunter2");
    assert_int_equal(tf_insert_text(&f, big, TF_SECRET_MAX - 7u), TF_OK);
    assert_int_equal(tf_insert(&f, 'y'), TF_ERR_FULL);
    assert_ptr_equal(tf_text(&f), at);
    tf_clear(&f);
    for (size_t i = 0; i <= TF_SECRET_MAX; ++i) assert_int_equal(at[i], 0);
    assert_true(f.secret);
    tf_free(&f);
}

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_init_and_accessors),
        cmocka_unit_test(test_null_safe),
        cmocka_unit_test(test_set),
        cmocka_unit_test(test_insert_sequence),
        cmocka_unit_test(test_backspace_delete),
        cmocka_unit_test(test_move_saturates),
        cmocka_unit_test(test_full_fails_closed),
        cmocka_unit_test(test_steps_whole_characters),
        cmocka_unit_test(test_selection),
        cmocka_unit_test(test_lines),
        cmocka_unit_test(test_undo),
        cmocka_unit_test(test_secret),
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
