/*
 * gpu_proc -- the GPU process and its parent-side client (spec/webgl.md).
 *
 * Wire on the pipes: request [u32 len][stream]; response [u32 status][u32 len][reply records].
 */
#define _GNU_SOURCE

#include "gpu_proc.h"
#include "gl_wire.h"
#include "os_sandbox.h"

#include <errno.h>
#include <fcntl.h>
#include <glob.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static int wr_all(int fd, const void *b, size_t n) {
    const uint8_t *p = (const uint8_t *)b;
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w < 0) { if (errno == EINTR) continue; return -1; }
        p += w;
        n -= (size_t)w;
    }
    return 0;
}

static int rd_all(int fd, void *b, size_t n) {
    uint8_t *p = (uint8_t *)b;
    while (n > 0) {
        ssize_t r = read(fd, p, n);
        if (r < 0) { if (errno == EINTR) continue; return -1; }
        if (r == 0) return -1;
        p += r;
        n -= (size_t)r;
    }
    return 0;
}

/* --- process side --- */

/* Confinement before the driver loads. The driver needs its libraries, its configuration and
 * the GPU nodes; nothing else of the filesystem, no network, no exec. Fail closed: a process that
 * could not confine itself serves no GPU. */
static int confine(void) {
    /* No user namespace: inside one the NVIDIA driver sees its device nodes owned by `nobody`,
     * tries to repair them with nvidia-modprobe and blocks forever. The network stays out by the
     * seccomp denylist (no connect, bind, listen, accept, no non-AF_UNIX socket). */
    (void)os_no_dump();
    static const char *const RO[] = { "/usr", "/lib", "/lib64", "/etc", "/proc", "/sys", "/opt",
                                       "/run/nvidia-xdriver", "/var/lib/nvidia" };
    os_fs_rule rules[64];
    size_t n = 0;
    for (size_t i = 0; i < sizeof RO / sizeof RO[0]; ++i)
        if (access(RO[i], F_OK) == 0) rules[n++] = (os_fs_rule){ RO[i], OS_FS_READ };
    if (access("/dev/dri", F_OK) == 0) rules[n++] = (os_fs_rule){ "/dev/dri", OS_FS_READ_WRITE };
    glob_t g;
    memset(&g, 0, sizeof g);
    if (glob("/dev/nvidia*", 0, NULL, &g) == 0)
        for (size_t i = 0; i < g.gl_pathc && n < sizeof rules / sizeof rules[0]; ++i)
            rules[n++] = (os_fs_rule){ g.gl_pathv[i], OS_FS_READ_WRITE };
    os_status ls = os_landlock_restrict(rules, n);
    globfree(&g);
    if (ls != OS_OK && ls != OS_ERR_UNSUPPORTED) return -1;
    return os_helper_harden() == OS_OK ? 0 : -1;
}

void gpu_proc_main(int in_fd, int out_fd) {
    signal(SIGPIPE, SIG_IGN);
    /* no shader cache on disk (nothing of the page persists), no driver worker threads */
    setenv("__GL_SHADER_DISK_CACHE", "0", 1);
    setenv("MESA_SHADER_CACHE_DISABLE", "true", 1);
    setenv("__GL_THREADED_OPTIMIZATIONS", "0", 1);
    gpu_exec *x = (confine() == 0) ? gpu_exec_open() : NULL;
    uint8_t *req = NULL, *rep = NULL;
    size_t rcap = 0;
    for (;;) {
        uint32_t len = 0;
        if (rd_all(in_fd, &len, sizeof len) != 0 || len > GLW_MAX_STREAM) break;
        uint8_t *nb = (uint8_t *)realloc(req, len ? len : 1);
        if (nb == NULL) break;
        req = nb;
        if (rd_all(in_fd, req, len) != 0) break;
        size_t rn = 0;
        uint32_t st = GPU_OK;
        if (x == NULL) st = GPU_NO_GPU;
        else if (glw_check(req, len, NULL) != GLW_OK) st = GPU_BAD_STREAM;
        else if (gpu_exec_run(x, req, len, &rep, &rn, &rcap) != 0) st = GPU_FAILED;
        uint32_t rl = st == GPU_OK ? (uint32_t)rn : 0;
        if (wr_all(out_fd, &st, 4) != 0 || wr_all(out_fd, &rl, 4) != 0 || (rl && wr_all(out_fd, rep, rl) != 0)) break;
        if (st == GPU_FAILED) break;   /* the context may be lost: start clean */
    }
    gpu_exec_close(x);
    free(req);
    free(rep);
    _exit(0);
}

/* --- parent side --- */

struct gpu_client {
    char *exe;
    pid_t pid;
    int to, from;
    int no_gpu;   /* the process said so once: no WebGL for this client */
};

gpu_client *gpu_client_new(const char *exe) {
    gpu_client *g = (gpu_client *)calloc(1, sizeof *g);
    if (g == NULL) return NULL;
    g->pid = -1;
    g->to = g->from = -1;
    if (exe != NULL) {
        size_t n = strlen(exe);
        if (n == (size_t)-1 || (g->exe = (char *)malloc(n + 1)) == NULL) { free(g); return NULL; }
        memcpy(g->exe, exe, n + 1);
    }
    return g;
}

