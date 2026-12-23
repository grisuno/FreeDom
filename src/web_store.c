/*
 * web_store -- see include/web_store.h and spec/web_store.md.
 *
 * CRX3: "Cr24", version 3, header length, then a protobuf CrxFileHeader { repeated
 * AsymmetricKeyProof sha256_with_rsa = 2, sha256_with_ecdsa = 3; bytes signed_header_data = 10000 },
 * then the zip. AsymmetricKeyProof { bytes public_key = 1, signature = 2 }; SignedData { bytes
 * crx_id = 1 }.
 */
#include "web_store.h"

#include <stdio.h>
#include <string.h>

#include <openssl/evp.h>
#include <openssl/x509.h>

#define CRX_HEAD      12u
#define CRX_ID_BYTES  16u
#define PB_RSA        2u
#define PB_ECDSA      3u
#define PB_SIGNED     10000u

typedef struct span { const uint8_t *p; size_t n; } span;

typedef struct crx3 {
    span signed_data;
    span id;                                 /* CRX_ID_BYTES */
    span zip;
    span key[CWS_MAX_PROOFS], sig[CWS_MAX_PROOFS];
    size_t n;
} crx3;

static int id_ok(const char *s, size_t n) {
    if (n != CWS_ID_LEN) return 0;
    for (size_t i = 0; i < n; ++i)
        if (s[i] < 'a' || s[i] > 'p') return 0;
    return 1;
}

int cws_item_id(const char *url, char out[CWS_ID_LEN + 1]) {
    static const char *const pages[] = { "https://chromewebstore.google.com/detail/",
                                         "https://chrome.google.com/webstore/detail/" };
    if (out == NULL) return 0;
    out[0] = '\0';
    for (size_t i = 0; url != NULL && i < sizeof pages / sizeof pages[0]; ++i) {
        size_t pl = strlen(pages[i]);
        if (strncmp(url, pages[i], pl) != 0) continue;
        const char *seg = url + pl;
        for (int k = 0; k < 2; ++k) {        /* /detail/<id> or /detail/<slug>/<id> */
            size_t n = strcspn(seg, "/?#");
            if (id_ok(seg, n)) {
                memcpy(out, seg, n);
                out[n] = '\0';
                return 1;
            }
            if (seg[n] != '/') break;
            seg += n + 1;
        }
    }
    return 0;
}

int cws_crx_url(const char *id, char *out, size_t cap) {
    if (out == NULL || cap == 0) return -1;
    out[0] = '\0';
    if (id == NULL || !id_ok(id, strlen(id))) return -1;
    int n = snprintf(out, cap, "https://clients2.google.com/service/update2/crx?response=redirect"
                     "&prodversion=9999.0.0.0&acceptformat=crx3&x=id%%3D%s%%26installsource%%3Dondemand%%26uc", id);
    if (n < 0 || (size_t)n >= cap) { out[0] = '\0'; return -1; }
    return 0;
}

static int varint(span *s, uint64_t *v) {
    *v = 0;
    for (unsigned shift = 0; s->n > 0 && shift < 64; shift += 7) {
        uint8_t b = *s->p++;
        s->n--;
        *v |= (uint64_t)(b & 0x7fu) << shift;
        if ((b & 0x80u) == 0) return 1;
    }
    return 0;
}

/* The next field of a protobuf message. 1 with *body for a length-delimited one ({NULL, 0} for a
 * skipped scalar), 0 at the end, -1 when malformed. */
static int field(span *s, uint64_t *no, span *body) {
    uint64_t tag, v;
    *body = (span){ NULL, 0 };
    if (s->n == 0) return 0;
    if (!varint(s, &tag)) return -1;
    *no = tag >> 3;
    size_t skip;
    switch (tag & 7u) {
        case 0: return varint(s, &v) ? 1 : -1;
        case 1: skip = 8; break;
        case 5: skip = 4; break;
        case 2:
            if (!varint(s, &v) || v > s->n) return -1;
            *body = (span){ s->p, (size_t)v };
            skip = (size_t)v;
            break;
        default: return -1;
    }
    if (skip > s->n) return -1;
    s->p += skip;
    s->n -= skip;
    return 1;
}

