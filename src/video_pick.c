#include "video_pick.h"

#include <stddef.h>
#include <strings.h>

/* Only an absolute http(s) URL names a stream the decoder can fetch; anything else a script
 * stored in src ("[object Object]", blob:, javascript:) is not a video. */
int vpk_playable(const char *src) {
    if (src == NULL) return 0;
    size_t skip = strncasecmp(src, "https://", 8) == 0 ? 8
                : strncasecmp(src, "http://", 7) == 0 ? 7 : 0;
    return skip != 0 && src[skip] != '\0';
}

const char *vpk_first_video(const pv_view *v) {
    if (v == NULL) return NULL;
    size_t n = pv_count(v);
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(v, i);
        if (r != NULL && r->kind == PV_VIDEO && vpk_playable(r->src))
            return r->src;
    }
    return NULL;
}

int vpk_own_player(const pv_view *v) {
    size_t n = (v != NULL) ? pv_count(v) : 0;
    for (size_t i = 0; i < n; ++i) {
        const pv_run *r = pv_at(v, i);
        if (r != NULL && r->kind == PV_VIDEO && r->src != NULL && strncasecmp(r->src, "blob:", 5) == 0) return 1;
    }
    return 0;
}

const char *vpk_for_frame(const pv_view *frame_view, const char *frame_video, const char *top_video) {
    if (vpk_own_player(frame_view)) return NULL;
    const char *own = vpk_first_video(frame_view);
    if (own != NULL) return own;
    if (vpk_playable(frame_video)) return frame_video;
    return vpk_playable(top_video) ? top_video : NULL;
}
