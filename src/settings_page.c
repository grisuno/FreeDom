/*
 * settings_page (stp_) -- model, geometry and hit-test of the native settings panel.
 * Contract: spec/settings_page.md. Every visible string that is not the caller's is a literal
 * of this file.
 */

#include "settings_page.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "utf8_step.h"

#define PAD_PAGE    28.0   /* around the content column */
#define PAD_CARD    18.0
#define PAD_CARD_Y  14.0
#define GAP_CARD    16.0
#define ROW_PAD     7.0    /* above and below a row */
#define SWITCH_W    40.0   /* the switch at the right of its row, with its gap */
#define RADIO_IND   28.0   /* text of a radio or a fact starts here */
#define CTL_H       32.0   /* fields, buttons and segments */
#define CTL_GAP     8.0
#define CTL_PAD     16.0   /* each side of a button's label */
#define HOST_H      34.0
#define NAV_H       38.0
#define NAV_PAD     8.0
#define SEARCH_TOP  14.0
#define UNLOCK_W    460.0  /* the card of the unlock screen */
#define MAX_SIZE    100000.0

typedef struct cat_info { const char *name, *title; } cat_info;

static const cat_info CATS[STP_CAT_COUNT] = {
    { "general",    "General" },
    { "sites",      "Sites" },
    { "privacy",    "Privacy & Security" },
    { "network",    "Network" },
    { "identity",   "Identity" },
    { "extensions", "Extensions" },
    { "about",      "About Freedom" },
};

static const char *const LIST_FILE[STP_LIST_COUNT] = { "allow.conf", "js.conf", "block.conf" };

const char *stp_cat_name(stp_cat c) {
    return CATS[((int)c >= 0 && c < STP_CAT_COUNT) ? c : STP_CAT_GENERAL].name;
}

const char *stp_cat_title(stp_cat c) {
    return CATS[((int)c >= 0 && c < STP_CAT_COUNT) ? c : STP_CAT_GENERAL].title;
}

const char *stp_list_file(stp_list l) {
    return LIST_FILE[((int)l >= 0 && l < STP_LIST_COUNT) ? l : STP_LIST_ALLOW];
}

stp_cat stp_cat_from_query(const char *query) {
    for (const char *p = query; p != NULL && *p != '\0';) {
        size_t n = strcspn(p, "&#");
        if (n > 4 && memcmp(p, "cat=", 4) == 0)
            for (int c = 0; c < STP_CAT_COUNT; ++c)
                if (strlen(CATS[c].name) == n - 4 && memcmp(p + 4, CATS[c].name, n - 4) == 0) return (stp_cat)c;
        if (p[n] != '&') break;
        p += n + 1;
    }
    return STP_CAT_GENERAL;
}

double stp_line_h(stp_font f) {
    switch (f) {
        case STP_FONT_SMALL: return 18.0;
        case STP_FONT_H1:    return 34.0;
        case STP_FONT_H2:    return 24.0;
        default:             return 21.0;
    }
}

size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len) {
    size_t n = (s != NULL) ? strlen(s) : 0, fit = 0, word = 0;
    if (len != NULL) *len = n;
    if (n == 0 || m == NULL || m(ctx, s, n, f) <= w) return n;
    while (word < n) {                                  /* whole words first */
        size_t e = word + strcspn(s + word, " ");
        if (m(ctx, s, e, f) > w) break;
        fit = e;
        word = e + strspn(s + e, " ");
    }
    if (fit == 0) {                                     /* one word wider than the line */
        size_t e = u8_next(s, n, 0);
        do { fit = e; e = u8_next(s, n, fit); } while (fit < n && m(ctx, s, e, f) <= w);
    }
    if (len != NULL) *len = fit;
    return fit + strspn(s + fit, " ");
}

/* --- builder --- */

typedef struct builder {
    const stp_state *s;
    stp_measure      m;
    void            *ctx;
    stp_layout      *o;
    double           x, w;        /* the content column */
    double           y;           /* document position of the next row */
    double           scroll;
    const char      *find;        /* search text, or NULL */
    stp_cat          cat;
    int              titled;      /* the category's heading is out */
    int              g_n, g_hit;  /* open group: items before it, matched the search */
    double           g_y;
    int              g_card;
} builder;

static stp_item *add(builder *b, stp_kind k, stp_act act, int arg, stp_rect r) {
    stp_layout *o = b->o;
    if (o->n >= STP_MAX_ITEMS) return NULL;
    stp_item *it = &o->it[o->n++];
    memset(it, 0, sizeof *it);
    it->kind = k;
    it->act = act;
    it->arg = arg;
    r.y -= b->scroll;
    it->r = r;
    it->text_w = r.w;
    return it;
}

