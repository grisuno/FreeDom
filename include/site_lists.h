#ifndef FREEDOM_SITE_LISTS_H
#define FREEDOM_SITE_LISTS_H
#ifdef __cplusplus
#error "Freedom is pure C (C11). C++ is not supported."
#endif
/*
 * site_lists (slt_) -- where the user's own site lists live: sealed in the profile, or in the
 * text files the user keeps (spec/site_lists.md). One owner thread.
 */
#include <stddef.h>
#include <stdint.h>
#include "hostblock.h"
#include "hostedit.h"
#include "profile.h"

#define SLT_FILE "sites.bin"

typedef enum { SLT_BLOCK = 0, SLT_ALLOW, SLT_JS, SLT_COUNT } slt_which;
typedef enum { SLT_FILES = 0, SLT_SEALED, SLT_SESSION } slt_home;
typedef enum {
    SLT_OK = 0,
    SLT_ERR_ARG,
    SLT_ERR_HOST,    /* not a host a list accepts */
    SLT_ERR_IO,      /* could not be read or written: nothing changed */
    SLT_ERR_LINK,    /* a file is a symbolic link: nothing changed */
    SLT_ERR_LEFT     /* moved, but an old copy could not be deleted */
} slt_status;

typedef struct slt_store {
    char     dir[1024];
    slt_home home;
    char    *text[SLT_COUNT];   /* what is not in files; owned, never NULL after slt_open */
} slt_store;

const char *slt_file_name(slt_which l);     /* "allow.conf"...; NULL out of range */

/* dir: the writable configuration directory ("" when there is none). pc: the open profile, or NULL
 * when nothing may be saved. Always leaves a usable store; -1 only on OOM or a NULL argument. */
int  slt_open(slt_store *s, const char *dir, const profile_ctx *pc);
void slt_close(slt_store *s);               /* wipes; idempotent */

/* Adds host's entry to a list, drops it, or takes it out with "!host" (he_rewrite). */
slt_status slt_edit(slt_store *s, const profile_ctx *pc, slt_which l, const char *host, he_edit op);

/* 1 when the user has a text file of a list. */
int slt_has_files(const slt_store *s);

/* Files into the profile, and back. */
slt_status slt_seal(slt_store *s, const profile_ctx *pc);
slt_status slt_unseal(slt_store *s, const profile_ctx *pc);

/* Loads into set what the store holds outside files (files are host_conf's). */
void slt_load(const slt_store *s, slt_which l, hb_set *set, hb_list side);

/* The sealed form. parse: out is written only on 0, and owned; hostile input. */
int slt_parse(const uint8_t *b, size_t n, char *out[SLT_COUNT]);
int slt_format(char *const text[SLT_COUNT], uint8_t **out, size_t *n);

#endif /* FREEDOM_SITE_LISTS_H */
