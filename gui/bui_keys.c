/*
 * bui_keys — clipboard (wl_data_device), keyboard input through xkbcommon and the find
 * bar control (spec/find_text.md).
 */

#define _GNU_SOURCE

#include "bui_shared.h"

static void fip_type(browser_window *w, const char *s, size_t n);


/* --- clipboard (wl_data_device) --- */
#define COPY_PNG "image/png"

/* True for a mime type that carries plain UTF-8/Latin text we can paste. */
static int mime_is_text(const char *mime) {
    if (mime == NULL) return 0;
    return strncmp(mime, "text/plain", 10) == 0 ||
           strcmp(mime, "UTF8_STRING") == 0 ||
           strcmp(mime, "TEXT") == 0 ||
           strcmp(mime, "STRING") == 0;
}

/* A mime type advertised by the incoming offer. Remember the best text mime so paste
 * requests exactly what the source provides (preferring an explicit UTF-8 variant). */
static void data_offer_mime(void *data, struct wl_data_offer *offer, const char *mime) {
    browser_window *w = (browser_window *)data;
    if (offer != w->incoming_offer || !mime_is_text(mime)) return;
    w->incoming_offer_has_text = 1;
    int prefer = (strstr(mime, "utf-8") != NULL || strstr(mime, "UTF-8") != NULL);
    if (w->incoming_mime[0] == '\0' || prefer)
        snprintf(w->incoming_mime, sizeof w->incoming_mime, "%s", mime);
}
static void data_offer_source_actions(void *d, struct wl_data_offer *o, uint32_t a) {
    (void)d; (void)o; (void)a;
}
static void data_offer_action(void *d, struct wl_data_offer *o, uint32_t a) {
    (void)d; (void)o; (void)a;
}
static const struct wl_data_offer_listener data_offer_listener = {
    .offer = data_offer_mime,
    .source_actions = data_offer_source_actions,
    .action = data_offer_action,
};

/* A new offer is being introduced: start scanning its mime types. */
static void data_device_data_offer(void *data, struct wl_data_device *dev,
                                   struct wl_data_offer *offer) {
    (void)dev;
    browser_window *w = (browser_window *)data;
    w->incoming_offer = offer;
    w->incoming_offer_has_text = 0;
    w->incoming_mime[0] = '\0';
    wl_data_offer_add_listener(offer, &data_offer_listener, w);
}

/* The clipboard selection changed. Commit the new offer (or NULL when the clipboard
 * was cleared), destroying any previous one we held. */
static void data_device_selection(void *data, struct wl_data_device *dev,
                                  struct wl_data_offer *offer) {
    (void)dev;
    browser_window *w = (browser_window *)data;
    if (w->selection_offer != NULL && w->selection_offer != offer)
        wl_data_offer_destroy(w->selection_offer);
    if (offer == NULL) {
        w->selection_offer = NULL;
        w->selection_offer_has_text = 0;
        w->sel_mime[0] = '\0';
        return;
    }
    w->selection_offer = offer;
    w->selection_offer_has_text = (offer == w->incoming_offer) ? w->incoming_offer_has_text : 0;
    snprintf(w->sel_mime, sizeof w->sel_mime, "%s",
             (offer == w->incoming_offer && w->incoming_mime[0]) ? w->incoming_mime : "text/plain");
}

/* Drag-and-drop events: not supported (the data device is clipboard-only). */
static void data_device_enter(void *d, struct wl_data_device *dev, uint32_t serial,
                              struct wl_surface *s, wl_fixed_t x, wl_fixed_t y,
                              struct wl_data_offer *o) {
    (void)d; (void)dev; (void)serial; (void)s; (void)x; (void)y; (void)o;
}
static void data_device_leave(void *d, struct wl_data_device *dev) { (void)d; (void)dev; }
static void data_device_motion(void *d, struct wl_data_device *dev, uint32_t t,
                               wl_fixed_t x, wl_fixed_t y) {
    (void)d; (void)dev; (void)t; (void)x; (void)y;
}
static void data_device_drop(void *d, struct wl_data_device *dev) { (void)d; (void)dev; }
const struct wl_data_device_listener data_device_listener = {
    .data_offer = data_device_data_offer,
    .enter = data_device_enter,
    .leave = data_device_leave,
    .motion = data_device_motion,
    .drop = data_device_drop,
    .selection = data_device_selection,
};

/* Another client now owns our copied text: drop our source. */
static void data_source_cancelled(void *data, struct wl_data_source *src) {
    browser_window *w = (browser_window *)data;
    if (src == w->copy_source) w->copy_source = NULL;
    wl_data_source_destroy(src);
}
typedef struct paste_job { int fd; size_t len; char bytes[]; } paste_job;

static void *paste_write(void *arg) {
    paste_job *j = (paste_job *)arg;
    for (size_t off = 0; off < j->len; ) {
        ssize_t n = write(j->fd, j->bytes + off, j->len - off);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;       /* SIGPIPE is ignored process-wide; a closed reader ends it */
        off += (size_t)n;
    }
    close(j->fd);
    free(j);
    return NULL;
}

/* A paster asked for what was copied. It reads at its own pace, so the pipe is filled from a thread
 * with its own copy: a program that asks and never reads cannot stop the window. */
static void data_source_send(void *data, struct wl_data_source *src,
                             const char *mime, int32_t fd) {
    (void)src;
    browser_window *w = (browser_window *)data;
    int png = mime != NULL && strcmp(mime, COPY_PNG) == 0;
    const char *t = png ? w->copy_png : w->copy_text;
    size_t len = t == NULL ? 0 : png ? w->copy_png_len : strlen(t);
    paste_job *j = len <= SIZE_MAX - sizeof *j ? (paste_job *)malloc(sizeof *j + len) : NULL;
    if (j == NULL) { close(fd); return; }
    j->fd = fd;
    j->len = len;
    if (len > 0) memcpy(j->bytes, t, len);
    pthread_t th;
    if (pthread_create(&th, NULL, paste_write, j) == 0) { pthread_detach(th); return; }
    close(fd);
    free(j);
}
static void data_source_target(void *d, struct wl_data_source *s, const char *m) {
    (void)d; (void)s; (void)m;
}
static const struct wl_data_source_listener data_source_listener = {
    .target = data_source_target,
    .send = data_source_send,
    .cancelled = data_source_cancelled,
};

static void drop_copied_image(browser_window *w) {
    free(w->copy_png);
    w->copy_png = NULL;
    w->copy_png_len = 0;
}

/* Offers what copy_text or copy_png holds as the clipboard's content. */
static void offer_copy(browser_window *w) {
    if (w->copy_source != NULL) wl_data_source_destroy(w->copy_source);
    w->copy_source = wl_data_device_manager_create_data_source(w->data_device_manager);
    if (w->copy_source == NULL) return;
    wl_data_source_add_listener(w->copy_source, &data_source_listener, w);
    if (w->copy_png != NULL) wl_data_source_offer(w->copy_source, COPY_PNG);
    if (w->copy_text != NULL) {
        wl_data_source_offer(w->copy_source, "text/plain;charset=utf-8");
        wl_data_source_offer(w->copy_source, "text/plain");
    }
    wl_data_device_set_selection(w->data_device, w->copy_source, w->last_serial);
}

/* Formats the entire Freebug console buffer and places it on the Wayland clipboard,
 * so the user can paste the developer console output elsewhere. The format matches
 * print_console in freedom.c. Called from the Copy button in the Freebug header. */
