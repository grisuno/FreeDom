/*
 * settings_page (stp_) -- the internal about:preferences page and the decoder of
 * what it submits. Contract: spec/settings_page.md.
 *
 * The page is the browser's own: its style and script are literals of this file,
 * and every string that is not (User-Agent, languages) is escaped. It references
 * nothing remote: no URL scheme but about: appears in it.
 */

#include "settings_page.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* --- bounded appender: once a write does not fit, every later one is a no-op --- */

typedef struct stp_buf {
    char  *b;
    size_t n, cap;
    int    bad;
} stp_buf;

static void put(stp_buf *o, const char *s) {
    if (o->bad) return;
    size_t l = strlen(s);
    if (l >= o->cap - o->n) { o->bad = 1; return; }
    memcpy(o->b + o->n, s, l);
    o->n += l;
    o->b[o->n] = '\0';
}

static void putf(stp_buf *o, const char *fmt, ...) {
    if (o->bad) return;
    size_t space = o->cap - o->n;
    va_list ap;
    va_start(ap, fmt);
    int r = vsnprintf(o->b + o->n, space, fmt, ap);
    va_end(ap);
    if (r < 0 || (size_t)r >= space) { o->bad = 1; o->b[o->n] = '\0'; return; }
    o->n += (size_t)r;
}

static void put_esc(stp_buf *o, const char *s) {
    char one[2] = { 0, 0 };
    for (; s != NULL && *s != '\0' && !o->bad; ++s) {
        switch (*s) {
            case '&':  put(o, "&amp;");  break;
            case '<':  put(o, "&lt;");   break;
            case '>':  put(o, "&gt;");   break;
            case '"':  put(o, "&quot;"); break;
            case '\'': put(o, "&#39;");  break;
            default:   one[0] = *s; put(o, one); break;
        }
    }
}

/* --- categories --- */

typedef struct stp_cat_info {
    const char *name;    /* id and query value */
    const char *title;   /* sidebar + heading */
    const char *icon;    /* SVG path data, 24x24, stroked */
} stp_cat_info;

static const stp_cat_info STP_CATS[STP_CAT_COUNT] = {
    { "general",  "General",
      "M12 15a3 3 0 1 0 0-6 3 3 0 0 0 0 6zM19.4 15a1.7 1.7 0 0 0 .3 1.8l.1.1a2 2 0 1 1-2.8 2.8l-.1-.1"
      "a1.7 1.7 0 0 0-1.8-.3 1.7 1.7 0 0 0-1 1.5V21a2 2 0 1 1-4 0v-.1a1.7 1.7 0 0 0-1.1-1.5 1.7 1.7 0 0 0"
      "-1.8.3l-.1.1a2 2 0 1 1-2.8-2.8l.1-.1a1.7 1.7 0 0 0 .3-1.8 1.7 1.7 0 0 0-1.5-1H3a2 2 0 1 1 0-4h.1"
      "a1.7 1.7 0 0 0 1.5-1.1 1.7 1.7 0 0 0-.3-1.8l-.1-.1a2 2 0 1 1 2.8-2.8l.1.1a1.7 1.7 0 0 0 1.8.3H9"
      "a1.7 1.7 0 0 0 1-1.5V3a2 2 0 1 1 4 0v.1a1.7 1.7 0 0 0 1 1.5 1.7 1.7 0 0 0 1.8-.3l.1-.1a2 2 0 1 1 "
      "2.8 2.8l-.1.1a1.7 1.7 0 0 0-.3 1.8V9a1.7 1.7 0 0 0 1.5 1H21a2 2 0 1 1 0 4h-.1a1.7 1.7 0 0 0-1.5 1z" },
    { "privacy",  "Privacy &amp; Security",
      "M12 22s8-4 8-10V5l-8-3-8 3v7c0 6 8 10 8 10z" },
    { "network",  "Network",
      "M12 2a10 10 0 1 0 0 20 10 10 0 0 0 0-20zM2 12h20M12 2a15 15 0 0 1 4 10 15 15 0 0 1-4 10 "
      "15 15 0 0 1-4-10 15 15 0 0 1 4-10z" },
    { "identity", "Identity",
      "M20 21v-2a4 4 0 0 0-4-4H8a4 4 0 0 0-4 4v2M12 11a4 4 0 1 0 0-8 4 4 0 0 0 0 8z" },
    { "about",    "About Freedom",
      "M12 22a10 10 0 1 0 0-20 10 10 0 0 0 0 20zM12 16v-4M12 8h.01" },
};

