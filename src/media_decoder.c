/*
 * media_decoder — implementation using FFmpeg's safe C API.
 *
 * A separate sandboxed process that decodes MPEG-TS (H.264/H.265) segments
 * into raw ARGB frames. Communication is over two pipes; no shell, no popen,
 * no file I/O on untrusted paths.
 *
 * Architecture:
 *   Parent forks+execs this binary with --media-decoder <out_fd> <cmd_fd>.
 *   The decoder:
 *     1. Creates an AVFormatContext around an AVIOContext that reads from
 *        an in-memory buffer (the received TS segment).
 *     2. Finds the first video stream, opens its decoder.
 *     3. Reads packets, decodes frames, converts to ARGB via sws_scale.
 *     4. Sends each frame back to the parent over out_fd.
 *     5. Multiple MD_DECODE commands append segments; MD_FLUSH drains them.
 *
 * Sandbox: shared libraries are mapped at exec time; after that the decoder gets only
 * its pipes and non-executable memory: decoder_confine() below (spec/media_decoder.md,
 * Confinamiento).
 */

#define _POSIX_C_SOURCE 200809L

#include "media_decoder.h"
#include "media_convert.h"
#include "os_sandbox.h"
#include "util.h"

#include <errno.h>
#include <stdarg.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>


/* Sends an error response to the parent (non-fatal, stream continues). */
static void send_error(int fd, const char *msg) {
    uint8_t tag = MD_ERROR;
    size_t len = strlen(msg);
    write_full(fd, &tag, 1);
    write_full(fd, &len, sizeof len);
    write_full(fd, msg, len);
}

/* --- In-memory input with seek (MP4 needs it: its index points anywhere in the file) --- */

typedef struct mem_src { uint8_t *d; size_t len, pos; } mem_src;

static int mem_read(void *o, uint8_t *buf, int n) {
    mem_src *m = (mem_src *)o;
    size_t left = m->len - m->pos;
    if (left == 0 || n <= 0) return AVERROR_EOF;
    if ((size_t)n > left) n = (int)left;
    memcpy(buf, m->d + m->pos, (size_t)n);
    m->pos += (size_t)n;
    return n;
}

static int64_t mem_seek(void *o, int64_t off, int whence) {
    mem_src *m = (mem_src *)o;
    whence &= ~AVSEEK_FORCE;
    if (whence == AVSEEK_SIZE) return (int64_t)m->len;
    int64_t base = whence == SEEK_SET ? 0 : whence == SEEK_CUR ? (int64_t)m->pos
                 : whence == SEEK_END ? (int64_t)m->len : -1;
    if (base < 0 || off < -base || off > (int64_t)m->len - base) return -1;
    m->pos = (size_t)(base + off);
    return (int64_t)m->pos;
}

/* Frees what mem_open attached to a context (the copy and the AVIO); the context itself is the
 * caller's (avformat never frees a custom pb). */
static void mem_pb_free(AVIOContext *pb) {
    if (pb == NULL) return;
    mem_src *m = (mem_src *)pb->opaque;
    if (m != NULL) { free(m->d); free(m); }
    av_freep(&pb->buffer);
    avio_context_free(&pb);
}

static void mem_close(AVFormatContext **f) {
    if (f == NULL || *f == NULL) return;
    AVIOContext *pb = (*f)->pb;
    avformat_close_input(f);
    mem_pb_free(pb);
}

/* Opens an in-memory copy of data; NULL on failure (nothing leaks). */
static AVFormatContext *mem_open(const uint8_t *data, size_t len) {
    if (data == NULL || len == 0 || len > MD_MAX_SEGMENT_BYTES) return NULL;
    AVFormatContext *f = avformat_alloc_context();
    mem_src *m = (mem_src *)calloc(1, sizeof *m);
    unsigned char *buf = (unsigned char *)av_malloc(32768);
    if (m != NULL) m->d = (uint8_t *)malloc(len);
    if (f == NULL || m == NULL || m->d == NULL || buf == NULL) {
        avformat_free_context(f);
        if (m != NULL) free(m->d);
        free(m); av_free(buf);
        return NULL;
    }
    memcpy(m->d, data, len);
    m->len = len;
    AVIOContext *pb = avio_alloc_context(buf, 32768, 0, m, mem_read, NULL, mem_seek);
    if (pb == NULL) { avformat_free_context(f); free(m->d); free(m); av_free(buf); return NULL; }
    f->pb = pb;
    f->flags |= AVFMT_FLAG_CUSTOM_IO;
    if (avformat_open_input(&f, "", NULL, NULL) != 0) {   /* frees f, never a custom pb */
        mem_pb_free(pb);
        return NULL;
    }
    return f;
}