void freebug_copy_console(browser_window *w) {
    freebug_window *fb = w->freebug;
    if (fb != NULL) fb->copy_ts = now_ms();
    if (fb != NULL) fb->copy_status = 0;
    if (w->data_device == NULL || w->data_device_manager == NULL) {
        if (fb != NULL) fb->copy_status = 1; /* red: no clipboard */
        return;
    }
    if (fb != NULL) fb->copy_status = 2; /* green: OK */
    if (fb != NULL && fbp_is_pane(fb->tab)) {
        /* A panel copies its own text, not the console transcript. */
        const char *pt = fb->pane_text[fb->tab];
        char *pbuf = strdup(pt != NULL ? pt : "");
        if (pbuf == NULL) return;
        free(w->copy_text);
        w->copy_text = pbuf;
        drop_copied_image(w);
        goto offer;
    }
    size_t n = con_count(w);
    size_t est = 128;
    for (size_t i = 0; i < n; ++i) {
        const fb_entry *e = con_at(w, i);
        est += e->len + 96;
    }
    if (est > 4u * 1024u * 1024u) est = 4u * 1024u * 1024u;
    char *buf = (char *)malloc(est);
    if (buf == NULL) return;
    size_t pos = 0;
    int rem = (int)est;
    int m = snprintf(buf + pos, (size_t)rem > 0 ? (size_t)rem : 0,
                     "=== Freebug console (%zu) ===\n", n);
    if (m > 0 && m < rem) { pos += (size_t)m; rem -= m; }
    for (size_t i = 0; i < n && rem > 0; ++i) {
        const fb_entry *e = con_at(w, i);
        if (e->file != NULL && e->file[0] != '\0')
            m = snprintf(buf + pos, (size_t)rem > 0 ? (size_t)rem : 0,
                         "[%s] %s:%d:%d  %s\n", fb_level_name(e->level),
                         e->file, e->line, e->col, e->text);
        else
            m = snprintf(buf + pos, (size_t)rem > 0 ? (size_t)rem : 0,
                         "[%s] %s\n", fb_level_name(e->level), e->text);
        if (m > 0 && m < rem) { pos += (size_t)m; rem -= m; }
    }
    if (con_overflow(w) && rem > 0) {
        m = snprintf(buf + pos, (size_t)rem > 0 ? (size_t)rem : 0,
                     "[notice] console output was truncated (buffer full)\n");
        if (m > 0 && m < rem) pos += (size_t)m;
    }
    free(w->copy_text);
    w->copy_text = buf;
    drop_copied_image(w);
offer:
    offer_copy(w);
    /* Roundtrip to ensure the compositor has processed the selection request before
     * we return to the event loop (without this, the clipboard offer stays queued
     * and a paste that follows immediately might miss it). */
    wl_display_roundtrip(w->display);
}

/* No control of the window holds the keyboard, so a paste goes where the keys go: the element the
 * page itself focused (an editor, a frame's field). */
static int paste_to_page(browser_window *w) {
    if (w->focused_input >= 0 || w->url_bar_focused || w->fip_focused || panel_field(w) != NULL) return 0;
    if (w->live.fkey_uid != 0 && w->live.frames != NULL) return 1;
    return w->caps.js && w->live.tab_worker != NULL;
}

/* Inserts pasted bytes into whichever text target currently has focus (page input,
 * User-Agent box, or the URL bar). Control bytes -- including embedded CR/LF/TAB that
 * a multi-line clipboard would carry -- are dropped so a paste cannot inject a newline
 * into a single-line field; UTF-8 continuation bytes (>= 0x80) pass through. */
static void insert_pasted_text(browser_window *w, const char *text, size_t len) {
    if (ext_panel_editing(w)) {
        char *t = (len == (size_t)-1) ? NULL : (char *)malloc(len + 1);
        size_t k = 0;
        for (size_t i = 0; t != NULL && i < len; ++i)
            if ((unsigned char)text[i] >= 0x20 && text[i] != 0x7f) t[k++] = text[i];
        if (t != NULL) t[k] = '\0';
        if (k > 0) (void)ext_panel_key(w, "Paste", 0, t);
        free(t);
        return;
    }
    if (paste_to_page(w)) {
        char *t = (len == (size_t)-1) ? NULL : (char *)malloc(len + 1);
        if (t == NULL) return;
        memcpy(t, text, len);
        t[len] = '\0';
        w->activation_ms = now_ms();
        if (w->live.fkey_uid != 0 && w->live.frames != NULL) {
            if (fh_window_key(w->live.frames, w->live.fkey_uid, "Paste", 0, t) == 0) frames_after_input(w);
        } else {
            iq_item it;
            iq_item_init(&it, IQ_EVENT, (int)DOM_NODE_NONE);
            snprintf(it.type, sizeof it.type, "hostkey");
            snprintf(it.key, sizeof it.key, "Paste");
            it.value = t;
            it.value_len = strlen(t);
            input_post(w, &it);
            return;
        }
        free(t);
        return;
    }
    if (!(w->fip_focused && w->fip_open) && panel_field(w) == NULL && !w->url_bar_focused
        && field_paste(w, text, len)) return;
    for (size_t i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)text[i];
        if (c < 0x20 || c == 0x7f) continue;
        if (w->fip_focused && w->fip_open) {
            fip_type(w, (const char *)&text[i], 1);
        } else if (panel_field(w) != NULL) {
            tf_insert(panel_field(w), (char)c);
        } else if (w->url_bar_focused) {
            browser_url_bar_insert(&w->bs, (char)c);
        } else {
            return; /* nothing focused: paste goes nowhere */
        }
    }
    if (panel_field(w) != NULL) panel_field_changed(w);
}

/* Ctrl+V: pull the clipboard's text and insert it at the focused field's cursor.
 * Synchronous (like the v1 image fetch): a pipe is handed to the source, the display
 * is flushed so the source -- possibly ourselves -- writes, then we drain to EOF. The
 * read is capped so a hostile clipboard cannot exhaust memory. */
void clipboard_paste(browser_window *w) {
    if (w->selection_offer == NULL || !w->selection_offer_has_text) return;
    /* Only paste when a text field is focused, else the bytes have nowhere to go. */
    if (!ext_panel_editing(w) && !paste_to_page(w) && w->url_bar_focused == 0 && panel_field(w) == NULL && !(w->fip_open && w->fip_focused) &&
        !(w->focused_input >= 0 && (size_t)w->focused_input < w->input_count))
        return;

    int fds[2];
    if (pipe(fds) != 0) return;
    const char *mime = (w->sel_mime[0] != '\0') ? w->sel_mime : "text/plain";
    wl_data_offer_receive(w->selection_offer, mime, fds[1]);
    /* Roundtrip so the source dispatches the receive request (our own data_source_send
     * runs here for a self-paste), then close our write end to bound the read by EOF. */
    wl_display_roundtrip(w->display);
    close(fds[1]);

    char *buf = NULL;
    size_t cap = 0, total = 0;
    const size_t LIMIT = 1u << 20; /* 1 MiB hard cap */
    for (;;) {
        /* Bound the wait: a misbehaving source must not freeze the UI. Local clipboard
         * transfers complete in well under this; a stall just truncates the paste. */
        struct pollfd rp = { .fd = fds[0], .events = POLLIN, .revents = 0 };
        int pr = poll(&rp, 1, 500);
        if (pr <= 0) break; /* timeout or error: stop reading */
        if (total == cap) {
            size_t ncap = (cap == 0) ? 4096 : cap * 2;
            if (ncap > LIMIT) ncap = LIMIT;
            if (ncap == cap) break; /* hit the cap */
            char *nb = (char *)realloc(buf, ncap);
            if (nb == NULL) break;
            buf = nb; cap = ncap;
        }
        ssize_t n = read(fds[0], buf + total, cap - total);
        if (n <= 0) break;
        total += (size_t)n;
    }
    close(fds[0]);
    if (buf != NULL) insert_pasted_text(w, buf, total);
    free(buf);
}

/* Ctrl+C: copy the focused field's text (or, with nothing focused, the page address)
 * to the clipboard by owning a wl_data_source that serves it on demand. */
void clipboard_copy(browser_window *w) {
    const char *text = NULL;
    char selbuf[BROWSER_URL_MAX];
    if (w->fip_open && w->fip_focused) {
        text = tf_text(&w->fip_field);
    } else if (panel_field(w) != NULL) {
        if (panel_field(w)->secret) return;      /* a password never leaves its field */
        text = tf_text(panel_field(w));
    } else if (field_focused(w) != NULL && !w->url_bar_focused) {
        char *t = field_selected(w);
        clipboard_set(w, t);
        free(t);
        return;
    } else if (w->url_bar_focused) {
        /* Copy just the selection if there is one, else the whole URL bar. */
        size_t s = 0, l = 0;
        if (browser_url_bar_selection(&w->bs, &s, &l) && l < sizeof selbuf) {
            memcpy(selbuf, w->bs.url_bar + s, l);
            selbuf[l] = '\0';
            text = selbuf;
        } else {
            text = w->bs.url_bar;
        }
    } else {
        text = textsel_text(w, NULL);
        if (text == NULL) text = browser_current_url(&w->bs); /* the page's address */
    }
    clipboard_set(w, text);
}

