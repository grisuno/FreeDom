#ifndef FREEDOM_VIEW_CHECK_H
#define FREEDOM_VIEW_CHECK_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * view_check (vck_) -- the ids that link the records of a view: which box a run is in, which box a
 * box is in, which container a container is an item of. The layout walks those links without asking
 * again, so they are settled once, where the view arrives. Pure. Contract: spec/ipc_codec.md.
 */

#include "page_view.h"

/* Turns every link to a record that does not exist into "none" and checks that no box and no container
 * is its own ancestor. 0; -1 when one is (or memory ran out): the view must be dropped whole. */
int vck_links(pv_view *v);

#endif /* FREEDOM_VIEW_CHECK_H */