/* --- The decoder context (state lives across segments) --- */

typedef struct decoder_ctx {
    int out_fd;
    int stream_idx;          /* video stream index in the format context */
    int w, h;                /* video dimensions (valid after first MD_DECODE) */
    int stream_inited;       /* nonzero after first successful decode */
    int has_audio;           /* set during init */
    /* FFmpeg objects: created on first segment, reused for subsequent ones. */
    AVFormatContext *fmt_ctx;
    AVCodecContext  *video_codec_ctx;
    AVCodecContext  *audio_codec_ctx;
    AVFrame         *frame;  /* decoded frame (YUV) */
    uint8_t         *rgb;    /* converted picture: mcv_video_bytes(w, h) */
    AVFrame         *audio_frame; /* decoded audio frame */
    struct SwsContext *sws;  /* colour converter */
    AVPacket        *pkt;
    uint8_t          only;          /* MD_ONLY: 0 both */
    int64_t          pts_offset_us; /* running sum of segment durations */
    int              eos_sent;      /* have we sent MD_EOS after MD_FLUSH? */
    AVRational       vtb, atb;      /* time bases of the last segment (what a drain rescales by) */
    int64_t          shift_us;      /* MD_OFFSET; outlives the stream */
    /* Audio */
    int audio_stream_idx;
    int audio_sample_rate;
    int audio_channels;
} decoder_ctx;

/* Frees all FFmpeg objects inside ctx but NOT ctx itself. Zeros the struct. */
static void decoder_close(decoder_ctx *dc) {
    if (dc->sws) sws_freeContext(dc->sws);
    free(dc->rgb);
    av_frame_free(&dc->frame);
    av_frame_free(&dc->audio_frame);
    avcodec_free_context(&dc->video_codec_ctx);
    avcodec_free_context(&dc->audio_codec_ctx);
    mem_close(&dc->fmt_ctx);
    av_packet_free(&dc->pkt);
    memset(dc, 0, sizeof *dc);
    dc->stream_idx = -1;
    dc->audio_stream_idx = -1;
    dc->out_fd = -1;
}

/* Opens the picture codec of the stream decoder_init found (an audio-only stream has none). */
static int video_init(decoder_ctx *dc) {
    AVCodecParameters *vpar = dc->fmt_ctx->streams[dc->stream_idx]->codecpar;
    const AVCodec *vcodec = avcodec_find_decoder(vpar->codec_id);
    if (vcodec == NULL) { send_error(dc->out_fd, "unsupported video codec"); return -1; }
    dc->video_codec_ctx = avcodec_alloc_context3(vcodec);
    if (dc->video_codec_ctx == NULL) { send_error(dc->out_fd, "OOM video codec ctx"); return -1; }
    if (avcodec_parameters_to_context(dc->video_codec_ctx, vpar) < 0
        || avcodec_open2(dc->video_codec_ctx, vcodec, NULL) < 0) {
        send_error(dc->out_fd, "video codec init failed");
        return -1;
    }
    dc->w = dc->video_codec_ctx->width;
    dc->h = dc->video_codec_ctx->height;
    size_t bytes = mcv_video_bytes(dc->w, dc->h);
    if (bytes == 0) { send_error(dc->out_fd, "invalid video dimensions"); return -1; }
    dc->rgb = (uint8_t *)malloc(bytes);
    if (dc->rgb == NULL) { send_error(dc->out_fd, "OOM frames"); return -1; }
    return 0;
}

/* Initialises the decoder from the first TS segment bytes. The caller passes
 * the complete segment data so avformat can probe it. On success the
 * decoder context is ready for decode_segment calls. */
