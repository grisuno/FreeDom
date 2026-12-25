#include "video_controls.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static double place_on(const vcl_rect *line, double px);

static int finite4(double a, double b, double c, double d) {
    return isfinite(a) && isfinite(b) && isfinite(c) && isfinite(d);
}

static int in_rect(const vcl_rect *r, double px, double py) {
    return px >= r->x && px <= r->x + r->w && py >= r->y && py <= r->y + r->h;
}

/* The bar of height bh whose top left corner is (x, y). */
static void fill_bar(double x, double y, double w, double bh, vcl_geom *g) {
    g->bar = (vcl_rect){ x, y, w, bh };
    double btn = bh - 2.0 * (VCL_PAD / 2.0);
    g->play = (vcl_rect){ x + VCL_PAD / 2.0, g->bar.y + VCL_PAD / 2.0, btn, btn };
    double tx = g->play.x + g->play.w + VCL_PAD;
    double text_w = (w >= VCL_MIN_W + VCL_TEXT_W) ? VCL_TEXT_W : 0.0;
    double tw = (x + w - VCL_PAD - text_w) - tx;
    if (text_w > 0.0) tw -= VCL_PAD;
    if (tw < 1.0) tw = 1.0;
    g->track = (vcl_rect){ tx, g->bar.y + (bh - VCL_TRACK_H) / 2.0, tw, VCL_TRACK_H };
    g->hit_track = (vcl_rect){ tx, g->bar.y, tw, bh };
    g->text_x = x + w - VCL_PAD - text_w;
    g->text_y = g->bar.y + bh / 2.0 + 4.0;
}

int vcl_layout(double x, double y, double w, double h, vcl_geom *g) {
    if (g == NULL) return 0;
    memset(g, 0, sizeof *g);
    if (!finite4(x, y, w, h) || w < VCL_MIN_W || h < VCL_MIN_H) return 0;
    fill_bar(x, y + h - VCL_BAR_H, w, VCL_BAR_H, g);
    return 1;
}

int vcl_layout_audio(double x, double y, double w, double h, vcl_geom *g) {
    if (g == NULL) return 0;
    memset(g, 0, sizeof *g);
    if (!finite4(x, y, w, h) || w < VCL_MIN_W || h < VCL_AUDIO_MIN_H) return 0;
    double bh = h < VCL_BAR_H ? h : VCL_BAR_H;
    fill_bar(x, y + (h - bh) / 2.0, w, bh, g);
    g->bar.y = y;
    g->bar.h = h;
    return 1;
}

/* Moves the time label and the track's end left by w; 0 when the track cannot give that much. */
static int take_room(vcl_geom *g, double w) {
    if (g->track.w - w < VCL_TRACK_MIN) return 0;
    g->track.w -= w;
    g->hit_track.w -= w;
    g->text_x -= w;
    return 1;
}

void vcl_add_buttons(vcl_geom *g, int sound, int full) {
    if (g == NULL || g->bar.w <= 0.0 || g->play.w <= 0.0) return;
    const double btn = g->play.w, step = btn + VCL_PAD / 2.0;
    double right = g->bar.x + g->bar.w - VCL_PAD / 2.0;
    if (full && take_room(g, step)) {
        g->full = (vcl_rect){ right - btn, g->play.y, btn, btn };
        right -= step;
    }
    if (!sound || !take_room(g, step)) return;
    const int line = take_room(g, VCL_VOLUME_W + VCL_PAD);
    if (line) {
        g->volume = (vcl_rect){ right - VCL_PAD / 2.0 - VCL_VOLUME_W, g->track.y, VCL_VOLUME_W, VCL_TRACK_H };
        right -= VCL_VOLUME_W + VCL_PAD;
    }
    g->sound = (vcl_rect){ right - btn, g->play.y, btn, btn };
}

static double place_on(const vcl_rect *line, double px) {
    return vcl_clamp_frac(line->w > 0.0 ? (px - line->x) / line->w : 0.0);
}

double vcl_clamp_frac(double f) {
    if (!(f > 0.0)) return 0.0; /* NaN and negatives */
    return (f > 1.0) ? 1.0 : f;
}

