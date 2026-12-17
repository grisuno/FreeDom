/*
 * ext_msg -- routing table and wire format of WebExtension runtime messages
 * (spec/ext_background.md section 3). Pure.
 */
#include "ext_msg.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int kind_ok(char k) { return k != '\0' && strchr("mrxtRXopd", k) != NULL; }

int xm_parse(const char *d, size_t len, xm_parsed *out) {
    if (d == NULL || out == NULL || len < 5) return -1;
    if (!kind_ok(d[0]) || d[1] != '\t') return -1;
    size_t i = 2;
    uint64_t n = 0;
    size_t digits = 0;
    while (i < len && d[i] >= '0' && d[i] <= '9') {
        if (digits == 0 && d[i] == '0' && i + 1 < len && d[i + 1] != '\t') return -1;   /* no leading zeros */
        n = n * 10u + (uint64_t)(d[i] - '0');
        if (++digits > 16 || n > XM_MAX_ID) return -1;
        ++i;
    }
    if (digits == 0 || i >= len || d[i] != '\t') return -1;
    ++i;
    size_t jl = len - i;
    if (jl == 0 || jl > XM_MAX_MSG + 32u) return -1;
    out->kind = d[0];
    out->n = n;
    out->json = d + i;
    out->json_len = jl;
    return 0;
}

size_t xm_format(char kind, uint64_t n, const char *json, size_t jl, char *out, size_t cap) {
    if (!kind_ok(kind) || n > XM_MAX_ID || json == NULL || jl == 0 || jl > XM_MAX_MSG + 32u
        || out == NULL || cap == 0)
        return 0;
    int h = snprintf(out, cap, "%c\t%llu\t", kind, (unsigned long long)n);
    if (h < 0 || (size_t)h >= cap || jl >= cap - (size_t)h) { out[0] = '\0'; return 0; }
    memcpy(out + h, json, jl);
    out[(size_t)h + jl] = '\0';
    return (size_t)h + jl;
}

void xm_init(xm_router *x) {
    if (x != NULL) memset(x, 0, sizeof *x);
}

uint64_t xm_open(xm_router *x, xm_dir dir, uint32_t from_uid, uint32_t to_uid, uint64_t local,
                 uint16_t ext) {
    if (x == NULL || local > XM_MAX_ID) return 0;
    if (dir == XM_TO_BG) { if (to_uid != XM_BG_UID || from_uid == XM_BG_UID) return 0; }
    else if (dir == XM_TO_TAB) { if (to_uid == XM_BG_UID || from_uid != XM_BG_UID) return 0; }
    else return 0;
    for (size_t i = 0; i < XM_MAX_PENDING; ++i) {
        if (x->r[i].id != 0) continue;
        if (x->next >= XM_MAX_ID) return 0;
        xm_req *q = &x->r[i];
        q->id = ++x->next;
        q->local = local;
        q->from_uid = from_uid;
        q->to_uid = to_uid;
        q->ext = ext;
        q->dir = (uint8_t)dir;
        return q->id;
    }
    return 0;
}

int xm_close(xm_router *x, uint64_t id, uint32_t replier_uid, uint16_t ext, xm_req *out) {
    if (x == NULL || id == 0) return -1;
    for (size_t i = 0; i < XM_MAX_PENDING; ++i) {
        xm_req *q = &x->r[i];
        if (q->id != id) continue;
        if (q->to_uid != replier_uid || q->ext != ext) return -1;
        if (out != NULL) *out = *q;
        memset(q, 0, sizeof *q);
        return 0;
    }
    return -1;
}

