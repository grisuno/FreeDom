/* site_lists -- see include/site_lists.h and spec/site_lists.md. */
#define _GNU_SOURCE
#include "site_lists.h"
#include "host_conf.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <openssl/crypto.h>

static const char MAGIC[4] = { 'F', 'S', 'L', '1' };
#define LEN_BYTES 4u

const char *slt_file_name(slt_which l) {
    static const char *const NAME[SLT_COUNT] = { "block.conf", "allow.conf", "js.conf" };
    return (int)l >= 0 && l < SLT_COUNT ? NAME[l] : NULL;
}

static void wipe_free(char *t) {
    if (t != NULL) OPENSSL_cleanse(t, strlen(t));
    free(t);
}

static void wipe_all(char *t[SLT_COUNT]) {
    for (int l = 0; l < SLT_COUNT; ++l) { wipe_free(t[l]); t[l] = NULL; }
}

/* --- the sealed form --- */

int slt_parse(const uint8_t *b, size_t n, char *out[SLT_COUNT]) {
    char *t[SLT_COUNT] = { NULL, NULL, NULL };
    if (b == NULL || out == NULL || n < sizeof MAGIC || memcmp(b, MAGIC, sizeof MAGIC) != 0) return -1;
    size_t at = sizeof MAGIC;
    for (int l = 0; l < SLT_COUNT; ++l) {
        size_t len = 0;
        if (n - at < LEN_BYTES) goto bad;
        for (unsigned i = 0; i < LEN_BYTES; ++i) len |= (size_t)b[at + i] << (8u * i);
        at += LEN_BYTES;
        if (len > HCF_MAX_FILE_BYTES || len > n - at || memchr(b + at, 0, len) != NULL) goto bad;
        t[l] = (char *)malloc(len + 1);
        if (t[l] == NULL) goto bad;
        memcpy(t[l], b + at, len);
        t[l][len] = '\0';
        at += len;
    }
    if (at != n) goto bad;
    memcpy(out, t, sizeof t);
    return 0;
bad:
    wipe_all(t);
    return -1;
}

int slt_format(char *const text[SLT_COUNT], uint8_t **out, size_t *n) {
    size_t len[SLT_COUNT], total = sizeof MAGIC;
    if (text == NULL || out == NULL || n == NULL) return -1;
    for (int l = 0; l < SLT_COUNT; ++l) {
        len[l] = text[l] != NULL ? strlen(text[l]) : 0;
        if (len[l] > HCF_MAX_FILE_BYTES) return -1;
        total += LEN_BYTES + len[l];
    }
    uint8_t *b = (uint8_t *)malloc(total), *p = b;
    if (b == NULL) return -1;
    memcpy(p, MAGIC, sizeof MAGIC);
    p += sizeof MAGIC;
    for (int l = 0; l < SLT_COUNT; ++l) {
        for (unsigned i = 0; i < LEN_BYTES; ++i) *p++ = (uint8_t)(len[l] >> (8u * i));
        if (len[l] > 0) memcpy(p, text[l], len[l]);
        p += len[l];
    }
    *out = b;
    *n = total;
    return 0;
}

/* --- the user's files --- */

static int file_path(const slt_store *s, slt_which l, char *out, size_t cap) {
    int n = s->dir[0] != '\0' ? snprintf(out, cap, "%s/%s", s->dir, slt_file_name(l)) : -1;
    return n > 0 && (size_t)n < cap ? 0 : -1;
}

/* The whole file, NUL-terminated; "" when there is none. NULL: unreadable, too big or OOM. */
static char *file_text(const char *path) {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) return errno == ENOENT ? strdup("") : NULL;
    struct stat st;
    char *t = NULL;
    if (fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size >= 0 && (uint64_t)st.st_size <= HCF_MAX_FILE_BYTES) {
        size_t n = (size_t)st.st_size, got = 0;
        t = (char *)malloc(n + 1);
        while (t != NULL && got < n) {
            ssize_t r = read(fd, t + got, n - got);
            if (r < 0 && errno == EINTR) continue;
            if (r <= 0) break;
            got += (size_t)r;
        }
        if (t != NULL && got == n) t[n] = '\0';
        else { free(t); t = NULL; }
    }
    close(fd);
    return t;
}

static int write_all(int fd, const char *p, size_t left) {
    while (left > 0) {
        ssize_t w = write(fd, p, left);
        if (w < 0 && errno == EINTR) continue;
        if (w <= 0) return -1;
        p += w;
        left -= (size_t)w;
    }
    return fsync(fd);
}

