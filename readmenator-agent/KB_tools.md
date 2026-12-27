# Subsystem: tools

## tools/apigaps.py
- Doc: What the page platform of Firefox has and Freedom lacks (`make api-gaps`, spec/js_web.md 12).
- Layer: utility
- Language: py
- Symbols:
  - `firefox` (function, line 20) `def firefox(url)`
  - `freedom` (function, line 26) `def freedom(url)`
  - `main` (function, line 36) `def main()`

## tools/cert_logs.py
- Doc: Generate src/cert_log_known.c: cert_logs.py CTKnownLogs.h ROOTS_DIR > out (spec/cert_log.md).
- Layer: utility
- Language: py
- Symbols:
  - `c_bytes` (function, line 6) `def c_bytes(raw, pad)`
  - `logs` (function, line 11) `def logs(text)`
  - `roots` (function, line 30) `def roots(folder)`
  - `main` (function, line 42) `def main()`

## tools/changelog.py
- Doc: Release notes from git: what was committed between each tag and the one before it (make changelog).
- Layer: utility
- Language: py
- Symbols:
  - `git` (function, line 14) `def git()`
  - `section` (function, line 18) `def section(name, date, old, new)`
  - `version` (function, line 33) `def version(row)`
  - `main` (function, line 37) `def main()`

## tools/csplit.py
- Doc: Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith)....
- Layer: utility
- Language: py
- Symbols:
  - `skip_ws_comments` (function, line 43) `def skip_ws_comments(j)`
  - `strip_comments` (function, line 124) `def strip_comments(s)`
  - `strip_strings` (function, line 129) `def strip_strings(s)`
  - `unit_of` (function, line 167) `def unit_of(line)`
  - `unstatic` (function, line 198) `def unstatic(s)`

## tools/css_props.py
- Doc: css_props -- the CSSOM property tables of Firefox 153 (spec/js_cssom.md).
- Layer: utility
- Language: py
- Symbols:
  - `cstr` (function, line 25) `def cstr(s)`
  - `main` (function, line 29) `def main()`

## tools/emoji_table.js
- Doc: Prints src/emoji_pres.inc: the ranges with the Unicode property Emoji_Presentation (make...
- Layer: utility
- Language: js

## tools/fbench.py
- Doc: fbench -- turn the PNG pairs `make parity` leaves behind into something you can act on.
- Layer: utility
- Language: py
- Symbols:
  - `load_baseline` (function, line 53) `def load_baseline()`
  - `load_current` (function, line 66) `def load_current()`
  - `luma` (function, line 79) `def luma(img)`
  - `bands` (function, line 83) `def bands(fd, ff, band)`
  - `sbs` (function, line 95) `def sbs(name, start, nrows)`
  - `publish_readme` (function, line 114) `def publish_readme(name, score)`
  - `run_timer` (function, line 140) `def run_timer(tool, pages, runs)`
  - `load_timing_baseline` (function, line 158) `def load_timing_baseline()`
  - `publish_timing` (function, line 171) `def publish_timing(rows)`
  - `timing` (function, line 193) `def timing(names, runs, readme)`
  - `main` (function, line 227) `def main()`

## tools/ffbreaks.py
- Doc: ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c.
- Layer: utility
- Language: py
- Symbols:
  - `samples` (function, line 55) `def samples()`
  - `main` (function, line 68) `def main()`

## tools/ffgeom.py
- Doc: ffgeom -- Firefox geometry as TEXT, no image reading.
- Layer: utility
- Language: py
- Symbols:
  - `load_rows` (function, line 116) `def load_rows(path)`
  - `lum` (function, line 169) `def lum(p)`
  - `_word_reader` (function, line 173) `def _word_reader(path)`
  - `decode` (function, line 239) `def decode(path)`
  - `_append_probe` (function, line 254) `def _append_probe(src, script)`
  - `probe` (function, line 265) `def probe(page, selector, out_html)`
  - `height_probe` (function, line 279) `def height_probe(page, out_html)`
  - `height` (function, line 292) `def height(path)`
  - `main` (function, line 301) `def main(argv)`
  - `lum_at` (function, line 181) `def lum_at(x, y)`
  - `bit` (function, line 206) `def bit(grid_row, cell, origin)`
  - `word` (function, line 209) `def word(grid_row, origin)`

## tools/fflive.py
- Doc: fflive -- a live page in Firefox at the size of Freedom's window, to compare against it.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 23) `def main()`

## tools/ffq.py
- Doc: ffq -- ask Firefox what it computed, as TEXT.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 22) `def main()`

