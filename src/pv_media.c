/*
 * pv_media — replaced content and sheets in the builder: srcset, images, the page
 * stylesheet and native form controls.
 */

#define _POSIX_C_SOURCE 200809L

#include "page_view_internal.h"


/* Selects the best srcset candidate for a given viewport width. Returns the
 * URL span via *out / *out_len. Uses the "smallest image >= slot_width" strategy:
 * pick the first candidate whose width descriptor is >= slot_width, or fall
 * back to the largest image if none qualifies. Falls back to first candidate
 * when no width descriptors are present (density-only or bare URLs). */
void srcset_best_url(const lxb_char_t *srcset, size_t len,
                            int slot_width,
                            const char **out, size_t *out_len) {
    *out = NULL; *out_len = 0;
    if (srcset == NULL || len == 0) return;

    /* Collect all candidates: each is a pair of (url_start, url_len). */
    enum { MAX_CANDS = 16 };
    size_t ustart[MAX_CANDS], ulen[MAX_CANDS];
    int    uwidth[MAX_CANDS]; /* 0 = no width descriptor */
    int    nc = 0;

    size_t i = 0;
    while (i < len && nc < MAX_CANDS) {
        /* Skip leading whitespace and commas. */
        while (i < len && (srcset[i] == ' ' || srcset[i] == '\t'
                         || srcset[i] == ',' || srcset[i] == '\n'
                         || srcset[i] == '\r')) ++i;
        if (i >= len) break;

        /* Check for data: URL (comma is NOT a separator inside data:). */
        int is_data = (len - i >= 5 && srcset[i] == 'd');
        if (is_data) {
            if ((srcset[i+1]|32) != 'a' || (srcset[i+2]|32) != 't'
             || (srcset[i+3]|32) != 'a' || srcset[i+4] != ':')
                is_data = 0;
        }

        /* Scan to the end of this candidate: whitespace+comma for normal URLs,
         * whitespace (not comma) for data: URLs. */
        size_t start = i;
        while (i < len) {
            lxb_char_t c = srcset[i];
            if (c == ' ' || c == '\t' || c == '\n' || c == '\r') break;
            if (!is_data && c == ',') break;
            ++i;
        }
        size_t end = i;

        /* Skip whitespace trailing the URL to check for descriptor. */
        size_t desc_start = end;
        while (desc_start < len && (srcset[desc_start] == ' '
               || srcset[desc_start] == '\t')) ++desc_start;
        size_t desc_end = desc_start;
        while (desc_end < len && srcset[desc_end] != ' '
               && srcset[desc_end] != '\t' && srcset[desc_end] != ','
               && srcset[desc_end] != '\n' && srcset[desc_end] != '\r')
            ++desc_end;

        int w = 0;
        /* Check for width descriptor (e.g. "400w"). */
        if (desc_end > desc_start && srcset[desc_end - 1] == 'w') {
            for (size_t j = desc_start; j < desc_end - 1; ++j) {
                if (srcset[j] >= '0' && srcset[j] <= '9')
                    w = w * 10 + (srcset[j] - '0');
                else { w = 0; break; }
            }
        }

        if (end > start) {
            ustart[nc] = start;
            ulen[nc] = end - start;
            uwidth[nc] = w;
            nc++;
        }
    }

    if (nc == 0) return;

    /* Select best candidate: smallest >= slot_width, else largest. */
    int best = -1;
    int best_w = 0;
    for (int ci = 0; ci < nc; ++ci) {
        if (uwidth[ci] <= 0) continue; /* skip density-only */
        if (slot_width > 0 && uwidth[ci] >= slot_width) {
            if (best < 0 || uwidth[ci] < best_w) {
                best = ci;
                best_w = uwidth[ci];
            }
        } else if (best < 0 || uwidth[ci] > best_w) {
            best = ci;
            best_w = uwidth[ci];
        }
    }
    /* Fall back to first candidate if no width descriptor matched. */
    if (best < 0) best = 0;

    *out = (const char *)(srcset + ustart[best]);
    *out_len = ulen[best];
}

