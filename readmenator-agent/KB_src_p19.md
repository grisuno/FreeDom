# Subsystem: src (page 19 of 19)
Previous: [KB_src_p18.md](KB_src_p18.md)

## src/wl_guard.c
- Layer: utility
- Language: c
- Symbols:
  - `wl_guard` (struct, line 19)
  - `guard_main` (function, line 26) `static void *guard_main(void *arg)`
  - `wlg_start` (function, line 45) `wl_guard *wlg_start(struct wl_display *display)`
  - `wlg_stop` (function, line 61) `void wlg_stop(wl_guard *g)`
  - `_DEFAULT_SOURCE` (macro, line 5) `#define _DEFAULT_SOURCE`
  - `WLG_POLL_MS` (macro, line 17) `#define WLG_POLL_MS`
- Depends on: `include/wl_guard.h`

## src/ws_hub.c
- Doc: wh_job: One open, owned by its thread until handed over through the pipe.
- Layer: utility
- Language: c
- Symbols:
  - `wh_conn` (struct, line 24)
  - `wh_hub` (struct, line 35)
  - `wh_job` (struct, line 43)
  - `used` (type_alias, line 23) `typedef struct wh_conn { int used;`
  - `wfd` (type_alias, line 43) `typedef struct wh_job { int wfd;`
  - `dup_str` (function, line 54) `static char *dup_str(const char *s)`
  - `job_free` (function, line 63) `static void job_free(wh_job *j)`
  - `job_str` (function, line 71) `static int job_str(wh_job *j, size_t slot, const char **field)`
  - `open_thread` (function, line 79) `static void *open_thread(void *arg)`
  - `conn_clear` (function, line 98) `static void conn_clear(wh_conn *c)`
  - `find_id` (function, line 104) `static wh_conn *find_id(wh_hub *h, int id)`
  - `find_token` (function, line 110) `static wh_conn *find_token(wh_hub *h, uint64_t token)`
  - `wh_new` (function, line 116) `wh_hub *wh_new(void)`
  - `wh_free` (function, line 129) `void wh_free(wh_hub *h)`
  - `wh_notify_fd` (function, line 144) `int wh_notify_fd(const wh_hub *h)`
  - `wh_open_async` (function, line 148) `int wh_open_async(wh_hub *h, int id, const char *url, const sf_config *cfg)`
  - `wh_on_notify` (function, line 191) `void wh_on_notify(wh_hub *h, wh_emit_fn emit, void *ctx)`
  - `wh_send` (function, line 220) `int wh_send(wh_hub *h, int id, const void *data, size_t len, int binary)`
  - `wh_close` (function, line 227) `void wh_close(wh_hub *h, int id)`
  - `wh_close_all` (function, line 233) `void wh_close_all(wh_hub *h)`
  - `wh_poll_fds` (function, line 239) `size_t wh_poll_fds(const wh_hub *h, struct pollfd *out, int *ids, size_t cap)`
  - `fail_conn` (function, line 257) `static void fail_conn(wh_conn *c, int id, wh_emit_fn emit, void *ctx)`
  - `wh_on_readable` (function, line 265) `void wh_on_readable(wh_hub *h, int id, wh_emit_fn emit, void *ctx)`
  - `wh_count` (function, line 313) `size_t wh_count(const wh_hub *h)`
  - `_POSIX_C_SOURCE` (macro, line 6) `#define _POSIX_C_SOURCE`
  - `WH_READS_PER_PUMP` (macro, line 21) `#define WH_READS_PER_PUMP`
  - `WH_RECV_CHUNK` (macro, line 22) `#define WH_RECV_CHUNK`
- Depends on: `include/ws_hub.h`