## tools/ffshot.py
- Doc: ffshot -- full-page Firefox screenshot at a FIXED viewport, for `make parity`/`make wpt`.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 24) `def main()`

## tools/fftime.py
- Doc: fftime -- Firefox's time from "navigate" to "painted and idle", for `make fbench`.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 38) `def main()`

## tools/gconsole.py
- Doc: gconsole -- what a live page's console says in Freedom's window and not in Firefox.
- Layer: utility
- Language: py
- Symbols:
  - `key` (function, line 22) `def key(line)`
  - `freedom` (function, line 28) `def freedom(url, wait, shot, tmp, binary)`
  - `firefox` (function, line 43) `def firefox(url, wait)`
  - `main` (function, line 49) `def main()`

## tools/gen_psl.c
- Doc: sort_unique: v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap *...
- Layer: utility
- Language: c
- Symbols:
  - `vec` (struct, line 21)
  - `vec_push` (function, line 27) `static void vec_push(vec *v, const char *s)`
  - `cmp_str` (function, line 38) `static int cmp_str(const void *a, const void *b)`
  - `sort_unique` (function, line 43) `static void sort_unique(vec *v)`
  - `ascii_lower` (function, line 55) `static void ascii_lower(char *s)`
  - `emit` (function, line 61) `static void emit(const char *name, vec *v)`
  - `main` (function, line 67) `int main(int argc, char **argv)`
  - `_POSIX_C_SOURCE` (macro, line 15) `#define _POSIX_C_SOURCE`

## tools/gen_shims.c
- Layer: utility
- Language: c
- Symbols:
  - `main` (function, line 10) `int main(int argc, char **argv)`

## tools/guiscroll.py
- Doc: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime...
- Layer: utility
- Language: py
- Symbols:
  - `phase_ms` (function, line 38) `def phase_ms(line, phase)`
  - `one_page` (function, line 48) `def one_page(binary, page, env, prof, tmp, notches, hover)`
  - `main` (function, line 95) `def main()`
  - `procs_display` (function, line 149) `def procs_display(procs)`
- Depends on: `tools/guitime.py`

## tools/guishot.py
- Doc: guishot -- a picture of the REAL Freedom window for the README.
- Layer: utility
- Language: py
- Symbols:
  - `xdo` (function, line 47) `def xdo(env)`
  - `drag` (function, line 52) `def drag(xenv, spec)`
  - `act` (function, line 64) `def act(xenv, spec)`
  - `main` (function, line 94) `def main()`
- Depends on: `tools/guitime.py`

## tools/guistall.py
- Doc: guistall -- how long the REAL Freedom window stops answering while the user interacts....
- Layer: utility
- Language: py
- Symbols:
  - `phases_of` (function, line 37) `def phases_of(lines)`
  - `drive` (function, line 49) `def drive(xenv)`
  - `one_page` (function, line 66) `def one_page(a, url, env, tmp)`
  - `main` (function, line 95) `def main()`
  - `xdo` (function, line 50) `def xdo()`
- Depends on: `tools/guitime.py`

## tools/guitime.py
- Doc: guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle".
- Layer: utility
- Language: py
- Symbols:
  - `start_display` (function, line 34) `def start_display(workdir)`
  - `one_run` (function, line 67) `def one_run(binary, page, env, hosts_dir, tmp)`
  - `main` (function, line 96) `def main()`
- Imported by: `tools/guiscroll.py`, `tools/guishot.py`, `tools/guistall.py`, `tools/hitparity.py`

## tools/hitparity.py
- Doc: hitparity -- does an event land where Firefox would put it?
- Layer: utility
- Language: py
- Symbols:
  - `with_probe` (function, line 45) `def with_probe(page, tmp)`
  - `in_freedom` (function, line 54) `def in_freedom(binary, page, env, hosts, tmp)`
  - `firefox` (function, line 90) `def firefox()`
  - `in_firefox` (function, line 105) `def in_firefox(drv, page, got)`
  - `score` (function, line 117) `def score(kind, page, mine, theirs, verbose)`
  - `main` (function, line 125) `def main()`
- Depends on: `tools/guitime.py`

## tools/idl_dump.js
- Layer: utility
- Language: js
- Symbols:
  - `walk` (function, line 2)

