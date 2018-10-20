/* -*- Mode: C; tab-width: 8; indent-tabs-mode: t; c-basic-offset: 8 -*- */
/*
 * Copyright (C) 2003 Imendio AB
 * Copyright (C) 2002 CodeFactory AB
 * Copyright (C) 2002 Richard Hult <richard@imendio.com>
 * Copyright (C) 2002 Mikael Hallendal <micke@imendio.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin St, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#include <config.h>
#include <string.h>
#include <gtk/gtk.h>
#include <glib/gi18n.h>
#include <glib.h>
#include <glib/gstdio.h>
#include <errno.h>
#include "libplanner/mrp-paths.h"
#include "planner-application.h"
#include "planner-window.h"

static gboolean migrate_config_to_xdg_dir (void);

static PlannerApplication *application;

/* Command line options */
static gchar *geometry = NULL;
static gchar **args_remaining = NULL;

static GOptionEntry options[] = {
		{ "geometry", 'g', 0, G_OPTION_ARG_STRING, &geometry, N_("Create the initial window with the given geometry."), N_("GEOMETRY")},
		{ G_OPTION_REMAINING, 0, 0, G_OPTION_ARG_FILENAME_ARRAY, &args_remaining, NULL, N_("FILES|URIs") },
		{ NULL }
	};

static gchar *
migrate_gconf_settings (const gchar *name)
{
	gboolean   needed = TRUE;
	GError    *error = NULL;
	GKeyFile  *kf;
	gchar    **list;
	gchar     *msg = NULL;
	gsize      i, n;

	kf = g_key_file_new ();

	g_key_file_load_from_data_dirs (kf, "gsettings-data-convert",
					NULL, G_KEY_FILE_NONE, NULL);
	list = g_key_file_get_string_list (kf, "State", "converted", &n, NULL);

	if (list) {
		for (i = 0; i < n; i++)
			if (!g_strcmp0 (list[i], name)) {
				needed = FALSE;
				break;
			}

		g_strfreev (list);
	}

	g_key_file_free (kf);

	if (needed) {
		g_spawn_command_line_sync ("gsettings-data-convert",
					   NULL, NULL, NULL, &error);
		if (error) {
			msg = g_strdup_printf (
				_("Could not migrate old GConf settings: %s\n"
				  "Please make sure that GConf is installed "
				  "and the gsettings-data-convert tool is in "
				  "your PATH.\nAlternatively, ignore this "
				  "message and convert your old settings "
				  "manually."), error->message);
			g_error_free (error);
		} else {
			msg = g_strdup (_("Old GConf settings were "
					  "migrated successfully."));

			/* Allow some time for the GSettings backend
			   to record the changes, otherwise the
			   default values from the new schema might be
			   set.  This timeout is still insufficient to
			   migrate all keys.  */
			sleep (1);
		}
	}

	return msg;
}

static void
show_migration_dialog (GtkWindow *window, gchar *msg)
{
	GtkWidget *dlg;

	dlg = gtk_message_dialog_new (window, GTK_DIALOG_DESTROY_WITH_PARENT,
				      GTK_MESSAGE_INFO, GTK_BUTTONS_CLOSE,
				      "%s", msg);
	g_free (msg);
	gtk_dialog_run (GTK_DIALOG (dlg));
	gtk_widget_destroy (dlg);
}

int
main (int argc, char **argv)
{
        GtkWidget       *main_window;
	GError          *error = NULL;
	gchar           *gconf_migration_msg = NULL;
	gchar           *filename;
	gchar           *locale_dir;
	gint             i;

	locale_dir = mrp_paths_get_locale_dir ();
	bindtextdomain (GETTEXT_PACKAGE, locale_dir);
	g_free(locale_dir);
        bind_textdomain_codeset (GETTEXT_PACKAGE, "UTF-8");
	textdomain (GETTEXT_PACKAGE);

	g_set_application_name ("Planner");

	 /* Initialize GTK+ program */
	if (!gtk_init_with_args (&argc, &argv,
	                         _("- Planner project management"),
	                         options,
	                         GETTEXT_PACKAGE,
	                         &error)) {
		g_printerr (_("%s\nRun '%s --help' to see a full list of available command line options.\n"),
		            error->message, argv[0]);
		g_error_free (error);
		return 1;
	}

	/* Migrate configuration if necessary */
	migrate_config_to_xdg_dir ();

	gconf_migration_msg = migrate_gconf_settings ("planner.convert");

	filename = mrp_paths_get_image_dir ("gnome-planner.png");
	gtk_window_set_default_icon_from_file (filename, NULL);
	g_free (filename);

#ifdef WIN32
	gchar *module_dir;
	module_dir = g_win32_get_package_installation_directory_of_module (NULL);
	filename = g_build_filename (module_dir, "share/icons");
	g_free (module_dir);
	gtk_icon_theme_append_search_path (gtk_icon_theme_get_default(),
					   filename);
	g_free (filename);
#endif

	application = planner_application_new ();
	main_window = planner_application_new_window (application);

	if (gconf_migration_msg)
		show_migration_dialog (GTK_WINDOW (main_window),
				       gconf_migration_msg);

	if ((geometry) && !gtk_window_parse_geometry (GTK_WINDOW (main_window), geometry))
		g_warning(_("Invalid geometry string \"%s\"\n"), geometry);

	gtk_widget_show_all (main_window);

	if (args_remaining != NULL) {
		for (i = 0; args_remaining[i]; i++) {
			gchar *scheme = g_uri_parse_scheme(args_remaining[i]);
			if (scheme != NULL) {
				planner_window_open_in_existing_or_new (
					PLANNER_WINDOW (main_window), args_remaining[i], FALSE);
				g_free(scheme);
			} else {
				gchar *uri;

				if (!g_path_is_absolute (args_remaining[i])) {
					/* Relative path. */
					gchar *cwd, *tmp;

					cwd = g_get_current_dir ();
					tmp = g_build_filename (cwd, args_remaining[i], NULL);
					uri = g_filename_to_uri (tmp, NULL, NULL);
					g_free (tmp);
					g_free (cwd);
				} else {
					uri = g_filename_to_uri (args_remaining[i], NULL, NULL);
				}

				if (uri) {
					planner_window_open_in_existing_or_new (
						PLANNER_WINDOW (main_window), uri, FALSE);
					g_free (uri);
				}
			}
		}
	}

        gtk_main ();

	g_object_unref (application);

        return 0;
}

static gboolean
migrate_config_to_xdg_dir (void)
{
	gboolean success = FALSE;
	gchar *xdg_dir, *old_dir;

	old_dir = g_build_filename (g_get_home_dir (), ".gnome2", g_get_prgname (), NULL);
	xdg_dir = g_build_filename (g_get_user_config_dir (), g_get_prgname (), NULL);

	/* Migration required only if there's something to migrate,
	 * and content has not been migrated yet */
	if (g_file_test (old_dir, G_FILE_TEST_IS_DIR)
			&& !g_file_test (xdg_dir, G_FILE_TEST_IS_DIR)) {
		success = ((g_rename (old_dir, xdg_dir) == 0));
		if (! success) {
			g_warning ("Failed to migrate configuration directory to "
					"'%s': %s\n",
					xdg_dir,
					g_strerror (errno));
		}
	}

	g_free (xdg_dir);
	g_free (old_dir);
	return success;
}

