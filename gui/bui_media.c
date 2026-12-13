/*
 * bui_media — audio and video: PCM output, gated video fetches, the decoder/feeder pipeline
 * and the player bar (spec/video_controls.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static void audio_stop(browser_window *w);
static int video_pipeline_up(browser_window *w, size_t start_seg);
static void *video_feeder_thread(void *arg);


/* Paints one RD_VIDEO row inside the content rectangle: a placeholder rectangle
 * with the video URL label. When the video frame pipeline (Fase 1+) is active,
 * the decoded frame will be blitted here instead. */
/* Frees the video decoder process and its cached frame. Safe to call
 * when no decoder is running (decoder_pid == 0). NULL-safe on w. */
/* EINTR-safe pipe write (local version of the tab.c helper). */
static int v_write(int fd, const void *buf, size_t n) {
    const uint8_t *p = (const uint8_t *)buf;
    size_t done = 0;
    while (done < n) {
        ssize_t w = write(fd, p + done, n - done);
        if (w < 0) { if (errno == EINTR) continue; return -1; }
        done += (size_t)w;
    }
    return 0;
}

/* EINTR/EAGAIN-safe pipe read — loops until all bytes arrive or hard error.
 * With O_NONBLOCK, a partial read triggers EAGAIN; we poll the fd (10ms
 * timeout) and retry instead of failing mid-transfer. */
static int v_read(int fd, void *buf, size_t n) {
    uint8_t *p = (uint8_t *)buf;
    size_t got = 0;
    while (got < n) {
        ssize_t r = read(fd, p + got, n - got);
        if (r < 0) {
            if (errno == EINTR) continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                struct pollfd pfd = { .fd = fd, .events = POLLIN };
                poll(&pfd, 1, 10);
                continue;
            }
            return -1;
        }
        if (r == 0) return -1;
        got += (size_t)r;
    }
    return 0;
}

/* --- Audio output helpers (PCM S16LE via pw-play / paplay / aplay) ---
 *
 * The sink is tried in daemon-first order: pw-play (PipeWire) and paplay
 * (PulseAudio) talk to the sound server and never contend for the ALSA
 * device; raw aplay is the LAST resort because on a desktop the hardware
 * device is usually held by the sound server ("Device or resource busy" —
 * the literal cause of the silent-audio report; it only ever worked when
 * the server happened to have the device idle-suspended). A sink whose
 * child dies (exec failed, device busy, daemon absent) is detected on the
 * next PCM write (EPIPE), the rotation advances to the next sink, and the
 * respawn is retried with a 2 s backoff — so the browser converges on
 * whichever sink this system actually has, and recovers if it dies. */

static const char *audio_sink_name(int idx) {
    return idx == 0 ? "pw-play" : idx == 1 ? "paplay" : "aplay";
}

static void audio_spawn(browser_window *w, int rate, int channels) {
    if (w == NULL) return;
    uint64_t now = now_ms();
    if (now < w->audio_retry_ms) return; /* backoff after a dead sink */
    w->audio_retry_ms = now + 2000;
    audio_stop(w);
    w->audio_rate = rate;
    w->audio_ch = channels;
    int p[2];
    if (pipe(p) != 0) return;
    pid_t pid = fork();
    if (pid < 0) { close(p[0]); close(p[1]); return; }
    if (pid == 0) {
        /* Child: exec the selected sink. Close all inherited file
         * descriptors (especially the Wayland display fd) so the sink does
         * not corrupt the Wayland protocol connection — the most common
         * cause of the "page flashes white and render loops" bug. */
        close(p[1]);   /* close write end */
        dup2(p[0], 0); /* redirect stdin to pipe read end */
        close(p[0]);
        int max_fd = (int)sysconf(_SC_OPEN_MAX);
        if (max_fd < 256) max_fd = 256;
        for (int fd = 3; fd < max_fd; ++fd) close(fd);
        char rate_str[16], ch_str[16], rate_eq[24], ch_eq[24];
        snprintf(rate_str, sizeof rate_str, "%d", rate);
        snprintf(ch_str, sizeof ch_str, "%d", channels);
        snprintf(rate_eq, sizeof rate_eq, "--rate=%d", rate);
        snprintf(ch_eq, sizeof ch_eq, "--channels=%d", channels);
        if (w->audio_sink_idx == 0)
            execlp("pw-play", "pw-play", "--raw", "--rate", rate_str,
                   "--channels", ch_str, "--format", "s16", "-", (char *)NULL);
        else if (w->audio_sink_idx == 1)
            execlp("paplay", "paplay", "--raw", rate_eq, ch_eq,
                   "--format=s16le", (char *)NULL);
        else
            execlp("aplay", "aplay", "-r", rate_str, "-c", ch_str,
                   "-f", "S16_LE", "-t", "raw", "-q", (char *)NULL);
        _exit(127);
    }
    /* Parent. The pipe to the sink is NON-BLOCKING: a full pipe must NEVER
     * stall the Wayland thread (v1's blocking write froze the whole browser
     * a couple of seconds in). Enlarged to ~1 MiB (~6 s of 44.1 kHz stereo
     * PCM) so catch-up bursts are absorbed and re-timed by the sink instead
     * of dropped; best-effort. */
    close(p[0]);
    (void)fcntl(p[1], F_SETPIPE_SZ, 1 << 20);
    int fl = fcntl(p[1], F_GETFL, 0);
    if (fl >= 0) fcntl(p[1], F_SETFL, fl | O_NONBLOCK);
    w->audio_pid = pid;
    w->audio_fd = p[1];
}

