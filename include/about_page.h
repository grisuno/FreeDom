#ifndef FREEDOM_ABOUT_PAGE_H
#define FREEDOM_ABOUT_PAGE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * about_page (ab_) -- which internal browser page an address names. Pure: no I/O.
 * The single answer shared by the omnibox, the loader and the history, so an
 * internal name never falls through to a web search. Contract: spec/about_page.md.
 */

typedef enum ab_page {
    AB_NONE = 0,       /* not an internal page */
    AB_BLANK,          /* about:blank */
    AB_PREFERENCES,    /* about:preferences (aliases: about:settings, about:config) */
    AB_ADDONS,         /* about:addons: the settings, open at the extensions */
    AB_BOOKMARKS       /* about:bookmarks (alias: about:history) */
} ab_page;

/* Classifies url (case-insensitive name). The name may be followed only by the end,
 * "?query" or "#fragment". *query (when query != NULL) receives the text after '?'
 * up to '#' or the end -- NOT terminated at '#', so its length is ab_query_len -- or
 * NULL when there is none. NULL url => AB_NONE. */
ab_page ab_classify(const char *url, const char **query);

/* Length of the query ab_classify returned (stops at '#' or the end); 0 for NULL. */
unsigned long ab_query_len(const char *query);

/* The canonical address of an internal page ("about:preferences"), or NULL for AB_NONE. */
const char *ab_canonical(ab_page p);

#endif
