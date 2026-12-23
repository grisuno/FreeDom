/*
 * ext_api -- the browser side of the WebExtension APIs whose state outlives one worker or is
 * shared by an extension's background and its content scripts (spec/ext_background.md 4b).
 * Pure: no I/O, no threads (the caller serializes). Calls arrive as JSON ["method",[args]] and
 * answer JSON; ext is the extension index the trusted parent attached, never one the caller named.
 */
#ifndef FREEDOM_EXT_API_H
#define FREEDOM_EXT_API_H

#include <stddef.h>
#include <stdint.h>

#include "ext_action.h"
#include "ext_menu.h"

#define XA_MAX_EXTS     64u
#define XA_MAX_AREA     ((size_t)64u << 20)  /* bytes per storage area per extension */
#define XA_MAX_KEYS     4096u
#define XA_MAX_SCRIPTS  256u
#define XA_MAX_RULES    30000u
#define XA_MAX_REGEX_RULES 1000u   /* dynamic + session, as Chrome's MAX_NUMBER_OF_REGEX_RULES */
#define XA_MAX_CALL     ((size_t)16u << 20)  /* one call's JSON */
#define XA_MAX_TARGETS  65u                  /* (a tab and its frames) windows one executeScript/insertCSS reaches */
#define XA_MAX_FILES    32u
#define XA_MAX_INJECT   ((size_t)4u << 20)   /* code or CSS of one injection */

typedef struct xa_state xa_state;

typedef struct xa_result {
    char  *json;             /* the answer (or, with error, a JSON string with the message) */
    size_t len;
    int    error;
    int    scripts_changed;  /* registered content scripts changed: refresh the store's layer */
    int    rulesets_changed; /* enabled rulesets or dynamic/session rules changed: rebuild (xa_net_state) */
    /* scripting.executeScript / insertCSS / removeCSS: what to inject where (the caller reads the files from
     * the package and sends xa_inject_message to every target window). n_targets 0: nothing. */
    int      inject_css;                    /* 0: JavaScript; 1: author CSS; 2: user-origin CSS */
    int      inject_remove;                 /* removeCSS: take back what insertCSS added */
    int      inject_main;                   /* world:'MAIN': the page's own world */
    uint64_t call;                          /* xa_wire: the asker's id for this call */
    uint32_t targets[XA_MAX_TARGETS];       /* window uids: the tab (frameId 0) or a frame */
    uint32_t frames[XA_MAX_TARGETS];        /* parallel: the frameId to report */
    size_t   n_targets;
    char    *files[XA_MAX_FILES];           /* package paths, wx_path_ok, leading '/' dropped */
    size_t   n_files;
    char    *code;                          /* func source + call, or the css text; NULL if none */
    size_t   code_len;
    /* storage.onChanged: "c\t0\t{"area":...,"changes":{...}}" to broadcast (spec/ext_background.md
     * 4b), NULL when the call changed nothing. bg_only: the session area (background only). */
    char    *changes;
    size_t   changes_len;
    int      changes_bg_only;
    int      persist;                       /* the image of xa_storage_dump changed without a storage change */
    /* tabs.reload/update/create/remove and runtime.openOptionsPage (spec/ext_pages.md 8): what the
     * window does. tab_url is NULL, an absolute http(s) URL, an extension URL (the caller keeps
     * only the extension's OWN pages) or a package path (wx_path_ok) of the caller's extension. */
    int      tab_op;                        /* xa_tab_op */
    uint32_t tab_id;                        /* the tab it acts on (create: the xa_set_next_tab it was given) */
    int      tab_front;                     /* the tab comes to the front too (create, navigate) */
    char    *tab_url;
    int      action_changed;                /* the toolbar button may look different */
    char    *notice;                        /* notifications.create: "title: message", for the window to show */
} xa_result;

typedef enum xa_tab_op {
    XA_TAB_NONE = 0, XA_TAB_RELOAD, XA_TAB_NAVIGATE, XA_TAB_CREATE, XA_TAB_REMOVE, XA_TAB_OPTIONS,
    XA_TAB_FOCUS, XA_TAB_BACK, XA_TAB_FORWARD
} xa_tab_op;

/* One tab of the window, as tabs.query sees it (the caller's strings are copied). */
typedef struct xa_frame { uint32_t id; const char *url; } xa_frame;   /* a live iframe: its window uid */
typedef struct xa_tab {
    uint32_t        id;        /* the stable tab uid */
    int             index;
    int             active;
    const char     *url;       /* of the document it shows */
    const char     *title;
    int             loading;
    const char     *pending;   /* the address being loaded, NULL = url */
    uint64_t        doc;       /* changes with every document the tab gets */
    const xa_frame *frames;
    size_t          nframes;
} xa_tab;
#define XA_VERSION_MAX 32u
#define XA_MAX_FRAMES 64u
#define XA_MAX_TABS 256u

xa_state *xa_new(void);
void xa_free(xa_state *s);

/* Declares extension ext from its manifest JSON. 0, or -1 (bad index, bad JSON, OOM). */
int xa_add_ext(xa_state *s, uint16_t ext, const char *manifest, size_t len);

/* Runs one call. 0 with *out filled (answer or error), -1 on OOM / no such extension (out has
 * nothing to free). */
