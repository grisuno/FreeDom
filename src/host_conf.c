#define _DEFAULT_SOURCE
#include "host_conf.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HCF_USER_SUBDIR "/.config/freedom"
#define HCF_BIN_DIR     "bin"
#define HCF_DATA_SUBDIR "share/freedom"
#define HCF_REPO_SUBDIR "config"
#define HCF_SELF_EXE    "/proc/self/exe"

static void add_dir(hcf_dirs *out, const char *path) {
    if (path == NULL || path[0] == '\0' || out->n >= HCF_MAX_DIRS) return;
    size_t len = strlen(path);
    if (len >= HCF_PATH_MAX) return;
    for (size_t i = 0; i < out->n; ++i)
        if (strcmp(out->path[i], path) == 0) return;
    memcpy(out->path[out->n], path, len + 1);
    ++out->n;
}

int hcf_shipped_dir(const char *exe, char *out, size_t cap) {
    if (exe == NULL || out == NULL || exe[0] != '/') return -1;
    const char *name = strrchr(exe, '/');
    const char *dir = name;
    while (dir > exe && dir[-1] != '/') --dir;
    if (dir == exe || dir == name) return -1;   /* "/freedom" has no parent of its directory */
    size_t dir_len = (size_t)(name - dir);
    int installed = dir_len == sizeof HCF_BIN_DIR - 1 && memcmp(dir, HCF_BIN_DIR, dir_len) == 0;
    const char *sub = installed ? HCF_DATA_SUBDIR : HCF_REPO_SUBDIR;
    size_t root_len = (size_t)(dir - exe), sub_len = strlen(sub);
    if (root_len >= cap || sub_len >= cap - root_len) return -1;
    memcpy(out, exe, root_len);
    memcpy(out + root_len, sub, sub_len + 1);
    return 0;
}

void hcf_search_dirs(const char *env, const char *home, const char *exe, hcf_dirs *out) {
    if (out == NULL) return;
    out->n = 0;
    add_dir(out, env);
    if (home != NULL && home[0] != '\0') {
        char user[HCF_PATH_MAX];
        int n = snprintf(user, sizeof user, "%s" HCF_USER_SUBDIR, home);
        if (n > 0 && (size_t)n < sizeof user) add_dir(out, user);
    }
    char shipped[HCF_PATH_MAX];
    if (hcf_shipped_dir(exe, shipped, sizeof shipped) == 0) add_dir(out, shipped);
}

void hcf_search_dirs_from_env(hcf_dirs *out) {
    char exe[HCF_PATH_MAX];
    ssize_t n = readlink(HCF_SELF_EXE, exe, sizeof exe - 1);
    int known = n > 0 && (size_t)n < sizeof exe - 1;   /* a full buffer may be a cut path */
    if (known) exe[n] = '\0';
    hcf_search_dirs(getenv("FREEDOM_HOSTS_DIR"), getenv("HOME"), known ? exe : NULL, out);
}

/* Reads dir/name whole, or NULL when it is absent, unreadable or over the cap. */
static char *read_conf(const char *dir, const char *name) {
    char path[HCF_PATH_MAX * 2];
    int n = snprintf(path, sizeof path, "%s/%s", dir, name);
    if (n <= 0 || (size_t)n >= sizeof path) return NULL;
    FILE *f = fopen(path, "rb");
    if (f == NULL) return NULL;
    char *buf = NULL;
    if (fseek(f, 0, SEEK_END) == 0) {
        long sz = ftell(f);
        if (sz >= 0 && (unsigned long)sz <= HCF_MAX_FILE_BYTES && fseek(f, 0, SEEK_SET) == 0) {
            buf = (char *)malloc((size_t)sz + 1);
            if (buf != NULL) {
                size_t got = fread(buf, 1, (size_t)sz, f);
                buf[got] = '\0';
            }
        }
    }
    fclose(f);
    return buf;
}

static void load_into(hb_set *s, const char *dir, const char *name, hb_list list) {
    char *txt = read_conf(dir, name);
    if (txt == NULL) return;
    hb_load(s, txt, list);   /* HB_ERR_OOM only drops extra entries; not fatal */
    free(txt);
}

hb_set *hcf_load_filter(const hcf_dirs *dirs) {
    if (dirs == NULL) return NULL;
    hb_set *s = hb_new();
    if (s == NULL) return NULL;
    for (size_t i = 0; i < dirs->n; ++i) {
        load_into(s, dirs->path[i], "block.conf", HB_LIST_BLOCK);
        load_into(s, dirs->path[i], "allow.conf", HB_LIST_ALLOW);
    }
    return s;
}

hb_set *hcf_load_allowlist(const hcf_dirs *dirs, const char *fname) {
    if (dirs == NULL || fname == NULL) return NULL;
    hb_set *s = hb_new();
    if (s == NULL) return NULL;
    for (size_t i = 0; i < dirs->n; ++i) load_into(s, dirs->path[i], fname, HB_LIST_ALLOW);
    return s;
}
