#ifndef FREEDOM_FILE_PICKER_H
#define FREEDOM_FILE_PICKER_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * file_picker (fpk_) -- the panel where the user picks files of the disk: which entries show, their
 * order, where every part is and what a point hits. Pure: the window reads the directory and paints.
 * Contract: spec/file_picker.md.
 */

#include <stddef.h>
#include <stdint.h>

#include "chrome_layout.h"

#define FPK_ROW_H     28.0
#define FPK_LABEL_MAX 512u     /* bytes of a cleaned name, NUL included */

typedef struct fpk_entry {
    const char *name;          /* borrowed */
    int         dir;
    uint64_t    size;
    int64_t     mtime;         /* seconds since the epoch */
} fpk_entry;

typedef enum fpk_part {
    FPK_OUTSIDE = 0, FPK_PANEL, FPK_UP, FPK_PATH, FPK_PLACE, FPK_ROW, FPK_ALL, FPK_CANCEL, FPK_OPEN
} fpk_part;

typedef struct fpk_layout {
    chl_rect panel, title, up, path, places, list, all, cancel, open;
    size_t   n_places;         /* how many fit */
    size_t   rows;             /* rows in view, >= 3 */
    size_t   n_rows;
} fpk_layout;

/* 1 when name satisfies the accept attribute (extensions, types, "image/" + "*"). NULL or blank: all. */
int fpk_accepts(const char *accept, const char *name);

/* The MIME type a name's extension says, "" when unknown. Static. */
const char *fpk_mime(const char *name);

/* Total order: directories first, then natural and ASCII case-insensitive. */
int fpk_cmp(const fpk_entry *a, const fpk_entry *b);

/* dir + "/" + name. -1 (out "") when it does not fit or name is not one plain component. */
int fpk_join(const char *dir, const char *name, char *out, size_t cap);

/* The directory above an absolute path; "/" is its own. -1 when it does not fit or is not absolute. */
int fpk_parent(const char *path, char *out, size_t cap);

/* name as it can be shown: valid UTF-8 without control characters or bidi marks. Returns its length. */
size_t fpk_label(const char *name, char *out, size_t cap);

/* "812 bytes", "4.2 MB". */
void fpk_size_text(uint64_t bytes, char *out, size_t cap);

/* Lays the panel out centred in the area under y = top. -1 (*l zeroed) when it does not fit. */
int fpk_build(double win_w, double win_h, double top, size_t n_places, size_t n_rows, fpk_layout *l);

/* What is at a point; *index is the place or the row (first = the first row in view). */
fpk_part fpk_hit(const fpk_layout *l, size_t first, double x, double y, size_t *index);

/* The first row in view so that row is visible; row -1 only clamps. */
size_t fpk_scroll(const fpk_layout *l, size_t first, long row);

/* The row whose name starts with prefix, looking from `from` on and around; -1 none. */
long fpk_type(const fpk_entry *e, size_t n, size_t from, const char *prefix, size_t len);

#endif /* FREEDOM_FILE_PICKER_H */