/* Owns the clipboard with a copy of text. */
void clipboard_set(browser_window *w, const char *text) {
    if (w->data_device == NULL || w->data_device_manager == NULL) return;
    if (text == NULL || text[0] == '\0') return;
    char *dup = strdup(text);
    if (dup == NULL) return;
    free(w->copy_text);
    w->copy_text = dup;
    drop_copied_image(w);
    offer_copy(w);
}

/* Owns the clipboard with the picture, as every program takes one: image/png. */
void clipboard_set_image(browser_window *w, cairo_surface_t *img) {
    if (w->data_device == NULL || w->data_device_manager == NULL) return;
    char *png = NULL;
    size_t n = 0;
    int ok = png_encode(img, &png, &n);
    if (ok) {
        drop_copied_image(w);
        w->copy_png = png;
        w->copy_png_len = n;
        free(w->copy_text);
        w->copy_text = NULL;
        offer_copy(w);
    }
    browser_set_status(&w->bs, ok ? "Image copied." : "Could not copy the image.", now_ms());
    redraw(w);
}

/* What a page (or a frame, or an extension popup) on screen asked to copy: only right after the user
 * pressed something in it, whatever its worker says (spec/js_clipboard.md). The last one wins. */
void clipboard_from_page(browser_window *w, const tab_page *page) {
    const tab_ws_op *op = NULL;
    for (size_t i = 0; i < page->nws; ++i)
        if (page->ws[i].kind == TAB_WS_CLIPBOARD) op = &page->ws[i];
    if (op == NULL || w->activation_ms == 0 || now_ms() - w->activation_ms > UI_ACTIVATION_MS) return;
    if (op->len == 0 || op->len > FC_CLIPBOARD_MAX || strlen(op->data) != op->len) return;
    clipboard_set(w, op->data);
}

/* Copies the selection of the focused field, or of the URL bar, and removes it. */
void clipboard_cut(browser_window *w) {
    if (!w->url_bar_focused) { if (!w->fip_focused && panel_field(w) == NULL) field_cut(w); return; }
    if (!browser_url_bar_selection(&w->bs, NULL, NULL)) return;
    clipboard_copy(w);                       /* copies just the selection */
    browser_url_bar_delete_selection(&w->bs);
}

/* --- keyboard with xkbcommon --- */

static void keyboard_keymap(void *data, struct wl_keyboard *kbd,
                            uint32_t format, int32_t fd, uint32_t size) {
    (void)kbd;
    browser_window *w = (browser_window *)data;
    if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1) { close(fd); return; }

    char *map_str = (char *)mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    if (map_str == MAP_FAILED) return;

    if (w->xkb_keymap) xkb_keymap_unref(w->xkb_keymap);
    if (w->xkb_state)  xkb_state_unref(w->xkb_state);

    w->xkb_keymap = xkb_keymap_new_from_string(w->xkb_ctx, map_str,
                                               XKB_KEYMAP_FORMAT_TEXT_V1,
                                               XKB_KEYMAP_COMPILE_NO_FLAGS);
    munmap(map_str, size);
    if (w->xkb_keymap == NULL) return;
    w->xkb_state = xkb_state_new(w->xkb_keymap);
}

static void keyboard_enter(void *d, struct wl_keyboard *kbd, uint32_t s,
                           struct wl_surface *sf, struct wl_array *keys) {
    (void)kbd; (void)keys;
    browser_window *w = (browser_window *)d;
    w->last_serial = s; /* keyboard.enter serial is valid for set_selection */
    w->kbd_focus = sf;
}
static void keyboard_leave(void *d, struct wl_keyboard *kbd, uint32_t s, struct wl_surface *sf) {
    (void)kbd; (void)s;
    browser_window *w = (browser_window *)d;
    if (w->kbd_focus == sf) w->kbd_focus = NULL;
}

/* Maps an xkb keysym to a JS event.key string. Returns NULL for printable chars
 * (the utf8 bytes should be used as the key). */
const char *key_sym_to_js_key(xkb_keysym_t sym) {
    switch (sym) {
    case XKB_KEY_Return: case XKB_KEY_KP_Enter: return "Enter";
    case XKB_KEY_BackSpace: return "Backspace";
    case XKB_KEY_Delete: case XKB_KEY_KP_Delete: return "Delete";
    case XKB_KEY_Escape: return "Escape";
    case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return "Tab";
    case XKB_KEY_ISO_Left_Tab: return "Shift+Tab";   /* the page sees key "Tab" with shiftKey */
    case XKB_KEY_Left: return "ArrowLeft";
    case XKB_KEY_Right: return "ArrowRight";
    case XKB_KEY_Up: return "ArrowUp";
    case XKB_KEY_Down: return "ArrowDown";
    case XKB_KEY_Home: return "Home";
    case XKB_KEY_End: return "End";
    case XKB_KEY_Page_Up: return "PageUp";
    case XKB_KEY_Page_Down: return "PageDown";
    case XKB_KEY_Shift_L: case XKB_KEY_Shift_R: return "Shift";
    case XKB_KEY_Control_L: case XKB_KEY_Control_R: return "Control";
    case XKB_KEY_Alt_L: case XKB_KEY_Alt_R: return "Alt";
    case XKB_KEY_Meta_L: case XKB_KEY_Meta_R: return "Meta";
    case XKB_KEY_Caps_Lock: return "CapsLock";
    default: return NULL;
    }
}

/* Maps an xkb keysym to a JS keyCode number. For printable ASCII, returns the
 * ASCII value; for special keys, returns the standard JS keyCode. */
int key_sym_to_keycode(xkb_keysym_t sym) {
    if (sym >= 'a' && sym <= 'z') return (int)(sym - 'a' + 'A');   /* the key, not the character */
    if ((sym >= 'A' && sym <= 'Z') || (sym >= '0' && sym <= '9') || sym == ' ') return (int)sym;
    if (sym > 0x20 && sym <= 0x7E) {                               /* Firefox, US layout */
        static const char ch[] = "!@#$%^&*();:=+-_,<.>/?`~[{\\|]}'\"";
        static const unsigned char kc[] = { 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 59, 59, 61, 61, 173,
            173, 188, 188, 190, 190, 191, 191, 192, 192, 219, 219, 220, 220, 221, 221, 222, 222 };
        _Static_assert(sizeof ch - 1 == sizeof kc, "one keyCode per character");
        const char *p = strchr(ch, (int)sym);
        return (p != NULL) ? kc[p - ch] : 0;
    }
    switch (sym) {
    case XKB_KEY_Return: case XKB_KEY_KP_Enter: return 13;
    case XKB_KEY_BackSpace: return 8;
    case XKB_KEY_Delete: case XKB_KEY_KP_Delete: return 46;
    case XKB_KEY_Escape: return 27;
    case XKB_KEY_Tab: case XKB_KEY_KP_Tab: return 9;
    case XKB_KEY_Left: return 37;
    case XKB_KEY_Right: return 39;
    case XKB_KEY_Up: return 38;
    case XKB_KEY_Down: return 40;
    case XKB_KEY_Home: return 36;
    case XKB_KEY_End: return 35;
    case XKB_KEY_Page_Up: return 33;
    case XKB_KEY_Page_Down: return 34;
    default: return 0;
    }
}

/* Queues a DOM event for node_id (spec/input_queue.md); value is the control's text after it. */
void dispatch_js_event(browser_window *w, dom_node_id node_id,
                              const char *event_type, const char *key,
                              int key_code, const char *value) {
    if (node_id == DOM_NODE_NONE || event_type == NULL) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)node_id);
    snprintf(it.type, sizeof it.type, "%s", event_type);
    if (key != NULL) snprintf(it.key, sizeof it.key, "%s", key);
    it.key_code = key_code;
    if (value != NULL) {
        it.value = strdup(value);
        if (it.value == NULL) return;
        it.value_len = strlen(value);
    }
    input_post(w, &it);
}

