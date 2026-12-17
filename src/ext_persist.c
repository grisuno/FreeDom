/*
 * ext_persist -- see include/ext_persist.h and spec/ext_background.md 4b.
 */
#include "ext_persist.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include <openssl/evp.h>
#include <openssl/hmac.h>

#include "disk_store.h"

int xp_file_name(const uint8_t key[LS_KEY_LEN], const char *ext_id, char out[XP_NAME_LEN + 1]) {
    if (key == NULL || ext_id == NULL || out == NULL) return -1;
    static const char label[] = "freedom-extdata";   /* with its NUL: the label never runs into the id */
    size_t il = strlen(ext_id);
    if (il > 4096) return -1;
    unsigned char msg[sizeof label + 4096];
    memcpy(msg, label, sizeof label);
    memcpy(msg + sizeof label, ext_id, il);
    unsigned char mac[32];
    unsigned int ml = 0;
    if (HMAC(EVP_sha256(), key, LS_KEY_LEN, msg, sizeof label + il, mac, &ml) == NULL || ml != 32) return -1;
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < 32; ++i) { out[2 * i] = hex[mac[i] >> 4]; out[2 * i + 1] = hex[mac[i] & 15]; }
    out[XP_NAME_LEN] = '\0';
    return 0;
}

static int path_of(const char *dir, const uint8_t key[LS_KEY_LEN], const char *id, char *p, size_t cap, int mk) {
    char name[XP_NAME_LEN + 1];
    if (dir == NULL || dir[0] == '\0' || xp_file_name(key, id, name) != 0) return -1;
    int r = snprintf(p, cap, "%s/" XP_DIR, dir);
    if (r < 0 || (size_t)r >= cap) return -1;
    if (mk && mkdir(p, 0700) != 0 && errno != EEXIST) return -1;
    r = snprintf(p, cap, "%s/" XP_DIR "/%s.bin", dir, name);
    return (r < 0 || (size_t)r >= cap) ? -1 : 0;
}

xp_status xp_load(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
                  uint8_t **out, size_t *len) {
    if (out != NULL) *out = NULL;
    if (len != NULL) *len = 0;
    char p[4200];
    if (out == NULL || len == NULL || path_of(profile_dir, key, ext_id, p, sizeof p, 0) != 0) return XP_ERR_ARG;
    struct stat st;
    if (stat(p, &st) != 0) return errno == ENOENT ? XP_ABSENT : XP_ERR_IO;
    if (!S_ISREG(st.st_mode) || (size_t)st.st_size > XP_MAX_BYTES + 256u) return XP_ERR_IO;
    ds_status s = ds_read(p, key, out, len);
    if (s == DS_OK) return XP_OK;
    *out = NULL;
    *len = 0;
    return (s == DS_ERR_AUTH || s == DS_ERR_FORMAT) ? XP_ERR_AUTH : XP_ERR_IO;
}

xp_status xp_save(const char *profile_dir, const uint8_t key[LS_KEY_LEN], const char *ext_id,
                  const uint8_t *data, size_t len) {
    char p[4200];
    if (data == NULL || len > XP_MAX_BYTES || path_of(profile_dir, key, ext_id, p, sizeof p, 1) != 0) return XP_ERR_ARG;
    return ds_write(p, key, LS_AEAD_AES256_GCM, data, len) == DS_OK ? XP_OK : XP_ERR_IO;
}

void xp_free(uint8_t *buf, size_t len) { ds_free(buf, len); }
