/*
 * html_parse — implementation (Lexbor 3.0.0 backend).
 *
 * The DOM tree is walked iteratively (child/sibling/parent pointers), never
 * recursively, so attacker-controlled nesting depth cannot overflow the stack.
 * Sanitisation mutates the tree once in hp_parse; the query functions only read.
 */

#define _POSIX_C_SOURCE 200809L

#include "html_parse.h"

#include "csp.h"
#include "util.h"

#include <stdlib.h>
#include <string.h>

#include <lexbor/html/html.h>
#include <lexbor/dom/dom.h>
#include <lexbor/tag/const.h>

struct hp_document {
    lxb_html_document_t *doc;
};

/* --- helpers --- */

static char *dup_bytes(const lxb_char_t *src, size_t len) {
    if (len == (size_t)-1) return NULL; /* guard: len+1 would overflow to 0 */
    char *out = (char *)malloc(len + 1);
    if (out == NULL) return NULL;
    if (len != 0 && src != NULL) memcpy(out, src, len);
    out[len] = '\0';
    return out;
}

/* Iterative pre-order successor of node within the subtree rooted at root. */
static lxb_dom_node_t *node_next(lxb_dom_node_t *node, const lxb_dom_node_t *root) {
    if (node->first_child != NULL) return node->first_child;
    while (node != root && node->next == NULL) {
        if (node->parent == NULL) return NULL;
        node = node->parent;
    }
    if (node == root) return NULL;
    return node->next;
}

static int attr_is_event_handler(const lxb_dom_attr_t *attr) {
    size_t len = 0;
    const lxb_char_t *name = lxb_dom_attr_qualified_name(attr, &len);
    if (name == NULL || len < 3) return 0; /* "on" + at least one char */
    return (name[0] == 'o' || name[0] == 'O') && (name[1] == 'n' || name[1] == 'N');
}

static int node_is_script(const lxb_dom_node_t *node) {
    if (node->type != LXB_DOM_NODE_TYPE_ELEMENT) return 0;
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node);
    return lxb_dom_element_tag_id(el) == LXB_TAG_SCRIPT;
}

static void strip_scripts(lxb_html_document_t *document) {
    lxb_dom_node_t *root = lxb_dom_interface_node(document);
    lxb_dom_node_t **list = NULL;
    size_t count = 0, cap = 0;

    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (!node_is_script(n)) continue;
        if (count == cap) {
            size_t ncap = cap ? cap * 2 : 16;
            lxb_dom_node_t **grown = (lxb_dom_node_t **)realloc(list, ncap * sizeof *grown);
            if (grown == NULL) break; /* best effort; strip what we have */
            list = grown;
            cap = ncap;
        }
        list[count++] = n;
    }

    for (size_t i = 0; i < count; ++i) {
        lxb_dom_node_remove(list[i]);
        lxb_dom_node_destroy_deep(list[i]);
    }
    free(list);
}

/* How one <script> element executes. */
enum { SCRIPT_SKIP = 0, SCRIPT_INLINE = 1, SCRIPT_EXTERNAL = 2 };

/* Classifies a <script>: a classic program runs only when its type is absent/empty
 * or a JavaScript MIME type (essence match, type_is_javascript). Every other type
 * is a data block the browser never executes -- JSON/LD data, ES modules
 * (import/export cannot run as a classic script), and template blocks like
 * text/x-jquery-tmpl / text/html / text/template (executing their markup throws a
 * SyntaxError; this was Slashdot's "#each" errors). Fail closed: unrecognized type
 * -> skip. A src attribute makes it external (its inline body, if any, is ignored --
 * browser rule); otherwise it runs from its inline source. The parser never
 * fetches: external scripts are only REPORTED with their raw src. Mirrors
 * ctype_is_javascript in tab.c (same rule for the fetched Content-Type). */
/* HTML "the script element": type="module" (ASCII case-insensitive, whitespace
 * stripped) is an ES module; nothing else that is not a JavaScript MIME type runs. */