static void mouse_item(browser_window *w, iq_item *it, dom_node_id node_id, const char *event_type,
                       int client_x, int client_y, int button) {
    double ctop, ch;
    content_geometry(w, &ctop, &ch);     /* window pixels -> the page viewport (clientX/Y) */
    iq_item_init(it, IQ_MOUSE, (int)node_id);
    snprintf(it->type, sizeof it->type, "%s", event_type);
    it->x = client_x;
    it->y = client_y - (int)lround(ctop);
    it->button = button;
}

/* Queues a mouse DOM event; the point is in window pixels. A press holds the page's click
 * until its release (Firefox: pointerup, mouseup, click). */
void dispatch_mouse_event(browser_window *w, dom_node_id node_id,
                                 const char *event_type,
                                 int client_x, int client_y, int button) {
    if (node_id == DOM_NODE_NONE || event_type == NULL) return;
    iq_item it;
    mouse_item(w, &it, node_id, event_type, client_x, client_y, button);
    input_post(w, &it);
    if (strcmp(event_type, IQ_T_DOWN) == 0 && w->caps.js && w->live.tab_worker != NULL)
        iq_hold(&w->live.inputs);
}

void dispatch_mouse_release(browser_window *w, dom_node_id node_id, int client_x, int client_y) {
    if (!w->live.inputs.held) return;
    iq_item it;
    if (node_id != DOM_NODE_NONE) mouse_item(w, &it, node_id, IQ_T_UP, client_x, client_y, 0);
    (void)iq_release(&w->live.inputs, node_id != DOM_NODE_NONE ? &it : NULL);
    input_pump(w);
}

/* --- Find bar control (spec/find_text.md) --- */

static void fip_focus(browser_window *w) {
    w->fip_focused = 1;
    w->url_bar_focused = 0;
   
    w->focused_input = -1;
    w->menu_open = 0;
}

/* Ctrl+F: opens the bar (or refocuses it) with the last query selected. */
void fip_open_bar(browser_window *w) {
    if (!w->fip_open) {
        w->fip_open = 1;
        w->fip_dirty = 1;
        w->fip_scroll = 1;
    }
    fip_focus(w);
    w->fip_selected = (tf_len(&w->fip_field) > 0);
    redraw(w);
}

void fip_close_bar(browser_window *w) {
    if (!w->fip_open) return;
    w->fip_open = 0;
    w->fip_focused = 0;
    w->fip_selected = 0;
    w->fip_hot = CHL_FIND_NONE;
    fip_clear_hits(w);
    redraw(w);
}

/* Enter / F3 (dir > 0) and Shift+Enter / Shift+F3 (dir < 0). */
static void fip_step(browser_window *w, int dir) {
    if (!w->fip_open) { fip_open_bar(w); return; }
    w->fip_selected = 0;
    if (w->fip_total > 0) w->fip_cur = ft_step(w->fip_cur, w->fip_total, dir);
    w->fip_scroll = 1;
    redraw(w);
}

/* A query edit: a selected query is replaced by the first typed character. */
static void fip_edited(browser_window *w) {
    w->fip_dirty = 1;
    w->fip_scroll = 1;
    redraw(w);
}

static void fip_type(browser_window *w, const char *s, size_t n) {
    if (w->fip_selected) { tf_clear(&w->fip_field); w->fip_selected = 0; }
    for (size_t i = 0; i < n; ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c < 0x20 || c == 0x7f) continue;
        tf_insert(&w->fip_field, (char)c);
    }
    fip_edited(w);
}

/* Keys while the find field has focus. Returns 1 when consumed. */
static int fip_key(browser_window *w, xkb_keysym_t sym, const char *utf8, int n, int ctrl,
                   int shift) {
    if (!w->fip_open || !w->fip_focused) return 0;
    switch (sym) {
    case XKB_KEY_Escape: fip_close_bar(w); return 1;
    case XKB_KEY_Return: case XKB_KEY_KP_Enter: fip_step(w, shift ? -1 : 1); return 1;
    case XKB_KEY_BackSpace:
        if (w->fip_selected) { tf_clear(&w->fip_field); w->fip_selected = 0; }
        else tf_backspace(&w->fip_field);
        fip_edited(w);
        return 1;
    case XKB_KEY_Delete: case XKB_KEY_KP_Delete:
        if (w->fip_selected) { tf_clear(&w->fip_field); w->fip_selected = 0; }
        else tf_delete(&w->fip_field);
        fip_edited(w);
        return 1;
    case XKB_KEY_Left:  w->fip_selected = 0; tf_move(&w->fip_field, -1); redraw(w); return 1;
    case XKB_KEY_Right: w->fip_selected = 0; tf_move(&w->fip_field, 1);  redraw(w); return 1;
    case XKB_KEY_Home:  w->fip_selected = 0; tf_home(&w->fip_field);     redraw(w); return 1;
    case XKB_KEY_End:   w->fip_selected = 0; tf_end(&w->fip_field);      redraw(w); return 1;
    default: break;
    }
    if (ctrl && (sym == XKB_KEY_a || sym == XKB_KEY_A)) {
        w->fip_selected = (tf_len(&w->fip_field) > 0);
        redraw(w);
        return 1;
    }
    if (ctrl) return 0;                 /* the window's shortcuts still apply */
    if (n > 0) fip_type(w, utf8, (size_t)n);
    return 1;
}

/* A press inside the find bar. Returns 1 when the bar took it. */
int fip_click(browser_window *w, double x, double y) {
    if (!w->fip_open) return 0;
    chl_findbar f;
    if (chl_findbar_compute((double)w->width, (double)w->height, &f) != CHL_OK) return 0;
    switch (chl_findbar_hit(&f, x, y)) {
    case CHL_FIND_NONE:  w->fip_focused = 0; return 0;
    case CHL_FIND_FIELD: fip_focus(w); w->fip_selected = 0; redraw(w); return 1;
    case CHL_FIND_PREV:  fip_step(w, -1); return 1;
    case CHL_FIND_NEXT:  fip_step(w, 1);  return 1;
    case CHL_FIND_CLOSE: fip_close_bar(w); return 1;
    case CHL_FIND_BAR:   return 1;
    }
    return 1;
}

chl_find_part fip_hot_at(const browser_window *w, double x, double y) {
    if (!w->fip_open) return CHL_FIND_NONE;
    chl_findbar f;
    if (chl_findbar_compute((double)w->width, (double)w->height, &f) != CHL_OK) return CHL_FIND_NONE;
    return chl_findbar_hit(&f, x, y);
}

/* What a key does when no control of the window and no handler of the page took it. */
void page_key_default(browser_window *w, xkb_keysym_t sym) {
    if (select_open_focused(w, sym)) return;
    /* Player keys while the pointer is over a playing video (spec/video_controls.md):
     * they win over page scrolling only there, as in Firefox with a focused <video>. */
    if (w->video_active && w->video_rect_ok
        && vcl_hit(NULL, &w->video_rect, w->ptr_x, w->ptr_y, NULL) != VCL_HIT_NONE) {
        if (sym == XKB_KEY_space || sym == XKB_KEY_k) { video_toggle_pause(w); redraw(w); return; }
        if (sym == XKB_KEY_Left || sym == XKB_KEY_Right) {
            double step = (sym == XKB_KEY_Left) ? -VCL_SEEK_STEP_S : VCL_SEEK_STEP_S;
            video_seek_to(w, video_position_s(w) + step);
            redraw(w);
            return;
        }
    }

    {
        /* Page scroll plus vim-style keys: j/k by line, space/b by page, gg to the
         * top, G to the bottom. pending_g remembers a lone 'g' for the gg sequence. */
        double line = scroll_line_px(w);
        double page = w->theme.page_step_lines * line;
        int was_g = w->pending_g;
        w->pending_g = 0;
        int scrolled = 1;
        double goal = scroll_goal(w);
        if (sym == XKB_KEY_Up || sym == XKB_KEY_k) { goal -= line; }
        else if (sym == XKB_KEY_Down || sym == XKB_KEY_j) { goal += line; }
        else if (sym == XKB_KEY_Page_Up || sym == XKB_KEY_b) { goal -= page; }
        else if (sym == XKB_KEY_Page_Down || sym == XKB_KEY_space) { goal += page; }
        else if (sym == XKB_KEY_Home) { goal = 0.0; }
        else if (sym == XKB_KEY_End || sym == XKB_KEY_G) { goal = w->content_total_h; }
        else if (sym == XKB_KEY_g) { if (was_g) goal = 0.0; else w->pending_g = 1; scrolled = was_g; }
        else { scrolled = 0; }
        if (scrolled) scroll_animate_to(w, goal);
        else redraw(w);
        /* Dispatch scroll event if the page actually scrolled. */
        if (scrolled && w->caps.js && w->live.tab_worker != NULL) {
            dom_node_id nid = node_at_point(w, w->ptr_x, w->ptr_y);
            if (nid != DOM_NODE_NONE)
                dispatch_js_event(w, nid, "scroll", NULL, 0, NULL);
        }
    }
}

