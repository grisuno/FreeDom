# `src/text_shape.c`

> Source: [src/text_shape.c:1](../../src/text_shape.c#L1) | language `c` | coverage 53.4% | [API index](../index.md)

## Contents

- **Structs:** [`tsh_entry`](#tsh_entry), [`ft_lib`](#ft_lib), [`ft_owned`](#ft_owned), [`tsh_web`](#tsh_web), [`tsh_webset`](#tsh_webset), [`tsh_lfam`](#tsh_lfam), [`tsh_llist`](#tsh_llist), [`tsh_fb`](#tsh_fb), [`tsh_fb_cp`](#tsh_fb_cp), [`tsh_cover_ctx`](#tsh_cover_ctx), [`tsh_measure_slot`](#tsh_measure_slot)
- **Type Aliases:** [`loaded`](#loaded), [`ft`](#ft), [`face`](#face), [`used`](#used), [`name`](#name), [`file`](#file)
- **Functions:** [`characters`](#characters), [`slice`](#slice), [`blob`](#blob), [`tsh_face_generation`](#tsh_face_generation), [`tsh_webfont_register`](#tsh_webfont_register), [`tsh_webfont_register_weight`](#tsh_webfont_register_weight), [`tsh_webfont_clear`](#tsh_webfont_clear), [`tsh_webset_new`](#tsh_webset_new), [`tsh_webset_use`](#tsh_webset_use), [`tsh_webset_free`](#tsh_webset_free), [`tsh_family_is_generic`](#tsh_family_is_generic), [`tsh_pick_from_list`](#tsh_pick_from_list), [`tsh_pick_family`](#tsh_pick_family), [`tsh_local_handle`](#tsh_local_handle), [`tsh_ready`](#tsh_ready), [`tsh_shape`](#tsh_shape), [`tsh_segment`](#tsh_segment), [`tsh_measure`](#tsh_measure), [`tsh_draw`](#tsh_draw), [`tsh_face`](#tsh_face), [`tsh_forget_text`](#tsh_forget_text), [`tsh_shutdown`](#tsh_shutdown)
- **Macros:** [`_POSIX_C_SOURCE`](#_posix_c_source), [`_DEFAULT_SOURCE`](#_default_source), [`TSH_MAX_FONT_BYTES`](#tsh_max_font_bytes), [`TSH_CACHE_SLOTS`](#tsh_cache_slots), [`TSH_WGHT_SEMIBOLD`](#tsh_wght_semibold), [`TSH_OBLIQUE_SKEW`](#tsh_oblique_skew), [`TSH_WEB_SLOTS`](#tsh_web_slots), [`TSH_WGHT_REGULAR`](#tsh_wght_regular), [`TSH_WGHT_BOLD`](#tsh_wght_bold), [`TSH_VAR_AXES_MAX`](#tsh_var_axes_max), [`TSH_SUBS_MAX`](#tsh_subs_max), [`TSH_BLANK_GLYPH`](#tsh_blank_glyph), [`TSH_FB_SLOTS`](#tsh_fb_slots), [`TSH_FB_BLOCKS`](#tsh_fb_blocks), [`TSH_FB_CP_SLOTS`](#tsh_fb_cp_slots), [`TSH_MAX_RUNS`](#tsh_max_runs), [`TSH_MEASURE_SLOTS`](#tsh_measure_slots), [`TSH_MEASURE_TEXT_MAX`](#tsh_measure_text_max)

## Type Diagram

```mermaid
classDiagram
    direction LR
    class loaded
    <<type_alias>> loaded
    class tsh_entry
    <<struct>> tsh_entry
    class ft
    <<type_alias>> ft
    class ft_lib
    <<struct>> ft_lib
    class face
    <<type_alias>> face
    class ft_owned
    <<struct>> ft_owned
    class used
    <<type_alias>> used
    class tsh_web
    <<struct>> tsh_web
    class tsh_webset
    <<struct>> tsh_webset
    class name
    <<type_alias>> name
    class tsh_lfam
    <<struct>> tsh_lfam
    class tsh_llist
    <<struct>> tsh_llist
    class file
    <<type_alias>> file
    class tsh_fb
    <<struct>> tsh_fb
    class tsh_fb_cp
    <<struct>> tsh_fb_cp
    class tsh_cover_ctx
    <<struct>> tsh_cover_ctx
    class tsh_measure_slot
    <<struct>> tsh_measure_slot
```

## Call Graph

Solid arrows stay in this module, dashed arrows leave it.

```mermaid
flowchart LR
    n_src_text_shape_c__tsh_webfont_register(["tsh_webfont_register"])
    n_src_text_shape_c__tsh_webfont_register_weight(["tsh_webfont_register_weight"])
    n_src_text_shape_c__tsh_webset_free(["tsh_webset_free"])
    n_src_text_shape_c__tsh_webfont_clear(["tsh_webfont_clear"])
    n_src_text_shape_c__tsh_webset_use(["tsh_webset_use"])
    n_src_text_shape_c__tsh_pick_from_list(["tsh_pick_from_list"])
    n_src_text_shape_c__tsh_family_is_generic(["tsh_family_is_generic"])
    n_src_text_shape_c__tsh_local_handle(["tsh_local_handle"])
    n_src_text_shape_c__TSH_MAX_RUNS(["TSH_MAX_RUNS"])
    n_src_text_shape_c__tsh_segment(["tsh_segment"])
    n_src_text_shape_c__tsh_measure(["tsh_measure"])
    n_src_text_shape_c__tsh_face_generation(["tsh_face_generation"])
    n_src_text_shape_c__tsh_shutdown(["tsh_shutdown"])
    n_src_text_shape_c__TSH_WGHT_SEMIBOLD(["TSH_WGHT_SEMIBOLD"])
    n_src_shims_worker_js__failed["worker.failed"]
    n_src_text_shape_c__TSH_WEB_SLOTS(["TSH_WEB_SLOTS"])
    n_src_css_chain_c__demand["css_chain.demand"]
    n_include_webfont_h__wf_name_hash["webfont.wf_name_hash"]
    n_include_webfont_h__wf_weight_face["webfont.wf_weight_face"]
    n_src_wamr_glue_c__memcpy["wamr_glue.memcpy"]
    n_src_text_shape_c__TSH_SUBS_MAX(["TSH_SUBS_MAX"])
    n_src_text_shape_c__tsh_webfont_register --> n_src_text_shape_c__tsh_webfont_register_weight
    n_src_text_shape_c__tsh_webset_free --> n_src_text_shape_c__tsh_webfont_clear
    n_src_text_shape_c__tsh_webset_free --> n_src_text_shape_c__tsh_webset_use
    n_src_text_shape_c__tsh_pick_from_list --> n_src_text_shape_c__tsh_family_is_generic
    n_src_text_shape_c__tsh_local_handle --> n_src_text_shape_c__tsh_pick_from_list
    n_src_text_shape_c__TSH_MAX_RUNS --> n_src_text_shape_c__tsh_segment
    n_src_text_shape_c__tsh_measure --> n_src_text_shape_c__tsh_face_generation
    n_src_text_shape_c__tsh_shutdown --> n_src_text_shape_c__tsh_webfont_clear
    n_src_text_shape_c__TSH_WGHT_SEMIBOLD -.-> n_src_shims_worker_js__failed
    n_src_text_shape_c__TSH_WEB_SLOTS -.-> n_src_css_chain_c__demand
    n_src_text_shape_c__tsh_webfont_register_weight -.-> n_include_webfont_h__wf_name_hash
    n_src_text_shape_c__tsh_webfont_register_weight -.-> n_include_webfont_h__wf_weight_face
    n_src_text_shape_c__tsh_pick_from_list -.-> n_src_wamr_glue_c__memcpy
    n_src_text_shape_c__TSH_SUBS_MAX -.-> n_src_wamr_glue_c__memcpy
    n_src_text_shape_c__tsh_local_handle -.-> n_src_wamr_glue_c__memcpy
    n_src_text_shape_c__tsh_measure -.-> n_src_wamr_glue_c__memcpy
```

## Structs

<a id="tsh_entry"></a>

### `tsh_entry`

`struct` | [src/text_shape.c:44](../../src/text_shape.c#L44)

```c
typedef struct tsh_entry
```

---

<a id="ft_lib"></a>

### `ft_lib`

`struct` | [src/text_shape.c:119](../../src/text_shape.c#L119)

```c
typedef struct ft_lib
```

A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo keeps the scaled fonts of a dropped face cached, and a face freed under it left a dangling FT_Face there -- or, once the address was reused, drew the new font with the old one's blanks.

The library outlives its last face for the same reason.

---

<a id="ft_owned"></a>

### `ft_owned`

`struct` | [src/text_shape.c:167](../../src/text_shape.c#L167)

```c
typedef struct ft_owned
```

---

<a id="tsh_web"></a>

### `tsh_web`

`struct` | [src/text_shape.c:354](../../src/text_shape.c#L354)

```c
typedef struct tsh_web
```

---

<a id="tsh_webset"></a>

### `tsh_webset`

`struct` | [src/text_shape.c:363](../../src/text_shape.c#L363)

```c
struct tsh_webset
```

---

<a id="tsh_lfam"></a>

### `tsh_lfam`

`struct` | [src/text_shape.c:788](../../src/text_shape.c#L788)

```c
typedef struct tsh_lfam
```

---

<a id="tsh_llist"></a>

### `tsh_llist`

`struct` | [src/text_shape.c:794](../../src/text_shape.c#L794)

```c
typedef struct tsh_llist
```

---

<a id="tsh_fb"></a>

### `tsh_fb`

`struct` | [src/text_shape.c:1017](../../src/text_shape.c#L1017)

```c
typedef struct tsh_fb
```

---

<a id="tsh_fb_cp"></a>

### `tsh_fb_cp`

`struct` | [src/text_shape.c:1034](../../src/text_shape.c#L1034)

```c
typedef struct
```

Per-code-point verdicts of fb_entry.

The block cache above only remembers which face a 256-code-point block asked for first; a code point that face lacks used to go back to fontconfig on every occurrence (Wikipedia: a third of its render time). Direct-mapped, * stale entries simply miss. define TSH_FB_CP_SLOTS 1024u

---

<a id="tsh_cover_ctx"></a>

### `tsh_cover_ctx`

`struct` | [src/text_shape.c:1198](../../src/text_shape.c#L1198)

```c
typedef struct tsh_cover_ctx
```

---

<a id="tsh_measure_slot"></a>

### `tsh_measure_slot`

`struct` | [src/text_shape.c:1353](../../src/text_shape.c#L1353)

```c
typedef struct
```

Memoized measures.

A page measures the same words over and over (every line break decision, every flex basis probe), and each miss is a HarfBuzz shape plus fontconfig coverage lookups. * Direct-mapped; the key is the RESOLVED face, so two descriptors that land on one face share. #define TSH_MEASURE_SLOTS 8192u   /* pairs: a text goes to either of two, the older one gives way define TSH_MEASURE_TEXT_MAX 48u

---

## Type Aliases

<a id="loaded"></a>

### `loaded`

`type_alias` | [src/text_shape.c:43](../../src/text_shape.c#L43)

```c
typedef struct tsh_entry { int loaded;
```

One resolved face per (family, bold, italic). family is a CSS_FF_* bucket * (0..CSS_FF_FANTASY); idx = family*4 + bold*2 + italic. #define TSH_CACHE_SLOTS ((CSS_FF_FANTASY + 1) * 4) /* From this weight class up a face is bold (CSS Fonts 4 5.2). define TSH_WGHT_SEMIBOLD 600

---

<a id="ft"></a>

### `ft`

`type_alias` | [src/text_shape.c:119](../../src/text_shape.c#L119)

```c
typedef struct ft_lib { FT_Library ft;
```

A FreeType face and the bytes it reads live as long as cairo's reference to them: cairo keeps the scaled fonts of a dropped face cached, and a face freed under it left a dangling FT_Face there -- or, once the address was reused, drew the new font with the old one's blanks.

The library outlives its last face for the same reason.

---

<a id="face"></a>

### `face`

`type_alias` | [src/text_shape.c:166](../../src/text_shape.c#L166)

```c
typedef struct ft_owned { FT_Face face;
```

---

<a id="used"></a>

### `used`

`type_alias` | [src/text_shape.c:353](../../src/text_shape.c#L353)

```c
typedef struct tsh_web { int used;
```

Per-document @font-face table (spec/webfont.md): registered by the trusted parent from policy-gated fetches, keyed by (name hash, bold, italic).

Memory only, freed by tsh_webfont_clear (navigation) and tsh_shutdown. Never the * worker: shaping a registered face runs on the painter side like every face. define TSH_WEB_SLOTS 32

---

<a id="name"></a>

### `name`

`type_alias` | [src/text_shape.c:787](../../src/text_shape.c#L787)

```c
typedef struct tsh_lfam { char name[TSH_FAMILY_MAX];
```

---

<a id="file"></a>

### `file`

`type_alias` | [src/text_shape.c:1016](../../src/text_shape.c#L1016)

```c
typedef struct tsh_fb { char file[512];
```

Fallback faces, one per font file fontconfig picked (bold/italic folded into the match).

The block cache maps (code point >> 8, bold) to a slot + 1, or -1 * for "no installed face covers this block" (0 = not asked yet). define TSH_FB_SLOTS 24 define TSH_FB_BLOCKS (0x110000u >> 8)

---

## Functions

<a id="characters"></a>

### `characters`

`function` | [src/text_shape.c:269](../../src/text_shape.c#L269)

```c
* hold characters ('-', ':') that the pattern syntax treats specially. */ static int load_entry_file(tsh_entry *e, const char *path, int index);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `'-'` |  |  |  |
| `':'` |  |  |  |

**Returns:** `* hold`

---

<a id="slice"></a>

### `slice`

`function` | [src/text_shape.c:389](../../src/text_shape.c#L389)

```c
* woff2 slice (spec/webfont.md);
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `md` | `spec/webfont.` |  |  |

**Returns:** `* woff2`

---

<a id="blob"></a>

### `blob`

`function` | [src/text_shape.c:466](../../src/text_shape.c#L466)

```c
* blob (it shaped every character to .notdef): its face is built over the tables * FreeType already decoded. A bare sfnt keeps the blob path. */ int container = (nbytes >= 4 && copy[0] == 'w' && copy[
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `notdef` | `it shaped every character to .` |  |  |

**Returns:** `its face is built over the tables * FreeType already decoded. A bare sfnt keeps the blob path. */ int container`

*Called by:* [`PQS_CT_LEN`](include.pq_seal.h.md#pqs_ct_len)

---

<a id="tsh_face_generation"></a>

### `tsh_face_generation`

`function` | [src/text_shape.c:503](../../src/text_shape.c#L503)

```c
unsigned tsh_face_generation(void)
```

Moves whenever a face may be freed or replaced: memoized measures hold entry pointers.

**Returns:** `unsigned`

*Called by:* [`tsh_measure`](#tsh_measure)

---

<a id="tsh_webfont_register"></a>

### `tsh_webfont_register`

`function` | [src/text_shape.c:507](../../src/text_shape.c#L507)

```c
int tsh_webfont_register(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic)
```

Registers one fetched @font-face for this document (spec/webfont.md): name is the author family (hashed with wf_name_hash), bytes the validated font program (copied; caller keeps ownership).

Re-registering a key replaces it. Returns 0 on success, -1 fail-closed (NULL/empty/oversize args, bad magic, unparseable bytes, table full). Trusted side only; never the worker.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `bytes` | `unsigned char *` |  |  |
| `nbytes` | `size_t` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tsh_webfont_register`](#tsh_webfont_register) (include/text_shape.h:114).

*Calls:* [`tsh_webfont_register_weight`](#tsh_webfont_register_weight)

---

<a id="tsh_webfont_register_weight"></a>

### `tsh_webfont_register_weight`

`function` | [src/text_shape.c:511](../../src/text_shape.c#L511)

```c
int tsh_webfont_register_weight(const char *name, const unsigned char *bytes, size_t nbytes, int bold, int italic, int weight)
```

The same for the face the family declares at one weight of its own (500, 600...): a run asks for it by wf_weight_face. weight 0 or 400/700 is tsh_webfont_register.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |
| `bytes` | `unsigned char *` |  |  |
| `nbytes` | `size_t` |  |  |
| `bold` | `int` |  |  |
| `italic` | `int` |  |  |
| `weight` | `int` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tsh_webfont_register_weight`](#tsh_webfont_register_weight) (include/text_shape.h:119).

*Calls:* [`wf_name_hash`](include.webfont.h.md#wf_name_hash), [`wf_weight_face`](include.webfont.h.md#wf_weight_face)

*Called by:* [`tsh_webfont_register`](#tsh_webfont_register)

---

<a id="tsh_webfont_clear"></a>

### `tsh_webfont_clear`

`function` | [src/text_shape.c:571](../../src/text_shape.c#L571)

```c
void tsh_webfont_clear(void)
```

Drops every registered webfont (document teardown / navigation).

Idempotent, NULL-safe by construction (no args). tsh_shutdown also clears the table.

> **Inherited:** Documentation from [`tsh_webfont_clear`](#tsh_webfont_clear) (include/text_shape.h:130).

*Called by:* [`tsh_shutdown`](#tsh_shutdown), [`tsh_webset_free`](#tsh_webset_free)

---

<a id="tsh_webset_new"></a>

### `tsh_webset_new`

`function` | [src/text_shape.c:577](../../src/text_shape.c#L577)

```c
tsh_webset *tsh_webset_new(void)
```

**Returns:** `tsh_webset *`

---

<a id="tsh_webset_use"></a>

### `tsh_webset_use`

`function` | [src/text_shape.c:583](../../src/text_shape.c#L583)

```c
tsh_webset *tsh_webset_use(tsh_webset *s)
```

NULL on OOM

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `tsh_webset *` |  |  |

**Returns:** `tsh_webset *`

> **Inherited:** Documentation from [`tsh_webset_use`](#tsh_webset_use) (include/text_shape.h:136).

*Called by:* [`tsh_webset_free`](#tsh_webset_free)

---

<a id="tsh_webset_free"></a>

### `tsh_webset_free`

`function` | [src/text_shape.c:589](../../src/text_shape.c#L589)

```c
void tsh_webset_free(tsh_webset *s)
```

NULL = the default table; returns the previous

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `s` | `tsh_webset *` |  |  |

> **Inherited:** Documentation from [`tsh_webset_free`](#tsh_webset_free) (include/text_shape.h:137).

*Calls:* [`tsh_webfont_clear`](#tsh_webfont_clear), [`tsh_webset_use`](#tsh_webset_use)

---

<a id="tsh_family_is_generic"></a>

### `tsh_family_is_generic`

`function` | [src/text_shape.c:670](../../src/text_shape.c#L670)

```c
int tsh_family_is_generic(const char *name)
```

1 for a CSS generic family keyword (serif, sans-serif, monospace, cursive, fantasy, system-ui, ui-*, emoji, math, fangsong), case-insensitive.

Pure.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `name` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tsh_family_is_generic`](#tsh_family_is_generic) (include/text_shape.h:52).

*Called by:* [`tsh_pick_from_list`](#tsh_pick_from_list)

---

<a id="tsh_pick_from_list"></a>

### `tsh_pick_from_list`

`function` | [src/text_shape.c:682](../../src/text_shape.c#L682)

```c
int tsh_pick_from_list(const char *list, tsh_name_resolver resolve, void *ctx, char *out, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |
| `resolve` | `tsh_name_resolver` |  |  |
| `ctx` | `void *` |  |  |
| `out` | `char *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Calls:* [`tsh_family_is_generic`](#tsh_family_is_generic), [`memcpy`](src.wamr_glue.c.md#memcpy)

*Called by:* [`tsh_local_handle`](#tsh_local_handle)

---

<a id="tsh_pick_family"></a>

### `tsh_pick_family`

`function` `const` | [src/text_shape.c:703](../../src/text_shape.c#L703)

```c
const char *tsh_pick_family(const char *req, const char *const *subs, const int *strong, size_t n, int (*installed)(const char *name, void *ctx), void *ctx)
```

The acceptance rule for one requested name given fontconfig's substituted family list subs[0..n) and their bindings (strong[k] != 0 for a strong/same binding): req itself when installed, else the first INSTALLED entry of the leading run of strong substitutes; a weak substitute ends the run.

Returns the chosen name or NULL. Pure (installed is injected).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `req` | `char *` |  |  |
| `subs` | `char *const *` |  |  |
| `strong` | `int *` |  |  |
| `n` | `size_t` |  |  |
| `ctx` | `int (*installed)(const char *name, void * )` |  |  |
| `ctx` | `void *` |  |  |

**Returns:** `char *`

> **Inherited:** Documentation from [`tsh_pick_family`](#tsh_pick_family) (include/text_shape.h:68).

---

<a id="tsh_local_handle"></a>

### `tsh_local_handle`

`function` | [src/text_shape.c:823](../../src/text_shape.c#L823)

```c
int tsh_local_handle(const char *list)
```

Handle (>0) for an author family list that resolves to a local family, cached per list; 0 when nothing resolves, the list is NULL/empty, or a cap is hit (the caller then uses the bucket).

Trusted side only.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `list` | `char *` |  |  |

**Returns:** `int`

> **Inherited:** Documentation from [`tsh_local_handle`](#tsh_local_handle) (include/text_shape.h:75).

*Calls:* [`tsh_pick_from_list`](#tsh_pick_from_list), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tsh_ready"></a>

### `tsh_ready`

`function` | [src/text_shape.c:874](../../src/text_shape.c#L874)

```c
int tsh_ready(void)
```

1 once a fallback (sans) font resolves; lazily initialises on first call.

0 means no font backend: the caller must use the toy-API path.

**Returns:** `int`

> **Inherited:** Documentation from [`tsh_ready`](#tsh_ready) (include/text_shape.h:89).

---

<a id="tsh_shape"></a>

### `tsh_shape`

`function` | [src/text_shape.c:879](../../src/text_shape.c#L879)

```c
tsh_status tsh_shape(const tsh_font *f, double px, const char *text, size_t len, cairo_glyph_t *out, size_t cap, size_t *out_n, double *out_adv)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tsh_font *` |  |  |
| `px` | `double` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `out` | `cairo_glyph_t *` |  |  |
| `cap` | `size_t` |  |  |
| `out_n` | `size_t *` |  |  |
| `out_adv` | `double *` |  |  |

**Returns:** `tsh_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_shape.c.md#llvmfuzzertestoneinput), [`LLVMFuzzerTestOneInput`](fuzz.fuzz_webfont_register.c.md#llvmfuzzertestoneinput)

---

<a id="tsh_segment"></a>

### `tsh_segment`

`function` | [src/text_shape.c:977](../../src/text_shape.c#L977)

```c
int tsh_segment(const char *text, size_t len, tsh_cover_fn cover, void *ctx, tsh_run *runs, size_t cap)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |
| `cover` | `tsh_cover_fn` |  |  |
| `ctx` | `void *` |  |  |
| `runs` | `tsh_run *` |  |  |
| `cap` | `size_t` |  |  |

**Returns:** `int`

*Called by:* [`TSH_MAX_RUNS`](#tsh_max_runs)

---

<a id="tsh_measure"></a>

### `tsh_measure`

`function` | [src/text_shape.c:1363](../../src/text_shape.c#L1363)

```c
double tsh_measure(const tsh_font *f, double px, const char *text, size_t len)
```

Total advance (px) of [text,len).

Returns < 0.0 on any failure so the caller can fall back to the toy-API measurement.

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tsh_font *` |  |  |
| `px` | `double` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `double`

> **Inherited:** Documentation from [`tsh_measure`](#tsh_measure) (include/text_shape.h:101).

*Calls:* [`tsh_face_generation`](#tsh_face_generation), [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tsh_draw"></a>

### `tsh_draw`

`function` | [src/text_shape.c:1403](../../src/text_shape.c#L1403)

```c
tsh_status tsh_draw(cairo_t *cr, const tsh_font *f, double px, double x, double baseline, const char *text, size_t len)
```

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `cr` | `cairo_t *` |  |  |
| `f` | `tsh_font *` |  |  |
| `px` | `double` |  |  |
| `x` | `double` |  |  |
| `baseline` | `double` |  |  |
| `text` | `char *` |  |  |
| `len` | `size_t` |  |  |

**Returns:** `tsh_status`

*Called by:* [`LLVMFuzzerTestOneInput`](fuzz.fuzz_text_shape.c.md#llvmfuzzertestoneinput), [`draw_slice`](gui.bui_text.c.md#draw_slice)

---

<a id="tsh_face"></a>

### `tsh_face`

`function` | [src/text_shape.c:1410](../../src/text_shape.c#L1410)

```c
cairo_font_face_t *tsh_face(const tsh_font *f)
```

The cairo face tsh_draw paints f with (webfont, local family or bucket), or NULL when no face resolves.

Borrowed: owned by the cache, valid until tsh_shutdown / tsh_webfont_clear. The painter selects it so cairo's font extents -- line-height: normal, ascent, descent -- are the metrics of the face that is actually drawn, not of the generic stand-in (CSS 2.1 10.8.1).

**Parameters**

| Name | Type | Default | Description |
|---|---|---|---|
| `f` | `tsh_font *` |  |  |

**Returns:** `cairo_font_face_t *`

> **Inherited:** Documentation from [`tsh_face`](#tsh_face) (include/text_shape.h:144).

---

<a id="tsh_forget_text"></a>

### `tsh_forget_text`

`function` | [src/text_shape.c:1416](../../src/text_shape.c#L1416)

```c
void tsh_forget_text(void)
```

Wipes the texts measured so far: they are words of the pages read.

> **Inherited:** Documentation from [`tsh_forget_text`](#tsh_forget_text) (include/text_shape.h:164).

---

<a id="tsh_shutdown"></a>

### `tsh_shutdown`

`function` | [src/text_shape.c:1418](../../src/text_shape.c#L1418)

```c
void tsh_shutdown(void)
```

Releases cached faces / blobs / FreeType library (leak hygiene; tests).

> **Inherited:** Documentation from [`tsh_shutdown`](#tsh_shutdown) (include/text_shape.h:167).

*Calls:* [`tsh_webfont_clear`](#tsh_webfont_clear)

---

## Macros

<a id="_posix_c_source"></a>

### `_POSIX_C_SOURCE`

`macro` | [src/text_shape.c:12](../../src/text_shape.c#L12)

```c
#define _POSIX_C_SOURCE
```

---

<a id="_default_source"></a>

### `_DEFAULT_SOURCE`

`macro` | [src/text_shape.c:14](../../src/text_shape.c#L14)

```c
#define _DEFAULT_SOURCE
```

---

<a id="tsh_max_font_bytes"></a>

### `TSH_MAX_FONT_BYTES`

`macro` | [src/text_shape.c:35](../../src/text_shape.c#L35)

```c
#define TSH_MAX_FONT_BYTES
```

A single font file should never exceed this (CJK faces are the large case).

---

<a id="tsh_cache_slots"></a>

### `TSH_CACHE_SLOTS`

`macro` | [src/text_shape.c:39](../../src/text_shape.c#L39)

```c
#define TSH_CACHE_SLOTS
```

One resolved face per (family, bold, italic). family is a CSS_FF_* bucket (0..CSS_FF_FANTASY); idx = family*4 + bold*2 + italic.

---

<a id="tsh_wght_semibold"></a>

### `TSH_WGHT_SEMIBOLD`

`macro` | [src/text_shape.c:42](../../src/text_shape.c#L42)

```c
#define TSH_WGHT_SEMIBOLD
```

From this weight class up a face is bold (CSS Fonts 4 5.2).

*Calls:* [`failed`](src.shims.worker.js.md#failed)

---

<a id="tsh_oblique_skew"></a>

### `TSH_OBLIQUE_SKEW`

`macro` | [src/text_shape.c:258](../../src/text_shape.c#L258)

```c
#define TSH_OBLIQUE_SKEW
```

Slant of a faux oblique: tan 14 degrees (CSS Fonts 4 2.4).

Through the font matrix, not Cairo's own synthesis, whose extents forget the slant and cut the last glyph.

---

<a id="tsh_web_slots"></a>

### `TSH_WEB_SLOTS`

`macro` | [src/text_shape.c:352](../../src/text_shape.c#L352)

```c
#define TSH_WEB_SLOTS
```

Per-document @font-face table (spec/webfont.md): registered by the trusted parent from policy-gated fetches, keyed by (name hash, bold, italic).

Memory only, freed by tsh_webfont_clear (navigation) and tsh_shutdown. Never the worker: shaping a registered face runs on the painter side like every face.

*Calls:* [`demand`](src.css_chain.c.md#demand)

---

<a id="tsh_wght_regular"></a>

### `TSH_WGHT_REGULAR`

`macro` | [src/text_shape.c:405](../../src/text_shape.c#L405)

```c
#define TSH_WGHT_REGULAR
```

Weights a variable face is instanced at (spec/webfont.md): the regular and the bold key of the registry.

---

<a id="tsh_wght_bold"></a>

### `TSH_WGHT_BOLD`

`macro` | [src/text_shape.c:406](../../src/text_shape.c#L406)

```c
#define TSH_WGHT_BOLD
```

---

<a id="tsh_var_axes_max"></a>

### `TSH_VAR_AXES_MAX`

`macro` | [src/text_shape.c:407](../../src/text_shape.c#L407)

```c
#define TSH_VAR_AXES_MAX
```

---

<a id="tsh_subs_max"></a>

### `TSH_SUBS_MAX`

`macro` | [src/text_shape.c:730](../../src/text_shape.c#L730)

```c
#define TSH_SUBS_MAX
```

*Calls:* [`memcpy`](src.wamr_glue.c.md#memcpy)

---

<a id="tsh_blank_glyph"></a>

### `TSH_BLANK_GLYPH`

`macro` | [src/text_shape.c:945](../../src/text_shape.c#L945)

```c
#define TSH_BLANK_GLYPH
```

---

<a id="tsh_fb_slots"></a>

### `TSH_FB_SLOTS`

`macro` | [src/text_shape.c:1014](../../src/text_shape.c#L1014)

```c
#define TSH_FB_SLOTS
```

Fallback faces, one per font file fontconfig picked (bold/italic folded into the match).

The block cache maps (code point >> 8, bold) to a slot + 1, or -1 for "no installed face covers this block" (0 = not asked yet).

---

<a id="tsh_fb_blocks"></a>

### `TSH_FB_BLOCKS`

`macro` | [src/text_shape.c:1015](../../src/text_shape.c#L1015)

```c
#define TSH_FB_BLOCKS
```

---

<a id="tsh_fb_cp_slots"></a>

### `TSH_FB_CP_SLOTS`

`macro` | [src/text_shape.c:1033](../../src/text_shape.c#L1033)

```c
#define TSH_FB_CP_SLOTS
```

Per-code-point verdicts of fb_entry.

The block cache above only remembers which face a 256-code-point block asked for first; a code point that face lacks used to go back to fontconfig on every occurrence (Wikipedia: a third of its render time). Direct-mapped, stale entries simply miss.

---

<a id="tsh_max_runs"></a>

### `TSH_MAX_RUNS`

`macro` | [src/text_shape.c:1272](../../src/text_shape.c#L1272)

```c
#define TSH_MAX_RUNS
```

*Calls:* [`tsh_segment`](#tsh_segment)

---

<a id="tsh_measure_slots"></a>

### `TSH_MEASURE_SLOTS`

`macro` | [src/text_shape.c:1351](../../src/text_shape.c#L1351)

```c
#define TSH_MEASURE_SLOTS
```

Memoized measures.

A page measures the same words over and over (every line break decision, every flex basis probe), and each miss is a HarfBuzz shape plus fontconfig coverage lookups. Direct-mapped; the key is the RESOLVED face, so two descriptors that land on one face share.

---

<a id="tsh_measure_text_max"></a>

### `TSH_MEASURE_TEXT_MAX`

`macro` | [src/text_shape.c:1352](../../src/text_shape.c#L1352)

```c
#define TSH_MEASURE_TEXT_MAX
```

pairs: a text goes to either of two, the older one gives way

---
