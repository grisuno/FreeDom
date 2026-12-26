#ifndef FREEDOM_SRI_H
#define FREEDOM_SRI_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * sri -- Subresource Integrity (spec/sri.md): whether bytes are the ones an integrity attribute names.
 * Pure; hostile input; no allocation.
 */

#include <stddef.h>

/* What the console says before the address of a refused resource. */
#define SRI_REFUSED "None of the hashes in the integrity attribute match the content of the subresource at "

/* tok[0..n) is "sha256-<base64>" (sha384, sha512; no quotes, no options). 1 when data hashes to it. */
int sri_hash_ok(const char *tok, size_t n, const void *data, size_t len);

/* An integrity attribute. 1 when data may be used: no known metadata, or a match of the strongest algorithm named. */
int sri_ok(const char *integrity, const void *data, size_t len);

#endif /* FREEDOM_SRI_H */