static int parse(const uint8_t *d, size_t len, crx3 *c) {
    memset(c, 0, sizeof *c);
    if (d == NULL || len < CRX_HEAD || memcmp(d, "Cr24\3\0\0\0", 8) != 0) return 0;
    size_t hl = (size_t)d[8] | ((size_t)d[9] << 8) | ((size_t)d[10] << 16) | ((size_t)d[11] << 24);
    if (hl > len - CRX_HEAD) return 0;
    c->zip = (span){ d + CRX_HEAD + hl, len - CRX_HEAD - hl };
    span h = { d + CRX_HEAD, hl }, b;
    uint64_t no = 0;
    int r;
    while ((r = field(&h, &no, &b)) == 1) {
        if (no == PB_SIGNED) c->signed_data = b;
        if ((no != PB_RSA && no != PB_ECDSA) || c->n >= CWS_MAX_PROOFS) continue;
        span in = b, v;
        int q;
        while ((q = field(&in, &no, &v)) == 1) {
            if (no == 1) c->key[c->n] = v;
            if (no == 2) c->sig[c->n] = v;
        }
        if (q < 0) return 0;
        if (c->key[c->n].n > 0 && c->sig[c->n].n > 0) c->n++;
    }
    if (r < 0) return 0;
    span sd = c->signed_data;
    while ((r = field(&sd, &no, &b)) == 1)
        if (no == 1) c->id = b;
    return r == 0 && c->id.n == CRX_ID_BYTES;
}

static void id_text(const uint8_t *b, char out[CWS_ID_LEN + 1]) {
    for (size_t i = 0; i < CRX_ID_BYTES; ++i) {
        out[2 * i] = (char)('a' + (b[i] >> 4));
        out[2 * i + 1] = (char)('a' + (b[i] & 15u));
    }
    out[CWS_ID_LEN] = '\0';
}

int cws_crx_id(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]) {
    crx3 c;
    if (out == NULL) return 0;
    out[0] = '\0';
    if (!parse(data, len, &c)) return 0;
    id_text(c.id.p, out);
    return 1;
}

static int signs(const crx3 *c, size_t i) {
    static const uint8_t head[16] = "CRX3 SignedData";   /* its NUL is part of the message */
    unsigned char dg[EVP_MAX_MD_SIZE];
    unsigned int dl = 0;
    if (EVP_Digest(c->key[i].p, c->key[i].n, dg, &dl, EVP_sha256(), NULL) != 1 || dl < CRX_ID_BYTES
        || memcmp(dg, c->id.p, CRX_ID_BYTES) != 0) return 0;
    const unsigned char *kp = c->key[i].p;
    EVP_PKEY *k = d2i_PUBKEY(NULL, &kp, (long)c->key[i].n);
    EVP_MD_CTX *m = EVP_MD_CTX_new();
    uint32_t n = (uint32_t)c->signed_data.n;
    const uint8_t le[4] = { (uint8_t)n, (uint8_t)(n >> 8), (uint8_t)(n >> 16), (uint8_t)(n >> 24) };
    int ok = k != NULL && m != NULL
          && (EVP_PKEY_is_a(k, "RSA") || EVP_PKEY_is_a(k, "EC"))
          && EVP_DigestVerifyInit(m, NULL, EVP_sha256(), NULL, k) == 1
          && EVP_DigestVerifyUpdate(m, head, sizeof head) == 1
          && EVP_DigestVerifyUpdate(m, le, sizeof le) == 1
          && EVP_DigestVerifyUpdate(m, c->signed_data.p, c->signed_data.n) == 1
          && EVP_DigestVerifyUpdate(m, c->zip.p, c->zip.n) == 1
          && EVP_DigestVerifyFinal(m, c->sig[i].p, c->sig[i].n) == 1;
    EVP_MD_CTX_free(m);
    EVP_PKEY_free(k);
    return ok;
}

cws_status cws_crx_verify(const uint8_t *data, size_t len, char out[CWS_ID_LEN + 1]) {
    crx3 c;
    if (out == NULL) return CWS_ERR_FORMAT;
    out[0] = '\0';
    if (!parse(data, len, &c)) return CWS_ERR_FORMAT;
    for (size_t i = 0; i < c.n; ++i)
        if (signs(&c, i)) {
            id_text(c.id.p, out);
            return CWS_OK;
        }
    return CWS_ERR_SIGNATURE;
}
