# Index (page 3 of 3)
Previous: [INDEX_p2.md](INDEX_p2.md)

| File | Purpose | Subsystem | Symbols | Used by |
|------|---------|-----------|---------|---------|
| `tools/apigaps.py` | What the page platform of Firefox has and Freedom lacks (`make api-gaps`, spec/js_web.md 12). | tools | 3 | 0 |
| `tools/cert_logs.py` | Generate src/cert_log_known.c: cert_logs.py CTKnownLogs.h ROOTS_DIR > out (spec/cert_log.md). | tools | 4 | 0 |
| `tools/changelog.py` | Release notes from git: what was committed between each tag and the one before it (make changelog). | tools | 4 | 0 |
| `tools/csplit.py` | Split one C translation unit into several by contract (CLAUDE.md section 3, anti-monolith).... | tools | 5 | 0 |
| `tools/css_props.py` | css_props -- the CSSOM property tables of Firefox 153 (spec/js_cssom.md). | tools | 2 | 0 |
| `tools/emoji_table.js` | Prints src/emoji_pres.inc: the ranges with the Unicode property Emoji_Presentation (make... | tools | 0 | 0 |
| `tools/fbench.py` | fbench -- turn the PNG pairs `make parity` leaves behind into something you can act on. | tools | 11 | 0 |
| `tools/ffbreaks.py` | ffbreaks -- where Firefox may break a line, as a fixture for tests/test_line_break.c. | tools | 2 | 0 |
| `tools/ffgeom.py` | ffgeom -- Firefox geometry as TEXT, no image reading. | tools | 12 | 0 |
| `tools/fflive.py` | fflive -- a live page in Firefox at the size of Freedom's window, to compare against it. | tools | 1 | 0 |
| `tools/ffq.py` | ffq -- ask Firefox what it computed, as TEXT. | tools | 1 | 0 |
| `tools/ffshot.py` | ffshot -- full-page Firefox screenshot at a FIXED viewport, for `make parity`/`make wpt`. | tools | 1 | 0 |
| `tools/fftime.py` | fftime -- Firefox's time from "navigate" to "painted and idle", for `make fbench`. | tools | 1 | 0 |
| `tools/gconsole.py` | gconsole -- what a live page's console says in Freedom's window and not in Firefox. | tools | 4 | 0 |
| `tools/gen_psl.c` | sort_unique: v->cap = v->cap ? v->cap * 2 : 1024; v->items = (char **)realloc(v->items, v->cap *... | tools | 8 | 0 |
| `tools/gen_shims.c` | - | tools | 1 | 0 |
| `tools/guiscroll.py` | guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime... | tools | 4 | 0 |
| `tools/guishot.py` | guishot -- a picture of the REAL Freedom window for the README. | tools | 4 | 0 |
| `tools/guistall.py` | guistall -- how long the REAL Freedom window stops answering while the user interacts.... | tools | 5 | 0 |
| `tools/guitime.py` | guitime -- how long the REAL Freedom window takes from "navigate" to "painted and idle". | tools | 3 | 4 |
| `tools/hitparity.py` | hitparity -- does an event land where Firefox would put it? | tools | 6 | 0 |
| `tools/idl_dump.js` | - | tools | 1 | 0 |
| `tools/idl_lengths.py` | idl_lengths -- the `length` Firefox 153 gives each platform function, where Freedom's differs. | tools | 3 | 0 |
| `tools/idl_parents.py` | idl_parents -- the interface each Firefox 153 interface inherits from (WebIDL `: Parent`). | tools | 1 | 0 |
| `tools/mutate.py` | mutate -- compile-time mutation testing for the CMocka suites. | tools | 6 | 0 |
| `tools/parity_report.py` | The parity score as a release publishes it and as CI holds it (spec/parity.md, "Published... | tools | 5 | 0 |
| `tools/pngdiff.c` | pd_reader_open: Opens `path` and normalises whatever colour type it carries into 8-bit RGB, so *... | tools | 15 | 0 |
| `tools/pngprof.py` | pngprof -- structural ink-profile dump for page screenshots. | tools | 4 | 0 |
| `tools/prune.py` | prune -- cut a corpus page down to ONE subtree, keeping its whole ancestor chain. | tools | 1 | 0 |
| `tools/snapshot.py` | Freeze a live page into one self-contained HTML file for `make parity`. | tools | 6 | 0 |
| `tools/snapshot_age.py` | Report parity snapshots older than N days (stamped by tools/snapshot.py). | tools | 1 | 0 |
| `tools/wirecheck.py` | Every int the worker writes for a box must be read once, at an index inside the array.... | tools | 1 | 0 |

