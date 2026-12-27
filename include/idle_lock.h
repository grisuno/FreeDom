#ifndef FREEDOM_IDLE_LOCK_H
#define FREEDOM_IDLE_LOCK_H
#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif
/* idle_lock (ilk_) -- when an unused window locks itself (spec/profile.md 7). Pure. */
#include <stdint.h>

#define ILK_DEFAULT_MIN 15

/* The delays the settings offer, in minutes; 0 = never. Any other value reads as the default. */
int ilk_minutes(long asked);

/* Milliseconds until the window locks: 0 = now, -1 = never. used: when the user last did
 * something. A clock that went back counts as just used. */
int ilk_wait_ms(uint64_t now, uint64_t used, int minutes);

#endif /* FREEDOM_IDLE_LOCK_H */
