#ifndef FREEDOM_URL_H
#define FREEDOM_URL_H

#include <stddef.h>

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * url — pure URL operations: validation and reference resolution.
 *
 * No I/O, no global state, no TLS stack. This is the canonical, directly
 * auditable knowledge of "what is a valid absolute https URL" and "how a
 * reference resolves against a base URL", shared by secure_fetch (HTTP redirects)
 * and link_nav (clicked hyperlinks) so the rule lives in exactly one tested place.
 *
 * Secure by Default: a non-https URL is not a representable result of
 * url_resolve_https; an http:// downgrade and every other explicit scheme are
 * rejected. Fails closed: any doubt rejects rather than degrades.
 *
 * See spec/url.md for the full contract.
 */

/* Hard cap for any single URL the browser will act on. Sized for the modern
 * web: bundler URLs on real sites carry long query strings (e.g. google's
 * /xjs/_/js/... approaches 3.5 KiB), so the classic 2 KiB ceiling silently
 * rejected legitimate subresource fetches. 8 KiB matches the de-facto server
 * limit (nginx large_client_header_buffers, Apache LimitRequestLine). */
#define URL_MAX_LEN 8192u

typedef enum url_status {
    URL_OK = 0,
    URL_ERR_NULL_ARG,   /* a required pointer was NULL, or outsz == 0 */
    URL_ERR_NOT_HTTPS,  /* not an absolute https URL / rejected scheme / empty host */
    URL_ERR_OVERFLOW,   /* the result did not fit in the caller buffer */
    URL_ERR_NOT_LOCAL   /* not a valid local file:// reference, or it escapes the base dir */
} url_status;

/* Nonzero iff s begins (case-insensitively) with "https://" and the host is
 * neither empty nor a leading '/'. NULL => 0. */
int url_is_https(const char *s);

/* Nonzero iff s begins with "<scheme>:" per RFC 3986
 * (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." ) ":"). NULL => 0. */
int url_has_scheme(const char *s);

/* Length of "https://host[:port]" within a validated absolute https URL: the
 * index of the first '/', '?' or '#' after the scheme (RFC 3986 3.2), or the whole
 * length if there is none. Assumes url passed url_validate_https. */
size_t url_authority_len(const char *url);

/* URL_OK only for a syntactically valid absolute https URL with a non-empty host.
 * url == NULL => URL_ERR_NULL_ARG; otherwise URL_ERR_NOT_HTTPS. */
url_status url_validate_https(const char *url);

/* RFC 3986 section 5.2.4 dot-segment removal on a path component: collapses "."
 * and ".." segments. Preserves a leading '/' (absolute path) and a trailing '/'.
 * NULL path/out or outsz == 0 => URL_ERR_NULL_ARG; overflow => URL_ERR_OVERFLOW. */
url_status url_remove_dot_segments(const char *path, char *out, size_t outsz);

/* Resolves reference ref against base into out (NUL-terminated), always yielding
 * an absolute https URL or failing closed. base must be a valid absolute https URL
 * (else URL_ERR_NOT_HTTPS, fail closed). Handles absolute https, scheme-relative
 * ("//host/..."), absolute-path ("/...") and relative-path references; the result
 * path is canonicalised with url_remove_dot_segments. Rejects http:// downgrade and
 * every other explicit scheme. The result is validated with url_validate_https
 * before return. NULL args / outsz == 0 => URL_ERR_NULL_ARG; overflow =>
 * URL_ERR_OVERFLOW. */
url_status url_resolve_https(const char *base, const char *ref, char *out, size_t outsz);

/* --- omnibox: classify free-form URL-bar input --- */

/* The no-JS DuckDuckGo HTML endpoint (the percent-encoded query is appended). It
 * works without scripting, which is why it is the default search target. */
#define URL_SEARCH_ENDPOINT "https://html.duckduckgo.com/html/?q="

typedef enum url_omni_kind {
    URL_OMNI_NAVIGATE = 0, /* out holds an absolute https URL to load */
    URL_OMNI_SEARCH        /* out holds the https DuckDuckGo HTML search URL */
} url_omni_kind;

/* Resolves free-form URL-bar text into an absolute https URL, deciding whether it
 * names a site to navigate or a query to search. Pure, fail-closed and Secure by
 * Default:
 *   - input that already is an absolute https URL  -> NAVIGATE (copied verbatim);
 *   - a bare host shape ("example.com", "host:8443/p", "localhost") -> NAVIGATE,
 *     prefixed with "https://";
 *   - an "http://" prefix -> NAVIGATE, UPGRADED to https (HTTPS-only; never a
 *     downgrade, and the secure scheme is the only representable one);
 *   - anything else -- whitespace, a non-http(s) scheme (so "javascript:..." is
 *     searched for, never executed), or a non-host token -> SEARCH.
 * Does NOT handle local files: the orchestrator must resolve an existing local
 * path before calling this (a pure function cannot stat the filesystem).
 * out is NUL-terminated on URL_OK. NULL args / outsz == 0 => URL_ERR_NULL_ARG;
 * a built URL that does not fit => URL_ERR_OVERFLOW. */
