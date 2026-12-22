/*
 * ext_action (xc_) -- what an extension's toolbar button shows: icon, badge, title, popup, enabled
 * (spec/ext_action.md). Pure: no I/O, no global state; the caller serializes.
 */
#ifndef FREEDOM_EXT_ACTION_H
#define FREEDOM_EXT_ACTION_H

#include <stddef.h>
#include <stdint.h>

#include "json_lite.h"

#define XC_ICON_PX   32u     /* the size wanted of an icon given in several */
#define XC_ICON_MAX  128u    /* side of a setIcon({imageData}) */
#define XC_TITLE_MAX 512u
#define XC_BADGE_MAX 32u
#define XC_MAX_TABS  256u

typedef struct xc_action xc_action;

/* Borrowed until the next call on the action. Colours are 0xAARRGGBB. */
typedef struct xc_view {
    const char    *title;      /* NULL or "": the extension's name */
    const char    *popup;      /* a path of the package, with its query; NULL: none */
    const char    *badge;      /* "" none */
    uint32_t       badge_bg, badge_fg;
    int            enabled;
    const char    *icon;       /* a path of the package, or NULL */
    const uint8_t *rgba;       /* instead: icon_w x icon_h pixels, RGBA */
    int            icon_w, icon_h;
    uint64_t       icon_serial;/* changes with every setIcon({imageData}) */
} xc_view;

/* From the manifest (root node of d); NULL on OOM. */
xc_action *xc_new(const jsl_doc *d, int root);
void       xc_free(xc_action *a);

/* The tab a call names: its id, 0 when it names none, UINT32_MAX when it is not one. */
uint32_t xc_call_tab(const char *what, const jsl_doc *d, int args);

/* Runs action.<what>(args...). 0: *json the answer (owned), *changed when the button may look
 * different. -1: *why the message (NULL = OOM) and nothing changed. */
int xc_call(xc_action *a, const char *what, const jsl_doc *d, int args, char **json, int *changed, const char **why);

/* The button while tab is in front (0: no tab). a may be NULL. */
void xc_view_of(const xc_action *a, uint32_t tab, xc_view *out);

/* tab starts loading: what is set for it until now belongs to the document it leaves. */
void xc_tab_load(xc_action *a, uint32_t tab);

/* tab has its new document: what belonged to the one before ends, what was set during the load
 * stays; with gone (closed), or when no load was announced, all of it ends. 1 when the button may differ. */
int xc_tab_reset(xc_action *a, uint32_t tab, int gone);

#endif /* FREEDOM_EXT_ACTION_H */
