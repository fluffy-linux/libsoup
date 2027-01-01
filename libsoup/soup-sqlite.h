/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */
/*
 * soup-sqlite.h: SQLite's library, opened by who first keeps cookies or HSTS
 * policies in a database, so that libsoup can be installed without it
 */

#pragma once

#include <glib.h>
#include <sqlite3.h>

typedef struct {
        __typeof__ (&sqlite3_close) close;
        __typeof__ (&sqlite3_exec) exec;
        __typeof__ (&sqlite3_free) free;
        __typeof__ (&sqlite3_mprintf) mprintf;
        __typeof__ (&sqlite3_open) open;
} SoupSqlite;

const SoupSqlite *soup_sqlite (GError **error);
