/*
 * profile — implementation: encrypted persistence orchestrator (Hito 10).
 *
 * Wires the pure prefs model to disk through disk_store/local_store. A
 * per-device keyfile (16B salt + 32B secret from the OS RNG, 0600, written
 * atomically) feeds Argon2id once per launch; prefs.bin is an AEAD-sealed
 * container. Fail closed, never clobber: a corrupt keyfile or a blob that
 * does not authenticate is an error, not a rewrite. See spec/profile.md.
 */

#define _POSIX_C_SOURCE 200809L

#include "profile.h"
#include "disk_store.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#define PROFILE_KEYFILE_LEN (LS_SALT_LEN + LS_KEY_LEN)  /* 16 + 32 */

static int join_path(const profile_ctx *ctx, const char *name,
                     char *out, size_t cap) {
    int n = snprintf(out, cap, "%s/%s", ctx->dir, name);
    return (n > 0 && (size_t)n < cap) ? 0 : -1;
}

/* A keyfile is the salt and secret as they are, or sealed under the master password. */
#define PROFILE_SEALED_LEN (LS_OVERHEAD + PROFILE_KEYFILE_LEN)

typedef struct keyfile { uint8_t b[PROFILE_SEALED_LEN]; size_t n; } keyfile;   /* n 0: there is none */

static profile_status key_path(const char *dir, char *out, size_t cap) {
    struct stat st;
    size_t n = strlen(dir);
    if (n == 0 || n >= sizeof ((profile_ctx *)0)->dir - 32) return PROFILE_ERR_DIR;
    if (stat(dir, &st) != 0 || !S_ISDIR(st.st_mode)) return PROFILE_ERR_DIR;
    int r = snprintf(out, cap, "%s/%s", dir, PROFILE_KEY_FILE);
    return r > 0 && (size_t)r < cap ? PROFILE_OK : PROFILE_ERR_DIR;
}

static profile_status keyfile_read(const char *path, keyfile *k) {
    struct stat st;
    k->n = 0;
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return errno == ENOENT ? PROFILE_OK : PROFILE_ERR_IO;
    profile_status ps = PROFILE_ERR_KEY;                 /* fail closed, never clobber */
    if (fstat(fd, &st) == 0 && (st.st_size == PROFILE_KEYFILE_LEN || st.st_size == PROFILE_SEALED_LEN)) {
        k->n = (size_t)st.st_size;
        ps = read(fd, k->b, k->n) == (ssize_t)k->n ? PROFILE_OK : PROFILE_ERR_IO;
    }
    close(fd);
    return ps;
}

/* Writes the keyfile atomically (tmp 0600 + fsync + rename) and blanks the one it replaces: that
 * may be the secret in the clear. Best effort there; the new file is already in place. */
