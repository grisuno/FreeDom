#ifndef FREEDOM_DOM_H
#define FREEDOM_DOM_H

#include <stddef.h>
#include <stdint.h>

#include "html_parse.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * dom — a queryable index over the inert tree produced by html_parse.
 *
 * Nodes become integer-addressable handles assigned in document order, with
 * O(1) by-id / by-tag / by-class hash indices and document-order primitives
 * that are binary-search friendly. This is the read-only substrate the JS
 * sandbox exposes to scripts; it never executes script and never mutates the
 * tree. The Lexbor backend stays encapsulated: no lxb_* type appears here.
 *
 * The index references the tree owned by hp_document, so the document MUST
 * outlive the index. See spec/dom.md for the full contract.
 */

typedef enum dom_status {
    DOM_OK = 0,
    DOM_ERR_NULL_ARG,  /* doc/out was NULL, or the document had no root */
    DOM_ERR_OOM,       /* allocation failed */
    DOM_ERR_INTERNAL   /* backend returned an unexpected state */
} dom_status;

/* Integer node handle. Assigned in document order at build time. */
typedef uint32_t dom_node_id;

/* "No such node" sentinel returned by lookups and navigation. */
#define DOM_NODE_NONE ((dom_node_id)0xFFFFFFFFu)
/* Not a handle: in a pointer event, the point itself -- the reader looks up what is there. */
#define DOM_NODE_PAGE ((dom_node_id)0xFFFFFFFEu)

/* Opaque queryable index. */
typedef struct dom_index dom_index;

/* Builds the index over an already-parsed document. doc must outlive *out.
 * doc == NULL / out == NULL => DOM_ERR_NULL_ARG.
 * On DOM_OK, *out must be released with dom_free. */
dom_status dom_build(const hp_document *doc, dom_index **out);

/* Idempotent; safe on NULL and safe to call twice. Does not free the tree. */
void dom_free(dom_index *idx);

/* Number of element nodes indexed. NULL idx => 0. */
size_t dom_node_count(const dom_index *idx);

/* --- key lookups --- */

/* O(1). First match in document order, or DOM_NODE_NONE. Case-sensitive. */
dom_node_id dom_get_element_by_id(const dom_index *idx, const char *id);

/* document.getElementById: like dom_get_element_by_id, but only an element that is IN the document
 * tree (the index only grows, so a node a script removed is still registered and must not be
 * found); with several live matches the first in tree order. DOM_NODE_NONE otherwise. */
dom_node_id dom_get_connected_by_id(const dom_index *idx, const char *id);
/* The same, in the document's own tree: an element inside a shadow root is not found (DOM 4.5). */
dom_node_id dom_get_tree_by_id(const dom_index *idx, const char *id);

/* Nonzero iff node is a valid element that is IN the document tree (a node a script
 * detached stays indexed but is not connected). NULL idx / invalid node => 0. */
int dom_is_connected(const dom_index *idx, dom_node_id node);

/* Writes up to cap matching ids (in document order) into out; returns the total
 * match count (which may exceed cap, so the caller can size a buffer). */
/* getElementsByTagName: the elements IN the document, in tree order (dom_get_by_tag also lists the ones
 * a script created or removed). cap must hold dom_get_by_tag's total. Returns how many. */
size_t dom_live_by_tag(const dom_index *idx, const char *tag, dom_node_id *out, size_t cap);

size_t dom_get_by_tag(const dom_index *idx, const char *tag,
                      dom_node_id *out, size_t cap);
size_t dom_get_by_class(const dom_index *idx, const char *cls,
                        dom_node_id *out, size_t cap);

/* --- CSS-selector queries (querySelector / matches / closest) --- */