int xa_call(xa_state *s, uint16_t ext, const char *call, size_t len, xa_result *out);
void xa_result_free(xa_result *r);

/* The tab the next calls come from, as the trusted parent knows it (tabs.getCurrent); 0 = none (a
 * background, the action's panel). */
#define XA_CALLER_BG UINT32_MAX   /* the extension's background: the only one runtime.started answers */
void xa_set_caller(xa_state *s, uint32_t tab);

/* The id the window will give the next tab: what tabs.create answers with. 0 = unknown, the answer is null. */
void xa_set_next_tab(xa_state *s, uint32_t id);

/* One wire message from a window or background of ext. A call "a\t<n>\t<json>" is run and
 * answered: returns 1 with *reply = "b\t<n>\t<answer>" (or "B\t<n>\t<message>"), malloc'd, and
 * the flags in *res (its json is moved into the reply: nothing to free in res). Anything that is
 * not a call returns 0 (route it as a runtime message). A malformed call returns 1 with *reply
 * NULL: drop it. */
int xa_wire(xa_state *s, uint16_t ext, const char *d, size_t len, char **reply, size_t *rlen,
            xa_result *res);   /* release res with xa_result_free */

/* 1 when ext may run code in window uid (a tab or frame of the last xa_set_tabs) as it is now: a
 * host permission covers its document, or activeTab does. Checked again when it is delivered. */
int xa_may_inject(const xa_state *s, uint16_t ext, uint32_t uid);

/* The wire message that makes a window run injection r (spec/ext_inject.md): "i\t<id>\t{...}"; id 0
 * when no answer is awaited; meta: the extension's WX_ITEM_META text, for a page without its world.
 * malloc'd; NULL on OOM or when text or meta exceeds XA_MAX_INJECT. */
char *xa_inject_message(const xa_result *r, uint64_t id, const char *text, size_t len, const char *meta,
                        size_t mlen, size_t *out_len);

/* ext's registered content scripts in the manifest's own shape (snake_case keys), as a JSON
 * array (owned; "[]" when none). For the store's dynamic layer. NULL on OOM. */
char *xa_scripts_manifest(const xa_state *s, uint16_t ext, size_t *len);

/* ext's network rules now (spec/dnr.md 1b): *ids the enabled ruleset ids (JSON array of strings)
 * and *rules its dynamic then session rules (JSON array), both malloc'd. 0, or -1 (none set). */
/* The persistent areas (local, sync) of ext as one image (spec/ext_background.md 4b, tanda 134):
 * "FXS1" then records [area u8][key len u32le][value len u32le][key][value JSON], one of area 4 with
 * no key and the version that last ran, and one of area 5 with its menu items (spec/ext_menu.md). NULL (ext unknown,
 * OOM). Session never leaves RAM. */
uint8_t *xa_storage_dump(const xa_state *s, uint16_t ext, size_t *len);

/* Replaces ext's local and sync areas with an image from xa_storage_dump, after checking ALL of it
 * (known area, key without NUL and not repeated, value is JSON, quotas). 0, or -1 with nothing changed. */
int xa_storage_restore(xa_state *s, uint16_t ext, const uint8_t *img, size_t len);

/* The window's tabs now, for tabs.query/tabs.get. 0: same as the last list. 1: replaced, and
 * xa_tab_events says what happened. -1: OOM or over XA_MAX_TABS/XA_MAX_FRAMES, nothing changed. */
int xa_set_tabs(xa_state *s, const xa_tab *tabs, size_t n);

/* What the last xa_set_tabs that returned 1 changed, as the wire message ext's background gets
 * ("n\t0\t[[event,args],...]", spec/ext_background.md 4c): owned, or NULL (nothing ext may see). */
char *xa_tab_events(const xa_state *s, uint16_t ext, size_t *len);

/* ext's toolbar button while tab is in front (spec/ext_action.md); borrowed until the next call. */
void xa_action_view(const xa_state *s, uint16_t ext, uint32_t tab, xc_view *out);

/* The user pressed ext's toolbar button, which has no popup: action.onClicked(tab) for tab id, as the
 * same wire message. Owned, or NULL. */
char *xa_action_clicked(const xa_state *s, uint16_t ext, uint32_t id, size_t *len);

/* ext's context menu items for a click c (spec/ext_menu.md), as xu_rows. */
size_t xa_menu_rows(const xa_state *s, uint16_t ext, const xu_ctx *c, xu_row *rows, size_t cap);

/* The user chose item id on tab `tab`: contextMenus.onClicked as a wire message for the background, or
 * NULL (gone, disabled). *kept: the change must be stored (xa_storage_dump). */
char *xa_menu_clicked(xa_state *s, uint16_t ext, const char *id, const xu_ctx *c, uint32_t tab, int *kept, size_t *len);

/* activeTab (spec/ext_pages.md 7): the user invoked ext's action on tab `id` (a uid of the last
 * xa_set_tabs). With the "activeTab" permission, ext sees that tab's url/title while the tab stays
 * on the URL it had then; one grant per extension. 0, or -1 (no such tab, bad args). Without the
 * permission it grants nothing and returns 0. */
int xa_grant_active_tab(xa_state *s, uint16_t ext, uint32_t id);

int xa_net_state(const xa_state *s, uint16_t ext, char **ids, size_t *ids_len, char **rules, size_t *rules_len);

#endif
