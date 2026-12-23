/*
 * text_codec -- the decoders behind TextDecoder and the scrubber behind TextEncoder (spec/text_codec.md).
 * Pure: no I/O, no state beyond tcd_state.
 */
#ifndef FREEDOM_TEXT_CODEC_H
#define FREEDOM_TEXT_CODEC_H

#ifdef __cplusplus
#error "Freedom is pure C."
#endif

#include <stddef.h>
#include <stdint.h>

typedef enum tcd_encoding { TCD_NONE = 0, TCD_UTF8, TCD_UTF16LE, TCD_UTF16BE, TCD_WINDOWS_1252 } tcd_encoding;
typedef enum tcd_status { TCD_OK = 0, TCD_ERR_NULL_ARG, TCD_ERR_INVALID, TCD_ERR_NOMEM } tcd_status;

/* One decoder between two chunks. Zero it, then set enc, fatal and ignore_bom. */
typedef struct tcd_state {
    uint8_t enc, fatal, ignore_bom;
    uint8_t started;      /* the byte order mark's place is behind */
    uint8_t npend;
    uint8_t pend[3];      /* the start of a character the last chunk cut */
} tcd_state;

/* The encoding an Encoding Standard label names, or TCD_NONE. */
tcd_encoding tcd_label(const char *s, size_t n);
/* Its lowercase name, "" for TCD_NONE. */
const char *tcd_name(tcd_encoding e);

/* Decodes n more bytes to well-formed UTF-8 (NUL-terminated, the caller frees). stream = 0 ends the
 * text: a cut character is an error and st starts over. *out is NULL unless TCD_OK. */
tcd_status tcd_decode(tcd_state *st, const uint8_t *in, size_t n, int stream, char **out, size_t *out_len);

/* UTF-8 that may hold encoded lone surrogates: each becomes U+FFFD, in place (same length). */
void tcd_scrub(char *utf8, size_t n);

#endif
