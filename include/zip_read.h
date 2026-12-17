#ifndef FREEDOM_ZIP_READ_H
#define FREEDOM_ZIP_READ_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * zip_read -- a bounded, in-memory ZIP reader for WebExtension packages (.xpi / .crx / .zip).
 * Pure: no file system; it never writes an entry anywhere, so there is no path to escape.
 * Stored (0) and deflate (8) entries only; ZIP64, encryption and multi-disk archives are
 * refused. Every extraction checks the declared sizes and the CRC-32. Hostile input. See
 * spec/webext.md section 8.
 */

#define ZR_MAX_ARCHIVE ((size_t)(64u * 1024u * 1024u))
#define ZR_MAX_ENTRIES 4096u
#define ZR_MAX_NAME    255u

typedef struct zr_archive zr_archive;

/* Parses the central directory of the ZIP in data (borrowed: it must outlive the archive).
 * NULL when it is not a well-formed ZIP within the bounds, or on OOM. */
zr_archive *zr_open(const uint8_t *data, size_t len);

/* The ZIP inside a Chrome package: skips a "Cr24" v2 or v3 header and returns the payload
 * (pointing into data) with its length, or NULL when the header is malformed. Data that does
 * not start with "Cr24" is returned as is. */
const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len);

size_t zr_count(const zr_archive *a);

/* i-th entry name (NUL-terminated), NULL past the end. */
const char *zr_name(const zr_archive *a, size_t i);

/* Index of the entry named exactly name, or -1. */
long zr_find(const zr_archive *a, const char *name);

/* Extracts entry i (malloc'd, NUL-terminated; *len its size) when its uncompressed size is at
 * most cap and everything checks out (method, sizes, CRC-32, local header). NULL otherwise. */
uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len);

/* Idempotent on NULL. */
void zr_free(zr_archive *a);

#endif /* FREEDOM_ZIP_READ_H */
