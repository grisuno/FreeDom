/*
 * about_page (ab_) -- which internal browser page an address names.
 * Contract: spec/about_page.md.
 */

#include "about_page.h"

#include <stddef.h>

typedef struct ab_name {
    const char *name;   /* lowercase, after "about:" */
    ab_page     page;
} ab_name;

static const ab_name AB_NAMES[] = {
    { "blank",       AB_BLANK },
    { "preferences", AB_PREFERENCES },
    { "settings",    AB_PREFERENCES },
    { "config",      AB_PREFERENCES },
    { "addons",      AB_ADDONS },
    { "bookmarks",   AB_BOOKMARKS },
    { "history",     AB_BOOKMARKS },
};

static const char AB_SCHEME[] = "about:";

static char lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c; }

/* Length of the case-insensitive match of the literal lit at s, or 0 when s does not
 * start with it. */
static size_t match_ci(const char *s, const char *lit) {
    size_t i = 0;
    for (; lit[i] != '\0'; ++i)
        if (lower(s[i]) != lit[i]) return 0;
    return i;
}

ab_page ab_classify(const char *url, const char **query) {
    if (query != NULL) *query = NULL;
    if (url == NULL) return AB_NONE;
    size_t sl = match_ci(url, AB_SCHEME);
    if (sl == 0) return AB_NONE;
    const char *name = url + sl;
    for (size_t i = 0; i < sizeof AB_NAMES / sizeof AB_NAMES[0]; ++i) {
        size_t nl = match_ci(name, AB_NAMES[i].name);
        if (nl == 0) continue;
        char next = name[nl];
        if (next != '\0' && next != '?' && next != '#') continue;
        if (next == '?' && query != NULL) *query = name + nl + 1;
        return AB_NAMES[i].page;
    }
    return AB_NONE;
}

unsigned long ab_query_len(const char *query) {
    unsigned long n = 0;
    if (query == NULL) return 0;
    while (query[n] != '\0' && query[n] != '#') ++n;
    return n;
}

const char *ab_canonical(ab_page p) {
    switch (p) {
        case AB_BLANK:       return "about:blank";
        case AB_PREFERENCES: return "about:preferences";
        case AB_ADDONS:      return "about:addons";
        case AB_BOOKMARKS:   return "about:bookmarks";
        case AB_NONE:
        default:             return NULL;
    }
}
