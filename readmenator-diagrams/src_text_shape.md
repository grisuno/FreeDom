# src: text_shape

src: text_shape groups 42 files (c, h, inc) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

```mermaid
graph LR
    fuzz["fuzz"]
    gui["gui"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    gui -- "calls into" --> include
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (8.1)

fuzz groups 7 files (c) around worker, fres, LLVMFuzzerTestOneInput, LLVMFuzzerTestOneInput, check_value. libFuzzer harness for the prefetch lookahead scanner (Hito 29).

## gui (8.2)

gui groups 1 files (c) around _GNU_SOURCE, PMU_FONT, PMU_PAD, PMU_CHECK_W, PMU_INDENT. fill: if (m == NULL) return; free(m->link); free(m->image); free(m->selection)...

## include (8.3)

include groups 10 files (h) around FREEDOM_REQ_META_H, RQM_REFERER_MAX, RQM_ORIGIN_MAX, rqm_accept, rqm_dest_token. csp_request (cspr_) -- whether the policies of the document that asks admit a request...

## src (8.4)

src groups 13 files (c, inc) around cspr_kind, cspr_admits, lower, ci_starts_with, du_is_data_url. csp_request -- see include/csp_request.h and spec/csp.md.

## tests (8.5)

tests groups 11 files (c) around ok, SELF, OTHER, test_each_destination_has_its_directive, test_a_redirect. Contract: spec/csp.md, "Lo que la política aplica".

**Files**:

- fuzz/fuzz_data_url.c
- fuzz/fuzz_import_map.c
- fuzz/fuzz_prefetch.c
- fuzz/fuzz_req_meta.c
- fuzz/fuzz_text_shape.c
- fuzz/fuzz_webfont.c
- fuzz/fuzz_webfont_register.c
- gui/bui_pagemenu.c
- include/csp_request.h
- include/data_url.h
- include/import_map.h
- include/page_menu.h
- include/prefetch.h
- include/req_meta.h
- include/subreq_batch.h
- include/text_shape.h
- include/webfont.h
- include/webfont_load.h
- src/csp_request.c
- src/data_url.c
- src/emoji_pres.inc
- src/image_loader.c
- src/import_map.c
- src/page_load.c
- src/page_menu.c
- src/prefetch.c
- src/pv_container.c
- src/subreq_batch.c
- src/text_shape.c
- src/webfont.c
- src/webfont_load.c
- tests/test_csp_request.c
- tests/test_data_url.c
- tests/test_import_map.c
- tests/test_page_menu.c
- tests/test_prefetch.c
- tests/test_req_meta.c
- tests/test_subreq_batch.c
- tests/test_tab_csp.c
- tests/test_text_shape.c
- tests/test_webfont.c
- tests/test_webfont_load.c
