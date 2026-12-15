/*
 * audio_sink -- PCM output through the system's player. See include/audio_sink.h.
 */
#define _GNU_SOURCE
#include "audio_sink.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define AUS_PLAYERS 3
#define AUS_RETRY_MS 2000u

void aus_init(aus_sink *s, int pipe_bytes) {
    if (s == NULL) return;
    memset(s, 0, sizeof *s);
    s->fd = -1;
    s->pipe_bytes = pipe_bytes;
}

void aus_stop(aus_sink *s) {
    if (s == NULL) return;
    if (s->fd >= 0) close(s->fd);
    s->fd = -1;
    if (s->pid > 0) {
        /* SIGKILL + blocking reap: a raw PCM player holds no state, and it MUST have released the
         * device before a respawn opens it again. */
        kill(s->pid, SIGKILL);
        waitpid(s->pid, NULL, 0);
    }
    s->pid = 0;
    s->rate = 0;
    s->ch = 0;
}

/* Child only. */
static void exec_player(int idx, int rate, int ch) {
    char r[16], c[16], req[24], ceq[24];
    snprintf(r, sizeof r, "%d", rate);
    snprintf(c, sizeof c, "%d", ch);
    snprintf(req, sizeof req, "--rate=%d", rate);
    snprintf(ceq, sizeof ceq, "--channels=%d", ch);
    if (idx == 0)
        execlp("pw-play", "pw-play", "--raw", "--rate", r, "--channels", c, "--format", "s16", "-", (char *)NULL);
    else if (idx == 1)
        execlp("paplay", "paplay", "--raw", req, ceq, "--format=s16le", (char *)NULL);
    else
        execlp("aplay", "aplay", "-r", r, "-c", c, "-f", "S16_LE", "-t", "raw", "-q", (char *)NULL);
}

static void spawn(aus_sink *s, int rate, int ch, uint64_t now_ms) {
    if (now_ms < s->retry_ms) return;
    s->retry_ms = now_ms + AUS_RETRY_MS;
    aus_stop(s);
    s->rate = rate;
    s->ch = ch;
    int p[2];
    if (pipe2(p, O_CLOEXEC) != 0) return;
    pid_t pid = fork();
    if (pid < 0) { close(p[0]); close(p[1]); return; }
    if (pid == 0) {
        dup2(p[0], 0);
        /* Nothing else crosses: an inherited Wayland fd would corrupt the window's connection. */
        int max_fd = (int)sysconf(_SC_OPEN_MAX);
        if (max_fd < 256) max_fd = 256;
        for (int fd = 3; fd < max_fd; ++fd) close(fd);
        exec_player(s->idx, rate, ch);
        _exit(127);
    }
    close(p[0]);
    (void)fcntl(p[1], F_SETPIPE_SZ, s->pipe_bytes);
    int fl = fcntl(p[1], F_GETFL, 0);
    if (fl >= 0) (void)fcntl(p[1], F_SETFL, fl | O_NONBLOCK);
    s->pid = pid;
    s->fd = p[1];
}

void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms) {
    if (s == NULL || pcm == NULL || len == 0) return;
    if (s->pid != 0 && (s->rate != rate || s->ch != ch)) { aus_stop(s); s->retry_ms = 0; }
    if (s->pid == 0) spawn(s, rate, ch, now_ms);
    if (s->fd < 0) return;
    for (size_t done = 0; done < len;) {
        ssize_t w = write(s->fd, pcm + done, len - done);
        if (w >= 0) { done += (size_t)w; continue; }
        if (errno == EINTR) continue;
        if (errno == EAGAIN || errno == EWOULDBLOCK) return;
        aus_stop(s);                              /* the player is gone: try the next one later */
        s->idx = (s->idx + 1) % AUS_PLAYERS;
        return;
    }
}
