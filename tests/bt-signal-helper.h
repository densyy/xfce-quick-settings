#ifndef BT_SIGNAL_HELPER_H
#define BT_SIGNAL_HELPER_H

#include <gio/gio.h>

#include "qs-bt-signal.h"


static inline gchar *
bt_helper_object_path_for_mac (const gchar *mac)
{
  gchar *flat;
  gchar *path;
  gchar *p;

  if (mac == NULL)
    return NULL;
  flat = g_strdup (mac);
  for (p = flat; *p != '\0'; p++)
    {
      if (*p == ':')
        *p = '_';
    }
  path = g_strdup_printf ("/org/bluez/hci0/dev_%s", flat);
  g_free (flat);
  return path;
}


static inline GVariant *
bt_helper_connected_dict (gboolean connected)
{
  GVariantBuilder builder;

  g_variant_builder_init (&builder, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&builder, "{sv}", "Connected",
                         g_variant_new_boolean (connected));
  return g_variant_builder_end (&builder);
}


static inline GVariant *
bt_helper_empty_dict (void)
{
  GVariantBuilder builder;

  g_variant_builder_init (&builder, G_VARIANT_TYPE_VARDICT);
  return g_variant_builder_end (&builder);
}


static inline GVariant *
bt_helper_page_dict (gboolean paired,
                     gboolean connected)
{
  GVariantBuilder builder;

  g_variant_builder_init (&builder, G_VARIANT_TYPE_VARDICT);
  g_variant_builder_add (&builder, "{sv}", "Paired",
                         g_variant_new_boolean (paired));
  g_variant_builder_add (&builder, "{sv}", "Connected",
                         g_variant_new_boolean (connected));
  return g_variant_builder_end (&builder);
}


static inline void
bt_helper_emit_connected_at (BtSignalWatch *watch,
                             const gchar   *object_path,
                             gboolean       connected)
{
  GVariant *dict;

  if (watch == NULL || object_path == NULL)
    return;
  dict = bt_helper_connected_dict (connected);
  bt_signal_test_emit (watch, object_path, dict, ":1.fake");
  g_variant_unref (dict);
}


static inline void
bt_helper_emit_connected (BtSignalWatch *watch,
                          const gchar   *mac,
                          gboolean       connected)
{
  gchar *path;

  if (watch == NULL || mac == NULL)
    return;
  path = bt_helper_object_path_for_mac (mac);
  bt_helper_emit_connected_at (watch, path, connected);
  g_free (path);
}


static inline void
bt_helper_emit_without_connected (BtSignalWatch *watch,
                                   const gchar   *mac)
{
  gchar    *path;
  GVariant *dict;

  if (watch == NULL || mac == NULL)
    return;
  path = bt_helper_object_path_for_mac (mac);
  dict = bt_helper_empty_dict ();
  bt_signal_test_emit (watch, path, dict, ":1.fake");
  g_variant_unref (dict);
  g_free (path);
}


static inline void
bt_helper_emit_page_properties (BtSignalWatch *watch,
                                const gchar   *mac,
                                gboolean       paired,
                                gboolean       connected)
{
  gchar    *path;
  GVariant *dict;

  if (watch == NULL || mac == NULL)
    return;
  path = bt_helper_object_path_for_mac (mac);
  dict = bt_helper_page_dict (paired, connected);
  bt_signal_test_emit (watch, path, dict, ":1.fake");
  g_variant_unref (dict);
  g_free (path);
}


static inline gboolean
bt_helper_emit_from_env (BtSignalWatch *watch,
                         const gchar   *mac)
{
  const gchar *spec;
  const gchar *path_env;
  const gchar *sender_env;
  gchar       *path = NULL;
  gboolean     connected = FALSE;
  gboolean     known = FALSE;
  GVariant    *dict;

  if (watch == NULL || mac == NULL)
    return FALSE;
  spec = g_getenv ("QS_FAKE_BT_SIGNAL");
  if (spec == NULL || *spec == '\0')
    return FALSE;
  if (g_ascii_strcasecmp (spec, "Connected=true") == 0
      || g_ascii_strcasecmp (spec, "true") == 0)
    {
      connected = TRUE;
      known = TRUE;
    }
  else if (g_ascii_strcasecmp (spec, "Connected=false") == 0
           || g_ascii_strcasecmp (spec, "false") == 0)
    {
      connected = FALSE;
      known = TRUE;
    }
  if (!known)
    return FALSE;
  path_env = g_getenv ("QS_FAKE_BT_SIGNAL_PATH");
  if (path_env != NULL && *path_env != '\0')
    path = g_strdup (path_env);
  else
    path = bt_helper_object_path_for_mac (mac);
  sender_env = g_getenv ("QS_FAKE_BT_SIGNAL_SENDER");
  if (sender_env == NULL || *sender_env == '\0')
    sender_env = ":1.fake";
  dict = bt_helper_connected_dict (connected);
  bt_signal_test_emit (watch, path, dict, sender_env);
  g_variant_unref (dict);
  g_free (path);
  return TRUE;
}

#endif
