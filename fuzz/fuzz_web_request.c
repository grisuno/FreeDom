/*
 * fuzz_web_request -- the parent side of webRequest (spec/web_request.md) fed by a hostile
 * background: [u8 permission set][messages separated by 0x01][0x02][url][0x01][initiator].
 * Oracles: an extension without webRequest is never asked; one without webRequestBlocking never
 * holds a request; a question is valid JSON that carries the request's own URL; an answer is a
 * redirect only with a target that fits.
 */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "json_lite.h"
#include "web_request.h"

#define CHECK(c) do { if (!(c)) abort(); } while (0)

static char *cut(const uint8_t **p, size_t *n, uint8_t sep) {
    size_t k = 0;
    while (k < *n && (*p)[k] != sep) ++k;
    char *s = (char *)malloc(k + 1);
    CHECK(s != NULL);
    memcpy(s, *p, k);
    s[k] = '\0';
    size_t used = k < *n ? k + 1 : k;
    *p += used;
    *n -= used;
    return s;
}

int LLVMFuzzerTestOneInput(const uint8_t *p, size_t n) {
    static const char *const M[4] = {
        "{\"permissions\":[\"<all_urls>\"]}",
        "{\"permissions\":[\"webRequest\",\"<all_urls>\"]}",
        "{\"permissions\":[\"webRequest\",\"webRequestBlocking\",\"<all_urls>\"]}",
        "{\"permissions\":[\"webRequest\",\"webRequestBlocking\"],\"host_permissions\":[\"https://*.a.test/*\"]}",
    };
    if (n < 2 || n > 65536) return 0;
    unsigned set = p[0] & 3u;
    int dest = p[0] >> 4;
    ++p;
    --n;
    wr_state *s = wr_new();
    if (s == NULL) return 0;
    CHECK(wr_set_ext(s, 1, M[set], strlen(M[set])) == 0);
    size_t ml = 0;
    while (ml < n && p[ml] != 2) ++ml;
    const uint8_t *mp = p;
    size_t left = ml;
    char target[64];
    while (left > 0) {
        size_t before = left;
        const uint8_t *at = mp;
        char *m = cut(&mp, &left, 1);
        size_t len = before - left;
        if (len > 0 && at[len - 1] == 1) --len;
        (void)wr_message(s, 1, m, len);
        uint64_t id;
        const char *j;
        size_t jl;
        int last;
        if (wr_filter_piece(m, len, &id, &last, &j, &jl)) CHECK(j + jl == m + len && (last == 0 || last == 1));
        if (wr_answer_id(m, len, &id, &j, &jl)) {
            CHECK(j + jl == m + len);
            wr_verdict v = wr_answer(j, jl, target, sizeof target);
            CHECK((v == WR_REDIRECT) == (target[0] != '\0'));
            /* what it changes is well formed, allowed, and changes nothing when asked again of the result */
            static const char L[] = "Accept: a\nCookie: s=1\nReferer: r\naccept: b\nHost: h\n";
            char ops[512], ops2[1024];
            for (int side = 0; side < 2; ++side) {
                if (wr_answer_headers(j, jl, (ho_side)side, L, ops, sizeof ops) != 0) continue;
                const char *o = ops;
                ho_op op;
                while (ho_next(&o, &op)) {
                    CHECK(ho_allowed((ho_side)side, op.op, op.name, op.name_len));
                    CHECK((op.op == '-') == (op.value_len == 0));
                }
                char *now = ho_apply(L, ops);
                CHECK(now != NULL && wr_answer_headers(j, jl, (ho_side)side, now, ops2, sizeof ops2) == 0);
                CHECK(side == HO_REQUEST || ops2[0] == '\0');
                free(now);
            }
        }
        free(m);
    }
    if (ml < n) {
        const uint8_t *q = p + ml + 1;
        size_t ql = n - ml - 1;
        char *url = cut(&q, &ql, 1), *from = cut(&q, &ql, 1);
        wr_request r = { .url = url, .initiator = from, .dest = dest, .tab = 3, .status = 200, .now_ms = 1.0, .id = 5,
                         .headers = from, .redirect = from };
        wr_request f = r;                       /* a body goes only to who may hold requests, and once */
        f.id = 7;
        int took = wr_filter_take(s, 1, &f);
        CHECK(!took || (set >= 2 && wr_may_block(s, 1)));
        CHECK(wr_filter_take(s, 1, &f) == 0);
        for (int ev = 0; ev < WR_EVENTS; ++ev) {
            int block = 0;
            size_t len = 0;
            char *w = wr_question(s, 1, (wr_event)ev, &r, 9, &block, &len);
            if (w == NULL) continue;
            CHECK(set != 0 && strlen(w) == len);
            CHECK(!block || (set >= 2 && (ev == WR_BEFORE_REQUEST || ev == WR_BEFORE_HEADERS || ev == WR_HEADERS_RECEIVED)));
            CHECK(strncmp(w, block ? "w\t9\t" : "w\t0\t", 4) == 0);
            jsl_doc *d = jsl_parse(w + 4, len - 4, 0);
            CHECK(d != NULL);
            const char *u = jsl_get_str(d, jsl_get(d, jsl_root(d), "d"), "url");
            CHECK(u != NULL && (strcmp(u, url) == 0 || strlen(url) > WR_MAX_URL));
            jsl_free(d);
            free(w);
        }
        free(url);
        free(from);
    }
    wr_free(s);
    return 0;
}
