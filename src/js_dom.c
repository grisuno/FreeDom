/*
 * js_dom — implementation of the DOM <-> JS bridge.
 *
 * Installs a frozen, read-only `dom` global into a js_sandbox context. The
 * dom_index lives in the engine's context opaque (unreachable from JS); native
 * functions retrieve it and proxy to the dom queries. Nodes are opaque integer
 * handles validated on every call; no live engine/node object is exposed.
 */

#define _GNU_SOURCE

#include "js_dom.h"

#include "dom.h"
#include "freebug.h"
#include "html_parse.h"
#include "js_sandbox.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "quickjs.h"
#include "web_storage.h"
#include "sel_syntax.h"
#include "js_cssom.h"
#include "js_dom_internal.h"

jd_opaque *jd_opaque_get(JSContext *ctx) {
    return (jd_opaque *)JS_GetContextOpaque(ctx);
}

dom_index *jd_idx(JSContext *ctx) {
    jd_opaque *o = jd_opaque_get(ctx);
    return (o != NULL) ? o->idx : NULL;
}


/* Coerces a JS argument to a node handle. Returns -1 with a pending exception
 * if coercion threw; otherwise stores the handle (out-of-range values stay
 * out of range and are rejected later by the dom validators). */
int jd_handle(JSContext *ctx, JSValueConst v, dom_node_id *out) {
    int64_t n;
    if (JS_ToInt64(ctx, &n, v) != 0) return -1;
    *out = (n < 0 || n > 0xFFFFFFFELL) ? DOM_NODE_NONE : (dom_node_id)n;
    return 0;
}

JSValue jd_handle_or_null(JSContext *ctx, dom_node_id h) {
    return (h == DOM_NODE_NONE) ? JS_NULL : JS_NewInt64(ctx, (int64_t)h);
}

/* --- native methods --- */

static JSValue m_node_count(JSContext *ctx, JSValueConst this_val,
                            int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    return JS_NewInt64(ctx, (int64_t)dom_node_count(jd_idx(ctx)));
}

static JSValue m_get_element_by_id(JSContext *ctx, JSValueConst this_val,
                                   int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    const char *s = JS_ToCString(ctx, argv[0]);
    if (s == NULL) return JS_EXCEPTION;
    dom_node_id h = dom_get_tree_by_id(jd_idx(ctx), s);
    JS_FreeCString(ctx, s);
    return jd_handle_or_null(ctx, h);
}

/* Shared body for getByTag / getByClass (by_class selected by the flag). */
static JSValue jd_query_list(JSContext *ctx, JSValueConst arg, int by_class) {
    const dom_index *idx = jd_idx(ctx);
    const char *s = JS_ToCString(ctx, arg);
    if (s == NULL) return JS_EXCEPTION;

    size_t total = by_class ? dom_get_by_class(idx, s, NULL, 0)
                            : dom_get_by_tag(idx, s, NULL, 0);

    JSValue arr = JS_NewArray(ctx);
    if (JS_IsException(arr)) { JS_FreeCString(ctx, s); return arr; }

    if (total > 0) {
        dom_node_id *buf = (dom_node_id *)calloc(total, sizeof *buf);
        if (buf == NULL) {
            JS_FreeCString(ctx, s);
            JS_FreeValue(ctx, arr);
            return JS_ThrowOutOfMemory(ctx);
        }
        size_t n = by_class ? dom_get_by_class(idx, s, buf, total)
                            : dom_live_by_tag(idx, s, buf, total);
        if (n > total) n = total;
        uint32_t k = 0;   /* a document-wide list holds the document's tree, never a shadow tree */
        for (size_t i = 0; i < n; ++i) {
            if (dom_in_shadow_tree(idx, buf[i])) continue;
            JS_SetPropertyUint32(ctx, arr, k++, JS_NewInt64(ctx, (int64_t)buf[i]));
        }
        free(buf);
    }
    JS_FreeCString(ctx, s);
    return arr;
}

static JSValue m_get_by_tag(JSContext *ctx, JSValueConst this_val,
                            int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    return jd_query_list(ctx, argv[0], 0);
}

static JSValue m_get_by_class(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    return jd_query_list(ctx, argv[0], 1);
}

static JSValue m_tag_name(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    size_t len = 0;
    const char *t = dom_tag_name(jd_idx(ctx), h, &len);
    return (t == NULL) ? JS_NULL : JS_NewStringLen(ctx, t, len);
}

static JSValue m_get_attribute(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    const char *name = JS_ToCString(ctx, argv[1]);
    if (name == NULL) return JS_EXCEPTION;
    size_t len = 0;
    const char *v = dom_get_attribute(jd_idx(ctx), h, name, &len);
    JS_FreeCString(ctx, name);
    return (v == NULL) ? JS_NULL : JS_NewStringLen(ctx, v, len);
}

static JSValue m_parent(JSContext *ctx, JSValueConst this_val,
                        int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return jd_handle_or_null(ctx, dom_parent(jd_idx(ctx), h));
}

static JSValue m_first_child(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return jd_handle_or_null(ctx, dom_tree_child_node(jd_idx(ctx), h, 0, 1));
}

/* Node-level navigation (text and comments included, spec/dom.md 9). */
static JSValue m_node_kind(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return JS_NewInt32(ctx, dom_node_kind(jd_idx(ctx), h));
}

static JSValue m_child_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return jd_handle_or_null(ctx, dom_tree_child_node(jd_idx(ctx), h, JS_ToBool(ctx, argv[1]), 0));
}

static JSValue m_sibling_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return jd_handle_or_null(ctx, dom_tree_sibling_node(jd_idx(ctx), h, JS_ToBool(ctx, argv[1]), 0));
}

/* __dom.createChar(kind 3|8, text): a detached text/comment node handle. */
static JSValue m_create_char(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    int32_t kind = 0;
    if (JS_ToInt32(ctx, &kind, argv[0]) != 0) return JS_EXCEPTION;
    size_t len = 0;
    const char *t = JS_ToCStringLen(ctx, &len, argv[1]);
    if (t == NULL) return JS_EXCEPTION;
    dom_node_id id = DOM_NODE_NONE;
    dom_status st = dom_create_char_node(jd_idx(ctx), kind, t, len, &id);
    JS_FreeCString(ctx, t);
    if (st == DOM_ERR_OOM) return JS_ThrowOutOfMemory(ctx);
    return jd_handle_or_null(ctx, st == DOM_OK ? id : DOM_NODE_NONE);
}

static JSValue m_next_sibling(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return jd_handle_or_null(ctx, dom_tree_sibling_node(jd_idx(ctx), h, 0, 1));
}

static JSValue m_precedes(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id a, b;
    if (jd_handle(ctx, argv[0], &a) < 0) return JS_EXCEPTION;
    if (jd_handle(ctx, argv[1], &b) < 0) return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_precedes(jd_idx(ctx), a, b));
}

/* --- mutators (live JS): backed by the memory-safe dom_set_* (detach, never free) --- */

static JSValue m_text_content(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    size_t len = 0;
    const char *t = dom_tree_text_content(jd_idx(ctx), h, &len);
    return (t == NULL) ? JS_NewString(ctx, "") : JS_NewStringLen(ctx, t, len);
}

static JSValue m_set_text(JSContext *ctx, JSValueConst this_val,
                          int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    size_t len = 0;
    const char *s = JS_ToCStringLen(ctx, &len, argv[1]);
    if (s == NULL) return JS_EXCEPTION;
    dom_status st = dom_set_text_content(jd_idx(ctx), h, s, len);
    JS_FreeCString(ctx, s);
    if (st == DOM_ERR_OOM) return JS_ThrowOutOfMemory(ctx);
    return JS_UNDEFINED;
}

static JSValue m_get_title(JSContext *ctx, JSValueConst this_val,
                           int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    size_t len = 0;
    const char *t = dom_document_title(jd_idx(ctx), &len);
    return (t == NULL) ? JS_NewString(ctx, "") : JS_NewStringLen(ctx, t, len);
}

static JSValue m_set_title(JSContext *ctx, JSValueConst this_val,
                           int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    size_t len = 0;
    const char *s = JS_ToCStringLen(ctx, &len, argv[0]);
    if (s == NULL) return JS_EXCEPTION;
    (void)dom_set_document_title(jd_idx(ctx), s, len);
    JS_FreeCString(ctx, s);
    return JS_UNDEFINED;
}

/* --- DOM construction (live JS, Hito 20c) --- */

static JSValue m_create_element(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    const char *tag = JS_ToCString(ctx, argv[0]);
    if (tag == NULL) return JS_EXCEPTION;
    dom_node_id id = DOM_NODE_NONE;
    dom_status st = dom_create_element(jd_idx(ctx), tag, &id);
    JS_FreeCString(ctx, tag);
    if (st == DOM_ERR_OOM) return JS_ThrowOutOfMemory(ctx);
    return jd_handle_or_null(ctx, id);
}

static JSValue m_append_child(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id p, c;
    if (jd_handle(ctx, argv[0], &p) < 0 || jd_handle(ctx, argv[1], &c) < 0)
        return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_append_child(jd_idx(ctx), p, c) == DOM_OK);
}

/* __dom.moveChildren(src, parent, where, ref|null): every child node of src (text
 * included) into parent at where (0 end, 1 start, 2 before ref, 3 after ref). */
static JSValue m_move_children(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id src, parent, ref = DOM_NODE_NONE;
    int32_t where = 0;
    if (argc < 3 || jd_handle(ctx, argv[0], &src) < 0 || jd_handle(ctx, argv[1], &parent) < 0
        || JS_ToInt32(ctx, &where, argv[2]) != 0)
        return JS_EXCEPTION;
    if (argc > 3 && !JS_IsNull(argv[3]) && !JS_IsUndefined(argv[3]) && jd_handle(ctx, argv[3], &ref) < 0)
        return JS_EXCEPTION;
    if (where < DOM_AT_END || where > DOM_AFTER_REF) return JS_FALSE;
    return JS_NewBool(ctx, dom_move_children(jd_idx(ctx), src, parent, (dom_place)where, ref) == DOM_OK);
}

/* __dom.takeTemplate(tmpl, holder): the parser-built content of <template> tmpl into holder. */
static JSValue m_take_template(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id t, h;
    if (argc < 2 || jd_handle(ctx, argv[0], &t) < 0 || jd_handle(ctx, argv[1], &h) < 0)
        return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_take_template_content(jd_idx(ctx), t, h) == DOM_OK);
}

/* __dom.setDefined(h): custom element h was upgraded, so :defined matches it. */
static JSValue m_set_defined(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h;
    if (argc < 1 || jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_set_custom_defined(jd_idx(ctx), h) == DOM_OK);
}

/* __dom.cloneNode(h, deep): a detached, indexed clone (text included), or null. */
static JSValue m_clone_node(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h, out = DOM_NODE_NONE;
    if (argc < 1 || jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    int deep = (argc > 1) ? JS_ToBool(ctx, argv[1]) : 0;
    if (dom_clone_node(jd_idx(ctx), h, deep, &out) != DOM_OK) return JS_NULL;
    return jd_handle_or_null(ctx, out);
}

/* __dom.insertBefore(parent, child, ref|null): ordered insertion (null appends). */
static JSValue m_insert_before(JSContext *ctx, JSValueConst this_val,
                               int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id p, c, r = DOM_NODE_NONE;
    if (argc < 2 || jd_handle(ctx, argv[0], &p) < 0 || jd_handle(ctx, argv[1], &c) < 0)
        return JS_EXCEPTION;
    if (argc > 2 && !JS_IsNull(argv[2]) && !JS_IsUndefined(argv[2])
        && jd_handle(ctx, argv[2], &r) < 0)
        return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_insert_before(jd_idx(ctx), p, c, r) == DOM_OK);
}

static JSValue m_remove_child(JSContext *ctx, JSValueConst this_val,
                             int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id p, c;
    if (jd_handle(ctx, argv[0], &p) < 0 || jd_handle(ctx, argv[1], &c) < 0)
        return JS_EXCEPTION;
    return JS_NewBool(ctx, dom_remove_child(jd_idx(ctx), p, c) == DOM_OK);
}

static JSValue m_set_attribute(JSContext *ctx, JSValueConst this_val,
                              int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    const char *name = JS_ToCString(ctx, argv[1]);
    if (name == NULL) return JS_EXCEPTION;
    const char *val = JS_ToCString(ctx, argv[2]);
    if (val == NULL) { JS_FreeCString(ctx, name); return JS_EXCEPTION; }
    dom_status st = dom_set_attribute(jd_idx(ctx), h, name, val);
    JS_FreeCString(ctx, name);
    JS_FreeCString(ctx, val);
    if (st == DOM_ERR_OOM) return JS_ThrowOutOfMemory(ctx);
    return JS_UNDEFINED;
}

static JSValue m_remove_attribute(JSContext *ctx, JSValueConst this_val,
                                  int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    const char *name = JS_ToCString(ctx, argv[1]);
    if (name == NULL) return JS_EXCEPTION;
    (void)dom_remove_attribute(jd_idx(ctx), h, name);
    JS_FreeCString(ctx, name);
    return JS_UNDEFINED;
}

static JSValue m_set_inner_html(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    size_t len = 0;
    const char *s = JS_ToCStringLen(ctx, &len, argv[1]);
    if (s == NULL) return JS_EXCEPTION;
    dom_status st = dom_set_inner_html(jd_idx(ctx), h, s, len);
    JS_FreeCString(ctx, s);
    if (st == DOM_ERR_OOM) return JS_ThrowOutOfMemory(ctx);
    return JS_UNDEFINED;
}

/* innerHTML getter (2026-07-11): serializes the node's children (bounded in dom.c;
 * over-cap or invalid handle yields "" -- a getter never throws page scripts dead). */
static JSValue m_get_inner_html(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    char *html = NULL;
    size_t len = 0;
    if (dom_get_inner_html(jd_idx(ctx), h, &html, &len) != DOM_OK)
        return JS_NewString(ctx, "");
    JSValue v = JS_NewStringLen(ctx, html, len);
    free(html);
    return v;
}

#include "js_location_internal.h"
#include "js_dom_ext.h"
#include "js_collection.h"
#include "js_doc_all.h"
#include "js_event_model.h"
#include "js_event_target.h"
#include "js_idl.h"
#include "js_inner_text.h"
#include "js_range.h"
#include "js_adopt.h"
#include "js_cssrule.h"
#include "js_reflect.h"
#include "js_url.h"
#include "js_custom_elements.h"
#include "js_native_internal.h"
#include "js_intl.h"

/* __dom.u8len(s): UTF-8 byte length of String(s) -- the unit the localStorage quota is
 * measured in (spec/web_storage.md). Native: a per-character JS loop over a large
 * value is a real cost on every setItem. */
static JSValue m_u8len(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    if (argc < 1) return JS_NewInt64(ctx, 0);
    size_t n = 0;
    const char *s = JS_ToCStringLen(ctx, &n, argv[0]);
    if (s == NULL) return JS_EXCEPTION;
    JS_FreeCString(ctx, s);
    return JS_NewInt64(ctx, (int64_t)n);
}

/* __dom.rect(h): [x, y, w, h, scrollWidth, scrollHeight, scrollTop, scrollTopMax] of h in document coordinates from the
 * installed layout geometry, or null (no table, or the layout produced no box for h). */
static JSValue m_rect(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    jd_opaque *o = jd_opaque_get(ctx);
    const jg_rect *r = (o != NULL) ? jg_find(o->geom, h) : NULL;
    if (r == NULL) return JS_NULL;
    JSValue a = JS_NewArray(ctx);
    if (JS_IsException(a)) return a;
    int32_t right = r->ex + r->ew - r->x, bottom = r->ey + r->eh - r->y;   /* bounded: JG_COORD_MAX */
    if ((r->flags & JG_SCROLL) != 0) bottom = r->h + r->scroll_max;
    const int32_t v[8] = { r->x, r->y, r->w, r->h, right > r->w ? right : r->w,
                           bottom > r->h ? bottom : r->h, r->scroll_top, r->scroll_max };
    for (uint32_t i = 0; i < 8; ++i)
        JS_SetPropertyUint32(ctx, a, i, JS_NewInt32(ctx, v[i]));
    return a;
}

#define JD_COMPUTED_VALUE_MAX 4096

/* __dom.computed(h, prop): the cascade's computed value of `prop` (kebab-case) for h as a
 * string, "" for an unknown property, or null when no provider is installed (every
 * host that is not allow-listed with JS). With prop null/undefined: the supported
 * names, newline separated. */