static char fold(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

static void match(builder *b, const char *text) {
    if (b->find == NULL || text == NULL || b->g_hit) return;
    for (; *text != '\0'; ++text) {
        size_t i = 0;
        while (b->find[i] != '\0' && fold(text[i]) == fold(b->find[i])) ++i;
        if (b->find[i] == '\0') { b->g_hit = 1; return; }
    }
}

static double height_of(const builder *b, const char *s, double w, stp_font f) {
    double h = 0.0;
    size_t len;
    while (s != NULL && *s != '\0') {
        s += stp_wrap(s, w, f, b->m, b->ctx, &len);
        h += stp_line_h(f);
    }
    return h;
}

static void text_row(builder *b, stp_kind k, stp_font f, const char *text) {
    if (text == NULL || text[0] == '\0') return;
    double w = b->w - 2.0 * PAD_CARD;
    double h = height_of(b, text, w, f);
    stp_item *it = add(b, k, STP_ACT_NONE, 0, (stp_rect){ b->x + PAD_CARD, b->y, w, h });
    if (it != NULL) it->label = text;
    match(b, text);
    b->y += h;
}

static void open_group(builder *b, const char *title, const char *hint) {
    b->g_n = b->o->n;
    b->g_y = b->y;
    b->g_hit = 0;
    if (!b->titled) {
        stp_item *h1 = add(b, STP_K_H1, STP_ACT_NONE, (int)b->cat, (stp_rect){ b->x, b->y, b->w, stp_line_h(STP_FONT_H1) });
        if (h1 != NULL) h1->label = CATS[b->cat].title;
        b->y += stp_line_h(STP_FONT_H1) + 10.0;
    }
    b->g_card = b->o->n;
    (void)add(b, STP_K_CARD, STP_ACT_NONE, 0, (stp_rect){ b->x, b->y, b->w, 0.0 });
    b->y += PAD_CARD_Y;
    text_row(b, STP_K_H2, STP_FONT_H2, title);
    if (hint != NULL) {
        text_row(b, STP_K_HINT, STP_FONT_SMALL, hint);
        b->y += 4.0;
    }
}

static void close_group(builder *b) {
    if (b->find != NULL && !b->g_hit) {                 /* not what was searched: as if never laid */
        b->o->n = b->g_n;
        b->y = b->g_y;
        return;
    }
    b->titled = 1;
    b->y += PAD_CARD_Y;
    if (b->g_card < b->o->n) {
        stp_item *c = &b->o->it[b->g_card];
        c->r.h = b->y - b->scroll - c->r.y;
    }
    b->y += GAP_CARD;
}

/* A switch (control at the right) or a radio (control at the left): the whole row is the target. */
static void choice(builder *b, stp_kind k, stp_act act, int arg, int on, const char *label, const char *sub) {
    double w = b->w - 2.0 * PAD_CARD;
    double tw = w - (k == STP_K_SWITCH ? SWITCH_W + CTL_PAD : RADIO_IND);
    double h = height_of(b, label, tw, STP_FONT_BODY) + height_of(b, sub, tw, STP_FONT_SMALL) + 2.0 * ROW_PAD;
    stp_item *it = add(b, k, act, arg, (stp_rect){ b->x + PAD_CARD, b->y, w, h });
    if (it != NULL) { it->on = on; it->label = label; it->sub = sub; it->text_w = tw; }
    match(b, label);
    match(b, sub);
    b->y += h;
}

static void opt(builder *b, stp_opt o, const char *label, const char *sub) {
    choice(b, STP_K_SWITCH, STP_ACT_OPT, (int)o, (b->s->on & (1u << (unsigned)o)) != 0, label, sub);
}

static void fact(builder *b, const char *text) {
    double w = b->w - 2.0 * PAD_CARD, tw = w - RADIO_IND;
    double h = height_of(b, text, tw, STP_FONT_BODY) + 6.0;
    stp_item *it = add(b, STP_K_FACT, STP_ACT_NONE, 0, (stp_rect){ b->x + PAD_CARD, b->y, w, h });
    if (it != NULL) { it->label = text; it->text_w = tw; }
    match(b, text);
    b->y += h;
}

static void shortcut(builder *b, const char *keys, const char *what) {
    double w = b->w - 2.0 * PAD_CARD, h = stp_line_h(STP_FONT_BODY) + 6.0;
    stp_item *it = add(b, STP_K_KEY, STP_ACT_NONE, 0, (stp_rect){ b->x + PAD_CARD, b->y, w, h });
    if (it != NULL) { it->label = what; it->sub = keys; }
    match(b, what);
    match(b, keys);
    b->y += h;
}

/* Controls of one line, left to right, wrapping when the line is full. */
typedef struct flow { double x; } flow;

static flow flow_open(builder *b) {
    b->y += 6.0;
    return (flow){ b->x + PAD_CARD };
}

static stp_item *flow_put(builder *b, flow *f, stp_kind k, stp_act act, int arg, double w, const char *label) {
    double left = b->x + PAD_CARD, room = b->w - 2.0 * PAD_CARD;
    if (w > room) w = room;
    if (f->x > left && f->x + w > left + room + 0.5) { f->x = left; b->y += CTL_H + CTL_GAP; }
    stp_item *it = add(b, k, act, arg, (stp_rect){ f->x, b->y, w, CTL_H });
    if (it != NULL) it->label = label;
    match(b, label);
    f->x += w + CTL_GAP;
    return it;
}

static void flow_close(builder *b) { b->y += CTL_H + 6.0; }

static stp_item *button(builder *b, flow *f, stp_act act, int arg, const char *label) {
    double w = b->m(b->ctx, label, strlen(label), STP_FONT_BODY) + 2.0 * CTL_PAD;
    return flow_put(b, f, STP_K_BUTTON, act, arg, w, label);
}

static void field(builder *b, stp_field id, const char *label, const char *placeholder) {
    b->y += 4.0;
    text_row(b, STP_K_TEXT, STP_FONT_BODY, label);
    stp_item *it = add(b, STP_K_FIELD, STP_ACT_FIELD, (int)id,
                       (stp_rect){ b->x + PAD_CARD, b->y + 3.0, b->w - 2.0 * PAD_CARD, CTL_H });
    if (it != NULL) { it->sub = placeholder; it->secret = id >= STP_F_PW && id <= STP_F_PW_AGAIN; }
    b->y += CTL_H + 9.0;
}

/* --- categories --- */

static void cat_general(builder *b) {
    const stp_state *s = b->s;
    open_group(b, "Appearance", "The color scheme of the browser and of pages that offer a dark version.");
    choice(b, STP_K_RADIO, STP_ACT_THEME, STP_THEME_LIGHT, s->theme == STP_THEME_LIGHT, "Light", NULL);
    choice(b, STP_K_RADIO, STP_ACT_THEME, STP_THEME_DARK, s->theme == STP_THEME_DARK, "Dark", NULL);
    choice(b, STP_K_RADIO, STP_ACT_THEME, STP_THEME_SEPIA, s->theme == STP_THEME_SEPIA, "Sepia",
           "Warm paper colors for long reading.");
    opt(b, STP_OPT_FORCE_COLORS, "Override the colors chosen by pages", "Every page uses the colors of the theme.");
    close_group(b);

    open_group(b, "Content", "Off by default: a page is text first. Trusted sites always get their images and styles.");
    opt(b, STP_OPT_IMAGES, "Load images on every site", NULL);
    opt(b, STP_OPT_CSS, "Apply page styles on every site", NULL);
    opt(b, STP_OPT_READER, "Distraction-free view", "Hides navigation and boilerplate and centers the text.");
    opt(b, STP_OPT_SMOOTH, "Smooth scrolling", NULL);
    close_group(b);

    if (s->engines != NULL && s->n_engines > 0) {
        open_group(b, "Search engine", "What the address bar searches when you type words instead of an address.");
        for (size_t e = 0; e < s->n_engines && e < STP_MAX_ENGINES; ++e)
            if (s->engines[e] != NULL)
                choice(b, STP_K_RADIO, STP_ACT_ENGINE, (int)e, s->engine == (int)e, s->engines[e], NULL);
        text_row(b, STP_K_HINT, STP_FONT_SMALL, s->engine_note);
        close_group(b);
    }

    open_group(b, "Zoom", NULL);
    flow f = flow_open(b);
    (void)button(b, &f, STP_ACT_ZOOM, -1, "-");
    (void)button(b, &f, STP_ACT_ZOOM, 0, s->zoom != NULL ? s->zoom : "100%");
    (void)button(b, &f, STP_ACT_ZOOM, 1, "+");
    flow_close(b);
    close_group(b);
}

/* Where the lists are kept: they say which sites the user trusts (spec/site_lists.md). */
static void group_lists_home(builder *b) {
    const stp_state *s = b->s;
    open_group(b, "Where these lists are kept",
               s->lists_home == STP_LISTS_SESSION ? "Nowhere: this session is not saving anything. What you change lasts until you close Freedom."
             : s->lists_home == STP_LISTS_SEALED && !s->lists_files
                   ? "Encrypted, with the rest of your profile. As text files you can edit them by hand, and anyone who sees "
                     "this disk can read which sites you trust."
                   : "In text files you can edit by hand (allow.conf, js.conf, block.conf). Anyone who sees this disk can read "
                     "which sites you trust. Encrypting them moves them into your profile and deletes the files.");
    text_row(b, STP_K_TEXT, STP_FONT_BODY, s->lists_note);
    if (s->lists_home != STP_LISTS_SESSION) {
        flow f = flow_open(b);
        if (s->lists_home == STP_LISTS_FILES || s->lists_files) {
            stp_item *it = button(b, &f, STP_ACT_LISTS_SEAL, 0, "Encrypt these lists");
            if (it != NULL) it->on = 1;
        } else {
            (void)button(b, &f, STP_ACT_LISTS_FILES, 0, "Keep them as text files");
        }
        flow_close(b);
    }
    close_group(b);
}

static void cat_sites(builder *b) {
    static const char *const TAB[STP_LIST_COUNT] = { "Trusted", "JavaScript", "Blocked" };
    static const char *const WHAT[STP_LIST_COUNT] = {
        "Trusted sites load images, styles and third-party resources, and may use older encryption. "
        "Their certificate is always verified.",
        "Sites that may run JavaScript. A site that is also trusted gets the full web platform: network "
        "requests, sign-in windows and cookies for the session.",
        "Sites that are never contacted, not even by other pages. Trusted sites win over this list.",
    };
    const stp_state *s = b->s;
    stp_list l = ((int)s->list >= 0 && s->list < STP_LIST_COUNT) ? s->list : STP_LIST_ALLOW;
    open_group(b, "Site permissions", WHAT[l]);
    flow f = flow_open(b);
    for (int i = 0; i < STP_LIST_COUNT; ++i) {
        double w = b->m(b->ctx, TAB[i], strlen(TAB[i]), STP_FONT_BODY) + 2.0 * CTL_PAD;
        stp_item *it = flow_put(b, &f, STP_K_SEGMENT, STP_ACT_LIST, i, w, TAB[i]);
        if (it != NULL) it->on = ((int)l == i);
    }
    flow_close(b);
    b->y += 4.0;
    f = flow_open(b);
    double aw = b->m(b->ctx, "Add", 3, STP_FONT_BODY) + 2.0 * CTL_PAD;
    double fw = b->w - 2.0 * PAD_CARD - aw - CTL_GAP;
    stp_item *it = flow_put(b, &f, STP_K_FIELD, STP_ACT_FIELD, STP_F_HOST, fw > 80.0 ? fw : 80.0, NULL);
    if (it != NULL) it->sub = "Search the list, or type a site to add (example.com)";
    it = button(b, &f, STP_ACT_HOST_ADD, 0, "Add");
    if (it != NULL) it->on = 1;
    flow_close(b);
    text_row(b, STP_K_HINT, STP_FONT_SMALL, s->list_note);
    for (size_t i = 0; s->hosts != NULL && i < s->n_hosts && i < STP_MAX_HOSTS; ++i) {
        stp_rect r = { b->x + PAD_CARD, b->y, b->w - 2.0 * PAD_CARD, HOST_H };
        it = add(b, STP_K_HOST, STP_ACT_NONE, (int)i, r);
        if (it != NULL) { it->label = s->hosts[i]; it->text_w = r.w - HOST_H; }
        match(b, s->hosts[i]);
        (void)add(b, STP_K_REMOVE, STP_ACT_HOST_DEL, (int)i, (stp_rect){ r.x + r.w - HOST_H, r.y, HOST_H, HOST_H });
        b->y += HOST_H;
    }
    if (s->n_hosts == 0) text_row(b, STP_K_TEXT, STP_FONT_BODY, "No site here.");
    text_row(b, STP_K_HINT, STP_FONT_SMALL, s->hosts_more);
    close_group(b);

    open_group(b, "Third-party hosts of trusted sites",
               "When a trusted site loads something from another host, trust that host too, so the site looks "
               "right. A blocked host stays blocked.");
    opt(b, STP_OPT_AA_CSS, "Stylesheets", NULL);
    opt(b, STP_OPT_AA_JS, "Scripts", NULL);
    opt(b, STP_OPT_AA_RES, "Images, fonts, media and data", NULL);
    close_group(b);
    group_lists_home(b);
}

static void group_password(builder *b) {
    const stp_state *s = b->s;
    const int has = s->lock == STP_LOCK_SET;
    open_group(b, "Master password",
               has ? "Freedom asks for it when it starts. Without it nobody reads your history, bookmarks, settings or "
                     "cache, not even with a copy of this disk. It cannot be recovered: if you forget it, they are lost."
                   : "What Freedom saves is encrypted, but the key is saved next to it: whoever copies the whole folder can "
                     "read it. A master password locks that key. It cannot be recovered: if you forget it, your history, "
                     "bookmarks and settings are lost.");
    text_row(b, STP_K_TEXT, STP_FONT_BODY, s->pw_note);   /* above the fields: they come and go */
    if (s->lock == STP_LOCK_NA) {
        text_row(b, STP_K_TEXT, STP_FONT_BODY, "Not available: this session is not saving anything.");
    } else {
        text_row(b, STP_K_TEXT, STP_FONT_BODY, s->lists_note);
        if (s->lists_home != STP_LISTS_SESSION && (s->lists_home == STP_LISTS_FILES || s->lists_files)) {
            text_row(b, STP_K_TEXT, STP_FONT_BODY, "Your site lists are still in text files, which no password protects.");
            flow g = flow_open(b);
            (void)button(b, &g, STP_ACT_LISTS_SEAL, 0, "Encrypt these lists");
            flow_close(b);
        }
        if (has) field(b, STP_F_PW, "Current password", NULL);
        field(b, STP_F_PW_NEW, has ? "New password" : "Password", "At least 8 characters; several words are better");
        field(b, STP_F_PW_AGAIN, "The same one again", NULL);
        flow f = flow_open(b);
        stp_item *it = button(b, &f, STP_ACT_PW_SAVE, 0, has ? "Change password" : "Set password");
        if (it != NULL) it->on = 1;
        if (has) (void)button(b, &f, STP_ACT_PW_REMOVE, 0, "Remove password");
        flow_close(b);
    }
    close_group(b);
    if (!has) return;
    open_group(b, "Lock Freedom when it is not used",
               "The window is covered until you type the master password. Your pages stay open behind it. Watching "
               "a video in full screen counts as use. Ctrl+Shift+L locks it at once.");
    static const struct { int min; const char *label; } AFTER[] = {
        { 1, "After 1 minute" }, { 5, "After 5 minutes" }, { 15, "After 15 minutes" }, { 60, "After 1 hour" }, { 0, "Never" } };
    for (size_t i = 0; i < sizeof AFTER / sizeof AFTER[0]; ++i)
        choice(b, STP_K_RADIO, STP_ACT_LOCK_AFTER, AFTER[i].min, s->lock_minutes == AFTER[i].min, AFTER[i].label, NULL);
    opt(b, STP_OPT_LOCK_DROP, "Close the pages while it is locked",
        "Nothing of them stays in memory. Each one loads again when you come back: what you were typing in it is lost.");
    close_group(b);
}

static void cat_privacy(builder *b) {
    const stp_state *s = b->s;
    open_group(b, "JavaScript", "Scripts run in a sandboxed process without network access, unless the site is "
                                "on both the Trusted and the JavaScript lists.");
    choice(b, STP_K_RADIO, STP_ACT_JS, STP_JS_OFF, s->js == STP_JS_OFF, "Off", "No page runs scripts.");
    choice(b, STP_K_RADIO, STP_ACT_JS, STP_JS_ALLOWLIST, s->js == STP_JS_ALLOWLIST,
           "Only on the sites of the JavaScript list (recommended)", NULL);
    choice(b, STP_K_RADIO, STP_ACT_JS, STP_JS_ON, s->js == STP_JS_ON, "On every site", "The least private choice.");
    close_group(b);

    open_group(b, "Saved data", s->saved);
    opt(b, STP_OPT_HISTORY, "Remember browsing history", "Encrypted, on this device only. Turning it off also forgets it.");
    opt(b, STP_OPT_CACHE, "Keep an encrypted cache of page files", "Faster visits. Turning it off also empties it.");
    flow f = flow_open(b);
    (void)button(b, &f, STP_ACT_CLEAR_HISTORY, 0, "Clear history");
    (void)button(b, &f, STP_ACT_CLEAR_CACHE, 0, "Clear cache");
    flow_close(b);
    close_group(b);

    group_password(b);

    open_group(b, "Google", NULL);
    opt(b, STP_OPT_NO_GOOGLE, "Refuse every Google server",
        "Search, YouTube, fonts, reCAPTCHA, analytics, the Chrome Web Store: nothing connects to them, not even from "
        "a trusted site. Sites that need them, some sign-ins among them, stop working.");
    close_group(b);

    open_group(b, "Always on", "Guarantees that no setting turns off.");
    fact(b, "TLS 1.3 with hybrid post-quantum key exchange preferred; older encryption only on trusted sites.");
    fact(b, "Certificates are always verified, also on trusted sites.");
    text_row(b, STP_K_TEXT, STP_FONT_BODY, b->s->logs_note);
    fact(b, "Third-party trackers are blocked, and a web page never reaches your local network.");
    fact(b, "Every page runs in its own sandboxed process, with no access to the network or your files.");
    fact(b, "WebRTC is off: your IP address does not leak.");
    fact(b, "No telemetry, crash reports or update pings.");
    close_group(b);
}

static void cat_network(builder *b) {
    open_group(b, "Site names", NULL);
    opt(b, STP_OPT_DOH, "Look up site names over an encrypted connection",
        "Your internet provider no longer sees the names you look up; Quad9 (9.9.9.9), a non-profit resolver, does instead. "
        "Names that exist only on your local network stop working. Tor and I2P look up their own.");
    close_group(b);
    open_group(b, "Tor", "Needs a Tor proxy running on this computer. Takes effect on the next page load.");
    opt(b, STP_OPT_TOR, "Route all traffic through Tor",
        ".onion addresses become reachable and every site sees a Tor exit instead of your address.");
    close_group(b);
    open_group(b, "I2P", "Needs an I2P router with its HTTP proxy on this computer.");
    opt(b, STP_OPT_I2P, "Reach .i2p sites through I2P", NULL);
    close_group(b);
    open_group(b, "Compatibility", NULL);
    opt(b, STP_OPT_IMPERSONATE, "Use a common browser's TLS handshake",
        "Only on sites that are both trusted and allowed to run JavaScript. The certificate is still verified.");
    close_group(b);
}

static void cat_identity(builder *b) {
    const stp_state *s = b->s;
    open_group(b, "What sites see", "The default identity is the same for every Freedom user: that is what keeps you "
                                    "in the crowd. Anything you change here makes you easier to tell apart.");
    field(b, STP_F_UA, "User-Agent", s->ua_now);
    field(b, STP_F_LANG, "Languages, comma separated", s->lang_now);
    close_group(b);
    open_group(b, "Location", "Only sites on both the Trusted and the JavaScript lists can ask, and they get exactly "
                              "this place: no sensor or network lookup is ever used. Empty turns it off.");
    field(b, STP_F_LAT, "Latitude", s->geo_on ? NULL : "Off");
    field(b, STP_F_LON, "Longitude", s->geo_on ? NULL : "Off");
    field(b, STP_F_ACC, "Accuracy, in meters", s->geo_on ? NULL : "Off");
    close_group(b);
    open_group(b, "Apply", NULL);
    flow f = flow_open(b);
    stp_item *it = button(b, &f, STP_ACT_ID_SAVE, 0, "Save identity");
    if (it != NULL) it->on = 1;
    (void)button(b, &f, STP_ACT_ID_RESET, 0, "Restore the default identity");
    flow_close(b);
    text_row(b, STP_K_HINT, STP_FONT_SMALL, s->id_note);
    close_group(b);
}

const char *stp_store_url(int store) {
    static const char *const URL[STP_STORE_COUNT] = {
        "https://addons.mozilla.org/firefox/extensions/",
        "https://chromewebstore.google.com/category/extensions",
    };
    return (store >= 0 && store < STP_STORE_COUNT) ? URL[store] : NULL;
}

static void cat_extensions(builder *b) {
    const stp_state *s = b->s;
    open_group(b, "Add extensions", "Freedom runs extensions made for Firefox, Chrome and Brave. Open a store and press its "
                                    "\"Add\" button, or choose a package you already have (.xpi, .crx or .zip). Freedom shows "
                                    "what the extension can do and asks before it installs anything.");
    flow g = flow_open(b);
    stp_item *it = button(b, &g, STP_ACT_EXT_STORE, STP_STORE_FIREFOX, "Firefox Add-ons");
    if (it != NULL) it->on = 1;
    it = button(b, &g, STP_ACT_EXT_STORE, STP_STORE_CHROME, "Chrome Web Store");
    if (it != NULL) it->on = 1;
    (void)button(b, &g, STP_ACT_EXT_FILE, 0, "Install from file\xE2\x80\xA6");
    flow_close(b);
    close_group(b);
    open_group(b, "Installed extensions", "A change applies to the pages you open next.");
    text_row(b, STP_K_HINT, STP_FONT_SMALL, s->ext_note);
    size_t n = (s->exts != NULL && s->ext_on != NULL) ? s->n_exts : 0;
    for (size_t i = 0; i < n && i < STP_MAX_EXTS; ++i) {
        int at = b->o->n;
        choice(b, STP_K_SWITCH, STP_ACT_EXT, (int)i, s->ext_on[i] != 0, s->exts[i], NULL);
        if (at >= b->o->n) continue;
        stp_item *sw = &b->o->it[at];               /* the switch leaves room for its remove cross */
        sw->r.w -= HOST_H;
        sw->text_w -= HOST_H;
        (void)add(b, STP_K_REMOVE, STP_ACT_EXT_REMOVE, (int)i,
                  (stp_rect){ sw->r.x + sw->r.w, sw->r.y + b->scroll + (sw->r.h - HOST_H) / 2.0, HOST_H, HOST_H });
    }
    if (n == 0) text_row(b, STP_K_TEXT, STP_FONT_BODY, "No extension installed.");
    close_group(b);
    if (s->ext_opts != NULL && s->n_ext_opts > 0) {
        open_group(b, "Extension options", NULL);
        flow f = flow_open(b);
        for (size_t i = 0; i < s->n_ext_opts && i < STP_MAX_EXTS; ++i)
            if (s->ext_opts[i] != NULL) (void)button(b, &f, STP_ACT_EXT_OPTIONS, (int)i, s->ext_opts[i]);
        flow_close(b);
        close_group(b);
    }
}

static void cat_about(builder *b) {
    open_group(b, "Freedom", "A web browser written from scratch in C, private and secure by default. What cannot be "
                             "audited does not get in.");
    fact(b, "Network: libcurl and OpenSSL with post-quantum hybrid key exchange.");
    fact(b, "Pages: Lexbor parser, with a CSS and layout engine of its own.");
    fact(b, "JavaScript: QuickJS-ng in a seccomp sandbox.");
    fact(b, "Text: HarfBuzz and FreeType, drawn with Cairo on Wayland.");
    close_group(b);
    if (b->s->build != NULL) {
        open_group(b, "Version", "The commit this program was built from. An older one than the source tree means it was "
                                 "not installed again.");
        text_row(b, STP_K_TEXT, STP_FONT_BODY, b->s->build);
        text_row(b, STP_K_TEXT, STP_FONT_BODY, b->s->logs_note);
        close_group(b);
    }
    open_group(b, "Keyboard shortcuts", NULL);
    shortcut(b, "Ctrl+L", "Address bar");
    shortcut(b, "Ctrl+T / Ctrl+W", "New tab / close tab");
    shortcut(b, "Ctrl+Shift+T", "Reopen closed tab");
    shortcut(b, "Ctrl+Tab, Ctrl+1\xE2\x80\xA6" "9", "Switch tab");
    shortcut(b, "Alt+Left / Alt+Right", "Back / forward");
    shortcut(b, "Ctrl+R, F5", "Reload");
    shortcut(b, "F11", "Full screen");
    shortcut(b, "Ctrl+F, F3", "Find in page");
    shortcut(b, "Ctrl+B", "Bookmark this page");
    shortcut(b, "Ctrl+Shift+A / J / B", "Trust / allow JavaScript / block this site");
    shortcut(b, "Ctrl+D", "Distraction-free view");
    shortcut(b, "Ctrl+P / Ctrl+Shift+P", "Save as PDF / PNG");
    shortcut(b, "Ctrl + / Ctrl - / Ctrl 0", "Zoom");
    shortcut(b, "F12", "Freebug console");
    close_group(b);
}

static void build_cat(builder *b, stp_cat c) {
    b->cat = c;
    b->titled = 0;
    switch (c) {
        case STP_CAT_SITES:      cat_sites(b); break;
        case STP_CAT_PRIVACY:    cat_privacy(b); break;
        case STP_CAT_NETWORK:    cat_network(b); break;
        case STP_CAT_IDENTITY:   cat_identity(b); break;
        case STP_CAT_EXTENSIONS: cat_extensions(b); break;
        case STP_CAT_ABOUT:      cat_about(b); break;
        default:                 cat_general(b); break;
    }
}

static double sane(double v) { return (isfinite(v) && v >= 1.0) ? (v < MAX_SIZE ? v : MAX_SIZE) : 1.0; }

void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout *out) {
    if (out == NULL) return;
    out->n = 0;
    out->side_w = out->total_h = 0.0;
    if (s == NULL || m == NULL) return;
    w = sane(w);
    if (!isfinite(scroll) || scroll < 0.0) scroll = 0.0;
    stp_cat cat = ((int)s->cat >= 0 && s->cat < STP_CAT_COUNT) ? s->cat : STP_CAT_GENERAL;
    int narrow = w < STP_COMPACT_W;
    const char *find = (!narrow && s->search != NULL) ? s->search + strspn(s->search, " ") : "";
    out->side_w = narrow ? STP_SIDE_NARROW : STP_SIDE_W;

    builder b = { .s = s, .m = m, .ctx = ctx, .o = out, .find = (find[0] != '\0') ? find : NULL };
    double ny = SEARCH_TOP;
    if (!narrow) {
        stp_item *q = add(&b, STP_K_FIELD, STP_ACT_FIELD, STP_F_SEARCH,
                          (stp_rect){ NAV_PAD + 4.0, ny, out->side_w - 2.0 * (NAV_PAD + 4.0), CTL_H });
        if (q != NULL) { q->sub = "Find in Settings"; q->fixed = 1; }
        ny += CTL_H + 14.0;
    }
    for (int c = 0; c < STP_CAT_COUNT; ++c, ny += NAV_H + 2.0) {
        stp_item *it = add(&b, STP_K_NAV, STP_ACT_CAT, c, (stp_rect){ NAV_PAD, ny, out->side_w - 2.0 * NAV_PAD, NAV_H });
        if (it == NULL) break;
        it->fixed = 1;
        it->icon = c;
        it->on = (b.find == NULL && (int)cat == c);
        it->label = narrow ? NULL : CATS[c].title;
    }

    double room = w - out->side_w;
    double pad = narrow ? PAD_PAGE / 2.0 : PAD_PAGE;
    b.w = room - 2.0 * pad;
    if (b.w > STP_COLUMN_W) b.w = STP_COLUMN_W;
    if (b.w < 2.0 * PAD_CARD + 120.0) b.w = 2.0 * PAD_CARD + 120.0;
    b.x = out->side_w + pad + ((room - 2.0 * pad > b.w) ? (room - 2.0 * pad - b.w) / 2.0 : 0.0);
    b.y = PAD_PAGE - 4.0;
    b.scroll = scroll;
    int first = out->n;
    if (b.find == NULL) build_cat(&b, cat);
    else for (int c = 0; c < STP_CAT_COUNT; ++c) build_cat(&b, (stp_cat)c);
    if (out->n == first) {
        stp_item *it = add(&b, STP_K_TEXT, STP_ACT_NONE, 0, (stp_rect){ b.x, b.y, b.w, stp_line_h(STP_FONT_BODY) });
        if (it != NULL) it->label = "No setting matches your search.";
        b.y += stp_line_h(STP_FONT_BODY);
    }
    out->total_h = b.y + PAD_PAGE;
}

