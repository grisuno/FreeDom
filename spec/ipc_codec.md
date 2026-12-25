# Spec: `ipc_codec` (tab wire drift lock)

## 1. Purpose

`write_view` (`src/tab_view_out.c`) and `read_view` (`src/tab_view_in.c`) carry every `pv_run`/`pv_box_def`/
`pv_cont_def` field over pipes. Past failures (4x) came from adding a struct
field without updating both sides, producing silent dead features. This spec
locks the codec against that class.

## 2. Contract

- Wire block widths defined once in `src/tab_internal.h`:
  `TAB_WIRE_HEAD_N=6`, `TAB_WIRE_A_N=40`, `TAB_WIRE_B_N=76`,
  `TAB_WIRE_BOX_F_N=211`, `TAB_WIRE_GRID_N=PV_GRID_TRACKS+1`,
  `TAB_WIRE_CONT_N=23+PV_GRID_TRACKS` (container table: 23 scalars + track sizes).
- (Tanda 145) the container record is 33 scalars + 3 × `PV_GRID_TRACKS`: the last two are the implicit
  column size and its minimum (`auto_col`, `auto_col_min`; the minimum is range-checked in `read_view`).
- `_Static_assert(TAB_WIRE_GRID_N == 9)` guards `PV_GRID_TRACKS` drift.
- `_Static_assert(FC_MAX_BOXES == BT_MAX_POSITIONED)` guards box cap coupling.
- `make drift` fails build when array literal width differs from constant.

## 3. Semantics

- Given a new display-list field, when added to struct, then same diff updates
  write block literal, read extraction, setter call, and `TAB_WIRE_*` if width
  changes.
- Given `make drift` red, when CI runs, then build fails before `make test`.
- No tags/versioning: worker is same binary via `/proc/self/exe`, so version
  skew cannot occur. Added complexity would be dead code.

## 4. Security guarantees

- Anti-amplification caps unchanged (`TAB_MAX_RUNS`, `TAB_MAX_INPUT`).
- Fail closed on short read, oversize count, oversize string.
- No network, no filesystem access added.

## 5. Out of scope

- Full TLV/codegen. Current constant+assert+grep gate removes bug class with
  minimal code. Full generator deferred until field churn justifies it.

## 6. The seam as a property (tanda 160)

`make drift` compares names; it cannot see a field that is written and read in a branch its run never takes.

- **Round trip** (`tests/test_view_wire.c`): every page of the parity corpus and of `examples/` is built,
  written, read, written again; both byte streams must be equal. Found: `img_strut` never crossed for an
  `<svg>`, and `box_mw`/`box_mw_pct` were uninitialised heap memory (a layout that changed between runs).
- **Hostile reader** (`make fuzz-vw`): the parent's `read_view` over arbitrary bytes, seeded with real views
  (`FREEDOM_WIRE_SEEDS=dir`). Oracle: what it accepts re-encodes to a view it accepts again.
- **Counts before memory:** every count is checked against its cap before anything is allocated, and
  `read_field_max` takes the cap of its own field.
- **Links** (`view_check`, `vck_`): an id that names no record becomes "none"; a box or container that is its
  own ancestor drops the whole view. Settled once, here: the layout walks those links without asking.
- `tools/wirecheck.py` (in `make drift`): every slot written is read once, inside its array.