/* type attribute equal to word (ASCII case-insensitive, whitespace stripped). */
static int type_is(const lxb_char_t *t, size_t len, const char *word) {
    while (len > 0 && (t[0] == ' ' || t[0] == '\t' || t[0] == '\n' || t[0] == '\r' || t[0] == '\f')) {
        ++t; --len;
    }
    while (len > 0 && (t[len - 1] == ' ' || t[len - 1] == '\t' || t[len - 1] == '\n'
                       || t[len - 1] == '\r' || t[len - 1] == '\f'))
        --len;
    size_t wl = strlen(word);
    if (len != wl) return 0;
    for (size_t i = 0; i < len; ++i) {
        char c = (char)t[i];
        if (c >= 'A' && c <= 'Z') c = (char)(c + ('a' - 'A'));
        if (c != word[i]) return 0;
    }
    return 1;
}

static int type_is_module(const lxb_char_t *t, size_t len) {
    return type_is(t, len, "module");
}

/* HTML "JavaScript MIME type essence match": the type's essence (parameters dropped, as Gecko
 * does) is one of the fixed JavaScript MIME types. A substring test ran
 * text/something-not-javascript -- the GLSL blocks of get.webgl.org. */
static int type_is_javascript(const lxb_char_t *t, size_t len) {
    static const char *const JS_TYPES[] = {
        "application/ecmascript", "application/javascript", "application/x-ecmascript",
        "application/x-javascript", "text/ecmascript", "text/javascript", "text/javascript1.0",
        "text/javascript1.1", "text/javascript1.2", "text/javascript1.3", "text/javascript1.4",
        "text/javascript1.5", "text/jscript", "text/livescript", "text/x-ecmascript",
        "text/x-javascript",
    };
    size_t ess = 0;
    while (ess < len && t[ess] != ';') ++ess;
    for (size_t i = 0; i < sizeof JS_TYPES / sizeof JS_TYPES[0]; ++i)
        if (type_is(t, ess, JS_TYPES[i])) return 1;
    return 0;
}

static int script_classify(const lxb_dom_node_t *n,
                           const lxb_char_t **src, size_t *src_len, int *is_module,
                           int *is_importmap) {
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)n);
    size_t len = 0;
    *is_module = 0;
    *is_importmap = 0;
    const lxb_char_t *type =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"type", 4, &len);
    if (type != NULL && len > 0 && type_is(type, len, "importmap")) {
        /* An import map is inline JSON only: an external one does not exist in HTML. */
        size_t sl = 0;
        if (lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &sl) != NULL)
            return SCRIPT_SKIP;
        *is_importmap = 1;
        return SCRIPT_INLINE;
    }
    if (type != NULL && len > 0 && type_is_module(type, len)) {
        *is_module = 1;
    } else if (type != NULL && len > 0 && !type_is_javascript(type, len)) {
        return SCRIPT_SKIP;
    }
    size_t slen = 0;
    const lxb_char_t *s =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"src", 3, &slen);
    if (s != NULL) {
        if (slen == 0) return SCRIPT_SKIP; /* src="" names no resource */
        *src = s;
        *src_len = slen;
        return SCRIPT_EXTERNAL;
    }
    return SCRIPT_INLINE;
}

/* Collects each executable <script> as its own entry, in document order: inline
 * source for classic inline scripts, the raw src attribute for external ones.
 * Browsers run each <script> as a separate program, so the worker evaluates them
 * one by one: an uncaught exception in one script must not abort the others
 * (concatenating into a single eval would let the first failure kill them all).
 * Bounded by HP_MAX_SCRIPTS (fail-closed anti-DoS). NULL with *out_count == 0 when
 * there are none or on allocation failure; release with hp_free_scripts. */
