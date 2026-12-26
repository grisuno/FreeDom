# tools

*Community 20 | 5 files | cohesion 1.00*

## Definition

This community groups 5 file(s) rooted at `tools` with dominant language py (cohesion 1.00). Central symbols: `act`, `drag`, `drive`, `firefox`, `in_firefox`, `in_freedom`, `main`, `one_page`. Core file: `tools/hitparity.py` (6 symbols). Documented purpose: guiscroll -- what one frame costs in the REAL Freedom window while the user scrolls.  guitime measures "navigate -> painted and idle"; this measures the frames .

## Files

| File | Language | Layer | Symbols | Doc |
|------|----------|-------|---------|-----|
| `tools/guiscroll.py` | py | utility | 4 | yes |
| `tools/guishot.py` | py | utility | 4 | yes |
| `tools/guistall.py` | py | utility | 5 | yes |
| `tools/guitime.py` | py | utility | 3 | yes |
| `tools/hitparity.py` | py | utility | 6 | yes |

## Key Symbols

- `phase_ms` (function, `tools/guiscroll.py:38`) `def phase_ms(line, phase)`
- `one_page` (function, `tools/guiscroll.py:48`) `def one_page(binary, page, env, prof, tmp, notches, hover)`
- `main` (function, `tools/guiscroll.py:95`) `def main()`
- `procs_display` (function, `tools/guiscroll.py:149`) `def procs_display(procs)` - The X display guitime.start_display put Xvfb on (it is the second process's argv).
- `xdo` (function, `tools/guishot.py:47`) `def xdo(env)`
- `drag` (function, `tools/guishot.py:52`) `def drag(xenv, spec)`
- `act` (function, `tools/guishot.py:64`) `def act(xenv, spec)` - One step of --act.
- `main` (function, `tools/guishot.py:94`) `def main()`
- `phases_of` (function, `tools/guistall.py:37`) `def phases_of(lines)`
- `drive` (function, `tools/guistall.py:49`) `def drive(xenv)`
- `xdo` (function, `tools/guistall.py:50`) `def xdo()`
- `one_page` (function, `tools/guistall.py:66`) `def one_page(a, url, env, tmp)`
- `main` (function, `tools/guistall.py:95`) `def main()`
- `start_display` (function, `tools/guitime.py:34`) `def start_display(workdir)` - Starts Xvfb and a nested weston; returns (env, processes) or None when unavailable.
- `one_run` (function, `tools/guitime.py:67`) `def one_run(binary, page, env, hosts_dir, tmp)`
- `main` (function, `tools/guitime.py:96`) `def main()`
- `with_probe` (function, `tools/hitparity.py:45`) `def with_probe(page, tmp)`
- `in_freedom` (function, `tools/hitparity.py:54`) `def in_freedom(binary, page, env, hosts, tmp)`
- `firefox` (function, `tools/hitparity.py:90`) `def firefox()`
- `in_firefox` (function, `tools/hitparity.py:105`) `def in_firefox(drv, page, got)`
- `score` (function, `tools/hitparity.py:117`) `def score(kind, page, mine, theirs, verbose)`
- `main` (function, `tools/hitparity.py:125`) `def main()`

## Internal vs External Edges

- Internal resolved imports (EXTRACTED): 4
- Cross-boundary resolved imports (EXTRACTED): 0

## Connections

- No cross-community bridges recorded. This community is self-contained.

## Risks

- No scoped security, taint, cycle, or layer risks.

## Open Questions

- What would break if the most connected file in tools changed?
- Should tools be split, given cohesion 1.00?

## Sources

- `tools/guiscroll.py`
- `tools/guishot.py`
- `tools/guistall.py`
- `tools/guitime.py`
- `tools/hitparity.py`