static int decoder_init(decoder_ctx *dc, const uint8_t *data, size_t len) {
    dc->fmt_ctx = mem_open(data, len);
    if (dc->fmt_ctx == NULL) { send_error(dc->out_fd, "open failed"); return -1; }

    if (avformat_find_stream_info(dc->fmt_ctx, NULL) < 0) {
        send_error(dc->out_fd, "avformat_find_stream_info failed");
        return -1;
    }

    /* Find video and audio streams. */
    dc->stream_idx = -1;
    dc->audio_stream_idx = -1;
    for (unsigned int i = 0; i < dc->fmt_ctx->nb_streams; ++i) {
        if (dc->fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO
            && dc->stream_idx < 0 && dc->only != 2)
            dc->stream_idx = (int)i;
        if (dc->fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO
            && dc->audio_stream_idx < 0 && dc->only != 1)
            dc->audio_stream_idx = (int)i;
    }
    if (dc->stream_idx < 0 && dc->audio_stream_idx < 0) {
        send_error(dc->out_fd, "no audio or video stream found");
        return -1;
    }
    dc->has_audio = (dc->audio_stream_idx >= 0) ? 1 : 0;

    if (dc->stream_idx >= 0 && video_init(dc) != 0) return -1;

    /* Open audio decoder, if present. */
    if (dc->audio_stream_idx >= 0) {
        AVCodecParameters *apar = dc->fmt_ctx->streams[dc->audio_stream_idx]->codecpar;
        const AVCodec *acodec = avcodec_find_decoder(apar->codec_id);
        if (acodec != NULL) {
            dc->audio_codec_ctx = avcodec_alloc_context3(acodec);
            if (dc->audio_codec_ctx != NULL
                && avcodec_parameters_to_context(dc->audio_codec_ctx, apar) == 0
                && avcodec_open2(dc->audio_codec_ctx, acodec, NULL) == 0) {
                dc->audio_sample_rate = dc->audio_codec_ctx->sample_rate;
                dc->audio_channels    = dc->audio_codec_ctx->ch_layout.nb_channels;
                if (dc->audio_sample_rate <= 0) dc->audio_sample_rate = 44100;
                if (dc->audio_channels <= 0)    dc->audio_channels = 2;
            }
        }
    }

    /* Allocate frames. */
    dc->frame       = av_frame_alloc();
    dc->audio_frame = av_frame_alloc();
    dc->pkt         = av_packet_alloc();
    if (dc->frame == NULL || dc->audio_frame == NULL || dc->pkt == NULL) {
        send_error(dc->out_fd, "OOM frames");
        return -1;
    }

    dc->stream_inited = 1;
    dc->pts_offset_us = 0;
    return 0;
}

/* Rescales a decoded frame's PTS to microseconds using the time base of the
 * stream it came from; frames without a PTS get the running fallback. */
static int64_t frame_pts_us(const AVFrame *f, AVRational tb, int64_t fallback) {
    if (f->pts == AV_NOPTS_VALUE) return fallback;
    return av_rescale_q(f->pts, tb, (AVRational){1, 1000000});
}

/* Hostile times must not overflow: the sum wraps in unsigned arithmetic. */
static int64_t shifted(int64_t pts_us, int64_t by_us) {
    return (int64_t)((uint64_t)pts_us + (uint64_t)by_us);
}

/* Converts the current dc->frame (YUV) to BGRA and sends it as MD_FRAME with
 * the given PTS in microseconds. */
static void send_video_frame(decoder_ctx *dc, int64_t pts_us) {
    pts_us = shifted(pts_us, dc->shift_us);
    if (mcv_video(&dc->sws, dc->frame, dc->rgb, dc->w, dc->h) != 0) return;
    uint8_t tag = MD_FRAME;
    int32_t w32 = (int32_t)dc->w, h32 = (int32_t)dc->h;
    size_t dlen = (size_t)dc->w * (size_t)dc->h * 4u;
    write_full(dc->out_fd, &tag, 1);
    write_full(dc->out_fd, &pts_us, sizeof pts_us);
    write_full(dc->out_fd, &w32, sizeof w32);
    write_full(dc->out_fd, &h32, sizeof h32);
    write_full(dc->out_fd, &dlen, sizeof dlen);
    write_full(dc->out_fd, dc->rgb, dlen);
}

/* Converts the current dc->audio_frame to interleaved S16LE PCM and sends it
 * as MD_AUDIO_FRAME with the given PTS in microseconds. Planar float (the
 * AAC decoder's native output) is converted; other formats emit silence of
 * the right duration so the audio clock stays continuous. */
