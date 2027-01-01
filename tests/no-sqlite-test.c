/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */

/* Cookies and HSTS policies to be kept in a database, where SQLite isn't
 * installed: it is said, and they are kept for the session. */

#define _GNU_SOURCE
#include <dlfcn.h>

#include "test-utils.h"

#define DB_FILE "no-sqlite.sqlite"

#define EXPECT_WARNING() \
        g_test_expect_message ("libsoup", G_LOG_LEVEL_WARNING, \
                               "Can't open " DB_FILE ": SQLite's library, libsqlite3.so.0, is not installed")

static int refused;

/* In the place of the C library's: it finds every library but SQLite's. */
void *
dlopen (const char *file, int mode)
{
        static void *(*next) (const char *, int);

        if (g_strcmp0 (file, "libsqlite3.so.0") == 0) {
                refused++;
                return NULL;
        }
        if (next == NULL)
                next = (__typeof__ (next)) dlsym (RTLD_NEXT, "dlopen");

        return next (file, mode);
}

static void
do_cookies_test (void)
{
        SoupCookieJar *jar;
        GSList *cookies;

        EXPECT_WARNING ();
        jar = soup_cookie_jar_db_new (DB_FILE, FALSE);
        g_test_assert_expected_messages ();
        g_assert_cmpint (refused, ==, 1);

        EXPECT_WARNING ();
        soup_cookie_jar_add_cookie (jar, soup_cookie_new ("name", "value", "127.0.0.1", "/", SOUP_COOKIE_MAX_AGE_ONE_HOUR));
        g_test_assert_expected_messages ();

        cookies = soup_cookie_jar_all_cookies (jar);
        g_assert_cmpuint (g_slist_length (cookies), ==, 1);
        g_slist_free_full (cookies, (GDestroyNotify) soup_cookie_free);

        g_object_unref (jar);
        g_assert_false (g_file_test (DB_FILE, G_FILE_TEST_EXISTS));
}

static void
do_hsts_test (void)
{
        SoupHSTSEnforcer *enforcer;
        SoupHSTSPolicy *policy;

        EXPECT_WARNING ();
        enforcer = soup_hsts_enforcer_db_new (DB_FILE);
        g_test_assert_expected_messages ();

        EXPECT_WARNING ();
        policy = soup_hsts_policy_new ("example.org", 3600, FALSE);
        soup_hsts_enforcer_set_policy (enforcer, policy);
        soup_hsts_policy_free (policy);
        g_test_assert_expected_messages ();
        g_assert_true (soup_hsts_enforcer_has_valid_policy (enforcer, "example.org"));

        g_object_unref (enforcer);
        g_assert_false (g_file_test (DB_FILE, G_FILE_TEST_EXISTS));
}

int
main (int argc, char **argv)
{
        int ret;

        test_init (argc, argv, NULL);
        g_test_add_func ("/no-sqlite/cookies", do_cookies_test);
        g_test_add_func ("/no-sqlite/hsts", do_hsts_test);
        ret = g_test_run ();
        test_cleanup ();

        return ret;
}
