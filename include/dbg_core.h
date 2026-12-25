#ifndef FREEDOM_DBG_CORE_H
#define FREEDOM_DBG_CORE_H

#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif

/*
 * dbg_core -- where a page's script stops (spec/debugger.md). Pure: no engine, no I/O. The window keeps
 * the breakpoints and sends them as text; the confined worker asks, statement by statement, whether to stop.
 */

#include <stddef.h>
#include <stdint.h>

#define DBG_MAX_BREAKS 64
#define DBG_FILE_MAX   2048                                   /* bytes of a script's name */
#define DBG_LINE_MAX   100000000
#define DBG_TEXT_MAX   (DBG_MAX_BREAKS * (DBG_FILE_MAX + 16)) /* bytes of a list as text */
#define DBG_STATE_MAX  (256u * 1024u)                         /* bytes of what a stopped script shows */
#define DBG_CMD_MAX    (DBG_TEXT_MAX + 8)

typedef struct dbg_break {
    char    *file;                  /* owned */
    int      line;                  /* from 1 */
    uint32_t id;                    /* the engine's name for file (dbg_stmt); 0 = not set */
} dbg_break;

typedef struct dbg_breaks {
    dbg_break at[DBG_MAX_BREAKS];
    size_t    n;
} dbg_breaks;                       /* {0} is empty */

void dbg_breaks_free(dbg_breaks *b);
/* 1 = there is one there. */
int  dbg_breaks_has(const dbg_breaks *b, const char *file, size_t flen, int line);
/* Adds or removes it: 1 = now set, 0 = now not, -1 = refused (full, OOM, a name or line out of range). */
int  dbg_breaks_toggle(dbg_breaks *b, const char *file, size_t flen, int line);
/* One "<line>\t<file>\n" each, NUL-terminated. The length, or (size_t)-1 when cap is short. */
size_t dbg_breaks_write(const dbg_breaks *b, char *out, size_t cap);
/* Replaces b with what text[0,n) says. 0, or -1 for anything dbg_breaks_write cannot have written (b untouched). */
int  dbg_breaks_read(dbg_breaks *b, const char *text, size_t n);

/* What the user asks of a stopped script. A command is one of these bytes and, for DBG_CMD_EVAL and
 * DBG_CMD_BREAKS, what follows it. */
enum { DBG_CMD_RUN = 'c', DBG_CMD_INTO = 'i', DBG_CMD_OVER = 'n', DBG_CMD_OUT = 'o', DBG_CMD_EVAL = 'e', DBG_CMD_BREAKS = 'b' };

typedef enum dbg_why { DBG_NO = 0, DBG_BREAKPOINT, DBG_STEP, DBG_STATEMENT } dbg_why;

typedef struct dbg_place { uint32_t file; int line; int depth; uint32_t task; } dbg_place;

typedef struct dbg_stepper {
    dbg_breaks breaks;
    int        mode;                /* DBG_CMD_RUN or a step in course */
    dbg_place  from;                /* where the step began */
    dbg_place  last;                /* the statement before this one (depth only while stepping) */
} dbg_stepper;                      /* {0} runs */

/* Nonzero when dbg_stmt reads at->depth. */
int     dbg_needs_depth(const dbg_stepper *s);
/* Called before every statement. A line stops once, however many statements it holds, until another line or
 * another task (an event, a timer) runs. */
dbg_why dbg_stmt(dbg_stepper *s, const dbg_place *at, int is_debugger_statement);
/* The user lets it go on from `at`. Any other command byte runs. */
void    dbg_go(dbg_stepper *s, int cmd, const dbg_place *at);

#endif /* FREEDOM_DBG_CORE_H */