## src/xfer_loop.c
- Doc: xl_job: #define _GNU_SOURCE #include "xfer_loop.h" #include <pthread.h> #include <signal.h>...
- Layer: utility
- Language: c
- Symbols:
  - `xl_job` (struct, line 17)
  - `finish` (function, line 30) `static void finish(xl_job *j, CURLcode rc)`
  - `admit_queued` (function, line 38) `static void admit_queued(void)`
  - `collect_finished` (function, line 51) `static void collect_finished(void)`
  - `loop_main` (function, line 64) `static void *loop_main(void *arg)`
  - `start_loop` (function, line 76) `static void start_loop(void)`
  - `xl_run` (function, line 96) `CURLcode xl_run(CURL *h)`
  - `_GNU_SOURCE` (macro, line 4) `#define _GNU_SOURCE`
  - `XL_MAX_IDLE_CONNS` (macro, line 12) `#define XL_MAX_IDLE_CONNS`
  - `XL_POLL_MS` (macro, line 13) `#define XL_POLL_MS`
  - `XL_IDLE_POLL_MS` (macro, line 14) `#define XL_IDLE_POLL_MS`
- Depends on: `include/xfer_loop.h`

## src/zip_read.c
- Doc: find_eocd: skip = 12u + hs; } else if (ver == 2) { if (len < 16) return NULL; uint64_t ks =...
- Layer: utility
- Language: c
- Symbols:
  - `zr_entry` (struct, line 18)
  - `zr_archive` (struct, line 24)
  - `name` (type_alias, line 17) `typedef struct zr_entry { char name[ZR_MAX_NAME + 1];`
  - `rd16` (function, line 31) `static uint16_t rd16(const uint8_t *p)`
  - `rd32` (function, line 32) `static uint32_t rd32(const uint8_t *p)`
  - `zr_crx_payload` (function, line 34) `const uint8_t *zr_crx_payload(const uint8_t *data, size_t len, size_t *zip_len)`
  - `find_eocd` (function, line 61) `static long find_eocd(const uint8_t *d, size_t n)`
  - `zr_open` (function, line 70) `zr_archive *zr_open(const uint8_t *data, size_t len)`
  - `zr_count` (function, line 111) `size_t zr_count(const zr_archive *a)`
  - `zr_name` (function, line 113) `const char *zr_name(const zr_archive *a, size_t i)`
  - `zr_find` (function, line 115) `long zr_find(const zr_archive *a, const char *name)`
  - `zr_extract` (function, line 121) `uint8_t *zr_extract(const zr_archive *a, size_t i, size_t cap, size_t *len)`
  - `zr_free` (function, line 156) `void zr_free(zr_archive *a)`
  - `ZR_EOCD_SIG` (macro, line 9) `#define ZR_EOCD_SIG`
  - `ZR_CEN_SIG` (macro, line 10) `#define ZR_CEN_SIG`
  - `ZR_LOC_SIG` (macro, line 11) `#define ZR_LOC_SIG`
  - `ZR_EOCD_LEN` (macro, line 12) `#define ZR_EOCD_LEN`
  - `ZR_CEN_LEN` (macro, line 13) `#define ZR_CEN_LEN`
  - `ZR_LOC_LEN` (macro, line 14) `#define ZR_LOC_LEN`
  - `ZR_MAX_COMMENT` (macro, line 15) `#define ZR_MAX_COMMENT`
  - `ZR_FLAG_ENCRYPTED` (macro, line 16) `#define ZR_FLAG_ENCRYPTED`
- Depends on: `include/webext.h`, `include/zip_read.h`

## src/zoom.c
- Layer: utility
- Language: c
- Symbols:
  - `zm_clamp` (function, line 14) `int zm_clamp(int pct)`
  - `zm_zoom_in` (function, line 20) `int zm_zoom_in(int pct)`
  - `zm_zoom_out` (function, line 28) `int zm_zoom_out(int pct)`
  - `zm_reset` (function, line 36) `int zm_reset(void)`
  - `zm_scale` (function, line 40) `double zm_scale(int pct)`
  - `zm_apply` (function, line 44) `double zm_apply(double base_px, int pct)`
  - `ZM_LADDER_N` (macro, line 12) `#define ZM_LADDER_N`
- Depends on: `include/zoom.h`