/* Replaces path: a temporary (0600) beside it, then rename. */
static int file_replace(const char *path, const char *t) {
    char tmp[PATH_MAX + 8];
    int n = snprintf(tmp, sizeof tmp, "%s.XXXXXX", path);
    if (n <= 0 || (size_t)n >= sizeof tmp) return -1;
    int fd = mkostemp(tmp, O_CLOEXEC);
    if (fd < 0) return -1;
    int ok = write_all(fd, t, strlen(t)) == 0;
    ok = close(fd) == 0 && ok;
    if (ok && rename(tmp, path) == 0) return 0;
    unlink(tmp);
    return -1;
}

/* Blanks a file and deletes it. The blanking is best effort (spec, out of scope). */
static int file_erase(const char *path) {
    static const char zero[4096];
    struct stat st;
    int fd = open(path, O_WRONLY | O_CLOEXEC | O_NOFOLLOW);
    if (fd >= 0) {
        if (fstat(fd, &st) == 0 && st.st_nlink == 1)
            for (off_t left = st.st_size; left > 0;) {
                ssize_t w = write(fd, zero, left < (off_t)sizeof zero ? (size_t)left : sizeof zero);
                if (w <= 0) break;
                left -= w;
            }
        (void)fsync(fd);
        close(fd);
    }
    return unlink(path) == 0 || errno == ENOENT ? 0 : -1;
}

int slt_has_files(const slt_store *s) {
    char path[PATH_MAX];
    struct stat st;
    for (int l = 0; s != NULL && l < SLT_COUNT; ++l)
        if (file_path(s, (slt_which)l, path, sizeof path) == 0 && lstat(path, &st) == 0) return 1;
    return 0;
}

/* --- the store --- */

static slt_status sealed_write(const profile_ctx *pc, char *const text[SLT_COUNT]) {
    uint8_t *b = NULL;
    size_t n = 0;
    if (pc == NULL || slt_format(text, &b, &n) != 0) return SLT_ERR_IO;
    profile_status ps = profile_write(pc, SLT_FILE, b, n);
    OPENSSL_cleanse(b, n);
    free(b);
    return ps == PROFILE_OK ? SLT_OK : SLT_ERR_IO;
}

/* 1 read, 0 there is none, -1 there is one and it cannot be used. */
static int sealed_read(const profile_ctx *pc, char *text[SLT_COUNT]) {
    uint8_t *b = NULL;
    size_t n = 0;
    if (profile_read(pc, SLT_FILE, &b, &n) != PROFILE_OK) return -1;
    if (b == NULL) return 0;
    int r = slt_parse(b, n, text) == 0 ? 1 : -1;
    ls_free(b, n);
    return r;
}

int slt_open(slt_store *s, const char *dir, const profile_ctx *pc) {
    if (s == NULL || dir == NULL) return -1;
    memset(s, 0, sizeof *s);
    if (strlen(dir) < sizeof s->dir) memcpy(s->dir, dir, strlen(dir) + 1);
    char path[PATH_MAX];
    struct stat st;
    int n = snprintf(path, sizeof path, "%s/%s", s->dir, SLT_FILE);
    int there = n > 0 && (size_t)n < sizeof path && lstat(path, &st) == 0;
    int got = pc != NULL ? sealed_read(pc, s->text) : there ? -1 : 0;
    s->home = got > 0 ? SLT_SEALED
            : got < 0 ? SLT_SESSION
            : slt_has_files(s) ? SLT_FILES
            : pc != NULL ? SLT_SEALED : SLT_SESSION;
    for (int l = 0; l < SLT_COUNT; ++l)
        if (s->text[l] == NULL && (s->text[l] = strdup("")) == NULL) { slt_close(s); return -1; }
    return 0;
}

void slt_close(slt_store *s) {
    if (s != NULL) wipe_all(s->text);
}

slt_status slt_edit(slt_store *s, const profile_ctx *pc, slt_which l, const char *host, he_edit op) {
    char path[PATH_MAX], real[PATH_MAX];
    if (s == NULL || host == NULL || slt_file_name(l) == NULL || s->text[l] == NULL) return SLT_ERR_ARG;
    char *old = s->text[l], *file = NULL;
    const char *to = path;
    if (s->home == SLT_FILES) {
        if (file_path(s, l, path, sizeof path) != 0) return SLT_ERR_IO;
        if (realpath(path, real) != NULL) to = real;      /* a linked list keeps its link */
        old = file = file_text(to);
        if (file == NULL) return SLT_ERR_IO;
    }
    size_t cap = strlen(old) + strlen(host) + 4;
    char *now = (char *)malloc(cap);
    he_status h = now != NULL ? he_rewrite(old, host, op, now, cap) : HE_ERR_RANGE;
    slt_status r = h == HE_OK ? SLT_OK : h == HE_ERR_INVALID_HOST ? SLT_ERR_HOST : SLT_ERR_IO;
    if (r == SLT_OK && s->home == SLT_FILES) {
        r = file_replace(to, now) == 0 ? SLT_OK : SLT_ERR_IO;
    } else if (r == SLT_OK) {
        s->text[l] = now;
        if (s->home == SLT_SEALED) r = sealed_write(pc, s->text);
        s->text[l] = r == SLT_OK ? now : old;
        now = r == SLT_OK ? old : now;                    /* the one to drop */
    }
    wipe_free(file);
    wipe_free(now);
    return r;
}