/* The page (or the frame with the keyboard) got the key being handled: it also gets its release. */
static void key_mark_sent(browser_window *w) {
    if (w->key_now < 8 * sizeof w->keys_sent) w->keys_sent[w->key_now / 8] |= (uint8_t)(1u << (w->key_now % 8));
}

static void key_released(browser_window *w, uint32_t key) {
    if (key >= 8 * sizeof w->keys_sent || !(w->keys_sent[key / 8] & (1u << (key % 8)))) return;
    w->keys_sent[key / 8] &= (uint8_t)~(1u << (key % 8));
    xkb_keysym_t sym = xkb_state_key_get_one_sym(w->xkb_state, key + 8);
    char utf8[16];
    int n = xkb_state_key_get_utf8(w->xkb_state, key + 8, utf8, sizeof utf8);
    const char *name = (n > 0 && (unsigned char)utf8[0] >= 0x20 && utf8[0] != 0x7f) ? utf8
                                                                                   : key_sym_to_js_key(sym);
    if (name == NULL || name[0] == '\0') return;
    if (ext_panel_key(w, name, key_sym_to_keycode(sym), NULL)) return;
    if (w->live.fkey_uid != 0 && w->live.frames != NULL) {
        if (fh_window_key(w->live.frames, w->live.fkey_uid, name, key_sym_to_keycode(sym), NULL) == 0)
            frames_after_input(w);
        return;
    }
    if (!w->caps.js || w->live.tab_worker == NULL) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, -1);
    snprintf(it.type, sizeof it.type, "hostkeyup");
    snprintf(it.key, sizeof it.key, "%s", name);
    it.key_code = key_sym_to_keycode(sym);
    input_post(w, &it);
}

/* A key in a control the window edits: `text` is the control's value after it (NULL = unchanged). */
void dispatch_key(browser_window *w, dom_node_id nid, const char *key, int key_code, const char *text) {
    if (!w->caps.js || w->live.tab_worker == NULL || nid == DOM_NODE_NONE || key == NULL) return;
    iq_item it;
    iq_item_init(&it, IQ_EVENT, (int)nid);
    snprintf(it.type, sizeof it.type, text != NULL ? "hostedit" : "hostcaret");
    snprintf(it.key, sizeof it.key, "%s", key);
    it.key_code = key_code;
    it.value = (text != NULL) ? strdup(text) : NULL;
    it.value_len = (it.value != NULL) ? strlen(it.value) : 0;
    key_mark_sent(w);
    input_post(w, &it);
}

/* Tab / Shift+Tab: the next text field of the page in document order, wrapping. */
static void focus_next_field(browser_window *w, int dir) {
    long n = (long)w->input_count, at = w->focused_input;
    if (n == 0 || at < 0 || at >= n) return;
    for (long k = 1; k < n; ++k) {
        long i = (((at + dir * k) % n) + n) % n;
        const rd_block *b = w->inputs[i].blk;
        if (b == NULL || !input_is_editable(b->input_type) || rd_input_invisible(b->input_type)) continue;
        const rd_block *from = w->inputs[at].blk;
        if (from != NULL) dispatch_js_event(w, from->node_id, "blur", NULL, 0, NULL);
        w->focused_input = (int)i;
        dispatch_js_event(w, b->node_id, "focus", NULL, 0, NULL);
        return;
    }
}

/* Performs the effect of a single key press. Factored out of keyboard_key so a held
 * key can be re-fired from the repeat timer with the exact same semantics (the caller
 * recomputes sym/utf8/modifiers from the live xkb_state each time). */
