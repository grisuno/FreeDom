# src: tab_internal

src: tab_internal groups 143 files (c, h, inc) around FREEDOM_JS_SANDBOX_H, js_status, js_limits, max_source_bytes, js_context. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    src -- "calls into" --> include
    src -- "calls into" --> tests
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (1.1)

fuzz groups 9 files (c) around check_decode, check_location, LLVMFuzzerTestOneInput, ensure_built, LLVMFuzzerTestOneInput. Fuzzer for anchor (spec/anchor.md) and url_split_location: a hostile document x a

## include (1.2)

include groups 48 files (h) around FREEDOM_JS_SANDBOX_H, js_status, js_limits, max_source_bytes, js_context. anc_collect: Writes target and its element subtree in preorder (*nsub handles), then...

## src (1.3)

src groups 69 files (c, h, inc) around FREEDOM_JS_NATIVE_INTERNAL_H, js_context, js_host_slot, FREEDOM_TAB_INTERNAL_H, TAB_IOBUF_BYTES. — the indicated part of a document and where it sits (spec/anchor.md).

## tests (1.4)

tests groups 17 files (c) around fixture, load, unload, tag, attr. — CMocka suite for the anchor module (spec/anchor.md).

**Files**:

- fuzz/fuzz_anchor.c
- fuzz/fuzz_dom.c
- fuzz/fuzz_freebug.c
- fuzz/fuzz_js_dom.c
- fuzz/fuzz_js_geom.c
- fuzz/fuzz_js_sandbox.c
- fuzz/fuzz_url_whatwg.c
- fuzz/fuzz_wasm.c
- fuzz/fuzz_web_storage.c
- include/anchor.h
- include/dom.h
- include/freebug.h
- include/html_parse.h
- include/js_addons.h
- include/js_adopt.h
- include/js_blob.h
- include/js_clipboard.h
- include/js_collection.h
- include/js_console.h
- include/js_cookie.h
- include/js_cssom.h
- include/js_cssrule.h
- include/js_debug.h
- include/js_doc_all.h
- include/js_doc_write.h
- include/js_dom.h
- include/js_dynscript.h
- include/js_env.h
- include/js_event_model.h
- include/js_event_target.h
- include/js_geom.h
- include/js_idl.h
- include/js_inner_text.h
- include/js_intl.h
- include/js_link.h
- include/js_location.h
- include/js_media.h
- include/js_mse.h
- include/js_named.h
- include/js_native.h
- include/js_navigation.h
- include/js_range.h
- include/js_reflect.h
- include/js_sandbox.h
- include/js_text.h
- include/js_trusted.h
- include/js_url.h
- include/js_wasm.h
- include/js_web.h
- include/js_web_data.h
- include/js_webaudio.h
- include/js_webauthn.h
- include/link_sheets.h
- include/url.h
- include/url_whatwg.h
- include/wamr_glue.h
- include/web_storage.h
- src/anchor.c
- src/freebug.c
- src/html_parse.c
- src/js_addons.c
- src/js_adopt.c
- src/js_blob.c
- src/js_clipboard.c
- src/js_collection.c
- src/js_console.c
- src/js_cookie.c
- src/js_css_props.inc
- src/js_cssom.c
- src/js_cssrule.c
- src/js_custom_elements.c
- src/js_custom_elements.h
- src/js_debug.c
- src/js_doc_all.c
- src/js_doc_write.c
- src/js_dom.c
- src/js_dom_ext.c
- src/js_dom_ext.h
- src/js_dom_internal.h
- src/js_dynscript.c
- src/js_embed.c
- src/js_env.c
- src/js_event_model.c
- src/js_event_target.c
- src/js_events.c
- src/js_fetch.c
- src/js_geom.c
- src/js_idl.c
- src/js_idl_len.inc
- src/js_idl_parent.inc
- src/js_inner_text.c
- src/js_intl.c
- src/js_link.c
- src/js_location.c
- src/js_location_internal.h
- src/js_media.c
- src/js_mse.c
- src/js_named.c
- src/js_native.c
- src/js_native_internal.h
- src/js_navigation.c
- src/js_range.c
- src/js_reflect.c
- src/js_repl.c
- src/js_sandbox.c
- src/js_text.c
- src/js_trusted.c
- src/js_url.c
- src/js_wasm.c
- src/js_web.c
- src/js_webaudio.c
- src/js_webauthn.c
- src/link_sheets.c
- src/tab_child.c
- src/tab_child_base.c
- src/tab_child_box.c
- src/tab_child_css.c
- src/tab_child_layout.c
- src/tab_child_motion.c
- src/tab_internal.h
- src/tab_view_out.c
- src/tab_wire.c
- src/url.c
- src/url_whatwg.c
- src/wamr_glue.c
- src/web_storage.c
- tests/test_anchor.c
- tests/test_dom.c
- tests/test_freebug.c
- tests/test_html_parse.c
- tests/test_js_debug.c
- tests/test_js_dom.c
- tests/test_js_env.c
- tests/test_js_event_target.c
- tests/test_js_geom.c
- tests/test_js_intl.c
- tests/test_js_native.c
- tests/test_js_reflect.c
- tests/test_js_sandbox.c
- tests/test_link_sheets.c
- tests/test_url.c
- tests/test_url_whatwg.c
- tests/test_web_storage.c