/* These reuse the author-CSS selector engine (css_select via css_chain), so
 * `dom.querySelector('nav > a.link')` matches exactly like a stylesheet rule.
 * The selector is a hostile string: parsing is bounded and fails closed (an
 * unsupported or malformed complex selector in the list is dropped, the rest
 * survive; an empty result never matches). The supported subset is css_select's
 * (type, .class, #id, universal, [attr] operators, the structural/link
 * pseudo-classes, descendant/child/sibling combinators); :not()/:is() and
 * pseudo-elements are not.
 *
 * `root` scopes the walk: DOM_NODE_NONE searches the whole document (every
 * element); a valid element searches its STRICT descendants only (never itself),
 * matching the DOM Element.querySelector contract. Combinators still resolve
 * against each candidate's real ancestor chain regardless of scope. */

/* First element in document order matching the selector list, or DOM_NODE_NONE. */
dom_node_id dom_query_selector(const dom_index *idx, dom_node_id root,
                               const char *selector);

/* Writes up to cap matching ids (document order) into out; returns the total
 * match count (may exceed cap, so the caller can size a buffer). */
size_t dom_query_selector_all(const dom_index *idx, dom_node_id root,
                              const char *selector, dom_node_id *out, size_t cap);

/* The same, within root's own TREE (DOM 4.2.6 "descendant"): never past a shadow root's top-level
 * node below root, which is how page script sees them -- the engine mirrors shadow content into its
 * host's children to paint it, and document.querySelectorAll('input') used to find the <input> inside
 * every custom element (Reddit's login sent each field twice). The engine's own walks keep the
 * piercing variants above. */
dom_node_id dom_tree_query_selector(const dom_index *idx, dom_node_id root, const char *selector);
size_t dom_tree_query_selector_all(const dom_index *idx, dom_node_id root,
                                   const char *selector, dom_node_id *out, size_t cap);

/* 1 when node lies inside a shadow tree, below a shadow root's top-level node (mirrored content). */
int dom_in_shadow_tree(const dom_index *idx, dom_node_id node);

/* Nonzero iff node itself matches the selector list (Element.matches). */
int dom_matches(const dom_index *idx, dom_node_id node, const char *selector);

/* Nearest element at or above node matching the selector list, or DOM_NODE_NONE
 * (Element.closest). */
dom_node_id dom_closest(const dom_index *idx, dom_node_id node,
                        const char *selector);

/* --- document order (binary-search friendly) --- */

/* 0-based document-order position of node, or 0 if node is invalid. */
size_t dom_document_position(const dom_index *idx, dom_node_id node);

/* Nonzero iff a precedes b in document order. */
int dom_precedes(const dom_index *idx, dom_node_id a, dom_node_id b);

/* Node at the given document-order position, or DOM_NODE_NONE if out of range. */
dom_node_id dom_node_at(const dom_index *idx, size_t position);

/* --- navigation (element-only; DOM_NODE_NONE at boundaries) --- */

dom_node_id dom_parent(const dom_index *idx, dom_node_id node);
dom_node_id dom_first_child(const dom_index *idx, dom_node_id node);
dom_node_id dom_next_sibling(const dom_index *idx, dom_node_id node);

/* --- reads (borrowed memory, valid while idx and doc are alive) --- */

/* Lowercase qualified tag name, or NULL. *len (optional) excludes the NUL. */
/* The namespace an element was created or parsed in; anything but SVG and MathML counts as HTML. */
typedef enum dom_ns { DOM_NS_HTML = 0, DOM_NS_SVG = 1, DOM_NS_MATHML = 2 } dom_ns;
dom_ns dom_namespace(const dom_index *idx, dom_node_id node);

const char *dom_tag_name(const dom_index *idx, dom_node_id node, size_t *len);

/* Attribute value by name, or NULL if absent. *len (optional) excludes NUL. */
const char *dom_get_attribute(const dom_index *idx, dom_node_id node,
                              const char *name, size_t *len);

/* Qualified names of node's attributes, in document order, written to names[]
 * (borrowed, valid while idx/doc are alive) with matching lens[] (excluding NUL).
 * Writes at most cap entries; returns the total attribute count (which may exceed
 * cap, so the caller can tell it truncated). node without attributes returns 0. */
size_t dom_attribute_names(const dom_index *idx, dom_node_id node,
                           const char **names, size_t *lens, size_t cap);