/* Parses a sizes attribute ("(max-width: 600px) 100vw, 50vw") and returns
 * the effective slot width in px for the given viewport width. Falls back
 * to 100vw (full viewport) on parse failure — matching browser behavior. */
int srcset_slot_width(const lxb_char_t *sizes, size_t slen,
                              int viewport_w) {
    if (sizes == NULL || slen == 0 || viewport_w <= 0) return viewport_w;
    /* v1: only handle the simple case "100vw" (no media conditions).
     * Full media-query evaluation is deferred. */
    size_t i = 0;
    /* Skip to the last segment (after the last comma) — the default. */
    int last_val = viewport_w;
    while (i < slen) {
        /* Advance to next segment. */
        size_t seg_start = i;
        while (i < slen && sizes[i] != ',') ++i;
        size_t seg_end = i;
        if (i < slen) ++i; /* skip comma */

        /* Find the length value in the segment. */
        size_t j = seg_start;
        while (j < seg_end && (sizes[j] == ' ' || sizes[j] == '\t')) ++j;
        int has_condition = 0;
        /* Check if segment starts with '(' — simple media condition detection. */
        if (j < seg_end && sizes[j] == '(') has_condition = 1;

        if (!has_condition) {
            /* This is the default value (no condition). */
            size_t k = j;
            int val = 0;
            while (k < seg_end) {
                if (sizes[k] >= '0' && sizes[k] <= '9')
                    val = val * 10 + (sizes[k] - '0');
                else if ((sizes[k]|32) == 'v' && k + 1 < seg_end
                         && (sizes[k+1]|32) == 'w') {
                    val = viewport_w * val / 100;
                    break;
                } else if (sizes[k] == 'p' && k + 1 < seg_end && sizes[k+1] == 'x')
                    break;
                ++k;
            }
            last_val = (val > 0) ? val : viewport_w;
        }
    }
    return (last_val > 0) ? last_val : viewport_w;
}

/* First candidate URL from a srcset attribute value — legacy fallback used
 * when no viewport-based best-candidate selection is needed (e.g. in contexts
 * where slot width is unknown). Kept for callers that do not have access to
 * viewport dimensions (data: inline detection, <picture> <source> scanning). */
void srcset_first_url(const lxb_char_t *srcset, size_t len,
                             const char **out, size_t *out_len) {
    *out = NULL;
    *out_len = 0;
    if (srcset == NULL) return;

    size_t i = 0;
    while (i < len && (srcset[i] == ' ' || srcset[i] == '\t' || srcset[i] == '\n'
                     || srcset[i] == '\r' || srcset[i] == ',')) ++i;
    if (i >= len) return;

    int is_data = (len - i >= 5)
        && (srcset[i]   == 'd' || srcset[i]   == 'D')
        && (srcset[i+1] == 'a' || srcset[i+1] == 'A')
        && (srcset[i+2] == 't' || srcset[i+2] == 'T')
        && (srcset[i+3] == 'a' || srcset[i+3] == 'A')
        && srcset[i+4]  == ':';

    size_t start = i;
    while (i < len) {
        lxb_char_t c = srcset[i];
        int is_ws = (c == ' ' || c == '\t' || c == '\n' || c == '\r');
        if (is_ws || (!is_data && c == ',')) break;
        ++i;
    }
    if (i > start) {
        *out = (const char *)(srcset + start);
        *out_len = i - start;
    }
}

lxb_dom_node_t *find_body(lxb_dom_node_t *root) {
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(n) == LXB_TAG_BODY) return n;
    }
    return NULL;
}

pv_root_els find_root_els(lxb_dom_node_t *root) {
    pv_root_els r = { { NULL, NULL } };
    for (lxb_dom_node_t *n = root; n != NULL; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t == LXB_TAG_HTML && r.el[0] == NULL) r.el[0] = lxb_dom_interface_element(n);
        if (t == LXB_TAG_BODY) { r.el[1] = lxb_dom_interface_element(n); break; }
    }
    return r;
}

