#ifndef FREEDOM_PREFS_H
#define FREEDOM_PREFS_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * prefs — pure user-profile model: session preferences, bookmarks and
 * persistent history (Hito 10).
 *
 * Pure logic only (no I/O, no clock, no network): the in-memory state, its
 * versioned text serialization and the fail-closed parse. The encrypted
 * persistence lives in the profile orchestrator (profile.h), which seals
 * this module's text with local_store/disk_store — nothing readable ever
 * lands on disk.
 *
 * Bookmark titles were born in hostile remote content: they are cleaned on
 * entry (control bytes stripped, UTF-8-boundary truncation) and escaped in
 * the generated bookmarks page. URLs with control bytes are not representable
 * (fail closed). See spec/prefs.md for the full contract.
 */

#define PREFS_VERSION       1u
#define PREFS_MAX_URL       1024u   /* mirrors BROWSER_URL_MAX */
#define PREFS_MAX_TITLE     200u    /* cleaned title bytes kept */
#define PREFS_MAX_BOOKMARKS 200u
#define PREFS_MAX_HISTORY   500u
#define PREFS_MAX_TEXT      (2u * 1024u * 1024u)  /* serialized/parsed text cap */

/* Entries of the recent-history section of the bookmarks page. */
#define PREFS_PAGE_HISTORY  50u

typedef enum prefs_status {
    PREFS_OK = 0,
    PREFS_ERR_NULL_ARG,
    PREFS_ERR_FORMAT,   /* unknown magic/version or text over the cap */
    PREFS_ERR_INVALID,  /* URL not representable (empty, control bytes, too long) */
    PREFS_ERR_FULL,     /* bookmark cap reached */
    PREFS_ERR_OOM
} prefs_status;

typedef struct prefs_entry {
    char *url;
    char *title;
} prefs_entry;

typedef struct prefs_state {
    int theme_mode;        /* 0 light, 1 dark, 2 sepia (ui_theme_mode) */
    int force_theme;       /* ignore author colors */
    int images, css;       /* render capabilities (rdp_caps) */
    int reader;            /* distraction-free mode */
    int js_mode;           /* jsp_mode: 0 off, 1 allowlist, 2 on */
    int tor, i2p, torify;  /* opt-in network routing */
    int zoom_pct;          /* zm_clamp owns the ladder bounds */
    int remember_history;  /* 1 = persist visits (default) */
    int smooth;            /* animated scrolling (default 1) */
    int disk_cache;        /* sealed HTTP cache (default 1) */
    int impersonate;       /* browser-like TLS handshake on trusted hosts (default 0) */
    int refuse_google;     /* the veto on every Google host (hb_refuse_google; default 0) */
    int doh;               /* names looked up over https (sf_config.doh; default 0) */
    int lock_minutes;      /* idle_lock: the window locks after this long unused (default 15) */
    int lock_drop;         /* locking also closes every page; each one loads again afterwards (default 0) */
    int search_engine;     /* url_search_engine; out of range on parse => 0 (DuckDuckGo) */
    char identity[1024];   /* idn_serialize text ("" = no override); validated by idn_parse */
    prefs_entry *bookmarks; size_t bookmarks_len;  /* insertion order */
    char **history;         size_t history_len;    /* most recent first */
} prefs_state;

/* Safe defaults (a virgin session: everything private/off, zoom 100%,
 * remember_history on). NULL-safe. */
void prefs_init(prefs_state *p);

/* Releases owned lists. Idempotent; NULL-safe. */
void prefs_free(prefs_state *p);

/* Serializes p into an owned, NUL-terminated text (*out, *out_len). Free with
 * free(). */
prefs_status prefs_format(const prefs_state *p, char **out, size_t *out_len);

/* Parses text[0..len) over an out ALREADY initialised with prefs_init. Unknown
 * magic/version or len > PREFS_MAX_TEXT => PREFS_ERR_FORMAT and out stays at
 * defaults. Unknown keys and malformed lines are skipped (forward compat);
 * out-of-range values are normalised to the safe default. */
prefs_status prefs_parse(const char *text, size_t len, prefs_state *out);

/* Index of the bookmark with exactly that URL, or -1. NULL-safe. */
int prefs_bookmark_index(const prefs_state *p, const char *url);

/* Adds (*added=1) or removes (*added=0) the bookmark for url. The (possibly
 * hostile/NULL) title is cleaned, never a reason to fail. Invalid URL =>
 * PREFS_ERR_INVALID; cap reached => PREFS_ERR_FULL. */
prefs_status prefs_bookmark_toggle(prefs_state *p, const char *url,
                                   const char *title, int *added);

/* Records a visit: dedup (an existing entry moves to the front; a visit equal
 * to the front is a no-op), FIFO eviction past PREFS_MAX_HISTORY. Invalid URL
 * => PREFS_ERR_INVALID. */
prefs_status prefs_history_add(prefs_state *p, const char *url);

/* A locked window (spec/profile.md 7). forget wipes the visits from memory; join puts those of saved after
 * the ones made since, as far as they fit. */
void prefs_history_forget(prefs_state *p);
prefs_status prefs_history_join(prefs_state *p, const prefs_state *saved);

/* Forgets one visit. An index that is not there does nothing. */
void prefs_history_remove(prefs_state *p, size_t i);

/* Drops the bookmarks kept here before they had a file of their own (spec/bookmarks.md 2). */
void prefs_bookmarks_clear(prefs_state *p);

/* Omnibox autocomplete: up to max_rows distinct URLs matching query (case-
 * insensitive) written to out (rows of row_len bytes, NUL-terminated), from the
 * n_marks bookmarks and the history. Priority: bookmark-prefix, history-prefix,
 * bookmark-substring (URL or title), history-substring; "prefix" also matches
 * past the scheme and a leading "www.". Empty query matches everything
 * (bookmarks first). Returns the count written. Pure. */
int prefs_suggest(const prefs_state *p, const prefs_entry *marks, size_t n_marks, const char *query,
                  char *out, size_t row_len, int max_rows);

#endif /* FREEDOM_PREFS_H */