/* Concatenated text content of node's subtree, or NULL. *len (optional) excludes the NUL.
 * Borrowed and valid only until the next dom_text_content call on idx or the next mutation:
 * a computed concatenation lives in one per-index scratch that the next read releases, so
 * repeated reads never grow the document (spec/dom.md 12). Copy it to keep it. */
const char *dom_text_content(dom_index *idx, dom_node_id node, size_t *len);

/* Current document <title> text (borrowed), or NULL. *len excludes the NUL. */
const char *dom_document_title(const dom_index *idx, size_t *len);

/* --- mutation (live JS) ---
 * Memory-safe under an existing index: removed children are DETACHED
 * (lxb_dom_node_remove unlinks but does NOT free), so a handle still pointing at a
 * detached node stays valid (it just becomes unreachable from the root and is no
 * longer rendered). These never call lxb_dom_node_destroy. */

/* A counter that moves on every call that can change the rendered tree (set text/title,
 * append/insert/move/remove, set/remove attribute, inner HTML) and never on a read or on the
 * creation of a detached node. It over-counts by design (a failed or no-op mutation still
 * moves it): equal values PROVE the tree is unchanged, unequal values prove nothing.
 * NULL => 0. */
uint64_t dom_mutation_count(const dom_index *idx);

/* 1 iff the document is in quirks mode (HTML 13.2.6.4.1): what document.compatMode calls BackCompat. */
int dom_quirks(const dom_index *idx);

/* Moves the mutation counter without touching the tree: what the view shows changed outside the
 * DOM (a <canvas>'s pixels, spec/js_canvas.md 3), so the next derivation must not be skipped. */
void dom_note_repaint(dom_index *idx);

/* The sheet of <style>/<link> node is out of the cascade by script (`sheet.disabled`). Setting it
 * counts as a mutation: the view derived before is stale. */
void dom_set_sheet_off(dom_index *idx, dom_node_id node, int off);
int  dom_sheet_off(const dom_index *idx, dom_node_id node);

/* What says whether a style attribute written as text -- dom_write_attribute, dom_set_inner_html -- may
 * apply (spec/csp.md): one refused is left empty. NULL: every one may. */
typedef int (*dom_style_ok_fn)(void *ctx, const char *text, size_t len);
void dom_set_style_gate(dom_index *idx, dom_style_ok_fn ok, void *ctx);
/* dom_set_attribute for a name and value the page chose, under that gate. */
dom_status dom_write_attribute(dom_index *idx, dom_node_id node, const char *name, const char *value);

/* Records node as the focused element the :focus* pseudo-classes match (DOM_NODE_NONE: none);
 * visible: :focus-visible too. Does not count as a mutation. */
void dom_set_focus(dom_index *idx, dom_node_id node, int visible);

/* node is (on) or stops being a direct child of its parent's shadow root (spec/flat_tree.md). An
 * invalid id is a no-op. */
void dom_set_shadow_top(dom_index *idx, dom_node_id node, int on);
int dom_is_shadow_top(const dom_index *idx, dom_node_id node);

/* Replaces node's children with a single text node carrying text[0..len) (an empty
 * text clears the children). node invalid => DOM_ERR_NULL_ARG; OOM => DOM_ERR_OOM. */
dom_status dom_set_text_content(dom_index *idx, dom_node_id node,
                                const char *text, size_t len);

/* Sets the document <title> (creates the element if missing, via the html document).
 * idx/document NULL => DOM_ERR_NULL_ARG; backend failure => DOM_ERR_INTERNAL. */
dom_status dom_set_document_title(dom_index *idx, const char *text, size_t len);

/* --- DOM construction (live JS, Hito 20c) ---
 * Adding nodes is inherently memory-safe (it never frees indexed nodes). New nodes
 * are appended to the index so they get a queryable handle; document-order helpers
 * (precedes/position) are NOT recomputed for them. */

/* Creates a detached element with the given tag (lowercased), registers it in the
 * index (also under getByTag), and returns its handle in *out_id. Place it with
 * dom_append_child. tag empty / no document => DOM_ERR_NULL_ARG; OOM => DOM_ERR_OOM. */
