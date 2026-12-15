#ifndef FREEDOM_AUDIO_SINK_H
#define FREEDOM_AUDIO_SINK_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * audio_sink -- S16LE PCM into the system's player (spec/media_decoder.md, Audio): pw-play, then
 * paplay, then aplay, tried in daemon-first order because on a desktop the sound server holds the
 * ALSA device. A player that dies is detected on the next write and the next one is tried. Writes
 * never block: what does not fit is dropped. One owner thread per sink.
 */

#include <stddef.h>
#include <stdint.h>
#include <sys/types.h>

#define AUS_PIPE_HLS (1 << 20)      /* ~6 s of 44.1 kHz stereo: absorbs catch-up bursts */
#define AUS_PIPE_LIVE (1 << 16)     /* ~0.35 s: the caller paces every write itself */

typedef struct aus_sink {
    pid_t    pid;          /* player child, 0 = none */
    int      fd;           /* its stdin, -1 = none */
    int      rate, ch;
    int      idx;          /* which player; survives aus_stop */
    int      pipe_bytes;
    uint64_t retry_ms;     /* no respawn before this instant */
} aus_sink;

void aus_init(aus_sink *s, int pipe_bytes);
/* Plays len bytes at rate/ch, (re)spawning the player when needed. now_ms is monotonic. */
void aus_play(aus_sink *s, const uint8_t *pcm, size_t len, int rate, int ch, uint64_t now_ms);
/* Kills and reaps the player: sound stops now, and the device is free when this returns. */
void aus_stop(aus_sink *s);

#endif /* FREEDOM_AUDIO_SINK_H */