static JSValue m_computed(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h;
    if (argc < 1 || jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    jd_opaque *o = jd_opaque_get(ctx);
    if (o == NULL || o->computed == NULL) return JS_NULL;
    const char *prop = NULL;
    if (argc > 1 && !JS_IsUndefined(argv[1]) && !JS_IsNull(argv[1])) {
        prop = JS_ToCString(ctx, argv[1]);
        if (prop == NULL) return JS_EXCEPTION;
    }
    char buf[JD_COMPUTED_VALUE_MAX];
    buf[0] = '\0';
    (void)o->computed(o->computed_ctx, h, prop, buf, sizeof buf);
    if (prop != NULL) JS_FreeCString(ctx, prop);
    buf[sizeof buf - 1] = '\0';
    return JS_NewString(ctx, buf);
}

#define JD_POINT_MAX 64

/* __dom.at(x, y): the handles under that viewport point, topmost first, or null. */
static JSValue m_at(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    double x = 0, y = 0;
    if (argc < 2 || JS_ToFloat64(ctx, &x, argv[0]) != 0 || JS_ToFloat64(ctx, &y, argv[1]) != 0) return JS_EXCEPTION;
    jd_opaque *o = jd_opaque_get(ctx);
    dom_node_id h[JD_POINT_MAX];
    int n = (o != NULL && o->point != NULL) ? o->point(o->point_ctx, x, y, h, JD_POINT_MAX) : -1;
    if (n < 0) return JS_NULL;
    JSValue a = JS_NewArray(ctx);
    for (int i = 0; i < n && !JS_IsException(a); ++i)
        JS_SetPropertyUint32(ctx, a, (uint32_t)i, JS_NewUint32(ctx, h[i]));
    return a;
}

/* __dom.sheetOff(h[, off]): whether script disabled that element's sheet; sets it first when given. */
static JSValue m_sheet_off(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h;
    if (argc < 1 || jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    if (argc > 1 && !JS_IsUndefined(argv[1])) dom_set_sheet_off(jd_idx(ctx), h, JS_ToBool(ctx, argv[1]) == 1);
    return JS_NewBool(ctx, dom_sheet_off(jd_idx(ctx), h));
}

/* __dom.linkSheet(h, op, text): op 0 = the state (JD_LS_*), 1 = the author's text or null, 2 = text
 * replaces it. Without a provider every sheet is opaque. */
static JSValue m_link_sheet(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val;
    dom_node_id h;
    int32_t op = 0;
    if (argc < 2 || jd_handle(ctx, argv[0], &h) < 0 || JS_ToInt32(ctx, &op, argv[1]) != 0) return JS_EXCEPTION;
    jd_opaque *o = jd_opaque_get(ctx);
    const char *set = NULL, *text = NULL;
    size_t sl = 0, len = 0;
    if (op == 2 && (argc < 3 || (set = JS_ToCStringLen(ctx, &sl, argv[2])) == NULL)) return JS_EXCEPTION;
    int st = (o != NULL && o->link_sheet != NULL) ? o->link_sheet(o->link_sheet_ctx, h, set, sl, &text, &len)
                                                  : JD_LS_OPAQUE;
    if (set != NULL) JS_FreeCString(ctx, set);
    if (op != 1) return JS_NewInt32(ctx, st);
    return st == JD_LS_TEXT && text != NULL ? JS_NewStringLen(ctx, text, len) : JS_NULL;
}

/* __dom.focused(h, visible): the element :focus* matches; -1 = none. */
static JSValue m_focused(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    int32_t h = -1;
    if (JS_ToInt32(ctx, &h, argv[0]) != 0) return JS_EXCEPTION;
    dom_set_focus(jd_idx(ctx), h >= 0 ? (dom_node_id)h : DOM_NODE_NONE, JS_ToBool(ctx, argv[1]) > 0);
    return JS_UNDEFINED;
}

/* __dom.mutations(): the DOM's mutation count (dom_mutation_count). Equal counts prove an unchanged
 * tree (it over-counts on purpose), so a derived pass can skip itself (spec/js_dom.md 7k.1). */
static JSValue m_shadow_top(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    dom_set_shadow_top(jd_idx(ctx), h, JS_ToBool(ctx, argv[1]) > 0);
    return JS_UNDEFINED;
}

static JSValue m_mutations(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    return JS_NewFloat64(ctx, (double)dom_mutation_count(jd_idx(ctx)));
}

/* __dom.viewport(): [scroll_x, scroll_y, view_w, view_h, doc_w, doc_h], or null when
 * no geometry is installed (untrusted host: callers keep the normalized values). */
static JSValue m_viewport(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    jd_opaque *o = jd_opaque_get(ctx);
    const jg_table *g = (o != NULL) ? o->geom : NULL;
    if (g == NULL) return JS_NULL;
    JSValue a = JS_NewArray(ctx);
    if (JS_IsException(a)) return a;
    const int32_t v[6] = { g->scroll_x, g->scroll_y, g->view_w, g->view_h, g->doc_w, g->doc_h };
    for (uint32_t i = 0; i < 6; ++i)
        JS_SetPropertyUint32(ctx, a, i, JS_NewInt32(ctx, v[i]));
    return a;
}

/* __dom.scrollers(): [handle, scrollTop, ...] of the scroll containers inside the page. */
static JSValue m_scrollers(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc; (void)argv;
    jd_opaque *o = jd_opaque_get(ctx);
    const jg_table *g = (o != NULL) ? o->geom : NULL;
    JSValue a = JS_NewArray(ctx);
    uint32_t k = 0;
    for (size_t i = 0; g != NULL && !JS_IsException(a) && i < g->n; ++i) {
        if ((g->r[i].flags & JG_SCROLL) == 0) continue;
        JS_SetPropertyUint32(ctx, a, k++, JS_NewInt64(ctx, (int64_t)g->r[i].node));
        JS_SetPropertyUint32(ctx, a, k++, JS_NewInt32(ctx, g->r[i].scroll_top));
    }
    return a;
}

/* --- install --- */

typedef struct jd_method {
    const char *name;
    JSCFunction *fn;
    int          nargs;
} jd_method;

/* --- CSS-selector queries (querySelector / matches / closest) --- */

/* __dom.querySelector(root, sel): root is a handle or -1 for document scope. */
static JSValue m_query_selector(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id root;
    if (jd_handle(ctx, argv[0], &root) < 0) return JS_EXCEPTION;
    const char *sel = JS_ToCString(ctx, argv[1]);
    if (sel == NULL) return JS_EXCEPTION;
    dom_node_id h = dom_tree_query_selector(jd_idx(ctx), root, sel);   /* page script: its own tree */
    JS_FreeCString(ctx, sel);
    return jd_handle_or_null(ctx, h);
}

/* __dom.selOk(sel): sel is a well-formed selectors string (spec/sel_syntax.md); the page-facing
 * wrappers throw SyntaxError when it is not, as Firefox does. */
static JSValue m_sel_ok(JSContext *ctx, JSValueConst this_val, int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    size_t n = 0;
    const char *sel = JS_ToCStringLen(ctx, &n, argv[0]);
    if (sel == NULL) return JS_EXCEPTION;
    int ok = sx_valid(sel, n);
    JS_FreeCString(ctx, sel);
    return JS_NewBool(ctx, ok);
}

#define JD_QSA_INLINE 256

/* __dom.querySelectorAll(root, sel) -> array of handles, in root's own tree (a page query);
 * __dom.queryAllDeep pierces shadow trees, for the engine's own shims (custom-element upgrade).
 * Neither ever sees the other document's nodes. */
static JSValue query_all(JSContext *ctx, JSValueConst *argv, int deep) {
    dom_node_id root;
    if (jd_handle(ctx, argv[0], &root) < 0) return JS_EXCEPTION;
    const char *sel = JS_ToCString(ctx, argv[1]);
    if (sel == NULL) return JS_EXCEPTION;
    const dom_index *idx = jd_idx(ctx);
    /* One document walk serves the common case: the first JD_QSA_INLINE hits land in a
     * stack buffer, and only a larger result set pays a second walk into a heap one. */
    dom_node_id inline_buf[JD_QSA_INLINE];
    dom_node_id *buf = inline_buf;
    size_t (*q)(const dom_index *, dom_node_id, const char *, dom_node_id *, size_t) =
        deep ? dom_query_selector_all : dom_tree_query_selector_all;
    size_t total = q(idx, root, sel, inline_buf, JD_QSA_INLINE);
    dom_node_id *heap = NULL;
    if (total > JD_QSA_INLINE) {
        heap = (dom_node_id *)calloc(total, sizeof *heap);
        if (heap == NULL) {
            JS_FreeCString(ctx, sel);
            return JS_ThrowOutOfMemory(ctx);
        }
        size_t again = q(idx, root, sel, heap, total);
        if (again < total) total = again;
        buf = heap;
    }

    JSValue arr = JS_NewArray(ctx);
    if (JS_IsException(arr)) { free(heap); JS_FreeCString(ctx, sel); return arr; }
    for (size_t i = 0; i < total; ++i)
        JS_SetPropertyUint32(ctx, arr, (uint32_t)i, JS_NewInt64(ctx, (int64_t)buf[i]));
    free(heap);
    JS_FreeCString(ctx, sel);
    return arr;
}

static JSValue m_query_selector_all(JSContext *ctx, JSValueConst this_val,
                                    int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    return query_all(ctx, argv, 0);
}

static JSValue m_query_all_deep(JSContext *ctx, JSValueConst this_val,
                                int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    return query_all(ctx, argv, 1);
}

static JSValue m_matches(JSContext *ctx, JSValueConst this_val,
                         int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    const char *sel = JS_ToCString(ctx, argv[1]);
    if (sel == NULL) return JS_EXCEPTION;
    int m = dom_matches(jd_idx(ctx), h, sel);
    JS_FreeCString(ctx, sel);
    return JS_NewBool(ctx, m);
}

static JSValue m_closest(JSContext *ctx, JSValueConst this_val,
                         int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    const char *sel = JS_ToCString(ctx, argv[1]);
    if (sel == NULL) return JS_EXCEPTION;
    dom_node_id r = dom_closest(jd_idx(ctx), h, sel);
    JS_FreeCString(ctx, sel);
    return jd_handle_or_null(ctx, r);
}

static JSValue m_attr_names(JSContext *ctx, JSValueConst this_val,
                            int argc, JSValueConst *argv) {
    (void)this_val; (void)argc;
    dom_node_id h;
    if (jd_handle(ctx, argv[0], &h) < 0) return JS_EXCEPTION;
    enum { CAP = 256 };
    const char *names[CAP];
    size_t lens[CAP];
    size_t n = dom_attribute_names(jd_idx(ctx), h, names, lens, CAP);
    if (n > CAP) n = CAP;
    JSValue arr = JS_NewArray(ctx);
    if (JS_IsException(arr)) return arr;
    for (size_t i = 0; i < n; i++) {
        JS_SetPropertyUint32(ctx, arr, (uint32_t)i,
                             JS_NewStringLen(ctx, names[i], lens[i]));
    }
    return arr;
}

static const jd_method JD_METHODS[] = {
    { "attrNames",      m_attr_names,        1 },
    { "nodeCount",      m_node_count,        0 },
    { "getElementById", m_get_element_by_id, 1 },
    { "getByTag",       m_get_by_tag,        1 },
    { "getByClass",     m_get_by_class,      1 },
    { "tagName",        m_tag_name,          1 },
    { "getAttribute",   m_get_attribute,     2 },
    { "parent",         m_parent,            1 },
    { "firstChild",     m_first_child,       1 },
    { "nextSibling",    m_next_sibling,      1 },
    { "nodeKind",       m_node_kind,         1 },
    { "childNode",      m_child_node,        2 },
    { "siblingNode",    m_sibling_node,      2 },
    { "createChar",     m_create_char,       2 },
    { "precedes",       m_precedes,          2 },
    { "textContent",    m_text_content,      1 },
    { "setText",        m_set_text,          2 },
    { "getTitle",       m_get_title,         0 },
    { "setTitle",       m_set_title,         1 },
    { "createElement",  m_create_element,    1 },
    { "appendChild",    m_append_child,      2 },
    { "insertBefore",   m_insert_before,     3 },
    { "cloneNode",      m_clone_node,        2 },
    { "moveChildren",   m_move_children,     4 },
    { "takeTemplate",   m_take_template,     2 },
    { "setDefined",     m_set_defined,       1 },
    { "removeChild",    m_remove_child,      2 },
    { "setAttribute",   m_set_attribute,     3 },
    { "removeAttribute", m_remove_attribute, 2 },
    { "setInnerHtml",   m_set_inner_html,    2 },
    { "getInnerHtml",   m_get_inner_html,    1 },
    { "selOk",            m_sel_ok,             1 },
    { "querySelector",    m_query_selector,     2 },
    { "querySelectorAll", m_query_selector_all, 2 },
    { "queryAllDeep",     m_query_all_deep,     2 },
    { "matches",          m_matches,            2 },
    { "closest",          m_closest,            2 },
    { "rect",             m_rect,               1 },
    { "computed",         m_computed,           2 },
    { "at",               m_at,                 2 },
    { "sheetOff",         m_sheet_off,          2 },
    { "linkSheet",        m_link_sheet,         3 },
    { "mutations",        m_mutations,          0 },
    { "shadowTop",        m_shadow_top,         2 },
    { "focused",          m_focused,            2 },
    { "viewport",         m_viewport,           0 },
    { "scrollers",        m_scrollers,          0 },
    { "histTarget",       jl_m_hist_target,     2 },
    { "u8len",            m_u8len,              1 },
};

/* Natives that change the document. They are the single choke point for MutationObserver
 * (js_dom_ext.c), so they are open to the install-time shims and sealed afterwards. */
static const char *const JD_MUTATORS[] = {
    "setText", "appendChild", "insertBefore", "moveChildren",
    "removeChild", "setAttribute", "removeAttribute", "setInnerHtml",
};

static int jd_is_mutator(const char *name) {
    for (size_t i = 0; i < sizeof JD_MUTATORS / sizeof JD_MUTATORS[0]; ++i)
        if (strcmp(JD_MUTATORS[i], name) == 0) return 1;
    return 0;
}

static int jd_freeze_mutators(JSContext *jsctx) {
    JSValue global = JS_GetGlobalObject(jsctx);
    JSValue dom = JS_GetPropertyStr(jsctx, global, "__dom");
    JS_FreeValue(jsctx, global);
    if (JS_IsException(dom)) return -1;
    int rc = 0;
    for (size_t i = 0; i < sizeof JD_MUTATORS / sizeof JD_MUTATORS[0]; ++i) {
        JSAtom a = JS_NewAtom(jsctx, JD_MUTATORS[i]);
        JSValue cur = JS_GetProperty(jsctx, dom, a);
        if (JS_IsException(cur) ||
            JS_DefineProperty(jsctx, dom, a, cur, JS_UNDEFINED, JS_UNDEFINED,
                              JS_PROP_HAS_CONFIGURABLE | JS_PROP_HAS_WRITABLE |
                              JS_PROP_HAS_VALUE | JS_PROP_HAS_ENUMERABLE | JS_PROP_ENUMERABLE) < 0)
            rc = -1;
        JS_FreeValue(jsctx, cur);
        JS_FreeAtom(jsctx, a);
    }
    JS_FreeValue(jsctx, dom);
    return rc;
}

/* A small standard `document` facade over the native handle API, so real page
 * scripts ("document.title = ...", "document.getElementById('x').textContent = ...")
 * work without exposing live engine node objects. Element wrappers carry only the
 * validated integer handle and proxy to the sealed `dom` methods. A no-op console
 * and window=globalThis keep common scripts from dying on a ReferenceError. */
static const char JD_DOCUMENT_SHIM[] =
    "(function(){"
    "  var __wc={};"                          /* handle -> wrapper: stable node identity (===) */
    /* handle of a shadow root's top-level node -> its shadow root (DOM 4.2.2: that node's parent is the
     * root, not the host). Valid only while the node still sits under the host (moved nodes fall back). */
    "  var SHTOP=new Map(); __G.__shTop=SHTOP;"
    "  function shRoot(h,p){ var s=SHTOP.get(h); return (s&&s.host&&s.host._h===p)?s:null; }"
    /* Shadow-including inclusive ancestor (DOM 4.2.2): for the engine's own checks (connected, custom
     * element reactions, focus); Node.contains stops at a shadow root. */
    "  __G.__deepContains=function(a,b){ if(!a||!b) return false; if(a===b) return true; var h=a._h;"
    "    if(h===undefined&&a.nodeType===9&&a.documentElement) h=a.documentElement._h; if(h===undefined||b._h===undefined) return false;"
    "    for(var p=b._h,n=0;p!==null&&p!==undefined&&n++<100000;){ if(p===h) return true; p=__dom.parent(p); } return false; };"
    /* Layout geometry (spec/js_geom.md): real only when the trusted parent installed
     * a table (__dom.viewport() non-null); otherwise every measurement is zero. */
    /* ParentNode/ChildNode insertion: a fragment contributes its collected children
     * (and is emptied); an element wrapper contributes itself. Every insertion is the
     * ordered native __dom.insertBefore (ref null = append). */
    "  function nodesOf(a){ if(a&&a.__frag){ var l=a.__frag.slice(); a.__frag.length=0; return l; }"
    "    if(typeof a==='string'){ var t=__dom.createChar(3,a); return t===null?[]:[wrap(t)]; }"
    "    return (a&&a._h!==undefined)?[a]:[]; }"
    "  function insAt(p,list,ref){ for(var i=0;i<list.length;i++)"
    "    if(list[i]&&list[i]._h!==undefined) __dom.insertBefore(p,list[i]._h,ref);"
    "    if(typeof __G.__ceTouch==='function') __G.__ceTouch(list);"
    "    if(typeof __G.__scriptsInserted==='function') __G.__scriptsInserted(list); }"
    /* HTMLAnchorElement/HTMLAreaElement URL decomposition (HTML 4.6.3): the href attribute resolved
     * against the document URL, read through the URL class. Any other element has no such member. */
    /* URL decomposition members exist only on <a>/<area> (HTML 4.6.3); on any other element (custom
     * elements assign this.search/this.host as plain fields) the write shadows the getter. */
    "  function urlShadow(el,prop,v){ var t=__dom.tagName(el._h); t=t===null?'':String(t).toLowerCase();"
    "    if(t==='a'||t==='area'){ if(prop==='origin') return; var r=__dom.getAttribute(el._h,'href'); if(r===null) return;"
    "      try{ var u=new __G.URL(r,(__G.location&&__G.location.href)||undefined); u[prop]=String(v); __dom.setAttribute(el._h,'href',u.href); }catch(e){} return; }"
    "    Object.defineProperty(el,prop,{value:v,writable:true,configurable:true,enumerable:true}); }"
    "  function anchorPart(el,prop){ var t=__dom.tagName(el._h); t=t===null?'':String(t).toLowerCase();"
    "    if(t!=='a'&&t!=='area') return undefined;"
    "    var v=__dom.getAttribute(el._h,'href'); if(v===null) return '';"
    "    try{ return new __G.URL(v,(__G.location&&__G.location.href)||undefined)[prop]; }catch(e){ return prop==='protocol'?':':''; } }"
    "  function gRect(h){ return __dom.rect(h)||[0,0,0,0,0,0]; }"
    "  function mkRect(x,y,w,ht){ var o={x:x,y:y,left:x,top:y,width:w,height:ht,right:x+w,bottom:y+ht};"
    "    o.toJSON=function(){ return {x:x,y:y,left:x,top:y,width:w,height:ht,right:x+w,bottom:y+ht}; };"
    "    return o; }"
    "  function gBox(h){ var r=__dom.rect(h), v=__dom.viewport(); if(!r||!v) return mkRect(0,0,0,0);"
    "    return mkRect(r[0]-v[0],r[1]-v[1],r[2],r[3]); }"
    /* offsetParent (CSSOM View 7): null for <html>, <body>, a fixed box or one without a box; else the
     * nearest positioned ancestor (td/th/table also for a static element), else <body>. Never a cycle:
     * a page walking `el = el.offsetParent` must reach null. */
    "  function gPos(el){ try{ var cs=__G.getComputedStyle(el); var p=cs&&cs.position; return p?String(p):'static'; }catch(e){ return 'static'; } }"
    "  function gOffParent(el){ var h=el._h, t=String(el.tagName||'').toLowerCase();"
    "    if(!__dom.rect(h)||t==='html'||t==='body') return null;"
    "    var own=gPos(el); if(own==='fixed') return null;"
    "    var b=__G.document.body;"
    "    for(var a=el.parentElement; a; a=a.parentElement){ if(a===b) return b;"
    "      var at=String(a.tagName||'').toLowerCase(); if(at==='html') break;"
    "      if(gPos(a)!=='static') return a;"
    "      if(own==='static'&&(at==='td'||at==='th'||at==='table')) return a; }"
    "    return b||null; }"
    /* offsetLeft/Top: border edge relative to the offsetParent's padding edge; document coordinates
     * when that is <body> or null. */
    "  function gOffset(el,k){ var r=gRect(el._h)[k], p=gOffParent(el);"
    "    if(!p||p===__G.document.body) return r;"
    "    var pr=gRect(p._h)[k], bw=0; try{ bw=parseFloat(__G.getComputedStyle(p)[k?'borderTopWidth':'borderLeftWidth'])||0; }catch(e){}"
    "    return r-pr-bw; }"
    /* <html>/<body> report the viewport/document for client/scroll metrics. */
    "  function gRoot(h){ var t=__dom.tagName(h); t=t?String(t).toLowerCase():'';"
    "    return (t==='html'||t==='body')?__dom.viewport():null; }"
    /* FREEDOM_JS_PROFILE: counts calls per selector (installed by the host; null otherwise). */
    "  __G.__selProf=null;"
    "  __G.__selTick=function(k,sel){ var key=k+' '+String(sel).slice(0,90); __G.__selProf[key]=(__G.__selProf[key]||0)+1; };"
    "  __G.__selReport=function(){ var p=__G.__selProf; if(!p) return ''; var ks=Object.keys(p).sort(function(a,b){return p[b]-p[a];}).slice(0,10);"
    "    var tot=0; Object.keys(p).forEach(function(k){ tot+=p[k]; });"
    "    return 'selectors total='+tot+' distinct='+Object.keys(p).length+' top: '+ks.map(function(k){ return p[k]+'x['+k+']'; }).join('  '); };"
    "  var EB={"
    "      get textContent(){ var h=this._h; return __dom.textContent(h); },"
    /* ownerDocument: needed by jQuery's buildFragment to access document methods
     * from any element's context (elem.ownerDocument.createDocumentFragment()). */
    "      get ownerDocument(){ var h=this._h; return document; },"
    "      set textContent(v){ var h=this._h; __dom.setText(h, String(v)); },"
    "      getAttribute: function(n){ var h=this._h; return __dom.getAttribute(h, String(n)); },"
    "      setAttribute: function(n,v){ var h=this._h; __dom.setAttribute(h, String(n), String(v)); },"
    "      removeAttribute: function(n){ var h=this._h; __dom.removeAttribute(h, String(n)); },"
    "      hasAttribute: function(n){ var h=this._h; return __dom.getAttribute(h, String(n))!==null; },"
    "      getAttributeNames: function(){ var h=this._h; return __dom.attrNames(h); },"
    "      hasAttributes: function(){ var h=this._h; return __dom.attrNames(h).length>0; },"
    /* attributes: a NamedNodeMap-ish view backed by the sealed dom methods.
     * Named access (attrs['onsubmit']) and indexed access (attrs[0]) both return
     * a minimal attr node {name,value,specified}; length/enumeration come from the
     * native attrNames(). jQuery's feature detection reads attrs[name].expando, so
     * a missing 'attributes' aborted the whole library bundle. Identity-safe: only
     * this element's own attributes, never anything else. */
    "      get attributes(){ var h=this._h;"
    "        function node(nm){ var v=__dom.getAttribute(h,nm); if(v===null) return undefined;"
    "          return {name:nm,nodeName:nm,localName:nm,value:v,nodeValue:v,specified:true,expando:undefined}; }"
    "        return new Proxy({}, {"
    "          get:function(t,p){ if(p==='length') return __dom.attrNames(h).length;"
    "            if(p==='getNamedItem') return function(nm){ var r=node(String(nm)); return r===undefined?null:r; };"
    "            if(p==='item') return function(i){ var ns=__dom.attrNames(h); return i>=0&&i<ns.length?node(ns[i]):null; };"
    "            if(p===Symbol.iterator) return function(){ return __dom.attrNames(h).map(node)[Symbol.iterator](); };"
    "            if(typeof p==='symbol') return undefined;"
    "            if(/^[0-9]+$/.test(p)){ var ns=__dom.attrNames(h); var i=+p; return i<ns.length?node(ns[i]):undefined; }"
    "            return node(String(p)); },"
    "          has:function(t,p){ if(typeof p!=='string') return false; if(/^[0-9]+$/.test(p)) return +p<__dom.attrNames(h).length;"
    "            return p==='length'||p==='item'||p==='getNamedItem'||__dom.getAttribute(h,p)!==null; },"
    "          ownKeys:function(){ var ns=__dom.attrNames(h),k=[]; for(var i=0;i<ns.length;i++) k.push(String(i)); k.push('length'); return k; },"
    "          getOwnPropertyDescriptor:function(t,p){ return {enumerable:/^[0-9]+$/.test(p),configurable:true}; } }); },"
    /* dataset: data-* attributes via a Proxy, so reads like el.dataset.fooBar map to
     * the data-foo-bar attribute (missing => undefined, never a throw). Identity-safe:
     * only this element's own attributes, no enumeration of anything else. */
    "      get dataset(){ var h=this._h; var dm=__G.DOMStringMap;"
    "        return new Proxy(typeof dm==='function'?Object.create(dm.prototype):{}, {"
    "        get:function(t,p){ if(typeof p!=='string') return undefined;"
    "          var k='data-'+p.replace(/[A-Z]/g,function(m){return '-'+m.toLowerCase();});"
    "          var v=__dom.getAttribute(h,k); return v===null?undefined:v; },"
    "        has:function(t,p){ if(typeof p!=='string') return false;"
    "          var k='data-'+p.replace(/[A-Z]/g,function(m){return '-'+m.toLowerCase();});"
    "          return __dom.getAttribute(h,k)!==null; },"
    "        set:function(t,p,v){ if(typeof p==='string'){"
    "          var k='data-'+p.replace(/[A-Z]/g,function(m){return '-'+m.toLowerCase();});"
    "          __dom.setAttribute(h,k,String(v)); } return true; } }); },"
     /* src/href reflect the attribute as a string ('' when absent) so common idioms
      * (img.src.substring(...), a.href) never read a property of undefined. The raw
      * attribute is returned (not a resolved absolute URL): no base-URL leak into JS. */
     "      get src(){ var h=this._h; var v=__dom.getAttribute(h,'src'); return v===null?'':v; },"
     "      set src(v){ var h=this._h; __dom.setAttribute(h,'src',String(v)); },"
     "      get href(){ var h=this._h; var v=__dom.getAttribute(h,'href'); return v===null?'':v; },"
     "      set href(v){ var h=this._h; __dom.setAttribute(h,'href',String(v)); },"
     "      get protocol(){ return anchorPart(this,'protocol'); },"
     "      set protocol(v){ urlShadow(this,'protocol',v); },"
     "      get host(){ return anchorPart(this,'host'); },"
     "      set host(v){ urlShadow(this,'host',v); },"
     "      get hostname(){ return anchorPart(this,'hostname'); },"
     "      set hostname(v){ urlShadow(this,'hostname',v); },"
     "      get port(){ return anchorPart(this,'port'); },"
     "      set port(v){ urlShadow(this,'port',v); },"
     "      get pathname(){ return anchorPart(this,'pathname'); },"
     "      set pathname(v){ urlShadow(this,'pathname',v); },"
     "      get search(){ return anchorPart(this,'search'); },"
     "      set search(v){ urlShadow(this,'search',v); },"
     "      get hash(){ return anchorPart(this,'hash'); },"
     "      set hash(v){ urlShadow(this,'hash',v); },"
     "      get origin(){ return anchorPart(this,'origin'); },"
     "      set origin(v){ urlShadow(this,'origin',v); },"
     /* Form element properties (jQuery/Bootstrap feature detection needs these).
      * checked/value/type/disabled map to their attributes; defaultChecked/selected
      * fall back to the attribute when the property itself is unset. These are
      * identity-safe: they expose ONLY this element's own attributes, never anything
      * else, and the attribute values come from the document data with provenance. */
     "      get checked(){ var h=this._h; var v=__dom.getAttribute(h,'checked'); return v!==null; },"
     "      set checked(v){ var h=this._h; if(v) __dom.setAttribute(h,'checked','checked'); else __dom.removeAttribute(h,'checked'); },"
     /* A <textarea>'s value is its child text until .value is written (HTML 4.10.11 dirty flag;
      * the written value rides the 'value' attribute like every other control here). */
     "      get value(){ var h=this._h; var v=__dom.getAttribute(h,'value');"
     "        if(v===null&&String(__dom.tagName(h)).toUpperCase()==='TEXTAREA') return String(__dom.textContent(h)||'');"
     "        return v===null?'':v; },"
     "      set value(v){ var h=this._h; __dom.setAttribute(h,'value',String(v)); },"
     "      get defaultValue(){ var h=this._h; if(String(__dom.tagName(h)).toUpperCase()==='TEXTAREA') return String(__dom.textContent(h)||'');"
     "        var v=__dom.getAttribute(h,'value'); return v===null?'':v; },"
     "      set defaultValue(v){ var h=this._h; if(String(__dom.tagName(h)).toUpperCase()==='TEXTAREA') __dom.setText(h,String(v));"
     "        else __dom.setAttribute(h,'value',String(v)); },"
     "      get type(){ var h=this._h; var v=__dom.getAttribute(h,'type'); return v===null?'text':v; },"
     "      set type(v){ var h=this._h; __dom.setAttribute(h,'type',String(v)); },"
     "      get name(){ var h=this._h; var v=__dom.getAttribute(h,'name'); return v===null?'':v; },"
     "      set name(v){ var h=this._h; __dom.setAttribute(h,'name',String(v)); },"
     "      get disabled(){ var h=this._h; var v=__dom.getAttribute(h,'disabled'); return v!==null; },"
     "      set disabled(v){ var h=this._h; if(v) __dom.setAttribute(h,'disabled','disabled'); else __dom.removeAttribute(h,'disabled'); },"
     "      get selected(){ var h=this._h; var v=__dom.getAttribute(h,'selected'); return v!==null; },"
     "      set selected(v){ var h=this._h; if(v) __dom.setAttribute(h,'selected','selected'); else __dom.removeAttribute(h,'selected'); },"
     "      get tagName(){ var h=this._h; var t=__dom.tagName(h); return t===null?null:String(t).toUpperCase(); },"
     "      get localName(){ var h=this._h; var t=__dom.tagName(h); return t===null?null:String(t).toLowerCase(); },"
     "      get namespaceURI(){ var h=this._h; var t=__dom.tagName(h); t=t===null?'':String(t).toLowerCase();"
     "        return t==='svg'?'http://www.w3.org/2000/svg':t==='math'?'http://www.w3.org/1998/Math/MathML':'http://www.w3.org/1999/xhtml'; },"
     "      get prefix(){ return null; },"
    "      get id(){ var h=this._h; var v=__dom.getAttribute(h,'id'); return v===null?'':v; },"
    "      set id(v){ var h=this._h; __dom.setAttribute(h,'id',String(v)); },"
    "      get className(){ var h=this._h; var v=__dom.getAttribute(h,'class'); return v===null?'':v; },"
    "      set className(v){ var h=this._h; __dom.setAttribute(h,'class',String(v)); },"
     "      set innerHTML(v){ var h=this._h; __dom.setInnerHtml(h, String(v));"
     "        if(typeof __G.__ceTouch==='function') __G.__ceTouch([wrap(h)]); },"
     "      get innerHTML(){ var h=this._h; return __dom.getInnerHtml(h); },"
     "      get innerText(){ return __G.__innerText(this); },"
     "      set innerText(v){ __G.__setInnerText(this, v===null?'':v); },"
    /* A DocumentFragment carries its collected children in __frag; appending the
     * fragment re-parents each child (its contents), never the fragment node. */
    "      appendChild: function(c){ var h=this._h; insAt(h,nodesOf(c),null); return c; },"
    "      removeChild: function(c){ var h=this._h; if(c&&c._h!==undefined){ __dom.removeChild(h,c._h);"
    "        if(typeof __G.__ceTouch==='function') __G.__ceTouch([c]); } return c; },"
    "      insertBefore: function(n,ref){ var h=this._h; insAt(h,nodesOf(n),(ref&&ref._h!==undefined)?ref._h:null); return n; },"
    /* DOM 4.4 normalize(): adjacent Text nodes merge, empty ones go; recursive, bounded. */
    "      normalize: function(){ var c=this.firstChild, guard=0;"
    "        while(c&&guard++<100000){ var n=c.nextSibling;"
    "          if(c.nodeType===3){ var d=String(c.nodeValue||'');"
    "            if(d===''){ this.removeChild(c); }"
    "            else { var m=false; while(n&&n.nodeType===3&&guard++<100000){ d+=String(n.nodeValue||''); var nn=n.nextSibling; this.removeChild(n); n=nn; m=true; }"
    "              if(m) c.nodeValue=d; } }"
    "          else if(c.nodeType===1&&typeof c.normalize==='function') c.normalize();"
    "          c=n; } },"
    "      replaceChild: function(nw,old){ var h=this._h; if(old&&old._h!==undefined&&__dom.parent(old._h)===h){"
    "        insAt(h,nodesOf(nw),old._h); __dom.removeChild(h,old._h); } return old; },"
    "      append: function(){ var h=this._h; for(var i=0;i<arguments.length;i++) insAt(h,nodesOf(arguments[i]),null); },"
    "      prepend: function(){ var h=this._h; var f=__dom.childNode(h,false);"
    "        for(var i=0;i<arguments.length;i++) insAt(h,nodesOf(arguments[i]),f); },"
    "      before: function(){ var h=this._h; var p=__dom.parent(h); if(p===null) return;"
    "        for(var i=0;i<arguments.length;i++) insAt(p,nodesOf(arguments[i]),h); },"
    "      after: function(){ var h=this._h; var p=__dom.parent(h); if(p===null) return; var nx=__dom.siblingNode(h,false);"
    "        for(var i=0;i<arguments.length;i++) insAt(p,nodesOf(arguments[i]),nx); },"
    "      replaceWith: function(){ var h=this._h; var p=__dom.parent(h); if(p===null) return; var nx=__dom.siblingNode(h,false);"
    "        __dom.removeChild(p,h); for(var i=0;i<arguments.length;i++) insAt(p,nodesOf(arguments[i]),nx); },"
    "      replaceChildren: function(){ var h=this._h; var c=__dom.childNode(h,false), guard=0;"
    "        while(c!==null&&guard++<100000){ __dom.removeChild(h,c); c=__dom.childNode(h,false); }"
    "        for(var i=0;i<arguments.length;i++) insAt(h,nodesOf(arguments[i]),null); },"
    "      remove: function(){ var h=this._h; var p=__dom.parent(h); if(p!==null) __dom.removeChild(p,h); },"
     "      cloneNode: function(deep){ var h=this._h; var c=__dom.cloneNode(h, !!deep); if(c===null) return null; c=wrap(c);"
     "        if(typeof __G.__ceCloned==='function') __G.__ceCloned(this,c); return c; },"
    "      get parentNode(){ var h=this._h; var p=__dom.parent(h); if(p===null) return null; return shRoot(h,p)||wrap(p); },"
    "      get parentElement(){ var h=this._h; var p=__dom.parent(h); if(p===null||shRoot(h,p)) return null; p=wrap(p); return p&&p.nodeType===1?p:null; },"
    "      get firstChild(){ var h=this._h; var c=__dom.childNode(h,false); return c===null?null:wrap(c); },"
    "      get firstElementChild(){ var h=this._h; var c=__dom.firstChild(h); return c===null?null:wrap(c); },"
    "      get nextSibling(){ var h=this._h; var s=__dom.siblingNode(h,false); return s===null?null:wrap(s); },"
    "      get nextElementSibling(){ var h=this._h; var s=__dom.nextSibling(h); return s===null?null:wrap(s); },"
    "      get lastChild(){ var h=this._h; var c=__dom.childNode(h,true); return c===null?null:wrap(c); },"
    "      get lastElementChild(){ var h=this._h; var c=__dom.firstChild(h),l=null; while(c!==null){ l=c; c=__dom.nextSibling(c); } return l===null?null:wrap(l); },"
    "      get children(){ var h=this._h; return kidsOf(this,function(){ var r=[], c=__dom.firstChild(h); while(c!==null){ r.push(wrap(c)); c=__dom.nextSibling(c); } return r; }); },"
    "      get childNodes(){ var h=this._h; var r=[]; var c=__dom.childNode(h,false); while(c!==null){ r.push(wrap(c)); c=__dom.siblingNode(c,false); } return nodeList(r); },"
    "      get childElementCount(){ var h=this._h; var n=0; var c=__dom.firstChild(h); while(c!==null){ n++; c=__dom.nextSibling(c); } return n; },"
    "      hasChildNodes: function(){ var h=this._h; return __dom.childNode(h,false)!==null; },"
    /* The document node has no handle: it contains o when o's ancestor chain reaches its root
     * element (DOM 4.4 inclusive descendant). */
    "      contains: function(o){ var h=this._h; if(!o) return false; if(o===this) return true;"
    "        if(o._h===undefined) return false;"
    "        if(h===undefined){ if(this.nodeType!==9||!this.documentElement) return false; h=this.documentElement._h; }"
    "        for(var p=o._h;p!==null&&p!==undefined;){ if(p===h) return true; var q=__dom.parent(p); if(q!==null&&shRoot(p,q)) return false; p=q; } return false; },"
     "      getElementsByTagName: function(t){ var h=this._h; t=String(t); return coll(function(){ return wrapList(__dom.querySelectorAll(h, t)); }); },"
     "      getElementsByClassName: function(c){ var h=this._h; c=__clsSel(c); return coll(function(){ return c?wrapList(__dom.querySelectorAll(h, c)):[]; }); },"
      "      addEventListener: function(t,fn,o){ var h=this._h; if(h===undefined) return __G.__evSolo.add(this,t,fn,o); __G.__evAdd('n'+h,t,fn,o); },"
      "      removeEventListener: function(t,fn,o){ var h=this._h; if(h===undefined) return __G.__evSolo.remove(this,t,fn,o); __G.__evRemove('n'+h,t,fn,o); },"
      "      dispatchEvent: function(ev){ var h=this._h; return h===undefined?__G.__evSolo.dispatch(this,ev):__G.__evDispatch('n'+h,ev); },"
    "      querySelector: function(s){ var h=this._h; s=__G.__selCk(s,'Element.querySelector'); if(__G.__selProf) __G.__selTick('qs',s); return wrap(__dom.querySelector(h, s)); },"
    "      querySelectorAll: function(s){ var h=this._h; s=__G.__selCk(s,'Element.querySelectorAll'); if(__G.__selProf) __G.__selTick('qsa',s); return nodeList(wrapList(__dom.querySelectorAll(h, s))); },"
    "      matches: function(s){ var h=this._h; s=__G.__selCk(s,'Element.matches'); if(__G.__selProf) __G.__selTick('mt',s); return __dom.matches(h, s); },"
    "      webkitMatchesSelector: function(s){ var h=this._h; return __dom.matches(h, __G.__selCk(s,'Element.webkitMatchesSelector')); },"
    "      closest: function(s){ var h=this._h; s=__G.__selCk(s,'Element.closest'); if(__G.__selProf) __G.__selTick('cl',s); return wrap(__dom.closest(h, s)); },"
    "      focus: function(){ if(typeof __G.__elFocus==='function') __G.__elFocus(this); },"
    "      blur: function(){ if(typeof __G.__elBlur==='function') __G.__elBlur(this); },"
    /* HTML 6.4.4: synthetic click + activation behaviour (js_dom_ext.c, __elClick). */
    "      click: function(){ if(typeof __G.__elClick==='function') __G.__elClick(this); },"
     "      scrollIntoView: function(a){ var h=this._h; if(this.checkVisibility&&!this.checkVisibility()) return; if(typeof __G.__scrollIntoView==='function') __G.__scrollIntoView(h,a); },"
     "      getBoundingClientRect: function(){ var h=this._h; return gBox(h); },"
     "      getClientRects: function(){ var h=this._h; return __dom.rect(h)?[gBox(h)]:[]; },"
      "      get offsetWidth(){ var h=this._h; return gRect(h)[2]; }, get offsetHeight(){ var h=this._h; return gRect(h)[3]; },"
      "      get offsetLeft(){ return gOffset(this,0); }, get offsetTop(){ return gOffset(this,1); },"
      "      get offsetParent(){ return gOffParent(this); },"
      "      get clientWidth(){ var h=this._h; var v=gRoot(h); return v?v[2]:gRect(h)[2]; },"
      "      get clientHeight(){ var h=this._h; var v=gRoot(h); return v?v[3]:gRect(h)[3]; },"
      "      get scrollWidth(){ var h=this._h; var v=gRoot(h); return v?v[4]:gRect(h)[4]; },"
      "      get scrollHeight(){ var h=this._h; var v=gRoot(h); return v?v[5]:gRect(h)[5]; },"
      "      get scrollLeft(){ var h=this._h; var v=gRoot(h); return v?v[0]:0; },"
      "      get scrollTop(){ var h=this._h; var v=gRoot(h); return v?v[1]:__G.__innerTop(h); },"
      "      set scrollLeft(v){}, set scrollTop(v){ var h=this._h;"
      "        if(typeof __G.__isRootScroller==='function'&&__G.__isRootScroller(h)) __G.scrollTo({top:+v});"
      "        else __G.__setInnerTop(h,v); },"
    /* Reflected DOMTokenLists (HTML 2.6.2.1), backed by their attribute (identity-safe: only this
     * element). sup is the attribute's supported-token set; null (classList) => supports() throws
     * TypeError, as the spec says for a list without supported tokens. */
    "      __tokList:function(attr,sup){ var h=this._h;"
    "        function toks(){ var c=__dom.getAttribute(h,attr); return c?c.split(/\\s+/).filter(Boolean):[]; }"
    "        function put(a){ __dom.setAttribute(h,attr,a.join(' ')); }"
    "        var L={ contains:function(x){ return toks().indexOf(String(x))>=0; },"
    "          add:function(){ var t=toks(); for(var i=0;i<arguments.length;i++){var x=String(arguments[i]); if(t.indexOf(x)<0)t.push(x);} put(t); },"
    "          remove:function(){ var t=toks(); for(var i=0;i<arguments.length;i++){var j=t.indexOf(String(arguments[i])); if(j>=0)t.splice(j,1);} put(t); },"
    "          toggle:function(x,f){ x=String(x); var t=toks(); var has=t.indexOf(x)>=0; var add=(f===undefined)?!has:!!f; if(add&&!has)t.push(x); else if(!add&&has)t.splice(t.indexOf(x),1); put(t); return add; },"
    "          replace:function(a,b){ var t=toks(); var j=t.indexOf(String(a)); if(j>=0){t[j]=String(b);put(t);return true;} return false; },"
    "          get length(){ return toks().length; }, item:function(i){ return toks()[i]||null; },"
    "          forEach:function(f,t){ var a=toks(); for(var i=0;i<a.length;i++) f.call(t,a[i],i,L); },"
    "          keys:function(){ return toks().keys(); }, values:function(){ return toks()[Symbol.iterator](); },"
    "          entries:function(){ return toks().entries(); },"
    "          supports:function(x){ if(!sup) throw new TypeError(\"DOMTokenList has no supported tokens.\");"
    "            return sup.indexOf(String(x).toLowerCase())>=0; },"
    "          toString:function(){ return __dom.getAttribute(h,attr)||''; } };"
    "        Object.defineProperty(L,'value',{get:function(){ return __dom.getAttribute(h,attr)||''; },"
    "          set:function(v){ __dom.setAttribute(h,attr,String(v)); }});"
    "        Object.defineProperty(L,Symbol.iterator,{value:function(){ return toks()[Symbol.iterator](); }});"
    "        return new Proxy(L,{ get:function(t,p){ if(typeof p==='string'&&/^[0-9]+$/.test(p)){ var v=toks()[+p]; return v; }"
    "          return t[p]; } }); },"
    "      set classList(v){ this.setAttribute('class',String(v)); },"
    "      get classList(){ return this.__tokList('class',null); },"
    "      get sandbox(){ return this.tagName==='IFRAME'?this.__tokList('sandbox',['allow-downloads','allow-forms',"
    "        'allow-modals','allow-orientation-lock','allow-pointer-lock','allow-popups','allow-popups-to-escape-sandbox',"
    "        'allow-presentation','allow-same-origin','allow-scripts','allow-top-navigation',"
    "        'allow-top-navigation-by-user-activation','allow-top-navigation-to-custom-protocols']):undefined; },"
    "      set sandbox(v){ if(this.tagName==='IFRAME') __dom.setAttribute(this._h,'sandbox',String(v)); },"
    "      get rel(){ var v=__dom.getAttribute(this._h,'rel'); return v===null?'':v; },"
    "      set rel(v){ __dom.setAttribute(this._h,'rel',String(v)); },"
    "      get relList(){ var t=this.tagName;"
    "        if(t==='LINK') return this.__tokList('rel',['alternate','dns-prefetch','icon','manifest','modulepreload',"
    "          'next','pingback','preconnect','prefetch','preload','search','stylesheet']);"
    "        if(t==='A'||t==='AREA'||t==='FORM') return this.__tokList('rel',['noreferrer','noopener','opener']);"
    "        return undefined; },"
    "      set style(v){ this.style.cssText=String(v); },"
    /* A CSSStyleDeclaration over the style attribute (js_cssom, spec/js_cssom.md): writes go
     * through the attribute, so the next view derivation sees them (spec/js_dom.md 7j). */
    "      get style(){ if(this._style) return this._style; var px=__G.__cssInline(this);"
    "        Object.defineProperty(this,'_style',{value:px,configurable:true}); return px; }"
    "  };"
    "  function wrap(h){"
    "    if (h===null||h===undefined) return null;"
    "    if (h in __wc) return __wc[h];"
    /* Text / comment handles get their own wrapper (js_dom_ext __wrapChar). */
    "    var kd=__dom.nodeKind(h);"
    "    if ((kd===3||kd===8)&&typeof __G.__wrapChar==='function') return (__wc[h]=__G.__wrapChar(h,kd));"
    "    var tn0=__dom.tagName(h), tl=tn0?String(tn0).toLowerCase():'';"
    "    var el={_h:h, nodeType:1, ELEMENT_NODE:1, nodeValue:null};"
    /* HTMLMediaElement facade for <video>/<audio>: identity-safe stubs so
     * player scripts (canPlayType feature-detection, play/pause, muted/loop
     * reflection, buffered ranges) run without throwing. No network, no real
     * playback in the worker -- actual decoding happens in the trusted-side
     * media pipeline (spec/media_decoder.md); fixed values leak no identity. */
    "    (function(){ var tn=tl;"
    "      if(tn!=='video'&&tn!=='audio') return;"
    "      el.play=function(){ el.paused=false; return Promise.resolve(); };"
    "      el.pause=function(){ el.paused=true; };"
    "      el.load=function(){};"
    "      el.paused=true; el.ended=false; el.seeking=false; el.currentTime=0;"
    "      el.duration=NaN; el.volume=1; el.playbackRate=1; el.defaultPlaybackRate=1;"
    "      el.readyState=0; el.networkState=0; el.error=null; el.videoWidth=0; el.videoHeight=0;"
    "      el.HAVE_NOTHING=0; el.HAVE_METADATA=1; el.HAVE_CURRENT_DATA=2; el.HAVE_FUTURE_DATA=3; el.HAVE_ENOUGH_DATA=4;"
    "      el.NETWORK_EMPTY=0; el.NETWORK_IDLE=1; el.NETWORK_LOADING=2; el.NETWORK_NO_SOURCE=3;"
    "      var tr={length:0,start:function(){return 0;},end:function(){return 0;}};"
    "      el.buffered=tr; el.played=tr; el.seekable=tr;"
    "      el.textTracks={length:0,onaddtrack:null};"
    "      el.addTextTrack=function(){ return {mode:'disabled',cues:[],addCue:function(){},removeCue:function(){}}; };"
    "      function battr(nm){ Object.defineProperty(el,nm,{get:function(){return __dom.getAttribute(h,nm)!==null;},"
    "        set:function(v){ if(v) __dom.setAttribute(h,nm,nm); else __dom.removeAttribute(h,nm); }}); }"
    "      battr('muted'); battr('autoplay'); battr('loop'); battr('controls'); battr('playsinline');"
    "      Object.defineProperty(el,'currentSrc',{configurable:true,get:function(){ var v=__dom.getAttribute(h,'src');"
    "        if(v!==null) return v; var s=__dom.querySelector(h,'source');"
    "        if(s!==null){ var sv=__dom.getAttribute(s,'src'); if(sv!==null) return sv; } return ''; }});"
    "      ['play','pause','ended','timeupdate','canplay','canplaythrough','loadedmetadata','loadeddata',"
    "       'durationchange','volumechange','playing','waiting','seeking','seeked','stalled','suspend',"
    "       'abort','emptied','ratechange'].forEach(function(t){ __G.__evHandlerProps(el,'n'+h,[t]); });"
    "      if(__G.__mediaWire) __G.__mediaWire(el,h);"
    "    })();"
    /* instanceof HTMLElement/Element/Node/EventTarget hold for every wrapper. */
    "    Object.setPrototypeOf(el, __G.__elProto?((__G.__elProtoFor&&__G.__elProtoFor(tn0))||__G.__elProto):EB);"
    /* <canvas>: width/height reflect the attributes (300x150 by default); getContext
     * gives the software 2D context ('2d' only -- webgl is null, the standard "not
     * supported" answer), buffer area capped at 1 megapixel (worker memory). */
    "    if(tl==='img'&&__G.__imgWire) __G.__imgWire(el,h);"
    "    (function(){ if(tl!=='canvas') return; if(__G.__c2dWire){ __G.__c2dWire(el,h); return; }"
    "      function dim(a,d){ var v=parseInt(__dom.getAttribute(h,a),10); return (isFinite(v)&&v>=0)?v:d; }"
    "      Object.defineProperty(el,'width',{get:function(){ return dim('width',300); },"
    "        set:function(v){ __dom.setAttribute(h,'width',String(Math.max(0,v|0))); }});"
    "      Object.defineProperty(el,'height',{get:function(){ return dim('height',150); },"
    "        set:function(v){ __dom.setAttribute(h,'height',String(Math.max(0,v|0))); }});"
    "      var c2=null;"
    "      el.getContext=function(t){ if(String(t)!=='2d') return null;"
    "        if(c2===null&&__G.__CanvasCtx){ var w=el.width, hh=el.height;"
    "          if(w*hh>1048576){ var k=Math.sqrt(1048576/(w*hh)); w=Math.floor(w*k); hh=Math.floor(hh*k); }"
    "          c2=__G.__canvasFill(new __G.__CanvasCtx(w,hh)); c2.canvas=el; }"
    "        return c2; };"
    "      el.toDataURL=function(t){ var c=el.getContext('2d'); return c?c.toDataURL(t):'data:,'; };"
    "      el.toBlob=function(cb){ if(typeof cb==='function') __G.__later(function(){ cb(null); },0); };"
    "    })();"
    /* <template>.content: one DocumentFragment per template, stable identity. */
    /* The content lives in a detached holder element, so its nodes are REAL (sibling links,
     * native cloneNode); innerHTML parses into the holder instead of the template's children. */
    "    (function(){ if(tl!=='template') return;"
    "      var tc=null, hold=null; function holder(){ if(hold===null){ hold=__G.document.createElement('div'); __dom.takeTemplate(h,hold._h); } return hold; }"
    "      Object.defineProperty(el,'content',{get:function(){ if(tc===null) tc=mkHolderFrag(holder());"
    "        return tc; }});"
    "      Object.defineProperty(el,'innerHTML',{configurable:true,get:function(){ return holder().innerHTML; },"
    "        set:function(v){ holder().innerHTML=String(v); }}); })();"
    "    __G.__hostHide(el);"
    "    __wc[h]=el;"
    "    return el;"
    "  }"
    "  __G.__wrap=wrap;"
    "  function wrapList(hs){ var r=[]; for (var i=0;i<hs.length;i++) r.push(wrap(hs[i])); return r; }"
    /* getElementsByClassName's argument, a set of tokens in any order (DOM 4.4), as a selector. */
    "  function __clsSel(c){ return String(c).trim().split(/\\s+/).filter(Boolean).map(function(x){ return '.'+__G.CSS.escape(x); }).join(''); }"
    /* A NodeList, not an Array (DOM 4.2.10.1): own indices, `length` on the prototype. A page tells an
     * Array apart in one line (Array.isArray, toString tag, `instanceof NodeList`). */
    "  var NLN=new WeakMap();"
    "  function nodeList(a){ var C=__G.NodeList, P=C&&C.prototype; if(!P||typeof P!=='object') return a;"
    "    var o=Object.create(P); for(var i=0;i<a.length;i++) o[i]=a[i]; NLN.set(o,a.length); return o; }"
    "  __G.__nodeList=nodeList; __G.__nodeListLen=function(o){ return NLN.get(o); };"
    /* A live HTMLCollection over what read() returns now (js_collection). */
    "  function coll(read){ var L=__G.__liveColl; return typeof L==='function'?L(read):read(); }"
    /* [SameObject] (DOM 4.2.6): el.children is one object for the life of el. */
    "  var KC=new WeakMap(); function kidsOf(el,read){ var c=KC.get(el); if(c===undefined) KC.set(el,c=coll(read)); return c; }"
    "  __G.__wrapList=wrapList;"
    /* Engine shims that must see every tree (frames to load, elements to upgrade); page queries stop at a shadow boundary. */
    "  __G.__qDeep=function(sel){ return wrapList(__dom.queryAllDeep(-1,String(sel))); };"
    "  var loadCbs=[], timers=[];"
    "  __G.__queueTimer=function(fn){ if(typeof fn==='function') timers.push(fn); };"
    /* Page-lifecycle listeners keep their own queue, fired once by __fireDeferred.
     * Returns 1 when the type is a lifecycle type (consumed), 0 otherwise. */
    "  function isLoadType(type){ return type==='load'||type==='DOMContentLoaded'||type==='readystatechange'; }"
    /* Each entry remembers its type and target ('w' window / 'd' document) so the
     * listener receives a real event; a {handleEvent} object is a listener too. */
    "  function lcIdx(type,fn,tg){ for(var i=0;i<loadCbs.length;i++){ var c=loadCbs[i];"
    "      if(c.f===fn&&c.t===type&&c.tg===tg) return i; } return -1; }"
    "  function addL(type,fn,tg){ if(!isLoadType(type)) return 0;"
    "    if((typeof fn==='function'||(fn&&typeof fn.handleEvent==='function'))&&lcIdx(type,fn,tg)<0)"
    "      loadCbs.push({f:fn,t:type,tg:tg}); return 1; }"
    "  function delL(type,fn,tg){ if(!isLoadType(type)) return; var i=lcIdx(type,fn,tg); if(i>=0) loadCbs.splice(i,1); }"
    "  var d={"
    "    getElementById: function(id){ return wrap(__dom.getElementById(String(id))); },"
    "    getElementsByTagName: function(t){ t=String(t); return coll(function(){ return wrapList(t==='*'?__dom.querySelectorAll(-1,t):__dom.getByTag(t)); }); },"
    "    getElementsByClassName: function(c){ c=__clsSel(c); return coll(function(){ return c?wrapList(__dom.querySelectorAll(-1,c)):[]; }); },"
    "    createElement: function(t){ return wrap(__dom.createElement(String(t))); },"
    "    createElementCustom: function(t){ var el=wrap(__dom.createElement(String(t)));"
    "      var ce=g.customElements; if(ce && ce._defs && ce._defs[t]){"
    "        try{ var ctor=ce._defs[t]; if(typeof ctor==='function'){"
    "          var inst=Object.create(ctor.prototype); ctor.call(inst);"
    "          if(typeof inst.connectedCallback==='function'){"
    "            if(!ce._pending) ce._pending=[]; ce._pending.push(inst);"
    "          }"
    "        }}catch(e){}"
    "      } return el;"
    "    },"
    "    createTextNode: function(t){ return wrap(__dom.createChar(3,String(t))); },"
    "    addEventListener: function(type,fn,o){ if(!addL(String(type),fn,'d')) __G.__evAdd('d',type,fn,o); },"
    /* Node identity of the document itself: Sizzle/jQuery's setDocument gates on
     * 9===doc.nodeType && doc.documentElement before it binds its internal document
     * reference; without nodeType:9 that reference stays undefined and every later
     * doc.createElement() throws "cannot read property createElement of undefined",
     * aborting the whole library bundle. defaultView is the window it lives in. */
    "    removeEventListener: function(type,fn,o){ delL(String(type),fn,'d'); __G.__evRemove('d',type,fn,o); },"
    "    readyState:'loading',"
    "    write: function(){}, writeln: function(){}, open: function(){}, close: function(){},"
    "    nodeType:9, DOCUMENT_NODE:9, nodeName:'#document', ownerDocument:null,"
    /* createDocumentFragment: jQuery's buildFragment uses this during DOM manipulation.
     * Returns a fragment object (__frag[] accumulates appended children; when the
     * fragment is appended to a real node its children are moved, not the fragment). */
    "    createDocumentFragment: function(){ return {__frag:[], nodeType:11,"
    "      appendChild:function(c){ if(c&&c._h!==undefined) this.__frag.push(c); return c; },"
    "      firstChild:null, lastChild:null, childNodes:[], textContent:'',"
    "      querySelector:function(){return null;}, querySelectorAll:function(){return [];},"
    "      getElementById:function(){return null;}, getElementsByTagName:function(){return [];},"
    "      cloneNode:function(){return {__frag:[],nodeType:11,appendChild:function(c){if(c&&c._h!==undefined)this.__frag.push(c);return c;}};},"
    "      removeChild:function(c){return c;}, replaceChild:function(n,o){return o;},"
    "      insertBefore:function(n,ref){return n;}, hasChildNodes:function(){return false;} } },"
    "  };"
    "  Object.defineProperty(d,'defaultView',{get:function(){return __G;},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'title',{get:function(){return __dom.getTitle();},"
    "    set:function(v){__dom.setTitle(String(v));},enumerable:true,configurable:true});"
    "  function tagOne(t){ var a=__dom.getByTag(t); return a.length?wrap(a[0]):null; }"
    "  Object.defineProperty(d,'body',{get:function(){return tagOne('body');},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'head',{get:function(){return tagOne('head');},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'documentElement',{get:function(){return tagOne('html');},enumerable:true,configurable:true});"
    /* ParentNode on the document: the root element is its only element child. */
    "  Object.defineProperty(d,'firstElementChild',{get:function(){return tagOne('html');},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'lastElementChild',{get:function(){return tagOne('html');},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'children',{get:function(){return coll(function(){var r=tagOne('html');return r?[r]:[];});},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'childElementCount',{get:function(){return tagOne('html')?1:0;},enumerable:true,configurable:true});"
    /* document.fonts: a benign FontFaceSet stub so feature-detecting scripts that call
     * document.fonts.load(...)/ready do not throw -- the literal cause of google.com's
     * "cannot read property 'load' of undefined". Identity-neutral: fixed values, no
     * real font enumeration, never touches the network. */
    "  d.fonts={status:'loaded',size:0,ready:Promise.resolve(),"
    "    load:function(){return Promise.resolve([]);},check:function(){return true;},"
    "    add:function(){},delete:function(){},clear:function(){},forEach:function(){},"
    "    addEventListener:function(){},removeEventListener:function(){}};"
    /* Identity-safe ambient surface: no real cookie/referrer leaks, storage is
     * EPHEMERAL in-memory (Zero Knowledge -- never persisted, gone each load). */
    /* document.cookie: an in-memory session cookie jar, DISABLED by default (__ck
     * null => get returns '' and set is a no-op: identity-safe, Zero Knowledge for
     * every untrusted site). The trusted parent ENABLES and seeds it via jd_set_cookies
     * (globalThis.__ckEnable) only for a host in allow.conf AND js.conf, so a page's
     * consent/session JS (e.g. Google) can read and set cookies. Jar contents never
     * touch disk (the process holds them; gone on exit) and cross back to the parent's
     * ephemeral network jar via jd_get_cookies (globalThis.__ckDump). */
    "  var __ck=null;"
    "  function __ckSer(){ if(__ck===null) return ''; var a=[]; for(var k in __ck) if(Object.prototype.hasOwnProperty.call(__ck,k)) a.push(k+'='+__ck[k]); return a.join('; '); }"
    "  function __ckAssign(v){ if(__ck===null) return; v=String(v); var semi=v.indexOf(';');"
    "    var pair=(semi<0?v:v.substring(0,semi)); var eq=pair.indexOf('='); if(eq<0) return;"
    "    var name=pair.substring(0,eq).replace(/^\\s+|\\s+$/g,''); if(name==='') return;"
    "    var val=pair.substring(eq+1).replace(/^\\s+|\\s+$/g,'');"
    "    var attrs=(semi<0?'':v.substring(semi+1)).toLowerCase(); var del=false;"
    "    var mm=attrs.match(/max-age\\s*=\\s*(-?[0-9]+)/); if(mm&&parseInt(mm[1],10)<=0) del=true;"
    "    var me=attrs.match(/expires\\s*=\\s*([^;]+)/); if(me){ var t=Date.parse(me[1]); if(!isNaN(t)&&t<=Date.now()) del=true; }"
    "    if(del) delete __ck[name]; else __ck[name]=val; }"
    "  __G.__ckEnable=function(seed){ __ck={}; seed=String(seed||'');"
    "    var parts=seed.split(';'); for(var i=0;i<parts.length;i++){ var p=parts[i]; var eq=p.indexOf('=');"
    "      if(eq>0){ var n=p.substring(0,eq).replace(/^\\s+|\\s+$/g,''); if(n) __ck[n]=p.substring(eq+1).replace(/^\\s+|\\s+$/g,''); } } };"
    "  __G.__ckDump=function(){ return __ckSer(); };"
    "  Object.defineProperty(d,'cookie',{get:function(){return __ckSer();},set:function(v){__ckAssign(v);},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'referrer',{get:function(){return '';},enumerable:true,configurable:true});"
    "  __G.__selCk=function(s,w){ s=String(s); if(!__dom.selOk(s)) throw new __G.DOMException(w+\": '\"+s+\"' is not a valid selector\",'SyntaxError'); return s; };"
    "  d.querySelector=function(s){ return wrap(__dom.querySelector(-1, __G.__selCk(s,'Document.querySelector'))); };"
    "  d.querySelectorAll=function(s){ return nodeList(wrapList(__dom.querySelectorAll(-1, __G.__selCk(s,'Document.querySelectorAll')))); };"
    "  d.getElementsByName=function(n){ return nodeList(wrapList(__dom.querySelectorAll(-1, '[name=\"'+String(n).replace(/\"/g,'')+'\"]'))); };"
    /* createElementNS: the namespace is ignored (SVG/MathML become plain elements),
     * enough to keep scripts that build namespaced nodes from throwing. */
    "  d.createElementNS=function(ns,t){ return wrap(__dom.createElement(String(t))); };"
    "  d.createComment=function(t){ return wrap(__dom.createChar(8,String(t))); };"
    /* DocumentFragment: collects appended element children in __frag; a real node's
     * appendChild/insertBefore re-parents those children (see wrap()). Complete
     * enough (cloneNode/lastChild/removeChild/insertBefore) that library feature
     * detection does not throw: jQuery clones a fragment twice and reads .lastChild
     * (b.checkClone); a missing cloneNode aborted the whole bundle -> "$ is not
     * defined". cloneNode(deep) returns a fresh fragment via mkFrag (recursively
     * cloneable), deep-cloning each child. */
    /* A DocumentFragment (and so a ShadowRoot) is an EventTarget: its key is registered lazily,
     * on the first listener, so the jQuery-style fragments that never listen cost nothing. */
    "  var fragSeq=0;"
    /* A fragment's members are own properties (the prototype must stay inert, see
     * spec/js_dom.md 7r), so a library that swaps the prototype after creation would be shadowed:
     * ShadyDOM builds its ShadowRoot as createDocumentFragment() with __proto__ = ShadyRoot.prototype,
     * and the engine's physical child list hid the logical one (Polymer @query found nothing).
     * protoYield makes each own function/accessor defer to the CURRENT prototype once it is no
     * longer the original; an untouched fragment pays one getPrototypeOf compare per access.
     * The delegation is NON-reentrant per member: the new prototype's version reads the engine's
     * native accessor, which resolves back to this own member, and that nested call must run the
     * engine's own implementation instead of delegating again (an endless loop otherwise). The
     * wrapper keeps the original as `_orig`: the native aliases (Node.prototype accessors that
     * polyfills capture as __shady_native_*) call THAT, never the replacement prototype's version. */
    "  function protoLookup(o,n){ for(;o;o=Object.getPrototypeOf(o)){ var d=Object.getOwnPropertyDescriptor(o,n); if(d) return d; } return null; }"
    "  function protoYield(f){ var base=Object.getPrototypeOf(f), names=Object.getOwnPropertyNames(f);"
    "    names.forEach(function(n){ if(n.charAt(0)==='_') return; var d=Object.getOwnPropertyDescriptor(f,n); if(!d||!d.configurable) return;"
    "      if(d.get){ var g=d.get, st=d.set, busy=false;"
    "        var ng=function(){ var s=(this&&typeof this==='object')?this:f, p=Object.getPrototypeOf(s);"
    "          if(p!==base&&!busy){ var pd=protoLookup(p,n);"
    "            if(pd&&pd.get&&pd.get!==ng){ busy=true; try{ return pd.get.call(s); }finally{ busy=false; } }"
    "            if(pd&&!pd.get&&('value' in pd)) return pd.value; } return g.call(s); };"
    "        var busyS=false, ns=st&&function(v){ var s=(this&&typeof this==='object')?this:f, p=Object.getPrototypeOf(s);"
    "          if(p!==base&&!busyS){ var pd=protoLookup(p,n);"
    "            if(pd&&pd.set&&pd.set!==ns){ busyS=true; try{ pd.set.call(s,v); }finally{ busyS=false; } return; } } st.call(s,v); };"
    "        if(ns) Object.defineProperty(ns,'_orig',{value:st});"
    "        Object.defineProperty(ng,'_orig',{value:g}); Object.defineProperty(f,n,{configurable:true,enumerable:d.enumerable,get:ng,set:ns}); }"
    "      else if(typeof d.value==='function'){ var fn=d.value, busyF=false;"
    "        var nf=function(){ var s=(this&&typeof this==='object')?this:f, p=Object.getPrototypeOf(s);"
    "          if(p!==base&&!busyF){ var pd=protoLookup(p,n);"
    "            if(pd&&typeof pd.value==='function'&&pd.value!==nf){ busyF=true; try{ return pd.value.apply(s,arguments); }finally{ busyF=false; } } }"
    "          return fn.apply(s,arguments); };"
    "        Object.defineProperty(nf,'_orig',{value:fn}); Object.defineProperty(f,n,{configurable:true,enumerable:d.enumerable,writable:true,value:nf}); } });"
    "    return f; }"
    "  function fragProto(f,n){ var C=__G[n]; if(typeof C==='function'&&C.prototype) Object.setPrototypeOf(f,C.prototype);"
    "    return __G.__fragFill?__G.__fragFill(f):f; }"
    "  function mkFrag(){ var kids=[]; var fk=null;"
    "    function fkey(){ if(fk===null){ fk='oF'+(++fragSeq); __G.__objRegister('F'+fragSeq,f); } return fk; }"
    "function flat(a){ var out=[]; for(var i=0;i<a.length;i++){ var c=a[i];"
    "  if(c&&c.__frag){ var m=c.__frag.slice(); c.__frag.length=0; for(var j=0;j<m.length;j++) out.push(m[j]); }"
    "  else if(c&&c._h!==undefined) out.push(c); } return out; }"
    "function fq(s,one){ var out=[]; for(var i=0;i<kids.length;i++){ var k=kids[i]; if(!k||k.nodeType!==1) continue;"
    "  if(k.matches&&k.matches(s)){ out.push(k); if(one) return out; }"
    "  var sub=k.querySelectorAll?k.querySelectorAll(s):[]; for(var j=0;j<sub.length;j++){ out.push(sub[j]); if(one) return out; } } return out; }"
    "    var f={nodeType:11, __frag:kids, getRootNode:function(){ return f; },"
    "    normalize:function(){ for(var i=0;i<kids.length;i++){ var k=kids[i]; if(!k) continue;"
    "      if(k.nodeType===3){ var d=String(k.nodeValue||''), m=false;"
    "        while(i+1<kids.length&&kids[i+1]&&kids[i+1].nodeType===3){ d+=String(kids[i+1].nodeValue||''); kids.splice(i+1,1); m=true; }"
    "        if(d===''){ kids.splice(i,1); i--; } else if(m) k.nodeValue=d; }"
    "      else if(k.nodeType===1&&typeof k.normalize==='function') k.normalize(); } },"
    "    addEventListener:function(t,fn,o){ __G.__evAdd(fkey(),t,fn,o); },"
    "    removeEventListener:function(t,fn,o){ __G.__evRemove(fkey(),t,fn,o); },"
    "    dispatchEvent:function(ev){ return __G.__evDispatch(fkey(),ev); },"
    "    appendChild:function(c){ if(c&&c.__frag){ for(var i=0;i<c.__frag.length;i++) kids.push(c.__frag[i]); c.__frag.length=0; return c; } if(c&&c._h!==undefined) kids.push(c); return c; },"
    "    insertBefore:function(n,ref){ var l=flat([n]); var i=ref?kids.indexOf(ref):-1; if(i<0) for(var j=0;j<l.length;j++) kids.push(l[j]); else kids.splice.apply(kids,[i,0].concat(l)); return n; },"
    "    removeChild:function(c){ var i=kids.indexOf(c); if(i>=0) kids.splice(i,1); return c; },"
    "    append:function(){ var l=flat(arguments); for(var i=0;i<l.length;i++) kids.push(l[i]); },"
    "    prepend:function(){ var l=flat(arguments); kids.splice.apply(kids,[0,0].concat(l)); },"
    "    cloneNode:function(deep){ var g2=mkFrag(); if(deep){ for(var i=0;i<kids.length;i++){ var k=kids[i]; g2.__frag.push(k&&k.cloneNode?k.cloneNode(true):k); } } return g2; },"
    "    get childNodes(){ return kids.slice(); }, get children(){ return kids.filter(function(k){ return k&&k.nodeType===1; }); },"
    "    get firstChild(){ return kids.length?kids[0]:null; },"
    "    get lastChild(){ return kids.length?kids[kids.length-1]:null; },"
    "    get childElementCount(){ return this.children.length; }, hasChildNodes:function(){ return kids.length>0; },"
    "    getElementById:function(id){ var r=fq('[id=\\\"'+String(id).replace(/[\\\"\\\\]/g,'\\\\$&')+'\\\"]',true); return r.length?r[0]:null; },"
    "    get firstElementChild(){ for(var i=0;i<kids.length;i++) if(kids[i]&&kids[i].nodeType===1) return kids[i]; return null; },"
    "    querySelector:function(s){ var r=fq(String(s),true); return r.length?r[0]:null; }, querySelectorAll:function(s){ return fq(String(s),false); } }; return protoYield(fragProto(f,'ShadowRoot')); }"
    /* A DocumentFragment over real nodes: every member delegates to the holder element that owns
     * them. __frag is a fresh snapshot, which nodesOf() moves natively into the new parent. */
    "  function mkHolderFrag(h){"
    "    var f={nodeType:11, nodeName:'#document-fragment', nodeValue:null, DOCUMENT_FRAGMENT_NODE:11, _h:h._h,"
    "      get __frag(){ return Array.prototype.slice.call(h.childNodes); },"
    "      appendChild:function(c){ h.appendChild(c); return c; },"
    "      insertBefore:function(n,r){ h.insertBefore(n,r||null); return n; },"
    "      normalize:function(){ h.normalize(); },"
    "      removeChild:function(c){ h.removeChild(c); return c; },"
    "      replaceChild:function(n,o){ h.replaceChild(n,o); return o; },"
    "      append:function(){ h.append.apply(h,arguments); }, prepend:function(){ h.prepend.apply(h,arguments); },"
    "      replaceChildren:function(){ h.replaceChildren.apply(h,arguments); },"
    "      cloneNode:function(deep){ return mkHolderFrag(h.cloneNode(!!deep)); },"
    "      get childNodes(){ return h.childNodes; }, get children(){ return h.children; },"
    "      get firstChild(){ return h.firstChild; }, get lastChild(){ return h.lastChild; },"
    "      get firstElementChild(){ return h.firstElementChild; }, get lastElementChild(){ return h.lastElementChild; },"
    "      get childElementCount(){ return h.childElementCount; }, hasChildNodes:function(){ return h.hasChildNodes(); },"
    "      get textContent(){ return h.textContent; }, set textContent(v){ h.textContent=v; },"
    "      get ownerDocument(){ return __G.document; }, getRootNode:function(){ return f; },"
    "      querySelector:function(s){ return h.querySelector(s); }, querySelectorAll:function(s){ return h.querySelectorAll(s); },"
    "      getElementById:function(i){ return h.querySelector('[id=\"'+String(i).replace(/[\\\"]/g,'\\$&')+'\"]'); },"
    "      addEventListener:function(){ return h.addEventListener.apply(h,arguments); },"
    "      removeEventListener:function(){ return h.removeEventListener.apply(h,arguments); },"
    "      dispatchEvent:function(e){ return h.dispatchEvent(e); } };"
    /* The holder's wrapper IS the fragment: parentNode/getRootNode of a child answer the fragment
     * (lit-html inserts next to its markers through marker.parentNode). */
    "    __wc[h._h]=f; return protoYield(fragProto(f,'DocumentFragment')); }"
    "  d.createDocumentFragment=function(){ return mkHolderFrag(wrap(__dom.createElement('fragment'))); };"
    /* A shadow root keeps its list apart: its nodes live in the host's light tree (js_dom_ext). */
    "  __G.__mkShadowFrag=function(){ return mkFrag(); };"
    "  d.append=function(){ var r=tagOne('html'); if(r) r.append.apply(r,arguments); };"
    "  d.prepend=function(){ var r=tagOne('html'); if(r) r.prepend.apply(r,arguments); };"
    /* The event interfaces are js_events' (spec/js_events.md), installed before this shim. */
    "  var mkEvent=__G.__mkEvent, evSet=__G.__evSet;"
    "  d.createEvent=function(t){ if(arguments.length<1) throw new TypeError('Document.createEvent: At least 1 argument required, but only 0 passed');"
    "    return __G.__mkLegacyEvent(t); };"
    "  Object.defineProperty(d,'hidden',{get:function(){return false;},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'visibilityState',{get:function(){return 'visible';},enumerable:true,configurable:true});"
    "  d.hasFocus=function(){return true;}; d.currentScript=null;"
    "  d.characterSet='UTF-8'; d.charset='UTF-8'; d.compatMode='CSS1Compat'; d.dir=''; d.designMode='off';"
    "  Object.defineProperty(d,'activeElement',{get:function(){return tagOne('body');},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'scripts',{get:function(){return coll(function(){return wrapList(__dom.getByTag('script'));});},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'images',{get:function(){return coll(function(){return wrapList(__dom.getByTag('img'));});},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'forms',{get:function(){return coll(function(){return wrapList(__dom.getByTag('form'));});},enumerable:true,configurable:true});"
    "  Object.defineProperty(d,'links',{get:function(){return coll(function(){return wrapList(__dom.querySelectorAll(-1,'a[href]'));});},enumerable:true,configurable:true});"
    "  d.dispatchEvent=function(ev){ return __G.__evDispatch('d',ev); };"
    "  d.implementation={ hasFeature:function(){return true;}, createHTMLDocument:function(){return d;} };"
    "  __G.document=d;"
    "  if (typeof __G.window==='undefined') __G.window=__G;"
    "  function memStore(){ var m={};"
    "    return { getItem:function(k){k=String(k);return Object.prototype.hasOwnProperty.call(m,k)?m[k]:null;},"
    "      setItem:function(k,v){m[String(k)]=String(v);},"
    "      removeItem:function(k){delete m[String(k)];},"
    "      clear:function(){m={};}, key:function(i){var ks=Object.keys(m);return i<ks.length?ks[i]:null;},"
    "      get length(){return Object.keys(m).length;} }; }"
    "  if (typeof __G.localStorage==='undefined') __G.localStorage=memStore();"
    "  if (typeof __G.sessionStorage==='undefined') __G.sessionStorage=memStore();"
    "  if (typeof __G.history==='undefined') __G.history={length:1,"
    "    state:null,pushState:function(){},replaceState:function(){},back:function(){},"
    "    forward:function(){},go:function(){}};"
    "  if (typeof __G.location==='undefined') __G.location={href:'',protocol:'https:',"
    "    host:'',hostname:'',pathname:'/',search:'',hash:'',origin:'',"
    "    assign:function(){},replace:function(){},reload:function(){}};"
    "  if (typeof __G.console==='undefined')"
    "    __G.console={log:function(){},warn:function(){},error:function(){},"
    "      info:function(){},debug:function(){}};"
    /* Intl lives in its own module (js_intl.c, spec/js_intl.md), installed before this shim. */
    "  if (typeof __G.DOMStringMap==='undefined'){ (function(){"
    "    function DOMStringMap(){ throw new TypeError('Illegal constructor'); }"
    "    Object.defineProperty(__G,'DOMStringMap',{value:DOMStringMap,writable:true,configurable:true,enumerable:false}); })(); }"
    /* HTMLMediaElement.canPlayType as Firefox 153 on Linux answers it (measured): a container alone
     * is "maybe", "probably" only when every listed codec is one it decodes; HLS, MPEG-TS and Ogg
     * video are not native media in Firefox (players then take the MSE path, which exists). */
    "  __G.__canPlayType=function canPlayType(t){ t=String(t===undefined?'':t); var i=t.indexOf(';'), ess=(i<0?t:t.slice(0,i)).trim().toLowerCase();"
    "    var C={'video/mp4':'avc1 avc3 hev1 hvc1 av01 mp4a mp3 opus flac','audio/mp4':'mp4a mp3 opus flac','audio/x-m4a':'mp4a','video/x-m4v':'avc1 mp4a',"
    "      'video/webm':'vp8 vp9 vp09 av01 av1 vorbis opus','audio/webm':'vorbis opus','audio/ogg':'vorbis opus flac','application/ogg':'vorbis opus flac',"
    "      'audio/mpeg':'mp3','audio/mp3':'mp3','audio/aac':'','audio/wav':'1','audio/wave':'1','audio/x-wav':'1','audio/flac':'flac','audio/x-flac':'flac',"
    "      'video/quicktime':'avc1 mp4a','video/x-matroska':'avc1 hev1 vp8 vp9 av01 opus vorbis mp4a'}, k=C[ess];"
    "    if(k===undefined) return ''; var m=/;\\s*codecs\\s*=\\s*(\"([^\"]*)\"|([^;]*))/i.exec(t); if(!m) return 'maybe';"
    "    var list=(m[2]!==undefined?m[2]:m[3]).split(',').map(function(c){ return c.trim().toLowerCase(); }).filter(Boolean), ok=k.split(' ');"
    "    if(!list.length) return ''; for(var j=0;j<list.length;j++){ var c=list[j].split('.')[0]; if(ok.indexOf(c)<0) return ''; } return 'probably'; };"
    "  __G.addEventListener=function(type,fn,o){ if(!addL(String(type),fn,'w')) __G.__evAdd('w',type,fn,o); };"
    "  __G.removeEventListener=function(type,fn,o){ delL(String(type),fn,'w'); __G.__evRemove('w',type,fn,o); };"
    "  __G.dispatchEvent=function(ev){ return __G.__evDispatch('w',ev); };"

    /* Timers with REAL delays (2026-07-11): each entry is {f, due, iv, id} where
     * due is the remaining virtual ms (the trusted parent advances the clock via
     * OP_TICK -> __tickTimers(elapsed); no real clock leaks -- anti-fp) and iv is
     * the setInterval period (0 = one-shot). A missing/invalid delay is 0 (fires
     * on the load pump, the historical behaviour). clearTimeout/clearInterval
     * cancel by id. rAF/rIC keep due 0 (the v1 "frame" is the pump). */
    "  var tmSeq=0;"
    /* A timer taken out of `timers` to fire is still cancellable: `firing` holds the round
     * being run, and a cancelled timer is marked dead so it neither runs nor re-arms. */
    "  var firing=[];"
    "  function tmAdd(fn,ms,iv,args){ if(typeof fn!=='function') return 0;"
    "    var d=(typeof ms==='number'&&ms>0)?ms:0;"
    "    timers.push({f:fn,a:args,due:d,iv:iv?Math.max(d,16):0,id:++tmSeq,dead:0}); return tmSeq; }"
    "  function tmDel(id){ var i;"
    "    for(i=0;i<firing.length;i++) if(firing[i].id===id) firing[i].dead=1;"
    "    for(i=0;i<timers.length;i++) if(timers[i].id===id){ timers[i].dead=1; timers.splice(i,1); return; } }"
    "  function tmArgs(a){ return a.length>2?Array.prototype.slice.call(a,2):null; }"
    "  __G.setTimeout=function(fn,ms){ return tmAdd(fn,ms,0,tmArgs(arguments)); };"
    /* The host's own tasks (port messages, load events, XHR): a page may replace setTimeout. */
    "  Object.defineProperty(__G,'__later',{value:__G.setTimeout,configurable:true});"
    "  __G.setInterval=function(fn,ms){ return tmAdd(fn,ms,1,tmArgs(arguments)); };"
    "  __G.clearTimeout=tmDel; __G.clearInterval=tmDel;"
    /* rAF/rIC feed the same synthetic timer queue. The rAF callback receives the frame time on
     * the page's own (already coarsened) performance.now() clock: no new clock leaks, and a
     * stamp stuck at 0 was a bot signal. rAF runs once per frame (16 ms): as a 0 ms timer a
     * rAF loop re-ticked with ~0 ms elapsed and the virtual clock never advanced. An idle
     * callback gets the usual 50 ms idle period. */
    "  function frameNow(){ var p=__G.performance; return (p&&typeof p.now==='function')?p.now():0; }"
    "  __G.requestAnimationFrame=function(fn){ if(typeof fn!=='function') return 0;"
    "    var id=tmAdd(function(){ fn(frameNow()); },16,0); timers[timers.length-1].raf=1; return id; };"
    "  __G.cancelAnimationFrame=tmDel;"
    "  __G.requestIdleCallback=function(fn){ if(typeof fn!=='function') return 0;"
    "    return tmAdd(function(){ var dl=frameNow()+50;"
    "      fn({didTimeout:false,timeRemaining:function(){ return Math.max(0,dl-frameNow()); }}); },0,0); };"
    "  __G.cancelIdleCallback=tmDel;"
    "  __G.queueMicrotask=function(fn){ if(typeof fn==='function') Promise.resolve().then(fn); };"
    /* Advances the virtual clock and fires everything due, in bounded ROUNDS (a
     * timer may schedule more timers). Intervals re-arm. Returns fired count. */
    "  __G.__tickTimers=function(elapsed){"
    "    var e=Number(elapsed)||0, fired=0, rounds=0;"
    "    for (var i=0;i<timers.length;i++) timers[i].due-=e;"
    "    while (rounds<8 && fired<256){"
    "      var due=[], rest=[];"
    "      for (var i=0;i<timers.length;i++) (timers[i].due<=0?due:rest).push(timers[i]);"
    "      if (due.length===0) break;"
    "      timers=rest; rounds++; firing=due;"
    "      for (var j=0;j<due.length;j++){ var t=due[j];"
    "        if (t.dead) continue;"
    /* Over the per-tick cap: not fired, not lost -- back in the queue for the next tick. */
    "        if (fired>=256){ timers.push(t); continue; }"
    "        fired++;"
    "        try{ if(t.a) t.f.apply(__G,t.a); else t.f.call(__G); }catch(ex){ __G.__reportError(ex); }"
    "        if (t.iv>0 && !t.dead){ t.due=t.iv; timers.push(t); }"
    "      }"
    "      firing=[];"
    "    }"
    "    return fired;"
    "  };"
    /* Smallest remaining delay (>= 0), or -1 when nothing is pending -- the parent
     * uses it to schedule the next OP_TICK. */
    "  __G.__nextTimerMs=function(){"
    "    var m=-1;"
    "    for (var i=0;i<timers.length;i++){"
    "      var d=timers[i].due>0?timers[i].due:0;"
    "      if (m<0||d<m) m=d;"
    "    }"
    "    return m;"
    "  };"
    /* Synthetic, bounded "page loaded" pump: fire load handlers, then drain the
     * zero-delay timers (rAF loops, chained setTimeout with no delay). Timers with
     * a real delay stay queued for __tickTimers; microtasks are js_pump_jobs'. */
    /* Uncaught-error reporting (HTML 8.1.5.5): window.onerror first (true = handled), then an
     * `error` ErrorEvent on the window, and always the console like a browser. One level deep:
     * an error thrown by an error handler is only logged, never re-reported. */
    "  var inReport=false;"
    "  if(!('onerror' in __G)) __G.onerror=null; if(!('onunhandledrejection' in __G)) __G.onunhandledrejection=null;"
    "  __G.__reportError=function(ex){"
    "    try{ console.error(ex); }catch(e){}"
    "    if(inReport) return; inReport=true;"
    "    try{ var msg=(ex&&ex.message!==undefined)?String(ex.message):String(ex);"
    "      var ev=evSet(new __G.ErrorEvent('error',{message:msg,error:ex,cancelable:true}),{trusted:true});"
    "      try{ if(typeof __G.onerror==='function') __G.onerror.call(__G,msg,'',0,0,ex); }catch(e){}"
    "      if(ev&&typeof __G.dispatchEvent==='function') try{ __G.dispatchEvent(ev); }catch(e){}"
    "    }finally{ inReport=false; } };"
    /* Called by the host (js_pump_jobs) for a rejection still unhandled at the checkpoint. */
    /* A DOMException's stack carries no "Name: message" header, so the report adds it. */
    "  function rejText(r){ var st=(r&&r.stack)?String(r.stack):'';"
    "    if(!st) return String(r);"
    "    if(r.message!==undefined&&st.indexOf(String(r.message))<0) st=String(r.name||'Error')+': '+String(r.message)+'\\n'+st;"
    "    return st; }"
    "  __G.__onUnhandledRejection=function(promise,reason){"
    "    var ev=evSet(new __G.PromiseRejectionEvent('unhandledrejection',{promise:promise,reason:reason,cancelable:true}),{trusted:true});"
    "    var prevented=false;"
    "    try{ if(typeof __G.onunhandledrejection==='function'){ __G.onunhandledrejection.call(__G,ev); prevented=!!(ev&&ev.defaultPrevented); } }catch(e){}"
    "    if(ev&&typeof __G.dispatchEvent==='function') try{ __G.dispatchEvent(ev); prevented=!!ev.defaultPrevented; }catch(e){}"
    "    if(!prevented) try{ console.error('Uncaught (in promise) '+rejText(reason)); }catch(e){} };"
    "  __G.__fireDeferred=function(){"
    "    function fbLogErr(ex){ __G.__reportError(ex); }"
    /* Lifecycle order (HTML 8.4.5): readystatechange + DOMContentLoaded on the
     * document, then load on the window (its target is the document). */
    "    function lcEvent(type,cur){ return evSet(mkEvent(type,{}),{target:d,currentTarget:cur,eventPhase:2,path:[cur],trusted:true}); }"
    "    function fireType(type){ var list=loadCbs.slice();"
    "      for (var i=0;i<list.length;i++){ var c=list[i]; if(c.t!==type) continue;"
    "        var cur=c.tg==='w'?__G:d, ev=lcEvent(type,cur);"
    "        try{ if(typeof c.f==='function') c.f.call(cur,ev); else c.f.handleEvent(ev); }catch(e){fbLogErr(e);}"
    "        if(__G.__evState(ev).si) break; } }"
    "    function rsc(state){ d.readyState=state; fireType('readystatechange');"
    "      if (typeof d.onreadystatechange==='function'){ try{ d.onreadystatechange.call(d,lcEvent('readystatechange',d)); }catch(e){fbLogErr(e);} } }"
    "    rsc('interactive'); fireType('DOMContentLoaded'); rsc('complete'); fireType('load');"
    "    if (typeof __G.onload==='function'){ try{ __G.onload.call(__G,lcEvent('load',__G)); }catch(e){fbLogErr(e);} }"
    "    if (typeof d.onload==='function'){ try{ d.onload.call(d,lcEvent('load',d)); }catch(e){fbLogErr(e);} }"
    "    if(__G.__autofocus) __G.__autofocus();"
    /* The first rendering update before the first view: pending rAF callbacks run once. */
    "    for (var ri=0;ri<timers.length;ri++) if(timers[ri].raf) timers[ri].due=0;"
    "    __G.__tickTimers(0);"
    "    if (typeof __G.__connectedCallback==='function') __G.__connectedCallback();"
    "  };"
    /* Event propagation (DOM Standard 2.9, spec/js_dom.md 7d). ONE listener registry
     * for elements ('n'+handle), the document ('d') and the window ('w'):
     * LS[key][type] = [{f, c(capture), o(once), rm(removed), on(handler slot)}].
     * The path is computed before dispatch and bounded (hostile deep DOM). */
    "  var LS={}, PATH_MAX=4096;"
    "  var NOBUB={focus:1,blur:1,mouseenter:1,mouseleave:1,pointerenter:1,pointerleave:1,scroll:1,load:1};"
    /* What a user action can't be cancelled from (UI Events 5): Firefox marks these false. */
    "  var NOCANCEL={focus:1,blur:1,focusin:1,focusout:1,mouseenter:1,mouseleave:1,pointerenter:1,pointerleave:1,input:1,change:1,load:1,select:1};"
    "  var NOCOMPOSE={mouseenter:1,mouseleave:1,pointerenter:1,pointerleave:1};"
    /* 'o'+id keys are standalone event targets (a WebSocket): registered in __objs,
     * dispatched at target only -- they are not in the document tree. */
    "  var OBJS={}; __G.__objRegister=function(id,o){ OBJS[id]=o; };"
    "  function lsObj(k){ if(k==='w') return __G; if(k==='d') return d;"
    "    if(k.charAt(0)==='o') return OBJS[k.slice(1)]||null;"
    "    return __G.__wrap(Number(k.slice(1))); }"
    "  function capOf(o){ return (typeof o==='boolean')?o:!!(o&&typeof o==='object'&&o.capture); }"
    "  function isL(fn){ return typeof fn==='function'||(!!fn&&typeof fn.handleEvent==='function'); }"
    "  function lsArr(k,type,make){ var m=LS[k]; if(!m){ if(!make) return null; m=LS[k]={}; }"
    "    var a=m[type]; if(!a&&make) a=m[type]=[]; return a||null; }"
    "  __G.__evAdd=function(k,type,fn,o){ if(!isL(fn)) return; type=String(type);"
    "    var c=capOf(o), a=lsArr(k,type,true);"
    "    for(var i=0;i<a.length;i++) if(!a[i].on&&a[i].f===fn&&a[i].c===c) return;"
    "    if(!__G.__evOnAbort(o,function(){ __G.__evRemove(k,type,fn,c); })) return;"
    "    a.push({f:fn,c:c,o:!!(o&&typeof o==='object'&&o.once),rm:false,on:false}); };"
    /* Read-only view of one target's registrations (Freebug getEventListeners). */
    "  __G.__evList=function(k){ var m=LS[k], out={}; if(!m) return out;"
    "    Object.keys(m).forEach(function(t){ var a=m[t]; if(!a.length) return;"
    "      out[t]=a.map(function(r){ return {listener:r.f,useCapture:r.c,once:r.o,passive:false,type:t}; }); });"
    "    return out; };"
    "  function drop(a,i){ a[i].rm=true; a.splice(i,1); }"
    "  __G.__evRemove=function(k,type,fn,o){ var a=lsArr(k,String(type),false); if(!a) return;"
    "    var c=capOf(o);"
    "    for(var i=0;i<a.length;i++) if(!a[i].on&&a[i].f===fn&&a[i].c===c){ drop(a,i); return; } };"
    /* on<type> handler property: one slot, kept at the position of its first set. */
    "  __G.__evHandlerProps=function(obj,k,types){ types.forEach(function(t){"
    "    Object.defineProperty(obj,'on'+t,{configurable:true,"
    "      get:function(){ var a=lsArr(k,t,false); if(a) for(var i=0;i<a.length;i++) if(a[i].on) return a[i].f; return null; },"
    "      set:function(fn){ var a=lsArr(k,t,true);"
    "        for(var i=0;i<a.length;i++) if(a[i].on){ if(typeof fn==='function') a[i].f=fn; else drop(a,i); return; }"
    "        if(typeof fn==='function') a.push({f:fn,c:false,o:false,rm:false,on:true}); }}); }); };"
    "  __G.__evHandlerProps(__G,'w',['popstate','hashchange','message']);"
    /* The element on<type> slots live on the SHARED member object (one accessor pair per type for
     * every wrapper), keyed by the receiver's own handle. */
    "  __G.__evHandlerPropsP=function(obj,types){ types.forEach(function(t){"
    "    Object.defineProperty(obj,'on'+t,{configurable:true,"
    "      get:function(){ var a=lsArr('n'+this._h,t,false); if(a) for(var i=0;i<a.length;i++) if(a[i].on) return a[i].f; return null; },"
    "      set:function(fn){ var a=lsArr('n'+this._h,t,true);"
    "        for(var i=0;i<a.length;i++) if(a[i].on){ if(typeof fn==='function') a[i].f=fn; else drop(a,i); return; }"
    "        if(typeof fn==='function') a.push({f:fn,c:false,o:false,rm:false,on:true}); }}); }); };"
    /* GlobalEventHandlers (HTML 8.1.8.2): the same on<type> slots on every element, the document and
     * the window, as in Firefox (React tests `'oninput' in document`). Desktop Firefox has no touch
     * handlers. load/error/readystatechange of the document and window keep their own path. */
    /* GlobalEventHandlers as Firefox 153 exposes them (measured: element, document and window
     * sets; no onfocusin/onfocusout, but the webkit-prefixed animation/transition aliases). */
    "  var GEH='abort animationcancel animationend animationiteration animationstart auxclick beforeinput beforematch beforetoggle blur cancel canplay canplaythrough change click close command contentvisibilityautostatechange contextlost contextmenu contextrestored copy cuechange cut dblclick drag dragend dragenter dragexit dragleave dragover dragstart drop durationchange emptied ended focus formdata gotpointercapture input invalid keydown keypress keyup loadeddata loadedmetadata loadstart lostpointercapture mousedown mouseenter mouseleave mousemove mouseout mouseover mouseup mozfullscreenchange mozfullscreenerror paste pause play playing pointercancel pointerdown pointerenter pointerleave pointermove pointerout pointerover pointerrawupdate pointerup progress ratechange reset resize scroll scrollend securitypolicyviolation seeked seeking select selectionchange selectstart slotchange stalled submit suspend timeupdate toggle transitioncancel transitionend transitionrun transitionstart volumechange waiting webkitanimationend webkitanimationiteration webkitanimationstart webkittransitionend wheel'.split(' ');"
    "  __G.__evHandlerPropsP(EB,GEH.concat(['load','error','fullscreenchange','fullscreenerror']));"
    "  __G.__evHandlerProps(d,'d',GEH.concat(['load','error','fullscreenchange','fullscreenerror','pointerlockchange','pointerlockerror','visibilitychange'])"
    "    .filter(function(t){ return !('on'+t in d); }));"
    "  __G.__evHandlerProps(__G,'w',GEH.concat(['afterprint','beforeprint','beforeunload','devicemotion','deviceorientation',"
    "    'deviceorientationabsolute','gamepadconnected','gamepaddisconnected','hashchange','languagechange','message','messageerror',"
    "    'offline','online','pagehide','pageshow','popstate','rejectionhandled','storage','unhandledrejection','unload'])"
    "    .filter(function(t){ return !('on'+t in __G); }));"
    "  __G.__elBase=EB;"
    "  function invoke(k,ev,phase){ var a=lsArr(k,ev.type,false); if(!a||!a.length) return;"
    "    var snap=a.slice(), cur=lsObj(k), s=__G.__evState(ev), was=__G.__evCur(ev); s.currentTarget=cur; s.eventPhase=phase;"
    "    for(var i=0;i<snap.length;i++){ var l=snap[i]; if(l.rm) continue;"
    "      if((phase===1&&!l.c)||(phase===3&&l.c)) continue;"
    "      if(l.o){ var j=a.indexOf(l); if(j>=0) drop(a,j); }"
    "      try{ if(typeof l.f==='function') l.f.call(cur,ev); else l.f.handleEvent(ev); }"
    "      catch(ex){ if(__G.__reportError) __G.__reportError(ex); else try{ console.error(ex); }catch(e2){} }"
    "      if(s.si) break; } __G.__evCur(was); }"
    "  function evPath(k){ var p=[k];"
    "    if(k.charAt(0)==='o') return p;"
    "    if(k.charAt(0)==='n'){ var t=Number(k.slice(1)), n=__dom.parent(t);"
    "      while(n!==null&&p.length<PATH_MAX){ p.push('n'+n); t=n; n=__dom.parent(n); }"
    /* A detached tree ends at its own root (DOM 2.9): no document, no window. */
    "      if(n===null&&String(__dom.tagName(t)).toLowerCase()!=='html') return p;"
    "      p.push('d'); }"
    "    if(k!=='w') p.push('w'); return p; }"
    "  __G.__evDispatch=function(k,ev){"
    "    var s=__G.__evState(ev); if(!s) throw new TypeError('EventTarget.dispatchEvent: Argument 1 does not implement interface Event.');"
    "    if(s.on||!s.ready) throw new __G.DOMException('An attempt was made to use an object that is not, or is no longer, usable','InvalidStateError');"
    "    var path=evPath(k), i;"
    "    s.on=true; s.target=lsObj(k); s.path=path.map(lsObj);"
    "    for(i=path.length-1;i>0&&!s.sp;i--) invoke(path[i],ev,1);"
    "    if(!s.sp) invoke(path[0],ev,2);"
    "    if(ev.bubbles) for(i=1;i<path.length&&!s.sp;i++) invoke(path[i],ev,3);"
    "    s.eventPhase=0; s.currentTarget=null; s.on=s.sp=s.si=false; s.path=[];"
    "    return !ev.defaultPrevented; };"
    /* Engine-generated (trusted) event on node n: props carry the input data from
     * the C side (key/keyCode/value/clientX...). Returns 0 if a listener called
     * preventDefault(), 1 otherwise. */
    /* The user agent sets a control's value itself (HTML 4.10.5.4): through the interface's own
     * setter, never through an accessor a script defined on the instance (React's value tracker
     * would see the new text as already known and skip onChange). */
    "  __G.__hostSetValue=function(el,v){"
    "    for(var p=Object.getPrototypeOf(el);p;p=Object.getPrototypeOf(p)){"
    "      var d=Object.getOwnPropertyDescriptor(p,'value');"
    "      if(d){ if(d.set){ try{ d.set.call(el,v); }catch(e){} return; } break; } }"
    "    try{ el.value=v; }catch(e){} };"
    "  __G.__dispatchEvent=function(n,type,props){"
    "    if(!type) return 1; type=String(type);"
    "    var init={bubbles:!NOBUB[type],cancelable:!NOCANCEL[type]};"
    "    var ev=evSet(__G.__hostEvent(type,init),props||{});"
    "    if(NOCOMPOSE[type]) evSet(ev,{composed:false});"
    /* The user's text IS the control's value when its input/change listeners run. */
    "    if(props&&typeof props.value==='string'&&(type==='input'||type==='change')){"
    "      var tg=lsObj('n'+n); if(tg&&('value' in tg)) __G.__hostSetValue(tg,props.value); }"
    "    evSet(ev,{trusted:true});"
    /* A user's click on a checkbox/radio changes it BEFORE the listeners run and is undone when one
     * cancels (HTML 4.10.5.4 legacy pre-activation); then input and change fire. */
    "    var cb=(type==='click')?lsObj('n'+n):null, ty=(cb&&String(cb.tagName).toUpperCase()==='INPUT')?String(cb.getAttribute('type')||'').toLowerCase():'';"
    "    if((ty==='checkbox'||ty==='radio')&&!cb.hasAttribute('disabled')){ var was=cb.checked, grp=[];"
    "      if(ty==='radio'&&!was){ var nm=cb.getAttribute('name'), rt=cb.closest&&cb.closest('form')||__G.document;"
    "        if(nm) Array.prototype.forEach.call(rt.querySelectorAll('input'),function(o){"
    "          if(o!==cb&&o.checked&&String(o.getAttribute('type')).toLowerCase()==='radio'&&o.getAttribute('name')===nm){ grp.push(o); o.checked=false; } }); }"
    "      cb.checked=(ty==='radio')?true:!was;"
    "      if(!__G.__evDispatch('n'+n,ev)){ cb.checked=was; grp.forEach(function(o){ o.checked=true; }); return 0; }"
    "      if(cb.checked!==was) ['input','change'].forEach(function(t){ __G.__evDispatch('n'+n,evSet(mkEvent(t,{bubbles:true,cancelable:false}),{trusted:true})); });"
    "      return 1; }"
    "    if(!__G.__evDispatch('n'+n,ev)) return 0;"
    "    if(type==='click'&&__G.__labelActivate) __G.__labelActivate(lsObj('n'+n),true);"
    "    return 1;"
    "  };"
    "})();";

/* Modern ambient surface (Hito JS-web-moderna): benign, identity-safe globals a
 * real site's scripts touch during startup, so they run without a ReferenceError
 * or "cannot read property of undefined" instead of aborting. Every value is
 * inert: DOM interface constructors are empty (instanceof yields false, harmless);
 * IntersectionObserver/ResizeObserver fire synthetically once per observe() with
 * constant geometry (zero real leak); MutationObserver fires once with [] (v1);
 * PerformanceObserver stays never-fire; matchMedia evaluates the normalized
 * identity; getComputedStyle returns the element's inline style (v1, no sheet);
 * the viewport reads a fixed normalized size (matches the 1920 width
 * anti_fp uses for @media, not the real window); window.open returns null and
 * postMessage is a no-op (no popups, single realm). performance/navigator/screen
 * are owned by js_env (anti_fp) and are NOT redefined here. Runs after the
 * document shim (uses __wrap/__wrapList/__mkEvent), each define guarded so it
 * never clobbers an existing global. */
static const char JD_MODERN_SHIM[] =
    "(function(){"
    "  var g=__G;"
    "  function stubCtor(){ function F(){} return F; }"
    "  ['Node','Element','HTMLElement','HTMLDivElement','HTMLSpanElement','HTMLAnchorElement',"
    "   'HTMLImageElement','HTMLInputElement','HTMLButtonElement','HTMLScriptElement','HTMLStyleElement',"
    "   'HTMLFormElement','HTMLSelectElement','HTMLOptionElement','HTMLTextAreaElement','HTMLTableElement',"
    "   'HTMLTableRowElement','HTMLTableCellElement','HTMLParagraphElement','HTMLHeadingElement',"
    "   'HTMLTableSectionElement','HTMLTableColElement','HTMLUListElement','HTMLOListElement','HTMLLIElement',"
    "   'HTMLBRElement','HTMLHRElement','HTMLPreElement','HTMLQuoteElement','HTMLCanvasElement',"
    "   'HTMLAudioElement','HTMLVideoElement','HTMLSourceElement','HTMLIFrameElement','HTMLLabelElement',"
    "   'HTMLFieldSetElement','HTMLLegendElement','HTMLDataListElement','HTMLMeterElement','HTMLProgressElement',"
    "   'HTMLOutputElement','HTMLDetailsElement','HTMLDialogElement','HTMLSlotElement','HTMLTemplateElement',"
    "   'HTMLHeadElement','HTMLBodyElement','HTMLTitleElement','HTMLMetaElement','HTMLLinkElement',"
    "   'HTMLObjectElement','HTMLEmbedElement','HTMLParamElement','HTMLBaseElement','HTMLPictureElement',"
    "   'HTMLTimeElement','HTMLDataElement','HTMLMapElement','HTMLAreaElement','HTMLModElement','HTMLMediaElement',"
    "   'HTMLDListElement','HTMLFrameSetElement','HTMLFrameElement','HTMLDirectoryElement','HTMLFontElement',"
     "   'XMLDocument','HTMLDocument','Document','DocumentFragment','ShadowRoot','CharacterData','Text','Comment','Attr',"
     "   'DOMTokenList','NodeList','HTMLCollection','CSSStyleDeclaration','EventTarget',"
     "   'SVGElement','SVGGraphicsElement','SVGSVGElement','SVGPathElement','SVGUseElement','SVGGElement',"
     "   'SVGCircleElement','SVGRectElement','SVGTextElement','SVGImageElement',"
     "   'DocumentType','CDATASection','ProcessingInstruction','Window','NamedNodeMap','Range','StaticRange',"
     "   'Selection','TreeWalker','NodeIterator','Location','History','Navigator','Screen','Storage',"
     "   'StyleSheet','CSSStyleSheet','CSSRule','MediaQueryList','DOMRect','DOMRectReadOnly','CSSStyleProperties'].forEach("
    "    function(n){ if(typeof g[n]==='undefined') g[n]=stubCtor(); });"
    "  try{ Object.setPrototypeOf(g.CSSStyleProperties.prototype, g.CSSStyleDeclaration.prototype); }catch(e){}"
    /* NodeList.prototype (DOM 4.2.10.1): what __nodeList instances answer through. */
    "  (function(P){ if(!P||typeof P!=='object'||typeof g.__nodeListLen!=='function') return; var L=g.__nodeListLen, AP=Array.prototype;"
    "    function n(o){ var x=L(o); if(x===undefined) throw new TypeError(\"'NodeList' method called on an object that does not implement interface NodeList.\"); return x; }"
    "    var m={ item:function item(i){ n(this); var v=this[i>>>0]; return v===undefined?null:v; },"
    "      forEach:function forEach(cb,t){ var k=n(this); for(var i=0;i<k;i++) cb.call(t,this[i],i,this); },"
    "      keys:function keys(){ n(this); return AP.keys.call(this); }, values:function values(){ n(this); return AP.values.call(this); },"
    "      entries:function entries(){ n(this); return AP.entries.call(this); } };"
    "    Object.keys(m).forEach(function(k){ Object.defineProperty(P,k,{value:m[k],writable:true,enumerable:true,configurable:true}); });"
    "    Object.defineProperty(P,'length',{get:Object.getOwnPropertyDescriptor({ get length(){ return n(this); } },'length').get,enumerable:true,configurable:true});"
    "    Object.defineProperty(P,Symbol.iterator,{value:m.values,writable:true,configurable:true});"
    "  })(g.NodeList&&g.NodeList.prototype);"
    /* Interface prototype chains (DOM Standard): HTML*Element -> HTMLElement ->
     * Element -> Node -> EventTarget, Document -> Node, so instanceof answers like a
     * browser. Only stub constructors (no native ones) are re-chained. */
    "  function chainTo(c,p){ if(typeof g[c]==='function'&&typeof g[p]==='function'&&g[c]!==g[p])"
    "    try{ Object.setPrototypeOf(g[c].prototype, g[p].prototype); }catch(e){} }"
    "  chainTo('Node','EventTarget'); chainTo('Element','Node'); chainTo('HTMLElement','Element');"
    "  chainTo('SVGGraphicsElement','SVGElement'); chainTo('SVGSVGElement','SVGGraphicsElement');"
    "  chainTo('SVGElement','Element'); chainTo('Document','Node'); chainTo('HTMLDocument','Document');"
    "  chainTo('XMLDocument','Document'); chainTo('DocumentFragment','Node'); chainTo('ShadowRoot','DocumentFragment');"
    "  chainTo('CharacterData','Node'); chainTo('Text','CharacterData'); chainTo('Comment','CharacterData');"
    "  chainTo('CDATASection','Text'); chainTo('ProcessingInstruction','CharacterData');"
    "  chainTo('DocumentType','Node'); chainTo('Window','EventTarget'); chainTo('DOMRect','DOMRectReadOnly');"
    /* the global object IS a Window (window instanceof Window) */
    "  if(typeof g.Window==='function') try{ Object.setPrototypeOf(g, g.Window.prototype); }catch(e){}"
    /* DOMException carries name/message (pages throw and inspect it) */
    "  if(typeof g.DOMException==='undefined'){ g.DOMException=function(m,n){ this.message=String(m===undefined?'':m);"
    "      this.name=(n===undefined)?'Error':String(n); };"
    "    g.DOMException.prototype=Object.create(Error.prototype); g.DOMException.prototype.constructor=g.DOMException; }"
    "  Object.getOwnPropertyNames(g).forEach(function(n){"
    "    if(/^HTML.+Element$/.test(n)&&n!=='HTMLElement') chainTo(n,'HTMLElement');"
    "    else if(/^SVG.+Element$/.test(n)&&n!=='SVGElement'&&n!=='SVGGraphicsElement') chainTo(n,'SVGGraphicsElement'); });"
    "  if(typeof g.HTMLElement==='function') g.__elProto=g.HTMLElement.prototype;"
    /* The wrapper's real members live on HTMLElement.prototype (shared by every element and by
     * every custom-element class that extends it): wrapping a node is one small object, not a
     * hundred closures. Interface stubs defined later delegate to these. */
    "  if(typeof g.HTMLElement==='function'&&g.__elBase) Object.defineProperties(g.HTMLElement.prototype,"
    "    Object.getOwnPropertyDescriptors(g.__elBase));"
    /* Control members live on the controls' interfaces (HTML 4.10): 'value' in a <div> is false in
     * every browser, so a shared accessor would be a fingerprint. LI/meter/progress values are numbers. */
    "  if(typeof g.HTMLElement==='function'){ var HEP=g.HTMLElement.prototype;"
    "    function dsc(k){ return Object.getOwnPropertyDescriptor(HEP,k); }"
    "    var VD=dsc('value'), DD=dsc('defaultValue'), CD=dsc('checked'), SD=dsc('selected');"
    "    function put(n,k,d){ var c=g['HTML'+n+'Element']; if(typeof c==='function'&&c!==g.HTMLElement&&d"
    "      &&!Object.prototype.hasOwnProperty.call(c.prototype,k)) Object.defineProperty(c.prototype,k,d); }"
    "    ['Input','TextArea','Select','Button','Option','Output','Data','Param'].forEach(function(n){ put(n,'value',VD); });"
    "    ['Input','TextArea','Output'].forEach(function(n){ put(n,'defaultValue',DD); });"
    "    put('Input','checked',CD); put('Option','selected',SD);"
    "    function num(n,int){ put(n,'value',{configurable:true,enumerable:true,"
    "      get:function(){ var v=Number(this.getAttribute('value')); return isFinite(v)?(int?(v|0):v):0; },"
    "      set:function(v){ this.setAttribute('value',String(int?(Number(v)|0):Number(v))); }}); }"
    "    num('LI',1); num('Meter',0); num('Progress',0);"
    "    ['value','defaultValue','checked','selected'].forEach(function(k){ delete HEP[k]; }); }"
    /* Each element wrapper gets the prototype of its tag's interface (div -> HTMLDivElement),
     * still chained to HTMLElement, so instanceof answers like a browser and form controls can
     * carry their own methods (js_dom_ext). */
    "  var TAGP={a:'Anchor',img:'Image',input:'Input',button:'Button',form:'Form',select:'Select',option:'Option',"
    "    textarea:'TextArea',table:'Table',tr:'TableRow',td:'TableCell',th:'TableCell',p:'Paragraph',div:'Div',span:'Span',"
    "    h1:'Heading',h2:'Heading',h3:'Heading',h4:'Heading',h5:'Heading',h6:'Heading',ul:'UList',ol:'OList',li:'LI',br:'BR',"
    "    hr:'HR',pre:'Pre',canvas:'Canvas',video:'Video',audio:'Audio',source:'Source',iframe:'IFrame',label:'Label',"
    "    fieldset:'FieldSet',legend:'Legend',details:'Details',dialog:'Dialog',slot:'Slot',template:'Template',head:'Head',"
    "    body:'Body',title:'Title',meta:'Meta',link:'Link',script:'Script',style:'Style',object:'Object',embed:'Embed',"
    "    param:'Param',base:'Base',picture:'Picture',map:'Map',area:'Area',progress:'Progress',meter:'Meter',output:'Output',"
    "    datalist:'DataList',data:'Data',dl:'DList',time:'Time',blockquote:'Quote',q:'Quote',ins:'Mod',del:'Mod'};"
    "  g.__elProtoFor=function(t){ var c=TAGP[String(t||'').toLowerCase()]; c=c&&g['HTML'+c+'Element'];"
    "    return (typeof c==='function')?c.prototype:null; };"
    "  if(typeof g.HTMLDocument==='function'&&g.document)"
    "    try{ Object.setPrototypeOf(g.document, g.HTMLDocument.prototype); }catch(e){}"
    "  if(g.Node){ g.Node.ELEMENT_NODE=1; g.Node.TEXT_NODE=3; g.Node.COMMENT_NODE=8;"
    "    g.Node.DOCUMENT_NODE=9; g.Node.DOCUMENT_FRAGMENT_NODE=11; }"
    /* new Audio(src): a real wrapped <audio> element, so it carries the full
     * HTMLMediaElement facade (play/pause/canPlayType). No network: creating
     * it never fetches; playback only happens via the trusted-side pipeline. */
    "  if(typeof g.Audio==='undefined') g.Audio=function(src){"
    "    var a=(g.document&&g.document.createElement)?g.document.createElement('audio'):{};"
    "    if(src!==undefined&&a&&a.setAttribute) a.setAttribute('src',String(src));"
    "    return a; };"
    /* matchMedia evaluates for real against the SAME viewport innerWidth reports: the laid-out one on
     * a trusted page, the normalized 1920x1080 identity everywhere else. Identity signals are ALWAYS
     * normalized: light color scheme, no-preference motion, hover-capable fine pointer. Unknown
     * features and junk are false, never a throw. `matches` is live and `change` fires when a new
     * layout flips it (a normalized viewport never does). Bounded: 1024 lists with listeners. */
    "  var VW=0, VH=0, MQ=[]; g.__setVW=function(n,h){ VW=n; VH=h; };"
    "  function vpt(i,d){ var v=__dom.viewport(); return v?v[i]:((i===2&&VW)||(i===3&&VH)||d); }"
    "  if(typeof g.matchMedia==='undefined') g.matchMedia=function(q){"
    "    q=String(q||'');"
    "    function ask(){ var WW=vpt(2,1920), HH=vpt(3,1080);"
    "    function mlen(v){ var n=parseFloat(v); if(!isFinite(n)) return NaN;"
    "      return v.indexOf('em')>=0 ? n*16 : n; }"
    "    function term(t){ t=t.trim();"
    "      if(t===''||t==='all'||t==='screen') return true;"
    "      if(t==='print'||t==='speech') return false;"
    "      if(t.charAt(0)!=='('||t.charAt(t.length-1)!==')') return false;"
    "      var b=t.slice(1,-1), ci=b.indexOf(':'), k, v;"
    "      if(ci<0){ k=b.trim(); v=''; } else { k=b.slice(0,ci).trim(); v=b.slice(ci+1).trim(); }"
    "      if(k==='min-width')  return WW>=mlen(v);"
    "      if(k==='max-width')  return WW<=mlen(v);"
    "      if(k==='width')      return mlen(v)===WW;"
    "      if(k==='min-height') return HH>=mlen(v);"
    "      if(k==='max-height') return HH<=mlen(v);"
    "      if(k==='height')     return mlen(v)===HH;"
    "      if(k==='orientation') return v===(WW>=HH?'landscape':'portrait');"
    "      if(k==='prefers-color-scheme') return v==='light';"
    "      if(k==='prefers-reduced-motion'||k==='prefers-contrast') return v==='no-preference';"
    "      if(k==='hover'||k==='any-hover') return v==='hover';"
    "      if(k==='pointer'||k==='any-pointer') return v==='fine';"
    "      return false; }"
    "    function clause(c){ var parts=c.split(' and ');"
    "      for(var i=0;i<parts.length;i++){ var p=parts[i].trim(), neg=false;"
    "        if(p.indexOf('not ')===0){ neg=true; p=p.slice(4).trim(); }"
    "        var r=term(p); if(neg) r=!r; if(!r) return false; }"
    "      return true; }"
    "    var m=false, cs=q.toLowerCase().replace(/\\s+/g,' ').split(',');"
    "    for(var i=0;i<cs.length;i++){ if(clause(cs[i])){ m=true; break; } } return m; }"
    "    var L=[], oc=null, last=ask(), o={ media:q, get matches(){ return ask(); },"
    "      get onchange(){ return oc; }, set onchange(f){ oc=(typeof f==='function')?f:null; reg(); },"
    "      addListener:function(f){ this.addEventListener('change',f); }, removeListener:function(f){ this.removeEventListener('change',f); },"
    "      addEventListener:function(t,f){ if(t==='change'&&f&&L.indexOf(f)<0){ L.push(f); reg(); } },"
    "      removeEventListener:function(t,f){ var i=L.indexOf(f); if(i>=0) L.splice(i,1); },"
    "      dispatchEvent:function(e){ [oc].concat(L).forEach(function(f){ try{ if(typeof f==='function') f.call(o,e);"
    "        else if(f&&f.handleEvent) f.handleEvent(e); }catch(x){ console.error(x); } }); return true; } };"
    "    function tick(){ var n=ask(); if(n===last) return; last=n; var i={media:q,matches:n}, e;"
    "      e=g.__evSet(new g.MediaQueryListEvent('change',i),{target:o,currentTarget:o,trusted:true}); o.dispatchEvent(e); }"
    "    function reg(){ if(MQ.indexOf(tick)<0&&MQ.length<1024) MQ.push(tick); }"
    "    return o; }; g.__mqTick=function(){ MQ.slice().forEach(function(f){ f(); }); };"
  "  /* --- Canvas 2D minimal (v1: fillRect, clearRect, fillStyle, toDataURL) --- */"
  "  function pngEnc(rgba,w,h){"
  "    var g_crc=[];for(var n=0;n<256;n++){var c=n;for(var k=0;k<8;k++)c=(c&1?0xEDB88320^c>>>1:c>>>1);g_crc[n]=c;}"
  "    function crc32(d){var c=0xFFFFFFFF;for(var i=0;i<d.length;i++)c=g_crc[(c^d[i])&0xFF]>>>8^c;return(c^0xFFFFFFFF)>>>0;}"
  "    function u32(v){return[(v>>>24)&0xFF,(v>>>16)&0xFF,(v>>>8)&0xFF,v&0xFF];}"
  "    function chk(t,d){var h=t.charCodeAt(0)|t.charCodeAt(1)<<8|t.charCodeAt(2)<<16|t.charCodeAt(3)<<24;"
  "      var hdr=u32(h);var body=[].concat(Array.from(d).map(function(x){return x}));"
  "      var c=crc32(u32(d.length).concat(hdr).concat(body));"
  "      return u32(d.length).concat(hdr).concat(body).concat(u32(c));}"
  "    var sig=[137,80,78,71,13,10,26,10];"
  "    var ihdr=chk('IHDR',u32(w).concat(u32(h)).concat([8,6,0,0,0]));"
  "    var raw=[];var row=w*4;raw=raw.concat([0x78,0x01]);"
  "    for(var y=0;y<h;y++){"
  "      var off=y*row;var blk=row+1;"
  "      raw.push(y==h-1?1|0x02:0x02);"
  "      raw.push(blk&0xFF);raw.push((blk>>>8)&0xFF);"
  "      raw.push((~blk)&0xFF);raw.push(((~blk)>>>8)&0xFF);"
  "      raw.push(0);"
  "      for(var x=0;x<row;x++)raw.push(rgba[off+x]);"
  "    }"
  "    var a1=1,a2=0;for(var i=0;i<raw.length-2;i++){var b=raw[i+2]&0xFF;a1=(a1+b)%65521;a2=(a2+a1)%65521;}"
  "    raw=raw.concat(u32((a2<<16)|a1));"
  "    var idat=chk('IDAT',raw);"
  "    var iend=chk('IEND',[]);"
  "    var png=sig.concat(ihdr).concat(idat).concat(iend);"
  "    var b='ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/';"
  "    var r='';for(var i=0;i<png.length;i+=3){"
  "      r+=b.charAt(png[i]>>>2);r+=b.charAt(((png[i]&3)<<4)|(png[i+1]>>>4));"
  "      r+=i+1<png.length?b.charAt(((png[i+1]&15)<<2)|(png[i+2]>>>6)):'=';"
  "      r+=i+2<png.length?b.charAt(png[i+2]&63):'=';"
  "    }"
  "    return 'data:image/png;base64,'+r;"
  "  }"
  "  g.__png_encode=pngEnc;"
  "  function CanvasCtx(w,h){"
  "    var buf=new Uint8Array(w*h*4);var fs='#000';"
  "    this.width=w;this.height=h;this._buf=buf;this._w=w;this._h=h;"
  "    Object.defineProperty(this,'fillStyle',{get:function(){return fs;},set:function(v){fs=String(v);},configurable:true});"
  "    this.fillRect=function(x,y,w,h){"
  "      var r=parseInt(fs.slice(1,3),16),g=parseInt(fs.slice(3,5),16),b=parseInt(fs.slice(5,7),16),a=255;"
  "      if(fs.length===9)a=parseInt(fs.slice(7,9),16);if(isNaN(r)){r=g=b=0;}"
  "      for(var py=y;py<y+h&&py<this._h;py++){for(var px=x;px<x+w&&px<this._w;px++){"
  "        var i=(py*this._w+px)*4;buf[i]=r;buf[i+1]=g;buf[i+2]=b;buf[i+3]=a;}}"
  "    ;};"
  "    this.clearRect=function(x,y,w,h){"
  "      for(var py=y;py<y+h&&py<this._h;py++){for(var px=x;px<x+w&&px<this._w;px++){"
  "        var i=(py*this._w+px)*4;buf[i]=buf[i+1]=buf[i+2]=buf[i+3]=0;}}"
  "    ;};"
  "    this.toDataURL=function(type){"
  "      var rb=typeof g.__fpCanvas!=='undefined'&&g.__fpCanvas.readback?g.__fpCanvas.readback:function(x){return x;};"
  "      return __png_encode(rb(buf),this._w,this._h);"
  "    ;};"
  "  }"
  "  g.__CanvasCtx=CanvasCtx;"
  /* The rest of the 2D API as inert operations: pages call them while feature-testing
   * and drawing; pixels only change through fillRect/clearRect. measureText answers a
   * deterministic width from the string length (no font-metric leak, anti-fp). */
  "  g.__canvasFill=function(c){ function nop(){}"
  "    ['beginPath','closePath','moveTo','lineTo','arc','arcTo','rect','fill','stroke','save','restore',"
  "     'translate','rotate','scale','setTransform','transform','resetTransform','drawImage','fillText',"
  "     'strokeText','clip','quadraticCurveTo','bezierCurveTo','ellipse','setLineDash','putImageData',"
  "     'strokeRect','drawFocusIfNeeded','scrollPathIntoView','roundRect','reset']"
  "    .forEach(function(n){ if(typeof c[n]!=='function') c[n]=nop; });"
  "    if(typeof c.measureText!=='function') c.measureText=function(t){ var w=String(t).length*8;"
  "      return {width:w,actualBoundingBoxLeft:0,actualBoundingBoxRight:w,actualBoundingBoxAscent:10,"
  "        actualBoundingBoxDescent:2,fontBoundingBoxAscent:12,fontBoundingBoxDescent:3}; };"
  "    function grad(){ return {addColorStop:nop}; }"
  "    if(typeof c.createLinearGradient!=='function') c.createLinearGradient=grad;"
  "    if(typeof c.createRadialGradient!=='function') c.createRadialGradient=grad;"
  "    if(typeof c.createConicGradient!=='function') c.createConicGradient=grad;"
  "    if(typeof c.createPattern!=='function') c.createPattern=function(){ return {setTransform:nop}; };"
  "    if(typeof c.getLineDash!=='function') c.getLineDash=function(){ return []; };"
  "    if(typeof c.isPointInPath!=='function') c.isPointInPath=function(){ return false; };"
  "    if(typeof c.isPointInStroke!=='function') c.isPointInStroke=function(){ return false; };"
  "    if(typeof c.getTransform!=='function') c.getTransform=function(){ return {a:1,b:0,c:0,d:1,e:0,f:0}; };"
  "    if(typeof c.createImageData!=='function') c.createImageData=function(w,h){"
  "      w=Math.max(0,Math.min(w|0,1024)); h=Math.max(0,Math.min(h|0,1024));"
  "      return {width:w,height:h,data:new Uint8ClampedArray(w*h*4)}; };"
  "    if(typeof c.getImageData!=='function') c.getImageData=function(x,y,w,h){ return c.createImageData(w,h); };"
  "    ['lineWidth','globalAlpha','font','textAlign','textBaseline','strokeStyle','lineCap','lineJoin',"
  "     'shadowBlur','shadowColor','globalCompositeOperation','imageSmoothingEnabled','filter']"
  "    .forEach(function(n){ if(!(n in c)) c[n]=(n==='globalAlpha'?1:n==='lineWidth'?1:''); });"
  "    return c; };"
  "  if(typeof g.HTMLCanvasElement!=='undefined'){"
  "    g.HTMLCanvasElement=function(w,h){this.width=w||300;this.height=h||150;"
  "      this.getContext=function(t){"
  "        if(t==='2d'||t==='2d')return new CanvasCtx(this.width,this.height);return null;};"
  "      this.toDataURL=function(t){var c=new CanvasCtx(this.width,this.height);return c.toDataURL(t);};"
  "    };"
  "    if(typeof g.HTMLElement==='function'){ g.HTMLCanvasElement.prototype=Object.create(g.HTMLElement.prototype,"
  "      {constructor:{value:g.HTMLCanvasElement,writable:true,configurable:true}}); }"
  "  }"
     "  function observer(){ function O(cb){ this._cb=cb; } O.prototype.observe=function(){};"
     "    O.prototype.unobserve=function(){}; O.prototype.disconnect=function(){};"
     "    O.prototype.takeRecords=function(){return [];}; return O; }"
     "  ['MutationObserver','IntersectionObserver','ResizeObserver','PerformanceObserver'].forEach("
    "    function(n){ if(typeof g[n]==='undefined') g[n]=observer(); });"
    "  if(g.PerformanceObserver&&!Array.isArray(g.PerformanceObserver.supportedEntryTypes))"
    "    g.PerformanceObserver.supportedEntryTypes=[];"
    /* IntersectionObserver fires synthetically (2026-07-19): one deferred
     * delivery per observe() with isIntersecting:true and constant synthetic
     * geometry (zero real layout/scroll/timing leaks). Scroll-reveal libraries
     * that keep content at opacity:0 until the observer fires now reveal it.
     * The other observers above stay never-fire (no observation, no leak). */
    "  (function(){ function IO(cb){ this._cb=cb; this._live=true; }"
    "    IO.prototype.observe=function(el){ var self=this; if(el===null||el===undefined) return;"
    "      __G.__later(function(){ if(!self._live) return;"
    "        var r={x:0,y:0,top:0,left:0,right:0,bottom:0,width:0,height:0};"
    "        try{ self._cb([g.__idlNew('IntersectionObserverEntry',{isIntersecting:true,intersectionRatio:1,target:el,time:0,"
    "          boundingClientRect:r,intersectionRect:r,"
    "          rootBounds:{x:0,y:0,top:0,left:0,width:1920,height:1080,right:1920,bottom:1080}})],self);"
    "        }catch(e){} },0); };"
    "    IO.prototype.unobserve=function(){};"
    "    IO.prototype.disconnect=function(){ this._live=false; };"
    "    IO.prototype.takeRecords=function(){ return []; };"
    "    g.IntersectionObserver=IO; })();"
    "  (function(){ function RO(cb){ this._cb=cb; this._live=true; }"
    "    RO.prototype.observe=function(el){ var self=this; if(el===null||el===undefined) return;"
    "      __G.__later(function(){ if(!self._live) return;"
    "        var r={x:0,y:0,top:0,left:0,right:0,bottom:0,width:0,height:0};"
    "        var z=function(){ return [g.__idlNew('ResizeObserverSize',{inlineSize:0,blockSize:0})]; };"
    "        try{ self._cb([g.__idlNew('ResizeObserverEntry',{target:el,contentRect:r,"
    "          borderBoxSize:z(),contentBoxSize:z(),devicePixelContentBoxSize:z()})],self); }catch(e){} },0); };"
    "    RO.prototype.unobserve=function(){};"
    "    RO.prototype.disconnect=function(){ this._live=false; };"
    "    RO.prototype.takeRecords=function(){ return []; };"
    "    g.ResizeObserver=RO; })();"
    "  (function(){ function MO(cb){ this._cb=cb; this._live=true; }"
    "    MO.prototype.observe=function(){ var self=this;"
    "      __G.__later(function(){ if(!self._live) return;"
    "        try{ self._cb([],self); }catch(e){} },0); };"
    "    MO.prototype.disconnect=function(){ this._live=false; };"
    "    MO.prototype.unobserve=function(){};"
    "    MO.prototype.takeRecords=function(){ return []; };"
    "    g.MutationObserver=MO; })();"
    "  function ro(name,val){ if(typeof g[name]==='undefined'){ try{ Object.defineProperty(g,name,"
    "    {get:function(){return val;},configurable:true}); }catch(e){ try{ g[name]=val; }catch(e2){} } } }"
    /* Viewport/scroll: real only with installed geometry (trusted host), else the
     * normalized identity. outer* and devicePixelRatio stay normalized always. */
    "  function vro(name,i,val){ if(typeof g[name]==='undefined'){ try{ Object.defineProperty(g,name,"
    "    {get:function(){ return vpt(i,val); },configurable:true}); }"
    "    catch(e){ try{ g[name]=val; }catch(e2){} } } }"
    "  vro('innerWidth',2,1920); vro('innerHeight',3,1080);"
    /* The window is never wider or taller than its viewport says: outer* follows inner* (as Firefox's
     * resistFingerprinting answers); a 1012-px viewport inside a 1920-px window was a contradiction. */
    "  vro('outerWidth',2,1920); vro('outerHeight',3,1080);"
    "  ro('screenX',0); ro('screenY',0); ro('screenLeft',0); ro('screenTop',0); ro('mozInnerScreenX',0); ro('mozInnerScreenY',0);"
    "  ro('scrollMaxX',0); ro('scrollMaxY',0); ro('fullScreen',false); ro('crossOriginIsolated',false);"
    "  ro('devicePixelRatio',1); vro('scrollX',0,0); vro('scrollY',1,0); vro('pageXOffset',0,0); vro('pageYOffset',1,0);"
    /* Scroll requests (spec/scroll_req.md): RECORDED, last one wins; the parent validates and
     * applies them against its own layout. [kind, y, behavior, block, handle]. */
    "  var SQ=null;"
    "  function sbeh(o){ var b=o&&o.behavior; return b==='smooth'?2:(b==='instant'?1:0); }"
    "  function sreq(a,b,by){ var y,beh=0; if(a&&typeof a==='object'){ y=a.top; beh=sbeh(a); } else y=b;"
    "    y=+y; if(y!==y) return;"
    "    SQ=[by?2:1,y,beh,0,0]; }"
    "  g.scrollTo=function(a,b){ sreq(a,b,0); }; g.scroll=function(a,b){ sreq(a,b,0); };"
    "  g.scrollBy=function(a,b){ sreq(a,b,1); };"
    "  g.__scrollIntoView=function(h,a){ var blk=0,beh=0; if(a===false) blk=2;"
    "    else if(a&&typeof a==='object'){ var m={start:0,center:1,end:2,nearest:3};"
    "      if(typeof a.block==='string'&&m.hasOwnProperty(a.block)) blk=m[a.block]; beh=sbeh(a); }"
    "    SQ=[3,0,beh,blk,h|0]; };"
    "  g.__isRootScroller=function(h){ var d=g.document; if(!d) return false;"
    "    var e=d.documentElement, b=d.body; return (e&&e._h===h)||(b&&b._h===h); };"
    "  g.__takeScroll=function(){ var r=SQ; SQ=null; return r; };"
    /* Scroll containers inside the page (spec/inner_scroll.md): asked here, applied by the parent. What
     * was asked reads back at once; the next layout is the truth. Asking for the end means the end the
     * content has then: `list.append(x); list.scrollTop=list.scrollHeight` measures an older layout. */
    "  var IQ=new Map(), IP=new Map();"
    "  g.__innerTop=function(h){ if(IP.has(h)) return IP.get(h); var r=__dom.rect(h); return r?r[6]:0; };"
    "  g.__setInnerTop=function(h,v){ var r=__dom.rect(h); if(!r) return; v=+v; if(!(v>0)) v=0;"
    "    IP.set(h,Math.min(v,r[7])); IQ.delete(h); IQ.set(h,(v>0&&v>=r[7])?1e7:v); };"
    "  g.__innerSettled=function(){ IP.clear(); };"
    "  g.__takeInner=function(){ var a=[]; IQ.forEach(function(v,h){ a.push(h,v); }); IQ.clear(); return a; };"
    /* NOTE: window.open / postMessage / opener are DELIBERATELY absent (SOP by
     * construction: no popups, no cross-frame messaging). A call fails closed with
     * a ReferenceError; test_eval_no_network_or_cross_origin_api locks this. */
    "  if(typeof g.alert==='undefined') g.alert=function(){};"
    "  if(typeof g.confirm==='undefined') g.confirm=function(){ return false; };"
    "  if(typeof g.prompt==='undefined') g.prompt=function(){ return null; };"
    "  g.self=g; if(typeof g.top==='undefined') g.top=g; if(typeof g.parent==='undefined') g.parent=g;"
    "  if(typeof g.frames==='undefined') g.frames=g; if(typeof g.frameElement==='undefined') g.frameElement=null;"
    "  if(typeof g.closed==='undefined') g.closed=false;"
    "  if(typeof g.CSS==='undefined') g.CSS={ supports:function(){return false;}, escape:function(s){return String(s);} };"
    "  if(typeof g.customElements==='undefined') g.customElements=(function(){"
    "    var defs=[], pending=[];"
    "    return {"
    "      define:function(name,ctor){"
    "        try{ defs[name]=ctor;"
    "          if(typeof ctor==='function'){"
    "            if(typeof ctor.prototype==='object'||typeof ctor.prototype==='function'){"
    "              if(typeof ctor.prototype.connectedCallback==='function'){"
    "                var el=g.document.querySelector(name); if(el) pending.push(el);"
    "              }"
    "            }"
    "          }"
    "        }catch(e){}"
    "      },"
    "      get:function(name){ return defs[name]; },"
    "      whenDefined:function(name){ return Promise.resolve(defs[name]); },"
    "      upgrade:function(root){"
    "        if(!root) root=g.document;"
    "        Object.keys(defs).forEach(function(n){"
    "          var els=root.querySelectorAll(n);"
    "          for(var i=0;i<els.length;i++) pending.push(els[i]);"
    "        });"
    "      },"
    "      _pending: pending,"
    "      _defs: defs"
    "    };"
    "  })();"
    "  if(typeof g.__connectedCallback==='undefined') g.__connectedCallback=function(){"
    "    var ce=g.customElements; if(!ce) return;"
    "    var list=ce._pending; if(!list || list.length===0) return;"
    "    for(var i=0;i<list.length;i++){"
    "      try{ if(typeof list[i].connectedCallback==='function') list[i].connectedCallback(); }catch(e){}"
    "    }"
    "    list.length=0;"
    "  };"
    /* navigator.permissions.query (Hito 30b): Google bot detection queries this.
     * Identity-safe stub: always resolves to {state:'prompt'}. Never leaks real
     * permission state. */
    "  if(g.navigator&&typeof g.navigator.permissions==='undefined'){"
    "    g.navigator.permissions={query:function(desc){"
    "      var result={state:'prompt',onchange:null};"
    "      result.addEventListener=function(){}; result.removeEventListener=function(){};"
    "      return {then:function(cb){ return cb(result); }};"
    "    }};"
    "  }"
    /* TextEncoder/TextDecoder (define-guarded; QuickJS-ng usually has them). */
    "  if(typeof g.TextEncoder==='undefined'){g.TextEncoder=function(){this.encoding='utf-8';};"
    "    g.TextEncoder.prototype.encode=function(s){s=String(s);"
    "      var n=s.length,b=[],c,c2,cp;for(var i=0;i<n;i++){c=s.charCodeAt(i);"
    "        if(c<0x80){b.push(c);}else if(c<0x800){b.push(0xc0|(c>>6),0x80|(c&0x3f));"
    "        }else if(c<0xd800||c>=0xe000){b.push(0xe0|(c>>12),0x80|((c>>6)&0x3f),0x80|(c&0x3f));"
    "        }else{c2=s.charCodeAt(++i);cp=((c&0x3ff)<<10)|(c2&0x3ff)|0x10000;"
    "          b.push(0xf0|(cp>>18),0x80|((cp>>12)&0x3f),0x80|((cp>>6)&0x3f),0x80|(cp&0x3f));}}"
    "      return new Uint8Array(b);};"
    "    g.TextEncoder.prototype.encodeInto=function(s,dst){var e=this.encode(s);"
    "      var n=Math.min(e.length,dst.length);for(var i=0;i<n;i++)dst[i]=e[i];"
    "      return{read:n,written:n};};}"
    "  if(typeof g.TextDecoder==='undefined'){g.TextDecoder=function(label,opts){"
    "      this.encoding='utf-8';this.fatal=!!(opts&&opts.fatal);this.ignoreBOM=!!(opts&&opts.ignoreBOM);};"
    "    g.TextDecoder.prototype.decode=function(buf,opts){if(!buf)return '';"
    "      var b=new Uint8Array(buf),out='',i=0,n=b.length,c;"
    "      while(i<n){c=b[i];"
    "        if(c<0x80){out+=String.fromCharCode(c);i++;}"
    "        else if(c<0xc0){if(this.fatal)throw new TypeError('invalid utf-8');out+='\ufffd';i++;}"
    "        else if(c<0xe0){if(i+1>=n||(b[i+1]&0xc0)!==0x80){if(this.fatal)throw new TypeError('invalid utf-8');out+='\ufffd';i++;continue;}"
    "          out+=String.fromCharCode(((c&0x1f)<<6)|(b[i+1]&0x3f));i+=2;}"
    "        else if(c<0xf0){if(i+2>=n||(b[i+1]&0xc0)!==0x80||(b[i+2]&0xc0)!==0x80){if(this.fatal)throw new TypeError('invalid utf-8');out+='\ufffd';i++;continue;}"
    "          out+=String.fromCharCode(((c&0x0f)<<12)|((b[i+1]&0x3f)<<6)|(b[i+2]&0x3f));i+=3;}"
    "        else if(c<0xf8){if(i+3>=n||(b[i+1]&0xc0)!==0x80||(b[i+2]&0xc0)!==0x80||(b[i+3]&0xc0)!==0x80){if(this.fatal)throw new TypeError('invalid utf-8');out+='\ufffd';i++;continue;}"
    "          cp=((c&0x07)<<18)|((b[i+1]&0x3f)<<12)|((b[i+2]&0x3f)<<6)|(b[i+3]&0x3f);"
    "          out+=String.fromCharCode(0xd800|(((cp-0x10000)>>10)&0x3ff),0xdc00|(cp&0x3ff));i+=4;}"
    "        else{if(this.fatal)throw new TypeError('invalid utf-8');out+='\ufffd';i++;}}"
    "      return out;};}"
    /* Headers (part of the fetch API). */
    /* Fetch 5.2: names are lowercase, a name's values combine with ", " (set-cookie is listed one by
     * one), and iteration is the sorted name list -- entries/keys/values/@@iterator/forEach. */
    "  if(typeof g.Headers==='undefined'){"
    "    g.Headers=function(init){this._m={};var t=this;if(init&&typeof init==='object'){"
    "      if(typeof init[Symbol.iterator]==='function'&&!(init instanceof g.Headers)){ for(var p of init){ if(!p||p.length!==2) throw new TypeError('Headers: each pair needs a name and a value'); t.append(p[0],p[1]); } }"
    "      else if(typeof init.forEach==='function'){ init.forEach(function(v,k){t.append(k,v);}); }"
    "      else for(var k in init){if(Object.prototype.hasOwnProperty.call(init,k))this.append(k,init[k]);}}};"
    "    var HP=g.Headers.prototype;"
    "    HP.append=function(k,v){k=String(k).toLowerCase();if(!this._m[k])this._m[k]=[];this._m[k].push(String(v).trim());};"
    "    HP['delete']=function(k){delete this._m[String(k).toLowerCase()];};"
    "    HP.get=function(k){var a=this._m[String(k).toLowerCase()];return a?a.join(', '):null;};"
    "    HP.getSetCookie=function(){return (this._m['set-cookie']||[]).slice();};"
    "    HP.has=function(k){return Object.prototype.hasOwnProperty.call(this._m,String(k).toLowerCase());};"
    "    HP.set=function(k,v){this._m[String(k).toLowerCase()]=[String(v).trim()];};"
    "    function hlist(m){ var o=[]; Object.keys(m).sort().forEach(function(k){"
    "      if(k==='set-cookie') m[k].forEach(function(v){ o.push([k,v]); }); else o.push([k,m[k].join(', ')]); }); return o; }"
    "    function hiter(list,f){ var i=0, it={next:function(){ return i<list.length?{value:f(list[i++]),done:false}:{value:undefined,done:true}; }};"
    "      it[Symbol.iterator]=function(){ return it; }; return it; }"
    "    HP.entries=function(){ return hiter(hlist(this._m),function(e){ return [e[0],e[1]]; }); };"
    "    HP.keys=function(){ return hiter(hlist(this._m),function(e){ return e[0]; }); };"
    "    HP.values=function(){ return hiter(hlist(this._m),function(e){ return e[1]; }); };"
    "    HP[Symbol.iterator]=HP.entries;"
    "    HP.forEach=function(cb,t){ var self=this; hlist(this._m).forEach(function(e){ cb.call(t,e[1],e[0],self); }); };}"
    /* FormData (form serialisation without JS; also needed by XHR.send). */
    "  if(typeof g.FormData==='undefined'){"
    "    g.FormData=function(form){this._e=[];if(form&&form.elements){var els=form.elements;"
    "      for(var i=0;i<els.length;i++){var el=els[i];"
    /* A form-associated custom element submits what ElementInternals.setFormValue() set (HTML 4.10.21.4). */
    "        if(Object.prototype.hasOwnProperty.call(el,'__formValue')){var fv=el.__formValue,fn=el.getAttribute('name');"
    "          if(el.hasAttribute('disabled')||fv==null)continue;"
    "          if(fv instanceof g.FormData){var self=this;fv._e.forEach(function(e){self._e.push(e.slice());});}"
    "          else if(fn)this.append(fn,fv);continue;}"
    "        if(el.name&&!el.disabled){"
    "        if(el.type==='checkbox'||el.type==='radio'){if(el.checked)this.append(el.name,el.hasAttribute&&!el.hasAttribute('value')?'on':el.value);}"
    "        else if(el.type==='select-multiple'){for(var j=0;j<el.options.length;j++)if(el.options[j].selected)this.append(el.name,el.options[j].value);}"
    "        else if(el.type==='file'){for(var f=0;f<(el.files||[]).length;f++)this.append(el.name,el.files[f]);}"
    "        else if(el.type!=='submit'&&el.type!=='button'&&el.type!=='reset')this.append(el.name,el.value);}}}};"
    "    g.FormData.prototype.append=function(k,v,f){this._e.push([String(k),v,String(f||'')]);};"
    "    g.FormData.prototype['delete']=function(k){k=String(k);this._e=this._e.filter(function(p){return p[0]!==k;});};"
    "    g.FormData.prototype.get=function(k){k=String(k);for(var i=0;i<this._e.length;i++)if(this._e[i][0]===k)return this._e[i][1];return null;};"
    "    g.FormData.prototype.getAll=function(k){k=String(k);var o=[];for(var i=0;i<this._e.length;i++)if(this._e[i][0]===k)o.push(this._e[i][1]);return o;};"
    "    g.FormData.prototype.has=function(k){return this.get(String(k))!==null;};"
    "    g.FormData.prototype.set=function(k,v){k=String(k);var done=false,o=[];"
    "      for(var i=0;i<this._e.length;i++){if(this._e[i][0]===k){if(!done){o.push([k,v,'']);done=true;}}else o.push(this._e[i]);}"
    "      if(!done)o.push([k,v,'']);this._e=o;};"
    "    g.FormData.prototype.forEach=function(cb,t){for(var i=0;i<this._e.length;i++)cb.call(t,this._e[i][1],this._e[i][0],this);};"
    "    g.FormData.prototype.entries=function(){return this._e.map(function(p){return[p[0],p[1]];})[Symbol.iterator]();};"
    "    g.FormData.prototype.keys=function(){return this._e.map(function(p){return p[0];})[Symbol.iterator]();};"
    "    g.FormData.prototype.values=function(){return this._e.map(function(p){return p[1];})[Symbol.iterator]();};"
    "    g.FormData.prototype[Symbol.iterator]=function(){return this.entries();};}"
    "})();";

jd_status jd_install(js_context *ctx, dom_index *idx, jd_opaque *opaque) {
    if (ctx == NULL || idx == NULL || opaque == NULL) return JD_ERR_NULL_ARG;

    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;

    /* The index and event state are reachable only from native code. */
    memset(opaque, 0, sizeof *opaque);
    opaque->idx = idx;
    JS_SetContextOpaque(jsctx, (void *)opaque);

    /* __G: the real global object, bound BEFORE any shim runs, non-writable and
     * non-configurable. Every shim resolves the global through it, never through the
     * identifier `globalThis`, which page polyfills rebind (openstreetmap.org did:
     * every listener registration then failed). A page cannot replace it (`var __G=`
     * is a silent no-op) nor shadow it (`let __G` is a SyntaxError on a
     * non-configurable global property). */
    {
        JSValue g0 = JS_GetGlobalObject(jsctx);
        if (JS_IsException(g0)) return JD_ERR_OOM;
        int drc = JS_DefinePropertyValueStr(jsctx, g0, "__G", JS_DupValue(jsctx, g0), 0);
        JS_FreeValue(jsctx, g0);
        if (drc < 0) return JD_ERR_INTERNAL;
    }

    JSValue dom = JS_NewObject(jsctx);
    if (JS_IsException(dom)) return JD_ERR_OOM;

    /* Methods are read-only and non-configurable: they cannot be hijacked. */
    for (size_t i = 0; i < sizeof JD_METHODS / sizeof JD_METHODS[0]; ++i) {
        JSValue fn = JS_NewCFunction(jsctx, JD_METHODS[i].fn,
                                     JD_METHODS[i].name, JD_METHODS[i].nargs);
        if (JS_IsException(fn)) { JS_FreeValue(jsctx, dom); return JD_ERR_OOM; }
        /* The mutators stay writable only while the install-time shims run (the
         * MutationObserver choke point wraps them); jd_freeze_mutators() closes them. */
        int open_for_install = jd_is_mutator(JD_METHODS[i].name);
        JS_DefinePropertyValueStr(jsctx, dom, JD_METHODS[i].name, fn,
                                  open_for_install ? (JS_PROP_ENUMERABLE | JS_PROP_WRITABLE | JS_PROP_CONFIGURABLE)
                                                   : JS_PROP_ENUMERABLE);
    }

    /* Seal the object: no new properties can be added from script. */
    JS_PreventExtensions(jsctx, dom);

    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) { JS_FreeValue(jsctx, dom); return JD_ERR_OOM; }
    int rc = JS_DefinePropertyValueStr(jsctx, global, "__dom", dom,
                                       0);
    JS_FreeValue(jsctx, global);
    if (rc < 0) return JD_ERR_INTERNAL;

    /* Install the `document` facade (depends on the `dom` global just defined). */
    /* ECMA-402 first: the shims below (and the page) format through it. */
    if (ji_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jev_install(ctx) != 0 || jet_install(ctx) != 0 || jid_install(ctx) != 0) return JD_ERR_INTERNAL;
    JSValue r = jn_host_eval(jsctx, JD_DOCUMENT_SHIM, sizeof JD_DOCUMENT_SHIM - 1,
                        "<document-shim>");
    int shim_ok = !JS_IsException(r);
    JS_FreeValue(jsctx, r);
    if (!shim_ok) return JD_ERR_INTERNAL;

    /* Install the modern ambient surface (depends on the document shim's helpers). */
    JSValue r2 = jn_host_eval(jsctx, JD_MODERN_SHIM, sizeof JD_MODERN_SHIM - 1,
                         "<modern-shim>");
    int mod_ok = !JS_IsException(r2);
    JS_FreeValue(jsctx, r2);
    if (!mod_ok) return JD_ERR_INTERNAL;

    /* Install WHATWG URL / URLSearchParams (pure string parsers; no I/O, no net). */
    if (ju_install(ctx) != 0) return JD_ERR_INTERNAL;
    /* DOM Standard extras + data APIs: after the interface chains (modern shim) and
     * after URL (object URLs hang off it). */
    if (jdx_install(jsctx) != 0) return JD_ERR_INTERNAL;
    if (jrf_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jit_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jrg_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jcu_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jad_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jcl_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jda_install(ctx) != 0) return JD_ERR_INTERNAL;
    if (jcso_install(ctx) != 0) return JD_ERR_INTERNAL;
    /* Custom Elements last: it replaces document.createElement and the HTMLElement stub. */
    int ce_ok = (jdce_install(jsctx) == 0);
    /* Close the mutators whether or not every shim succeeded: page script must never be
     * able to hijack a `dom` native (fail closed). */
    int frozen = jd_freeze_mutators(jsctx);
    return (ce_ok && frozen == 0) ? JD_OK : JD_ERR_INTERNAL;
}

jd_status jd_rebind(js_context *ctx, dom_index *idx, jd_opaque *from, jd_opaque *to) {
    if (ctx == NULL || idx == NULL || from == NULL || to == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL || JS_GetContextOpaque(jsctx) != (void *)from) return JD_ERR_INTERNAL;
    if (to != from) *to = *from;
    to->idx = idx;
    JS_SetContextOpaque(jsctx, (void *)to);
    return JD_OK;
}

void jd_flush_custom_elements(js_context *ctx) {
    if (ctx == NULL) return;
    static const char flush[] = "if(typeof __ceFlush==='function')__ceFlush();(typeof __shSync==='function')?__shSync():0";
    enum { SLOT_ROUNDS = 4, SLOT_JOBS = 1024 };
    /* A slotchange handler renders from a microtask and may project again: bounded rounds. */
    for (int round = 0; round < SLOT_ROUNDS; ++round) {
        js_result r;
        memset(&r, 0, sizeof r);
        int fired = js_eval(ctx, flush, sizeof flush - 1, &r) == JS_OK && !r.is_exception &&
                    r.value != NULL && r.value_len > 0 && r.value[0] >= '1' && r.value[0] <= '9';
        js_result_free(&r);
        if (!fired) break;
        (void)js_pump_jobs(ctx, SLOT_JOBS);
    }
}

/* --- capturing console (Freebug) --- */

/* Appends src[0..srclen) to *buf (grown on demand), hard-capped at
 * FB_MAX_ENTRY_BYTES total so a hostile console.log of a huge string costs bounded
 * work/memory here too (fb_buffer_push would truncate anyway). Returns 1 when the
 * cap is reached or an allocation fails (caller stops), else 0. */
static int cb_append(char **buf, size_t *len, size_t *cap,
                     const char *src, size_t srclen) {
    if (*len >= FB_MAX_ENTRY_BYTES) return 1;
    size_t room = FB_MAX_ENTRY_BYTES - *len;
    if (srclen > room) srclen = room;
    if (*len + srclen + 1 > *cap) {
        size_t ncap = *cap ? *cap * 2 : 128;
        while (ncap < *len + srclen + 1) ncap *= 2;
        if (ncap > FB_MAX_ENTRY_BYTES + 1) ncap = FB_MAX_ENTRY_BYTES + 1;
        char *g = (char *)realloc(*buf, ncap);
        if (g == NULL) return 1;
        *buf = g; *cap = ncap;
    }
    if (srclen != 0) memcpy(*buf + *len, src, srclen);
    *len += srclen;
    (*buf)[*len] = '\0';
    return (*len >= FB_MAX_ENTRY_BYTES);
}

/* console.<level>(...args): join args with single spaces (each via toString),
 * push the line into the runtime's fb_buffer. magic carries the fb_level. A
 * toString that throws is swallowed (its exception cleared) so logging never
 * disturbs the calling script. */
static JSValue m_console(JSContext *ctx, JSValueConst this_val,
                         int argc, JSValueConst *argv, int magic) {
    (void)this_val;
    fb_buffer *log = (fb_buffer *)JS_GetRuntimeOpaque(JS_GetRuntime(ctx));
    if (log == NULL) return JS_UNDEFINED; /* capture disabled: silent no-op */

    char *msg = NULL;
    size_t len = 0, cap = 0;
    int full = 0;
    for (int i = 0; i < argc && !full; ++i) {
        if (i > 0 && cb_append(&msg, &len, &cap, " ", 1)) break;
        size_t sl = 0;
        const char *s = NULL;
        char tagbuf[96];
        /* An Error prints its stack (or "Name: message"): JSON of an Error is "{}"
         * because none of its fields are own-enumerable, which hid every reported
         * failure. An element wrapper prints as <tag#id>. */
        if (JS_IsError(argv[i])) {
            JSValue st = JS_GetPropertyStr(ctx, argv[i], "stack");
            JSValue txt = JS_ToString(ctx, argv[i]);   /* "Name: message" */
            const char *a = JS_IsString(txt) ? JS_ToCString(ctx, txt) : NULL;
            const char *b = JS_IsString(st) ? JS_ToCString(ctx, st) : NULL;
            if (a != NULL) {
                full = cb_append(&msg, &len, &cap, a, strlen(a));
                JS_FreeCString(ctx, a);
            }
            if (b != NULL && !full) {
                full = cb_append(&msg, &len, &cap, "\n", 1)
                    || cb_append(&msg, &len, &cap, b, strlen(b));
                JS_FreeCString(ctx, b);
            } else if (b != NULL) {
                JS_FreeCString(ctx, b);
            }
            if (JS_IsException(txt)) JS_FreeValue(ctx, JS_GetException(ctx));
            JS_FreeValue(ctx, txt);
            JS_FreeValue(ctx, st);
            continue;
        }
        if (JS_IsObject(argv[i])) {
            JSValue hv = JS_GetPropertyStr(ctx, argv[i], "_h");
            int32_t hid = -1;
            if (JS_IsNumber(hv) && JS_ToInt32(ctx, &hid, hv) == 0 && hid >= 0) {
                size_t tl = 0, il = 0;
                const char *tag = dom_tag_name(jd_idx(ctx), (dom_node_id)hid, &tl);
                const char *id = dom_get_attribute(jd_idx(ctx), (dom_node_id)hid, "id", &il);
                int n = snprintf(tagbuf, sizeof tagbuf, "<%.*s%s%.*s>",
                                 (int)(tl < 40 ? tl : 40), tag != NULL ? tag : "?",
                                 (id != NULL && il != 0) ? "#" : "",
                                 (int)(il < 40 ? il : 40), id != NULL ? id : "");
                if (n > 0 && (size_t)n < sizeof tagbuf) {
                    JS_FreeValue(ctx, hv);
                    full = cb_append(&msg, &len, &cap, tagbuf, (size_t)n);
                    continue;
                }
            }
            JS_FreeValue(ctx, hv);
        }
        if (JS_IsObject(argv[i])) {
            JSValue json = JS_JSONStringify(ctx, argv[i], JS_UNDEFINED, JS_UNDEFINED);
            if (!JS_IsException(json)) {
                if (JS_IsString(json)) s = JS_ToCStringLen(ctx, &sl, json);
                JS_FreeValue(ctx, json);
            } else {
                JS_FreeValue(ctx, JS_GetException(ctx));
            }
        }
        if (s == NULL) {
            s = JS_ToCStringLen(ctx, &sl, argv[i]);
            if (s == NULL) {
                JS_FreeValue(ctx, JS_GetException(ctx));
                full = cb_append(&msg, &len, &cap, "<unprintable>", 13);
                continue;
            }
        }
        full = cb_append(&msg, &len, &cap, s, sl);
        JS_FreeCString(ctx, s);
    }
    fb_buffer_push(log, magic, (msg != NULL) ? msg : "", len);
    free(msg);
    return JS_UNDEFINED;
}

/* Non-capturing console methods scripts commonly call: defined as no-ops so they
 * never throw a ReferenceError (they produce no Freebug entry). */
static const char JD_CONSOLE_EXTRA[] =
    "(function(){var c=__G.console;"
    "['assert','group','groupCollapsed','groupEnd','count','countReset',"
    "'time','timeEnd','timeLog','table','clear','dirxml'].forEach("
    "function(k){ if(typeof c[k]!=='function') c[k]=function(){}; });})();";

jd_status jd_install_console(js_context *ctx, fb_buffer *log) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;

    /* The buffer is reachable only from native code, never from script. */
    JS_SetRuntimeOpaque(JS_GetRuntime(jsctx), (void *)log);

    JSValue console = JS_NewObject(jsctx);
    if (JS_IsException(console)) return JD_ERR_OOM;

    static const struct { const char *name; int level; } LV[] = {
        { "log",   FB_LOG },   { "info", FB_INFO }, { "warn",  FB_WARN },
        { "error", FB_ERROR }, { "debug", FB_DEBUG }, { "trace", FB_DEBUG },
        { "dir",   FB_LOG },
    };
    for (size_t i = 0; i < sizeof LV / sizeof LV[0]; ++i) {
        JSValue fn = JS_NewCFunctionMagic(jsctx, m_console, LV[i].name, 1,
                                          JS_CFUNC_generic_magic, LV[i].level);
        if (JS_IsException(fn)) { JS_FreeValue(jsctx, console); return JD_ERR_OOM; }
        JS_DefinePropertyValueStr(jsctx, console, LV[i].name, fn, JS_PROP_C_W_E);
    }

    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) { JS_FreeValue(jsctx, console); return JD_ERR_OOM; }
    int rc = JS_SetPropertyStr(jsctx, global, "console", console); /* consumes console */
    JS_FreeValue(jsctx, global);
    if (rc < 0) return JD_ERR_INTERNAL;

    JSValue r = jn_host_eval(jsctx, JD_CONSOLE_EXTRA, sizeof JD_CONSOLE_EXTRA - 1,
                        "<console-extra>");
    int ok = !JS_IsException(r);
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}