stp_cat stp_cat_from_name(const char *name, size_t n) {
    if (name == NULL) return STP_CAT_GENERAL;
    for (int c = 0; c < STP_CAT_COUNT; ++c)
        if (strlen(STP_CATS[c].name) == n && memcmp(STP_CATS[c].name, name, n) == 0) return (stp_cat)c;
    return STP_CAT_GENERAL;
}

const char *stp_cat_name(stp_cat c) {
    return (c >= 0 && c < STP_CAT_COUNT) ? STP_CATS[c].name : STP_CATS[STP_CAT_GENERAL].name;
}

/* --- tokens --- */

static int is_lower_hex(char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'); }

static int token_shape(const char *t) {
    if (t == NULL) return 0;
    for (size_t i = 0; i < STP_TOKEN_LEN; ++i)
        if (!is_lower_hex(t[i])) return 0;
    return t[STP_TOKEN_LEN] == '\0';
}

int stp_token_ok(const char *a, const char *b) {
    if (!token_shape(a) || !token_shape(b)) return 0;
    unsigned diff = 0;
    for (size_t i = 0; i < STP_TOKEN_LEN; ++i) diff |= (unsigned)(unsigned char)(a[i] ^ b[i]);
    return diff == 0;
}

void stp_token_from_bytes(const unsigned char bytes[STP_TOKEN_LEN / 2], char out[STP_TOKEN_LEN + 1]) {
    static const char hex[] = "0123456789abcdef";
    for (size_t i = 0; i < STP_TOKEN_LEN / 2; ++i) {
        out[2 * i]     = hex[bytes[i] >> 4];
        out[2 * i + 1] = hex[bytes[i] & 0x0f];
    }
    out[STP_TOKEN_LEN] = '\0';
}

/* --- page --- */

static const char STP_STYLE[] =
    ":root{--bg:#f9f9fb;--card:#fff;--text:#15141a;--dim:#5b5b66;--line:#e0e0e6;--accent:#0061e0;"
    "--accent-bg:#deeafc;--side:#f0f0f4;--ok:#017a40;--field:#fff}"
    "@media (prefers-color-scheme:dark){:root{--bg:#1c1b22;--card:#2b2a33;--text:#fbfbfe;--dim:#bfbfc9;"
    "--line:#45444f;--accent:#00ddff;--accent-bg:#003f55;--side:#23222b;--ok:#54ffbd;--field:#1c1b22}}"
    "html,body{margin:0;padding:0;background:var(--bg);color:var(--text);font-family:sans-serif;"
    "font-size:15px;line-height:1.4}"
    ".app{display:flex;min-height:100vh}"
    ".side{width:232px;flex:none;padding:24px 12px;background:var(--side);border-right:1px solid var(--line)}"
    ".brand{display:flex;align-items:center;gap:10px;font-size:19px;font-weight:700;padding:0 12px 22px}"
    ".brand svg{width:26px;height:26px}"
    "a.nav{display:flex;align-items:center;gap:12px;padding:9px 12px;margin:2px 0;border-radius:6px;"
    "color:var(--text);text-decoration:none}"
    "a.nav svg{width:20px;height:20px;flex:none}"
    "a.nav.on{background:var(--accent-bg);color:var(--accent);font-weight:600}"
    ".foot{color:var(--dim);font-size:12px;padding:24px 12px 0;line-height:1.5}"
    "main{flex:1;padding:24px 44px 48px;max-width:720px}"
    ".top{display:flex;justify-content:flex-end;margin:0 0 6px}"
    "#q{width:260px;padding:7px 10px;border:1px solid var(--line);border-radius:6px;background:var(--field);color:var(--text)}"
    "h1{font-size:24px;font-weight:600;margin:6px 0 18px}"
    ".group{background:var(--card);border:1px solid var(--line);border-radius:8px;padding:14px 20px 12px;margin:0 0 16px}"
    "h2{font-size:16px;font-weight:600;margin:0 0 4px}"
    ".hint{color:var(--dim);font-size:13px;margin:0 0 8px}"
    ".row{padding:5px 0}"
    ".sub{display:block;color:var(--dim);font-size:13px;margin:1px 0 0 24px}"
    ".sub.flat{margin-left:0}"
    ".field{display:block;margin:4px 0 10px}"
    ".field input{width:100%;box-sizing:border-box;padding:6px 8px;border:1px solid var(--line);border-radius:6px;"
    "background:var(--field);color:var(--text);font-family:monospace;font-size:13px}"
    ".geo{display:flex;gap:10px}.geo .field{flex:1}"
    "code{font-family:monospace;font-size:13px;background:var(--bg);border:1px solid var(--line);border-radius:4px;padding:1px 5px}"
    ".btn{display:inline-block;padding:7px 16px;border:1px solid var(--line);border-radius:6px;background:var(--bg);"
    "color:var(--text);font-size:14px;margin:6px 8px 4px 0}"
    ".btn.primary{background:var(--accent);border-color:var(--accent);color:var(--card);font-weight:600}"
    ".stats{display:flex;gap:12px;margin:6px 0 4px}"
    ".stat{flex:1;border:1px solid var(--line);border-radius:6px;padding:8px 12px}"
    ".stat b{display:block;font-size:20px}"
    ".stat span{color:var(--dim);font-size:12px}"
    "ul.fixed{margin:4px 0 2px;padding:0;list-style:none}"
    "ul.fixed li{display:flex;gap:8px;padding:4px 0}"
    "ul.fixed svg{width:16px;height:16px;flex:none;margin-top:2px}"
    "table.keys{border-collapse:collapse;width:100%}"
    "table.keys td{padding:5px 4px;border-bottom:1px solid var(--line)}"
    "table.keys td.k{width:40%;color:var(--dim);font-family:monospace;font-size:13px}"
    "#nores{color:var(--dim);padding:20px 0}";

/* Category switching without a reload and "Find in Settings". Progressive: without
 * it, the sidebar links reload the page on their category. */
static const char STP_SCRIPT[] =
    "(function(){"
    "var navs=document.querySelectorAll('a.nav'),secs=document.querySelectorAll('section.cat'),"
    "cats=document.querySelectorAll('input[name=cat]'),cur=document.body.getAttribute('data-cat'),"
    "q=document.getElementById('q'),nores=document.getElementById('nores');"
    "function each(l,f){for(var i=0;i<l.length;i++)f(l[i]);}"
    "function unfilter(){each(document.querySelectorAll('.row,.group'),function(r){r.hidden=false;});}"
    "function show(c){cur=c;unfilter();nores.hidden=true;"
    "each(secs,function(s){var on=s.id===c;s.hidden=!on;s.className=on?'cat on':'cat';});"
    "each(navs,function(a){a.className=a.getAttribute('data-cat')===c?'nav on':'nav';});"
    "each(cats,function(i){i.setAttribute('value',c);});}"
    "each(navs,function(a){a.addEventListener('click',function(e){e.preventDefault();"
    "if(q.value!==''){q.value='';}show(a.getAttribute('data-cat'));});});"
    "q.addEventListener('input',function(){var t=q.value.replace(/^\\s+|\\s+$/g,'').toLowerCase();"
    "if(t===''){show(cur);return;}var any=false;"
    "each(secs,function(s){var hit=false;"
    "each(s.querySelectorAll('.group'),function(g){var gh=false;var rows=g.querySelectorAll('.row');"
    "if(rows.length===0){gh=g.textContent.toLowerCase().indexOf(t)>=0;}"
    "each(rows,function(r){var m=r.textContent.toLowerCase().indexOf(t)>=0||"
    "g.querySelector('h2').textContent.toLowerCase().indexOf(t)>=0;r.hidden=!m;if(m)gh=true;});"
    "g.hidden=!gh;if(gh)hit=true;});"
    "s.hidden=!hit;s.className=hit?'cat on':'cat';if(hit)any=true;});"
    "each(navs,function(a){a.className='nav';});nores.hidden=any;});"
    "})();";

/* The check mark of an "always on" guarantee. */
#define STP_OK "<svg viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#017a40\" stroke-width=\"3\">" \
               "<path d=\"M5 12l5 5L20 7\"/></svg><span>"

static void open_form(stp_buf *o, const stp_state *s, const char *marker) {
    put(o, "<form method=\"get\" action=\"about:preferences\">");
    putf(o, "<input type=\"hidden\" name=\"tok\" value=\"%s\">", s->token);
    putf(o, "<input type=\"hidden\" name=\"cat\" value=\"%s\">", stp_cat_name(s->cat));
    if (marker != NULL) putf(o, "<input type=\"hidden\" name=\"f\" value=\"%s\">", marker);
}

static void checkbox(stp_buf *o, const char *name, int on, const char *label, const char *sub) {
    putf(o, "<div class=\"row\"><label><input type=\"checkbox\" name=\"%s\"%s> %s</label>",
         name, on ? " checked" : "", label);
    if (sub != NULL) putf(o, "<span class=\"sub\">%s</span>", sub);
    put(o, "</div>");
}

static void radio(stp_buf *o, const char *name, const char *value, int on, const char *label,
                  const char *sub) {
    putf(o, "<div class=\"row\"><label><input type=\"radio\" name=\"%s\" value=\"%s\"%s> %s</label>",
         name, value, on ? " checked" : "", label);
    if (sub != NULL) putf(o, "<span class=\"sub\">%s</span>", sub);
    put(o, "</div>");
}

static void open_section(stp_buf *o, const stp_state *s, stp_cat c) {
    int on = (s->cat == c);
    putf(o, "<section id=\"%s\" class=\"cat%s\"%s><h1>%s</h1>", STP_CATS[c].name, on ? " on" : "",
         on ? "" : " hidden", STP_CATS[c].title);
}

static void section_general(stp_buf *o, const stp_state *s) {
    open_section(o, s, STP_CAT_GENERAL);
    open_form(o, s, "general");
    put(o, "<div class=\"group\"><h2>Appearance</h2>"
           "<p class=\"hint\">The color scheme of the browser and of pages that offer a dark version.</p>");
    radio(o, "theme", "light", s->theme == STP_THEME_LIGHT, "Light", NULL);
    radio(o, "theme", "dark", s->theme == STP_THEME_DARK, "Dark",
          "Pages that support it switch to their dark colors.");
    radio(o, "theme", "sepia", s->theme == STP_THEME_SEPIA, "Sepia", "Warm paper colors for long reading.");
    checkbox(o, "force", s->force_colors, "Override the colors chosen by pages",
             "Every page uses the theme's colors.");
    put(o, "</div><div class=\"group\"><h2>Content</h2>"
           "<p class=\"hint\">Off by default: a page is text first. Sites you trust (allow.conf) always get "
           "their images and styles.</p>");
    checkbox(o, "img", s->images, "Load images on every site", NULL);
    checkbox(o, "css", s->author_css, "Apply page styles (CSS) on every site", NULL);
    checkbox(o, "reader", s->reader, "Distraction-free view",
             "Hides navigation and boilerplate and centers the text (Ctrl+D).");
    put(o, "</div></form><div class=\"group\"><h2>Zoom</h2>");
    putf(o, "<div class=\"row\">Current zoom: <b>%d%%</b><span class=\"sub flat\">Ctrl + and Ctrl &#8722; "
            "change it, Ctrl 0 resets it, or use the zoom row of the menu.</span></div></div>",
         s->zoom_pct);
    put(o, "</section>");
}

static void section_privacy(stp_buf *o, const stp_state *s, const idn_config *id) {
    open_section(o, s, STP_CAT_PRIVACY);
    open_form(o, s, "privacy");
    put(o, "<div class=\"group\"><h2>JavaScript</h2>"
           "<p class=\"hint\">Scripts run in a sandboxed process without network access, unless the site "
           "is on both allow.conf and js.conf.</p>");
    radio(o, "js", "off", s->js == STP_JS_OFF, "Off", "No page runs scripts.");
    radio(o, "js", "allowlist", s->js == STP_JS_ALLOWLIST, "Only on sites in js.conf (recommended)", NULL);
    radio(o, "js", "on", s->js == STP_JS_ON, "On every site", "The least private choice.");
    put(o, "</div><div class=\"group\"><h2>History</h2>");
    checkbox(o, "hist", s->remember_history, "Remember browsing history",
             "Stored encrypted on this device only. Turning it off also forgets it.");
    put(o, "</div><div class=\"group\"><h2>Third-party hosts of trusted sites</h2>"
           "<p class=\"hint\">When a site on allow.conf loads a stylesheet, a script or another resource "
           "from a different host, add that host to allow.conf so the site looks right. The certificate "
           "is still always verified; a host on block.conf stays blocked.</p>"
           "<input type=\"hidden\" name=\"aa\" value=\"1\">");
    unsigned aa = (id != NULL) ? id->auto_allow : 0u;
    checkbox(o, "aacss", (aa & IDN_AA_CSS) != 0, "Stylesheets (CSS)", NULL);
    checkbox(o, "aajs", (aa & IDN_AA_JS) != 0, "Scripts (JS)", NULL);
    checkbox(o, "aares", (aa & IDN_AA_RES) != 0, "Other resources (images, fonts, media, data)", NULL);
    put(o, "</div></form>");

    open_form(o, s, NULL);
    put(o, "<div class=\"group\"><h2>Saved data</h2>");
    putf(o, "<div class=\"row\">%zu history entries and %zu bookmarks, encrypted with a key derived "
            "on this device.</div>", s->history_len, s->bookmarks_len);
    put(o, "<input type=\"hidden\" name=\"clear\" value=\"1\">"
           "<button type=\"submit\" class=\"btn\">Clear history now</button></div></form>");

    put(o, "<div class=\"group\"><h2>Sites</h2>"
           "<p class=\"hint\">Your host lists, in plain text in the Freedom configuration directory. "
           "Add the current site from the site information panel (the badge at the left of the address) "
           "or with Ctrl+Shift+A (allow), Ctrl+Shift+J (JavaScript) and Ctrl+Shift+B (block).</p>"
           "<div class=\"stats\">");
    putf(o, "<div class=\"stat\"><b>%zu</b><span>trusted (allow.conf)</span></div>", s->n_allow);
    putf(o, "<div class=\"stat\"><b>%zu</b><span>may run JavaScript (js.conf)</span></div>", s->n_js);
    putf(o, "<div class=\"stat\"><b>%zu</b><span>blocked (block.conf)</span></div>", s->n_block);
    put(o, "</div></div>"
           "<div class=\"group\"><h2>Always on</h2>"
           "<p class=\"hint\">Guarantees that no setting turns off.</p><ul class=\"fixed\">"
           "<li>" STP_OK "TLS 1.3 with hybrid post-quantum key exchange (X25519MLKEM768) preferred; older "
           "cryptography only for sites you allowed.</span></li>"
           "<li>" STP_OK "Certificates are always verified, also on allowed sites.</span></li>"
           "<li>" STP_OK "Third-party trackers are blocked, and a remote page never reaches your local network.</span></li>"
           "<li>" STP_OK "Every page runs in its own sandboxed process with no access to the network or your files.</span></li>"
           "<li>" STP_OK "WebRTC is off: your IP address does not leak.</span></li>"
           "<li>" STP_OK "No telemetry, crash reports or update pings. Nothing leaves this computer by itself.</span></li>"
           "</ul></div></section>");
}

static void section_network(stp_buf *o, const stp_state *s) {
    open_section(o, s, STP_CAT_NETWORK);
    open_form(o, s, "network");
    put(o, "<div class=\"group\"><h2>Tor</h2>"
           "<p class=\"hint\">Needs a Tor proxy running on this computer. Takes effect on the next page load.</p>");
    checkbox(o, "tor", s->tor, "Route all traffic through Tor",
             ".onion addresses become reachable and every site sees a Tor exit instead of your address.");
    put(o, "</div><div class=\"group\"><h2>I2P</h2>"
           "<p class=\"hint\">Needs an I2P router with its HTTP proxy on this computer.</p>");
    checkbox(o, "i2p", s->i2p, "Reach .i2p sites through I2P", NULL);
    put(o, "</div></form></section>");
}

static void text_field(stp_buf *o, const char *label, const char *name, const char *value) {
    putf(o, "<label class=\"field\">%s<input type=\"text\" name=\"%s\" value=\"", label, name);
    put_esc(o, value);
    put(o, "\"></label>");
}

static void section_identity(stp_buf *o, const stp_state *s, const idn_config *id) {
    char lang[IDN_LANG_MAX];
    (void)idn_primary_language(id, lang, sizeof lang);
    int fixed = (id->geo_mode == IDN_GEO_FIXED);
    char lat[32] = "", lon[32] = "", acc[32] = "";
    if (fixed) {
        snprintf(lat, sizeof lat, "%.6f", id->geo_lat);
        snprintf(lon, sizeof lon, "%.6f", id->geo_lon);
        snprintf(acc, sizeof acc, "%.0f", id->geo_accuracy_m);
    }
    open_section(o, s, STP_CAT_IDENTITY);
    open_form(o, s, NULL);
    put(o, "<div class=\"group\"><h2>What sites see</h2>"
           "<p class=\"hint\">The default identity is the same for every Freedom user: that is what keeps "
           "you in the crowd. Anything you change here makes you easier to tell apart.</p><div class=\"row\">");
    text_field(o, "User-Agent (empty = Freedom default)", "ua", id->user_agent);
    put(o, "<span class=\"sub\">In use: <code>");
    put_esc(o, idn_user_agent(id));
    put(o, "</code></span></div><div class=\"row\">");
    text_field(o, "Languages, comma separated (empty = default)", "lang", id->languages);
    put(o, "<span class=\"sub\">Primary language in use: <code>");
    put_esc(o, lang);
    put(o, "</code></span></div></div><div class=\"group\"><h2>Location</h2>"
           "<p class=\"hint\">Only sites on both allow.conf and js.conf can ask, and they get exactly the "
           "place written here: no sensor and no network lookup is ever used. Leave the three boxes empty "
           "to turn it off.</p><div class=\"row geo\">");
    text_field(o, "Latitude", "lat", lat);
    text_field(o, "Longitude", "lon", lon);
    text_field(o, "Accuracy (m)", "acc", acc);
    putf(o, "</div><div class=\"row\">Currently: <b>%s</b></div></div>"
            "<button type=\"submit\" class=\"btn primary\">Save</button></form>",
         fixed ? "a fixed place" : "off");
    open_form(o, s, NULL);
    put(o, "<input type=\"hidden\" name=\"reset\" value=\"1\">"
           "<button type=\"submit\" class=\"btn\">Restore the Freedom default identity</button></form></section>");
}

static void section_about(stp_buf *o, const stp_state *s) {
    open_section(o, s, STP_CAT_ABOUT);
    put(o, "<div class=\"group\"><h2>Freedom</h2>"
           "<p class=\"hint\">A web browser written from scratch in C, private and secure by default. "
           "Zero telemetry: what cannot be audited does not get in.</p><ul class=\"fixed\">"
           "<li>" STP_OK "Network: libcurl and OpenSSL with post-quantum hybrid key exchange.</span></li>"
           "<li>" STP_OK "Pages: Lexbor parser and a CSS and layout engine of its own.</span></li>"
           "<li>" STP_OK "JavaScript: QuickJS-ng in a seccomp sandbox.</span></li>"
           "<li>" STP_OK "Text: HarfBuzz and FreeType, drawn with Cairo on Wayland.</li></ul></div>"
           "<div class=\"group\"><h2>Keyboard shortcuts</h2><table class=\"keys\">"
           "<tr><td class=\"k\">Ctrl+L</td><td>Address bar</td></tr>"
           "<tr><td class=\"k\">Ctrl+T / Ctrl+W</td><td>New tab / close tab</td></tr>"
           "<tr><td class=\"k\">Ctrl+Shift+T</td><td>Reopen closed tab</td></tr>"
           "<tr><td class=\"k\">Ctrl+Tab, Ctrl+1&#8230;9</td><td>Switch tab</td></tr>"
           "<tr><td class=\"k\">Alt+&#8592; / Alt+&#8594;</td><td>Back / forward</td></tr>"
           "<tr><td class=\"k\">Ctrl+R, F5</td><td>Reload</td></tr>"
           "<tr><td class=\"k\">Ctrl+F, F3</td><td>Find in page</td></tr>"
           "<tr><td class=\"k\">Ctrl+B</td><td>Bookmark this page</td></tr>"
           "<tr><td class=\"k\">Ctrl+D</td><td>Distraction-free view</td></tr>"
           "<tr><td class=\"k\">Ctrl+I</td><td>Images on this session</td></tr>"
           "<tr><td class=\"k\">Ctrl + / Ctrl &#8722; / Ctrl 0</td><td>Zoom</td></tr>"
           "<tr><td class=\"k\">Ctrl+P / Ctrl+Shift+P</td><td>Save as PDF / PNG</td></tr>"
           "<tr><td class=\"k\">F12</td><td>Freebug console</td></tr>"
           "</table></div></section>");
    (void)s;
}

size_t stp_render(const stp_state *s, char *out, size_t cap) {
    if (out == NULL || cap == 0) return 0;
    out[0] = '\0';
    if (s == NULL) return 0;
    stp_state st = *s;
    if (st.cat < 0 || st.cat >= STP_CAT_COUNT) st.cat = STP_CAT_GENERAL;
    if (!token_shape(st.token)) st.token[0] = '\0';
    idn_config def;
    idn_defaults(&def);
    const idn_config *id = (st.identity != NULL) ? st.identity : &def;

    stp_buf o = { out, 0, cap, 0 };
    putf(&o, "<!doctype html><html lang=\"en\"><head><meta charset=\"utf-8\"><title>Settings</title>"
             "<meta name=\"color-scheme\" content=\"light dark\"><style>%s</style></head>"
             "<body data-cat=\"%s\"><div class=\"app\"><nav class=\"side\"><div class=\"brand\">"
             "<svg viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"#0061e0\" stroke-width=\"2\">"
             "<path d=\"%s\"/><path d=\"M9 12l2 2 4-4\"/></svg>Freedom</div>",
         STP_STYLE, stp_cat_name(st.cat), STP_CATS[STP_CAT_PRIVACY].icon);
    for (int c = 0; c < STP_CAT_COUNT; ++c) {
        putf(&o, "<a class=\"nav%s\" href=\"about:preferences?cat=%s\" data-cat=\"%s\">"
                 "<svg viewBox=\"0 0 24 24\" fill=\"none\" stroke=\"currentColor\" stroke-width=\"1.8\">"
                 "<path d=\"%s\"/></svg>%s</a>",
             st.cat == (stp_cat)c ? " on" : "", STP_CATS[c].name, STP_CATS[c].name, STP_CATS[c].icon,
             STP_CATS[c].title);
    }
    put(&o, "<div class=\"foot\">Settings are stored only in your encrypted local profile and apply "
            "at once.</div></nav><main><div class=\"top\">"
            "<input type=\"text\" id=\"q\" placeholder=\"Find in Settings\"></div>"
            "<p id=\"nores\" hidden>No settings match your search.</p>");
    section_general(&o, &st);
    section_privacy(&o, &st, id);
    section_network(&o, &st);
    section_identity(&o, &st, id);
    section_about(&o, &st);
    putf(&o, "</main></div><script>%s</script></body></html>", STP_SCRIPT);
    if (o.bad) { out[0] = '\0'; return 0; }
    return o.n;
}

/* --- submission decoder --- */

static int hexval(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

/* Percent-decodes s[0..n) into out (cap bytes, terminated); '+' is a space. Returns 0,
 * or -1 when it does not fit or carries a malformed escape or a NUL. */
static int decode(const char *s, size_t n, char *out, size_t cap) {
    size_t o = 0;
    for (size_t i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '+') c = ' ';
        else if (c == '%') {
            if (i + 2 >= n) return -1;
            int h = hexval(s[i + 1]), l = hexval(s[i + 2]);
            if (h < 0 || l < 0) return -1;
            c = (char)(h * 16 + l);
            i += 2;
        }
        if (c == '\0' || o + 1 >= cap) return -1;
        out[o++] = c;
    }
    out[o] = '\0';
    return 0;
}

typedef struct stp_box {
    const char *key;
    unsigned    bit;
    stp_cat     section;
} stp_box;

static const stp_box STP_BOXES[] = {
    { "force",  STP_SET_FORCE,   STP_CAT_GENERAL },
    { "img",    STP_SET_IMAGES,  STP_CAT_GENERAL },
    { "css",    STP_SET_CSS,     STP_CAT_GENERAL },
    { "reader", STP_SET_READER,  STP_CAT_GENERAL },
    { "hist",   STP_SET_HISTORY, STP_CAT_PRIVACY },
    { "tor",    STP_SET_TOR,     STP_CAT_NETWORK },
    { "i2p",    STP_SET_I2P,     STP_CAT_NETWORK },
};
#define STP_NBOX (sizeof STP_BOXES / sizeof STP_BOXES[0])

static int *box_field(stp_changes *c, unsigned bit) {
    switch (bit) {
        case STP_SET_FORCE:   return &c->force_colors;
        case STP_SET_IMAGES:  return &c->images;
        case STP_SET_CSS:     return &c->author_css;
        case STP_SET_READER:  return &c->reader;
        case STP_SET_HISTORY: return &c->remember_history;
        case STP_SET_TOR:     return &c->tor;
        default:              return &c->i2p;
    }
}

static int is_identity_key(const char *k) {
    static const char *const keys[] = { "ua", "lang", "geo", "lat", "lon", "acc", "aa", "aacss", "aajs",
                                        "aares", "reset" };
    for (size_t i = 0; i < sizeof keys / sizeof keys[0]; ++i)
        if (strcmp(k, keys[i]) == 0) return 1;
    return 0;
}

#define STP_KEY_MAX 16
#define STP_VAL_MAX 64

void stp_parse(const char *query, const char *token, stp_changes *out) {
    if (out == NULL) return;
    memset(out, 0, sizeof *out);
    out->cat = STP_CAT_GENERAL;
    if (query == NULL) return;

    /* Pass 1: the category (always) and the token (gate for everything else). */
    int tok_seen = 0, tok_good = 0;
    for (const char *p = query; *p != '\0' && *p != '#';) {
        size_t sl = strcspn(p, "&#");
        const char *eq = memchr(p, '=', sl);
        char key[STP_KEY_MAX], val[STP_VAL_MAX];
        if (eq != NULL && decode(p, (size_t)(eq - p), key, sizeof key) == 0
            && decode(eq + 1, sl - (size_t)(eq - p) - 1, val, sizeof val) == 0) {
            if (strcmp(key, "cat") == 0) out->cat = stp_cat_from_name(val, strlen(val));
            else if (strcmp(key, "tok") == 0) {
                tok_good = !tok_seen && stp_token_ok(val, token);
                tok_seen = 1;   /* a second tok voids the first: no ambiguity */
            }
        }
        p += sl;
        if (*p == '&') ++p;
    }
    if (!tok_good) return;
    out->token_ok = 1;

    /* Pass 2: the values. */
    unsigned sections = 0;   /* bit per stp_cat whose full form was submitted */
    unsigned present = 0;    /* STP_SET bits of boxes sent as checked */
    for (const char *p = query; *p != '\0' && *p != '#';) {
        size_t sl = strcspn(p, "&#");
        const char *eq = memchr(p, '=', sl);
        char key[STP_KEY_MAX], val[STP_VAL_MAX];
        int ok_key = (eq != NULL) ? decode(p, (size_t)(eq - p), key, sizeof key) == 0 : 0;
        int ok_val = ok_key && decode(eq + 1, sl - (size_t)(eq - p) - 1, val, sizeof val) == 0;
        if (ok_key && is_identity_key(key)) out->identity = 1;
        if (ok_val) {
            if (strcmp(key, "f") == 0) {
                for (int c = 0; c < STP_CAT_COUNT; ++c)
                    if (strcmp(val, STP_CATS[c].name) == 0) sections |= 1u << c;
            } else if (strcmp(key, "theme") == 0) {
                int t = strcmp(val, "light") == 0 ? STP_THEME_LIGHT : strcmp(val, "dark") == 0 ? STP_THEME_DARK
                      : strcmp(val, "sepia") == 0 ? STP_THEME_SEPIA : -1;
                if (t >= 0) { out->theme = (stp_theme)t; out->set |= STP_SET_THEME; }
            } else if (strcmp(key, "js") == 0) {
                int j = strcmp(val, "off") == 0 ? STP_JS_OFF : strcmp(val, "allowlist") == 0 ? STP_JS_ALLOWLIST
                      : strcmp(val, "on") == 0 ? STP_JS_ON : -1;
                if (j >= 0) { out->js = (stp_js)j; out->set |= STP_SET_JS; }
            } else if (strcmp(key, "clear") == 0 && strcmp(val, "1") == 0) {
                out->clear_history = 1;
            } else {
                for (size_t b = 0; b < STP_NBOX; ++b)
                    if (strcmp(key, STP_BOXES[b].key) == 0) present |= STP_BOXES[b].bit;
            }
        }
        p += sl;
        if (*p == '&') ++p;
    }
    for (size_t b = 0; b < STP_NBOX; ++b) {
        unsigned bit = STP_BOXES[b].bit;
        int on = (present & bit) != 0;
        if (on || (sections & (1u << STP_BOXES[b].section)) != 0) {
            out->set |= bit;
            *box_field(out, bit) = on;
        }
    }
}
