#ifndef FREEDOM_BROWSER_H
#define FREEDOM_BROWSER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * browser — pure navigation state for the Freedom GUI.
 *
 * Maintains history, current URL bar, and last rendered page. All I/O
 * (network, disk, sandboxed render) is delegated to the GUI orchestrator;
 * this module is the auditable, testable state machine.
 *
 * See spec/browser.md for the contract.
 */

#define BROWSER_URL_MAX 8192   /* == URL_MAX_LEN: an OAuth redirect easily passes 1 KiB */

/* Transient status line (toast): capacity and how long it stays visible. */
#define BROWSER_STATUS_MAX 256
#define BROWSER_STATUS_DURATION_MS 4000u

typedef struct browser_state {
    char **history;
    size_t history_len;
    size_t history_cap;
    size_t history_pos;
    int   *history_doc;  /* document id per entry (same-document pushState entries share it) */
    double *history_scroll; /* scroll offset each entry was left at (spec/anchor.md 3) */
    int    next_doc;     /* id the next browser_navigate opens */

    /* Provisional navigation (spec/browser.md 3c): set from navigate/back/forward until
     * browser_commit_pending (the document landed) or browser_abort_pending (Stop). */
    int    pending;          /* 0 none, 1 new entry (navigate), 2 move (back/forward) */
    size_t pending_pos;      /* history_pos before the pending navigation */
    char **stash;            /* forward entries navigate discarded, restored on abort */
    int   *stash_doc;
    double *stash_scroll;
    size_t stash_len;
    char  *pending_title;    /* the committed page's title/text, restored on abort */
    char  *pending_text;
    int    pending_error;

    char   url_bar[BROWSER_URL_MAX];
    size_t url_bar_len;
    size_t url_bar_cursor;
    size_t url_bar_anchor;   /* selection anchor; selection = [min(anchor,cursor), max) */

    char  *page_title;
    char  *page_text;
    int    loading_error;

    char     status_msg[BROWSER_STATUS_MAX]; /* transient toast text ("" if none) */
    uint64_t status_expiry_ms;               /* monotonic ms when the toast hides; 0 = none */

    char **exceptions;     /* hostnames allowed with weak TLS */
    size_t exceptions_len;
    size_t exceptions_cap;
} browser_state;

typedef enum browser_status {
    BROWSER_OK = 0,
    BROWSER_ERR_NULL,
    BROWSER_ERR_OOM,
    BROWSER_ERR_INVALID_URL,
    BROWSER_ERR_NO_BACK,
    BROWSER_ERR_NO_FORWARD,
    BROWSER_ERR_PENDING      /* refused while a navigation is pending (spec 3c) */
} browser_status;

/* Zero-initialise or reset a state. Safe to call on an already-initialised
 * state (frees old history and page buffers). */
browser_status browser_init(browser_state *bs);

/* Release all owned memory. Safe on NULL and zero-initialised. */
void browser_free(browser_state *bs);

/* Navigation actions. browser_navigate does not perform I/O; it validates the
 * URL scheme, updates the URL bar, and records that a load should happen.
 * On BROWSER_OK, the caller must perform the actual load and then call
 * browser_set_page() with the result. */
browser_status browser_navigate(browser_state *bs, const char *url);

/* Move through history. Returns BROWSER_ERR_NO_* if impossible. */
browser_status browser_back(browser_state *bs);
browser_status browser_forward(browser_state *bs);

/* Same-document entries (history.pushState, spec/browser.md 3b). push adds an entry
 * of the CURRENT document after history_pos (discarding the future) and replace
 * changes the current entry's URL; neither clears the page nor asks for a load.
 * BROWSER_ERR_NO_BACK when there is no current entry; BROWSER_ERR_INVALID_URL for a
 * URL browser_navigate would refuse. */
browser_status browser_push_state(browser_state *bs, const char *url);
browser_status browser_replace_state(browser_state *bs, const char *url);

/* The navigation in flight goes to another address: its entry, pending or not, takes it. For the
 * window's own redirects, never for a page. */
browser_status browser_redirect_entry(browser_state *bs, const char *url);

/* Provisional navigation (spec/browser.md 3c). commit: the document (or its error
 * page) landed -- the entry stays and the stashed forward entries are freed. abort:
 * Stop -- the history returns to exactly what it was before the pending navigation
 * and the URL bar shows the current entry; 1 if something was reverted, else 0.
 * A navigate while pending first aborts the pending one (the new one replaces it);
 * several back/forward steps are ONE pending navigation. push/replace_state while
 * pending return BROWSER_ERR_PENDING. All NULL-safe. */
void browser_commit_pending(browser_state *bs);
int  browser_abort_pending(browser_state *bs);
int  browser_has_pending(const browser_state *bs);

/* Document id of entry pos, or -1 when out of range / NULL. */
int browser_entry_doc(const browser_state *bs, size_t pos);

/* Index of the current entry within its document's contiguous run of entries (0 for
 * the entry the document was loaded at) -- the worker's own history index. */