url_status url_omnibox(const char *input, url_omni_kind *kind, char *out, size_t outsz);

/* The search engines the omnibox can use (spec/url.md). The profile stores the number, never a
 * URL template: a typed query only ever goes to one of these literal https prefixes. */
typedef enum url_search_engine {
    URL_SE_DUCKDUCKGO = 0,   /* default: no-JS HTML endpoint */
    URL_SE_BRAVE,
    URL_SE_STARTPAGE,
    URL_SE_GOOGLE,
    URL_SE_COUNT
} url_search_engine;

/* The search of text with engine e: always a search, even of text that looks like an address. */
url_status url_search_url(const char *text, url_search_engine e, char *out, size_t outsz);

/* url_omnibox with the search prefix of engine e. An e out of range is URL_SE_DUCKDUCKGO. */
url_status url_omnibox_engine(const char *input, url_search_engine e, url_omni_kind *kind,
                              char *out, size_t outsz);

/* The query prefix, display name and host to trust of e; out of range => the default. Never NULL. */
const char *url_search_endpoint(url_search_engine e);
const char *url_search_engine_name(url_search_engine e);
const char *url_search_engine_host(url_search_engine e);

/* Rewrites a search-engine URL whose results are produced only by client-side
 * JavaScript we cannot fully run (DuckDuckGo's SPA, "duckduckgo.com/?q=...") into
 * its server-rendered no-JS equivalent (URL_SEARCH_ENDPOINT + the same query),
 * which Freedom renders directly. The query value is copied verbatim (it is already
 * percent-encoded). Only the exact SPA hosts "duckduckgo.com" / "www.duckduckgo.com"
 * with a "q" parameter are rewritten; the html./lite. no-JS hosts, the bare
 * homepage, and every other site are left untouched (returns URL_ERR_NOT_HTTPS so
 * the caller navigates the original). Google is deliberately not rewritten: it has
 * no reliable no-JS results endpoint. Pure, no I/O. url == NULL / out == NULL /
 * outsz == 0 => URL_ERR_NULL_ARG; a URL that is not a rewritable SPA search =>
 * URL_ERR_NOT_HTTPS (out untouched); overflow => URL_ERR_OVERFLOW. */
url_status url_search_rewrite(const char *url, char *out, size_t outsz);

/* --- local file:// origin (for local pages, "acting like https") --- */

/* Nonzero iff s begins (case-insensitively) with "file://" followed by an
 * absolute path ("file:///..."). NULL => 0. */
int url_is_file(const char *s);

/* Returns the absolute filesystem path inside a "file:///path" URL (i.e. the
 * "/path" part), or NULL when s is not a valid file:// URL. The pointer aliases s
 * (not owned). */
const char *url_file_path(const char *s);

/* --- WHATWG-location decomposition (for a page's JS `location.*`) --- */

/* Components of a validated absolute https URL, sliced for a JS location object.
 * Every field ALIASES the input url (not owned, valid while url is alive); lengths
 * exclude any NUL. Absent components have length 0. pathname is the literal path
 * span and is empty when the URL has no path (the location shim presents "" as "/"). */
typedef struct url_parts {
    const char *href;     size_t href_len;     /* the whole URL */
    const char *protocol; size_t protocol_len; /* "https:" */
    const char *origin;   size_t origin_len;   /* "https://host[:port]" */
    const char *host;     size_t host_len;     /* "host[:port]" */
    const char *hostname; size_t hostname_len; /* "host" (brackets kept for IPv6) */
    const char *port;     size_t port_len;     /* "" or decimal digits */
    const char *pathname; size_t pathname_len; /* "/..." or "" */
    const char *search;   size_t search_len;   /* "?..." or "" */
    const char *hash;     size_t hash_len;     /* "#..." or "" */
} url_parts;

/* Decomposes a validated absolute https URL into WHATWG-location components, each
 * field aliasing url (zero-copy). Reuses url_authority_len / url_validate_https.
 * Fail-closed and https-only (the read side of `location`; the navigate decision
 * belongs to link_nav): url == NULL / out == NULL => URL_ERR_NULL_ARG; a URL that
 * is not a valid absolute https URL => URL_ERR_NOT_HTTPS. On URL_OK every field
 * points into url. */