/* a, a line end when it lacks one, then b. */
static char *joined(const char *a, const char *b) {
    size_t n = strlen(a), m = strlen(b);
    int nl = n > 0 && m > 0 && a[n - 1] != '\n';
    char *t = (char *)malloc(n + m + 2);
    if (t == NULL) return NULL;
    memcpy(t, a, n);
    if (nl) t[n++] = '\n';
    memcpy(t + n, b, m + 1);
    return t;
}

static int same(char *const a[SLT_COUNT], char *const b[SLT_COUNT]) {
    for (int l = 0; l < SLT_COUNT; ++l)
        if (strcmp(a[l], b[l]) != 0) return 0;
    return 1;
}

slt_status slt_seal(slt_store *s, const profile_ctx *pc) {
    if (s == NULL || pc == NULL || s->home == SLT_SESSION || s->text[0] == NULL) return SLT_ERR_ARG;
    char path[SLT_COUNT][PATH_MAX], *all[SLT_COUNT] = { NULL, NULL, NULL }, *back[SLT_COUNT] = { NULL, NULL, NULL };
    slt_status r = SLT_OK;
    for (int l = 0; l < SLT_COUNT && r == SLT_OK; ++l) {
        struct stat st;
        if (file_path(s, (slt_which)l, path[l], sizeof path[l]) != 0) { r = SLT_ERR_IO; break; }
        if (lstat(path[l], &st) == 0 && S_ISLNK(st.st_mode)) { r = SLT_ERR_LINK; break; }
        char *t = file_text(path[l]);
        all[l] = t != NULL ? joined(s->text[l], t) : NULL;
        wipe_free(t);
        if (all[l] == NULL) r = SLT_ERR_IO;
    }
    if (r == SLT_OK) r = sealed_write(pc, all);
    if (r == SLT_OK && (sealed_read(pc, back) != 1 || !same(all, back))) r = SLT_ERR_IO;
    wipe_all(back);
    if (r != SLT_OK) { wipe_all(all); return r; }
    wipe_all(s->text);
    memcpy(s->text, all, sizeof all);
    s->home = SLT_SEALED;
    for (int l = 0; l < SLT_COUNT; ++l)
        if (file_erase(path[l]) != 0) r = SLT_ERR_LEFT;
    return r;
}

slt_status slt_unseal(slt_store *s, const profile_ctx *pc) {
    if (s == NULL || pc == NULL || s->home != SLT_SEALED) return SLT_ERR_ARG;
    char path[PATH_MAX];
    for (int l = 0; l < SLT_COUNT; ++l) {                 /* a list written twice is the same list */
        char real[PATH_MAX];
        if (file_path(s, (slt_which)l, path, sizeof path) != 0) return SLT_ERR_IO;
        const char *to = realpath(path, real) != NULL ? real : path;
        char *t = file_text(to), *all = t != NULL ? joined(t, s->text[l]) : NULL;
        int ok = all != NULL && file_replace(to, all) == 0;
        wipe_free(t);
        wipe_free(all);
        if (!ok) return SLT_ERR_IO;
    }
    int n = snprintf(path, sizeof path, "%s/%s", s->dir, SLT_FILE);
    if (n <= 0 || (size_t)n >= sizeof path || (unlink(path) != 0 && errno != ENOENT)) return SLT_ERR_LEFT;
    for (int l = 0; l < SLT_COUNT; ++l) { OPENSSL_cleanse(s->text[l], strlen(s->text[l])); s->text[l][0] = '\0'; }
    s->home = SLT_FILES;
    return SLT_OK;
}

void slt_load(const slt_store *s, slt_which l, hb_set *set, hb_list side) {
    if (s != NULL && set != NULL && slt_file_name(l) != NULL && s->text[l] != NULL) (void)hb_load(set, s->text[l], side);
}
