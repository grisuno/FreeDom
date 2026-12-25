#define _GNU_SOURCE

#include "dbg_core.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void dbg_breaks_free(dbg_breaks *b) {
    if (b == NULL) return;
    for (size_t i = 0; i < b->n; ++i) free(b->at[i].file);
    memset(b, 0, sizeof *b);
}

static int name_ok(const char *file, size_t n) {
    if (file == NULL || n == 0 || n >= DBG_FILE_MAX) return 0;
    for (size_t i = 0; i < n; ++i) if ((unsigned char)file[i] < 0x20 || file[i] == 0x7F) return 0;
    return 1;
}

static size_t find(const dbg_breaks *b, const char *file, size_t n, int line) {
    size_t i = 0;
    while (i < b->n && (b->at[i].line != line || strlen(b->at[i].file) != n || memcmp(b->at[i].file, file, n) != 0)) ++i;
    return i;
}

int dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line) {
    return b != NULL && name_ok(file, flen) && find(b, file, flen, line) < b->n;
}

int dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line) {
    if (b == NULL || !name_ok(file, flen) || line < 1 || line > DBG_LINE_MAX) return -1;
    size_t i = find(b, file, flen, line);
    if (i < b->n) {
        free(b->at[i].file);
        b->at[i] = b->at[--b->n];
        memset(&b->at[b->n], 0, sizeof b->at[b->n]);
        return 0;
    }
    if (b->n >= DBG_MAX_BREAKS) return -1;
    char *f = strndup(file, flen);
    if (f == NULL) return -1;
    b->at[b->n++] = (dbg_break){ f, line, 0 };
    return 1;
}

size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap) {
    if (b == NULL || out == NULL || cap == 0) return (size_t)-1;
    size_t o = 0;
    out[0] = '\0';
    for (size_t i = 0; i < b->n; ++i) {
        int r = snprintf(out + o, cap - o, "%d\t%s\n", b->at[i].line, b->at[i].file);
        if (r < 0 || (size_t)r >= cap - o) return (size_t)-1;
        o += (size_t)r;
    }
    return o;
}

int dbg_breaks_read(dbg_breaks *b, const char *text, size_t n) {
    if (b == NULL || (text == NULL && n > 0) || n > DBG_TEXT_MAX) return -1;
    dbg_breaks got = { 0 };
    for (size_t i = 0; i < n;) {
        long line = 0;
        size_t d = i;
        while (i < n && text[i] >= '0' && text[i] <= '9' && line <= DBG_LINE_MAX) line = line * 10 + (text[i++] - '0');
        const char *nl = i > d && i < n && text[i] == '\t' && text[d] != '0' ? memchr(text + i, '\n', n - i) : NULL;
        size_t f = i + 1, fl = nl != NULL ? (size_t)(nl - text) - f : 0;
        if (nl == NULL || line > DBG_LINE_MAX || dbg_breaks_has(&got, text + f, fl, (int)line)
            || dbg_breaks_toggle(&got, text + f, fl, (int)line) != 1) {
            dbg_breaks_free(&got);
            return -1;
        }
        i = f + fl + 1;
    }
    dbg_breaks_free(b);
    *b = got;
    return 0;
}

int dbg_needs_depth(const dbg_stepper *s) {
    return s->mode == DBG_CMD_INTO || s->mode == DBG_CMD_OVER || s->mode == DBG_CMD_OUT;
}

static int step_done(const dbg_stepper *s, const dbg_place *at) {
    int moved = at->line != s->from.line || at->file != s->from.file;
    switch (s->mode) {
    case DBG_CMD_INTO: return moved || at->depth != s->from.depth;
    case DBG_CMD_OVER: return at->depth < s->from.depth || (at->depth == s->from.depth && moved);
    case DBG_CMD_OUT:  return at->depth < s->from.depth;
    default:           return 0;
    }
}

dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int is_debugger_statement) {
    dbg_place was = s->last;
    s->last = *at;
    if (dbg_needs_depth(s) && at->task != s->from.task) s->mode = DBG_CMD_RUN;   /* the stepped code returned */
    if (is_debugger_statement) return DBG_STATEMENT;
    if (dbg_needs_depth(s) && step_done(s, at)) return DBG_STEP;
    if (was.line == at->line && was.file == at->file && was.task == at->task) return DBG_NO;
    for (size_t i = 0; i < s->breaks.n; ++i)
        if (s->breaks.at[i].line == at->line && s->breaks.at[i].id == at->file && at->file != 0) return DBG_BREAKPOINT;
    return DBG_NO;
}

void dbg_go(dbg_stepper *s, int cmd, const dbg_place *at) {
    s->mode = (cmd == DBG_CMD_INTO || cmd == DBG_CMD_OVER || cmd == DBG_CMD_OUT) ? cmd : DBG_CMD_RUN;
    s->from = *at;
    s->last = *at;
}