static void send_audio_frame(decoder_ctx *dc, int64_t pts_us) {
    pts_us = shifted(pts_us, dc->shift_us);
    int rate = dc->audio_sample_rate > 0 ? dc->audio_sample_rate : 44100;
    int ch = dc->audio_channels > 0 ? dc->audio_channels : 2;
    size_t pcm_bytes = mcv_pcm_bytes(dc->audio_frame->nb_samples, ch);
    if (pcm_bytes == 0) return;
    uint8_t *pcm = (uint8_t *)malloc(pcm_bytes);
    if (pcm == NULL) return;
    mcv_audio(dc->audio_frame, pcm, ch);
    uint8_t tag = MD_AUDIO_FRAME;
    int32_t rate32 = (int32_t)rate;
    int32_t ch32 = (int32_t)ch;
    write_full(dc->out_fd, &tag, 1);
    write_full(dc->out_fd, &pts_us, sizeof pts_us);
    write_full(dc->out_fd, &rate32, sizeof rate32);
    write_full(dc->out_fd, &ch32, sizeof ch32);
    write_full(dc->out_fd, &pcm_bytes, sizeof pcm_bytes);
    write_full(dc->out_fd, pcm, pcm_bytes);
    free(pcm);
}

/* Decodes one segment of TS data and sends frames. Returns the number of
 * frames sent, or -1 on fatal error. */
static int decode_segment(decoder_ctx *dc, const uint8_t *data, size_t len) {
    if (!dc->stream_inited) {
        if (decoder_init(dc, data, len) != 0) return -1;
        /* Send MD_STREAM_INFO to parent. */
        uint8_t tag = MD_STREAM_INFO;
        int32_t codec = dc->video_codec_ctx != NULL ? (int32_t)dc->video_codec_ctx->codec_id : 0;
        int32_t w32 = (int32_t)dc->w, h32 = (int32_t)dc->h;
        int32_t ha32 = (int32_t)dc->has_audio;
        write_full(dc->out_fd, &tag, 1);
        write_full(dc->out_fd, &codec, sizeof codec);
        write_full(dc->out_fd, &w32, sizeof w32);
        write_full(dc->out_fd, &h32, sizeof h32);
        write_full(dc->out_fd, &ha32, sizeof ha32);
        /* v2: fall through and decode this same segment. v1 used the first
         * segment for the probe only, silently dropping its ~10 s of frames. */
    }

    /* We need to re-mux the segment into a new format context (each TS segment
     * is self-contained for HLS). We create a temporary AVFormatContext using
     * the same io buffer pattern. */
    AVFormatContext *seg_fmt = mem_open(data, len);
    if (seg_fmt == NULL) { send_error(dc->out_fd, "segment open failed"); return -1; }

    int nframes = 0;
    int seg_vstream = -1, seg_astream = -1;
    /* Find video and audio stream indices in this segment. */
    for (unsigned int i = 0; i < seg_fmt->nb_streams; ++i) {
        int t = seg_fmt->streams[i]->codecpar->codec_type;
        if (t == AVMEDIA_TYPE_VIDEO && seg_vstream < 0) seg_vstream = (int)i;
        if (t == AVMEDIA_TYPE_AUDIO && seg_astream < 0) seg_astream = (int)i;
    }
    if (dc->video_codec_ctx == NULL) seg_vstream = -1;   /* codecs the stream started without */
    if (dc->audio_codec_ctx == NULL) seg_astream = -1;
    if (seg_vstream < 0 && seg_astream < 0) {
        mem_close(&seg_fmt);
        return 0; /* nothing to play in this segment, not an error */
    }

    /* v2: PTS come from THIS segment's stream time bases. v1 applied the
     * first segment's time base to every later one, corrupting the clock as
     * soon as stream indices or time bases differed. */
    AVRational vtb = (seg_vstream >= 0) ? seg_fmt->streams[seg_vstream]->time_base
                                        : (AVRational){1, 1000000};
    AVRational atb = (seg_astream >= 0)
                     ? seg_fmt->streams[seg_astream]->time_base
                     : (AVRational){1, 1000000};

    dc->vtb = vtb;
    dc->atb = atb;

    /* Send queued packets through the persistent codec contexts. */
    while (av_read_frame(seg_fmt, dc->pkt) >= 0) {
        if (dc->pkt->stream_index == seg_vstream) {
            if (avcodec_send_packet(dc->video_codec_ctx, dc->pkt) < 0) {
                av_packet_unref(dc->pkt);
                continue;
            }
            av_packet_unref(dc->pkt);

            while (avcodec_receive_frame(dc->video_codec_ctx, dc->frame) >= 0) {
                int64_t pts_us = frame_pts_us(dc->frame, vtb, dc->pts_offset_us);
                dc->pts_offset_us = pts_us + 40000;
                send_video_frame(dc, pts_us);
                ++nframes;
                av_frame_unref(dc->frame);
            }
        } else if (dc->pkt->stream_index == seg_astream && dc->audio_codec_ctx != NULL) {
            if (avcodec_send_packet(dc->audio_codec_ctx, dc->pkt) < 0) {
                av_packet_unref(dc->pkt);
                continue;
            }
            av_packet_unref(dc->pkt);

            while (avcodec_receive_frame(dc->audio_codec_ctx, dc->audio_frame) >= 0) {
                send_audio_frame(dc, frame_pts_us(dc->audio_frame, atb,
                                                  dc->pts_offset_us));
                av_frame_unref(dc->audio_frame);
            }
        } else {
            av_packet_unref(dc->pkt);
        }
    }

    /* v2: NO per-segment codec drain. v1 sent a NULL packet here, which put
     * the codec in permanent EOF state: every segment after the first decoded
     * one was silently dropped ("plays a couple of seconds then stops").
     * Reorder-buffered frames flush with the next segment's packets, or on
     * the final MD_FLUSH command. */

    mem_close(&seg_fmt);
    return nframes;
}