hp_script *hp_extract_script_list(const hp_document *doc, size_t *out_count) {
    if (out_count != NULL) *out_count = 0;
    if (doc == NULL || doc->doc == NULL) return NULL;
    lxb_dom_node_t *root = lxb_dom_interface_node(doc->doc);

    hp_script *list = NULL;
    size_t count = 0, cap = 0;
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (count >= HP_MAX_SCRIPTS) break; /* fail closed: drop the excess */
        if (!node_is_script(n)) continue;
        const lxb_char_t *sattr = NULL;
        size_t slen = 0;
        int is_module = 0, is_importmap = 0;
        int cls = script_classify(n, &sattr, &slen, &is_module, &is_importmap);
        if (cls == SCRIPT_SKIP) continue;
        char  *text = NULL, *src = NULL, *type = NULL;
        size_t tl = 0;
        {
            size_t tlen = 0;
            const lxb_char_t *tval =
                lxb_dom_element_get_attribute(
                    lxb_dom_interface_element((lxb_dom_node_t *)n),
                    (const lxb_char_t *)"type", 4, &tlen);
            if (tval != NULL) type = dup_bytes(tval, tlen);
        }
        if (cls == SCRIPT_INLINE) {
            lxb_char_t *t = lxb_dom_node_text_content(n, &tl);
            if (t == NULL || tl == 0) {
                if (t != NULL) lxb_dom_document_destroy_text(n->owner_document, t);
                free(type);
                continue;
            }
            text = dup_bytes(t, tl);
            lxb_dom_document_destroy_text(n->owner_document, t);
            if (text == NULL) { free(type); hp_free_scripts(list, count); return NULL; }
        } else {
            src = dup_bytes(sattr, slen);
            if (src == NULL) { free(type); hp_free_scripts(list, count); return NULL; }
        }
        if (count == cap) {
            size_t ncap = cap ? cap * 2 : 8;
            hp_script *grown = (hp_script *)realloc(list, ncap * sizeof *grown);
            if (grown == NULL) {
                free(text); free(src); free(type);
                hp_free_scripts(list, count);
                return NULL;
            }
            list = grown; cap = ncap;
        }
        list[count].text = text;
        list[count].len  = tl;
        list[count].src  = src;
        list[count].type = type;
        size_t nl = 0;
        const lxb_char_t *nv = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"nonce", 5, &nl);
        list[count].nonce = nv != NULL ? dup_bytes(nv, nl) : NULL;
        nv = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"referrerpolicy", 14, &nl);
        list[count].rpolicy = nv != NULL ? dup_bytes(nv, nl) : NULL;
        list[count].integrity = NULL;
        const lxb_char_t *iv = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"integrity", 9, &nl);
        if (iv != NULL && (list[count].integrity = dup_bytes(iv, nl)) == NULL) {   /* never run it unchecked */
            hp_free_scripts(list, count + 1);
            return NULL;
        }
        int has_defer = 0;
        int has_async = 0;
        /* defer/async/nomodule are BOOLEAN attributes: present with no value, for
         * which get_attribute returns NULL -- presence must be asked with
         * has_attribute, or a real <script defer src=...> is never deferred. */
        lxb_dom_element_t *sel = lxb_dom_interface_element((lxb_dom_node_t *)n);
        if (src != NULL || is_module) {   /* an inline MODULE honours async too */
            has_defer = lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"defer", 5);
            has_async = lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"async", 5);
        }
        /* Per HTML spec: when both async and defer are present, async wins; a module
         * is deferred unless async, inline or external. */
        if (is_module) has_defer = 1;
        list[count].defer = has_defer && !has_async;
        list[count].async = has_async;
        list[count].module = is_module;
        list[count].importmap = is_importmap;
        list[count].nomodule = !is_module
            && lxb_dom_element_has_attribute(sel, (const lxb_char_t *)"nomodule", 8);
        count++;
    }
    if (count == 0) { free(list); return NULL; }
    if (out_count != NULL) *out_count = count;
    return list;
}

void hp_free_scripts(hp_script *scripts, size_t count) {
    if (scripts == NULL) return;
    for (size_t i = 0; i < count; ++i) {
        free(scripts[i].text);
        free(scripts[i].src);
        free(scripts[i].type);
        free(scripts[i].nonce);
        free(scripts[i].rpolicy);
        free(scripts[i].integrity);
    }
    free(scripts);
}

/* Whitespace-separated token test over a length-delimited attribute value, ASCII
 * case-insensitive: rel="preload stylesheet" has the token "stylesheet";
 * rel="notstylesheet" does not. needle must be lowercase. */