/* css_media.root_style: <html>'s style attribute as a string. Heap (caller frees), or
 * NULL when there is none, which only costs the `rem` base it could have set. */
char *root_style_dup(const pv_root_els *roots) {
    size_t len = 0;
    const lxb_char_t *s;
    if (roots->el[0] == NULL) return NULL;
    s = lxb_dom_element_get_attribute(roots->el[0], (const lxb_char_t *)"style", 5, &len);
    if (s == NULL || len == 0 || len == (size_t)-1) return NULL;
    char *d = (char *)malloc(len + 1);
    if (d == NULL) return NULL;
    memcpy(d, s, len);
    d[len] = '\0';
    return d;
}

/* css_media.scope_match: answered by cch_element_matches, the same matcher the
 * cascade and querySelector use, so an attribute-scoped palette
 * (`[data-color-mode=dark][data-dark-theme=dark]`) applies iff the real root
 * carries those attributes (spec/css.md, "Root matcher"). */
int root_els_match(void *ctx, const css_sel *sel) {
    const pv_root_els *r = (const pv_root_els *)ctx;
    for (int k = 0; k < 2; ++k)
        if (r->el[k] != NULL && cch_element_matches(r->el[k], sel)) return 1;
    return 0;
}

/* Space-joined class attributes of the document's <html> and <body> elements: the
 * root scope css_parse_scoped gates custom-property collection with (a theme
 * palette keyed by `.theme-x` applies only when the class is really there).
 * Returns a heap string (caller frees) or NULL when neither carries a class —
 * NULL simply means class-scoped rules are skipped, fail-safe. */
