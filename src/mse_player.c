/*
 * mse_player -- MediaSource playback on the trusted side (spec/mse.md). See include/mse_player.h.
 *
 * Each SourceBuffer of a player has one decoder process and two threads: the feeder copies stored
 * segments into the decoder, the reader takes pictures and sound out of it. Both stop when the
 * decoder is killed (its pipes break) and `stop` is set. One mutex guards the whole hub; nobody
 * holds it across pipe I/O or a join.
 */
#define _GNU_SOURCE
#include "mse_player.h"

#include <pthread.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "audio_sink.h"
#include "media_decoder.h"
#include "util.h"

#define PICS            4              /* decoded pictures waiting per track */
#define AUDIO_LEAD_US   180000         /* how early a PCM block is handed to the sound server */
#define RESUME_US       400000         /* data wanted ahead before a stalled clock restarts */
#define POLL_MS         15
#define MAX_PCM         ((size_t)(1u << 22))
#define MAX_PIC_BYTES   ((size_t)8192 * 8192 * 4)

typedef struct pic { int64_t pts; int w, h; uint8_t *argb; } pic;

typedef struct player player;
typedef struct track {
    player   *pl;
    int       used, video;
    mst_store st;
    /* pipeline */
    int       up, stop, broken;
    pid_t     pid;
    int       out_fd, cmd_fd;
    pthread_t feeder, reader;
    int64_t   feed_us;                 /* the feeder wants the segment presenting this */
    int64_t   from_us;                 /* what precedes it is decoded but not shown (seek) */
    int64_t   last_us;                 /* newest time handed on: a re-fed overlap is not repeated */
    int       drained;                 /* the decoder emitted all it was given (end of stream) */
    int       ready;                   /* a picture or sound at or after from_us exists */
    pic       q[PICS];
    int       nq;
    aus_sink  sink;                    /* the reader's, except while the pipeline is down */
} track;

struct player {
    msp_hub *hub;
    int      used, node;
    track    t[MW_MAX_SB];
    int      want, running, waiting, eos, ended, seeking;
    int64_t  base_us;                  /* clock value at base_ns */
    uint64_t base_ns;
    int      rate, volume;             /* per mille */
    pic      cur;
    int      fresh;                    /* cur was never painted */
};

struct msp_hub {
    pthread_mutex_t mu;
    pthread_cond_t  cv;                /* anything changed */
    unsigned        size_serial;       /* a painted picture changed size, came or went */
    aus_sink        pcm[MW_MAX_PLAYERS];   /* Web Audio streams; a request's thread, under mu */
    int             audio, refs;
    int             dead;              /* msp_stop ran */
    int             busy;              /* a request is being served (it may drop the mutex) */
    player          p[MW_MAX_PLAYERS];
};

static uint64_t now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
}

/* --- clock (mutex held) --- */

static int64_t raw_pos(const player *p, uint64_t t) {
    if (!p->running || t <= p->base_ns) return p->base_us;
    uint64_t us = (t - p->base_ns) / 1000u;
    int64_t v = p->base_us + (int64_t)(us * (uint64_t)p->rate / MW_RATE_ONE);
    return v > MW_MAX_TIME_US ? MW_MAX_TIME_US : v;
}

static void set_pos(player *p, int64_t us, uint64_t t) { p->base_us = us; p->base_ns = t; }

static void run(player *p, int on, uint64_t t) {
    set_pos(p, raw_pos(p, t), t);
    if (p->running == on) return;
    p->running = on;
    pthread_cond_broadcast(&p->hub->cv);
}

/* Where playback from pos must stop for lack of data: the nearest end of a buffered range. An
 * ended stream lasts until its longest track. -1 = some track has nothing at pos. */
