/*
 * ext_menu (xu_) -- the context menu items an extension adds: which ones a click shows and what
 * onClicked gets (spec/ext_menu.md). Pure: no I/O, no global state; the caller serializes.
 */
#ifndef FREEDOM_EXT_MENU_H
#define FREEDOM_EXT_MENU_H

#include <stddef.h>

#include "json_lite.h"

#define XU_MAX_ITEMS    512u
#define XU_MAX_PATTERNS 64u
#define XU_MAX_DEPTH    8u
#define XU_TITLE_MAX    512u    /* bytes kept of a title */
#define XU_ID_MAX       256u    /* bytes of an id, as JSON */
#define XU_LABEL_MAX    160u

/* Contexts of an item, and what a click is on. */
enum {
    XU_PAGE = 1, XU_SELECTION = 2, XU_LINK = 4, XU_EDITABLE = 8, XU_IMAGE = 16, XU_VIDEO = 32,
    XU_AUDIO = 64, XU_FRAME = 128, XU_ACTION = 256, XU_PASSWORD = 512, XU_OTHER = 1024, XU_ALL = 2048
};

typedef enum xu_type { XU_NORMAL = 0, XU_CHECKBOX, XU_RADIO, XU_SEPARATOR } xu_type;

typedef struct xu_menu xu_menu;

/* The click. Strings may be NULL. */
typedef struct xu_ctx {
    unsigned    on;             /* XU_* the click is on; the module adds XU_PAGE itself */
    const char *page_url, *link_url, *link_text, *src_url, *selection;
} xu_ctx;

typedef struct xu_row {
    char    label[XU_LABEL_MAX];
    char    id[XU_ID_MAX];      /* for xu_click */
    xu_type type;
    int     depth, checked, enabled;
    int     group;              /* a parent: it opens nothing and is not chosen */
} xu_row;

xu_menu *xu_new(void);
void     xu_free(xu_menu *m);
void     xu_clear(xu_menu *m);

/* The API calls, on nodes of a parsed call. 0, or -1 with *why the message and nothing changed. */
int xu_create(xu_menu *m, const jsl_doc *d, int props, const char **why);
int xu_update(xu_menu *m, const jsl_doc *d, int id, int props, const char **why);
int xu_remove(xu_menu *m, const jsl_doc *d, int id, const char **why);

/* The rows a click shows, at most cap. */
size_t xu_rows(const xu_menu *m, const xu_ctx *c, xu_row *rows, size_t cap);

/* The user chose id: its new state, and the `info` object as JSON (owned). NULL when it is no
 * longer there to be chosen. */
char *xu_click(xu_menu *m, const char *id, const xu_ctx *c);

/* All the items as JSON (owned), NULL when there are none; and back, NULL when it is not that. */
char    *xu_dump(const xu_menu *m);
xu_menu *xu_restore(const char *json, size_t len);

#endif /* FREEDOM_EXT_MENU_H */