dom_status dom_create_element(dom_index *idx, const char *tag, dom_node_id *out_id);
/* As above in a namespace (createElementNS): the name keeps its case, and markup set inside it is
 * parsed as that namespace's. */
dom_status dom_create_element_ns(dom_index *idx, dom_ns ns, const char *tag, dom_node_id *out_id);

/* Appends child as parent's last child, detaching it from any current parent first.
 * Rejects a cycle (child being an ancestor of parent). Invalid handle / self / cycle
 * => DOM_ERR_NULL_ARG. */
dom_status dom_append_child(dom_index *idx, dom_node_id parent, dom_node_id child);

/* Inserts child into parent before ref (DOM "pre-insert"); ref == DOM_NODE_NONE
 * appends. child is detached from any current position first; child == ref is a no-op
 * success. A ref that is not a child of parent, a cycle, self or an invalid handle =>
 * DOM_ERR_NULL_ARG. */
dom_status dom_insert_before(dom_index *idx, dom_node_id parent, dom_node_id child,
                             dom_node_id ref);

/* Clones node (deep: its whole subtree, text included) as a detached node whose
 * elements are all indexed; *out_id is the clone. Invalid handle => DOM_ERR_NULL_ARG,
 * OOM => DOM_ERR_OOM. */
dom_status dom_clone_node(dom_index *idx, dom_node_id node, int deep, dom_node_id *out_id);

/* Where dom_move_children places the moved nodes (insertAdjacent* needs all four:
 * "after this node" and "first" cannot be expressed by an element-only reference). */
typedef enum dom_place {
    DOM_AT_END = 0,     /* as parent's last children */
    DOM_AT_START,       /* before parent's first child node (any type) */
    DOM_BEFORE_REF,     /* right before ref (a child of parent) */
    DOM_AFTER_REF       /* right after ref (a child of parent) */
} dom_place;

/* Moves every child node of src (text and comments included, in order) into parent
 * at the given place. parent inside src's subtree (or == src), a ref that is not a
 * child of parent (for the *_REF places) or an invalid handle => DOM_ERR_NULL_ARG. */
dom_status dom_move_children(dom_index *idx, dom_node_id src, dom_node_id parent,
                             dom_place where, dom_node_id ref);

/* Moves the parser-built content fragment of <template> tmpl (HTML 13.2.6.4.7: its children
 * live there, not in the tree) to the end of element holder, in order. A second call moves
 * nothing. tmpl not a <template>, holder invalid or == tmpl => DOM_ERR_NULL_ARG. spec/dom.md 11. */
dom_status dom_take_template_content(dom_index *idx, dom_node_id tmpl, dom_node_id holder);

/* Marks custom element node as defined (HTML custom element state "custom": JS upgraded it),
 * so :defined matches it. spec/css_select.md ":defined". Invalid node => DOM_ERR_NULL_ARG. */
dom_status dom_set_custom_defined(dom_index *idx, dom_node_id node);

/* --- text and comment nodes (spec/dom.md 9) ---
 * Character-data nodes get LAZY handles in the same arena: registered the first time
 * node-level navigation or creation reaches them. Element-only functions reject them. */
#define DOM_KIND_NONE    0
#define DOM_KIND_ELEMENT 1   /* the DOM nodeType numbers */
#define DOM_KIND_TEXT    3
#define DOM_KIND_COMMENT 8

/* Upper bound of the handle arena (elements + lazy text/comment handles). */
#define DOM_MAX_HANDLES (1u << 24)

/* DOM_KIND_* of node, DOM_KIND_NONE for an invalid handle. */
int dom_node_kind(const dom_index *idx, dom_node_id node);

/* First (last != 0: last) child node of an element, counting elements, text and
 * comments (other node types skipped), registering it on demand; or DOM_NODE_NONE. */
dom_node_id dom_child_node(dom_index *idx, dom_node_id node, int last);

/* Next (prev != 0: previous) sibling node, same node set, or DOM_NODE_NONE. */
dom_node_id dom_sibling_node(dom_index *idx, dom_node_id node, int prev);