jd_status jd_set_cookies(js_context *ctx, const char *cookies) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    /* The cookie string is hostile (from the network jar); it is passed as a JS
     * STRING VALUE, never interpolated into source, so it cannot inject code. */
    JSValue global = JS_GetGlobalObject(jsctx);
    if (JS_IsException(global)) return JD_ERR_OOM;
    JS_SetPropertyStr(jsctx, global, "__ckSeed",
                      JS_NewString(jsctx, (cookies != NULL) ? cookies : ""));
    JS_FreeValue(jsctx, global);
    static const char en[] =
        "if(typeof __ckEnable==='function'){__ckEnable(__G.__ckSeed);"
        "__G.__ckSeed=undefined;}";
    JSValue r = jn_host_eval(jsctx, en, sizeof en - 1, "<cookie-seed>");
    int ok = !JS_IsException(r);
    JS_FreeValue(jsctx, r);
    return ok ? JD_OK : JD_ERR_INTERNAL;
}

int jd_get_cookies(js_context *ctx, char *buf, size_t bufsz) {
    if (ctx == NULL || buf == NULL || bufsz == 0) return 0;
    if (bufsz > 0) buf[0] = '\0';
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return 0;
    static const char q[] = "(typeof __ckDump==='function')?__ckDump():''";
    JSValue r = jn_host_eval(jsctx, q, sizeof q - 1, "<cookie-dump>");
    if (JS_IsException(r)) { JS_FreeValue(jsctx, JS_GetException(jsctx)); return 0; }
    size_t slen = 0;
    const char *s = JS_ToCStringLen(jsctx, &slen, r);
    int n = 0;
    if (s != NULL) {
        if (slen >= bufsz) slen = bufsz - 1;
        memcpy(buf, s, slen);
        buf[slen] = '\0';
        n = (int)slen;
        JS_FreeCString(jsctx, s);
    }
    JS_FreeValue(jsctx, r);
    return n;
}


