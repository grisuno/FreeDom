/* The connection says what the User-Agent says (spec/wire_identity.md). Pure. */
#include "wire_identity.h"

#include <string.h>

const uint8_t wid_dc_body[WID_DC_LEN] = { 0x00, 0x08, 0x04, 0x03, 0x05, 0x03, 0x06, 0x03, 0x02, 0x03 };

size_t wid_h2_settings(wid_h2_setting *out, size_t cap) {
    static const wid_h2_setting ff[WID_H2_SETTINGS] = {
        { 1, 65536u },   /* HEADER_TABLE_SIZE */
        { 2, 0u },       /* ENABLE_PUSH */
        { 4, 131072u },  /* INITIAL_WINDOW_SIZE */
        { 5, 16384u },   /* MAX_FRAME_SIZE */
    };
    if (out == NULL || cap < WID_H2_SETTINGS) return 0;
    memcpy(out, ff, sizeof ff);
    return WID_H2_SETTINGS;
}

int wid_h2_rank(const uint8_t *name, size_t len) {
    static const char *const names[WID_RANK_COUNT] = {
        [WID_RANK_METHOD] = ":method", [WID_RANK_PATH] = ":path",
        [WID_RANK_AUTHORITY] = ":authority", [WID_RANK_SCHEME] = ":scheme",
        [WID_RANK_UA] = "user-agent", [WID_RANK_ACCEPT] = "accept",
        [WID_RANK_ACCEPT_LANGUAGE] = "accept-language", [WID_RANK_ACCEPT_ENCODING] = "accept-encoding",
        [WID_RANK_CONTENT_TYPE] = "content-type", [WID_RANK_CONTENT_LENGTH] = "content-length",
        [WID_RANK_ORIGIN] = "origin", [WID_RANK_REFERER] = "referer", [WID_RANK_COOKIE] = "cookie",
        [WID_RANK_UIR] = "upgrade-insecure-requests", [WID_RANK_SF_DEST] = "sec-fetch-dest",
        [WID_RANK_SF_MODE] = "sec-fetch-mode", [WID_RANK_SF_SITE] = "sec-fetch-site",
        [WID_RANK_SF_USER] = "sec-fetch-user", [WID_RANK_PRIORITY] = "priority", [WID_RANK_TE] = "te",
    };
    if (name == NULL) return WID_RANK_OTHER;
    for (int r = 0; r < WID_RANK_COUNT; ++r) {
        const char *k = names[r];
        if (k != NULL && strlen(k) == len && memcmp(k, name, len) == 0) return r;
    }
    return WID_RANK_OTHER;
}

size_t wid_h2_order(const wid_h2_hdr *in, size_t n, wid_h2_hdr *out, size_t cap) {
    if (out == NULL || n > WID_H2_MAX_HDRS || cap < n + 1) return 0;
    if (in == NULL && n > 0) return 0;
    /* One pass per rank keeps the order stable; n is bounded, the ranks are few. */
    size_t k = 0;
    for (int r = 0; r < WID_RANK_TE; ++r)
        for (size_t i = 0; i < n; ++i)
            if (wid_h2_rank(in[i].name, in[i].namelen) == r) out[k++] = in[i];
    static const uint8_t te[] = "te", trailers[] = "trailers";
    out[k].name = te;
    out[k].namelen = sizeof te - 1;
    out[k].value = trailers;
    out[k].valuelen = sizeof trailers - 1;
    out[k].flags = 0;
    return k + 1;
}

int wid_rsl_parse(const uint8_t *in, size_t len, unsigned *fragment) {
    if (in == NULL || fragment == NULL || len != 2) return 0;
    unsigned v = ((unsigned)in[0] << 8) | in[1];
    if (v < WID_RSL_MIN || v > WID_RSL_VALUE) return 0;
    *fragment = v - 1u;   /* TLS 1.3: the limit counts the inner content-type byte */
    return 1;
}

size_t wid_ech_grease(const uint8_t *rnd, size_t rnd_len, uint8_t *out, size_t cap) {
    if (rnd == NULL || out == NULL || rnd_len < WID_ECH_RANDOM || cap < WID_ECH_LEN) return 0;
    size_t p = 0;
    out[p++] = 0x00;                                  /* ECHClientHello type: outer */
    out[p++] = 0x00; out[p++] = 0x01;                 /* KDF: HKDF-SHA256 */
    out[p++] = 0x00; out[p++] = 0x01;                 /* AEAD: AES-128-GCM */
    out[p++] = rnd[0];                                /* config_id */
    out[p++] = 0x00; out[p++] = (uint8_t)WID_ECH_ENC;
    memcpy(out + p, rnd + 1, WID_ECH_ENC);
    p += WID_ECH_ENC;
    out[p++] = (uint8_t)(WID_ECH_PAYLOAD >> 8);
    out[p++] = (uint8_t)(WID_ECH_PAYLOAD & 0xffu);
    memcpy(out + p, rnd + 1 + WID_ECH_ENC, WID_ECH_PAYLOAD);
    return p + WID_ECH_PAYLOAD;
}