void gpu_client_reset(gpu_client *g) {
    if (g == NULL) return;
    if (g->to >= 0) close(g->to);
    if (g->from >= 0) close(g->from);
    g->to = g->from = -1;
    if (g->pid > 0) {
        kill(g->pid, SIGKILL);
        while (waitpid(g->pid, NULL, 0) < 0 && errno == EINTR) {}
    }
    g->pid = -1;
}

void gpu_client_free(gpu_client *g) {
    if (g == NULL) return;
    gpu_client_reset(g);
    free(g->exe);
    free(g);
}

static int spawn(gpu_client *g) {
    int a[2], b[2];   /* a: parent -> gpu, b: gpu -> parent */
    if (os_is_helper_image()) return -1;
    if (pipe2(a, O_CLOEXEC) != 0) return -1;
    if (pipe2(b, O_CLOEXEC) != 0) { close(a[0]); close(a[1]); return -1; }
    pid_t p = fork();
    if (p < 0) { close(a[0]); close(a[1]); close(b[0]); close(b[1]); return -1; }
    if (p == 0) {
        /* stdin/stdout become the pipes; every other descriptor dies at exec (or is closed) */
        if (dup2(a[0], 0) < 0 || dup2(b[1], 1) < 0) _exit(1);
        long maxfd = sysconf(_SC_OPEN_MAX);
        if (maxfd < 256) maxfd = 256;
        for (int fd = 3; fd < maxfd; ++fd) close(fd);
        if (g->exe != NULL) {
            execl(g->exe, "freedom", "--gpu-process", (char *)NULL);
            _exit(1);   /* never run the driver unconfined in a copy of the browser */
        }
        gpu_proc_main(0, 1);
    }
    close(a[0]);
    close(b[1]);
    g->pid = p;
    g->to = a[1];
    g->from = b[0];
    return 0;
}

static int64_t now_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}

/* Reads n bytes before the deadline. */
static int rd_deadline(int fd, void *b, size_t n, int64_t deadline) {
    uint8_t *p = (uint8_t *)b;
    while (n > 0) {
        int64_t left = deadline - now_ms();
        if (left <= 0) return -1;
        struct pollfd pf = { fd, POLLIN, 0 };
        int pr = poll(&pf, 1, (int)left);
        if (pr < 0 && errno == EINTR) continue;
        if (pr <= 0) return -1;
        ssize_t r = read(fd, p, n);
        if (r < 0) { if (errno == EINTR) continue; return -1; }
        if (r == 0) return -1;
        p += r;
        n -= (size_t)r;
    }
    return 0;
}

gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                           uint8_t **reply, size_t *rlen) {
    if (reply != NULL) *reply = NULL;
    if (rlen != NULL) *rlen = 0;
    if (g == NULL || stream == NULL || reply == NULL || rlen == NULL) return GPU_FAILED;
    if (g->no_gpu) return GPU_NO_GPU;
    uint32_t q = 0;
    if (len > GLW_MAX_STREAM || glw_check(stream, len, &q) != GLW_OK) return GPU_BAD_STREAM;
    if (g->pid <= 0 && spawn(g) != 0) return GPU_FAILED;
    uint32_t l32 = (uint32_t)len, st = 0, rl = 0;
    int64_t deadline = now_ms() + GPU_DEADLINE_MS;
    void (*old)(int) = signal(SIGPIPE, SIG_IGN);
    int ok = wr_all(g->to, &l32, 4) == 0 && wr_all(g->to, stream, len) == 0
             && rd_deadline(g->from, &st, 4, deadline) == 0 && rd_deadline(g->from, &rl, 4, deadline) == 0;
    signal(SIGPIPE, old);
    if (!ok || st > GPU_FAILED || (st != GPU_OK && rl != 0) || rl > GLW_MAX_STREAM + GLW_MAX_REPLY) {
        gpu_client_reset(g);
        return GPU_FAILED;
    }
    if (st != GPU_OK) {
        if (st == GPU_NO_GPU) { g->no_gpu = 1; gpu_client_reset(g); }
        if (st == GPU_FAILED) gpu_client_reset(g);
        return (gpu_status)st;
    }
    uint8_t *b = (uint8_t *)malloc(rl ? rl : 1);
    if (b == NULL || (rl && rd_deadline(g->from, b, rl, deadline) != 0)) {
        free(b);
        gpu_client_reset(g);
        return GPU_FAILED;
    }
    /* the replies must be well formed and exactly as many as the stream's queries */
    size_t pos = 0;
    uint32_t got = 0;
    glw_reply rr;
    int k;
    while ((k = glw_reply_next(b, rl, &pos, &rr)) == 1) {
        if (rr.seq != got) { k = -1; break; }
        ++got;
    }
    if (k != 0 || got != q) {
        free(b);
        gpu_client_reset(g);
        return GPU_FAILED;
    }
    *reply = b;
    *rlen = rl;
    return GPU_OK;
}
