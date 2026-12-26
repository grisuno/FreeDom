# src: tab_child_ev

src: tab_child_ev groups 9 files (c, h) around FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST. webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page...

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    include -- "calls into" --> src
    src -- "calls into" --> include
    tests -- "calls into" --> include
```

## fuzz (17.1)

fuzz groups 1 files (c) around MAXN, check_keys, check_rsa, check_ciphers, LLVMFuzzerTestOneInput. webcrypto (spec/webcrypto.md) over hostile key material and ciphertext -- what a page...

## include (17.2)

include groups 3 files (h) around FREEDOM_WEBCRYPTO_H, WCR_MAX_SCALAR, WCR_MAX_POINT, WCR_MAX_DER, WCR_MAX_DIGEST. js_crypto (jcr_) -- crypto.subtle over webcrypto (spec/webcrypto.md).

## src (17.3)

src groups 4 files (c) around JCR_MAX_DATA, ab, to_int, buf, n_random. js_crypto -- crypto.subtle over the webcrypto primitives (spec/webcrypto.md).

## tests (17.4)

tests groups 1 files (c) around unhex, test_sizes, test_hmac, test_hkdf, test_pbkdf2. test_webcrypto -- spec/webcrypto.md.

**Files**:

- fuzz/fuzz_webcrypto.c
- include/js_crypto.h
- include/webcrypto.h
- include/webcrypto_rsa.h
- src/js_crypto.c
- src/tab_child_ev.c
- src/webcrypto.c
- src/webcrypto_rsa.c
- tests/test_webcrypto.c
