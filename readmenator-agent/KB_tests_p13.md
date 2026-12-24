# Subsystem: tests (page 13 of 13)
Previous: [KB_tests_p12.md](KB_tests_p12.md)

## tests/test_zip_read.c
- Doc: add: #include "zip_read.h" typedef struct zb { uint8_t *p; size_t n; uint8_t cd[8192]; size_t...
- Layer: testing
- Language: c
- Symbols:
  - `zb` (struct, line 16)
  - `put16` (function, line 18) `static void put16(uint8_t *p, unsigned v)`
  - `put32` (function, line 19) `static void put32(uint8_t *p, uint32_t v)`
  - `app` (function, line 21) `static void app(zb *z, const void *d, size_t n)`
  - `add` (function, line 28) `static void add(zb *z, const char *name, const void *data, size_t len, int method, uint32_t usize...`
  - `finish` (function, line 64) `static void finish(zb *z)`
  - `test_reads_stored_and_deflated` (function, line 76) `static void test_reads_stored_and_deflated(void **state)`
  - `test_unsafe_names_are_not_listed` (function, line 105) `static void test_unsafe_names_are_not_listed(void **state)`
  - `test_corruption_is_refused` (function, line 121) `static void test_corruption_is_refused(void **state)`
  - `test_size_lie_and_bomb` (function, line 155) `static void test_size_lie_and_bomb(void **state)`
  - `test_crx_headers` (function, line 173) `static void test_crx_headers(void **state)`
  - `test_null_and_garbage` (function, line 207) `static void test_null_and_garbage(void **state)`
  - `main` (function, line 218) `int main(void)`
- Depends on: `include/zip_read.h`

## tests/test_zoom.c
- Layer: testing
- Language: c
- Symbols:
  - `test_clamp_bounds` (function, line 17) `static void test_clamp_bounds(void **state)`
  - `test_reset_is_default` (function, line 27) `static void test_reset_is_default(void **state)`
  - `test_zoom_in_steps_ladder` (function, line 33) `static void test_zoom_in_steps_ladder(void **state)`
  - `test_zoom_out_steps_ladder` (function, line 41) `static void test_zoom_out_steps_ladder(void **state)`
  - `test_step_snaps_off_ladder` (function, line 49) `static void test_step_snaps_off_ladder(void **state)`
  - `test_ends_are_idempotent` (function, line 59) `static void test_ends_are_idempotent(void **state)`
  - `test_repeated_in_reaches_max` (function, line 67) `static void test_repeated_in_reaches_max(void **state)`
  - `test_repeated_out_reaches_min` (function, line 79) `static void test_repeated_out_reaches_min(void **state)`
  - `test_scale_factor` (function, line 91) `static void test_scale_factor(void **state)`
  - `test_apply_scales_and_floors` (function, line 100) `static void test_apply_scales_and_floors(void **state)`
  - `main` (function, line 112) `int main(void)`
- Depends on: `include/zoom.h`

## tests/tiny_mp4.h
- Doc: 64x48, 2 s H.264 test clip (ffmpeg testsrc, faststart): the <video> load tests...
- Layer: testing
- Language: h
- Imported by: `tests/test_frame_host.c`, `tests/test_media_frames.c`, `tests/test_tab.c`

## tests/tiny_ts.h
- Doc: 32x32, 10 frames H.264 in MPEG-TS (ffmpeg testsrc): carries an SDT, whose service name makes...
- Layer: testing
- Language: h
- Imported by: `tests/test_media_frames.c`

