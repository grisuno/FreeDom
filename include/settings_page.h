#ifndef FREEDOM_SETTINGS_PAGE_H
#define FREEDOM_SETTINGS_PAGE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * settings_page (stp_) -- the native settings panel behind about:preferences: which controls
 * exist, where each one is and what it does. Pure: no I/O, no Cairo, no window state; text is
 * measured through a callback. The painter (gui/bui_settings.c), the pointer and the keyboard
 * read the same stp_layout. Contract: spec/settings_page.md.
 */

#include <stddef.h>

#define STP_MAX_ITEMS   768      /* bound on the items of one layout */
#define STP_MAX_HOSTS   200      /* host rows shown at once (the filter reaches the rest) */
#define STP_MAX_EXTS    32       /* extension rows */
#define STP_MAX_ENGINES 16       /* search engine rows */
#define STP_SIDE_W      216.0    /* sidebar */
#define STP_SIDE_NARROW 56.0     /* sidebar with icons only */
#define STP_COMPACT_W   640.0    /* below this width the sidebar is narrow */
#define STP_COLUMN_W    680.0    /* widest content column */

typedef enum stp_cat {
    STP_CAT_GENERAL = 0,
    STP_CAT_SITES,
    STP_CAT_PRIVACY,
    STP_CAT_NETWORK,
    STP_CAT_IDENTITY,
    STP_CAT_EXTENSIONS,
    STP_CAT_ABOUT,
    STP_CAT_COUNT
} stp_cat;

typedef enum stp_theme { STP_THEME_LIGHT = 0, STP_THEME_DARK, STP_THEME_SEPIA } stp_theme;
typedef enum stp_js    { STP_JS_OFF = 0, STP_JS_ALLOWLIST, STP_JS_ON } stp_js;

/* Whether the profile has a master password; STP_LOCK_NA: nothing is being saved. */
/* Where the user's site lists are kept. SESSION: nowhere, nothing can be saved. */
typedef enum stp_lists { STP_LISTS_FILES = 0, STP_LISTS_SEALED, STP_LISTS_SESSION } stp_lists;

typedef enum stp_lock { STP_LOCK_NONE = 0, STP_LOCK_SET, STP_LOCK_NA } stp_lock;

/* The host lists (allow.conf, js.conf, block.conf). */
typedef enum stp_list { STP_LIST_ALLOW = 0, STP_LIST_JS, STP_LIST_BLOCK, STP_LIST_COUNT } stp_list;

/* On/off settings: bit (1u << opt) of stp_state.on. */
typedef enum stp_opt {
    STP_OPT_FORCE_COLORS = 0,
    STP_OPT_IMAGES,
    STP_OPT_CSS,
    STP_OPT_READER,
    STP_OPT_SMOOTH,
    STP_OPT_HISTORY,
    STP_OPT_CACHE,
    STP_OPT_AA_CSS,
    STP_OPT_AA_JS,
    STP_OPT_AA_RES,
    STP_OPT_TOR,
    STP_OPT_I2P,
    STP_OPT_IMPERSONATE,
    STP_OPT_NO_GOOGLE,
    STP_OPT_DOH,
    STP_OPT_LOCK_DROP,
    STP_OPT_COUNT
} stp_opt;

/* Editable lines; their text lives in the window. */
typedef enum stp_field {
    STP_F_SEARCH = 0,
    STP_F_HOST,          /* filters the open list and is what "Add" adds */
    STP_F_UA,
    STP_F_LANG,
    STP_F_LAT,
    STP_F_LON,
    STP_F_ACC,
    STP_F_PW,            /* the master password there is */
    STP_F_PW_NEW,
    STP_F_PW_AGAIN,
    STP_F_COUNT
} stp_field;

