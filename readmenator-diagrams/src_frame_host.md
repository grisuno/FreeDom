# src: frame_host

src: frame_host groups 30 files (c, h) around FREEDOM_CSP_H, csp_inline_attr_ok, csp_headers_inline_attr_ok, FREEDOM_SRI_H, SRI_REFUSED. csp: no crash; a policy added to a list never turns a refusal into a grant, and one...

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    gui -- "depends on" --> include
    gui -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (10.1)

fuzz groups 3 files (c) around LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput. csp: no crash; a policy added to a list never turns a refusal into a grant, and one...

## gui (10.2)

gui groups 1 files (c) around records, _GNU_SOURCE, fetch_job_free, fetch_job_cancelled, fetch_job_phase. fetch_job_cancelled: Polled by libcurl on the fetch thread: a job whose navigation was...

## include (10.3)

include groups 8 files (h) around FREEDOM_CSP_H, csp_inline_attr_ok, csp_headers_inline_attr_ok, FREEDOM_SRI_H, SRI_REFUSED. csp_inline_attr_ok: csp -- whether a document's Content-Security-Policy lets its...

## src (10.4)

src groups 11 files (c, h) around FREEDOM_CSP_INTERNAL_H, span, is_ws, lower, starts. The tokens of a serialized policy, shared by csp.c and csp_match.c.

## tests (10.5)

tests groups 7 files (c) around ok, test_directive_choice, test_what_cancels_unsafe_inline, test_every_policy_must_admit, test_headers. Contract: spec/csp.md.

**Files**:

- fuzz/fuzz_csp.c
- fuzz/fuzz_frame_policy.c
- fuzz/fuzz_sri.c
- gui/bui_fetch.c
- include/csp.h
- include/csp_match.h
- include/frame_policy.h
- include/js_csp.h
- include/sha2.h
- include/sri.h
- include/video_pick.h
- include/video_scan.h
- src/csp.c
- src/csp_internal.h
- src/csp_match.c
- src/frame_host.c
- src/frame_policy.c
- src/js_csp.c
- src/sha2.c
- src/sri.c
- src/tab_child_csp.c
- src/video_pick.c
- src/video_scan.c
- tests/test_csp.c
- tests/test_csp_match.c
- tests/test_frame_policy.c
- tests/test_sha2.c
- tests/test_sri.c
- tests/test_tab_sri.c
- tests/test_video_pick.c