static void handle_key_press(browser_window *w, xkb_keysym_t sym, const char *utf8,
                             int n, int ctrl, int shift) {
    if (w->unlock != NULL) { unlock_key(w, sym, utf8, n, ctrl); return; }
    /* F12 opens / closes the Freebug developer console (second window). Works from the
     * main window regardless of which field is focused; closing it from inside is handled
     * in freebug_handle_key. */
    if (sym == XKB_KEY_F12) { freebug_toggle(w); return; }
    if (ctrl && shift && (sym == XKB_KEY_l || sym == XKB_KEY_L)) { lock_now(w); return; }
    if (debug_key(w, sym, shift)) return;
    if (sym == XKB_KEY_Escape && w->insp_picking) { inspect_pick_mode(w, 0); return; }
    if (ctrl && shift && (sym == XKB_KEY_C || sym == XKB_KEY_c)) { inspect_pick_mode(w, !w->insp_picking); return; }
    if (!w->url_bar_focused && picker_key(w, sym, utf8, n, ctrl, shift)) return;
    if (sym == XKB_KEY_Escape && ext_panel_action(w) >= 0) { ext_panel_close(w); return; }

    /* Alt+Left / Alt+Right walk the session history from any focus, as in Firefox. */
    if (!ctrl && (sym == XKB_KEY_Left || sym == XKB_KEY_Right)
        && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_ALT, XKB_STATE_MODS_EFFECTIVE)) {
        history_step(w, sym == XKB_KEY_Left ? -1 : 1);
        redraw(w);
        return;
    }

    /* Find in page: Ctrl+F opens/refocuses the bar, F3 / Shift+F3 step through matches,
     * and the focused field takes the rest (spec/find_text.md). */
    if (ctrl && !shift && (sym == XKB_KEY_f || sym == XKB_KEY_F)) {
        if (panel_shown(w)) panel_focus_search(w);
        else fip_open_bar(w);
        return;
    }
    if (sym == XKB_KEY_F3) { fip_step(w, shift ? -1 : 1); return; }
    if (ctrl && (sym == XKB_KEY_g || sym == XKB_KEY_G)) { fip_step(w, shift ? -1 : 1); return; }
    if (fip_key(w, sym, utf8, n, ctrl, shift)) return;

    /* The window's own keys (spec/fullscreen.md): Esc leaves a page's fullscreen before the page hears it. */
    if (sym == XKB_KEY_F11) { toggle_fullscreen(w, 0); return; }
    if (!ctrl && !shift && (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter)
        && xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_ALT, XKB_STATE_MODS_EFFECTIVE)) {
        toggle_fullscreen(w, w->video_active);
        return;
    }
    if (sym == XKB_KEY_Escape && fullscreen_escape(w)) return;

      /* Ctrl+L focuses and clears the URL bar. */
    if (ctrl && !shift && (sym == XKB_KEY_l || sym == XKB_KEY_L)) {
        w->fip_focused = 0;
        ext_panel_close(w);           /* the keyboard is the bar's now */
        w->url_bar_focused = 1;
        w->focused_input = -1;
        browser_url_bar_clear(&w->bs);
        redraw(w);
        return;
    }

    /* Ctrl+V pastes the clipboard into the focused field; Ctrl+C copies the focused
     * field's text (or the page address when nothing is focused). */
    if (ctrl && !shift && (sym == XKB_KEY_v || sym == XKB_KEY_V)) {
        clipboard_paste(w);
        redraw(w);
        return;
    }
    if (ctrl && !shift && (sym == XKB_KEY_c || sym == XKB_KEY_C)) {
        clipboard_copy(w);
        return;
    }
    /* Ctrl+X cuts the omnibar selection (copy + delete). */
    if (ctrl && !shift && (sym == XKB_KEY_x || sym == XKB_KEY_X)) {
        clipboard_cut(w);
        redraw(w);
        return;
    }
    if (star_key(w, sym, utf8, n, ctrl)) return;
    if (field_key(w, sym, utf8, n, ctrl, shift)) return;     /* the focused field edits itself */
    /* Ctrl+A selects all of the URL bar when it is focused. */
    if (ctrl && !shift && (sym == XKB_KEY_a || sym == XKB_KEY_A) && w->url_bar_focused) {
        browser_url_bar_select_all(&w->bs);
        redraw(w);
        return;
    }
    if (ctrl && !shift && (sym == XKB_KEY_a || sym == XKB_KEY_A) && w->focused_input < 0
        && !panel_shown(w) && !w->live.js_edit_focus) {
        textsel_all(w);
        return;
    }

    /* Ctrl+Shift+E: add current host to exception list and reload insecurely. */
    if (ctrl && shift && (sym == XKB_KEY_E || sym == XKB_KEY_e)) {
        const char *url = browser_current_url(&w->bs);
        char host[256];
        if (url != NULL && host_from_url(url, host, sizeof host)) {
            browser_add_exception(&w->bs, host);
            load_current(w);
        }
        return;
    }

    /* Ctrl+I toggles loading remote images for this session (Privacy by Default:
     * off), the same capability the options menu exposes. Re-renders from the
     * cached source (no network) so the tracking warning and the per-image
     * placeholders update to the new posture. */
    if (ctrl && !shift && (sym == XKB_KEY_i || sym == XKB_KEY_I)) {
        w->caps.images = !w->caps.images;
        profile_sync(w);
        render_current(w);
        redraw(w);
        return;
    }

    /* Ctrl+B keeps the page in the bookmarks and shows the star panel (spec/bookmarks.md 5). */
    if (ctrl && !shift && (sym == XKB_KEY_b || sym == XKB_KEY_B)) {
        star_open(w);
        return;
    }

    if (ctrl && !shift && (sym == XKB_KEY_o || sym == XKB_KEY_O)) { open_file_dialog(w); return; }

    /* Ctrl+D toggles distraction-free (reader) mode: drop nav/header/footer/aside
     * boilerplate and author styling, center the content in a reading column. */
    if (ctrl && !shift && (sym == XKB_KEY_d || sym == XKB_KEY_D)) {
        toggle_reader(w);
        redraw(w);
        return;
    }

    /* Ctrl+P saves the current page as a vector PDF (selectable text) to the
     * downloads directory. The output filename is derived safely from the page
     * title (pdf_export, fail-closed). */
    if (ctrl && !shift && (sym == XKB_KEY_p || sym == XKB_KEY_P)) {
        export_pdf(w);
        return;
    }

    /* Ctrl+Shift+P saves the current page as a single full-height PNG bitmap (the
     * cheapest artifact for visual review; same safe-title path as Save as PDF). */
    if (ctrl && shift && (sym == XKB_KEY_p || sym == XKB_KEY_P)) {
        export_png(w);
        return;
    }

    /* Ctrl+S saves the current page's cached source to ~/Downloads/freedom (no
     * network); the filename is derived fail-closed from the URL (download module). */
    if (ctrl && !shift && (sym == XKB_KEY_s || sym == XKB_KEY_S)) {
        save_current_page(w);
        return;
    }

    /* Ctrl+R / F5 reloads the current page (re-fetch, full TLS/PQ policy re-applied). */
    if ((ctrl && !shift && (sym == XKB_KEY_r || sym == XKB_KEY_R)) || sym == XKB_KEY_F5) {
        load_current(w);
        return;
    }

    /* Esc on the page stops a load in flight (Firefox); in the URL bar it still
     * abandons the edit (below). */
    if (sym == XKB_KEY_Escape && !w->url_bar_focused && addons_escape(w)) return;
    if (sym == XKB_KEY_Escape && w->site_panel_open) {
        w->site_panel_open = 0;
        redraw(w);
        return;
    }
    if (sym == XKB_KEY_Escape && !w->url_bar_focused && stop_loading(w)) return;

    /* Ctrl+Shift+B / A / J add the current host to block.conf / allow.conf / js.conf
     * (hostedit validates fail-closed) and reload the matching filter immediately. */
    if (ctrl && shift && (sym == XKB_KEY_b || sym == XKB_KEY_B)) {
        (void)add_current_host_to_list(w, HOSTLIST_BLOCK);
        return;
    }
    if (ctrl && shift && (sym == XKB_KEY_a || sym == XKB_KEY_A)) {
        (void)add_current_host_to_list(w, HOSTLIST_ALLOW);
        return;
    }
    if (ctrl && shift && (sym == XKB_KEY_j || sym == XKB_KEY_J)) {
        (void)add_current_host_to_list(w, HOSTLIST_JS);
        return;
    }

    /* Zoom: Ctrl + / Ctrl = / Ctrl KP+ zoom in, Ctrl - / Ctrl _ / Ctrl KP- zoom out,
     * Ctrl 0 resets to 100%. The level snaps to the zoom ladder (zoom module). */
    if (ctrl && (sym == XKB_KEY_plus || sym == XKB_KEY_equal || sym == XKB_KEY_KP_Add)) {
        w->zoom_pct = zm_zoom_in(w->zoom_pct);
        apply_zoom(w);
        return;
    }
    if (ctrl && (sym == XKB_KEY_minus || sym == XKB_KEY_underscore || sym == XKB_KEY_KP_Subtract)) {
        w->zoom_pct = zm_zoom_out(w->zoom_pct);
        apply_zoom(w);
        return;
    }
    if (ctrl && (sym == XKB_KEY_0 || sym == XKB_KEY_KP_0)) {
        w->zoom_pct = zm_reset();
        apply_zoom(w);
        return;
    }

    /* Tab shortcuts. Ctrl+T opens a tab, Ctrl+W closes the current one (never the
     * last), Ctrl+Tab / Ctrl+Shift+Tab cycle forward / backward. */
    if (ctrl && !shift && (sym == XKB_KEY_t || sym == XKB_KEY_T)) {
        tab_new(w, NULL);
        return;
    }
    if (ctrl && !shift && (sym == XKB_KEY_w || sym == XKB_KEY_W)) {
        uitab_close(w, w->active_tab);
        return;
    }
    /* Ctrl+1..8 select that tab, Ctrl+9 the last (Firefox); also from the URL bar. */
    if (ctrl && !shift && sym >= XKB_KEY_1 && sym <= XKB_KEY_9) {
        int t = chl_tab_for_digit((int)(sym - XKB_KEY_1) + 1, w->tab_count);
        if (t >= 0) tab_switch(w, t);
        return;
    }
    /* Ctrl+Shift+T reopens the most recently closed tab. */
    if (ctrl && shift && (sym == XKB_KEY_t || sym == XKB_KEY_T)) {
        reopen_closed_tab(w);
        redraw(w);
        return;
    }
    if (ctrl && !shift && (sym == XKB_KEY_q || sym == XKB_KEY_Q)) { w->running = 0; return; }
    if (ctrl && shift && (sym == XKB_KEY_o || sym == XKB_KEY_O)) {
        open_internal(w, "about:bookmarks");
        redraw(w);
        return;
    }
    if (ctrl && (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab)) {
        if (w->tab_count > 1) {
            int next = shift ? (w->active_tab + w->tab_count - 1) % w->tab_count
                             : (w->active_tab + 1) % w->tab_count;
            tab_switch(w, next);
        }
        return;
    }

    if (pagemenu_key(w, sym)) return;
    if (!ctrl && select_key(w, sym, utf8, n)) return;

    /* The application menu takes the keyboard while open (spec/app_menu.md): Up/Down move
     * the focus, Enter runs the row, Left/Right step the zoom on its row, Escape closes. */
    if (w->menu_open) {
        int zr = am_row_of(AM_ZOOM), handled = 1;
        if (sym == XKB_KEY_Escape) {
            w->menu_open = 0;
        } else if (sym == XKB_KEY_Down || sym == XKB_KEY_Up) {
            w->menu_hot_row = am_step(w->menu_hot_row, sym == XKB_KEY_Down ? 1 : -1);
            w->menu_hot_part = AM_PART_ROW;
        } else if ((sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter) && w->menu_hot_row >= 0
                   && w->menu_hot_row != zr) {
            menu_activate(w, w->menu_hot_row, AM_PART_ROW);
        } else if ((sym == XKB_KEY_Left || sym == XKB_KEY_Right) && w->menu_hot_row == zr) {
            menu_activate(w, zr, sym == XKB_KEY_Left ? AM_PART_ZOOM_OUT : AM_PART_ZOOM_IN);
        } else {
            handled = 0;
        }
        if (handled) {
            redraw(w);
            return;
        }
    }

    /* The open extension popup holds the keyboard (spec/ext_pages.md 7). */
    if (!ctrl && ext_panel_action(w) >= 0) {
        char txt[16] = "";
        if (n > 0 && (unsigned char)utf8[0] >= 0x20 && utf8[0] != 0x7f && (size_t)n < sizeof txt) {
            memcpy(txt, utf8, (size_t)n);
            txt[n] = '\0';
        }
        key_mark_sent(w);
        (void)ext_panel_key(w, txt[0] != '\0' ? txt : key_sym_to_js_key(sym), key_sym_to_keycode(sym), txt);
        return;
    }

    /* A frame the user pressed in holds the keyboard (spec/frame_broker.md 9): the key goes to
     * that frame's focused element, which edits itself; the page's own controls and scrolling do
     * not see it. Ctrl chords stay the browser's. */
    if (w->live.fkey_uid != 0 && w->live.frames != NULL && !ctrl && !w->url_bar_focused
        && !w->fip_focused) {
        char txt[16] = "";
        if (n > 0 && (unsigned char)utf8[0] >= 0x20 && (size_t)n < sizeof txt) {
            memcpy(txt, utf8, (size_t)n);
            txt[n] = '\0';
        }
        const char *jk = key_sym_to_js_key(sym);
        const char *k = (txt[0] != '\0') ? txt : jk;
        if (k != NULL && k[0] != '\0'
            && fh_window_key(w->live.frames, w->live.fkey_uid, k, key_sym_to_keycode(sym), txt) == 0) {
            key_mark_sent(w);
            w->activation_ms = now_ms();
            frames_after_input(w);
            return;
        }
    }

    /* The settings panel: its fields and its focused control. The arrows still scroll it. */
    if (panel_shown(w) && !w->url_bar_focused && panel_key(w, sym, utf8, n, ctrl)) {
        redraw(w);
        return;
    }

    /* A focused page text control (e.g. a search box) captures the keyboard before
     * scroll: typing edits its live value, Enter submits the owning form (the load
     * re-applies the full TLS/PQ policy, Zero Trust), Escape releases focus. Same
     * edit mechanics as the URL bar and the User-Agent box, over the shared
     * textfield primitive. submit_form may reload and rebuild w->inputs, so the
     * block is captured and focus dropped before calling it. */
    if (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count) {
        tf_field *field = &w->inputs[w->focused_input].field;
        dom_node_id nid = w->inputs[w->focused_input].blk != NULL
                            ? w->inputs[w->focused_input].blk->node_id : DOM_NODE_NONE;
        const char *old_val = tf_text(field);
        const char *js_key = key_sym_to_js_key(sym);
        int kc = key_sym_to_keycode(sym);

        if (sym == XKB_KEY_Escape) {
            /* Dispatch blur before clearing focus. */
            dispatch_key(w, nid, "Escape", 27, NULL);
            dispatch_js_event(w, nid, "blur", NULL, 0, NULL);
            w->focused_input = -1;
        } else if (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter) {
            /* Dispatch change event with current value before submit. */
            dispatch_js_event(w, nid, "change", js_key, kc, old_val);
            /* The handler may have navigated or removed the field: focus is then gone. */
            if (w->focused_input >= 0 && (size_t)w->focused_input < w->input_count) {
                /* Focus stays in the field (Firefox): a page that cancels the submit keeps typing.
                 * The page sees the key first; submitting is what Enter does if it is not cancelled. */
                const rd_block *fb = w->inputs[w->focused_input].blk;
                if (w->caps.js && w->live.tab_worker != NULL && fb != NULL && fb->node_id != DOM_NODE_NONE) {
                    iq_item it;
                    iq_item_init(&it, IQ_EVENT, (int)fb->node_id);
                    snprintf(it.type, sizeof it.type, "hostcaret");   /* keydown, keypress; keyup on release */
                    snprintf(it.key, sizeof it.key, "Enter");
                    it.key_code = 13;
                    it.submit_node = (int)fb->node_id;
                    key_mark_sent(w);
                    input_post(w, &it);
                } else {
                    submit_form(w, fb);
                }
            }
        } else if (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab) {
            dispatch_key(w, nid, "Tab", 9, NULL);
            focus_next_field(w, sym == XKB_KEY_ISO_Left_Tab ? -1 : 1);
        }
        redraw(w);
        return;
    }

    /* No control of the window holds the keyboard: the key goes to the page's focused element
     * (spec/js_dom.md 7d), so a field the page focused itself (Google's sign-in) takes typing and
     * keydown listeners run, as in Firefox. Navigation keys go only while a page text control has
     * focus; the window scrolls unless the page took or cancelled the key. */
    if (w->focused_input < 0 && !ctrl && !w->url_bar_focused && !w->fip_focused && !w->menu_open
        && w->caps.js && w->live.tab_worker != NULL && sym != XKB_KEY_Escape) {
        int printable = (n > 0 && (unsigned char)utf8[0] >= 0x20);
        int editing = (sym == XKB_KEY_BackSpace || sym == XKB_KEY_Delete || sym == XKB_KEY_Return
                       || sym == XKB_KEY_KP_Enter || sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab);
        int nav = (sym == XKB_KEY_Left || sym == XKB_KEY_Right || sym == XKB_KEY_Up
                   || sym == XKB_KEY_Down || sym == XKB_KEY_Home || sym == XKB_KEY_End);
        if (printable || editing || (nav && w->live.js_edit_focus)) {
            char txt[16] = "";
            if (printable && (size_t)n < sizeof txt) { memcpy(txt, utf8, (size_t)n); txt[n] = '\0'; }
            const char *jk = key_sym_to_js_key(sym);
            const char *k = (txt[0] != '\0') ? txt : jk;
            if (k != NULL && k[0] != '\0') {
                iq_item it;
                iq_item_init(&it, IQ_EVENT, (int)DOM_NODE_NONE);
                snprintf(it.type, sizeof it.type, "hostkey");
                snprintf(it.key, sizeof it.key, "%s", k);
                it.key_code = key_sym_to_keycode(sym);
                it.value = strdup(txt);
                it.value_len = (it.value != NULL) ? strlen(txt) : 0;
                it.sym = (unsigned)sym;
                key_mark_sent(w);
                if (w->live.key_wait_ms == 0) w->live.key_wait_ms = now_ms();
                input_post(w, &it);      /* page_key_default runs unless the page took the key */
                return;
            }
        }
    }

    if (!w->url_bar_focused) {
        page_key_default(w, sym);
        return;
    }

    if (sym == XKB_KEY_Escape) {
        /* Abandon the edit: the bar shows where the page on screen really is again. */
        const char *cur = browser_current_url(&w->bs);
        if (cur != NULL) browser_set_url_bar(&w->bs, cur);
        w->url_bar_focused = 0;
        w->omni_sugg_n = 0; w->omni_sel = -1;
    } else if (sym == XKB_KEY_Return || sym == XKB_KEY_KP_Enter) {
        /* Commit a highlighted favorite suggestion, else what is typed. */
        if (w->omni_sel >= 0 && w->omni_sel < w->omni_sugg_n)
            browser_set_url_bar(&w->bs, w->omni_sugg[w->omni_sel]);
        go_omnibox(w);
        w->url_bar_focused = 0;
        w->omni_sugg_n = 0; w->omni_sel = -1;
    } else if (sym == XKB_KEY_Tab || sym == XKB_KEY_ISO_Left_Tab) {
        /* Tab completes the URL bar to the top (or highlighted) favorite. */
        omni_refresh(w);
        if (w->omni_sugg_n > 0) {
            int idx = (w->omni_sel >= 0) ? w->omni_sel : 0;
            browser_set_url_bar(&w->bs, w->omni_sugg[idx]);
            w->omni_sel = -1;
        }
    } else if (sym == XKB_KEY_Down) {
        omni_refresh(w);
        if (w->omni_sugg_n > 0)
            w->omni_sel = (w->omni_sel + 1 < w->omni_sugg_n) ? w->omni_sel + 1 : 0;
    } else if (sym == XKB_KEY_Up) {
        w->omni_sel = (w->omni_sel > 0) ? w->omni_sel - 1 : -1;
    } else if (sym == XKB_KEY_BackSpace) {
        browser_url_bar_backspace(&w->bs);
        w->omni_sel = -1;
    } else if (sym == XKB_KEY_Delete || sym == XKB_KEY_KP_Delete) {
        browser_url_bar_delete(&w->bs);
        w->omni_sel = -1;
    } else if (sym == XKB_KEY_Left) {
        if (shift) browser_url_bar_extend_cursor(&w->bs, -1);
        else       browser_url_bar_move_cursor(&w->bs, -1);
    } else if (sym == XKB_KEY_Right) {
        if (shift) browser_url_bar_extend_cursor(&w->bs, 1);
        else       browser_url_bar_move_cursor(&w->bs, 1);
    } else if (sym == XKB_KEY_Home) {
        browser_url_bar_set_cursor(&w->bs, 0, shift);            /* shift extends */
    } else if (sym == XKB_KEY_End) {
        browser_url_bar_set_cursor(&w->bs, w->bs.url_bar_len, shift);
    } else if (n > 0) {
        for (int i = 0; i < n; ++i) {
            browser_url_bar_insert(&w->bs, utf8[i]);
        }
        w->omni_sel = -1;
    }
    redraw(w);
}