static size_t drop_where(xm_router *x, int bg, uint32_t uid, uint16_t ext, xm_req *out, size_t cap) {
    if (x == NULL) return 0;
    size_t k = 0;
    for (size_t i = 0; i < XM_MAX_PORTS; ++i) {
        xm_port *p = &x->p[i];
        if (p->id == 0 || (bg ? p->ext != ext : p->uid != uid)) continue;
        if (out != NULL && k < cap)
            out[k++] = (xm_req){ p->bgkey, p->local, bg ? XM_BG_UID : p->uid, bg ? p->uid : XM_BG_UID, p->ext, XM_PORT };
        memset(p, 0, sizeof *p);
    }
    for (size_t i = 0; i < XM_MAX_PENDING; ++i) {
        xm_req *q = &x->r[i];
        if (q->id == 0) continue;
        int asked = bg ? (q->from_uid == XM_BG_UID && q->ext == ext) : (q->from_uid == uid);
        int owes  = bg ? (q->to_uid == XM_BG_UID && q->ext == ext) : (q->to_uid == uid);
        if (!asked && !owes) continue;
        if (owes && !asked && out != NULL && k < cap) out[k++] = *q;
        memset(q, 0, sizeof *q);
    }
    return k;
}

size_t xm_gone(xm_router *x, uint32_t uid, xm_req *out, size_t cap) {
    if (uid == XM_BG_UID) return 0;
    return drop_where(x, 0, uid, 0, out, cap);
}

size_t xm_bg_gone(xm_router *x, uint16_t ext, xm_req *out, size_t cap) {
    return drop_where(x, 1, 0, ext, out, cap);
}

size_t xm_ports_live(const xm_router *x) {
    if (x == NULL) return 0;
    size_t k = 0;
    for (size_t i = 0; i < XM_MAX_PORTS; ++i) k += (x->p[i].id != 0);
    return k;
}

static xm_port *port_of_window(xm_router *x, uint32_t uid, uint16_t ext, uint64_t local) {
    for (size_t i = 0; i < XM_MAX_PORTS; ++i)
        if (x->p[i].id != 0 && x->p[i].uid == uid && x->p[i].ext == ext && x->p[i].local == local) return &x->p[i];
    return NULL;
}

static xm_port *port_of_bg(xm_router *x, uint16_t ext, uint64_t key) {
    for (size_t i = 0; i < XM_MAX_PORTS; ++i)
        if (x->p[i].id != 0 && x->p[i].bgkey == key && x->p[i].ext == ext) return &x->p[i];
    return NULL;
}

static xm_port *free_port(xm_router *x) {
    for (size_t i = 0; i < XM_MAX_PORTS; ++i) if (x->p[i].id == 0) return &x->p[i];
    return NULL;
}

/* "<tabId>\t<rest>": the tab (0 = malformed) and where rest starts. */
static uint64_t tab_prefix(const char *j, size_t jl, size_t *rest) {
    size_t i = 0;
    uint64_t tab = 0;
    while (i < jl && i < 11 && j[i] >= '0' && j[i] <= '9') tab = tab * 10u + (uint64_t)(j[i++] - '0');
    if (i == 0 || i >= jl || j[i] != '\t' || tab > 0xffffffffull || jl - i - 1 == 0) return 0;
    *rest = i + 1;
    return tab;
}

size_t xm_live(const xm_router *x) {
    if (x == NULL) return 0;
    size_t k = 0;
    for (size_t i = 0; i < XM_MAX_PENDING; ++i) k += (x->r[i].id != 0);
    return k;
}

/* --- routing steps --- */

static int deliver(xm_delivery *o, int to_bg, uint32_t uid, uint16_t ext, char kind, uint64_t n,
                   const char *a, size_t al, const char *b, size_t bl) {
    memset(o, 0, sizeof *o);
    size_t need = 32 + al + (b != NULL ? bl + 1 : 0);
    if (al > XM_MAX_MSG * 2 || bl > XM_MAX_MSG + 64u) return 0;
    char *p = (char *)malloc(need);
    if (p == NULL) return 0;
    int h = snprintf(p, 32, "%c\t%llu\t", kind, (unsigned long long)n);
    if (h < 0 || h >= 32) { free(p); return 0; }
    size_t k = (size_t)h;
    memcpy(p + k, a, al);
    k += al;
    if (b != NULL) { p[k++] = '\t'; memcpy(p + k, b, bl); k += bl; }
    p[k] = '\0';
    o->to_bg = to_bg; o->uid = uid; o->ext = ext; o->data = p; o->len = k;
    return 1;
}