/* Sends every frame the codecs still hold. A drained codec accepts no further segment. */
static void drain(decoder_ctx *dc) {
    if (dc->video_codec_ctx != NULL) {
        avcodec_send_packet(dc->video_codec_ctx, NULL);
        while (avcodec_receive_frame(dc->video_codec_ctx, dc->frame) >= 0) {
            int64_t pts = frame_pts_us(dc->frame, dc->vtb, dc->pts_offset_us);
            send_video_frame(dc, pts);
            dc->pts_offset_us = pts + 40000;
            av_frame_unref(dc->frame);
        }
    }
    if (dc->audio_codec_ctx != NULL) {
        avcodec_send_packet(dc->audio_codec_ctx, NULL);
        while (avcodec_receive_frame(dc->audio_codec_ctx, dc->audio_frame) >= 0) {
            send_audio_frame(dc, frame_pts_us(dc->audio_frame, dc->atb, dc->pts_offset_us));
            av_frame_unref(dc->audio_frame);
        }
    }
}

/* Ready for a stream of another configuration; the pipe and the shift stay. */
static void restart(decoder_ctx *dc) {
    int fd = dc->out_fd;
    int64_t shift = dc->shift_us;
    uint8_t only = dc->only;
    decoder_close(dc);
    dc->out_fd = fd;
    dc->shift_us = shift;
    dc->only = only;
}

/* --- main decoder loop --- */

/* FFmpeg and its codecs are mapped at exec time, so once running the decoder needs only its two
 * pipes and memory: no network, no IPC, no filesystem, no new code. Fail closed: a decoder that
 * could not be confined never parses a byte (spec/media_decoder.md). */
static void log_nothing(void *avcl, int level, const char *fmt, va_list vl) {
    (void)avcl; (void)level; (void)fmt; (void)vl;
}

static int decoder_confine(void) {
    /* FFmpeg's default logger isatty()s and writes the inherited stderr: hostile media would
     * choose what lands on the parent's terminal, and the ioctl is outside the filter. */
    av_log_set_callback(log_nothing);
    (void)os_no_dump();
    os_status ns = os_isolate_namespaces();          /* single-threaded: straight after exec */
    if (ns != OS_OK && ns != OS_ERR_UNSUPPORTED) return -1;
    os_status ll = os_landlock_restrict(NULL, 0);    /* no filesystem at all */
    if (ll != OS_OK && ll != OS_ERR_UNSUPPORTED) return -1;
    return os_harden_decoder() == OS_OK ? 0 : -1;
}