/* Keys whose held-down auto-repeat is safe and useful: text editing, cursor motion
 * and scrolling. A Ctrl chord (tab spawn, reload, image toggle...) or Enter must NOT
 * repeat -- holding them would loop a navigation or spawn tabs. A printable character
 * (n > 0) repeats so a held letter types, mirroring every text widget. */
static int key_is_repeatable(xkb_keysym_t sym, int n, int ctrl) {
    if (ctrl) return 0;
    switch (sym) {
        case XKB_KEY_BackSpace:
        case XKB_KEY_Delete: case XKB_KEY_KP_Delete:
        case XKB_KEY_Left:   case XKB_KEY_Right:
        case XKB_KEY_Up:     case XKB_KEY_Down:
        case XKB_KEY_Page_Up: case XKB_KEY_Page_Down:
            return 1;
        default:
            return n > 0;
    }
}

/* Arms the repeat timer for key: first fire after repeat_delay ms, then every
 * 1/repeat_rate s. A held key thus repeats until released (key_repeat_stop). */
static void key_repeat_arm(browser_window *w, uint32_t key) {
    if (w->repeat_timer_fd < 0 || w->repeat_rate <= 0) return;
    w->repeat_key = key;
    long interval_ns = 1000000000L / w->repeat_rate;
    struct itimerspec its;
    its.it_value.tv_sec  = w->repeat_delay / 1000;
    its.it_value.tv_nsec = (long)(w->repeat_delay % 1000) * 1000000L;
    its.it_interval.tv_sec  = interval_ns / 1000000000L;
    its.it_interval.tv_nsec = interval_ns % 1000000000L;
    timerfd_settime(w->repeat_timer_fd, 0, &its, NULL);
}

