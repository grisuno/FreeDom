#ifndef FREEDOM_EXT_PERSIST_H
#define FREEDOM_EXT_PERSIST_H

#include <stddef.h>
#include <stdint.h>

#include "local_store.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * ext_persist -- the sealed file of one extension's storage.local/sync (spec/ext_background.md 4b,
 * tanda 134). <profile>/extdata/<hex HMAC-SHA256(key, "freedom-extdata\0" || id)>.bin, written with
 * ds_write (AEAD under the profile key, atomic, 0600). Neither the bytes nor the file name say which
 * extension it is. The bytes are opaque here (xa_storage_dump/xa_storage_restore own the format).
 */

#define XP_DIR        "extdata"
#define XP_NAME_LEN   64u                       /* hex of a SHA-256 MAC */
#define XP_MAX_BYTES  ((size_t)160u << 20)      /* two 64 MiB areas plus framing */

typedef enum xp_status {
    XP_OK = 0,
    XP_ABSENT,     /* no file yet: first run */
    XP_ERR_AUTH,   /* wrong key or tampered: do not write over it */
    XP_ERR_IO,
    XP_ERR_ARG
} xp_status;

/* The file name (without ".bin") of ext_id under key into out. 0, or -1. */
int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]);

/* Reads and opens the file of ext_id; *out (release with xp_free) and *len on XP_OK. */
xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
                  uint8_t **out, size_t *len);

/* Seals data and writes it atomically (creating <profile_dir>/extdata 0700 when needed). */
xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
                  const uint8_t *data, size_t len);

void xp_free(uint8_t *buf, size_t len);

#endif /* FREEDOM_EXT_PERSIST_H */
