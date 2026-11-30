#ifndef FREEDOM_SETTINGS_PAGE_H
#define FREEDOM_SETTINGS_PAGE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * settings_page (stp_) -- the internal about:preferences page: built from a snapshot
 * of the browser state (HTML + CSS + JS of its own, every foreign string escaped),
 * and the decoder of what that page submits. Pure: no I/O, no window state.
 * Contract: spec/settings_page.md.
 */

#include <stddef.h>

#include "identity.h"

#define STP_TOKEN_LEN  32            /* hex characters of the per-process form token */
#define STP_PAGE_MAX   (96u * 1024u) /* page buffer the caller provides */

typedef enum stp_cat {
    STP_CAT_GENERAL = 0,
    STP_CAT_PRIVACY,
    STP_CAT_NETWORK,
    STP_CAT_IDENTITY,
    STP_CAT_ABOUT,
    STP_CAT_COUNT
} stp_cat;

typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA } stp_theme;
typedef enum stp_js    { STP_JS_OFF = 0, STP_JS_ALLOWLIST, STP_JS_ON } stp_js;

/* What the page shows. Plain values: the window copies its state in. */
typedef struct stp_state {
    stp_cat            cat;
    char               token[STP_TOKEN_LEN + 1];
    stp_theme          theme;
    int                force_colors;
    int                images;
    int                author_css;
    int                reader;
    stp_js             js;
    int                remember_history;
    size_t             history_len;
    size_t             bookmarks_len;
    int                tor;
    int                i2p;
    int                zoom_pct;
    size_t             n_allow, n_js, n_block;   /* host-list sizes */
    const idn_config  *identity;                 /* NULL => Freedom defaults */
} stp_state;

/* Which fields a submission set (stp_changes.set). */
enum {
    STP_SET_THEME    = 1u << 0,
    STP_SET_FORCE    = 1u << 1,
    STP_SET_IMAGES   = 1u << 2,
    STP_SET_CSS      = 1u << 3,
    STP_SET_READER   = 1u << 4,
    STP_SET_JS       = 1u << 5,
    STP_SET_HISTORY  = 1u << 6,
    STP_SET_TOR      = 1u << 7,
    STP_SET_I2P      = 1u << 8
};

/* A decoded submission. Nothing is set unless token_ok. */
typedef struct stp_changes {
    int       token_ok;        /* the form token matched: changes may be applied */
    stp_cat   cat;             /* the category to show afterwards (always decoded) */
    unsigned  set;             /* STP_SET_* bits */
    stp_theme theme;
    int       force_colors, images, author_css, reader, remember_history, tor, i2p;
    stp_js    js;
    int       clear_history;   /* the "Clear history now" action */
    int       identity;        /* identity keys present: pass the query to idn_apply_query */
} stp_changes;

/* Builds the page into out (cap bytes). Returns its length, or 0 (out[0] = '\0') when
 * s/out is NULL or the page does not fit. */
size_t stp_render(const stp_state *s, char *out, size_t cap);

/* Decodes a submitted query (the text after '?', may be NULL). token is the expected
 * form token; without an exact match nothing but `cat` is decoded (fail closed). */
void stp_parse(const char *query, const char *token, stp_changes *out);

/* The category named by name[0..n) ("general", "privacy", ...), or STP_CAT_GENERAL. */
stp_cat stp_cat_from_name(const char *name, size_t n);

/* The name of a category ("general"), never NULL. */
const char *stp_cat_name(stp_cat c);

/* 1 when a and b are equal tokens of exactly STP_TOKEN_LEN lowercase hex characters,
 * compared in constant time; 0 otherwise (NULL, short, non-hex). */
int stp_token_ok(const char *a, const char *b);

/* Writes the hex form of 16 random bytes (caller supplies them) into out
 * (STP_TOKEN_LEN + 1 bytes). */
void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1]);

#endif
