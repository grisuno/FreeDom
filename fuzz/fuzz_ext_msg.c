/*
 * fuzz_ext_msg -- libFuzzer harness for ext_msg (spec/ext_background.md). A byte stream drives
 * windows and backgrounds; a shadow model of open requests is the oracle: every answer reaches
 * exactly the asker of a live request with its own id, once, and nothing else gets through.
 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ext_msg.h"

typedef struct { uint64_t id, local; uint32_t from, to; uint16_t ext; int open; } shadow;
static shadow sh[4096];
static size_t nsh;

static shadow *find(uint64_t id) {
    for (size_t i = 0; i < nsh; ++i) if (sh[i].open && sh[i].id == id) return &sh[i];
    return NULL;
}

static size_t live(void) { size_t k = 0; for (size_t i = 0; i < nsh; ++i) k += sh[i].open; return k; }

/* runtime.connect ports */
typedef struct { uint64_t id, local; uint32_t uid; uint16_t ext; int open; } pshadow;
static pshadow ps[4096];
static size_t nps;

static pshadow *pwin(uint32_t uid, uint16_t ext, uint64_t local) {
    for (size_t i = 0; i < nps; ++i) if (ps[i].open && ps[i].uid == uid && ps[i].ext == ext && ps[i].local == local) return &ps[i];
    return NULL;
}

static pshadow *pbg(uint16_t ext, uint64_t id) {
    for (size_t i = 0; i < nps; ++i) if (ps[i].open && ps[i].id == id && ps[i].ext == ext) return &ps[i];
    return NULL;
}

static size_t plive(void) { size_t k = 0; for (size_t i = 0; i < nps; ++i) k += ps[i].open; return k; }