static int64_t data_end(const player *p, int64_t pos) {
    int64_t near = INT64_MAX, far = -1;
    int any = 0;
    for (int i = 0; i < MW_MAX_SB; ++i) {
        const track *k = &p->t[i];
        if (!k->used) continue;
        any = 1;
        mst_range r[MW_MAX_RANGES];
        size_t n = mst_ranges(&k->st, r, MW_MAX_RANGES);
        int64_t end = -1;
        for (size_t j = 0; j < n; ++j)
            if (pos >= r[j].start_us - MST_GAP_US && pos < r[j].end_us) end = r[j].end_us;
        if (n > 0 && r[n - 1].end_us > far) far = r[n - 1].end_us;
        if (end < 0 && p->eos && n > 0 && pos >= r[n - 1].end_us) continue;   /* this track is over */
        if (end < near) near = end;
    }
    if (!any) return -1;
    if (p->eos && (near == INT64_MAX || near >= 0)) return far;
    return near == INT64_MAX ? -1 : near;
}

static int tracks_ready(const player *p) {
    for (int i = 0; i < MW_MAX_SB; ++i)
        if (p->t[i].used && !p->t[i].ready && !p->t[i].drained && !p->t[i].broken) return 0;
    return 1;
}

static void pic_free(pic *c) { free(c->argb); memset(c, 0, sizeof *c); }

static void show(player *p, track *k) {
    if (p->cur.w != k->q[0].w || p->cur.h != k->q[0].h) p->hub->size_serial++;
    pic_free(&p->cur);
    p->cur = k->q[0];
    memmove(k->q, k->q + 1, (size_t)(--k->nq) * sizeof k->q[0]);
    p->fresh = 1;
    pthread_cond_broadcast(&p->hub->cv);
}

/* Brings the clock, the states and the picture to t. */
static void step(player *p, uint64_t t) {
    int64_t pos = raw_pos(p, t), end = data_end(p, pos);
    if (p->running && end >= 0 && pos >= end) {
        run(p, 0, t);
        set_pos(p, end, t);
        pos = end;
        if (p->eos) { p->ended = 1; p->want = 0; }
    } else if (p->running && end < 0) {
        run(p, 0, t);
    }
    if (p->eos && p->want && !p->running && end >= 0 && pos >= end) { p->ended = 1; p->want = 0; }
    int has = end >= 0 && tracks_ready(p) && (p->eos || end - pos >= (p->waiting ? RESUME_US : 1));
    if (p->seeking && end >= 0 && tracks_ready(p)) p->seeking = 0;
    if (p->want && !p->running && has) { run(p, 1, t); p->waiting = 0; }
    if (p->want && !p->running) p->waiting = 1;
    if (!p->want) p->waiting = 0;
    for (int i = 0; i < MW_MAX_SB; ++i) {
        track *k = &p->t[i];
        if (!k->used || !k->video) continue;
        while (k->nq > 1 && k->q[1].pts <= pos) {
            pic_free(&k->q[0]);
            memmove(k->q, k->q + 1, (size_t)(--k->nq) * sizeof k->q[0]);
            pthread_cond_broadcast(&p->hub->cv);
        }
        /* The first picture after a seek is shown even if the clock is a little before it. */
        if (k->nq > 0 && (k->q[0].pts <= pos || (p->cur.argb == NULL && k->q[0].pts - pos <= MST_GAP_US))) show(p, k);
    }
}

/* --- the two threads of a track --- */

static void wait_ms(msp_hub *h, int ms) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ts.tv_nsec += (long)ms * 1000000L;
    while (ts.tv_nsec >= 1000000000L) { ts.tv_nsec -= 1000000000L; ts.tv_sec++; }
    pthread_cond_timedwait(&h->cv, &h->mu, &ts);
}

static int put(int fd, uint8_t cmd, const void *p, size_t n) {
    return write_full(fd, &cmd, 1) == 0 && (n == 0 || write_full(fd, p, n) == 0) ? 0 : -1;
}