/* What activating an item does; stp_item.arg is the operand. */
typedef enum stp_act {
    STP_ACT_NONE = 0,
    STP_ACT_CAT,            /* arg: stp_cat */
    STP_ACT_OPT,            /* arg: stp_opt */
    STP_ACT_THEME,          /* arg: stp_theme */
    STP_ACT_JS,             /* arg: stp_js */
    STP_ACT_ZOOM,           /* arg: -1, 0 (reset), +1 */
    STP_ACT_LIST,           /* arg: stp_list */
    STP_ACT_FIELD,          /* arg: stp_field: takes the keyboard */
    STP_ACT_HOST_ADD,
    STP_ACT_HOST_DEL,       /* arg: index in stp_state.hosts */
    STP_ACT_CLEAR_HISTORY,
    STP_ACT_CLEAR_CACHE,
    STP_ACT_ID_SAVE,
    STP_ACT_ID_RESET,
    STP_ACT_EXT,            /* arg: index in stp_state.exts: on/off */
    STP_ACT_EXT_OPTIONS,    /* arg: index in stp_state.ext_opts */
    STP_ACT_ENGINE,         /* arg: index in stp_state.engines (url_search_engine) */
    STP_ACT_EXT_REMOVE,     /* arg: index in stp_state.exts: uninstall */
    STP_ACT_EXT_FILE,       /* install a package of the disk */
    STP_ACT_EXT_STORE,      /* arg: stp_store: open that store in a new tab */
    STP_ACT_PW_SAVE,
    STP_ACT_PW_REMOVE,
    STP_ACT_LISTS_SEAL,     /* the site lists: into the encrypted profile, */
    STP_ACT_LISTS_FILES,    /* or back to text files */
    STP_ACT_LOCK_AFTER,     /* arg: minutes, 0 = never (idle_lock.h) */
    STP_ACT_UNLOCK,         /* the unlock screen */
    STP_ACT_UNLOCK_SKIP,
    STP_ACT_QUIT
} stp_act;

/* The stores the extensions page links to. */
typedef enum stp_store { STP_STORE_FIREFOX = 0, STP_STORE_CHROME, STP_STORE_COUNT } stp_store;
const char *stp_store_url(int store);   /* NULL out of range */

typedef enum stp_kind {
    STP_K_NAV = 0,          /* sidebar entry */
    STP_K_H1, STP_K_H2, STP_K_TEXT, STP_K_HINT,
    STP_K_CARD,             /* the panel behind a group; before its contents */
    STP_K_SWITCH, STP_K_RADIO,
    STP_K_SEGMENT,          /* one option of a row of tabs */
    STP_K_FIELD, STP_K_BUTTON,
    STP_K_HOST,             /* a host row (text only) */
    STP_K_REMOVE,           /* the cross of a host row */
    STP_K_FACT,             /* a check mark and a sentence */
    STP_K_KEY,              /* a shortcut: sub is the keys */
    STP_K_ROW,              /* an entry of a list: icon, label, sub dimmed at the right */
    STP_K_ICON              /* a button with only an icon */
} stp_kind;

/* The line icon of an item. The first ones are those of the settings categories, in order. */
typedef enum stp_icon {
    STP_ICON_INFO = STP_CAT_ABOUT,
    STP_ICON_STAR, STP_ICON_CLOCK, STP_ICON_FOLDER, STP_ICON_PAGE, STP_ICON_EDIT, STP_ICON_UP
} stp_icon;

typedef enum stp_font { STP_FONT_BODY = 0, STP_FONT_SMALL, STP_FONT_H1, STP_FONT_H2, STP_FONT_COUNT } stp_font;

/* Advance width of s[0..n) in a font. */
typedef double (*stp_measure)(void *ctx, const char *s, size_t n, stp_font f);

typedef struct stp_rect { double x, y, w, h; } stp_rect;

/* Strings are borrowed: literals of the module or the caller's state. */
typedef struct stp_item {
    stp_kind    kind;
    int         act;        /* stp_act, or bkp_act in the bookmarks panels; 0: not interactive */
    int         arg;
    int         icon;       /* stp_icon of a nav entry, row or icon button */
    stp_rect    r;          /* on screen, relative to the content area's corner */
    double      text_w;     /* width label and sub wrap at */
    int         fixed;      /* the sidebar: does not scroll */
    int         on;         /* switch/radio/segment/nav state; a primary button */
    int         secret;     /* a field that shows dots */
    const char *label;
    const char *sub;        /* second line, placeholder of a field, keys of a shortcut; may be NULL */
} stp_item;