/* The same navigation inside the node's own tree (spec/js_dom.md 7k.3): a shadow root's top-level
 * nodes, mirrored under the host for painting, are not the host's children, and a node's siblings
 * are those of its tree. `elements` keeps only elements. For page-facing bindings; the plain
 * functions keep piercing for the engine's own walks. */
dom_node_id dom_tree_child_node(dom_index *idx, dom_node_id node, int last, int elements);
dom_node_id dom_tree_sibling_node(dom_index *idx, dom_node_id node, int prev, int elements);
uint32_t dom_tree_child_count(dom_index *idx, dom_node_id node, int elements);   /* how many of them */
/* dom_text_content of the node's own tree: shadow content mirrored below a host is left out. */
const char *dom_tree_text_content(dom_index *idx, dom_node_id node, size_t *len);

/* Creates a detached text (DOM_KIND_TEXT) or comment (DOM_KIND_COMMENT) node with
 * text[0..len). Other kinds / no document => DOM_ERR_NULL_ARG; OOM or the handle
 * bound => DOM_ERR_OOM. */
dom_status dom_create_char_node(dom_index *idx, int kind, const char *text, size_t len,
                                dom_node_id *out_id);

/* Detaches child (which must currently be a child of parent) from the tree; the node
 * stays valid in the index (not freed). Invalid handle / not-a-child => DOM_ERR_NULL_ARG. */
dom_status dom_remove_child(dom_index *idx, dom_node_id parent, dom_node_id child);

/* Sets attribute name=value on node. Setting "id"/"class" also adds the value to the
 * lookup indices (so getElementById/getByClass find the node; old keys are not pruned).
 * Invalid handle / NULL name => DOM_ERR_NULL_ARG; OOM => DOM_ERR_OOM. */
dom_status dom_set_attribute(dom_index *idx, dom_node_id node,
                             const char *name, const char *value);

/* Removes attribute name from node (no-op if absent). Like dom_set_attribute, the
 * id/class lookup indices are not pruned (a removed id may still resolve until the
 * next render) -- consistent with set's best-effort dynamic indexing. Invalid handle
 * / NULL name => DOM_ERR_NULL_ARG; backend failure => DOM_ERR_INTERNAL. */
dom_status dom_remove_attribute(dom_index *idx, dom_node_id node, const char *name);

/* Replaces node's children with the parsed HTML fragment (node as context element).
 * Old children are DETACHED (not freed), the parsed nodes are inserted, and the new
 * element subtree is indexed (queryable). Any <script> in the fragment is inert (never
 * executed; page_view hides it). Invalid handle => DOM_ERR_NULL_ARG; parse/OOM =>
 * DOM_ERR_OOM. */
dom_status dom_set_inner_html(dom_index *idx, dom_node_id node,
                              const char *html, size_t len);

/* Serializes node's CHILDREN back to HTML (the innerHTML getter). On DOM_OK *out
 * is a NUL-terminated heap buffer the CALLER frees (free()) and *out_len its
 * length (no children => an owned empty string). Uses a chain of fixed-size
 * blocks internally so there is no hard cap — OOM from malloc is the only limit.
 * Invalid handle / NULL out => DOM_ERR_NULL_ARG. */
dom_status dom_get_inner_html(const dom_index *idx, dom_node_id node,
                              char **out, size_t *out_len);

/* The backend node behind an ELEMENT handle, as an opaque pointer for trusted-side
 * modules in the same process (style resolution). NULL for a bad or non-element
 * handle. Valid until the next mutation of that node. */
const void *dom_native_node(const dom_index *idx, dom_node_id node);

/* The inverse: the handle of a native node of this index's document, registering it on
 * first sight (an innerHTML subtree has no handles until something asks). Registration
 * is not a tree change: dom_mutation_count does not move. DOM_NODE_NONE for NULL args,
 * a node kind the index never holds, or OOM. */
dom_node_id dom_handle_of_native(dom_index *idx, const void *native);

#endif /* FREEDOM_DOM_H */
