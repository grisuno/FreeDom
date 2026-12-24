/* file_grant -- see include/file_grant.h and spec/js_blob.md. */
#define _GNU_SOURCE
#include "file_grant.h"

#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/random.h>
#include <sys/stat.h>
#include <unistd.h>

#include "file_picker.h"

typedef struct fg_file {
    char     token[FG_TOKEN_HEX + 1];
    char    *path;
    uint64_t size;
    dev_t    dev;
    ino_t    ino;
    struct timespec mtime;
} fg_file;

struct fg_set {
    pthread_mutex_t mu;
    fg_file        *f;
    size_t          n, cap;
};

fg_set *fg_new(void) {
    fg_set *s = (fg_set *)calloc(1, sizeof *s);
    if (s != NULL && pthread_mutex_init(&s->mu, NULL) != 0) { free(s); s = NULL; }
    return s;
}

static void clear_locked(fg_set *s) {
    for (size_t i = 0; i < s->n; ++i) free(s->f[i].path);
    free(s->f);
    s->f = NULL;
    s->n = s->cap = 0;
}

void fg_clear(fg_set *s) {
    if (s == NULL) return;
    pthread_mutex_lock(&s->mu);
    clear_locked(s);
    pthread_mutex_unlock(&s->mu);
}

void fg_free(fg_set *s) {
    if (s == NULL) return;
    clear_locked(s);
    pthread_mutex_destroy(&s->mu);
    free(s);
}

static int new_token(char out[FG_TOKEN_HEX + 1]) {
    static const char hex[] = "0123456789abcdef";
    uint8_t r[FG_TOKEN_HEX / 2];
    size_t got = 0;
    while (got < sizeof r) {
        ssize_t k = getrandom(r + got, sizeof r - got, 0);
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) return -1;
        got += (size_t)k;
    }
    for (size_t i = 0; i < sizeof r; ++i) { out[2 * i] = hex[r[i] >> 4]; out[2 * i + 1] = hex[r[i] & 15]; }
    out[FG_TOKEN_HEX] = '\0';
    return 0;
}

static int push(fg_set *s, const fg_file *f) {
    if (s->n >= FG_MAX_FILES) return -1;
    if (s->n == s->cap) {
        size_t c = s->cap == 0 ? 8 : s->cap * 2;
        fg_file *g = (fg_file *)realloc(s->f, c * sizeof *g);
        if (g == NULL) return -1;
        s->f = g;
        s->cap = c;
    }
    s->f[s->n++] = *f;
    return 0;
}

size_t fg_add(fg_set *s, const char *path, char *out, size_t cap) {
    char name[FPK_LABEL_MAX];
    struct stat st;
    if (s == NULL || path == NULL || out == NULL || cap == 0) return 0;
    out[0] = '\0';
    const char *base = strrchr(path, '/');
    if (base == NULL || base[1] == '\0' || stat(path, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0) return 0;
    /* The page learns the name and nothing of where the file is. */
    if (fpk_label(base + 1, name, sizeof name) == 0) return 0;
    fg_file f = { .path = strdup(path), .size = (uint64_t)st.st_size, .dev = st.st_dev, .ino = st.st_ino, .mtime = st.st_mtim };
    if (f.path == NULL || new_token(f.token) != 0) { free(f.path); return 0; }
    int r = snprintf(out, cap, "%s\t%" PRIu64 "\t%" PRId64 "\t%s\t%s\n", f.token, f.size,
                     (int64_t)st.st_mtim.tv_sec * 1000 + st.st_mtim.tv_nsec / 1000000, fpk_mime(name), name);
    pthread_mutex_lock(&s->mu);
    int ok = r > 0 && (size_t)r < cap && push(s, &f) == 0;
    pthread_mutex_unlock(&s->mu);
    if (!ok) { free(f.path); out[0] = '\0'; return 0; }
    return (size_t)r;
}

/* A decimal number ending in `end`; advances *p past it. */
static int number(const char **p, char end, uint64_t *v) {
    const char *c = *p;
    uint64_t n = 0;
    if (*c < '0' || *c > '9') return -1;
    for (; *c >= '0' && *c <= '9'; ++c) {
        if (n > (UINT64_MAX - 9) / 10) return -1;
        n = n * 10 + (uint64_t)(*c - '0');
    }
    if (*c != end) return -1;
    *p = c + (end != '\0');
    *v = n;
    return 0;
}

int fg_read(fg_set *s, const char *url, char **out, size_t *len) {
    const size_t sl = sizeof FG_SCHEME - 1;
    uint64_t off = 0, want = 0;
    if (out == NULL || len == NULL) return -1;
    *out = NULL;
    *len = 0;
    if (s == NULL || url == NULL || strncmp(url, FG_SCHEME, sl) != 0) return -1;
    const char *tok = url + sl, *p = tok;
    while (*p != '\0' && *p != '/') ++p;
    if ((size_t)(p - tok) != FG_TOKEN_HEX || *p++ != '/' || number(&p, '/', &off) != 0 || number(&p, '\0', &want) != 0) return -1;
    if (want > FG_MAX_PIECE) return -1;

    fg_file f = { .path = NULL };
    pthread_mutex_lock(&s->mu);
    for (size_t i = 0; i < s->n; ++i)
        if (memcmp(s->f[i].token, tok, FG_TOKEN_HEX) == 0) { f = s->f[i]; f.path = strdup(s->f[i].path); break; }
    pthread_mutex_unlock(&s->mu);
    if (f.path == NULL) return -1;
    int fd = (off <= f.size && want <= f.size - off) ? open(f.path, O_RDONLY | O_CLOEXEC | O_NONBLOCK) : -1;
    free(f.path);
    if (fd < 0) return -1;
    struct stat st;
    char *b = NULL;
    size_t got = 0;
    if (fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && st.st_dev == f.dev && st.st_ino == f.ino
        && (uint64_t)st.st_size == f.size && st.st_mtim.tv_sec == f.mtime.tv_sec && st.st_mtim.tv_nsec == f.mtime.tv_nsec)
        b = (char *)malloc((size_t)want + 1);
    while (b != NULL && got < want) {
        ssize_t k = pread(fd, b + got, (size_t)want - got, (off_t)(off + got));
        if (k < 0 && errno == EINTR) continue;
        if (k <= 0) { free(b); b = NULL; break; }
        got += (size_t)k;
    }
    close(fd);
    if (b == NULL) return -1;
    b[got] = '\0';
    *out = b;
    *len = got;
    return 0;
}