url_status url_split(const char *url, url_parts *out);

/* As url_split, for the read side of `location` only: also decomposes a local
 * "file:///path" URL (spec/anchor.md) -- protocol "file:", origin the opaque "null"
 * (a static string, not a span of url), host/hostname/port empty, then pathname /
 * search / hash; and an extension page's "moz-extension://{id}/path" (spec/ext_pages.md), whose
 * id is its host. A file URL with an authority ("file://host/") is refused. Never use
 * it for a network or storage decision: those take url_split (https-only). */
url_status url_split_location(const char *url, url_parts *out);

/* Extracts HTTP Basic Auth credentials from a URL of the form
 * "https://user:password@host/path..." or "https://user@host/path...".
 * On success, writes the cleaned URL (without userinfo) into out, writes the
 * username and password (owned, must be freed) into *username_out and
 * *password_out, and returns URL_OK. When there is no userinfo ("@") in the
 * URL, writes the original URL into out and sets *username_out = NULL,
 * *password_out = NULL, and returns URL_OK (not an error: the absence of
 * auth is the common case). When the URL is not absolute-https, the '@'
 * appears before the scheme (impossible), or the buffer overflows, returns
 * URL_ERR_NOT_HTTPS or URL_ERR_OVERFLOW. Pure: no I/O.
 * username_out/password_out may be NULL (don't extract, just clean). */
url_status url_extract_userinfo(const char *url, char *out, size_t outsz,
                                char **username_out, char **password_out);

/* Resolves a (relative or absolute) absolute reference ref against a "file:///dir/page"
 * base into out as a canonical "file:///..." URL. Security-critical and
 * fail-closed: the result is CONFINED to base's own directory subtree — a "../"
 * escape, an absolute path outside it, a scheme-relative ("//..") or any non-file
 * scheme (so a remote https or foreign-scheme src on a local page) yields
 * URL_ERR_NOT_LOCAL. So a hostile local document cannot auto-load /etc/passwd nor
 * phone home through an image. base must be a valid file:// URL (else
 * URL_ERR_NOT_LOCAL). Dot segments are collapsed before the confinement check.
 * NULL args / outsz == 0 => URL_ERR_NULL_ARG; overflow => URL_ERR_OVERFLOW. */
url_status url_resolve_file(const char *base, const char *ref, char *out, size_t outsz);

/* moz-extension://<id>/path (spec/ext_background.md): an extension page's own package. 1 when s
 * is such a URL with a non-empty authority. */
int url_is_extension(const char *s);

/* Resolves ref against an extension base: relative, root-relative or a moz-extension URL of the
 * SAME extension; dot segments never climb above the package root. Any other scheme, a
 * network-path reference ("//") or another extension is refused (URL_ERR_NOT_LOCAL). */
url_status url_resolve_extension(const char *base, const char *ref, char *out, size_t outsz);

/* A subresource named by a page: an extension's own page resolves inside its package, unless ref is an
 * https URL; any other base is url_resolve_https. */
url_status url_resolve_page(const char *base, const char *ref, char *out, size_t outsz);

/* Target of history.pushState/replaceState (spec/url.md 2.x): resolves ref against
 * the document base and requires the SAME origin (HTML 7.4.4). https base: resolved
 * with url_resolve_https, origin must match (else URL_ERR_NOT_HTTPS). file:// base:
 * only the query/fragment of the same file may change (ref empty or starting with
 * '?' or '#'; else URL_ERR_NOT_LOCAL). moz-extension:// base: any path of the same extension
 * (else URL_ERR_NOT_LOCAL). Empty ref => base unchanged. NULL args /
 * outsz == 0 => URL_ERR_NULL_ARG; overflow => URL_ERR_OVERFLOW. */
url_status url_history_target(const char *base, const char *ref, char *out, size_t outsz);

/* The serialized form of a hierarchical URL: with no path it has the path "/" (WHATWG URL 4.3), so
 * "https://a.org?q" is "https://a.org/?q". What a page reads as its address, and a router compares.
 * Any other URL is copied as it is. NULL args / cap == 0 => URL_ERR_NULL_ARG; no room => URL_ERR_OVERFLOW. */
url_status url_serialize(const char *url, char *out, size_t cap);

/* The URL a fetched document belongs to: where it finally came from, with the requested fragment when
 * that URL has none (Fetch 4.4). 1 = redirected, 0 = the requested document, -1 = unknown or does not
 * fit (*out is ""). Pure. */
int url_document(const char *requested, const char *final_url, char *out, size_t cap);

#endif /* FREEDOM_URL_H */