## tools/idl_lengths.py
- Doc: idl_lengths -- the `length` Firefox 153 gives each platform function, where Freedom's differs.
- Layer: utility
- Language: py
- Symbols:
  - `load` (function, line 18) `def load(path)`
  - `keep` (function, line 28) `def keep(key)`
  - `main` (function, line 37) `def main()`

## tools/idl_parents.py
- Doc: idl_parents -- the interface each Firefox 153 interface inherits from (WebIDL `: Parent`).
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 32) `def main()`

## tools/mutate.py
- Doc: mutate -- compile-time mutation testing for the CMocka suites.
- Layer: utility
- Language: py
- Symbols:
  - `line_sites` (function, line 41) `def line_sites(text)`
  - `mutate_line` (function, line 75) `def mutate_line(line, op)`
  - `find_modules` (function, line 107) `def find_modules(root)`
  - `run_make` (function, line 116) `def run_make(root, target)`
  - `run_bin` (function, line 125) `def run_bin(path)`
  - `main` (function, line 137) `def main(argv)`

## tools/parity_report.py
- Doc: The parity score as a release publishes it and as CI holds it (spec/parity.md, "Published...
- Layer: utility
- Language: py
- Symbols:
  - `load` (function, line 16) `def load(path)`
  - `accepted` (function, line 24) `def accepted()`
  - `gate` (function, line 37) `def gate(base_path, now_path)`
  - `publish` (function, line 51) `def publish(now_path, out_path, version)`
  - `main` (function, line 74) `def main()`

## tools/pngdiff.c
- Doc: pd_reader_open: Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so *...
- Layer: utility
- Language: c
- Symbols:
  - `pd_profile` (struct, line 65)
  - `pd_reader` (struct, line 71)
  - `height` (type_alias, line 64) `typedef struct pd_profile { uint32_t width, height;`
  - `pd_reader_close` (function, line 79) `static void pd_reader_close(pd_reader *r)`
  - `pd_reader_open` (function, line 88) `static int pd_reader_open(pd_reader *r, const char *path)`
  - `png_set_background` (function, line 116) `png_set_background(r->png, &(png_color_16)`
  - `pd_lum` (function, line 141) `static double pd_lum(const png_byte *p)`
  - `pd_rows` (function, line 147) `static uint32_t pd_rows(const pd_reader *r, uint32_t limit)`
  - `pd_background` (function, line 153) `static int pd_background(const char *path, uint32_t limit, double *out_bg)`
  - `pd_profile_of` (function, line 181) `static int pd_profile_of(const char *path, uint32_t limit, pd_profile *out)`
  - `pd_mae` (function, line 234) `static double pd_mae(const double *a, const double *b, size_t n)`
  - `main` (function, line 240) `int main(int argc, char **argv)`
  - `PD_COLS` (macro, line 57) `#define PD_COLS`
  - `PD_ROWS` (macro, line 58) `#define PD_ROWS`
  - `PD_INK_DELTA` (macro, line 63) `#define PD_INK_DELTA`

## tools/pngprof.py
- Doc: pngprof -- structural ink-profile dump for page screenshots.
- Layer: utility
- Language: py
- Symbols:
  - `load_rows` (function, line 41) `def load_rows(path)`
  - `lum` (function, line 95) `def lum(p)`
  - `render_glyph` (function, line 99) `def render_glyph(v)`
  - `main` (function, line 109) `def main(argv)`

## tools/prune.py
- Doc: prune -- cut a corpus page down to ONE subtree, keeping its whole ancestor chain.
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 21) `def main()`

## tools/snapshot.py
- Doc: Freeze a live page into one self-contained HTML file for `make parity`.
- Layer: utility
- Language: py
- Symbols:
  - `fetch` (function, line 18) `def fetch(url)`
  - `expand_imports` (function, line 32) `def expand_imports(css, base, depth)`
  - `inline_css` (function, line 49) `def inline_css(html, base)`
  - `main` (function, line 74) `def main()`
  - `repl` (function, line 35) `def repl(m)`
  - `repl` (function, line 50) `def repl(m)`

## tools/snapshot_age.py
- Doc: Report parity snapshots older than N days (stamped by tools/snapshot.py).
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 16) `def main()`

## tools/wirecheck.py
- Doc: Every int the worker writes for a box must be read once, at an index inside the array....
- Layer: utility
- Language: py
- Symbols:
  - `main` (function, line 14) `def main()`