static int attr_has_token_ci(const lxb_char_t *val, size_t vlen, const char *needle) {
    size_t nlen = strlen(needle);
    size_t i = 0;
    while (i < vlen) {
        while (i < vlen && (val[i] == ' ' || val[i] == '\t' || val[i] == '\n'
                            || val[i] == '\r' || val[i] == '\f')) i++;
        size_t start = i;
        while (i < vlen && val[i] != ' ' && val[i] != '\t' && val[i] != '\n'
                        && val[i] != '\r' && val[i] != '\f') i++;
        if (i - start == nlen) {
            size_t j = 0;
            while (j < nlen && (char)(val[start + j] | 0x20) == needle[j]) j++;
            if (j == nlen) return 1;
        }
    }
    return 0;
}

/* A stylesheet <link>: rel token "stylesheet" and not "alternate"; a non-empty
 * href. On a match, href/hlen and media/mlen (NULL/0 when absent) point into the
 * element's attribute storage. Media is reported, never judged here. */
static int link_is_stylesheet(lxb_dom_element_t *el, const lxb_char_t **href, size_t *hlen,
                              const lxb_char_t **media, size_t *mlen) {
    size_t rlen = 0;
    const lxb_char_t *rel =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"rel", 3, &rlen);
    if (rel == NULL || !attr_has_token_ci(rel, rlen, "stylesheet")
        || attr_has_token_ci(rel, rlen, "alternate")) return 0;
    size_t len = 0;
    const lxb_char_t *h =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)"href", 4, &len);
    if (h == NULL || len == 0) return 0;
    *mlen = 0;
    *media = lxb_dom_element_get_attribute(el, (const lxb_char_t *)"media", 5, mlen);
    if (*mlen == 0) *media = NULL;
    *href = h;
    *hlen = len;
    return 1;
}

hp_stylesheet *hp_extract_stylesheets(const hp_document *doc, size_t *out_count) {
    if (out_count != NULL) *out_count = 0;
    if (doc == NULL || doc->doc == NULL) return NULL;
    lxb_dom_node_t *root = lxb_dom_interface_node(doc->doc);

    hp_stylesheet *list = (hp_stylesheet *)calloc(HP_MAX_STYLESHEETS, sizeof *list);
    if (list == NULL) return NULL;
    size_t count = 0;
    for (lxb_dom_node_t *n = root; n != NULL && count < HP_MAX_STYLESHEETS;
         n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_dom_element_t *el = lxb_dom_interface_element(n);
        if (lxb_dom_element_tag_id(el) != LXB_TAG_LINK) continue;
        const lxb_char_t *href = NULL, *media = NULL;
        size_t hlen = 0, mlen = 0;
        if (!link_is_stylesheet(el, &href, &hlen, &media, &mlen)) continue;
        list[count].href = dup_bytes(href, hlen);
        list[count].media = (media != NULL) ? dup_bytes(media, mlen) : NULL;
        if (list[count].href == NULL || (media != NULL && list[count].media == NULL)) {
            hp_free_stylesheets(list, count + 1);
            return NULL;
        }
        ++count;
    }
    if (count == 0) { free(list); return NULL; }
    if (out_count != NULL) *out_count = count;
    return list;
}

void hp_free_stylesheets(hp_stylesheet *sheets, size_t count) {
    if (sheets == NULL) return;
    for (size_t i = 0; i < count; ++i) { free(sheets[i].href); free(sheets[i].media); }
    free(sheets);
}

/* The next <meta http-equiv=content-security-policy content> after *at (NULL = the start), or NULL. */
static const lxb_char_t *next_meta_csp(lxb_html_document_t *document, lxb_dom_node_t **at, size_t *len) {
    static const char NAME[] = "content-security-policy";
    lxb_dom_node_t *root = lxb_dom_interface_node(document);
    for (lxb_dom_node_t *n = *at != NULL ? node_next(*at, root) : root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT || lxb_dom_node_tag_id(n) != LXB_TAG_META) continue;
        size_t el = 0;
        const lxb_char_t *eq = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"http-equiv", 10, &el);
        if (eq == NULL || el != sizeof NAME - 1 || !lexbor_str_data_ncasecmp(eq, (const lxb_char_t *)NAME, el)) continue;
        const lxb_char_t *c = lxb_dom_element_get_attribute(lxb_dom_interface_element(n), (const lxb_char_t *)"content", 7, len);
        if (c == NULL) continue;
        *at = n;
        return c;
    }
    return NULL;
}

