/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */
/*
 * soup-sqlite.c: SQLite's library, opened when it is wanted
 */

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include "soup-sqlite.h"

#include <dlfcn.h>
#include <gio/gio.h>

#define SONAME "libsqlite3.so.0"

/* What may be opened, said to who reads the library without running it:
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/
 */
#define DLOPEN_NOTE \
        "[{\"feature\":\"sqlite\",\"description\":\"cookies and HSTS policies kept in a database\"," \
        "\"priority\":\"recommended\",\"soname\":[\"" SONAME "\"]}]"
static const struct {
        guint32 namesz, descsz, type;
        char name[4];
        _Alignas (4) char desc[sizeof DLOPEN_NOTE];
} dlopen_note __attribute__ ((used, section (".note.dlopen"), aligned (4))) =
        { 4, sizeof DLOPEN_NOTE, 0x407c0c0a, "FDO", DLOPEN_NOTE };

static gpointer
open_sqlite (gpointer data)
{
        static SoupSqlite sqlite;
        void *library = dlopen (SONAME, RTLD_NOW);

        if (library == NULL)
                return NULL;

#define FUNCTION(name) sqlite.name = (__typeof__ (sqlite.name)) dlsym (library, "sqlite3_" #name)
        FUNCTION (close);
        FUNCTION (exec);
        FUNCTION (free);
        FUNCTION (mprintf);
        FUNCTION (open);
#undef FUNCTION

        return &sqlite;
}

/* SQLite's functions, or %NULL if its library isn't there. */
const SoupSqlite *
soup_sqlite (GError **error)
{
        static GOnce once = G_ONCE_INIT;

        g_once (&once, open_sqlite, NULL);
        if (once.retval == NULL)
                g_set_error_literal (error, G_IO_ERROR, G_IO_ERROR_NOT_SUPPORTED,
                                     "SQLite's library, " SONAME ", is not installed");

        return once.retval;
}