/* Reaps a dead sink child and advances the rotation so the next spawn tries
 * the next player. Called when a PCM write hits a hard error (EPIPE). */
static void audio_mark_dead(browser_window *w) {
    fprintf(stderr, "audio: sink %s died, will try %s\n",
            audio_sink_name(w->audio_sink_idx),
            audio_sink_name((w->audio_sink_idx + 1) % 3));
    if (w->audio_fd >= 0) { close(w->audio_fd); w->audio_fd = -1; }
    if (w->audio_pid > 0) {
        kill(w->audio_pid, SIGKILL);
        waitpid(w->audio_pid, NULL, 0);
        w->audio_pid = 0;
    }
    w->audio_sink_idx = (w->audio_sink_idx + 1) % 3;
}

/* Best-effort PCM write: whatever does not fit in the pipe is dropped (with
 * PTS pacing the producer runs at ~real time, so drops are rare). Never
 * blocks the UI thread. A hard error (EPIPE: the sink is gone) reaps the
 * child and rotates the sink; the next audio frame respawns under backoff. */
static void audio_write(browser_window *w, const uint8_t *data, size_t len) {
    if (w == NULL || w->audio_fd < 0 || data == NULL || len == 0) return;
    size_t done = 0;
    while (done < len) {
        ssize_t wr = write(w->audio_fd, data + done, len - done);
        if (wr < 0) {
            if (errno == EINTR) continue;
            if (errno == EAGAIN || errno == EWOULDBLOCK) return; /* full: drop */
            audio_mark_dead(w);
            return;
        }
        done += (size_t)wr;
    }
}

static void audio_stop(browser_window *w) {
    if (w == NULL) return;
    if (w->audio_fd >= 0) {
        close(w->audio_fd);
        w->audio_fd = -1;
    }
    if (w->audio_pid > 0) {
        /* SIGKILL + blocking reap: a raw-PCM player holds no state worth a
         * graceful shutdown, and the old child MUST release the device
         * before a respawn opens it again (the WNOHANG reap left the old
         * process alive long enough to make the new one fail with "Device
         * or resource busy"). Death is immediate, so the wait is too. */
        kill(w->audio_pid, SIGKILL);
        waitpid(w->audio_pid, NULL, 0);
        w->audio_pid = 0;
    }
    w->audio_rate = 0;
    w->audio_ch = 0;
}

/* Tears the decoder + feeder pipeline down, keeping the playlist, base URL and host frame
 * (a seek restarts from them). The decoder dies FIRST: a feeder blocked writing a segment
 * into a decoder that is itself blocked on its full output pipe (paused, or the held frame
 * not yet due) would never return, and the join would hang the event loop. With the reader
 * gone the write fails with EPIPE (SIGPIPE is ignored) and the thread exits. */
static void video_pipeline_down(browser_window *w) {
    audio_stop(w);
    w->video_active = 0;
    if (w->decoder_pid > 0) {
        kill(w->decoder_pid, SIGKILL);
        waitpid(w->decoder_pid, NULL, 0);
    }
    if (w->video_thread != 0) {
        uint64_t one = 1;
        ssize_t wr = write(w->video_evfd, &one, sizeof one);
        (void)wr;
        pthread_join(w->video_thread, NULL);
        w->video_thread = 0;
    }
    if (w->decoder_cmd_fd >= 0) close(w->decoder_cmd_fd);
    if (w->decoder_out_fd >= 0) close(w->decoder_out_fd);
    if (w->video_evfd >= 0) close(w->video_evfd);
    w->video_evfd = -1;
    w->decoder_pid = 0;
    w->decoder_cmd_fd = -1;
    w->decoder_out_fd = -1;
    w->video_pending = 0;
    w->video_eof = 0;
    w->video_paused = 0;
    w->video_pts0_set = 0;
    memset(&w->video_pacer, 0, sizeof w->video_pacer);
    w->video_due_ms = 0;
    w->video_last_paint_ms = 0;
    w->video_paint_cost_ms = 0;
}