/* Whether every such policy of the document admits them (spec/csp.md). */
static int metas_admit_handlers(lxb_html_document_t *document) {
    lxb_dom_node_t *at = NULL;
    size_t n = 0;
    for (const lxb_char_t *c; (c = next_meta_csp(document, &at, &n)) != NULL;)
        if (!csp_inline_attr_ok((const char *)c, n)) return 0;
    return 1;
}

char *hp_meta_csp(const hp_document *doc, int *bad) {
    if (bad != NULL) *bad = 0;
    if (doc == NULL || doc->doc == NULL) return NULL;
    char *o = NULL;
    size_t len = 0, n = 0;
    lxb_dom_node_t *at = NULL;
    for (const lxb_char_t *c; (c = next_meta_csp(doc->doc, &at, &n)) != NULL;) {
        char *g = n < SIZE_MAX - len - 2 ? (char *)realloc(o, len + n + 2) : NULL;
        if (g == NULL) { free(o); if (bad != NULL) *bad = 1; return NULL; }
        o = g;
        if (len > 0) o[len++] = ',';
        memcpy(o + len, c, n);
        len += n;
        o[len] = '\0';
    }
    return o;
}

static void strip_event_handlers(lxb_html_document_t *document) {
    lxb_dom_node_t *root = lxb_dom_interface_node(document);
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_dom_element_t *el = lxb_dom_interface_element(n);
        int again = 1;
        while (again) {
            again = 0;
            for (lxb_dom_attr_t *attr = lxb_dom_element_first_attribute(el);
                 attr != NULL;
                 attr = lxb_dom_element_next_attribute(attr)) {
                if (attr_is_event_handler(attr)) {
                    (void)lxb_dom_element_attr_remove(el, attr);
                    again = 1; /* iterator invalidated; restart this element */
                    break;
                }
            }
        }
    }
}

/* --- public: config & validator --- */

hp_config hp_config_default(void) {
    hp_config c;
    c.max_bytes = HP_DEFAULT_MAX_BYTES;
    c.strip_scripts = 1;
    c.strip_event_handlers = 1;
    c.scripting = 0;
    return c;
}

hp_status hp_validate_input(const char *html, size_t len, const hp_config *cfg) {
    if (html == NULL) return HP_ERR_NULL_ARG;
    size_t cap = (cfg != NULL && cfg->max_bytes != 0) ? cfg->max_bytes : HP_DEFAULT_MAX_BYTES;
    if (len == 0) return HP_ERR_EMPTY;
    if (len > cap) return HP_ERR_TOO_LARGE;
    return HP_OK;
}

/* --- public: parse --- */

hp_status hp_parse(const char *html, size_t len, const hp_config *cfg, hp_document **out) {
    if (html == NULL || out == NULL) return HP_ERR_NULL_ARG;
    *out = NULL;

    hp_config local = (cfg != NULL) ? *cfg : hp_config_default();
    if (local.max_bytes == 0) local.max_bytes = HP_DEFAULT_MAX_BYTES;

    hp_status vs = hp_validate_input(html, len, &local);
    if (vs != HP_OK) return vs;

    lxb_html_document_t *document = lxb_html_document_create();
    if (document == NULL) return HP_ERR_OOM;

    /* The scripting flag (HTML 13.2.6.4.4): when the page's scripts run, <noscript> is raw text. */
    lxb_html_document_scripting_set(document, local.scripting != 0);
    lxb_status_t st = lxb_html_document_parse(document, (const lxb_char_t *)html, len);
    if (st != LXB_STATUS_OK) {
        lxb_html_document_destroy(document);
        return HP_ERR_PARSE;
    }

    if (local.strip_scripts) strip_scripts(document);
    if (local.strip_event_handlers || !metas_admit_handlers(document)) strip_event_handlers(document);

    hp_document *wrap = (hp_document *)malloc(sizeof *wrap);
    if (wrap == NULL) {
        lxb_html_document_destroy(document);
        return HP_ERR_OOM;
    }
    wrap->doc = document;
    *out = wrap;
    return HP_OK;
}

