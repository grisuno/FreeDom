#ifndef FREEDOM_GPU_PROC_H
#define FREEDOM_GPU_PROC_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * gpu_proc -- the isolated GPU process that runs WebGL command streams (spec/webgl.md).
 *
 * Parent side: gpu_client spawns the process lazily (fork + exec of this binary with
 * --gpu-process, so it inherits none of the browser's memory), sends one validated stream
 * (gl_wire) per call and reads the replies under a deadline. A process that misses the deadline
 * or breaks the protocol is killed; the next call spawns a fresh one (its contexts are lost).
 *
 * Process side: confines itself (namespaces, no-dump, Landlock, helper seccomp denylist) BEFORE
 * loading the driver, then serves streams on two pipes. Every stream is decoded again with
 * glw_next: the process trusts neither the parent nor the worker.
 */

#include <stddef.h>
#include <stdint.h>

/* Reply status of one exec. */
typedef enum gpu_status {
    GPU_OK = 0,
    GPU_NO_GPU = 1,      /* no usable driver / no robust access / not confined: no WebGL */
    GPU_BAD_STREAM = 2,  /* the stream failed glw_check */
    GPU_FAILED = 3       /* the process died, timed out or broke the protocol */
} gpu_status;

#define GPU_DEADLINE_MS 5000u

typedef struct gpu_client gpu_client;

/* exe: the binary to exec with --gpu-process (NULL = fork only and run gpu_proc_main in the
 * child: tests). Nothing is spawned until the first gpu_client_exec. NULL on OOM. */
gpu_client *gpu_client_new(const char *exe);

/* Runs one stream. On GPU_OK, *reply and *rlen hold the reply records (malloc'd, caller frees). */
gpu_status gpu_client_exec(gpu_client *g, const uint8_t *stream, size_t len,
                           uint8_t **reply, size_t *rlen);

/* Kills the process (if any); the next exec starts clean. */
void gpu_client_reset(gpu_client *g);
void gpu_client_free(gpu_client *g);

/* Process entry: serves in_fd -> out_fd until EOF. Never returns. */
void gpu_proc_main(int in_fd, int out_fd);

/* --- executor (gpu_exec.c), the part that calls GL; usable in-process by tests --- */
typedef struct gpu_exec gpu_exec;
/* Opens the driver (surfaceless EGL, GLES 3.0, robust access). NULL when unavailable. */
gpu_exec *gpu_exec_open(void);
/* Executes a stream that passed glw_check; appends reply records. 0 ok, -1 internal error. */
int gpu_exec_run(gpu_exec *x, const uint8_t *stream, size_t len,
                 uint8_t **reply, size_t *rlen, size_t *rcap);
void gpu_exec_close(gpu_exec *x);

#endif /* FREEDOM_GPU_PROC_H */