static void *feeder_main(void *arg) {
    track *k = (track *)arg;
    msp_hub *h = k->pl->hub;
    int64_t fed_offset = 0;
    uint32_t fed_init = 0;
    int first = 1, flushed = 0;
    sigset_t pipe_sig;                         /* a killed decoder is EPIPE here, not a signal */
    sigemptyset(&pipe_sig);
    sigaddset(&pipe_sig, SIGPIPE);
    pthread_sigmask(SIG_BLOCK, &pipe_sig, NULL);
    pthread_mutex_lock(&h->mu);
    while (!k->stop) {
        long i = mst_find(&k->st, k->feed_us);
        if (i < 0) {
            /* Past the last segment of an ended stream: the codecs hand out what they hold. */
            if (k->pl->eos && !flushed && !first
                && (k->st.n == 0 || k->feed_us >= k->st.seg[k->st.n - 1].end_us)) {
                flushed = 1;
                pthread_mutex_unlock(&h->mu);
                int bad = put(k->cmd_fd, MD_FLUSH, NULL, 0);
                pthread_mutex_lock(&h->mu);
                if (bad) break;
                continue;
            }
            pthread_cond_wait(&h->cv, &h->mu);
            continue;
        }
        const mst_seg *g = &k->st.seg[i];
        static const mst_init NONE;
        const mst_init *in = g->init == MST_NO_INIT ? &NONE : &k->st.init[g->init];
        uint8_t only = g->init != MST_NO_INIT ? 0 : k->video ? 1 : 2;
        size_t len = in->len + g->len;             /* both bounded by the store's quota */
        uint8_t *b = (uint8_t *)malloc(len);
        if (b == NULL) break;
        if (in->len > 0) memcpy(b, in->d, in->len);
        memcpy(b + in->len, g->d, g->len);
        int fresh = !first && (g->init != fed_init || flushed);
        int shift = first ? g->offset_us != 0 : g->offset_us != fed_offset;
        fed_init = g->init;
        fed_offset = g->offset_us;
        first = 0;
        flushed = 0;
        k->feed_us = g->end_us;
        pthread_mutex_unlock(&h->mu);
        int bad = (fresh && put(k->cmd_fd, MD_NEW_STREAM, NULL, 0) != 0)
               || (only != 0 && put(k->cmd_fd, MD_ONLY, &only, sizeof only) != 0)
               || (shift && put(k->cmd_fd, MD_OFFSET, &fed_offset, sizeof fed_offset) != 0)
               || put(k->cmd_fd, MD_DECODE, &len, sizeof len) != 0
               || write_full(k->cmd_fd, b, len) != 0;
        free(b);
        pthread_mutex_lock(&h->mu);
        if (bad) break;
    }
    pthread_mutex_unlock(&h->mu);
    return NULL;
}

static void scale_pcm(uint8_t *b, size_t len, int volume) {
    if (volume == MW_RATE_ONE) return;
    for (size_t i = 0; i + 1 < len; i += 2) {
        int16_t v;
        memcpy(&v, b + i, 2);
        v = (int16_t)((int)v * volume / MW_RATE_ONE);
        memcpy(b + i, &v, 2);
    }
}

/* Holds one block of sound until the clock is about to reach it, then plays it. */
static void play_pcm(track *k, int64_t pts, uint8_t *b, size_t len, int rate, int ch) {
    player *p = k->pl;
    msp_hub *h = p->hub;
    int64_t dur = (int64_t)(len / 2u / (size_t)ch) * 1000000 / rate;
    pthread_mutex_lock(&h->mu);
    if (pts + dur <= k->from_us || pts <= k->last_us) { pthread_mutex_unlock(&h->mu); return; }
    k->last_us = pts;
    if (!k->ready) { k->ready = 1; pthread_cond_broadcast(&h->cv); }
    for (;;) {
        if (k->stop) { pthread_mutex_unlock(&h->mu); return; }
        uint64_t t = now_ns();
        int64_t ahead = pts - raw_pos(p, t);
        if (p->running && ahead <= AUDIO_LEAD_US) break;
        if (!p->running && k->sink.pid != 0) {       /* paused or stalled: silence now */
            pthread_mutex_unlock(&h->mu);
            aus_stop(&k->sink);
            pthread_mutex_lock(&h->mu);
            k->sink.retry_ms = 0;
            continue;
        }
        if (p->running) wait_ms(h, (int)((ahead - AUDIO_LEAD_US) / 1000) + 1);
        else pthread_cond_wait(&h->cv, &h->mu);
    }
    int vol = p->volume, plays = h->audio && vol > 0 && p->rate == MW_RATE_ONE
                              && pts + dur > raw_pos(p, now_ns());
    pthread_mutex_unlock(&h->mu);
    if (!plays) return;
    scale_pcm(b, len, vol);
    aus_play(&k->sink, b, len, rate, ch, now_ns() / 1000000u);
}