char *collect_root_scope(lxb_dom_node_t *root) {
    const lxb_char_t *cls[2] = { NULL, NULL };
    size_t clen[2] = { 0, 0 };
    int slot = 0;
    for (lxb_dom_node_t *n = root; n != NULL && slot < 2; n = node_next(n, root)) {
        if (n->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(n);
        if (t != LXB_TAG_HTML && t != LXB_TAG_BODY) continue;
        cls[slot] = lxb_dom_element_get_attribute(lxb_dom_interface_element(n),
                                                  (const lxb_char_t *)"class", 5,
                                                  &clen[slot]);
        if (cls[slot] != NULL && clen[slot] > 0) ++slot;
        if (t == LXB_TAG_BODY) break;
    }
    if (clen[0] > SIZE_MAX - clen[1]) return NULL;
    size_t total = clen[0] + clen[1];
    if (total == 0 || total > SIZE_MAX - 2) return NULL;
    char *scope = (char *)malloc(total + 2);
    if (scope == NULL) return NULL;
    size_t o = 0;
    for (int k = 0; k < 2; ++k) {
        if (cls[k] == NULL || clen[k] == 0) continue;
        if (o > 0) scope[o++] = ' ';
        memcpy(scope + o, cls[k], clen[k]);
        o += clen[k];
    }
    scope[o] = '\0';
    return scope;
}

/* The page's parsed sheet: collects the CSS text and every other parse input and asks
 * the sheet cache for it (cache == NULL parses afresh). The cache replays root_els_match
 * against the live roots to decide a hit, so a class or attribute a script flips on
 * <html>/<body> (a theme switch) re-parses on its own. NULL on OOM of the handle; the caller treats that as "no author CSS". */
shc_sheet *acquire_page_sheet(lxb_dom_node_t *root, const char *extern_css,
                                     size_t extern_len, int prefers_dark, int viewport_w,
                                     shc_cache *cache) {
    size_t style_len = 0;
    char *style_text = collect_page_css(root, extern_css, extern_len, &style_len);
    /* @media gated against the user's color scheme (auto dark mode) and the render
     * viewport width, so a responsive page selects the same breakpoint Firefox does
     * at the paint width (0 => the normalized CSS_MEDIA_DEFAULT_WIDTH desktop). Only
     * the width query sees this; viewport UNITS still resolve against the normalized
     * desktop (no real geometry leaks into lengths). The live <html>/<body> class
     * list scopes custom-property collection, so a theme palette keyed by a class the
     * page actually carries applies and an inactive one never clobbers it. */
    int media_w = (viewport_w > 0) ? PV_VIEWPORT_W(viewport_w) : CSS_MEDIA_DEFAULT_WIDTH;
    pv_root_els roots = find_root_els(root);
    char *root_style = root_style_dup(&roots);
    css_media media = { prefers_dark ? 1 : 0, 0, media_w, root_els_match, &roots, root_style,
                        PV_VIEWPORT_H(viewport_w) };
    char *root_scope = collect_root_scope(root);
    shc_key key = { style_text, (style_text != NULL) ? style_len : 0, &media, root_scope };
    shc_stats before, after;
    shc_stats_get(cache, &before);
    struct timespec pt0, pt1;
    clock_gettime(CLOCK_MONOTONIC, &pt0);
    shc_sheet *sh = shc_acquire(cache, &key);
    clock_gettime(CLOCK_MONOTONIC, &pt1);
    if (getenv("FREEDOM_JS_PROFILE") != NULL) {
        shc_stats_get(cache, &after);
        fprintf(stderr, "pv-profile css-parse %.1f ms (%zu bytes)%s\n",
                (double)(pt1.tv_sec - pt0.tv_sec) * 1e3
                    + (double)(pt1.tv_nsec - pt0.tv_nsec) / 1e6,
                style_len, (after.hits != before.hits) ? " cached"
                    : (after.bypasses != before.bypasses) ? " not-retained" : "");
    }
    free(root_scope);
    free(root_style);
    free(style_text);
    return sh;
}

void forms_free(form_table *ft) {
    for (size_t i = 0; i < ft->count; ++i) free(ft->recs[i].action);
    free(ft->recs);
    ft->recs = NULL; ft->count = ft->cap = 0;
}

/* Case-insensitive ASCII equality of a NUL-terminated string against a literal. */
static int ascii_ieq(const char *s, const char *lit) {
    if (s == NULL) return 0;
    for (;; ++s, ++lit) {
        int a = (unsigned char)*s, b = (unsigned char)*lit;
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (a != b) return 0;
        if (a == '\0') return 1;
    }
}

/* Owned NUL-terminated copy of an attribute value, or NULL when the attribute is
 * absent. A present-but-empty attribute yields a "" string (distinguishable). */
char *attr_dup(lxb_dom_element_t *el, const char *name, size_t namelen) {
    size_t L = 0;
    const lxb_char_t *v =
        lxb_dom_element_get_attribute(el, (const lxb_char_t *)name, namelen, &L);
    if (v == NULL) return NULL;
    return dup_n((const char *)v, L);
}

/* Records a <form> element. Returns 0, or -1 on OOM. */
int forms_add(form_table *ft, const lxb_dom_node_t *node) {
    if (ft->count == ft->cap) {
        size_t nc = ft->cap ? ft->cap * 2 : 8;
        form_rec *g = (form_rec *)realloc(ft->recs, nc * sizeof *g);
        if (g == NULL) return -1;
        ft->recs = g; ft->cap = nc;
    }
    lxb_dom_element_t *el = lxb_dom_interface_element((lxb_dom_node_t *)node);
    char *method = attr_dup(el, "method", 6);
    int m = ascii_ieq(method, "post") ? PV_METHOD_POST : PV_METHOD_GET;
    free(method);

    form_rec *r = &ft->recs[ft->count++];
    r->node = node;
    r->action = attr_dup(el, "action", 6); /* may be NULL (submit to current doc) */
    r->method = m;
    return 0;
}

/* Index of the nearest enclosing recorded form, or -1 when the control has none. */
int form_for(const form_table *ft, const lxb_dom_node_t *n,
                    const lxb_dom_node_t *base) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL; p = p->parent) {
        if (p->type == LXB_DOM_NODE_TYPE_ELEMENT && node_tag(p) == LXB_TAG_FORM) {
            for (size_t i = 0; i < ft->count; ++i)
                if (ft->recs[i].node == p) return (int)i;
        }
        if (p == base) break;
    }
    return -1;
}

