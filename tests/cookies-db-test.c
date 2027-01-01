/* -*- Mode: C; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 8 -*- */

/* Cookies kept in a database: a jar has what an earlier one was given. */

#include <glib/gstdio.h>

#include "test-utils.h"

#define DB_FILE "cookies-db.sqlite"

static void
do_cookies_db_persistency_test (void)
{
        SoupCookieJar *jar;
        SoupCookie *cookie;
        GSList *cookies;

        g_remove (DB_FILE);

        jar = soup_cookie_jar_db_new (DB_FILE, FALSE);
        cookie = soup_cookie_new ("it's", "a \"value\"", "127.0.0.1", "/", SOUP_COOKIE_MAX_AGE_ONE_HOUR);
        soup_cookie_jar_add_cookie (jar, cookie);
        g_object_unref (jar);

        jar = soup_cookie_jar_db_new (DB_FILE, FALSE);
        cookies = soup_cookie_jar_all_cookies (jar);
        g_assert_cmpuint (g_slist_length (cookies), ==, 1);
        g_assert_cmpstr (soup_cookie_get_name (cookies->data), ==, "it's");
        g_assert_cmpstr (soup_cookie_get_value (cookies->data), ==, "a \"value\"");
        soup_cookie_jar_delete_cookie (jar, cookies->data);
        g_slist_free_full (cookies, (GDestroyNotify) soup_cookie_free);
        g_object_unref (jar);

        jar = soup_cookie_jar_db_new (DB_FILE, TRUE);
        g_assert_null (soup_cookie_jar_all_cookies (jar));
        g_object_unref (jar);

        g_remove (DB_FILE);
}

int
main (int argc, char **argv)
{
        int ret;

        test_init (argc, argv, NULL);
        g_test_add_func ("/cookies-db/persistency", do_cookies_db_persistency_test);
        ret = g_test_run ();
        test_cleanup ();

        return ret;
}
