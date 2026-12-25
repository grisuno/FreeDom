#ifndef FREEDOM_CSS_CHAIN_H
#define FREEDOM_CSS_CHAIN_H

#include <lexbor/html/html.h>

#include "css.h"
#include "css_select.h"

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * css_chain — bridges the live (hostile, already-parsed) lexbor DOM to the pure
 * css/css_select engine: builds the bounded css_element chain for one element
 * (ancestors for descendant/child combinators, sibling context for the
 * structural pseudo-classes and the `+`/`~` combinators, attributes for [attr]
 * selectors) and resolves its author style through the cascade. Split out of
 * page_view (anti-monolith clause). Pure with respect to effects: reads the DOM,
 * allocates nothing, no I/O. See spec/css_chain.md.
 */

/* Bounds (anti-DoS; beyond each the context reads unknown/absent, fail closed):
 * ancestors carried for combinator matching, preceding siblings a `+`/`~` can reach
 * from the element or an ancestor, and the sibling-position walk cap. */
#define CCH_CHAIN_MAX 32
#define CCH_SIB_MAX   64
#define CCH_NTH_MAX   1024

/* Resolves the author presentation for one element from the document sheet plus
 * its own inline style= (inline wins; the css module does the cascade). The
 * element, its ancestor chain and its preceding-sibling context (all bounded)
 * become the selector match inputs, so descendant/child/adjacent/general
 * combinators, [attr] selectors and the structural pseudo-classes resolve
 * against the real DOM. sheet may be NULL (inline only). */
css_style cch_element_style(lxb_dom_element_t *el, const css_sheet *sheet);

/*
 * As cch_element_style, but supplying the element's INHERITED font-size in px
 * (its parent's computed value; <= 0 = unknown -> the CSS initial 16px).
 *
 * That value is what makes a font-relative length mean what the author wrote:
 * `width: 10em` is 320px on a 32px element and 80px on an 8px one. The caller
 * supplies it because only the caller walks the DOM top-down and can memoize
 * it -- resolving each ancestor from scratch here would be a full cascade per
 * level, per element. See spec/css_length.md section 8.5.
 */
css_style cch_element_style_fs(lxb_dom_element_t *el, const css_sheet *sheet,
                               double parent_font_size);

struct cvr_chain;
struct cvr_table;
/*
 * As cch_element_style_fs, plus the element's INHERITED custom properties
 * (`inherited`, its parent's chain, NULL = none) and, when own_out is non-NULL
 * (zeroed, caller frees with cvr_free), the element's OWN winning custom
 * properties -- what its children inherit. spec/css_vars.md, "Alcance por
 * elemento".
 */
css_style cch_element_style_vars(lxb_dom_element_t *el, const css_sheet *sheet,
                                 double parent_font_size,
                                 const struct cvr_chain *inherited,
                                 struct cvr_table *own_out);
/* A persistent root->element path shared by consecutive resolutions in ONE build over a document
 * that does not change meanwhile (spec/css_chain.md). cch_element_style_path is
 * cch_element_style_vars with the ancestor chain reused from the previous call instead of rebuilt;
 * the result is identical. pa == NULL (or a chain deeper than CCH_CHAIN_MAX) takes the uncached
 * route. The path must not outlive a DOM mutation: free it when the build ends. */
typedef struct cch_path cch_path;
cch_path *cch_path_new(void);
/* Rewrites a style="" text before it is parsed: a new text (freed by the path) or NULL to keep it. */
typedef char *(*cch_style_fn)(void *ctx, const char *style, size_t len, size_t *outlen);
void      cch_path_on_style(cch_path *p, cch_style_fn fn, void *ctx);
void cch_path_free(cch_path *pa);
css_style cch_element_style_path(cch_path *pa, lxb_dom_element_t *el, const css_sheet *sheet,
                                 double parent_font_size, const struct cvr_chain *inherited,
                                 const struct cmq_container *containers,
                                 struct cvr_table *own_out, int parent_line_scale);

/* Nonzero iff the parsed selector *sel matches element `el`, built against the
 * same bounded ancestor/sibling/attribute context as cch_element_style. This is
 * the single source of truth for selector matching: the DOM's querySelector and
 * the author-CSS cascade agree by construction. `sel` is a pre-parsed css_sel
 * (see csel_parse); NULL args return 0 (fail closed). */
int cch_element_matches(lxb_dom_element_t *el, const css_sel *sel);

/* Nonzero iff `el` matches ANY of sels[0..n). Equivalent to looping cch_element_matches, but
 * the element's own tag/id/class bits are computed ONCE and a selector that requires a feature
 * the element lacks (csel's subj_req) is rejected before the ancestor chain is built: on a
 * query that scans a whole document nearly every candidate dies there, so the scan no longer
 * pays O(depth) attribute captures per element. */
int cch_element_matches_any(lxb_dom_element_t *el, const css_sel *sels, size_t n);

/* As cch_element_matches_any, with :scope bound to `scope` (Element.querySelector/matches/closest);
 * NULL keeps the unscoped meaning, :root (spec/css_select.md). */
int cch_element_matches_any_in(lxb_dom_element_t *el, const css_sel *sels, size_t n,
                               lxb_dom_element_t *scope);

/* :target (spec/anchor.md 3c): records el (NULL = none) as the indicated element of the
 * document that owns doc_node. Per document, kept in the lexbor document's `user` slot (no
 * global state); every later selector match gives that element CSEL_STATE_TARGET. The
 * pointer is only ever COMPARED (a detached element is never freed while the document
 * lives). Returns 1 when the target changed, 0 when it was already el or doc_node is NULL. */
int cch_set_target(lxb_dom_node_t *doc_node, lxb_dom_element_t *el);

/* The document's dynamic state (spec/css_select.md "Estado dinamico"): what :hover, :active and
 * :focus* match. Elements are compared by pointer only. serial moves with every change. */
typedef struct cch_state {
    const void *target, *hover, *active, *focus;
    int         focus_visible;
    unsigned    serial;
} cch_state;

/* The CSEL_STATE_* bits *s gives element dom_node (css_has.c). */
unsigned cch_state_bits(const cch_state *s, const void *dom_node);

/* doc_node's state, created zeroed on the first call (it lives as long as the document). NULL on a
 * NULL node or OOM. */
cch_state *cch_state_of(lxb_dom_node_t *doc_node);

/* True when some rule of sheet could style the document differently in *now than in *was: an element
 * that gained or lost a state matches the compound that asks for it. Errs on the side of true; with no
 * sheet to ask, only a moved focus counts. */
int cch_state_matters(const css_sheet *sheet, const cch_state *was, const cch_state *now);

/* The style of el's ::before (CSS_PSEUDO_BEFORE) or ::after (CSS_PSEUDO_AFTER)
 * generated box (css_resolve_pseudo) against the same element context.
 * font_size is el's own COMPUTED font-size (the pseudo inherits it) and
 * inherited el's own custom-property chain (NULL = none); line_scale el's computed
 * line-height (css_style encoding, 0 = normal), which its `lh` lengths count. */
css_style cch_pseudo_style(lxb_dom_element_t *el, const css_sheet *sheet, int which,
                           double font_size, const struct cvr_chain *inherited, int line_scale);

#endif /* FREEDOM_CSS_CHAIN_H */
