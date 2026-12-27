/* idle_lock -- see include/idle_lock.h. */
#include "idle_lock.h"

#include <stddef.h>

#define MS_PER_MIN 60000u

int ilk_minutes(long asked) {
    static const int OFFERED[] = { 0, 1, 5, 15, 60 };
    for (size_t i = 0; i < sizeof OFFERED / sizeof OFFERED[0]; ++i)
        if (asked == OFFERED[i]) return OFFERED[i];
    return ILK_DEFAULT_MIN;
}

int ilk_wait_ms(uint64_t now, uint64_t used, int minutes) {
    int m = ilk_minutes(minutes);
    if (m == 0) return -1;
    uint64_t limit = (uint64_t)m * MS_PER_MIN, idle = now > used ? now - used : 0;
    return idle >= limit ? 0 : (int)(limit - idle);
}