/* Nonzero if a descendant text node sits under a non-rendered element (a <style>
 * or <script> nested in the collected subtree -- with run_js the parser keeps
 * <script> nodes in the tree, so a flattened cell or a <button> label would
 * otherwise paint raw CSS/JS source as content, as google.com's markup showed). */
static int under_unrendered(const lxb_dom_node_t *n, const lxb_dom_node_t *el) {
    for (const lxb_dom_node_t *p = n->parent; p != NULL && p != el; p = p->parent) {
        if (p->type != LXB_DOM_NODE_TYPE_ELEMENT) continue;
        lxb_tag_id_t t = node_tag(p);
        if (t == LXB_TAG_SCRIPT || t == LXB_TAG_STYLE
            || t == LXB_TAG_HEAD || t == LXB_TAG_TITLE) return 1;
    }
    return 0;
}

/* Concatenates the descendant text of el into an owned NUL-terminated string (the
 * value of a <textarea> / the label of a <button> / a flattened table cell),
 * skipping text under non-rendered descendants. Never NULL on success. */
char *collect_text(const lxb_dom_node_t *el) {
    size_t cap = 0, len = 0;
    char *buf = NULL;
    for (lxb_dom_node_t *n = el->first_child; n != NULL; n = node_next(n, el)) {
        if (n->type != LXB_DOM_NODE_TYPE_TEXT) continue;
        if (under_unrendered(n, el)) continue;
        lxb_dom_text_t *txt = lxb_dom_interface_text(n);
        const char *raw = (const char *)txt->char_data.data.data;
        size_t rl = txt->char_data.data.length;
        if (raw == NULL || rl == 0) continue;
        if (len + rl + 1 > cap) {
            size_t nc = (len + rl + 1) * 2;
            char *g = (char *)realloc(buf, nc);
            if (g == NULL) { free(buf); return NULL; }
            buf = g; cap = nc;
        }
        memcpy(buf + len, raw, rl);
        len += rl;
    }
    if (buf == NULL) return dup_n("", 0);
    buf[len] = '\0';
    return buf;
}

pv_input_type classify_input(const char *type) {
    if (type == NULL) return PV_IN_TEXT; /* default input type is text */
    if (ascii_ieq(type, "hidden"))   return PV_IN_HIDDEN;
    if (ascii_ieq(type, "password")) return PV_IN_PASSWORD;
    if (ascii_ieq(type, "submit"))   return PV_IN_SUBMIT;
    if (ascii_ieq(type, "image"))    return PV_IN_SUBMIT; /* image button submits */
    if (ascii_ieq(type, "button"))   return PV_IN_BUTTON;
    if (ascii_ieq(type, "reset"))    return PV_IN_BUTTON;
    if (ascii_ieq(type, "checkbox")) return PV_IN_CHECKBOX;
    if (ascii_ieq(type, "radio"))    return PV_IN_RADIO;
    if (ascii_ieq(type, "range"))    return PV_IN_RANGE;
    return PV_IN_TEXT;
}

/* The non-negative integer of a field's size attribute, saturated at PV_CTL_MAX; 0 = none or
 * unusable (HTML 2.4.4.2, where zero falls back to the default too). */
int control_chars(lxb_dom_element_t *el, const char *name) {
    char *v = attr_dup(el, name, strlen(name));
    if (v == NULL) return 0;
    const char *p = v;
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == '\f') ++p;
    int n = 0;
    for (; *p >= '0' && *p <= '9' && n < PV_CTL_MAX; ++p) n = n * 10 + (*p - '0');
    free(v);
    return (n > PV_CTL_MAX) ? PV_CTL_MAX : n;
}