/* Disarms repeat (key released, or a non-repeatable key was pressed). */
void key_repeat_stop(browser_window *w) {
    w->repeat_key = 0;
    if (w->repeat_timer_fd < 0) return;
    struct itimerspec off;
    memset(&off, 0, sizeof off);
    timerfd_settime(w->repeat_timer_fd, 0, &off, NULL);
}

/* Re-fires the currently held key. Called from the event loop when the timer expires.
 * Modifiers/keysym are recomputed from the live xkb_state, so a chord released
 * mid-repeat degrades correctly. */
void key_repeat_fire(browser_window *w) {
    if (w->repeat_key == 0 || w->xkb_state == NULL) return;
    uint32_t kc = w->repeat_key + 8;
    xkb_keysym_t sym = xkb_state_key_get_one_sym(w->xkb_state, kc);
    char utf8[16];
    int n = xkb_state_key_get_utf8(w->xkb_state, kc, utf8, sizeof utf8);
    int ctrl = xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_CTRL,
                                            XKB_STATE_MODS_EFFECTIVE);
    int shift = xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT,
                                             XKB_STATE_MODS_EFFECTIVE);
    if (!key_is_repeatable(sym, n, ctrl)) { key_repeat_stop(w); return; }
    handle_key_press(w, sym, utf8, n, ctrl, shift);
}

static void keyboard_key(void *data, struct wl_keyboard *kbd, uint32_t serial,
                         uint32_t time, uint32_t key, uint32_t state) {
    (void)kbd; (void)time; (void)serial;
    browser_window *w = (browser_window *)data;
    /* last_serial for set_selection is set by keyboard_enter / ptr_button —
     * keyboard.key serials are NOT valid for wl_data_device.set_selection. */
    if (w->xkb_state == NULL) return;

    /* Releasing the held key (or any other key while it repeats) stops the repeat. */
    if (state != WL_KEYBOARD_KEY_STATE_PRESSED) {
        if (key == w->repeat_key) key_repeat_stop(w);
        key_released(w, key);
        return;
    }
    if (lock_used(w)) return;
    w->key_now = key;

    xkb_keysym_t sym = xkb_state_key_get_one_sym(w->xkb_state, key + 8);
    char utf8[16];
    int n = xkb_state_key_get_utf8(w->xkb_state, key + 8, utf8, sizeof utf8);
    int ctrl = xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_CTRL,
                                            XKB_STATE_MODS_EFFECTIVE);
    int shift = xkb_state_mod_name_is_active(w->xkb_state, XKB_MOD_NAME_SHIFT,
                                             XKB_STATE_MODS_EFFECTIVE);

    /* Route to the Freebug console when it holds keyboard focus (it has its own,
     * simpler editor key handling and does not use the main window's auto-repeat). */
    if (freebug_owns_surface(w, w->kbd_focus)) {
        key_repeat_stop(w);
        freebug_handle_key(w, sym, utf8, n, ctrl, shift);
        return;
    }

    handle_key_press(w, sym, utf8, n, ctrl, shift);

    /* Start (or restart, for a new key) auto-repeat for the keys that warrant it. */
    if (key_is_repeatable(sym, n, ctrl) &&
        w->xkb_keymap != NULL && xkb_keymap_key_repeats(w->xkb_keymap, key + 8))
        key_repeat_arm(w, key);
    else
        key_repeat_stop(w);
}

static void keyboard_modifiers(void *data, struct wl_keyboard *kbd, uint32_t s,
                               uint32_t mods_depressed, uint32_t mods_latched,
                               uint32_t mods_locked, uint32_t group) {
    (void)kbd; (void)s;
    browser_window *w = (browser_window *)data;
    if (w->xkb_state) {
        xkb_state_update_mask(w->xkb_state, mods_depressed, mods_latched, mods_locked, 0, 0, group);
    }
}
static void keyboard_repeat_info(void *d, struct wl_keyboard *kbd, int32_t rate, int32_t delay) {
    (void)kbd;
    browser_window *w = (browser_window *)d;
    /* rate is repeats/second (0 => repeat disabled); delay is ms before the first. */
    w->repeat_rate = rate > 0 ? rate : 0;
    w->repeat_delay = delay > 0 ? delay : 0;
}

const struct wl_keyboard_listener keyboard_listener = {
    .keymap = keyboard_keymap,
    .enter = keyboard_enter,
    .leave = keyboard_leave,
    .key = keyboard_key,
    .modifiers = keyboard_modifiers,
    .repeat_info = keyboard_repeat_info,
};
