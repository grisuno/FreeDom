/* wire_identity (spec/wire_identity.md) over hostile header lists and extension bodies. Oracle:
 * wid_h2_order writes every non-"te" header exactly once, ranks never decrease, equal ranks keep
 * their order, and "te: trailers" closes the list; wid_rsl_parse accepts exactly the legal range. */
#include "wire_identity.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAXH 64u

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2) return 0;
    unsigned frag = 7;
    size_t rlen = (size < 4) ? size : 2;
    int ok = wid_rsl_parse(data, rlen, &frag);
    {
        unsigned v = ((unsigned)data[0] << 8) | data[1];
        int legal = rlen == 2 && v >= WID_RSL_MIN && v <= WID_RSL_VALUE;
        if (ok != legal || (ok && frag != v - 1) || (!ok && frag != 7)) abort();
    }
    /* headers: each entry is [len][name bytes], value = the rest of the slice */
    wid_h2_hdr in[MAXH], out[MAXH + 1];
    size_t n = 0, i = 0;
    while (i < size && n < MAXH) {
        size_t l = data[i++] % 24u;
        if (l > size - i) l = size - i;
        in[n].name = data + i;
        in[n].namelen = l;
        in[n].value = data;
        in[n].valuelen = 0;
        in[n].flags = 0;
        i += l;
        n++;
    }
    size_t cap = (size & 1) ? n + 1 : n;   /* half the time one short: must refuse */
    size_t w = wid_h2_order(in, n, out, cap);
    if (cap < n + 1) { if (w != 0) abort(); return 0; }
    size_t kept = 0;
    for (size_t k = 0; k < n; ++k) if (wid_h2_rank(in[k].name, in[k].namelen) < WID_RANK_TE) kept++;
    if (w != kept + 1) abort();
    if (out[w - 1].namelen != 2 || memcmp(out[w - 1].name, "te", 2) != 0
        || out[w - 1].valuelen != 8 || memcmp(out[w - 1].value, "trailers", 8) != 0) abort();
    int prev = -1;
    const uint8_t *prev_name = NULL;
    for (size_t k = 0; k + 1 < w; ++k) {
        int r = wid_h2_rank(out[k].name, out[k].namelen);
        if (r < prev || r >= WID_RANK_TE) abort();
        if (r == prev && out[k].name < prev_name) abort();   /* stable: input order = address order */
        prev = r;
        prev_name = out[k].name;
    }
    uint8_t rnd[WID_ECH_RANDOM], ech[WID_ECH_LEN];
    for (size_t k = 0; k < sizeof rnd; ++k) rnd[k] = data[k % size];
    if (wid_ech_grease(rnd, sizeof rnd, ech, sizeof ech) != WID_ECH_LEN) abort();
    if (wid_ech_grease(rnd, sizeof rnd - 1, ech, sizeof ech) != 0) abort();
    return 0;
}