void video_stop(browser_window *w) {
    if (w == NULL) return;
    video_pipeline_down(w);
    free(w->video_frame);
    hls_playlist_free(w->video_pl);
    free(w->video_base_url);
    free(w->video_host_href);
    free(w->video_from);
    w->video_from = NULL;
    w->video_host_href = NULL;
    w->video_frame = NULL;
    w->video_w = 0;
    w->video_h = 0;
    w->video_pl = NULL;
    w->video_base_url = NULL;
    w->video_start_seg = 0;
    w->video_base_s = 0.0;
    w->video_total_s = 0.0;
    w->video_pts_us = 0;
    w->video_rect_ok = 0;
}

/* Reads one decoder message from the pipe. Returns 2 when a video frame was
 * cached in w->video_frame (w->video_due_ms holds its display deadline), 1 on
 * other progress (audio/info/non-fatal error), 0 if nothing available or the
 * stream ended, -1 on hard error. Pipe EOF (decoder died) shuts playback down
 * in an orderly way: video_active=0 removes the fd from the poll set, so a
 * dead decoder can never busy-loop the event loop on POLLHUP. */
int video_read_frame(browser_window *w) {
    if (w == NULL || w->decoder_out_fd < 0) return -1;
    uint8_t tag;
    ssize_t r = read(w->decoder_out_fd, &tag, 1);
    if (r <= 0) {
        if (r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return 0;
        w->video_active = 0;
        if (w->decoder_pid > 0) waitpid(w->decoder_pid, NULL, WNOHANG);
        return -1;
    }
    if (tag == MD_EOS) {
        w->video_active = 0;
        return 0;
    }
    if (tag == MD_STREAM_INFO) {
        int32_t codec, w32, h32, ha32;
        if (v_read(w->decoder_out_fd, &codec, sizeof codec) != 0
         || v_read(w->decoder_out_fd, &w32, sizeof w32) != 0
         || v_read(w->decoder_out_fd, &h32, sizeof h32) != 0
         || v_read(w->decoder_out_fd, &ha32, sizeof ha32) != 0)
            return -1;
        (void)codec; (void)ha32;
        w->video_w = (int)w32;
        w->video_h = (int)h32;
        /* Don't recurse: the frame tag+data may not be in the pipe yet
         * (decoder writes STREAM_INFO before the first decoded frame).
         * The next poll iteration will read it when POLLIN fires. */
        return 1;
    }
    if (tag == MD_FRAME) {
        int64_t pts_us;
        int32_t w32, h32;
        size_t dlen;
        if (v_read(w->decoder_out_fd, &pts_us, sizeof pts_us) != 0
         || v_read(w->decoder_out_fd, &w32, sizeof w32) != 0
         || v_read(w->decoder_out_fd, &h32, sizeof h32) != 0
         || v_read(w->decoder_out_fd, &dlen, sizeof dlen) != 0)
            return -1;
        if (dlen > 0) {
            uint8_t *frame = (uint8_t *)realloc(w->video_frame, dlen);
            if (frame == NULL) return -1;
            w->video_frame = frame;
            /* v_read handles EAGAIN (polls and retries), so even a 1.2 MB
             * ARGB frame on a non-blocking pipe works correctly. */
            if (v_read(w->decoder_out_fd, w->video_frame, dlen) != 0)
                return -1;
            w->video_w = (int)w32;
            w->video_h = (int)h32;
        }
        if (!w->video_pts0_set) {
            w->video_pts0_us = pts_us;
            w->video_pts0_set = 1;
        }
        w->video_pts_us = pts_us;
        /* Pace: schedule this frame's display against the wall clock. */
        w->video_due_ms = md_pace_due_ms(&w->video_pacer, now_ms(), pts_us);
        return 2;
    }
    if (tag == MD_ERROR) {
        size_t elen = 0;
        char errbuf[256];
        if (v_read(w->decoder_out_fd, &elen, sizeof elen) == 0 && elen < sizeof errbuf) {
            if (v_read(w->decoder_out_fd, errbuf, elen) == 0) {
                errbuf[elen] = '\0';
                fprintf(stderr, "video: decoder error: %s\n", errbuf);
            }
        }
        return 1;
    }
    if (tag == MD_AUDIO_FRAME) {
        int64_t pts_us;
        int32_t rate, ch;
        size_t dlen;
        if (v_read(w->decoder_out_fd, &pts_us, sizeof pts_us) != 0
         || v_read(w->decoder_out_fd, &rate, sizeof rate) != 0
         || v_read(w->decoder_out_fd, &ch, sizeof ch) != 0
         || v_read(w->decoder_out_fd, &dlen, sizeof dlen) != 0)
            return -1;
        (void)pts_us; /* aplay consumes at real time; coarse A/V sync accepted */
        if (dlen > 0) {
            uint8_t *buf = (uint8_t *)malloc(dlen);
            if (buf != NULL) {
                if (v_read(w->decoder_out_fd, buf, dlen) == 0) {
                    if (w->audio_pid == 0 || w->audio_rate != rate
                        || w->audio_ch != (int)ch) {
                        audio_stop(w);
                        audio_spawn(w, rate, (int)ch);
                    }
                    audio_write(w, buf, dlen);
                }
                free(buf);
            }
        }
        /* Don't recurse: next tag may not be in the pipe yet. */
        return 1;
    }
    return 0;
}

/* Builds a properly-gated sf_config for a video-related fetch (m3u8 playlist or TS
 * segment). Applies the SAME gates as gui_subresource_fetch: host-based impersonation,
 * realm routing (fail-closed), auth scoped to origin, and the allowlist override for
 * navigability fallbacks. The hostblock tracker filter is NOT applied (the user opted
 * in by clicking the placeholder). Returns 1 on success, 0 on realm route blocked. */
static int video_build_fetch_config(browser_window *w, const char *url, sf_config *cfg,
                                     int *allowlisted) {
    *cfg = sf_config_default();
    apply_operator_override(cfg);
    cfg->dest = RQM_XHR;      /* a page plays HLS through its script's requests */
    cfg->timeout_ms = 10000L; /* video fetch is on the main Wayland thread: 10s max */
    *allowlisted = 0;
    if (w == NULL || url == NULL) return 1;
    cfg->referrer_url = w->video_from;
    cfg->share_referrer = w->video_from_trusted;

    char host[256];
    int have_host = (rp_host_of(url, host, sizeof host) == 0);

    *allowlisted = have_host && hb_is_allowlisted(w->hosts, host);
    apply_auth(w, url, cfg);
    if (apply_route(w, url, cfg) == NR_ROUTE_BLOCKED) return 0;

    cfg->impersonate = ti_should_impersonate(*allowlisted,
        have_host && hb_is_allowlisted(w->js_hosts, host),
        w != NULL && w->impersonate_optin);
    return 1;
}

/* Fetches a single resource (m3u8 or TS segment) under the full policy gates:
 * impersonation, routing, auth, navigability fallbacks. Returns 0 on success;
 * *resp is populated and must be freed with sf_response_free. */
static int video_feed_cancelled(void *ctx) {
    return !((const browser_window *)ctx)->video_active;
}

/* cancellable: the feeder's fetches stop as soon as the pipeline is torn down (seek, stop),
 * so the join never waits out a 10 s segment timeout. */
static sf_status video_fetch_ex(const char *url, browser_window *w, sf_response *resp,
                                int cancellable) {
    memset(resp, 0, sizeof *resp);
    sf_config cfg;
    int allowlisted = 0;
    if (!video_build_fetch_config(w, url, &cfg, &allowlisted))
        return SF_ERR_NETWORK;
    if (cancellable) {
        cfg.cancel_cb = video_feed_cancelled;
        cfg.cancel_ctx = w;
    }
    int dg = 0;
    return fetch_follow_navigable(url, &cfg, resp, &dg, allowlisted);
}

static sf_status video_fetch(const char *url, browser_window *w, sf_response *resp) {
    return video_fetch_ex(url, w, resp, 0);
}

/* Starts video playback from an m3u8 playlist URL. Fetches the playlist,
 * parses it, handles multi-variant master playlists, spawns the decoder
 * process AND a feeder thread that downloads TS segments and writes them
 * to the decoder pipe. The main (Wayland) thread never blocks on HTTP for
 * video: the event loop drains decoder frames and paints.
 * Returns 0 on success, -1 on failure. */
int video_play(browser_window *w, const char *m3u8_url) {
    if (w == NULL || m3u8_url == NULL) { fprintf(stderr, "video_play: null args\n"); return -1; }
    fprintf(stderr, "video_play: url=%s\n", m3u8_url);
    video_stop(w);
    w->video_from = (w->cur_top != NULL) ? strdup(w->cur_top) : NULL;
    w->video_from_trusted = page_trusted(w);

    sf_response resp;
    sf_status vs = video_fetch(m3u8_url, w, &resp);
    fprintf(stderr, "video_play: fetch status=%d http=%ld body=%p len=%zu\n",
            (int)vs, resp.http_code, (void*)resp.body, resp.body_len);
    if (vs != SF_OK || resp.http_code != 200 || resp.body == NULL || resp.body_len == 0) {
        sf_response_free(&resp);
        return -1;
    }

    hls_playlist *pl = NULL;
    int hls_ok = (hls_parse((const char *)resp.body, resp.body_len, &pl) == HLS_OK);
    fprintf(stderr, "video_play: hls=%d is_var=%d nvar=%d count=%zu\n",
            hls_ok, pl ? pl->is_variant : 0, pl ? (int)pl->nvariants : 0, pl ? pl->count : 0);
    if (!hls_ok) {
        sf_response_free(&resp);
        pl = (hls_playlist *)calloc(1, sizeof *pl);
        if (pl == NULL) return -1;
        pl->segments = (hls_segment *)calloc(1, sizeof *pl->segments);
        if (pl->segments == NULL) { free(pl); return -1; }
        pl->segments[0].url = strdup(m3u8_url);
        pl->segments[0].duration = 10.0;
        pl->count = 1;
        pl->target_duration = 10.0;
        pl->is_variant = 0;
    } else {
        sf_response_free(&resp);
    }

    if (pl->is_variant && pl->nvariants > 0) {
        size_t vi = hls_select_variant(pl, 1920, 1080);
        if (vi == (size_t)-1) { fprintf(stderr, "video_play: no variant\n"); hls_playlist_free(pl); return -1; }
        char var_url[4096];
        size_t vn = hls_resolve_url(m3u8_url, pl->variants[vi].url, var_url, sizeof var_url);
        fprintf(stderr, "video_play: var[%zu]=%s\n", vi, var_url);
        hls_playlist_free(pl); pl = NULL;
        if (vn == 0) { fprintf(stderr, "video_play: var resolve fail\n"); return -1; }
        memset(&resp, 0, sizeof resp);
        if (video_fetch(var_url, w, &resp) != SF_OK || resp.http_code != 200 || resp.body == NULL || resp.body_len == 0) {
            fprintf(stderr, "video_play: var fetch fail %d %ld\n", (int)resp.status, resp.http_code);
            sf_response_free(&resp); return -1;
        }
        if (hls_parse((const char *)resp.body, resp.body_len, &pl) != HLS_OK) {
            sf_response_free(&resp); return -1;
        }
        sf_response_free(&resp);
        w->video_base_url = strdup(var_url);
    } else if (!pl->is_variant) {
        w->video_base_url = strdup(m3u8_url);
    }

    if (pl == NULL || pl->count == 0) {
        fprintf(stderr, "video_play: empty pl\n");
        hls_playlist_free(pl); free(w->video_base_url); w->video_base_url = NULL;
        return -1;
    }
    fprintf(stderr, "video_play: pl ok count=%zu\n", pl->count);

    w->video_pl = pl;
    w->video_total_s = vcl_total(pl);
    if (video_pipeline_up(w, 0) != 0) {
        video_stop(w);
        return -1;
    }
    return 0;
}

/* Spawns the decoder and the feeder thread starting at segment start_seg of the
 * playlist already held in w->video_pl (spec/video_controls.md: a seek re-enters here).
 * Returns 0, or -1 with the pipeline down (playlist kept: the caller decides). */
static int video_pipeline_up(browser_window *w, size_t start_seg) {
    int out_fd = -1, cmd_fd = -1;
    pid_t pid = 0;
    if (w->video_pl == NULL || w->video_pl->count == 0) return -1;
    if (start_seg >= w->video_pl->count) start_seg = w->video_pl->count - 1;
    if (media_decoder_spawn(&pid, &out_fd, &cmd_fd) != 0) {
        fprintf(stderr, "video_play: decoder spawn fail\n");
        return -1;
    }
    w->decoder_pid = pid;
    w->decoder_out_fd = out_fd;
    w->decoder_cmd_fd = cmd_fd;
    w->video_active = 1;
    w->video_pending = 1;
    w->video_eof = 0;
    w->video_paused = 0;
    w->video_pts0_set = 0;
    w->video_start_seg = start_seg;
    w->video_base_s = vcl_segment_start(w->video_pl, start_seg);

    /* decoder_out_fd is BLOCKING only for the frame DATA read below; the tag
     * byte and header are read with a temporary restore of non-blocking so
     * the event loop never blocks waiting for the decoder. Frame data reads
     * are blocking (POLLIN guaranteed data is available). */
    int flags = fcntl(out_fd, F_GETFL, 0);
    if (flags >= 0) fcntl(out_fd, F_SETFL, flags | O_NONBLOCK);

    w->video_evfd = eventfd(0, EFD_NONBLOCK);
    if (w->video_evfd < 0
        || pthread_create(&w->video_thread, NULL, video_feeder_thread, w) != 0) {
        w->video_thread = 0;
        video_pipeline_down(w);
        return -1;
    }
    return 0;
}

/* Seeks to t seconds: the segment containing t is where the feeder restarts (segment
 * granularity, spec/video_controls.md). The last frame stays on screen meanwhile. */
void video_seek_to(browser_window *w, double t) {
    if (w == NULL || w->video_pl == NULL || w->video_total_s <= 0.0) return;
    size_t seg = vcl_segment_at(w->video_pl, t, NULL);
    video_pipeline_down(w);
    if (video_pipeline_up(w, seg) != 0) video_stop(w);
}

/* Current playback position, seconds. */
double video_position_s(const browser_window *w) {
    if (!w->video_pts0_set) return w->video_base_s;
    return vcl_position(w->video_base_s, w->video_pts0_us, w->video_pts_us, w->video_total_s);
}

/* Pause stops reading the decoder (backpressure stalls decoder and feeder) and drops the
 * audio sink; resume re-anchors the pacer so the next frame is due now, not "late". */
void video_toggle_pause(browser_window *w) {
    if (w == NULL || !w->video_active) return;
    w->video_paused = !w->video_paused;
    if (w->video_paused) {
        audio_stop(w);
    } else {
        memset(&w->video_pacer, 0, sizeof w->video_pacer);
        w->video_due_ms = 0;
    }
}

/* Feeder thread: downloads every TS segment and writes them to the decoder
 * pipe. Runs detached from the Wayland event loop — the main thread never
 * blocks on HTTP for video. Signals video_evfd after each segment so the
 * event loop drains frames and redraws. Checks video_active at the top of
 * each segment loop so a video_stop() in the main thread (which sets it to 0
 * then calls pthread_join) causes an orderly exit. */
static void *video_feeder_thread(void *arg) {
    browser_window *w = (browser_window *)arg;
    if (w == NULL || w->video_pl == NULL || w->video_base_url == NULL) {
        if (w != NULL) w->video_eof = 1;
        return NULL;
    }
    signal(SIGPIPE, SIG_IGN);
    size_t total = w->video_pl->count;

    fprintf(stderr, "feeder: starting total=%zu base=%s\n", total, w->video_base_url ? w->video_base_url : "NULL");
    for (size_t i = w->video_start_seg; i < total; i++) {
        if (!w->video_active) { fprintf(stderr, "feeder: cancelled at seg %zu\n", i); break; }

        char abs_url[4096];
        size_t n = hls_resolve_url(w->video_base_url,
                                    w->video_pl->segments[i].url,
                                    abs_url, sizeof abs_url);
        if (n == 0) { fprintf(stderr, "feeder: seg %zu resolve failed\n", i); continue; }

        /* A segment that is not media (a CDN node's 500 page) never reaches the decoder: one
         * error body killed avformat_open_input and the whole playback. Retry once, then skip
         * it like hls.js does (spec/hls.md). */
        sf_response resp;
        memset(&resp, 0, sizeof resp);
        long off = -1;
        for (int attempt = 0; attempt < 2 && off < 0 && w->video_active; ++attempt) {
            if (attempt > 0) sf_response_free(&resp);
            sf_status fs = video_fetch_ex(abs_url, w, &resp, 1);
            off = (fs == SF_OK) ? hls_segment_payload(resp.http_code, (const unsigned char *)resp.body,
                                                      resp.body_len)
                                : -1;
            if (off < 0)
                fprintf(stderr, "feeder: seg %zu rejected status=%d http=%ld len=%zu\n",
                        i, (int)fs, resp.http_code, resp.body_len);
        }
        /* Then the same path on the sibling hosts the playlist itself declared (a dead CDN
         * node: jkanime's cdn4/cdn6 answer 500 to everything). */
        for (size_t m = 0; m < HLS_MAX_MIRRORS && off < 0 && w->video_active; ++m) {
            char mirror[4096];
            if (hls_mirror_url(w->video_pl, abs_url, m, mirror, sizeof mirror) == 0) break;
            sf_response_free(&resp);
            sf_status fs = video_fetch_ex(mirror, w, &resp, 1);
            off = (fs == SF_OK) ? hls_segment_payload(resp.http_code, (const unsigned char *)resp.body,
                                                      resp.body_len)
                                : -1;
            fprintf(stderr, "feeder: seg %zu mirror %zu http=%ld %s\n", i, m, resp.http_code,
                    off >= 0 ? "ok" : "rejected");
        }
        if (off < 0) { sf_response_free(&resp); continue; }

        uint8_t cmd = MD_DECODE;
        size_t slen = resp.body_len - (size_t)off;
        v_write(w->decoder_cmd_fd, &cmd, 1);
        v_write(w->decoder_cmd_fd, &slen, sizeof slen);
        v_write(w->decoder_cmd_fd, (const uint8_t *)resp.body + off, slen);
        sf_response_free(&resp);

        uint64_t one = 1;
        ssize_t wr = write(w->video_evfd, &one, sizeof one);
        (void)wr;
    }

    if (w->video_active) {
        uint8_t f = MD_FLUSH;
        v_write(w->decoder_cmd_fd, &f, 1);
        w->video_eof = 1;
        uint64_t one = 1;
        ssize_t wr = write(w->video_evfd, &one, sizeof one);
        (void)wr;
    }
    return NULL;
}

/* In fullscreen mode the video occupies the entire viewport (titlebar excluded
 * when CSD is active); otherwise the rect stays the element's box. */
static void video_draw_rect(const browser_window *w, double *x, double *y,
                            double *wd, double *h) {
    if (!w->fullscreen) return;
    *x = 0.0;
    *y = w->use_csd ? CHL_TABBAR_H : 0.0;
    *wd = (double)w->width - UI_SCROLLBAR_W;
    *h = (double)w->height - *y;
}

/* Blits the current decoded frame aspect-fitted and centred in the rect; 0 when
 * no frame is available yet (the caller paints its placeholder). Shared by the
 * <video> row and a live frame box hosting the playback (spec/video_pick.md). */
/* Records the painted video rect in window coordinates (the space the pointer reports)
 * and draws the player bar there: always while paused, under the pointer while playing.
 * Painting in device space keeps the bar the size the hit-test computes at any zoom. */
static void paint_video_controls(cairo_t *cr, browser_window *w,
                                 double x, double y, double wd, double h) {
    /* Only the VISIBLE part of the box: an ancestor's overflow clip can hide its left
     * edge, and a bar under that clip would have no reachable button. */
    double cx0, cy0, cx1, cy1;
    cairo_clip_extents(cr, &cx0, &cy0, &cx1, &cy1);
    double x0 = fmax(x, cx0), y0 = fmax(y, cy0), x1 = fmin(x + wd, cx1), y1 = fmin(y + h, cy1);
    if (x1 <= x0 || y1 <= y0) return;
    cairo_user_to_device(cr, &x0, &y0);
    cairo_user_to_device(cr, &x1, &y1);
    w->video_rect = (vcl_rect){ fmin(x0, x1), fmin(y0, y1), fabs(x1 - x0), fabs(y1 - y0) };
    w->video_rect_ok = 1;
    int hover = vcl_hit(NULL, &w->video_rect, w->ptr_x, w->ptr_y, NULL) != VCL_HIT_NONE;
    if (!w->video_paused && !hover) return;
    vcl_geom g;
    if (!vcl_layout(w->video_rect.x, w->video_rect.y, w->video_rect.w, w->video_rect.h, &g))
        return;
    cairo_save(cr);
    cairo_identity_matrix(cr);
    cairo_reset_clip(cr);
    bui_paint_video_bar(cr, &g, w->video_paused, video_position_s(w), w->video_total_s);
    cairo_restore(cr);
}

int blit_video_frame(cairo_t *cr, browser_window *w,
                            double x, double y, double wd, double h) {
    if (!w->video_active || w->video_frame == NULL || w->video_w <= 0 || w->video_h <= 0
        || wd <= 0.0 || h <= 0.0) return 0;
    cairo_surface_t *surf = cairo_image_surface_create_for_data(
        w->video_frame, CAIRO_FORMAT_ARGB32, w->video_w, w->video_h, w->video_w * 4);
    if (cairo_surface_status(surf) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(surf);
        return 0;
    }
    double sx = wd / (double)w->video_w, sy = h / (double)w->video_h;
    double scale = (sx < sy) ? sx : sy;
    double dw = (double)w->video_w * scale, dh = (double)w->video_h * scale;
    cairo_save(cr);
    cairo_rectangle(cr, x, y, wd, h);
    cairo_clip(cr);
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);
    cairo_paint(cr);
    cairo_translate(cr, x + (wd - dw) / 2.0, y + (h - dh) / 2.0);
    cairo_scale(cr, scale, scale);
    cairo_set_source_surface(cr, surf, 0.0, 0.0);
    cairo_paint(cr);
    cairo_restore(cr);
    cairo_surface_destroy(surf);
    paint_video_controls(cr, w, x, y, wd, h);
    return 1;
}

 void paint_video_row(cairo_t *cr, browser_window *w, const rd_block *blk,
                                double left, double ry, double content_w, double row_h) {
     const ui_theme *th = &w->theme;
     double pad = 4.0;

     double draw_left = left, draw_top = ry, draw_w = content_w, draw_h = row_h;
     video_draw_rect(w, &draw_left, &draw_top, &draw_w, &draw_h);
     if (blit_video_frame(cr, w, draw_left, draw_top, draw_w, draw_h)) return;

     /* Poster image: if a poster_src exists and its decoded image is available,
      * draw it as the background, aspect-fitted and centered. Otherwise fall
      * through to the plain placeholder background. */
     int drew_poster = 0;
     if (blk->poster_src != NULL) {
         const ui_image *pi = find_image(w, blk->poster_src);
         if (pi != NULL && pi->surface != NULL && pi->nat_w > 0 && pi->nat_h > 0) {
             double scale_x = draw_w / (double)pi->nat_w;
             double scale_y = draw_h / (double)pi->nat_h;
             double scale = (scale_x < scale_y) ? scale_x : scale_y;
             double dw = (double)pi->nat_w * scale;
             double dh = (double)pi->nat_h * scale;
             double dx = draw_left + (draw_w - dw) / 2.0;
             double dy = draw_top + (draw_h - dh) / 2.0;
             cairo_save(cr);
             cairo_rectangle(cr, draw_left, draw_top, draw_w, draw_h);
             cairo_clip(cr);
             set_rgb(cr, th->image_box);
             cairo_paint(cr);
             cairo_translate(cr, dx, dy);
             cairo_scale(cr, scale, scale);
             cairo_set_source_surface(cr, pi->surface, 0.0, 0.0);
             cairo_paint(cr);
             cairo_restore(cr);
             drew_poster = 1;
         }
     }

     if (!drew_poster) {
         /* Placeholder background */
         set_rgb(cr, th->image_box);
         cairo_set_line_width(cr, 1.0);
         cairo_rectangle(cr, draw_left, draw_top, draw_w, draw_h);
         cairo_fill_preserve(cr);
         set_rgb(cr, th->input_border);
         cairo_stroke(cr);
     }

     /* Play button icon (triangle) */
     double cx = draw_left + draw_w / 2.0;
     double cy = draw_top + draw_h / 2.0;
     double size = (draw_h < draw_w ? draw_h : draw_w) * 0.3;
     if (size > 48.0) size = 48.0;
     if (size < 12.0) size = 12.0;
     set_rgb(cr, th->chrome_text);
     cairo_move_to(cr, cx - size * 0.4, cy - size * 0.5);
     cairo_line_to(cr, cx - size * 0.4, cy + size * 0.5);
     cairo_line_to(cr, cx + size * 0.5, cy);
     cairo_close_path(cr);
     cairo_fill(cr);

     /* No label: the URL is not page content (no engine string enters the page, CLAUDE.md
      * 7.2), and a <video>'s fallback content is not rendered by a browser that plays it. */
     (void)pad;
 }

/* Free space left on a row's LINE BOX after its last fragment, or a negative/zero
 * value when the line is full. The line box of a flex/grid cell or float band is
 * the item's own column (bg_w) -- NOT the page's content width: centering "g2" in
 * a grid cell must center it in the cell, not in the remaining page width. bg_w is
 * set only by layout_container/the float band path, so a plain flow row (bg_w == 0)
 * keeps the full-width behaviour. Shared by the align and justify helpers. */
double row_line_slack(const rc_layout *L, const rc_row *r, double content_w) {
    if (r->count == 0 || r->first + r->count > L->nfrag) return 0.0;
    const rc_frag *last = &L->frags[r->first + r->count - 1];
    double line_w = last->x + last->width;
    double avail = (r->bg_w > 0.0) ? r->bg_w : (content_w - r->x_off);
    return avail - line_w;
}
