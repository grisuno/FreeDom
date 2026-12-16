/*
 * fuzz_input_queue -- arbitrary push/pop sequences (spec/input_queue.md): a WebSocket message a page
 * receives travels here. Oracle: what is never merged (clicks, presses, keys, text, messages) comes
 * out exactly once, in order, with its bytes.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "input_queue.h"

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    static const char *T[] = { "wheel", "mousemove", "mouseover", "mouseout", "mousedown", "scroll", "keydown" };
    iq_queue q;
    memset(&q, 0, sizeof q);
    int *want = (int *)calloc(n + 1, sizeof *want);
    if (want == NULL) return 0;
    size_t wh = 0, wn = 0;
    int serial = 0, last_click = 0;
    for (size_t i = 0; i < n; ++i) {
        uint8_t b = d[i];
        iq_item it;
        if (b >= 64 && b < 70) {                     /* a press goes down / comes up */
            if (b < 67) { iq_hold(&q); continue; }
            iq_item up;
            iq_item_init(&up, IQ_MOUSE, b & 3);
            strcpy(up.type, IQ_T_UP);
            (void)iq_release(&q, b == 69 ? NULL : &up);
            if (b == 69) iq_item_free(&up);
            if (q.held || q.nkept != 0) abort();
            continue;
        }
        if (b < 64) {
            if (!iq_pop(&q, &it)) { if (q.n != 0) abort(); continue; }
            if (it.kind == IQ_CLICK) {               /* held clicks move behind the release, in order */
                if (it.key_code != 0) { if (it.key_code <= last_click) abort(); last_click = it.key_code; }
            } else if (it.key_code != 0) {
                if (wh >= wn || want[wh++] != it.key_code) abort();
                if (it.value_len != 0 && (it.value == NULL || it.value[0] != (char)it.key_code)) abort();
            }
            iq_item_free(&it);
            continue;
        }
        int k = b % 12, node = (b >> 4) & 3;
        iq_item_init(&it, k == 5 || k == 6 ? IQ_EVENT : k < 5 ? IQ_MOUSE : (iq_kind)(IQ_CLICK + (k - 7) % 3), node);
        if (k < 7) strcpy(it.type, T[k]);
        int keeps = (k == 4 || k >= 6);
        if (keeps) {
            it.key_code = ++serial;
            it.value_len = b & 7u;
            it.value = (char *)malloc(it.value_len + 1);
            if (it.value == NULL) break;
            memset(it.value, (char)serial, it.value_len);
            it.value[it.value_len] = '\0';
        }
        int rc = iq_push(&q, &it);
        if (it.value != NULL) abort();               /* always taken */
        if (keeps && rc == 0 && it.kind != IQ_CLICK) want[wn++] = serial;
        if (q.nkept > IQ_KEPT_MAX) abort();
        if (q.n > IQ_MAX || q.bytes > IQ_MAX_BYTES) abort();
    }
    iq_item it;
    (void)iq_release(&q, NULL);
    while (iq_pop(&q, &it)) {
        if (it.kind == IQ_CLICK) { if (it.key_code != 0) { if (it.key_code <= last_click) abort(); last_click = it.key_code; } }
        else if (it.key_code != 0 && (wh >= wn || want[wh++] != it.key_code)) abort();
        iq_item_free(&it);
    }
    if (wh != wn || q.bytes != 0) abort();
    iq_clear(&q);
    free(want);
    return 0;
}