static profile_status keyfile_write(const char *dir, const char *path, const uint8_t *b, size_t n) {
    char tmp[1088];
    int r = snprintf(tmp, sizeof tmp, "%s/.profile.key.XXXXXX", dir);
    if (r <= 0 || (size_t)r >= sizeof tmp) return PROFILE_ERR_DIR;
    int fd = mkstemp(tmp);
    if (fd < 0) return PROFILE_ERR_IO;
    int ok = fchmod(fd, 0600) == 0 && write(fd, b, n) == (ssize_t)n && fsync(fd) == 0;
    close(fd);
    int old = ok ? open(path, O_WRONLY | O_CLOEXEC | O_NOFOLLOW) : -1;
    if (!ok || rename(tmp, path) != 0) {
        unlink(tmp);
        if (old >= 0) close(old);
        return PROFILE_ERR_IO;
    }
    int d = open(dir, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    if (d >= 0) { (void)fsync(d); close(d); }
    if (old >= 0) {
        static const uint8_t zero[PROFILE_SEALED_LEN];
        struct stat st;
        if (fstat(old, &st) == 0 && st.st_nlink == 0 && write(old, zero, sizeof zero) > 0) (void)fsync(old);
        close(old);
    }
    return PROFILE_OK;
}

/* The salt and secret of a sealed keyfile. */
static profile_status keyfile_unseal(const keyfile *k, const char *pw, size_t n, uint8_t kf[PROFILE_KEYFILE_LEN]) {
    uint8_t *pt = NULL;
    size_t len = 0;
    ls_status ls = ls_open_passphrase((const uint8_t *)pw, n, k->b, k->n, &pt, &len);
    if (ls == LS_OK && len == PROFILE_KEYFILE_LEN) memcpy(kf, pt, PROFILE_KEYFILE_LEN);
    ls_free(pt, len);
    if (ls == LS_ERR_OOM) return PROFILE_ERR_OOM;
    if (ls == LS_ERR_AUTH) return PROFILE_ERR_AUTH;
    return ls == LS_OK && len == PROFILE_KEYFILE_LEN ? PROFILE_OK : PROFILE_ERR_KEY;
}

/* pw NULL: the caller has no password. */
static profile_status open_with(profile_ctx *ctx, const char *dir, const char *pw, size_t n) {
    char path[1088];
    keyfile k;
    uint8_t kf[PROFILE_KEYFILE_LEN];
    profile_status ps = key_path(dir, path, sizeof path);
    if (ps == PROFILE_OK) ps = keyfile_read(path, &k);
    if (ps != PROFILE_OK) return ps;
    if (k.n == 0) {
        if (RAND_bytes(kf, sizeof kf) != 1) return PROFILE_ERR_KEY;
        ps = keyfile_write(dir, path, kf, sizeof kf);
    } else if (k.n == PROFILE_KEYFILE_LEN) {
        memcpy(kf, k.b, sizeof kf);
    } else {
        ps = pw != NULL ? keyfile_unseal(&k, pw, n, kf) : PROFILE_ERR_LOCKED;
    }
    if (ps == PROFILE_OK && ls_derive_key(kf + LS_SALT_LEN, LS_KEY_LEN, kf, LS_SALT_LEN, ctx->key) != LS_OK)
        ps = PROFILE_ERR_KEY;
    OPENSSL_cleanse(kf, sizeof kf);
    OPENSSL_cleanse(&k, sizeof k);
    if (ps != PROFILE_OK) return ps;
    memcpy(ctx->dir, dir, strlen(dir) + 1);              /* key_path bounded it */
    ctx->ready = 1;
    return PROFILE_OK;
}

profile_status profile_open(profile_ctx *ctx, const char *dir) {
    if (ctx == NULL || dir == NULL) return PROFILE_ERR_NULL_ARG;
    memset(ctx, 0, sizeof *ctx);
    return open_with(ctx, dir, NULL, 0);
}

profile_status profile_unlock(profile_ctx *ctx, const char *dir, const char *pw, size_t n) {
    if (ctx == NULL || dir == NULL || pw == NULL) return PROFILE_ERR_NULL_ARG;
    memset(ctx, 0, sizeof *ctx);
    return open_with(ctx, dir, pw, n);
}

int profile_has_password(const char *dir) {
    char path[1088];
    keyfile k;
    if (dir == NULL || key_path(dir, path, sizeof path) != PROFILE_OK) return 0;
    profile_status ps = keyfile_read(path, &k);
    OPENSSL_cleanse(k.b, sizeof k.b);
    return ps != PROFILE_OK ? -1 : k.n == PROFILE_SEALED_LEN;
}

static int mark_of(const uint8_t key[LS_KEY_LEN], uint8_t out[32]) {
    unsigned int n = 0;
    return EVP_Digest(key, LS_KEY_LEN, out, &n, EVP_sha256(), NULL) == 1 && n == 32 ? 0 : -1;
}

int profile_suspend(profile_ctx *ctx) {
    if (ctx == NULL || !ctx->ready || profile_has_password(ctx->dir) != 1 || mark_of(ctx->key, ctx->mark) != 0) return -1;
    profile_close(ctx);
    return 0;
}

profile_status profile_resume(profile_ctx *ctx, const char *pw, size_t n) {
    if (ctx == NULL || pw == NULL || ctx->ready) return PROFILE_ERR_NULL_ARG;
    if (profile_has_password(ctx->dir) != 1) return PROFILE_ERR_KEY;     /* profile_unlock would make a new one */
    profile_ctx again;
    uint8_t mark[32];
    profile_status ps = profile_unlock(&again, ctx->dir, pw, n);
    if (ps != PROFILE_OK) return ps;
    if (mark_of(again.key, mark) != 0 || CRYPTO_memcmp(mark, ctx->mark, sizeof mark) != 0) ps = PROFILE_ERR_KEY;
    else memcpy(ctx->key, again.key, sizeof ctx->key);
    ctx->ready = ps == PROFILE_OK;
    profile_close(&again);
    return ps;
}

profile_status profile_set_password(const char *dir, const char *old, size_t nold, const char *pw, size_t n) {
    if (dir == NULL || (old == NULL && nold > 0) || (pw == NULL && n > 0)) return PROFILE_ERR_NULL_ARG;
    char path[1088];
    keyfile k;
    uint8_t kf[PROFILE_KEYFILE_LEN];
    profile_status ps = key_path(dir, path, sizeof path);
    if (ps == PROFILE_OK) ps = keyfile_read(path, &k);
    if (ps != PROFILE_OK) return ps;
    if (k.n == 0) return PROFILE_ERR_KEY;                /* no profile to protect yet */
    if (k.n == PROFILE_KEYFILE_LEN) memcpy(kf, k.b, sizeof kf);
    else ps = keyfile_unseal(&k, old != NULL ? old : "", nold, kf);
    if (ps == PROFILE_OK && n == 0) {
        ps = keyfile_write(dir, path, kf, sizeof kf);
    } else if (ps == PROFILE_OK && (n < PROFILE_PW_MIN || n > PROFILE_PW_MAX)) {
        ps = PROFILE_ERR_PASSWORD;
    } else if (ps == PROFILE_OK) {
        uint8_t *blob = NULL;
        size_t len = 0;
        ls_status ls = ls_seal_passphrase((const uint8_t *)pw, n, LS_AEAD_AES256_GCM, kf, sizeof kf, &blob, &len);
        ps = ls != LS_OK || len != PROFILE_SEALED_LEN ? PROFILE_ERR_KEY : keyfile_write(dir, path, blob, len);
        ls_free(blob, len);
    }
    OPENSSL_cleanse(kf, sizeof kf);
    OPENSSL_cleanse(&k, sizeof k);
    return ps;
}

static profile_status map_ds(ds_status ds) {
    switch (ds) {
    case DS_OK:            return PROFILE_OK;
    case DS_ERR_NULL_ARG:  return PROFILE_ERR_NULL_ARG;
    case DS_ERR_AUTH:      return PROFILE_ERR_AUTH;
    case DS_ERR_FORMAT:    return PROFILE_ERR_FORMAT;
    case DS_ERR_TOO_LARGE: return PROFILE_ERR_FORMAT;
    case DS_ERR_OOM:       return PROFILE_ERR_OOM;
    case DS_ERR_IO:
    case DS_ERR_CRYPTO:
    default:               return PROFILE_ERR_IO;
    }
}

profile_status profile_read(const profile_ctx *ctx, const char *name, uint8_t **out, size_t *len) {
    if (ctx == NULL || name == NULL || out == NULL || len == NULL || !ctx->ready) return PROFILE_ERR_NULL_ARG;
    *out = NULL;
    *len = 0;
    char path[1088];
    if (strchr(name, '/') != NULL || join_path(ctx, name, path, sizeof path) != 0) return PROFILE_ERR_DIR;
    struct stat st;
    if (stat(path, &st) != 0) return errno == ENOENT ? PROFILE_OK : PROFILE_ERR_IO;
    return map_ds(ds_read(path, ctx->key, out, len));
}

profile_status profile_write(const profile_ctx *ctx, const char *name, const void *data, size_t len) {
    if (ctx == NULL || name == NULL || data == NULL || !ctx->ready) return PROFILE_ERR_NULL_ARG;
    char path[1088];
    if (strchr(name, '/') != NULL || join_path(ctx, name, path, sizeof path) != 0) return PROFILE_ERR_DIR;
    return map_ds(ds_write(path, ctx->key, LS_AEAD_AES256_GCM, (const uint8_t *)data, len));
}

profile_status profile_load(const profile_ctx *ctx, prefs_state *out) {
    if (out == NULL) return PROFILE_ERR_NULL_ARG;
    uint8_t *pt = NULL;
    size_t pt_len = 0;
    profile_status st = profile_read(ctx, PROFILE_PREFS_FILE, &pt, &pt_len);
    if (st != PROFILE_OK || pt == NULL) return st;               /* first launch: defaults */
    prefs_status ps = prefs_parse((const char *)pt, pt_len, out);
    ds_free(pt, pt_len);
    if (ps == PREFS_ERR_OOM) return PROFILE_ERR_OOM;
    return ps == PREFS_OK ? PROFILE_OK : PROFILE_ERR_FORMAT;
}

profile_status profile_save(const profile_ctx *ctx, const prefs_state *p) {
    if (ctx == NULL || p == NULL || !ctx->ready) return PROFILE_ERR_NULL_ARG;
    char *text = NULL;
    size_t len = 0;
    prefs_status ps = prefs_format(p, &text, &len);
    if (ps != PREFS_OK) return ps == PREFS_ERR_OOM ? PROFILE_ERR_OOM : PROFILE_ERR_FORMAT;
    profile_status st = profile_write(ctx, PROFILE_PREFS_FILE, text, len);
    ls_free((uint8_t *)text, len);  /* secure wipe of the plaintext */
    return st;
}

void profile_close(profile_ctx *ctx) {
    if (ctx == NULL) return;
    OPENSSL_cleanse(ctx->key, sizeof ctx->key);
    ctx->ready = 0;
}