/* What the panel shows. Plain values: the window copies its state in. */
typedef struct stp_state {
    stp_cat            cat;
    const char        *search;       /* "" or NULL: one category */
    unsigned           on;           /* 1u << stp_opt */
    stp_theme          theme;
    stp_js             js;
    const char        *zoom;         /* "110%" */
    const char        *saved;        /* "12 history entries and 3 bookmarks ..." */
    stp_list           list;
    size_t             list_n[STP_LIST_COUNT];   /* hosts on each list */
    const char *const *hosts;        /* the open list's hosts that match the filter */
    size_t             n_hosts;
    const char        *hosts_more;   /* "and 130 more ..." or NULL */
    const char *const *exts;         /* installed extensions, by name */
    const unsigned char *ext_on;     /* one per extension */
    size_t             n_exts;
    const char *const *ext_opts;     /* loaded extensions that have an options page */
    size_t             n_ext_opts;
    const char        *ua_now, *lang_now;        /* what sites see */
    int                geo_on;
    const char        *id_note;      /* result of the last identity save, or NULL */
    const char        *list_note;    /* result of the last list edit, or NULL */
    const char *const *engines;      /* search engines by name; index = url_search_engine */
    size_t             n_engines;
    int                engine;       /* the one in use; out of range selects none */
    const char        *engine_note;  /* result of the last engine choice, or NULL */
    const char        *build;        /* what the running program was built from, or NULL */
    const char        *logs_note;    /* the list of certificate logs is old, or NULL (spec/cert_log.md) */
    const char        *ext_note;     /* result of the last install/remove, or NULL */
    stp_lock           lock;         /* the master password */
    const char        *pw_note;      /* result of the last change of it, or NULL */
    int                lock_minutes; /* locks after this long unused; shown with a password set */
    stp_lists          lists_home;
    int                lists_files;  /* there are text files, whatever lists_home says */
    const char        *lists_note;   /* result of the last move, or NULL */
} stp_state;

typedef struct stp_layout {
    stp_item it[STP_MAX_ITEMS];
    int      n;
    double   side_w;                 /* width of the sidebar */
    double   total_h;                /* height of the scrolled content */
} stp_layout;

/* Lays the panel out for an area w wide, scrolled by scroll. NULL s, m or out: out is empty. */
void stp_build(const stp_state *s, double w, double scroll,
               stp_measure m, void *ctx, stp_layout *out);

/* The screen that asks for the master password before anything loads, centred in w x h. note: why
 * the last try did not open the profile, or NULL. The sidebar is empty. */
void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx, stp_layout *out);

/* The interactive item under (x, y), or NULL. The sidebar covers what scrolls under it. */
const stp_item *stp_hit(const stp_layout *l, double x, double y);

/* Keyboard focus: the next interactive item after index from in direction dir, wrapping.
 * from = -1 starts at the edge. -1 when there is none. */
int stp_step(const stp_layout *l, int from, int dir);

/* The item that does (act, arg), or -1. */
int stp_find(const stp_layout *l, int act, int arg);

/* First line of s at width w: returns where the next line starts, *len is what this line
 * shows. Breaks at spaces; a word wider than w is cut at a character. 0 only for "". */
size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len);

/* Line height of a font, px. */
double stp_line_h(stp_font f);

/* The category a query names ("cat=sites"); anything else is STP_CAT_GENERAL. */
stp_cat stp_cat_from_query(const char *query);

/* The name of a category ("general"), never NULL, and its title. */
const char *stp_cat_name(stp_cat c);
const char *stp_cat_title(stp_cat c);

/* The file behind a list ("allow.conf"), never NULL. */
const char *stp_list_file(stp_list l);

#endif