/* JSON string of s (bounded: URLs), quotes included. */
static size_t json_str(const char *s, char *out, size_t cap) {
    static const char hex[] = "0123456789abcdef";
    size_t k = 0;
    if (cap < 3) return 0;
    out[k++] = '"';
    for (const unsigned char *u = (const unsigned char *)(s != NULL ? s : ""); *u; ++u) {
        if (k + 8 >= cap) return 0;
        if (*u == '"' || *u == '\\') { out[k++] = '\\'; out[k++] = (char)*u; }
        else if (*u < 0x20 || *u == 0x7f) {
            out[k++] = '\\'; out[k++] = 'u'; out[k++] = '0'; out[k++] = '0';
            out[k++] = hex[*u >> 4]; out[k++] = hex[*u & 15];
        } else out[k++] = (char)*u;
    }
    out[k++] = '"';
    out[k] = '\0';
    return k;
}

#define XM_URL_JSON 8300   /* two URLs of <= 2048 bytes, escaped */

/* The sender as the parent knows it, as JSON; 0 when it does not fit. */
static size_t sender_json(const xm_sender *s, char *out, size_t cap) {
    char u[XM_URL_JSON / 2], tu[XM_URL_JSON / 2];
    if (json_str(s->url, u, sizeof u) == 0) return 0;
    if (s->tab_uid == 0) {   /* no tab: the sender is only its URL (Chrome, an action popup) */
        int pl = snprintf(out, cap, "{\"url\":%s}", u);
        return (pl < 0 || (size_t)pl >= cap) ? 0 : (size_t)pl;
    }
    if (json_str(s->tab_url, tu, sizeof tu) == 0) return 0;
    int sl = snprintf(out, cap, "{\"url\":%s,\"tab\":{\"id\":%lu,\"url\":%s},\"frameId\":%d}",
                      u, (unsigned long)s->tab_uid, tu, s->frame_id < 0 ? 0 : s->frame_id);
    return (sl < 0 || (size_t)sl >= cap) ? 0 : (size_t)sl;
}

int xm_from_window(xm_router *x, const xm_sender *s, uint16_t ext, const char *d, size_t len,
                   xm_delivery *out) {
    xm_parsed m;
    if (x == NULL || s == NULL || out == NULL || s->uid == XM_BG_UID || xm_parse(d, len, &m) != 0) return 0;
    memset(out, 0, sizeof *out);
    if (m.json_len > XM_MAX_MSG) return 0;
    if (m.kind == 'm') {
        uint64_t id = xm_open(x, XM_TO_BG, s->uid, XM_BG_UID, m.n, ext);
        if (id == 0) return deliver(out, 0, s->uid, ext, 'x', m.n, "0", 1, NULL, 0);
        char snd[XM_URL_JSON + 96];
        size_t sl = sender_json(s, snd, sizeof snd);
        if (sl == 0) {
            (void)xm_close(x, id, XM_BG_UID, ext, NULL);
            return deliver(out, 0, s->uid, ext, 'x', m.n, "0", 1, NULL, 0);
        }
        return deliver(out, 1, XM_BG_UID, ext, 'm', id, snd, sl, m.json, m.json_len);
    }
    if (m.kind == 'o') {
        /* names from XM_BG_KEY_BASE up are the parent's, for ports a background opens */
        if (m.n >= XM_BG_KEY_BASE || port_of_window(x, s->uid, ext, m.n) != NULL) return 0;
        char snd[XM_URL_JSON + 96];
        size_t sl = sender_json(s, snd, sizeof snd);
        xm_port *p = sl != 0 ? free_port(x) : NULL;
        if (p == NULL || x->next >= XM_BG_KEY_BASE - 1u) return deliver(out, 0, s->uid, ext, 'd', m.n, "0", 1, NULL, 0);
        ++x->next;
        *p = (xm_port){ x->next, m.n, x->next, s->uid, ext };
        return deliver(out, 1, XM_BG_UID, ext, 'o', p->bgkey, snd, sl, m.json, m.json_len);
    }
    if (m.kind == 'p' || m.kind == 'd') {
        xm_port *p = port_of_window(x, s->uid, ext, m.n);
        if (p == NULL) return 0;
        uint64_t id = p->bgkey;
        if (m.kind == 'd') { memset(p, 0, sizeof *p); return deliver(out, 1, XM_BG_UID, ext, 'd', id, "0", 1, NULL, 0); }
        return deliver(out, 1, XM_BG_UID, ext, 'p', id, m.json, m.json_len, NULL, 0);
    }
    if (m.kind == 'R' || m.kind == 'X') {
        xm_req q;
        if (xm_close(x, m.n, s->uid, ext, &q) != 0 || q.dir != XM_TO_TAB) return 0;
        return deliver(out, 1, XM_BG_UID, ext, m.kind == 'R' ? 'r' : 'x', q.local, m.json, m.json_len, NULL, 0);
    }
    return 0;
}

