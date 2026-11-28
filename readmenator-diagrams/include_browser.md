# include: browser

include: browser groups 20 files (c, h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. pos: define SNAP_MAX 512

```mermaid
graph LR
    fuzz["fuzz"]
    include["include"]
    src["src"]
    tests["tests"]
    fuzz -- "calls into" --> include
    fuzz -- "calls into" --> src
    include -- "calls into" --> src
    include -- "calls into" --> tests
    src -- "calls into" --> include
    tests -- "calls into" --> include
    tests -- "calls into" --> src
```

## fuzz (8.1)

fuzz groups 1 files (c) around _POSIX_C_SOURCE, SNAP_MAX, pos, snap, snap_free. pos: define SNAP_MAX 512

## include (8.2)

include groups 7 files (h) around FREEDOM_HOSTBLOCK_H, hb_set, hb_list, hb_decision, hb_status. browser_closed: Transient status line (a toast, e.g. "blocked: insecure http link")....

## src (8.3)

src groups 6 files (c) around _POSIX_C_SOURCE, free_page, clear_status, free_history, free_stash. clear_status: #include <stdlib.h> #include <math.h> #include <string.h> static void...

## tests (8.4)

tests groups 6 files (c) around _POSIX_C_SOURCE, nav, back, fwd, test_init. nav: #include <stdarg.h> #include <stddef.h> #include <stdint.h> #include <stdlib.h>...

**Files**:

- fuzz/fuzz_browser.c
- include/browser.h
- include/host_conf.h
- include/hostblock.h
- include/media_decoder.h
- include/os_sandbox.h
- include/renderer.h
- include/util.h
- src/browser.c
- src/host_conf.c
- src/hostblock.c
- src/media_decoder.c
- src/os_sandbox.c
- src/renderer.c
- tests/test_browser.c
- tests/test_host_conf.c
- tests/test_hostblock.c
- tests/test_media_decoder.c
- tests/test_os_sandbox.c
- tests/test_renderer.c