vcl_hit_kind vcl_hit(const vcl_geom *g, const vcl_rect *video, double px, double py,
                     double *frac) {
    if (frac != NULL) *frac = 0.0;
    if (video == NULL || !isfinite(px) || !isfinite(py) || !in_rect(video, px, py))
        return VCL_HIT_NONE;
    if (g == NULL || g->bar.w <= 0.0 || !in_rect(&g->bar, px, py)) return VCL_HIT_TOGGLE;
    if (in_rect(&g->play, px, py)) return VCL_HIT_TOGGLE;
    if (in_rect(&g->hit_track, px, py)) {
        if (frac != NULL) *frac = place_on(&g->track, px);
        return VCL_HIT_SEEK;
    }
    if (g->full.w > 0.0 && in_rect(&g->full, px, py)) return VCL_HIT_FULL;
    if (g->sound.w > 0.0 && in_rect(&g->sound, px, py)) return VCL_HIT_MUTE;
    if (g->volume.w > 0.0 && px >= g->volume.x - VCL_PAD / 2.0 && px <= g->volume.x + g->volume.w + VCL_PAD / 2.0) {
        if (frac != NULL) *frac = place_on(&g->volume, px);
        return VCL_HIT_VOLUME;
    }
    return VCL_HIT_BAR;
}

double vcl_seg_duration(double d) {
    if (!(d > 0.0)) return 0.0; /* NaN, zero, negative */
    return (d > VCL_MAX_SEGMENT_S) ? VCL_MAX_SEGMENT_S : d; /* also +inf */
}

double vcl_total(const hls_playlist *pl) {
    double t = 0.0;
    if (pl == NULL || pl->segments == NULL) return 0.0;
    for (size_t i = 0; i < pl->count; ++i) t += vcl_seg_duration(pl->segments[i].duration);
    return isfinite(t) ? t : 0.0;
}

size_t vcl_segment_at(const hls_playlist *pl, double t, double *start) {
    if (start != NULL) *start = 0.0;
    if (pl == NULL || pl->segments == NULL || pl->count == 0) return 0;
    if (!(t > 0.0)) return 0;
    double acc = 0.0;
    for (size_t i = 0; i < pl->count; ++i) {
        double d = vcl_seg_duration(pl->segments[i].duration);
        if (t < acc + d || i + 1 == pl->count) {
            if (start != NULL) *start = acc;
            return i;
        }
        acc += d;
    }
    return 0; /* unreachable: the last iteration returns */
}

double vcl_segment_start(const hls_playlist *pl, size_t idx) {
    if (pl == NULL || pl->segments == NULL || pl->count == 0) return 0.0;
    if (idx >= pl->count) idx = pl->count - 1;
    double acc = 0.0;
    for (size_t i = 0; i < idx; ++i) acc += vcl_seg_duration(pl->segments[i].duration);
    return acc;
}

double vcl_position(double base_s, int64_t pts0_us, int64_t pts_us, double total) {
    if (!isfinite(total) || total < 0.0) total = 0.0;
    if (!isfinite(base_s) || base_s < 0.0) base_s = 0.0;
    double p = base_s;
    if (pts_us > pts0_us) p += ((double)pts_us - (double)pts0_us) / 1e6;
    if (!isfinite(p) || p > total) p = total;
    return p;
}

size_t vcl_format_time(double seconds, char *buf, size_t cap) {
    if (buf == NULL || cap == 0) return 0;
    buf[0] = '\0';
    if (!(seconds > 0.0)) seconds = 0.0;
    if (seconds > 359999.0) seconds = 359999.0; /* 99:59:59 */
    unsigned long s = (unsigned long)seconds;
    unsigned long h = s / 3600u, m = (s / 60u) % 60u, r = s % 60u;
    int n = (h > 0) ? snprintf(buf, cap, "%lu:%02lu:%02lu", h, m, r)
                    : snprintf(buf, cap, "%lu:%02lu", m, r);
    if (n < 0 || (size_t)n >= cap) {
        buf[0] = '\0';
        return 0;
    }
    return (size_t)n;
}