void stp_build_unlock(const char *note, int midway, double w, double h, stp_measure m, void *ctx, stp_layout *out) {
    if (out == NULL) return;
    out->n = 0;
    out->side_w = out->total_h = 0.0;
    if (m == NULL) return;
    static const stp_state NONE;
    w = sane(w);
    h = sane(h);
    builder b = { .s = &NONE, .m = m, .ctx = ctx, .o = out, .titled = 1 };
    b.w = w - PAD_PAGE;
    if (b.w > UNLOCK_W) b.w = UNLOCK_W;
    if (b.w < 2.0 * PAD_CARD + 120.0) b.w = 2.0 * PAD_CARD + 120.0;
    b.x = w > b.w ? (w - b.w) / 2.0 : 0.0;
    open_group(&b, "Freedom is locked", midway == 2 ? "Your pages were closed. They load again when you type your master password."
                                       : midway ? "Your pages are still open. Type your master password to go back to them."
                                                 : "Your history, bookmarks and settings are encrypted with your master password.");
    field(&b, STP_F_PW, "Master password", NULL);
    text_row(&b, STP_K_TEXT, STP_FONT_BODY, note);
    flow f = flow_open(&b);
    stp_item *it = button(&b, &f, STP_ACT_UNLOCK, 0, "Unlock");
    if (it != NULL) it->on = 1;
    if (!midway) (void)button(&b, &f, STP_ACT_UNLOCK_SKIP, 0, "Continue without my profile");
    (void)button(&b, &f, STP_ACT_QUIT, 0, "Quit");
    flow_close(&b);
    if (!midway) text_row(&b, STP_K_HINT, STP_FONT_SMALL, "Without your profile Freedom starts with its default settings and saves nothing.");
    close_group(&b);
    out->total_h = b.y - GAP_CARD;
    double dy = h > out->total_h ? (h - out->total_h) / 2.0 : 0.0;
    for (int i = 0; i < out->n; ++i) out->it[i].r.y += dy;
}

const stp_item *stp_hit(const stp_layout *l, double x, double y) {
    if (l == NULL || !(x >= 0.0) || !(y >= 0.0)) return NULL;
    int side = x < l->side_w;
    for (int i = 0; i < l->n; ++i) {
        const stp_item *it = &l->it[i];
        if (it->act == STP_ACT_NONE || it->fixed != side) continue;
        if (x >= it->r.x && x < it->r.x + it->r.w && y >= it->r.y && y < it->r.y + it->r.h) return it;
    }
    return NULL;
}

int stp_step(const stp_layout *l, int from, int dir) {
    if (l == NULL || l->n <= 0) return -1;
    int d = dir < 0 ? -1 : 1;
    int i = (from >= 0 && from < l->n) ? from : (d > 0 ? -1 : l->n);
    for (int k = 0; k < l->n; ++k) {
        i = (i + d + l->n) % l->n;
        if (l->it[i].act != STP_ACT_NONE) return i;
    }
    return -1;
}

int stp_find(const stp_layout *l, int act, int arg) {
    for (int i = 0; l != NULL && act != STP_ACT_NONE && i < l->n; ++i)
        if (l->it[i].act == act && l->it[i].arg == arg) return i;
    return -1;
}