/* Queues a decoded picture, waiting for room; frees it when it will never be shown. */
static void queue_pic(track *k, pic c) {
    msp_hub *h = k->pl->hub;
    pthread_mutex_lock(&h->mu);
    while (k->nq == PICS && !k->stop) pthread_cond_wait(&h->cv, &h->mu);
    if (k->stop || c.pts < k->from_us || c.pts <= k->last_us) {
        pthread_mutex_unlock(&h->mu);
        free(c.argb);
        return;
    }
    k->q[k->nq++] = c;
    k->last_us = c.pts;
    k->ready = 1;
    pthread_cond_broadcast(&h->cv);
    pthread_mutex_unlock(&h->mu);
}

#define GET(v) (read_full(k->out_fd, &(v), sizeof (v)) == 0)

/* One decoder message; -1 ends the thread. */
static int read_msg(track *k) {
    uint8_t tag;
    int64_t pts;
    int32_t a, b, c, d;
    size_t len;
    if (!GET(tag)) return -1;
    switch (tag) {
        case MD_STREAM_INFO: return GET(a) && GET(b) && GET(c) && GET(d) ? 0 : -1;
        case MD_FRAME: {
            if (!GET(pts) || !GET(a) || !GET(b) || !GET(len)) return -1;
            if (a <= 0 || b <= 0 || len > MAX_PIC_BYTES || len != (size_t)a * (size_t)b * 4u) return -1;
            uint8_t *px = (uint8_t *)malloc(len);
            if (px == NULL || read_full(k->out_fd, px, len) != 0) { free(px); return -1; }
            queue_pic(k, (pic){ pts, a, b, px });
            return 0;
        }
        case MD_AUDIO_FRAME: {
            if (!GET(pts) || !GET(a) || !GET(b) || !GET(len)) return -1;
            if (a <= 0 || b <= 0 || len == 0 || len > MAX_PCM) return -1;
            uint8_t *pcm = (uint8_t *)malloc(len);
            if (pcm == NULL || read_full(k->out_fd, pcm, len) != 0) { free(pcm); return -1; }
            play_pcm(k, pts, pcm, len, a, b);
            free(pcm);
            return 0;
        }
        case MD_ERROR: {
            char msg[256];
            return GET(len) && len < sizeof msg && read_full(k->out_fd, msg, len) == 0 ? 0 : -1;
        }
        case MD_EOS:
            pthread_mutex_lock(&k->pl->hub->mu);
            k->drained = 1;
            pthread_cond_broadcast(&k->pl->hub->cv);
            pthread_mutex_unlock(&k->pl->hub->mu);
            return 0;
        default: return -1;
    }
}

static void *reader_main(void *arg) {
    track *k = (track *)arg;
    while (read_msg(k) == 0) { }
    pthread_mutex_lock(&k->pl->hub->mu);
    if (!k->stop) k->broken = 1;
    pthread_cond_broadcast(&k->pl->hub->cv);
    pthread_mutex_unlock(&k->pl->hub->mu);
    return NULL;
}

/* --- pipeline up / down (mutex held on entry and exit, released around joins) --- */

static void track_down(track *k) {
    msp_hub *h = k->pl->hub;
    if (k->up) {
        k->stop = 1;
        pthread_cond_broadcast(&h->cv);
        pthread_mutex_unlock(&h->mu);
        kill(k->pid, SIGKILL);                     /* breaks both pipes: no thread stays blocked */
        pthread_join(k->feeder, NULL);
        pthread_join(k->reader, NULL);
        waitpid(k->pid, NULL, 0);
        close(k->out_fd);
        close(k->cmd_fd);
        aus_stop(&k->sink);
        k->sink.retry_ms = 0;
        pthread_mutex_lock(&h->mu);
        k->up = 0;
    }
    for (int i = 0; i < k->nq; ++i) pic_free(&k->q[i]);
    k->nq = 0;
    k->stop = k->broken = k->drained = k->ready = 0;
}

