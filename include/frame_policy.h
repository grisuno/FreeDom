#ifndef FREEDOM_FRAME_POLICY_H
#define FREEDOM_FRAME_POLICY_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * frame_policy (frp_) -- who may embed a document and what an embedded one may do (spec/frame_policy.md).
 * Pure; hostile input; no allocation.
 */

#include <stddef.h>

enum {
    FRP_SCRIPTS = 1u, FRP_SAME_ORIGIN = 2u, FRP_POPUPS = 4u, FRP_FORMS = 8u, FRP_TOP_NAV = 16u,
    FRP_ALL = 31u
};

/* hdrs: response lines ("name: value\n"), NULL = unknown = no restriction. csp: its policies (cspm_from_headers),
 * NULL = none. self: the document's origin; ancestors[0..n): the origins above it, up to the tab. */
int frp_embed_ok(const char *hdrs, const char *csp, const char *self, const char *const *ancestors, size_t n);

/* What a sandbox attribute keeps (FRP_*). tokens NULL = no attribute = FRP_ALL. */
unsigned frp_sandbox(const char *tokens, size_t n);

/* The same for the sandbox directives of a policy list; every one of them restricts. */
unsigned frp_sandbox_csp(const char *csp);

#endif /* FREEDOM_FRAME_POLICY_H */
