# Symbols (page 24 of 36)
Previous: [SYMBOLS_p23.md](SYMBOLS_p23.md)

| Symbol | Kind | File:Line | Signature |
|--------|------|-----------|-----------|
| `height_of` | function | `src/settings_page.c:139` | `static double height_of(const builder *b, const char *s, double w, stp_font f)` |
| `match` | function | `src/settings_page.c:130` | `static void match(builder *b, const char *text)` |
| `open_group` | function | `src/settings_page.c:159` | `static void open_group(builder *b, const char *title, const char *hint)` |
| `opt` | function | `src/settings_page.c:205` | `static void opt(builder *b, stp_opt o, const char *label, const char *sub)` |
| `sane` | function | `src/settings_page.c:500` | `static double sane(double v)` |
| `shortcut` | function | `src/settings_page.c:218` | `static void shortcut(builder *b, const char *keys, const char *what)` |
| `stp_build` | function | `src/settings_page.c:502` | `void stp_build(const stp_state *s, double w, double scroll, stp_measure m, void *ctx, stp_layout ...` |
| `stp_cat_from_query` | function | `src/settings_page.c:57` | `stp_cat stp_cat_from_query(const char *query)` |
| `stp_cat_name` | function | `src/settings_page.c:45` | `const char *stp_cat_name(stp_cat c)` |
| `stp_cat_title` | function | `src/settings_page.c:49` | `const char *stp_cat_title(stp_cat c)` |
| `stp_find` | function | `src/settings_page.c:571` | `int stp_find(const stp_layout *l, stp_act act, int arg)` |
| `stp_hit` | function | `src/settings_page.c:549` | `const stp_item *stp_hit(const stp_layout *l, double x, double y)` |
| `stp_line_h` | function | `src/settings_page.c:69` | `double stp_line_h(stp_font f)` |
| `stp_list_file` | function | `src/settings_page.c:53` | `const char *stp_list_file(stp_list l)` |
| `stp_step` | function | `src/settings_page.c:560` | `int stp_step(const stp_layout *l, int from, int dir)` |
| `stp_store_url` | function | `src/settings_page.c:415` | `const char *stp_store_url(int store)` |
| `stp_wrap` | function | `src/settings_page.c:78` | `size_t stp_wrap(const char *s, double w, stp_font f, stp_measure m, void *ctx, size_t *len)` |
| `text_row` | function | `src/settings_page.c:149` | `static void text_row(builder *b, stp_kind k, stp_font f, const char *text)` |
| `x` | type_alias | `src/settings_page.c:228` | `typedef struct flow { double x;` |
| `ROL32` | macro | `src/sha2.c:9` | `#define ROL32(x, n)` |
| `ROR32` | macro | `src/sha2.c:8` | `#define ROR32(x, n)` |
| `ROR64` | macro | `src/sha2.c:10` | `#define ROR64(x, n)` |
| `be32` | function | `src/sha2.c:40` | `static uint32_t be32(const uint8_t *p)` |
| `be64` | function | `src/sha2.c:43` | `static uint64_t be64(const uint8_t *p)` |
| `ieq` | function | `src/sha2.c:22` | `static int ieq(const char *a, const char *b)` |
| `pad_tail` | function | `src/sha2.c:49` | `static size_t pad_tail(uint8_t *blk, size_t bs, size_t lenbytes, const uint8_t *tail, size_t tl, ...` |
| `put32` | function | `src/sha2.c:44` | `static void put32(uint8_t *p, uint32_t v)` |
| `put64` | function | `src/sha2.c:45` | `static void put64(uint8_t *p, uint64_t v)` |
| `sha1_block` | function | `src/sha2.c:61` | `static void sha1_block(uint32_t h[5], const uint8_t *p)` |
| `sha256_block` | function | `src/sha2.c:88` | `static void sha256_block(uint32_t h[8], const uint8_t *p)` |
| `sha512_block` | function | `src/sha2.c:131` | `static void sha512_block(uint64_t h[8], const uint8_t *p)` |
| `sha_alg_from_name` | function | `src/sha2.c:31` | `int sha_alg_from_name(const char *name, sha_alg *out)` |
| `sha_digest` | function | `src/sha2.c:152` | `int sha_digest(sha_alg alg, const void *data, size_t len, uint8_t *out)` |
| `sha_digest_len` | function | `src/sha2.c:12` | `size_t sha_digest_len(sha_alg alg)` |
| `shc_acquire` | function | `src/sheet_cache.c:169` | `shc_sheet *shc_acquire(shc_cache *cache, const shc_key *key)` |
| `shc_cache` | struct | `src/sheet_cache.c:31` | `` |
| `shc_css` | function | `src/sheet_cache.c:109` | `const css_sheet *shc_css(const shc_sheet *s)` |
| `shc_current` | function | `src/sheet_cache.c:113` | `const css_sheet *shc_current(const shc_cache *c)` |
| `shc_dup` | function | `src/sheet_cache.c:73` | `static char *shc_dup(const char *src, size_t len)` |
| `shc_free` | function | `src/sheet_cache.c:103` | `void shc_free(shc_cache *c)` |
| `shc_key_matches` | function | `src/sheet_cache.c:123` | `static int shc_key_matches(const shc_sheet *s, const shc_key *k)` |
| `shc_key_store` | function | `src/sheet_cache.c:145` | `static int shc_key_store(shc_sheet *s, const shc_key *k)` |
| `shc_new` | function | `src/sheet_cache.c:91` | `shc_cache *shc_new(size_t max_text_bytes)` |
| `shc_probe` | struct | `src/sheet_cache.c:40` | `` |
| `shc_probe_match` | function | `src/sheet_cache.c:48` | `static int shc_probe_match(void *ctx, const struct css_sel *sel)` |
| `shc_queries_free` | function | `src/sheet_cache.c:68` | `static void shc_queries_free(shc_query *q, size_t n)` |
| `shc_query` | struct | `src/sheet_cache.c:12` | `` |
| `shc_release` | function | `src/sheet_cache.c:98` | `void shc_release(shc_sheet *s)` |
| `shc_sheet` | struct | `src/sheet_cache.c:17` | `` |
| `shc_sheet_destroy` | function | `src/sheet_cache.c:82` | `static void shc_sheet_destroy(shc_sheet *s)` |
| `shc_stats_get` | function | `src/sheet_cache.c:117` | `void shc_stats_get(const shc_cache *c, shc_stats *out)` |
| `build` | function | `src/shims/clone.js:163` | `` |
| `clone` | function | `src/shims/clone.js:63` | `` |
| `copy` | function | `src/shims/clone.js:70` | `` |
| `fail` | function | `src/shims/clone.js:8` | `` |
| `json` | function | `src/shims/clone.js:114` | `` |
| `kind` | function | `src/shims/clone.js:40` | `` |
| `of` | class | `src/shims/clone.js:11` | `` |
| `plain` | function | `src/shims/clone.js:12` | `` |
| `platform` | function | `src/shims/clone.js:24` | `` |
| `put` | function | `src/shims/clone.js:69` | `` |
| `set` | function | `src/shims/clone.js:160` | `` |
| `transfers` | function | `src/shims/clone.js:49` | `` |
| `#again` | method | `src/shims/event_source.js:11` | `` |
| `#fail` | method | `src/shims/event_source.js:10` | `` |
| `#feed` | method | `src/shims/event_source.js:18` | `` |
| `#open` | method | `src/shims/event_source.js:12` | `` |
| `EventSource` | class | `src/shims/event_source.js:7` | `` |
| `constructor` | method | `src/shims/event_source.js:8` | `` |
| `url` | method | `src/shims/event_source.js:9` | `` |
| `constants` | method | `src/shims/kit.js:42` | `` |
| `err` | method | `src/shims/kit.js:20` | `` |
| `expose` | method | `src/shims/kit.js:22` | `` |
| `fill` | method | `src/shims/kit.js:37` | `` |
| `guard` | method | `src/shims/kit.js:19` | `` |
| `handlers` | method | `src/shims/kit.js:46` | `` |
| `later` | method | `src/shims/kit.js:64` | `` |
| `lc` | method | `src/shims/kit.js:65` | `` |
| `mix` | function | `src/shims/kit.js:7` | `` |
| `mix` | method | `src/shims/kit.js:49` | `` |
| `proto` | method | `src/shims/kit.js:63` | `` |
| `nameOf` | function | `src/shims/motion.js:12` | `` |
| `EventCounts` | class | `src/shims/perf.js:96` | `` |
| `PerformanceEntry` | class | `src/shims/perf.js:8` | `` |
| `PerformanceMark` | class | `src/shims/perf.js:14` | `` |
| `PerformanceMeasure` | class | `src/shims/perf.js:23` | `` |
| `PerformanceNavigationTiming` | class | `src/shims/perf.js:26` | `` |
| `PerformanceObserver` | class | `src/shims/perf.js:43` | `` |
| `PerformanceObserverEntryList` | class | `src/shims/perf.js:33` | `` |
| `PerformancePaintTiming` | class | `src/shims/perf.js:24` | `` |
| `PerformanceResourceTiming` | class | `src/shims/perf.js:25` | `` |
| `at` | function | `src/shims/perf.js:72` | `` |
| `byTime` | function | `src/shims/perf.js:32` | `` |
| `clear` | function | `src/shims/perf.js:80` | `` |
| `clearMarks` | method | `src/shims/perf.js:92` | `` |
| `constructor` | method | `src/shims/perf.js:9` | `` |
| `constructor` | method | `src/shims/perf.js:15` | `` |
| `constructor` | method | `src/shims/perf.js:44` | `` |
| `detail` | method | `src/shims/perf.js:21` | `` |
| `disconnect` | method | `src/shims/perf.js:55` | `` |
| `eventCounts` | method | `src/shims/perf.js:93` | `` |
| `flush` | function | `src/shims/perf.js:41` | `` |
| `getEntries` | method | `src/shims/perf.js:35` | `` |
| `getEntries` | method | `src/shims/perf.js:82` | `` |
| `getEntriesByName` | method | `src/shims/perf.js:37` | `` |
| `getEntriesByName` | method | `src/shims/perf.js:84` | `` |
| `getEntriesByType` | method | `src/shims/perf.js:36` | `` |
| `getEntriesByType` | method | `src/shims/perf.js:83` | `` |
| `mark` | method | `src/shims/perf.js:85` | `` |
| `measure` | method | `src/shims/perf.js:86` | `` |
| `name` | method | `src/shims/perf.js:10` | `` |
| `navigation` | function | `src/shims/perf.js:64` | `` |
| `now` | function | `src/shims/perf.js:7` | `` |
| `observe` | method | `src/shims/perf.js:45` | `` |
| `perf` | function | `src/shims/perf.js:6` | `` |
| `push` | function | `src/shims/perf.js:60` | `` |
| `startTime` | method | `src/shims/perf.js:11` | `` |
| `supportedEntryTypes` | method | `src/shims/perf.js:57` | `` |
| `takeRecords` | method | `src/shims/perf.js:56` | `` |
| `toJSON` | method | `src/shims/perf.js:12` | `` |
| `toJSON` | method | `src/shims/perf.js:94` | `` |
| `wake` | function | `src/shims/perf.js:42` | `` |
| `#find` | method | `src/shims/platform.js:73` | `` |
| `#key` | method | `src/shims/platform.js:72` | `` |
| `Cache` | class | `src/shims/platform.js:70` | `` |
| `CacheStorage` | class | `src/shims/platform.js:83` | `` |
| `DOMQuad` | class | `src/shims/platform.js:8` | `` |
| `Geolocation` | class | `src/shims/platform.js:59` | `` |
| `GeolocationCoordinates` | class | `src/shims/platform.js:44` | `` |
| `GeolocationPosition` | class | `src/shims/platform.js:48` | `` |
| `GeolocationPositionError` | class | `src/shims/platform.js:40` | `` |
| `MediaRecorder` | class | `src/shims/platform.js:100` | `` |
| `MediaStream` | class | `src/shims/platform.js:94` | `` |
| `MediaStreamTrack` | class | `src/shims/platform.js:91` | `` |
| `Notification` | class | `src/shims/platform.js:20` | `` |
| `ProcessingInstruction` | class | `src/shims/platform.js:140` | `` |
| `ReportingObserver` | class | `src/shims/platform.js:111` | `` |
| `ServiceWorkerContainer` | class | `src/shims/platform.js:28` | `` |
| `SpeechSynthesis` | class | `src/shims/platform.js:104` | `` |
| `SpeechSynthesisUtterance` | class | `src/shims/platform.js:102` | `` |
| `TrustedTypePolicy` | class | `src/shims/platform.js:117` | `` |
| `TrustedTypePolicyFactory` | class | `src/shims/platform.js:120` | `` |
| `UserActivation` | class | `src/shims/platform.js:38` | `` |
| `ViewTransition` | class | `src/shims/platform.js:108` | `` |
| `WakeLock` | class | `src/shims/platform.js:34` | `` |
| `add` | method | `src/shims/platform.js:77` | `` |
| `addAll` | method | `src/shims/platform.js:78` | `` |
| `altitudeAccuracy` | method | `src/shims/platform.js:46` | `` |
| `ask` | function | `src/shims/platform.js:51` | `` |
| `cancelVideoFrameCallback` | method | `src/shims/platform.js:154` | `` |
| `clean` | function | `src/shims/platform.js:131` | `` |
| `clock` | function | `src/shims/platform.js:36` | `` |
| `close` | method | `src/shims/platform.js:22` | `` |
| `constructor` | method | `src/shims/platform.js:9` | `` |
| `constructor` | method | `src/shims/platform.js:21` | `` |
| `constructor` | method | `src/shims/platform.js:29` | `` |
| `constructor` | method | `src/shims/platform.js:95` | `` |
| `controller` | method | `src/shims/platform.js:30` | `` |
| `createPolicy` | method | `src/shims/platform.js:122` | `` |
| `delete` | method | `src/shims/platform.js:79` | `` |
| `emptyHTML` | method | `src/shims/platform.js:124` | `` |
| `fromQuad` | method | `src/shims/platform.js:11` | `` |
| `fromRect` | method | `src/shims/platform.js:10` | `` |
| `getBounds` | method | `src/shims/platform.js:13` | `` |
| `getTrackById` | method | `src/shims/platform.js:97` | `` |
| `id` | method | `src/shims/platform.js:96` | `` |
| `id` | class | `src/shims/platform.js:130` | `` |
| `isHTML` | method | `src/shims/platform.js:123` | `` |
| `keys` | method | `src/shims/platform.js:80` | `` |
| `kind` | method | `src/shims/platform.js:92` | `` |
| `latitude` | method | `src/shims/platform.js:45` | `` |
| `match` | method | `src/shims/platform.js:74` | `` |
| `match` | method | `src/shims/platform.js:86` | `` |
| `matchAll` | method | `src/shims/platform.js:75` | `` |
| `open` | method | `src/shims/platform.js:85` | `` |
| `p1` | method | `src/shims/platform.js:12` | `` |
| `permission` | method | `src/shims/platform.js:23` | `` |
| `put` | method | `src/shims/platform.js:76` | `` |
| `register` | method | `src/shims/platform.js:31` | `` |
| `reject` | function | `src/shims/platform.js:6` | `` |
| `requestPermission` | method | `src/shims/platform.js:24` | `` |
| `requestVideoFrameCallback` | method | `src/shims/platform.js:153` | `` |
| `scrollLeftMax` | method | `src/shims/platform.js:136` | `` |
| `setHTML` | method | `src/shims/platform.js:134` | `` |
| `setHTMLUnsafe` | method | `src/shims/platform.js:135` | `` |
| `srcObject` | method | `src/shims/platform.js:149` | `` |
| `srcObject` | method | `src/shims/platform.js:150` | `` |
| `toJSON` | method | `src/shims/platform.js:14` | `` |
| `toJSON` | method | `src/shims/platform.js:47` | `` |
| `toJSON` | method | `src/shims/platform.js:49` | `` |
| `watchPosition` | method | `src/shims/platform.js:60` | `` |
| `constructor` | method | `src/shims/streams.js:14` | `` |
| `one` | function | `src/shims/streams.js:5` | `` |
| `readable` | method | `src/shims/streams.js:19` | `` |
| `#get` | method | `src/shims/svg_dom.js:269` | `` |
| `#own` | method | `src/shims/svg_dom.js:98` | `` |
| `#put` | method | `src/shims/svg_dom.js:227` | `` |
| `#read` | method | `src/shims/svg_dom.js:96` | `` |
| `#write` | method | `src/shims/svg_dom.js:97` | `` |
| `L` | function | `src/shims/svg_dom.js:178` | `` |
| `M` | function | `src/shims/svg_dom.js:73` | `` |
| `SVGLength` | class | `src/shims/svg_dom.js:30` | `` |
| `SVGPointList` | class | `src/shims/svg_dom.js:225` | `` |
| `SVGPreserveAspectRatio` | class | `src/shims/svg_dom.js:65` | `` |
| `SVGRect` | class | `src/shims/svg_dom.js:59` | `` |
| `SVGStringList` | class | `src/shims/svg_dom.js:267` | `` |
| `SVGTransform` | class | `src/shims/svg_dom.js:76` | `` |
| `SVGTransformList` | class | `src/shims/svg_dom.js:93` | `` |
| `appendItem` | method | `src/shims/svg_dom.js:106` | `` |
| `appendItem` | method | `src/shims/svg_dom.js:231` | `` |
| `appendItem` | method | `src/shims/svg_dom.js:272` | `` |
| `arc` | function | `src/shims/svg_dom.js:133` | `` |
| `bounds` | function | `src/shims/svg_dom.js:200` | `` |
| `box` | function | `src/shims/svg_dom.js:62` | `` |
| `clear` | method | `src/shims/svg_dom.js:100` | `` |
| `clear` | method | `src/shims/svg_dom.js:229` | `` |
| `clear` | method | `src/shims/svg_dom.js:273` | `` |
| `consolidate` | method | `src/shims/svg_dom.js:108` | `` |
| `constructor` | method | `src/shims/svg_dom.js:31` | `` |
| `constructor` | method | `src/shims/svg_dom.js:77` | `` |
| `constructor` | method | `src/shims/svg_dom.js:95` | `` |
| `convertToSpecifiedUnits` | method | `src/shims/svg_dom.js:40` | `` |
| `createSVGLength` | method | `src/shims/svg_dom.js:246` | `` |
| `createSVGPoint` | method | `src/shims/svg_dom.js:245` | `` |
| `createSVGTransform` | method | `src/shims/svg_dom.js:247` | `` |
| `createSVGTransformFromMatrix` | method | `src/shims/svg_dom.js:107` | `` |
| `ctm` | function | `src/shims/svg_dom.js:121` | `` |
| `cubic` | function | `src/shims/svg_dom.js:156` | `` |
| `even` | function | `src/shims/svg_dom.js:222` | `` |
| `fit` | function | `src/shims/svg_dom.js:115` | `` |
| `flatten` | function | `src/shims/svg_dom.js:143` | `` |
| `getItem` | method | `src/shims/svg_dom.js:102` | `` |
| `getItem` | method | `src/shims/svg_dom.js:230` | `` |
| `getItem` | method | `src/shims/svg_dom.js:271` | `` |
| `getNumberOfChars` | method | `src/shims/svg_dom.js:240` | `` |
| `getPointAtLength` | method | `src/shims/svg_dom.js:221` | `` |
| `getSubStringLength` | method | `src/shims/svg_dom.js:241` | `` |
| `getTotalLength` | method | `src/shims/svg_dom.js:220` | `` |
| `iface0` | function | `src/shims/svg_dom.js:252` | `` |
| `initialize` | method | `src/shims/svg_dom.js:101` | `` |
| `insertItemBefore` | method | `src/shims/svg_dom.js:103` | `` |
| `insertItemBefore` | method | `src/shims/svg_dom.js:232` | `` |
| `isPointInFill` | method | `src/shims/svg_dom.js:222` | `` |
| `isPointInStroke` | method | `src/shims/svg_dom.js:223` | `` |
| `join` | function | `src/shims/svg_dom.js:190` | `` |
| `k` | function | `src/shims/svg_dom.js:137` | `` |
| `length` | function | `src/shims/svg_dom.js:24` | `` |
| `length` | method | `src/shims/svg_dom.js:270` | `` |
| `lengths` | function | `src/shims/svg_dom.js:51` | `` |
| `link` | function | `src/shims/svg_dom.js:11` | `` |
| `measure` | function | `src/shims/svg_dom.js:214` | `` |
| `n` | function | `src/shims/svg_dom.js:175` | `` |
| `newValueSpecifiedUnits` | method | `src/shims/svg_dom.js:39` | `` |
| `numberOfItems` | method | `src/shims/svg_dom.js:99` | `` |
| `numberOfItems` | method | `src/shims/svg_dom.js:228` | `` |
| `once` | function | `src/shims/svg_dom.js:50` | `` |
| `outline` | function | `src/shims/svg_dom.js:177` | `` |
| `own` | function | `src/shims/svg_dom.js:114` | `` |
| `pathLength` | method | `src/shims/svg_dom.js:219` | `` |
| `preserveAspectRatio` | method | `src/shims/svg_dom.js:69` | `` |
| `quad` | function | `src/shims/svg_dom.js:157` | `` |
| `ratio` | function | `src/shims/svg_dom.js:64` | `` |
| `removeItem` | method | `src/shims/svg_dom.js:105` | `` |
| `removeItem` | method | `src/shims/svg_dom.js:234` | `` |
| `replaceItem` | method | `src/shims/svg_dom.js:104` | `` |
| `replaceItem` | method | `src/shims/svg_dom.js:233` | `` |
| `ring` | function | `src/shims/svg_dom.js:176` | `` |
| `set` | function | `src/shims/svg_dom.js:83` | `` |
| `setMatrix` | method | `src/shims/svg_dom.js:79` | `` |
| `setRotate` | method | `src/shims/svg_dom.js:80` | `` |
| `size` | function | `src/shims/svg_dom.js:29` | `` |
| `step` | function | `src/shims/svg_dom.js:213` | `` |
| `text` | function | `src/shims/svg_dom.js:55` | `` |
| `textBox` | function | `src/shims/svg_dom.js:193` | `` |
| `tlist` | function | `src/shims/svg_dom.js:112` | `` |
| `to` | function | `src/shims/svg_dom.js:155` | `` |
| `transforms` | function | `src/shims/svg_dom.js:84` | `` |
| `type` | method | `src/shims/svg_dom.js:78` | `` |
| `unitType` | method | `src/shims/svg_dom.js:32` | `` |
| `value` | method | `src/shims/svg_dom.js:33` | `` |
| `value` | method | `src/shims/svg_dom.js:34` | `` |
| `valueAsString` | method | `src/shims/svg_dom.js:37` | `` |
| `valueAsString` | method | `src/shims/svg_dom.js:38` | `` |
| `valueInSpecifiedUnits` | method | `src/shims/svg_dom.js:35` | `` |
| `valueInSpecifiedUnits` | method | `src/shims/svg_dom.js:36` | `` |
| `viewBox` | method | `src/shims/svg_dom.js:68` | `` |
| `viewport` | function | `src/shims/svg_dom.js:22` | `` |
| `w` | function | `src/shims/svg_dom.js:223` | `` |
| `CloseWatcher` | class | `src/shims/top_layer.js:131` | `` |
| `byId` | function | `src/shims/top_layer.js:85` | `` |
| `check` | function | `src/shims/top_layer.js:14` | `` |
| `close` | method | `src/shims/top_layer.js:81` | `` |
| `close` | method | `src/shims/top_layer.js:135` | `` |
| `closeDialog` | function | `src/shims/top_layer.js:57` | `` |
| `closedBy` | method | `src/shims/top_layer.js:78` | `` |
| `closedBy` | method | `src/shims/top_layer.js:79` | `` |
| `command` | method | `src/shims/top_layer.js:97` | `` |
| `command` | function | `src/shims/top_layer.js:99` | `` |
| `commandForElement` | method | `src/shims/top_layer.js:96` | `` |
| `constructor` | method | `src/shims/top_layer.js:133` | `` |
| `destroy` | method | `src/shims/top_layer.js:136` | `` |
| `hide` | function | `src/shims/top_layer.js:37` | `` |
| `hidePopover` | method | `src/shims/top_layer.js:51` | `` |
| `mark` | function | `src/shims/top_layer.js:9` | `` |
| `openDialog` | function | `src/shims/top_layer.js:66` | `` |
| `owner` | function | `src/shims/top_layer.js:22` | `` |
| `popover` | method | `src/shims/top_layer.js:48` | `` |
| `popover` | method | `src/shims/top_layer.js:49` | `` |
| `popoverTargetAction` | method | `src/shims/top_layer.js:91` | `` |
| `popoverTargetAction` | method | `src/shims/top_layer.js:92` | `` |
| `popoverTargetElement` | method | `src/shims/top_layer.js:90` | `` |
| `queueToggle` | function | `src/shims/top_layer.js:13` | `` |
| `requestClose` | function | `src/shims/top_layer.js:75` | `` |
| `requestClose` | method | `src/shims/top_layer.js:134` | `` |
| `returnValue` | method | `src/shims/top_layer.js:77` | `` |
| `setTarget` | function | `src/shims/top_layer.js:88` | `` |
| `show` | function | `src/shims/top_layer.js:27` | `` |
| `show` | method | `src/shims/top_layer.js:80` | `` |
| `showPopover` | method | `src/shims/top_layer.js:50` | `` |
| `target` | function | `src/shims/top_layer.js:87` | `` |
| `togglePopover` | method | `src/shims/top_layer.js:52` | `` |
| `toggled` | function | `src/shims/top_layer.js:12` | `` |
| `AnimationPlaybackEvent` | class | `src/shims/tracks.js:129` | `` |
| `Empty` | class | `src/shims/tracks.js:47` | `` |
| `MediaMetadata` | class | `src/shims/tracks.js:120` | `` |
| `TextTrack` | class | `src/shims/tracks.js:55` | `` |
| `TextTrackCue` | class | `src/shims/tracks.js:10` | `` |
| `VTTCue` | class | `src/shims/tracks.js:18` | `` |
| `VTTRegion` | class | `src/shims/tracks.js:28` | `` |
| `activeCues` | method | `src/shims/tracks.js:62` | `` |
| `addCue` | method | `src/shims/tracks.js:63` | `` |
| `addTextTrack` | method | `src/shims/tracks.js:83` | `` |
| `artwork` | method | `src/shims/tracks.js:122` | `` |
| `artwork` | method | `src/shims/tracks.js:123` | `` |
| `constructor` | method | `src/shims/tracks.js:11` | `` |
| `constructor` | method | `src/shims/tracks.js:19` | `` |
| `constructor` | method | `src/shims/tracks.js:56` | `` |
| `constructor` | method | `src/shims/tracks.js:121` | `` |
| `constructor` | method | `src/shims/tracks.js:130` | `` |
| `cues` | method | `src/shims/tracks.js:61` | `` |
| `currentTime` | method | `src/shims/tracks.js:131` | `` |
| `default` | method | `src/shims/tracks.js:114` | `` |
| `endTime` | method | `src/shims/tracks.js:14` | `` |
| `extends` | class | `src/shims/tracks.js:34` | `` |
| `getCueAsHTML` | method | `src/shims/tracks.js:23` | `` |
| `kind` | method | `src/shims/tracks.js:57` | `` |
| `kind` | method | `src/shims/tracks.js:112` | `` |
| `language` | method | `src/shims/tracks.js:58` | `` |
| `list` | function | `src/shims/tracks.js:37` | `` |
| `listClass` | function | `src/shims/tracks.js:33` | `` |
| `load` | function | `src/shims/tracks.js:104` | `` |
| `mode` | method | `src/shims/tracks.js:59` | `` |
| `mode` | method | `src/shims/tracks.js:60` | `` |
| `named` | function | `src/shims/tracks.js:153` | `` |
| `parse` | function | `src/shims/tracks.js:93` | `` |
| `pauseOnExit` | method | `src/shims/tracks.js:15` | `` |
| `removeCue` | method | `src/shims/tracks.js:64` | `` |
| `src` | method | `src/shims/tracks.js:113` | `` |
| `startTime` | method | `src/shims/tracks.js:13` | `` |
| `textTracks` | method | `src/shims/tracks.js:82` | `` |
| `time` | function | `src/shims/tracks.js:9` | `` |
| `track` | method | `src/shims/tracks.js:12` | `` |
| `track` | method | `src/shims/tracks.js:111` | `` |
| `value` | method | `src/shims/tracks.js:148` | `` |
| `value` | method | `src/shims/tracks.js:149` | `` |
| `watch` | function | `src/shims/tracks.js:69` | `` |
| `#match` | method | `src/shims/url_pattern.js:53` | `` |
| `URLPattern` | class | `src/shims/url_pattern.js:45` | `` |
| `compile` | function | `src/shims/url_pattern.js:6` | `` |
| `constructor` | method | `src/shims/url_pattern.js:46` | `` |
| `hasRegExpGroups` | method | `src/shims/url_pattern.js:59` | `` |
| `mod` | function | `src/shims/url_pattern.js:31` | `` |
| `split` | function | `src/shims/url_pattern.js:36` | `` |
| `test` | method | `src/shims/url_pattern.js:58` | `` |
| `#over` | method | `src/shims/waapi.js:322` | `` |
| `Animation` | class | `src/shims/waapi.js:293` | `` |
| `AnimationEffect` | class | `src/shims/waapi.js:187` | `` |
| `AnimationTimeline` | class | `src/shims/waapi.js:349` | `` |
| `DocumentTimeline` | class | `src/shims/waapi.js:350` | `` |
| `Home` | function | `src/shims/waapi.js:359` | `` |
| `KeyframeEffect` | class | `src/shims/waapi.js:197` | `` |
| `add` | function | `src/shims/waapi.js:112` | `` |
| `animate` | method | `src/shims/waapi.js:361` | `` |
| `attach` | function | `src/shims/waapi.js:253` | `` |
| `base` | function | `src/shims/waapi.js:225` | `` |
| `bezier` | function | `src/shims/waapi.js:11` | `` |
| `blend` | function | `src/shims/waapi.js:86` | `` |
| `cancel` | method | `src/shims/waapi.js:336` | `` |
| `commitStyles` | method | `src/shims/waapi.js:343` | `` |
| `composite` | method | `src/shims/waapi.js:208` | `` |
| `composite` | method | `src/shims/waapi.js:209` | `` |
| `computed` | function | `src/shims/waapi.js:169` | `` |
| `constructor` | method | `src/shims/waapi.js:188` | `` |
| `constructor` | method | `src/shims/waapi.js:198` | `` |
| `constructor` | method | `src/shims/waapi.js:294` | `` |
| `currentTime` | method | `src/shims/waapi.js:307` | `` |
| `currentTime` | method | `src/shims/waapi.js:308` | `` |
| `easing` | function | `src/shims/waapi.js:36` | `` |
| `effect` | method | `src/shims/waapi.js:302` | `` |
| `effect` | method | `src/shims/waapi.js:303` | `` |
| `f` | function | `src/shims/waapi.js:12` | `` |
| `finish` | method | `src/shims/waapi.js:331` | `` |
| `finished` | method | `src/shims/waapi.js:321` | `` |
| `fire` | function | `src/shims/waapi.js:276` | `` |
| `frame` | function | `src/shims/waapi.js:262` | `` |
| `frames` | function | `src/shims/waapi.js:122` | `` |
| `getAnimations` | method | `src/shims/waapi.js:362` | `` |
| `getComputedTiming` | method | `src/shims/waapi.js:190` | `` |
| `getKeyframes` | method | `src/shims/waapi.js:212` | `` |
| `getTiming` | method | `src/shims/waapi.js:189` | `` |
| `id` | method | `src/shims/waapi.js:301` | `` |
| `iterationComposite` | method | `src/shims/waapi.js:210` | `` |
| `iterationComposite` | method | `src/shims/waapi.js:211` | `` |
| `linearFn` | function | `src/shims/waapi.js:26` | `` |
| `now` | function | `src/shims/waapi.js:8` | `` |
| `overall` | function | `src/shims/waapi.js:178` | `` |
| `own` | function | `src/shims/waapi.js:218` | `` |
| `paint` | function | `src/shims/waapi.js:236` | `` |
| `pause` | method | `src/shims/waapi.js:330` | `` |
| `pending` | method | `src/shims/waapi.js:319` | `` |
| `persist` | method | `src/shims/waapi.js:342` | `` |
| `play` | method | `src/shims/waapi.js:323` | `` |
| `playState` | method | `src/shims/waapi.js:317` | `` |
| `playbackRate` | method | `src/shims/waapi.js:315` | `` |
| `playbackRate` | method | `src/shims/waapi.js:316` | `` |
| `promise` | function | `src/shims/waapi.js:275` | `` |
| `pseudoElement` | method | `src/shims/waapi.js:206` | `` |
| `pseudoElement` | method | `src/shims/waapi.js:207` | `` |
| `ready` | method | `src/shims/waapi.js:320` | `` |
| `release` | function | `src/shims/waapi.js:249` | `` |
| `relevant` | function | `src/shims/waapi.js:353` | `` |
| `replaceState` | method | `src/shims/waapi.js:318` | `` |
| `replaced` | function | `src/shims/waapi.js:277` | `` |
| `reverse` | method | `src/shims/waapi.js:340` | `` |
| `rgba` | function | `src/shims/waapi.js:54` | `` |
| `sample` | function | `src/shims/waapi.js:219` | `` |
| `setKeyframes` | method | `src/shims/waapi.js:213` | `` |
| `settle` | function | `src/shims/waapi.js:285` | `` |
| `split` | function | `src/shims/waapi.js:73` | `` |
| `startTime` | method | `src/shims/waapi.js:305` | `` |
| `startTime` | method | `src/shims/waapi.js:306` | `` |
| `steps` | function | `src/shims/waapi.js:21` | `` |
| `t` | function | `src/shims/waapi.js:307` | `` |
| `target` | method | `src/shims/waapi.js:204` | `` |
| `target` | method | `src/shims/waapi.js:205` | `` |
| `tick` | function | `src/shims/waapi.js:269` | `` |
| `timeline` | method | `src/shims/waapi.js:304` | `` |
| `timing` | function | `src/shims/waapi.js:152` | `` |
| `updatePlaybackRate` | method | `src/shims/waapi.js:341` | `` |
| `updateTiming` | method | `src/shims/waapi.js:195` | `` |
| `wake` | function | `src/shims/waapi.js:270` | `` |
| `IFACES` | function | `src/shims/worker.js:11` | `` |
| `Worker` | class | `src/shims/worker.js:48` | `` |
| `alive` | function | `src/shims/worker.js:63` | `` |
| `constructor` | method | `src/shims/worker.js:49` | `` |
| `data` | function | `src/shims/worker.js:29` | `` |
| `def` | function | `src/shims/worker.js:20` | `` |
| `def` | function | `src/shims/worker.js:74` | `` |
| `def` | method | `src/shims/worker.js:98` | `` |
| `def` | method | `src/shims/worker.js:99` | `` |
| `def` | method | `src/shims/worker.js:100` | `` |
| `def` | method | `src/shims/worker.js:102` | `` |
| `def` | method | `src/shims/worker.js:104` | `` |
| `emit` | function | `src/shims/worker.js:83` | `` |
| `failed` | function | `src/shims/worker.js:91` | `` |
| `get` | method | `src/shims/worker.js:79` | `` |
| `load` | function | `src/shims/worker.js:35` | `` |
| `mk` | function | `src/shims/worker.js:24` | `` |
| `open` | function | `src/shims/worker.js:115` | `` |
| `postMessage` | method | `src/shims/worker.js:53` | `` |
| `start` | function | `src/shims/worker.js:58` | `` |
| `terminate` | method | `src/shims/worker.js:54` | `` |
| `text` | function | `src/shims/worker.js:28` | `` |
| `timed` | function | `src/shims/worker.js:101` | `` |
| `toOwner` | function | `src/shims/worker.js:65` | `` |
| `workerOf` | function | `src/shims/worker.js:47` | `` |
| `#want` | method | `src/shims/xpath.js:114` | `` |
| `XPathEvaluator` | class | `src/shims/xpath.js:121` | `` |
| `XPathExpression` | class | `src/shims/xpath.js:120` | `` |
| `XPathResult` | class | `src/shims/xpath.js:107` | `` |
| `attributes` | function | `src/shims/xpath.js:51` | `` |
| `bin` | function | `src/shims/xpath.js:18` | `` |
| `cmp` | function | `src/shims/xpath.js:90` | `` |
| `compile` | function | `src/shims/xpath.js:15` | `` |
| `constructor` | method | `src/shims/xpath.js:109` | `` |
| `ev` | function | `src/shims/xpath.js:96` | `` |
| `expr` | function | `src/shims/xpath.js:46` | `` |
| `filter` | function | `src/shims/xpath.js:89` | `` |
| `is` | function | `src/shims/xpath.js:17` | `` |
| `iterateNext` | method | `src/shims/xpath.js:117` | `` |
| `lex` | function | `src/shims/xpath.js:8` | `` |
| `order` | function | `src/shims/xpath.js:69` | `` |
| `path` | function | `src/shims/xpath.js:36` | `` |

Next: [SYMBOLS_p25.md](SYMBOLS_p25.md)