static void track_up(track *k, int64_t from_us) {
    k->from_us = k->feed_us = from_us;
    k->last_us = INT64_MIN;
    if (media_decoder_spawn(&k->pid, &k->out_fd, &k->cmd_fd) != 0) { k->broken = 1; return; }
    if (pthread_create(&k->reader, NULL, reader_main, k) != 0) goto fail;
    if (pthread_create(&k->feeder, NULL, feeder_main, k) != 0) {
        k->stop = 1;
        pthread_mutex_unlock(&k->pl->hub->mu);
        kill(k->pid, SIGKILL);
        pthread_join(k->reader, NULL);
        pthread_mutex_lock(&k->pl->hub->mu);
        k->stop = 0;
        goto fail;
    }
    k->up = 1;
    return;
fail:
    kill(k->pid, SIGKILL);
    waitpid(k->pid, NULL, 0);
    close(k->out_fd);
    close(k->cmd_fd);
    k->broken = 1;
}

static void seek(player *p, int64_t us) {
    for (int i = 0; i < MW_MAX_SB; ++i) if (p->t[i].used) track_down(&p->t[i]);
    run(p, 0, now_ns());
    set_pos(p, us, now_ns());
    p->seeking = 1;
    p->ended = p->waiting = 0;
    for (int i = 0; i < MW_MAX_SB; ++i)
        if (p->t[i].used && p->t[i].st.n > 0) track_up(&p->t[i], us);
}

static void player_close(player *p) {
    for (int i = 0; i < MW_MAX_SB; ++i) {
        if (!p->t[i].used) continue;
        track_down(&p->t[i]);
        mst_close(&p->t[i].st);
    }
    if (p->cur.argb != NULL) p->hub->size_serial++;
    pic_free(&p->cur);
    msp_hub *h = p->hub;
    memset(p, 0, sizeof *p);
    p->hub = h;
}

/* --- requests --- */

static void player_open(player *p, int node) {
    player_close(p);
    p->used = 1;
    p->node = node;
    p->rate = p->volume = MW_RATE_ONE;
}

static int store(player *p, track *k, const mw_req *q) {
    if (q->op == MW_INIT) return (int)mst_set_init(&k->st, q->bytes, q->len);
    if (q->op == MW_FILE) {                      /* it replaces everything: nothing may be reading it */
        track_down(k);
        k->st.max_bytes = MW_MAX_FILE;
    }
    mst_status st = q->op == MW_FILE ? mst_set_file(&k->st, q->a, q->bytes, q->len)
                                     : mst_add(&k->st, q->a, q->b, q->c, q->bytes, q->len);
    if (st == MST_OK && !k->up && !k->broken) track_up(k, raw_pos(p, now_ns()));
    return (int)st;
}

