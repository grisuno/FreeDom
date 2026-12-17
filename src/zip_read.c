#include "zip_read.h"

#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "webext.h"

#define ZR_EOCD_SIG  0x06054b50u
#define ZR_CEN_SIG   0x02014b50u
#define ZR_LOC_SIG   0x04034b50u
#define ZR_EOCD_LEN  22u
#define ZR_CEN_LEN   46u
#define ZR_LOC_LEN   30u
#define ZR_MAX_COMMENT 65535u
#define ZR_FLAG_ENCRYPTED 0x0001u

typedef struct zr_entry {
    char     name[ZR_MAX_NAME + 1];
    uint16_t method, flags;
    uint32_t crc, csize, usize, local;
} zr_entry;

struct zr_archive {
    const uint8_t *d;
    size_t         n;
    zr_entry      *e;
    size_t         count;
};

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len) {
    if (zip_len) *zip_len = 0;
    if (data == NULL) return NULL;
    if (len < 4 || memcmp(data, "Cr24", 4) != 0) {
        if (zip_len) *zip_len = len;
        return data;
    }
    if (len < 12) return NULL;
    uint32_t ver = rd32(data + 4);
    size_t skip;
    if (ver == 3) {
        uint32_t hs = rd32(data + 8);
        if (hs > len - 12) return NULL;
        skip = 12u + hs;
    } else if (ver == 2) {
        if (len < 16) return NULL;
        uint64_t ks = rd32(data + 8), ss = rd32(data + 12);
        if (ks + ss > (uint64_t)(len - 16)) return NULL;
        skip = 16u + (size_t)(ks + ss);
    } else {
        return NULL;
    }
    if (zip_len) *zip_len = len - skip;
    return data + skip;
}

/* The end-of-central-directory record: the last signature whose comment reaches the end. */
static long find_eocd(const uint8_t *d, size_t n) {
    if (n < ZR_EOCD_LEN) return -1;
    size_t lo = (n - ZR_EOCD_LEN > ZR_MAX_COMMENT) ? n - ZR_EOCD_LEN - ZR_MAX_COMMENT : 0;
    for (size_t i = n - ZR_EOCD_LEN + 1; i-- > lo;) {
        if (rd32(d + i) == ZR_EOCD_SIG && (size_t)rd16(d + i + 20) == n - i - ZR_EOCD_LEN) return (long)i;
    }
    return -1;
}

zr_archive *zr_open(const uint8_t *data, size_t len) {
    if (data == NULL || len > ZR_MAX_ARCHIVE) return NULL;
    long eo = find_eocd(data, len);
    if (eo < 0) return NULL;
    const uint8_t *e = data + eo;
    uint16_t disk = rd16(e + 4), cdisk = rd16(e + 6), here = rd16(e + 8), total = rd16(e + 10);
    uint32_t cdsize = rd32(e + 12), cdoff = rd32(e + 16);
    if (disk != 0 || cdisk != 0 || here != total || total == 0xFFFFu
        || cdsize == 0xFFFFFFFFu || cdoff == 0xFFFFFFFFu) return NULL;       /* multi-disk / ZIP64 */
    if (total > ZR_MAX_ENTRIES || (uint64_t)cdoff + cdsize > (uint64_t)eo) return NULL;
    zr_archive *a = (zr_archive *)calloc(1, sizeof *a);
    if (a == NULL) return NULL;
    a->d = data;
    a->n = len;
    a->e = (zr_entry *)calloc(total ? total : 1, sizeof *a->e);
    if (a->e == NULL) { free(a); return NULL; }
    size_t p = cdoff, end = (size_t)cdoff + cdsize;
    for (unsigned i = 0; i < total; ++i) {
        if (end - p < ZR_CEN_LEN || rd32(data + p) != ZR_CEN_SIG) { zr_free(a); return NULL; }
        const uint8_t *c = data + p;
        size_t nl = rd16(c + 28), xl = rd16(c + 30), kl = rd16(c + 32);
        if (end - p - ZR_CEN_LEN < nl + xl + kl) { zr_free(a); return NULL; }
        zr_entry *z = &a->e[a->count];
        z->flags = rd16(c + 8);
        z->method = rd16(c + 10);
        z->crc = rd32(c + 16);
        z->csize = rd32(c + 20);
        z->usize = rd32(c + 24);
        z->local = rd32(c + 42);
        const char *name = (const char *)c + ZR_CEN_LEN;
        p += ZR_CEN_LEN + nl + xl + kl;
        if (nl == 0 || nl > ZR_MAX_NAME || memchr(name, '\0', nl) != NULL) continue;
        memcpy(z->name, name, nl);
        z->name[nl] = '\0';
        if (z->name[nl - 1] == '/' || !wx_path_ok(z->name)) continue;     /* directory or unsafe */
        if (z->csize == 0xFFFFFFFFu || z->usize == 0xFFFFFFFFu || z->local == 0xFFFFFFFFu) continue;
        a->count++;
    }
    return a;
}

size_t zr_count(const zr_archive *a) { return a ? a->count : 0; }

const char *zr_name(const zr_archive *a, size_t i) { return (a && i < a->count) ? a->e[i].name : NULL; }

long zr_find(const zr_archive *a, const char *name) {
    if (a == NULL || name == NULL) return -1;
    for (size_t i = 0; i < a->count; ++i) if (strcmp(a->e[i].name, name) == 0) return (long)i;
    return -1;
}

uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len) {
    if (len) *len = 0;
    if (a == NULL || i >= a->count) return NULL;
    const zr_entry *z = &a->e[i];
    if ((z->flags & ZR_FLAG_ENCRYPTED) || (z->method != 0 && z->method != 8) || z->usize > cap) return NULL;
    if ((size_t)z->local > a->n || a->n - z->local < ZR_LOC_LEN) return NULL;
    const uint8_t *l = a->d + z->local;
    if (rd32(l) != ZR_LOC_SIG || rd16(l + 8) != z->method) return NULL;
    size_t off = (size_t)z->local + ZR_LOC_LEN + rd16(l + 26) + rd16(l + 28);
    if (off > a->n || a->n - off < z->csize) return NULL;
    const uint8_t *src = a->d + off;
    uint8_t *out = (uint8_t *)malloc((size_t)z->usize + 1);
    if (out == NULL) return NULL;
    if (z->method == 0) {
        if (z->csize != z->usize) { free(out); return NULL; }
        memcpy(out, src, z->usize);
    } else {
        z_stream s;
        memset(&s, 0, sizeof s);
        if (inflateInit2(&s, -MAX_WBITS) != Z_OK) { free(out); return NULL; }
        s.next_in = (Bytef *)(uintptr_t)src;
        s.avail_in = z->csize;
        s.next_out = out;
        s.avail_out = z->usize;
        int r = inflate(&s, Z_FINISH);
        int ok = r == Z_STREAM_END && s.total_out == z->usize;
        inflateEnd(&s);
        if (!ok) { free(out); return NULL; }
    }
    if ((uint32_t)crc32(0L, out, z->usize) != z->crc) { free(out); return NULL; }
    out[z->usize] = '\0';
    if (len) *len = z->usize;
    return out;
}

void zr_free(zr_archive *a) {
    if (a == NULL) return;
    free(a->e);
    free(a);
}
