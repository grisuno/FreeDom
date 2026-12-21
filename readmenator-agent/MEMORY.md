# Project Memory

> Cross-session context for agents. Sections 1-6 are regenerated from the source tree with zero LLM tokens: declared rules are quoted verbatim with `file:line`, measured baselines come from the scan. Section 7 is written by agents and humans and is preserved across rebuilds.

Generated from 701 files at commit `810f50161ece`. Read this first, then `readmenator-wiki/index.md`, then `readmenator . ask "<question>"` for anything specific.

## 1. Purpose and domain

- What it is: badge (green shield = TLS 1.3 with hybrid post-quantum key exchange), host highlighted in the (`README.md:6`)
- Domain vocabulary (term, files): `one` (353), `null` (336), `spec` (298), `size` (279), `max` (274), `not` (270), `const` (268), `out` (265), `include` (254), `its` (252), `free` (238), `freedom` (235), `char` (227), `static` (218), `void` (213)
- Subsystem `src: tab_internal`: 108 files, core `src/tab_internal.h`: tab_iobuf: Batched pipe I/O for the view codec. write_view/read_view move one int32 block and...
- Subsystem `include: tab`: 104 files, core `include/tab.h`: tab_hist_op: One history operation the page's JS performed (spec/js_dom.md 7e): pushState...
- Subsystem `src: css_internal`: 72 files, core `src/css_internal.h`: css_cq: @container conditions (spec/css_mq.md): a rule inside one is kept and gated per element....
- Subsystem `src: page_view_internal`: 61 files, core `src/page_view_internal.h`: pv_ptrmap: A small open-addressed map pointer -> int: the per-element verdict on a generated box...
- Subsystem `src: bui_chrome`: 44 files, core `gui/bui_chrome.c`: tab_path: void bui_round_rect(cairo_t *cr, double x, double y, double w, double h, double r) {...
- Subsystem `src: ext_api`: 44 files, core `src/ext_api.c`: sl_from: char **g = (char **)realloc(l->v, (l->n + 1) * sizeof *g); if (g == NULL) return -1...
- Subsystem `src: text_shape`: 36 files, core `src/text_shape.c`: ft_lib: A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo...
- Subsystem `src: secure_fetch`: 34 files, core `src/secure_fetch.c`: tls_capture: Snapshot of the negotiated TLS state. curl exposes the live SSL* only while a...
- Business rules that the code cannot show live in section 7: record them there.

## 2. Workflow

Detected commands:
- `python -m pytest -q` (tests/ layout)
- `make all` (Makefile)
- `make install` (Makefile)
- `make test` (Makefile)
- `make fuzz-mkc` (Makefile)
- `make fuzz-bb` (Makefile)
- `make fuzz-ek` (Makefile)
- `make itest` (Makefile)
- `make asan-browser` (Makefile)
- `make asan` (Makefile)
- `make asan-run` (Makefile)
- `make fuzz` (Makefile)

Session protocol:
1. Start: read this file, then `readmenator . fresh` (exit 1 means run `readmenator . --rebuild`).
2. Orient: `readmenator-wiki/index.md`; for a question use `readmenator . ask "<question>"` (local = entities + sources, `--global` = community reports).
3. Before editing a file: `grep -n '<file>' readmenator-agent/GOTCHAS.md readmenator-agent/SECURITY.md`.
4. After the change: run the tests above, then `readmenator . --rebuild` so the maps, wiki, and this file stay true.
5. End: record decisions, business rules, and gotchas with `readmenator . remember "<note>" --kind decision`.

## 3. Rules and constraints

Declared:
- Pure C11 only. Headers reject C++ via `#error`. (`AGENTS.md:17`)
- Fail closed. Doubt means reject. No convenience downgrade. (`AGENTS.md:18`)
- No new deps without attack-surface reduction argument. Never liboqs/oqsprovider. OpenSSL 3.5+ native only. (`AGENTS.md:19`)
- No `io_uring` inside confined worker (`tab`/renderer). Blocked pipes only. Bypass seccomp otherwise. (`AGENTS.md:20`)
- Every new `pv_run`/`pv_box_def`/`rd_block` field crosses `write_view`/`read_view` in `src/tab.c`. Check `TAB_WIRE_*` constants. Run `make drift`. (`AGENTS.md:21`)
- Shared struct growth requires `make clean` rebuild. Makefile tracks no header deps. (`AGENTS.md:22`)
- `-fvisibility=hidden` invariant. Never remove. HarfBuzz allocator guard. (`AGENTS.md:23`)
- No magic numbers. Policy tunables live in `include/freedom_config.h` as `FC_*` with why-comment. Contract bounds live in module header. (`AGENTS.md:24`)
- No absolute paths. No emojis in code. English identifiers. (`AGENTS.md:25`)
- V-001 malloc(len+1) SIZE_MAX guard. V-002 calloc for arrays + zero-init stack views. V-003 chained fixed blocks for unbounded accumulators. V-004 snprintf truncation check. (`AGENTS.md:26`)
- `make drift` green before `make test`. Drops gate `make drops` green. New bad-value fails build. (`AGENTS.md:27`)
- Plans are hypotheses. Verify every file path and symbol against source before acting. (`AGENTS.md:28`)
- Log mechanism not incident in fix notes. State generalized error category. (`AGENTS.md:29`)

Measured baseline:
- Security findings at medium or above: 0 (see `readmenator-agent/SECURITY.md`); do not add new ones.
- Dependency cycles: 1; layer violations: 30 (see `readmenator-agent/GOTCHAS.md`).

## 4. Style norms

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- c: 474 files, 9621 symbols; docstrings on 28% of symbols; functions snake_case (98%); types PascalCase (2%); median file 189 lines, max 7360.
- h: 199 files, 4148 symbols; docstrings on 30% of symbols; functions snake_case (99%); types PascalCase (0%); median file 62 lines, max 1476.
- py: 19 files, 72 symbols; docstrings on 17% of symbols; functions snake_case (100%); median file 123 lines, max 345.
- sh: 5 files, 0 symbols; median file 10 lines, max 90.
- Tests: 150 files under tests; follow the existing naming (e.g. `itest_secure_fetch.c`).

## 5. Minimum deliverables

Declared:
- none declared in instruction files (add them to AGENTS.md or record them in section 7)

Measured baseline:
- Tests pass: `python -m pytest -q`.
- Docstring coverage stays at or above 28%.
- No new security findings at medium or above (current: 0).
- No new dependency cycles (current: 1).
- Files stay under 300 lines where possible (`readmenator . lint`).
- Docs refreshed: `readmenator . --rebuild`, and decisions recorded in section 7.

## 6. Risks to respect

- God nodes (changes ripple widely): `gui/bui_window.h`, `gui/bui_shared.h`, `src/tab_internal.h`, `include/css.h`, `include/js_sandbox.h`
- Hotspots (complex and central): `gui/bui_window.h`, `gui/bui_shared.h`, `src/tab_internal.h`, `tests/test_css.c`, `tests/test_js_dom.c`
- Cycle: `include/js_dom.h` -> `include/js_location.h` -> `include/js_dom.h`
- Full blast radius: `readmenator-agent/GOTCHAS.md`; findings: `readmenator-agent/SECURITY.md`.

## 7. Session log (preserved across rebuilds)

Append with `readmenator . remember "<note>" --kind <kind>` (kinds: business, decision, rule, workflow, style, deliverable, gotcha, todo, note) or the MCP tool `readmenator.remember`. Record business rules, decisions and their reasons, workflow changes, and anything the next session must not rediscover.

<!-- readmenator:memory:notes:begin -->
<!-- readmenator:memory:notes:end -->