int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) {
    xm_router x;
    xm_init(&x);
    nsh = 0;
    nps = 0;
    static const char kinds[] = "mrxtRXopd";
    for (size_t i = 0; i + 4 <= n; i += 4) {
        uint8_t op = d[i] % 5, a = d[i + 1] % 4, k = (uint8_t)kinds[d[i + 2] % 9], v = d[i + 3];
        uint32_t uid = 1u + (a & 3u);
        uint16_t ext = (uint16_t)(v & 1u);
        char msg[64];
        uint64_t num = (v >> 1) % 8u;   /* small ids so replies hit live requests */
        if (d[i + 2] & 0x80) num += XM_BG_KEY_BASE;   /* tabs.connect names */
        if (k == 't') snprintf(msg, sizeof msg, "t\t%llu\t%u\t\"p\"", (unsigned long long)num, uid);
        else if (k == 'o' && op == 1) snprintf(msg, sizeof msg, "o\t%llu\t%u\t\"n\"", (unsigned long long)num, uid);
        else snprintf(msg, sizeof msg, "%c\t%llu\t%s", k, (unsigned long long)num, (v & 0x80) ? "1" : "{}");
        xm_delivery dl;
        memset(&dl, 0, sizeof dl);
        if (op == 0) {   /* a window speaks */
            xm_sender s = { uid, uid, "https://a.test/", "https://a.test/", 0 };
            int got = xm_from_window(&x, &s, ext, msg, strlen(msg), &dl);
            if (k == 'm') {
                assert(got);
                xm_parsed p;
                assert(xm_parse(dl.data, dl.len, &p) == 0);
                if (dl.to_bg) {
                    assert(p.kind == 'm' && dl.ext == ext);
                    assert(nsh < sizeof sh / sizeof sh[0]);
                    sh[nsh++] = (shadow){ p.n, num, uid, 0, ext, 1 };
                } else {
                    assert(p.kind == 'x' && dl.uid == uid && p.n == num && live() >= XM_MAX_PENDING);
                }
            } else if (k == 'R' || k == 'X') {
                shadow *q = find(num);
                int ok = q != NULL && q->to == uid && q->ext == ext;
                assert(got == ok);
                if (ok) {
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    assert(dl.to_bg && dl.ext == ext && p.n == q->local && p.kind == (k == 'R' ? 'r' : 'x'));
                    q->open = 0;
                }
            } else if (k == 'o') {
                if (num >= XM_BG_KEY_BASE || pwin(uid, ext, num) != NULL) assert(!got);
                else {
                    assert(got);
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    if (dl.to_bg) {
                        assert(p.kind == 'o' && dl.ext == ext && pbg(ext, p.n) == NULL);
                        assert(nps < sizeof ps / sizeof ps[0]);
                        assert(p.n < XM_BG_KEY_BASE);
                        ps[nps++] = (pshadow){ p.n, num, uid, ext, 1 };
                    } else {
                        assert(p.kind == 'd' && dl.uid == uid && p.n == num && plive() >= XM_MAX_PORTS);
                    }
                }
            } else if (k == 'p' || k == 'd') {
                pshadow *q = pwin(uid, ext, num);
                assert(got == (q != NULL));
                if (q != NULL) {
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    assert(dl.to_bg && dl.ext == ext && p.kind == k && p.n == q->id);
                    if (k == 'd') q->open = 0;
                }
            } else {
                assert(!got);   /* a window cannot send background kinds */
            }
        } else if (op == 1) {   /* a background speaks */
            int got = xm_from_bg(&x, ext, msg, strlen(msg), &dl);
            if (k == 'r' || k == 'x') {
                shadow *q = find(num);
                int ok = q != NULL && q->to == 0 && q->ext == ext;
                assert(got == ok);
                if (ok) {
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    assert(!dl.to_bg && dl.uid == q->from && p.n == q->local && p.kind == k);
                    q->open = 0;
                }
            } else if (k == 't') {
                assert(got);
                xm_parsed p;
                assert(xm_parse(dl.data, dl.len, &p) == 0);
                if (!dl.to_bg) {
                    assert(p.kind == 't' && dl.uid == uid);
                    assert(nsh < sizeof sh / sizeof sh[0]);
                    sh[nsh++] = (shadow){ p.n, num, 0, uid, ext, 1 };
                } else {
                    assert(p.kind == 'x' && p.n == num && live() >= XM_MAX_PENDING);
                }
            } else if (k == 'o') {   /* tabs.connect */
                if (num < XM_BG_KEY_BASE || pbg(ext, num) != NULL) assert(!got);
                else {
                    assert(got);
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    if (!dl.to_bg) {
                        assert(p.kind == 'o' && dl.uid == uid && dl.ext == ext && p.n > XM_BG_KEY_BASE);
                        assert(pwin(uid, ext, p.n) == NULL);
                        assert(nps < sizeof ps / sizeof ps[0]);
                        ps[nps++] = (pshadow){ num, p.n, uid, ext, 1 };
                    } else {
                        assert(p.kind == 'd' && p.n == num && plive() >= XM_MAX_PORTS);
                    }
                }
            } else if (k == 'p' || k == 'd') {
                pshadow *q = pbg(ext, num);
                assert(got == (q != NULL));
                if (q != NULL) {
                    xm_parsed p;
                    assert(xm_parse(dl.data, dl.len, &p) == 0);
                    assert(!dl.to_bg && dl.uid == q->uid && p.kind == k && p.n == q->local);
                    if (k == 'd') q->open = 0;
                }
            } else {
                assert(!got);
            }
        } else if (op == 2 || op == 3) {   /* a window or a background goes away */
            xm_req g[XM_MAX_GONE];
            size_t c = op == 2 ? xm_gone(&x, uid, g, XM_MAX_GONE) : xm_bg_gone(&x, ext, g, XM_MAX_GONE);
            size_t want = 0;
            for (size_t j = 0; j < nps; ++j)
                if (ps[j].open && (op == 2 ? ps[j].uid == uid : ps[j].ext == ext)) { ps[j].open = 0; ++want; }
            for (size_t j = 0; j < nsh; ++j) {
                if (!sh[j].open) continue;
                int asked = op == 2 ? sh[j].from == uid : (sh[j].from == 0 && sh[j].ext == ext);
                int owes = op == 2 ? sh[j].to == uid : (sh[j].to == 0 && sh[j].ext == ext);
                if (owes && !asked) ++want;
                if (asked || owes) sh[j].open = 0;
            }
            assert(c == want);
            for (size_t j = 0; j < c; ++j) {
                xm_delivery nd;
                assert(xm_notice(&g[j], &nd) == 1);
                xm_delivery_free(&nd);
            }
        } else {   /* raw bytes must never crash the parser */
            xm_parsed p;
            (void)xm_parse((const char *)d + i, n - i, &p);
        }
        xm_delivery_free(&dl);
        assert(xm_live(&x) == live());
        assert(xm_ports_live(&x) == plive());
    }
    return 0;
}