/* Fills owned label/name/value for a control element and its classified type,
 * plus the checked state (-1, 0, 1) and the pipe-separated options string for
 * <select>. Returns 0, or -1 on OOM (caller frees whatever is non-NULL). */
int describe_control(lxb_dom_element_t *el, lxb_tag_id_t tag,
                            const lxb_dom_node_t *node, pv_input_type *out_type,
                            char **out_label, char **out_name, char **out_value,
                            int *out_checked, char **out_select_opts) {
    *out_label = NULL; *out_name = NULL; *out_value = NULL;
    *out_checked = -1; *out_select_opts = NULL;
    *out_type = PV_IN_TEXT;

    if (tag == LXB_TAG_SELECT) {
        *out_type = PV_IN_SELECT;
        *out_name = attr_dup(el, "name", 4);
        /* Build pipe-separated "value||label||value||label" from <option> children */
        size_t opts_cap = 256, opts_len = 0;
        char *opts = (char *)malloc(opts_cap);
        if (opts == NULL) return -1;
        opts[0] = '\0';
        /* The displayed value of a closed select is the label of its selected
         * option: the LAST <option selected> in tree order, or -- with none --
         * the FIRST option. Captured while the option list is walked below. */
        char *first_label = NULL, *selected_label = NULL;
        for (lxb_dom_node_t *ch = node->first_child; ch != NULL; ch = ch->next) {
            if (ch->type != LXB_DOM_NODE_TYPE_ELEMENT || node_tag(ch) != LXB_TAG_OPTION)
                continue;
            lxb_dom_element_t *opt_el = lxb_dom_interface_element(ch);
            /* value attribute, or the option's text content */
            size_t vl = 0;
            const lxb_char_t *vattr =
                lxb_dom_element_get_attribute(opt_el, (const lxb_char_t *)"value", 5, &vl);
            char *opt_val = NULL;
            if (vattr != NULL && vl > 0) {
                opt_val = dup_n((const char *)vattr, vl);
            } else {
                opt_val = collect_text(ch);
            }
            if (opt_val == NULL) continue;
            char *opt_label = collect_text(ch);
            if (opt_label == NULL) { free(opt_val); continue; }
            if (first_label == NULL)
                first_label = dup_n(opt_label, strlen(opt_label));
            /* `selected` is a boolean attribute (present, no value), so presence
             * -- not a non-NULL value -- is what marks the option selected. */
            if (lxb_dom_element_has_attribute(
                    opt_el, (const lxb_char_t *)"selected", 8)) {
                free(selected_label);
                selected_label = dup_n(opt_label, strlen(opt_label));
            }
            size_t need = strlen(opt_val) + 2 + strlen(opt_label) + 2;
            if (opts_len + need >= opts_cap) {
                size_t ncap = opts_cap * 2;
                if (ncap < opts_len + need + 1) ncap = opts_len + need + 1;
                char *g = (char *)realloc(opts, ncap);
                if (g == NULL) { free(opt_val); free(opt_label); break; }
                opts = g; opts_cap = ncap;
            }
            size_t space = opts_cap - opts_len;
            if (space == 0) { free(opt_val); free(opt_label); continue; }
            int r = snprintf(opts + opts_len, space, "%s||%s||", opt_val, opt_label);
            if (r < 0 || (size_t)r >= space) { free(opt_val); free(opt_label); continue; }
            opts_len += (size_t)r;
            free(opt_val); free(opt_label);
        }
        /* Remove trailing || if present */
        if (opts_len >= 2 && memcmp(opts + opts_len - 2, "||", 2) == 0) {
            opts_len -= 2;
            opts[opts_len] = '\0';
        }
        *out_select_opts = opts;
        *out_label = dup_n("", 0);
        char *ph = attr_dup(el, "placeholder", 11);
        if (ph != NULL) { free(*out_label); *out_label = ph; }
        /* Display value = selected option's label (last selected, else first),
         * collapsed like all recolected text. Never the whole list concatenated. */
        char *chosen = (selected_label != NULL) ? selected_label : first_label;
        if (chosen != NULL) {
            char *collapsed = collapse_ws(chosen, strlen(chosen));
            *out_value = (collapsed != NULL) ? collapsed
                                             : dup_n(chosen, strlen(chosen));
        } else {
            *out_value = dup_n("", 0);
        }
        free(first_label);
        free(selected_label);
        if (*out_label == NULL || *out_value == NULL) return -1;
        return 0;
    }

    if (tag == LXB_TAG_TEXTAREA) {
        *out_type = PV_IN_TEXTAREA;
        *out_name = attr_dup(el, "name", 4);
        *out_value = collect_text(node);
        char *ph = attr_dup(el, "placeholder", 11);
        *out_label = (ph != NULL) ? ph : dup_n("", 0);
        if (*out_value == NULL || *out_label == NULL) return -1;
        return 0;
    }

    if (tag == LXB_TAG_BUTTON) {
        /* The button's face is its own content box (HTML Rendering 15.5.3), walked
         * like any element: no label is collected and none is invented. Only a
         * submit button gets a run -- the invisible proxy that lets a click inside
         * its box submit the form; button/reset are inert without JS. */
        char *type = attr_dup(el, "type", 4);
        *out_type = (ascii_ieq(type, "button") || ascii_ieq(type, "reset"))
                    ? PV_IN_BUTTON : PV_IN_SUBMIT_BOX; /* default type is submit */
        free(type);
        *out_name = attr_dup(el, "name", 4);
        *out_value = attr_dup(el, "value", 5);
        *out_label = dup_n("", 0);
        if (*out_label == NULL) return -1;
        return 0;
    }

    /* <input> */
    char *type = attr_dup(el, "type", 4);
    *out_type = classify_input(type);
    const int is_reset = (type != NULL && ascii_ieq(type, "reset"));
    free(type);
    *out_name = attr_dup(el, "name", 4);
    *out_value = attr_dup(el, "value", 5);
    /* checked attribute for checkbox/radio */
    if (*out_type == PV_IN_CHECKBOX || *out_type == PV_IN_RADIO) {
        /* A boolean attribute has no value, and get_attribute returns NULL for that:
         * presence is the question (HTML 2.4.2), so ask for presence. */
        *out_checked = lxb_dom_element_has_attribute(el, (const lxb_char_t *)"checked", 7) ? 1 : 0;
    }
    if (*out_type == PV_IN_RANGE) {
        /* Encode "min,max" as the label for the painter */
        size_t minl = 0, maxl = 0;
        const lxb_char_t *minattr = lxb_dom_element_get_attribute(el,
            (const lxb_char_t *)"min", 3, &minl);
        const lxb_char_t *maxattr = lxb_dom_element_get_attribute(el,
            (const lxb_char_t *)"max", 3, &maxl);
        char meta[64];
        int nw = snprintf(meta, sizeof meta, "%s,%s",
            (minattr && minl > 0) ? (const char *)minattr : "0",
            (maxattr && maxl > 0) ? (const char *)maxattr : "100");
        (void)nw;
        *out_label = dup_n(meta, strlen(meta));
    } else if (*out_type == PV_IN_SUBMIT || *out_type == PV_IN_BUTTON) {
        /* HTML 4.10.5.1.18-21: a present value attribute is the label even when empty;
         * only an absent one gets the default, and a plain button has none. */
        const char *def = (*out_type == PV_IN_SUBMIT) ? "Submit" : is_reset ? "Reset" : "";
        const char *lab = (*out_value != NULL) ? *out_value : def;
        *out_label = dup_n(lab, strlen(lab));
    } else {
        char *ph = attr_dup(el, "placeholder", 11);
        *out_label = (ph != NULL) ? ph : dup_n("", 0);
    }
    if (*out_label == NULL) return -1;
    return 0;
}
