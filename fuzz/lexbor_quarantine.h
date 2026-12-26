#ifndef FREEDOM_FUZZ_LEXBOR_QUARANTINE_H
#define FREEDOM_FUZZ_LEXBOR_QUARANTINE_H

/*
 * Lexbor keeps its nodes and strings in pools of its own and hands a freed one out again, so AddressSanitizer
 * sees nothing wrong in a node used after lxb_dom_node_destroy. These take the place of the library's two frees
 * (it calls them through its PLT): the piece is poisoned and never recycled; its pool goes with the document.
 * For one source of a harness linked against the shared library.
 */

#include <lexbor/core/dobject.h>
#include <lexbor/core/mraw.h>
#include <sanitizer/asan_interface.h>

__attribute__((visibility("default"))) void *lexbor_mraw_free(lexbor_mraw_t *mraw, void *data) {
    (void)mraw;
    if (data != NULL) ASAN_POISON_MEMORY_REGION(data, lexbor_mraw_data_size(data));
    return NULL;
}

__attribute__((visibility("default"))) void *lexbor_dobject_free(lexbor_dobject_t *dobject, void *data) {
    if (dobject != NULL && data != NULL) ASAN_POISON_MEMORY_REGION(data, dobject->struct_size);
    return NULL;
}

#endif /* FREEDOM_FUZZ_LEXBOR_QUARANTINE_H */