void media_decoder_run(int out_fd, int cmd_fd) {
    signal(SIGPIPE, SIG_IGN);
    if (decoder_confine() != 0) return;

    decoder_ctx dc;
    memset(&dc, 0, sizeof dc);
    dc.out_fd = out_fd;
    dc.stream_idx = -1;

    /* Register all FFmpeg muxers/demuxers/codecs once at startup. */
    avformat_network_init(); /* safe: a no-op when built without network, but harmless */

    for (;;) {
        uint8_t cmd;
        if (read_full(cmd_fd, &cmd, 1) != 0) break;

        if (cmd == MD_QUIT) break;

        if (cmd == MD_DECODE) {
            size_t len = 0;
            if (read_full(cmd_fd, &len, sizeof len) != 0) break;
            if (len == 0 || len > MD_MAX_SEGMENT_BYTES) {
                send_error(out_fd, "segment too large");
                continue;
            }

            uint8_t *data = (uint8_t *)malloc(len);
            if (data == NULL) break;
            if (read_full(cmd_fd, data, len) != 0) { free(data); break; }

            int fr = decode_segment(&dc, data, len);
            free(data);
            if (fr < 0) {
                /* Fatal: reset the decoder for the next stream. */
                restart(&dc);
            }
            continue;
        }

        if (cmd == MD_OFFSET) {
            if (read_full(cmd_fd, &dc.shift_us, sizeof dc.shift_us) != 0) break;
            continue;
        }

        if (cmd == MD_ONLY) {
            if (read_full(cmd_fd, &dc.only, 1) != 0) break;
            continue;
        }

        if (cmd == MD_NEW_STREAM) {
            drain(&dc);
            restart(&dc);
            continue;
        }

        if (cmd == MD_FLUSH) {
            /* End of stream: drain both codecs (the ONLY place a NULL packet
             * is sent — a drained codec cannot accept further segments). */
            drain(&dc);
            uint8_t tag = MD_EOS;
            write_full(out_fd, &tag, 1);
            dc.eos_sent = 1;
            continue;
        }
    }

    decoder_close(&dc);
    _exit(0);
}

int media_decoder_spawn(pid_t *pid, int *out_fd, int *cmd_fd) {
    if (pid == NULL || out_fd == NULL || cmd_fd == NULL) return -1;
    if (os_is_helper_image()) return -1;

    int out_pipe[2], cmd_pipe[2];
    if (pipe(out_pipe) != 0 || pipe(cmd_pipe) != 0) return -1;

    pid_t p = fork();
    if (p < 0) {
        close(out_pipe[0]); close(out_pipe[1]);
        close(cmd_pipe[0]); close(cmd_pipe[1]);
        return -1;
    }

    if (p == 0) {
        /* Child: decoder process. */
        close(out_pipe[0]); /* child writes to out_pipe[1] */
        close(cmd_pipe[1]); /* child reads from cmd_pipe[0] */

        /* Close EVERY fd >= 3 EXCEPT our own pipe ends (out_pipe[1] for
         * writing decoded frames, cmd_pipe[0] for reading commands), to
         * prevent the Wayland display fd (inherited from the parent) from
         * surviving the exec. An inherited Wayland fd would be leaked to the
         * decoder child and, if accidentally written to (e.g. by an FFmpeg
         * library logging callback), would corrupt the Wayland protocol
         * connection — the most common cause of the white-flash/render-loop
         * bug. */
        int max_fd = (int)sysconf(_SC_OPEN_MAX);
        if (max_fd < 256) max_fd = 256;
        for (int fd = 3; fd < max_fd; ++fd) {
            if (fd == out_pipe[1] || fd == cmd_pipe[0]) continue;
            close(fd);
        }

        /* Build --media-decoder <out_fd> <cmd_fd> argv for re-exec. */
        char out_str[16], cmd_str[16];
        int out_n = snprintf(out_str, sizeof out_str, "%d", out_pipe[1]);
        int cmd_n = snprintf(cmd_str, sizeof cmd_str, "%d", cmd_pipe[0]);
        if (out_n < 0 || (size_t)out_n >= sizeof out_str
            || cmd_n < 0 || (size_t)cmd_n >= sizeof cmd_str)
            goto media_decoder_fallback;

        /* Re-exec ourselves as the decoder: it confines itself before reading a command. */
        execl("/proc/self/exe", "freedom", "--media-decoder",
              out_str, cmd_str, (char *)NULL);

media_decoder_fallback:
        /* Fail closed: never decode in this fork of the parent (it holds the parent's memory and
         * no sandbox). The parent sees the pipe close and treats the media as undecodable. */
        _exit(1);
    }

    /* Parent. */
    close(out_pipe[1]);
    close(cmd_pipe[0]);
    *pid = p;
    *out_fd = out_pipe[0];  /* read decoded frames from child */
    *cmd_fd = cmd_pipe[1];  /* write commands to child */
    return 0;
}