int xm_from_bg(xm_router *x, uint16_t ext, const char *d, size_t len, xm_delivery *out) {
    xm_parsed m;
    if (x == NULL || out == NULL || xm_parse(d, len, &m) != 0) return 0;
    memset(out, 0, sizeof *out);
    if (m.kind == 'r' || m.kind == 'x') {
        if (m.json_len > XM_MAX_MSG) return 0;
        xm_req q;
        if (xm_close(x, m.n, XM_BG_UID, ext, &q) != 0 || q.dir != XM_TO_BG) return 0;
        return deliver(out, 0, q.from_uid, ext, m.kind, q.local, m.json, m.json_len, NULL, 0);
    }
    if (m.kind == 'p' || m.kind == 'd') {
        if (m.json_len > XM_MAX_MSG) return 0;
        xm_port *p = port_of_bg(x, ext, m.n);
        if (p == NULL) return 0;
        uint32_t uid = p->uid;
        uint64_t local = p->local;
        if (m.kind == 'd') { memset(p, 0, sizeof *p); return deliver(out, 0, uid, ext, 'd', local, "0", 1, NULL, 0); }
        return deliver(out, 0, uid, ext, 'p', local, m.json, m.json_len, NULL, 0);
    }
    if (m.kind == 't') {
        /* json = "<tabId>\t<json>" */
        size_t i = 0;
        uint64_t tab = tab_prefix(m.json, m.json_len, &i);
        if (tab == 0 || m.json_len - i > XM_MAX_MSG) return deliver(out, 1, XM_BG_UID, ext, 'x', m.n, "0", 1, NULL, 0);
        uint64_t id = xm_open(x, XM_TO_TAB, XM_BG_UID, (uint32_t)tab, m.n, ext);
        if (id == 0) return deliver(out, 1, XM_BG_UID, ext, 'x', m.n, "0", 1, NULL, 0);
        return deliver(out, 0, (uint32_t)tab, ext, 't', id, m.json + i, m.json_len - i, NULL, 0);
    }
    if (m.kind == 'o') {
        /* tabs.connect: json = "<tabId>\t<name JSON>", the key is the background's own name */
        if (m.n < XM_BG_KEY_BASE || port_of_bg(x, ext, m.n) != NULL) return 0;
        size_t i = 0;
        uint64_t tab = tab_prefix(m.json, m.json_len, &i);
        xm_port *p = (tab != 0 && m.json_len - i <= XM_MAX_MSG) ? free_port(x) : NULL;
        if (p == NULL || x->next >= XM_BG_KEY_BASE - 1u) return deliver(out, 1, XM_BG_UID, ext, 'd', m.n, "0", 1, NULL, 0);
        ++x->next;
        *p = (xm_port){ x->next, XM_BG_KEY_BASE + x->next, m.n, (uint32_t)tab, ext };
        return deliver(out, 0, p->uid, ext, 'o', p->local, "{}", 2, m.json + i, m.json_len - i);
    }
    return 0;
}

int xm_notice(const xm_req *q, xm_delivery *out) {
    if (q == NULL || out == NULL || q->id == 0) return 0;
    if (q->dir == XM_PORT) {
        int bg = q->to_uid == XM_BG_UID;
        return deliver(out, bg, q->to_uid, q->ext, 'd', bg ? q->id : q->local, "0", 1, NULL, 0);
    }
    return deliver(out, q->from_uid == XM_BG_UID, q->from_uid, q->ext, 'x', q->local, "0", 1, NULL, 0);
}

void xm_delivery_free(xm_delivery *d) {
    if (d == NULL) return;
    free(d->data);
    memset(d, 0, sizeof *d);
}
