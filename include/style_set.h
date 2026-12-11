#ifndef FREEDOM_STYLE_SET_H
#define FREEDOM_STYLE_SET_H
#ifdef __cplusplus
#error "Freedom is C11 only"
#endif

#include <stddef.h>

/* Which of the n <style> texts reach the cascade (spec/style_set.md). keep[i] = 0 when a LATER
 * text is byte-identical and text i has no @layer (the later copy dominates every declaration);
 * 1 otherwise. NULL/empty texts are kept. Returns the number kept; on table OOM every text is
 * kept. NULL txt/len/keep or n == 0 => 0, nothing written. Pure and reentrant. */
size_t sts_keep_mask(const char *const *txt, const size_t *len, size_t n, unsigned char *keep);

#endif /* FREEDOM_STYLE_SET_H */