/* --- public: queries --- */

size_t hp_element_count(const hp_document *doc) {
    if (doc == NULL || doc->doc == NULL) return 0;
    size_t c = 0;
    lxb_dom_node_t *root = lxb_dom_interface_node(doc->doc);
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT) ++c;
    }
    return c;
}

size_t hp_script_count(const hp_document *doc) {
    if (doc == NULL || doc->doc == NULL) return 0;
    size_t c = 0;
    lxb_dom_node_t *root = lxb_dom_interface_node(doc->doc);
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (node_is_script(n)) ++c;
    }
    return c;
}

size_t hp_event_handler_count(const hp_document *doc) {
    if (doc == NULL || doc->doc == NULL) return 0;
    size_t c = 0;
    lxb_dom_node_t *root = lxb_dom_interface_node(doc->doc);
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_dom_element_t *el = lxb_dom_interface_element(n);
        for (lxb_dom_attr_t *attr = lxb_dom_element_first_attribute(el);
             attr != NULL;
             attr = lxb_dom_element_next_attribute(attr)) {
            if (attr_is_event_handler(attr)) ++c;
        }
    }
    return c;
}

char *hp_extract_text(const hp_document *doc, size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    if (doc == NULL || doc->doc == NULL) return NULL;

    lxb_html_body_element_t *body = lxb_html_document_body_element(doc->doc);
    lxb_dom_node_t *node = (body != NULL)
        ? lxb_dom_interface_node(body)
        : lxb_dom_interface_node(doc->doc);

    size_t len = 0;
    lxb_char_t *text = lxb_dom_node_text_content(node, &len);
    if (text == NULL) return dup_bytes((const lxb_char_t *)"", 0);

    char *copy = dup_bytes(text, len);
    lxb_dom_document_destroy_text(lxb_dom_interface_document(doc->doc), text);
    if (copy != NULL && out_len != NULL) *out_len = len;
    return copy;
}

char *hp_get_title(const hp_document *doc, size_t *out_len) {
    if (out_len != NULL) *out_len = 0;
    if (doc == NULL || doc->doc == NULL) return NULL;

    size_t len = 0;
    const lxb_char_t *title = lxb_html_document_title(doc->doc, &len);
    if (title == NULL) return dup_bytes((const lxb_char_t *)"", 0);

    char *copy = dup_bytes(title, len);
    if (copy != NULL && out_len != NULL) *out_len = len;
    return copy;
}

/* --- public: cleanup --- */

void hp_free(char *buf) {
    free(buf);
}

void hp_document_free(hp_document *doc) {
    if (doc == NULL) return;
    if (doc->doc != NULL) lxb_html_document_destroy(doc->doc);
    free(doc);
}

const void *hp_document_root(const hp_document *doc) {
    if (doc == NULL || doc->doc == NULL) return NULL;
    return lxb_dom_interface_node(doc->doc);
}

size_t hp_line_of(const char *html, size_t hlen, const char *needle, size_t nlen, size_t *from) {
    if (html == NULL || needle == NULL || from == NULL || nlen == 0) return 0;
    if (*from > hlen || nlen > hlen - *from) return 0;
    const char *hit = NULL, *q = html + *from, *last = html + hlen - nlen;
    while (q <= last) {
        const char *c = memchr(q, needle[0], (size_t)(last - q) + 1);
        if (c == NULL) break;
        if (memcmp(c, needle, nlen) == 0) { hit = c; break; }
        q = c + 1;
    }
    if (hit == NULL) return 0;
    size_t line = 1;
    for (const char *k = html; k < hit; k++) line += (*k == '\n');
    *from = (size_t)(hit - html) + nlen;
    return line;
}