jd_status jd_set_computed(js_context *ctx, jd_computed_fn fn, void *fn_ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    jd_opaque *o = jd_opaque_get(jsctx);
    if (o == NULL) return JD_ERR_INTERNAL;
    o->computed = fn;
    o->computed_ctx = (fn != NULL) ? fn_ctx : NULL;
    return JD_OK;
}

jd_status jd_set_link_sheet(js_context *ctx, jd_link_sheet_fn fn, void *fn_ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    jd_opaque *o = jsctx != NULL ? jd_opaque_get(jsctx) : NULL;
    if (o == NULL) return JD_ERR_INTERNAL;
    o->link_sheet = fn;
    o->link_sheet_ctx = fn_ctx;
    return JD_OK;
}

jd_status jd_set_point(js_context *ctx, jd_point_fn fn, void *fn_ctx) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    jd_opaque *o = jsctx != NULL ? jd_opaque_get(jsctx) : NULL;
    if (o == NULL) return JD_ERR_INTERNAL;
    o->point = fn;
    o->point_ctx = fn_ctx;
    return JD_OK;
}

jd_status jd_set_geometry(js_context *ctx, const jg_table *geom) {
    if (ctx == NULL) return JD_ERR_NULL_ARG;
    JSContext *jsctx = (JSContext *)js_context_raw(ctx);
    if (jsctx == NULL) return JD_ERR_INTERNAL;
    jd_opaque *o = jd_opaque_get(jsctx);
    if (o == NULL) return JD_ERR_INTERNAL;
    o->geom = geom;
    return JD_OK;
}