/* Mutex held (and released for a while by anything that takes a pipeline down). */
static void serve(msp_hub *h, const mw_req *q, mw_rep *rep) {
    if (q->op == MW_PCM || q->op == MW_HUSH) {
        aus_sink *s = &h->pcm[q->player];
        rep->status = 0;
        if (q->op == MW_HUSH) aus_stop(s);
        else if (h->audio) aus_play(s, q->bytes, q->len, (int)q->a, (int)q->b, now_ns() / 1000000u);
        return;
    }
    player *p = &h->p[q->player];
    track *k = &p->t[q->sb];
    if (q->op == MW_OPEN) player_open(p, (int)q->a);
    int needs_sb = q->op == MW_DROP_SB || q->op == MW_INIT || q->op == MW_MEDIA || q->op == MW_FILE || q->op == MW_REMOVE;
    if (!p->used || (needs_sb && !k->used)) return;
    rep->status = 0;
    switch (q->op) {
        case MW_CLOSE: player_close(p); break;
        case MW_ADD_SB:
            if (k->used) { rep->status = MST_ERR_ARG; break; }
            memset(k, 0, sizeof *k);
            k->pl = p;
            k->used = 1;
            k->video = q->a == 1;
            aus_init(&k->sink, AUS_PIPE_LIVE);
            mst_open(&k->st, k->video ? MST_MAX_BYTES_VIDEO : MST_MAX_BYTES_AUDIO);
            break;
        case MW_DROP_SB:
            track_down(k);
            mst_close(&k->st);
            memset(k, 0, sizeof *k);
            break;
        case MW_INIT:
        case MW_FILE:
        case MW_MEDIA:  rep->status = store(p, k, q); break;
        case MW_REMOVE: mst_remove(&k->st, q->a, q->b); break;
        case MW_PLAY:   p->want = 1; p->ended = 0; break;
        case MW_PAUSE:  p->want = 0; run(p, 0, now_ns()); break;
        case MW_SEEK:   seek(p, q->a); break;
        case MW_EOS:    p->eos = (int)q->a; break;
        case MW_LEVEL:
            set_pos(p, raw_pos(p, now_ns()), now_ns());
            p->volume = (int)q->a;
            p->rate = (int)q->b;
            break;
        default: break;
    }
    pthread_cond_broadcast(&h->cv);
    if (p->used) {
        uint64_t t = now_ns();
        step(p, t);
        rep->pos_us = raw_pos(p, t);
        rep->flags = (p->running ? MW_F_PLAYING : 0u) | (p->waiting ? MW_F_WAITING : 0u)
                   | (p->ended ? MW_F_ENDED : 0u) | (p->seeking ? MW_F_SEEKING : 0u);
        if (k->used) {
            rep->bytes = k->st.bytes;
            rep->n = (uint32_t)mst_ranges(&k->st, rep->r, MW_MAX_RANGES);
        }
    }
}

void msp_request(msp_hub *h, const mw_req *q, mw_rep *rep) {
    memset(rep, 0, sizeof *rep);
    rep->status = -1;
    if (h == NULL || !mw_req_ok(q)) return;
    pthread_mutex_lock(&h->mu);
    if (!h->dead) { h->busy = 1; serve(h, q, rep); h->busy = 0; }
    pthread_cond_broadcast(&h->cv);
    pthread_mutex_unlock(&h->mu);
}

/* --- window side --- */

int msp_advance(msp_hub *h) {
    if (h == NULL) return 0;
    int paint = 0;
    uint64_t t = now_ns();
    pthread_mutex_lock(&h->mu);
    for (int i = 0; i < MW_MAX_PLAYERS; ++i) {
        player *p = &h->p[i];
        if (!p->used) continue;
        step(p, t);
        if (p->fresh) paint = 1;
        p->fresh = 0;
    }
    pthread_mutex_unlock(&h->mu);
    return paint;
}

int msp_next_ms(msp_hub *h) {
    if (h == NULL) return -1;
    int best = -1;
    uint64_t t = now_ns();
    pthread_mutex_lock(&h->mu);
    for (int i = 0; i < MW_MAX_PLAYERS; ++i) {
        const player *p = &h->p[i];
        if (!p->used) continue;
        int due = -1;
        if (p->want || p->seeking) due = POLL_MS;
        for (int j = 0; j < MW_MAX_SB; ++j) {
            const track *k = &p->t[j];
            if (!k->used || !k->video || k->nq == 0) continue;
            if (p->cur.argb == NULL) { due = 0; continue; }
            if (!p->running) continue;
            int64_t left = (k->q[0].pts - raw_pos(p, t)) / 1000;
            due = left <= 0 ? 0 : left > 1000 ? 1000 : (int)left + 1;
        }
        if (due >= 0 && (best < 0 || due < best)) best = due;
    }
    pthread_mutex_unlock(&h->mu);
    return best;
}