int browser_doc_index(const browser_state *bs);

/* Scroll offset of the CURRENT entry (spec/anchor.md 3): set it when leaving an entry,
 * read it when a same-document Back/Forward lands on one. A new entry starts at 0;
 * a non-finite value is ignored and a negative one is stored as 0. NULL-safe; 0 with
 * no entry. */
void   browser_set_entry_scroll(browser_state *bs, double scroll);
double browser_entry_scroll(const browser_state *bs);

/* Query helpers. */
int  browser_can_back(const browser_state *bs);
int  browser_can_forward(const browser_state *bs);
const char *browser_current_url(const browser_state *bs);

/* Exception list: hosts explicitly allowed to use weak TLS. */
int  browser_is_exception(const browser_state *bs, const char *host);
browser_status browser_add_exception(browser_state *bs, const char *host);

/* URL bar editing. */
browser_status browser_set_url_bar(browser_state *bs, const char *url);
browser_status browser_commit_url_bar(browser_state *bs);

/* Insert or remove a character at the cursor. */
browser_status browser_url_bar_insert(browser_state *bs, char c);
browser_status browser_url_bar_backspace(browser_state *bs);
browser_status browser_url_bar_delete(browser_state *bs);
browser_status browser_url_bar_move_cursor(browser_state *bs, long delta);
browser_status browser_url_bar_clear(browser_state *bs);

/* Selection (for the omnibar). The selection is the half-open range
 * [min(anchor,cursor), max(anchor,cursor)); it is EMPTY when anchor == cursor. A
 * plain cursor move / insert / typed edit COLLAPSES it (anchor follows cursor);
 * extend keeps the anchor so shift+motion grows the selection. insert / backspace /
 * delete first remove any selection. */

/* Moves the cursor by delta, KEEPING the anchor (shift+Left/Right). Clamped. */
browser_status browser_url_bar_extend_cursor(browser_state *bs, long delta);

/* Sets the cursor to pos (clamped). extend != 0 keeps the anchor (shift+Home/End or
 * shift+click); extend == 0 collapses the selection (plain Home/End/click). */
browser_status browser_url_bar_set_cursor(browser_state *bs, size_t pos, int extend);

/* Selects the whole field (anchor = 0, cursor = len). For Ctrl+A. */
browser_status browser_url_bar_select_all(browser_state *bs);

/* If a selection exists, writes its start offset and length and returns 1; else 0.
 * Lets the GUI copy/cut the selected text and paint the highlight. NULL-safe. */
int browser_url_bar_selection(const browser_state *bs, size_t *start, size_t *len);

/* Removes the selected range (if any), placing the cursor at its start; returns 1 if
 * something was removed, else 0. Used by cut and by an edit over a selection. */
int browser_url_bar_delete_selection(browser_state *bs);

/* After a load (success or failure), the GUI reports the result here.
 * error != 0 means failure; title/text may be NULL. */
browser_status browser_set_page(browser_state *bs, const char *title,
                                const char *text, int error);

/* Transient status line (a toast, e.g. "blocked: insecure http link"). msg is
 * copied (truncated to fit) and shown until now_ms reaches the expiry
 * (now_ms + BROWSER_STATUS_DURATION_MS). A NULL or empty msg clears it. now_ms is a
 * caller-supplied monotonic millisecond clock, so this stays pure (no time syscall
 * here, fully testable). */
browser_status browser_set_status(browser_state *bs, const char *msg, uint64_t now_ms);

/* The active status text, or NULL when there is none or it has expired at now_ms. */
const char *browser_status_text(const browser_state *bs, uint64_t now_ms);

/* Recently closed tabs (Ctrl+Shift+T), newest last. In RAM only, never persisted. */
#define BROWSER_CLOSED_MAX 10
typedef struct browser_closed {
    char   url[BROWSER_CLOSED_MAX][BROWSER_URL_MAX];
    size_t n;
} browser_closed;

/* Remembers a closed tab's URL; a full ring drops its oldest entry. NULL c:
 * BROWSER_ERR_NULL; NULL, empty or >= BROWSER_URL_MAX bytes: BROWSER_ERR_INVALID_URL. */
browser_status browser_closed_push(browser_closed *c, const char *url);

/* Takes the most recently closed URL into out[cap]. 1 = taken, 0 = none (or it does not
 * fit, in which case it stays). */
int browser_closed_pop(browser_closed *c, char *out, size_t cap);

/* Locking the window (spec/browser.md 4c). recode turns a text into another owned one (malloc) and
 * back, or NULL. browser_seal(seal = 1) replaces every entry that is not of the open document by its
 * recoded text and wipes the original; seal = 0 brings them back. Neither moves the position. */
typedef char *(*browser_recode)(const char *text, int seal, void *ctx);
void browser_seal(browser_state *bs, int seal, browser_recode recode, void *ctx);
void browser_closed_seal(browser_closed *c, int seal, browser_recode recode, void *ctx);

#endif /* FREEDOM_BROWSER_H */