const uint8_t *msp_lock_frame(msp_hub *h, int node, int *w, int *h_px) {
    if (h == NULL || w == NULL || h_px == NULL) return NULL;
    pthread_mutex_lock(&h->mu);
    for (int i = 0; i < MW_MAX_PLAYERS; ++i) {
        const player *p = &h->p[i];
        if (!p->used || p->node != node || p->cur.argb == NULL) continue;
        *w = p->cur.w;
        *h_px = p->cur.h;
        return p->cur.argb;
    }
    pthread_mutex_unlock(&h->mu);
    return NULL;
}

int msp_video_size(msp_hub *h, int node, int *w, int *h_px) {
    if (msp_lock_frame(h, node, w, h_px) == NULL) return 0;
    msp_unlock_frame(h);
    return 1;
}

msp_state msp_get_state(msp_hub *h, int node) {
    msp_state s = { 0, 0, MW_RATE_ONE, 0.0, 0.0 };
    if (h == NULL) return s;
    pthread_mutex_lock(&h->mu);
    for (int i = 0; i < MW_MAX_PLAYERS && !s.known; ++i) {
        const player *p = &h->p[i];
        if (!p->used || p->node != node) continue;
        s.known = 1;
        s.playing = p->want;
        s.volume = p->volume;
        s.pos_s = (double)raw_pos(p, now_ns()) / 1e6;
        for (int j = 0; j < MW_MAX_SB; ++j) {
            mst_range r[MW_MAX_RANGES];
            size_t n = p->t[j].used ? mst_ranges(&p->t[j].st, r, MW_MAX_RANGES) : 0;
            if (n > 0 && (double)r[n - 1].end_us / 1e6 > s.total_s) s.total_s = (double)r[n - 1].end_us / 1e6;
        }
    }
    pthread_mutex_unlock(&h->mu);
    return s;
}

unsigned msp_size_serial(msp_hub *h) {
    if (h == NULL) return 0;
    pthread_mutex_lock(&h->mu);
    unsigned s = h->size_serial;
    pthread_mutex_unlock(&h->mu);
    return s;
}

void msp_unlock_frame(msp_hub *h) { if (h != NULL) pthread_mutex_unlock(&h->mu); }

msp_hub *msp_new(int audio) {
    msp_hub *h = (msp_hub *)calloc(1, sizeof *h);
    if (h == NULL) return NULL;
    pthread_condattr_t ca;
    pthread_condattr_init(&ca);
    pthread_condattr_setclock(&ca, CLOCK_MONOTONIC);
    pthread_mutex_init(&h->mu, NULL);
    pthread_cond_init(&h->cv, &ca);
    pthread_condattr_destroy(&ca);
    h->audio = audio != 0;
    h->refs = 1;
    for (int i = 0; i < MW_MAX_PLAYERS; ++i) { h->p[i].hub = h; aus_init(&h->pcm[i], AUS_PIPE_LIVE); }
    return h;
}

msp_hub *msp_ref(msp_hub *h) {
    if (h == NULL) return NULL;
    pthread_mutex_lock(&h->mu);
    h->refs++;
    pthread_mutex_unlock(&h->mu);
    return h;
}

/* A request in flight may be inside seek() with the mutex released: players close once it left. */
static void stop_locked(msp_hub *h) {
    h->dead = 1;
    while (h->busy) pthread_cond_wait(&h->cv, &h->mu);
    for (int i = 0; i < MW_MAX_PLAYERS; ++i) {
        if (h->p[i].used) player_close(&h->p[i]);
        aus_stop(&h->pcm[i]);
    }
}

void msp_stop(msp_hub *h) {
    if (h == NULL) return;
    pthread_mutex_lock(&h->mu);
    stop_locked(h);
    pthread_mutex_unlock(&h->mu);
}

void msp_unref(msp_hub *h) {
    if (h == NULL) return;
    pthread_mutex_lock(&h->mu);
    int last = --h->refs == 0;
    if (last) stop_locked(h);
    pthread_mutex_unlock(&h->mu);
    if (!last) return;
    pthread_cond_destroy(&h->cv);
    pthread_mutex_destroy(&h->mu);
    free(h);
}
